#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "job.h"
#include "zone.h"
#include "thing.h"
#include "script.h"
#include "actions.h"
#include "effect.h"
#include "jobs.h"
#include "room.h"

#define SCENE_BITS ((u32 *)&D_0048AC10)

/* GAME.BIN: scenario 1's and 2's jobs ("outbreak", "hellfire"; D_006D5CD0 lists them by kind; kinds 7 and
   0x12 are in scriptops.c): shutters, doors that give way, the barrels' fall, the bar's dial, and hellfire's:
   what is where in this game, the boiler room's lights and its dial. */

extern Ctrl D_003063E0;         /* player 1's pad */
extern Ctrl D_003063F8;         /* the same with repeat */
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_003938E8;
extern s16 D_00472F90[][0x18];  /* what each room's doors can still take */
extern Thing D_003FFCA0[0x32];
extern DrawObjFull *D_0023BE04;
extern u8 D_0048BF50[];

s32 func_001AF4D0(void);
u16 func_001ADEF0(s32 which);
void func_001B6E80(s32 id, s32 bank);
void func_001B6FD0(void *pos, s32 se);
u32 func_001918C0(f32 rad);
void func_0018F7C0(f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_005400E0(u16 id, s32 timer);
void func_00540120(u16 msg, s32 a, s32 b);
void func_005403E0(s32 id, u8 arg);
void func_005405F0(u32 id, s32 on, u8 player);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
u8 func_00551690(u8 model);
void func_00552800(void *owner, f32 *m, f32 *pos, u8 k);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574C40(s32 id, s32 timer, s32 rank);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
s8 func_00574F30(Job *j, s8 yes, s8 no);
void func_00588E30(Job *j);
s32 func_00589C90(void);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005A7AB0(u8 k, u32 colour);
void func_005A7AF0(void);
s32 func_005AC010(Zone *z, const f32 *pos);
void func_005ADE70(f32 *pos, s16 heading, s32 how);
void func_005AE240(f32 *pos, s16 heading);
void func_005AE470(f32 *pos, s16 heading, s32 se);
void func_005AF5A0(u8 model, s32 id);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622660(Obj250L *p);
void func_0064E600(s32 i, s32 take, s16 value);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
s32 func_0064EC30(s32 n);
s32 func_0064ED10(s32 n, s32 who);

/* A task (func_00543800's) that moves one of the room's models along a curve. */
typedef struct {
    u8 unk0[4];
    u8 how;             /* 0x04: which curve */
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[2];
    u8 busy;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in its curve */
    s16 go;             /* 0x10 */
    s16 wait;           /* 0x12 */
    u8 unk14[0x28 - 0x14];
    Job *job;           /* 0x28 */
    u8 unk2C[4];
    Mat44 mat;          /* 0x30: the model's */
} RoomTask;

/* What these jobs keep behind their arguments. */
typedef struct {
    s32 arg[5];
    u8 unk14[4];
    RoomTask *task[4];  /* 0x18 */
    u8 n;               /* 0x28: tasks started */
    u8 done;            /* 0x29: how often one of them ended a step */
} Work01;
#define W(j) ((Work01 *)(j)->args)

/* How much door arg[4] of room arg[3] can still take. */
#define DOOR_LEFT(j) (D_00472F90[(j)->args[3]][(j)->args[4]])
#define LAST_LEFT(j) (DIAL(j)->digit[3])

/* A curve: values by frame (-1 ends it). */
typedef struct {
    f32 v;
    s32 frame;
} CurveKey;

#define PART (D_00470090.partMtx)

/* Its model where the room has it, and drawn from here on. */
#define TASK_TAKES(t) \
    (t)->mat = PART[(t)->model]; \
    func_005A79E0((t)->model, &(t)->mat);

/* Curve c's value at the task's frame; goes on to the next (k: its key then). */
#define CURVE_STEP(t, c, k, f) \
    k = &(c)[(t)->key]; \
    f = (k[1].v - k[0].v) * ((t)->frame - k[0].frame) / (k[1].frame - k[0].frame) + k[0].v; \
    (t)->frame++; \
    if ((t)->frame >= k[1].frame) { \
        k++; \
        (t)->key++; \
    }

#define TASK_PLACE(t, dx, dy, dz) \
    (t)->mat.m[3][0] = PART[(t)->model].m[3][0] dx; \
    (t)->mat.m[3][1] = PART[(t)->model].m[3][1] dy; \
    (t)->mat.m[3][2] = PART[(t)->model].m[3][2] dz; \
    (t)->mat.m[3][3] = PART[(t)->model].m[3][3];

/* The model stays where the task has it. */
#define TASK_ENDS(t) \
    func_005A7A60((t)->model); \
    PART[(t)->model] = (t)->mat; \
    func_005436F0(t);

/* ---- the tasks ---- */

extern CurveKey *D_006DA5C0[];
extern CurveKey *D_006DA6E0[];
extern CurveKey *D_0023AAF0[];
extern CurveKey *D_0023AAF8[];
extern CurveKey *D_0023AB08;
extern Vec3 D_006DA790;

/* A shutter's leaf: along z by curve `how`, waits, and back by curve how + 2; tells its job of each. */
void func_005D31A0(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D31A0(RoomTask *t) {
    CurveKey *k;
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        TASK_TAKES(t)
        break;
    case 1:
    case 3:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            CURVE_STEP(t, D_006DA5C0[t->how], k, f)
            if (k[1].frame < 0) {
                t->step++;
                if (t->job != NULL) {
                    W(t->job)->done++;
                }
            }
            TASK_PLACE(t, , , + f)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            if (t->job != NULL) {
                W(t->job)->done++;
            }
            t->step++;
            t->frame = 0;
            t->key = 0;
            t->how += 2;
        }
        break;
    case 4:
        func_005A7A60(t->model);
        func_005436F0(t);
        break;
    }
}
#endif

/* A door that is beaten: rocks about its x by curve `how` (3: still); by curve 1 it falls and stays down. */
void func_005D3420(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D3420(RoomTask *t) {
    Mat44 m;
    CurveKey *k;
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        t->how = 3;
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            if (t->how < 3) {
                CURVE_STEP(t, D_006DA6E0[t->how], k, f)
                if (k[1].frame < 0) {
                    if (t->how == 1) {
                        t->step++;
                        func_001B6FD0(NULL, 0x18);
                        t->busy = 0;
                    } else {
                        t->step = 0;
                        t->how = 3;
                        t->busy = 0;
                    }
                }
                func_00340310(func_001918C0(f), 0, 0, m.m[0]);
                func_0018F7C0(t->mat.m[0]);
                func_00190D50(t->mat.m[0], PART[t->model].m[0], m.m[0]);
                TASK_PLACE(t, , , )
            }
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* A door's leaf shaken once each time `go` is set: about its y by curve `how`. */
void func_005D3990(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D3990(RoomTask *t) {
    Mat44 m;
    CurveKey *k;
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            if (t->go == 1) {
                CURVE_STEP(t, D_0023AAF0[t->how], k, f)
                if (k[1].frame < 0) {
                    t->go = 0;
                    t->step = 0;
                }
                func_00340310(0, func_001918C0(f), 0, m.m[0]);
                func_0018F7C0(t->mat.m[0]);
                func_00190D50(t->mat.m[0], PART[t->model].m[0], m.m[0]);
                TASK_PLACE(t, , , )
            }
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* The same about its x. */
void func_005D3C10(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D3C10(RoomTask *t) {
    Mat44 m;
    CurveKey *k;
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            if (t->go == 1) {
                CURVE_STEP(t, D_0023AAF8[t->how], k, f)
                if (k[1].frame < 0) {
                    t->go = 0;
                    t->wait = 0;
                    t->step = 0;
                }
                func_00340310(func_001918C0(f), 0, 0, m.m[0]);
                func_0018F7C0(t->mat.m[0]);
                func_00190D50(t->mat.m[0], PART[t->model].m[0], m.m[0]);
                TASK_PLACE(t, , , )
            }
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* The sounds of something starting and stopping with event flag 1. */
void func_005D3EA0(RoomTask *t) {
    Vec3 at = D_006DA790;

    switch (t->step) {
    case 0:
        if (!(D_0048AD90[0] & 2)) {
            func_001B6FD0(&at, 0x73);
            t->step++;
        }
    case 1:
        if (D_0048AD90[0] & 2) {
            func_001B6FD0(&at, 0x74);
            func_005436F0(t);
        }
        break;
    }
}

/* Something that comes down by a curve once `go` is set, then sets flag `how` with a crash. */
void func_005D41D0(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D41D0(RoomTask *t) {
    CurveKey *k;
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            if (t->go == 1) {
                CURVE_STEP(t, D_0023AB08, k, f)
                if (k[1].frame < 0) {
                    t->step++;
                    func_005403E0(t->how, 1);
                    func_001B6FD0(NULL, 0x82);
                }
                TASK_PLACE(t, , - f, )
            }
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* ---- scenario 1 ("outbreak") ---- */

/* Kind 0: event args[1] once a zombie stands in the zone of that number. */
void func_00570850(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00570850(Job *j) {
    Zone *z;
    Zone *at;
    Thing *t;
    s32 i;
    s32 in;

    if (D_0023BD88 == 0x80) {
        return;
    }
    at = NULL;
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 3) {
            if (z->u.id == j->args[1]) {
                at = z;
                break;
            } else {
                z = z->next;
            }
        } else {
            z = z->next;
        }
    }
    if (at != NULL) {
        in = 0;
        for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
            if (t->active != 0 && t->kind == 1 && func_005AC010(at, t->pos) != 0) {
                in = 1;
            }
        }
        if (in != 0) {
            func_005403E0(j->args[1], 1);
        }
        func_00588E30(j);
    }
}
#endif

typedef struct {
    u8 v[4];
} Hows;
extern Hows D_0023A810;
extern Hows D_0023A81C;

/* The four leaves of a shutter (room models args[2] on) start to open. */
#define LEAVES_START(j, hows, wait_) \
    for (i = 0; i < 4; i++) { \
        if ((t = func_00543800(j, func_005D31A0)) != NULL) { \
            t->model = func_00551690(W(j)->arg[2] + i); \
            t->how = hows.v[i]; \
            t->wait = wait_; \
            W(j)->task[i] = t; \
            W(j)->n++; \
        } \
    }

/* (a leaf that couldn't be started counts as done) */
#define LEAVES_LEFT_OUT(j) \
    for (i = 0; i < 4; i++) { \
        if (W(j)->task[i] == NULL) { \
            W(j)->done++; \
        } \
    }

/* Kinds 1 and 2: a shutter (models args[2] on) opens and shuts: map bit args[3] while it is open; flag
   args[1] while it moves; flag 0x78 when it can be used again. */
void func_00570960(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00570960(Job *j) {
    Hows hows = D_0023A810;
    RoomTask *t;
    s16 wait;
    s16 i;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        wait = FRAMES(240);
        LEAVES_START(j, hows, wait)
        func_005405F0(j->args[1], 1, j->player);
        func_001B6FD0(NULL, 0x19);
        break;
    case 1:
        if (W(j)->done == W(j)->n) {
            j->step++;
            D_003938E8 |= 0x1000 << (j->args[3] + 0x10);
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 2:
        if (W(j)->done == W(j)->n * 2) {
            j->step++;
            D_003938E8 &= ~(0x1000 << (j->args[3] + 0x10));
            func_001B6FD0(NULL, 0x1A);
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 3:
        if (W(j)->done >= W(j)->n * 3) {
            j->step++;
            j->unk9[0] = FRAMES(1200);
        }
        break;
    case 4:
        if ((s8)j->unk9[0] == 0) {
            j->step++;
            j->args[0] = 0x78;
            func_005403E0(j->args[0], 1);
        }
        j->unk9[0]--;
        break;
    case 5:
        func_005405F0(j->args[1], 0, j->player);
        if (j->kind == 2) {
            func_005403E0(j->args[0], 0);
        }
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 3: a door (args[3], args[4]) with model args[2] that zombies beat on: shakes when hit, falls when it
   can take no more (event args[0]). */
void func_00570C70(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00570C70(Job *j) {
    RoomTask *t;
    s16 r;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        j->count = 0x22;
        if ((t = func_00543800(j, func_005D3420)) != NULL) {
            t->model = func_00551690(j->args[2]);
            t->how = 2;
            W(j)->task[0] = t;
        } else {
            func_00588E30(j);
        }
        break;
    case 1:
        t = W(j)->task[0];
        if (DOOR_LEFT(j) <= 0) {
            j->step++;
            t->frame = 0;
            t->key = 0;
            TASK_TAKES(t)
            t->how = 1;
            t->step = 1;
            t->busy = 1;
            func_001B6FD0(NULL, (func_001ADEF0(1) & 1) + 0x16);
        } else if (j->args[1] != DOOR_LEFT(j)) {
            t->frame = 0;
            t->key = 0;
            TASK_TAKES(t)
            t->how = 0;
            t->busy = 1;
            func_001B6FD0(NULL, (func_001ADEF0(1) & 1) + 0x16);
        } else if (t->busy == 0 && t->how == 3) {
            r = func_001ADEF0(1) % 128;
            if (r == 1) {
                t->frame = 0;
                t->key = 0;
                TASK_TAKES(t)
                t->how = 2;
                t->frame = 1;
                func_001B6FD0(NULL, (func_001ADEF0(1) & 1) + 0x7E);
            } else {
                t->how = 3;
            }
        }
        j->args[1] = DOOR_LEFT(j);
        break;
    case 2:
        if (--j->count == 0) {
            func_005403E0(j->args[0], 1);
            func_00588E30(j);
        }
        break;
    }
}
#endif

/* Kind 4: the same with one shake (func_005D3C10); events 12 and 13 break it at once. */
void func_00570FE0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00570FE0(Job *j) {
    RoomTask *t;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        if ((t = func_00543800(j, func_005D3C10)) != NULL) {
            t->model = func_00551690(j->args[2]);
            t->how = 0;
            W(j)->task[0] = t;
            W(j)->n++;
        }
        break;
    case 1:
        if (D_0048AD90[0] & 0x1000) {
            DOOR_LEFT(j) = 0;
        }
        if (D_0048AD90[0] & 0x2000) {
            DOOR_LEFT(j) = 0;
        }
        if (DOOR_LEFT(j) <= 0) {
            j->step++;
            break;
        }
        if (j->args[1] != DOOR_LEFT(j)) {
            t = W(j)->task[0];
            t->go = 1;
            t->wait = 1;
            func_001B6FD0(NULL, 0x13);
        }
        j->args[1] = DOOR_LEFT(j);
        break;
    case 2:
        if (W(j)->task[0]->wait == 0 && j->count == 0) {
            func_005403E0(j->args[0], 1);
            func_00588E30(j);
        }
        break;
    }
}
#endif

extern Vec3 D_006D5D90;
extern Vec3 D_006D5DA0;

/* Kind 5: a window that is beaten in: cracked at 80 (event 0x10), gone at 0 (event 0x11). */
void func_005711F0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005711F0(Job *j) {
    Vec3 at = D_006D5D90;
    s16 left;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        j->count = 0x22;
        LAST_LEFT(j) = DOOR_LEFT(j);
        break;
    case 1:
        left = DOOR_LEFT(j);
        if (left <= 0) {
            j->args[0] = 0x11;
            func_005403E0(j->args[0], 1);
            j->step++;
            j->step++;
            func_001B6FD0(NULL, 5);
            func_001B6FD0(NULL, 0x93);
            func_005ADE70(&at.x, 0, 2);
        } else if (left <= 80) {
            if (j->told == 0) {
                j->told = 1;
                func_001B6FD0(NULL, 6);
                func_001B6FD0(NULL, 0x93);
            }
            j->args[0] = 0x10;
            func_005403E0(j->args[0], 1);
            j->step++;
            func_005ADE70(&at.x, 0, 1);
            LAST_LEFT(j) = left;
        } else if (left < LAST_LEFT(j)) {
            func_005ADE70(&at.x, 0, 0);
            LAST_LEFT(j) = left;
            func_001B6FD0(NULL, 0x93);
        }
        break;
    case 2:
        left = DOOR_LEFT(j);
        if (left <= 0) {
            j->args[0] = 0x11;
            func_005403E0(j->args[0], 1);
            j->step++;
            func_001B6FD0(NULL, 5);
            func_001B6FD0(NULL, 0x93);
            func_005ADE70(&at.x, 0, 2);
        } else if (left < LAST_LEFT(j)) {
            func_005ADE70(&at.x, 0, 0);
            LAST_LEFT(j) = left;
            func_001B6FD0(NULL, 0x93);
        }
        break;
    case 3:
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 0xB: the same of wood (events 0x105, 0x104). */
void func_005714D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005714D0(Job *j) {
    Vec3 at = D_006D5DA0;
    s16 left;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        j->count = 0x22;
        LAST_LEFT(j) = DOOR_LEFT(j);
        break;
    case 1:
        left = DOOR_LEFT(j);
        if (left <= 0) {
            j->args[0] = 0x104;
            func_005403E0(j->args[0], 1);
            func_001B6FD0(NULL, 0x64);
            j->step++;
            j->step++;
            func_005ADE70(&at.x, 0, 4);
        } else if (left <= 80) {
            if (j->told == 0) {
                j->told = 1;
                func_001B6FD0(NULL, 0x63);
            }
            j->args[0] = 0x105;
            func_005403E0(j->args[0], 1);
            j->step++;
            func_005ADE70(&at.x, 0, 3);
            LAST_LEFT(j) = left;
        } else if (left < LAST_LEFT(j)) {
            func_005AE240(&at.x, 0);
            LAST_LEFT(j) = left;
        }
        break;
    case 2:
        left = DOOR_LEFT(j);
        if (left <= 0) {
            j->args[0] = 0x104;
            func_005403E0(j->args[0], 1);
            j->step++;
            func_001B6FD0(NULL, 0x64);
            func_005ADE70(&at.x, 0, 4);
        } else if (left < LAST_LEFT(j)) {
            func_005AE240(&at.x, 0);
            LAST_LEFT(j) = left;
        }
        break;
    case 3:
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 6: a wait at a place together with the others (acthelp.c func_005719B0 ends it). Its steps
   (D_006D5DB0): */
extern void (*D_006D5DB0[])(Job *j, DrawObjFull *o);

void func_00571760(Job *j) {
    DrawObjFull *o = &D_00476DD0[j->player];

    if (o->unkBA0 & 0x20000) {
        j->step = 4;
        j->wait = 0;
    }
    if (o->isNpc == 0) {
        D_0048BF60.unkB9 = 3;
    } else {
        D_0048BF60.unkB9 = 2;
    }
    D_006D5DB0[j->step](j, o);
}

/* 0: he stands still. */
void func_005717F0(Job *j, DrawObjFull *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->told = 0;
    j->shown = 0;
    j->unk3 = 5;
    func_00540CC0(o, 5);
}

/* 1: takes switch args[2]; free: goes there, taken: over. */
void func_00571820(Job *j, DrawObjFull *o) {
    s32 n = j->args[2];

    if ((s8)j->unk5 == 0) {
        func_0064E7A0(n, 1, 300, o->kind);
        j->unk5 = (s8)j->unk5 + 1;
        j->shown = 1;
        return;
    }
    switch (func_0064ED10(n, o->kind)) {
    case 0:
        j->step = 2;
        j->unk5 = 0;
        if (o->isNpc == 0 && j->args[0] == 0xA) {
            func_00540120(j->args[4], 60, 0);
        }
        break;
    case 1:
        j->step = 3;
        j->count = 1;
        break;
    case 2:
        break;
    }
}

typedef struct {
    Vec3 v[2];
} WaitPlaces;
typedef struct {
    s16 v[2];
} WaitHeadings;
extern WaitPlaces D_006D5DD0;
extern WaitHeadings D_0023A814;
extern Hows D_0023A818;

/* 2: to one of two places (the first for args[0] 0xA). */
void func_00571900(Job *j, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00571900(Job *j, DrawObjFull *o) {
    WaitPlaces at = D_006D5DD0;
    WaitHeadings to = D_0023A814;
    Hows how = D_0023A818;
    s32 k;

    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        k = j->args[0] != 0xA;
        *(Vec3 *)o->unkABC = at.v[k];
        o->unkAC8 = to.v[k];
        func_00540CC0(o, how.v[k]);
    }
}
#endif

/* 4: waits until nobody has the switch, asking again every 300 ticks. */
void func_00571AB0(Job *j) {
    if (func_0064EC30(j->args[2]) == 1) {
        func_005405F0(j->args[1], 0, j->player);
        func_00588E30(j);
        return;
    }
    if (--j->wait < 0) {
        func_0064E600(j->args[2], 0, 0);
        j->wait = 300;
    }
}

/* Whether o is here and can still act. */
#define IS_HERE(o) \
    (((o)->isNpc == 0 || (o)->unk1E2 == D_00306590.unk22) && D_0048BF50[0] == 0 && ((o)->unkBA4 & 0x40))

/* 5: back to step unk3 when he is here, over when he isn't. */
void func_00571B40(Job *j, DrawObjFull *o) {
    if (IS_HERE(o)) {
        j->step = j->unk3;
        j->unk3 = 5;
        return;
    }
    func_005405F0(j->args[1], 0, j->player);
    if (j->shown != 0) {
        func_0064E600(j->args[2], 0, 0);
        j->shown = 0;
    }
    func_00588E30(j);
}

extern Vec3 D_006D5DE8;

/* Kind 8: a blast at one place. */
void func_00571E40(Job *j) {
    Vec3 at = D_006D5DE8;
    f32 m[16];

    switch (j->step) {
    case 0:
        func_0018F7C0(m);
        func_00552800(NULL, m, &at.x, 0);
        func_00588E30(j);
        break;
    }
}

extern Vec3 D_006D5E00[];
extern s16 D_006D5E40[];
extern s32 D_006D5E50[];

/* Kind 9: fire at the places args[0..4] (1 on; 0: none). */
void func_00571EB0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00571EB0(Job *j) {
    s32 k;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (j->args[i] != 0) {
            k = j->args[i] - 1;
            func_005AE470(&D_006D5E00[k].x, D_006D5E40[k], D_006D5E50[k]);
        }
    }
    func_00588E30(j);
}
#endif

void func_005F3C20(DrawObjFull *o, u8 how);

/* Kind 0xA: the room's item 0x6A is set off. */
void func_00571F50(Job *j) {
    DrawObjFull *o = D_0023BE04;

    while (o != NULL) {
        if (o->active != 0 && o->unkBB4 == 0x6A) {
            func_005F3C20(o, 1);
            break;
        }
        o = o->next;
    }
    func_00588E30(j);
}

extern void (*D_006D5E70[])(Job *j, DrawObjFull *o);

/* Kind 0xC: a player climbs at one of four places; its steps: D_006D5E70. */
void func_00571FC0(Job *j) {
    DrawObjFull *o = &D_00476DD0[j->player];

    if (func_00589C90() != 0) {
        j->step = 2;
        j->wait = 0;
    }
    if (o->isNpc == 0) {
        D_0048BF60.unkB9 = 3;
    }
    D_006D5E70[j->step](j, o);
}

/* 0 */
void func_00572060(Job *j, DrawObjFull *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk3 = 3;
    func_00540CC0(o, 5);
}

#define CLIMB_AT(n, x, y, z, heading, r) \
    if (j->args[0] == (n)) { \
        o->unkABC[0] = (x); \
        o->unkABC[1] = (y); \
        o->unkABC[2] = (z); \
        o->unkAC8 = (heading); \
        o->unkACC = (r); \
        func_00540CC0(o, 0x18); \
    }

/* 1 */
void func_00572090(Job *j, DrawObjFull *o) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        CLIMB_AT(0x30, 10100, 1100, 10720, 0x8000, 200.0f)
        CLIMB_AT(0x31, 10100, 1100, 10500, 0, 200.0f)
        CLIMB_AT(0x33, 9416, 300.0f, 9469, 0xB798, 210.0f)
        CLIMB_AT(0x34, 9228, 300.0f, 9432, 0x391C, 200.0f)
    }
}

/* 3 */
void func_00572340(Job *j, DrawObjFull *o) {
    if (IS_HERE(o)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    func_005405F0(j->args[0], 0, j->player);
    func_005405F0(j->args[1], 0, j->player);
    func_00588E30(j);
}

/* ---- scenario 2 ("hellfire") ---- */

/* Kind 0xD: kind 1's shutter, without the map's bit. */
void func_005723E0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005723E0(Job *j) {
    Hows hows = D_0023A81C;
    RoomTask *t;
    s16 wait;
    s16 i;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        wait = FRAMES(240);
        LEAVES_START(j, hows, wait)
        func_001B6FD0(NULL, 0x19);
        break;
    case 1:
        if (W(j)->done == W(j)->n) {
            j->step++;
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 2:
        if (W(j)->done == W(j)->n * 2) {
            j->step++;
            func_001B6FD0(NULL, 0x1A);
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 3:
        if (W(j)->done >= W(j)->n * 3) {
            j->step++;
            j->unk9[0] = FRAMES(1200);
        }
        break;
    case 4:
        if ((s8)j->unk9[0] == 0) {
            j->step++;
            j->args[0] = 0x78;
            func_005403E0(j->args[0], 1);
        }
        j->unk9[0]--;
        break;
    case 5:
        func_00588E30(j);
        break;
    }
}
#endif

extern u8 D_006D5CC0[4][4];     /* the numbers by which of the scene's bits 33 to 35 is set */
extern u8 D_0023A820[2];        /* the letters of 0 */

s32 func_00572970(Job *j, u8 *n);
void func_005729D0(Job *j, s16 last, s8 off, s32 msg);
void func_00572B70(Job *j);
void func_00572BF0(Job *j);

/* Kind 0xE: a lock with four digits: event args[1] when it opens; flag args[0] while it is asked; args[4] its
   first message. */
void func_00572670(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00572670(Job *j) {
    s32 n;

    if ((US->unkBA0 & 0x20000) || func_00589C90() != 0) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step++;
        j->args[3] = 0x17;
        func_0058EB70(j->args[3], 0xFFFF);
        func_00574ED0(j, 1);
        DIAL(j)->digit[3] = 0;
        DIAL(j)->digit[2] = 0;
        DIAL(j)->digit[1] = 0;
        DIAL(j)->digit[0] = 0;
        DIAL(j)->at = 0;
        func_00572B70(j);
        func_00574C10(j->args[4], 1);
        break;
    case 1:
        if (func_00574F30(j, 2, 6) == 2) {
            func_00574C00(j->args[4] + 1, 1);
            func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
        } else {
            func_00574C10(j->args[4], 1);
        }
        break;
    case 2:
        func_005729D0(j, 9, 6, j->args[4] + 1);
        break;
    case 3:
        D_0048BF60.unkB9 = 3;
        n = 0;
        if (SCENE_BITS[1] & 2) {
            n = 1;
        }
        if (SCENE_BITS[1] & 4) {
            n = 2;
        }
        if (SCENE_BITS[1] & 8) {
            n = 3;
        }
        if (func_00572970(j, D_006D5CC0[n]) == 1) {
            func_005403E0(j->args[1], 1);
            func_0058EBC0();
            j->step = 4;
            j->wait = 0x78;
            func_001B6FD0(NULL, 0x4F);
            j->args[4] = 1;
            func_001B6FD0(NULL, 0xB9);
            func_005400E0(j->args[4], 60);
        } else {
            j->step = 5;
            j->args[4] = 0;
            func_005400E0(j->args[4], 60);
        }
        break;
    case 4:
        D_0048BF60.unkB9 = 3;
        if (--j->wait < 0) {
            func_00572BF0(j);
        }
        break;
    case 5:
    case 6:
        if (D_003AEF55[0] == 0x17) {
            func_0058EBC0();
        }
        func_00540CC0(US, 0);
        func_005405F0(j->args[0], 0, j->player);
        func_00588E30(j);
        break;
    }
}
#endif

/* Whether the number is `n`. */
s32 func_00572970(Job *j, u8 *n) {
    if (n[0] == (u8)DIAL(j)->digit[0] && n[1] == (u8)DIAL(j)->digit[1] && n[2] == (u8)DIAL(j)->digit[2]
        && n[3] == (u8)DIAL(j)->digit[3]) {
        return 1;
    }
    return 0;
}

/* The dial turned (digits 0 to last); given up: step off. */
void func_005729D0(Job *j, s16 last, s8 off, s32 msg);
#ifdef NON_MATCHING   /* first draft */
void func_005729D0(Job *j, s16 last, s8 off, s32 msg) {
    s16 *d;

    if (D_003063F8.pressed & 0xF) {
        func_001B6E80(0xB, 0);
    }
    if (D_003063F8.pressed & 1) {
        d = &DIAL(j)->digit[DIAL(j)->at];
        *d = *d >= last ? 0 : *d + 1;
    } else if (D_003063F8.pressed & 2) {
        d = &DIAL(j)->digit[DIAL(j)->at];
        *d = *d <= 0 ? last : *d - 1;
    } else if (D_003063E0.pressed & 4) {
        DIAL(j)->at = DIAL(j)->at <= 0 ? 0 : DIAL(j)->at - 1;
    } else if (D_003063E0.pressed & 8) {
        DIAL(j)->at = DIAL(j)->at >= 3 ? 3 : DIAL(j)->at + 1;
    } else if (D_0048BF60.unkC0 & 0x20) {
        j->step++;
        func_001B6E80(0xC, 0);
        return;
    } else if (D_0048BF60.unkC0 & 0x10) {
        j->step = off;
    }
    func_00572B70(j);
    func_00574C00(msg, 1);
    func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
}
#endif

/* The four digits' text: the one turned in colour. */
void func_00572B70(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00572B70(Job *j) {
    char *t = DIAL_TEXT;
    char *p;
    s32 i;
    s32 colour;
    u16 c;

    for (i = 0; i < 4; i++) {
        colour = 0x37;
        if (i == DIAL(j)->at) {
            colour = 0x31;
        }
        p = t + i * 6;
        p[8] = colour;
        c = (u16)((u16)(D_0023A820[0] << 8) | D_0023A820[1]) + (u8)DIAL(j)->digit[i];
        p[10] = c >> 8;
        p[11] = c;
    }
}
#endif

/* The lock is done: the camera back, our player let go. */
void func_00572BF0(Job *j) {
    if (j->args[3] != 0xFF) {
        CAMERA_BACK(j->args[3])
    }
    func_00540CC0(US, 0);
    func_005405F0(j->args[0], 0, j->player);
    func_00588E30(j);
}

extern u8 D_006D5E80[][4];      /* (0x16 rows: events 0x1F2 to 0x1F5 */
extern u8 D_006D5EC0[][4];      /* and 0x1F6 to 0x1F9) */

/* Kind 0xF: at the start: what is where in this game. */
void func_00572CB0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00572CB0(Job *j) {
    s16 k = func_001ADEF0(0) % 0x16;
    s16 r;

    j->args[0] = 0x1F2;
    func_005403E0(j->args[0], D_006D5E80[k][0]);
    j->args[0] = 0x1F3;
    func_005403E0(j->args[0], D_006D5E80[k][1]);
    j->args[0] = 0x1F4;
    func_005403E0(j->args[0], D_006D5E80[k][2]);
    j->args[0] = 0x1F5;
    func_005403E0(j->args[0], D_006D5E80[k][3]);
    j->args[0] = 0x1F6;
    func_005403E0(j->args[0], D_006D5EC0[k][0]);
    j->args[0] = 0x1F7;
    func_005403E0(j->args[0], D_006D5EC0[k][1]);
    j->args[0] = 0x1F8;
    func_005403E0(j->args[0], D_006D5EC0[k][2]);
    j->args[0] = 0x1F9;
    func_005403E0(j->args[0], D_006D5EC0[k][3]);
    j->args[0] = 0x5E;
    func_005405F0(j->args[0], 1, j->player);
    r = (func_001ADEF0(0) >> 6) % 4;
    if (r == 0) {
        func_005405F0(0x20, 1, j->player);
    }
    if (r == 1) {
        func_005405F0(0x21, 1, j->player);
    }
    if (r == 2) {
        func_005405F0(0x22, 1, j->player);
    }
    if (r == 3) {
        func_005405F0(0x23, 1, j->player);
    }
    func_00588E30(j);
}
#endif

extern Hows D_0023A824;

/* Kind 0x10: a door of two leaves (models args[2] on) that is beaten on: shakes until it can take no more, then
   event args[0]. */
void func_00572ED0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00572ED0(Job *j) {
    Hows hows;
    RoomTask *t;
    s16 i;

    *(s16 *)&hows = *(s16 *)&D_0023A824;
    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        for (i = 0; i < 2; i++) {
            if ((t = func_00543800(j, func_005D3990)) != NULL) {
                t->model = func_00551690(j->args[2] + i);
                t->how = hows.v[i];
                W(j)->task[i] = t;
                W(j)->n++;
            }
        }
        break;
    case 1:
        if (DOOR_LEFT(j) <= 0) {
            j->step++;
            break;
        }
        for (i = 0; i < 2; i++) {
            if (j->args[1] != DOOR_LEFT(j)) {
                W(j)->task[i]->go = 1;
                if (i == 1) {
                    func_001B6FD0(NULL, 0x8C);
                }
            }
        }
        j->args[1] = DOOR_LEFT(j);
        break;
    case 2:
        if (j->count == 0) {
            func_005403E0(j->args[0], 1);
            func_00588E30(j);
        }
        break;
    }
}
#endif

/* The sixteen lamps of the switchboard (room models' colours 3 to 18), a bit each: lit all of them opens it.
   Pressing one turns it and its neighbours. */
typedef struct {
    u16 start[8];       /* 0x00: how they are at first, by options.unkBA */
    u16 turns[16];      /* 0x10: which ones a lamp turns */
    u8 at[4][4];        /* 0x30: the lamps' places */
    u16 unk40;
    u16 lit;            /* 0x42 */
    u16 before;         /* 0x44: as they were */
    u16 mask;           /* 0x46: what the chosen one turns */
    u16 mask0;          /* 0x48 */
    u8 unk4A[2];
    s32 model;          /* 0x4C: the cursor */
    s32 part;           /* 0x50 */
    u16 timer;          /* 0x54 */
} Lamps;
#define L ((Lamps *)j->args)
#define LAMP_X (((s8 *)j->unk9)[0])
#define LAMP_Y (((s8 *)j->unk9)[1])
#define LAMPS_MTX ((Mat44 *)j->unk20)
#define OFF 0x88888888
#define ON 0xFFFFFFFF
#define LAMP_CHOSEN L->mask = L->turns[L->at[LAMP_Y][LAMP_X]];

/* The board goes dark: it is over in 60 ticks. */
#define LAMPS_DARK \
    j->step = 8; \
    func_005A7AB0(1, OFF); \
    func_005A7AB0(2, ON); \
    L->timer = 60; \
    func_001B6FD0(NULL, 0x9E);

/* Room model n is the cursor's, drawn from the job's matrix. */
#define CURSOR_TAKES(part_, model_) \
    part_ = func_00551690(model_); \
    *LAMPS_MTX = PART[part_]; \
    func_005A79E0(part_, LAMPS_MTX);

/* Kind 0x11: the switchboard. */
void func_00573120(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00573120(Job *j) {
    s16 i;
    u16 a;
    u16 b;

    if (US->unkBA0 & 0x20000) {
        j->step = 7;
    }
    if (D_0048AD90[15] & 0x8000) {
        j->step = 0xC;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->unk3 = 0xD;
        L->start[0] = 0;
        L->start[1] = 0;
        L->start[2] = 0x9009;
        L->start[3] = 0x6996;
        L->start[4] = 0x8241;
        L->start[5] = 0xF00F;
        L->start[6] = 0x6FF6;
        L->start[7] = 0xF99F;
        L->turns[0] = 0x13;
        L->turns[1] = 0x27;
        L->turns[2] = 0x4E;
        L->turns[3] = 0x8C;
        L->turns[4] = 0x131;
        L->turns[5] = 0x272;
        L->turns[6] = 0x4E4;
        L->turns[7] = 0x8C8;
        L->turns[8] = 0x1310;
        L->turns[9] = 0x2720;
        L->turns[10] = 0x4E40;
        L->turns[11] = 0x8C80;
        L->turns[12] = 0x3100;
        L->turns[13] = 0x7200;
        L->turns[14] = 0xE400;
        L->turns[15] = 0xC800;
        for (i = 0; i < 16; i++) {
            L->at[i >> 2][i & 3] = i;
        }
        func_005A7AF0();
        func_005A7AB0(1, ON);
        func_005A7AB0(2, OFF);
        break;
    case 1:
        j->step = 2;
        for (i = 0; i < 16; i++) {
            func_005A7AB0(i + 3, OFF);
        }
        break;
    case 2:
        if (SCENE_BITS[2] & 0x4000) {
            j->step = 3;
            j->shown = 0;
        }
        break;
    case 3:     /* they come up */
        i = D_0048BF60.unkBA * 2;
        L->lit = L->start[(s16)(i + (func_001ADEF0(0) & 1))];
        a = L->lit;
        if (++j->shown < 15) {
            for (i = 0; i < 16; i++) {
                if ((a & 1) == 1) {
                    func_005A7AB0(i + 3, (u32)j->shown * 0x11111111 + 0x11111111);
                } else {
                    func_005A7AB0(i + 3, OFF);
                }
                a >>= 1;
            }
        } else {
            j->step = 4;
        }
        break;
    case 4:
        j->step = 5;
        L->unk40 = 0;
        L->lit = 0;
        L->before = 0;
        LAMP_CHOSEN
        i = D_0048BF60.unkBA * 2;
        L->lit = L->start[(s16)(i + (func_001ADEF0(0) & 1))];
        L->mask0 = L->mask;
        L->timer = 900;
        a = L->lit;
        for (i = 0; i < 16; i++) {
            if ((a & 1) == 1) {
                func_005A7AB0(i + 3, ON);
            } else {
                func_005A7AB0(i + 3, OFF);
            }
            a >>= 1;
        }
        CURSOR_TAKES(L->part, L->model)
        break;
    case 5:
        if (--L->timer <= 0) {
            j->step = 0xB;
            func_001B6FD0(NULL, 0xCE);
            func_00574C00(0x20, 0x28);
            L->timer = 60;
            break;
        }
        if (D_0048AD90[15] & 0x8000) {
            LAMPS_DARK
        }
        if (L->lit == 0xFFFF) {
            LAMPS_DARK
            break;
        }
        if (D_003063E0.pressed & 1) {
            if (--LAMP_Y < 0) {
                LAMP_Y = 0;
            } else {
                func_001B6E80(0xB, 0);
            }
            LAMP_CHOSEN
        } else if (D_003063E0.pressed & 2) {
            if (++LAMP_Y >= 4) {
                LAMP_Y = 3;
            } else {
                func_001B6E80(0xB, 0);
            }
            LAMP_CHOSEN
        } else if (D_003063E0.pressed & 4) {
            if (--LAMP_X < 0) {
                LAMP_X = 0;
            } else {
                func_001B6E80(0xB, 0);
            }
            LAMP_CHOSEN
        } else if (D_003063E0.pressed & 8) {
            if (++LAMP_X >= 4) {
                LAMP_X = 3;
            } else {
                func_001B6E80(0xB, 0);
            }
            LAMP_CHOSEN
        }
        if (D_0048BF60.unkC0 & 0x20) {
            j->step = 9;
            j->shown = 0;
            L->before = L->lit;
            L->lit = L->lit ^ L->mask;
            func_001B6FD0(NULL, 0x9D);
        }
        if (D_0048BF60.unkC0 & 0x10) {
            j->step = 6;
            func_00574ED0(j, 1);
        }
        LAMPS_MTX->m[3][0] = PART[L->part].m[3][0];
        LAMPS_MTX->m[3][1] = PART[L->part].m[3][1] - (f32)(LAMP_Y * 8);
        LAMPS_MTX->m[3][2] = PART[L->part].m[3][2] + (f32)(LAMP_X * 12);
        LAMPS_MTX->m[3][3] = PART[L->part].m[3][3];
        break;
    case 6:
        func_00574F30(j, 7, 5);
        func_00574C10(9, 1);
        break;
    case 7:     /* back to where it waits */
        j->step = 0;
        j->shown = 0;
        LAMP_X = 0;
        LAMP_Y = 0;
        if (SCENE_BITS[2] & 0x4000) {
            func_005405F0(0x4E, 0, j->player);
            func_005405F0(0x4F, 1, j->player);
        }
        CURSOR_TAKES(L->part, L->model)
        break;
    case 8:
        if (--L->timer <= 0) {
            j->step = 10;
            func_001B6E80(0x9E, 0);
            func_005403E0(0x1EF, 1);
            func_005403E0(0x11C, 1);
        }
        break;
    case 9:     /* the turned ones fade over */
        if (++j->shown < 8) {
            a = L->lit;
            b = L->before;
            for (i = 0; i < 16; i++) {
                if ((a & 1) == 1) {
                    if ((b & 1) == 1) {
                        func_005A7AB0(i + 3, ON);
                    } else {
                        func_005A7AB0(i + 3, (u32)j->shown * 0x11111111 + OFF);
                    }
                } else if ((b & 1) == 1) {
                    func_005A7AB0(i + 3, ON - (u32)j->shown * 0x11111111);
                } else {
                    func_005A7AB0(i + 3, OFF);
                }
                a >>= 1;
                b >>= 1;
            }
        } else {
            j->step = 5;
        }
        break;
    case 10:
        func_00588E30(j);
        break;
    case 11:
        if (--L->timer <= 0) {
            j->step = 7;
        }
        break;
    case 12:    /* it was done already */
        j->step = 10;
        func_005A7AF0();
        func_005A7AB0(1, OFF);
        func_005A7AB0(2, ON);
        for (i = 0; i < 16; i++) {
            func_005A7AB0(i + 3, ON);
        }
        break;
    case 13:
        j->step = 7;
        break;
    }
}
#endif
#undef L

/* Kind 0x13: once the scene's bit args[1] is set, one time in 16 something falls (flag 0x32 or 0x33, by
   args[4]). */
void func_00573DE0(Job *j) {
    s16 r;

    switch (j->step) {
    case 0:
        j->step++;
        break;
    case 1:
        if (BIT(SCENE_BITS, j->args[1])) {
            r = func_001ADEF0(1) % 16;
            if (r == 1) {
                j->step++;
                if (j->args[4] == 8) {
                    func_001B6FD0(NULL, (func_001ADEF0(1) & 1) + 0x85);
                    func_005405F0(0x32, 1, j->player);
                }
                if (j->args[4] == 0x12) {
                    func_001B6FD0(NULL, (func_001ADEF0(1) & 1) + 0x85);
                    func_005405F0(0x33, 1, j->player);
                }
            } else {
                j->step++;
            }
        }
        break;
    case 2:
        func_00588E30(j);
        break;
    }
}

extern Vec3 D_006D5F00;
extern Vec3 D_006D5F0C;
extern f32 D_00239CF0;
extern f32 D_00239D64;
extern f32 D_00239D7C;

/* Kind 0x14: the same with a model (args[2]) that comes down, and its dust when it lands. */
void func_00573F40(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00573F40(Job *j) {
    RoomTask *t;
    Obj250L *p;
    s16 r;

    switch (j->step) {
    case 0:
        j->step++;
        W(j)->n = 0;
        W(j)->done = 0;
        j->args[1] = DOOR_LEFT(j);
        if ((t = func_00543800(j, func_005D41D0)) != NULL) {
            t->model = func_00551690(j->args[2]);
            W(j)->task[0] = t;
            W(j)->n++;
        }
        break;
    case 1:
        if (j->args[4] == 0xB && (D_0048AD90[3] & 0x10000000)) {
            r = func_001ADEF0(1) % 16;
            if (r == 1) {
                j->step++;
                W(j)->task[0]->go = 1;
                W(j)->task[0]->how = 0x7D;
            } else {
                j->step++;
            }
        } else if (j->args[4] == 0xC && (D_0048AD90[3] & 0x40000000)) {
            r = func_001ADEF0(1) % 16;
            if (r == 1) {
                j->step++;
                W(j)->task[0]->go = 1;
                W(j)->task[0]->how = 0x7F;
            } else {
                j->step++;
            }
        }
        break;
    case 2:
        if (D_0048AD90[3] & 0x20000000) {
            j->step++;
            p = func_00620DB0(NULL, &D_006D5F00.x, 2, 0x61, 0, 0x1A1D3, func_00622660);
            if (p != NULL) {
                func_00621770(p, D_00239D64, D_00239CF0, D_00239D7C);
            }
        } else if (D_0048AD90[3] & 0x80000000) {
            j->step++;
            p = func_00620DB0(NULL, &D_006D5F0C.x, 2, 0x61, 0, 0x1A1D3, func_00622660);
            if (p != NULL) {
                func_00621770(p, D_00239D64, D_00239CF0, D_00239D7C);
            }
        }
        break;
    case 3:
        if (j->count == 0) {
            func_005403E0(j->args[0], 1);
            func_00588E30(j);
        }
        break;
    }
}
#endif

/* A dial of ten places: three numbers in a row. */
typedef struct {
    u8 unk0[0x10];
    s16 codes[8][3];    /* 0x10: two for each of the scene's bits 32 to 35 */
    s16 code[3];        /* 0x40: this game's */
    u16 n;              /* 0x46: numbers dialled */
    u8 at;              /* 0x48: where it points */
    u8 right;           /* 0x49: how many were right */
    u16 timer;          /* 0x4A */
    s32 part;           /* 0x4C: its room model */
} Knob;
#define K ((Knob *)j->args)
#define KNOB_CODE(i, a, b, c) K->codes[i][0] = a; K->codes[i][1] = b; K->codes[i][2] = c;

/* Kind 0x15: the dial: event 0x1EE when it opens. */
void func_00574210(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00574210(Job *j) {
    Mat44 m;
    s16 k;
    s32 i;

    if ((US->unkBA0 & 0x20000) || func_00589C90() != 0) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        KNOB_CODE(0, 3, 2, 7)
        KNOB_CODE(1, 3, 2, 7)
        KNOB_CODE(2, 9, 8, 0)
        KNOB_CODE(3, 9, 8, 0)
        KNOB_CODE(4, 1, 0, 4)
        KNOB_CODE(5, 1, 0, 4)
        KNOB_CODE(6, 6, 6, 5)
        KNOB_CODE(7, 6, 6, 5)
        K->at = 0;
        break;
    case 1:
        if (SCENE_BITS[2] & 0x40) {
            j->step = 3;
        }
        break;
    case 3:
        j->step = 4;
        k = 0;
        if (SCENE_BITS[1] & 1) {
            k = 0;
        }
        if (SCENE_BITS[1] & 2) {
            k = 2;
        }
        if (SCENE_BITS[1] & 4) {
            k = 4;
        }
        if (SCENE_BITS[1] & 8) {
            k = 6;
        }
        k += func_001ADEF0(0) & 1;
        K->code[0] = K->codes[k][0];
        K->code[1] = K->codes[k][1];
        K->code[2] = K->codes[k][2];
        K->at = 0;
        K->timer = 9000;
        CURSOR_TAKES(K->part, j->args[3])
        break;
    case 4:
        if (--K->timer <= 0) {
            j->step = 6;
            break;
        }
        if (D_0048AD90[15] & 0x4000) {
            j->step = 7;
            K->timer = 60;
            func_001B6FD0(NULL, 0x9B);
            break;
        }
        if (K->n == 3) {
            if (K->right == 3) {
                j->step = 7;
                K->timer = 60;
                func_001B6FD0(NULL, 0x9B);
            } else {
                j->step = 6;
                func_00574C40(0x21, 0x28, 4);
            }
            break;
        }
        if (D_003063E0.pressed & 4) {
            K->at--;
            if (K->at >= 10) {
                K->at = 9;
            }
            func_001B6FD0(NULL, 0xBA);
        } else if (D_003063E0.pressed & 8) {
            K->at++;
            if (K->at >= 10) {
                K->at = 0;
            }
            func_001B6FD0(NULL, 0xBA);
        }
        if (D_0048BF60.unkC0 & 0x20) {
            j->step = 8;
            K->timer = 0x28;
            if (K->code[K->n] == K->at) {
                K->right++;
            }
            K->n++;
            func_001B6FD0(NULL, 0xBB);
        }
        if (D_0048BF60.unkC0 & 0x10) {
            j->step = 5;
            func_00574ED0(j, 1);
        }
        func_00340310(0, 0, (s32)(0.5f + 65536.0f * (f32)(K->at * 36) / 360.0f), m.m[0]);
        func_00190D50(LAMPS_MTX->m[0], PART[K->part].m[0], m.m[0]);
        LAMPS_MTX->m[3][0] = PART[K->part].m[3][0];
        LAMPS_MTX->m[3][1] = PART[K->part].m[3][1];
        LAMPS_MTX->m[3][2] = PART[K->part].m[3][2];
        LAMPS_MTX->m[3][3] = PART[K->part].m[3][3];
        break;
    case 5:
        func_00574F30(j, 6, 4);
        func_00574C10(0x1F, 1);
        break;
    case 6:     /* back to where it waits */
        j->step = 0;
        K->n = 0;
        K->right = 0;
        for (i = 1; i <= 10; i++) {
            K->part = func_00551690(i);
            D_00470090.partFlags[K->part] &= 0x7F;
        }
        if (SCENE_BITS[2] & 0x40) {
            func_005405F0(0x46, 0, j->player);
            func_005405F0(0x47, 1, j->player);
        }
        break;
    case 7:
        if (--K->timer <= 0) {
            j->step = 9;
            func_005403E0(0x1EE, 1);
            func_005405F0(0x6E, 1, j->player);
        }
        break;
    case 8:     /* the number it points at blinks */
        if (--K->timer == 0) {
            j->step = 4;
            D_00470090.partFlags[13] &= 0x7F;
        } else if (K->timer < 0x28) {
            D_00470090.partFlags[13] |= 0x80;
            if (K->timer == 0x25) {
                D_00470090.partFlags[K->at + 2] |= 0x80;
            }
            if (K->timer == 3) {
                D_00470090.partFlags[K->at + 2] &= 0x7F;
            }
        }
        break;
    case 9:
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 0x16: two sounds after flag 0x6D (event 109). */
void func_005749E0(Job *j) {
    switch (j->step) {
    case 0:
        if (D_0048AD90[3] & 0x2000) {
            j->step++;
        }
        break;
    case 1:
        j->step++;
        j->unk5 = 20;
        func_001B6FD0(NULL, 0x35);
        break;
    case 2:
        if (--*(s8 *)&j->unk5 <= 0) {
            j->step++;
            func_001B6FD0(NULL, 0x36);
        }
        break;
    case 3:
        func_00588E30(j);
        break;
    }
}

/* Kind 0x17: the fires of rooms 0x2F and 0x29. */
void func_00574AB0(Job *j) {
    switch (j->step) {
    case 0:
        if (j->args[4] == 0x2F) {
            func_005AF5A0(1, 0x12D);
        }
        if (j->args[4] == 0x29) {
            if (j->args[3] == 0) {
                func_005AF5A0(0, 0x130);
            }
            if (j->args[3] == 1) {
                func_005AF5A0(2, 0x131);
            }
        }
        func_00588E30(j);
        break;
    }
}

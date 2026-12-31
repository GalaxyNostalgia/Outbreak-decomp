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
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "room.h"

#define SCENE_BITS ((u32 *)&D_0048AC10)

/* GAME.BIN: scenario 5's jobs ("decisions, decisions"; D_00708230 lists them by kind): the lift's doors, the
   lift's choice of floor, the lamps' board, the water that rises, the lock with four digits, the machine with three valves, the
   dials, the two charges. */

extern Ctrl D_003063E0;         /* player 1's pad */
extern Ctrl D_003063F8;         /* the same with repeat */
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048AE9C[];        /* what is drawn how */
extern s16 D_00472F90[][0x18];  /* what each room's doors can still take */
extern Mat44 D_00474DC0[];      /* the room models' matrices, as the room has them */
extern u8 *D_0023BDDC;          /* the room's things */
extern s32 D_0023BE14;          /* how many players */

s32 func_001AF4D0(void);
u16 func_001ADEF0(s32 which);
void func_001B6E80(s32 id, s32 bank);
void func_001B6FD0(void *pos, s32 se);
void func_001B70B0(void *pos, s32 se);
void func_001B3720(s32 a, s32 x, s32 y, s32 timer, s32 h, char *text);
char *func_001C0020(s32 id);
u32 func_001918C0(f32 rad);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_0018F7C0(f32 *m);
void func_0018FAB0(f32 *v, u32 a);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
f32 func_00341850(f32 x);
void func_00540370(u32 id);
void func_005400E0(u16 id, s32 timer);
void func_005403E0(s32 id, u8 arg);
void func_005405F0(u32 id, s32 on, u8 player);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
u8 func_00551690(u8 model);
Zone *func_00551950(u8 n);
void func_00552800(void *owner, f32 *m, f32 *pos, u8 k);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
s8 func_00574F30(Job *j, s8 yes, s8 no);
void func_00588E30(Job *j);
s32 func_00589C90(void);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);
void func_005910F0(Zone *z);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005A7AB0(u8 k, u32 colour);
void func_005A7AF0(void);
s32 func_005AC010(Zone *z, const f32 *pos);
void func_005AC1C0(s32 n);
void func_005AC1F0(s32 n);
void func_005AE290(f32 *pos, s16 heading);
void func_005AE310(f32 *pos, s16 heading, s32 how);
void func_005AE470(f32 *pos, s16 heading, s32 se);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
ret_u8 func_00634640(DrawObjFull *p, s32 a);
void func_00637BD0(DrawObjFull *o, f32 *to);
void func_006383C0(DrawObjFull *o);
void func_006804C0(f32 *pos);
void func_006AE930(void);
void func_00829640(f32 *out, DrawObjFull *o);

/* What these jobs keep behind their arguments. */
typedef struct {
    s32 arg[5];
    RoomTask *task[2];  /* 0x14 */
    u8 n;               /* 0x1C: tasks started */
    u8 done;            /* 0x1D: how often one of them ended a step */
} Work5;
#define W(j) ((Work5 *)(j)->args)

#define KNOB_MTX ((Mat44 *)(j)->unk20)

#define DOOR_LEFT(j) (D_00472F90[(j)->args[3]][(j)->args[4]])
#define LAST_LEFT(j) (DIAL(j)->digit[3])

/* Room model n (its part is kept in the job) goes, or is seen again. */
#define HIDE(n) \
    K->part = func_00551690(n); \
    D_00470090.partFlags[K->part] |= 0x80;
#define SHOW(n) \
    K->part = func_00551690(n); \
    D_00470090.partFlags[K->part] &= 0x7F;

/* Starts task fn for room model n (t: the task, or NULL). */
#define TASK_FOR(t, fn, n) \
    if ((t = func_00543800(j, fn)) != NULL) { \
        t->model = func_00551690(n); \
    }

/* The angle of `deg` degrees (0 up). */
#define DEGREES(deg) ((s32)(0.5f + 65536.0f * (f32)((deg) & 0xFFFF) / 360.0f))

/* ---- the tasks ---- */

extern CurveKey *D_0023B320[];
extern CurveKey *D_0023B328[];
extern CurveKey *D_0023B330;
extern CurveKey *D_0023B334;
extern CurveKey *D_0023B338;
extern CurveKey *D_0023B33C;
extern u16 D_0023B358[];
extern f32 D_007081F8[];
extern u16 *D_00708208[];
extern f32 D_00239DC4;

/* A leaf of the lift's door: along its own x by curve `how`, waits, and back by the next; tells its job of each. */
void func_006C6240(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C6240(RoomTask *t) {
    CurveKey *k;
    f32 v[4];
    f32 to[4];
    f32 f;
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
        t->key = 0;
        TASK_TAKES(t)
        func_001B6FD0(PART[t->model].m[3], 0x19);
        break;
    case 1:
    case 3:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            CURVE_STEP(t, D_0023B320[t->how], k, f)
            if (k[1].frame < 0) {
                t->step++;
                if (t->job != NULL) {
                    W(t->job)->done++;
                }
            }
            v[0] = f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            func_001913A0(to, v, t->mat.m[0]);
            t->mat.m[3][0] = PART[t->model].m[3][0] + to[0];
            t->mat.m[3][2] = PART[t->model].m[3][2] + to[2];
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            if (t->job != NULL) {
                W(t->job)->done++;
            }
            func_001B6FD0(PART[t->model].m[3], 0x1A);
            t->step++;
            t->frame = 0;
            t->key = 0;
            t->how++;
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            if (W(t->job)->task[i] == t) {
                W(t->job)->task[i] = NULL;
            }
        }
        func_005A7A60(t->model);
        func_005436F0(t);
        break;
    }
}
#endif

/* What a valve sets off: turns about its y, 10 degrees a tick. */
void func_006C6550(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C6550(RoomTask *t) {
    Mat44 m;
    f32 *turn = &FIELD(t, f32, 0x80);   /* the angle, and how much a tick */
    s8 i;

    switch (t->step) {
    case 0:
        t->step++;
        turn[0] = -12.0f;
        turn[1] = -10.0f;
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            turn[0] += turn[1];
            func_00340310(0, DEGREES((s32)func_00341850(turn[0])), 0, m.m[0]);
            func_00190D50(t->mat.m[0], PART[t->model].m[0], m.m[0]);
            TASK_PLACE(t, , , )
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* Up or down by curve c, and it stays there. */
#define TASK_RISES(t, c, first, dx, dy) \
    CurveKey *k; \
    f32 f; \
    s8 i; \
\
    switch ((t)->step) { \
    case 0: \
        (t)->step++; \
        (t)->frame = 0; \
        (t)->key = 0; \
        first \
        TASK_TAKES(t) \
        break; \
    case 1: \
        for (i = 0; i < D_00306590.unkC + 1; i++) { \
            CURVE_STEP(t, c, k, f) \
            if (k[1].frame < 0) { \
                (t)->step++; \
            } \
            TASK_PLACE(t, dx, dy, ) \
        } \
        break; \
    case 2: \
        TASK_ENDS(t) \
        break; \
    }

/* The machine's level. */
void func_006C67F0(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C67F0(RoomTask *t) {
    TASK_RISES(t, D_0023B328[t->how], , , + f)
}
#endif

/* The bars that go down. */
void func_006C6A20(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C6A20(RoomTask *t) {
    TASK_RISES(t, D_0023B330, func_001B6FD0(NULL, 0xAA);, , + f)
}
#endif

/* The safe's door: opens about its y (event 0x86). */
void func_006C6C50(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C6C50(RoomTask *t) {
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
        func_005403E0(0x86, 1);
        func_001B6FD0(NULL, 0xA7);
        TASK_TAKES(t)
        break;
    case 1:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            CURVE_STEP(t, D_0023B334, k, f)
            if (k[1].frame < 0) {
                t->step++;
            }
            func_00340310(0, func_001918C0(f), 0, m.m[0]);
            func_0018F7C0(t->mat.m[0]);
            func_00190D50(t->mat.m[0], PART[t->model].m[0], m.m[0]);
            TASK_PLACE(t, , , )
        }
        break;
    case 2:
        TASK_ENDS(t)
        break;
    }
}
#endif

/* Its bolt: along x. */
void func_006C6ED0(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C6ED0(RoomTask *t) {
    TASK_RISES(t, D_0023B338, t->how = 3;, + f, )
}
#endif

/* A button that is pressed. */
void func_006C7100(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C7100(RoomTask *t) {
    TASK_RISES(t, D_0023B33C, t->how = 3; func_001B6FD0(NULL, 0xB2);, , + f)
}
#endif

/* What the job of kind 0xF turns (the first one) and lets down, all by its unkE and its height. */
#define DOWN_AT(j) (FIELD(j, f32, 0x54))
void func_006C7330(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C7330(RoomTask *t) {
    Job *j = t->job;

    switch (t->step) {
    case 0:
        t->step++;
        func_005A79E0(t->model, &t->mat);
        t->frame = 0;
        /* fallthrough */
    case 1:
        if (t->how == 0 && j->unkE != 0) {
            if (j->unkE == 1) {
                t->frame += 0x100;
            } else if (j->unkE == 2) {
                t->frame -= 0x100;
            }
        }
        func_00340310(0, t->frame, 0, t->mat.m[0]);
        t->mat.m[3][0] = PART[t->model].m[3][0];
        t->mat.m[3][1] = DOWN_AT(j) + PART[t->model].m[3][1];
        t->mat.m[3][2] = PART[t->model].m[3][2];
        if (j->unkE == 0xFF) {
            t->step++;
        }
        break;
    case 2:
        func_005A7A60(t->model);
        func_005436F0(t);
        break;
    }
}
#endif

/* The room's thing number n (0 none). */
#define THING_NUMBERED(p, n) \
    for (p = D_0023BDDC; p != NULL; p = FIELD(p, u8 *, 0x1C)) { \
        if ((s8)p[0] != 0 && p[0x30] == (n)) { \
            break; \
        } \
    }
#define TASK_THING(t) FIELD(t, u8 *, 0x24)
#define WAS_AT(t) FIELD(t, f32, 0x74)
#define WATER_AT(t) FIELD(t, f32, 0x70)

/* Splashes when thing D_00708208[unk5][how] goes under the water. */
void func_006C7490(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C7490(RoomTask *t) {
    f32 v[4];
    u8 *p;

    switch (t->step) {
    case 0:
        THING_NUMBERED(p, D_00708208[t->unk5][t->how])
        if (p == NULL) {
            t->step = 2;
            return;
        }
        TASK_THING(t) = p;
        WAS_AT(t) = FIELD(p, f32, 0x3C);
        t->step++;
        WATER_AT(t) = D_007081F8[t->unk5];
        /* fallthrough */
    case 1:
        p = TASK_THING(t);
        func_0018FAB0(v, FIELD(p, u32, 0x1F0));
        v[0] += FIELD(p, f32, 0x38);
        v[1] += FIELD(p, f32, 0x3C);
        v[2] += FIELD(p, f32, 0x40);
        if (FIELD(p, f32, 0x3C) <= WATER_AT(t) && !(WAS_AT(t) <= WATER_AT(t))) {
            if (func_001ADEF0(1) & 1) {
                func_001B6FD0(v, 0x2E);
            } else {
                func_001B6FD0(v, 0x2F);
            }
        }
        WAS_AT(t) = FIELD(p, f32, 0x3C);
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#endif

/* The sounds of thing D_0023B358[how] each time it starts over. */
void func_006C7630(RoomTask *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C7630(RoomTask *t) {
    f32 v[4];
    u8 *p;

    switch (t->step) {
    case 0:
        THING_NUMBERED(p, D_0023B358[t->how])
        if (p == NULL) {
            t->step = 2;
            return;
        }
        TASK_THING(t) = p;
        t->step++;
        /* fallthrough */
    case 1:
        p = TASK_THING(t);
        func_0018FAB0(v, FIELD(p, u32, 0x1F0));
        if (!(FIELD(p, f32, 0x214) < D_00239DC4)) {
            if (func_001ADEF0(1) & 1) {
                func_001B6FD0(v, 0x39);
            } else {
                func_001B6FD0(v, 0x3A);
            }
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#endif

/* ---- by kind ---- */

extern void (*D_00708230[])(Job *j);
extern void (*D_00708290[])(Job *j);    /* for the other players' (online) */

/* Scenario 5's jobs. */
void func_006C7740(Job *j) {
    if (func_001AF4D0() == 1 && j->player != 0) {
        D_00708290[j->kind](j);
    } else {
        D_00708230[j->kind](j);
    }
}

/* The leaves let go of (a leaf that couldn't be started counts as done). */
#define LEAVES_LEFT_OUT(j) \
    for (i = 0; i < 2; i++) { \
        if (W(j)->task[i] == NULL) { \
            W(j)->done++; \
        } \
    }

/* Kind 0: the lift's door (models args[2], args[2] + 1) opens and shuts: map bit args[3] while it is open, flag
   args[1] while it moves; the scene's bit args[4] ends it at once. */
void func_006C77D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C77D0(Job *j) {
    RoomTask *t;
    s16 wait;
    s16 i;

    switch (j->step) {
    case 0:
        j->step = 1;
        W(j)->n = 0;
        W(j)->done = 0;
        wait = FRAMES(240);
        for (i = 0; i < 2; i++) {
            if ((t = func_00543800(j, func_006C6240)) != NULL) {
                t->model = func_00551690(W(j)->arg[2] + i);
                t->wait = wait;
                W(j)->task[i] = t;
                W(j)->n++;
            } else {
                W(j)->task[i] = NULL;
            }
        }
        func_005405F0(j->args[1], 1, j->player);
        j->unk3 = 6;
        return;
    case 1:
        if (W(j)->done == W(j)->n) {
            j->step = 2;
            func_005AC1F0(j->args[3]);
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 2:
        if (W(j)->done == W(j)->n * 2) {
            j->step = 3;
            func_005AC1C0(j->args[3]);
            LEAVES_LEFT_OUT(j)
        }
        break;
    case 3:
        if (W(j)->done >= W(j)->n * 3) {
            j->step = 4;
            j->unk9[0] = FRAMES(1200);
        }
        break;
    case 4:
        if ((s8)j->unk9[0] == 0) {
            j->step = 5;
        }
        j->unk9[0]--;
        break;
    case 5:
        func_005405F0(j->args[1], 0, j->player);
        func_00588E30(j);
        return;
    case 6:
        func_005AC1C0(j->args[3]);
        func_005405F0(j->args[1], 0, j->player);
        func_00588E30(j);
        return;
    }
    if (BIT(SCENE_BITS, j->args[4])) {
        func_005AC1C0(j->args[3]);
        func_005405F0(j->args[1], 0, j->player);
        for (i = 0; i < 2; i++) {
            if (W(j)->task[i] != NULL) {
                W(j)->task[i]->step = 0x63;
                W(j)->task[i] = NULL;
            }
        }
        func_00588E30(j);
    }
}
#endif

/* The lift's seven stops (rooms 36, 76, 78 and 94: B4F, B2F, 1F, 3F; the others repeat 36). */
typedef struct {
    u16 room;
    u16 zone;
    u16 model;          /* 0x4: the first of its signs */
} Hole;
extern Hole D_007082F0[7];
extern u8 D_0023B360[];         /* the camera set for each */
extern u8 D_0023B368[8];        /* their names' messages; [7] "nowhere" */
extern char D_0070E0C0[];       /* the text's start */

/* The one in this room. */
#define HOLE_HERE(i) \
    for (i = 0; i < 7; i++) { \
        if (D_00306590.unk1C == D_007082F0[i].room) { \
            break; \
        } \
    }
/* The signs of those that aren't open yet are dark. */
#define SIGN_DARK(i) func_005A7AB0(i + D_007082F0[j->args[0]].model, 0xFF808080);

s32 sprintf(char *s, const char *f, ...);
u32 strlen(const char *s);

/* Kind 1: in the lift: where to. Flag args[2] when we go, message args[1] when we don't. unk74 lists the open ones,
   `wait` is the chosen one. */
void func_006C7B30(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C7B30(Job *j) {
    char buf[0x5C];
    char *text;
    char *d;
    char *s;
    DrawObjFull *us;
    Zone *z;
    s16 was;
    s32 i;
    s32 k;
    s32 n;

    D_0048BF60.unkB9 = 7;
    us = US;
    if (j->step != 0 && j->timer != D_00306590.unk1C) {
        func_00588E30(j);
        return;
    }
    switch (j->step) {
    case 0:
        HOLE_HERE(i)
        func_006AE930();
        func_00637BD0(us, &FIELD(func_00551950(D_007082F0[i].zone), f32, 0x4C));
        func_00540CC0(us, 0x29);
        func_0058EB70(D_0023B360[j->args[0]], 0xFFFE);
        j->step = 1;
        j->unk5 = 3;
        j->wait = 0;
        j->unkE = 0;
        j->timer = D_00306590.unk1C;
        j->unk3 = 8;
        func_005A7AF0();
        for (i = 0; i < 7; i++) {
            if (BIT(SCENE_BITS, i + 0x10)) {
                if (D_00306590.unk1C != D_007082F0[i].room) {
                    j->unk74[j->unkE] = i;
                    j->unkE++;
                }
            } else {
                SIGN_DARK(i)
            }
        }
        /* fallthrough */
    case 1:
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, func_001C0020(0xE));
        j->wait++;
        if (!(D_003063E0.cur & 0xF) || j->wait >= 0x1F) {
            j->unk5 = 3;
            j->step = 3;
            j->wait = 0;
        }
        break;
    case 3:
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, func_001C0020(0xE));
        was = j->wait;
        if (D_003063F8.pressed & 4) {
            j->wait = was - 1;
        }
        if (D_003063F8.pressed & 8) {
            j->wait++;
        }
        if (j->wait != was) {
            func_001B6E80(0xB, 0);
        }
        j->wait = j->wait < 0 ? 0 : (j->unkE >= j->wait ? j->wait : j->unkE);
        if (D_0048BF60.unkC0 & 0x20) {
            if (j->wait == j->unkE) {
                j->unk5 = 5;
                j->step = 5;
            } else {
                j->unk5 = 4;
                j->step = 4;
            }
        } else if (D_0048BF60.unkC0 & 0x10) {
            j->unk5 = 5;
            j->step = 5;
        }
        d = buf;
        sprintf(d, D_0070E0C0);
        d += strlen(d);
        for (i = 0; i < j->unkE + 1; i++) {
            if (i == j->unkE) {
                s = func_001C0020(D_0023B368[7]);
            } else {
                s = func_001C0020(D_0023B368[j->unk74[i]]);
            }
            n = strlen(s);
            for (k = 0; k < n; k++) {
                *d = *s;
                s++;
                d++;
                if (j->wait == i && k == 2) {
                    d[-1] = 0x31;       /* (its colour) */
                }
            }
        }
        *d = 0;
        text = buf;
        func_00574D30(&text, 1, 1, 0x50, 0x198);
        break;
    case 4:
        HOLE_HERE(i)
        z = func_00551950(D_007082F0[i].zone);
        FIELD(z, s32, 0x44) = D_007082F0[j->unk74[j->wait]].room;
        FIELD(z, s32, 0x48) = D_007082F0[j->unk74[j->wait]].zone;
        FIELD(z, DrawObjFull *, 0x34) = us;
        FIELD(z, u8, 0x3E) = FIELD(z, u8, 0x31);
        func_005405F0(j->args[2], 1, j->player);
        func_005910F0(z);
        func_001B6FD0(NULL, 0x87);
        j->unk5 = 7;
        j->step = 7;
        break;
    case 5:
        HOLE_HERE(i)
        z = func_00551950(D_007082F0[i].zone);
        us->unkAC8 = FIELD(z, s32, 0x58);
        us->unk92 = us->unkAC8;
        us->unkABC[0] = FIELD(z, f32, 0x4C);
        us->unkABC[1] = FIELD(z, f32, 0x50);
        us->unkABC[2] = FIELD(z, f32, 0x54);
        us->unkACC = (f32)FIELD(z, u32, 0x70);
        us->unkAEA = 0;
        func_00540CC0(us, 0x1D);
        func_006383C0(us);
        D_003AEF56[0] = 0;
        func_00540370(j->args[1]);
        j->unk5 = 6;
        j->step = 6;
        break;
    case 6:
        if (us->act[0] != 1 || us->act[1] != 0x61) {
            func_00588E30(j);
        }
        break;
    case 8:
        j->step = 2;
        j->unk3 = 8;
        break;
    case 2:
        j->step = (s8)j->unk5;
        if ((s8)j->unk5 == 3) {
            func_0058EB70(D_0023B360[j->args[0]], 0xFFFE);
            func_005A7AF0();
            for (i = 0; i < 7; i++) {
                if (!BIT(SCENE_BITS, i + 0x10)) {
                    SIGN_DARK(i)
                }
            }
        }
        if ((s8)j->unk5 != 6) {
            func_00540CC0(us, 0x29);
        }
        break;
    }
}
#endif

/* Kind 2: nothing. */
void func_006C82E0(Job *j) {
    func_00588E30(j);
}

/* Kind 3: args[2] lamps that flicker (each two models from args[3] on: the lamp, its light) once event flag 15 is
   set. */
void func_006C82F0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C82F0(Job *j) {
    s16 (*left)[3] = K->codes;      /* ticks until it changes */
    u32 i;

    switch (j->step) {
    case 0:
        if (!(D_0048AD90[0] & 0x8000)) {
            for (i = 0; i < (u32)j->args[2]; i++) {
                HIDE(j->args[3] + i * 2)
                HIDE(j->args[3] + 1 + i * 2)
            }
            return;
        }
        for (i = 0; i < (u32)j->args[2]; i++) {
            SHOW(j->args[3] + i * 2)
            SHOW(j->args[3] + 1 + i * 2)
            left[i][0] = func_001ADEF0(1) % 8;
        }
        j->step = 1;
        break;
    case 1:
        for (i = 0; i < (u32)j->args[2]; i++) {
            if (left[i][0] == 0) {
                left[i][0] = 8;
            }
            K->part = func_00551690(j->args[3] + 1 + i * 2);
            if (left[i][0] < 5) {
                D_00470090.partFlags[K->part] &= 0x7F;
                left[i][0]--;
            } else if (left[i][0] < 9) {
                D_00470090.partFlags[K->part] |= 0x80;
                left[i][0]--;
            }
        }
        break;
    }
}
#endif

#define L ((Lamps *)j->args)
#define LAMPS_START(i, v) L->start[i] = v;
#define LAMP_TURNS(i, v) L->turns[i] = v;

/* Kind 4: the lamps' board, as hellfire's (jobs01.c func_00573120): event 0x5E when all sixteen are lit. */
void func_006C8560(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C8560(Job *j) {
    s16 i;
    u16 a;
    u16 b;

    if (US->unkBA0 & GAME(0x20000, 0x4000000)) {
        j->step = 7;
    }
    if (D_0048AD90[2] & 0x40000000) {
        j->step = 0xC;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        j->unk3 = 0xD;
        LAMPS_START(0, 0x33CC)
        LAMPS_START(1, 0xF99F)
        LAMPS_START(2, 0x9009)
        LAMPS_START(3, 0x4422)
        LAMPS_START(4, 0x300C)
        LAMPS_START(5, 0xE22)
        LAMPS_START(6, 0)
        LAMPS_START(7, 0x810)
        LAMP_TURNS(0, 0x21)
        LAMP_TURNS(1, 0x52)
        LAMP_TURNS(2, 0xA4)
        LAMP_TURNS(3, 0x48)
        LAMP_TURNS(4, 0x212)
        LAMP_TURNS(5, 0x525)
        LAMP_TURNS(6, 0xA4A)
        LAMP_TURNS(7, 0x484)
        LAMP_TURNS(8, 0x2120)
        LAMP_TURNS(9, 0x5250)
        LAMP_TURNS(10, 0xA4A0)
        LAMP_TURNS(11, 0x4840)
        LAMP_TURNS(12, 0x1200)
        LAMP_TURNS(13, 0x2500)
        LAMP_TURNS(14, 0x4A00)
        LAMP_TURNS(15, 0x8400)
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
        if (SCENE_BITS[0] & 0x20000000) {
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
            func_00574C00(0x17, 0x28);
            L->timer = 60;
            break;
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
        LAMPS_MTX->m[3][2] = PART[L->part].m[3][2] + (f32)(LAMP_X * -12);
        LAMPS_MTX->m[3][3] = PART[L->part].m[3][3];
        break;
    case 6:
        func_00574F30(j, 7, 5);
        func_00574C10(0x46, 1);
        break;
    case 7:     /* back to where it waits */
        j->step = 0;
        j->shown = 0;
        LAMP_X = 0;
        LAMP_Y = 0;
        if (SCENE_BITS[0] & 0x20000000) {
            func_005405F0(0x1D, 0, j->player);
            func_005405F0(0x1E, 1, j->player);
        }
        CURSOR_TAKES(L->part, L->model)
        break;
    case 8:
        if (--L->timer <= 0) {
            j->step = 10;
            func_005403E0(0x5E, 1);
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

/* The room's things (not kind 0x1A) move up and down with it. */
#define THINGS_AT(p, h) \
    for (p = D_0023BDDC; p != NULL; p = FIELD(p, u8 *, 0x1C)) { \
        if (p[5] != 0x1A && (s8)p[0] != 0 && (s8)p[1] != 0) { \
            FIELD(p, f32, 0x3C) = FIELD(p, f32, 0xC4) + (f32)(h); \
        } \
    }

/* Kind 5: the shaft that goes by while the lift rides (args[2]: up) for args[0] ticks; then event args[1]. Nobody
   riding any more: over at once. */
void func_006C90C0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C90C0(Job *j) {
    u8 *p;
    s32 on = 0;
    s32 g;
    s32 i;
    s32 k;

    for (i = 0; i < D_0023BE14; i++) {
        if (D_00476DD0[i].unk1E2 == 0x3E && (u8)func_00634640(&D_00476DD0[i], 0) == 0) {
            on = 1;
        }
    }
    if (on == 0) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        j->unk5 = j->step;
        j->unkE = j->args[0];
        j->unk3 = 0x63;
        if (j->args[2] != 0) {
            j->wait = -2000;
        } else {
            j->wait = 0;
        }
        THINGS_AT(p, j->wait)
        break;
    case 1:
        if (j->args[2] != 0) {
            j->wait += 10;
            if (j->wait >= 1900) {
                j->wait = 1100;
            }
        } else {
            j->wait -= 10;
            if (j->wait < -0x1067) {
                j->wait = -3000;
            }
        }
        for (g = 0; g < D_00470090.nGroups; g++) {
            for (i = 0; i < D_00470090.groupCount[g]; i++) {
                k = D_00470090.groupFirst[g] + i;
                if (k != 5) {
                    PART[k].m[3][1] = D_00474DC0[k].m[3][1] + (f32)j->wait;
                }
            }
        }
        THINGS_AT(p, j->wait)
        if (--j->unkE > 0) {
            break;
        }
        j->step++;
        /* fallthrough */
    case 2:
        func_005403E0(j->args[1], 1);
        func_00588E30(j);
        break;
    case 0x63:
        j->step = (s8)j->unk5;
        j->unk3 = 0x63;
        break;
    }
}
#endif

/* Kind 6: through zone 0 to room args[0]. */
void func_006C93D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C93D0(Job *j) {
    Zone *z;

    func_006AE930();
    func_001B6FD0(NULL, 0xB8);
    z = func_00551950(0);
    FIELD(z, s32, 0x44) = j->args[0];
    FIELD(z, s32, 0x48) = D_0048BF60.unk1D + 1;
    FIELD(z, DrawObjFull *, 0x34) = US;
    FIELD(z, u8, 0x3E) = FIELD(z, u8, 0x31);
    func_005405F0(j->args[1], 1, j->player);
    func_005910F0(z);
}
#endif

extern Vec3 D_00708320[];
extern s16 D_00708390[];
extern s32 D_007083B0[];

/* Kind 7: what bursts at the places args[0] to args[4] (from 1). */
void func_006C9490(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C9490(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (j->args[i] != 0) {
            func_005AE470(&D_00708320[j->args[i] - 1].x, D_00708390[j->args[i] - 1], D_007083B0[j->args[i] - 1]);
        }
    }
    func_00588E30(j);
}
#endif

extern u8 D_00708220[][4];      /* the numbers by which of the scene's bits 39 to 41 is set */
extern u8 D_0023B370[2];        /* the letters of 0 */

s32 func_006C9860(Job *j, u8 *n);
void func_006C98C0(Job *j, s16 last, s8 off, s32 msg);
void func_006C9A60(Job *j);
void func_006C9AE0(Job *j);

/* Kind 8: the lock with four digits, as hellfire's (jobs01.c func_00572670), but event flag 7 says that we know the
   number: event args[1] (and 0x97) when it opens. */
void func_006C9530(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C9530(Job *j) {
    s32 n;

    if ((US->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90() != 0) {
        j->step = 7;
        if (D_003AEF55[0] == 9) {
            func_0058EBC0();
        }
    }
    switch (j->step) {
    case 0:
        j->step++;
        func_00540CC0(US, 5);
        j->args[3] = 9;
        func_0058EB70(j->args[3], 0xFFFF);
        func_00574ED0(j, 1);
        DIAL(j)->digit[3] = 0;
        DIAL(j)->digit[2] = 0;
        DIAL(j)->digit[1] = 0;
        DIAL(j)->digit[0] = 0;
        DIAL(j)->at = 0;
        func_006C9A60(j);
        func_00574C10(j->args[4], 1);
        break;
    case 1:
        if (D_0048AD90[0] & 0x80) {
            if (func_00574F30(j, 3, 7) == 3) {
                func_00574C00(j->args[4], 1);
                func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
            } else {
                func_00574C10(j->args[4], 1);
            }
        } else {
            func_00574F30(j, 2, 7);
            func_00574C10(j->args[4], 1);
        }
        break;
    case 2:
        j->args[4] = 0xDF;
        func_005400E0(j->args[4], 60);
        func_006C9AE0(j);
        break;
    case 3:
        j->args[4] = 0x74;
        func_006C98C0(j, 9, 7, j->args[4]);
        break;
    case 4:
        D_0048BF60.unkB9 = 3;
        n = 0;
        if (SCENE_BITS[1] & 0x80) {
            n = 1;
        }
        if (SCENE_BITS[1] & 0x100) {
            n = 2;
        }
        if (SCENE_BITS[1] & 0x200) {
            n = 3;
        }
        if (func_006C9860(j, D_00708220[n]) == 1) {
            func_005403E0(j->args[1], 1);
            func_005403E0(0x97, 1);
            func_0058EBC0();
            j->step = 5;
            j->wait = 0x78;
            func_001B6FD0(NULL, 0x4F);
            func_001B6FD0(NULL, 0xB3);
            j->args[4] = 0x75;
            func_005400E0(j->args[4], 60);
        } else {
            j->step = 6;
            j->args[4] = 0xE1;
            func_005400E0(j->args[4], 60);
        }
        break;
    case 5:
        D_0048BF60.unkB9 = 3;
        func_006C9AE0(j);
        break;
    case 6:
    case 7:
        func_006C9AE0(j);
        break;
    }
}
#endif

/* Whether the number is `n`. */
s32 func_006C9860(Job *j, u8 *n) {
    if (n[0] == (u8)DIAL(j)->digit[0] && n[1] == (u8)DIAL(j)->digit[1] && n[2] == (u8)DIAL(j)->digit[2]
        && n[3] == (u8)DIAL(j)->digit[3]) {
        return 1;
    }
    return 0;
}

/* The dial turned (digits 0 to last); given up: step off. */
#ifdef NON_MATCHING   /* first draft */
void func_006C98C0(Job *j, s16 last, s8 off, s32 msg) {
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
    func_006C9A60(j);
    func_00574C00(msg, 1);
    func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
}
#endif

/* The four digits' text: the one turned in colour. */
#ifdef NON_MATCHING   /* first draft */
void func_006C9A60(Job *j) {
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
        c = (u16)((u16)(D_0023B370[0] << 8) | D_0023B370[1]) + (u8)DIAL(j)->digit[i];
        p[10] = c >> 8;
        p[11] = c;
    }
}
#endif

/* The lock is done: the camera back, our player let go. */
void func_006C9AE0(Job *j) {
    if (j->args[3] != 0xFF) {
        CAMERA_BACK(j->args[3])
    }
    func_00540CC0(US, 0);
    func_005405F0(j->args[0], 0, j->player);
    func_00588E30(j);
}

/* Kind 9: at the start: which of four ways this game goes (flags 0x26 to 0x29). */
void func_006C9BA0(Job *j) {
    s16 r = (func_001ADEF0(0) >> 6) % 4;

    if (r == 0) {
        func_005405F0(0x26, 1, j->player);
    }
    if (r == 1) {
        func_005405F0(0x27, 1, j->player);
    }
    if (r == 2) {
        func_005405F0(0x28, 1, j->player);
    }
    if (r == 3) {
        func_005405F0(0x29, 1, j->player);
    }
    func_005405F0(0x59, 1, j->player);
    func_00588E30(j);
}

/* A valve is turned (its event), or was before: its lamp is lit, n counts it (m: before). */
#define VALVE(done, now, lamp, event, right) \
    if (D_0048AD90[5] & (done)) { \
        n++; \
        m++; \
        SHOW(lamp) \
    } else if (D_0048AD90[1] & (now)) { \
        SHOW(lamp) \
        func_001B6FD0(NULL, 0xB0); \
        func_005403E0(event, 1); \
        if (SCENE_BITS[2] & (right)) { \
            n++; \
        } \
    }

/* The mixer turns, the level (model level_) goes by curve how_. */
#define MACHINE_RUNS(level_, how_) \
    TASK_FOR(t, func_006C6550, 5) \
    if (t != NULL) { \
        func_001B6FD0(NULL, 0xC0); \
    } \
    TASK_FOR(t, func_006C67F0, level_) \
    if (t != NULL) { \
        t->how = how_; \
    }

/* Kind 0xA: the machine with three valves: once all three are right it runs (event 0x81), and again when flag 0x82
   (130) is set. */
void func_006C9C80(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006C9C80(Job *j) {
    RoomTask *t;
    s16 n = 0;
    s16 m = 0;

    switch (j->step) {
    case 0:
        HIDE(7)
        if (D_0048AD90[4] & 2) {
            j->step = (D_0048AD90[1] & 0x2000) ? 6 : 3;
            HIDE(3)
            HIDE(2)
            HIDE(1)
            HIDE(4)
            SHOW(5)
            HIDE(6)
            SHOW(7)
            HIDE(8)
            HIDE(9)
            HIDE(10)
            HIDE(11)
            HIDE(12)
            SHOW(13)
        } else {
            j->step = 1;
            HIDE(3)
            HIDE(2)
            HIDE(1)
            SHOW(4)
            HIDE(5)
            HIDE(6)
            SHOW(7)
            SHOW(8)
            HIDE(9)
            SHOW(10)
            HIDE(11)
            SHOW(12)
            HIDE(13)
        }
        break;
    case 1:
        VALVE(0x20, 0x200, 3, 0xA5, 0x40000)
        VALVE(0x40, 0x400, 2, 0xA6, 0x80000)
        VALVE(0x80, 0x800, 1, 0xA7, 0x100000)
        if (D_0048AD90[4] & 2) {
            j->step = 2;
            break;
        }
        if (n == 3) {
            j->step = 2;
            func_0058EB70(3, 0xFFFF);
            K->timer = 15;
            HIDE(3)
            HIDE(2)
            HIDE(1)
            HIDE(4)
            SHOW(5)
        } else if (m != n) {
            j->step = 5;
            func_0058EB70(3, 0xFFFF);
            K->timer = 30;
        }
        break;
    case 2:
        if (--K->timer == 0) {
            j->step = 3;
        }
        break;
    case 3:
        j->step = 4;
        K->timer = 120;
        MACHINE_RUNS(12, 0)
        break;
    case 4:
        if (--K->timer == 0) {
            j->step = 10;
            func_005403E0(0x81, 1);
        }
        break;
    case 5:
        if (--K->timer == 0) {
            j->step = 1;
            func_0058EBC0();
        }
        break;
    case 6:
        if (D_0048AD90[4] & 4) {
            j->step = 7;
            HIDE(3)
            HIDE(2)
            HIDE(1)
            HIDE(4)
            SHOW(5)
            HIDE(6)
            SHOW(7)
            SHOW(8)
            HIDE(9)
            SHOW(10)
            HIDE(11)
            HIDE(12)
            SHOW(13)
        }
        break;
    case 7:
        j->step = 8;
        K->timer = 300;
        MACHINE_RUNS(13, 1)
        break;
    case 8:
        if (--K->timer == 0) {
            j->step = 9;
            SHOW(9)
            SHOW(11)
        }
        break;
    }
}
#endif

#define BARS_TIMER(j) (((u8 *)(j)->args)[0x28])     /* 0x88 */

/* Kind 0xB: the bars (models 11 and 13) go down with event flag 173; event 0x83 when they are. */
void func_006CA820(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CA820(Job *j) {
    RoomTask *t;

    switch (j->step) {
    case 0:
        if (D_0048AD90[5] & 0x2000) {
            j->step++;
            TASK_FOR(t, func_006C6A20, 11)
            if (t != NULL) {
                FIELD(j, RoomTask *, 0x78) = t;
                BARS_TIMER(j)++;
            }
            TASK_FOR(t, func_006C6A20, 13)
            if (t != NULL) {
                FIELD(j, RoomTask *, 0x7C) = t;
                BARS_TIMER(j)++;
            }
            BARS_TIMER(j) = 30;
        }
        break;
    case 1:
        if (--BARS_TIMER(j) == 0) {
            j->step++;
        }
        break;
    case 2:
        func_005403E0(0x83, 1);
        func_00588E30(j);
        break;
    }
}
#endif

/* The dial's model back as the room has it from the job's matrix. */
#define KNOB_LEFT \
    PART[K->part] = *KNOB_MTX; \
    func_005A7A60(K->part);
#define ROW3(to, from) \
    (to)->m[3][0] = (from).m[3][0]; \
    (to)->m[3][1] = (from).m[3][1]; \
    (to)->m[3][2] = (from).m[3][2]; \
    (to)->m[3][3] = (from).m[3][3];
/* Dial n stands at 0. */
#define KNOB_AT_0(n) \
    func_0018F7C0(KNOB_MTX->m[0]); \
    K->part = func_00551690(n); \
    ROW3(KNOB_MTX, PART[K->part]) \
    PART[K->part] = *KNOB_MTX;
#define PAIR(i, a, b) K->codes[i][0] = a; K->codes[i][1] = b;
#define SAFE_CAMERA_BACK \
    if (D_003AEF55[0] == 3 || D_003AEF55[0] == 4) { \
        func_0058EBC0(); \
    }

/* Kind 0xC: the safe's two dials of twelve places (models args[3], args[3] + 1): right only once event flag 132 is
   set; events 0x85 and 0x8F, then its door opens. */
void func_006CA940(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CA940(Job *j) {
    Mat44 m;
    RoomTask *t;
    s16 k;

    if ((US->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90() != 0) {
        j->step = j->step < 4 ? 14 : 7;
    }
    if ((D_0048AD90[4] & 0x80) && !(SCENE_BITS[2] & 0x80)) {
        j->step = j->step < 4 ? 14 : 13;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        BUSY(US, 0x28)
        func_0058EB70(3, 0xFFFF);
        PAIR(0, 3, 5)
        PAIR(1, 3, 5)
        PAIR(2, 10, 1)
        PAIR(3, 10, 1)
        PAIR(4, 7, 8)
        PAIR(5, 7, 8)
        PAIR(6, 2, 10)
        PAIR(7, 2, 10)
        K->at = 0;
        j->args[0] = 0;
        j->args[2] = 0;
        break;
    case 1:
        j->step = 3;
        if (D_0048AD90[4] & 0x10) {
            j->args[3] = 4;
            j->args[0] = 1;
        } else {
            j->args[3] = 6;
        }
        break;
    case 3:
        j->step = 4;
        k = D_0048BF60.unkBA * 2;
        k += func_001ADEF0(0) & 1;
        K->code[0] = K->codes[k][0];
        K->code[1] = K->codes[k][1];
        K->at = 0;
        j->args[1] = 18000;
        KNOB_AT_0(j->args[3] + 1)
        KNOB_AT_0(j->args[3])
        func_005A79E0(K->part, KNOB_MTX);
        func_00574C00(0xE5, 0x28);
        K->timer = 45;
        break;
    case 4:
        if (--K->timer <= 0) {
            j->step = 5;
        }
        break;
    case 5:
        if (--j->args[1] == 0) {
            j->step = 7;
            break;
        }
        if (K->n == 2) {
            if (j->args[0] == 1 && K->right == 2) {
                j->step = 8;
                func_005403E0(0x85, 1);
                func_005403E0(0x8F, 1);
                func_005405F0(0x47, 1, j->player);
                K->timer = 60;
            } else {
                j->step = 7;
            }
            break;
        }
        if (D_003063E0.pressed & 4) {
            K->at--;
            if (K->at >= 12) {
                K->at = 11;
            }
            func_001B6FD0(NULL, 0xA9);
        } else if (D_003063E0.pressed & 8) {
            K->at++;
            if (K->at >= 12) {
                K->at = 0;
            }
            func_001B6FD0(NULL, 0xA9);
        }
        if (D_0048BF60.unkC0 & 0x20) {
            j->step = 9;
            if (K->code[K->n] == K->at) {
                K->right++;
            }
            K->n++;
            func_001B6E80(0xC, 0);
        }
        if (D_0048BF60.unkC0 & 0x10) {
            j->step = 7;
        }
        func_00340310(DEGREES(K->at * 30), 0, 0, m.m[0]);
        func_00190D50(KNOB_MTX->m[0], PART[K->part].m[0], m.m[0]);
        ROW3(KNOB_MTX, PART[K->part])
        break;
    case 6:
        func_00574F30(j, 7, 5);
        func_00574C10(0, 1);
        break;
    case 7:
        j->step = 12;
        if (SCENE_BITS[1] & 0x100000) {
            func_005405F0(0x34, 0, j->player);
            func_005405F0(0x35, 1, j->player);
        }
        break;
    case 8:
        if (--K->timer <= 0) {
            j->step = 10;
            K->timer = 18;
            j->args[2] = 1;
            func_0058EB70(4, 0xFFFF);
        }
        break;
    case 9:     /* on to the second one */
        j->step = 4;
        if (K->n == 2) {
            K->timer = 1;
            break;
        }
        K->at = 0;
        KNOB_LEFT
        j->args[3]++;
        CURSOR_TAKES(K->part, j->args[3])
        func_00574C00(0x92, 0x28);
        K->timer = 45;
        break;
    case 10:
        if (--K->timer <= 0) {
            j->step = 11;
            K->timer = 80;
            TASK_FOR(t, func_006C6C50, 0)
            TASK_FOR(t, func_006C6ED0, 2)
        }
        break;
    case 11:
        if (--K->timer <= 0) {
            j->step = 12;
            func_005403E0(0x23, 1);
        }
        break;
    case 12:
        j->step = 0;
        K->n = 0;
        K->right = 0;
        KNOB_LEFT
        if (j->args[2] == 1) {
            func_005403E0(0x87, 1);
        }
        SAFE_CAMERA_BACK
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    case 13:
        j->step = 0;
        K->n = 0;
        K->right = 0;
        KNOB_LEFT
        SAFE_CAMERA_BACK
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    case 14:
        if (SCENE_BITS[1] & 0x100000) {
            func_005405F0(0x34, 0, j->player);
            func_005405F0(0x35, 1, j->player);
        }
        SAFE_CAMERA_BACK
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* Events after a button: 0x96 too when it was the wrong one. */
#define PRESSED(bit, wrong) \
    if (SCENE_BITS[1] & (bit)) { \
        func_005403E0(0x7A, 1); \
        if (j->args[3] == (wrong)) { \
            func_005403E0(0x96, 1); \
        } \
    }

/* Kind 0xD: two buttons (models 2 and 3), the chosen one blinks. */
void func_006CB420(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CB420(Job *j) {
    RoomTask *t;

    if ((US->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90() != 0) {
        j->step = 6;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        BUSY(US, 5)
        func_0058EB70(2, 0xFFFF);
        break;
    case 1:
        j->step = 3;
        j->args[3] = 2;
        break;
    case 3:
        j->step = 5;
        j->args[1] = 18000;
        func_00574C00(0xA1, 0x28);
        K->timer = 20;
        break;
    case 5:
        if (D_003063E0.pressed & 4) {
            SHOW(3)
            j->args[3] = 2;
            func_001B6FD0(NULL, 0xA9);
        } else if (D_003063E0.pressed & 8) {
            SHOW(2)
            j->args[3] = 3;
            func_001B6FD0(NULL, 0xA9);
        }
        if (D_0048BF60.unkC0 & 0x20) {
            j->step = 8;
            func_001B6E80(0xC, 0);
            SHOW(2)
            SHOW(3)
            break;
        }
        if (D_0048BF60.unkC0 & 0x10) {
            j->step = 6;
            SHOW(2)
            SHOW(3)
            break;
        }
        K->part = func_00551690(j->args[3]);
        if (--K->timer == 0) {
            K->timer = 20;
        }
        if (K->timer < 11) {
            D_00470090.partFlags[K->part] |= 0x80;
        } else if (--K->timer < 21) {
            D_00470090.partFlags[K->part] &= 0x7F;
        }
        break;
    case 6:
        j->step = 7;
        SHOW(2)
        SHOW(3)
        break;
    case 7:
        j->step = 10;
        if (SCENE_BITS[1] & 0x02000000) {
            func_005405F0(0x39, 0, j->player);
            func_005405F0(0x3D, 1, j->player);
        }
        break;
    case 8:
        if (--K->timer <= 0) {
            j->step = 9;
            K->timer = 60;
            TASK_FOR(t, func_006C7100, j->args[3])
        }
        break;
    case 9:
        if (--K->timer <= 0) {
            j->step = 10;
            if (D_0048AD90[3] & 0x08000000) {
                func_00574C00(0xA2, 0x28);
                break;
            }
            PRESSED(0x40, 3)
            PRESSED(0x80, 3)
            PRESSED(0x100, 2)
            PRESSED(0x200, 2)
        }
        break;
    case 10:
        func_0058EBC0();
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

typedef struct {
    Vec3 v[2];
} TwoVec3;
extern TwoVec3 D_007083E0;
extern TwoVec3 D_00708400;

/* Kind 0xE: charge args[0] goes off. */
void func_006CBA20(Job *j) {
    Mat44 m;
    TwoVec3 at = D_007083E0;
    TwoVec3 fire = D_00708400;

    func_0018F7C0(m.m[0]);
    func_00552800(NULL, m.m[0], &at.v[j->args[0]].x, 2);
    func_00620DA0(NULL, &fire.v[j->args[0]].x, 0, 0x8E, -1, 0x1A193);
    func_001B6FD0(NULL, 0xC6);
    func_006804C0(&fire.v[j->args[0]].x);
    func_00588E30(j);
}

extern f32 D_00239DA8;

/* Kind 0xF: models args[0] to 3 screwed down and up again, the picture changed between. */
void func_006CBB10(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CBB10(Job *j) {
    RoomTask *t;
    s32 i;

    switch (j->step) {
    case 0:
        func_0058EB70(4, 0xFFFF);
        BUSY(US, 5)
        j->step = 1;
        for (i = j->args[0]; i < 4; i++) {
            TASK_FOR(t, func_006C7330, i)
            if (t != NULL) {
                t->how = i;
            }
        }
        j->wait = 30;
        DOWN_AT(j) = 0.0f;
        j->unkE = 0;
        break;
    case 1:
        j->wait = 45;
        j->step = 2;
        j->unkE = 1;
        func_001B6FD0(NULL, 0xC8);
        break;
    case 2:
        DOWN_AT(j) -= D_00239DA8;
        if (--j->wait <= 0) {
            D_0048AE9C[0] |= 0x100000;
            j->wait = 90;
            j->unkE = 0;
            j->step = 3;
        }
        break;
    case 3:
        if (--j->wait <= 0) {
            D_0048AE9C[0] &= ~0x40000;
            D_0048AE9C[0] &= ~0x100000;
            D_0048AE9C[0] |= 0x80000;
            j->step = 4;
            j->wait = 20;
        }
        break;
    case 4:
        if (--j->wait <= 0) {
            j->wait = 45;
            j->unkE = 2;
            j->step = 5;
            func_001B6FD0(NULL, 0xCD);
        }
        break;
    case 5:
        DOWN_AT(j) += D_00239DA8;
        if (--j->wait <= 0) {
            j->wait = 20;
            j->step = 6;
            j->unkE = 0;
        }
        break;
    case 6:
        if (--j->wait <= 0) {
            j->step = 7;
            j->unkE = 0xFF;
        }
        break;
    case 7:
        D_0048AE9C[0] &= ~0x80000;
        D_0048AE9C[0] |= 0x40000;
        func_00540CC0(US, 0);
        func_0058EBC0();
        if (j->args[0] == 0) {
            func_005405F0(0x58, 1, j->player);
            func_005400E0(0xF1, 60);
        } else {
            func_005400E0(0xF0, 60);
        }
        func_00588E30(j);
        break;
    }
    if ((US->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90() != 0) {
        j->step = 7;
        j->unkE = 0xFF;
    }
}
#endif

s32 func_005C6330(DrawObjFull *o, s32 item);
s32 func_005C63D0(void);

/* Whether both are there: flag `on`, else 0x42. */
#define ENDING_FOR(a, b, on) \
    if (here[a] != 0 && here[b] != 0) { \
        func_005405F0(on, 1, j->player); \
    } else { \
        func_005405F0(0x42, 1, j->player); \
    }

/* Kind 0x10: which ending: by how many of item 0x138 (the vaccine) our player carries, else by who of a pair of
   characters is still with us. Event 0x9E. */
void func_006CBF00(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CBF00(Job *j) {
    s32 here[8];
    s8 n;
    s16 i;
    s8 who;

    for (i = 0; i < 8; i++) {
        here[i] = 0;
    }
    n = func_005C6330(US, 0x138);
    if (func_005C63D0() == 1) {
        if (n == 0) {
            func_005405F0(0x40, 1, j->player);
        } else {
            func_005405F0(0x41, 1, j->player);
        }
    } else {
        if (n == 1) {
            func_005405F0(0x40, 1, j->player);
        }
        if (n >= 2) {
            func_005405F0(0x41, 1, j->player);
        }
        if (n == 0) {
            for (i = 0; (u32)i < (u32)D_0023BE14; i++) {
                if ((D_00476DD0[i].unkBA0 & GAME(0x5E0, 0x1F0)) || D_00476DD0[i].active == 0) {
                    here[(s8)D_00476DD0[i].unkB98] = 0;
                } else {
                    here[(s8)D_00476DD0[i].unkB98] = 1;
                }
            }
            if (func_001AF4D0() == 1) {
                who = D_00476DD0[0].unkB98;
            } else {
                who = US->unkB98;
            }
            switch (who) {
            case 0:
            case 2:
                ENDING_FOR(0, 2, 0x45)
                break;
            case 1:
            case 4:
                ENDING_FOR(1, 4, 0x44)
                break;
            case 5:
            case 6:
                ENDING_FOR(5, 6, 0x46)
                break;
            case 3:
            case 7:
                ENDING_FOR(3, 7, 0x43)
                break;
            }
        }
    }
    func_005403E0(0x9E, 1);
    func_00588E30(j);
}
#endif

/* Kind 0x11: a door (args[3], args[4]) that is beaten: events 0xA0, 0xA1 and 0xA2 as it gives way. */
void func_006CC240(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CC240(Job *j) {
    s16 left;

    switch (j->step) {
    case 0:
        j->step++;
        j->unk74[0x15] = 0;
        j->args[1] = DOOR_LEFT(j);
        LAST_LEFT(j) = DOOR_LEFT(j);
        break;
    case 1:
        left = DOOR_LEFT(j);
        if (LAST_LEFT(j) != left) {
            func_001B6FD0(NULL, 0xCB);
        }
        if (left <= 0) {
            j->step++;
            j->args[0] = 0xA2;
            func_005403E0(j->args[0], 1);
            func_001B6FD0(NULL, 0xCC);
            break;
        }
        if (left <= 80) {
            if (!(D_0048AD90[5] & 2)) {
                j->args[0] = 0xA1;
                func_005403E0(j->args[0], 1);
                func_001B6FD0(NULL, 0xCC);
            }
        } else if (left <= 160 && !(D_0048AD90[5] & 1)) {
            j->args[0] = 0xA0;
            func_005403E0(j->args[0], 1);
            func_001B6FD0(NULL, 0xCC);
        }
        LAST_LEFT(j) = DOOR_LEFT(j);
        break;
    case 2:
        func_00588E30(j);
        break;
    }
}
#endif

extern Vec3 D_00708420[];
extern s16 D_0023B378[];
extern Vec3 D_00708450[];
extern s16 D_0023B380[];
extern s32 D_0023B388[];

/* Kinds 0x12 and 0x13: what breaks at the places args[0] to args[4] (from 1). */
void func_006CC440(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CC440(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (j->args[i] != 0) {
            func_005AE290(&D_00708420[j->args[i] - 1].x, D_0023B378[j->args[i] - 1]);
        }
    }
    func_001B6FD0(NULL, 0xA5);
    func_00588E30(j);
}
#endif

void func_006CC4D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CC4D0(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (j->args[i] != 0) {
            func_005AE310(&D_00708450[j->args[i] - 1].x, D_0023B380[j->args[i] - 1], D_0023B388[j->args[i] - 1]);
        }
    }
    func_00588E30(j);
}
#endif

/* Kind 0x14: a sound once event flag 15 is set. */
void func_006CC560(Job *j) {
    switch (j->step) {
    case 0:
        if (D_0048AD90[0] & 0x8000) {
            func_001B70B0(NULL, 0x38);
            j->step = 1;
        }
        break;
    case 1:
        func_00588E30(j);
        break;
    }
}

/* Kind 0x15 (online, the others'): out of the lift. */
void func_006CC5D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_006CC5D0(Job *j) {
    f32 to[4];
    DrawObjFull *us = US;
    Zone *z;
    s32 i;

    if (us->unkBA0 & GAME(0x20000, 0x4000000)) {
        j->step = 2;
    }
    us->unkBA4 |= 0x04000000;
    switch (j->step) {
    case 0:
        HOLE_HERE(i)
        j->step = 1;
        j->wait = i;
        z = func_00551950(D_007082F0[j->wait].zone);
        us->unkAEA = 60;
        us->unkAC8 = FIELD(z, s32, 0x68);
        us->unkABC[0] = FIELD(z, f32, 0x5C);
        us->unkABC[1] = FIELD(z, f32, 0x60);
        us->unkABC[2] = FIELD(z, f32, 0x64);
        us->unkACC = (f32)FIELD(z, u32, 0x70);
        us->unkAEA = 0;
        func_00540CC0(us, 0x1D);
        break;
    case 1:
        if (func_005AC010(func_00551950(D_007082F0[j->wait].zone), us->unk38) == 0) {
            break;
        }
        func_00829640(to, us);
        func_00540CC0(us, 0x27);
        func_00637BD0(us, to);
        j->step = 2;
        /* fallthrough */
    case 2:
        func_00588E30(j);
        break;
    }
}
#endif

/* How many of item `item` o carries. */
s32 func_005C6330(DrawObjFull *o, s32 item) {
    s32 n = 0;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] != 0 && (u16)item == D_003967D0[o->unkC84[i]].unk6) {
            n++;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (o->unkC88[i] != 0 && (u16)item == D_003967D0[o->unkC88[i]].unk6) {
            n++;
        }
    }
    return n;
}

/* Whether our player (online: the first) is infected for good (unkBA4 bit 12). */
#ifdef NON_MATCHING   /* first draft */
s32 func_005C63D0(void) {
    if (func_001AF4D0() == 1) {
        if (D_00476DD0[0].active != 0) {
            if (D_00476DD0[0].unkBA4 & 0x1000) {
                return 1;
            }
            return 0;
        }
        return 0;
    }
    if (US->active != 0 && (US->unkBA4 & 0x1000)) {
        return 1;
    }
    return 0;
}
#endif

/* ---- the countdown on the screen (a job's; the script op's is in scriptops2.c) ---- */

typedef struct {
    s8 u, v, w, h;
} DigitUv;

typedef struct {
    DigitUv d[12];
} DigitUvs;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;

extern DigitUvs D_006D6820;     /* 0 to 9, the colon, what blinks when the time is up */
extern s16 D_006D6800[];        /* each digit's x */
extern s16 D_0048BF18[8];       /* the countdowns (frames) */
extern JobHook D_00387650[];
s32 func_001AAB10(Sprite2D *s);
s32 func_001D04D0(s32 id);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AE430(s32 a, s32 b);
s32 func_0019CD60(s32 n, s32 *handles);
void func_001AE480(s32 n);

/* Digit n at place `at`. */
void func_0058A350(s8 at, s8 n, u32 color);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0058A350(s8 at, s8 n, u32 color) {
    DigitUvs t = D_006D6820;
    Sprite2D s;

    s.x = D_006D6800[at];
    s.y = 0x18;
    s.w = t.d[n].w;
    s.h = t.d[n].h;
    s.color = color;
    s.u0 = t.d[n].u;
    s.v0 = t.d[n].v;
    s.u1 = s.u0 + s.w;
    s.v1 = s.v0 + s.h;
    func_001AAB10(&s);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 F2_D_00718860[];
extern u8 F2_D_00718880[];

void func_0058A350(s8 at, s8 n, u32 color) {
    u8 frame[0x70];
    u128 *var_a4;
    s32 var_v1;
    u8 *var_a3;

    u8 *temp_v1;

    var_a3 = F2_D_00718880;
    var_a4 = (u128 *)(frame + 0x30);
    var_v1 = 3;
    do {
        var_v1 -= 1;
        *var_a4 = FIELD(var_a3, u128, 0);
        var_a3 += 0x10;
        var_a4 = (u128 *)((u8 *)var_a4 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a4, f32, 0) = (f32)FIELD(var_a3, f32, 0);
    temp_v1 = (u8 *)(((s8)(s64)n * 4) + (s32)frame);
    FIELD(frame, s16, 0x10) = F2_D_00718860[(s8)((s64)at)];
    FIELD(frame, s16, 0x12) = 0x18;
    FIELD(frame, s16, 0x14) = (s16)FIELD(temp_v1, s8, 0x32);
    FIELD(frame, s16, 0x16) = (s16)FIELD(temp_v1, s8, 0x33);
    FIELD(frame, u32, 0x18) = color;
    FIELD(frame, s16, 0x1C) = (s16)FIELD(temp_v1, s8, 0x30);
    FIELD(frame, s16, 0x1E) = (s16)FIELD(temp_v1, s8, 0x31);
    FIELD(frame, s16, 0x20) = (FIELD(frame, s16, 0x1C) + FIELD(frame, s16, 0x14)) - 1;
    FIELD(frame, s16, 0x22) = (FIELD(frame, s16, 0x1E) + FIELD(frame, s16, 0x16)) - 1;
    func_001AE9C0(0x6C, 0);
    func_001AE9C0(0x63, 0);
    func_001AAB10((Sprite2D *)(frame + 0x10));
    func_001AE9C0(0x63, 0x10000);
    func_001AE9C0(0x6C, 1);
}
#endif
#endif

#define CLOCK_COLOUR 0xC0FFFFFF

/* Hook 1's job's countdown: number args[0], or args[1] once the scene's bit args[3] is set; with bit args[4] the
   time is up: a sign that comes and goes. */
void func_00589FB0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00589FB0(void) {
    Job *j = D_00387650[1].j;
    s32 h;
    s32 n;
    s32 t;
    s32 min;
    s32 sec;
    s32 cs;

    if (j != NULL && D_00387650[1].unk0 != 0) {
        h = func_001D04D0(0x2500);
        func_001AE9C0(0x6C, 1);
        func_001AE430(4, 5);
        func_0019CD60(1, &h);
        func_001AE9C0(4, h);
        func_001AE480(0);
        if (!BIT(SCENE_BITS, j->args[4])) {
            n = BIT(SCENE_BITS, j->args[3]) ? j->args[1] : j->args[0];
            if (n >= 8) {
                return;
            }
            t = D_0048BF18[n];
            min = t / 1800;
            sec = (t % 1800) / 30;
            cs = (t % 30) * 100 / 30;
            if (min >= 100) {
                min = 99;
            }
            if (min < 0) {
                min = 0;
            }
            if (sec >= 60) {
                sec = 59;
            }
            if (sec < 0) {
                sec = 0;
            }
            if (cs >= 100) {
                cs = 99;
            }
            if (cs < 0) {
                cs = 0;
            }
            func_0058A350(0, min / 10, CLOCK_COLOUR);
            func_0058A350(1, min % 10, CLOCK_COLOUR);
            func_0058A350(2, 10, CLOCK_COLOUR);
            func_0058A350(3, sec / 10, CLOCK_COLOUR);
            func_0058A350(4, sec % 10, CLOCK_COLOUR);
            func_0058A350(5, 10, CLOCK_COLOUR);
            func_0058A350(6, cs / 10, CLOCK_COLOUR);
            func_0058A350(7, cs % 10, CLOCK_COLOUR);
        } else {
            if ((s8)j->unk5 == 0) {
                j->wait += 0x10;
                if (j->wait >= 0x100) {
                    j->unk5 = 1;
                    j->wait = 0xFF;
                }
            } else {
                j->wait -= 0x10;
                if (j->wait < 0) {
                    j->unk5 = 0;
                    j->wait = 0;
                }
            }
            t = (j->wait << 24) | 0xE01010;
            j->wait += j->unkE;
            if (j->wait & 0x100) {
                j->unkE = -j->unkE;
                j->wait += j->unkE;
            }
            func_0058A350(0, 11, t);
        }
        func_001AE9C0(0x6C, 0);
    }
    D_00387650[1].unk0 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0038765C;
extern s32 D_00387660;
extern u8 D_0048BF00[];
void F2_func_0058F560(s64 arg0, s64 arg1);
s32 F2_func_00713FD0(s32 *arg0, s32 *arg1);

void func_00589FB0(void) {
    s32 sp4C[0x10];         /* (what is known: its address is handed on) */
    s32 sp48[0x10];         /* (what is known: its address is handed on) */
    s32 sp44[0x10];         /* (what is known: its address is handed on) */
    s16 temp_a1;
    s16 temp_a1_2;
    s16 var_v1;
    s32 temp_s0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s2;
    u32 temp_s0_2;
    u32 temp_v1;
    u32 temp_v1_2;

    u8 var_v0;

    temp_s0 = D_00387660;
    if ((temp_s0 != 0) && (D_0038765C != 0)) {
        sp4C[0] = func_001D04D0(0x2604);
        func_001AE9C0(0x6C, 1);
        func_001AE430(4, 5);
        func_0019CD60(1, sp4C);
        func_001AE9C0(4, (u32)sp4C[0]);
        func_001AE480(0);
        temp_v1 = FIELD(temp_s0, u32, 0x70);
        if (!((1 << (temp_v1 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_v1 >> 5) * 4)), s32, 0))) {
            if (D_00306590.unk1A == 0x1A) {
                if (FIELD(temp_s0, s8, 7) == 0) {
                    FIELD(temp_s0, s16, 0x10) += 0x10;
                    if (FIELD(temp_s0, s16, 0x10) >= 0x100) {
                        FIELD(temp_s0, s8, 7) = 1;
                        FIELD(temp_s0, s16, 0x10) = 0xFF;
                    }
                } else {
                    FIELD(temp_s0, s16, 0x10) -= 0x10;
                    if (FIELD(temp_s0, s16, 0x10) < 0) {
                        FIELD(temp_s0, s8, 7) = 0;
                        FIELD(temp_s0, s16, 0x10) = 0;
                    }
                }
                temp_a1 = FIELD(temp_s0, s16, 0x10);
                FIELD(temp_s0, s16, 0x10) = (s16)(temp_a1 + FIELD(temp_s0, s16, 0x12));
                if (FIELD(temp_s0, s16, 0x10) & 0x100) {
                    FIELD(temp_s0, s16, 0x12) = (s16) -FIELD(temp_s0, s16, 0x12);
                    FIELD(temp_s0, s16, 0x10) += FIELD(temp_s0, s16, 0x12);
                }
                func_0058A350(0, 0xC, (temp_a1 << 0x18) | 0xFFFFFF);
                if ((1 << D_00306590.unk1A) & 0x68000000) {
                    F2_func_00713FD0(sp48, sp44);
                    temp_s0_2 = sp48[0] - sp44[0];
                    F2_func_0058F560(0, (s64)(s8)temp_s0_2 / 10);
                    F2_func_0058F560(1, (s64)(s8)temp_s0_2 % 10);
                    F2_func_0058F560(2, 0xA);
                }
                func_001AE9C0(0x6C, 0);
                goto block_51;
            }
            temp_v1_2 = FIELD(temp_s0, u32, 0x6C);
            if (!((1 << (temp_v1_2 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_v1_2 >> 5) * 4)), s32, 0))) {
                var_s0 = FIELD(temp_s0, s32, 0x60);
            } else {
                var_s0 = FIELD(temp_s0, s32, 0x64);
            }
            if (var_s0 < 8) {
                if ((D_00306590.unk1A != 0x1E) && (D_00306590.unk1A != 0x1D) && (D_00306590.unk1A != 0x1B)) {
                    var_v1 = D_0048BF18[var_s0];
                } else {
                    if (func_001AF4D0() == 1) {
                        var_v0 = D_0048BF60.unk1D;
                    } else {
                        var_v0 = 0;
                    }
                    var_v1 = (s16)FIELD(((var_s0 * 4) + (D_0048BF00 + (var_v0 * 8))), s32, 0);
                }
                var_s2 = var_v1 / 1800;
                var_s1 = (s32)(var_v1 % 1800) / 30;
                var_s0_2 = (s32)((var_v1 % 30) * 0x64) / 30;
                if (var_s2 >= 0x64) {
                    var_s2 = 0x63;
                }
                if (var_s2 < 0) {
                    var_s2 = 0;
                }
                if (var_s1 >= 0x3C) {
                    var_s1 = 0x3B;
                }
                if (var_s1 < 0) {
                    var_s1 = 0;
                }
                if (var_s0_2 >= 0x64) {
                    var_s0_2 = 0x63;
                }
                if (var_s0_2 < 0) {
                    var_s0_2 = 0;
                }
                func_0058A350(0, (s8)(s8)(s64)(var_s2 / 10), 0xC0FFFFFF);
                func_0058A350(1, (s8)(s8)(s64)(var_s2 % 10), 0xC0FFFFFF);
                func_0058A350(2, 0xA, 0xC0FFFFFF);
                func_0058A350(3, (s8)(s8)(s64)(var_s1 / 10), 0xC0FFFFFF);
                func_0058A350(4, (s8)(s8)(s64)(var_s1 % 10), 0xC0FFFFFF);
                func_0058A350(5, 0xA, 0xC0FFFFFF);
                func_0058A350(6, (s8)(s8)(s64)(var_s0_2 / 10), 0xC0FFFFFF);
                func_0058A350(7, (s8)(s8)(s64)(var_s0_2 % 10), 0xC0FFFFFF);
                if ((1 << D_00306590.unk1A) & 0x68000000) {
                    F2_func_00713FD0(sp48, sp44);
                    temp_s0_2 = sp48[0] - sp44[0];
                    F2_func_0058F560(0, (s64)(s8)temp_s0_2 / 10);
                    F2_func_0058F560(1, (s64)(s8)temp_s0_2 % 10);
                    F2_func_0058F560(2, 0xA);
                }
                func_001AE9C0(0x6C, 0);
                goto block_51;
            }
        } else {
            if (FIELD(temp_s0, s8, 5) == 0) {
                FIELD(temp_s0, s16, 0xC) += 0x10;
                if (FIELD(temp_s0, s16, 0xC) >= 0x100) {
                    FIELD(temp_s0, s8, 5) = 1;
                    FIELD(temp_s0, s16, 0xC) = 0xFF;
                }
            } else {
                FIELD(temp_s0, s16, 0xC) -= 0x10;
                if (FIELD(temp_s0, s16, 0xC) < 0) {
                    FIELD(temp_s0, s8, 5) = 0;
                    FIELD(temp_s0, s16, 0xC) = 0;
                }
            }
            temp_a1_2 = FIELD(temp_s0, s16, 0xC);
            FIELD(temp_s0, s16, 0xC) = (s16)(temp_a1_2 + FIELD(temp_s0, s16, 0xE));
            if (FIELD(temp_s0, s16, 0xC) & 0x100) {
                FIELD(temp_s0, s16, 0xE) = (s16) -FIELD(temp_s0, s16, 0xE);
                FIELD(temp_s0, s16, 0xC) += FIELD(temp_s0, s16, 0xE);
            }
            func_0058A350(0, 0xB, (temp_a1_2 << 0x18) | 0xE01010);
            if ((1 << D_00306590.unk1A) & 0x68000000) {
                F2_func_00713FD0(sp48, sp44);
                temp_s0_2 = sp48[0] - sp44[0];
                F2_func_0058F560(0, (s64)(s8)temp_s0_2 / 10);
                F2_func_0058F560(1, (s64)(s8)temp_s0_2 % 10);
                F2_func_0058F560(2, 0xA);
            }
            func_001AE9C0(0x6C, 0);
            goto block_51;
        }
    } else {
block_51:
        D_0038765C = 0;
    }
}
#endif
#endif

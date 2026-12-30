#include "common.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0x1A (D_006D7110; model 0x3A): things in a room that can be shot, by their unk4:
   0 a pipe that spits fire or steam and is whole again after a while, 1 what blows up and leaves another part of
   the room there, 2 what just blows up, 3 nothing.

   Its unkBAC: [0] seconds until it is whole, [1] what it does to who is near (D_006E0750), [2], [3] its hit areas
   and shape, [4], [5] the room parts before and after, [9] the event flag it sets. */

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    u8 unk0;
    u8 time;            /* 0x01: frames */
    u8 unk2[0x1E];
} HitDef;               /* 0x20 */
extern HitDef D_006E0750[];

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} Weapon;               /* 0x44 */
extern Weapon D_006E5940[];

typedef void (*ShotFn)(Thing *t);

extern u8 D_00470930[];         /* the room parts' */
extern u32 D_0048AD90[];        /* the event flags */
extern void *D_0023B1A0[2];
extern void *D_006FE498[];
extern ShotFn D_006FE370[];     /* its states, by action */
extern ShotFn D_006FE380[];     /* by its unk4: the start, */
extern ShotFn D_006FE390[];     /* 1: whole, */
extern ShotFn D_006FE3A0[];     /* (hit) */
extern ShotFn D_006FE3B0[];     /* 2: going, */
extern ShotFn D_006FE3C0[];     /* 3: gone */
extern Vec3 D_006FE4A8;
extern Vec3 D_006FE4B8;
extern Vec3 D_006FE4C8;

void *memset(void *p, s32 c, u32 n);
void func_0018F7C0(f32 *m);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_005403E0(s32 id, u8 arg);
u8 func_00551690(u8 part);
void func_00576690(Thing *t, s32 n);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_006031B0(Thing *t);
void func_00680260(f32 *pos);

#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its harm is over */
#define THEN(t, a)  \
    (t)->act[0] = (a); \
    (t)->act[3] = 0; \
    (t)->act[2] = 0; \
    (t)->act[1] = 0;

/* Each frame. */
#ifndef VERSION_F2
void func_006A4EF0(Thing *t) {
    t->unk54A = 0x13;
    t->unkBA5 = 1;
    D_006FE370[t->act[0]](t);
    if (t->unk1A8 == NULL) {
        t->unk54A |= 4;
    }
    if (t->hp <= 0) {
        t->unk54A |= 4;
    }
    func_006031B0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A4EF0(Thing *t) {
    u16 var_v0;

    t->unk54A = 0x13;
    t->unkBA5 = 1;
    ((s16 (*)(Thing *)) D_006FE370[t->act[0]])(t);
    if (t->unk1A8 == NULL) {
        var_v0 = t->unk54A | 4;
        goto block_4;
    }
    if (t->hp <= 0) {
        var_v0 = t->unk54A | 4;
block_4:
        t->unk54A = var_v0;
    }
    func_006031B0(t);
    t->pos[0] = t->prevPos[0];
    t->pos[1] = t->prevPos[1];
    t->pos[2] = t->prevPos[2];
}
#endif

/* Action 0: starts. */
void func_006A4F80(Thing *t) {
    func_0018F7C0(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0018FA30(t->pos[0], t->pos[1], t->pos[2], t->mtx);
    t->unk32 = 0xFF;
    t->unkC94 |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk551 = 0;
    t->unk552 = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (t->unk4 >= 3) {
        t->unk4 = 3;
    }
    D_006FE380[t->unk4](t);
    t->unk1A8 = D_0023B1A0[t->unkBAC[3]];
    t->unk1D8 = D_006FE498[t->unkBAC[2]];
    if (t->hp <= 0) {
        THEN(t, 3)
    } else {
        THEN(t, 1)
    }
}

/* By how hard it is. */
void func_006A50E0(Thing *t) {
    t->visible = 1;
    t->shadow = 0;
    switch (D_0048BF60.unkBA) {
    case 0:
        t->unkBAC[0] = 60;
        break;
    case 1:
        t->unkBAC[0] = 60;
        break;
    case 2:
        t->unkBAC[0] = 90;
        break;
    case 3:
        t->unkBAC[0] = 120;
        break;
    }
}

void func_006A5150(Thing *t) {
    t->visible = 0;
    t->shadow = 0;
    t->unkBAC[9] = 0x2D;
    t->unkBAC[4] = 0xFF;
    t->unkBAC[5] = 0xFF;
}

#ifndef VERSION_F2
void func_006A5170(Thing *t) {
    t->visible = 1;
    t->shadow = 0;
    t->unkBAC[9] = 0x2C;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A5170(Thing *t) {
    t->visible = 1;
}
#endif

void func_006A5190(Thing *t) {
    t->visible = 0;
    t->shadow = 0;
    t->unkBAC[0] = 0;
    t->unkBAC[3] = 0;
    t->unkBAC[2] = 0;
    t->unkBAC[1] = 0;
    t->hp = 0;
}

/* Action 1: whole. */
#ifndef VERSION_F2
void func_006A51B0(Thing *t) {
    t->unk32 = 0;
    D_006FE390[t->unk4](t);
    if (t->unk13F != 0) {
        D_006FE3A0[t->unk4](t);
    }
    if (t->hp <= 0) {
        THEN(t, 2)
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A51B0(Thing *t) {
    t->unk32 = 0;
    ((s16 (*)(Thing *)) D_006FE390[t->unk4])(t);
    if (t->hp <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
        func_00576690(t, 2);
    }
}
#endif

#define FIND_PARTS(t) \
    (t)->unkBAC[4] = func_00551690(0); \
    (t)->unkBAC[5] = func_00551690(1);

/* The room part before is shown, or the one after. */
#define SHOW_PARTS(t, a, b) \
    if ((t)->unkBAC[4] != 0xFF) { \
        D_00470930[(t)->unkBAC[4]] = a; \
    } \
    if ((t)->unkBAC[5] != 0xFF) { \
        D_00470930[(t)->unkBAC[5]] = b; \
    }

void func_006A5240(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006A5240(Thing *t) {
    if (t->act[2] == 0) {
        t->act[2]++;
        FIND_PARTS(t)
    }
    SHOW_PARTS(t, 1, 0)
}
#endif

/* Hit: by a gun it goes at once. */
void func_006A52D0(Thing *t) {
    if (FIELD(t, s32, 0x138) > 0 && t->unk142 < 0x3F && (D_006E5940[t->unk142].flags & 0x10)) {
        t->hp = 0;
        func_00576690(t, 8);
    }
}

/* Action 2: going. */
void func_006A5330(Thing *t) {
    t->unk32 = 0xFF;
    D_006FE3B0[t->unk4](t);
}

/* It harms who is near, for as long as that kind of harm lasts. */
#define HARMS(t) \
        if (t->unkBAC[1] > 0) { \
            HURT(t) &= 0xFE; \
            func_005A9960(t, t->unkBAC[1], 1); \
            t->unkE = D_006E0750[t->unkBAC[1]].time; \
            if (D_00306590.unkC != 0) { \
                t->unkE /= 2; \
            } \
        } else { \
            t->unkE = 0; \
        }
#define UNTIL_OVER(t) \
        if (--t->unkE < 0) { \
            THEN(t, 3) \
            HURT(t) |= 1; \
        }

void func_006A5360(Thing *t) {
    Vec3 at;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 1;
        at = D_006FE4A8;
        func_003404F0(&at.x, &at.x, t->pos);
        func_005ADA40(&at.x, 0, 1.0f);
        HARMS(t)
        break;
    case 1:
        UNTIL_OVER(t)
        break;
    }
}

#define BLOWS_UP(t, ofs) \
        t->act[2]++; \
        t->hp = 0; \
        t->visible = 0; \
        at = ofs; \
        func_003404F0(&at.x, &at.x, t->pos); \
        func_005ADA40(&at.x, 1, 2.0f); \
        func_00680260(&at.x); \
        HARMS(t) \
        if (t->unkBAC[9] != 0 && !BIT(D_0048AD90, t->unkBAC[9])) { \
            func_005403E0(t->unkBAC[9], 1); \
        }

void func_006A54A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006A54A0(Thing *t) {
    Vec3 at;

    switch (t->act[2]) {
    case 0:
        BLOWS_UP(t, D_006FE4B8)
        FIND_PARTS(t)
        break;
    case 1:
        UNTIL_OVER(t)
        break;
    }
    SHOW_PARTS(t, 0, 1)
}
#endif

void func_006A5680(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006A5680(Thing *t) {
    Vec3 at;

    switch (t->act[2]) {
    case 0:
        BLOWS_UP(t, D_006FE4C8)
        break;
    case 1:
        UNTIL_OVER(t)
        break;
    }
}
#endif

/* Action 3: gone. */
void func_006A5810(Thing *t) {
    t->unk32 = 0xFF;
    D_006FE3C0[t->unk4](t);
}

/* Until it is whole again. */
void func_006A5840(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = 0;
        if (t->unkBAC[0] > 0) {
            t->act[2] = 1;
            t->unkE = t->unkBAC[0] * (D_00306590.unkC != 0 ? 30 : 60);
        } else {
            t->act[2] = 2;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->hp = t->maxHp;
            func_00576690(t, 8);
        }
        if (t->hp > 0) {
            THEN(t, 1)
        }
        break;
    }
}

void func_006A5920(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006A5920(Thing *t) {
    if (t->act[2] == 0) {
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        FIND_PARTS(t)
    }
    SHOW_PARTS(t, 0, 1)
}
#endif

void func_006A59C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->hp = 0;
        break;
    }
}

void func_006A59F0(Thing *t) {
}

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "effect.h"
#include "leech.h"

/* GAME.BIN: enemy kind 0x1C (D_006D7110; model 0x3C): the places in hellfire's rooms where fire bursts out: an
   unseen thing that waits (1, 0) and then attacks (2, 0) who stands there. */

typedef void (*FireFn)(Thing *t);

extern FireFn D_00708460[];     /* the states, by action */
extern FireFn D_0023B390[1];    /* 1: waits */
extern FireFn D_0023B394[1];    /* 2: bursts */
extern FireFn D_0023B398[1];    /* 5: is over */
extern u8 D_006FB560[];
extern u8 D_006D7E00[10];
extern u8 D_0023BF7C;           /* frames per game frame */

#define SKIP    D_0023BF7C
#define HURT(t) FIELD(t, u8, 0x115)     /* & 1: its attack is over */

void *memset(void *p, s32 c, u32 n);
void func_001B70B0(f32 *pos, s32 se);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00579A40(Thing *t, void *target);
void func_005A9960(Thing *t, s32 id, u8 kind);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00623A10(Obj250L *p);
void func_00680410(Thing *t, f32 *pos);

void func_005AF680(f32 *m, f32 *pos);
void func_006CCC10(Thing *t, u8 act, u8 step);
void func_006CCC60(Thing *t);
void func_006CCC80(Thing *t);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* Its frame. */
void func_006CC7C0(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkC82 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    t->unkC29 = t->unkBA3;
    D_00708460[t->act[0]](t);
    t->unkC94 |= 0x20B;
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    func_00576690(t, t->unkC36);
}

/* 0: it is made. */
void func_006CC890(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    *(u8 *)&t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = NULL;
    t->unk1D8 = D_006FB560;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (D_00306590.unk1C != D_0071A030[t->set].room) {
        ACT(t, 5, 1)
        return;
    }
    if (t->unkC2B != 0) {
        ACT(t, 5, t->unkC2B)
        return;
    }
    ACT(t, 1, 0)
    func_006CCC80(t);
    t->unkC36 = 1;
}

/* 1 */
void func_006CC9C0(Thing *t) {
    D_0023B390[t->act[1]](t);
}

#ifndef VERSION_F2
void func_006CC9E0(Thing *t) {
    if (--t->unkE <= 0) {
        func_006CCC10(t, 2, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024A328[];

void func_006CC9E0(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A328[t->act[1]])(t);
}
#endif

/* 2 */
void func_006CCA20(Thing *t) {
    D_0023B394[t->act[1]](t);
}

/* The burst: its attack counts from the tenth frame to the ninetieth. */
void func_006CCA40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006CCA40(Thing *t) {
    Vec3 at;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 90;
        t->unkC = 10;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        func_005AF680(t->mtx, &at.x);
        func_00680410(t, t->pos);
        func_001B70B0(t->pos, (s8)(rnd() & 1) == 0 ? 0x18 : 0x19);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->unkE = 0;
        }
        if (--t->unkC <= 0) {
            t->act[2]++;
            t->unkB1E = 0;
            HURT(t) &= ~1;
            func_005A9960(t, 0x6F, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            HURT(t) |= 1;
            func_006CCC10(t, 1, 0);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024A32C[];

void func_006CCA40(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A32C[t->act[1]])(t);
}
#endif
#endif

/* 3, 4: it can't be hit. */
void func_006CCBA0(Thing *t) {
}

void func_006CCBB0(Thing *t) {
}

/* 5 */
void func_006CCBC0(Thing *t) {
    D_0023B398[t->act[1]](t);
}

#ifndef VERSION_F2
void func_006CCBE0(Thing *t) {
    t->visible = 0;
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 9;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024A330[];

void func_006CCBE0(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A330[t->act[1]])(t);
}
#endif

/* Goes on to action act, step `step`. */
void func_006CCC10(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    ACT(t, act, step)
    func_006CCC80(t);
    t->unkC36 = 1;
}

#ifdef NON_MATCHING   /* first draft */
void func_006CCC60(Thing *t) {
    if (t->target != NULL) {
        t->act[2];
    }
}
#endif

/* How long it waits: the set's, or 240 frames. */
#ifdef NON_MATCHING   /* first draft */
void func_006CCC80(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            if (t->unkBAC[0] != 0) {
                t->unkE = t->unkBAC[0] * 10;
            } else {
                t->unkE = 240 / SKIP;
            }
            break;
        default:
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    }
    func_006CCC60(t);
}
#endif

/* ---- the fire's effects ---- */

/* The burst (effect 0x54) with matrix m, pos from it. */
void func_005AF680(f32 *m, f32 *pos) {
    f32 at[3] = { 0.0f };

    if (pos != NULL) {
        *(Vec3 *)at = *(Vec3 *)pos;
    }
    func_00620DB0(m, at, 0, 0x54, 0, 0x1A193, func_00623A10);
}

#define NEAR() ((f32)(rnd() % 50) - 25.0f)

/* Something burning sheds a flame (effect 0x80) every fourth or fifth time, near one of ten bones. */
void func_005AF710(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005AF710(Thing *t) {
    u8 n = ++t->unkC39;
    f32 at[3];
    f32 **bone;

    if (n > (rnd() & 1) + 4) {
        t->unkC39 = 0;
        bone = (f32 **)((u8 *)t->model + 0x820);
        bone += D_006D7E00[rnd() % 10];
        at[0] = (*bone)[12] + NEAR();
        at[1] = (*bone)[13] + NEAR();
        at[2] = (*bone)[14] + NEAR();
        func_00620DA0(NULL, at, 0, 0x80, 0, 0x1A193);
    }
}
#endif

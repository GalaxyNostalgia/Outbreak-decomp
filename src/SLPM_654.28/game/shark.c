#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "leech.h"

/* GAME.BIN: enemy kind 0x1A: the two sharks in the water of room 71 (scenario 5). One of them (unk4 0) swims about
   the pool and rams who is in the water; the other waits unseen and jumps out at who walks along the edge. */

typedef void (*SharkFn)(Thing *t);

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    f32 velX;       /* 0x00 */
    f32 velY;       /* 0x04 */
    f32 velZ;       /* 0x08 */
    s16 wait;       /* 0x0C: frames until it may turn round, or jump */
    s16 wait2;      /* 0x0E */
    u8 holds;       /* 0x10: it has someone */
} SharkWork;
#define WORK(t) ((SharkWork *)&(t)->padCD0[8])

extern SharkFn D_006FC480[];  /* the states by action: the one that waits */
extern SharkFn D_006FC4A0[];  /* ... the one that swims */
extern SharkFn D_006FC4C0[];  /* 1: about */
extern SharkFn D_006FC4D0[];  /* 2: at someone */
extern SharkFn D_006FC4E0[];  /* 3: hit */
extern SharkFn D_0023B0A0[];  /* 5: after who is in the water */
extern s16 D_006FC5D4[];        /* its swimming motion */
extern s16 D_0023B0A8[];        /* waits */
extern s16 D_0023B0B0[];        /* by the side it was hit from */
extern void *D_0023B0B8[];
extern void *D_0023B0C0[];
extern Vec4f **D_006F4CE8[];
extern void (*D_006F74F0[])(Thing *t, s32 a);
extern DrawObjFull *D_0023BFA8; /* who hit it */
extern DrawObjFull *D_0023BFAC; /* its target */
extern s16 D_0023BFB0;          /* (a loop's counter) */
extern u8 D_0023BF7C;           /* frames per game frame */
extern u32 D_00306500;          /* buttons held */
extern DrawObjFull D_00476DD0[];
extern f32 D_00239CF0;          /* 0.3 */
extern f32 D_00239D14;
extern f32 D_00239E38;

void *memset(void *p, s32 c, u32 n);
s32 func_001AF510(void);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
f32 func_00341860(f32 x);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4B0(Thing *t);
void func_0055C4E0(Thing *t);
f32 func_00579440(Thing *t, s8 who);
ret_u16 func_005796E0(Thing *t, s8 who);
s32 func_00579C10(Thing *t);
void func_005AF010(Thing *t, s8 n);
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start);
void func_006031B0(Thing *t);
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
s32 func_006055F0(Thing *t, f32 *pos, u32 a);
s16 func_00605690(Thing *t, f32 *pos, s32 a, u32 wide, s8 n);
DrawObjFull *func_00605D80(Thing *t);
void func_0060DE90(Thing *t, u8 kind);
s32 func_0060DFA0(Thing *t);
s32 func_0060EF30(Thing *t);
s8 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_006352B0(DrawObjFull *o);
void func_006352F0(DrawObjFull *o);
void func_00658630(Thing *t);

s32 func_006374C0(DrawObjFull *o);
void func_00603830(Rot4 rot, const f32 *v, f32 *out);
u32 func_00603940(Thing *t, DrawObjFull *o);
void func_0069A6E0(Thing *t);
s32 func_0069A7B0(Thing *t);
s32 func_0069ABF0(Thing *t);
void func_0069BA10(Thing *t, s32 motion, u32 blend, s32 unused, f32 start);
void func_0069BA80(Thing *t);
void func_0069BB40(Thing *t);
void func_0069BB90(Thing *t);
s32 func_0069BBE0(Thing *t);
void func_0069BD60(Thing *t);
void func_0069BDA0(Thing *t);

#define SKIP D_0023BF7C
#define ENDED(t) (func_0055C030(t, 1.0f) > 0)
#define EITHER() ((D_0048BF60.unk18 & 1) + 2)   /* one of two motions of turning round */

#define ACT4(t, a, b, c, d) \
    (t)->act[0] = (a); \
    (t)->act[1] = (b); \
    (t)->act[2] = (c); \
    (t)->act[3] = (d);

/* What it can be hit on. */
#define SPHERE(t, n) \
    (t)->unkC70 = *D_006F4CE8[0][n]; \
    (t)->unk1AC = (t)->unkC70; \
    (t)->unk1BC = (t)->unk1AC;

/* The frames until it may turn again. */
#define LATER(t) WORK(t)->wait = 240 / SKIP;

/* Each frame. */
void func_0069A200(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069A200(Thing *t) {
    t->unk54A = 0x18;
    if (t->unk4 == 0) {
        t->unk54A |= 5;
    }
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC37 = 0;
    t->unkC94 &= ~0x201;
    t->unkBA5 = 99;
    t->unkC82 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, f32, 0x4EC) = FIELD(t, f32, 0x4E8) = FIELD(t, f32, 0x4E4) = 0.0f;
    WORK(t)->holds = 0;
    D_0023BFAC = t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, D_0023BFAC->kind);
    }
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    if (t->unk13F != 0) {
        func_0069BBE0(t);
    }
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_0069BDA0(t);
    if (WORK(t)->wait > 0) {
        WORK(t)->wait--;
    } else {
        WORK(t)->wait = 0;
    }
    if (WORK(t)->wait2 > 0) {
        WORK(t)->wait2--;
    } else {
        WORK(t)->wait2 = 0;
    }
    func_006031B0(t);
    func_0069BD60(t);
}
#endif

/* Action 0: starts. */
void func_0069A3D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069A3D0(Thing *t) {
    D_0023BFAC = &D_00476DD0[func_0060DFA0(t) & 0xFF];
    t->target = D_0023BFAC;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0069BB40(t);
    t->visible = 1;
    t->shadow = 0;
    t->unkC94 |= 0x201;
    func_0069BA10(t, 0, 0, 0, 0.0f);
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    *(u8 *)&WORK(t)->wait2 = 0;
    t->unkC94 = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->unkC26 = 0;
    t->maxHp = t->hp;
    for (D_0023BFB0 = 0; D_0023BFB0 < t->anims->per; D_0023BFB0++) {
        t->layers[D_0023BFB0].unk10[0xB] = 0;
    }
    t->unk1A8 = D_0023B0B8[0];
    t->unk1D8 = D_0023B0C0[0];
    SPHERE(t, t->unk4)
    t->pos[1] = -1280.0f;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 4;
    t->unkBDA = 0x100;
    t->unkBDC = 0x180;
    func_005AF010(t, 1);
    if (t->hp <= 0) {
        ACT4(t, 4, 0, 2, 99)
        t->unkBA5 = 1;
        t->pos[1] += 20.0f;
        t->unk1A8 = NULL;
        func_0069BA10(t, 0xF, 10, 0, 0.0f);
    }
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
}
#endif

/* Action 1: about. */
void func_0069A620(Thing *t) {
    D_006FC4C0[t->act[1]](t);
}

/* Waits out of sight until someone comes along the edge. */
void func_0069A640(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x1C;
    case 0:
        t->act[2] = 1;
        t->visible = 0;
        t->unk54A = 7;
        break;
    case 1:
        if (WORK(t)->wait == 0 && func_0069A7B0(t) != 0) {
            func_0069A6E0(t);
            ACT4(t, 2, 0, 0xFF, 0)
        }
        break;
    }
}

/* Where it comes up: by them, or one time in three anywhere along the edge. */
#ifdef NON_MATCHING   /* first draft */
void func_0069A6E0(Thing *t) {
    t->pos[0] = 450.0f;
    t->pos[2] = D_0023BFAC->unk38[2];
    t->rot[1] = 0x4000;
    if ((u16)((func_001ADEF0(1) & 0xFFFF) % 3u) != 0) {
        t->pos[2] = 5700 + 100.0f * (u32)(u16)((func_001ADEF0(1) & 0xFFFF) % 20u);
    }
}
#endif

/* Whether someone is on the edge (its target then); it also comes when CIRCLE is held. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0069A7B0(Thing *t) {
    DrawObjFull *who;
    s16 i;

    for (i = 0; i < 4; i++) {
        who = &D_00476DD0[i];
        if (func_006374C0(who) == 0 && !(who->unk38[2] < 5700) && who->unk38[2] <= 7800
            && !(who->unk38[0] <= 1000.0f) && who->unk38[0] < 1200.0f) {
            t->unkC26 = i;
            D_0023BFAC = who;
            t->target = who;
            return 1;
        }
    }
    return (D_00306500 & 0x20) != 0;
}
#endif

/* Swims from one route point to the next, turning round now and then. */
void func_0069A8C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069A8C0(Thing *t) {
    f32 dx, dz, dist;

    if (func_0069ABF0(t) != 0) {
        ACT4(t, 5, 0, 0xFF, 0)
        func_0055C030(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        t->unkE = D_0023B0A8[func_001ADEF0(1) & 0xFFFF & 3];
        t->unkE = t->unkE / SKIP;
        t->unkC36 = 0x3B;
    case 0:
        t->act[2] = 1;
        if (D_006FC5D4[0] != (u16)t->layers[0].frame) {
            func_0069BA10(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        dx = t->unkC44[0] - t->pos[0];
        dz = t->unkC44[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (WORK(t)->wait == 0 && func_006055F0(t, t->unkC44, 0x6388) == 0) {
            t->act[2] = 3;
            LATER(t)
            func_0069BA10(t, EITHER(), 10, 0, 0.0f);
            func_0055C4B0(t);
            break;
        }
        if (dist <= 150.0f) {
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        }
        if (t->padC83 != 0) {
            t->rot[1] += func_00605690(t, t->unkC44, 0x2D8, 0x3FFC, 0);
        } else {
            t->rot[1] += func_00605690(t, t->unkC44, 0x16C, 0x3FFC, 1);
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            func_0069BA80(t);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] = 1;
            t->unkC = 6 / SKIP;
            t->rot[1] ^= -0x8000;
            func_0069BA10(t, 0, 0, 0, 0.0f);
        }
        break;
    }
}
#endif

/* Whether someone is in the water: it goes for them. */
s32 func_0069ABF0(Thing *t) {
    DrawObjFull *who;
    s16 i;

    for (i = 0; i < 4; i++) {
        who = &D_00476DD0[i];
        if (func_006374C0(who) != 0) {
            t->unkC26 = i;
            D_0023BFAC = who;
            t->target = who;
            return 1;
        }
    }
    return 0;
}

/* Action 2: at someone. */
void func_0069AC90(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069AC90(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 4;
    D_006FC4D0[t->act[1]](t);
}
#endif

/* Comes up out of the water, over the edge and back in. */
void func_0069ACD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069ACD0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        func_005AF010(t, 1);
        t->pos[1] = -1380;
        if (D_006FC5D4[0] != (u16)t->layers[0].frame) {
            func_0069BA10(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->pos[0] <= 500.0f)) {
            t->act[2]++;
            t->unk32 = 0xFF;
            t->act[3] = 2;
            t->pos[1] = -1280.0f;
            func_0069BA10(t, 5, 10, 0, 0.0f);
        }
        break;
    case 2:
        t->unk32 = 0xFF;
        if (ENDED(t)) {
            t->act[2]++;
            func_0069BA10(t, EITHER(), 10, 0, 0.0f);
            func_0055C4B0(t);
        }
        break;
    case 3:
        if (ENDED(t)) {
            t->act[2]++;
            t->rot[1] ^= -0x8000;
            func_0069BA10(t, 0, 0, 0, 0.0f);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        t->pos[0] -= 1.0f;
        if (t->pos[0] < 250.0f) {
            t->act[2]++;
            WORK(t)->velY = -6.0f;
            t->unkD0 = 0.0f;
        }
        break;
    case 5:
        func_0055C030(t, 1.0f);
        t->pos[1] += WORK(t)->velY;
        t->unkC0[1] += t->unkD0;
        if (t->pos[1] <= -1380) {
            func_0069BA80(t);
            WORK(t)->wait = 120 / SKIP;
            WORK(t)->wait += (s16)(func_001ADEF0(1) & 0xFFFF & 0x3F);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        t->act[3]++;
        WORK(t)->velY = 10.0f;
        t->unkD0 = 0.0f;
        break;
    case 1:
        t->pos[1] += WORK(t)->velY;
        t->unkC0[1] += t->unkD0;
        if (!(t->pos[1] < -1280.0f)) {
            t->act[3]++;
            t->pos[1] = -1280.0f;
        }
        break;
    }
}
#endif

/* Goes for one in the water: from the middle of the pool, takes hold of them, and shakes them if it did. */
void func_0069B050(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069B050(Thing *t) {
    f32 mid[3];
    f32 ofs[3];
    f32 out[3];
    Rot4 to;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2]++;
        t->act[3] = 0;
        t->unkB1E = 0;
        func_0069BA10(t, 6, 10, 0, 0.0f);
        SPHERE(t, 0)
        return;
    case 1:
        if (ENDED(t)) {
            t->act[2]++;
            mid[0] = 1700;
            mid[1] = -1280.0f;
            mid[2] = 6800;
            func_00346CD0(to.v, D_0023BFAC->unk38, mid);
            ofs[0] = 0.0f;
            ofs[1] = 0.0f;
            ofs[2] = 400.0f;
            func_00603830(to, ofs, out);
            t->pos[0] = D_0023BFAC->unk38[0] + out[0];
            t->pos[2] = D_0023BFAC->unk38[2] + out[2];
            func_00346CD0(to.v, t->pos, D_0023BFAC->unk38);
            t->rot[1] = to.v[1];
            func_0069BA10(t, 7, 10, 0, 0.0f);
        }
        break;
    case 2:
        if (ENDED(t)) {
            if (t->unkB1E == 1) {
                t->unk32 = 0xFF;
                t->act[2]++;
                FIELD(t->unkB24, u8, 0xB1E) = 0x62;
                func_0069BA10(t, 8, 0, 0, 0.0f);
                func_0055C4B0(t);
            } else {
                t->act[2] = 4;
                func_0069BA10(t, 9, 10, 0, 0.0f);
                func_0055C4B0(t);
                return;
            }
        }
        break;
    case 3:
        t->unk32 = 0xFF;
        if (ENDED(t)) {
            t->act[2]++;
            func_0069BA10(t, 9, 10, 0, 0.0f);
            func_0055C4B0(t);
        }
        break;
    case 4:
        t->unk32 = 0xFF;
        if (ENDED(t)) {
            func_0069BA80(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (t->unkB1E == 1) {
            t->act[3] = 1;
            if (func_00579C10(t) != 0) {
                t->act[3] = 2;
                WORK(t)->holds = 1;
            }
        }
        break;
    case 1:
        break;
    case 2:
        WORK(t)->holds = 1;
        break;
    }
}
#endif

/* Action 5: after who is in the water. */
void func_0069B3E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069B3E0(Thing *t) {
    *(Vec3 *)t->unkC44 = *(Vec3 *)D_0023BFAC->unk38;
    D_0023B0A0[t->act[1]](t);
}
#endif

void func_0069B420(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069B420(Thing *t) {
    if ((func_0069ABF0(t) & 0xFF) == 0) {
        func_0069BA80(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (WORK(t)->wait == 0 && func_006055F0(t, t->unkC44, 0x6388) == 0) {
            goto round;
        }
        if (D_006FC5D4[0] != (u16)t->layers[0].frame) {
            func_0069BA10(t, 0, 10, 0, 0.0f);
        }
        break;
    case 1:
        if (WORK(t)->wait == 0 && func_006055F0(t, t->unkC44, 0x6388) == 0) {
round:
            t->act[2] = 2;
            LATER(t)
            func_0069BA10(t, EITHER(), 10, 0, 0.0f);
            func_0055C4B0(t);
            return;
        }
        func_0055C030(t, 1.0f);
        if (func_0060EF30(t) != 0 && func_00603640(t, D_0023BFAC, 0x5550, 500.0f, 0) != 0) {
            func_0069BB90(t);
            return;
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            func_0069BA10(t, 0, 0, 0, 0.0f);
        }
        return;
    }
    if (t->padC83 != 0) {
        t->rot[1] += func_00605690(t, t->unkC44, t->unkBDC, 0x1FFE, 0);
    } else {
        t->rot[1] += func_00605690(t, t->unkC44, t->unkBDA, 0x6AA4, 1);
    }
}
#endif

/* Action 3: hit. */
void func_0069B6D0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006FC4E0[t->act[1]](t);
}

void func_0069B720(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069B720(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        t->unk9A = D_0023B0B0[t->unkB1F];
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        func_0069BA10(t, motion, 10, 0, 0.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) != 0) {
            func_0069BA80(t);
        }
        break;
    }
}
#endif

/* Action 4: dies, and comes up to the surface. */
void func_0069B820(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069B820(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
        func_006352B0(D_0023BFAC);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 1;
        t->hp = -1;
        D_0071A030[t->set].hp = -1;
        t->unkC = 50;
        t->unk1A8 = NULL;
        func_0069BA10(t, 0xE, 10, 0, 0.0f);
        break;
    case 1:
        if (func_0055C030(t, D_00239D14) != 0) {
            t->act[2] = 99;
            func_0069BA10(t, 0xF, 10, 0, 0.0f);
        }
        break;
    default:
        func_0055C030(t, 1.0f);
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[3]++;
            t->unkCC = D_00239CF0;
            t->unkD0 = D_00239E38;
            t->unkD4 = 20.0f + t->pos[1];
        }
        break;
    case 2:
        t->unkBA5 = 1;
        t->pos[1] += t->unkCC;
        t->unkC0[1] += t->unkD0;
        if (t->unkD4 <= t->pos[1]) {
            t->act[3]++;
            t->pos[1] = t->unkD4;
        }
        break;
    default:
        t->unkBA5 = 1;
        break;
    }
}
#endif

/* Starts a motion. */
void func_0069BA10(Thing *t, s32 motion, u32 blend, s32 unused, f32 start) {
    for (D_0023BFB0 = 0; D_0023BFB0 < t->anims->per; D_0023BFB0++) {
    }
    func_006030A0(t, (s16)motion, blend, start);
    func_0055C4E0(t);
}

/* Lets go of everything and goes about again. */
void func_0069BA80(Thing *t) {
    func_006050D0(t);
    func_0069BB40(t);
    t->unk1A8 = D_0023B0B8[0];
    t->unk1D8 = D_0023B0C0[0];
    SPHERE(t, t->unk4)
}

void func_0069BB40(Thing *t) {
    if (t->unk4 == 0) {
        ACT4(t, 1, 0, 0xFF, 0)
    } else {
        ACT4(t, 1, 1, 0xFF, 0)
    }
}

void func_0069BB90(Thing *t) {
    if (t->unk4 == 0) {
        ACT4(t, 1, 0, 0xFF, 0)
    } else {
        ACT4(t, 2, 1, 0xFF, 0)
    }
}

/* Hit: the wound, and what it does. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0069BBE0(Thing *t) {
    s8 how;

    D_0023BFA8 = func_00605D80(t);
    t->unk11C = D_0023BFA8;
    t->unkB1F = (u16)(func_00603940(t, D_0023BFA8) & 0xFFFF & 0xC000) >> 14;
    t->unk10 = 8 / SKIP;
    FIELD(t, u8, 0x115) |= 1;
    how = func_0060F0C0(t, D_0023BFA8, 1000);
    D_006F74F0[t->pad140[1]](t, 0x1A);
    D_0071A030[t->set].hp = t->hp;
    func_006352F0(D_0023BFA8);
    if (how == 1) {
        t->unk32 = 0xFF;
        ACT4(t, 4, 0, 0xFF, 0)
        func_006352B0(D_0023BFA8);
        return 1;
    }
    switch (t->pad140[0]) {
    case 0:
        break;
    case 1:
        ACT4(t, 3, 1, 0xFF, 0)
        break;
    case 2:
        ACT4(t, 3, 2, 0xFF, 0)
        break;
    }
    return 1;
}
#endif

/* The other consoles are told. */
void func_0069BD60(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* Kept at the water's height, unless an action moves it. */
void func_0069BDA0(Thing *t) {
    if (t->unkBA5 == 99) {
        t->pos[1] = -1280.0f;
    }
}

/* Whether a player is in the water (the kinds of swimming). */
#ifdef NON_MATCHING   /* first draft */
s32 func_006374C0(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0x21:
    case 0x22:
    case 0x23:
        return 1;
    case 0x24:
        return 1;
    }
    return 0;
}
#endif

/* v turned by a rotation, into out. */
void func_00603830(Rot4 rot, const f32 *v, f32 *out) {
    f32 m[16];
    Vec3 a;
    Vec3 r;

    a = *(Vec3 *)v;
    func_00340310(rot.v[0], rot.v[1], rot.v[2], m);
    func_001913A0(&r.x, &a.x, m);
    *(Vec3 *)out = r;
}

/* From which side o hit it, in quarters round its front. */
u32 func_00603940(Thing *t, DrawObjFull *o) {
    return (s16)((s16)func_005796E0(t, o->kind) - (s16)(t->rot[1] - 0x2000)) & 0xFFFF;
}

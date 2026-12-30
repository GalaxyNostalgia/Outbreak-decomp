#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "vecinl.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
u16 func_001ADEF0(s32 which);
#endif

/* GAME.BIN: enemy kind 9 (D_006D7110; model 0xA): the moth's young in scenario 0x23 (room 0x13). They wait, drop
   down once their set's flag comes (6), crawl about (1), come to who they notice (5) and spit poison (2). */

typedef void (*LarvaFn)(DrawObjFull *o);

extern LarvaFn D_006D7470[];    /* the states, by action */
extern LarvaFn D_006D7490[];    /* 1: about, by step */
extern LarvaFn D_0023A8C8[];    /* 5: after somebody */
extern u8 D_006D74A0[][4];      /* 1 / 1: motions, one after another (0xFF ends) */
extern u8 D_006D74B0[];         /* what it does next: alone, */
extern u8 D_006D74C0[][4];      /* having noticed someone, */
extern u8 D_006D7500[][4];      /* near him */
extern u8 D_006D7540[];         /* by where it is hit from: the motions thrown and lying, and which of them */
extern u8 D_006D7541[];
extern u8 D_006D7542[][3];
extern u8 D_006D754E;
extern u16 D_006D6434[];        /* a motion's number */
extern u16 D_006D644C[];
extern s32 D_0023A840;          /* its hit boxes, alive and dead */
extern s32 D_0023A844;
extern s16 D_0023A8D0[];
extern s16 D_0023A8D8[];
extern Vec4f **D_006F4CA8[];
extern void (*D_006F74F0[])(DrawObjFull *o, s32 a);   /* the wounds, by unk141 */
extern u8 D_0071A030[][0x60];   /* the sets */
extern DrawObjFull D_00476DD0[8];
extern DrawObjFull *D_0023BE60; /* who hit it */
extern DrawObjFull *D_0023BE64; /* who it is after */
extern u8 D_0023BE68;
extern s8 D_0023BE6C;
extern s16 D_0023BE70;
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239D50;
extern f32 D_00239E48;
extern f32 D_00239E4C;

#define SKIP            D_0023BF7C
#define HOW(o)          FIELD(o, u8, 0xC36)     /* (online) what it does */
#define FLAGS(o)        FIELD(o, s32, 0xC94)
#define DIST(o)         FIELD(o, f32, 0xBD4)
#define MOTION(o)       FIELD(o, u16, 0x1F2)
#define SET8(o, n)      D_0071A030[(o)->unkB98][n]
#define THROWN(o)       ((f32 *)((u8 *)(o) + 0xCD8))
#define TO(o)           ((f32 *)((u8 *)(o) + 0xC44))
#define NODE(o)         FIELD(o, s8, 0xC9A)
#define NEXT_NODE(o)    FIELD(o, u8, 0xC9B)
#define AFTER(o)        FIELD(o, u8, 0xCE6)
#define WAY(o)          FIELD(o, u8, 0xCE7)
#define FALL(o)         FIELD(o, u8, 0xCE8)
#define STATE(o, a, b, c) \
    (o)->act[0] = a;    \
    (o)->act[1] = b;    \
    (o)->act[2] = c;    \
    (o)->act[3] = 0;
/* Its box: four values copied three times. */
#define BOXES(o) \
    *(Vec4f *)&FIELD(o, f32, 0xC70) = *D_006F4CA8[0][0]; \
    *(Vec4f *)&FIELD(o, f32, 0x1AC) = *(Vec4f *)&FIELD(o, f32, 0xC70); \
    *(Vec4f *)&FIELD(o, f32, 0x1BC) = *(Vec4f *)&FIELD(o, f32, 0x1AC);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

s32 func_001AF510(void);
void *memset(void *p, s32 c, u32 n);
void func_0018F7C0(f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
f32 func_00191690(f32 *v);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_005524F0(DrawObjFull *o, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);
ret_s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_0055C4B0(DrawObjFull *o);
void func_0055C4E0(DrawObjFull *o);
void func_00576690(DrawObjFull *o, s8 n);
f32 func_00579440(DrawObjFull *o, s8 who);
void func_005AE6A0(DrawObjFull *o);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
ret_s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
void func_006030A0(DrawObjFull *o, s16 motion, u32 blend, f32 start);
void func_006031B0(DrawObjFull *o);
s32 func_006035C0(DrawObjFull *o, DrawObjFull *p, s32 angle, f32 r, u8 n);
u32 func_00603940(DrawObjFull *o, DrawObjFull *p);
s16 func_00603990(DrawObjFull *o, DrawObjFull *p);
s32 func_00604000(DrawObjFull *o, s32 a);
void func_00604750(DrawObjFull *o, f32 a, f32 b, s32 c, u8 d);
s16 func_00605690(DrawObjFull *o, f32 *pos, s32 a, u32 wide, s8 n);
DrawObjFull *func_00605D80(DrawObjFull *o);
void func_0060DE90(DrawObjFull *o, u8 kind);
s32 func_0060DFA0(DrawObjFull *o);
s32 func_0060EF30(DrawObjFull *o);
void func_006352B0(DrawObjFull *o);
void func_006352F0(DrawObjFull *o);
void func_00658630(DrawObjFull *o);

s32 func_005A2230(DrawObjFull *o);
void func_005A2730(DrawObjFull *o);
void func_005A3160(DrawObjFull *o, s16 motion, s32 unused, f32 start, f32 blend);
void func_005A3200(DrawObjFull *o);
void func_005A32B0(DrawObjFull *o);
void func_005A3390(DrawObjFull *o);
void func_005A3470(DrawObjFull *o);
s32 func_005A3550(DrawObjFull *o);
s32 func_005A36E0(DrawObjFull *o);
void func_005A3730(DrawObjFull *o);
void func_005A37B0(DrawObjFull *o);
s32 func_005A3890(DrawObjFull *o);

/* Turns towards where it goes: slowly, or (0xC83 clear) by what is in the way. */
#define TURN(o, a) \
    if (FIELD(o, u8, 0xC83) != 0) { \
        (o)->unk92 += func_00605690(o, TO(o), FIELD(o, s16, a), 0xE38, 0); \
    } else { \
        (o)->unk92 += func_00605690(o, TO(o), FIELD(o, s16, 0xBDA), 0x6AA4, FIELD(o, s8, 0xC84)); \
    }

void func_005A1BC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A1BC0(DrawObjFull *o) {
    o->unk54A = 0x14;
    FIELD(o, u8, 0x32) = 0;
    FIELD(o, u8, 0xC82) = 0;
    HOW(o) = 0;
    FLAGS(o) &= ~0x201;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unkA0[0] = o->unk90;
    o->unkA0[1] = o->unk92;
    o->unkA0[2] = o->unk94;
    o->unkA0[3] = FIELD(o, s16, 0x96);
    FIELD(o, f32, 0x4EC) = 0.0f;
    FIELD(o, f32, 0x4E8) = 0.0f;
    FIELD(o, f32, 0x4E4) = 0.0f;
    D_0023BE64 = FIELD(o, DrawObjFull *, 0x24);
    if (D_0023BE64 != NULL) {
        DIST(o) = func_00579440(o, D_0023BE64->kind);
    }
    if (o->act[0] == 1 || o->act[0] == 5) {
        func_00604750(o, FIELD(o, f32, 0xBCC), FIELD(o, f32, 0xBD0), FIELD(o, s32, 0xC8C), 0);
    }
    if (FIELD(o, u8, 0x13F) != 0) {
        func_005A3550(o);
    }
    D_006D7470[o->act[0]](o);
    if (FIELD(o, u8, 0xC82) == 0) {
        func_00658630(o);
    } else {
        memset((u8 *)o + 0xC0, 0, 0xC);
    }
    func_006031B0(o);
    func_005A37B0(o);
}
#endif

/* 0: made. One whose set says so (0x2A) hangs above until flag 0x2E. */
void func_005A1D10(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A1D10(DrawObjFull *o) {
    u8 kind;

    if (o->unk544 <= 0) {
        STATE(o, 4, 0, 0x63)
        o->visible = 0;
        FIELD(o, u8, 0x32) = 0xFF;
        FIELD(o, s32, 0x1D8) = D_0023A844;
        return;
    }
    if (o->act[1] != 0) {
        if (SET8(o, 0x2E) != 0) {
            func_005A32B0(o);
        }
        return;
    }
    memset((u8 *)o + 0xBE8, 0, 4);
    memset((u8 *)o + 0xC, 0, 8);
    D_0023BE64 = &D_00476DD0[(u8)func_0060DFA0(o)];
    FIELD(o, DrawObjFull *, 0x24) = D_0023BE64;
    func_00340310(o->unk90, o->unk92, o->unk94, (f32 *)((u8 *)o + 0x50));
    if (SET8(o, 0x2A) != 0) {
        STATE(o, 6, 0, 0)
        FIELD(o, u8, 0xBA5) = 1;
        o->unkC = 60 / SKIP * SET8(o, 0x41);
        FIELD(o, f32, 0x170) = func_005E5B40(o->unk38, &kind, 1);
        func_005A3160(o, 0xE, 0, 0.0f, 0.0f);
    } else {
        o->act[1] = 1;
        func_005A3160(o, 0, 0, 0.0f, 0.0f);
    }
    o->visible = 1;
    FIELD(o, u8, 0x553) = 1;
    FIELD(o, f32, 0xF0) = 1.0f;
    FIELD(o, u8, 0xC80) = 0;
    FIELD(o, u8, 0xC82) = 0;
    AFTER(o) = 0;
    FLAGS(o) = 0;
    FLAGS(o) |= 0x201;
    NEXT_NODE(o) = 0;
    NODE(o) = 0;
    FIELD(o, u8, 0xC26) = 0;
    FIELD(o, s16, 0x546) = o->unk544;
    for (D_0023BE70 = 0; D_0023BE70 < FIELD(FIELD(o, u8 *, 0x51C), u8, 1); D_0023BE70++) {
        FIELD((u8 *)o + D_0023BE70 * 0x20, u8, 0x1FF) = 0;
    }
    FIELD(o, s32, 0x1A8) = 0;
    FIELD(o, s32, 0x1D8) = D_0023A840;
    BOXES(o)
    FIELD(o, s32, 0x190) = 0x20FFFF;
    FIELD(o, s32, 0x194) = 0;
    FIELD(o, u8, 0x551) = 0;
    FIELD(o, u8, 0x552) = 0;
}
#endif

/* 1: about, until it notices someone. */
void func_005A2000(DrawObjFull *o) {
    if (AFTER(o) == 0 && func_00604000(o, 250) != 0) {
        func_005A3390(o);
    } else {
        D_006D7490[o->act[1]](o);
    }
}

/* 1 / 0: stays where it is. */
void func_005A2070(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A2070(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0xFF:
        HOW(o) = 0x3D;
        /* fallthrough */
    case 0:
        o->act[2] = 1;
        if (MOTION(o) != D_006D6434[0]) {
            func_005A3160(o, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (--o->unkE <= 0) {
            func_005A3200(o);
        }
        break;
    }
    func_0055C030(o, 1.0f);
}
#endif

/* 1 / 1: a few motions, one after another. */
void func_005A2130(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A2130(DrawObjFull *o) {
    u8 m;

    if (o->act[2] == 0xFF) {
        o->unkE = 90 / SKIP;
        HOW(o) = 0x3D;
        func_005A3160(o, D_006D74A0[WAY(o)][0], 0, 0.0f, 10.0f);
        o->act[2] = 1;
    } else if (func_005A2230(o) != 0) {
        m = D_006D74A0[WAY(o)][o->act[2]++];
        if (m == 0xFF) {
            func_005A3200(o);
        } else {
            func_005A3160(o, m, 0, 0.0f, 10.0f);
        }
    }
}
#endif

/* Whether that motion is over. */
s32 func_005A2230(DrawObjFull *o) {
    if (MOTION(o) == 3) {
        func_0055C030(o, 1.0f);
        return --o->unkE <= 0;
    }
    return (u8)func_0055C030(o, 1.0f);
}

/* 1 / 2: crawls to the next node. */
void func_005A22A0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A22A0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0xFF:
        NEXT_NODE(o) = func_00602480(TO(o), o->unk38, NODE(o), 0, FIELD(o, s8, 0xB9D), o->unk92);
        if (NEXT_NODE(o) == -1) {       /* (never: it is unsigned) */
            func_005A3200(o);
            return;
        }
        o->unkE = D_0023A8D0[rnd() & 3];
        o->unkE = o->unkE / SKIP;
        HOW(o) = 0x3B;
        /* fallthrough */
    case 0:
        o->act[2] = 1;
        if (MOTION(o) != D_006D644C[0]) {
            func_005A3160(o, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        D_0023BE6C = func_0055C030(o, 1.0f);
        if (DIST(o) <= 30.0f) {
            if (D_0023BE6C != 0) {
                func_005A3200(o);
                return;
            }
            o->act[2]++;
        }
        TURN(o, 0xBDA)
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            func_005A3200(o);
        }
        break;
    }
}
#endif

/* 1 / 3: waits, crawls to the next node, and waits. */
void func_005A2490(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A2490(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->unkE = D_0023A8D8[rnd() & 3];
        o->unkE = o->unkE / SKIP;
        NEXT_NODE(o) = func_00602480(TO(o), o->unk38, NODE(o), 0, FIELD(o, s8, 0xB9D), o->unk92);
        HOW(o) = 0x3B;
        /* fallthrough */
    case 0:
        o->act[2] = 1;
        if (MOTION(o) != D_006D6434[0]) {
            func_005A3160(o, 0, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(o, 1.0f);
        }
        break;
    case 1:
        func_0055C030(o, 1.0f);
        if (--o->unkE <= 0) {
            o->act[2]++;
            if (MOTION(o) != D_006D644C[0]) {
                func_005A3160(o, 4, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            D_0023BE6C = func_0055C030(o, 1.0f);
            if (DIST(o) <= 30.0f) {
                if (D_0023BE6C != 0) {
                    o->act[2]++;
                    func_005A2730(o);
                } else {
                    o->act[3] = 1;
                }
            }
            TURN(o, 0xBDA)
        } else if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
            func_005A2730(o);
        }
        break;
    case 3:
        if (--o->unkE <= 0) {
            func_005A3200(o);
        }
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_005A2730(DrawObjFull *o) {
    o->unkE = D_0023A8D8[rnd() & 3];
    o->unkE = o->unkE / SKIP;
    if (MOTION(o) != D_006D6434[0]) {
        func_005A3160(o, 0, 0, 0.0f, 10.0f);
    }
}
#endif

/* 2: spits (from its bone 4, at frame 70). */
void func_005A27C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A27C0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 0;
        HOW(o) = 0x41;
        /* fallthrough */
    case 0:
        o->act[2]++;
        func_005A3160(o, 5, 0, 0.0f, 10.0f);
        return;
    case 1:
        if (!(o->unk1E4 < 70.0f)) {
            o->act[2]++;
            func_005524F0(o, (f32 *)((u8 *)o + 0x50), FIELD(FIELD(o, u8 *, 0x34), f32 *, 0x830) + 12, &o->unk90, 10, 0);
        }
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            func_005A3200(o);
            return;
        }
        break;
    }
    func_0055C030(o, 1.0f);
}
#endif

/* 5: after somebody. */
void func_005A28E0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A28E0(DrawObjFull *o) {
    D_0023A8C8[o->act[1]](o);
}
#endif

void func_005A2900(DrawObjFull *o);
#ifdef NON_MATCHING   /* one addition the other way round */
void func_005A2900(DrawObjFull *o) {
    func_00604000(o, 250);
    if (((Thing *)o)->unkBF8[FIELD(o, u8, 0xC26)] < 250) {
        func_005A3200(o);
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        HOW(o) = 0x40;
        /* fallthrough */
    case 0:
        o->act[2] = 1;
        if (MOTION(o) != D_006D644C[0]) {
            func_005A3160(o, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(o, 1.0f);
        if (func_006035C0(o, D_0023BE64, 0x2AA8, 200.0f, 0) != 0) {
            func_005A3470(o);
            return;
        }
        break;
    }
    TURN(o, 0xBDC)
}
#endif

/* 6: hangs above; its flag, a while, and it drops. */
void func_005A2A60(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A2A60(DrawObjFull *o) {
    o->unk54A = 7;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u8, 0x32) = 0xFF;
    switch (o->act[2]) {
    case 0:
        if (SET8(o, 0x2E) != 0) {
            o->act[2]++;
            SET8(o, 0x2A) = 0;
            FIELD(o, u8, 0xC2B) = 0;
            HOW(o) = 0x32;
        }
        break;
    case 1:
        if (--o->unkC <= 0) {
            o->act[2]++;
            THROWN(o)[1] = -10.0f;
            FIELD(o, f32, 0xD0) = -0.5f;
        }
        break;
    case 2:
        func_0055C030(o, 1.0f);
        o->unk38[1] += THROWN(o)[1];
        THROWN(o)[1] += FIELD(o, f32, 0xD0);
        if (o->unk38[1] < FIELD(o, f32, 0x170)) {
            o->act[2]++;
            o->unk38[1] = FIELD(o, f32, 0x170);
            func_005A3160(o, 0xF, 0, 0.0f, 0.0f);
            func_0055C4B0(o);
        }
        break;
    case 3:
        func_0055C030(o, 1.0f);
        if ((s8)FIELD(o, u8, 0x1F1) & 0x40) {
            func_005A3200(o);
        }
        break;
    }
}
#endif

/* 3: hit. */
void func_005A2C10(DrawObjFull *o) {
    SET8(o, 0x45) |= 0x10;
    D_0023BE60 = FIELD(o, DrawObjFull *, 0x11C);
    switch (o->act[2]) {
    case 0:
        func_0060DE90(o, o->kind);
        /* fallthrough */
    case 0xFF:
        if (o->act[2] == 0xFF) {
            HOW(o) = 0x1D;
        }
        o->act[2] = 1;
        o->unk10 = 2 / SKIP;
        THROWN(o)[0] = 0.0f;
        THROWN(o)[1] = 0.0f;
        THROWN(o)[2] = 5.0f;
        FIELD(o, f32, 0xCC) = 0.0f;
        FIELD(o, f32, 0xD0) = 0.0f;
        FIELD(o, f32, 0xD4) = D_00239D50;
        func_005A3160(o, 6, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (--o->unk10 <= 0) {
            o->act[2]++;
            o->unk10 = 6 / SKIP;
        }
        break;
    case 2:
        if (--o->unk10 > 0) {
            func_005A3730(o);
            THROWN(o)[2] += FIELD(o, f32, 0xD4);
        } else {
            o->act[2]++;
        }
        func_0055C030(o, 1.0f);
        break;
    case 3:
        if (func_0055C030(o, 1.0f)) {
            func_005A3200(o);
        }
        break;
    }
}

/* 4: dies: thrown, lies, and sinks into itself. */
void func_005A2DF0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A2DF0(DrawObjFull *o) {
    FLAGS(o) |= 0x201;
    FIELD(o, u8, 0x32) = 0xFF;
    D_0023BE60 = FIELD(o, DrawObjFull *, 0x11C);
    switch (o->act[2]) {
    case 0:
        func_0060DE90(o, o->kind);
        func_006352B0(D_0023BE60);
        /* fallthrough */
    case 0xFF:
        if (o->act[2] == 0xFF) {
            HOW(o) = 0x42;
        }
        o->act[2] = 1;
        o->unk10 = 2 / SKIP;
        o->unk544 = -1;
        FIELD(D_0071A030[o->unkB98], s16, 0x1C) = -1;
        THROWN(o)[0] = 0.0f;
        THROWN(o)[1] = 0.0f;
        THROWN(o)[2] = 6.0f;
        FIELD(o, f32, 0xCC) = 0.0f;
        FIELD(o, f32, 0xD0) = 0.0f;
        FIELD(o, f32, 0xD4) = D_00239E48;
        func_005A3160(o, D_006D7540[FALL(o) * 3], 0, 0.0f, 10.0f);
        func_0055C4E0(o);
        func_005AE6A0(o);
        break;
    case 1:
        if (--o->unk10 <= 0) {
            o->act[2]++;
            o->unk10 = 2 / SKIP;
        }
        break;
    case 2:
        if (--o->unk10 <= 0) {
            o->act[2]++;
        } else {
            func_005A3730(o);
            THROWN(o)[2] += FIELD(o, f32, 0xD4);
        }
        break;
    case 3:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
            o->unk10 = 20 / SKIP;
            func_005A3160(o, D_006D7541[FALL(o) * 3], 0, 0.0f, 5.0f);
        }
        break;
    case 4:
        func_0055C030(o, 1.0f);
        if (--o->unk10 <= 0) {
            o->act[2]++;
        }
        break;
    case 5:
        func_0055C030(o, 1.0f);
        o->unkB4[1] -= D_00239E4C;
        if (o->unkB4[1] <= 0.0f) {
            o->act[2] = 0x63;
            o->visible = 0;
            FIELD(o, u8, 0x32) = 0xFF;
            FIELD(o, s32, 0x1D8) = D_0023A844;
        }
        break;
    case 6:
        if (--o->unk10 <= 0) {
            o->visible = 1;
            FIELD(o, u8, 0x32) = 0;
            o->unkB4[1] = 1.0f;
            func_005A3200(o);
        }
        break;
    case 0x63:
        o->unk54A = 0xF;
        break;
    }
}
#endif

/* Its motion becomes the one numbered. */
#ifdef NON_MATCHING   /* first draft */
void func_005A3160(DrawObjFull *o, s16 motion, s32 unused, f32 start, f32 blend) {
    for (D_0023BE70 = 0; D_0023BE70 < FIELD(FIELD(o, u8 *, 0x51C), u8, 1); D_0023BE70++) {
    }
    func_006030A0(o, motion, (u32)blend, start);
    func_0055C4E0(o);
}
#endif

/* Done: what next. */
#ifdef NON_MATCHING   /* first draft */
void func_005A3200(DrawObjFull *o) {
    AFTER(o) = 0;
    func_005A32B0(o);
    FIELD(o, s32, 0x1A8) = 0;
    FIELD(o, s32, 0x1D8) = D_0023A840;
    BOXES(o)
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_005A32B0(DrawObjFull *o) {
    if (func_005A36E0(o) != 0) {
        return;
    }
    D_0023BE68 = rnd() & 0xF;
    STATE(o, 1, D_006D74B0[D_0023BE68], 0xFF)
    o->unkE = D_0023A8D8[rnd() & 3];
    o->unkE = o->unkE / SKIP;
    if (o->act[1] == 1) {
        WAY(o) = rnd() % 2;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_005A3390(DrawObjFull *o) {
    if (func_005A36E0(o) != 0) {
        return;
    }
    D_0023BE68 = rnd() & 0xF;
    STATE(o, D_006D74C0[D_0023BE68][0], D_006D74C0[D_0023BE68][1], 0xFF)
    AFTER(o) = D_006D74C0[D_0023BE68][3];
    o->unkE = D_0023A8D8[rnd() & 3];
    o->unkE = o->unkE / SKIP;
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_005A3470(DrawObjFull *o) {
    if (func_005A36E0(o) != 0) {
        return;
    }
    D_0023BE68 = rnd() & 0xF;
    STATE(o, D_006D7500[D_0023BE68][0], D_006D7500[D_0023BE68][1], 0xFF)
    AFTER(o) = D_006D7500[D_0023BE68][3];
    o->unkE = D_0023A8D8[rnd() & 3];
    o->unkE = o->unkE / SKIP;
}
#endif

/* It was hit: always dies of it. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005A3550(DrawObjFull *o) {
    u8 *from;

    if ((u8)func_0060EF30(o) == 0) {
        return 0;
    }
    D_0023BE60 = func_00605D80(o);
    FIELD(o, DrawObjFull *, 0x11C) = D_0023BE60;
    from = D_006D7542[(u16)((u16)(func_00603940(o, D_0023BE60) & 0xFFFF & 0xC000) >> 14)];
    FIELD(o, u8, 0xB1F) = from[0];
    FIELD(o, s16, 0xCE4) = func_00603990(o, D_0023BE60);
    FIELD(o, u8, 0x115) |= 1;
    FIELD(o, u8, 0x32) = 0xFF;
    STATE(o, 4, 0, 0xFF)
    if (o->unk544 != 0x7FFF) {
        o->unk544 -= FIELD(o, s16, 0x138);
    }
    D_006F74F0[FIELD(o, u8, 0x141)](o, 0xA);
    func_006352F0(D_0023BE60);
    switch (FIELD(o, u8, 0x140)) {
    case 0:
        o->unk544 = -1;
        FIELD(o, s32, 0x1D8) = D_0023A844;
        FALL(o) = D_006D754E;
        func_006352B0(D_0023BE60);
        break;
    case 1:
    case 2:
        o->unk544 = -2;
        FALL(o) = from[0];
        FIELD(o, s32, 0x1D8) = D_0023A844;
        func_006352B0(D_0023BE60);
        break;
    }
    return 1;
}
#endif

/* (Online) 1 when it is another's: back to waiting. */
s32 func_005A36E0(DrawObjFull *o) {
    if ((u8)func_0060EF30(o) == 0) {
        STATE(o, 1, 0, 0)
        return 1;
    }
    return 0;
}

/* Thrown from where it was hit. */
#ifdef NON_MATCHING   /* first draft */
void func_005A3730(DrawObjFull *o) {
    f32 m[16];
    f32 v[4];

    func_0018F7C0(m);
    func_00340310(o->unk90, FIELD(o, s16, 0xCE4), o->unk94, m);
    func_001913A0(v, THROWN(o), m);
    vec_add(o->unk38, v);
}
#endif

void func_005A37B0(DrawObjFull *o) {
    if (func_001AF510() == 1) {
        func_00576690(o, FIELD(o, s8, 0xC36));
    }
}

/* (Online) where another says it is: whether to go there, and how fast. */
s32 func_005A37F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_005A37F0(DrawObjFull *o) {
    f32 d;

    if (func_005A3890(o) == 0) {
        return 0;
    }
    func_00340560((f32 *)((u8 *)o + 0xCB0), (f32 *)((u8 *)o + 0xCA4), o->unk38);
    d = func_00191690((f32 *)((u8 *)o + 0xCB0));
    FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCBE) - o->unk92;
    if (!(d < 500.0f)) {
        return 0;
    }
    if (d <= 200.0f) {
        FIELD(o, u8, 0xCCA) = 0;
    } else {
        FIELD(o, u8, 0xCCA) = 1;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING   /* first draft */
s32 func_005A3890(DrawObjFull *o) {
    u8 a = FIELD(o, u8, GAME(0xCC2, 0xCDA));

    return a == 1 || a == 5;
}
#endif

void func_005A38C0(DrawObjFull *o) {
    STATE(o, 7, 0, 0)
}

/* 7: (online) goes over to there in 20 steps, then does as told. */
void func_005A38E0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005A38E0(DrawObjFull *o) {
    f32 *d = (f32 *)((u8 *)o + 0xCB0);

    o->unk54A = 5;
    FIELD(o, u8, 0xC82) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, s16, 0xCBC) = 20;
        d[0] /= (f32)FIELD(o, s16, 0xCBC);
        d[1] /= (f32)FIELD(o, s16, 0xCBC);
        d[2] /= (f32)FIELD(o, s16, 0xCBC);
        FIELD(o, s16, 0xCC0) = FIELD(o, s16, 0xCC0) / FIELD(o, s16, 0xCBC);
        func_005A3160(o, 4, 0, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 1:
        func_0055C030(o, 1.0f);
        func_003404F0(o->unk38, d, o->unk38);
        o->unk92 += FIELD(o, s16, 0xCC0);
        if (--FIELD(o, s16, 0xCBC) <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + 0xCA4);
            o->unk92 = FIELD(o, s16, 0xCBE);
            o->act[0] = FIELD(o, u8, 0xCC2);
            o->act[1] = FIELD(o, u8, 0xCC3);
            o->act[2] = FIELD(o, u8, 0xCC4);
            o->act[3] = FIELD(o, u8, 0xCC5);
            o->unkC = FIELD(o, s16, 0xCC6);
            o->unkE = FIELD(o, s16, 0xCC8);
        }
        break;
    }
}
#endif

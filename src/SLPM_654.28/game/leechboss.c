#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0xB (D_006D7110; model 0x13), the giant leech at the boat of scenario 0x1C, and what goes
   with it, kind 0x19 (model 0x38): the skin on its head and its tail. It stays where it is, over the water or under
   it, strikes at whoever is near and spits. */

typedef struct {
    s16 v[4];
} Rot4;

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    f32 floor;          /* 0x00 */
    u8 unk4[0xC];
    s32 sound;          /* 0x10 (0xCE8) */
    s16 soundIn;        /* 0x14: frames until it is heard */
    s16 noBite;         /* 0x16: frames until it strikes near again, */
    s16 noSpit;         /* 0x18: and spits */
    u8 spits;           /* 0x1A */
    u8 tail;            /* 0x1B (0xCF3): 1 its tail is about, 2 comes out of the water */
    u8 side;            /* 0x1C */
    u8 angry;           /* 0x1D */
} LeechBossWork;
#define WORK(t) ((LeechBossWork *)&(t)->padCD0[8])

/* The tail's. */
typedef struct {
    u8 unk0[0xC];
    s16 splashIn;       /* 0x0C (0xCE4) */
    u8 row;             /* 0x0E: where it comes out (D_006D5B90) */
    u8 col;             /* 0x0F */
    u8 splash;          /* 0x10: 1 to come, 2 done */
} TailWork;
#define TAIL(t) ((TailWork *)&(t)->padCD0[8])

/* A leg-like growth of its, that swings. */
typedef struct {
    u8 step;            /* 0x00 */
    s8 wait;            /* 0x01 */
    s16 rot[4];         /* 0x02 */
    s16 vel[4];         /* 0x0A */
    s16 acc[4];         /* 0x12 */
    u8 bone;            /* 0x1A */
    u8 unk1B;
} Growth;               /* 0x1C */
extern Growth D_00720130[16];
extern u8 D_006FB960[16];       /* their bones */

typedef struct {
    s16 motion;
    s16 unk2[2];
} BossMotion;
extern BossMotion D_006FBA74[15];

extern EnemySet D_0071A030[];
extern DrawObjFull D_00476DD0[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern DrawObjFull *D_0023BF88; /* who hit it */
extern DrawObjFull *D_0023BF8C; /* its target */
extern u8 D_0023BF90;           /* (a random number) */
extern s16 D_0023BF94;          /* (a counter) */
extern Thing *D_0023BF98;       /* it, */
extern Thing *D_0023BE58;       /* as its parts see it */
extern u8 D_0023AFD8[8];        /* the motions it starts, by kind */
extern u8 D_0023AFE0[8];
extern u8 D_0023AFE8[8];
extern s16 D_0023AFF0[4];       /* how long it waits */
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern void *D_0023A7F4[];
extern void (*D_0023A808[1])(Thing *t);
extern void (*D_0023A80C[1])(Thing *t);
extern f32 D_00239D4C;          /* 0.8 */
extern Vec4f **D_006F4CCC[];
extern f32 D_006F4DC0[][3];
extern u8 D_006D5B90[4][8];
extern void (*D_006D5B70[])(Thing *t);  /* the parts' states */
extern void (*D_006FB870[])(Thing *t);  /* its states, by action */
extern void (*D_006FB890[])(Thing *t);
extern void (*D_006FB8B0[])(Thing *t);
extern void (*D_006FB8C0[])(Thing *t);
extern s16 D_006FB8E0[8][2];    /* where it splashes as it dies */
extern u8 D_006FB900[4][8];     /* what it does next */
extern u8 D_006FB920[16][4];
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */

void *memset(void *p, s32 c, u32 n);
ret_u16 func_001ADEF0(s32 n);
s32 func_001AF510(void);
f32 func_00191690(const f32 *v);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_005457D0(s32 what, s32 which);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C480(Thing *t, s32 bone, s16 *ang);
void func_0055C4B0(Thing *t);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s32 n);
GAME_T(void, s32) func_00578E40(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
f32 func_00579440(Thing *t, s8 who);
f32 func_005794A0(Thing *t, s8 i);
void func_005AEE40(f32 *pos);
void func_005AF010(Thing *t, s8 n);
void func_005B95C0(f32 *pos, f32 *size, s32 kind);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start);
void func_006031B0(Thing *t);
s32 func_006035C0(Thing *t, DrawObjFull *o, s32 angle, f32 r, u8 n);
void func_006037B0(Thing *t, f32 *from, f32 *to);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
DrawObjFull *func_00605D80(Thing *t);
s32 func_0060DFA0(Thing *t);
s32 func_0060E050(Thing *t);
s32 func_0060EA80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060EF30(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
void func_006352B0(DrawObjFull *o);
void func_006352F0(DrawObjFull *o);
s32 func_00636F60(DrawObjFull *o);
void func_00658630(Thing *t);
void func_006BE520(s8 n, Thing **o);
void func_006BE560(s8 n);

void func_0068CD20(Thing *t);
void func_0068DF20(Thing *t, f32 start, s16 n, u32 blend, s32 unused);
void func_0068DF90(Thing *t, u8 how);
void func_0068E200(Thing *t);
s32 func_0068E370(Thing *t);
u8 func_0068E490(Thing *t, f32 d);
u8 func_0068E5C0(Thing *t, f32 d);
void func_0068E6C0(Thing *t);
void func_0068E760(Thing *t);
s32 func_0068E9D0(Thing *t);
void func_0068EA60(Thing *t);
void func_0068EAB0(Thing *t);
void func_0068EAF0(Thing *t);
void func_0068EBF0(Thing *t, u8 i);
s32 func_0068EEE0(Thing *t);
void func_0055F130(Thing *t);
void func_0055F430(Thing *t);
u8 func_0055F500(Thing *t);

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define MOTION(t)   (u16)(t)->layers[0].frame
#define SPEED(t, n) D_006F4DC0[(t)->unkBA1][n]
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
/* Under water. */
#define UNDER(m)    ((m) == 0x66 || (m) == 0x67 || (m) == 0x70)
#define LOOPED(t)   (FIELD(t, s8, 0x1F1) & 0x40)
#define RND(mask)   (rnd(1) & (mask))
#define BONE(t, n)  ((f32 **)((u8 *)(t)->model + 0x820))[n]
#define M_DIVE      2
#define M_UNDER     3

#define START(t, a, b)      \
    (t)->act[0] = (a);      \
    (t)->act[1] = (b);      \
    (t)->act[2] = 0xFF;     \
    (t)->act[3] = 0;

/* Its next sound, a moment later. */
#define SOUND(t, n) \
    WORK(t)->sound = (n); \
    WORK(t)->soundIn = 10 / D_0023BF7C;

#define UNHURT(t) \
    (t)->unk1A8 = D_0023AFF8[0]; \
    (t)->unk1D8 = D_0023B000[0]; \
    (t)->unkC70 = **D_006F4CCC[0]; \
    (t)->unk1AC = (t)->unkC70; \
    (t)->unk1BC = (t)->unk1AC;

/* It goes for its target when that is near enough. */
#define SEES(t) (func_00604000(t, 0xFA) != 0 && func_006035C0(t, D_0023BF8C, 0x2AA8, 1100, 0) != 0)

static inline u16 rnd(s32 n) {
    return func_001ADEF0(n);
}

/* A hit by its kind, on t. */
void func_0060DE90(Thing *t, u8 kind) {
    DrawObjFull *by = func_00605D80(t);

    t->unk11C = by;
    D_006F74F0[FIELD(t, u8, 0x141)](t, kind);
    func_006352F0(by);
}

/* What o shoots with: 1, 3 or not at all. */
u8 func_00636E20(DrawObjFull *o) {
    if (o->unk54F != 0x80) {
        return 0;
    }
    switch (FIELD(o, u8, 0xBCD)) {
    case 1:
        return 2;
    case 0:
        return 1;
    case 2:
        return 3;
    }
    return 0;
}

/* Each frame. */
void func_0068C2A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068C2A0(Thing *t) {
    Growth *g;

    t->unk54A = 0x10;
    t->unkC36 = 0;
    t->unkC94 &= ~1;
    WORK(t)->tail = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->unk32 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, f32, 0x4EC) = 0.0f;
    FIELD(t, f32, 0x4E8) = 0.0f;
    FIELD(t, f32, 0x4E4) = 0.0f;
    D_0023BF8C = t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, D_0023BF8C->kind);
    }
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    if (t->act[0] != 0 && t->act[0] != 4 && t->unk13F != 0) {
        func_0068E760(t);
    }
    if (WORK(t)->noBite > 0) {
        WORK(t)->noBite--;
    }
    if (WORK(t)->noSpit > 0) {
        WORK(t)->noSpit--;
    }
    func_0060EB00(t);
    D_006FB870[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (WORK(t)->soundIn != 0 && --WORK(t)->soundIn <= 0) {
        func_001B79B0(t, WORK(t)->sound, 0);
        WORK(t)->soundIn = 0;
    }
    func_006031B0(t);
    if (t->act[0] != 4 && t->active != 0) {
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            func_0068EBF0(t, D_0023BF94);
        }
        for (D_0023BF94 = 1; D_0023BF94 < 16; D_0023BF94 += 2) {
            func_0055C480(t, D_00720130[D_0023BF94].bone, D_00720130[D_0023BF94].rot);
        }
        for (D_0023BF94 = 0; D_0023BF94 < 16; D_0023BF94 += 2) {
            g = &D_00720130[D_0023BF94];
            g->rot[0] = g[1].rot[0];
            g->rot[1] = g[1].rot[1];
            g->rot[2] = g[1].rot[2];
            g->rot[3] = g[1].rot[3];
            g->rot[0] = -g->rot[0];
            g->rot[1] = -g->rot[1];
            g->rot[2] = -g->rot[2];
            func_0055C480(t, g->bone, g->rot);
        }
    }
    func_0068EAB0(t);
    if (t->act[0] != 4) {
        t->pos[1] = 20.0f + WORK(t)->floor;
    }
    D_0071A030[t->set].hp = t->hp;
}
#endif

/* Action 0: starts. */
void func_0068C5D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068C5D0(Thing *t) {
    Thing *self;
    u8 kind;

    if (t->hp <= 0) {
        t->visible = 0;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[2] = 0x63;
        return;
    }
    self = t;
    func_006BE520(0, &self);
    D_0023BF8C = &D_00476DD0[(u8)func_0060DFA0(t)];
    t->target = D_0023BF8C;
    t->unkC26 = D_0023BF8C->kind;
    t->unkBD4 = 99999999;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0068E200(t);
    t->visible = 1;
    t->shadow = 0;
    t->unkC94 |= 0x201;
    func_0068DF20(t, 0.0f, 0, 0, 0);
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    WORK(t)->angry = 0;
    t->unkC2E = 0;
    t->unkC94 = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->maxHp = t->hp;
    WORK(t)->floor = func_005E5B40(t->pos, &kind, 0xFF);
    t->pos[1] = 20.0f + WORK(t)->floor;
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
        t->layers[D_0023BF94].unk10[0xB] = 0;
    }
    UNHURT(t)
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0xC;
    t->unk552 = 0;
    D_0023BF98 = t;
    WORK(t)->spits = rnd(0) & 0x7F;
    func_0068EAF0(t);
    func_005AF010(t, 0);
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
}
#endif

/* ---- 1: about ---- */

void func_0068C840(Thing *t) {
    D_006FB890[t->act[1]](t);
}

/* (1, 0), (1, 1): waits over the water. */
void func_0068C860(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068C860(Thing *t) {
    u8 n;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
        /* fall through */
    case 0:
        t->act[2] = 1;
        SOUND(t, 3)
        n = D_0023AFD8[t->act[1]];
        t->unkE = D_0023AFF0[RND(3)];
        t->unkE /= D_0023BF7C;
        if (MOTION(t) != D_006FBA74[n].motion) {
            func_0068DF20(t, 0.0f, D_0023AFD8[t->act[1]], 10, 0);
            return;
        }
        t->unk12 = 1;
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_0068DF90(t, 1);
        }
        if (SEES(t)) {
            func_0068E6C0(t);
            return;
        }
        break;
    }
    func_0055C030(t, SPEED(t, 0));
}
#endif

/* (1, 2): dives, and comes up again. */
void func_0068CA30(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068CA30(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (MOTION(t) != 0x66) {
            func_0068DF20(t, 0.0f, M_DIVE, 10, 0);
            func_0055C4B0(t);
        } else {
            func_0055C030(t, SPEED(t, 0));
        }
        break;
    case 1:
        if (ENDED(t, SPEED(t, 0))) {
            t->act[2]++;
            func_0068DF20(t, 0.0f, M_UNDER, 10, 0);
        }
        break;
    case 2:
        func_0055C030(t, SPEED(t, 0));
        if (LOOPED(t)) {
            func_0068DF90(t, 0);
        }
        if (SEES(t)) {
            func_0068E6C0(t);
        }
        break;
    }
}
#endif

/* (1, 3): raised, looking for someone it has noticed. */
void func_0068CBE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068CBE0(Thing *t) {
    if (t->unkBF8[t->unkC26] < 0xFA) {
        func_0068DF90(t, 1);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        SOUND(t, 3)
        if (D_006FBA74[6].motion != MOTION(t)) {
            func_0068DF20(t, 0.0f, 6, 10, 0);
        }
        break;
    case 1:
        func_0055C030(t, SPEED(t, 1));
        if (SEES(t)) {
            func_0068E6C0(t);
        }
        break;
    }
}
#endif

/* (1, 4): dives and stays under, until someone is near; 6: the same, faster (hit too hard). */
#ifdef NON_MATCHING   /* first draft */
void func_0068CD20(Thing *t) {
    f32 speed;
    u8 near;

    if (t->act[1] == 6) {
        speed = 1.5f;
    } else {
        speed = SPEED(t, 0);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
        /* fall through */
    case 0:
        if (t->act[1] == 6) {
            t->unkC2E = 0;
        }
        switch (MOTION(t)) {
        case 0x66:
            t->act[2] = 1;
            func_0055C030(t, speed);
            break;
        case 0x67:
            t->act[2] = 2;
            func_0055C030(t, speed);
            break;
        default:
            t->act[2] = 1;
            func_0068DF20(t, 0.0f, M_DIVE, 10, 0);
            func_0055C4B0(t);
            break;
        }
        break;
    case 1:
        func_0055C030(t, speed);
        if (LOOPED(t)) {
            near = func_0068E5C0(t, 1100);
            if (near != 0xFF && near != 0) {
                START(t, 1, 5)
                break;
            }
            t->act[2]++;
            func_0068DF20(t, 0.0f, M_UNDER, 10, 0);
        }
        break;
    case 2:
        func_0055C030(t, speed);
        near = func_0068E5C0(t, 1100);
        if (near != 0xFF && near != 0) {
            START(t, 1, 5)
        } else if (SEES(t)) {
            func_0068E6C0(t);
        }
        break;
    case 3:
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#endif

/* (1, 5): under water, about to strike. */
void func_0068CFC0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
        /* fall through */
    case 0:
        switch (MOTION(t)) {
        case 0x66:
            if (ENDED(t, SPEED(t, 0))) {
                t->act[2] = 2;
                func_0068DF20(t, 0.0f, 7, 10, 0);
                func_0055C4E0(t);
            } else {
                t->act[2] = 1;
            }
            break;
        case 0x67:
            t->act[2] = 2;
            func_0068DF20(t, 0.0f, 7, 10, 0);
            func_0055C4E0(t);
            break;
        case 0x70:
            t->act[2] = 2;
            func_0055C030(t, SPEED(t, 0));
            break;
        default:
            t->act[2] = 1;
            func_0068DF20(t, 0.0f, M_DIVE, 10, 0);
            func_0055C4B0(t);
            break;
        }
        break;
    case 1:
        func_0055C030(t, SPEED(t, 0));
        if (LOOPED(t)) {
            t->act[2]++;
            func_0068DF20(t, 0.0f, 7, 10, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, SPEED(t, 0));
        func_00604000(t, 0xFA);
        if (func_0068E370(t) == 0 && func_0068E5C0(t, 1100) == 0) {
            START(t, 1, 4)
        }
        break;
    }
}

void func_0068D230(Thing *t) {
    t->unk32 = 0xFF;
    func_0068CD20(t);
}

/* ---- 2: at someone ---- */

void func_0068D240(Thing *t) {
    D_006FB8B0[t->act[1]](t);
}

/* What a strike ends with. */
#define STRUCK(t) \
        func_0055C030(t, SPEED(t, 2)); \
        if (LOOPED(t)) { \
            if (t->act[1] == 0) { \
                WORK(t)->noBite = 360 / D_0023BF7C; \
            } \
            func_0068DF90(t, 0); \
        }

/* (2, 0): draws back and strikes. */
void func_0068D260(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068D260(Thing *t) {
    if (t->act[1] == 3) {
        WORK(t)->tail = 1;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
        /* fall through */
    case 0:
        t->act[2]++;
        func_0068DF20(t, 0.0f, 0xC, 10, 0);
        break;
    case 1:
        func_0055C030(t, SPEED(t, 2));
        if (LOOPED(t)) {
            t->act[2]++;
            func_0068DF20(t, 0.0f, D_0023AFE8[t->act[1]], 10, 0);
            SOUND(t, 2)
            func_0055C4B0(t);
            t->unkC37 = RND(7);
        }
        break;
    case 2:
        STRUCK(t)
        break;
    }
}
#endif

/* (2, 1), (2, 3): out of the water, with its head or its tail. */
void func_0068D430(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068D430(Thing *t) {
    u8 n;

    if (t->act[1] == 3) {
        WORK(t)->tail = 1;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
        /* fall through */
    case 0:
        t->act[2]++;
        if (t->act[1] == 3) {
            WORK(t)->tail = 2;
        }
        n = D_0023AFE8[t->act[1]];
        if (MOTION(t) == D_006FBA74[n].motion) {
            func_0055C030(t, SPEED(t, 2));
        } else {
            func_0068DF20(t, 0.0f, n, 10, 0);
        }
        SOUND(t, 2)
        t->unkC37 = RND(7);
        break;
    case 1:
        STRUCK(t)
        break;
    }
}
#endif

/* (2, 2): spits, four at once. */
void func_0068D5F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068D5F0(Thing *t) {
    f32 *mouth;
    u8 i;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
        /* fall through */
    case 0:
        t->act[2]++;
        func_0068DF20(t, 0.0f, D_0023AFE8[t->act[1]], 10, 0);
        func_0055C4B0(t);
        break;
    case 1:
        func_0055C030(t, SPEED(t, 0));
        if (!(t->layers[0].unk0 < 50.0f)) {
            t->act[2]++;
            mouth = BONE(t, 17) + 12;
            mouth[1] += 90.0f;
            mouth[2] -= 90.0f;
            for (i = 0; i < 4; i++) {
                func_005524F0(t, t->mtx, mouth, t->rot, GAME(0xB, 0x6), i);
            }
            WORK(t)->spits++;
            WORK(t)->spits &= 0x7F;
        }
        break;
    case 2:
        if (ENDED(t, SPEED(t, 0))) {
            WORK(t)->noSpit = 180 / D_0023BF7C;
            START(t, 1, D_0023AFE0[RND(7)])
        }
        break;
    }
}
#endif

/* ---- 3: hit ---- */

void func_0068D7F0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023BF88 = t->unk11C;
    D_006FB8C0[t->act[1]](t);
}

#define FLINCHES(t, n) \
    case 0: \
        func_0060DE90(t, t->kind); \
        /* fall through */ \
    case 0xFF: \
        func_0068DF20(t, 0.0f, n, 10, 0); \
        if (t->act[2] == 0xFF) { \
            t->unkC36 = 0x3E; \
        } \
        t->act[2] = 1; \
        break;

void func_0068D840(Thing *t) {
    switch (t->act[2]) {
    FLINCHES(t, 0xC)
    case 1:
        if (func_0055C030(t, SPEED(t, 0))) {
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* (3, 2): hard; when that was enough it dives. */
void func_0068D900(Thing *t) {
    switch (t->act[2]) {
    FLINCHES(t, 0xD)
    case 1:
        func_0055C030(t, SPEED(t, 0));
        if (LOOPED(t)) {
            if (t->unkC2E >= 1000) {
                t->act[2]++;
                func_0068DF20(t, 0.0f, M_DIVE, 10, 0);
                func_0055C4B0(t);
            } else {
                func_0068DF90(t, 0);
            }
        }
        break;
    case 2:
        func_0055C030(t, SPEED(t, 0));
        if (LOOPED(t)) {
            func_0068DF90(t, 0);
        }
        break;
    }
}

/* ---- 4: dies ---- */

/* Writhes, sinks (from its other place), and is gone; jobs1c.c's func_005457D0 (0x13) hears of it. */
void func_0068DA60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0068DA60(Thing *t) {
    Vec3 at;
    f32 size[3];
    u8 over;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023BF88 = t->unk11C;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
        func_006352B0(D_0023BF88);
        /* fall through */
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->unkC39 = 0;
        t->hp = -1;
        D_0071A030[t->set].hp = -1;
        t->unkC = 90 / D_0023BF7C;
        t->unkC38 = RND(7);
        t->unk12 = 1;
        D_0071A030[t->set].hp = -1;
        func_0068DF20(t, 0.0f, 0xD, 0, 0);
        func_0055C4B0(t);
        break;
    case 1:
        over = 0;
        if (--t->unkC <= 0) {
            over = 1;
        }
        if (func_0055C030(t, D_00239D4C)) {
            over = 1;
        }
        if (over != 0) {
            t->act[2]++;
            func_0068DF20(t, 0.0f, 0xE, 10, 0);
            func_0055C4B0(t);
            func_005457D0(0x13, 0);
            func_006BE560(0);
            t->act[3] = 1;
            t->unkC = 1;
        }
        break;
    case 2:
        func_0055C030(t, D_00239D4C);
        if (!(t->layers[0].unk0 < 334.0f)) {
            t->act[2]++;
            t->unk54A |= 7;
        }
        break;
    case 3:
        t->unk54A |= 7;
        if (func_0055C030(t, D_00239D4C)) {
            t->act[2] = 0x63;
            t->visible = 0;
            func_005457D0(0x13, 1);
            func_006BE560(0);
        }
        break;
    default:
        t->unk54A |= 7;
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->unkC < 0) {
            t->act[3]++;
            t->unk54A |= 7;
            t->pos[0] = 5800;
            t->pos[1] = -950;
            t->pos[2] = 4525;
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    default:
        t->unk54A |= 7;
        break;
    }
    if (D_006FBA74[14].motion == MOTION(t)) {
        if (!(t->layers[0].unk0 < 160.0f) && t->layers[0].unk0 <= 340.0f && --t->unk12 <= 0) {
            t->unk12 = RND(7) + 10;
            size[0] = 2.0f;
            size[1] = 2.0f;
            size[2] = 2.0f;
            t->unkC38 &= 7;
            at.x = t->pos[0] + D_006FB8E0[t->unkC38][0];
            at.y = 100.0f + t->pos[1];
            at.z = t->pos[2] + D_006FB8E0[t->unkC38][1];
            func_005B95C0(&at.x, size, 1);
            func_005B95C0(&at.x, size, 4);
            func_001B79B0(t, RND(1), 0);
            t->unkC38++;
            if (t->unkC38 >= 7) {
                t->unkC38 = RND(7);
            }
        }
        if (func_0060E050(t) != 0) {
            t->unkC36 = 0x59;
        }
    }
}
#endif

/* ---- what next ---- */

/* Motion n of its own from start, blended over so many frames. */
#ifdef NON_MATCHING   /* first draft */
void func_0068DF20(Thing *t, f32 start, s16 n, u32 blend, s32 unused) {
    for (D_0023BF94 = 0; D_0023BF94 < t->anims->per; D_0023BF94++) {
    }
    func_006030A0(t, n, blend, start);
    func_0055C4E0(t);
}
#endif

/* Whoever is nearest (0xFF: nobody). */
u8 func_0068E0F0(Thing *t) {
    u8 best = 0xFF;
    f32 near = 999999;
    f32 d;

    for (D_0023BF94 = 0; D_0023BF94 < 4; D_0023BF94++) {
        if (func_00634640(&D_00476DD0[D_0023BF94], 0) == 0 && !(D_00476DD0[best].unkBA0 & 8)
            && func_00636F60(&D_00476DD0[D_0023BF94]) == 0) {
            d = func_005794A0(t, D_0023BF94);
            if (d < near) {
                best = D_0023BF94;
                near = d;
            }
        }
    }
    return best;
}

/* On with something else. */
void func_0068DF90(Thing *t, u8 how) {
    u8 n;

    WORK(t)->angry = 0;
    n = func_0068E0F0(t);
    switch (n) {
    case 0:
        t->unkC26 = n;
        break;
    case 0xFF:
        t->unkC26 = 0;
        break;
    }
    t->target = &D_00476DD0[t->unkC26];
    D_0023BF8C = t->target;
    func_0068E200(t);
    HURT(t) |= 1;
    UNHURT(t)
    if (how == 1) {
        func_0055C030(t, SPEED(t, 0));
    }
}

/* At someone when it can be, else about, by where it is and whether they are near. */
#ifdef NON_MATCHING   /* first draft */
void func_0068E200(Thing *t) {
    u8 row;
    u16 m;

    if (func_00636F60(D_0023BF8C) != 0 || func_00634640(D_0023BF8C, 0) != 0 || (D_0023BF8C->unkBA0 & 8)) {
        START(t, 1, 4)
        return;
    }
    if (D_006FBA74[10].motion == MOTION(t)) {
        START(t, 1, 0)
        return;
    }
    if (func_0068E370(t) != 0) {
        return;
    }
    m = MOTION(t);
    if (UNDER(m)) {
        row = 2;
        if (func_0068E5C0(t, 800.0f)) {
            row = 3;
        }
    } else {
        row = 0;
        if (func_0068E5C0(t, 500.0f)) {
            row = 1;
        }
    }
    D_0023BF90 = RND(7);
    START(t, 1, D_006FB900[row][D_0023BF90])
}
#endif

/* Attacks the first of the players it can (nearest first): whether it does. */
s32 func_0068E370(Thing *t) {
    s16 i;
    u8 how;
    DrawObjFull *o;

    if ((u8)func_0060EF30(t) == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[t->unkBB6[i]];
        if (o->unkBA0 == GAME(0x178, 0x1C8)) {
            continue;
        }
        if (func_00634640(o, 0) != 0) {
            continue;
        }
        how = func_0068E490(t, t->unkBD4);
        if (how != 0xFF) {
            START(t, 2, how)
            t->unkC26 = i;
            t->target = &D_00476DD0[t->unkBB6[i]];
            return 1;
        }
    }
    return 0;
}

/* Its attack at distance d (0xFF: none): 0 near, 1 near from under water, 2 spit, 3 the tail. */
#ifdef NON_MATCHING   /* first draft */
u8 func_0068E490(Thing *t, f32 d) {
    u16 m;

    if ((u8)func_0060EF30(t) == 0) {
        return 0xFF;
    }
    if (t->pos[2] < 3860) {
        return 2;
    }
    if (!(d <= 1100)) {
        return 0xFF;
    }
    m = MOTION(t);
    if (UNDER(m)) {
        if (d <= 700.0f) {
            return 1;
        }
        return d <= 900.0f ? 3 : 0xFF;
    }
    if (WORK(t)->noBite == 0 && d <= 700.0f) {
        return 0;
    }
    return WORK(t)->noSpit > 0 ? 0 : 2;
}
#endif

/* Who is within d of it: a player + 1, 0 nobody (0xFF: not ours to say). */
u8 func_0068E5C0(Thing *t, f32 d) {
    s16 i;
    DrawObjFull *o;

    if ((u8)func_0060EF30(t) == 0) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (func_00634640(o, 0) == 0 && !(o->unkBA0 & 8) && func_00636F60(o) == 0
            && func_00579440(t, i) < d) {
            return i + 1;
        }
    }
    return 0;
}

/* It sees its target: strikes or spits. */
void func_0068E6C0(Thing *t) {
    if (func_0068E9D0(t) != 0) {
        return;
    }
    D_0023BF90 = RND(0xF);
    START(t, D_006FB920[D_0023BF90][0], D_006FB920[D_0023BF90][1])
    WORK(t)->angry = 1;
    if (t->unk4 == 1) {
        t->act[0] = 2;
        t->act[1] = 0;
    }
}

/* It was hit. */
#ifdef NON_MATCHING   /* first draft */
void func_0068E760(Thing *t) {
    s8 r;
    u8 with;
    u16 m;

    D_0023BF88 = func_00605D80(t);
    t->unk11C = D_0023BF88;
    if (D_0023BF88->type == 0) {
        m = MOTION(t);
        if (UNDER(m)) {
            with = func_00636E20(D_0023BF88);
            if (with == 2 || with == 0) {
                t->unk13F = 0;
                return;
            }
        }
    }
    r = func_0060F0C0(t, D_0023BF88, 1000);
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x13);
    D_0071A030[t->set].hp = t->hp;
    func_006352F0(D_0023BF88);
    if (r == 1) {
        t->unk32 = 0xFF;
        START(t, 4, 0)
        func_006352B0(D_0023BF88);
        return;
    }
    func_0068EA60(t);
    WORK(t)->side = func_0060EA80(t);
    switch (FIELD(t, u8, 0x140)) {
    case 0:
        if (r == 2) {
            START(t, 1, 6)
        }
        break;
    case 1:
        t->unk10 = 8 / D_0023BF7C;
        HURT(t) |= 1;
        START(t, 3, 1)
        if (r == 2) {
            START(t, 1, 6)
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        t->unk10 = 8 / D_0023BF7C;
        HURT(t) |= 1;
        START(t, 3, 2)
        if (r == 2) {
            START(t, 1, 6)
        }
        break;
    default:
        t->act[1] = 0;
        break;
    }
}
#endif

/* Not ours to say: it waits. */
s32 func_0068E9D0(Thing *t) {
    if ((u8)func_0060EF30(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023AFF0[RND(3)];
        t->unkE /= D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Diving or striking it doesn't flinch (but from what's 2). */
#ifdef NON_MATCHING   /* first draft */
void func_0068EA60(Thing *t) {
    if (FIELD(t, u8, 0x148) != 2) {
        u16 m = MOTION(t);

        if (m == 0x66 || m == 0xC8 || m == 0xC9 || m == 0xD3) {
            FIELD(t, u8, 0x140) = 0;
        }
    }
}
#endif

void func_0068EAB0(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* ---- its growths ---- */

#ifdef NON_MATCHING   /* first draft */
void func_0068EAF0(Thing *t) {
    s8 wait = 2;
    s16 hz = D_0023BF7C;
    s16 i;
    Growth *g;

    for (i = 0; i < 16; i++) {
        g = &D_00720130[i];
        g->step = 0;
        g->bone = D_006FB960[i];
        g->rot[0] = 0;
        g->rot[1] = 0;
        g->rot[2] = 0x666;
        g->vel[2] = 0x18A;
        g->vel[2] *= hz;
        g->acc[2] = 0;
        g->acc[2] *= hz;
    }
    for (i = 0; i < 16; i += 2) {
        g = &D_00720130[i];
        g[0].wait = g[1].wait = wait / D_0023BF7C;
        wait += 12;
    }
}
#endif

/* Out (1, 2), back (3, 4), and again. */
#ifdef NON_MATCHING   /* first draft */
void func_0068EBF0(Thing *t, u8 i) {
    Growth *g = &D_00720130[i];

    switch (g->step) {
    case 0:
        if (--g->wait > 0) {
            break;
        }
        g->step = 1;
        /* fall through */
    case 1:
        g->rot[2] += g->vel[2];
        if (g->rot[2] >= 0x71D) {
            g->step++;
            g->acc[2] = -20;
            g->acc[2] *= D_0023BF7C;
        }
        break;
    case 2:
        g->rot[2] += g->vel[2];
        g->vel[2] += g->acc[2];
        if (g->rot[2] >= 0x18E3) {
            g->step++;
            g->vel[2] = -g->vel[2];
            g->acc[2] = -g->acc[2];
            g->acc[2] = 0;
        }
        break;
    case 3:
        g->rot[2] += g->vel[2];
        g->vel[2] += g->acc[2];
        if (g->rot[2] < 0x9F4) {
            g->step++;
        }
        break;
    case 4:
        g->rot[2] += g->vel[2];
        if (g->rot[2] < 0x666) {
            g->step = 1;
            g->vel[2] = 0x18A;
            g->vel[2] *= D_0023BF7C;
        }
        break;
    case 5:
        if (--g->wait <= 0) {
            g->step = 1;
        }
        break;
    }
}
#endif

/* ---- online ---- */

/* Whether it can be moved to where another console has it (within 500). */
s32 func_0068EE40(Thing *t) {
    f32 d;

    if (func_0068EEE0(t) != 0) {
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        d = func_00191690(t->pull.step);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (!(d < 500.0f)) {
            return 0;
        }
        if (d <= 200.0f) {
            t->pull.walk = 0;
        } else {
            t->pull.walk = 1;
        }
        return 1;
    }
    return 0;
}

s32 func_0068EEE0(Thing *t) {
    return t->pull.act[0] == 1;
}

void func_0068EEF0(Thing *t) {
    t->act[0] = 5;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Action 5: it is. */
void func_0068EF10(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 20;
        t->pull.step[0] /= t->pull.time;
        t->pull.step[1] /= t->pull.time;
        t->pull.step[2] /= t->pull.time;
        t->pull.turn /= t->pull.time;
        if (t->pull.walk != 0) {
            func_0068DF20(t, 0.0f, 6, 10, 0);
            func_0055C4E0(t);
        } else {
            func_0068DF20(t, 0.0f, 5, 10, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pull.step, t->pos);
        t->rot[1] += t->pull.turn;
        if (--t->pull.time <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->pull.pos;
            t->rot[1] = t->pull.rot;
            t->act[0] = t->pull.act[0];
            t->act[1] = t->pull.act[1];
            t->act[2] = t->pull.act[2];
            t->act[3] = t->pull.act[3];
            t->unkC = t->pull.unkC;
            t->unkE = t->pull.unkE;
        }
        break;
    }
}

/* ---- its parts: its unk4 0 the skin, else the tail ---- */

/* Each frame. */
void func_0055EAB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0055EAB0(Thing *t) {
    D_0023BE58 = D_0023BF98;
    if (D_0023BF98 != NULL && D_0023BE58->type == 2 && D_0023BE58->kind == 0x13) {
        if (t->unk4 == 0) {
            t->unkC94 |= 4;
        }
        t->unkC94 |= 0x100;
        t->unk54A = 0x17;
        t->unkBA5 = 1;
        t->unkC36 = 0;
        t->unkC94 |= 0x201;
        D_006D5B70[t->act[0]](t);
        func_0055F430(t);
    }
}
#endif

/* Action 0: starts. */
void func_0055EB70(Thing *t) {
    if (t->unk4 == 0) {
        t->act[0] = 1;
        t->visible = 1;
        t->unk1D8 = D_0023A7F4[0];
        func_006030A0(t, 0, 0, 0.0f);
        func_0055C4E0(t);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
        t->act[0] = 3;
        t->visible = 0;
        t->rot[0] = -0x2000;
        t->unk1D8 = D_0023A7F4[0];
        TAIL(t)->row = rnd(2) & 3;
        TAIL(t)->col = rnd(0) & 7;
        func_006030A0(t, 1, 0, 0.0f);
        func_0055C4E0(t);
        t->unk554 = D_0023BE58->unk554;
        FIELD(t, u8, 0x33) = FIELD(D_0023BE58, u8, 0x33);
    }
    t->unkBA1 = D_0023BE58->unkBA1;
}

#define WITH_IT(t) \
    if (D_0023BE58->visible == 0) { \
        t->act[0] = 5; \
        t->visible = 0; \
        return; \
    }

/* Action 1: the skin. */
void func_0055EC70(Thing *t) {
    WITH_IT(t)
    D_0023A808[t->act[1]](t);
}

/* It moves as the head does. */
#define SKIN_IS(t, n, m, blend) \
        if (MOTION(t) != m) { \
            func_006030A0(t, n, blend, 0.0f); \
            func_0055C4E0(t); \
            return; \
        } \
        break;

void func_0055ECC0(Thing *t) {
    if (D_0023BE58->act[0] == 4) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
    }
    switch (func_0055F500(t)) {
    case 0:
        SKIN_IS(t, 0, 0x64, 10)
    case 2:
        SKIN_IS(t, 2, 0x71, 10)
    case 3:
        SKIN_IS(t, 3, 0x6F, 10)
    case 4:
        SKIN_IS(t, 4, 0x70, 0)
    case 5:
        SKIN_IS(t, 5, 0x72, 0)
    }
    func_0055C030(t, SPEED(t, 0));
}

/* Action 4: as it dies. */
void func_0055EE70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0055EE70(Thing *t) {
    WITH_IT(t)
    if (t->act[1] != 0) {
        func_0055C030(t, SPEED(t, 0));
    } else {
        t->act[1]++;
        func_006030A0(t, 2, 0, 0.0f);
        func_0055C4E0(t);
    }
}
#endif

void func_0055EF10(Thing *t) {
    t->visible = 0;
}

/* Action 2: the tail is up. */
void func_0055EF20(Thing *t) {
    WITH_IT(t)
    D_0023A80C[t->act[1]](t);
}

#define TAIL_GONE(t) \
    t->act[0] = 3; \
    t->visible = 0; \
    HURT(t) |= 1;

void func_0055EF70(Thing *t) {
    if (WORK(D_0023BE58)->tail != 1 || D_0023BE58->act[0] == 4) {
        TAIL_GONE(t)
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        /* fall through */
    case 0:
        t->act[2] = 1;
        t->unkC = 60 / D_0023BF7C;
        TAIL(t)->splash = 0;
        break;
    case 1:
        if (--t->unkC <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_006030A0(t, 1, 0, 0.0f);
            TAIL(t)->splash = 1;
            TAIL(t)->splashIn = 10 / D_0023BF7C;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (func_00579240(2, t, 0, 0x48, 1.0f) != 0) {
            t->act[2]++;
        }
        break;
    case 3:
        func_00578E40(4, t, 0, 1, 1.0f);
        if (func_0055C030(t, 1.0f)) {
            TAIL_GONE(t)
        }
        break;
    }
    func_0055F130(t);
}

/* Its splash, as it comes down 120 before it. */
#ifdef NON_MATCHING   /* first draft */
void func_0055F130(Thing *t) {
    Vec3 to;
    f32 from[4];
    f32 at[4];
    f32 size[3];

    switch (TAIL(t)->splash) {
    case 1:
        if (--TAIL(t)->splashIn <= 0) {
            at[0] = t->pos[0];
            at[1] = t->pos[1];
            at[2] = t->pos[2];
            from[2] = 120.0f;
            from[0] = 0.0f;
            from[1] = 0.0f;
            func_006037B0(t, from, &to.x);
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            at[0] += to.x;
            at[2] += to.z;
            TAIL(t)->splash++;
            func_005B95C0(at, size, 6);
        }
        break;
    case 0:
    case 2:
        break;
    }
}
#endif

/* Action 3: under water: comes up where it is told to (the leech's 2). */
void func_0055F220(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0055F220(Thing *t) {
    Vec3 to;
    Vec3 at;
    f32 from[3];

    t->visible = 0;
    if (WORK(D_0023BE58)->tail != 2) {
        return;
    }
    START(t, 2, 0)
    from[0] = 0.0f;
    from[1] = 0.0f;
    from[2] = D_006D5B90[TAIL(t)->row][TAIL(t)->col] * 10;
    from[2] += 300.0f;
    TAIL(t)->col++;
    if (TAIL(t)->col >= 8) {
        TAIL(t)->row++;
        TAIL(t)->row &= 3;
        TAIL(t)->col = 0;
    }
    func_006037B0(D_0023BE58, from, &to.x);
    t->pos[0] = D_0023BE58->pos[0] + to.x;
    t->pos[1] = D_0023BE58->pos[1];
    t->pos[2] = D_0023BE58->pos[2] + to.z;
    if (t->pos[2] < 3600.0f) {
        t->pos[2] = 3600.0f;
    }
    at.x = t->pos[0];
    at.y = t->pos[1];
    at.z = t->pos[2];
    at.y += 40.0f;
    from[2] += 50.0f;
    func_006037B0(D_0023BE58, from, &to.x);
    at.x = D_0023BE58->pos[0] + to.x;
    at.y = D_0023BE58->pos[1];
    at.z = D_0023BE58->pos[2] + to.z;
    if (at.z < 3550) {
        at.z = 3550;
    }
    func_005AEE40(&at.x);
    func_001B79B0(t, 0xF, 0);
}
#endif

void func_0055F430(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* The skin sits on the head's bone (17). */
void func_0055F470(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0055F470(Thing *t) {
    typedef struct {
        f32 m[16];
    } M;
    f32 *b;

    D_0023BE58 = D_0023BF98;
    if (D_0023BF98 != NULL && D_0023BE58->type == 2 && D_0023BE58->kind == 0x13) {
        b = BONE(D_0023BE58, 17);
        *(Vec3 *)t->pos = *(Vec3 *)&b[12];
        *(M *)t->mtx = *(M *)BONE(D_0023BE58, 17);
    }
}
#endif

/* The skin's motion for the one it does. */
u8 func_0055F500(Thing *t) {
    switch (MOTION(D_0023BE58)) {
    case 0xD2:
        return 3;
    case 0xD3:
        return 4;
    case 0xD4:
        return 2;
    case 0xCA:
        return 5;
    }
    return 0;
}

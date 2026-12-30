#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "model.h"

/* GAME.BIN: enemy kind 8 (D_006D7110; model 9): the small winged ones of scenario 0x23. One clings to a wall
   (1, 0-1), flies about once it was scared off (1, 2) until it finds a wall again, goes round the shaft of room
   0x18 and swoops up from below (1, 3), and flies at who is near (2, 0). unkBA3: 0 on a wall, 1 in the air. */

typedef void (*FlyerFn)(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;

/* The shaft's closed sides, four corners each. */
typedef struct {
    Vec3 v[3][4];
} Sides;

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 vel[3];         /* 0x28: the swoop's speed; or the normal of its wall */
    f32 wall[3];        /* 0x34: where it sits on it; ([1]: how far it falls, dead) */
    f32 fall[3];        /* 0x40 */
    Vec3 last;          /* 0x4C: where it was last frame */
    u8 way;             /* 0x58: & 1 / 2 turning left / right, & 4 / 8 rising / sinking */
    s8 beat;            /* 0x59: frames to the next sound of its wings */
} FlyerWork;
#define WORK(t) ((FlyerWork *)&(t)->padCD0[8])

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define HEAD(o)     (BONES(o)[0xB]->world[3])
#define SKIP        D_0023BF7C
#define SPHERE(t, n) \
    (t)->unkC70 = *D_006F4CA4[0][n]; \
    (t)->unk1AC = (t)->unkC70; \
    (t)->unk1BC = (t)->unk1AC;
/* It is over the shaft, which has no floor. */
#define IN_SHAFT    (D_00306590.unk1A == 0x23 && D_00306590.unk1C == 0x18)

extern FlyerFn D_006D8B60[];    /* the states, by action */
extern FlyerFn D_006D8B80[];    /* 1: about, by step */
extern FlyerFn D_0023A968[1];   /* 2: at someone */
extern FlyerFn D_006D8C20[];    /* 3: hit */
extern FlyerFn D_0023A96C[1];   /* 4: dead */
extern u8 D_006D8B50[];
extern u8 D_0023A958[8];
extern u8 D_0023A960[8];        /* which way it turns next: 0 left, 1 right, 2 at its target */
extern f32 D_006D8BA0[][2];     /* the shaft's twelve corners, inner to outer */
extern u8 D_006D8C00[][2];      /* where it goes from each */
extern s32 D_006D8C40[];
extern Sides D_006D8C60;
extern void *D_0023AB50[];
extern void *D_0023AB58[];
extern void *D_0023AB5C[];
extern Vec4f **D_006F4CA4[];
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern EnemySet D_0071A030[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239D14;          /* 0.05 */
extern f32 D_00239D54;
extern f32 D_00239D80;
extern f32 D_00239E50;
extern f32 D_00239E54;

u16 func_001ADEF0(s32 n);
void *memset(void *p, s32 c, u32 n);
void func_001B79B0(Thing *t, s32 sound, s32 a);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 k, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_005403E0(s32 id, u8 arg);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 a, s32 b);
ret_s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577CA0(Thing *t, u8 motion);
s32 func_005780F0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
void func_005A9960(Thing *t, s32 id, u8 kind);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_006031B0(Thing *t);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
DrawObjFull *func_00605D80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_0062CA30(Thing *t);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p);
s32 func_003406C0(const f32 *a, const f32 *b, const f32 *c, f32 *normal);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r);
void func_00576690(Thing *t, s8 n);
void func_005AD430(Thing *t, s16 a);
u32 func_006038B0(Thing *t, DrawObjFull *o);
s32 func_006064A0(Thing *t, const f32 *to, s16 step);

void func_005C9830(Thing *t);
void func_005CBEC0(Thing *t);
void func_005CBF30(Thing *t);
void func_005CBF40(Thing *t);
void func_005CC140(Thing *t, u8 act, u8 step);
s32 func_005CC1C0(Thing *t);
s32 func_005CC280(Thing *t);
s32 func_005CC520(Thing *t);
void func_005CC5C0(Thing *t);
void func_005CC610(Thing *t, s32 motion);
void func_005CC6A0(Thing *t, s32 motion);
s32 func_005CC6F0(Thing *t);
void func_005CC7E0(Thing *t, s32 falling);
s32 func_005CC930(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
void func_005CCA50(Thing *t);
void func_005CCD60(Thing *t);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* Each frame. */
void func_005C9360(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_005CC280(t) != 0) {
        func_005CC1C0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    t->unk1D8 = D_0023AB58[0];
    SPHERE(t, 0)
    D_006D8B60[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_005CCA50(t);
    WORK(t)->last = *(Vec3 *)t->pos;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~1;
        t->unkC94 &= ~0x200;
    }
    func_005CCD60(t);
    func_006031B0(t);
    func_00577870(t, D_006D8B50, WORK(t));
    func_00576690(t, t->unkC36);
}

/* Action 0: starts, as its set says. */
void func_005C9560(Thing *t) {
    u8 kind;
    f32 y;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC89 = 0;
    t->unkC8A = 7;
    t->unkC94 |= 0x201;
    t->unk1A8 = D_0023AB50[0];
    t->unk1D8 = D_0023AB58[0];
    SPHERE(t, 0)
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    FIELD(t, s8, 0xCE8) = 0;
    FIELD(t, s8, 0xCFC) = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (D_0071A030[t->set].unk45 & 3) {
        func_005CC610(t, 0x1E);
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->hp = 0;
        return;
    }
    t->act[0] = 1;
    if (t->unkBA3 == 0) {
        t->act[1] = 0;
    } else {
        t->act[1] = 2;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    if (IN_SHAFT) {
        t->pos[1] = -900.0f;
    } else {
        y = func_005E5B40(t->pos, &kind, 0xFF);
        t->pos[1] = 300.0f + y;
    }
    if (t->unkBA3 == 0) {
        if (func_005CC930(t, WORK(t)->vel, WORK(t)->wall, 0, 5000) != 0) {
            t->unk54A |= 1;
            func_003404F0(t->pos, WORK(t)->wall, WORK(t)->vel);
        }
    }
    t->unk552 = 0x16;
    t->unk551 = 0x19;
    WORK(t)->beat = 0xF;
    func_005CC1C0(t);
    t->unkC36 = 1;
}

/* Action 1: about. */
void func_005C97D0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x16);
    D_006D8B80[t->act[1]](t);
}

/* (1, 0): on its wall, until it notices someone or has sat there long enough. */
void func_005C9830(Thing *t) {
    t->unk54A |= 5;
    t->unk1D8 = D_0023AB5C[0];
    SPHERE(t, 1)
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005CC610(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                func_005CBEC0(t);
            }
        }
        break;
    case 2:
        if (--t->unkC < 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005CBF30(t);
            } else {
                t->act[2] = 1;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* (1, 1): lets go of the wall, turning round. */
void func_005C99C0(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005CC7E0(t, 0);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->unkBA3 = 1;
            func_005CC6A0(t, 5);
            func_0055C4E0(t);
            func_005CC140(t, 1, 2);
        }
        break;
    }
}

/* How high it stays: rises below lo over the floor, sinks above hi, and picks one of the two between. */
#define FLY_HEIGHT(lo, hi) \
    if (IN_SHAFT) { \
        y = -1200.0f; \
    } else { \
        y = func_005E5B40(t->pos, &kind, 0xFF); \
    } \
    WORK(t)->way &= 0xF3; \
    if (t->pos[1] <= lo + y) { \
        way = 4; \
    } else if (!(t->pos[1] < hi + y)) { \
        way = 8; \
    } else { \
        way = 1 << ((rnd() & 1) + 2); \
    } \
    t->unk12 = (rnd() & 7) + 4; \
    WORK(t)->way |= way;
/* Rises (its wings beat faster) or sinks. */
#define FLY_UP_DOWN \
    if (WORK(t)->way & 0xC & 4) { \
        t->pos[1] += 8.0f; \
        t->unkF0 += D_00239D14; \
        if (!(t->unkF0 < D_00239E50)) { \
            t->unkF0 = D_00239E50; \
        } \
    } else { \
        t->pos[1] -= 8.0f; \
        t->unkF0 -= D_00239D14; \
        if (t->unkF0 <= 1.0f) { \
            t->unkF0 = 1.0f; \
        } \
    }

/* (1, 2): flies about, until a wall is ahead to sit on or it has flown long enough. */
void func_005C9A80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005C9A80(Thing *t) {
    f32 zero[4];
    u8 kind;
    u8 way;
    f32 y;

    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005CC610(t, 5);
        func_0055C4E0(t);
        t->unk12 = 0;
        t->unk10 = 0;
        t->unkE = 0x3C / SKIP;
        WORK(t)->way = 0;
        /* fallthrough */
    case 1:
        if (--t->unk12 <= 0) {
            FLY_HEIGHT(220.0f, 300.0f)
        }
        FLY_UP_DOWN
        if (--t->unk10 <= 0) {
            WORK(t)->way &= 0xFC;
            way = D_0023A960[rnd() & 7];
            switch (way) {
            case 0:
            case 1:
                way = 1 << way;
                break;
            case 2:
                if (t->target == NULL) {
                    way = 1 << (rnd() & 1);
                } else if (t->unkBD8 >= 0x38F || t->unkBD8 < -0x38E) {
                    way = t->unkBD8 > 0 ? 1 : 2;
                } else {
                    way = 0;
                }
                break;
            default:
                way = 0;
                break;
            }
            t->unk10 = 2;
            WORK(t)->way |= way;
        }
        if (WORK(t)->way & 1) {
            t->rot[1] += 0x600;
        } else if (WORK(t)->way & 2) {
            t->rot[1] -= 0x600;
        }
        func_0055C030(t, 1.0f);
        if (func_005CC930(t, WORK(t)->vel, WORK(t)->wall, 0, 100.0f) != 0) {
            if (IN_SHAFT) {
                y = -1200.0f;
            } else {
                y = func_005E5B40(t->pos, &kind, 0xFF);
            }
            if (!(t->pos[1] < 250.0f + y)) {
                t->act[2]++;
                t->unk54A |= 1;
                func_003404F0(t->pos, WORK(t)->wall, WORK(t)->vel);
                t->unkBA3 = 0;
                t->rot[1] = func_00346C50(WORK(t)->vel, zero);
                t->unkF0 = 1.0f;
                func_005CC610(t, 4);
                func_0055C4E0(t);
                t->unk1D8 = D_0023AB5C[0];
            }
        } else {
            if (--t->unkE < 0) {
                func_005CBF40(t);
            }
        }
        break;
    case 2:
        t->unk1D8 = D_0023AB5C[0];
        SPHERE(t, 1)
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->unk54A |= 1;
            func_005CC140(t, 1, 0);
        }
        break;
    }
}
#endif

/* Holds it at the height of the ones it goes for, in the shaft. */
#define SHAFT_HEIGHT \
    if (!(t->pos[1] <= -1050.0f)) { \
        t->pos[1] -= 5.0f; \
    } else if (t->pos[1] < -1080.0f) { \
        t->pos[1] += 5.0f; \
    }

/* (1, 3): in the shaft: goes to one of its corners, on to one outside, and swoops down and up again. */
void func_005C9FC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005C9FC0(Thing *t) {
    f32 v[4];
    f32 to[4];
    f32 at[4];
    f32 normal[4];
    f32 hit[4];
    f32 k;
    f32 d;
    f32 best;
    s16 i;
    s16 set;
    s16 near;
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v[0] = 0.0f;
        v[2] = 0.0f;
        v[1] = -3000.0f;
        func_003404F0(v, v, t->pos);
        set = -1;
        if (func_0054D4F0(t->pos, v, 0xFF, 0x81) == 1) {
            func_005CC140(t, 1, 2);
            return;
        }
        for (i = 0; i < 3 && set < 0; i++) {
            at[0] = t->pos[0];
            at[1] = -1200.0f;
            at[2] = t->pos[2];
            to[0] = D_006D8BA0[i * 4][0];
            to[1] = -1200.0f;
            to[2] = D_006D8BA0[i * 4][1];
            turn = (s16)func_00346C50(at, to) - t->rot[1];
            func_00340560(to, to, at);
            d = func_00341860(to[0] * to[0] + to[2] * to[2]);
            at[1] = t->pos[1];
            t->pos[1] = -1200.0f;
            if (func_005CC930(t, normal, hit, turn, d) == 0) {
                set = i * 4;
            }
            t->pos[1] = at[1];
        }
        near = -1;
        if (set < 0) {
            func_005CC140(t, 1, 2);
            return;
        }
        best = 0.0f;
        for (i = 0; i < 4; i++) {
            to[0] = D_006D8BA0[set + i][0] - t->pos[0];
            to[2] = D_006D8BA0[set + i][1] - t->pos[2];
            d = func_00341860(to[0] * to[0] + to[2] * to[2]);
            if (near < 0 || !(best < d)) {
                near = set + i;
                best = d;
            }
        }
        if (near < 0) {
            func_005CC140(t, 1, 2);
            return;
        }
        t->unk10 = near;
        func_0055C030(t, 1.0f);
        break;
    case 1:
        SHAFT_HEIGHT
        to[0] = D_006D8BA0[t->unk10][0];
        to[1] = -1050.0f;
        to[2] = D_006D8BA0[t->unk10][1];
        v[0] = to[0] - t->pos[0];
        v[2] = to[2] - t->pos[2];
        if (func_00341860(v[0] * v[0] + v[2] * v[2]) <= 80.0f) {
            t->act[2]++;
            t->unk10 = D_006D8C00[t->unk10][rnd() & 1];
        }
        func_006064A0(t, to, 0xC00);
        func_0055C030(t, 1.0f);
        break;
    case 2:
        t->unkC82 = 1;
        SHAFT_HEIGHT
        to[0] = D_006D8BA0[t->unk10][0];
        to[1] = -1200.0f;
        to[2] = D_006D8BA0[t->unk10][1];
        if (func_006064A0(t, to, 0xC00) != 0) {
            t->act[2]++;
        }
        func_0055C030(t, 1.0f);
        break;
    case 3:
        t->unk54A = 5;
        t->unk32 = 0xFF;
        t->act[2]++;
        t->unkC82 = 1;
        to[0] = D_006D8BA0[t->unk10][0];
        to[1] = -1200.0f;
        to[2] = D_006D8BA0[t->unk10][1];
        v[0] = to[0] - t->pos[0];
        v[2] = to[2] - t->pos[2];
        k = 18.0f / func_00341860(v[0] * v[0] + v[2] * v[2]);
        WORK(t)->vel[0] = v[0] * k;
        WORK(t)->vel[2] = v[2] * k;
        WORK(t)->vel[1] = 0.0f;
        t->unkD0 = -9.0f;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        func_0055C030(t, 1.0f);
        /* fallthrough */
    case 4:
        t->unk54A = 5;
        t->unk32 = 0xFF;
        t->unkC82 = 1;
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        func_003404F0(WORK(t)->vel, WORK(t)->vel, &t->unkCC);
        t->rot[0] += 0x400;
        if (t->rot[0] >= 0x2000) {
            t->rot[0] = 0x2000;
        }
        if (t->pos[1] <= -1200.0f) {
            t->act[2]++;
            t->unkD0 = 5.0f;
        }
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->unk54A = 5;
        t->unk32 = 0xFF;
        t->unkC82 = 1;
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        func_003404F0(WORK(t)->vel, WORK(t)->vel, &t->unkCC);
        t->rot[0] -= 0x400;
        if (t->rot[0] <= 0) {
            t->rot[0] = 0;
        }
        if (!(t->pos[1] < -1100.0f)) {
            t->rot[0] = 0;
            func_005CC140(t, 1, 2);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* (1, 4): it is moved to where another console has it. */
void func_005CA710(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CA710(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 0x14;
        t->pull.step[0] /= (f32)t->pull.time;
        t->pull.step[1] /= (f32)t->pull.time;
        t->pull.step[2] /= (f32)t->pull.time;
        t->pull.turn = t->pull.turn / t->pull.time;
        func_005CC610(t, 5);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pull.step, t->pos);
        t->rot[1] += t->pull.turn;
        t->pull.time--;
        if (t->pull.time <= 0) {
            t->pos[0] = t->pull.pos[0];
            t->pos[1] = t->pull.pos[1];
            t->pos[2] = t->pull.pos[2];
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
#endif

/* Action 2: at someone. */
void func_005CA890(Thing *t) {
    D_0023A968[t->act[1]](t);
}

/* (2, 0): stops before its target, turns to them and darts at their head. */
void func_005CA8B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CA8B0(Thing *t) {
    f32 to[4];
    s16 ang[4];
    u8 kind;
    f32 d;
    f32 y;
    DrawObjFull *o = t->target;

    if (o == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x1E / SKIP;
        func_005CC610(t, 6);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->rot[1] += func_006034E0(t->unkBD8, t->unkBDC);
        func_0055C030(t, 1.0f);
        if (--t->unkE < 0) {
            t->act[2]++;
            func_00340410(to, HEAD(o), t->pos);
            d = func_00341860(to[0] * to[0] + to[1] * to[1] + to[2] * to[2]);
            func_003405D0(40.0f / d, &t->unkCC, to);
            t->unkE = (s16)(d / 40.0f) + 4;
            *(Vec3 *)to = *(Vec3 *)HEAD(o);
            func_00346CD0(ang, t->pos, to);
            t->rot[1] = ang[1];
            HURT(t) &= 0xFE;
            func_005A9960(t, 0x13, 1);
            func_005CC610(t, 7);
            func_0055C4E0(t);
        }
        break;
    case 2:
        t->unk54A |= 4;
        t->unkC82 = 1;
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        if (IN_SHAFT) {
            y = -1100.0f;
        } else {
            y = func_005E5B40(t->pos, &kind, 0xFF);
        }
        y = 20.0f + y;
        if (t->pos[1] <= y) {
            t->pos[1] = y;
        }
        if (func_005780F0(t) != 0) {
            HURT(t) |= 1;
            func_001B79B0(t, 9, 0);
        }
        if (--t->unkE <= 0) {
            t->act[2]++;
            HURT(t) |= 1;
            func_005CC610(t, 5);
            func_0055C4E0(t);
            func_005CC140(t, 1, 2);
        }
        break;
    }
}
#endif

/* Action 3: hit. */
void func_005CABC0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006D8C20[t->act[1]](t);
}

/* Off its wall and round, into the air. */
#define LETS_GO \
    if ((s8)func_0055C030(t, 1.0f) == 1) { \
        t->rot[1] = t->rot[1] + 0x8000; \
        t->unkBA3 = 1; \
        func_005CC6A0(t, 5); \
        func_0055C4E0(t); \
        func_005CC140(t, 1, 2); \
    }

/* (3, 0): lightly, on its wall. */
void func_005CAC10(Thing *t) {
    DrawObjFull *o = t->unk11C;

    t->unk1D8 = D_0023AB5C[0];
    SPHERE(t, 1)
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if ((s16)(func_00346C50(t->pos, o->unk38) - t->rot[1]) >= 0) {
            func_005CC610(t, 8);
        } else {
            func_005CC610(t, 9);
        }
        func_0055C4E0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            if (t->hp < 0) {
                func_005CC140(t, 3, 6);
                return;
            }
            t->act[2]++;
            func_005CC7E0(t, 0);
        }
        break;
    case 2:
        LETS_GO
        break;
    }
}

/* (3, 1), (3, 2): harder: it slides down the wall first. */
#define HIT_ON_WALL(func, motion, slide) \
void func(Thing *t) { \
    t->unk1D8 = D_0023AB5C[0]; \
    SPHERE(t, 1) \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005CC610(t, motion); \
        func_0055C4E0(t); \
        break; \
    case 1: \
        if ((s8)func_0055C030(t, 1.0f) == 1) { \
            t->act[2]++; \
            func_005CC610(t, 0xC); \
            func_0055C4E0(t); \
        } \
        break; \
    case 2: \
        t->pos[1] -= slide; \
        if ((s8)func_0055C030(t, 1.0f) == 1) { \
            if (t->hp < 0) { \
                func_005CC140(t, 3, 6); \
                return; \
            } \
            t->act[2]++; \
            func_005CC7E0(t, 1); \
        } \
        break; \
    case 3: \
        LETS_GO \
        break; \
    } \
}
HIT_ON_WALL(func_005CAE00, 0xA, 4.0f)
HIT_ON_WALL(func_005CB000, 0xB, 8.0f)

/* (3, 3) to (3, 5): in the air. */
#define HIT_IN_AIR(func) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005CC610(t, func_005CC6F0(t)); \
        func_0055C4E0(t); \
        break; \
    case 1: \
        if ((s8)func_0055C030(t, 1.0f) == 1) { \
            if (t->hp < 0) { \
                func_005CC140(t, 3, 6); \
            } else { \
                func_005CC610(t, 5); \
                func_0055C4E0(t); \
                func_005CC140(t, 1, 2); \
            } \
        } \
        break; \
    } \
}
HIT_IN_AIR(func_005CB200)
HIT_IN_AIR(func_005CB2D0)
HIT_IN_AIR(func_005CB3A0)

/* Turns away from a wall ahead, over a few frames. */
#define ROUND_WALLS \
    if (func_005CC930(t, normal, hit, 0, 300.0f) != 0) { \
        func_003405D0(300.0f, to, normal); \
        func_003404F0(to, to, hit); \
        if ((s16)(func_00346C50(t->pos, to) - t->rot[1]) >= 0) { \
            t->unk9A = SKIP << 9; \
        } else { \
            t->unk9A = SKIP * -0x200; \
        } \
        t->unk10 = 4 / SKIP; \
    } \
    if (t->unk10 != 0) { \
        if (--t->unk10 <= 0) { \
            t->unk10 = 0; \
        } \
        t->rot[1] += t->unk9A; \
    }

/* (3, 6): dying in the air: reels on for a while, looks for a place with a floor below and falls. */
void func_005CB470(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CB470(Thing *t) {
    f32 to[4];
    f32 below[4];
    f32 normal[4];
    f32 hit[4];
    u8 kind;
    u8 way;
    f32 y;

    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 3;
        t->unk10 = 0;
        t->unkF0 = D_00239D80;
        func_005CC610(t, 5);
        func_0055C4E0(t);
        break;
    case 1:
        ROUND_WALLS
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            if (--t->unkE <= 0) {
                t->act[2]++;
                t->unkE = 0;
            }
        }
        if (--t->unk12 <= 0) {
            FLY_HEIGHT(280.0f, 420.0f)
        }
        FLY_UP_DOWN
        break;
    case 2:
        ROUND_WALLS
        if (--t->unk12 <= 0) {
            FLY_HEIGHT(280.0f, 420.0f)
        }
        FLY_UP_DOWN
        below[0] = 0.0f;
        below[2] = 0.0f;
        below[1] = -3000.0f;
        func_003404F0(below, below, t->pos);
        if (func_0054D4F0(t->pos, below, 0xFF, 0x81) == 1) {
            t->unkE = 0;
        } else {
            t->unkE++;
            if (t->unkE >= 5) {
                t->act[2]++;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    case 3:
        t->act[2]++;
        WORK(t)->fall[0] = 0.0f;
        WORK(t)->fall[1] = 3.0f;
        WORK(t)->fall[2] = 0.0f;
        t->unkCC = 0.0f;
        t->unkD0 = D_00239D54;
        t->unkD4 = 0.0f;
        if (IN_SHAFT) {
            below[0] = 0.0f;
            below[2] = 0.0f;
            below[1] = -3000.0f;
            func_003404F0(below, below, t->pos);
            func_0054D4F0(t->pos, below, 0xFF, 0x81);
            WORK(t)->wall[1] = -3200.0f;
        } else {
            WORK(t)->wall[1] = func_005E5B40(t->pos, &kind, 0xFF);
        }
        func_005CC610(t, 0x1E);
        func_0055C4E0(t);
        break;
    case 4:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, WORK(t)->fall);
        func_003404F0(WORK(t)->fall, WORK(t)->fall, &t->unkCC);
        if (!(t->layers[0].unk0 < 60.0f)) {
            t->act[2]++;
            t->unkD0 = D_00239E54;
        }
        break;
    case 5:
        y = WORK(t)->wall[1];
        func_003404F0(t->pos, t->pos, WORK(t)->fall);
        func_003404F0(WORK(t)->fall, WORK(t)->fall, &t->unkCC);
        if (WORK(t)->fall[1] <= -30.0f) {
            WORK(t)->fall[1] = -30.0f;
        }
        if (t->pos[1] <= y) {
            t->pos[1] = y;
            func_005CC140(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* (3, 7): dying on its wall: slides down it, then lets go. */
void func_005CBC80(Thing *t) {
    t->unk1D8 = D_0023AB5C[0];
    SPHERE(t, 1)
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005CC610(t, 0xA);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_005CC610(t, 0xC);
        }
        break;
    case 2:
        t->pos[1] -= 4.0f;
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_005CC7E0(t, 1);
        }
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            t->unkBA3 = 1;
            func_005CC6A0(t, 5);
            func_0055C4E0(t);
            t->act[0] = 3;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 4: dead. */
void func_005CBE60(Thing *t) {
    D_0023A96C[t->act[1]](t);
}

/* (4, 0): gone. */
void func_005CBE80(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* Between its wall (1, 0) and letting go of it (1, 1). */
void func_005CBEC0(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBE8[1] == 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005CC1C0(t);
    t->unkC36 = 1;
}

void func_005CBF30(Thing *t) {
    func_005CBEC0(t);
}

#define THEN(a, b)  { t->act[0] = a; t->act[1] = b; }
#define UNFIT(o)    (FIELD(o, s32, 0xBA0) & GAME(0x02000178, 0x81C8))    /* it can't be gone for now */

/* What it does next in the air. */
void func_005CBF40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CBF40(Thing *t) {
    DrawObjFull *o = t->target;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (o == NULL || t->unkBF8[(u8)t->unkC25 * 10 + t->unkC26] < 0xFA) {
        if (!(rnd() & 3)) {
            THEN(1, 3)
        } else {
            THEN(1, 2)
        }
    } else {
        switch (func_00575E40(t, 0x2AA8, 0x16, 400.0f)) {
        case 1:
        case 2:
            if (rnd() & 3) {
                THEN(1, 2)
            } else {
                THEN(1, 3)
            }
            break;
        case 3:
            if (UNFIT(o) || FIELD(o, u8, 8) == 5) {
                THEN(1, 2)
            } else if (t->maxHp / 5 >= t->hp) {
                THEN(2, 0)
            }
            break;
        case 4:
            if (!UNFIT(o) && FIELD(o, u8, 8) != 5) {
                THEN(2, 0)
            } else {
                THEN(1, 2)
            }
            break;
        }
    }
    func_005CC1C0(t);
    t->unkC36 = 1;
}
#endif

/* Its next action. */
void func_005CC140(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005CC1C0(t);
    t->unkC36 = 1;
}

void func_005CC190(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_005CC190(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[0]) {
        case 1:
            switch (t->act[2]) {
            }
            break;
        }
    }
}
#endif

/* How long the action just begun lasts. */
#ifdef NON_MATCHING   /* registers */
s32 func_005CC1C0(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = D_006D8C40[rnd() & 7];
            break;
        case 1:
            t->unkE = func_00603480();
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    func_005CC190(t);
}
#endif

/* It was hit (unk13F): its wound, and the action that shows it. */
s32 func_005CC280(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005CC280(Thing *t) {
    DrawObjFull *o;
    s32 r;

    o = func_00605D80(t);
    t->unk11C = o;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (o != NULL && (o->type == 0 || o->type == 1)) {
            o->unkB1E = 6;
        }
    }
    if (func_006038B0(t, o) >= 0x8001) {
        t->unkB1F = 2;
    } else {
        t->unkB1F = 1;
    }
    if (o->unk38[1] <= t->pos[1]) {
        t->unkB1F |= 8;
    } else {
        t->unkB1F |= 4;
    }
    D_006F74F0[FIELD(t, u8, 0x141)](t, 9);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(o);
    }
    r = func_0060F0C0(t, o, 0x64) & 0xFF;
    if (r == 2) {
        r = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unk1A8 = D_0023AB50[0];
    func_005AD430(t, 2);
    switch (t->act[0]) {
    case 2:
        if (t->unkB24 != NULL) {
            FIELD(t->unkB24, s8, 0xB1E) = 6;
        }
        func_00635610(t);
        HURT(t) |= 1;
        if (r != 0) {
            func_005CC5C0(t);
        } else {
            func_005CC520(t);
        }
        break;
    case 3:
        if (t->act[1] == 6 || t->act[1] == 7) {
            func_005777B0(D_0023A958, WORK(t));
        } else if (r != 0) {
            func_005CC5C0(t);
        } else {
            func_005777B0(D_0023A958, WORK(t));
        }
        break;
    case 4:
        if (r != 0) {
            func_005CC5C0(t);
        } else {
            func_005777B0(D_0023A958, WORK(t));
        }
        break;
    default:
        if (r != 0) {
            func_005CC5C0(t);
        } else {
            func_005CC520(t);
        }
        break;
    }
    if (r == 1) {
        func_00577CA0(t, 0);
        D_0071A030[t->set].unk45 = 1;
        func_005403E0(0x4F, 1);
    }
    return 1;
}
#endif

/* How it is hit, by the blow (unk140) and where it is. */
s32 func_005CC520(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (FIELD(t, u8, 0x140)) {
    case 0:
        if (t->unkBA3 == 1) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA3 == 1) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA3 == 1) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
    return 0;
}

/* It dies. */
void func_005CC5C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 1:
        t->act[1] = 6;
        break;
    case 0:
        t->act[1] = 7;
        break;
    }
}

/* Starts motion, unless it runs. */
void func_005CC610(Thing *t, s32 motion);
#ifdef NON_MATCHING   /* first draft */
void func_005CC610(Thing *t, s32 motion) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (t->act[0] == 1 || t->act[0] == 4) {
            blend = 5.0f * (f32)(u32)SKIP;
        }
        func_00578150(t, (s16)motion, 0.0f, blend);
    }
}
#endif

/* The same, at once; goes on with it if it runs. */
void func_005CC6A0(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        func_00578150(t, (s16)motion, 0.0f, 0.0f);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* The motion for a hit in the air: by the blow, above or below, and the side it came from. */
s32 func_005CC6F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005CC6F0(Thing *t) {
    s32 d = ((func_00346C50(t->pos, t->unk11C->unk38) & 0xFFFF) - t->rot[1]) & 0xFFFF;
    s32 side;

    if (d >= 0x1555 && d < 0x6AAC) {
        side = 1;
    } else if (d >= 0x9555 && d < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (FIELD(t, u8, 0x140)) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (t->unkB1F & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (t->unkB1F & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}
#endif

/* It lets go of its wall, to the side with more room. */
void func_005CC7E0(Thing *t, s32 falling);
#ifdef NON_MATCHING   /* first draft */
void func_005CC7E0(Thing *t, s32 falling) {
    f32 left[4];
    f32 right[4];
    f32 normal[4];
    f32 l = 1000.0f;
    f32 r = 1000.0f;

    if (func_005CC930(t, normal, left, 0x4000, 1000.0f) != 0) {
        l = func_00341860((left[0] - t->pos[0]) * (left[0] - t->pos[0]) + (left[2] - t->pos[2]) * (left[2] - t->pos[2]));
    }
    if (func_005CC930(t, normal, right, -0x4000, 1000.0f) != 0) {
        r = func_00341860((right[0] - t->pos[0]) * (right[0] - t->pos[0]) + (right[2] - t->pos[2]) * (right[2] - t->pos[2]));
    }
    if (!(l < r)) {
        if (falling != 0) {
            func_005CC610(t, 0xD);
        } else {
            func_005CC610(t, 2);
        }
        func_0055C4E0(t);
    } else {
        if (falling != 0) {
            func_005CC610(t, 0xE);
        } else {
            func_005CC610(t, 3);
        }
        func_0055C4E0(t);
    }
}
#endif

/* What it would hit dist ahead, turn from its heading. */
s32 func_005CC930(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
#ifdef NON_MATCHING   /* first draft */
s32 func_005CC930(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist) {
    f32 to[4];
    f32 n[4];
    f32 h[4];
    s32 kind;
    s16 a = t->rot[1] + turn;

    to[0] = dist * func_003400C0(a);
    to[1] = 0.0f;
    to[2] = dist * func_00340100(a);
    func_003404F0(to, to, t->pos);
    if (func_005494C0(t->pos, to, h, n, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normal = *(Vec3 *)n;
        *(Vec3 *)hit = *(Vec3 *)h;
        return 1;
    }
    return 0;
}
#endif

/* In the shaft: it can't pass its closed sides. */
void func_005CCA50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CCA50(Thing *t) {
    Sides side = D_006D8C60;
    f32 normal[4];
    f32 last[4];
    f32 at[4];
    f32 to[4];
    f32 way[4];
    f32 a;
    f32 b;
    f32 k;
    u16 i;

    if (!IN_SHAFT) {
        return;
    }
    *(Vec3 *)last = WORK(t)->last;
    func_00340560(way, t->pos, last);
    for (i = 0; i < 3; i++) {
        if (func_003406C0(&side.v[i][0].x, &side.v[i][1].x, &side.v[i][2].x, normal) != 1) {
            continue;
        }
        if (!(func_001917C0(normal, way) < 0.0f)) {
            continue;
        }
        func_00340560(to, &side.v[i][0].x, last);
        a = func_001917C0(to, normal);
        b = func_001917C0(way, normal);
        at[0] = last[0] + way[0] * a / b;
        at[1] = last[1] + way[1] * a / b;
        at[2] = last[2] + way[2] * a / b;
        if (way[0] != 0.0f) {
            k = (at[0] - last[0]) / way[0];
        } else if (way[1] != 0.0f) {
            k = (at[1] - last[1]) / way[1];
        } else {
            k = (at[2] - last[2]) / way[2];
        }
        if (!(k <= 0.0f) && k <= 1.0f
            && (func_00340AE0(&side.v[i][0].x, &side.v[i][1].x, &side.v[i][2].x, at) != 0
                || func_00340AE0(&side.v[i][1].x, &side.v[i][3].x, &side.v[i][2].x, at) != 0)) {
            func_003405D0(20.0f, normal, normal);
            func_003404F0(t->pos, at, normal);
            return;
        }
    }
}
#endif

/* The dust its wings leave, and their sound. */
void func_005CCD60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005CCD60(Thing *t) {
    s16 far = 1;
    u8 n;

    switch (t->act[0]) {
    case 1:
        far = 0;
        if (t->act[1] > 0) {
            n = 0xF;
        } else {
            n = 0x3C;
        }
        break;
    case 2:
    case 3:
        n = 0xF;
        break;
    default:
        return;
    }
    if ((s8)--WORK(t)->beat <= 0) {
        WORK(t)->beat = n;
        func_005AD430(t, far);
        func_005524F0(t, t->mtx, BONES(t)[3]->world[3], t->rot, 5, 0);
        func_001B79B0(t, 8, 0);
    }
}
#endif

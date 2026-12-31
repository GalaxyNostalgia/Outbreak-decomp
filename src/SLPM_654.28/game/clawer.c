#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "model.h"

/* GAME.BIN: enemy kind 0xD (D_006D7110; model 0x16): the clawed one in front of scenario 0x23's turntable. It walks
   (1, 1), stands and looks about (1, 2), comes for who it sees (1, 3; running 1, 4), leaps (1, 6-7) and strikes
   (action 2). Shot to death it lies for a while and comes back by another way (4, 4). */

typedef void (*ClawFn)(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    struct {
        u8 unk0[0x10];
        s8 on;          /* 0x10 */
        u8 unk11[3];
    } knock[2];         /* 0x00: pushes (func_00577870) */
    u8 unk28[0x40 - 0x28];
    u8 looks;           /* 0x40: its head is turned */
    u8 unk41[3];
    s16 time;           /* 0x44: frames until it looks there */
    s16 step[3];        /* 0x46 */
    s16 head[3];        /* 0x4C: how its head is turned now, */
    s16 to[3];          /* 0x52: and should be */
    f32 from;           /* 0x58: how high it leapt in from */
    s16 wait[2];        /* 0x5C: frames until it strikes near again, and leaps at someone */
} ClawWork;
#define WORK        D_0023BEC0

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define BLOW(t)     FIELD(t, u8, 0x140)     /* how hard it was hit */
#define DOWN(t)     FIELD(t, s16, 0x98)     /* it goes slowly (1, 3) */
#define SHOWN(t)    (t)->parts[1]           /* its second part is drawn */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define SKIP        D_0023BF7C
#define SET(t)      D_0071A030[(t)->set]
#define SPEED(t)    (D_006F4DC0[(t)->unkBA1][0])
#define ENDED(t)    ((s8)func_0055C030(t, 1.0f) > 0)
#define ENDED1(t)   ((s8)func_0055C030(t, 1.0f) == 1)
#define ANG(r)      ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
#define RAD(a)      (D_00239E18 * (f32)((a) & 0xFFFF) / 65536.0f)
#define NOTICES(t)  (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])
#define UNFIT(o)    (FIELD(o, s32, 0xBA0) & GAME(0x02000178, 0x81C8))    /* they can't be gone for now */
#define SPHERE(t, n) \
    (t)->unkC70 = *D_006F4CD8[0][n]; \
    (t)->unk1AC = (t)->unkC70; \
    (t)->unk1BC = (t)->unk1AC;
#define ACT(t, a, b) \
    (t)->act[0] = a; \
    (t)->act[1] = b; \
    (t)->act[2] = 0; \
    (t)->act[3] = 0;

extern ClawFn D_006DAE20[];     /* the states, by action */
extern ClawFn D_006DAE50[];     /* 1: about, by step */
extern ClawFn D_006DAE90[];     /* 2: at someone */
extern ClawFn D_006DAEB0[];     /* 3: hit */
extern ClawFn D_006DAEE0[];     /* 4: down */
extern ClawFn D_006DAF00[];     /* 5: not there yet */
extern ClawFn D_006DAF30[];     /* 7: comes in */
extern ClawFn D_0023AB48[1];    /* 10: goes to come in elsewhere */
extern ClawWork *D_0023BEC0;    /* the work of the one that runs */
extern u8 D_006DAE10[];
extern Vec3 D_006DAF18;         /* its leap in */
extern u8 D_0023AB40[8];
extern u8 D_0023AB4C[4];        /* its blows (action 2's steps), picked at random */
extern u8 D_0023BEB0[8];        /* its motion, down, by its unkB9E */
extern u8 D_0023BEB8[8];        /* not there yet, by its unkC2B */
extern void *D_0023AB1C[];
extern void *D_0023AB20[];
extern Vec4f **D_006F4CD8[];
extern f32 D_006F4DC0[][3];
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern EnemySet D_0071A030[];
extern u8 D_00386310[];
extern u32 D_0048AD90[];        /* the event flags */
extern u8 D_0048AEB0[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239E3C;          /* gravity */

u16 func_001ADEF0(s32 n);
void *memset(void *p, s32 c, u32 n);
void func_0018F7F0(f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *q);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
void func_001AE9C0(s32 mat, s32 colour);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00540260(void *t, u8 a);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 a, s32 b);
s32 func_00551550(u8 n, Thing *t, f32 *pos, void *out, s32 x);
void func_00551590(u8 how, u8 id, Thing *t);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
ret_s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s8 n);
void func_00576A70(Thing *t, s32 a);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577CA0(Thing *t, u8 motion);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
void func_005ABBE0(f32 r, f32 *pos, Thing *t, s32 kind);
void func_005AD890(Thing *t, s8 *wait);
void func_005AF150(Thing *t);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s8 func_006022A0(const f32 *pos, s8 group);
void func_00602250(f32 *out, u8 i);
u8 *func_00602EA0(u16 room, u16 a, u16 b);
void func_006031B0(Thing *t);
s16 func_006033A0(u8 n);
s16 func_00603420(u8 n);
s16 func_00603480(void);
void func_006037B0(Thing *t, f32 *v, f32 *out);
s16 func_00603990(Thing *t, u8 *o);
ret_u8 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
GAME_T(s32, ret_u8) func_00606430(Thing *t, s16 d, s16 step);
s32 func_006064A0(Thing *t, const f32 *to, s16 step);
void func_0060E190(Thing *t, s32 a, s8 node);
void func_0060E2D0(Thing *t, s32 a);
void func_0060EB00(Thing *t);
s32 func_0060EF30(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_0062CA30(Thing *t);
void func_006352F0(DrawObjFull *o);
u8 func_006BC9D0(Thing *t);

void func_005DEA50(Thing *t);
s32 func_005E31F0(Thing *t);
s32 func_005E3590(Thing *t);
void func_005E3620(Thing *t);
void func_005E36D0(Thing *t);
s32 func_005E3790(Thing *t);
s32 func_005E3810(Thing *t);
s32 func_005E3850(Thing *t);
void func_005E3900(Thing *t);
void func_005E3980(Thing *t);
void func_005E39E0(Thing *t);
void func_005E3A90(Thing *t);
void func_005E3AF0(Thing *t, s32 look);
void func_005E3C10(Thing *t, s16 *ang);
void func_005E3ED0(Thing *t, s32 motion);
void func_005E3FB0(Thing *t, s32 motion);
void func_005E4000(Thing *t);
void func_005E41A0(Thing *t, u8 act, u8 step);
void func_005E4210(Thing *t, const f32 *to, s16 step);
s32 func_005E42B0(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
s32 func_005E43C0(Thing *t);
void func_005E47A0(Thing *t);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* A pull to where another console has it: how far, and whether it walks there or runs. */
void func_005DE350(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005DE350(Thing *t) {
    f32 d;

    switch (t->pull.act[0]) {
    case 1:
        switch (t->pull.act[1]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_00340560(t->pull.step, t->pull.pos, t->pos);
            d = func_00191690(t->pull.step);
            t->pull.turn = t->pull.rot - t->rot[1];
            if (d < 500.0f) {
                if (d <= 200.0f) {
                    t->pull.walk = 0;
                } else {
                    t->pull.walk = 1;
                }
            }
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DE350(Thing *t) {
    f32 temp_f0;

    if (t->pull.act[0] != 1) {
        return;
    }
    if (t->pull.act[1] >= 8) {
        return;
    }
    switch (t->pull.act[1]) {
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    }
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_6:;
swNone_7:;
    func_00340560(t->pull.step, t->pull.pos, t->pos);
    temp_f0 = func_00191690(t->pull.step);
    t->pull.turn = t->pull.rot - t->rot[1];
    if (temp_f0 <= 10.0f) {
        return;
    }
    if (temp_f0 < 500.0f) {
        if (!(temp_f0 <= 200.0f)) {
            goto block_8;
        }
        t->pull.walk = 0;
        return;
    }
    return;
    if (!(temp_f0 <= 200.0f)) {
        goto block_8;
    }
    t->pull.walk = 0;
    return;
block_8:
    t->pull.walk = 1;
    return;
}
#endif
#endif

void func_005DE410(Thing *t) {
    ACT(t, 1, 8)
}

/* Each frame. */
void func_005DE430(Thing *t) {
    WORK = (ClawWork *)&t->padCD0[8];
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_005E31F0(t) != 0) {
        func_005E4000(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    SPHERE(t, 0)
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    func_005E47A0(t);
    D_006DAE20[t->act[0]](t);
    if (t->visible == 1) {
        func_005ABBE0(50.0f, t->pos, t, 1);
    }
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006DAE10, WORK);
    func_00576690(t, t->unkC36);
    func_00576A70(t, 0);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 1) && D_00306590.unk1C != SET(t).room) {
        ACT(t, 5, 1)
    }
}

/* It isn't drawn half (its second part, which fades). */
#define WHOLE(t) \
    SHOWN(t) = 0; \
    (t)->unkCA0 = -1; \
    (t)->unkCA1 = 0xFF;

/* Action 0: starts, as its set says. */
void func_005DE680(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005DE680(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 0;
    t->unkC94 |= 0x201;
    t->unkC9A = -1;
    t->unkC9B = 0xFF;
    t->unk1A8 = D_0023AB1C[0];
    t->unk1D8 = D_0023AB20[0];
    SPHERE(t, 0)
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk552 = 0x18;
    t->unk551 = 0xD;
    func_005E3A90(t);
    WORK->knock[0].on = 0;
    WORK->knock[1].on = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (D_00306590.unk1C != SET(t).room) {
        ACT(t, 5, 1)
        t->visible = 0;
        WHOLE(t)
        return;
    }
    if (SET(t).unk45 & 3) {
        func_005E3ED0(t, D_0023BEB0[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0;
        WHOLE(t)
        return;
    }
    if (t->unkC2B != 0) {
        func_005E3ED0(t, D_0023BEB8[t->unkC2B]);
        ACT(t, 5, t->unkC2B)
        t->visible = 0;
        if (t->unkC2B != 2) {
            WHOLE(t)
        }
    } else {
        func_005E3ED0(t, 0);
        t->unkBA3 = 0;
        ACT(t, 1, 0)
        WHOLE(t)
        func_005E4000(t);
        t->unkC36 = 1;
    }
}
#endif

/* Action 1: about. */
void func_005DE950(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x18);
    D_006DAE50[t->act[1]](t);
}

/* (1, 0): stands. */
void func_005DE9B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005E3ED0(t, (rnd() & 1) ? 0 : 0x18);
        func_0055C4E0(t);
        break;
    case 1:
        func_005DEA50(t);
        func_005AD890(t, (s8 *)&t->unkC38);
        break;
    }
}

/* Stands until its time is up or someone is noticed: a moment later it comes. */
#ifndef VERSION_F2
void func_005DEA50(Thing *t) {
    switch (t->act[3]) {
    case 0:
        if ((s8)func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                func_005E3900(t);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            t->act[3]++;
            t->unkE = func_006033A0(t->unkC86);
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005E3980(t);
            } else {
                t->act[3] = 0;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DEA50(Thing *t) {
    switch (t->act[3]) {
    case 0:
        if ((s8)func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE < 0) {
                func_005E3900(t);
                return;
            }
        } else {
            if (func_00604000(t, 0xFA) != 0) {
                t->act[3] += 1;
                t->unkC = func_006033A0(t->unkC86);
            }
        }
        break;
    case 1:
        t->unkC--;
        if (t->unkC < 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005E3980(t);
            } else {
                t->act[3] = 0;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* (1, 1): walks its route. */
#ifndef VERSION_F2
void func_005DEB60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 1);
        func_0055C4E0(t);
        func_0060E190(t, 0, t->unkB9D);
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_005E3900(t);
        } else {
            func_0060E190(t, 1, t->unkB9D);
            func_006064A0(t, t->unkC44, t->unkBDA);
            if (func_00604000(t, 0xFA) != 0) {
                t->act[2]++;
                t->unkC = func_006033A0(t->unkC86);
            }
        }
        func_0055C030(t, SPEED(t));
        break;
    case 2:
        if (--t->unkC <= 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005E3980(t);
            } else {
                t->act[2] = 1;
            }
        }
        func_0055C030(t, SPEED(t));
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00679ED0(void *, void *, s16);

void func_005DEB60(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 1);
        func_0055C4E0(t);
        func_0060E190(t, 0, t->unkB9D);
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            func_005E3900(t);
        } else {
            func_0060E190(t, 1, t->unkB9D);
            func_00679ED0(t, t->unkC44, t->unkBDA);
            if (func_00604000(t, 0xFA) != 0) {
                t->act[2] += 1;
                t->unkC = func_006033A0(t->unkC86);
            }
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    case 2:
        t->unkC--;
        if (t->unkC <= 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005E3980(t);
            } else {
                t->act[2] = 1;
            }
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    }
}
#endif

/* Counts its wait down; when it is over it may strike (then `struck`). */
#define MAY_STRIKE(t, struck) \
    if (t->unkC != 0) { \
        t->unkC--; \
        if (t->unkC <= 0) { \
            t->unkC = 0; \
        } \
    } else if (func_005E43C0(t) != 0) { \
        struck; \
        return; \
    }

/* (1, 2): stands and looks at who it has seen. */
void func_005DECE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005DECE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 0);
        func_0055C4E0(t);
        func_005E3AF0(t, 0);
        break;
    case 1:
        MAY_STRIKE(t, func_005E3AF0(t, 0))
        func_0055C030(t, 1.0f);
        func_005E3AF0(t, 1);
        if (--t->unkE <= 0) {
            func_005E39E0(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DECE0(Thing *t) {
    s16 temp_v1;

    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 0);
        func_0055C4E0(t);
        func_005E3AF0(t, 0);
        break;
    case 1:
        if (t->unkC != 0) {
            t->unkC--;
            if (t->unkC <= 0) {
                t->unkC = 0;
            }
            func_0055C030(t, 1.0f);
            func_005E3AF0(t, 1);
            temp_v1 = t->unkE - 1;
            t->unkE = temp_v1;
            if (temp_v1 <= 0) {
                func_005E39E0(t);
            }
            return;
        }
        if (func_005E43C0(t) != 0) {
            func_005E3AF0(t, 0);
            return;
        }
        func_0055C030(t, 1.0f);
        func_005E3AF0(t, 1);
        temp_v1 = t->unkE - 1;
        t->unkE = temp_v1;
        if (temp_v1 <= 0) {
            func_005E39E0(t);
        }
        break;
    }
}
#endif
#endif

/* (1, 3): comes for its target, slowly when they are near. */
void func_005DEDE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005DEDE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        t->unk10 = 0x1E / SKIP;
        if (t->unkBD4 <= 200.0f) {
            func_005E3ED0(t, 2);
            DOWN(t) = 1;
        } else {
            func_005E3ED0(t, 1);
            DOWN(t) = 0;
        }
        func_0055C4E0(t);
        func_005E3A90(t);
        break;
    case 1:
        MAY_STRIKE(t, func_005E3A90(t))
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        func_005E4210(t, t->unkC44, 0x200);
        func_005E3AF0(t, 1);
        func_005AD890(t, (s8 *)&t->unkC38);
        if (t->unk10 == 0) {
            if (DOWN(t) != 0) {
                if (!(t->unkBD4 <= 200.0f)) {
                    func_005E3ED0(t, 1);
                    func_0055C4E0(t);
                    DOWN(t) = 0;
                }
            } else if (t->unkBD4 <= 200.0f) {
                func_005E3ED0(t, 2);
                func_0055C4E0(t);
                DOWN(t) = 1;
            }
        } else {
            t->unk10--;
            if (t->unk10 <= 0) {
                t->unk10 = 0;
            }
        }
        if ((u8)func_00604000(t, 0xFA) == 0) {
            func_005E41A0(t, 1, 0);
            return;
        }
        if (--t->unkE <= 0) {
            func_005E41A0(t, 1, 4);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DEDE0(Thing *t) {
    s16 temp_v0_3;

    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        t->unk10 = (s16)(0x1E / (s32)D_0023BF7C);
        if (t->unkBD4 <= 200.0f) {
            func_005E3ED0(t, 2);
            FIELD(t, s16, 0x98) = 1;
        } else {
            func_005E3ED0(t, 1);
            FIELD(t, s16, 0x98) = 0;
        }
        func_0055C4E0(t);
        func_005E3A90(t);
        break;
    case 1:
        if (t->unkC != 0) {
            t->unkC--;
            if (t->unkC <= 0) {
                t->unkC = 0;
            }
            goto block_12;
        }
        if (func_005E43C0(t) != 0) {
            func_005E3A90(t);
            return;
        }
block_12:
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        if (t->unk520 == 1) {
            func_005E4210(t, t->unkC44, 0x200);
        }
        func_005E3AF0(t, 1);
        func_005AD890(t, (s8 *) &t->unkC38);
        temp_v0_3 = t->unk10;
        if (temp_v0_3 == 0) {
            if (FIELD(t, s16, 0x98) != 0) {
                if (!(t->unkBD4 <= 200.0f)) {
                    func_005E3ED0(t, 1);
                    func_0055C4E0(t);
                    FIELD(t, s16, 0x98) = 0;
                }
            } else if (t->unkBD4 <= 200.0f) {
                func_005E3ED0(t, 2);
                func_0055C4E0(t);
                FIELD(t, s16, 0x98) = 1;
            }
        } else {
            t->unk10 = temp_v0_3 - 1;
            if (t->unk10 <= 0) {
                t->unk10 = 0;
            }
        }
        if (!(func_00604000(t, 0xFA) & 0xFF)) {
            func_005E41A0(t, 1, 0);
            return;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_005E41A0(t, 1, 4);
        }
        break;
    }
}
#endif
#endif

/* (1, 4): runs for its target; turns on its heel when they are behind it. */
void func_005DF030(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005DF030(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        func_005E3ED0(t, 3);
        func_0055C4E0(t);
        func_005E3A90(t);
        break;
    case 1:
        MAY_STRIKE(t, func_005E3A90(t))
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        func_005E4210(t, t->unkC44, 0x200);
        func_005E3AF0(t, 1);
        if ((u8)func_00604000(t, 0xFA) == 0) {
            func_005E41A0(t, 1, 0);
            return;
        }
        if (--t->unkE <= 0) {
            func_005E41A0(t, 1, 3);
            return;
        }
        if (t->unkBD4 <= 200.0f && (t->unkBD8 >= 0x6000 || t->unkBD8 < -0x5FFF)) {
            t->act[2]++;
            func_005E3ED0(t, 0x1C);
            func_005E3A90(t);
        }
        break;
    case 2:
        if (ENDED(t)) {
            t->act[2] = 1;
            t->rot[1] += -0x8000;
            func_005E3FB0(t, 3);
            func_0055C4E0(t);
            func_005E3A90(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DF030(Thing *t) {
    s16 temp_v1_2;

    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        func_005E3ED0(t, 3);
        func_0055C4E0(t);
        func_005E3A90(t);
        break;
    case 1:
        if (t->unkC != 0) {
            t->unkC--;
            if (t->unkC <= 0) {
                t->unkC = 0;
            }
            goto block_10;
        }
        if (func_005E43C0(t) != 0) {
            func_005E3A90(t);
            return;
        }
block_10:
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        func_005E4210(t, t->unkC44, 0x200);
        func_005E3AF0(t, 1);
        if (!(func_00604000(t, 0xFA) & 0xFF)) {
            func_005E41A0(t, 1, 0);
            return;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_005E41A0(t, 1, 3);
            return;
        }
        if ((t->unkBD4 <= 200.0f) && ((temp_v1_2 = t->unkBD8, ((temp_v1_2 < 0x6000) == 0)) || (temp_v1_2 < -0x5FFF))) {
            t->act[2] += 1;
            func_005E3ED0(t, 0x1C);
            func_005E3A90(t);
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->rot[1] -= 0x8000;
            func_005E3FB0(t, 3);
            func_0055C4E0(t);
            func_005E3A90(t);
        }
        break;
    }
}
#endif
#endif

/* (1, 5): the same, without a thought for anyone. */
#ifndef VERSION_F2
void func_005DF240(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        func_005E3ED0(t, 2);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        func_005E4210(t, t->unkC44, 0x200);
        func_005AD890(t, (s8 *)&t->unkC38);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DF240(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0060E2D0(t, 0);
        func_005E3ED0(t, 2);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_0060E2D0(t, 1);
        func_005AD890(t, (s8 *) &t->unkC38);
        break;
    }
}
#endif

/* (1, 6), (1, 7): leaps ahead, or back. */
#define LEAPS(func, sign) \
void func(Thing *t) { \
    u8 kind; \
    f32 y; \
 \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005E3ED0(t, 4); \
        t->unk32 = 0xFF; \
        break; \
    case 1: \
        t->unk32 = 0xFF; \
        func_0055C030(t, 1.0f); \
        if (!(t->layers[0].unk0 < 18.0f)) { \
            t->act[2]++; \
            t->unkCC = sign(20.0f * func_003400C0(t->rot[1])); \
            t->unkD0 = 32.0f; \
            t->unkD4 = sign(20.0f * func_00340100(t->rot[1])); \
            t->unkBA5 = 1; \
        } \
        break; \
    case 2: \
        SPHERE(t, 1) \
        func_0055C030(t, 1.0f); \
        func_003404F0(t->pos, t->pos, &t->unkCC); \
        t->unkD0 += D_00239E3C; \
        if (t->unkD0 <= 0.0f) { \
            t->act[2]++; \
        } \
        break; \
    case 3: \
        SPHERE(t, 1) \
        func_0055C030(t, 1.0f); \
        func_003404F0(t->pos, t->pos, &t->unkCC); \
        t->unkD0 += D_00239E3C; \
        y = func_005E5B40(t->pos, &kind, 0xFF); \
        if (!(y < t->pos[1])) { \
            t->act[2]++; \
            t->pos[1] = y; \
            t->unkBA5 = 0; \
            func_005E3ED0(t, 5); \
        } \
        break; \
    case 4: \
        if (ENDED(t)) { \
            func_005E39E0(t); \
        } \
        break; \
    } \
}
void func_005DF2E0(Thing *t);
void func_005DF5A0(Thing *t);
LEAPS(func_005DF2E0, +)
LEAPS(func_005DF5A0, -)

/* (1, 8): steps back from its target, facing them. */
void func_005DF860(Thing *t) {
    DrawObjFull *o = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603420(0x16);
        func_005E3ED0(t, 1);
        func_0055C4E0(t);
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        func_005E4210(t, o->unk38, 0x600);
        func_0055C030(t, 1.0f);
        func_005AD890(t, (s8 *)&t->unkC38);
        break;
    }
}

/* (1, 9): one motion. */
void func_005DF950(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 6);
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED1(t)) {
            func_005E39E0(t);
        }
        func_005AD890(t, (s8 *)&t->unkC38);
        break;
    }
}

/* (1, 10): stands another way. */
void func_005DF9F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        func_005E3ED0(t, 0x18);
        func_0055C4E0(t);
        break;
    case 1:
        func_005DEA50(t);
        func_005AD890(t, (s8 *)&t->unkC38);
        break;
    }
}

/* (1, 11): it is moved to where another console has it. */
void func_005DFA70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005DFA70(Thing *t) {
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
        if (t->pull.walk != 0) {
            func_005E3ED0(t, 3);
            func_0055C4E0(t);
        } else {
            func_005E3ED0(t, 1);
            func_0055C4E0(t);
        }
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

/* (1, 12): stands half a second, turns round, and again. */
void func_005DFC10(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x1E;
        func_005E3ED0(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_005E3ED0(t, 0x1C);
        }
        break;
    case 2:
        if (ENDED(t)) {
            t->act[2] = 1;
            t->unkE = 0x1E;
            t->rot[1] += -0x8000;
            func_005E3FB0(t, 0);
            func_0055C4E0(t);
        }
        break;
    }
}

/* Action 2: at someone. */
void func_005DFD20(Thing *t) {
    D_006DAE90[t->act[1]](t);
}

/* (2, 0), (2, 1), (2, 3), (2, 5): turns to its target (on its heel when they are behind it) and strikes. */
#define STRIKES(func, motion, then) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->unk10 = t->unkBD8 + t->rot[1]; \
        if (t->unkBD8 >= 0x5000 || t->unkBD8 < -0x4FFF) { \
            t->act[2]++; \
            func_005E3ED0(t, 0x1C); \
        } else { \
            t->act[2] += 2; \
            func_005E3ED0(t, 0); \
        } \
        HURT(t) &= 0xFE; \
        break; \
    case 1: \
        if (ENDED(t)) { \
            t->act[2]++; \
            t->rot[1] += -0x8000; \
            func_005E3FB0(t, 0); \
        } \
        break; \
    case 2: \
        if (func_00606430(t, t->unk10 - t->rot[1], 0x800) != 0) { \
            t->act[2]++; \
            func_005E3ED0(t, motion); \
        } \
        break; \
    case 3: \
        if (ENDED(t)) { \
            HURT(t) |= 1; \
            then \
        } \
        break; \
    } \
}
STRIKES(func_005DFD40, 0x12, func_005E41A0(t, 1, 2);)
STRIKES(func_005DFED0, 0x13, func_005E39E0(t);)

/* (2, 2): strikes, turning to them as it does. */
void func_005E0050(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= 0xFE;
        func_005E3ED0(t, 0x14);
        break;
    case 1:
        if (t->layers[0].unk0 <= 128.0f) {
            func_00606430(t, t->unkBD8, 0x200);
        }
        if (ENDED(t)) {
            HURT(t) |= 1;
            func_005E39E0(t);
        }
        break;
    }
}

STRIKES(func_005E0110, 0x15, func_005E3FB0(t, 0); t->rot[1] += 0x5000; func_005E39E0(t);)

/* (2, 4): leaps at them. */
#ifndef VERSION_F2
void func_005E02B0(Thing *t) {
    u8 kind;
    f32 y;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk10 = t->unkBD8 + t->rot[1];
        func_005E3ED0(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        func_00606430(t, t->unk10 - t->rot[1], 0x800);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2]++;
            t->unkCC = 16.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 16.0f * func_00340100(t->rot[1]);
            HURT(t) &= 0xFE;
            t->unkBA5 = 1;
        }
        break;
    case 2:
        SPHERE(t, 1)
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
            t->unk10 = 0;
        }
        break;
    case 3:
        SPHERE(t, 1)
        if (t->unk10 == 0) {
            func_003404F0(t->pos, t->pos, &t->unkCC);
            t->unkD0 += D_00239E3C;
            y = func_005E5B40(t->pos, &kind, 0xFF);
            if (!(y < t->pos[1])) {
                t->pos[1] = y;
                t->unk10 = 1;
            }
        }
        if (ENDED(t) && t->unk10 != 0) {
            t->act[2]++;
            t->unkBA5 = 0;
            func_005E3ED0(t, 0x17);
        }
        break;
    case 4:
        if (ENDED(t)) {
            func_005E39E0(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_005EB980(u8 *arg0, s32 arg1);
ret_u8 func_00679E60(Thing *t, s16 d, s16 step);

void func_005E02B0(Thing *t) {
    u8 frame[0x30];
    f32 temp_f0;
    s16 var_v0;
    u8 *temp_v0;
    u8 *temp_v0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if ((u8)t->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)t, (s32)t->target) + t->rot[1];
        } else {
            var_v0 = t->unkBD8 + t->rot[1];
        }
        t->unk10 = var_v0;
        func_005E3ED0(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        func_00679E60(t, (s16)(s16)(t->unk10 - t->rot[1]), 0x800);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2] += 1;
            t->unkCC = 16.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 16.0f * func_00340100(t->rot[1]);
            t->parts[0x21] &= 0xFE;
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkBA5 = 1;
        temp_v0 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        if (t->layers[0].unk0 < 30.0f) {
            t->unk32 = 0xFF;
        }
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2] += 1;
            t->unk10 = 0;
        }
        break;
    case 3:
        t->unkBA5 = 1;
        temp_v0_2 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        if (t->unk10 == 0) {
            func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
            t->unkD0 += D_00239E3C;
            temp_f0 = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
            if (!(temp_f0 < t->pos[1])) {
                t->pos[1] = temp_f0;
                t->unk10 = 1;
            }
        }
        if (((s8)func_0055C030(t, 1.0f) > 0) && (t->unk10 != 0)) {
            t->act[2] += 1;
            t->unkBA5 = 0;
            func_005E3FB0(t, 0x17);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005E39E0(t);
        }
        break;
    }
}
#endif

STRIKES(func_005E05E0, 0x1F, func_005E41A0(t, 1, 2);)

/* Action 3: hit. */
void func_005E0770(Thing *t) {
    SET(t).unk45 |= 0x10;
    D_006DAEB0[t->act[1]](t);
}

/* After its motion: back to who it saw, or about again. */
#define THEN_ON(t) \
    if (ENDED(t)) { \
        if (func_00604000(t, 0xFA) != 0) { \
            func_005E39E0(t); \
        } else { \
            func_005E3900(t); \
        } \
    }

/* (3, 0): lightly. */
void func_005E07C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, t->unkB1F != 0 ? 9 : rnd() % 3 + 6);
        break;
    case 1:
        THEN_ON(t)
        break;
    }
}

/* (3, 1): harder; whether a wall is behind it. */
void func_005E08A0(Thing *t) {
    f32 normal[4];
    f32 hit[4];
    s32 motion;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkB1F != 0) {
            motion = 0xB;
            if (func_005E42B0(t, normal, hit, 0, 150.0f) != 0) {
                t->unk10 = 1;
            } else {
                t->unk10 = 0;
            }
        } else {
            motion = 0xA;
            if (func_005E42B0(t, normal, hit, -0x8000, 150.0f) != 0) {
                t->unk10 = 2;
            } else {
                t->unk10 = 0;
            }
        }
        func_005E3ED0(t, motion);
        break;
    case 1:
        THEN_ON(t)
        break;
    }
}

/* (3, 2): off its feet, to the front (unkB1F) or its back. */
void func_005E09C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E09C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk10 = t->unkB1F;
        func_005E3ED0(t, t->unkB1F == 0 ? 0xC : 0xD);
        break;
    case 1:
        if (ENDED(t)) {
            if (t->hp <= 0) {
                if (t->unk10 != 0) {
                    if (SET(t).unk44 == 1) {
                        func_005E41A0(t, 4, 4);
                    } else {
                        func_005E41A0(t, 4, 2);
                    }
                } else if (SET(t).unk44 == 1) {
                    func_005E41A0(t, 4, 4);
                } else {
                    func_005E41A0(t, 4, 0);
                }
            } else if (t->unk10 != 0) {
                func_005E41A0(t, 4, 3);
            } else {
                func_005E41A0(t, 4, 1);
            }
        }
        break;
    }
}
#endif

/* Hit in a leap: it is thrown, away from who hit it, and falls. */
#define THROWN(t) \
    case 0: \
        SPHERE(t, 1) \
        t->act[2]++; \
        d = func_00603990(t, (u8 *)t->unk11C); \
        if (t->unkB1F != 0) { \
            motion = 0x1B; \
            t->rot[1] = d ^ 0x8000; \
            t->unkD4 = 5.0f; \
        } else { \
            motion = 0x1A; \
            t->rot[1] = d; \
            t->unkD4 = -5.0f; \
        } \
        t->unkD0 = 0.0f; \
        t->unkCC = 0.0f; \
        func_00191590(&t->unkCC, RAD(t->rot[1])); \
        t->unkD0 = 12.0f; \
        t->unk10 = 0; \
        func_005E3ED0(t, motion); \
        break; \
    case 1: \
        SPHERE(t, 1) \
        func_0055C030(t, 1.0f); \
        func_003404F0(t->pos, t->pos, &t->unkCC); \
        t->unkD0 += D_00239E3C; \
        y = func_005E5B40(t->pos, &kind, 0xFF); \
        if (!(y < t->pos[1])) { \
            t->act[2]++; \
            t->unkBA5 = 0; \
            t->pos[1] = y; \
            t->unk10 = 1; \
            func_005E3ED0(t, 5); \
        } \
        break;

/* (3, 3): in a leap. */
void func_005E0B50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005E0B50(Thing *t) {
    u8 kind;
    f32 y;
    s32 motion;
    s16 d;

    switch (t->act[2]) {
    THROWN(t)
    case 2:
        THEN_ON(t)
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E0B50(Thing *t) {
    u8 frame[0x40];
    f32 temp_f0;
    s32 var_s1;
    s64 temp_v1;
    u8 *temp_v0;
    u8 *temp_v0_2;

    switch (t->act[2]) {
    case 0:
        temp_v0 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        t->act[2] += 1;
        temp_v1 = (s16)(func_00603990(t, (u8 *) t->unk11C));
        if (t->unkB1F != 0) {
            var_s1 = 0x1B;
            t->rot[1] = (s16)temp_v1 ^ 0x8000;
            t->unkD4 = 5.0f;
        } else {
            t->rot[1] = (s16)temp_v1;
            t->unkD4 = -5.0f;
            var_s1 = 0x1A;
        }
        t->unkD0 = 0.0f;
        t->unkCC = 0.0f;
        func_00191590(&t->unkCC, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        t->unkD0 = 12.0f;
        t->unk10 = 0;
        func_005E3ED0(t, var_s1);
        break;
    case 1:
        temp_v0_2 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        temp_f0 = func_005E5B40(t->pos, (frame + 0x3F), 0xFF);
        if (!(temp_f0 < t->pos[1])) {
            t->act[2] += 1;
            t->unkBA5 = 0;
            t->pos[1] = temp_f0;
            t->unk10 = 1;
            func_005E3FB0(t, 5);
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (func_00604000(t, 0xFA) != 0) {
                func_005E39E0(t);
                return;
            }
            func_005E3900(t);
        }
        break;
    }
}
#endif
#endif

/* (3, 4): falls, while it gets up. */
void func_005E0DF0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E0DF0(Thing *t) {
    t->unkC94 |= GAME(1, 513);
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, t->unkB1F == 0 ? 0xC : 0xD);
        break;
    case 1:
        if (ENDED1(t)) {
            if (t->hp <= 0) {
                if (t->unkBA3 == 1) {
                    func_005E41A0(t, 4, 2);
                } else {
                    func_005E41A0(t, 4, 0);
                }
            } else if (t->unkBA3 == 1) {
                func_005E41A0(t, 4, 3);
            } else {
                func_005E41A0(t, 4, 1);
            }
        }
        break;
    }
}
#endif

/* (3, 5): dies, on its feet; */
#ifndef VERSION_F2
void func_005E0F00(Thing *t) {
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 0x1D);
        break;
    case 1:
        if (ENDED(t)) {
            if (SET(t).unk44 == 1) {
                func_005E41A0(t, 4, 4);
            } else {
                func_005E41A0(t, 4, 2);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A074[][0x60];
void F2_func_005F1A50(u8 *arg0, s32 arg1, s32 arg2);

void func_005E0F00(Thing *t) {
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 0x1D);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            func_005E3ED0(t, 0x22);
            return;
        }
        if ((t->unk174 == 1) && !(t->layers[0].unk0 <= 100.0f)) {
            F2_func_005F1A50((u8 *)t, 1, 0);
        }
        break;
    case 2:
        t->unk54A = 4;
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (*D_0071A074[t->set] == 1) {
                func_005E41A0(t, 4, 4);
                return;
            }
            func_005E41A0(t, 4, 2);
        }
        break;
    }
}
#endif

/* (3, 6): by a blow; */
#ifndef VERSION_F2
void func_005E0FD0(Thing *t) {
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkB1F == 0) {
            func_005E3ED0(t, 0x1E);
        } else {
            func_005E3ED0(t, 0x1D);
        }
        break;
    case 1:
        if (ENDED1(t)) {
            if (SET(t).unk44 == 1) {
                func_005E41A0(t, 4, 4);
            } else if (t->unkBA3 == 1) {
                func_005E41A0(t, 4, 2);
            } else {
                func_005E41A0(t, 4, 0);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E0FD0(Thing *t) {
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkB1F == 0) {
            func_005E3ED0(t, 0x1E);
            t->unkBA3 = 2;
            t->unk10 = 0;
            return;
        }
        func_005E3ED0(t, 0x1D);
        t->unkBA3 = 1;
        t->unk10 = 1;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            if (t->unkBA3 == 1) {
                func_005E3ED0(t, 0x22);
                return;
            }
            func_005E3ED0(t, 0x21);
            return;
        }
        if ((t->unk174 == 1) && !(t->layers[0].unk0 <= 100.0f)) {
            F2_func_005F1A50((u8 *)t, (s8)((t->unk10 & 1)), 0);
        }
        break;
    case 2:
        t->unk54A = 4;
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            if (*D_0071A074[t->set] == 1) {
                func_005E41A0(t, 4, 4);
                return;
            }
            if (t->unkBA3 == 1) {
                func_005E41A0(t, 4, 2);
                return;
            }
            func_005E41A0(t, 4, 0);
        }
        break;
    }
}
#endif

/* (3, 7): in a leap. */
void func_005E10E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E10E0(Thing *t) {
    u8 kind;
    f32 y;
    s32 motion;
    s16 d;

    t->unkC94 |= 1;
    switch (t->act[2]) {
    THROWN(t)
    case 2:
        if (ENDED(t)) {
            func_005E41A0(t, 3, 5);
        }
        break;
    }
}
#endif

/* (3, 8): off the wall that was behind it. */
void func_005E1370(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, t->unk10 == 1 ? 0xA : 0xB);
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED1(t)) {
            if (t->hp <= 0) {
                func_005E41A0(t, 4, 0);
            } else {
                func_005E3980(t);
            }
        }
        break;
    }
}

void func_005E1440(Thing *t) {
    func_005E3980(t);
}

/* Action 4: down. */
void func_005E1450(Thing *t) {
    D_006DAEE0[t->act[1]](t);
}

/* (4, 0), (4, 2): lies there, until its set says that it gets up. */
#define LIES(func, how, motion, up) \
void func(Thing *t) { \
    t->unkC94 |= 1; \
    t->unk54A = 4; \
    if (t->hp <= 0) { \
        t->unk32 = 0xFF; \
    } \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        t->unkBA3 = how; \
        func_005E3ED0(t, motion); \
        func_0055C4E0(t); \
        break; \
    case 1: \
        func_0055C030(t, 0.0f); \
        if (D_00386310[t->set] == 0xFF) { \
            SET(t).unk45 = 0; \
            t->hp = SET(t).maxHp; \
            SET(t).hp = SET(t).maxHp; \
            func_005E41A0(t, 4, up); \
        } \
        break; \
    } \
}
/* (4, 1), (4, 3): gets up. */
#define GETS_UP(func, how, lying, motion) \
void func(Thing *t) { \
    t->unkC94 |= 1; \
    t->unk54A = 4; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        t->unkBA3 = how; \
        D_00386310[t->set] = 0xFF; \
        t->unkC2E = 0; \
        func_005E3ED0(t, lying); \
        func_005E3ED0(t, motion); \
        break; \
    case 1: \
        if (ENDED(t)) { \
            t->unkBA3 = 0; \
            func_005E41A0(t, 1, 0); \
        } \
        break; \
    } \
}
void func_005E1470(Thing *t);
LIES(func_005E1470, 2, 0xF, 1)
GETS_UP(func_005E15A0, 2, 0xF, 0x10)
void func_005E1670(Thing *t);
LIES(func_005E1670, 1, 0xE, 3)
GETS_UP(func_005E17A0, 1, 0xE, 0x11)

/* (4, 4): fades away, and is back later somewhere else. */
#ifndef VERSION_F2
void func_005E1870(Thing *t) {
    u8 *p;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        if (t->unkBA3 == 1) {
            func_005E3ED0(t, 0xE);
        } else {
            func_005E3ED0(t, 0xF);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        t->color[3] = t->color[1] = t->color[2] = t->color[0];
        func_0055C030(t, 0.0f);
        break;
    case 3:
        t->unk54A |= 1;
        t->visible = 0;
        if (D_00386310[t->set] == 0xFF) {
            p = func_00602EA0(t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
            if (p != NULL) {
                SET(t).unk45 = 0;
                SET(t).unk43 = p[1];
                t->pos[0] = (f32)FIELD(p, s32, 4);
                t->pos[1] = (f32)FIELD(p, s32, 8);
                t->pos[2] = (f32)FIELD(p, s32, 0xC);
                t->rot[1] = FIELD(p, u16, 2);
                t->hp = t->maxHp;
                t->unkBA5 = 1;
                func_005E41A0(t, 0xA, p[0]);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A073[];
extern u8 D_0071A075[];

void func_005E1870(Thing *t) {
    u8 *temp_v0_4;
    u8 temp_v0_2;

    u8 temp_v0_3;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        if (t->unkBA3 == 1) {
            if (t->unkC == 0) {
                func_005E3ED0(t, 0xE);
                return;
            }
            func_005E3FB0(t, 0xE);
            return;
        }
        if (t->unkC == 0) {
            func_005E3ED0(t, 0xF);
            return;
        }
        func_005E3FB0(t, 0xF);
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        temp_v0_2 = t->color[0];
        if ((s32)temp_v0_2 < 8) {
            t->color[0] = 0;
            t->act[2] += 1;
            t->visible = 0;
            t->color[0] = 0xFF;
        } else {
            t->color[0] = temp_v0_2 - 8;
        }
        temp_v0_3 = t->color[0];
        t->color[2] = temp_v0_3;
        t->color[1] = temp_v0_3;
        t->color[3] = temp_v0_3;
        func_0055C030(t, 0.0f);
        break;
    case 3:
        t->unk54A |= 1;
        t->visible = 0;
        if (D_00386310[t->set] == 0xFF) {
            temp_v0_4 = func_00602EA0(t->scenario, (u16)D_0048AEB0[t->scenario], (u16)t->unkBAC[9]);
            if (temp_v0_4 != NULL) {
                FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
                FIELD((D_0071A073 + (t->set * 0x60)), u8, 0) = FIELD(temp_v0_4, u8, 1);
                t->pos[0] = (f32)FIELD(temp_v0_4, s32, 4);
                t->pos[1] = (f32)FIELD(temp_v0_4, s32, 8);
                t->pos[2] = (f32)FIELD(temp_v0_4, s32, 0xC);
                t->rot[1] = (s16)FIELD(temp_v0_4, u16, 2);
                t->hp = t->maxHp;
                t->unkBA5 = 1;
                func_005E41A0(t, 0xA, FIELD(temp_v0_4, u8, 0));
            }
        }
        break;
    }
}
#endif

/* Action 5: not there yet. */
void func_005E1AA0(Thing *t) {
    D_006DAF00[t->act[1]](t);
}

/* (5, 0), (5, 1): not in this room. */
void func_005E1AC0(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

#define WAITS(t) t->unkE = SET(t).unk41 * 0x3C / SKIP;

/* (5, 2): in its glass, until its set wakes it (unk2E) and it breaks out. */
void func_005E1B00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E1B00(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkBA3 = 0;
        t->unk199 = 0x64;
        func_005E3ED0(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (SET(t).unk2E != 0) {
            t->act[2]++;
            WAITS(t)
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = 0x1E;
            t->unkCA0 = 1;
            t->unkCA1 = 0xFF;
            func_005E3ED0(t, 0x19);
            func_005AF150(t);
        }
        break;
    case 3:
        if (t->unkCA1 >= 3) {
            t->unkCA1 -= 3;
        } else {
            t->unkCA1 = 0;
        }
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        if (ENDED(t)) {
            t->act[2] = 5;
            WHOLE(t)
            func_005E3ED0(t, 0x18);
        }
        break;
    case 4:
        if (t->unkCA1 >= 0x3C) {
            t->unkCA1 -= 0x3C;
        } else {
            t->unkCA1 = 0;
        }
        if (ENDED(t)) {
            t->act[2]++;
            WHOLE(t)
            func_005E3ED0(t, 0x18);
            t->unk199 = func_006BC9D0(t);
        }
        break;
    case 5:
        if (ENDED(t)) {
            func_005E3900(t);
        }
        break;
    }
}
#endif

/* (5, 3): stands there until its set and its event wake it. */
void func_005E1DD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E1DD0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005E3FB0(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (SET(t).unk2E != 0) {
            WAITS(t)
            if (t->unkBAC[5] == 0 || BIT(D_0048AD90, t->unkBAC[5])) {
                t->act[2] = 3;
            } else {
                t->act[2]++;
            }
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (BIT(D_0048AD90, t->unkBAC[5])) {
            t->act[2]++;
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_005E3900(t);
        }
        break;
    }
}
#endif

/* (5, 4): leaps in from below. */
void func_005E1FD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005E1FD0(Thing *t) {
    Vec3 v = D_006DAF18;
    f32 below[4];
    u8 kind;
    f32 y;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (SET(t).unk2E != 0) {
            t->act[2]++;
            WAITS(t)
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 0xA;
            func_005E3FB0(t, 4);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00191590(&v.x, RAD(t->rot[1]));
            t->unkCC = v.x;
            t->unkD0 = v.y;
            t->unkD4 = v.z;
            t->unkD0 = 16.0f;
            WORK->from = t->pos[1];
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        below[1] = -2000.0f;
        below[0] = 0.0f;
        below[2] = 0.0f;
        func_003404F0(below, below, t->pos);
        if (func_0054D4F0(t->pos, below, 0xFF, 0x81) == 1) {
            y = func_005E5B40(t->pos, &kind, 0xFF);
            if (!(y < t->pos[1])) {
                t->act[2]++;
                t->unkBA5 = 0;
                t->pos[1] = y;
                func_005E3ED0(t, 5);
            }
        } else if (!(WORK->from < t->pos[1])) {
            t->act[2]++;
            t->unkBA5 = 0;
            func_005E3ED0(t, 5);
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if (ENDED(t)) {
            func_005E3900(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];

void func_005E1FD0(Thing *t) {
    u8 frame[0x40];

    f32 temp_f0;

    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(&D_006DAF18, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32)D_006DAF18.z;
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)((s16)(s64)FIELD((D_0071A071 + (t->set * 0x60)), u8, 0) * 0x3C) / (s32)D_0023BF7C);
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        break;
    case 1:
        t->visible = 0;
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2] += 1;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 0xA;
            func_005E3FB0(t, 4);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->pos[1] += 16.0f;
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2] += 1;
            func_00191590((f32 *)(frame + 0x30), (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
            t->unkCC = FIELD((frame + 0x30), f32, 0);
            t->unkD0 = FIELD((frame + 0x30), f32, 4);
            t->unkD4 = FIELD((frame + 0x30), f32, 8);
            t->unkD0 = 16.0f;
            FIELD(D_0023BEC0, f32, 0x58) = (f32)t->pos[1];
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        FIELD(frame, s32, 0x24) = 0xC4FA0000;
        FIELD(frame, f32, 0x20) = 0.0f;
        FIELD(frame, s32, 0x28) = 0;
        func_003404F0((f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) t->pos));
        if (func_0054D4F0(t->pos, (const f32 *)(frame + 0x20), 0xFF, 0x81) == 1) {
            temp_f0 = func_005E5B40(t->pos, (frame + 0x3F), 0xFF);
            if (!(temp_f0 < t->pos[1])) {
                t->act[2] += 1;
                t->unkBA5 = 0;
                t->pos[1] = temp_f0;
                func_005E3FB0(t, 5);
                return;
            }
        } else if (!(FIELD(D_0023BEC0, f32, 0x58) < t->pos[1])) {
            t->act[2] += 1;
            t->unkBA5 = 0;
            func_005E3FB0(t, 5);
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005E3900(t);
        }
        break;
    }
}
#endif
#endif

/* Action 7: comes in from the next room. */
void func_005E2320(Thing *t) {
    D_006DAF30[t->act[1]](t);
}

/* Puts it at the door. */
#define AT(t) \
    t->rot[1] = t->unkAC8; \
    *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
/* It comes in: walks; waits for the door to be free; opens it first; breaks it. */
#define WALKS_IN(t, start) \
    t->act[2] = 1; \
    t->unkE = 0x1E; \
    start(t, 1); \
    func_0055C4E0(t);
#define OPENS(t, start) \
    t->act[2] = 3; \
    t->unkE = 0x1E; \
    func_00540260(t, t->unkABB); \
    start(t, 0); \
    func_0055C4E0(t);
#define BREAKS(t) \
    func_005E3FB0(t, 0x12); \
    func_0055C4E0(t); \
    HURT(t) &= 0xFE;
/* How, by the door (unkAB9) and what it is doing. */
#define BY_DOOR(t, door, blows) \
    switch (t->unkAB9) { \
    case 7: \
        WALKS_IN(t, func_005E3FB0) \
        break; \
    case 0x1A: \
    case 0x29: \
        switch (func_00551C20(door)) { \
        case 1: \
        case 6: \
            WALKS_IN(t, func_005E3FB0) \
            break; \
        case 5: \
            t->act[2] = 2; \
            func_005E3FB0(t, 0); \
            func_0055C4E0(t); \
            break; \
        case 4: \
            OPENS(t, func_005E3FB0) \
            break; \
        default: \
            t->act[2] = 4; \
            BREAKS(t) \
            break; \
        } \
        break; \
    case 1: \
    case 2: \
    case 3: \
    case 4: \
    case 5: \
    case 6: \
    case 0x27: \
    case 0x28: \
        t->act[2] = 4; \
        blows \
        BREAKS(t) \
        break; \
    }
/* The steps after that. */
#define COMES_IN(t, breaking) \
    case 1: \
        func_0055C030(t, 1.0f); \
        if (--t->unkE <= 0) { \
            func_005E3900(t); \
        } \
        break; \
    case 2: \
        switch (func_00551C20(SET(t).door)) { \
        case 1: \
        case 6: \
            WALKS_IN(t, func_005E3ED0) \
            break; \
        case 4: \
            OPENS(t, func_005E3ED0) \
            break; \
        } \
        break; \
    case 3: \
        func_0055C030(t, 1.0f); \
        if (--t->unkE <= 0) { \
            WALKS_IN(t, func_005E3ED0) \
        } \
        break; \
    case 4: \
        breaking \
        t->unkAB8 = 0; \
        t->unkAB9 = 0; \
        door = SET(t).door; \
        func_00551590(1, door, t); \
        AT(t) \
        how = func_00551C20(door); \
        if (how == 1 || how == 6) { \
            t->act[2]++; \
            HURT(t) |= 1; \
        } else if (t->unkAB8 != 0 && t->unkAB9 == 7) { \
            t->act[2]++; \
            HURT(t) |= 1; \
        } \
        break; \
    case 5: \
        if (ENDED1(t)) { \
            t->act[2]++; \
            t->unkE = 0x1E; \
            func_005E3ED0(t, 0); \
            func_0055C4E0(t); \
        } \
        break; \
    case 6: \
        if (--t->unkE <= 0) { \
            WALKS_IN(t, func_005E3ED0) \
        } \
        break;

/* (7, 0): by a door. */
void func_005E2340(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E2340(Thing *t) {
    u8 door;
    s32 how;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->unkAB8 = 0;
        t->unkAB9 = 0;
        door = SET(t).door;
        func_00551590(1, door, t);
        AT(t)
        if (t->unkAB8 != 0) {
            BY_DOOR(t, door, )
        }
        break;
    COMES_IN(t, func_0055C030(t, 1.0f);)
    }
}
#endif

/* (7, 1): by another way. */
void func_005E28B0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00551590(2, SET(t).door - 0x10, t);
        AT(t)
        t->unkE = 0x1E;
        func_005E3FB0(t, 1);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_005E3900(t);
        }
        break;
    }
}

void func_005E29D0(Thing *t) {
}

/* (7, 3): by a door of its own choice, or where that would be. */
void func_005E29E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E29E0(Thing *t) {
    f32 v[4];
    f32 d[4];
    u8 on;
    u8 room;
    u8 to;
    u8 door;
    s32 how;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        door = SET(t).door;
        if (func_005519C0(door, &on, &room, &to) == 0) {
            break;
        }
        if (on != 0) {
            func_00551590(1, door, t);
            AT(t)
        } else {
            if (func_00551550(door, t, t->unkABC, &t->unkAC8, 0) == 0) {
                break;
            }
            AT(t)
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 55.0f;
            func_006037B0(t, v, d);
            v[0] = t->pos[0] + d[0];
            v[1] = t->pos[1] + d[1];
            v[2] = t->pos[2] + d[2];
            t->unkAB8 = 0;
            t->unkAB9 = 0;
            func_005ABBE0(50.0f, v, t, 4);
        }
        if (t->unkAB8 != 0) {
            BY_DOOR(t, door, t->unk10 = 3;)
        }
        break;
    COMES_IN(t,
        if (ENDED1(t)) {
            if (--t->unk10 <= 0) {
                t->unk10 = 3;
                func_00576690(t, 0x22);
            }
        })
    }
}
#endif

/* Action 10: off to come in elsewhere. */
void func_005E3090(Thing *t) {
    D_0023AB48[t->act[1]](t);
}

void func_005E30B0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        SET(t).door = SET(t).unk43;
        SET(t).unk3E = SET(t).unk41 % 8;
        func_005E3FB0(t, 0);
        func_0055C4E0(t);
        t->unkC2B = 0;
        func_00602250(t->unkC44, func_006022A0(t->pos, -1));
        func_00576690(t, 0x1E);
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        ACT(t, 7, 3)
        break;
    }
}

/* It was hit (unk13F): its wound, and the action that shows it. */
#define PUSHED(t) func_005777B0(D_0023AB40, WORK)
s32 func_005E31F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005E31F0(Thing *t) {
    DrawObjFull *o;
    s32 r;
    u8 motion;

    o = func_00605D80(t);
    t->unk11C = o;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (o != NULL && (o->type == 0 || o->type == 1)) {
            o->unkB1E = 6;
        }
    }
    if (o != NULL) {
        t->unkB1F = (u32)((s16)func_00346C50(t->pos, o->unk38) - t->rot[1] + 0x4000) >> 0xF;
        if (t->unk520 == 0x1C && !(t->layers[0].unk0 < 18.0f)) {
            t->rot[1] += -0x8000;
            t->unkB1F ^= 1;
            func_0018F7F0(BONES(t)[1]->local[0]);
        }
    } else {
        t->unkB1F = 0;
    }
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x16);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(o);
    }
    r = func_0060F0C0(t, o, 0x3E8) & 0xFF;
    if (r == 2) {
        r = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    switch (t->act[0]) {
    case 3:
        if (func_005E3790(t) != 0) {
            PUSHED(t);
        } else if (r != 0) {
            func_005E3620(t);
        } else {
            PUSHED(t);
        }
        break;
    case 4:
        if (func_005E3810(t) != 0) {
            if (r == 1) {
                func_005E36D0(t);
            } else {
                PUSHED(t);
            }
        } else if (func_005E3850(t) != 0) {
            if (r != 0) {
                func_005E3620(t);
            } else if (BLOW(t) == 1 || BLOW(t) == 2) {
                func_005E3590(t);
            } else {
                PUSHED(t);
            }
        } else if (r != 0) {
            func_005E36D0(t);
        } else if (BLOW(t) == 2) {
            func_005E36D0(t);
        } else {
            PUSHED(t);
        }
        break;
    case 2:
    default:
        if (r != 0) {
            func_005E3620(t);
        } else {
            func_005E3590(t);
        }
        break;
    }
    if (r == 1) {
        if (SET(t).unk44 == 1) {
            motion = 4;
        } else if (t->unkBA3 == 1) {
            motion = 2;
        } else {
            motion = 0;
        }
        func_00577CA0(t, motion);
        SET(t).unk45 = 1;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];
s32 F2_func_005F0250(u8 *arg0);
void func_005403E0(s32 id, s32 arg);

s32 func_005E31F0(Thing *t) {
    DrawObjFull *temp_v0;
    s32 var_s0;
    u8 temp_v0_2;

    u8 var_a1;

    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    if (temp_v0 != NULL) {
        t->unkB1F = (u8)((u32)(((((s16)func_00346C50(t->pos, temp_v0->unk38) - t->rot[1]) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
        if ((t->unk520 == 0x1C) && !(t->layers[0].unk0 < 18.0f)) {
            t->rot[1] -= 0x8000;
            t->unkB1F ^= 1;
            func_0018F7F0((f32 *)(FIELD(t->model, s32, 0x824) + 0x40));
        }
    } else {
        t->unkB1F = 0;
    }
    D_006F74F0[t->pad140[1]](t, 0x16);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_s0 = func_0060F0C0(t, temp_v0, 0x3E8) & 0xFF;
    if (var_s0 == 2) {
        var_s0 = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    switch (t->act[0]) {
    case 2:
        if (var_s0 != 0) {
            func_005E3620(t);
        } else {
            func_005E3590(t);
        }
        break;
    case 3:
        if (func_005E3790(t) != 0) {
            func_005777B0(D_0023AB40, (u8 *) D_0023BEC0);
        } else if (var_s0 != 0) {
            func_005E3620(t);
        } else if (F2_func_005F0250((u8 *)t) != 0) {
            func_005E3590(t);
        } else {
            func_005777B0(D_0023AB40, (u8 *) D_0023BEC0);
        }
        break;
    case 4:
        if (func_005E3810(t) != 0) {
            if ((var_s0 & 0xFF) == 1) {
                func_005E36D0(t);
            } else {
                func_005777B0(D_0023AB40, (u8 *) D_0023BEC0);
            }
        } else if (func_005E3850(t) != 0) {
            if (var_s0 != 0) {
                func_005E3620(t);
            } else {
                if ((t->pad140[0] == 1) || (t->pad140[0] == 2)) {
                    func_005E3590(t);
                } else {
                    func_005777B0(D_0023AB40, (u8 *) D_0023BEC0);
                }
            }
        } else if (var_s0 != 0) {
            func_005E36D0(t);
        } else if (t->pad140[0] == 2) {
            func_005E36D0(t);
        } else {
            func_005777B0(D_0023AB40, (u8 *) D_0023BEC0);
        }
        break;
    default:
        if (var_s0 != 0) {
            func_005E3620(t);
        } else {
            func_005E3590(t);
        }
        break;
    }
    if ((var_s0 & 0xFF) == 1) {
        if (*D_0071A074[t->set] == 1) {
            var_a1 = 4;
        } else if (t->unkBA3 == 1) {
            var_a1 = 2;
        } else {
            var_a1 = 0;
        }
        func_00577CA0(t, var_a1);
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
        if (t->unk4 == 1) {
            if (t->unkBAC[0] != 0) {
                func_005403E0((s32)t->unkBAC[0], 1);
            }
        }
    }
    return 1;
}
#endif
#endif

/* How it is hit, by the blow; (3, 3) in a leap. */
s32 func_005E3590(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005E3590(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 3;
        return 0;
    }
    switch (BLOW(t)) {
    case 0:
        t->act[1] = 0;
        break;
    case 1:
        t->act[1] = 1;
        break;
    case 2:
        t->act[1] = 2;
        if (t->unkB1F == 0) {
            t->unkBA3 = 2;
        } else {
            t->unkBA3 = 1;
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005E3590(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        if ((s32)t->pad140[0] >= 2) {
            t->act[1] = 7;
            return 0;
        }
        t->act[1] = 3;
        return 0;
    }
    switch (t->pad140[0]) {
    case 0:
        t->act[1] = 0;
        return 0;
    case 1:
        t->act[1] = 1;
        return 0;
    case 2:
        t->act[1] = 2;
        if (t->unkB1F == 0) {
            t->unkBA3 = 2;
        } else {
            t->unkBA3 = 1;
        }
        return 1;
    default:
        return 0;
    }
}
#endif
#endif

/* It dies. */
void func_005E3620(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
        t->unkBA3 = 1;
        return;
    }
    switch (BLOW(t)) {
    case 0:
        t->act[1] = 5;
        t->unkBA3 = 1;
        break;
    case 1:
        t->act[1] = 6;
        if (t->unkB1F == 0) {
            t->unkBA3 = 2;
        } else {
            t->unkBA3 = 1;
        }
        break;
    case 2:
        t->act[1] = 2;
        if (t->unkB1F == 0) {
            t->unkBA3 = 2;
        } else {
            t->unkBA3 = 1;
        }
        break;
    }
}

/* It is hit as it lies there. */
void func_005E36D0(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA3 == 1) {
        if (t->hp <= 0) {
            if (SET(t).unk44 == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (SET(t).unk44 == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

/* It falls already. */
s32 func_005E3790(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 7;
}

/* It lies there. */
s32 func_005E3810(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    return t->act[1] == 2;
}

/* It is on its feet again, nearly. */
s32 func_005E3850(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1) {
        if (t->unk520 == 0x10 && !(t->layers[0].unk0 < 56.0f)) {
            return 1;
        }
    } else if (t->act[1] == 3) {
        if (t->unk520 == 0x11 && !(t->layers[0].unk0 < 50.0f)) {
            return 1;
        }
    }
    return 0;
}

/* About again: stands, or (three in four) walks. */
#ifndef VERSION_F2
void func_005E3900(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (rnd() & 3) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005E4000(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E3900(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (func_0060EF30(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005E4000(t);
        return;
    }
    if (func_001ADEF0(1) & 0xFFFF & 3) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005E4000(t);
    t->unkC36 = 1;
}
#endif

/* It comes for who it noticed. */
#ifndef VERSION_F2
void func_005E3980(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->act[0] = 1;
    t->act[1] = 3;
    func_005E4000(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E3980(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (func_0060EF30(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005E4000(t);
        return;
    }
    t->act[0] = 1;
    t->act[1] = 3;
    func_005E4000(t);
    t->unkC36 = 1;
}
#endif

/* Its next move at its target. */
void func_005E39E0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (NOTICES(t) < 0xFA) {
        func_005E3900(t);
    } else if (func_005E43C0(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005E4000(t);
        t->unkC36 = 1;
    }
}

/* Its head straight. */
void func_005E3A90(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005E3A90(Thing *t) {
    WORK->looks = 0;
    WORK->step[0] = WORK->step[1] = WORK->step[2] = 0;
    WORK->to[0] = WORK->to[1] = WORK->to[2] = 0;
    WORK->head[0] = WORK->head[1] = WORK->head[2] = 0;
}
#endif

/* Turns its head to its target, or (look 0) back. */
void func_005E3AF0(Thing *t, s32 look);
#ifdef NON_MATCHING   /* first draft */
void func_005E3AF0(Thing *t, s32 look) {
    s16 ang[4];

    if (look != 0) {
        if (t->target != NULL && t->unkBD4 < 2000.0f && t->unkBD8 < 0x6000 && t->unkBD8 >= -0x5FFF) {
            look = 1;
        } else {
            look = 0;
            WORK->looks = 0;
        }
    }
    if (look != 0) {
        WORK->to[0] = 0x1200;
        WORK->head[0] = 0x1200;
        WORK->to[1] = t->unkBD8;
        WORK->to[2] = 0;
    } else {
        WORK->to[0] = 0x1200;
        WORK->head[0] = 0x1200;
        WORK->to[1] = 0;
        WORK->to[2] = 0;
        WORK->looks = 0;
    }
    if (WORK->looks == 0) {
        WORK->time = 8;
        WORK->looks = 1;
    }
    ang[0] = WORK->to[0];
    ang[1] = WORK->to[1];
    ang[2] = WORK->to[2];
    func_005E3C10(t, ang);
}
#endif

/* Its head a step nearer to ang, on top of its motion. */
void func_005E3C10(Thing *t, s16 *ang);
#ifdef NON_MATCHING   /* first draft */
void func_005E3C10(Thing *t, s16 *ang) {
    f32 m[4][4];
    FlBone *head;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (ang[i] >= 0x3000) {
            ang[i] = 0x2FFF;
        }
        if (ang[i] < -0x2FFF) {
            ang[i] = -0x2FFF;
        }
    }
    if (WORK->time <= 0) {
        WORK->time = 4;
    }
    for (i = 0; i < 3; i++) {
        WORK->step[i] = (ang[i] - WORK->head[i]) / WORK->time;
    }
    WORK->time--;
    for (i = 0; i < 3; i++) {
        WORK->head[i] += WORK->step[i];
        ang[i] = WORK->head[i];
    }
    head = BONES(t)[22];
    ang[0] += ANG(head->cur[1][0]);
    ang[1] += ANG(head->cur[1][1]);
    ang[2] += ANG(head->cur[1][2]);
    func_00340310(ang[0], ang[1], ang[2], head->local[0]);
    func_00190E00(m[0], BONES(t)[13]->local[0]);
    func_00190DB0(BONES(t)[22]->local[0], m[0]);
}
#endif

/* Starts motion, or goes on with it. */
#ifndef VERSION_F2
void func_005E3ED0(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)(u32)SKIP;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            blend = 5.0f * (f32)(u32)SKIP;
        }
        func_00578150(t, (s16)motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);

void func_005E3ED0(Thing *t, s32 motion) {
    f32 var_f0;
    f32 var_f0_2;

    f32 var_f13;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f13 = 10.0f * var_f0;
    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            var_f13 = 0.0f;
        } else if (t->act[0] == 1) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            var_f13 = 5.0f * var_f0_2;
        }
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), 0.0f, var_f13);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif

/* The same, at once. */
#ifndef VERSION_F2
void func_005E3FB0(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        func_00578150(t, (s16)motion, 0.0f, 0.0f);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E3FB0(Thing *t, s32 motion) {
    if (t->unk520 != motion) {
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), 0.0f, 0.0f);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif

/* How long the action just begun lasts. */
void func_005E4000(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005E4000(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = ((rnd() & 3) * 0x3C + 0x78) / SKIP;
            break;
        case 2:
            t->unkC = 0x3C / SKIP;
            t->unkE = ((rnd() & 3) * 0x3C + 0x3C) / SKIP;
            break;
        case 3:
            t->unkC = 0x3C / SKIP;
            t->unkE = 0x78 / SKIP;
            break;
        case 4:
            t->unkC = 0x3C / SKIP;
            t->unkE = 0x168 / SKIP;
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E4000(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    if (t->act[0] != 5) {
        switch (t->act[0]) {
        default:
            if (t->act[0] != 2) {
                if (t->act[0] != 1) {
                    return;
                }
                if (t->act[1] != 4) {
                    if (t->act[1] != 3) {
                        if (t->act[1] != 2) {
                            if (t->act[1] != 1) {
                                if (t->act[1] != 0) {
                                    return;
                                }
                                t->unkE = func_00603480();
                                return;
                            }
                            t->unkE = (s16)((s32)(((func_001ADEF0(1) & 0xFFFF & 3) * 0x3C) + 0x78) / (s32)D_0023BF7C);
                            return;
                        }
                        t->unkC = (s16)(0x3C / (s32)D_0023BF7C);
                        t->unkE = (s16)((s32)(((func_001ADEF0(1) & 0xFFFF & 3) * 0x3C) + 0x3C) / (s32)D_0023BF7C);
                        return;
                    }
                    t->unkC = (s16)(0x3C / (s32)D_0023BF7C);
                    t->unkE = (s16)(0x78 / (s32)D_0023BF7C);
                    return;
                }
                t->unkC = (s16)(0x3C / (s32)D_0023BF7C);
                t->unkE = (s16)(0x168 / (s32)D_0023BF7C);
            }
            break;
        case 3:
            if (t->act[1] != 7) {
                return;
            }
            if (t->unkB1F != 0) {
                t->unkE = 0x2A;
                return;
            }
            t->unkE = 0x24;
            break;
        case 4:
                        if ((t->act[1] != 3) && (t->act[1] != 1)) {
                            if ((t->act[1] != 4) && (t->act[1] != 2) && (t->act[1] != 0)) {
                                return;
                            }
                            if (t->unkBE8[0] != 4) {
                                goto block_31;
                            }
                        } else if (t->unkBE8[0] != 4) {
            block_31:
                            t->unkC = 1;
                        }
            break;
        }
    }
}
#endif
#endif

/* Its next action. */
void func_005E41A0(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005E4000(t);
    if (act == 0xA) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* Turns to `to`, no more than step. */
void func_005E4210(Thing *t, const f32 *to, s16 step);
#ifdef NON_MATCHING   /* first draft */
void func_005E4210(Thing *t, const f32 *to, s16 step) {
    s16 d = (s16)func_00346C50(t->pos, to) - t->rot[1];

    if (step >= d && d >= -step) {
        t->rot[1] += d;
    } else if (d > 0) {
        t->rot[1] += step;
    } else {
        t->rot[1] -= step;
    }
}
#endif

/* What it would hit dist ahead, turn from its heading. */
s32 func_005E42B0(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
#ifdef NON_MATCHING   /* first draft */
s32 func_005E42B0(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist) {
    f32 to[4];
    f32 n[4];
    f32 h[4];
    s32 kind;
    s16 a = t->rot[1] + turn;

    to[0] = dist * func_003400C0(a);
    to[1] = 0.0f;
    to[2] = dist * func_00340100(a);
    func_003404F0(to, to, t->pos);
    if (func_005494C0(t->pos, to, h, n, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)n;
        *(Vec3 *)hit = *(Vec3 *)h;
        return 1;
    }
    return 0;
}
#endif

/* Whether it strikes at its target now: (2, 0) or (2, 5) within 100, one of the others within 150 or 200, a leap
   (2, 4) from further off. */
#define STRIKE(t, step) \
    func_005E41A0(t, 2, step); \
    func_005E3A90(t); \
    func_005E3AF0(t, 0); \
    return 1;
/* They have but a quarter of their health left. */
#define WEAK(o) (FIELD(o, s16, 0x544) <= FIELD(o, s16, 0x546) / 4)
s32 func_005E43C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005E43C0(Thing *t) {
    DrawObjFull *o = t->target;
    u8 blows[4];

    blows[0] = D_0023AB4C[0];
    blows[1] = D_0023AB4C[1];
    blows[2] = D_0023AB4C[2];
    blows[3] = D_0023AB4C[3];
    if (func_0060EF30(t) == 0) {
        return 0;
    }
    if (o == NULL) {
        return 0;
    }
    if (NOTICES(t) < 0xFA) {
        return 0;
    }
    if (UNFIT(o)) {
        return 0;
    }
    if (FIELD(o, u8, 8) == 5) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (t->unkBD4 <= 100.0f) {
        if (WEAK(o)) {
            func_005E41A0(t, 2, 0);
        } else {
            func_005E41A0(t, 2, 5);
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (WORK->wait[0] <= 0 && t->unkBD4 <= 150.0f) {
        WORK->wait[0] = 0xB4 / SKIP;
        if (FIELD(o, u8, 0x54F) == 0 || FIELD(o, u8, 0x54F) == 0x80) {
            func_005E41A0(t, 2, 3);
        } else {
            func_001ADEF0(1);
            func_005E41A0(t, 2, blows[rnd() & 3]);
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (WORK->wait[1] <= 0 && (t->maxHp / 3 >= t->hp || WEAK(o)) && t->unkBD4 <= 200.0f) {
        WORK->wait[1] = 0x12C / SKIP;
        STRIKE(t, 2)
    }
    if (D_00306590.unk1A == 0x23 && D_00306590.unk1C == 0x18) {
        return 0;
    }
    if (t->unkBD8 < 0x1000 && t->unkBD8 >= -0xFFF) {
        if (t->act[0] == 1 && t->act[1] == 4) {
            if (0xF0 / SKIP >= t->unkE) {
                STRIKE(t, 4)
            }
        } else if (t->unkBE8[0] == 3 && t->unkBE8[1] == 0 && !(t->unkBD4 < 150.0f)) {
            STRIKE(t, 4)
        }
    }
    return 0;
}
#endif

/* Its waits run down. */
void func_005E47A0(Thing *t) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *w = &WORK->wait[i];

        if (*w > 0) {
            *w = *w - 1;
        }
    }
}

void func_005E47F0(Thing *t) {
}

/* The colour of its part a, as it fades in. */
void func_005E4800(Thing *t, s32 a) {
    if (t->unkCA0 != -1 && t->unkCA0 == a) {
        func_001AE9C0(0x67, t->unkCA1 << 24 | 0xFFFFFF);
    }
}

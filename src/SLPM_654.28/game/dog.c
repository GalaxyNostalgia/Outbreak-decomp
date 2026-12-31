#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "model.h"
#include "vecinl.h"
#include "effect.h"
#include "leech.h"

/* GAME.BIN: enemy kind 3 (D_006D7110; model 2): the dogs. They stand and drool, notice someone, trot or run to
   them, circle and growl, jump at them (2, 0) or bite (2, 1), and hold on to who is down (2, 2). */

typedef void (*DogFn)(Thing *t);

/* Their own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    u8 stride;          /* 0x28: how long their run's motion is */
    u8 looks;           /* 0x29: the head follows someone */
    s16 lookTime;       /* 0x2A: frames until it is there */
    s16 lookStep[2];    /* 0x2C: a frame's turn */
    s16 look[2];        /* 0x30: how it is turned */
    f32 vel[3];         /* 0x34 */
} DogWork;
#define WORK(t) ((DogWork *)&(t)->padCD0[8])

extern DogFn D_006DA8A0[];      /* the states, by action */
extern DogFn D_006DA8C0[];      /* 1: about, by step */
extern DogFn D_006DA900[];      /* 2: at someone */
extern DogFn D_006DA910[];      /* 3: hit */
extern DogFn D_006DA930[];      /* 4: down */
extern DogFn D_006DA950[];      /* 5: not there yet, or no more */
extern u8 D_006DA968[];
extern Vec3 D_006DA978;
extern Vec3 D_006DA988;
extern Vec4f D_006DA9A0;
extern Vec3 D_006DA9B0;
extern u8 D_0023AB10[8];
extern void *D_0023AC98[];
extern void *D_0023AC9C[];
extern Vec4f *D_0023ACA0[];
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed walking, running */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern u32 D_0048AD90[];        /* the event flags */
extern u8 D_00386310[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239CE4;          /* 0.0000001 */
extern f32 D_00239E14;          /* 0.001 */
extern f32 D_00239E18;          /* 2 pi */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF440(s32 room);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
f32 func_00191AD0(f32 x);
void func_00192C00(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_005403E0(s32 id, u8 arg);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577BC0(Thing *t);
s32 func_005780F0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
s16 func_00579590(Thing *t, s8 who);
ret_u16 func_005796E0(Thing *t, s8 who);
ret_u8 func_00579740(Thing *t, s8 who);
void func_00579A40(Thing *t, void *target);
s32 func_00579C10(Thing *t);
s8 func_00579C60(Thing *t);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005AD890(Thing *t, s8 *wait);
void func_005E5AF0(Thing *t, f32 *p, s32 want);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
void func_006031B0(Thing *t);
s16 func_00603260(Thing *t, u8 n);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

void func_00547A50(Obj250L *p);

void func_005D7CB0(Thing *t);
void func_005D7D60(Thing *t);
void func_005D8060(Thing *t);
void func_005D8550(Thing *t);
void func_005D85E0(Thing *t);
void func_005D8650(Thing *t, u8 act, u8 kind);
void func_005D8780(Thing *t);
u8 func_005D8920(Thing *t);
void func_005D8BD0(Thing *t);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D8E20(Thing *t);
s32 func_005D8E90(Thing *t, f32 d);
s16 func_005D8FF0(Thing *t, s16 *turn);
s8 func_005D9190(Thing *t, s16 *turn);
void func_005D9380(Thing *t);
s8 func_005D9680(Thing *t);
s8 func_005D97A0(Thing *t);
void func_005D98C0(Thing *t);
void func_005D98E0(Thing *t, s8 how);
void func_005D9E80(Thing *t, s16 *to);
void func_005DA160(Thing *t, f32 drop, f32 up);
void func_005DA220(Thing *t);
void func_005DA290(Thing *t);

#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define BONE_Y(o)   FIELD(BONES(o)[2], f32, 0x34)
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
#define ANG(r)      ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
/* v turned the way t faces. */
#define FACING(t, v) func_00191590((f32 *)&(v), D_00239E18 * ((t)->rot[1] & 0xFFFF) / 65536.0f)
#define AHEAD(t, a) ((t)->unkBD8 < (a) && (t)->unkBD8 > -(a))
#define IN_FRONT(t, a) ((t)->unkBD8 > -(a) && (t)->unkBD8 < (a))
#define AWRY(t, a)  ((t)->unkBD8 > (a) || (t)->unkBD8 < -(a))

#define SHOWN(t)                                                                  \
    (t)->visible = 1;                                                             \
    (t)->color[3] = (t)->color[0] = (t)->color[1] = (t)->color[2] = 0xFF;

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

extern Vec3 D_006D7C60[12];     /* where at the mouth its drops come from, */
extern s16 D_006D7CF0[12];      /* and how they are turned */

Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

/* It drools now and then (*wait), by its kind: a zombie, a dog (2), or 0x16. */
#ifdef NON_MATCHING   /* first draft */
void func_005AD890(Thing *t, s8 *wait) {
    Obj250L *p;
    u16 n;
    s16 se;
    u8 bone;

    if (*wait >= 0) {
        --*wait;
        return;
    }
    switch (t->kind) {
    case 0:
        bone = 0x11;
        se = 0x10;
        n = rnd() & 3;
        break;
    case 2:
        bone = 0x12;
        se = 0x12;
        n = (rnd() & 3) + 4;
        break;
    case 0x16:
        bone = 0x18;
        se = 0xE;
        n = (rnd() & 3) + 8;
        break;
    default:
        return;
    }
    p = func_00620DB0(NULL, &D_006D7C60[n].x, 0xFFFE, 0x69, 0, 0x1A593, func_00547A50);
    if (p != NULL) {
        p->unk1 = 0;
        p->unk4 = n;
        p->unk12 = se;
        p->target = BONES(t)[bone];
        p->from = t;
        p->unk5 = bone;
        p->unk92 = D_006D7CF0[p->unk4];
    }
    *wait = RANDOM(85) + 5;
}
#endif

/* Each frame. */
void func_005D4430(Thing *t) {
    u8 hit;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC38 = t->unkC26;
    t->unkC94 &= ~GAME(0x100, 0x2100);
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && (hit = func_005D8920(t)) != 0) {
        if (hit == 1) {
            func_005D8780(t);
        }
        func_00576690(t, 2);
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DA8A0[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_005D8BD0(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_005D9380(t);
    func_006031B0(t);
    func_00577870(t, D_006DA968, WORK(t));
    func_00576690(t, t->unkC36);
}

/* Action 0: starts, as its set says. */
#ifndef VERSION_F2
void func_005D45C0(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC98[0];
    t->unk1D8 = D_0023AC9C[0];
    t->unkC70 = *D_0023ACA0[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 0x11;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    func_005D98C0(t);
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (t->unkC2B != 0) {
        ACT(t, 5, t->unkC2B - 1)
        t->visible = 0;
    } else if (D_0071A030[t->set].unk45 & 3) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        ACT(t, 1, 0)
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_005D8780(t);
    }
    t->unkC36 = 1;
    func_005D8E20(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];
extern void *F2_D_00249CB0[];
extern Vec4f *F2_D_00249CB8[];
extern void *F2_D_00249CBC[];
extern void *F2_D_00249CC0[];

void func_005D45C0(Thing *t) {
    f32 var_v0;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = *F2_D_00249CB0;
    t->unkC70.v[0] = FIELD(*F2_D_00249CC0, f32, 0);
    t->unkC70.v[1] = FIELD(*F2_D_00249CC0, f32, 4);
    t->unkC70.v[2] = FIELD(*F2_D_00249CC0, f32, 8);
    t->unkC70.v[3] = FIELD(*F2_D_00249CC0, f32, 0xC);
    if (t->kind == 0x41) {
        t->unk1D8 = *F2_D_00249CBC;
        if (D_00306590.unk1A == 0x28) {
            var_v0 = 63.0f;
            if (D_00306590.unk1C == 0x13) {
                goto block_6;
            }
        }
    } else {
        t->unk1D8 = *F2_D_00249CB8;
        if (D_00306590.unk1A == 0xF) {
            var_v0 = 64.0f;
            if (D_00306590.unk1C == 0xF) {
block_6:
                t->unkC70.v[3] = var_v0;
            }
        }
    }
    *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
    t->unk1AC.v[3] = t->unkC70.v[3];
    *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 0x11;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    func_005D98C0(t);
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 3) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_005D8780(t);
    }
    t->unkC36 = 1;
    func_005D8E20(t);
}
#endif

/* ---- 1: about ---- */

#ifndef VERSION_F2
void func_005D47B0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x11);
    if (t->act[1] >= 4 && t->act[1] < 0xD) {
        func_00604000(t, 0xFA);
    }
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DA8C0[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 4) {
        func_005AD890(t, (s8 *)&t->unkC37);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D47B0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x11);
    if ((t->act[1] >= 3) && (t->act[1] < 8)) {
        func_00604000(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *F2_D_00249CB0;
    }
    ((s16 (*)(Thing *)) D_006DA8C0[t->act[1]])(t);
    if ((t->act[1] >= 0) && (t->act[1] < 3)) {
        func_005AD890(t, (s8 *) &t->unkC37);
    }
}
#endif

/* (1, 0): stands (motion act[3]), until its time is up or it notices someone; 5: gets up first. */
#ifndef VERSION_F2
void func_005D4870(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, t->act[3], 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            if (--t->unkE <= 0) {
                func_005D7CB0(t);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005D7D60(t);
        }
        break;
    case 5:
        t->act[2]++;
        func_005D8D50(t, 0x10, 0.0f);
        break;
    case 6:
        if (ENDED(t, 1.0f)) {
            t->act[2] = 0;
        }
        break;
    }
    func_005D98E0(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005DDF60(Thing *arg0);
void F2_func_005DE040(Thing *arg0);

void func_005D4870(Thing *t) {
    u8 temp_v1;

    temp_v1 = t->act[2];
    switch (temp_v1) {
    case 0:
        t->act[2] = temp_v1 + 1;
        func_005D8D50(t, t->act[3], 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                F2_func_005DDF60(t);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            F2_func_005DE040(t);
        }
        break;
    case 0xA:
        t->act[2] = temp_v1 + 1;
        func_005D8D50(t, 0xE, 0.0f);
        break;
    case 0xB:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    func_005D98E0(t, 0);
}
#endif

/* (1, 1): walks about, turning once on its way (4) and from walls (3). */
void func_005D49A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D49A0(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 5, 0.0f);
        func_0055C4E0(t);
        if (t->unk520 != 5) {
            t->unk10 = t->unkE / 2;
            t->unkE += (s32)FIELD(t, f32, 0x1EC);
            t->unk10 += (s32)FIELD(t, f32, 0x1EC);
        } else {
            t->unk10 = t->unkE / 2;
        }
        break;
    case 1:
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        if (--t->unkE < 0 && t->layers[0].unk0 == 70.0f) {
            func_005D7CB0(t);
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005D7D60(t);
        } else if ((t->unk12 = func_005D8FF0(t, &turn)) > 0) {
            t->act[2] = 3;
            t->unk9A = turn;
        } else if (t->unkE == t->unk10) {
            t->act[2] = 4;
            t->unk12 = 180 / D_0023BF7C;
            if (t->unk10 & 1) {
                t->unk9A = D_0023BF7C * 0x50;
            } else {
                t->unk9A = D_0023BF7C * -0x50;
            }
        }
        break;
    case 3:
    case 4:
        if (--t->unk12 < 0) {
            t->act[2] = 1;
        } else {
            t->rot[1] += t->unk9A;
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
    if (t->act[2] == 3 || t->act[2] == 4) {
        if (t->unk9A > 0) {
            func_005D98E0(t, 2);
        } else if (t->unk9A < 0) {
            func_005D98E0(t, 3);
        } else {
            func_005D98E0(t, 0);
        }
    } else {
        func_005D98E0(t, 0);
    }
}
#endif

/* Motion m once, then what follows. */
#define DOG_ONCE(func, m, then) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005D8D50(t, m, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            then; \
        } \
        break; \
    } \
}

/* (1, 2): gets up, then (1, act[3]). */
DOG_ONCE(func_005D4C70, 0x12, func_005D8650(t, 1, t->act[3]))

/* (1, 3): has noticed someone. */
#ifndef VERSION_F2
void func_005D4D00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 4, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005D8060(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D4D00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 4, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005D8060(t);
        }
        break;
    }
}
#endif

/* (1, 4): trots to them. */
#ifndef VERSION_F2
void func_005D4D90(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 6, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005D8060(t);
        } else if ((u8)func_00579740(t, who->kind) == 0 && AHEAD(t, 0x2000) && t->unkBD4 < 300.0f) {
            func_005D8060(t);
        } else if (t->unkBD4 > 800.0f) {
            func_005D8060(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, 0x5B);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
    func_005D98E0(t, 1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0023BED8;
void func_0060E2D0(Thing *t, s32 a);

void func_005D4D90(Thing *t) {
    s16 temp_v0_2;

    u8 *temp_a1;

    temp_a1 = t->target;
    if (temp_a1 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_005D8D50(t, 6, 0.0f);
            func_0055C4E0(t);
            if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 3)) {
                func_0060E2D0(t, 0);
            } else {
                func_0060E2D0(t, 1);
            }
            break;
        case 1:
            t->unkE--;
            if (t->unkE < 0) {
                func_005D8060(t);
            } else if (!(func_00579740(t, FIELD(temp_a1, s8, 3)) & 0xFF) && (temp_v0_2 = t->unkBD8, ((temp_v0_2 < 0x2000) != 0)) && (temp_v0_2 >= -0x1FFF) && (t->unkBD4 < 200.0f)) {
                func_005D8060(t);
            } else if (!(t->unkBD4 <= 500.0f)) {
                func_005D8060(t);
            } else if (D_0023BED8 > 0) {
                t->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(t->pos, t->unkC44) - t->rot[1]))), 0x16C);
                func_0060E2D0(t, 1);
            } else {
                t->rot[1] += func_006034E0(t->unkBD8, 0x16C);
            }
            func_0055C030(t, *D_006F4DC0[t->unkBA1]);
            break;
        }
        func_005D98E0(t, 1);
    }
}
#endif

#define RUNS_ON(t) \
    t->act[2] = 1; \
    func_005D8D50(t, 8, 30.0f); \
    func_0055C4E0(t);

/* (1, 5): runs to them; when they are behind it turns while running (3), or stops and turns round (4); 5: along a
   wall. */
#ifndef VERSION_F2
void func_005D4F00(Thing *t) {
    DrawObjFull *who = t->target;
    s16 turn;
    s8 wall;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0xF || t->unk520 == 0xE) {
            t->rot[1] += -0x8000;
        }
        func_005D8D50(t, 8, 0.0f);
        func_0055C4E0(t);
        WORK(t)->stride = (u32)FIELD(t, f32, 0x1EC);
        t->unkC = 60 / D_0023BF7C;
        break;
    case 1:
        func_0055C030(t, D_006F4DC0[t->unkBA1][1]);
        if (--t->unkC > 0) {
            break;
        }
        if (--t->unkE < 0) {
            func_005D8060(t);
        } else if ((u8)func_00579740(t, who->kind) == 0 && AHEAD(t, 0x2000) && t->unkBD4 < 500.0f) {
            func_005D8060(t);
        } else if (AWRY(t, 0x4000) && t->unkBD4 > 300.0f) {
            if (AWRY(t, 0x6000)) {
                t->act[2] = 4;
                func_005DA290(t);
            } else {
                t->act[2] = 3;
                func_005DA220(t);
            }
        } else if ((wall = func_005D9190(t, &turn)) != 0) {
            if (wall == 2) {
                if (((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 0xFA) {
                    func_005D7CB0(t);
                } else {
                    t->act[2] = 5;
                    t->unk9A = turn;
                }
            } else if (AWRY(t, 0x6000)) {
                t->act[2] = 4;
                func_005DA290(t);
            } else if (AWRY(t, 0x4000)) {
                t->act[2] = 3;
                func_005DA220(t);
            }
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unkBDC);
        }
        break;
    case 3:
        t->rot[1] += t->unk9A;
        if (AHEAD(t, 0x1000)) {
            RUNS_ON(t)
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    case 4:
        if (ENDED(t, D_006F4DC0[t->unkBA1][1])) {
            t->act[2] = 1;
            t->rot[1] += -0x8000;
            t->unkC82 = 1;
            func_005D8D50(t, 8, 30.0f);
            func_0055C4E0(t);
        }
        break;
    case 5:
        t->rot[1] += t->unk9A;
        if (--t->unk12 < 0) {
            RUNS_ON(t)
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    }
    func_005D98E0(t, 1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_006F4DC4[];

void func_005D4F00(Thing *t) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f1;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s32 temp_v0;
    s32 var_v1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            if ((t->unk520 == 0xD) || (t->unk520 == 0xC)) {
                t->rot[1] -= 0x8000;
            }
            func_005D8D50(t, 7, 0.0f);
            func_0055C4E0(t);
            temp_f1 = FIELD(t, f32, 0x1EC);
            if (!(temp_f1 >= 2.1474836e9f)) {
                var_v1 = (s32)temp_f1;
            } else {
                var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
            }
            t->pushA.unk2[6] = (u8)var_v1;
            if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 4)) {
                func_0060E2D0(t, 0);
            } else {
                func_0060E2D0(t, 1);
            }
            break;
        case 1:
            func_0055C030(t, FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0));
            temp_v0 = func_00549860(t->pos, (const f32 *)((u8 *)temp_s0 + 0x38), 0x24FFFF, 0, sp3C);
            t->unkE--;
            if (((s16)(t->unkE)) < 0) {
                func_005D8060(t);
            } else if ((temp_v0 == 0) && (temp_v1_4 = t->unkBD8, ((temp_v1_4 < 0x2000) != 0)) && (temp_v1_4 >= -0x1FFF) && (t->unkBD4 < 300.0f)) {
                func_005D8060(t);
            } else if ((temp_v0 == 0) && (func_00191A70(t->pos[1] - FIELD(temp_s0, f32, 0x3C)) < 100.0f) && ((temp_v1_5 = t->unkBD8, ((temp_v1_5 < 0x4001) == 0)) || (temp_v1_5 < -0x4000)) && !(t->unkBD4 <= 300.0f)) {
                if ((temp_v1_5 >= 0x6001) || (temp_v1_5 < -0x6000)) {
                    t->act[2] = 4;
                    func_005DA290(t);
                } else {
                    t->act[2] = 3;
                    func_005DA220(t);
                }
            } else if (D_0023BED8 > 0) {
                t->rot[1] += func_006034E0((s16)((s16)((((s16)(func_00346C50(t->pos, t->unkC44))) - t->rot[1]))), t->unkBDC);
                func_0060E2D0(t, 1);
            } else {
                t->rot[1] += func_006034E0(t->unkBD8, t->unkBDC);
            }
            break;
        case 3:
            t->rot[1] += t->unk9A;
            if (t->unkBD8 < 0x2000) {
                if (t->unkBD8 >= -0x1FFF) {
                    t->act[2] = 1;
                    func_005D8D50(t, 7, (f32)(s8)t->pushA.unk2[6]);
                    func_0055C4E0(t);
                } else {
                    goto block_39;
                }
            } else {
block_39:
                func_0055C030(t, 1.0f);
            }
            break;
        case 4:
            if (((s8)(func_0055C030(t, FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0)))) > 0) {
                t->act[2] = 1;
                t->rot[1] -= 0x8000;
                t->unkC82 = 1;
                func_005D8D50(t, 7, (f32)(s8)t->pushA.unk2[6]);
                func_0055C4E0(t);
            }
            break;
        }
        func_005D98E0(t, 1);
    }
}
#endif

/* (1, 6): slows down, then (1, act[3]). */
void func_005D5390(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, GAME(0xD, 0xB), 0.0f);
        break;
    case 1:
        if (ENDED(t, D_006F4DC0[t->unkBA1][1])) {
            func_005D8650(t, 1, t->act[3]);
        }
        break;
    }
}

/* (1, 7): backs away. */
void func_005D5430(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 7, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005D8060(t);
        } else if (t->unkBD4 > 500.0f) {
            func_005D8060(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, 0x5B);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* (1, 8): jumps back. */
void func_005D5540(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 0xB, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005D8060(t);
        }
        break;
    }
}

/* (1, 9): circles them, act[3]: the other way round. */
void func_005D55D0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 6, 0.0f);
        func_0055C4E0(t);
        if (t->act[3] != 0) {
            t->unk9A = 0x4000;
        } else {
            t->unk9A = -0x4000;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005D8060(t);
        } else if (t->unkBD4 > 800.0f) {
            func_005D8060(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8 + t->unk9A, 0x5B);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
    func_005D98E0(t, 1);
}

/* (1, 10), (1, 11): stands and growls at them, or barks. */
#define DOG_GROWLS(func, m, over) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005D8D50(t, m, 0.0f); \
        func_0055C4E0(t); \
        break; \
    case 1: \
        if (func_0055C030(t, 1.0f) over) { \
            if (--t->unkE <= 0) { \
                func_005D8060(t); \
            } else if (AWRY(t, 0x4000)) { \
                func_005D8060(t); \
            } \
        } \
        break; \
    } \
    func_005D98E0(t, 1); \
}

DOG_GROWLS(func_005D5710, 2, > 0)
DOG_GROWLS(func_005D57F0, 3, == 2)

/* (1, 12): turns to them on the spot, then (1 or, with unkC, 2, act[3]). */
#ifndef VERSION_F2
void func_005D58D0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 0x13, 0.0f);
        t->unk9A = t->unkBD8 / 23 * D_0023BF7C;
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 34.0f)) {
            if (t->unkC != 0) {
                func_005D8650(t, 2, t->act[3]);
            } else {
                func_005D8650(t, 1, t->act[3]);
            }
        } else if (t->layers[0].unk0 > 6.0f && t->layers[0].unk0 < 30.0f) {
            t->rot[1] += t->unk9A;
        }
        break;
    }
    func_005D98E0(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D58D0(Thing *t) {
    f32 temp_f1;
    f32 temp_f1_2;
    s16 var_v0;

    u8 temp_v1;

    temp_v1 = t->act[2];
    switch (temp_v1) {
    case 0:
        t->act[2] = temp_v1 + 1;
        func_005D8D50(t, 0xF, 0.0f);
        t->unk9A = ((s16)t->unkBD8 / 23) * D_0023BF7C;
        break;
    case 1:
        func_0055C030(t, 1.0f);
        temp_f1 = t->layers[0].unk0;
        if (!(temp_f1 < 34.0f)) {
            func_005D8650(t, 1, t->act[3]);
        } else if (!(temp_f1 <= 6.0f) && (temp_f1 < 30.0f)) {
            var_v0 = t->rot[1] + t->unk9A;
block_17:
            t->rot[1] = var_v0;
        }
        break;
    case 0xA:
        t->act[2] = temp_v1 + 1;
        func_005D8D50(t, 0xF, 0.0f);
        t->unk9A = ((s16)t->unkBD8 / 23) * D_0023BF7C;
        break;
    case 0xB:
        func_0055C030(t, 1.0f);
        temp_f1_2 = t->layers[0].unk0;
        if (!(temp_f1_2 < 34.0f)) {
            func_005D8650(t, 2, t->act[3]);
        } else if (!(temp_f1_2 <= 6.0f) && (temp_f1_2 < 30.0f)) {
            var_v0 = t->rot[1] + t->unk9A;
            goto block_17;
        }
        break;
    }
    func_005D98E0(t, 0);
}
#endif

/* (1, 13), (1, 14) */
void func_005D5A00(Thing *t) {
}

void func_005D5A10(Thing *t) {
}

/* (1, 15): moved to where another console has it (t->pull). */
void func_005D5A20(Thing *t) {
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
            func_005D8D50(t, GAME(8, 7), 0.0f);
            func_0055C4E0(t);
        } else {
            func_005D8D50(t, 5, 0.0f);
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

/* ---- 2: at someone ---- */

void func_005D5BD0(Thing *t) {
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DA900[t->act[1]](t);
}

/* Off again from what it hit in its jump (its own height y; the motion drops 122). */
#define DOG_BOUNCES(t, floor) \
    { \
        f32 up = (f32)D_0023BF7C * ((122.0f - (t->pos[1] - floor)) / 36.0f); \
        WORK(t)->vel[1] = up; \
        if (up > 0.0f) { \
            WORK(t)->vel[1] = 0.0f; \
        } \
    }

/* (2, 0): jumps at them, and back off them (2) or off a wall (3); past them it lands (10). */
void func_005D5C20(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D5C20(Thing *t) {
    DrawObjFull *who = t->target;
    f32 floor;
    f32 y;
    Vec3 v;

    if (who == NULL) {
        return;
    }
    t->unk54A |= 8;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= 0xFE;
        func_005D8D50(t, 0x14, 0.0f);
        func_005A9960(t, 8, 1);
        break;
    case 1:
        y = BONE_Y(t);
        floor = t->unk170;
        if (ENDED(t, 1.0f)) {
            t->act[2] = 0xA;
        } else if (y - floor > 122.0f) {
            if ((s8)func_005780F0(t) != 0) {
                v = D_006DA978;
                t->act[2] = 2;
                HURT(t) |= 1;
                FACING(t, v);
                t->pos[0] = who->unk38[0] + v.x;
                t->pos[1] = y;
                t->pos[2] = who->unk38[2] + v.z;
                t->rot[1] += -0x8000;
                DOG_BOUNCES(t, floor)
                t->unkC82 = 1;
                t->unk54A |= 4;
                func_005D8D50(t, 0xC, 0.0f);
            } else if (func_005D8E90(t, 120.0f) != 0) {
                t->act[2] = 3;
                HURT(t) |= 1;
                t->rot[1] += -0x8000;
                t->pos[1] = y;
                DOG_BOUNCES(t, floor)
                t->unkC82 = 1;
                func_005D8D50(t, 0xC, 0.0f);
            }
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 2:
        t->unk54A |= 4;
        /* fall through */
    case 3:
        t->pos[1] += WORK(t)->vel[1];
        if (ENDED(t, 1.0f)) {
            t->act[2] = 4;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->unk170;
        func_005D8D50(t, 0x15, 0.0f);
        break;
    case 5:
        floor = t->unk170;
        if (ENDED(t, 1.0f)) {
            t->pos[1] = floor;
            func_005D8650(t, 1, 5);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 10:
        t->act[2]++;
        func_005D8D50(t, 0x15, 0.0f);
        break;
    case 11:
        floor = t->unk170;
        if (ENDED(t, 1.0f)) {
            t->pos[1] = floor;
            HURT(t) |= 1;
            func_005D8650(t, 1, 5);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    }
}
#endif

/* (2, 1): bites; when that takes them down it holds on. */
void func_005D6060(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 0x16, 0.0f);
        HURT(t) &= 0xFE;
        func_005A9960(t, 0x12, 1);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            HURT(t) |= 1;
        } else if (t->unkB1E == 1 && func_00579C10(t) != 0) {
            func_005D8650(t, 2, 2);
        }
        break;
    case 2:
        t->act[2]++;
        func_005D8D50(t, 0x17, 0.0f);
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            func_005D8060(t);
        }
        break;
    }
}

/* (2, 2): on them, until it has bitten enough or is thrown off (5: and hurt). */
#ifndef VERSION_F2
void func_005D61B0(Thing *t) {
    DrawObjFull *who = t->target;
    Vec3 v;

    if (who == NULL) {
        return;
    }
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->unk54A |= 1;
        if (who->unk54F != 0xB0) {
            func_005D8060(t);
            break;
        }
        t->act[2]++;
        func_005D8D50(t, 0x18, 0.0f);
        func_0055C4E0(t);
        t->unkE = 4;
        v = D_006DA988;
        if (who->unkB98 == 1) {
            v.z = -166.0f;
        } else if (who->unkB98 == 6) {
            v.z = -178.0f;
        }
        func_003405D0(FIELD(who, f32, 0xBC), &v.x, &v.x);
        FACING(t, v);
        t->pos[0] = who->unk38[0] + v.x;
        t->pos[2] = who->unk38[2] + v.z;
        break;
    case 1:
        t->unk54A |= 1;
        if (t->unkB1E == 5) {
            t->act[2] = 3;
            t->hp -= 500;
            func_005D8D50(t, 0x1B, 0.0f);
        } else if (t->unkB1E == 4 || who->unk54F != 0xB0) {
            t->act[2] = 3;
            t->unkC82 = 1;
            func_005D8D50(t, 0x19, 0.0f);
        } else if (func_0055C030(t, 1.0f) == 2 && --t->unkE <= 0) {
            t->act[2]++;
            FIELD(who, u8, 0xB1E) = 0x63;
        }
        break;
    case 2:
        t->act[2]++;
        t->unkC82 = 1;
        func_005D8D50(t, 0x19, 0.0f);
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            if (t->rot[0] != 0) {
                func_005D8650(t, 3, 5);
            } else {
                func_005D85E0(t);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A074[][0x60];
extern f32 F2_D_0024928C;
extern f32 F2_D_00249298;

void func_005D61B0(Thing *t) {
    Vec3 v;
    f32 var_v0;
    u8 temp_a4;
    u8 temp_v1;
    u8 temp_v1_2;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unk54A |= 4;
        t->unkC94 |= 0x2000;
        temp_a4 = t->act[2];
        switch (temp_a4) {
        case 0:
            t->unk54A |= 1;
            if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                func_005D8060(t);
                return;
            }
            t->act[2] += 1;
            t->unkC82 = 1;
            func_005D8D50(t, 0x14, 24.0f);
            func_0055C4E0(t);
            t->unkE = 4;
            FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006DA988, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)D_006DA988.z;
            temp_v1 = FIELD(temp_s0, u8, 0xBB0);
            if (temp_v1 == 1) {
                var_v0 = -166.0f;
                goto block_13;
            }
            if (temp_v1 == 6) {
                var_v0 = -178.0f;
block_13:
                v.z = var_v0;
            }
            v.z += F2_D_00249298;
            func_003405D0(FIELD(temp_s0, f32, 0xBC), &v.x, &v.x);
            func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)t->rot[1]) / 65536.0f);
            t->pos[0] = FIELD(temp_s0, f32, 0x38) + v.x;
            t->pos[2] = FIELD(temp_s0, f32, 0x40) + v.z;
            return;
        case 1:
            t->unk54A |= 1;
            temp_v1_2 = t->unkB1E;
            if (temp_v1_2 == 5) {
                t->act[2] = 3;
                t->hp -= 0x1F4;
                if (t->hp <= 0) {
                    t->hp = 1;
                }
                func_00576690(t, 8);
                func_005D8D50(t, 0x16, 0.0f);
                return;
            }
            if ((temp_v1_2 == 4) || (FIELD(temp_s0, u8, 0x54B) != 0xB0)) {
                t->act[2] = 3;
                t->unkC82 = 1;
                func_005D8D50(t, 0x15, 0.0f);
                return;
            }
            if ((s8)func_0055C030(t, 1.0f) == 2) {
                t->unkE--;
                if (t->unkE <= 0) {
                    t->act[2] = 2;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    return;
                }
            }
            break;
        case 2:
            t->act[2] = temp_a4 + 1;
            t->unkC82 = 1;
            func_005D8D50(t, 0x15, 0.0f);
            return;
        case 3:
            if ((s8)func_0055C030(t, 1.0f) > 0) {
                if ((t->hp <= 0) && (*D_0071A074[t->set] == 1)) {
                    func_005D8650(t, 4, 5);
                    return;
                }
                if (t->hp > 0) {
                    if (t->unk520 == 0x15) {
                        t->act[2] += 1;
                        return;
                    }
                    func_005D8650(t, 4, 1);
                    return;
                }
                func_005D8650(t, 4, 1);
                return;
            }
            break;
        case 4:
            t->act[2] = temp_a4 + 1;
            t->rot[0] = -t->rot[0];
            t->rot[1] -= 0x8000;
            func_005D8D50(t, 0x24, 102.0f);
            func_005D8650(t, 4, 2);
            break;
        }
    }
}
#endif

/* ---- 3: hit ---- */

void func_005D6470(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DA910[t->act[1]](t);
}

/* On a slope it slides down first. */
#define DOG_LIES(t) \
    if (t->rot[0] != 0) { \
        func_005D8650(t, 3, 5); \
    } else { \
        func_005D85E0(t); \
    }

/* (3, 0): flinches. */
DOG_ONCE(func_005D64E0, t->act[3] + 0x1C, func_005D8550(t))

/* (3, 1): thrown over, facing who did it. */
#ifndef VERSION_F2
void func_005D6570(Thing *t) {
    DrawObjFull *by = t->unk11C;

    if (by == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 0x1F, 0.0f);
        t->rot[1] = func_00579590(t, by->kind);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            DOG_LIES(t)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D6570(Thing *t) {
    DrawObjFull *temp_s0;

    temp_s0 = t->unk11C;
    if (temp_s0 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_005D8D50(t, 0x1A, 0.0f);
            t->rot[1] = func_00579590(t, (s8)temp_s0->kind);
            return;
        case 1:
            if ((s8)func_0055C030(t, 1.0f) > 0) {
                func_005D85E0(t);
            }
            break;
        }
    }
}
#endif

/* (3, 2) */
DOG_ONCE(func_005D6640, 0x20, func_005D8550(t))

/* (3, 3): while running. */
DOG_ONCE(func_005D66C0, 0x21, DOG_LIES(t))

/* (3, 4): out of its jump: falls, away from who hit it. */
void func_005D6770(Thing *t) {
    DrawObjFull *by = t->unk11C;
    Vec3 v;
    f32 d;

    if (by == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->rot[1] = func_00579590(t, by->kind);
        t->pos[1] = BONE_Y(t);
        func_005D8D50(t, 0x22, 0.0f);
        func_00340410(&v.x, t->pos, by->unk38);
        v.y = 0.0f;
        d = func_00191690(&v.x);
        if (d != 0.0f) {
            func_003405D0(10.0f / d, &v.x, &v.x);
        } else {
            v.z = 0.0f;
            v.x = 0.0f;
        }
        *(Vec3 *)WORK(t)->vel = v;
        d = t->pos[1] - t->unk170;
        if (d == 0.0f) {
            d = D_00239E14;
        }
        func_005DA160(t, d, 0.0f);
        if (t->unkE <= 0) {
            t->act[2]++;
            func_005D8D50(t, 0x23, 0.0f);
        }
        break;
    case 1:
        t->unkBA5 = 1;
        WORK(t)->vel[1] -= t->unkD0;
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        if (ENDED(t, 18.0f / (f32)t->unkE)) {
            t->act[2]++;
            func_005D8D50(t, 0x23, 0.0f);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            t->pos[1] = t->unk170;
            DOG_LIES(t)
        }
        break;
    }
}

/* (3, 5): slides down the slope it lies on. */
void func_005D69C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (func_005D97A0(t) == 0) {
            func_005D85E0(t);
            break;
        }
        if (t->unk520 == 0x23) {
            t->rot[1] += 0x4000;
        }
        func_005D8D50(t, 0x24, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        t->unkBA5 = 1;
        func_005E5AF0(t, t->pos, 0xFF);
        t->pos[1] = t->unk170;
        if (func_0055C030(t, 1.0f) == 1 && (func_005D9680(t) == 0 || func_005D8E90(t, 60.0f) != 0)) {
            t->act[2]++;
            t->unkC82 = 1;
            func_005D8D50(t, 0x25, 0.0f);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            func_005D85E0(t);
        }
        break;
    }
}

/* ---- 4: down ---- */

void func_005D6B30(Thing *t) {
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DA930[t->act[1]](t);
}

/* (4, 0): hit while it lies. */
void func_005D6B80(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, GAME(0x26, 0x22), 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005D85E0(t);
        }
        break;
    }
}

#define TWITCHES_IN(t, n) \
    t->unk12 = (RANDOM(n) + ((n) == 30 ? 30 : 60)) / D_0023BF7C;

/* (4, 1): lies, twitching now and then: 1 for unkE frames, 2 (dead) until its place is needed. */
void func_005D6C20(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x1F) {
            t->rot[1] += -0x4000;
        } else if (t->unk520 == 0x23) {
            t->rot[1] += 0x16C1;
        } else if (t->unk520 == 0x25) {
            t->rot[1] += -0x24F9;
        } else if (t->unk520 == 0x19 || t->unk520 == 0x1B) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        func_005D8D50(t, 0x2B, 102.0f);
        func_006050D0(t);
        if (t->unkE < 0) {
            func_00577BC0(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        TWITCHES_IN(t, 30)
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005D8650(t, 4, 2);
        } else if (--t->unk12 < 0) {
            t->act[2] = 3;
            func_005D8D50(t, 0x27, 0.0f);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        if (--t->unk12 < 0) {
            t->act[2] = 4;
            func_005D8D50(t, 0x27, 0.0f);
        }
        if (D_00386310[t->set] == 0xFF) {
            func_005D8650(t, 4, 2);
        }
        func_0055C030(t, 0.0f);
        break;
    case 3:
    case 4:
        t->unkE--;
        if (ENDED(t, 1.0f)) {
            t->act[2] -= 2;
            TWITCHES_IN(t, 120)
            func_005D8D50(t, 0x2B, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        func_005D8D50(t, 0x2B, 102.0f);
        TWITCHES_IN(t, 120)
        break;
    }
}

/* (4, 2): gets up. */
void func_005D6F30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005D8D50(t, 0x28, 0.0f);
        D_00386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            if (AWRY(t, 0x1555)) {
                t->unk12 = 0;
                func_005D8650(t, 1, 0xC);
                t->act[3] = 0xA;
            } else {
                func_005D8650(t, 1, 0xA);
            }
        }
        break;
    }
}

/* (4, 3), (4, 4): hit on its feet too hard. */
#define DOG_DROPS(func, m) \
void func(Thing *t) { \
    t->unk54A |= 4; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005D8D50(t, m, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_005D85E0(t); \
        } \
        break; \
    } \
}

DOG_DROPS(func_005D7040, 0x29)
DOG_DROPS(func_005D70D0, 0x2A)

/* (4, 5): fades away; another comes later (5, 5). */
#ifndef VERSION_F2
void func_005D7160(Thing *t) {
    s32 n;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = t->unkC = 60 / D_0023BF7C;
        t->hp = 0;
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_005D8650(t, 5, 5);
            KEPT_AS(t, 6)
        } else {
            n = t->unkE * 0xFF / t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = n;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05A[];

void func_005D7160(Thing *t) {
    s32 temp_lo;

    s32 temp_lo_2;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        temp_lo = 0x3C / (s32)D_0023BF7C;
        t->unkC = (s16)temp_lo;
        t->unkE = (s16)temp_lo;
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_005D8650(t, 5, 4);
            t->unkC2B = 5;
            FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 5;
            func_00576690(t, 0x32);
        } else {
            temp_lo_2 = (s32)(t->unkE * 0xFF) / (s16)t->unkC;
            t->color[2] = (u8)temp_lo_2;
            t->color[1] = (u8)temp_lo_2;
            t->color[0] = (u8)temp_lo_2;
            t->color[3] = (u8)temp_lo_2;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}
#endif

/* ---- 5: not there yet, or no more ---- */

void func_005D7290(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
    }
    D_006DA950[t->act[1]](t);
}

#define SENT_FOR(t) (D_0048BF60.unk1D == func_001AF440(t->scenario) && D_0071A030[t->set].unk2E != 0)

/* (5, 0): until its set's unk2E says so (whoever runs the room tells the others). */
void func_005D72E0(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (SENT_FOR(t)) {
            KEPT_AS(t, 2)
            func_005D8650(t, 5, 1);
        }
        break;
    }
}

/* (5, 1): runs in, for unkBAC[0] seconds. */
void func_005D73D0(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005D8D50(t, GAME(8, 7), 0.0f);
        func_0055C4E0(t);
        t->unkE = t->unkBAC[0] * 60 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            KEPT_AS(t, 0)
            func_005D8060(t);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][1]);
        break;
    }
}

/* (5, 2): the same, and its set's unk41 seconds more: then it jumps in. */
void func_005D74E0(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (SENT_FOR(t)) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        if (--t->unkE < 0) {
            KEPT_AS(t, 4)
            func_005D8650(t, 5, 3);
        }
        break;
    }
}

/* (5, 3): jumps in (through a window: flag unkBAC[5]), as far as unkBAC[6] says. */
void func_005D7640(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D7640(Thing *t) {
    Vec4f far;
    f32 floor;
    f32 d;

    t->unk54A |= 0xD;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005D8D50(t, 0x14, 18.0f);
        if (!BIT(D_0048AD90, t->unkBAC[5])) {
            func_005403E0(t->unkBAC[5], 1);
        }
        far = D_006DA9A0;
        t->unkC40 = far.v[t->unkBAC[6] & 3] / 400.0f;
        WORK(t)->vel[1] = 0.0f;
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        func_005D8D50(t, 0x15, 0.0f);
        if (FIELD(t, u8, 0x174) != 0xFF) {
            d = t->pos[1] - t->unk170;
            if (d == 0.0f) {
                d = D_00239E14;
            }
            func_005DA160(t, d, 0.0f);
        } else {
            t->unkD0 = D_0023BF7C;
            t->unkE = 14;
        }
        if (t->unkE < 14) {
            t->unkE = 14;
        }
        break;
    case 3:
        floor = t->unk170;
        d = WORK(t)->vel[1] - t->unkD0;
        WORK(t)->vel[1] = d;
        t->pos[1] += d;
        if (ENDED(t, 14.0f / (f32)t->unkE)) {
            t->pos[1] = floor;
            func_005D8650(t, 1, 5);
            KEPT_AS(t, 0)
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    }
}
#endif

/* (5, 4): in sight, sitting or lying (motions 0x14, 0x15 in turn), until it is sent for. */
void func_005D78D0(Thing *t) {
    f32 start;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 2;
        t->visible = 1;
        func_005D8D50(t, 0x14, 0.0f);
        func_0055C4E0(t);
        t->unk12 = rnd() & 3;
        t->act[3] = 0;
        break;
    case 1:
        t->act[2]++;
        t->act[3] ^= 1;
        if (t->act[3] != 0) {
            start = 0.0f;
            t->unkE = 1;
        } else {
            start = 30.0f;
            t->unkE = rnd() & 3;
        }
        func_005D8D50(t, t->act[3] + 0x14, start);
        func_0055C4E0(t);
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 2 && --t->unkE <= 0) {
            t->act[2]--;
        }
        if (D_0048BF60.unk1D == func_001AF440(t->scenario) && t->act[3] == 0
            && D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            func_005D8D50(t, 0x12, 0.0f);
        }
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            KEPT_AS(t, 0)
            func_005D8650(t, 1, 0);
        }
        break;
    }
}

/* (5, 5): gone, until another is wanted: from a place of the room's. */
void func_005D7B10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D7B10(Thing *t) {
    s32 *p;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        func_00577BC0(t);
        break;
    case 1:
        if (D_00386310[t->set] != 0xFF) {
            break;
        }
        p = (s32 *)func_00602EA0(t->scenario, t->padB99[0], t->unkBAC[9]);
        if (p != NULL) {
            t->pos[0] = p[1];
            t->pos[1] = p[2];
            t->pos[2] = p[3];
            t->rot[1] = ((u16 *)p)[1];
            func_005D8650(t, 5, 3);
        } else {
            func_005D8650(t, 1, 0);
        }
        if (t->act[0] == 5) {
            t->unkC2B = t->act[1] + 1;
            D_0071A030[t->set].unk2A = t->unkC2B;
        } else {
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
        }
        func_00576690(t, 0x32);
        break;
    }
}
#endif

/* ---- what next ---- */

/* Nobody about: stands or walks. */
void func_005D7CB0(Thing *t) {
    ACT_WAS(t)
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if ((u32)RANDOM(10) < 7) {
        t->unkBA0 = 0;
        if (t->act[1] == 1) {
            t->act[2] = 5;
        }
    } else {
        t->unkBA0 = 1;
    }
    t->act[1] = t->unkBA0;
    func_005D8780(t);
    t->unkC36 = 1;
}

/* It has noticed someone (from lying it gets up first). */
void func_005D7D60(Thing *t) {
    ACT_WAS(t)
    ACT(t, 1, 3)
    if (t->unk520 == 0x11) {
        t->act[1] = 2;
        t->act[3] = 3;
    }
    func_005D8780(t);
    t->unkC36 = 1;
}

#define FACES_BACK(a) ((s16)(a) < 0x4000 && (s16)(a) > -0x4000)

/* In reach: jumps (500, from 300 on) or bites (200, from the front), else nearer or round them. */
void func_005D7DD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005D7DD0(Thing *t) {
    s32 r;
    s16 side;
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    if (who->unkBA0 & GAME(0x2000000, 0x8000)) {
        t->act[0] = 1;
        if (rnd() & 1) {
            t->act[1] = 0xA;
        } else {
            t->act[1] = 0xB;
        }
        return;
    }
    side = (u16)func_005796E0(t, who->kind) - who->unk92;
    if (!(t->unkBD4 < 300.0f) && func_005765B0(t, who, 0x1554, 500.0f, 0x11) != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        return;
    }
    if (func_005765B0(t, who, 0x2AA8, 200.0f, 0x11) != 0) {
        t->act[0] = 2;
        if (func_00579C60(t) == 0) {
            t->act[1] = 0;
            return;
        }
        if (t->rot[0] == 0 && FACES_BACK(side)) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
        return;
    }
    t->act[0] = 1;
    if (who->unk54F == 3) {
        t->act[1] = 5;
    } else if (t->unkBD4 > 800.0f) {
        if ((rnd() & 0xF) < 6) {
            t->act[1] = 4;
        } else {
            t->act[1] = 5;
        }
    } else if (t->unkBD4 > 500.0f) {
        t->act[1] = 4;
    } else {
        r = rnd() & 7;
        if (r < 2) {
            t->act[1] = 0xC;
            t->unk12 = 1;
            if (func_00579C60(t) == 0) {
                t->act[1] = 0;
            } else if (t->unkBD4 < 300.0f && FACES_BACK(side)) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
        } else {
            if (r < 5) {
                t->act[1] = 0xA;
            } else {
                t->act[1] = 0xB;
            }
        }
    }
}
#endif

/* Someone is about: what to do, by how it is minded (func_00575E40): 1 to them, 2 away or round them, 3 near them,
   4 at them. */
#ifndef VERSION_F2
void func_005D8060(Thing *t) {
    s32 how;
    DrawObjFull *who = t->target;
    s16 side;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 0xFA && t->act[1] != 5) {
        func_005D7CB0(t);
        return;
    }
    how = (s8)func_00575E40(t, 0x2AA8, 0x11, 500.0f);
    switch (how) {
    case 1:
        t->act[0] = 1;
        if (who->unk54F == 3) {
            t->act[1] = 5;
        } else if (t->unkBD4 > 800.0f) {
            if ((rnd() & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else {
            t->act[1] = 4;
        }
        break;
    case 2:
        t->act[0] = 1;
        if (rnd() & 1) {
            t->act[1] = 7;
        } else {
            t->act[1] = 8;
        }
        break;
    case 3:
        if (!(who->unkBA0 & GAME(0x2000000, 0x8000))) {
            side = (u16)func_005796E0(t, who->kind) - who->unk92;
            if (t->unkBD4 < 200.0f && func_00191A70(who->unk38[1] - t->pos[1]) < 20.0f
                && !(who->unkBA0 & GAME(0x800000, 0x2000)) && func_00579C60(t) != 0 && IN_FRONT(t, 0x4000) && (side > -0x4000 && side < 0x4000)) {
                t->act[0] = 2;
                t->act[1] = 1;
            } else if (t->unkBD4 < 500.0f && IN_FRONT(t, 0x3000)) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 1;
                if (rnd() & 1) {
                    t->act[1] = 0xA;
                } else {
                    t->act[1] = 0xB;
                }
            }
        } else {
            t->act[0] = 1;
            if (rnd() & 1) {
                t->act[1] = 0xA;
            } else {
                t->act[1] = 0xB;
            }
        }
        break;
    case 4:
        func_005D7DD0(t);
        break;
    default:
        if (t->unkC27 == 0) {
            func_005D7DD0(t);
        } else {
            t->act[0] = 1;
            if (rnd() & 1) {
                t->act[1] = 0xA;
            } else {
                t->act[1] = 0xB;
            }
        }
        break;
    }
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 9 && ((s8)how == 3 || (s8)how == 4) && t->act[1] != 9 && t->act[1] != 8) {
        if (AWRY(t, 0x1555)) {
            if (t->act[0] == 2) {
                t->unk12 = 1;
            } else {
                t->unk12 = 0;
            }
            t->act[3] = t->act[1];
            t->act[0] = 1;
            t->act[1] = 0xC;
        }
    } else if (t->unkBE8[0] == 1 && t->unkBE8[1] == 5 && t->act[0] == 1 && t->act[1] != 5) {
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 6;
    } else if (((s8)how == 3 || (s8)how == 4) && t->act[1] != 9 && t->act[1] != 8 && AWRY(t, 0x1000)) {
        if (t->act[0] == 2) {
            t->unk12 = 1;
        } else {
            t->unk12 = 0;
        }
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 0xC;
    }
    func_005D8780(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005DE0C0(Thing *arg0);

void func_005D8060(Thing *t) {
    s16 temp_v0;
    s16 temp_v0_3;
    u8 temp_a0;

    u8 var_v0;

    if ((t->target == NULL) || (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA)) {
        F2_func_005DDF60(t);
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBE8[0] == 2) {
        if ((t->unkBD4 < 200.0f) && (temp_v0 = t->unkBD8, ((temp_v0 < 0x2000) != 0)) && (temp_v0 >= -0x1FFF)) {
            t->act[0] = 1;
            t->act[1] = 6;
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
        } else {
            goto block_9;
        }
    } else {
block_9:
        F2_func_005DE0C0(t);
        if ((t->unkBE8[0] == 1) && (t->unkBE8[1] == 4) && (t->act[0] == 1)) {
            if (t->act[1] != 4) {
                t->act[3] = t->act[1];
                var_v0 = 5;
                t->act[0] = 1;
                goto block_22;
            }
        }
        temp_a0 = t->act[0];
        if (((temp_a0 != 1) || (t->act[1] != 7)) && ((temp_v0_3 = t->unkBD8, ((temp_v0_3 < 0x2001) == 0)) || (temp_v0_3 < -0x2000))) {
            if (temp_a0 == 2) {
                t->act[2] = 0xA;
            } else {
                t->act[2] = 0;
            }
            var_v0 = 7;
            t->act[3] = t->act[1];
            t->act[0] = 1;
block_22:
            t->act[1] = var_v0;
        }
    }
    func_005D8780(t);
    t->unkC36 = 1;
}
#endif

/* After a hit: down when that was enough. */
#ifndef VERSION_F2
void func_005D8550(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            func_005D8650(t, 3, 3);
        } else if (t->act[1] == 0) {
            func_005D8650(t, 4, 3);
        }
    } else {
        func_005D8650(t, 1, 5);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D8550(Thing *t) {
    if ((t->hp <= 0) || (t->unkC2E >= 0x3E8)) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            func_005D8650(t, 3, 3);
            return;
        }
        func_005D8650(t, 4, 3);
        return;
    }
    if (!(t->unkBD4 <= 300.0f)) {
        func_005D8650(t, 1, 4);
        return;
    }
    func_005D8060(t);
}
#endif

/* Down: stays there, or (dead, its set's unk44) goes. */
void func_005D85E0(Thing *t) {
    if (t->hp <= 0 && D_0071A030[t->set].unk44 == 1) {
        func_005D8650(t, 4, 5);
    } else {
        func_005D8650(t, 4, 1);
    }
}

/* Action act, kind. */
void func_005D8650(Thing *t, u8 act, u8 kind) {
    ACT_WAS(t)
    ACT(t, act, kind)
    func_005D8780(t);
    t->unkC36 = 1;
}

/* What its act[3] says: which motion, or way round. */
#ifndef VERSION_F2
void func_005D86A0(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = rnd() & 1;
            break;
        case 9:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 0xD:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = RANDOM(3);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D86A0(Thing *t) {
    s32 var_v1;

    u8 temp_a1;

    temp_a1 = t->act[0];
    if (temp_a1 == 1) {
        if (t->act[1] == 0) {
            var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
            goto block_7;
        }
        goto block_4;
    }
block_4:
    if ((temp_a1 == 3) && (t->act[1] == 0)) {
        var_v1 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
block_7:
        t->act[3] = (u8)var_v1;
    }
}
#endif

/* ... and how long it takes. */
#ifndef VERSION_F2
void func_005D8780(Thing *t) {
    t->unkC = t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 7:
        case 9:
            t->unkE = (RANDOM(180) + 120) / D_0023BF7C;
            break;
        case 0xC:
            t->unkE = (RANDOM(180) + 120) / D_0023BF7C;
            t->unkC = t->unk12;
            break;
        case 4:
        case 5:
            t->unkE = (RANDOM(480) + 120) / D_0023BF7C;
            break;
        case 0:
        case 0xA:
        case 0xB:
            t->unkE = RANDOM(3) + 1;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (t->hp > 0) {
                t->unkE = func_00603260(t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    func_005D86A0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D8780(Thing *t) {
    s32 var_v0;

    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
        case 6:
            var_v0 = (func_001ADEF0(1) & 0xFFFF & 1) + 1;
            t->unkE = (s16)var_v0;
            break;
        case 1:
            var_v0 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C;
            t->unkE = (s16)var_v0;
            break;
        case 3:
        case 4:
            var_v0 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 480) + 0x78) / (s32)D_0023BF7C;
            t->unkE = (s16)var_v0;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            t->unkE = (s16)((t->hp > 0) ? func_00603260(t, t->unkC2A) : -1);
            break;
        }
        break;
    }
    func_005D86A0(t);
}
#endif

/* It was hit: 1 it goes on with another action, 2 only pushed, 0 neither. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
u8 func_005D8920(Thing *t) {
    DrawObjFull *by = func_00605D80(t);
    DrawObjFull *held;
    s8 r;

    t->unk11C = by;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        FIELD(by, u8, 0xB1E) = 6;
    }
    D_006F74F0[FIELD(t, u8, 0x141)](t, 2);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(by);
    }
    r = func_0060F0C0(t, by, 1000);
    if (r == 1) {
        D_0071A030[t->set].unk45 = 1;
    } else if (r == 2) {
        D_0071A030[t->set].unk45 = 2;
    }
    ACT_WAS(t)
    if (t->act[0] == 2) {
        HURT(t) |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                held = FIELD(t, DrawObjFull *, 0xB24);
                if (held != NULL) {
                    FIELD(held, u8, 0xB1E) = 6;
                }
                func_00635610(t);
                return 0;
            }
            func_005777B0(D_0023AB10, WORK(t));
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = 3;
            t->act[1] = 4;
        } else {
            t->act[0] = 3;
            t->act[1] = 1;
        }
    } else if (t->act[0] == 3) {
        if (r != 0) {
            t->act[0] = 3;
            t->act[1] = 1;
        } else {
            func_005777B0(D_0023AB10, WORK(t));
            return 2;
        }
    } else if (t->act[0] == 4) {
        if (r == 1 && (t->act[1] == 2 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else if (t->act[1] == 1 && r == 1) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            t->act[1] = 4;
        }
    } else if (t->act[0] == 1 && t->act[1] == 5) {
        t->act[0] = 3;
        t->act[1] = 3;
    } else if (FIELD(t, u8, 0x140) == 0) {
        t->act[0] = 3;
        t->act[1] = 0;
    } else {
        t->act[0] = 3;
        t->act[1] = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00577CA0(Thing *t, u8 motion);

u8 func_005D8920(Thing *t) {
    DrawObjFull *temp_v0;
    s64 temp_s0;

    u8 var_v0;

    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    D_006F74F0[t->pad140[1]](t, 2);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    temp_s0 = (s8)(func_0060F0C0(t, temp_v0, 0x3E8));
    if (temp_s0 == 1) {
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
    }
    if (temp_s0 != 0) {
        t->pad140[0] = 2;
    }
    if (temp_s0 == 1) {
        func_00577CA0(t, 1);
    }
    var_v0 = 2;
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    switch (t->act[0]) {
    case 2:
        t->parts[0x21] |= 1;
        switch (t->act[1]) {
        case 2:
            if (t->act[2] < 2) {
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, s8, 0xB36) = 6;
                }
                func_00635610(t);
                return 0;
            }
            func_005777B0(D_0023AB10, &t->padCD0[8]);
            return 2;
        case 3:
            if (t->unk520 == 0x26) {
            case 0:
                var_v0 = 4;
                t->act[0] = 3;
            } else {
            default:
                var_v0 = 1;
                t->act[0] = 3;
            }
block_41:
            t->act[1] = var_v0;
            t->act[2] = 0;
            t->act[3] = 0;
            return 1;
        }
        break;
    case 3:
        if (temp_s0 != 0) {
            t->act[0] = 3;
            var_v0 = 1;
            goto block_41;
        }
        func_005777B0(D_0023AB10, &t->padCD0[8]);
        return 2;
    case 4:
        t->act[0] = 4;
        if (t->act[1] == 3) {
            return 2;
        }
        if (temp_s0 == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    case 1:
        if (t->act[1] == 4) {
            t->act[0] = 3;
            if (temp_s0 != 0 || t->pad140[0] != 0) {
                var_v0 = 3;
            }
            goto block_41;
        }
    default:
        t->act[0] = 3;
        var_v0 = 1;
        if (t->pad140[0] == 0) {
            t->act[1] = 0;
        } else {
            goto block_41;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
}
#endif
#endif

/* Moves it by its motion, turned as it is (sliding only by its heading) and stretched (jumping in: as far as that
   is). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005D8BD0(Thing *t) {
    f32 m[16];
    f32 s[16];

    func_0018F7C0(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (t->act[0] == 5 && t->act[1] == 3) {
        func_0018F830(t->unkC40, 1.0f, t->unkC40, s);
        func_00190DB0(m, s);
    } else if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190DB0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(t->unkC0, &FIELD(t, f32, 0x4E4), m);
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    vec_add(t->pos, &t->unkC0[0]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D8BD0(Thing *t) {
    u8 frame[0xA0];


    func_0018F7C0((f32 *)(frame + 0x60));
    if ((t->act[0] == 2) && (t->act[2] != 0) && ((t->act[1] == 0) || (t->unk520 == 0x26))) {
        func_00340310(0, t->rot[1], t->rot[2], (f32 *)(frame + 0x60));
        if ((t->rot[0] != 0) && (t->unk174 != 0xFF)) {
            if (t->unkC40 != t->unk170) {
                t->pos[1] += t->unk170 - t->unkC40;
                t->unkC40 = t->unk170;
            }
        }
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x60));
    }
    if ((t->act[0] == 5) && (t->act[1] == 3)) {
        func_0018F830(t->unkC40, 1.0f, t->unkC40, (f32 *)(frame + 0x20));
        func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
    } else if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], (f32 *)(frame + 0x20));
        func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
    }
    t->unk54A &= 0xFFF7;
    func_001913A0(t->unkC0, (f32 *) &t->pad264[0x280], (const f32 *)(frame + 0x60));
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    t->pos[0] += t->unkC0[0];
    t->pos[1] += t->unkC0[1];
    t->pos[2] += t->unkC0[2];
}
#endif
#endif

/* Starts motion at frame start, blended from the ones it can be. */
#ifndef VERSION_F2
void func_005D8D50(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (t->act[0] == 1 && t->unk520 != 0x1F && t->unk520 != 0xF && t->unk520 != 0xE) {
            blend = 10.0f;
        } else if (t->act[0] == 3 && motion == 0x24 && t->unk520 == 0x1F) {
            blend = 10.0f;
        } else if (t->unk520 == 0x14 && motion == 0x15) {
            blend = 0.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0055C520(DrawObjFull *o);

void func_005D8D50(Thing *t, s32 motion, f32 start) {
    f32 var_f13;

    s16 temp_a1;

    var_f13 = 0.0f;
    temp_a1 = t->unk520;
    if (temp_a1 != motion) {
        if (t->act[0] == 1) {
            if ((temp_a1 != 0x1A) && (temp_a1 != 0xD) && (temp_a1 != 0xC)) {
                var_f13 = 10.0f;
            } else {
                goto block_7;
            }
        } else {
block_7:
            if ((temp_a1 == 0x10) && (motion == 0x11)) {
                var_f13 = 0.0f;
            } else if (motion == 0x25) {
                var_f13 = 10.0f;
            } else if (motion == 0x14) {
                func_0055C520((DrawObjFull *)t);
                var_f13 = 10.0f;
            } else if ((temp_a1 == 0x25) || (motion == 0x26)) {
                func_0055C520((DrawObjFull *)t);
                var_f13 = 10.0f;
            }
        }
        func_00578150(t, (s16)((s16)(motion)), start, var_f13);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif

/* Its first motion. */
void func_005D8E20(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, GAME(0x2B, 0x24), 102.0f, 0.0f);
    } else {
        func_00578150(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        func_0055C4E0(t);
    }
}

/* Whether something is in its way within d. */
s32 func_005D8E90(Thing *t, f32 d) {
    f32 v[4];
    f32 to[3];
    s32 which;
    f32 len;

    if (d == 0.0f) {
        return 0;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && t->act[2] == 5) {
        v[0] = WORK(t)->vel[0];
        v[1] = 0.0f;
        v[2] = WORK(t)->vel[2];
    } else if (t->act[0] == 3 && t->act[1] == 5 && t->act[2] == 1) {
        v[0] = t->unkC0[0];
        v[1] = 0.0f;
        v[2] = t->unkC0[2];
    } else {
        *(Vec3 *)v = *(Vec3 *)t->unkC0;
    }
    len = func_00191690(v);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(d / len, v, v);
    func_003404F0(to, v, t->pos);
    return func_00549860(t->pos, to, 0x20FFFF, 0, &which) != 0;
}

/* A wall 120 ahead: how many frames it takes to turn along it (0: none), and *turn a frame. */
#ifdef NON_MATCHING   /* first draft */
s16 func_005D8FF0(Thing *t, s16 *turn) {
    s32 kind;
    f32 hit[3];
    f32 normal[4];
    f32 to[4];
    f32 v[4];
    f32 o[3] = { 0 };
    f32 len;
    s16 n = 0;
    s16 d;
    s16 step;

    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(120.0f / len, v, t->unkC0);
    func_003404F0(to, v, t->pos);
    if (func_005494C0(t->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        d = func_00346C50(normal, o);
        d = func_00346C50(t->pos, hit) - d;
        step = D_0023BF7C * 0x50;
        if (d < 0) {
            *turn = -step;
            n = (d + 0x4000) / step + 10;
        } else {
            *turn = step;
            n = (0x4000 - d) / step + 10;
        }
    }
    return n;
}
#endif

/* The same running (150 ahead): 2 when it turns along it (unk12 frames), 1 when they are behind it, 0 no wall. */
#ifdef NON_MATCHING   /* first draft */
s8 func_005D9190(Thing *t, s16 *turn) {
    s32 kind;
    f32 hit[3];
    f32 normal[4];
    f32 to[4];
    f32 v[4];
    f32 o[3] = { 0 };
    f32 len;
    s16 d;
    s16 step;

    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(150.0f / len, v, t->unkC0);
    func_003404F0(to, v, t->pos);
    if (func_005494C0(t->pos, to, hit, normal, 0x20FFFF, 0, &kind) == 0) {
        return 0;
    }
    if (!AHEAD(t, 0x4000)) {
        return 1;
    }
    d = func_00346C50(normal, o);
    d = func_00346C50(t->pos, hit) - d;
    step = D_0023BF7C * 0x139;
    if (d < 0) {
        func_005D8D50(t, 0xA, 0.0f);
        t->unk12 = (d + 0x4000) / step + 10;
        *turn = -step;
    } else {
        func_005D8D50(t, 9, 0.0f);
        t->unk12 = (0x4000 - d) / step + 10;
        *turn = step;
    }
    func_0055C4E0(t);
    return 2;
}
#endif

/* Its body follows the slope (or stairs, floor kind 1) it is on. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005D9380(Thing *t) {
    Vec3 v = D_006DA9B0;
    Vec3 at;
    Vec3 low;
    Vec3 to;
    Vec3 from;
    u8 here;
    u8 there;
    f32 y;
    f32 d;
    f32 a;

    if (t->unkBA5 == 1 && t->act[0] != 2) {
        return;
    }
    if (func_00191690(t->unkC0) <= 0.0f) {
        return;
    }
    y = func_005E5B40(t->pos, &here, 0xFF);
    FACING(t, v);
    func_003404F0(&at.x, &v.x, t->pos);
    at.y = func_005E5B40(&at.x, &there, 0xFF);
    if (here == 0xFF || there == 0xFF) {
        return;
    }
    d = y - at.y;
    if (at.y > y) {
        d = at.y - y;
    }
    if (here == 1 || there == 1) {
        to.y = at.y;
        to.x = at.x;
        to.z = at.z;
        from.x = t->pos[0];
        from.y = func_005E5B40(t->pos, &here, 0xFF);
        from.z = t->pos[2];
    } else if (d > 5.0f && d < 99.0f) {
        to = at;
        from = *(Vec3 *)t->pos;
    } else {
        t->rot[0] = 0;
        return;
    }
    low.x = to.x;
    low.y = from.y;
    low.z = to.z;
    a = func_001916E0(&from.x, &low.x);
    d = func_001916E0(&from.x, &to.x);
    if (d == 0.0f) {
        d = D_00239CE4;
    }
    a = func_00191AD0(a / d);
    if (from.y <= to.y) {
        t->rot[0] = -ANG(a);
    } else {
        t->rot[0] = 0.5f + 65536.0f * a / D_00239E18;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D9380(Thing *t) {
    u8 frame[0xA0];
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    s32 temp_s0_2;
    s32 var_v1;
    s64 var_v1_2;

    u8 temp_s0;

    var_v1 = 0xC;
    var_a0 = &v.x;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (D_00306590.unk1A != 0xF) {
        if (t->unkBA5 == 1) {
            if (t->act[0] == 2) {
                goto block_6;
            }
        } else {
block_6:
            func_005E5B40(t->pos, (frame + 0x9E), 1);
            if (FIELD(frame, u8, 0x9E) == 1) {
                t->unk174 = FIELD(frame, u8, 0x9E);
            }
            temp_s0 = t->unk174;
            temp_f20 = t->unk170;
            v.z = t->unkC70.v[3] - 10.0f;
            func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)t->rot[1]) / 65536.0f);
            func_003404F0((f32 *)(frame + 0x60), (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) t->prevPos));
            temp_s0_2 = temp_s0 & 0xFF;
            FIELD(frame, Vec3, 0x60).y = func_005E5B40((f32 *)(frame + 0x60), (frame + 0x9F), 0xFF);
            if (temp_s0_2 != 0xFF) {
                if (FIELD(frame, u8, 0x9F) == 0xFF) {
                    return;
                }
                temp_f0 = func_00191A70(FIELD(frame, Vec3, 0x60).y - temp_f20);
                if ((temp_s0_2 == 1) || (FIELD(frame, u8, 0x9F) == 1)) {
                    FIELD(&v3.x, s64, 0) = (s64)FIELD((frame + 0x60), s64, 0);
                    FIELD(&v3.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x60).z;
                    v4.x = t->pos[0];
                    v4.y = temp_f20;
                    v4.z = t->pos[2];
                    goto block_19;
                }
                if (!(temp_f0 <= 5.0f) && (temp_f0 < 99.0f)) {
                    FIELD(&v3.x, s64, 0) = (s64)FIELD((frame + 0x60), s64, 0);
                    FIELD(&v3.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x60).z;
                    v4.x = t->pos[0];
                    v4.y = temp_f20;
                    v4.z = t->pos[2];
block_19:
                    v2.x = v3.x;
                    v2.y = v4.y;
                    v2.z = v3.z;
                    temp_f20_2 = func_001916E0(&v4.x, &v2.x);
                    var_f0 = func_001916E0(&v4.x, &v3.x);
                    if (var_f0 == 0.0f) {
                        var_f0 = D_00239CE4;
                    }
                    temp_f0_2 = func_00191AD0(temp_f20_2 / var_f0);
                    if (v4.y <= v3.y) {
                        var_v1_2 = -((s16)((((s16)((s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C)))) & 0xFFFF)));
                    } else {
                        var_v1_2 = (s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C));
                    }
                    t->rot[0] = (s16)var_v1_2;
                } else {
                    t->rot[0] = 0;
                }
            }
        }
    }
}
#endif
#endif

/* Whether the floor goes on sloping where it slides: 0 no, 2 stairs. */
#ifdef NON_MATCHING   /* first draft */
s8 func_005D9680(Thing *t) {
    f32 v[4];
    f32 to[3];
    u8 kind;
    f32 len;
    f32 y;
    f32 d;
    s32 more;

    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    y = func_005E5B40(t->pos, &kind, 0xFF);
    func_003405D0(60.0f / len, v, t->unkC0);
    func_003404F0(to, v, t->pos);
    to[1] = func_005E5B40(to, &kind, 0xFF);
    if (kind == 1 || FIELD(t, u8, 0x174) == 1) {
        return 2;
    }
    d = y - to[1];
    if (to[1] > y) {
        d = to[1] - y;
    }
    more = 1;
    if (d <= 5.0f) {
        more = 0;
    }
    return more;
}
#endif

/* Whether it lies above a drop of 20 or more (away from who it was at). */
s8 func_005D97A0(Thing *t) {
    f32 v[3];
    u8 kind;
    s16 a = func_005796E0(t, ((DrawObjFull *)t->target)->kind);

    if (t->unkBE8[0] == 3 && t->unkBE8[1] == 4) {
        a += 0x4000;
    } else if (t->act[0] == 2 && t->act[1] == 2) {
        a += 0x4000;
    }
    v[0] = t->pos[0] + 60.0f * func_003400C0(a);
    v[1] = t->pos[1];
    v[2] = t->pos[2] + 60.0f * func_00340100(a);
    v[1] = func_005E5B40(v, &kind, 0xFF);
    return v[1] < t->pos[1] - 20.0f ? 1 : 0;
}

/* ---- its head ---- */

void func_005D98C0(Thing *t) {
    WORK(t)->look[0] = WORK(t)->look[1] = WORK(t)->lookStep[0] = WORK(t)->lookStep[1] = WORK(t)->looks = 0;
}

/* So many frames for the turn d (n of it in one at 60). */
#define LOOK_TIME(t, d, n) \
    { \
        s16 a = func_00191A70(d); \
        if (D_00306590.unkC != 0) { \
            WORK(t)->lookTime = a / ((n) * 2) + 1; \
        } else { \
            WORK(t)->lookTime = a / (n) + 1; \
        } \
    }
#define LOOK_START(t, to) \
    if (func_00191A70((to)[0]) > func_00191A70((to)[1])) { \
        LOOK_TIME(t, (to)[0] - WORK(t)->look[0], 0xC0) \
    } else { \
        LOOK_TIME(t, (to)[1] - WORK(t)->look[1], 0x100) \
    }

/* Turns its head: 0 ahead, 1 to its target (when that is ahead), 2, 3 where it turns. */
#ifdef NON_MATCHING   /* first draft */
void func_005D98E0(Thing *t, s8 how) {
    s16 to[4] = { 0 };
    DrawObjFull *who = t->target;
    f32 v[4];

    if (t->unkBD8 < -0x2000 || t->unkBD8 > 0x2000) {
        how = 0;
    }
    switch (how) {
    case 0:
        if (WORK(t)->looks != 0) {
            WORK(t)->looks = 0;
            to[0] = to[1] = to[2] = 0;
            LOOK_START(t, to)
        }
        if (WORK(t)->looks == 0) {
            to[0] = to[1] = to[2] = 0;
            func_005D9E80(t, to);
        }
        break;
    case 1:
        if (t->rot[0] == 0) {
            func_00346CD0(to, t->pos, who->unk38);
        } else {
            *(Vec3 *)v = *(Vec3 *)who->unk38;
            v[1] = t->pos[1];
            func_00346CD0(to, t->pos, v);
        }
        to[0] = -to[0];
        to[1] -= t->rot[1];
        to[2] = 0;
        if (t->unkC38 != t->unkC26) {
            func_005D98C0(t);
        }
        if (WORK(t)->looks != 1) {
            LOOK_START(t, to)
        }
        WORK(t)->looks = 1;
        func_005D9E80(t, to);
        break;
    case 2:
        to[0] = 0;
        to[1] = 0x1800;
        to[2] = 0;
        if (WORK(t)->looks != 1) {
            LOOK_TIME(t, to[1] - WORK(t)->look[1], 0xC0)
        }
        WORK(t)->looks = 1;
        func_005D9E80(t, to);
        break;
    case 3:
        to[0] = 0;
        to[1] = -0x1800;
        to[2] = 0;
        if (WORK(t)->looks != 1) {
            LOOK_TIME(t, to[1] - WORK(t)->look[1], 0xC0)
        }
        WORK(t)->looks = 1;
        func_005D9E80(t, to);
        break;
    }
}
#endif

/* A step on toward to (+-0x17FF each way), half by the neck (bone 16), all by the head (17). */
#ifdef NON_MATCHING   /* first draft */
void func_005D9E80(Thing *t, s16 *to) {
    FlBone **b = BONES(t);

    if (to[1] >= 0x1800) {
        to[1] = 0x17FF;
    }
    if (to[1] < -0x17FF) {
        to[1] = -0x17FF;
    }
    if (to[0] >= 0x1800) {
        to[0] = 0x17FF;
    }
    if (to[0] < -0x17FF) {
        to[0] = -0x17FF;
    }
    if (WORK(t)->lookTime == 0) {
        WORK(t)->lookTime = 1;
    }
    WORK(t)->lookStep[0] = (to[0] - WORK(t)->look[0]) / WORK(t)->lookTime;
    WORK(t)->lookStep[1] = (to[1] - WORK(t)->look[1]) / WORK(t)->lookTime;
    WORK(t)->lookTime--;
    WORK(t)->look[0] += WORK(t)->lookStep[0];
    WORK(t)->look[1] += WORK(t)->lookStep[1];
    to[0] = WORK(t)->look[0];
    to[1] = WORK(t)->look[1];
    to[0] = 0;
    func_00340310(to[0] / 2 + ANG(b[16]->cur[1][0]), to[1] / 2 + ANG(b[16]->cur[1][1]), ANG(b[16]->cur[1][2]),
                  (f32 *)b[16]->local);
    func_00192C00(b[16], (f32 *)b[5]->world, b[5]->cur[0][0], b[5]->cur[0][1], b[5]->cur[0][2]);
    func_00340310(to[0] + ANG(b[17]->cur[1][0]), to[1] + ANG(b[17]->cur[1][1]), ANG(b[17]->cur[1][2]),
                  (f32 *)b[17]->local);
    func_00192C00(b[17], (f32 *)b[16]->world, b[16]->cur[0][0], b[16]->cur[0][1], b[16]->cur[0][2]);
}
#endif

/* It falls drop, at first upwards by up: its speed, and unkE for how long. */
void func_005DA160(Thing *t, f32 drop, f32 up) {
    f32 g = D_0023BF7C;

    WORK(t)->vel[1] = up;
    t->unkD0 = g;
    t->unkE = D_0023BF7C * (s16)((up + func_00341860(up * up + 2.0f * g * drop)) / g);
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* Running, turns to who is behind it: in a curve, or on the spot. */
void func_005DA220(Thing *t) {
    if (t->unkBD8 < 0) {
        func_005D8D50(t, GAME(0xA, 0x9), 0.0f);
        t->unk9A = D_0023BF7C * -0x139;
    } else {
        func_005D8D50(t, GAME(9, 8), 0.0f);
        t->unk9A = D_0023BF7C * 0x139;
    }
    func_0055C4E0(t);
}

void func_005DA290(Thing *t) {
    t->unk9A = t->unkBD8;
    if (t->unkBD8 < 0) {
        func_005D8D50(t, GAME(0xF, 0xD), 12.0f);
    } else {
        func_005D8D50(t, GAME(0xE, 0xC), 12.0f);
    }
}

/* Whether (online) it can be moved to where another console has it (within 500). */
s32 func_005DA2E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005DA2E0(Thing *t) {
    f32 d;

    if (t->pull.act[0] == 1) {
        switch (t->pull.act[1]) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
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
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005DA2E0(Thing *t) {
    f32 temp_f0;

    s32 var_v0;

    var_v0 = 0;
    if (t->pull.act[0] != 1) {
        return var_v0;
    }
    if (t->pull.act[1] >= 8) {
        return var_v0;
    }
    switch (t->pull.act[1]) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    }
swNone_0:;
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
        return 0;
    }
    if (temp_f0 < 500.0f) {
        if (!(temp_f0 <= 200.0f)) {
            goto block_8;
        }
        t->pull.walk = 0;
        var_v0 = 1;
        return var_v0;
    }
    return 0;
    if (!(temp_f0 <= 200.0f)) {
        goto block_8;
    }
    t->pull.walk = 0;
    var_v0 = 1;
    return var_v0;
block_8:
    t->pull.walk = 1;
    var_v0 = 1;
    return var_v0;
}
#endif
#endif

void func_005DA3A0(Thing *t) {
    ACT(t, 1, GAME(0xF, 0x8))
}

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

/* GAME.BIN: enemy kind 5 (D_006D7110; model 5): the crows. They sit about (1, 0-6) until someone is noticed, take
   off (1, 7), circle over them (1, 8) and swoop: a scratch in passing (2, 0), or they catch hold of who isn't
   quick enough (2, 1) and peck (2, 2). */

typedef void (*CrowFn)(Thing *t);

/* Their own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 vel[3];         /* 0x28 */
    s32 hitFrom;        /* 0x34: the way the last hit came from */
    f32 floor;          /* 0x38: how high the floor under it is */
    f32 below;          /* 0x3C: the same, for one that falls */
    Vec3 home;          /* 0x40: where it was when it lost sight of everyone */
    s16 turnTime;       /* 0x4C: frames it goes on turning */
    u8 pad4E;
    u8 stray;           /* 0x4F: it sees nobody */
} CrowWork;
#define WORK(t) ((CrowWork *)&(t)->padCD0[8])

#define SPIN(t)     FIELD(t, s16, 0x98)     /* how much its pitch changes a frame */
#define TURN(t)     FIELD(t, s16, 0x9C)     /* its last turn */
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define SKIP        D_0023BF7C

extern CrowFn D_006D7F90[];     /* the states, by action */
extern CrowFn D_006D7FB0[];     /* 1: about, by step */
extern CrowFn D_006D7FE8[];     /* 2: at someone */
extern CrowFn D_006D8000[];     /* 3: hit */
extern CrowFn D_0023A930[2];    /* 4: dead */
extern CrowFn D_006D8020[];     /* 5: not there yet, or no more */
extern u8 D_006D7F78[];
extern s8 D_006D8030[][3];      /* what it does next while it sits, by its unkB9F */
extern u8 D_0023A928[8];
extern void *D_0023AC68[];
extern void *D_0023AC6C[];
extern Vec4f **D_006F4C94[];
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern u32 D_0048AD90[];        /* the event flags */
extern f32 D_0047092C[];        /* the ceiling */
extern DrawObjFull D_00476DD0[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E48;          /* -1.8 */
extern f32 D_00239E68;          /* 51.4 */
extern f32 D_00239E6C;          /* 51.2 */
extern f32 D_00239D4C;          /* 0.8 */
extern f32 D_00239D7C;          /* 0.2 */

void *memset(void *p, s32 c, u32 n);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
f32 func_00191690(const f32 *v);
f32 func_00191950(u32 a);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_001908A0(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190CD0(f32 *a, const f32 *b);
void func_001B79B0(Thing *t, s32 sound, s32 a);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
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
void func_0055C4B0(Thing *t);
void func_0055C4E0(Thing *t);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577CA0(Thing *t, u8 motion);
s32 func_005780F0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
ret_u16 func_005796E0(Thing *t, s8 who);
void func_00579A40(Thing *t, void *target);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005B47E0(Vec3 *v, f32 x, f32 y, f32 z);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s8 func_006022A0(const f32 *pos, s8 group);
void func_00602250(f32 *out, u8 i);
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
void func_006031B0(Thing *t);
s16 func_006033A0(u8 n);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00603640(Thing *t, void *o, s32 a, f32 r, u8 n);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
DrawObjFull *func_00605D80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00621EB0(Obj250L *p);
void func_0062CA30(Thing *t);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

f32 func_005B2B40(Thing *t);
s32 func_005B2EF0(Thing *t);
void func_005B3E00(Thing *t);
void func_005B3F70(Thing *t);
void func_005B4030(Thing *t);
void func_005B4140(Thing *t, u8 act, u8 step);
void func_005B41C0(Thing *t);
s32 func_005B42A0(Thing *t);
void func_005B4600(Thing *t, s32 motion, f32 start);
void func_005B46E0(Thing *t);
void func_005B47F0(Thing *t);
void func_005B4970(Thing *t);
s32 func_005B4A70(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* Starts a motion, and the pose with it. */
#define MOTION(t, n, start) \
    func_005B4600(t, n, start); \
    func_0055C4E0(t);

/* Feathers: where a hit was (0: and they fly the way it went), or some of them (1, 2). */
#ifdef NON_MATCHING   /* first draft */
void func_005AD5B0(Thing *t, s32 how) {
    Vec3 v = { 0 };
    f32 s, c, k;
    Obj250L *p;
    s8 n;

    s = func_003400C0(WORK(t)->hitFrom);
    c = func_00340100(WORK(t)->hitFrom);
    switch (how) {
    case 0:
        n = RANDOM(3) + 2;
        break;
    case 1:
        n = rnd() & 1;
        break;
    case 2:
        n = (rnd() & 1) + 1;
        break;
    default:
        return;
    }
    for (; n != 0; n--) {
        v.x = (rnd() & 0x3FF) / 10.0f - D_00239E68;
        v.y = (rnd() & 0x3FF) / 10.0f - D_00239E6C;
        v.z = (rnd() & 0x3FF) / 10.0f - D_00239E6C;
        p = func_00620DB0(t->mtx, &v.x, 0xFFFF, 0xC6, 0, 0x1A193, func_00621EB0);
        if (p != NULL) {
            p->unk4 = how;
            p->unk5 = n;
            if (how == 0) {
                k = 1.0f + (rnd() & 3);
                p->vel[0] = k * s;
                p->vel[1] = k / 2.0f;
                p->vel[2] = k * c;
                p->acc[0] = -p->vel[0] / 15.0f;
                p->acc[1] = -p->vel[1] / 10.0f;
                p->acc[2] = -p->vel[2] / 15.0f;
                FIELD(p, u8, 0xB) = 15;
            } else {
                p->vel[0] = p->vel[1] = p->vel[2] = 0.0f;
                p->acc[0] = p->acc[1] = p->acc[2] = 0.0f;
                FIELD(p, u8, 0xB) = 1;
            }
        }
    }
}
#endif

/* Each frame. */
#ifndef VERSION_F2
void func_005AFE80(Thing *t) {
    u8 kind;
    Vec3 to;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    if (t->unk5 != 0) {
        t->unk54A |= 0x21;
    }
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_005B42A0(t) != 0) {
        func_005B41C0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    to.x = 0.0f;
    to.y = -1000.0f;
    to.z = 0.0f;
    func_003404F0(&to.x, &to.x, t->pos);
    if (func_0054D4F0(t->pos, &to.x, 0xFF, 0x81) == 1) {
        WORK(t)->floor = func_005E5B40(t->pos, &kind, 0xFF);
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~1;
        t->unkC94 &= ~0x200;
    }
    t->unkC94 &= ~8;
    t->unkC94 |= 0x40;
    D_006D7F90[t->act[0]](t);
    func_005B46E0(t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006D7F78, WORK(t));
    func_005B4970(t);
    func_00576690(t, t->unkC36);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005AFE80(Thing *t) {
    s32 temp_a1;

    s32 var_v0;

    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->visible = 1;
    if (t->unk5 != 0) {
        t->unk54A |= 0x21;
    }
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if ((t->unk13F != 0) && (func_005B42A0(t) != 0)) {
        func_005B41C0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    FIELD(t, f32, 0xD28) = (f32)t->unk170;
    if (t->hp <= 0) {
        var_v0 = t->unkC94 | 0x201;
    } else {
        t->unkC94 &= ~1;
        var_v0 = t->unkC94 & ~0x200;
    }
    t->unkC94 = var_v0;
    temp_a1 = t->unkC94;
    t->unkC94 = temp_a1 & ~8;
    t->unkC94 |= 0x40;
    ((s16 (*)(Thing *, s32)) D_006D7F90[t->act[0]])(t, temp_a1);
    func_005B46E0(t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006D7F78, &t->padCD0[8]);
    func_005B4970(t);
    func_00576690(t, (s32)t->unkC36);
}
#endif

/* Is there a floor under it (a metre up to five down)? */
static inline s32 over_floor(Thing *t) {
    Vec3 to;
    Vec3 from;

    to.x = 0.0f;
    to.y = -1000.0f;
    to.z = 0.0f;
    func_003404F0(&to.x, &to.x, t->pos);
    from = *(Vec3 *)t->pos;
    from.y += 100.0f;
    return func_0054D4F0(&from.x, &to.x, 0xFF, 0x81) == 1;
}

/* Action 0: starts, as its set says. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B0060(Thing *t) {
    u8 kind;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unk1A8 = NULL;
    t->unk1D8 = D_0023AC6C[0];
    t->unkC70 = *D_006F4C94[0][0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 4;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    WORK(t)->stray = 1;
    t->unk552 = 10;
    t->unk551 = 2;
    t->unk12 = 0;
    if (D_0071A030[t->set].unk45 & 3) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        if (over_floor(t)) {
            t->pos[1] = func_005E5B40(t->pos, &kind, 0xFF);
        } else {
            t->pos[1] = -2000.0f;
        }
        func_005B41C0(t);
        t->unkC36 = 1;
        return;
    }
    WORK(t)->home = *(Vec3 *)t->pos;
    if (t->unkC2B == 0) {
        if (over_floor(t)) {
            if (!(t->pos[1] < 1.0f + func_005E5B40(t->pos, &kind, 0xFF))) {
                MOTION(t, 7, 20.0f)
                ACT(t, 1, 8)
                t->unkBA5 = 1;
            } else {
                MOTION(t, 0, 0.0f)
                ACT(t, 1, 0)
                t->unkBA5 = 0;
            }
        } else {
            MOTION(t, 7, 20.0f)
            ACT(t, 1, 8)
            t->unkBA5 = 1;
        }
        func_005B41C0(t);
        t->unkC36 = 1;
        return;
    }
    ACT(t, 5, t->unkC2B)
    func_005B4600(t, 0, 0.0f);
    WORK(t)->stray = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];
void func_005E5AF0(void *o, f32 *p, s32 want);

void func_005B0060(Thing *t) {
    u8 frame[0x30];

    Vec4f *temp_v1;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unk1A8 = NULL;
    t->unk1D8 = *D_0023AC6C;
    temp_v1 = **D_006F4C94;
    t->unkC70.v[0] = temp_v1->v[0];
    t->unkC70.v[1] = temp_v1->v[1];
    t->unkC70.v[2] = temp_v1->v[2];
    t->unkC70.v[3] = temp_v1->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unkC94 |= 4;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkD1C[0xB] = 0;
    t->unk552 = 0xA;
    t->unk551 = 2;
    t->unk12 = 0;
    func_005E5AF0(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = func_005E5B40(t->pos, (frame + 0x2F), 1);
    }
    FIELD(t, f32, 0xD28) = (f32)t->unk170;
    if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 3) {
        func_005B4600(t, 0x15, 0.0f);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        t->hp = 0;
        if (t->unk174 != 0xFF) {
            t->pos[1] = t->unk170;
        } else {
            t->pos[1] = -4000.0f;
        }
        func_005B41C0(t);
        t->unkC36 = 1;
        return;
    }
    FIELD(t, f32, 0xD30) = (f32)t->pos[0];
    FIELD(t, f32, 0xD34) = (f32)t->pos[1];
    FIELD(t, f32, 0xD38) = (f32)t->pos[2];
    if (t->unkC2B == 0) {
        if (t->unk174 != 0xFF) {
            if (!(t->pos[1] < (1.0f + t->unk170))) {
                goto block_11;
            }
            t->unkBA5 = 0;
        } else {
block_11:
            t->unkBA5 = 1;
        }
        if (t->unkBA5 != 0) {
            func_005B4600(t, 7, 20.0f);
            func_0055C4E0(t);
            t->act[0] = 1;
            t->act[1] = 8;
            t->act[2] = 0;
            t->act[3] = 0;
        } else {
            func_005B4600(t, 0, 0.0f);
            func_0055C4E0(t);
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        func_005B41C0(t);
        t->unkC36 = 1;
        return;
    }
    t->act[0] = 5;
    t->act[1] = t->unkC2B;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B4600(t, 0, 0.0f);
    t->unkD1C[0xB] = 0;
}
#endif
#endif

/* ---- 1: about ---- */

void func_005B0410(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 10);
    D_006D7FB0[t->act[1]](t);
}

/* It has seen someone: a moment later it is off, unless they are gone again. */
#define SEEN(t) \
    case 2: \
        if ((t)->unk12 != 0) { \
            func_005B3F70(t); \
        } else if (--(t)->unkC < 0) { \
            if (func_00604000(t, 0xFA) != 0) { \
                func_005B3F70(t); \
            } else { \
                (t)->act[2] = 1; \
            } \
        } \
        func_0055C030(t, 1.0f); \
        break;

/* Sits, a few times over (an idle motion). */
#define SITS(name, motion) \
    void name(Thing *t) { \
        switch (t->act[2]) { \
        case 0: \
            t->act[2]++; \
            t->unkE = func_00603480(); \
            MOTION(t, motion, 0.0f) \
            break; \
        case 1: \
            if (t->unk12 != 0) { \
                func_005B3F70(t); \
                break; \
            } \
            if ((s8)func_0055C030(t, 1.0f) == 2) { \
                if (--t->unkE < 0) { \
                    func_005B3E00(t); \
                    break; \
                } \
            } else if (func_00604000(t, 0xFA) != 0) { \
                t->act[2]++; \
                t->unkC = func_006033A0(t->unkC86); \
            } \
            break; \
        SEEN(t) \
        } \
    }

/* Does one thing (start), then the next. */
#define DOES(name, start) \
    void name(Thing *t) { \
        switch (t->act[2]) { \
        case 0: \
            t->act[2]++; \
            start \
            func_0055C4E0(t); \
            break; \
        case 1: \
            if (t->unk12 != 0) { \
                func_005B3F70(t); \
                break; \
            } \
            if ((s8)func_0055C030(t, 1.0f) == 2) { \
                func_005B3E00(t); \
                break; \
            } \
            if (func_00604000(t, 0xFA) != 0) { \
                t->act[2]++; \
                t->unkC = func_006033A0(t->unkC86); \
            } \
            break; \
        SEEN(t) \
        } \
    }

SITS(func_005B0470, 0)
DOES(func_005B05F0, func_005B4600(t, 1, 0.0f);)
DOES(func_005B0740, func_005B4600(t, 2, 0.0f);)
DOES(func_005B0890, func_005B4600(t, 3, 0.0f);)
DOES(func_005B09F0, func_005B4600(t, 4, 0.0f);)
DOES(func_005B0B50,
    if (rnd() & 1) {
        func_005B4600(t, 5, 0.0f);
    } else {
        func_005B4600(t, 0x1B, 0.0f);
    })
SITS(func_005B0CE0, 6)

/* Takes off. */
void func_005B0E60(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 7, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 20.0f)) {
            t->unkC82 = 0;
            func_005B4140(t, 1, 8);
        }
        break;
    }
}

/* Its wings come level again. */
#define LEVEL(t) \
    if ((t)->rot[2] > 0) { \
        (t)->rot[2] -= 0x400; \
        if ((t)->rot[2] <= 0) { \
            (t)->rot[2] = 0; \
        } \
    } else { \
        (t)->rot[2] += 0x400; \
        if ((t)->rot[2] >= 0) { \
            (t)->rot[2] = 0; \
        } \
    }

/* It banks the way it turns (1 one way, 2 the other). */
#define BANK(t, way) \
    if ((way) != 0) { \
        if ((s8)(way) == 1) { \
            (t)->rot[2] += 0x400; \
            if ((t)->rot[2] >= 0x2000) { \
                (t)->rot[2] = 0x2000; \
            } \
        } else { \
            (t)->rot[2] -= 0x400; \
            if ((t)->rot[2] <= -0x2000) { \
                (t)->rot[2] = -0x2000; \
            } \
        } \
    } else { \
        LEVEL(t) \
    }

/* Its beak goes up while it climbs. */
#define PITCH(t, up) \
    if (up) { \
        (t)->rot[0] -= 0x400; \
        if ((t)->rot[0] <= -0x1000) { \
            (t)->rot[0] = -0x1000; \
        } \
    } else { \
        (t)->rot[0] += 0x400; \
        if ((t)->rot[0] >= 0) { \
            (t)->rot[0] = 0; \
        } \
    }

/* A wall ahead: away from it, or on the way it was turning, for a few frames. */
#define FROM_WALL(t, normal, hit, step) \
    if (TURN(t) != 0) { \
        if (TURN(t) >= 0) { \
            (t)->unk9A = SKIP * (step); \
        } else { \
            (t)->unk9A = SKIP * -(step); \
        } \
    } else { \
        func_003405D0(300.0f, to, normal); \
        func_003404F0(to, to, hit); \
        if ((s16)(func_00346C50((t)->pos, to) - (t)->rot[1]) >= 0) { \
            (t)->unk9A = SKIP * (step); \
        } else { \
            (t)->unk9A = SKIP * -(step); \
        } \
    } \
    WORK(t)->turnTime = 4 / SKIP;

/* It keeps two metres over the floor and who it is after, or under the ceiling. */
#define HEIGHT(t, who, up) \
    up = 0; \
    if ((t)->unk4 != 0) { \
        if (!(D_0047092C[0] - 100.0f <= (t)->pos[1])) { \
            func_003404F0((t)->pos, (t)->pos, &(t)->unkCC); \
            up = 1; \
        } else if (D_0047092C[0] - 20.0f < (t)->pos[1]) { \
            func_00340560((t)->pos, (t)->pos, &(t)->unkCC); \
        } \
    } else if (!(200.0f + WORK(t)->floor <= (t)->pos[1]) || !(200.0f + (who)->unk38[1] < (t)->pos[1])) { \
        func_003404F0((t)->pos, (t)->pos, &(t)->unkCC); \
        up = 1; \
    } else if (250.0f + WORK(t)->floor <= (t)->pos[1]) { \
        func_00340560((t)->pos, (t)->pos, &(t)->unkCC); \
    }

/* Loses a feather now and then. */
#define MOULTS(t) \
    (t)->unk10--; \
    if ((t)->unk10 <= 0) { \
        (t)->unk10 = 180; \
        if (rnd() & 0xF) { \
            func_005AD5B0(t, 2); \
        } \
    }

/* Circles over them, or over where it was when it lost them. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B0F00(Thing *t) {
    DrawObjFull *who = t->target;
    f32 to[3];
    f32 normal[4];
    f32 hit[4];
    f32 dx, dz, dist;
    s32 way, up;
    s16 d;

    func_0055C030(t, 1.0f);
    if (func_00604000(t, 0xFA) != 0) {
        WORK(t)->stray = 0;
    } else {
        if (WORK(t)->stray == 0) {
            WORK(t)->home = *(Vec3 *)t->pos;
        }
        WORK(t)->stray = 1;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        FIELD(t, f32, 0xD4) = 0.0f;
        t->unkD0 = 3.5f;
        t->unk10 = 180;
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 8) {
            TURN(t) = 0;
            WORK(t)->turnTime = 0;
        }
        MOTION(t, 7, 20.0f)
    case 1:
        t->unkC82 = 1;
        func_005B47F0(t);
        t->unk9A = 0;
        way = 0;
        if (WORK(t)->turnTime > 0) {
            if (--WORK(t)->turnTime <= 0) {
                WORK(t)->turnTime = 0;
            }
            t->unk9A = TURN(t);
        } else if (func_005B4A70(t, normal, hit, 0, 100.0f) != 0) {
            FROM_WALL(t, normal, hit, 0x400)
        } else {
            if (WORK(t)->stray != 0) {
                dx = WORK(t)->home.x - t->pos[0];
                dz = WORK(t)->home.z - t->pos[2];
                dist = func_00341860(dx * dx + dz * dz);
                d = func_00346C50(t->pos, &WORK(t)->home.x) - t->rot[1];
            } else {
                dist = t->unkBD4;
                d = t->unkBD8;
            }
            if (!(dist <= 125.0f) && (d >= 0x38F || d <= -0x38F)) {
                t->unk9A = func_006034E0(d, t->unkBDC);
            }
            WORK(t)->turnTime = 0;
        }
        if (t->unk9A > 0) {
            way = 2;
        } else if (t->unk9A < 0) {
            way = 1;
        }
        t->rot[1] += t->unk9A;
        TURN(t) = t->unk9A;
        BANK(t, way)
        HEIGHT(t, who, up)
        PITCH(t, up != 0)
        MOULTS(t)
        t->unkE--;
        if (t->unkE <= 0) {
            func_005B4030(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B0F00(Thing *t) {
    u8 frame[0x90];
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    f32 *temp_a0_4;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f20;
    f32 var_f4;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_v1;
    s32 var_s0_2;
    s64 temp_v1_5;
    s64 var_a0;
    s64 var_s0;
    s32 temp_v1;
    u8 *temp_s1;

    temp_s1 = t->target;
    func_0055C030(t, 1.0f);
    if (func_00604000(t, 0xFA) != 0) {
        t->unkD1C[0xB] = 0;
    } else {
        if (t->unkD1C[0xB] == 0) {
            FIELD(t, f32, 0xD30) = (f32) t->pos[0];
            FIELD(t, f32, 0xD34) = (f32) t->pos[1];
            FIELD(t, f32, 0xD38) = (f32) t->pos[2];
        }
        t->unkD1C[0xB] = 1;
    }
    temp_v1 = t->act[2];
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            return;
        }
        t->act[2] = temp_v1 + 1;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 3.5f;
        t->unk10 = 0xB4;
        t->unkC = 0x5A;
        if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 8)) {
            FIELD(t, s16, 0x9C) = 0;
            FIELD(t, s16, 0xD3C) = 0;
        }
        func_005B4600(t, 7, 20.0f);
        func_0055C4E0(t);
        goto block_12;
    }
block_12:
    temp_v0 = t->unkC - 1;
    t->unkC = temp_v0;
    if (((s16)(temp_v0)) <= 0) {
        t->unkC = 0x5A;
        func_001B79B0(t, (func_001ADEF0(1) & 0xFFFF & 1) + 8, 0);
    }
    t->unkC82 = 1;
    func_005B47F0(t);
    t->unk9A = 0;
    temp_v1_2 = FIELD(t, s16, 0xD3C);
    var_s0 = 0;
    if (temp_v1_2 > 0) {
        temp_v1_3 = temp_v1_2 - 1;
        FIELD(t, s16, 0xD3C) = temp_v1_3;
        if (((s16)(temp_v1_3)) <= 0) {
            FIELD(t, s16, 0xD3C) = 0;
        }
        t->unk9A = FIELD(t, s16, 0x9C);
    } else if (func_005B4A70(t, (f32 *)(frame + 0x60), (f32 *)(frame + 0x80), 0, 100.0f) != 0) {
        temp_v1_4 = FIELD(t, s16, 0x9C);
        if (temp_v1_4 != 0) {
            if (((s16)(temp_v1_4)) >= 0) {
                var_v1 = D_0023BF7C << 0xA;
            } else {
                var_v1 = (s32) D_0023BF7C * -0x400;
            }
        } else {
            func_003405D0(300.0f, (f32 *)(frame + 0x70), (const f32 *)(frame + 0x60));
            func_003404F0((f32 *)((Vec3 *) (frame + 0x70)), (const f32 *)((Vec3 *) (frame + 0x70)), (const f32 *)((Vec3 *) (frame + 0x80)));
            if (((s16)((((s16)(func_00346C50(t->pos, (const f32 *)(frame + 0x70)))) - t->rot[1]))) >= 0) {
                var_v1 = D_0023BF7C << 0xA;
            } else {
                var_v1 = (s32) D_0023BF7C * -0x400;
            }
        }
        t->unk9A = var_v1;
        FIELD(t, s16, 0xD3C) = (s16) (4 / (s32) D_0023BF7C);
    } else {
        if (t->unkD1C[0xB] != 0) {
            temp_f2 = FIELD(t, f32, 0xD30) - t->pos[0];
            temp_f0 = FIELD(t, f32, 0xD38) - t->pos[2];
            var_f20 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
            var_a0 = (s16)((((s16)(func_00346C50(t->pos, (f32 *) &t->pushB.unk2[0xC]))) - t->rot[1]));
        } else {
            var_f20 = t->unkBD4;
            var_a0 = (s64) t->unkBD8;
        }
        if (!(var_f20 <= 125.0f) && ((temp_v1_5 = (s16)(var_a0), ((temp_v1_5 < 0x38F) == 0)) || (temp_v1_5 < -0x38E))) {
            t->unk9A = func_006034E0((s16) var_a0, t->unkBDC);
        }
        FIELD(t, s16, 0xD3C) = 0;
    }
    temp_a0 = t->unk9A;
    if (temp_a0 > 0) {
        var_s0 = 2;
    } else if (temp_a0 < 0) {
        var_s0 = 1;
    }
    t->rot[1] += temp_a0;
    FIELD(t, s16, 0x9C) = (s16) t->unk9A;
    if (var_s0 != 0) {
        if (((s8)(var_s0)) == 1) {
            temp_v1_6 = t->rot[2] + 0x400;
            t->rot[2] = temp_v1_6;
            if (((s16)(temp_v1_6)) >= 0x2000) {
                t->rot[2] = 0x2000;
            }
        } else {
            temp_v1_7 = t->rot[2] - 0x400;
            t->rot[2] = temp_v1_7;
            if (((s16)(temp_v1_7)) < -0x1FFF) {
                t->rot[2] = -0x2000;
            }
        }
    } else {
        temp_v1_8 = t->rot[2];
        if (temp_v1_8 > 0) {
            temp_v1_9 = temp_v1_8 - 0x400;
            t->rot[2] = temp_v1_9;
            if (((s16)(temp_v1_9)) <= 0) {
                goto block_49;
            }
        } else {
            temp_v1_10 = temp_v1_8 + 0x400;
            t->rot[2] = temp_v1_10;
            if (((s16)(temp_v1_10)) >= 0) {
block_49:
                t->rot[2] = 0;
            }
        }
    }
    var_s0_2 = 0;
    if (t->unk4 != 0) {
        temp_f2_2 = t->pos[1];
        if (!((*D_0047092C - 100.0f) <= temp_f2_2)) {
            temp_a0_2 = t->pos;
            func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &t->unkCC));
            var_s0_2 = 1;
        } else {
            temp_a0_3 = t->pos;
            if ((*D_0047092C - 20.0f) < temp_f2_2) {
                func_00340560(temp_a0_3, temp_a0_3, &t->unkCC);
            }
        }
    } else {
        FIELD((frame + 0x50), f32, 0) = t->pos[0];
        FIELD((frame + 0x50), f32, 4) = (f32) t->pos[1];
        FIELD((frame + 0x50), f32, 8) = (f32) t->pos[2];
        FIELD(frame, f32, 0x54) += 500.0f;
        var_f0 = func_005E5B40((const f32 *)(frame + 0x50), (frame + 0x8F), 0x81);
        if (FIELD(frame, u8, 0x8F) != 0x81) {
            var_f0 = FIELD(t, f32, 0xD28);
        }
        var_f4 = var_f0;
        if (t->unkD1C[0xB] != 0) {

        } else {
            var_f4 = FIELD(temp_s1, f32, 0x3C);
        }
        temp_f3 = t->pos[1];
        if ((200.0f + var_f0) <= temp_f3) {
            if (!((200.0f + var_f4) < temp_f3)) {
                goto block_63;
            }
            temp_a0_4 = t->pos;
            if ((250.0f + var_f0) <= temp_f3) {
                func_00340560(temp_a0_4, temp_a0_4, &t->unkCC);
            }
        } else {
block_63:
            func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
            var_s0_2 = 1;
        }
    }
    if (var_s0_2 != 0) {
        temp_v1_11 = t->rot[0] - 0x400;
        t->rot[0] = temp_v1_11;
        if (((s16)(temp_v1_11)) < -0xFFF) {
            t->rot[0] = -0x1000;
        }
    } else {
        temp_v1_12 = t->rot[0] + 0x400;
        t->rot[0] = temp_v1_12;
        if (((s16)(temp_v1_12)) >= 0) {
            t->rot[0] = 0;
        }
    }
    temp_v1_13 = t->unk10 - 1;
    t->unk10 = temp_v1_13;
    if (((s16)(temp_v1_13)) <= 0) {
        t->unk10 = 0xB4;
        if (func_001ADEF0(1) & 0xFFFF & 0xF) {
            func_005AD5B0(t, 2);
        }
    }
    temp_v1_14 = t->unkE - 1;
    t->unkE = temp_v1_14;
    if (((s16)(temp_v1_14)) <= 0) {
        func_005B4030(t);
    }
}
#endif
#endif

/* Comes down and sits. */
#ifdef NON_MATCHING   /* first draft */
void func_005B1470(Thing *t) {
    u8 kind;
    f32 y;

    LEVEL(t)
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B47E0((Vec3 *)&t->unkCC, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        if (!(22.5f + func_005E5B40(t->pos, &kind, 0xFF) < t->pos[1])) {
            t->act[2]++;
            func_005B4600(t, 8, 0.0f);
            func_0055C4B0(t);
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, &t->unkCC);
        y = func_005E5B40(t->pos, &kind, 0xFF);
        if (!(y < t->pos[1])) {
            t->pos[1] = y;
            t->unkBA5 = 0;
        }
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            func_005B4140(t, 1, 0);
        }
        break;
    }
}
#endif

/* Flies up and away. */
#ifdef NON_MATCHING   /* first draft */
void func_005B1600(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        FIELD(t, f32, 0xD4) = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->unkC82 = 1;
        if (!(t->pos[1] < 1500 + WORK(t)->floor)) {
            ACT(t, 5, 3)
            break;
        }
        func_005B47F0(t);
        if (1700 + WORK(t)->floor != 0.0f) {
            t->pos[1] += t->unkD0;
            PITCH(t, 1)
        } else {
            PITCH(t, 0)
        }
        LEVEL(t)
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* Falls a little way, hit, and catches itself. */
#ifdef NON_MATCHING   /* first draft */
void func_005B1780(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkD0 = D_00239D4C;
        t->unkCC = 0.0f;
        FIELD(t, f32, 0xD4) = 0.0f;
        MOTION(t, 0x1A, 20.0f)
        break;
    case 1:
        t->pos[1] += WORK(t)->vel[1];
        WORK(t)->vel[1] += t->unkD0;
        if (t->pos[1] <= WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            MOTION(t, 7, 20.0f)
        }
        break;
    case 2:
        t->pos[1] += WORK(t)->vel[1];
        WORK(t)->vel[1] += t->unkD0;
        if (t->pos[1] <= WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
        if (!(WORK(t)->vel[1] < 1.0f)) {
            func_005B4140(t, 1, 8);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* Flies along the room's route points. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B1900(Thing *t) {
    DrawObjFull *who = t->target;
    f32 to[3];
    f32 normal[4];
    f32 hit[4];
    f32 dx, dz;
    s32 way, up;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        FIELD(t, f32, 0xD4) = 0.0f;
        t->unkD0 = 3.5f;
        t->unk10 = 180;
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 12) {
            TURN(t) = 0;
            WORK(t)->turnTime = 0;
        }
        MOTION(t, 7, 20.0f)
        t->unkC9B = func_006022A0(t->pos, -1);
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, -1, t->rot[1]);
    case 1:
        t->unkC82 = 1;
        func_005B47F0(t);
        t->unk9A = 0;
        way = 0;
        if (WORK(t)->turnTime > 0) {
            if (--WORK(t)->turnTime <= 0) {
                WORK(t)->turnTime = 0;
            }
            t->unk9A = TURN(t);
        } else if (func_005B4A70(t, normal, hit, 0, 100.0f) != 0) {
            FROM_WALL(t, normal, hit, 0x555)
        } else {
            dx = t->unkC44[0] - t->pos[0];
            dz = t->unkC44[2] - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) <= 125.0f) {
                t->unkC9A = t->unkC9B;
                t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, -1, t->rot[1]);
            }
            t->unk9A = func_006034E0(func_00346C50(t->pos, t->unkC44), t->unkBDC);
            WORK(t)->turnTime = 0;
        }
        if (t->unk9A > 0) {
            way = 2;
        } else if (t->unk9A < 0) {
            way = 1;
        }
        t->rot[1] += t->unk9A;
        TURN(t) = t->unk9A;
        BANK(t, way)
        HEIGHT(t, who, up)
        PITCH(t, up != 0)
        func_0055C030(t, 1.0f);
        MOULTS(t)
        if (func_00604000(t, 0xFA) != 0) {
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B1900(Thing *t) {
    u8 frame[0x70];
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_7;
    s16 var_v0;
    s32 var_s0_2;
    s64 var_s0;
    u8 *temp_s1;

    temp_s1 = t->target;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 3.5f;
        t->unk10 = 0xB4;
        t->unkC = 0x5A;
        if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 0xC)) {
            FIELD(t, s16, 0x9C) = 0;
            FIELD(t, s16, 0xD3C) = 0;
        }
        func_005B4600(t, 7, 20.0f);
        func_0055C4E0(t);
        t->unkC9B = func_006022A0(t->pos, -1);
        t->unkC9A = (s8)t->unkC9B;
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, -1, t->rot[1]);
    case 1:
        t->unkC--;
        if (t->unkC <= 0) {
            t->unkC = 0x5A;
            func_001B79B0(t, (func_001ADEF0(1) & 0xFFFF & 1) + 8, 0);
        }
        t->unkC82 = 1;
        func_005B47F0(t);
        t->unk9A = 0;
        temp_v0_2 = FIELD(t, s16, 0xD3C);
        var_s0 = 0;
        if (temp_v0_2 > 0) {
            temp_v0_3 = temp_v0_2 - 1;
            FIELD(t, s16, 0xD3C) = temp_v0_3;
            if (temp_v0_3 <= 0) {
                FIELD(t, s16, 0xD3C) = 0;
            }
            t->unk9A = FIELD(t, s16, 0x9C);
        } else if (func_005B4A70(t, (f32 *)(frame + 0x40), (f32 *)(frame + 0x60), 0, 100.0f) != 0) {
            temp_v0_4 = FIELD(t, s16, 0x9C);
            if (temp_v0_4 != 0) {
                if (temp_v0_4 >= 0) {
                    var_v0 = D_0023BF7C * 0x555;
                } else {
                    var_v0 = D_0023BF7C * -0x555;
                }
            } else {
                func_003405D0(300.0f, (f32 *)(frame + 0x50), (const f32 *)(frame + 0x40));
                func_003404F0((f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) (frame + 0x60)));
                if ((s16)((s16)((func_00346C50(t->pos, (const f32 *)(frame + 0x50)) - t->rot[1]))) >= 0) {
                    var_v0 = D_0023BF7C * 0x555;
                } else {
                    var_v0 = D_0023BF7C * -0x555;
                }
            }
            t->unk9A = var_v0;
            FIELD(t, s16, 0xD3C) = (s16)(4 / (s32)D_0023BF7C);
        } else {
            temp_f2 = t->unkC44[0] - t->pos[0];
            temp_f0 = t->unkC44[2] - t->pos[2];
            if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 125.0f) {
                t->unkC9A = (s8)t->unkC9B;
                t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, -1, t->rot[1]);
            }
            t->unk9A = func_006034E0((s16)(s16)func_00346C50(t->pos, t->unkC44), t->unkBDC);
            FIELD(t, s16, 0xD3C) = 0;
        }
        if (t->unk9A > 0) {
            var_s0 = 2;
        } else if (t->unk9A < 0) {
            var_s0 = 1;
        }
        t->rot[1] += t->unk9A;
        FIELD(t, s16, 0x9C) = (s16)t->unk9A;
        if (var_s0 != 0) {
            if ((s8)var_s0 == 1) {
                t->rot[2] += 0x400;
                if (t->rot[2] >= 0x2000) {
                    t->rot[2] = 0x2000;
                }
            } else {
                t->rot[2] -= 0x400;
                if (t->rot[2] < -0x1FFF) {
                    t->rot[2] = -0x2000;
                }
            }
        } else {
            temp_v0_7 = t->rot[2];
            if (temp_v0_7 > 0) {
                t->rot[2] = temp_v0_7 - 0x400;
                if (t->rot[2] <= 0) {
                    goto block_39;
                }
            } else {
                t->rot[2] = temp_v0_7 + 0x400;
                if (t->rot[2] >= 0) {
block_39:
                    t->rot[2] = 0;
                }
            }
        }
        var_s0_2 = 0;
        if (t->unk4 != 0) {
            temp_f2_2 = t->pos[1];
            if (!((*D_0047092C - 100.0f) <= temp_f2_2)) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
                var_s0_2 = 1;
            } else if ((*D_0047092C - 20.0f) < temp_f2_2) {
                func_00340560(t->pos, t->pos, &t->unkCC);
            }
        } else {
            temp_f2_3 = FIELD(t, f32, 0xD28);
            temp_f3 = t->pos[1];
            if ((200.0f + temp_f2_3) <= temp_f3) {
                if (!((200.0f + FIELD(temp_s1, f32, 0x3C)) < temp_f3)) {
                    goto block_49;
                }
                if ((250.0f + temp_f2_3) <= temp_f3) {
                    func_00340560(t->pos, t->pos, &t->unkCC);
                }
            } else {
block_49:
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
                var_s0_2 = 1;
            }
        }
        if (var_s0_2 != 0) {
            t->rot[0] -= 0x400;
            if (t->rot[0] < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            t->rot[0] += 0x400;
            if (t->rot[0] >= 0) {
                t->rot[0] = 0;
            }
        }
        func_0055C030(t, 1.0f);
        t->unk10--;
        if (t->unk10 <= 0) {
            t->unk10 = 0xB4;
            if (func_001ADEF0(1) & 0xFFFF & 0xF) {
                func_005AD5B0(t, 2);
            }
        }
        if (func_00604000(t, 0xFA) != 0) {
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#endif
#endif

/* Moved to where another console has it. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B1E70(Thing *t) {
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
        MOTION(t, 7, 20.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pull.step, t->pos);
        t->rot[1] += t->pull.turn;
        t->pull.time--;
        if (t->pull.time <= 0) {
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B1E70(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 0x14;
        t->pull.step[0] /= (f32)t->pull.time;
        t->pull.step[1] /= (f32)t->pull.time;
        t->pull.step[2] /= (f32)t->pull.time;
        t->pull.turn = (s16)((s16)t->pull.turn / (s16)t->pull.time);
        func_005B4600(t, 7, 20.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pull.step), (const f32 *)((Vec3 *) t->pos));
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
#endif

/* ---- 2: at someone ---- */

void func_005B2000(Thing *t) {
    D_006D7FE8[t->act[1]](t);
}

/* It gets ready in the air, turned to them. */
#define AIMS(t) \
    case 1: \
        (t)->unkC82 = 1; \
        (t)->pos[1] += (t)->unkD0; \
        if ((t)->unk4 != 0 && D_0047092C[0] - 20.0f <= (t)->pos[1]) { \
            (t)->pos[1] = D_0047092C[0] - 20.0f; \
        } \
        (t)->rot[1] += func_006034E0((t)->unkBD8, (t)->unkBDC); \
        func_0055C030(t, 1.0f); \
        if (--(t)->unkE < 0) { \
            (t)->act[2]++; \
            MOTION(t, 10, 0.0f) \
        } \
        break;

/* Down at them: the speed, from where they are. */
#define DIVES(t, bone) \
    (t)->act[2]++; \
    func_00340410(v, &FIELD(BONES(who)[bone], f32, 0x30), (t)->pos); \
    func_003405D0(20.0f / func_00341860(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]), WORK(t)->vel, v); \
    *(Vec3 *)v = *(Vec3 *)&FIELD(BONES(who)[11], f32, 0x30); \
    func_00346CD0(way, (t)->pos, v); \
    (t)->rot[1] = way[1]; \
    (t)->rot[0] = way[0]; \
    if (way[0] < 0) { \
        (t)->rot[0] = 0x10000 - (t)->rot[0]; \
    }

/* Not under the floor. */
#define ON_FLOOR(t) \
    y = func_005B2B40(t); \
    if (!(y < (t)->pos[1])) { \
        (t)->pos[1] = y; \
    }

/* It pulls out of the dive. */
#define PULLS_OUT(t) \
    (t)->act[2]++; \
    HURT(t) |= 1; \
    (t)->unkE = 10 / SKIP; \
    func_003405D0(1.0f / ((t)->unkE + 1), &(t)->unkCC, WORK(t)->vel); \
    SPIN(t) = (f32)-(t)->rot[0] / (t)->unkE;

#define LEVELS_OUT(t) \
    func_003404F0((t)->pos, (t)->pos, WORK(t)->vel); \
    func_003404F0(WORK(t)->vel, WORK(t)->vel, &(t)->unkCC); \
    ON_FLOOR(t) \
    (t)->rot[0] += SPIN(t); \
    (t)->unkE--; \
    if ((t)->unkE <= 0) { \
        (t)->act[2]++; \
        (t)->rot[0] = 0; \
        func_005B47E0((Vec3 *)&(t)->unkCC, 0.0f, D_00239D7C, 0.0f); \
        func_005B47E0((Vec3 *)WORK(t)->vel, 0.0f, 0.0f, 0.0f); \
        MOTION(t, 12, 0.0f) \
    } \
    break;

#define TURNS_BACK(t) \
    case 5: \
        func_003404F0((t)->pos, (t)->pos, WORK(t)->vel); \
        func_003404F0(WORK(t)->vel, WORK(t)->vel, &(t)->unkCC); \
        ON_FLOOR(t) \
        if ((s8)func_0055C030(t, 1.0f) == 1) { \
            (t)->rot[1] += 0x8000; \
            MOTION(t, 7, 20.0f) \
            func_005B4140(t, 1, 8); \
        } \
        break;

/* Swoops at their head and past. */
#ifdef NON_MATCHING   /* first draft */
void func_005B2020(Thing *t) {
    DrawObjFull *who = t->target;
    f32 v[4];
    f32 normal[4];
    f32 hit[4];
    s16 way[4];
    f32 y;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->rot[2] = 0;
        t->rot[0] = 0;
        t->unkE = 30 / SKIP;
        t->unkD0 = 4.0f;
        MOTION(t, 9, 0.0f)
        break;
    AIMS(t)
    case 2:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            DIVES(t, 11)
            MOTION(t, 11, 0.0f)
            HURT(t) &= ~1;
            func_005A9960(t, 0x10, 1);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        ON_FLOOR(t)
        if (func_005780F0(t) != 0) {
            PULLS_OUT(t)
        } else if (t->pos[1] <= FIELD(BONES(who)[21], f32, 0x34) || func_005B4A70(t, normal, hit, 0, 70.0f) != 0) {
            PULLS_OUT(t)
            MOTION(t, 13, 0.0f)
        }
        break;
    case 4:
        LEVELS_OUT(t)
    TURNS_BACK(t)
    }
}
#endif

/* Swoops at them to catch hold. */
#ifdef NON_MATCHING   /* first draft */
void func_005B25E0(Thing *t) {
    DrawObjFull *who = t->target;
    f32 v[4];
    f32 normal[4];
    f32 hit[4];
    s16 way[4];
    f32 y;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->rot[2] = 0;
        t->rot[0] = 0;
        t->unkE = 30 / SKIP;
        t->unkD0 = 4.0f;
        MOTION(t, 9, 0.0f)
        break;
    AIMS(t)
    case 2:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            DIVES(t, 21)
            MOTION(t, 11, 0.0f)
            t->unkB1E = 0;
            HURT(t) &= ~1;
            func_005A9960(t, 0x11, 1);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        ON_FLOOR(t)
        if (t->unkB1E == 1) {
            if (func_005B2EF0(t) != 0) {
                func_005B4140(t, 2, 2);
            }
        } else if (t->pos[1] <= FIELD(BONES(who)[21], f32, 0x34) || func_005B4A70(t, normal, hit, 0, 70.0f) != 0) {
            PULLS_OUT(t)
            MOTION(t, 13, 10.0f)
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        LEVELS_OUT(t)
    TURNS_BACK(t)
    }
}
#endif

/* How high the floor under it is (-1: none). */
f32 func_005B2B40(Thing *t) {
    u8 kind;
    Vec3 to;

    to.x = 0.0f;
    to.y = -3000;
    to.z = 0.0f;
    func_003404F0(&to.x, &to.x, t->pos);
    if (func_0054D4F0(t->pos, &to.x, 0xFF, 0x81) == 1) {
        return func_005E5B40(t->pos, &kind, 0xFF);
    }
    return -1.0f;
}

/* Holds on and pecks, three times unless it is shaken off. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B2BD0(Thing *t) {
    DrawObjFull *who = t->target;
    f32 at[4];
    f32 ofs[3];

    if (who == NULL) {
        return;
    }
    if (who->unk54F != 0xB0 && t->act[2] >= 2 && t->act[2] < 4) {
        func_005B4140(t, 1, 8);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk10 = 60 / SKIP;
        break;
    case 1:
        if (who->unk54F == 0xB0) {
            t->act[2]++;
            t->unkC = 3;
            func_0062F740(who, 21, at);
            ofs[0] = 32.0f * func_003400C0(t->rot[1]);
            ofs[1] = -12.0f;
            ofs[2] = 32.0f * func_00340100(t->rot[1]);
            func_00340560(t->pos, at, ofs);
            t->rot[0] = 0;
            t->unkE = 2;
            MOTION(t, 14, 0.0f)
            func_005AD5B0(t, 1);
        } else {
            t->unk10--;
            if (t->unk10 <= 0) {
                func_005B4140(t, 1, 8);
            }
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->unkC--;
                if (t->unkC <= 0 || (t->unkC < 2 && t->unkB1E == 4)) {
                    t->act[2] += 2;
                    who->unkB1E = 99;
                    MOTION(t, 15, 0.0f)
                } else {
                    t->act[2]++;
                    MOTION(t, 9, 0.0f)
                    func_005AD5B0(t, 1);
                }
            }
        }
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->act[2] = 2;
            t->unkE = 2;
            MOTION(t, 14, 0.0f)
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            MOTION(t, 7, 20.0f)
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B2BD0(Thing *t) {
    u8 frame[0x50];
    f32 temp_f0;
    s32 var_v1;
    u8 temp_a3;

    u8 *temp_s0;

    temp_s0 = t->target;
    t->unkC94 |= 0x2000;
    if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
        if ((t->act[2] >= 2) && (t->act[2] < 4)) {
            func_005B4140(t, 1, 8);
            t->unkC94 &= ~0x2000;
        }
    }
    temp_a3 = t->act[2];
    switch (temp_a3) {
    case 0:
        t->act[2] = temp_a3 + 1;
        t->unk10 = (s16)(0x3C / (s32)D_0023BF7C);
        break;
    case 1:
        if (FIELD(temp_s0, u8, 0x54B) == 0xB0) {
            t->act[2] = temp_a3 + 1;
            t->unkC = 3;
            func_0062F740((DrawObjFull *) temp_s0, 0x15, (f32 *)(frame + 0x40));
            FIELD(frame, f32, 0x30) = 32.0f * func_003400C0(t->rot[1]);
            temp_f0 = func_00340100(t->rot[1]);
            FIELD(frame, s32, 0x34) = 0xC1400000;
            FIELD(frame, f32, 0x38) = 32.0f * temp_f0;
            func_00340560(t->pos, (const f32 *)(frame + 0x40), (const f32 *)(frame + 0x30));
            t->rot[0] = 0;
            t->unkE = 2;
            func_005B4600(t, 0xE, 0.0f);
            func_0055C4E0(t);
            func_005AD5B0(t, 1);
            return;
        }
        t->unk10--;
        if (t->unk10 <= 0) {
            func_005B4140(t, 1, 8);
            var_v1 = t->unkC94 & ~0x2000;
block_26:
            t->unkC94 = var_v1;
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->unkC -= 1;
                if ((t->unkC <= 0) || ((t->unkC < 2) && (t->unkB1E == 4))) {
                    t->act[2] += 2;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    func_005B4600(t, 0xF, 0.0f);
                    func_0055C4E0(t);
                    return;
                }
                t->act[2] += 1;
                func_005B4600(t, 9, 0.0f);
                func_0055C4E0(t);
                func_005AD5B0(t, 1);
            }
        }
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->act[2] = 2;
            t->unkE = 2;
            func_005B4600(t, 0xE, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            func_005B4600(t, 7, 20.0f);
            func_0055C4E0(t);
            func_005B4140(t, 1, 8);
            var_v1 = t->unkC94 & ~0x2000;
            goto block_26;
        }
        break;
    }
}
#endif
#endif

/* Who it has caught (its wound notes say): 1 if there is one. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005B2EF0(Thing *t) {
    extern u8 D_003E8230[][0x1170];
    void *who;

    switch (FIELD(t, u8, 0x117)) {
    case 0:
        who = &D_00476DD0[FIELD(t, u8, 0x118)];
        break;
    case 1:
        who = D_003E8230[FIELD(t, u8, 0x118)];
        break;
    default:
        who = NULL;
        break;
    }
    if (who == NULL) {
        t->unkB1E = 0;
        return 0;
    }
    t->unkC26 = t->unkB1D;
    t->unkB24 = who;
    t->target = who;
    return 1;
}
#endif

/* ---- 3: hit ---- */

void func_005B2F90(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006D8000[t->act[1]](t);
}

#define NEXT_AT_END(t, n, motion) \
    case n: \
        if ((s8)func_0055C030(t, 1.0f) > 0) { \
            (t)->act[2]++; \
            func_005B4600(t, motion, 0.0f); \
        } \
        break;

#define FLIES_AT_END(t, n) \
    case n: \
        if ((s8)func_0055C030(t, 1.0f) > 0) { \
            MOTION(t, 7, 20.0f) \
            func_005B4140(t, 1, 8); \
        } \
        break;

/* On the ground, a little. */
void func_005B2FE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x10, 0.0f);
        break;
    FLIES_AT_END(t, 1)
    }
}

/* On the ground, over on its back. */
void func_005B3090(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x18, 0.0f);
        break;
    NEXT_AT_END(t, 1, 0x14)
    NEXT_AT_END(t, 2, 0x16)
    FLIES_AT_END(t, 3)
    }
}

/* In the air, a little: thrown the way of the shot, and back. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B31D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        WORK(t)->vel[0] = 1.5f * SKIP;
        func_005B4600(t, 0x12, 0.0f);
        break;
    case 1:
        t->pos[0] += WORK(t)->vel[0] * func_003400C0(WORK(t)->hitFrom);
        t->pos[2] += WORK(t)->vel[0] * func_00340100(WORK(t)->hitFrom);
        if (!(t->layers[0].unk0 < t->layers[0].unk4 / 2.0f)) {
            WORK(t)->vel[0] = -1.5f * SKIP;
        }
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            MOTION(t, 7, 20.0f)
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B31D0(Thing *t) {
    f32 var_f0;
    f32 var_f0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if ((s32)D_0023BF7C >= 0) {
            var_f0 = (f32)D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        FIELD(t, f32, 0xD18) = (f32)(1.5f * var_f0);
        func_005B4600(t, 0x12, 0.0f);
        break;
    case 1:
        t->pos[0] += FIELD(t, f32, 0xD18) * func_003400C0(FIELD(t, s16, 0xD24));
        t->pos[2] += FIELD(t, f32, 0xD18) * func_00340100(FIELD(t, s16, 0xD24));
        if (!(t->layers[0].unk0 < (t->layers[0].unk4 / 2.0f))) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            FIELD(t, f32, 0xD18) = (f32)(-1.5f * var_f0_2);
        }
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            func_0055C4E0(t);
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#endif
#endif

/* In the air: falls, onto the floor or catching itself. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B3360(Thing *t) {
    f32 y;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0x19, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 16.0f)) {
            t->act[2]++;
            func_005B47E0((Vec3 *)WORK(t)->vel, 0.0f, -8.0f, 0.0f);
            func_005B47E0((Vec3 *)&t->unkCC, 0.0f, D_00239E48, 0.0f);
            t->unkE = 30 / SKIP;
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        func_003404F0(WORK(t)->vel, WORK(t)->vel, &t->unkCC);
        func_0055C030(t, 1.0f);
        if (!(17.0f + WORK(t)->floor < t->pos[1])) {
            t->act[2]++;
            func_005B4600(t, 0x14, 0.0f);
            break;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_005B4140(t, 1, 11);
        }
        break;
    case 3:
        func_003404F0(t->pos, t->pos, WORK(t)->vel);
        func_003404F0(WORK(t)->vel, WORK(t)->vel, &t->unkCC);
        y = WORK(t)->floor;
        if (!(y <= t->pos[1])) {
            t->pos[1] = y;
        }
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 0;
            t->pos[1] = y;
            func_005B4600(t, 0x16, 0.0f);
        }
        break;
    FLIES_AT_END(t, 4)
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B3360(Thing *t) {
    f32 temp_f20;
    u8 *temp_a0_2;
    u8 *temp_a0_4;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x19, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 16.0f)) {
            t->act[2] += 1;
            func_005B47E0((Vec3 *) &t->pushA.unk2[6], 0.0f, -8.0f, 0.0f);
            func_005B47E0((Vec3 *) &t->unkCC, 0.0f, D_00239E48, 0.0f);
            t->unkE = (s16)(0x1E / (s32)D_0023BF7C);
        }
        break;
    case 2:
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        temp_a0_2 = &t->pushA.unk2[6];
        func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &t->unkCC));
        func_0055C030(t, 1.0f);
        if (!((17.0f + FIELD(t, f32, 0xD28)) < t->pos[1])) {
            t->act[2] += 1;
            func_005B4600(t, 0x14, 0.0f);
            return;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_005B4140(t, 1, 0xB);
        }
        break;
    case 3:
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        temp_a0_4 = &t->pushA.unk2[6];
        func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) &t->unkCC));
        temp_f20 = FIELD(t, f32, 0xD28);
        if (!(temp_f20 <= t->pos[1])) {
            t->pos[1] = temp_f20;
        }
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            t->unkBA5 = 0;
            t->pos[1] = temp_f20;
            func_005B4600(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            func_0055C4E0(t);
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#endif
#endif

/* Killed on the ground. */
#ifndef VERSION_F2
void func_005B35E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x11, 0.0f);
        break;
    NEXT_AT_END(t, 1, 0x14)
    NEXT_AT_END(t, 2, 0x17)
    case 3:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005B4140(t, 4, 0);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A074[][0x60];

void func_005B35E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x11, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            func_005B4600(t, 0x14, 0.0f);
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            func_005B4600(t, 0x17, 0.0f);
        }
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (*D_0071A074[t->set] == 1) {
                func_005B4140(t, 4, 1);
                return;
            }
            func_005B4140(t, 4, 0);
        }
        break;
    }
}
#endif

/* Killed in the air: falls, out of sight if there is no floor. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B3700(Thing *t) {
    Vec3 to;
    f32 y;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0x13, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 16.0f)) {
            t->act[2]++;
            func_005B47E0((Vec3 *)WORK(t)->vel, 0.0f, D_00239E48, 0.0f);
            func_005B47E0((Vec3 *)&t->unkCC, 0.0f, -8.0f, 0.0f);
            to.x = 0.0f;
            to.y = -2000.0f;
            to.z = 0.0f;
            func_003404F0(&to.x, &to.x, t->pos);
            if (func_0054D4F0(t->pos, &to.x, 0xFF, 0x81) == 1) {
                WORK(t)->below = WORK(t)->floor;
                t->unkE = 1;
            } else {
                WORK(t)->below = WORK(t)->floor - 2000.0f;
                t->unkE = 0;
            }
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, &t->unkCC);
        func_003404F0(&t->unkCC, &t->unkCC, WORK(t)->vel);
        if (!(17.0f + WORK(t)->below < t->pos[1])) {
            t->act[2]++;
            func_005B4600(t, 0x14, 0.0f);
        }
        func_0055C030(t, 1.0f);
        break;
    case 3:
        func_003404F0(t->pos, t->pos, &t->unkCC);
        func_003404F0(&t->unkCC, &t->unkCC, WORK(t)->vel);
        y = WORK(t)->below;
        if (!(y <= t->pos[1])) {
            t->pos[1] = y;
        }
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 0;
            t->pos[1] = y;
            func_005B4600(t, 0x17, 0.0f);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005B4140(t, 4, 0);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005B8F80(u8 *arg0);

void func_005B3700(Thing *t) {
    u8 frame[0x30];
    Vec3 v;
    f32 temp_f1;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x13, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 16.0f)) {
            t->act[2] += 1;
            func_005B47E0((Vec3 *) &t->pushA.unk2[6], 0.0f, D_00239E48, 0.0f);
            func_005B47E0((Vec3 *) &t->unkCC, 0.0f, -8.0f, 0.0f);
            if (t->unk174 != 0xFF) {
                FIELD(t, f32, 0xD2C) = (f32)FIELD(t, f32, 0xD28);
                t->unkE = 1;
                FIELD(&v.x, f32, 0) = t->pos[0];
                FIELD(&v.x, f32, 4) = (f32)t->pos[1];
                FIELD(&v.x, f32, 8) = (f32)t->pos[2];
                v.y += 500.0f;
                FIELD(t, f32, 0xD40) = func_005E5B40(&v.x, (frame + 0x2F), 0x81);
                if (FIELD(frame, u8, 0x2F) == 0x81) {
                    t->unkC = 1;
                    return;
                }
            } else {
                FIELD(t, f32, 0xD2C) = (f32)(FIELD(t, f32, 0xD28) - 2000.0f);
                t->unkE = 0;
                return;
            }
        } else {
        }
        break;
    case 2:
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        func_003404F0((f32 *)((Vec3 *) &t->unkCC), (const f32 *)((Vec3 *) &t->unkCC), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        if (!((17.0f + FIELD(t, f32, 0xD2C)) < t->pos[1])) {
            t->act[2] += 1;
            func_005B4600(t, 0x14, 0.0f);
        }
        func_0055C030(t, 1.0f);
        F2_func_005B8F80((u8 *) t);
        break;
    case 3:
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        func_003404F0((f32 *)((Vec3 *) &t->unkCC), (const f32 *)((Vec3 *) &t->unkCC), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        temp_f1 = FIELD(t, f32, 0xD2C);
        if (!(temp_f1 <= t->pos[1])) {
            t->pos[1] = temp_f1;
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            t->unkBA5 = 0;
            t->pos[1] = FIELD(t, f32, 0xD2C);
            func_005B4600(t, 0x17, 0.0f);
        }
        F2_func_005B8F80((u8 *) t);
        break;
    case 4:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            if (*D_0071A074[t->set] == 1) {
                func_005B4140(t, 4, 1);
                return;
            }
            func_005B4140(t, 4, 0);
        }
        break;
    }
}
#endif
#endif

/* ---- 4: dead ---- */

void func_005B3980(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023A930[t->act[1]](t);
}

void func_005B39C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0x15, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        MOTION(t, 0x15, 0.0f)
        break;
    }
}

/* ---- 5: not there yet, or no more ---- */

void func_005B3A60(Thing *t) {
    D_006D8020[t->act[1]](t);
}

/* Until its set is wanted, then flies round in a circle. */
void func_005B3A80(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            MOTION(t, 7, 20.0f)
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->rot[1] += (s16)((s8)t->unkBAC[5] << 8);
        break;
    }
}

/* Until its set is wanted, then comes in after a while (and an event flag is set). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B3B70(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_005B4600(t, 0, 0.0f);
        break;
    case 1:
        t->unkC82 = 1;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / SKIP;
            t->visible = 1;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        t->unkC82 = 1;
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = 10;
            if (!BIT(D_0048AD90, t->unkBAC[5])) {
                func_005403E0(t->unkBAC[5], 1);
            }
            MOTION(t, 7, 20.0f)
            t->unkC2B = 0;
            func_00602250(t->unkC44, func_006022A0(t->pos, -1));
            func_00576690(t, 0x1E);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];

void func_005B3B70(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_005B4600(t, 0, 0.0f);
        break;
    case 1:
        t->unkC82 = 1;
        t->visible = 0;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)((s16)(s64)FIELD((D_0071A071 + (t->set * 0x60)), u8, 0) * 0x3C) / (s32)D_0023BF7C);
            t->visible = 1;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        t->unkC82 = 1;
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2] += 1;
            t->visible = 1;
            t->unkE = 0xA;
            if (!(D_0048AD90[(s32)t->unkBAC[5] >> 5] & (1 << (t->unkBAC[5] & 0x1F)))) {
                func_005403E0((s32)t->unkBAC[5], 1);
            }
            func_005B4600(t, 7, 20.0f);
            func_0055C4E0(t);
            t->unkC2B = 0;
            func_00602250(t->unkC44, func_006022A0(t->pos, -1) & 0xFF);
            func_00576690(t, 0x1E);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            func_005B4140(t, 1, 8);
        }
        break;
    }
}
#endif
#endif

/* Gone for good. */
void func_005B3DA0(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    t->unkC2B = 3;
    D_0071A030[t->set].unk2A = 3;
}

/* ---- what it does next ---- */

#define THEN(t) \
    func_005B41C0(t); \
    (t)->unkC36 = 1;

/* Sitting: another thing of its kind's three, or it comes down to sit. */
#ifdef NON_MATCHING   /* first draft */
void func_005B3E00(Thing *t) {
    s8 i;

    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->unkBA0 = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (rnd() & 1) + 1) % 3)];
            break;
        }
    } else {
        t->unkBA0 = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    THEN(t)
}
#endif

/* Startled: off it goes, unless they aren't noticed enough. */
#ifdef NON_MATCHING   /* first draft */
void func_005B3F70(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    ACT_WAS(t)
    if (t->unk12 == 0 && t->unkBF8[(u8)t->unkC25 * 10 + t->unkC26] < 0xFA) {
        func_005B3E00(t);
        return;
    }
    t->unkBA0 = 7;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[3] = 0;
    t->act[2] = 0;
    THEN(t)
}
#endif

/* Circling: at them, if they can be got at. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B4030(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk12 != 0) {
        t->act[0] = 1;
        t->act[1] = 10;
    } else if ((who->unkBA0 & GAME(0x02000178, 0x81C8)) || FIELD(who, u8, 8) == 5) {
        t->act[0] = 1;
        t->act[1] = 8;
    } else if (func_00603640(t, who, 0x10000, 800.0f, 10) == 0) {
        t->act[0] = 1;
        t->act[1] = 8;
    } else if ((rnd() & 0xF) < 10) {
        t->act[0] = 2;
        t->act[1] = 0;
    } else {
        t->act[0] = 2;
        t->act[1] = 1;
    }
    THEN(t)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B4030(Thing *t) {
    u8 var_v0;

    u8 *temp_a1;

    temp_a1 = t->target;
    if (temp_a1 != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk12 != 0) {
            var_v0 = 0xA;
            t->act[0] = 1;
            goto block_11;
        }
        if ((FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) || (FIELD(temp_a1, s32, 0xBB8) & 0x8DC8)) {
            var_v0 = 8;
            t->act[0] = 1;
            goto block_11;
        }
        if (func_00603640(t, temp_a1, 0x10000, 800.0f, 0xA) == 0) {
            var_v0 = 8;
            t->act[0] = 1;
            goto block_11;
        }
        if ((func_001ADEF0(1) & 0xFFFF & 0xF) < 0xA) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            var_v0 = 1;
            t->act[0] = 2;
block_11:
            t->act[1] = var_v0;
        }
        func_005B41C0(t);
        t->unkC36 = 1;
    }
}
#endif
#endif

#ifndef VERSION_F2
void func_005B4140(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    THEN(t)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B4140(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B41C0(t);
    t->unkC36 = ((act & 0xFF) == 0xA) ? 0x20 : 1;
}
#endif

void func_005B4190(Thing *t) {
    if (t->target != NULL && t->act[0] == 1) {
        if (t->act[2] == 0) { return; }
    }
}

/* How long the new action goes on. */
#ifdef NON_MATCHING   /* registers */
void func_005B41C0(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 8:
            t->unkE = (RANDOM(9) + 2) * 60 / SKIP;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
    func_005B4190(t);
}
#endif

void func_005B4530(Thing *t, u8 how);
void func_005B45C0(Thing *t);
s16 func_00603990(Thing *t, u8 *o);

/* It is hit. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005B42A0(Thing *t) {
    DrawObjFull *by = func_00605D80(t);
    s32 r;
    u8 dead;

    t->unk11C = by;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (by != NULL && (by->type == 0 || by->type == 1)) {
            by->unkB1E = 6;
        }
    }
    WORK(t)->hitFrom = func_00603990(t, (u8 *)by);
    D_006F74F0[FIELD(t, u8, 0x141)](t, 5);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(by);
    }
    r = func_0060F0C0(t, by, 100) & 0xFF;
    if (r == 2) {
        r = 0;
    }
    dead = r;
    if (dead == 1) {
        func_001B79B0(t, 7, 0);
    }
    ACT_WAS(t)
    t->unk1A8 = D_0023AC68[0];
    t->rot[2] = 0;
    t->rot[0] = 0;
    func_005AD5B0(t, 0);
    switch (t->act[0]) {
    case 2:
        if (t->unkB24 != NULL) {
            ((DrawObjFull *)t->unkB24)->unkB1E = 6;
        }
        func_00635610(t);
        HURT(t) |= 1;
        if (r != 0) {
            func_005B45C0(t);
        } else {
            func_005B4530(t, FIELD(t, u8, 0x140));
        }
        break;
    case 3:
        if (r != 0 && t->act[1] != 6 && t->act[1] != 7) {
            func_005B45C0(t);
        } else {
            func_005777B0(D_0023A928, WORK(t));
        }
        break;
    case 4:
        func_005777B0(D_0023A928, WORK(t));
        break;
    default:
        if (r != 0) {
            func_005B45C0(t);
        } else {
            func_005B4530(t, FIELD(t, u8, 0x140));
        }
        break;
    }
    if (dead == 1) {
        func_00577CA0(t, D_0071A030[t->set].unk44 == 1);
        D_0071A030[t->set].unk45 = 1;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00249C68;

s32 func_005B42A0(Thing *t) {
    DrawObjFull *temp_v0;
    s32 var_s0;

    u8 temp_v0_2;

    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    FIELD(t, s32, 0xD24) = func_00603990(t, (u8 *) temp_v0);
    D_006F74F0[t->pad140[1]](t, 5);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_s0 = func_0060F0C0(t, temp_v0, 0x64) & 0xFF;
    if (var_s0 == 2) {
        var_s0 = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unk1A8 = (u8 *) F2_D_00249C68;
    t->rot[2] = 0;
    t->rot[0] = 0;
    func_005AD5B0(t, 0);
    switch (t->act[0]) {
    case 2:
        if (t->unkB24 != NULL) {
            FIELD(t->unkB24, s8, 0xB36) = 6;
        }
        func_00635610(t);
        t->parts[0x21] |= 1;
        if (var_s0 != 0) {
            func_005B45C0(t);
        } else {
            func_005B4530(t, t->pad140[0]);
        }
        break;
    case 3:
        if (var_s0 != 0) {
            if ((t->act[1] == 6) || (t->act[1] == 7)) {
                func_005777B0(D_0023A928, &t->padCD0[8]);
            } else {
                func_005B45C0(t);
            }
        } else {
            func_005777B0(D_0023A928, &t->padCD0[8]);
        }
        break;
    case 4:
        func_005777B0(D_0023A928, &t->padCD0[8]);
        break;
    default:
        if (var_s0 != 0) {
            func_005B45C0(t);
        } else {
            func_005B4530(t, t->pad140[0]);
        }
        break;
    }
    if ((var_s0 & 0xFF) == 1) {
        func_001B79B0(t, 7, 0);
        func_00577CA0(t, *D_0071A074[t->set] == 1);
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
    }
    return 1;
}
#endif
#endif

/* Hit, how hard: on the ground or in the air. */
void func_005B4530(Thing *t, u8 how) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (how) {
    case 0:
        if (t->unkBA5 != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA5 != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA5 != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* Killed. */
void func_005B45C0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 7;
    } else {
        t->act[1] = 6;
    }
}

/* Starts a motion, blended in by what it is doing. */
#ifdef NON_MATCHING   /* a dead 5 in the default case */
#ifndef VERSION_F2
void func_005B4600(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 == motion) {
        return;
    }
    if (t->act[0] == 0) {
    } else if (t->act[0] == 1) {
        if (t->act[1] == 11) {
            blend = -5.0f * SKIP;
        } else {
            blend = 5.0f * SKIP;
        }
    }
    func_00578150(t, motion, start, blend);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);

void func_005B4600(Thing *t, s32 motion, f32 start) {
    f32 var_f0;
    f32 var_f0_2;

    f32 var_f13;

    var_f13 = 0.0f;
    if (t->unk520 != motion) {
        switch (t->act[0]) {
        case 0:
            break;
        case 1:
            if (t->act[1] == 0xB) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f13 = -5.0f * var_f0;
            } else {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_2 = (f32)D_0023BF7C;
                } else {
                    var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f13 = 5.0f * var_f0_2;
            }
            break;
        }
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), start, var_f13);
    }
}
#endif
#endif

/* Its wings: folded or spread, by the motion. */
#define WINGS(t, folded, spread) \
    (t)->parts[0] = folded; \
    (t)->parts[1] = spread;

void func_005B46E0(Thing *t) {
    switch ((u16)t->layers[0].frame) {
    case 0x96:
        if (t->layers[0].unk0 < 10.0f) {
            WINGS(t, 0, 1)
        } else {
            WINGS(t, 1, 0)
        }
        break;
    case 0x12C:
    case 0x12D:
        if (t->layers[0].unk0 < 1.0f) {
            WINGS(t, 0, 1)
        } else {
            WINGS(t, 1, 0)
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        WINGS(t, 0, 1)
        break;
    default:
        WINGS(t, 1, 0)
        break;
    }
}

/* Moves on as its motion does. */
#ifdef NON_MATCHING   /* the addresses of v's fields */
void func_005B47F0(Thing *t) {
    f32 v[3];
    f32 m[16];
    f32 s[16];

    func_0018F7C0(m);
    func_00340310(0, t->rot[1], 0, m);
    if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190CD0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(v, &FIELD(t, f32, 0x4E4), m);
    v[0] *= t->unkF0;
    v[1] *= t->unkF0;
    v[2] *= t->unkF0;
    vec_add(t->pos, v);
}
#endif

void func_005B48F0(s32 rx, s32 ry, s32 rz, f32 *m);
#ifdef NON_MATCHING   /* order of two moves */
void func_005B48F0(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = func_00191950(rx & 0xFFFF);
    f32 y = func_00191950(ry & 0xFFFF);

    func_001908A0(x, y, func_00191950(rz & 0xFFFF), m);
}
#endif

/* Its matrix, and its pushes. */
#ifdef NON_MATCHING   /* first draft */
void func_005B4970(Thing *t) {
    Vec3 v;
    f32 *m = t->mtx;

    func_0018F7C0(m);
    if (t->act[0] == 2) {
        func_00340210(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        func_005B48F0(t->rot[0], t->rot[1], t->rot[2], m);
    }
    func_001913A0((f32 *)&v, &t->unkD8, m);
    t->pos[0] += v.x + FIELD(t, f32, 0xE4);
    t->pos[1] += v.y + FIELD(t, f32, 0xE8);
    t->pos[2] += v.z + FIELD(t, f32, 0xEC);
    t->unkD8 = FIELD(t, f32, 0xDC) = FIELD(t, f32, 0xE0) = 0.0f;
    FIELD(t, f32, 0xE4) = FIELD(t, f32, 0xE8) = FIELD(t, f32, 0xEC) = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}
#endif

/* Is there a wall dist ahead of it (turned by turn)? Where, and which way it faces. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005B4A70(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist) {
    s32 kind;
    f32 at[4];
    f32 v[4];
    f32 to[4];
    f32 m[16];
    s16 ry = t->rot[1] + turn;
    s16 rx = t->rot[0];

    v[2] = dist;
    v[1] = 0.0f;
    v[0] = 0.0f;
    func_0018F7C0(m);
    func_00340210(rx, ry, 0, m);
    func_001913A0(to, v, m);
    func_003404F0(to, to, t->pos);
    if (func_005494C0(t->pos, to, at, v, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normal = *(Vec3 *)v;
        *(Vec3 *)hit = *(Vec3 *)at;
        return 1;
    }
    return 0;
}
#endif

/* Is it near enough where another console has it to be moved there? */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005B4B90(Thing *t) {
    if (t->pull.act[0] != 1) {
        return 0;
    }
    switch (t->pull.act[1]) {
    case 8:
    case 9:
    case 12:
    case 13:
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (func_00191690(t->pull.step) < 500.0f) {
            return 1;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005B4B90(Thing *t) {
    s32 var_v0;

    var_v0 = 0;
    if (t->pull.act[0] == 1) {
        if ((t->pull.act[1] != 0xD) && (t->pull.act[1] != 0xC) && (t->pull.act[1] != 9) && (t->pull.act[1] != 8)) {
            return 0;
        }
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (!(func_00191690(t->pull.step) < 500.0f)) {
            return 0;
        }
        var_v0 = 1;

        return var_v0;
    }
    return var_v0;
}
#endif
#endif

void func_005B4C40(Thing *t) {
    ACT(t, 1, 13)
}

/* The way a hit by o came from. */
s16 func_00603990(Thing *t, u8 *o) {
    return (s16)func_005796E0(t, (s8)o[3]) ^ -0x8000;
}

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

/* GAME.BIN: enemy kind 1 (D_006D7110; model 0): the lickers. They crawl on the floor (unkBA3 0), the walls (1) and
   the ceiling (2), and go from one to the next at the corners; they slash at who is near (2, 0), strike with the
   tongue (2, 1), or hang down from the ceiling and catch someone with it (2, 2 and 2, 3). */

typedef void (*LickerFn)(Thing *t);

/* Their own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 normal[3];      /* 0x28: of what it is on */
    f32 at[3];          /* 0x34: where it is on it */
    f32 turn[4];        /* 0x40: from upright to there (a quaternion) */
    f32 ceiling;        /* 0x50 */
    f32 floor;          /* 0x54 */
    s16 was;            /* 0x58: its motion before it came to a corner */
    u8 whole;           /* 0x5A: (its tongue isn't in anyone) */
    u8 lookStep;        /* 0x5B: 0 the head is still, 1 it goes, 2 back a little */
    s16 lookTime;       /* 0x5C: frames until it is there */
    s16 lookD[2];       /* 0x5E: a frame's turn */
    s16 look[2];        /* 0x62: how it is turned */
    s16 lookTo[2];      /* 0x66 */
} LickerWork;
#define WORK(t) ((LickerWork *)&(t)->padCD0[8])

extern LickerFn D_006DBBA0[];   /* the states, by action */
extern LickerFn D_006DBBC0[];   /* 1: about, by step */
extern LickerFn D_006DBC20[];   /* 2: at someone */
extern LickerFn D_006DBC30[];   /* 3: hit */
extern LickerFn D_006DBC50[];   /* 4: down */
extern LickerFn D_006DBC80[];   /* 5: not there yet, or no more */
extern u8 D_006DBC98[];
extern Vec3 D_006DBCB0[];       /* what it goes for by itself (event flags 0x85 to 0x87) */
extern Vec3 D_006DBCD8;
extern Vec3 D_006DBD50;
extern Vec3 D_006DBD60;
extern Vec3 D_006DBD70;
extern Vec3 D_006DBD80;
extern Vec3 D_006DBD90;
extern Vec3 D_006D5490;
extern Vec3 D_006D61F0;
extern Vec3 D_006D6200;
extern Vec3 D_006D6210;
extern Vec3 D_006D6220;
extern u8 D_0023AC30[8];
extern void *D_0023ACA4[];
extern void *D_0023ACA8[];
extern Vec4f *D_0023ACAC[];
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed walking, running, attacking */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern f32 D_0047092C[];        /* the ceiling */
extern u32 D_0048AD90[];        /* the event flags */
extern u8 D_00386310[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239CE4;          /* 0.0001 */
extern f32 D_00239CF0;          /* 0.3 */
extern f32 D_00239E14;          /* 0.001 */
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239E30;          /* 0.99999 */
extern f32 D_00239E80;          /* 31.3 */
extern f32 D_00239E84;          /* 1.3333 */
extern f32 D_00239E88;          /* 0.001 */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF440(s32 room);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_0018F980(f32 s, f32 *m);
void func_0018F9B0(Mat44 *m, f32 sx, f32 sy, f32 sz);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
f32 func_00191AD0(f32 x);
f32 func_00191AE0(f32 x);
void func_00191C20(f32 *q, f32 *m);
void func_00191D30(const f32 *a, const f32 *b, f32 *out);
void func_00192C00(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_00543410(DrawObjFull *o, f32 speed);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 func_0055BE60(DrawObjFull *o, u16 layer, f32 speed);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C3D0(Thing *t, void *bones);
void func_0055C4E0(Thing *t);
void func_0055CB30(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void func_0055CB70(void *t, u32 motion, u16 layer, f32 start, s32 which);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577BC0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
ret_u8 func_00579740(Thing *t, s8 who);
f32 func_00579AD0(Thing *t, DrawObjFull *who);
s32 func_00579C10(Thing *t);
s8 func_00579C60(Thing *t);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005AD890(Thing *t, s8 *wait);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s16 func_005F36F0(Thing *t);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
void func_006031B0(Thing *t);
s16 func_00603260(Thing *t, u8 n);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
void func_0060E190(Thing *t, s32 how, s8 node);
void func_0060E2D0(Thing *t, s32 a);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

void func_00577D80(const f32 *a, const f32 *b, f32 *q);
void func_00577E00(f32 *q, const f32 *n, s8 on);
void func_00577F80(Thing *t, const f32 *n);
void func_005EFCC0(Thing *t);
void func_005EFDD0(Thing *t);
s32 func_005F00B0(Thing *t);
void func_005F02B0(Thing *t);
void func_005F0440(Thing *t);
void func_005F05D0(Thing *t);
void func_005F0650(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F0730(Thing *t);
void func_005F0900(Thing *t);
s32 func_005F0B50(Thing *t);
void func_005F0EF0(Thing *t);
void func_005F10B0(Thing *t);
void func_005F11F0(Thing *t);
void func_005F15A0(Thing *t);
s32 func_005F1D90(Thing *t);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
void func_005F22D0(Thing *t);
void func_005F23E0(Thing *t);
s32 func_005F2650(Thing *t);
void func_005F2750(Thing *t, f32 drop, f32 up);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F28F0(Thing *t, const f32 *to);
u8 func_005F2C80(Thing *t, f32 speed);
void func_005F2D30(Thing *t);
void func_005F2DC0(Thing *t, s8 step);
void func_005F2F30(Thing *t);
void func_005F3060(Thing *t);
void func_005F3090(Thing *t, s8 how);
void func_005F3350(Thing *t, s16 *to);
s16 func_005F3570(Thing *t, const f32 *at);

#define SKIP        D_0023BF7C
#define SPEED(t, n) (D_006F4DC0[(t)->unkBA1][n])
#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define FALL(t)     (&FIELD(t, f32, 0xA8))  /* its speed as it falls */
#define ROOT(t)     (&FIELD(t, f32, 0x4E4)) /* how far its motion went */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define TONGUE(t)   ((Mat44 *)BONES(t)[28]->local)
#define WHO(t)      ((DrawObjFull *)(t)->target)
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
#define ANG(r)      ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
#define RAD(a)      (D_00239E18 * (f32)((a) & 0xFFFF) / 65536.0f)
#define ON_WALL(k)  (((k) & 1) && ((k) & 0x100000))    /* something it can go on */
#define TURNS(t, d, max) (t)->rot[1] += func_006034E0(d, max);
#define TO_NODE(t)  (s16)(func_00346C50((t)->pos, (t)->unkC44) - (t)->rot[1])
#define ACT12(t, a, b) \
    (t)->act[0] = (a); \
    (t)->act[1] = (b);

/* The motion for the floor and the walls, or for the ceiling. */
#define BY_SURFACE(t, low, high, start) \
    switch ((t)->unkBA3) { \
    case 0: \
        func_005F2810(t, low, start); \
        break; \
    case 1: \
        func_005F2810(t, low, start); \
        break; \
    case 2: \
        func_005F2810(t, high, start); \
        break; \
    }

/* The steps in between motions. */
#define BETWEEN(t) \
    case 10: \
    case 11: \
        func_005F2F30(t); \
        break;

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

/* Each frame. */
void func_005EAF10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EAF10(Thing *t) {
    DrawObjFull *who;
    s32 hit;

    WORK(t)->floor = t->unk170;
    if (t->unkBE8[0] == 0 && t->act[0] != 0) {
        WORK(t)->ceiling = D_0047092C[0];
        if (t->unkBA3 == 2) {
            t->pos[1] = WORK(t)->ceiling;
        }
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    who = t->target;
    if (who != NULL) {
        t->unkBD4 = func_00579AD0(t, who);
        t->unkBD8 = func_005F3570(t, who->unk38) - t->rot[1];
    }
    func_0060EB00(t);
    if (t->unk13F != 0) {
        hit = (u8)func_005F0B50(t);
        if (hit != 0) {
            if (hit == 1) {
                func_005F0900(t);
            }
            func_00576690(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DBBA0[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_005F0EF0(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (D_00306590.unk1A == 2) {
        func_005F23E0(t);
    }
    if (t->unkBA3 == 1) {
        t->unk54A |= 4;
    }
    func_006031B0(t);
    func_00577870(t, D_006DBC98, WORK(t));
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    if (t->act[0] == 1
        && (t->act[1] == 1 || t->act[1] == 0x11 || t->act[1] == 5 || t->act[1] < 7 || t->act[1] == 7
            || t->act[1] < 10 || t->act[1] == 0xB || t->act[1] == 0xC)
        && t->act[2] != 0) {
        /* (going along a wall, not back round the corner it came from) */
        if (!(t->unkBE8[1] == 0xF
              && ((t->unk520 == 0xA && !(ROOT(t)[0] < 0.0f)) || (t->unk520 == 0xB && ROOT(t)[0] <= 0.0f)))) {
            switch (t->unkBA3) {
            case 0:
                func_005F11F0(t);
                break;
            case 1:
                func_005F15A0(t);
                break;
            case 2:
                func_005F11F0(t);
                break;
            }
        }
    }
    if (t->unkBA3 == 2) {
        if (!(t->pos[1] <= WORK(t)->ceiling)) {
            t->pos[1] = WORK(t)->ceiling;
        }
    }
    if (t->act[1] != 0xF) {
        if (t->unkBA3 == 1) {
            if (t->pos[1] < 50.0f + WORK(t)->floor) {
                t->pos[1] = 50.0f + WORK(t)->floor;
            } else if (!(t->pos[1] <= WORK(t)->ceiling - 50.0f)) {
                t->pos[1] = WORK(t)->ceiling - 50.0f;
            }
        }
        func_005F10B0(t);
    }
    func_00576690(t, t->unkC36);
    func_001AF510();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_005FCD30(Thing *arg0);
void F2_func_005FF790(u8 *arg0);

void func_005EAF10(Thing *t) {
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f0;
    s32 temp_v1_3;
    s32 temp_v1;
    s32 var_v0;
    s32 temp_v1_2;
    s32 temp_v1_4;
    u8 *temp_s1;

    FIELD(t, f32, 0xD44) = (f32) t->unk170;
    if ((t->unkBE8[0] == 0) && (t->act[0] != 0)) {
        FIELD(t, f32, 0xD40) = (f32) *D_0047092C;
        if (t->unkBA3 == 2) {
            t->pos[1] = FIELD(t, f32, 0xD40);
        }
    }
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x2100;
    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        t->unkBD4 = func_00579AD0(t, (DrawObjFull *) temp_s1);
        t->unkBD8 = ((s16)(func_005F3570(t, (const f32 *)((u8 *)temp_s1 + 0x38)))) - t->rot[1];
    }
    func_0060EB00(t);
    if (t->unk13F != 0) {
        temp_v1 = F2_func_005FCD30(t) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_005F0900(t);
            }
            func_00576690(t, 2);
        }
    }
    if (t->hp <= 0) {
        var_v0 = t->unkC94 | 0x201;
    } else {
        var_v0 = t->unkC94 & ~0x201;
    }
    t->unkC94 = var_v0;
    t->unkC29 = t->unkBA3;
    ((s16 (*)(Thing *)) D_006DBBA0[t->act[0]])(t);
    F2_func_005FF790((u8 *)t);
    if (t->unkC82 == 0) {
        func_005F0EF0(t);
    } else {
        memset(t->unkC0, 0, 0xCU);
    }
    func_005F23E0(t);
    if (t->unkBA3 == 1) {
        t->unk54A |= 4;
    }
    func_006031B0(t);
    func_00577870(t, D_006DBC98, &t->padCD0[8]);
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    if ((t->act[0] == 1) && ((temp_v1_2 = t->act[1], (temp_v1_2 == 1)) || (temp_v1_2 == 0xE) || (temp_v1_2 == 5) || ((s32) temp_v1_2 < 7) || (temp_v1_2 == 7) || (temp_v1_2 == 9)) && (t->act[2] != 0)) {
        if (t->unkBE8[1] == 0xC) {
            temp_v1_3 = t->unk520;
            if (temp_v1_3 == 0xA) {
                if (FIELD(t, f32, 0x4E4) < 0.0f) {
                    goto block_33;
                }
            } else {
block_33:
                if ((temp_v1_3 != 0xB) || !(FIELD(t, f32, 0x4E4) <= 0.0f)) {
                    goto block_35;
                }
            }
        } else {
block_35:
            temp_v1_4 = t->unkBA3;
            if (temp_v1_4 != 2) {
                if (temp_v1_4 != 1) {
                    if (temp_v1_4 != 0) {

                    } else {
                        func_005F11F0(t);
                    }
                } else {
                    func_005F15A0(t);
                }
            } else {
                func_005F11F0(t);
            }
        }
    }
    if (t->unkBA3 == 2) {
        temp_f1 = FIELD(t, f32, 0xD40);
        if (!(t->pos[1] <= temp_f1)) {
            t->pos[1] = temp_f1;
        }
    }
    if (t->act[1] != 0xC) {
        if (t->unkBA3 == 1) {
            temp_f2 = t->pos[1];
            var_f0 = 50.0f + FIELD(t, f32, 0xD44);
            if (temp_f2 < var_f0) {
                goto block_50;
            }
            var_f0 = FIELD(t, f32, 0xD40) - 50.0f;
            if (!(temp_f2 <= var_f0)) {
block_50:
                t->pos[1] = var_f0;
            }
        }
        func_005F10B0(t);
    }
    func_00576690(t, (s32) t->unkC36);
}
#endif
#endif

#define CEILING(t, y) \
    WORK(t)->ceiling = (y); \
    D_0047092C[0] = WORK(t)->ceiling;

/* Action 0: starts, as its set says. */
void func_005EB300(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EB300(Thing *t) {
    u8 kind;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023ACA4[0];
    t->unk1D8 = D_0023ACA8[0];
    t->unkC70 = *D_0023ACAC[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0xC4;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 0x10;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    if (D_00306590.unk1A == 0) {
        CEILING(t, 500.0f)
    } else if (D_00306590.unk1A == 2 && D_00306590.unk1C == 0x1B) {
        CEILING(t, 1400.0f)
    } else if (D_00306590.unk1A == 2 && D_00306590.unk1C == 0x1F) {
        CEILING(t, 600.0f)
    } else if (D_00306590.unk1A == 0x23 && D_00306590.unk1C == 0x16) {
        CEILING(t, -1403)
    }
    if (t->unkBA3 != 0) {
        if (func_005F2050(t, WORK(t)->normal, WORK(t)->at) != 0) {
            func_00577E00(WORK(t)->turn, WORK(t)->normal, t->unkBA3);
            if (t->unkBA3 == 1) {
                func_003404F0(t->pos, WORK(t)->at, WORK(t)->normal);
            }
        } else {
            t->unkBA3 = 0;
        }
    } else {
        WORK(t)->normal[0] = 0.0f;
        WORK(t)->normal[1] = 1.0f;
        WORK(t)->normal[2] = 0.0f;
    }
    func_005F3060(t);
    t->parts[3] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkBDA = 0xB6;
    t->unkBDC = 0x16C;
    WORK(t)->floor = func_005E5B40(t->pos, &kind, 0xFF);
    if (t->unkC2B != 0) {
        ACT(t, 5, t->unkC2B - 1)
        t->visible = 0;
    } else if (D_0071A030[t->set].unk45 & 3) {
        D_0071A030[t->set].unk20 = 0;
        t->unkBA3 = 0;
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        if (t->act[1] != 3 && t->act[1] != 7) {
            t->act[1] = 7;
        }
    } else {
        ACT(t, 1, 0)
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_005F0900(t);
    }
    t->unkC36 = 7;
    func_005F2D30(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A050[][0x60];
extern u8 D_0071A075[];
extern Vec4f *F2_D_00249CC4[];
extern s32 F2_D_00249CC8;
extern s32 F2_D_00249CCC;

void func_005EB300(Thing *t) {
    u8 frame[0x30];
    u8 temp_a0;

    u8 temp_v1;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = *F2_D_00249CC4;
    t->unk1D8 = (u8 *) F2_D_00249CC8;
    t->unkC70.v[0] = FIELD(F2_D_00249CCC, f32, 0);
    t->unkC70.v[1] = FIELD(F2_D_00249CCC, f32, 4);
    t->unkC70.v[2] = FIELD(F2_D_00249CCC, f32, 8);
    t->unkC70.v[3] = FIELD(F2_D_00249CCC, f32, 0xC);
    *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
    t->unk1AC.v[3] = t->unkC70.v[3];
    *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unkC94 |= 0xC4;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 0x10;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    t->unkC38 = 0;
    if ((D_00306590.unk1A == 0xF) && (D_00306590.unk1C == 9)) {
        FIELD(t, s32, 0xD40) = 0x43870000;
        *D_0047092C = 270.0f;
    }
    if ((D_00306590.unk1A == 0x1D) && (D_00306590.unk1C == 0xD)) {
        t->unkC38 |= 1;
        t->unkBA3 = 0;
    }
    if (t->unkBA3 != 0) {
        if (func_005F2050(t, (f32 *) &t->pushA.unk2[6], (f32 *) t->pushB.unk2) != 0) {
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
            if (t->unkBA3 == 1) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pushB.unk2), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
            }
        } else {
            t->unkBA3 = 0;
        }
    } else {
        FIELD(t, s32, 0xD18) = 0;
        FIELD(t, s32, 0xD1C) = 0x3F800000;
        FIELD(t, s32, 0xD20) = 0;
    }
    func_005F3060(t);
    t->unkBAC[0] = 3 - (t->def & 1);
    t->parts[t->unkBAC[0]] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkBDA = 0xB6;
    t->unkBDC = 0x16C;
    FIELD(t, f32, 0xD44) = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->unkBA5 = 1;
    } else {
        temp_a0 = t->set;
        temp_v1 = FIELD((D_0071A075 + (temp_a0 * 0x60)), u8, 0);
        if (temp_v1 & 2) {
            *D_0071A050[temp_a0] = 0;
            t->unkBA3 = 0;
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            if (t->act[1] != 3) {
                if (t->act[1] != 7) {
                    t->act[1] = 7;
                }
            }
            func_005F0900(t);
            goto block_28;
        }
        if (temp_v1 & 1) {
            *D_0071A050[temp_a0] = 0;
            t->unkBA3 = 0;
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            if (t->act[1] != 2) {
                if (t->act[1] != 6) {
                    t->act[1] = 6;
                }
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_005F0900(t);
block_28:
            t->unkC36 = 7;
        }
    }
    func_005F2D30(t);
}
#endif
#endif

#define SHOWN(t) \
    (t)->visible = 1; \
    (t)->color[3] = (t)->color[0] = (t)->color[1] = (t)->color[2] = 0xFF;

/* ---- 1: about ---- */

void func_005EB680(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EB680(Thing *t) {
    if (t->unkBA3 == 2) {
        func_00604750(t, t->unkBCC, 200.0f + WORK(t)->ceiling, 0xFFFF, 0x10);
    } else {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x10);
    }
    if (t->act[1] >= 4 && t->act[1] < 0xF) {
        func_00604000(t, 0xFA);
    }
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DBBC0[t->act[1]](t);
    if (t->act[1] < 3 || t->act[1] == 0xD) {
        func_005AD890(t, (s8 *)&t->unkC37);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EB680(Thing *t) {
    f32 var_f13;

    s32 var_a1;

    if (t->unkBA3 == 2) {
        var_a1 = 0xFFFF;
        var_f13 = 200.0f + FIELD(t, f32, 0xD40);
    } else {
        var_f13 = t->unkBD0;
        var_a1 = t->unkC8C;
    }
    func_00604750(t, t->unkBCC, var_f13, var_a1, 0x10);
    if ((t->act[1] >= 4) && (t->act[1] < 0xC)) {
        func_00604000(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->unkBAC[0]] = 0;
    }
    ((s16 (*)(Thing *)) D_006DBBC0[t->act[1]])(t);
    if (((t->act[1] >= 0) && (t->act[1] < 3)) || (t->act[1] == 0xA)) {
        func_005AD890(t, (s8 *) &t->unkC37);
    }
}
#endif
#endif

/* 0: it stands. */
void func_005EB770(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EB770(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        BY_SURFACE(t, 0, 1, 0.0f)
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_005EFCC0(t);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005F02B0(t);
        }
        break;
    BETWEEN(t)
    }
}
#endif

/* 1: goes along its route. */
#ifndef VERSION_F2
void func_005EB8B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 6, 0.0f);
        func_0055C4E0(t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 1) {
            func_0060E190(t, 0, t->unkB9D);
        } else {
            func_0060E190(t, 1, t->unkB9D);
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005EFCC0(t);
        } else {
            if (func_00604000(t, 0xFA) != 0) {
                func_005F02B0(t);
            }
            if ((s8)func_005F1D90(t) == 0) {
                func_0060E190(t, 1, t->unkB9D);
                TURNS(t, TO_NODE(t), t->unkBDA)
            }
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    BETWEEN(t)
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EB8B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 6, 0.0f);
        func_0055C4E0(t);
        if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 1)) {
            func_0060E190(t, 0, t->unkB9D);
            return;
        }
        func_0060E190(t, 1, t->unkB9D);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            func_005EFCC0(t);
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005F02B0(t);
        } else if ((s8)func_005F1D90(t) == 0) {
            func_0060E190(t, 1, t->unkB9D);
            t->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(t->pos, t->unkC44) - t->rot[1]))), t->unkBDA);
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    case 0xA:
    case 0xB:
        func_005F2F30(t);
        break;
    }
}
#endif

#define LOOK_WAIT(t, n) (t)->unkC = (RANDOM(n) + (n)) / SKIP;

/* 2: it listens, the head going about. */
void func_005EBA50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EBA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        BY_SURFACE(t, 2, 3, 0.0f)
        func_0055C4E0(t);
        func_005F3060(t);
        LOOK_WAIT(t, 30)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_005EFCC0(t);
                func_005F3060(t);
                break;
            }
            if (t->unkE == 1) {
                func_005F3090(t, 2);
                t->unkC = 0x7FFF;
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005F02B0(t);
            func_005F3090(t, 2);
            break;
        }
        if (--t->unkC < 0) {
            LOOK_WAIT(t, 60)
            func_005F3090(t, 1);
        } else {
            func_005F3090(t, 0);
        }
        break;
    BETWEEN(t)
    }
}
#endif

/* 3: turns about on the spot. */
void func_005EBC80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EBC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = SKIP * 0x249;
            func_005F2810(t, 0xC, 0.0f);
        } else {
            t->unk9A = -SKIP * 0x249;
            func_005F2810(t, 0xD, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            func_005EFCC0(t);
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005F02B0(t);
        }
        func_0055C030(t, 1.0f);
        break;
    BETWEEN(t)
    }
}
#endif

/* 4: turns to them; then step act[3]. */
void func_005EBDC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EBDC0(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            func_005F2810(t, 0xD, 0.0f);
        } else {
            func_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = SKIP * 0x249;
        func_0055C4E0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            func_005F06E0(t, 1, t->act[3]);
        } else {
            TURNS(t, t->unkBD8, t->unk9A)
        }
        func_0055C030(t, 1.0f);
        break;
    BETWEEN(t)
    }
}
#endif

/* Goes to them, by nodes. */
#define GOES_TO(t, step, motion, max, speed) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_005F2810(t, motion, 0.0f); \
        func_0055C4E0(t); \
        if ((t)->unkBE8[0] != 1 || (t)->unkBE8[1] != (step)) { \
            func_0060E2D0(t, 0); \
        } else { \
            func_0060E2D0(t, 1); \
        } \
        break; \
    case 1: \
        if (--(t)->unkE < 0) { \
            func_005F0440(t); \
        } else if ((t)->unkBD4 < 130.0f) { \
            func_005F0440(t); \
        } else if ((s8)func_005F1D90(t) == 0) { \
            TURNS(t, TO_NODE(t), max) \
            func_0060E2D0(t, 1); \
        } \
        func_0055C030(t, speed); \
        break; \
    BETWEEN(t) \
    }

/* 5: walking */
void func_005EBF00(Thing *t) {
    GOES_TO(t, 5, 6, t->unkBDA, SPEED(t, 0))
}

/* 6: running */
void func_005EC0A0(Thing *t) {
    GOES_TO(t, 6, 7, t->unkBDC, SPEED(t, 1))
}

/* Goes sideways, keeping its face to them. */
#define SIDESTEPS(t) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        if ((t)->act[3] != 0) { \
            func_005F2810(t, 0xA, 0.0f); \
        } else { \
            func_005F2810(t, 0xB, 0.0f); \
        } \
        func_0055C4E0(t); \
        break; \
    case 1: \
        if (--(t)->unkE < 0) { \
            func_005F0440(t); \
        } else { \
            TURNS(t, (t)->unkBD8, (t)->unkBDA) \
        } \
        func_0055C030(t, SPEED(t, 0)); \
        break; \
    BETWEEN(t) \
    }

/* 7 */
void func_005EC240(Thing *t) {
    SIDESTEPS(t)
}

/* 8: stands for one round of its motion. */
void func_005EC360(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        BY_SURFACE(t, 0, 1, 0.0f)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005F0440(t);
        }
        break;
    BETWEEN(t)
    }
}

/* 9: sideways without turning. */
void func_005EC460(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            func_005F2810(t, 0xB, 0.0f);
        } else {
            func_005F2810(t, 0xA, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005F0440(t);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    BETWEEN(t)
    }
}

/* 10: turns its back to them, */
void func_005EC560(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EC560(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            func_005F2810(t, 0xD, 0.0f);
        } else {
            func_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = SKIP * 0x249;
        func_0055C4E0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0 || t->unkBD8 > 0x7000 || t->unkBD8 < -0x7000) {
            func_005F06E0(t, 1, 0xB);
        } else {
            TURNS(t, (s16)((t->unkBD8 + 0x8000) & 0xFFFF), t->unk9A)
        }
        func_0055C030(t, 1.0f);
        break;
    BETWEEN(t)
    }
}
#endif

/* 11: and runs away. */
void func_005EC6A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 7, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005F0440(t);
        } else {
            TURNS(t, (s16)(t->unkBD8 + 0x8000), t->unkBDC)
            func_005F1D90(t);
        }
        func_0055C030(t, SPEED(t, 1));
        break;
    }
}

/* 12 */
void func_005EC790(Thing *t) {
    SIDESTEPS(t)
}

/* 13: growls. */
void func_005EC8B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EC8B0(Thing *t) {
    f32 start = 0.0f;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x21) {
            start = 22.0f;
        }
        BY_SURFACE(t, 4, 5, start)
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005F0440(t);
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        t->act[2] = 1;
        BY_SURFACE(t, 4, 5, 22.0f)
        func_0055C4E0(t);
        break;
    case 10:
        t->act[2] = 0;
        break;
    }
}
#endif

/* Falls on: the speed goes up, the height by it. */
#define FALLS(t) \
    FALL(t)[1] -= (t)->unkD0; \
    (t)->pos[1] += FALL(t)[1];

/* 14: lets itself down from the ceiling. */
void func_005ECA30(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ECA30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x12, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            func_005F2810(t, 0x13, 0.0f);
            t->unkC40 = t->pos[1] - WORK(t)->floor;
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E88;
            }
            func_005F2750(t, t->unkC40, -10.0f);
            t->unkE *= SKIP;
        }
        break;
    case 2:
        t->unkBA5 = 1;
        FALLS(t)
        if (ENDED(t, 20.0f / t->unkE)) {
            t->act[2]++;
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            t->pos[1] = WORK(t)->floor;
            func_005F2810(t, 0x14, 0.0f);
            t->unkC36 = 7;
        }
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            func_005F0440(t);
        }
        break;
    BETWEEN(t)
    }
}
#endif

/* Round the corner by the motion for how it went: ahead, or sideways either way. */
#define CORNER(t, m, ahead, left, right) \
    m = (t)->unk520; \
    if (m == 0xA) { \
        func_005F2810(t, left, 0.0f); \
    } else if (m == 0xB) { \
        func_005F2810(t, right, 0.0f); \
    } else { \
        func_005F2810(t, ahead, 0.0f); \
    }

/* It goes on as before (step act[3]), on what it is on now. */
#define ROUND(t) \
    (t)->unkC82 = 1; \
    ACT_WAS(t) \
    (t)->act[1] = (t)->act[3]; \
    (t)->act[2] = 1; \
    (t)->act[3] = 0;
#define GOES_ON(t) \
    func_005F2DC0(t, (t)->act[1]); \
    func_00577E00(WORK(t)->turn, WORK(t)->normal, (t)->unkBA3);

/* 15: round a corner: from wall to wall (inside 0, outside 1), between floor and wall (2), wall and ceiling (3). */
void func_005ECC20(Thing *t) {
    s16 m;

    t->unkBA5 = 1;
    t->unk54A |= 5;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        CORNER(t, m, 8, 0xE, 0xF)
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        CORNER(t, m, 9, 0x10, 0x11)
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        WORK(t)->was = t->unk520;
        CORNER(t, m, 8, 0xE, 0xF)
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        CORNER(t, m, 8, 0xE, 0xF)
        break;
    case 4:
        if (ENDED(t, 1.0f)) {
            ROUND(t)
            GOES_ON(t)
            func_005F22D0(t);
            t->unkC36 = 7;
        }
        break;
    case 5:
        if (ENDED(t, 1.0f)) {
            ROUND(t)
            if (t->unkBA3 == 1) {
                t->unkBA3 = 0;
            } else {
                t->unkBA3 = 1;
            }
            GOES_ON(t)
            t->unkC36 = 7;
        }
        break;
    case 6:
        if (ENDED(t, 1.0f)) {
            ROUND(t)
            if (t->unkBA3 == 1) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            GOES_ON(t)
            t->unkC36 = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* 16: turns to the nearest wall (on one: upwards), */
void func_005ECFA0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ECFA0(Thing *t) {
    f32 zero[3];
    s16 d;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        d = 0;
        if (t->unkBA3 == 0) {
            d = func_005F2050(t, NULL, NULL);
        } else if (t->unkBA3 == 1) {
            clear((u8 *)zero, 0xC);
            d = func_00346C50(WORK(t)->normal, zero) - t->rot[1];
        }
        if (d != 0) {
            if (d < 0) {
                func_005F2810(t, 0xC, 0.0f);
                t->unk9A = -SKIP * 0x249;
            } else {
                func_005F2810(t, 0xD, 0.0f);
                t->unk9A = SKIP * 0x249;
            }
            func_0055C4E0(t);
            if (d < 0) {
                d = -d;
            }
            t->unkE = d / 0x200;
        } else {
            func_005F06E0(t, 1, GAME(0x11, 0xE));
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005F06E0(t, 1, GAME(0x11, 0xE));
        } else {
            t->unkC82 = 1;
            t->rot[1] += t->unk9A;
        }
        func_0055C030(t, 1.0f);
        break;
    BETWEEN(t)
    }
}
#endif

/* 17: and runs up to the ceiling. */
void func_005ED1A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 7, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (t->unkBA3 == 2) {
            func_005EFCC0(t);
        }
        func_0055C030(t, SPEED(t, 1));
        break;
    BETWEEN(t)
    }
}

#define PLACE(t)    ((f32 *)&D_006DBCB0[(t)->unkC38 - 0x85])

#define NEXT_NODE(t) \
    (t)->unkC9B = func_00602A20((t)->unkC44, PLACE(t), (t)->pos); \
    if ((t)->unkC9B != 0xFF) { \
        func_00576690(t, 0x38); \
    }

static inline f32 flat_dist(const f32 *a, const f32 *b) {
    f32 dx = a[0] - b[0];
    f32 dz = a[2] - b[2];

    return func_00341860(dx * dx + dz * dz);
}

/* 18: runs to what event flag act[3] is about, */
void func_005ED270(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ED270(Thing *t) {
    f32 d;
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 7, 0.0f);
        func_0055C4E0(t);
        t->unkC38 = t->act[3];
        *(u8 *)&t->unkC9A = 0xFF;
        NEXT_NODE(t)
        t->unkE = 0;
        break;
    case 1:
        func_0055C030(t, SPEED(t, 0));
        d = flat_dist(PLACE(t), t->pos);
        if (d < 200.0f || (d < 300.0f && t->unkE > 120)) {
            turn = func_00346C50(t->pos, PLACE(t)) - t->rot[1];
            if (turn < 0x800 && turn > -0x800) {
                func_005F06E0(t, 1, 0x13);
                t->act[3] = t->unkC38;
            } else {
                TURNS(t, turn, t->unkBDC)
            }
            break;
        }
        if (t->unkC9B != 0xFF && (u8)t->unkC9A != t->unkC9B) {
            if (flat_dist(t->unkC44, t->pos) < 50.0f) {
                t->unkC9A = t->unkC9B;
                NEXT_NODE(t)
            }
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)PLACE(t);
            t->unkE++;
        }
        TURNS(t, TO_NODE(t), t->unkBDC)
        if (!BIT(D_0048AD90, t->unkC38)) {
            func_005EFCC0(t);
        }
        break;
    BETWEEN(t)
    }
}
#endif

/* 19: growls at it, */
void func_005ED5F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ED5F0(Thing *t) {
    f32 start;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBE8[1] == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        BY_SURFACE(t, 4, 5, start)
        func_0055C4E0(t);
        t->unkC38 = t->act[3];
        break;
    case 1:
        if (--t->unkE < 0) {
            if (D_0048BF60.unk1D == func_001AF440(t->scenario) && (rnd() & 1)) {
                func_005F06E0(t, 1, 0x14);
                t->act[3] = t->unkC38;
            } else {
                t->unkE = 180 / SKIP;
            }
            if (!BIT(D_0048AD90, t->unkC38)) {
                func_005EFCC0(t);
            }
        }
        func_0055C030(t, 1.0f);
        break;
    case 10:
        t->act[2] = 0;
        break;
    }
}
#endif

/* The tongue as long as it takes. */
#define TONGUE_REACHES(t) \
    if ((t)->unkC40 != 1.0f) { \
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f, (t)->unkC40); \
    }

#define LICKED(t) \
    if (!BIT(D_0048AD90, (t)->unkC38)) { \
        func_005EFCC0(t); \
    } else { \
        func_005F06E0(t, 1, 0x13); \
        (t)->act[3] = (t)->unkC38; \
    }

/* 20: and strikes it with the tongue. */
void func_005ED7A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ED7A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC38 = t->act[3];
        func_005F28F0(t, PLACE(t));
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            LICKED(t)
        }
        TONGUE_REACHES(t)
        break;
    case 2:
        if (func_005F2C80(t, SPEED(t, 2)) != 0) {
            LICKED(t)
        }
        TONGUE_REACHES(t)
        break;
    case 10:
        t->act[2] = 0;
        break;
    }
}
#endif

/* 21: (online) it is moved to where another console has it. */
void func_005ED9B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005ED9B0(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 20;
        t->pull.step[0] /= t->pull.time;
        t->pull.step[1] /= t->pull.time;
        t->pull.step[2] /= t->pull.time;
        t->pull.turn = t->pull.turn / t->pull.time;
        if (t->pull.walk != 0) {
            func_005F2810(t, 7, 0.0f);
            func_0055C4E0(t);
        } else {
            func_005F2810(t, 6, 0.0f);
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
#endif

/* ---- 2: at someone ---- */

void func_005EDB60(Thing *t) {
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DBC20[t->act[1]](t);
}

/* 0: a slash, with either claw. */
void func_005EDBB0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= ~1;
        if (t->act[3] != 0) {
            func_005F2810(t, 0x18, 0.0f);
            func_005A9960(t, 4, 1);
        } else {
            func_005F2810(t, 0x19, 0.0f);
            func_005A9960(t, 5, 1);
        }
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            HURT(t) |= 1;
            func_005F0440(t);
        }
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}

/* An attack is over: it growls. */
#define TO_GROWL(t) \
    func_005F06E0(t, 1, 0xD); \
    (t)->act[2] = 2;

/* 1: the tongue. */
void func_005EDCC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EDCC0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F28F0(t, BONES(WHO(t))[3]->world[3]);
        func_0055C4E0(t);
        HURT(t) &= ~1;
        func_005A9960(t, 6, 1);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            TO_GROWL(t)
        }
        TONGUE_REACHES(t)
        break;
    case 2:
        if (func_005F2C80(t, SPEED(t, 2)) != 0) {
            HURT(t) |= 1;
            TO_GROWL(t)
        }
        TONGUE_REACHES(t)
        break;
    case 12:
    case 13:
        func_005F2F30(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_006F4DC8[];

void func_005EDCC0(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_005F28F0(t, (const f32 *)(FIELD(FIELD(t->target, u8 *, 0x34), s32, 0x82C) + 0x30));
            func_0055C4E0(t);
            t->parts[0x21] &= 0xFE;
            func_005A9960(t, 6, 1);
            return;
        case 1:
            if ((s8)func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)) > 0) {
                func_005F06E0(t, 1, 0xA);
                t->act[2] = 2;
            }
            if (t->unkC40 != 1.0f) {
                func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
                return;
            }
            break;
        case 2:
            if ((func_005F2C80(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)) & 0xFF) > 0) {
                t->parts[0x21] |= 1;
                func_005F06E0(t, 1, 0xA);
                t->act[2] = 2;
            }
            if (t->unkC40 != 1.0f) {
                func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
                return;
            }
            break;
        case 0xC:
        case 0xD:
            func_005F2F30(t);
            break;
        }
    }
}
#endif
#endif

/* 2: the tongue down from the ceiling, to catch hold. */
void func_005EDE80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EDE80(Thing *t) {
    DrawObjFull *who = t->target;
    f32 len;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x1C, 0.0f);
        func_0055C4E0(t);
        t->unkC40 = (50.0f + (t->pos[1] - 69.0f - BONES(who)[20]->world[3][1])) / 95.0f;
        HURT(t) &= ~1;
        func_005A9960(t, 7, 1);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            HURT(t) |= 1;
            TO_GROWL(t)
        } else if (t->unkB1E == 1 && func_00579C10(t) != 0) {
            func_005F06E0(t, 2, 3);
        }
        if (t->unkC40 != 1.0f) {
            if (t->layers[0].unk0 <= 36.0f) {
                len = 1.0f + (t->unkC40 - 1.0f) / 36.0f * t->layers[0].unk0;
            } else {
                len = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (t->layers[0].unk0 - 36.0f);
            }
            func_0018F9B0(TONGUE(t), 1.0f, 1.0f, len);
        }
        break;
    case 12:
    case 13:
        func_005F2F30(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EDE80(Thing *t) {
    f32 temp_f1;
    f32 var_f14;

    u8 *temp_s1;

    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_005F2810(t, 0x1C, 0.0f);
            func_0055C4E0(t);
            t->unkC40 = (50.0f + ((t->pos[1] - 69.0f) - FIELD(FIELD(FIELD(temp_s1, u8 *, 0x34), u8 *, 0x870), f32, 0x34))) / 95.0f;
            t->parts[0x21] &= 0xFE;
            func_005A9960(t, 7, 1);
            return;
        case 1:
            if ((s8)func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)) > 0) {
                t->parts[0x21] |= 1;
                func_005F06E0(t, 1, 0xA);
                t->act[2] = 2;
            } else if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
                t->unkC94 |= 0x2000;
                func_005F06E0(t, 2, 3);
            }
            if (t->unkC40 != 1.0f) {
                temp_f1 = t->layers[0].unk0;
                if (temp_f1 <= 36.0f) {
                    var_f14 = 1.0f + (((t->unkC40 - 1.0f) / 36.0f) * temp_f1);
                } else {
                    var_f14 = t->unkC40 - (((t->unkC40 - 1.0f) / 36.0f) * (temp_f1 - 36.0f));
                }
                func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, var_f14);
                return;
            }
            break;
        case 0xC:
        case 0xD:
            func_005F2F30(t);
            break;
        }
    }
}
#endif
#endif

/* A task (func_00543800's) that goes with the thing `who`: what the tongue is in. */
typedef struct {
    u8 unk0[3];
    u8 bone;            /* 0x03 */
    u8 unk4[4];
    u8 step;            /* 0x08 */
    u8 unk9[0x24 - 9];
    DrawObjFull *held;  /* 0x24 */
    Thing *who;         /* 0x28 */
} TongueTask;

void func_0054DF70(TongueTask *k);

/* 3: it has them by the neck; four rounds, then it lets go. */
void func_005EE070(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EE070(Thing *t) {
    DrawObjFull *who = t->target;
    Vec3 v = D_006DBCD8;
    TongueTask *k;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x1D, 0.0f);
        func_0055C4E0(t);
        t->unkE = 4;
        func_00191590(&v.x, RAD(func_005F36F0(t)));
        t->pos[0] = who->unk38[0] + v.x;
        t->pos[2] = who->unk38[2] + v.z;
        WORK(t)->whole = 1;
        break;
    case 1:
        if (t->unkB1E == 4 || who->unk54F != 0xB0) {
            t->act[2]++;
            func_005F2810(t, 0x1E, 0.0f);
        } else if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2]++;
                who->unkB1E = 0x63;
                func_005F2810(t, 0x1E, 0.0f);
            }
        }
        if (t->layers[0].unk0 == 18.0f) {
            if ((k = func_00543800(t, func_0054DF70)) != NULL) {
                WORK(t)->whole = 0;
                k->bone = 0x24;
            }
        }
        t->unkC40 = (BONES(t)[16]->world[3][1] - BONES(who)[20]->world[3][1]) / 50.0f / t->scale[1];
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                TO_GROWL(t)
            } else {
                func_005F06E0(t, 3, 4);
            }
        }
        if (t->layers[0].unk0 == 10.0f) {
            WORK(t)->whole = 1;
        }
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f,
                      (t->unkC40 - t->layers[0].unk0 * ((t->unkC40 - 1.0f) / t->layers[0].unk4)) / t->scale[2]);
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0071D948[];

void func_005EE070(Thing *t) {
    Vec3 v;
    u8 *temp_s0;

    u8 *temp_v0_2;

    temp_s0 = t->target;
    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071D948, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071D948, f32, 8);
    if (temp_s0 != NULL) {
        if (t->act[2] < 3) {
            t->unkC94 |= 0x2000;
        }
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_005F2810(t, 0x1D, 0.0f);
            func_0055C4E0(t);
            t->unkE = 4;
            func_00191590(&v.x, (D_00239E18 * (f32)((s16)func_005F36F0(t) & 0xFFFF)) / 65536.0f);
            t->pos[0] = FIELD(temp_s0, f32, 0x38) + v.x;
            t->pos[2] = FIELD(temp_s0, f32, 0x40) + v.z;
            t->padD2D[5] = 1;
            return;
        case 1:
            if ((t->unkB1E == 4) || (FIELD(temp_s0, u8, 0x54B) != 0xB0)) {
                t->act[2] += 1;
                func_005F2810(t, 0x1E, 0.0f);
            } else if ((s8)func_0055C030(t, 1.0f) == 2) {
                t->unkE--;
                if (t->unkE <= 0) {
                    t->act[2] += 1;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    func_005F2810(t, 0x1E, 0.0f);
                }
            }
            if (t->layers[0].unk0 == 18.0f) {
                temp_v0_2 = func_00543800(t, func_0054DF70);
                if (temp_v0_2 != NULL) {
                    t->padD2D[5] = 0;
                    FIELD(temp_v0_2, s8, 3) = 0x24;
                    FIELD(temp_v0_2, u8, 4) = (u8)t->unkBAC[0];
                }
            }
            t->unkC40 = ((FIELD(FIELD(t->model, u8 *, 0x860), f32, 0x34) - FIELD(FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x870), f32, 0x34)) / 50.0f) / t->scale[1];
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
            return;
        case 2:
            if ((s8)func_0055C030(t, 1.0f) > 0) {
                if (t->hp > 0) {
                    func_005F06E0(t, 1, 0xA);
                    t->act[2] = 2;
                } else {
                    func_005F06E0(t, 3, 4);
                }
            }
            if (t->layers[0].unk0 == 10.0f) {
                t->padD2D[5] = 1;
            }
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, (t->unkC40 - (t->layers[0].unk0 * ((t->unkC40 - 1.0f) / t->layers[0].unk4))) / t->scale[2]);
            return;
        case 0xC:
            t->act[2] = 0;
            break;
        }
    }
}
#endif
#endif

/* ---- 3: hit ---- */

void func_005EE3A0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    if (t->act[2] == 0) {
        SHOWN(t)
    }
    D_006DBC30[t->act[1]](t);
}

/* A motion, then what comes. */
#define ONCE(t, motion, then) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_005F2810(t, motion, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            then; \
        } \
        break; \
    }

/* 0: a little, 1: more, 2: off its feet. */
void func_005EE410(Thing *t) {
    ONCE(t, t->act[3] + 0x1F, func_005F05D0(t))
}

void func_005EE4A0(Thing *t) {
    ONCE(t, 0x22, func_005F05D0(t))
}

void func_005EE520(Thing *t) {
    ONCE(t, 0x23, func_005F06E0(t, 4, 0))
}

/* How far it has to fall. */
#define TO_FALL(t) \
    (t)->unkC40 = (t)->pos[1] - (D_00239E80 + WORK(t)->floor); \
    if ((t)->unkC40 == 0.0f) { \
        (t)->unkC40 = D_00239E14; \
    }

/* 3: off a wall. */
void func_005EE5B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EE5B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x24, 0.0f);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 8.0f)) {
            t->act[2]++;
            t->unkC = 16 / SKIP;
            func_003405D0(5.0f * SKIP, FALL(t), WORK(t)->normal);
            FALL(t)[1] = 0.0f;
            t->unkD0 = SKIP;
        }
        break;
    case 2:
        FALL(t)[1] -= t->unkD0;
        func_003404F0(t->pos, t->pos, FALL(t));
        t->unkC--;
        if (t->unkC > 0) {      /* (it turns over) */
            WORK(t)->normal[1] -= D_00239CF0;
            func_00191750(WORK(t)->normal);
            func_00577E00(WORK(t)->turn, WORK(t)->normal, 1);
        } else if (t->unkC == 0) {
            FALL(t)[2] = 0.0f;
            FALL(t)[0] = 0.0f;
            WORK(t)->normal[1] = -2.0f;
            func_00191750(WORK(t)->normal);
            func_00577E00(WORK(t)->turn, WORK(t)->normal, 1);
        }
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            func_005F2810(t, 0x25, 0.0f);
            func_0055C4E0(t);
            TO_FALL(t)
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            func_005F2750(t, t->unkC40, FALL(t)[1]);
        }
        break;
    case 3:
        t->unkBA5 = 1;
        FALLS(t)
        t->unkE--;
        if (t->unkE < 0 || t->pos[1] <= D_00239E80 + WORK(t)->floor) {
            func_005F06E0(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* 4: off the ceiling. */
void func_005EE8B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EE8B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x26, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            TO_FALL(t)
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            func_005F2750(t, t->unkC40, -10.0f);
            func_005F2810(t, 0x27, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        t->unkBA5 = 1;
        FALLS(t)
        t->unkE--;
        if (t->unkE < 0 || t->pos[1] <= D_00239E80 + WORK(t)->floor) {
            t->pos[1] = D_00239E80 + WORK(t)->floor;
            func_005F06E0(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* 5: hit as it falls: away from who did it. */
void func_005EEA50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EEA50(Thing *t) {
    f32 v[3];
    f32 d;

    if (t->unk11C == NULL) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00340410(v, t->pos, t->unk11C->unk38);
        v[1] = 0.0f;
        d = func_00191690(v);
        if (d != 0.0f) {
            func_003405D0(10.0f / d, v, v);
        } else {
            v[2] = 0.0f;
            v[0] = 0.0f;
        }
        *(Vec3 *)FALL(t) = *(Vec3 *)v;
        t->unkC = 10;
        TO_FALL(t)
        func_005F2750(t, t->unkC40, 0.0f);
        func_005F2810(t, 0x28, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        FALL(t)[1] -= t->unkD0;
        t->unkC--;
        if (t->unkC > 0) {
            func_003404F0(t->pos, t->pos, FALL(t));
        } else {
            t->pos[1] += FALL(t)[1];
        }
        if (--t->unkE < 0) {
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            t->pos[1] = WORK(t)->floor;
            func_005F06E0(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* ---- 4: down (on its back 0 to 3, on its front 4 to 7) ---- */

void func_005EEC30(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkBA3 = 0;
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
    }
    D_006DBC50[t->act[1]](t);
}

/* 0: lands on its back. */
#ifndef VERSION_F2
void func_005EEC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x23) {
            t->rot[1] += -0x8000;
        }
        t->pos[1] = WORK(t)->floor;
        func_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005F0650(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EEC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x23) {
            t->rot[1] -= 0x8000;
        }
        t->pos[1] = FIELD(t, f32, 0xD44);
        func_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_005F06E0(t, 4, 3);
                return;
            }
            func_005F06E0(t, 4, 2);
        } else {
        }
        break;
    }
}
#endif

#define GETS_UP(t, motion) \
    (t)->unk54A |= 4; \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_005F2810(t, motion, 0.0f); \
        D_00386310[(t)->set] = 0xFF; \
        if ((t)->hp <= 0) { \
            (t)->hp = (t)->maxHp; \
        } \
        (t)->unkC2E = 0; \
        D_0071A030[(t)->set].unk45 = 0; \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_005F0440(t); \
        } \
        break; \
    }

#define IS_DOWN(t) \
    (t)->unk32 = 0xFF; \
    (t)->unkC94 |= 0x201; \
    (t)->unk54A |= 4;

/* Its last; some go at once. */
#define DIES(t, motion, lies) \
    IS_DOWN(t) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_005F2810(t, motion, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            if (D_0071A030[(t)->set].unk44 == 1) { \
                func_005F06E0(t, 4, 8); \
            } else { \
                func_005F06E0(t, 4, lies); \
            } \
        } \
        break; \
    }

/* Lies: dead (2), or until unkE is over. */
#define LIES(t, motion, up) \
    IS_DOWN(t) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_005F2810(t, motion, 0.0f); \
        func_0055C4E0(t); \
        func_006050D0(t); \
        if ((t)->unkE < 0 || (t)->hp <= 0) { \
            func_00577BC0(t); \
            (t)->act[2] = 2; \
            (t)->hp = 0; \
        } \
        break; \
    case 1: \
        if (--(t)->unkE < 0) { \
            func_005F06E0(t, 4, up); \
        } \
        func_0055C030(t, 1.0f); \
        break; \
    case 2: \
        if (D_00386310[(t)->set] == 0xFF) { \
            func_005F06E0(t, 4, up); \
        } \
        func_0055C030(t, 1.0f); \
        break; \
    case 5: \
        (t)->act[2] = 2; \
        func_005F2810(t, motion, 0.0f); \
        func_0055C4E0(t); \
        break; \
    }

/* 1 */
void func_005EED30(Thing *t) {
    GETS_UP(t, 0x2A)
}

/* 2 */
void func_005EEE10(Thing *t) {
    DIES(t, 0x2B, 3)
}

/* 3 */
#ifndef VERSION_F2
void func_005EEF00(Thing *t) {
    LIES(t, 0x2C, 1)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EEF00(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x2C, 0.0f);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            func_005F06E0(t, 4, 1);
        }
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_005F2810(t, 0x2C, 0.0f);
        func_0055C4E0(t);
        break;
    }
}
#endif

/* 4: falls on its front. */
void func_005EF060(Thing *t) {
    ONCE(t, 0x2D, func_005F0650(t))
}

/* 5 */
void func_005EF0E0(Thing *t) {
    GETS_UP(t, 0x2E)
}

/* 6 */
void func_005EF1C0(Thing *t) {
    DIES(t, 0x2F, 7)
}

/* 7 */
#ifndef VERSION_F2
void func_005EF2B0(Thing *t) {
    LIES(t, 0x30, 5)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EF2B0(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x30, 0.0f);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            func_005F06E0(t, 4, 5);
        }
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->act[2] = 1;
        func_005F2810(t, 0x30, 0.0f);
        func_0055C4E0(t);
        break;
    }
}
#endif

/* 8: fades away. */
void func_005EF410(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EF410(Thing *t) {
    s32 n;

    IS_DOWN(t)
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->unkE = t->unkC = 60 / SKIP;
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            func_005F06E0(t, 5, 1);
            KEPT_AS(t, 2)
        } else {
            n = t->unkE * 255 / t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = n;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}
#endif

/* ---- 5: not there yet, or no more ---- */

void func_005EF540(Thing *t) {
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
    }
    D_006DBC80[t->act[1]](t);
}

/* 0: it waits for its set. */
void func_005EF5A0(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        BY_SURFACE(t, 0, 1, 0.0f)
        func_0055C4E0(t);
        break;
    case 1:
        if (D_0048BF60.unk1D == func_001AF440(t->scenario)) {
            if (D_0071A030[t->set].unk2E != 0) {
                KEPT_AS(t, 0)
                func_005EFCC0(t);
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 1: gone; its set may bring it again, at a door or from above. */
void func_005EF700(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EF700(Thing *t) {
    u8 *p;

    t->unk54A |= 5;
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
        if (D_00386310[t->set] == 0xFF) {
            p = func_00602EA0(t->scenario, t->padB99[0], t->unkBAC[9]);
            if (p != NULL) {
                t->pos[0] = FIELD(p, s32, 4);
                t->pos[1] = FIELD(p, s32, 8);
                t->pos[2] = FIELD(p, s32, 0xC);
                t->rot[1] = FIELD(p, u16, 2);
                func_005F06E0(t, 5, 3);
            } else {
                t->pos[1] = 400.0f + WORK(t)->floor;
                func_005F06E0(t, 5, 2);
            }
            t->unkC2B = t->act[1] + 1;
            D_0071A030[t->set].unk2A = t->unkC2B;
            func_00576690(t, 0x32);
        }
        break;
    }
}
#endif

/* 2: it drops from above. */
void func_005EF880(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005EF880(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkBA3 = 2;
        func_005F2810(t, 0x13, 0.0f);
        t->unkC40 = t->pos[1] - WORK(t)->floor;
        if (t->unkC40 == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        func_005F2750(t, t->unkC40, 0.0f);
        t->unkE *= SKIP;
        break;
    case 1:
        t->unkBA5 = 1;
        FALLS(t)
        if (ENDED(t, 20.0f / t->unkE)) {
            t->act[2]++;
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            t->pos[1] = WORK(t)->floor;
            func_005F2810(t, 0x14, 0.0f);
        }
        if (t->pos[1] < WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            KEPT_AS(t, 0)
            func_005F06E0(t, 1, 0);
        }
        break;
    }
}
#endif

/* 3: it comes in. */
void func_005EFA50(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005F2810(t, 6, 0.0f);
        func_0055C4E0(t);
        t->unkE = 300 / SKIP;
        break;
    case 1:
        if (--t->unkE < 0) {
            KEPT_AS(t, 0)
            func_005F06E0(t, 1, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 4: it goes by, and isn't seen again. */
void func_005EFB40(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkBA3 = 0;
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            func_005F2810(t, 6, 0.0f);
            func_0055C4E0(t);
            t->unkE = t->unkBAC[5] * 60 / SKIP;
        }
        break;
    case 2:
        if (--t->unkE < 0) {
            t->act[2]++;
            KEPT_AS(t, 6)
        }
        func_0055C030(t, 1.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    }
}

/* 5 */
void func_005EFCA0(Thing *t) {
    t->unk54A |= 0x1F;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    t->visible = 0;
}

/* ---- what it does next ---- */

#define IS_GROWLING(t) ((t)->unk520 == 4 || (t)->unk520 == 5)

/* Nobody is about. */
#ifndef VERSION_F2
void func_005EFCC0(Thing *t) {
    if (func_005F2650(t) != 0) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (rnd() & 7) {
        case 0:
        case 1:
        case 2:
            t->unkBA0 = 1;
            break;
        case 3:
            t->unkBA0 = 2;
            break;
        case 4:
        case 5:
            t->unkBA0 = 3;
            break;
        default:
            t->unkBA0 = 0;
            break;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    if (IS_GROWLING(t)) {
        t->act[2] = 10;
    }
    func_005F0900(t);
    t->unkC36 = 7;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EFCC0(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if ((t->act[0] == 1) && (t->act[1] == 0)) {
        switch ((func_001ADEF0(1) & 0xFFFF & 7)) {
        case 0:
        case 1:
        case 2:
            t->act[1] = 1;
            break;
        case 3:
            t->act[1] = 2;
            break;
        case 4:
        case 5:
            t->act[1] = 3;
            break;
        default:
            goto block_8;
        }
    } else {
block_8:
        t->act[1] = 0;
    }
    if (t->unk520 != 4) {
        if (t->unk520 == 5) {
            goto block_12;
        }
    } else {
block_12:
        t->act[2] = 0xA;
    }
    func_005F0900(t);
    t->unkC36 = 7;
}
#endif

#define IN_FRONT(t, a) ((t)->unkBD8 < (a) && (t)->unkBD8 > -(a))

/* Nearer to them, or growls. */
#define NEARER(t) \
    if (!((t)->unkBD4 <= 130.0f)) { \
        ACT12(t, 1, (rnd() & 1) + 5) \
    } else { \
        ACT12(t, 1, 0xD) \
    }

/* At its target: which attack, if any. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005EFDD0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    if ((who->unkBA0 & GAME(0x2000000, 0x8000)) || !(func_00191A70(who->unk38[1] - t->pos[1]) <= 310.0f)) {
        ACT12(t, 1, 0xD)
        return;
    }
    switch (t->unkBA3) {
    case 0:
        if (IN_FRONT(t, 0x2000) && t->unkBD4 <= 130.0f) {
            ACT12(t, 2, 0)
        } else if ((rnd() & 1) && func_00579740(t, who->kind) == 0 && IN_FRONT(t, 0x1800) && t->unkBD4 <= 600.0f) {
            ACT12(t, 2, 1)
        } else {
            NEARER(t)
        }
        break;
    case 1:
        if (IN_FRONT(t, 0x1000) && t->unkBD4 <= 600.0f) {
            ACT12(t, 2, 1)
        } else {
            NEARER(t)
        }
        break;
    case 2:
        if (t->unkBD4 < 50.0f && func_00579C60(t) != 0) {
            ACT12(t, 2, 2)
        } else if (IN_FRONT(t, 0x1800) && t->unkBD4 <= 600.0f) {
            ACT12(t, 2, 1)
        } else {
            ACT12(t, 1, 0xD)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005EFDD0(Thing *t) {
    s16 temp_v1_3;
    u8 var_v1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        if (!(FIELD(temp_s0, s32, 0xBB8) & 0x8DC8)) {
            if (!(func_00191A70(FIELD(temp_s0, f32, 0x3C) - t->pos[1]) <= 310.0f)) {
                goto block_4;
            }
            switch (t->unkBA3) {
            case 0:
                if (t->unkBD8 < 0x2000) {
                    if ((t->unkBD8 >= -0x1FFF) && (t->unkBD4 <= 130.0f)) {
                        t->act[0] = 2;
                        t->act[1] = 0;
                        return;
                    }
                    if ((func_001ADEF0(1) & 0xFFFF & 1) && !(func_00579740(t, FIELD(temp_s0, s8, 3)) & 0xFF) && (temp_v1_3 = t->unkBD8, ((temp_v1_3 < 0x1800) != 0)) && (temp_v1_3 >= -0x17FF) && (t->unkBD4 <= 600.0f)) {
                        var_v1 = 1;
                        t->act[0] = 2;
                    } else if (!(t->unkBD4 <= 130.0f)) {
                        t->act[0] = 1;
                        var_v1 = (func_001ADEF0(1) & 0xFFFF & 1) + 5;
                    } else {
                        var_v1 = 0xA;
                        t->act[0] = 1;
                    }
                    goto block_39;
                }
                if ((func_001ADEF0(1) & 0xFFFF & 1) && !(func_00579740(t, FIELD(temp_s0, s8, 3)) & 0xFF) && (temp_v1_3 = t->unkBD8, ((temp_v1_3 < 0x1800) != 0)) && (temp_v1_3 >= -0x17FF) && (t->unkBD4 <= 600.0f)) {
                    var_v1 = 1;
                    t->act[0] = 2;
                } else if (!(t->unkBD4 <= 130.0f)) {
                    t->act[0] = 1;
                    var_v1 = (func_001ADEF0(1) & 0xFFFF & 1) + 5;
                } else {
                    var_v1 = 0xA;
                    t->act[0] = 1;
                }
                goto block_39;
            case 1:
                if ((t->unkBD8 < 0x1000) && (t->unkBD8 >= -0xFFF) && (t->unkBD4 <= 600.0f)) {
                    t->act[0] = 2;
                    t->act[1] = 1;
                    return;
                }
                if (!(t->unkBD4 <= 130.0f)) {
                    t->act[0] = 1;
                    var_v1 = (func_001ADEF0(1) & 0xFFFF & 1) + 5;
                } else {
                    var_v1 = 0xA;
                    t->act[0] = 1;
                }
                goto block_39;
            case 2:
                if ((t->unkBD4 < 50.0f) && (var_v1 = 2, ((s8)func_00579C60(t) != 0))) {
                    t->act[0] = 2;
                } else {
                    if (t->unkBD8 < 0x1800) {
                        if ((t->unkBD8 >= -0x17FF) && (t->unkBD4 <= 600.0f)) {
                            var_v1 = 1;
                            t->act[0] = 2;
                        } else {
                            goto block_38;
                        }
                    } else {
block_38:
                        var_v1 = 0xA;
                        t->act[0] = 1;
                    }
                }
                goto block_39;
            }
        } else {
block_4:
            var_v1 = 0xA;
            t->act[0] = 1;
block_39:
            t->act[1] = var_v1;
        }
    }
}
#endif
#endif

/* By how its target is (func_00575E40; the result, or -1: it goes on). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005F00B0(Thing *t) {
    s8 how;
    s32 n;

    if (t->target == NULL) {
        return 0;
    }
    if (t->unkBA3 == 2) {
        how = func_00575E40(t, 0x10000, 0x10, 300.0f);
    } else {
        how = func_00575E40(t, 0x2AA8, 0x10, 600.0f);
    }
    switch (how) {
    case 1:
        ACT12(t, 1, (rnd() & 1) + 5)
        break;
    case 2:
        ACT12(t, 1, (rnd() & 1) + 9)
        break;
    case 3:
        n = rnd() & 0xF;
        if (n < 4) {
            ACT12(t, 1, 0xC)
        } else if (n < 6) {
            if (t->unkBA3 == 2) {
                ACT12(t, 1, 0xE)
            } else {
                ACT12(t, 1, 0xC)
            }
        } else if (n < 8) {
            if (t->unkBE8[0] != 2) {
                func_005EFDD0(t);
            } else {
                ACT12(t, 1, 0xD)
            }
        } else {
            ACT12(t, 1, 0xD)
        }
        break;
    case 4:
        func_005EFDD0(t);
        break;
    default:
        t->act[0] = 1;
        if (t->unkC27 == 6 && t->unkBA3 != 2) {
            t->act[1] = 0x10;
        } else if (t->unkC27 == 4) {
            if (t->act[1] == 8) {
                return -1;
            }
            t->act[1] = 8;
        } else {
            t->act[1] = 0xD;
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return how;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005F00B0(Thing *t) {
    f32 var_f12;
    s32 temp_v0;
    s32 var_a1;
    s64 temp_s0;

    u8 var_v0;

    if (t->target == NULL) {
        return 0;
    }
    if (t->unkBA3 == 2) {
        var_f12 = 300.0f;
        var_a1 = 0x10000;
    } else {
        var_a1 = 0x2AA8;
        var_f12 = 600.0f;
    }
    temp_s0 = (s8)(func_00575E40(t, var_a1, 0x10, var_f12));
    switch (temp_s0) {
    default:
        t->act[0] = 1;
        if (t->unkC27 == 6) {
            var_v0 = 0xD;
            if (t->unkBA3 != 2) {
                goto block_30;
            }
            goto block_26;
        }
block_26:
        var_v0 = 0xA;
        if (t->unkC27 == 4) {
            var_v0 = 8;
            if (t->act[1] == 8) {
                return -1;
            }
            goto block_30;
        }
block_30:
        t->act[1] = var_v0;
        t->act[2] = 0;
        t->act[3] = 0;
        return (s32)temp_s0;
    case 1:
        t->act[0] = 1;
        var_v0 = (func_001ADEF0(1) & 0xFFFF & 1) + 5;
        goto block_30;
    case 3:
        temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
        if (temp_v0 < 4) {
            var_v0 = 9;
            t->act[0] = 1;
            goto block_30;
        }
        if (temp_v0 < 6) {
            t->act[0] = 1;
            var_v0 = 9;
            if (t->unkBA3 == 2) {
                var_v0 = 0xB;
            }
            goto block_30;
        }
        if (temp_v0 < 8) {
            if (t->unkBE8[0] != 2) {
                func_005EFDD0(t);
            } else {
                var_v0 = 0xA;
                t->act[0] = 1;
                goto block_30;
            }
        } else {
            var_v0 = 0xA;
            t->act[0] = 1;
            goto block_30;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        return (s32)temp_s0;
    case 4:
        func_005EFDD0(t);
        t->act[2] = 0;
        t->act[3] = 0;
        return (s32)temp_s0;
    }
}
#endif
#endif

/* From a growl over to the next by a motion of its own; so to an attack with the tongue. */
#define JOINS(t) \
    if ((t)->act[0] == 1 && (t)->act[1] != 2 && (t)->act[1] != 0xD && IS_GROWLING(t)) { \
        (t)->act[2] = 10; \
    } else if ((t)->act[0] == 2 && ((t)->act[1] == 1 || (t)->act[1] == 2) && (t)->unk520 != 4 && (t)->unk520 != 5) { \
        (t)->act[2] = 12; \
    }

#define NOTICES(t) (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])

/* It has noticed someone. */
#ifdef NON_MATCHING   /* first draft */
void func_005F02B0(Thing *t) {
    s8 how;

    if (func_005F2650(t) != 0) {
        return;
    }
    ACT_WAS(t)
    if (NOTICES(t) < 250) {
        func_005EFCC0(t);
        return;
    }
    how = func_005F00B0(t);
    if (how >= 0) {
        if (t->act[0] == 1 && (how == 1 || how == 3) && (t->unkBD8 < -0x800 || t->unkBD8 > 0x800)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
        JOINS(t)
        func_005F0900(t);
        t->unkC36 = 7;
    }
}
#endif

/* What it did is over. */
#ifdef NON_MATCHING   /* first draft */
void func_005F0440(Thing *t) {
    if (func_005F2650(t) != 0) {
        return;
    }
    ACT_WAS(t)
    if (NOTICES(t) < 250) {
        func_005EFCC0(t);
        return;
    }
    if ((s8)func_005F00B0(t) >= 0) {
        JOINS(t)
        else if (t->act[0] == 1 && t->unkBD4 < 130.0f && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
        func_005F0900(t);
        t->unkC36 = 7;
    }
}
#endif

/* After a hit. */
void func_005F05D0(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        func_005F06E0(t, 4, 4);
    } else if (t->unk520 == 0x21) {
        func_005F06E0(t, 1, GAME(0xD, 0xA));
    } else {
        func_005F0440(t);
    }
}

/* After it fell: dies, or lies. */
#ifdef NON_MATCHING   /* first draft */
void func_005F0650(Thing *t) {
    if (t->hp <= 0) {
        switch (t->act[1]) {
        case 0:
            func_005F06E0(t, 4, 2);
            break;
        case 4:
            func_005F06E0(t, 4, 6);
            break;
        }
    } else {
        switch (t->act[1]) {
        case 0:
            func_005F06E0(t, 4, 3);
            break;
        case 4:
            func_005F06E0(t, 4, 7);
            break;
        }
    }
}
#endif

void func_005F06E0(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    func_005F0900(t);
    t->unkC36 = 7;
}

/* Which way the next goes (act[3]). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005F0730(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 3:
            t->act[3] = rnd() & 1;
            break;
        case 7:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 9:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 10:
            if (t->unkBD8 > 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 12:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->act[3] = rnd() & 1;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            if (t->unk520 == 4 || t->unk520 == 5 || t->unk520 == 0x1A || t->unk520 == 0x1B || t->unk520 == 0x1D
                || t->unk520 == 0x1E) {
                t->act[3] = 2;
            } else {
                t->act[3] = rnd() & 1;
            }
        }
        break;
    case 4:
        if (t->act[1] == 3 || t->act[1] == 7) {
            t->act[3] = rnd() & 7;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F0730(Thing *t) {
    u8 temp_a0_2;
    u8 temp_a1;

    u8 var_v1;

    temp_a1 = t->act[0];
    switch (temp_a1) {
    case 1:
        switch (t->act[1]) {
        case 3:
            var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
            t->act[3] = var_v1;
            break;
        case 7:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
                return;
            }
            t->act[3] = 0;
            break;
        case 9:
            if (t->unkBD8 < 0) {
                t->act[3] = 1;
                return;
            }
            t->act[3] = 0;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
            t->act[3] = var_v1;
            return;
        }
        if (temp_a1 == 3) {
        case 3:
            if (t->act[1] == 0) {
                var_v1 = 2;
                if ((u32)(t->unk520 - 4) >= 2) {
                    if (((u32)(t->unk520 - 0x1A) < 2) || (t->unk520 == 0x1D) || (t->unk520 == 0x1E)) {
                        var_v1 = 2;
                    } else {
                        var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
                    }
                }
                t->act[3] = var_v1;
                return;
            }
            if ((temp_a1 == 4) && ((temp_a0_2 = t->act[1], (temp_a0_2 == 3)) || (temp_a0_2 == 7))) {
                var_v1 = func_001ADEF0(1) & 0xFFFF & 7;
                t->act[3] = var_v1;
                return;
            }
            break;
        }
        if ((temp_a1 == 4) && ((temp_a0_2 = t->act[1], (temp_a0_2 == 3)) || (temp_a0_2 == 7))) {
            var_v1 = func_001ADEF0(1) & 0xFFFF & 7;
            t->act[3] = var_v1;
        }
        break;
    }
}
#endif
#endif

#define WAITS(t, least, more) (t)->unkE = (RANDOM(more) + (least)) / SKIP;

/* How long it does what it does now. */
#ifndef VERSION_F2
void func_005F0900(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 5:
            WAITS(t, 120, 480)
            break;
        case 2:
            t->unkE = (rnd() & 1) + 2;
            break;
        case 3:
            WAITS(t, 15, 15)
            break;
        case 4:
        case 10:
            WAITS(t, 30, 30)
            break;
        case 6:
        case 11:
        case 13:
            WAITS(t, 60, 60)
            break;
        case 7:
        case 9:
        case 12:
            WAITS(t, 120, 180)
            break;
        case 0x13:
            WAITS(t, 120, 180)
            break;
        }
        break;
    case 4:
        if (t->act[1] == 3 || t->act[1] == 7) {
            if (t->hp > 0) {
                t->unkE = func_00603260(t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    }
    func_005F0730(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F0900(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 5:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 480) + 0x78) / (s32)D_0023BF7C);
            break;
        case 2:
            t->unkE = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            break;
        case 3:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 15) + 0xF) / (s32)D_0023BF7C);
            break;
        case 4:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 30) + 0x1E) / (s32)D_0023BF7C);
            break;
        case 6:
        case 0xA:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
            break;
        case 7:
        case 9:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C);
            break;
        }
        break;
    case 4:
        if ((t->act[1] == 3) || (t->act[1] == 7)) {
            t->unkE = func_00603260(t, t->unkC2A);
            break;
        }
        break;
    }
    func_005F0730(t);
}
#endif

/* Only pushed. */
#define PUSHED(t) \
    func_005777B0(D_0023AC30, WORK(t)); \
    return 2;

#define FALLS_OFF(t) ACT12(t, 3, (t)->unkBA3 + 2)

/* By where it was hit. */
#define HIT_THERE(t) \
    t->act[0] = 3; \
    switch ((t)->pad140[0]) { \
    case 0: \
        (t)->act[1] = 0; \
        break; \
    case 1: \
        (t)->act[1] = 1; \
        break; \
    case 2: \
        (t)->act[1] = (t)->unkBA3 + 2; \
        break; \
    }

/* It was hit: 0 no more to do, 1 it does something else now, 2 it was only pushed. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005F0B50(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s8 how;

    t->unk11C = who;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        who->unkB1E = 6;
    }
    D_006F74F0[t->pad140[1]](t, 0);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(who);
    }
    how = func_0060F0C0(t, who, 1000);
    if (how == 1) {
        D_0071A030[t->set].unk45 = 1;
    } else if (how == 2) {
        D_0071A030[t->set].unk45 = 2;
    }
    ACT_WAS(t)
    switch (t->act[0]) {
    case 2:
        HURT(t) |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 2) {
                if (t->unkB24 != NULL) {
                    ((DrawObjFull *)t->unkB24)->unkB1E = 6;
                }
                func_00635610(t);
                return 0;
            }
            PUSHED(t)
        }
        if (t->unkBA3 != 0 && how != 0) {
            FALLS_OFF(t)
        } else {
            HIT_THERE(t)
        }
        break;
    case 3:
        if (t->unkBA3 != 0 && (t->act[1] == 0 || t->act[1] == 1) && how != 0) {
            FALLS_OFF(t)
        } else if (t->act[1] == 4) {
            ACT12(t, 3, 5)
        } else {
            PUSHED(t)
        }
        break;
    case 4:
        if (how == 1 && (t->act[1] == 1 || t->act[1] == 5)) {
            FALLS_OFF(t)
        } else {
            PUSHED(t)
        }
        break;
    default:
        if (t->act[1] == 0xF) {
            PUSHED(t)
        }
        if (t->unkBA3 != 0 && how != 0) {
            FALLS_OFF(t)
        } else if (t->act[1] == 0xE) {
            ACT12(t, 3, 5)
        } else {
            HIT_THERE(t)
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* ---- where it is ---- */

/* Moves it as its motion does, on what it is on. */
#ifdef NON_MATCHING   /* first draft */
void func_005F0EF0(Thing *t) {
    f32 m[16];
    f32 q[16];
    f32 s[16];

    if (t->unkBA3 == 0) {
        func_0018F7C0(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    } else if (t->act[0] == 1 && t->act[1] == GAME(0xF, 0xC)) {
        func_00190ED0(m, t->mtx);
    } else if (t->unkBA3 == 1) {
        func_0018F7C0(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        func_00191C20(WORK(t)->turn, q);
        func_00190DB0(m, q);
    } else if (t->unkBA3 == 2) {
        func_0018F7C0(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        func_00191C20(WORK(t)->turn, q);
        func_00190DB0(m, q);
    }
    if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190DB0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(t->unkC0, ROOT(t), m);
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    vec_add(t->pos, t->unkC0);
}
#endif

#define OWED(t)     (&FIELD(t, f32, 0xD8))  /* moves still to be made: as it lies, */
#define OWED_TO(t)  (&FIELD(t, f32, 0xE4))  /* and in the room */

/* Its matrix. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005F10B0(Thing *t) {
    f32 q[16];
    Vec3 v;

    func_0018F7C0(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    if (t->unkBA3 != 0) {
        func_00191C20(WORK(t)->turn, q);
        func_00190DB0(t->mtx, q);
    }
    func_001913A0(&v.x, OWED(t), t->mtx);
    t->pos[0] += v.x + OWED_TO(t)[0];
    t->pos[1] += v.y + OWED_TO(t)[1];
    t->pos[2] += v.z + OWED_TO(t)[2];
    OWED(t)[0] = OWED(t)[1] = OWED(t)[2] = 0.0f;
    OWED_TO(t)[0] = OWED_TO(t)[1] = OWED_TO(t)[2] = 0.0f;
    if (D_00306590.unk1A == 2 && D_00306590.unk1C == 0x1B && t->unkBA3 == 2) {
        if (!(t->pos[2] <= 11640)) {
            t->pos[2] = 11640;
        }
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F10B0(Thing *t) {
    u8 frame[0x80];
    Vec3 v;

    f32 *temp_s0;

    temp_s0 = t->mtx;
    func_0018F7C0(temp_s0);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], temp_s0);
    if (t->unkBA3 != 0) {
        func_00191C20((f32 *) &t->pushB.unk2[0xC], (f32 *)(frame + 0x30));
        func_00190DB0(temp_s0, (const f32 *)(frame + 0x30));
    }
    func_001913A0(&v.x, &t->unkD8, temp_s0);
    t->pos[0] += v.x + FIELD(t, f32, 0xE4);
    t->pos[1] += v.y + FIELD(t, f32, 0xE8);
    t->pos[2] += v.z + FIELD(t, f32, 0xEC);
    FIELD(t, s32, 0xE0) = 0;
    FIELD(t, s32, 0xDC) = 0;
    t->unkD8 = 0.0f;
    FIELD(t, f32, 0xEC) = 0.0f;
    FIELD(t, f32, 0xE8) = 0.0f;
    FIELD(t, f32, 0xE4) = 0.0f;
    t->mtx[0xC] = t->pos[0];
    t->mtx[0xD] = t->pos[1];
    t->mtx[0xE] = t->pos[2];
}
#endif
#endif

/* The heading from a to b as it goes sideways, by its motion. */
#define FACES(t, a, b) \
    if ((t)->unk520 == 0xA) { \
        (t)->rot[1] = func_00346C50(a, b) + 0x4000; \
    } else if ((t)->unk520 == 0xB) { \
        (t)->rot[1] = func_00346C50(a, b) - 0x4000; \
    } else { \
        (t)->rot[1] = func_00346C50(a, b); \
    }

/* How far it reaches the way it goes, and stands off a wall after the corner. */
#define SIDEWAYS(t) ((t)->unk520 == 0xA || (t)->unk520 == 0xB)

#define TO_CORNER(t, how) \
    ACT_WAS(t) \
    WORK(t)->was = (t)->unk520; \
    (t)->act[3] = (t)->act[1]; \
    (t)->act[1] = 0xF; \
    (t)->act[2] = (how);

/* On the floor or the ceiling: a wall ahead: it goes on that. */
#ifdef NON_MATCHING   /* first draft */
void func_005F11F0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];
    f32 step[4];
    f32 zero[4];
    f32 off;
    f32 len;
    s32 back;

    clear((u8 *)zero, 0xC);
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    if (SIDEWAYS(t)) {
        func_003405D0(60.0f / len, step, t->unkC0);
    } else {
        func_003405D0(100.0f / len, step, t->unkC0);
    }
    func_003404F0(to, step, t->pos);
    if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) == 0 || !ON_WALL(kind)) {
        return;
    }
    TO_CORNER(t, t->unkBA3 == 0 ? 2 : 3)
    back = 0;
    if (t->unkBA3 == 2) {
        if (func_001917C0(WORK(t)->normal, n) == 0.0f) {
            FACES(t, n, zero)
            back = 1;
        } else {
            FACES(t, zero, n)
        }
    } else {
        FACES(t, n, zero)
    }
    if (SIDEWAYS(t)) {
        off = 51.0f;
    } else {
        off = 101.0f;
    }
    t->unk54A |= 1;
    t->pos[0] = hit[0] + n[0] * off;
    t->pos[1] = hit[1] + n[1] * off;
    t->pos[2] = hit[2] + n[2] * off;
    func_005F10B0(t);
    if (back != 0) {
        t->rot[1] += -0x8000;
    }
    t->unkC36 = 7;
    *(Vec3 *)WORK(t)->at = *(Vec3 *)hit;
    *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
}
#endif

/* On a wall: down to the floor, up to the ceiling, or round a corner to the next wall. */
#ifdef NON_MATCHING   /* first draft */
void func_005F15A0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];
    f32 toIn[4];
    f32 was[4];
    f32 wasIn[4];
    f32 step[4];
    f32 zero[4];
    f32 m[16];
    f32 q[4];
    f32 off;
    f32 len;
    u8 how;

    clear((u8 *)zero, 0xC);
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    *(Vec3 *)to = *(Vec3 *)t->unkC0;
    if (SIDEWAYS(t)) {
        func_003405D0(60.0f / len, step, to);
        off = 51.0f;
    } else {
        func_003405D0(100.0f / len, step, to);
        off = 101.0f;
    }
    to[0] += step[0] + (t->pos[0] + WORK(t)->normal[0]);
    to[1] += step[1] + (t->pos[1] + WORK(t)->normal[1]);
    to[2] += step[2] + (t->pos[2] + WORK(t)->normal[2]);
    if (to[1] < WORK(t)->floor) {
        TO_CORNER(t, 2)
        FACES(t, zero, WORK(t)->normal)
        t->pos[1] = WORK(t)->floor + off;
        func_005F10B0(t);
        t->unkC36 = 7;
        return;
    }
    if (!(to[1] <= WORK(t)->ceiling)) {
        TO_CORNER(t, 3)
        FACES(t, WORK(t)->normal, zero)
        t->pos[1] = WORK(t)->ceiling - off;
        func_005F10B0(t);
        t->unkC36 = 7;
        return;
    }
    toIn[0] = to[0] - WORK(t)->normal[0] * 20.0f;
    toIn[1] = to[1] - WORK(t)->normal[1] * 20.0f;
    toIn[2] = to[2] - WORK(t)->normal[2] * 20.0f;
    func_003404F0(was, t->prevPos, WORK(t)->normal);
    wasIn[0] = was[0] - WORK(t)->normal[0] * 20.0f;
    wasIn[1] = was[1] - WORK(t)->normal[1] * 20.0f;
    wasIn[2] = was[2] - WORK(t)->normal[2] * 20.0f;
    if (func_005494C0(was, to, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        how = 2;
        TO_CORNER(t, 0)
    } else if (func_005494C0(to, toIn, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        how = 1;
    } else if (func_005494C0(toIn, wasIn, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        how = 3;
        TO_CORNER(t, 1)
    } else {    /* (nothing there: back) */
        *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
        func_006050D0(t);
        func_005F22D0(t);
        func_005F06E0(t, 1, 0);
        return;
    }
    if (how == 1) {
        func_00340560(WORK(t)->at, hit, step);
        *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
        func_00577E00(WORK(t)->turn, WORK(t)->normal, t->unkBA3);
        return;
    }
    if (how == 2) {
        FACES(t, n, zero)
        t->pos[0] = hit[0] + n[0] * off;
        t->pos[1] = hit[1] + n[1] * off;
        t->pos[2] = hit[2] + n[2] * off;
    } else {
        FACES(t, zero, n)
        t->pos[0] = hit[0] - (toIn[0] - to[0]) - n[0] * off;
        t->pos[1] = hit[1] - (toIn[1] - to[1]) - n[1] * off;
        t->pos[2] = hit[2] - (toIn[2] - to[2]) - n[2] * off;
    }
    func_005F10B0(t);
    func_00577D80(WORK(t)->normal, n, q);
    func_00191C20(q, m);
    if (m[8] == 1.0f) {
        m[8] = D_00239E30;
    }
    t->rot[1] += (s16)ANG(func_00191AE0(m[8]));
    *(Vec3 *)WORK(t)->at = *(Vec3 *)hit;
    *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
    t->unkC36 = 7;
}
#endif

/* Something in the way (or the wall's end) ahead: it turns square to it; whether there is. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005F1D90(Thing *t) {
    s8 there = 0;
    f32 len = func_00191690(t->unkC0);
    f32 r;
    s32 kind;
    f32 to[3];
    f32 hit[4];
    f32 n[4];
    f32 fromIn[4];
    f32 toIn[4];

    if (len <= 0.0f) {
        return 0;
    }
    r = 2.0f * (101.0f * t->scale[2]);
    func_003405D0(r / len, to, t->unkC0);
    func_003404F0(to, to, t->pos);
    fromIn[0] = t->pos[0] - WORK(t)->normal[0] * 20.0f;
    fromIn[1] = t->pos[1];
    fromIn[2] = t->pos[2] - WORK(t)->normal[2] * 20.0f;
    toIn[0] = to[0] - WORK(t)->normal[0] * 20.0f;
    toIn[1] = to[1];
    toIn[2] = to[2] - WORK(t)->normal[2] * 20.0f;
    if (t->unkBA3 == 1 && to[1] < WORK(t)->floor) {
        there = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] -= r;
    } else if (t->unkBA3 == 1 && !(to[1] <= WORK(t)->ceiling)) {
        there = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] += r;
    } else if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003405D0(-r, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    } else if (func_005494C0(toIn, fromIn, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003405D0(r, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    }
    if (there != 0) {
        TURNS(t, (s16)(func_005F3570(t, to) - t->rot[1]), t->unkBDA)
    }
    return there;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005F1D90(Thing *t) {
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    s32 sp8C[0x10];         /* (what is known: its address is handed on) */
    f32 sp70[0x10];         /* (what is known: its address is handed on) */
    f32 sp60[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    s64 var_s0;

    u8 temp_v1;

    var_s0 = 0;
    if (t->unkC38 & 1) {
        return 0;
    }
    temp_f0 = func_00191690(t->unkC0);
    if (temp_f0 <= 0.0f) {
        return 0;
    }
    temp_f20 = 2.0f * (101.0f * t->scale[2]);
    func_003405D0(temp_f20 / temp_f0, &v3.x, t->unkC0);
    func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) t->pos));
    v2.x = t->pos[0] - (FIELD(t, f32, 0xD18) * 20.0f);
    v2.y = t->pos[1];
    v2.z = t->pos[2] - (FIELD(t, f32, 0xD20) * 20.0f);
    v.x = v3.x - (FIELD(t, f32, 0xD18) * 20.0f);
    temp_f2 = v3.y;
    v.y = temp_f2;
    v.z = v3.z - (FIELD(t, f32, 0xD20) * 20.0f);
    temp_v1 = t->unkBA3;
    if ((temp_v1 == 1) && (temp_f2 < FIELD(t, f32, 0xD44))) {
        var_s0 = (s8)(1);
        FIELD(&v3.x, f32, 0) = t->pos[0];
        FIELD(&v3.x, f32, 4) = (f32)t->pos[1];
        FIELD(&v3.x, f32, 8) = (f32)t->pos[2];
        v3.y -= temp_f20;
    } else if ((temp_v1 == 1) && !(temp_f2 <= FIELD(t, f32, 0xD40))) {
        var_s0 = (s8)(1);
        FIELD(&v3.x, f32, 0) = t->pos[0];
        FIELD(&v3.x, f32, 4) = (f32)t->pos[1];
        FIELD(&v3.x, f32, 8) = (f32)t->pos[2];
        v3.y += temp_f20;
    } else {
        if (func_005494C0(t->pos, &v3.x, sp70, sp60, -1, 0, sp8C) != 0) {
            if ((sp8C[0] & 1) && (sp8C[0] & 0x100000)) {
                func_003405D0(-temp_f20, &v3.x, sp60);
                func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) t->pos));
                goto block_19;
            }
            goto block_15;
        }
block_15:
        if ((func_005494C0(&v.x, &v2.x, sp70, sp60, -1, 0, sp8C) != 0) && (sp8C[0] & 1) && (sp8C[0] & 0x100000)) {
            func_003405D0(temp_f20, &v3.x, sp60);
            func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) t->pos));
block_19:
            var_s0 = 1;
        }
    }
    if (var_s0 != 0) {
        t->rot[1] += func_006034E0((s16)(s16)((s16)((func_005F3570(t, &v3.x) - t->rot[1]))), t->unkBDA);
    }
    return (s32)var_s0;
}
#endif
#endif

typedef struct {
    f32 v[4][3];
} Probes;
extern Probes D_006DBCF0;
extern Probes D_006DBD20;

/* The nearest wall of four sides: how it is turned to it, its normal and where. */
#ifdef NON_MATCHING   /* first draft */
s16 func_005F2050(Thing *t, f32 *normal, f32 *at) {
    Probes to = D_006DBCF0;
    Probes from = D_006DBD20;
    f32 hit[4][3];
    f32 best[4];
    f32 n[4];
    f32 pad[3];
    s32 kind;
    f32 near = 10000;
    f32 d;
    s8 which = -1;
    s16 turn = 0;
    s8 i;

    clear((u8 *)pad, 0xC);
    for (i = 0; i < 4; i++) {
        func_003404F0(to.v[i], to.v[i], t->pos);
        func_003404F0(from.v[i], from.v[i], t->pos);
        if (func_005494C0(from.v[i], to.v[i], hit[i], n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
            d = func_001916E0(t->pos, hit[i]);
            if (d < near) {
                near = d;
                which = i;
                *(Vec3 *)best = *(Vec3 *)n;
            }
        }
    }
    if (which >= 0) {
        turn = func_00346C50(t->pos, hit[which]) - t->rot[1];
        if (normal != NULL) {
            *(Vec3 *)normal = *(Vec3 *)best;
        }
        if (at != NULL) {
            *(Vec3 *)at = *(Vec3 *)hit[which];
        }
    }
    return turn;
}
#endif

/* Back on its wall. */
#ifdef NON_MATCHING   /* first draft */
void func_005F22D0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];
    f32 from[4];

    from[0] = t->pos[0] + 50.0f * WORK(t)->normal[0];
    from[1] = t->pos[1] + WORK(t)->normal[1];
    from[2] = t->pos[2] + 50.0f * WORK(t)->normal[2];
    to[0] = t->pos[0] - 100.0f * WORK(t)->normal[0];
    to[1] = t->pos[1] - WORK(t)->normal[1];
    to[2] = t->pos[2] - 100.0f * WORK(t)->normal[2];
    if (func_005494C0(from, to, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003404F0(t->pos, hit, WORK(t)->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}
#endif

/* On a slope or a stair: as steep as that is. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005F23E0(Thing *t) {
    Vec3 v = D_006DBD50;
    f32 ahead[3];
    f32 here[3];
    f32 flat[3];
    u8 kind;
    f32 d;
    f32 run;
    f32 a;

    if (t->unkBA5 == 1) {
        return;
    }
    if (t->unkBA3 != 0) {
        t->rot[0] = 0;
        return;
    }
    func_00191590(&v.x, RAD(t->rot[1]));
    func_003404F0(ahead, &v.x, t->pos);
    ahead[1] = func_005E5B40(ahead, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (!(ahead[1] <= t->pos[1])) {
        d = ahead[1] - t->pos[1];
    } else {
        d = t->pos[1] - ahead[1];
    }
    if (!(d <= 5.0f) && d < 99.0f) {
        here[0] = t->pos[0];
        here[1] = t->unk170;
        here[2] = t->pos[2];
        flat[0] = ahead[0];
        flat[1] = here[1];
        flat[2] = ahead[2];
        run = func_001916E0(here, flat);
        d = func_001916E0(here, ahead);
        if (d == 0.0f) {
            d = D_00239CE4;
        }
        a = func_00191AD0(run / d);
        if (here[1] <= ahead[1]) {
            t->rot[0] = -(s16)ANG(a);
        } else {
            t->rot[0] = ANG(a);
        }
    } else {
        t->rot[0] = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern Vec3 F2_D_0071D9C0;

void func_005F23E0(Thing *t) {
    u8 frame[0x90];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 var_f0;
    f32 var_f1;

    s64 var_v1;

    FIELD((frame + 0x40), s64, 0) = (s64)FIELD(&F2_D_0071D9C0, s64, 0);
    FIELD((frame + 0x40), f32, 8) = (f32)F2_D_0071D9C0.z;
    if ((D_00306590.unk1A == 0xF) && (t->unkBA5 != 1)) {
        if (t->unkBA3 != 0) {
            t->rot[0] = 0;
            return;
        }
        func_00191590((f32 *)(frame + 0x40), (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        func_003404F0((f32 *)(frame + 0x50), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) t->pos));
        FIELD(frame, Vec3, 0x50).y = func_005E5B40((f32 *)(frame + 0x50), (frame + 0x8F), 0xFF);
        if (FIELD(frame, u8, 0x8F) != 0xFF) {
            temp_f0 = FIELD(frame, Vec3, 0x50).y;
            if (!(temp_f0 <= t->pos[1])) {
                var_f1 = temp_f0 - t->pos[1];
            } else {
                var_f1 = t->pos[1] - temp_f0;
            }
            if (!(var_f1 <= 5.0f) && (var_f1 < 99.0f)) {
                FIELD(&v2.x, s64, 0) = (s64)FIELD((frame + 0x50), s64, 0);
                FIELD(&v2.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x50).z;
                v3.x = t->pos[0];
                v3.y = t->unk170;
                v3.z = t->pos[2];
                v.x = v2.x;
                v.y = v3.y;
                v.z = v2.z;
                temp_f20 = func_001916E0(&v3.x, &v.x);
                var_f0 = func_001916E0(&v3.x, &v2.x);
                if (var_f0 == 0.0f) {
                    var_f0 = D_00239CE4;
                }
                temp_f0_2 = func_00191AD0(temp_f20 / var_f0);
                if (v3.y <= v2.y) {
                    var_v1 = -((s16)((((s16)((s32)(0.5f + ((65536.0f * temp_f0_2) / D_00239E18)))) & 0xFFFF)));
                } else {
                    var_v1 = (s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / D_00239E18));
                }
                t->rot[0] = (s16)var_v1;
            } else {
                t->rot[0] = 0;
            }
        }
    }
}
#endif
#endif

extern u32 D_0048ADA0[];

/* In one of hellfire's rooms (0x23) it goes for what makes a noise there (event flags 0x85 to 0x87). */
s32 func_005F2650(Thing *t) {
    if (D_00306590.unk1A != 2 || D_00306590.unk1C != 0x23) {
        return 0;
    }
    if (t->unkBA3 == 0) {
        if (t->act[1] != 0xF && t->act[1] < 0x12) {
            if ((D_0048ADA0[0] & 0x20) || (D_0048ADA0[0] & 0x40) || (D_0048ADA0[0] & 0x80)) {
                func_005F06E0(t, 1, 0x12);
                if (D_0048ADA0[0] & 0x20) {
                    t->act[3] = 0x85;
                } else if (D_0048ADA0[0] & 0x40) {
                    t->act[3] = 0x86;
                } else if (D_0048ADA0[0] & 0x80) {
                    t->act[3] = 0x87;
                }
                return 1;
            }
        }
    }
    return 0;
}

/* It falls drop, at first upwards by up: its speed, and unkE for how long. */
void func_005F2750(Thing *t, f32 drop, f32 up) {
    f32 g = SKIP;

    FALL(t)[1] = up;
    t->unkD0 = g;
    t->unkE = (up + func_00341860(up * up + 2.0f * g * drop)) / g;
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* ---- its motions ---- */

/* Motion from frame `start` on (if it is that already: on with it). */
void func_005F2810(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == 1 && t->unk520 != 8 && t->unk520 != 9 && t->unk520 != 0xE && t->unk520 != 0xF
                   && t->unk520 != 0x10 && t->unk520 != 0x11 && t->unk520 != 0x26 && t->unk520 != 0x13) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

#define LAYER8(t, i, T, o) FIELD(&(t)->layers[i], T, o)

/* The tongue out at `to`: how long (unkC40), and by a mix of the motions ahead and down. */
#ifdef NON_MATCHING   /* first draft */
void func_005F28F0(Thing *t, const f32 *to) {
    Vec3 up = D_006DBD60;
    Vec3 ofs = D_006DBD70;
    f32 zero[3];
    f32 q[4];
    f32 m[16];
    f32 dir[4];
    f32 from[4];
    s16 way[4];
    f32 d;
    f32 w;
    s16 a = 0;
    s16 i;

    clear((u8 *)zero, 0xC);
    switch (t->unkBA3) {
    case 0:
        func_003404F0(from, t->pos, &ofs.x);
        break;
    case 1:
        func_003405D0(50.0f, &ofs.x, WORK(t)->normal);
        func_003404F0(from, t->pos, &ofs.x);
        break;
    case 2:
        func_00340560(from, t->pos, &ofs.x);
        break;
    }
    func_00346CD0(way, to, from);
    d = func_001916E0(to, from);
    func_00340410(dir, to, from);
    d += 100.0f;
    if (!(d <= 600.0f)) {
        t->unkC40 = D_00239E84;
    } else {
        t->unkC40 = d / 450.0f;
    }
    switch (t->unkBA3) {
    case 0:
        a = way[0] - t->rot[0];
        break;
    case 1:
        func_00577D80(WORK(t)->normal, &up.x, q);
        func_00191C20(q, m);
        func_00191410(dir, m);
        func_00346CD0(way, dir, zero);
        a = way[0];
        break;
    case 2:
        a = -way[0];
        break;
    }
    if (a == -0x4000) {
        func_005F2810(t, 0x1B, 0.0f);
    } else if (a == 0) {
        func_005F2810(t, 0x1A, 0.0f);
    } else if (a > -0x4000 && a < 0) {
        w = 1.0f - (f32)-a / 16384.0f;
        func_005F2810(t, 0x1A, 0.0f);
        for (i = 0; i < (u8)t->unk524; i++) {
            FIELD(t, f32, 0x4FC) = ROOT(t)[0];
            FIELD(t, f32, 0x500) = ROOT(t)[1];
            FIELD(t, f32, 0x504) = ROOT(t)[2];
            LAYER8(t, i, s8, 0xD) |= 8;
            LAYER8(t, i, s16, 0x18) = 2;
            LAYER8(t, i, s32, 0x10) = 0;
            LAYER8(t, i, f32, 0x14) = w;
        }
        func_0055CB70(t, 0xFD, 0, 0.0f, 1);
        w = LAYER8(t, 0, f32, 0x14);
        func_0055CB30((DrawObjFull *)t, 0, w, 1.0f - w);
        t->act[2] = 2;
    } else {
        if (t->unkBA3 == 2) {
            func_005F2810(t, 0x1B, 0.0f);
        } else {
            func_005F2810(t, 0x1A, 0.0f);
        }
        t->unkC40 = 1.0f;
    }
}
#endif

/* Both motions of that mix on; whether they are over. */
u8 func_005F2C80(Thing *t, f32 speed) {
    u8 r;
    f32 w;

    func_00543410((DrawObjFull *)t, speed);
    func_0055CE10((DrawObjFull *)t, 0, speed, 1);
    func_0055BE60((DrawObjFull *)t, 1, speed);
    r = func_0055CE10((DrawObjFull *)t, 0, speed, 0);
    w = LAYER8(t, 0, f32, 0x14);
    func_0055CB30((DrawObjFull *)t, 0, w, 1.0f - w);
    func_0055C3D0(t, t->model->unk0);
    return r;
}

/* The first one. */
void func_005F2D30(Thing *t) {
    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            func_00578150(t, 0x2C, 0.0f, 0.0f);
        } else {
            func_00578150(t, 0x30, 0.0f, 0.0f);
        }
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(t);
}

/* After a corner: the one for step `step`. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005F2DC0(Thing *t, s8 step) {
    switch (step) {
    case 1:
    case 5:
        func_005F2810(t, 6, 0.0f);
        break;
    case 6:
    case 0xB:
    case 0x11:
        func_005F2810(t, 7, 0.0f);
        break;
    case 7:
    case 9:
    case 0xC:
        switch (t->unk520) {
        case 0xE:
        case 0x10:
            func_005F2810(t, 0xA, 0.0f);
            break;
        case 0xF:
        case 0x11:
            func_005F2810(t, 0xB, 0.0f);
            break;
        }
        break;
    default:
        BY_SURFACE(t, 0, 1, 0.0f)
        break;
    }
    func_0055C4E0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F2DC0(Thing *t, s8 step) {
    switch (((s8)(step))) {
    default:
        switch (t->unkBA3) {
        case 0:
            func_005F2810(t, 0, 0.0f);
            break;
        case 1:
            func_005F2810(t, 0, 0.0f);
            break;
        case 2:
            func_005F2810(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
    case 5:
        func_005F2810(t, 6, 0.0f);
        break;
    case 6:
    case 0xE:
        func_005F2810(t, 7, 0.0f);
        break;
    case 7:
    case 9:
        switch (t->unk520) {
        case 0xE:
        case 0x10:
            func_005F2810(t, 0xA, 0.0f);
            break;
        case 0xF:
        case 0x11:
            func_005F2810(t, 0xB, 0.0f);
            break;
        }
        break;
    }
    func_0055C4E0(t);
}
#endif
#endif

/* From a growl back to standing (10, 11), and the other way round (12, 13). */
void func_005F2F30(Thing *t) {
    switch (t->act[2]) {
    case 10:
        t->act[2]++;
        func_005F2810(t, 0x15, 0.0f);
        break;
    case 11:
        if (ENDED(t, 1.0f)) {
            t->act[2] = 0;
        }
        break;
    case 12:
        t->act[2]++;
        BY_SURFACE(t, 0x16, 0x17, 0.0f)
        break;
    case 13:
        if (t->layers[0].unk0 == 22.0f) {
            t->act[2] = 0;
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* ---- its head ---- */

#ifdef NON_MATCHING   /* first draft */
void func_005F3060(Thing *t) {
    WORK(t)->lookStep = 0;
    WORK(t)->look[0] = WORK(t)->look[1] = WORK(t)->lookTo[0] = WORK(t)->lookTo[1] = WORK(t)->lookD[0] =
        WORK(t)->lookD[1] = 0;
}
#endif

#define LOOKS_ON(t, to) \
    to[0] = -WORK(t)->lookTo[0]; \
    to[1] = 0; \
    to[2] = WORK(t)->lookTo[1]; \
    func_005F3350(t, to);

/* The head goes about: how 1 somewhere else, 2 back, 0 on. */
#ifdef NON_MATCHING   /* first draft */
void func_005F3090(Thing *t, s8 how) {
    s16 to[4];
    s16 n;

    if (how == 2) {
        WORK(t)->lookStep = 0;
    }
    if (how != 0 && WORK(t)->lookStep != 0) {
        return;
    }
    switch (WORK(t)->lookStep) {
    case 0:
        if (how == 1) {
            WORK(t)->lookStep++;
            WORK(t)->lookTo[0] = (rnd() & 0xFFF) + 0xFFF;
            if (WORK(t)->look[1] != 0) {
                n = (rnd() & 0x1FFF) * 2;
                if (WORK(t)->look[1] > 0) {
                    WORK(t)->lookTo[1] = -n;
                } else {
                    WORK(t)->lookTo[1] = n;
                }
            } else {
                WORK(t)->lookTo[1] = ((rnd() & 0x1FFF) - 0xFFF) * 2;
            }
            WORK(t)->lookTime = 4;
            LOOKS_ON(t, to)
        } else if (how == 2) {
            WORK(t)->lookTo[0] = 0;
            WORK(t)->lookTo[1] = 0;
            WORK(t)->lookTime = 10;
            to[2] = to[1] = to[0] = 0;
            func_005F3350(t, to);
        } else {
            LOOKS_ON(t, to)
        }
        break;
    case 1:
        if (WORK(t)->lookTime == 0) {
            WORK(t)->lookStep++;
            if (WORK(t)->lookD[0] > 0) {
                WORK(t)->lookTo[0] = -(WORK(t)->look[0] - 0x111);
            } else if (WORK(t)->lookD[0] < 0) {
                WORK(t)->lookTo[0] = -(WORK(t)->look[0] + 0x111);
            }
            if (WORK(t)->lookD[1] > 0) {
                WORK(t)->lookTo[1] = WORK(t)->look[1] - 0x111;
            } else if (WORK(t)->lookD[1] < 0) {
                WORK(t)->lookTo[1] = WORK(t)->look[1] + 0x111;
            }
            WORK(t)->lookTime = 2;
        }
        LOOKS_ON(t, to)
        break;
    case 2:
        LOOKS_ON(t, to)
        if (WORK(t)->lookTime == 0) {
            WORK(t)->lookStep = 0;
        }
        break;
    }
}
#endif

/* The head towards `to` (within 0x17FF), a frame's part. */
#ifdef NON_MATCHING   /* first draft */
void func_005F3350(Thing *t, s16 *to) {
    FlBone **b;

    if (to[2] > 0x17FF) {
        to[2] = 0x17FF;
    }
    if (to[2] < -0x17FF) {
        to[2] = -0x17FF;
    }
    if (to[0] > 0x17FF) {
        to[0] = 0x17FF;
    }
    if (to[0] < -0x17FF) {
        to[0] = -0x17FF;
    }
    if (WORK(t)->lookTime == 0) {
        WORK(t)->lookTime = 1;
    }
    WORK(t)->lookD[0] = (to[0] - WORK(t)->look[0]) / WORK(t)->lookTime;
    WORK(t)->lookD[1] = (to[2] - WORK(t)->look[1]) / WORK(t)->lookTime;
    WORK(t)->lookTime--;
    WORK(t)->look[0] += WORK(t)->lookD[0];
    WORK(t)->look[1] += WORK(t)->lookD[1];
    to[0] = WORK(t)->look[0];
    to[2] = WORK(t)->look[1];
    b = BONES(t);
    to[0] += (s16)ANG(b[15]->cur[1][0]);
    to[1] += (s16)ANG(b[15]->cur[1][1]);
    to[2] += (s16)ANG(b[15]->cur[1][2]);
    func_00340310(to[0], to[1], to[2], (f32 *)b[15]->local);
    func_00192C00(b[21], (f32 *)b[4]->world, b[20]->cur[0][0], b[20]->cur[0][1], b[20]->cur[0][2]);
}
#endif

/* The heading from it to a place, as it lies on what it is on. */
#ifdef NON_MATCHING   /* first draft */
s16 func_005F3570(Thing *t, const f32 *at) {
    Vec3 up = D_006DBD80;
    Vec3 down = D_006DBD90;
    f32 zero[3];
    f32 q[4];
    f32 a[4];
    f32 b[4];
    f32 m[16];
    f32 v[4];

    clear((u8 *)zero, 0xC);
    switch (t->unkBA3) {
    case 0:
        return func_00346C50(t->pos, at);
    case 1:
        func_00577D80(WORK(t)->normal, &up.x, q);
        func_00191C20(q, m);
        func_00340410(v, at, t->pos);
        func_00191410(v, m);
        return func_00346C50(zero, v);
    case 2:
        func_00577D80(&down.x, WORK(t)->normal, a);
        func_00577D80(WORK(t)->normal, &up.x, b);
        func_00191D30(a, b, q);
        func_00191C20(q, m);
        func_00340410(v, at, t->pos);
        func_00191410(v, m);
        return func_00346C50(zero, v);
    }
    return 0;
}
#endif

/* ---- (shared) turns ---- */

/* The turn from direction a to b. */
#ifdef NON_MATCHING   /* first draft */
void func_00577D80(const f32 *a, const f32 *b, f32 *q) {
    f32 half[4];
    f32 v[4];

    func_003404F0(half, a, b);
    func_00191750(half);
    func_00191820(v, a, half);
    q[0] = v[0];
    q[1] = v[1];
    q[2] = v[2];
    q[3] = func_001917C0(a, half);
}
#endif

/* The turn from upright to surface normal n: on the floor (0), a wall (1), the ceiling (2). */
void func_00577E00(f32 *q, const f32 *n, s8 on) {
    Vec3 up = D_006D61F0;
    Vec3 side = D_006D6200;
    f32 a[4];
    f32 b[4];

    switch (on) {
    case 1:
        func_00577D80(&up.x, n, q);
        break;
    case 2:
        func_00577D80(&up.x, n, a);
        func_00577D80(n, &side.x, b);
        func_00191D30(a, b, q);
        break;
    default:
        q[0] = q[1] = q[2] = 0.0f;
        q[3] = 1.0f;
        break;
    }
}

/* From a surface with normal n to the floor: its heading there. */
#ifdef NON_MATCHING   /* first draft */
void func_00577F80(Thing *t, const f32 *n) {
    Vec3 v = D_006D6210;
    Vec3 up = D_006D6220;
    f32 zero[3];
    f32 m[16];
    f32 to[4];
    f32 axis[4];
    f32 c;
    f32 s;
    f32 d;

    clear((u8 *)zero, 0xC);
    func_00340310(0, t->rot[1], 0, m);
    func_00191410(&v.x, m);
    func_00191820(axis, &up.x, n);
    if (axis[0] == 0.0f && axis[1] == 0.0f && axis[2] == 0.0f) {
        return;
    }
    func_00191750(axis);
    d = axis[0] * axis[0] + axis[2] * axis[2];
    c = axis[0] * axis[0] - axis[2] * axis[2];
    s = -2.0f * (axis[0] * axis[2]);
    to[1] = 0.0f;
    to[0] = (s * v.z - c * v.x) / d;
    to[2] = (s * v.x + c * v.z) / d;
    t->rot[1] = func_00346C50(to, zero);
}
#endif

/* The end of the tongue round the held one's neck: his head's matrix, thicker as it swallows. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0054DF70(TongueTask *k) {
    Vec3 v = D_006D5490;
    Thing *t = k->who;
    DrawObjFull *held = k->held;
    f32 thick = 1.0f;
    f32 f;
    u16 m = FIELD(t, u16, 0x1F2);

    if (m != 0x15E && m != 0x15F) {
        k->step = 0xFF;
    }
    switch (k->step) {
    case 0:
        k->step++;
        t->parts[3] = 1;
        k->held = held = t->target;
        /* fallthrough */
    case 1:
        *(Mat44 *)BONES(t)[k->bone] = *(Mat44 *)BONES(held)[20];
        f = t->layers[0].unk0;
        switch (FIELD(t, u16, 0x1F2)) {
        case 0x15E:
            if (f < 24.0f) {
                if (f < 18.0f) {
                    k->step = 0xFF;
                    return;
                }
                if (f <= 22.0f) {
                    thick = 0.375f * (f - 18.0f);
                } else {
                    thick = 1.5f + -0.25f * (f - 22.0f);
                }
            }
            break;
        case 0x15F:
            if (!(f <= 4.0f)) {
                if (f <= 6.0f) {
                    thick = 1.0f + 0.25f * (f - 4.0f);
                } else if (f <= 10.0f) {
                    thick = 1.5f + -0.375f * (f - 6.0f);
                } else {
                    k->step = 0xFF;
                    return;
                }
            }
            break;
        }
        if (thick != 1.0f) {
            func_0018F980(thick, (f32 *)BONES(t)[k->bone]);
        }
        *(Mat44 *)BONES(t)[k->bone - 1] = *(Mat44 *)BONES(held)[20];
        func_00191590(&v.x, RAD(held->unk92));
        BONES(t)[k->bone - 1]->world[3][0] += v.x * FIELD(held, f32, 0xB4);
        BONES(t)[k->bone - 1]->world[3][1] += v.y * FIELD(held, f32, 0xB8);
        BONES(t)[k->bone - 1]->world[3][2] += v.z * FIELD(held, f32, 0xBC);
        if (WORK(t)->whole != 0) {
            k->step = 0xFF;
        }
        break;
    default:
        WORK(t)->whole = 1;
        t->parts[3] = 0;
        func_005436F0(k);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0054DF70(TongueTask *k) {
    Vec3 v;
    f32 temp_f2;
    f32 var_f12;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    u16 temp_a0;
    u16 temp_a0_2;
    u8 temp_v1;
    u8 *temp_s1;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    u8 *var_a1_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a3;

    u8 *var_s0;

    var_f12 = 1.0f;
    FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006D5490, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)D_006D5490.z;
    temp_s1 = FIELD(k, u8 *, 0x28);
    var_s0 = FIELD(k, u8 *, 0x24);
    temp_a0 = FIELD(temp_s1, u16, 0x1F2);
    if ((temp_a0 != 0x15E) && (temp_a0 != 0x15F)) {
        FIELD(k, u8, 8) = 0xFF;
    }
    temp_v1 = FIELD(k, u8, 8);
    switch (temp_v1) {
    default:
        FIELD(temp_s1, s8, 0xD4A) = 1;
        FIELD(((FIELD(k, u8, 4) & 3) + (u8 *)temp_s1), s8, 0xF4) = 0;
        func_005436F0(k);
        break;
    case 0:
        FIELD(k, u8, 8) = (u8)(temp_v1 + 1);
        FIELD(((FIELD(k, u8, 4) & 3) + (u8 *)temp_s1), s8, 0xF4) = 1;
        var_s0 = FIELD(temp_s1, u8 *, 0x24);
        FIELD(k, u8 *, 0x24) = var_s0;
        goto block_7;
        break;
    case 1:
        block_7:
                var_a1 = 8;
                var_a3 = FIELD(FIELD(var_s0, u8 *, 0x34), u8 *, 0x870);
                var_a2 = FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x820);
                do {
                    var_a1 -= 1;
                    temp_v1_2 = FIELD(var_a3, s32, 4);
                    FIELD(var_a2, s32, 0) = (s32)FIELD(var_a3, s32, 0);
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(var_a2, s32, 4) = temp_v1_2;
                    var_a2 = (u8 *)((u8 *)var_a2 + 8);
                } while (var_a1 > 0);
                temp_a0_2 = FIELD(temp_s1, u16, 0x1F2);
                temp_f2 = FIELD(temp_s1, f32, 0x1E4);
                switch (temp_a0_2) {
        case 0x15E:
                    if (temp_f2 < 24.0f) {
                        if (temp_f2 < 18.0f) {
                            FIELD(k, u8, 8) = 0xFF;
                            return;
                        }
                        if (temp_f2 <= 22.0f) {
                            var_f12 = 0.375f * (temp_f2 - 18.0f);
                        } else {
                            var_f12 = 1.5f + (-0.25f * (temp_f2 - 22.0f));
                        }
                        goto block_24;
                    }
                    if ((temp_a0_2 == 0x15F) && !(temp_f2 <= 4.0f)) {
                        if (temp_f2 <= 6.0f) {
                            var_f12 = 1.0f + (0.25f * (temp_f2 - 4.0f));
                            goto block_24;
                        }
                        if (temp_f2 <= 10.0f) {
                            var_f12 = 1.5f + (-0.375f * (temp_f2 - 6.0f));
                            goto block_24;
                        }
                        FIELD(k, u8, 8) = 0xFF;
                        return;
                    }
        default:
        block_24:
                    if (var_f12 != 1.0f) {
                        func_0018F980(var_f12, FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), f32 *, 0x820));
                    }
                    var_a0 = 8;
                    var_a2_2 = FIELD(FIELD(var_s0, u8 *, 0x34), u8 *, 0x870);
                    var_a1_2 = FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x81C);
                    do {
                        var_a0 -= 1;
                        temp_v0 = FIELD(var_a2_2, s32, 4);
                        FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                        FIELD(var_a1_2, s32, 4) = temp_v0;
                        var_a1_2 = (u8 *)((u8 *)var_a1_2 + 8);
                    } while (var_a0 > 0);
                    func_00191590(&v.x, (D_00239E18 * (f32)FIELD(var_s0, u16, 0x92)) / 65536.0f);
                    temp_v1_3 = FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x81C);
                    FIELD(temp_v1_3, f32, 0x30) += (v.x * FIELD(var_s0, f32, 0xB4));
                    temp_v1_4 = FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x81C);
                    FIELD(temp_v1_4, f32, 0x34) += (v.y * FIELD(var_s0, f32, 0xB8));
                    temp_v1_5 = FIELD(((FIELD(k, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x81C);
                    FIELD(temp_v1_5, f32, 0x38) += (v.z * FIELD(var_s0, f32, 0xBC));
                    if (FIELD(temp_s1, s8, 0xD4A) != 0) {
                        FIELD(k, u8, 8) = 0xFF;
                    }
                }
        break;
    }
}
#endif
#endif

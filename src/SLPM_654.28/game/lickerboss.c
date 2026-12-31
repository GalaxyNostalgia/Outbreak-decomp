#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "model.h"
#include "effect.h"
#include "leech.h"

/* GAME.BIN: enemy kind 0xC (D_006D7110; model 0x14): hellfire's boss, the big licker in the wall over the hall
   (room 0x23): it strikes with the tongue (2, 0), catches who is under it (2, 1 and 2, 2), and beats about with its
   legs (2, 3); every 500 hp it does that at once. */

typedef void (*BossFn)(Thing *t);

/* Its own work, from the thing's 0xCD8 on (as the lickers': licker.c). */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    u8 pad28[0x5A - 0x28];
    u8 whole;           /* 0x5A: (its tongue isn't in anyone) */
} BossWork;
#define WORK(t) ((BossWork *)&(t)->padCD0[8])

extern BossFn D_006D6490[];     /* the states, by action */
extern BossFn D_006D64A8[];     /* 1: about, by step */
extern BossFn D_006D64C0[];     /* 2: at someone */
extern BossFn D_006D64D0[];     /* 3: hit */
extern BossFn D_0023A850[2];    /* 4: dead */
extern u8 D_006D64E0[];
extern Vec3 D_006D64F0;
extern Vec3 D_006D6500;
extern Vec3 D_006D54A0;
extern u8 D_0023A858[8];
extern void *D_0023AC20[];
extern void *D_0023AC24[];
extern Vec4f *D_0023AC28[];
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed walking, running, attacking */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern u32 D_0048AD90[];        /* the event flags */
extern DrawObjFull D_00476DD0[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239E44;          /* 0.8889 */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F980(f32 s, f32 *m);
void func_0018F9B0(Mat44 *m, f32 sx, f32 sy, f32 sz);
void func_00190DB0(f32 *a, const f32 *b);
void func_00191590(f32 *v, f32 angle);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
void func_00191C20(f32 *q, f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_005403E0(s32 id, u8 arg);
void func_00543410(DrawObjFull *o, f32 speed);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
s32 func_0055BE60(DrawObjFull *o, u16 layer, f32 speed);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C3D0(Thing *t, void *bones);
void func_0055C4E0(Thing *t);
void func_0055CB30(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void func_0055CB70(void *t, u32 motion, u16 layer, f32 start, s32 which);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577D80(const f32 *a, const f32 *b, f32 *q);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
f32 func_00579AD0(Thing *t, DrawObjFull *who);
s32 func_00579B30(Thing *t, DrawObjFull *who);
s32 func_00579C10(Thing *t);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_006031B0(Thing *t);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
DrawObjFull *func_00605D80(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_0062CA30(Thing *t);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

void func_00580560(Thing *t);
void func_005805D0(Thing *t);
void func_00580750(Thing *t);
void func_005807A0(Thing *t, u8 act, u8 step);
void func_005807F0(Thing *t);
s32 func_005808B0(Thing *t);
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_00580B70(Thing *t);
void func_00580BE0(Thing *t);
u8 func_00580E50(Thing *t, f32 speed);
u8 func_00580F00(Thing *t);

#define SKIP        D_0023BF7C
#define FRAMES(n)   ((D_00306590.unkC != 0) ? (n) / 2 : (n))
#define SPEED(t, n) (D_006F4DC0[(t)->unkBA1][n])
#define BIT(a, n)   ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define ROOT(t)     (&FIELD(t, f32, 0x4E4)) /* how far its motion went */
#define BONES(o)    ((FlBone **)((u8 *)(o)->model + 0x820))
#define MOUTH(t)    (BONES(t)[14])
#define TONGUE(t)   ((Mat44 *)BONES(t)[28]->local)
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
#define RAD(a)      (D_00239E18 * (f32)((a) & 0xFFFF) / 65536.0f)
#define IN_HALL     (D_00306590.unk1A == 2 && D_00306590.unk1C == 0x23)

/* Each frame. */
void func_0057EFA0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057EFA0(Thing *t) {
    DrawObjFull *who;
    s32 hit;

    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    who = t->target;
    if (who != NULL) {
        t->unkBD4 = func_00579AD0(t, who);
        t->unkBD8 = func_00579B30(t, who);
    }
    if (t->unk13F != 0) {
        hit = (u8)func_005808B0(t);
        if (hit != 0) {
            if (hit == 1) {
                func_005807F0(t);
            }
            func_00576690(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x301;
    } else {
        t->unkC94 &= ~0x301;
    }
    t->unkC29 = t->unkBA3;
    if (func_00580F00(t) == 0) {
        D_006D6490[t->act[0]](t);
    }
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006D64E0, WORK(t));
    func_00576690(t, t->unkC36);
    func_001AF510();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057EFA0(Thing *t) {
    s32 temp_v1;
    s32 var_v0;
    u8 *temp_s1;

    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x2100;
    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        t->unkBD4 = func_00579AD0(t, (DrawObjFull *) temp_s1);
        t->unkBD8 = func_00579B30(t, (DrawObjFull *) temp_s1);
    }
    if (t->unk13F != 0) {
        temp_v1 = func_005808B0(t) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_005807F0(t);
            }
            func_00576690(t, 2);
        }
    }
    if (t->hp <= 0) {
        var_v0 = t->unkC94 | 0x301;
    } else {
        var_v0 = t->unkC94 & ~0x301;
    }
    t->unkC94 = var_v0;
    t->unkC29 = t->unkBA3;
    if (func_00580F00(t) == 0) {
        ((s16 (*)(Thing *)) D_006D6490[t->act[0]])(t);
    }
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006D64E0, &t->padCD0[8]);
    func_00576690(t, (s32) t->unkC36);
}
#endif
#endif

/* Action 0: starts, as its set says. */
void func_0057F130(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057F130(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC20[0];
    t->unk1D8 = D_0023AC24[0];
    t->unkC70 = *D_0023AC28[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x40;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 0xE;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    t->parts[2] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkC = 0;
    if (t->hp <= 0 || (D_0071A030[t->set].unk45 & 1)) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0;
    } else if (D_0071A030[t->set].unk41 > 0) {
        t->unkE = D_0071A030[t->set].unk41 * 60 / SKIP;
        ACT(t, 1, 2)
        t->unkC36 = 1;
    } else {
        ACT(t, 1, 0)
        func_005807F0(t);
        t->unkC36 = 1;
    }
    if (IN_HALL) {
        if (t->hp <= 0) {
            t->pos[1] = 300.0f;
        } else {
            t->pos[1] = 611;
        }
    }
    D_0071A030[t->set].unk41 = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    func_00580B70(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A071[];
extern u8 D_0071A075[];

void func_0057F130(Thing *t) {
    s32 temp_v1;
    s32 temp_v0;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = *D_0023AC20;
    t->unk1D8 = *D_0023AC24;
    t->unkC70.v[0] = (*D_0023AC28)->v[0];
    t->unkC70.v[1] = (*D_0023AC28)->v[1];
    t->unkC70.v[2] = (*D_0023AC28)->v[2];
    t->unkC70.v[3] = (*D_0023AC28)->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unkC94 |= 0x40;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 0xE;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    t->parts[2] = 0;
    memset(t->unkBE8, 0, 4U);
    memset(&t->unkC, 0, 8U);
    t->unkC = 0;
    if (t->hp > 0) {
        temp_v1 = t->set * 0x60;
        if (FIELD((D_0071A075 + temp_v1), u8, 0) & 1) {
            goto block_3;
        }
        temp_v0 = FIELD((D_0071A071 + temp_v1), u8, 0);
        if ((s32) temp_v0 > 0) {
            t->unkE = (s16) ((s32) (((s16)(temp_v0)) * 0x3C) / (s32) D_0023BF7C);
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0;
            t->act[3] = 0;
            t->unkC36 = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            func_005807F0(t);
            t->unkC36 = 1;
        }
    } else {
block_3:
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0;
    }
    if (((s32) D_00306590.unk1A >= 0x15) && ((s32) D_00306590.unk1A < 0x18)) {
        if (t->hp <= 0) {
            t->pos[1] = 300.0f;
        } else {
            t->pos[1] = (f32) 0x263;
        }
    }
    FIELD((D_0071A071 + (t->set * 0x60)), s8, 0) = 0;
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    func_00580B70(t);
}
#endif
#endif

/* ---- 1: about ---- */

void func_0057F3E0(Thing *t) {
    D_006D64A8[t->act[1]](t);
}

/* 0: it hangs there. */
void func_0057F400(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (t->unkE > 0) {
            t->unkE--;
        } else if (func_00604000(t, 0xFA) != 0 && func_005765B0(t, t->target, 0x10000, 400.0f, 0xE) != 0) {
            func_005807A0(t, 1, 1);
        }
        break;
    }
}

/* 1: turns to them. */
void func_0057F4D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            func_00580B00(t, 1, 0.0f);
        } else {
            func_00580B00(t, 2, 0.0f);
        }
        func_0055C4E0(t);
        t->unk9A = SKIP * 0x111;
        break;
    case 1:
        if (t->unkBD8 < 0x800 && t->unkBD8 > -0x800) {
            func_005805D0(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unk9A);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 2: waits, its set's time. */
void func_0057F5C0(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005807A0(t, 1, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* ---- 2: at someone ---- */

void func_0057F660(Thing *t) {
    D_006D64C0[t->act[1]](t);
}

#define TONGUE_REACHES(t) \
    if ((t)->unkC40 != 1.0f) { \
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f, (t)->unkC40); \
    }

/* 0: the tongue. */
void func_0057F680(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057F680(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580BE0(t);
        HURT(t) &= ~1;
        func_005A9960(t, 0x3E, 1);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            func_005807A0(t, 1, 0);
        }
        TONGUE_REACHES(t)
        break;
    case 2:
        if (func_00580E50(t, SPEED(t, 2)) != 0) {
            func_005807A0(t, 1, 0);
        }
        TONGUE_REACHES(t)
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_006F4DC8[];

void func_0057F680(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580BE0(t);
        t->parts[0x21] &= 0xFE;
        func_005A9960(t, 0x3E, 1);
        break;
    case 1:
        if ((s8)func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)) > 0) {
            func_005807A0(t, 1, 0);
        }
        if (t->unkC40 != 1.0f) {
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
        }
        break;
    case 2:
        if ((func_00580E50(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)) & 0xFF) > 0) {
            func_005807A0(t, 1, 0);
        }
        if (t->unkC40 != 1.0f) {
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
        }
        break;
    }
}
#endif
#endif

/* 1: down at who is under it, to catch hold. */
void func_0057F7E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057F7E0(Thing *t) {
    DrawObjFull *who = t->target;
    Vec3 ahead = D_006D64F0;
    f32 mouth[4];
    f32 to[4];
    f32 q[4];
    f32 m[16];
    f32 d;
    f32 len;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 5, 0.0f);
        func_0055C4E0(t);
        *(Vec3 *)t->unkC44 = *(Vec3 *)BONES(who)[20]->world[3];
        t->unkC0[0] = SKIP * ((t->pos[0] - t->unkC44[0]) / 38.0f);
        t->unkC0[1] = 0.0f;
        t->unkC0[2] = SKIP * ((t->pos[2] - t->unkC44[2]) / 38.0f);
        *(Vec3 *)mouth = *(Vec3 *)MOUTH(t)->world[3];
        d = func_001916E0(mouth, t->unkC44);
        if (!(d <= 300.0f)) {
            d = 300.0f;
        }
        t->unkC40 = d / (mouth[1] - t->unkC44[1]);
        t->unkB1E = 0;
        HURT(t) &= ~1;
        func_005A9960(t, 0x3F, 1);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            func_005805D0(t);
        } else if (t->unkB1E == 1 && func_00579C10(t) != 0) {
            func_005807A0(t, 2, 2);
        }
        *(Vec3 *)mouth = *(Vec3 *)MOUTH(t)->world[3];
        func_00340410(to, t->unkC44, mouth);
        if (to[0] != 0.0f || to[1] != 0.0f || to[2] != 0.0f) {
            func_00191590(to, RAD(-t->rot[1]));
            func_00191750(to);
            func_00577D80(&ahead.x, to, q);
            func_00191C20(q, m);
            func_00190DB0((f32 *)MOUTH(t)->local, m);
        }
        if (!(t->layers[0].unk0 < 40.0f)) {
            func_003404F0(t->unkC44, t->unkC44, t->unkC0);
        }
        if (t->unkC40 != 1.0f) {
            if (t->layers[0].unk0 <= 36.0f) {
                len = 1.0f + (t->unkC40 - 1.0f) / 36.0f * t->layers[0].unk0;
            } else {
                len = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (t->layers[0].unk0 - 36.0f);
            }
            func_0018F9B0(TONGUE(t), 1.0f, 1.0f, len / t->scale[2]);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057F7E0(Thing *t) {
    u8 frame[0xB0];
    Vec3 v2;
    Vec3 v;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f14;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    FIELD((frame + 0xA0), s64, 0) = (s64)FIELD(&D_006D64F0, s64, 0);
    FIELD((frame + 0xA0), f32, 8) = (f32)D_006D64F0.z;
    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_00580B00(t, 5, 0.0f);
            func_0055C4E0(t);
            temp_v0 = FIELD(FIELD(temp_s1, u8 *, 0x34), u8 *, 0x870);
            t->unkC44[0] = FIELD(temp_v0, f32, 0x30);
            t->unkC44[1] = FIELD(temp_v0, f32, 0x34);
            t->unkC44[2] = FIELD(temp_v0, f32, 0x38);
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            t->unkC0[0] = var_f0 * ((t->pos[0] - t->unkC44[0]) / 38.0f);
            t->unkC0[1] = 0.0f;
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            t->unkC0[2] = var_f0_2 * ((t->pos[2] - t->unkC44[2]) / 38.0f);
            temp_v0_2 = FIELD(t->model, u8 *, 0x858);
            FIELD(&v.x, f32, 0) = FIELD(temp_v0_2, f32, 0x30);
            FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0_2, f32, 0x34);
            FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0_2, f32, 0x38);
            var_f0_3 = func_001916E0(&v.x, t->unkC44);
            if (!(var_f0_3 <= 300.0f)) {
                var_f0_3 = 300.0f;
            }
            t->unkC40 = var_f0_3 / (v.y - t->unkC44[1]);
            t->unkB1E = 0;
            t->parts[0x21] &= 0xFE;
            func_005A9960(t, 0x3F, 1);
            return;
        case 1:
            if (((s8)(func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)))) > 0) {
                func_005805D0(t);
            } else if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
                t->unkC94 |= 0x2000;
                func_005807A0(t, 2, 2);
            }
            temp_v0_3 = FIELD(t->model, u8 *, 0x858);
            FIELD(&v.x, f32, 0) = FIELD(temp_v0_3, f32, 0x30);
            FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0_3, f32, 0x34);
            FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0_3, f32, 0x38);
            func_00340410(&v2.x, t->unkC44, &v.x);
            if ((v2.x != 0.0f) || (v2.y != 0.0f) || (v2.z != 0.0f)) {
                func_00191590(&v2.x, (D_00239E18 * (f32)(-t->rot[1] & 0xFFFF)) / 65536.0f);
                func_00191750(&v2.x);
                func_00577D80((const f32 *)(frame + 0xA0), &v2.x, (f32 *)(frame + 0x30));
                func_00191C20((f32 *)(frame + 0x30), (f32 *)(frame + 0x40));
                func_00190DB0((f32 *)(FIELD(t->model, u8 *, 0x858) + 0x40), (const f32 *)(frame + 0x40));
            }
            if (!(t->layers[0].unk0 < 40.0f)) {
                func_003404F0((f32 *)((Vec3 *) t->unkC44), (const f32 *)((Vec3 *) t->unkC44), (const f32 *)((Vec3 *) t->unkC0));
            }
            if (t->unkC40 != 1.0f) {
                temp_f4 = t->layers[0].unk0;
                if (temp_f4 <= 36.0f) {
                    var_f14 = 1.0f + (((t->unkC40 - 1.0f) / 36.0f) * temp_f4);
                } else {
                    var_f14 = t->unkC40 - (((t->unkC40 - 1.0f) / 36.0f) * (temp_f4 - 36.0f));
                }
                func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, var_f14 / t->scale[2]);
            }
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
    u8 unk9[3];
    s16 wait;           /* 0x0C */
    u8 unkE[0x24 - 0xE];
    DrawObjFull *held;  /* 0x24 */
    Thing *who;         /* 0x28 */
} TongueTask;

void func_0054E2F0(TongueTask *k);

/* 2: it has them; four rounds, then it lets go. */
void func_0057FBD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057FBD0(Thing *t) {
    DrawObjFull *who = t->target;
    TongueTask *k;
    s16 d;
    s16 most;

    if (who == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 6, 0.0f);
        func_0055C4E0(t);
        t->unkE = 4;
        WORK(t)->whole = 1;
        break;
    case 1:
        if (IN_HALL) {      /* (straight, so that they hang clear) */
            d = -t->rot[1];
            most = (d < 0 ? -d : d) / 2;
            if (most != 0) {
                t->rot[1] += func_006034E0(d, most);
            }
        }
        if (t->unkB1E == 4 || who->unk54F != 0xB0) {
            t->act[2]++;
            func_00580B00(t, 7, 0.0f);
        } else if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2]++;
                who->unkB1E = 0x63;
                func_00580B00(t, 7, 0.0f);
            }
        }
        if (t->layers[0].unk0 == 10.0f) {
            if ((k = func_00543800(t, func_0054E2F0)) != NULL) {
                WORK(t)->whole = 0;
                k->bone = 0x23;
            }
        }
        t->unkC40 = (MOUTH(t)->world[3][1] - BONES(who)[20]->world[3][1]) / 50.0f / t->scale[1];
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_005805D0(t);
            } else {
                func_005807A0(t, 4, 0);
            }
        }
        if (t->layers[0].unk0 == 34.0f) {
            WORK(t)->whole = 1;
        }
        func_0018F9B0(TONGUE(t), 1.0f, 1.0f,
                      (t->unkC40 - t->layers[0].unk0 * ((t->unkC40 - 1.0f) / t->layers[0].unk4)) / t->scale[2]);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057FBD0(Thing *t) {
    s64 temp_a0;
    s64 temp_a1_2;
    s64 var_v1;
    u8 *temp_s0;

    u8 *temp_v0_2;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unkC94 |= 0x2000;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_00580B00(t, 6, 0.0f);
            func_0055C4E0(t);
            t->unkE = 4;
            t->padD2D[5] = 1;
            return;
        case 1:
            if (((s32)D_00306590.unk1A >= 0x15) && ((s32)D_00306590.unk1A < 0x18)) {
                temp_a0 = (s16)(-t->rot[1]);
                var_v1 = (temp_a0 < 0) ? -temp_a0 : temp_a0;
                temp_a1_2 = (s16)((var_v1 < 0) ? (s32)(var_v1 + 1) >> 1 : var_v1 >> 1);
                if (temp_a1_2 != 0) {
                    t->rot[1] += func_006034E0((s16)temp_a0, (s16)temp_a1_2);
                }
            }
            if ((t->unkB1E == 4) || (FIELD(temp_s0, u8, 0x54B) != 0xB0)) {
                t->act[2] += 1;
                func_00580B00(t, 7, 0.0f);
            } else if ((s8)func_0055C030(t, 1.0f) == 2) {
                t->unkE--;
                if (t->unkE <= 0) {
                    t->act[2] += 1;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    func_00580B00(t, 7, 0.0f);
                }
            }
            if (t->layers[0].unk0 == 10.0f) {
                temp_v0_2 = func_00543800(t, func_0054E2F0);
                if (temp_v0_2 != NULL) {
                    t->padD2D[5] = 0;
                    FIELD(temp_v0_2, s8, 3) = 0x23;
                }
            }
            t->unkC40 = ((FIELD(FIELD(t->model, u8 *, 0x858), f32, 0x34) - FIELD(FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x870), f32, 0x34)) / 50.0f) / t->scale[1];
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, t->unkC40);
            return;
        case 2:
            if ((s8)func_0055C030(t, 1.0f) > 0) {
                if (t->hp > 0) {
                    func_005805D0(t);
                } else {
                    func_005807A0(t, 4, 0);
                }
            }
            if (t->layers[0].unk0 == 34.0f) {
                t->padD2D[5] = 1;
            }
            func_0018F9B0((Mat44 *)(FIELD(t->model, s32, 0x890) + 0x40), 1.0f, 1.0f, (t->unkC40 - (t->layers[0].unk0 * ((t->unkC40 - 1.0f) / t->layers[0].unk4))) / t->scale[2]);
            break;
        }
    }
}
#endif
#endif

/* 3: beats about. */
void func_0057FEC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0057FEC0(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 8, 0.0f);
        func_0055C4E0(t);
        t->unkE = 2;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2]++;
            }
        }
        break;
    case 2:
        t->act[2]++;
        func_00580B00(t, 9, 0.0f);
        func_0055C4E0(t);
        HURT(t) &= ~1;
        func_005A9960(t, 0x58, 1);
        func_005A9960(t, 0x84, 1);
        t->unkC = 0;
        t->unkE = 2;
        break;
    case 3:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2]++;
                HURT(t) |= 1;
            }
        }
        break;
    case 4:
        t->act[2]++;
        func_00580B00(t, 10, 0.0f);
        HURT(t) &= ~1;
        func_005A9960(t, 0x59, 1);
        func_005A9960(t, 0x85, 1);
        break;
    case 5:
        if (ENDED(t, 1.0f)) {
            func_005805D0(t);
        }
        break;
    }
}
#endif

/* ---- 3: hit ---- */

void func_005800B0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006D64D0[t->act[1]](t);
}

/* A motion, then what comes. */
#define ONCE(t, motion) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_00580B00(t, motion, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_00580750(t); \
        } \
        break; \
    }

/* 0: a little (three ways), 1: more, 2: a lot. */
void func_00580100(Thing *t) {
    ONCE(t, t->act[3] + 0xB)
}

void func_00580190(Thing *t) {
    ONCE(t, 0xE)
}

void func_00580210(Thing *t) {
    ONCE(t, 0xF)
}

/* ---- 4: dead ---- */

void func_00580290(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    D_0023A850[t->act[1]](t);
}

/* 0: it comes loose and falls (event 0x12E). */
#ifndef VERSION_F2
void func_005802C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 0x12, 0.0f);
        if (IN_HALL && !(D_0048AD90[9] & 0x4000)) {
            func_005403E0(0x12E, 1);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        func_00580B00(t, 0x13, 0.0f);
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->unk170;
        func_00580B00(t, 0x10, 0.0f);
        break;
    case 5:
        if (ENDED(t, 1.0f)) {
            func_005807A0(t, 4, 1);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00249788[];

void func_005802C0(Thing *t) {
    t->shadow = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    ((s16 (*)(Thing *)) F2_D_00249788[t->act[1]])(t);
}
#endif

/* 1: and lies there (its set's event). */
void func_00580430(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00580430(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00580B00(t, 0x14, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        func_00580B00(t, 0x11, 0.0f);
        func_0055C4E0(t);
        if (IN_HALL) {
            if (!BIT(D_0048AD90, t->unkBAC[0])) {
                func_005403E0(t->unkBAC[0], 1);
            }
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00580430(Thing *t) {
    u8 temp_a1;

    temp_a1 = t->act[2];
    switch (temp_a1) {
    case 0:
        t->act[2] = temp_a1 + 1;
        func_00580B00(t, 0x14, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
        }
        break;
    case 2:
        t->act[2] = temp_a1 + 1;
        func_00580B00(t, 0x11, 0.0f);
        func_0055C4E0(t);
        break;
    case 3:
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif
#endif

/* ---- what it does next ---- */

/* Nobody is about. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00580560(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkC != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else {
        t->act[0] = 1;
        t->unkBA0 = 0;
        t->act[1] = t->unkBA0;
        func_005807F0(t);
    }
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00580560(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkC != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005807F0(t);
    }
    t->unkC36 = 1;
}
#endif
#endif

#define NOTICES(t) (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])

/* What it did is over. */
#ifndef VERSION_F2
void func_005805D0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    HURT(t) |= 1;
    if (NOTICES(t) < 250) {
        func_00580560(t);
        return;
    }
    if (t->unkC != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else if ((who->unkBA0 & GAME(0x2000000, 0x8000)) || MOUTH(t)->world[3][1] < who->unk38[1]) {
        t->act[0] = 1;
        t->act[1] = 0;
    } else if (t->unkBD8 < 0x2000 && t->unkBD8 > -0x2000) {
        if (t->unkBD4 <= 100.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else if (t->unkBD4 <= 400.0f) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 1;
    }
    func_005807F0(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005805D0(Thing *t) {
    f32 temp_f1;
    s32 temp_v0;
    s32 var_v0;
    u8 *temp_a2;

    temp_a2 = t->target;
    if (temp_a2 != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        t->parts[0x21] |= 1;
        if (FIELD(((t->unkC26 * 2) + (((u8) t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
            func_00580560(t);
            return;
        }
        if (t->unkC != 0) {
            var_v0 = 3;
            t->act[0] = 2;
            goto block_18;
        }
        if (!(FIELD(temp_a2, s32, 0xBB8) & 0x8DC8)) {
            if (FIELD(FIELD(t->model, u8 *, 0x858), f32, 0x34) < FIELD(temp_a2, f32, 0x3C)) {
                goto block_8;
            }
            temp_v0 = t->unkBD8;
            if (temp_v0 < 0x2000) {
                var_v0 = 1;
                if (temp_v0 >= -0x1FFF) {
                    temp_f1 = t->unkBD4;
                    if (temp_f1 <= 100.0f) {
                        var_v0 = 1;
                        t->act[0] = 2;
                        goto block_18;
                    }
                    if (temp_f1 <= 400.0f) {
                        t->act[0] = 2;
                        t->act[1] = 0;
                    } else {
                        t->act[0] = 1;
                        t->act[1] = 0;
                    }
                } else {
                    goto block_17;
                }
            } else {
                var_v0 = 1;
block_17:
                t->act[0] = 1;
block_18:
                t->act[1] = var_v0;
            }
        } else {
block_8:
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_005807F0(t);
        t->unkC36 = 1;
    }
}
#endif

/* After a hit. */
void func_00580750(Thing *t) {
    if (t->hp <= 0) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        func_005807A0(t, 4, 0);
    } else {
        func_005805D0(t);
    }
}

void func_005807A0(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    func_005807F0(t);
    t->unkC36 = 1;
}

void func_005807F0(Thing *t) {
    t->unkE = 0;
    if (t->act[0] == 1 && t->act[1] == 0 && t->unkBE8[0] == 2 && t->unkBE8[1] == 0) {
        t->unkE = 60 / SKIP;
    }
    if (t->act[0] == 3 && t->act[1] == 0) {
        t->act[3] = RANDOM(3);
    }
}

/* Only pushed. */
#define PUSHED(t) \
    func_005777B0(D_0023A858, WORK(t)); \
    return 2;

/* It was hit: 0 no more to do, 1 it does something else now, 2 it was only pushed. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005808B0(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s16 was;
    s8 how;

    t->unk11C = who;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        who->unkB1E = 6;
    }
    D_006F74F0[t->pad140[1]](t, 0x14);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(who);
    }
    was = t->hp;
    how = func_0060F0C0(t, who, 1000);
    if (t->hp > 0 && was / 500 != t->hp / 500) {
        t->unkC = 1;
    }
    if (how == 1) {
        D_0071A030[t->set].unk45 = 1;
    }
    ACT_WAS(t)
    switch (t->act[0]) {
    case 2:
        HURT(t) |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->unkB24 != NULL) {
                    ((DrawObjFull *)t->unkB24)->unkB1E = 6;
                }
                func_00635610(t);
                return 0;
            }
            PUSHED(t)
        }
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 3;
            t->act[1] = t->pad140[0];
        }
        break;
    case 3:
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            PUSHED(t)
        }
        break;
    case 4:
        return 0;
    default:
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 3;
            t->act[1] = t->pad140[0];
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* ---- its motions ---- */

/* Motion from frame `start` on (if it is that already: on with it). */
void func_00580B00(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* The first one. */
#ifdef NON_MATCHING   /* first draft */
void func_00580B70(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, 0x11, 0.0f, 0.0f);
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(t);
}
#endif

#define LAYER8(t, i, T, o) FIELD(&(t)->layers[i], T, o)

/* The tongue out at its target: how long (unkC40), and by a mix of the motions down (4) and ahead. */
#ifdef NON_MATCHING   /* first draft */
void func_00580BE0(Thing *t) {
    DrawObjFull *who = t->target;
    Vec3 ofs = D_006D6500;
    f32 dir[4];
    f32 to[4];
    f32 from[4];
    s16 way[4];
    f32 d;
    f32 w;
    s16 i;

    func_00191590(&ofs.x, RAD(t->rot[1]));
    func_003404F0(from, t->pos, &ofs.x);
    *(Vec3 *)to = *(Vec3 *)BONES(who)[3]->world[3];
    func_00346CD0(way, to, from);
    d = func_001916E0(to, from);
    func_00340410(dir, to, from);
    d += 100.0f;
    if (!(d <= 400.0f)) {
        t->unkC40 = D_00239E44;
    } else {
        t->unkC40 = d / 450.0f;
    }
    if (way[0] < 0x4000 && way[0] > 0x2000) {
        w = 1.0f - (f32)(0x4000 - way[0]) / 8192.0f;
        func_00578150(t, 4, 0.0f, 0.0f);
        for (i = 0; i < (u8)t->unk524; i++) {
            FIELD(t, f32, 0x4FC) = ROOT(t)[0];
            FIELD(t, f32, 0x500) = ROOT(t)[1];
            FIELD(t, f32, 0x504) = ROOT(t)[2];
            LAYER8(t, i, s8, 0xD) |= 8;
            LAYER8(t, i, s16, 0x18) = 2;
            LAYER8(t, i, s32, 0x10) = 0;
            LAYER8(t, i, f32, 0x14) = w;
        }
        func_0055CB70(t, 0xFA, 0, 0.0f, 1);
        w = LAYER8(t, 0, f32, 0x14);
        func_0055CB30((DrawObjFull *)t, 0, w, 1.0f - w);
        t->act[2] = 2;
        return;
    }
    if (way[0] <= 0x2000) {
        func_00578150(t, 3, 0.0f, 0.0f);
    } else {
        func_00578150(t, 4, 0.0f, 0.0f);
    }
    t->unkC40 = 1.0f;
}
#endif

/* Both motions of that mix on; whether they are over. */
u8 func_00580E50(Thing *t, f32 speed) {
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

/* Whoever comes under it is caught at once (1), whatever it does. */
#ifdef NON_MATCHING   /* first draft */
u8 func_00580F00(Thing *t) {
    DrawObjFull *who = t->target;
    f32 y;
    u8 *p;
    s32 i;

    if (t->hp <= 0) {
        return 0;
    }
    if (who == NULL) {
        return 0;
    }
    if (t->pos[1] < who->unk38[1]) {
        return 0;
    }
    if (t->act[0] == 1 && t->act[1] == 2) {
        return 0;
    }
    if (t->act[0] == 1 || t->act[0] == 3 || (t->act[0] == 2 && t->act[1] == 0)) {
        y = MOUTH(t)->world[3][1];
        for (i = 0; i < 4; i++) {
            p = &t->unkBB6[i];
            if (!(D_00476DD0[*p].unk38[1] <= y)) {
                *p = 0;
            }
        }
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0xE);
        func_00604000(t, 0xFA);
        if (func_005765B0(t, who, 0x10000, 100.0f, 0xE) != 0) {
            func_005807A0(t, 2, 1);
            HURT(t) |= 1;
            func_0055C030(t, 1.0f);
            return 1;
        }
    }
    return 0;
}
#endif

/* The end of the tongue round the held one's neck (as func_0054DF70), after 16 frames. */
#ifdef NON_MATCHING   /* first draft */
void func_0054E2F0(TongueTask *k) {
    Vec3 v = D_006D54A0;
    Thing *t = k->who;
    DrawObjFull *held = k->held;
    f32 thick = 1.0f;
    f32 f;
    u16 m = FIELD(t, u16, 0x1F2);

    if (m != 0x15F && m != 0x160) {
        k->step = 0xFF;
    }
    switch (k->step) {
    case 0:
        k->step++;
        k->wait = FRAMES(16);
        t->parts[2] = 1;
        k->held = held = t->target;
        /* fallthrough */
    case 1:
        *(Mat44 *)BONES(t)[k->bone] = *(Mat44 *)BONES(held)[20];
        f = t->layers[0].unk0;
        switch (FIELD(t, u16, 0x1F2)) {
        case 0x15F:
            if (f < 16.0f) {
                if (f < 10.0f) {
                    k->step = 0xFF;
                    return;
                }
                if (f <= 14.0f) {
                    thick = 0.375f * (f - 10.0f);
                } else {
                    thick = 1.5f + -0.25f * (f - 14.0f);
                }
            }
            break;
        case 0x160:
            if (!(f <= 28.0f)) {
                if (f <= 30.0f) {
                    thick = 1.0f + 0.25f * (f - 28.0f);
                } else if (f <= 34.0f) {
                    thick = 1.5f + -0.375f * (f - 30.0f);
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
        if (--k->wait < 0) {
            *(Mat44 *)BONES(t)[k->bone - 1] = *(Mat44 *)BONES(held)[20];
            func_00191590(&v.x, RAD(held->unk92));
            BONES(t)[k->bone - 1]->world[3][0] += v.x * FIELD(held, f32, 0xB4);
            BONES(t)[k->bone - 1]->world[3][1] += v.y * FIELD(held, f32, 0xB8);
            BONES(t)[k->bone - 1]->world[3][2] += v.z * FIELD(held, f32, 0xBC);
        }
        if (WORK(t)->whole != 0) {
            k->step = 0xFF;
        }
        break;
    default:
        WORK(t)->whole = 1;
        t->parts[2] = 0;
        func_005436F0(k);
        break;
    }
}
#endif

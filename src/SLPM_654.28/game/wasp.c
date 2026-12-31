#include "enemykind.h"

/* GAME.BIN: enemy kind 6: the giant wasps (scenario 5: rooms 50, 59, 61 to 63 and 70). They crawl on the floor
   (unkBA3 0), the walls (1) and the ceiling (2), or fly (3), and sting: a dive with the sting ahead (2, 0) or a
   longer swing at them (2, 1). Those that have unk4 1 stay about one place (NEST), and new ones come from there
   when they die. */

typedef void (*WaspFn)(Thing *t);

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 normal[3];      /* 0x28: of what it is on */
    f32 at[3];          /* 0x34: where it is on it */
    f32 turn[4];        /* 0x40: from upright to there (a quaternion) */
    f32 floor;          /* 0x50 */
    f32 ceiling;        /* 0x54 */
    f32 step[3];        /* 0x58: a frame's way, as it heads */
    f32 bob;            /* 0x64: up and down as it hovers */
    f32 bobStep;        /* 0x68 */
    s16 bobTime;        /* 0x6C */
    u16 was;            /* 0x6E: its motion before it came to a corner */
    u8 unk70[0x10];
    s16 beat;           /* 0x80: frames until it goes the other way (up and down) */
    u8 unk82;
} WaspWork;
#define WORK(t) ((WaspWork *)&(t)->padCD0[8])

typedef struct {
    f32 v[4][3];
} Probes;

extern WaspFn D_006FC210[];     /* the states, by action */
extern WaspFn D_006FC130[];     /* 1: about, by step */
extern WaspFn D_0023B050[];     /* 2: at someone */
extern WaspFn D_006FC180[];     /* 3: hit */
extern WaspFn D_006FC1B0[];     /* 4: down */
extern WaspFn D_006FC1C0[];     /* 5: not there yet */
extern WaspFn D_0023B068[];     /* 10: comes back */
extern WaspFn D_0023B070[];     /* by unk4: what next, with nobody there, */
extern WaspFn D_0023B078[];     /* and with someone */
extern u8 D_006FC1D8[];
extern Vec3 D_006FC1E8;         /* the nest, */
extern f32 D_006FC1EC[];        /* and its height */
extern Vec3 D_006FC1F8;         /* a frame's way ahead */
extern f32 D_006FC200[];        /* (its length) */
extern Vec3 D_006FC240;         /* the dive */
extern Probes D_006FC250;       /* the four ways a wall is looked for */
extern Vec3 D_006FC280;
extern Vec3 D_006FC290;
extern u8 D_0023B058[8];
extern s8 D_0023B060[8];        /* which way it turns as it flies about */
extern s16 D_0023B080[];        /* by unk4: how long it bobs, */
extern f32 D_0023B088[];        /* and how fast */
extern void *D_0023B090[];
extern void *D_0023B094[];
extern u8 D_0023BFA0[];
extern Vec4f **D_006F4C98[];    /* its spheres */
extern u8 D_0048AEB0[];         /* by room: its variant */
extern f32 D_00239CD0;
extern f32 D_00239D4C;
extern f32 D_00239E48;
extern f32 D_00239E5C;
extern f32 D_00239E60;
extern f32 D_00239E64;

f32 func_003400C0(s16 a);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00577CA0(Thing *t, u8 motion);
s32 func_005780F0(Thing *t);
void func_00579A40(Thing *t, void *target);
void func_005B48F0(s32 rx, s32 ry, s32 rz, f32 *m);
void func_005E5AF0(void *t, f32 *p, s32 want);
void func_00602250(f32 *out, u8 i);
s8 func_006022A0(const f32 *pos, s8 group);
s16 func_006033A0(u8 n);

void func_006973F0(Thing *t);
void func_00697530(Thing *t);
void func_006975F0(Thing *t);
void func_00697930(Thing *t, u8 act, u8 step);
void func_006979A0(Thing *t);
void func_006979D0(Thing *t);
s32 func_00697C90(Thing *t);
void func_00697EA0(Thing *t);
void func_00697F10(Thing *t, u8 hard);
void func_00698060(Thing *t, s32 motion, f32 start);
void func_00698110(Thing *t, s32 motion, f32 start);
void func_00698160(Thing *t);
void func_00698350(Thing *t);
s32 func_00698470(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 far);
void func_006985C0(Thing *t);
void func_00698800(Thing *t);
void func_00698E70(Thing *t);
s16 func_00699120(Thing *t, f32 *normal, f32 *at);
s16 func_00699350(Thing *t, const f32 *at);
void func_00699540(Thing *t);
void func_00699580(Thing *t, s16 d);
void func_006995E0(Thing *t);
void func_00699650(Thing *t);
void func_00699780(Thing *t, s16 d, const f32 *to);
void func_006998C0(Thing *t, s8 on, s8 which);

#define NEST        (&D_006FC1E8.x)
#define NEST_Y      D_006FC1EC[0]
#define AHEAD       D_006FC200[0]
#define NO_FLOOR(t) ((t)->unk174 == 0xFF)
#define HOLDS(k)    (((k) & 0xFF) != 2 && ((k) & 0x100000))     /* something it can go on */
#define WALLS       0x20FFFF
#define ROOM5(r)    (D_00306590.unk1A == 0x29 && D_00306590.unk1C == (r))
#define SEES(t)     (func_00604000(t, 0xFA) != 0)
#define TURNED(t)   func_00577E00(WORK(t)->turn, WORK(t)->normal, (t)->unkBA3);

/* A motion from its start. */
#define MOTION(t, m, start) \
    func_00698060(t, m, start); \
    func_0055C4E0(t);

#define SPHERE(t, n) \
    (t)->unkC70 = *D_006F4C98[0][n]; \
    (t)->unk1AC = (t)->unkC70;

/* Not under the floor. */
#define OVER_FLOOR(t) \
    if (!(WORK(t)->floor < (t)->pos[1])) { \
        (t)->pos[1] = WORK(t)->floor; \
    }

/* On, the way it heads (or drifts): v, turned by heading a. */
#define DRIFTS(t, v, a) \
    func_00191590(&v.x, RAD(a)); \
    (t)->pos[0] += v.x; \
    (t)->pos[2] += v.z;

/* Each frame. */
void func_00693170(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00693170(Thing *t) {
    WORK(t)->floor = t->unk170;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_00697C90(t) != 0) {
        func_006979D0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    SPHERE(t, 0)
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC94 &= ~0x108;
    D_006FC210[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00698160(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_006031B0(t);
    func_00577870(t, D_006FC1D8, WORK(t));
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    if (t->act[0] == 1 && t->act[1] == 1 && t->act[2] != 0) {
        switch (t->unkBA3) {
        case 0:
            func_006985C0(t);
            break;
        case 1:
            func_00698800(t);
            break;
        case 2:
            func_006985C0(t);
            break;
        }
    }
    if (t->unkBA3 == 2) {
        if (!(t->pos[1] <= WORK(t)->ceiling)) {
            t->pos[1] = WORK(t)->ceiling;
        }
    }
    if (t->act[0] != 1 || (t->act[1] != 7 && t->act[1] != 6)) {
        if (t->unkBA3 == 1) {
            if (t->pos[1] < 50.0f + WORK(t)->floor) {
                t->pos[1] = 50.0f + WORK(t)->floor;
            } else if (!(t->pos[1] <= WORK(t)->ceiling - 50.0f)) {
                t->pos[1] = WORK(t)->ceiling - 50.0f;
            }
        }
        func_00698350(t);
    }
    func_00576690(t, t->unkC36);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00693170(Thing *t) {
    Vec4f *temp_v0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f0;
    s32 temp_a1;
    s32 var_v0;

    u8 temp_v1_2;

    FIELD(t, f32, 0xD40) = (f32)t->unk170;
    if (D_00306590.unk1A == 0) {
        FIELD(t, f32, 0xD44) = 400.0f;
    } else if (D_00306590.unk1A == 0x29) {
        if (D_00306590.unk1C == 0x46) {
            FIELD(t, f32, 0xD44) = 400.0f;
        } else {
            goto block_6;
        }
    } else {
block_6:
        if ((D_00306590.unk1A == 0x29) && (D_00306590.unk1C == 0x3F)) {
            FIELD(t, f32, 0xD44) = 600.0f;
        } else {
            FIELD(t, f32, 0xD44) = (f32) *D_0047092C;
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
    t->visible = 1;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if ((t->unk13F != 0) && (func_00697C90(t) != 0)) {
        func_006979D0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    temp_v0 = **D_006F4C98;
    t->unkC70.v[0] = temp_v0->v[0];
    t->unkC70.v[1] = temp_v0->v[1];
    t->unkC70.v[2] = temp_v0->v[2];
    t->unkC70.v[3] = temp_v0->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    if (t->hp <= 0) {
        var_v0 = t->unkC94 | 0x201;
    } else {
        var_v0 = t->unkC94 & ~0x201;
    }
    t->unkC94 = var_v0;
    temp_a1 = t->unkC94;
    t->unkC94 = temp_a1 & ~0x108;
    ((s16 (*)(Thing *, s32)) D_006FC210[t->act[0]])(t, temp_a1);
    if (t->unkC82 == 0) {
        func_00698160(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_006031B0(t);
    func_00577870(t, D_006FC1D8, &t->padCD0[8]);
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    if ((t->act[0] == 1) && (t->act[1] == 1) && (t->act[2] != 0)) {
        switch (t->unkBA3) {
        case 0:
            func_006985C0(t);
            break;
        case 1:
            func_00698800(t);
            break;
        case 2:
            func_006985C0(t);
            break;
        }
    }
    if (t->unkBA3 == 2) {
        temp_f1 = FIELD(t, f32, 0xD44);
        if (!(t->pos[1] <= temp_f1)) {
            t->pos[1] = temp_f1;
        }
    }
    if ((t->act[0] != 1) || ((temp_v1_2 = t->act[1], (temp_v1_2 != 7)) && (temp_v1_2 != 6))) {
        if (t->unkBA3 == 1) {
            temp_f2 = t->pos[1];
            var_f0 = 50.0f + FIELD(t, f32, 0xD40);
            if (temp_f2 < var_f0) {
                goto block_41;
            }
            var_f0 = FIELD(t, f32, 0xD44) - 50.0f;
            if (!(temp_f2 <= var_f0)) {
block_41:
                t->pos[1] = var_f0;
            }
        }
        func_00698350(t);
    }
    func_00576690(t, (s32)t->unkC36);
}
#endif
#endif

/* Action 0: starts, as its set says. */
void func_00693460(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00693460(Thing *t) {
    u8 kind;
    f32 up[3];
    f32 zero[3];

    clear((u8 *)zero, 0xC);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 0;
    t->unkC94 |= 0x201;
    t->unk1A8 = NULL;
    t->unk1D8 = D_0023B094[0];
    SPHERE(t, 0)
    t->unkC94 |= 0x44;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    if (D_00306590.unk1A == 0) {
        WORK(t)->ceiling = 400.0f;
    } else if (ROOM5(70)) {
        WORK(t)->ceiling = 400.0f;
    } else if (ROOM5(63)) {
        WORK(t)->ceiling = 600.0f;
    } else {
        WORK(t)->ceiling = D_0047092C[0];
    }
    func_005E5AF0(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = func_005E5B40(t->pos, &kind, 1);
    }
    WORK(t)->floor = t->unk170;
    t->unk552 = 0x18;
    t->unk551 = 0x1D;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    WORK(t)->unk82 = 1;
    t->unkBA3 = D_0071A030[t->set].unk20;
    if (t->unk4 == 1) {
        ACT(t, 1, 13)
        t->unkBA3 = 3;
        D_0071A030[t->set].hp = t->maxHp;
        t->hp = t->maxHp;
        t->pos[1] = 400.0f + NEST_Y;
    } else if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        up[0] = 0.0f;
        up[1] = -1000.0f;
        up[2] = 0.0f;
        func_003404F0(up, up, t->pos);
        if (!NO_FLOOR(t)) {
            t->pos[1] = t->unk170;
        } else {
            t->pos[1] = -4000.0f;
        }
    } else if (t->unkC2B != 0) {
        func_00698060(t, D_0023BFA0[t->unkC2B], 0.0f);
        ACT(t, 5, t->unkC2B)
        t->visible = 0;
        return;
    } else {
        if (t->unkBA3 == 1 || t->unkBA3 == 2) {
            if (func_00699120(t, WORK(t)->normal, WORK(t)->at) != 0) {
                TURNED(t)
                if (t->unkBA3 == 1) {
                    func_003404F0(t->pos, WORK(t)->at, WORK(t)->normal);
                    t->rot[1] = func_00346C50(WORK(t)->normal, zero);
                }
                ACT(t, 1, 0)
                t->unkBA5 = 1;
                MOTION(t, 0, 0.0f)
            } else {
                t->unkBA3 = 0;
            }
        } else {
            WORK(t)->normal[0] = 0.0f;
            WORK(t)->normal[1] = 1.0f;
            WORK(t)->normal[2] = 0.0f;
        }
        if (t->unkBA3 == 0) {
            ACT(t, 1, 0)
            MOTION(t, 0, 0.0f)
        } else if (t->unkBA3 == 3) {
            ACT(t, 1, 11)
            t->unkBA5 = 1;
            MOTION(t, 2, 48.0f)
        }
    }
    func_006979D0(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A04C[];
extern u8 D_0071A050[][0x60];

void func_00693460(Thing *t) {
    u8 frame[0x40];
    Vec4f *temp_v1;
    f32 *var_v1;
    s16 temp_a1;
    s32 var_v0;

    u8 temp_v1_3;

    var_v0 = 0xC;
    var_v1 = (f32 *)(frame + 0x20);
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (f32 *)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 0;
    t->unkC94 |= 0x201;
    t->unk1A8 = NULL;
    t->unk1D8 = *D_0023B094;
    temp_v1 = **D_006F4C98;
    t->unkC70.v[0] = temp_v1->v[0];
    t->unkC70.v[1] = temp_v1->v[1];
    t->unkC70.v[2] = temp_v1->v[2];
    t->unkC70.v[3] = temp_v1->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unkC94 |= 0x44;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    func_005E5AF0(t, t->pos, 0xFF);
    if (t->unk174 == 1) {
        t->unk170 = func_005E5B40(t->pos, (frame + 0x3F), 1);
    }
    FIELD(t, f32, 0xD40) = (f32)t->unk170;
    t->unk552 = 0x18;
    t->unk551 = 0x1D;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->padD59[1] = 1;
    t->unkBA3 = *D_0071A050[t->set];
    if (t->unk5 != 0) {
        t->unkBA3 = 3;
    }
    if (t->unk4 == 1) {
        t->act[0] = 1;
        t->act[1] = 0xD;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkBA3 = 3;
        temp_a1 = t->maxHp;
        FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = temp_a1;
        t->hp = temp_a1;
        t->pos[1] = 400.0f + *D_006FC1EC;
        goto block_26;
    }
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 5;
        t->act[3] = 0;
        FIELD(frame, s32, 0x34) = 0xC47A0000;
        FIELD(frame, s32, 0x30) = 0;
        FIELD(frame, s32, 0x38) = 0;
        func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) t->pos));
        if (t->unk174 != 0xFF) {
            t->pos[1] = t->unk170;
        } else {
            t->pos[1] = -4000.0f;
        }
        goto block_26;
    }
    if (t->unkC2B != 0) {
        func_00698060(t, (s32)D_0023BFA0[t->unkC2B & 0xFF], 0.0f);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    }
    if ((t->unkBA3 == 1) || (t->unkBA3 == 2)) {
        if (func_00699120(t, (f32 *) &t->pushA.unk2[6], (f32 *) t->pushB.unk2) != 0) {
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
            if (t->unkBA3 == 1) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pushB.unk2), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
                t->rot[1] = func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0x20));
            }
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            t->unkBA5 = 1;
            func_00698060(t, 0, 0.0f);
            func_0055C4E0(t);
        } else {
            t->unkBA3 = 0;
        }
    } else {
        FIELD(t, s32, 0xD18) = 0;
        FIELD(t, s32, 0xD1C) = 0x3F800000;
        FIELD(t, s32, 0xD20) = 0;
    }
    temp_v1_3 = t->unkBA3;
    if (temp_v1_3 == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        func_00698060(t, 0, 0.0f);
        func_0055C4E0(t);
    } else if (temp_v1_3 == 3) {
        t->act[0] = 1;
        t->act[1] = 0xB;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkBA5 = 1;
        func_00698060(t, 2, 48.0f);
        func_0055C4E0(t);
    }
block_26:
    func_006979D0(t);
    t->unkC36 = 1;
}
#endif
#endif

/* ---- 1: about ---- */

void func_006938E0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x18);
    D_006FC130[t->act[1]](t);
}

/* 0: sits. */
void func_00693940(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            if (--t->unkE < 0) {
                func_006973F0(t);
            }
        } else if (SEES(t)) {
            t->act[2]++;
            t->unkC = func_006033A0(t->unkC86);
        }
        break;
    case 2:
        if (--t->unkC < 0) {
            if (SEES(t)) {
                func_00697530(t);
            } else {
                t->act[2] = 1;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 1: crawls. */
void func_00693A80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00693A80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 1, 0.0f)
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            func_006973F0(t);
        } else if (SEES(t)) {
            func_00697530(t);
        } else {
            func_00698E70(t);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#endif

/* 2: takes off from the floor. */
void func_00693B60(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 2, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 48.0f)) {
            func_00697930(t, 1, 4);
        }
        break;
    }
}

/* 3: and from a wall. */
void func_00693C00(Thing *t) {
    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        MOTION(t, 3, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            func_00698060(t, 2, 48.0f);
            func_00697930(t, 1, 4);
        }
        break;
    }
}

/* 4: flies to them; it keeps two metres over them and the floor, or under the ceiling (unkBA7). */
void func_00693CD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00693CD0(Thing *t) {
    DrawObjFull *who = t->target;
    f32 y;

    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = t->unkC;
        func_006998C0(t, 0, t->unk4);
        MOTION(t, 2, 48.0f)
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 4) {
            FIELD(t, s16, 0x9C) = 0;
            WORK(t)->beat = 0;
        }
    case 1:
        func_0055C030(t, 1.0f);
        func_00699580(t, t->unkBD8);
        func_00699780(t, func_00346C50(t->pos, who->unk38) - t->unk9A, who->unk38);
        func_006998C0(t, 1, t->unk4);
        if (t->unkBA7 != 0) {
            if (!(WORK(t)->ceiling - 100.0f <= t->pos[1])) {
                t->pos[1] += 10.0f;
            } else if (WORK(t)->ceiling - 20.0f < t->pos[1]) {
                t->pos[1] -= 10.0f;
            }
        } else if (!NO_FLOOR(t)) {
            if (who == NULL) {
                y = WORK(t)->floor;
            } else {
                y = who->unk38[1];
            }
            if (!(150.0f + WORK(t)->floor <= t->pos[1]) || !(200.0f + y < t->pos[1])) {
                t->pos[1] += 5.0f;
            } else if (250.0f + WORK(t)->floor <= t->pos[1]) {
                t->pos[1] -= 5.0f;
            }
        } else if (who != NULL) {
            if (!(200.0f + who->unk38[1] < t->pos[1])) {
                t->pos[1] += 5.0f;
            } else if (300.0f + who->unk38[1] <= t->pos[1]) {
                t->pos[1] -= 5.0f;
            }
        }
        if (func_00604000(t, 0xFA) == 0) {
            func_00697930(t, 1, 0x10);
            break;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_006975F0(t);
        }
        break;
    }
}
#endif

/* 5: comes down, to the floor or a wall ahead. */
void func_00693FC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00693FC0(Thing *t) {
    f32 zero[3];

    clear((u8 *)zero, 0xC);
    t->unkBA3 = 3;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCC = 0.0f;
        t->unkD0 = -5.0f;
        t->unkD4 = 5.0f;
        MOTION(t, 2, 48.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        ROOT(t)[2] = t->unkD4;
        t->pos[1] -= 5.0f;
        if (t->pos[1] <= WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
        if (t->pos[1] <= D_00239E64 + WORK(t)->floor) {
            t->act[2]++;
            MOTION(t, 4, 0.0f)
        } else if (func_00698470(t, WORK(t)->normal, WORK(t)->at, 0, D_00239E60) != 0) {
            t->rot[1] = func_00346C50(WORK(t)->normal, zero);
            func_00697930(t, 1, 6);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            t->unkBA3 = 0;
            func_00697930(t, 1, 0);
        }
        if (t->layers[0].unk0 < 18.0f) {
            ROOT(t)[2] = t->unkD4;
        }
        t->pos[1] -= 5.0f;
        if (t->pos[1] <= WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
        break;
    }
}
#endif

/* 6: settles on a wall. */
void func_006941D0(Thing *t) {
    t->unkBA3 = 3;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00698060(t, 5, 0.0f);
        SPHERE(t, 1)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->unkBA3 = 1;
            t->unkC82 = 1;
            ACT_WAS(t)
            ACT(t, 1, 0)
            MOTION(t, 0, 0.0f)
            TURNED(t)
            t->unkC36 = 7;
        } else {
            SPHERE(t, 1)
        }
        break;
    }
}

/* It goes on as before (step act[3]), on what it is on now. */
#define ROUND(t) \
    (t)->unkC82 = 1; \
    ACT_WAS(t) \
    (t)->act[1] = (t)->act[3]; \
    (t)->act[2] = 1; \
    (t)->act[3] = 0;
#define GOES_ON(t) \
    MOTION(t, WORK(t)->was, 0.0f) \
    TURNED(t) \
    (t)->unkC36 = 7;

/* 7: round a corner: from wall to wall (inside 0, outside 1), between floor and wall (2), wall and ceiling (3). */
void func_00694350(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_00698060(t, 9, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_00698060(t, 10, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        func_00698060(t, 9, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        func_00698060(t, 9, 0.0f);
        break;
    case 4:
        if (ENDED(t, 1.0f)) {
            ROUND(t)
            GOES_ON(t)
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
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* 8: turns, either way. */
void func_006945D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006945D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkC != 0) {
            t->unk9A = 0x100;
        } else {
            t->unk9A = -0x100;
        }
        MOTION(t, 1, 0.0f)
        break;
    case 1:
        t->rot[1] += t->unk9A;
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            func_006973F0(t);
        }
        break;
    }
}
#endif

/* 9: hovers, not to be hit, until it sees someone. */
void func_00694690(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00694690(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        MOTION(t, 2, 48.0f)
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            t->unkE = 0;
            if (SEES(t)) {
                t->act[2]++;
                t->unkE = t->unkBAC[5] * 10;
            }
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            func_006973F0(t);
        }
        break;
    }
}
#endif

/* 10: sits on a wall until it does. */
void func_006947A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006947A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0 && SEES(t)) {
            func_00697530(t);
        }
        break;
    }
}
#endif

/* 11: flies about, until it comes to a wall. */
void func_00694850(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00694850(Thing *t) {
    f32 zero[3];
    Vec3 v;

    clear((u8 *)zero, 0xC);
    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        MOTION(t, 2, 48.0f)
        v = D_006FC1F8;
        DRIFTS(t, v, t->rot[1])
        break;
    case 1:
        t->act[2]++;
        switch (D_0023B060[rnd() & 7]) {
        case 0:
            t->unk9A = 0;
            break;
        case 1:
            t->unk9A = 0x200;
            break;
        case 2:
            t->unk9A = -0x200;
            break;
        }
        t->unkE = 20;
    case 2:
        func_0055C030(t, 1.0f);
        t->rot[1] += t->unk9A;
        if (!NO_FLOOR(t)) {
            if (!(200.0f + WORK(t)->floor < t->pos[1])) {
                t->pos[1] += 10.0f;
            } else if (300.0f + WORK(t)->floor <= t->pos[1]) {
                t->pos[1] -= 10.0f;
            }
        }
        if (SEES(t)) {
            func_00697930(t, 1, 4);
            break;
        }
        if (func_00698470(t, WORK(t)->normal, WORK(t)->at, 0, D_00239E60) != 0) {
            t->rot[1] = func_00346C50(WORK(t)->normal, zero);
            func_00697930(t, 1, 6);
        } else {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2] = 1;
            }
        }
        v = D_006FC1F8;
        DRIFTS(t, v, t->rot[1])
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00694850(Thing *t) {
    u8 frame[0x40];
    Vec3 v;
    f32 *var_a0;
    f32 temp_f1;
    f32 var_f0_2;
    s16 var_v0;
    s32 var_v1;
    u8 temp_v1;

    u8 temp_v1_2;

    var_a0 = (f32 *)(frame + 0x30);
    var_v1 = 0xC;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    t->unkBA5 = 1;
    t->unkBA3 = 3;
    temp_v1 = t->act[2];
    switch (temp_v1) {
    case 0:
        t->act[2] = temp_v1 + 1;
        t->unkBA3 = 3;
        func_00698060(t, 2, 48.0f);
        func_0055C4E0(t);
        FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006FC1F8, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)D_006FC1F8.z;
        func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        t->pos[0] += v.x;
        t->pos[2] += v.z;
        break;
    case 1:
        t->act[2] = temp_v1 + 1;
        temp_v1_2 = (u8)D_0023B060[func_001ADEF0(1) & 0xFFFF & 7];
        if (temp_v1_2 != 2) {
            var_v0 = 0x200;
            switch (temp_v1_2) {
            case 0:
                t->unk9A = 0;
                break;
            case 1:
                goto block_14;
            }
        } else {
            var_v0 = -0x200;
block_14:
            t->unk9A = var_v0;
        }
        t->unkE = 0x14;
    case 2:
        func_0055C030(t, 1.0f);
        t->rot[1] += t->unk9A;
        if (t->unk174 != 0xFF) {
            temp_f1 = FIELD(t, f32, 0xD40);
            if (!((200.0f + temp_f1) < t->pos[1])) {
                var_f0_2 = t->pos[1] + 10.0f;
                goto block_21;
            }
            if ((300.0f + temp_f1) <= t->pos[1]) {
                var_f0_2 = t->pos[1] - 10.0f;
block_21:
                t->pos[1] = var_f0_2;
            }
        }
        if (func_00604000(t, 0xFA) != 0) {
            func_00697930(t, 1, 4);
            return;
        }
        if ((t->unk5 == 0) && (func_00698470(t, (f32 *) &t->pushA.unk2[6], (f32 *) t->pushB.unk2, 0, D_00239E60) != 0)) {
            t->rot[1] = func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0x30));
            func_00697930(t, 1, 6);
        } else {
            t->unkE--;
            if (((s16)(t->unkE)) <= 0) {
                t->act[2] = 1;
            }
        }
        FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006FC1F8, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)D_006FC1F8.z;
        func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        t->pos[0] += v.x;
        t->pos[2] += v.z;
        break;
    }
}
#endif
#endif

/* 12: crawls out of the wall. */
void func_00694B70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00694B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0, 0.0f)
        break;
    case 1:
        t->pos[1] -= 10.0f;
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0 && SEES(t)) {
            t->act[2]++;
            func_00698060(t, 0x17, 0.0f);
        }
    case 2:
        if (ENDED(t, 1.0f)) {
            if (SEES(t)) {
                func_00697530(t);
            } else {
                func_006973F0(t);
            }
        }
        break;
    }
}
#endif

/* 13: to the height of the nest, */
void func_00694C90(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00694C90(Thing *t) {
    f32 a, b;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (!(200.0f + t->pos[1] < NEST_Y)) {
            t->unkD0 = -8.0f;
        } else {
            t->unkD0 = 8.0f;
        }
        MOTION(t, 8, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->pos[1] += t->unkD0;
        if (t->unkD0 < 0.0f) {
            a = 150.0f + NEST_Y;
            b = t->pos[1];
        } else {
            a = t->pos[1];
            b = 150.0f + NEST_Y;
        }
        if (b <= a) {
            t->act[2]++;
            func_00698060(t, 0x17, 0.0f);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            func_006973F0(t);
        }
        break;
    }
}
#endif

/* 14: and stays about it. */
void func_00694E10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00694E10(Thing *t) {
    s16 to;

    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = t->unkC;
        func_006998C0(t, 0, t->unk4);
        MOTION(t, 2, 48.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_00604000(t, 0xFA);
        to = func_00346C50(t->pos, NEST);
        func_00699580(t, to - t->rot[1]);
        func_00699780(t, to - t->unk9A, NEST);
        if (250.0f + NEST_Y < t->pos[1]) {
            t->pos[1] -= 5.0f;
        } else if (!(200.0f + NEST_Y <= t->pos[1])) {
            t->pos[1] += 5.0f;
        }
        t->unkE--;
        if (t->unkE <= 0) {
            func_006975F0(t);
        }
        break;
    }
}
#endif

/* 15: past them in a rush, a halt, and slowly on. */
void func_00694FA0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00694FA0(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = t->unkC;
        t->unk10 = 16;
        t->unkD4 = 20.0f / t->unk10;
        *(Vec3 *)WORK(t)->step = D_006FC1F8;
        t->unkD0 = -((RANDOM(5) * 2 + 10) / 10.0f);
        WORK(t)->beat = 6;
        MOTION(t, 2, 48.0f)
    case 1:
        func_0055C030(t, 1.0f);
        func_006995E0(t);
        func_00699650(t);
        if (--t->unk10 <= 0) {
            t->act[2]++;
            t->unk10 = 8;
            t->unkD4 = WORK(t)->step[2] / t->unk10;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        func_006995E0(t);
        func_00699650(t);
        if (!NO_FLOOR(t)) {
            if (t->pos[1] < WORK(t)->floor) {
                t->pos[1] = WORK(t)->floor;
            }
        }
        if (--t->unk10 <= 0) {
            t->act[2]++;
            func_006998C0(t, 0, t->unk4);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_006995E0(t);
        func_006998C0(t, 1, t->unk4);
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2]++;
            t->unk10 = 60;
            t->unkD4 = 0.0f;
            t->unkD0 = 90.0f / t->unk10;
            t->unk9A = t->rot[1];
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        func_006995E0(t);
        func_006998C0(t, 1, t->unk4);
        t->unkD4 += t->unkD0;
        if (!(t->unkD4 < 90.0f)) {
            t->unkD4 = 90.0f;
        }
        func_003405D0(func_003400C0((s16)(0.5f + 65536.0f * t->unkD4 / 360.0f)), &v.x, &D_006FC1F8.x);
        DRIFTS(t, v, t->unk9A)
        if (--t->unk10 <= 0) {
            if (t->unk4 == 1) {
                func_00697930(t, 1, 14);
            } else {
                func_00697930(t, 1, 4);
            }
        }
        break;
    }
}
#endif

/* 16: it lost them: it slows down, waits, and flies on. */
void func_00695390(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00695390(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = t->unkC;
        t->unk10 = 30;
        *(Vec3 *)WORK(t)->step = D_006FC1F8;
        t->unkD4 = AHEAD / t->unk10;
        MOTION(t, 2, 48.0f)
    case 1:
        func_0055C030(t, 1.0f);
        WORK(t)->step[2] -= t->unkD4;
        if (WORK(t)->step[2] <= 0.0f) {
            WORK(t)->step[2] = 0.0f;
        }
        v = *(Vec3 *)WORK(t)->step;
        DRIFTS(t, v, t->unk9A)
        if (--t->unk10 <= 0) {
            t->act[2]++;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2]++;
            t->unk10 = 30;
            WORK(t)->step[2] = 0.0f;
            t->unk9A = t->rot[1];
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        WORK(t)->step[2] += t->unkD4;
        if (!(WORK(t)->step[2] < AHEAD)) {
            WORK(t)->step[2] = AHEAD;
        }
        v = *(Vec3 *)WORK(t)->step;
        DRIFTS(t, v, t->unk9A)
        if (--t->unk10 <= 0) {
            func_00697930(t, 1, 11);
        }
        break;
    }
}
#endif

/* ---- 2: at someone ---- */

void func_00695640(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00695640(Thing *t) {
    D_0023B050[t->act[1]](t);
}
#endif

/* First it rises a little, and turns to them. */
#define RISES(t) \
    case 0: \
        (t)->act[2]++; \
        (t)->unkE = 15; \
        (t)->unkD0 = 2.0f; \
        MOTION(t, 8, 0.0f) \
        break;
#define AIMS(t) \
        func_0055C030(t, 1.0f); \
        (t)->pos[1] += (t)->unkD0; \
        (t)->rot[1] += func_006034E0((t)->unkBD8, 0x800); \
        (t)->unkE--;

/* 0: dives with its sting. */
void func_00695660(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00695660(Thing *t) {
    f32 n[4];
    f32 hit[4];
    Vec3 v;

    t->unkBA3 = 3;
    t->unkBA5 = 1;
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    RISES(t)
    case 1:
        AIMS(t)
        if (t->unkE <= 0) {
            t->act[2]++;
            MOTION(t, 11, 0.0f)
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 24.0f)) {
            t->act[2]++;
            v = D_006FC240;
            func_00191590(&v.x, RAD(t->rot[1]));
            *(Vec3 *)&t->unkCC = v;
            t->unkE = 10;
            HURT(t) &= ~1;
            func_005A9960(t, 0x6D, 1);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        if (!NO_FLOOR(t)) {
            if (!(t->unk170 < t->pos[1])) {
                t->pos[1] = t->unk170;
            }
        }
        if (func_005780F0(t) != 0) {
            t->act[2]++;
            HURT(t) |= 1;
            func_001B79B0(t, 8, 0);
            func_00698060(t, 12, 0.0f);
            break;
        }
        t->unkE--;
        if (t->unkE <= 0 || func_00698470(t, n, hit, 0, 50.0f) != 0) {
            t->act[2]++;
            HURT(t) |= 1;
            func_00698060(t, 12, 0.0f);
        }
        break;
    case 4:
        if (ENDED(t, 1.0f)) {
            t->rot[1] += -0x8000;
            func_00698110(t, 2, 48.0f);
            func_00699540(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024A028[];

void func_00695660(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A028[t->act[1]])(t);
}
#endif
#endif

/* 1: swings at them, from side to side and up and down. */
void func_006959B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006959B0(Thing *t) {
    Vec3 v;

    t->unkBA3 = 3;
    t->unkBA5 = 1;
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    RISES(t)
    case 1:
        AIMS(t)
        if (t->unkE <= 0) {
            t->act[2]++;
            WORK(t)->step[0] = 0.0f;
            WORK(t)->step[1] = 0.0f;
            WORK(t)->step[2] = 0.0f;
            t->unkCC = 0.0f;
            t->unkD0 = D_00239E48;
            t->unkD4 = D_00239D4C;
            WORK(t)->beat = 40;
            t->unkC = 40;
            t->unkE = WORK(t)->beat / 2;
            t->unk10 = WORK(t)->beat / 4;
            HURT(t) &= ~1;
            func_005A9960(t, 0x81, 1);
            MOTION(t, 0x18, 0.0f)
        }
        break;
    case 2:
        t->unk54A |= 4;
        func_0055C030(t, 1.0f);
        func_003404F0(WORK(t)->step, WORK(t)->step, &t->unkCC);
        if (WORK(t)->step[2] <= AHEAD) {
            WORK(t)->step[2] = AHEAD;
        }
        v = *(Vec3 *)WORK(t)->step;
        func_00191590(&v.x, RAD(t->rot[1]));
        vec_add(t->pos, (f32 *)&v);
        t->unkE--;
        if (t->unkE <= 0) {
            t->unkE = WORK(t)->beat / 2;
            t->unkCC = -t->unkCC;
            t->unkD4 = -t->unkD4;
        }
        if (--t->unk10 <= 0) {
            t->unk10 = WORK(t)->beat / 2;
            t->unkD0 = -t->unkD0;
        }
        t->unkC--;
        if (t->unkC <= 0) {
            HURT(t) |= 1;
            func_00699540(t);
        }
        break;
    }
}
#endif

/* ---- 3: hit ---- */

void func_00695CC0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006FC180[t->act[1]](t);
}

/* On its back, and up again (6). */
#define ON_BACK(t) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        MOTION(t, 0x12, 0.0f) \
        break; \
    case 1: \
        if (func_0055C030(t, 1.0f) == 1) { \
            (t)->act[2]++; \
            MOTION(t, 0x13, 0.0f) \
        } \
        break; \
    case 2: \
        if (func_0055C030(t, 1.0f) == 1) { \
            func_00697930(t, 3, 6); \
        } \
        break; \
    }

/* 0: on the floor. */
void func_00695D10(Thing *t) {
    ON_BACK(t)
}

/* 1 and 2 */
void func_00695E00(Thing *t) {
    ON_BACK(t)
}

/* 3: in the air: it only sways. */
void func_00695EF0(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 14, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            func_00697930(t, 1, 4);
        }
        if (!(WORK(t)->floor <= t->pos[1])) {
            t->pos[1] = WORK(t)->floor;
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            func_00697930(t, 1, 4);
        }
        break;
    }
}

/* Falls to the floor. */
#define LANDS(t, more) \
    func_0055C030(t, 1.0f); \
    if (!(D_00239E5C + WORK(t)->floor < (t)->pos[1])) { \
        (t)->act[2]++; \
        (t)->pos[1] = D_00239E5C + WORK(t)->floor; \
        (t)->unkBA3 = 0; \
        func_00698060(t, 0x13, 0.0f); \
        more \
    } \
    OVER_FLOOR(t)

/* 4 and 5: it falls (over a drop it catches itself). */
void func_00695FE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00695FE0(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 16, 0.0f)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (NO_FLOOR(t)) {
                t->act[2] = 4;
                t->unkE = 2;
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        LANDS(t, )
        break;
    case 3:
        t->unkBA5 = 0;
        if (ENDED(t, 1.0f)) {
            func_00697930(t, 4, 1);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2]++;
            func_00698060(t, 14, 16.0f);
        }
        break;
    case 5:
        if (ENDED(t, 1.0f)) {
            func_006973F0(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_006A8960(u8 *arg0);
void F2_func_006A89E0(Thing *arg0);

void func_00695FE0(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00698060(t, 0x10, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (t->unk174 == 0xFF) {
                t->act[2] = 4;
                t->unkE = 2;
            } else {
                t->act[2] += 1;
            }
            F2_func_006A8960((u8 *)t);
            return;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!((D_00239E5C + FIELD(t, f32, 0xD40)) < t->pos[1])) {
            t->act[2] += 1;
            t->pos[1] = D_00239E5C + FIELD(t, f32, 0xD40);
            t->unkBA3 = 0;
            func_00698060(t, 0x13, 0.0f);
        }
        F2_func_006A89E0(t);
        break;
    case 3:
        t->unkBA5 = 0;
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_00697930(t, 4, 1);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2] += 1;
            func_00698060(t, 0xE, 16.0f);
        }
        F2_func_006A89E0(t);
        break;
    case 5:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_00697930(t, 1, 4);
        }
        break;
    }
}
#endif
#endif

/* 6: up again. */
void func_006961E0(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0x15, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            func_00697930(t, 1, 4);
        }
        break;
    }
}

/* Dead: to where it comes back from (4, 2) if its set says so, or it fades (4, 0). */
#define GONE(t) \
    if (D_0071A030[(t)->set].unk44 == 1) { \
        func_00697930(t, 4, 2); \
    } else { \
        func_00697930(t, 4, 0); \
    }
#define UP_OR_GONE(t) \
    if (ENDED(t, 1.0f)) { \
        if ((t)->hp > 0) { \
            func_00697930(t, 4, 1); \
        } else { \
            GONE(t) \
        } \
    }

/* 7: off a wall. */
void func_00696270(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00696270(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        MOTION(t, 0x11, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            MOTION(t, 16, 18.0f)
        }
        break;
    case 2:
        LANDS(t, )
        break;
    case 3:
        t->unkBA5 = 0;
        UP_OR_GONE(t)
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A074[][0x60];

void func_00696270(Thing *t) {
    f32 temp_f1;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        func_00698060(t, 0x11, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->act[2] += 1;
            func_00698060(t, 0x10, 18.0f);
            func_0055C4E0(t);
            F2_func_006A8960((u8 *)t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!((D_00239E5C + FIELD(t, f32, 0xD40)) < t->pos[1])) {
            t->act[2] += 1;
            t->pos[1] = D_00239E5C + FIELD(t, f32, 0xD40);
            t->unkBA3 = 0;
            func_00698060(t, 0x13, 0.0f);
        }
        temp_f1 = FIELD(t, f32, 0xD40);
        if (!(temp_f1 < t->pos[1])) {
            t->pos[1] = temp_f1;
        }
        F2_func_006A89E0(t);
        break;
    case 3:
        t->unkBA5 = 0;
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_00697930(t, 4, 1);
                return;
            }
            if (*D_0071A074[t->set] == 1) {
                func_00697930(t, 4, 2);
                return;
            }
            func_00697930(t, 4, 0);
        }
        break;
    }
}
#endif
#endif

/* 8: off the ceiling. */
#ifndef VERSION_F2
void func_00696450(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00698060(t, 4, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            t->unkBA3 = 3;
            func_00577F80(t, WORK(t)->normal);
            t->unkD0 = -5.0f;
            MOTION(t, 16, 18.0f)
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (t->pos[1] <= t->unk170) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            t->unkBA3 = 0;
            func_00698060(t, 0x13, 0.0f);
        }
        break;
    case 3:
        UP_OR_GONE(t)
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00696450(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00698060(t, 4, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            t->unkBA5 = 1;
            t->unkBA3 = 3;
            func_00577F80(t, (f32 *) &t->pushA.unk2[6]);
            t->unkD0 = -5.0f;
            func_00698060(t, 0x10, 18.0f);
            func_0055C4E0(t);
            F2_func_006A8960((u8 *)t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (t->pos[1] <= t->unk170) {
            t->act[2] += 1;
            t->pos[1] = t->unk170;
            t->unkBA3 = 0;
            func_00698060(t, 0x13, 0.0f);
        }
        F2_func_006A89E0(t);
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_00697930(t, 4, 1);
                return;
            }
            if (*D_0071A074[t->set] == 1) {
                func_00697930(t, 4, 2);
                return;
            }
            func_00697930(t, 4, 0);
        }
        break;
    }
}
#endif

/* 9: dies on the floor. */
void func_00696620(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        MOTION(t, 0x12, 0.0f)
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            MOTION(t, 0x13, 0.0f)
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            MOTION(t, 0x16, 0.0f)
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) == 1) {
            GONE(t)
        }
        break;
    }
}

/* 10: dies in the air. */
void func_006967D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006967D0(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        MOTION(t, 16, 0.0f)
        break;
    case 1:
        t->unkBA5 = 1;
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (NO_FLOOR(t)) {
                t->act[2] = 5;
                t->unkE = 40;
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        t->unkBA5 = 1;
        LANDS(t, func_0055C4E0(t);)
        break;
    case 3:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            MOTION(t, 0x16, 0.0f)
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if (func_0055C030(t, 1.0f) == 1) {
            GONE(t)
        }
        break;
    case 5:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[2] = 3;
            MOTION(t, 0x13, 0.0f)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006967D0(Thing *t) {
    f32 temp_f1;
    u8 temp_v1_2;

    u8 temp_v1_3;

    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        func_00698060(t, 0x10, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        t->unkBA5 = 1;
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (t->unk174 == 0xFF) {
                t->act[2] = 5;
                t->unkE = 0x28;
            } else {
                t->act[2] += 1;
            }
            F2_func_006A8960((u8 *)t);
            return;
        }
        break;
    case 2:
        t->unkBA5 = 1;
        func_0055C030(t, 1.0f);
        if (!((D_00239E5C + FIELD(t, f32, 0xD40)) < t->pos[1])) {
            t->act[2] += 1;
            t->pos[1] = D_00239E5C + FIELD(t, f32, 0xD40);
            t->unkBA3 = 0;
            func_00698060(t, 0x13, 0.0f);
            func_0055C4E0(t);
        }
        temp_f1 = FIELD(t, f32, 0xD40);
        if (!(temp_f1 < t->pos[1])) {
            t->pos[1] = temp_f1;
        }
        F2_func_006A89E0(t);
        break;
    case 3:
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            t->act[2] += 1;
            func_00698060(t, 0x16, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 4:
        t->unkBA5 = 0;
        if ((s8)func_0055C030(t, 1.0f) == 1) {
            if (*D_0071A074[t->set] == 1) {
                func_00697930(t, 4, 2);
                return;
            }
            func_00697930(t, 4, 0);
        }
        break;
    case 5:
        func_0055C030(t, 1.0f);
        if (t->unkE > 0) {
            t->unkE--;
            return;
        }
        temp_v1_2 = t->color[0];
        if ((s32)temp_v1_2 < 8) {
            t->color[0] = 0;
            t->visible = 0;
            t->unkBA5 = 0;
            if (*D_0071A074[t->set] == 1) {
                func_00697930(t, 4, 2);
            } else {
                func_00697930(t, 4, 0);
            }
        } else {
            t->color[0] = temp_v1_2 - 8;
        }
        temp_v1_3 = t->color[0];
        t->color[2] = temp_v1_3;
        t->color[1] = temp_v1_3;
        t->color[3] = temp_v1_3;
        break;
    }
}
#endif
#endif

/* ---- 4: down ---- */

#ifndef VERSION_F2
void func_00696A60(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    D_006FC1B0[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00696A60(Thing *t) {
    u16 temp_a1;

    temp_a1 = t->unk54A | 4;
    t->unk54A = temp_a1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    ((s16 (*)(Thing *, u16)) D_006FC1B0[t->act[1]])(t, temp_a1);
}
#endif

/* Lies a little, then fades. */
#define FADES(t) \
    case 0: \
        (t)->act[2]++; \
        (t)->unkE = 20; \
        func_006050D0(t); \
        func_00698060(t, 0x14, 0.0f); \
        break; \
    case 1: \
        (t)->unkE--; \
        if ((t)->unkE <= 0) { \
            (t)->act[2]++; \
        } \
        func_0055C030(t, 0.0f); \
        break; \
    case 2: \
        if ((t)->color[0] < 8) { \
            (t)->color[0] = 0; \
            (t)->act[2]++; \
            (t)->visible = 0; \
            (t)->color[0] = 0xFF; \
        } else { \
            (t)->color[0] -= 8; \
        } \
        (t)->color[3] = (t)->color[1] = (t)->color[2] = (t)->color[0]; \
        func_0055C030(t, 0.0f); \
        break;

/* 0: dead. */
void func_00696AA0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00696AA0(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    FADES(t)
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        MOTION(t, 0x14, 0.0f)
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00696AA0(Thing *t) {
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
        func_00698060(t, 0x14, 0.0f);
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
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
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        func_00698060(t, 0x14, 0.0f);
        func_0055C4E0(t);
        break;
    }
}
#endif
#endif

/* 1: gets up. */
void func_00696C00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00698060(t, 0x15, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_006973F0(t);
        }
        break;
    }
}

/* A place enemies come from (func_00602EA0). */
typedef struct {
    u8 step;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    s16 rot;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} ComeFrom;

/* 2: dead, until its time is up: then another comes. */
void func_00696C80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00696C80(Thing *t) {
    ComeFrom *p;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    FADES(t)
    case 3:
        t->unk54A |= 1;
        t->visible = 0;
        if (D_00386310[t->set] == 0xFF) {
            p = (ComeFrom *)func_00602EA0(t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
            if (p != NULL) {
                D_0071A030[t->set].unk45 = 0;
                D_0071A030[t->set].unk43 = p->unk1;
                if (!ROOM5(62)) {
                    t->pos[0] = p->pos[0];
                    t->pos[1] = p->pos[1];
                    t->pos[2] = p->pos[2];
                    t->rot[1] = p->rot;
                }
                t->hp = t->maxHp;
                t->unkBA5 = 1;
                func_00697930(t, 10, p->step);
            }
        }
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        MOTION(t, 0x14, 0.0f)
        break;
    }
}
#endif

/* ---- 5: not there yet ---- */

void func_00696EE0(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* 0 and 1 */
void func_00696F30(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* The scene is played, or the players are there (unk2E): after so many seconds (unk41) it comes. */
#define IT_COMES(t) (D_0071A030[(t)->set].unk2E != 0)
#define COMES_IN(t) (t)->unkE = (s16)D_0071A030[(t)->set].unk41 * 60 / SKIP;

/* 2: flying. */
void func_00696F70(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkBA3 = 3;
        if (IT_COMES(t)) {
            ACT(t, 1, 9)
            COMES_IN(t)
            t->unkC2B = 0;
            func_00602250(t->unkC44, func_006022A0(t->pos, -1));
            func_00576690(t, 0x1E);
        }
        break;
    }
}

/* On the wall it finds, in step `step`; without one on the floor. */
#define ON_A_WALL(t, step) \
    if (func_00699120(t, WORK(t)->normal, WORK(t)->at) != 0) { \
        ACT(t, 1, step) \
        TURNED(t) \
        func_003404F0((t)->pos, WORK(t)->at, WORK(t)->normal); \
    } else { \
        ACT(t, 1, 0) \
        (t)->unkBA3 = 0; \
    } \
    (t)->unkC2B = 0; \
    func_00576690(t, 0x32);

/* 3: on a wall. */
void func_00697080(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00697080(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkBA3 = 1;
        if (IT_COMES(t)) {
            t->visible = 1;
            COMES_IN(t)
            ON_A_WALL(t, 10)
        }
        break;
    }
}
#endif

/* 4: out of a wall. */
void func_006971D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006971D0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        t->visible = 0;
    case 1:
        if (IT_COMES(t)) {
            t->act[2]++;
            COMES_IN(t)
        }
        break;
    case 2:
        t->unkE--;
        if (t->unkE <= 0) {
            t->visible = 1;
            ON_A_WALL(t, 12)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];

void func_006971D0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        t->visible = 0;
    case 1:
        t->visible = 0;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)((s16)(s64)FIELD((D_0071A071 + (t->set * 0x60)), u8, 0) * 0x3C) / (s32)D_0023BF7C);
        }
        break;
    case 2:
        t->visible = 0;
        t->unkE--;
        if (t->unkE <= 0) {
            t->visible = 1;
            if (func_00699120(t, (f32 *) &t->pushA.unk2[6], (f32 *) t->pushB.unk2) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pushB.unk2), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->unkBA3 = 0;
            }
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        break;
    }
}
#endif
#endif

/* ---- 10: another comes ---- */

void func_00697360(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00697360(Thing *t) {
    D_0023B068[t->act[1]](t);
}
#endif

/* From over the nest. */
void func_00697380(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 1;
    t->unkBA3 = 3;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
    t->pos[1] = 400.0f + NEST_Y;
    ACT(t, 1, 13)
}

/* ---- what comes next ---- */

/* Nobody there. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006973F0(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    D_0023B070[t->unk4](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006973F0(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    ((s16 (*)(Thing *)) D_0023B070[t->unk4])(t);
}
#endif
#endif

#define NEXT(t) \
    (t)->act[0] = 1; \
    (t)->act[1] = (t)->unkBA0; \
    func_006979D0(t); \
    (t)->unkC36 = 1;

void func_00697430(Thing *t) {
    if (t->unkBA3 == 1 || t->unkBA3 == 2) {
        t->unkBA0 = 0;
    } else if (rnd() & 1) {
        t->unkBA0 = 0;
    } else if (rnd() & 3) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 8;
    }
    NEXT(t)
}

void func_006974E0(Thing *t) {
    t->unkBA0 = 14;
    NEXT(t)
}

#define NOTICES(t) (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])
/* Held, lying or the like: not to be stung. */
#define SAFE(o) (((o)->unkBA0 & GAME(0x2000178, 0x81C8)) || (o)->act[0] == 5)

/* Someone is: it takes off. */
void func_00697530(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    ACT_WAS(t)
    if (NOTICES(t) < 0xFA) {
        func_006973F0(t);
        return;
    }
    if (t->unkBA3 == 1) {
        t->unkBA0 = 3;
    } else {
        t->unkBA0 = 2;
    }
    ACT(t, 1, t->unkBA0)
    func_006979D0(t);
    t->unkC36 = 1;
}

/* In the air: at them, or round them once more. */
#ifdef NON_MATCHING   /* first draft */
void func_006975F0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    D_0023B078[t->unk4](t);
}
#endif

/* A dive or a swing. */
#define ATTACKS(t) \
    (t)->act[0] = 2; \
    if (rnd() & 1) { \
        (t)->act[1] = 0; \
    } else { \
        (t)->act[1] = 1; \
    }

#ifndef VERSION_F2
void func_00697650(Thing *t) {
    DrawObjFull *who = t->target;

    if (NOTICES(t) < 0xFA) {
        ACT12(t, 1, 0x10)
    } else {
        switch (func_00575E40(t, 0x10000, 0x18, 400.0f)) {
        case 3:
        case 4:
            if (SAFE(who)) {
                ACT12(t, 1, 4)
            } else {
                ATTACKS(t)
            }
            break;
        default:
        case 1:
        case 2:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                ACT12(t, 1, 15)
            } else {
                ACT12(t, 1, 4)
            }
            break;
        }
    }
    func_006979D0(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00697650(Thing *t) {
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
        var_v0 = 0x10;
        t->act[0] = 1;
        goto block_17;
    }
    switch (((s8)(func_00575E40(t, 0x10000, 0x18, 400.0f)))) {
    case 3:
    case 4:
        if (FIELD(temp_s0, s32, 0xBB8) & 0x8DC8) {
            var_v0 = 4;
            t->act[0] = 1;
            goto block_17;
        }
        t->act[0] = 2;
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            t->act[1] = 0;
        } else {
            var_v0 = 1;
block_17:
            t->act[1] = var_v0;
        }
        break;
    default:
    case 1:
    case 2:
        if (t->unkBE8[0] == 1) {
            if (t->unkBE8[1] == 4) {
                t->act[0] = 1;
                var_v0 = 0xF;
            } else {
                goto block_16;
            }
        } else {
block_16:
            var_v0 = 4;
            t->act[0] = 1;
        }
        goto block_17;
    }
    func_006979D0(t);
    t->unkC36 = 1;
}
#endif

/* (By the nest.) */
#ifndef VERSION_F2
void func_006977D0(Thing *t) {
    DrawObjFull *who;

    if (func_00604000(t, 0xFA) == 0) {
        func_00697930(t, 1, 14);
        return;
    }
    who = t->target;
    switch (func_00575E40(t, 0x10000, 0x18, 400.0f)) {
    case 4:
        if (SAFE(who)) {
            ACT12(t, 1, 14)
        } else {
            ATTACKS(t)
        }
        break;
    case 1:
    case 2:
    case 3:
    default:
        if (rnd() & 3) {
            ACT12(t, 1, 14)
        } else {
            ACT12(t, 1, 15)
        }
        break;
    }
    func_006979D0(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006977D0(Thing *t) {
    s64 temp_a1;
    u8 var_v0;

    u8 *temp_s1;

    if (func_00604000(t, 0xFA) == 0) {
        func_00697930(t, 1, 0xE);
        return;
    }
    temp_s1 = t->target;
    temp_a1 = (s8)(func_00575E40(t, 0x10000, 0x18, 400.0f));
    switch (temp_a1) {
    case 4:
        if (FIELD(temp_s1, s32, 0xBB8) & 0x8DC8) {
            t->act[0] = 1;
            var_v0 = 0xE;
            goto block_16;
        }
        t->act[0] = 2;
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            t->act[1] = 0;
        } else {
            var_v0 = 1;
block_16:
            t->act[1] = var_v0;
        }
        break;
    case 1:
    case 2:
    default:
    case 3:
        if (func_001ADEF0(1) & 0xFFFF & 3) {
            var_v0 = 0xE;
            t->act[0] = 1;
        } else {
            var_v0 = 0xF;
            t->act[0] = 1;
        }
        goto block_16;
    }
    func_006979D0(t);
    t->unkC36 = 1;
}
#endif

/* Action act, step `step`. */
void func_00697930(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    func_006979D0(t);
    if (act == 10) {
        t->unkC36 = 0x20;
    } else {
        t->unkC36 = 1;
    }
}

/* (Nothing.) */
#ifdef NON_MATCHING   /* first draft */
void func_006979A0(Thing *t) {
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

/* How long it takes (unkE), and which way it goes (unkC). */
#ifdef NON_MATCHING   /* first draft */
void func_006979D0(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = (RANDOM(600) + 300) / SKIP;
            break;
        case 4:
            if (t->unkBE8[0] == 1 && (t->unkBE8[1] == 11 || t->unkBE8[1] == 4 || t->unkBE8[1] == 15)) {
                t->unkC = t->unk9A;
            } else {
                t->unkC = t->rot[1];
            }
            t->unkE = 30;
            break;
        case 8:
            t->unkC = rnd() & 1;
            t->unkE = (rnd() % 2) * 30 + 30;
            break;
        case 14:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 15) {
                t->unkC = t->unk9A;
            } else {
                t->unkC = t->rot[1];
            }
            t->unkE = (RANDOM(6) + 3) * 30 / SKIP;
            break;
        case 11:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                t->unkC = t->unk9A;
            } else {
                t->unkC = t->rot[1];
            }
            break;
        case 15:
            t->unkC = t->unk9A;
            t->unkE = (RANDOM(3) + 1) * 10;
            break;
        case 16:
            t->unkC = t->unk9A;
            t->unkE = (RANDOM(3) + 1) * 10;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    func_006979A0(t);
}
#endif

/* The wound, and what it does: 1 a new action. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00697C90(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s8 how;

    t->unk11C = who;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        who->unkB1E = 6;
    }
    D_006F74F0[t->pad140[1]](t, 6);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(who);
    }
    how = func_0060F0C0(t, who, 100);
    if (how == 2) {
        how = 0;
    }
    ACT_WAS(t)
    t->unk1A8 = D_0023B090[0];
    switch (t->act[0]) {
    default:
        if (how != 0) {
            func_00697EA0(t);
        } else {
            func_00697F10(t, t->pad140[0]);
        }
        break;
    case 2:
        if (t->unkB24 != NULL) {
            FIELD(t->unkB24, u8, 0xB1E) = 6;
        }
        func_00635610(t);
        HURT(t) |= 1;
        if (how != 0) {
            func_00697EA0(t);
        } else {
            func_00697F10(t, t->pad140[0]);
        }
        break;
    case 3:
        if (how != 0) {
            func_00697EA0(t);
        } else {
            func_005777B0(D_0023B058, WORK(t));
        }
        return 1;
    case 4:
        t->act[0] = 3;
        t->act[1] = 0;
        break;
    }
    if (how == 1) {
        func_00577CA0(t, D_0071A030[t->set].unk44 == 1 ? 2 : 0);
        D_0071A030[t->set].unk45 = 1;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];
extern u8 F2_D_0024A030[];

s32 func_00697C90(Thing *t) {
    DrawObjFull *temp_v0;
    s64 var_s0;

    u8 var_a1;

    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    D_006F74F0[t->pad140[1]](t, 6);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_s0 = (s8)(func_0060F0C0(t, temp_v0, 0x64));
    if (var_s0 == 2) {
        var_s0 = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unk1A8 = *D_0023B090;
    switch (t->act[0]) {
    case 2:
        if (t->unkB24 != NULL) {
            FIELD(t->unkB24, s8, 0xB36) = 6;
        }
        func_00635610(t);
        t->parts[0x21] |= 1;
        if (var_s0 != 0) {
            func_00697EA0(t);
        } else {
            func_00697F10(t, t->pad140[0]);
        }
        break;
    case 3:
        if (var_s0 != 0) {
            func_00697EA0(t);
        } else {
            func_005777B0(F2_D_0024A030, &t->padCD0[8]);
        }
        break;
    case 4:
        t->act[0] = 3;
        t->act[1] = 0;
        break;
    default:
        if (var_s0 != 0) {
            func_00697EA0(t);
        } else {
            func_00697F10(t, t->pad140[0]);
        }
        break;
    }
    if ((s8)var_s0 == 1) {
        if (*D_0071A074[t->set] == 1) {
            var_a1 = 2;
        } else {
            var_a1 = 0;
        }
        func_00577CA0(t, var_a1);
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
    }
    return 1;
}
#endif
#endif

/* Its last, by what it is on. */
#ifdef NON_MATCHING   /* first draft */
void func_00697EA0(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        t->act[1] = 9;
        break;
    case 1:
        t->act[1] = 7;
        break;
    case 2:
        t->act[1] = 8;
        /* fall through (as in the original) */
    case 3:
        t->act[1] = 10;
        break;
    }
}
#endif

/* Any other: by how hard, too. */
#define BY_FORCE(t, hard, a, b, c) \
    switch (hard) { \
    case 0: \
        (t)->act[1] = (a); \
        break; \
    case 1: \
        (t)->act[1] = (b); \
        break; \
    case 2: \
        (t)->act[1] = (c); \
        break; \
    }

void func_00697F10(Thing *t, u8 hard) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        BY_FORCE(t, t->pad140[0], 0, 1, 2)
        break;
    case 1:
        BY_FORCE(t, t->pad140[0], 7, 7, 7)
        break;
    case 2:
        BY_FORCE(t, t->pad140[0], 8, 8, 8)
        break;
    case 3:
        BY_FORCE(t, t->pad140[0], 3, 4, 5)
        break;
    }
}

/* ---- how it moves ---- */

/* Starts a motion. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00698060(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;

    if (t->unk520 == motion) {
        func_0055C030(t, 1.0f);
        return;
    }
    switch (t->act[0]) {
    case 0:
        blend = 0.0f;
        break;
    case 1:
        switch (t->unk520) {
        case 5:
            blend = 0.0f;
            break;
        case 9:
        case 10:
            blend = 0.0f;
            break;
        default:
            if (motion == 3) {
                blend = 0.0f;
            }
            break;
        }
        break;
    }
    func_00578150(t, motion, start, blend);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);

void func_00698060(Thing *t, s32 motion, f32 start) {
    f32 var_f13;

    var_f13 = 10.0f;
    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            var_f13 = 0.0f;
        } else if (t->act[0] == 1) {
            switch (t->unk520) {
            case 9:
            case 0xA:
                var_f13 = 0.0f;
                break;
            case 5:
                var_f13 = 0.0f;
                break;
            default:
                if (motion == 3) {
                    var_f13 = 0.0f;
                }
                break;
            }
        }
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), start, var_f13);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif
#endif

/* ... without a blend. */
#ifndef VERSION_F2
void func_00698110(Thing *t, s32 motion, f32 start) {
    if (t->unk520 != motion) {
        func_00578150(t, motion, start, 0.0f);
    }
    func_0055C030(t, 1.0f);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00698110(Thing *t, s32 motion, f32 start) {
    if (t->unk520 != motion) {
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), start, 0.0f);
    }
    func_0055C030(t, 1.0f);
}
#endif

/* The motion's step, for this frame. */
#ifdef NON_MATCHING   /* first draft */
void func_00698160(Thing *t) {
    f32 m[16];
    f32 q[16];
    f32 s[16];

    if (t->unkBA3 == 0) {
        func_0018F7C0(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    } else if (t->act[0] == 1 && (t->act[1] == 7 || t->act[1] == 6)) {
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
    } else {
        func_0018F7C0(m);
        func_00340310(0, t->rot[1], 0, m);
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
void func_00698350(Thing *t) {
    f32 q[16];
    Vec3 v;

    func_0018F7C0(t->mtx);
    if (t->unkBA3 == 3) {
        func_005B48F0(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
        if (t->unkBA3 != 0) {
            func_00191C20(WORK(t)->turn, q);
            func_00190DB0(t->mtx, q);
        }
    }
    func_001913A0(&v.x, OWED(t), t->mtx);
    t->pos[0] += v.x + OWED_TO(t)[0];
    t->pos[1] += v.y + OWED_TO(t)[1];
    t->pos[2] += v.z + OWED_TO(t)[2];
    OWED(t)[0] = OWED(t)[1] = OWED(t)[2] = 0.0f;
    OWED_TO(t)[0] = OWED_TO(t)[1] = OWED_TO(t)[2] = 0.0f;
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
#endif

/* Whether there is a wall within `far` the way it heads (and `turn` from there): its normal and where. */
#ifdef NON_MATCHING   /* first draft */
s32 func_00698470(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 far) {
    s32 kind;
    f32 at[3];
    Vec3 to;
    Vec3 v;
    f32 m[16];
    s16 rx = t->rot[0];
    s16 ry = t->rot[1] + turn;

    to.x = 0.0f;
    to.y = 0.0f;
    to.z = far;
    func_0018F7C0(m);
    func_00340210(rx, ry, 0, m);
    func_001913A0(&v.x, &to.x, m);
    func_003404F0(&v.x, &v.x, t->pos);
    if (func_005494C0(t->pos, &v.x, at, &to.x, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        *(Vec3 *)normal = to;
        *(Vec3 *)hit = *(Vec3 *)at;
        return 1;
    }
    return 0;
}
#endif

/* To the corner's action. */
#define TO_CORNER(t, how) \
    ACT_WAS(t) \
    WORK(t)->was = (t)->unk520; \
    (t)->act[3] = (t)->act[1]; \
    (t)->act[1] = 7; \
    (t)->act[2] = (how);

/* On the floor or the ceiling: a wall ahead: it goes on that. */
#ifdef NON_MATCHING   /* first draft */
void func_006985C0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];
    f32 step[4];
    f32 zero[4];
    f32 len;
    s32 back;

    clear((u8 *)zero, 0xC);
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    func_003405D0(73.0f / len, step, t->unkC0);
    func_003404F0(to, step, t->pos);
    if (func_005494C0(t->pos, to, hit, n, WALLS, 0, &kind) == 0 || !HOLDS(kind)) {
        return;
    }
    TO_CORNER(t, t->unkBA3 == 0 ? 2 : 3)
    back = 0;
    if (t->unkBA3 == 2) {
        if (func_001917C0(WORK(t)->normal, n) == 0.0f) {
            t->rot[1] = func_00346C50(n, zero);
            back = 1;
        } else {
            t->rot[1] = func_00346C50(zero, n);
        }
    } else {
        t->rot[1] = func_00346C50(n, zero);
    }
    t->unk54A |= 1;
    t->pos[0] = hit[0] + n[0] * 74.0f;
    t->pos[1] = hit[1] + n[1] * 74.0f;
    t->pos[2] = hit[2] + n[2] * 74.0f;
    func_00698350(t);
    if (back != 0) {
        t->rot[1] += -0x8000;
    }
    t->unkC36 = 7;
    *(Vec3 *)WORK(t)->at = *(Vec3 *)hit;
    *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
}
#endif

/* On a wall: the floor, the ceiling, or another wall, in the corner or round it. */
#ifdef NON_MATCHING   /* first draft */
void func_00698800(Thing *t) {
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
    f32 len;
    u8 how;

    clear((u8 *)zero, 0xC);
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    *(Vec3 *)to = *(Vec3 *)t->unkC0;
    func_003405D0(73.0f / len, step, to);
    to[0] += step[0] + (t->pos[0] + WORK(t)->normal[0]);
    to[1] += step[1] + (t->pos[1] + WORK(t)->normal[1]);
    to[2] += step[2] + (t->pos[2] + WORK(t)->normal[2]);
    if (to[1] < WORK(t)->floor) {
        TO_CORNER(t, 2)
        t->rot[1] = func_00346C50(zero, WORK(t)->normal);
        t->pos[1] = WORK(t)->floor + 74.0f;
        func_00698350(t);
        t->unkC36 = 7;
        return;
    }
    if (!(to[1] <= WORK(t)->ceiling)) {
        TO_CORNER(t, 3)
        t->rot[1] = func_00346C50(WORK(t)->normal, zero);
        t->pos[1] = WORK(t)->ceiling - 74.0f;
        func_00698350(t);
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
    if (func_005494C0(was, to, hit, n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        how = 2;
        TO_CORNER(t, 0)
    } else if (func_005494C0(to, toIn, hit, n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        how = 1;
    } else if (func_005494C0(toIn, wasIn, hit, n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        how = 3;
        TO_CORNER(t, 1)
    } else {    /* (nothing there: back) */
        *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
        func_006050D0(t);
        func_00697930(t, 1, 0);
        return;
    }
    if (how == 1) {
        func_00340560(WORK(t)->at, hit, step);
        *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
        TURNED(t)
        return;
    }
    if (how == 2) {
        t->rot[1] = func_00346C50(n, zero);
        t->pos[0] = hit[0] + n[0] * 74.0f;
        t->pos[1] = hit[1] + n[1] * 74.0f;
        t->pos[2] = hit[2] + n[2] * 74.0f;
    } else {
        t->rot[1] = func_00346C50(zero, n);
        t->pos[0] = hit[0] - (toIn[0] - to[0]) - n[0] * 74.0f;
        t->pos[1] = hit[1] - (toIn[1] - to[1]) - n[1] * 74.0f;
        t->pos[2] = hit[2] - (toIn[2] - to[2]) - n[2] * 74.0f;
    }
    func_00698350(t);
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

/* Something in its way: it turns from that. */
#ifdef NON_MATCHING   /* first draft */
void func_00698E70(Thing *t) {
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
        return;
    }
    r = 2.0f * (74.0f * t->scale[2]);
    func_003405D0(r / len, to, t->unkC0);
    func_003404F0(to, to, t->pos);
    fromIn[0] = t->pos[0] - WORK(t)->normal[0] * 20.0f;
    fromIn[1] = t->pos[1];
    fromIn[2] = t->pos[2] - WORK(t)->normal[2] * 20.0f;
    toIn[0] = to[0] - WORK(t)->normal[0] * 20.0f;
    toIn[1] = to[1];
    toIn[2] = to[2] - WORK(t)->normal[2] * 20.0f;
    if (D_00239CD0 + to[1] < WORK(t)->floor) {
        there = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] -= r;
    } else if (!(to[1] <= WORK(t)->ceiling)) {
        there = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] += r;
    } else if (func_005494C0(t->pos, to, hit, n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        func_003405D0(-r, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    } else if (func_005494C0(toIn, fromIn, hit, n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
        func_003405D0(r, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    }
    if (there != 0) {
        t->rot[1] += func_006034E0((s16)(func_00699350(t, to) - t->rot[1]), t->unkBDC);
    }
}
#endif

/* The nearest wall: which way it is from here, its normal and where. */
#ifdef NON_MATCHING   /* first draft */
s16 func_00699120(Thing *t, f32 *normal, f32 *at) {
    Probes to = D_006FC250;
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
        if (func_005494C0(t->pos, to.v[i], hit[i], n, WALLS, 0, &kind) != 0 && HOLDS(kind)) {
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

/* The heading to a place, as it lies on what it is on. */
#ifdef NON_MATCHING   /* first draft */
s16 func_00699350(Thing *t, const f32 *at) {
    Vec3 up = D_006FC280;
    Vec3 down = D_006FC290;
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

/* An attack is over: on, or back to the nest. */
void func_00699540(Thing *t) {
    if (t->unk4 == 1) {
        func_00697930(t, 1, 14);
    } else {
        func_00697930(t, 1, 4);
    }
}

/* Turns by d, 0xCCD a frame at most. */
void func_00699580(Thing *t, s16 d) {
    if (d >= 0x38F || d <= -0x38F) {
        t->rot[1] += func_006034E0(d, 0xCCD);
    }
}

/* Turns to who it is after, or the nest. */
void func_006995E0(Thing *t) {
    s16 d;

    if (t->unk4 == 1) {
        d = func_00346C50(t->pos, NEST) - t->rot[1];
    } else {
        d = t->unkBD8;
    }
    func_00699580(t, d);
}

/* Rushes on, up and down. */
#ifdef NON_MATCHING   /* first draft */
void func_00699650(Thing *t) {
    Vec3 v;

    WORK(t)->step[1] += t->unkD0;
    if (--WORK(t)->beat <= 0) {
        WORK(t)->beat = 12;
        t->unkD0 = -t->unkD0;
    }
    WORK(t)->step[2] += t->unkD4;
    if (!(WORK(t)->step[2] < 40.0f)) {
        WORK(t)->step[2] = 40.0f;
    }
    v = *(Vec3 *)WORK(t)->step;
    func_00191590(&v.x, RAD(t->unk9A));
    vec_add(t->pos, (f32 *)&v);
    if (!NO_FLOOR(t)) {
        if (t->pos[1] < WORK(t)->floor) {
            t->pos[1] = WORK(t)->floor;
        }
    }
}
#endif

/* Flies on, its way (unk9A) turning to `to` (by d) unless it is near. */
void func_00699780(Thing *t, s16 d, const f32 *to) {
    f32 dx = to[0] - t->pos[0];
    f32 dz = to[2] - t->pos[2];
    f32 dist = func_00341860(dx * dx + dz * dz);
    f32 near = t->unkBAC[0] * 10;
    Vec3 v;

    if (near < 50.0f) {
        near = 50.0f;
    }
    if (!(dist < near)) {
        if (d >= 0x38F || d <= -0x38F) {
            t->unk9A += func_006034E0(d, 0x3D7);
        }
    }
    v = D_006FC1F8;
    DRIFTS(t, v, t->unk9A)
}

/* Hovers: up and down (on 0: starts to). */
#ifdef NON_MATCHING   /* first draft */
void func_006998C0(Thing *t, s8 on, s8 which) {
    if (on == 0) {
        WORK(t)->bob = 0.0f;
        WORK(t)->bobStep = D_0023B088[which];
        WORK(t)->bobTime = D_0023B080[which] / 2;
    } else {
        WORK(t)->bob += WORK(t)->bobStep;
        t->pos[1] += WORK(t)->bob;
        if (!NO_FLOOR(t)) {
            if (t->pos[1] < WORK(t)->floor) {
                t->pos[1] = WORK(t)->floor;
            }
        }
        if (--WORK(t)->bobTime <= 0) {
            WORK(t)->bobTime = D_0023B080[which];
            WORK(t)->bobStep = -WORK(t)->bobStep;
        }
    }
}
#endif

#include "thanatos.h"

/* GAME.BIN: enemy kind 0x2B once Thanatos has lost an arm (its set's `def`; thanatos.c is the first form). Now he can
   be killed. Besides walking (6, 0), running (6, 1) and the claw (2, 0 and 1) he hammers the ground (2, 2) and leaps
   out of sight, to come down on them (2, 3); on the roof (unk4) also several times in a row (2, 4), each time he has
   lost another 1000. */

/* A route point (navnodes.c). */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1[3];
    f32 pos[3];         /* 0x04 */
    u8 unk10[0x30];
} Point;                /* 0x40 */

extern ThanatosFn D_00709210[]; /* the states, by action */
extern ThanatosFn D_00709230[]; /* 1: about, by step */
extern ThanatosFn D_00709240[]; /* 5: stands */
extern ThanatosFn D_00709250[]; /* 2: strikes */
extern ThanatosFn D_00709270[]; /* 3: hit */
extern ThanatosFn D_0023B3A0[]; /* 6: after them */
extern u16 D_00709280[];        /* what it is hit on as it hammers: how large, and back by how much a frame */
extern s8 D_00709290[];         /* the points of the roof it comes down on, in turn (-1: on them) */
extern u8 D_007092A0[][5];      /* the layers a motion leaves alone */
extern u8 D_007092B0[][4];      /* what it does next (16 of each): with nobody there, */
extern u8 D_007092F0[][2][16][4]; /* with someone (by unk4; within three metres, further), */
extern u8 D_007093F0[][2][16][4]; /* near them (within 1.2 metres, further): 0xFF goes on */
extern s16 D_007094F0[];        /* how long it runs before it strikes */
extern void *D_00707D70[];
extern void *D_0023B318[];
extern u8 D_0023B3A8[][2];      /* the parts a shot turns */
extern u8 D_0023B3B0[][2];      /* the ground shakes: how much, how long */
extern u8 D_0023B3B8[];         /* how many leaps in a row */
extern u8 D_0023B3C0[];         /* the motion by the side it is hit from, */
extern u8 D_0023B3C8[];         /* as it turns */
extern s16 D_0023B3D0[];
extern s16 D_0023B3D8[];
extern s16 D_0023B3E0[];        /* how far a hit part turns: up, aside, and for how long */
extern u8 D_0023C010;           /* it moved */
extern u8 D_0023C014;           /* it goes the way of unk96, not as it faces */
extern f32 D_0023C018;          /* a distance */
extern f32 D_0023C01C;
extern f32 D_0023C020;
extern DrawObjFull *D_0023C024; /* who hit it */
extern DrawObjFull *D_0023C028; /* its target */
extern u8 D_0023C02C;
extern s8 D_0023C030; 
extern s16 D_0023C034;          /* (a loop's counter) */
extern Point D_00394F20[];

s32 func_0055B6D0(Thing *t, void *anims, s32 motion, u16 layer, f32 start, f32 blend);
void func_005AF710(Thing *t);

void func_006D0030(Thing *t);
s32 func_006D0840(Thing *t);
void func_006D1FC0(Thing *t);
u32 func_006D2B30(Thing *t);
s32 func_006D2C20(Thing *t);
void func_006D34D0(Thing *t);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3800(Thing *t);
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start);
void func_006D3980(Thing *t);
void func_006D3A80(Thing *t);
void func_006D3B60(Thing *t);
s32 func_006D3DD0(Thing *t);
s32 func_006D3F80(Thing *t);
s8 func_006D4040(Thing *t, s8 who);
s32 func_006D4070(Thing *t);
void func_006D4330(Thing *t);
s32 func_006D4380(Thing *t);
s32 func_006D4410(Thing *t);
void func_006D4480(Thing *t);

#define OWN_WAY     D_0023C014
#define DISTANCE    D_0023C018
#define HITTER      D_0023C024
#define TARGET      D_0023C028
#define K           D_0023C034
#define IS(t, i)    PLAYS(t, D_00709500, i)
#define MOTION(t, m, start, blend) func_006D36F0(t, m, 0, start, blend);

#define FAR(t) \
    D_0023C020 = (t)->unkC44[0] - (t)->pos[0]; \
    D_0023C01C = (t)->unkC44[2] - (t)->pos[2]; \
    DISTANCE = func_00341860(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);

#define TURNS_BY(t, quick, slow, n) \
    if ((t)->padC83 != 0) { \
        (t)->rot[1] += func_00605690(t, (t)->unkC44, quick, 0xE38, 0); \
    } else { \
        (t)->rot[1] += func_00605690(t, (t)->unkC44, slow, 0x6AA4, n); \
    }
#define TURNS(t, quick, slow) TURNS_BY(t, quick, slow, (t)->unkC84)

#define TIRES(t) \
    if (--(t)->unkE <= 0) { \
        func_006D3980(t); \
    }

/* To the next route point. */
#define NEXT_POINT(t) \
    (t)->unkC9B = func_00602480((t)->unkC44, (t)->pos, (t)->unkC9A, 0, (t)->unkB9D, (t)->rot[1]);

/* The leap: up, and out of sight. */
#define WEAPON(t)   FIELD(t, u8, 0x13D)
#define WHERE(t)    FIELD(t, u8, 0x13E)
#define LEAPS(t) JUMPS(t, 15.0f, 150.0f, 0.0f, -5.0f, 0.0f)

/* Each frame. */
void func_006CFD10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006CFD10(Thing *t) {
    TARGET = t->target;
    if (t->pos[0] == t->prevPos[0] && t->pos[2] == t->prevPos[2]) {
        D_0023C010 = 0;
    } else {
        D_0023C010 = 1;
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    t->unk32 = 0;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    OWN_WAY = 0;
    ROOT(t)[2] = 0.0f;
    ROOT(t)[1] = 0.0f;
    ROOT(t)[0] = 0.0f;
    if ((s8)t->unkC80 == 0) {
        SPHERE(t, 1)
    }
    TARGET = t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, TARGET->kind);
    }
    if (t->act[0] != 3 && t->act[0] != 4) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    }
    if (t->act[0] != 0 && t->act[0] != 4 && t->unk13F != 0) {
        func_006D4070(t);
    }
    func_0060EB00(t);
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    D_00709210[t->act[0]](t);
    if (t->unk4 != 0) {
        func_005AF710(t);
    }
    if (t->unkC82 == 0) {
        if (OWN_WAY != 0) {
            func_0060DD80(t);
        } else {
            func_0062CA30(t);
        }
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (WORK(t)->calm > 0) {
        WORK(t)->calm--;
    } else {
        WORK(t)->calm = 0;
    }
    if (--WORK(t)->breath <= 0) {
        WORK(t)->breath = 30;
        func_001B79B0(t, 6, 0);
    }
    if (WORK(t)->apart != 0) {
        if (--WORK(t)->apart <= 0) {
            WORK(t)->apart = 0;
        }
    }
    func_006BE9F0(t, 1);
    func_006BEDC0(t);
    func_006031B0(t);
    func_006D4480(t);
    func_006D0030(t);
    func_006D34D0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_006DE5B0(Thing *arg0);

void func_006CFD10(Thing *t) {
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s32 var_v0;

    u8 *temp_v0;

    t->padC2D_ = 1;
    D_0023C028 = (DrawObjFull *) t->target;
    if (t->pos[0] == t->prevPos[0]) {
        if (t->pos[2] == t->prevPos[2]) {
            D_0023C010 = 0;
        } else {
            goto block_4;
        }
    } else {
block_4:
        D_0023C010 = 1;
    }
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x10;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    t->unk32 = 0;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    D_0023C014 = 0;
    FIELD(t, s32, 0x4EC) = 0;
    FIELD(t, s32, 0x4E8) = 0;
    FIELD(t, s32, 0x4E4) = 0;
    if ((s8)t->unkC80 == 0) {
        temp_v0 = FIELD(*D_006F4D2C, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        t->unk1AC.v[0] = t->unkC70.v[0];
        t->unk1AC.v[1] = t->unkC70.v[1];
        t->unk1AC.v[2] = t->unkC70.v[2];
        t->unk1AC.v[3] = t->unkC70.v[3];
        t->unk1BC.v[0] = t->unk1AC.v[0];
        t->unk1BC.v[1] = t->unk1AC.v[1];
        t->unk1BC.v[2] = t->unk1AC.v[2];
        t->unk1BC.v[3] = t->unk1AC.v[3];
    }
    D_0023C028 = (DrawObjFull *) t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, (s8)D_0023C028->kind);
    }
    if ((t->act[0] != 3) && (t->act[0] != 4)) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    }
    if (t->act[0] != 0) {
        if ((t->act[0] != 4) && (t->unk13F != 0)) {
            F2_func_006DE5B0(t);
        }
    }
    func_0060EB00(t);
    if (t->hp <= 0) {
        var_v0 = t->unkC94 | 0x201;
    } else {
        var_v0 = t->unkC94 & ~0x201;
    }
    t->unkC94 = var_v0;
    ((s16 (*)(Thing *)) D_00709210[t->act[0]])(t);
    if (t->unk4 != 0) {
        func_005AF710(t);
    }
    if (t->unkC82 == 0) {
        if (D_0023C014 != 0) {
            func_0060DD80(t);
        } else {
            func_0062CA30(t);
        }
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (FIELD(t, s16, 0xD60) > 0) {
        FIELD(t, s8, 0xD81) = 1;
        FIELD(t, s16, 0xD60) -= 1;
    } else {
        FIELD(t, s8, 0xD81) = 0;
        FIELD(t, s16, 0xD60) = 0;
    }
    temp_v0_3 = FIELD(t, s16, 0xD62) - 1;
    FIELD(t, s16, 0xD62) = temp_v0_3;
    if (((s16)(temp_v0_3)) <= 0) {
        FIELD(t, s16, 0xD62) = 0x1E;
        func_001B79B0(t, 6, 0);
    }
    temp_v0_4 = FIELD(t, s16, 0xD68);
    if (temp_v0_4 != 0) {
        temp_v0_5 = temp_v0_4 - 1;
        FIELD(t, s16, 0xD68) = temp_v0_5;
        if (((s16)(temp_v0_5)) <= 0) {
            FIELD(t, s16, 0xD68) = 0;
        }
    }
    func_006BE9F0(t, 1);
    func_006BEDC0(t);
    func_006031B0(t);
    func_006D4480(t);
    func_006D0030(t);
    t->unkBAC[8] = (u8)t->unkC36;
    func_00576690(t, (s32)t->unkC36);
}
#endif
#endif

/* The ground shakes, less and less. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D0030(Thing *t) {
    switch (WORK(t)->quake) {
    case 0:
        WORK(t)->quakeTime = 0;
        break;
    case 1:
    case 2:
    case 3:
        if (--WORK(t)->quakeTime <= 0) {
            WORK(t)->quakeTime = D_0023B3B0[WORK(t)->quake][1];
            WORK(t)->quakeTime = WORK(t)->quakeTime / SKIP;
            func_0058EC30((u32)D_0023B3B0[WORK(t)->quake][0], 0, 0, WORK(t)->quakeTime);
            WORK(t)->quake++;
        }
        break;
    case 4:
        WORK(t)->quake = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0023B3B1[];

void func_006D0030(Thing *t) {
    f32 var_f12;
    s8 temp_v1;
    u8 temp_v0;

    switch (FIELD(t, u8, 0xD89)) {
    case 0:
        FIELD(t, s8, 0xD8A) = 0;
        break;
    case 1:
    case 2:
    case 3:
        temp_v1 = FIELD(t, s8, 0xD8A) - 1;
        FIELD(t, s8, 0xD8A) = temp_v1;
        if (((s8)(temp_v1)) <= 0) {
            FIELD(t, s8, 0xD8A) = (s8)FIELD((D_0023B3B1 + (FIELD(t, u8, 0xD89) * 2)), u8, 0);
            FIELD(t, s8, 0xD8A) = (s8)((s8)FIELD(t, s8, 0xD8A) / (s32)D_0023BF7C);
            temp_v0 = *D_0023B3B0[FIELD(t, u8, 0xD89)];
            if ((s32)temp_v0 >= 0) {
                var_f12 = (f32)temp_v0;
            } else {
                var_f12 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
            }
            func_0058EC30(var_f12, 0, 0, (s16)FIELD(t, s8, 0xD8A));
            FIELD(t, u8, 0xD89) += 1;
        }
        break;
    case 4:
        FIELD(t, u8, 0xD89) = 0;
        break;
    }
}
#endif
#endif

/* 0: starts. */
void func_006D0150(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D0150(Thing *t) {
    TARGET = &D_00476DD0[func_0060DFA0(t) & 0xFF];
    t->target = TARGET;
    t->unkC26 = TARGET->kind;
    WORK(t)->unk6D = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 0;
    t->unkC94 |= 0x201;
    MOTION(t, 0, 0.0f, 0.0f)
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    WORK(t)->unk7E = 0;
    WORK(t)->unk8F = 0;
    WORK(t)->breath = 1;
    WORK(t)->apart = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->maxHp = t->hp;
    WORK(t)->rage = t->hp - 1000;
    for (K = 0; K < t->anims->per; K++) {
        t->layers[K].unk10[0xB] = 0;
    }
    WORK(t)->unk59 = 8;
    WORK(t)->unk6B = 12;
    t->unk1A8 = D_00707D70[1];
    t->unk1D8 = D_0023B318[1];
    SPHERE(t, 1)
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 16;
    t->unk552 = 22;
    t->unkC84 = 1;
    WORK(t)->calm = 0;
    WORK(t)->parts[0].state = 0;
    WORK(t)->parts[1].state = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    func_006D3980(t);
}
#endif

/* ---- 1: about ---- */

void func_006D0360(Thing *t) {
    func_00576A70(t, 0);
    D_00709230[t->act[1]](t);
}

/* 0: walks from point to point. */
void func_006D03B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D03B0(Thing *t) {
    f32 start;

    HURT(t) |= 1;
    if (WORK(t)->sure == 0 && func_00604000(t, 0xFA) != 0) {
        func_006D3B60(t);
        if (t->act[0] == 1 && t->act[1] == 0) {
            start = func_006D2B30(t);
            if (start != 0.0f) {
                t->act[1] = 1;
                HURT(t) = 0;
                func_0055C520(t);
                MOTION(t, 4, start, 10.0f)
                return;
            }
        }
        func_0055C030(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        NEXT_POINT(t)
        if (t->unkC9B == 0xFF) {
            func_006D3980(t);
            return;
        }
        if (!IS(t, 3)) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            ACT4(t, 1, 2, 0xFF, 0)
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        WAITS(t, D_0023B3D8)
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if (!IS(t, 3)) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        t->unkC = 60 / SKIP;
        break;
    case 1:
        if (func_006D0840(t) != 0) {
            func_0055C030(t, 1.0f);
            return;
        }
        FAR(t)
        if (--t->unkC <= 0) {
            t->unkC = 0;
            if (DISTANCE <= 100.0f) {
                t->unkC9A = t->unkC9B;
                if (func_006D0840(t) != 0) {
                    return;
                }
                NEXT_POINT(t)
                if (t->unkC9B == 0xFF) {
                    func_006D3980(t);
                    return;
                }
                t->unkC36 = 0x44;
                if (func_006055F0(t, t->unkC44, 0x71C) == 0) {
                    return;
                }
                t->act[2] = 1;
                WAITS(t, D_0023B3D8)
            }
        }
        TURNS(t, t->unkBDA, t->unkBDA)
        func_0055C030(t, 1.0f);
        break;
    }
    TIRES(t)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00709516;

void func_006D03B0(Thing *t) {
    f32 temp_f0;
    f32 var_f20;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;
    s32 temp_v0;

    u8 temp_a1_2;

    t->parts[0x21] |= 1;
    if ((t->act[2] != 0xFF) && (t->act[2] != 0) && (FIELD(t, u8, 0xD81) == 0) && (func_00604000(t, 0xFA) != 0)) {
        func_006D3B60(t);
        if (t->act[0] == 1) {
            if (t->act[1] == 0) {
                temp_v0 = func_006D2B30(t);
                if (temp_v0 >= 0) {
                    var_f20 = (f32)temp_v0;
                } else {
                    var_f20 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
                }
                if (var_f20 != 0.0f) {
                    t->act[1] = 1;
                    t->parts[0x21] = 0;
                    func_0055C520(t);
                    func_006D36F0(t, 4, 0, var_f20, 10.0f);
                    return;
                }
                func_0055C030(t, 1.0f);
                return;
            }
            func_0055C030(t, 1.0f);
            return;
        }
        func_0055C030(t, 1.0f);
        return;
    }
    temp_a1_2 = t->act[2];
    switch (temp_a1_2) {
    case 0xFF:
        FIELD(t, u8, 0xD81) = 1;
        FIELD(t, s16, 0xD70) = (s16)(0x1E / (s32)D_0023BF7C);
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        if (t->unkC9B == 0xFF) {
            func_006D3980(t);
            return;
        }
        if (D_00709516 != (u16)t->layers[0].frame) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
        } else {
            t->act[2] = 1;
        }
        t->act[3] = 0;
        t->unkE = D_0023B3D8[func_001ADEF0(1) & 0xFFFF & 3];
        t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
        t->unkC36 = 0x3B;
        break;
    case 0:
        t->act[2] = temp_a1_2 + 1;
        FIELD(t, u8, 0xD81) = 1;
        FIELD(t, s16, 0xD70) = (s16)(0x1E / (s32)D_0023BF7C);
        t->unkE += (s16)((0x78 / (s32)D_0023BF7C));
        if (D_00709516 != (u16)t->layers[0].frame) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(t, 1.0f);
        }
        t->unkC = (s16)(0x3C / (s32)D_0023BF7C);
    default:
        temp_v1 = t->unkE - 1;
        t->unkE = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            func_006D3980(t);
        }
        temp_v1_2 = FIELD(t, s16, 0xD70) - 1;
        FIELD(t, s16, 0xD70) = temp_v1_2;
        if (((s16)(temp_v1_2)) <= 0) {
            FIELD(t, u8, 0xD81) = 0;
            return;
        }
        FIELD(t, u8, 0xD81) = 1;
        break;
    case 1:
        if (func_006D0840(t) != 0) {
            func_0055C030(t, 1.0f);
            return;
        }
        D_0023C020 = t->unkC44[0] - t->pos[0];
        temp_f0 = t->unkC44[2] - t->pos[2];
        D_0023C01C = temp_f0;
        D_0023C018 = func_00341860((D_0023C020 * D_0023C020) + (temp_f0 * temp_f0));
        t->unkC--;
        if ((((s16)(t->unkC)) <= 0) && (t->unkC = 0, (D_0023C018 <= 100.0f))) {
            t->unkC9A = (s8)t->unkC9B;
            if (func_006D0840(t) == 0) {
                t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
                if (t->unkC9B == 0xFF) {
                    func_006D3980(t);
                    return;
                }
                t->unkC36 = 0x44;
                if (func_006055F0(t, t->unkC44, 0x71C) != 0) {
                    t->act[2] = 1;
                    t->unkE = D_0023B3D8[func_001ADEF0(1) & 0xFFFF & 3];
                    t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
                    if ((s8)t->padC83 != 0) {
                        var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0xE38, 0);
                    } else {
                        var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0x6AA4, t->unkC84);
                    }
                    t->rot[1] = var_v0;
                    func_0055C030(t, 1.0f);
                    temp_v1 = t->unkE - 1;
                    t->unkE = temp_v1;
                    if (((s16)(temp_v1)) <= 0) {
                        func_006D3980(t);
                    }
                    temp_v1_2 = FIELD(t, s16, 0xD70) - 1;
                    FIELD(t, s16, 0xD70) = temp_v1_2;
                    if (((s16)(temp_v1_2)) <= 0) {
                        FIELD(t, u8, 0xD81) = 0;
                        return;
                    }
                    FIELD(t, u8, 0xD81) = 1;
                    return;
                }
            }
        } else {
            if ((s8)t->padC83 != 0) {
                var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0xE38, 0);
            } else {
                var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0x6AA4, t->unkC84);
            }
            t->rot[1] = var_v0;
            func_0055C030(t, 1.0f);
            temp_v1 = t->unkE - 1;
            t->unkE = temp_v1;
            if (((s16)(temp_v1)) <= 0) {
                func_006D3980(t);
            }
            temp_v1_2 = FIELD(t, s16, 0xD70) - 1;
            FIELD(t, s16, 0xD70) = temp_v1_2;
            if (((s16)(temp_v1_2)) <= 0) {
                FIELD(t, u8, 0xD81) = 0;
                return;
            }
            FIELD(t, u8, 0xD81) = 1;
        }
        break;
    }
}
#endif
#endif

#define TO_LEAP(t) ACT4(t, 2, 3, 0xFF, 0)

/* Now and then, rather with nobody noticed, it leaps at someone (func_00604690) on another floor or anywhere. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006D0840(Thing *t) {
    s16 i;
    s16 seen;
    s16 k;
    s8 who;
    f32 y;

    if ((func_0060EF30(t) & 0xFF) == 0) {
        return 0;
    }
    if (WORK(t)->apart != 0) {
        return 0;
    }
    if ((rnd() & 0xF) < 8) {
        if (func_00604690(t, (s16)TARGET->kind == 1) != 0) {
            y = TARGET->unk38[1] - t->pos[1];
            if (!(y <= 100.0f) || y < -100.0f) {
                TO_LEAP(t)
                return 1;
            }
        }
    }
    seen = 0;
    for (i = 0; i < 4; i++) {
        if (t->unkBF8[i] != 0) {
            seen = 7;
        }
    }
    if ((rnd() & 0xF) < 8 - seen) {
        who = 0;
        for (k = 0; k < 4; k++) {
            who = func_00604690(t, t->unkBB6[k]);
            if (who != -1 && who == 1) {
                break;
            }
        }
        if (who == 1) {
            t->unkC26 = t->unkBB6[k];
            TARGET = &D_00476DD0[t->unkBB6[k]];
            t->target = TARGET;
            TO_LEAP(t)
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_006DE5A0(Thing *arg0);

s32 func_006D0840(Thing *t) {
    DrawObjFull *temp_a2;
    f32 temp_f1;
    s64 temp_s1;
    s64 var_a0;
    s64 var_s0;
    s64 var_s0_2;
    s64 var_s2;

    s64 var_v1;

    if (!(F2_func_006DE5A0(t) & 0xFF)) {
        return 0;
    }
    if (FIELD(t, s16, 0xD68) != 0) {
        return 0;
    }
    var_a0 = 0;
    if ((func_001ADEF0(1) & 0xFFFF & 0xF) < 8) {
        if (func_00604690(t, ((s16)(D_0023C028->kind)) == 1) != 0) {
            temp_f1 = D_0023C028->unk38[1] - t->pos[1];
            if (temp_f1 <= 100.0f) {
                if (temp_f1 < -100.0f) {
                    t->act[0] = 2;
                    t->act[1] = 3;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                    return 1;
                }
                var_a0 = 0;
                goto block_11;
            }
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
        var_a0 = 0;
        goto block_11;
    }
block_11:
    var_s0 = 0;
    do {
        if (t->unkBF8[(s16)(var_a0)] != 0) {
            var_s0 = 7;
        }
        var_a0 = (s16)((var_a0 + 1));
    } while (var_a0 < 4);
    if ((func_001ADEF0(1) & 0xFFFF & 0xF) < (8 - ((s16)(var_s0)))) {
        var_s0_2 = 0;
loop_20:
        temp_s1 = (s16)(var_s0_2);
        if (temp_s1 >= 4) {
            var_v1 = (s64)var_s2 << 0x38;
        } else {
            var_s2 = (s8)(func_00604690(t, (s16)t->unkBB6[temp_s1]));
            if ((var_s2 == -1) || (var_v1 = (s64)var_s2 << 0x38, (var_s2 != 1))) {
                var_s0_2 = (s16)((var_s0_2 + 1));
                goto loop_20;
            }
        }
        if ((var_v1 >> 0x38) == 1) {
            t->unkC26 = t->unkBB6[temp_s1];
            temp_a2 = &D_00476DD0[t->unkBB6[temp_s1]];
            D_0023C028 = temp_a2;
            t->target = temp_a2;
            t->act[0] = 2;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif
#endif

/* 2: turns to where it goes. */
void func_006D0A80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D0A80(Thing *t) {
    s32 a;
    s32 d;

    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        t->act[2] = 1;
        a = (u16)t->rot[1];
        d = func_00346C50(t->pos, t->unkC44) & 0xFFFF;
        if ((u32)d < (u32)a) {
            d += 0x10000;
        }
        d -= a;
        if ((u32)d > 0x8000) {
            t->unk9A = -(SKIP * 0xB6);
            MOTION(t, 7, 0.0f, 10.0f)
        } else {
            t->unk9A = SKIP * 0xB6;
            MOTION(t, 8, 0.0f, 10.0f)
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->rot[1] += t->unk9A;
        if (func_006055F0(t, t->unkC44, 0x71C) != 0) {
            ACT4(t, 1, 0, 1, 0)
            if ((u16)t->layers[0].frame != 200) {
                MOTION(t, 3, 0.0f, 10.0f)
            }
        }
        break;
    }
}
#endif

/* 1: turns round. */
void func_006D0C00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D0C00(Thing *t) {
    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        MOTION(t, 10, 0.0f, 10.0f)
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        MOTION(t, 10, 0.0f, 10.0f)
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            t->unkC = 2 / SKIP;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            ACT(t, 5, 0)
            BACK(t)
        }
        break;
    }
}
#endif

/* 3: runs from point to point. */
void func_006D0D40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D0D40(Thing *t) {
    SPHERE(t, 2)
    if (WORK(t)->sure == 0) {
        func_00604000(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        NEXT_POINT(t)
        if (!IS(t, 4)) {
            MOTION(t, 4, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            ACT4(t, 1, 2, 0xFF, 0)
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        WAITS(t, D_0023B3D8)
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].frame != 110) {
            func_0055C520(t);
            MOTION(t, 4, 0.0f, 10.0f)
            HURT(t) = 0;
            func_005A9960(t, 0x70, 1);
        } else {
            func_0055C030(t, 1.0f);
        }
        t->unkC = 90 / SKIP;
        break;
    case 1:
        if (--t->unkC <= 0) {
            t->unkC = 0;
            if (t->unkBD4 <= 100.0f) {
                t->unkC9A = t->unkC9B;
                NEXT_POINT(t)
                if (t->unkC9B == 0xFF) {
                    func_006D3980(t);
                    return;
                }
                t->unkC36 = 0x44;
                if (func_006055F0(t, t->unkC44, 0x71C) == 0) {
                    return;
                }
                t->act[2] = 1;
                WAITS(t, D_0023B3D8)
            }
        }
        TURNS(t, (s16)(t->unkBDA * 2), (s16)(t->unkBDA * 2))
        func_0055C030(t, 1.0f);
        break;
    case 2:
        if (DONE(t)) {
            func_006D3980(t);
        }
        return;
    }
    TIRES(t)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_0070951C;

void func_006D0D40(Thing *t) {
    s16 temp_v1_2;
    s16 var_v0;
    u8 temp_a0;

    u8 *temp_v1;

    temp_v1 = FIELD(*D_006F4D2C, u8 *, 8);
    t->unkC70.v[0] = FIELD(temp_v1, f32, 0);
    t->unkC70.v[1] = FIELD(temp_v1, f32, 4);
    t->unkC70.v[2] = FIELD(temp_v1, f32, 8);
    t->unkC70.v[3] = FIELD(temp_v1, f32, 0xC);
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    if (FIELD(t, u8, 0xD81) == 0) {
        func_00604000(t, 0xFA);
    }
    temp_a0 = t->act[2];
    switch (temp_a0) {
    case 0xFF:
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        if (D_0070951C != (u16)t->layers[0].frame) {
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            t->act[0] = 1;
            t->act[1] = 2;
            t->act[2] = 0xFF;
        } else {
            t->act[2] = 1;
        }
        t->act[3] = 0;
        t->unkE = D_0023B3D8[func_001ADEF0(1) & 0xFFFF & 3];
        t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
        t->unkC36 = 0x3B;
        break;
    case 0:
        t->act[2] = temp_a0 + 1;
        t->unkE += (s16)((0x78 / (s32)D_0023BF7C));
        if ((u16)t->layers[0].frame != 0x6E) {
            func_0055C520(t);
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
            t->parts[0x21] = 0;
            func_005A9960(t, 0x70, 1);
        } else {
            func_0055C030(t, 1.0f);
        }
        t->unkC = (s16)(0x5A / (s32)D_0023BF7C);
    default:
        temp_v1_2 = t->unkE - 1;
        t->unkE = temp_v1_2;
        if (((s16)(temp_v1_2)) <= 0) {
            func_006D3980(t);
        }
        break;
    case 1:
        t->unkC--;
        if ((((s16)(t->unkC)) <= 0) && (t->unkC = 0, (t->unkBD4 <= 100.0f))) {
            t->unkC9A = (s8)t->unkC9B;
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
            if (t->unkC9B == 0xFF) {
                func_006D3980(t);
                return;
            }
            t->unkC36 = 0x44;
            if (func_006055F0(t, t->unkC44, 0x71C) != 0) {
                t->act[2] = 1;
                t->unkE = D_0023B3D8[func_001ADEF0(1) & 0xFFFF & 3];
                t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
                if ((s8)t->padC83 != 0) {
                    var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDA * 2))), 0xE38, 0);
                } else {
                    var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDA * 2))), 0x6AA4, t->unkC84);
                }
                t->rot[1] = var_v0;
                func_0055C030(t, 1.0f);
                temp_v1_2 = t->unkE - 1;
                t->unkE = temp_v1_2;
                if (((s16)(temp_v1_2)) <= 0) {
                    func_006D3980(t);
                }
                return;
            }
        } else {
            if ((s8)t->padC83 != 0) {
                var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDA * 2))), 0xE38, 0);
            } else {
                var_v0 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDA * 2))), 0x6AA4, t->unkC84);
            }
            t->rot[1] = var_v0;
            func_0055C030(t, 1.0f);
            temp_v1_2 = t->unkE - 1;
            t->unkE = temp_v1_2;
            if (((s16)(temp_v1_2)) <= 0) {
                func_006D3980(t);
            }
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            func_006D3980(t);
        }
        break;
    }
}
#endif
#endif

/* ---- 5: stands ---- */

#ifndef VERSION_F2
void func_006D1150(Thing *t) {
    if (func_00604000(t, 0xFA) != 0) {
        func_006D3B60(t);
        return;
    }
    HURT(t) |= 1;
    D_00709240[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006D1150(Thing *t) {
    if ((t->act[2] != 0xFF) && (t->act[2] != 0) && (FIELD(t, u8, 0xD81) == 0) && (func_00604000(t, 0xFA) != 0)) {
        func_006D3B60(t);
        return;
    }
    t->parts[0x21] |= 1;
    ((s16 (*)(Thing *)) D_00709240[t->act[1]])(t);
}
#endif

void func_006D11C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D11C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        MOTION(t, t->act[1], 0.0f, 20.0f)
        t->unkC36 = 0x3D;
        break;
    case 0:
        t->act[2] = 1;
        MOTION(t, t->act[1], 0.0f, 20.0f)
        break;
    case 1:
        D_0023C030 = func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            if (D_0023C030 != 0) {
                func_006D3980(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (DONE(t)) {
            if (func_006D0840(t) == 0) {
                func_006D3980(t);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006D11C0(Thing *t) {
    s16 temp_v1;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        FIELD(t, s8, 0xD81) = 1;
        FIELD(t, s16, 0xD70) = (s16)(0x1E / (s32)D_0023BF7C);
        t->unkC36 = 0x3D;
    default:
        temp_v1 = FIELD(t, s16, 0xD70) - 1;
        FIELD(t, s16, 0xD70) = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            FIELD(t, s8, 0xD81) = 0;
            return;
        }
        FIELD(t, s8, 0xD81) = 1;
        break;
    case 0:
        t->act[2] = 1;
        FIELD(t, s8, 0xD81) = 1;
        FIELD(t, s16, 0xD70) = (s16)(0x1E / (s32)D_0023BF7C);
        func_006D36F0(t, t->act[1], 0, 0.0f, 20.0f);
        temp_v1 = FIELD(t, s16, 0xD70) - 1;
        FIELD(t, s16, 0xD70) = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            FIELD(t, s8, 0xD81) = 0;
            return;
        }
        FIELD(t, s8, 0xD81) = 1;
        break;
    case 1:
        D_0023C030 = func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            if (D_0023C030 != 0) {
                func_006D3980(t);
            } else {
                t->act[2] += 1;
            }
        }
        temp_v1 = FIELD(t, s16, 0xD70) - 1;
        FIELD(t, s16, 0xD70) = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            FIELD(t, s8, 0xD81) = 0;
            return;
        }
        FIELD(t, s8, 0xD81) = 1;
        break;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            if (func_006D0840(t) == 0) {
                func_006D3980(t);
                temp_v1 = FIELD(t, s16, 0xD70) - 1;
                FIELD(t, s16, 0xD70) = temp_v1;
                if (((s16)(temp_v1)) <= 0) {
                    FIELD(t, s8, 0xD81) = 0;
                    return;
                }
                FIELD(t, s8, 0xD81) = 1;
                return;
            }
        } else {
            temp_v1 = FIELD(t, s16, 0xD70) - 1;
            FIELD(t, s16, 0xD70) = temp_v1;
            if (((s16)(temp_v1)) <= 0) {
                FIELD(t, s8, 0xD81) = 0;
                return;
            }
            FIELD(t, s8, 0xD81) = 1;
        }
        break;
    }
}
#endif
#endif

/* ---- 2: strikes ---- */

void func_006D12F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D12F0(Thing *t) {
    D_00709250[t->act[1]](t);
    if (WORK(t)->unk7E != 0) {
        if (--WORK(t)->unk7E > 0) {
            t->unk32 = 0xFF;
        } else {
            WORK(t)->unk7E = 0;
        }
    }
}
#endif

/* In a run it stops first. */
#define STOPS(t) \
    MOTION(t, 5, 0.0f, 5.0f) \
    HURT(t) |= 1;

/* 0 and 1: with the claw, */
void func_006D1360(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (!IS(t, 4)) {
            MOTION(t, t->act[1] != 0 ? 26 : 25, 0.0f, 10.0f)
        } else {
            t->act[2] = 1;
            STOPS(t)
        }
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (!IS(t, 4)) {
            MOTION(t, t->act[1] != 0 ? 26 : 25, 0.0f, 10.0f)
        } else {
            t->act[2] = 1;
            STOPS(t)
        }
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            MOTION(t, t->act[1] != 0 ? 26 : 25, 0.0f, 10.0f)
        }
        break;
    case 2:
        if (func_006055F0(t, TARGET->unk38, 0x1554) != 0) {
            t->act[2] = 2;
            t->unkC = -1;
        }
    case 3:
        if (DONE(t)) {
            func_006D3980(t);
        }
        break;
    }
}
#endif

/* 2: hammers the ground; it can be hit where it is weak meanwhile, */
void func_006D1530(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006D1530(Thing *t) {
    f32 m[16];

    switch (t->act[2]) {
    case 0xFF:
        if (!IS(t, 4)) {
            t->act[2] = 2;
            MOTION(t, 23, 0.0f, 10.0f)
        } else {
            t->act[2] = 1;
            STOPS(t)
        }
        t->unkC36 = 0x3C;
        break;
    case 0:
        if (!IS(t, 4)) {
            t->act[2] = 2;
            MOTION(t, 23, 0.0f, 10.0f)
        } else {
            t->act[2] = 1;
            STOPS(t)
        }
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            MOTION(t, 23, 0.0f, 10.0f)
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 110.0f)) {
            t->act[2]++;
            WORK(t)->quake = 1;
            func_0018F7C0(m);
            BONE(t, 41)->world[3][1] = t->unk170;
            func_005AFD60(0x81, m, BONE(t, 41)->world[3], 0);
            BONE(t, 44)->world[3][1] = t->unk170;
            func_005AFD60(0x81, m, BONE(t, 44)->world[3], 0);
        }
        break;
    case 3:
        if (func_001B6980(0x27) == 0 && DONE(t)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (IS(t, 23) && !(t->layers[0].unk0 < 104.0f)) {
            t->act[3] = 1;
            t->unk1A8 = D_00707D70[2];
            t->unkC80 = 1;
            *(s8 *)&t->padC81 = 1;
            t->unkC70.v[2] = (u32)D_00709280[0];
            FIELD(t, f32, 0xC68) = (u32)D_00709280[1];
        }
        break;
    case 1:
        if (IS(t, 23) && !(t->layers[0].unk0 < 284.0f)) {
            t->act[3]++;
            t->unk1A8 = D_00707D70[1];
        }
        break;
    }
}
#endif

/* The leap's start, and to where it is out of sight, */
#define STARTS_LEAP(t) \
        if (!IS(t, 4)) { \
            (t)->act[2] = 2; \
            if (!IS(t, 17)) { \
                MOTION(t, 17, 0.0f, 10.0f) \
            } \
            LEAPS(t) \
        } else { \
            (t)->act[2] = 1; \
            STOPS(t) \
            return; \
        } \
        break; \
    case 1: \
        if (DONE(t)) { \
            (t)->act[2]++; \
            MOTION(t, 17, 0.0f, 10.0f) \
            LEAPS(t) \
        } \
        return; \
    case 2: \
        func_0055C030(t, 1.0f); \
        if (!((t)->layers[0].unk0 < 36.0f)) { \
            (t)->act[2]++; \
            (t)->unk32 = 0xFF; \
            (t)->shadow = 0; \
        } \
        break; \
    case 3: \
        UNSEEN(t) \
        func_0055C030(t, 1.0f); \
        FLIES(t) \
        break;
#define UNSEEN(t) \
        (t)->unkBA5 = 1; \
        (t)->unk54A = 1; \
        (t)->unk32 = 0xFF;
/* and up to two seconds later it picks where it comes down. */
#define PICKS_TIME(t) \
    case 0: \
        if (!IS(t, 4) && !IS(t, 5)) { \
            (t)->act[3]++; \
            (t)->unk12 = rnd() & 0x7F; \
            (t)->unk12 += 0x3F; \
            (t)->unk12 &= 0x7F; \
        } \
        break;

/* On to them. */
#define ABOVE_THEM(t) \
    *(Vec3 *)(t)->unkC44 = *(Vec3 *)TARGET->unk38; \
    (t)->pos[0] = (t)->unkC44[0]; \
    (t)->pos[2] = (t)->unkC44[2];
#define FACES(t) \
    func_00346CD0(ang, (t)->pos, TARGET->unk38); \
    (t)->rot[1] = ang[1];

/* 4: leaps three or four times in a row, */
void func_006D1880(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D1880(Thing *t) {
    s16 ang[4];
    f32 ground[16];

    switch (t->act[2]) {
    case 0xFF:
        t->unkE = D_0023B3B8[rnd() & 3];
        WORK(t)->spot = rnd() & 0xF;
        WORK(t)->spot++;
        t->unkC36 = 0x57;
    case 0:
        t->act[3] = 0;
    STARTS_LEAP(t)
    case 4:
        UNSEEN(t)
        t->act[2]++;
        FAR(t)
        t->unkC = (s32)(DISTANCE / 1000.0f);
        t->unkC = t->unkC / SKIP;
        break;
    case 5:
        UNSEEN(t)
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            t->shadow = 1;
            func_00578E40((s32)t->layers[0].unk0, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 99;
                func_006D1FC0(t);
                FACES(t)
            }
        }
        break;
    case 6:
        UNSEEN(t)
        RISES(t)
        if (t->pos[1] < t->unk170) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->act[2] = 8;
            } else {
                t->act[2]++;
            }
            t->pos[1] = t->unk170;
            MOTION(t, 18, 0.0f, 10.0f)
            func_0055C4B0(t);
            func_0018F7C0(ground);
            func_005AFD60(0x81, ground, t->pos, 0);
            WORK(t)->quake = 1;
        }
        break;
    case 7:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 30.0f)) {
            t->act[2] = 2;
            t->act[3] = 0;
            LEAPS(t)
            MOTION(t, 17, 20.0f, 16.0f)
        }
        break;
    case 8:
        if (DONE(t)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    PICKS_TIME(t)
    case 1:
        t->unk12--;
        if (t->unk12 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            func_006D1FC0(t);
            FACES(t)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00709522;
extern s16 D_0070956A;
void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3);

void func_006D1880(Thing *t) {
    u8 frame[0x90];
    f32 temp_f0;
    u16 temp_a1;

    switch (t->act[2]) {
    case 0xFF:
        t->unkE = (s16)(s8)D_0023B3B8[func_001ADEF0(1) & 0xFFFF & 3];
        FIELD(t, u8, 0xD8B) = (u8)(func_001ADEF0(1) & 0xFFFF & 0xF);
        FIELD(t, u8, 0xD8B) += 1;
        t->unkC36 = 0x57;
    case 0:
        t->act[3] = 0;
        if (D_0070951C != (u16)t->layers[0].frame) {
            t->act[2] = 2;
            if (D_0070956A != (u16)t->layers[0].frame) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            FIELD(frame, f32, 0x70) = 0.0f;
            FIELD(frame, s32, 0x78) = 0x41700000;
            FIELD(frame, s32, 0x74) = 0;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x20));
            func_001913A0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x20));
            t->unkD5C = FIELD((frame + 0x80), s16 *, 0);
            FIELD(t, f32, 0xD78) = (f32)FIELD((frame + 0x80), f32, 4);
            FIELD(t, f32, 0xD7C) = (f32)FIELD((frame + 0x80), f32, 8);
            FIELD(t, f32, 0xD78) = 150.0f;
            t->unkCC = 0.0f;
            t->unkD0 = -5.0f;
            t->unkD4 = 0.0f;
        default:
block_41:
            switch (t->act[3]) {
            case 0:
                temp_a1 = (u16)t->layers[0].frame;
                if ((D_0070951C != temp_a1) && (D_00709522 != temp_a1)) {
                    t->act[3]++;
                    t->unk12 = func_001ADEF0(1) & 0xFFFF & 0x7F;
                    t->unk12 += 0x3F;
                    t->unk12 &= 0x7F;
                    return;
                }
                return;
            case 1:
                t->unk12--;
                if ((((s16)(t->unk12)) <= 0) && (t->act[2] >= 4)) {
                    t->act[3] += 1;
                    func_006D1FC0(t);
                    func_00346CD0((s16 *)(frame + 0x60), t->pos, D_0023C028->unk38);
                    t->rot[1] = FIELD(frame, Rot4, 0x60).v[1];
                }
                break;
            }
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[0x21] |= 1;
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] += 1;
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            FIELD(frame, f32, 0x70) = 0.0f;
            FIELD(frame, s32, 0x78) = 0x41700000;
            FIELD(frame, s32, 0x74) = 0;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x20));
            func_001913A0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x20));
            t->unkD5C = FIELD((frame + 0x80), s16 *, 0);
            FIELD(t, f32, 0xD78) = (f32)FIELD((frame + 0x80), f32, 4);
            FIELD(t, f32, 0xD7C) = (f32)FIELD((frame + 0x80), f32, 8);
            FIELD(t, f32, 0xD78) = 150.0f;
            t->unkCC = 0.0f;
            t->unkD0 = -5.0f;
            t->unkD4 = 0.0f;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 36.0f)) {
            t->act[2] += 1;
            t->unk32 = 0xFF;
            t->shadow = 0;
        }
        goto block_41;
    case 3:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        t->pos[1] += FIELD(t, f32, 0xD78);
        FIELD(t, f32, 0xD78) += t->unkD0;
        t->pos[0] += (*(f32 *)&t->unkD5C);
        t->unkD5C = (s16 *)float_bits(((*(f32 *)&t->unkD5C) + t->unkCC));
        t->pos[2] += FIELD(t, f32, 0xD7C);
        FIELD(t, f32, 0xD7C) += t->unkD4;
        if (FIELD(t, f32, 0xD78) < 0.0f) {
            t->act[2] += 1;
        }
        goto block_41;
    case 4:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->act[2] += 1;
        D_0023C020 = t->unkC44[0] - t->pos[0];
        temp_f0 = t->unkC44[2] - t->pos[2];
        D_0023C01C = temp_f0;
        D_0023C018 = func_00341860((D_0023C020 * D_0023C020) + (temp_f0 * temp_f0));
        t->unkC = (s16)(s32)(D_0023C018 / 1000.0f);
        t->unkC = (s16)((s16)t->unkC / (s32)D_0023BF7C);
        goto block_41;
    case 5:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->unkC--;
        if (((s16)(t->unkC)) <= 0) {
            t->act[2] += 1;
            t->shadow = 1;
            func_00578E40((s32)t->layers[0].unk0, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                func_006D1FC0(t);
                func_00346CD0((s16 *)(frame + 0x68), t->pos, D_0023C028->unk38);
                t->rot[1] = FIELD(frame, Rot4, 0x68).v[1];
            }
        }
        goto block_41;
    case 6:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->pos[1] += FIELD(t, f32, 0xD78);
        FIELD(t, f32, 0xD78) += t->unkD0;
        if (t->pos[1] < t->unk170) {
            t->unkE--;
            if (((s16)(t->unkE)) <= 0) {
                t->act[2] = 8;
            } else {
                t->act[2] += 1;
            }
            t->pos[1] = t->unk170;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            func_0055C4B0(t);
            func_0018F7C0((f32 *)(frame + 0x20));
            F2_func_005B27E0(0x81, (f32 *)(frame + 0x20), t->pos, 0);
            FIELD(t, s8, 0xD89) = 1;
        }
        goto block_41;
    case 7:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 30.0f)) {
            t->act[2] = 2;
            t->act[3] = 0;
            FIELD(frame, s32, 0x78) = 0x41700000;
            FIELD(frame, f32, 0x70) = 0.0f;
            FIELD(frame, s32, 0x74) = 0;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x20));
            func_001913A0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x20));
            t->unkD5C = FIELD((frame + 0x80), s16 *, 0);
            FIELD(t, f32, 0xD78) = (f32)FIELD((frame + 0x80), f32, 4);
            FIELD(t, f32, 0xD7C) = (f32)FIELD((frame + 0x80), f32, 8);
            FIELD(t, f32, 0xD78) = 150.0f;
            t->unkCC = 0.0f;
            t->unkD0 = -5.0f;
            t->unkD4 = 0.0f;
            func_006D36F0(t, 0x11, 0, 20.0f, 16.0f);
        }
        goto block_41;
    case 8:
        if (func_0055C030(t, 1.0f) != 0) {
            func_006D3980(t);
            return;
        }
        goto block_41;
        break;
    }
}
#endif
#endif

/* from point to point (or on them). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D1FC0(Thing *t) {
    s8 n;

    if (WORK(t)->spot == 0) {
        ABOVE_THEM(t)
        return;
    }
    n = D_00709290[(s8)((s8)(WORK(t)->spot - 1) & 0xF)];
    if (n != -1 || D_00394F20[n].used != 0) {
        *(Vec3 *)t->unkC44 = *(Vec3 *)D_00394F20[n].pos;
    } else {
        *(Vec3 *)t->unkC44 = *(Vec3 *)TARGET->unk38;
    }
    t->pos[0] = t->unkC44[0];
    t->pos[2] = t->unkC44[2];
    WORK(t)->spot++;
    if (WORK(t)->spot > 16) {
        WORK(t)->spot = 1;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00394F24[];

void func_006D1FC0(Thing *t) {
    s8 temp_a2;
    u8 temp_v1;

    u8 *temp_v1_2;

    temp_v1 = FIELD(t, u8, 0xD8B);
    if (temp_v1 == 0) {
        t->unkC44[0] = D_0023C028->unk38[0];
        t->unkC44[1] = D_0023C028->unk38[1];
        t->unkC44[2] = D_0023C028->unk38[2];
        t->pos[0] = t->unkC44[0];
        t->pos[2] = t->unkC44[2];
        return;
    }
    temp_a2 = D_00709290[(s8)((((s8)((((s8)(temp_v1)) - 1))) & 0xF))];
    if ((temp_a2 != -1) || (FIELD(((u8 *)D_00394F20 + (temp_a2 << 6)), u8, 0) != 0)) {
        temp_v1_2 = D_00394F24 + (temp_a2 << 6);
        t->unkC44[0] = FIELD(temp_v1_2, f32, 0);
        t->unkC44[1] = FIELD(temp_v1_2, f32, 4);
        t->unkC44[2] = FIELD(temp_v1_2, f32, 8);
        t->pos[0] = t->unkC44[0];
    } else {
        t->unkC44[0] = D_0023C028->unk38[0];
        t->unkC44[1] = D_0023C028->unk38[1];
        t->unkC44[2] = D_0023C028->unk38[2];
        t->pos[0] = t->unkC44[0];
    }
    t->pos[2] = t->unkC44[2];
    FIELD(t, u8, 0xD8B) += 1;
    if ((s32)FIELD(t, u8, 0xD8B) >= 0x11) {
        FIELD(t, u8, 0xD8B) = 1;
    }
}
#endif
#endif

/* ---- 6: after them ---- */

void func_006D20F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D20F0(Thing *t) {
    TARGET = t->target;
    if (t->target == NULL) {
        func_006D3980(t);
        return;
    }
    *(Vec3 *)t->unkC44 = *(Vec3 *)TARGET->unk38;
    D_0023B3A0[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0074DAA0[];

void func_006D20F0(Thing *t) {
    D_0023C028 = (DrawObjFull *) t->target;
    if (t->target == NULL) {
        func_006D3980(t);
        return;
    }
    t->unkC44[0] = D_0023C028->unk38[0];
    t->unkC44[1] = D_0023C028->unk38[1];
    t->unkC44[2] = D_0023C028->unk38[2];
    ((s16 (*)(Thing *)) F2_D_0074DAA0[t->act[1]])(t);
}
#endif
#endif

/* Something between them: by the route points; else straight on. */
#define FINDS_WAY(t) \
    if (func_006D4040(t, TARGET->kind) != 0) { \
        if (WORK(t)->round != 0) { \
            t->unkE--; \
            if (t->unkE <= 0) { \
                t->unkBD4 = 0.0f; \
            } \
        } else { \
            t->unkBD4 = 0.0f; \
        } \
        FAR(t) \
        if (DISTANCE <= 100.0f) { \
            t->unkC9A = t->unkC9B; \
            t->unkC9B = func_00602A20(t->unkC44, TARGET->unk38, t->pos); \
            t->unkE = 600 / SKIP; \
        } \
        WORK(t)->round = 1; \
    } else { \
        WORK(t)->round = 0; \
        t->unkC44[0] = TARGET->unk38[0]; \
        t->unkC44[2] = TARGET->unk38[2]; \
    }

/* 0: walks. */
void func_006D2160(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D2160(Thing *t) {
    f32 start;

    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            t->act[2] = 2;
            MOTION(t, 10, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        if (!IS(t, 3)) {
            MOTION(t, 3, 0.0f, 10.0f)
        }
        break;
    case 1:
        if (WORK(t)->sure == 0) {
            start = func_006D2B30(t);
            if (start != 0.0f) {
                t->act[1] = 1;
                func_0055C520(t);
                MOTION(t, 4, start, 10.0f)
                return;
            }
        }
        func_0055C030(t, 1.0f);
        if (WORK(t)->calm == 0) {
            if (func_006D0840(t) != 0) {
                return;
            }
            if (func_006035C0(t, TARGET, 0x4718, 500.0f, 0) != 0) {
                if (func_006D3DD0(t) != 0) {
                    return;
                }
            }
        }
        break;
    case 2:
        if (DONE(t)) {
            t->act[2]++;
            t->unkC = 4 / SKIP;
            MOTION(t, 3, 0.0f, 10.0f)
        }
        return;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2] = 1;
            BACK(t)
        }
        return;
    }
    FINDS_WAY(t)
    if (t->unkBF8[TARGET->kind] == 0) {
        ACT4(t, 5, 0, 0xFF, 0)
        return;
    }
    TURNS(t, t->unkBDC, t->unkBDA)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006D2160(Thing *t) {
    f32 temp_f0;
    f32 var_f20;
    s16 var_v1;

    s32 temp_v0;

    t->parts[0x21] |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if ((F2_func_006DE5A0(t) != 0) && (func_006055F0(t, t->unkC44, 0xAAA0) == 0)) {
            t->act[2] = 2;
            func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
            func_0055C4B0(t);
            return;
        }
        if (D_00709516 != (u16)t->layers[0].frame) {
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        }
    default:
block_32:
        if (func_006D4040(t, (s8)D_0023C028->kind) != 0) {
            D_0023C020 = t->unkC44[0] - t->pos[0];
            temp_f0 = t->unkC44[2] - t->pos[2];
            D_0023C01C = temp_f0;
            D_0023C018 = func_00341860((D_0023C020 * D_0023C020) + (temp_f0 * temp_f0));
            if (FIELD(t, u8, 0xD84) != 0) {
                t->unkE--;
                if (((s16)(t->unkE)) <= 0) {
                    goto block_36;
                }
            } else {
block_36:
                t->unkBD4 = 0.0f;
            }
            if (D_0023C018 <= 100.0f) {
                t->unkC9A = (s8)t->unkC9B;
                t->unkC9B = func_00602A20(t->unkC44, D_0023C028->unk38, t->pos);
                t->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            FIELD(t, u8, 0xD84) = 1;
        } else {
            FIELD(t, u8, 0xD84) = 0;
            t->unkC44[0] = D_0023C028->unk38[0];
            t->unkC44[2] = D_0023C028->unk38[2];
        }
        if (t->unkBF8[D_0023C028->kind] == 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if ((s8)t->padC83 != 0) {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDC, 0xE38, 0);
        } else {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0x6AA4, t->unkC84);
        }
        t->rot[1] = var_v1;
        break;
    case 1:
        if (FIELD(t, u8, 0xD81) == 0) {
            if (F2_func_006DE5A0(t) != 0) {
                temp_v0 = func_006D2B30(t);
                if (temp_v0 >= 0) {
                    var_f20 = (f32)temp_v0;
                } else {
                    var_f20 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
                }
                if (var_f20 != 0.0f) {
                    t->act[1] = 1;
                    t->act[2] = 0xFF;
                    func_0055C520(t);
                    func_006D36F0(t, 4, 0, var_f20, 10.0f);
                    return;
                }
                func_0055C030(t, 1.0f);
                if (FIELD(t, s16, 0xD60) == 0) {
                    if (func_006D0840(t) == 0) {
                        if ((func_006035C0(t, D_0023C028, 0x4718, 500.0f, 0xD) != 0) && (func_006D3DD0(t) != 0)) {
                            return;
                        }
                        goto block_32;
                    }
                } else {
                    goto block_32;
                }
                break;
            }
            func_0055C030(t, 1.0f);
            if (FIELD(t, s16, 0xD60) == 0) {
                if (func_006D0840(t) == 0) {
                    if ((func_006035C0(t, D_0023C028, 0x4718, 500.0f, 0xD) != 0) && (func_006D3DD0(t) != 0)) {
                        return;
                    }
                    goto block_32;
                }
            } else {
                goto block_32;
            }
            break;
        }
        func_0055C030(t, 1.0f);
        if (FIELD(t, s16, 0xD60) == 0) {
            if (func_006D0840(t) == 0) {
                if ((func_006035C0(t, D_0023C028, 0x4718, 500.0f, 0xD) != 0) && (func_006D3DD0(t) != 0)) {
                    return;
                }
                goto block_32;
            }
        } else {
            goto block_32;
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] += 1;
            t->unkC = (s16)(4 / (s32)D_0023BF7C);
            func_006D36F0(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (((s16)(t->unkC)) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
        }
        break;
    }
}
#endif
#endif

/* 1: runs, four seconds at most (then it leaps). */
void func_006D25A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D25A0(Thing *t) {
    SPHERE(t, 2)
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        t->unkE = 240 / SKIP;
        if (func_006055F0(t, t->unkC44, 0xAAA0) == 0) {
            t->act[2] = 3;
            HURT(t) |= 1;
            MOTION(t, 10, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        if (!IS(t, 4)) {
            func_0055C520(t);
            MOTION(t, 4, 0.0f, 10.0f)
        }
        HURT(t) = 0;
        func_005A9960(t, 0x70, 1);
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            TO_LEAP(t)
            return;
        }
        t->unkC--;
        if (t->unkC <= 0) {
            t->unkC = 0;
            if (func_006D2C20(t) != 0) {
                t->act[2] = 2;
                MOTION(t, 5, 0.0f, 5.0f)
                func_0055C4B0(t);
                HURT(t) |= 1;
                return;
            }
        } else if (t->unkBD4 <= 150.0f) {
            t->act[2] = 2;
            MOTION(t, 5, 0.0f, 5.0f)
            func_0055C4B0(t);
            HURT(t) |= 1;
            return;
        }
        if (t->unkBF8[TARGET->kind] == 0) {
            t->act[2] = 5;
            return;
        }
        break;
    case 2:
        if (DONE(t)) {
            ACT(t, 1, 0)
        }
        return;
    case 3:
        if (DONE(t)) {
            t->act[2]++;
            t->unk12 = 4 / SKIP;
            MOTION(t, 4, 0.0f, 10.0f)
        }
        return;
    case 4:
        func_0055C030(t, 1.0f);
        t->unk12--;
        if (t->unk12 <= 0) {
            t->act[2] = 1;
            BACK(t)
            HURT(t) = 0;
            func_005A9960(t, 0x70, 1);
        }
        return;
    case 5:
        if (DONE(t)) {
            ACT4(t, 5, 0, 0xFF, 0)
        }
        return;
    }
    FINDS_WAY(t)
    TURNS_BY(t, (s16)(t->unkBDC * 4), (s16)(t->unkBDA * 4), 1)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006D25A0(Thing *t) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 var_v1;

    u8 *temp_v1;

    temp_v1 = FIELD(*D_006F4D2C, u8 *, 8);
    t->unkC70.v[0] = FIELD(temp_v1, f32, 0);
    t->unkC70.v[1] = FIELD(temp_v1, f32, 4);
    t->unkC70.v[2] = FIELD(temp_v1, f32, 8);
    t->unkC70.v[3] = FIELD(temp_v1, f32, 0xC);
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        t->unkE = (s16)(0xF0 / (s32)D_0023BF7C);
        if ((F2_func_006DE5A0(t) != 0) && (func_006055F0(t, t->unkC44, 0xAAA0) == 0)) {
            t->act[2] = 3;
            t->parts[0x21] |= 1;
            func_006D36F0(t, 0xA, 0, 0.0f, 10.0f);
            func_0055C4B0(t);
            return;
        }
        if (D_0070951C != (u16)t->layers[0].frame) {
            func_0055C520(t);
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        }
        t->parts[0x21] = 0;
        func_005A9960(t, 0x70, 1);
    default:
block_38:
        if (func_006D4040(t, (s8)D_0023C028->kind) != 0) {
            if (FIELD(t, u8, 0xD84) != 0) {
                t->unkE--;
                if (((s16)(t->unkE)) <= 0) {
                    goto block_42;
                }
            } else {
block_42:
                t->unkBD4 = 0.0f;
            }
            D_0023C020 = t->unkC44[0] - t->pos[0];
            temp_f0 = t->unkC44[2] - t->pos[2];
            D_0023C01C = temp_f0;
            temp_f0_2 = func_00341860((D_0023C020 * D_0023C020) + (temp_f0 * temp_f0));
            D_0023C018 = temp_f0_2;
            if (temp_f0_2 <= 100.0f) {
                t->unkC9A = (s8)t->unkC9B;
                t->unkC9B = func_00602A20(t->unkC44, D_0023C028->unk38, t->pos);
                t->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            FIELD(t, u8, 0xD84) = 1;
        } else {
            FIELD(t, u8, 0xD84) = 0;
            t->unkC44[0] = D_0023C028->unk38[0];
            t->unkC44[2] = D_0023C028->unk38[2];
        }
        if ((s8)t->padC83 != 0) {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDC * 4))), 0xE38, 0);
        } else {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)((s16)((t->unkBDA * 4))), 0x6AA4, 1);
        }
        t->rot[1] = var_v1;
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        if (F2_func_006DE5A0(t) & 0xFF) {
            t->unkE--;
            if (((s16)(t->unkE)) <= 0) {
                t->act[0] = 2;
                t->act[1] = 3;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                return;
            }
            t->unkC--;
            if (((s16)(t->unkC)) <= 0) {
                t->unkC = 0;
                if (func_006D2C20(t) != 0) {
                    t->act[1] = 2;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                    return;
                }
                if (t->unkBF8[D_0023C028->kind] == 0) {
                    t->act[1] = 2;
                    t->act[2] = 0xFF;
                    t->act[3] = 0;
                    return;
                }
                goto block_38;
            }
            if (t->unkBD4 <= 150.0f) {
                t->act[1] = 2;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                return;
            }
            if (t->unkBF8[D_0023C028->kind] == 0) {
                t->act[1] = 2;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                return;
            }
            goto block_38;
        }
        goto block_38;
    case 2:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] += 1;
            t->unk12 = (s16)(4 / (s32)D_0023BF7C);
            func_006D36F0(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        t->unk12--;
        if (((s16)(t->unk12)) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= -0x8000;
            t->parts[0x21] = 0;
            func_005A9960(t, 0x70, 1);
        }
        break;
    case 5:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}
#endif
#endif

/* As func_006C21E0: the frame of the run's motion to go on with. */
#ifdef NON_MATCHING   /* first draft */
u32 func_006D2B30(Thing *t) {
    if (t->unkBD4 <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].frame != 200) {
        return 1;
    }
    switch ((u8)(u32)t->layers[0].unk0) {
    case 0x1A:
        return 0x2A;
    case 0x30:
        return 0x18;
    case 0x3E:
        return 0x1A;
    case 0x6C:
        return 0x28;
    case 0x8C:
        return 0x18;
    }
    return 0;
}
#endif

/* Whether the run ends here: sooner with someone who lies or crawls. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006D2C20(Thing *t) {
    if (((u32)(FIELD(TARGET, u8, GAME(0xB9B, 0xBB2)) - 2) < 2 || WORK(t)->near != 0) && t->unkBD4 <= 200.0f) {
        return 1;
    }
    if (t->unkBD4 <= 150.0f) {
        return 1;
    }
    return 0;
}
#endif

/* 2, 3: leaps, and comes down on them. */
void func_006D2C90(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D2C90(Thing *t) {
    s16 ang[4];
    f32 ground[16];

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x41;
    case 0:
        t->act[3] = 0;
        WORK(t)->apart = 720 / SKIP;
    STARTS_LEAP(t)
    case 4:
        UNSEEN(t)
        t->act[2]++;
        FAR(t)
        t->unkC = (s32)(DISTANCE / 500.0f);
        t->unkC *= 4;
        t->unkC = t->unkC / SKIP;
        break;
    case 5:
        UNSEEN(t)
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            t->shadow = 1;
            func_00578E40((s32)t->layers[0].unk0, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 99;
                ABOVE_THEM(t)
            }
        }
        FACES(t)
        break;
    case 6:
        UNSEEN(t)
        RISES(t)
        if (t->pos[1] < t->unk170) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            MOTION(t, 18, 0.0f, 10.0f)
            func_0055C4B0(t);
            func_0018F7C0(ground);
            func_005AFD60(0x81, ground, t->pos, 0);
            func_0058EC30(2.0f, 0, 0, 30 / SKIP);
        }
        break;
    case 7:
        if (DONE(t)) {
            func_006D3980(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    PICKS_TIME(t)
    case 1:
        t->unk12--;
        if (t->unk12 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            ABOVE_THEM(t)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006D2C90(Thing *t) {
    u8 frame[0x90];
    f32 temp_f0;
    u16 temp_a1_2;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x41;
    case 0:
        t->act[3] = 0;
        FIELD(t, s16, 0xD68) = (s16)(0x2D0 / (s32)D_0023BF7C);
        if (D_0070951C != (u16)t->layers[0].frame) {
            t->act[2] = 2;
            if (D_0070956A != (u16)t->layers[0].frame) {
                func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            }
            FIELD(frame, f32, 0x70) = 0.0f;
            FIELD(frame, s32, 0x78) = 0x41700000;
            FIELD(frame, s32, 0x74) = 0;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x20));
            func_001913A0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x20));
            t->unkD5C = FIELD((frame + 0x80), s16 *, 0);
            FIELD(t, f32, 0xD78) = (f32)FIELD((frame + 0x80), f32, 4);
            FIELD(t, f32, 0xD7C) = (f32)FIELD((frame + 0x80), f32, 8);
            FIELD(t, f32, 0xD78) = 150.0f;
            t->unkCC = 0.0f;
            t->unkD0 = -5.0f;
            t->unkD4 = 0.0f;
        default:
block_34:
            switch (t->act[3]) {
            case 0:
                temp_a1_2 = (u16)t->layers[0].frame;
                if ((D_0070951C != temp_a1_2) && (D_00709522 != temp_a1_2)) {
                    t->act[3]++;
                    t->unk12 = func_001ADEF0(1) & 0xFFFF & 0x7F;
                    t->unk12 += 0x3F;
                    t->unk12 &= 0x7F;
                    return;
                }
                return;
            case 1:
                t->unk12--;
                if ((((s16)(t->unk12)) <= 0) && (t->act[2] >= 4)) {
                    t->act[3] += 1;
                    t->unkC44[0] = D_0023C028->unk38[0];
                    t->unkC44[1] = D_0023C028->unk38[1];
                    t->unkC44[2] = D_0023C028->unk38[2];
                    t->pos[0] = t->unkC44[0];
                    t->pos[2] = t->unkC44[2];
                }
                break;
            }
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[0x21] |= 1;
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] += 1;
            func_006D36F0(t, 0x11, 0, 0.0f, 10.0f);
            FIELD(frame, f32, 0x70) = 0.0f;
            FIELD(frame, s32, 0x78) = 0x41700000;
            FIELD(frame, s32, 0x74) = 0;
            func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x20));
            func_001913A0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x20));
            t->unkD5C = FIELD((frame + 0x80), s16 *, 0);
            FIELD(t, f32, 0xD78) = (f32)FIELD((frame + 0x80), f32, 4);
            FIELD(t, f32, 0xD7C) = (f32)FIELD((frame + 0x80), f32, 8);
            FIELD(t, f32, 0xD78) = 150.0f;
            t->unkCC = 0.0f;
            t->unkD0 = -5.0f;
            t->unkD4 = 0.0f;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 36.0f)) {
            t->act[2] += 1;
            t->unk32 = 0xFF;
            t->shadow = 0;
        }
        goto block_34;
    case 3:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        t->pos[1] += FIELD(t, f32, 0xD78);
        FIELD(t, f32, 0xD78) += t->unkD0;
        t->pos[0] += (*(f32 *)&t->unkD5C);
        t->unkD5C = (s16 *)float_bits(((*(f32 *)&t->unkD5C) + t->unkCC));
        t->pos[2] += FIELD(t, f32, 0xD7C);
        FIELD(t, f32, 0xD7C) += t->unkD4;
        if (FIELD(t, f32, 0xD78) < 0.0f) {
            t->act[2] += 1;
        }
        goto block_34;
    case 4:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->act[2] += 1;
        D_0023C020 = t->unkC44[0] - t->pos[0];
        temp_f0 = t->unkC44[2] - t->pos[2];
        D_0023C01C = temp_f0;
        D_0023C018 = func_00341860((D_0023C020 * D_0023C020) + (temp_f0 * temp_f0));
        t->unkC = (s16)(s32)(D_0023C018 / 500.0f);
        t->unkC *= 4;
        t->unkC = (s16)((s16)t->unkC / (s32)D_0023BF7C);
        goto block_34;
    case 5:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->unkC--;
        if (((s16)(t->unkC)) <= 0) {
            t->act[2] += 1;
            t->shadow = 1;
            func_00578E40((s32)t->layers[0].unk0, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                t->unkC44[0] = D_0023C028->unk38[0];
                t->unkC44[1] = D_0023C028->unk38[1];
                t->unkC44[2] = D_0023C028->unk38[2];
                t->pos[0] = t->unkC44[0];
                t->pos[2] = t->unkC44[2];
            }
        }
        func_00346CD0((s16 *)(frame + 0x68), t->pos, D_0023C028->unk38);
        t->rot[1] = FIELD(frame, Rot4, 0x68).v[1];
        goto block_34;
    case 6:
        t->unkBA5 = 1;
        t->unk54A = 1;
        t->unk32 = 0xFF;
        t->pos[1] += FIELD(t, f32, 0xD78);
        FIELD(t, f32, 0xD78) += t->unkD0;
        if (t->pos[1] < t->unk170) {
            t->act[2] += 1;
            t->pos[1] = t->unk170;
            func_006D36F0(t, 0x12, 0, 0.0f, 10.0f);
            func_0055C4B0(t);
            func_0018F7C0((f32 *)(frame + 0x20));
            F2_func_005B27E0(0x81, (f32 *)(frame + 0x20), t->pos, 0);
            func_0058EC30(2.0f, 0, 0, (s16)((s16)((0x1E / (s32)D_0023BF7C))));
        }
        goto block_34;
    case 7:
        if (func_0055C030(t, 1.0f) != 0) {
            func_006D3980(t);
            return;
        }
        goto block_34;
        break;
    }
}
#endif
#endif

/* ---- 3: hit ---- */

void func_006D3320(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    HITTER = t->unk11C;
    D_00709270[t->act[1]](t);
}

#define TURNED(t) \
    (t)->rot[1] += -0x8000; \
    func_0018F7F0(BONE(t, 1)->local[0]);
#define IN_TURN(t) (IS(t, 10) && !((t)->layers[0].unk0 < 40.0f))

void func_006D3370(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D3370(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
    case 0xFF:
        if (IN_TURN(t)) {
            TURNED(t)
            MOTION(t, D_0023B3C8[t->unkB1F & 7], 0.0f, 10.0f)
        } else {
            MOTION(t, D_0023B3C0[t->unkB1F & 7], 0.0f, 20.0f)
            if (t->act[2] == 0xFF) {
                t->unkC36 = 0x3E;
            }
            t->act[2] = 1;
        }
        break;
    case 1:
        if (DONE(t)) {
            if (t->unkC94 & 0x20) {
                t->unkC36 = 0x58;
            }
            func_006D3980(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00709540;

void func_006D3370(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
    case 0xFF:
        if ((D_00709540 == (u16)t->layers[0].frame) && !(t->layers[0].unk0 < 40.0f)) {
            t->rot[1] -= 0x8000;
            func_0018F7F0((f32 *)(FIELD(t->model, s32, 0x824) + 0x40));
            func_006D36F0(t, (s32)D_0023B3C8[t->unkB1F & 7], 0, 0.0f, 10.0f);
            return;
        }
        func_006D36F0(t, (s32)D_0023B3C0[t->unkB1F & 7], 0, 0.0f, 20.0f);
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) != 0) {
            if (t->unkC94 & 0x20) {
                t->unkC36 = 0x58;
            }
            func_006D3980(t);
        }
        break;
    }
}
#endif
#endif

/* The other consoles are told. */
void func_006D34D0(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* 4: dies (event flag 0x99, but on the roof). */
void func_006D3510(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D3510(Thing *t) {
    t->unk32 = 0xFF;
    HURT(t) |= 1;
    t->unkC94 |= 0x201;
    HITTER = t->unk11C;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
        func_006352B0(HITTER);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        if (IN_TURN(t)) {
            TURNED(t)
        }
        MOTION(t, 22, 0.0f, 10.0f)
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            t->unkC = 90 / SKIP;
            MOTION(t, 28, 0.0f, 10.0f)
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            if (t->unk4 == 0) {
                func_005403E0(0x99, 1);
            }
        }
        break;
    default:
        func_0055C030(t, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A04C[];
extern u8 D_0071A075[];

void func_006D3510(Thing *t) {
    t->unk32 = 0xFF;
    t->parts[0x21] |= 1;
    t->unk54A = 0xE;
    t->unkC94 |= 0x201;
    D_0023C024 = t->unk11C;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
        func_006352B0(D_0023C024);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = -1;
        *(D_0071A075 + (t->set * 0x60)) |= 1;
        if (D_00709540 == (u16)t->layers[0].frame) {
            if (!(t->layers[0].unk0 < 40.0f)) {
                t->rot[1] -= 0x8000;
                func_0018F7F0((f32 *)(FIELD(t->model, s32, 0x824) + 0x40));
            }
        }
        func_006D36F0(t, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) != 0) {
            t->act[2] += 1;
            t->unkC = (s16)(0x5A / (s32)D_0023BF7C);
            func_006D36F0(t, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (((s16)(t->unkC)) <= 0) {
            t->act[2] += 1;
            if (t->unk4 == 0) {
                func_005403E0(0x99, 1);
            }
        }
        break;
    default:
        t->unk54A |= 1;
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif
#endif

/* ---- what they share ---- */

/* Starts a motion, over blend frames; set: which layers go on as they are. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006D3800(t);
    for (K = 0; K < t->anims->per; K++) {
        t->layers[K].unk10[0xB] = D_007092A0[set][K];
    }
    func_006D3880(t, motion, (u32)blend, start);
    func_0055C4E0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 F2_D_0074DD64[];

void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    s32 var_a2;

    func_006D3800(t);
    if ((u16)t->layers[0].frame != FIELD(((u8 *)F2_D_0074DD64 + (motion * 6)), s16, 0)) {
        D_0023C034 = 0;
        while (D_0023C034 < (s32)t->anims->per) {
            t->layers[D_0023C034].unk10[0xB] = D_007092A0[set & 0xFF][D_0023C034];
            D_0023C034 += 1;
        }
        if (!(blend >= 2.1474836e9f)) {
            var_a2 = (s32)blend;
        } else {
            var_a2 = (s32)(blend - 2.1474836e9f) | 0x80000000;
        }
        func_006D3880(t, (s16)((s16)(motion)), (u32)var_a2, start);
        func_0055C4E0(t);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif
#endif

/* The end of a motion that turns it a quarter round. */
#ifdef NON_MATCHING   /* first draft */
void func_006D3800(Thing *t) {
    if (IS(t, 1) && !(t->layers[0].unk0 < 240.0f) && t->layers[0].unk0 <= 770) {
        t->rot[1] += 0x4000;
        func_0018F7F0(BONE(t, 1)->local[0]);
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start) {
    s16 *m = D_00709500[motion];
    s16 i;

    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            func_0055B6D0(t, t->anims, m[2], i, start, blend);
            t->layers[i].frame = m[2];
        }
    }
}
#endif

/* An action is over: on the roof, each 1000 it has lost it leaps about. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D3980(Thing *t) {
    WORK(t)->sure = 0;
    WORK(t)->calm = 0;
    t->unkC2E = 0;
    t->unk1A8 = D_00707D70[1];
    t->unk1D8 = D_0023B318[1];
    SPHERE(t, 1)
    if (t->unk4 != 0 && WORK(t)->rage >= t->hp) {
        WORK(t)->rage = t->hp - 1000;
        ACT4(t, 2, 4, 0xFF, 0)
        return;
    }
    func_006D3A80(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00707D74;
extern s32 F2_D_0024A324;

void func_006D3980(Thing *t) {
    s16 temp_a0;

    u8 *temp_v0;

    FIELD(t, s8, 0xD81) = 0;
    FIELD(t, s16, 0xD60) = 0;
    t->unkC2E = 0;
    t->unk1A8 = (u8 *) D_00707D74;
    t->unk1D8 = (u8 *) F2_D_0024A324;
    temp_v0 = FIELD(*D_006F4D2C, u8 *, 4);
    t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
    t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
    t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
    t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    if (F2_func_006DE5A0(t) != 0) {
        if (t->unk4 != 0) {
            temp_a0 = t->hp;
            if (FIELD(t, s16, 0xD66) >= temp_a0) {
                FIELD(t, s16, 0xD66) = (s16)(temp_a0 - 0x3E8);
                t->act[0] = 2;
                t->act[1] = 4;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                return;
            }
        }
        goto block_5;
    }
block_5:
    func_006D3A80(t);
}
#endif
#endif

/* What comes next: nobody there, */
#ifdef NON_MATCHING   /* first draft */
void func_006D3A80(Thing *t) {
    if (func_006D4380(t) != 0) {
        return;
    }
    func_006D3F80(t);
    D_0023C02C = rnd() & 0xF;
    for (K = 0; K < 4; K++) {
        t->act[K] = D_007092B0[D_0023C02C][K];
    }
    t->act[2] = 0xFF;
    WAITS(t, D_0023B3D0)
}
#endif

/* someone, */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006D3B60(Thing *t) {
    u8 far;
    f32 start;

    if (func_006D4380(t) != 0) {
        return;
    }
    D_0023C02C = rnd() & 0xF;
    far = !(t->unkBD4 <= 300.0f);
    for (K = 0; K < 3; K++) {
        t->act[K] = D_007092F0[t->unk4][far][D_0023C02C][K];
    }
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[0] == 2 && t->act[1] == 3 && WORK(t)->apart != 0) {
        t->act[0] = 6;
        t->act[1] = 1;
    }
    t->unkC = D_007094F0[rnd() & 7];
    t->unkC = t->unkC / SKIP;
    if (t->unkC == 0) {
        WORK(t)->near = 1;
    } else {
        WORK(t)->near = 0;
    }
    WORK(t)->sure = D_007092F0[t->unk4][far][D_0023C02C][3];
    if (WORK(t)->sure != 0) {
        WORK(t)->calm = 180 / SKIP;
        return;
    }
    WORK(t)->calm = 0;
    if (t->act[0] == 6 && t->act[1] == 1) {
        start = func_006D2B30(t);
        if (start != 0.0f) {
            func_0055C520(t);
            MOTION(t, 4, start, 10.0f)
        } else {
            t->act[1] = 0;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_007092F3[];

void func_006D3B60(Thing *t) {
    f32 var_f20;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v1;

    u8 temp_v1;

    if (func_006D4380(t) == 0) {
        D_0023C02C = func_001ADEF0(1) & 0xFFFF & 0xF;
        var_v1 = 1;
        if (!(t->unkBD4 <= 300.0f)) {
            var_v1 = 0;
        }
        D_0023C034 = 0;
        temp_s0 = ((var_v1 ^ 1) & 0xFF) << 6;
        while (D_0023C034 < 3) {
            t->act[D_0023C034] = FIELD(((u8 *)D_007092F0 + temp_s0 + (t->unk4 << 7) + (D_0023C02C * 4) + D_0023C034), u8, 0);
            D_0023C034 += 1;
        }
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (t->act[0] == 2) {
            if ((t->act[1] == 3) && (FIELD(t, s16, 0xD68) != 0)) {
                t->act[0] = 6;
                t->act[1] = 1;
            }
        }
        t->unkC = D_007094F0[func_001ADEF0(1) & 0xFFFF & 7];
        t->unkC = (s16)((s16)t->unkC / (s32)D_0023BF7C);
        if (t->unkC == 0) {
            FIELD(t, s8, 0xD87) = 1;
        } else {
            FIELD(t, s8, 0xD87) = 0;
        }
        temp_v1 = FIELD(((D_0023C02C * 4) + (temp_s0 + (D_007092F3 + (t->unk4 << 7)))), u8, 0);
        FIELD(t, u8, 0xD81) = temp_v1;
        if (temp_v1 != 0) {
            FIELD(t, s16, 0xD60) = (s16)(0x3C / (s32)D_0023BF7C);
            return;
        }
        FIELD(t, s16, 0xD60) = 0;
        if ((t->act[0] == 6) && (t->act[1] == 1)) {
            temp_v0 = func_006D2B30(t);
            if (temp_v0 >= 0) {
                var_f20 = (f32)temp_v0;
            } else {
                var_f20 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
            }
            if (var_f20 != 0.0f) {
                func_0055C520(t);
                func_006D36F0(t, 4, 0, var_f20, 10.0f);
                return;
            }
            t->act[1] = 0;
        }
    }
}
#endif
#endif

/* and near them; whether it strikes. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006D3DD0(Thing *t) {
    u8 far;

    if (func_006D4380(t) != 0) {
        return 0;
    }
    far = !(t->unkBD4 <= 120.0f);
    D_0023C02C = rnd() & 0xF;
    if (D_007093F0[t->unk4][far][D_0023C02C][0] == 0xFF) {
        WORK(t)->calm = GAME(180, 60) / SKIP;
        return 0;
    }
    WORK(t)->calm = 0;
    for (K = 0; K < 3; K++) {
        t->act[K] = D_007093F0[t->unk4][far][D_0023C02C][K];
    }
    t->act[2] = 0xFF;
    if (t->act[0] == 2 && t->act[1] == 3 && WORK(t)->apart != 0) {
        t->act[1] = 0;
    }
    WAITS(t, D_0023B3D0)
    return 1;
}
#endif

/* Which player is close behind it. */
s32 func_006D3F80(Thing *t) {
    DrawObjFull *o = D_00476DD0;

    BACK(t)
    for (K = 0; K < 4; K++, o++) {
        if (func_006035C0(t, o, 0x5550, 500.0f, GAME(0x14, 0xD)) != 0) {
            BACK(t)
            return (s8)K;
        }
    }
    BACK(t)
    return -1;
}

/* Whether something is between it and player who. */
#ifdef NON_MATCHING   /* first draft */
s8 func_006D4040(Thing *t, s8 who) {
    return func_00579740(t, who);
}
#endif

/* Hit (weapon 0xB: the end, whatever it had left): most take a fifth (but on 0x13E == 4, the weak spot, bare as it
   hammers); 1 only a part turns. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006D4070(Thing *t) {
    Rot4 to;
    s8 how;

    if (func_0060EF30(t) != 0 && WEAPON(t) == 0xB) {
        t->hp = 1;
    }
    func_00603260(t, t->unkC2A);
    HITTER = func_00605D80(t);
    t->unk11C = HITTER;
    func_00346DE0(t, HITTER, &to);
    t->unkB1F = (u16)(t->rot[1] - to.v[1]) >> 13;
    t->unkB1F &= 7;
    t->unk1D8 = D_0023B318[1];
    t->unk10 = 8 / SKIP;
    func_006352F0(HITTER);
    D_006F74F0[t->pad140[1]](t, 0x2B);
    if (WHERE(t) != 4) {
        FIELD(t, s32, 0x138) = FIELD(t, s32, 0x138) / 5;
        func_006057B0(t, t->unkC24);
        if (t->unkC94 & 0x20) {
            t->unkC36 = 0x58;
        }
    }
    how = func_0060F0C0(t, HITTER, 500);
    if (WHERE(t) != 4) {
        if (how != 1) {
            return 0;
        }
    } else {
        switch (func_006D4410(t) & 0xFF) {
        case 1:
            return 0;
        case 2:
            WORK(t)->parts[0].state = 0;
            WORK(t)->parts[1].state = 0;
            func_005777B0(D_0023B3A8, WORK(t)->parts);
            return 1;
        }
    }
    if (how == 1) {
        t->unk32 = 0xFF;
        ACT4(t, 4, 0, 0xFF, 0)
        func_006352B0(HITTER);
        if (t->unk4 != 0) {
            if (WEAPON(t) == 0xB) {
                func_005403E0(0x9C, 1);
                func_005403E0(0x9B, 1);
            } else {
                func_005403E0(0x9C, 1);
                func_005403E0(0x9A, 1);
            }
            return 1;
        }
        return 0;
    }
    if (how == 2) {
        func_006D4330(t);
        if (t->act[0] == 2) {
            t->unkC94 &= ~0x20;
        }
        return 1;
    }
    ACT4(t, 3, 1, 0xFF, 0)
    return 1;
}
#endif

/* Hit hard: it leaps. */
#ifdef NON_MATCHING   /* first draft */
void func_006D4330(Thing *t) {
    D_0023C02C = rnd() & 0xF;
    t->act[0] = 2;
    t->act[1] = 3;
    t->act[2] = 0xFF;
}
#endif

/* (another console's: it stands and waits to be told) */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006D4380(Thing *t) {
    if ((func_0060EF30(t) & 0xFF) == 0) {
        ACT(t, 5, 0)
        WAITS(t, D_0023B3D0)
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006D4380(Thing *t) {
    if (!(F2_func_006DE5A0(t) & 0xFF)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B3D0[func_001ADEF0(1) & 0xFFFF & 3];
        t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
        return 1;
    }
    return 0;
}
#endif
#endif

/* Hit in a run: 1; as it hammers: 2 while it is bent down. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006D4410(Thing *t) {
    if (IS(t, 4)) {
        return 1;
    }
    if (IS(t, 23)) {
        if (!(t->layers[0].unk0 < 110.0f)) {
            if (t->layers[0].unk0 <= 240.0f) {
                return 2;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}
#endif

/* The parts that were hit turn, and back. */
#ifdef NON_MATCHING   /* first draft */
void func_006D4480(Thing *t) {
    ThanatosPart *p;
    s8 i;

    for (i = 0; i < 2; i++) {
        p = &WORK(t)->parts[i];
        switch (p->state) {
        case 0:
            return;
        case 1:
            if (--p->time == 0) {
                p->state++;
            }
            break;
        case 2:
            p->state++;
            p->ang[0] = D_0023B3E0[0];
            p->ang[1] = D_0023B3E0[1];
            p->step[0] = -(p->ang[0] / D_0023B3E0[2]);
            p->step[1] = -(p->ang[1] / D_0023B3E0[2]);
            p->step[0] *= (s16)SKIP;
            p->step[1] *= (s16)SKIP;
            p->time = D_0023B3E0[2] / SKIP;
            break;
        case 3:
            p->ang[0] += p->step[0];
            p->ang[1] += p->step[1];
            if (--p->time == 0) {
                p->state = 0;
                p->ang[0] = 0;
                p->ang[1] = 0;
            }
            break;
        }
        func_0055C480(t, p->bone, p->ang);
    }
}
#endif

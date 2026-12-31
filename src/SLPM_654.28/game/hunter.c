#include "enemykind.h"

/* GAME.BIN: enemy kind 0x17: the frog-like hunters in the sewers of scenario 5 (rooms 6, 8 and 10). They swim
   (IN_WATER) or walk, and leap out of the water and in (1, 6 and 1, 7). From the water they jump at who stands
   higher (2, 0) or pull who is at the edge in (2, 1 and 2, 2); in it they bite (2, 5 and 2, 6); on land they claw
   (2, 7), or swallow who has a quarter of their health left (2, 3 and 2, 4). */

typedef void (*HunterFn)(Thing *t);

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 was;            /* 0x28: its height last frame */
    f32 vel[3];         /* 0x2C: its speed in a leap */
} HunterWork;
#define WORK(t) ((HunterWork *)&(t)->padCD0[8])

typedef struct {
    s32 m[2][2];
} StandMotions;

typedef struct {
    f32 v[6][2];
} LeapSizes;

typedef struct {
    f32 v[2];
} BiteTimes;

extern HunterFn D_006D6230[];   /* the states, by action */
extern HunterFn D_006D6250[];   /* 1: about, by step */
extern HunterFn D_006D6280[];   /* 2: at someone */
extern HunterFn D_006D62A0[];   /* 3: hit */
extern HunterFn D_006D62B0[];   /* 4: down */
extern u8 D_006D62D8[];
extern StandMotions D_006D62F0; /* it looks about: on land, in water */
extern Vec3 D_006D6300;         /* where it comes down */
extern Vec3 D_006D6310;         /* back into the water, */
extern Vec3 D_006D6320;         /* with someone */
extern Vec3 D_006D6330;         /* where it stands to swallow them, */
extern Vec3 D_006D6340;         /* and to bite */
extern Vec3 D_006D6350;
extern LeapSizes D_006D6360;    /* how high and far a leap goes (unkC37) */
extern Vec3 D_006D6390;
extern Vec3 D_006D63A0;
extern Vec3 D_006D63B0;
extern u8 D_0023A830[8];
extern BiteTimes D_0023A838;    /* by options.unkC */
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];     /* its sphere: on land, in water */
extern s32 D_0023BED8;          /* the room's route points */
extern f32 D_00239D4C;

void func_0055C520(Thing *t);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s16 func_00579590(Thing *t, s8 who);
s16 func_00579B30(Thing *t, DrawObjFull *who);
void func_005AF010(Thing *t, s8 n);
void func_006057B0(Thing *t, u8 n);

void func_0057D240(Thing *t);
void func_0057D340(Thing *t);
void func_0057D650(Thing *t, u8 act, u8 step);
void func_0057D6A0(Thing *t);
void func_0057D780(Thing *t);
s32 func_0057D920(Thing *t);
void func_0057DC60(Thing *t);
void func_0057DE60(Thing *t, s32 motion, f32 start);
void func_0057E0C0(Thing *t);
void func_0057E1E0(Thing *t);
s32 func_0057E3E0(Thing *t);
void func_0057E760(Thing *t, s8 how);
void func_0057EB60(Thing *t);

#define IN_WATER(o) FIELD(o, u8, 0x188)
#define SURFACE(t)  FIELD(t, f32, 0x184)    /* the water's height */
#define UNDER       135.0f                  /* how deep it swims */
#define NODES       D_0023BED8
#define ROOM5(r)    (D_00306590.unk1A == 0x29 && D_00306590.unk1C == (r))
#define TO_NODE(t)  ((s16)(func_00346C50((t)->pos, (t)->unkC44) - (t)->rot[1]))
#define LAND_FRAME(t) FIELD(t, f32, 0x1EC)  /* (of the leap's motion) */

/* Each frame. */
void func_00579CB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00579CB0(Thing *t) {
    DrawObjFull *who;
    s32 hit;

    WORK(t)->was = t->prevPos[1];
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
        t->unkBD8 = func_00579B30(t, who);
    }
    func_0060EB00(t);
    if (t->unkC > 0) {
        t->unkC--;
    }
    if (t->unk13F != 0) {
        hit = (u8)func_0057D920(t);
        if (hit != 0) {
            if (hit == 1) {
                func_0057D780(t);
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
    func_0057E1E0(t);
    D_006D6230[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_0057DC60(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_006031B0(t);
    func_00577870(t, D_006D62D8, WORK(t));
    func_00576690(t, t->unkC36);
    func_001AF510();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_005825D0(Thing *arg0);

void func_00579CB0(Thing *t) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;
    u8 *temp_s1;

    FIELD(t, f32, 0xD18) = (f32) t->prevPos[1];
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
        t->unkBD8 = func_00579B30(t, (DrawObjFull *) temp_s1);
    }
    func_0060EB00(t);
    temp_v0 = t->unkC;
    if (temp_v0 > 0) {
        t->unkC = temp_v0 - 1;
    }
    if (t->unk13F != 0) {
        temp_v1 = F2_func_005825D0(t) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_0057D780(t);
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
    func_0057E1E0(t);
    ((s16 (*)(Thing *)) D_006D6230[t->act[0]])(t);
    if (t->unkC82 == 0) {
        func_0057DC60(t);
    } else {
        memset(t->unkC0, 0, 0xCU);
    }
    func_006031B0(t);
    func_00577870(t, D_006D62D8, &t->padCD0[8]);
    func_00576690(t, (s32) t->unkC36);
}
#endif
#endif

/* Action 0: starts. */
#ifndef VERSION_F2
void func_00579E80(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AB68[0];
    t->unk1D8 = D_0023AB6C[0];
    t->unkC70 = *D_0023AB70[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x40;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 5;
    t->unk552 = 0x11;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkBDA = 0xB6;
    t->unkBDC = 0x16C;
    if (D_0071A030[t->set].unk45 & 3) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        if (t->act[1] != 0 && t->act[1] != 3 && t->act[1] != 6) {
            if (IN_WATER(t) != 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 6;
            }
        }
    } else {
        ACT(t, 1, 0)
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        func_0057D780(t);
        t->unkC36 = 1;
    }
    func_0057E0C0(t);
    func_005AF010(t, 2);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

void func_00579E80(Thing *t) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = *D_0023AB68;
    t->unk1D8 = *D_0023AB6C;
    t->unkC70.v[0] = (*D_0023AB70)->v[0];
    t->unkC70.v[1] = (*D_0023AB70)->v[1];
    t->unkC70.v[2] = (*D_0023AB70)->v[2];
    t->unkC70.v[3] = (*D_0023AB70)->v[3];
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
    t->unk551 = 5;
    t->unk552 = 0x11;
    t->padCD0[0x18] = 0;
    t->pushA.unk2[2] = 0;
    memset(t->unkBE8, 0, 4U);
    memset(&t->unkC, 0, 8U);
    t->unkBDA = 0xB6;
    t->unkBDC = 0x16C;
    temp_v1 = FIELD((D_0071A075 + (t->set * 0x60)), u8, 0);
    if (temp_v1 & 2) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        temp_a0 = t->act[1];
        if ((temp_a0 != 0) && (temp_a0 != 3) && (temp_a0 != 6)) {
            if (t->pad178[0x10] != 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 6;
            }
        }
        func_0057D780(t);
        goto block_18;
    }
    if (temp_v1 & 1) {
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        temp_v0 = t->act[1];
        if ((temp_v0 != 2) && (temp_v0 != 5) && (temp_v0 != 8)) {
            if (t->pad178[0x10] != 0) {
                t->act[1] = 2;
            } else {
                t->act[1] = 8;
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
        func_0057D780(t);
block_18:
        t->unkC36 = 1;
    }
    func_0057E0C0(t);
    func_005AF010(t, 2);
}
#endif

/* ---- 1: about ---- */

void func_0057A090(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x11);
    D_006D6250[t->act[1]](t);
}

/* 0: waits, and looks about. */
void func_0057A0F0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0057A0F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, 3, 0.0f);
        } else {
            func_0057DE60(t, 0, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_0057D240(t);
            } else {
                t->act[2]++;
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_0057D340(t);
        }
        break;
    case 2: {
        StandMotions k = D_006D62F0;

        t->act[2] = 1;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, k.m[1][t->act[3]], 0.0f);
        } else {
            func_0057DE60(t, k.m[0][t->act[3]], 0.0f);
        }
        func_0055C4E0(t);
        break;
    }
    }
}
#endif

/* 1: walks or swims from point to point. */
#ifndef VERSION_F2
void func_0057A270(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, 5, 0.0f);
        } else {
            func_0057DE60(t, 4, 0.0f);
        }
        func_0055C4E0(t);
        if (NODES > 0) {
            if (t->unkBE8[0] != 1 || t->unkBE8[1] != 1) {
                func_0060E190(t, 0, t->unkB9D);
            } else {
                func_0060E190(t, 1, t->unkB9D);
            }
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0057D240(t);
        } else if (func_00604000(t, 0xFA) != 0) {
            func_0057D340(t);
        } else if ((t->unk520 == 4 && IN_WATER(t) != 0) || (t->unk520 == 5 && IN_WATER(t) == 0)) {
            t->act[2] = 0;
        } else if (NODES > 0) {
            func_0060E190(t, 1, t->unkB9D);
            t->rot[1] += func_006034E0(TO_NODE(t), 0xB6);
            func_0057EB60(t);
        } else if (FIELD(t, u8, 0x16C) != 0) {
            func_0057D650(t, 1, 2);
            break;
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057A270(Thing *t) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_a1;

    temp_a1 = t->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        t->act[2] = temp_a1 + 1;
        if (t->pad178[0x10] != 0) {
            func_0057DE60(t, 5, 0.0f);
        } else {
            func_0057DE60(t, 4, 0.0f);
        }
        func_0055C4E0(t);
        if (D_0023BED8 > 0) {
            if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 1)) {
                func_0060E190(t, 0, t->unkB9D);
                return;
            }
            func_0060E190(t, 1, t->unkB9D);
        }
    } else {
        temp_v0 = t->unkE - 1;
        t->unkE = temp_v0;
        if (((s16)(temp_v0)) < 0) {
            func_0057D240(t);
            goto block_25;
        }
        if (func_00604000(t, 0xFA) != 0) {
            func_0057D340(t);
            goto block_25;
        }
        temp_v1 = t->unk520;
        if (temp_v1 == 4) {
            if (t->pad178[0x10] == 0) {
                goto block_18;
            }
            goto block_20;
        }
block_18:
        if ((temp_v1 == 5) && (t->pad178[0x10] == 0)) {
block_20:
            t->act[2] = 0;
            goto block_25;
        }
        if (D_0023BED8 > 0) {
            func_0060E190(t, 1, t->unkB9D);
            t->rot[1] += func_006034E0((s16) ((s16)((((s16)(func_00346C50(t->pos, t->unkC44))) - t->rot[1]))), t->unkBDA);
            func_0057EB60(t);
            goto block_25;
        }
        if (t->pad143[0x29] != 0) {
            func_0057D650(t, 1U, 2U);
            return;
        }
block_25:
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
    }
}
#endif

/* 2: turns, either way. */
void func_0057A480(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            if (t->act[3] != 0) {
                t->unk9A = SKIP * -0xB6;
                func_0057DE60(t, 9, 0.0f);
            } else {
                t->unk9A = SKIP * 0xB6;
                func_0057DE60(t, 10, 0.0f);
            }
        } else {
            if (t->act[3] != 0) {
                t->unk9A = SKIP * -0xA3;
                func_0057DE60(t, 7, 0.0f);
            } else {
                t->unk9A = SKIP * 0xA3;
                func_0057DE60(t, 8, 0.0f);
            }
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            func_0057D240(t);
        } else if (func_00604000(t, 0xFA) != 0) {
            func_0057D340(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 3: stands before who it is after. */
void func_0057A5F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, 3, 0.0f);
        } else {
            func_0057DE60(t, 0, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_0057D340(t);
        }
        break;
    }
}

/* 4: goes to them. */
void func_0057A6A0(Thing *t) {
    if (t->unk10 < 0x7FFF) {
        t->unk10++;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, 5, 0.0f);
        } else {
            func_0057DE60(t, 6, 0.0f);
        }
        func_0055C4E0(t);
        if (NODES > 0) {
            if (t->unkBE8[0] != 1 || t->unkBE8[1] != 4) {
                func_0060E2D0(t, 0);
            } else {
                func_0060E2D0(t, 1);
            }
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0057D340(t);
        } else if (t->unkBD4 < 120.0f) {
            func_0057D340(t);
        } else if ((t->unk520 == 6 && IN_WATER(t) != 0) || (t->unk520 == 5 && IN_WATER(t) == 0)) {
            t->act[2] = 0;
        } else if (NODES > 0) {
            t->rot[1] += func_006034E0(TO_NODE(t), t->unkBDC);
            func_0060E2D0(t, 1);
            func_0057EB60(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unkBDC);
        }
        func_0055C030(t, SPEED(t, 1));
        break;
    }
}

/* 5: turns to them, then goes on with step act[3]. */
void func_0057A8C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0057A8C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            if (t->unkBD8 < 0) {
                func_0057DE60(t, 9, 0.0f);
            } else {
                func_0057DE60(t, 10, 0.0f);
            }
            t->unk9A = SKIP * 0xB6;
        } else {
            if (t->unkBD8 < 0) {
                func_0057DE60(t, 7, 0.0f);
            } else {
                func_0057DE60(t, 8, 0.0f);
            }
            t->unk9A = SKIP * 0xA3;
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            func_0057D650(t, 1, t->act[3]);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unk9A);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* 6 and 7: leaps, into the water or out of it. */
void func_0057AA10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057AA10(Thing *t) {
    u8 kind;
    f32 floor;
    f32 water;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC40 = 1.0f;
        func_0057DE60(t, 11, 0.0f);
        if (IN_WATER(t) != 0) {
            if (ROOM5(8)) {
                t->unkC37 = t->act[3] + 4;
                t->unkC40 = D_00239D4C;
            } else {
                t->unkC37 = t->act[3] + 2;
            }
        } else {
            t->unkC37 = t->act[3];
        }
        t->unk194 = 0x848;
        t->unk10 = 0;
        break;
    case 1:
        if (ENDED(t, t->unkC40)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        func_0057DE60(t, 12, 0.0f);
        func_0055C4E0(t);
        t->unkD0 = SKIP;
        WORK(t)->vel[1] = 0.0f;
        break;
    case 3:
        func_0055C030(t, t->unkC40);
        if (t->layers[0].unk0 == LAND_FRAME(t)) {
            t->unk194 = 0;
        }
        if (!(t->layers[0].unk0 <= LAND_FRAME(t))) {
            kind = t->unk174;
            floor = t->unk170;
            if (IN_WATER(t) != 0) {
                water = SURFACE(t) - UNDER;
                if (kind == 0xFF || floor < water) {
                    floor = water;
                }
            }
            WORK(t)->vel[1] -= t->unkD0;
            t->pos[1] += WORK(t)->vel[1];
            if (!(floor < t->pos[1] + ROOT(t)[1])) {
                t->act[2] = 4;
                t->pos[1] = floor;
                if (IN_WATER(t) != 0) {
                    func_0057DE60(t, 14, 0.0f);
                } else {
                    func_0057DE60(t, 13, 0.0f);
                }
                if (IN_WATER(t) == 0) {
                    Vec3 v = D_006D6300;

                    func_00191590(&v.x, RAD(t->rot[1]));
                    func_003404F0(&v.x, &v.x, t->pos);
                    water = func_005E5B40(&v.x, &kind, 0x81);
                    if (kind == 0x81 && !(floor <= water)) {
                        t->act[2] = 5;
                    }
                }
            }
        } else if (IN_WATER(t) == 0 && t->pos[1] < t->unk170) {
            t->unkBA5 = 0;
        }
        break;
    case 4:
        if (IN_WATER(t) == 0) {
            t->unkBA5 = 0;
        }
        if (ENDED(t, 1.0f)) {
            func_0057D340(t);
        }
        break;
    case 5:     /* (on the edge: it stays there) */
        if (IN_WATER(t) == 0) {
            t->unkBA5 = 0;
        }
        if (ENDED(t, 1.0f)) {
            func_0057D340(t);
        }
        ROOT(t)[2] = 0.0f;
        ROOT(t)[0] = 0.0f;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057AA10(Thing *t) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f20;
    s32 temp_a2;
    s32 var_v1;

    t->unkBA5 = 1;
    temp_a2 = t->act[2];
    switch (temp_a2) {
    case 0:
        t->act[2] = temp_a2 + 1;
        t->unkC40 = 1.0f;
        func_0057DE60(t, 0xB, 0.0f);
        if (t->pad178[0x10] != 0) {
            if ((D_00306590.unk1A == 0x1B) && (D_00306590.unk1C == 0xB)) {
                t->unkC37 = t->act[3] + 4;
                t->unkC40 = D_00239D4C;
            } else {
                var_v1 = t->act[3] + 2;
                goto block_8;
            }
        } else {
            var_v1 = t->act[3];
block_8:
            t->unkC37 = var_v1;
        }
        t->unk194 = 0x48;
        t->unk10 = 0;
        return;
    case 1:
        if (((s8)(func_0055C030(t, t->unkC40))) > 0) {
            t->act[2] += 1;
            return;
        }
    default:
        return;
    case 2:
        t->act[2] = temp_a2 + 1;
        func_0057DE60(t, 0xC, 0.0f);
        func_0055C4E0(t);
        if ((s32) D_0023BF7C >= 0) {
            var_f0 = (f32) D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        t->unkD0 = var_f0;
        FIELD(t, f32, 0xD20) = 0.0f;
        return;
    case 3:
        func_0055C030(t, t->unkC40);
        if (t->layers[0].unk0 == FIELD(t, f32, 0x1EC)) {
            t->unk194 = 0;
        }
        if (!(t->layers[0].unk0 <= FIELD(t, f32, 0x1EC))) {
            FIELD(frame, u8, 0x3F) = t->unk174;
            var_f20 = t->unk170;
            if (t->pad178[0x10] != 0) {
                var_f0_2 = FIELD(t, f32, 0x184) - 135.0f;
                if (FIELD(frame, u8, 0x3F) == 0xFF) {

                } else if (var_f20 < var_f0_2) {

                } else {
                    var_f0_2 = var_f20;
                }
                var_f20 = var_f0_2;
            }
            temp_f1 = FIELD(t, f32, 0xD20) - t->unkD0;
            FIELD(t, f32, 0xD20) = temp_f1;
            temp_f1_2 = t->pos[1] + temp_f1;
            t->pos[1] = temp_f1_2;
            if (!(var_f20 < (temp_f1_2 + FIELD(t, f32, 0x4E8)))) {
                t->act[2] = 4;
                t->pos[1] = var_f20;
                if (t->pad178[0x10] != 0) {
                    func_0057DE60(t, 0xE, 0.0f);
                } else {
                    func_0057DE60(t, 0xD, 0.0f);
                }
                if (t->pad178[0x10] == 0) {
                    FIELD((frame + 0x30), s64, 0) = (s64) FIELD(&D_006D6300, s64, 0);
                    FIELD((frame + 0x30), f32, 8) = (f32) D_006D6300.z;
                    func_00191590((f32 *)(frame + 0x30), (D_00239E18 * (f32) (u16) t->rot[1]) / 65536.0f);
                    func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) t->pos));
                    temp_f0 = func_005E5B40((const f32 *)(frame + 0x30), (frame + 0x3F), 0x81);
                    if ((FIELD(frame, u8, 0x3F) == 0x81) && !(var_f20 <= temp_f0)) {
                        t->act[2] = 5;
                        return;
                    }
                }
            }
        } else if ((t->pad178[0x10] == 0) && (t->pos[1] < t->unk170)) {
            t->unkBA5 = 0;
            return;
        }
        break;
    case 4:
        if (t->pad178[0x10] == 0) {
            t->unkBA5 = 0;
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_0057D340(t);
            return;
        }
        break;
    case 5:
        if (t->pad178[0x10] == 0) {
            t->unkBA5 = 0;
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_0057D340(t);
        }
        FIELD(t, s32, 0x4EC) = 0;
        FIELD(t, s32, 0x4E4) = 0;
        break;
    }
}
#endif
#endif

/* 8: (online) it is moved to where another console has it. */
void func_0057ADB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0057ADB0(Thing *t) {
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
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, 5, 0.0f);
            func_0055C4E0(t);
        } else if (t->pull.walk != 0) {
            func_0057DE60(t, 6, 0.0f);
            func_0055C4E0(t);
        } else {
            func_0057DE60(t, 4, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if ((t->unk520 == 4 || t->unk520 == 6) && IN_WATER(t) != 0) {
            func_0057DE60(t, 5, 0.0f);
            func_0055C4E0(t);
        } else if (t->unk520 == 5 && IN_WATER(t) == 0) {
            if (t->pull.walk != 0) {
                func_0057DE60(t, 6, 0.0f);
                func_0055C4E0(t);
            } else {
                func_0057DE60(t, 4, 0.0f);
                func_0055C4E0(t);
            }
        }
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

void func_0057B020(Thing *t) {
    D_006D6280[t->act[1]](t);
}

/* 0: jumps up out of the water at them. */
#ifndef VERSION_F2
void func_0057B040(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= ~1;
        t->rot[1] = func_00579590(t, who->kind);
        func_0057DE60(t, 15, 0.0f);
        func_005A9960(t, 0x4D, 1);
        t->unkC40 = (BONE(who, 9)->world[3][1] - t->pos[1]) / 200.0f;
        if (!(t->unkC40 <= 2.5f)) {
            t->unkC40 = 2.5f;
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_0057D650(t, 1, 3);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057B040(Thing *t) {
    f32 temp_f1;
    s32 temp_v1;
    u8 *temp_s1;

    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        t->unkBA5 = 1;
        temp_v1 = t->act[2];
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {
                return;
            }
            t->act[2] = temp_v1 + 1;
            t->parts[0x21] &= 0xFE;
            t->rot[1] = func_00579590(t, FIELD(temp_s1, s8, 3));
            func_0057DE60(t, 0xF, 0.0f);
            func_005A9960(t, 0x4E, 1U);
            temp_f1 = (FIELD(FIELD(FIELD(temp_s1, u8 *, 0x34), u8 *, 0x844), f32, 0x34) - t->pos[1]) / 200.0f;
            t->unkC40 = temp_f1;
            if (!(temp_f1 <= 2.5f)) {
                t->unkC40 = 2.5f;
            }
        } else if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_0057D650(t, 1U, 3U);
        }
    }
}
#endif

/* In 16 frames to a place by it, under the water. */
#define DIVES(t, ofs, v) \
    (t)->act[2]++; \
    (t)->unkE = 16 / SKIP; \
    v = ofs; \
    func_00191590(&v.x, RAD((t)->rot[1])); \
    WORK(t)->vel[0] = v.x / (t)->unkE; \
    WORK(t)->vel[2] = v.z / (t)->unkE; \
    WORK(t)->vel[1] = (SURFACE(t) - UNDER - (t)->pos[1]) / (t)->unkE; \
    func_0057DE60(t, 18, 0.0f);

/* 1: comes up at the edge and catches hold of who is there. */
void func_0057B140(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057B140(Thing *t) {
    DrawObjFull *who = t->target;
    BiteTimes last = D_0023A838;
    u8 kind;
    s32 what;
    f32 hit[4];
    f32 n[4];
    f32 zero[4];
    f32 at[4];
    f32 y;
    Vec3 v;

    if (who == NULL) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (func_005494C0(t->pos, who->unk38, hit, n, -1, 0, &what) != 0) {
            clear((u8 *)zero, 0xC);
            *(Vec3 *)at = *(Vec3 *)who->unk38;
            at[1] += 200.0f;
            y = func_005E5B40(at, &kind, 0xFF);
            t->pos[0] = hit[0] + 50.0f * n[0];
            t->pos[2] = hit[2] + 50.0f * n[2];
            t->pos[1] = y - 170.0f;
            t->rot[1] = func_00346C50(n, zero);
        } else {
            func_0057D650(t, 1, 3);
        }
        t->unkB1E = 0;
        func_0057DE60(t, 17, 0.0f);
        break;
    case 1:
        t->unk54A |= 5;
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        } else if (!(t->layers[0].unk0 < 16.0f) && t->layers[0].unk0 < 16.0f + last.v[D_00306590.unkC]) {
            HURT(t) &= ~1;
            func_005A9960(t, 0x4E, 1);
        } else if (t->unkB1E == 1 && func_00579C10(t) != 0) {
            func_0057D650(t, 2, 2);
        }
        break;
    case 2:
        DIVES(t, D_006D6310, v)
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            func_0057D650(t, 1, 3);
        }
        if (--t->unkE > 0) {
            func_003404F0(t->pos, t->pos, WORK(t)->vel);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057B140(Thing *t) {
    u8 frame[0x90];
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f2;
    s32 var_v0;
    u8 temp_a1;

    u8 *temp_s0;

    FIELD(frame, s64, 0x80) = (s64)&D_0023A838;
    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unkBA5 = 1;
        temp_a1 = t->act[2];
        switch (temp_a1) {
        case 0:
            t->act[2] = temp_a1 + 1;
            if (func_005494C0(t->pos, (const f32 *)((u8 *)temp_s0 + 0x38), &v4.x, &v3.x, -1, 0, (s32 *)(frame + 0x88)) != 0) {
                var_v1 = (f32 *)(frame + 0x50);
                var_v0 = 0xC;
                if (var_v1 != NULL) {
                    do {
                        FIELD(var_v1, s8, 0) = 0;
                        var_v0 -= 1;
                        var_v1 = (f32 *)((u8 *)var_v1 + 1);
                    } while (var_v0 != 0);
                }
                FIELD(&v2.x, f32, 0) = FIELD(temp_s0, f32, 0x38);
                FIELD(&v2.x, f32, 4) = (f32)FIELD(temp_s0, f32, 0x3C);
                FIELD(&v2.x, f32, 8) = (f32)FIELD(temp_s0, f32, 0x40);
                v2.y += 200.0f;
                temp_f0 = func_005E5B40(&v2.x, (frame + 0x8F), 0xFF) - 170.0f;
                t->pos[0] = v4.x + (50.0f * v3.x);
                t->pos[2] = v4.z + (50.0f * v3.z);
                t->pos[1] = temp_f0;
                t->rot[1] = func_00346C50(&v3.x, (const f32 *)(frame + 0x50));
            } else {
                func_0057D650(t, 1, 3);
            }
            t->unkB1E = 0;
            func_0057DE60(t, 0x11, 0.0f);
            return;
        case 1:
            t->unk54A |= 5;
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                t->act[2] += 1;
                return;
            }
            temp_f2 = t->layers[0].unk0;
            if (!(temp_f2 < 16.0f) && (temp_f2 < (16.0f + FIELD(((D_00306590.unkC * 4) + (s32)frame), f32, 0x80)))) {
                t->parts[0x21] &= 0xFE;
                func_005A9960(t, 0x4F, 1);
                return;
            }
            if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
                t->unkC94 |= 0x2000;
                func_0057D650(t, 2, 2);
                return;
            }
            break;
        case 2:
            t->act[2] = temp_a1 + 1;
            t->unkE = (s16)(0x10 / (s32)D_0023BF7C);
            FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006D6310, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)D_006D6310.z;
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
            FIELD(t, f32, 0xD1C) = (f32)(v.x / (f32)t->unkE);
            FIELD(t, f32, 0xD24) = (f32)(v.z / (f32)t->unkE);
            FIELD(t, f32, 0xD20) = (f32)(((FIELD(t, f32, 0x184) - 135.0f) - t->pos[1]) / (f32)t->unkE);
            func_0057DE60(t, 0x12, 0.0f);
            return;
        case 3:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                func_0057D650(t, 1, 3);
            }
            t->unkE--;
            if (((s16)(t->unkE)) > 0) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->pushA.unk2[0xA]));
            }
            break;
        }
    }
}
#endif
#endif

/* 2: and goes under with them. */
void func_0057B4E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057B4E0(Thing *t) {
    DrawObjFull *who = t->target;
    s32 what;
    f32 hit[4];
    f32 n[4];
    f32 to[4];
    f32 n2[4];
    Vec3 v;

    if (who == NULL) {
        return;
    }
    t->unk54A |= 0xC;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0057DE60(t, 17, 18.0f);
        if (func_005494C0(t->pos, who->unk38, hit, n, -1, 0, &what) != 0) {
            func_003405D0(200.0f, to, n);
            func_003404F0(to, to, who->unk38);
            if (func_005494C0(who->unk38, to, hit, n2, -1, 0, &what) != 0) {
                func_003405D0(50.0f, to, n);
                WORK(t)->vel[0] = (hit[0] + to[0] - t->pos[0]) / 5.0f;
                WORK(t)->vel[2] = (hit[2] + to[2] - t->pos[2]) / 5.0f;
                t->unkE = 5;
            }
        }
        break;
    case 1:
        t->unk54A |= 1;
        if (--t->unkE >= 0) {
            t->pos[0] += WORK(t)->vel[0];
            t->pos[2] += WORK(t)->vel[2];
        }
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        DIVES(t, D_006D6320, v)
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_0057D650(t, 1, 3);
            } else {
                func_0057D650(t, 3, 2);
            }
        }
        if (--t->unkE >= 0) {
            func_003404F0(t->pos, t->pos, WORK(t)->vel);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057B4E0(Thing *t) {
    u8 frame[0x80];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    u8 temp_a1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unk54A |= 0xC;
        t->unkBA5 = 1;
        t->unkC94 |= 0x2000;
        temp_a1 = t->act[2];
        switch (temp_a1) {
        case 0:
            t->act[2] = temp_a1 + 1;
            func_0057DE60(t, 0x11, 18.0f);
            if (func_005494C0(t->pos, (const f32 *)((u8 *)temp_s0 + 0x38), &v3.x, (f32 *)(frame + 0x60), -1, 0, (s32 *)(frame + 0x7C)) != 0) {
                func_003405D0(200.0f, &v2.x, (const f32 *)(frame + 0x60));
                func_003404F0((f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((u8 *)temp_s0 + 0x38));
                if (func_005494C0((const f32 *)((u8 *)temp_s0 + 0x38), &v2.x, &v3.x, (f32 *)(frame + 0x40), -1, 0, (s32 *)(frame + 0x7C)) != 0) {
                    func_003405D0(50.0f, &v2.x, (const f32 *)(frame + 0x60));
                    FIELD(t, f32, 0xD1C) = (f32)(((v3.x + v2.x) - t->pos[0]) / 5.0f);
                    FIELD(t, f32, 0xD24) = (f32)(((v3.z + v2.z) - t->pos[2]) / 5.0f);
                    t->unkE = 5;
                    return;
                }
            }
            break;
        case 1:
            t->unk54A |= 1;
            t->unkE--;
            if (((s16)(t->unkE)) >= 0) {
                t->pos[0] += FIELD(t, f32, 0xD1C);
                t->pos[2] += FIELD(t, f32, 0xD24);
            }
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                t->act[2] += 1;
                return;
            }
            break;
        case 2:
            t->act[2] = temp_a1 + 1;
            t->unkE = (s16)(0x10 / (s32)D_0023BF7C);
            FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006D6320, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)D_006D6320.z;
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
            FIELD(t, f32, 0xD1C) = (f32)(v.x / (f32)t->unkE);
            FIELD(t, f32, 0xD24) = (f32)(v.z / (f32)t->unkE);
            FIELD(t, f32, 0xD20) = (f32)(((FIELD(t, f32, 0x184) - 135.0f) - t->pos[1]) / (f32)t->unkE);
            func_0057DE60(t, 0x12, 0.0f);
            return;
        case 3:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                if (t->hp > 0) {
                    func_0057D650(t, 1, 3);
                } else {
                    func_0057D650(t, 3, 2);
                }
            }
            t->unkE--;
            if (((s16)(t->unkE)) >= 0) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->pushA.unk2[0xA]));
            }
            break;
        }
    }
}
#endif
#endif

/* Reaches for them with attack `kind`, and goes on to step `held` if it has them; else not again for a while. */
#define REACHES(t, motion, kind, held, wait) \
    if ((t)->target == NULL) { \
        return; \
    } \
    (t)->unkBA5 = 1; \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        HURT(t) &= ~1; \
        func_0057DE60(t, motion, 0.0f); \
        (t)->unkB1E = 0; \
        func_005A9960(t, kind, 1); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_0057D650(t, 1, 3); \
        } else if ((t)->unkB1E == 1 && func_00579C10(t) != 0) { \
            F2_ONLY((t)->unkC94 |= 0x2000;) \
            func_0057D650(t, 2, held); \
        } \
        break; \
    } \
    if ((t)->act[0] != 2) { \
        (t)->unkC = (wait) / SKIP; \
    }

/* It has them: four rounds, then it is over with them (motion + 1); they get loose (+ 2), or it is hit (+ 3). */
#define HOLDS(t, who, motion, ofs, down, wait) \
    switch ((t)->act[2]) { \
    case 0: { \
        Vec3 v; \
\
        (t)->act[2]++; \
        func_0057DE60(t, motion, 0.0f); \
        func_0055C4E0(t); \
        v = ofs; \
        func_00191590(&v.x, RAD((t)->rot[1])); \
        (t)->pos[0] = who->unk38[0] + v.x; \
        (t)->pos[2] = who->unk38[2] + v.z; \
        (t)->unkE = 4; \
        break; \
    } \
    case 1: \
        if ((t)->unkB1E == 6) { \
            (t)->act[2] = 4; \
            func_0057DE60(t, motion + 3, 10.0f); \
        } else if ((t)->unkB1E == 4 || who->unk54F != 0xB0) { \
            (t)->act[2] = 3; \
            func_0057DE60(t, motion + 2, 0.0f); \
        } else if (func_0055C030(t, 1.0f) == 2) { \
            (t)->unkE--; \
            if ((t)->unkE <= 0) { \
                (t)->act[2] = 2; \
                who->unkB1E = 0x63; \
            } \
        } \
        break; \
    case 2: \
        (t)->act[2]++; \
        func_0057DE60(t, motion + 1, 0.0f); \
        break; \
    case 3: \
        if (ENDED(t, 1.0f)) { \
            func_0057D650(t, 1, 3); \
        } \
        break; \
    case 4: \
        if (ENDED(t, 1.0f)) { \
            func_0057D650(t, 4, down); \
        } \
        break; \
    } \
    if ((t)->act[0] != 2) { \
        (t)->unkC = (wait) / SKIP; \
    }

/* 3: goes to swallow them, */
void func_0057B830(Thing *t) {
    REACHES(t, 0x13, 0x68, 4, 360)
}

/* 4: and does. */
void func_0057B950(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057B950(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    t->unk54A |= 0xC;
    HOLDS(t, who, 0x14, D_006D6330, 1, 360)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057B950(Thing *t) {
    Vec3 v;
    u8 temp_a2;
    u8 temp_v1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unk54A |= 0xC;
        t->unkC94 |= 0x2000;
        temp_a2 = t->act[2];
        switch (temp_a2) {
        case 0:
            t->act[2] = temp_a2 + 1;
            func_0057DE60(t, 0x14, 0.0f);
            func_0055C4E0(t);
            FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006D6330, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)D_006D6330.z;
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
            t->pos[0] = FIELD(temp_s0, f32, 0x38) + v.x;
            t->pos[2] = FIELD(temp_s0, f32, 0x40) + v.z;
            t->unkE = 4;
            break;
        case 1:
            temp_v1 = t->unkB1E;
            if (temp_v1 == 6) {
                t->act[2] = 4;
                func_0057DE60(t, 0x17, 10.0f);
            } else if (temp_v1 != 4) {
                if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                    goto block_13;
                }
                if (((s8)(func_0055C030(t, 1.0f))) == 2) {
                    t->unkE--;
                    if (((s16)(t->unkE)) <= 0) {
                        t->act[2] += 1;
                        FIELD(temp_s0, s8, 0xB36) = 0x63;
                    }
                }
            } else {
block_13:
                t->act[2] = 3;
                func_0057DE60(t, 0x16, 0.0f);
            }
            break;
        case 2:
            t->act[2] = temp_a2 + 1;
            func_0057DE60(t, 0x15, 0.0f);
            break;
        case 3:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                func_0057D650(t, 1, 3);
            }
            break;
        case 4:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                func_0057D650(t, 4, 1);
            }
            break;
        }
        if (t->act[0] != 2) {
            t->unkC = (s16)(0x168 / (s32)D_0023BF7C);
        }
    }
}
#endif
#endif

/* 5: goes to bite them in the water, */
void func_0057BBC0(Thing *t) {
    REACHES(t, 0x18, 0x69, 6, 180)
}

/* 6: and does. */
void func_0057BCE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057BCE0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    t->unk54A |= 0xC;
    t->unkBA5 = 1;
    HOLDS(t, who, 0x19, D_006D6340, 7, 180)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057BCE0(Thing *t) {
    Vec3 v;
    u8 temp_a2;
    u8 temp_v1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unk54A |= 0xC;
        t->unkBA5 = 1;
        t->unkC94 |= 0x2000;
        temp_a2 = t->act[2];
        switch (temp_a2) {
        case 0:
            t->act[2] = temp_a2 + 1;
            func_0057DE60(t, 0x19, 0.0f);
            func_0055C4E0(t);
            FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006D6340, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)D_006D6340.z;
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
            t->pos[0] = FIELD(temp_s0, f32, 0x38) + v.x;
            t->pos[2] = FIELD(temp_s0, f32, 0x40) + v.z;
            t->unkE = 4;
            break;
        case 1:
            temp_v1 = t->unkB1E;
            if (temp_v1 == 6) {
                t->act[2] = 4;
                func_0057DE60(t, 0x1C, 10.0f);
            } else if (temp_v1 != 4) {
                if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                    goto block_13;
                }
                if (((s8)(func_0055C030(t, 1.0f))) == 2) {
                    t->unkE--;
                    if (((s16)(t->unkE)) <= 0) {
                        t->act[2] = 2;
                        FIELD(temp_s0, s8, 0xB36) = 0x63;
                    }
                }
            } else {
block_13:
                t->act[2] = 3;
                func_0057DE60(t, 0x1B, 0.0f);
            }
            break;
        case 2:
            t->act[2] = temp_a2 + 1;
            func_0057DE60(t, 0x1A, 0.0f);
            break;
        case 3:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                func_0057D650(t, 1, 3);
            }
            break;
        case 4:
            if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                func_0057D650(t, 4, 7);
            }
            break;
        }
        if (t->act[0] != 2) {
            t->unkC = (s16)(0xB4 / (s32)D_0023BF7C);
        }
    }
}
#endif
#endif

/* 7: a claw. */
void func_0057BF50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= ~1;
        func_0057DE60(t, 16, 0.0f);
        func_005A9960(t, 0x6A, 1);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_0057D650(t, 1, 3);
        }
        break;
    }
}

/* ---- 3: hit ---- */

#ifndef VERSION_F2
void func_0057BFF0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006D62A0[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057BFF0(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    *(D_0071A075 + (t->set * 0x60)) |= 0x10;
    D_006D62A0[t->act[1]]((Thing *)t);
}
#endif

/* 0: a little, 1: more, from the front or behind. */
void func_0057C040(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (IN_WATER(t) != 0) {
            func_0057DE60(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            func_0057DE60(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_0057D340(t);
        }
        break;
    }
}

#define FROM_SIDE(t, water, land) \
    if (IN_WATER(t) != 0) { \
        if ((t)->unkB1F == 0) { \
            func_0057DE60(t, water, 0.0f); \
        } else { \
            func_0057DE60(t, (water) + 1, 0.0f); \
        } \
    } else { \
        if ((t)->unkB1F == 0) { \
            func_0057DE60(t, land, 0.0f); \
        } else { \
            func_0057DE60(t, (land) + 1, 0.0f); \
        } \
    }

void func_0057C0F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FROM_SIDE(t, 0x23, 0x21)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_0057D340(t);
        }
        break;
    }
}

/* 2: off its feet. */
void func_0057C1D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FROM_SIDE(t, 0x27, 0x25)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                if (IN_WATER(t) != 0) {
                    func_0057D650(t, 4, 6);
                } else if (t->unkB1F == 0) {
                    func_0057D650(t, 4, 0);
                } else {
                    func_0057D650(t, 4, 3);
                }
            } else {
                if (IN_WATER(t) != 0) {
                    func_0057D650(t, 4, 8);
                } else if (t->unkB1F == 0) {
                    func_0057D650(t, 4, 2);
                } else {
                    func_0057D650(t, 4, 5);
                }
            }
        } else if (!(t->layers[0].unk0 <= 30.0f)) {
            func_0057E760(t, 1);
        }
        break;
    }
}

/* 3: in the middle of a leap: it falls. */
void func_0057C390(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0057C390(Thing *t) {
    DrawObjFull *who = t->unk11C;
    f32 away[4];
    f32 len;
    f32 floor;
    f32 water;
    Vec3 v;

    if (who == NULL) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->rot[1] = func_00579590(t, who->kind);
        t->pos[1] += 70.0f;
        func_00340410(away, t->pos, who->unk38);
        away[1] = 0.0f;
        len = func_00191690(away);
        if (len != 0.0f) {
            func_003405D0(10.0f / len, away, away);
        } else {
            away[2] = 0.0f;
            away[0] = 0.0f;
        }
        *(Vec3 *)WORK(t)->vel = *(Vec3 *)away;
        t->unkD0 = SKIP;
        t->unk12 = 10;
        func_0057DE60(t, 0x29, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        floor = t->unk170;
        if (IN_WATER(t) != 0) {
            water = SURFACE(t) - UNDER;
            if (t->unk174 == 0xFF || floor < water) {
                floor = water;
            }
        }
        WORK(t)->vel[1] -= t->unkD0;
        if (--t->unk12 > 0) {
            func_003404F0(t->pos, t->pos, WORK(t)->vel);
        } else {
            t->pos[1] += WORK(t)->vel[1];
        }
        if (!(floor < t->pos[1] + ROOT(t)[1])) {
            if (IN_WATER(t) != 0) {
                t->act[2] = 3;
                if (t->hp > 0) {
                    v = D_006D6350;
                    t->pos[1] = floor - 15.0f;
                    t->unkE = 16 / SKIP;
                    func_00191590(&v.x, RAD(t->rot[1]));
                    WORK(t)->vel[0] = v.x / t->unkE;
                    WORK(t)->vel[2] = v.z / t->unkE;
                    WORK(t)->vel[1] = (SURFACE(t) - UNDER - t->pos[1]) / t->unkE;
                    func_0057DE60(t, 0x2B, 0.0f);
                } else {
                    t->pos[1] = floor;
                    func_0057DE60(t, 0x33, 142.0f);
                }
            } else {
                t->act[2] = 2;
                t->pos[1] = floor;
                func_0057DE60(t, 0x2A, 0.0f);
            }
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_0057D650(t, 4, 0);
            } else {
                func_0057D650(t, 4, 2);
            }
        }
        func_0057E760(t, 1);
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_0057D650(t, 1, 0);
            } else {
                func_0057D650(t, 4, 6);
            }
        }
        if (t->hp > 0) {
            if (--t->unkE > 0) {
                func_003404F0(t->pos, t->pos, WORK(t)->vel);
            }
        }
        break;
    }
}
#endif

/* ---- 4: down (on its back 0 to 2, on its front 3 to 5, in the water 6 to 8) ---- */

#ifndef VERSION_F2
void func_0057C820(Thing *t) {
    D_006D62B0[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057C820(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    ((s16 (*)(Thing *)) D_006D62B0[t->act[1]])(t);
}
#endif

/* Lies: dead (2), or until unkE is over; then it gets up (`up`). */
#define LIES(t, motion, turn, up) \
    (t)->unkC94 |= 0x201; \
    (t)->unk54A |= 4; \
    if ((t)->hp <= 0) { \
        (t)->unk32 = 0xFF; \
    } \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        turn \
        func_0057DE60(t, motion, 0.0f); \
        func_0055C4E0(t); \
        func_006050D0(t); \
        if ((t)->unkE < 0) { \
            func_00577BC0(t); \
            (t)->act[2] = 2; \
            (t)->hp = 0; \
        } \
        break; \
    case 1: \
        if (--(t)->unkE < 0) { \
            func_0057D650(t, 4, up); \
        } \
        func_0055C030(t, 1.0f); \
        break; \
    case 2: \
        if (D_00386310[(t)->set] == 0xFF) { \
            func_0057D650(t, 4, up); \
        } \
        func_0055C030(t, 1.0f); \
        break; \
    case 5: \
        (t)->act[2] = 2; \
        func_0057DE60(t, motion, 0.0f); \
        func_0055C4E0(t); \
        break; \
    }

#define GETS_UP(t, motion, turn, then) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        turn \
        func_0057DE60(t, motion, 0.0f); \
        D_00386310[(t)->set] = 0xFF; \
        if ((t)->hp <= 0) { \
            (t)->hp = (t)->maxHp; \
        } \
        (t)->unkC2E = 0; \
        D_0071A030[(t)->set].unk45 = 0; \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_0057D340(t); \
        } then \
        break; \
    }

/* Its last. */
#define DIES(t, motion, turn, lies) \
    (t)->unkC94 |= 0x201; \
    (t)->unk54A |= 4; \
    (t)->unk32 = 0xFF; \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        (t)->hp = 0; \
        turn \
        func_0057DE60(t, motion, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            func_0057D650(t, 4, lies); \
        } \
        break; \
    }

/* After a motion that left it the other way round. */
#define ROUND_IF(t, c) \
    if (c) { \
        (t)->rot[1] += -0x8000; \
    }
#define LEANS_BACK(t) else if (!((t)->layers[0].unk0 <= 80.0f)) { \
        how = 2; \
    }

/* 0 */
#ifndef VERSION_F2
void func_0057C840(Thing *t) {
    LIES(t, 0x2C, ROUND_IF(t, t->unk520 == 0x25 || t->unk520 == 0x2A), 1)
    func_0057E760(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057C840(Thing *t) {
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    temp_v1 = t->act[2];
    if (temp_v1 != 5) {
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {

            } else {
                t->act[2] = temp_v1 + 1;
                temp_v1_2 = t->unk520;
                if ((temp_v1_2 == 0x25) || (temp_v1_2 == 0x2A)) {
                    t->rot[1] -= 0x8000;
                }
                func_0057DE60(t, 0x2C, 0.0f);
                func_0055C4E0(t);
                func_006050D0(t);
            }
        } else {
            temp_v0 = t->unkE - 1;
            t->unkE = temp_v0;
            if (((s16)(temp_v0)) < 0) {
                func_0057D650(t, 4U, 1U);
            }
            func_0055C030(t, 1.0f);
        }
    } else {
        t->act[2] = 1;
        func_0057DE60(t, 0x2C, 0.0f);
        func_0055C4E0(t);
    }
    func_0057E760(t, 0);
}
#endif

/* 1 */
void func_0057C9E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057C9E0(Thing *t) {
    s32 how = 0;

    GETS_UP(t, 0x2E, ROUND_IF(t, t->unk520 == 0x2C), LEANS_BACK(t))
    func_0057E760(t, how);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057C9E0(Thing *t) {
    s32 var_s0;
    s32 temp_v1;

    temp_v1 = t->act[2];
    var_s0 = 0;
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {

        } else {
            t->act[2] = temp_v1 + 1;
            if (t->unk520 == 0x2C) {
                t->rot[1] -= 0x8000;
            }
            func_0057DE60(t, 0x2E, 0.0f);
            if (t->hp <= 0) {
                t->hp = t->maxHp;
                func_00576690(t, 8);
            }
            D_00386310[t->set] = 0xFF;
            t->unkC2E = 0;
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        }
    } else if (((s8)(func_0055C030(t, 1.0f))) > 0) {
        func_0057D340(t);
    } else if (!(t->layers[0].unk0 <= 80.0f)) {
        var_s0 = 2;
    }
    func_0057E760(t, var_s0);
}
#endif
#endif

/* 2 */
#ifndef VERSION_F2
void func_0057CB10(Thing *t) {
    DIES(t, 0x2D, ROUND_IF(t, t->unk520 == 0x25 || t->unk520 == 0x2A), 0)
    func_0057E760(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A074[][0x60];

void func_0057CB10(Thing *t) {
    s32 temp_v1_2;
    s32 temp_s1;
    s32 temp_v1;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    temp_v1 = t->act[2];
    if (temp_v1 != 5) {
        if (temp_v1 != 2) {
            if (temp_v1 != 1) {
                if (temp_v1 != 0) {

                } else {
                    t->act[2] = temp_v1 + 1;
                    t->hp = 0;
                    temp_v1_2 = t->unk520;
                    if ((temp_v1_2 == 0x25) || (temp_v1_2 == 0x2A)) {
                        t->rot[1] -= 0x8000;
                    }
                    func_0057DE60(t, 0x2D, 0.0f);
                    func_006050D0(t);
                }
            } else if (((s8)(func_0055C030(t, 1.0f))) > 0) {
                t->act[2] += 1;
                func_0057DE60(t, 0x2C, 0.0f);
                func_0055C4E0(t);
            }
        } else {
            if (*D_0071A074[t->set] != 2) {
                temp_s1 = D_0048BF60.unk1D;
                if ((temp_s1 == func_001AF440((s32) t->scenario)) && (D_00386310[t->set] == 0xFF)) {
                    func_0057D650(t, 4U, 1U);
                }
            }
            func_0055C030(t, 1.0f);
        }
    } else {
        t->act[2] = 2;
        func_0057DE60(t, 0x2C, 0.0f);
        func_0055C4E0(t);
    }
    func_0057E760(t, 0);
}
#endif

/* 3 */
#ifndef VERSION_F2
void func_0057CBF0(Thing *t) {
    LIES(t, 0x2F, , 4)
    func_0057E760(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057CBF0(Thing *t) {
    s32 temp_v0;
    s32 temp_v1;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    temp_v1 = t->act[2];
    if (temp_v1 != 5) {
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {

            } else {
                t->act[2] = temp_v1 + 1;
                func_0057DE60(t, 0x2F, 0.0f);
                func_0055C4E0(t);
                func_006050D0(t);
            }
        } else {
            temp_v0 = t->unkE - 1;
            t->unkE = temp_v0;
            if (((s16)(temp_v0)) < 0) {
                func_0057D650(t, 4U, 4U);
            }
            func_0055C030(t, 1.0f);
        }
    } else {
        t->act[2] = 1;
        func_0057DE60(t, 0x2F, 0.0f);
        func_0055C4E0(t);
    }
    func_0057E760(t, 0);
}
#endif

/* 4 */
void func_0057CD70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057CD70(Thing *t) {
    s32 how = 0;

    GETS_UP(t, 0x31, , LEANS_BACK(t))
    func_0057E760(t, how);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057CD70(Thing *t) {
    s32 var_s0;
    s32 temp_v1;

    temp_v1 = t->act[2];
    var_s0 = 0;
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {

        } else {
            t->act[2] = temp_v1 + 1;
            func_0057DE60(t, 0x31, 0.0f);
            if (t->hp <= 0) {
                t->hp = t->maxHp;
                func_00576690(t, 8);
            }
            D_00386310[t->set] = 0xFF;
            t->unkC2E = 0;
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        }
    } else if (((s8)(func_0055C030(t, 1.0f))) > 0) {
        func_0057D340(t);
    } else if (!(t->layers[0].unk0 <= 80.0f)) {
        var_s0 = 2;
    }
    func_0057E760(t, var_s0);
}
#endif
#endif

/* 5 */
void func_0057CE80(Thing *t) {
    DIES(t, 0x30, , 3)
    func_0057E760(t, 0);
}

/* 6 */
#ifndef VERSION_F2
void func_0057CF30(Thing *t) {
    LIES(t, 0x32, ROUND_IF(t, t->unk520 == 0x28), 7)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057CF30(Thing *t) {
    s32 temp_v0;
    s32 temp_a1;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    temp_a1 = t->act[2];
    if (temp_a1 != 5) {
        if (temp_a1 != 1) {
            if (temp_a1 != 0) {
                return;
            }
            t->act[2] = temp_a1 + 1;
            if (t->unk520 == 0x28) {
                t->rot[1] -= 0x8000;
            }
            func_0057DE60(t, 0x32, 0.0f);
            func_0055C4E0(t);
            func_006050D0(t);
            return;
        }
        temp_v0 = t->unkE - 1;
        t->unkE = temp_v0;
        if (((s16)(temp_v0)) < 0) {
            func_0057D650(t, 4U, 7U);
        }
        func_0055C030(t, 1.0f);
        return;
    }
    t->act[2] = 1;
    func_0057DE60(t, 0x32, 0.0f);
    func_0055C4E0(t);
}
#endif

/* 7 */
#ifndef VERSION_F2
void func_0057D0C0(Thing *t) {
    GETS_UP(t, 0x34, , )
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057D0C0(Thing *t) {
    s32 temp_a1;

    temp_a1 = t->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        t->act[2] = temp_a1 + 1;
        func_0057DE60(t, 0x34, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            func_00576690(t, 8);
        }
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        return;
    }
    if (((s8)(func_0055C030(t, 1.0f))) > 0) {
        func_0057D340(t);
    }
}
#endif

/* 8 */
void func_0057D190(Thing *t) {
    DIES(t, 0x33, , 6)
}

/* ---- what comes next ---- */

/* Nobody there: waits after a walk, mostly walks after waiting. */
#ifndef VERSION_F2
void func_0057D240(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (IN_WATER(t) != 0) {
            if (RANDOM(10) < 3) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        } else {
            if (RANDOM(10) <= 0) {
                t->unkBA0 = 0;
            } else {
                t->unkBA0 = 1;
            }
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0057D780(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057D240(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if ((t->act[0] == 1) && (t->act[1] == 0)) {
        if (t->pad178[0x10] != 0) {
            if (((s32) (func_001ADEF0(1) & 0xFFFF) % 10) < 3) {
                goto block_9;
            }
            t->act[1] = 1;
        } else {
            if (((s32) (func_001ADEF0(1) & 0xFFFF) % 10) <= 0) {
                goto block_9;
            }
            t->act[1] = 1;
        }
    } else {
block_9:
        t->act[1] = 0;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}
#endif

/* Being held, or the like: not to be caught. */
#define CAUGHT(o) ((o)->unkBA0 & GAME(0x800000, 0x2000))
#define SAFE(o)   ((o)->unkBA0 & GAME(0x2000000, 0x8000))
#define NOTICES(t) (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])

/* Someone is: by where they are, and what both are in. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057D340(Thing *t) {
    DrawObjFull *who = t->target;
    f32 up;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (NOTICES(t) < 0xFA) {
        t->unk10 = 0;
        func_0057D240(t);
        return;
    }
    if (func_0057E3E0(t) != 0) {
        return;
    }
    switch (func_00575E40(t, 0x3FFC, 0x11, 120.0f)) {
    case 1:
        ACT12(t, 1, 4)
        break;
    case 2:
        ACT12(t, 1, 3)
        break;
    case 3:
        t->act[0] = 1;
        if (t->unkBD4 < 120.0f) {
            t->act[1] = 3;
        } else {
            t->act[1] = 4;
        }
        break;
    case 4:
        if (IN_WATER(t) != 0) {
            if (t->unkC <= 0 && !CAUGHT(who) && IN_WATER(who) != 0) {
                ACT12(t, 2, 5)
            } else {
                ACT12(t, 1, 3)
            }
        } else {
            up = who->unk38[1] - t->pos[1];
            if (t->unkC <= 0 && FIELD(who, s16, 0x546) / 4 >= FIELD(who, s16, 0x544) && func_00191A70(up) < 20.0f
                && !CAUGHT(who) && func_00579C60(t) != 0) {
                ACT12(t, 2, 3)
            } else if (t->unkBD4 < 120.0f && (who->unk54F == 0x31 || func_00191A70(up) < 110.0f)) {
                ACT12(t, 2, 7)
            } else {
                ACT12(t, 1, 3)
            }
        }
        break;
    default:
        ACT12(t, 1, 3)
        break;
    }
    if (t->act[0] == 1 && t->unkBD4 < 200.0f && (t->unkBD8 < -0x3000 || t->unkBD8 > 0x3000)) {
        t->act[3] = t->act[1];
        t->act[1] = 5;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057D340(Thing *t) {
    f32 temp_f20;
    s16 temp_v1_2;
    s16 temp_v1_3;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
            t->unk10 = 0;
            func_0057D240(t);
            return;
        }
        if (func_0057E3E0(t) == 0) {
            switch (((s8)(func_00575E40(t, 0x3FFC, 0x11, 120.0f)))) {
            default:
                t->act[0] = 1;
                t->act[1] = 3;
                break;
            case 1:
                t->act[0] = 1;
                t->act[1] = 4;
                break;
            case 3:
                t->act[0] = 1;
                if (t->unkBD4 < 120.0f) {
                    t->act[1] = 3;
                    break;
                }
                t->act[1] = 4;
                break;
            case 4:
                if (t->pad178[0x10] != 0) {
                    if (t->unkC <= 0) {
                        if ((((s8)(func_00579C60(t))) != 0) && (FIELD(temp_s0, u8, 0x188) != 0)) {
                            t->act[0] = 2;
                            t->act[1] = 5;
                        } else {
                            goto block_18;
                        }
                    } else {
block_18:
                        t->act[0] = 1;
                        t->act[1] = 3;
                    }
                } else {
                    temp_f20 = FIELD(temp_s0, f32, 0x3C) - t->pos[1];
                    if ((t->unkC <= 0) && (((s8)(func_00579C60(t))) != 0)) {
                        temp_v1_2 = FIELD(temp_s0, s16, 0x542);
                        if ((((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 3) >> 2 : temp_v1_2 >> 2) >= FIELD(temp_s0, s16, 0x540)) && (func_00191A70(temp_f20) < 20.0f)) {
                            t->act[0] = 2;
                            t->act[1] = 3;
                        } else {
                            goto block_26;
                        }
                    } else {
block_26:
                        if (t->unkBD4 < 120.0f) {
                            if (FIELD(temp_s0, u8, 0x54B) != 0x31) {
                                if (func_00191A70(temp_f20) < 110.0f) {
                                    goto block_30;
                                }
                                goto block_32;
                            }
block_30:
                            t->act[0] = 2;
                            t->act[1] = 7;
                        } else {
block_32:
                            t->act[0] = 1;
                            t->act[1] = 3;
                        }
                    }
                }
                break;
            }
            if (t->act[0] == 1) {
                if ((t->unkBD4 < 200.0f) && ((temp_v1_3 = t->unkBD8, ((temp_v1_3 < -0x3000) != 0)) || (temp_v1_3 >= 0x3001))) {
                    t->act[3] = t->act[1];
                    t->act[1] = 5;
                }
            }
            func_0057D780(t);
            t->unkC36 = 1;
        }
    }
}
#endif
#endif

/* Action act, step `step`. */
void func_0057D650(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Which of two ways it does it. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057D6A0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->act[3] = rnd() & 1;
            break;
        case 2:
            t->act[3] = rnd() & 1;
            break;
        case 6:
        case 7:
            t->act[3] = rnd() & 1;
            break;
        }
        break;
    case 3:
        switch (t->act[1]) {
        case 0:
            t->act[3] = rnd() & 1;
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057D6A0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
            break;
        case 6:
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
            break;
        case 2:
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
            break;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
        }
        break;
    }
}
#endif
#endif

#define WAITS(t, least, more) (t)->unkE = (RANDOM(more) + (least)) / SKIP;

/* How long it takes. */
#ifdef NON_MATCHING   /* first draft */
void func_0057D780(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = (rnd() & 1) + 1;
            break;
        case 1:
            WAITS(t, 300, 300)
            break;
        case 2:
        case 5:
            WAITS(t, 60, 120)
            break;
        case 4:
            WAITS(t, 120, 180)
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 0:
        case 3:
        case 6:
            if (t->hp > 0) {
                t->unkE = func_00603260(t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
            break;
        }
        break;
    }
    func_0057D6A0(t);
}
#endif

/* Hit: it is pushed, no more. */
#define PUSHED(t) \
    func_005777B0(D_0023A830, WORK(t)); \
    return 2;

/* The wound, and what it does: 1 a new action, 2 a push. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0057D920(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s8 how;

    t->unk11C = who;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        who->unkB1E = 6;
    }
    t->unkB1F = (u16)(func_005795F0(t, who->kind) + 0x4000) >> 15;
    D_006F74F0[t->pad140[1]](t, 0x17);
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
    if (how != 0) {
        t->pad140[0] = 2;
    }
    ACT_WAS(t)
    if (t->hp > 0) {
        func_006057B0(t, t->unkC24);
    }
    switch (t->act[0]) {
    default:
        if (t->act[1] == 6 || t->act[1] == 7) {
            ACT12(t, 3, 3)
        } else {
            t->act[0] = 3;
            t->act[1] = t->pad140[0];
        }
        break;
    case 2:
        HURT(t) |= 1;
        switch (t->act[1]) {
        case 2:
        case 4:
        case 6:
            if (t->act[2] < 2) {    /* (it lets go of who it holds) */
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, u8, 0xB1E) = 6;
                }
                t->unkB1E = 6;
                func_00635610(t);
                return 0;
            }
            PUSHED(t)
        case 0:
            ACT12(t, 3, 3)
            break;
        default:
            t->act[0] = 3;
            t->act[1] = t->pad140[0];
            break;
        }
        break;
    case 3:
        if (how != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            ACT12(t, 3, 2)
            break;
        }
        PUSHED(t)
    case 4:
        if (how == 1 && (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6)) {
            t->act[0] = 4;
            t->act[1] += 2;
            break;
        }
        if (how == 1 && (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7)) {
            ACT12(t, 3, 2)
            break;
        }
        PUSHED(t)
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* ---- how it moves ---- */

/* The motion's step, for this frame: larger in a leap. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057DC60(Thing *t) {
    LeapSizes k = D_006D6360;
    f32 m[16];
    f32 s[16];

    func_0018F7C0(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->act[0] == 1 && t->act[1] == 6) {
        func_0018F830(1.0f, k.v[t->unkC37][0], k.v[t->unkC37][1], s);
        func_00190DB0(m, s);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        func_0018F830(1.0f, 2.5f, 1.0f, s);
        func_00190DB0(m, s);
    } else if (t->act[0] == 2 && t->act[1] == 0) {
        func_0018F830(1.0f, t->unkC40, 1.0f, s);
        func_00190DB0(m, s);
    } else if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], t->scale[1], t->scale[2], s);
        func_00190DB0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(t->unkC0, ROOT(t), m);
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    vec_add(t->pos, t->unkC0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057DC60(Thing *t) {
    u8 frame[0xD0];
    u128 *var_a0;
    s32 var_v1;
    u8 *var_a1;
    u8 temp_a0;

    u8 *temp_v0;

    var_a1 = (u8 *)&D_006D6360;
    var_v1 = 3;
    var_a0 = (u128 *)(frame + 0xA0);
    do {
        var_v1 -= 1;
        *var_a0 = FIELD(var_a1, u128, 0);
        var_a1 += 0x10;
        var_a0 = (u128 *)((u8 *)var_a0 + 0x10);
    } while (var_v1 > 0);
    func_0018F7C0((f32 *)(frame + 0x60));
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x60));
    temp_a0 = t->act[0];
    if (temp_a0 == 1) {
        if (t->act[1] == 6) {
            temp_v0 = (u8 *)((t->unkC37 * 8) + (s32)frame);
            func_0018F830(1.0f, FIELD(temp_v0, f32, 0xA0), FIELD(temp_v0, f32, 0xA4), (f32 *)(frame + 0x20));
            func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
        } else {
            goto block_6;
        }
    } else {
block_6:
        if ((temp_a0 == 2) && (t->act[1] == 0)) {
            func_0018F830(1.0f, t->unkC40, 1.0f, (f32 *)(frame + 0x20));
            func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
        } else if (!(t->unk54A & 8)) {
            func_0018F830(t->scale[0], t->scale[1], t->scale[2], (f32 *)(frame + 0x20));
            func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
        }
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

/* Starts a motion, with the blend that fits. */
#ifdef NON_MATCHING   /* first draft */
void func_0057DE60(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 was = t->unk520;

    if (was == motion) {
        func_0055C030(t, 1.0f);
        return;
    }
    switch (t->act[0]) {
    case 1:
        if (was == 14 && motion == 3) {
            blend = -10.0f;
        } else if (was == 5 && motion == 3) {
            blend = -20.0f;
        } else if (motion == 3 && (was == 9 || was == 10)) {
            blend = 20.0f;
        } else if (was == 3 && (motion == 9 || motion == 10)) {
            blend = 20.0f;
        } else if (was == 3 && motion == 11) {
            blend = -10.0f;
        } else if (motion != 13 && motion != 14) {
            blend = 10.0f;
        }
        break;
    case 2:
        if (motion == 0x1B || motion == 0x16 || motion == 0x17 || motion == 0x1C) {
            blend = -4.0f;
        } else if (motion == 0x11) {
            blend = -14.0f;
            func_0055C520(t);
        } else if (motion == 0x12) {
            blend = -16.0f;
            func_0055C520(t);
        }
        break;
    case 3:
        if (t->act[1] == 3) {
            if (motion == 0x2B) {
                blend = -16.0f;
                func_0055C520(t);
            } else if (was == 0x29 && motion == 0x33) {
                blend = 10.0f;
            }
        }
        break;
    }
    func_00578150(t, motion, start, blend);
}
#endif

/* The motion it starts with. */
#ifdef NON_MATCHING   /* first draft */
void func_0057E0C0(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            func_00578150(t, 0x2C, 0.0f, 0.0f);
            break;
        case 3:
            func_00578150(t, 0x2F, 0.0f, 0.0f);
            break;
        case 6:
            func_00578150(t, 0x32, 0.0f, 0.0f);
            break;
        default:
            if (IN_WATER(t) != 0) {
                func_00578150(t, 0x32, 0.0f, 0.0f);
            } else {
                func_00578150(t, 0x2C, 0.0f, 0.0f);
            }
            break;
        }
    } else {
        if (IN_WATER(t) != 0) {
            func_00578150(t, 3, 0.0f, 0.0f);
        } else {
            func_00578150(t, 0, 0.0f, 0.0f);
        }
    }
    func_0055C4E0(t);
}
#endif

/* Whether it is in the water: it swims a little under the surface. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057E1E0(Thing *t) {
    u8 kind;
    f32 up[3];

    if (t->act[0] == 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[2] != 0) {
        return;
    }
    t->unk170 = func_005E5B40(t->pos, &t->unk174, 0xFF);
    *(Vec3 *)up = *(Vec3 *)t->pos;
    up[1] += 500.0f;
    SURFACE(t) = func_005E5B40(up, &kind, 0x81);
    if (kind == 0x81 && t->unk174 == 3) {
        t->unkBA5 = 1;
        IN_WATER(t) = 1;
        if (t->act[0] == 1) {
            switch (t->act[1]) {
            case 6:
                return;
            case 7:
                return;
            }
        }
        if (t->act[0] == 3 && t->act[1] == 3) {
            return;
        }
        t->pos[1] = SURFACE(t) - UNDER;
        t->shadow = 0;
        t->unkC38 = 0x81;
    } else if ((kind != 0x81 && t->unk174 == 3) || t->unk174 == 0xFF) {
        t->unkBA5 = 1;
        t->pos[1] = WORK(t)->was;
    } else {
        IN_WATER(t) = 0;
        t->shadow = 1;
        t->unkC38 = 0;
    }
    t->unkC70 = *D_0023AB70[IN_WATER(t)];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057E1E0(Thing *t) {
    u8 frame[0x30];
    Vec3 v;
    Vec4f *temp_v1;

    if ((t->act[0] != 0) && ((t->act[0] != 2) || (t->act[2] == 0))) {
        t->unk170 = func_005E5B40(t->pos, &t->unk174, 0xFF);
        FIELD(&v.x, f32, 0) = t->pos[0];
        FIELD(&v.x, f32, 4) = (f32)t->pos[1];
        FIELD(&v.x, f32, 8) = (f32)t->pos[2];
        v.y += 500.0f;
        FIELD(t, f32, 0x184) = func_005E5B40(&v.x, (frame + 0x2F), 0x81);
        if (FIELD(frame, u8, 0x2F) == 0x81) {
            if (t->unk174 == 3) {
                t->unkBA5 = 1;
                t->pad178[0x10] = 1;
                if (t->act[0] == 1) {
                    if (t->act[1] != 6) {
                        goto block_8;
                    }
                } else {
block_8:
                    if ((t->act[0] != 3) || (t->act[1] != 3)) {
                        t->pos[1] = FIELD(t, f32, 0x184) - 135.0f;
                        t->shadow = 0;
                        t->unkC38 = 0x81;
                        goto block_18;
                    }
                }
            } else {
                goto block_12;
            }
        } else {
block_12:
            if ((FIELD(frame, u8, 0x2F) == 0x81) || (t->unk174 != 3)) {
                if (t->unk174 == 0xFF) {
                    goto block_16;
                }
                t->pad178[0x10] = 0;
                t->shadow = 1;
                t->unkC38 = 0;
            } else {
block_16:
                t->unkBA5 = 1;
                t->pos[1] = FIELD(t, f32, 0xD18);
            }
block_18:
            temp_v1 = D_0023AB70[t->pad178[0x10]];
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
        }
    }
}
#endif
#endif

/* One of the two in the water and the other not: from there, or a leap to where they are. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0057E3E0(Thing *t) {
    DrawObjFull *who = t->target;
    s32 r = 0;
    s8 where;
    s8 low;
    f32 up;
    s32 kind;
    f32 at[3];

    if (who == NULL) {
        return 0;
    }
    if (t->unkBD8 > 0x4000 || t->unkBD8 < -0x4000) {
        return 0;
    }
    if (who->unk54F == 0x31) {
        where = 2;
    } else if (IN_WATER(who) != 0 && FIELD(who, u8, 0x174) == 3) {
        where = 1;
    } else {
        where = 0;
    }
    if (IN_WATER(t) != 0 && where != 1) {
        if (t->unkBD4 < 200.0f) {
            low = 0;
            up = who->unk38[1] - SURFACE(t);
            if (SAFE(who)) {
                return 0;
            }
            if (ROOM5(6)) {
                low = 1;
            }
            if (ROOM5(10)) {
                func_0057D650(t, 2, 0);
                r = 1;
            } else if (!(up <= 50.0f) && low == 0) {
                func_0057D650(t, 2, 0);
                r = 1;
            } else if (up < 50.0f && !CAUGHT(who)) {
                func_0057D650(t, 2, 1);
                r = 1;
            }
        } else if (t->unk10 > 360 / SKIP) {
            func_0057D650(t, 1, 6);
            r = 1;
        }
    } else if (IN_WATER(t) == 0 && where == 1) {
        if (t->unkBD8 < 0x2000 && t->unkBD8 > -0x2000) {
            *(Vec3 *)at = *(Vec3 *)who->unk38;
            at[1] = t->pos[1];
            func_00549860(t->pos, at, 0x20FFFF, 0, &kind);
            if (kind & 0x848) {
                func_0057D650(t, 1, 6);
                r = 1;
            }
        }
    } else if (IN_WATER(t) == 0) {
        if (t->unk10 > 120 / SKIP && !(t->unkBD4 <= 200.0f) && (rnd() & 1)) {
            func_0057D650(t, 1, 6);
            r = 1;
        }
    } else if (IN_WATER(t) == 0 && where == 0) {    /* (never) */
        if (FIELD(t, u8, 0x16C) != 0 && !(func_00191A70(who->unk38[1] - t->pos[1]) < 50.0f) && t->unkBD8 < 0x2000
            && t->unkBD8 > -0x2000) {
            func_0057D650(t, 1, 6);
            r = 1;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0057E3E0(Thing *t) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_v0;
    s64 var_a4;
    s32 temp_a0;
    u8 *temp_a3;

    temp_a3 = t->target;
    var_s0 = 0;
    if (temp_a3 == NULL) {
        return 0;
    }
    temp_a2 = t->unkBD8;
    if ((temp_a2 >= 0x4001) || (temp_a2 < -0x4000)) {
        return 0;
    }
    var_a4 = 2;
    if (FIELD(temp_a3, u8, 0x54B) == 0x31) {

    } else {
        var_a4 = 0;
        if ((FIELD(temp_a3, u8, 0x188) != 0) && (FIELD(temp_a3, u8, 0x174) == 3)) {
            var_a4 = 1;
        }
    }
    temp_a0 = t->pad178[0x10];
    if ((temp_a0 != 0) && (((s8)(var_a4)) != 1)) {
        if (t->unkBD4 < 200.0f) {
            temp_f1 = FIELD(temp_a3, f32, 0x3C) - FIELD(t, f32, 0x184);
            if (FIELD(temp_a3, s32, 0xBB8) & 0x8DC8) {
                return 0;
            }
            if (!(temp_f1 <= 50.0f)) {
                func_0057D650(t, 2U, 0U);
                goto block_40;
            }
            var_v0 = 0;
            if (temp_f1 < 50.0f) {
                if (((s8)(func_00579C60(t))) != 0) {
                    func_0057D650(t, 2U, 1U);
                    goto block_40;
                }
                goto block_41;
            }

            return var_v0;
        }
        if ((0x168 / (s32) D_0023BF7C) < t->unk10) {
            func_0057D650(t, 1U, 6U);
            goto block_40;
        }
        goto block_41;
    }
    if ((temp_a0 == 0) && (((s8)(var_a4)) == 1)) {
        if ((temp_a2 < 0x2000) && (temp_a2 >= -0x1FFF)) {
            FIELD(sp30, f32, 0) = FIELD(temp_a3, f32, 0x38);
            FIELD(sp30, f32, 4) = (f32) FIELD(temp_a3, f32, 0x3C);
            FIELD(sp30, f32, 8) = (f32) FIELD(temp_a3, f32, 0x40);
            sp30[1] = t->pos[1];
            func_00549860(t->pos, sp30, 0x20FFFF, 0, sp3C);
            if (sp3C[0] & 0x48) {
                func_0057D650(t, 1U, 6U);
                goto block_40;
            }
        }
    } else if (temp_a0 == 0) {
        if (((0x78 / (s32) D_0023BF7C) < t->unk10) && !(t->unkBD4 <= 200.0f) && (func_001ADEF0(1) & 0xFFFF & 1)) {
            func_0057D650(t, 1U, 6U);
            goto block_40;
        }
    } else if ((temp_a0 == 0) && (((s8)(var_a4)) == 0) && (t->pad143[0x29] != 0) && !(func_00191A70(FIELD(temp_a3, f32, 0x3C) - t->pos[1]) < 50.0f)) {
        temp_v0 = t->unkBD8;
        if ((temp_v0 < 0x2000) && (temp_v0 >= -0x1FFF)) {
            func_0057D650(t, 1U, 6U);
block_40:
            var_s0 = 1;
        }
    }
block_41:
    var_v0 = var_s0;
    return var_v0;
}
#endif
#endif

/* Lying on stairs, it leans as they do: at once (0), little by little (1), or back up (2). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057E760(Thing *t, s8 how) {
    Vec3 a = D_006D6390;
    Vec3 b = D_006D63A0;
    Vec3 back;
    Vec3 front;
    Vec3 flat;
    u8 kindA, kindB;
    f32 d;
    f32 run;
    f32 r;
    s16 to;

    if (IN_WATER(t) != 0 || (t->act[0] != 3 && t->act[0] != 4)) {
        t->rot[0] = 0;
        return;
    }
    func_00191590(&a.x, RAD(t->rot[1]));
    func_003404F0(&back.x, &a.x, t->pos);
    back.y = func_005E5B40(&back.x, &kindA, 0xFF);
    func_00191590(&b.x, RAD(t->rot[1]));
    func_003404F0(&front.x, &b.x, t->pos);
    front.y = func_005E5B40(&front.x, &kindB, 0xFF);
    if (kindA >= 2 || kindB >= 2) {
        t->rot[0] = 0;
        return;
    }
    d = func_00191A70(back.y - front.y);
    if (kindA != 1 && kindB != 1 && (d < 10.0f || !(d <= 99.0f))) {
        t->rot[0] = 0;
        return;
    }
    flat.x = front.x;
    flat.y = back.y;
    flat.z = front.z;
    run = func_001916E0(&back.x, &flat.x);
    d = func_001916E0(&back.x, &front.x);
    if (d == 0.0f) {
        d = D_00239CE4;
    }
    r = func_00191AD0(run / d);
    if (back.y <= front.y) {
        to = -(s16)ANG(r);
    } else {
        to = ANG(r);
    }
    switch (how) {
    case 1:
        if (back.y < front.y) {
            t->rot[0] -= 200;
            if (t->rot[0] < to) {
                t->rot[0] = to;
            }
        } else if (!(back.y <= front.y)) {
            t->rot[0] += 200;
            if (t->rot[0] > to) {
                t->rot[0] = to;
            }
        } else {
            t->rot[0] = 0;
        }
        break;
    case 2:
        if (back.y < front.y) {
            t->rot[0] += 200;
            if (t->rot[0] > 0) {
                t->rot[0] = 0;
            }
        } else if (!(back.y <= front.y)) {
            t->rot[0] -= 200;
            if (t->rot[0] < 0) {
                t->rot[0] = 0;
            }
        } else {
            t->rot[0] = 0;
        }
        break;
    default:
        t->rot[0] = to;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern Vec3 F2_D_00718590;
extern Vec3 F2_D_007185A0;

void func_0057E760(Thing *t, s8 how) {
    u8 frame[0xB0];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f0;
    s64 temp_a0_2;
    s64 temp_a1;
    s64 var_v1;
    s32 temp_a0;

    FIELD((frame + 0x70), s64, 0) = (s64) FIELD(&F2_D_00718590, s64, 0);
    FIELD((frame + 0x70), f32, 8) = (f32) F2_D_00718590.z;
    FIELD((frame + 0x60), s64, 0) = (s64) FIELD(&F2_D_007185A0, s64, 0);
    FIELD((frame + 0x60), f32, 8) = (f32) F2_D_007185A0.z;
    if (D_00306590.unk1A == 0x1B) {
        if ((t->pad178[0x10] != 0) || ((temp_a0 = t->act[0], (temp_a0 != 3)) && (temp_a0 != 4))) {
            t->rot[0] = 0;
            return;
        }
        func_00191590((f32 *)(frame + 0x70), (D_00239E18 * (f32) (u16) t->rot[1]) / 65536.0f);
        func_003404F0((f32 *)(frame + 0xA0), (const f32 *)((Vec3 *) (frame + 0x70)), (const f32 *)((Vec3 *) t->pos));
        FIELD(frame, Vec3, 0xA0).y = func_005E5B40((f32 *)(frame + 0xA0), (frame + 0xAF), 0xFF);
        func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32) (u16) t->rot[1]) / 65536.0f);
        func_003404F0((f32 *)(frame + 0x90), (const f32 *)((Vec3 *) (frame + 0x60)), (const f32 *)((Vec3 *) t->pos));
        FIELD(frame, Vec3, 0x90).y = func_005E5B40((f32 *)(frame + 0x90), (frame + 0xAE), 0xFF);
        if (((s32) FIELD(frame, u8, 0xAF) >= 2) || ((s32) FIELD(frame, u8, 0xAE) >= 2)) {
            t->rot[0] = 0;
            return;
        }
        temp_f0 = func_00191A70(FIELD(frame, Vec3, 0xA0).y - FIELD(frame, Vec3, 0x90).y);
        if ((FIELD(frame, u8, 0xAF) != 1) && (FIELD(frame, u8, 0xAE) != 1) && ((temp_f0 < 10.0f) || !(temp_f0 <= 99.0f))) {
            t->rot[0] = 0;
            return;
        }
        FIELD(frame, f32, 0x80) = FIELD(frame, f32, 0x90);
        FIELD(frame, f32, 0x84) = FIELD(frame, Vec3, 0xA0).y;
        FIELD(frame, f32, 0x88) = FIELD(frame, Vec3, 0x90).z;
        temp_f20 = func_001916E0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x80));
        var_f0 = func_001916E0((f32 *)(frame + 0xA0), (f32 *)(frame + 0x90));
        if (var_f0 == 0.0f) {
            var_f0 = D_00239CE4;
        }
        temp_f0_2 = func_00191AD0(temp_f20 / var_f0);
        temp_f5 = FIELD(frame, Vec3, 0x90).y;
        temp_f4 = FIELD(frame, Vec3, 0xA0).y;
        if (temp_f4 <= temp_f5) {
            var_v1 = ((s16)((((s16)((s32) (0.5f + ((65536.0f * temp_f0_2) / D_00239E18)))) & 0xFFFF))) * -0x1000000000000;
        } else {
            var_v1 = (s64)(((s16)((s32) (0.5f + ((65536.0f * temp_f0_2) / D_00239E18)))) & 0xFFFF) << 0x30;
        }
        temp_a0_2 = (s8)(how);
        temp_a1 = (s16)((var_v1 >> 0x30));
        if (temp_a0_2 == 1) {
            if (temp_f4 < temp_f5) {
                t->rot[0] -= 0xC8;
                if (t->rot[0] < ((s16)(temp_a1))) {
                    goto block_34;
                }
            } else if (!(temp_f4 <= temp_f5)) {
                t->rot[0] += 0xC8;
                if (((s16)(temp_a1)) < t->rot[0]) {
                    goto block_34;
                }
            } else {
                t->rot[0] = 0;
            }
        } else if (temp_a0_2 == 2) {
            if (temp_f4 < temp_f5) {
                t->rot[0] += 0xC8;
                if (t->rot[0] > 0) {
                    t->rot[0] = 0;
                }
            } else if (!(temp_f4 <= temp_f5)) {
                t->rot[0] -= 0xC8;
                if (t->rot[0] < 0) {
                    t->rot[0] = 0;
                }
            } else {
                t->rot[0] = 0;
            }
        } else {
block_34:
            t->rot[0] = (s16) temp_a1;
        }
    }
}
#endif
#endif

/* At something on its way: a leap, if the next point is in the water and it isn't, or the other way round. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0057EB60(Thing *t) {
    Vec3 v = D_006D63B0;
    u8 there;
    u8 ahead;
    f32 at[3];
    s16 d;

    if (FIELD(t, u8, 0x16C) == 0) {
        return;
    }
    *(Vec3 *)at = *(Vec3 *)t->unkC44;
    at[1] += 500.0f;
    func_005E5B40(at, &there, 0x81);
    func_00191590(&v.x, RAD(t->rot[1]));
    func_003404F0(at, &v.x, t->pos);
    func_005E5B40(at, &ahead, 0x81);
    d = func_00346C50(t->pos, t->unkC44) - t->rot[1];
    if (ROOM5(10) && IN_WATER(t) != 0 && t->unkC9B == 12) {
        func_0057D650(t, 1, 7);
    } else if (IN_WATER(t) == 0 && there == 0x81 && ahead == 0x81) {
        if (d < 0x2000 && d > -0x2000) {
            func_0057D650(t, 1, 6);
        }
    } else if (IN_WATER(t) != 0 && there != 0x81 && ahead != 0x81) {
        if (d < 0x2000 && d > -0x2000) {
            func_0057D650(t, 1, 6);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0057EB60(Thing *t) {
    u8 frame[0x40];
    Vec3 v;
    s64 temp_a2;
    s64 temp_v1;
    s64 temp_v1_2;

    u8 temp_a1;

    FIELD((frame + 0x20), s64, 0) = (s64)FIELD(&D_006D63B0, s64, 0);
    FIELD((frame + 0x20), f32, 8) = (f32)D_006D63B0.z;
    if (t->pad143[0x29] != 0) {
        FIELD(&v.x, f32, 0) = t->unkC44[0];
        FIELD(&v.x, f32, 4) = (f32)t->unkC44[1];
        FIELD(&v.x, f32, 8) = (f32)t->unkC44[2];
        v.y += 500.0f;
        func_005E5B40(&v.x, (frame + 0x3F), 0x81);
        func_00191590((f32 *)(frame + 0x20), (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) t->pos));
        func_005E5B40(&v.x, (frame + 0x3E), 0x81);
        temp_a1 = t->pad178[0x10];
        temp_a2 = (s16)((((s16)(func_00346C50(t->pos, t->unkC44))) - t->rot[1]));
        if ((temp_a1 == 0) && (FIELD(frame, u8, 0x3F) == 0x81) && (FIELD(frame, u8, 0x3E) == 0x81)) {
            temp_v1 = (s16)(temp_a2);
            if ((temp_v1 < 0x2000) && (temp_v1 >= -0x1FFF)) {
                func_0057D650(t, 1, 6);
            }
        } else if ((temp_a1 != 0) && (FIELD(frame, u8, 0x3F) != 0x81) && (FIELD(frame, u8, 0x3E) != 0x81)) {
            temp_v1_2 = (s16)(temp_a2);
            if ((temp_v1_2 < 0x2000) && (temp_v1_2 >= -0x1FFF)) {
                func_0057D650(t, 1, 6);
            }
        }
    }
}
#endif
#endif

/* (Online) whether it walks to where another console has it, */
s32 func_0057ED50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0057ED50(Thing *t) {
    f32 len;

    if (t->pull.act[0] != 1) {
        return 0;
    }
    switch (t->pull.act[1]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        len = func_00191690(t->pull.step);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (len < 500.0f) {
            if (!(len <= 200.0f)) {
                t->pull.walk = 1;
            } else {
                t->pull.walk = 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0057ED50(Thing *t) {
    f32 temp_f0;
    s32 var_v0;
    s32 temp_v1;

    var_v0 = 0;
    if (t->pull.act[0] != 1) {
        goto block_10;
    }
    temp_v1 = t->pull.act[1];
    if (temp_v1 >= 7U) {
        goto block_10;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_6:;
    func_00340560(t->pull.step, t->pull.pos, t->pos);
    temp_f0 = func_00191690(t->pull.step);
    t->pull.turn = t->pull.rot - t->rot[1];
    if (temp_f0 <= 10.0f) {
        goto block_5;
    }
    if (temp_f0 < 500.0f) {
        goto block_6;
    }
block_5:
    return 0;
block_6:
    if (!(temp_f0 <= 200.0f)) {
        goto block_8;
    }
    t->pull.walk = 0;
    goto block_9;
block_8:
    t->pull.walk = 1;
block_9:
    var_v0 = 1;
block_10:
    return var_v0;
}
#endif
#endif

/* and does. */
void func_0057EE10(Thing *t) {
    ACT(t, 1, GAME(8, 7))
}

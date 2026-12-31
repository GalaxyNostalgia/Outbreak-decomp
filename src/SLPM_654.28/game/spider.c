#include "enemykind.h"

/* GAME.BIN: enemy kind 7: the big spiders (scenario 5, room 37). They go about on the floor (unkBA3 0), the walls
   (1) and the ceiling (2) much as the lickers do (licker.c), and spit (2, 0), leap at who is in front (2, 1),
   spit down from the ceiling (2, 2) or kick who is behind them (2, 3). After each they leave us alone for a while
   (unk12). */

typedef void (*SpiderFn)(Thing *t);

/* Its own work, from the thing's 0xCD8 on (as the lickers'). */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 normal[3];      /* 0x28: of what it is on */
    f32 at[3];          /* 0x34: where it is on it */
    f32 turn[4];        /* 0x40: from upright to there (a quaternion) */
    f32 ceiling;        /* 0x50 */
    f32 floor;          /* 0x54 */
    s16 was;            /* 0x58: its motion before it came to a corner */
} SpiderWork;
#define WORK(t) ((SpiderWork *)&(t)->padCD0[8])

typedef struct {
    f32 v[4][3];
} Probes;

extern SpiderFn D_006FD0C0[];   /* the states, by action */
extern SpiderFn D_006FD0E0[];   /* 1: about, by step */
extern SpiderFn D_006FD110[];   /* 2: at someone */
extern SpiderFn D_006FD120[];   /* 3: hit */
extern SpiderFn D_006FD130[];   /* 4: down */
extern u8 D_006FD148[];
extern Vec3 D_006FD158;         /* where the spit comes from: ahead, */
extern Vec3 D_006FD168;         /* and from the ceiling */
extern Vec3 D_006FD178;
extern Probes D_006FD190;       /* the four ways a wall is looked for */
extern Probes D_006FD1C0;
extern Vec3 D_006FD1F0;         /* its front feet */
extern Vec3 D_006FD200;         /* its back feet */
extern Vec3 D_006FD210;
extern Vec3 D_006FD220;
extern u8 D_0023B0E0[8];
extern void *D_0023B0E8[];
extern void *D_0023B0EC[];
extern Vec4f *D_0023B0F0[];     /* its sphere on the floor, */
extern Vec4f *D_0023B0F4[];     /* and on a wall */
extern f32 D_00239D7C;
extern f32 D_00239E58;

void func_0069F060(Thing *t);
void func_0069F120(Thing *t);
void func_0069F510(Thing *t, u8 act, u8 step);
void func_0069F560(Thing *t);
void func_0069F5C0(Thing *t);
s32 func_0069F700(Thing *t);
void func_0069F9A0(Thing *t);
void func_0069FA30(Thing *t);
void func_0069FAD0(Thing *t);
void func_0069FC90(Thing *t);
void func_0069FD90(Thing *t);
void func_006A0010(Thing *t);
s32 func_006A0760(Thing *t);
s16 func_006A0A40(Thing *t, f32 *normal, f32 *at);
void func_006A0CC0(Thing *t);
void func_006A0D90(Thing *t);
s32 func_006A10D0(Thing *t);
void func_006A11E0(Thing *t, s32 motion, f32 start);
void func_006A1310(Thing *t);
void func_006A13A0(Thing *t, s8 step);
s16 func_006A1420(Thing *t, const f32 *at);
void func_006A15A0(Thing *t, f32 drop, f32 up);

#define NEAR(t)     FIELD(t, f32, 0xBBC)    /* what is near for it, by what it is on */
#define IN_ROOM_37  (D_00306590.unk1A == 0x29 && D_00306590.unk1C == 0x25)

/* It sees someone again, and has left them alone for long enough. */
#define SEES(t) ((t)->unk12 == 0 && func_00604000(t, 0xFA) != 0)

/* Each frame. */
void func_0069CA50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069CA50(Thing *t) {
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
    who = t->target;
    if (who != NULL) {
        t->unkBD4 = func_00579AD0(t, who);
        t->unkBD8 = func_006A1420(t, who->unk38) - t->rot[1];
    }
    func_0060EB00(t);
    if (t->unk12 > 0) {
        t->unk12--;
    }
    if (t->unk13F != 0) {
        hit = (u8)func_0069F700(t);
        if (hit != 0) {
            if (hit == 1) {
                func_0069F5C0(t);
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
    D_006FD0C0[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_0069FAD0(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (t->unkBA3 == 1) {
        t->unk54A |= 4;
    }
    if (t->unkBA3 == 0) {
        t->unk1AC = *D_0023B0F0[0];
    } else {
        t->unk1AC = *D_0023B0F4[0];
    }
    func_006A0D90(t);
    func_006031B0(t);
    func_00577870(t, D_006FD148, WORK(t));
    if (t->unkBA3 != 0) {
        t->unkBA5 = 1;
    }
    if (t->act[0] == 1 && (t->act[1] == 1 || t->act[1] == 4) && t->act[2] != 0) {
        switch (t->unkBA3) {
        case 0:
            func_0069FD90(t);
            break;
        case 1:
            func_006A0010(t);
            break;
        case 2:
            func_0069FD90(t);
            break;
        }
    }
    if (t->unkBA3 == 2) {
        if (!(t->pos[1] <= WORK(t)->ceiling)) {
            t->pos[1] = WORK(t)->ceiling;
        }
    }
    if (t->act[1] != 7) {
        if (t->unkBA3 == 1) {
            if (t->pos[1] < 100.0f + WORK(t)->floor) {
                t->pos[1] = 100.0f + WORK(t)->floor;
            } else if (!(t->pos[1] <= WORK(t)->ceiling - 100.0f)) {
                t->pos[1] = WORK(t)->ceiling - 100.0f;
            }
        }
        func_0069FC90(t);
    }
    func_00576690(t, t->unkC36);
    func_001AF510();
}
#endif

#define CEILING(t, y) \
    WORK(t)->ceiling = (y); \
    D_0047092C[0] = WORK(t)->ceiling;

/* Action 0: starts, as its set says. */
void func_0069CE00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069CE00(Thing *t) {
    u8 kind;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023B0E8[0];
    t->unk1D8 = D_0023B0EC[0];
    t->unkC70 = *D_0023B0F0[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0xC4;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 3;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    if (D_00306590.unk1A == 0) {
        CEILING(t, 500.0f)
    } else if (IN_ROOM_37) {
        CEILING(t, -1900)
    }
    if (t->unkBA3 != 0) {
        if (func_006A0A40(t, WORK(t)->normal, WORK(t)->at) != 0) {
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
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkC39 = 0;
    WORK(t)->floor = func_005E5B40(t->pos, &kind, 0xFF);
    if (t->hp <= 0 || D_00386310[t->set] != 0xFF || D_0071A030[t->set].unk45 == 1) {
        D_0071A030[t->set].unk20 = 0;
        t->unkBA3 = 0;
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 5;
        t->act[3] = 0;
        t->hp = 0;
        if (t->act[1] != 2 && t->act[1] != 5) {
            t->act[1] = 5;
        }
    } else {
        ACT(t, 1, 0)
        func_0069F5C0(t);
    }
    t->unkC36 = 7;
    func_006A1310(t);
}
#endif

/* ---- 1: about ---- */

void func_0069D0F0(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        func_00604000(t, 0xFA);
    }
    D_006FD0E0[t->act[1]](t);
}

/* 0: stands a while. */
void func_0069D170(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069D170(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_0069F060(t);
            }
        } else if (SEES(t)) {
            func_0069F120(t);
        }
        break;
    }
}
#endif

/* 1: walks. */
#ifndef VERSION_F2
void func_0069D250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 1, 0.0f);
        func_0055C4E0(t);
        t->unkC = 10 / SKIP;
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0069F060(t);
        } else if (SEES(t)) {
            func_0069F120(t);
        } else if (t->unkBA3 == 0 && --t->unkC < 0 && FIELD(t, u8, 0x16C) != 0) {
            func_0069F510(t, 1, 2);
        } else if (func_006A10D0(t) != 0) {
            func_0069F510(t, 1, 6);
        } else {
            func_006A0760(t);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0023BED8;

void func_0069D250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 1, 0.0f);
        func_0055C4E0(t);
        if (D_0023BED8 > 0) {
            if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 1)) {
                func_0060E190(t, 0, t->unkB9D);
                return;
            }
            func_0060E190(t, 1, t->unkB9D);
            return;
        }
        t->unkC = (s16)(0xA / (s32)D_0023BF7C);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            func_0069F060(t);
        } else if ((t->unk12 == 0) && (func_00604000(t, 0xFA) != 0)) {
            func_0069F120(t);
        } else if (D_0023BED8 > 0) {
            if ((s8)func_006A0760(t) == 0) {
                func_0060E190(t, 1, t->unkB9D);
                t->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(t->pos, t->unkC44) - t->rot[1]))), 0x16C);
            }
        } else if (t->unkBA3 == 0) {
            t->unkC--;
            if ((t->unkC < 0) && (t->pad143[0x29] != 0)) {
                func_0069F510(t, 1, 2);
            } else {
                goto block_22;
            }
        } else {
block_22:
            func_006A0760(t);
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    }
}
#endif

/* 2: turns, either way. */
void func_0069D3C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = SKIP * -0xCC;
            func_006A11E0(t, 7, 0.0f);
        } else {
            t->unk9A = SKIP * 0xCC;
            func_006A11E0(t, 8, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            func_0069F060(t);
        } else if (SEES(t)) {
            func_0069F120(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 3: stands before who it is after. */
void func_0069D4F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0069F120(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* 4: goes to them. */
#ifndef VERSION_F2
void func_0069D590(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 1, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0069F120(t);
        } else if (t->unkBD4 < NEAR(t)) {
            func_0069F120(t);
        } else if (func_006A10D0(t) != 0) {
            func_0069F510(t, 1, 6);
        } else if ((s8)func_006A0760(t) == 0) {
            t->rot[1] += func_006034E0(t->unkBD8, 0x16C);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069D590(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 1, 0.0f);
        func_0055C4E0(t);
        if (D_0023BED8 > 0) {
            if ((t->unkBE8[0] != 1) || (t->unkBE8[1] != 4)) {
                func_0060E2D0(t, 0);
                return;
            }
            func_0060E2D0(t, 1);
        }
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            func_0069F120(t);
        } else if (t->unkBD4 < FIELD(t, f32, 0xBD4)) {
            func_0069F120(t);
        } else if ((s8)func_006A0760(t) == 0) {
            if (D_0023BED8 > 0) {
                t->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(t->pos, t->unkC44) - t->rot[1]))), 0x16C);
                func_0060E2D0(t, 1);
            } else {
                t->rot[1] += func_006034E0(t->unkBD8, 0x16C);
            }
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    }
}
#endif

/* 5: turns to them. */
void func_0069D6C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069D6C0(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            func_006A11E0(t, 7, 0.0f);
        } else {
            func_006A11E0(t, 8, 0.0f);
        }
        t->unk9A = SKIP * 0xCC;
        func_0055C4E0(t);
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            func_0069F120(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unk9A);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* Falls on: the speed goes up, the height by it. */
#define FALLS(t) \
    FALL(t)[1] -= (t)->unkD0; \
    (t)->pos[1] += FALL(t)[1];

/* How far it has to fall. */
#define TO_FALL(t, over) \
    (t)->unkC40 = (t)->pos[1] - ((over) + WORK(t)->floor); \
    if ((t)->unkC40 == 0.0f) { \
        (t)->unkC40 = D_00239E14; \
    }

/* 6: lets itself down from the ceiling. */
void func_0069D7D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069D7D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 4, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            TO_FALL(t, 166.0f)
            func_006A15A0(t, t->unkC40, -10.0f);
            t->unkE *= SKIP;
            func_006A11E0(t, 5, 0.0f);
        }
        break;
    case 2:
        t->unkBA5 = 1;
        FALLS(t)
        if (ENDED(t, 20.0f / t->unkE) || t->pos[1] < 166.0f + WORK(t)->floor) {
            t->act[2]++;
            t->unkBA5 = 0;
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            t->pos[1] = WORK(t)->floor;
            func_006A11E0(t, 6, 0.0f);
            t->unkC36 = 7;
        }
        break;
    case 3:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_0069F120(t);
            } else {
                func_0069F510(t, 4, 5);
            }
        }
        break;
    }
}
#endif

/* It goes on as before (step act[3]), on what it is on now. */
#define ROUND(t) \
    (t)->unkC82 = 1; \
    ACT_WAS(t) \
    (t)->act[1] = (t)->act[3]; \
    (t)->act[2] = 1; \
    (t)->act[3] = 0; \
    if (IN_ROOM_37) { \
        (t)->unkE &= 0xF; \
    } \
    func_006A13A0(t, (t)->act[1]);
#define TURNED(t) func_00577E00(WORK(t)->turn, WORK(t)->normal, (t)->unkBA3);

/* 7: round a corner: from wall to wall (inside 0, outside 1), between floor and wall (2), wall and ceiling (3). */
#ifndef VERSION_F2
void func_0069D9F0(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 0xD;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_006A11E0(t, 3, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 4:
        if (ENDED(t, 1.0f)) {
            ROUND(t)
            TURNED(t)
            func_006A0CC0(t);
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
            TURNED(t)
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
            TURNED(t)
            t->unkC36 = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069D9F0(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 0xD;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        func_006A11E0(t, 3, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        func_006A11E0(t, 2, 0.0f);
        break;
    case 4:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            func_006A13A0(t, (s8)t->act[1]);
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
            func_006A0CC0(t);
block_17:
            t->unkC36 = 7;
        }
        break;
    case 5:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            func_006A13A0(t, (s8)t->act[1]);
            if (t->unkBA3 == 1) {
                t->unkBA3 = 0;
            } else {
                t->unkBA3 = 1;
            }
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
            goto block_17;
        }
        break;
    case 6:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            func_006A13A0(t, (s8)t->act[1]);
            t->unkBA3 = (t->unkBA3 == 1) ? 2 : 1;
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
            goto block_17;
        }
        break;
    }
    t->mtx[0xC] = t->pos[0];
    t->mtx[0xD] = t->pos[1];
    t->mtx[0xE] = t->pos[2];
}
#endif

/* 8: (online) it is moved to where another console has it. */
void func_0069DD00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069DD00(Thing *t) {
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
        func_006A11E0(t, 1, 0.0f);
        func_0055C4E0(t);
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

void func_0069DE80(Thing *t) {
    D_006FD110[t->act[1]](t);
}

/* An attack is over: five seconds in peace. */
#define RESTS(t) \
    func_0069F120(t); \
    (t)->unk12 = 300 / SKIP;

/* What it spits comes from its head. */
#define SPITS(t, from) \
    { \
        Vec3 v = from; \
        func_00191410(&v.x, (t)->mtx); \
        func_003404F0(&v.x, &v.x, BONE(t, 16)->world[3]); \
        func_005524F0(t, (t)->mtx, &v.x, (t)->rot, 0xC, 0); \
    }

/* 0: spits. */
#ifndef VERSION_F2
void func_0069DEA0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 9, 0.0f);
        HURT(t) &= ~1;
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            RESTS(t)
        }
        if (t->layers[0].unk0 == 16.0f) {
            SPITS(t, D_006FD158)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_006F4DC8[];

void func_0069DEA0(Thing *t) {
    u8 frame[0x30];

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_006A11E0(t, 9, 0.0f);
            t->parts[0x21] &= 0xFE;
            return;
        case 1:
            if (((s8)(func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)))) > 0) {
                func_0069F120(t);
                t->unk12 = (s16)(0x12C / (s32)D_0023BF7C);
            }
            if (t->layers[0].unk0 == 16.0f) {
                FIELD((frame + 0x20), s64, 0) = (s64)FIELD(&D_006FD158, s64, 0);
                FIELD((frame + 0x20), f32, 8) = (f32)D_006FD158.z;
                func_00191410((f32 *)(frame + 0x20), t->mtx);
                func_003404F0((f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, (f32 *)(frame + 0x20), t->rot, 7, 0);
            }
            break;
        }
    }
}
#endif

/* 1: leaps (and falls on, 2, where the floor is lower). */
void func_0069DFE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069DFE0(Thing *t) {
    f32 floor;

    if (t->target == NULL) {
        return;
    }
    t->unk54A |= 8;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 10, 0.0f);
        HURT(t) &= ~1;
        func_005A9960(t, 0x51, 1);
        break;
    case 2:
        FALLS(t)
        if (t->pos[1] < t->unk170) {
            t->act[2] = 1;
        }
    case 1:
        floor = t->unk170;
        if (ENDED(t, SPEED(t, 2))) {
            t->unkBA5 = 0;
            t->pos[1] = floor;
            RESTS(t)
        }
        if (t->unk174 != 0xFF) {
            if (t->pos[1] < floor) {
                t->unkBA5 = 0;
            }
            if (t->act[2] == 1 && !(t->pos[1] <= 50.0f + floor)) {
                t->act[2]++;
                FALL(t)[1] = 0.0f;
                t->unkD0 = SKIP;
            }
        }
        break;
    }
}
#endif

/* 2: spits down from the ceiling. */
#ifndef VERSION_F2
void func_0069E1B0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 11, 0.0f);
        HURT(t) &= ~1;
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            RESTS(t)
        }
        if (t->layers[0].unk0 == 30.0f) {
            SPITS(t, D_006FD168)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069E1B0(Thing *t) {
    u8 frame[0x30];

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_006A11E0(t, 0xB, 0.0f);
            t->parts[0x21] &= 0xFE;
            return;
        case 1:
            if (((s8)(func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0)))) > 0) {
                func_0069F120(t);
                t->unk12 = (s16)(0x12C / (s32)D_0023BF7C);
            }
            if (t->layers[0].unk0 == 30.0f) {
                FIELD((frame + 0x20), s64, 0) = (s64)FIELD(&D_006FD168, s64, 0);
                FIELD((frame + 0x20), f32, 8) = (f32)D_006FD168.z;
                func_00191410((f32 *)(frame + 0x20), t->mtx);
                func_003404F0((f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, (f32 *)(frame + 0x20), t->rot, 7, 0);
            }
            break;
        }
    }
}
#endif

/* 3: kicks who is behind it. */
void func_0069E2F0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->unk54A |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 12, 0.0f);
        HURT(t) &= ~1;
        func_005A9960(t, 0x80, 1);
        break;
    case 1:
        if (ENDED(t, SPEED(t, 2))) {
            RESTS(t)
        }
        break;
    }
}

/* ---- 3: hit ---- */

#ifndef VERSION_F2
void func_0069E3E0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006FD120[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

void func_0069E3E0(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    *(D_0071A075 + (t->set * 0x60)) |= 0x10;
    D_006FD120[t->act[1]]((Thing *)t);
}
#endif

/* 0: a little; now and then it leaps at them for it. */
void func_0069E430(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 13, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            if (t->hp <= 0) {
                func_0069F9A0(t);
            } else if (D_0048BF60.unk1D == func_001AF440(t->scenario) && t->unkBA3 == 0 && t->unkBD8 < 0x2000
                       && t->unkBD8 > -0x2000 && RANDOM(3) == 0) {
                func_0069F510(t, 2, 1);
            } else {
                func_0069F120(t);
            }
        }
        break;
    }
}

/* On the floor, off a wall or the ceiling: then it gets up, or not. */
#define LANDED(t) \
    if (ENDED(t, 1.0f)) { \
        if ((t)->hp > 0) { \
            func_0069F510(t, 4, 1); \
        } else { \
            func_0069F510(t, 4, 2); \
        } \
    }

#define LANDS(t, motion) \
    (t)->unkBA5 = 1; \
    FALLS(t) \
    if (--(t)->unkE < 0) { \
        (t)->act[2]++; \
        (t)->unkBA5 = 0; \
        (t)->pos[1] = WORK(t)->floor; \
        func_006A11E0(t, motion, 0.0f); \
    } \
    func_0055C030(t, 1.0f);

/* 1: off a wall. */
void func_0069E560(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069E560(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0x19, 0.0f);
        t->unkC = 20 / SKIP;
        func_003405D0(5.0f * SKIP, FALL(t), WORK(t)->normal);
        FALL(t)[1] = 0.0f;
        t->unkD0 = SKIP;
        break;
    case 1:
        FALL(t)[1] -= t->unkD0;
        func_003404F0(t->pos, t->pos, FALL(t));
        t->unkC--;
        if (t->unkC > 0) {      /* (it turns over) */
            WORK(t)->normal[1] -= D_00239D7C;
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
            TO_FALL(t, D_00239E58)
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            func_006A15A0(t, t->unkC40, FALL(t)[1]);
            func_006A11E0(t, 0x1A, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        LANDS(t, 0x1B)
        break;
    case 3:
        LANDED(t)
        break;
    }
}
#endif

/* 2: off the ceiling. */
void func_0069E870(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0069E870(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0x16, 0.0f);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            t->unkBA5 = 1;
            TO_FALL(t, D_00239E58)
            t->unkBA3 = 0;
            func_00577F80(t, WORK(t)->normal);
            func_006A15A0(t, t->unkC40, -10.0f);
            func_006A11E0(t, 0x17, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        LANDS(t, 0x18)
        break;
    case 3:
        LANDED(t)
        break;
    }
}
#endif

/* ---- 4: down (on its back 0 to 2, on its feet 3 to 5) ---- */

#ifndef VERSION_F2
void func_0069EA50(Thing *t) {
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    D_006FD130[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069EA50(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    D_006FD130[t->act[1]]((Thing *)t);
}
#endif

#define FALLS_DOWN(t, motion, up, dead) \
    (t)->unkC94 |= 0x201; \
    (t)->unk54A |= 4; \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_006A11E0(t, motion, 0.0f); \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            if ((t)->hp > 0) { \
                func_0069F510(t, 4, up); \
            } else { \
                func_0069F510(t, 4, dead); \
            } \
        } \
        break; \
    }

#define GETS_UP(t, motion) \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        func_006A11E0(t, motion, 0.0f); \
        D_00386310[(t)->set] = 0xFF; \
        if ((t)->hp <= 0) { \
            (t)->hp = (t)->maxHp; \
        } \
        (t)->unkC2E = 0; \
        D_0071A030[(t)->set].unk45 = 0; \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            if ((t)->hp <= 0) { \
                func_0069F510(t, 4, 0); \
            } else { \
                func_0069F120(t); \
            } \
        } \
        break; \
    }

/* Dies, and lies there. */
#define DIES(t, motion, lies) \
    (t)->unk32 = 0xFF; \
    (t)->unkC94 |= 0x201; \
    (t)->unk54A |= 4; \
    switch ((t)->act[2]) { \
    case 0: \
        (t)->act[2]++; \
        (t)->hp = 0; \
        func_006A11E0(t, motion, 0.0f); \
        func_00577BC0(t); \
        D_0071A030[(t)->set].unk45 = 1; \
        break; \
    case 1: \
        if (ENDED(t, 1.0f)) { \
            (t)->act[2]++; \
            func_006A11E0(t, lies, 0.0f); \
            func_0055C4E0(t); \
        } \
        break; \
    case 2: \
        func_0055C030(t, 1.0f); \
        break; \
    case 5: \
        (t)->act[2] = 2; \
        func_006A11E0(t, lies, 0.0f); \
        func_0055C4E0(t); \
        break; \
    }

/* 0 */
void func_0069EA80(Thing *t) {
    FALLS_DOWN(t, 0xF, 1, 2)
}

/* 1 */
#ifndef VERSION_F2
void func_0069EB40(Thing *t) {
    GETS_UP(t, 0x11)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069EB40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0x11, 0.0f);
        t->unkC2E = 0;
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                func_0069F510(t, 4, 0);
                return;
            }
            func_0069F120(t);
        } else {
        }
        break;
    }
}
#endif

/* 2 */
#ifndef VERSION_F2
void func_0069EC30(Thing *t) {
    DIES(t, 0x13, 0x15)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069EC30(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        func_006A11E0(t, 0x13, 0.0f);
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            func_006A11E0(t, 0x15, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        func_006A11E0(t, 0x15, 0.0f);
        func_0055C4E0(t);
        break;
    }
}
#endif

/* 3 */
void func_0069ED70(Thing *t) {
    FALLS_DOWN(t, 0xE, 4, 5)
}

/* 4 */
#ifndef VERSION_F2
void func_0069EE30(Thing *t) {
    GETS_UP(t, 0x10)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069EE30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006A11E0(t, 0x10, 0.0f);
        t->unkC2E = 0;
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                func_0069F510(t, 4, 0);
                return;
            }
            func_0069F120(t);
        } else {
        }
        break;
    }
}
#endif

/* 5 */
#ifndef VERSION_F2
void func_0069EF20(Thing *t) {
    DIES(t, 0x12, 0x14)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069EF20(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        func_006A11E0(t, 0x12, 0.0f);
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
            func_006A11E0(t, 0x14, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        func_006A11E0(t, 0x14, 0.0f);
        func_0055C4E0(t);
        break;
    }
}
#endif

/* ---- what comes next ---- */

/* Nobody there: stands, walks or turns. */
#ifndef VERSION_F2
void func_0069F060(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->unkBA0 = rnd() & 1;
    } else {
        t->unkBA0 = RANDOM(3);
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0069F5C0(t);
    t->unkC36 = 7;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069F060(Thing *t) {
    s32 var_v0;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1) {
        if (t->act[1] == 2) {
            var_v0 = func_001ADEF0(1) & 0xFFFF & 1;
        } else {
            goto block_4;
        }
    } else {
block_4:
        var_v0 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
    }
    t->act[1] = (u8)var_v0;
    func_0069F5C0(t);
    t->unkC36 = 7;
}
#endif

/* Lying on the floor, held or the like: not to be hurt. */
#define SAFE(o) ((o)->unkBA0 & GAME(0x2000000, 0x8DC8))
#define NOTICES(t) (((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26])

/* Someone is: by where they are and what it is on. */
#ifdef NON_MATCHING   /* first draft */
void func_0069F120(Thing *t) {
    DrawObjFull *who = t->target;
    s32 wide;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (NOTICES(t) < 0xFA || t->unk12 > 0) {
        func_0069F060(t);
        return;
    }
    switch (t->unkBA3) {
    case 0:
        wide = 0x3FFC;
        NEAR(t) = 600.0f;
        break;
    case 1:
        wide = 0x3FFC;
        NEAR(t) = 250.0f;
        break;
    case 2:
        wide = 0x10000;
        NEAR(t) = 100.0f;
        break;
    }
    switch (func_00575E40(t, wide, 3, NEAR(t))) {
    case 1:
        ACT12(t, 1, 4)
        break;
    case 2:
        ACT12(t, 1, 3)
        break;
    case 3:
        if (t->unkBA3 == 0 && t->unkBD4 < 200.0f && (t->unkBD8 >= 0x4000 || t->unkBD8 <= -0x4000) && !SAFE(who)
            && t->unkBE8[0] != 2) {
            ACT12(t, 2, 3)
        } else if (t->unkBD4 < NEAR(t)) {
            ACT12(t, 1, 3)
        } else if (t->unkBA3 == 2 && t->unkBD4 < 200.0f && (rnd() & 3) == 0) {
            ACT12(t, 1, 6)
        } else {
            ACT12(t, 1, 4)
        }
        break;
    case 4:
        if (SAFE(who)) {
            ACT12(t, 1, 3)
            break;
        }
        switch (t->unkBA3) {
        case 0:
            if (t->unkBD4 < 250.0f) {
                ACT12(t, 2, 0)
            } else if (t->unkBD4 < 600.0f) {
                ACT12(t, 2, 1)
            } else {
                ACT12(t, 1, 4)
            }
            break;
        case 1:
            if (t->unkBD4 < 250.0f) {
                Vec3 v = D_006FD178;

                func_00191410(&v.x, t->mtx);
                if (v.y <= 0.5f) {
                    ACT12(t, 2, 0)
                } else {
                    ACT12(t, 1, 3)
                }
            } else {
                ACT12(t, 1, 4)
            }
            break;
        case 2:
            if (t->unkBD4 < 100.0f) {
                ACT12(t, 2, 2)
            } else {
                ACT12(t, 1, 4)
            }
            break;
        }
        break;
    default:
        ACT12(t, 1, 3)
        break;
    }
    if (t->act[0] == 1 && (t->unkBD8 > 0x2000 || t->unkBD8 < -0x2000)) {
        t->act[3] = t->act[1];
        ACT12(t, 1, 5)
    }
    func_0069F5C0(t);
    t->unkC36 = 7;
}
#endif

/* Action act, step `step`. */
void func_0069F510(Thing *t, u8 act, u8 step) {
    ACT_WAS(t)
    ACT(t, act, step)
    func_0069F5C0(t);
    t->unkC36 = 7;
}

/* Which way it turns. */
#ifdef NON_MATCHING   /* first draft */
void func_0069F560(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 2:
            t->act[3] = rnd() & 1;
            break;
        }
        break;
    }
}
#endif

#define WAITS(t, least, more) (t)->unkE = (RANDOM(more) + (least)) / SKIP;

/* How long it takes. */
#ifdef NON_MATCHING   /* first draft */
void func_0069F5C0(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 5:
            WAITS(t, 60, 120)
            break;
        case 2:
        case 3:
            WAITS(t, 60, 60)
            break;
        case 4:
            WAITS(t, 120, 180)
            break;
        }
        break;
    }
    func_0069F560(t);
}
#endif

/* Hit: it is pushed, no more. */
#define PUSHED(t) \
    func_005777B0(D_0023B0E0, WORK(t)); \
    return 2;

/* The wound, and what it does: 1 a new action, 2 a push. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0069F700(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s8 how;

    t->unk11C = who;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        who->unkB1E = 6;
    }
    t->unkB1F = (u16)(func_005795F0(t, who->kind) + 0x4000) >> 15;
    D_006F74F0[t->pad140[1]](t, 7);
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
    default:
        if (t->act[1] == 7) {
            PUSHED(t)
        }
        if (t->act[1] == 6) {
            PUSHED(t)
        }
        if (how != 0) {
            func_0069F9A0(t);
        } else {
            func_0069FA30(t);
        }
        break;
    case 2:
        HURT(t) |= 1;
        if (t->act[1] == 1) {
            ACT12(t, 4, 0)
        } else if (how != 0) {
            func_0069F9A0(t);
        } else {
            func_0069FA30(t);
        }
        break;
    case 3:
        if (how != 0 && t->act[1] == 0) {
            func_0069F9A0(t);
            break;
        }
        PUSHED(t)
    case 4:
        if (how == 1 && (t->act[1] == 0 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] += 2;
            break;
        }
        PUSHED(t)
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* A bad one: it falls. */
void func_0069F9A0(Thing *t) {
    switch (t->unkBA3) {
    case 0:
        if (t->pad140[0] == 2) {
            ACT12(t, 4, 0)
        } else {
            t->act[0] = 4;
            if (t->hp <= 0) {
                t->act[1] = 5;
            } else {
                t->act[1] = 3;
            }
        }
        break;
    case 1:
        ACT12(t, 3, 1)
        break;
    case 2:
        ACT12(t, 3, 2)
        break;
    }
}

/* Any other. */
void func_0069FA30(Thing *t) {
    if (t->hp <= 0) {
        func_0069F9A0(t);
    } else if (t->pad140[0] == 2) {
        switch (t->unkBA3) {
        case 0:
            ACT12(t, 4, 0)
            break;
        case 1:
            ACT12(t, 3, 1)
            break;
        case 2:
            ACT12(t, 3, 2)
            break;
        }
    } else {
        ACT12(t, 3, 0)
    }
}

/* ---- how it moves ---- */

/* The motion's step as it lies, for this frame. */
#ifdef NON_MATCHING   /* first draft */
void func_0069FAD0(Thing *t) {
    f32 m[16];
    f32 q[16];
    f32 s[16];

    if (t->unkBA3 == 0) {
        func_0018F7C0(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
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
void func_0069FC90(Thing *t) {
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
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069FC90(Thing *t) {
    u8 frame[0x80];
    Vec3 v;

    f32 *temp_s0;

    temp_s0 = t->mtx;
    if (t->unk4 == 0) {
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
}
#endif
#endif

/* To the corner's action, once it is about to run into it. */
#define TO_CORNER(t, how) \
    ACT_WAS(t) \
    WORK(t)->was = (t)->unk520; \
    (t)->act[3] = (t)->act[1]; \
    (t)->act[1] = 7; \
    (t)->act[2] = (how);

/* On the floor or the ceiling: a wall ahead: it goes on that. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0069FD90(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];
    f32 step[4];
    f32 zero[4];
    f32 len;
    s32 back;
    s16 d;

    clear((u8 *)zero, 0xC);
    if (t->unkC39 != 0) {
        return;
    }
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    func_003405D0(130.0f / len, step, t->unkC0);
    func_003404F0(to, step, t->pos);
    if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) == 0) {
        return;
    }
    d = func_006A1420(t, hit) - t->rot[1];
    if (!ON_WALL(kind) || d <= -0x1000 || d >= 0x1000) {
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
    t->pos[0] = hit[0] + 131.0f * n[0];
    t->pos[1] = hit[1] + 131.0f * n[1];
    t->pos[2] = hit[2] + 131.0f * n[2];
    func_0069FC90(t);
    if (back != 0) {
        t->rot[1] += -0x8000;
    }
    t->unkC36 = 7;
    *(Vec3 *)WORK(t)->at = *(Vec3 *)hit;
    *(Vec3 *)WORK(t)->normal = *(Vec3 *)n;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0069FD90(Thing *t) {
    u8 frame[0x80];
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    s16 var_v0_2;
    s32 var_s0;
    s32 var_v1;
    s64 temp_a0;
    s64 temp_v1;

    u8 var_v0;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x30);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (t->unk4 == 0) {
        temp_f0 = func_00191690(t->unkC0);
        if (!(temp_f0 <= 0.0f)) {
            func_003405D0(130.0f / temp_f0, (f32 *)(frame + 0x40), t->unkC0);
            func_003404F0((f32 *)(frame + 0x50), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) t->pos));
            if (func_005494C0(t->pos, (f32 *)(frame + 0x50), &v2.x, &v.x, -1, 0, (s32 *)(frame + 0x7C)) != 0) {
                temp_a0 = (s16)(((s16)func_006A1420(t, &v2.x) - t->rot[1]));
                if ((FIELD(frame, s32, 0x7C) & 1) && (FIELD(frame, s32, 0x7C) & 0x100000)) {
                    temp_v1 = (s16)(temp_a0);
                    if ((temp_v1 >= -0xFFF) && (temp_v1 < 0x1000)) {
                        t->unkBE8[0] = t->act[0];
                        t->unkBE8[1] = t->act[1];
                        FIELD(t, s16, 0xD48) = (s16)t->unk520;
                        t->act[3] = t->act[1];
                        t->act[1] = 7;
                        var_s0 = 0;
                        if (t->unkBA3 == 0) {
                            var_v0 = 2;
                        } else {
                            var_v0 = 3;
                        }
                        t->act[2] = var_v0;
                        if (t->unkBA3 == 2) {
                            if (func_001917C0((f32 *) &t->pushA.unk2[6], &v.x) == 0.0f) {
                                t->rot[1] = func_00346C50(&v.x, (const f32 *)(frame + 0x30));
                                var_s0 = 1;
                            } else {
                                var_v0_2 = func_00346C50((const f32 *)(frame + 0x30), &v.x);
                                goto block_17;
                            }
                        } else {
                            var_v0_2 = func_00346C50(&v.x, (const f32 *)(frame + 0x30));
block_17:
                            t->rot[1] = var_v0_2;
                        }
                        t->unk54A |= 1;
                        t->pos[0] = v2.x + (131.0f * v.x);
                        t->pos[1] = v2.y + (131.0f * v.y);
                        t->pos[2] = v2.z + (131.0f * v.z);
                        func_0069FC90(t);
                        if (var_s0 != 0) {
                            t->rot[1] -= 0x8000;
                        }
                        t->unkC36 = 7;
                        FIELD(t, f32, 0xD24) = (f32)FIELD(&v2.x, f32, 0);
                        FIELD(t, f32, 0xD28) = (f32)FIELD(&v2.x, f32, 4);
                        FIELD(t, f32, 0xD2C) = (f32)FIELD(&v2.x, f32, 8);
                        FIELD(t, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
                        FIELD(t, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
                        FIELD(t, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
                    }
                }
            }
        }
    }
}
#endif
#endif

/* On a wall: the floor, the ceiling, or another wall, in the corner or round it. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006A0010(Thing *t) {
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
    s32 how = 0;
    s16 d;

    clear((u8 *)zero, 0xC);
    if (t->unkC39 != 0) {
        return;
    }
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return;
    }
    *(Vec3 *)to = *(Vec3 *)t->unkC0;
    func_003405D0(130.0f / len, step, to);
    to[0] += step[0] + (t->pos[0] + WORK(t)->normal[0]);
    to[1] += step[1] + (t->pos[1] + WORK(t)->normal[1]);
    to[2] += step[2] + (t->pos[2] + WORK(t)->normal[2]);
    if (to[1] < WORK(t)->floor && !(t->pos[1] - to[1] <= 125.0f)) {
        TO_CORNER(t, 2)
        t->rot[1] = func_00346C50(zero, WORK(t)->normal);
        t->pos[1] = 131.0f + WORK(t)->floor;
        func_0069FC90(t);
        t->unkC36 = 7;
        return;
    }
    if (!(to[1] <= WORK(t)->ceiling) && !(to[1] - t->pos[1] <= 125.0f)) {
        TO_CORNER(t, 3)
        t->rot[1] = func_00346C50(WORK(t)->normal, zero);
        t->pos[1] = WORK(t)->ceiling - 131.0f;
        func_0069FC90(t);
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
    if (func_005494C0(was, to, hit, n, -1, 0, &kind) != 0) {
        d = func_006A1420(t, hit) - t->rot[1];
        if (ON_WALL(kind) && d > -0x1000 && d < 0x1000) {
            how = 2;
            TO_CORNER(t, 0)
        }
    }
    if (how == 0 && func_005494C0(to, toIn, hit, n, -1, 0, &kind) != 0) {
        d = func_006A1420(t, hit) - t->rot[1];
        if (ON_WALL(kind) && d > -0x1000 && d < 0x1000) {
            how = 1;
        }
    }
    if (how == 0 && func_005494C0(toIn, wasIn, hit, n, -1, 0, &kind) != 0) {
        d = func_006A1420(t, hit) - t->rot[1];
        if (ON_WALL(kind) && d > -0x1000 && d < 0x1000) {
            how = 3;
            TO_CORNER(t, 1)
        }
    }
    if (how == 0) {     /* (nothing there: back) */
        *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
        func_006050D0(t);
        func_006A0CC0(t);
        func_0069F510(t, 1, 3);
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
        t->pos[0] = hit[0] + n[0] * 131.0f;
        t->pos[1] = hit[1] + n[1] * 131.0f;
        t->pos[2] = hit[2] + n[2] * 131.0f;
    } else {
        t->rot[1] = func_00346C50(zero, n);
        t->pos[0] = hit[0] - (toIn[0] - to[0]) - n[0] * 131.0f;
        t->pos[1] = hit[1] - (toIn[1] - to[1]) - n[1] * 131.0f;
        t->pos[2] = hit[2] - (toIn[2] - to[2]) - n[2] * 131.0f;
    }
    func_0069FC90(t);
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A0010(Thing *t) {
    u8 frame[0x130];
    Vec3 v6;
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f0;
    s32 var_a1;
    s32 var_v1;
    s64 temp_v0;
    s64 temp_v0_2;
    s64 temp_v0_3;
    s64 temp_v1;
    s64 temp_v1_2;

    s64 temp_v1_3;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0xB0);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if ((t->unk4 == 0) && (temp_f0 = func_00191690(t->unkC0), !(temp_f0 <= 0.0f))) {
        FIELD(&v4.x, f32, 0) = t->unkC0[0];
        FIELD(&v4.x, f32, 4) = (f32)t->unkC0[1];
        FIELD(&v4.x, f32, 8) = (f32)t->unkC0[2];
        func_003405D0(130.0f / temp_f0, &v.x, &v4.x);
        v4.x += v.x + (t->pos[0] + FIELD(t, f32, 0xD18));
        v4.y += v.y + (t->pos[1] + FIELD(t, f32, 0xD1C));
        v4.z += v.z + (t->pos[2] + FIELD(t, f32, 0xD20));
        temp_f3 = v4.y;
        if ((temp_f3 < FIELD(t, f32, 0xD44)) && !((t->pos[1] - temp_f3) <= 125.0f)) {
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 7;
            t->act[2] = 2;
            t->rot[1] = func_00346C50((const f32 *)(frame + 0xB0), (f32 *) &t->pushA.unk2[6]);
            t->pos[1] = FIELD(t, f32, 0xD44) + 131.0f;
            func_0069FC90(t);
            t->unkC36 = 7;
            return;
        }
        if (!(temp_f3 <= FIELD(t, f32, 0xD40)) && !((temp_f3 - t->pos[1]) <= 125.0f)) {
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 7;
            t->act[2] = 3;
            t->rot[1] = func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0xB0));
            t->pos[1] = FIELD(t, f32, 0xD40) - 131.0f;
            func_0069FC90(t);
            t->unkC36 = 7;
            return;
        }
        v3.x = v4.x - (FIELD(t, f32, 0xD18) * 20.0f);
        v3.y = temp_f3 - (FIELD(t, f32, 0xD1C) * 20.0f);
        v3.z = v4.z - (FIELD(t, f32, 0xD20) * 20.0f);
        func_003404F0((f32 *)(frame + 0xE0), (const f32 *)((Vec3 *) t->prevPos), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        v2.x = FIELD(frame, f32, 0xE0) - (FIELD(t, f32, 0xD18) * 20.0f);
        v2.y = FIELD(frame, Vec3, 0xE0).y - (FIELD(t, f32, 0xD1C) * 20.0f);
        v2.z = FIELD(frame, Vec3, 0xE0).z - (FIELD(t, f32, 0xD20) * 20.0f);
        if (func_005494C0((f32 *)(frame + 0xE0), &v4.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x12C)) != 0) {
            temp_v1 = (s16)((((s16)(func_006A1420(t, &v6.x))) - t->rot[1]));
            if ((FIELD(frame, s32, 0x12C) & 1) && (FIELD(frame, s32, 0x12C) & 0x100000)) {
                temp_v0 = (s16)(temp_v1);
                if ((temp_v0 >= -0xFFF) && (temp_v0 < 0x1000)) {
                    var_a1 = 2;
                    t->unkBE8[0] = t->act[0];
                    t->unkBE8[1] = t->act[1];
                    FIELD(t, s16, 0xD48) = (s16)t->unk520;
                    t->act[3] = t->act[1];
                    t->act[1] = 7;
                    t->act[2] = 0;
                    goto block_31;
                }
            }
            goto block_17;
        }
block_17:
        if (func_005494C0(&v4.x, &v3.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x12C)) != 0) {
            temp_v1_2 = (s16)((((s16)(func_006A1420(t, &v6.x))) - t->rot[1]));
            if ((FIELD(frame, s32, 0x12C) & 1) && (FIELD(frame, s32, 0x12C) & 0x100000)) {
                temp_v0_2 = (s16)(temp_v1_2);
                if (temp_v0_2 >= -0xFFF) {
                    var_a1 = 1;
                    if (temp_v0_2 < 0x1000) {
                        goto block_31;
                    }
                }
            }
            goto block_24;
        }
block_24:
        if ((func_005494C0(&v3.x, &v2.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x12C)) != 0) && (temp_v1_3 = (s16)((((s16)(func_006A1420(t, &v6.x))) - t->rot[1])), ((FIELD(frame, s32, 0x12C) & 1) != 0)) && (FIELD(frame, s32, 0x12C) & 0x100000) && (temp_v0_3 = (s16)(temp_v1_3), ((temp_v0_3 < -0xFFF) == 0)) && (temp_v0_3 < 0x1000)) {
            var_a1 = 3;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 7;
            t->act[2] = 1;
block_31:
            switch ((var_a1 & 0xFF)) {
            case 1:
                func_00340560((f32 *) t->pushB.unk2, &v6.x, &v.x);
                FIELD(t, f32, 0xD18) = (f32)FIELD(&v5.x, f32, 0);
                FIELD(t, f32, 0xD1C) = (f32)FIELD(&v5.x, f32, 4);
                FIELD(t, f32, 0xD20) = (f32)FIELD(&v5.x, f32, 8);
                func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
                return;
            case 2:
                t->rot[1] = func_00346C50(&v5.x, (const f32 *)(frame + 0xB0));
                t->pos[0] = v6.x + (v5.x * 131.0f);
                t->pos[1] = v6.y + (v5.y * 131.0f);
                var_f0 = v6.z + (v5.z * 131.0f);
block_37:
                t->pos[2] = var_f0;
            default:
                func_0069FC90(t);
                func_00577D80((f32 *) &t->pushA.unk2[6], &v5.x, (f32 *)(frame + 0x60));
                func_00191C20((f32 *)(frame + 0x60), (f32 *)(frame + 0x70));
                if (FIELD(frame, f32, 0x90) == 1.0f) {
                    FIELD(frame, f32, 0x90) = D_00239E30;
                }
                t->rot[1] += (s16)((((s16)((s32)(0.5f + ((65536.0f * func_00191AE0(FIELD(frame, f32, 0x90))) / D_00239E18)))) & 0xFFFF));
                FIELD(t, f32, 0xD24) = (f32)FIELD(&v6.x, f32, 0);
                FIELD(t, f32, 0xD28) = (f32)FIELD(&v6.x, f32, 4);
                FIELD(t, f32, 0xD2C) = (f32)FIELD(&v6.x, f32, 8);
                FIELD(t, f32, 0xD18) = (f32)FIELD(&v5.x, f32, 0);
                FIELD(t, f32, 0xD1C) = (f32)FIELD(&v5.x, f32, 4);
                FIELD(t, f32, 0xD20) = (f32)FIELD(&v5.x, f32, 8);
                t->unkC36 = 7;
                break;
            case 3:
                t->rot[1] = func_00346C50((const f32 *)(frame + 0xB0), &v5.x);
                t->pos[0] = (v6.x - (v3.x - v4.x)) - (v5.x * 131.0f);
                t->pos[1] = (v6.y - (v3.y - v4.y)) - (v5.y * 131.0f);
                var_f0 = (v6.z - (v3.z - v4.z)) - (v5.z * 131.0f);
                goto block_37;
            }
        } else {
            t->pos[0] = t->prevPos[0];
            t->pos[1] = t->prevPos[1];
            t->pos[2] = t->prevPos[2];
            func_006050D0(t);
            func_006A0CC0(t);
            func_0069F510(t, 1, 3);
        }
    }
}
#endif
#endif

/* Whether something is in its way: it turns from that. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006A0760(Thing *t) {
    s8 there = 0;
    f32 len;
    s32 kind;
    f32 to[3];
    f32 hit[4];
    f32 n[4];
    f32 fromIn[4];
    f32 toIn[4];

    if (t->unkC39 != 0) {
        return 0;
    }
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(262.0f / len, to, t->unkC0);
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
        to[1] -= 262.0f;
    } else if (t->unkBA3 == 1 && !(to[1] <= WORK(t)->ceiling)) {
        there = 1;
        *(Vec3 *)to = *(Vec3 *)t->pos;
        to[1] += 262.0f;
    } else if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003405D0(-262.0f, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    } else if (func_005494C0(toIn, fromIn, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003405D0(262.0f, to, n);
        func_003404F0(to, to, t->pos);
        there = 1;
    }
    if (there != 0) {
        t->rot[1] += func_006034E0((s16)(func_006A1420(t, to) - t->rot[1]), 0x800);
    }
    return there;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006A0760(Thing *t) {
    u8 frame[0x80];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f2;
    s64 var_s0;
    s64 var_v0;

    u8 temp_v1;

    var_s0 = 0;
    if (t->unk4 != 0) {
        return 0;
    }
    temp_f0 = func_00191690(t->unkC0);
    if (temp_f0 <= 0.0f) {
        return 0;
    }
    func_003405D0(262.0f / temp_f0, &v3.x, t->unkC0);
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
        var_s0 = (s16)(1);
        FIELD(&v3.x, f32, 0) = t->pos[0];
        FIELD(&v3.x, f32, 4) = (f32)t->pos[1];
        FIELD(&v3.x, f32, 8) = (f32)t->pos[2];
        v3.y -= 262.0f;
    } else if ((temp_v1 == 1) && !(temp_f2 <= FIELD(t, f32, 0xD40))) {
        var_s0 = (s16)(1);
        FIELD(&v3.x, f32, 0) = t->pos[0];
        FIELD(&v3.x, f32, 4) = (f32)t->pos[1];
        FIELD(&v3.x, f32, 8) = (f32)t->pos[2];
        v3.y += 262.0f;
    } else {
        if (func_005494C0(t->pos, &v3.x, (f32 *)(frame + 0x60), (f32 *)(frame + 0x50), -1, 0, (s32 *)(frame + 0x7C)) != 0) {
            if ((FIELD(frame, s32, 0x7C) & 1) && (FIELD(frame, s32, 0x7C) & 0x100000)) {
                func_003405D0(-262.0f, &v3.x, (const f32 *)(frame + 0x50));
                func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) t->pos));
                goto block_19;
            }
            goto block_15;
        }
block_15:
        if ((func_005494C0(&v.x, &v2.x, (f32 *)(frame + 0x60), (f32 *)(frame + 0x50), -1, 0, (s32 *)(frame + 0x7C)) != 0) && (FIELD(frame, s32, 0x7C) & 1) && (FIELD(frame, s32, 0x7C) & 0x100000)) {
            func_003405D0(262.0f, &v3.x, (const f32 *)(frame + 0x50));
            func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) t->pos));
block_19:
            var_s0 = 1;
        }
    }
    var_v0 = (s64)var_s0 << 0x38;
    if (var_s0 != 0) {
        t->rot[1] += func_006034E0((s16)(s16)((s16)((func_006A1420(t, &v3.x) - t->rot[1]))), 0x800);
        var_v0 = (s64)var_s0 << 0x38;
    }
    return (s32)(var_v0 >> 0x38);
}
#endif
#endif

/* The nearest wall: which way it is from here, its normal and where. */
#ifdef NON_MATCHING   /* first draft */
s16 func_006A0A40(Thing *t, f32 *normal, f32 *at) {
    Probes to = D_006FD190;
    Probes from = D_006FD1C0;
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

/* Close to the wall again. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006A0CC0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 n[4];
    f32 to[4];

    to[0] = t->pos[0] - 100.0f * WORK(t)->normal[0];
    to[1] = t->pos[1] - WORK(t)->normal[1];
    to[2] = t->pos[2] - 100.0f * WORK(t)->normal[2];
    if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) != 0 && ON_WALL(kind)) {
        func_003404F0(t->pos, hit, WORK(t)->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A0CC0(Thing *t) {
    u8 frame[0x50];
    Vec3 v;


    if (t->unkBA3 == 1) {
        v.x = t->pos[0] - (100.0f * FIELD(t, f32, 0xD18));
        v.y = t->pos[1] - FIELD(t, f32, 0xD1C);
        v.z = t->pos[2] - (100.0f * FIELD(t, f32, 0xD20));
        if ((func_005494C0(t->pos, &v.x, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30), -1, 0, (s32 *)(frame + 0x4C)) != 0) && (FIELD(frame, s32, 0x4C) & 1) && (FIELD(frame, s32, 0x4C) & 0x100000)) {
            func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
            t->prevPos[0] = t->pos[0];
            t->prevPos[1] = t->pos[1];
            t->prevPos[2] = t->pos[2];
        }
    }
}
#endif
#endif

/* It leans as the steps under it do: by its feet at the front and the back. */
#ifdef NON_MATCHING   /* first draft */
void func_006A0D90(Thing *t) {
    Vec3 a = D_006FD1F0;
    Vec3 b = D_006FD200;
    Vec3 front;
    Vec3 back;
    Vec3 flat;
    u8 kindA, kindB;
    f32 d;
    f32 run;
    f32 r;

    if ((t->unkBA5 == 1 && t->act[0] != 2) || t->unkBA3 != 0) {
        return;
    }
    func_00191590(&a.x, RAD(t->rot[1]));
    func_003404F0(&front.x, &a.x, t->pos);
    front.y = func_005E5B40(&front.x, &kindA, 0xFF);
    func_00191590(&b.x, RAD(t->rot[1]));
    func_003404F0(&back.x, &b.x, t->pos);
    back.y = func_005E5B40(&back.x, &kindB, 0xFF);
    if (kindA == 0xFF || kindB == 0xFF) {
        return;
    }
    d = func_00191A70(front.y - t->pos[1]);
    if (kindA == 1 || kindB == 1 || (!(d <= 5.0f) && d < 99.0f)) {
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
            t->rot[0] = -(s16)ANG(r);
        } else {
            t->rot[0] = ANG(r);
        }
    } else {
        t->rot[0] = 0;
    }
}
#endif

/* (Scenario 5) under the ceiling, something ahead that it can't go on: time to come down. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006A10D0(Thing *t) {
    s32 kind;
    f32 hit[4];
    f32 n[4];
    f32 to[4];
    f32 step[4];
    f32 len;

    if (D_00306590.unk1A != 0x29) {
        return 0;
    }
    if (t->unkC39 != 0) {
        return 0;
    }
    if (t->unkBA3 != 2) {
        return 0;
    }
    len = func_00191690(t->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(130.0f / len, step, t->unkC0);
    func_003404F0(to, step, t->pos);
    if (func_005494C0(t->pos, to, hit, n, -1, 0, &kind) != 0 && (kind & 1) && !(kind & 0x100000)) {
        return 1;
    }
    return 0;
}
#endif

/* ---- its motions ---- */

/* Starts one: those that turned it round leave it the other way. */
#ifdef NON_MATCHING   /* first draft */
void func_006A11E0(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 == motion) {
        func_0055C030(t, 1.0f);
        return;
    }
    switch (t->unk520) {
    case 0xC:
        t->rot[1] += -0x8000;
        break;
    case 0x1B:
        t->rot[1] += -0x8000;
        break;
    case 0x18:
        t->rot[1] += -0x8000;
        break;
    case 0x11:
        t->rot[1] += -0x8000;
        break;
    }
    if (t->act[0] == 1 && t->unk520 != 2 && t->unk520 != 3 && t->unk520 != 0x11 && t->unk520 != 0x16
        && t->unk520 != 5 && t->unk520 != 0xC) {
        blend = 5.0f * SKIP;
    }
    func_00578150(t, motion, start, blend);
}
#endif

/* The one it starts with. */
void func_006A1310(Thing *t) {
    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            func_00578150(t, 0x15, 0.0f, 0.0f);
        } else {
            func_00578150(t, 0x14, 0.0f, 0.0f);
        }
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(t);
}

/* The one for a step of being about. */
void func_006A13A0(Thing *t, s8 step) {
    switch (step) {
    case 1:
    case 4:
        func_006A11E0(t, 1, 0.0f);
        break;
    default:
        func_006A11E0(t, 0, 0.0f);
        break;
    }
    func_0055C4E0(t);
}

/* The heading to a place, as it lies on what it is on. */
#ifdef NON_MATCHING   /* first draft */
s16 func_006A1420(Thing *t, const f32 *at) {
    Vec3 up = D_006FD210;
    Vec3 down = D_006FD220;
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

/* A fall of `drop` that starts at speed `up`: how long it takes (unkE). */
void func_006A15A0(Thing *t, f32 drop, f32 up) {
    f32 g = SKIP;

    FALL(t)[1] = up;
    t->unkD0 = g;
    t->unkE = (up + func_00341860(up * up + 2.0f * g * drop)) / g;
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* (Online) it is put somewhere at once. */
void func_006A1660(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    TURNED(t)
    func_0069FC90(t);
}

/* (Online) whether it walks to where another console has it, */
s32 func_006A16D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006A16D0(Thing *t) {
    if (t->unkBA3 != 0 || FIELD(t, u8, 0xCCB) != 0 || t->pull.act[0] != 1) {
        return 0;
    }
    switch (t->pull.act[1]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (func_00191690(t->pull.step) < 500.0f) {
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006A16D0(Thing *t) {
    f32 temp_f0;

    s32 var_v0;

    var_v0 = 0;
    if ((t->unkBA3 == 0) && (FIELD(&t->pull, u8, 0x27) == 0) && (t->pull.act[0] == 1)) {
        switch (t->pull.act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            func_00340560(t->pull.step, t->pull.pos, t->pos);
            temp_f0 = func_00191690(t->pull.step);
            t->pull.turn = t->pull.rot - t->rot[1];
            if ((temp_f0 <= 10.0f) || (var_v0 = 1, !(temp_f0 < 500.0f))) {
                var_v0 = 0;
            }
            break;
        }
    }
    return var_v0;
}
#endif
#endif

/* and does. */
void func_006A1790(Thing *t) {
    ACT(t, 1, 8)
}

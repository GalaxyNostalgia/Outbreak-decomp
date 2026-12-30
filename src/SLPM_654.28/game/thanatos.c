#include "thanatos.h"

/* GAME.BIN: enemy kind 0x2B: Thanatos, as he is let loose in scenario 5 (thanatos2.c: later, without an arm). He
   can't be killed: he follows them through the university, from floor to floor by a jump (7) where the hall is
   open (rooms 80 and 86), and through its doors (8), comes in after them (9), walks (6, 0) or runs (6, 1) at them
   and strikes (2). */

extern ThanatosFn D_00707AB0[]; /* the states, by action */
extern ThanatosFn D_00707AE0[]; /* 1: about, by step */
extern ThanatosFn D_00707AF8[]; /* 5: stands */
extern ThanatosFn D_00707B10[]; /* 2: strikes */
extern ThanatosFn D_00707B20[]; /* 3: hit */
extern ThanatosFn D_00707B38[]; /* 9: comes in */
extern ThanatosFn D_0023B288[]; /* 6: after them */
extern ThanatosFn D_0023B290[]; /* 7: jumps */
extern ThanatosFn D_0023B298[]; /* 0: starts */
extern ThanatosFn D_0023B2A0[]; /* 8: a door */
extern u16 D_00707B48[];        /* the motions in which it doesn't look at them: the first form's, */
extern u16 D_00707B58[];        /* the second's */
extern f32 D_00707B70[];        /* its first leap: ahead, up, and back down */
extern u8 D_00707B88[][5];      /* the layers a motion leaves alone */
extern u8 D_00707BA0[][4];      /* what it does next (16 of each): with nobody there, */
extern u8 D_00707BE0[][4];      /* with someone, */
extern u8 D_00707C20[][4];      /* near them */
extern s16 D_00707C3C[];        /* the headings to jump, by route point (room 80) */
extern void *D_00707D70[];
extern u8 D_0023B2A8[];         /* by strike: the frame from which it turns to them, */
extern s16 D_0023B2B0[];        /* how near its aim gets, */
extern s16 D_0023B2B8[];        /* its turn a frame, */
extern u8 D_0023B2C0[];         /* the motion, */
extern u8 D_0023B2C8[][2];      /* the sphere it is hit on, and how that grows back */
extern u8 D_0023B2D0[];         /* how it ends a run */
extern u8 D_0023B2D8[];         /* by the side it is hit from: a little, */
extern u8 D_0023B2E0[];         /* more, */
extern u8 D_0023B2E8[];         /* as it turns */
extern u8 D_0023B2EE[];         /* by route point: 1 up, else down (room 80) */
extern s16 D_0023B2F0[];
extern s16 D_0023B2F8[];
extern s16 D_0023B308[];        /* as D_00707C3C (room 86) */
extern u8 D_0023B310[];
extern void *D_0023B318[];
extern u8 D_0023BFE0;           /* it goes the way of unk96, not as it faces */
extern f32 D_0023BFE4;          /* a distance */
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern DrawObjFull *D_0023BFF0; /* who hit it */
extern DrawObjFull *D_0023BFF4; /* its target */
extern u8 D_0023BFF8;
extern s8 D_0023BFFC;
extern s16 D_0023C000;          /* (a loop's counter) */
extern s8 D_006F7700[][8];
extern f32 D_00239D54;

s32 func_00551550(u8 n, Thing *t, f32 *pos, void *out, s32 x);
void func_00551590(u8 how, u8 id, Thing *t);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
void func_00576820(Thing *t, u8 id, u8 a, s16 b);
s8 func_005CD370(f32 *out, s8 a, s8 b);
s8 func_00602870(f32 *out, const f32 *pos, s8 not, s8 of4);
s8 func_00602B40(Thing *t, u8 who, f32 *out, const f32 *to, const f32 *from);
s8 func_00602CF0(Thing *t, f32 *out, const f32 *to, const f32 *from);
s16 func_006031E0(u8 n);
ret_s8 func_0060E5B0(Thing *t, u8 *point, s32 *turn, f32 *pos);
void func_00683590(Thing *t, u8 n);
s8 *func_006A1ED0(EnemySet *e);
void func_006A1FE0(EnemySet *e, s8 *route);

s32 func_0060E010(Thing *t);
void func_006BED10(Thing *t);
void func_006BF240(Thing *t);
void func_006C0840(Thing *t);
s32 func_006C08F0(Thing *t);
s32 func_006C0950(Thing *t);
s32 func_006C0BE0(Thing *t);
s32 func_006C1150(Thing *t);
void func_006C1270(Thing *t, const f32 *to, s16 step);
u32 func_006C21E0(Thing *t);
u8 func_006C22E0(Thing *t, u8 how);
void func_006C31B0(Thing *t, s8 room, u8 door);
s32 func_006C3270(Thing *t, const f32 *to, u16 heading, u16 frames);
s32 func_006C3770(Thing *t, u8 door);
void func_006C4240(Thing *t);
void func_006C42C0(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void func_006C44D0(Thing *t);
s32 func_006C45B0(Thing *t);
void func_006C4640(Thing *t);
void func_006C4730(Thing *t);
s8 func_006C4850(u16 room, const f32 *pos);
s32 func_006C4A00(Thing *t);
s32 func_006C4AC0(Thing *t);
void func_006C4B00(Thing *t);
void func_006C4BA0(Thing *t);
s32 func_006C4DA0(Thing *t);
void func_006C4DB0(Thing *t, u8 who);
s32 func_006C4EE0(Thing *t);
s32 func_006C5210(Thing *t);

#define OWN_WAY     D_0023BFE0
#define DISTANCE    D_0023BFE4
#define HITTER      D_0023BFF0
#define TARGET      D_0023BFF4
#define K           D_0023C000
#define IS(t, i)    PLAYS(t, D_00707E90, i)
#define MOTION(t, m, start, blend) func_006C4300(t, m, 0, start, blend);

/* How far where it goes is. */
#define FAR(t) \
    D_0023BFEC = (t)->unkC44[0] - (t)->pos[0]; \
    D_0023BFE8 = (t)->unkC44[2] - (t)->pos[2]; \
    DISTANCE = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);

/* Turns to where it goes; slower on uneven floor (the last by its set). */
#define TURNS_AS(t, quick, how) \
    if ((t)->padC83 != 0) { \
        (t)->rot[1] += func_00605690(t, (t)->unkC44, quick, 0xE38, 0); \
    } else { \
        (t)->rot[1] += func_00605690(t, (t)->unkC44, (t)->unkBDA, 0x6AA4, how); \
    }
#define TURNS(t, quick) TURNS_AS(t, quick, (t)->unkC84)

/* The time is up. */
#define TIRES(t) \
    if (--(t)->unkE <= 0) { \
        func_006C4410(t); \
    }

/* Follows them (the door is shut after). */
#define TELLS() func_005405F0(0x50, 1, 0);

/* Each frame. */
void func_006BE760(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BE760(Thing *t) {
    if (t->def != 0) {
        func_006CFD10(t);
        return;
    }
    TARGET = t->target;
    func_006BED10(t);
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
    TARGET = t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, TARGET->kind);
    }
    if (t->act[0] != 3 && t->act[0] != 4 && t->act[0] != 10) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    }
    if (t->act[0] != 0 && t->act[0] != 4 && t->unk13F != 0) {
        func_006C4BA0(t);
    }
    if (t->act[0] != 3) {
        func_0060EB00(t);
    }
    func_006C4DB0(t, t->unkC26);
    if (t->act[0] != 0) {
        func_00576A70(t, 0);
    }
    func_0060EB00(t);
    D_00707AB0[t->act[0]](t);
    func_006C4B00(t);
    if (t->unkC82 == 0) {
        if (OWN_WAY != 0) {
            func_0060DD80(t);
        } else {
            func_0062CA30(t);
        }
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    if (t->act[0] != 10) {
        if (--WORK(t)->breath <= 0) {
            WORK(t)->breath = 30;
            func_001B79B0(t, 6, 0);
        }
    }
    func_006BE9F0(t, 0);
    func_006031B0(t);
    func_006C42C0(t);
    if (t->act[0] != 0 && t->act[0] != 10 && func_0060E010(t) != 0) {
        func_006BF240(t);
    }
}
#endif

/* Whether its set is in another room than ours. */
s32 func_0060E010(Thing *t) {
    return D_00306590.unk1C != D_0071A030[t->set].room;
}

/* a comes to b by 0x200 a frame. */
#define COMES_TO(a, b) \
    if ((a) < (b)) { \
        (a) += 0x200; \
        if ((a) >= (b)) { \
            (a) = (b); \
        } \
    } \
    if ((b) < (a)) { \
        (a) -= 0x200; \
        if ((b) >= (a)) { \
            (a) = (b); \
        } \
    }

/* Its head turns to who it is after (form 0 this one, 1 the other). */
void func_006BE9F0(Thing *t, u8 form);
#ifdef NON_MATCHING   /* first draft */
void func_006BE9F0(Thing *t, u8 form) {
    s16 to[4];
    f32 *a;
    f32 *b;
    f32 y;
    u16 m;

    TARGET = t->target;
    if (TARGET == NULL) {
        to[2] = 0;
        to[1] = 0;
        to[0] = 0;
    } else if (NOTICES(t) < 0xFA) {
        to[2] = 0;
        to[1] = 0;
        to[0] = 0;
    } else if (t->act[0] == 0 || t->act[0] == 3) {
        to[2] = 0;
        to[1] = 0;
        to[0] = 0;
    } else {
        for (K = 0;; K++) {
            if (form == 0) {
                m = D_00707B48[K];
                if (m == 0xFFFF) {
                    break;
                }
                if (PLAYS(t, D_00707E90, m)) {
                    to[2] = 0;
                    to[1] = 0;
                    to[0] = 0;
                    goto known;
                }
            } else {
                m = D_00707B58[K];
                if (m == 0xFFFF) {
                    break;
                }
                if (PLAYS(t, D_00709500, m)) {
                    to[2] = 0;
                    to[1] = 0;
                    to[0] = 0;
                    goto known;
                }
            }
        }
        b = BONE(TARGET, 11)->world[3];
        a = BONE(t, 22)->world[3];
        y = a[1];
        a[1] = b[1];
        b[1] = y;
        func_00346CD0(to, a, b);
        to[1] -= t->rot[1];
        if ((u16)to[1] < 0x8000) {
            if ((u16)to[1] > 0x4000) {
                to[1] = 0;
            } else if ((u16)to[1] > 0x2800) {
                to[1] = 0x2800;
            }
        } else if ((u16)to[1] < 0xC000) {
            to[1] = 0;
        } else if ((u16)to[1] < 0xD800) {
            to[1] = -0x2800;
        }
        if ((u16)to[0] < 0x8000) {
            if ((u16)to[0] > 0x1800) {
                to[0] = 0x1800;
            }
        } else if ((u16)to[0] < 0xEC00) {
            to[0] = -0x1400;
        }
    }
known:
    COMES_TO(WORK(t)->parts[0].ang[1], to[1])
    COMES_TO(WORK(t)->parts[0].ang[0], to[0])
    WORK(t)->parts[0].ang[2] = 0;
    func_0055C480(t, 0x12, WORK(t)->parts[0].ang);
}
#endif

/* Whether it runs against something (unk16C) and gets nowhere. */
#ifdef NON_MATCHING   /* first draft */
void func_006BED10(Thing *t) {
    if (FIELD(t, u8, 0x16C) == 0) {
        WORK(t)->stuck = 0;
    } else if (((s32)t->pos[0] & ~7) != ((s32)t->prevPos[0] & ~7)) {
        WORK(t)->stuck = 0;
    } else if (((s32)t->pos[2] & ~7) != ((s32)t->prevPos[2] & ~7)) {
        WORK(t)->stuck = 0;
    } else {
        WORK(t)->stuck++;
    }
}
#endif

/* What it is hit on comes back to its size after a strike. */
void func_006BEDC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BEDC0(Thing *t) {
    if ((s8)t->unkC80 != 0) {
        *(s8 *)&t->padC81 -= 1;
        if (*(s8 *)&t->padC81 <= 0) {
            *(s8 *)&t->padC81 = 1;
            t->unk1AC.v[2] += FIELD(t, f32, 0xC68);
            if (!(FIELD(t, f32, 0xC68) <= 0.0f)) {
                if (!(t->unk1AC.v[2] < t->unkC70.v[2])) {
                    t->unkC80 = 0;
                    t->unk1AC.v[2] = t->unkC70.v[2];
                }
            } else {
                if (t->unk1AC.v[2] <= t->unkC70.v[2]) {
                    t->unkC80 = 0;
                    t->unk1AC.v[2] = t->unkC70.v[2];
                }
            }
        }
    }
}
#endif

/* ---- 0: starts ---- */

void func_006BEE60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BEE60(Thing *t) {
    D_0023B298[t->act[1]](t);
}
#endif

/* 0: as its set says (unkC2B). */
void func_006BEE80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BEE80(Thing *t) {
    t->unkC94 &= ~0x20;
    TARGET = &D_00476DD0[func_0060DFA0(t) & 0xFF];
    t->target = TARGET;
    WORK(t)->unk4D = 0;
    WORK(t)->round = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 0;
    t->shadow = 0;
    WORK(t)->breath = 1;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkC = 60 / SKIP * D_0071A030[t->set].unk41;
    t->unkC = 180 / SKIP;
    t->unkC94 |= 0x201;
    t->unkBDA = 0x71C;
    t->unkBDC = 0x71C;
    WORK(t)->unk7A = 1;
    WORK(t)->stuck = 0;
    switch (t->unkC2B) {
    case 0:
        ACT(t, 5, 0)
        t->visible = 1;
        t->shadow = 1;
        break;
    case 1:
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unk54A = 0xF;
        t->unk32 = 0xFF;
        t->unkC = 10;
        D_0071A030[t->set].pos[0] = 4800;
        D_0071A030[t->set].pos[1] = 0;
        D_0071A030[t->set].pos[2] = 8700;
        break;
    case 2:
        ACT(t, 9, 0)
        t->unk54A = 0xF;
        t->unk32 = 0xFF;
        break;
    case 3:
        ACT(t, 9, 1)
        t->unk54A = 0xF;
        t->unk32 = 0xFF;
        break;
    case 4:
        func_006BF240(t);
        break;
    default:
        ACT4(t, 5, 0, 1, 0)
        t->visible = 1;
        t->shadow = 1;
        break;
    }
    MOTION(t, 0, 0.0f, 0.0f)
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    WORK(t)->unk8F = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->unkC26 = 0;
    t->maxHp = t->hp;
    for (K = 0; K < t->anims->per; K++) {
        t->layers[K].unk10[0xB] = 0;
    }
    WORK(t)->unk59 = 8;
    WORK(t)->unk6B = 12;
    t->unk1A8 = D_00707D70[0];
    t->unk1D8 = D_0023B318[0];
    SPHERE(t, 0)
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 16;
    t->unk552 = 22;
    t->unkC84 = 1;
}
#endif

/* It isn't in this room (any more). */
void func_006BF240(Thing *t) {
    ACT4(t, 10, 0, 1, 0)
    t->visible = 0;
    t->shadow = 0;
    t->unk32 = 0xFF;
}

/* 1: leaps into the hall (room 80), once its scene is played (event flag 0x9F). */
void func_006BF270(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BF270(Thing *t) {
    func_00576A70(t, 0);
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (EVENT(0x9F)) {
            t->unkC = 1;
        }
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->shadow = 1;
            MOTION(t, 17, 0.0f, 0.0f)
            func_0055C4B0(t);
            t->unkC2B = 0;
            D_0071A030[t->set].unk2E = 1;
            func_005403E0(0x9F, 1);
            t->unkC = 50 / SKIP;
            t->unkC44[0] = 4800.0f;
            t->unkC44[1] = 0.0f;
            t->unkC44[2] = 8700;
            t->unkC36 = 0x1E;
        }
        break;
    case 1:
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            t->act[3] = 1;
            t->unkE = 6 / SKIP;
        }
        break;
    case 2:
        t->act[2]++;
        JUMPS(t, 50.0f, 40.0f, 0.0f, -4.0f, 2.5f)
        JUMPS(t, D_00707B70[0], D_00707B70[1], 0.0f, D_00707B70[2], D_00707B70[3])
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkBA5 = 1;
        t->unk54A = 1;
        FLIES(t)
        break;
    case 4:
        func_0055C030(t, 1.0f);
        t->unkBA5 = 1;
        t->unk54A = 1;
        RISES(t)
        t->pos[2] += WORK(t)->vel[2];
        if (t->pos[1] < t->unk170) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            MOTION(t, 15, 0.0f, 10.0f)
            func_0055C4B0(t);
        }
        break;
    case 5:
        t->act[2]++;
        func_005AFD60(0x81, t->mtx, NULL, 0);
    case 6:
        if (DONE(t)) {
            t->act[2]++;
            t->unkC = 20 / SKIP;
        }
        break;
    case 7:
        t->unkC--;
        if (t->unkC <= 0) {
            func_006050D0(t);
            func_006C4410(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[3]++;
            t->unkE = 30 / SKIP;
            func_005403E0(0x42, 1);
        }
        break;
    case 2:
        t->unkE--;
        if (t->unkE <= 0) {
            t->act[3]++;
            TELLS()
        }
        break;
    }
}
#endif

/* ---- 10: it isn't here ---- */

void func_006BF790(Thing *t) {
    t->visible = 0;
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
}

/* ---- 1: about ---- */

void func_006BF7B0(Thing *t) {
    D_00707AE0[t->act[1]](t);
}

/* Off to jump to their floor. */
#define TO_JUMP(t) ACT4(t, 1, 4, 0xFF, 0)

/* 0: walks from point to point. */
void func_006BF7D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BF7D0(Thing *t) {
    f32 start;
    s8 was;

    HURT(t) |= 1;
    if (WORK(t)->sure == 0 && func_00604000(t, 0xFA) != 0) {
        func_006C4640(t);
        if (t->act[0] == 1 && t->act[1] == 0) {
            start = func_006C21E0(t);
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
        t->unkC9B = func_006022A0(t->pos, func_006C4850(ROOM(t), t->pos));
        func_00602250(t->unkC44, t->unkC9B);
        if (t->unkC9B == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].frame != 200) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0x7FF8) == 0) {
            t->act[2] = 2;
            MOTION(t, 7, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        WAITS(t, D_0023B2F8)
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].frame != 110) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    case 1:
        FAR(t)
        if (DISTANCE <= 100.0f) {
            D_0023BFF8 = rnd() & 0xF;
            if (D_0023BFF8 >= 14) {
                ACT4(t, 5, D_0023BFF8 & 1, 0xFF, 0)
                func_0055C030(t, 1.0f);
                return;
            }
            was = t->unkC9A;
            t->unkC9A = t->unkC9B;
            t->unkC9B = func_00602870(t->unkC44, t->pos, was, 0);
            if (t->unkC9B == 0xFF) {
                func_006C4410(t);
                return;
            }
            t->unkC36 = 0x44;
            t->act[2] = 1;
            WAITS(t, D_0023B2F8)
        }
        TURNS(t, t->unkBDC)
        func_0055C030(t, 1.0f);
        if (func_006C4EE0(t) != 0) {
            TO_JUMP(t)
            return;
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
    TIRES(t)
}
#endif

/* 1: turns round. */
void func_006BFD40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BFD40(Thing *t) {
    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        MOTION(t, 7, 0.0f, 10.0f)
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        MOTION(t, 7, 0.0f, 10.0f)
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

/* 2 and 3: runs from point to point. */
void func_006BFE80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006BFE80(Thing *t) {
    u8 begun;

    if (WORK(t)->sure == 0) {
        func_00604000(t, 0xFA);
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        if (t->unkC9B == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].frame != 110) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        if (func_006055F0(t, t->unkC44, 0x7FF8) == 0) {
            ACT4(t, 1, 2, 0xFF, 0)
        } else {
            t->act[2] = 1;
            t->act[3] = 0;
        }
        WAITS(t, D_0023B2F8)
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].frame != 110) {
            func_0055C520(t);
            MOTION(t, 4, 0.0f, 10.0f)
            HURT(t) = 0;
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    case 1:
        begun = 0;
        if ((u16)t->layers[0].frame != (u16)t->layers[1].frame && !(t->layers[1].unk0 < t->layers[1].unk4)) {
            func_0055C520(t);
            MOTION(t, 4, t->layers[0].unk0, 10.0f)
            HURT(t) = 0;
            begun = 1;
        }
        if (t->unkBD4 <= 100.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
            t->unkC36 = 0x44;
            if (func_006055F0(t, t->unkC44, 0x71C) == 0) {
                return;
            }
            t->act[2] = 1;
            WAITS(t, D_0023B2F8)
        }
        TURNS(t, t->unkBDC)
        if (begun == 0) {
            func_0055C030(t, 1.0f);
        }
        break;
    case 2:
        if (DONE(t)) {
            func_006C4410(t);
        }
        return;
    }
    TIRES(t)
}
#endif

/* 4: runs to where it can jump to their floor. */
void func_006C0220(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C0220(Thing *t) {
    s32 kind;
    s32 moved = 1;

    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        t->act[3] = 0;
        WAITS(t, D_0023B2F8)
        t->unkE *= 2;
        if (func_00549860(t->pos, WORK(t)->to, 0x20FFFF, 0, &kind) == 0) {
            *(Vec3 *)t->unkC44 = *(Vec3 *)WORK(t)->to;
        } else {
            t->unkC9B = func_00602A20(t->unkC44, WORK(t)->to, t->pos);
            if (t->unkC9B == 0xFF) {
                func_006C4410(t);
                return;
            }
        }
        t->unkC36 = 0x3B;
        if (func_006055F0(t, t->unkC44, 0x6388) == 0) {
            t->act[2] = 2;
            MOTION(t, 7, 0.0f, 10.0f)
            return;
        }
        if (!IS(t, 4)) {
            MOTION(t, 4, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].frame != 110) {
            MOTION(t, 3, 0.0f, 10.0f)
        } else {
            func_0055C030(t, 1.0f);
        }
        break;
    case 1:
        moved = 0;
        for (K = 0; K < 4; K++) {   /* (someone else in its way) */
            if (t->unkC26 != K && func_006035C0(t, &D_00476DD0[K], 0x4718, 170.0f, 0) != 0) {
                TARGET = &D_00476DD0[K];
                t->target = TARGET;
                t->unkC26 = K;
                ACT4(t, 6, 1, 5, 0)
                return;
            }
        }
        FAR(t)
        if (DISTANCE <= 100.0f) {
            t->unkC9A = t->unkC9B;
            if (func_006C08F0(t) != 0) {
                if (DISTANCE <= 30.0f) {
                    func_006C0840(t);
                    return;
                }
                t->act[2] = 4;
                MOTION(t, 5, 0.0f, 5.0f)
                func_0055C4B0(t);
            } else {
                t->unkC9B = func_00602A20(t->unkC44, WORK(t)->to, t->pos);
                if (t->unkC9B == 0xFF) {
                    func_006C4410(t);
                    return;
                }
                t->act[2] = 1;
                WAITS(t, D_0023B2F8)
            }
        }
        break;
    case 2:
        if (DONE(t)) {
            t->act[2]++;
            t->unkC = 2 / SKIP;
        }
        return;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2] = 1;
            BACK(t)
            MOTION(t, 4, 0.0f, 10.0f)
        }
        return;
    case 4:
        func_0055C030(t, 1.0f);
        if (func_006C3270(t, t->unkC44, WORK(t)->toRot, 20) != 0) {
            func_006C0840(t);
            return;
        }
        FAR(t)
        if (DISTANCE <= 30.0f) {
            func_006C0840(t);
        }
        return;
    }
    TURNS(t, (s16)(t->unkBDC * 2))
    if (moved == 0) {
        func_0055C030(t, 1.0f);
    }
    TIRES(t)
}
#endif

/* It is there: up or down. */
#ifdef NON_MATCHING   /* first draft */
void func_006C0840(Thing *t) {
    ACT4(t, 7, 0, 0xFF, 0)
    switch (ROOM(t)) {
    case 80:
        if (D_0023B2EE[WORK(t)->node] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 86:
        if (D_0023B310[WORK(t)->node] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = *(Vec3 *)WORK(t)->to;
    t->rot[1] = WORK(t)->toRot;
}
#endif

/* Whether it goes straight to where it jumps, */
s32 func_006C08F0(Thing *t) {
    if (WORK(t)->to[0] != t->unkC44[0]) {
        return 0;
    }
    if (WORK(t)->to[1] != t->unkC44[1]) {
        return 0;
    }
    return (WORK(t)->to[2] == t->unkC44[2]) & 0xFF;
}

/* or to the door. */
s32 func_006C0950(Thing *t) {
    if (t->unkABC[0] != t->unkC44[0]) {
        return 0;
    }
    if (t->unkABC[1] != t->unkC44[1]) {
        return 0;
    }
    return (t->unkABC[2] == t->unkC44[2]) & 0xFF;
}

/* ---- 5: stands ---- */

void func_006C09B0(Thing *t) {
    if (func_00604000(t, 0xFA) != 0) {
        func_006C4640(t);
        return;
    }
    HURT(t) |= 1;
    D_00707AF8[t->act[1]](t);
    TELLS()
}

/* 0 to 2: and then sees whether they have gone: through a door, or to another floor. */
void func_006C0A30(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C0A30(Thing *t) {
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
        D_0023BFFC = func_0055C030(t, 1.0f);
        t->unkE--;
        if (t->unkE <= 0) {
            if (D_0023BFFC != 0) {
                func_006C4410(t);
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        if (DONE(t)) {
            switch (func_006C0BE0(t) & 0xFF) {
            case 1:
                ACT4(t, 8, 0, 0xFF, 0)
                break;
            case 2:
            case 3:
                WORK(t)->apart = 300 / SKIP;
                if (func_006C4EE0(t) != 0) {
                    TO_JUMP(t)
                }
                break;
            default:
                func_006C4410(t);
                break;
            }
        }
        break;
    }
}
#endif

/* The door they went by: 1 it is on this floor, 2 over it, 3 under it (0: it sees someone, or there is none). */
#ifdef NON_MATCHING   /* first draft */
s32 func_006C0BE0(Thing *t) {
    s16 i;
    s8 a, b;

    if ((func_0060EF30(t) & 0xFF) == 0) {
        return 0;
    }
    if (ROOM(t) == 86) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (t->unkBF8[i] > 0xFA) {
            return 0;
        }
    }
    if (func_0060E5B0(t, &t->unkAD0, &t->unkAC8, t->unkABC) == 0) {
        return 0;
    }
    switch (ROOM(t)) {
    case 80:
    case 86:
        a = func_006C4850(ROOM(t), t->pos);
        b = func_006C4850(ROOM(t), t->unkABC);
        if (a == -1 || b == -1) {
            return 0;
        }
        if (a == b) {
            return 1;
        }
        if (a < b) {
            return 2;
        }
        if (b < a) {
            return 3;
        }
        return 0;
    }
    return 1;
}
#endif

/* ---- 2: strikes ---- */

void func_006C0D50(Thing *t) {
    D_00707B10[t->act[1]](t);
    TELLS()
}

/* What it can be hit on is larger for it. */
#define OPENS(t) \
    (t)->unkC80 = 1; \
    *(s8 *)&(t)->padC81 = 1; \
    (t)->unkC70.v[2] = (u32)D_0023B2C8[(t)->act[1]][0]; \
    FIELD(t, f32, 0xC68) = (u32)D_0023B2C8[(t)->act[1]][1];

/* From a frame on it turns to them, */
#define AIMS(t) \
    switch ((t)->act[3]) { \
    case 0: \
        if (!((t)->layers[0].unk0 < (u32)D_0023B2A8[(t)->act[1]])) { \
            if (func_006055F0(t, TARGET->unk38, 0x1554) == 0) { \
                (t)->act[3] = 1; \
                func_006C1270(t, TARGET->unk38, D_0023B2B8[(t)->act[1]]); \
            } else { \
                (t)->act[3] = 99; \
            } \
        } \
        break; \
    case 1: \
        if (func_006055F0(t, TARGET->unk38, D_0023B2B0[(t)->act[1]]) != 0) { \
            (t)->act[3]++; \
        } else if (func_006C1150(t) != 0) { \
            (t)->rot[1] += (t)->unk9A; \
        } \
        break; \
    }

/* 0, 1 and 3 */
void func_006C0DA0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C0DA0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        MOTION(t, D_0023B2C0[t->act[1]], 0.0f, 10.0f)
        if (func_006055F0(t, TARGET->unk38, 0x1554) == 0) {
            func_006C1270(t, TARGET->unk38, 0xB6);
        }
        OPENS(t)
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        if (func_006055F0(t, TARGET->unk38, 0x1554) == 0) {
            func_006C1270(t, TARGET->unk38, 0xB6);
        }
        OPENS(t)
        MOTION(t, D_0023B2C0[t->act[1]], 0.0f, 10.0f)
        func_0055C4B0(t);
        break;
    case 1:
        if (func_006055F0(t, TARGET->unk38, 0x1554) != 0) {
            t->act[2] = 2;
            t->unkC = -1;
        }
    case 2:
        func_0055C030(t, 1.0f);
        if (OVER(t)) {
            func_006C4410(t);
        }
        break;
    }
    AIMS(t)
}
#endif

/* in these frames of each. */
s32 func_006C1150(Thing *t) {
    switch ((u16)t->layers[0].frame) {
    case 300:
        if (!(t->layers[0].unk0 < 30.0f) && t->layers[0].unk0 <= 44.0f) {
            return 1;
        }
        break;
    case 203:
        if (!(t->layers[0].unk0 < 16.0f) && t->layers[0].unk0 <= 32.0f) {
            return 1;
        }
        break;
    case 301:
        if (!(t->layers[0].unk0 < 158.0f) && t->layers[0].unk0 <= 168.0f) {
            return 1;
        }
        break;
    case 313:
        if (!(t->layers[0].unk0 < 16.0f) && t->layers[0].unk0 <= 36.0f) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Its turn a frame to `to` (unk9A, by step), and for how many (unkC). */
#ifdef NON_MATCHING   /* first draft */
void func_006C1270(Thing *t, const f32 *to, s16 step) {
    Vec3 v;
    s32 d;
    s32 a;

    v = *(Vec3 *)to;
    a = (u16)t->rot[1];
    d = func_00346C50(t->pos, &v.x) & 0xFFFF;
    if ((u32)d < (u32)a) {
        d += 0x10000;
    }
    d -= a;
    if ((u32)d > 0x8000) {
        t->unk9A = -(step * SKIP);
        t->unkC = (u32)(d - 0x8000) / (u32)(step * SKIP);
    } else {
        t->unk9A = step * SKIP;
        t->unkC = (u32)d / (u32)(step * SKIP);
    }
}
#endif

/* 2 */
void func_006C1350(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C1350(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 1;
        MOTION(t, 20, 0.0f, 10.0f)
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 1;
        MOTION(t, 20, 0.0f, 10.0f)
        break;
    case 1:
        if (DONE(t)) {
            func_006C4410(t);
            return;
        }
        break;
    }
    AIMS(t)
}
#endif

/* ---- 6: after them ---- */

void func_006C1530(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C1530(Thing *t) {
    TARGET = t->target;
    if (t->target == NULL) {
        func_006C4410(t);
        return;
    }
    if (WORK(t)->round == 0) {
        *(Vec3 *)t->unkC44 = *(Vec3 *)TARGET->unk38;
    }
    D_0023B288[t->act[1]](t);
    TELLS()
}
#endif

/* By the route points. */
#define BY_POINTS(t) \
    (t)->unkC9A = (t)->unkC9B; \
    (t)->unkC9B = func_00602B40(t, (t)->unkC26, (t)->unkC44, TARGET->unk38, (t)->pos); \
    (t)->unkE = 600 / SKIP;

/* Something between them: round it by the points; else straight on. */
#define FINDS_WAY(t, how) \
    if (func_006C4AC0(t) != 0) { \
        if (WORK(t)->round != 0) { \
            t->unkE--; \
            if (t->unkE <= 0 || WORK(t)->stuck >= 30) { \
                DISTANCE = 0.0f; \
            } else { \
                FAR(t) \
            } \
        } else { \
            DISTANCE = 0.0f; \
        } \
        if (DISTANCE <= 100.0f) { \
            BY_POINTS(t) \
        } \
        WORK(t)->round = 1; \
    } else { \
        WORK(t)->round = 0; \
        D_0023BFEC = (t)->unkC44[0] - (t)->pos[0]; \
        D_0023BFE8 = (t)->unkC44[2] - (t)->pos[2]; \
        if (func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8) <= 100.0f) { \
            BY_POINTS(t) \
        } \
        (t)->unkC44[0] = TARGET->unk38[0]; \
        (t)->unkC44[2] = TARGET->unk38[2]; \
    } \
    TURNS_AS(t, (t)->unkBDC, how)

/* 0: walks. */
void func_006C15C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C15C0(Thing *t) {
    f32 start;

    HURT(t) |= 1;
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        WORK(t)->round = 0;
        if (func_006055F0(t, t->unkC44, 0x7FF8) == 0) {
            t->act[2] = 2;
            MOTION(t, 7, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        if (!IS(t, 3)) {
            MOTION(t, 3, 0.0f, 10.0f)
        }
        break;
    case 1:
        start = func_006C21E0(t);
        if (start != 0.0f) {
            t->act[1] = 1;
            func_0055C520(t);
            MOTION(t, 4, start, 10.0f)
            t->act[3] = D_0023B2D0[rnd() & 7];
            HURT(t) = 0;
            return;
        }
        func_0055C030(t, 1.0f);
        if (NOTICES(t) < 0xFA) {
            func_006C4410(t);
            return;
        }
        if (func_006035C0(t, TARGET, 0x4718, 170.0f, 0) != 0) {
            func_006C4730(t);
            return;
        }
        if (func_006C4EE0(t) != 0) {
            TO_JUMP(t)
            return;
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
    FINDS_WAY(t, t->unkC84)
}
#endif

/* 1: runs; and ends it (act[3]) near them, or with a blow (5, 6). */
void func_006C1AC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C1AC0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[3] = D_0023B2D0[rnd() & 7];
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        WORK(t)->round = 0;
        if (func_006055F0(t, t->unkC44, 0x7FF8) == 0) {
            t->act[2] = 3;
            HURT(t) |= 1;
            MOTION(t, 7, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        if (!IS(t, 4)) {
            func_0055C520(t);
            MOTION(t, 4, 0.0f, 10.0f)
        }
        HURT(t) = 0;
        break;
    case 1:
        func_0055C030(t, 1.0f);
        for (K = 0; K < 4; K++) {
            if (t->unkC26 != K && func_006035C0(t, &D_00476DD0[K], 0x4718, 170.0f, 0) != 0) {
                TARGET = &D_00476DD0[K];
                t->target = TARGET;
                t->unkC26 = K;
                t->act[2] = 5;
                return;
            }
        }
        if (func_006C4EE0(t) != 0) {
            TO_JUMP(t)
            return;
        }
        switch (func_006C22E0(t, t->act[3]) & 0xFF) {
        case 1:
        case 2:
            t->act[2] = 2;
            MOTION(t, 5, 0.0f, 5.0f)
            func_0055C4B0(t);
            HURT(t) |= 1;
            return;
        case 3:
            t->act[2] = 5;
            break;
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
            t->unkC = 4 / SKIP;
            MOTION(t, 4, 0.0f, 10.0f)
        }
        return;
    case 4:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2] = 1;
            BACK(t)
            HURT(t) = 0;
        }
        return;
    case 5:
        func_0055C030(t, 1.0f);
        switch ((u16)((u32)t->layers[0].unk0 & 0xFFFF & 0x7FFE)) {
        case 14:
        case 30:
        case 44:
            t->act[2]++;
            HURT(t) |= 1;
            WORK(t)->vel[2] = 6.0f;
            t->unkD4 = D_00239D54;
            func_001B79B0(t, 0x33, 0);
            MOTION(t, 6, 16.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        break;
    case 6:
        func_0055C030(t, 1.0f);
        if (OVER(t)) {
            func_006C4410(t);
            return;
        }
        if (!(t->layers[0].unk0 < 36.0f)) {
            if (!(WORK(t)->vel[2] <= 0.0f)) {
                ROOT(t)[2] += WORK(t)->vel[2];
                WORK(t)->vel[2] += t->unkD4;
            }
        }
        return;
    }
    FINDS_WAY(t, 1)
}
#endif

/* They are over three metres off as it walks: the frame of the run's motion to go on with (0: not now). */
#ifdef NON_MATCHING   /* first draft */
u32 func_006C21E0(Thing *t) {
    if (t->unkBD4 <= 300.0f) {
        return 0;
    }
    if ((u16)t->layers[0].frame != 200) {
        return 1;
    }
    switch ((u8)((u32)t->layers[0].unk0 & 0xFF & 0x7E)) {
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

/* Whether it is near enough to end its run the way it means to. */
u8 func_006C22E0(Thing *t, u8 how) {
    if (NOTICES(t) < 0xFA) {
        return how;
    }
    switch (how) {
    case 1:
        if (t->unkBD4 <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (t->unkBD4 <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (t->unkBD4 <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* ---- 7: jumps to another floor ---- */

void func_006C23B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C23B0(Thing *t) {
    TARGET = t->target;
    if (t->target == NULL) {
        func_006C4410(t);
        return;
    }
    D_0023B290[t->act[1]](t);
    TELLS()
}
#endif

/* Crouches, */
#define CROUCHES(t) \
    case 1: \
        func_0055C030(t, 1.0f); \
        if (!((t)->layers[0].unk0 < 36.0f)) { \
            (t)->act[2]++; \
        } \
        break; \
    case 2: \
        func_0055C030(t, 1.0f); \
        (t)->unkBA5 = 1; \
        (t)->unk54A = 1; \
        FLIES(t) \
        break;
/* and lands. */
#define LANDS(t) \
        (t)->unkBA5 = 1; \
        (t)->unk54A = 1; \
        RISES(t) \
        (t)->pos[2] += WORK(t)->vel[2]; \
        if ((t)->pos[1] < (t)->unk170) { \
            (t)->act[2]++; \
            (t)->pos[1] = (t)->unk170; \
            MOTION(t, 15, 0.0f, 10.0f) \
            func_0055C4B0(t); \
        } \
        break; \
    case 4: \
        (t)->act[2]++; \
        func_005AFD60(0x81, (t)->mtx, NULL, 0); \
    case 5: \
        func_0055C030(t, 1.0f); \
        if (OVER(t)) { \
            func_006C4410(t); \
        } \
        break;

/* 0: up. */
void func_006C2410(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C2410(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (!IS(t, 14)) {
            MOTION(t, 14, 0.0f, 20.0f)
        }
        switch (ROOM(t)) {
        case 80:
            if (WORK(t)->node == 22) {
                JUMPS(t, 15.0f, 45.0f, -0.0f, -3.0f, -0.0f)
            } else {
                JUMPS(t, 15.0f, 55.0f, -0.0f, -3.0f, -0.0f)
            }
            break;
        case 86:
            JUMPS(t, 7.0f, 55.0f, -0.0f, -3.0f, -0.0f)
            break;
        }
        break;
    CROUCHES(t)
    case 3:
        LANDS(t)
    }
}
#endif

/* 1: down. */
void func_006C27B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C27B0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (!IS(t, 14)) {
            MOTION(t, 14, 0.0f, 20.0f)
        }
        switch (ROOM(t)) {
        case 80:
            JUMPS(t, 15.0f, 24.0f, -0.0f, -4.0f, -0.0f)
            break;
        case 86:
            JUMPS(t, 8.0f, 20.0f, -0.0f, -3.0f, -0.0f)
            break;
        }
        break;
    CROUCHES(t)
    case 3:
        func_0055C030(t, 1.0f);
        LANDS(t)
    }
}
#endif

/* ---- 8: after them through a door ---- */

void func_006C2B20(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C2B20(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}
#endif

/* 0: goes to it. */
void func_006C2B40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C2B40(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        if (func_0060E5B0(t, &t->unkAD0, &t->unkAC8, t->unkABC) == 0) {
            func_006C4410(t);
            return;
        }
        t->unkC36 = 0x47;
        goto on;
    case 0:
        if (func_00551550(t->unkAD0, t, t->unkABC, &t->unkAC8, 0) == 0) {
            return;
        }
on:
        t->act[2] = 1;
        WORK(t)->round = 0;
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkABC;
        t->unkE = 600 / SKIP;
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602CF0(t, t->unkC44, t->unkABC, t->pos);
        if (func_006055F0(t, t->unkC44, 0x7FF8) == 0) {
            t->act[2] = 2;
            MOTION(t, 7, 0.0f, 10.0f)
            func_0055C4B0(t);
            return;
        }
        if (!IS(t, 3)) {
            MOTION(t, 3, 0.0f, 10.0f)
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        for (K = 0; K < 4; K++) {
            if (func_006035C0(t, &D_00476DD0[K], 0x4718, 170.0f, 0) != 0) {
                TARGET = &D_00476DD0[K];
                t->target = TARGET;
                t->unkC26 = K;
                func_006C4730(t);
                return;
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
    FAR(t)
    if (DISTANCE <= 100.0f) {
        if (func_006C0950(t) != 0) {
            ACT4(t, 8, 1, 0xFF, 0)
            return;
        }
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602CF0(t, t->unkC44, t->unkABC, t->pos);
        t->unkE = 600 / SKIP;
    }
    TURNS(t, t->unkBDC)
}
#endif

/* 1: through it (it kicks it open, or pushes): and it is gone from here. */
void func_006C2F60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C2F60(Thing *t) {
    u8 on;
    u8 room = 0;
    u8 door;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3C;
    case 0:
        switch (func_00551C20(t->unkAD0)) {
        case 2:
        case 3:
        case 4:
            t->act[2] = 1;
            MOTION(t, 23, 0.0f, 10.0f)
            break;
        case 5:
        case 6:
            func_00683590(t, t->unkAD0);
        case 1:
            t->act[2] = 2;
            MOTION(t, 18, 0.0f, 10.0f)
            break;
        }
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            MOTION(t, 18, 0.0f, 10.0f)
        }
        break;
    case 2:
        if (DONE(t)) {
            t->act[2]++;
            func_005405F0(0x51, 1, 0);
            if (func_005519C0(t->unkAD0, &on, &room, &door) != 0 && on == 0) {
                func_006C4410(t);
            }
            t->unkC = 240 / SKIP;
            MOTION(t, 3, 0.0f, 10.0f)
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            func_006C31B0(t, room, t->unkAD0);
            t->unkC36 = 0x48;
        }
        break;
    }
    func_006C3270(t, t->unkABC, t->unkAC8, 40);
}
#endif

/* Its set goes to another room. */
#ifdef NON_MATCHING   /* first draft */
void func_006C31B0(Thing *t, s8 room, u8 door) {
    s8 *route;
    f32 pos[4];

    route = func_006A1ED0(&D_0071A030[t->set]);
    if (route != NULL) {
        func_006A1FE0(&D_0071A030[t->set], route);
    }
    func_005CD370(pos, room, (s8)ROOM(t));
    func_00576820(t, door, 0x23, rnd() & 7);
}
#endif

/* To a place and a heading, in so many frames; whether it is there. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006C3270(Thing *t, const f32 *to, u16 heading, u16 frames) {
    Vec3 v;
    s16 way[4];
    s32 n;
    s32 a;
    s32 b;
    s32 d;

    v = *(Vec3 *)to;
    switch (t->act[3]) {
    case 0:
        OWN_WAY = 1;
        t->act[3]++;
        D_0023BFEC = t->pos[0] - v.x;
        D_0023BFE8 = t->pos[2] - v.z;
        DISTANCE = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        ROOT(t)[0] = 0.0f;
        ROOT(t)[1] = 0.0f;
        n = frames / SKIP;
        WORK(t)->vel[2] = ROOT(t)[2] = DISTANCE / n;
        t->unkC = n;
        b = heading;
        a = (u16)t->rot[1];
        if ((u32)a < (u32)b) {
            d = b - a;
        } else {
            d = a - b;
        }
        if ((u32)d > 0x8000) {
            d = 0x10000 - d;
        }
        if ((u32)b < (u32)a) {
            b += 0x10000;
        }
        if ((u32)(b - a) > 0x8000) {
            t->unk9A = -((u32)d / (u32)n);
        } else {
            t->unk9A = (u32)d / (u32)n;
        }
        func_00346CD0(way, t->pos, &v.x);
        t->unk96 = way[1];
        return 0;
    case 1:
        OWN_WAY = 1;
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[3]++;
            *(Vec3 *)t->pos = *(Vec3 *)t->unkC44;
            t->rot[1] = heading;
            return 1;
        }
        ROOT(t)[2] = WORK(t)->vel[2];
        t->rot[1] += t->unk9A;
        return 0;
    }
    return 1;
}
#endif

/* ---- 9: comes in ---- */

void func_006C3480(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_00707B38[t->act[1]](t);
}

/* 0: by the door its set says; or (from 0x10 on) through a wall, */
void func_006C34C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C34C0(Thing *t) {
    u8 door;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->act[3] = 0;
        t->visible = 1;
        t->shadow = 1;
        t->unkAB8 = 0;
        t->unkAB9 = 0;
        door = D_0071A030[t->set].door;
        TELLS()
        if (door < 0x10) {
            func_00551590(1, door, t);
            switch (func_00551C20(door)) {
            case 2:
            case 3:
            case 4:
                t->unkC = 90 / SKIP;
                MOTION(t, 0, 0.0f, 0.0f)
                break;
            case 5:
            case 6:
                t->unkC = 1;
                func_00683590(t, door);
                break;
            case 1:
                t->unkC = 1;
                break;
            }
            t->rot[1] = t->unkAC8;
            *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
        } else {
            t->unkE = 120 / SKIP;
            switch (func_006C3770(t, door) & 0xFF) {
            case 0:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                MOTION(t, 3, 0.0f, 0.0f)
                break;
            case 1:
                t->act[1] = 1;
                t->act[2] = 0;
                t->act[3] = 0;
                MOTION(t, 6, 0.0f, 0.0f)
                break;
            default:
                t->act[1] = 2;
                t->act[2] = 0;
                t->act[3] = 0;
                MOTION(t, 3, 0.0f, 0.0f)
                t->rot[1] = t->unkAC8;
                *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
                break;
            }
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            t->act[2]++;
            MOTION(t, 18, 0.0f, 10.0f)
        }
        t->unkC82 = 1;
        break;
    case 2:
        if (DONE(t)) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
}
#endif

#define AT(t, x, y, z, heading) \
    (t)->pos[0] = x; \
    (t)->pos[1] = y; \
    (t)->pos[2] = z; \
    (t)->rot[1] = heading;

/* where the walls are: 1 it breaks through, 0 the hole is there already, 2 none. */
s32 func_006C3770(Thing *t, u8 door) {
    switch (ROOM(t)) {
    case 81:
        AT(t, 6945, 0.0f, 9168, -0x8000)
        return 0;
    case 83:
        if (EVENT(0x3E)) {
            AT(t, 6945, 0.0f, 8954, 0)
            return 0;
        }
        AT(t, 6945, 0.0f, 8918, 0)
        return 1;
    case 86:
        AT(t, 8429, 400.0f, 8156, -0x8000)
        return 0;
    case 91:
        if (EVENT(0x6C)) {
            AT(t, 8429, 400.0f, 8043, 0)
            return 0;
        }
        AT(t, 8428, 400.0f, 7985, 0)
        return 1;
    }
    func_00551590(2, door - 0x10, t);
    return 2;
}

/* 1: breaks through it, */
void func_006C3940(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C3940(Thing *t) {
    switch (t->act[2]) {
    case 0:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 26.0f)) {
            t->act[2]++;
            switch (ROOM(t)) {
            case 83:
                func_005403E0(0x3E, 1);
                func_0058EC30(2.0f, 0, 0, 30 / SKIP);
                break;
            case 91:
                func_005403E0(0x6C, 1);
                func_0058EC30(2.0f, 0, 0, 30 / SKIP);
                break;
            }
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (OVER(t)) {
            t->act[2]++;
            t->unkC = 120 / SKIP;
            MOTION(t, 3, 0.0f, 10.0f)
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkC--;
        if (t->unkC <= 0) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
}
#endif

/* 2: walks in. */
void func_006C3B20(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C3B20(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC = 180 / SKIP;
        break;
    case 1:
        t->unkC--;
        if (t->unkC <= 0) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
    func_0055C030(t, 1.0f);
    TELLS()
}
#endif

/* ---- 3: hit ---- */

void func_006C3BD0(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    HITTER = t->unk11C;
    D_00707B20[t->act[1]](t);
}

/* In the middle of turning round: as if it had. */
#define TURNED(t) \
    (t)->rot[1] += -0x8000; \
    func_0018F7F0(BONE(t, 1)->local[0]);
#define IN_TURN(t) (IS(t, 7) && !((t)->layers[0].unk0 < 40.0f))

/* Over it, and on (told the others when it has unkC94 & 0x20). */
#define GETS_OVER(t) \
    case 1: \
        func_0055C030(t, 1.0f); \
        if (OVER(t)) { \
            if ((t)->unkC94 & 0x20) { \
                (t)->unkC36 = 0x58; \
            } \
            func_006C4410(t); \
        } \
        break;

#define FLINCHES(t, side) \
    switch ((t)->act[2]) { \
    case 0: \
        func_0060DE90(t, (t)->kind); \
    case 0xFF: \
        if (IN_TURN(t)) { \
            TURNED(t) \
            MOTION(t, D_0023B2E8[(t)->unkB1F], 0.0f, 10.0f) \
        } else { \
            MOTION(t, side[(t)->unkB1F], 0.0f, 10.0f) \
        } \
        if ((t)->act[2] == 0xFF) { \
            (t)->unkC36 = 0x3E; \
        } \
        (t)->act[2] = 1; \
        break; \
    GETS_OVER(t) \
    }

/* 0 and 5: a little, */
void func_006C3C20(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C3C20(Thing *t) {
    FLINCHES(t, D_0023B2D8)
}
#endif

/* 1 and 2: more, */
void func_006C3D80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C3D80(Thing *t) {
    FLINCHES(t, D_0023B2E0)
}
#endif

/* 3: it stops it, */
void func_006C3EE0(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        if (IN_TURN(t)) {
            TURNED(t)
        }
        MOTION(t, 16, 0.0f, 10.0f)
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    GETS_OVER(t)
    }
}

/* 4: brings it down, for a while. */
void func_006C4000(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C4000(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
    case 0xFF:
        if (IN_TURN(t)) {
            TURNED(t)
        }
        MOTION(t, 12, 0.0f, 10.0f)
        func_0055C4B0(t);
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        if (DONE(t)) {
            t->act[2]++;
            MOTION(t, 19, 0.0f, 10.0f)
        }
        break;
    case 2:
        if (DONE(t)) {
            t->act[2]++;
            t->unk10 = func_00603260(t, t->unkC2A);
            MOTION(t, 25, 0.0f, 10.0f)
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        if (--t->unk10 <= 0) {
            t->act[2]++;
            MOTION(t, 24, 0.0f, 10.0f)
            func_0055C4B0(t);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        if (OVER(t)) {
            func_006C4410(t);
        }
        break;
    }
}
#endif

/* ---- what they share ---- */

/* The end of a motion that turns it a quarter round. */
#ifdef NON_MATCHING   /* first draft */
void func_006C4240(Thing *t) {
    if (PLAYS(t, D_00709500, 1) && !(t->layers[0].unk0 < 240.0f) && t->layers[0].unk0 <= 770) {
        t->rot[1] += 0x4000;
        func_0018F7F0(BONE(t, 1)->local[0]);
    }
}
#endif

/* The other consoles are told. */
void func_006C42C0(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* Starts a motion, over blend frames; set: which layers go on as they are. */
#ifdef NON_MATCHING   /* first draft */
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    func_006C4240(t);
    for (K = 0; K < t->anims->per; K++) {
        t->layers[K].unk10[0xB] = D_00707B88[set][K];
    }
    func_006030A0(t, motion, (u32)blend, start);
    func_0055C4E0(t);
}
#endif

/* An action is over. */
void func_006C4410(Thing *t) {
    WORK(t)->sure = 0;
    WORK(t)->round = 0;
    t->unkC2E = 0;
    func_006C44D0(t);
    t->unk1A8 = D_00707D70[0];
    t->unk1D8 = D_0023B318[0];
    SPHERE(t, 0)
    func_006C45B0(t);
}

/* What comes next: nobody there, */
#ifdef NON_MATCHING   /* first draft */
void func_006C44D0(Thing *t) {
    if (func_006C45B0(t) != 0) {
        return;
    }
    func_006C4A00(t);
    D_0023BFF8 = rnd() & 0xF;
    for (K = 0; K < 4; K++) {
        t->act[K] = D_00707BA0[D_0023BFF8][K];
    }
    t->act[2] = 0xFF;
    WAITS(t, D_0023B2F0)
}
#endif

/* (another console's: it stands and waits to be told) */
#ifdef NON_MATCHING   /* first draft */
s32 func_006C45B0(Thing *t) {
    if ((func_0060EF30(t) & 0xFF) == 0) {
        ACT(t, 5, 0)
        WAITS(t, D_0023B2F0)
        return 1;
    }
    return 0;
}
#endif

/* someone, */
#ifdef NON_MATCHING   /* first draft */
void func_006C4640(Thing *t) {
    if (func_006C45B0(t) != 0) {
        return;
    }
    D_0023BFF8 = rnd() & 0xF;
    for (K = 0; K < 3; K++) {
        t->act[K] = D_00707BE0[D_0023BFF8][K];
    }
    t->act[2] = 0xFF;
    t->act[3] = 0;
    WORK(t)->sure = D_00707BE0[D_0023BFF8][3];
    WAITS(t, D_0023B2F0)
}
#endif

/* and near them. */
#ifdef NON_MATCHING   /* first draft */
void func_006C4730(Thing *t) {
    if (func_006C45B0(t) != 0) {
        return;
    }
    D_0023BFF8 = rnd() & 0xF;
    for (K = 0; K < 3; K++) {
        t->act[K] = D_00707C20[D_0023BFF8][K];
    }
    t->act[2] = 0xFF;
    WORK(t)->sure = D_00707C20[D_0023BFF8][3];
    WAITS(t, D_0023B2F0)
    t->unk12 = func_006031E0(t->unkC88);
    if (FIELD(TARGET, u8, 0xB9B) == 2 && t->act[1] == 2) {
        t->act[1] = 1;
    }
}
#endif

/* Some frames at random (1 at least), by row n. */
#ifdef NON_MATCHING   /* first draft */
s16 func_006031E0(u8 n) {
    s16 r = D_006F7700[n][rnd() & 7] / SKIP;

    if (r == 0) {
        r = 1;
    }
    return r;
}
#endif

/* The floor of the hall (rooms 80 and 86) a place is on: -1 none. */
s8 func_006C4850(u16 room, const f32 *pos) {
    switch (room) {
    case 80:
        if (!(pos[1] <= -10.0f) && pos[1] < 10.0f) {
            return 0;
        }
        if (!(pos[1] <= 230.0f) && pos[1] < 250.0f) {
            return 1;
        }
        if (!(pos[1] <= 390.0f) && pos[1] < 410.0f) {
            return 2;
        }
        if (!(pos[1] <= 0.0f) && pos[1] < 240.0f) {
            return 1;
        }
        if (!(pos[1] <= 240.0f) && pos[1] < 400.0f) {
            return 2;
        }
        break;
    case 86:
        if (!(pos[1] <= -10.0f) && pos[1] < 10.0f) {
            return 0;
        }
        if (!(pos[1] <= 390.0f) && pos[1] < 410.0f) {
            return 1;
        }
        break;
    }
    return -1;
}

/* Which player is close behind it. */
s32 func_006C4A00(Thing *t) {
    DrawObjFull *o = D_00476DD0;

    BACK(t)
    for (K = 0; K < 4; K++, o++) {
        if (func_006035C0(t, o, 0x5550, 500.0f, 0x14) != 0) {
            BACK(t)
            return (s8)K;
        }
    }
    BACK(t)
    return -1;
}

/* Whether something is between it and them. */
s32 func_006C4AC0(Thing *t) {
    s32 kind;

    return func_00549860(t->pos, TARGET->unk38, 0x20FFFF, 0, &kind) != 0;
}

/* Now and then: its parts are shown, but the one that is shot off (event flags 0x77 and 0x78). */
#ifdef NON_MATCHING   /* first draft */
void func_006C4B00(Thing *t) {
    s16 i;

    if (--WORK(t)->unk7A <= 0) {
        WORK(t)->unk7A = 300 / SKIP;
        for (i = 0; i < 4; i++) {
            t->parts[i] = 1;
        }
        if (EVENT(0x77)) {
            t->parts[3] = 0;
        }
        if (EVENT(0x78)) {
            t->parts[3] = 0;
        }
    }
}
#endif

/* Hit: nothing kills it; it stops it, or brings it down (func_006C4DA0). */
#ifdef NON_MATCHING   /* first draft */
void func_006C4BA0(Thing *t) {
    Rot4 to;
    s8 how;

    func_00603260(t, t->unkC2A);
    HITTER = func_00605D80(t);
    t->unk11C = HITTER;
    func_00346DE0(t, HITTER, &to);
    t->unkB1F = (u16)(t->rot[1] - to.v[1]) >> 13;
    t->unk10 = 8 / SKIP;
    how = func_0060F0C0(t, HITTER, 1000);
    D_006F74F0[t->pad140[1]](t, 0x2B);
    func_006352F0(HITTER);
    if (func_006C4DA0(t) != 0) {
        ACT4(t, 3, 4, 0xFF, 0)
        switch (ROOM(t)) {
        case 85:
            func_005403E0(0x77, 1);
            break;
        case 86:
            func_005403E0(0x78, 1);
            break;
        }
        return;
    }
    if (how == 2) {
        ACT4(t, 3, 3, 0xFF, 0)
        t->unk32 = 0xFF;
        func_006057B0(t, t->unkC24);
        return;
    }
    switch (t->pad140[0]) {
    case 0:
        func_006057B0(t, t->unkC24);
        if (t->unkC94 & 0x20) {
            t->unkC36 = 0x58;
        }
        break;
    case 1:
    case 2:
        ACT4(t, 3, 1, 0xFF, 0)
        func_006057B0(t, t->unkC24);
        break;
    }
}
#endif

/* Whether what hit it was strong enough. */
s32 func_006C4DA0(Thing *t) {
    return (t->pad143[0] & 0x40) != 0;
}

/* How long who it is after has been on another floor, seen (five seconds at most). */
#ifdef NON_MATCHING   /* first draft */
void func_006C4DB0(Thing *t, u8 who) {
    s8 a, b;

    switch (ROOM(t)) {
    case 80:
    case 86:
        if (t->unkBF8[who] < 0xFA) {
            WORK(t)->apart = 0;
            return;
        }
        a = func_006C4850(ROOM(t), t->pos);
        b = func_006C4850(TARGET->unk1E2, TARGET->unk38);
        if (a == b) {
            WORK(t)->apart = 0;
            return;
        }
        if (ROOM(t) == 80 && ((a == 1 && b == 2) || (a == 2 && b == 1))) {
            WORK(t)->apart = 0;
            return;
        }
        if (++WORK(t)->apart >= 300 / SKIP) {
            WORK(t)->apart = 300 / SKIP;
        }
        break;
    default:
        WORK(t)->apart = 0;
        break;
    }
}
#endif

/* Not from here: again in a second. */
#define NOT_YET(t) \
    WORK(t)->apart -= (s16)(60 / SKIP); \
    return 0;

/* That long: it looks for a place to jump to their floor. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006C4EE0(Thing *t) {
    s8 floor;
    s8 n;

    if ((func_0060EF30(t) & 0xFF) == 0) {
        return 0;
    }
    if (WORK(t)->apart < 300 / SKIP) {
        return 0;
    }
    floor = func_006C4850(ROOM(t), t->pos);
    switch (ROOM(t)) {
    case 80:
        if (floor == -1) {
            NOT_YET(t)
        }
        n = func_006022A0(t->pos, (s8)(floor + 3));
        if (n == -1) {
            NOT_YET(t)
        }
        if ((s8)(floor + 3) == 3 && func_006C4850(TARGET->unk1E2, TARGET->unk38) == 1) {
            n = 22;
        }
        t->unkC9B = n;
        WORK(t)->node = n;
        func_00602250(WORK(t)->to, t->unkC9B);
        WORK(t)->toRot = D_00707C3C[t->unkC9B];
        return 1;
    case 86:
        if (floor == -1) {
            NOT_YET(t)
        }
        n = func_006022A0(t->pos, floor);
        if (n == -1) {
            NOT_YET(t)
        }
        t->unkC9B = n;
        WORK(t)->node = n;
        func_00602250(WORK(t)->to, t->unkC9B);
        WORK(t)->toRot = D_0023B308[t->unkC9B];
        return 1;
    }
    return 0;
}
#endif

/* (Online) whether it walks to where another console has it, */
s32 func_006C5170(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_006C5170(Thing *t) {
    f32 len;

    if (func_006C5210(t) != 0) {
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
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* first draft */
s32 func_006C5210(Thing *t) {
    if (t->pull.act[0] == 1) {
        return 1;
    }
    if (t->def != 0) {
        switch (t->pull.act[0]) {
        case 5:
            return 1;
        case 6:
            return 1;
        }
    } else {
        switch (t->pull.act[0]) {
        case 5:
            return 1;
        case 6:
            return 1;
        }
    }
    return 0;
}
#endif

/* and does (action 4; the second form's 7): */
void func_006C5290(Thing *t) {
    if (t->def != 0) {
        t->act[0] = 7;
    } else {
        t->act[0] = GAME(4, 11);
    }
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

void func_006C52C0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006C52C0(Thing *t) {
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
            MOTION(t, 4, 0.0f, 10.0f)
            func_0055C4E0(t);
        } else {
            MOTION(t, 3, 0.0f, 10.0f)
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

/* The motion's step, the way of unk96. */
void func_0060DD80(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0060DD80(Thing *t) {
    f32 s[16];
    f32 m[16];
    Vec3 v;

    func_0018F7C0(m);
    func_00340310(t->rot[0], t->unk96, t->rot[2], m);
    if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190CD0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(&v.x, ROOT(t), m);
    v.x *= t->unkF0;
    v.y *= t->unkF0;
    v.z *= t->unkF0;
    t->pos[0] += v.x;
    t->pos[1] += v.y;
    t->pos[2] += v.z;
}
#endif

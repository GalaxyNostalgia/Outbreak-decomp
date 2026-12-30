#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "item.h"
#include "effect.h"
#include "leech.h"

/* GAME.BIN: enemy kind 0x10 (D_006D7110; model 0x1B): scenario 0x1C's man of leeches. He walks from room
   to room through the air ducts, after whoever carries someone or a bag of blood (item 0x3200) on the
   floor; his body is 25 leeches that are effects on his bones (func_00542390). */

typedef void (*ManFn)(Thing *t);
typedef struct {
    s16 v[3];
} Waits3;
typedef struct {
    s16 v[8];
} Waits8;

extern DrawObjFull D_00476DD0[8];
extern s8 D_0023BE14;           /* players */
extern u8 D_0023BF7C;           /* frames per game frame */
extern u8 D_00386310[];
extern f32 D_006E6D10[8];       /* the ground's pull, by def */
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed, ... */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern ManFn D_006D6F20[];      /* his states, by action */
extern ManFn D_006D6F40[];      /* 1: about, by step */
extern ManFn D_006D6F80[];      /* 2: at someone */
extern ManFn D_006D6F90[];      /* 4: down */
extern ManFn D_006D6FB0[];      /* 5: in the ducts */
extern s16 D_006D6FC8[];        /* where he is hit */
extern Vec3 D_006D6FD8;
extern Vec3 D_006D6FE8;
extern Vec3 D_006D6FF8;
extern Vec3 D_006D7008;
extern Waits8 D_006D7020;
extern Vec3 D_006D7030;
extern u8 D_0023A898[8];
extern Waits3 D_0023A8A0;       /* until he comes out, by how the lid was (func_00545840) */
extern Waits3 D_0023A8A8;
extern void *D_0023B00C;
extern void *D_0023B010;
extern Vec4f *D_0023B014;
extern f32 D_00239E18;          /* 2 pi */

/* The ducts he can come out of, by room (another: 0x1B's, once he was there). */
extern s8 D_006FC010[];         /* how many */
extern Vec3 *D_006FC040[];      /* where */
extern s8 D_006FC02B[];
extern Vec3 *D_006FC0AC[];

void *memset(void *p, s32 c, u32 n);
s32 func_001AF440(s32 room);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00540260(Thing *t, u8 a);
s32 func_00543460(Thing *t, s32 layer, f32 frame, f32 speed);
void *func_00543800(void *owner, void *fn);
s8 func_00545840(s8 room, s8 which);
u8 func_00551650(u8 n);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_0055C520(Thing *t);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
void func_00576A70(Thing *t, s32 mode);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
s32 func_005780F0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
s16 func_00579590(Thing *t, s8 who);
u16 func_005795F0(Thing *t, s8 p);
void func_00579A40(Thing *t, void *target);
s32 func_00579C10(Thing *t);
s8 func_00579C60(Thing *t);
void func_00585880(u8 i);
u8 func_00585920(u8 room, u16 id);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005ABBE0(f32 r, f32 *pos, Thing *t, s32 kind);
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
s16 func_00603260(Thing *t, u8 n);
void func_006031B0(Thing *t);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
void func_006094A0(Thing *t);
void func_0060DC80(Thing *t, u8 n);
void func_0060E190(Thing *t, s32 how, s8 node);
void func_0060E2D0(Thing *t, s32 a);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_0062CA30(Thing *t);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);
u8 func_006BC9D0(Thing *t);

void func_00542390(Thing *t);
void func_00576700(Thing *t, u8 room, s8 a);
void func_00577BC0(Thing *t);
void func_0059EC50(Thing *t);
void func_0059EDC0(Thing *t);
void func_0059EE40(Thing *t);
void func_0059F150(Thing *t, u8 act, u8 kind);
void func_0059F200(Thing *t);
u8 func_0059F390(Thing *t);
void func_0059F6D0(Thing *t, s32 motion, f32 start);
void func_0059F7F0(Thing *t);
u8 func_0059F8D0(Thing *t);
s32 func_0059FA30(Thing *t);
s8 func_0059FAB0(Thing *t);
s8 func_0059FC60(Thing *t, f32 *out);
s8 func_0059FDB0(Thing *t);
s32 func_005A01A0(f32 *out, u8 room, s8 i);
s8 func_005A0260(u8 a, u16 room);
s32 func_005A02E0(Thing *t);
void func_005A0410(Thing *t);
void func_005A0570(Thing *t);

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: his attack is over */
#define KNOCK(t)    ((u8 *)(t) + 0xCD8)
#define BAG_AT(t)   (&FIELD(t, f32, 0xD00)) /* the bag's place */
#define LID_AT(t)   (&FIELD(t, f32, 0xD0C)) /* the duct's he goes to */
#define STEP(t)     (&FIELD(t, f32, 0xD18)) /* moved by, each frame */
#define ENOUGH(t)   FIELD(t, s16, 0xD2C)    /* frames until he has seen enough of the room, */
#define AFTER(t)    FIELD(t, s16, 0xD2E)    /* and that he has been after someone */
#define BAG(t)      FIELD(t, u8, 0xD30)
#define CARRIERS(t) FIELD(t, u8, 0xD31)     /* players who carry someone (bits) */
#define CARRIER(t)  FIELD(t, s8, 0xD32)     /* the last who took someone up (-1: nobody) */
#define BODY(t)     FIELD(t, u8, 0xD33)     /* his leeches are made */

#define SECONDS(n)  ((n) * 60 / D_0023BF7C)
#define SPEED(t, k) D_006F4DC0[(t)->unkBA1][k]

static inline f32 flat_distance(const f32 *a, const f32 *b) {
    f32 x = a[0] - b[0];
    f32 z = a[2] - b[2];

    return func_00341860(x * x + z * z);
}

/* Each frame. */
void func_0059B090(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059B090(Thing *t) {
    s32 hit;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unkC > 0) {
        t->unkC--;
    }
    if (t->unk13F != 0) {
        hit = func_0059F390(t);
        if (hit != 0) {
            if (hit == 1) {
                func_0059F200(t);
            }
            func_00576690(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    if (t->scenario != D_0071A030[t->set].room && t->act[0] != 5 && t->act[1] != 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[3] = 0;
        t->act[2] = 0;
    }
    D_006D6F20[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_005A0410(t);
    func_006031B0(t);
    func_00577870(t, D_006D6FC8, KNOCK(t));
    func_00576690(t, t->unkC36);
    func_00576A70(t, 3);
    func_001AF510();
}
#endif

/* Action 0: starts, as his set says. */
void func_0059B280(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059B280(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023B00C;
    t->unk1D8 = D_0023B010;
    t->unkC70 = *D_0023B014;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0xB;
    t->unk552 = 0x15;
    FIELD(t, u8, 0xCE8) = 0;
    FIELD(t, u8, 0xCFC) = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkBCC = t->unkBD0 = 150.0f;
    t->unkC8C = t->unkC90 = 0x10000;
    t->unkBDA = 0x2D8;
    t->unkBDC = 0x71C;
    t->unkC37 = 0;
    ENOUGH(t) = SECONDS(60);
    CARRIER(t) = -1;
    if (t->def < 8) {
        t->unkAA8 = D_006E6D10[t->def];
    } else {
        t->unkAA8 = 0.0f;
    }
    if (D_00306590.unk1C != D_0071A030[t->set].room) {
        ACT(t, 5, 0)
        t->visible = 0;
    } else if (t->unkC2B != 0) {
        ACT(t, 5, t->unkC2B - 1)
        t->visible = 0;
    } else {
        if (D_0071A030[t->set].unk45 & 3) {
            t->act[0] = 4;
            t->act[1] = t->unkB9E;
            t->act[2] = 5;
            t->act[3] = 0;
            switch (t->act[1]) {
            case 0:
            case 2:
            case 4:
            case 6:
                break;
            default:
                t->act[1] = 0;
                break;
            }
            func_0059F200(t);
        } else {
            ACT(t, 1, 0)
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_0059F200(t);
        }
        t->unkC36 = 1;
    }
    func_0059F7F0(t);
    if (BODY(t) == 0) {
        func_00542390(t);
    }
    func_00543800(t, func_005A0570);
    if (func_001AF4D0() == 1) {
        D_006FC02B[0] = 0;
        D_006FC0AC[0] = NULL;
    }
}
#endif

/* ---- 1: about ---- */

/* Before the step's own: whether he leaves the room, (1, 0xB). */
void func_0059B5A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059B5A0(Thing *t) {
    DrawObjFull *who;
    DrawObjFull *o;
    s32 others;
    s32 i;
    u8 noticed;

    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x15);
    if (t->unkB9A != 0 && t->act[1] < 4) {
        ENOUGH(t)--;
    } else if (t->act[1] >= 4 && t->act[1] < 7) {
        who = t->target;
        noticed = func_0059F8D0(t);
        if (t->unkB9A != 0 && D_0048BF60.unk1D == func_001AF440(t->scenario) && t->act[2] != 0 && who != NULL) {
            if ((who->unkBA0 & 2) && (who->unkBA4 & 0x10000) && t->scenario != 0x20) {
                others = 0;
                for (i = 0; i < D_0023BE14; i++) {
                    o = &D_00476DD0[i];
                    if ((u8)func_00634640(o, 0) == 0 && o->isNpc != 0 && o != who && t->scenario == o->unk1E2) {
                        others++;
                    }
                }
                if (others > 0) {
                    func_0059F150(t, 1, 0xB);
                    return;
                }
            } else {
                if (noticed == 0 && func_0059FDB0(t) != 0) {
                    func_0059F150(t, 1, 0xB);
                    return;
                }
                if (SECONDS(120) < AFTER(t)) {
                    func_0059F150(t, 1, 0xB);
                    return;
                }
            }
        }
    }
    if (t->act[1] == 0xA) {
        t->unkC37 = 0;
    } else {
        t->unkC37 = 1;
    }
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_006D6F40[t->act[1]](t);
}
#endif

/* (1, 0): stands (steps 5 and 0xA on: up from a walk or an attack first). */
void func_0059B810(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                func_0059EC50(t);
            }
        } else if (func_0059F8D0(t)) {
            func_0059EDC0(t);
        }
        break;
    case 5:
        t->act[2]++;
        func_0059F6D0(t, 0xA, 0.0f);
        break;
    case 6:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    case 0xA:
        t->act[2]++;
        func_0059F6D0(t, 0xB, 0.0f);
        break;
    case 0xB:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* (1, 1): looks about. */
void func_0059B990(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 1, 0.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_0059EC50(t);
            break;
        }
        if (func_0059F8D0(t)) {
            func_0059EDC0(t);
        }
        break;
    }
}

/* (1, 2): turns, one way or the other. */
void func_0059BA30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = D_0023BF7C * 0x111;
            func_0059F6D0(t, 8, 0.0f);
        } else {
            t->unk9A = D_0023BF7C * -0x111;
            func_0059F6D0(t, 7, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            func_0059EC50(t);
        } else if (func_0059F8D0(t)) {
            func_0059EDC0(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

#define TURNS_TO(t, to, max) \
    (t)->rot[1] += func_006034E0((s16)(func_00346C50((t)->pos, to) - (t)->rot[1]), max);

/* (1, 3): walks his route. */
void func_0059BB50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059BB50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 2, 0.0f);
        func_0055C4E0(t);
        if (t->unkBE8[0] == 1 && t->unkBE8[1] == 3) {
            func_0060E190(t, 1, t->unkB9D);
        } else {
            func_0060E190(t, 0, t->unkB9D);
        }
        break;
    case 1:
        func_0060E190(t, 1, t->unkB9D);
        TURNS_TO(t, t->unkC44, 0xB6)
        if (--t->unkE < 0) {
            func_0059EC50(t);
        } else if (func_0059F8D0(t)) {
            func_0059EDC0(t);
        } else if (func_005A02E0(t) != 0) {
            func_0059F150(t, 1, 0xD);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#endif

/* (1, 4): stands, with someone near. */
void func_0059BCD0(Thing *t) {
    AFTER(t)++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0059EE40(t);
        }
        func_0055C030(t, 1.0f);
        break;
    case 0xA:
        t->act[2]++;
        func_0059F6D0(t, 0xB, 0.0f);
        break;
    case 0xB:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* (1, 5): towards them, faster to one who carries someone. */
void func_0059BDD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059BDD0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    AFTER(t)++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (who->unkBA0 & 2) {
            func_0059F6D0(t, 3, 0.0f);
        } else {
            func_0059F6D0(t, 2, 0.0f);
        }
        func_0055C4E0(t);
        if (t->unkBE8[0] == 1 && t->unkBE8[1] == 5) {
            func_0060E2D0(t, 1);
        } else {
            func_0060E2D0(t, 0);
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_0059EE40(t);
        } else if (t->unkBD4 < 100.0f) {
            func_0059EE40(t);
        } else if (func_005A02E0(t) != 0) {
            func_0059F150(t, 1, 0xD);
        } else if (!(t->layers[0].unk0 <= FIELD(t, f32, 0x1EC))) {
            TURNS_TO(t, t->unkC44, t->unkBDA)
            func_0060E2D0(t, 1);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#endif

/* (1, 6): turns round. */
void func_0059BFA0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 4, 0.0f);
        func_0055C4E0(t);
        t->unk9A = D_0023BF7C * 0x111;
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (func_0055C030(t, 1.0f) > 0) {
            func_0059EE40(t);
        }
        break;
    }
}

/* (1, 7): has seen one who carries someone. */
void func_0059C050(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 9, 0.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_0059EE40(t);
        }
        break;
    }
}

/* His way to `to`, by the room's route nodes. */
#define FIRST_NODE(t, to) \
    (t)->unkC9A = -1; \
    NEXT_NODE(t, to)
#define NEXT_NODE(t, to) \
    (t)->unkC9B = func_00602A20((t)->unkC44, to, (t)->pos); \
    if ((t)->unkC9B != 0xFF) { \
        func_00576690(t, 0x38); \
    }
#define ON_HIS_WAY(t) ((t)->unkC9B != 0xFF && (u8)(t)->unkC9A != (t)->unkC9B)
#define AT_NODE(t, to) \
    if (flat_distance((t)->unkC44, (t)->pos) < 50.0f) { \
        (t)->unkC9A = (t)->unkC9B; \
        NEXT_NODE(t, to) \
    }

/* (1, 8): to the bag of blood (a minute at most: then it is gone). */
void func_0059C0D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059C0D0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 3, 0.0f);
        func_0055C4E0(t);
        t->unkC38 = func_00585620(t->pos, BAG_AT(t));
        if (t->unkC38 == 0) {
            func_0059EC50(t);
            break;
        }
        *(Vec3 *)BAG_AT(t) = *(Vec3 *)D_003967D0[t->unkC38].pos;
        if (BAG(t) != t->unkC38) {
            t->unk10 = SECONDS(60);
            BAG(t) = t->unkC38;
        }
        FIRST_NODE(t, BAG_AT(t))
        break;
    case 1:
        if (--t->unk10 < 0) {
            func_00585880(t->unkC38);
            func_0059EC50(t);
            break;
        }
        func_0055C030(t, SPEED(t, 0));
        if (flat_distance(BAG_AT(t), t->pos) < 100.0f) {
            func_0059F150(t, 1, 9);
            break;
        }
        if (func_005A02E0(t) != 0) {
            func_0059F150(t, 1, 0xD);
            break;
        }
        if (ON_HIS_WAY(t)) {
            AT_NODE(t, BAG_AT(t))
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)BAG_AT(t);
        }
        TURNS_TO(t, t->unkC44, t->unkBDA)
        break;
    }
}
#endif

/* (1, 9): down to it, and at it for 40 seconds. */
void func_0059C3B0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059C3B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0x23, 0.0f);
        t->unkC38 = func_00585620(t->pos, BAG_AT(t));
        *(Vec3 *)BAG_AT(t) = *(Vec3 *)D_003967D0[t->unkC38].pos;
        if (func_001AF4D0() == 1) {
            t->unk199 = 100;
        }
        break;
    case 1:
        TURNS_TO(t, BAG_AT(t), t->unkBDA)
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->rot[1] = func_00346C50(t->pos, BAG_AT(t));
        func_0059F6D0(t, 0x24, 0.0f);
        func_0055C4E0(t);
        t->unkE = SECONDS(40);
        break;
    case 3:
        if (--t->unkE < 0) {
            func_0059F150(t, 1, 0xA);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* (1, 0xA): up again: it is empty. */
void func_0059C560(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0x25, 0.0f);
        t->unkC38 = func_00585620(t->pos, BAG_AT(t));
        func_00585880(t->unkC38);
        if (func_001AF4D0() == 1) {
            t->unk199 = func_006BC9D0(t);
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_0059EC50(t);
        }
        break;
    }
}

/* (1, 0xB): to the nearest duct. */
void func_0059C620(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059C620(Thing *t) {
    f32 d;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 2, 0.0f);
        func_0055C4E0(t);
        func_0059FC60(t, LID_AT(t));
        FIRST_NODE(t, LID_AT(t))
        AFTER(t) = 0;
        break;
    case 1:
        func_0055C030(t, SPEED(t, 0));
        d = flat_distance(LID_AT(t), t->pos);
        if (d < 10.0f) {
            t->unk54A |= 1;
            func_0059F150(t, 1, 0xC);
            break;
        }
        if (ON_HIS_WAY(t)) {
            AT_NODE(t, LID_AT(t))
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)LID_AT(t);
            if (d < 40.0f) {
                t->unk54A |= 1;
            }
        }
        TURNS_TO(t, t->unkC44, t->unkBDA)
        break;
    }
}
#endif

/* (1, 0xC): up into it. */
void func_0059C850(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059C850(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC37 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 6, 0.0f);
        t->act[3] = func_0059FC60(t, LID_AT(t));
        *(Vec3 *)t->pos = *(Vec3 *)LID_AT(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            AFTER(t) = 0;
            func_00576700(t, 0x23, 0x33);
            func_0059F150(t, 5, 0);
        }
        if (func_00543460(t, 0, 64.0f, 1.0f) != 0) {
            func_00545840(t->scenario, t->act[3]);
        }
        break;
    }
}
#endif

/* (1, 0xD): through a door (func_005A02E0). */
void func_0059C970(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059C970(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        if (func_005A02E0(t) == 0) {
            func_0059EE40(t);
            break;
        }
        t->act[2]++;
        func_0059F6D0(t, 3, 0.0f);
        func_0055C4E0(t);
        t->unkE = SECONDS(1);
        t->unkAB9 = 0x29;
        func_00540260(t, t->unkABB);
        STEP(t)[0] = (t->unkABC[0] - t->pos[0]) / (f32)t->unkE;
        STEP(t)[1] = 0.0f;
        STEP(t)[2] = (t->unkABC[2] - t->pos[2]) / (f32)t->unkE;
        t->unk9A = (s16)(t->unkAC8 - t->rot[1]) / t->unkE;
        AFTER(t) = 0;
        break;
    case 1:
        t->unkC82 = 1;
        t->pos[0] += STEP(t)[0];
        t->pos[2] += STEP(t)[2];
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            t->act[2]++;
            t->unkE = SECONDS(2);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    case 2:
        if (--t->unkE < 0) {
            func_0059EE40(t);
        }
        func_0055C030(t, SPEED(t, 0));
        break;
    }
}
#endif

/* (1, 0xE): beats at what stands between him and someone (unkBA0 & GAME(0x20000000, 0x800)), left and right. */
void func_0059CBC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059CBC0(Thing *t) {
    Vec3 ofs = D_006D6FD8;
    f32 hit[4];
    f32 n[4];
    f32 zero[3];
    DrawObjFull *who = t->target;

    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0xC, 0.0f);
        HURT(t) &= 0xFE;
        func_005A9960(t, 0x4A, 1);
        t->act[3] = 0;
        if (func_005E6200(t, &ofs.x, func_00579590(t, who->kind), hit, n) == 2) {
            zero[2] = zero[1] = zero[0] = 0.0f;
            t->unkE = 30 / D_0023BF7C;
            STEP(t)[0] = (hit[0] - t->pos[0]) / (f32)t->unkE;
            STEP(t)[2] = (hit[2] - t->pos[2]) / (f32)t->unkE;
            if (n[0] != 0.0f) {
                STEP(t)[0] = 0.0f;
            }
            if (n[2] != 0.0f) {
                STEP(t)[2] = 0.0f;
            }
            t->unk9A = (func_00346C50(n, zero) - t->rot[1]) / t->unkE;
        }
        break;
    case 1:
        if (who == NULL || !(who->unkBA0 & GAME(0x20000000, 0x800))) {
            func_0059EE40(t);
            break;
        }
        if (--t->unkE > 0) {
            t->pos[0] += STEP(t)[0];
            t->pos[2] += STEP(t)[2];
            t->rot[1] += t->unk9A;
        }
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
        }
        if (func_005E6200(t, &ofs.x, t->rot[1], hit, n) != 2) {
            func_0059EE40(t);
            HURT(t) |= 1;
        }
        break;
    case 2:
        t->act[2] = 1;
        t->act[3] ^= 1;
        func_0059F6D0(t, t->act[3] + 0xC, 0.0f);
        HURT(t) &= 0xFE;
        func_005A9960(t, t->act[3] + 0x4A, 1);
        t->unkE = 0;
        break;
    }
}
#endif

/* (1, 0xF): moved to where another console has him (t->pull). */
void func_0059CEB0(Thing *t) {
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
            func_0059F6D0(t, GAME(3, 7), 0.0f);
            func_0055C4E0(t);
        } else {
            func_0059F6D0(t, GAME(2, 6), 0.0f);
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

void func_0059D060(Thing *t) {
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_006D6F80[t->act[1]](t);
}

/* (2, 0): an arm, the one they are on the side of. */
void func_0059D0A0(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= 0xFE;
        if (t->unkBD8 < 0) {
            func_0059F6D0(t, 0xC, 0.0f);
            func_005A9960(t, 0x4A, 1);
        } else {
            func_0059F6D0(t, 0xD, 0.0f);
            func_005A9960(t, 0x4B, 1);
        }
        break;
    case 1:
        if (t->layers[0].unk0 <= 28.0f) {
            t->rot[1] += func_006034E0(t->unkBD8, t->unkBDA);
        }
        if (func_0055C030(t, 1.0f) > 0) {
            HURT(t) |= 1;
            func_0059EE40(t);
            t->unkC = 150 / D_0023BF7C;
        }
        if (func_005780F0(t) != 0) {
            if (t->unk520 == 0xC) {
                t->unkC37 |= 8;
            } else {
                t->unkC37 |= 0x10;
            }
        } else if (t->layers[0].unk0 == 44.0f) {
            if (t->unk520 == 0xC) {
                t->unkC37 |= 2;
            } else {
                t->unkC37 |= 4;
            }
        }
        break;
    }
}

/* (2, 1): grabs: whom he gets he holds (2, 2) or, from behind, (2, 3). */
void func_0059D260(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, 0xE, 0.0f);
        t->unkB1E = 0;
        HURT(t) &= 0xFE;
        func_005A9960(t, 0x4C, 1);
        break;
    case 1:
        t->rot[1] += func_006034E0(t->unkBD8, t->unkBDC);
        if (func_0055C030(t, 1.0f) > 0) {
            HURT(t) |= 1;
            func_0059EE40(t);
        } else if (t->unkB1E == 1 && func_00579C10(t) != 0) {
            func_001B79B0(t, 0xE, 0);
            if (t->unkB1F == 0) {
                func_0059F150(t, 2, 2);
            } else {
                func_0059F150(t, 2, 3);
            }
        }
        break;
    }
}

/* (2, 2), (2, 3): holds them, `ofs` in front of him: motion m, then m + 1 and m + 2 in turn, four times or
   until they are free, then m + 3. */
#define MAN_HOLDS(func, ofs, m) \
void func(Thing *t) { \
    DrawObjFull *who = t->target; \
    Vec3 v; \
\
    if (who == NULL) { \
        return; \
    } \
    t->unk54A |= 0x2C; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        v = ofs; \
        func_00191590(&v.x, D_00239E18 * (f32)(u16)t->rot[1] / 65536.0f); \
        STEP(t)[0] = (who->unk38[0] + v.x - t->pos[0]) / 5.0f; \
        STEP(t)[2] = (who->unk38[2] + v.z - t->pos[2]) / 5.0f; \
        t->unkE = 5; \
        func_0059F6D0(t, m, 0.0f); \
        who->unkB1E = 0x62; \
        break; \
    case 1: \
        if (--t->unkE >= 0) { \
            t->pos[0] += STEP(t)[0]; \
            t->pos[2] += STEP(t)[2]; \
        } \
        if (func_0055C030(t, 1.0f) > 0) { \
            t->act[2]++; \
            t->unkE = 4; \
            t->unk12 = 0; \
        } \
        break; \
    case 2: \
        t->act[2]++; \
        if (!(t->unk12 & 1)) { \
            func_0059F6D0(t, m + 1, 0.0f); \
        } else { \
            func_0059F6D0(t, m + 2, 0.0f); \
        } \
        t->unk12++; \
        break; \
    case 3: \
        if (func_00579C60(t) == 0) { \
            t->act[2] = 5; \
            who->unkB1E = 0x63; \
            func_0059F6D0(t, m + 3, 0.0f); \
        } else if (t->unkB1E == 4) { \
            t->act[2] = 5; \
            func_0059F6D0(t, m + 3, 0.0f); \
        } else if (FIELD(who, u8, 0x54F) != 0xB0) { \
            t->act[2] = 5; \
            func_0059F6D0(t, m + 3, 0.0f); \
        } else if (func_0055C030(t, 1.0f) > 0) { \
            if (--t->unkE <= 0) { \
                t->act[2]++; \
                who->unkB1E = 0x63; \
            } else { \
                t->act[2] = 2; \
            } \
        } \
        break; \
    case 4: \
        t->act[2]++; \
        func_0059F6D0(t, m + 3, 0.0f); \
        break; \
    case 5: \
        t->unk54A &= ~0x20; \
        if (func_0055C030(t, 1.0f) > 0) { \
            func_0059EE40(t); \
        } \
        break; \
    } \
}

void func_0059D3A0(Thing *t);
void func_0059D6A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
MAN_HOLDS(func_0059D3A0, D_006D6FE8, 0xF)
MAN_HOLDS(func_0059D6A0, D_006D6FF8, 0x13)
#endif

/* ---- 3: hit ---- */

void func_0059DA00(Thing *t);
void func_0059DAA0(Thing *t);

void func_0059D9A0(Thing *t) {
    extern ManFn D_0023A890[2];

    D_0071A030[t->set].unk45 |= 0x10;
    t->unkC37 = 1;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_0023A890[t->act[1]](t);
}

/* (3, 0): staggers. */
void func_0059DA00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0059F6D0(t, (t->unkB1F & 1) + 0x17, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_0059F150(t, 1, 4);
            t->act[2] = 0xA;
        }
        break;
    }
}

/* (3, 1): falls, away from where it came. */
void func_0059DAA0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (t->unkB1F & 3) {
        case 0:
            func_0059F6D0(t, 0x19, 0.0f);
            break;
        case 1:
            func_0059F6D0(t, 0x1B, 0.0f);
            break;
        case 2:
            func_0059F6D0(t, 0x1A, 0.0f);
            break;
        case 3:
            func_0059F6D0(t, 0x1C, 0.0f);
            break;
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            switch (t->unkB1F & 3) {
            case 0:
                func_0059F150(t, 4, 0);
                break;
            case 1:
                func_0059F150(t, 4, 4);
                break;
            case 2:
                func_0059F150(t, 4, 2);
                break;
            case 3:
                func_0059F150(t, 4, 6);
                break;
            }
        }
        break;
    }
}

/* ---- 4: down (even steps: lying, then up: the next) ---- */

void func_0059DC10(Thing *t) {
    t->unkC37 = 0;
    if (t->act[2] == 0) {
        t->visible = 1;
    }
    D_006D6F90[t->act[1]](t);
}

#define DOWN(t) \
    t->unkC94 |= 0x201; \
    t->unk54A |= 4;

/* (4, 0), (4, 2): on his back, his front: now and then he moves. */
#define MAN_LIES(func, motion, next) \
void func(Thing *t) { \
    DOWN(t) \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_0059F6D0(t, motion, 0.0f); \
        func_0055C4E0(t); \
        func_006050D0(t); \
        func_00577BC0(t); \
        t->unk12 = (RANDOM(30) + 30) / D_0023BF7C; \
        break; \
    case 1: \
        if (--t->unkE < 0) { \
            func_0059F150(t, 4, next); \
        } else if (--t->unk12 < 0) { \
            t->act[2] = 2; \
        } \
        func_0055C030(t, 0.0f); \
        break; \
    case 2: \
        if (--t->unkE < 0) { \
            func_0059F150(t, 4, next); \
        } else if (func_0055C030(t, 1.0f) == 1) { \
            t->act[2] = 1; \
            t->unk12 = (RANDOM(120) + 60) / D_0023BF7C; \
        } \
        break; \
    case 5: \
        t->act[2] = 1; \
        func_0059F6D0(t, motion, 0.0f); \
        func_0055C4E0(t); \
        t->unk12 = (RANDOM(30) + 30) / D_0023BF7C; \
        break; \
    } \
}

/* (4, 1), (4, 3): up from there, as good as new. */
#define MAN_UP(func, motion) \
void func(Thing *t) { \
    t->unk54A |= 4; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_0059F6D0(t, motion, 0.0f); \
        D_00386310[t->set] = 0xFF; \
        if (t->hp <= 0) { \
            t->hp = t->maxHp; \
        } \
        t->unkC2E = 0; \
        D_0071A030[t->set].unk45 = 0; \
        break; \
    case 1: \
        if (func_0055C030(t, 1.0f) > 0) { \
            func_0059F150(t, 1, 0); \
            t->act[2] = 0xA; \
        } \
        break; \
    } \
}

/* (4, 4), (4, 6): on a side, */
#define MAN_ON_SIDE(func, turn, motion, next) \
void func(Thing *t) { \
    DOWN(t) \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        t->rot[1] += turn; \
        func_0059F6D0(t, motion, 0.0f); \
        func_006050D0(t); \
        func_00577BC0(t); \
        break; \
    case 1: \
        if (--t->unkE < 0) { \
            func_0059F150(t, 4, next); \
        } \
        func_0055C030(t, 0.0f); \
        break; \
    case 5: \
        t->act[2] = 1; \
        func_0059F6D0(t, motion, 0.0f); \
        break; \
    } \
}

/* (4, 5), (4, 7): and over on his back. */
#define MAN_ROLLS(func, motion) \
void func(Thing *t) { \
    t->unk54A |= 4; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_0059F6D0(t, motion, 0.0f); \
        break; \
    case 1: \
        if (func_0055C030(t, 1.0f) > 0) { \
            func_0059F150(t, 4, 0); \
        } \
        break; \
    } \
}

MAN_LIES(func_0059DC50, 0x1F, 1)
MAN_UP(func_0059DE60, 0x1E)
MAN_LIES(func_0059DF50, 0x20, 3)
MAN_UP(func_0059E170, 0x1D)
MAN_ON_SIDE(func_0059E260, 0x4000, 0x21, 5)
MAN_ROLLS(func_0059E350, 0x21)
MAN_ON_SIDE(func_0059E3E0, -0x4000, 0x22, 7)
MAN_ROLLS(func_0059E4D0, 0x22)

/* ---- 5: in the ducts ---- */

void func_0059E560(Thing *t) {
    t->unkC37 = 0;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    D_006D6FB0[t->act[1]](t);
}

/* (5, 0): in another room. */
void func_0059E5A0(Thing *t) {
    t->unk54A |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    if (t->act[2] == 0) {
        t->act[2]++;
        FIELD(t, f32, 0x4EC) = 0;
        FIELD(t, f32, 0x4E8) = 0;
        FIELD(t, f32, 0x4E4) = 0;
    }
}

/* Which of the room's ducts he is in. */
#define HIS_DUCT(t) (*(s8 *)&D_0071A030[(t)->set].door)

/* He starts above it (221). */
#define ABOVE_DUCT(t, n) \
    func_005A01A0((t)->pos, (t)->scenario, n); \
    (t)->pos[1] += 221.0f;

/* (5, 1): comes out of the duct his set says. */
void func_0059E5E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059E5E0(Thing *t) {
    Waits3 wait;

    t->unk54A |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        t->unk54A |= 3;
        t->unkE = SECONDS(1);
        if (D_006FC010[t->scenario] > 0) {
            ABOVE_DUCT(t, HIS_DUCT(t))
            func_00576690(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        ENOUGH(t) = SECONDS(60);
        if (BODY(t) == 0) {
            func_00542390(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        t->unk54A |= 3;
        if (--t->unkE < 0) {
            wait = D_0023A8A0;
            t->act[2]++;
            t->unkE = wait.v[func_00545840(t->scenario, HIS_DUCT(t))];
        }
        break;
    case 2:
        t->unkC82 = 1;
        t->unk54A |= 3;
        if (--t->unkE < 0) {
            t->act[2]++;
            t->visible = 1;
            func_0059F6D0(t, 5, 0.0f);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_0059EC50(t);
        }
        break;
    }
}
#endif

/* (5, 2): until his set's unk2E says so. */
void func_0059E860(Thing *t) {
    t->unk54A |= 0xD;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == func_001AF440(t->scenario) && D_0071A030[t->set].unk2E != 0) {
            KEPT_AS(t, 4)
            func_0059F150(t, 5, 3);
        }
        break;
    }
}

/* (5, 3): then out of duct unkBAC[0]. */
void func_0059E950(Thing *t) {
    Waits3 wait;
    s8 n;

    t->unk54A |= 0xD;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        if (D_006FC010[t->scenario] > 0) {
            wait = D_0023A8A8;
            n = t->unkBAC[0];
            ABOVE_DUCT(t, n)
            t->unkE = wait.v[func_00545840(t->scenario, n)];
            func_00576690(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        ENOUGH(t) = SECONDS(60);
        if (BODY(t) == 0) {
            func_00542390(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        if (--t->unkE < 0) {
            t->act[2]++;
            t->visible = 1;
            func_0059F6D0(t, 5, 0.0f);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_0059EC50(t);
        }
        break;
    }
}

/* (5, 4): out of the way for a minute, then (5, 1) from the first duct. */
void func_0059EB30(Thing *t) {
    t->unk54A |= 0x1F;
    t->visible = 0;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        if (D_006FC010[t->scenario] > 0) {
            t->act[2]++;
            t->unkE = SECONDS(60);
            D_0071A030[t->set].door = 0;
        } else {
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            KEPT_AS(t, 2)
            func_0059F150(t, 5, 1);
        }
        break;
    }
}

/* ---- what next ---- */

#define HELD_MOTION(t) ((t)->unk520 == 0xE || (t)->unk520 == 0x12 || (t)->unk520 == 0x16)

/* Nobody about: leaves, stands, looks, turns or walks. */
void func_0059EC50(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059EC50(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    AFTER(t) = 0;
    if (func_0059FAB0(t) != 0) {
        func_0059F150(t, 1, 0xB);
        return;
    }
    if (t->act[0] == 1 && t->act[1] < 4) {
        switch (func_001ADEF0(1) & 0xF) {
        case 0:
            t->unkBA0 = 0;
            break;
        case 1:
            t->unkBA0 = 1;
            break;
        case 2:
            t->unkBA0 = 2;
            break;
        default:
            t->unkBA0 = 3;
            break;
        }
    } else {
        ENOUGH(t) = SECONDS(60);
        t->unkBA0 = 0;
        if (t->unk520 == 3) {
            t->act[2] = 5;
        } else if (HELD_MOTION(t)) {
            t->act[2] = 0xA;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_0059F200(t);
    t->unkC36 = 1;
}
#endif

/* Has noticed someone. */
#ifdef NON_MATCHING   /* first draft */
void func_0059EDC0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL || t->act[1] == 8) {
        return;
    }
    AFTER(t) = 0;
    if (!(who->unkBA0 & 2)) {
        func_0059EE40(t);
        return;
    }
    ACT_WAS(t)
    ACT(t, 1, 7)
    t->unkC36 = 1;
}
#endif

/* With someone near: beats, grabs, goes, turns. */
void func_0059EE40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059EE40(Thing *t) {
    Vec3 ofs = D_006D7008;
    DrawObjFull *who = t->target;
    f32 hit[4];
    f32 n[4];

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    if (func_0059F8D0(t) == 0) {
        func_0059EC50(t);
        return;
    }
    if (t->act[0] == 1 && t->act[1] == 8) {
        return;
    }
    if ((who->unkBA0 & GAME(0x20000000, 0x800)) && t->unkBD4 <= 350.0f
        && func_005E6200(t, &ofs.x, func_00579590(t, who->kind), hit, n) == 2) {
        func_0059F150(t, 1, 0xE);
        return;
    }
    if (func_0059FA30(t) != 0) {
        t->act[0] = 2;
        if (func_00191A70(who->unk38[1] - t->pos[1]) < 20.0f) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
    } else if (func_005765B0(t, who, 0x8000, 350.0f, 0x15) != 0 && t->unkBE8[0] != 2 && t->unkC == 0) {
        t->act[0] = 2;
        t->act[1] = 0;
    } else {
        t->act[0] = 1;
        if (!(t->unkBD4 <= 100.0f)) {
            t->act[1] = 5;
        } else {
            t->act[1] = 4;
        }
    }
    if (HELD_MOTION(t)) {
        if (t->act[0] == 1 && (t->act[1] == 0 || t->act[1] == 4)) {
            t->act[2] = 0xA;
        }
    } else if (t->act[0] == 1 && (t->act[1] == 4 || t->act[1] == 5)
        && (t->unkBD8 < -0x4000 || t->unkBD8 > 0x4000)) {
        t->act[0] = 1;
        t->act[1] = 6;
    }
    if (t->act[0] == 2) {
        AFTER(t) = 0;
    }
    func_0059F200(t);
    t->unkC36 = 1;
}
#endif

/* Action act, kind. */
void func_0059F150(Thing *t, u8 act, u8 kind) {
    ACT_WAS(t)
    ACT(t, act, kind)
    func_0059F200(t);
    t->unkC36 = 1;
}

/* Which way he turns. */
void func_0059F1A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059F1A0(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 2:
            t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
            break;
        }
    }
}
#endif

/* For how long. */
void func_0059F200(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_0059F200(Thing *t) {
    Waits8 w;

    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            w = D_006D7020;
            t->unkE = w.v[func_001ADEF0(1) & 7];
            break;
        case 2:
        case 4:
        case 7:
            t->unkE = (RANDOM(60) + 30) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (RANDOM(180) + 120) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (RANDOM(300) + 300) / D_0023BF7C;
            break;
        }
        break;
    case 4:
        if (t->act[1] < 8 && !(t->act[1] & 1)) {
            t->unkE = func_00603260(t, t->unkC2A);
        }
        break;
    }
    func_0059F1A0(t);
}
#endif

/* ---- hits ---- */

/* He was hit: 1 when it moves him (unk140: 1 staggers, 2 falls), 2 when not. */
u8 func_0059F390(Thing *t);
#ifdef NON_MATCHING   /* first draft */
u8 func_0059F390(Thing *t) {
    DrawObjFull *by = func_00605D80(t);
    u16 from;
    s8 dead;

    t->unk11C = by;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        by->unkB1E = 6;
    }
    from = func_005795F0(t, by->kind);
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x1B);
    if (RANDOM(3) == 0) {
        func_001B79B0(t, 6, 0);
    }
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(by);
    }
    dead = func_0060F0C0(t, by, 1000);
    if (dead == 1) {
        D_0071A030[t->set].unk45 = 1;
    } else if (dead == 2) {
        D_0071A030[t->set].unk45 = 2;
    }
    if (dead != 0) {
        FIELD(t, u8, 0x140) = 2;
    } else if (FIELD(t, u8, 0x140) == 2) {
        FIELD(t, u8, 0x140) = 1;
    }
    if (FIELD(t, u8, 0x140) == 0) {
        return 2;           /* (what the original leaves in v0) */
    }
    if (func_001AF4D0() == 1) {
        t->unk199 = func_006BC9D0(t);
    }
    ACT_WAS(t)
    switch (t->act[0]) {
    case 2:
        HURT(t) |= 1;
        if (t->act[1] == 2 || t->act[1] == 3) {
            if (t->act[2] < 3) {
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, u8, 0xB1E) = 6;
                }
                func_00635610(t);
                return 0;
            }
            func_005777B0(D_0023A898, KNOCK(t));
            return 2;
        }
        break;
    case 3:
    case 4:
        func_005777B0(D_0023A898, KNOCK(t));
        return 2;
    }
    switch (FIELD(t, u8, 0x140)) {
    case 1:
        t->unkB1F = (u16)(from + 0x4000) >> 15;
        ACT(t, 3, 0)
        break;
    case 2:
        t->unkB1F = (u16)(from + 0x2000) >> 14;
        ACT(t, 3, 1)
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

/* ---- motions ---- */

/* His motion, unless it plays already. */
void func_0059F6D0(Thing *t, s32 motion, f32 start);
#ifdef NON_MATCHING   /* first draft */
void func_0059F6D0(Thing *t, s32 motion, f32 start) {
    f32 blend = 40.0f;

    if (t->unk520 != motion) {
        switch (motion) {
        case 5:
        case 0x21:
        case 0x22:
            blend = 0.0f;
            break;
        case 6:
            if (t->unk520 == 5) {
                blend = 0.0f;
            }
            break;
        default:
            if (motion >= 0xF && motion < 0x17) {
                blend = 0.0f;
            }
            break;
        }
        if ((t->unk520 == 2 || t->unk520 == 3) && (motion == 0xE || motion == 0)) {
            func_0055C520(t);
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#endif

/* ... when he starts. */
void func_0059F7F0(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            func_0059F6D0(t, 0x1F, 0.0f);
            break;
        case 2:
            func_0059F6D0(t, 0x20, 0.0f);
            break;
        case 4:
            func_0059F6D0(t, 0x21, 0.0f);
            break;
        case 6:
            func_0059F6D0(t, 0x22, 0.0f);
            break;
        default:
            func_0059F6D0(t, 0x1F, 0.0f);
            break;
        }
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(t);
}

/* ---- what he notices ---- */

u8 func_0059F920(Thing *t);

/* Whether he notices anyone or anything. */
u8 func_0059F8D0(Thing *t) {
    s32 near = (u8)func_00604000(t, 0xFA);
    s32 more = (u8)func_0059F920(t);

    return near != 0 || more != 0;
}

/* A bag of blood comes before all else, then who carries someone. */
u8 func_0059F920(Thing *t);
#ifdef NON_MATCHING   /* first draft */
u8 func_0059F920(Thing *t) {
    DrawObjFull *o;
    u8 bag;

    if (t->act[1] >= 8) {
        return 0;
    }
    bag = func_00585620(t->pos, BAG_AT(t));
    if (bag != 0) {
        func_0059F150(t, 1, 8);
        t->unkC38 = bag;
        t->act[3] = bag;
        return 1;
    }
    if ((u8)CARRIER(t) != 0xFF) {
        o = &D_00476DD0[CARRIER(t)];
        if (o->active != 0 && (s8)o->visible != 0 && t->scenario == o->unk1E2) {
            t->target = o;
            t->unkC25 = 0;
            t->unkC26 = CARRIER(t);
            t->unkBF8[CARRIER(t)] = 0x1FFF;
            return 1;
        }
    }
    return 0;
}
#endif

/* Whether his target is in his reach. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0059FA30(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return 0;
    }
    if (func_00579C60(t) == 0) {
        return 0;
    }
    return func_005765B0(t, who, 0x8000, 100.0f, 0x15) != 0;
}
#endif

/* Whether he leaves (whoever runs the room says so, while someone is there): for a bag in another room, for
   who carries someone, or once he has seen enough. */
s8 func_0059FAB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s8 func_0059FAB0(Thing *t) {
    DrawObjFull *o = D_00476DD0;
    s32 found = 0;
    s32 i;

    if (t->unkB9A == 0 || D_0048BF60.unk1D != func_001AF440(t->scenario) || t->unk520 == 5) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++, o++) {
        if (o->active != 0 && (s8)o->visible != 0 && (u8)func_00634640(o, 0) == 0 && o->unk1E2 == t->scenario) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return 1;
    }
    found = 0;
    for (i = 1; i < 0x23; i++) {
        if (D_006FC010[i] != 0 && func_005A0260(t->unkBA9, i) == 0 && func_00585920(i, 0x3200) != 0) {
            found = 1;
            if (i == t->scenario) {
                found = 2;
                break;
            }
        }
    }
    if (found == 1) {
        return 1;
    }
    if (func_0059FDB0(t) != 0) {
        return 1;
    }
    return ENOUGH(t) < 0;
}
#endif

/* The nearest duct here and its place; -1: none. */
s8 func_0059FC60(Thing *t, f32 *out);
#ifdef NON_MATCHING   /* first draft */
s8 func_0059FC60(Thing *t, f32 *out) {
    f32 near = 10000;
    f32 d;
    Vec3 *at;
    s32 best = -1;
    s32 i;

    if (func_005A0260(t->unkBA9, t->scenario) != 0) {
        return best;
    }
    at = D_006FC040[t->scenario];
    if (at == NULL) {
        return best;
    }
    for (i = 0; i < D_006FC010[t->scenario]; i++) {
        d = func_001916E0(t->pos, &at[i].x);
        if (d < near) {
            near = d;
            best = i;
        }
    }
    if (best >= 0) {
        *(Vec3 *)out = D_006FC040[t->scenario][best];
    }
    return best;
}
#endif

/* Who carries someone in another room that has a duct: player + 1, or 0. */
s8 func_0059FDB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s8 func_0059FDB0(Thing *t) {
    s32 who = CARRIER(t);
    DrawObjFull *o;

    if ((u8)who == 0xFF || who < 0 || who >= 4) {
        return 0;
    }
    o = &D_00476DD0[who];
    if (o->active != 0 && o->unk1E2 != t->scenario && D_006FC010[o->unk1E2] > 0
        && func_005A0260(t->unkBA9, o->unk1E2) == 0) {
        return who + 1;
    }
    return 0;
}
#endif

/* The duct of room nearest to: 0, 1 a bag of blood, 2 who carries someone, 3 anyone, else any (0xFF: none). */
u8 func_0059FE80(u8 room, s8 how);
#ifdef NON_MATCHING   /* first draft */
#define NEAREST_DUCT(pos) \
    for (i = 0; i < D_006FC010[room]; i++) { \
        d = func_001916E0(pos, &at[i].x); \
        if (d < near) { \
            near = d; \
            best = i; \
        } \
    }
#ifdef NON_MATCHING   /* first draft */
u8 func_0059FE80(u8 room, s8 how) {
    Vec3 *at = D_006FC040[room];
    f32 near = 10000;
    f32 d;
    ItemSlot *e;
    DrawObjFull *o;
    u8 best = 0xFF;
    s32 k;
    s8 i;

    if (at == NULL) {
        return 0xFF;
    }
    switch (how) {
    case 0:
    case 1:
        for (k = 0, e = D_003967D0; k < 0x100; k++, e++) {
            if (e->active != 0 && (u16)e->owner == 0 && (e->flags & 1) && (u8)e->unk1 == room && e->unk6 == 0x3200) {
                NEAREST_DUCT(e->pos)
            }
        }
        break;
    case 2:
        for (k = 0, o = D_00476DD0; k < D_0023BE14; k++, o++) {
            if (o->active != 0 && o->unk1E2 == room && (o->unkBA0 & 2)) {
                NEAREST_DUCT(o->unk38)
            }
        }
        break;
    case 3:
        for (k = 0, o = D_00476DD0; k < D_0023BE14; k++, o++) {
            if (o->active != 0 && o->unk1E2 == room) {
                NEAREST_DUCT(o->unk38)
            }
        }
        break;
    default:
        best = (func_001ADEF0(1) & 0xFFFF) % D_006FC010[room];
        break;
    }
    return best;
}
#endif
#endif

/* The place of duct i of room. */
s32 func_005A01A0(f32 *out, u8 room, s8 i) {
    if (i >= 0 && i < D_006FC010[room]) {
        *(Vec3 *)out = D_006FC040[room][i];
        return 1;
    }
    return 0;
}

/* A bag of blood in room is empty (he was there while nobody looked). */
s32 func_005A0220(u8 room) {
    u8 bag = func_00585920(room, 0x3200);

    if (bag != 0) {
        func_00585880(bag);
        return 1;
    }
    return 0;
}

/* Online, whether he (a: unkBA9) can't use room's ducts. */
s8 func_005A0260(u8 a, u16 room) {
    if (func_001AF4D0() == 0) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (a != 2 && room == 0x20) {
        return 1;
    }
    return 0;
}

/* Whether he is at room 0x20's door (50 in front of him) and can use it. */
s32 func_005A02E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005A02E0(Thing *t) {
    Vec3 v = D_006D7030;

    if (D_00306590.unk1A != 0x1C || t->scenario != 0x20 || D_0048BF60.unk1D != func_001AF440(t->scenario)) {
        return 0;
    }
    func_00191590(&v.x, D_00239E18 * (f32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&v.x, &v.x, t->pos);
    t->unkABB = 0;
    t->unkAB9 = 0;
    t->unkAB8 = 0;
    func_005ABBE0(20.0f, &v.x, t, 4);
    if (t->unkAB8 == 0) {
        return 0;
    }
    return t->unkABB == func_00551650(1);
}
#endif

/* Who carries someone. */
void func_005A0410(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005A0410(Thing *t) {
    DrawObjFull *o = D_00476DD0;
    s32 i;

    for (i = 0; i < D_0023BE14; i++, o++) {
        if (o->active == 0) {
            continue;
        }
        if (o->unkBA0 & 2) {
            if (!(CARRIERS(t) & (1 << i))) {
                CARRIER(t) = i;
            }
            CARRIERS(t) |= 1 << i;
        } else {
            if (CARRIER(t) == i) {
                CARRIER(t) = -1;
            }
            CARRIERS(t) &= ~(1 << i);
        }
    }
}
#endif

void func_0018F8E0(f32 x, f32 y, f32 z, f32 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, f32 *m);
void func_001AE9C0(s32 id, f32 *m);

/* The two textures of his that move (func_005A0570). */
void func_005A04C0(Thing *t, s32 which);
#ifdef NON_MATCHING   /* first draft */
void func_005A04C0(Thing *t, s32 which) {
    f32 m[16];

    switch (which) {
    case 1:
        func_0018F8E0(0.0f, FIELD(t, f32, 0xD24), 0.0f, m);
        func_0018FCA0(0.0f, 0.0f, 0.0f, m);
        func_001AE9C0(0x19, m);
        break;
    case 2:
        func_0018F8E0(0.0f, FIELD(t, f32, 0xD28), 0.0f, m);
        func_0018FCA0(0.0f, 0.0f, 0.0f, m);
        func_001AE9C0(0x19, m);
        break;
    }
}
#endif

/* How far: round in 450 and in 90 frames (a task of his). */
void func_005A0570(Thing *p) {
    Thing *t = FIELD(p, Thing *, 0x28);

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->act[1] = 0;
        p->unkC = 450;
        p->unkE = 90;
        p->visible = 1;
        break;
    case 1:
        if (--p->unkC < 0) {
            p->unkC = 449;
        }
        if (--p->unkE < 0) {
            p->unkE = 89;
        }
        FIELD(t, f32, 0xD24) = (f32)p->unkC / 450.0f;
        FIELD(t, f32, 0xD28) = (f32)p->unkE / 90.0f;
        break;
    }
}

/* Whether he can be moved to where another console has him (within 500). */
s32 func_005A0640(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005A0640(Thing *t) {
    f32 d;

    if (t->pull.act[0] != 1 || t->pull.act[1] == 0xA || t->pull.act[1] > 0xD) {
        return 0;
    }
    func_00340560(t->pull.step, t->pull.pos, t->pos);
    d = func_00191690(t->pull.step);
    t->pull.turn = t->pull.rot - t->rot[1];
    if (!(d < 500.0f)) {
        return 0;
    }
    t->pull.walk = !(d <= 200.0f);
    return 1;
}
#endif

void func_005A0700(Thing *t) {
    ACT(t, 1, 0xF)
}

/* ---- shared with others ---- */

void func_00585370(u8 slot, s32 player, s32 a);
void func_00581320(u8 i);
void func_00561810(u8 i);

/* Item i, a bag of blood, is used up. */
#ifndef VERSION_F2
void func_005858C0(u16 i) {
    if (D_003967D0[i].unk6 == 0x3200) {
        func_00581320(i);
        func_00561810(i);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_003967D6[][0x1E];

void func_005858C0(u16 i) {
    s32 temp_a1;

    u16 temp_a0;

    temp_a1 = i & 0xFFFF;
    if ((D_003967D0[temp_a1].active != 0) && ((temp_a0 = *D_003967D6[temp_a1], (temp_a0 == 0x2CF7)) || (temp_a0 == 0x2B01) || (temp_a0 == 0xA1))) {
        func_00581320(i & 0xFF);
        func_00561810(i & 0xFF);
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_00585880(u8 i) {
    func_005858C0(i);
    func_00585370(i, 0, 4);
}
#endif

/* The item id lying in room: its slot (0: none). */
u8 func_00585920(u8 room, u16 id);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
u8 func_00585920(u8 room, u16 id) {
    ItemSlot *e = D_003967D0;
    s32 i;

    for (i = 0; i < 0x100; i++, e++) {
        if (e->active != 0 && (u16)e->owner == 0 && (e->flags & 1) && (u8)e->unk1 == room && e->unk6 == id) {
            return i;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_00585920(u8 room, u16 id) {
    ItemSlot *var_a3;
    s32 var_a4;

    s64 var_v0;

    var_v0 = 0;
    var_a3 = D_003967D0;
    var_a4 = 0;
    do {
        if (var_a3->active != 0) {
            if (((u16)var_a3->owner == 0) && (var_a3->flags & 1) && ((u8)var_a3->unk1 == (room & 0xFF)) && (var_a3->unk6 == (id & 0xFFFF)) && ((u16)var_a3->owner == 0)) {
                var_v0 = (s8)((var_v0 + 1));
            }
        }
        var_a4 += 1;
        var_a3 = (ItemSlot *)((u8 *)var_a3 + 0x3C);
    } while (var_a4 < 0x100);
    return (u8)var_v0;
}
#endif
#endif

/* The others are told that t goes to room (a: how; 0x33 by its place, which D_0071A000's message has). */
void func_00576700(Thing *t, u8 room, s8 a);
#ifdef NON_MATCHING   /* first draft */
void func_00576700(Thing *t, u8 room, s8 a) {
    extern u8 D_006DC780[];
    extern u8 D_0071A000[];
    EnemySet *set;
    f32 at[3];
    s8 bits;

    if (func_001AF510() == 0 || t->unkB9C == 1) {
        return;
    }
    D_0071A000[0] = a;
    D_0071A000[1] = D_006DC780[a];
    D_0071A000[3] = t->set;
    set = &D_0071A030[t->set];
    at[0] = set->pos[0];
    at[1] = set->pos[1];
    at[2] = set->pos[2];
    if (a == 0x33) {
        D_0071A000[4] = room;
        D_0071A000[5] = 0;
        bits = 0;
        func_0060E940(at, &D_0071A000[6], 0, &bits);
    }
    set->room = room;
    set->door = 0;
    set->unk39 = 0;
    func_006094A0(t);
}
#endif

/* t is down: for how long, as whoever runs the room says. */
void func_00577BC0(Thing *t) {
    extern u8 D_006F7617[][0x40];

    if (func_001AF510() == 1) {
        if (D_0048BF60.unk1D != func_001AF440(t->scenario)) {
            D_00386310[t->set] = D_006F7617[FIELD(&D_0048BF60, u8, 0xBA) & 3][0];
            if (D_00386310[t->set] < 0xFD) {
                D_00386310[t->set] += 2;
            }
        } else {
            func_0060DC80(t, t->unkC85);
        }
    } else {
        func_0060DC80(t, t->unkC85);
    }
    t->unkB9E = t->act[1];
    func_00576690(t, 9);
}

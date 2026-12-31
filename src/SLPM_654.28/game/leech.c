#include "common.h"
void func_00191410(f32 *v, const f32 *m);
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "item.h"
#include "vecinl.h"
#include "leech.h"

/* GAME.BIN: enemy kind 0x18 (D_006D7110; model 0x37): the leeches of scenario 0x1C. They crawl about, go for
   whoever is near or carries someone, or for the bag of blood (item 0x3200) when there is one, jump at
   people and hold on to one of ten places on them. */

typedef void (*LeechFn)(Thing *t);

/* Where on a character one holds on. */
typedef struct {
    s32 part;
    Vec3 ofs;
} HoldPlace;

extern DrawObjFull D_00476DD0[8];
extern Thing *D_0023BDF4;       /* the things */
extern s8 D_0023BE14;           /* players */
extern u8 D_0023BF7C;           /* frames per game frame */
extern u8 D_003AEF55[];         /* the camera set looked through */
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed, ... */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern LeechFn D_006D80E0[];    /* its states, by action */
extern LeechFn D_006D8100[];    /* 1: about, by step */
extern LeechFn D_0023A938[2];   /* 2: at someone */
extern LeechFn D_006D8130[];    /* 4: dead */
extern LeechFn D_006D8150[];    /* 5: not there yet, or no more */
extern HoldPlace D_006D8040[10];
extern void *D_0023ABF8;
extern void *D_0023ABFC;
extern Vec4f *D_0023AC00;
extern f32 D_00239E10;          /* 14.8 */
extern f32 D_00239E14;          /* 0.001 */
extern f32 D_00239E18;          /* 2 pi */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF440(s32 room);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
f32 func_00191A70(f32 x);
f32 func_00191B50(f32 y, f32 x);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
s32 func_005780F0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
f32 func_005794A0(Thing *t, s8 i);
s16 func_00579590(Thing *t, s8 who);
f32 func_00579870(Thing *t, s8 i);
s32 func_00579B30(Thing *t, DrawObjFull *o);
s8 func_00579C60(Thing *t);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005AE7A0(Thing *t);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
s16 func_00603260(Thing *t, u8 n);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
u8 func_00630FC0(DrawObjFull *o);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
void func_006352F0(DrawObjFull *o);
s32 func_00636E80(DrawObjFull *o);

void func_005B7AF0(Thing *t);
void func_005B7B70(Thing *t);
void func_005B7D60(Thing *t, u8 act, u8 kind);
void func_005B7E40(Thing *t);
u8 func_005B8050(Thing *t);
void func_005B81D0(Thing *t);
void func_005B8390(Thing *t, s32 motion, f32 start);
void func_005B83F0(Thing *t);
u8 func_005B8450(Thing *t);
u8 func_005B84A0(Thing *t);
void func_005B85F0(Thing *t, f32 drop, f32 up);
s8 func_005B86A0(Thing *t);
s8 func_005B8940(Thing *t);
void func_005B8BF0(Thing *t);
void func_005B8DA0(Thing *t);
void func_005B8E70(Thing *t);

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define IN_WATER(t) FIELD(t, u8, 0x188)
#define RISE(t)     FIELD(t, f32, 0x4E8)    /* its motion's own movement up */
#define VEL(t)      (&FIELD(t, f32, 0xD00)) /* (jumping, falling) */
#define ON(t)       FIELD(t, u8, 0xD0C)     /* the player it holds on to + 1, */
#define SPOT(t)     FIELD(t, u8, 0xD0D)     /* and where (D_006D8040) */

#define BONES(o)    ((f32 **)((u8 *)(o)->model + 0x820))

static inline f32 at_least(f32 a, f32 b) {
    if (a <= b) {
        a = b;
    }
    return a;
}

/* It falls (func_005B85F0): dy from the floor, at first upwards by `up`. */
#define LEAVES_GROUND(t, dy, up) \
    func_005B85F0(t, at_least(dy, D_00239E14), up);

/* Its motion's speed: so that it lasts as long as the fall. */
#define MOTION_LASTS(t, frames) \
    if ((t)->unkE > 0) { \
        (t)->unkC40 = (frames) / (f32)(t)->unkE; \
    } else { \
        (t)->unkC40 = 1.0f; \
    }

static inline void move(f32 *p, f32 *v) {
    func_003404F0(p, p, v);
}

#define FALLS(t) \
    VEL(t)[1] -= (t)->unkD0; \
    move((t)->pos, VEL(t));

/* The distance to what it is after. */
f32 func_00579AD0(Thing *t, DrawObjFull *who) {
    f32 d = t->unkBD4;

    if (who == NULL) {
        return d;
    }
    t->unkC3C = d;
    if (who->type == 0) {
        d = func_005794A0(t, who->kind);
    } else if (who->type == 1) {
        d = func_00579870(t, who->kind);
    }
    return d;
}

/* The bag of blood on the floor (item 0x3200) nearest to pos, at its height: its number (0: none) and place. */
u8 func_00585620(f32 *pos, f32 *out);
#ifdef NON_MATCHING   /* first draft */
u8 func_00585620(f32 *pos, f32 *out) {
    extern ItemObj *D_0023BDB8;
    ItemObj *o;
    ItemObj *best = NULL;
    f32 near = 10000;
    f32 d;

    for (o = D_0023BDB8; o != NULL; o = o->prev) {
        if (o->active != 0 && (s8)o->unk1 != 0 && o->id == GAME(0x3200, 0x2B01) && D_003967D0[o->index].active != 0
            && func_00191A70(pos[1] - o->pos[1]) < GAME(100.0f, 200.0f)) {
            d = func_001916E0(pos, o->pos);
            if (d < near) {
                near = d;
                best = o;
            }
        }
    }
    if (best == NULL) {
        return 0;
    }
    *(Vec3 *)out = *(Vec3 *)best->pos;
    return best->index;
}
#endif

/* Each frame. */
void func_005B4C60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B4C60(Thing *t) {
    DrawObjFull *who;
    s32 hit;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    t->unkC94 |= 0x201;
    who = t->target;
    if (who != NULL) {
        t->unkBD4 = func_00579AD0(t, who);
        t->unkBD8 = func_00579B30(t, who);
    }
    if (t->unk13F != 0) {
        hit = func_005B8050(t);
        if (hit != 0) {
            if (hit == 1) {
                func_005B7E40(t);
            }
            func_00576690(t, 2);
        }
    }
    func_005B8BF0(t);
    func_005B8DA0(t);
    D_006D80E0[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_005B81D0(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_00576690(t, t->unkC36);
    if (func_001AF510() == 1) {
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B4C60(Thing *t) {
    s32 temp_v1;
    u8 *temp_s1;

    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    t->unkC94 |= 0x201;
    temp_s1 = t->target;
    if (temp_s1 != NULL) {
        t->unkBD4 = func_00579AD0(t, (DrawObjFull *) temp_s1);
        t->unkBD8 = func_00579B30(t, (DrawObjFull *) temp_s1);
    }
    if (t->unk13F != 0) {
        temp_v1 = func_005B8050(t) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_005B7E40(t);
            }
            func_00576690(t, 2);
        }
    }
    ((s16 (*)(Thing *)) D_006D80E0[t->act[0]])(t);
    if (t->unkC82 == 0) {
        func_005B81D0(t);
    } else {
        memset(t->unkC0, 0, 0xCU);
    }
    func_00576690(t, (s32) t->unkC36);
}
#endif
#endif

/* Action 0: starts, as its set says. */
void func_005B4DD0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B4DD0(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023ABF8;
    t->unk1D8 = D_0023ABFC;
    t->unkC70 = *D_0023AC00;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x40;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 5;
    t->unk552 = 4;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkC40 = 1.0f;
    WHOLE(t)
    if (t->unkC2B != 0) {
        ACT(t, 5, t->unkC2B - 1)
        t->visible = 0;
        if (t->act[1] == 8) {
            func_005B7E40(t);
            t->unkC36 = 1;
        }
    } else {
        if (D_0071A030[t->set].unk45 & 1) {
            ACT(t, 5, 8)
            t->visible = 0;
            func_005B7E40(t);
        } else {
            ACT(t, 1, 0)
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_005B7E40(t);
        }
        t->unkC36 = 1;
    }
    func_005B83F0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

void func_005B4DD0(Thing *t) {
    f32 temp_f0;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023ABF8;
    t->unk1D8 = D_0023ABFC;
    *(Vec3 *)t->unkC70.v = *(Vec3 *)D_0023AC00->v;
    t->unkC70.v[3] = D_0023AC00->v[3];
    *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
    t->unk1AC.v[3] = t->unkC70.v[3];
    *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unkC94 |= 0x40;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 5;
    t->unk552 = 4;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    t->unkC40 = 1.0f;
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    temp_f0 = func_00578820(t);
    t->scale[2] = temp_f0;
    t->scale[1] = temp_f0;
    t->scale[0] = temp_f0;
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        if (t->act[1] == 0) {
            func_005B7E40(t);
            goto block_8;
        }
    } else {
        if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 1) {
            t->visible = 0;
            t->act[0] = 5;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            func_005B7E40(t);
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            if (t->hp <= 0) {
                t->hp = t->maxHp;
            }
            func_005B7E40(t);
        }
block_8:
        t->unkC36 = 1;
    }
    func_005B83F0(t);
}
#endif
#endif

/* ---- 1: about ---- */

#ifndef VERSION_F2
void func_005B5010(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 4);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        func_005B8450(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        WHOLE(t)
    }
    D_006D8100[t->act[1]](t);
    func_005B8E70(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B5010(Thing *t) {
    f32 temp_f0;

    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 4);
    if ((t->act[1] >= 3) && (t->act[1] < 7)) {
        func_005B8450(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        temp_f0 = func_00578820(t);
        t->scale[2] = temp_f0;
        t->scale[1] = temp_f0;
        t->scale[0] = temp_f0;
    }
    ((s16 (*)(Thing *)) D_006D8100[t->act[1]])(t);
}
#endif

/* (1, 0): still, until someone is noticed. */
void func_005B50C0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                func_005B7AF0(t);
            }
        } else if (func_005B8450(t)) {
            func_005B7B70(t);
        }
        break;
    }
}

/* (1, 1): crawls on. */
void func_005B5190(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 1, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005B7AF0(t);
        } else if (func_005B8450(t)) {
            func_005B7B70(t);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* (1, 2): turns, one way or the other. */
void func_005B5260(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = D_0023BF7C * 0x16C;
            func_005B8390(t, 4, 0.0f);
        } else {
            t->unk9A = D_0023BF7C * -0x16C;
            func_005B8390(t, 3, 0.0f);
        }
        func_0055C4E0(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            func_005B7AF0(t);
        } else if (func_005B8450(t)) {
            func_005B7B70(t);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* (1, 3): still, with someone near. */
void func_005B5380(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005B7B70(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* (1, 4), (1, 5): towards them, slowly or fast. */
#define LEECH_GOES(func, motion, k) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005B8390(t, motion, 0.0f); \
        func_0055C4E0(t); \
        t->unk9A = D_0023BF7C * 0x16C; \
        break; \
    case 1: \
        if (--t->unkE < 0) { \
            func_005B7B70(t); \
        } else if (t->unkBD4 < 100.0f) { \
            func_005B7B70(t); \
        } else { \
            t->rot[1] += func_006034E0(t->unkBD8, t->unk9A); \
        } \
        func_0055C030(t, D_006F4DC0[t->unkBA1][k]); \
        break; \
    } \
}

LEECH_GOES(func_005B5420, 1, 0)
LEECH_GOES(func_005B5520, 2, 1)

/* (1, 6): turns to them, then action (1, act[3]). */
void func_005B5630(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            func_005B8390(t, 3, 0.0f);
        } else {
            func_005B8390(t, 4, 0.0f);
        }
        func_0055C4E0(t);
        t->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            func_005B7D60(t, 1, t->act[3]);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unk9A);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* (1, 7): to the bag act[3]. */
void func_005B5730(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B5730(Thing *t) {
    f32 d;
    f32 x;
    f32 z;
    s16 turn;
    u8 bag;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 2, 0.0f);
        func_0055C4E0(t);
        TO_BAG(t, t->act[3])
        break;
    case 1:
        bag = func_00585620(t->pos, t->unkC44);
        if (bag == 0) {
            t->act[2]++;
            break;
        }
        if (t->unkC38 != bag) {
            TO_BAG(t, bag)
        }
        x = t->unkC44[0] - t->pos[0];
        z = t->unkC44[2] - t->pos[2];
        d = func_00341860(x * x + z * z);
        turn = func_00346C50(t->pos, t->unkC44) - t->rot[1];
        if (d < 20.0f) {
            func_005B7D60(t, 1, 8);
            t->act[3] = t->unkC38;
        } else {
            t->rot[1] += func_006034E0(turn, t->unkBDA);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][1]);
        break;
    case 2:
        if (--t->unkE < 0) {
            func_005B7B70(t);
        }
        func_0055C030(t, D_006F4DC0[t->unkBA1][1]);
        break;
    }
}
#endif

/* (1, 8): at the bag, as long as it is there. */
void func_005B5950(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B5950(Thing *t) {
    u8 bag;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 0, 0.0f);
        func_0055C4E0(t);
        TO_BAG(t, t->act[3])
        break;
    case 1:
        bag = func_00585620(t->pos, t->unkC44);
        if (t->unkC38 != bag) {
            t->act[2]++;
            t->unkC38 = bag;
        }
        if (t->layers[0].unk0 == 14.0f) {
            func_001B79B0(t, 9, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        if (--t->unkE < 0) {
            if (t->unkC38 == 0) {
                func_005B7B70(t);
            } else {
                func_005B7D60(t, 1, 7);
                t->act[3] = t->unkC38;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* (1, 9): moved to where another console has it (t->pull). */
void func_005B5AC0(Thing *t) {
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
            func_005B8390(t, 2, 0.0f);
            func_0055C4E0(t);
        } else {
            func_005B8390(t, 1, 0.0f);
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

void func_005B5C70(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        WHOLE(t)
    }
    D_0023A938[t->act[1]](t);
}

/* (2, 0): draws itself up, jumps; if it gets there it holds on (2, 1). */
void func_005B5CE0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B5CE0(Thing *t) {
    f32 v;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 5, 0.0f);
        t->unkC40 = (f32)t->unkE / 120.0f;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->unk12 = 0;
        func_005B8390(t, 6, 0.0f);
        t->unk194 = GAME(0x848, 0x48);
        break;
    case 3:
        t->unkBA5 = 1;
        if (func_0055C030(t, 1.0f) > 0) {
            HURT(t) |= 1;
            func_005B7D60(t, 1, 3);
            t->unk194 = 0;
        } else if (t->unk12 == 0 && !(t->layers[0].unk0 < 20.0f)) {
            t->unk12 = 1;
            HURT(t) &= 0xFE;
            func_005A9960(t, 0x40, 1);
        } else if (!(t->layers[0].unk0 < 20.0f) && (s8)func_005780F0(t) != 0) {
            if (func_005B86A0(t) != 0) {
                HURT(t) |= 1;
                func_005B7D60(t, 2, 1);
                t->unk194 = 0;
            }
        } else if (t->layers[0].unk0 == 50.0f) {
            VEL(t)[1] = RISE(t);
            t->unkD0 = D_0023BF7C;
        } else if (!(t->layers[0].unk0 <= 50.0f) && !(t->pos[1] - t->unk170 <= 5.0f)) {
            v = VEL(t)[1] - t->unkD0;
            VEL(t)[1] = v;
            t->pos[1] += v;
        }
        if (IN_WATER(t) == 0 && t->pos[1] + RISE(t) < t->unk170) {
            HURT(t) |= 1;
            t->unkBA5 = 0;
        }
        break;
    }
}
#endif

/* (2, 1): holds on, and hurts; shaken off (or done) it falls. */
void func_005B5FC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B5FC0(Thing *t) {
    DrawObjFull *who = t->target;

    if (who == NULL) {
        return;
    }
    if (t->act[2] < 2) {
        t->unk54A |= 1;
        t->unk32 = 0xFF;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B8390(t, 7, 0.0f);
        func_0055C4E0(t);
        t->unkE = 10;
        t->unkC = 60;
        ON(t) = (t->act[3] >> 4) & 0xF;
        SPOT(t) = t->act[3] & 0xF;
        if (func_005B8940(t) == 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if ((u8)func_00636E80(who) != 0 || func_00579C60(t) == 0) {
            t->act[2]++;
        } else if (FIELD(who, u8, 0x54F) == 0xA0 || FIELD(who, u8, 0x54F) == 0xB0) {
            t->act[2]++;
        } else if (t->unkC < 0) {
            t->act[2]++;
        } else if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                t->act[2]++;
            } else if (t->unkE % 5 == 0) {
                HURT(t) &= 0xFE;
                func_005A9960(t, 0x41, 1);
            }
        }
        t->unkC -= func_00630FC0(who);
        func_005B8940(t);
        break;
    case 2:
        t->act[2]++;
        t->rot[0] = 0;
        func_005B8390(t, 8, 0.0f);
        HURT(t) |= 1;
        VEL(t)[2] = 0.0f;
        VEL(t)[0] = 0.0f;
        LEAVES_GROUND(t, t->pos[1] - t->unk170, 0.0f)
        MOTION_LASTS(t, 20.0f / (f32)D_0023BF7C)
        ON(t) = 0;
        SPOT(t) = 0;
        break;
    case 3:
        FALLS(t)
        if (--t->unkE < 0) {
            t->pos[1] = t->unk170;
        }
        if (func_0055C030(t, t->unkC40) > 0) {
            if (t->hp > 0) {
                t->act[2]++;
            } else {
                func_005B7D60(t, 4, 3);
            }
        }
        break;
    case 4:
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_005B8390(t, 9, 0.0f);
        break;
    case 5:
        if (func_0055C030(t, 1.0f) > 0) {
            func_005B7D60(t, 1, 3);
        }
        break;
    }
}
#endif

/* ---- 4: dead ---- */

void func_005B63B0(Thing *t) {
    t->unk32 = 0xFF;
    if (t->act[2] == 0) {
        t->visible = 1;
        WHOLE(t)
    }
    D_006D8130[t->act[1]](t);
}

/* (4, 0), (4, 1): where it was, by what killed it. */
#define LEECH_DIES(func, motion) \
void func(Thing *t) { \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        func_005B8390(t, motion, 0.0f); \
        func_006050D0(t); \
        func_005AE7A0(t); \
        func_001B79B0(t, 0xC, 0); \
        t->hp = 0; \
        break; \
    case 1: \
        if (func_0055C030(t, 1.0f) > 0) { \
            func_005B7D60(t, 4, 3); \
        } \
        break; \
    } \
}

LEECH_DIES(func_005B6430, 0xA)
LEECH_DIES(func_005B64E0, 0xB)

/* What both that fall dead do after they were let go (steps 1 on). */
#define DEAD_FALLS(t) \
    case 1: \
        t->unkBA5 = 1; \
        FALLS(t) \
        if (--t->unkE < 0) { \
            t->act[2]++; \
            t->pos[1] = t->unk170; \
        } else if (t->pos[1] < t->unk170) { \
            t->act[2]++; \
            t->pos[1] = t->unk170; \
        } \
        func_0055C030(t, t->unkC40); \
        break; \
    case 2: \
        t->act[2]++; \
        func_005B8390(t, 0xD, 0.0f); \
        func_005AE7A0(t); \
        func_001B79B0(t, 0xC, 0); \
        break; \
    case 3: \
        if (func_0055C030(t, 1.0f) > 0) { \
            func_005B7D60(t, 4, 3); \
        } \
        break;

/* (4, 2): on someone: it falls off, away from who hit it. */
void func_005B6590(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B6590(Thing *t) {
    f32 v[3] = { 0 };
    DrawObjFull *by = t->unk11C;
    f32 d;

    if (by == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        t->rot[1] = func_00579590(t, by->kind);
        func_005B8390(t, 0xC, 0.0f);
        func_00340410(v, t->pos, by->unk38);
        d = func_00191690(v);
        if (!(d <= 0.0f)) {
            func_003405D0(10.0f / d, v, v);
        }
        *(Vec3 *)VEL(t) = *(Vec3 *)v;
        LEAVES_GROUND(t, t->pos[1] - t->unk170, 0.0f)
        MOTION_LASTS(t, t->layers[0].unk4)
        func_006050D0(t);
        t->hp = 0;
        break;
    DEAD_FALLS(t)
    }
}
#endif

/* (4, 3): it melts away; as D_0071A030's unk2A 9 it is gone. */
#ifndef VERSION_F2
void func_005B6820(Thing *t) {
    s32 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        WHOLE(t)
        t->unkE = t->unk12 = 60 / D_0023BF7C;
        t->hp = 0;
        if (t->unkBE8[0] == 2) {
            func_005AE7A0(t);
            func_001B79B0(t, 0xC, 0);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            KEPT_AS(t, 9)
            func_005B7D60(t, 5, 8);
        } else {
            n = t->unkE * 0xFF / t->unk12;
            t->color[2] = n;
            t->color[1] = n;
            t->color[0] = n;
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05A[];
extern u8 D_0071A074[][0x60];

void func_005B6820(Thing *t) {
    f32 temp_f0;
    s32 temp_lo;
    s32 temp_lo_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        temp_f0 = func_00578820(t);
        t->scale[2] = temp_f0;
        t->scale[1] = temp_f0;
        t->scale[0] = temp_f0;
        temp_lo = 0x3C / (s32)D_0023BF7C;
        t->unk12 = (s16)temp_lo;
        t->unkE = (s16)temp_lo;
        t->hp = 0;
        if (t->unkBE8[0] == 2) {
            func_005AE7A0(t);
            func_001B79B0(t, 0xC, 0);
        }
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            if (*D_0071A074[t->set] == 1) {
                t->unkC2B = 1;
                FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 1;
                func_00576690(t, 0x32);
                func_005B7D60(t, 5, 0);
            } else {
                t->unkC2B = 3;
                FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 3;
                func_00576690(t, 0x32);
                func_005B7D60(t, 5, 2);
            }
        } else {
            temp_lo_2 = (s32)(t->unkE * 0xFF) / (s16)t->unk12;
            t->color[2] = (u8)temp_lo_2;
            t->color[1] = (u8)temp_lo_2;
            t->color[0] = (u8)temp_lo_2;
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}
#endif

/* (4, 4): off the wall or the ceiling. */
void func_005B69A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B69A0(Thing *t) {
    if (t->unk11C == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        if (t->scenario == 0x1A) {
            t->rot[1] = -0x4000;
        }
        func_005B8390(t, 0xC, 0.0f);
        VEL(t)[0] = 5.0f;
        VEL(t)[2] = 0.0f;
        LEAVES_GROUND(t, t->pos[1] - t->unk170, 4.0f)
        MOTION_LASTS(t, t->layers[0].unk4)
        func_006050D0(t);
        t->hp = 0;
        break;
    DEAD_FALLS(t)
    }
}
#endif

/* ---- 5: not there yet (steps 0 to 7, two and two: waiting, then coming), or no more ---- */

void func_005B6BA0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x100;
    if (t->act[2] == 0) {
        WHOLE(t)
    }
    D_006D8150[t->act[1]](t);
}

/* Until its set's unk2E says so (whoever runs the room tells the others). */
#define LEECH_WAITS(func, n) \
void func(Thing *t) { \
    t->unk54A |= 1; \
    t->unkBA5 = 1; \
    switch (t->act[2]) { \
    case 0: \
        t->act[2]++; \
        t->visible = 0; \
        break; \
    case 1: \
        if (D_0048BF60.unk1D == func_001AF440(t->scenario) && D_0071A030[t->set].unk2E != 0) { \
            KEPT_AS(t, n) \
            func_005B7D60(t, 5, n - 1); \
        } \
        break; \
    } \
}

LEECH_WAITS(func_005B6C20, 2)

/* It has come down: motion 0xF as long as it falls, then 0x10. */
#define LEECH_DROPS(t) \
        func_005B8390(t, 0xF, 0.0f); \
        VEL(t)[2] = 0.0f; \
        VEL(t)[0] = 0.0f; \
        LEAVES_GROUND(t, t->pos[1] - (D_00239E10 + t->unk170), 1.0f) \
        MOTION_LASTS(t, 16.0f / (f32)D_0023BF7C)
#define LEECH_LANDS(t) \
        FALLS(t) \
        if (--t->unkE < 0) { \
            t->act[2]++; \
            t->pos[1] = t->unk170; \
            func_005B8390(t, 0x10, 0.0f); \
        } else { \
            func_0055C030(t, t->unkC40); \
        }

/* (5, 1): out of the ceiling. */
void func_005B6D10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B6D10(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005B8390(t, 0xE, 0.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        LEECH_DROPS(t)
        break;
    case 3:
        LEECH_LANDS(t)
        break;
    case 4:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_005B7AF0(t);
        }
        break;
    }
}
#endif

LEECH_WAITS(func_005B6F60, 4)

/* Off the wall in a jump (its step n: in the air, else n + 1). */
#define LEECH_JUMPS(t, n) \
        func_0055C030(t, 1.0f); \
        if (t->layers[0].unk0 == 50.0f) { \
            if (!(t->pos[1] - t->unk170 <= 1.0f)) { \
                t->act[2] = n; \
                VEL(t)[0] = t->unkC0[0]; \
                VEL(t)[2] = t->unkC0[2]; \
                LEAVES_GROUND(t, t->pos[1] - t->unk170, RISE(t)) \
            } else { \
                t->act[2] = n + 1; \
            } \
        }
#define LEECH_FLIES(t) \
        FALLS(t) \
        if (--t->unkE < 0) { \
            t->act[2]++; \
            t->pos[1] = t->unk170; \
        } \
        func_0055C030(t, 0.0f);

/* (5, 3) */
void func_005B7050(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B7050(Thing *t) {
    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005B8390(t, 6, 0.0f);
        break;
    case 1:
        LEECH_JUMPS(t, 2)
        break;
    case 2:
        LEECH_FLIES(t)
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_005B7D60(t, 1, 0);
        }
        break;
    }
}
#endif

/* (5, 4): in sight, until there is a bag. */
void func_005B7240(Thing *t) {
    u8 bag;

    t->unk54A |= 1;
    t->unk32 = 0;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005B8390(t, 0, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        if (D_0048BF60.unk1D == func_001AF440(t->scenario) && D_0071A030[t->set].unk2E != 0) {
            bag = func_00585620(t->pos, t->unkC44);
            if (bag != 0) {
                KEPT_AS(t, 6)
                func_005B7D60(t, 5, 5);
                t->act[3] = bag;
            }
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* (5, 5): turns to it and jumps down. */
void func_005B7370(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B7370(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->act[2]++;
        func_005B8390(t, 5, 0.0f);
        t->unkC40 = 1.0f / (f32)(t->set % 3 + 1);
        TO_BAG(t, t->act[3])
        t->unk9A = func_00346C50(t->pos, t->unkC44);
        if (t->scenario == 0x1A && t->unk9A < 0) {
            t->unk9A = 0;
        }
        break;
    case 1:
        if (func_0055C030(t, t->unkC40) > 0) {
            t->act[2]++;
            t->rot[1] = t->unk9A;
        } else {
            t->rot[1] += func_006034E0((s16)(t->unk9A - t->rot[1]), t->unkBDA);
        }
        break;
    case 2:
        t->act[2]++;
        func_005B8390(t, 6, 0.0f);
        break;
    case 3:
        LEECH_JUMPS(t, 4)
        break;
    case 4:
        LEECH_FLIES(t)
        break;
    case 5:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_005B7D60(t, 1, 7);
            t->act[3] = t->unkC38;
        }
        break;
    }
}
#endif

/* (5, 6): until someone is within 200. */
void func_005B7670(Thing *t) {
    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (t->target != NULL && t->unkBD4 < 200.0f) {
            KEPT_AS(t, 8)
            func_005B7D60(t, 5, 7);
        }
        break;
    }
}

/* (5, 7), (5, 9): comes down on them. */
void func_005B7730(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B7730(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = t->maxHp;
        D_0071A030[t->set].unk45 = 0;
        LEECH_DROPS(t)
        break;
    case 1:
        LEECH_LANDS(t)
        break;
    case 2:
        if (func_0055C030(t, 1.0f) > 0) {
            KEPT_AS(t, 0)
            func_005B7AF0(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B7730(Thing *t) {
    f32 *temp_a0;
    f32 var_f0;

    f32 var_f12;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = t->maxHp;
        func_00576690(t, 8);
        t->unkC2E = 0;
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        func_005B8390(t, 0xF, 0.0f);
        FIELD(t, s32, 0xD20) = 0;
        FIELD(t, s32, 0xD18) = 0;
        var_f12 = t->pos[1] - (D_00239E10 + t->unk170);
        if (var_f12 <= D_00239E14) {
            var_f12 = D_00239E14;
        }
        func_005B85F0(t, var_f12, 1.0f);
        if (t->unkE > 0) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            t->unkC40 = (16.0f / var_f0) / (f32)t->unkE;
            return;
        }
        t->unkC40 = 1.0f;
        break;
    case 1:
        temp_a0 = t->pos;
        FIELD(t, f32, 0xD1C) -= t->unkD0;
        func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        t->unkE--;
        if (t->unkE < 0) {
            t->act[2] += 1;
            t->pos[1] = t->unk170;
            func_005B8390(t, 0x10, 0.0f);
            return;
        }
        func_0055C030(t, t->unkC40);
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->unkC2B = 0;
            FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 0;
            func_00576690(t, 0x32);
            func_005B7AF0(t);
        }
        break;
    }
}
#endif
#endif

/* (5, 8): dead: after a while another comes, at a place of the room's (or from above). */
#ifndef VERSION_F2
void func_005B7940(Thing *t) {
    s32 *p;

    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->hp = t->maxHp;
        t->scale[0] = t->scale[1] = t->scale[2] = func_00578820(t);
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (--t->unkE < 0) {
            p = (s32 *)func_00602EA0(D_00306590.unk1C, D_00306590.unk1E, t->unkBAC[9]);
            if (p != NULL) {
                t->pos[0] = p[1];
                t->pos[1] = p[2];
                t->pos[2] = p[3];
                t->rot[1] = ((u16 *)p)[1];
            } else {
                t->pos[1] = 400.0f + t->unk170;
            }
            KEPT_AS(t, 0xA)
            func_005B7D60(t, 5, 9);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B7940(Thing *t) {
    f32 temp_f0;

    u8 *temp_v0;

    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        temp_f0 = func_00578820(t);
        t->scale[2] = temp_f0;
        t->scale[1] = temp_f0;
        t->scale[0] = temp_f0;
        if (*D_0071A074[t->set] == 2) {
block_8:
            t->act[2] = 0xFF;
        }
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            temp_v0 = func_00602EA0(D_00306590.unk1C, D_00306590.unk1E, (u16)t->unkBAC[9]);
            if (temp_v0 != NULL) {
                t->pos[0] = (f32)FIELD(temp_v0, s32, 4);
                t->pos[1] = (f32)FIELD(temp_v0, s32, 8);
                t->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
                t->rot[1] = (s16)FIELD(temp_v0, u16, 2);
                t->unkC2B = 2;
                FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 2;
                func_00576690(t, 0x32);
                func_005B7D60(t, 5, 1);
                return;
            }
            goto block_8;
        }
        break;
    }
}
#endif

/* (5, 10): out of the way (func_005B8DA0). */
void func_005B7AB0(Thing *t) {
    t->unk54A |= 0x1F;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    t->visible = 0;
    if (t->act[2] == 0) {
        t->act[2]++;
    }
}

/* ---- what next ---- */

/* Nobody about: still, on, or a turn. */
#ifndef VERSION_F2
void func_005B7AF0(Thing *t) {
    ACT_WAS(t)
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkBA0 = RANDOM(3);
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_005B7E40(t);
    t->unkC36 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B7AF0(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = (u8)((s32)(func_001ADEF0(1) & 0xFFFF) % 3);
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->unkC36 = 1;
}
#endif

/* Someone is: at them when they are in reach (100, and at its height), else towards them. */
void func_005B7B70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B7B70(Thing *t) {
    DrawObjFull *who = t->target;
    s8 how = 0;
    s16 r;

    if (who == NULL) {
        return;
    }
    ACT_WAS(t)
    if (t->unkBF8[(u8)t->unkC25 * 10 + t->unkC26] < 0xFA) {
        func_005B7AF0(t);
        return;
    }
    if (func_005765B0(t, who, 0x3FFC, 100.0f, 4) != 0) {
        if (func_00191A70(who->unk38[1] - t->pos[1]) < 200.0f) {
            how = 4;
        }
    } else if (!(t->unkBD4 <= 100.0f)) {
        how = 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    switch (how) {
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        break;
    case 1:
        r = func_001ADEF0(1) & 0xF;
        t->act[0] = 1;
        t->act[1] = r < 2 ? 3 : r < 9 ? 4 : 5;
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && t->act[1] == 3 && (t->unkBD8 < -0x800 || t->unkBD8 > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 6;
    }
    func_005B7E40(t);
    t->unkC36 = 1;
}
#endif

/* Action act, kind. */
void func_005B7D60(Thing *t, u8 act, u8 kind) {
    ACT_WAS(t)
    ACT(t, act, kind)
    func_005B7E40(t);
    t->unkC36 = 1;
}

/* What its act[3] says: which way it turns, or where it holds on. */
void func_005B7DB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B7DB0(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
    } else if (t->act[0] == 2 && t->act[1] == 1) {
        t->act[3] = ((ON(t) & 0xF) << 4) | (SPOT(t) & 0xF);
    }
}
#endif

/* For how long. */
#ifndef VERSION_F2
void func_005B7E40(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 4:
            t->unkE = (RANDOM(300) + 300) / D_0023BF7C;
            break;
        case 2:
        case 6:
            t->unkE = (RANDOM(60) + 30) / D_0023BF7C;
            break;
        case 3:
            t->unkE = (RANDOM(60) + 60) / D_0023BF7C;
            break;
        case 5:
            t->unkE = (RANDOM(180) + 120) / D_0023BF7C;
            break;
        case 7:
        case 8:
            t->unkE = RANDOM(60) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->unkE = RANDOM(100) + 100;
        }
        break;
    case 5:
        if (t->act[1] == 8) {
            t->unkE = func_00603260(t, t->unkC2A);
        }
        break;
    }
    func_005B7DB0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B7E40(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
        case 4:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 300) + 0x12C) / (s32)D_0023BF7C);
            break;
        case 2:
        case 6:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x1E) / (s32)D_0023BF7C);
            break;
        case 3:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
            break;
        case 5:
            t->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C);
            break;
        }
        break;
    case 2:
        if (t->act[1] == 0) {
            t->unkE = ((s32)(func_001ADEF0(1) & 0xFFFF) % 100) + 0x64;
            break;
        }
        break;
    case 5:
        if (t->act[1] == 0) {
            t->unkE = func_00603260(t, t->unkC2A);
            break;
        }
        break;
    }
    func_005B7DB0(t);
}
#endif

/* It was hit: 1 when that killed it (and how it dies). */
u8 func_005B8050(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
u8 func_005B8050(Thing *t) {
    DrawObjFull *by = func_00605D80(t);

    t->unk11C = by;
    if (FIELD(t, s32, 0x138) <= 0) {
        return 0;
    }
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x37);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(by);
    }
    if ((s8)func_0060F0C0(t, by, 1000) != 1) {
        return 0;
    }
    D_0071A030[t->set].unk45 = 1;
    ACT_WAS(t)
    if (t->act[0] == 2) {
        HURT(t) |= 1;
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->act[0] == 5 && t->act[1] == 4) {
        t->act[0] = 4;
        t->act[1] = 4;
    } else {
        t->act[0] = 4;
        t->act[1] = FIELD(t, u8, 0x140) == 2 ? 0 : 1;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005B8050(Thing *t) {
    DrawObjFull *temp_v0;

    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (FIELD(t, s32, 0x138) <= 0) {
        return 0;
    }
    D_006F74F0[t->pad140[1]](t, 0x37);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    if (((s8)(func_0060F0C0(t, temp_v0, 0x3E8))) == 1) {
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        if (t->act[0] == 2) {
            t->parts[0x21] |= 1;
            t->act[0] = 4;
            t->act[1] = 2;
            t->act[2] = 0;
            t->act[3] = 0;
            return 1;
        }
        if (t->act[0] == 4) {
            return 0;
        }
        t->act[0] = 4;
        if (t->pad140[0] == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}
#endif
#endif

/* Moves it by its motion, turned and stretched as it is (the jumps go further). */
void func_005B81D0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B81D0(Thing *t) {
    f32 m[16];
    f32 s[16];
    f32 up;

    func_0018F7C0(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->act[0] == 2 && t->act[1] == 0) {
        up = t->unkC40;
        if (D_00306590.unk1A == 0x1C && D_00306590.unk1C == 0x21) {
            up *= 0.5f;
        }
        func_0018F830(1.0f, up, t->unkC40, s);
        func_00190D50(m, s, m);
    } else if (t->act[0] == 5 && (t->act[1] == 3 || t->act[1] == 5)) {
        func_0018F830(1.0f, 0.5f, 2.0f, s);
        func_00190D50(m, s, m);
    } else if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190D50(m, s, m);
    }
    t->unk54A &= ~8;
    func_001913A0(t->unkC0, &FIELD(t, f32, 0x4E4), m);
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    vec_add(t->pos, t->unkC0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B81D0(Thing *t) {
    u8 frame[0xA0];


    func_0018F7C0((f32 *)(frame + 0x60));
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)(frame + 0x60));
    if ((t->act[0] == 2) && (t->act[1] == 0)) {
        func_0018F830(1.0f, t->unkC40, t->unkC40, (f32 *)(frame + 0x20));
        func_00190D50((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20), (const f32 *)(frame + 0x60));
    } else if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], (f32 *)(frame + 0x20));
        func_00190D50((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20), (const f32 *)(frame + 0x60));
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

/* Its motion, unless it plays already. */
void func_005B8390(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_00578150(t, motion, start, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* ... when it starts. */
void func_005B83F0(Thing *t) {
    if (t->act[0] == 4) {
        func_00578150(t, 0xB, 50.0f, 0.0f);
    } else {
        func_00578150(t, 0, 0.0f, 0.0f);
        func_0055C4E0(t);
    }
}

/* Whether it notices anyone. */
u8 func_005B8450(Thing *t) {
    s32 near = (u8)func_00604000(t, 0xFA);
    s32 carrying = (u8)func_005B84A0(t);

    return near != 0 || carrying != 0;
}

/* Someone here who carries another (unkBA0 & 2): the nearest is its target, whatever else. */
u8 func_005B84A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
u8 func_005B84A0(Thing *t) {
    DrawObjFull *o = D_00476DD0;
    f32 near = 10000;
    f32 d;
    s8 who = -1;
    s8 i;

    for (i = 0; i < D_0023BE14; i++, o++) {
        if (o->active != 0 && (s8)o->visible != 0 && (u8)func_00634640(o, 0) == 0 && o->unk1E2 == t->scenario
            && (o->unkBA0 & 2)) {
            d = func_001916E0(t->pos, o->unk38);
            if (d < near) {
                near = d;
                who = i;
            }
        }
    }
    if (who < 0) {
        return 0;
    }
    t->target = &D_00476DD0[who];
    t->unkC25 = 0;
    t->unkC26 = who;
    t->unkBF8[who] = 0x1FFF;
    return 1;
}
#endif

/* It falls from `drop` above the floor, at first upwards by `up`: unkE, the frames it takes. */
void func_005B85F0(Thing *t, f32 drop, f32 up) {
    f32 g = D_0023BF7C;

    VEL(t)[1] = up;
    t->unkD0 = g;
    t->unkE = (up + func_00341860(up * up + 2.0f * g * drop)) / g;
}

/* The nearest place on its target that no other leech holds, on the side it is: 1 with one. */
s8 func_005B86A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s8 func_005B86A0(Thing *t) {
    DrawObjFull *who = t->target;
    HoldPlace *p;
    Thing *q;
    f32 at[3];
    f32 near = 10000;
    f32 d;
    s16 turn;
    u8 taken = 0;
    s8 best = -1;
    s8 last;
    s8 i;

    if (who == NULL || func_00579C60(t) == 0) {
        return 0;
    }
    for (q = D_0023BDF4; q != NULL; q = q->next) {
        if (q != t && q->active != 0 && q->visible != 0 && q->kind == 0x37 && q->act[0] == 2 && t->act[1] == 1
            && ON(q) - 1 == who->kind) {
            taken |= 1 << SPOT(q);
        }
    }
    turn = who->unk92 - t->rot[1];
    if (turn >= -0x4000 && turn <= 0x4000) {
        i = 3;
        last = who->unk188 != 0 ? 5 : 9;
    } else {
        i = 0;
        last = 2;
    }
    for (; i <= last; i++) {
        if (taken & (1 << i)) {
            continue;
        }
        p = &D_006D8040[i];
        *(Vec3 *)at = p->ofs;
        func_00191590(at, D_00239E18 * (f32)(u16)who->unk92 / 65536.0f);
        func_003404F0(at, at, BONES(who)[p->part] + 12);
        d = func_001916E0(t->pos, at);
        if (!(near <= d)) {
            near = d;
            best = i;
        }
    }
    if (best < 0) {
        return 0;
    }
    ON(t) = who->kind + 1;
    SPOT(t) = best;
    return 1;
}
#endif

typedef struct {
    s32 v[4];
} FourParts;
extern FourParts D_006D8180;    /* the other end of places 6 to 9 */

/* Puts it where it holds on (places 6 to 9: along that part of them). */
s8 func_005B8940(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s8 func_005B8940(Thing *t) {
    DrawObjFull *who = t->target;
    FourParts end = D_006D8180;
    HoldPlace *p;
    f32 at[3];
    f32 v[3];
    f32 mid[3];
    f32 **m;

    if (who == NULL || ON(t) == 0) {
        return 0;
    }
    F2_ONLY(t->rot[0] = 0;)
    p = &D_006D8040[SPOT(t)];
    m = BONES(who);
    if (SPOT(t) < 6) {
        func_003405D0(FIELD(who, f32, 0xBC), at, &p->ofs.x);
#ifdef VERSION_F2
        func_00191410(at, m[p->part]);
        func_003404F0(t->pos, at, m[p->part] + 12);
        if (SPOT(t) == 3 || SPOT(t) == 4) {         /* (on an arm: along it) */
            func_00340410(v, m[p->part] + 12, m[10] + 12);
            func_00191590(v, D_00239E18 * (f32)(-who->unk92 & 0xFFFF) / 65536.0f);
            if (v[1] != 0.0f && v[2] != 0.0f) {
                v[0] = 0.0f;
                func_00191750(v);
                t->rot[0] = 0x4000 - ((s16)(s32)(0.5f + 65536.0f * func_00191B50(v[1], v[2]) / D_00239E18) & 0xFFFF);
            }
        }
#else
        func_00191590(at, D_00239E18 * (f32)(u16)who->unk92 / 65536.0f);
        func_003404F0(t->pos, at, m[p->part] + 12);
#endif
    } else {
        func_001913A0(at, &p->ofs.x, m[p->part]);
        func_003404F0(mid, m[end.v[SPOT(t) - 6]] + 12, m[p->part] + 12);
        func_003405D0(0.5f, mid, mid);
        func_003404F0(t->pos, at, mid);
        func_00340410(v, m[p->part] + 12, m[end.v[SPOT(t) - 6]] + 12);
        func_00191590(v, D_00239E18 * (f32)(-who->unk92 & 0xFFFF) / 65536.0f);
        if (v[1] != 0.0f && v[2] != 0.0f) {
            v[0] = 0.0f;
            func_00191750(v);
            t->rot[0] = 0x4000 - ((s16)(s32)(0.5f + 65536.0f * func_00191B50(v[1], v[2]) / D_00239E18) & 0xFFFF);
        }
    }
    t->rot[1] = func_00579590(t, who->kind);
    return 1;
}
#endif

/* In rooms 0x1D and 0x21: on the water when there is some. */
void func_005B8BF0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005B8BF0(Thing *t) {
    f32 at[3];
    u8 kind;

    if (D_00306590.unk1A != 0x1C || (D_00306590.unk1C != 0x1D && D_00306590.unk1C != 0x21)) {
        return;
    }
    *(Vec3 *)at = *(Vec3 *)t->pos;
    at[1] += 200.0f;
    at[1] = func_005E5B40(at, &kind, 0x81) - 3.0f;
    if (kind == 0x81 && !(at[1] <= t->unk170)) {
        IN_WATER(t) = 1;
        t->unkBA5 = 1;
        t->unk170 = at[1];
        t->shadow = 0;
        if (t->pos[1] < at[1]) {
            t->pos[1] = at[1];
        }
        if (t->act[0] == 2 || t->act[0] == 5 || (t->act[0] == 4 && t->act[1] == 2)) {
            return;
        }
        t->pos[1] = at[1];
    } else {
        IN_WATER(t) = 0;
        at[1] = func_005E5B40(t->pos, &kind, 0xFF);
        if (kind != 0xFF && at[1] - t->pos[1] < 100.0f) {
            t->unk170 = at[1];
        }
        t->shadow = 1;
    }
}
#endif

/* In room 0x21 they are gone once camera set 6 looks. */
void func_005B8DA0(Thing *t) {
    if (t->visible != 0 && (t->act[0] != 5 || t->act[1] != 0xA) && D_00306590.unk1A == 0x1C
        && D_00306590.unk1C == 0x21 && D_003AEF55[0] == 6) {
        t->visible = 0;
        KEPT_AS(t, 0xB)
        func_005B7D60(t, 5, 0xA);
    }
}

/* A bag of blood comes before all else. */
void func_005B8E70(Thing *t) {
    u8 bag;

    if (t->act[1] < 7) {
        bag = func_00585620(t->pos, t->unkC44);
        if (bag != 0) {
            func_005B7D60(t, 1, 7);
            t->act[3] = bag;
        }
    }
}

/* Whether it can be moved to where another console has it (within 500). */
s32 func_005B8ED0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005B8ED0(Thing *t) {
    f32 d;

    if (t->pull.act[0] != 1 || t->pull.act[1] > 8) {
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005B8ED0(Thing *t) {
    f32 temp_f0;

    s32 var_v0;

    var_v0 = 0;
    if (t->pull.act[0] != 1) {
        return var_v0;
    }
    if (t->pull.act[1] >= 7) {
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

void func_005B8F90(Thing *t) {
    ACT(t, 1, GAME(9, 7))
}

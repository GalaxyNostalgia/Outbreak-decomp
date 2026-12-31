#include "common.h"
void func_00191410(f32 *v, const f32 *m);
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0x12 (D_006D7110): a small one that is dropped into the room, wanders about, leaps at whoever
   it goes for and hangs on to them (up to ten to a person, D_006DAC10's places) until it is shaken off. */

typedef struct {
    s16 v[4];
} Rot4;

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    u8 knock[2][0x14];  /* 0x00: pushes (func_00577870) */
    f32 vel[3];         /* 0x28: its leap's */
    u8 who;             /* 0x34: the player it hangs on + 1 (0: nobody) */
    u8 where;           /* 0x35: at which place */
} LeapWork;
#define WORK(t) ((LeapWork *)&(t)->padCD0[8])

/* A place on a person: by bone, from it. */
typedef struct {
    s32 bone;
    f32 at[3];
} HangPlace;
extern HangPlace D_006DAC10[10];

extern EnemySet D_0071A030[];
extern u8 D_00386310[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239E14;          /* 0.001 */
extern f32 D_00239DFC;
extern f32 D_00239D7C;
extern void *D_0023AC38[];
extern void *D_0023AC3C[];
extern Vec4f *D_0023AC40[];
extern u8 D_0023AB30[8];
extern u8 D_006DAD40[];
extern void (*D_006DACB0[])(Thing *t);  /* its states, by action */
extern void (*D_006DACD0[])(Thing *t);  /* 1: about, by step */
extern void (*D_006DACF8[])(Thing *t);  /* 2: attacking */
extern void (*D_006DAD08[])(Thing *t);  /* 3: hit */
extern void (*D_006DAD20[])(Thing *t);  /* 4: down */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern Vec3 D_006DAD50, D_006DAD60, D_006DAD70, D_006DAD80, D_006DAD90, D_006DADA0, D_006DADB0, D_006DADC0, D_006DADD0,
    D_006DADE0, D_006DADF0;
extern DrawObjFull *D_0023BDF4;     /* the things */

void *memset(void *p, s32 c, u32 n);
u16 func_001ADEF0(s32 n);
void func_0018F7C0(f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 a);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
f32 func_00191B50(f32 y, f32 x);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s8 n);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
void func_005A9960(Thing *t, u8 part, s32 a);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
u8 *func_00605D80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, u8 *a, s16 n);
void *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00621770(void *p, f32 r, f32 g, f32 b);
void func_00622140();
void func_0062CA30(Thing *t);
u8 func_00630FC0(DrawObjFull *o);
void *func_00631920(u8 a, u8 b);
void func_006352F0(u8 *a);

s32 func_005780F0(Thing *t);
f32 func_00578820(Thing *t);
s16 func_00579590(Thing *t, s8 who);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
s32 func_00636E80(DrawObjFull *o);
void func_005AE7A0(Thing *t);
void func_005DD260(Thing *t);
void func_005DD320(Thing *t);
void func_005DD4B0(Thing *t);
void func_005DD530(Thing *t);
void func_005DD5C0(Thing *t, u8 act, u8 step);
void func_005DD730(Thing *t);
u8 func_005DD8A0(Thing *t);
void func_005DDA70(Thing *t, s32 motion);
void func_005DDB10(Thing *t, s32 to, s32 turn);
f32 func_005DDC20(Thing *t, f32 h, f32 v);
void func_005DDCD0(Thing *t, f32 h, f32 v);
s32 func_005DDD80(Thing *t);
void func_005DDFB0(Thing *t);

#define HURT(t)     (t)->parts[0x21]        /* & 1: it can be hit */
/* v turned the way t faces. */
#define FACING(t, v) func_00191590((f32 *)&(v), D_00239E18 * ((t)->rot[1] & 0xFFFF) / 65536.0f)
#define ADD_TO(a, b) func_003404F0(a, a, (f32 *)(b))
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)

/* It falls: gravity, by its leap. */
#define FALL(t)                                 \
    WORK(t)->vel[1] -= (t)->unkD0;              \
    ADD_TO((t)->pos, WORK(t)->vel)

/* Down from height h over the floor, its motion as long as that takes. */
#define DROP(t)                                             \
    h = (t)->pos[1] - (25.0f + (t)->unk170);                \
    (t)->unkC40 = h;                                        \
    if (h <= D_00239E14) {                                  \
        (t)->unkC40 = D_00239E14;                           \
    }                                                       \
    func_005DDCD0(t, (t)->unkC40, 10.0f);                   \
    if ((t)->unkE > 0) {                                    \
        (t)->unkC40 = (t)->layers[0].unk4 / (f32)(t)->unkE; \
    } else {                                                \
        (t)->unkC40 = 1.0f;                                 \
    }

/* Alive (again), at its full size. */
#define COMES_IN(t)                                                          \
    (t)->visible = 1;                                                        \
    (t)->scale[0] = (t)->scale[1] = (t)->scale[2] = func_00578820(t);        \
    (t)->hp = (t)->maxHp;                                                    \
    (t)->unkC2E = 0;                                                         \
    D_0071A030[(t)->set].unk45 = 0;                                          \
    (t)->unkC2B = 1;                                                         \
    D_0071A030[(t)->set].unk2A = 1;                                          \
    func_00576690(t, 0x32)

#define STAND_UP(t)                             \
    if ((t)->act[2] == 0) {                     \
        (t)->visible = 1;                       \
        (t)->scale[1] = func_00578820(t);       \
    }

/* Whether the message in its parts names someone. */
s32 func_005780F0(Thing *t) {
    void *o;

    if (t->parts[0x22] != 0) {
        if (t->parts[0x26] != 0xFF) {
            o = func_00631920(t->parts[0x25], t->parts[0x26]);
        } else {
            o = func_00631920(t->parts[0x23], t->parts[0x24]);
        }
        if (o != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Its kind's size. */
f32 func_00578820(Thing *t) {
    return D_00357500[t->kind].defs[t->def].scale;
}

/* From each player to each thing (relations.c). */
typedef struct {
    u16 dir;
    u8 unk2[6];
} DirTo;
extern struct {
    DirTo to[0x32];
} D_00385494[4];

/* The heading from t to player who. */
#ifdef NON_MATCHING   /* registers or branch layout */
s16 func_00579590(Thing *t, s8 who) {
    if (t == NULL) {
        return 0;
    }
    return (D_00385494[who & 3].to[t->index].dir + 0x8000) & 0xFFFF;
}
#endif

/* Whether t can go for o: near (r, a wide) and not away, lying or in something else's hold. */
#ifdef NON_MATCHING   /* registers or branch layout */
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n) {
    if (t == NULL || o == NULL) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x2000000, 0x8000)) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x178, 0x1C8)) {
        t->unkBF8[o->kind] = 0;
        return 0;
    }
    switch (o->unk54F) {
    case 0x90:
    case 0xA0:
    case 0xB0:
    case 0xD:
        return 0;
    case 0x2B:
        return 0;
    default:
        break;
    }
    return (s8)func_00603640(t, o, a, r, n) != 0;
}
#endif

/* Whether o is out of reach: away, or on a ladder, in a hole and the like. */
#ifndef VERSION_F2
s32 func_00636E80(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & GAME(0x178, 0x1C8)) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 0x8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00636E80(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & 0x1C8) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
    case 7:
    case 0x44:
    case 0x46:
        return 1;
    default:
        return 0;
    }
}
#endif

/* What is left of it on the floor. */
void func_005AE7A0(Thing *t) {
    Vec3 v;
    f32 m[16];
    u8 *p;

    v = *(Vec3 *)t->pos;
    v.y += 5.0f;
    func_0018F7C0(m);
    func_00340310(0x4000, t->rot[1], 0, m);
    p = func_00620DB0(m, &v.x, 0xFF, 0x74, 0, 0x1A193, func_00622140);
    if (p != NULL) {
        p[4] = 0;
        FIELD(p, Thing *, 0x24) = t;
        func_00621770(p, D_00239D7C, 0.0f, 0.0f);
    }
    p = func_00620DA0(NULL, &v.x, 0, 0x72, 0, 0x1A193);
    if (p != NULL) {
        p[4] = 1;
        func_00621770(p, D_00239D7C, 0.0f, 0.0f);
    }
    p = func_00620DA0(NULL, &v.x, 0, 0x73, 0, 0x1A193);
    if (p != NULL) {
        p[4] = 2;
        func_00621770(p, D_00239D7C, 0.0f, 0.0f);
    }
}

/* Each frame. */
#ifndef VERSION_F2
void func_005DAAE0(Thing *t) {
    u8 r;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x100;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && (r = func_005DD8A0(t)) != 0) {
        if (r == 1) {
            func_005DD730(t);
        }
        func_00576690(t, 2);
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC29 = t->unkBA3;
    D_006DACB0[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_00577870(t, D_006DAD40, WORK(t));
    func_00576690(t, t->unkC36);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005E48F0(u8 *arg0);

void func_005DAAE0(Thing *t) {
    s32 temp_v1;
    s32 var_v0;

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
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0) {
        temp_v1 = func_005DD8A0(t) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_005DD730(t);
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
    ((s16 (*)(Thing *)) D_006DACB0[t->act[0]])(t);
    F2_func_005E48F0((u8 *)t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_00577870(t, D_006DAD40, &t->padCD0[8]);
    func_00576690(t, (s32) t->unkC36);
}
#endif

/* Action 0: starts: about already, or waiting to be dropped (5). */
void func_005DAC40(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC38[0];
    t->unk1D8 = D_0023AC3C[0];
    t->unkC70 = *D_0023AC40[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 3;
    t->unk552 = 0xB;
    WORK(t)->knock[0][0x10] = 0;
    WORK(t)->knock[1][0x10] = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    WORK(t)->who = 0;
    WORK(t)->where = 0;
    D_00386310[t->set] = 0xFF;
    t->scale[0] = t->scale[1] = t->scale[2] = func_00578820(t);
    t->unkC27 = 0;
    if (t->unkC2B != 0) {
        t->act[0] = 1;
        t->act[1] = 1;
        t->unkC2B = 1;
    } else {
        t->act[0] = 5;
        t->act[1] = 0;
        t->unkC2B = 0;
        t->visible = 0;
    }
    func_00578150(t, 0, 0.0f, 0.0f);
    t->act[2] = 0;
    t->act[3] = 0;
    func_006050D0(t);
    func_005DD730(t);
    t->unkC36 = 1;
}

/* Action 1: about. */
void func_005DAE10(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0xB);
    if (t->act[1] >= 4 && t->act[1] < 8) {
        func_00604000(t, 0xFA);
    }
    STAND_UP(t)
    D_006DACD0[t->act[1]](t);
}

/* Dropped in. */
void func_005DAEA0(Thing *t) {
    Vec3 v = D_006DAD50;
    f32 h;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 6);
        FACING(t, v);
        WORK(t)->vel[0] = v.x;
        WORK(t)->vel[2] = v.z;
        DROP(t);
        COMES_IN(t);
        break;
    case 1:
        FALL(t);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            func_005DDA70(t, 7);
        } else {
            func_0055C030(t, t->unkC40);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 1, 1);
        }
        break;
    }
}

/* Stands, until its time is up or it notices someone. */
void func_005DB110(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                func_005DD260(t);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005DD320(t);
        }
        break;
    }
}

/* The same, sitting up after. */
void func_005DB1E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 1);
        func_0055C4E0(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                t->act[2]++;
                func_005DDA70(t, 2);
            }
        } else if (func_00604000(t, 0xFA) != 0) {
            func_005DD320(t);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            func_005DD260(t);
        }
        break;
    }
}

/* Wanders. */
void func_005DB2F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 3);
        func_0055C4E0(t);
        if (t->unkBE8[1] != 3) {
            t->unk9A = 0;
            t->unk10 = 60 / D_0023BF7C;
            t->unkC37 = func_001ADEF0(1) & 1;
        }
        t->act[3] = (func_001ADEF0(1) & 0x1F) - 0xF;
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005DD260(t);
        } else {
            func_005DDB10(t, t->act[3], 0x2AAB);
            if (func_00604000(t, 0xFA) != 0) {
                func_005DD320(t);
            }
        }
        func_0055C030(t, D_00239DFC);
        break;
    }
}

/* Waits, having noticed someone. */
void func_005DB410(Thing *t) {
    Vec3 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0);
        func_0055C4E0(t);
        if (t->unkBE8[0] == 4 && t->unkBE8[1] == 1) {
            v = D_006DAD60;
            FACING(t, v);
            ADD_TO(t->pos, &v);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005DD320(t);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* Straight to its target. */
void func_005DB530(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 3);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005DD320(t);
        } else if (t->unkBD4 < 150.0f) {
            func_005DD320(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unkBDA);
        }
        func_0055C030(t, D_00239DFC);
        break;
    }
}

/* To its target in curves. */
void func_005DB610(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 4);
        func_0055C4E0(t);
        if (t->unkBE8[1] != 6) {
            t->unk9A = 0;
            t->unk10 = 60 / D_0023BF7C;
            t->unkC37 = t->act[3];
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            func_005DD320(t);
        } else if (t->unkBD4 < 150.0f) {
            func_005DD320(t);
        } else {
            func_005DDB10(t, t->unkBD8, 0x638E);
        }
        func_0055C030(t, D_00239DFC);
        break;
    }
}

/* Turns to its target. */
void func_005DB710(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 3);
        func_0055C4E0(t);
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            func_005DD320(t);
        } else {
            t->rot[1] += func_006034E0(t->unkBD8, t->unkBDA);
        }
        func_0055C030(t, D_00239DFC);
        break;
    }
}

/* (Online) moved to where the others have it. */
void func_005DB7E0(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 20;
        t->pull.step[0] /= (f32)t->pull.time;
        t->pull.step[1] /= (f32)t->pull.time;
        t->pull.step[2] /= (f32)t->pull.time;
        t->pull.turn /= t->pull.time;
        if (t->pull.walk != 0) {
            func_005DDA70(t, 4);
            func_0055C4E0(t);
        } else {
            func_005DDA70(t, 3);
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

/* Action 2: attacking. */
void func_005DB980(Thing *t) {
    STAND_UP(t)
    D_006DACF8[t->act[1]](t);
}

/* Leaps (act[3]: how far) and catches hold of its target if it touches them. */
void func_005DB9E0(Thing *t) {
    Vec3 dist = D_006DAD70;
    Vec3 height = D_006DAD80;
    Vec3 v = { 0 };
    Vec3 back = D_006DAD90;
    f32 n;
    f32 floor;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 5);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->unkBA5 = 1;
        t->unk12 = 0;
        n = func_005DDC20(t, (&height.x)[t->act[3]], 7.0f);
        v.z = (&dist.x)[t->act[3]] / n;
        FACING(t, v);
        WORK(t)->vel[0] = v.x;
        WORK(t)->vel[2] = v.z;
        t->unkC40 = 28.0f / (f32)D_0023BF7C / n;
        func_005DDA70(t, 6);
        FACING(t, back);
        ADD_TO(t->pos, &back);
        break;
    case 3:
        t->unkBA5 = 1;
        ADD_TO(t->pos, WORK(t)->vel);
        WORK(t)->vel[1] -= t->unkD0;
        floor = t->unk170;
        if (ENDED(t, t->unkC40)) {
            t->act[2]++;
            break;
        }
        if (t->layers[0].unk0 < 14.0f) {
            break;
        }
        if (t->unk12 == 0) {
            t->unk12 = 1;
            HURT(t) &= ~1;
            func_005A9960(t, 0x15, 1);
            break;
        }
        if ((s8)func_005780F0(t) != 0 && (s8)func_005DDD80(t) != 0) {
            HURT(t) |= 1;
            func_005DD5C0(t, 2, 1);
            break;
        }
        if (25.0f + floor < t->pos[1]) {
            break;
        }
        t->act[2]++;
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->unk170;
        HURT(t) |= 1;
        func_005DDA70(t, 7);
        break;
    case 5:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 1, 4);
        }
        break;
    }
}

/* Hangs on to its target, hurting them, until it's shaken off. */
void func_005DBDE0(Thing *t) {
    Vec3 fall = D_006DADA0;
    Vec3 v = D_006DADB0;
    DrawObjFull *o = t->target;
    f32 h;

    if (o == NULL) {
        return;
    }
    if (t->act[2] < 2) {
        t->unk54A |= 1;
    }
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 8);
        func_0055C4E0(t);
        t->unkE = 10;
        t->unkC = 25;
        WORK(t)->who = (t->act[3] >> 4) & 0xF;
        WORK(t)->where = t->act[3] & 0xF;
        func_005DDFB0(t);
        break;
    case 1:
        if ((u8)func_00636E80(o) != 0) {
            t->act[2]++;
        } else if (o->act[0] == 3 && o->act[1] == 0x41) {
            t->hp = 0;
            func_005DD5C0(t, 3, 2);
            t->act[2] = 10;
            t->unk11C = o;
        } else if (o->unk54F == 0xA0 || (o->unk54F == 0x90 && FIELD(o, u8, 0x140) == 2)) {
            t->act[2]++;
        } else if (t->unkC < 0) {
            t->act[2]++;
        } else if (func_0055C030(t, 1.0f) == 2) {
            if (--t->unkE < 0) {
                t->act[2]++;
            } else if (t->unkE % 5 == 0) {
                HURT(t) &= ~1;
                func_005A9960(t, 0x14, 1);
            }
        }
        t->unkC -= func_00630FC0(o);
        func_005DDFB0(t);
        break;
    case 2:
        t->act[2]++;
        t->rot[1] += -0x8000;
        t->rot[0] = 0;
        func_005DDA70(t, 6);
        FACING(t, v);
        t->pos[0] -= v.x;
        t->pos[2] -= v.z;
        HURT(t) |= 1;
        FACING(t, fall);
        WORK(t)->vel[0] = fall.x;
        WORK(t)->vel[2] = fall.z;
        WORK(t)->who = 0;
        WORK(t)->where = 0;
        DROP(t);
        break;
    case 3:
        FALL(t);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            func_005DDA70(t, 7);
        } else {
            func_0055C030(t, t->unkC40);
        }
        break;
    case 4:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_005DD5C0(t, 1, 4);
            } else {
                func_005DD5C0(t, 4, 6);
            }
        }
        break;
    }
}

/* Dropped onto its target. */
void func_005DC2A0(Thing *t) {
    Vec3 v = D_006DADC0;
    f32 h;

    if (t->target == NULL) {
        return;
    }
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        HURT(t) &= ~1;
        func_005DDA70(t, 6);
        func_005A9960(t, 0x15, 1);
        FACING(t, v);
        WORK(t)->vel[0] = v.x;
        WORK(t)->vel[2] = v.z;
        DROP(t);
        COMES_IN(t);
        break;
    case 1:
        FALL(t);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            HURT(t) |= 1;
            func_005DDA70(t, 7);
        } else {
            if ((s8)func_005780F0(t) != 0 && (s8)func_005DDD80(t) != 0) {
                func_005DD5C0(t, 2, 1);
            }
            func_0055C030(t, t->unkC40);
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 1, 4);
        }
        break;
    }
}

/* Action 3: hit. */
void func_005DC580(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    STAND_UP(t)
    D_006DAD08[t->act[1]](t);
}

void func_005DC600(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, t->act[3] + 9);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD4B0(t);
        }
        break;
    }
}

/* Thrown over, facing who did it. */
void func_005DC680(Thing *t) {
    DrawObjFull *o = t->unk11C;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0xC);
        if (o != NULL) {
            t->rot[1] = func_00579590(t, o->kind);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_005DD5C0(t, 4, 0);
            } else {
                func_005DD5C0(t, 4, 3);
            }
        }
        break;
    }
}

/* Knocked out of the air (10: off the one it hung on, dead). */
void func_005DC750(Thing *t);
#ifdef NON_MATCHING   /* registers or branch layout */
void func_005DC750(Thing *t) {
    DrawObjFull *o = t->unk11C;
    Vec3 v;
    f32 d[4];
    f32 len;
    f32 h;

    switch (t->act[2]) {
    case 10:
        t->hp = 0;
        t->act[2] = 0;
        /* fall through */
    case 0:
        t->act[2]++;
        t->unkBA5 = 1;
        if (o != NULL) {
            t->rot[1] = func_00579590(t, o->kind);
            func_00340410(d, t->pos, o->unk38);
            len = func_00191690(d);
            if (len > 0.0f) {
                func_003405D0(10.0f / len, WORK(t)->vel, d);
            } else {
                WORK(t)->vel[2] = 0.0f;
                WORK(t)->vel[1] = 0.0f;
                WORK(t)->vel[0] = 0.0f;
            }
        } else {
            v = D_006DADD0;
            FACING(t, v);
            *(Vec3 *)WORK(t)->vel = v;
        }
        h = t->pos[1] - t->unk170;
        t->unkC40 = h;
        if (h <= D_00239E14) {
            t->unkC40 = D_00239E14;
        }
        func_005DDCD0(t, t->unkC40, 0.0f);
        if (t->unkE > 0) {
            t->unkC40 = 20.0f / (f32)D_0023BF7C / (f32)t->unkE;
        } else {
            t->unkC40 = 1.0f;
        }
        func_005DDA70(t, 0xD);
        break;
    case 1:
        t->unkBA5 = 1;
        FALL(t);
        if (--t->unkE < 0) {
            t->act[2]++;
            t->pos[1] = t->unk170;
        }
        func_0055C030(t, t->unkC40);
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            if (t->hp > 0) {
                func_005DD5C0(t, 4, 0);
            } else {
                func_005DD5C0(t, 4, 3);
            }
        }
        break;
    }
}
#endif

/* Action 4: down. */
void func_005DCA20(Thing *t) {
    STAND_UP(t)
    D_006DAD20[t->act[1]](t);
}

/* On its back. */
void func_005DCA80(Thing *t) {
    Vec3 a;
    Vec3 b;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0xE);
        func_0055C4E0(t);
        if (t->unkBE8[0] == 3 && t->unkBE8[1] == 1) {
            a = D_006DADE0;
            FACING(t, a);
            ADD_TO(t->pos, &a);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        } else if (t->unkBE8[0] == 3 && t->unkBE8[1] == 2) {
            b = D_006DADF0;
            FACING(t, b);
            ADD_TO(t->pos, &b);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD530(t);
        }
        break;
    }
}

/* Gets up from there, the other way round. */
void func_005DCC30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0xF);
        t->rot[1] += -0x8000;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 1, 4);
        }
        break;
    }
}

/* Dies there. */
void func_005DCD00(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0x10);
        func_005AE7A0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 4, 3);
        }
        break;
    }
}

/* Melts away over a second. */
void func_005DCDA0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->unkE = t->unk12 = 60 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_005DD5C0(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
}

/* On its feet, stunned. */
void func_005DCE70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0x11);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD530(t);
        }
        break;
    }
}

void func_005DCEF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0x12);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD320(t);
        }
        break;
    }
}

/* Dies there. */
void func_005DCFB0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005DDA70(t, 0x13);
        func_005AE7A0(t);
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_005DD5C0(t, 4, 7);
        }
        break;
    }
}

void func_005DD050(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = t->unk12 = 60 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE <= 0) {
            func_005DD5C0(t, 5, 0);
        } else {
            t->scale[1] = (f32)t->unkE / (f32)t->unk12;
        }
        break;
    }
}

/* Action 5: gone, until something drops it in (unkC2B): onto someone it notices, or beside them. */
#ifndef VERSION_F2
void func_005DD110(Thing *t) {
    DrawObjFull *o = t->target;

    if (o == NULL) {
        return;
    }
    t->unkBA5 = 1;
    t->unkC82 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    switch (t->act[1]) {
    case 0:
        t->act[1]++;
        t->visible = 0;
        t->hp = 0;
        func_006050D0(t);
        t->unkC2B = 0;
        D_0071A030[t->set].unk2A = 0;
        func_00576690(t, 0x32);
        break;
    case 1:
        if (t->unkC2B != 0) {
            t->act[1]++;
        }
        break;
    case 2:
        if (--t->unkE < 0) {
            if (func_00604000(t, 0xFA) != 0 && o != NULL && !(o->unkBA0 & GAME(0x2000000, 0x8000))) {
                func_005DD5C0(t, 2, 2);
            } else {
                func_005DD5C0(t, 1, 0);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05A[];

void func_005DD110(Thing *t) {
    u8 temp_a1;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unkBA5 = 1;
        t->unkC82 = 1;
        t->unk32 = 0xFF;
        t->unkC94 |= 0x301;
        temp_a1 = t->act[1];
        switch (temp_a1) {
        case 0:
            t->act[1] = temp_a1 + 1;
            t->visible = 0;
            t->hp = 0;
            func_006050D0(t);
            t->unkC2B = 0;
            FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 0;
            func_00576690(t, 0x32);
            return;
        case 1:
            if (t->unkC2B != 0) {
                t->act[1] = temp_a1 + 1;
                t->hp = t->maxHp;
                func_00576690(t, 8);
                return;
            }
            break;
        case 2:
            t->unkE--;
            if (t->unkE < 0) {
                if (func_00604000(t, 0xFA) != 0) {
                    if ((temp_s0 != NULL) && !(FIELD(temp_s0, s32, 0xBB8) & 0x8DC8)) {
                        func_005DD5C0(t, 2, 2);
                        return;
                    }
                    goto block_14;
                }
block_14:
                func_005DD5C0(t, 1, 0);
            }
            break;
        }
    }
}
#endif

typedef struct {
    s8 v[4];
} Steps4;
extern Steps4 D_0023AB38;

/* On with something else at random. */
void func_005DD260(Thing *t) {
    Steps4 next = D_0023AB38;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->act[1] == 2) {
        if (func_001ADEF0(1) & 1) {
            t->unkBA0 = 1;
        } else {
            t->unkBA0 = 3;
        }
    } else {
        t->unkBA0 = next.v[func_001ADEF0(1) & 3];
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005DD730(t);
    t->unkC36 = 1;
}

/* At its target: leaps when near (4), goes to them from afar (1), else turns or waits. */
void func_005DD320(Thing *t) {
    DrawObjFull *o = t->target;
    s8 how = 0;
    s32 r;

    if (o == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 0xFA) {
        func_005DD260(t);
        return;
    }
    if (func_005765B0(t, o, 0x3FFC, 300.0f, 0xB) != 0) {
        how = 4;
    } else if (t->unkBD4 > 300.0f) {
        how = 1;
    }
    switch (how) {
    case 1:
        r = func_001ADEF0(1);
        t->act[0] = 1;
        if ((s16)(r & 0xF) < 2) {
            t->act[1] = 5;
        } else {
            t->act[1] = 6;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 4:
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    default:
        t->act[0] = 1;
        if (t->unkBD8 < -0x800 || t->unkBD8 > 0x800) {
            t->act[1] = 7;
        } else {
            t->act[1] = 4;
        }
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
    func_005DD730(t);
    t->unkC36 = 1;
}

/* After a hit: down when that was enough. */
void func_005DD4B0(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->hp > 0) {
            func_005DD5C0(t, 4, 4);
        } else {
            func_005DD5C0(t, 4, 7);
        }
    } else {
        func_005DD320(t);
    }
}

/* From lying (0) or stunned (4): up again, or dead. */
void func_005DD530(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            func_005DD5C0(t, 4, 2);
        } else if (t->act[1] == 4) {
            func_005DD5C0(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            func_005DD5C0(t, 4, 1);
        } else if (t->act[1] == 4) {
            func_005DD5C0(t, 4, 5);
        }
    }
}

void func_005DD5C0(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005DD730(t);
    t->unkC36 = 1;
}

/* The action's variant (act[3]). */
void func_005DD610(Thing *t);
#ifdef NON_MATCHING   /* registers or branch layout */
void func_005DD610(Thing *t) {
    if (t->act[0] == 1) {
        if (t->act[1] == 6) {
            t->act[3] = func_001ADEF0(1) & 1;
        }
    } else if (t->act[0] == 2) {
        if (t->act[1] == 0) {
            if (t->unkBD4 < 100.0f) {
                t->act[3] = 0;
            } else if (t->unkBD4 < 200.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 2;
            }
        } else if (t->act[1] == 1) {
            t->act[3] = ((WORK(t)->who & 0xF) << 4) | (WORK(t)->where & 0xF);
        }
    } else if (t->act[0] == 4) {
        if (t->act[1] == 3 || t->act[1] == 7) {
            t->act[3] = func_001ADEF0(1) & 7;
        }
    }
}
#endif

/* ... and how long it takes. */
void func_005DD730(Thing *t) {
    t->unkC = t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 2:
            t->unkE = func_00603480();
            break;
        case 3:
        case 5:
        case 6:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 180 + 120) / D_0023BF7C;
            break;
        case 4:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 30 + 30) / D_0023BF7C;
            break;
        case 7:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 60 + 60) / D_0023BF7C;
            break;
        }
        break;
    case 3:
        if (t->act[1] == 0) {
            t->unkE = (func_001ADEF0(1) & 0xFFFF) % 3;
        }
        break;
    }
    func_005DD610(t);
}

/* It was hit: 1 it goes on with another action, 2 only pushed, 0 neither. */
#ifdef NON_MATCHING   /* registers or branch layout */
u8 func_005DD8A0(Thing *t) {
    u8 *o = func_00605D80(t);
    s8 r;

    t->unk11C = (DrawObjFull *)o;
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x1E);
    func_001B79B0(t, 6, 0);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(o);
    }
    r = func_0060F0C0(t, o, 1000);
    if (r == 1) {
        D_0071A030[t->set].unk45 = 1;
    } else if (r == 2) {
        D_0071A030[t->set].unk45 = 2;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    switch (t->act[0]) {
    case 2:
        HURT(t) |= 1;
        if (t->act[1] == 1 && t->act[2] < 3) {
            t->unkC = 0;
            return 0;
        }
        t->act[0] = 3;
        t->act[1] = 2;
        break;
    case 3:
        func_005777B0(D_0023AB30, WORK(t));
        return 2;
    case 4:
        return 0;
    default:
        if (FIELD(t, u8, 0x140) == 0) {
            if (t->hp <= 0) {
                t->act[0] = 4;
                t->act[1] = 6;
            } else {
                t->act[0] = 3;
                t->act[1] = 0;
            }
        } else {
            t->act[0] = 3;
            t->act[1] = 1;
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* Starts motion, blended from the ones it can be. */
void func_005DDA70(Thing *t, s32 motion) {
    f32 blend = 0.0f;

    if (t->unk520 != motion) {
        if (t->act[0] == 1) {
            if (t->unk520 != 7 && t->unk520 != 0xC && t->unk520 != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (t->unk520 == 8) {
                blend = 10.0f;
            }
        }
        func_00578150(t, motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}

/* Turns toward to (relative), swinging from side to side by turn a second or so. */
#ifdef NON_MATCHING   /* registers or branch layout */
void func_005DDB10(Thing *t, s32 to, s32 turn) {
    s16 step = (s16)turn / 120 * D_0023BF7C - 1;
    s16 swing;
    s16 want;

    if (--t->unk10 < 0) {
        t->unkC37 ^= 1;
        t->unk10 = 120 / D_0023BF7C;
    }
    want = (s16)to + t->rot[1];
    if (t->unkC37 & 1) {
        swing = step;
    } else {
        swing = -step;
    }
    t->unk9A += swing;
    t->rot[1] += func_006034E0((s16)(want + t->unk9A - t->rot[1]), step);
}
#endif

/* Its leap to height h from upward speed v: vel[1] and unkD0 so that it is over after a whole number of frames
   (that many). */
f32 func_005DDC20(Thing *t, f32 h, f32 v) {
    f32 g = D_0023BF7C;
    f32 n = (s32)((-v + func_00341860(v * v + 2.0f * g * h)) / g);

    t->unkD0 = g;
    WORK(t)->vel[1] = n * g;
    return 2.0f * n;
}

/* Its fall by h with upward speed v: how long it takes (unkE). */
void func_005DDCD0(Thing *t, f32 h, f32 v) {
    f32 g = D_0023BF7C;

    WORK(t)->vel[1] = v;
    t->unkD0 = g;
    t->unkE = (v + func_00341860(v * v + 2.0f * g * h)) / g;
}

#define BONE(o, n)      ((f32 **)((u8 *)(o)->model + 0x820))[n]
#define BONE_POS(o, n)  (BONE(o, n) + 12)

/* Takes the nearest free place on its target; 1 if there is one. */
#ifdef NON_MATCHING   /* registers or branch layout */
#ifndef VERSION_F2
s32 func_005DDD80(Thing *t) {
    DrawObjFull *o = t->target;
    Thing *p;
    f32 v[4];
    f32 best = 10000;
    f32 d;
    s32 taken = 0;
    s8 at = -1;
    s32 r = 0;
    s16 a;
    s32 i;
    s32 last;

    if (o == NULL) {
        return 0;
    }
    for (p = (Thing *)D_0023BDF4; p != NULL; p = p->next) {
        if (p != t && p->active != 0 && p->visible != 0 && p->kind == 0x1E && WORK(p)->who - 1 == o->kind) {
            taken |= 1 << WORK(p)->where;
        }
    }
    a = o->unk92 - t->rot[1];
    if (a >= -0x4000 && a <= 0x4000) {
        i = 3;
        last = 9;
    } else {
        i = 0;
        last = 2;
    }
    for (; i <= last; i++) {
        if (!((u8)taken & (1 << i))) {
            *(Vec3 *)v = *(Vec3 *)D_006DAC10[i].at;
            func_00191590(v, D_00239E18 * (o->unk92 & 0xFFFF) / 65536.0f);
            ADD_TO(v, BONE_POS(o, D_006DAC10[i].bone));
            d = func_001916E0(t->pos, v);
            if (d < best) {
                best = d;
                at = i;
            }
        }
    }
    if (at >= 0) {
        r = 1;
        WORK(t)->who = o->kind + 1;
        WORK(t)->where = at;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00579C60(Thing *t);

s32 func_005DDD80(Thing *t) {
    u8 frame[0xB0];
    DrawObjFull *var_a2;
    f32 temp_f0;
    f32 var_f20;
    s32 var_s3;
    s32 var_s6;
    s64 temp_v1;
    s64 var_s0;
    s64 var_s1;
    u8 *temp_s3;

    u8 *temp_s4;

    var_s3 = 0;
    var_s0 = -1;
    temp_s4 = t->target;
    var_f20 = (f32)0x2710;
    if (temp_s4 == NULL) {
        return 0;
    }
    if (FIELD(temp_s4, u8, 2) != 0) {
        return 0;
    }
    if (((s8)(func_00579C60(t))) == 0) {
        return 0;
    }
    if (func_00636E80((DrawObjFull *) temp_s4) & 0xFF) {
        return 0;
    }
    var_a2 = D_0023BDF4;
    while (var_a2 != NULL) {
        if ((var_a2 != (void *)t) && (var_a2->active != 0) && (var_a2->visible != 0) && (var_a2->kind == 0x1E) && ((var_a2->unkD10[0x10] - 1) == FIELD(temp_s4, u8, 3))) {
            var_s3 = (var_s3 | ((1 << var_a2->unkD10[0x11]) & 0xFF)) & 0xFF;
        }
        var_a2 = var_a2->next;
    }
    temp_v1 = (s16)((FIELD(temp_s4, s16, 0x92) - t->rot[1]));
    var_s1 = 0;
    if (temp_v1 >= -0x4000) {
        var_s6 = 2;
        if (temp_v1 < 0x4001) {
            var_s1 = 3;
            var_s6 = 9;
        }
    } else {
        var_s6 = 2;
    }
    while (var_s6 >= var_s1) {
        if (!(var_s3 & 0xFF & (1 << var_s1))) {
            temp_s3 = (u8 *)D_006DAC10 + (var_s1 * 0x10);
            FIELD((frame + 0xA0), f32, 0) = FIELD(temp_s3, f32, 4);
            FIELD((frame + 0xA0), f32, 4) = (f32)FIELD(temp_s3, f32, 8);
            FIELD((frame + 0xA0), f32, 8) = (f32)FIELD(temp_s3, f32, 0xC);
            func_00191590((f32 *)(frame + 0xA0), (D_00239E18 * (f32)(u16)FIELD(temp_s4, s16, 0x92)) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)(FIELD((FIELD(temp_s4, s32, 0x34) + (FIELD(temp_s3, s32, 0) * 4)), s32, 0x820) + 0x30));
            temp_f0 = func_001916E0(t->pos, (const f32 *)(frame + 0xA0));
            if (!(var_f20 <= temp_f0)) {
                var_f20 = temp_f0;
                var_s0 = (s8)(var_s1);
            }
        }
        var_s1 += 1;
    }
    if (((s8)(var_s0)) >= 0) {
        t->pushB.unk2[0] = FIELD(temp_s4, u8, 3) + 1;
        t->pushB.unk2[1] = (u8)var_s0;
        return 1;
    }
    return 0;
}
#endif
#endif

typedef struct {
    s32 v[4];
} Bones4;
extern Bones4 D_006DAE00;       /* the other bone of places 6 to 9 */

/* Goes with the place it hangs at: at a bone (0-5), or along a limb. */
#ifdef NON_MATCHING   /* registers or branch layout */
void func_005DDFB0(Thing *t) {
    DrawObjFull *o = t->target;
    Bones4 other = D_006DAE00;
    HangPlace *h;
    f32 v[4];
    f32 mid[4];
    Vec3 d;

    if (o == NULL || WORK(t)->who == 0) {
        return;
    }
    F2_ONLY(t->rot[0] = 0;)
    h = &D_006DAC10[WORK(t)->where];
    if (WORK(t)->where < 6) {
        func_003405D0(FIELD(o, f32, 0xBC), v, h->at);
#ifdef VERSION_F2
        func_00191410(v, BONE(o, h->bone));
        func_003404F0(t->pos, v, BONE_POS(o, h->bone));
        if (WORK(t)->where == 3 || WORK(t)->where == 4) {       /* (on an arm: along it) */
            func_00340410(&d.x, BONE_POS(o, h->bone), BONE_POS(o, 10));
            func_00191590(&d.x, D_00239E18 * (-o->unk92 & 0xFFFF) / 65536.0f);
            if (d.y != 0.0f && d.z != 0.0f) {
                d.x = 0.0f;
                func_00191750(&d.x);
                t->rot[0] = 0x4000 - ((s16)(0.5f + 65536.0f * func_00191B50(d.y, d.z) / D_00239E18) & 0xFFFF);
            }
        }
#else
        func_00191590(v, D_00239E18 * (o->unk92 & 0xFFFF) / 65536.0f);
        func_003404F0(t->pos, v, BONE_POS(o, h->bone));
#endif
    } else {
        func_001913A0(v, h->at, BONE(o, h->bone));
        func_003404F0(mid, BONE_POS(o, other.v[WORK(t)->where - 6]), BONE_POS(o, h->bone));
        func_003405D0(0.5f, mid, mid);
        func_003404F0(t->pos, v, mid);
        func_00340410(&d.x, BONE_POS(o, h->bone), BONE_POS(o, other.v[WORK(t)->where - 6]));
        func_00191590(&d.x, D_00239E18 * (-o->unk92 & 0xFFFF) / 65536.0f);
        if (d.y != 0.0f && d.z != 0.0f) {
            d.x = 0.0f;
            func_00191750(&d.x);
            t->rot[0] = 0x4000 - ((s16)(0.5f + 65536.0f * func_00191B50(d.y, d.z) / D_00239E18) & 0xFFFF);
        }
    }
    t->rot[1] = func_00579590(t, o->kind);
}
#endif

/* Thinking (by unkC27, how it is minded): 0 nothing in mind, 1 to its target, 2 away from or round them, 3 stay near,
   4 at them (they are within r and a), 5 they lie there. */
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r);
#ifdef NON_MATCHING   /* first draft */
#define COIN()      (func_001ADEF0(1) & 0xFFFF & 1)
#define REACHES()   (func_005765B0(t, o, a, r, n) != 0)
#define SEEN()      (func_00603640((Thing *)o, (DrawObjFull *)t, 0x8000, r, n) != 0)
/* They come nearer, on foot. */
#define COMES()     (t->unkBD4 < t->unkC3C && o->unk54F > 0 && o->unk54F < 5)
#ifdef NON_MATCHING   /* first draft */
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r) {
    DrawObjFull *o;
    s8 how = 0;
    u16 x;
    u16 lim;

    if (t == NULL) {
        return 0;
    }
    o = t->target;
    switch (t->unkC27) {
    case 0:
        if (REACHES()) {
            how = 4;
        } else if (t->unkBD4 > r) {
            how = 1;
        } else {
            how = 3;
        }
        break;
    case 2:
        if (t->unkBD4 > 500.0f) {
            how = 1;
        } else if (COIN() && REACHES() && SEEN()) {
            how = 4;
        } else if (COMES()) {
            how = 2;
        } else {
            how = 3;
        }
        break;
    case 3:
        if (t->unkBD4 > 500.0f) {
            how = 1;
        } else if (COIN() && REACHES() && (FIELD(o, u8, 0xB9B) == 2 || SEEN())) {
            how = 4;
        } else if (COMES()) {
            how = 2;
        } else {
            how = 3;
        }
        break;
    case 4:
    case 6:
        x = (func_001ADEF0(1) & 0xFFFF) % 10;
        lim = (func_001ADEF0(1) & 0xFFFF & 3) + 3;
        if (REACHES()) {
            how = 4;
        } else if ((t->act[0] == 3 || t->act[0] == 4) && x < lim) {
            how = 2;
        }
        break;
    case 5:
        x = (func_001ADEF0(1) & 0xFFFF) % 10;
        lim = (func_001ADEF0(1) & 0xFFFF & 3) + 3;
        if (t->unkBD4 > 500.0f) {
            how = 1;
        } else if (REACHES()) {
            how = 4;
        } else if ((t->act[0] == 3 || t->act[0] == 4) && x < lim) {
            how = 2;
        } else {
            how = 3;
        }
        break;
    case 7:
    case 8:
        if (t->unkBD4 > 500.0f) {
            how = 1;
        } else if (COIN() && REACHES() && ((t->unkC27 == 8 && FIELD(o, u8, 0xB9B) == 2) || SEEN())) {
            how = 4;
        } else if (COMES()) {
            how = 2;
        } else if (o->unk54F == 0x80) {
            how = 5;
        } else {
            how = 3;
        }
        break;
    case 9:
        if ((f32)FIELD(o, s16, 0x544) < 0.5f * (f32)FIELD(o, s16, 0x546)) {
            if (COIN() && REACHES() && SEEN()) {
                how = 4;
            } else if (o->unk54F == 0x80) {
                how = 5;
            } else {
                how = 3;
            }
        } else if (t->unkBD4 > 500.0f) {
            how = 1;
        } else if (COMES()) {
            how = 2;
        } else {
            how = COIN() ? 1 : 2;
        }
        break;
    default:
        if (REACHES()) {
            how = 4;
        } else if (t->unkBD4 > r) {
            how = 1;
        }
        break;
    }
    return how;
}
#endif
#endif

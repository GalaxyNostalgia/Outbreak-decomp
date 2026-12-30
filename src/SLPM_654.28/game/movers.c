#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "vu0.h"

/* GAME.BIN: enemy kinds that aren't alive: 0 (a model that plays its motion), 0x1D (one that only stands in the
   way) and 0x17 (room 32's: a part of the room that shoots out and draws back, pushing away what is there). */

typedef struct {
    s16 v[4];
} Rot4;

/* What a thing is to the others (its unk1A8): a ball (0) or a capsule (1) about its bones. */
typedef struct {
    s16 kind;           /* 0x00 */
    s16 r;              /* 0x02 */
    s8 bone[2][2];      /* 0x04: per end, the bones it lies between (-1: none) */
    f32 at[2][2][3];    /* 0x08: per end and bone */
} BodyShape;

/* The things about this frame (frame.c). */
typedef struct {
    u16 on;             /* 0x0 */
    u16 kind;           /* 0x2: 1 a player, 2 ... */
    Thing *obj;         /* 0x4 */
} BodyEntry;
extern BodyEntry D_00386650[];
extern s16 D_0023BD94;

extern u8 *D_0023BDDC;          /* the room parts that move */
extern u8 D_00470090[];         /* the room's parts: a matrix each (from 0xB20) */
extern u32 D_0048AD9C[];
extern u32 D_0048ADDC[];
extern f32 D_00239E1C;
extern Vec3 D_006D5F38;         /* half the ram's size */
extern u8 D_006D5F50[];
extern Vec3 D_006D5FC8;         /* where the ram starts */
extern void (*D_006D5FE0[])(Thing *t);  /* its states, by act[0] */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_001B6FD0(void *pos, s32 se);
void func_001B9060(s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_005403E0(s32 a, s32 b);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_0055BC70(Thing *t, f32 a, s32 motion, f32 b);
void func_0058EC30(f32 scale, s16 a, u8 b, s16 c);
void func_005A79E0(u8 k, f32 *m);
void func_005A9960(Thing *t, u8 part, s32 a);
void func_006031B0(Thing *t);
void *func_00590BF0(s32 a);

/* The ram's own work, at the end of its thing (unkC40). */
typedef struct {
    f32 mtx[16];        /* 0x00: the room part's */
    Vec3 at;            /* 0x40: where that is */
    Vec3 mid;           /* 0x4C: the middle of its box, from the thing */
    Vec3 half;          /* 0x58: half its size */
    u8 *part;           /* 0x64: room part of kind 0x1A */
} RamWork;
#define RAM(t) (*(RamWork **)&(t)->unkC40)

/* Kind 0. */
#ifndef VERSION_F2
void func_00601ED0(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0xFF;
    t->unkBA5 = 0;
    t->unkC94 |= 0x301;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        func_0055BC70(t, 0.0f, 0x64, 0.0f);
        func_0055C4E0(t);
        break;
    default:
        func_0055C030(t, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00601ED0(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0xFF;
    t->unkBA5 = 0;
    t->unkC94 |= 0x301;
    if (t->act[0] != 0) {
        func_0055C030(t, 1.0f);
        return;
    }
    t->act[0]++;
    t->visible = 1;
    t->shadow = 0;
    func_0055BC70(t, 0.0f, 0x64, 0.0f);
    func_0055C4E0(t);
}
#endif

/* Kind 0x1D's box: a zone of kind 0x86 (things don't go in) with these corners, floor and ceiling. */
void *func_00595FF0(s32 *corners, s32 bottom, s32 top) {
    u8 *z = func_00590BF0(0);

    if (z == NULL) {
        return z;
    }
    z[0x30] = 0x86;
    z[0x31] = 0;
    z[0x3D] = 0;
    z[0x32] = 0;
    memcpy(z, corners, 0x20);
    FIELD(z, s32, 0x20) = bottom;
    FIELD(z, s32, 0x24) = top;
    memset(z + 0x40, 0, 0x80);
    z[0x3C] = 1;
    return z;
}

typedef struct {
    f32 v[4][2];
} BoxCorners;
extern BoxCorners D_006DC750;   /* (one half) */
extern u8 D_006DC710[];

/* Kind 0x1D: a square of 100 about it is shut off. */
void func_00601D10(Thing *t) {
    s32 c[4][2];
    BoxCorners d = D_006DC750;
    s32 i;
    u8 *z;

    t->unk54A = 0x13;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x309;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->shadow = 0;
        func_0018F7C0(t->mtx);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
        if (t->def == 1) {
            t->unk54A &= ~4;
            t->unk1A8 = D_006DC710;
        } else {
            t->unk54A |= 4;
            t->unk1A8 = NULL;
        }
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
        for (i = 0; i < 4; i++) {
            c[i][0] = t->pos[0] + 50.0f * d.v[i][0];
            c[i][1] = t->pos[2] + 50.0f * d.v[i][1];
        }
        z = func_00595FF0(c[0], t->pos[1] - 50.0f, 50.0f + t->pos[1]);
        z[0x40] = t->unkBAC[0];
        break;
    case 1:
        break;
    }
    func_006031B0(t);
}

/* Kind 0x17: the ram. */
void func_00575130(Thing *t) {
    t->unk54A = 0x13;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->unk32 = 0xFF;
    D_006D5FE0[t->act[0]](t);
}

#define SPEED(t)    (t)->unkC0[0]
#define OUT(t)      (t)->unkD8      /* how far it is out */

/* State 0: takes over the room part the room's script names. */
void func_00575180(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00575180(Thing *t) {
    u8 *p;
    f32 *m;

    if (t->act[1] == 0) {
        func_0018F7C0(t->mtx);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
        t->act[1] = 1;
        t->visible = 0;
        t->unk524 = 1;
        t->unkC94 |= 0x1305;
        t->unk1A8 = NULL;
        t->unk1D8 = D_006D5F50;
        t->unkC94 |= 2;
        RAM(t) = (RamWork *)(((u32)&t->padCD0[8] + 0x10) & ~0xF);
        *(Vec3 *)t->pos = D_006D5FC8;
        t->rot[0] = 0;
        t->rot[1] = -0x4000;
        t->rot[2] = 0;
        *(Vec3 *)t->unk508 = *(Vec3 *)t->pos;
        t->unkC36 = 0;
        t->unkC37 = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->index = *(*(u8 **)(D_00306590.script + 0x8004));
        func_00190ED0(RAM(t)->mtx, (f32 *)(D_00470090 + (t->index << 6) + 0xB20));
        m = (f32 *)(D_00470090 + (t->index << 6) + 0xB20);
        RAM(t)->at = *(Vec3 *)(m + 12);
        func_005A79E0(t->index, RAM(t)->mtx);
        for (p = D_0023BDDC; p != NULL; p = FIELD(p, u8 *, 0x1C)) {
            if (p[5] == 0x1A) {
                break;
            }
        }
        RAM(t)->part = p;
    }
}
#endif

/* State 1: until the event starts it. */
void func_00575320(Thing *t) {
    if (D_0048ADDC[0] & 1) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[3] = 0;
        t->parts[0x21] &= ~1;
        func_005A9960(t, 0x20, 1);
        func_005A9960(t, 0x21, 1);
        func_005A9960(t, 0x22, 1);
        RAM(t)->mid.z = 0.0f;
        RAM(t)->mid.y = 0.0f;
        RAM(t)->mid.x = 0.0f;
        RAM(t)->half = D_006D5F38;
        func_001B6FD0(t->pos, 0x7A);
    }
}

typedef struct {
    void (*fn[6])(Thing *t);
} RamSteps;
extern RamSteps D_006D5FF0;
void func_00575980(Thing *t);
void func_00575730(Thing *t);
void func_00575800(Thing *t);

/* State 2: out and back, step by step (func_00575440 first, misc.c). */
void func_005753E0(Thing *t) {
    RamSteps f = D_006D5FF0;

    f.fn[t->act[1]](t);
    func_00575980(t);
}

void func_00575460(Thing *t) {
    if (--t->unkC < 0) {
        t->act[1]++;
        SPEED(t) = -1.0f;
        t->unkCC = D_00239E1C;
        t->unkF0 = -9.0f;
        OUT(t) = 0.0f;
        t->unkC = 180;
    } else {
        func_00575730(t);
        func_00575800(t);
    }
}

void func_005754E0(Thing *t) {
    if (--t->unkC < 0) {
        t->act[1] = 3;
        t->act[2] = 0;
        t->parts[0x21] |= 1;
    } else {
        func_00575730(t);
        func_00575800(t);
    }
}

/* It hits: the screen shakes when it hit someone (unkC37). */
void func_00575550(Thing *t) {
    if (t->act[2] == 0) {
        t->act[2] = 1;
        t->unkF0 = 0.0f;
        t->unkCC = 0.0f;
        t->unkC = 20;
        func_001B6FD0(t->pos, 0x7B);
        if (t->unkC37 != 0) {
            func_0058EC30(5.0f, 0, 0, 10);
            func_001B9060(1);
            t->unkC37 = 0;
        }
    }
    func_00575730(t);
    func_00575800(t);
    if (t->pos[0] <= (f32)2255) {
        t->pos[0] = (f32)2255;
        t->unkC = -1;
    }
    if (--t->unkC < 0 || SPEED(t) == t->unkF0) {
        t->act[1] = 4;
        t->act[2] = 0;
        t->unkC = 45;
    }
}

void func_00575650(Thing *t) {
    if (--t->unkC < 0) {
        t->act[1]++;
        SPEED(t) = 5.75f;
        t->unkCC = 0.0f;
        t->unkF0 = 5.75f;
        OUT(t) = 0.0f;
        t->unkC = 480;
        func_001B6FD0(t->pos, 0x7A);
    }
}

void func_005756C0(Thing *t) {
    func_00575730(t);
    func_00575800(t);
    if (!(t->pos[0] < t->unk508[0])) {
        t->act[0] = 3;
        t->act[1] = 0;
        *(Vec3 *)t->pos = D_006D5FC8;
    }
}

/* Moves it by its speed (up to unkF0), its box with it. */
void func_00575730(Thing *t) {
    t->pos[0] += SPEED(t);
    SPEED(t) += t->unkCC;
    if (t->unkCC < 0.0f) {
        if (SPEED(t) < t->unkF0) {
            SPEED(t) = t->unkF0;
        }
    } else if (!(SPEED(t) <= t->unkF0)) {
        SPEED(t) = t->unkF0;
    }
    OUT(t) = t->pos[0] - t->unk508[0];
    RAM(t)->mid.x = 50.0f + -OUT(t) / 2.0f;
    RAM(t)->half.x = D_006D5F38.x - OUT(t) / 2.0f;
}

/* The room part, and part 0x1A, where it is. */
void func_00575800(Thing *t) {
    u8 *p;

    func_00190ED0(RAM(t)->mtx, (f32 *)(D_00470090 + (t->index << 6) + 0xB20));
    RAM(t)->mtx[12] += OUT(t);
    p = RAM(t)->part;
    if (p != NULL && (s8)p[0] != 0 && (s8)p[1] != 0) {
        FIELD(p, f32, 0x38) = OUT(t);
    }
}

/* State 3: over. */
void func_00575890(Thing *t) {
    if (D_0048AD9C[0] & 1) {
        func_005403E0(0x60, 0);
    }
    t->act[0] = 1;
    func_001B6FD0(t->pos, 0x7B);
}

/* An end of t's body: between the places at of its bones (out); how many bones that took. */
s32 func_00575D20(Thing *t, s8 *bone, f32 *at, f32 *out);
#ifdef NON_MATCHING   /* first draft */
s32 func_00575D20(Thing *t, s8 *bone, f32 *at, f32 *out) {
    f32 v[4];
    f32 *m;
    s32 n = 0;
    s32 i;

    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
    for (i = 0; i < 2; i++, bone++, at += 3) {
        if (*bone >= 0) {
            m = ((f32 **)&FIELD(t->model, u32, 0x820))[*bone];
            func_001913A0(v, at, m);
            m = ((f32 **)&FIELD(t->model, u32, 0x820))[*bone];
            func_003404F0(v, v, m + 12);
            func_003404F0(out, out, v);
            n++;
        }
    }
    if (n == 2) {
        out[0] /= 2.0f;
        out[1] /= 2.0f;
        out[2] /= 2.0f;
    }
    return n;
}
#endif

/* Out of the ram's box (about (x, z), half as big as (hx, hz)) with thing o, a ball of r about p: by the shorter way. */
#define PUSH_OUT(o, p)                        {                                             f32 sx = 1.0f;                            f32 sz = 1.0f;                            f32 dx = (p)[0] - x;                      f32 dz;                                   if (dx < 0.0f) {                              sx = -1.0f;                               dx *= sx;                             }                                         dx = hx + r - dx;                         if (dx < 0.0f) {                              dx = 0.0f;                            }                                         dz = (p)[2] - z;                          if (dz < 0.0f) {                              sz = -1.0f;                               dz *= sz;                             }                                         dz = hz + r - dz;                         if (dz < 0.0f) {                              dz = 0.0f;                            }                                         if (dx > 0.0f && dz > 0.0f) {                 if (dz > dx) {                                (o)->pos[0] += dx * sx;               } else {                                      (o)->pos[2] += dz * sz;               }                                     }                                     }

/* The players and things of kinds 1 and 2 pushed out of its way. */
#ifdef NON_MATCHING   /* first draft */
void func_00575980(Thing *t) {
    BodyShape b;
    f32 p[3];
    f32 q[3];
    BodyEntry *e;
    Thing *o;
    s32 n;
    s32 k;
    f32 r;
    f32 x = t->pos[0] + RAM(t)->mid.x;
    f32 z = t->pos[2] + RAM(t)->mid.z;
    f32 hx = RAM(t)->half.x;
    f32 hz = RAM(t)->half.z;

    for (n = D_0023BD94, e = D_00386650; n != 0; n--, e++) {
        if (e->on == 0 || !(e->kind & 3)) {
            continue;
        }
        o = e->obj;
        b = *(BodyShape *)o->unk1A8;
        k = func_00575D20(o, b.bone[0], b.at[0][0], p);
        r = b.r;
        if (r <= 0.0f || k == 0) {
            continue;
        }
        if (b.kind == 0) {
            PUSH_OUT(o, p)
        } else if (b.kind == 1 && func_00575D20(o, b.bone[1], b.at[1][0], q) != 0) {
            p[0] = (p[0] + q[0]) / 2.0f;
            p[2] = (p[2] + q[2]) / 2.0f;
            PUSH_OUT(o, p)
        }
    }
}
#endif

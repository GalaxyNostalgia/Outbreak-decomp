#ifndef THANATOS_H
#define THANATOS_H

#include "enemykind.h"

/* What the two forms of Thanatos (thanatos.c, thanatos2.c) share. */

typedef void (*ThanatosFn)(Thing *t);

/* A part of it that is turned (its head as it looks at someone, or where a shot hit). */
typedef struct {
    s16 ang[4];         /* 0x00 */
    s16 step[4];        /* 0x08: back, a frame */
    u8 state;           /* 0x10: 0 not, 1 soon, 2 hit, 3 back */
    u8 bone;            /* 0x11 */
    u8 time;            /* 0x12 */
    u8 unk13;
} ThanatosPart;         /* 0x14 */

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    ThanatosPart parts[2]; /* 0x00 */
    u8 unk28[0x3C - 0x28];
    f32 to[3];          /* 0x3C: where it jumps from, to another floor */
    u8 unk48[0x4D - 0x48];
    u8 unk4D;
    u8 unk4E[0x59 - 0x4E];
    u8 unk59;
    u8 unk5A[0x6B - 0x5A];
    u8 unk6B;
    u8 unk6C;
    s8 unk6D;
    u8 unk6E[2];
    s16 calm;           /* 0x70: frames until it thinks again */
    s16 breath;         /* 0x72: ... until it breathes */
    s16 toRot;          /* 0x74: the heading for that jump */
    s16 rage;           /* 0x76: at this hp it leaps about (2, 4) */
    s16 apart;          /* 0x78: frames they have been on another floor (2nd form: until it may leap again) */
    s16 unk7A;
    s16 stuck;          /* 0x7C: frames it runs without getting on */
    s16 unk7E;
    F2_ONLY(s16 unk80_[2];)
    f32 vel[3];         /* 0x80: in a jump */
    u8 unk8C;
    u8 sure;            /* 0x8D: it goes through with this one, whoever it sees */
    u8 unk8E;
    u8 unk8F;
    u8 round;           /* 0x90: it goes round by the route points */
    u8 unk91[2];
    u8 near;            /* 0x93: it strikes from further off */
    u8 node;            /* 0x94: the one it jumps from */
    u8 quake;           /* 0x95: the ground shakes: 1 to 3 times */
    s8 quakeTime;       /* 0x96 */
    u8 spot;            /* 0x97: where its next leap goes */
} ThanatosWork;
#define WORK(t) ((ThanatosWork *)&(t)->padCD0[8])

extern Vec4f **D_006F4D2C[];    /* its spheres */
extern u32 D_0048AD90[];        /* the event flags */
extern s16 D_00707E90[][3];     /* the first form's motions: [2] the motion */
extern s16 D_00709500[][3];     /* the second's */
extern DrawObjFull D_00476DD0[];

s32 func_001B6980(s32 a);
void func_0018F7F0(f32 *m);
void func_00190CD0(f32 *a, const f32 *b);
void func_00346DE0(void *from, void *to, Rot4 *out);
void func_005403E0(s32 id, s32 arg);
void func_005405F0(u32 n, s32 on, u8 player);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
void func_0055C480(Thing *t, s32 bone, s16 *ang);
void func_0055C4B0(Thing *t);
void func_0055C520(Thing *t);
void func_00576A70(Thing *t, s32 mode);
GAME_T(void, s32) func_00578E40(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
f32 func_00579440(Thing *t, s8 who);
void func_0058EC30(f32 scale, s16 a, u8 b, s16 c);
void func_005AFD60(s32 kind, f32 *m, f32 *ofs, s16 id);
void func_00602250(f32 *out, u8 i);
s8 func_006022A0(const f32 *pos, s8 group);
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start);
s32 func_006035C0(Thing *t, DrawObjFull *o, s32 angle, f32 r, u8 n);
s8 func_00604690(Thing *t, s16 p);
s32 func_006055F0(Thing *t, const f32 *pos, u32 a);
s16 func_00605690(Thing *t, f32 *pos, s32 a, u32 wide, s8 n);
void func_006057B0(Thing *t, u8 n);
void func_0060DD80(Thing *t);
void func_0060DE90(Thing *t, u8 kind);
s32 func_0060DFA0(Thing *t);
s32 func_0060EF30(Thing *t);
void func_0062CA30(Thing *t);
void func_006352B0(DrawObjFull *o);

void func_006BE9F0(Thing *t, u8 form);
void func_006BEDC0(Thing *t);
void func_006CFD10(Thing *t);

#define EVENT(n)    (D_0048AD90[(n) >> 5] & (1 << ((n) & 0x1F)))
#define ROOM(t)     (t)->scenario
/* The motion (of table m) it is in. */
#define PLAYS(t, m, i) (m[i][2] == (u16)(t)->layers[0].frame)
/* The motion went once round. */
#define OVER(t)     ((s8)(t)->layers[0].unk8[5] & 0x40)
#define DONE(t)     (func_0055C030(t, 1.0f) != 0)
#define NOTICES(t)  ((t)->unkBF8[(t)->unkC26])
#define BACK(t)     (t)->rot[1] ^= -0x8000;

#define ACT4(t, a, b, c, d) \
    (t)->act[0] = (a); \
    (t)->act[1] = (b); \
    (t)->act[2] = (c); \
    (t)->act[3] = (d);

/* What it can be hit on. */
#define SPHERE(t, n) \
    (t)->unkC70 = *D_006F4D2C[0][n]; \
    (t)->unk1AC = (t)->unkC70; \
    (t)->unk1BC = (t)->unk1AC;

/* One of four waits, in frames. */
#define WAITS(t, tbl) \
    (t)->unkE = tbl[rnd() & 3]; \
    (t)->unkE = (t)->unkE / SKIP;

/* v, as it lies in the room; with `up`, and what is added to it a frame: its speed in a jump. */
#define JUMPS(t, ahead, up, ax, ay, az) \
    { \
        f32 v[3]; \
        f32 r[4]; \
        f32 m[16]; \
\
        v[0] = 0.0f; \
        v[1] = 0.0f; \
        v[2] = ahead; \
        func_00340310((t)->rot[0], (t)->rot[1], (t)->rot[2], m); \
        func_001913A0(r, v, m); \
        *(Vec3 *)WORK(t)->vel = *(Vec3 *)r; \
        WORK(t)->vel[1] = up; \
        (t)->unkCC = ax; \
        (t)->unkD0 = ay; \
        (t)->unkD4 = az; \
    }
/* A frame of it. */
#define RISES(t) \
    (t)->pos[1] += WORK(t)->vel[1]; \
    WORK(t)->vel[1] += (t)->unkD0;
#define FLIES(t) \
    RISES(t) \
    (t)->pos[0] += WORK(t)->vel[0]; \
    WORK(t)->vel[0] += (t)->unkCC; \
    (t)->pos[2] += WORK(t)->vel[2]; \
    WORK(t)->vel[2] += (t)->unkD4; \
    if (WORK(t)->vel[1] < 0.0f) { \
        (t)->act[2]++; \
    }

#endif

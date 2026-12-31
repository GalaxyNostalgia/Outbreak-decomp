#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0x11 (D_006D7110), the big one of scenario 0x23's last room: it goes about the room by its
   route, goes after whoever it notices, and drops small ones (kind 0x1E) on them. */

typedef struct {
    s16 v[4];
} Rot4;

/* A push on one of its bones: springs back. */
typedef struct {
    s16 v[2];           /* 0x00 */
    u8 unk4[4];
    s16 back[2];        /* 0x08: a frame */
    u8 unkC[4];
    u8 step;            /* 0x10: 0 none */
    u8 def;             /* 0x11: D_006E0580's */
    u8 wait;            /* 0x12 */
    u8 unk13;
} BossPush;             /* 0x14 */

/* Its own work, from the thing's 0xCD8 on. */
typedef struct {
    BossPush push[2];   /* 0x00 */
    u8 unk28[8];
    s32 sound;          /* 0x30 (0xD08) */
    u16 *seq;           /* 0x34: motions to play: {motion, blend} ... 0x7FFF */
    s16 wait;           /* 0x38 (0xD10): to the next small one */
    s16 look;           /* 0x3A: to the next look behind it */
    s16 soundIn;        /* 0x3C */
    u8 unk3E[2];
    s16 every;          /* 0x40 (0xD18): wait's start */
    u8 side;            /* 0x42: 1 hit from the left, 2 from the right */
    u8 unk43[6];
    u8 flags;           /* 0x49 (0xD21): to do: 1 spit, 2 start, 4 drop one */
    u8 did;             /* 0x4A: flags last frame */
    u8 plan;            /* 0x4B: which row of D_006E0710, */
    u8 at;              /* 0x4C: and where in it */
    u8 sac;             /* 0x4D: D_0023AD08's it drops from */
    u8 who;             /* 0x4E: the player it is for */
    u8 hits;            /* 0x4F: picks its flinch */
    u8 unk50;
    s8 dropIn;          /* 0x51 */
    s8 puffIn;          /* 0x52 */
    u8 chasing;         /* 0x53 */
} BossWork;
#define WORK(t) ((BossWork *)&(t)->padCD0[8])

/* A part of it that swells and shrinks: keys per axis. */
typedef struct {
    f32 v;
    s16 n;              /* frames to it */
    s8 end;             /* -1: the last */
    u8 unk7;
} SwellKey;

typedef struct {
    s16 n[3];           /* 0x00: per axis, frames left to the key */
    u8 once;            /* 0x06: 1: as it drops one */
    u8 step;            /* 0x07 */
    SwellKey *key[3];   /* 0x08 */
    f32 cur[3];         /* 0x14 */
    f32 inc[3];         /* 0x20 */
    f32 to[3];          /* 0x2C */
    u8 unk38;
    u8 bone;            /* 0x39 */
    u8 set;             /* 0x3A: its keys (D_006DF170) */
    u8 unk3B;
} Swell;                /* 0x3C */
extern Swell D_00710100[22];

typedef struct {
    u8 set;
    u8 bone;
} SwellDef;
extern SwellDef D_006E06A0[22];
extern u8 D_006E06D0[];         /* when each starts */
extern SwellKey *D_006DF170[];

typedef struct {
    s16 v[2];
    s16 n;
} PushDef;
extern PushDef D_006E0580[];

typedef struct {
    s8 below;
    u8 chance;
} HealthStep;

extern EnemySet D_0071A030[];
extern DrawObjFull D_00476DD0[];
extern u8 D_00386310[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_0023BF20;          /* its speed: half as fast again when angry */
extern DrawObjFull *D_0023BF24; /* who hit it */
extern DrawObjFull *D_0023BF28; /* its target */
extern s8 D_0023BF2C;
extern s16 D_0023BF30;          /* (a counter) */
extern void *D_0023ACCC[];
extern void *D_0023ACD0[];
extern u8 D_0023ACD8[8];        /* its flinches, by side and hits */
extern u8 D_0023ACE0[8];
extern u8 D_0023ACE8[8];
extern u8 D_0023ACF0[8];
extern u8 D_0023ACF8[8];
extern s16 D_0023AD00[4];
extern u8 D_0023AD08[8];
extern HealthStep D_0023AD10[4];
extern u16 D_0070BF30[8];
extern u16 D_006E0650[];
extern u16 D_006E065E[];
extern u16 D_006E0670[];
extern u16 D_006E0680[];
extern u16 D_006E0688[];
extern u8 D_006E0690[][5];      /* the layers left out, per set */
extern u8 D_006E0710[][6];      /* its plans */
extern u8 D_006E0730[][6];
extern s16 D_006DF5F0[];
extern Vec4f **D_006F4CF4[];
extern u8 D_006F76E0[4][8];
extern u16 *D_006F4B70[];
extern void (*D_006E04E0[])(Thing *t);  /* its states, by action */
extern void (*D_006E0500[])(Thing *t);
extern void (*D_006E0520[])(Thing *t);
extern void (*D_006E0530[])(Thing *t);
extern void (*D_006E0550[])(Thing *t);
extern void (*D_006E0570[])(Thing *t);
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern DrawObjFull *D_0023BDF4;     /* the things */
extern Thing D_003FFCA0[0x32];
extern u8 D_0048BF7D[];

void *memset(void *p, s32 c, u32 n);
u16 func_001ADEF0(s32 n);
s32 func_001AF440(u16 id);
s32 func_001AF510(void);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_0018F9F0(f32 *m, const f32 *s);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
f32 func_00191690(const f32 *v);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
void func_00346DE0(void *from, void *to, s16 *ang);
void func_005482A0(void *o, f32 *pos, s16 wait, s32 few);
void func_00552680(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 weapon);
s32 func_0055B6D0(Thing *t, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C450(Thing *t, u8 part, void *p);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s8 n);
void func_005777B0(void *tbl, void *w);
f32 func_00579440(Thing *t, s8 who);
void func_005883A0(void *j);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
s16 func_00603260(Thing *t, u8 n);
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
s32 func_006055F0(Thing *t, f32 *pos, u32 a);
u8 *func_00605D80(Thing *t);
void func_006031B0(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060EF30(Thing *t);
s32 func_0060F0C0(Thing *t, u8 *a, s16 n);
void *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_006352B0(DrawObjFull *o);
void func_006352F0(u8 *a);

s32 func_00655FD0(Thing *t);
s32 func_00656040(Thing *t);
s32 func_006567C0(Thing *t, s32 motion);
u8 func_00656B10(Thing *t);
void func_00657EE0(Thing *t);
void func_00658520(Thing *t);
void func_00658630(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00658830(Thing *t, u8 i);
void func_00659040(Thing *t);
void func_00659410(Thing *t);
void func_006594D0(Thing *t);
s32 func_006598D0(Thing *t);
void func_00659930(Thing *t);
void func_00659A50(Thing *t);
void func_00659AE0(Thing *t);
void func_00659BF0(Thing *t);
void func_00659C50(Thing *t);
s8 func_00659E20(Thing *t);
u8 func_00659F10(Thing *t);
s32 func_00659FB0(Thing *t);
void func_00659FE0(Thing *t);
s32 func_0065A0C0(Thing *t);

#define HURT(t)     (t)->parts[0x21]        /* & 1: it can be hit */
#define MOTION(t)   (u16)(t)->layers[0].frame
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
#define BONE(t, n)  ((f32 **)((u8 *)(t)->model + 0x820))[n]

/* No layer of its is left out. */
#define ALL_LAYERS(t)                                                               \
    for (D_0023BF30 = 0; D_0023BF30 < (t)->anims->per; D_0023BF30++) {              \
        (t)->layers[D_0023BF30].unk10[0xB] = 0;                                     \
    }

#define ACT(t, a, b)        \
    (t)->act[0] = a;        \
    (t)->act[1] = b;        \
    (t)->act[2] = 0xFF;     \
    (t)->act[3] = 0

/* The next motion of its sequence. */
#define NEXT(t)                                             \
    {                                                       \
        u16 m = *WORK(t)->seq++;                            \
        u16 b = *WORK(t)->seq++;                            \
        func_00658760(t, m, 0, 0.0f, (f32)b);               \
    }

#define FLINCHED(t)                 \
    WORK(t)->hits++;                \
    WORK(t)->hits &= 7

/* Turned toward where it heads. */
#define TURN(t, slow) \
    (t)->rot[1] += func_00605690(t, (t)->unkC44, slow, 0x6AA4, 0)

void func_00543570(Thing *t, s32 a, s32 b, s32 c, s32 d) {
}

/* (Its kind 0x34 is sent off.) */
void func_005758E0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005758E0(Thing *t) {
    Thing *p;

    for (p = (Thing *)D_0023BDF4; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (func_0060EF30(p) != 0) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                p->unkC = 45;
                HURT(p) |= 1;
                p->unkC37 = 1;
                func_00576690(p, 0x14);
            }
            break;
        }
    }
}
#endif

/* From each player to each thing (relations.c). */
typedef struct {
    u16 dir;
    u8 same;            /* 0x2 */
    u8 unk3[5];
} DirTo;
extern struct {
    DirTo to[0x32];
} D_00385494[4];

/* The heading from player who to t. */
u16 func_005796E0(Thing *t, s8 who) {
    if (t == NULL) {
        return 0;
    }
    return D_00385494[who & 3].to[t->index].dir;
}

/* Whether something is between player who and t. */
u8 func_00579740(Thing *t, s8 who) {
    if (t == NULL) {
        return 0;
    }
    return D_00385494[who & 3].to[t->index].same;
}

/* Whether a small one waits to be dropped. */
s32 func_005DE250(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_005DE250(void) {
    Thing *p = D_003FFCA0;
    s32 i;

    for (i = 0; i < 0x32; i++, p++) {
        if (p->active != 0 && p->kind == 0x1E && p->act[0] == 5) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Drops it at pos. */
void func_005DE2C0(f32 *pos, s16 rot, s16 wait);
#ifdef NON_MATCHING   /* first draft */
void func_005DE2C0(f32 *pos, s16 rot, s16 wait) {
    Thing *p = D_003FFCA0;
    s32 i;

    for (i = 0; i < 0x32; i++, p++) {
        if (p->active != 0 && p->kind == 0x1E && p->act[0] == 5) {
            p->unkC2B = 1;
            *(Vec3 *)p->pos = *(Vec3 *)pos;
            p->rot[1] = rot;
            p->unkE = wait;
            break;
        }
    }
}
#endif

/* Motion (its number among the kind's) on every layer that isn't left out. */
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start);
#ifdef NON_MATCHING   /* first draft */
void func_006030A0(Thing *t, s16 motion, u32 blend, f32 start) {
    u16 *m = D_006F4B70[t->kind] + motion * 3;
    s16 i;

    m += 2;
    for (i = 0; i < t->anims->per; i++) {
        if (t->layers[i].unk10[0xB] == 0) {
            func_0055B6D0(t, t->anims, *(s16 *)m, i, start, (f32)GAME(blend, (s32)blend));
            t->layers[i].frame = *(s16 *)m;
        }
    }
}
#endif

/* From heading a toward b by at most max: the step. */
s16 func_00603530(s16 a, s16 b, s16 max);
#ifdef NON_MATCHING   /* first draft */
s16 func_00603530(s16 a, s16 b, s16 max) {
    s16 d = b - a;
    s16 n;

    if (d == 0) {
        return 0;
    }
    n = d;
    if (d < 0) {
        n = -d;
    }
    if (n < max) {
        return d >= 0 ? 1 : -1;
    }
    return d >= 0 ? max : -max;
}
#endif

/* Whether o is within r and angle of bone n of it, and it's ours to say. */
s32 func_006035C0(Thing *t, DrawObjFull *o, s32 angle, f32 r, u8 n) {
    if ((u8)func_0060EF30(t) == 0) {
        return 0;
    }
    return func_00603640(t, o, angle, r, n);
}

/* From which side o hit it: up to 0x8000 one, over it the other. */
u32 func_006038B0(Thing *t, u8 *o);
#ifdef NON_MATCHING   /* first draft */
u32 func_006038B0(Thing *t, u8 *o) {
    return ((s16)func_005796E0(t, o[3]) - (t->rot[1] - 0x4000)) & 0xFFFF;
}
#endif

u32 func_00603900(Thing *t, u8 *o) {
    s16 a[4];

    func_00346DE0(t, o, a);
    return (a[1] - (t->rot[1] - 0x4000)) & 0xFFFF;
}

/* How far to turn in a step, d from there, turning by a at most. */
s16 func_00605540(s16 a, f32 d, f32 k);
#ifdef NON_MATCHING   /* first draft */
s16 func_00605540(s16 a, f32 d, f32 k) {
    s16 r;

    d /= 10.0f;
    if (d < 1.0f) {
        d = 1.0f;
    }
    if (!(d <= 100.0f)) {
        d = 100.0f;
    }
    r = (s16)(2.0f * d * -k) + (s16)(a / 2);
    if (r <= 0) {
        r = 1;
    }
    return r;
}
#endif

/* The turn toward pos, by a at most, every n frames; unkC83 whether it is off by more than wide. */
s16 func_00605690(Thing *t, f32 *pos, s32 a, u32 wide, s8 n);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s16 func_00605690(Thing *t, f32 *pos, s32 a, u32 wide, s8 n) {
    extern f32 D_00239CD0;
    f32 p[3];
    s16 ang[4];
    s16 step;
    f32 dx;
    f32 dz;

    *(Vec3 *)p = *(Vec3 *)pos;
    t->padC83 = 0;
    if (func_006055F0(t, p, wide & 0xFFFF) == 0) {
        t->padC83 = 1;
        t->unk12 = 1;
    }
    if (FIELD(t, u8, 0x16C) != 0) {
        t->unk12 = 1;
    }
    if (--t->unk12 > 0) {
        return 0;
    }
    dx = p[0] - t->pos[0];
    dz = p[2] - t->pos[2];
    t->unk12 = n;
    step = func_00605540(a, func_00341860(dx * dx + dz * dz), D_00239CD0);
    func_00346CD0(ang, t->pos, p);
    t->unkBD8 = ang[1];
    return func_00603530(t->rot[1], t->unkBD8, step);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 F2_D_002492C0;
s32 F2_func_00611600(s32 arg0, s32 arg1, s32 arg2);

s16 func_00605690(Thing *t, f32 *pos, s32 a, u32 wide, s8 n) {
    u8 frame[0x60];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    s16 temp_v0;
    s64 temp_s0;

    s64 var_v0;

    FIELD(&v.x, f32, 0) = FIELD(pos, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(pos, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(pos, f32, 8);
    t->padC83 = 0;
    if ((s8)func_006055F0(t, &v.x, wide & 0xFFFF) == 0) {
        t->padC83 = 1;
        t->unk12 = 1;
    }
    if (t->pad143[0x29] != 0) {
        t->unk12 = 1;
    }
    temp_v0 = t->unk12 - 1;
    t->unk12 = temp_v0;
    var_v0 = 0;
    if (temp_v0 <= 0) {
        temp_f2 = v.x - t->pos[0];
        temp_f0 = v.z - t->pos[2];
        temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        t->unk12 = (s16)(s8)(s64)n;
        temp_s0 = (s16)(func_00605540((s16)a, temp_f0_2, F2_D_002492C0));
        func_00346CD0((s16 *)(frame + 0x48), t->pos, &v.x);
        t->unkBD8 = FIELD(frame, Rot4, 0x48).v[1];
        var_v0 = (s16)(F2_func_00611600((s64)t->rot[1], (s32)t->unkBD8, temp_s0));
        if (((s8)t->padC83 != 0) && ((s16)var_v0 < 0)) {
            t->padC83 = -1;
        }
    }
    return (s16)var_v0;
}
#endif
#endif

/* It is angry (unkC94 0x20) for so many frames. */
s16 func_0060DF00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s16 func_0060DF00(Thing *t) {
    u8 *row;

    t->unkC94 |= 0x20;
    row = D_006F76E0[func_001ADEF0(2) & 3];
    return (s16)row[func_001ADEF0(0) & 7] * (s16)(60 / D_0023BF7C);
}
#endif

/* The first of the players t remembers (unkBB6) who is there. */
#ifndef VERSION_F2
s32 func_0060DFA0(Thing *t) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (D_00476DD0[t->unkBB6[i]].active != 0) {
            return t->unkBB6[i];
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0060DFA0(Thing *t) {
    DrawObjFull *temp_a2;
    s64 temp_v1;

    s64 var_a3;

    var_a3 = 0;
loop_5:
    temp_v1 = (s16)(var_a3);
    if (temp_v1 >= 4) {
        return 0;
    }
    temp_a2 = &D_00476DD0[t->unkBB6[temp_v1]];
    if ((temp_a2->active != 0) && !(temp_a2->unkBA0 & 0x140)) {
        return (s32)t->unkBB6[temp_v1];
    }
    var_a3 = (s16)((var_a3 + 1));
    goto loop_5;
}
#endif

/* Every second: tells the others it is dead. */
s32 func_0060E050(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_0060E050(Thing *t) {
    if ((u8)func_0060EF30(t) == 0) {
        return 0;
    }
    t->unkC39++;
    if (t->unkC39 > 60 / D_0023BF7C) {
        t->unkC39 = 0;
        return 1;
    }
    return 0;
}
#endif

/* A splash under pos. */
void func_00548470(Thing *t, f32 *pos, s16 wait) {
    f32 v[3];
    u8 kind;
    u8 *p = func_00620DA0(NULL, pos, 0, 0x7A, 0, 0x1A193);

    if (p != NULL) {
        FIELD(p, s16, 0xC) = wait;
        *(Vec3 *)v = *(Vec3 *)pos;
        v[1] = func_005E5B40(pos, &kind, 0xFF);
        func_005482A0(t, v, wait, 1);
    }
}

/* Each frame. */
void func_00655B10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00655B10(Thing *t) {
    s16 ang[4];
    s8 r;
    u8 sac;
    u8 bone;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    D_0023BF28 = t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, D_0023BF28->kind);
    }
    func_0060EB00(t);
    func_00659410(t);
    if (t->act[0] != 3 && t->act[0] != 4) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x35);
    }
    if (t->act[0] != 0 && t->act[0] != 4 && t->unk13F != 0) {
        func_006594D0(t);
    }
    D_0023BF20 = t->unkC30 != 0 ? 1.5f : 1.0f;
    D_006E04E0[t->act[0]](t);
    WORK(t)->did = WORK(t)->flags;
    func_00659C50(t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_006031B0(t);
    func_00659040(t);
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    for (D_0023BF30 = 0; D_0023BF30 < 22; D_0023BF30++) {
        func_00658830(t, D_0023BF30);
    }
    if (func_00655FD0(t) != 0 && t->act[0] != 3 && t->act[0] != 4) {
        r = func_00659E20(t);
        if (--WORK(t)->wait <= 0) {
            if ((s8)func_005DE250() == 0) {
                WORK(t)->wait = WORK(t)->every;
            } else {
                WORK(t)->flags |= 4;
                WORK(t)->wait = WORK(t)->every;
                WORK(t)->sac = func_001ADEF0(1) & 3;
                if (r < 0) {
                    WORK(t)->who = t->unkC26;
                }
                t->unkC36 = 0x12;
            }
        }
    }
    sac = D_0023AD08[WORK(t)->sac];
    D_00710100[sac].once = 1;
    D_00710100[sac].step = 0;
    bone = D_006E06A0[sac].bone;
    func_00346CD0(ang, D_00476DD0[WORK(t)->who].unk38, t->pos);
    if (WORK(t)->dropIn != 0) {
        if (--WORK(t)->dropIn <= 0) {
            func_005DE2C0(BONE(t, bone) + 12, ang[1], 1);
            WORK(t)->sound = 5;
            WORK(t)->soundIn = 20 / D_0023BF7C;
        }
    }
    if (WORK(t)->puffIn != 0) {
        if (--WORK(t)->puffIn <= 0) {
            func_00548470(t, BONE(t, bone) + 12, 1);
        }
    }
    if (t->parts[0x22] != 0) {
        WORK(t)->sound = 0xB;
        WORK(t)->soundIn = 2 / D_0023BF7C;
    }
    if (WORK(t)->soundIn != 0) {
        if (--WORK(t)->soundIn <= 0) {
            func_001B79B0(t, WORK(t)->sound, 0);
            if (WORK(t)->sound == 5 || WORK(t)->sound == 2) {
                func_001B79B0(t, 6, 0);
            }
            WORK(t)->soundIn = 0;
        }
    }
    if (t->unkC30 != 0) {
        t->unkC30--;
        if (t->unkC30 == 0 && t->act[0] == 2) {
            t->unkC30 = 1;
        }
    } else {
        t->unkC94 &= ~0x20;
    }
    func_00659FE0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E06A1[];
extern u8 D_00710106[];
extern u8 D_00710107[];

void func_00655B10(Thing *t) {
    u8 frame[0x40];
    s16 temp_v0_2;
    s16 temp_v0_7;
    s16 temp_v0_8;
    s32 temp_a4;
    s32 temp_v1_4;
    s32 var_v0_2;
    s64 temp_s0;
    s8 temp_v0_3;
    u8 temp_s0_2;

    u8 temp_s0_3;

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
    t->unkC94 &= ~0x201;
    D_0023BF28 = (DrawObjFull *) t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, (s8)D_0023BF28->kind);
    }
    func_0060EB00(t);
    func_00659410(t);
    if ((t->act[0] != 3) && (t->act[0] != 4)) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x35);
    }
    if ((t->act[0] != 0) && (t->act[0] != 4) && (t->unk13F != 0)) {
        func_006594D0(t);
    }
    D_0023BF20 = (t->unkC30 != 0) ? 1.5f : 1.0f;
    ((s16 (*)(Thing *)) D_006E04E0[t->act[0]])(t);
    t->unkD1C[6] = t->unkD1C[5];
    func_00659C50(t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    func_006031B0(t);
    func_00659040(t);
    if (t->hp <= 0) {
        var_v0_2 = t->unkC94 | 0x201;
    } else {
        var_v0_2 = t->unkC94 & ~0x201;
    }
    t->unkC94 = var_v0_2;
    D_0023BF30 = 0;
    while (D_0023BF30 < 0x16) {
        func_00658830(t, D_0023BF30 & 0xFF);
        D_0023BF30 += 1;
    }
    if (func_00655FD0(t) != 0) {
        if ((t->act[0] != 3) && (t->act[0] != 4)) {
            temp_s0 = (s64)func_00659E20(t) << 0x38;
            temp_v0_2 = FIELD(t, s16, 0xD28) - 1;
            FIELD(t, s16, 0xD28) = temp_v0_2;
            if (temp_v0_2 <= 0) {
                if ((s8)func_005DE250() == 0) {
                    FIELD(t, s16, 0xD28) = (s16)FIELD(t, s16, 0xD30);
                } else {
                    t->unkD1C[5] |= 4;
                    FIELD(t, s16, 0xD28) = (s16)FIELD(t, s16, 0xD30);
                    t->unkD1C[9] = func_001ADEF0(1) & 0xFFFF & 3;
                    if ((s8)(temp_s0 >> 0x38) < 0) {
                        t->unkD1C[0xA] = t->unkC26;
                    }
                    t->unkC36 = 0x12;
                }
            }
        }
    }
    temp_s0_2 = D_0023AD08[t->unkD1C[9]];
    temp_a4 = temp_s0_2 * 0x3C;
    FIELD((D_00710106 + temp_a4), s8, 0) = 1;
    FIELD((D_00710107 + temp_a4), s8, 0) = 0;
    func_00346CD0((s16 *)(frame + 0x38), D_00476DD0[t->unkD1C[0xA]].unk38, t->pos);
    temp_v0_3 = (s8)t->unkD1C[0xD];
    temp_s0_3 = FIELD((D_006E06A1 + (temp_s0_2 * 2)), u8, 0);
    if (temp_v0_3 != 0) {
        t->unkD1C[0xD] = temp_v0_3 - 1;
        if ((s8)(s64)t->unkD1C[0xD] <= 0) {
            func_005DE2C0((f32 *)(FIELD((((temp_s0_3 & 0xFF) * 4) + (u8 *)t->model), s32, 0x820) + 0x30), FIELD(frame, Rot4, 0x38).v[1], 1);
            FIELD(t, s32, 0xD20) = 5;
            FIELD(t, s16, 0xD2C) = (s16)(0x14 / (s32)D_0023BF7C);
        }
    }
    if ((s8)t->unkD1C[0xE] != 0) {
        t->unkD1C[0xE] = (s8)t->unkD1C[0xE] - 1;
        if ((s8)(s64)t->unkD1C[0xE] <= 0) {
            func_00548470(t, (f32 *)(FIELD((((temp_s0_3 & 0xFF) * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 1);
        }
    }
    if (t->parts[0x22] != 0) {
        FIELD(t, s32, 0xD20) = 0xB;
        FIELD(t, s16, 0xD2C) = (s16)(2 / (s32)D_0023BF7C);
    }
    temp_v0_7 = FIELD(t, s16, 0xD2C);
    if (temp_v0_7 != 0) {
        temp_v0_8 = temp_v0_7 - 1;
        FIELD(t, s16, 0xD2C) = temp_v0_8;
        if (temp_v0_8 <= 0) {
            func_001B79B0(t, FIELD(t, s32, 0xD20), 0);
            temp_v1_4 = FIELD(t, s32, 0xD20);
            if ((temp_v1_4 == 5) || (temp_v1_4 == 2)) {
                func_001B79B0(t, 6, 0);
            }
            FIELD(t, s16, 0xD2C) = 0;
        }
    }
    if (t->unkC30 != 0) {
        t->unkC30--;
        if ((t->unkC30 == 0) && (t->act[0] == 2)) {
            t->unkC30 = 1;
        }
    } else {
        t->unkC94 &= ~0x20;
    }
    t->unkBAC[8] = (u8)t->unkC36;
    func_00659FE0(t);
}
#endif
#endif

/* Whether what it does is ours to say (and not said yet this frame). */
#ifdef NON_MATCHING   /* first draft */
s32 func_00655FD0(Thing *t) {
    if ((u8)t->unkC36 != 0) {
        return 0;
    }
    if (func_001AF510() == 1 && D_0048BF7D[0] != func_001AF440(t->scenario)) {
        return 0;
    }
    return 1;
}
#endif

/* Someone else's: it stands. */
s32 func_00656040(Thing *t) {
    if ((u8)func_0060EF30(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}

#define HIT_AREAS(t)                    \
    (t)->unk1A8 = D_0023ACCC[0];        \
    (t)->unk1D8 = D_0023ACD0[0];        \
    (t)->unkC70 = **D_006F4CF4[0];       \
    (t)->unk1AC = (t)->unkC70;          \
    (t)->unk1BC = (t)->unk1AC;          \
    (t)->unk190 = 0x20FFFF;             \
    (t)->unk194 = 0

/* Action 0: starts. */
void func_00656090(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00656090(Thing *t) {
    D_0023BF28 = &D_00476DD0[(u8)func_0060DFA0(t)];
    t->target = D_0023BF28;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    WORK(t)->flags = 0;
    WORK(t)->chasing = 0;
    t->unkD2C = 0;
    WORK(t)->soundIn = 0;
    t->unkC94 = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->unkC26 = 0;
    WORK(t)->who = 0;
    t->unkC94 |= 0x201;
    t->maxHp = t->hp;
    ALL_LAYERS(t)
    WORK(t)->plan = 0;
    WORK(t)->at = 6;
    func_00659930(t);
    WORK(t)->dropIn = 0;
    WORK(t)->puffIn = 0;
    HIT_AREAS(t);
    t->unk551 = 0x36;
    t->unk552 = 0x36;
    WORK(t)->push[0].step = 0;
    WORK(t)->push[1].step = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    memset(D_00710100, 0, sizeof(D_00710100));
    WORK(t)->every = FIELD(&D_0071A030[t->set], u8, 0x30);
    WORK(t)->every *= 60;
    WORK(t)->every /= D_0023BF7C;
    WORK(t)->wait = WORK(t)->every;
    WORK(t)->look = 1;
    if (D_00386310[t->set] != 0xFF) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = t->unkBA3 & 3;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}
#endif

/* Action 1: about, by its plan, until it notices someone. */
void func_00656330(Thing *t) {
    HURT(t) |= 1;
    if (func_00604000(t, 0xFA) != 0) {
        WORK(t)->plan = 0;
        WORK(t)->at = 6;
        func_00659AE0(t);
    } else {
        D_006E0500[t->act[1]](t);
    }
}

/* Stands. */
void func_006563B0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
        /* fall through */
    case 0:
        t->act[2] = 1;
        ALL_LAYERS(t)
        if (MOTION(t) != 0x6E) {
            func_00658760(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_00659930(t);
        }
        break;
    }
}

/* Goes by its route (1 walking, 2 fast). */
void func_006564A0(Thing *t) {
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        if (t->unkC9B == -1) {      /* (never: it is a u8) */
            func_00658520(t);
            return;
        }
        t->unkE = D_0023AD00[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        t->unkC36 = 0xE;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (t->act[1] == 1 || t->act[1] == 2) {
            ALL_LAYERS(t)
        }
        switch (t->act[1]) {
        case 1:
            if (MOTION(t) != 0x6E) {
                func_00658760(t, 2, 0, 0.0f, 10.0f);
            }
            return;
        case 2:
            if (MOTION(t) != 0x73) {
                func_00658760(t, 3, 0, 0.0f, 10.0f);
            }
            return;
        default:
            func_0055C030(t, D_0023BF20);
            break;
        }
        break;
    case 1:
        if (t->act[1] == 1) {
            func_006567C0(t, 2);
        } else {
            func_006567C0(t, 3);
        }
        dx = t->unkC44[0] - t->pos[0];
        dz = t->unkC44[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 40.0f) {
            t->unkC9A = t->unkC9B;
            if (func_00655FD0(t) != 0) {
                t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
                if (t->unkC9B == -1) {      /* (never: it is a u8) */
                    func_00658520(t);
                    return;
                }
                t->unkC36 = 0x44;
            }
        }
        if (t->padC83 != 0) {
            t->rot[1] += func_00605690(t, t->unkC44, t->unkBDA, 0xE38, 0);
        } else {
            t->rot[1] += func_00605690(t, t->unkC44, t->unkBDA, 0x6AA4, t->unkC84);
        }
        func_0055C030(t, D_0023BF20);
        break;
    }
    if (--t->unkC <= 0) {
        func_00659930(t);
    }
}

/* Motion again on the layers another one held, once that is over: 1 when they are all together. */
#ifdef NON_MATCHING   /* first draft */
s32 func_006567C0(Thing *t, s32 motion) {
    if ((u16)t->layers[0].frame == (u16)t->layers[1].frame) {
        return 1;
    }
    if (t->layers[1].unk0 < t->layers[1].unk4) {
        return 0;
    }
    func_00658760(t, motion, 0, t->layers[0].unk0, 10.0f);
    return 1;
}
#endif

/* Looks about. */
void func_00656820(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
        /* fall through */
    case 0:
        t->act[2] = 1;
        ALL_LAYERS(t)
        if (MOTION(t) != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
        /* fall through */
    case 1:
        if (ENDED(t, D_0023BF20)) {
            func_00659930(t);
        }
        break;
    }
}

void func_00656900(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00656900(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x43;
        /* fall through */
    case 0:
        t->act[2] = 1;
        ALL_LAYERS(t)
        if (MOTION(t) != 0x69) {
            func_00658760(t, 1, 0, 0.0f, 15.0f);
            break;
        }
        /* fall through */
    case 1:
        if (func_0055C030(t, D_0023BF20 < 1.0f ? 0 : 1) != 0) {
            func_00659930(t);
        }
        break;
    }
}
#endif

/* Swipes while it goes on, from the frames its walk can go over from. */
void func_00656A00(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00656A00(Thing *t) {
    u8 blend;

    switch (t->act[3]) {
    case 0:
        blend = func_00656B10(t);
        if (blend != 0) {
            t->act[3]++;
            HURT(t) = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)blend);
        }
        break;
    case 1:
        if (!(t->layers[0].unk0 < t->layers[0].unk4)) {
            HURT(t) |= 1;
            if (t->act[0] == 1) {
                func_00659930(t);
            } else {
                func_00658520(t);
            }
            return;
        }
        break;
    }
    t->unkC = 0x7FFF;
    func_006564A0(t);
}
#endif

/* The blend (10) when its walk is at a place to go over from, else 0. */
u8 func_00656B10(Thing *t) {
    f32 f;

    switch (MOTION(t)) {
    case 0x6E:
        f = t->layers[0].unk0;
        if (f == 0.0f) {
            return 10;
        }
        if (f >= 112.0f && f <= 130.0f) {
            return 10;
        }
        if (f >= 190.0f && f <= 212.0f) {
            return 10;
        }
        if (f >= 368.0f && f <= 426.0f) {
            return 10;
        }
        return 0;
    case 0x73:
        f = t->layers[0].unk0;
        if (f >= 0.0f && f <= 14.0f) {
            return 10;
        }
        if (f >= 142.0f && f <= 196.0f) {
            return 10;
        }
        return 0;
    }
    return 10;
}

/* Action 2: attacks. */
void func_00656C80(Thing *t) {
    D_006E0520[t->act[1]](t);
}

void func_00656CA0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
        /* fall through */
    case 0:
        t->act[2]++;
        HURT(t) = 0;
        func_00658760(t, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (ENDED(t, D_0023BF20)) {
            HURT(t) |= 1;
            if (t->act[0] == 1) {
                func_00659930(t);
            } else {
                func_00658520(t);
            }
        }
        break;
    }
}

void func_00656D70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00656D70(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = func_00602480(((DrawObjFull *)t->target)->unk38, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        t->unkC36 = 0x41;
        /* fall through */
    case 0:
        t->act[2] = 1;
        HURT(t) = 0;
        func_00658760(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (ENDED(t, D_0023BF20)) {
            HURT(t) |= 1;
            if (t->act[0] == 1) {
                func_00659930(t);
            } else {
                func_00658520(t);
            }
        }
        break;
    }
}
#endif

/* Action 3, 5: roars. */
void func_00656E60(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x41;
        /* fall through */
    case 0:
        t->act[2] = 1;
        func_00658760(t, 6, 0, 0.0f, 7.0f);
        break;
    case 1:
        if (ENDED(t, D_0023BF20)) {
            func_00658520(t);
        }
        break;
    }
}

/* Action 3: hit. */
void func_00656F00(Thing *t) {
    HURT(t) |= 1;
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023BF24 = t->unk11C;
    D_006E0530[t->act[1]](t);
}

#define WHO_HIT(t)                                      \
    D_0023BF24 = (DrawObjFull *)func_00605D80(t);       \
    t->unk11C = D_0023BF24

/* Flinches. */
void func_00656F60(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00656F60(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FLINCHED(t);
        t->unkC36 = 0x11;
        /* fall through */
    case 0:
        WHO_HIT(t);
        func_00659BF0(t);
        t->act[2] = 1;
        if (t->unkB1F == 1) {
            func_00658760(t, D_0023ACD8[WORK(t)->hits], 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, D_0023ACE0[WORK(t)->hits], 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_00658520(t);
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_00657070(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x11;
        /* fall through */
    case 0:
        WHO_HIT(t);
        func_00659BF0(t);
        t->act[2] = 1;
        ALL_LAYERS(t)
        if (t->unkB1F == 1) {
            func_00658760(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            func_00658520(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0055C4B0(Thing *t);

void func_00657070(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = (DrawObjFull *)func_00605D80(t);
        t->unk11C = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        D_0023BF30 = 0;
        while (D_0023BF30 < (s32)t->anims->per) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
            D_0023BF30 += 1;
        }
        if (t->unkB1F == 1) {
            func_00658760(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, 0x10, 0, 0.0f, 0.0f);
        }
        func_0055C4B0(t);
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}
#endif

/* Knocked down, for a while, and up again. */
void func_006571A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006571A0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unk10 = func_00603260(t, t->unkC2A);
        t->unkC36 = 0x11;
        /* fall through */
    case 0:
        if (t->act[2] == 0 && t->act[1] == 6) {
            func_005758E0(t);
        }
        WHO_HIT(t);
        func_00659BF0(t);
        t->act[2] = 1;
        ALL_LAYERS(t)
        WORK(t)->side = t->unkB1F;
        if (t->unkB1F == 1) {
            WORK(t)->seq = D_006E0650;
        } else {
            WORK(t)->seq = D_006E065E;
        }
        NEXT(t)
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (t->layers[0].unk0 > 75.0f) {
            t->act[2]++;
        }
        break;
    case 2:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            NEXT(t)
        }
        break;
    case 3:
        D_0023BF2C = func_0055C030(t, 1.0f);
        if (--t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++;
            t->unkC2E = 0;
            NEXT(t)
        }
        break;
    default:
        if (ENDED(t, 1.0f)) {
            if (*WORK(t)->seq == 0x7FFF) {
                WORK(t)->seq++;
                func_00658520(t);
            } else {
                t->act[2]++;
                NEXT(t)
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006571A0(Thing *t) {
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f13_3;
    f32 var_f13_4;
    u16 *temp_a0;
    u16 *temp_v1_2;
    u16 *temp_v1_3;
    u16 *temp_v1_4;
    u16 *temp_v1_5;
    u16 *temp_v1_7;
    u16 *temp_v1_8;
    u16 *temp_v1_9;
    u16 *var_v0;
    u16 temp_a1;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u16 temp_v0_4;

    switch (t->act[2]) {
    case 0xFF:
        t->unk10 = func_00603260(t, t->unkC2A);
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = (DrawObjFull *)func_00605D80(t);
        t->unk11C = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        D_0023BF30 = 0;
        while (D_0023BF30 < (s32)t->anims->per) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
            D_0023BF30 += 1;
        }
        t->pushB.unk2[0xE] = t->unkB1F;
        if (t->unkB1F == 1) {
            var_v0 = D_006E0650;
        } else {
            var_v0 = D_006E065E;
        }
        FIELD(t, u16 *, 0xD24) = var_v0;
        temp_v1_2 = FIELD(t, u16 *, 0xD24);
        FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_2 + 2);
        temp_v1_3 = FIELD(t, u16 *, 0xD24);
        FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_3 + 2);
        temp_v0 = *temp_v1_3;
        if ((s32)temp_v0 >= 0) {
            var_f13 = (f32)temp_v0;
        } else {
            var_f13 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
        }
        func_00658760(t, *temp_v1_2 & 0xFFFF, 0, 0.0f, var_f13);
        func_0055C4B0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 <= 75.0f)) {
            t->act[2] += 1;
        }
        break;
    case 2:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            temp_v1_4 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_4 + 2);
            t->act[2] += 1;
            temp_v1_5 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_5 + 2);
            temp_v0_2 = *temp_v1_5;
            if ((s32)temp_v0_2 >= 0) {
                var_f13_2 = (f32)temp_v0_2;
            } else {
                var_f13_2 = 2.0f * (f32)((temp_v0_2 >> 1) | (temp_v0_2 & 1));
            }
            func_00658760(t, *temp_v1_4 & 0xFFFF, 0, 0.0f, var_f13_2);
            func_0055C4B0(t);
        }
        break;
    case 3:
        D_0023BF2C = func_0055C030(t, 1.0f);
        t->unk10--;
        if ((t->unk10 <= 0) && (D_0023BF2C > 0)) {
            t->act[2] += 1;
            t->unkC2E = 0;
            temp_v1_7 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_7 + 2);
            temp_v1_8 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_8 + 2);
            temp_v0_3 = *temp_v1_8;
            if ((s32)temp_v0_3 >= 0) {
                var_f13_3 = (f32)temp_v0_3;
            } else {
                var_f13_3 = 2.0f * (f32)((temp_v0_3 >> 1) | (temp_v0_3 & 1));
            }
            func_00658760(t, *temp_v1_7 & 0xFFFF, 0, 0.0f, var_f13_3);
            func_0055C4B0(t);
        }
        break;
    default:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            temp_a0 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_a0 + 2);
            temp_a1 = *temp_a0;
            if (temp_a1 == 0x7FFF) {
                func_00658520(t);
                return;
            }
            t->act[2] += 1;
            temp_v1_9 = FIELD(t, u16 *, 0xD24);
            FIELD(t, u16 *, 0xD24) = (u16 *) ((u8 *)temp_v1_9 + 2);
            temp_v0_4 = *temp_v1_9;
            if ((s32)temp_v0_4 >= 0) {
                var_f13_4 = (f32)temp_v0_4;
            } else {
                var_f13_4 = 2.0f * (f32)((temp_v0_4 >> 1) | (temp_v0_4 & 1));
            }
            func_00658760(t, (s32)temp_a1, 0, 0.0f, var_f13_4);
            func_0055C4B0(t);
        }
        break;
    }
}
#endif
#endif

/* Down on the spot. */
void func_00657550(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00657550(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unk10 = func_00603260(t, t->unkC2A);
        t->unkC36 = 0x11;
        /* fall through */
    case 0:
        WHO_HIT(t);
        if (t->act[2] == 0) {
            func_00659BF0(t);
        }
        t->act[2] = 1;
        ALL_LAYERS(t)
        WORK(t)->seq = D_006E0670;
        NEXT(t)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            NEXT(t)
        }
        break;
    case 2:
        D_0023BF2C = func_0055C030(t, 1.0f);
        if (--t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++;
            if (t->unkC94 & 0x20) {
                WORK(t)->sound = 0x32;
                WORK(t)->soundIn = 20 / D_0023BF7C;
            }
            NEXT(t)
        }
        break;
    default:
        if (ENDED(t, 1.0f)) {
            if (*WORK(t)->seq == 0x7FFF) {
                WORK(t)->seq++;
                func_00658520(t);
            } else {
                t->act[2]++;
                NEXT(t)
            }
        }
        break;
    }
}
#endif

/* Hit while it's down. */
void func_006578A0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_006578A0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FLINCHED(t);
        t->unkC36 = 0x11;
        /* fall through */
    case 0:
        WHO_HIT(t);
        func_00659BF0(t);
        t->act[2] = 1;
        ALL_LAYERS(t)
        if (WORK(t)->side == 1) {
            func_00658760(t, D_0023ACE8[WORK(t)->hits], 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, D_0023ACF0[WORK(t)->hits], 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        D_0023BF2C = func_0055C030(t, 1.0f);
        if (--t->unk10 <= 0) {
            t->act[2]++;
            if (WORK(t)->side == 1) {
                func_00658760(t, 0x15, 0, 0.0f, 7.0f);
            } else {
                func_00658760(t, 0x16, 0, 0.0f, 7.0f);
            }
        }
        break;
    default:
        if (ENDED(t, 1.0f)) {
            func_00658520(t);
        }
        break;
    }
}
#endif

/* Action 4: dead. */
void func_00657A40(Thing *t) {
    t->unk32 = 0xFF;
    HURT(t) |= 1;
    t->unkC94 |= 0x201;
    D_0023BF24 = t->unk11C;
    D_006E0550[t->act[1]](t);
    if (func_0060E050(t) != 0) {
        t->unkC36 = 0x59;
    }
}

#define DIES(t)                             \
    func_00659BF0(t);                       \
    func_006352B0(D_0023BF24);              \
    func_005883A0((void *)1);               \
    t->act[2] = 1;                          \
    t->unkC39 = 0;                          \
    t->hp = -1;                             \
    D_0071A030[t->set].hp = -1;             \
    ALL_LAYERS(t)

void func_00657AC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00657AC0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
        /* fall through */
    case 0:
        DIES(t)
        WORK(t)->side = t->unkB1F;
        if (t->unkB1F == 1) {
            WORK(t)->seq = D_006E0680;
        } else {
            WORK(t)->seq = D_006E0688;
        }
        NEXT(t)
        break;
    case 1:
        if (ENDED(t, 1.0f)) {
            t->act[2]++;
            NEXT(t)
        }
        break;
    default:
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* ... lying already. */
#ifndef VERSION_F2
void func_00657CD0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
        /* fall through */
    case 0:
        DIES(t)
        func_00658760(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        func_0055C030(t, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A04C[];

void func_00657CD0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
    case 0:
        func_00659BF0(t);
        func_006352B0(D_0023BF24);
        t->act[2] = 1;
        t->unkC39 = 0;
        t->hp = -1;
        FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = -1;
        D_0023BF30 = 0;
        while (D_0023BF30 < (s32)t->anims->per) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
            D_0023BF30 += 1;
        }
        func_00658760(t, 0x13, 0, 0.0f, 7.0f);
        break;
    default:
        t->unk54A |= 5;
        func_0055C030(t, 1.0f);
        break;
    }
}
#endif

/* Action 5: after its target: straight, or by the route while something is between them. */
void func_00657DC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00657DC0(Thing *t) {
    if (t->target != NULL) {
        if (func_00579740(t, D_0023BF28->kind) != 0) {
            if (WORK(t)->chasing == 0 || --t->unk10 <= 0) {
                t->unkBD4 = 0.0f;
            }
            if (t->unkBD4 <= 40.0f) {
                t->unkC9A = t->unkC9B;
                t->unkC9B = func_00602A20(t->unkC44, D_0023BF28->unk38, t->pos);
                t->unk10 = 600;
            }
            WORK(t)->chasing = 1;
            D_006E0570[t->act[1]](t);
            return;
        }
        WORK(t)->chasing = 0;
        t->unkC44[0] = D_0023BF28->unk38[0];
        t->unkC44[2] = D_0023BF28->unk38[2];
    }
    D_006E0570[t->act[1]](t);
}
#endif

#define WALK(t)                                         \
    t->act[2] = 1;                                      \
    if (t->act[1] == 0) {                               \
        func_00658760(t, 2, 0, 0.0f, 10.0f);            \
    } else {                                            \
        func_00658760(t, 3, 0, 0.0f, 10.0f);            \
    }

/* (0 walking, 1 fast) turning on the spot first when they are behind it; strikes when near enough. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00657EE0(Thing *t) {
    u32 a;
    u16 rot;
    s8 r;

    if (func_00604000(t, 0xFA) != 0 && func_006035C0(t, D_0023BF28, 0x6388, 190.0f, 0x35) != 0) {
        ACT(t, 2, 0);
        func_0055C030(t, D_0023BF20);
        return;
    }
    if (t->unkBF8[t->unkC26] < 0xFA) {
        func_00658520(t);
        t->unkC30 = 0;
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x13;
        /* fall through */
    case 0:
        if (func_006055F0(t, t->unkC44, 0x3FFC) == 0) {
            t->act[2] = 2;
            t->unkE = 180 / D_0023BF7C;
            a = func_00346C50(t->pos, t->unkC44) & 0xFFFF;
            rot = t->rot[1];
            if (a < rot) {
                a += 0x10000;
            }
            a -= rot;
            if (a > 0x8000) {
                a -= 0x8000;
                if (a > 0x5550) {
                    t->unk9A = -(65536.0f * ((f32)a / (f32)0x5555) / 360.0f * (f32)D_0023BF7C);
                } else {
                    t->unk9A = -(D_0023BF7C * 0xB6);
                }
                func_00658760(t, 4, 0, 0.0f, 10.0f);
            } else {
                if (a > 0x5550) {
                    t->unk9A = 65536.0f * ((f32)a / (f32)0x5555) / 360.0f * (f32)D_0023BF7C;
                } else {
                    t->unk9A = D_0023BF7C * 0xB6;
                }
                func_00658760(t, 5, 0, 0.0f, 10.0f);
            }
            return;
        }
        WALK(t)
        break;
    case 1:
        if (t->act[1] == 0) {
            func_006567C0(t, 2);
        } else {
            func_006567C0(t, 3);
        }
        r = func_0055C030(t, D_0023BF20);
        if (--t->unkC <= 0 && r > 0) {
            func_00659AE0(t);
        }
        break;
    case 2:
        func_0055C030(t, D_0023BF20);
        t->rot[1] += t->unk9A;
        if (t->layers[0].unk0 < t->layers[0].unk4) {
            if (func_006055F0(t, t->unkC44, 0x71C) != 0 || --t->unkE <= 0) {
                WALK(t)
            }
        } else {
            WALK(t)
        }
        return;
    }
    if (t->padC83 != 0) {
        t->rot[1] += func_00605690(t, t->unkC44, t->unkBDC, 0xE38, 0);
    } else {
        t->rot[1] += func_00605690(t, t->unkC44, t->unkBDA, 0x6AA4, t->unkC84);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00657EE0(Thing *t) {
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f2_2;
    s16 temp_v1_4;
    s16 var_v1;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_v1_3;
    u16 temp_v1_2;
    u32 temp_a0;
    u32 temp_v0;

    u32 var_a0;

    if ((func_00604000(t, 0xFA) != 0) && (func_006035C0(t, D_0023BF28, 0x6388, 190.0f, 0x35) != 0)) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        func_0055C030(t, D_0023BF20);
        return;
    }
    if (t->unkBF8[t->unkC26] < 0xFA) {
        func_00658520(t);
        t->unkC30 = 0;
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x13;
    case 0:
        if (func_006055F0(t, t->unkC44, 0x3FFC) == 0) {
            t->act[2] = 2;
            t->unkE = (s16)(0xB4 / (s32)D_0023BF7C);
            temp_v1_2 = (u16)t->rot[1];
            var_a0 = func_00346C50(t->pos, t->unkC44) & 0xFFFF;
            if (var_a0 < temp_v1_2) {
                var_a0 += 0x10000;
            }
            temp_a0 = var_a0 - temp_v1_2;
            if (temp_a0 >= 0x8001) {
                temp_v0 = temp_a0 - 0x8000;
                if (temp_v0 >= 0x5551) {
                    if ((s32)temp_v0 >= 0) {
                        var_f2 = (f32)temp_v0;
                    } else {
                        var_f2 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
                    }
                    if ((s32)D_0023BF7C >= 0) {
                        var_f0 = (f32)D_0023BF7C;
                    } else {
                        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                    }
                    var_v0 = (s32) -(((65536.0f * (var_f2 / (f32)0x5555)) / 360.0f) * var_f0);
                } else {
                    var_v0 = -(D_0023BF7C * 0xB6);
                }
                t->unk9A = (s16)var_v0;
                func_00658760(t, 4, 0, 0.0f, 10.0f);
            } else {
                if (temp_a0 >= 0x5551) {
                    if ((s32)temp_a0 >= 0) {
                        var_f2_2 = (f32)temp_a0;
                    } else {
                        var_f2_2 = 2.0f * (f32)((temp_a0 >> 1) | (temp_a0 & 1));
                    }
                    if ((s32)D_0023BF7C >= 0) {
                        var_f0_2 = (f32)D_0023BF7C;
                    } else {
                        var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                    }
                    var_v0_2 = (s32)(((65536.0f * (var_f2_2 / (f32)0x5555)) / 360.0f) * var_f0_2);
                } else {
                    var_v0_2 = D_0023BF7C * 0xB6;
                }
                t->unk9A = (s16)var_v0_2;
                func_00658760(t, 5, 0, 0.0f, 10.0f);
            }
            return;
        }
        t->act[2] = 1;
        if (t->act[1] == 0) {
            func_00658760(t, 2, 0, 0.0f, 10.0f);
        } else {
            func_00658760(t, 3, 0, 0.0f, 10.0f);
        }
    default:
        if ((s8)t->padC83 != 0) {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDC, 0xE38, 0);
        } else {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0x6AA4, t->unkC84);
        }
        t->rot[1] = var_v1;
        break;
    case 1:
        if (t->act[1] == 0) {
            func_006567C0(t, 2);
        } else {
            func_006567C0(t, 3);
        }
        temp_v1_3 = (s64)func_0055C030(t, D_0023BF20) << 0x38;
        t->unkC--;
        if ((((s16)(t->unkC)) <= 0) && (((s8)((temp_v1_3 >> 0x38))) > 0)) {
            func_00659AE0(t);
        }
        if ((s8)t->padC83 != 0) {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDC, 0xE38, 0);
        } else {
            var_v1 = t->rot[1] + func_00605690(t, t->unkC44, (s32)t->unkBDA, 0x6AA4, t->unkC84);
        }
        t->rot[1] = var_v1;
        break;
    case 2:
        func_0055C030(t, D_0023BF20);
        t->rot[1] += t->unk9A;
        if (t->layers[0].unk0 < t->layers[0].unk4) {
            if ((func_006055F0(t, t->unkC44, 0x71C) == 0) || (temp_v1_4 = t->unkE - 1, t->unkE = temp_v1_4, (((s16)(temp_v1_4)) <= 0))) {
                t->act[2] = 1;
                if (t->act[1] == 0) {
                    func_00658760(t, 2, 0, 0.0f, 10.0f);
                } else {
                    func_00658760(t, 3, 0, 0.0f, 10.0f);
                }
                return;
            }
        } else {
            t->act[2] = 1;
            if (t->act[1] == 0) {
                func_00658760(t, 2, 0, 0.0f, 10.0f);
            } else {
                func_00658760(t, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}
#endif
#endif

/* The same, swiping. */
void func_00658420(Thing *t) {
    u8 blend;

    switch (t->act[3]) {
    case 0xFF:
    case 0:
        blend = func_00656B10(t);
        if (blend != 0) {
            t->act[3]++;
            HURT(t) = 0;
            func_00658760(t, 8, 0, 0.0f, (f32)blend);
        }
        break;
    case 1:
        if (--t->unkC <= 0 && !(t->layers[0].unk0 < t->layers[0].unk4)) {
            func_00659AE0(t);
        }
        break;
    }
    func_00657EE0(t);
}

/* Back to its plan (or, angry, after its target). */
#ifdef NON_MATCHING   /* first draft */
void func_00658520(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->unkC2E = 0;
    HURT(t) |= 1;
    HIT_AREAS(t);
    WORK(t)->chasing = 0;
    if (t->unkC30 != 0) {
        func_00659AE0(t);
        return;
    }
    func_006050D0(t);
    WORK(t)->at = 6;
    func_00659930(t);
    WORK(t)->look = 1;
}
#endif

/* Moved by its motion. */
#ifdef NON_MATCHING   /* first draft */
void func_00658630(Thing *t) {
    f32 m[16];
    f32 s[16];

    func_0018F7C0(m);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_00340310(0, t->rot[1], 0, m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    }
    if (!(t->unk54A & 8)) {
        func_0018F830(t->scale[0], 1.0f, t->scale[2], s);
        func_00190DB0(m, s);
    }
    t->unk54A &= ~8;
    func_001913A0(t->unkC0, &FIELD(t, f32, 0x4E4), m);
    t->unkC0[0] *= t->unkF0;
    t->unkC0[1] *= t->unkF0;
    t->unkC0[2] *= t->unkF0;
    t->pos[0] += t->unkC0[0];
    t->pos[1] += t->unkC0[1];
    t->pos[2] += t->unkC0[2];
}
#endif

/* Starts motion on its layers but those set leaves out. */
#ifdef NON_MATCHING   /* first draft */
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
        t->layers[D_0023BF30].unk10[0xB] = D_006E0690[set][D_0023BF30];
    }
    func_006030A0(t, motion, (u32)blend, start);
    func_0055C4E0(t);
}
#endif

/* Part i swells and shrinks: over and over, or (once) as it drops a small one. */
#ifdef NON_MATCHING   /* first draft */
void func_00658830(Thing *t, u8 i) {
    Swell *w = &D_00710100[i];
    s32 k;

    switch (w->step) {
    case 0:
        w->step++;
        w->set = w->once != 0 ? 0xC : D_006E06A0[i].set;
        w->bone = D_006E06A0[i].bone;
        w->to[0] = 1.0f;
        w->to[1] = 1.0f;
        w->to[2] = 1.0f;
        if (w->once != 0) {
            w->n[0] = 1;
        } else {
            func_001ADEF0(1);
            w->n[0] = D_006E06D0[i];
        }
        break;
    case 1:
        if (--w->n[0] <= 0) {
            w->step++;
            for (k = 0; k < 3; k++) {
                w->key[k] = D_006DF170[w->set + k];
                w->n[k] = 1;
            }
        }
        break;
    case 2:
        for (k = 0; k < 3; k++) {
            if (--w->n[k] > 0) {
                w->cur[k] += w->inc[k];
                continue;
            }
            w->n[k] = w->key[k]->n;
            w->cur[k] = w->to[k];
            w->to[k] = w->key[k]->v;
            w->inc[k] = (w->key[k]->v - w->cur[k]) / (f32)w->key[k]->n;
            if (w->key[k]->end == -1) {
                if (w->once != 0) {
                    w->once = 0;
                    w->step = 0;
                    break;
                }
                w->key[k] = D_006DF170[w->set + k];
                break;
            }
            w->key[k]++;
        }
        func_0018F9F0(BONE(t, w->bone) + 16, w->cur);
        break;
    }
}
#endif

/* The pushes on its bones: each off by its table, turned the way the hit came, then back. */
#ifdef NON_MATCHING   /* first draft */
void func_00659040(Thing *t) {
    f32 m[16];
    f32 v[4];
    BossPush *p;
    f32 x;
    f32 z;
    s32 i;

    for (i = 0; i < 2; i++) {
        p = &WORK(t)->push[i];
        switch (p->step) {
        case 0:
            return;
        case 1:
            if (--p->wait == 0) {
                p->step++;
            }
            break;
        case 2:
            func_00190E00(m, t->mtx);
            func_001913A0(v, &FIELD(t, f32, 0x12C), m);
            p->step++;
            x = v[0];
            z = v[2];
            if (x < 0.0f) {
                x *= -1.0f;
            }
            if (z < 0.0f) {
                z *= -1.0f;
            }
            p->v[0] = D_006E0580[p->def].v[0];
            p->v[1] = D_006E0580[p->def].v[1];
            if (x > z) {
                p->v[0] = (f32)p->v[0] * v[0];
                p->v[1] = (f32)p->v[1] * v[2];
            } else {
                p->v[1] = (f32)p->v[1] * v[0];
                p->v[0] = (f32)p->v[0] * v[2];
            }
            p->back[0] = -(p->v[0] / D_006E0580[p->def].n);
            p->back[1] = -(p->v[1] / D_006E0580[p->def].n);
            p->back[0] /= (s16)D_0023BF7C;
            p->back[1] /= (s16)D_0023BF7C;
            break;
        case 3:
            p->v[0] += p->back[0];
            p->v[1] += p->back[1];
            if (p->back[0] > 0 ? p->v[0] >= 0 : p->v[0] <= 0) {
                p->v[0] = 0;
            }
            if (p->back[1] > 0 ? p->v[1] >= 0 : p->v[1] <= 0) {
                p->v[1] = 0;
            }
            if (p->v[0] == 0 && p->v[1] == 0) {
                p->step = 0;
                return;
            }
            break;
        }
        func_0055C450(t, p->def, p);
    }
}
#endif

#define FLINCH(t)                                                               \
    FLINCHED(t);                                                                \
    if (t->unkB1F == 1) {                                                       \
        func_00658760(t, D_0023ACD8[WORK(t)->hits], 1, 0.0f, 0.0f);             \
    } else {                                                                    \
        func_00658760(t, D_0023ACE0[WORK(t)->hits], 1, 0.0f, 0.0f);             \
    }

/* A flinch another console told of. */
#ifdef NON_MATCHING   /* first draft */
void func_00659410(Thing *t) {
    if (t->unkD2C != 0) {
        if (func_00659FB0(t) != 0) {
            func_00659BF0(t);
            FLINCH(t)
        }
    }
    t->unkD2C = 0;
}
#endif

/* It was hit: how it takes it. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006594D0(Thing *t) {
    u32 a;
    s8 r;

    t->padD2D[0] = 0;
    D_0023BF24 = (DrawObjFull *)func_00605D80(t);
    t->unk11C = D_0023BF24;
    if (FIELD(t, u8, 0x148) == 0) {
        a = func_006038B0(t, (u8 *)D_0023BF24);
    } else {
        a = func_00603900(t, (u8 *)D_0023BF24);
    }
    if (a > 0x8000) {
        t->unkB1F = 2;
    } else {
        t->unkB1F = 1;
    }
    if (FIELD(t, u8, 0x13E) == 2) {
        FIELD(t, s32, 0x138) *= 2;
    }
    r = func_0060F0C0(t, (u8 *)D_0023BF24, 1000);
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x1D);
    D_0071A030[t->set].hp = t->hp;
    func_00543570(t, 0, 6, 6, 0);
    func_006352F0((u8 *)D_0023BF24);
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (func_0060EF30(t) != 0 && FIELD(t, u8, 0x13C) == 0x7F) {
        func_005758E0(t);
    }
    if (r == 1) {
        t->unk32 = 0xFF;
        D_0023BF2C = func_006598D0(t);
        t->act[0] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (D_0023BF2C != 0) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
        return;
    }
    if (FIELD(t, u8, 0x13C) == 0x7F) {
        HURT(t) |= 1;
        ACT(t, 3, 2);
        return;
    }
    if (func_0060EF30(t) != 0) {
        if (FIELD(t, u8, 0x148) == 0 && FIELD(t, u8, 0x13E) == 2) {
            t->unkC2E = 1000;
            r = 2;
            WORK(t)->sound = 3;
            WORK(t)->soundIn = 2 / D_0023BF7C;
            t->target = D_0023BF24;
            t->unkC26 = D_0023BF24->kind;
            t->unkC30 = func_0060DF00(t);
            t->unkBF8[t->unkC26] = 0x1FFF;
        }
        if (FIELD(t, u8, 0x13E) == 1 && (func_001ADEF0(1) & 0xF) < 4) {
            ACT(t, 3, 5);
            WORK(t)->flags |= 1;
            return;
        }
    }
    if (t->act[0] == 3) {
        if (func_006598D0(t) != 0) {
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (t->act[1] != 0) {
            func_005777B0(D_0023ACF8, WORK(t));
            return;
        }
    }
    switch (FIELD(t, u8, 0x140)) {
    case 1:
        HURT(t) |= 1;
        t->act[0] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (r == 2) {
            t->act[1] = 3;
            t->unkC2E = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        HURT(t) |= 1;
        ACT(t, 3, 2);
        break;
    default:
        if (r == 2) {
            ACT(t, 3, 3);
            t->unkC2E = 0;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006594D0(Thing *t) {
    s64 var_a0;
    s64 var_s0;
    u16 temp_a0;
    u32 var_v0;

    u8 var_v0_2;

    t->padD2D[0] = 0;
    D_0023BF24 = (DrawObjFull *)func_00605D80(t);
    t->unk11C = D_0023BF24;
    if (t->pad143[5] == 0) {
        var_v0 = func_006038B0(t, (u8 *) D_0023BF24);
    } else {
        var_v0 = func_00603900(t, (u8 *) D_0023BF24);
    }
    if (var_v0 >= 0x8001) {
        var_v0_2 = 2;
    } else {
        var_v0_2 = 1;
    }
    t->unkB1F = var_v0_2;
    if (t->pad120[0x1E] == 2) {
        FIELD(t, s32, 0x138) = (s32)(FIELD(t, s32, 0x138) * 2);
    }
    var_s0 = (s8)(func_0060F0C0(t, (u8 *)D_0023BF24, 0x3E8));
    D_006F74F0[t->pad140[1]](t, 0x1D);
    FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = t->hp;
    func_006352F0((u8 *)D_0023BF24);
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    func_0060EF30(t);
    if ((s8)var_s0 == 1) {
        t->unk32 = 0xFF;
        D_0023BF2C = func_006598D0(t);
        t->act[0] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (D_0023BF2C != 0) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
        return;
    }
    if (t->pad120[0x1C] == 0x7F) {
        t->parts[0x21] |= 1;
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (func_0060EF30(t) != 0) {
        if (t->pad143[5] == 0) {
            if (t->pad120[0x1E] == 2) {
                t->unkC2E = 0x3E8;
                var_s0 = (s8)(2);
                FIELD(t, s32, 0xD20) = 3;
                FIELD(t, s16, 0xD2C) = (s16)(2 / (s32)D_0023BF7C);
                t->target = D_0023BF24;
                t->unkC26 = D_0023BF24->kind;
                t->unkC30 = func_0060DF00(t);
                t->unkBF8[t->unkC26] = 0x1FFF;
            }
        }
        if (!(func_006598D0(t) & 0xFF)) {
            temp_a0 = (u16)t->layers[0].frame;
            if ((temp_a0 != 0x143) && (temp_a0 != 0x13C) && (t->pad120[0x1E] == 1) && ((func_001ADEF0(1) & 0xFFFF & 0xF) < 4)) {
                t->act[0] = 3;
                t->act[1] = 5;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->unkD1C[5] |= 1;
                return;
            }
        }
        goto block_26;
    }
block_26:
    switch (t->act[0]) {
    case 3:
        if (func_006598D0(t) != 0) {
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (t->act[1] != 0) {
            func_005777B0(D_0023ACF8, &t->padCD0[8]);
            return;
        }
    default:
    case 2:
        var_a0 = (s64)var_s0 << 0x38;
        switch (t->pad140[0]) {
        case 1:
            t->parts[0x21] |= 1;
            t->act[0] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            if ((s8)var_s0 == 2) {
                t->act[1] = 3;
                t->unkC2E = 0;
                return;
            }
            t->act[1] = 1;
            break;
        case 2:
            t->parts[0x21] |= 1;
            t->act[0] = 3;
            t->act[1] = 2;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            break;
        default:
            var_a0 = (s64)var_s0 << 0x38;
        case 0:
            if ((var_a0 >> 0x38) == 2) {
                t->act[0] = 3;
                t->act[1] = 3;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                t->unkC2E = 0;
                return;
            }
            break;
        }
        break;
    }
}
#endif
#endif

/* Whether it is lying. */
s32 func_006598D0(Thing *t) {
    if (t->act[1] == 2 && (t->act[2] == 2 || t->act[2] == 3)) {
        return 1;
    }
    if (t->act[1] == 4 && t->act[2] < 2) {
        return 1;
    }
    return 0;
}

/* On to the next of its plan (a swipe only as often as its health says). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00659930(Thing *t) {
    u8 chance;

    if (func_00656040(t) != 0) {
        return;
    }
    ACT(t, 1, D_006E0710[WORK(t)->plan][WORK(t)->at]);
    t->unkC = D_0070BF30[func_001ADEF0(1) & 7];
    t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
    func_00659A50(t);
    chance = func_00659F10(t);
    while (t->act[1] == 5 || t->act[1] == 6) {
        if ((func_001ADEF0(1) & 0xFFFF) % 100 < chance) {
            break;
        }
        func_00659A50(t);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005A36E0(DrawObjFull *o);

void func_00659930(Thing *t) {
    s32 temp_s1;

    if (func_005A36E0((DrawObjFull *) t) == 0) {
        t->act[0] = 1;
        t->act[1] = D_006E0710[t->unkD1C[7]][t->unkD1C[8]];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkC = (s16)D_0070BF30[func_001ADEF0(1) & 0xFFFF & 7];
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        func_00659A50(t);
        temp_s1 = func_00659F10(t) & 0xFF;
        while (((t->act[1] == 5) || (t->act[1] == 6)) && (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) >= temp_s1)) {
            func_00659A50(t);
        }
    }
}
#endif
#endif

/* A new plan when this one is over. */
#ifdef NON_MATCHING   /* first draft */
void func_00659A50(Thing *t) {
    if (t->act[1] == 0xFF) {
        WORK(t)->plan = func_001ADEF0(1) & 3;
        WORK(t)->at = 0;
        t->act[1] = D_006E0710[WORK(t)->plan][0];
    }
    WORK(t)->at++;
    if (WORK(t)->at < 5) {
        WORK(t)->at = 0;
    }
}
#endif

/* The next of its plan to get someone. */
#ifdef NON_MATCHING   /* first draft */
void func_00659AE0(Thing *t) {
    ACT(t, 5, D_006E0730[WORK(t)->plan][WORK(t)->at]);
    if (t->act[1] == 0xFF) {
        WORK(t)->plan = func_001ADEF0(1) & 3;
        WORK(t)->at = 0;
        t->act[1] = D_006E0730[WORK(t)->plan][0];
    }
    WORK(t)->at++;
    if (WORK(t)->at < 6) {
        WORK(t)->at = 0;
    }
    t->unkC = D_0070BF30[func_001ADEF0(1) & 7];
    t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
}
#endif

/* The wound. */
#ifndef VERSION_F2
void func_00659BF0(Thing *t) {
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x1D);
    func_00543570(t, 0, 6, 6, 0);
    func_006352F0((u8 *)D_0023BF24);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00659BF0(Thing *t) {
    D_006F74F0[t->pad140[1]](t, 0x1D);
    func_006352F0((u8 *)D_0023BF24);
}
#endif

/* What its flags ask for. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00659C50(Thing *t) {
    s16 ang[4];
    u8 sac;

    if (WORK(t)->flags & 1) {
        func_00552680(t, t->mtx, BONE(t, 0x3B) + 12, t->rot, 6, 0);
        WORK(t)->sound = 2;
        WORK(t)->soundIn = 2 / D_0023BF7C;
        WORK(t)->flags ^= 1;
        if (WORK(t)->flags == 0) {
            return;
        }
    }
    if (WORK(t)->flags & 2) {
        FLINCH(t)
        WORK(t)->flags ^= 2;
        if (WORK(t)->flags == 0) {
            return;
        }
    }
    if (WORK(t)->flags & 4) {
        sac = D_0023AD08[WORK(t)->sac];
        D_00710100[sac].once = 1;
        D_00710100[sac].step = 0;
        func_00346CD0(ang, D_00476DD0[WORK(t)->who].unk38, t->pos);
        WORK(t)->dropIn = 28;
        WORK(t)->puffIn = 28;
        WORK(t)->look = 90;
        WORK(t)->flags ^= 4;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00659C50(Thing *t) {
    u8 frame[0x30];
    s32 temp_a4;

    u8 temp_v1;

    if (!(t->unkD1C[5] & 1) || (func_00552680(t, t->mtx, (f32 *)(FIELD(t->model, s32, 0x90C) + 0x30), t->rot, 2, 0), FIELD(t, s32, 0xD20) = 2, FIELD(t, s16, 0xD2C) = (s16)(2 / (s32)D_0023BF7C), temp_v1 = t->unkD1C[5] ^ 1, t->unkD1C[5] = temp_v1, ((temp_v1 & 0xFF) != 0))) {
        if (t->unkD1C[5] & 2) {
            t->unkD1C[0xB] += 1;
            t->unkD1C[0xB] &= 7;
            if (t->unkB1F == 1) {
                func_00658760(t, (s32)D_0023ACD8[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
            } else {
                func_00658760(t, (s32)D_0023ACE0[t->unkD1C[0xB]], 1, 0.0f, 0.0f);
            }
            t->unkD1C[5] = t->unkD1C[5] ^ 2;
            if (t->unkD1C[5] & 0xFF) {
                goto block_7;
            }
        } else {
block_7:
            if (t->unkD1C[5] & 4) {
                temp_a4 = D_0023AD08[t->unkD1C[9]] * 0x3C;
                FIELD((D_00710106 + temp_a4), s8, 0) = 1;
                FIELD((D_00710107 + temp_a4), s8, 0) = 0;
                func_00346CD0((s16 *)(frame + 0x28), D_00476DD0[t->unkD1C[0xA]].unk38, t->pos);
                t->unkD1C[0xD] = 0x1C;
                t->unkD1C[0xE] = 0x1C;
                FIELD(t, s16, 0xD2A) = 0x5A;
                t->unkD1C[5] ^= 4;
            }
        }
    }
}
#endif
#endif

/* Someone behind it (every so often): a small one for them; who, or -1. */
#ifdef NON_MATCHING   /* first draft */
s8 func_00659E20(Thing *t) {
    DrawObjFull *o;

    if (WORK(t)->look > 0) {
        WORK(t)->look--;
        return -1;
    }
    t->rot[1] ^= -0x8000;
    for (D_0023BF30 = 0, o = D_00476DD0; D_0023BF30 < 4; D_0023BF30++, o++) {
        if (func_006035C0(t, o, 0x5550, 500.0f, 0x35) != 0) {
            WORK(t)->wait = 1;
            WORK(t)->look = 180;
            WORK(t)->who = D_0023BF30;
            t->rot[1] ^= -0x8000;
            return D_0023BF30;
        }
    }
    t->rot[1] ^= -0x8000;
    return -1;
}
#endif

/* How often (%) it swipes, by its health. */
u8 func_00659F10(Thing *t) {
    s8 left = (u32)(t->hp * 100) / (u32)t->maxHp;

    for (D_0023BF30 = 0; D_0023BF30 < 3; D_0023BF30++) {
        left -= D_0023AD10[D_0023BF30].below;
        if (left <= 0) {
            return D_0023AD10[D_0023BF30].chance;
        }
    }
    return D_0023AD10[D_0023BF30].chance;
}

/* Whether it stands or looks about. */
s32 func_00659FB0(Thing *t) {
    if (D_006DF5F0[0] == MOTION(t)) {
        return 1;
    }
    return D_006DF5F0[3] == MOTION(t);
}

/* (Online) tells the others. */
void func_00659FE0(Thing *t) {
    if (func_001AF510() == 1) {
        func_00576690(t, t->unkC36);
    }
}

/* Whether to pull it to where the others have it. */
s32 func_0065A020(Thing *t) {
    f32 d;

    if (func_0065A0C0(t) != 0) {
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        d = func_00191690(t->pull.step);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (!(d < 500.0f)) {
            return 0;
        }
        if (d <= 200.0f) {
            t->pull.walk = 0;
        } else {
            t->pull.walk = 1;
        }
        return 1;
    }
    return 0;
}

s32 func_0065A0C0(Thing *t) {
    return 0;
}

void func_0065A0D0(Thing *t) {
    t->act[0] = 6;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Action 6: pulled there. */
void func_0065A0F0(Thing *t) {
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
            func_00658760(t, 3, 0, 0.0f, 10.0f);
            func_0055C4E0(t);
        } else {
            func_00658760(t, 2, 0, 0.0f, 10.0f);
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

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"

/* GAME.BIN: what steps leave behind: prints in scenario 0x23's snow, splashes in water. */

extern u8 D_006DE480[];         /* the draw list of each effect */
extern u8 D_00343030[];         /* (their usual drawing) */
extern u32 D_0048ADD0[];
extern f32 D_0070E4C0[];        /* a character's height when it last stood */

f32 func_00191950(u32 a);
void func_0018F7C0(f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_001B6FD0(f32 *pos, s32 id);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00560400(s32 unused, void **out, s32 n);
void func_005BA250(Obj250L *p);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s32 func_00620530(Obj250L *p);
Obj250L *func_00620B70(s16 id);
void func_00620C50(Obj250L *p, void *def, void *parts, s32 mask);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
s32 func_00621060(Obj250L *p, void *e, s32 n, s32 flags);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);

/* v turned by heading a. */
void func_006215A0(f32 *v, s32 a) {
    f32 m[16];

    func_0018F7C0(m);
    func_0018FB70(func_00191950(a & 0xFFFF), m);
    func_00191410(v, m);
}

/* ---- prints in the snow ---- */

extern s8 D_006D8190[];         /* by room: how deep it is (0: none) */

void func_005B9110(Obj250L *p);
void func_005B9250(Obj250L *p);

#define DEPTH ((f32)D_006D8190[D_00306590.unk1C])

/* A foot (b & 0x80 walking, else running; 1 left, 2 right) comes down. */
void func_005B8FB0(DrawObjFull *o, s32 b);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005B8FB0(DrawObjFull *o, s32 b) {
    Obj250L *p;
    void *def[2];
    u8 part;

    if ((b & 0x40) || (D_0048ADD0[0] & 0x40000) || DEPTH == 0.0f || o == NULL) {
        return;
    }
    p = func_00620B70(0x23);
    if (p == NULL) {
        return;
    }
    if (b & 0x80) {
        p->unk5 = 0;
        part = b == 0x81 ? 5 : 8;
    } else {
        p->unk5 = 1;
        part = b == 0x41 ? 5 : 8;
    }
    p->kind = 0x10;
    p->unk1 = 0;
    p->update = func_005B9110;
    p->draw = D_00343030;
    p->unk4 = part;
    p->mtx = &p->unk50;
    p->flags = 0x1A593;
    p->target = o;
    func_00621600(p, 0x23, 0);
    func_00560400((s32)p, def, (u16)p->unk206);
    func_00620C50(p, def[0], def[1], -1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_003463B0[];

void func_005B8FB0(DrawObjFull *o, s32 b) {
    u8 frame[0x50];
    Obj250L *temp_v0;

    s32 var_v0;

    if (!(b & 0x40) && (o != NULL)) {
        temp_v0 = func_00620B70(0x23);
        if (temp_v0 != NULL) {
            if (b & 0x80) {
                temp_v0->unk5 = 0;
                if (b == 0x81) {
                    var_v0 = 5;
                } else {
                    var_v0 = 8;
                }
            } else {
                temp_v0->unk5 = 1;
                if (b == 0x41) {
                    var_v0 = 5;
                } else {
                    var_v0 = 8;
                }
            }
            temp_v0->kind = 0x10;
            temp_v0->unk1 = 0;
            temp_v0->update = func_005B9110;
            temp_v0->draw = F2_D_003463B0;
            temp_v0->unk4 = var_v0 & 0xFF;
            temp_v0->mtx = &temp_v0->unk50;
            temp_v0->flags = 0x1A593;
            temp_v0->target = o;
            func_00621600(temp_v0, 0x23, 0);
            func_00560400((s32)temp_v0, (void **)(frame + 0x48), (s32)(u16)temp_v0->unk206);
            func_00620C50(temp_v0, (EffectDef *) FIELD(frame, u8 *, 0x48), (EffectPartDef *)FIELD(frame, s32, 0x4C), -1);
        }
    }
}
#endif
#endif

extern void (*D_006D81B8[])(Obj250L *p);

void func_005B9110(Obj250L *p) {
    D_006D81B8[p->unk8[0]](p);
}

/* Shown while there is snow in the room (step 1), else done (2); how deep it is. */
f32 func_005B9320(Obj250L *p) {
    f32 depth = D_006D8190[D_00306590.unk1C];

    if (D_00306590.unk1A != 0x23 || (D_0048ADD0[0] & 0x40000) || depth == 0.0f) {
        p->unk1 = 0;
        p->unk8[0] = 2;
    } else {
        p->unk1 = 1;
        p->unk8[0] = 1;
    }
    return depth;
}

extern Vec3 D_006D81C8;         /* the print's place from the foot */

#ifndef VERSION_F2
void func_005B9130(Obj250L *p) {
    Vec3 v = D_006D81C8;
    f32 depth;
    DrawObjFull *o;
    f32 **parts;

    depth = func_005B9320(p);
    if (p->unk5 == 1) {
        p->unk23E = 2;
        p->rot[1] = -0x8000;
        v.z = -10.0f;
    }
    o = p->target;
    parts = (f32 **)(FIELD(o, u8 *, 0x34) + 0x820);
    func_0018F7C0((f32 *)&p->unk50);
    func_00340210(0, o->unk92, 0, &p->unk50);
    func_006215A0(&v.x, o->unk92);
    FIELD(p, f32, 0x80) = v.x + parts[p->unk4][12];
    FIELD(p, f32, 0x84) = o->unk38[1] + depth;
    FIELD(p, f32, 0x88) = v.z + parts[p->unk4][14];
    p->mtx = &p->unk50;
    p->draw = D_00343030;
    func_005B9250(p);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern Vec3 F2_D_0071A340;

void func_005B9130(Obj250L *p) {
    Vec3 v;
    s32 temp_s0;

    u8 *temp_s1;

    FIELD(&v.x, s64, 0) = (s64)FIELD(&F2_D_0071A340, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)F2_D_0071A340.z;
    p->unk1 = 1;
    p->unk8[0] = 1;
    if (p->unk5 == 1) {
        p->unk23E = 2;
        p->rot[1] = -0x8000;
        v.z = -10.0f;
    }
    temp_s1 = p->target;
    temp_s0 = FIELD(temp_s1, s32, 0x34) + 0x820;
    func_0018F7C0(p->unk50.m[0]);
    func_00340210(0, (s32)FIELD(temp_s1, s16, 0x92), 0, &p->unk50);
    func_006215A0(&v.x, (s32)FIELD(temp_s1, s16, 0x92));
    p->unk50.m[3][0] = v.x + FIELD(FIELD((temp_s0 + (p->unk4 * 4)), u8 *, 0), f32, 0x30);
    p->unk50.m[3][1] = 10.0f + FIELD(temp_s1, f32, 0x3C);
    p->unk50.m[3][2] = v.z + FIELD(FIELD((temp_s0 + (p->unk4 * 4)), u8 *, 0), f32, 0x38);
    p->mtx = &p->unk50;
    p->draw = F2_D_003463B0;
    func_005B9250(p);
}
#endif

typedef struct {
    s16 id[16];
    void *part[16];
} PartIds;

void func_005B9250(Obj250L *p) {
    s16 *ids = p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        p->unkF4[i] = func_00621060(p, ((PartIds *)ids)->part[i], ids[i], p->unk23E);
    }
    p->unk10 += 2;
    p->unkE -= 2;
    if (p->unkE < 0) {
        p->unk8[0] = 2;
    }
}

void func_005B92F0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* ---- splashes ---- */

typedef struct {
    s32 id;
    void *update;
} SplashKind;
extern SplashKind D_006D81E0[];

Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at);
void func_005B9890(f32 *at, DrawObjFull *o, u8 part, f32 dx, f32 dz);

#define SPLASH_SIZE(p, s)       \
    (p)->unk23E |= 4;           \
    (p)->unkB4[2] = (s);        \
    (p)->unkB4[1] = (s);        \
    (p)->unkB4[0] = (s);

/* o in the water (at height 0x184): b 1 fell in (bigger from higher up), 0x12 wades. */
void func_005B93D0(DrawObjFull *o, s32 b) {
    f32 at[4];
    f32 y;
    f32 size;
    Obj250L *p;

    if (o == NULL || o->active == 0 || o->visible == 0) {
        return;
    }
    switch (b) {
    case 1:
        at[0] = o->unk38[0];
        y = FIELD(o, f32, 0x184);
        at[1] = y;
        at[2] = o->unk38[2];
        func_005B9890(at, o, 0xFF, 0.0f, 0.0f);
        func_001B6FD0(at, 0x23);
        size = (D_0070E4C0[o->kind] - y) / 100.0f;
        if (size < 1.0f) {
            size = 1.0f;
        } else if (size > 2.0f) {
            size = 2.0f;
        }
        p = func_005B97D0(o, b, at);
        if (p != NULL) {
            SPLASH_SIZE(p, size)
        }
        p = func_005B97D0(o, 4, at);
        if (p != NULL) {
            SPLASH_SIZE(p, size)
        }
        break;
    case 0x12:
        if (FIELD(o, u8, 0x188) == 1) {
            at[0] = o->unk38[0];
            at[1] = FIELD(o, f32, 0x184);
            at[2] = o->unk38[2];
            func_005B9890(at, o, 0xFF, 0.0f, 110.0f);
            func_005B97D0(o, 3, at);
            func_005B97D0(o, 1, at);
        }
        break;
    }
}

/* At pos if there is water; size: its scale (or NULL). */
#ifndef VERSION_F2
void func_005B95C0(f32 *pos, f32 *size, s32 kind) {
    u8 ground;
    f32 at[3];
    Obj250L *p;

    *(Vec3 *)at = *(Vec3 *)pos;
    at[1] = func_005E5B40(at, &ground, 0x81);
    if (ground == 0x81) {
        p = func_005B97D0(NULL, kind, at);
#ifdef PLATFORM_PC
        if (p == NULL) {
            return;             /* no effect free: the PS2 lets the writes to address 0xB4 pass */
        }
#endif
        if (size != NULL) {
            *(Vec3 *)p->unkB4 = *(Vec3 *)size;
            p->unk23E |= 4;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005B95C0(f32 *pos, f32 *size, s32 kind) {
    u8 frame[0x40];
    Vec3 v;

    Obj250L *temp_v0;

    FIELD(&v.x, f32, 0) = FIELD(pos, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(pos, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(pos, f32, 8);
    v.y = func_005E5B40(&v.x, (frame + 0x3F), 0x81);
    if (FIELD(frame, u8, 0x3F) == 0x81) {
        temp_v0 = func_005B97D0(NULL, kind, &v.x);
        if ((temp_v0 != NULL) && (size != NULL)) {
            temp_v0->unkB4[0] = FIELD(size, f32, 0);
            temp_v0->unkB4[1] = FIELD(size, f32, 4);
            temp_v0->unkB4[2] = FIELD(size, f32, 8);
            temp_v0->unk23E |= 4;
        }
    }
}
#endif

/* The same at o's part (and ofs from it); on dry ground too with dry 1. */
void func_005B9670(DrawObjFull *o, s32 part, f32 *ofs, f32 *size, s32 kind, s32 dry);
#ifdef NON_MATCHING   /* registers */
void func_005B9670(DrawObjFull *o, s32 part, f32 *ofs, f32 *size, s32 kind, s32 dry) {
    u8 ground;
    f32 at[3];
    f32 v[3];
    f32 **m = (f32 **)(part * 4 + FIELD(o, s32, 0x34) + 0x820);
    Obj250L *p;

    at[0] = (*m)[12];
    at[1] = (*m)[13];
    at[2] = (*m)[14];
    if (ofs != NULL) {
        func_001913A0(v, *m, ofs);
        at[0] += v[0];
        at[1] += v[1];
        at[2] += v[2];
    }
    if (dry == 0) {
        at[1] = func_005E5B40(at, &ground, 0x81);
    } else {
        at[1] = func_005E5B40(at, &ground, 0xFF);
    }
    if (ground == 0x81 || (dry == 1 && ground != 0xFF)) {
        p = func_005B97D0(NULL, kind, at);
#ifdef PLATFORM_PC
        if (p == NULL) {
            return;             /* no effect free: the PS2 lets the writes to address 0xB4 pass */
        }
#endif
        if (size != NULL) {
            *(Vec3 *)p->unkB4 = *(Vec3 *)size;
            p->unk23E |= 4;
        }
    }
}
#endif

/* Makes one (o's, or nobody's). */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at) {
    s32 id = D_006D81E0[kind].id;
    void *update = D_006D81E0[kind].update;
    f32 *m = o != NULL ? (f32 *)((u8 *)o + 0x50) : NULL;
    Obj250L *p = func_00620DB0(m, at, D_006DE480[id], id, 0, 0x1A193, update);

    if (p != NULL) {
        p->unk4 = kind;
        FIELD(p, f32, 0x88) = 0.0f;
        FIELD(p, f32, 0x84) = 0.0f;
        FIELD(p, f32, 0x80) = 0.0f;
        FIELD(p, f32, 0x8C) = 1.0f;
        p->unk23E = 0;
        p->owner = o;
        func_005BA250(p);
    }
    return p;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0071A350[];
void func_00622660(Obj250L *p);

Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at) {
    Obj250L *temp_v0;

    s32 temp_a3;

    temp_a3 = F2_D_0071A350[kind];
    temp_v0 = func_00620DB0((f32 *) ((o != NULL) ? o->unk50 : NULL), at, (s32)D_006DE480[temp_a3], (s16)temp_a3, 0, 0x1A193, func_00622660);
    if (temp_v0 != NULL) {
        temp_v0->unk4 = (u8)kind;
        temp_v0->unk50.m[3][2] = 0.0f;
        temp_v0->unk50.m[3][1] = 0.0f;
        temp_v0->unk50.m[3][0] = 0.0f;
        temp_v0->unk50.m[3][3] = 1.0f;
        temp_v0->unk23E = 0;
        temp_v0->owner = o;
        func_005BA250(temp_v0);
    }
    return temp_v0;
}
#endif
#endif

/* at goes under o (or its part, but 0xFF), dx, dz further as o faces, a bit above. */
#ifdef NON_MATCHING   /* registers */
void func_005B9890(f32 *at, DrawObjFull *o, u8 part, f32 dx, f32 dz) {
    f32 v[3] = { 0 };
    u8 *m;

    if (dx != 0.0f || dz != 0.0f) {
        v[0] = dx;
        v[1] = 0.0f;
        v[2] = dz;
        func_006215A0(v, o->unk92);
    }
    if (part != 0xFF) {
        m = (u8 *)(part * 4 + FIELD(o, s32, 0x34));
        at[0] = v[0] + FIELD(m, f32 *, 0x820)[12];
        at[2] = v[2] + FIELD(m, f32 *, 0x820)[14];
    } else {
        at[0] = o->unk38[0] + v[0];
        at[2] = o->unk38[2] + v[2];
    }
    at[1] += 3.0f;
}
#endif

/* ---- what our parts do to the water (func_005AF0B0) ---- */

u16 func_001ADEF0(s32 which);
f32 func_00341860(f32 x);
void func_00622660(Obj250L *p);

typedef struct {
    s32 part;
    f32 from;           /* 0x4: from here to there above the water its going through shows */
    f32 to;             /* 0x8 */
    Vec3 size;          /* 0xC */
} WetPart;
extern WetPart D_006D8478[11];
extern u16 D_0048AEAA[];        /* bit 0: there is some */

/* (from the effect's 0x114 on) */
typedef struct {
    Vec3 was[11];       /* 0x00: where each part was */
    s8 rings[11];       /* 0x84: frames until it makes another ring, */
    s8 drops[11];       /* 0x8F: and another splash */
} WetWork;

/* Effect 0x17: rings and splashes where the parts of character `target` go through the surface or along it. */
void func_005B9E50(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_005B9E50(Obj250L *p) {
    WetWork *w = (WetWork *)p->partIds;
    DrawObjFull *o;
    WetPart *e;
    Obj250L *q;
    f32 *m;
    f32 at[3];
    f32 pos[3];
    f32 h, lo, hi, x, z;
    u8 ground;
    s16 turn;
    s32 what;
    s32 i;

    if (p->unk8[0] == 0) {
        if (!(D_0048AEAA[0] & 1)) {
            func_00620530(p);
            return;
        }
        for (i = 0; i < 11; i++) {
            w->drops[i] = 1;
        }
        p->unk8[0] = 1;
    }
    o = p->target;
    if (o->unk1E2 != D_00306590.unk1C || FIELD(o, u8, 0x198) == 0) {
        return;
    }
    *(Vec3 *)at = *(Vec3 *)o->unk38;
    at[1] += 200.0f;
    h = func_005E5B40(at, &ground, 0x81);
    if (ground != 0x81) {
        return;
    }
    e = D_006D8478;
    for (i = 0; i < 11; i++, e++) {
        m = ((f32 **)((u8 *)o->model + 0x820))[e->part];
        *(Vec3 *)at = *(Vec3 *)&m[12];
        lo = h + e->from;
        hi = h + e->to;
        what = 0;
        if (w->rings[i] >= 0) {
            w->rings[i]--;
        }
        if (!(at[1] < lo) && at[1] <= hi) {
            what = 4;
            if (w->rings[i] < 0) {
                what |= 1;
            }
        }
        if (w->drops[i] >= 0) {
            w->drops[i]--;
        }
        if (w->drops[i] < 0) {
            if ((w->was[i].y <= hi && !(at[1] <= hi)) || (!(w->was[i].y < hi) && at[1] < hi)) {
                what |= 2;
            } else if (what & 4) {
                x = at[0] - w->was[i].x;
                z = at[2] - w->was[i].z;
                if (!(func_00341860(x * x + z * z) < 8.0f)) {
                    what |= 2;
                }
            }
        }
        w->was[i] = *(Vec3 *)at;
        if (what & 3) {
            pos[0] = at[0];
            pos[1] = 3.0f + h;
            pos[2] = at[2];
            turn = func_001ADEF0(1);
            if (what & 1) {
                q = func_00620DB0(NULL, pos, D_006DE480[0x36], 0x36, 0, 0x1A193, func_00622660);
                if (q != NULL) {
                    *(Vec3 *)q->unkB4 = e->size;
                    q->unk92 = turn;
                    q->unk23E = 6;
                    func_005BA250(q);
                    w->rings[i] = 10;
                }
            }
            if (what & 2) {
                q = func_00620DB0(NULL, pos, D_006DE480[0x33], 0x33, 0, 0x1A193, func_00622660);
                if (q != NULL) {
                    *(Vec3 *)q->unkB4 = e->size;
                    q->unk23E = 4;
                    func_005BA250(q);
                    w->drops[i] = 15;
                }
            }
        }
    }
}
#endif

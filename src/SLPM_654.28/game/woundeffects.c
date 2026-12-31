#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "room.h"

/* The blood and the like that a wound gives off, by its kind. */

#define FX_FLAGS    0x1A193

extern u8 D_00341EB0[];
extern u8 D_00343030[];
extern u8 D_00363950[];
extern f32 D_00239CBC;
extern f32 D_00239CCC;
extern f32 D_00239CF0;

void func_0018F7C0(f32 *m);
void func_00190ED0(f32 *dst, const f32 *src);
ret_u16 func_001ADEF0(s32 a);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void *func_00543800(void *owner, void *fn);
void func_00547F30(Obj250L *p);
void func_00560400(s32 unused, void **out, s32 n);
void func_005A7B30(void *task);
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
Obj250L *func_00620B70(s16 id);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_006217F0(Obj250L *p);
void func_00621BA0(Obj250L *p);
void func_00622660(Obj250L *p);
void func_00622780(Obj250L *p);
void func_00622D80(Obj250L *p);
u8 *func_00680950(void *def, u8 group);
void *func_00680D00(void *def, u8 group, u8 kind);

void func_005AC7D0(f32 *m, f32 *pos, u8 a);
void func_005ADBA0(Thing *t);
void func_005AF890(Thing *t F2_ARG(s32 third));
void func_006804C0(f32 *pos);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* The wound of thing or player t at pos, turned by m: kind says what comes out of it. */
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
#ifdef NON_MATCHING   /* registers */
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind) {
    f32 v[3];
    Obj250L *p;
    s32 i;

    switch (kind) {
    case 1:
        func_00620DA0(m, pos, 0, 0, -1, FX_FLAGS);
        break;
    case 2:
        p = func_00620DB0(m, pos, 0, 0x66, 0, FX_FLAGS, func_00622660);
        if (p != NULL) {
            p->unk23E = 0x20;
            p->unkEC = 15.0f;
        }
        break;
    case 3:
        func_005AC7D0(m, pos, 0);
        break;
    case 4:
        func_00620DA0(m, pos, 0, 0x84, 0, FX_FLAGS);
        break;
    case 5:
        func_00620DB0(m, pos, 0, 0x78, 0, FX_FLAGS, func_00621BA0);
        break;
    case 6:
        if (t != NULL) {
            func_005ACD50((u8 *)t, m, pos, t->unk142);
        }
        break;
    case 7:
        func_005ADBA0(t);
        break;
    case 8:
        p = func_00620DB0(m, pos, 0, 0x73, 0, FX_FLAGS, func_00622660);
        if (p != NULL) {
            p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = (rnd() % 6 + 10) / 10.0f;
            p->unk23E = 0x24;
            p->unkEC = 15.0f;
        }
        break;
    case 10:
        func_005AF890(t F2_ARG(0));
        break;
    case 12:
        for (i = 0; i < 3; i++) {
            v[0] = pos[0] + (rnd() & 0x1F) - 16.0f;
            v[1] = pos[1] + (rnd() & 0x1F) - 16.0f;
            v[2] = pos[2] + (rnd() & 0x1F) - 16.0f;
            func_00620DA0(m, v, 0, 0, -1, FX_FLAGS);
        }
        break;
    case 11:
        func_00620DA0(m, pos, 0, 0x2A, -1, FX_FLAGS);
        break;
    }
}
#endif

/* One of effect 1 at random, all but its first four parts. */
void func_005AC7D0(f32 *m, f32 *pos, u8 a) {
    void *def[2];
    Obj250L *p;
    EffectDef *d;
    EffectPartDef *parts;

    if ((p = func_00620B70(1)) != NULL) {
        func_00621600(p, 1, -1);
        func_00560400((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->unk0 = 1;
        p->update = func_006217F0;
        p->unk4 = a;
        p->draw = D_00343030;
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
        p->mtx = NULL;
        if (m != NULL) {
            func_00190ED0((f32 *)&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->flags = FX_FLAGS;
        func_00620C50(p, d, parts, -0xF);
    }
}

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

/* An enemy's head comes off: two bursts from its neck, a pool under it and 8 to 11 pieces. */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_005ADBA0(Thing *t) {
    Mat44 m;
    Vec3 v;
    Mat44 **bone;
    Obj250L *p;
    s32 n;

    clear((u8 *)&v, 0xC);
    bone = &FIELD(t->model, Mat44 *, 0x820);
    if (t->kind == 1) {
        n = (D_00357500[t->kind].defs[t->def].unk5 == 1) ? 0xE : 0x14;
    } else {
        n = 2;
    }
    bone += n;
    p = func_00620DA0((f32 *)*bone, &v.x, 0, 0x72, 0, FX_FLAGS);
    if (p != NULL) {
        p->unk4 = 0;
        func_00621770(p, D_00239CF0, 0.0f, 0.0f);
    }
    p = func_00620DA0((f32 *)*bone, &v.x, 0, 0x73, 0, FX_FLAGS);
    if (p != NULL) {
        p->unk4 = 1;
        func_00621770(p, D_00239CF0, 0.0f, 0.0f);
    }
    func_0018F7C0((f32 *)&m);
    func_00340310(0x4000, rnd(), 0, (f32 *)&m);
    v = *(Vec3 *)t->pos;
    v.y += 3.0f;
    p = func_00620DB0((f32 *)&m, &v.x, 0xFFFF, 0x74, 0, FX_FLAGS, func_00622780);
    if (p != NULL) {
        p->unk4 = 2;
        p->unk12 = 300;
        p->unkF0 = D_00239CCC;
        func_00621770(p, D_00239CBC, 0.0f, 0.0f);
    }
    n = (rnd() & 3) + 8;
    do {
        if ((p = func_00620B70(0x75)) != NULL) {
            func_00621600(p, 0x75, 0);
            p->unk0 = 1;
            p->unk1 = 0;
            p->update = func_00547F30;
            p->draw = D_00341EB0;
            p->kind = 0x13;
            *(Vec3 *)p->ofs = FIELD(*bone, Vec3, 0x30);
            p->unkC = rnd() & 3;
            p->mtx = NULL;
            p->flags = 0x8193;
            p->unk1F4 = D_00363950;
            p->unk30 = rnd() & 3;
        }
    } while (--n != 0 && p != NULL);
    func_001B79B0(t, 0xA, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239D7C;
f32 func_005E5B40(const f32 *p, u8 *sub, s32 want);

void func_005ADBA0(Thing *t) {
    u8 frame[0xA0];
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    Obj250L *temp_v0_3;
    Obj250L *temp_v0_4;
    f32 **temp_s1;
    f32 *temp_v0_5;
    f32 *var_v1;
    s32 var_s2;
    s32 var_v0;

    s32 var_v0_2;

    var_v0 = 0xC;
    var_v1 = &v.x;
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (f32 *)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    if (t->kind == 1) {
        var_v0_2 = 0xE;
        if (D_00357500[t->kind].defs[t->def].unk5 != 1) {
            var_v0_2 = 0x14;
        }
    } else {
        var_v0_2 = 2;
    }
    temp_s1 = (f32 **)(t->model->unk820 + (var_v0_2 * 4));
    temp_v0 = func_00620DA0(*temp_s1, &v.x, 0, 0x72, 0, 0x1A193);
    if (temp_v0 != NULL) {
        temp_v0->unk4 = 0;
        func_00621770(temp_v0, D_00239CF0, 0.0f, 0.0f);
    }
    temp_v0_2 = func_00620DA0(*temp_s1, &v.x, 0, 0x73, 0, 0x1A193);
    if (temp_v0_2 != NULL) {
        temp_v0_2->unk4 = 1;
        func_00621770(temp_v0_2, D_00239CF0, 0.0f, 0.0f);
    }
    FIELD(&v.x, f32, 0) = t->pos[0];
    FIELD(&v.x, f32, 4) = (f32)t->pos[1];
    FIELD(&v.x, f32, 8) = (f32)t->pos[2];
    v.y += 200.0f;
    v.y = func_005E5B40(&v.x, (frame + 0x9F), 0x81);
    if ((FIELD(frame, u8, 0x9F) != 0x81) || !(t->pos[1] < v.y)) {
        func_0018F7C0((f32 *)(frame + 0x50));
        func_00340310(0x4000, func_001ADEF0(1) & 0xFFFF, 0, (f32 *)(frame + 0x50));
        v.y = 3.0f + t->pos[1];
        temp_v0_3 = func_00620DB0((f32 *)((Mat44 *) (frame + 0x50)), &v.x, -1, 0x74, 0, 0x1A193, func_00622780);
        if (temp_v0_3 != NULL) {
            temp_v0_3->unk4 = 2;
            temp_v0_3->unk12 = 0x96;
            temp_v0_3->unkF0 = D_00239CCC;
            func_00621770(temp_v0_3, D_00239D7C, 0.0f, 0.0f);
        }
    }
    var_s2 = (func_001ADEF0(1) & 0xFFFF & 3) + 8;
loop_17:
    temp_v0_4 = func_00620B70(0x75);
    if (temp_v0_4 != NULL) {
        func_00621600(temp_v0_4, 0x75, 0);
        temp_v0_4->unk0 = 1;
        temp_v0_4->unk1 = 0;
        temp_v0_4->update = func_00547F30;
        temp_v0_4->draw = D_00341EB0;
        temp_v0_4->kind = 0x13;
        temp_v0_5 = *temp_s1;
        temp_v0_4->ofs[0] = FIELD(temp_v0_5, f32, 0x30);
        temp_v0_4->ofs[1] = FIELD(temp_v0_5, f32, 0x34);
        temp_v0_4->ofs[2] = FIELD(temp_v0_5, f32, 0x38);
        temp_v0_4->unkC = func_001ADEF0(1) & 0xFFFF & 3;
        temp_v0_4->mtx = NULL;
        temp_v0_4->flags = 0x8193;
        temp_v0_4->unk1F4 = D_00363950;
        temp_v0_4->unk30 = func_001ADEF0(1) & 0xFFFF & 3;
    }
    var_s2 -= 1;
    if ((var_s2 != 0) && (temp_v0_4 != NULL)) {
        goto loop_17;
    }
    func_001B79B0(t, 0xA, 0);
}
#endif
#endif

/* The next of a row of random numbers. */
static inline u32 next(u32 r) {
    return (r == 0) ? 0xB0 : r * 0xB0 % 0xFF53;
}

/* A burst from the middle of a player (bone 0xA) or of one of a few enemies (D_006D7E10: kind,
   bone, how many), as large as D_006D7E60 has it, with small ones around it and a light. */
#ifdef NON_MATCHING   /* registers */
void func_005AF890(Thing *t F2_ARG(s32 third)) {
    typedef struct {
        f32 size[6][2];
    } Sizes;
    extern s32 D_006D7E10[][3];
    extern Sizes D_006D7E60;
    Sizes sizes = D_006D7E60;
    f32 v[3];
    f32 w[3];
    Mat44 *b;
    Obj250L *p;
    f32 size;
    f32 near;
    s32 bone = -1;
    s32 n = 0;
    s32 i;
    u32 r;

    if (t != NULL) {
        if (t->type == 0) {
            size = 1.0f;
            bone = 0xA;
            n = 8;
        } else if (t->type == 2) {
            i = 0;
            do {
                if (t->kind == D_006D7E10[i][0]) {
                    bone = D_006D7E10[i][1];
                    n = D_006D7E10[i][2];
                    size = sizes.size[i][0];
                    break;
                }
                i++;
            } while (D_006D7E10[i][0] != -1);
        }
    }
    if (bone == -1) {
        return;
    }
    near = 50.0f * size;
    b = *(&FIELD(t->model, Mat44 *, 0x820) + bone);
    *(Vec3 *)v = FIELD(b, Vec3, 0x30);
    p = func_00620DB0(NULL, v, 0, 0x8F, 0, FX_FLAGS, func_00622660);
    func_006804C0(v);
    if (p == NULL) {
        return;
    }
    p->unk23E = 0x24;
    p->unkEC = near;
    p->unkB4[2] = size;
    p->unkB4[1] = size;
    p->unkB4[0] = size;
    r = rnd();
    for (i = 0; i < n; i++) {
        w[0] = v[0] + ((f32)(r % 140) - 70.0f) * size;
        r = next(r);
        w[1] = v[1] + ((f32)(r % 140) - 70.0f) * size;
        r = next(r);
        w[2] = v[2] + ((f32)(r % 140) - 70.0f) * size;
        p = func_00620DB0(NULL, w, 0, 0x90, -1, FX_FLAGS, func_00622D80);
        if (p == NULL) {
            break;
        }
        r = next(r);
        p->unkC = r & 0xF;
        p->unk23E = 0x26;
        FIELD(p, s16, 0x94) = r;
        p->unkEC = near;
        p->unkB4[2] = size;
        p->unkB4[1] = size;
        p->unkB4[0] = size;
    }
}
#endif

/* Its light at pos. */
#ifndef VERSION_F2
void func_006804C0(f32 *pos) {
    typedef struct {
        u8 unk0[0x20];
        Vec3 pos;           /* 0x20 */
        u8 unk2C[8];
    } LightDef;
    extern LightDef D_006EC1F0;
    LightDef l = D_006EC1F0;
    u8 *t;
    u8 group;

    l.pos = *(Vec3 *)pos;
    if ((t = func_00543800(NULL, func_005A7B30)) != NULL) {
        func_005E5B80(pos, &group, 0xFF);
        *(void **)(t + 0x28) = func_00680D00(&l, group, 0);
        *(void **)(t + 0x24) = func_00680950(&l, group);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006EC1F0[];
void F2_func_005A8F20(u8 *arg0);
s32 func_001B6980(s32 a);

void func_006804C0(f32 *pos) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a1 = (u128 *)(frame + 0x30);
    var_a0 = D_006EC1F0;
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a0, u128, 0);
        var_a0 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a1, f32, 0) = (f32)FIELD(var_a0, f32, 0);
    if (func_001B6980(0xAE) == 0) {
        FIELD((frame + 0x50), f32, 0) = (f32)FIELD(pos, f32, 0);
        FIELD((frame + 0x50), f32, 4) = (f32)FIELD(pos, f32, 4);
        FIELD((frame + 0x50), f32, 8) = (f32)FIELD(pos, f32, 8);
        temp_v0 = func_00543800(NULL, F2_func_005A8F20);
        if (temp_v0 != NULL) {
            func_005E5B80(pos, (frame + 0x6F), 0xFF);
            FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), FIELD(frame, u8, 0x6F), 0);
            FIELD(temp_v0, u8 *, 0x24) = func_00680950((frame + 0x30), FIELD(frame, u8, 0x6F));
        }
    }
}
#endif

extern f32 D_00239D80;

f32 func_005E5B40(const f32 *p, u8 *sub, s32 want);

/* The pool of blood that spreads on the floor under pos. */
#ifndef VERSION_F2
void func_005AEF10(DrawObjFull *o, f32 *pos) {
    Obj250L *p;
    Vec3 v;
    u8 sub;

    v = *(Vec3 *)pos;
    v.y += 200.0f;
    v.y = func_005E5B40((f32 *)&v, &sub, 0x81);
    if (sub == 0x81) {
        v.y += 3.0f;
        p = func_00620DB0(NULL, (f32 *)&v, 0xFF, 0x1E, 0, FX_FLAGS, func_00622780);
        if (p != NULL) {
            func_00621770(p, D_00239CF0, 0.0f, 0.0f);
            p->unkA8 = D_00239D80;
            p->unk23E |= 0x100;
            p->unkC = 0;
            p->unk12 = 300;
            p->unkF0 = D_00239CCC;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005AEF10(DrawObjFull *o, f32 *pos) {
    u8 frame[0x40];
    Vec3 v;
    Obj250L *temp_v0;

    f32 temp_f1;

    FIELD(&v.x, f32, 0) = FIELD(pos, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(pos, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(pos, f32, 8);
    v.y += 200.0f;
    v.y = func_005E5B40(&v.x, (frame + 0x3F), 0x81);
    if (FIELD(frame, u8, 0x3F) == 0x81) {
        temp_f1 = v.y;
        if (o->unk38[1] <= temp_f1) {
            v.y = temp_f1 + 3.0f;
            temp_v0 = func_00620DB0(NULL, &v.x, 0xFF, 0x1E, 0, 0x1A193, func_00622780);
            if (temp_v0 != NULL) {
                func_00621770(temp_v0, D_00239CF0, 0.0f, 0.0f);
                temp_v0->unkA8 = D_00239D80;
                temp_v0->unk23E |= 0x100;
                temp_v0->unkC = 0;
                temp_v0->unk12 = 0x12C;
                temp_v0->unkF0 = D_00239CCC;
            }
        }
    }
}
#endif

extern Vec3 D_006D7DE0;

void func_00191410(f32 *v, const f32 *m);
void func_001B6FD0(f32 *pos, s32 id);
void func_00623A10(Obj250L *p);

/* A door breaks: splinters, dust and the noise. */
void func_005AF390(u8 door) {
    Vec3 v = D_006D7DE0;
    f32 *m = (f32 *)((u8 *)&D_00470090 + door * 0x40 + 0xB20);
    Obj250L *p;
    s32 i;

    func_00191410((f32 *)&v, m);
    func_00620DB0(m, (f32 *)&v, 0, 0x54, 0, FX_FLAGS, func_00623A10);
    v.y = 100.0f;
    func_00620DA0(m, (f32 *)&v, 1, 0x52, 0, FX_FLAGS);
    v.x += m[12];
    v.y += m[13];
    v.z += m[14];
    func_001B6FD0((f32 *)&v, 0xBC);
    for (i = 0; i < 10; i++) {
        v.x = (f32)(rnd() % 100);
        v.y = (f32)(rnd() % 200);
        v.z = (f32)(rnd() % 100 - 30);
        func_00191410((f32 *)&v, m);
        p = func_00620DA0(m, (f32 *)&v, 0, 0x53, 0, FX_FLAGS);
        if (p != NULL) {
            p->unkC = rnd() & 0xF;
        }
    }
}

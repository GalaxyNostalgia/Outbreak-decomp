#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "scene.h"

/* What a hit leaves in the room: sparks, dust, splashes and holes where a shot meets a wall or a
   thing, blood on what is behind the one it went through. */

/* (hits.c) */
typedef struct {
    u8 unk0[0xD];
    u8 id;              /* 0x0D */
    u8 unkE[0x1B - 0xE];
    u8 result;          /* 0x1B: 1 a thing, 2 a wall */
    f32 pos[3];         /* 0x1C: where it hit */
    u8 unk28[4];
    u8 *target;         /* 0x2C */
} Hit;

extern s16 D_006D7B30[0x44];    /* by the attack's id: what its hit shows (-1 nothing) */
extern Vec3 D_006D7BB8;
extern s8 D_006D7BD0[0x44][2];  /* the same on water (and the like) */
extern u8 D_006DE480[];         /* by effect id: which of its parts show */
extern u8 D_00341EB0[];
extern u8 D_00363950[];

void func_0018F7C0(f32 *m);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190A40(f32 *m, f32 *eye, f32 *at, f32 *up);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001911F0(f32 *m, const f32 *dir, const f32 *up);
void func_00191410(f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
u16 func_00340140(const f32 *a, const f32 *b);
f32 func_00191950(u32 a);
ret_u16 func_001ADEF0(s32 a);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 func_003426E0(s32 id);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, u32 *kind);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_005E5BC0(const f32 *p, f32 *m, s32 want);
void func_001B73E0(u8 room, f32 *pos, s32 se);
void func_0067FEB0(s32 a);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
s32 func_00620530(Obj250L *p);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_005BA250(Obj250L *p);
void func_00622660(Obj250L *p);
void func_006219B0(Obj250L *p);
void func_00623570(Obj250L *p);

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* The first effect in list 0 of that kind. */
Obj250L *func_005AFC90(s32 kind) {
    extern Obj250L *D_0023BDD8;
    Obj250L *p;

    for (p = D_0023BDD8; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}

/* What attack id shows on a wall or a thing at pos, turned by m. */
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id);
#ifdef NON_MATCHING   /* a nop in a delay slot; an argument set again */
#ifndef VERSION_F2
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id) {
    Vec3 up = D_006D7BB8;
    s16 k;
    Obj250L *p;

    if (id < 0x44) {
        k = D_006D7B30[id];
        switch (k) {
        case -1:
            break;
        case 0x46:
        case 0x4B:
            func_00620DA0(NULL, pos, 0, k, 0, 0x9A993);
            break;
        case 0x79:
            func_00620DA0(NULL, pos, 0, k, 0, 0x1A993);
            func_00620DA0(NULL, pos, 0, 0x2A, 0, 0x1A993);
            break;
        case 0x50:
            p = func_00620DB0(NULL, pos, 0, k, 0, 0x1A993, func_00622660);
            if (p != NULL) {
                p->unkB4[2] = 2.0f;
                p->unkB4[1] = 2.0f;
                p->unkB4[0] = 2.0f;
                p->unk23E = 4;
            }
            break;
        default:
            func_00191410(&up.x, m);
            func_003404F0(pos, pos, &up.x);
            p = func_00620DB0(m, pos, -1, k, 0, 0x1A193, func_00622660);
            if (p != NULL) {
                FIELD(p, s16, 0x94) = func_001ADEF0(1);
                p->unk23E = 2;
            }
            func_00620DA0(m, pos, -1, k + 1, 0, 0x1A193);
            func_00620DA0(m, pos, 0, k + 2, 0, 0x1A193);
            break;
        case 0x49:
            func_00620DA0(NULL, pos, 0, k, 0, 0x1A993);
            p = func_005AFC90(0x1D);
            if (p != NULL) {
                p->unk8[0] = 10;
                break;
            }
            p = func_00620280(NULL, 0, 1);
            if (p != NULL) {
                p->unk0 = 1;
                p->unk1 = 0;
                p->kind = 0x1D;
                p->update = func_00623570;
            }
            break;
        case 0x32:
            func_00620DB0(m, pos, -1, k, 0, 0x1A193, func_006219B0);
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239CF0;
extern f32 D_00239D14;
s32 func_001AF500(void);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);

void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id) {
    u8 frame[0x60];
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    Obj250L *temp_v0_3;
    s32 temp_s0;

    FIELD((frame + 0x50), s64, 0) = (s64) FIELD(&D_006D7BB8, s64, 0);
    FIELD((frame + 0x50), f32, 8) = (f32) D_006D7BB8.z;
    if ((id < 0x48) && (temp_s0 = D_006D7B30[id], (temp_s0 != 0x49))) {
        if (temp_s0 != 0x78) {
            if (temp_s0 != 0x32) {
                if (temp_s0 != 0x2A) {
                    if (temp_s0 != 0x50) {
                        if (temp_s0 != 0x79) {
                            if ((temp_s0 != 0x4B) && (temp_s0 != 0x46)) {
                                if (temp_s0 != -1) {
                                    if ((id == 0xB) || (id == 0xF)) {
                                        if (D_0048BF60.unkC6 & 1) {
                                            if (func_001AF500() != 1) {
                                                goto block_20;
                                            }
                                        } else {
block_20:
                                            FIELD(frame, f32, 0x50) = (f32) ((func_001ADEF0(1) & 0xFFFF & 0xF) - 8);
                                            FIELD(frame, f32, 0x54) = (f32) ((func_001ADEF0(1) & 0xFFFF & 0xF) - 8);
                                            goto block_21;
                                        }
                                    } else {
block_21:
                                        func_00191410((f32 *)(frame + 0x50), m);
                                        func_003404F0((f32 *)pos, (const f32 *)pos, (const f32 *)((Vec3 *) (frame + 0x50)));
                                        temp_v0 = func_00620DB0((f32 *)m, pos, -1, temp_s0, 0, 0x1A193, func_00622660);
                                        if (temp_v0 != NULL) {
                                            temp_v0->rot[2] = func_001ADEF0(1);
                                            temp_v0->unk23E = 2;
                                        }
                                        func_00620DA0(m, pos, -1, temp_s0 + 1, 0, 0x1A193);
                                        func_00620DA0(m, pos, 0, temp_s0 + 2, 0, 0x1A193);
                                    }
                                }
                            } else {
                                func_00620DA0(NULL, pos, 0, temp_s0, 0, 0x9A993);
                            }
                        } else {
                            func_00620DA0(NULL, pos, 0, temp_s0, 0, 0x1A993);
                            func_00620DA0(NULL, pos, 0, 0x2A, 0, 0x1A993);
                        }
                    } else {
                        temp_v0_2 = func_00620DB0(NULL, pos, 0, temp_s0, 0, 0x1A993, func_00622660);
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->unkB4[2] = 2.0f;
                            temp_v0_2->unkB4[1] = 2.0f;
                            temp_v0_2->unkB4[0] = 2.0f;
                            temp_v0_2->unk23E = 4;
                        }
                    }
                } else {
                    func_00191410((f32 *)(frame + 0x50), m);
                    func_003404F0((f32 *)pos, (const f32 *)pos, (const f32 *)((Vec3 *) (frame + 0x50)));
                    func_00620DA0(m, pos, 0, temp_s0, 0, 0x1A193);
                }
            } else {
                func_00620DB0((f32 *)m, pos, -1, temp_s0, 0, 0x1A193, func_006219B0);
            }
        } else {
            temp_v0_3 = func_00620DB0(NULL, pos, 0, temp_s0, 0, 0x1A193, func_00622660);
            if (temp_v0_3 != NULL) {
                func_00621770(temp_v0_3, D_00239CF0, D_00239D14, D_00239CF0);
            }
        }
    }
}
#endif
#endif

/* What attack id shows on water at pos (from m when given), and its splash heard. */
void func_005AD030(u8 *t, f32 *m, f32 *pos, s32 id) {
    Vec3 v;
    u16 mask;
    s8 k;
    f32 s;
    Obj250L *p;

    clear((u8 *)&v, sizeof(v));
    if (id < GAME(0x44, 0x48)) {
        k = D_006D7BD0[id][0];
        mask = D_006DE480[k];
        switch (k) {
        case -1:
            return;
        case 0x2F:
            pos[0] += (f32)(rnd() & 0x3F) - 32.0f;
            pos[2] += (f32)(rnd() & 0x3F) - 32.0f;
            p = func_00620DB0(m, pos, mask, k, 0, 0x1A193, func_00622660);
            if (p != NULL) {
                s = 1.0f + (f32)((rnd() & 0x1F) - 0x10) / 100.0f;
                p->unkB4[2] = s;
                p->unkB4[1] = s;
                p->unkB4[0] = s;
                p->unk23E = 4;
            }
            break;
        case 0x30:
            p = func_00620DA0(m, pos, D_006DE480[0x37], 0x37, 0, 0x1A193);
            if (p != NULL) {
                func_005BA250(p);
            }
        case 0x2E:
        default:
            p = func_00620DA0(m, pos, mask, k, 0, 0x1A193);
            break;
        }
        if (p != NULL) {
            func_005BA250(p);
        }
        if (m != NULL) {
            v.x = m[12];
            v.y = m[13];
            v.z = m[14];
        }
        if (pos != NULL) {
            v.x += pos[0];
            v.y += pos[1];
            v.z += pos[2];
        }
        func_001B73E0(t[3], &v.x, 0x13);
    }
}

/* What a player's shot h shows on the thing (result 1; normal there) or the wall (2; at wall, its
   normal and kind) that stopped it. */
void func_005ACBE0(Hit *h, f32 *wall, f32 *normal, f32 *wallNormal, u8 what) {
    f32 up[3];
    f32 dir[4];
    f32 m[16];
    u8 *t = h->target;

    if (t != NULL && t[2] == 0) {
        switch (h->result) {
        case 1:
            up[1] = 1.0f;
            up[0] = 0.0f;
            up[2] = 0.0f;
            func_001911F0(m, normal, up);
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            func_005ACD50(h->target, m, h->pos, h->id);
            break;
        case 2:
            func_003404F0(dir, wall, wallNormal);
            up[0] = 0.0f;
            up[1] = 0.0f;
            up[2] = 1.0f;
            func_00190A40(m, dir, wall, up);
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            if ((what & 0x81) == 0x81) {
                *(Vec3 *)up = *(Vec3 *)wall;
                up[1] += 1.0f;
                func_005AD030(h->target, NULL, up, h->id);
            } else {
                func_005ACD50(h->target, m, wall, h->id);
            }
            break;
        }
    }
}

/* What from-to meets first: 1 a thing, 2 a wall (0 nothing): where, in hit, and in m the way out
   of it (not for the things of kind bit 1). */
u8 func_005AC220(f32 *from, f32 *to, f32 *hit, f32 *m) {
    u8 r = 0;
    u8 what;
    u32 kind;
    Vec3 n;
    Vec3 wn;
    Vec3 end;
    Vec3 dir;
    Vec3 up;

    end = *(Vec3 *)to;
    if (func_005494C0(from, &end.x, hit, &n.x, 0x2FFFF, 0, &kind) == 1) {
        r = 1;
        end = *(Vec3 *)hit;
    }
    if (func_0054D420(from, &end.x, hit, &wn.x, 0, 0, &what) == 1) {
        r = 2;
        end = *(Vec3 *)hit;
    }
    switch (r) {
    case 1:
        if (!(kind & 2)) {
            func_003404F0(&dir.x, hit, &n.x);
            up.y = 1.0f;
            up.x = 0.0f;
            up.z = 0.0f;
            func_00190A40(m, &dir.x, hit, &up.x);
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
        }
        break;
    case 2:
        func_003404F0(&dir.x, hit, &wn.x);
        up.z = 1.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        func_00190A40(m, &dir.x, hit, &up.x);
        m[14] = 0.0f;
        m[13] = 0.0f;
        m[12] = 0.0f;
        break;
    }
    return r;
}

/* A stain: there for 4 seconds, then gone in one. */
void func_00541DD0(Obj250L *p) {
    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->unkC = GAME(240, 150);
    case 1:
        if (--p->unkC < 0) {
            p->unk8[0]++;
            p->unkC = 60;
            p->unkF0 = p->colour[3] / 60.0f;
        }
        break;
    case 2:
        p->colour[3] -= p->unkF0;
        if (--p->unkC > 0) {
            break;
        }
        p->colour[3] = 0.0f;
    default:
        func_00620530(p);
        break;
    }
}

/* Blood from the one hit at pos by a shot going along dir: on the thing (effect 3) or the wall (4)
   within 300 behind, else on the floor below (not on water, kind 0x81), turned at random. */
void func_005419D0(f32 *pos, f32 *dir);
#ifdef NON_MATCHING   /* registers and stack order */
#ifndef VERSION_F2
void func_005419D0(f32 *pos, f32 *dir) {
    u8 kind;
    u8 what;
    u8 r;
    Vec3 hit;
    Vec3 d;
    Vec3 e;
    Vec3 from;
    Vec3 to;
    Vec3 v;
    f32 m[16];
    f32 s;
    f32 c;
    s32 id;
    Obj250L *p;

    from = *(Vec3 *)pos;
    to = *(Vec3 *)dir;
    d.x = 300.0f * to.x;
    d.y = 300.0f * to.y;
    d.z = 300.0f * to.z;
    to.x = d.x + from.x;
    to.y = d.y + from.y;
    to.z = d.z + from.z;
    r = func_005AC220(&from.x, &to.x, &hit.x, m);
    if (r == 0) {
        d.x = 0.0f;
        d.y = -1.0f;
        d.z = 0.0f;
        e.x = 300.0f * d.x;
        e.y = 300.0f * d.y;
        e.z = 300.0f * d.z;
        from.x = e.x + to.x;
        from.y = e.y + to.y;
        from.z = e.z + to.z;
        if (func_0054D420(&to.x, &from.x, &hit.x, &e.x, 0, 0, &what) == 0) {
            return;
        }
        func_0018F7C0(m);
        func_005E5BC0(&d.x, m, 0xFF);
        func_0018FA30(0.0f, 0.0f, 0.0f, m);
        r = 2;
    }
    if (r == 1) {
        id = 3;
    } else {
        id = 4;
        to = hit;
        to.y += 100.0f;
        func_005E5B40(&to.x, &kind, 0x81);
        if (kind == 0x81) {
            return;
        }
    }
    p = func_00620B70(id);
    if (p == NULL) {
        return;
    }
    p->unk0 = 1;
    p->kind = 8;
    FIELD(p, u8, 4) = r;
    p->update = func_00541DD0;
    p->draw = D_00341EB0;
    p->id = id;
    p->unk23A = func_003426E0(id);
    FIELD(p, u8, 0x30) = 0;
    p->unk1F4 = D_00363950;
    s = func_003400C0(func_001ADEF0(1));
    c = func_00340100(func_001ADEF0(1));
    if (r == 2) {
        func_0018F7C0(m);
        func_0018FB70(func_00191950(func_00340140(&hit.x, pos)), m);
        hit.x += 50.0f * c;
        hit.z += 50.0f * s;
    } else {
        FIELD(p, s16, 0x94) = func_001ADEF0(1);
        v.x = 10.0f * c;
        v.y = 0.0f;
        v.z = 1.0f;
        func_00191410(&v.x, m);
        hit.x -= v.x;
        hit.y += 10.0f * s;
        hit.z += v.z;
    }
    func_00190ED0((f32 *)&p->unk50, m);
    func_0018FA30(hit.x, hit.y, hit.z, (f32 *)&p->unk50);
    p->mtx = &p->unk50;
    p->flags = 0x18193;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_0023BDC0;

void func_005419D0(f32 *pos, f32 *dir) {
    u8 frame[0x150];
    Obj250L *temp_v0;
    f32 temp_f20;
    f32 temp_f21;
    f32 var_f0;
    s64 var_s1;
    s32 var_s5;

    if (D_0023BDC0 >= 0x10) {
        FIELD((frame + 0x108), f32, 0) = FIELD(pos, f32, 0);
        FIELD((frame + 0x108), f32, 4) = (f32) FIELD(pos, f32, 4);
        FIELD((frame + 0x108), f32, 8) = (f32) FIELD(pos, f32, 8);
        FIELD((frame + 0xF8), f32, 0) = FIELD(dir, f32, 0);
        FIELD((frame + 0xF8), f32, 4) = (f32) FIELD(dir, f32, 4);
        FIELD((frame + 0xF8), f32, 8) = (f32) FIELD(dir, f32, 8);
        FIELD(frame, f32, 0x128) = 300.0f * FIELD(frame, f32, 0xF8);
        FIELD(frame, f32, 0x12C) = 300.0f * FIELD(frame, f32, 0xFC);
        FIELD(frame, f32, 0x130) = 300.0f * FIELD(frame, f32, 0x100);
        FIELD(frame, f32, 0xF8) = FIELD(frame, f32, 0x128) + FIELD(frame, f32, 0x108);
        FIELD(frame, f32, 0xFC) = FIELD(frame, f32, 0x12C) + FIELD(frame, f32, 0x10C);
        FIELD(frame, f32, 0x100) = FIELD(frame, f32, 0x130) + FIELD(frame, f32, 0x110);
        var_s5 = func_005AC220((f32 *)(frame + 0x108), (f32 *)(frame + 0xF8), (f32 *)(frame + 0x138), (f32 *)(frame + 0xA0)) & 0xFF;
        if (var_s5 == 0) {
            FIELD(frame, f32, 0x128) = 0.0f;
            FIELD(frame, f32, 0x12C) = -1.0f;
            FIELD(frame, f32, 0x130) = 0.0f;
            FIELD(frame, f32, 0x118) = 300.0f * FIELD(frame, f32, 0x128);
            FIELD(frame, f32, 0x11C) = 300.0f * FIELD(frame, f32, 0x12C);
            FIELD(frame, f32, 0x120) = 300.0f * FIELD(frame, f32, 0x130);
            FIELD(frame, f32, 0x108) = FIELD(frame, f32, 0x118) + FIELD(frame, f32, 0xF8);
            FIELD(frame, f32, 0x10C) = FIELD(frame, f32, 0x11C) + FIELD(frame, f32, 0xFC);
            FIELD(frame, f32, 0x110) = FIELD(frame, f32, 0x120) + FIELD(frame, f32, 0x100);
            if (func_0054D420((const f32 *)(frame + 0xF8), (const f32 *)(frame + 0x108), (f32 *)(frame + 0x138), (f32 *)(frame + 0x118), 0, 0, (frame + 0x148)) != 0) {
                func_0018F7C0((f32 *)(frame + 0xA0));
                func_005E5BC0((const f32 *)(frame + 0x128), (f32 *)(frame + 0xA0), 0xFF);
                func_0018FA30(0.0f, 0.0f, 0.0f, (f32 *)(frame + 0xA0));
                var_s5 = 2;
                goto block_4;
            }
        } else {
block_4:
            if (var_s5 == 1) {
                var_s1 = 3;
                goto block_8;
            }
            var_s1 = 4;
            FIELD((frame + 0xF8), s64, 0) = (s64) FIELD((frame + 0x138), s64, 0);
            FIELD((frame + 0xF8), f32, 8) = (f32) FIELD((frame + 0x138), f32, 8);
            FIELD(frame, f32, 0xFC) += 100.0f;
            func_005E5B40((const f32 *)(frame + 0xF8), (frame + 0x14F), 0x81);
            if (FIELD(frame, u8, 0x14F) != 0x81) {
block_8:
                temp_v0 = func_00620B70((s16) ((s16)(var_s1)));
                if (temp_v0 != NULL) {
                    temp_v0->unk0 = 1;
                    temp_v0->kind = 8;
                    temp_v0->unk4 = var_s5;
                    temp_v0->update = func_00541DD0;
                    temp_v0->draw = D_00341EB0;
                    temp_v0->id = (s16) var_s1;
                    temp_v0->unk23A = func_003426E0((s16) var_s1);
                    temp_v0->unk30 = 0;
                    temp_v0->unk1F4 = D_00363950;
                    temp_f21 = func_003400C0((s16) ((s16)(func_001ADEF0(1))));
                    temp_f20 = func_00340100((s16) ((s16)(func_001ADEF0(1))));
                    if (var_s5 == 2) {
                        func_0018F7C0((f32 *)(frame + 0xA0));
                        func_0018FB70(func_00191950(func_00340140((const f32 *)(frame + 0x138), pos) & 0xFFFF), (f32 *)(frame + 0xA0));
                        FIELD(frame, f32, 0x138) += 50.0f * temp_f20;
                        var_f0 = FIELD(frame, f32, 0x140) + (50.0f * temp_f21);
                    } else {
                        temp_v0->rot[2] = func_001ADEF0(1);
                        FIELD(frame, s32, 0xEC) = 0;
                        FIELD(frame, f32, 0xE8) = 10.0f * temp_f20;
                        FIELD(frame, f32, 0xF0) = 1.0f;
                        func_00191410((f32 *)(frame + 0xE8), (const f32 *)(frame + 0xA0));
                        FIELD(frame, f32, 0x138) -= FIELD(frame, f32, 0xE8);
                        FIELD(frame, f32, 0x13C) += 10.0f * temp_f21;
                        var_f0 = FIELD(frame, f32, 0x140) + FIELD(frame, f32, 0xF0);
                    }
                    FIELD(frame, f32, 0x140) = var_f0;
                    func_00190ED0(temp_v0->unk50.m[0], (const f32 *)(frame + 0xA0));
                    func_0018FA30(FIELD(frame, f32, 0x138), FIELD(frame, f32, 0x13C), FIELD(frame, f32, 0x140), temp_v0->unk50.m[0]);
                    temp_v0->mtx = &temp_v0->unk50;
                    temp_v0->flags = 0x18193;
                }
            }
        }
    }
}
#endif
#endif

/* The acid round's light: the room's colour towards green and its fog drawn in for 10 frames, back
   to what they were (ofs) over 90. */
#ifdef NON_MATCHING   /* first draft */
void func_00623570(Obj250L *p) {
    extern f32 D_00239D28;          /* 60 / 90 */
    extern f32 D_00239D2C;          /* 40 / 90 */
    Scene *s = &D_00305FA0;
    f32 *near = &FIELD(p, f32, 0xA8);
    f32 *far = &FIELD(p, f32, 0xAC);
    f32 *add = &FIELD(p, f32, 0xC0);
    f32 *col = &FIELD(p, f32, 0xCC);
    f32 *step = &FIELD(p, f32, 0xD8);
    f32 t;

    if (*near != s->fogNear || *far != s->fogFar || p->unk8[0] == 0) {
        p->ofs[0] = s->fogNear;
        p->ofs[1] = s->fogFar;
    }
    switch (p->unk8[0]) {
    case 0:
        p->unk1 = 0;
        p->unk8[0] = 1;
        p->unkC = 0;
        p->unkE = 10;
        p->unk10 = 5;
        add[0] = 6.0f;
        add[1] = 6.0f;
        add[2] = 4.0f;
        col[2] = 0.0f;
        col[1] = 0.0f;
        col[0] = 0.0f;
        s->offset0[3] = 0;
        s->offset0[2] = 0;
        s->offset0[1] = 0;
        s->offset0[0] = 0;
        break;
    case 1:
        if (--p->unk10 < 0) {
            p->unk8[0] = 2;
        }
        break;
    case 10:
        p->unk8[0] = 2;
        p->unkC = 0;
        p->unkE = 10;
        add[0] = 6.0f;
        add[1] = 6.0f;
        add[2] = 4.0f;
    case 2:
        if (p->unkC++ < 10) {
            col[0] += add[0];
            col[1] += add[1];
            col[2] += add[2];
            if (!(col[0] <= 60.0f)) {
                col[0] = 60.0f;
            }
            if (!(col[1] <= 60.0f)) {
                col[1] = 60.0f;
            }
            if (!(col[2] <= 40.0f)) {
                col[2] = 40.0f;
            }
            s->offset0[0] = (s32)col[0];
            s->offset0[1] = (s32)col[1];
            s->offset0[2] = (s32)col[2];
            t = p->unkE;
            p->unkE--;
            step[0] = (-10000 - s->fogNear) / t;
            step[1] = (10000 - s->fogFar) / t;
            s->fogNear += step[0];
            s->fogFar += step[1];
            if (s->fogNear < -10000) {
                s->fogNear = -10000;
            }
            if (!(s->fogFar <= 10000)) {
                s->fogFar = 10000;
            }
        } else {
            p->unk8[0] = 3;
            p->unkC = 90;
            p->unkE = 0;
            add[0] = D_00239D28;
            add[1] = D_00239D28;
            add[2] = D_00239D2C;
        }
        break;
    case 3:
        if (--p->unkC < 0) {
            u8 m = s->unk31D;

            s->unk31D = -1;
            func_0067FEB0(m);
            s->offset0[0] = 0;
            s->offset0[1] = 0;
            s->offset0[2] = 0;
            func_00620530(p);
            return;
        }
        col[0] = (f32)p->unkC * add[0];
        col[1] = (f32)p->unkC * add[1];
        col[2] = (f32)p->unkC * add[2];
        s->offset0[0] = (s32)col[0];
        s->offset0[1] = (s32)col[1];
        s->offset0[2] = (s32)col[2];
        if (s->offset0[0] < 0) {
            s->offset0[0] = 0;
        }
        if (s->offset0[1] < 0) {
            s->offset0[1] = 0;
        }
        if (s->offset0[2] < 0) {
            s->offset0[2] = 0;
        }
        t = 1.0f + (f32)p->unkC;
        step[0] = (p->ofs[0] - s->fogNear) / t;
        step[1] = (p->ofs[1] - s->fogFar) / t;
        s->fogNear += step[0];
        s->fogFar += step[1];
        if (!(s->fogNear <= p->ofs[0])) {
            s->fogNear = p->ofs[0];
        }
        if (s->fogFar < p->ofs[1]) {
            s->fogFar = p->ofs[1];
        }
        break;
    }
    *near = s->fogNear;
    *far = s->fogFar;
}
#endif

f32 func_005E5B40(const f32 *p, u8 *sub, s32 want);

/* Whether o is under water. */
s32 func_005AFCC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* a delay slot */
s32 func_005AFCC0(DrawObjFull *o) {
    Vec3 p;
    u8 sub;

    p.x = o->unk38[0];
    p.y = 200.0f + o->unk38[1];
    p.z = o->unk38[2];
    p.y = func_005E5B40(&p.x, &sub, 0x81);
    if (sub == 0x81) {
        if (o->unk38[1] <= p.y) {
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

f32 func_00191950(u32 a);
void func_0018FB70(f32 a, f32 *m);

/* The pool of blood where o lies (a decal, turned at random by quarters), unless in water. */
void func_005AC6E0(DrawObjFull *o) {
    Obj250L *p;

    if (func_005AFCC0(o) == 0) {
        if ((p = func_00620B70(6)) != NULL) {
            p->unk0 = 1;
            p->unk2 = 6;
            p->kind = 8;
            p->unk4 = 0xB;
            p->update = func_00541DD0;
            p->draw = D_00341EB0;
            p->id = 6;
            p->unk23A = func_003426E0(p->id);
            p->unk30 = 0;
            p->unk1F4 = D_00363950;
            func_0018F7C0((f32 *)&p->unk50);
            func_0018FB70(func_00191950((u16)((u16)func_001ADEF0(1) & 0xC000)), (f32 *)&p->unk50);
            func_0018FA30(o->unk38[0], o->unk38[1], o->unk38[2], (f32 *)&p->unk50);
            p->mtx = &p->unk50;
            p->flags = 0x18193;
        }
    }
}

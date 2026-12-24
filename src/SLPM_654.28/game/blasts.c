#include "common.h"
#include "vecinl.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "shot.h"
#include "thing.h"

/* What the enemies spit shows: a spray where it starts, drops along its way, a splash where it
   ends. */

void func_0018F7C0(f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
ret_u16 func_001ADEF0(s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s32 func_00620530(Obj250L *p);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
void func_00621540(Obj250L *p);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622660(Obj250L *p);
void func_00622A30(Obj250L *p);
void func_00623520(Thing *t, s32 se, f32 *pos);

extern u8 D_006DE480[];         /* by effect id: which of its parts show */

typedef struct {
    s16 x, y, z, w;
} Rot4;

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* The spray's look by who spits. */
typedef struct {
    f32 scale;          /* 0x0 */
    f32 tinted;         /* 0x4 */
    f32 colour[3];      /* 0x8 */
    f32 shows;          /* 0x14 */
} SprayLook;            /* 0x18 */

/* Smoke (effect 0x7B) here and there about pos, one after the other: 5 to 10 puffs, or with
   `few` 3 to 6 from 20 + wait frames on. */
void func_005482A0(void *o, f32 *pos, s16 wait, s32 few);
#ifdef NON_MATCHING   /* register order; the original keeps the addresses of at[1] and at[2] */
void func_005482A0(void *o, f32 *pos, s16 wait, s32 few) {
    f32 at[3];
    Obj250L *p;
    s32 n;
    u16 r;

    r = rnd();
    if (few == 0) {
        n = r % 6 + 5;
    } else {
        n = (r & 3) + 3;
    }
    do {
        at[0] = pos[0] + (f32)(rnd() % 200 - 100);
        at[1] = pos[1];
        at[2] = pos[2] + (f32)(rnd() % 200 - 100);
        p = func_00620DB0(NULL, at, 0, 0x7B, 0, 0x1A193, func_00622A30);
        if (p == NULL) {
            break;
        }
        p->kind = 0xD;
        p->unk4 = 2;
        p->unk23C = 7;
        p->target = o;
        if (few == 0) {
            p->unkC = rnd() % 6;
        } else {
            p->unkC = wait + 20 + (rnd() & 3);
        }
        p->unk12 = p->unkC;
    } while (--n > 0);
}
#endif

void func_005487F0(Obj250L *p, s32 stage, s32 delay, SprayLook *k);
void func_005488B0(Obj250L *p);

/* What shows of o's shot t at pos (NULL: where the shot is): stage 0 as it starts, 1 the five
   drops that follow it, 2 where it lands, 3 where it lands in water. */
void func_00548520(Thing *o, Shot *t, s32 stage, f32 *pos, s32 delay);
#ifdef NON_MATCHING   /* register order */
void func_00548520(Thing *o, Shot *t, s32 stage, f32 *pos, s32 delay) {
    extern u16 D_006D53E0[4][4];    /* the effect */
    extern SprayLook D_006D5400[4];
    extern s8 D_006D5460[0x1F];     /* by o's kind (-1: none) */
    extern u8 D_0023A7C8[4];        /* frames from drop to drop */
    SprayLook *k;
    Obj250L *p;
    f32 at[3];
    u8 floor;
    s32 kind;
    u16 id;
    s32 i;

    if (stage < 4) {
        if (o->kind >= 0x1F) {
            return;
        }
        kind = D_006D5460[o->kind];
        if (kind >= 0) {
            id = D_006D53E0[kind][stage];
            if (id == 0xFFFF) {
                return;
            }
            k = &D_006D5400[kind];
            if (pos == NULL) {
                pos = t->pos;
            }
            *(Vec3 *)at = *(Vec3 *)pos;
            switch (stage) {
            case 3:
                at[1] += 200.0f;
                at[1] = func_005E5B40(at, &floor, 0x81);
                {
                    extern f32 D_00239D60;      /* 2.9 */
                    at[1] += D_00239D60;
                }
                if (floor != 0x81) {
                    break;
                }
            case 0:
            case 2:
                func_005487F0(func_00620DA0(NULL, at, D_006DE480[id], id, 0, 0x1A193), stage, delay, k);
                break;
            case 1:
                for (i = 0; i < 5; i++) {
                    p = func_00620DB0(NULL, at, 0, id, 0, 0x1A193, func_005488B0);
                    if (p != NULL) {
                        func_005487F0(p, stage, delay, k);
                        p->unk5 = i;
                        p->target = t;
                        p->from = o;
                        p->pos = *(Vec3 *)at;
                        *(Vec3 *)p->vel = *(Vec3 *)t->vel;
                        *(Vec3 *)p->acc = *(Vec3 *)t->acc;
                        *(Rot4 *)p->rot = *(Rot4 *)t->rot;
                        p->unk32 = o->kind;
                        p->unkC += (s16)(D_0023A7C8[kind] * i);
                    }
                }
                break;
            }
        }
    }
}
#endif

/* Its size and colour. */
void func_005487F0(Obj250L *p, s32 stage, s32 delay, SprayLook *k) {
    if (p != NULL) {
        p->kind = 0xD;
        p->unk4 = stage;
        p->unkC = delay;
        if (1.0f != k->scale) {
            p->unk23E = 4;
            p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = k->scale;
        } else {
            p->unk23E = 0;
        }
        if (0.0f != k->tinted) {
            func_00621770(p, k->colour[0], k->colour[1], k->colour[2]);
            p->unkA8 = k->shows;
            p->unk23E |= 0x100;
        }
    }
}

/* A drop: it waits for its turn, then falls as the shot did. */
void func_005488B0(Obj250L *p) {
    extern void (*D_006D5480[4])(Obj250L *p);

    D_006D5480[STATE(p, 0)](p);
}

void func_00548970(Obj250L *p);
void func_005489B0(Obj250L *p);

void func_005488D0(Obj250L *p) {
    extern f32 D_00239CBC;          /* 0.2 */

    STATE(p, 0) = 1;
    STATE(p, 1) = 0;
    STATE(p, 2) = 0;
    p->unk1 = 0;
    p->unkA8 *= 1.0f - D_00239CBC * (f32)(u32)p->unk5;
    p->unk234 = rnd();
    func_00548970(p);
}

void func_00548970(Obj250L *p) {
    if (--p->unkC < 0) {
        STATE(p, 0) = 2;
        p->unk1 = 1;
        func_005489B0(p);
    }
}

#ifdef NON_MATCHING   /* y and z loaded in the other order; a register in the last loop */
void func_005489B0(Obj250L *p) {
    extern f32 D_00239D4C;          /* 0.8 */
    extern f32 D_00239D64;          /* 0.6 */
    extern f32 D_00239D68;          /* 0.45 */
    extern f32 D_00239D6C;          /* 0.95 */
    extern f32 D_00239D70;          /* 0.7 */
    Thing *o = p->from;
    Shot *t = p->target;
    Obj250L *q;
    PartList *l;
    EffectPart *e;
    u8 *a;
    f32 m[16];
    Vec3 v;
    u8 kind;
    f32 floor;
    s32 i;
    u32 k;
    s32 n;

    func_0018F7C0(m);
    if (t->kind != 0x12) {
        func_00340310(p->rot[0], p->rot[1], p->rot[2], m);
    }
    func_001913A0(&v.x, p->vel, m);
    vec_add((f32 *)&p->pos, (f32 *)&v);
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    *(Vec3 *)p->ofs = p->pos;
    floor = func_005E5B40(&p->pos.x, &kind, 0xFF);
    if (p->unk32 == 0x13) {
        if (STATE(p, 1) == 0) {
            if (t->act[0] == 3) {
                STATE(p, 1) = 1;
                STATE(p, 2) = t->act[3];
                *(Vec3 *)p->unkE4 = *(Vec3 *)t->pos;
            }
        } else {
            floor = p->unkE4[1];
        }
    }
    if (p->pos.y <= floor) {
        STATE(p, 0) = 3;
        p->pos.y = floor;
        p->unk1 = 0;
        switch (p->unk32) {
        case 0x13:
            if (STATE(p, 2) != 1) {
                func_00623520(o, 0xE, &p->pos.x);
            }
            break;
        case 7:
        case 0xA:
            if (p->unk5 == 0) {
                q = func_00620DB0(NULL, &p->pos.x, 0, 0x87, 0, 0x1A193, func_00622660);
                if (q != NULL) {
                    if (p->unk32 == 7) {
                        func_00621770(q, D_00239D64, D_00239D64, D_00239D68);
                        p->unkA8 = D_00239D4C;
                    } else {
                        func_00621770(q, D_00239D6C, 1.0f, D_00239D70);
                        p->unkA8 = 1.0f;
                    }
                    *(Vec3 *)q->unkB4 = *(Vec3 *)p->unkB4;
                    p->unk23E = 0x104;
                }
            }
            break;
        case 0x1D:
            if (p->unk5 == 0) {
                func_00620DA0(NULL, &p->pos.x, 0, 0x7C, 1, 0x1A193);
                func_005482A0(o, &p->pos.x, 0, 0);
            }
            break;
        }
    } else if (p->unkE >= 0) {
        l = (PartList *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            e = l->parts[i];
            p->unkF4[i] = func_00621060(p, e, l->ids[i], p->unk23E);
            a = *(u8 **)((u8 *)p->unk1F4 + 0x18);
            n = *(s16 *)(a + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024) * 0x98;
            /* (turned at random, once for each of the part's corners) */
            for (k = 0; k < *(u32 *)(n + *(u32 *)(a + 0x808) + 4); k++) {
                e->rot[2] += p->unk234;
            }
        }
        p->unkE -= 2;
        p->unk10 += 2;
    }
}
#endif

void func_00548D50(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* Effect id at ofs (or none) from m, turned by ang. */
void func_005AFD60(s32 id, f32 *m, f32 *ofs, s16 ang) {
    f32 none[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *p;

    if (ofs == NULL) {
        ofs = none;
    }
    p = func_00620DA0(m, ofs, D_006DE480[id], id, 0, 0x1A193);
    if (p != NULL) {
        *(s16 *)((u8 *)p + 0xC) = ang;
    }
}

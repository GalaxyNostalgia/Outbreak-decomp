#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"

/* Attacks in progress: each a list node with its attacker, the attack's definition, a delay,
   a count of hits and the interval between them. Damage done by us goes into the room's
   per-target totals (halved, or fifthed for the others' attacks, on the targets the
   scenario marks). */

/* Where an attack strikes: a point (on a bone, or the attacker's body) and a radius. */
typedef struct {
    f32 ofs[3];         /* 0x00 */
    u16 radius;         /* 0x0C */
    u16 bone;           /* 0x0E: 0xFFFF none */
} HitShape;

typedef struct {
    s32 kind;           /* 0x00: 1-4 */
    HitShape *shape;    /* 0x04 */
} HitDef;

typedef struct {
    u8 delay;           /* 0x00 */
    u8 count;           /* 0x01 */
    s16 power2;         /* 0x02: damage (or its D_006F7B60 row) */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 power;           /* 0x06 */
    u8 unk7;            /* 0x07 */
    u8 unk8;            /* 0x08 */
    u8 unk9;
    u8 hits;            /* 0x0A: how many */
    u8 interval;        /* 0x0B */
    u8 unkC;            /* 0x0C */
    u8 unkD;            /* 0x0D: 1 every target it reaches (else the nearest) */
    u8 def;             /* 0x0E: its HitDef */
    u8 missSound;       /* 0x0F */
    u8 unk10;
    u8 unk11;           /* 0x11 */
    u8 unk12;           /* 0x12 */
    u8 id;              /* 0x13: (characters') its id */
    u16 damage;         /* 0x14 */
    u8 noHit;           /* 0x16: results (1 << n) that cause no reaction */
    u8 unk17;           /* 0x17 */
    u8 unk18;           /* 0x18 */
    u8 hitSound;        /* 0x19 */
    u8 stun;            /* 0x1A: the chance (%) of flag 4 in the target's 0x143 */
    u8 unk1B[0x20 - 0x1B];
} HitDef2;

typedef struct Hit {
    struct Hit *next;   /* 0x00 */
    struct Hit *prev;   /* 0x04 */
    u8 *owner;          /* 0x08: the attacker */
    u8 active;          /* 0x0C */
    u8 id;              /* 0x0D */
    u8 delay;           /* 0x0E */
    u8 count;           /* 0x0F: frames left (0xFF: no limit) */
    HitDef *def;        /* 0x10 */
    HitDef2 *def2;      /* 0x14 */
    u8 unk18;
    u8 unk19;           /* 0x19 */
    u8 unk1A;           /* 0x1A */
    u8 result;          /* 0x1B: 1 hit */
    f32 pos[3];         /* 0x1C: where it hit */
    u8 hits;            /* 0x28 */
    u8 wait;            /* 0x29 */
    u8 kind;            /* 0x2A: 0 characters', 1 enemies', 2 others' */
    u8 unk2B;           /* 0x2B */
    u8 *target;         /* 0x2C */
    f32 last[3];        /* 0x30: the point last frame */
    u8 unk3C[4];
} Hit;

extern Hit *D_0023BDA0;
extern s16 D_0023BE08;
extern u8 D_00470090[0x6D40];
s32 func_005A9890(Hit *h);
s32 func_005AA410(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done);
s32 func_005AA9B0(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done);
s32 func_005AAE60(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done);
s32 func_005AB3C0(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done);
void func_00548FC0(Hit *h);
void func_001B8C60(u8 *o, u8 sound);
s32 func_001B8BA0(u8 *o);
s32 func_001AF340(u8 player);
void func_0064EF20(void);

#define TICK(x)                                 \
    if (D_00306590.unkC != 0) {                 \
        (x) -= 2;                               \
        if ((x) == 0xFF) {                      \
            (x) = 0;                            \
        }                                       \
    } else {                                    \
        (x)--;                                  \
    }

/* Adds an attack's damage to target k's total (divided on the targets the scenario marks). */
#define ADD_DAMAGE(h, k, div)                                                              \
    do {                                                                                   \
        s16 *total_ = (s16 *)(D_00470090 + 0x4700);                                        \
        if ((k) < 0x10 &&                                                                  \
            (FIELD(&D_0048AC10, u16, D_00306590.unk1C * 0xC + 0x3A6) & (1 << (k)))) {      \
            total_[k] = total_[k] + (h)->def2->damage / (div);                             \
        } else {                                                                           \
            total_[k] += (s16)(h)->def2->damage;                                           \
        }                                                                                  \
    } while (0)

/* Once a frame. */
void func_005A9DB0(void);
#ifdef NON_MATCHING   /* first draft */
void func_005A9DB0(void) {
    Hit *h = D_0023BDA0;
    Hit *next;
    u8 *o;
    u8 *t;
    s32 r;
    s32 k;
    s32 done;

    while (h != NULL) {
        o = h->owner;
        if (o == NULL || o[0] == 0 || (o[0x115] & 1)) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (o[0x115] & 2) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->active == 0) {
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->delay != 0) {
            TICK(h->delay);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        if (h->count == 0) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (h->count != 0xFF) {
            TICK(h->count);
        }
        if (h->wait != 0) {
            TICK(h->wait);
            h->unk2B = 0;
            h = h->next;
            continue;
        }
        h->result = 0;
        done = 0;
        switch (h->def->kind) {
        case 1:
            r = func_005AA410(h, o, h->def, &k, &done);
            break;
        case 2:
            r = func_005AA9B0(h, o, h->def, &k, &done);
            break;
        case 3:
            r = func_005AAE60(h, o, h->def, &k, &done);
            break;
        case 4:
            r = func_005AB3C0(h, o, h->def, &k, &done);
            break;
        default:
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        if (h->result != 0) {
            func_00548FC0(h);
        }
        if (done == 0) {
            h = h->next;
            continue;
        }
        if (h->result == 1) {
            func_001B8C60(o, h->def2->hitSound);
        }
        if (r != 0) {
            if (o != NULL) {
                switch (o[2]) {
                case 0:
                    if (o[3] == D_0048BF60.unk1D) {
                        ADD_DAMAGE(h, k, 2.0f);
                    }
                    break;
                case 9:
                    t = h->target;
                    if (t == NULL) {
                        break;
                    }
                    if (t[2] == 0) {
                        if (t[3] == D_0048BF60.unk1D) {
                            ADD_DAMAGE(h, k, 2.0f);
                        }
                        break;
                    }
                default:
                    if (func_001AF340(D_0048BF60.unk1D) != 0) {
                        ADD_DAMAGE(h, k, 5.0f);
                    }
                    break;
                }
            }
        } else if (h->result == 0 && func_001B8BA0(o) != 0) {
            func_001B8C60(o, h->def2->missSound);
        }
        if (h->def2->hits < h->hits) {
            next = h->next;
            func_005A9890(h);
            h = next;
            continue;
        }
        h->wait = h->def2->interval;
        h = h->next;
    }
    func_0064EF20();
    D_0023BE08 = 0;
}
#endif

extern u8 *D_003937A0[0x40];    /* the objects that can be hit this frame */

/* Clears o's hits for the frame and, unless it is still in its hit wait (0x32; 0xFF: never),
   lists it among the targets (when it has a hit shape, 0x1D8). */
void func_005ABA30(u8 *o);
#ifdef NON_MATCHING   /* the original leaves nops in its branch delay slots */
void func_005ABA30(u8 *o) {
    u8 w;

    *(s32 *)(o + 0x138) = 0;
    *(s16 *)(o + 0x14E) = 0;
    o[0x13C] = 0;
    o[0x13F] = 0;
    o[0x116] = 0;
    w = o[0x32];
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            o[0x32] = w - 1;
        }
    } else if ((u16)D_0023BE08 < 0x40 && *(s32 *)(o + 0x1D8) != 0) {
        D_003937A0[(u16)D_0023BE08] = o;
        (*(u16 *)&D_0023BE08)++;
    }
}
#endif

/* A character's hit spheres (0x1D8, ended by radius -1): offset from a bone, radius, bone. */
typedef struct {
    f32 off[3];         /* 0x00 */
    f32 r;              /* 0x0C */
    s32 bone;           /* 0x10 */
} HitSphere;

void func_001913A0(f32 *out, const f32 *v, const f32 *m);

typedef struct {
    f32 x, y, z;
} Vec3f;

/* Where o's hit spheres are this frame (into 0x1DC, their number into 0x1E0), by its bones. */
void func_005AB840(u8 *o);
#ifdef NON_MATCHING   /* the original keeps &p.y and &p.z in s registers */
void func_005AB840(u8 *o) {
    HitSphere *h = *(HitSphere **)(o + 0x1D8);
    f32 *out;
    s32 n;
    f32 *m;
    Vec3f p;

    if (h == NULL) {
        return;
    }
    out = *(f32 **)(o + 0x1DC);
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        m = *(f32 **)(*(u8 **)(o + 0x34) + 0x820 + h->bone * 4);
        func_001913A0(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
    o[0x1E0] = n;
}
#endif

/* The same for a thing, by its own matrix (0x50). */
void func_005AB930(u8 *o);
#ifdef NON_MATCHING   /* the original keeps &p.y and &p.z in s registers; loop layout */
void func_005AB930(u8 *o) {
    HitSphere *h = *(HitSphere **)(o + 0x1D8);
    f32 *out;
    s32 n;
    f32 *m;
    Vec3f p;

    if (h == NULL) {
        return;
    }
    out = *(f32 **)(o + 0x1DC);
    m = (f32 *)(o + 0x50);
    for (n = 0; h->r != -1.0f; h++, out += 3) {
        func_001913A0(&p.x, h->off, m);
        n++;
        out[0] = p.x + m[12];
        out[1] = p.y + m[13];
        out[2] = p.z + m[14];
    }
    o[0x1E0] = n;
}
#endif

extern Hit *D_00386750[0x40];   /* the free ones */
extern s16 D_0023BD98;          /* how many */
extern Hit *D_0023BD9C;         /* the list's last */
void *memset(void *p, s32 c, u32 n);

/* A free attack slot, cleared and put at the end of the list (last) or its start; NULL when
   none is left. */
Hit *func_005A97C0(s32 last) {
    Hit *h;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    h = D_00386750[D_0023BD98];
    memset(h, 0, 0x40);
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = h;
        D_0023BDA0 = h;
        h->prev = NULL;
        h->next = NULL;
    } else if (last == 0) {
        h->next = D_0023BDA0;
        h->prev = NULL;
        D_0023BDA0->prev = h;
        D_0023BDA0 = h;
    } else {
        h->next = NULL;
        h->prev = D_0023BD9C;
        D_0023BD9C->next = h;
        D_0023BD9C = h;
    }
    return h;
}
extern HitDef2 D_006E7C90[];
extern HitDef D_006EBFA0[];
extern HitDef2 D_006E0750[];
extern HitDef D_006E2090[];
extern HitDef2 D_006D6010[];
extern HitDef D_006D6120[];

/* Starts attack id of kind (0 characters', 1 enemies', 2 others') for attacker o (its target at
   0x28). */
void func_005A9960(u8 *o, s32 id, u8 kind) {
    Hit *h = func_005A97C0(1);
    HitDef2 *d;

    if (h == NULL) {
        return;
    }
    if (FIELD(o, u8 *, 0x28) != NULL) {
        h->target = FIELD(o, u8 *, 0x28);
    } else {
        h->target = NULL;
    }
    h->owner = o;
    switch (kind) {
    case 0:
        d = &D_006E7C90[id];
        h->def = &D_006EBFA0[d->def];
        h->id = d->id;
        break;
    case 1:
        d = &D_006E0750[id];
        h->def = &D_006E2090[d->def];
        h->id = id;
        break;
    case 2:
        d = &D_006D6010[id];
        h->def = &D_006D6120[d->def];
        h->id = id;
        break;
    }
    h->active = 1;
    h->def2 = d;
    h->delay = d->delay;
    h->count = d->count;
    h->unk19 = d->unkC;
    h->unk1A = d->unkD;
    h->kind = kind;
    h->unk2B = 0;
    h->hits = 0;
    h->wait = 0;
}

/* Takes attack h off the list and frees its slot; 0 when every slot is free already. */
s32 func_005A9890(Hit *h) {
    if (D_0023BD98 == 0x40) {
        return 0;
    }
    h->active = 0;
    D_00386750[D_0023BD98] = h;
    D_0023BD98++;
    if (D_0023BDA0 == h) {
        if (h->next == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            h->next->prev = NULL;
            D_0023BDA0 = h->next;
        }
        return 1;
    }
    if (D_0023BD9C == h) {
        if (h->prev == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            h->prev->next = NULL;
            D_0023BD9C = h->prev;
        }
        return 1;
    }
    h->prev->next = h->next;
    h->next->prev = h->prev;
    return 1;
}

extern u8 D_004747C0[][0x60];
s32 func_0054AB30(f32 r, Hit *h, f32 *from, f32 *to);
s32 func_0054DB30(f32 r, f32 *from, f32 *to, f32 *pos, f32 *at, s32 mask, s32 b, u32 *kind);
s32 func_0054D420(f32 *from, f32 *to, f32 *at, f32 *n, s32 a, s32 b, u8 *what);
void func_005ACBE0(Hit *h, f32 *at, f32 *hit, f32 *n, u8 what);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);

/* Attack kind 2 (a moving point with a radius) against the world: the point this frame (on its
   bone, or on the attacker) swept from last frame's. func_0054AB30 first (then done); else, for
   attacks with flag 0x10, the room's breakables (0x24002: k their switch, 1 when it gives way,
   2 with k + 0x10) and walls (0x2FFFF); else the map (result 2). A reaction (func_005ACBE0)
   unless def2 says none for the result. Counts the hits. */
#ifdef NON_MATCHING   /* first draft: same accesses, registers and stack differ */
s32 func_005AA9B0(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done) {
    HitShape *s = d->shape;
    Vec3 to;
    Vec3 from;
    f32 hit[4];
    f32 at[4];
    f32 n[4];
    u32 kind;
    u8 what;
    s32 r = 0;
    u8 ok;
    f32 *m;

    if (o[2] == 2 && o[8] == 3) {
        return 0;
    }
    if (s->bone == 0xFFFF) {
        func_001913A0(&to.x, s->ofs, (f32 *)(o + 0x50));
        to.x += FIELD(o, f32, 0x38);
        to.y += FIELD(o, f32, 0x3C);
        to.z += FIELD(o, f32, 0x40);
    } else {
        m = ((f32 **)(FIELD(o, u8 *, 0x34) + 0x820))[s->bone];
        func_001913A0(&to.x, s->ofs, m);
        to.x += m[12];
        to.y += m[13];
        to.z += m[14];
    }
    if (h->unk2B == 0) {
        from = to;
        h->unk2B = 1;
    } else {
        *(Vec3 *)&from = *(Vec3 *)h->last;
    }
    *(Vec3 *)h->last = to;
    if (func_0054AB30(s->radius, h, &from.x, &to.x) != 0) {
        *done = 1;
    } else {
        if (h->unk19 & 0x10) {
            ok = 0;
            if (!(h->def2->noHit & 8) &&
                func_0054DB30(s->radius, &from.x, &to.x, h->pos, hit, 0x24002, 0, &kind) == 1) {
                *k = ((kind & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_004747C0[*k][1] == 0) {
                        r = 1;
                    }
                } else {
                    *k += 0x10;
                    r = 2;
                }
                h->result = 1;
                *done = 1;
                if (o != NULL && o[2] == 9) {
                    *(Vec3 *)(o + 0x154) = *(Vec3 *)h->pos;
                    *(Vec3 *)(o + 0x160) = *(Vec3 *)hit;
                }
                ok = 1;
            }
            if (!ok && func_0054DB30(s->radius, &from.x, &to.x, h->pos, hit, 0x2FFFF, 0x4002, &kind) == 1) {
                h->result = 1;
                *done = 1;
                if (o != NULL && o[2] == 9) {
                    *(Vec3 *)(o + 0x154) = *(Vec3 *)h->pos;
                    *(Vec3 *)(o + 0x160) = *(Vec3 *)hit;
                }
            }
        }
        if (h->result == 0 && func_0054D420(&from.x, &to.x, at, n, 0, 0, &what) == 1) {
            h->result = 2;
            *done = 1;
            if (o[2] == 9 && what == 0x81) {
                o[0x188] = 1;
            }
        }
        if (h->result != 0 && !(h->def2->noHit & (1 << h->result))) {
            func_005ACBE0(h, at, hit, n, what);
        }
    }
    if (*done) {
        h->hits++;
    }
    return r;
}
#endif

extern u8 D_0023A7CC[];         /* by object type: the attack flags (Hit.unk19) that reach it */
extern u16 D_006F7B60[][4][8];  /* damage by power row, by difficulty, at random */
extern u16 D_006F9120[][4][8];
u16 func_001ADEF0(s32 n);
s32 func_0054AA40(f32 r, f32 rr, f32 *c, f32 *to, f32 *at);
s32 func_00549BB0(f32 r, f32 rr, f32 *from, f32 *to, f32 *c, f32 *at);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
void func_00191750(f32 *v);
s32 func_0054B520(u8 *a, u8 *t);
f32 func_00636990(u8 *a, Hit *h);
s32 func_00578300(f32 f, u8 *t, u8 *a, HitDef2 *d, u8 *k);
s32 func_005785B0(f32 f, u8 *t, u8 *a, HitDef2 *d, u8 *k);
void func_00548D80(u8 *t, Hit *h);
void func_00548E40(u8 *t, Hit *h);
void func_00548DF0(u8 *t);

/* Whether a still point p with radius rr touches the sphere at c (radius r): out the point on
   the sphere toward p (from its centre). */
s32 func_0054AA40(f32 r, f32 rr, f32 *c, f32 *p, f32 *out) {
    f32 v[4];

    if (r + rr < func_00191A70(func_001916E0(c, p))) {
        return 0;
    }
    v[0] = p[0] - c[0];
    v[1] = p[1] - c[1];
    v[2] = p[2] - c[2];
    func_00191750(v);
    out[0] = v[0] * r;
    out[1] = v[1] * r;
    out[2] = v[2] * r;
    return 1;
}

void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_00341140(const f32 *a, const f32 *b, const f32 *p, f32 *out);
void func_00340FC0(f32 len, const f32 *dir, const f32 *base, f32 *out);
f32 func_00341860(f32 x);

/* Whether the segment a-b swept with radius rr touches the sphere at c (radius r): out where it
   first enters it. */
#ifdef NON_MATCHING   /* the length argument is moved into f12 earlier on the two sqrt paths */
s32 func_00549BB0(f32 r, f32 rr, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 u[4];
    f32 w[4];
    f32 q[4];
    f32 d1;
    f32 d2;
    f32 d;
    f32 h;

    func_00340410(u, c, a);
    func_00340410(w, b, a);
    d1 = func_001917C0(u, w);
    func_00340410(u, c, b);
    func_00340410(w, a, b);
    d2 = func_001917C0(u, w);
    if (!(d1 < 0.0f) && !(d2 < 0.0f)) {
        func_00341140(a, b, c, q);
        d = func_001916E0(c, q);
        if (!(d <= rr + r)) {
            return 0;
        }
        if (d < r) {
            h = func_00341860(r * r - d * d);
            if (func_001916E0(a, q) < h) {
                out[0] = a[0];
                out[1] = a[1];
                out[2] = a[2];
            } else {
                func_00340410(u, a, q);
                func_00340FC0(h, u, q, out);
            }
        } else {
            func_00340410(u, q, c);
            func_00340FC0(r, u, c, out);
        }
    } else if (d1 < 0.0f) {
        d = func_001916E0(c, a);
        if (!(d <= rr + r)) {
            return 0;
        }
        if (d < r) {
            out[0] = a[0];
            out[1] = a[1];
            out[2] = a[2];
        } else {
            func_00340410(u, a, c);
            func_00340FC0(r, u, c, out);
        }
    } else {
        d = func_001916E0(c, b);
        if (!(d <= rr + r)) {
            return 0;
        }
        if (d < r) {
            func_00341140(a, b, c, q);
            d = func_001916E0(c, q);
            h = func_00341860(r * r - d * d);
            func_00340410(u, a, b);
            func_00340FC0(h, u, q, out);
        } else {
            func_00340410(u, b, c);
            func_00340FC0(r, u, c, out);
        }
    }
    return 1;
}
#endif

/* Who hits whom: 0 a player an enemy, 1 an enemy a player, 2 a player a player, 3 an enemy an
   enemy; 0x63 anything else. */
s32 func_0054B520(u8 *a, u8 *t) {
    u8 at;

    if (a == NULL) {
        return 0x63;
    }
    at = a[2];
    if (at == 0 && t[2] == 2) {
        return 0;
    }
    if (at == 2 && t[2] == 0) {
        return 1;
    }
    if (at == 0 && t[2] == 0) {
        return 2;
    }
    if (at == 2 && t[2] == 2) {
        return 3;
    }
    return 0x63;
}

extern s16 *D_00707390[];       /* by enemy type: % of the damage and the reaction, by attack and range */
extern s16 D_00700090[];        /* by attack: its damage */

/* A player's attack d on thing t (by attacker a, factor f): above id 200 its own damage times
   a's 0xBC4; 128-199 none; else the attack's damage at the enemy type's share for the range
   (near 200, 600), half again for character 1's melee attacks, times a's 0xBC4 and f. k the
   reaction (one stronger for a critical hit). */
#ifdef NON_MATCHING   /* the clamp's and the reaction step's layout; one compare into at */
s32 func_00578300(f32 f, u8 *t, u8 *a, HitDef2 *d, u8 *k) {
    s16 range;
    s16 pct;
    s16 dmg;
    s16 *tbl;
    f32 v;
    f32 dist;

    if (d->id >= 200) {
        *k = d->unk11;
        return d->power2 * FIELD(a, f32, 0xBC4);
    }
    if (d->id >= 0x80) {
        *k = 0;
        return 0;
    }
    dist = func_001916E0((f32 *)(t + 0x38), (f32 *)(a + 0x38));
    if (dist < 200.0f) {
        range = 0;
    } else if (dist < 600.0f) {
        range = 1;
    } else {
        range = 2;
    }
    tbl = D_00707390[t[3]];
    if (tbl != NULL) {
        tbl += (range + d->id * 3) * 2;
        pct = tbl[0];
        *k = tbl[1];
    } else {
        *k = 0;
        pct = 100;
    }
    dmg = pct * D_00700090[d->id] / 100;
    if (a[2] == 0 && a[0xB98] == 1) {
        switch (d->id) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            dmg = 1.5f * dmg;
            break;
        }
    }
    v = dmg * FIELD(a, f32, 0xBC4);
    v *= f;
    if (v < -0x7FFF) {
        v = -0x7FFF;
    } else if (!(v <= 0x7FFF)) {
        v = 0x7FFF;
    }
    dmg = v;
    if (!(f <= 1.0f) && *k < 2) {
        (*k)++;
    }
    return dmg;
}
#endif

/* A chance (def2 stun %) of flag 4 in t's 0x143. */
void func_00548D80(u8 *t, Hit *h) {
    s32 c = h->def2->stun;

    if ((func_001ADEF0(1) & 0xFFFF) % 100 < c) {
        t[0x143] |= 4;
    }
}

/* A strong hit on an enemy or another thing (types 2, 3): its reaction 3 becomes 9. */
#ifdef NON_MATCHING   /* the original leaves a nop in a delay slot and keeps a dead constant */
void func_00548DF0(u8 *t) {
    switch (t[2]) {
    case 2:
    case 3:
        switch (t[0x141]) {
        case 3:
            t[0x141] = 9;
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}
#endif

/* Who hit t with h: the attacker's type and number (enemies by their set) at t's 0x148 /
   0x149, the attacker's holder's (0x28; 0xFF none) at 0x14A / 0x14B; the one who gets the
   credit (the holder, else the attacker) counts the hit (0x116) and keeps t's in its 0x117-0x11A
   (copied to the attacker when it has a holder). */
#ifdef NON_MATCHING   /* first draft: the pointers' registers and the branch layout */
void func_00548E40(u8 *t, Hit *h) {
    u8 *w = FIELD(h->owner, u8 *, 0x28);
    u8 *r = t + 0x11C;
    u8 *a = NULL;
    u8 *c;
    u8 *q;

    t[0x150] = h->kind;
    if (h->owner[2] == 2) {
        r[0x2D] = h->owner[0xB98];
        r[0x2C] = h->owner[2];
    } else {
        r[0x2D] = h->owner[6];
        r[0x2C] = h->owner[2];
    }
    if (w == NULL) {
        r[0x2F] = 0xFF;
        r[0x2E] = 0xFF;
        c = h->owner;
    } else {
        if (w[2] == 2) {
            r[0x2F] = w[0xB98];
            r[0x2E] = w[2];
        } else {
            r[0x2F] = w[6];
            r[0x2E] = w[2];
        }
        c = w;
        a = h->owner;
    }
    c[0x116]++;
    q = c + 0x114;
    if (t[2] == 2) {
        q[4] = t[0xB98];
        q[3] = t[2];
    } else {
        q[4] = t[6];
        q[3] = t[2];
    }
    if (FIELD(t, u8 *, 0x28) == NULL) {
        q[6] = 0xFF;
        q[5] = 0xFF;
    } else if (FIELD(t, u8 *, 0x28)[2] == 2) {
        /* (the original reads c here, not t's holder) */
        q[6] = c[0xB98];
        q[5] = c[2];
    } else {
        q[6] = c[6];
        q[5] = c[2];
    }
    if (a != NULL) {
        a[0x116] = q[2];
        a[0x11A] = q[6];
        a[0x119] = q[5];
        a[0x118] = q[4];
        a[0x117] = q[3];
    }
}
#endif

/* The damage o takes from h (its attacker a), into its record at 0x138 (and 0x14E). */
#define HIT_DAMAGE(o, a, k, f)                                                                \
    do {                                                                                      \
        (o)[0x13F]++;                                                                         \
        a = h->owner;                                                                         \
        if (a[2] == 9) {                                                                      \
            a = FIELD(a, u8 *, 0x28);                                                         \
        }                                                                                     \
        switch ((u8)func_0054B520(a, o)) {                                                    \
        case 0:                                                                               \
            f = func_00636990(a, h);                                                          \
            FIELD(o, s32, 0x138) += (s16)func_00578300(f, o, a, h->def2, &k);                 \
            break;                                                                            \
        case 1:                                                                               \
        case 3:                                                                               \
            FIELD(o, s32, 0x138) += D_006F7B60[h->def2->power2][D_0048BF60.unkBA & 3]         \
                                              [(func_001ADEF0(1) & 0xFFFF) & 7];              \
            FIELD(o, u16, 0x14E) += D_006F9120[h->def2->power2][D_0048BF60.unkBA & 3]         \
                                              [(func_001ADEF0(1) & 0xFFFF) & 7];              \
            k = h->def2->unk11;                                                               \
            break;                                                                            \
        case 2:                                                                               \
            f = func_00636990(a, h);                                                          \
            FIELD(o, s32, 0x138) += (s16)func_005785B0(f, o, a, h->def2, &k);                 \
            break;                                                                            \
        default:                                                                              \
            FIELD(o, s32, 0x138) += h->def2->power2;                                          \
            FIELD(o, u16, 0x14E) += h->def2->unk18;                                           \
            k = h->def2->unk11;                                                               \
            break;                                                                            \
        }                                                                                     \
    } while (0)

#define CLAMP16(x) ((f32)(x) < -32768.0f ? (s32)-32768.0f : (s32)((f32)(x) <= 32767.0f ? (f32)(x) : 32767.0f))

/* An attack's point swept from from to to (radius r) against this frame's targets: each it
   reaches (def2 unkD & 1), or only the nearest, takes its damage and, when stronger than what it
   took already this frame, the attack's details (func_00548D80 / func_00548E40; func_00548DF0
   for a strong one). Returns how many it reached. */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp): registers, the damage stores' addressing */
s32 func_0054AB30(f32 r, Hit *h, f32 *from, f32 *to) {
    f32 at[4];
    f32 best_at[4];
    u32 i;
    u32 j;
    s32 n = 0;
    s32 same;
    s32 one;
    s32 bestj;
    f32 best = 0.0f;
    f32 d;
    f32 f = 1.0f;
    u8 *o;
    u8 *bo;
    u8 *a;
    u8 m;
    u8 k;
    HitSphere *sp;
    f32 *c;

    for (i = 0; i < (u16)D_0023BE08; i++) {
        o = D_003937A0[i];
        if (h->owner == o || FIELD(h->owner, u8 *, 0x28) == o) {
            continue;
        }
        if ((D_0048BF60.unkC6 & 2) && (h->unk19 & 2)) {
            if (o[2] == 0) {
                m = h->unk19 | 5;
                if (FIELD(o, u32, 0xBA0) & 0x80) {
                    if (!(m & 2)) {
                        continue;
                    }
                } else if (!(m & 1)) {
                    continue;
                }
            } else if (!((h->unk19 | 1) & D_0023A7CC[o[2]])) {
                continue;
            }
        } else if (o[2] == 0) {
            if (FIELD(o, u32, 0xBA0) & 0x80) {
                if (!(h->unk19 & 2)) {
                    continue;
                }
            } else if (!(h->unk19 & 1)) {
                continue;
            }
        } else if (!(h->unk19 & D_0023A7CC[o[2]])) {
            continue;
        }
        sp = FIELD(o, HitSphere *, 0x1D8);
        c = FIELD(o, f32 *, 0x1DC);
        same = from[0] == to[0] && from[1] == to[1] && from[2] == to[2];
        one = 0;
        for (j = 0; j < o[0x1E0]; j++, c += 3, sp++) {
            if (one) {
                continue;
            }
            if (same) {
                if (!func_0054AA40(sp->r, r, c, to, at)) {
                    continue;
                }
            } else if (!func_00549BB0(sp->r, r, from, to, c, at)) {
                continue;
            }
            d = func_00191A70(func_001916E0(from, at));
            if (h->def2->unkD & 1) {
                one = 1;
                HIT_DAMAGE(o, a, k, f);
                FIELD(o, s32, 0x138) = CLAMP16(FIELD(o, s32, 0x138));
                if (o[0x13C] < h->def2->power) {
                    o[0x13C] = h->def2->power;
                    o[0x142] = h->def2->id;
                    o[0x143] = h->def2->unk17;
                    func_00548D80(o, h);
                    o[0x13D] = h->def2->unk4;
                    o[0x140] = k;
                    o[0x141] = h->def2->unk12;
                    o[0x14C] = h->def2->unk7;
                    o[0x14D] = h->def2->unk8;
                    FIELD(o, f32, 0x12C) = from[0] - c[0];
                    FIELD(o, f32, 0x130) = from[1] - c[1];
                    FIELD(o, f32, 0x134) = from[2] - c[2];
                    func_00191750((f32 *)(o + 0x12C));
                    FIELD(o, u8 *, 0x11C) = h->owner;
                    FIELD(o, u8 *, 0x144) = h->target;
                    func_00548E40(o, h);
                    *(Vec3 *)(o + 0x120) = *(Vec3 *)at;
                    o[0x13E] = j;
                    if (!(f <= 1.0f)) {
                        func_00548DF0(o);
                    }
                }
            } else if (n == 0 || d < best) {
                best = d;
                bestj = j;
                bo = o;
                *(Vec3 *)best_at = *(Vec3 *)at;
            }
            n++;
        }
    }
    if (n == 0) {
        return n;
    }
    if (!(h->def2->unkD & 1)) {
        HIT_DAMAGE(bo, a, k, f);
        /* (the original clamps the last target looked at, not this one) */
        FIELD(o, s32, 0x138) = CLAMP16(FIELD(o, s32, 0x138));
        if (bo[0x13C] < h->def2->power) {
            bo[0x13C] = h->def2->power;
            bo[0x142] = h->def2->id;
            bo[0x143] = h->def2->unk17;
            func_00548D80(bo, h);
            bo[0x13D] = h->def2->unk4;
            bo[0x140] = k;
            bo[0x141] = h->def2->unk12;
            bo[0x14C] = h->def2->unk7;
            bo[0x14D] = h->def2->unk8;
            FIELD(bo, u8 *, 0x11C) = h->owner;
            FIELD(bo, u8 *, 0x144) = h->target;
            func_00548E40(bo, h);
            *(Vec3 *)(bo + 0x120) = *(Vec3 *)best_at;
            FIELD(bo, f32, 0x12C) = from[0] - c[0];
            FIELD(bo, f32, 0x130) = from[1] - c[1];
            FIELD(bo, f32, 0x134) = from[2] - c[2];
            func_00191750((f32 *)(bo + 0x12C));
            bo[0x13E] = bestj;
            if (!(f <= 1.0f)) {
                func_00548DF0(bo);
            }
        }
    }
    return n;
}
#endif

/* Whether the line a-b touches the sphere at c (radius r): out where it first enters it (a itself
   when it starts inside). */
s32 func_00549A20(f32 r, f32 *a, f32 *b, f32 *c, f32 *out) {
    f32 u[4];
    f32 w[4];
    f32 q[4];
    f32 d;
    f32 h;

    if (func_001916E0(c, a) < r) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return 1;
    }
    func_00340410(u, c, a);
    func_00340410(w, c, b);
    func_00341140(a, b, c, q);
    if (func_001917C0(u, w) < 0.0f) {
        d = func_001916E0(c, q);
        if (!(d <= r)) {
            return 0;
        }
        h = func_00341860(r * r - d * d);
        func_00340410(u, a, q);
        func_00340FC0(h, u, q, out);
        return 1;
    }
    if (!(func_001916E0(c, b) <= r)) {
        return 0;
    }
    d = func_001916E0(c, q);
    h = func_00341860(r * r - d * d);
    func_00340410(u, a, b);
    func_00340FC0(h, u, q, out);
    return 1;
}

/* A player's attack d on another player's character (as func_00578300, but the share comes from
   one table for all). */
#ifdef NON_MATCHING   /* the clamp's and the reaction step's layout; one compare into at (as func_00578300) */
s32 func_005785B0(f32 f, u8 *t, u8 *a, HitDef2 *d, u8 *k) {
    extern s16 D_007074B0[][3][2];
    s16 range;
    s16 pct;
    s16 dmg;
    s16 *tbl;
    f32 v;
    f32 dist;

    if (d->id >= 200) {
        *k = d->unk11;
        return d->power2;
    }
    if (d->id >= 0x80) {
        *k = 0;
        return 0;
    }
    dist = func_001916E0((f32 *)(t + 0x38), (f32 *)(a + 0x38));
    if (dist < 200.0f) {
        range = 0;
    } else if (dist < 600.0f) {
        range = 1;
    } else {
        range = 2;
    }
    tbl = D_007074B0[0][range + d->id * 3];
    pct = tbl[0];
    *k = tbl[1];
    dmg = D_00700090[d->id] * pct / 100;
    if (a[2] == 0 && a[0xB98] == 1) {
        switch (d->id) {
        case 0x22:
        case 0x23:
        case 0x26:
        case 0x27:
        case 0x29:
        case 0x2A:
        case 0x35:
        case 0x36:
        case 0x37:
            dmg = 1.5f * dmg;
            break;
        }
    }
    v = dmg * FIELD(a, f32, 0xBC4);
    v *= f;
    if (v < -0x7FFF) {
        v = -0x7FFF;
    } else if (!(v <= 0x7FFF)) {
        v = 0x7FFF;
    }
    dmg = v;
    if (!(f <= 1.0f) && *k < 2) {
        *k = *k + 1;
    }
    return dmg;
}
#endif

/* Whether h can reach an object of o's kind (0x19: the kinds; characters turned (0xBA0 bit 7)
   count as enemies). */
#define REACHES(h, o, m)                                                                      \
    ((D_0048BF60.unkC6 & 2) && ((h)->unk19 & 2)                                               \
         ? ((o)[2] == 0 ? ((m) = (h)->unk19 | 5, (FIELD(o, u32, 0xBA0) & 0x80) ? (m) & 2 : (m) & 1) \
                        : ((h)->unk19 | 1) & D_0023A7CC[(o)[2]])                               \
         : ((o)[2] == 0 ? ((FIELD(o, u32, 0xBA0) & 0x80) ? (h)->unk19 & 2 : (h)->unk19 & 1)    \
                        : (h)->unk19 & D_0023A7CC[(o)[2]]))

/* What the attack h that hit o at p leaves there: as in func_0054AB30, but the direction is the
   attack's. */
#define TAKE_HIT(o, h, k, f, p, j, whole)                                                     \
    do {                                                                                      \
        (o)[0x13C] = (h)->def2->power;                                                        \
        (o)[0x142] = (h)->def2->id;                                                           \
        (o)[0x143] = (h)->def2->unk17;                                                        \
        func_00548D80(o, h);                                                                  \
        (o)[0x13D] = (h)->def2->unk4;                                                         \
        (o)[0x140] = k;                                                                       \
        (o)[0x141] = (h)->def2->unk12;                                                        \
        (o)[0x14C] = (h)->def2->unk7;                                                         \
        (o)[0x14D] = (h)->def2->unk8;                                                         \
        if (whole) {                                                                          \
            FIELD(o, u8 *, 0x11C) = (h)->owner;                                               \
            FIELD(o, u8 *, 0x144) = (h)->target;                                              \
        }                                                                                     \
        func_00548E40(o, h);                                                                  \
        *(Vec3 *)((o) + 0x120) = *(Vec3 *)(p);                                                \
        *(Vec3 *)out = *(Vec3 *)(p);                                                          \
        FIELD(o, f32, 0x12C) = to[0] - from[0];                                               \
        FIELD(o, f32, 0x130) = to[1] - from[1];                                               \
        FIELD(o, f32, 0x134) = to[2] - from[2];                                               \
        func_00191750((f32 *)((o) + 0x12C));                                                  \
        (o)[0x13E] = j;                                                                       \
        if (!((f) <= 1.0f)) {                                                                 \
            func_00548DF0(o);                                                                 \
        }                                                                                     \
    } while (0)

s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void func_005419D0(f32 *pos, f32 *dir);

#ifdef PLATFORM_PC
/* An enemy is a few balls for a shot, on his head and trunk; legs, lower arms and hands have none, which the original's cone made up for. A shot
   without that help (no_help) which meets no ball is tested against the limbs too: a line from each bone to its parent, as thick as an arm. */
#define LIMB(e) ((e)[3] == 0x2B ? 13.0f : 7.0f)       /* (Thanatos's are thicker) */
static s32 pc_limbs;            /* this shot is one of those */

/* Does the line from-to come within r of the line a-b? at: where on from-to. */
static s32 near_line(const f32 *from, const f32 *to, const f32 *a, const f32 *b, f32 r, f32 *at) {
    f32 d[3], e[3], w[3];
    f32 dd = 0.0f, ee = 0.0f, de = 0.0f, dw = 0.0f, ew = 0.0f, n, s, t, q, far = 0.0f;
    s32 i;

    for (i = 0; i < 3; i++) {
        d[i] = to[i] - from[i];
        e[i] = b[i] - a[i];
        w[i] = from[i] - a[i];
        dd += d[i] * d[i];
        ee += e[i] * e[i];
        de += d[i] * e[i];
        dw += d[i] * w[i];
        ew += e[i] * w[i];
    }
    if (dd < 1.0f || ee < 0.01f) {
        return 0;
    }
    n = dd * ee - de * de;
    s = n > 0.001f * dd * ee ? (de * ew - ee * dw) / n : 0.0f;
    s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
    t = (de * s + ew) / ee;
    if (t < 0.0f || t > 1.0f) {
        t = t < 0.0f ? 0.0f : 1.0f;
        s = (de * t - dw) / dd;
        s = s < 0.0f ? 0.0f : s > 1.0f ? 1.0f : s;
    }
    for (i = 0; i < 3; i++) {
        at[i] = from[i] + d[i] * s;
        q = at[i] - (a[i] + e[i] * t);
        far += q * q;
    }
    return far <= r * r;
}

/* The first limb of the enemy o on the line: where (at), and the ball that is nearest to it (what the game takes as hit); -1: none. */
static s32 limb_on(u8 *o, f32 *from, f32 *to, f32 *at) {
    FlBone *b = FIELD(FIELD(o, u8 *, 0x34), FlBone *, 0x820);
    f32 *c = FIELD(o, f32 *, 0x1DC);
    f32 here[4], end[3];
    f32 best = 0.0f, d, more, len;
    s32 r = -1, found = 0, i, n;

    for (n = 0; b != NULL && n < 128; n++) {
        if (b->parent != NULL) {
            const f32 *me = (const f32 *)b->world + 12, *up = (const f32 *)b->parent->world + 12;

            len = 0.0f;
            for (i = 0; i < 3; i++) {
                len += (me[i] - up[i]) * (me[i] - up[i]);
            }
            len = sqrtf(len);
            /* a hand or a foot goes on after its joint */
            more = b->child != NULL || len < 1.0f ? 0.0f : len < 25.0f ? 0.6f : 15.0f / len;
            for (i = 0; i < 3; i++) {
                end[i] = me[i] + (me[i] - up[i]) * more;
            }
            if (len < 200.0f && near_line(from, to, up, end, LIMB(o), here)) {
                d = func_001916E0(from, here);
                if (!found || d < best) {
                    found = 1;
                    best = d;
                    *(Vec3 *)at = *(Vec3 *)here;
                }
            }
        }
        if (b->child != NULL) {
            b = b->child;
            continue;
        }
        while (b != NULL && b->next == NULL) {
            b = b->parent;
        }
        if (b != NULL) {
            b = b->next;
        }
    }
    for (i = 0; found && i < o[0x1E0]; i++, c += 3) {
        d = func_001916E0(at, c);
        if (r < 0 || d < best) {
            r = i;
            best = d;
        }
    }
    return r;
}
#endif

/* A shot from from to to (radius r, 0 a line) against this frame's targets: each it goes through
   (def2 unkD & 1), or only the nearest, takes its damage (as in func_0054AB30); def2's 0x20: only
   what nothing hides. out gets where. A bullet that goes on leaves blood behind them
   (func_005419D0). Returns how many it reached. */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp) */
s32 func_00549EA0(f32 r, Hit *h, f32 *from, f32 *to, f32 *out) {
    f32 at[4];
    f32 best_at[4];
    f32 v[4];
    u32 i;
    u32 j;
    s32 n = 0;
    s32 mine;
    s32 wall;
    s32 bestj = 0;
    f32 best = 0.0f;
    f32 near;
    f32 d;
    f32 f = 1.0f;
    u8 *o = NULL;
    u8 *bo = NULL;
    u8 *a;
    u8 m;
    u8 k;
    HitSphere *sp;
    f32 *c;

    for (i = 0; i < (u16)D_0023BE08; i++) {
        o = D_003937A0[i];
        if (h->owner == o || FIELD(h->owner, u8 *, 0x28) == o) {
            continue;
        }
        if (!REACHES(h, o, m)) {
            continue;
        }
        near = 0.0f;
        sp = FIELD(o, HitSphere *, 0x1D8);
        c = FIELD(o, f32 *, 0x1DC);
        mine = 0;
        for (j = 0; j < o[0x1E0]; j++, c += 3, sp++) {
            if ((h->def2->noHit & 0x20) && func_00549860(from, c, 0x2FFFF, 0, &wall) == 1) {
                continue;
            }
            if (!(r <= 0.0f)) {
                if (!func_00549BB0(sp->r, r, from, to, c, at)) {
                    continue;
                }
            } else if (!func_00549A20(sp->r, from, to, c, at)) {
                continue;
            }
            d = func_00191A70(func_001916E0(from, at));
            if (h->def2->unkD & 1) {
                if (mine == 0 || d < near) {
                    near = d;
                    bestj = j;
                    bo = o;
                    *(Vec3 *)best_at = *(Vec3 *)at;
                }
                mine++;
            } else if (n == 0 || d < best) {
                best = d;
                bestj = j;
                bo = o;
                *(Vec3 *)best_at = *(Vec3 *)at;
            }
            n++;
        }
        if (mine != 0 && (h->def2->unkD & 1)) {
            HIT_DAMAGE(bo, a, k, f);
            FIELD(bo, s32, 0x138) = CLAMP16(FIELD(bo, s32, 0x138));
            if (bo[0x13C] < h->def2->power) {
                TAKE_HIT(bo, h, k, f, best_at, bestj, 0);
            }
        }
    }
#ifdef PLATFORM_PC
    if (n == 0 && pc_limbs) {
        for (i = 0; i < (u16)D_0023BE08; i++) {
            u8 *e = D_003937A0[i];
            s32 ball;

            if (e[2] != 2 || e[0x1E0] == 0 || FIELD(e, u8 *, 0x34) == NULL || !REACHES(h, e, m)) {
                continue;
            }
            ball = limb_on(e, from, to, at);
            if (ball < 0 || ((h->def2->noHit & 0x20) && func_00549860(from, at, 0x2FFFF, 0, &wall) == 1)) {
                continue;
            }
            if (h->def2->unkD & 1) {        /* (it goes on through him) */
                HIT_DAMAGE(e, a, k, f);
                FIELD(e, s32, 0x138) = CLAMP16(FIELD(e, s32, 0x138));
                if (e[0x13C] < h->def2->power) {
                    TAKE_HIT(e, h, k, f, at, ball, 0);
                }
                *(Vec3 *)best_at = *(Vec3 *)at;
                bo = e;
                n++;
                continue;
            }
            d = func_00191A70(func_001916E0(from, at));
            if (n == 0 || d < best) {
                best = d;
                bestj = ball;
                bo = o = e;
                *(Vec3 *)best_at = *(Vec3 *)at;
            }
            n = 1;
        }
    }
#endif
    if (n != 0 && !(h->def2->unkD & 1)) {
        HIT_DAMAGE(bo, a, k, f);
        /* (the original clamps the last target looked at, not this one) */
        FIELD(o, s32, 0x138) = CLAMP16(FIELD(o, s32, 0x138));
        if (bo[0x13C] < h->def2->power) {
            TAKE_HIT(bo, h, k, f, best_at, bestj, 1);
        }
    }
    if (n != 0 && !(r <= 0.0f) && !(h->def2->noHit & 1) && bo != NULL) {
        if (bo[2] == 0 && (FIELD(bo, u32, 0xBA0) & 8)) {
            return n;
        }
        if (bo[2] == 2 && (FIELD(bo, u32, 0xC94) & 0x1000)) {
            return n;
        }
        func_00340410(v, to, from);
        if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
            v[0] = 1.0f;
        } else {
            func_00191750(v);
        }
        func_005419D0(out, v);
    }
    return n;
}
#endif

/* Where a shot goes: from a point (on a bone, or the attacker's body), a direction, a length. */
typedef struct {
    f32 ofs[3];         /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 radius;         /* 0x18 */
    u16 length;         /* 0x1A */
    u16 bone;           /* 0x1C: 0xFFFF none */
} ShotShape;

s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, u32 *kind);
void func_00341250(f32 *from, f32 *to);
void func_005ACBE0(Hit *h, f32 *wall, f32 *normal, f32 *wallNormal, u8 what);

#ifdef PLATFORM_PC
#include "pcport.h"
s32 func_001AF540();
/* With a crosshair our own shots are as thin as what it is on, with the mouse just a line; a flame or a jet stays as wide as it is. */
static f32 shot_width(ShotShape *s, u8 *shot) {
    u8 *who = FIELD(shot, u8 *, 0x28);

    if (shot[2] != 9 || s->length < 1000 || who == NULL || !pc_third_person() || func_001AF540(who) != 1) {
        return s->radius;
    }
    return pc_exact_shots() ? 1.0f : 8.0f;
}

/* A bullet (Shot.kind 1) that hit nobody goes on as a cone, 200 wide at 1000: the original's help with aiming. Not with the mouse, where one
   aims exactly; then it only shows where it meets the wall. The shotguns' cone (their line is but 100 long) is their spread, and stays. */
static s32 no_help(ShotShape *s, u8 *shot) {
    u8 *who = FIELD(shot, u8 *, 0x28);

    return shot[2] == 9 && shot[4] == 1 && s->length >= 1000 && who != NULL && func_001AF540(who) == 1 && pc_exact_shots();
}
#endif

/* A shot (HitDef kind 3): its line is cut at the first thing it can't go through (flag 0x10: the
   room's things and doors, which may take the damage themselves: 1 a door, 2 another, *k which)
   and at the walls; then the targets on it (func_00549EA0), else what the wall shows
   (func_005ACBE0). *done when it hit anything. */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp) */
s32 func_005AAE60(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done) {
    ShotShape *s = (ShotShape *)d->shape;
    s32 r = 0;
    u8 what;
    u32 kind;
    Vec3 from;
    Vec3 to;
    f32 normal[4];
    f32 wallNormal[4];
    Vec3 wall;
    Vec3 at;
    f32 *m;

    if (s->bone == 0xFFFF) {
        func_001913A0(&from.x, s->ofs, (f32 *)(o + 0x50));
        from.x += FIELD(o, f32, 0x38);
        from.y += FIELD(o, f32, 0x3C);
        from.z += FIELD(o, f32, 0x40);
        func_001913A0(&to.x, s->dir, (f32 *)(o + 0x50));
    } else {
        m = FIELD(FIELD(o, u8 *, 0x34) + s->bone * 4, f32 *, 0x820);
        func_001913A0(&from.x, s->ofs, m);
        from.x += m[12];
        from.y += m[13];
        from.z += m[14];
        func_001913A0(&to.x, s->dir, m);
    }
    to.x = from.x + to.x * s->length;
    to.y = from.y + to.y * s->length;
    to.z = from.z + to.z * s->length;
    func_00341250(&from.x, &to.x);
    what = 0;
    if ((h->unk19 & 0x10) && func_005494C0(&from.x, &to.x, h->pos, normal, 0x2FFFF, 0, &kind) == 1) {
        if ((kind & 0x4002) && !(h->def2->noHit & 8)) {
            *k = (((kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
            if (kind & 2) {
                if (D_00470090[0x4731 + *k * 0x60] == 0) {
                    r = 1;
                }
            } else {
                r = 2;
                *k += 0x10;
            }
        }
        to = *(Vec3 *)h->pos;
        h->result = 1;
        *done = 1;
    }
    if (func_0054D420(&from.x, &to.x, &wall.x, wallNormal, 0, 0, &what) == 1) {
        to = wall;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o[2] == 9 && what == 0x81) {
            o[0x188] = 1;
        }
    }
#ifdef PLATFORM_PC
    pc_limbs = no_help(s, o);
    kind = func_00549EA0(shot_width(s, o), h, &from.x, &to.x, &at.x);
    pc_limbs = 0;
    if (kind) {
#else
    if (func_00549EA0(s->radius, h, &from.x, &to.x, &at.x)) {
#endif
        h->result = 0;
        *done = 1;
        to = at;
        r = 0;
    } else if (h->result != 0 && !(h->def2->noHit & (1 << h->result))) {
        func_005ACBE0(h, &wall.x, normal, wallNormal, what);
    }
    if (*done != 0) {
        h->hits++;
    }
    return r;
}
#endif

/* An attack that hit no one but the room: its result noted on the attacker (0x116; no targets in
   0x117-0x11A), and on the attack's own object when someone holds it. */
#ifdef NON_MATCHING   /* the second 0xFF in its own register */
void func_00548FC0(Hit *h) {
    u8 *o = h->owner;
    u8 *w = FIELD(o, u8 *, 0x28);
    u8 *own = NULL;

    if (w != NULL) {
        own = o;
        o = w;
    }
    o[0x116] = h->result;
    o[0x117] = 0xFF;
    o[0x118] = 0xFF;
    o[0x119] = 0xFF;
    o[0x11A] = 0xFF;
    if (own != NULL) {
        own[0x116] = o[0x116];
        own[0x117] = 0xFF;
        own[0x118] = 0xFF;
        own[0x119] = 0xFF;
        own[0x11A] = 0xFF;
    }
}
#endif

f32 func_00191B50(f32 y, f32 x);
void func_00191B80(f32 *s, f32 *c, f32 x);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);

/* Whether the sphere at c (radius r) touches the cone from its point apex along dir (length len,
   radius wide at its end): out a point of it (when the sphere is off the axis, only the offset from the
   point). */
s32 func_006BDEA0(f32 r, f32 len, f32 wide, f32 *c, f32 *apex, f32 *dir, f32 *out);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
s32 func_006BDEA0(f32 r, f32 len, f32 wide, f32 *c, f32 *apex, f32 *dir, f32 *out) {
    f32 sn;
    f32 cs;
    Vec3 axis;
    f32 v[4];
    f32 u[4];
    f32 w[4];
    f32 e;
    f32 uu;
    f32 vv;
    f32 h;
    f32 t;
    f32 k;
    s32 in = 0;

    if (c == NULL || apex == NULL || dir == NULL) {
        return 0;
    }
    if (r <= 0.0f) {
        return 0;
    }
    if (len <= 0.0f || wide <= 0.0f) {
        return 0;
    }
    func_00191B80(&sn, &cs, func_00191B50(wide, len));
    if (sn == 0.0f || cs == 0.0f) {
        return 0;
    }
    if (!(func_001916E0(c, apex) <= r + len / cs)) {
        return 0;
    }
    axis = *(Vec3 *)dir;
    func_00191750(&axis.x);
    func_00340560(v, c, apex);
    func_003405D0(r / sn, u, &axis.x);
    func_003404F0(u, u, v);
    e = func_001917C0(u, &axis.x);
    uu = u[0] * u[0] + u[1] * u[1] + u[2] * u[2];
    vv = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(e <= 0.0f) && !(e * e < uu * (cs * cs))) {
        e = -func_001917C0(v, &axis.x);
        in = 1;
        if (!(e <= 0.0f) && !(e * e < vv * (sn * sn))) {
            in = vv <= r * r;
        }
    }
    if (!in) {
        return 0;
    }
    e = func_001917C0(v, &axis.x);
    if (vv <= r * r || (!(e * e < vv * (cs * cs)) && !(e <= 0.0f))) {
        func_003405D0(-(r / func_00341860(vv)), w, v);
        func_003404F0(out, c, w);
        return 1;
    }
    h = func_00341860(func_00191A70(vv - e * e));
    t = cs * e + sn * h;
    t = t - func_00341860(r * r + (t * t - vv));
    func_003405D0(-e, w, &axis.x);
    func_003404F0(w, w, v);
    k = sn / h;
    out[0] = t * (cs * axis.x + k * w[0]);
    out[1] = t * (cs * axis.y + k * w[1]);
    out[2] = t * (cs * axis.z + k * w[2]);
    return 1;
}
#endif

/* A spread of shot from from along dir (len long, of radius wide at its
   end) against this frame's targets: as
   func_0054AB30, by func_006BDEA0; def2's 0x20: only what nothing hides. */
s32 func_0054B5C0(f32 wide, f32 len, Hit *h, f32 *from, f32 *dir);
#ifdef NON_MATCHING   /* first draft (checked with accesscmp) */
s32 func_0054B5C0(f32 wide, f32 len, Hit *h, f32 *from, f32 *dir) {
    f32 at[4];
    f32 best_at[4];
    u32 i;
    u32 j;
    s32 n = 0;
    s32 one;
    s32 wall;
    s32 bestj = 0;
    f32 best = 0.0f;
    f32 d;
    f32 f = 1.0f;
    u8 *o = NULL;
    u8 *bo = NULL;
    u8 *a;
    u8 m;
    u8 k;
    HitSphere *sp;
    f32 *c = NULL;

    for (i = 0; i < (u16)D_0023BE08; i++) {
        o = D_003937A0[i];
        if (h->owner == o || FIELD(h->owner, u8 *, 0x28) == o) {
            continue;
        }
        if (!REACHES(h, o, m)) {
            continue;
        }
        sp = FIELD(o, HitSphere *, 0x1D8);
        c = FIELD(o, f32 *, 0x1DC);
        one = 0;
        for (j = 0; j < o[0x1E0]; j++, c += 3, sp++) {
            if (one) {
                continue;
            }
            if ((h->def2->noHit & 0x20) && func_00549860(from, c, 0x2FFFF, 0, &wall) == 1) {
                continue;
            }
            if (func_006BDEA0(sp->r, len, wide, c, from, dir, at) != 1) {
                continue;
            }
            d = func_00191A70(func_001916E0(from, at));
            if (h->def2->unkD & 1) {
                one = 1;
                HIT_DAMAGE(o, a, k, f);
                FIELD(o, s32, 0x138) = CLAMP16(FIELD(o, s32, 0x138));
                if (o[0x13C] < h->def2->power) {
                    o[0x13C] = h->def2->power;
                    o[0x142] = h->def2->id;
                    o[0x143] = h->def2->unk17;
                    func_00548D80(o, h);
                    o[0x13D] = h->def2->unk4;
                    o[0x140] = k;
                    o[0x141] = h->def2->unk12;
                    o[0x14C] = h->def2->unk7;
                    o[0x14D] = h->def2->unk8;
                    FIELD(o, f32, 0x12C) = from[0] - c[0];
                    FIELD(o, f32, 0x130) = from[1] - c[1];
                    FIELD(o, f32, 0x134) = from[2] - c[2];
                    func_00191750((f32 *)(o + 0x12C));
                    FIELD(o, u8 *, 0x11C) = h->owner;
                    FIELD(o, u8 *, 0x144) = h->target;
                    func_00548E40(o, h);
                    *(Vec3 *)(o + 0x120) = *(Vec3 *)at;
                    o[0x13E] = j;
                    if (!(f <= 1.0f)) {
                        func_00548DF0(o);
                    }
                }
            } else if (n == 0 || d < best) {
                best = d;
                bestj = j;
                bo = o;
                *(Vec3 *)best_at = *(Vec3 *)at;
            }
            n++;
        }
    }
    if (n == 0) {
        return n;
    }
    if (!(h->def2->unkD & 1)) {
        HIT_DAMAGE(bo, a, k, f);
        /* (the original clamps the last target looked at, not this one, and points the hit from
           that one's last sphere) */
        FIELD(o, s32, 0x138) = CLAMP16(FIELD(o, s32, 0x138));
        if (bo[0x13C] < h->def2->power) {
            bo[0x13C] = h->def2->power;
            bo[0x142] = h->def2->id;
            bo[0x143] = h->def2->unk17;
            func_00548D80(bo, h);
            bo[0x13D] = h->def2->unk4;
            bo[0x140] = k;
            bo[0x141] = h->def2->unk12;
            bo[0x14C] = h->def2->unk7;
            bo[0x14D] = h->def2->unk8;
            FIELD(bo, u8 *, 0x11C) = h->owner;
            FIELD(bo, u8 *, 0x144) = h->target;
            func_00548E40(bo, h);
            *(Vec3 *)(bo + 0x120) = *(Vec3 *)best_at;
            FIELD(bo, f32, 0x12C) = from[0] - c[0];
            FIELD(bo, f32, 0x130) = from[1] - c[1];
            FIELD(bo, f32, 0x134) = from[2] - c[2];
            func_00191750((f32 *)(bo + 0x12C));
            bo[0x13E] = bestj;
            if (!(f <= 1.0f)) {
                func_00548DF0(bo);
            }
        }
    }
    return n;
}
#endif

/* The room's things and doors in a shot's way (flag 0x10), as in func_005AAE60: to is cut there. */
#define THINGS_IN_WAY(h, k, done, r, from, to, normal, kind)                                  \
    if (((h)->unk19 & 0x10) &&                                                                \
        func_005494C0(&(from).x, &(to).x, (h)->pos, normal, 0x2FFFF, 0, &(kind)) == 1) {      \
        if (((kind) & 0x4002) && !((h)->def2->noHit & 8)) {                                   \
            *(k) = ((((kind) & 0xFFFF0000) >> 16) & 0xF00) >> 8;                              \
            if ((kind) & 2) {                                                                 \
                if (D_00470090[0x4731 + *(k) * 0x60] == 0) {                                  \
                    (r) = 1;                                                                  \
                }                                                                             \
            } else {                                                                          \
                (r) = 2;                                                                      \
                *(k) += 0x10;                                                                 \
            }                                                                                 \
        }                                                                                     \
        (to) = *(Vec3 *)(h)->pos;                                                             \
        (h)->result = 1;                                                                      \
        *(done) = 1;                                                                          \
    }

/* Attack kind 4, a spread of shot: like kind 3, but a cone (ShotShape.radius at its end), narrower
   when a wall cuts it short. */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp) */
s32 func_005AB3C0(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done) {
    ShotShape *s = (ShotShape *)d->shape;
    s32 r = 0;
    u8 what = 0;
    u32 kind;
    Vec3 from;
    Vec3 dir;
    Vec3 end;
    Vec3 to;
    f32 normal[4];
    f32 wallNormal[4];
    Vec3 wall;
    f32 len;
    f32 wide;
    f32 *m;

    if (s->bone == 0xFFFF) {
        func_001913A0(&from.x, s->ofs, (f32 *)(o + 0x50));
        from.x += FIELD(o, f32, 0x38);
        from.y += FIELD(o, f32, 0x3C);
        from.z += FIELD(o, f32, 0x40);
        func_001913A0(&dir.x, s->dir, (f32 *)(o + 0x50));
    } else {
        m = FIELD(FIELD(o, u8 *, 0x34) + s->bone * 4, f32 *, 0x820);
        func_001913A0(&from.x, s->ofs, m);
        from.x += m[12];
        from.y += m[13];
        from.z += m[14];
        func_001913A0(&dir.x, s->dir, m);
    }
    len = s->length;
    wide = s->radius;
    end.x = from.x + dir.x * len;
    end.y = from.y + dir.y * len;
    end.z = from.z + dir.z * len;
    to = end;
    THINGS_IN_WAY(h, k, done, r, from, to, normal, kind)
    if (func_0054D420(&from.x, &to.x, &wall.x, wallNormal, 0, 0, &what) == 1) {
        end = wall;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o[2] == 9 && what == 0x81) {
            o[0x188] = 1;
        }
        len = func_001916E0(&from.x, &end.x);
        wide *= len / s->length;
    }
#ifdef PLATFORM_PC
    if (!no_help(s, o) && func_0054B5C0(wide, len, h, &from.x, &dir.x)) {
#else
    if (func_0054B5C0(wide, len, h, &from.x, &dir.x)) {
#endif
        h->result = 0;
        r = 0;
        *done = 1;
    } else if (h->result != 0 && !(h->def2->noHit & (1 << h->result))) {
        func_005ACBE0(h, &wall.x, normal, wallNormal, what);
    }
    if (*done != 0) {
        h->hits++;
    }
    return r;
}
#endif

/* Where a cut goes: as ShotShape without a radius. */
typedef struct {
    f32 ofs[3];         /* 0x00 */
    f32 dir[3];         /* 0x0C */
    u16 length;         /* 0x18 */
    u16 bone;           /* 0x1A: 0xFFFF none */
} LineShape;

/* A line for the debug display (func_00194960). */
typedef struct {
    Vec3 from;          /* 0x00 */
    Vec3 to;            /* 0x0C */
    u32 colour[2];      /* 0x18 */
} DebugLine;

s32 func_001B6980(s32 flag);
void func_0018F7C0(f32 *m);
void func_001AE9C0(s32 id, void *a);
s32 func_00194960(DebugLine *l);

/* Attack kind 1, a line with no radius: as kind 3 (shown when the debug flag 0x3D is set). */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp) */
s32 func_005AA410(Hit *h, u8 *o, HitDef *d, s32 *k, s32 *done) {
    LineShape *s = (LineShape *)d->shape;
    s32 r = 0;
    u8 what = 0;
    u32 kind;
    Vec3 from;
    Vec3 to;
    f32 normal[4];
    f32 wallNormal[4];
    Vec3 wall;
    Vec3 at;
    f32 id[16];
    DebugLine line;
    f32 *m;

    if (s->bone == 0xFFFF) {
        func_001913A0(&from.x, s->ofs, (f32 *)(o + 0x50));
        from.x += FIELD(o, f32, 0x38);
        from.y += FIELD(o, f32, 0x3C);
        from.z += FIELD(o, f32, 0x40);
        func_001913A0(&to.x, s->dir, (f32 *)(o + 0x50));
    } else {
        m = FIELD(FIELD(o, u8 *, 0x34) + s->bone * 4, f32 *, 0x820);
        func_001913A0(&from.x, s->ofs, m);
        from.x += m[12];
        from.y += m[13];
        from.z += m[14];
        func_001913A0(&to.x, s->dir, m);
    }
    to.x = from.x + to.x * s->length;
    to.y = from.y + to.y * s->length;
    to.z = from.z + to.z * s->length;
    func_00341250(&from.x, &to.x);
    THINGS_IN_WAY(h, k, done, r, from, to, normal, kind)
    if (func_0054D420(&from.x, &to.x, &wall.x, wallNormal, 0, 0, &what) == 1) {
        to = wall;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o[2] == 9 && what == 0x81) {
            o[0x188] = 1;
        }
    }
    if (func_00549EA0(0.0f, h, &from.x, &to.x, &at.x)) {
        h->result = 0;
        *done = 1;
        to = at;
        r = 0;
    } else if (h->result != 0 && !(h->def2->noHit & (1 << h->result))) {
        func_005ACBE0(h, &wall.x, normal, wallNormal, what);
    }
    if (func_001B6980(0x3D)) {
        func_0018F7C0(id);
        func_001AE9C0(0x1A, id);
        line.colour[1] = 0xFFFF0000;
        line.colour[0] = 0xFFFF0000;
        line.from = from;
        line.to = to;
        func_00194960(&line);
    }
    if (*done != 0) {
        h->hits++;
    }
    return r;
}
#endif

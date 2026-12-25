#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"

/* GAME.BIN: scenario 0x23's sounds of the rooms' moving parts (D_006FD720, D_006FD7C0), and the shutters
   sinking in as they are hit (func_006A3850, made by func_00545EB0). */

extern u8 *D_0023BDDC;          /* the room parts that move */
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048ADD0[];
extern u8 D_00470090[];         /* the room's parts: a matrix each (from 0xB20) */
extern f32 D_00239DBC;
extern f32 D_00239DC0;

#define MATRIX(n) (D_00470090 + 0xB20 + ((n) << 6))

u16 func_001ADEF0(s32 which);
void func_001B6FD0(void *pos, s32 se);
void func_001B70B0(void *pos, s32 a);
void func_001B7A00(f32 *pos, s32 se);
void func_001B7EA0(s32 id, s32 a, s32 b, f32 *pos);
void func_0018FAB0(f32 *v, Mat44 *m);
void func_001913A0(f32 *out, f32 *v, f32 *m);
s32 func_005436F0(void *t);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);

/* The part with number n, or NULL. */
#define FIND_PART(p, n)                                                              \
    for (p = D_0023BDDC; p != NULL; p = FIELD(p, u8 *, 0x1C)) {                      \
        if (*(s8 *)p != 0 && p[0x30] == (n)) {                                       \
            break;                                                                   \
        }                                                                            \
    }

/* Where it is. */
#define PART_AT(v, p)                         \
    func_0018FAB0(&v.x, FIELD(p, Mat44 *, 0x1F0)); \
    v.x += FIELD(p, f32, 0x38);               \
    v.y += FIELD(p, f32, 0x3C);               \
    v.z += FIELD(p, f32, 0x40);

extern u16 D_0023B178[2];
extern s16 D_006FD748[2][3];    /* how far each has turned at its two ends */

/* A part's, at either end of its swing. */
void func_006A2DF0(Obj250L *o) {
    u8 *p;
    s32 a;
    s32 hit;
    Vec3 v;

    switch (o->unk8[0]) {
    case 0:
        FIND_PART(p, D_0023B178[o->unk4])
        if (p == NULL) {
            o->unk8[0] = 2;
            break;
        }
        o->target = p;
        o->unkC = 0;
        o->unkE = 0;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        p = o->target;
        a = FIELD(p, s16, 0x92);
        hit = 0;
        if (o->unkE == 0) {
            if (a > D_006FD748[0][o->unk4]) {
                hit = 1;
            }
        } else if (a < D_006FD748[o->unk4][0]) {
            hit = 1;
        }
        if (hit) {
            PART_AT(v, p)
            func_001B6FD0(&v, 0x40);
            o->unkC = 10;
            o->unkE ^= 1;
            o->unk8[0] = 2;
        }
        break;
    case 2:
        if (o->unkC == 0) {
            o->unk8[0] = 1;
        } else {
            o->unkC--;
        }
        break;
    case 3:
        func_005436F0(o);
        break;
    }
}

extern Vec3 D_006FD758;

/* Creaks, every 30 frames. */
void func_006A2FC0(Obj250L *o) {
    Vec3 v = D_006FD758;

    switch (o->unk8[0]) {
    case 0:
        o->unkC = 0;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        if (o->unkC == 0) {
            if (func_001ADEF0(1) & 1) {
                func_001B6FD0(&v, 0x2E);
            } else {
                func_001B6FD0(&v, 0x2F);
            }
            o->unkC = 30;
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}

/* Part 0x10's, when it turns back. */
void func_006A30A0(Obj250L *o) {
    Vec3 v;
    u8 *p;

    switch (o->unk8[0]) {
    case 0:
        FIND_PART(p, 0x10)
        if (p == NULL) {
            o->unk8[0] = 2;
            break;
        }
        o->target = p;
        o->unkC = 8;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        p = o->target;
        PART_AT(v, p)
        if (o->unkC == 0) {
            if (FIELD(p, f32, 0x214) <= 0.0f) {
                func_001B6FD0(&v, 0x44);
                o->unkC = 20;
            }
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}

typedef struct {
    s16 n[4];
} FourParts;
extern FourParts D_0023B180;

/* A part's, while it swings. */
void func_006A31E0(Obj250L *o);
#ifdef NON_MATCHING   /* registers */
void func_006A31E0(Obj250L *o) {
    FourParts which = D_0023B180;
    Vec3 v;
    u8 *p;

    switch (o->unk8[0]) {
    case 0:
        if (D_00306590.unk1A == 0x23 && D_00306590.unk1C == 0x11 && o->unk4 == 1) {
            o->unk4 = 2;
        }
        FIND_PART(p, which.n[o->unk4])
        if (p == NULL) {
            o->unk8[0] = 2;
            break;
        }
        o->target = p;
        o->unkC = 8;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        p = o->target;
        PART_AT(v, p)
        if (o->unkC == 0) {
            if (FIELD(p, f32, 0x218) <= D_00239DC0 || FIELD(p, f32, 0x21C) <= D_00239DC0) {
                func_001B6FD0(&v, (func_001ADEF0(1) & 1) + 0x39);
                o->unkC = 4;
            }
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}
#endif

typedef struct {
    f32 at[2][3];
} TwoPlaces;
extern TwoPlaces D_006FD770;

void func_006A3390(Obj250L *o) {
    TwoPlaces s = D_006FD770;

    if (D_0048AD90[0] & 0x40000) {
        func_001B6FD0(NULL, 0x49);
    } else if (o->unk4 == 1) {
        func_001B7EA0(0x47, 0, 0, s.at[0]);
    }
    if (o->unk4 == 2 && (D_0048ADD0[0] & 0x80000)) {
        func_001B7EA0(0x68, 0, 0, s.at[1]);
    }
    func_005436F0(o);
}

extern Vec3 D_006FD788;

void func_006A3460(Obj250L *o) {
    Vec3 v = D_006FD788;

    func_001B7A00(&v.x, 8);
    func_005436F0(o);
}

typedef struct {
    s32 id[2];
} TwoIds;
extern TwoPlaces D_006FD7A0;
extern TwoIds D_0023B188;

void func_006A34B0(Obj250L *o) {
    TwoPlaces s = D_006FD7A0;
    TwoIds ids = D_0023B188;

    func_001B7EA0(ids.id[o->unk4], 0, 0, s.at[o->unk4]);
    func_005436F0(o);
}

/* From event 11 on. */
void func_006A3530(Obj250L *o) {
    if (D_0048AD90[0] & 0x100000) {
        func_001B70B0(NULL, 0x20);
        func_005436F0(o);
    }
}

extern u16 D_0023B190[4];

/* One of two creaks at v. */
#define CREAK(v)                      \
    if (func_001ADEF0(1) & 1) {       \
        func_001B6FD0(v, 0x2E);       \
    } else {                          \
        func_001B6FD0(v, 0x2F);       \
    }

void func_006A3580(Obj250L *o) {
    Vec3 v;
    u8 *p;

    switch (o->unk8[0]) {
    case 0:
        FIND_PART(p, D_0023B190[o->unk4])
        if (p == NULL) {
            o->unk8[0] = 2;
            break;
        }
        o->target = p;
        o->unkC = 0;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        p = o->target;
        PART_AT(v, p)
        if (o->unkC == 0) {
            if (o->unk4 != 0) {
                if (v.y < -799) {
                    CREAK(&v)
                    o->unkC = 30;
                }
            } else if (FIELD(p, f32, 0x21C) < -0.5f && !(FIELD(p, f32, 0x21C) <= D_00239DBC)) {
                CREAK(&v)
                o->unkC = 10;
            }
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}

extern Vec3 D_006FD7E0;

void func_006A3770(Obj250L *o) {
    Vec3 v = D_006FD7E0;

    switch (o->unk8[0]) {
    case 0:
        o->unkC = 0;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        if (o->unkC == 0) {
            CREAK(&v)
            o->unkC = 30;
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}

typedef struct {
    f32 x;
    s32 at;             /* frame (the end: < 0) */
} Slide;
extern Slide *D_0023B198[];     /* how far a part slides, by kind */

/* A room part (0x06) sliding by keys, there and (after 0x12 frames) back; then its maker's 0x74 lets go. */
void func_006A3850(Obj250L *o);
#ifdef NON_MATCHING   /* first draft */
void func_006A3850(Obj250L *o) {
    Vec3 v;
    f32 ofs[3];
    Slide *k;
    u8 *m;
    s32 at;
    s32 i;

    switch (o->unk8[0]) {
    case 0:
        o->unk8[0]++;
        o->unkC = 0;
        o->unkE = 0;
        *(Mat44 *)&o->unk30 = *(Mat44 *)MATRIX(o->unk6);
        func_005A79E0(o->unk6, (Mat44 *)&o->unk30);
        func_001B6FD0(MATRIX(o->unk6) + 0x30, 0x19);
        break;
    case 1:
    case 3:
        for (i = 0; i < D_00306590.unkC + 1; i++) {
            k = &D_0023B198[o->unk4][o->unkE];
            at = o->unkC++;
            ofs[0] = (k[1].x - k[0].x) * (at - k[0].at) / (k[1].at - k[0].at) + k[0].x;
            if (o->unkC >= k[1].at) {
                k++;
                o->unkE++;
            }
            if (k[1].at < 0) {
                o->unk8[0]++;
                if (o->from != NULL) {
                    FIELD(o->from, u8, 0x7D)++;
                }
            }
            ofs[1] = 0.0f;
            ofs[2] = 0.0f;
            func_001913A0(&v.x, ofs, (f32 *)&o->unk30);
            m = MATRIX(o->unk6);
            FIELD(o, f32, 0x60) = FIELD(m, f32, 0x30) + v.x;
            FIELD(o, f32, 0x68) = FIELD(m, f32, 0x38) + v.z;
        }
        break;
    case 2:
        if (--o->unk12 <= 0) {
            if (o->from != NULL) {
                FIELD(o->from, u8, 0x7D)++;
            }
            func_001B6FD0(MATRIX(o->unk6) + 0x30, 0x1A);
            o->unk8[0]++;
            o->unkC = 0;
            o->unkE = 0;
            o->unk4++;
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            if (FIELD(o->from, void *, 0x74 + i * 4) == o) {
                FIELD(o->from, void *, 0x74 + i * 4) = NULL;
            }
        }
        func_005A7A60(o->unk6);
        func_005436F0(o);
        break;
    }
}
#endif

extern u16 D_0023AAE8[4];       /* the parts scenario 1's drips hang from */

/* Drops into the water: a splash each time the part comes down to it, 30 frames apart at least. */
void func_005D3810(Obj250L *o) {
    u8 *p;
    Vec3 v;

    switch (o->unk8[0]) {
    case 0:
        FIND_PART(p, D_0023AAE8[o->unk4])
        if (p == NULL) {
            o->unk8[0] = 2;
            break;
        }
        o->target = p;
        o->unkC = 0;
        o->unk8[0]++;
        /* fallthrough */
    case 1:
        p = o->target;
        PART_AT(v, p)
        if (o->unkC == 0) {
            if (v.y < -199.0f) {
                if (func_001ADEF0(1) & 1) {
                    func_001B6FD0(&v, 0x2E);
                } else {
                    func_001B6FD0(&v, 0x2F);
                }
                o->unkC = 30;
            }
        } else {
            o->unkC--;
        }
        break;
    case 2:
        func_005436F0(o);
        break;
    }
}

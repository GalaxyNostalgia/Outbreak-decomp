#include "common.h"
#ifdef VERSION_F2
#include "weapon.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"

/* Characters' condition: hurt, healed, bleeding and poisoned, the virus, going down. */

extern DrawObjFull D_00476DD0[8];
extern u8 D_0048BF7D[];         /* our player number */
extern DrawObjFull *D_0023BE04; /* the enemies and NPCs in use */

#define ME D_0048BF7D[0]
/* The last hit's fields (0xF4 on). */
#define HIT(o, ofs, T) (*(T *)&(o)->unkF4[(ofs) - 0xF4])

s32 func_001AF340(u8 player);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
u16 func_001ADEF0(s32 n);
void func_00191590(f32 *v, f32 angle);
void func_00191750(f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0055C4E0(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005AEDB0(DrawObjFull *o);
void func_005C4260(void);
void func_005C5A90(DrawObjFull *o, s32 a);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_00635920(DrawObjFull *o);
void func_00636440(DrawObjFull *o, u32 from, u32 to);
f32 func_00636540();          /* (ours) the gauge, in % */
void func_006366C0(DrawObjFull *o, f32 a);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_00829830(DrawObjFull *o, s32 a);
void func_0062EBF0(DrawObjFull *o, u8 what);

s32 func_0062E0F0(DrawObjFull *o);

/* n off o's health (how 0) or onto it (1). */
s8 func_0062E4F0(DrawObjFull *o, s32 n, s8 how);
#ifdef NON_MATCHING   /* temporaries in v0 where the original keeps it free */
#ifndef VERSION_F2
s8 func_0062E4F0(DrawObjFull *o, s32 n, s8 how) {
    switch (how) {
    case 0:
        if (o->unkBA0 & GAME(0x400000, 0x10000000)) {
            return 0;
        }
        o->unk544 -= (s16)n;
        if (o->unk544 <= 0) {
            o->unk544 = 0;
            return 1;
        } else if (o->unk544 > o->unk546) {
            o->unk544 = o->unk546;
        }
        return 0;
    case 1:
        o->unk544 += (s16)n;
        if (o->unk544 > o->unk546) {
            o->unk544 = o->unk546;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_0062E4F0(DrawObjFull *o, s32 n, s8 how) {
    s32 var_a1;

    s64 temp_v1;

    var_a1 = n;
    temp_v1 = (s8)(how);
    switch (temp_v1) {
    case 0:
        if (o->unkBA0 & 0x10000000) {
            return 0;
        }
        if ((D_0048BF60.unkC6 & 8) && (((s16)(var_a1)) < 0)) {
            var_a1 = (s32)((s16)((s32)((f32)var_a1 * 0.75f)));
        }
        o->unk544 -= var_a1;
        if (o->unk544 <= 0) {
            o->unk544 = 0;
            return 1;
        }
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    case 1:
        if (D_0048BF60.unkC6 & 8) {
            var_a1 = (s32)((s16)((s32)((f32)var_a1 * 0.75f)));
        }
        o->unk544 += var_a1;
        if (o->unk546 < o->unk544) {
            o->unk544 = o->unk546;
        }
        return 0;
    default:
        return 0;
    }
}
#endif
#endif

/* The same for ours (a player's by its own game, an NPC's by whose it is); one in another room
   goes down there and then. */
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how) {
    s8 r;

    switch (o->type) {
    case 0:
        if (o->kind != ME) {
            return 0;
        }
        break;
    case 1:
        if (func_001AF510() == 1 && func_001AF340(ME) == 0) {
            return 0;
        }
        break;
    }
    r = func_0062E4F0(o, n, how);
    if (o->unk1E2 != D_00306590.unk1C) {
        if (r == 1) {
            o->unkBA0 |= GAME(0x18, 0x8);
        }
        func_0062E0F0(o);
    }
    return r;
}

/* n more virus in o, ours (how 0; not while a drug holds it back, or 0xBA4 & 0x1000), or less
   (1); 1 when it reaches its character's limit. */
s32 func_0062E6A0(DrawObjFull *o, u16 n, s8 how) {
    extern u32 D_006E6C70[];        /* by character */
    extern f32 D_00239DC8;
    s32 v;

    switch (o->type) {
    case 0:
        if (o->kind != ME) {
            return 0;
        }
        break;
    case 1:
        return 0;
    }
    switch (how) {
    case 0:
        if (o->unkBB6 != 0 || o->unkBB8 != 0 || o->unkBBA != 0) {
            return 0;
        }
        if (o->unkBA4 & 0x1000) {
            return 0;
        }
        if (o->unkBA0 & GAME(0x400000, 0x10000000)) {
            return 0;
        }
        func_00636440(o, o->unkBAC, o->unkBAC + n);
        o->unkBAC += n;
        if (!(func_00636540() < D_00239DC8)) {
            func_006366C0(o, 100.0f);
        }
        if ((u32)o->unkBAC >= D_006E6C70[o->unkB98]) {
            o->unkBAC = D_006E6C70[o->unkB98];
            if (func_001AF540(o) == 1) {
                if (!(o->unkBA4 & 0x10000000)) {
                    o->unkBA4 |= 0x10000000;
                    func_0034B7D0(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        v = o->unkBAC - n;
        if (v <= 0) {
            o->unkBAC = 0;
        } else {
            o->unkBAC = v;
        }
        return 0;
    default:
        return 0;
    }
}

/* Whether o, poisoned, may feel it now (standing, walking, held ...). */
#ifndef VERSION_F2
s32 func_0062E880(DrawObjFull *o) {
    if (!(o->unkBA0 & 2)) {
        return 0;
    }
    if (o->unkBA4 & 0x10000) {
        return 0;
    }
    switch (o->unk54F) {
    case 0x1A:
        if (o->act[1] == 0x34) {
            break;
        }
    case 1:
    case 2:
    case 3:
    case 7:
    case 0x2E:
    case 0x2F:
    case 0x22:
    case 0x23:
    case 0x24:
        return 1;
    default:
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0062E880(DrawObjFull *o) {
    if (!(o->unkBA0 & 2)) {
        return 0;
    }
    if (o->unkBA4 & 0x10000) {
        return 0;
    }
    switch (o->unk54F) {
    case 0x1A:
        if (o->act[1] != 0x34) {
        case 0x23:
        case 0x22:
        case 0x2F:
        case 0x2E:
        case 7:
        case 3:
        case 2:
        case 1:
        case 0x24:
            return 1;
        }
    default:
        if (o->act[0] == 2) {
            if (o->act[1] == 0x32) {
                return 1;
            }

            return 0;
        }
        return 0;
    }
}
#endif

/* o starts to bleed (1), or is poisoned (2: for 40-150 seconds). */
#ifndef VERSION_F2
void func_0062ED10(DrawObjFull *o, s32 what) {
    s32 from;
    s32 max;
    s32 min;

    switch (what) {
    case 1:
        o->unkBA0 |= 1;
        break;
    case 2:
        if (!(o->unkBA0 & 2)) {
            o->unkBA0 |= 2;
            o->unkC58 = D_00306590.unkC ? 30 : 60;
            from = D_00306590.unkC ? 1200 : 2400;
            max = D_00306590.unkC ? 4500 : 9000;
            min = D_00306590.unkC ? 1200 : 2400;
            o->unkC5A = min + (u16)(func_001ADEF0(1) % (u16)(max - from));
            func_005AEDB0(o);
            func_0064C620(o, 0xE);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062ED10(DrawObjFull *o, s32 what) {
    s32 temp_v0;

    s32 var_v1_2;

    switch (what) {
    case 1:
        o->unkBA0 |= 1;
        break;
    case 2:
        if (!(o->unkBA0 & 2)) {
            o->unkBA0 |= 2;
            o->unkC58 = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
            if (D_00306590.unkC != 0) {
                temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 6600) + 0x960;
                var_v1_2 = temp_v0 >> 1;
                if (temp_v0 < 0) {
                    var_v1_2 = (s32)(temp_v0 + 1) >> 1;
                }
            } else {
                var_v1_2 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 6600) + 0x960;
            }
            o->unkC5A = (u16)var_v1_2;
            func_005AEDB0(o);
            func_0064C620(o, 0xE);
        }
        break;
    case 4:
        o->unkBA0 |= 4;
        break;
    }
}
#endif

#define SET_ACT(o, a, b, c, d) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = d; \
    func_00635920(o);

/* What o was doing ends by being hit, for the ones that have their own way out; 1 if so. */
#ifndef VERSION_F2
s32 func_0062EFC0(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0xB:
        if (o->act[1] == 0x47) {
            HIT(o, 0x140, u8) = 2;
            SET_ACT(o, 3, 0, 0, 0)
            return 1;
        }
        break;
    case 0x31:
        SET_ACT(o, 3, 0x15, 0, 0)
        return 1;
    case 0x27:
        SET_ACT(o, 3, 0x14, 0, 0)
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            SET_ACT(o, 1, 0xC7, 0, 0)
            return 1;
        }
        if (o->act[1] == 0xC8) {
            SET_ACT(o, 1, 0xCA, 0, 0)
            return 1;
        }
        break;
    case 0x28:
        o->unk544 = 0;
        return 1;
    case 0x1A:
        SET_ACT(o, 3, 0x12, 0, 0)
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0062EFC0(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0xB:
        if (o->act[1] == 0x47) {
            o->unkF4[0x4C] = 2;
            o->act[0] = 3;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    default:
        return 0;
    case 0x31:
        o->act[0] = 3;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 0x41:
        if ((o->act[0] == 2) && (o->act[1] == 0x20)) {
            o->unkF4[0x4F] &= 0xF7;
            o->act[0] = 3;
            o->act[1] = 0x16;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    case 0x27:
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            o->act[0] = 1;
            o->act[1] = 0xC7;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->act[1] == 0xC8) {
            switch (D_00306590.unk1A) {
            case 1:
            case 6:
            case 0x1E:
                o->act[0] = 1;
                o->act[1] = 0xCA;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            default:
            case 0x28:
                o->act[0] = 1;
                o->act[1] = 0x84;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
        } else {
            return 0;
        }
        break;
    case 0x28:
        o->unk544 = 0;
        return 1;
    case 0x1A:
        o->act[0] = 3;
        o->act[1] = 0x12;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
}
#endif

/* o falls (action 0x60, down but alive), or dies when the hit killed outright (hit flag 8, or
   0xBA0 & 0x800). */
#ifndef VERSION_F2
void func_0062E1E0(DrawObjFull *o, s32 a) {
    if ((o->unkBA0 & GAME(0x800, 0x200000)) || (HIT(o, 0x143, u8) & 8)) {
        o->unkBA0 |= GAME(0x40000800, 0x210000);
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        SET_ACT(o, 4, 0, a, 0)
        func_0064C620(o, 1);
        func_005C5A90(o, 0);
    } else {
        o->unkBA0 &= ~GAME(0xA8, 0x68);
        o->unkBA0 |= GAME(0x18, 0x8);
        SET_ACT(o, 1, 0x60, a, 0)
        func_0064C620(o, 1);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062E1E0(DrawObjFull *o, s32 a) {
    if ((o->unkBA0 & 0x200000) || (o->unkF4[0x4F] & 8)) {
        o->unk544 = 0;
        o->unkBA0 |= 0x210000;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = (u8)a;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        func_005C5A90(o, 0);
        return;
    }
    o->unk544 = 0;
    o->unkBA0 &= ~0x68;
    o->unkBA0 |= 8;
    o->act[0] = 1;
    o->act[1] = 0x60;
    o->act[2] = (u8)a;
    o->act[3] = 0;
    func_00635920(o);
    func_0064C620(o, 1);
}
#endif

void func_0062E2D0(DrawObjFull *o) {
    o->unkBA0 |= GAME(0x400, 0x10);
    func_005C5A90(o, 0);
}

/* o goes down (0xBA0 0x80) with a minute to live: from its feet (0, 1) or in place; online, the
   server's players die at once. */
void func_0062E2F0(DrawObjFull *o, u8 how) {
    o->unkBA0 &= ~GAME(0x38, 0x48);
    o->unkBA0 |= GAME(0x80, 0x20);
    o->unkC5E = D_00306590.unkC ? 3600 : 7200;
    func_0062EBF0(o, 5);
    func_0062EBF0(o, 8);
    if (func_001AF540(o) == 1) {
        func_005C4260();
    }
    if (func_001AF4D0() == 1) {
        o->unkBA0 &= ~GAME(0x80, 0x20);
        o->unkBA0 |= GAME(0x40000000, 0x10000);
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        SET_ACT(o, 4, 0, 0, 0)
        func_0064C620(o, 1);
        func_005C5A90(o, 0);
        return;
    }
    func_0062E0F0(o);
    o->unkB9C = 2;
    switch (how) {
    case 0:
        SET_ACT(o, 3, 0x11, 0, 0)
        break;
    case 1:
        SET_ACT(o, 3, 0x10, 0, 0)
        break;
    case 2:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        SET_ACT(o, 1, 0, 1, 0)
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    }
    func_0064C620(o, 1);
    func_0062E2D0(o);
}

DrawObjFull *func_00631920(u8 kind, u8 i);

/* The one of the enemies and NPCs with id (0xBB4). */
DrawObjFull *func_00634C00(s32 id) {
    DrawObjFull *p = D_0023BE04;

    while (p != NULL) {
        if (p->unkBB4 == id) {
            break;
        }
        p = p->next;
    }
    return p;
}

void func_00634BE0(DrawObjFull *o) {
    o->unkBA0 &= ~GAME(0x80000, 0x8000000);
}

void func_00635340(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD28 = 0;
    }
}

/* Character 1 blocking (0x41, or motion 0x1049): a hit from in front does nothing. */
#ifndef VERSION_F2
void func_00636F90(DrawObjFull *o) {
    extern f32 D_00239D30;          /* 2 pi */
    extern Vec3 D_006DEC78;
    Vec3 d = D_006DEC78;
    DrawObjFull *p;

    if (o->type == 0 && o->unkB98 == 1 && (o->unk54F == 0x41 || o->unk520 == 0x1049) &&
        HIT(o, 0x140, u8) != 2) {
        switch (HIT(o, 0x148, u8)) {
        case 9:
            p = HIT(o, 0x11C, DrawObjFull *);
            break;
        default:
            p = func_00631920(HIT(o, 0x148, u8), HIT(o, 0x149, u8));
            break;
        }
        if (p == NULL) {
            d = HIT(o, 0x12C, Vec3);
        } else if (p->unk92 == 0 && HIT(o, 0x14C, u8) == 0) {
            d.x = o->unk38[0] - p->unk38[0];
            d.y = o->unk38[1] - p->unk38[1];
            d.z = o->unk38[2] - p->unk38[2];
            func_00191750(&d.x);
        } else {
            func_00191590(&d.x, D_00239D30 * (f32)((p->unk92 + ((s16)HIT(o, 0x14C, u8) << 8)) & 0xFFFF) / 65536.0f);
        }
        if (func_001917C0((f32 *)&o->unkA8, &d.x) < 0.0f) {
            HIT(o, 0x143, u8) |= 1;
            if (HIT(o, 0x138, s32) > 0) {
                HIT(o, 0x138, s32) = 0;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239D30;
extern Vec3 D_006DEC78;
f32 func_00191A70(f32 x);

void func_00636F90(DrawObjFull *o) {
    Vec3 v;
    s32 temp_a0_3;
    u8 temp_a0_2;
    u8 temp_v0;
    u8 *var_s0;

    u8 *var_v0;

    FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006DEC78, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)D_006DEC78.z;
    if ((o->type == 0) && (o->unkB98 == 1) && ((o->unk54F == 0x41) || (o->unk520 == 0x1049))) {
        if (o->unkF4[0x54] != 9) {
            var_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
            goto block_12;
        }
        temp_a0_2 = o->unkF4[0x56];
        if ((temp_a0_2 != 1) && (temp_a0_2 != 0)) {
            var_s0 = FIELD(o, u8 *, 0x11C);
        } else {
            var_v0 = (u8 *)func_00631920(temp_a0_2, o->unkF4[0x57]);
block_12:
            var_s0 = var_v0;
        }
        if ((o->unkF4[0x49] != 0xC) && (func_00191A70(FIELD(o, f32, 0x130)) < 1.0f)) {
            if (var_s0 == NULL) {
                FIELD(&v.x, f32, 0) = FIELD(o, f32, 0x12C);
                FIELD(&v.x, f32, 4) = (f32)FIELD(o, f32, 0x130);
                FIELD(&v.x, f32, 8) = (f32)FIELD(o, f32, 0x134);
            } else {
                temp_v0 = o->unkF4[0x58];
                if (temp_v0 == 0) {
                    v.x = o->unk38[0] - FIELD(var_s0, f32, 0x38);
                    v.y = o->unk38[1] - FIELD(var_s0, f32, 0x3C);
                    v.z = o->unk38[2] - FIELD(var_s0, f32, 0x40);
                    func_00191750(&v.x);
                } else {
                    func_00191590(&v.x, (D_00239D30 * (f32)((FIELD(var_s0, s16, 0x92) + (((s16)(temp_v0)) << 8)) & 0xFFFF)) / 65536.0f);
                }
            }
            if (func_001917C0((f32 *) &o->unkA8, &v.x) <= 0.0f) {
                goto block_21;
            }
        } else {
block_21:
            temp_a0_3 = FIELD(o, s32, 0x138);
            if (temp_a0_3 > 0) {
                if (o->unk544 >= 2) {
                    FIELD(o, s32, 0x138) = (s32)(temp_a0_3 / 3);
                } else {
                    FIELD(o, s32, 0x138) = 0;
                }
            }
            if (o->unkF4[0x4C] == 2) {
                o->unkF4[0x4C] = 1;
                o->unkF4[0x49] = 0;
                return;
            }
            o->unkF4[0x4F] |= 1;
        }
    }
}
#endif

/* (The server's) character o, let go in another room, stands there. */
void func_006373F0(DrawObjFull *o) {
    if (func_001AF4D0() != 0 && o->unkABA != 0 && o->type == 0 && o->kind != 0) {
        o->unkBD0 = 0;
        func_00829830(o, 1);
        if (o->unk1E2 != D_00306590.unk1C) {
            o->visible = 0;
            o->unkBA4 &= 0xFFFF3FFF;
            o->unkCEC = 0;
            o->unkCF0 = 0;
            o->unkCE8 = -1;
        }
        o->unkBA0 &= ~GAME(0x10000, 0x2000000);
        SET_ACT(o, 1, 0, 0, 0)
    }
}

/* o's controls are taken away (and, ours, D_00306590's 0x18). */
void func_00637B90(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->unkBA0 |= GAME(0x10000, 0x2000000);
    if (func_001AF540(o) == 1) {
        D_00306590.unk18 = 1;
    }
}

/* (Ours) tells the others which item is in hand. */
#ifndef VERSION_F2
void func_0062CDA0(DrawObjFull *o) {
    if (o->type == 0 && o->kind == ME) {
        o->unkC7F = o->unkC7C;
        o->unkD92 |= 0x20;
        o->unkDA2 = o->kind;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062CDA0(DrawObjFull *o) {
    if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
        if (D_006E5940[(u16)o->unkCA8].flags & 8) {
            if ((s32)o->unkFB0[0xA] < 0xFF) {
                o->unkFB0[0xA]++;
            }
        } else {
            o->unkC7F = o->unkC7C;
            o->unkD92 |= 0x20;
            o->unkDA2 = o->kind;
        }
    }
}
#endif

/* What o does after being let go, by what it was doing (0x54F); in water (floor 4) it swims. */
void func_00637240(DrawObjFull *o, s32 a) {
    u8 floor;
    u8 what = a;

    func_005E5B40(o->unk38, &floor, 0xFF);
    switch (floor) {
    case 4:
        what = 0x2D;
        break;
    }
    switch (what) {
    case 0x2D:
    case 0x2E:
    case 0x2F:
        SET_ACT(o, 1, 0x74, 0, 0)
        break;
    case 0x1A:
        SET_ACT(o, 1, 0x34, 0, 0)
        break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        SET_ACT(o, 1, 0x4A, 0, 0)
        break;
    case 0x27:
        SET_ACT(o, 1, 0xCD, 0, 0)
        break;
    case 0x31:
        SET_ACT(o, 1, 0x81, 0, 0)
        break;
    default:
        SET_ACT(o, 1, 0, 0, 0)
        break;
    }
}

/* A character fading in (0xBA4 & 0x4000): one frame. */
void func_00633C10(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = (s32)o->unkCE8 + o->unkCEC;
    } else {
        o->unkBA4 &= ~0x4000;
        o->unkCE8 = -1;
        o->unkCEC = 0;
    }
}

/* Fading out (0x8000): one frame. */
void func_00633C60(DrawObjFull *o) {
    if (--o->unkCF0 != 0) {
        o->unkCE8 = o->unkCE8 - o->unkCEC;
    } else {
        o->unkBA4 &= ~0x8000;
        o->unkCE8 = 0xFFFFFF;
        o->unkCEC = 0;
    }
}

/* Starts one from alpha a over n frames. */
void func_00633D00(DrawObjFull *o, u8 a, s32 n) {
    o->unkBA4 |= 0x8000;
    o->unkCE8 = a << 24 | 0xFFFFFF;
    o->unkCF0 = n;
    o->unkCEC = a / (u32)o->unkCF0 << 24;
}

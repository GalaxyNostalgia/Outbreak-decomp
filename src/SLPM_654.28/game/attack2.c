#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "enemy.h"
#include "thing.h"
#include "effect.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)
s32 func_005C5560(DrawObjFull *o, u8 who);

/* The rest of action 2's kinds (D_006DF100, from 0xA; the others are in attack.c): the turn to a
   target, throwing knives and the like, three shots, the run of blows, and the characters' own:
   the tackle, the guard, playing dead, the dodges. */

/* What our player did (records.c, attack.c). */
typedef struct {
    u8 unk0[8];
    s32 blows;          /* 0x08: with a thing in hand */
    u8 unkC[4];
    s32 punches;        /* 0x10 */
    s32 throws;         /* 0x14 */
    u8 unk18[0x45 - 0x18];
    s8 fought;          /* 0x45 */
} FightRecord;

extern FightRecord D_00389650;
extern s16 D_006F17B0[][0x10];  /* by how a weapon is held: its motions (charmove.c) */
extern Thing D_003FFCA0[];
extern EnemySet D_0071A030[];

s32 func_00635970(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_0055C4E0(DrawObjFull *o);
void func_0055C520(DrawObjFull *o);
s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_005A69B0(DrawObjFull *o, u8 a);
u8 func_005A6E30(DrawObjFull *o, f32 speed);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void func_0062CDA0(DrawObjFull *o);
void func_001B7310(DrawObjFull *o, s32 se);
s32 func_001AF540(DrawObjFull *o);
s32 func_001AF4D0(void);
void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out);
void func_00556A00(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
f32 func_00191A70(f32 x);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00622660(Obj250L *p);

#define HIT(o, i) ((o)->unkF4[(i) - 0xF4])  /* a hit's fields: 0x115 bit 0 over, 0x116 it hit, 0x117 what */

/* The action, its kind, step and sub-step. */
#define SET_ACT(o, a, b, c) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = 0; \
    func_00635920(o)

/* Back to standing. */
#define STAND(o) STAND_IN(o, 10.0f)
#define STAND_IN(o, blend) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    SET_ACT(o, 1, 0, 1); \
    func_005A4490(o, 0x2050, 0.0f, blend); \
    func_0055C4E0(o)

/* Back to holding the aim; other players' characters lower it. */
#define AIM(o) \
    if ((o)->kind == D_0048BF60.unk1D || (o)->type == 1) { \
        SET_ACT(o, 2, 1, 0); \
    } else { \
        SET_ACT(o, 2, 7, 0); \
    }

/* Where the aim points: 1 level, 0 up, 2 down. */
#define AIM_HEIGHT(o) \
    if (func_00191A70((o)->unkCD4 + (o)->unkBC8) <= 0x1555) { \
        (o)->unkBCD = 1; \
    } else if ((o)->unkCD4 + (o)->unkBC8 > 0) { \
        (o)->unkBCD = 0; \
    } else { \
        (o)->unkBCD = 2; \
    }

/* A character's own action starts: he stops where he is. */
#define SPECIAL(o) \
    (o)->unk54F = 0x41; \
    (o)->unkD10[0] = 1; \
    func_00635920(o); \
    (o)->act[2]++; \
    ((f32 *)(o)->unk4E4)[0] = 0.0f; \
    ((f32 *)(o)->unk4E4)[1] = 0.0f; \
    ((f32 *)(o)->unk4E4)[2] = 0.0f

/* 2 / 0xA, turning to the target picked (over 10 frames, 5 at 30 fps), then back to the aim. */
void func_00648B00(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;
    s16 ang[4];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (o->unkCDC != 0xFF) {
            func_00346E40(o, 0xB, &D_003FFCA0[D_0071A030[o->unkCDC].obj], D_003FFCA0[D_0071A030[o->unkCDC].obj].unk551, ang);
            if (o->type == 0 && func_001AF4D0() == 1 && FIELD(o, u8, 0xFF0)) {
                o->unkBC8 = ang[0];
                if (o->unkBC8 > 0x2000) {
                    o->unkBC8 = 0x2000;
                }
                if (o->unkBC8 < -0x2000) {
                    o->unkBC8 = -0x2000;
                }
            }
            o->unkC = D_00306590.unkC ? 5 : 10;
            o->unkC4E = (s16)((u16)ang[1] - (u16)o->unk92) / o->unkC;
        } else {
            o->unkC4E = 0;
            o->unkC = 0;
            AIM(o);
            return;
        }
    case 1:
        o->act[2]++;
        if (o->type == 0) {
            if (func_001AF4D0() != 1 || !FIELD(o, u8, 0xFF0)) {
                func_005A4490(o, D_006F17B0[hold][o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
                func_0055C4E0(o);
            }
        } else {
            func_005A4490(o, D_006F17B0[hold][o->unkC4E >= 0 ? 9 : 8], 0.0f, 10.0f);
            func_0055C4E0(o);
        }
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += o->unkC4E;
            if (o->unkC == 0) {
                AIM(o);
            }
        }
        break;
    case 2:
        if (o->type == 0) {
            if (func_001AF4D0() != 1 || !FIELD(o, u8, 0xFF0)) {
                func_0055C030(o, 1.0f);
            }
        } else {
            func_0055C030(o, 1.0f);
        }
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += o->unkC4E;
            if (o->unkC == 0) {
                AIM(o);
            }
        }
        break;
    }
}

/* 2 / 0xB, throwing the weapon's round (func_0062CDA0) with the aim held; bare-handed after the
   last one he lowers his arm. */
#ifndef VERSION_F2
void func_00648FE0(DrawObjFull *o) {
    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    AIM_HEIGHT(o);
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (func_001AF540(o) == 1) {
            D_00389650.fought = 1;
            D_00389650.throws++;
        }
    case 20:
        o->unkD32 = 1;
        o->unkBA8 = 1.0f;
        func_005A4490(o, D_006F17B0[D_006E5940[(u16)o->unkCA8].hold][5 + o->unkBCD], 0.0f, 4.0f);
        func_0055C4E0(o);
        o->act[2]++;
        break;
    case 21:
        if ((u8)func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
            if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
                o->unkBA0 |= 0x80000000;
                func_0062CDA0(o);
            }
        }
        break;
    case 22:
        o->act[2]++;
        HIT(o, 0x115) |= 1;
        func_005A4490(o, D_006F17B0[6][10 + o->unkBCD], 0.0f, 10.0f);
        break;
    case 23:
        if (func_0055C030(o, o->unkBA8) > 0) {
            if ((u16)o->unkCA8 == 0) {
                o->act[2]++;
            } else {
                AIM(o);
            }
        }
        break;
    case 24:
        o->act[2]++;
        func_005A4490(o, D_006F17B0[6][4], 0.0f, 10.0f);
        break;
    case 25:
        if (func_0055C030(o, o->unkBA8) > 0) {
            STAND(o);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00389664;
extern u8 D_00389695[];
extern u16 D_003967D6[][0x1E];
extern u8 D_006E5945[];
extern u16 D_006F17B8[][0x10];
extern u8 D_006F17BA[];
extern u8 D_006F17C4[];

void func_00648FE0(DrawObjFull *o) {
    s32 temp_a4;
    s32 var_a3;
    u8 temp_v1;

    u8 var_v1;

    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (func_00191A70((f32)o->unkBC8) <= (f32)0x1555) {
        var_v1 = 1;
        goto block_7;
    }
    var_v1 = 2;
    if (o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
block_7:
        o->unkBCD = var_v1;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
        o->unkE = 0;
        o->act[3] = 0;
        if (func_001AF540(o) == 1) {
            *D_00389695 = 1;
            D_00389664 += 1;
        }
    case 0x14:
        o->unkD32 = 1;
        o->unkBA8 = 1.0f;
        func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17BA + (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) << 5))), s16, 0), 0.0f, 4.0f);
        func_0055C4E0((DrawObjFull *)o);
        o->act[2]++;
        break;
    case 0x15:
        temp_v1 = o->unkF4[0x22];
        temp_a4 = func_0055C030((DrawObjFull *)o, o->unkBA8) & 0xFF;
        var_a3 = 0;
        if (temp_v1 != 0) {
            o->unkF4[0x22] = 0;
            if ((o->unkF4[0x23] == 0xFF) && (o->unkF4[0x24] == 0xFF) && (o->unkF4[0x25] == 0xFF) && (o->unkF4[0x26] == 0xFF)) {
                var_a3 = ((temp_v1 & 0xFF) + 1) & 0xFF;
            } else {
                var_a3 = 1;
            }
        }
        if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) != 9) {
            if ((temp_a4 & 0xFF) == 1) {
                o->act[2]++;
                if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                    return;
                }
            }
        } else {
            switch ((var_a3 & 0xFF)) {
            case 1:
            case 2:
                if ((o->type == 0) && (o->kind == D_0048BF60.unk1D) && (*D_003967D6[o->unkC7C] != 0x6C)) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                    return;
                }
            case 3:;
            }
        }
        break;
    case 0x16:
        o->act[2]++;
        o->unkF4[0x21] |= 1;
        func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17C4 + ((((o->act[1] == 0xB) ? 6 : 9) & 0xFF) << 5))), s16, 0), 0.0f, 10.0f);
        break;
    case 0x17:
        if ((s8)func_0055C030((DrawObjFull *)o, o->unkBA8) > 0) {
            if ((u16)o->unkCA8 == 0) {
                o->act[2]++;
                return;
            }
            if (o->kind == D_0048BF60.unk1D) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    case 0x18:
        o->act[2]++;
        func_005A4490(o, (s32)(s16) *D_006F17B8[((o->act[1] == 0xB) ? 6 : 9) & 0xFF], 0.0f, 10.0f);
        break;
    case 0x19:
        if ((s8)func_0055C030((DrawObjFull *)o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
        }
        break;
    }
}
#endif

/* 2 / 0xC, three rounds one after the other (0xC: how many are left); with none left in the
   magazine it stops, or clicks if there wasn't any. */
#ifndef VERSION_F2
void func_006493D0(DrawObjFull *o) {
    extern f32 D_00239CD0;
    s32 pitch;

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
    pitch = o->unkCD4 + o->unkBC8;
    if (pitch == 0) {
        o->unkBCD = 1;
    } else if (pitch > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        o->unkD10[0] = 4;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC = 2;
    case 20:
        if (D_003967D0[o->unkC7C].unk24 == 0) {
            if (o->unkC == 2) {
                func_001B7310(o, 1);
                AIM(o);
                return;
            } else {
                o->act[2] = 22;
                o->unkC = 0;
            }
        } else {
            o->unkBA8 = 1.0f;
            func_005A69B0(o, 1);
            o->unkBA0 |= 0x80000000;
            func_0062CDA0(o);
            o->act[2]++;
        }
        break;
    case 21:
        if (o->unkC != 0) {
            o->unkC--;
            o->act[2] = 20;
            func_005A6E30(o, D_00239CD0);
        } else if (func_005A6E30(o, o->unkBA8) == 1) {
            AIM(o);
        }
        break;
    case 22:
        if (func_005A6E30(o, o->unkBA8) == 1) {
            AIM(o);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239CD0;
extern s16 D_003967F4[][0x1E];
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0);

void func_006493D0(DrawObjFull *o) {
    u8 var_v1;

    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (!(o->unkBA0 & 0x80000000)) {
        if (o->unkBC8 == 0) {
            var_v1 = 1;
            goto block_8;
        }
        if (o->unkBC8 > 0) {
            o->unkBCD = 0;
        } else {
            var_v1 = 2;
block_8:
            o->unkBCD = var_v1;
        }
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->unk54F = 0x80;
            o->unkD10[0] = 4;
            func_00635920(o);
            o->unkBA8 = 1.0f;
            o->unkC = 2;
        case 0x14:
            if (*D_003967F4[o->unkC7C] == 0) {
                if (o->unkC == 2) {
                    func_001B7310(o, 1);
                    if (o->kind == D_0048BF60.unk1D) {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    } else {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    }
                    return;
                }
                o->act[2] = 0x16;
                o->unkC = 0;
                return;
            }
            o->unkBA8 = 1.0f;
            F2_func_005A7050(o, 1);
            o->unkBA0 |= 0x80000000;
            func_0062CDA0(o);
            o->act[2]++;
            return;
        case 0x15:
            if (o->unkC != 0) {
                o->unkC--;
                o->act[2] = 0x14;
                F2_func_005A7530(o, D_00239CD0);
                return;
            }
            if ((F2_func_005A7530(o, o->unkBA8) & 0xFF) == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return;
                }
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            break;
        case 0x16:
            if ((F2_func_005A7530(o, o->unkBA8) & 0xFF) == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return;
                }
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            break;
        }
    }
}
#endif

/* 2 / 0xD, a run of blows: up to three, each asked for (func_00555D90: steps 3 and 6) during the
   one before; against a wall the weapon bounces back (steps 20, 21). */
void func_00649730(DrawObjFull *o) {
    extern s16 D_006DC4B8[];
    extern s16 D_006DC4C0[];
    extern s16 D_006DC4C8[];
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;
    u8 hit;

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
    AIM_HEIGHT(o);
    if (o->act[2] >= 2 && o->act[2] < 12) {
        if ((hit = HIT(o, 0x116)) != 0) {
            HIT(o, 0x116) = 0;
            if (HIT(o, 0x117) == 0xFF && HIT(o, 0x118) == 0xFF && HIT(o, 0x119) == 0xFF && HIT(o, 0x11A) == 0xFF) {
                switch (hit) {
                case 1:
                    o->act[2] = 20;
                    HIT(o, 0x115) |= 1;
                    break;
                case 2:
                    break;
                }
            }
        }
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 1;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkD32 = 1;
    case 1:
        o->act[2]++;
        switch (o->unkBCD) {
        case 1:
            func_005A4880(o, 0.0f, 10.0f, D_006DC4B8);
            break;
        case 0:
        case 2:
            func_005A4490(o, D_006F17B0[hold][5 + o->unkBCD], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->unkC = 0;
        if (func_001AF540(o) == 1) {
            D_00389650.fought = 1;
            D_00389650.blows++;
        }
        break;
    case 2:
    case 10:
        if (func_0055C030(o, o->unkBA8) == 1) {
            func_00556A00(o);
        }
        break;
    case 3:
        func_0055C030(o, o->unkBA8);
        if (!(o->unk1E4 < 26.0f)) {
            o->act[2] = 4;
            func_0064C620(o, 1);
        }
        break;
    case 4:
        o->act[2]++;
        HIT(o, 0x115) |= 1;
        func_005A4880(o, 0.0f, 10.0f, D_006DC4C0);
        if (func_001AF540(o) == 1) {
            D_00389650.fought = 1;
            D_00389650.blows++;
        }
        break;
    case 5:
    case 11:
        if (func_0055C030(o, o->unkBA8) == 1) {
            func_00556A00(o);
        }
        break;
    case 6:
        func_0055C030(o, o->unkBA8);
        if (!(o->unk1E4 < 24.0f)) {
            o->act[2] = 7;
            func_0064C620(o, 1);
        }
        break;
    case 7:
        o->act[2]++;
        HIT(o, 0x115) |= 1;
        func_005A4880(o, 0.0f, 10.0f, D_006DC4C8);
        if (func_001AF540(o) == 1) {
            D_00389650.fought = 1;
            D_00389650.blows++;
        }
        break;
    case 8:
        if (func_0055C030(o, o->unkBA8) == 1) {
            func_00556A00(o);
        }
        break;
    case 20:
        o->act[2]++;
        func_005A4490(o, 0x300B + o->unkBCD, 0.0f, 6.0f);
        break;
    case 21:
        if (func_0055C030(o, 1.0f) > 0) {
            func_00556A00(o);
        }
        break;
    }
}

/* 2 / 0xF and 0x10, the tackle: over with its motion, or when it hits, with one of its own. */
#ifndef VERSION_F2
void func_00649C90(DrawObjFull *o) {
    extern s16 D_006DC4A8[];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkD32 = 1;
        func_00635920(o);
        o->act[2]++;
        ((f32 *)o->unk4E4)[0] = 0.0f;
        ((f32 *)o->unk4E4)[1] = 0.0f;
        ((f32 *)o->unk4E4)[2] = 0.0f;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4A8);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            STAND(o);
        }
        if (HIT(o, 0x116) != 0) {
            HIT(o, 0x116) = 0;
            HIT(o, 0x115) |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x3089, 0.0f, 10.0f);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 1) {
            STAND(o);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_006DC4A8[];

void func_00649C90(DrawObjFull *o) {
    s32 temp_a1;

    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    temp_a1 = o->act[2];
    if (temp_a1 != 4) {
        if (temp_a1 != 3) {
            if (temp_a1 != 2) {
                if (temp_a1 != 1) {
                    if (temp_a1 != 0) {
                        return;
                    }
                    o->unk54F = 0x80;
                    o->unkD10[0] = 1;
                    func_00635920(o);
                    o->unkBA8 = 1.0f;
                    o->unkD32 = 1;
                    func_00635920(o);
                    o->act[2] += 1;
                    o->unk4E4[0] = 0.0f;
                    o->unk4E4[1] = 0.0f;
                    o->unk4E4[2] = 0.0f;
                    o->unkBC8 = 0;
                    goto block_9;
                }
block_9:
                o->act[2] += 1;
                func_0055C520((DrawObjFull *)o);
                func_005A4880(o, 0.0f, 10.0f, D_006DC4A8);
                return;
            }
            if (o->unkF4[0x22] != 0) {
                o->unkF4[0x22] = 0;
                o->unkF4[0x21] |= 1;
                o->act[2] = 3;
            }
            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
                o->unk54F = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                func_005A4490(o, 0x2050, 0.0f, 10.0f);
                func_0055C4E0((DrawObjFull *)o);
            }
        } else {
            o->act[2] = temp_a1 + 1;
            func_0055C520((DrawObjFull *)o);
            func_005A4490(o, 0x307B, 0.0f, 10.0f);
        }
    } else if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif

/* 2 / 0x11, one motion, then he stands. */
void func_00649F10(DrawObjFull *o) {
    extern s16 D_0023AC60[];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        ((f32 *)o->unk4E4)[0] = 0.0f;
        ((f32 *)o->unk4E4)[1] = 0.0f;
        ((f32 *)o->unk4E4)[2] = 0.0f;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_0023AC60);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        STAND(o);
        break;
    }
}

/* 2 / 0x15, the guard: raised (0-2), held (10, 11; func_005F7F00 its buttons), lowered (0xFF, 5,
   6). */
void func_005FFFE0(DrawObjFull *o) {
    extern s16 D_006DC440[];
    extern s16 D_006DC448[];
    extern s16 D_006DC450[];

    if (func_00635970(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC440);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 10;
        }
        break;
    case 10:
        SPECIAL(o);
        o->unkBC8 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC448);
        func_0055C4E0(o);
        break;
    case 11:
        func_0055C030(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC450);
        break;
    case 5:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        STAND(o);
        break;
    }
}

/* Dust where o's hips are. */
void func_005ADB20(DrawObjFull *o) {
    extern f32 D_00239DCC;
    f32 at[4];
    f32 **m;
    Obj250L *p;

    m = (f32 **)o->model;
    at[0] = m[0x848 / 4][12];
    at[1] = o->unk38[1];
    at[2] = m[0x848 / 4][14];
    p = func_00620DB0(NULL, at, -1, 0x41, 0, 0x1A193, func_00622660);
    if (p != NULL) {
        p->unk23E = 0x100;
        p->unkA8 = D_00239DCC;
    }
}

/* 2 / 0x16, playing dead: falls (0-2), lies as the ground goes (3, 4; 0xBA0 bit 29, 0x32), gets up
   (0xFF, 5, 6; func_005F7FF0 its buttons). */
void func_00600230(DrawObjFull *o) {
    extern s16 D_006DC480[];
    extern s16 D_006DC488[];
    extern s16 D_006DC490[];

    o->unkBA4 &= ~0x100;
    o->unk31[1] = 0xFF;
    if (func_00635970(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC480);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        break;
    case 2:
        if (func_00543460(o, 0, 32.0f, 1.0f)) {
            func_005ADB20(o);
        }
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->unkBA0 |= GAME(0x20000000, 0x800);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC488);
        func_0055C4E0(o);
        break;
    case 4:
        o->unkBA0 |= GAME(0x20000000, 0x800);
        func_0055C030(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->unkBA0 |= GAME(0x20000000, 0x800);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC490);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? 20.0f : 40.0f));
        break;
    case 5:
        o->unkBA0 |= GAME(0x20000000, 0x800);
        o->unk31[1] = 0;
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unkBA0 |= GAME(0x20000000, 0x800);
        o->unk31[1] = 0;
        STAND(o);
        break;
    }
}

/* 2 / 0x17, winding up the tackle: let go of (func_005F8110: step 5) from frame 40 it is 2 / 0xF,
   at the motion's end 2 / 0x10. */
void func_00600600(DrawObjFull *o) {
    extern s16 D_006DC4A0[];

    if (func_00635970(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
        if (func_001AF540(o) == 1) {
            D_00389650.punches++;
        }
    case 1:
        o->act[2]++;
        o->unk31[1] = 0xFF;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4A0);
        func_0055C4E0(o);
        break;
    case 2:
        o->unk31[1] = 0xFF;
        func_0055C030(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        SET_ACT(o, 2, 0x10, 0);
        break;
    case 5:
        o->unk31[1] = 0xFF;
        func_0055C030(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            SET_ACT(o, 2, 0xF, 0);
        }
        break;
    }
}

/* 2 / 0x18, a character's own action with one motion, then its end. */
void func_006007F0(DrawObjFull *o) {
    extern s16 D_006DC4B0[];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4B0);
        break;
    case 2:
        if (func_00543460(o, 0, 16.0f, 1.0f)) {
            func_005C5560(o, 0);
            o->act[2] = 10;
        }
    case 10:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 11:
        STAND_IN(o, 20.0f);
        break;
    }
}

/* 2 / 0x19, a dodge: nothing touches him (0x32) for its first 10 frames. */
void func_006009D0(DrawObjFull *o) {
    extern s16 D_006DC4D0[];

    o->unk54A |= 0x10;
    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
        o->unk31[1] = D_00306590.unkC ? GAME(5, 12) : GAME(10, 24);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4D0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        STAND(o);
        break;
    }
}

/* 2 / 0x1A, down to the ground and up again facing the other way. */
void func_00600BA0(DrawObjFull *o);
#ifdef NON_MATCHING   /* float registers in one division */
#ifndef VERSION_F2
void func_00600BA0(DrawObjFull *o) {
    extern s16 D_006DC4E0[];
    extern s16 D_006DC4E8[];
    extern s16 D_006DC4F0[];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4E0);
        func_0055C4E0(o);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? FIELD(o, f32, 0x1E8) / 2.0f : FIELD(o, f32, 0x1E8));
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < FIELD(o, f32, 0x1E8) / 2.0f)) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += 0x8000;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC4E8);
        func_0055C4E0(o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC4F0);
        func_0055C4E0(o);
        o->unk31[1] = D_00306590.unkC ? 15 : 30;
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? FIELD(o, f32, 0x1E8) / 2.0f : FIELD(o, f32, 0x1E8)));
        break;
    case 5:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        STAND(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_006DC4E0[];
extern s16 D_006DC4E8[];
extern s16 D_006DC4F0[];

void func_00600BA0(DrawObjFull *o) {
    f32 var_f12;
    f32 var_f1;

    f32 var_f2;

    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->act[3] != 0) {
            var_f12 = 12.0f;
        } else {
            var_f12 = 0.0f;
        }
        func_005A4880(o, var_f12, 10.0f, D_006DC4E0);
        func_0055C4E0((DrawObjFull *)o);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1;
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < (FIELD(o, f32, 0x1E8) / 2.0f))) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC4E8);
        func_0055C4E0((DrawObjFull *)o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, ((o->kind == D_0048BF60.unk1D) ? 10.0f : 0.0f), D_006DC4F0);
        func_0055C4E0((DrawObjFull *)o);
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x1E : 0xF;
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        if (D_00306590.unkC != 0) {
            var_f2 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f2 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = -1.0f * (1.0f / var_f2);
        break;
    case 5:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif
#endif

/* 2 / 0x1B, a dodge: nothing touches him for a second. */
void func_00600F70(DrawObjFull *o) {
    extern s16 D_0023AC50[4];

    if (func_00635970(o)) {
        STAND(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        SPECIAL(o);
        o->unkBC8 = 0;
        o->unk31[1] = D_00306590.unkC ? 30 : 60;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_0023AC50);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        STAND(o);
        break;
    }
}

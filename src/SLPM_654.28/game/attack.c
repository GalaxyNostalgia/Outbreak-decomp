#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"

/* Attacking (action 2's kinds from 2 on; D_006DF100): firing, blows, throwing, and what comes with
   the aim: turning, reloading out of it, turning to a target. */

/* What our player did (records.c). */
typedef struct {
    u8 unk0[8];
    s32 blows;          /* 0x08: with a thing in hand */
    u8 unkC[4];
    s32 punches;        /* 0x10 */
    s32 throws;         /* 0x14 */
    u8 unk18[0x45 - 0x18];
    s8 fought;          /* 0x45 */
} FightRecord;

typedef struct {
    s16 v[4];
} Turn;

/* How a thing is thrown, by WeaponInfo.unk9. */
typedef struct {
    f32 speed;          /* 0x00 */
    f32 up[3];          /* 0x04: by the aim's height */
    Turn turn;          /* 0x10 */
} ThrowInfo;

extern FightRecord D_00389650;
extern ThrowInfo D_006E6A90[];
extern s16 D_006F17B0[][0x10];  /* by how a weapon is held: its motions (charmove.c) */
extern s16 D_006DC478[];
extern u16 D_0023ACC8;          /* frames between an automatic weapon's shots */

s32 func_00635970(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_0055C4E0(DrawObjFull *o);
void func_0055C520(DrawObjFull *o);
s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_005A69B0(DrawObjFull *o, u8 a);
u8 func_005A6E30(DrawObjFull *o, f32 speed);
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void func_0062CDA0(DrawObjFull *o);
s16 func_0062DBC0(DrawObjFull *o);
void func_001B7310(DrawObjFull *o, s32 se);
s32 func_001AF540(DrawObjFull *o);
s32 func_001AF4D0(void);
void func_005A9960(void *o, s32 id, u8 kind);
void func_00556800(DrawObjFull *o, s32 a);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s16 func_005C1240(DrawObjFull *o);
void func_005C15E0(DrawObjFull *o);
ret_s8 func_00581A00(u8 slot, DrawObjFull *o, u16 id);
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item);
f32 func_00191A70(f32 x);
void func_00191590(f32 *v, f32 angle);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);

/* Back to holding the aim (2 / 1), or for a weapon that has to be brought up again to 2 / 9; other
   players' characters lower it (2 / 7). */
#ifndef VERSION_F2
void func_00556A00(DrawObjFull *o) {
    if (o->kind == D_0048BF60.unk1D || o->type == 1) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            func_00556800(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00556A00(DrawObjFull *o) {
    if ((o->kind == D_0048BF60.unk1D) || (o->type == 1)) {
        if (!(D_006E5940[(u16)o->unkCA8].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
        func_00556800(o, 1);
        o->act[0] = 2;
        o->act[1] = 9;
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
#endif

/* 2 / 2, a shot: the firing motions, mixed for the aim's height (func_005A69B0); an automatic
   weapon (flag 8) fires again every D_0023ACC8 frames; one of flag 0x2000 is worked for the next
   round (steps 22, 23). */
void func_00647010(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;
    u32 fl = D_006E5940[(u16)o->unkCA8].flags;
    s32 v;
    u8 r;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
    v = o->unkCD4 + o->unkBC8;
    if (v == 0) {
        o->unkBCD = 1;
    } else if (v > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (D_003967D0[o->unkC7C].unk24 == 0 && (o->kind == D_0048BF60.unk1D || o->type == 1)) {
            func_001B7310(o, 1);
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        }
        o->unkD10[0] = 4;
    case 20:
        o->unkBA8 = 1.0f;
        if (o->unkB9B == 2) {
            if (hold == 7) {
                o->unkBA8 = 0.75f;
            }
        }
        func_005A69B0(o, 1);
        if (fl & 8) {
            func_0055C4E0(o);
        }
        o->unkBA0 |= 0x80000000;
        func_0062CDA0(o);
        o->act[3] = 0;
        o->unkC = 0;
        o->act[2]++;
        break;
    case 21:
        r = func_005A6E30(o, o->unkBA8);
        if (!(fl & 8)) {
            if (r == 1) {
                o->unkBA8 = 1.0f;
                if ((D_006E5940[(u16)o->unkCA8].flags & 0x2000) && D_003967D0[o->unkC7C].unk24 != 0) {
                    o->act[2]++;
                    break;
                }
                if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else {
                    o->act[0] = 2;
                    o->act[1] = 7;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            }
        } else {
            if (r == 1) {
                switch (D_006E5940[(u16)o->unkCA8].hold) {
                case 8:
                case 9:
                    func_005A69B0(o, 1);
                    break;
                }
            }
            if (o->unkC++ >= D_0023ACC8) {
                o->unkBA0 |= 0x80000000;
                func_0062CDA0(o);
                o->act[3]++;
                o->unkC = 0;
            }
        }
        break;
    case 22:
        o->unkBA8 = 1.0f;
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x307E, 0.0f, 10.0f);
        func_005A4490(o, 0x206C, 0.0f, 10.0f);
        FIELD(o, u8, 0x1F0) = 1;
        break;
    case 23:
        func_0055C030(o, o->unkBA8);
        if (FIELD(o, s8, 0x211) == 0x40) {
            o->unkBC8 = 0;
            o->unkBCD = 1;
            func_00556A00(o);
        }
        break;
    }
}

/* 2 / 3 (and 2 / 0xE), a blow: bare-handed or with the thing in hand. What it hit (0x116-0x11A,
   gunfire.c) stops it: against a wall (nothing there in 0x117-0x11A) the weapon bounces back
   (step 22), a hold 4 one goes on to its step 24. */
void func_006474A0(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;
    u8 r;
    u8 hit;
    u8 n;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
    if (func_00191A70(o->unkCD4 + o->unkBC8) <= 0x1555) {
        o->unkBCD = 1;
    } else if (o->unkCD4 + o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (func_001AF540(o) == 1) {
            if ((u16)o->unkCA8 != 0) {
                D_00389650.fought = 1;
                D_00389650.blows++;
            } else {
                D_00389650.punches++;
            }
        }
    case 20:
        o->unkD32 = 1;
        o->unkBA8 = 1.0f;
        switch (o->act[1]) {
        case 0xE:
            func_005A4880(o, 0.0f, 10.0f, D_006DC478);
            break;
        default:
            func_005A4490(o, D_006F17B0[hold][5 + o->unkBCD], 0.0f, 4.0f);
            break;
        }
        o->act[3] = 0;
        o->unkC = 0;
        o->act[2]++;
        break;
    case 21:
        r = func_0055C030(o, o->unkBA8);
        hit = 0;
        if ((n = o->unkF4[0x116 - 0xF4]) != 0) {
            hit = n;
            o->unkF4[0x116 - 0xF4] = 0;
            if (o->unkF4[0x117 - 0xF4] == 0xFF && o->unkF4[0x118 - 0xF4] == 0xFF && o->unkF4[0x119 - 0xF4] == 0xFF &&
                o->unkF4[0x11A - 0xF4] == 0xFF) {
                hit++;
            } else {
                hit = 1;
            }
        }
        switch (hold) {
        case 0:
            if (hit && o->unkBCD != 2) {
                func_005A4490(o, 0x3089, 0.0f, 10.0f);
            }
            break;
        case 1:
            switch (hit & 0xFF) {
            case 1:
                break;
            case 2:
                o->act[2] = 22;
                o->unkF4[0x115 - 0xF4] |= 1;
                break;
            case 3:
                break;
            }
            break;
        case 4:
            switch (hit & 0xFF) {
            case 1:
                o->unkF4[0x115 - 0xF4] &= 0xFE;
                func_005A9960(o, 0x7A, 0);
                o->act[2] = 24;
                if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                }
                break;
            case 2:
                o->act[2] = 22;
                o->unkF4[0x115 - 0xF4] |= 1;
                if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                }
                break;
            case 3:
                break;
            }
            break;
        case 5:
            switch (hit & 0xFF) {
            case 1:
                if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                }
                break;
            case 2:
                o->act[2] = 22;
                o->unkF4[0x115 - 0xF4] |= 1;
                if (o->type == 0 && o->kind == D_0048BF60.unk1D) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                }
                break;
            case 3:
                break;
            }
            break;
        }
        if (r == 1) {
            switch (hold) {
            case 0:
                if ((u16)o->unkCA8 == 0) {
                    if (o->type == 0 && o->kind == D_0048BF60.unk1D && (o->ctrl.cur & 0x440)) {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        break;
                    }
                    o->unk54F = 0;
                    o->unk548 &= ~1;
                    o->act[0] = 1;
                    o->act[1] = 0;
                    o->act[2] = 1;
                    o->act[3] = 0;
                    func_00635920(o);
                    func_005A4490(o, 0x2050, 0.0f, 10.0f);
                    func_0055C4E0(o);
                    break;
                }
            default:
            case 4:
            case 5:
                func_00556A00(o);
                break;
            }
        }
        break;
    case 22:
        o->act[2]++;
        switch (hold) {
        case 1:
            func_005A4490(o, o->unkBCD + 0x300B, 0.0f, 6.0f);
            break;
        case 4:
            func_005A4490(o, o->unkBCD + 0x302E, 0.0f, 6.0f);
            break;
        case 5:
            func_005A4490(o, o->unkBCD + 0x303C, 0.0f, 6.0f);
            break;
        }
        break;
    case 23:
        if (func_0055C030(o, 1.0f) > 0) {
            func_00556A00(o);
        }
        break;
    case 24:
        if ((u8)func_0055C030(o, o->unkBA8) == 1) {
            if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
        break;
    }
}

s32 func_005C4FB0(DrawObjFull *o, u8 who);

/* 2 / 4, throwing the thing in hand (func_005C4FB0 lets go of it at frame 32 or 36), then back to
   standing. */
void func_00647C10(DrawObjFull *o) {
    f32 at;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (o->unkBA0 & 0x80000000) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBCD = 1;
    case 20:
        o->unkBA8 = 1.0f;
        func_005A4490(o, D_006F17B0[D_006E5940[(u16)o->unkCA8].hold][0xF], 0.0f, 6.0f);
        o->act[3] = 0;
        o->unkC = 0;
        o->act[2]++;
        break;
    case 21:
        switch (D_006E5940[(u16)o->unkCA8].hold) {
        case 1:
        case 4:
        case 5:
        case 0:
            if ((u8)o->unkB99 == 0) {
                at = 32.0f;
            } else {
                at = 36.0f;
            }
            if (func_00543460(o, 0, at, o->unkBA8)) {
                func_005C4FB0(o, 0);
            }
            break;
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 23;
        }
        break;
    case 22:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 23:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 16.0f);
        func_0055C4E0(o);
        break;
    }
}

/* 2 / 5, turning right with the aim held: hold 0, 1 and 6 weapons' turning motion doesn't move
   him. */
void func_00647EB0(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 50;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBC8 = 0;
        o->unkBCD = 1;
    case 50:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        switch (hold) {
        case 1:
        case 0:
        case 6:
            func_005A4490(o, D_006F17B0[hold][8], func_005A41B0(o, (u16)D_006F17B0[hold][8], 0), 10.0f);
            ((f32 *)o->unk4E4)[0] = 0.0f;
            ((f32 *)o->unk4E4)[1] = 0.0f;
            ((f32 *)o->unk4E4)[2] = 0.0f;
            break;
        default:
            func_005A4490(o, D_006F17B0[hold][8], 0.0f, 10.0f);
            break;
        }
        func_0055C4E0(o);
        break;
    case 51:
        o->unk92 -= func_0062DBC0(o);
        func_0055C030(o, o->unkBA8);
        switch (hold) {
        case 1:
        case 0:
        case 6:
            ((f32 *)o->unk4E4)[0] = 0.0f;
            ((f32 *)o->unk4E4)[1] = 0.0f;
            ((f32 *)o->unk4E4)[2] = 0.0f;
            break;
        }
        break;
    }
}

/* 2 / 6: the same, left. */
void func_006480C0(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 60;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBC8 = 0;
        o->unkBCD = 1;
    case 60:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        switch (hold) {
        case 1:
        case 0:
        case 6:
            func_005A4490(o, D_006F17B0[hold][9], func_005A41B0(o, (u16)D_006F17B0[hold][9], 0), 10.0f);
            ((f32 *)o->unk4E4)[0] = 0.0f;
            ((f32 *)o->unk4E4)[1] = 0.0f;
            ((f32 *)o->unk4E4)[2] = 0.0f;
            break;
        default:
            func_005A4490(o, D_006F17B0[hold][9], 0.0f, 10.0f);
            break;
        }
        func_0055C4E0(o);
        break;
    case 61:
        o->unk92 += func_0062DBC0(o);
        func_0055C030(o, o->unkBA8);
        switch (hold) {
        case 1:
        case 0:
        case 6:
            ((f32 *)o->unk4E4)[0] = 0.0f;
            ((f32 *)o->unk4E4)[1] = 0.0f;
            ((f32 *)o->unk4E4)[2] = 0.0f;
            break;
        }
        break;
    }
}

/* 2 / 8, working the weapon for the next round, then back to the aim. */
void func_00648630(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;
    u32 fl = D_006E5940[(u16)o->unkCA8].flags;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        if (fl & 2) {
            func_005A69B0(o, 1);
        } else {
            func_005A4490(o, D_006F17B0[hold][0xA + o->unkBCD], 0.0f, 4.0f);
        }
        break;
    case 2:
        if (fl & 2) {
            if (func_005A6E30(o, o->unkBA8) > 0) {
                if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else {
                    o->act[0] = 2;
                    o->act[1] = 7;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            }
        } else if (func_0055C030(o, o->unkBA8) > 0) {
            if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
        break;
    }
}

/* 2 / 9, the weapon back at the aim: over once its motion is, or no longer mixed in. */
void func_006488C0(DrawObjFull *o) {
    u16 hold = D_006E5940[(u16)o->unkCA8].hold;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, D_006F17B0[hold][1 + o->unkBCD], 0.0f, 14.0f);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
        if (!(FIELD(o, s8, 0x1F1) & 8)) {
            if (o->kind == D_0048BF60.unk1D || o->type == 1) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 7;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
        break;
    }
}

/* An item leaves the hand (its thing in the room shown again), at pos turned by turn (each may be
   NULL: 0). */
void func_00583630(u8 slot, f32 *pos, s16 *turn) {
    ItemSlot *it = &D_003967D0[slot];
    ItemObj *obj;

    if (it->active != 0) {
        it->flags &= ~0x20000;
        obj = it->obj;
        if (obj != NULL) {
            FIELD(obj, s32, 0x23C) &= ~0x20800;
            FIELD(obj, s32, 0x23C) |= 0x180000;
            FIELD(obj, s16, 0xC) = 0;
            if (pos != NULL) {
                memcpy((u8 *)obj + 0x20C, pos, 0xC);
            } else {
                memset((u8 *)obj + 0x20C, 0, 0xC);
            }
            if (turn != NULL) {
                memcpy((u8 *)obj + 0x224, turn, 8);
            } else {
                memset((u8 *)obj + 0x224, 0, 8);
            }
        }
    }
}

/* One of the stack in slot goes, func_00583630: 0 no item, 1 it was the last, 2 more left (offline
   with 0xC6 bit 0: never fewer). */
#ifndef VERSION_F2
s32 func_00583550(u8 slot, f32 *pos, s16 *turn) {
    ItemSlot *it = &D_003967D0[slot];

    if (it->active == 0) {
        return 0;
    }
    if (func_001AF4D0() == 1 && (D_0048BF60.unkC6 & 1)) {
        func_00583630(slot, pos, turn);
        return 2;
    }
    it->unk24--;
    func_00583630(slot, pos, turn);
    return it->unk24 <= 0 ? 1 : 2;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00583550(u8 slot, f32 *pos, s16 *turn) {
    ItemSlot *temp_s0;

    temp_s0 = &D_003967D0[slot & 0xFF];
    if (temp_s0->active == 0) {
        return 0;
    }
    if (D_0048BF60.unkC6 & 1) {
        func_00583630(slot, pos, turn);
        return 2;
    }
    temp_s0->unk24 -= 1;
    func_00583630(slot, pos, turn);
    return ((temp_s0->unk24 <= 0) ? 1 : 2);
}
#endif

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

/* Throws the thing in o's hand (who 0: our player or a partner, 1: the others'): how far by its
   weapon entry and the aim's height; the shot goes with it (func_005521B0). -1 when it isn't
   that one's, 1 when it is only taken from the hand. */
#ifdef NON_MATCHING   /* registers: o and slot one s register lower; v's components through their addresses */
s32 func_005C4FB0(DrawObjFull *o, u8 who) {
    extern DrawObjFull D_00476DD0[];
    extern f32 D_00239D30;      /* 2 pi */
    u8 *slot = &o->unkC7C;
    Turn turn;
    Vec3 v;
    Vec3 d;
    f32 x;
    f32 y;
    f32 z;

    v = *(Vec3 *)&o->unkA8;
    if (o->type != 1) {
        switch (who) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    if (D_003967D0[*slot].active == 0 || D_003967D0[*slot].unk24 <= 0) {
        func_005C13D0(o, *slot);
        *slot = 0;
        o->unkCA8 = func_005C1240(o);
        func_005C15E0(o);
        return 0;
    }
    if (who == 1 && o->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
        switch ((s8)func_00581A00(*slot, o, o->unk1E2)) {
        case 0:
            break;
        case 1:
        case 3:
            *slot = 0;
            o->unkCA8 = func_005C1240(o);
            break;
        case 2:
            func_005C13D0(o, *slot);
            *slot = 0;
            o->unkCA8 = func_005C1240(o);
            func_005C15E0(o);
            break;
        }
        return 1;
    }
    if (func_00191A70(o->unkCD4 + o->unkBC8) <= 0xAAB) {
        o->unkBCD = 1;
    } else if (o->unkCD4 + o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    turn = D_006E6A90[D_006E5940[(u16)o->unkCA8].unk9].turn;
    x = v.x;
    y = v.y;
    z = v.z;
    v.x = x * D_006E6A90[D_006E5940[(u16)o->unkCA8].unk9].speed;
    v.y = y * D_006E6A90[D_006E5940[(u16)o->unkCA8].unk9].speed;
    v.z = z * D_006E6A90[D_006E5940[(u16)o->unkCA8].unk9].speed;
    v.y = D_006E6A90[D_006E5940[(u16)o->unkCA8].unk9].up[o->unkBCD];
    if (D_003967D0[o->unkC7C].obj != NULL) {
        clear((u8 *)&d, sizeof(d));
        if ((u8)o->unkB99 == 0) {
            d.x = 20.0f;
        } else {
            d.x = 10.0f;
        }
        func_00191590(&d.x, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
        ((ItemObj *)D_003967D0[o->unkC7C].obj)->pos[0] += d.x;
        ((ItemObj *)D_003967D0[o->unkC7C].obj)->pos[1] += d.y;
        ((ItemObj *)D_003967D0[o->unkC7C].obj)->pos[2] += d.z;
    }
    switch ((s8)func_00583550(*slot, &v.x, turn.v)) {
    case 0:
        break;
    case 1:
        func_005521B0(o, (f32 *)((u8 *)o + 0x50), &v.x, *slot);
        func_001B7310(o, 0);
        func_005C13D0(o, *slot);
        *slot = 0;
        o->unkCA8 = func_005C1240(o);
        func_005C15E0(o);
        break;
    case 2:
        func_005521B0(o, (f32 *)((u8 *)o + 0x50), &v.x, *slot);
        func_001B7310(o, 0);
        *slot = 0;
        o->unkCA8 = func_005C1240(o);
        break;
    }
    if (who == 1) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        D_00389650.fought = 1;
        D_00389650.throws++;
    }
    o->unkD92 |= 0x200;
    return 0;
}
#endif

s8 func_00584800(u8 i);
void func_00581320(u8 slot);
void *func_00560E80(u16 id, s32 a);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_001B7250(DrawObjFull *o, s32 se);
u8 func_005C14C0(DrawObjFull *o, u16 id);

/* Takes the thing in slot out of its place, to be thrown: it gets a thing in the room when it has none (returned). */
#ifdef NON_MATCHING   /* first draft */
void *func_005814A0(u8 slot) {
    ItemSlot *e = &D_003967D0[slot];

    if (e->active == 0) {
        return NULL;
    }
    func_00581320(slot);
    e->flags &= ~0x20000;
    if (e->obj == NULL) {
        e->flags |= 0x20000;
        e->obj = func_00560E80(e->unk6, 0);
        if (e->obj != NULL) {
            FIELD(e->obj, s32, 0x23C) = e->flags;
            FIELD(e->obj, u8, 0x240) = e->index;
        }
    }
    return e->obj;
}
#endif

/* A character's own throw (action 2 / 0x18): item 0x198 of his flies, from the pocket. who as in the general one:
   0 only our own player, 1 only the others. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005C5560(DrawObjFull *o, u8 who) {
    extern DrawObjFull D_00476DD0[];
    Vec3 v;
    Turn turn;
    ItemObj *obj;
    u8 slot;

    v = *(Vec3 *)&o->unkA8;
    slot = func_005C14C0(o, 0x198);
    if (slot == 0) {
        return 0;
    }
    if (o->type != 1) {
        switch (who) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    if (D_003967D0[slot].active == 0 || D_003967D0[slot].unk24 <= 0) {
        func_005C13D0(o, slot);
        func_005C15E0(o);
        return 0;
    }
    if (who == 1 && o->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
        switch ((s8)func_00581A00(slot, o, o->unk1E2)) {
        case 0:
        case 1:
            break;
        case 2:
            func_005C13D0(o, slot);
            func_005C15E0(o);
            break;
        case 3:
            return 1;
        }
        return 1;
    }
    func_005814A0(slot);
    if (((s8 *)o)[1] != 0) {
        func_006313A0(o, slot, 0xF);
    }
    obj = (ItemObj *)D_003967D0[slot].obj;
    if (obj != NULL) {
        obj->pos[1] += 10.0f;
    }
    if (func_00191A70(o->unkCD4 + o->unkBC8) <= 0xAAB) {
        o->unkBCD = 1;
    } else if (o->unkCD4 + o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    turn = D_006E6A90[D_006E5940[func_00584800(slot)].unk9].turn;
    v.x *= D_006E6A90[D_006E5940[func_00584800(slot)].unk9].speed;
    v.y *= D_006E6A90[D_006E5940[func_00584800(slot)].unk9].speed;
    v.z *= D_006E6A90[D_006E5940[func_00584800(slot)].unk9].speed;
    v.y = D_006E6A90[D_006E5940[func_00584800(slot)].unk9].up[o->unkBCD];
    switch ((s8)func_00583550(slot, &v.x, turn.v)) {
    case 0:
        break;
    case 1:
        func_005521B0(o, (f32 *)((u8 *)o + 0x50), &v.x, slot);
        func_001B7250(o, 0x10);
        func_005C13D0(o, slot);
        func_005C15E0(o);
        break;
    case 2:
        func_005521B0(o, (f32 *)((u8 *)o + 0x50), &v.x, slot);
        func_001B7250(o, 0x10);
        break;
    }
    if (who == 1) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        D_00389650.fought = 1;
        D_00389650.throws++;
    }
    o->unkD92 |= 0x400;
    return 0;
}
#endif

s32 func_0061D9A0(DrawObjFull *o);
s32 func_00555210(DrawObjFull *o);
s32 func_00556680(DrawObjFull *o);
extern void (*D_006DEC90[])(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, s32 a);
extern s32 D_006E6C70[];        /* per character: a full virus gauge */

/* An action's buttons (by act[0]; 2: func_00554EF0). */
void func_00639D30(DrawObjFull *o) {
    D_006DEC90[o->act[0]](o);
}

/* What the player's buttons do during each of them (func_00554EF0's kinds): 1 when they changed
   the action. The shot (2): an automatic weapon goes on while 0x20 and the aim are held and
   rounds are left; past the frame the motion allows (0xCE2 bit 7) any button does as at the aim. */
#ifndef VERSION_F2
s32 func_00555610(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        if (!(o->ctrl.cur & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (!(o->ctrl.cur & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (D_003967D0[o->unkC7C].unk24 == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if ((o->ctrl.cur & 0xB3F) && func_00555210(o)) {
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003967F4[][0x1E];
s32 F2_func_00556720(DrawObjFull *arg0);

s32 func_00555610(DrawObjFull *o) {
    u32 temp_a2;

    u8 temp_s1;

    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    temp_a2 = D_006E5940[(u16)o->unkCA8].flags;
    if (temp_a2 & 8) {
        if (!(o->ctrl.cur & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (!(o->ctrl.cur & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (*D_003967F4[o->unkC7C] == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if ((temp_a2 & 0x200000) && (o->ctrl.cur & 0x800) && (o->ctrl.cur & 0xF)) {
            temp_s1 = o->act[3];
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0x14;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = temp_s1;
            F2_func_00556720(o);
            return 1;
        }
        if (o->unkCE2 & 0x80) {
            if ((o->ctrl.cur & 0xB3F) && (func_00555210(o) != 0)) {
                return 1;
            }
        
            return 0;
        }
        return 0;
    }
    if ((o->unkCE2 & 0x80) && ((o->ctrl.cur & 0xB3F) && (func_00555210(o) != 0))) {
        return 1;
    }
    return 0;
}
#endif

/* The blow (3): the same, but only the aim's buttons. */
s32 func_00555770(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 8) {
        if (!(o->ctrl.cur & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (!(o->ctrl.cur & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (D_003967D0[o->unkC7C].unk24 == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    if (o->unkCE2 & 0x80) {
        if (!(o->ctrl.cur & 0x440)) {
            return 0;
        } else if (func_00555210(o)) {
            return 1;
        }
    }
    return 0;
}

/* Turning right (5): over when the aim or the direction (8) is let go; 0x20 attacks, 0x10 as at
   the aim. */
#ifndef VERSION_F2
s32 func_00555950(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        func_00555210(o);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && func_00556680(o)) {
        return 1;
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];
s32 F2_func_00556720(DrawObjFull *arg0);
s32 func_0062D6A0(DrawObjFull *o);

s32 func_00555950(DrawObjFull *o) {
    s32 var_v0;

    u32 temp_v1;

    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    temp_v1 = o->ctrl.pressed;
    if (temp_v1 & 0x20) {
        func_00555210(o);
        return 1;
    }
    if ((temp_v1 & 0x10) && (func_00556680(o) != 0)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x800) {
        if (!(o->ctrl.cur & 0x400)) {
            return 0;
        }
        o->unk24 = func_0062D6A0(o);
        if (o->unkCDC != 0xFF) {
            o->act[0] = 2;
            o->act[1] = 0xA;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        goto block_15;

        return var_v0;
    }
block_15:
    if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) != 0xC) {
        if ((o->ctrl.cur & 0x800) && (o->ctrl.cur & 0xF)) {
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            F2_func_00556720(o);
            return 1;
        }
        goto block_20;
    }
block_20:
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 8)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* Turning left (6; direction 4). */
#ifndef VERSION_F2
s32 func_00555A40(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        func_00555210(o);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && func_00556680(o)) {
        return 1;
    }
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00555A40(DrawObjFull *o) {
    s32 var_v0;

    u32 temp_v1;

    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    temp_v1 = o->ctrl.pressed;
    if (temp_v1 & 0x20) {
        func_00555210(o);
        return 1;
    }
    if ((temp_v1 & 0x10) && (func_00556680(o) != 0)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x800) {
        if (!(o->ctrl.cur & 0x400)) {
            return 0;
        }
        o->unk24 = func_0062D6A0(o);
        if (o->unkCDC != 0xFF) {
            o->act[0] = 2;
            o->act[1] = 0xA;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        goto block_15;

        return var_v0;
    }
block_15:
    if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) != 0xC) {
        if ((o->ctrl.cur & 0x800) && (o->ctrl.cur & 0xF)) {
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            F2_func_00556720(o);
            return 1;
        }
        goto block_20;
    }
block_20:
    o->unkCDC = 0xFF;
    if (!(o->ctrl.cur & 4)) {
        o->act[0] = 2;
        o->act[1] = 9;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* Kind 0xD, a run of blows: 0x20 again between two frames of the first (14 to 26) or the second
   (12 to 24) goes on to the next one, too early or late spoils it (steps 10, 11). */
s32 func_00555D90(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if (o->unkBCD == 1 && (o->ctrl.pressed & 0x20)) {
            if (!(o->unk1E4 < 14.0f) && o->unk1E4 <= 26.0f) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 10;
            return 1;
        }
        break;
    case 5:
        if (o->ctrl.pressed & 0x20) {
            if (!(o->unk1E4 < 12.0f) && o->unk1E4 <= 24.0f) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 11;
            return 1;
        }
        break;
    }
    if (o->unkCE2 & 0x80) {
        if (!(o->ctrl.cur & 0x440)) {
            return 0;
        } else if (func_00555210(o)) {
            return 1;
        }
    }
    return 0;
}

/* While steps 10 and 11 hold: 8 / 4 turn, 2 degrees a frame at 60; letting go of 0x10 or the aim
   ends it (step 0xFF). */
s32 func_005F7F00(DrawObjFull *o) {
    s16 turn = 364;

    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 10:
    case 11:
        turn *= (s16)(D_00306590.unkC != 0 ? 2 : 1);
        if (o->ctrl.cur & 8) {
            o->unk92 -= turn;
        }
        if (o->ctrl.cur & 4) {
            o->unk92 += turn;
        }
        if (!(o->ctrl.cur & 0x10) || !(o->ctrl.cur & 0x440)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Step 4 ends when the virus gauge is full or 0x10 let go; step 5, past its frame, gets up (1 / 0,
   func_00639D30) unless it is full. */
s32 func_005F7FF0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if ((u32)o->unkBAC >= (u32)D_006E6C70[o->unkB98]) {
            o->act[2] = 0xFF;
        } else if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    case 5:
        if ((u32)o->unkBAC < (u32)D_006E6C70[o->unkB98] && (o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Step 2 (step 5 and func_0064C620) and step 3 (2 / 0xF) end when 0x10 or the aim is let go. */
s32 func_005F8110(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if (!(o->ctrl.cur & 0x10) || !(o->ctrl.cur & 0x440)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
        }
        break;
    case 3:
        if (!(o->ctrl.cur & 0x10) || !(o->ctrl.cur & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    }
    return 0;
}

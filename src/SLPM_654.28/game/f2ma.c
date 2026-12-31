#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "thanatos.h"
#include "thing.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);

extern f32 F2_D_0024928C;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern s16 F2_D_0024B200;
extern s16 F2_D_0073C530;
extern s32 D_00306620;
extern s32 D_00720B18;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_0076A6C0;
extern s32 F2_D_0076A714;
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_00720AA0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
extern void (*F2_D_00249FB4[])(s32 a0);
f32 func_006A89C0(s32 n);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_0069AE70(u8 *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069E920(Thing *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069F0D0(s32 arg0);
s32 F2_func_0069F7A0(Thing *arg0, f32 fparg0);
s32 F2_func_0069F850(u8 *arg0);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 F2_func_006B5E40(u8 *arg0);
s32 func_00540A10(s32 n);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_0068A0B0(Npc *n);
s32 func_006A8860(u8 room, s16 y);
s64 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
u8 *func_006A69F0(s32 a, u8 *p, u16 tbp, void *m);
u8 F2_func_0069AF10(u8 *arg0);
void *memset(void *p, s32 c, u32 n);
void F2_func_005B4070(Thing *arg0, f32 fparg0);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E94F0(DrawObjFull *arg0, s64 arg1, s64 arg2);
void F2_func_00699010(Npc *arg0);
void F2_func_00699BD0(Npc *arg0);
void F2_func_0069C690(Npc *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069F480(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_006A8970(u8 *out);

s32 F2_func_0069E7B0(Npc *arg0) {
    DrawObjFull *var_s1;

    s32 temp_s0;

    var_s1 = D_00476DD0;
    if (FIELD(arg0, s16, 0xD80) != 0) {
        return 0;
    }
    if (F2_D_0024B1F4 == 0) {
        return 0;
    }
    FIELD(arg0, f32, 0xC60) = (f32)FIELD(F2_D_0024B1F4, f32, 0x38);
    FIELD(arg0, f32, 0xC64) = (f32)FIELD(F2_D_0024B1F4, f32, 0x3C);
    FIELD(arg0, f32, 0xC68) = (f32)FIELD(F2_D_0024B1F4, f32, 0x40);
    if (!(func_0068A0B0(arg0) & 0xFF)) {
        return 0;
    }
    if (!(FIELD(arg0, f32, 0xBEC) < 200.0f)) {
        return 0;
    }
    F2_D_0024B200 = 0;
loop_16:
    if (F2_D_0024B200 >= 4) {
        return 0;
    }
    temp_s0 = F2_func_00611900((Thing *) arg0, var_s1, 0x4718, 0x16, 200.0f) & 0xFFFF;
    if (temp_s0 & 0x8000) {
        if (((s16)FIELD(F2_D_0024B1F4, s16, 0x542) / 3) >= FIELD(F2_D_0024B1F4, s16, 0x540)) {
            F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B1F8 < (s32)FIELD(arg0, u8, 0xBCD)) {
                return 0xFFFF;
            }
            return temp_s0;
        }
        return temp_s0;
    }
    var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
    F2_D_0024B200 += 1;
    goto loop_16;
}


void F2_func_00699010(Npc *arg0) {
    u8 frame[0x80];
    Vec3 v;

    f32 temp_f1;

    arg0->unk54A = 7;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    arg0->unk31[1] = 0xFF;
    arg0->unkF4[0x21] |= 1;
    FIELD(arg0, s8, 0xD89) = 1;
    switch (arg0->act[2]) {
    case 0xFF:
        if (!(func_0068A0B0(arg0) & 0xFF)) {
            func_0055C030((Thing *) arg0, 1.0f);
            return;
        }
        if (FIELD((D_0071A05E + (arg0->unkB98 * 0x60)), u8, 0) != 0) {
        case 0:
            arg0->unkC = (0x3C / (s32)D_0023BF7C) * FIELD((D_0071A071 + (arg0->unkB98 * 0x60)), u8, 0);
            FIELD(frame, s32, 0x68) = 0x41D80000;
            FIELD(frame, f32, 0x60) = 0.0f;
            FIELD(frame, s32, 0x64) = 0;
            func_00340310(arg0->unk90, arg0->unk92, arg0->unk94, (f32 *)(frame + 0x20));
            func_001913A0(&v.x, (const f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
            FIELD(arg0, f32, 0xD24) = (f32)FIELD(&v.x, f32, 0);
            FIELD(arg0, f32, 0xD28) = (f32)FIELD(&v.x, f32, 4);
            arg0->unkD28 = FIELD(&v.x, s32, 8);
            FIELD(arg0, f32, 0xD28) = 0.0f;
            arg0->unkCC[0] = -(v.x / 50.0f);
            arg0->unkCC[1] = -2.0f;
            arg0->unkCC[2] = -(v.z / 50.0f);
            FIELD((D_0071A05A + (arg0->unkB98 * 0x60)), s8, 0) = 0;
            FIELD(arg0, s8, 0xC48) = 0;
            func_00602250((f32 *) &arg0->unkC50, func_006022A0(arg0->unk38, -1) & 0xFF);
            func_00576690((Thing *) arg0, 0x5A);
            arg0->act[2] = 1;
        }
        func_0055C030((Thing *) arg0, 1.0f);
        break;
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 20.0f)) {
            arg0->act[2] += 1;
            F2_func_0069F480((Thing *) arg0, 0xB, 0, 0.0f, 10.0f);
            func_0055C4B0((Thing *) arg0);
        }
        break;
    case 3:
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->act[2] += 1;
        }
        break;
    case 4:
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 16.0f)) {
            FIELD(arg0, s8, 0xBBD) = 1;
            arg0->unk38[1] += FIELD(arg0, f32, 0xD28);
            temp_f1 = FIELD(arg0, f32, 0xD28) + arg0->unkCC[1];
            FIELD(arg0, f32, 0xD28) = temp_f1;
            if (temp_f1 < 0.0f) {
                arg0->act[2] += 1;
                arg0->unkC = (s16)(0x14 / (s32)D_0023BF7C);
            }
        }
        break;
    case 5:
        func_0055C030((Thing *) arg0, 1.0f);
        if ((s8)arg0->unk1E8[9] & 0x40) {
            arg0->act[2] += 1;
        }
    case 6:
        FIELD(arg0, s8, 0xBBD) = 1;
        arg0->unk54A = 1;
        arg0->unk38[1] += FIELD(arg0, f32, 0xD28);
        FIELD(arg0, f32, 0xD28) += arg0->unkCC[1];
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->unkC = 0;
            if (arg0->unk38[1] < arg0->unk170) {
                arg0->act[2] = 7;
                arg0->unk38[1] = arg0->unk170;
                F2_func_0069F480((Thing *) arg0, 0x10, 0, 0.0f, 10.0f);
                func_0055C4B0((Thing *) arg0);
            }
        }
        break;
    case 7:
        if (func_0055C030((Thing *) arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0((Thing *) arg0, 24.0f) != 0) {
                goto block_33;
            }
        } else {
block_33:
            F2_func_0069E9E0(arg0, 0);
        }
        break;
    }
}


s32 F2_func_006B5E40(u8 *arg0) {
    u8 frame[0x60];
    s16 *var_v0_2;
    s16 *var_v0_4;
    s32 temp_a0;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0_5;
    u8 *temp_s0;
    u8 var_v1;
    u8 *var_v0;

    u8 *var_v0_3;

    if (F2_D_0076A6C0 == 0) {
        return F2_D_0076A714;
    }
    if (D_00306590.unk45 != 1) {
        return F2_D_0076A714;
    }
    memset(D_00720AA0, 0, 0xD4);
    FIELD(arg0, s32, 0x30) = (s32)D_00306620;
    FIELD(arg0, s8, 0x34) = (s8)FIELD(D_00306620, s32, 4);
    FIELD(arg0, s32, 0x38) = (s32)(FIELD(arg0, s32, 0x30) + FIELD(D_00306620, s32, 8));
    FIELD(arg0, u8, 0x35) = (u8)FIELD(D_00306620, s32, 0xC);
    FIELD(arg0, s32, 0x3C) = (s32)(FIELD(arg0, s32, 0x30) + FIELD(D_00306620, s32, 0x10));
    FIELD(arg0, s16, 0x40) = (s16)FIELD(D_00306620, s32, 0x14);
    FIELD(arg0, s16, 0x42) = (s16)FIELD(D_00306620, s32, 0x18);
    FIELD(arg0, s32, 0x44) = (s32)(FIELD(arg0, s32, 0x30) + FIELD(D_00306620, s32, 0x1C));
    temp_s0 = func_006A69F0(0, (u8 *)(FIELD(arg0, s32, 0x30) + FIELD(D_00306620, s32, 0)), D_00306590.mapTbp, arg0);
    var_s1 = D_00720B18;
    var_s2 = 0;
    FIELD(arg0, u8, 0x36) = 0;
    while (var_s2 < (s32)FIELD(arg0, u8, 0x35)) {
        var_v1 = 0xFF;
        if (func_00540A10((s32)FIELD(var_s1, u8, 0x40)) == 1) {
            var_v1 = FIELD(var_s1, u8, 0x40);
            var_v0 = (u8 *)(u8 *)arg0 + var_s2;
        } else {
            var_v0 = (u8 *)(u8 *)arg0 + var_s2;
        }
        FIELD(var_v0, u8, 0x58) = var_v1;
        var_s1 += 0x5C;
        var_s2 += 1;
    }
    while (var_s2 < 0x10) {
        FIELD(((u8 *)(u8 *)arg0 + var_s2), s8, 0x58) = 0xFF;
        var_s2 += 1;
    }
    var_a0 = 0;
    var_v0_2 = (s16 *)(frame + 0x0);
    do {
        var_a2 = 0;
        FIELD(var_v0_2, u8, 0x50) = 0xFF;
        var_v0_3 = arg0;
loop_15:
        if (FIELD(var_v0_3, u8, 0x58) == var_a0) {
            FIELD(var_v0_2, u8, 0x50) += 1;
        }
        var_a2 += 1;
        var_v0_3 = (u8 *)(u8 *)arg0 + var_a2;
        if (var_a2 < 0x10) {
            goto loop_15;
        }
        var_a0 += 1;
        var_v0_2 = (s16 *)(var_a0 + (s32)frame);
    } while (var_a0 < 0x10);
    FIELD(arg0, u8, 0x36) = 0;
    var_a0_2 = 0;
    var_v0_4 = (s16 *)(frame + 0x0);
    do {
        if (FIELD(var_v0_4, u8, 0x50) != 0xFF) {
            FIELD(arg0, u8, 0x36) += 1;
        }
        var_a0_2 += 1;
        var_v0_4 = (s16 *)(var_a0_2 + (s32)frame);
    } while (var_a0_2 < 0x10);
    temp_a0 = D_0048BF60.unk1D * 0x1100;
    var_v0_5 = func_006A8860(FIELD(((u8 *)&D_00476DD0->unk1E2 + temp_a0), u8, 0), (s16)(s32)FIELD(((u8 *)&D_00476DD0->unk38[1] + temp_a0), f32, 0));
    if (var_v0_5 < 0) {
        var_v0_5 = 0;
    }
    FIELD(arg0, u8, 0x1A) = (u8)var_v0_5;
    FIELD(arg0, u8, 0x14) = (u8)FIELD(arg0, u8, 0x1A);
    FIELD(arg0, u8, 0x15) = (u8)FIELD(arg0, u8, 0x35);
    FIELD(arg0, s32, 0x1C) = 0x3F800000;
    FIELD(arg0, s16, 0x24) = 0;
    FIELD(arg0, s16, 0x26) = 0;
    FIELD(arg0, s16, 0x28) = 0;
    FIELD(arg0, s16, 0x2A) = 0;
    func_006A8970((u8 *)(u8 *)arg0 + 0x48);
    FIELD(arg0, f32, 0x20) = func_006A89C0((s32)FIELD(arg0, u8, 0x14));
    FIELD(arg0, u8, 0x37) = (u8)FIELD((D_00720B18 + (FIELD(arg0, u8, 0x14) * 0x5C)), u8, 0x40);
    return (s32)temp_s0;
}


void F2_func_005B4070(Thing *arg0, f32 fparg0) {
    if (arg0->def != 1) {
        switch (((u16)arg0->layers[0].frame)) {
        case 0x64:
            func_00578E40(0x5A, arg0, 0x35, 1, fparg0);
            return;
        case 0x6E:
            if (func_00578E40(0x20, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x36, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x5A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x94, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x6F:
            if (func_00578E40(0x3A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x5E, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x78, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x70:
            if (func_00578E40(0xE, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x24, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x73:
            if (func_00578E40(0xC, arg0, 2, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x20, arg0, 2, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x78, arg0, 2, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x94, arg0, 2, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x7B:
            if (func_00578E40(8, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x28, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x4A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x6A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x82:
            if ((arg0->act[0] == 7) || (arg0->act[0] == 8)) {
                func_00579240(0x14, arg0, 0, 0x3D, fparg0);
            } else {
                func_00579240(0x14, arg0, 0, 0x2B, fparg0);
            }
            if (func_00578E40(0x4A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x6E, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            func_00578E40(0x16, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x14, arg0, 6, 0, fparg0);
            return;
        case 0x83:
            if (func_00578E40(0x44, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x98, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0xE8, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x110, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0x89:
            func_00579240(0, arg0, 0, 0xA0, fparg0);
            return;
        case 0x8A:
            func_00579240(0, arg0, 2, 0, fparg0);
            func_00578DB0(0, arg0, 0x1B, 0, fparg0);
            if (func_00578E40(0xF8, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xC8:
            func_00579240(0x22, arg0, 0, 0xA1, fparg0);
            func_00578DB0(0x20, arg0, 7, 0, fparg0);
            func_00578E40(0x14, arg0, 0x33, 1, fparg0);
            if (func_00578E40(0x24, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x72, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x82, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xC9:
            func_00578DB0(0x16, arg0, 0x37, 0, fparg0);
            func_00579240(0x3C, arg0, 0, 0xA3, fparg0);
            func_00578DB0(0x3A, arg0, 7, 0, fparg0);
            func_00578DB0(0x8A, arg0, 0x33, 0, fparg0);
            func_00579240(0x88, arg0, 0, 0xA4, fparg0);
            func_00578DB0(0x86, arg0, 7, 0, fparg0);
            func_00578DB0(0x82, arg0, 0x34, 0, fparg0);
            if (func_00578E40(8, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x2C, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x74, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x10A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x122, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xCA:
            func_00578DB0(0x84, arg0, 0x37, 0, fparg0);
            func_00579240(0xA0, arg0, 0, 0xA2, fparg0);
            func_00578DB0(0x8E, arg0, 7, 0, fparg0);
            if (func_00578E40(0x30, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0xA0, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x114, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xCC:
            func_00579240(0, arg0, 0, 0xB1, fparg0);
            if (func_00578E40(0xE, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x1A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x4C, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x5A, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xD2:
            func_00579240(0x12, arg0, 0, 0xAE, fparg0);
            func_00579240(0x34, arg0, 0, 0xC8, fparg0);
            func_00579240(0x38, arg0, 0, 0xAF, fparg0);
            func_00578E40(0xE, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x14, arg0, 7, 0, fparg0);
            func_00578E40(0x3C, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x3C, arg0, 7, 0, fparg0);
            if (func_00578E40(0x1E, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x46, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0xA0, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xD3:
            func_00579240(0x94, arg0, 0, 0xB4, fparg0);
            func_00579240(0xB4, arg0, 0, 0xB5, fparg0);
            func_00579240(0xD4, arg0, 0, 0xB4, fparg0);
            func_00579240(0xF6, arg0, 0, 0xB5, fparg0);
            func_00579240(0x92, arg0, 0, 0xB6, fparg0);
            func_00579240(0xBA, arg0, 0, 0xB7, fparg0);
            func_00579240(0xD2, arg0, 0, 0xB6, fparg0);
            func_00579240(0xF6, arg0, 0, 0xB6, fparg0);
            func_00579240(0xAC, arg0, 2, 0, fparg0);
            func_00579240(0xCC, arg0, 2, 0, fparg0);
            func_00579240(0xEC, arg0, 2, 0, fparg0);
            func_00579240(0x10E, arg0, 2, 0, fparg0);
            func_00578DB0(0x44, arg0, 0x37, 0, fparg0);
            if (func_00578E40(0x196, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0x1DE, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            func_00578DB0(0x92, arg0, 7, 0, fparg0);
            func_00578DB0(0xB4, arg0, 7, 0, fparg0);
            func_00578DB0(0xDA, arg0, 7, 0, fparg0);
            func_00578DB0(0xF8, arg0, 7, 0, fparg0);
            func_00578DB0(0x126, arg0, 7, 0, fparg0);
            func_00578E40(0x92, arg0, 0x33, 1, fparg0);
            func_00578E40(0xB6, arg0, 0x33, 1, fparg0);
            func_00578E40(0xD6, arg0, 0x33, 1, fparg0);
            func_00578E40(0xFA, arg0, 0x33, 1, fparg0);
            return;
        case 0xD4:
            func_00579240(0x44, arg0, 0, 0xA6, fparg0);
            func_00578DB0(0x40, arg0, 7, 0, fparg0);
            func_00578E40(0x2A, arg0, 0x33, 1, fparg0);
            if (func_00578E40(0x36, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
            }
            if (func_00578E40(0xAE, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        case 0xCB:
            func_00579240(0x12, arg0, 0, 0xA5, fparg0);
            func_00578E40(0x16, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x16, arg0, 7, 0, fparg0);
            func_00578E40(0x24, arg0, 0, 1, fparg0);
            func_00578E40(0x44, arg0, 0, 1, fparg0);
            func_00578E40(0xA0, arg0, 0, 1, fparg0);
            return;
        case 0x14A:
            func_00578DB0(0xE, arg0, 0x32, 0, fparg0);
            if (func_00578E40(0x114, arg0, 4, 0, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 2);
                return;
            }
            break;
        case 0x14B:
            func_00578E40(0x18, arg0, 0x30, 1, fparg0);
            if (func_00578E40(0x28, arg0, 0, 1, fparg0) != 0) {
                func_001B7410((DrawObjFull *) arg0, 0, 0);
                return;
            }
            break;
        }
    } else {
        switch (((u16)arg0->layers[0].frame)) {
        case 0x64:
            func_00578E40(0x5A, arg0, 0x35, 1, fparg0);
            return;
        case 0x6E:
            func_00578E40(0x20, arg0, 0x10, 1, fparg0);
            func_00578E40(0x54, arg0, 0x10, 1, fparg0);
            func_00578E40(0x92, arg0, 0x10, 1, fparg0);
            return;
        case 0x6F:
            func_00578E40(0x36, arg0, 0x10, 1, fparg0);
            func_00578E40(0x58, arg0, 0x10, 1, fparg0);
            func_00578E40(0x76, arg0, 0x10, 1, fparg0);
            return;
        case 0x73:
            func_00578E40(0xC, arg0, 0x12, 1, fparg0);
            func_00578E40(0x20, arg0, 0x12, 1, fparg0);
            func_00578E40(0x78, arg0, 0x12, 1, fparg0);
            func_00578E40(0x94, arg0, 0x12, 1, fparg0);
            return;
        case 0x82:
            func_00579240(0x14, arg0, 0, 0x2B, fparg0);
            func_00578E40(0x4A, arg0, 0x10, 1, fparg0);
            func_00578E40(0x6E, arg0, 0x10, 1, fparg0);
            func_00578E40(0x16, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x14, arg0, 0x16, 0, fparg0);
            return;
        case 0xCC:
            func_00578E40(0xE, arg0, 0x10, 1, fparg0);
            func_00578E40(0x1A, arg0, 0x10, 1, fparg0);
            func_00578E40(0x4C, arg0, 0x10, 1, fparg0);
            func_00578E40(0x5A, arg0, 0x10, 1, fparg0);
            return;
        case 0xD2:
            func_00579240(0x12, arg0, 0, 0xAE, fparg0);
            func_00579240(0x34, arg0, 0, 0xC8, fparg0);
            func_00579240(0x38, arg0, 0, 0xAF, fparg0);
            func_00578E40(0xE, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x14, arg0, 0x17, 0, fparg0);
            func_00578E40(0x3C, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x3C, arg0, 0x17, 0, fparg0);
            func_00578E40(0x1E, arg0, 0x10, 1, fparg0);
            func_00578E40(0x46, arg0, 0x10, 1, fparg0);
            func_00578E40(0xA8, arg0, 0x10, 1, fparg0);
            return;
        case 0xD3:
            func_00579240(0x94, arg0, 0, 0xB4, fparg0);
            func_00579240(0xB4, arg0, 0, 0xB5, fparg0);
            func_00579240(0xD4, arg0, 0, 0xB4, fparg0);
            func_00579240(0xF6, arg0, 0, 0xB5, fparg0);
            func_00579240(0x92, arg0, 0, 0xB6, fparg0);
            func_00579240(0xBA, arg0, 0, 0xB7, fparg0);
            func_00579240(0xD2, arg0, 0, 0xB6, fparg0);
            func_00579240(0xF6, arg0, 0, 0xB6, fparg0);
            func_00579240(0xAC, arg0, 2, 0, fparg0);
            func_00579240(0xCC, arg0, 2, 0, fparg0);
            func_00579240(0xEC, arg0, 2, 0, fparg0);
            func_00579240(0x10E, arg0, 2, 0, fparg0);
            func_00578DB0(0x44, arg0, 0x37, 0, fparg0);
            func_00578E40(0x196, arg0, 0x10, 1, fparg0);
            func_00578E40(0x1DE, arg0, 0x10, 1, fparg0);
            func_00578DB0(0x92, arg0, 0x17, 0, fparg0);
            func_00578DB0(0xB4, arg0, 0x17, 0, fparg0);
            func_00578DB0(0xDA, arg0, 0x17, 0, fparg0);
            func_00578DB0(0xF8, arg0, 0x17, 0, fparg0);
            func_00578DB0(0x126, arg0, 0x17, 0, fparg0);
            func_00578E40(0x92, arg0, 0x33, 1, fparg0);
            func_00578E40(0xB6, arg0, 0x33, 1, fparg0);
            func_00578E40(0xD6, arg0, 0x33, 1, fparg0);
            func_00578E40(0xFA, arg0, 0x33, 1, fparg0);
            return;
        case 0xD4:
            func_00579240(0x44, arg0, 0, 0xA6, fparg0);
            func_00578E40(0x2A, arg0, 0x33, 1, fparg0);
            func_00578E40(0x36, arg0, 0x10, 1, fparg0);
            func_00578DB0(0x40, arg0, 0x17, 0, fparg0);
            func_00578E40(0xAE, arg0, 0x10, 1, fparg0);
            return;
        case 0xCB:
            func_00579240(0x12, arg0, 0, 0xA5, fparg0);
            func_00578E40(0x16, arg0, 0x33, 1, fparg0);
            func_00578DB0(0x16, arg0, 0x17, 0, fparg0);
            func_00578E40(0x24, arg0, 0x10, 1, fparg0);
            func_00578E40(0x44, arg0, 0x10, 1, fparg0);
            func_00578E40(0xA0, arg0, 0x10, 1, fparg0);
            return;
        case 0x14A:
            func_00578DB0(0xE, arg0, 0x32, 0, fparg0);
            func_00578DB0(0x114, arg0, 0x14, 0, fparg0);
            return;
        case 0x14B:
            func_00578E40(0x18, arg0, 0x30, 1, fparg0);
            func_00578E40(0x28, arg0, 0x10, 1, fparg0);
            return;
        }
    }
}


void F2_func_0069C690(Npc *arg0) {
    s32 temp_s0;
    u8 var_v1;

    u8 var_v1_2;

    if (F2_func_0069ED00(arg0) == 0) {
        temp_s0 = F2_func_0069E7B0(arg0) & 0xFFFF;
        if (temp_s0 == 0xFFFF) {
            arg0->act[0] = 2;
            arg0->act[1] = 3;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        if (temp_s0 & 0x8000) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            func_0055C030((Thing *) arg0, 1.0f);
            F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B1F8 < 4) {
                F2_D_0024B1F8 = 5;
            } else {
                F2_D_0024B1F8 = 0;
            }
            if (temp_s0 & 1) {
                var_v1 = F2_D_0024B1F8;
            } else {
                var_v1 = F2_D_0024B1F8 + 1;
            }
            arg0->act[1] = var_v1;
            return;
        }
        if ((func_0068A0B0(arg0) & 0xFF) && (FIELD(arg0, s16, 0xD7E) == 0)) {
            arg0->unk92 ^= -0x8000;
            if (F2_func_00611900((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F4, 0x8000, 0x16, 250.0f) != 0) {
                arg0->unk92 ^= -0x8000;
                F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 1;
                arg0->act[0] = 2;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                if (temp_s0 & 1) {
                    var_v1_2 = 7;
                } else {
                    var_v1_2 = 8;
                }
                arg0->act[1] = var_v1_2;
                return;
            }
            arg0->unk92 ^= -0x8000;
            goto block_19;
        }
block_19:
        arg0->unkF4[0x21] |= 1;
        F2_D_00249FB4[arg0->act[1]]((s32)arg0);
    }
}


void F2_func_00699BD0(Npc *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f12_3;
    s16 var_v1_3;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s64 temp_a0;
    s64 temp_v1_3;
    u8 var_v1;

    u8 var_v1_2;

    if (FIELD(arg0, u8, 0xD84) == 0) {
        FIELD(arg0, f32, 0xC60) = (f32)FIELD(F2_D_0024B1F4, f32, 0x38);
        FIELD(arg0, f32, 0xC64) = (f32)FIELD(F2_D_0024B1F4, f32, 0x3C);
        FIELD(arg0, f32, 0xC68) = (f32)FIELD(F2_D_0024B1F4, f32, 0x40);
    }
    if (FIELD(arg0, u8, 0xD83) == 0) {
        if ((F2_func_0069ED00(arg0) == 0) && (F2_func_0069E920((Thing *) arg0) == 0)) {
            temp_s0 = F2_func_0069E7B0(arg0) & 0xFFFF;
            if (temp_s0 == 0xFFFF) {
                arg0->act[0] = 2;
                arg0->act[1] = 3;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                return;
            }
            if (temp_s0 & 0x8000) {
                arg0->act[0] = 2;
                arg0->act[1] = 0;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                func_0055C030((Thing *) arg0, 1.0f);
                F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 0xF;
                if ((s32)F2_D_0024B1F8 < 4) {
                    F2_D_0024B1F8 = 5;
                } else {
                    F2_D_0024B1F8 = 0;
                }
                if (temp_s0 & 1) {
                    var_v1 = F2_D_0024B1F8;
                } else {
                    var_v1 = F2_D_0024B1F8 + 1;
                }
                arg0->act[1] = var_v1;
                return;
            }
            if ((func_0068A0B0(arg0) & 0xFF) && (FIELD(arg0, s16, 0xD7E) == 0)) {
                arg0->unk92 ^= -0x8000;
                if (F2_func_00611900((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F4, 0x8000, 0x16, 250.0f) != 0) {
                    arg0->unk92 ^= -0x8000;
                    F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 1;
                    arg0->act[0] = 2;
                    arg0->act[2] = 0xFF;
                    arg0->act[3] = 0;
                    if (temp_s0 & 1) {
                        var_v1_2 = 7;
                    } else {
                        var_v1_2 = 8;
                    }
                    arg0->act[1] = var_v1_2;
                    return;
                }
                arg0->unk92 ^= -0x8000;
                goto block_25;
            }
            goto block_25;
        }
    } else {
block_25:
        FIELD(arg0, s8, 0xD89) = 1;
        switch (arg0->act[2]) {
        default:
                            if (arg0->act[2] != 1) {
                                if (arg0->act[2] != 0) {
                                    if (arg0->act[2] != 0xFF) {
                                        goto block_62;
                                    }
                                    FIELD(arg0, s8, 0xC54) = 0x40;
                                    goto block_33;
                                }
            block_33:
                                arg0->act[2] = 1;
                                FIELD(arg0, s16, 0xD74) = 0;
                                FIELD(arg0, u8, 0xD84) = 0;
                                func_00605690((Thing *) arg0, (f32 *) &arg0->unkC50, (s32)arg0->unkBDC[1], 0x6AA4, (s8)arg0->unkC88[8]);
                                if ((s8)arg0->unkC88[7] != -1) {
                                    if ((s8)arg0->unkC88[7] != 1) {
                                        if ((s8)arg0->unkC88[7] != 0) {
                                        }
                                        if (F2_D_0073C530 != arg0->unk1F2) {
                                            F2_func_0069F480((Thing *) arg0, 2, 0, 0.0f, 10.0f);
                                        }
                                        goto block_62;
                                    }
                                    arg0->act[2] = 2;
                                    FIELD(arg0, s16, 0xD6C) = 0x1D4;
                                    temp_v0 = F2_func_0069F940((u8 *) arg0, 6);
                                    if (temp_v0 >= 0) {
                                        var_f12 = (f32)temp_v0;
                                    } else {
                                        var_f12 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
                                    }
                                    F2_func_0069F480((Thing *) arg0, 6, 0, var_f12, 20.0f);
                                    return;
                                }
                                arg0->act[2] = 2;
                                FIELD(arg0, s16, 0xD6C) = -0x1D4;
                                temp_v0_2 = F2_func_0069F940((u8 *) arg0, 5);
                                if (temp_v0_2 >= 0) {
                                    var_f12_2 = (f32)temp_v0_2;
                                } else {
                                    var_f12_2 = 2.0f * (f32)(((u32)temp_v0_2 >> 1) | (temp_v0_2 & 1));
                                }
                                F2_func_0069F480((Thing *) arg0, 5, 0, var_f12_2, 20.0f);
                                return;
                            }
                            func_0055C030((Thing *) arg0, 1.0f);
                            if (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + (u8 *)arg0), s16, 0xC00) < 0xFA) {
                                F2_func_0069E9E0(arg0, 0);
                                return;
                            }
            block_62:
                            if (F2_func_0069F0D0((s32)arg0) != 0) {
                                if (FIELD(arg0, u8, 0xD84) != 0) {
                                    F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
                                    temp_f0 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
                                    F2_D_0024B1E8 = temp_f0;
                                    F2_D_0024B1E4 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0));
                                } else {
                                    F2_D_0024B1E4 = 0.0f;
                                }
                                if (F2_D_0024B1E4 <= 50.0f) {
                                    arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                                    arg0->unkC88[0x1F] = func_00602B40(arg0, FIELD(arg0, u8, 0xC43), (f32 *) &arg0->unkC50, (const f32 *)(F2_D_0024B1F4 + 0x38), arg0->unk38);
                                    arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
                                }
                                FIELD(arg0, u8, 0xD84) = 1;
                                goto block_77;
                            }
                            FIELD(arg0, u8, 0xD84) = 0;
                            F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
                            temp_f0_2 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
                            F2_D_0024B1E8 = temp_f0_2;
                            temp_f20 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0_2 * temp_f0_2));
                            if (F2_func_0069AE70((u8 *) arg0) != 0) {
                                if (FIELD(arg0, f32, 0xBEC) < 200.0f) {
                                    if (func_006055F0((Thing *) arg0, (const f32 *)(F2_D_0024B1F4 + 0x38), 0x5550) != 0) {
                                        arg0->act[2] = 3;
                                        arg0->unkF4[0x21] |= 1;
                                        F2_func_0069F480((Thing *) arg0, 0, 0, 0.0f, 10.0f);
                                        return;
                                    }
                                    goto block_73;
                                }
                                goto block_74;
                            }
            block_73:
            block_74:
                            if (temp_f20 <= 50.0f) {
                                arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                                arg0->unkC88[0x1F] = func_00602B40(arg0, FIELD(arg0, u8, 0xC43), (f32 *) &arg0->unkC50, (const f32 *)(F2_D_0024B1F4 + 0x38), arg0->unk38);
                                arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
                            }
                            FIELD(arg0, f32, 0xC60) = (f32)FIELD(F2_D_0024B1F4, f32, 0x38);
                            FIELD(arg0, f32, 0xC68) = (f32)FIELD(F2_D_0024B1F4, f32, 0x40);
            block_77:
                            temp_a0 = (s16)(func_00605690((Thing *) arg0, (f32 *) &arg0->unkC50, (s32)arg0->unkBDC[1], 0x6AA4, (s8)arg0->unkC88[8]));
                            if ((s8)arg0->unkC88[7] != 0) {
                                var_v1_3 = arg0->unk92 + temp_a0;
                            } else {
                                var_v1_3 = arg0->unk92 + temp_a0;
                            }
                            arg0->unk92 = var_v1_3;
                            temp_v1_3 = FIELD(arg0, s16, 0xD74) + 1;
                            FIELD(arg0, s16, 0xD74) = (s16)temp_v1_3;
                            if (((s16)(temp_v1_3)) >= (0xB4 / (s32)D_0023BF7C)) {
                                arg0->act[0] = 1;
                                arg0->act[1] = 2;
                                arg0->act[2] = 0xFF;
                                arg0->act[3] = 0;
                                func_0055C520((Thing *) arg0);
                                if (arg0->unk1F2 == 0x6E) {
                                    F2_func_0069F480((Thing *) arg0, 3, 0, 16.0f, 10.0f);
                                    return;
                                }
                                F2_func_0069F480((Thing *) arg0, 3, 0, 0.0f, 10.0f);
                            }
            break;
        case 2:
            arg0->unk92 += FIELD(arg0, s16, 0xD6C);
            func_0055C030((Thing *) arg0, 1.0f);
            if (func_006055F0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x6AA4) != 0) {
                arg0->act[2] = 1;
                temp_v0_3 = F2_func_0069F850((u8 *) arg0);
                if (temp_v0_3 >= 0) {
                    var_f12_3 = (f32)temp_v0_3;
                } else {
                    var_f12_3 = 2.0f * (f32)(((u32)temp_v0_3 >> 1) | (temp_v0_3 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_3, 20.0f);
            }
            break;
        case 3:
            func_0055C030((Thing *) arg0, 1.0f);
            if (F2_func_0069AF10((u8 *) arg0) != 0) {
                arg0->act[2] = 0;
            }
            break;
        }
    }
}

#endif

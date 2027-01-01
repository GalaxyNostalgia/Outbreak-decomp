#include "common.h"
#ifdef VERSION_F2
/* File 2's title (DEMO.BIN): what the drafts of f2title.c left. */
#include "camera.h"
#include "cri.h"
#include "ctrl.h"
#include "f2names.h"
#include "game.h"
#include "jobs.h"
#include "kernel.h"
#include "libgraph.h"
#include "model.h"
#include "motion.h"
#include "object.h"
#include "options.h"
#include "ps2mem.h"
#include "system.h"
#include "task.h"


extern s32 D_0023A448;
extern s32 D_0023A44C;
extern s32 D_0023BA70;
extern s32 D_0023BE40;
extern u8 D_00301D60[];
extern f32 F2_D_0024921C;
extern f32 F2_D_00249220;
extern u8 F2_D_002496D0[];
extern u8 *F2_D_0024B074;
extern f32 F2_D_00249148;
extern s32 F2_D_0028FCB8;
extern s32 F2_D_0028FF74;
extern s32 F2_D_0028FF7C;
extern s32 F2_D_0028FF80;
extern u8 F2_D_00311E10[];
extern u8 F2_D_00311E14[];
extern u8 F2_D_00565540[];
extern u8 F2_D_00565B60[];
extern u8 F2_D_00565BDE[];
extern u8 F2_D_00565C32[];
extern s16 F2_D_00565E62[7];
extern s32 F2_D_00568484;
extern u8 F2_D_0056848C[];
extern u8 F2_D_00568498[];
extern s32 F2_D_005684B4;
extern u8 F2_D_0056A8E0[];
extern u8 F2_D_0056A9D0[];
extern s32 F2_D_0056B870[];
extern u8 F2_D_0056BF60[];
extern u8 F2_D_0056C5B8[];
extern u8 F2_D_0056C5C0[];
extern u8 F2_D_0056C5C8[];
extern u8 F2_D_0056C6F0[];
extern u8 F2_D_0056C730[];
extern u8 F2_D_0056C740[];
extern u8 F2_D_0056C750[];
extern u8 F2_D_0056C790[];
extern u8 F2_D_0056C7D0[];
extern u8 F2_D_0056C800[];
extern u8 F2_D_0056C840[];
extern u8 F2_D_0056C880[];
extern u8 F2_D_0056C8B0[];
extern u8 F2_D_0056C8B8[];
extern u8 F2_D_0056C8C0[];
extern u8 F2_D_0056C8C8[];
extern u8 F2_D_0056C8D0[];
extern u8 F2_D_0056CA90[];
extern u8 F2_D_0056CB90[];
extern u8 F2_D_0056CC90[];
extern u8 F2_D_0056CE90[];
extern u8 F2_D_0056CF90[];
extern u8 F2_D_0056D190[];
extern u8 F2_D_0056D290[];
extern u8 F2_D_0056D390[];
s32 F2_func_001B6150(char *s);
void F2_func_00350920(s32 arg0, void *arg1);
void F2_func_00546870(u8 *arg0, s32 arg1);
s32 F2_func_00546DB0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 fparg0, f32 fparg1);

u8 F2_func_00547860(u8 *arg0, s32 bone);
void F2_func_00547AA0(u8 *arg0, u8 *arg1);
void F2_func_00547B60(u8 *arg0, s32 arg1);
void F2_func_00549180(u8 *arg0);
void F2_func_0054AE10(s32 arg0, s32 x, s32 y, s16 rows, s32 shown, s32 at, s16 h);
void F2_func_0054B990(u8 *arg0);
void F2_func_0054BDB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 F2_func_005517C0(s32 arg0);
void F2_func_00552340(u8 *arg0);
void F2_func_0055D0C0(void);
void F2_func_0055F650(void);
s32 F2_func_00561230(s32 arg0);
s32 F2_func_00561850(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_00561C30(s32 arg0, s32 arg1);
s32 F2_func_00561E20(s32 arg0);
s32 F2_func_005620F0(s32 arg0);
void F2_func_00562550(u8 *arg0, s32 arg1, s32 arg2);
s32 func_00114F10(s32 arg0);
void func_001168E0(void);
void func_0011DA00(s32 arg1, s32 a1, s32 a2);
s32 func_0018D0E0(void);
void func_0018F7C0(f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
f32 func_00191A70(f32 x);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_00192060(FlBone *dst, FlBone *src, u16 id, f32 a, f32 b);
s32 func_00192500(FlBone *root, u16 id);
s32 func_001925C0(FlBone *root, s32 motion, u16 id);
f32 func_00192740(s32 motion);
s8 func_00192760(s32 motion, f32 *out);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
void func_001A0E90(void);
f32 func_001A42E0(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
void func_001A83F0(void);
void func_001A8430(void);
void func_001AD470(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6310(void *arg0, void *arg1);
void func_001BAB90(void);
void func_001BBAD0(void);
void func_001BF860(void);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_0034D120(u8 who, u8 *p);
void func_0054BFF0(u8 *arg0, s32 arg1, s32 arg2);
void func_0054C240(void);
s32 sprintf(char *s, const char *f, ...);
char *strcpy(char *d, const char *s);

s32 F2_func_00546DB0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 fparg0, f32 fparg1) {
    FlBone *temp_v0;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    f32 var_f20;
    s32 temp_a4;
    s32 temp_s0;
    s32 var_v1;
    s32 var_v1_2;
    u16 var_s0;
    u8 *temp_s1;
    u8 temp_v1_2;
    u8 *temp_a0;

    u8 *temp_s2;

    temp_a4 = arg3 & 0xFFFF;
    temp_s1 = *FIELD(arg0, u8 **, 0x34);
    temp_a0 = arg0 + (temp_a4 << 5);
    temp_s2 = (u8 *)temp_a0 + 0x1E4;
    if (arg2 & 0x4000) {
        return 1;
    }
    if (arg2 >= 0x7D0) {
        return 1;
    }
    switch (FIELD(arg1, u8, 2)) {
    case 0:
    case 2:
        var_s0 = FIELD((((((arg3 & 0xFFFF) - FIELD(arg1, u8, 0)) + (((arg2 / 100) * 0xC8) + ((arg2 % 100) * FIELD(arg1, u8, 1)))) * 2) + (u8 *)arg1), u16, 4);
        break;
    case 1:
        var_s0 = FIELD(((((FIELD(((u8 *)(u8 *)arg1 + ((arg2 & 0x7FFF) * 2)), u16, 0xFA4) & 0x7FFF) + temp_a4) * 2) + (u8 *)arg1), u16, 4);
        break;
    }
    if (var_s0 == 0) {
        func_00192500(FIELD(temp_s1, FlBone *, 0), arg3);
        memset(temp_s2, 0, 0x20);
        return 1;
    }
    FIELD(temp_s2, s16, 0xE) = arg2;
    FIELD(temp_a0, f32, 0x1E4) = fparg0;
    if (D_00306590.unkC != 0) {
        var_f20 = 2.0f;
    } else {
        var_f20 = 1.0f;
    }
    var_f13 = fparg1 / var_f20;
    if (!(var_f13 >= 2.1474836e9f)) {
        var_v1 = (s32)var_f13;
    } else {
        var_v1 = (s32)(var_f13 - 2.1474836e9f) | 0x80000000;
    }
    FIELD(temp_s2, s16, 0x18) = (s16)var_v1;
    FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) & ~8);
    FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) & ~0x10);
    if (var_f13 != 0.0f) {
        if (var_f13 < 0.0f) {
            FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) | 0x10);
            temp_f0 = func_00191A70(var_f13);
            var_f13 = temp_f0;
            if (!(temp_f0 >= 2.1474836e9f)) {
                var_v1_2 = (s32)temp_f0;
            } else {
                var_v1_2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
            }
            FIELD(temp_s2, s16, 0x18) = (s16)var_v1_2;
        }
        FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) | 8);
        FIELD(temp_s2, f32, 0x10) = (f32)(1.0f / (1.0f + var_f13));
        FIELD(temp_s2, s32, 0x14) = 0;
        F2_func_00547B60(arg0, (s32)arg3);
        if (!(arg3 & 0xFFFF)) {
            FIELD(arg0, f32, 0x4FC) = (f32)FIELD(arg0, f32, 0x4E4);
            FIELD(arg0, f32, 0x500) = (f32)FIELD(arg0, f32, 0x4E8);
            FIELD(arg0, f32, 0x504) = (f32)FIELD(arg0, f32, 0x4EC);
        }
    }
    temp_s0 = var_s0 & 0xFFFF;
    func_001925C0(FIELD(temp_s1, FlBone *, 0), temp_s0, arg3);
    func_00192BD0(fparg0, FIELD(temp_s1, FlBone *, 0), arg3);
    if (!(arg3 & 0xFFFF)) {
        if (fparg0 < var_f20) {
            FIELD(arg0, f32, 0x508) = 0.0f;
            FIELD(arg0, f32, 0x50C) = 0.0f;
            FIELD(arg0, f32, 0x510) = 0.0f;
            F2_func_00547AA0(arg0, temp_s1);
        } else {
            temp_v1_2 = FIELD(arg0, u8, 2);
            if ((temp_v1_2 != 1) && (temp_v1_2 != 0)) {
                var_f0 = 1.0f;
            } else {
                var_f0 = FIELD(arg0, f32, 0xBC0);
            }
            func_00191F90(fparg0 - (var_f20 * var_f0), fparg0, (f32 *) (arg0 + 0x4E4), FIELD(temp_s1, FlBone *, 4));
            temp_v0 = FIELD(temp_s1, FlBone *, 4);
            FIELD(arg0, f32, 0x508) = (f32)temp_v0->local[3][0];
            FIELD(arg0, f32, 0x50C) = (f32)temp_v0->local[3][1];
            FIELD(arg0, f32, 0x510) = (f32)temp_v0->local[3][2];
            FIELD(temp_s1, FlBone *, 4)->local[3][0] = 0.0f;
            FIELD(temp_s1, FlBone *, 4)->local[3][1] = 0.0f;
            FIELD(temp_s1, FlBone *, 4)->local[3][2] = 0.0f;
        }
        FIELD(arg0, f32, 0x4F0) = (f32)FIELD(arg0, f32, 0x4E4);
        FIELD(arg0, f32, 0x4F4) = (f32)FIELD(arg0, f32, 0x4E8);
        FIELD(arg0, f32, 0x4F8) = (f32)FIELD(arg0, f32, 0x4EC);
    }
    F2_func_00547860(arg0, arg3);
    FIELD(temp_s2, f32, 4) = func_00192740(temp_s0);
    FIELD(temp_s2, s8, 0xC) = func_00192760(temp_s0, (f32 *)((u8 *)temp_s2 + 8));
    if (FIELD(temp_s2, f32, 8) < 0.0f) {
        FIELD(temp_s2, f32, 8) = 0.0f;
    }
    if (((s32)FIELD(temp_s2, f32, 4) % 2) != 0) {
        FIELD(temp_s2, f32, 4) = (f32)(FIELD(temp_s2, f32, 4) - 1.0f);
    }
    if (((s8)FIELD(temp_s2, s8, 0xC) % 2) != 0) {
        FIELD(temp_s2, s8, 0xC) = (s8)(s32)((f32)FIELD(temp_s2, s8, 0xC) - 1.0f);
    }
    return 0;
}

void F2_func_0054B990(u8 *arg0) {
    u8 frame[0x250];
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a2;
    s32 var_v1;
    s64 var_s0;
    s8 *temp_s1;
    s8 *temp_s1_2;
    u8 *var_a0;
    u8 *var_a1;

    switch (FIELD(arg0, s32, 0x80)) {
    case 1:
        F2_func_0054BDB0(F2_D_00565B60, (s32)F2_D_00565540, 9, -1);
        break;
    case 2:
        F2_func_0054BDB0(F2_D_00565B60, (s32)F2_D_00565540, 9, -1);
        var_a0 = (frame + 0x240);
        var_a1 = F2_D_00565C32;
        var_v1 = 7;
        do {
            var_v1 -= 1;
            FIELD(var_a0, s16, 0) = (s16)FIELD(var_a1, s16, 0);
            var_a1 += 2;
            var_a0 += 2;
        } while (var_v1 > 0);
        if (FIELD(arg0, s32, 0x14) != 0) {
            FIELD(frame, s16, 0x246) += 0x80;
        }
        F2_func_0054BDB0((frame + 0x240), (s32)F2_D_00565540, 1, -1);
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4380(0x80808080);
        func_001B4300(0x14);
        temp_v0 = F2_func_001B6150((char *)FIELD(F2_D_00568498, s8 *, 0)) * 0x14;
        temp_v0_2 = 0x280 - ((temp_v0 < 0) ? (s32)(temp_v0 + 1) >> 1 : temp_v0 >> 1);
        func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), 0xE6);
        func_001B43C0((u8 *) FIELD(F2_D_00568498, s8 *, 0));
        func_001B4320(0xEE, 0xFA);
        func_001B43C0(FIELD(F2_D_0056848C, u8 *, 0));
        func_001B4320(0x16E, 0xFA);
        func_001B43C0(FIELD(F2_D_0056848C, u8 *, 4));
        func_001B4300(0x10);
        temp_s1 = (s8 *)((u8 *)(u8 *)arg0 + 0xB0);
        if (F2_func_001B6150((char *)temp_s1) != 0) {
            var_s0 = 0xA8;
            func_001B4380(0x80008000);
            func_001B4320(0x6E, 0xA8);
            func_001B43C0((u8 *) temp_s1);
        }
        if (FIELD(arg0, s32, 0x10) != 1) {
            temp_s1_2 = (s8 *)((u8 *)(u8 *)arg0 + 0x1B0);
            if (F2_func_001B6150((char *)temp_s1_2) != 0) {
                func_001B4380(0x80008000);
                func_001B4320(0x6E, (s32)(s16)(((s16)(var_s0 + 0x10))));
                func_001B43C0((u8 *) temp_s1_2);
            }
        }
        func_001B4300(0x14);
        func_001B4320(0x1E0, 0xA8);
        func_001B43C0((u8 *) F2_D_005684B4);
        var_a2 = FIELD(arg0, s32, 0x2B0);
        if (var_a2 <= 0) {
            var_a2 = 0;
        }
        sprintf((char *)(frame + 0x140), (const char *)F2_D_0056BF60, var_a2);
        func_001B6310((frame + 0x140), (frame + 0x40));
        func_001B4320(0x140, 0xA8);
        func_001B43C0((frame + 0x40));
        break;
    }
    func_001B4380(0x80808080);
    if (FIELD(arg0, s32, 0x84) != 0) {
        F2_func_0054BDB0(F2_D_00565BDE, (s32)F2_D_00565540, 6, -1);
        func_001B4320(0x148, 0x114);
        func_001B43C0((u8 *) F2_D_00568484);
    }
}

void F2_func_00552340(u8 *arg0) {
    f32 var_f0;
    s16 temp_a1_2;
    s32 *var_a3;
    s32 *var_t4;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a4;
    s32 temp_a6;
    s32 temp_a7;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a6;
    s32 var_t5;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u8 *temp_a0;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_v0;
    u8 *temp_v1;

    u8 *temp_v1_2;

    FIELD(arg0, s32, 0x8B8C) = -1;
    var_a0 = 0;
    do {
        temp_v1 = (u8 *)(u8 *)arg0 + (var_a0 * 4);
        var_a0 += 1;
        FIELD(temp_v1, s32, 0xAC5C) = 0;
    } while (var_a0 < 0x10);
    var_a2 = 1;
    var_v1 = 1 * 0x10;
    do {
        temp_a6 = ((var_a2 - 1) * 0x14) + 0xA0;
        var_a3 = (s32 *)((u8 *)(u8 *)arg0 + ((var_v1 - var_a2) * 0x10) + 0x8B8C);
        var_a0_2 = temp_a6;
        if (temp_a6 < (temp_a6 + 0x14)) {
            temp_v0 = (u8 *)(u8 *)arg0 + (var_a2 * 4);
            do {
                if (F2_func_005517C0(var_a0_2) != 0) {
                    *var_a3 = var_a0_2;
                    var_a3 = (s32 *)((u8 *)var_a3 + 4);
                    FIELD(temp_v0, s32, 0xAC5C) += 1;
                }
                var_a0_2 += 1;
            } while (var_a0_2 < (temp_a6 + 0x14));
        }
        var_a2 += 1;
        var_v1 = var_a2 * 0x10;
    } while (var_a2 < 0xC);
    var_a2_2 = 1;
    do {
        var_a6 = 0;
        temp_a4 = F2_D_0056B870[var_a2_2];
        temp_v1_2 = (u8 *)(u8 *)arg0 + (var_a2_2 * 4);
        var_t4 = (s32 *)((u8 *)(u8 *)arg0 + (var_a2_2 * 0xF0) + 0x8B8C + (FIELD(temp_v1_2, s32, 0xAC5C) * 4));
        var_v1_2 = 0 * 4;
loop_12:
        temp_a7 = (var_v1_2 + var_a6) * 4;
        var_a0_3 = temp_a7;
        if (temp_a7 < (temp_a7 + 0x14)) {
            do {
                var_t5 = temp_a4;
                if (F2_func_005517C0(var_a0_3) != 0) {
loop_18:
                    temp_a1 = FIELD(var_t5, s32, 0);
                    if (temp_a1 != -1) {
                        if (temp_a1 == var_a0_3) {
                            *var_t4 = var_a0_3;
                            var_t4 = (s32 *)((u8 *)var_t4 + 4);
                            FIELD(temp_v1_2, s32, 0xAC5C) += 1;
                        } else {
                            var_t5 += 4;
                            goto loop_18;
                        }
                    }
                }
                var_a0_3 += 1;
            } while (var_a0_3 < (temp_a7 + 0x14));
        }
        var_a6 += 1;
        var_v1_2 = var_a6 * 4;
        if (var_a6 < 8) {
            goto loop_12;
        }
        var_a2_2 += 1;
    } while (var_a2_2 < 6);
    var_v1_3 = 1;
    var_a0_4 = 1 * 4;
    do {
        temp_a0 = (u8 *)(u8 *)arg0 + var_a0_4;
        temp_a0_2 = FIELD(temp_a0, s32, 0xAC5C);
        if (temp_a0_2 < 0xD) {
            var_f0 = 0.0f;
        } else {
            var_f0 = 12.0f / (f32)temp_a0_2;
        }
        if ((temp_a0_2 - 0xC) <= 0) {
            temp_a0_3 = (u8 *)(u8 *)arg0 + (var_v1_3 * 2);
            FIELD(temp_a0_3, s16, 0x852E) = 0;
            FIELD(temp_a0_3, s16, 0x84E8) = 0;
        } else {
            temp_a0_4 = (u8 *)(u8 *)arg0 + (var_v1_3 * 2);
            FIELD(temp_a0_4, s16, 0x84E8) = (s16)(s32)(200.0f * var_f0);
            FIELD(temp_a0_4, s16, 0x852E) = (s16)((s32)(0xC8 - FIELD(temp_a0_4, s16, 0x84E8)) / (s64)(s16)(FIELD(temp_a0, s32, 0xAC5C) - 0xC));
            temp_a1_2 = FIELD(temp_a0_4, s16, 0x84E8);
            FIELD(temp_a0_4, s16, 0x84E8) = (s16)(temp_a1_2 + (s16)(0xC8 - (temp_a1_2 + (FIELD(temp_a0_4, s16, 0x852E) * (FIELD(temp_a0, s32, 0xAC5C) - 0xC)))));
        }
        var_v1_3 += 1;
        var_a0_4 = var_v1_3 * 4;
    } while (var_v1_3 < 6);
}

void F2_func_0055D0C0(void) {
    u8 frame[0xA0];
    s32 temp_s6;
    s32 temp_v0;
    s32 var_s5;
    s32 var_v0;
    s32 temp_s1;
    s32 temp_s4;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a2_2;
    s32 var_s1;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_v0_2;
    s32 var_v1;
    s8 **temp_s0;
    u8 *var_a1;
    u8 *var_a2;
    u8 *var_s2;
    u8 *var_s2_2;
    u8 *temp_v0_2;

    temp_s0 = (s8 **)F2_func_001C1C20();
    var_s2 = F2_D_0056A8E0;
    var_s1 = 0;
    D_00306590.brightness = FIELD(D_0023BE40, u8, 0x19);
    do {
        if (FIELD(var_s2, s8, 2) == 0) {
            func_0054BFF0(var_s2, 1, -1);
        } else if (var_s1 == 5) {
            func_0054BFF0(var_s2, 1, D_0023A44C);
        } else {
            func_0054BFF0(var_s2, 1, D_0023A448);
        }
        var_s1 += 1;
        var_s2 += 0xC;
    } while (var_s1 < 0x11);
    var_a1 = (frame + 0x90);
    var_a0 = 3;
    var_a2 = var_s2;
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_a2, s16, 2);
        FIELD(var_a1, s16, 0) = (s16) FIELD(var_a2, s16, 0);
        var_a2 += 4;
        FIELD(var_a1, s16, 2) = temp_v0;
        var_a1 += 4;
    } while (var_a0 > 0);
    temp_s1 = FIELD(D_0023BE40, u8, 0x19) - 0x80;
    var_s2_2 = var_s2 + 0xC;
    if (temp_s1 != 0) {
        temp_v1 = -temp_s1;
        if (temp_s1 > 0) {
            var_v0 = FIELD(frame, s16, 0x94) + ((s16)((s64) (s32) (F2_D_00249220 * (f32) temp_s1)));
        } else {
            var_v0_2 = temp_v1 >> 1;
            if (temp_v1 < 0) {
                var_v0_2 = (s32) (temp_v1 + 1) >> 1;
            }
            var_v0 = FIELD(frame, s16, 0x94) - ((s16)((s64) (s32) (F2_D_00249220 * (f32) var_v0_2)));
        }
        FIELD(frame, s16, 0x94) = var_v0;
    }
    func_0054BFF0((frame + 0x90), 1, -1);
    var_s3 = 0;
    do {
        func_0054BFF0(var_s2_2, 1, -1);
        var_s3 += 1;
        var_s2_2 += 0xC;
    } while (var_s3 < 2);
    func_0054C240();
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080U);
    var_s2_3 = 0;
    do {
        temp_s4 = (var_s2_3 != 0) ? 0x14 : 0x18;
        temp_v0_2 = F2_D_0056A9D0 + (var_s2_3 * 4);
        temp_s6 = FIELD(temp_v0_2, s16, 2);
        var_s5 = FIELD(temp_v0_2, s16, 0);
        if (var_s2_3 == 0) {
            temp_v0_3 = F2_func_001B6150((char *)temp_s0[var_s2_3]);
            var_v1 = temp_s4 >> 1;
            if (temp_s4 < 0) {
                var_v1 = (s32) (temp_s4 + 1) >> 1;
            }
            temp_v0_4 = 0x280 - (temp_v0_3 * var_v1);
            var_s5 = (s16) (temp_v0_4 >> 1);
            if (temp_v0_4 < 0) {
                var_s5 = (s16) ((s32) (temp_v0_4 + 1) >> 1);
            }
        }
        func_001B4300(temp_s4);
        func_001B4320((s32) var_s5, (s32) temp_s6);
        func_001B43C0((u8 *) temp_s0[var_s2_3]);
        var_s2_3 += 1;
    } while (var_s2_3 < 7);
    if (temp_s1 == 0) {
        sprintf((char *)(frame + 0x80), (const char *)F2_D_0056C5B8, temp_s1);
    } else {
        var_a2_2 = temp_s1 >> 1;
        if (temp_s1 > 0) {
            sprintf((char *)(frame + 0x80), (const char *)F2_D_0056C5C0, temp_s1);
        } else {
            if (temp_s1 < 0) {
                var_a2_2 = (s32) (temp_s1 + 1) >> 1;
            }
            sprintf((char *)(frame + 0x80), (const char *)F2_D_0056C5C8, var_a2_2);
        }
    }
    func_001B4320(0x20C, 0x158);
    func_001B43C0((u8 *) (frame + 0x80));
    func_001BAB90();
}

void F2_func_00562550(u8 *arg0, s32 arg1, s32 arg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_v1;
    s32 var_a1;

    var_a1 = arg1;
    switch (var_a1) {
    case 0:
        var_a1 = F2_func_00561230(arg2);
    default:
block_20:
        if ((s32) var_a1 < 0xE) {
            var_f1 = 0.0f;
        } else {
            var_f1 = 13.0f / (f32) var_a1;
        }
        if ((var_a1 - 0xD) <= 0) {
            FIELD(arg0, f32, 0x178) = 200.0f;
            FIELD(arg0, f32, 0x17C) = 0.0f;
        } else {
            temp_f1 = 200.0f * var_f1;
            FIELD(arg0, f32, 0x178) = temp_f1;
            FIELD(arg0, f32, 0x17C) = (f32) ((200.0f - temp_f1) / ((f32) (var_a1 - 1) - 12.0f));
        }
        var_v1 = (s16)var_a1;
block_27:
        FIELD(arg0, s32, 0x160) = (s32) var_v1;
        return;
    case 1:
        var_a1 = F2_func_005620F0(arg2);
        goto block_20;
    case 2:
        temp_a1 = FIELD(D_0023BE40, s32, 0x1DC);
        if (temp_a1 < 5) {
            var_f1_2 = 0.0f;
        } else {
            var_f1_2 = 5.0f / (f32) temp_a1;
        }
        if ((temp_a1 - 5) <= 0) {
            FIELD(arg0, f32, 0x178) = 200.0f;
            FIELD(arg0, f32, 0x17C) = 0.0f;
        } else {
            temp_f1_2 = 200.0f * var_f1_2;
            FIELD(arg0, f32, 0x178) = temp_f1_2;
            FIELD(arg0, f32, 0x17C) = (f32) ((200.0f - temp_f1_2) / ((f32) (temp_a1 - 1) - 4.0f));
        }
        return;
    case 3:
        var_a1 = F2_func_00561850(FIELD(arg0, s32, 0x1A8), FIELD(arg0, s32, 0x1AC), arg2);
        goto block_20;
    case 4:
        FIELD(arg0, s32, 0x610) = 0;
        FIELD(arg0, s32, 0x614) = 0;
        var_a1 = F2_func_00561C30(FIELD(arg0, s32, 0x1A8), arg2);
        goto block_20;
    case 5:
        FIELD(arg0, s32, 0x1F0) = 0;
        FIELD(arg0, s32, 0x1F4) = 0;
        temp_v0 = F2_func_00561E20(FIELD(arg0, s32, 0x1A8));
        if (temp_v0 < 9) {
            var_f1_3 = 0.0f;
        } else {
            var_f1_3 = 8.0f / (f32) temp_v0;
        }
        if ((temp_v0 - 8) <= 0) {
            FIELD(arg0, f32, 0x178) = 120.0f;
            FIELD(arg0, f32, 0x17C) = 0.0f;
        } else {
            temp_f1_3 = 120.0f * var_f1_3;
            FIELD(arg0, f32, 0x178) = temp_f1_3;
            FIELD(arg0, f32, 0x17C) = (f32) ((120.0f - temp_f1_3) / ((f32) (temp_v0 - 1) - 7.0f));
        }
        var_v1 = (s16)temp_v0;
        goto block_27;
    }
}

s32 F2_func_00561230(s32 arg0) {
    u8 frame[0xA0];
    f32 var_f12;
    s32 temp_s7;
    s32 var_s3;
    s32 var_s7;
    s8 **temp_s2;
    u32 var_a2;
    u32 var_a6;

    temp_s2 = (s8 **)F2_func_001C1DE0();
    memset(F2_D_0056CA90, 0, 0x40000U);
    strcpy((char *)F2_D_0056CA90, (const char *)FIELD(temp_s2, s8 *, 0));
    strcpy((char *)F2_D_0056CB90, (const char *)FIELD(temp_s2, s8 *, 4));
    temp_s7 = arg0 * 0x964;
    var_a6 = FIELD((F2_D_00311E10 + temp_s7), u32, 0);
    if (var_a6 >= 0x405F7E00U) {
        var_a6 = 0x405F7DFF;
    }
    sprintf((char *)F2_D_0056CC90, (const char *)F2_D_0056C730, (s32) var_a6 / 108000, FIELD(temp_s2, s32, 0x20), (s32) (var_a6 - (s32)var_a6 / 108000 * 108000) / 1800, FIELD(temp_s2, s32, 0x24));
    strcpy((char *)F2_D_0056CE90, (const char *)FIELD(temp_s2, s8 *, 8));
    var_a2 = FIELD(D_00301D60, u32, 0);
    if (var_a2 >= 0x3B9ACA00U) {
        var_a2 = 0x3B9AC9FF;
    }
    sprintf((char *)F2_D_0056CF90, (const char *)F2_D_0056C740, var_a2, FIELD(temp_s2, s32, 0x28));
    strcpy((char *)F2_D_0056D190, (const char *)FIELD(temp_s2, s8 *, 0xC));
    F2_func_00350920(arg0 & 0xFF, (frame + 0x90));
    if (D_00306590.unk3D == 0) {
        sprintf((char *)F2_D_0056D290, (const char *)F2_D_0056C750, FIELD(frame, u8, 0x90), FIELD(frame, u8, 0x91), FIELD(frame, u8, 0x92));
        sprintf((char *)F2_D_0056D390, (const char *)F2_D_0056C790, FIELD(frame, u8, 0x93), FIELD(frame, u8, 0x94), FIELD(frame, u8, 0x95));
        sprintf((char *)(F2_D_0056CA90 + (0xA << 8)), (const char *)F2_D_0056C7D0, FIELD(frame, u8, 0x96), FIELD(frame, u8, 0x97), FIELD(temp_s2, s32, 0x44), FIELD(frame, u8, 0x98));
    } else {
        sprintf((char *)F2_D_0056D290, (const char *)F2_D_0056C800, FIELD(frame, u8, 0x90), FIELD(frame, u8, 0x91), FIELD(frame, u8, 0x92));
        sprintf((char *)F2_D_0056D390, (const char *)F2_D_0056C840, FIELD(frame, u8, 0x93), FIELD(frame, u8, 0x94), FIELD(frame, u8, 0x95));
        sprintf((char *)(F2_D_0056CA90 + (0xA << 8)), (const char *)F2_D_0056C880, FIELD(frame, u8, 0x96), FIELD(frame, u8, 0x97), FIELD(temp_s2, s32, 0x44), FIELD(frame, u8, 0x98));
    }
    strcpy((char *)(F2_D_0056CA90 + (0xC << 8)), (const char *)FIELD(temp_s2, s8 *, 0x10));
    var_f12 = (f32) FIELD((F2_D_00311E14 + temp_s7), s32, 0) / (f32) 0x186A0;
    if (!(var_f12 <= F2_D_0024921C)) {
        var_f12 = F2_D_0024921C;
    }
    sprintf((char *)(F2_D_0056CA90 + (0xD << 8)), (const char *)F2_D_0056C8B0, (double)var_f12, FIELD(temp_s2, s32, 0x2C));
    strcpy((char *)(F2_D_0056CA90 + (0xF << 8)), (const char *)FIELD(temp_s2, s8 *, 0x14));
    if (D_00306590.unk3D == 0) {
        var_s7 = arg0 * 4;
        sprintf((char *)(F2_D_0056CA90 + (0x10 << 8)), (const char *)F2_D_0056C8B8, FIELD((var_s7 + D_0023BE40), s32, 0x198));
    } else {
        var_s7 = arg0 * 4;
        sprintf((char *)(F2_D_0056CA90 + (0x10 << 8)), (const char *)F2_D_0056C8C0, FIELD((var_s7 + D_0023BE40), s32, 0x198));
    }
    strcpy((char *)(F2_D_0056CA90 + (0x12 << 8)), (const char *)FIELD(temp_s2, s8 *, 0x18));
    func_0034D120(arg0 & 0xFF, (frame + 0x90));
    if (D_00306590.unk3D == 0) {
        sprintf((char *)(F2_D_0056CA90 + (0x13 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s2, s32, 0x30), FIELD(frame, u8, 0x90));
        sprintf((char *)(F2_D_0056CA90 + (0x14 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s2, s32, 0x34), FIELD(frame, u8, 0x91));
        sprintf((char *)(F2_D_0056CA90 + (0x15 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s2, s32, 0x38), FIELD(frame, u8, 0x92));
        sprintf((char *)(F2_D_0056CA90 + (0x16 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s2, s32, 0x3C), FIELD(frame, u8, 0x93));
        var_s3 = 0x17;
        sprintf((char *)(F2_D_0056CA90 + (0x17 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s2, s32, 0x40), FIELD(frame, u8, 0x94));
    } else {
        sprintf((char *)(F2_D_0056CA90 + (0x13 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s2, s32, 0x30), FIELD(frame, u8, 0x90));
        sprintf((char *)(F2_D_0056CA90 + (0x14 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s2, s32, 0x34), FIELD(frame, u8, 0x91));
        sprintf((char *)(F2_D_0056CA90 + (0x15 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s2, s32, 0x38), FIELD(frame, u8, 0x92));
        sprintf((char *)(F2_D_0056CA90 + (0x16 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s2, s32, 0x3C), FIELD(frame, u8, 0x93));
        var_s3 = 0x17;
        sprintf((char *)(F2_D_0056CA90 + (0x17 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s2, s32, 0x40), FIELD(frame, u8, 0x94));
    }
    strcpy((char *)(F2_D_0056CA90 + ((var_s3 + 2) << 8)), (const char *)FIELD(temp_s2, s8 *, 0x1C));
    if (D_00306590.unk3D == 0) {
        sprintf((char *)(F2_D_0056CA90 + ((var_s3 + 3) << 8)), (const char *)F2_D_0056C8B8, FIELD((var_s7 + D_0023BE40), s32, 0x1A0));
    } else {
        sprintf((char *)(F2_D_0056CA90 + ((var_s3 + 3) << 8)), (const char *)F2_D_0056C8C0, FIELD((var_s7 + D_0023BE40), s32, 0x1A0));
    }
    return var_s3 + 5;
}

void F2_func_0055F650(void) {
    s32 temp_a1;

    s32 temp_a1_2;

    func_001AD470();
    func_001A83F0();
    func_0018D0E0();
    sceGsSyncPath(0, 0);
    func_001BF860();
    func_001A0E90();
    func_001BBAD0();
    DIntr();
    func_00114F10(D_00281AF0.channel);
    temp_a1 = F2_D_0028FCB8;
    RemoveDmacHandler(D_00281AF0.channel, temp_a1);
    DisableIntc(0);
    temp_a1_2 = D_0023BA70;
    RemoveIntcHandler(0, temp_a1_2);
    EIntr();
    func_001A8430();
    sceGsSyncVCallback(0);
    sceCdInit(5);
    func_001168E0();
    func_0011DA00((s32)F2_D_0056C6F0, 2, (s32)F2_D_002496D0);
}

/* log2, rounded up */
static s32 tex_log2(s32 n) {
    s32 odd = 0;
    s32 k = 0;

    for (; n >= 2; n /= 2, k++) {
        if (odd == 0) {
            odd = n & 1;
        }
    }
    return (odd != 0) ? k + 1 : k;
}

/* The collection's pictures: the packet that draws the one shown (place, size and zoom from the work), in the given colour. */
void F2_func_00546870(u8 *arg0, s32 arg1) {
    u8 *wk = F2_D_0024B074;
    u64 *p = (u64 *)arg0;
    f32 wide = (f32)F2_D_0028FF7C / 640.0f;
    s32 left = ((0x1000 - F2_D_0028FF7C) / 2) << 4;
    s32 top = ((0x1000 - F2_D_0028FF80) / 2) << 4;
    u32 w = FIELD(wk + FIELD(wk, s32, 0x54) * 2, u16, 0x68);
    u32 h = FIELD(wk + FIELD(wk, s32, 0x54) * 2, u16, 0x78);
    f32 zoom = FIELD(wk, f32, 0x94);
    s32 y = (u32)FIELD(wk, f32, 0x8C) << 4;
    u32 high = (u32)(F2_D_00249148 * ((f32)h * zoom)) << 4;
    s32 x = (s32)((f32)(s32)((u32)FIELD(wk, f32, 0x88) << 4) * wide);
    u32 broad = (u32)((f32)((u32)((f32)w * zoom) << 4) * wide);

    if (F2_D_0028FF74 == 0) {
        y >>= 1;
        high >>= 1;
    }
    x += left;
    y += top;
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    p[2] = 3 | ((u64)0x10000000 << 32);
    p[3] = 0xE;
    p[4] = 0;
    p[5] = 0x3F;
    p[6] = FIELD(wk, u32, 0x221C) | ((u64)(w >> 6) << 14) | 0x1300000 | ((u64)tex_log2(w) << 26) | ((u64)tex_log2(h) << 30)
         | ((u64)4 << 32) | ((u64)FIELD(wk, u32, 0x2220) << 37) | ((u64)0x20000000 << 32);
    p[7] = 6;
    p[8] = 0x60;
    p[9] = 0x14;
    p[10] = 0x8001 | ((u64)0x64000000 << 32);
    p[11] = 0x535310;
    p[12] = 0x156;
    p[13] = (u32)arg1;
    p[14] = 0;
    p[15] = (s64)x | ((s64)y << 16) | ((u64)0xFFFFFFF0 << 32);
    p[16] = (w * 16 - 8) | ((u64)(h * 16 - 8) << 16);
    p[17] = (s64)(s32)(x + broad) | ((s64)(s32)(y + high) << 16) | ((u64)0xFFFFFFF0 << 32);
    ((u32 *)p)[36] = 0xF0000000;
    ((u32 *)p)[37] = 0;
    ((u32 *)p)[38] = 0;
    ((u32 *)p)[39] = 0;
}

/* A model's blend from one motion to the next: its share goes up; the way of the root (bone 0) is mixed by hand. What is left of its time. */
u8 F2_func_00547860(u8 *arg0, s32 bone) {
    u8 *m = arg0 + 0x1E4 + ((bone & 0xFFFF) << 5);
    u8 *t = FIELD(arg0, u8 *, 0x34);
    f32 f;
    s32 i;

    if (!(FIELD(m, s8, 0xD) & 8)) {
        return 0;
    }
    if (FIELD(m, u16, 0x18) == 0) {
        return 0;
    }
    FIELD(m, f32, 0x14) += FIELD(m, f32, 0x10);
    f = func_001A42E0(FIELD(m, f32, 0x14), 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    if (*FIELD(t, s32 *, 4) != 0) {
        func_00192060(*FIELD(t, FlBone **, 0), *FIELD(t, FlBone **, 4), bone, f, (f32)(1.0 - f));
    }
    if (!(FIELD(m, s8, 0xD) & 2) && (bone & 0xFFFF) == 0) {
        for (i = 0; i < 3; i++) {
            f32 *v = (f32 *)(arg0 + 0x4E4) + i;

            v[0] = v[FIELD(m, s8, 0xD) & 0x10 ? 3 : 0] * FIELD(m, f32, 0x14) + v[6] * (1.0f - FIELD(m, f32, 0x14));
        }
    }
    if (--FIELD(m, u16, 0x18) == 0) {
        FIELD(m, s8, 0xD) &= ~8;
        FIELD(m, s8, 0xD) &= ~0x10;
        FIELD(m, s8, 0xD) &= ~2;
    }
    return FIELD(m, u16, 0x18);
}

void F2_func_00549180(u8 *arg0) {
    Mat44 m;
    f32 ahead[4];
    f32 v[4];

    f32 *temp_s0;

    temp_s0 = (f32 *)((u8 *)(u8 *)arg0 + 0x50);
    func_0018F7C0(temp_s0);
    func_0018F7C0((f32 *)&m);
    func_00340310(0, FIELD(arg0, s16, 0x92), 0, (f32 *)&m);
    ahead[2] = 1.0f;
    ahead[0] = 0.0f;
    ahead[1] = 0.0f;
    func_001913A0((f32 *)((u8 *)(u8 *)arg0 + 0xA8), ahead, (f32 *)&m);
    func_00340210((s32)FIELD(arg0, s16, 0x90), (s32)FIELD(arg0, s16, 0x92), (s32)FIELD(arg0, s16, 0x94), (Mat44 *) temp_s0);
    func_001913A0(v, (const f32 *)((u8 *)(u8 *)arg0 + 0xD8), temp_s0);
    FIELD(arg0, f32, 0x38) += (v[0] + FIELD(arg0, f32, 0xE4));
    FIELD(arg0, f32, 0x3C) += (v[1] + FIELD(arg0, f32, 0xE8));
    FIELD(arg0, f32, 0x40) += (v[2] + FIELD(arg0, f32, 0xEC));
    FIELD(arg0, s32, 0xE0) = 0;
    FIELD(arg0, s32, 0xDC) = 0;
    FIELD(arg0, s32, 0xD8) = 0;
    FIELD(arg0, f32, 0xEC) = 0.0f;
    FIELD(arg0, f32, 0xE8) = 0.0f;
    FIELD(arg0, f32, 0xE4) = 0.0f;
    FIELD(temp_s0, f32, 0x30) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(temp_s0, f32, 0x34) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(temp_s0, f32, 0x38) = (f32)FIELD(arg0, f32, 0x40);
}

/* A bar's knob: from x on, w wide, h of all shown. */
void F2_func_0054AE10(s32 arg0, s32 x, s32 y, s16 rows, s32 shown, s32 at, s16 h) {
    s16 pic[7];
    s32 i;
    s32 n;

    for (i = 0; i < 7; i++) {
        pic[i] = F2_D_00565E62[i];
    }
    n = rows - (s16)shown;
    pic[3] = x;
    if (n <= 0) {
        n = 1;
    }
    pic[4] = (s32)((f32)at * ((f32)(h - n * 8) / (f32)shown));
    pic[4] += y;
    for (i = 0; i < n; i++) {
        F2_func_0054BDB0((u8 *)pic, (s32)F2_D_00565540, 1, -1);
        pic[4] += 8;
    }
}



#endif

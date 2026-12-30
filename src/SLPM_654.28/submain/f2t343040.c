#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "cri.h"
#include "enemy.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "npc.h"

extern s16 D_0048BF18[8];
extern s32 F2_D_0035DA40[];
extern u16 D_0023BBA0;
extern u16 D_002FAD66;
extern u16 D_002FAD68;
extern u16 D_002FAF80;
extern u16 D_002FBCA8;
extern u16 D_0048AEAA[];
extern u16 D_0048B5B0[];
extern u16 D_0048BDE0[];
extern u16 D_0048BE02[];
extern u16 F2_D_0030C2B4;
extern u16 F2_D_0038AE28;
extern u16 F2_D_00490210[][6];
extern u16 F2_D_00491190[][8];
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];
extern u32 D_0048ADD0[];
extern u32 F2_D_00490F24[];
extern u8 *D_0023BC70;
extern u8 D_0023BB28;
extern u8 D_002F88B6[];
extern u8 D_002FAD60[0x7000];
extern u8 D_002FAD64;
extern u8 D_002FAD65;
extern u8 D_002FAD6A;
extern u8 D_002FAD6B;
extern u8 D_002FAD6C[];
extern u8 D_002FAE2C[];
extern u8 D_002FAEEC[];
extern u8 D_002FAF2C[];
extern u8 D_002FAF6C[];
extern u8 D_002FAF7C;
extern u8 D_002FAF7D;
extern u8 D_002FAF7E;
extern u8 D_002FAF85[];
extern u8 D_002FB005[];
extern u8 D_002FBCAA[];
extern u8 D_002FBCCA[];
extern u8 D_002FC3DC[];
extern u8 D_002FC4C4[];
extern u8 D_002FD060[];
extern u8 D_002FE860[];
extern u8 D_002FF160[];
extern u8 D_00301160[];
extern u8 D_00301260[];
extern u8 D_003012A8[];
extern u8 D_003209B0[];
extern u8 D_0035D3F0[0x40];
extern u8 D_0035D430[];
extern u8 D_00389650[];
extern u8 D_00389696[];
extern u8 D_00395720[][0x3C];
extern u8 D_0048AE10[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u8 D_0048AF30[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BF00[];
extern u8 D_0048BF28[];
extern u8 D_0048BF38[];
extern u8 F2_D_0030A854[];
extern u8 F2_D_0030AE54[];
extern u8 F2_D_0030B254[];
extern u8 F2_D_0030B554[];
extern u8 F2_D_0030B7A8[];
extern u8 F2_D_0030C2A8[];
extern u8 F2_D_0030C2AC[];
extern u8 F2_D_0030C638[];
extern u8 F2_D_00311B10[];
extern u8 F2_D_00353200[];
extern u8 F2_D_0035DAE0[];
extern u8 F2_D_0035F8C8[];
extern u8 F2_D_0035F8E0[];
extern u8 F2_D_0049010C[];
extern u8 F2_D_00491188[];
f32 func_001917C0(const f32 *a, const f32 *b);
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4);
s32 func_001AA5C0(const char *name);
s32 func_001ACDD0(s32 n, const char *name);
s32 func_001AD190(s32 n);
s32 func_001B6980(s32 a);
s32 func_008264C0(s32 a, s32 b);
s8 func_00583D60(s16 id);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_003512D0(s32 arg0);
void F2_func_006BACD0(u8 *arg0);
void F2_func_007E97D0(u8 *arg0, u8 arg1, u32 arg5, s32 a3, s32 a4, s32 a5);
void func_00191750(f32 *v);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
void func_001AE8E0(s32 i);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001B3920(void);
void func_00340040(void);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 s, f32 *out, f32 *v);
void func_00341AF0(void);
void func_00341B20(void);
void func_003498B0(s16 w, s16 h);
void func_00349E20(void);
void func_0034A970(void);
void func_0034E1C0(void);
void func_0034EBC0(void);
void func_0034F050(void);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00650000(void *buf, s8 load);
void func_006AB010(void *s);
void func_00826420(s32 a, s32 b, s32 c);

s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4) {
    u8 frame[0xA0];
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;

    f32 temp_f3;

    FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_00353200, s64, 0);
    FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_00353200, f32, 8);
    if ((FIELD(arg2, f32, 0) == 0.0f) && (FIELD(arg2, f32, 4) == 0.0f) && (FIELD(arg2, f32, 8) == 0.0f)) {
        return 0;
    }
    if ((FIELD(arg4, f32, 0) == 0.0f) && (FIELD(arg4, f32, 4) == 0.0f) && (FIELD(arg4, f32, 8) == 0.0f)) {
        return 0;
    }
    FIELD((frame + 0x90), f32, 0) = FIELD(arg2, f32, 0);
    FIELD((frame + 0x90), f32, 4) = (f32)FIELD(arg2, f32, 4);
    FIELD((frame + 0x90), f32, 8) = (f32)FIELD(arg2, f32, 8);
    FIELD((frame + 0x80), f32, 0) = FIELD(arg4, f32, 0);
    FIELD((frame + 0x80), f32, 4) = (f32)FIELD(arg4, f32, 4);
    FIELD((frame + 0x80), f32, 8) = (f32)FIELD(arg4, f32, 8);
    func_00191750((f32 *)(frame + 0x90));
    func_00191750((f32 *)(frame + 0x80));
    temp_f0 = func_001917C0((const f32 *)(frame + 0x90), (const f32 *)(frame + 0x80));
    if (temp_f0 != 1.0f) {
        if (temp_f0 == -1.0f) {
            return 0;
        }
        func_00191820((f32 *)(frame + 0x70), (const f32 *)(frame + 0x60), (const f32 *)(frame + 0x80));
        temp_f20 = func_001917C0(arg1, (const f32 *)(frame + 0x70));
        temp_f21 = func_001917C0(arg3, (const f32 *)(frame + 0x70));
        temp_f3 = (temp_f21 - temp_f20) / func_001917C0(arg2, (const f32 *)(frame + 0x70));
        FIELD(arg0, f32, 0) = (f32)(FIELD(arg1, f32, 0) + (temp_f3 * FIELD(arg2, f32, 0)));
        FIELD(arg0, f32, 4) = (f32)(FIELD(arg1, f32, 4) + (temp_f3 * FIELD(arg2, f32, 4)));
        FIELD(arg0, s32, 8) = 0;
        return 1;
    }
    return 0;
}


void func_0034F050(void) {
    DrawObjFull *var_s1;
    s32 var_a0;
    s32 var_a5;
    s32 var_a5_2;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0;
    s32 var_v1_2;
    s8 temp_a1;
    s8 temp_a2;
    u8 *temp_s3;
    u8 *var_s0;
    u8 *var_v1;
    u8 *temp_a0;
    u8 *temp_a6;

    u8 *var_a1;

    memcpy(D_00389650, D_002FC3DC, 0x5C);
    var_s1 = D_00476DD0;
    var_s0 = D_002FC4C4;
    var_s2 = 0;
    do {
        var_s1->unk38[0] = FIELD(var_s0, f32, 0);
        var_s1->unk38[1] = FIELD(var_s0, f32, 4);
        var_s1->unk38[2] = FIELD(var_s0, f32, 8);
        var_s1->unk90 = FIELD(var_s0, s16, 0xC);
        var_s1->unk92 = FIELD(var_s0, s16, 0xE);
        var_s1->unk94 = FIELD(var_s0, s16, 0x10);
        var_s1->unk96 = FIELD(var_s0, s16, 0x12);
        var_s1->unk1E2 = FIELD(var_s0, u16, 0x14);
        var_s1->unk544 = FIELD(var_s0, s16, 0x16);
        var_s1->unkB9B = FIELD(var_s0, u8, 0x19);
        var_s1->unkBAC = FIELD(var_s0, s32, 0x28);
        var_s1->unkBB0 = FIELD(var_s0, f32, 0x2C);
        var_s1->unkBB6 = FIELD(var_s0, u16, 0x30);
        var_s1->unkBB8 = FIELD(var_s0, u16, 0x32);
        FIELD(var_s1, u16, 0xBCE) = (u16)FIELD(var_s0, u16, 0x34);
        var_s1->unkC5A = FIELD(var_s0, u16, 0x36);
        var_s1->unkC7C = FIELD(var_s0, u8, 0x3A);
        var_s1->unkCA8 = func_005C1240(var_s1);
        memcpy(var_s1->unkC84, var_s0 + 0x3C, 4);
        memcpy(var_s1->unkC88, var_s0 + 0x40, 0x20);
        FIELD(var_s1, u16, 0xD18) = (u16)FIELD(var_s0, u16, 0x60);
        FIELD(var_s1, u16, 0xD1A) = (u16)FIELD(var_s0, u16, 0x62);
        memcpy(&var_s1->unkD10[8], var_s0 + 0x64, 0x10);
        var_s1->unkD28 = FIELD(var_s0, s32, 0x74);
        var_s1->unkD2C = FIELD(var_s0, s32, 0x78);
        var_s1->unkD30 = FIELD(var_s0, u16, 0x7C);
        var_s1->unkD32 = FIELD(var_s0, u8, 0x7E);
        var_s1->unkD33[0] = FIELD(var_s0, u8, 0x7F);
        memcpy(&var_s1->unkD33[1], var_s0 + 0x80, 0x20);
        memcpy(&var_s1->unkD33[0x21], var_s0 + 0xA0, 0x20);
        memcpy(&var_s1->unkFB0[0xC], var_s0 + 0xC0, 0x40);
        var_s1->unk100C = FIELD(var_s0, s8, 0x3B);
        var_s1->unk10A8 = (s8)FIELD(var_s0, u8, 0x1D);
        var_s1->mode = (s8)FIELD(var_s0, u8, 0x1E);
        F2_func_007E97D0((u8 *) var_s1, (u8)var_s1->mode, 0, 0, 0, 0);
        var_s2 += 1;
        var_s1->unkFF1 = FIELD(var_s0, u8, 0x1F);
        FIELD(var_s1, s32, 0x10C4) = (s32)FIELD(var_s0, s32, 0x100);
        FIELD(var_s1, s32, 0x10C8) = (s32)FIELD(var_s0, s32, 0x104);
        var_s1->unk1034 = FIELD(var_s0, s32, 0x108);
        var_s0 += 0x10C;
        var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
    } while (var_s2 < 3);
    memcpy(D_0048BF00, D_00301260, 0x18);
    memcpy(D_0048BF18, D_00301260 + 0x18, 0x10);
    memcpy(D_0048BF28, D_00301260 + 0x28, 0x10);
    memcpy(D_0048BF38, D_00301260 + 0x38, 0x20);
    func_00650000(D_002FE860, 1);
    F2_func_006BACD0(D_003012A8);
    var_s0_2 = 0;
    var_v0 = 0 * 4;
    do {
        var_s2_2 = 0;
        temp_s3 = &D_002FAD60[var_v0];
        var_v1 = temp_s3;
loop_4:
        temp_a2 = FIELD(var_v1, s8, 0x1078);
        if (temp_a2 != -1) {
            func_00826420(var_s0_2, var_s2_2, (s32)temp_a2);
        }
        var_s2_2 += 1;
        var_v1 = &temp_s3[var_s2_2];
        if (var_s2_2 < 4) {
            goto loop_4;
        }
        var_s0_2 += 1;
        var_v0 = var_s0_2 * 4;
    } while (var_s0_2 < 0x80);
    var_v1_2 = 0;
    var_a0 = 0 * 2;
    do {
        var_a5 = 0;
        temp_a0 = (u8 *)&D_00470090 + (var_v1_2 << 6);
loop_10:
        if (FIELD(&D_002FAD60[var_a0], u16, 0x1478) & (1 << var_a5)) {
            FIELD(((u8 *)temp_a0 + (var_a5 * 2)), s16, 0x2F00) = 0x1F4;
        }
        var_a5 += 1;
        if (var_a5 < 0x10) {
            goto loop_10;
        }
        var_a5_2 = 0;
        temp_a6 = D_002FAD60 + (var_v1_2 * 0x10);
        var_a1 = temp_a6;
loop_14:
        temp_a1 = FIELD(var_a1, s8, 0x1578);
        if (temp_a1 < 0) {
            FIELD(((u8 *)temp_a0 + (var_a5_2 * 2)), s16, 0x2F20) = 0;
        } else if (temp_a1 == 0) {
            FIELD(((u8 *)temp_a0 + (var_a5_2 * 2)), s16, 0x2F20) = 1;
        } else {
            FIELD(((u8 *)temp_a0 + (var_a5_2 * 2)), s16, 0x2F20) = (s16)(((s16)(temp_a1)) << 8);
        }
        var_a5_2 += 1;
        var_a1 = (u8 *)temp_a6 + var_a5_2;
        if (var_a5_2 < 0x10) {
            goto loop_14;
        }
        var_v1_2 += 1;
        var_a0 = var_v1_2 * 2;
    } while (var_v1_2 < 0x80);
    memcpy(D_0035D430, F2_D_00311B10, 0x40);
    memcpy(F2_D_00311B10 + 0x40, D_0035D3F0, 0x40);
}

#endif

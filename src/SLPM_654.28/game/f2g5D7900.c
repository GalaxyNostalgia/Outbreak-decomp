#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "thanatos.h"
#include "thing.h"

extern DrawObjFull *D_0023BDF4;
extern Vec3 D_006DA988;
extern Vec3 F2_D_0071C638;
extern Vec4f *F2_D_00249CB8[];
extern Vec4f F2_D_0071C660;
extern char *F2_D_0071C3B0[];
extern f32 D_0023AB38;
extern f32 D_006F4DC4[];
extern f32 F2_D_0024928C;
extern f32 F2_D_00249298;
extern s16 F2_D_00249AC8[];
extern s16 F2_D_00249AD0[];
extern s16 F2_D_00249ADC;
extern s32 D_0023BED8;
extern s32 D_0048AD94;
extern s32 D_006DA8C0[];
extern s32 D_006DACB0[];
extern s32 F2_D_00249AF8;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_0071CC80[];
extern s32 F2_D_0071CD00[];
extern s32 F2_D_0071CDE0[];
extern s32 F2_D_0071E3D0;
extern s32 F2_D_007350F4;
extern s8 F2_D_00753181[];
extern u16 F2_D_00249AD8[4];
extern u32 D_0023BE14;
extern u32 D_0048AD9C[];
extern u8 D_0023AB10[8];
extern u8 D_006DAD40[];
extern u8 D_006DAE00[];
extern u8 D_0071A050[][0x60];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_0024B100[];
extern u8 F2_D_0024B108[];
extern u8 F2_D_0071C4C8[];
extern u8 F2_D_0071C4D8[];
extern u8 F2_D_0071CA50[];
extern u8 F2_D_0071CC50[];
extern u8 F2_D_0071CD30[];
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD50[];
extern u8 F2_D_0071CD60[];
extern u8 F2_D_0071CD70[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
extern u8 F2_D_007530B0[];
extern u8 F2_D_007530B1[];
extern u8 F2_D_007530B2[];
extern u8 F2_D_007530B4[];
extern u8 F2_D_00753180[];
extern u8 F2_D_00760669[];
extern u8 F2_D_00760670[];
extern void *F2_D_00249AFC[];
extern void *F2_D_00249CB0[];
extern void *F2_D_00249CB4[];
extern void *F2_D_00249CBC[];
extern void *F2_D_00249CC0[];
f32 F2_func_005DA470(Thing *arg0, f32 *arg1, s32 arg2);
f32 func_00191B50(f32 y, f32 x);
s16 F2_func_005DA920(s32 arg0);
s16 func_00579590(Thing *t, s8 who);
s32 F2_func_005D8FC0(Thing *arg0);
s32 F2_func_005D99E0(Thing *arg0);
s32 F2_func_005D9EA0(u8 *arg0, f32 fparg0);
s32 F2_func_005DA710(u8 *arg0, s32 arg1);
s32 F2_func_005DA8D0(u8 *arg0, s32 arg1);
s32 F2_func_005DA9C0(u8 *arg0);
s32 F2_func_005DEE60(s32 arg0, f32 fparg0);
void F2_func_005E8D90(void *);
void F2_func_005E8E70(void *);
void F2_func_005E8EF0(void *);
void F2_func_005E90D0(void *, u8, u8);
void F2_func_005E9140(void *);
s32 F2_func_005E9250(void *);
void F2_func_005E94F0(void *, s32, s32);
void F2_func_005E96C0(void *);
s32 F2_func_005E9800(void *);
s32 F2_func_005E9AC0(void *);
void F2_func_005E9C10(void *);
void F2_func_005E9C40(void *, s32);
s32 F2_func_005E9FC0(void *);
void F2_func_005EA0B0(void *);
void F2_func_005EA0C0(void *);
s32 F2_func_00615C30(void *, void *, f32);
void F2_func_00615D30(void *, s32);
void F2_func_00615DB0(void *, void *, void *, f32);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_005519C0(u8, void *, void *, void *);
s32 func_00551C20(s32);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_005780F0(Thing *t);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_005DA2E0(Thing *t);
s32 func_005DDD80(Thing *t);
s32 func_005E6370(u32 kind);
s16 func_006033A0(u8);
void func_006037B0(void *, void *, void *);
s32 func_00605BB0(Thing *t, u8 n);
s32 func_0060E5B0(void *, void *, void *, void *);
s32 func_00636E80(DrawObjFull *o);
s32 func_0064FD50(s32 type, s32 id);
u8 func_00679E60(void *, s16, s16);
void func_00679ED0(void *, void *, s16);
void func_00683590(void *, u8);
void func_006A1FE0(void *, void *);
s32 F2_func_005DA060(u8 *arg0, f32 *arg1);
s32 F2_func_005DA960(s32 arg0, s32 arg1);
s8 F2_func_005DA7D0(u8 *arg0);
s8 func_006A1F80(s8 room, s8 *list);
u16 func_005796E0(Thing *t, s8 who);
u8 func_005D8920(Thing *t);
u8 func_005DD8A0(Thing *t);
void *func_00631920(u8 type, u8 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_0057B590(Thing *arg0, s32 arg1, u8 arg2, u8 arg3);
void F2_func_005B29C0(void *arg0);
void F2_func_005D7900(Thing *arg0);
void F2_func_005D79A0(u8 *arg0);
void F2_func_005D7A70(Thing *arg0);
void F2_func_005D7B00(Thing *arg0);
void F2_func_005D7BF0(u8 *arg0);
void F2_func_005D7CB0(Thing *arg0);
void F2_func_005D7E30(Thing *arg0);
void F2_func_005D7F70(Thing *arg0);
void F2_func_005D80E0(Thing *arg0);
void F2_func_005D8370(Thing *arg0);
void F2_func_005D8620(Thing *arg0);
void F2_func_005D89C0(Thing *arg0);
void F2_func_005D8BC0(u8 *arg0);
void F2_func_005D8C20(u8 *arg0);
void F2_func_005D8CF0(Thing *arg0);
void F2_func_005D93C0(u8 *arg0);
void F2_func_005D9440(u8 *arg0);
void F2_func_005D9490(u8 *arg0);
void F2_func_005D95D0(u8 *arg0);
void F2_func_005D97B0(u8 *arg0);
void F2_func_005D9860(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005D98B0(u8 *arg0);
void F2_func_005D9DB0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_005D9E40(Thing *arg0);
void F2_func_005DA1D0(u8 *arg0, s32 arg1);
void F2_func_005DA220(Thing *arg0, s32 arg1);
void F2_func_005DA620(Thing *arg0);
void F2_func_005DAA80(u8 *arg0);
void F2_func_005DAAA0(Thing *arg0, f32 fparg0);
void F2_func_005DB170(Thing *arg0);
void F2_func_005DBF10(Thing *arg0);
void F2_func_005DC3B0(Thing *arg0);
void F2_func_005DC920(Thing *arg0);
void F2_func_005DD010(Thing *arg0);
void F2_func_005DD0B0(Thing *arg0);
void F2_func_005DD3E0(Thing *arg0);
void F2_func_005DDE20(Thing *arg0);
void F2_func_005DDF60(Thing *arg0);
void F2_func_005DE040(Thing *arg0);
void F2_func_005DE0C0(Thing *arg0);
void F2_func_005DFD50(Thing *arg0, f32 fparg0);
void F2_func_005E04D0(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);
void F2_func_005E48F0(u8 *arg0);
void F2_func_005E4B60(Thing *arg0);
void F2_func_005E4D50(u8 *arg0);
void F2_func_005E5020(Thing *arg0);
void F2_func_005E5080(Thing *arg0);
void F2_func_005E51D0(Thing *arg0);
void F2_func_005E5380(Thing *arg0);
void F2_func_005E5490(Thing *arg0);
void F2_func_005E5620(Thing *arg0);
void F2_func_005E57A0(Thing *arg0);
void F2_func_005E5A30(Thing *arg0);
void F2_func_005E5BC0(Thing *arg0);
void F2_func_005E5D20(Thing *arg0);
void F2_func_005E5F00(Thing *arg0);
void F2_func_005E6050(Thing *arg0);
void F2_func_005E6180(Thing *arg0);
void F2_func_005E6280(Thing *arg0);
void F2_func_005E6320(Thing *arg0);
void F2_func_005E6450(Thing *arg0);
void F2_func_005E6690(Thing *arg0);
void F2_func_005E6790(Thing *arg0);
void F2_func_005E6890(s32 a0);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E6C50(u8 *arg0);
void F2_func_005E6CB0(Thing *arg0);
void F2_func_005E6D50(Thing *arg0);
void F2_func_005E7090(Thing *arg0);
void F2_func_005E7280(Thing *arg0);
void F2_func_005E73F0(u8 *arg0);
void F2_func_005E7400(u8 *arg0);
void F2_func_005E7450(u8 *arg0);
void F2_func_005E7490(Thing *arg0);
void F2_func_005E7610(Thing *arg0);
void F2_func_005E77D0(Thing *arg0);
void F2_func_005E7820(Thing *arg0);
void F2_func_005E78B0(Thing *arg0);
void F2_func_005E7B10(Thing *arg0);
void F2_func_005E7B80(Thing *arg0);
void F2_func_005E7C40(Thing *arg0);
void F2_func_005E9730(Thing *arg0, s32 arg1, u8 arg2);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_005516D0(DrawObjFull *o);
void func_00577CA0(Thing *t, u8 motion);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_005D45C0(Thing *t);
void func_005D47B0(Thing *t);
void func_005D4870(Thing *t);
void func_005D4D00(Thing *t);
void func_005D4D90(Thing *t);
void func_005D4F00(Thing *t);
void func_005D57F0(Thing *arg0);
void func_005D58D0(Thing *t);
void func_005D61B0(Thing *t);
void func_005D64E0(Thing *arg0);
void func_005D6570(Thing *t);
void func_005D6640(Thing *arg0);
void func_005D66C0(Thing *arg0);
void func_005D6770(Thing *t);
void func_005D70D0(Thing *arg0);
void func_005D7640(Thing *t);
void func_005D8060(Thing *t);
void func_005D8550(Thing *t);
void func_005D85E0(Thing *t);
void func_005D8650(Thing *t, u8 act, u8 kind);
void func_005D86A0(Thing *t);
void func_005D8780(Thing *t);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D8E20(Thing *t);
void func_005D9380(Thing *t);
void func_005D98C0(Thing *t);
void func_005D98E0(Thing *t, s8 how);
void func_005DA160(Thing *t, f32 drop, f32 up);
void func_005DA220(Thing *t);
void func_005DA290(Thing *t);
void func_005DAAE0(Thing *t);
void func_005DD110(Thing *t);
void func_005DD260(Thing *t);
void func_005DD5C0(Thing *t, u8 act, u8 step);
void func_005DD730(Thing *t);
void func_005DDFB0(Thing *t);

void F2_func_005D7900(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        F2_func_005D9DB0(arg0, 0x14, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D8CF0(arg0);
        }
        break;
    }
}


void F2_func_005D79A0(u8 *arg0) {
    u8 *temp_v1;

    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xBB0);
    temp_v1 = D_0071A075 + (temp_a1 * 0x60);
    *temp_v1 |= 0x10;
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    }
    ((s32 (*)())FIELD(((u8 *)F2_D_00249AD0 + (FIELD(arg0, u8, 9) * 4)), s32, 0))(arg0, temp_a1);
    if (FIELD(arg0, u16, 0x1E2) != FIELD((D_0071A052 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0)) {
        FIELD(arg0, s8, 1) = 0;
        FIELD(arg0, s8, 8) = 5;
        FIELD(arg0, u8, 9) = 6;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, u8, 0xA) = 0;
    }
}


void F2_func_005D7A70(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC2E = 0;
        F2_func_005D9DB0(arg0, 0x15, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D8CF0(arg0);
        }
        break;
    }
}


void F2_func_005D7B00(Thing *arg0) {
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC2E = 0;
        F2_func_005D9DB0(arg0, 0x16, 0.0f);
        arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860((u8 *)arg0, 4, 0);
        }
        if (arg0->scenario == 0x1B) {
            arg0->unkE--;
            if ((arg0->unkE == 0) && !(D_0048AD94 & 0x10000000)) {
                func_005403E0(0x3C, 1);
            }
        }
        break;
    }
}


void F2_func_005D7BF0(u8 *arg0) {
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x301);
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    }
    ((s32 (*)())FIELD(((u8 *)F2_D_00249AD8 + (FIELD(arg0, u8, 9) * 4)), s32, 0))(arg0);
    if (FIELD(arg0, u16, 0x1E2) != FIELD((D_0071A052 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0)) {
        FIELD(arg0, s8, 1) = 0;
        FIELD(arg0, s8, 8) = 5;
        FIELD(arg0, u8, 9) = 6;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, u8, 0xA) = 0;
    }
}


void F2_func_005D7CB0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        func_0055C520(arg0);
        F2_func_005D9DB0(arg0, 0x17, 0.0f);
        func_0055C4E0(arg0);
        if ((arg0->scenario != 0x1B) && !(D_0048AD94 & 0x100000)) {
            func_005403E0(0x34, 1);
        }
        arg0->unk1A8 = (u8 *) F2_D_0071E3D0;
        arg0->unk199 = 0x64;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 1;
        F2_func_005D9DB0(arg0, 0x17, 0.0f);
        func_0055C4E0(arg0);
        arg0->unk1A8 = (u8 *) F2_D_0071E3D0;
        arg0->unk199 = 0x64;
        break;
    }
}


void F2_func_005D7E30(Thing *arg0) {
    arg0->unk54A |= 5;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        break;
    case 1:
        if (!(D_0048AD94 & 0x100000)) {
            if (D_0048AD94 & 0x10000000) {
                arg0->act[2] = 0xFF;
                return;
            }
            if (!(D_0048AD94 & 0x400000) || (D_0048AD94 & 0x800000)) {
                if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0)) {
                    F2_func_005DA1D0((u8 *)arg0, 2);
                    arg0->unkC2B = 2;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 2;
                    func_00576690(arg0, 0x32);
                    F2_func_005D9860((u8 *)arg0, 5, 1);
                }
            }
            return;
        }
        arg0->act[2] = 0xFF;
        break;
    }
}


void F2_func_005D7F70(Thing *arg0) {
    arg0->unk54A |= 1;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk520 = -1;
        arg0->visible = 1;
        F2_func_005DA1D0((u8 *)arg0, 2);
        if (!(F2_D_0048FFF8 & 8)) {
            func_005403E0(0x43, 1);
        }
        func_001B79B0(arg0, 0x34, 0);
        F2_func_005D9DB0(arg0, 0x19, 0.0f);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x4A, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            arg0->unkC2B = 3;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
            func_00576690(arg0, 0x32);
            F2_func_005D9860((u8 *)arg0, 5, 2);
            if (!(*D_0048AD9C & 0x04000000)) {
                func_005403E0(0x7A, 1);
            }
        }
        break;
    }
}


void F2_func_005D80E0(Thing *arg0) {
    f32 sp3C[0x10];         /* (what is known: its address is handed on) */
    s16 temp_v1;
    s64 temp_v0;

    u8 temp_s0;

    arg0->unk54A |= 5;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        arg0->unkE = (s16)(0xF0 / (s32)D_0023BF7C);
        break;
    case 1:
        if (!(D_0048AD94 & 0x100000)) {
            if (D_0048AD94 & 0x10000000) {
                arg0->act[2] = 0xFF;
                return;
            }
            if ((!(D_0048AD94 & 0x400000) || (D_0048AD94 & 0x800000)) && (temp_s0 = D_0048BF60.unk1D, (temp_s0 == func_001AF440((s32)arg0->scenario))) && (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) && (temp_v1 = arg0->unkE - 1, arg0->unkE = temp_v1, (temp_v1 < 0))) {
                if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
                    arg0->unkC2B = 4;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 4;
                    func_00576690(arg0, 0x32);
                    F2_func_005D9860((u8 *)arg0, 5, 3);
                    arg0->act[3] = func_001ADEF0(1) & 0xFFFF & 3;
                    return;
                }
                temp_v0 = F2_func_005DA060((u8 *)arg0, sp3C);
                if (temp_v0 >= 0) {
                    if (sp3C[0] < 500.0f) {
                        if (func_001ADEF0(1) & 0xFFFF & 1) {
                            arg0->unkC2B = 5;
                            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 5;
                            func_00576690(arg0, 0x32);
                            F2_func_005D9860((u8 *)arg0, 5, 4);
                        } else {
                            goto block_20;
                        }
                    } else {
block_20:
                        arg0->unkC2B = 4;
                        FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 4;
                        func_00576690(arg0, 0x32);
                        F2_func_005D9860((u8 *)arg0, 5, 3);
                    }
                    arg0->act[3] = (u8)temp_v0;
                }
            } else {
                return;
            }
        } else {
            arg0->act[2] = 0xFF;
        }
        break;
    }
}


void F2_func_005D8370(Thing *arg0) {
    s32 temp_a0;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s1;

    u8 temp_a2;

    arg0->unk54A |= 1;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        arg0->unk520 = -1;
        arg0->visible = 1;
        temp_s1 = arg0->act[3] & 3;
        if (temp_s1 >= 0) {
            F2_func_005DA1D0((u8 *)arg0, temp_s1);
            func_00576690(arg0, 0x35);
            temp_a0 = temp_s1 + 0x41;
            if (!(D_0048AD90[temp_a0 >> 5] & (1 << (temp_a0 & 0x1F)))) {
                func_005403E0(temp_a0, 1);
                arg0->color[3] = 0xFF;
                arg0->unkC = 0;
            } else {
                arg0->color[3] = 0;
                temp_lo = 0x1E / (s32)D_0023BF7C;
                arg0->unkC = (s16)temp_lo;
                arg0->unkE = (s16)temp_lo;
            }
        }
        func_001B79B0(arg0, 0x34, 0);
        F2_func_005D9DB0(arg0, 0x18, 0.0f);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x35, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
        }
        if (arg0->unkC > 0) {
            arg0->unkE--;
            if (arg0->unkE >= 0) {
                arg0->color[3] = (u8)((s32)((arg0->unkC - arg0->unkE) * 0xFF) / arg0->unkC);
            }
        }
        break;
    case 2:
        arg0->act[2] = temp_a2 + 1;
        F2_func_005D9DB0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        temp_lo_2 = 0x3C / (s32)D_0023BF7C;
        arg0->unkC = (s16)temp_lo_2;
        arg0->unkE = (s16)temp_lo_2;
        break;
    case 3:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkC2B = 3;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
            func_00576690(arg0, 0x32);
            F2_func_005D9860((u8 *)arg0, 5, 2);
        } else {
            arg0->color[3] = (u8)((s32)(arg0->unkE * 0xFF) / (s16)arg0->unkC);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005D8620(Thing *arg0) {
    s32 temp_a0;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s1;
    u8 temp_a2;

    u8 *var_v0;

    arg0->unk54A |= 1;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        arg0->unk520 = -1;
        arg0->visible = 1;
        temp_s1 = arg0->act[3] & 3;
        if (temp_s1 >= 0) {
            F2_func_005DA1D0((u8 *)arg0, temp_s1);
            func_00576690(arg0, 0x35);
            temp_a0 = temp_s1 + 0x41;
            if (!(D_0048AD90[temp_a0 >> 5] & (1 << (temp_a0 & 0x1F)))) {
                func_005403E0(temp_a0, 1);
                arg0->color[3] = 0xFF;
                arg0->unkC = 0;
            } else {
                arg0->color[3] = 0;
                temp_lo = 0x1E / (s32)D_0023BF7C;
                arg0->unkC = (s16)temp_lo;
                arg0->unkE = (s16)temp_lo;
            }
        }
        func_001B79B0(arg0, 0x34, 0);
        F2_func_005D9DB0(arg0, 0x19, 0.0f);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x36, 1);
        arg0->unkC38 = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] = (arg0->unkC38 != 0) ? 5 : 2;
            arg0->parts[0x21] |= 1;
        }
        if ((arg0->unkC38 == 0) && (arg0->parts[0x22] != 0)) {
            if (arg0->parts[0x26] != 0xFF) {
                var_v0 = func_00631920(arg0->parts[0x25], arg0->parts[0x26]);
            } else {
                var_v0 = func_00631920(arg0->parts[0x23], arg0->parts[0x24]);
            }
            if ((var_v0 != NULL) && (FIELD(var_v0, u8, 2) == 0) && (FIELD(var_v0, u8, 3) == D_0048BF60.unk1D)) {
                arg0->unkC38 = 1;
            }
        }
        if (arg0->unkC > 0) {
            arg0->unkE--;
            if (arg0->unkE >= 0) {
                arg0->color[3] = (u8)((s32)((arg0->unkC - arg0->unkE) * 0xFF) / arg0->unkC);
                return;
            }
        }
        break;
    case 2:
        arg0->act[2] = temp_a2 + 1;
        F2_func_005D9DB0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        temp_lo_2 = 0x3C / (s32)D_0023BF7C;
        arg0->unkC = (s16)temp_lo_2;
        arg0->unkE = (s16)temp_lo_2;
        break;
    case 3:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkC2B = 3;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
            func_00576690(arg0, 0x32);
            F2_func_005D9860((u8 *)arg0, 5, 2);
        } else {
            arg0->color[3] = (u8)((s32)(arg0->unkE * 0xFF) / (s16)arg0->unkC);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = temp_a2 + 1;
        arg0->pos[0] = (f32)0x219F;
        arg0->pos[1] = -82.0f;
        arg0->pos[2] = (f32)0x1684;
        arg0->rot[1] = 0;
        F2_func_005D9DB0(arg0, 0x12, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 6:
        arg0->unkC82 = 1;
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005D89C0(Thing *arg0) {
    s32 temp_s1;

    s64 temp_a2;

    arg0->unk54A |= 3;
    arg0->unkC94 |= 0x301;
    if (arg0->act[2] != 1) {
        if (arg0->act[2] != 0) {
            arg0->visible = 0;
            return;
        }
        arg0->act[2]++;
        arg0->visible = 1;
        F2_func_005D9DB0(arg0, 9, 0.0f);
        func_006050D0(arg0);
        temp_a2 = (s8)((FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0) + 6));
        temp_s1 = temp_a2 & 0xFF;
        if (arg0->scenario != FIELD((F2_D_007530B0 + (temp_a2 * 0x10)), s8, 0)) {
            arg0->act[2] = 0xFF;
            return;
        }
        if ((s8)F2_func_005DA8D0((u8 *)arg0->pos, temp_s1) >= 0) {
            arg0->rot[1] = F2_func_005DA920(temp_s1);
            *D_0071A050[arg0->set] = 1;
            arg0->unkBA3 = 1;
            if (arg0->pushB.unk2[0xC] == 0) {
                F2_func_005B29C0(arg0);
            }
        } else {
            arg0->act[2] = 0xFF;
        }
    } else if ((s8)func_0055C030(arg0, 1.0f) > 0) {
        arg0->unkC2B = 0;
        FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
        func_00576690(arg0, 0x32);
        if (D_00306590.unk1C == 0xC) {
            FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 1;
        } else {
            FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 0;
        }
        F2_func_005D8C20((u8 *)arg0);
    }
}


void F2_func_005D8BC0(u8 *arg0) {
    u8 temp_v1;

    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) | 0x17);
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x301);
    FIELD(arg0, s8, 0xC9E) = 1;
    FIELD(arg0, s8, 0xBC4) = 0;
    temp_v1 = FIELD(arg0, u8, 0xA);
    if (temp_v1 == 0) {
        FIELD(arg0, u8, 0xA) = (u8)(temp_v1 + 1);
        FIELD(arg0, s16, 0x520) = -1;
        FIELD(arg0, s32, 0x4EC) = 0;
        FIELD(arg0, s32, 0x4E8) = 0;
        FIELD(arg0, s32, 0x4E4) = 0;
    }
}


void F2_func_005D8C20(u8 *arg0) {
    switch (FIELD(arg0, u8, 4)) {
    case 0:
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            F2_func_005D9860(arg0, 1, 9);
            return;
        }
        F2_func_005D9860(arg0, 1, 2);
        break;
    case 4:
        F2_func_005D9440(arg0);
        break;
    case 2:
        F2_func_005D9490(arg0);
        break;
    case 3:
        F2_func_005D95D0(arg0);
        break;
    default:
        F2_func_005D9860(arg0, 1, 1);
        break;
    }
}


s32 F2_func_005D8FC0(Thing *arg0) {
    Vec3 v;
    s16 temp_v1;
    s64 temp_v1_3;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 == NULL) {
        return 0;
    }
    if (func_005765B0(arg0, (DrawObjFull *) temp_s0, 0x10000, 600.0f) != 0) {
        if (arg0->unkBD8 >= -0x4FFF) {
            if (arg0->unkBD8 < 0x5000) {
                if ((D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) && (arg0->act[0] == 2)) {
                    F2_func_005D9860((u8 *)arg0, 1, 3);
                    return 1;
                }
                temp_v1 = FIELD(temp_s0, s16, 0x542);
                if (FIELD(temp_s0, s16, 0x540) < ((temp_v1 < 0) ? (s32)(temp_v1 + 1) >> 1 : temp_v1 >> 1)) {
                    if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
                        F2_func_005D9860((u8 *)arg0, 2, 2);
                    } else {
                        goto block_14;
                    }
                } else {
block_14:
                    if ((s16)(s64)((s32)(func_001ADEF0(1) & 0xFFFF) % 5) < 3) {
                        F2_func_005D9860((u8 *)arg0, 2, 0);
                        if ((arg0->unk4 == 3) || (arg0->unk4 == 5)) {
                            temp_v1_3 = (s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 3));
                            if (temp_v1_3 == 0) {
                                arg0->act[2] = 4;
                            } else if (temp_v1_3 == 1) {
                                arg0->act[2] = 2;
                            } else {
                                arg0->act[2] = 0;
                            }
                        } else if (func_001ADEF0(1) & 0xFFFF & 1) {
                            arg0->act[2] = 2;
                        } else {
                            arg0->act[2] = 0;
                        }
                    } else {
                        F2_func_005D9860((u8 *)arg0, 2, 1);
                    }
                }
                return 1;
            }
            goto block_28;
        }
block_28:
        func_00340560(&v.x, (const f32 *)((u8 *)temp_s0 + 0x38), arg0->pos);
        func_00191590(&v.x, (D_00239E18 * (f32)(-arg0->rot[1] & 0xFFFF)) / 65536.0f);
        if (!(v.x < -250.0f)) {
            if ((v.x <= 250.0f) && !(v.z < -420.0f) && (v.z <= 220.0f)) {
                if (D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) {
                    if (arg0->act[0] == 2) {
                        F2_func_005D9860((u8 *)arg0, 1, 3);
                    } else {
                        goto block_36;
                    }
                } else {
block_36:
                    F2_func_005D9860((u8 *)arg0, 2, 7);
                }
                return 1;
            }
            return 0;
        }

        return 0;
    }
    if ((arg0->unk4 != 4) && !(arg0->unkBD4 <= (f32)0x2EE) && (func_005765B0(arg0, (DrawObjFull *) temp_s0, 0x2AA8, FIELD(arg0, f32, 0xBD4)) != 0)) {
        if ((arg0->unkB9A != 0) && (arg0->unkBA3 == 0) && (arg0->scenario == 4)) {
            return 0;
        }
        if (D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) {
            if (arg0->act[0] == 2) {
                F2_func_005D9860((u8 *)arg0, 1, 3);
            } else {
                goto block_49;
            }
        } else {
block_49:
            F2_func_005D9860((u8 *)arg0, 2, 3);
        }
        return 1;
    }
    return 0;
}


void F2_func_005D93C0(u8 *arg0) {
    if (FIELD(arg0, f32, 0xBEC) < 450.0f) {
        if ((FIELD(arg0, u8, 8) == 1) && (FIELD(arg0, u8, 9) == 2)) {
            F2_func_005D9860(arg0, 1, 3);
            return;
        }
        F2_func_005D9860(arg0, 1, 2);
        return;
    }
    F2_func_005D9860(arg0, 1, 9);
}


void F2_func_005D9440(u8 *arg0) {
    if (FIELD(arg0, f32, 0x40) < (f32)0xF3C) {
        F2_func_005D9860(arg0, 2, 4);
        return;
    }
    F2_func_005D9860(arg0, 1, 0xD);
}


void F2_func_005D9490(u8 *arg0) {
    s16 temp_v0;

    u8 temp_a2;

    if (F2_D_0048FFF8 & 0x40000000) {
        if (FIELD(arg0, f32, 0x40) < 4000.0f) {
            F2_func_005D9860(arg0, 1, 0xC);
            return;
        }
        F2_func_005D9860(arg0, 1, 0xB);
        return;
    }
    if ((FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) == 1) && (FIELD(arg0, f32, 0x40) < (f32)0xD48)) {
        F2_func_005D9860(arg0, 1, 9);
    }
    if ((FIELD(arg0, u8, 8) == 1) && ((temp_a2 = FIELD(arg0, u8, 9), (temp_a2 == 9)) || (temp_a2 == 0xB))) {
        F2_func_005D9860(arg0, 1, temp_a2);
        return;
    }
    temp_v0 = FIELD(arg0, s16, 0x92);
    if (temp_v0 >= -0x3FFF) {
        if (temp_v0 < 0x4000) {
            F2_func_005D9860(arg0, 1, 9);
            return;
        }
        goto block_15;
    }
block_15:
    F2_func_005D9860(arg0, 1, 0xB);
}


void F2_func_005D95D0(u8 *arg0) {
    f32 temp_f1;
    s16 temp_v1;
    s16 temp_v1_2;

    u8 *temp_a1;

    temp_a1 = FIELD(arg0, u8 *, 0x24);
    if (D_0048AD94 & 0x40000000) {
        if (*D_0048AD9C & 0x08000000) {
            goto block_3;
        }
        F2_func_005D9860(arg0, 1, 0xE);
        return;
    }
block_3:
    if ((D_0048AD94 & 0x80000000) && !(*D_0048AD9C & 0x10000000)) {
        F2_func_005D9860(arg0, 1, 0xE);
        return;
    }
    if (!(FIELD(temp_a1, f32, 0x3C) < 30.0f) && (FIELD(temp_a1, f32, 0x40) < 1200.0f) && (temp_f1 = FIELD(arg0, f32, 0x38), !(temp_f1 <= 1800.0f)) && (temp_f1 < (f32)0xF3C)) {
        if (!(func_00191A70(temp_f1 - FIELD(temp_a1, f32, 0x38)) <= 200.0f)) {
            F2_func_005D9860(arg0, 1, 0x11);
            temp_v1 = FIELD(arg0, s16, 0x92);
            if ((temp_v1 < 0x7800) && (temp_v1 >= -0x77FF)) {
                FIELD(arg0, s8, 0xA) = 0xA;
            }
        } else {
            F2_func_005D9860(arg0, 1, 3);
        }
    } else {
        temp_v1_2 = FIELD(arg0, s16, 0xBF4);
        if ((temp_v1_2 < -0x2000) || (temp_v1_2 >= 0x2001)) {
            F2_func_005D9860(arg0, 1, 7);
            return;
        }
        if (FIELD(arg0, f32, 0xBEC) < 600.0f) {
            F2_func_005D9860(arg0, 1, 3);
            return;
        }
        F2_func_005D9860(arg0, 1, 4);
    }
}


void F2_func_005D97B0(u8 *arg0) {
    u8 frame[0x30];

    s16 temp_v1;

    temp_v1 = FIELD(arg0, s16, 0xBF4);
    if ((temp_v1 < -0x2000) || (temp_v1 >= 0x2001)) {
        F2_func_005D9860(arg0, 1, 7);
        return;
    }
    if (FIELD(arg0, f32, 0xBEC) < 600.0f) {
        FIELD(frame, s16, 0x2C) = F2_D_00249ADC;
        F2_func_005D9860(arg0, 1, FIELD(((func_001ADEF0(1) & 0xFFFF & 1) + (s32)frame), u8, 0x2C));
        return;
    }
    F2_func_005D9860(arg0, 1, 4);
}


void F2_func_005D9860(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_005D98B0(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_005D98B0(u8 *arg0) {
    s32 var_v1;
    s32 temp_a1;

    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    if (FIELD(arg0, u8, 8) == 1) {
        temp_a1 = FIELD(arg0, u8, 9);
        if (temp_a1 != 4) {
            if (temp_a1 != 3) {
                if ((temp_a1 != 0x11) && (temp_a1 != 1)) {
                    if (temp_a1 != 0) {
                        return;
                    }
                    FIELD(arg0, s16, 0xE) = 0;
                    return;
                }
                var_v1 = (s32) (((s32) (func_001ADEF0(1) & 0xFFFF) % 120) + 0xB4) / (s32) D_0023BF7C;
                goto block_11;
            }
            var_v1 = (s32) (((s32) (func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32) D_0023BF7C;
            goto block_11;
        }
        var_v1 = (s32) (((s32) (func_001ADEF0(1) & 0xFFFF) % 120) + 0x78) / (s32) D_0023BF7C;
block_11:
        FIELD(arg0, s16, 0xE) = (s16) var_v1;
    }
}


s32 F2_func_005D99E0(Thing *arg0) {
    DrawObjFull *temp_v0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_a2;

    s64 var_s1;

    var_s1 = 0;
    if (arg0->hp <= 0) {
        return 0;
    }
    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    D_006F74F0[arg0->pad140[1]](arg0, 0x20);
    if (arg0->scenario == 7) {
        return 0;
    }
    if (arg0->pad120[0x1E] == 0) {
        switch (arg0->unk520) {
        case 2:
            temp_f1 = arg0->layers[0].unk0;
            if (!(temp_f1 < 34.0f) && (temp_f1 <= 154.0f)) {
                var_s1 = 1;
                var_v0_2 = FIELD(arg0, s32, 0x138) * 2;
                goto block_25;
            }
            break;
        case 0x11:
            temp_f1_2 = arg0->layers[0].unk0;
            if (!(temp_f1_2 < 60.0f) && (temp_f1_2 <= 96.0f)) {
                var_s1 = 1;
                var_v0_2 = FIELD(arg0, s32, 0x138) * 2;
                goto block_25;
            }
            break;
        case 0x12:
            temp_f1_3 = arg0->layers[0].unk0;
            if (!(temp_f1_3 < 30.0f) && (temp_f1_3 <= 112.0f)) {
                var_s1 = 1;
                var_v0_2 = FIELD(arg0, s32, 0x138) * 2;
                goto block_25;
            }
            break;
        case 0x13:
            temp_f1_4 = arg0->layers[0].unk0;
            if (!(temp_f1_4 < 30.0f) && (temp_f1_4 <= 60.0f)) {
                var_s1 = 1;
                var_v0_2 = FIELD(arg0, s32, 0x138) * 2;
                goto block_25;
            }
            break;
        }
    } else {
        var_v0_2 = (s32)FIELD(arg0, s32, 0x138) / 3;
block_25:
        FIELD(arg0, s32, 0x138) = var_v0_2;
    }
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x30, 0);
    }
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    temp_a2 = (s8)(func_0060F0C0(arg0, temp_v0, 0x3E8));
    if (temp_a2 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    if (arg0->pad140[0] == 2) {
        goto block_35;
    }
    if (temp_a2 == 2) {
block_35:
        var_s1 = 1;
    }
    var_v0 = 2;
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        if (temp_a2 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            goto block_56;
        }
        if ((s8)var_s1 != 0) {
            arg0->act[0] = 3;
block_55:
            arg0->act[1] = 0;
block_56:
            arg0->act[2] = 0;
            var_v0 = 1;
            arg0->act[3] = 0;
        }
        return var_v0;
    case 3:
        if (temp_a2 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            goto block_56;
        }
        if ((s8)var_s1 != 0) {
            arg0->act[0] = 3;
            goto block_55;
        }

        return var_v0;
    case 4:
        return 2;
    default:
        if (temp_a2 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            goto block_56;
        }
        if ((s8)var_s1 != 0) {
            arg0->act[0] = 3;
            goto block_55;
        }

        return var_v0;
    }
}


void F2_func_005D9DB0(Thing *arg0, s32 arg1, f32 fparg0) {
    f32 var_f0;

    f32 var_f13;

    var_f13 = 40.0f;
    if (arg0->unk520 != arg1) {
        if (arg1 == 0x10) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            var_f13 = 16.0f * var_f0;
        }
        func_00578150(arg0, (s16)(s16)arg1, fparg0, var_f13);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_005D9E40(Thing *arg0) {
    if (arg0->act[0] == 4) {
        func_00578150(arg0, 0x17, 0.0f, 0.0f);
    } else {
        func_00578150(arg0, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(arg0);
}


s32 F2_func_005D9EA0(u8 *arg0, f32 fparg0) {
    Vec3 v;
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 sp20[0x10];         /* (what is known: its address is handed on) */

    s64 temp_v0;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071C4C8, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071C4C8, f32, 8);
    v.z = fparg0;
    func_00191590(&v.x, (D_00239E18 * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) &v.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    if (func_00549860((const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v.x, 0x20FFFF, 0, sp3C) != 0) {
        if (FIELD(arg0, u8, 4) == 4) {
            if (sp3C[0] & 0xF0000000) {
                return 3;
            }
            return 1;
        }
        return 1;
    }
    if ((FIELD(arg0, u8, 8) == 2) && (FIELD(arg0, u8, 9) == 5)) {
        return 0;
    }
    if (FIELD(arg0, u8, 0x16C) & 1) {
        FIELD(sp20, s64, 0) = (s64)FIELD(F2_D_0071C4D8, s64, 0);
        FIELD(sp20, f32, 8) = (f32)FIELD(F2_D_0071C4D8, f32, 8);
        func_00191590(sp20, (D_00239E18 * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
        func_003404F0((f32 *)sp20, (const f32 *)sp20, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        temp_v0 = (s16)(((s16)func_00346C50(sp20, (const f32 *)((u8 *)(u8 *)arg0 + 0x154)) - (s16)FIELD(arg0, u16, 0x92)));
        if ((temp_v0 >= -0x1FFF) && (temp_v0 < 0x2000)) {
            return 2;
        }

        return 0;
    }
    return 0;
}


s32 F2_func_005DA060(u8 *arg0, f32 *arg1) {
    DrawObjFull *temp_v1;
    f32 temp_f0;
    f32 var_f20;
    s64 temp_a0;
    s64 temp_v0;
    s64 var_a1;
    s64 var_s1;
    s64 var_s2;
    s64 var_s3;
    s64 var_v0;

    u8 *temp_v1_2;

    var_s3 = 0;
    var_f20 = 1000.0f;
    var_s1 = -1;
loop_9:
    temp_a0 = (s16)(var_s3);
    if (temp_a0 < FIELD(&D_0023BE14, s16, 0)) {
        temp_v1 = &D_00476DD0[temp_a0];
        var_v0 = var_s3 + 1;
        if (temp_v1->active != 0) {
            if (temp_v1->visible != 0) {
                var_s2 = 0;
                var_a1 = (s64)0 << 0x30;
                do {
                    temp_f0 = func_001916E0(temp_v1->unk38, (const f32 *)((u8 *)F2_D_0071C3B0 + ((var_a1 >> 0x30) * 0xC)));
                    if (!(var_f20 <= temp_f0)) {
                        var_f20 = temp_f0;
                        var_s1 = (s16)(var_s2);
                    }
                    var_s2 = (s16)((var_s2 + 1));
                    var_a1 = (s64)var_s2 << 0x30;
                } while (var_s2 < 4);
            }
            var_v0 = var_s3 + 1;
        }
        var_s3 = (s16)(var_v0);
        goto loop_9;
    }
    temp_v0 = (s16)(var_s1);
    if (temp_v0 >= 0) {
        temp_v1_2 = (u8 *)F2_D_0071C3B0 + (temp_v0 * 0xC);
        FIELD(arg0, f32, 0x38) = (f32)FIELD(temp_v1_2, f32, 0);
        FIELD(arg0, f32, 0x3C) = (f32)FIELD(temp_v1_2, f32, 4);
        FIELD(arg0, f32, 0x40) = (f32)FIELD(temp_v1_2, f32, 8);
        FIELD(arg0, s16, 0x92) = (s16)F2_D_00249AC8[temp_v0];
        if (arg1 != NULL) {
            *arg1 = var_f20;
        }
    }
    return (s16)(var_s1);
}


void F2_func_005DA1D0(u8 *arg0, s32 arg1) {
    s32 temp_v1;

    u8 *temp_a1;

    temp_v1 = arg1 & 3;
    temp_a1 = (u8 *)F2_D_0071C3B0 + (temp_v1 * 0xC);
    FIELD(arg0, f32, 0x38) = (f32)FIELD(temp_a1, f32, 0);
    FIELD(arg0, f32, 0x3C) = (f32)FIELD(temp_a1, f32, 4);
    FIELD(arg0, f32, 0x40) = (f32)FIELD(temp_a1, f32, 8);
    FIELD(arg0, s16, 0x92) = (s16)F2_D_00249AC8[temp_v1];
}


void F2_func_005DA620(Thing *arg0) {
    if (func_0064FD50(2, (s32)arg0->set) != 0) {
        if ((arg0->unkBA3 == 0) && (arg0->scenario == 4)) {
            FIELD((F2_D_00760670 + (arg0->set * 0x60)), s8, 0) = func_006A1F80(FIELD((F2_D_007530B1 + (arg0->unkBAC[1] * 0x10)), s8, 0), (s8 *) F2_D_00753180);
        } else {
            func_006A1FE0(&D_0071A030[arg0->set], (s8 *) F2_D_00753180);
        }
        F2_func_0057B590(arg0, (s64)FIELD((F2_D_007530B1 + (arg0->unkBAC[1] * 0x10)), u8, 0), arg0->unkBAC[1], 0x23);
        arg0->unkBAC[3] = 0;
        return;
    }
    arg0->unkBAC[3] = 1;
}


s32 F2_func_005DA710(u8 *arg0, s32 arg1) {
    s64 temp_v0;

    s64 var_s0;

    var_s0 = -1;
    if ((FIELD(arg0, u8, 0xBBB) == 0) && (FIELD(arg0, u16, 0x1E2) == 4)) {
        F2_func_005DA8D0((u8 *) arg1, 5);
        return 5;
    }
    temp_v0 = (s8)(F2_func_005DA7D0((u8 *)&D_0071A030[FIELD(arg0, u8, 0xBB0)]));
    if (temp_v0 > 0) {
        var_s0 = (s8)(F2_func_005DA960((s32)(u8)FIELD(arg0, s8, 0x1E2), temp_v0 & 0xFF));
        if (var_s0 >= 0) {
            F2_func_005DA8D0((u8 *) arg1, var_s0 & 0xFF);
        }
    }
    return var_s0 & 0xFF;
}


s8 F2_func_005DA7D0(u8 *arg0) {
    s32 temp_hi;
    s32 var_a6;
    s8 var_v0;

    u8 temp_a4;

    var_v0 = -1;
    if (FIELD(arg0, u8, 0x40) == 0xFF) {
        FIELD(arg0, u8, 0x40) = 0;
    }
    if ((FIELD(arg0, u8, 0x20) == 0) && (FIELD(arg0, u8, 0x22) == 4)) {
        return 5;
    }
    temp_a4 = FIELD(arg0, u8, 0x40);
    if (((s32)temp_a4 >= 0) && ((s32)temp_a4 < 5) && ((s8)F2_D_00753180[temp_a4] == FIELD(arg0, u8, 0x22))) {
        var_v0 = F2_D_00753181[temp_a4];
        if (var_v0 <= 0) {
            return (s8) *F2_D_00753180;
        }

        return var_v0;
    }
    var_a6 = 0;
loop_15:
    if (var_a6 >= 5) {
        return var_v0;
    }
    temp_hi = (s32)(temp_a4 + var_a6) % 5;
    if ((s8)F2_D_00753180[temp_hi] == FIELD(arg0, u8, 0x22)) {
        var_v0 = F2_D_00753181[temp_hi];
        if (var_v0 <= 0) {
            return (s8) *F2_D_00753180;
        }
        return var_v0;
    }
    var_a6 += 1;
    goto loop_15;
}


s32 F2_func_005DA8D0(u8 *arg0, s32 arg1) {
    s32 temp_v0;

    u8 *temp_v1;

    temp_v0 = arg1 & 0xFF;
    if ((temp_v0 >= 0) && (temp_v0 < 0xC)) {
        temp_v1 = F2_D_007530B4 + (temp_v0 * 0x10);
        FIELD(arg0, f32, 0) = (f32)FIELD(temp_v1, f32, 0);
        FIELD(arg0, f32, 4) = (f32)FIELD(temp_v1, f32, 4);
        FIELD(arg0, f32, 8) = (f32)FIELD(temp_v1, f32, 8);
        return 1;
    }
    return 0;
}


s16 F2_func_005DA920(s32 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 & 0xFF;
    if ((temp_v0 >= 0) && (temp_v0 < 0xC)) {
        return FIELD((F2_D_007530B2 + (temp_v0 * 0x10)), s16, 0);
    }
    return 0;
}


s32 F2_func_005DA960(s32 arg0, s32 arg1) {
    s64 var_a3;

    u8 *temp_a0;

    var_a3 = 0;
loop_5:
    if (var_a3 >= 6) {
        return -1;
    }
    temp_a0 = F2_D_007530B0 + (var_a3 * 0x10);
    if (((arg0 & 0xFF) == FIELD(temp_a0, s8, 0)) && ((arg1 & 0xFF) == FIELD(temp_a0, s8, 1))) {
        return (s8)(var_a3);
    }
    var_a3 += 1;
    goto loop_5;
}


s32 F2_func_005DA9C0(u8 *arg0) {
    f32 temp_f0;
    s32 var_v0;

    u8 temp_v1;

    var_v0 = 0;
    if (FIELD(arg0, u8, 0xCDA) != 1) {
        return var_v0;
    }
    temp_v1 = FIELD(arg0, u8, 0xCDB);
    if (temp_v1 >= 0x12) {
        return var_v0;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    case 9: goto swNone_9;
    case 0xB: goto swNone_11;
    case 0xC: goto swNone_12;
    case 0xD: goto swNone_13;
    case 0xE: goto swNone_14;
    case 0x11: goto swNone_17;
    case 8: goto swNone_8;
    case 0xA: goto swNone_10;
    case 0xF: goto swNone_15;
    case 0x10: goto swNone_16;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_6:;
swNone_7:;
swNone_9:;
swNone_11:;
swNone_12:;
swNone_13:;
swNone_14:;
swNone_17:;
    func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
    FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
    if (temp_f0 <= 10.0f) {
        return 0;
    }
    if (temp_f0 < 500.0f) {
        FIELD(arg0, s8, 0xCE2) = 0;
        var_v0 = 1;
        ne_8:;
        ne_10:;
        ne_15:;
        ne_16:;
        return var_v0;
    }
    return 0;
    FIELD(arg0, s8, 0xCE2) = 0;
    var_v0 = 1;
swNone_8:;
swNone_10:;
swNone_15:;
swNone_16:;
    return var_v0;
}


void F2_func_005DAA80(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 0x12;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_005DB170(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005D8D50(arg0, 5, 0.0f);
        func_0055C4E0(arg0);
        if (arg0->unk520 != 5) {
            arg0->unkE += (s32)FIELD(arg0, f32, 0x1EC);
        }
        if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 1)) {
            func_0060E190(arg0, 0, arg0->unkB9D);
        } else {
            func_0060E190(arg0, 1, arg0->unkB9D);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->unkE--;
        if (arg0->unkE < 0) {
            if (arg0->layers[0].unk0 == 70.0f) {
                F2_func_005DDF60(arg0);
            } else {
                goto block_13;
            }
        } else {
block_13:
            if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_005DE040(arg0);
            } else if (D_0023BED8 > 0) {
                func_0060E190(arg0, 1, arg0->unkB9D);
                arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), 0x16C);
            }
        }
        break;
    }
    func_005D98E0(arg0, 0);
}


void func_005D57F0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->kind == 0x41) {
            func_005D8D50(arg0, 2, 0.0f);
        } else {
            func_005D8D50(arg0, (arg0->act[3] & 1) + 2, 0.0f);
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                func_005D8060(arg0);
            } else {
                if ((arg0->unkBD8 >= 0x4001) || (arg0->unkBD8 < -0x4000)) {
                    func_005D8060(arg0);
                }
            }
        }
        break;
    }
    func_005D98E0(arg0, 1);
}


void F2_func_005DBF10(Thing *arg0) {
    Vec3 v;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f20;
    f32 var_f22;
    u8 temp_a2;

    u8 *var_v0;

    arg0->unkBA5 = 1;
    temp_a2 = arg0->act[2];
    temp_f20 = 122.0f * arg0->scale[1];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        arg0->parts[0x21] &= 0xFE;
        func_005D8D50(arg0, 0x10, 0.0f);
        func_005A9960(arg0, 8, 1);
        arg0->unkC40 = arg0->unk170;
        break;
    case 1:
        if (arg0->unk174 != 0xFF) {
            var_f22 = arg0->unk170;
        } else {
            var_f22 = arg0->unkC40;
        }
        temp_f21 = FIELD(FIELD(arg0->model, u8 *, 0x828), f32, 0x34);
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] = 0xA;
        } else if (!((temp_f21 - var_f22) <= temp_f20) && (arg0->rot[0] == 0) && (arg0->unk174 != 1)) {
            if (func_005780F0(arg0) != 0) {
                FIELD(&v.x, s64, 0) = (s64)FIELD(&F2_D_0071C638, s64, 0);
                FIELD(&v.x, f32, 8) = (f32)F2_D_0071C638.z;
                arg0->act[2] = 2;
                arg0->parts[0x21] |= 1;
                if (arg0->parts[0x26] != 0xFF) {
                    var_v0 = func_00631920(arg0->parts[0x25], arg0->parts[0x26]);
                } else {
                    var_v0 = func_00631920(arg0->parts[0x23], arg0->parts[0x24]);
                }
                if (var_v0 != NULL) {
                    func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
                    arg0->pos[0] = FIELD(var_v0, f32, 0x38) + v.x;
                    arg0->pos[1] = temp_f21;
                    arg0->pos[2] = FIELD(var_v0, f32, 0x40) + v.z;
                }
                arg0->rot[1] -= 0x8000;
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                temp_f1 = var_f0 * ((temp_f20 - (arg0->pos[1] - var_f22)) / 36.0f);
                FIELD(arg0, f32, 0xD28) = temp_f1;
                if (!(temp_f1 <= 0.0f)) {
                    FIELD(arg0, f32, 0xD28) = 0.0f;
                }
                arg0->unkC82 = 1;
                arg0->unk54A |= 4;
                func_005D8D50(arg0, 0xA, 0.0f);
            } else if (F2_func_005DEE60((s32)arg0, 120.0f) != 0) {
                arg0->act[2] = 3;
                arg0->parts[0x21] |= 1;
                arg0->rot[1] -= 0x8000;
                arg0->pos[1] = temp_f21;
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_2 = (f32)D_0023BF7C;
                } else {
                    var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                temp_f1_2 = var_f0_2 * ((temp_f20 - (temp_f21 - var_f22)) / 36.0f);
                FIELD(arg0, f32, 0xD28) = temp_f1_2;
                if (!(temp_f1_2 <= 0.0f)) {
                    FIELD(arg0, f32, 0xD28) = 0.0f;
                }
                arg0->unkC82 = 1;
                func_005D8D50(arg0, 0xA, 0.0f);
            }
        }
        if (arg0->pos[1] < var_f22) {
            arg0->pos[1] = var_f22;
            return;
        }
        break;
    case 2:
        arg0->unk54A |= 4;
    case 3:
        arg0->pos[1] += FIELD(arg0, f32, 0xD28);
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] = 4;
        }
        break;
    case 4:
        arg0->act[2] = temp_a2 + 1;
        arg0->pos[1] = arg0->unk170;
        func_005D8D50(arg0, 0x11, 0.0f);
        break;
    case 5:
        var_f20 = arg0->unk170;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->pos[1] = var_f20;
            func_005D8650(arg0, 1, 4);
        }
        if (arg0->pos[1] < var_f20) {
block_44:
            arg0->pos[1] = var_f20;
        }
        break;
    case 0xA:
        arg0->act[2] = temp_a2 + 1;
        func_005D8D50(arg0, 0x11, 0.0f);
        break;
    case 0xB:
        var_f20 = arg0->unk170;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->pos[1] = var_f20;
            arg0->parts[0x21] |= 1;
            func_005D8650(arg0, 1, 4);
        }
        if (arg0->pos[1] < var_f20) {
            goto block_44;
        }
        break;
    }
}


void F2_func_005DC3B0(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        func_005D8D50(arg0, 0x12, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
        }
        arg0->rot[1] = arg0->rot[1] + func_006034E0(arg0->unkBD8, 0x71C);
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x12, 1);
        func_005D8D50(arg0, 0x13, 0.0f);
        arg0->rot[1] = arg0->rot[1] + func_006034E0(arg0->unkBD8, 0x71C);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005D8060(arg0);
            return;
        }
        if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
            arg0->unkC94 |= 0x2000;
            func_005D8650(arg0, 2, 2);
            return;
        }
        if (arg0->layers[0].unk0 < 12.0f) {
            arg0->rot[1] = arg0->rot[1] + func_006034E0(arg0->unkBD8, 0x71C);
        }
        break;
    }
}


void F2_func_005DC920(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->parts[0x21] &= 0xFE;
        func_005D8D50(arg0, 0x25, 0.0f);
        func_005A9960(arg0, 0xD1, 1);
        arg0->unk1A8 = *F2_D_00249CB4;
        arg0->unkC = (s16)(0x12 / (s32)D_0023BF7C);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005D8060(arg0);
            return;
        }
        if (func_005780F0(arg0) != 0) {
            arg0->act[2] += 1;
            return;
        }
        if (!(arg0->layers[0].unk0 <= 18.0f)) {
            arg0->unkC--;
            if (arg0->unkC > 0) {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, 0x5B0);
            }
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        func_005D8D50(arg0, 0x26, 0.0f);
        arg0->unkC40 = arg0->unk170;
        break;
    case 3:
        arg0->unkBA5 = 1;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D8060(arg0);
            arg0->unkBA5 = 0;
        }
        break;
    }
}


void func_005D64E0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005D8D50(arg0, arg0->act[3] + 0x17, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D8550(arg0);
        }
        break;
    }
}


void func_005D6640(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005D8D50(arg0, 0x1B, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D8550(arg0);
        }
        break;
    }
}


void func_005D66C0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005D8D50(arg0, 0x1C, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D85E0(arg0);
        }
        break;
    }
}


void F2_func_005DD010(Thing *arg0) {
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005D8D50(arg0, 0x1F, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D85E0(arg0);
        }
        break;
    }
}


void F2_func_005DD0B0(Thing *arg0) {
    s32 var_v1;

    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        switch (arg0->unk520) {
        case 0x1A:
            arg0->rot[1] -= 0x4000;
            break;
        case 0x1E:
            arg0->rot[1] += 0x16C1;
            break;
        case 0x15:
        case 0x16:
            arg0->rot[0] = -arg0->rot[0];
            arg0->rot[1] -= 0x8000;
            break;
        }
        func_005D8D50(arg0, 0x24, 102.0f);
        func_006050D0(arg0);
        if (arg0->unkE < 0) {
            arg0->act[2] = 2;
            arg0->hp = 0;
        }
        var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 30) + 0x1E) / (s32)D_0023BF7C;
block_28:
        arg0->unk12 = (s16)var_v1;
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_005D8650(arg0, 4, 2);
        } else {
            arg0->unk12--;
            if (arg0->unk12 < 0) {
                arg0->act[2] = 3;
                func_005D8D50(arg0, 0x20, 0.0f);
            }
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        arg0->unk12--;
        if (arg0->unk12 < 0) {
            arg0->act[2] = 4;
            func_005D8D50(arg0, 0x20, 0.0f);
        }
        if (*D_0071A074[arg0->set] != 2) {
            if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
                func_005D8650(arg0, 4, 2);
            }
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 3:
    case 4:
        arg0->unkE -= 1;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] -= 2;
            arg0->unk12 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C);
            func_005D8D50(arg0, 0x24, 102.0f);
            break;
        }
        break;
    case 5:
        arg0->act[2] = 2;
        func_005D8D50(arg0, 0x24, 102.0f);
        var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C;
        goto block_28;
        break;
    }
}


void F2_func_005DD3E0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        switch (arg0->unk520) {
        case 0x1A:
            arg0->rot[1] -= 0x4000;
            break;
        case 0x1E:
            arg0->rot[1] += 0x16C1;
            break;
        case 0x15:
        case 0x16:
            arg0->rot[0] = -arg0->rot[0];
            arg0->rot[1] -= 0x8000;
            break;
        }
        func_005D8D50(arg0, 0x21, 0.0f);
        D_00386310[arg0->set] = 0xFF;
        if (arg0->hp <= 0) {
            arg0->hp = arg0->maxHp;
            func_00576690(arg0, 8);
        }
        arg0->unkC2E = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if ((arg0->unkBD8 >= 0x1556) || (arg0->unkBD8 < -0x1555)) {
                func_005D8650(arg0, 1, 7);
                arg0->act[2] = 0;
                arg0->act[3] = 6;
                return;
            }
            func_005D8650(arg0, 1, 6);
        } else {
            break;
        }
        break;
    }
}


void func_005D70D0(Thing *arg0) {
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk520 = -1;
        func_005D8D50(arg0, 0x23, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005D85E0(arg0);
        }
        break;
    }
}


void F2_func_005DDE20(Thing *arg0) {
    u8 *temp_v0;

    arg0->unk54A |= 5;
    arg0->unkBA5 = 1;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        arg0->unkC2E = 0;
        break;
    case 1:
        if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
            temp_v0 = func_00602EA0(arg0->scenario, D_00306590.unk1E, (u16)arg0->unkBAC[9]);
            if (temp_v0 != NULL) {
                arg0->pos[0] = (f32)FIELD(temp_v0, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0, u16, 2);
                arg0->unkC2B = 4;
                FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 4;
                func_00576690(arg0, 0x32);
                func_005D8650(arg0, 5, 3);
                return;
            }
            arg0->act[2] = 0xFF;
        } else {
        }
        break;
    }
}


void F2_func_005DDF60(Thing *arg0) {
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->act[0] = 1;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    if (arg0->unkBE8[0] == 1) {
        if (arg0->unkBE8[1] == 4) {
            arg0->act[1] = 5;
            arg0->act[3] = 0;
        } else {
            goto block_4;
        }
    } else {
block_4:
        if ((((s32)(func_001ADEF0(1) & 0xFFFF) % 10) & 0xFFFF) < 7) {
            arg0->act[1] = 0;
            if ((arg0->unkBE8[0] == 1) && (arg0->unkBE8[1] == 1)) {
                arg0->act[2] = 0xA;
            }
        } else {
            arg0->act[1] = 1;
        }
    }
    func_005D8780(arg0);
    arg0->unkC36 = 1;
}


void F2_func_005DE040(Thing *arg0) {
    if (arg0->unkBD4 < 200.0f) {
        func_005D8060(arg0);
        return;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->act[0] = 1;
    arg0->act[1] = 2;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_005D8780(arg0);
    arg0->unkC36 = 1;
}


void F2_func_005DE0C0(Thing *arg0) {
    f32 temp_f20;
    s64 temp_s1;
    s64 temp_v1;
    s64 temp_v1_2;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    temp_f20 = func_00191A70(arg0->pos[1] - FIELD(temp_s0, f32, 0x3C));
    temp_s1 = (s16)(((func_005796E0(arg0, FIELD(temp_s0, s8, 3)) & 0xFFFF) - FIELD(temp_s0, s16, 0x92)));
    if (!(arg0->unkBD4 < 300.0f) && (func_005765B0(arg0, (DrawObjFull *) temp_s0, 0x2AA8, 500.0f) != 0)) {
        arg0->act[0] = 2;
        goto block_27;
    }
    if (func_005765B0(arg0, (DrawObjFull *) temp_s0, 0x8000, 200.0f) != 0) {
        arg0->act[0] = 2;
        if (arg0->kind == 0x41) {
            arg0->act[1] = 3;
        } else if ((func_00579C60(arg0) != 0) && (arg0->rot[0] == 0) && (temp_f20 < 10.0f) && (temp_v1 = (s16)(temp_s1), ((temp_v1 < 0x4000) != 0)) && (temp_v1 >= -0x3FFF)) {
            arg0->act[1] = 1;
        } else {
            goto block_27;
        }
    } else {
        if (!(arg0->unkBD4 <= 300.0f)) {
            arg0->act[0] = 1;
            arg0->act[1] = 4;
        } else if (!(arg0->unkBD4 <= 200.0f)) {
            arg0->act[0] = 1;
            arg0->act[1] = 3;
        } else if (FIELD(temp_s0, s32, 0xBB8) & 0x8DC8) {
            arg0->act[0] = 1;
            arg0->act[1] = 6;
            arg0->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
        } else {
            arg0->act[0] = 2;
            if (arg0->kind == 0x41) {
                arg0->act[1] = 3;
            } else if ((func_00579C60(arg0) != 0) && (temp_f20 < 10.0f) && (arg0->rot[0] == 0) && (temp_v1_2 = (s16)(temp_s1), ((temp_v1_2 < 0x4000) != 0)) && (temp_v1_2 >= -0x3FFF)) {
                arg0->act[1] = 1;
            } else {
block_27:
                arg0->act[1] = 0;
            }
        }
    }
    if ((arg0->kind == 0x41) && (arg0->act[0] == 2) && (arg0->act[1] == 1)) {
        arg0->act[1] = 3;
    }
}


s32 F2_func_005DEE60(s32 arg0, f32 fparg0) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 sp30[0x10];         /* (what is known: its address is handed on) */

    f32 temp_f0;

    if (fparg0 == 0.0f) {
        return 0;
    }
    temp_f0 = func_00191690((const f32 *)(arg0 + 0xC0));
    if (temp_f0 <= 0.0f) {
        return 0;
    }
    func_003405D0(fparg0 / temp_f0, sp30, (const f32 *)(arg0 + 0xC0));
    func_003404F0((f32 *)sp30, (const f32 *)sp30, (const f32 *)(arg0 + 0x38));
    return func_00549860((const f32 *)(arg0 + 0x38), sp30, 0x2FFFF, 0, sp3C) != 0;
}


void F2_func_005E04D0(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0) {
    s32 var_a1;

    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        if (arg2 == 4) {
            func_001B7410(arg1, 2, 0);
        } else {
            func_001B7410(arg1, (s8)(s8)arg2, 0);
        }
        if (arg2 == 2) {
            var_a1 = 4;
        } else if (arg2 == 1) {
            var_a1 = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
        } else {
            var_a1 = func_001ADEF0(1) & 0xFFFF & 1;
        }
        func_001B79B0((Thing *) arg1, var_a1, 0);
    }
}


void F2_func_005E48F0(u8 *arg0) {
    if ((s32)D_00306590.unk1A >= 0x15) {
        if ((s32)D_00306590.unk1A >= 0x18) {
            return;
        }
        if (D_0048AD90[(s32)D_00306590.unk1C >> 5] & (1 << (D_00306590.unk1C & 0x1F))) {
            FIELD(arg0, s8, 1) = 0;
        }
    }
}


void F2_func_005E4B60(Thing *arg0) {
    s32 var_v0;
    s32 temp_a0;

    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unkBA5 = 0;
    arg0->unkC82 = 0;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if ((arg0->unk13F != 0) && (F2_func_005E9250(arg0) != 0)) {
        F2_func_005E9140(arg0);
        func_00576690(arg0, 2);
    }
    arg0->unkC29 = arg0->unkBA3;
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    arg0->unkC94 &= ~0x908;
    F2_func_005EA0C0(arg0);
    ((s32 (*)())FIELD((F2_D_0071CC50 + (arg0->act[0] * 4)), s32, 0))(arg0);
    if (arg0->visible == 1) {
        func_005516D0((DrawObjFull *) arg0);
    }
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_0071CD30, &arg0->padCD0[8]);
    F2_func_005E96C0(arg0);
    func_00576690(arg0, (s32) arg0->unkC36);
    func_00576A70(arg0, 0);
    temp_a0 = arg0->act[0];
    if ((temp_a0 != 0) && ((temp_a0 != 5) || (arg0->act[1] != 1)) && (D_00306590.unk1C != FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0))) {
        arg0->act[0] = 5;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    }
}


void F2_func_005E4D50(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a5;
    u8 temp_v0;

    u8 *temp_a3;

    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0xD5A) = 0x3C;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    FIELD(arg0, s16, 0xC4C) = 0;
    FIELD(arg0, s8, 0xBBD) = 1;
    temp_a5 = FIELD(arg0, s32, 0xCB0) | 0x201;
    FIELD(arg0, s32, 0xCB0) = temp_a5;
    FIELD(arg0, s8, 0xD3D) = 0;
    FIELD(arg0, s8, 0xCB6) = 0xFF;
    FIELD(arg0, s8, 0xCB7) = 0xFF;
    FIELD(arg0, s32, 0x190) = 0x20FFFF;
    FIELD(arg0, s32, 0x194) = 0;
    FIELD(arg0, s32, 0x1A8) = (s32)F2_D_00249AF8;
    FIELD(arg0, u8 *, 0x1D8) = (u8 *) *F2_D_00249AFC;
    temp_a3 = FIELD(F2_D_007350F4, u8 *, 0);
    FIELD(arg0, f32, 0xC8C) = (f32)FIELD(temp_a3, f32, 0);
    FIELD(arg0, f32, 0xC90) = (f32)FIELD(temp_a3, f32, 4);
    FIELD(arg0, f32, 0xC94) = (f32)FIELD(temp_a3, f32, 8);
    FIELD(arg0, f32, 0xC98) = (f32)FIELD(temp_a3, f32, 0xC);
    FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
    FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
    FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
    FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
    FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
    FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
    FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
    FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
    FIELD(arg0, s8, 0x54D) = 2;
    FIELD(arg0, s8, 0x54E) = 0x1B;
    FIELD(arg0, s8, 0xD29) = 3;
    FIELD(arg0, s8, 0xD3B) = 0xA;
    F2_func_005E9C10(arg0);
    FIELD(arg0, s8, 0xD00) = 0;
    FIELD(arg0, s8, 0xD14) = 0;
    memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4);
    memset((u8 *)(u8 *)arg0 + 0xC, 0, 8);
    F2_func_005EA0B0(arg0);
    temp_a0 = FIELD(arg0, u8, 0xBB0) * 0x60;
    if (D_00306590.unk1C != FIELD((D_0071A052 + temp_a0), u8, 0)) {
        F2_func_005E94F0(arg0, 0, 0);
        FIELD(arg0, s8, 8) = 5;
        FIELD(arg0, u8, 9) = 1;
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 1) = 0;
        return;
    }
    if (FIELD((D_0071A075 + temp_a0), u8, 0) & 3) {
        F2_func_005E94F0(arg0, F2_D_0024B100[FIELD(arg0, u8, 0xBB6)], 0);
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, u8, 9) = (u8)FIELD(arg0, u8, 0xBB6);
        FIELD(arg0, s8, 0xA) = 3;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s16, 0x540) = 0;
        return;
    }
    temp_v0 = FIELD(arg0, u8, 0xC48);
    if (temp_v0 != 0) {
        F2_func_005E94F0(arg0, F2_D_0024B108[temp_v0 & 0xFF], 0);
        FIELD(arg0, s8, 8) = 5;
        FIELD(arg0, u8, 9) = (u8)FIELD(arg0, u8, 0xC48);
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 1) = 0;
        FIELD(arg0, s8, 0xC9E) = 1;
        if (FIELD(arg0, u8, 9) == 3) {
            FIELD(arg0, s8, 0x54F) = 0;
        }
    } else {
        F2_func_005E94F0(arg0, 0, 0);
        FIELD(arg0, s8, 0xBBB) = 0;
        FIELD(arg0, s8, 8) = 1;
        FIELD(arg0, u8, 9) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xBBD) = 0;
        F2_func_005E9140(arg0);
        FIELD(arg0, s8, 0xC54) = 1;
    }
}


void F2_func_005E5020(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x1B);
    ((s16 (*)(Thing *)) F2_D_0071CC80[arg0->act[1]])(arg0);
}


void F2_func_005E5080(Thing *arg0) {
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkE = func_00603480();
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                F2_func_005E8D90(arg0);
                return;
            }
        } else {
            if (func_00604000(arg0, 0xFA) != 0) {
                arg0->act[2] += 1;
                arg0->unkC = func_006033A0(arg0->unkC86);
            }
        }
        break;
    case 2:
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_005E8E70(arg0);
            } else {
                arg0->act[2] = 1;
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005E5490(Thing *arg0) {
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC = 0x1E;
        arg0->unk10 = 0x3C;
        func_0060E2D0(arg0, 0);
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0(arg0);
        F2_func_005E9C10(arg0);
        break;
    case 1:
        if (arg0->unkC != 0) {
            arg0->unkC--;
            if (arg0->unkC <= 0) {
                arg0->unkC = 0;
            }
            goto block_10;
        }
        if (F2_func_005E9800(arg0) != 0) {
            F2_func_005E9C10(arg0);
            return;
        }
block_10:
        func_0060E2D0(arg0, 1);
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDC);
        func_0055C030(arg0, 1.0f);
        F2_func_005E9C40(arg0, 1);
        if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
            F2_func_005E8D90(arg0);
            return;
        }
        if (F2_func_005E9FC0(arg0) == 0) {
            if (arg0->unk10 <= 0) {
                if (!(arg0->unkBD4 < 300.0f)) {
                    F2_func_005E90D0(arg0, 1, 4);
                    return;
                }
            } else {
                arg0->unk10--;
            }
        } else {
        }
        break;
    }
}


void F2_func_005E5620(Thing *arg0) {
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC = 0x1E;
        arg0->unkE = 0x3C;
        func_0060E2D0(arg0, 0);
        F2_func_005E94F0(arg0, 2, 0);
        func_0055C4E0(arg0);
        F2_func_005E9C10(arg0);
        break;
    case 1:
        if (arg0->unkE > 0) {
            arg0->unkE--;
        }
        if (arg0->unkC != 0) {
            arg0->unkC--;
            if (arg0->unkC <= 0) {
                arg0->unkC = 0;
            }
            func_0060E2D0(arg0, 1);
            func_00679ED0(arg0, arg0->unkC44, arg0->unkBDC);
            func_0055C030(arg0, 1.0f);
            F2_func_005E9C40(arg0, 1);
            if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
                F2_func_005E8D90(arg0);
                return;
            }
            if ((F2_func_005E9FC0(arg0) == 0) && (arg0->unkBD4 <= 100.0f)) {
                F2_func_005E90D0(arg0, 1, 3);
            }
            return;
        }
        if (F2_func_005E9800(arg0) != 0) {
            F2_func_005E9C10(arg0);
            return;
        }
        func_0060E2D0(arg0, 1);
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDC);
        func_0055C030(arg0, 1.0f);
        F2_func_005E9C40(arg0, 1);
        if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
            F2_func_005E8D90(arg0);
            return;
        }
        if ((F2_func_005E9FC0(arg0) == 0) && (arg0->unkBD4 <= 100.0f)) {
            F2_func_005E90D0(arg0, 1, 3);
        }
        break;
    }
}


void F2_func_005E6450(Thing *arg0) {
    u8 frame[0x60];
    f32 temp_f1;
    u8 temp_a1;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    FIELD((frame + 0x50), s64, 0) = (s64)FIELD(F2_D_0071CD60, s64, 0);
    FIELD((frame + 0x50), f32, 8) = (f32)FIELD(F2_D_0071CD60, f32, 8);
    FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0071CD70, s64, 0);
    FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0071CD70, f32, 8);
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unk10 = arg0->unkBD8 + arg0->rot[1];
        arg0->parts[0x21] &= 0xFE;
        FIELD((frame + 0x30), s64, 0) = (s64)FIELD((frame + 0x50), s64, 0);
        FIELD((frame + 0x30), f32, 8) = (f32)FIELD((frame + 0x50), f32, 8);
        func_00191590((f32 *)(frame + 0x30), (F2_D_0024928C * (f32)FIELD(temp_s0, u16, 0x92)) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unkC44), (const f32 *)((u8 *)temp_s0 + 0x38), (const f32 *)((Vec3 *) (frame + 0x30)));
        arg0->unk10 = (s16)FIELD(temp_s0, u16, 0x92) - 0x8000;
        F2_func_005E94F0(arg0, 9, 0);
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 6.0f)) {
            var_v0 = temp_a1 + 1;
            if (temp_f1 <= 230.0f) {
                if (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xA00) != 0) {
                    var_v0 = arg0->act[2] + 1;
                    goto block_9;
                }
            } else {
block_9:
                arg0->act[2] = var_v0;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005E90D0(arg0, 1, 2);
        }
        F2_func_00615DB0(arg0, arg0->unkC44, (frame + 0x40), 0x40A00000);
        break;
    }
}


void F2_func_005E6690(Thing *arg0) {
    *(D_0071A075 + (arg0->set * 0x60)) &= 0xEF;
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_006057B0(arg0, arg0->unkC24);
        F2_func_005E94F0(arg0, 0xA, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp <= 0) {
                F2_func_005E90D0(arg0, 4, 0);
                return;
            }
            if (func_00605BB0(arg0, 0x1B) != 0) {
                F2_func_005E8EF0(arg0);
                return;
            }
            F2_func_005E8D90(arg0);
        } else {
        }
        break;
    }
}


void F2_func_005E6790(Thing *arg0) {
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_006057B0(arg0, arg0->unkC24);
        if (arg0->unkB1F == 0) {
            F2_func_005E94F0(arg0, 0xB, 0);
            return;
        }
        F2_func_005E94F0(arg0, 0xC, 0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp <= 0) {
                F2_func_005E90D0(arg0, 4, 0);
                return;
            }
            if (func_00605BB0(arg0, 0x1B) != 0) {
                F2_func_005E8EF0(arg0);
                return;
            }
            F2_func_005E8D90(arg0);
        } else {
        }
        break;
    }
}


void F2_func_005E6890(s32 a0) {
    F2_func_005E6790((Thing *) a0);
}


void F2_func_005E6C50(u8 *arg0) {
    ((void (*)(void *)) F2_D_0071CDE0[FIELD(arg0, u8, 0xA)])(arg0);
    FIELD(arg0, s16, 0x546) = 0xF;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x200);
    FIELD(arg0, s8, 0xBBD) = 0;
}


void F2_func_005E6CB0(Thing *arg0) {
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (arg0->unkE <= 0) {
        if (*D_0071A074[arg0->set] == 1) {
            F2_func_005E90D0(arg0, 4, 4);
            return;
        }
        F2_func_005E90D0(arg0, 4, 5);
    }
}


void F2_func_005E73F0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
}


void F2_func_005E7400(u8 *arg0) {
    ((void (*)(void *)) F2_D_0071CD00[FIELD(arg0, u8, 9)])(arg0);
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x100);
}


void F2_func_005E7450(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 0x1F;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 8);
}


void F2_func_005E7820(Thing *arg0) {
    arg0->unk54A = 4;
    arg0->unkC82 = 1;
    if (func_00679E60(arg0, (s16)(s16)(arg0->unkAC8 - arg0->rot[1]), 0x800) != 0) {
        arg0->act[2] += 1;
    }
    F2_func_00615DB0(arg0, arg0->unkABC, F2_D_0071CD50, 0x40A00000);
    func_0055C030(arg0, 1.0f);
}


void F2_func_005E7B80(Thing *arg0) {
    u8 frame[0x30];


    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (arg0->unkE <= 0) {
        if (func_005519C0(arg0->unkAD0, (frame + 0x2F), (frame + 0x2E), (frame + 0x2D)) == 0) {
            F2_func_005E90D0(arg0, 5, 1);
            return;
        }
        if (FIELD(frame, u8, 0x2F) == 0) {
            F2_func_005E8D90(arg0);
            return;
        }
        F2_func_005E9730(arg0, (s64)FIELD(frame, u8, 0x2E), arg0->unkAD0);
    }
}


void func_005DD260(Thing *t) {
    u8 frame[0x30];

    s8 var_v0;

    FIELD(frame, f32, 0x2C) = D_0023AB38;
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] == 2) {
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            var_v0 = 1;
        } else {
            var_v0 = 3;
        }
    } else {
        var_v0 = FIELD(((func_001ADEF0(1) & 0xFFFF & 3) + (s32)frame), s8, 0x2C);
    }
    t->act[1] = (u8)var_v0;
    func_005DD730(t);
    t->unkC36 = 1;
}

#endif

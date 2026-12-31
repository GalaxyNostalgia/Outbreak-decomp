#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "leech.h"
#include "thanatos.h"

DrawObjFull *func_00634C00(s32 id);
DrawObjFull *func_00634F10(DrawObjFull *o, s32 test, f32 range);
DrawObjFull *func_006350A0(DrawObjFull *o);
ItemObj *func_00560E80(s32 id, s32 a);
extern Vec3 D_006D79B0;
extern f32 D_00239D30;
extern f32 F2_D_00726F9C[];
extern s16 D_0023BF0C;
extern u16 D_00389688[];
extern u8 D_0023A910[];
extern u8 D_00389742;
extern u8 D_00389745;
extern u8 D_00395720[];
extern u8 D_00476968[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
f32 func_00636540(void);
s32 F2_func_00638E50(u8 *arg0);
s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_005609F0(ItemObj *o);
s32 func_00582220(u8 i, DrawObjFull *o);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C0E20(DrawObjFull *o, u8 item);
s32 func_005C0F30(DrawObjFull *o, u8 what);
s32 func_005C2470(DrawObjFull *o, u8 *slot);
s32 func_00619760(DrawObjFull *o, u8 i);
s32 func_006332D0(DrawObjFull *o);
s8 func_005C1270(u8 i, DrawObjFull *o, DrawObjFull *to, s32 a);
u8 func_00637150(DrawObjFull *o);
void F2_func_005B3B70(u8 *arg0, u8 *arg1);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018FAD0(f32 a, f32 *m);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_00565790(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_005659F0(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void func_00565AD0(s32 frame, DrawObjFull *o, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_0058AF00(DrawObjFull *o, f32 speed);
void func_0058BA20(DrawObjFull *o, f32 speed);
void func_005A8590(void *t);
void func_005C15E0(DrawObjFull *p);
void func_005C4260(void);
void func_00635920(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);

s32 func_005C2470(DrawObjFull *o, u8 *slot) {
    u8 frame[0x50];
    DrawObjFull *var_s0;
    s64 temp_v1;
    s64 temp_v1_2;
    s32 var_v0;

    var_s0 = o;
    if (func_00583EA0(*slot, 4) == 0) {
        D_00389745 = 1;
    }
    if (o->unkBA0 & 8) {
        if (D_00389745 == 0) {
            if (D_00389742 != 0) {
                goto block_6;
            }
            goto block_7;
        }
block_6:
        return 1;
    }
block_7:
    if (D_00389745 != 1) {
        if (D_00389745 != 0) {
            goto block_47;
        }
        if (D_00389742 != 0) {
            if (D_00389742 != 1) {
block_47:
                return 0;
            }
            if (func_005C0F30(o, 9U) != 0) {
                return 1;
            }
            o->unkC7F = *slot;
            if (o->act[0] == 1) {
                if (o->act[1] == 0x98) {
                    var_s0 = func_006350A0(o);
                    if (var_s0 == NULL) {
                        return 1;
                    }
                    goto block_23;
                }
                goto block_20;
            }
block_20:
            o->act[0] = 1;
            o->act[1] = 0x21;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1U);
            var_s0 = func_00634F10(o, 2, 100.0f);
            if (var_s0 != NULL) {
                func_00346DE0(o, var_s0, (Rot4 *)(frame + 0x48));
                o->unkC = (D_00306590.unkC == 0) ? 0xA : 5;
                o->unkC4E = (s16) ((s64) ((s16)(((u16) FIELD(frame, Rot4, 0x48).v[1] - (u16) o->unk92))) / (s16) o->unkC);
                goto block_23;
            }
            o->unkC4E = 0;
            o->unkC = 0;
            return 1;
        }
block_23:
        temp_v1 = (s8)(func_005C1270(*slot, o, var_s0, 1));
        if (temp_v1 != 2) {
            if (temp_v1 != 1) {
                if (temp_v1 != 0) {

                }
            } else if (func_001AF540(o) == 1) {
                var_v0 = *D_00389688 + 1;
                goto block_31;
            }
        } else {
            *slot = 0;
            func_005C15E0(o);
            if (func_001AF540(o) == 1) {
                var_v0 = *D_00389688 + 1;
block_31:
                D_00389688[0] = var_v0;
            }
        }
        return 1;
    }
    o->unkC82 = *slot;
    o->unkC7F = *slot;
    if (func_00582220(o->unkC7F, o) != 0) {
        if (func_005C0E20(o, 0) != 0) {
            return 1;
        }
        if ((func_00619760(o, o->unkC7F) != 0) && (func_001AF540(o) == 1)) {
            func_005C4260();
        }
        goto block_40;
    }
block_40:
    temp_v1_2 = (s8)(func_005C1270(*slot, o, o, 1));
    if (temp_v1_2 != 2) {
        if (temp_v1_2 != 1) {
            if (temp_v1_2 != 0) {

            }
        }
    } else {
        *slot = 0;
        func_005C15E0(o);
    }
    return 1;
}


void func_0064C620(DrawObjFull *o, u8 kind) {
    u8 frame[0x90];
    DrawObjFull *var_s1;
    s16 var_v1;
    s16 var_v1_2;
    s32 *var_a1;
    s32 temp_a0_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    u32 temp_a0_2;

    u8 *var_a2;

    var_s2 = 4;
    if ((func_001AF510() != 0) && (D_0048BF60.unk28 == 0)) {
        switch (o->type) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return;
            }
block_10:
            if (!(o->unkBA0 & 0x200) && (temp_a0_2 = kind & 0xFF, ((u16)D_0023BF0C != temp_a0_2))) {
                FIELD(frame, s8, 0x53) = 0;
                FIELD(frame, s8, 0x52) = 0;
                switch (temp_a0_2) {
                    return;
                case 1:
                    var_s2 = 4;
                    if (func_006332D0(o) != 0) {
                        var_v0 = o->unkBA0 | 0x20000;
                    } else {
                        var_v0 = o->unkBA0 & 0xFFFDFFFF;
                    }
                    o->unkBA0 = var_v0;
                    temp_v1 = o->unkBA0;
                    if (temp_v1 & 0x20000) {
                        if (F2_func_00638E50((u8 *) o) != 0) {
                            var_v0_2 = o->unkBA0 | 0x40000;
                        } else {
                            var_v0_2 = o->unkBA0 & 0xFFFBFFFF;
                        }
                    } else {
                        var_v0_2 = temp_v1 & 0xFFFBFFFF;
                    }
                    o->unkBA0 = var_v0_2;
                    if (func_001AF500() == 1) {
                        FIELD(o, u8, 0xBD3) = F2_func_0063C250(o, FIELD(((u8 *)F2_D_00726F9C + ((u16)o->unkCA8 * 0x44)), f32, 0));
                    }
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0x2C;
                    FIELD(frame, u8, 0x54) = o->act[0];
                    FIELD(frame, u8, 0x55) = o->act[1];
                    FIELD(frame, u8, 0x56) = o->act[2];
                    FIELD(frame, u8, 0x57) = o->act[3];
                    FIELD(frame, s16, 0x58) = (s16)(s32)o->unk38[0];
                    FIELD(frame, f32, 0x5C) = o->unk38[1];
                    FIELD(frame, s16, 0x5A) = (s16)(s32)o->unk38[2];
                    FIELD(frame, s16, 0x60) = o->unk92;
                    FIELD(frame, s16, 0x62) = o->unk544;
                    FIELD(frame, s32, 0x64) = o->unkBA0;
                    FIELD(frame, s8, 0x68) = (s8)o->unk1E2;
                    FIELD(frame, u8, 0x69) = func_00637150(0);
                    FIELD(frame, u8, 0x6A) = o->unkC7C;
                    FIELD(frame, u8, 0x6B) = o->unkC7F;
                    FIELD(frame, u8, 0x6C) = o->unkC80[0];
                    FIELD(frame, u8, 0x6D) = o->unkCB0;
                    FIELD(frame, s16, 0x6E) = o->unkBC8;
                    FIELD(frame, u8, 0x70) = o->unkCDC;
                    FIELD(frame, u8, 0x72) = o->unkCAA[0];
                    FIELD(frame, u8, 0x73) = o->unkCAA[1];
                    FIELD(frame, u8, 0x75) = FIELD(o, u8, 0xBD3);
                    if (o->unkBA4 & 0x20000000) {
                        FIELD(frame, u8, 0x74) = 1;
                    } else {
                        FIELD(frame, u8, 0x74) = 0;
                    }
                    var_v1 = kind & 0xFF;
                    if (o->type == 1) {
                        FIELD(frame, u8, 0x71) = (u8)o->unkBB4;
                        var_v1 = kind & 0xFF;
                    }
                    D_0023BF0C = var_v1;
                default:
block_75:
                    switch (o->type) {
                    case 0:
                        func_001AF000(o->kind + 1, (frame + 0x50), 0, var_s2);
                        return;
                    case 1:
                        func_001AF000(func_001AF440((s32)D_00306590.unk1C) + 1, (frame + 0x50), 0, var_s2);
                        break;
                    }
                    break;
                case 2:
                    var_s2 = 2;
                    if (func_006332D0(o) != 0) {
                        var_v0_3 = o->unkBA0 | 0x20000;
                    } else {
                        var_v0_3 = o->unkBA0 & 0xFFFDFFFF;
                    }
                    o->unkBA0 = var_v0_3;
                    temp_v1_2 = o->unkBA0;
                    if (temp_v1_2 & 0x20000) {
                        if (F2_func_00638E50((u8 *) o) != 0) {
                            var_v0_4 = o->unkBA0 | 0x40000;
                        } else {
                            var_v0_4 = o->unkBA0 & 0xFFFBFFFF;
                        }
                    } else {
                        var_v0_4 = temp_v1_2 & 0xFFFBFFFF;
                    }
                    o->unkBA0 = var_v0_4;
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0x14;
                    FIELD(frame, u8, 0x54) = o->unkBA0;
                    FIELD(frame, s16, 0x58) = (s16)(s32)o->unk38[0];
                    FIELD(frame, f32, 0x5C) = o->unk38[1];
                    FIELD(frame, s16, 0x5A) = (s16)(s32)o->unk38[2];
                    FIELD(frame, s16, 0x60) = o->unk92;
                    FIELD(frame, s16, 0x62) = func_00637150(0);
                    goto block_75;
                case 3:
                    FIELD(frame, u8, 0x50) = kind;
                    var_s2 = 4;
                    var_a2 = &o->unkAB8;
                    FIELD(frame, s8, 0x51) = 0x20;
                    var_a1 = (s32 *)(frame + 0x54);
                    var_a0 = 7;
                    do {
                        var_a0 -= 1;
                        *var_a1 = FIELD(var_a2, s32, 0);
                        var_a2 += 4;
                        var_a1 = (s32 *)((u8 *)var_a1 + 4);
                    } while (var_a0 > 0);
                    goto block_75;
                case 4:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 8;
                    var_s2 = 4;
                    FIELD((frame + 0x54), u8, 0) = (u8)o->unkC78;
                    FIELD((frame + 0x54), u8, 1) = (u8)o->unkC79;
                    FIELD((frame + 0x54), u8, 2) = (u8)o->unkC7A;
                    FIELD((frame + 0x54), u8, 3) = (u8)o->unkC7B;
                    goto block_75;
                case 5:
                    temp_a0_4 = o->unkBA0;
                    var_s2 = 4;
                    o->unkBA0 = temp_a0_4 & 0xFFF9FFFF;
                    FIELD(frame, s8, 0x51) = 0x38;
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, u8, 0x54) = o->act[0];
                    FIELD(frame, u8, 0x55) = o->act[1];
                    FIELD(frame, u8, 0x56) = o->act[2];
                    FIELD(frame, u8, 0x57) = o->act[3];
                    FIELD(frame, s16, 0x58) = (s16)(s32)o->unk38[0];
                    FIELD(frame, f32, 0x5C) = o->unk38[1];
                    FIELD(frame, s16, 0x5A) = (s16)(s32)o->unk38[2];
                    FIELD(frame, s16, 0x60) = o->unk92;
                    FIELD(frame, s16, 0x62) = o->unk544;
                    FIELD(frame, s32, 0x64) = o->unkBA0;
                    FIELD(frame, s8, 0x68) = (s8)o->unk1E2;
                    FIELD(frame, u8, 0x6A) = o->unkF4[0x54];
                    FIELD(frame, u8, 0x6B) = o->unkF4[0x55];
                    FIELD(frame, u8, 0x6C) = o->unkF4[0x56];
                    FIELD(frame, u8, 0x6D) = o->unkF4[0x57];
                    FIELD(frame, s16, 0x6E) = o->unkF4[0x4C];
                    FIELD(frame, s8, 0x6F) = o->unkF4[0x4A];
                    FIELD(frame, u8, 0x70) = o->unkF4[0x58];
                    FIELD(frame, u8, 0x71) = o->unkF4[0x4D];
                    FIELD(frame, u8, 0x74) = o->unkF4[0x4E];
                    FIELD(frame, u8, 0x72) = o->unkF4[0x4F];
                    FIELD(frame, u8, 0x73) = func_00637150((DrawObjFull *) temp_a0_4);
                    FIELD((frame + 0x78), f32, 0) = (f32)FIELD(o, f32, 0x12C);
                    FIELD((frame + 0x78), f32, 4) = (f32)FIELD(o, f32, 0x130);
                    FIELD((frame + 0x78), f32, 8) = (f32)FIELD(o, f32, 0x134);
                    FIELD(frame, s32, 0x84) = FIELD(o, s32, 0x11C);
                    var_v1_2 = kind & 0xFF;
                    if (o->type == 1) {
                        FIELD(frame, u8, 0x69) = (u8)o->unkBB4;
                        var_v1_2 = kind & 0xFF;
                    }
                    D_0023BF0C = var_v1_2;
                    goto block_75;
                case 6:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 8;
                    var_s2 = 4;
                    FIELD(frame, u8, 0x54) = o->unkC7C;
                    FIELD(frame, u8, 0x55) = o->unkFB0[0xA];
                    goto block_75;
                case 7:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0xC;
                    var_s2 = 4;
                    FIELD(frame, u8, 0x54) = o->unkD92;
                    FIELD(frame, u8, 0x56) = o->unkDA2;
                    FIELD(frame, u8, 0x57) = o->unkDA3;
                    FIELD(frame, s16, 0x58) = o->unkDA4;
                    FIELD(frame, s8, 0x59) = o->unkDA5;
                    FIELD(frame, s16, 0x5A) = o->unkC7F;
                    if (func_001AF4D0() == 1) {
                        if (o->unkD92 & 1) {
                            if (o->unkDA3 != 0) {
                                FIELD((D_00476968 + ((o->unkDA3 & 0xFF) * 0x1100)), s8, 0) = 2;
                                FIELD((F2_D_0047B8B9 + (o->unkDA3 * 0x1100)), s8, 0) = 0;
                                FIELD((F2_D_0047B8BA + (o->unkDA3 * 0x1100)), u8, 0) = o->unkC7A;
                            }
                        }
                        if (o->unkD92 & 4) {
                            if (o->unkDA4 != 0) {
                                FIELD((D_00476968 + ((o->unkDA4 & 0xFF) * 0x1100)), s8, 0) = 2;
                                FIELD((F2_D_0047B8B9 + (o->unkDA4 * 0x1100)), s8, 0) = 1;
                            }
                        }
                        if (o->unkD92 & 0x100) {
                            if (o->unkDA4 != 0) {
                                FIELD((D_00476968 + ((o->unkDA4 & 0xFF) * 0x1100)), s8, 0) = 2;
                                FIELD((F2_D_0047B8B9 + (o->unkDA4 * 0x1100)), s8, 0) = 0;
                                FIELD((F2_D_0047B8BA + (o->unkDA4 * 0x1100)), u8, 0) = o->unkC7A;
                            }
                        }
                    }
                    goto block_75;
                case 8:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0xC;
                    var_s2 = 4;
                    FIELD((frame + 0x54), u16, 0) = (u16)FIELD(o, s16, 0xC74);
                    FIELD((frame + 0x54), s16, 2) = (s16)o->unkC66;
                    FIELD((frame + 0x54), s16, 4) = (s16)FIELD(o, s16, 0xC78);
                    FIELD((frame + 0x54), s16, 6) = (s16)FIELD(o, s16, 0xC7A);
                    if (func_001AF4D0() == 1) {
                        switch (((s32)((u16)FIELD(frame, u8, 0x56) & 0x8000) >> 0xF)) {
                        case 0:
                            var_s1 = &D_00476DD0[(u16)FIELD(frame, u8, 0x56) & 0x7FFF];
                            break;
                        case 1:
                            var_s1 = func_00634C00((u16)FIELD(frame, u8, 0x56) & 0x7FFF);
                            break;
                        }
                        if (var_s1 != NULL) {
                            FIELD(var_s1, s16, 0xC74) = (s16)FIELD((frame + 0x54), u16, 0);
                            var_s1->unkC66 = (s16)FIELD((frame + 0x54), s16, 2);
                            FIELD(var_s1, s16, 0xC78) = (s16)FIELD((frame + 0x54), s16, 4);
                            FIELD(var_s1, s16, 0xC7A) = (s16)FIELD((frame + 0x54), s16, 6);
                            var_s1->unkC66 = (s16)o->kind;
                            goto block_75;
                        }
                    } else {
                        goto block_75;
                    }
                    break;
                case 9:
                    FIELD(frame, s8, 0x51) = 8;
                    FIELD(frame, u8, 0x50) = kind;
                    var_s2 = 4;
                    FIELD(frame, u8, 0x54) = o->unkCB0;
                    FIELD(frame, u8, 0x55) = FIELD(((u8 *)&D_00395720 + 0x16 + (o->unkCB0 << 6)), s8, 0);
                    FIELD(frame, u8, 0x56) = FIELD(((u8 *)&D_00395720 + 0x17 + (o->unkCB0 << 6)), s8, 0);
                    FIELD(frame, u8, 0x57) = FIELD(((u8 *)&D_00395720 + 0x1B + (o->unkCB0 << 6)), u8, 0);
                    goto block_75;
                case 0xA:
                    var_s2 = 4;
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0xC;
                    FIELD(frame, u8, 0x54) = o->unkCAA[0];
                    FIELD(frame, u8, 0x55) = o->unkCAA[1];
                    func_0018D630((s8 *)(frame + 0x56), (s8 *) o->unkC84, 4);
                    goto block_75;
                case 0xB:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0x14;
                    var_s2 = 4;
                    FIELD(frame, u8, 0x54) = FIELD(o, s32, 0xDC4);
                    FIELD(frame, s16, 0x58) = o->unkDC2;
                    FIELD(frame, s16, 0x5A) = (s16)o->unkDC7;
                    FIELD(frame, s16, 0x60) = (s32)(u8)o->unkDC1;
                    FIELD(frame, f32, 0x5C) = o->unkDC0;
                    FIELD(frame, s8, 0x5E) = o->talkCmd;
                    FIELD(frame, s8, 0x5F) = (s8)FIELD(o, s32, 0xDE4);
                    FIELD(frame, s32, 0x5D) = (func_00636540() < 90.0f) ? 0 : 1;
                    FIELD(o, s32, 0xDC8) = (s32)FIELD(frame, s32, 0x5D);
                    goto block_75;
                case 0xC:
                    var_s2 = 4;
                    FIELD(frame, s8, 0x51) = 8;
                    FIELD(frame, u8, 0x50) = kind;
                    func_0018D630((s8 *) (frame + 0x54), (s8 *) o->unkC84, 4);
                    goto block_75;
                    return;
                case 0xE:
                    FIELD(frame, u8, 0x50) = kind;
                    FIELD(frame, s8, 0x51) = 0xC;
                    var_s2 = 4;
                    FIELD(frame, u8, 0x54) = o->unkBA0;
                    FIELD(frame, s16, 0x58) = o->unk544;
                    goto block_75;
                case 0xF:
                    var_s2 = 4;
                    FIELD(frame, s8, 0x51) = 8;
                    FIELD(frame, u8, 0x50) = kind;
                    func_0018D630((s8 *) (frame + 0x54), (s8 *) &o->unkC88[1], 4);
                    goto block_75;
                }
            }
            break;
        case 1:
            if (!(o->unkBA0 & 0x80000)) {
                return;
            }
            goto block_10;
        }
    }
}

#endif

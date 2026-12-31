#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemykind.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

DrawObjFull *func_006350A0(DrawObjFull *o);
Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at);
extern Vec3 D_006FC1F8;
extern Vec3 D_006FD168;
extern f32 D_00239E60;
extern f32 D_006F4DC8[];
extern s8 D_0023B060[8];
extern u16 D_0038968C[];
extern u8 D_003614F7[];
extern u8 D_006DC320[];
extern u8 D_006E78FC[];
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_005C0E20(DrawObjFull *o, u8 item);
s32 func_005C1060(DrawObjFull *p);
s32 func_00635970(DrawObjFull *o);
s32 func_00636E80(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_006527B0(u16 model);
s32 func_0068B130(Npc *n, DrawObjFull *p);
s32 func_00698470(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 far);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
void func_001AF240(s32 player);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00565790(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_0058B200(DrawObjFull *o, f32 speed);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005B95C0(f32 *pos, f32 *size, s32 kind);
void func_005BBC40(DrawObjFull *o, f32 speed);
void func_005DE350(Thing *t);
void func_005FCD50(DrawObjFull *o);
void func_00633D00(DrawObjFull *o, u8 a, s32 n);
void func_00635920(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_0063F5D0(DrawObjFull *o);
void func_0063F820(DrawObjFull *o);
void func_0066C210(Thing *t);
void func_00677260(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_00694850(Thing *t);
void func_00697930(Thing *t, u8 act, u8 step);
void func_00698060(Thing *t, s32 motion, f32 start);
void func_0069E1B0(Thing *t);
void func_0069F120(Thing *t);
void func_006A11E0(Thing *t, s32 motion, f32 start);

void func_005FCD50(DrawObjFull *o) {
    DrawObjFull *temp_s0 = func_006350A0(o);

    o->unk54A |= 0x1C;
    o->unk548 &= ~1;
    if ((o->unkBA0 & 8) && (o->unkBA0 = o->unkBA0 & ~8, o->unkB9B = 2, o->unkB9C = 2, (o->unk544 == 0))) {
        func_0062E5B0(o, (s32)((s16)((((s32)(func_001ADEF0(1) & 0xFFFF) % 10) + 0xA))), 1);
        if (func_001AF540(o) == 1) {
            *D_0038968C += 1;
            if ((temp_s0 != NULL) && (temp_s0->type == 0)) {
                func_0034B7D0(0xE, (((o->unkB98 & 0xF) << 0xC) | (o->unkBB4 & 0xFFF)) & 0xFFFF, 0);
            }
        }
    }
    if (func_00635970(o) != 0) {
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 &= 0xF7FFFFFF;
        if (o->act[3] == 1) {
            o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 20.0f, (s16 *)(D_006DC320 + (((o->act[3] == 0) ? 1 : 8) * 8)));
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *) o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    }
}


void func_0063F5D0(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if ((o->unkABA != 0) && (o->type == 0)) {
            func_001AF240((s32)o->kind);
        }
        o->unkBA0 |= 0x02000000;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x2053, 0.0f, var_f13);
        break;
    case 3:
        if ((func_00543460(o, 0, 500.0f, o->unkBA8) != 0) && (o->type == 0)) {
            func_00637B90(o);
        }
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            o->act[2]++;
            func_00633D00(o, 0xFF, (D_00306590.unkC == 0) ? 0x1E : 0xF);
        }
        break;
    case 4:
        if (o->type == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}


void func_0063F820(DrawObjFull *o) {
    f32 var_f13;

    u8 var_v1;

    o->unk54A |= 0x1D;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if ((o->unkABA != 0) && (o->type == 0)) {
            func_001AF240((s32)o->kind);
        }
        o->unkBA0 |= 0x02000000;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        var_v1 = 7;
        if (o->act[1] != 0x65) {
            var_v1 = 0xA;
            if (o->act[1] == 0x42) {
                goto block_11;
            }
        } else {
block_11:
            o->unk54F = var_v1;
        }
        switch (o->act[1]) {
        case 0x42:
            func_0063C1B0(o, 0);
            break;
        case 0x65:
            func_0063C1B0(o, 2);
            break;
        }
        o->unk54F = 7;
        break;
    default:
        switch (o->act[1]) {
        case 0x42:
            if (func_0063C1B0(o, 0) != 0) {
                o->act[2] = 2;
                return;
            }
            break;
        case 0x65:
            if (func_0063C1B0(o, 2) != 0) {
                o->act[2] = 2;
                return;
            }
            break;
        }
        break;
    case 2:
        o->unk54F = 7;
        o->unkC40[0] = 0.0f;
        o->unkC40[1] = 0.0f;
        o->unkC40[2] = 0.0f;
        o->unkBA8 = 1.0f;
        switch (o->act[1]) {
        case 0x42:
            o->act[2]++;
            if (o->unkB9B == 2) {
                var_f13 = -16.0f;
            } else {
                var_f13 = -8.0f;
            }
            func_005A4490(o, 0x2020, 0.0f, var_f13);
            break;
        case 0x65:
            o->act[2] = 5;
            o->unkC = 0;
            o->unkC40[2] = o->unkACC;
            break;
        }
        break;
    case 3:
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        o->unkC = 0;
        o->unkC40[2] = o->unkACC;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2021, 0.0f, 3.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 5:
        if ((o->type == 0) && (o->unkABA != 0)) {
            if (!((f32)o->unkC++ < FIELD((D_006E78FC + (o->unkAB9 * 0x10)), f32, 0))) {
                o->act[2]++;
                func_00637B90(o);
            }
        }
    case 6:
        func_0055C030((Thing *) o, o->unkBA8);
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= 0xFDFFFFFF;
                o->act[0] = 1;
                o->act[1] = 0x7E;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            o->act[2] = 7;
            func_00633D00(o, 0xFF, (D_00306590.unkC == 0) ? 0x1E : 0xF);
        }
        break;
    case 7:
        if (o->type == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}

#endif

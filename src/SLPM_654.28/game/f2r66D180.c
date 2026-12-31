#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#include "zone.h"

ItemSlot *func_005626B0(u16 who, s16 id, s16 count);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
extern f32 D_00239CCC;
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern s16 D_003967F4[][0x1E];
extern s16 D_006DC3C8[];
extern u16 F2_D_0071DEFE;
extern u16 F2_D_0071DF06;
extern u32 D_0023BE14;
extern u8 D_0023B2EE[];
extern u8 D_0023B310[];
extern u8 F2_D_0071DEF8[];
s32 F2_func_007E9040(DrawObjFull *arg0, u8 arg1, s32 arg2);
s32 func_001AF4D0(void);
s32 func_00551450(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x);
s32 func_005A4390(DrawObjFull *o, s16 m, f32 a, f32 b);
s32 func_00630E90(DrawObjFull *o);
s32 func_0065BA30(u32 *args);
s32 func_0065BD80(u32 *args);
s32 func_006A16D0(Thing *t);
s32 func_006CFB10(u32 *args);
s32 func_006CFBF0(u32 *args);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622780(Obj250L *p);
void func_00635390(DrawObjFull *o, u8 slot);
void func_006C0840(Thing *t);

s32 func_006CFB10(u32 *args) {
    DrawObjFull *temp_s1;
    ItemSlot *temp_v0;
    s16 temp_a1;
    s16 temp_a3;
    s16 temp_s0;

    s64 temp_a0;

    temp_a1 = FIELD(args, s16, 4);
    temp_s0 = FIELD(args, s16, 0xC);
    temp_a3 = FIELD(args, s16, 0);
    if (temp_a1 < 0) {
        return 0;
    }
    temp_a0 = (s16)(temp_a3);
    if (temp_a0 >= 0) {
        if (temp_a0 >= FIELD(&D_0023BE14, s8, 0)) {
            return 0;
        }
        temp_s1 = &D_00476DD0[temp_a0];
        if (temp_s1 != NULL) {
            if ((temp_s1->active == 0) || (temp_s1->isNpc == 0)) {
                return 0;
            }
            temp_v0 = func_005626B0(temp_a3 & 0xFFFF, temp_a1 & 0xFFFF, FIELD(args, s16, 8));
            if (temp_v0 != NULL) {
                F2_func_007E9040(temp_s1, temp_v0->index, (s32)temp_s0);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}


s32 func_006CFBF0(u32 *args) {
    DrawObjFull *temp_a0;
    DrawObjFull *var_s0;
    ItemSlot *temp_v0;
    s16 temp_a4;
    s16 temp_s1;
    s32 var_a5;

    s64 temp_a3;

    temp_a4 = FIELD(args, s16, 4);
    temp_s1 = FIELD(args, s16, 0xC);
    var_s0 = NULL;
    if (temp_a4 < 0) {
        return 0;
    }
    temp_a3 = (s8)(FIELD(args, s8, 0));
    if ((temp_a3 < 0) || (temp_a3 >= 8)) {
        return 0;
    }
    var_a5 = 0;
loop_10:
    if (var_a5 < FIELD(&D_0023BE14, s8, 0)) {
        temp_a0 = &D_00476DD0[var_a5];
        if ((temp_a0->active != 0) && (temp_a3 == temp_a0->unkB98)) {
            var_s0 = temp_a0;
        } else {
            var_a5 += 1;
            goto loop_10;
        }
    }
    if (var_s0 != NULL) {
        if ((var_s0->active == 0) || (var_s0->isNpc == 0)) {
            return 0;
        }
        temp_v0 = func_005626B0(var_a5 & 0xFFFF, temp_a4 & 0xFFFF, FIELD(args, s16, 8));
        if (temp_v0 != NULL) {
            F2_func_007E9040(var_s0, temp_v0->index, (s32)temp_s1);
        }
        return 0;
    }
    return 0;
}

#endif

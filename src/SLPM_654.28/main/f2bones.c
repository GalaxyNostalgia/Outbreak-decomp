#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "model.h"

FlBone *func_001926D0(FlBone *n, u16 id);
s32 F2_func_00192FC0(FlBone *arg0, u16 arg1);
s32 F2_func_00193000(u8 *arg0, s32 arg1);
s32 F2_func_00193210(FlBone *arg0, u16 arg1, f32 fparg0);
s32 F2_func_00193270(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void func_00190F50(f32 *m, const f32 *a, const f32 *b);

s32 F2_func_00192FC0(FlBone *arg0, u16 arg1) {
    FlBone *temp_v0;

    temp_v0 = func_001926D0(arg0, arg1);
    if (temp_v0 != NULL) {
        F2_func_00193000((u8 *)temp_v0, (s32)arg1);
    }
    return 1;
}


s32 F2_func_00193210(FlBone *arg0, u16 arg1, f32 fparg0) {
    FlBone *temp_v0;

    temp_v0 = func_001926D0(arg0, arg1);
    if (temp_v0 != NULL) {
        F2_func_00193270((u8 *)temp_v0, (s32)arg1, fparg0, 1.0f - fparg0);
    }
    return 1;
}


s32 F2_func_00193000(u8 *arg0, s32 arg1) {
    u8 *temp_a0;

    u8 *temp_a0_2;

    if (FIELD(arg0, u16, 0xC6) == (arg1 & 0xFFFF)) {
        FIELD(arg0, f32, 0x12C) = (f32)FIELD(arg0, f32, 0x104);
        FIELD(arg0, f32, 0x130) = (f32)FIELD(arg0, f32, 0x108);
        FIELD(arg0, f32, 0x134) = (f32)FIELD(arg0, f32, 0x10C);
        FIELD(arg0, f32, 0x144) = (f32)FIELD(arg0, f32, 0x70);
        FIELD(arg0, f32, 0x148) = (f32)FIELD(arg0, f32, 0x74);
        FIELD(arg0, f32, 0x14C) = (f32)FIELD(arg0, f32, 0x78);
        FIELD(arg0, f32, 0x138) = (f32)FIELD(arg0, f32, 0x40);
        FIELD(arg0, f32, 0x13C) = (f32)FIELD(arg0, f32, 0x44);
        FIELD(arg0, f32, 0x140) = (f32)FIELD(arg0, f32, 0x48);
        FIELD(arg0, f32, 0x150) = (f32)FIELD(arg0, f32, 0x50);
        FIELD(arg0, f32, 0x154) = (f32)FIELD(arg0, f32, 0x54);
        FIELD(arg0, f32, 0x158) = (f32)FIELD(arg0, f32, 0x58);
        temp_a0 = FIELD(arg0, u8 *, 0xD0);
        if (temp_a0 != NULL) {
            F2_func_00193000(temp_a0, arg1);
        }
    }
    temp_a0_2 = FIELD(arg0, u8 *, 0xCC);
    if (temp_a0_2 != NULL) {
        F2_func_00193000(temp_a0_2, arg1);
    }
    return 1;
}


s32 F2_func_00193270(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    Vec3 v2;
    Vec3 v;
    u8 *temp_a0;

    u8 *temp_a0_2;

    if (FIELD(arg0, u16, 0xC6) == (arg1 & 0xFFFF)) {
        FIELD(arg0, f32, 0x104) = (f32)((FIELD(arg0, f32, 0x104) * fparg0) + (FIELD(arg0, f32, 0x12C) * fparg1));
        FIELD(arg0, f32, 0x108) = (f32)((FIELD(arg0, f32, 0x108) * fparg0) + (FIELD(arg0, f32, 0x130) * fparg1));
        FIELD(arg0, f32, 0x10C) = (f32)((FIELD(arg0, f32, 0x10C) * fparg0) + (FIELD(arg0, f32, 0x134) * fparg1));
        v.x = (FIELD(arg0, f32, 0x40) * fparg0) + (FIELD(arg0, f32, 0x138) * fparg1);
        v.y = (FIELD(arg0, f32, 0x44) * fparg0) + (FIELD(arg0, f32, 0x13C) * fparg1);
        v.z = (FIELD(arg0, f32, 0x48) * fparg0) + (FIELD(arg0, f32, 0x140) * fparg1);
        v2.x = (FIELD(arg0, f32, 0x50) * fparg0) + (FIELD(arg0, f32, 0x150) * fparg1);
        v2.y = (FIELD(arg0, f32, 0x54) * fparg0) + (FIELD(arg0, f32, 0x154) * fparg1);
        v2.z = (FIELD(arg0, f32, 0x58) * fparg0) + (FIELD(arg0, f32, 0x158) * fparg1);
        func_00190F50((f32 *)((u8 *)(u8 *)arg0 + 0x40), &v.x, &v2.x);
        FIELD(arg0, f32, 0x70) = (f32)((FIELD(arg0, f32, 0x70) * fparg0) + (FIELD(arg0, f32, 0x144) * fparg1));
        FIELD(arg0, f32, 0x74) = (f32)((FIELD(arg0, f32, 0x74) * fparg0) + (FIELD(arg0, f32, 0x148) * fparg1));
        FIELD(arg0, f32, 0x78) = (f32)((FIELD(arg0, f32, 0x78) * fparg0) + (FIELD(arg0, f32, 0x14C) * fparg1));
        temp_a0 = FIELD(arg0, u8 *, 0xD0);
        if (temp_a0 != NULL) {
            F2_func_00193270(temp_a0, arg1, fparg0, fparg1);
        }
    }
    temp_a0_2 = FIELD(arg0, u8 *, 0xCC);
    if (temp_a0_2 != NULL) {
        F2_func_00193270(temp_a0_2, arg1, fparg0, fparg1);
    }
    return 1;
}

#endif

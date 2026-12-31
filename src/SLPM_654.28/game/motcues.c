#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* What the players' and the NPCs' own motions (set 0xFF: unkCE1 the character) set off at certain
   frames: steps, sounds, blood (objmot.c func_005654D0). unk212 is the motion, 0x32 more its twin. */

void func_00565790(s32 frame, DrawObjFull *o, s32 se, f32 speed F2_ARG(s32 bone));
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void func_005ADB20(DrawObjFull *o);
void func_00566170(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void func_0056F230(DrawObjFull *o, f32 speed);
void func_0056F280(DrawObjFull *o, f32 speed);
void func_0056F770(DrawObjFull *o, f32 speed);
void func_0056F8C0(DrawObjFull *o, f32 speed);
void func_0056F8D0(DrawObjFull *o, f32 speed);
void func_0056F920(DrawObjFull *o, f32 speed);
void func_0056F9A0(DrawObjFull *o, f32 speed);
void func_0056FB00(DrawObjFull *o, f32 speed);
void func_0056FB50(DrawObjFull *o, f32 speed);
void func_0056FE30(DrawObjFull *o, f32 speed);
void func_0056FEA0(DrawObjFull *o, f32 speed);
void func_00570040(DrawObjFull *o, f32 speed);
void func_00570100(DrawObjFull *o, f32 speed);
void func_00570110(DrawObjFull *o, f32 speed);
void func_005701F0(DrawObjFull *o, f32 speed);

#ifndef VERSION_F2
void func_005655F0(DrawObjFull *o, f32 speed) {
    switch (o->unkCE1) {
    case 0:
        func_0056F230(o, speed);
        break;
    case 1:
        func_0056F280(o, speed);
        break;
    case 2:
        func_0056F770(o, speed);
        break;
    case 5:
        func_0056F8C0(o, speed);
        break;
    case 0xC:
        func_0056F8D0(o, speed);
        break;
    case 0x10:
        func_0056F920(o, speed);
        break;
    case 0x12:
        func_0056F9A0(o, speed);
        break;
    case 0x14:
        func_0056FB00(o, speed);
        break;
    case 0x16:
        func_0056FB50(o, speed);
        break;
    case 0x1A:
        func_0056FE30(o, speed);
        break;
    case 0x1B:
        func_0056FEA0(o, speed);
        break;
    case 0x1D:
        func_00570040(o, speed);
        break;
    case 0x23:
        func_00570100(o, speed);
        break;
    case 0x24:
        func_00570110(o, speed);
        break;
    case 0x2B:
        func_005701F0(o, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005777D0(DrawObjFull *arg0, f32 fparg0);
void F2_func_00577AE0(DrawObjFull *arg0, f32 fparg0);
void F2_func_00577C20(DrawObjFull *arg0, f32 fparg0);
void F2_func_005783B0(DrawObjFull *arg0, f32 fparg0);
void F2_func_00578530(DrawObjFull *arg0, f32 fparg0);
void F2_func_00578840(DrawObjFull *arg0, f32 fparg0);
void F2_func_00578900(DrawObjFull *arg0, f32 fparg0);

void func_005655F0(DrawObjFull *o, f32 speed) {
    s32 temp_a1;

    temp_a1 = o->unkCE1;
    if (temp_a1 != 0x40) {
        if (temp_a1 != 0x3F) {
            if (temp_a1 != 0x2D) {
                if (temp_a1 != 0x2C) {
                    if (temp_a1 != 0x2B) {
                        if (temp_a1 != 0x29) {
                            if (temp_a1 != 0x24) {
                                if (temp_a1 != 0x23) {
                                    if (temp_a1 != 0x21) {
                                        if (temp_a1 != 0x20) {
                                            if (temp_a1 != 0x1D) {
                                                if (temp_a1 != 0x1B) {
                                                    if (temp_a1 != 0x1A) {
                                                        if (temp_a1 != 0x16) {
                                                            if (temp_a1 != 0x14) {
                                                                if (temp_a1 != 0x12) {
                                                                    if (temp_a1 != 0x10) {
                                                                        if (temp_a1 != 0xC) {
                                                                            if (temp_a1 != 5) {
                                                                                if (temp_a1 != 2) {
                                                                                    if (temp_a1 != 1) {
                                                                                        if (temp_a1 != 0) {
                                                                                            return;
                                                                                        }
                                                                                        func_0056F230(o, speed);
                                                                                        return;
                                                                                    }
                                                                                    func_0056F280(o, speed);
                                                                                    return;
                                                                                }
                                                                                func_0056F770(o, speed);
                                                                                return;
                                                                            }
                                                                            func_0056F8C0(o, speed);
                                                                            return;
                                                                        }
                                                                        func_0056F8D0(o, speed);
                                                                        return;
                                                                    }
                                                                    func_0056F920(o, speed);
                                                                    return;
                                                                }
                                                                func_0056F9A0(o, speed);
                                                                return;
                                                            }
                                                            func_0056FB00(o, speed);
                                                            return;
                                                        }
                                                        func_0056FB50(o, speed);
                                                        return;
                                                    }
                                                    func_0056FE30(o, speed);
                                                    return;
                                                }
                                                func_0056FEA0(o, speed);
                                                return;
                                            }
                                            func_00570040(o, speed);
                                            return;
                                        }
                                        func_00570100(o, speed);
                                        return;
                                    }
                                    F2_func_005777D0(o, speed);
                                    return;
                                }
                                F2_func_00577AE0(o, speed);
                                return;
                            }
                            func_00570110(o, speed);
                            return;
                        }
                        F2_func_00577C20(o, speed);
                        return;
                    }
                    func_005701F0(o, speed);
                    return;
                }
                F2_func_005783B0(o, speed);
                return;
            }
            F2_func_00578530(o, speed);
            return;
        }
        F2_func_00578840(o, speed);
        return;
    }
    F2_func_00578900(o, speed);
}
#endif

/* At that frame: func_005ADB20 (the dust of a fall). */
void func_00566170(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        func_005ADB20(o);
    }
}

void func_0056F230(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        func_00565DA0(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

void func_0056F280(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 4:
    case 0x36:
        func_005658B0(0, o, 2, 3, speed);
        func_00565C80(0xA, o, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        func_00565DA0(0x8E, o, 1, 0, 0, speed);
        func_00565C80(0x90, o, 0, 0x7A, speed);
        break;
    case 6:
    case 0x38:
        func_00565790(0x4C, o, 2, speed F2_ARG(0));
        break;
    case 7:
    case 0x39:
        func_005658B0(0x3C, o, 2, 3, speed);
        func_00565C80(0x50, o, 0, 0x7C, speed);
        break;
    case 8:
    case 0x3A:
        func_00565DA0(0x64, o, 1, 0, 0, speed);
        func_00565C80(0x66, o, 0, 0x7C, speed);
        break;
    case 9:
    case 0x3B:
        func_00565DA0(0x42, o, 0, 0x11, 3, speed);
        break;
    case 0xB:
    case 0x3D:
        func_005658B0(0x2E, o, 2, 3, speed);
        func_00565C80(0x28, o, 0, 0x7B, speed);
        break;
    case 0xC:
    case 0x3E:
        func_00565DA0(0x6E, o, 1, 0, 0, speed);
        func_00565C80(0x70, o, 0, 0x7B, speed);
        break;
    case 0xD:
    case 0x3F:
        func_00565790(0x90, o, 2, speed F2_ARG(0));
        break;
    case 0x10:
    case 0x42:
        func_005658B0(0x3C, o, 2, 3, speed);
        break;
    case 0x11:
    case 0x43:
        func_005658B0(0x46, o, 2, 3, speed);
        break;
    case 0x12:
    case 0x44:
        func_00565DA0(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 0x13:
    case 0x45:
        func_00565DA0(0x1A, o, 0, 0x10, 1, speed);
        break;
    case 0x14:
    case 0x46:
        func_00565DA0(0x26, o, 0, 0xC, 2, speed);
        break;
    case 0x15:
    case 0x47:
        func_00565DA0(0x26, o, 0, 0x10, 2, speed);
        break;
    case 0x1A:
    case 0x4C:
        func_00565DA0(0x15, o, 0, 5, 4, speed);
        func_00565DA0(0x25, o, 0, 5, 4, speed);
        func_00565DA0(0x34, o, 0, 5, 4, speed);
        func_00565DA0(0x45, o, 0, 5, 4, speed);
        break;
    case 0x1E:
    case 0x50:
        func_00565DA0(0x26, o, 0, 0xC, 2, speed);
        break;
    case 0x20:
    case 0x52:
        func_00565DA0(0x1A, o, 0, 0xC, 1, speed);
        break;
    }
}

void func_0056F770(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 2:
    case 0x34:
        func_005658B0(0x32, o, 2, 3, speed);
        func_00565C80(0x32, o, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        func_00565DA0(0x4E, o, 1, 0, 0, speed);
        func_00565C80(0x4E, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        func_00565DA0(0x4E, o, 0, 0xF, 1, speed);
        func_00565DA0(0x78, o, 0, 0xF, 1, speed);
        func_005658B0(0x4E, o, 2, 1, speed);
        func_005658B0(0x78, o, 2, 1, speed);
        break;
    }
}

void func_0056F8C0(DrawObjFull *o, f32 speed) {
}

#ifndef VERSION_F2
void func_0056F8D0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x12:
    case 0x44:
        func_00565DA0(0x12, o, 0, 0x14, 1, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0056F8D0(DrawObjFull *o, f32 speed) {
    s32 temp_a0;

    temp_a0 = o->unk212;
    if ((temp_a0 != 0x35) && (temp_a0 != 3)) {
        return;
    }
    func_005658B0(0x32, o, 0, 0x19, speed);
    func_005658B0(0x5A, o, 0, 0x19, speed);
}
#endif

void func_0056F920(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565DA0(0x4C, o, 0, 0xA, 1, speed);
        break;
    case 4:
    case 0x36:
        func_00565DA0(0x80, o, 0, 0xA, 1, speed);
        break;
    }
}

void func_0056F9A0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565DA0(0x38, o, 0, 0x15, 1, speed);
        break;
    case 4:
    case 0x36:
        func_00565DA0(0x60, o, 1, 0, 0, speed);
        break;
    case 0xC:
    case 0x3E:
        func_00565DA0(0x2E, o, 0, 0x15, 1, speed);
        break;
    case 0xF:
    case 0x41:
        func_00565DA0(0x50, o, 1, 0, 0, speed);
        break;
    case 0x16:
    case 0x48:
        func_00565DA0(0x20, o, 0, 0x15, 1, speed);
        func_00565DA0(0x88, o, 0, 0x15, 1, speed);
        break;
    }
}

void func_0056FB00(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 3:
    case 0x35:
        func_00565DA0(0x1A, o, 0, 0x14, 1, speed);
        break;
    }
}

void func_0056FB50(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565DA0(0, o, 0, 0xB, 1, speed);
        func_00565DA0(0xA, o, 0, 0xB, 1, speed);
        func_00565DA0(0x14, o, 0, 0xA, 1, speed);
        func_00565DA0(0x28, o, 0, 0xB, 1, speed);
        func_00565DA0(0x3C, o, 0, 0xA, 1, speed);
        func_00565DA0(0x50, o, 0, 0xA, 1, speed);
        func_00565DA0(0x64, o, 0, 0xB, 1, speed);
        func_00565790(0x28, o, 0, speed F2_ARG(0));
        func_00565790(0x3C, o, 0, speed F2_ARG(0));
        func_00565790(0x50, o, 0, speed F2_ARG(0));
        func_00565790(0xD8, o, 2, speed F2_ARG(0));
        func_00565790(0x104, o, 2, speed F2_ARG(0));
        func_00566170(0xD8, o, 0, speed);
        break;
    case 2:
    case 0x34:
        func_00565DA0(0, o, 0, 0xB, 1, speed);
        func_00565DA0(0xA, o, 0, 0xB, 1, speed);
        func_00565DA0(0x14, o, 0, 0xA, 1, speed);
        func_00565DA0(0x28, o, 0, 0xB, 1, speed);
        func_00565DA0(0x3C, o, 0, 0xA, 1, speed);
        func_00565DA0(0x50, o, 0, 0xA, 1, speed);
        func_00565DA0(0x64, o, 0, 0xB, 1, speed);
        func_00565790(0x2C, o, 0, speed F2_ARG(0));
        func_00565790(0x44, o, 0, speed F2_ARG(0));
        func_00565790(0x58, o, 0, speed F2_ARG(0));
        func_00565790(0xD4, o, 2, speed F2_ARG(0));
        func_00565790(0xFE, o, 2, speed F2_ARG(0));
        func_00566170(0xD4, o, 0, speed);
        break;
    }
}

void func_0056FE30(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565790(0x24, o, 2, speed F2_ARG(0));
        break;
    case 2:
    case 0x34:
        func_00565790(0x28, o, 2, speed F2_ARG(0));
        break;
    }
}

void func_0056FEA0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 4:
    case 0x36:
        func_005658B0(0, o, 2, 3, speed);
        func_00565C80(0xA, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        func_005658B0(0x2E, o, 2, 3, speed);
        func_00565C80(0x28, o, 0, 0x7B, speed);
        break;
    case 2:
    case 0x34:
        func_00565DA0(0x1A, o, 0, 0x10, 1, speed);
        break;
    case 3:
    case 0x35:
        func_00565DA0(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 6:
    case 0x38:
        func_00565DA0(0x26, o, 0, 0xC, 2, speed);
        break;
    case 7:
    case 0x39:
        func_00565DA0(0x26, o, 0, 0x10, 2, speed);
        break;
    }
}

void func_00570040(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        func_00565790(0x16, o, 2, speed F2_ARG(0));
        func_00566170(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        func_00565790(0x18, o, 2, speed F2_ARG(0));
        func_00566170(0x18, o, 0, speed);
        break;
    }
}

void func_00570100(DrawObjFull *o, f32 speed) {
}

void func_00570110(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565DA0(0xA, o, 0, 0x14, 1, speed);
        break;
    case 2:
    case 0x34:
        func_005658B0(0x3C, o, 2, 3, speed);
        break;
    case 6:
    case 0x38:
        func_00565DA0(0x64, o, 1, 0, 0, speed);
        break;
    case 3:
    case 0x35:
        func_00565DA0(0x42, o, 0, 0x14, 3, speed);
        break;
    }
}

void func_005701F0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        func_00565790(0x106, o, 2, speed F2_ARG(0));
        func_00565790(0x13E, o, 2, speed F2_ARG(0));
        break;
    case 2:
    case 0x34:
        func_00565790(0xF2, o, 2, speed F2_ARG(0));
        func_00565790(0x154, o, 2, speed F2_ARG(0));
        break;
    case 3:
    case 0x35:
        func_00565790(0x16, o, 2, speed F2_ARG(0));
        break;
    case 4:
    case 0x36:
        func_00565790(0x16, o, 2, speed F2_ARG(0));
        break;
    }
}

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"

/* GAME.BIN: the sounds a motion makes as it plays (steps, clothes, voices), by motion and frame: the
   characters' own that aren't in charmot.c, and two enemies'. */

extern u16 D_0023BBA4;          /* counts frames */

u16 func_001ADEF0(s32 which);
void func_001B7410(DrawObjFull *o, s8 kind F2_ARG(s32 bone));
void func_001B79B0(DrawObjFull *o, s32 id, s32 a);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_005508A0(u8 id, DrawObjFull *o);
void func_00565790(s32 frame, DrawObjFull *o, s32 se, f32 speed F2_ARG(s32 bone));
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_005659F0(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00578DB0(s32 frame, DrawObjFull *o, s32 sound, s32 range, f32 speed);
s32 func_00579240(s32 frame, DrawObjFull *o, s8 mode, s32 sound, f32 speed);

/* o goes to spot id of the room (from 0x10 on: the scenario's). */
void func_00551AB0(u8 id, DrawObjFull *o) {
    if (id >= 0x10) {
        func_005508A0(id - 0x10, o);
    } else {
        func_00550220(0, id, o);
    }
}

/* (character kinds 5 and 8) */
#ifndef VERSION_F2
void func_0058B200(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        func_00565790(0x46, o, 0, speed F2_ARG(0));
        func_00565790(0x74, o, 0, speed F2_ARG(0));
        func_00565DA0(0x18, o, 6, 0x81, 0, speed);
        func_00565DA0(0x46, o, 6, 0x82, 0, speed);
        func_00565DA0(0x74, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1C, o, 0, speed F2_ARG(0));
        func_00565790(0x46, o, 0, speed F2_ARG(0));
        func_00565790(0x72, o, 0, speed F2_ARG(0));
        func_00565790(0xA0, o, 0, speed F2_ARG(0));
        func_00565DA0(0x1C, o, 6, 0x41, 0, speed);
        func_00565DA0(0x46, o, 6, 0x42, 0, speed);
        func_00565DA0(0x72, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1E, o, 1, speed F2_ARG(0));
        func_00565790(0x36, o, 1, speed F2_ARG(0));
        func_005658B0(0x2A, o, 2, 8, speed);
        func_00565DA0(0x1E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed F2_ARG(0));
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x125:
    case 0x126:
        break;
    case 0x12D:
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        func_00565790(0x2A, o, 0, speed F2_ARG(0));
        func_00565790(0x4E, o, 0, speed F2_ARG(0));
        func_005658B0(0xE, o, 2, 3, speed);
        if (o->act[1] == 0xF) {
            func_00565C80(0xA, o, 0, 0x79, speed);
        } else {
            func_00565C80(0xA, o, 0, 0x7D, speed);
        }
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058B200(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x18, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0x74, o, 0, speed, 0);
        func_00565DA0(0x18, o, 6, 0x81, 0, speed);
        func_00565DA0(0x46, o, 6, 0x82, 0, speed);
        func_00565DA0(0x74, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1A, o, 0, speed, 0);
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x76, o, 0, speed, 0);
        func_00565790(0xA2, o, 0, speed, 0);
        func_00565DA0(0x1A, o, 6, 0x41, 0, speed);
        func_00565DA0(0x48, o, 6, 0x42, 0, speed);
        func_00565DA0(0x76, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1E, o, 1, speed, 0);
        func_00565790(0x36, o, 1, speed, 0);
        func_005658B0(0x2A, o, 2, 8, speed);
        func_00565DA0(0x1E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x12D:
        func_00565790(0x16, o, 0, speed, 0);
        func_00565790(0x44, o, 0, speed, 0);
        func_005658B0(0xA, o, 2, 3, speed);
        if (o->act[1] == 0xF) {
            func_00565C80(0xA, o, 0, 0x79, speed);
        } else {
            func_00565C80(0xA, o, 0, 0x7D, speed);
        }
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    }
}
#endif

void func_0058B550(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x2E, o, 0, speed F2_ARG(0));
        func_00565790(0x66, o, 0, speed F2_ARG(0));
        func_00565DA0(0x2E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x66, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1C, o, 0, speed F2_ARG(0));
        func_00565790(0x46, o, 0, speed F2_ARG(0));
        func_00565790(0x72, o, 0, speed F2_ARG(0));
        func_00565790(0xA0, o, 0, speed F2_ARG(0));
        func_00565DA0(0x1C, o, 6, 0x41, 0, speed);
        func_00565DA0(0x46, o, 6, 0x42, 0, speed);
        func_00565DA0(0x72, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x14, o, 1, speed F2_ARG(0));
        func_00565790(0x2A, o, 1, speed F2_ARG(0));
        func_005658B0(0x2E, o, 2, 8, speed);
        func_00565DA0(0x14, o, 6, 0x81, 0, speed);
        func_00565DA0(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed F2_ARG(0));
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        break;
    case 0x172:
        func_00565790(0x14, o, 0, speed F2_ARG(0));
        break;
    case 0x174:
        func_00565790(0x10, o, 0, speed F2_ARG(0));
        break;
    case 0x12C:
        func_00565790(0xE, o, 0, speed F2_ARG(0));
        func_005658B0(0x10, o, 2, 3, speed);
        break;
    case 0x12D:
        func_005659F0(0xE, o, 0, 1, speed);
        func_005658B0(0xE, o, 2, 3, speed);
        func_00565C80(0xA, o, 2, 0, speed);
        func_00565C80(0x12, o, 3, 0, speed);
        break;
    case 0x12E:
        func_005659F0(0x12, o, 0, 1, speed);
        func_005658B0(0x12, o, 2, 3, speed);
        func_00565C80(0xE, o, 2, 0, speed);
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    case 0x12F:
        func_005659F0(0xA, o, 0, 1, speed);
        func_005658B0(0xA, o, 2, 3, speed);
        func_00565C80(6, o, 2, 0, speed);
        func_00565C80(0xE, o, 3, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        func_00565790(4, o, 0, speed F2_ARG(0));
        func_00565790(0x1A, o, 0, speed F2_ARG(0));
        break;
    case 0x17B:
        func_00565790(0x14, o, 0, speed F2_ARG(0));
        func_00565790(0x24, o, 0, speed F2_ARG(0));
        break;
    }
}

#ifndef VERSION_F2
void func_005BBC40(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x2E, o, 0, speed F2_ARG(0));
        func_00565790(0x56, o, 0, speed F2_ARG(0));
        func_00565790(0x7E, o, 0, speed F2_ARG(0));
        func_00565DA0(0x2E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x56, o, 6, 0x82, 0, speed);
        func_00565DA0(0x7E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x16, o, 0, speed F2_ARG(0));
        func_00565790(0x4E, o, 0, speed F2_ARG(0));
        func_00565790(0x84, o, 0, speed F2_ARG(0));
        func_00565790(0xB4, o, 0, speed F2_ARG(0));
        func_00565DA0(0x16, o, 6, 0x41, 0, speed);
        func_00565DA0(0x4E, o, 6, 0x42, 0, speed);
        func_00565DA0(0x84, o, 6, 0x41, 0, speed);
        func_00565DA0(0xB4, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1C, o, 1, speed F2_ARG(0));
        func_00565790(0x34, o, 1, speed F2_ARG(0));
        func_005658B0(0x3A, o, 2, 8, speed);
        func_00565DA0(0x1C, o, 6, 0x81, 0, speed);
        func_00565DA0(0x34, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed F2_ARG(0));
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x12C:
        func_00565790(0xE, o, 0, speed F2_ARG(0));
        func_00565790(0x2A, o, 0, speed F2_ARG(0));
        func_00565790(0x34, o, 0, speed F2_ARG(0));
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005BBC40(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x2E, o, 0, speed, 0);
        func_00565790(0x56, o, 0, speed, 0);
        func_00565790(0x7E, o, 0, speed, 0);
        func_00565DA0(0x2E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x56, o, 6, 0x82, 0, speed);
        func_00565DA0(0x7E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x16, o, 0, speed, 0);
        func_00565790(0x4E, o, 0, speed, 0);
        func_00565790(0x84, o, 0, speed, 0);
        func_00565790(0xB4, o, 0, speed, 0);
        func_00565DA0(0x16, o, 6, 0x41, 0, speed);
        func_00565DA0(0x4E, o, 6, 0x42, 0, speed);
        func_00565DA0(0x84, o, 6, 0x41, 0, speed);
        func_00565DA0(0xB4, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1C, o, 1, speed, 0);
        func_00565790(0x34, o, 1, speed, 0);
        func_005658B0(0x3A, o, 2, 8, speed);
        func_00565DA0(0x1C, o, 6, 0x81, 0, speed);
        func_00565DA0(0x34, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x12C:
        func_005658B0(0xE, o, 0, 0x10, speed);
        func_00565790(0xC, o, 0, speed, 0);
        func_00565790(0x26, o, 0, speed, 0);
        func_00565790(0x30, o, 0, speed, 0);

        break;
    }
}
#endif

void func_006919A0(s32 frame, DrawObjFull *o, s32 foot, f32 speed);

/* (enemies: by the sounds of their own bank) */
void func_00690D40(DrawObjFull *o, f32 speed) {
    if (D_0023BBA4 % 30 == 0) {
        func_001B79B0(o, 0x11, 0);
    }
    switch (o->unk1F2) {
    case 0x64:
        func_00578DB0(0x14, o, 0x13, 6, speed);
        func_00578DB0(0xA8, o, 0x13, 6, speed);
        break;
    case 0x65:
        func_00578DB0(0x18, o, 0x13, 0, speed);
        func_00578DB0(0x78, o, 0x13, 0, speed);
        func_006919A0(0xC, o, 3, speed);
        func_006919A0(0xCC, o, 3, speed);
        break;
    case 0x78:
        func_00578DB0(0x70, o, 0x13, 6, speed);
        func_00578DB0(0xFA, o, 0x13, 6, speed);
        func_00578DB0(0x1AE, o, 0x13, 6, speed);
        func_006919A0(0x50, o, 3, speed);
        func_006919A0(0x84, o, 3, speed);
        func_006919A0(0xBE, o, 3, speed);
        func_006919A0(0x106, o, 3, speed);
        func_006919A0(0x15A, o, 3, speed);
        func_006919A0(0x1B0, o, 3, speed);
        break;
    case 0x79:
        func_00578DB0(0x12, o, 0x13, 6, speed);
        func_00578DB0(0x48, o, 0x13, 6, speed);
        func_00578DB0(0xAC, o, 0x13, 6, speed);
        func_006919A0(0x22, o, 1, speed);
        func_006919A0(0x3E, o, 1, speed);
        func_006919A0(0x54, o, 1, speed);
        func_006919A0(0x76, o, 1, speed);
        func_006919A0(0x92, o, 1, speed);
        func_006919A0(0xB4, o, 1, speed);
        func_006919A0(0xCE, o, 1, speed);
        func_006919A0(0xEC, o, 1, speed);
        break;
    case 0x7A:
        func_00578DB0(0, o, 0x13, 0, speed);
        func_00578DB0(0x34, o, 0x13, 6, speed);
        func_006919A0(0x20, o, 1, speed);
        func_006919A0(0x4A, o, 1, speed);
        func_006919A0(0x60, o, 1, speed);
        break;
    case 0x7B:
        func_00578DB0(0x50, o, 0x13, 6, speed);
        func_006919A0(0x7A, o, 0, speed);
        break;
    case 0x7C:
        func_00578DB0(0x28, o, 0x13, 6, speed);
        break;
    case 0x7D:
        func_00578DB0(0x12, o, 0x13, 6, speed);
        func_006919A0(0x18, o, 3, speed);
        break;
    case 0x7E:
        func_00578DB0(0x12, o, 0x13, 6, speed);
        func_006919A0(0x3C, o, 3, speed);
        break;
    case 0x7F:
        func_00578DB0(0xC, o, 0x13, 6, speed);
        func_006919A0(0x18, o, 0, speed);
        break;
    case 0x80:
        func_00578DB0(0x38, o, 8, 0, speed);
        break;
    case 0x81:
        func_006919A0(8, o, 0, speed);
        func_00578DB0(0x16, o, 0x13, 6, speed);
        break;
    case 0x82:
        func_00578DB0(0, o, 0x13, 6, speed);
        func_006919A0(0x18, o, 3, speed);
        break;
    case 0x83:
        func_00578DB0(0x3C, o, 0x13, 6, speed);
        func_006919A0(0x18, o, 3, speed);
        func_006919A0(0xD8, o, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        func_00578DB0(0x20, o, 0xB, 0, speed);
        func_006919A0(0x2C, o, 0, speed);
        func_006919A0(0x4C, o, 0, speed);
        break;
    case 0xCA:
        func_006919A0(0xC, o, 0, speed);
        func_006919A0(0x14, o, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0xE, o, 0x13, 6, speed);
        func_006919A0(0x1C, o, 0, speed);
        func_006919A0(0x36, o, 0, speed);
        func_006919A0(0x4A, o, 0, speed);
        break;
    case 0xCC:
        func_00578DB0(0x18, o, 0xD, 0, speed);
        break;
    case 0xCD:
        func_00578DB0(0x28, o, 0xD, 0, speed);
        break;
    case 0xCE:
        func_00578DB0(0xA, o, 6, 0, speed);
        func_006919A0(0x16, o, 0, speed);
        func_006919A0(0x2E, o, 0, speed);
        func_006919A0(0x4E, o, 0, speed);
        break;
    case 0xCF:
        func_006919A0(0x16, o, 0, speed);
        func_006919A0(0x20, o, 0, speed);
        break;
    case 0xD0:
        func_00578DB0(0x22, o, 0xD, 0, speed);
        break;
    case 0xD1:
        func_00578DB0(0x16, o, 0xD, 0, speed);
        break;
    case 0xD2:
        func_00578DB0(0x32, o, 6, 0, speed);
        func_006919A0(0x40, o, 0, speed);
        func_006919A0(0x5A, o, 0, speed);
        func_006919A0(0x78, o, 0, speed);
        func_006919A0(0xD0, o, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(0xA, o, 5, 0, speed);
        func_00578DB0(0x4E, o, 0x13, 6, speed);
        func_00578DB0(0x90, o, 0x13, 6, speed);
        func_006919A0(0x7E, o, 3, speed);
        func_006919A0(0x9C, o, 3, speed);
        break;
    case 0x12D:
        func_00578DB0(0xA, o, 5, 0, speed);
        func_00578DB0(0x4C, o, 0x13, 6, speed);
        func_00578DB0(0x8C, o, 0x13, 6, speed);
        func_006919A0(0x46, o, 0, speed);
        func_006919A0(0x60, o, 0, speed);
        break;
    case 0x12E:
        func_006919A0(0xC, o, 0, speed);
        func_006919A0(0x20, o, 0, speed);
        func_006919A0(0x46, o, 0, speed);
        func_006919A0(0x74, o, 0, speed);
        func_00578DB0(0x86, o, 0x13, 6, speed);
        break;
    case 0x12F:
        func_00578DB0(0x28, o, 0x13, 6, speed);
        func_006919A0(0x24, o, 0, speed);
        func_006919A0(0x3A, o, 0, speed);
        func_006919A0(0x6C, o, 0, speed);
        break;
    case 0x130:
        func_00578DB0(0, o, 7, 0, speed);
        func_00578DB0(0x10, o, 0x13, 6, speed);
        func_006919A0(0x1C, o, 0, speed);
        func_006919A0(0x36, o, 0, speed);
        func_006919A0(0x4E, o, 0, speed);
        func_006919A0(0x80, o, 2, speed);
        func_006919A0(0x86, o, 2, speed);
        break;
    case 0x131:
        func_00578DB0(0, o, 7, 0, speed);
        func_00578DB0(0x19, o, 0x13, 6, speed);
        func_006919A0(0x18, o, 0, speed);
        func_006919A0(0x2E, o, 0, speed);
        func_006919A0(0x6A, o, 4, speed);
        func_006919A0(0x84, o, 2, speed);
        break;
    case 0x132:
    case 0x133:
        func_00578DB0(0, o, 7, 0, speed);
        func_00578DB0(0x74, o, 0x13, 6, speed);
        func_006919A0(0x22, o, 4, speed);
        func_006919A0(0x50, o, 2, speed);
        break;
    case 0x134:
        func_00578DB0(2, o, 0x12, 0, speed);
        func_00578DB0(0x44, o, 0x12, 0, speed);
        break;
    case 0x135:
        func_00578DB0(0x16, o, 0x12, 0, speed);
        func_00578DB0(0x52, o, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        func_00578DB0(0xA, o, 5, 0, speed);
        func_00578DB0(0x4A, o, 0x13, 6, speed);
        break;
    }
}

/* A step (foot 2 a hand, 4 a fall) at a frame. */
void func_006919A0(s32 frame, DrawObjFull *o, s32 foot, f32 speed) {
    s32 v;

    if (func_00543460(o, 0, frame, speed)) {
        if (o->unkBBA != 9) {
            if (foot == 4) {
                func_001B7410(o, 2 F2_ARG(0));
            } else {
                func_001B7410(o, foot F2_ARG(0));
            }
        }
        if (foot == 4) {
            v = 9;
        } else if (foot == 2) {
            v = 4;
        } else {
            v = (func_001ADEF0(1) & 1) + 2;
        }
        func_001B79B0(o, v, 0);
    }
}

void func_006BAC70(DrawObjFull *o, f32 speed) {
    switch (o->unk1F2) {
    case 0x64:
    case 0x65:
    case 0x66:
        func_00578DB0(2, o, 0, 4, speed);
        func_00578DB0(0x3E, o, 0, 4, speed);
        func_00578DB0(0x7A, o, 0, 4, speed);
        func_00578DB0(0xB6, o, 0, 4, speed);
        func_00578DB0(0xD2, o, 0x32, 2, speed);
        func_00579240(4, o, 0, 0x5E, speed);
        func_00579240(2, o, 2, 0, speed);
        break;
    case 0x6F:
    case 0x72:
        func_00578DB0(0xE, o, 4, 0, speed);
        break;
    case 0x70:
    case 0x73:
        func_00578DB0(2, o, 0x30, 2, speed);
        break;
    }
}

void func_00565AD0(s32 frame, DrawObjFull *o, f32 speed);

/* (character kind 4) */
#ifndef VERSION_F2
void func_0058AF00(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x22, o, 0, speed F2_ARG(0));
        func_00565790(0x4C, o, 0, speed F2_ARG(0));
        func_00565DA0(0x22, o, 6, 0x81, 0, speed);
        func_00565DA0(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1C, o, 0, speed F2_ARG(0));
        func_00565790(0x46, o, 0, speed F2_ARG(0));
        func_00565790(0x72, o, 0, speed F2_ARG(0));
        func_00565790(0xA0, o, 0, speed F2_ARG(0));
        func_00565DA0(0x1C, o, 6, 0x41, 0, speed);
        func_00565DA0(0x46, o, 6, 0x42, 0, speed);
        func_00565DA0(0x72, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x14, o, 1, speed F2_ARG(0));
        func_00565790(0x2A, o, 1, speed F2_ARG(0));
        func_005658B0(0x36, o, 2, 8, speed);
        func_00565DA0(0x14, o, 6, 0x81, 0, speed);
        func_00565DA0(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed F2_ARG(0));
        func_00565790(0x18, o, 0, speed F2_ARG(0));
        break;
    case 0x125:
        func_00565AD0(0, o, speed);
        func_005658B0(0x5E, o, 0, 0x10, speed);
        func_005658B0(0xB6, o, 0, 0x11, speed);
        break;
    case 0x12C:
        func_005658B0(0, o, 0, 0x12, speed);
        func_00565790(0x20, o, 2, speed F2_ARG(0));
        break;
    case 0x12D:
        func_00565790(0x28, o, 0, speed F2_ARG(0));
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058AF00(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x4C, o, 0, speed, 0);
        func_00565DA0(0x22, o, 6, 0x81, 0, speed);
        func_00565DA0(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1C, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0x72, o, 0, speed, 0);
        func_00565790(0xA0, o, 0, speed, 0);
        func_00565DA0(0x1C, o, 6, 0x41, 0, speed);
        func_00565DA0(0x46, o, 6, 0x42, 0, speed);
        func_00565DA0(0x72, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x14, o, 1, speed, 0);
        func_00565790(0x2A, o, 1, speed, 0);
        func_005658B0(0x36, o, 2, 8, speed);
        func_00565DA0(0x14, o, 6, 0x81, 0, speed);
        func_00565DA0(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x125:
        func_00565AD0(0, o, speed);
        func_005658B0(0x5E, o, 0, 0x10, speed);
        func_005658B0(0xB6, o, 0, 0x11, speed);
        break;
    case 0x12C:
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            func_005658B0(0, o, 0, 0x12, speed);
        } else {
            func_005658B0(0, o, 0, 0x13, speed);
        }
        func_00565790(0x20, o, 2, speed, 0);
        break;
    case 0x12D:
        func_00565790(0x28, o, 0, speed, 0);
        break;
    case 0x12E:
        func_005659F0(0x1E, o, 0, 1, speed);
        func_005658B0(0x1E, o, 2, 3, speed);
        func_00565C80(0x1A, o, 2, 0, speed);
        func_00565C80(0x20, o, 3, 0, speed);
        break;
    case 0x12F:
        func_005659F0(0xE, o, 0, 1, speed);
        func_005658B0(8, o, 2, 3, speed);
        func_00565C80(0xC, o, 2, 0, speed);
        func_00565C80(0x14, o, 3, 0, speed);
        break;
    case 0x130:
        func_00565C80(0, o, 3, 0, speed);
        func_005658B0(0xE, o, 2, 0xA, speed);
        func_005658B0(0x32, o, 2, 0xA, speed);

        break;
    }
}
#endif

/* A coin in the air. */
typedef struct {
    u8 unk0[8];
    u8 step;            /* 0x08 */
    u8 unk9[0xC - 9];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    u8 unk10[0x28 - 0x10];
    DrawObjFull *who;   /* 0x28 */
    ItemObj *coin;      /* 0x2C */
    u8 unk30[0x70 - 0x30];
    Vec3 pos;           /* 0x70: where it goes up from */
} CoinTask;

typedef struct {
    f32 v;
    s32 frame;          /* (-1: the end) */
} CoinKey;

extern Vec3 D_006D79B0;
extern f32 D_00239D30;          /* 2 pi */
extern CoinKey *D_0023A910[2];  /* its turn and its height, by frame */
void func_0018F7C0(f32 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_00191590(f32 *v, f32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 func_005436F0(void *p);
void *func_00543800(void *owner, void *fn);
ItemObj *func_00560E80(s32 id, s32 a);
s32 func_005609F0(ItemObj *o);

/* Jim's coin (item 0x193): up and down again, as long as he goes on with it. */
void func_005A8590(CoinTask *t);
#ifdef NON_MATCHING   /* first draft */
#ifdef VERSION_F2
void F2_func_005B3B70(u8 *who, u8 *coin);
#endif
void func_005A8590(CoinTask *t) {
    DrawObjFull *o = t->who;
    ItemObj *coin = t->coin;
    CoinKey *k;
    Vec3 ofs;
    f32 v[2];
    s32 n;
    s32 i;

    if (!(o->act[0] == 1 && (o->act[1] == 0xB6 || o->act[1] == 0x40) && o->unk212 == 0x125)) {
        t->step = 0xFF;
    }
    switch (t->step) {
    case 0:
        t->step++;
        t->key = 0;
        t->frame = 0;
        t->coin = func_00560E80(0x193, 0);
        if (t->coin == NULL) {
            t->step = 0xFF;
            return;
        }
        ofs = D_006D79B0;
        func_00191590(&ofs.x, D_00239D30 * (u16)o->unk92 / 65536.0f);
        func_003404F0(&t->pos.x, o->unk38, &ofs.x);
        coin = t->coin;
        coin->flags |= 0x80000000;
#ifdef VERSION_F2
        F2_func_005B3B70((u8 *)o, (u8 *)coin);     /* (its glint) */
#endif
        /* fallthrough */
    case 1:
        for (n = 0; n < D_00306590.unkC + 1; n++) {
            if (t->frame == 0x62) {
                coin->flags &= 0x7FFFFFFF;
            }
            for (i = 0; i < 2; i++) {
                k = &D_0023A910[i][t->key];
                v[i] = (k[1].v - k[0].v) * (t->frame - k[0].frame) / (k[1].frame - k[0].frame) + k[0].v;
            }
            t->frame++;
            if (t->frame >= k[1].frame) {
                t->key++;
                k++;
            }
            if (k[1].frame < 0) {
                t->step++;
            }
            func_0018F7C0(coin->mat);
            func_0018FAD0(v[0], coin->mat);
            coin->pos[0] = t->pos.x;
            coin->pos[1] = t->pos.y + v[1];
            coin->pos[2] = t->pos.z;
        }
        break;
    default:
        if (t->coin != NULL) {
            func_005609F0(t->coin);
        }
        func_005436F0(t);
        break;
    }
}
#endif

/* Jim's coin comes at a motion's frame. */
void func_00565AD0(s32 frame, DrawObjFull *o, f32 speed) {
    if (o->unkB98 == 2 && func_00543460(o, 1, frame, speed)) {
        func_00543800(o, func_005A8590);
    }
}

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "job.h"
#include "jobtasks.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#include "zone.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

char *func_005C1150(u8 i);
char *func_006B59B0(void);
extern char *D_0023BE94;
extern f32 D_006D7600[][3];
extern f32 D_006D7660[][3];
extern f32 D_006D76F0[][3];
extern f32 D_006E76F0[][4][6];
extern s16 D_0023BE90;
extern s16 D_006E77E0[];
extern s32 D_0038965C[];
extern s64 D_0023AB78;
extern s64 D_0023AB80;
extern s64 D_0023AB88;
extern s64 D_0023AB90;
extern s64 D_0023AB98;
extern s8 D_0048BF50[];
extern u16 D_003967D6[][0x1E];
extern u8 D_00389695[];
extern u8 D_00389741;
extern u8 D_00389748[];
extern u8 F2_D_00719550[];
s16 func_005C1240(DrawObjFull *o);
s32 func_001AF540(DrawObjFull *o);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_005510C0(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_00635970(DrawObjFull *o);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_005C1270(u8 i, DrawObjFull *o, DrawObjFull *to, s32 a);
s8 func_0062CDE0(DrawObjFull *o, u8 item);
void *memset(void *p, s32 c, u32 n);
void F2_func_005F6260(s32 arg0, DrawObjFull *arg1, f32 fparg0);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_001B70B0(f32 *pos, s32 id);
void func_001B7310(DrawObjFull *o, s32 se);
void func_00571B40(Job *j, DrawObjFull *o);
void func_00578850(Thing *t);
void func_00578910(Thing *t, EnemySet *e);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00580430(Thing *t);
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_00581560(u8 i);
void func_00588E30(Job *j);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005C15E0(DrawObjFull *p);
void func_005E8620(Thing *t, f32 speed);
void func_005EF060(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F0730(Thing *t);
void func_005F10B0(Thing *t);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005FF730(DrawObjFull *o);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00635920(DrawObjFull *o);
void func_0064E600(s32 i, s32 take, s16 value);
void func_00666E00(Thing *t);
void func_00676B70(Thing *t);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_00697650(Thing *t);
void func_006977D0(Thing *t);
void func_00697930(Thing *t, u8 act, u8 step);
void func_006979D0(Thing *t);
void func_006B98C0(char *s, s32 t);



void func_005E8620(Thing *t, f32 speed) {
    u8 frame[0x70];
    s32 temp_s0_10;
    s32 temp_s0_11;
    s32 temp_s0_12;
    s32 temp_s0_13;
    s32 temp_s0_14;
    s32 temp_s0_15;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_s0_8;
    s32 temp_s0_9;
    s64 temp_s0;

    u16 temp_v1;

    FIELD(frame, s64, 0x68) = D_0023AB78;
    FIELD(frame, s64, 0x60) = D_0023AB80;
    FIELD(frame, s64, 0x58) = D_0023AB88;
    FIELD(frame, s64, 0x50) = D_0023AB90;
    FIELD(frame, s64, 0x48) = D_0023AB98;
    temp_v1 = (u16)t->layers[0].frame;
    temp_s0 = t->unkC38 == 0x81;
    switch (temp_v1) {
    case 0x64:
        func_00578DB0(0x20, t, 0x1E, 0, speed);
        func_00578DB0(0x6E, t, 0x1E, 0, speed);
        break;
    case 0x65:
        func_00578DB0(0x30, t, 0x1E, 0, speed);
        break;
    case 0x96:
        temp_s0_2 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x1C, t, temp_s0_2, 0, speed);
        func_00578DB0(0x54, t, temp_s0_2, 0, speed);
        break;
    case 0x97:
        temp_s0_3 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x60);
        func_00578DB0(0x12, t, temp_s0_3, 0, speed);
        func_00578DB0(0x2A, t, temp_s0_3, 0, speed);
        break;
    case 0x98:
        temp_s0_4 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x12, t, temp_s0_4, 0, speed);
        func_00578DB0(0x48, t, temp_s0_4, 0, speed);
        break;
    case 0x99:
        temp_s0_5 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x1E, t, temp_s0_5, 0, speed);
        func_00578DB0(0x3C, t, temp_s0_5, 0, speed);
        break;
    case 0x9A:
        temp_s0_6 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x18, t, temp_s0_6, 0, speed);
        func_00578DB0(0x38, t, temp_s0_6, 0, speed);
        break;
    case 0x9B:
    case 0x9C:
        temp_s0_7 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x16, t, temp_s0_7, 0, speed);
        func_00578DB0(0x2A, t, temp_s0_7, 0, speed);
        break;
    case 0x9E:
        func_00578DB0(0, t, FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x48), 0, speed);
        if (temp_s0 != 0) {
            func_00578DB0(8, t, 0x11, 0, speed);
        }
        break;
    case 0x9F:
        func_00578DB0(2, t, FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x58), 0, speed);
        break;
    case 0xA2:
        func_00578DB0(0x30, t, 0x19, 0, speed);
        func_00578DB0(0x96, t, 0x19, 0, speed);
        break;
    case 0xA3:
        func_00578DB0(0, t, 0x11, 0, speed);
        break;
    case 0xA4:
        temp_s0_8 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x30, t, temp_s0_8, 0, speed);
        func_00578DB0(0x7A, t, temp_s0_8, 0, speed);
        break;
    case 0xA6:
    case 0xA5:
        func_00578DB0(0x14, t, 0x19, 0, speed);
        func_00578DB0(0x28, t, 0x19, 0, speed);
        break;
    case 0xFA:
        if (temp_s0 != 0) {
            func_00578DB0(0x1E, t, 0x11, 0, speed);
        }
        func_00578DB0(0x32, t, 0xA, 0, speed);
        func_00578DB0(0x36, t, 8, 0, speed);
        func_00578DB0(0x3C, t, 0xA, 0, speed);
        func_00578DB0(0x5E, t, 0x11, 0, speed);
        break;
    case 0xFB:
        func_00578DB0(0xE, t, 0xA, 0, speed);
        break;
    case 0x131:
        temp_s0_9 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50);
        func_00578DB0(0x3E, t, temp_s0_9, 0, speed);
        func_00578DB0(0x54, t, temp_s0_9, 0, speed);
        F2_func_005F6260(0x3E, (DrawObjFull *) t, speed);
        break;
    case 0x132:
        temp_s0_10 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50);
        func_00578DB0(0x36, t, temp_s0_10, 0, speed);
        func_00578DB0(0x52, t, temp_s0_10, 0, speed);
        F2_func_005F6260(0x36, (DrawObjFull *) t, speed);
        break;
    case 0x133:
    case 0x134:
        if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
            func_00578DB0(6, t, 0x1D, 0, speed);
        }
        break;
    case 0x138:
    case 0x139:
        func_00578DB0(0x20, t, FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50), 0, speed);
        break;
    case 0x13A:
        temp_s0_11 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 3) & 0xFFFF;
        if (temp_s0_11 == 0) {
            func_00578DB0(0x32, t, 0x1D, 0, speed);
        }
        if (temp_s0_11 == 1) {
            func_00578DB0(0x64, t, 0x1D, 0, speed);
        }
        if (temp_s0_11 == 2) {
            func_00578DB0(0xB4, t, 0x1D, 0, speed);
        }
        break;
    case 0x13B:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0x19, 0, speed);
        func_00578DB0(0x10, t, 0x19, 0, speed);
        func_00578DB0(0x1E, t, 0x19, 0, speed);
        func_00578DB0(0x2E, t, 0x19, 0, speed);
        break;
    case 0x13C:
        func_00578DB0(0x1E, t, 0x11, 0, speed);
        break;
    case 0x13D:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1E, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0xA8, t, 4, 0, speed);
        break;
    case 0x13E:
        temp_s0_12 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x66, t, temp_s0_12, 0, speed);
        func_00578DB0(0x80, t, temp_s0_12, 0, speed);
        break;
    case 0x13F:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1E, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0xAA, t, 4, 0, speed);
        break;
    case 0x140:
        temp_s0_13 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x68);
        func_00578DB0(0x5C, t, temp_s0_13, 0, speed);
        func_00578DB0(0x7A, t, temp_s0_13, 0, speed);
        break;
    case 0x143:
        temp_s0_14 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50);
        func_00578DB0(4, t, temp_s0_14, 0, speed);
        func_00578DB0(0x14, t, temp_s0_14, 0, speed);
        F2_func_005F6260(4, (DrawObjFull *) t, speed);
        break;
    case 0x15E:
        temp_s0_15 = FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50);
        func_00578DB0(0xA, t, temp_s0_15, 0, speed);
        func_00578DB0(0x2E, t, temp_s0_15, 0, speed);
        break;
    case 0x161:
        func_00578DB0(0x34, t, FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50), 0, speed);
        break;
    case 0x165:
    case 0x162:
        func_00578DB0(0x3C, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        break;
    case 0x163:
    case 0x166:
        func_00578DB0(0x2E, t, 0x1C, 0, speed);
        func_00578DB0(0x44, t, 0x1C, 0, speed);
        func_00578DB0(0x68, t, 0x1C, 0, speed);
        func_00578DB0(0xC8, t, 0x1C, 0, speed);
        break;
    case 0x164:
        func_00578DB0(0x28, t, FIELD(((((s8)(temp_s0)) * 4) + (s32)frame), s32, 0x50), 0, speed);
        break;
    }
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "leech.h"
#include "message.h"
#include "motion.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

extern MsgWork *D_0023BE7C;
extern Vec3 D_006D6310;
extern Vec4f *D_0023AB70[];
extern s16 D_0070E538;
extern s32 D_0070E534;
extern s32 D_0070E540;
extern s32 D_007122A0[32];
extern s64 D_0023A838;
extern u16 *D_006F4B70[];
extern u32 D_003938E8;
extern u8 *D_0023A948[2];
extern u8 *D_006FC680[];
extern u8 D_0035FE60[];
extern u8 D_0035FE64[];
extern u8 D_004747C1[];
extern u8 D_004747D4[];
extern u8 D_0070E530[];
extern u8 D_0071A05A[];
extern u8 F2_D_002496F0[];
extern u8 F2_D_0075D10A[];
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1240(DrawObjFull *o);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00540F40(s16 weapon, u8 item);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s32 func_005E6050(void *t, u32 want, u32 skip, s32 open);
s32 func_0062C240(Thing *t);
s32 func_00635970(DrawObjFull *o);
s32 func_006375B0(DrawObjFull *o, u8 a, u8 b);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_006C3270(Thing *t, const f32 *to, u16 heading, u16 frames);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_00584870(u8 i);
u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B70B0(f32 *pos, s32 id);
void func_005400A0(s32 a, s32 b, s32 c);
void func_0054F1C0(DrawObjFull *o);
void func_0057B140(Thing *t);
void func_0057D650(Thing *t, u8 act, u8 step);
void func_0057D6A0(Thing *t);
void func_0057DE60(Thing *t, s32 motion, f32 start);
void func_0057E1E0(Thing *t);
void func_00595250(Zone *z);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005BEC50(void);
void func_005C4260(void);
void func_005D7160(Thing *t);
void func_005D8650(Thing *t, u8 act, u8 kind);

void func_00635920(DrawObjFull *o);
void func_00681570(void *k, s8 i);
void func_00683590(void *o, u8 n);
void func_006C2F60(Thing *t);
void func_006C31B0(Thing *t, s8 room, u8 door);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);

void func_00681570(void *k, s8 i) {
    u8 frame[0x70];
    Vec3 v;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    s32 *temp_s0_2;
    s64 temp_s0;
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v0_5;

    u8 temp_v0_6;

    if (FIELD(k, s16, 6) == 0) {
        temp_s0 = (s8)(i);
        FIELD((D_0035FE60 + (temp_s0 * 8)), u8 *, 0) = k;
        if ((k != NULL) && (D_007122A0 != NULL)) {
            temp_v0 = FIELD(k, u8, 0x24);
            if ((s32)temp_v0 >= 0) {
                var_f1 = (f32)temp_v0;
            } else {
                var_f1 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
            }
            v.x = var_f1 / 255.0f;
            temp_v0_2 = FIELD(k, u8, 0x25);
            if ((s32)temp_v0_2 >= 0) {
                var_f1_2 = (f32)temp_v0_2;
            } else {
                var_f1_2 = 2.0f * (f32)((temp_v0_2 >> 1) | (temp_v0_2 & 1));
            }
            v.y = var_f1_2 / 255.0f;
            temp_v0_3 = FIELD(k, u8, 0x26);
            if ((s32)temp_v0_3 >= 0) {
                var_f1_3 = (f32)temp_v0_3;
            } else {
                var_f1_3 = 2.0f * (f32)((temp_v0_3 >> 1) | (temp_v0_3 & 1));
            }
            FIELD(frame, s32, 0x3C) = 0;
            v.z = var_f1_3 / 255.0f;
            temp_v0_4 = FIELD(k, u8, 0x28);
            if ((s32)temp_v0_4 >= 0) {
                var_f1_4 = (f32)temp_v0_4;
            } else {
                var_f1_4 = 2.0f * (f32)((temp_v0_4 >> 1) | (temp_v0_4 & 1));
            }
            FIELD(frame, f32, 0x40) = var_f1_4 / 255.0f;
            temp_v0_5 = FIELD(k, u8, 0x29);
            if ((s32)temp_v0_5 >= 0) {
                var_f1_5 = (f32)temp_v0_5;
            } else {
                var_f1_5 = 2.0f * (f32)((temp_v0_5 >> 1) | (temp_v0_5 & 1));
            }
            FIELD(frame, f32, 0x44) = var_f1_5 / 255.0f;
            temp_v0_6 = FIELD(k, u8, 0x2A);
            if ((s32)temp_v0_6 >= 0) {
                var_f1_6 = (f32)temp_v0_6;
            } else {
                var_f1_6 = 2.0f * (f32)((temp_v0_6 >> 1) | (temp_v0_6 & 1));
            }
            FIELD(frame, s32, 0x4C) = 0;
            FIELD(frame, f32, 0x48) = var_f1_6 / 255.0f;
            FIELD((frame + 0x50), f32, 0) = FIELD(k, f32, 8);
            FIELD((frame + 0x50), f32, 4) = (f32)FIELD(k, f32, 0xC);
            FIELD((frame + 0x50), f32, 8) = (f32)FIELD(k, f32, 0x10);
            FIELD(frame, f32, 0x60) = FIELD(k, f32, 0x20);
            FIELD(frame, f32, 0x5C) = FIELD(k, f32, 0x2C);
            if (FIELD(k, s8, 1) == 0) {
                FIELD(frame, f32, 0x5C) = 0.0f;
            }
            func_005E5B80((const f32 *)(frame + 0x50), (frame + 0x6F), 0xFF);
            temp_s0_2 = &D_007122A0[temp_s0 & 0x1F];
            memcpy((void *)(*temp_s0_2 + 4), &v.x, 0x34);
            FIELD(*temp_s0_2, u8, 1) = FIELD(frame, u8, 0x6F);
            FIELD(*temp_s0_2, s8, 2) = (s8)((FIELD(k, s16, 4) & 1) + 2);
        }
    } else {
        FIELD((D_0035FE64 + (((s8)(i)) * 8)), u8 *, 0) = k;
    }
}


void func_0054F1C0(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x35;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(o, 0.0f, var_f13, (s16 *) F2_D_002496F0);
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        if (func_0055C030((Thing *) o, 1.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 3:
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


void func_00595250(Zone *z) {
    s32 temp_a0_2;

    u8 *temp_s0;

    temp_s0 = z->who;
    if (FIELD(temp_s0, u8, 2) == 0) {
        switch (z->unk3E) {
        case 2:
            FIELD(temp_s0, s8, 0xAB9) = 0x2A;
            z->unk5A[3] = 0xC8;
            func_005C4260();
            FIELD(temp_s0, s8, 0xAB8) = 1;
            break;
        case 6:
            if ((s16)z->unk5A[3] != 0) {
                z->unk5A[3] = (s16)z->unk5A[3] - ((s16)(func_00540F40((s16)z->unk5A[4], FIELD(temp_s0, u8, 0xC92))));
                if ((s16)z->unk5A[3] <= 0) {
                    FIELD(temp_s0, s8, 0xAB9) = 0x2C;
                    if (func_001AF540((DrawObjFull *) temp_s0) != 0) {
                        func_005400A0(2, 0x28, 0x3C);
                    }
                    temp_a0_2 = z->unk48;
                    if (temp_a0_2 == 0) {
                        func_005403E0((s32)z->u.id, 1);
                    } else if (temp_a0_2 == 1) {
                        if (func_001AF4D0() == 1) {
                            func_005405F0((u32)z->u.id, 1, FIELD(temp_s0, u8, 3));
                        } else {
                            func_005405F0((u32)z->u.id, 1, 0);
                        }
                    }
                    FIELD(temp_s0, s8, 0xAB8) = 1;
                } else {
                    FIELD(temp_s0, s8, 0xAB9) = 0x2B;
                    FIELD(temp_s0, s8, 0xAB8) = 0;
                    func_001B70B0((f32 *) &z->unk50, *D_006FC680[D_00306590.unk1A] | 5);
                }
            }
            break;
        }
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x5C);
        FIELD(temp_s0, f32, 0xABC) = (f32)FIELD(z, f32, 0x50);
        FIELD(temp_s0, f32, 0xAC0) = (f32)FIELD(z, f32, 0x54);
        FIELD(temp_s0, f32, 0xAC4) = (f32)FIELD(z, f32, 0x58);
        FIELD(temp_s0, s8, 0xAB8) = 1;
    }
}

#endif

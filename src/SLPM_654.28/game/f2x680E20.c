#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "motion.h"
#include "thanatos.h"
#include "thing.h"
void func_00551590(u8 how, u8 id, void *o);

typedef struct {
    u8 m[4];
} Motions4;

Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
extern Motions4 D_0023AE18;
extern f32 D_00239CD0;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_0070F540[2][10];
extern s16 F2_D_00249DF4;
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0073C530;
extern s32 D_006FB4A0[];
extern s32 F2_D_0024B1F4;
extern s8 F2_D_0024B1DC;
extern u8 D_003E8230[][0x1170];
extern u8 D_006F7B20[];
extern u8 D_0071A054[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A075[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_0071F59F;
extern u8 F2_D_00726CF0[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 func_00111AF0(s32 arg0, s32 arg1);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00605490(u8 ch, u8 mask);



s32 func_00636F60(DrawObjFull *o);
s32 func_00679430(Thing *t);
s32 func_0068A0B0(Npc *n);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 func_00634640(DrawObjFull *p, s32 a);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00683BF0(Thing *arg0);
void F2_func_00684150(Thing *arg0);
void F2_func_00684390(Thing *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void func_00554600(Thing *t, s32 n);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_005AF010(Thing *t, s8 n);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622660(Obj250L *p);
void func_006726A0(Thing *t);
void func_00674D70(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_00683590(void *o, u8 n);

void F2_func_0069BB50(Npc *arg0) {
    f32 temp_f0;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f12_3;
    f32 var_f12_4;
    f32 var_f12_5;
    f32 var_f12_6;
    f32 var_f12_7;
    f32 var_f12_8;
    s32 temp_s0;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s64 temp_a0;
    s64 temp_v0;
    s32 temp_v1_3;
    s32 temp_v1_2;

    if ((func_0068A0B0(arg0) != 0) && ((s32) arg0->act[2] > 0) && (arg0->unkE >= (0x258 / (s32) D_0023BF7C)) && !(FIELD(F2_D_0024B1F4, f32, 0x40) < 1280.0f)) {
        temp_s0 = arg0->unk92;
        arg0->unk92 = 0;
        if (func_006055F0((Thing *) arg0, (const f32 *)(F2_D_0024B1F4 + 0x38), 0x1554U) != 0) {
            temp_v1 = FIELD(arg0, s16, 0xD70) + 1;
            FIELD(arg0, s16, 0xD70) = temp_v1;
            if (((s16)(temp_v1)) >= 0x1E) {
                arg0->act[0] = 1;
                arg0->act[1] = 5;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unk92 = temp_s0;
                FIELD(arg0, f32, 0xC60) = (f32) FIELD(F2_D_0024B1F4, f32, 0x38);
                FIELD(arg0, f32, 0xC64) = (f32) FIELD(F2_D_0024B1F4, f32, 0x3C);
                FIELD(arg0, f32, 0xC68) = (f32) FIELD(F2_D_0024B1F4, f32, 0x40);
                return;
            }
        }
        arg0->unk92 = temp_s0;
        goto block_8;
    }
block_8:
    temp_v1_2 = arg0->act[2];
    if (temp_v1_2 != 2) {
        if (temp_v1_2 != 1) {
            if (temp_v1_2 != 0) {
                if (temp_v1_2 != 0xFF) {
                    goto block_89;
                }
                arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8) arg0->unkC88[0x1E], 0, F2_D_0024B1DC, arg0->unk92);
                temp_v0 = (s8)(func_006055F0((Thing *) arg0, (f32 *) &arg0->unkC50, 0xAAA0U));
                if (temp_v0 != 0) {
                    arg0->act[2] = 2;
                    arg0->act[3] = 0;
                    if (((s8)(temp_v0)) == -1) {
                        FIELD(arg0, s16, 0xD6C) = -0x1D4;
                        temp_v0_2 = F2_func_0069F940((u8 *) arg0, 5);
                        if (temp_v0_2 >= 0) {
                            var_f12 = (f32) temp_v0_2;
                        } else {
                            var_f12 = 2.0f * (f32) (((u32) temp_v0_2 >> 1) | (temp_v0_2 & 1));
                        }
                        F2_func_0069F480((Thing *) arg0, 5, 0, var_f12, 20.0f);
                    } else {
                        FIELD(arg0, s16, 0xD6C) = 0x1D4;
                        temp_v0_3 = F2_func_0069F940((u8 *) arg0, 6);
                        if (temp_v0_3 >= 0) {
                            var_f12_2 = (f32) temp_v0_3;
                        } else {
                            var_f12_2 = 2.0f * (f32) (((u32) temp_v0_3 >> 1) | (temp_v0_3 & 1));
                        }
                        F2_func_0069F480((Thing *) arg0, 6, 0, var_f12_2, 20.0f);
                    }
                    return;
                }
                arg0->act[2] = 1;
                arg0->act[3] = 0;
                if (F2_D_0073C530 != arg0->unk1F2) {
                    F2_func_0069F480((Thing *) arg0, 2, 0, 0.0f, 10.0f);
                } else {
                    func_0055C030((Thing *) arg0, 1.0f);
                }
                arg0->unkE = 0;
                arg0->unk10 = 0;
                FIELD(arg0, s8, 0xC54) = 0x3B;
                return;
            }
            arg0->act[2] = temp_v1_2 + 1;
            if (F2_D_0073C530 != arg0->unk1F2) {
                F2_func_0069F480((Thing *) arg0, 2, 0, 0.0f, 10.0f);
            } else {
                func_0055C030((Thing *) arg0, 1.0f);
            }
            arg0->unkE = 0;
            arg0->unk10 = 0;
            return;
        }
        F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
        temp_f0 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
        F2_D_0024B1E8 = temp_f0;
        F2_D_0024B1E4 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0));
        temp_v0_4 = arg0->unkC - 1;
        arg0->unkC = temp_v0_4;
        if (((s16)(temp_v0_4)) <= 0) {
            arg0->unkC = 0;
            if (F2_D_0024B1E4 <= 50.0f) {
                FIELD(arg0, s8, 0xD83) = 0;
                arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8) arg0->unkC88[0x1E], 0, F2_D_0024B1DC, arg0->unk92);
                if (arg0->unkC88[0x1F] == 0xFF) {
                    F2_func_0069E9E0(arg0, 0);
                    return;
                }
                FIELD(arg0, s8, 0xC54) = 0x44;
                arg0->act[2] = 1;
                arg0->unkE = F2_D_00249FD0[func_001ADEF0(1) & 0xFFFF & 3];
                arg0->unkE = (s16) ((s16) arg0->unkE / (s32) D_0023BF7C);
                goto block_42;
            }
        }
block_42:
        temp_v1_3 = (s8) arg0->unkC88[7];
        temp_a0 = (s16)(func_00605690((Thing *) arg0, (f32 *) &arg0->unkC50, (s32) arg0->unkBDC[1], 0x6AA4U, (s8) arg0->unkC88[8]));
        if ((temp_v1_3 != -1) && (temp_v1_3 != 1)) {
            if (temp_v1_3 != 0) {

            } else {
                arg0->unk92 += temp_a0;
            }
block_89:
            arg0->unkE += 1;
            arg0->unk10 += 1;
            if (FIELD(arg0, s8, 0xD8A) == 0) {
                if (arg0->unkE >= (0x4B0 / (s32) D_0023BF7C)) {
                    goto block_92;
                }
            } else {
block_92:
                if (F2_func_0069F630(arg0, 0x7F) != 0) {
                    arg0->act[0] = 1;
                    arg0->act[1] = 5;
                    arg0->act[2] = 0xFF;
                    arg0->act[3] = 0;
                    FIELD(arg0, f32, 0xC60) = (*(f32 *)&arg0->unkD2C);
                    FIELD(arg0, f32, 0xC64) = (f32) FIELD(arg0, f32, 0xD34);
                    FIELD(arg0, f32, 0xC68) = (f32) FIELD(arg0, f32, 0xD38);
                }
            }
            if (arg0->unk10 >= (0xB4 / (s32) D_0023BF7C)) {
                arg0->unk10 = 0;
                temp_v0_5 = arg0->unk544;
                if (temp_v0_5 < 0x7D00) {
                    arg0->unk544 = temp_v0_5 + 0x64;
                    FIELD(arg0, s16, 0xD7A) = (s16) (FIELD(arg0, s16, 0xD7A) + 0x64);
                }
            }
            func_0055C030((Thing *) arg0, 1.0f);
        } else {
            arg0->act[2] = 2;
            if (arg0->unkC88[0x1F] == 0xF) {
                FIELD(arg0, s16, 0xD6C) = 0x1D4;
                temp_v0_6 = F2_func_0069F940((u8 *) arg0, 5);
                if (temp_v0_6 >= 0) {
                    var_f12_3 = (f32) temp_v0_6;
                } else {
                    var_f12_3 = 2.0f * (f32) (((u32) temp_v0_6 >> 1) | (temp_v0_6 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 6, 0, var_f12_3, 20.0f);
            } else {
                FIELD(arg0, s16, 0xD6C) = -0x1D4;
                temp_v0_7 = F2_func_0069F940((u8 *) arg0, 6);
                if (temp_v0_7 >= 0) {
                    var_f12_4 = (f32) temp_v0_7;
                } else {
                    var_f12_4 = 2.0f * (f32) (((u32) temp_v0_7 >> 1) | (temp_v0_7 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 5, 0, var_f12_4, 20.0f);
            }
        }
    } else {
        arg0->unk92 += FIELD(arg0, s16, 0xD6C);
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] = 1;
            if (arg0->unk1F2 == 0x78) {
                temp_v0_8 = F2_func_0069F940((u8 *) arg0, 5);
                if (temp_v0_8 >= 0) {
                    var_f12_5 = (f32) temp_v0_8;
                } else {
                    var_f12_5 = 2.0f * (f32) (((u32) temp_v0_8 >> 1) | (temp_v0_8 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_5, 20.0f);
            } else {
                temp_v0_9 = F2_func_0069F940((u8 *) arg0, 6);
                if (temp_v0_9 >= 0) {
                    var_f12_6 = (f32) temp_v0_9;
                } else {
                    var_f12_6 = 2.0f * (f32) (((u32) temp_v0_9 >> 1) | (temp_v0_9 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_6, 20.0f);
            }
        }
        if (func_006055F0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x1554U) != 0) {
            arg0->act[2] = 1;
            if (arg0->unk1F2 == 0x78) {
                temp_v0_10 = F2_func_0069F940((u8 *) arg0, 5);
                if (temp_v0_10 >= 0) {
                    var_f12_7 = (f32) temp_v0_10;
                } else {
                    var_f12_7 = 2.0f * (f32) (((u32) temp_v0_10 >> 1) | (temp_v0_10 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_7, 20.0f);
            } else {
                temp_v0_11 = F2_func_0069F940((u8 *) arg0, 6);
                if (temp_v0_11 >= 0) {
                    var_f12_8 = (f32) temp_v0_11;
                } else {
                    var_f12_8 = 2.0f * (f32) (((u32) temp_v0_11 >> 1) | (temp_v0_11 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_8, 20.0f);
            }
        }
    }
}

#endif

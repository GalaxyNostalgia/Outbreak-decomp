#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "message.h"
#include "motion.h"
#include "npc.h"
#include "script.h"
#include "task.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
extern u8 D_006E4A10[];
void func_00551590(u8 how, u8 id, void *o);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_00636F60(DrawObjFull *o);

typedef struct {
    u8 m[4];
} Motions4;

ItemInfo *func_00583E30(u8 i);
Npc *func_006510E0(s32 back);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
extern DrawObjFull *D_0023BE04;
extern Motions4 D_0023AE18;
extern MsgWork *D_0023BE7C;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern f32 D_00239D14;
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_007195E0[][3];
extern s16 D_0023BDFC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_0070F540[2][10];
extern s16 F2_D_00249DF4;
extern s16 F2_D_00249FC8[];
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0073C530;
extern s16 F2_D_0073C536;
extern s16 F2_D_0073C57E;
extern s16 F2_D_0073C58A;
extern s16 F2_D_0073C59C;
extern s16 F2_D_0073C5A2;
extern s32 *D_00217084[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_007350C4;
extern s8 F2_D_0024B1DC;
extern u16 D_0048AFB4[][6];
extern u32 D_0023BE14;
extern u8 D_0023A8F0[];
extern u8 D_003E8230[][0x1170];
extern u8 D_004747C1[];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_006D6D70[];
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006DAE00[];
extern u8 D_006F7B20[];
extern u8 D_0071A054[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A075[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_00308096;
extern u8 F2_D_00717378[];
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern u8 F2_D_0071CA50[];
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
extern u8 F2_D_0071F59F;
extern u8 F2_D_00726CF0[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
extern void (*D_006D5C30[])(s32 a0);
extern void (*F2_D_00720238[])(s32 a0);
extern void (*F2_D_00720258[])(s32 a0, s32 a1);
extern void *D_00360AE0[16][7];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 func_00191B50(f32 y, f32 x);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_0069C390(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 F2_func_0069C5C0(u8 *arg0);
s32 F2_func_0069C620(u8 *arg0);
s32 F2_func_0069E4E0(Npc *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069F590(Npc *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F850(u8 *arg0);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001ABE10(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);


s32 func_0060E0D0(Thing *t, u16 *list);





s32 func_00679430(Thing *t);
s32 func_0068A0B0(Npc *n);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s8 func_005B8940(Thing *t);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_00542290(Obj250L *p);
void *memset(void *p, s32 c, u32 n);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_005677F0(u8 *arg0);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005C2DA0(void);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00658A80(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_00675710(Thing *arg0);
void F2_func_00675730(Thing *arg0);
void F2_func_00683BF0(Thing *arg0);
void F2_func_00684150(Thing *arg0);
void F2_func_00684390(Thing *arg0);
void F2_func_006994C0(Npc *arg0);
void F2_func_0069B530(Thing *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069C590(u8 *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069EDF0(u8 *arg0, s32 arg1);
void F2_func_0069EEE0(u8 *arg0);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_0069FA90(s32 arg0, u8 *arg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00542030(Obj250L *p);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_00554600(Thing *t, s32 n);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_00561160(void *obj, u16 id);
void func_00562F10(ItemObj *o);
void func_00590B40(s32 a);
void func_005921B0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00593FA0(void *a);
void func_005A8B10(Task *t);
void func_005A8D50(Zone *z);
void func_005AF010(Thing *t, s8 n);
void func_005DDFB0(Thing *t);
void func_005ECFA0(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2F30(Thing *t);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00621540(Obj250L *p);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622660(Obj250L *p);
void func_006726A0(Thing *t);
void func_00674D70(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_00683590(void *o, u8 n);

void F2_func_006994C0(Npc *arg0) {
    f32 temp_f0;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f12_3;
    f32 var_f12_4;
    s32 temp_s0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s64 temp_a0_3;
    s32 temp_v1_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 temp_v1_2;

    if (FIELD(arg0, u8, 0xD83) == 0) {
        if (FIELD(arg0, u8, 0xD85) != 0) {
            if (func_0068A0B0(arg0) != 0) {
                temp_s0 = arg0->unk92;
                arg0->unk92 = 0;
                if (func_006055F0((Thing *) arg0, (f32 *)(F2_D_0024B1F4 + 0x38), 0x1554U) != 0) {
                    temp_v1 = FIELD(arg0, s16, 0xD70) + 1;
                    FIELD(arg0, s16, 0xD70) = temp_v1;
                    if (((s16)(temp_v1)) >= 0x1E) {
                        arg0->act[0] = 1;
                        arg0->act[1] = 5;
                        arg0->act[2] = 0xFF;
                        arg0->act[3] = 0;
                        arg0->unk92 = temp_s0;
                        return;
                    }
                    goto block_7;
                }
                FIELD(arg0, s16, 0xD70) = 0;
block_7:
                arg0->unk92 = temp_s0;
                goto block_8;
            }
            goto block_9;
        }
block_8:
block_9:
        if (func_00604000((Thing *) arg0, 0xFA) != 0) {
            F2_func_0069EEE0((u8 *) arg0);
            if (arg0->act[0] == 1) {
                if (arg0->act[1] != 0) {
                    goto block_13;
                }
                goto block_15;
            }
block_13:
            func_0055C030((Thing *) arg0, 1.0f);
            return;
        }
block_15:
        FIELD(arg0, u8, 0xD83) = 1U;
        FIELD(arg0, s16, 0xD6E) = 0x1E;
        goto block_16;
    }
block_16:
    FIELD(arg0, s8, 0xD89) = 1;
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                if (temp_a0 != 0xFF) {
                    goto block_72;
                }
                if (FIELD(arg0, u8, 0xBC4) != 0xFF) {
                    arg0->unkC88[0x1F] = FIELD(arg0, u8, 0xBC7);
                    func_00602250((f32 *) &arg0->unkC50, arg0->unkC88[0x1F]);
                    arg0->unkD2C = FIELD(arg0, s32, 0xC60);
                    FIELD(arg0, f32, 0xD34) = (f32) FIELD(arg0, f32, 0xC64);
                    FIELD(arg0, f32, 0xD38) = (f32) FIELD(arg0, f32, 0xC68);
                    arg0->unkC88[0x1F] = func_00602A20((f32 *) &arg0->unkC50, (f32 *) &arg0->unkD2C, arg0->unk38);
                    goto block_25;
                }
                arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8) arg0->unkC88[0x1E], 0, F2_D_0024B1DC, arg0->unk92);
                if (arg0->unkC88[0x1F] == 0xFF) {
                    F2_func_0069E9E0(arg0, 0);
                    return;
                }
block_25:
                arg0->act[2] = 1;
                arg0->act[3] = 0;
                if (F2_D_0073C530 != arg0->unk1F2) {
                    F2_func_0069F480((Thing *) arg0, 2, 0, 0.0f, 10.0f);
                } else {
                    func_0055C030((Thing *) arg0, 1.0f);
                }
                arg0->unkE = F2_D_00249FD0[func_001ADEF0(1) & 0xFFFF & 3];
                arg0->unkE = (s16) ((s16) arg0->unkE / (s32) D_0023BF7C);
                FIELD(arg0, s8, 0xC54) = 0x3B;
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            if (F2_D_0073C530 != arg0->unk1F2) {
                temp_v0 = F2_func_0069F850((u8 *) arg0);
                if (temp_v0 >= 0) {
                    var_f12 = (f32) temp_v0;
                } else {
                    var_f12 = 2.0f * (f32) (((u32) temp_v0 >> 1) | (temp_v0 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 2, 0, var_f12, 20.0f);
            } else {
                func_0055C030((Thing *) arg0, 1.0f);
            }
            arg0->unkD2C = FIELD(arg0, s32, 0xC60);
            FIELD(arg0, f32, 0xD34) = (f32) FIELD(arg0, f32, 0xC64);
            FIELD(arg0, f32, 0xD38) = (f32) FIELD(arg0, f32, 0xC68);
            FIELD(arg0, u8, 0xBC6) = 0U;
            arg0->unkC = (s16) (0x3C / (s32) D_0023BF7C);
            arg0->unkE += (s16)((0x78 / (s32) D_0023BF7C));
            return;
        }
        F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
        temp_f0 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
        F2_D_0024B1E8 = temp_f0;
        if (func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0)) < 50.0f) {
            FIELD(arg0, u8, 0xD83) = 0U;
            if (FIELD(arg0, u8, 0xBC4) != 0xFF) {
                temp_v1_2 = FIELD(arg0, u8, 0xBC6);
                temp_a0_2 = arg0->unkC88[0x1F];
                if (temp_a0_2 == FIELD((temp_v1_2 + (u8 *)arg0), u8, 0xBC4)) {
                    FIELD(arg0, u8, 0xBC6) = (u8) (temp_v1_2 ^ 1);
                    arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                    temp_v0_2 = FIELD((FIELD(arg0, u8, 0xBC6) + (u8 *)arg0), u8, 0xBC4);
                    FIELD(arg0, u8, 0xBC7) = temp_v0_2;
                    arg0->unkC88[0x1F] = temp_v0_2;
                    func_00602250((f32 *) &arg0->unkD2C, arg0->unkC88[0x1F]);
                    arg0->unkC88[0x1F] = func_00602A20((f32 *) &arg0->unkC50, (f32 *) &arg0->unkD2C, arg0->unk38);
                } else {
                    arg0->unkC88[0x1E] = temp_a0_2;
                    arg0->unkC88[0x1F] = func_00602A20((f32 *) &arg0->unkC50, (f32 *) &arg0->unkD2C, arg0->unk38);
                }
                goto block_47;
            }
            arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
            arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8) arg0->unkC88[0x1E], 0, F2_D_0024B1DC, arg0->unk92);
            if (arg0->unkC88[0x1F] == 0xFF) {
                func_0055C030((Thing *) arg0, 1.0f);
                F2_func_0069E9E0(arg0, 0);
                return;
            }
block_47:
            FIELD(arg0, s8, 0xC54) = 0x44;
            arg0->act[2] = 1;
            arg0->unkE = F2_D_00249FD0[func_001ADEF0(1) & 0xFFFF & 3];
            arg0->unkE = (s16) ((s16) arg0->unkE / (s32) D_0023BF7C);
            goto block_48;
        }
block_48:
        temp_v0_3 = arg0->unkE - 1;
        arg0->unkE = temp_v0_3;
        if (((s16)(temp_v0_3)) <= 0) {
            func_0055C030((Thing *) arg0, 1.0f);
            F2_func_0069E9E0(arg0, 0);
            return;
        }
        temp_v1_3 = (s8) arg0->unkC88[7];
        temp_a0_3 = (s16)(func_00605690((Thing *) arg0, (f32 *) &arg0->unkC50, (s32) arg0->unkBDC[1], 0x6AA4U, (s8) arg0->unkC88[8]));
        if (temp_v1_3 != -1) {
            if (temp_v1_3 != 1) {
                if (temp_v1_3 != 0) {

                } else {
                    arg0->unk92 += temp_a0_3;
                }
            } else {
                arg0->act[2] = 2;
                FIELD(arg0, s16, 0xD6C) = 0x1D4;
                temp_v0_4 = F2_func_0069F940((u8 *) arg0, 6);
                if (temp_v0_4 >= 0) {
                    var_f12_2 = (f32) temp_v0_4;
                } else {
                    var_f12_2 = 2.0f * (f32) (((u32) temp_v0_4 >> 1) | (temp_v0_4 & 1));
                }
                F2_func_0069F480((Thing *) arg0, 6, 0, var_f12_2, 20.0f);
            }
block_72:
            func_0055C030((Thing *) arg0, 1.0f);
        } else {
            arg0->act[2] = 2;
            FIELD(arg0, s16, 0xD6C) = -0x1D4;
            temp_v0_5 = F2_func_0069F940((u8 *) arg0, 5);
            if (temp_v0_5 >= 0) {
                var_f12_3 = (f32) temp_v0_5;
            } else {
                var_f12_3 = 2.0f * (f32) (((u32) temp_v0_5 >> 1) | (temp_v0_5 & 1));
            }
            F2_func_0069F480((Thing *) arg0, 5, 0, var_f12_3, 20.0f);
        }
    } else {
        arg0->unk92 += FIELD(arg0, s16, 0xD6C);
        func_0055C030((Thing *) arg0, 1.0f);
        if (func_006055F0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x4718U) != 0) {
            arg0->act[2] = 1;
            temp_v0_6 = F2_func_0069F850((u8 *) arg0);
            if (temp_v0_6 >= 0) {
                var_f12_4 = (f32) temp_v0_6;
            } else {
                var_f12_4 = 2.0f * (f32) (((u32) temp_v0_6 >> 1) | (temp_v0_6 & 1));
            }
            F2_func_0069F480((Thing *) arg0, 2, 0, var_f12_4, 20.0f);
        }
    }
}


void F2_func_0069B530(Thing *arg0) {
    s32 sp2C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    s32 temp_v0_2;
    s64 temp_v0;
    s32 temp_a2;

    temp_a2 = arg0->act[2];
    if (temp_a2 != 4) {
        if ((temp_a2 != 3) && (temp_a2 != 2)) {
            if (temp_a2 != 1) {
                if (temp_a2 != 0) {
                    if (temp_a2 != 0xFF) {
                        goto block_37;
                    }
                    arg0->act[2] = 1;
                    arg0->act[3] = 0;
                    arg0->unkE = (s16) (0x12C / (s32) D_0023BF7C);
                    if (func_00549860(arg0->pos, (f32 *) &arg0->pushB.unk2[0xC], 0x20FFFF, 0, sp2C) == 0) {
                        arg0->unkC44[0] = FIELD(arg0, f32, 0xD30);
                        arg0->unkC44[1] = FIELD(arg0, f32, 0xD34);
                        arg0->unkC44[2] = FIELD(arg0, f32, 0xD38);
                        goto block_12;
                    }
                    arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *) &arg0->pushB.unk2[0xC], arg0->pos);
                    if (arg0->unkC9B == 0xFF) {
                        F2_func_0069E9E0((Npc *) arg0, 0);
                        return;
                    }
block_12:
                    arg0->unkC36 = 0x3B;
                    if (F2_D_0073C536 != (u16) arg0->layers[0].frame) {
                        F2_func_0069F480(arg0, 3, 0, 0.0f, 10.0f);
                        if (arg0->def == 0) {
                            arg0->parts[0x21] = 0;
                            func_005A9960(arg0, 0x92, 1U);
                        }
                    } else {
                        func_0055C030(arg0, 1.0f);
                    }
                    goto block_37;
                }
                arg0->act[2] = temp_a2 + 1;
                arg0->unkD60[0] = -0x8000;
                if (F2_D_0073C536 != (u16) arg0->layers[0].frame) {
                    F2_func_0069F480(arg0, 3, 0, 0.0f, 10.0f);
                    if (arg0->def == 0) {
                        arg0->parts[0x21] = 0;
                        func_005A9960(arg0, 0x92, 1U);
                    }
                } else {
                    func_0055C030(arg0, 1.0f);
                }
                goto block_37;
            }
            F2_D_0024B1EC = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            F2_D_0024B1E8 = temp_f0;
            if (func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0)) <= 50.0f) {
                arg0->unkC9A = (s8) arg0->unkC9B;
                if (F2_func_0069C5C0((u8 *) arg0) != 0) {
                    if (F2_func_0069C620((u8 *) arg0) != 0) {
                        F2_func_0069C590((u8 *) arg0);
                        return;
                    }
                    arg0->act[2] = 4;
                    arg0->unkC82 = 1;
                    arg0->parts[0x21] |= 1;
                    F2_func_0069F480(arg0, 4, 0, 0.0f, 10.0f);
                    func_0055C4B0(arg0);
                    goto block_37;
                }
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *) &arg0->pushB.unk2[0xC], arg0->pos);
                if (arg0->unkC9B == 0xFF) {
                    F2_func_0069E9E0((Npc *) arg0, 0);
                    return;
                }
                arg0->act[2] = 1;
                arg0->unkE = F2_D_00249FD0[func_001ADEF0(1) & 0xFFFF & 3];
                arg0->unkE = (s16) ((s16) arg0->unkE / (s32) D_0023BF7C);
                goto block_37;
            }
block_37:
            temp_v0 = func_00605690(arg0, arg0->unkC44, (s32) ((s64) (arg0->unkBDA * 0xF000000000000) >> 0x30), 0x8000U, arg0->unkC84);
            arg0->rot[1] += (s16)(temp_v0);
            arg0->unk9A = (s16) temp_v0;
            FIELD(arg0, f32, 0xD1C) = (f32) -(f32) ((s16) arg0->unk9A / 20);
            if (func_0068A0B0((Npc *) arg0) != 0) {
                temp_v0_2 = arg0->unkE - 1;
                arg0->unkE = temp_v0_2;
                if (((s16)(temp_v0_2)) <= 0) {
                    F2_func_0069E9E0((Npc *) arg0, 0);
                }
            }
            func_0055C030(arg0, 1.0f);
        }
    } else {
        func_0055C030(arg0, 1.0f);
        arg0->unkC82 = 1;
        if (F2_func_0069C390((u8 *) arg0, (u8 *) arg0->unkC44, (s32) arg0->unkD60[0], 0x3C) != 0) {
            F2_func_0069C590((u8 *) arg0);
            return;
        }
        F2_D_0024B1EC = arg0->unkC44[0] - arg0->pos[0];
        temp_f0_2 = arg0->unkC44[2] - arg0->pos[2];
        F2_D_0024B1E8 = temp_f0_2;
        if (func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0_2 * temp_f0_2)) <= 10.0f) {
            F2_func_0069C590((u8 *) arg0);
        }
    }
}


s32 F2_func_0069E4E0(Npc *arg0) {
    u8 frame[0x40];
    s64 temp_s0;

    s64 temp_v0;

    if (!(func_0068A0B0(arg0) & 0xFF)) {
        if (arg0->act[0] == 1) {
            if (arg0->act[1] == 6) {
                return 0;
            }
            if ((arg0->act[0] == 1) && (arg0->act[1] == 4)) {
                return 0;
            }
            goto block_9;
        }
        if ((arg0->act[0] == 1) && (arg0->act[1] == 4)) {
            return 0;
        }
        goto block_9;
    }
block_9:
    F2_D_0024B1F0 = (s32)(func_00605D80((Thing *) arg0));
    FIELD(arg0, s32, 0x11C) = (s32)F2_D_0024B1F0;
    func_00346DE0(arg0, (u8 *) F2_D_0024B1F0, (Rot4 *)(frame + 0x38));
    arg0->unkB1F = ((u32)((arg0->unk92 - FIELD(frame, Rot4, 0x38).v[1]) & 0xFFFF) >> 0xD) & 0xFFFF;
    temp_s0 = (s8)(func_0060F0C0((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F0, 0x3E8));
    D_006F74F0[arg0->unkF4[0x4D]]((Thing *) arg0, 0x21);
    FIELD(arg0, s8, 0xD82) = 0;
    func_006352F0((DrawObjFull *) F2_D_0024B1F0);
    temp_v0 = (s8)(temp_s0);
    if (temp_v0 != 2) {
        if (temp_v0 != 1) {
            switch (arg0->unkF4[0x4C]) {
            case 0:
                if (F2_D_0073C58A != arg0->unk1F2) {
                    F2_func_0069FA90((s32)F2_D_00249FC0, (u8 *) &arg0->unkCE8);
                }
                break;
            case 1:
            case 2:
                if ((arg0->unk1F2 != F2_D_0073C59C) && (arg0->unk1F2 != F2_D_0073C5A2)) {
                    if (F2_D_0073C57E != arg0->unk1F2) {
                        if (F2_D_0073C58A == arg0->unk1F2) {
                            goto block_31;
                        }
                        arg0->act[0] = 3;
                        arg0->act[1] = 2;
                        arg0->act[2] = 0xFF;
                        arg0->act[3] = 0;
                        func_006057B0((Thing *) arg0, FIELD(arg0, u8, 0xC41));
                        FIELD(arg0, s16, 0xD7C) = (s16)(0x78 / (s32)D_0023BF7C);
                    } else {
block_31:
                        FIELD(arg0, s8, 0xD82) = 3;
                    }
                }
                break;
            }
            return 1;
        }
        if ((F2_D_0073C57E == arg0->unk1F2) || (F2_D_0073C58A == arg0->unk1F2)) {
            FIELD(arg0, s8, 0xD82) = 1;
            return 0;
        }
        arg0->unk31[1] = 0xFF;
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        FIELD(arg0, s16, 0xC4C) = 0;
        func_006352B0((DrawObjFull *) F2_D_0024B1F0);
        return 1;
    }
    if ((F2_D_0073C57E == arg0->unk1F2) || (F2_D_0073C58A == arg0->unk1F2)) {
        FIELD(arg0, s8, 0xD82) = 2;
        return 0;
    }
    arg0->act[0] = 3;
    arg0->act[1] = 4;
    arg0->act[2] = 0xFF;
    arg0->act[3] = 0;
    arg0->unk31[1] = 0xFF;
    func_006057B0((Thing *) arg0, FIELD(arg0, u8, 0xC41));
    return 1;
}


void F2_func_0069E9E0(Npc *arg0, s32 arg1) {
    s16 temp_v1;
    s32 temp_s0;
    u8 var_v1;
    u8 var_v1_2;

    u8 *temp_v0;

    FIELD(arg0, s8, 0xD83) = 0;
    FIELD(arg0, s16, 0xD6E) = 0;
    FIELD(arg0, s16, 0xC4C) = 0;
    arg0->unkF4[0x21] |= 1;
    arg0->unk1A8 = F2_D_00249FA0[arg0->unkBBA];
    arg0->unk1D8 = F2_D_00249FA8[arg0->unkBBA];
    temp_v0 = FIELD((F2_D_007350C4 + (arg0->unkBBA * 4)), u8 *, 0);
    FIELD(arg0, f32, 0xC8C) = (f32)FIELD(temp_v0, f32, 0);
    FIELD(arg0, f32, 0xC90) = (f32)FIELD(temp_v0, f32, 4);
    FIELD(arg0, f32, 0xC94) = (f32)FIELD(temp_v0, f32, 8);
    FIELD(arg0, f32, 0xC98) = (f32)FIELD(temp_v0, f32, 0xC);
    arg0->unk1AC[0] = FIELD(arg0, f32, 0xC8C);
    arg0->unk1AC[1] = FIELD(arg0, f32, 0xC90);
    arg0->unk1B4[0] = FIELD(arg0, f32, 0xC94);
    arg0->unk1B4[1] = FIELD(arg0, f32, 0xC98);
    arg0->unk1BC[0] = arg0->unk1AC[0];
    arg0->unk1BC[1] = arg0->unk1AC[1];
    arg0->unk1C4[0] = arg0->unk1B4[0];
    arg0->unk1C4[1] = arg0->unk1B4[1];
    FIELD(arg0, s16, 0xD70) = 0;
    if (func_0068A0B0(arg0) != 0) {
        if ((arg0->unkBBA == 0) && (FIELD(arg0, u8, 0xD85) == 0)) {
            temp_v1 = arg0->unk544;
            if (temp_v1 < FIELD(arg0, s16, 0xD7A)) {
                FIELD(arg0, s16, 0xD7A) = (s16)(temp_v1 - 0x4B0);
                if (FIELD(arg0, s16, 0xD7A) < 0) {
                    FIELD(arg0, s16, 0xD7A) = 0;
                }
                if (F2_func_0069F630(arg0, (s64)FIELD(arg0, s8, 0xD87)) != 0) {
                    arg0->act[0] = 1;
                    arg0->act[1] = 6;
                    arg0->act[2] = 0xFF;
                    arg0->act[3] = 0;
                    return;
                }
                goto block_9;
            }
        }
        goto block_9;
    }
block_9:
    if (F2_func_0069ED00(arg0) == 0) {
        temp_s0 = F2_func_0069E7B0(arg0) & 0xFFFF;
        if (temp_s0 == 0xFFFF) {
            arg0->act[0] = 2;
            arg0->act[1] = 3;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        if (temp_s0 & 0x8000) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            func_0055C030((Thing *) arg0, 1.0f);
            F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B1F8 < 4) {
                F2_D_0024B1F8 = 5;
            } else {
                F2_D_0024B1F8 = 0;
            }
            if (temp_s0 & 1) {
                var_v1 = F2_D_0024B1F8;
            } else {
                var_v1 = F2_D_0024B1F8 + 1;
            }
            arg0->act[1] = var_v1;
            return;
        }
        if (func_0068A0B0(arg0) & 0xFF) {
            if (FIELD(arg0, s16, 0xD7E) == 0) {
                arg0->unk92 ^= -0x8000;
                if (F2_func_00611900((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F4, 0x8000, 0x16, 250.0f) != 0) {
                    arg0->unk92 ^= -0x8000;
                    F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 1;
                    arg0->act[0] = 2;
                    arg0->act[2] = 0xFF;
                    arg0->act[3] = 0;
                    if (temp_s0 & 1) {
                        var_v1_2 = 7;
                    } else {
                        var_v1_2 = 8;
                    }
                    arg0->act[1] = var_v1_2;
                    return;
                }
                arg0->unk92 ^= -0x8000;
                goto block_29;
            }
            goto block_29;
        }
block_29:
        F2_func_0069EDF0((u8 *) arg0, arg1);
    }
}


s32 F2_func_0069ED00(Npc *arg0) {
    u8 var_v0;

    if (!(func_0068A0B0(arg0) & 0xFF)) {
        
                return 0;
    }
    if (!(FIELD(arg0, f32, 0xBEC) <= 200.0f)) {
        return 0;
    }
    if (FIELD(arg0, s16, 0xD7C) != 0) {
        F2_D_0024B1F8 = func_001ADEF0(1) & 0xFFFF & 0xF;
        if ((s32)F2_D_0024B1F8 >= 0xB) {
            arg0->act[0] = 2;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            if (F2_func_00611900((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F4, 0x10000, 0x16, 200.0f) & 0xFFFF & 1) {
                var_v0 = 7;
            } else {
                var_v0 = 8;
            }
            arg0->act[1] = var_v0;
            return 1;
        }

        return 0;
    }
    return 0;
}


s32 F2_func_0069F590(Npc *arg0) {
    if (!(func_0068A0B0(arg0) & 0xFF)) {
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unkE = F2_D_00249FC8[func_001ADEF0(1) & 0xFFFF & 3];
        arg0->unkE = (s16)((s16)arg0->unkE / (s32)D_0023BF7C);
        return 1;
    }
    return 0;
}


s32 F2_func_0069F630(Npc *arg0, s32 arg1) {
    s64 temp_v1;

    if (((s8)(arg1)) <= 0) {
        return 0;
    }
    if (!(func_0068A0B0(arg0) & 0xFF)) {
        return 0;
    }
    temp_v1 = (s8)(func_006022A0(arg0->unk38, 2));
    if (temp_v1 == -1) {
        return 0;
    }
    arg0->unkC88[0x1F] = (u8)temp_v1;
    FIELD(arg0, s8, 0xD86) = (s8)temp_v1;
    func_00602250((f32 *) &arg0->unkD2C, arg0->unkC88[0x1F]);
    FIELD(arg0, s16, 0xD78) = -0x8000;
    return 1;
}

#endif

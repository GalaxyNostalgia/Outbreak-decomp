#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "mapmenu.h"
#include "motion.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"

Thing *F2_func_006E8B00(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E8E90(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E9CB0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EA0A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC070(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC2A0(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern MapSprite D_006FEE10[];
extern MapSprite D_006FEFF0[];
extern MapSprite D_006FF1F0[];
extern MapSprite D_006FF350[];
extern MapTile D_006FE570[];
extern MapTile D_006FE758;
extern MapTile D_006FE780;
extern char D_0070DDB0[];
extern f32 D_00239CA0;
extern f32 D_00239CF0;
extern f32 D_00239D30;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern f32 F2_D_0024928C;
extern f32 F2_D_0024B2B4;
extern f32 F2_D_0024B2B8;
extern f32 F2_D_0024B2BC;
extern f32 F2_D_0076AEC0;
extern f32 F2_D_0076AEDC;
extern f32 F2_D_0076AEE0;
extern f32 F2_D_0076AEEC;
extern f32 F2_D_0076AEF0;
extern s16 D_0023BB98;
extern s16 D_006FF4B0[7][2];
extern s16 D_006FF4F0[16][2];
extern s16 D_006FF4F2;
extern s16 D_006FF512;
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];
extern s32 *D_0023BFC8;
extern s32 D_0023BFB4;
extern s32 D_00281DBC[];
extern s32 D_0030664C[];
extern s32 D_0048AD94;
extern s32 D_006D67AC[];
extern s32 D_007209B8;
extern s32 D_007209D0;
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 F2_D_0024B240;
extern s32 F2_D_0031388C;
extern s32 F2_D_0048FE74;
extern s32 F2_D_0048FE7C;
extern s32 F2_D_0048FEB4;
extern s32 F2_D_0048FEF4;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_00750340[];
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
extern u32 D_0048AD9C[];
extern u32 F2_D_0048FE78[];
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFCC;
extern u8 D_0023B230[];
extern u8 D_0023BFE0;
extern u8 D_00306646[];
extern u8 D_006FF510[];
extern u8 D_006FF540[][3];
extern u8 D_006FFE60[];
extern u8 D_0070DEF0[];
extern u8 D_0070DF08[];
extern u8 D_0070DF10[];
extern u8 D_0070DF18[];
extern u8 D_0070DF20[];
extern u8 D_0070DF28[];
extern u8 D_0070DF30[];
extern u8 D_0070DF38[];
extern u8 D_0070DF40[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 D_007209B0[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;
extern u8 D_00724030[];
extern u8 F2_D_0024B2B0;
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0074E948[];
extern u8 F2_D_0074E958[];
extern u8 F2_D_00750880[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
extern u8 F2_D_00755000[];
extern u8 F2_D_00755030[];
extern u8 F2_D_0076A6A0[];
extern u8 F2_D_0076A6E0[];
extern u8 F2_D_0076AEB8[];
extern u8 F2_D_0076AEC8[];
extern u8 F2_D_0076AED8[];
extern u8 F2_D_0076AEE8[];
extern void *D_0023BFB8;
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 F2_func_0070F800(u8 *arg0);
f32 F2_func_0070FAC0(u8 *arg0, s32 arg1);
s32 F2_func_001C2E20(void);
s32 F2_func_0058B600(void);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B8070(s32 arg0);
s32 F2_func_006B80C0(void);
s32 F2_func_006F0480(u8 *arg0);
s32 F2_func_007017F0(Thing *arg0);
s32 F2_func_00702570(u8 *arg0);
s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0);
s32 func_00193920(void *l);
s32 func_001940B0(void *t);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(void *s);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
void func_001AECB0(void *);
s32 func_001AF500(void);
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_00540A10(s32 n);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00605A10(Thing *t);
s32 func_006A6F60(void *v, s32 i, f32 *pos);
s32 func_006A7080(void *v, s32 x, s32 y, f32 *pos);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006A87D0(DrawObjFull *o);
s32 func_006A87F0(void);
s32 func_006B5B30(MapSprite *s);
s32 func_006C3270(Thing *t, f32 *to, u16 heading, u16 frames);
s32 func_006CD740(u32 *args);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_00613F90(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0);
u16 *func_001B4600(u8 *s, u16 *dst);
u32 strlen(const char *s);
u8 *F2_func_006F03B0(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *func_001B4290(s32 mode, u8 *font);
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 func_00551690(u8 model);
void *memset(void *p, s32 c, u32 n);
void F2_func_001A09A0(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
void F2_func_0058FD10(s32 arg0);
s32 F2_func_006B53D0(void);
void F2_func_006BB200(s32 arg0);
void F2_func_006CA1C0(void);
void F2_func_006E1880(Job *arg0);
void F2_func_006EFF00(u8 *arg0, s32 arg1);
void F2_func_006F04A0(u8 *arg0);
void F2_func_006F1020(DrawObjFull *arg0);
void F2_func_006F1500(DrawObjFull *arg0);
void F2_func_006F1C10(u8 *arg0);
void F2_func_006F1CB0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F1F50(DrawObjFull *arg0, s32 arg1);
void F2_func_006F65F0(Thing *arg0);
void F2_func_006F7030(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F7500(DrawObjFull *arg0, s32 arg1, f32 fparg0);
void F2_func_006F8410(Npc *arg0);
void F2_func_006F8750(Npc *arg0);
void F2_func_006F89F0(Npc *arg0);
void F2_func_006F8AF0(Npc *arg0);
void F2_func_006F8C00(Npc *arg0);
void F2_func_006F8C80(Npc *arg0);
void F2_func_006F8D40(u8 *arg0);
void F2_func_006F8DE0(u8 *arg0);
void F2_func_006F8DF0(DrawObjFull *arg0);
void F2_func_006F91F0(Npc *arg0);
void F2_func_006F92F0(u8 *arg0);
void F2_func_006F93C0(DrawObjFull *arg0);
void F2_func_00700430(Thing *arg0);
void F2_func_00701F10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00702C10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0070A0A0(u8 *arg0);
void F2_func_0070AB80(u8 *arg0);
void F2_func_0070D2D0(u8 *arg0);
void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2);
void func_00191510(f32 *v, f32 angle);
void func_00191610(f32 *v, f32 angle);
void func_001AE430(s32 a, s32 b);
void func_001AE9B0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC40(s32 arg0);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B9140(s32 frames);
void func_001BFFB0(char *src, char *dst);
void func_001C0940(s32 mode, s32 kind);
void func_0034E1C0(void);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_00574C00(s32 id, s32 timer);
void func_00577EE0(Thing *t);
void func_00588E30(Job *j);
void func_0058EB70(u8 a, u16 b);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005C4260(void);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
void func_00652B50(Npc *o, u8 kind);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0068A6E0(Npc *n);
void func_0068A780(Npc *n);
void func_006A6D60(void *v);
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A8C90(void);
void func_006AB120(void);
void func_006AB4E0(s32 which);
void func_006ABBF0(void *w, char *s);
void func_006ABCB0(void *w, char *s);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC8A0(void);
void func_006AE930(void);
void func_006B38E0(void);
void func_006B5A20(void);
void func_006B72D0(void);
void func_006B89A0(void);
void func_006B95C0(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);
void func_006BA610(void);

s32 F2_func_006B8070(s32 arg0) {
    u8 temp_v1;

    if ((D_00306590.unk1A == 0xA) && (arg0 == 0xB)) {
        return 1;
    }
    temp_v1 = FIELD(((u8 *)arg0 + (s32)D_0023BFB8), u8, 0x48);
    if (FIELD(D_0023BFB8, s16, 0x68) != temp_v1) {
        return 1;
    }
    return temp_v1 == 0xFF;
}


void F2_func_006E1880(Job *arg0) {
    s32 temp_v0;
    s32 temp_v0_13;
    s32 temp_v0_16;
    s32 temp_v0_19;
    s32 temp_v0_22;
    s32 temp_v0_28;
    s32 temp_v0_2;
    s32 temp_v0_31;
    s32 temp_v0_34;
    s32 temp_v0_37;
    s32 temp_v0_39;
    s32 temp_v0_40;
    s32 temp_v0_41;
    s32 temp_v0_47;
    s32 temp_v0_52;
    s32 temp_v0_55;
    s32 temp_v0_58;
    s32 temp_v0_61;
    s32 temp_v0_67;
    s32 temp_v0_76;
    s32 temp_v0_79;
    s32 temp_v0_82;
    s32 temp_v0_85;
    s32 temp_v0_91;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s3_4;
    s32 var_v0;
    s32 var_v0_6;
    s64 temp_s2;
    s64 temp_v0_38;
    s64 var_a0;
    s64 var_a1;
    s64 var_a1_2;
    s64 var_s4;
    s8 var_v0_10;
    s8 var_v0_11;
    s8 var_v0_2;
    s8 var_v0_3;
    s8 var_v0_4;
    s8 var_v0_5;
    s8 var_v0_7;
    s8 var_v0_8;
    s8 var_v0_9;
    s8 var_v1_10;
    s8 var_v1_13;
    s8 var_v1_6;
    s8 var_v1_7;
    u16 temp_v1_14;
    u16 temp_v1_18;
    u16 temp_v1_2;
    u16 temp_v1_5;
    u16 temp_v1_9;
    u8 *var_a0_2;
    u8 *var_a0_3;
    u8 *var_a0_4;
    u8 *var_a0_5;
    u8 *var_v1;
    u8 *var_v1_11;
    u8 *var_v1_12;
    u8 *var_v1_2;
    u8 *var_v1_3;
    u8 *var_v1_4;
    u8 *var_v1_5;
    u8 *var_v1_8;

    u8 *var_v1_9;

    arg0->unk3 = (u8)arg0->step;
    switch (arg0->step) {
    case 0:
        arg0->step++;
        if (D_0048BF60.unkBA == 0) {
            FIELD(arg0, s16, 0x78) = 2;
        }
        if (D_0048BF60.unkBA == 1) {
            FIELD(arg0, s16, 0x78) = 2;
        }
        if (D_0048BF60.unkBA == 2) {
            FIELD(arg0, s16, 0x78) = 3;
        }
        if (D_0048BF60.unkBA == 3) {
            FIELD(arg0, s16, 0x78) = 3;
        }
        var_s3 = 0;
        temp_s2 = (s16)((FIELD(arg0, s16, 0x78) - ((s16)(F2_func_0058B600()))));
        var_v0 = 0 & 0xFFFF;
        do {
            if (temp_s2 == var_v0) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((var_v0 + 6) & 0xFF) & 0xFF);
                temp_v0 = FIELD(arg0, s32, 0x7C);
                var_v1 = (u8 *)&D_00470090 + temp_v0;
                var_v0_2 = D_00470090.partFlags[temp_v0] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((var_v0 + 6) & 0xFF) & 0xFF);
                temp_v0_2 = FIELD(arg0, s32, 0x7C);
                var_v1 = (u8 *)&D_00470090 + temp_v0_2;
                var_v0_2 = D_00470090.partFlags[temp_v0_2] | 0x80;
            }
            FIELD(var_v1, s8, 0x8A0) = var_v0_2;
            var_s3 = (var_s3 + 1) & 0xFFFF;
            var_v0 = var_s3 & 0xFFFF;
        } while (var_s3 < 0xA);
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        break;
    case 1:
        if (F2_D_0048FE74 & 4) {
            arg0->step = 2;
            FIELD(arg0, u16, 0x80) = 0x3C;
            func_005405F0(0x22, 0, arg0->player);
            func_001B6FD0(NULL, 0x21);
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
            FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
            if (arg0->args[2] != 0xFF) {
                arg0->args[2] = 4;
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
        }
        if (F2_D_0048FE74 & 8) {
            arg0->step = 6;
            FIELD(arg0, u16, 0x80) = 0x3C;
            func_005405F0(0x23, 0, arg0->player);
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
            FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
            if (arg0->args[2] != 0xFF) {
                arg0->args[2] = 4;
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            func_00574C00(0x18, 0x3C);
        }
        if ((F2_D_0048FE74 & 0x10) || (F2_D_0048FEB4 & 0x10) || (F2_D_0048FEF4 & 0x10)) {
            if (!(D_0048AD94 & 0x8000) && (FIELD(arg0, u16, 0x82) == 0)) {
                FIELD(arg0, u16, 0x82) = 1;
                func_005403E0(0x2F, 1);
                if (!(*D_0048AD9C & 0x01000000)) {
                    func_001B6FD0(NULL, 0x23);
                }
                if (!(*D_0048AD9C & 0x01000000) && (*F2_D_0048FE78 & 0x40000000)) {
                    func_005403E0(0x78, 1);
                }
            }
        } else if (FIELD(arg0, u16, 0x82) == 1) {
            FIELD(arg0, u16, 0x82) = 0;
            func_005403E0(0x2F, 0);
        }
        if ((F2_D_0048FE74 & 0x20) || (F2_D_0048FEB4 & 0x20) || (F2_D_0048FEF4 & 0x20)) {
            if (!(D_0048AD94 & 0x10000) && (FIELD(arg0, u16, 0x84) == 0)) {
                FIELD(arg0, u16, 0x84) = 1;
                func_005403E0(0x30, 1);
                func_001B6FD0(NULL, 0x23);
            }
        } else if (FIELD(arg0, u16, 0x84) == 1) {
            FIELD(arg0, u16, 0x84) = 0;
            func_005403E0(0x30, 0);
        }
        if (D_0048AD94 & 0x2000) {
            if (D_0048AD94 & 0x8000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_13 = FIELD(arg0, s32, 0x7C);
                var_v1_2 = (u8 *)(temp_v0_13 + (s32)&D_00470090);
                var_v0_3 = D_00470090.partFlags[temp_v0_13] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_16 = FIELD(arg0, s32, 0x7C);
                var_v1_2 = (u8 *)(temp_v0_16 + (s32)&D_00470090);
                var_v0_3 = D_00470090.partFlags[temp_v0_16] | 0x80;
            }
            FIELD(var_v1_2, s8, 0x8A0) = var_v0_3;
            if (D_0048AD94 & 0x10000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_19 = FIELD(arg0, s32, 0x7C);
                var_v1_3 = (u8 *)(temp_v0_19 + (s32)&D_00470090);
                var_v0_4 = D_00470090.partFlags[temp_v0_19] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_22 = FIELD(arg0, s32, 0x7C);
                var_v1_3 = (u8 *)(temp_v0_22 + (s32)&D_00470090);
                var_v0_4 = D_00470090.partFlags[temp_v0_22] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
            temp_v0_28 = FIELD(arg0, s32, 0x7C);
            var_v1_3 = (u8 *)(temp_v0_28 + (s32)&D_00470090);
            var_v0_4 = D_00470090.partFlags[temp_v0_28] | 0x80;
        }
        FIELD(var_v1_3, s8, 0x8A0) = var_v0_4;
        if (D_0048AD94 & 0x4000) {
            if (D_0048AD94 & 0x20000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v0_31 = FIELD(arg0, s32, 0x7C);
                var_v1_4 = (u8 *)(temp_v0_31 + (s32)&D_00470090);
                var_v0_5 = D_00470090.partFlags[temp_v0_31] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v0_34 = FIELD(arg0, s32, 0x7C);
                var_v1_4 = (u8 *)(temp_v0_34 + (s32)&D_00470090);
                var_v0_5 = D_00470090.partFlags[temp_v0_34] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
            temp_v0_37 = FIELD(arg0, s32, 0x7C);
            var_v1_4 = (u8 *)(temp_v0_37 + (s32)&D_00470090);
            var_v0_5 = D_00470090.partFlags[temp_v0_37] | 0x80;
        }
        FIELD(var_v1_4, s8, 0x8A0) = var_v0_5;
        var_a0 = (s16)(F2_func_0058B600());
        if (D_0048AD94 & 0x2000) {
            if (D_0048BF60.unkBA == 0) {
                FIELD(arg0, s16, 0x78) = 4;
                var_a0 = (s16)((((s16)(var_a0)) - 2));
            }
            if (D_0048BF60.unkBA == 1) {
                FIELD(arg0, s16, 0x78) = 5;
                var_a0 = (s16)((((s16)(var_a0)) - 2));
            }
            if (D_0048BF60.unkBA == 2) {
                FIELD(arg0, s16, 0x78) = 6;
                var_a0 = (s16)((((s16)(var_a0)) - 3));
            }
            if (D_0048BF60.unkBA == 3) {
                FIELD(arg0, s16, 0x78) = 9;
                var_a0 = (s16)((((s16)(var_a0)) - 3));
            }
        }
        temp_v0_38 = (s16)((FIELD(arg0, s16, 0x78) - ((s16)(var_a0))));
        var_s4 = (s64)temp_v0_38 << 0x30;
        if (temp_v0_38 <= 0) {
            var_s4 = (s64)0 << 0x30;
        }
        var_s3_2 = 0;
        var_v0_6 = 0 & 0xFFFF;
        do {
            if ((var_s4 >> 0x30) == var_v0_6) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((var_v0_6 + 6) & 0xFF) & 0xFF);
                temp_v0_39 = FIELD(arg0, s32, 0x7C);
                var_v1_5 = (u8 *)&D_00470090 + temp_v0_39;
                var_v0_7 = D_00470090.partFlags[temp_v0_39] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((var_v0_6 + 6) & 0xFF) & 0xFF);
                temp_v0_40 = FIELD(arg0, s32, 0x7C);
                var_v1_5 = (u8 *)&D_00470090 + temp_v0_40;
                var_v0_7 = D_00470090.partFlags[temp_v0_40] | 0x80;
            }
            FIELD(var_v1_5, s8, 0x8A0) = var_v0_7;
            var_s3_2 = (var_s3_2 + 1) & 0xFFFF;
            var_v0_6 = var_s3_2 & 0xFFFF;
        } while (var_s3_2 < 0xA);
        var_a1 = (s16)(F2_func_0058B600());
        if (D_0048AD94 & 0x2000) {
            if (D_0048BF60.unkBA == 0) {
                FIELD(arg0, s16, 0x78) = 4;
                var_a1 = (s16)((((s16)(var_a1)) - 2));
            }
            if (D_0048BF60.unkBA == 1) {
                FIELD(arg0, s16, 0x78) = 5;
                var_a1 = (s16)((((s16)(var_a1)) - 2));
            }
            if (D_0048BF60.unkBA == 2) {
                FIELD(arg0, s16, 0x78) = 6;
                var_a1 = (s16)((((s16)(var_a1)) - 3));
            }
            if (D_0048BF60.unkBA == 3) {
                FIELD(arg0, s16, 0x78) = 9;
                var_a1 = (s16)((((s16)(var_a1)) - 3));
            }
        }
        if (((s16)((FIELD(arg0, s16, 0x78) - ((s16)(var_a1))))) <= 0) {
            if (D_0048AD94 & 0x2000) {
                if (!(D_0048AD94 & 0x4000)) {
                    arg0->step = 4;
                    FIELD(arg0, u16, 0x80) = 0x14;
                    func_005403E0(0x2E, 1);
                    func_005405F0(0x2E, 1, arg0->player);
                    func_001B6FD0(NULL, 0x22);
                    func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
                    FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
                    if (arg0->args[2] != 0xFF) {
                        arg0->args[2] = 5;
                        func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
                        return;
                    }
                }
            } else {
                arg0->step = 3;
                FIELD(arg0, u16, 0x80) = 0x14;
                if (!(D_0048AD94 & 0x2000)) {
                    func_005403E0(0x2D, 1);
                    func_005405F0(0x2D, 1, arg0->player);
                    func_001B6FD0(NULL, 0x22);
                }
                func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
                FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
                if (arg0->args[2] != 0xFF) {
                    arg0->args[2] = 7;
                    func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
                    return;
                }
            }
        } else {
        default:;
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, u16, 0x80) - 1;
        FIELD(arg0, u16, 0x80) = temp_v1_2;
        if (!(temp_v1_2 & 0xFFFF)) {
            var_a1_2 = (s16)(F2_func_0058B600());
            if (D_0048AD94 & 0x2000) {
                if (D_0048BF60.unkBA == 0) {
                    FIELD(arg0, s16, 0x78) = 4;
                    var_a1_2 = (s16)((((s16)(var_a1_2)) - 2));
                }
                if (D_0048BF60.unkBA == 1) {
                    FIELD(arg0, s16, 0x78) = 5;
                    var_a1_2 = (s16)((((s16)(var_a1_2)) - 2));
                }
                if (D_0048BF60.unkBA == 2) {
                    FIELD(arg0, s16, 0x78) = 6;
                    var_a1_2 = (s16)((((s16)(var_a1_2)) - 3));
                }
                if (D_0048BF60.unkBA == 3) {
                    FIELD(arg0, s16, 0x78) = 9;
                    var_a1_2 = (s16)((((s16)(var_a1_2)) - 3));
                }
            }
            if (((s16)((FIELD(arg0, s16, 0x78) - ((s16)(var_a1_2))))) <= 0) {
                if (D_0048AD94 & 0x2000) {
                    arg0->step = 4;
                    FIELD(arg0, u16, 0x80) = 0x14;
                    if (!(D_0048AD94 & 0x4000)) {
                        func_005403E0(0x2E, 1);
                        func_005405F0(0x2E, 1, arg0->player);
                        func_001B6FD0(NULL, 0x22);
                    }
                    func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
                    FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
                    if (arg0->args[2] != 0xFF) {
                        arg0->args[2] = 5;
                        func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
                        return;
                    }
                } else {
                    arg0->step = 3;
                    FIELD(arg0, u16, 0x80) = 0x14;
                    if (!(D_0048AD94 & 0x2000)) {
                        func_005403E0(0x2D, 1);
                        func_005405F0(0x2D, 1, arg0->player);
                        func_001B6FD0(NULL, 0x22);
                    }
                    func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
                    FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
                    if (arg0->args[2] != 0xFF) {
                        arg0->args[2] = 7;
                        func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
                        return;
                    }
                }
            } else {
                arg0->step = 1;
                if (*D_003AEF55 == arg0->args[2]) {
                    *D_003AEF56 = 0;
                    D_003AEF84[*D_003AEF55].on = 0;
                }
                if (!(F2_D_0048FE7C & 0x400)) {
                    func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
                }
            }
        }
        break;
    case 3:
        var_s3_3 = 0;
        do {
            temp_v0_41 = var_s3_3 & 0xFFFF;
            if (temp_v0_41 == 0) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((temp_v0_41 + 6) & 0xFF) & 0xFF);
                temp_v1_3 = FIELD(arg0, s32, 0x7C);
                var_a0_2 = (u8 *)&D_00470090 + temp_v1_3;
                var_v1_6 = D_00470090.partFlags[temp_v1_3] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((temp_v0_41 + 6) & 0xFF) & 0xFF);
                temp_v1_4 = FIELD(arg0, s32, 0x7C);
                var_a0_2 = (u8 *)&D_00470090 + temp_v1_4;
                var_v1_6 = D_00470090.partFlags[temp_v1_4] | 0x80;
            }
            FIELD(var_a0_2, s8, 0x8A0) = var_v1_6;
            var_s3_3 = (var_s3_3 + 1) & 0xFFFF;
        } while (var_s3_3 < 0xA);
        temp_v1_5 = FIELD(arg0, u16, 0x80) - 1;
        FIELD(arg0, u16, 0x80) = temp_v1_5;
        if (!(temp_v1_5 & 0xFFFF)) {
            arg0->step = 5;
            FIELD(arg0, u16, 0x80) = 0x28;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        }
        break;
    case 4:
        var_s3_4 = 0;
        do {
            temp_v0_47 = var_s3_4 & 0xFFFF;
            if (temp_v0_47 == 0) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((temp_v0_47 + 6) & 0xFF) & 0xFF);
                temp_v1_7 = FIELD(arg0, s32, 0x7C);
                var_a0_3 = (u8 *)&D_00470090 + temp_v1_7;
                var_v1_7 = D_00470090.partFlags[temp_v1_7] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690((temp_v0_47 + 6) & 0xFF) & 0xFF);
                temp_v1_8 = FIELD(arg0, s32, 0x7C);
                var_a0_3 = (u8 *)&D_00470090 + temp_v1_8;
                var_v1_7 = D_00470090.partFlags[temp_v1_8] | 0x80;
            }
            FIELD(var_a0_3, s8, 0x8A0) = var_v1_7;
            var_s3_4 = (var_s3_4 + 1) & 0xFFFF;
        } while (var_s3_4 < 0xA);
        temp_v1_9 = FIELD(arg0, u16, 0x80) - 1;
        FIELD(arg0, u16, 0x80) = temp_v1_9;
        if (!(temp_v1_9 & 0xFFFF)) {
            arg0->step = 5;
            FIELD(arg0, u16, 0x80) = 0x28;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        }
        break;
    case 5:
        if (D_0048AD94 & 0x2000) {
            if (D_0048AD94 & 0x8000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_52 = FIELD(arg0, s32, 0x7C);
                var_v1_8 = (u8 *)(temp_v0_52 + (s32)&D_00470090);
                var_v0_8 = D_00470090.partFlags[temp_v0_52] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_55 = FIELD(arg0, s32, 0x7C);
                var_v1_8 = (u8 *)(temp_v0_55 + (s32)&D_00470090);
                var_v0_8 = D_00470090.partFlags[temp_v0_55] | 0x80;
            }
            FIELD(var_v1_8, s8, 0x8A0) = var_v0_8;
            if (D_0048AD94 & 0x10000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_58 = FIELD(arg0, s32, 0x7C);
                var_v1_9 = (u8 *)(temp_v0_58 + (s32)&D_00470090);
                var_v0_9 = D_00470090.partFlags[temp_v0_58] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_61 = FIELD(arg0, s32, 0x7C);
                var_v1_9 = (u8 *)(temp_v0_61 + (s32)&D_00470090);
                var_v0_9 = D_00470090.partFlags[temp_v0_61] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
            temp_v0_67 = FIELD(arg0, s32, 0x7C);
            var_v1_9 = (u8 *)(temp_v0_67 + (s32)&D_00470090);
            var_v0_9 = D_00470090.partFlags[temp_v0_67] | 0x80;
        }
        FIELD(var_v1_9, s8, 0x8A0) = var_v0_9;
        if (D_0048AD94 & 0x4000) {
            if (D_0048AD94 & 0x20000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v1_11 = FIELD(arg0, s32, 0x7C);
                var_a0_4 = (u8 *)(temp_v1_11 + (s32)&D_00470090);
                var_v1_10 = D_00470090.partFlags[temp_v1_11] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v1_12 = FIELD(arg0, s32, 0x7C);
                var_a0_4 = (u8 *)(temp_v1_12 + (s32)&D_00470090);
                var_v1_10 = D_00470090.partFlags[temp_v1_12] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
            temp_v1_13 = FIELD(arg0, s32, 0x7C);
            var_a0_4 = (u8 *)(temp_v1_13 + (s32)&D_00470090);
            var_v1_10 = D_00470090.partFlags[temp_v1_13] | 0x80;
        }
        FIELD(var_a0_4, s8, 0x8A0) = var_v1_10;
        temp_v1_14 = FIELD(arg0, u16, 0x80) - 1;
        FIELD(arg0, u16, 0x80) = temp_v1_14;
        if (!(temp_v1_14 & 0xFFFF)) {
            arg0->step = 1;
            if (!(F2_D_0048FE7C & 0x400)) {
                if (*D_003AEF55 == arg0->args[2]) {
                    *D_003AEF56 = 0;
                    D_003AEF84[*D_003AEF55].on = 0;
                }
                func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
                return;
            }
            func_0058EB70(9, 0xFFFF);
        }
        break;
    case 6:
        if (D_0048AD94 & 0x2000) {
            if (D_0048AD94 & 0x8000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_76 = FIELD(arg0, s32, 0x7C);
                var_v1_11 = (u8 *)(temp_v0_76 + (s32)&D_00470090);
                var_v0_10 = D_00470090.partFlags[temp_v0_76] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
                temp_v0_79 = FIELD(arg0, s32, 0x7C);
                var_v1_11 = (u8 *)(temp_v0_79 + (s32)&D_00470090);
                var_v0_10 = D_00470090.partFlags[temp_v0_79] | 0x80;
            }
            FIELD(var_v1_11, s8, 0x8A0) = var_v0_10;
            if (D_0048AD94 & 0x10000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_82 = FIELD(arg0, s32, 0x7C);
                var_v1_12 = (u8 *)(temp_v0_82 + (s32)&D_00470090);
                var_v0_11 = D_00470090.partFlags[temp_v0_82] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
                temp_v0_85 = FIELD(arg0, s32, 0x7C);
                var_v1_12 = (u8 *)(temp_v0_85 + (s32)&D_00470090);
                var_v0_11 = D_00470090.partFlags[temp_v0_85] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x10) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x11) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x12) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x13) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x14) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x15) & 0xFF);
            temp_v0_91 = FIELD(arg0, s32, 0x7C);
            var_v1_12 = (u8 *)(temp_v0_91 + (s32)&D_00470090);
            var_v0_11 = D_00470090.partFlags[temp_v0_91] | 0x80;
        }
        FIELD(var_v1_12, s8, 0x8A0) = var_v0_11;
        if (D_0048AD94 & 0x4000) {
            if (D_0048AD94 & 0x20000) {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v1_15 = FIELD(arg0, s32, 0x7C);
                var_a0_5 = (u8 *)(temp_v1_15 + (s32)&D_00470090);
                var_v1_13 = D_00470090.partFlags[temp_v1_15] & 0x7F;
            } else {
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
                D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
                FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
                temp_v1_16 = FIELD(arg0, s32, 0x7C);
                var_a0_5 = (u8 *)(temp_v1_16 + (s32)&D_00470090);
                var_v1_13 = D_00470090.partFlags[temp_v1_16] | 0x80;
            }
        } else {
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x16) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x17) & 0xFF);
            D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
            FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(0x18) & 0xFF);
            temp_v1_17 = FIELD(arg0, s32, 0x7C);
            var_a0_5 = (u8 *)(temp_v1_17 + (s32)&D_00470090);
            var_v1_13 = D_00470090.partFlags[temp_v1_17] | 0x80;
        }
        FIELD(var_a0_5, s8, 0x8A0) = var_v1_13;
    case 7:
        temp_v1_18 = FIELD(arg0, u16, 0x80) - 1;
        FIELD(arg0, u16, 0x80) = temp_v1_18;
        if (!(temp_v1_18 & 0xFFFF)) {
            arg0->step = 1;
            if (!(F2_D_0048FE7C & 0x400)) {
                if (*D_003AEF55 == arg0->args[2]) {
                    *D_003AEF56 = 0;
                    D_003AEF84[*D_003AEF55].on = 0;
                }
                func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
                return;
            }
            func_0058EB70(9, 0xFFFF);
        }
        break;
    case 8:
        func_00588E30(arg0);
        break;
    }
}


Thing *F2_func_006E8B00(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_a2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a0_2;

    u8 *temp_a2;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 0xA, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->unk7 = FIELD(arg1, u8, 0x22);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->unk45 = FIELD(arg1, u8, 0x23);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        temp_a1 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_a0 = (u8 *)temp_v0 + temp_v1;
        temp_v1_2 = *temp_a1;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 8) = temp_v1_2;
        FIELD(temp_a0, u8, 0xCDA) = (u8) *temp_a1;
    } while (var_a2 < 4);
    var_a1 = 0;
    do {
        temp_v1_3 = (var_a1 & 0xFFFF) * 2;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_a0_2 = (u8 *)(u8 *)arg1 + temp_v1_3;
        temp_a2 = (u8 *)temp_v0 + temp_v1_3;
        FIELD(temp_a2, s16, 0xC) = (s16)FIELD(temp_a0_2, s16, 4);
        FIELD(temp_a2, s16, 0xCDE) = (s16)FIELD(temp_a0_2, s16, 4);
    } while (var_a1 < 2);
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    F2_func_006F03B0((s32)temp_v0, F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4), FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 1, 6);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0x22));
    func_00605A10(temp_v0);
    return temp_v0;
}


Thing *F2_func_006E8E90(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_a2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a0_2;

    u8 *temp_a2;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 0xA, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->unk7 = FIELD(arg1, u8, 0x18);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->unk45 = FIELD(arg1, u8, 0x19);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    if (temp_v0->kind == 0x20) {
        if ((temp_v0->scenario == 7) && (temp_v0->act[0] == 5) && (temp_v0->act[1] == 4) && (temp_v0->act[2] >= 5)) {
            return NULL;
        }
        var_a2 = 0;
        goto loop_9;
    }
    do {
loop_9:
        temp_v1 = var_a2 & 0xFFFF;
        temp_a1 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_a0 = (u8 *)temp_v0 + temp_v1;
        temp_v1_2 = *temp_a1;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 8) = temp_v1_2;
        FIELD(temp_a0, u8, 0xCDA) = (u8) *temp_a1;
    } while (var_a2 < 4);
    var_a1 = 0;
    do {
        temp_v1_3 = (var_a1 & 0xFFFF) * 2;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_a0_2 = (u8 *)(u8 *)arg1 + temp_v1_3;
        temp_a2 = (u8 *)temp_v0 + temp_v1_3;
        FIELD(temp_a2, s16, 0xC) = (s16)FIELD(temp_a0_2, s16, 4);
        FIELD(temp_a2, s16, 0xCDE) = (s16)FIELD(temp_a0_2, s16, 4);
    } while (var_a1 < 2);
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0x18));
    func_00605A10(temp_v0);
    return temp_v0;
}


Thing *F2_func_006E9CB0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 temp_v1_2;

    u8 *temp_a0;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 0xC, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 6);
    arg0->unk7 = FIELD(arg1, u8, 0xB);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->unk45 = FIELD(arg1, u8, 0x24);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        temp_a1 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_a0 = (u8 *)temp_v0 + temp_v1;
        temp_v1_2 = *temp_a1;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 8) = temp_v1_2;
        FIELD(temp_a0, u8, 0xCDA) = (u8) *temp_a1;
    } while (var_a2 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.unkE = FIELD(arg1, s16, 4);
    temp_v0->pull.rot = FIELD(arg1, s16, 6);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
        temp_v0->unk12 = 0;
        temp_v0->unk10 = 0;
        temp_v0->unkC = 0;
        temp_v0->unkE = FIELD(arg1, s16, 4);
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    FIELD(temp_v0, f32, 0xD18) = (f32)FIELD(arg1, s8, 8);
    FIELD(temp_v0, f32, 0xD1C) = (f32)FIELD(arg1, s8, 9);
    FIELD(temp_v0, f32, 0xD20) = (f32)FIELD(arg1, s8, 0xA);
    func_00577EE0(temp_v0);
    F2_func_006F03B0((s32)temp_v0, F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4), FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 1, 6);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0xB));
    func_00605A10(temp_v0);
    return temp_v0;
}


Thing *F2_func_006EA0A0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 temp_v1_2;

    u8 *temp_a0;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 0xC, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 6);
    arg0->unk7 = FIELD(arg1, u8, 0xB);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->unk45 = FIELD(arg1, u8, 0x1A);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        temp_a1 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_a0 = (u8 *)temp_v0 + temp_v1;
        temp_v1_2 = *temp_a1;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 8) = temp_v1_2;
        FIELD(temp_a0, u8, 0xCDA) = (u8) *temp_a1;
    } while (var_a2 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.unkE = FIELD(arg1, s16, 4);
    temp_v0->pull.rot = FIELD(arg1, s16, 6);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
        temp_v0->unk12 = 0;
        temp_v0->unk10 = 0;
        temp_v0->unkC = 0;
        temp_v0->unkE = FIELD(arg1, s16, 4);
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    FIELD(temp_v0, f32, 0xD18) = (f32)FIELD(arg1, s8, 8);
    FIELD(temp_v0, f32, 0xD1C) = (f32)FIELD(arg1, s8, 9);
    FIELD(temp_v0, f32, 0xD20) = (f32)FIELD(arg1, s8, 0xA);
    func_00577EE0(temp_v0);
    F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0xB));
    func_00605A10(temp_v0);
    return temp_v0;
}


Thing *F2_func_006EC070(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a4;
    u8 *temp_a3;
    u8 *temp_s0;
    u8 *temp_a0;

    u8 *temp_a1;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 6);
    arg0->unk7 = FIELD(arg1, u8, 0x17);
    arg0->unk45 = FIELD(arg1, u8, 0x18);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a4 = 0;
    do {
        temp_v1 = var_a4 & 0xFFFF;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        temp_a3 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_v0_2 = temp_v1 * 2;
        temp_a0 = (u8 *)(u8 *)arg1 + temp_v0_2;
        temp_a1 = (u8 *)temp_v0 + temp_v0_2;
        temp_v0->act[temp_v1] = *temp_a3;
        temp_v0->pull.act[temp_v1] = *temp_a3;
        FIELD(temp_a1, s16, 0xC) = (s16)FIELD(temp_a0, s16, 2);
        FIELD(temp_a1, s16, 0xCDE) = (s16)FIELD(temp_a0, s16, 2);
    } while (var_a4 < 2);
    temp_v0->pull.act[3] = FIELD(arg1, u8, 3);
    temp_v0->pull.rot = FIELD(arg1, s16, 6);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
        temp_v0->act[3] = FIELD(arg1, u8, 0x16);
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0x17));
    temp_v0->act[2] = 0;
    func_00605A10(temp_v0);
    return temp_v0;
}


Thing *F2_func_006EC2A0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a4;
    u8 *temp_a3;
    u8 *temp_s0;
    u8 *temp_a0;

    u8 *temp_a1;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x60), func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0xAF)), FIELD(frame, s8, 0xAF), 4, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x60);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 6);
    arg0->unk7 = FIELD(arg1, u8, 0x21);
    arg0->unk45 = FIELD(arg1, u8, 0x22);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a4 = 0;
    do {
        temp_v1 = var_a4 & 0xFFFF;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        temp_a3 = (u8 *)(u8 *)arg1 + temp_v1;
        temp_v0_2 = temp_v1 * 2;
        temp_a0 = (u8 *)(u8 *)arg1 + temp_v0_2;
        temp_a1 = (u8 *)temp_v0 + temp_v0_2;
        temp_v0->act[temp_v1] = *temp_a3;
        temp_v0->pull.act[temp_v1] = *temp_a3;
        FIELD(temp_a1, s16, 0xC) = (s16)FIELD(temp_a0, s16, 2);
        FIELD(temp_a1, s16, 0xCDE) = (s16)FIELD(temp_a0, s16, 2);
    } while (var_a4 < 2);
    temp_v0->pull.act[2] = 0;
    temp_v0->pull.act[3] = FIELD(arg1, u8, 3);
    temp_v0->pull.rot = FIELD(arg1, s16, 6);
    temp_v0->pull.pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pull.pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pull.pos[2] = (f32)FIELD(frame, s32, 0xA8);
    FIELD(&temp_v0->pull, s8, 0x27) = (s8)FIELD(frame, s32, 0x60);
    if (F2_func_006F0480((u8 *) temp_v0) != 0) {
        F2_func_006F04A0((u8 *) temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
        temp_v0->act[3] = FIELD(arg1, u8, 0x20);
    }
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x60);
    F2_func_006F03B0((s32)temp_v0, F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 0, 4), FIELD(frame, s8, 0xAF), (s8 *)(frame + 0xAF), 1, 6);
    F2_func_006EFF00((u8 *) temp_v0, (s32)FIELD(arg1, u8, 0x21));
    temp_v0->act[2] = 0;
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006F1020(DrawObjFull *arg0) {
    u8 frame[0x60];
    Vec3 v2;
    Vec3 v;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    s16 temp_v0;
    s16 temp_v1;
    s16 var_s0_2;
    s16 var_v0;
    s32 var_s0;

    u8 temp_a0;

    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->act[2] = temp_a0 + 1;
        func_00602250((f32 *)(frame + 0x50), func_006022A0(arg0->unk38, -1) & 0xFF);
        FIELD(&v2.x, s64, 0) = (s64)FIELD(F2_D_0074E948, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_0074E948, f32, 8);
        v2.y += 50.0f;
        if (func_00549860((const f32 *)(frame + 0x50), &v2.x, 0x20FFFF, 0, (s32 *)(frame + 0x5C)) == 1) {
            arg0->unkC88[0x1F] = func_00602A20((f32 *) &arg0->unkC50, (f32 *) F2_D_0074E948, arg0->unk38);
            arg0->unkC = 0;
        } else {
            FIELD(arg0, f32, 0xC60) = FIELD(F2_D_0074E948, f32, 0);
            FIELD(arg0, f32, 0xC64) = (f32)FIELD(F2_D_0074E948, f32, 4);
            FIELD(arg0, f32, 0xC68) = (f32)FIELD(F2_D_0074E948, f32, 8);
            arg0->unkC = 1;
        }
        FIELD(arg0, f32, 0xC64) += 50.0f;
        F2_func_006F1F50(arg0, 0);
        func_0055C4E0((Thing *) arg0);
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        func_00679ED0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x1000);
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0074E958, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0074E958, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
        arg0->unk38[0] += v.x;
        arg0->unk38[2] += v.z;
        temp_f2 = FIELD(arg0, f32, 0xC64);
        if (!(arg0->unk38[1] <= (100.0f + temp_f2))) {
            var_f0 = arg0->unk38[1] - 12.0f;
            goto block_13;
        }
        if (arg0->unk38[1] < temp_f2) {
            var_f0 = arg0->unk38[1] + 12.0f;
block_13:
            arg0->unk38[1] = var_f0;
        }
        temp_f2_2 = FIELD(arg0, f32, 0xC64);
        if ((arg0->unk38[1] <= (100.0f + temp_f2_2)) && !(arg0->unk38[1] < temp_f2_2) && (F2_func_00615C30((u8 *) &arg0->unkC50, (u8 *) arg0->unk38, 80.0f) != 0)) {
            if (arg0->unkC != 0) {
                F2_func_006F1CB0((u8 *) arg0, 1, 0);
            } else {
                arg0->act[2] += 1;
                FIELD(arg0, s16, 0x9A) = 0x400;
            }
        }
        if (F2_D_0048FFF8 & 0x200000) {
            F2_func_006F1CB0((u8 *) arg0, 1, 2);
        }
        break;
    case 2:
        arg0->act[2] = temp_a0 + 1;
        FIELD((frame + 0x50), f32, 0) = FIELD(arg0, f32, 0xC60);
        FIELD((frame + 0x50), f32, 4) = (f32)FIELD(arg0, f32, 0xC64);
        FIELD((frame + 0x50), f32, 8) = (f32)FIELD(arg0, f32, 0xC68);
        FIELD(&v2.x, s64, 0) = (s64)FIELD(F2_D_0074E948, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_0074E948, f32, 8);
        v2.y += 50.0f;
        if (func_00549860((const f32 *)(frame + 0x50), &v2.x, 0x20FFFF, 0, (s32 *)(frame + 0x5C)) == 1) {
            arg0->unkC88[0x1F] = func_00602A20((f32 *) &arg0->unkC50, (f32 *) F2_D_0074E948, (f32 *)(frame + 0x50));
            arg0->unkC = 0;
        } else {
            FIELD(arg0, f32, 0xC60) = FIELD(F2_D_0074E948, f32, 0);
            FIELD(arg0, f32, 0xC64) = (f32)FIELD(F2_D_0074E948, f32, 4);
            FIELD(arg0, f32, 0xC68) = (f32)FIELD(F2_D_0074E948, f32, 8);
            arg0->unkC = 1;
        }
        FIELD(arg0, f32, 0xC64) += 50.0f;
    case 3:
        func_0055C030((Thing *) arg0, 1.0f);
        temp_v0 = FIELD(arg0, s16, 0x9A) + 0x80;
        FIELD(arg0, s16, 0x9A) = temp_v0;
        if (((s16)(temp_v0)) >= 0x2000) {
            FIELD(arg0, s16, 0x9A) = 0x2000;
            var_s0 = ((s16)(func_00346C50(arg0->unk38, (f32 *) &arg0->unkC50))) - arg0->unk92;
            if (var_s0 < 0) {
                var_s0 += 0x10000;
            }
            temp_v1 = FIELD(arg0, s16, 0x9A);
            if (var_s0 - 0x100 >= temp_v1) {
                var_s0_2 = temp_v1;
            } else if (var_s0 + 0x100 < temp_v1) {
                var_s0_2 = var_s0 + ((func_001ADEF0(0x200) & 0xFFFF) - 0x100);
                F2_func_006F1C10((u8 *) arg0);
            } else {
                var_s0_2 = temp_v1;
                F2_func_006F1C10((u8 *) arg0);
            }
            var_v0 = arg0->unk92 + ((s16)(var_s0_2));
        } else {
            var_v0 = arg0->unk92 + FIELD(arg0, s16, 0x9A);
        }
        arg0->unk92 = var_v0;
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0074E958, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0074E958, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
        arg0->unk38[0] += v.x;
        arg0->unk38[2] += v.z;
        break;
    }
}


void F2_func_006F1500(DrawObjFull *arg0) {
    u8 frame[0x50];
    Vec3 v;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    s16 temp_v0;
    s16 temp_v1;
    s16 var_s0_2;
    s16 var_v0;
    s32 var_s0;

    u8 temp_a0;

    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->act[2] = temp_a0 + 1;
        arg0->unkC88[0x1F] = func_006022A0(arg0->unk38, -1);
        arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
        arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8)arg0->unkC88[0x1E], 0, -1, arg0->unk92);
        FIELD(arg0, f32, 0xC64) += 50.0f;
        F2_func_006F1F50(arg0, 0);
        func_0055C4E0((Thing *) arg0);
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        func_00679ED0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x1000);
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0074E958, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0074E958, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
        arg0->unk38[0] += v.x;
        arg0->unk38[2] += v.z;
        temp_f2 = FIELD(arg0, f32, 0xC64);
        if (!(arg0->unk38[1] <= (100.0f + temp_f2))) {
            var_f0 = arg0->unk38[1] - 12.0f;
            goto block_10;
        }
        if (arg0->unk38[1] < temp_f2) {
            var_f0 = arg0->unk38[1] + 12.0f;
block_10:
            arg0->unk38[1] = var_f0;
        }
        temp_f2_2 = FIELD(arg0, f32, 0xC64);
        if ((arg0->unk38[1] <= (100.0f + temp_f2_2)) && !(arg0->unk38[1] < temp_f2_2) && (F2_func_00615C30((u8 *) &arg0->unkC50, (u8 *) arg0->unk38, 80.0f) != 0)) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a0 + 1;
        arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
        FIELD((frame + 0x40), f32, 0) = FIELD(arg0, f32, 0xC60);
        FIELD((frame + 0x40), f32, 4) = (f32)FIELD(arg0, f32, 0xC64);
        FIELD((frame + 0x40), f32, 8) = (f32)FIELD(arg0, f32, 0xC68);
        arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, (const f32 *)(frame + 0x40), (s8)arg0->unkC88[0x1E], 0, -1, arg0->unk92);
        FIELD(arg0, f32, 0xC64) += 50.0f;
        FIELD(arg0, s16, 0x9A) = 0x400;
    case 3:
        func_0055C030((Thing *) arg0, 1.0f);
        temp_v0 = FIELD(arg0, s16, 0x9A) + 0x80;
        FIELD(arg0, s16, 0x9A) = temp_v0;
        if (((s16)(temp_v0)) >= 0x2000) {
            FIELD(arg0, s16, 0x9A) = 0x2000;
            var_s0 = ((s16)(func_00346C50(arg0->unk38, (f32 *) &arg0->unkC50))) - arg0->unk92;
            if (var_s0 < 0) {
                var_s0 += 0x10000;
            }
            temp_v1 = FIELD(arg0, s16, 0x9A);
            if (var_s0 - 0x100 >= temp_v1) {
                var_s0_2 = temp_v1;
            } else if (var_s0 + 0x100 < temp_v1) {
                var_s0_2 = var_s0 + ((func_001ADEF0(0x200) & 0xFFFF) - 0x100);
                F2_func_006F1C10((u8 *) arg0);
            } else {
                var_s0_2 = temp_v1;
                F2_func_006F1C10((u8 *) arg0);
            }
            var_v0 = arg0->unk92 + ((s16)(var_s0_2));
        } else {
            var_v0 = arg0->unk92 + FIELD(arg0, s16, 0x9A);
        }
        arg0->unk92 = var_v0;
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0074E958, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0074E958, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
        arg0->unk38[0] += v.x;
        arg0->unk38[2] += v.z;
        break;
    }
}


void F2_func_00700430(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f1;
    s32 temp_v1_4;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 temp_a0;
    s64 temp_s1;
    s32 temp_a1_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0_2;
    s32 var_a2;
    u32 temp_v1;
    u32 var_a0;
    u32 var_a0_3;
    s32 temp_a1;

    F2_D_0024B2BC = FIELD(arg0, f32, 0xD20) - arg0->pos[0];
    temp_f0 = FIELD(arg0, f32, 0xD28) - arg0->pos[2];
    F2_D_0024B2B8 = temp_f0;
    F2_D_0024B2B4 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
    temp_a1 = arg0->act[2];
    if (temp_a1 != 4) {
        if (temp_a1 != 3) {
            if (temp_a1 != 2) {
                if (temp_a1 != 1) {
                    if (temp_a1 != 0) {
                        goto block_61;
                    }
                    if (F2_D_0024B2B4 <= 40.0f) {
                        arg0->act[1] = 3;
                        return;
                    }
                    if (F2_D_0024B2B4 < 130.0f) {
                        temp_a0 = F2_func_007017F0(arg0) & 0xFF;
                        if (temp_a0 != 2) {
                            if (temp_a0 != 1) {
                                if (temp_a0 != 0) {

                                } else {
                                    arg0->act[2] = 2;
                                    var_a2 = FIELD(arg0, u16, 0xAC8);
                                    temp_a1_2 = arg0->rot[1];
                                    var_a0 = (var_a2 - temp_a1_2) & 0xFFFF;
                                    if (var_a0 >= 0x8001U) {
                                        var_a0 = 0x10000 - var_a0;
                                    }
                                    temp_v1 = D_0023BF7C * 0xB6;
                                    arg0->unkC = (s16) (var_a0 / temp_v1);
                                    if (var_a2 < temp_a1_2) {
                                        var_a2 += 0x10000;
                                    }
                                    if ((u32) (var_a2 - temp_a1_2) >= 0x8001U) {
                                        arg0->unk9A = -(s16) temp_v1;
                                        F2_func_00701F10(arg0, 6, 0, 0.0f, 10.0f);
                                    } else {
                                        arg0->unk9A = (s16) temp_v1;
                                        F2_func_00701F10(arg0, 7, 0, 0.0f, 10.0f);
                                    }
                                }
                            } else {
                                arg0->act[2] = 3;
                                if (!(F2_func_00702570((u8 *) arg0) & 0xFF)) {
                                    F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                                }
                            }
                        } else {
                            arg0->act[2] = 4;
                            var_a0_2 = FIELD(arg0, u16, 0xAC8);
                            temp_v1_2 = arg0->rot[1];
                            if (var_a0_2 < temp_v1_2) {
                                var_a0_2 += 0x10000;
                            }
                            if ((u32) (var_a0_2 - temp_v1_2) >= 0x8001U) {
                                var_v0 = -(D_0023BF7C * 0xB6);
                            } else {
                                var_v0 = D_0023BF7C * 0xB6;
                            }
                            arg0->unk9A = var_v0;
                            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                        }
                        goto block_61;
                    }
                    if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4U) != 0) {
                        arg0->act[2] = 3;
                        if (!(F2_func_00702570((u8 *) arg0) & 0xFF)) {
                            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                        }
                        goto block_61;
                    }
                    arg0->act[2] = 1;
                    temp_v1_3 = arg0->rot[1];
                    var_a0_3 = func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[0xE]) & 0xFFFF;
                    if (var_a0_3 < temp_v1_3) {
                        var_a0_3 += 0x10000;
                    }
                    if ((u32) (var_a0_3 - temp_v1_3) >= 0x8001U) {
                        arg0->unk9A = -(D_0023BF7C * 0xB6);
                        F2_func_00701F10(arg0, 6, 0, 0.0f, 10.0f);
                    } else {
                        arg0->unk9A = D_0023BF7C * 0xB6;
                        F2_func_00701F10(arg0, 7, 0, 0.0f, 10.0f);
                    }
                    return;
                }
                func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
                arg0->rot[1] += arg0->unk9A;
                if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x71CU) != 0) {
                    arg0->act[2] = 3;
                    F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                }
            } else {
                func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
                arg0->rot[1] += arg0->unk9A;
                temp_v1_4 = arg0->unkC - 1;
                arg0->unkC = temp_v1_4;
                if (((s16)(temp_v1_4)) <= 0) {
                    arg0->act[2] = 3;
                    arg0->rot[1] = (s16) arg0->unkAC8;
                    F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                }
            }
        } else {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
            if (((u16) arg0->layers[0].frame != (u16) arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
                F2_func_00701F10(arg0, 5, 0, arg0->layers[0].unk0, 10.0f);
            }
            if (F2_D_0024B2B4 <= 40.0f) {
                arg0->act[1] = 3;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                return;
            }
            if (F2_D_0024B2B4 <= 250.0f) {
                arg0->act[2] += 1;
                arg0->unk96 = arg0->rot[1];
                temp_f12 = F2_D_0024B2B4 - 40.0f;
                temp_s1 = (s16)((arg0->unkAC8 - arg0->rot[1]));
                F2_D_0024B2B4 = temp_f12;
                temp_f0_2 = (f32)((double)temp_f12 / 0.95);
                if ((s32) D_0023BF7C >= 0) {
                    var_f1 = (f32) D_0023BF7C;
                } else {
                    var_f1 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                arg0->unk9A = (s16) (s32) ((f32) temp_s1 / (temp_f0_2 / var_f1));
            }
block_61:
            if ((s8) arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32) arg0->unkBDC, 0xE38U, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32) arg0->unkBDA, 0x6AA4U, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
        }
    } else {
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        F2_D_0024B2B0 = 1;
        if (F2_D_0024B2B4 <= 40.0f) {
            arg0->act[1] = 3;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        arg0->rot[1] += arg0->unk9A;
        arg0->unkBD8 = func_00346C50((f32 *) &arg0->pushA.unk2[0xE], arg0->pos);
        if ((s8) arg0->padC83 != 0) {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDC, 0xE38, 0, (s64) arg0->unk96);
        } else {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDA, 0x6AA4, (s64) arg0->unkC84, (s64) arg0->unk96);
        }
        arg0->unk96 = var_v1_2;
    }
}

#endif

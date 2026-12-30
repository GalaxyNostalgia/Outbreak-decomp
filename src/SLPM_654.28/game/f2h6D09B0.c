#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "enemy.h"
#include "enemykind.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
Thing *F2_func_006E8B00(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E8E90(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E92D0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E97A0(EnemySet *arg0, void *arg1);
Thing *F2_func_006E9CB0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EA0A0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EA2E0(EnemySet *arg0, s16 *arg1);
Thing *F2_func_006EA510(EnemySet *arg0, void *arg1);
Thing *F2_func_006EA790(EnemySet *arg0, void *arg1);
Thing *F2_func_006EAA80(EnemySet *arg0, void *arg1);
Thing *F2_func_006EAC90(EnemySet *arg0, void *arg1);
Thing *F2_func_006EAE40(EnemySet *arg0, void *arg1);
Thing *F2_func_006EB120(EnemySet *arg0, void *arg1);
Thing *F2_func_006EB2C0(EnemySet *arg0, s32 arg1);
Thing *F2_func_006EB400(EnemySet *arg0, void *arg1);
Thing *F2_func_006EB560(EnemySet *arg0, void *arg1);
Thing *F2_func_006EB870(EnemySet *arg0, void *arg1);
Thing *F2_func_006EBB20(EnemySet *arg0, void *arg1);
Thing *F2_func_006EBD20(EnemySet *arg0, void *arg1);
Thing *F2_func_006EBE40(EnemySet *arg0, void *arg1);
Thing *F2_func_006EBF20(EnemySet *arg0, void *arg1);
Thing *F2_func_006EC070(EnemySet *arg0, void *arg1);
Thing *F2_func_006EC2A0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EC4F0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EC930(EnemySet *arg0, void *arg1);
Thing *F2_func_006ECBE0(EnemySet *arg0, void *arg1);
Thing *F2_func_006ECF10(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED1C0(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED460(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED5A0(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED5F0(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED810(EnemySet *arg0);
Thing *F2_func_006ED8D0(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED960(EnemySet *arg0, void *arg1);
Thing *F2_func_006ED9F0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EDC10(EnemySet *arg0, void *arg1);
Thing *F2_func_006EDF40(EnemySet *arg0, void *arg1);
Thing *F2_func_006EE0E0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EE350(EnemySet *arg0, void *arg1);
Thing *F2_func_006EE520(EnemySet *arg0, void *arg1);
Thing *F2_func_006EE700(EnemySet *arg0, void *arg1);
Thing *F2_func_006EE980(EnemySet *arg0, void *arg1);
Thing *F2_func_006EEAE0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EEC40(EnemySet *arg0, void *arg1);
Thing *F2_func_006EEEC0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EF0F0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EF240(EnemySet *arg0, void *arg1);
Thing *F2_func_006EF3F0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EF560(EnemySet *arg0, void *arg1);
Thing *F2_func_006EF6B0(EnemySet *arg0, void *arg1);
Thing *F2_func_006EFA50(EnemySet *arg0, void *arg1);
Thing *F2_func_006EFB80(EnemySet *arg0, void *arg1);
Thing *F2_func_006EFC20(EnemySet *arg0, void *arg1);
Thing *func_0060D670(EnemySet *e);
Zone *func_00551950(u8 n);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern DrawObjFull *D_0023BFF0;
extern DrawObjFull *D_0023BFF4;
extern DrawObjFull *D_0023C024;
extern DrawObjFull *D_0023C028;
extern f32 D_00239D54;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern f32 D_0023C018;
extern f32 D_0023C01C;
extern f32 D_0023C020;
extern f32 F2_D_0074E050[];
extern s16 D_0023B2B0[];
extern s16 D_0023B2B8[];
extern s16 D_0023B2F0[];
extern s16 D_0023B308[];
extern s16 D_0023B3D0[];
extern s16 D_0023B3D8[];
extern s16 D_0023C000;
extern s16 D_0023C034;
extern s16 D_00707C3C[];
extern s16 D_00707EA6;
extern s16 D_00707EAC;
extern s16 D_00707EBE;
extern s16 D_00707EE8;
extern s16 D_007094F0[];
extern s16 D_00709516;
extern s16 D_0070951C;
extern s16 D_00709522;
extern s16 D_00709540;
extern s16 D_0070956A;
extern s16 F2_D_0024A390;
extern s16 F2_D_0024A3A0[];
extern s16 F2_D_0024A3D8[];
extern s16 F2_D_0074CC14[];
extern s16 F2_D_0074DD64[];
extern s16 F2_D_0074DFC0[];
extern s32 D_0023B288[];
extern s32 D_0023B290[];
extern s32 D_0048AD94;
extern s32 D_006D66F0[];
extern s32 D_006D67AC[];
extern s32 D_00707AF8[];
extern s32 D_00707B10[];
extern s32 D_00707D74;
extern s32 D_00709210[];
extern s32 D_00709240[];
extern s32 F2_D_0024A298[];
extern s32 F2_D_0024A2A8[];
extern s32 F2_D_0024A324;
extern s32 F2_D_0024A328[];
extern s32 F2_D_0024A32C[];
extern s32 F2_D_0024A330[];
extern s32 F2_D_0024A338[];
extern s32 F2_D_0024A3A4;
extern s32 F2_D_0024A3A8;
extern s32 F2_D_0024A3AC;
extern s32 F2_D_0024A3B0;
extern s32 F2_D_0024A3B4;
extern s32 F2_D_0024A3B8;
extern s32 F2_D_0024A3C8[];
extern s32 F2_D_0048FE74;
extern s32 F2_D_0048FE7C;
extern s32 F2_D_0048FEB4;
extern s32 F2_D_0048FEF4;
extern s32 F2_D_0074DAA0[];
extern s32 F2_D_0074DE40[];
extern s32 F2_D_0074DEA0[];
extern s32 F2_D_0074E060[];
extern s32 F2_D_0074E350[];
extern s32 F2_D_0074E3A0[];
extern s32 F2_D_0074E4C0[];
extern s32 F2_D_0074E570[];
extern s8 D_0023BFFC;
extern s8 D_0023C030;
extern s8 D_00709290[];
extern u16 D_0071A00C;
extern u16 F2_D_0024A398[];
extern u32 D_0023BE14;
extern u32 D_0048ACD0[];
extern u32 D_0048AD10[0x10];
extern u32 D_0048AD9C[];
extern u32 D_0048BBC0[];
extern u32 F2_D_0048FE78[];
extern u8 D_0023B2A8[];
extern u8 D_0023B2C0[];
extern u8 D_0023B2C8[][2];
extern u8 D_0023B2C9[];
extern u8 D_0023B2D0[];
extern u8 D_0023B2D8[];
extern u8 D_0023B2E8[];
extern u8 D_0023B3B0[][2];
extern u8 D_0023B3B1[];
extern u8 D_0023B3B8[];
extern u8 D_0023B3C0[];
extern u8 D_0023B3C8[];
extern u8 D_0023BFE0;
extern u8 D_0023BFF8;
extern u8 D_0023C010;
extern u8 D_0023C014;
extern u8 D_0023C02C;
extern u8 D_00394F20[];
extern u8 D_00394F24[];
extern u8 D_00470930[];
extern u8 D_0048BF38[];
extern u8 D_006DC780[];
extern u8 D_00707B88[][5];
extern u8 D_00707BA0[][4];
extern u8 D_00707BE0[][4];
extern u8 D_00707BE3[];
extern u8 D_00707C20[][4];
extern u8 D_00707C23[];
extern u8 D_007092A0[][5];
extern u8 D_007092F0[][2][16][4];
extern u8 D_007092F3[];
extern u8 D_0070E2A4[];
extern u8 D_0071A000[0x30];
extern u8 D_0071A001;
extern u8 D_0071A003;
extern u8 D_0071A00E[];
extern u8 D_0071A04C[];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A075[];
extern u8 F2_D_0024A340[];
extern u8 F2_D_0024A380[];
extern u8 F2_D_0024A3D0[];
extern u8 F2_D_0024A3D4;
extern u8 F2_D_0024A3D5;
extern u8 F2_D_0024A3E0[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0074DF00[];
extern u8 F2_D_0074DF40[];
extern u8 F2_D_0074DFD8[];
extern u8 F2_D_0074DFF0[];
extern u8 F2_D_0074E020[];
extern u8 F2_D_0074E078[];
extern u8 F2_D_0074E090[];
extern u8 F2_D_0074E0C0[];
extern u8 F2_D_0074E0D0[];
extern u8 F2_D_0074E100[];
extern u8 F2_D_0074E448[];
extern u8 F2_D_0074E458[];
extern u8 F2_D_0074E468[];
extern u8 F2_D_0074E478[];
extern u8 F2_D_0074E490[];
extern u8 F2_D_0074E580[];
extern u8 F2_D_00755928[];
extern u8 F2_D_00760610;
extern u8 F2_D_00760611;
extern u8 F2_D_00760612[];
extern u8 F2_D_0076061C;
extern u8 F2_D_0076061D;
extern u8 F2_D_00760626;
extern u8 F2_D_00760627;
extern void *D_0023B318[];
extern void *D_00707D70[];
s16 func_006031E0(u8 n);
s32 F2_func_0058B600(void);
s32 F2_func_006D2460(u8 *arg0);
s32 F2_func_006D4BB0(Thing *arg0);
s32 F2_func_006D8C10(u8 *arg0);
s32 F2_func_006D91C0(u8 *arg0);
s32 F2_func_006D9610(s32 *arg0);
s32 F2_func_006D97F0(s32 *arg0);
s32 F2_func_006DE5A0(Thing *arg0);
s32 F2_func_006DE5B0(Thing *arg0);
s32 F2_func_006DFCE0(u8 *arg0, u8 *arg1);
s32 F2_func_006E9AA0(u8 *arg1, s32 a1);
s32 F2_func_006EA380(void *arg0, void *arg1);
s32 F2_func_006EAFE0(EnemySet *arg0, s16 *arg1);
s32 F2_func_006EB6B0(void *arg0, u8 *arg1);
s32 F2_func_006ED730(void *arg0, void *arg1);
s32 F2_func_006ED7B0(void *arg0, u8 *arg1);
s32 F2_func_006ED9E0(void *arg0, u8 *arg1);
s32 F2_func_006EF5D0(u8 *arg0, u8 *arg1);
s32 F2_func_006EF770(void *arg0, u8 *arg1);
s32 F2_func_006EF7E0(void *arg0, u8 *arg1);
s32 F2_func_006EF880(void *arg0, u8 *arg1);
s32 F2_func_006EF900(void *arg0, u8 *arg1);
s32 F2_func_006EFD90(void *arg0, u8 *arg1);
s32 F2_func_006F0480(s32 a0);
s32 func_001AF4D0(void);
s32 func_001B87F0(s32 n, s32 bgm, s32 c);
s32 func_00551C20(s32 id);
s32 func_00589C20(void);
s32 func_005AC010(Zone *z, const f32 *pos);
s32 func_00605A10(Thing *t);
s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0064EC30(s32 n);
s32 func_0064FD50(s32 type, s32 id);
s32 func_006C0950(Thing *t);
s32 func_006C0BE0(Thing *t);
s32 func_006C1150(Thing *t);
s32 func_006C3270(Thing *t, f32 *to, u16 heading, u16 frames);
s32 func_006C3770(Thing *t, u8 door);
s32 func_006C45B0(Thing *t);
s32 func_006C4A00(Thing *t);
s32 func_006C4AC0(Thing *t);
s32 func_006C4EE0(Thing *t);
s32 func_006CD740(u32 *args);
s32 func_006CF4F0(u32 *args);
s32 func_006CF5E0(u32 *args);
s32 func_006D0840(Thing *t);
s32 func_006D2C20(Thing *t);
s32 func_006D3DD0(Thing *t);
s32 func_006D4380(Thing *t);
s32 func_006D4410(Thing *t);
s8 func_00574F30(Job *j, s8 yes, s8 no);
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
s8 func_00602CF0(void *t, f32 *out, const f32 *to, const f32 *from);
s8 func_006C4850(u16 room, const f32 *pos);
s8 func_006D4040(Thing *t, s8 who);
u16 F2_func_006EDAE0(void *arg0, void *arg1);
u32 func_001918C0(f32 rad);
u32 func_006C21E0(Thing *t);
u32 func_006D2B30(Thing *t);
u8 *F2_func_006F0310(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *F2_func_006F03B0(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *out);
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 F2_func_006D2500(u8 *arg0);
u8 F2_func_006EE5A0(void *arg0, void *arg1);
u8 F2_func_006EF970(void *arg0, void *arg1);
u8 func_00551690(u8 model);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_006C22E0(Thing *t, u8 how);
void *func_00551820(u8 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_005521B0(s32 a0, s32 a1, s32 a2, s32 a3);
void F2_func_005B10D0(f32 *arg0, s16 arg1, f32 fparg0);
void F2_func_005B1210(f32 *arg0, s64 arg1, s32 arg2, f32 fparg0);
void F2_func_005B14E0(s32 a0, s32 a1, s32 a2);
void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3);
void F2_func_005B2C80(f32 *arg0, s32 arg1, u32 arg2, s32 arg3);
void F2_func_006D2F20(Thing *arg0);
void F2_func_006D4680(u8 *arg0);
void F2_func_006D46B0(Thing *arg0);
void F2_func_006D6A90(Thing *arg0);
void F2_func_006D6AF0(Thing *arg0);
void F2_func_006D6CF0(u8 *arg0);
void F2_func_006DA2B0(u8 *arg0);
void F2_func_006DA2D0(Thing *arg0);
void F2_func_006DA580(Thing *arg0);
void F2_func_006DCF50(Thing *arg0);
void F2_func_006DEF70(DrawObjFull *arg0);
void F2_func_006DF190(u8 *arg0);
void F2_func_006DF220(Job *arg0);
void F2_func_006DF670(Job *arg0);
void F2_func_006DF8C0(Job *arg0);
void F2_func_006DFFC0(Job *arg0);
void F2_func_006E0340(Job *arg0);
void F2_func_006E07A0(Job *arg0);
void F2_func_006E09D0(Job *arg0);
void F2_func_006E0C20(Job *arg0);
void F2_func_006E1080(Job *arg0);
void F2_func_006E1230(Job *arg0);
void F2_func_006E14B0(Job *arg0);
void F2_func_006E1880(Job *arg0);
void F2_func_006E3600(Job *arg0);
void F2_func_006E3900(Job *arg0);
void F2_func_006E3B50(Job *arg0);
void F2_func_006E4050(Job *arg0);
void F2_func_006E4290(Job *arg0);
void F2_func_006E4390(Job *arg0);
void F2_func_006E4480(Job *arg0);
void F2_func_006E4500(Job *arg0);
void F2_func_006E46F0(Job *arg0);
void F2_func_006E4B50(Job *arg0);
void F2_func_006E4F50(Job *arg0);
void F2_func_006E5030(Job *arg0);
void F2_func_006E50E0(u8 *arg0);
void F2_func_006E5310(u8 *arg0);
void F2_func_006E5550(u8 *arg0);
void F2_func_006E5780(u8 *arg0);
void F2_func_006E59F0(u8 *arg0);
void F2_func_006E5C40(u8 *arg0);
void F2_func_006E60F0(u8 *arg0);
void F2_func_006E6180(Job *arg0);
void F2_func_006E6310(Job *arg0);
void F2_func_006E63C0(Job *arg0);
void F2_func_006E65C0(Job *arg0);
void F2_func_006E6A20(u8 *arg0);
void F2_func_006E6AA0(Job *arg0);
void F2_func_006E6C00(Job *arg0);
void F2_func_006E6D20(Job *arg0);
void F2_func_006E6F10(Job *arg0);
void F2_func_006E6F20(Job *arg0);
void F2_func_006E7130(Job *arg0);
void F2_func_006E71D0(Job *arg0);
void F2_func_006E7250(Job *arg0);
void F2_func_006E72F0(Job *arg0);
void F2_func_006E7510(Job *arg0);
void F2_func_006E75A0(Job *arg0);
void F2_func_006E78B0(u8 *arg0);
void F2_func_006E7AA0(Job *arg0);
void F2_func_006E7BD0(Job *arg0);
void F2_func_006E84A0(u8 *arg1, s32 a1);
void F2_func_006E8950(u8 *arg0, EnemySet *arg1);
void F2_func_006E8D00(u8 *arg0, EnemySet *arg1);
void F2_func_006E90D0(u8 *arg0, EnemySet *arg1);
void F2_func_006E9580(void *arg0, EnemySet *arg1);
void F2_func_006E9A60(void *arg0);
void F2_func_006E9AD0(void *arg0, EnemySet *arg1);
void F2_func_006E9EE0(void *arg0, EnemySet *arg1);
void F2_func_006EA2C0(void *arg0, void *arg1);
void F2_func_006EA340(void *arg0, void *arg1);
void F2_func_006EA3E0(void *arg0, void *arg1);
void F2_func_006EA670(void *arg0, void *arg1);
void F2_func_006EA910(void *arg0, void *arg1);
void F2_func_006EABC0(void *arg0, void *arg1);
void F2_func_006EAD50(void *arg0, void *arg1);
void F2_func_006EAFC0(void *arg0);
void F2_func_006EB050(void *arg0, void *arg1);
void F2_func_006EB1F0(s32 arg0);
void F2_func_006EB390(void *arg0, void *arg1);
void F2_func_006EB460(void *arg0, void *arg1);
void F2_func_006EB630(void *arg0, void *arg1);
void F2_func_006EB720(void *arg0, void *arg1);
void F2_func_006EB9E0(void *arg0, void *arg1);
void F2_func_006EBC80(void *arg0, void *arg1);
void F2_func_006EBDD0(void *arg0);
void F2_func_006EC020(void *arg0, void *arg1);
void F2_func_006EC250(void *arg0, void *arg1);
void F2_func_006EC4A0(void *arg0, void *arg1);
void F2_func_006EC7E0(void *arg0, EnemySet *arg1);
void F2_func_006ECA70(void *arg0, EnemySet *arg1);
void F2_func_006ECD30(void *arg0, EnemySet *arg1);
void F2_func_006ED170(void *arg0, void *arg1);
void F2_func_006ED330(void *arg0, void *arg1);
void F2_func_006ED570(void *arg0, void *arg1);
void F2_func_006ED6E0(void *arg0, void *arg1);
void F2_func_006ED740(void *arg0, void *arg1);
void F2_func_006ED870(void *arg0, void *arg1);
void F2_func_006ED940(void *arg0);
void F2_func_006ED9B0(void *arg0);
void F2_func_006EDE40(void *arg0, void *arg1);
void F2_func_006EE020(void *arg0, void *arg1);
void F2_func_006EE220(void *arg0, void *arg1);
void F2_func_006EE470(void *arg0, void *arg1);
void F2_func_006EE890(void *arg0, void *arg1);
void F2_func_006EEA70(void *arg0, void *arg1);
void F2_func_006EEB60(void *arg0, void *arg1);
void F2_func_006EEDC0(void *arg0, void *arg1);
void F2_func_006EF040(void *arg0, void *arg1);
void F2_func_006EF170(void *arg0, void *arg1);
void F2_func_006EF330(void *arg0, void *arg1);
void F2_func_006EF530(void *arg0, void *arg1);
void F2_func_006EF5F0(void *arg0, void *arg1);
void F2_func_006EFB60(EnemySet *arg0, void *arg1);
void F2_func_006EFC10(s32 a0, s32 a1);
void F2_func_006EFCF0(void *arg0, void *arg1);
void F2_func_006EFF00(void *arg0, s32 arg1);
void F2_func_006F04A0(s32 a0);
void F2_func_007E97D0(DrawObjFull *obj, s32 mode);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B70B0(f32 *pos, s32 id);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00540120(u16 msg, s32 a, s32 b);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_005403A0(u32 n);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
void func_00584090(DrawObjFull *o, u16 id);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00585300(u8 i, s8 how);
void func_00586C80(Job *j, s16 last, s8 off, s32 msg);
void func_00588D30(s8 arg0, s8 arg1, s32 arg2, s32 arg3);
void func_00588E30(Job *j);
void func_0058EB70(u8 a, u16 b);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005AE290(f32 *pos, s16 heading);
void func_005AF680(f32 *m, f32 *pos);
void func_005AF710(Thing *t);
void func_005C4260(void);
void func_005D3990(RoomTask *t);
void func_00605BA0(EnemySet *e);
void func_00606500(Thing *t, s8 se, u8 *done);
void func_006094A0(Thing *t);
void func_00635920(DrawObjFull *o);
void func_0064E600(s32 i, s32 take, s16 value);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
void func_00680410(Thing *t, f32 *pos);
void func_00683590(void *o, u8 n);
void func_006C09B0(Thing *t);
void func_006C0A30(Thing *t);
void func_006C0D50(Thing *t);
void func_006C0DA0(Thing *t);
void func_006C1270(Thing *t, const f32 *to, s16 step);
void func_006C1530(Thing *t);
void func_006C15C0(Thing *t);
void func_006C1AC0(Thing *t);
void func_006C23B0(Thing *t);
void func_006C2410(Thing *t);
void func_006C27B0(Thing *t);
void func_006C2B40(Thing *t);
void func_006C34C0(Thing *t);
void func_006C3B20(Thing *t);
void func_006C3C20(Thing *t);
void func_006C4240(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void func_006C44D0(Thing *t);
void func_006C4640(Thing *t);
void func_006C4730(Thing *t);
void func_006C52C0(Thing *t);
void func_006CC9E0(Thing *t);
void func_006CCA40(Thing *t);
void func_006CCBE0(Thing *t);
void func_006CCC10(Thing *t, u8 act, u8 step);
void func_006CFD10(Thing *t);
void func_006D0030(Thing *t);
void func_006D03B0(Thing *t);
void func_006D0D40(Thing *t);
void func_006D1150(Thing *t);
void func_006D11C0(Thing *t);
void func_006D1880(Thing *t);
void func_006D1FC0(Thing *t);
void func_006D20F0(Thing *t);
void func_006D2160(Thing *t);
void func_006D25A0(Thing *t);
void func_006D2C90(Thing *t);
void func_006D3370(Thing *t);
void func_006D3510(Thing *t);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3800(Thing *t);
void func_006D3880(Thing *t, s16 motion, u32 blend, f32 start);
void func_006D3980(Thing *t);
void func_006D3A80(Thing *t);
void func_006D3B60(Thing *t);
void func_006D4330(Thing *t);
void func_006D4480(Thing *t);
void func_00823340(DrawObjFull *obj, u16 v);
void func_0082A690(DrawObjFull *obj, u16 v);

s32 F2_func_006D2460(u8 *arg0) {
    if ((D_0023BFF4->type != 1) && (D_0023BFF4->type != 0)) {
        if (FIELD(arg0, u8, 0xC4A) == 0) {
            return 1;
        }
        return 0;
    }
    if (func_00634640(D_0023BFF4, 0) == 0) {
        if (!(D_0023BFF4->unkBA0 & 0x400)) {
            if ((D_0023BFF4->unk54F == 0xA) || (D_0023BFF4->unkBA0 & 8)) {
                goto block_7;
            }
            return 0;
        }
        return 1;
    }
block_7:
    return 1;
}


u8 F2_func_006D2500(u8 *arg0) {
    if ((D_0023BFF4->type != 1) && (D_0023BFF4->type != 0)) {
        return FIELD(arg0, u8, 0xC4A);
    }
    if (func_00634640(D_0023BFF4, 0) == 0) {
        if (!(D_0023BFF4->unkBA0 & 0x400)) {
            if ((D_0023BFF4->unk54F != 0xA) && !(D_0023BFF4->unkBA0 & 8)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}


void F2_func_006D2F20(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 var_v1;

    switch (arg0->act[2]) {
    case 0xFF:
        if (((s8)(func_0060E5B0(arg0, (s8 *) &arg0->unkAD0, (s16 *) &arg0->unkAC8, arg0->unkABC))) == 0) {
            func_006C4410(arg0);
            return;
        }
        arg0->unkC36 = 0x47;
block_11:
        arg0->act[2] = 1;
        FIELD(arg0, s8, 0xD84) = 0;
        arg0->unkC44[0] = arg0->unkABC[0];
        arg0->unkC44[1] = arg0->unkABC[1];
        arg0->unkC44[2] = arg0->unkABC[2];
        arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
        arg0->unkC9A = (s8)arg0->unkC9B;
        arg0->unkC9B = func_00602CF0(arg0, arg0->unkC44, arg0->unkABC, arg0->pos);
        if (func_006055F0(arg0, arg0->unkC44, 0x7FF8) == 0) {
            arg0->act[2] = 2;
            func_006C4300(arg0, 7, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
            return;
        }
        if (D_00707EA6 != (u16)arg0->layers[0].frame) {
            func_006C4300(arg0, 3, 0, 0.0f, 10.0f);
        }
    default:
block_28:
        D_0023BFEC = arg0->unkC44[0] - arg0->pos[0];
        temp_f0 = arg0->unkC44[2] - arg0->pos[2];
        D_0023BFE8 = temp_f0;
        temp_f0_2 = func_00341860((D_0023BFEC * D_0023BFEC) + (temp_f0 * temp_f0));
        D_0023BFE4 = temp_f0_2;
        if (temp_f0_2 <= 100.0f) {
            if (func_006C0950(arg0) != 0) {
                arg0->act[0] = 8;
                arg0->act[1] = 1;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                return;
            }
            arg0->unkC9A = (s8)arg0->unkC9B;
            arg0->unkC9B = func_00602CF0(arg0, arg0->unkC44, arg0->unkABC, arg0->pos);
            arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        if ((s8)arg0->padC83 != 0) {
            var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v1;
        break;
    case 0:
        if (func_00551550(arg0->unkAD0, arg0, arg0->unkABC, &arg0->unkAC8, 0) != 0) {
            goto block_11;
        }
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        D_0023C000 = 0;
loop_21:
        if (D_0023C000 >= 4) {
            goto block_28;
        }
        if (func_006035C0(arg0, &D_00476DD0[D_0023C000], 0x4718, 170.0f, 0x14) != 0) {
            D_0023BFF4 = &D_00476DD0[D_0023C000];
            arg0->target = D_0023BFF4;
            arg0->unkC26 = (u8)D_0023C000;
            func_006C4730(arg0);
            return;
        }
        D_0023C000 += 1;
        goto loop_21;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = (s16)(4 / (s32)D_0023BF7C);
            func_006C4300(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 1;
            arg0->rot[1] ^= -0x8000;
        }
        break;
    }
}


void F2_func_006D4680(u8 *arg0) {
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 1);
    ((s16 (*)(u8 *)) F2_D_0024A298[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006D46B0(Thing *arg0) {
    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    D_0023BFF0 = arg0->unk11C;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
        func_006352B0(D_0023BFF0);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x46;
        }
        arg0->act[2] = 1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        *(D_0071A075 + (arg0->set * 0x60)) |= 1;
        func_006C4300(arg0, 0x13, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        arg0->unk54A |= 1;
        func_0055C030(arg0, 1.0f);
        break;
    }
}


s32 F2_func_006D4BB0(Thing *arg0) {
    return func_0060EF30(arg0);
}


void F2_func_006D6A90(Thing *arg0) {
    arg0->unkE--;
    if (((s16)(arg0->unkE)) <= 0) {
        func_006CCC10(arg0, 2, 0);
    }
}


void F2_func_006D6AF0(Thing *arg0) {
    u8 frame[0x30];
    s64 temp_a2;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkE = 0x5A;
        arg0->unkC = 0xA;
        FIELD(frame, f32, 0x20) = 0.0f;
        FIELD(frame, s32, 0x24) = 0;
        FIELD(frame, s32, 0x28) = 0;
        func_005AF680(arg0->mtx, (f32 *)(frame + 0x20));
        func_00680410(arg0, arg0->pos);
        temp_a2 = (s8)((func_001ADEF0(1) & 0xFFFF & 1));
        switch (D_00306590.unk1A) {
        case 0x1B:
        case 0x1E:
        case 0x1D:
            func_001B70B0(arg0->pos, (temp_a2 == 0) ? 0x48 : 0x49);
            break;
        default:
            func_001B70B0(arg0->pos, (temp_a2 == 0) ? 0x18 : 0x19);
            break;
        }
        break;
    case 1:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->unkE = 0;
        }
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] += 1;
            arg0->unkB1E = 0;
            arg0->parts[0x21] &= 0xFE;
            if (arg0->unk5 == 0) {
                func_005A9960(arg0, 0x6F, 1);
                return;
            }
            func_005A9960(arg0, 0xC9, 1);
        }
        break;
    case 2:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->parts[0x21] |= 1;
            func_006CCC10(arg0, 1, 0);
        }
        break;
    }
}


void F2_func_006D6CF0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 5;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 9);
}


s32 F2_func_006D8C10(u8 *arg0) {
    u16 temp_s1;
    u8 temp_s0;

    u8 *temp_v0;

    temp_s1 = FIELD(arg0, u16, 4);
    temp_s0 = FIELD(arg0, u8, 8);
    temp_v0 = func_00551820(FIELD(arg0, u8, 0));
    if (temp_v0 == NULL) {
    } else if (FIELD(temp_v0, u8, 0x30) == 0) {
        FIELD(temp_v0, u16, 0x66) = temp_s1;
        FIELD(temp_v0, u8, 0x72) = temp_s0;
    }
    return 0;
}


s32 F2_func_006D91C0(u8 *arg0) {
    DrawObjFull *temp_a0;
    DrawObjFull *var_s1;
    DrawObjFull *var_s1_2;
    s32 temp_s2;
    s32 temp_s3;
    u32 var_s0;

    u32 var_s0_2;

    temp_s2 = FIELD(arg0, s32, 8);
    temp_s3 = FIELD(arg0, s32, 4);
    if (FIELD(arg0, s32, 0) == 0) {
        if (temp_s3 == 4) {
            var_s0 = 0;
            var_s1 = D_00476DD0;
            while (var_s0 < (u32)D_0023BE14) {
                if ((var_s1->active != 0) && (var_s1->isNpc != 0)) {
                    F2_func_007E97D0(var_s1, temp_s2);
                }
                var_s0 += 1;
                var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
            }
        } else {
            temp_a0 = &D_00476DD0[temp_s3];
            if ((temp_a0->active != 0) && (temp_a0->isNpc != 0)) {
                F2_func_007E97D0(temp_a0, temp_s2);
            }
        }
    } else {
        var_s0_2 = 0;
        var_s1_2 = D_00476DD0;
        while (var_s0_2 < (u32)D_0023BE14) {
            if ((var_s1_2->active != 0) && (var_s1_2->isNpc != 0) && (var_s1_2->unkB98 == temp_s3)) {
                F2_func_007E97D0(var_s1_2, temp_s2);
            }
            var_s0_2 += 1;
            var_s1_2 = (DrawObjFull *)((u8 *)var_s1_2 + 0x1100);
        }
    }
    return 0;
}


s32 F2_func_006D9610(s32 *arg0) {
    s32 var_a2;
    s32 var_v0;

    u8 *temp_a3;

    var_a2 = 0;
    var_v0 = 0 * 0x10;
    do {
        temp_a3 = (u8 *)D_00476DD0 + ((var_v0 + var_a2) << 8);
        if ((FIELD(temp_a3, s8, 0) != 0) && (FIELD(temp_a3, u8, 0xBB4) != 0)) {
            if (*arg0 != 1) {
                FIELD(temp_a3, s32, 0x1050) = 0;
            } else {
                FIELD(temp_a3, s32, 0x1050) = 1;
            }
        }
        var_a2 += 1;
        var_v0 = var_a2 * 0x10;
    } while (var_a2 < 8);
    return 0;
}


s32 F2_func_006D97F0(s32 *arg0) {
    s32 temp_a2;
    s32 var_a3;
    s32 var_v0;

    u8 *temp_a4;

    temp_a2 = *arg0;
    var_a3 = 0;
    var_v0 = 0 * 0x10;
    do {
        temp_a4 = (u8 *)D_00476DD0 + ((var_v0 + var_a3) << 8);
        if ((FIELD(temp_a4, s8, 0) != 0) && (FIELD(temp_a4, u8, 0xBB4) != 0)) {
            switch (temp_a2) {
            default:
                FIELD(temp_a4, s8, 0x10D0) = 0;
                break;
            case 1:
                FIELD(temp_a4, s8, 0x10D0) = 1;
                break;
            case 2:
                FIELD(temp_a4, s8, 0x10D0) = 2;
                break;
            }
        }
        var_a3 += 1;
        var_v0 = var_a3 * 0x10;
    } while (var_a3 < 8);
    return 0;
}


void F2_func_006DA2B0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A338[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006DA2D0(Thing *arg0) {
    DrawObjFull *temp_v0;

    u8 *temp_a3;

    temp_v0 = &D_00476DD0[func_0060DFA0(arg0) & 0xFF];
    D_0023C028 = temp_v0;
    arg0->target = temp_v0;
    arg0->unkC26 = D_0023C028->kind;
    arg0->unkD45 = 0;
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->visible = 1;
    arg0->shadow = 1;
    if (arg0->unkC2B != 1) {
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
    } else {
        arg0->act[0] = 0;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
    }
    arg0->unkC94 |= 0x201;
    func_006D36F0(arg0, 0, 0, 0.0f, 0.0f);
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    FIELD(arg0, s16, 0xD6E) = 0;
    FIELD(arg0, s8, 0xD83) = 0;
    FIELD(arg0, s16, 0xD62) = 1;
    FIELD(arg0, s16, 0xD68) = 0;
    arg0->unkC9B = 0;
    arg0->unkC9A = 0;
    arg0->maxHp = arg0->hp;
    FIELD(arg0, s16, 0xD66) = (s16)(arg0->hp - 0x3E8);
    D_0023C034 = 0;
    while (D_0023C034 < (s32)arg0->anims->per) {
        arg0->layers[D_0023C034].unk10[0xB] = 0;
        D_0023C034 += 1;
    }
    arg0->padD2D[4] = 8;
    arg0->padD41[2] = 0xC;
    arg0->unk1A8 = (u8 *) D_00707D74;
    arg0->unk1D8 = (u8 *) F2_D_0024A324;
    temp_a3 = FIELD(*D_006F4D2C, u8 *, 4);
    arg0->unkC70.v[0] = FIELD(temp_a3, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_a3, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_a3, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_a3, f32, 0xC);
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 0x10;
    arg0->unk552 = 0x16;
    arg0->unkC84 = 1;
    FIELD(arg0, s16, 0xD60) = 0;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
}


void F2_func_006DA580(Thing *arg0) {
    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    if (arg0->act[2] == 0) {
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
            arg0->act[3] = 0;
            arg0->unkC2B = 0;
            func_006D3980(arg0);
        }
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_006DCF50(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x43;
    case 0:
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        func_006D36F0(arg0, 5, 0, 0.0f, 5.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            func_006D3980(arg0);
        }
        break;
    }
}


s32 F2_func_006DE5A0(Thing *arg0) {
    return func_0060EF30(arg0);
}


s32 F2_func_006DE5B0(Thing *arg0) {
    u8 frame[0x30];

    func_00603260(arg0, arg0->unkC2A);
    D_0023C024 = func_00605D80(arg0);
    arg0->unk11C = D_0023C024;
    func_00346DE0(arg0, D_0023C024, (Rot4 *)(frame + 0x28));
    arg0->unkB1F = ((u32)((arg0->rot[1] - FIELD(frame, Rot4, 0x28).v[1]) & 0xFFFF) >> 0xD) & 0xFFFF;
    arg0->unkB1F &= 7;
    arg0->unk1D8 = (u8 *) F2_D_0024A324;
    arg0->unk10 = (s16)(8 / (s32)D_0023BF7C);
    func_006352F0(D_0023C024);
    D_006F74F0[arg0->pad140[1]](arg0, 0x2B);
    if ((func_006D4410(arg0) & 0xFF) == 1) {
        return 0;
    }
    if (arg0->pad120[0x1E] != 4) {
        FIELD(arg0, s32, 0x138) = (s32)((s32)FIELD(arg0, s32, 0x138) / 5);
        func_006057B0(arg0, arg0->unkC24);
        if (arg0->unkC94 & 0x20) {
            arg0->unkC36 = 0x58;
        }
    }
    switch (((s8)(func_0060F0C0(arg0, D_0023C024, 0x1F4)))) {
    case 1:
        arg0->unk32 = 0xFF;
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        func_006352B0(D_0023C024);
        return 0;
    case 2:
        func_006D4330(arg0);
        if (arg0->act[0] == 2) {
            arg0->unkC94 &= ~0x20;
        }
        return 1;
    default:
        if (arg0->pad120[0x1E] == 4) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
        } else {
            arg0->padCD0[0x18] = 0;
            arg0->pushA.unk2[2] = 0;
            func_005777B0(F2_D_0024A340, &arg0->padCD0[8]);
        }
        return 1;
    }
}


void F2_func_006DEF70(DrawObjFull *arg0) {
    f32 var_f13;

    u8 temp_a0;

    arg0->unk54A |= 0x1F;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->unk54F = 0x43;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        NO_STEP(arg0);
        arg0->unkC34[0] = arg0->unkABC[0];
        arg0->unkC34[2] = arg0->unkABC[2];
        arg0->unkC34[1] = arg0->unk38[1];
        arg0->unkC4C = (s16)arg0->unkAC8;
        func_0063C1B0(arg0, 0);
        break;
    default:
        if (func_0063C1B0(arg0, 0) != 0) {
            arg0->act[2] = 1;
        }
        break;
    case 1:
        arg0->act[2] = temp_a0 + 1;
        arg0->unk54F = 0x43;
        arg0->unkBA8 = 1.0f;
        func_0055C520((Thing *) arg0);
        if (arg0->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(arg0, 0.0f, var_f13, (s16 *) F2_D_0024A380);
        func_00585300(arg0->unkC7C, 0);
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 3:
        func_00585300(arg0->unkC7C, 1);
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 20.0f);
        func_0055C4E0((Thing *) arg0);
        break;
    }
}


void F2_func_006DF190(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_0074DEA0[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_0074DE40[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_006DF220(Job *arg0) {
    s32 temp_a0;
    u16 temp_v1_3;

    u16 temp_v1_4;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 6;
        }
        if (arg0->step == 1) {
            arg0->step = 6;
        }
        if (arg0->step == 2) {
            arg0->step = 6;
        }
        if (arg0->step == 3) {
            arg0->step = 5;
        }
        if (arg0->step == 4) {
            arg0->step = 6;
        }
        if (arg0->step == 5) {
            arg0->step = 5;
        }
        if (arg0->step == 6) {
            arg0->step = 6;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 6;
        }
        if (arg0->step == 1) {
            arg0->step = 6;
        }
        if (arg0->step == 2) {
            arg0->step = 6;
        }
        if (arg0->step == 3) {
            arg0->step = 5;
        }
        if (arg0->step == 4) {
            arg0->step = 6;
        }
        if (arg0->step == 5) {
            arg0->step = 5;
        }
        if (arg0->step == 6) {
            arg0->step = 6;
        }
    }
    switch (arg0->step) {
    case 0:
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        arg0->step += 1;
        break;
    case 1:
        func_00574F30(arg0, 2, 6);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x10) {
            func_005405F0(5, 1, arg0->player);
            arg0->step = 3;
            func_001B6FD0(NULL, 5);
        } else {
            func_005405F0(6, 1, arg0->player);
            arg0->step = 4;
        }
        FIELD(arg0, u16, 0x78) = 0x3C;
        break;
    case 3:
        temp_v1_3 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_3;
        if ((temp_v1_3 & 0xFFFF) <= 0) {
            arg0->step = 5;
            return;
        }
        break;
    case 4:
        temp_v1_4 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_4;
        if ((temp_v1_4 & 0xFFFF) <= 0) {
            arg0->step = 6;
        }
        break;
    case 5:
        func_005403E0(arg0->args[1], 1);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 6:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_006DF670(Job *arg0) {
    s32 temp_a1;
    s8 temp_a1_2;
    u16 temp_a0;

    u16 temp_a0_2;

    temp_a1 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (!(temp_a1 & 0x04000000)) {
        if (D_0048BF60.unk1E[0] == 0) {
            if (temp_a1 & 0x08000000) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->step = 4;
    }
    temp_a1_2 = arg0->step;
    switch (temp_a1_2) {
    case 0:
        arg0->step = temp_a1_2 + 1;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_005405F0(9, 0, arg0->player);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        arg0->step = temp_a1_2 + 1;
        FIELD(arg0, u16, 0x78) = 0x14;
        func_001B6FD0(NULL, 9);
        break;
    case 2:
        temp_a0 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_a0;
        if ((temp_a0 & 0xFFFF) <= 0) {
            arg0->step += 1;
            FIELD(arg0, u16, 0x78) = 0xB4;
            func_001B6FD0(NULL, 0xA);
        }
        break;
    case 3:
        temp_a0_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_a0_2;
        if ((temp_a0_2 & 0xFFFF) <= 0) {
            arg0->step += 1;
            func_00574C00(8, 0x3C);
        }
        break;
    case 4:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_006DF8C0(Job *arg0) {
    if (func_00589C20() != 0) {
        arg0->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 4;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->unk3 = 4;
        func_005405F0(0x6A, 1, arg0->player);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_0058EB70(FIELD(arg0, u8, 0x6C), 0xFFFF);
        if (*F2_D_0048FE78 & 0x04000000) {
            func_00574ED0(arg0, 1);
            FIELD(arg0, s16, 0x1A) = 0;
            FIELD(arg0, s16, 0x18) = 0;
            FIELD(arg0, s16, 0x16) = 0;
            FIELD(arg0, s16, 0x14) = 0;
            FIELD(arg0, s16, 0x12) = 0;
            func_00586E40(arg0);
            func_00574C10(arg0->args[4], 1);
            return;
        }
        arg0->step = 5;
        arg0->unk9[1] = 0x3C;
        func_00574C00(0x2C, 0x3C);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 4))) == 2) {
            func_00574C00(arg0->args[4] + 1, 1);
            func_00574D30((char **)D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_00586C80(arg0, 0x23, 4, arg0->args[4] + 1);
        break;
    case 3:
        if (((F2_func_006DFCE0((u8 *)arg0, F2_D_0074DF00 + (((s32)(func_001ADEF0(0) & 0xFFFF) % 16) * 4)) == 1) ? 0 : -1) != -1) {
            if (!(D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F)))) {
                func_005403E0(arg0->args[0], 1);
                func_005405F0(0xB, 1, arg0->player);
                func_001B6FD0(NULL, 0x11E);
            }
        }
    case 4:
        func_005405F0((u32)arg0->args[1], 0, arg0->player);
        func_005405F0(0x6A, 0, arg0->player);
        if (*D_003AEF55 == arg0->args[3]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    case 5:
        arg0->unk9[1] = (s8)arg0->unk9[1] - 1;
        if (((s8)(arg0->unk9[1])) == 0) {
            func_005405F0((u32)arg0->args[1], 0, arg0->player);
            func_005405F0(0x6A, 0, arg0->player);
            if (*D_003AEF55 == arg0->args[3]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


s32 F2_func_006DFCE0(u8 *arg0, u8 *arg1) {
    if ((FIELD(arg1, u8, 0) == FIELD(arg0, u8, 0x14)) && ((FIELD(arg1, u8, 1) == FIELD(arg0, u8, 0x16)) && (FIELD(arg1, u8, 2) == FIELD(arg0, u8, 0x18)) && (FIELD(arg1, u8, 3) == FIELD(arg0, u8, 0x1A)))) {
        return 1;
    }
    return 0;
}


void F2_func_006DFFC0(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 4;
        }
        if (arg0->step == 1) {
            arg0->step = 4;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 4;
        }
        if (arg0->step == 1) {
            arg0->step = 4;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 4;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        arg0->step += 1;
        break;
    case 1:
        func_00574F30(arg0, 2, 4);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        arg0->step = 3;
        func_005405F0(0xD, 1, arg0->player);
        func_005403E0(arg0->args[1], 1);
        func_001B6FD0(NULL, 7);
        FIELD(arg0, u16, 0x78) = 0x28;
        break;
    case 3:
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if (!(temp_v1_2 & 0xFFFF)) {
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00588E30(arg0);
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        }
        break;
    case 4:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_006E0340(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    if (D_0048AD94 & 0x20) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 3;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        if (D_0048AD94 & 8) {
            arg0->step += 1;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[4], 1);
        } else {
            arg0->step = 4;
            FIELD(arg0, u16, 0x78) = 0x3C;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_005403E0(arg0->args[1], 1);
        func_001B6FD0(NULL, 0);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 4:
        func_00574C00(0xC, 1);
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if ((temp_v1_2 & 0xFFFF) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E07A0(Job *arg0) {
    u8 *temp_v0;

    if ((FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) && (*D_003AEF55 == arg0->args[2])) {
        *D_003AEF56 = 0;
        D_003AEF84[*D_003AEF55].on = 0;
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 2;
        arg0->step += 1;
        temp_v0 = func_00543800(arg0, F2_func_006E50E0);
        if (temp_v0 != NULL) {
            FIELD(temp_v0, u8, 6) = func_00551690(7);
            FIELD(arg0, u8 *, 0x78) = temp_v0;
            arg0->unk74[0x14] += 1;
        }
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        arg0->unk74[0x14] = 0x3C;
        break;
    case 1:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E09D0(Job *arg0) {
    s32 temp_a0;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (!(temp_a0 & 0x04000000)) {
        if (D_0048BF60.unk1E[0] == 0) {
            if (temp_a0 & 0x08000000) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->step = 2;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 2;
        arg0->step += 1;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        arg0->unk74[0x14] = 0x3C;
        break;
    case 1:
        if (!(D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F)))) {
            func_00574C00(0xE, 1);
        }
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E0C20(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 3;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        if (D_0048AD94 & 8) {
            arg0->step += 1;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[4], 1);
        } else {
            arg0->step = 4;
            FIELD(arg0, u16, 0x78) = 0x3C;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_005405F0(0x19, 1, arg0->player);
        func_005403E0(arg0->args[1], 1);
        func_001B6FD0(NULL, 2);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 4:
        func_00574C00(0x1B, 1);
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if ((temp_v1_2 & 0xFFFF) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E1080(Job *arg0) {
    s32 temp_a0;
    u16 temp_v1;

    u8 *temp_v0_3;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (!(temp_a0 & 0x04000000)) {
        if (D_0048BF60.unk1E[0] == 0) {
            if (temp_a0 & 0x08000000) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(3) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] |= 0x80;
        FIELD(arg0, s32, 0x7C) = (s32)(func_00551690(4) & 0xFF);
        D_00470090.partFlags[FIELD(arg0, s32, 0x7C)] &= 0x7F;
        temp_v0_3 = func_00543800(arg0, F2_func_006E5550);
        if (temp_v0_3 != NULL) {
            FIELD(temp_v0_3, u8, 6) = func_00551690(4);
        }
        FIELD(arg0, u16, 0x78) = 8;
        break;
    case 1:
        temp_v1 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1;
        if (!(temp_v1 & 0xFFFF)) {
            func_00588D30(0, 0x12, D_006D66F0[D_00306590.unk1A], (s32)D_0048BF60.unk1D);
            arg0->step += 1;
        }
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E1230(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_4;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (!(temp_a0 & 0x04000000)) {
        if (D_0048BF60.unk1E[0] == 0) {
            if (temp_a0 & 0x08000000) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->step = 2;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->unk3 = 2;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x28);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        FIELD(arg0, u16, 0x78) = 0x3C;
        break;
    case 1:
        if (arg0->args[4] != 0xFF) {
            if (!(D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F)))) {
                func_00574C00(arg0->args[4], 1);
            }
        }
        temp_v1_4 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_4;
        if (!(temp_v1_4 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        if (arg0->args[1] != 0xFF) {
            func_005403E0(arg0->args[1], 1);
        }
        if (arg0->args[0] != 0xFF) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
        }
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E14B0(Job *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    u16 temp_v1;
    u16 temp_v1_2;
    u16 temp_v1_3;
    u16 temp_v1_4;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    temp_a1 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    temp_a0 = temp_a1 & 0x04000000;
    if ((temp_a0 != 0) || (D_0048BF60.unk1E[0] != 0) || (temp_a1 & 0x08000000)) {
        if (temp_a0 != 0) {
            arg0->step = 6;
        }
    }
    arg0->unk3 = 6;
    D_0048BF60.unkB9 |= 4;
    switch (arg0->step) {
    case 0:
        arg0->step++;
        if (arg0->args[2] != 0xFF) {
            arg0->args[2] = 7;
            func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x28);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        FIELD(arg0, u16, 0x78) = 0x14;
        break;
    case 1:
        temp_v1 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1;
        if (!(temp_v1 & 0xFFFF)) {
            arg0->step += 1;
            temp_v0 = func_00543800(arg0, F2_func_006E5780);
            if (temp_v0 != NULL) {
                FIELD(temp_v0, u8, 6) = func_00551690(3);
            }
            temp_v0_2 = func_00543800(arg0, F2_func_006E5780);
            if (temp_v0_2 != NULL) {
                FIELD(temp_v0_2, u8, 6) = func_00551690(5);
            }
            FIELD(arg0, u16, 0x78) = 0x5A;
            return;
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if (!(temp_v1_2 & 0xFFFF)) {
            arg0->step += 1;
            if (arg0->args[2] != 0xFF) {
                arg0->args[2] = 8;
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            FIELD(arg0, u16, 0x78) = 0x14;
        }
        break;
    case 3:
        temp_v1_3 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_3;
        if (!(temp_v1_3 & 0xFFFF)) {
            arg0->step += 1;
            if (!(*D_0048AD9C & 0x400000)) {
                temp_v0_3 = func_00543800(arg0, F2_func_006E59F0);
                if (temp_v0_3 != NULL) {
                    FIELD(temp_v0_3, u8, 6) = func_00551690(0);
                }
            }
            FIELD(arg0, u16, 0x78) = 0x64;
        }
        break;
    case 4:
        temp_v1_4 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_4;
        if (!(temp_v1_4 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 5:
        func_005403E0(arg0->args[1], 1);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    case 6:
        func_005403E0(arg0->args[1], 1);
        func_005403E0(0x7D, 1);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E3600(Job *arg0) {
    u8 *temp_v0;

    u8 *temp_v0_2;

    if ((FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) && (*D_003AEF55 == arg0->args[2])) {
        *D_003AEF56 = 0;
        D_003AEF84[*D_003AEF55].on = 0;
    }
    if (F2_D_0048FE7C & 0x400) {
        arg0->step = 5;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
        arg0->unk74[0x14] = 0xA;
        break;
    case 1:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
            arg0->unk74[0x14] = 0xA;
            func_001B6FD0(NULL, 0x24);
            return;
        }
        break;
    case 2:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
            temp_v0 = func_00543800(arg0, F2_func_006E5C40);
            if (temp_v0 != NULL) {
                FIELD(temp_v0, u8, 6) = func_00551690(FIELD(arg0, u8, 0x6C));
                FIELD(arg0, u8 *, 0x78) = temp_v0;
                arg0->unk74[0x14] += 1;
            }
            if (arg0->args[2] != 0xFF) {
                func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
            }
            arg0->unk74[0x14] = 0x28;
        }
        break;
    case 3:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
        }
        break;
    case 4:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    case 5:
        temp_v0_2 = func_00543800(arg0, F2_func_006E5C40);
        if (temp_v0_2 != NULL) {
            FIELD(temp_v0_2, u8, 6) = func_00551690(FIELD(arg0, u8, 0x6C));
            FIELD(arg0, u8 *, 0x78) = temp_v0_2;
            arg0->unk74[0x14] += 1;
        }
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E3900(Job *arg0) {
    s16 temp_a0_3;

    switch (arg0->step) {
    case 0:
        arg0->step++;
        FIELD(arg0, s32, 0x78) = (s32)FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
    case 1:
        if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
            FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0) = 0;
        }
        temp_a0_3 = FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        if (temp_a0_3 <= 0) {
            arg0->step += 1;
            func_001B6FD0((f32 *)(F2_D_0074DF40 + (arg0->args[1] * 0xC)), 0x18);
            F2_func_005B2C80((f32 *)(F2_D_0074DF40 + (arg0->args[1] * 0xC)), (s32)F2_D_0074DFC0[arg0->args[1]], (u32)F2_D_0074DFD8[arg0->args[1]], 1);
            return;
        }
        if (FIELD(arg0, s32, 0x78) != temp_a0_3) {
            func_001B6FD0((f32 *)(F2_D_0074DF40 + (arg0->args[1] * 0xC)), 0x1A);
            F2_func_005B2C80((f32 *)(F2_D_0074DF40 + (arg0->args[1] * 0xC)), (s32)F2_D_0074DFC0[arg0->args[1]], (u32)F2_D_0074DFD8[arg0->args[1]], 0);
        }
        FIELD(arg0, s32, 0x78) = (s32)FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        break;
    case 2:
        func_005403E0(arg0->args[0], 1);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E3B50(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    switch (arg0->step) {
    case 0:
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        if (D_0048AD94 & 8) {
            if (D_0048AD94 & 0x100000) {
                arg0->step += 1;
                func_00574ED0(arg0, 1);
                func_00574C10(arg0->args[4], 1);
            } else if (F2_D_0048FE74 & 0x800) {
                arg0->step += 1;
                func_00574ED0(arg0, 1);
                func_00574C10(arg0->args[4], 1);
            } else {
                arg0->step = 4;
                FIELD(arg0, u16, 0x78) = 0x3C;
                func_00574C00(0x20, 0x3C);
            }
        } else {
            arg0->step = 4;
            FIELD(arg0, u16, 0x78) = 0x3C;
            func_00574C00(0x1E, 0x3C);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        if (D_0048AD94 & 0x100000) {
            func_00574F30(arg0, 2, 3);
            func_00574C10(arg0->args[4], 1);
            return;
        }
        if (F2_D_0048FE74 & 0x800) {
            func_00574F30(arg0, 2, 3);
            func_00574C10(arg0->args[4], 1);
            return;
        }
        arg0->step = 3;
        break;
    case 2:
        func_005403E0(arg0->args[1], 1);
        func_005405F0(0x30, 1, arg0->player);
        func_001B6FD0(NULL, 0x28);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 4:
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if ((temp_v1_2 & 0xFFFF) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E4050(Job *arg0) {
    u8 frame[0xA0];
    u128 *var_a1;
    s32 *temp_s1;
    s32 var_a0;
    s64 temp_a1;
    s64 temp_s0;
    s64 var_a1_2;
    s64 var_s0;
    s64 var_s3;
    u8 *var_a2;

    u8 *temp_v0;

    var_a2 = F2_D_0074DFF0;
    var_a1 = (u128 *)(frame + 0x60);
    var_a0 = 3;
    FIELD(frame, s16, 0x9C) = F2_D_0024A390;
    do {
        var_a0 -= 1;
        *var_a1 = FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_a0 > 0);
    temp_s1 = arg0->args;
    switch (arg0->step) {
    case 0:
        arg0->step++;
        var_s3 = 0;
        FIELD(arg0, u16, 0x86) = (u16)FIELD(((((D_0048BF60.unkBA * 6) + ((s32)(func_001ADEF0(0) & 0xFFFF) % 6)) * 2) + (s32)frame), u16, 0x60);
        arg0->unk74[0x10] = 0;
        arg0->unk74[0x11] = 0;
        arg0->args[3] = 0xA;
        arg0->args[4] = 0;
        do {
            temp_v0 = func_00543800(arg0, func_005D3990);
            if (temp_v0 != NULL) {
                temp_s0 = (s16)(var_s3);
                FIELD(temp_v0, u8, 6) = func_00551690((arg0->args[2] + (temp_s0 * 3)) & 0xFF);
                FIELD(temp_v0, u8, 4) = (u8)FIELD((temp_s0 + (s32)frame), u8, 0x9C);
                FIELD(&temp_s1[temp_s0], u8 *, 0x1C) = temp_v0;
                arg0->unk74[0x10] += 1;
            }
            var_s3 = (s16)((var_s3 + 1));
        } while (var_s3 < 2);
        break;
    case 1:
        if (F2_D_0048FE74 & 0x1000) {
            FIELD(arg0, u16, 0x88) += 1;
            func_005405F0(0x2C, 0, 0);
            var_s0 = 0;
            if (FIELD(arg0, u16, 0x86) == FIELD(arg0, u16, 0x88)) {
                arg0->step += 1;
                return;
            }
            var_a1_2 = (s64)0 << 0x30;
            do {
                temp_a1 = var_a1_2 >> 0x30;
                FIELD(FIELD(&temp_s1[temp_a1], u8 *, 0x1C), s16, 0x10) = 1;
                if (temp_a1 == 1) {
                    func_001B6FD0(NULL, 0x25);
                }
                var_s0 = (s16)((var_s0 + 1));
                var_a1_2 = (s64)var_s0 << 0x30;
            } while (var_s0 < 2);
        }
        break;
    case 2:
        if (arg0->count == 0) {
            func_005403E0(arg0->args[0], 1);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E4290(Job *arg0) {
    u8 frame[0xA0];
    f32 *temp_s0;
    s32 temp_a0;
    s32 temp_s3;
    s32 var_s2;
    s32 var_v0;

    u16 *temp_s1;

    var_s2 = 0;
    var_v0 = 0 * 4;
    do {
        temp_s3 = FIELD(((u8 *)arg0 + var_v0), s32, 0x60);
        temp_a0 = temp_s3 - 1;
        if (temp_s3 != 0) {
            temp_s1 = &F2_D_0024A398[temp_a0];
            temp_s0 = (f32 *)(F2_D_0074E020 + (temp_a0 * 0xC));
            F2_func_005B1210(temp_s0, (s64)(s16) *temp_s1, F2_D_0074E060[temp_a0], F2_D_0074E050[temp_a0]);
            if ((temp_s3 - 1) != 0) {
                func_0018F7C0((f32 *)(frame + 0x60));
                func_00340210(0, (s32) *temp_s1, 0, (Mat44 *) (frame + 0x60));
                F2_func_005B27E0(0x5C, (f32 *)(frame + 0x60), temp_s0, 0);
            }
        }
        var_s2 += 1;
        var_v0 = var_s2 * 4;
    } while (var_s2 < 5);
    func_00588E30(arg0);
}


void F2_func_006E4390(Job *arg0) {
    s32 temp_a0;
    s32 temp_s0;
    s32 var_s0;
    s32 var_s1;

    s32 var_v0;

    var_s1 = 0;
    var_v0 = 0 * 4;
    do {
        temp_s0 = FIELD(((u8 *)arg0 + var_v0), s32, 0x60);
        temp_a0 = temp_s0 - 1;
        if (temp_s0 != 0) {
            func_005AE290((f32 *)(F2_D_0074E078 + (temp_a0 * 0xC)), F2_D_0024A3A0[temp_a0]);
            if ((temp_s0 - 1) == 0) {
                var_s0 = 0;
                do {
                    F2_func_005B10D0((f32 *)(F2_D_0074E090 + (var_s0 * 0xC)), func_001ADEF0(1) & 0xFFFF & 0x1F, 1.0f);
                    var_s0 += 1;
                } while (var_s0 < 4);
            }
        }
        var_s1 += 1;
        var_v0 = var_s1 * 4;
    } while (var_s1 < 5);
    func_001B6FD0(NULL, 0x174);
    func_00588E30(arg0);
}


void F2_func_006E4480(Job *arg0) {
    u8 frame[0x70];


    FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_0074E0C0, s64, 0);
    FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_0074E0C0, f32, 8);
    func_0018F7C0((f32 *)(frame + 0x20));
    F2_func_005521B0(0, (s32) (frame + 0x20), (s32)((arg0->args[0] * 0xC) + (s32)frame + 0x60), 3);
    func_00588E30(arg0);
}


void F2_func_006E4500(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (!(temp_a0 & 0x04000000)) {
        if (D_0048BF60.unk1E[0] == 0) {
            if (temp_a0 & 0x08000000) {
                goto block_3;
            }
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->unk3 = 2;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (arg0->args[4] != 0xFF) {
            func_00574C00(arg0->args[4], 0x3C);
        }
        FIELD(arg0, u16, 0x78) = 0x3C;
        break;
    case 1:
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if (!(temp_v1_2 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E46F0(Job *arg0) {
    s32 temp_a0;

    u16 temp_v1_2;

    temp_a0 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if ((temp_a0 & 0x04000000) || (D_0048BF60.unk1E[0] != 0) || (temp_a0 & 0x08000000)) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 4;
        }
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 3;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        if (D_0048AD94 & 8) {
            arg0->step += 1;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[4], 1);
        } else {
            arg0->step = 4;
            FIELD(arg0, u16, 0x78) = 0x3C;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_005403E0(arg0->args[1], 1);
        func_005405F0(0x46, 1, arg0->player);
        func_001B6FD0(NULL, 0);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 4:
        func_00574C00(0x25, 1);
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if ((temp_v1_2 & 0xFFFF) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E4B50(Job *arg0) {
    s16 temp_a0;
    s16 temp_a1_3;

    s16 temp_a1_4;

    arg0->unk3 = (u8)arg0->step;
    if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
        FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0) = 0;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        temp_a0 = FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        FIELD(arg0, s32, 0x78) = ((temp_a0 < 0) ? (s32)(temp_a0 + 1) >> 1 : temp_a0 >> 1);
        FIELD(arg0, s32, 0x7C) = (s32)FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        break;
    case 1:
        temp_a1_3 = FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        if (temp_a1_3 <= 0) {
            arg0->step = 3;
            func_001B6FD0((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0x56);
            func_005403E0(arg0->args[0], 1);
            F2_func_005B2C80((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0, 2, 1);
            return;
        }
        if ((u32)temp_a1_3 < (u32)FIELD(arg0, s32, 0x78)) {
            arg0->step = 2;
            func_001B6FD0((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0x57);
            func_005403E0(arg0->args[1], 1);
            F2_func_005B2C80((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0, 2, 2);
            return;
        }
        if (FIELD(arg0, s32, 0x7C) != temp_a1_3) {
            func_001B6FD0((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0x58);
            F2_func_005B2C80((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0, 2, 0);
        }
        FIELD(arg0, s32, 0x7C) = (s32)FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        break;
    case 2:
        temp_a1_4 = FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        if (temp_a1_4 <= 0) {
            arg0->step = 3;
            func_001B6FD0((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0x56);
            func_005403E0(arg0->args[0], 1);
            F2_func_005B2C80((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0, 2, 1);
            return;
        }
        if (FIELD(arg0, s32, 0x7C) != temp_a1_4) {
            func_001B6FD0((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0x58);
            F2_func_005B2C80((f32 *)(F2_D_0074E0D0 + (arg0->args[2] * 0xC)), 0, 2, 0);
        }
        FIELD(arg0, s32, 0x7C) = (s32)FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        break;
    case 3:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E4F50(Job *arg0) {
    switch (arg0->step) {
    case 0:
        if (((s16)(((u32)(func_001ADEF0(1) & 0xFFFF) % (u32)arg0->args[4]))) == 1) {
            arg0->step += 1;
            func_005405F0((u32)arg0->args[0], 1, arg0->player);
            func_001B6FD0((f32 *)(F2_D_0074E100 + (arg0->args[1] * 0xC)), arg0->args[2]);
            return;
        }
        arg0->step += 1;
        break;
    case 1:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E5030(Job *arg0) {
    u8 *temp_v0;

    if (arg0->step != 0) {
        return;
    }
    temp_v0 = func_00543800(arg0, F2_func_006E5310);
    if (temp_v0 != NULL) {
        FIELD(temp_v0, u8, 6) = func_00551690(3);
    }
    if (*D_003AEF55 == arg0->args[2]) {
        *D_003AEF56 = 0;
        D_003AEF84[*D_003AEF55].on = 0;
    }
    func_00588E30(arg0);
}


void F2_func_006E50E0(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a2;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_v1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a4;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_v1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 1);
            return;
        case 1:
            while (((s8)(var_v1)) < (D_00306590.unkC + 1)) {
                temp_a2 = FIELD(arg0, s16, 0xC);
                var_a4 = (u8 *)(F2_D_0024A3A4 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a3 = FIELD(var_a4, s32, 4);
                temp_f2 = FIELD(var_a4, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a2 + 1);
                temp_f1 = (((FIELD(var_a4, f32, 8) - temp_f2) * (f32)(temp_a2 - temp_a3)) / (f32)(FIELD(var_a4, s32, 0xC) - temp_a3)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a4, s32, 0xC)) {
                    var_a4 = (u8 *)((u8 *)var_a4 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a4, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                var_v1 = (s8)((var_v1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f1);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E5310(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a2;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_v1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a4;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_v1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 3);
            return;
        case 1:
            while (((s8)(var_v1)) < (D_00306590.unkC + 1)) {
                temp_a2 = FIELD(arg0, s16, 0xC);
                var_a4 = (u8 *)(F2_D_0024A3A8 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a3 = FIELD(var_a4, s32, 4);
                temp_f2 = FIELD(var_a4, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a2 + 1);
                temp_f1 = (((FIELD(var_a4, f32, 8) - temp_f2) * (f32)(temp_a2 - temp_a3)) / (f32)(FIELD(var_a4, s32, 0xC) - temp_a3)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a4, s32, 0xC)) {
                    var_a4 = (u8 *)((u8 *)var_a4 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a4, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                var_v1 = (s8)((var_v1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f1);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005403E0(0x29, 1);
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E5550(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a2;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_v1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a4;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_v1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 4);
            return;
        case 1:
            while (((s8)(var_v1)) < (D_00306590.unkC + 1)) {
                temp_a2 = FIELD(arg0, s16, 0xC);
                var_a4 = (u8 *)(F2_D_0024A3AC + (FIELD(arg0, s16, 0xE) * 8));
                temp_a3 = FIELD(var_a4, s32, 4);
                temp_f2 = FIELD(var_a4, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a2 + 1);
                temp_f1 = (((FIELD(var_a4, f32, 8) - temp_f2) * (f32)(temp_a2 - temp_a3)) / (f32)(FIELD(var_a4, s32, 0xC) - temp_a3)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a4, s32, 0xC)) {
                    var_a4 = (u8 *)((u8 *)var_a4 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a4, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                var_v1 = (s8)((var_v1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f1);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E5780(u8 *arg0) {
    u8 frame[0x80];
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a0_2;
    s32 temp_a1;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a2_3;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_s1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 0xC);
            return;
        case 1:
            while (((s8)(var_s1)) < (D_00306590.unkC + 1)) {
                temp_a0_2 = FIELD(arg0, s16, 0xC);
                var_a2_2 = (u8 *)(F2_D_0024A3B0 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a1 = FIELD(var_a2_2, s32, 4);
                temp_f2 = FIELD(var_a2_2, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a0_2 + 1);
                temp_f12 = (((FIELD(var_a2_2, f32, 8) - temp_f2) * (f32)(temp_a0_2 - temp_a1)) / (f32)(FIELD(var_a2_2, s32, 0xC) - temp_a1)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a2_2, s32, 0xC)) {
                    var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a2_2, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                func_00340310(0, func_001918C0(temp_f12) & 0xFFFF, 0, (f32 *)(frame + 0x40));
                func_00190D50((f32 *)((u8 *)(u8 *)arg0 + 0x30), D_00470090.partMtx[FIELD(arg0, u8, 6)].m[0], (const f32 *)(frame + 0x40));
                var_s1 = (s8)((var_s1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1];
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_3 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_3, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_3, f32, 0);
            var_a2_3 = (u8 *)((u8 *)var_a2_3 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E59F0(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a1;
    s32 temp_a2;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a3;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_s1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 0xD);
            return;
        case 1:
            while (((s8)(var_s1)) < (D_00306590.unkC + 1)) {
                temp_a1 = FIELD(arg0, s16, 0xC);
                var_a3 = (u8 *)(F2_D_0024A3B4 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a2 = FIELD(var_a3, s32, 4);
                temp_f2 = FIELD(var_a3, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a1 + 1);
                temp_f20 = (((FIELD(var_a3, f32, 8) - temp_f2) * (f32)(temp_a1 - temp_a2)) / (f32)(FIELD(var_a3, s32, 0xC) - temp_a2)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a3, s32, 0xC)) {
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a3, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                    func_001B6FD0(NULL, 0xE);
                }
                var_s1 = (s8)((var_s1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f20);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E5C40(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a2;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_v1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a4;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_v1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 1);
            return;
        case 1:
            while (((s8)(var_v1)) < (D_00306590.unkC + 1)) {
                temp_a2 = FIELD(arg0, s16, 0xC);
                var_a4 = (u8 *)(F2_D_0024A3B8 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a3 = FIELD(var_a4, s32, 4);
                temp_f2 = FIELD(var_a4, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a2 + 1);
                temp_f1 = (((FIELD(var_a4, f32, 8) - temp_f2) * (f32)(temp_a2 - temp_a3)) / (f32)(FIELD(var_a4, s32, 0xC) - temp_a3)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a4, s32, 0xC)) {
                    var_a4 = (u8 *)((u8 *)var_a4 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a4, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                var_v1 = (s8)((var_v1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f1);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_006E60F0(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_0074E3A0[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_0074E350[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_006E6180(Job *arg0) {
    s32 *temp_a2;
    s32 *temp_a4;
    s32 *temp_a6;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_lo;
    s32 temp_v0;
    s32 var_a2;
    s32 var_a6;
    s32 var_v0;

    u32 *temp_v1;

    FIELD(D_0048BF38, s32, 0) = (s32)(func_001ADEF0(0) & 0xFFFF) % 1000;
    var_a2 = FIELD(D_0048BF38, s32, 0);
    do {
        temp_lo = var_a2 / 100;
        temp_hi = (s32)(var_a2 / 10) % 10;
        temp_hi_2 = var_a2 % 10;
        var_a6 = 0;
        if (temp_lo != temp_hi) {
            var_v0 = var_a2 + 1;
            if (temp_hi != temp_hi_2) {
                if ((temp_hi_2 == temp_lo) || ((temp_lo * (temp_hi_2 * temp_hi)) == 0)) {
                    goto block_5;
                }
            } else {
                goto block_6;
            }
        } else {
block_5:
            var_v0 = var_a2 + 1;
block_6:
            var_a6 = 1;
            var_a2 = var_v0 % 1000;
        }
    } while (var_a6 != 0);
    temp_v0 = temp_lo + 0x50;
    FIELD(D_0048BF38, s32, 0) = var_a2;
    temp_a1 = temp_hi + 0x50;
    temp_a0 = temp_hi_2 + 0x50;
    temp_a6 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_v0 >> 5) * 4));
    temp_a4 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_a1 >> 5) * 4));
    temp_a2 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4));
    *temp_a6 |= 1 << (temp_v0 & 0x1F);
    *temp_a4 |= 1 << (temp_a1 & 0x1F);
    *temp_a2 |= 1 << (temp_a0 & 0x1F);
    temp_v1 = &D_0048AD10[(u32)arg0->args[0] >> 5];
    *temp_v1 |= 1 << (arg0->args[0] & 0x1F);
    func_00588E30(arg0);
}


void F2_func_006E6310(Job *arg0) {
    u8 frame[0x80];
    Shot *temp_v0;
    s32 temp_s1;

    s32 var_s0;

    func_0018F7C0((f32 *)(frame + 0x40));
    temp_s1 = F2_D_0024A3C8[arg0->args[0]];
    var_s0 = 0;
    while (var_s0 < (s32)F2_D_0024A3D0[arg0->args[0]]) {
        temp_v0 = F2_func_005521C0(NULL, (u8 *) (frame + 0x40), (u8 *)(temp_s1 + (var_s0 * 0xC)), 4);
        if (temp_v0 != NULL) {
            temp_v0->unkC = (s16)arg0->args[1];
        }
        var_s0 += 1;
    }
    func_00588E30(arg0);
}


void F2_func_006E63C0(Job *arg0) {
    u8 frame[0x40];
    DrawObjFull *temp_s0;
    s32 *temp_a2_2;
    s32 *temp_v1_4;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;

    FIELD((frame + 0x30), s64, 0) = (s64) FIELD(F2_D_0074E448, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32) FIELD(F2_D_0074E448, f32, 8);
    temp_s0 = &D_00476DD0[arg0->player];
    if (func_00589C20() != 0) {
        arg0->step = 3;
    } else {
        var_v0 = 3;
        if (temp_s0->isNpc != 0) {
            var_v0 = 2;
            arg0->step = 2;
        }
        D_0048BF60.unkB9 = var_v0;
    }
    temp_v1 = arg0->args[0];
    if (D_0048AD90[(u32) temp_v1 >> 5] & (1 << (temp_v1 & 0x1F))) {
        arg0->step = 3;
    }
    temp_v1_2 = arg0->step;
    if (temp_v1_2 != 3) {
        if (temp_v1_2 != 2) {
            if (temp_v1_2 != 1) {
                if (temp_v1_2 != 0) {
                    goto block_16;
                }
                arg0->step = 1;
                func_00574ED0(arg0, 1);
                func_00574C10(arg0->args[2], 1);
                goto block_14;
            }
block_14:
            func_00574F30(arg0, 2, 3);
            func_00574C10(arg0->args[2], 1);
            return;
        }
        func_005403E0(arg0->args[0], 1);
        func_001B6FD0((f32 *)(frame + 0x30), 0x37);
        goto block_16;
    }
block_16:
    if (func_001AF4D0() == 1) {
        var_v0_2 = arg0->player;
    } else {
        var_v0_2 = 0;
    }
    temp_a2 = arg0->args[1];
    temp_a1 = var_v0_2 << 6;
    temp_a2_2 = (s32 *)((((u32) temp_a2 >> 5) * 4) + ((u8 *)(u8 *)&D_0048AC10 + temp_a1));
    *temp_a2_2 &= ~(1 << (temp_a2 & 0x1F));
    temp_v1_3 = arg0->args[1];
    temp_v1_4 = (s32 *)((((u32) temp_v1_3 >> 5) * 4) + ((u8 *)D_0048ACD0 + temp_a1));
    *temp_v1_4 &= ~(1 << (temp_v1_3 & 0x1F));
    func_00540CC0(temp_s0, 0U);
    func_00588E30(arg0);
}


void F2_func_006E65C0(Job *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 *temp_a0_3;
    u8 *temp_v0;

    u8 *temp_v0_2;

    if (func_00589C20() == 0) {
        if (arg0->step < 4) {
            if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
                goto block_4;
            }
            goto block_6;
        }
block_6:
        D_0048BF60.unkB9 = 3;
    } else {
block_4:
        arg0->step = 5;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_0058EB70(FIELD(arg0, u8, 0x68), 0xFFFF);
        func_00574ED0(arg0, 1);
        FIELD(arg0, s16, 0x18) = 0;
        FIELD(arg0, s16, 0x16) = 0;
        FIELD(arg0, s16, 0x14) = 0;
        FIELD(arg0, s16, 0x12) = 0;
        F2_func_006E6A20((u8 *)arg0);
        func_00574C10(arg0->args[3], 1);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 5))) == 2) {
            func_00574C00(arg0->args[4], 1);
            func_00574D30((char **)F2_D_00755928, 1, 1, 0x50, 0x198);
            return;
        }
        func_00574C10(arg0->args[3], 1);
        break;
    case 2:
        if ((D_003063F8.pressed & 3) || (D_003063E0.pressed & 0xC)) {
            func_001B6FD0(NULL, 0x49);
        }
        temp_v1 = FIELD(arg0, s16, 0x12);
        if (D_003063F8.pressed & 1) {
            temp_v0 = (u8 *)((temp_v1 * 2) + arg0);
            temp_v1_2 = FIELD(temp_v0, s16, 0x14);
            FIELD(temp_v0, s16, 0x14) = (temp_v1_2 >= 9) ? 0 : temp_v1_2 + 1;
        } else if (D_003063F8.pressed & 2) {
            temp_v0_2 = (u8 *)((temp_v1 * 2) + arg0);
            temp_v1_3 = FIELD(temp_v0_2, s16, 0x14);
            FIELD(temp_v0_2, s16, 0x14) = (temp_v1_3 <= 0) ? 9 : temp_v1_3 - 1;
        } else if (D_003063E0.pressed & 4) {
            FIELD(arg0, s16, 0x12) = (temp_v1 <= 0) ? 0 : temp_v1 - 1;
        } else if (D_003063E0.pressed & 8) {
            FIELD(arg0, s16, 0x12) = (temp_v1 >= 2) ? 2 : temp_v1 + 1;
        } else if (D_0048BF60.unkC0 & 0x20) {
            arg0->step = 3;
            func_001B6FD0(NULL, 0x48);
        } else if (D_0048BF60.unkC0 & 0x10) {
            arg0->step = 5;
        }
        F2_func_006E6A20((u8 *)arg0);
        func_00574C00(arg0->args[4], 1);
        func_00574D30((char **)F2_D_00755928, 1, 1, 0x50, 0x198);
        break;
    case 3:
        if ((FIELD(arg0, s16, 0x14) == ((s32)FIELD(D_0048BF38, s32, 0) / 100)) && (FIELD(arg0, s16, 0x16) == ((s32)((s32)FIELD(D_0048BF38, s32, 0) / 10) % 10)) && (FIELD(arg0, s16, 0x18) == ((s32)FIELD(D_0048BF38, s32, 0) % 10))) {
            func_005403E0(arg0->args[0], 1);
        } else {
            temp_a0_3 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4));
            *temp_a0_3 |= 1 << (arg0->args[1] & 0x1F);
        }
        arg0->step = 4;
        arg0->wait = 0x3C;
    case 4:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
        case 5:
            if (*D_003AEF55 == arg0->args[2]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006E6A20(u8 *arg0) {
    s32 var_a6;
    s32 temp_a2;
    s32 var_a2;
    u8 *temp_a1;
    u8 *temp_a4;

    var_a6 = 0;
    do {
        var_a2 = 0x37;
        if (var_a6 == FIELD(arg0, s16, 0x12)) {
            var_a2 = 0x31;
        }
        temp_a1 = (u8 *)(u8 *)arg0 + (var_a6 * 2);
        temp_a4 = (u8 *)(FIELD(F2_D_00755928, s32, 0) + (var_a6 * 6));
        var_a6 += 1;
        FIELD(temp_a4, s8, 8) = var_a2;
        temp_a2 = (((((F2_D_0024A3D4 << 8) & 0xFFFF) | F2_D_0024A3D5) & 0xFFFF) + FIELD(temp_a1, u8, 0x14)) & 0xFFFF;
        FIELD(temp_a4, s8, 0xA) = (s8) (temp_a2 >> 8);
        FIELD(temp_a4, s8, 0xB) = temp_a2;
    } while (var_a6 < 3);
}


void F2_func_006E6AA0(Job *arg0) {
    DrawObjFull *temp_s0;

    temp_s0 = &D_00476DD0[D_0048BF60.unk1D];
    if (func_00589C20() == 0) {
        if (temp_s0->unkBA0 & 0x1B0) {
            goto block_3;
        }
        D_0048BF60.unkB9 = 3;
        temp_s0->unk31[1] = 0xFF;
    } else {
block_3:
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        func_00540CC0(temp_s0, 5);
        temp_s0->unkAD4 = 2;
        func_0064E600(arg0->args[0], 1, 0x12C);
        arg0->unk3 = 2;
        break;
    case 1:
        switch (func_0064EC30(arg0->args[0])) {
        case 0:
            func_005405F0((u32)arg0->args[1], 1, 0);
        case 1:
            func_00540CC0(temp_s0, 0);
            func_00588E30(arg0);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        func_0064E600(arg0->args[0], 0, 0);
        func_00540CC0(temp_s0, 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E6C00(Job *arg0) {
    if (func_00589C20() != 0) {
        arg0->step = 2;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        arg0->wait = 0xF;
        arg0->unkE = 0;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) < 0) {
            arg0->wait = 0xF;
            if (arg0->unkE < 5) {
                *(&D_00470930[func_00551690((arg0->unkE + 1) & 0xFF) & 0xFF]) &= 0x7F;
                *(&D_00470930[func_00551690((arg0->unkE + 6) & 0xFF) & 0xFF]) &= 0x7F;
                arg0->unkE += 1;
                return;
            }
            arg0->step = 2;
        }
        break;
    case 2:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E6D20(Job *arg0) {
    DrawObjFull *temp_s0;

    u32 *temp_a0_3;

    temp_s0 = &D_00476DD0[D_0048BF60.unk1D];
    if (arg0->step == 0) {
        func_00584090(temp_s0, FIELD(arg0, u16, 0x70));
    }
    if (func_00589C20() == 0) {
        if (temp_s0->unkBA0 & 0x1B0) {
            goto block_5;
        }
        D_0048BF60.unkB9 = 3;
    } else {
block_5:
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        arg0->unk3 = 2;
        func_0064E600(arg0->args[0], 1, 0x12C);
        break;
    case 1:
        switch (func_0064EC30(arg0->args[0])) {
        case 0:
            func_005842A0(&D_00476DD0[arg0->player], FIELD(arg0, u16, 0x64));
            func_005403E0(arg0->args[2], 1);
            temp_a0_3 = &D_0048ACD0[(u32)arg0->args[3] >> 5];
            *temp_a0_3 |= 1 << (arg0->args[3] & 0x1F);
            arg0->unk5 = 1;
            if (!(*D_0048AD9C & 2)) {
                func_005403E0(0x61, 1);
            }
        default:
        case 1:
            arg0->step = 2;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (((s8)arg0->unk5 == 0) || (temp_s0->unkBA0 & 0x1B0)) {
            func_0064E600(arg0->args[0], 0, 0);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E6F10(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_006E6F20(Job *arg0) {
    u8 frame[0x50];

    s16 temp_a0;

    FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0074E458, s64, 0);
    FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0074E458, f32, 8);
    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(F2_D_0074E468, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(F2_D_0074E468, f32, 8);
    FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_0074E478, s64, 0);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_0074E478, f32, 8);
    if (FIELD(((arg0->args[2] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[1] << 6))), s16, 0) <= 0) {
        func_005403E0(arg0->args[0], 1);
        if (D_00306590.unk1C == 0x2D) {
            F2_func_005B2C80((f32 *)(frame + 0x20), 0, 3, 1);
        }
    } else if ((D_00306590.unk1C == 0x10) || (D_00306590.unk1C == 0x2D)) {
        if (arg0->step == 0) {
            arg0->step = 1;
            arg0->wait = FIELD(((arg0->args[2] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[1] << 6))), s16, 0);
        }
        temp_a0 = FIELD(((arg0->args[2] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[1] << 6))), s16, 0);
        if (temp_a0 < arg0->wait) {
            arg0->wait = temp_a0;
            switch (D_00306590.unk1C) {
            case 0x10:
                F2_func_005B27E0(0x62, NULL, (f32 *)(frame + 0x30), 0);
                break;
            case 0x2D:
                func_001B6FD0((f32 *)(frame + 0x40), 0x76);
                F2_func_005B2C80((f32 *)(frame + 0x20), 0, 3, 0);
                break;
            }
        }
    }
    if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
        func_00588E30(arg0);
    }
}


void F2_func_006E7130(Job *arg0) {
    s32 temp_v1;
    s32 var_s0;

    s32 var_v1;

    var_s0 = 1;
    var_v1 = 1 * 4;
    do {
        temp_v1 = FIELD(((u8 *)arg0 + var_v1), s32, 0x60);
        if (temp_v1 != 0xFF) {
            F2_func_005B14E0((s32)(F2_D_0074E490 + (temp_v1 * 0xC)), (s32)F2_D_0024A3D8[temp_v1], F2_D_0074E4C0[temp_v1]);
        }
        var_s0 += 1;
        var_v1 = var_s0 * 4;
    } while (var_s0 < 5);
    func_00588E30(arg0);
}


void F2_func_006E71D0(Job *arg0) {
    s32 *temp_v1_2;

    func_005842A0(&D_00476DD0[arg0->player], FIELD(arg0, u16, 0x68));
    temp_v1_2 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[0] >> 5) * 4));
    *temp_v1_2 |= 1 << (arg0->args[0] & 0x1F);
    func_00588E30(arg0);
}


void F2_func_006E7250(Job *arg0) {
    u8 frame[0x80];
    s32 temp_s1;

    s32 var_s0;

    temp_s1 = F2_D_0074E570[arg0->args[0]];
    func_0018F7C0((f32 *)(frame + 0x40));
    var_s0 = 0;
    while (var_s0 < (s32)F2_D_0024A3E0[arg0->args[0]]) {
        F2_func_005521C0(NULL, (u8 *) (frame + 0x40), (u8 *)(temp_s1 + (var_s0 * 0xC)), 5);
        var_s0 += 1;
    }
    func_00588E30(arg0);
}


void F2_func_006E72F0(Job *arg0) {
    DrawObjFull *temp_s0;

    s32 temp_v0;

    temp_s0 = &D_00476DD0[D_0048BF60.unk1D];
    if (func_00589C20() == 0) {
        if ((D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) || (temp_s0->unkBA0 & 0x1B0)) {
            goto block_4;
        }
        D_0048BF60.unkB9 = 3;
    } else {
block_4:
        arg0->step = 3;
    }
    switch (arg0->step) {
    default:
        if (arg0->step != 1) {
            if (arg0->step != 0) {
                return;
            }
            arg0->step = 1;
            func_00540CC0(temp_s0, 5);
            temp_s0->unkAD4 = 2;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[3], 1);
            arg0->unk3 = 4;
            return;
        }
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[3], 1);
        if (arg0->step == 2) {
            func_0064E600(arg0->args[2], 1, 0x12C);
        }
        break;
    case 2:
        temp_v0 = func_0064EC30(arg0->args[2]);
        if (temp_v0 != 2) {
            if (temp_v0 != 1) {
                if (temp_v0 != 0) {
                    return;
                }
                arg0->step = 3;
                func_005403E0(arg0->args[0], 1);
                return;
            }
            arg0->step = 3;
            func_00540120(FIELD(arg0, u16, 0x70), 0x3C, 4);
        }
        break;
    case 3:
        if (!(D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) || (temp_s0->unkBA0 & 0x1B0)) {
            func_0064E600(arg0->args[2], 0, 0);
        }
        func_00540CC0(temp_s0, 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006E7510(Job *arg0) {
    u8 frame[0x70];
    Shot *temp_v0;
    s32 var_s0;

    s32 var_v1;

    func_0018F7C0((f32 *)(frame + 0x30));
    var_s0 = 0;
    var_v1 = 0 * 2;
    do {
        temp_v0 = F2_func_005521C0(NULL, (u8 *) (frame + 0x30), F2_D_0074E580 + ((var_v1 + var_s0) * 4), 7);
        if (temp_v0 != NULL) {
            temp_v0->unkC = (s16)arg0->args[1];
        }
        var_s0 += 1;
        var_v1 = var_s0 * 2;
    } while (var_s0 < 2);
    func_00588E30(arg0);
}


void F2_func_006E75A0(Job *arg0) {
    EnemySet *temp_t8;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_v1;
    s32 temp_a0;
    s32 temp_a0_4;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_v1;
    s32 temp_a1;
    u32 *temp_a1_3;
    u32 temp_a0_2;
    u32 temp_a0_3;
    s32 temp_a3;

    temp_a1 = arg0->step;
    var_s0 = 0;
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            func_00588E30(arg0);
        } else {
            arg0->step = 1;
            arg0->wait = 3;
loop_19:
            if (var_s0 < 0x100) {
                temp_t8 = &D_0071A030[var_s0];
                if ((temp_t8->type == 0x29) && (((temp_a3 = temp_t8->flag, (temp_a3 == 4)) && (*D_0048BBC0 & 0x10)) || ((temp_a3 == 5) && (*D_0048BBC0 & 0x20)) || ((temp_a3 == 0xE) && (*D_0048BBC0 & 0x4000)) || ((temp_a3 == 0xF) && (*D_0048BBC0 & 0x8000)) || ((temp_a3 == 0xC) && (*D_0048BBC0 & 0x1000)) || ((temp_a3 == 0x13) && (*D_0048BBC0 & 0x80000)))) {
                    arg0->unkE = var_s0;
                } else {
                    var_s0 += 1;
                    goto loop_19;
                }
            }
            if (var_s0 == 0x100) {
                arg0->step = -1;
                temp_v1 = arg0->args[3];
                if ((1 << (temp_v1 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32) temp_v1 >> 5) * 4)), s32, 0)) {
                    var_s0 = arg0->args[1];
                } else {
                    var_s0 = arg0->args[0];
                }
                func_001B87F0(0, (s32) var_s0, 0);
            }
            goto block_25;
        }
    } else {
block_25:
        temp_v1_2 = arg0->wait;
        if (temp_v1_2 > 0) {
            arg0->wait = temp_v1_2 - 1;
            return;
        }
        arg0->wait = 0;
        temp_a1_2 = arg0->unkE * 0x60;
        if ((D_00306590.unk1C == FIELD((D_0071A052 + temp_a1_2), u8, 0)) && (FIELD((D_0071A05E + temp_a1_2), u8, 0) != 0)) {
            temp_a0 = arg0->args[4];
            temp_a0_2 = (u32) temp_a0 >> 5;
            temp_a2 = 1 << (temp_a0 & 0x1F);
            temp_a1_3 = &D_0048ACD0[temp_a0_2];
            temp_a0_3 = *temp_a1_3;
            if (!(temp_a0_3 & temp_a2)) {
                if (temp_a2 & FIELD(((u8 *)(u8 *)&D_0048AC10 + (temp_a0_2 * 4)), s32, 0)) {
                    *temp_a1_3 = temp_a0_3 | temp_a2;
                    func_001AD680(0, 0, 0x3C);
                    var_v1 = 0x46;
                } else {
                    var_s0 = arg0->args[2];
                    var_v1 = 0xA;
                }
                arg0->wait = var_v1;
            }
        }
        if (arg0->wait == 0) {
            temp_a0_4 = arg0->args[3];
            if ((1 << (temp_a0_4 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32) temp_a0_4 >> 5) * 4)), s32, 0)) {
                var_s0 = arg0->args[1];
            } else {
                var_s0 = arg0->args[0];
            }
            arg0->wait = 0xA;
        }
        if ((var_s0 != 0) && (var_s0 != arg0->timer)) {
            arg0->timer = var_s0;
            func_001B87F0(0, (s32) var_s0, 0);
        }
    }
}


void F2_func_006E78B0(u8 *arg0) {
    DrawObjFull *temp_a1;
    Zone *temp_s2;
    Zone *var_s2;
    s16 temp_v1_2;
    s16 var_v1;
    s32 var_s1;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a1_2;

    u8 *temp_v1;

    if (FIELD(arg0, s8, 4) == 0) {
        if (D_0023BD88 != 0x80) {
            var_s2 = D_0023BD90;
loop_7:
            if (var_s2 != NULL) {
                if ((var_s2->kind != 0xC) || (var_s2->u.def != NULL) || (var_s2->unk44 != FIELD(arg0, s32, 0x60))) {
                    var_s2 = var_s2->next;
                    goto loop_7;
                }
            }
            FIELD(arg0, Zone *, 0x6C) = var_s2;
        }
        if (D_0023BD88 != 0x80) {
            if (var_s2 == NULL) {
                return;
            }
            FIELD(arg0, s8, 4) = 1;
            goto block_14;
        }
    } else {
block_14:
        temp_s2 = FIELD(arg0, Zone *, 0x6C);
        var_s1 = 0;
loop_24:
        if (var_s1 < 4) {
            temp_a0 = FIELD(arg0, u32, 0x64);
            if (!((1 << (temp_a0 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4)), s32, 0))) {
                temp_v1 = (u8 *)(u8 *)arg0 + (var_s1 * 2);
                temp_v1_2 = FIELD(temp_v1, s16, 0xC);
                if (temp_v1_2 <= 0) {
                    temp_a1 = &D_00476DD0[var_s1];
                    if ((temp_a1->act[0] == 1) && (temp_a1->act[1] == 0x2C) && (func_005AC010(temp_s2, temp_a1->unk38) == 1)) {
                        temp_a1_2 = FIELD(arg0, u32, 0x64);
                        var_v1 = 0x5A;
                        *((u8 *)(u8 *)&D_0048AC10 + ((temp_a1_2 >> 5) * 4)) |= 1 << (temp_a1_2 & 0x1F);
                        goto block_22;
                    }
                } else {
                    var_v1 = temp_v1_2 - 1;
block_22:
                    FIELD(temp_v1, s16, 0xC) = var_v1;
                }
                var_s1 += 1;
                goto loop_24;
            }
        }
        temp_a0_2 = FIELD(arg0, u32, 0x64);
        if ((1 << (temp_a0_2 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0_2 >> 5) * 4)), s32, 0)) {
            func_005403A0(FIELD(arg0, u32, 0x68));
        }
    }
}


void F2_func_006E7AA0(Job *arg0) {
    DrawObjFull *temp_a1_2;
    s32 *temp_t4;
    s32 temp_t5;
    s32 var_a1;
    s32 var_v1;
    u16 temp_a1_3;

    u32 temp_a1;

    var_v1 = 1;
    var_a1 = 1 * 4;
    do {
        temp_a1 = FIELD(((u8 *)arg0 + var_a1), u32, 0x60);
        temp_t5 = 1 << (temp_a1 & 0x1F);
        temp_t4 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_a1 >> 5) * 4));
        if (!(temp_t5 & *temp_t4)) {
            temp_a1_2 = &D_00476DD0[var_v1];
            if ((temp_a1_2->unk38[1] < 30.0f) && ((temp_a1_3 = temp_a1_2->unk1E2, (temp_a1_3 == 0x1E)) || (temp_a1_3 == 0x20) || (temp_a1_3 == 0x27))) {
                *temp_t4 |= temp_t5;
            }
        }
        var_v1 += 1;
        var_a1 = var_v1 * 4;
    } while (var_v1 < 3);
    if ((1 << (arg0->args[1] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4)), s32, 0)) {
        if ((1 << (arg0->args[2] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[2] >> 5) * 4)), s32, 0)) {
            func_00588E30(arg0);
        }
    }
}


void F2_func_006E7BD0(Job *arg0) {
    DrawObjFull *temp_s1;

    if (arg0->step == 0) {
        temp_s1 = &D_00476DD0[arg0->player];
        func_00551950(FIELD(arg0, u8, 0x60));
        temp_s1->unkAC8 = (s32)temp_s1->unk92;
        temp_s1->unkABC[0] = temp_s1->unk38[0];
        temp_s1->unkABC[1] = temp_s1->unk38[1];
        temp_s1->unkABC[2] = temp_s1->unk38[2];
        temp_s1->unkACC = 100.0f;
        temp_s1->unkAEA = 0;
        func_00540CC0(temp_s1, 0x1D);
        arg0->step = 1;
        arg0->wait = 0x96;
    }
    arg0->wait--;
    if (((s16)(arg0->wait)) < 0) {
        func_00588E30(arg0);
    }
}


void F2_func_006E84A0(u8 *arg1, s32 a1) {
    EnemySet *temp_a0;
    Thing *var_a4;
    s16 *temp_a3;

    u32 temp_v1;

    if (FIELD(a1, u8, 2) != D_0048BF60.unk1D) {
        temp_v1 = FIELD(a1, u8, 0) & 0xFF;
        temp_a3 = (s16 *)(a1 + 4);
        var_a4 = NULL;
        temp_a0 = &D_0071A030[FIELD(a1, u8, 3)];
        switch (temp_v1) {
        case 0:
            var_a4 = F2_func_006E8B00(temp_a0, (u8 *)temp_a3);
            break;
        case 1:
            var_a4 = F2_func_006E8E90(temp_a0, (u8 *)temp_a3);
            break;
        case 2:
            var_a4 = F2_func_006E92D0(temp_a0, (u8 *)temp_a3);
            break;
        case 3:
            var_a4 = F2_func_006E97A0(temp_a0, temp_a3);
            break;
        case 4:
            var_a4 = (Thing *)(F2_func_006E9AA0(&temp_a0->index, (s32)temp_a3));
            break;
        case 6:
            var_a4 = F2_func_006E9CB0(temp_a0, temp_a3);
            break;
        case 7:
            var_a4 = F2_func_006EA0A0(temp_a0, temp_a3);
            break;
        case 8:
            var_a4 = F2_func_006EA2E0(temp_a0, temp_a3);
            break;
        case 9:
            var_a4 = (Thing *)F2_func_006EA380(temp_a0, temp_a3);
            break;
        case 0xA:
            var_a4 = F2_func_006EA510(temp_a0, temp_a3);
            break;
        case 0xE:
            var_a4 = F2_func_006EA790(temp_a0, temp_a3);
            break;
        case 0x11:
            var_a4 = F2_func_006EAA80(temp_a0, temp_a3);
            break;
        case 0x12:
            var_a4 = F2_func_006EAC90(temp_a0, temp_a3);
            break;
        case 0x13:
            var_a4 = F2_func_006EAE40(temp_a0, temp_a3);
            break;
        case 0x14:
            var_a4 = (Thing *)F2_func_006EAFE0(temp_a0, temp_a3);
            break;
        case 0x18:
            var_a4 = F2_func_006EB120(temp_a0, temp_a3);
            break;
        case 0x19:
            var_a4 = F2_func_006EB2C0(temp_a0, (s32)temp_a3);
            break;
        case 0x1C:
            var_a4 = F2_func_006EB400(temp_a0, temp_a3);
            break;
        case 0x1D:
            var_a4 = F2_func_006EB560(temp_a0, temp_a3);
            break;
        case 0x1E:
            var_a4 = (Thing *)(F2_func_006EB6B0(temp_a0, (u8 *) temp_a3));
            break;
        case 0x1F:
            var_a4 = F2_func_006EB870(temp_a0, temp_a3);
            break;
        case 0x20:
            var_a4 = F2_func_006EBB20(temp_a0, temp_a3);
            break;
        case 0x21:
            var_a4 = F2_func_006EBD20(temp_a0, temp_a3);
            break;
        case 0x22:
            var_a4 = F2_func_006EBE40(temp_a0, temp_a3);
            break;
        case 0x23:
            var_a4 = F2_func_006EBF20(temp_a0, temp_a3);
            break;
        case 0x28:
            var_a4 = F2_func_006EC070(temp_a0, temp_a3);
            break;
        case 0x29:
            var_a4 = F2_func_006EC2A0(temp_a0, temp_a3);
            break;
        case 0x2A:
            var_a4 = F2_func_006EC4F0(temp_a0, temp_a3);
            break;
        case 0x2B:
            var_a4 = F2_func_006EC930(temp_a0, temp_a3);
            break;
        case 0x2C:
            var_a4 = F2_func_006ECBE0(temp_a0, temp_a3);
            break;
        case 0x2D:
            var_a4 = F2_func_006ECF10(temp_a0, temp_a3);
            break;
        case 0x2E:
            var_a4 = F2_func_006ED1C0(temp_a0, temp_a3);
            break;
        case 0x2F:
            var_a4 = F2_func_006ED460(temp_a0, temp_a3);
            break;
        case 0x32:
            var_a4 = F2_func_006ED5A0(temp_a0, temp_a3);
            break;
        case 0x33:
            var_a4 = F2_func_006ED5F0(temp_a0, temp_a3);
            break;
        case 0x34:
            var_a4 = (Thing *)F2_func_006ED730(temp_a0, temp_a3);
            break;
        case 0x35:
            var_a4 = (Thing *)(F2_func_006ED7B0(temp_a0, (u8 *) temp_a3));
            break;
        case 0x36:
            var_a4 = F2_func_006ED810(temp_a0);
            break;
        case 0x37:
            var_a4 = F2_func_006ED8D0(temp_a0, temp_a3);
            break;
        case 0x38:
            var_a4 = F2_func_006ED960(temp_a0, temp_a3);
            break;
        case 0x39:
            var_a4 = (Thing *)(F2_func_006ED9E0(temp_a0, (u8 *) temp_a3));
            break;
        case 0x3A:
            var_a4 = F2_func_006ED9F0(temp_a0, temp_a3);
            break;
        case 0x3B:
            var_a4 = F2_func_006EDC10(temp_a0, temp_a3);
            break;
        case 0x3C:
            var_a4 = F2_func_006EDF40(temp_a0, temp_a3);
            break;
        case 0x3D:
            var_a4 = F2_func_006EE0E0(temp_a0, temp_a3);
            break;
        case 0x3E:
            var_a4 = F2_func_006EE350(temp_a0, temp_a3);
            break;
        case 0x3F:
            var_a4 = F2_func_006EE520(temp_a0, temp_a3);
            break;
        case 0x40:
            var_a4 = F2_func_006EE700(temp_a0, temp_a3);
            break;
        case 0x41:
            var_a4 = F2_func_006EE980(temp_a0, temp_a3);
            break;
        case 0x42:
            var_a4 = F2_func_006EEAE0(temp_a0, (u8 *) temp_a3);
            break;
        case 0x43:
            var_a4 = F2_func_006EEC40(temp_a0, temp_a3);
            break;
        case 0x44:
            var_a4 = F2_func_006EEEC0(temp_a0, temp_a3);
            break;
        case 0x45:
            var_a4 = F2_func_006EF0F0(temp_a0, temp_a3);
            break;
        case 0x46:
            var_a4 = F2_func_006EF240(temp_a0, temp_a3);
            break;
        case 0x47:
            var_a4 = F2_func_006EF3F0(temp_a0, temp_a3);
            break;
        case 0x48:
            var_a4 = F2_func_006EF560(temp_a0, temp_a3);
            break;
        case 0x49:
            var_a4 = (Thing *)(F2_func_006EF5D0(&temp_a0->index, (u8 *) temp_a3));
            break;
        case 0x4A:
            var_a4 = F2_func_006EF6B0(temp_a0, temp_a3);
            break;
        case 0x4C:
            var_a4 = (Thing *)(F2_func_006EF770(temp_a0, (u8 *) temp_a3));
            break;
        case 0x4D:
            var_a4 = (Thing *)(F2_func_006EF7E0(temp_a0, (u8 *) temp_a3));
            break;
        case 0x4E:
            var_a4 = (Thing *)(F2_func_006EF880(temp_a0, (u8 *) temp_a3));
            break;
        case 0x4F:
            var_a4 = (Thing *)(F2_func_006EF900(temp_a0, (u8 *) temp_a3));
            break;
        case 0x57:
            var_a4 = F2_func_006EFA50(temp_a0, temp_a3);
            break;
        case 0x58:
            var_a4 = F2_func_006EFB80(temp_a0, temp_a3);
            break;
        case 0x59:
            var_a4 = F2_func_006EFC20(temp_a0, temp_a3);
            break;
        case 0x5A:
            var_a4 = (Thing *)(F2_func_006EFD90(temp_a0, (u8 *) temp_a3));
            break;
        }
        if (var_a4 != NULL) {
            var_a4->prevPos[0] = var_a4->pos[0];
            var_a4->prevPos[1] = var_a4->pos[1];
            var_a4->prevPos[2] = var_a4->pos[2];
        }
    }
}


void F2_func_006E8950(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    arg1->pos[0] = (s32)FIELD(arg0, f32, 0x38);
    arg1->pos[1] = (s32)FIELD(arg0, f32, 0x3C);
    arg1->pos[2] = (s32)FIELD(arg0, f32, 0x40);
    arg1->rot[1] = (s32)FIELD(arg0, s16, 0x92);
    arg1->unk20 = FIELD(arg0, u8, 0xBBB);
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    F2_D_00760627 = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    F2_func_006F0310((s32)arg0, F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), D_0071A00E, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 1, 4);
    F2_D_00760626 = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        F2_D_00760626 |= 0x80;
    }
    arg1->unk7 = F2_D_00760626;
    func_00605BA0(arg1);
}


void F2_func_006E8D00(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    arg1->pos[0] = (s32)FIELD(arg0, f32, 0x38);
    arg1->pos[1] = (s32)FIELD(arg0, f32, 0x3C);
    arg1->pos[2] = (s32)FIELD(arg0, f32, 0x40);
    arg1->rot[1] = (s32)FIELD(arg0, s16, 0x92);
    arg1->unk20 = FIELD(arg0, u8, 0xBBB);
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    F2_D_0076061D = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), D_0071A00E, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4);
    F2_D_0076061C = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        F2_D_0076061C |= 0x80;
    }
    arg1->unk7 = F2_D_0076061C;
    func_00605BA0(arg1);
}


void F2_func_006E90D0(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s16 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a2_2;

    u8 *temp_v0;

    var_a2 = 0;
    arg1->pos[0] = (s32)FIELD(arg0, f32, 0x38);
    arg1->pos[1] = (s32)FIELD(arg0, f32, 0x3C);
    arg1->pos[2] = (s32)FIELD(arg0, f32, 0x40);
    arg1->rot[1] = (s32)FIELD(arg0, s16, 0x92);
    arg1->hp = FIELD(arg0, s16, 0x540);
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760610 = FIELD(arg0, u8, 0x149);
    F2_D_00760611 = FIELD(arg0, u8, 0x14B);
    F2_D_0076061D = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    temp_v0 = func_0060E700((s32)FIELD(arg0, u8, 0xB37), func_0060E700((s32)FIELD(arg0, u8, 0x141), func_0060E700((s32)FIELD(arg0, u8, 0x140), func_0060E700((s32)FIELD(arg0, u8, 0x14A), func_0060E700((s32)FIELD(arg0, u8, 0x148), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), F2_D_00760612, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 3, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 3, (s8 *)(frame + 0x3F));
    temp_a0 = FIELD(arg0, s16, 0xC4C);
    func_0060E700((FIELD(arg0, s32, 0xCB0) & 0x4000) != 0, func_0060E700(((temp_a0 >= 0x400) ? 0x3FF : temp_a0 & 0xFFFF) & 0xFFFF, temp_v0, FIELD(frame, s8, 0x3F), 0xA, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 1, (s8 *)(frame + 0x3F));
    func_00605BA0(arg1);
}


Thing *F2_func_006E92D0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xF0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1;

    s32 var_a1_2;

    FIELD(frame, s8, 0xEF) = 0;
    func_0060E830((s32 *)(frame + 0xB8), func_0060E830((s32 *)(frame + 0xB4), func_0060E830((s32 *)(frame + 0xB0), func_0060E830((s32 *)(frame + 0xAC), func_0060E830((s32 *)(frame + 0xA8), func_0060E830((s32 *)(frame + 0xA4), func_0060E830((s32 *)(frame + 0xA0), func_0060E9D0((s32 *)(frame + 0xE0), (u8 *)(u8 *)arg1 + 0xE, 0, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 3, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 3, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 0xA, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 1, (s8 *)(frame + 0xEF));
    if (FIELD(frame, s32, 0xA0) & 0x10) {
        FIELD(frame, s32, 0xA0) |= ~0xF;
    }
    temp_v1 = FIELD(frame, s32, 0xA4);
    if (temp_v1 & 0x10) {
        FIELD(frame, s32, 0xA4) = temp_v1 | ~0xF;
    }
    arg0->pos[0] = FIELD(frame, s32, 0xE0);
    arg0->pos[1] = FIELD(frame, s32, 0xE4);
    arg0->pos[2] = FIELD(frame, s32, 0xE8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk45 = FIELD(arg1, u8, 0x19);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0xE0);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0xE4);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0xE8);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0xD);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0xC);
    do {
        temp_v1_2 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1_2] = FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), u8, 0);
    } while (var_a1 < 4);
    var_a1_2 = 0;
    do {
        temp_v1_3 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_3), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_3), s16, 4);
    } while (var_a1_2 < 2);
    temp_v0->pad143[5] = (u8)FIELD(frame, s32, 0xA0);
    temp_v0->pad143[7] = (u8)FIELD(frame, s32, 0xA4);
    temp_v0->pad140[0] = (u8)FIELD(frame, s32, 0xA8);
    temp_v0->pad140[1] = (u8)FIELD(frame, s32, 0xAC);
    temp_v0->unkB1F = (u8)FIELD(frame, s32, 0xB0);
    temp_v0->unkC2E = (s16)FIELD(frame, s32, 0xB4);
    temp_v0->unk11C = func_00605D80(temp_v0);
    temp_v0->parts[0x21] |= 1;
    func_00605A10(temp_v0);
    return temp_v0;
}

#endif

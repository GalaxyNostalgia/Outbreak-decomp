#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "npc.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
void func_00551590(u8 how, u8 id, void *o);

Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
Zone *func_00551950(u8 n);
extern f32 D_00239CF0;
extern f32 D_006F4DC4[];
extern f32 D_006F4DC8[];
extern f32 F2_D_002492A4;
extern f32 F2_D_002492C4;
extern f32 F2_D_0024B2B4;
extern f32 F2_D_0024B2B8;
extern f32 F2_D_0024B2BC;
extern f32 F2_D_0024B2DC;
extern f32 F2_D_0024B2E0;
extern f32 F2_D_0024B2E4;
extern f32 F2_D_007501C0[];
extern f32 F2_D_0076AEC0;
extern f32 F2_D_0076AEDC;
extern f32 F2_D_0076AEE0;
extern f32 F2_D_0076AEEC;
extern f32 F2_D_0076AEF0;
extern s16 F2_D_0024A598[];
extern s16 F2_D_0024A5A0[];
extern s16 F2_D_0024A5D0[];
extern s16 F2_D_0024A5D8[];
extern s16 F2_D_0024B2F8;
extern s16 F2_D_0071A0A4[];
extern s16 F2_D_0071A0B6;
extern s16 F2_D_0071A0BC;
extern s16 F2_D_0071A0C2;
extern s16 F2_D_0071A0D4;
extern s16 F2_D_0071A110;
extern s16 F2_D_0071A128;
extern s16 F2_D_0071A140;
extern s16 F2_D_0071A146;
extern s16 F2_D_0074FFE0[];
extern s16 F2_D_0074FFF0[];
extern s16 F2_D_007501D0[];
extern s16 F2_D_007501E0[];
extern s32 F2_D_0024A56C;
extern s32 F2_D_0024A570[];
extern s32 F2_D_0024A578[];
extern s32 F2_D_0024A580[];
extern s32 F2_D_0024A5A8[];
extern s32 F2_D_0024A5B0[];
extern s32 F2_D_0024A5B8[];
extern s32 F2_D_0024B2C0;
extern s32 F2_D_0024B2C4;
extern s32 F2_D_0024B2E8;
extern s32 F2_D_0024B2EC;
extern s32 F2_D_0048FE74;
extern s32 F2_D_0048FE7C;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_00490038;
extern s32 F2_D_00491278;
extern s32 F2_D_00719FB0[];
extern s32 F2_D_0071A060[];
extern s32 F2_D_007350E4;
extern s32 F2_D_0074FD30[];
extern s32 F2_D_0074FDA0[];
extern s32 F2_D_0074FDB0[];
extern s32 F2_D_0074FEB0[];
extern s32 F2_D_0074FF30[];
extern s32 F2_D_0074FF60[];
extern s32 F2_D_0074FF70[];
extern s32 F2_D_0074FF80[];
extern s32 F2_D_0074FF90[];
extern s32 F2_D_0074FFB0[];
extern s32 F2_D_0074FFD0[];
extern s32 F2_D_00750110[];
extern s32 F2_D_00750140[];
extern s32 F2_D_00750150[];
extern s32 F2_D_00750160[];
extern s32 F2_D_00750170[];
extern s32 F2_D_00750190[];
extern s32 F2_D_007501B0[];
extern s8 F2_D_0024B2CC;
extern s8 F2_D_0024B2F4;
extern u16 F2_D_007502C0[];
extern u32 D_0048ADD0[];
extern u8 D_0048BF38[];
extern u8 D_0071A04C[];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A075[];
extern u8 F2_D_0024A568[];
extern u8 F2_D_0024A588[];
extern u8 F2_D_0024A590[];
extern u8 F2_D_0024A5C0[];
extern u8 F2_D_0024A5C8[];
extern u8 F2_D_0024B2A8;
extern u8 F2_D_0024B2AC;
extern u8 F2_D_0024B2B0;
extern u8 F2_D_0024B2C8;
extern u8 F2_D_0024B2D0[];
extern u8 F2_D_0024B2D4;
extern u8 F2_D_0024B2D8;
extern u8 F2_D_0024B2F0;
extern u8 F2_D_00491192;
extern u8 F2_D_0071A0A0[];
extern u8 F2_D_0074FD40[];
extern u8 F2_D_0074FD50[];
extern u8 F2_D_0074FD60[];
extern u8 F2_D_0074FD70[];
extern u8 F2_D_0074FEC0[];
extern u8 F2_D_0074FEE0[];
extern u8 F2_D_0074FEEC[];
extern u8 F2_D_0074FF10[];
extern u8 F2_D_00750000[];
extern u8 F2_D_00750010[];
extern u8 F2_D_00750050[];
extern u8 F2_D_00750053[];
extern u8 F2_D_00750090[];
extern u8 F2_D_00750093[];
extern u8 F2_D_007501F0[];
extern u8 F2_D_00750200[];
extern u8 F2_D_00750240[];
extern u8 F2_D_00750243[];
extern u8 F2_D_0076AE40[];
extern u8 F2_D_0076AEB8[];
extern u8 F2_D_0076AEC8[];
extern u8 F2_D_0076AED8[];
extern u8 F2_D_0076AEE8[];
f32 F2_func_00701FE0(u8 *arg0);
s16 func_006031E0(u8 n);
s32 F2_func_006FA680(u8 *arg0, u8 *arg1);
s32 F2_func_006FEF60(Thing *arg0, s32 arg1, f32 fparg0);
s32 F2_func_006FF560(u8 *arg0);
s32 F2_func_006FFC20(u8 *arg0);
s32 F2_func_007017F0(Thing *arg0);
s32 F2_func_00701F00(Thing *arg0);
s32 F2_func_00702300(u8 *arg0);
s32 F2_func_00702570(u8 *arg0);
s32 F2_func_00702650(s32 a0);
s32 F2_func_00702680(Thing *arg0, f32 fparg0);
s32 F2_func_00702940(Thing *arg0);
s32 F2_func_00704D90(Thing *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00705410(u8 *arg0);
s32 F2_func_00705AA0(u8 *arg0);
s32 F2_func_007079F0(Thing *arg0);
s32 F2_func_00707E90(u8 *arg0, s32 arg1);
s32 F2_func_00708350(Thing *arg0);
s32 F2_func_00708890(Thing *arg0);
s32 F2_func_00708950(Thing *arg0);
s32 F2_func_00708A10(void *arg0);
s32 F2_func_00708AF0(s32 a0);
s32 F2_func_00708B20(Thing *arg0, f32 fparg0);
s32 F2_func_00708FE0(Thing *arg0);
s32 func_00111D78(s64 arg0, s64 arg1);
s32 func_001AF4D0(void);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
s32 func_00589C20(void);
s32 func_005F4080(Npc *n);
s32 func_008264C0(s32 a, s32 b);
s64 F2_func_00613F90(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s64 arg4, s64 arg5);
s64 F2_func_007025B0(u8 *arg0, u8 *arg1);
s64 F2_func_00708A50(void *arg0, void *arg1);
s8 *func_006A1ED0(EnemySet *e);
s8 F2_func_007024A0(Thing *arg0);
s8 func_00574F30(Job *j, s8 yes, s8 no);
s8 func_005CD370(f32 *out, s8 a, s8 b);
u32 func_001918C0(f32 rad);
u8 F2_func_006FFCC0(u8 *arg0);
u8 F2_func_00705B40(u8 *arg0);
u8 func_00551690(u8 model);
u8 func_005797A0(Thing *t, s8 i);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_001115F8(f32 x);
void *memset(void *p, s32 c, u32 n);
void F2_func_005AAE20(u8 *arg0);
void F2_func_005B1210(f32 *arg0, s64 arg1, s32 arg2, f32 fparg0);
void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3);
void F2_func_006FA6E0(u8 *arg0, s64 arg1, s8 arg2, s32 arg3);
void F2_func_006FA8A0(u8 *arg0);
void F2_func_006FC580(u8 *arg0, s32 arg1);
void F2_func_006FC910(Job *arg0);
void F2_func_006FCB30(Job *arg0);
void F2_func_006FCCF0(u8 *arg0);
void F2_func_006FCEC0(Job *arg0);
void F2_func_006FCFF0(Job *arg0);
void F2_func_006FD0D0(Job *arg0);
void F2_func_006FD260(Job *arg0);
void F2_func_006FD2F0(u8 *arg0);
void F2_func_006FD380(Job *arg0);
void F2_func_006FD400(u8 *arg0);
void F2_func_006FD540(Job *arg0);
void F2_func_006FD630(Job *arg0);
void F2_func_006FD720(u8 *arg0);
void F2_func_006FD9D0(u8 *arg0);
void F2_func_006FDD90(u8 *arg0);
void F2_func_006FDDF0(u8 *arg0);
void F2_func_006FDE40(Thing *arg0);
void F2_func_006FE170(u8 *arg0);
void F2_func_006FE190(Thing *arg0);
void F2_func_006FE5E0(u8 *arg0);
void F2_func_006FE600(Thing *arg0);
void F2_func_006FE7E0(Thing *arg0);
void F2_func_006FE870(u8 *arg0);
void F2_func_006FE890(u8 *arg0);
void F2_func_006FE8B0(Thing *arg0);
void F2_func_006FEC20(Thing *arg0);
void F2_func_006FEDF0(Thing *arg0);
void F2_func_006FF070(Thing *arg0);
void F2_func_006FF110(Thing *arg0);
void F2_func_006FF230(u8 *arg0);
void F2_func_006FF250(Thing *arg0);
void F2_func_006FF600(u8 *arg0, u8 *arg1, s64 arg2);
void F2_func_006FF6E0(Thing *arg0);
void F2_func_006FF7F0(Thing *arg0);
void F2_func_006FFD50(Thing *arg0);
void F2_func_007000E0(Thing *arg0);
void F2_func_00700190(u8 *arg0);
void F2_func_007001B0(Thing *arg0);
void F2_func_007002D0(Thing *arg0);
void F2_func_00700430(Thing *arg0);
void F2_func_00700B80(Thing *arg0);
void F2_func_00700D00(Thing *arg0);
void F2_func_00701450(Thing *arg0);
void F2_func_00701590(Thing *arg0, s64 arg1, u8 arg2);
void F2_func_00701600(u8 *arg0, u8 *arg1);
void F2_func_00701870(Thing *arg0);
void F2_func_00701A70(u8 *arg0);
void F2_func_00701AC0(Thing *arg0);
void F2_func_00701BC0(u8 *arg0);
void F2_func_00701BF0(Thing *arg0);
void F2_func_00701F10(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_007020D0(u8 *arg0);
void F2_func_00702220(u8 *arg0);
void F2_func_007027C0(Thing *arg0);
void F2_func_00702B90(Thing *arg0);
void F2_func_00702C10(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_007031F0(Thing *arg0, s32 arg1);
void F2_func_00703840(u8 *arg0);
void F2_func_00703AB0(Thing *arg0);
void F2_func_00703ED0(u8 *arg0);
void F2_func_00703EF0(Thing *arg0);
void F2_func_007043D0(u8 *arg0);
void F2_func_007043F0(Thing *arg0);
void F2_func_00704610(Thing *arg0);
void F2_func_007046A0(u8 *arg0);
void F2_func_007046C0(u8 *arg0);
void F2_func_007046E0(Thing *arg0);
void F2_func_00704A70(Thing *arg0);
void F2_func_00704C20(Thing *arg0);
void F2_func_00704EA0(Thing *arg0);
void F2_func_00704F40(Thing *arg0);
void F2_func_00705060(u8 *arg0);
void F2_func_00705080(Thing *arg0);
void F2_func_00705370(Thing *arg0);
void F2_func_00705530(u8 *arg0, u8 *arg1, s64 arg2);
void F2_func_00705610(Thing *arg0);
void F2_func_007056D0(Thing *arg0);
void F2_func_00705BD0(Thing *arg0);
void F2_func_00705F50(Thing *arg0);
void F2_func_00706010(Thing *arg0);
void F2_func_00706140(s32 arg0);
void F2_func_007062D0(Thing *arg0);
void F2_func_00706A10(Thing *arg0);
void F2_func_00706EC0(Thing *arg0);
void F2_func_00707600(Thing *arg0);
void F2_func_00707740(Thing *arg0, s64 arg1, u8 arg2);
void F2_func_00707800(u8 *arg0, u8 *arg1);
void F2_func_00707A70(Thing *arg0);
void F2_func_00707EC0(u8 *arg0);
void F2_func_00707F10(Thing *arg0);
void F2_func_00708010(u8 *arg0);
void F2_func_00708040(Thing *arg0);
void F2_func_00708360(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00708430(Thing *arg0);
void F2_func_00708550(Thing *arg0);
void F2_func_007086A0(u8 *arg0);
void F2_func_00708780(void *arg0);
void F2_func_00708F90(void *arg0);
void F2_func_00709220(Thing *arg0);
void F2_func_007092A0(Thing *arg0, s32 arg1);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001B6FD0(f32 *pos, s32 id);
void func_005400E0(s32 id, s32 timer);
void func_00540260(Thing *t, u8 a);
void func_00574C10(s32 id, s32 timer);
void func_00574ED0(Job *j, s8 first);
void func_00576820(Thing *t, u8 id, u8 a, s16 b);
void func_00588E30(Job *j);
void func_0058DD50(Npc *n);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);
void func_005910F0(void *a);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005AF710(Thing *t);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_005F40C0(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00639CE0(DrawObjFull *o);
void func_00652B50(Npc *o, u8 kind);
void func_00683590(void *o, u8 n);
void func_00690620(Npc *n);
void func_00692080(Npc *n);
void func_00692170(Npc *n);
void func_006921F0(Npc *n);
void func_00692210(Npc *n);
void func_00692220(Npc *n);
void func_00692230(Npc *n);
void func_00692240(Npc *n);
void func_00692250(void);
void func_00692260(Npc *n);
void func_006922E0(Npc *n);
void func_006923B0(Npc *n);
void func_00692480(Npc *n);
void func_00692560(Npc *n);
void func_00692820(Npc *n);
void func_006A1FE0(EnemySet *e, s8 *route);
void func_006AE930(void);
void func_00826420(s32 a, s32 b, s32 c);

void F2_func_006FC580(u8 *arg0, s32 arg1) {
    s32 *temp_a6_3;
    s32 *temp_v1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a4;
    s32 temp_a5;
    s32 temp_a6;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a4;
    s32 var_a6;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v1;
    s8 temp_v0_2;
    s8 temp_v1_3;
    u32 *temp_a3;
    u32 temp_a6_2;
    u8 *temp_a2_2;
    u8 *temp_a5_2;
    u8 *temp_s3;
    u8 *temp_v0_3;
    u8 *temp_v0_4;

    u8 *var_s4;

    var_s1 = arg1;
    temp_s0 = F2_D_0074FD30[D_0048BF60.unkBA];
    temp_s0_2 = FIELD((temp_s0 + ((func_001ADEF0(0) & 0xFFFF & 3) * 4)), s32, 0);
    var_a0 = 0;
loop_2:
    temp_v0 = var_a0 & 0xFFFF;
    if (FIELD((temp_s0_2 + (temp_v0 * 0xC)), s16, 0) >= 0) {
        var_a0 = (var_a0 + 1) & 0xFFFF;
        goto loop_2;
    }
    temp_a0 = FIELD(arg0, s32, 0x60);
    temp_a1 = FIELD(arg0, s32, 0x64);
    var_a6 = 0;
loop_5:
    temp_a2 = var_a6 & 0xFFFF;
    if (temp_a2 < temp_v0) {
        temp_a4 = temp_a0 + temp_a2;
        var_a6 = (var_a6 + 1) & 0xFFFF;
        temp_a2_2 = (u8 *)(u8 *)&D_0048AC10 + ((temp_a4 >> 5) * 4);
        FIELD(temp_a2_2, s32, 0x1C0) = (s32)(FIELD(temp_a2_2, s32, 0x1C0) & ~(1 << (temp_a4 & 0x1F)));
        goto loop_5;
    }
    var_a4 = 0;
    do {
        temp_a5 = temp_a1 + (var_a4 & 0xFFFF);
        var_a4 = (var_a4 + 1) & 0xFFFF;
        temp_a5_2 = (u8 *)(u8 *)&D_0048AC10 + ((temp_a5 >> 5) * 4);
        temp_a6 = ~(1 << (temp_a5 & 0x1F));
        FIELD(temp_a5_2, s32, 0) = (s32)(FIELD(temp_a5_2, s32, 0) & temp_a6);
        FIELD(temp_a5_2, s32, 0xC0) = (s32)(FIELD(temp_a5_2, s32, 0xC0) & temp_a6);
    } while (var_a4 < 0x1C);
    if (var_s1 >= 0) {
        temp_a6_2 = FIELD(arg0, u32, 0x6C);
        temp_a0_2 = temp_a0 + var_s1;
        temp_a3 = &D_0048ADD0[temp_a0_2 >> 5];
        temp_s2 = var_s1 * 0xC;
        var_a0_2 = 0;
        temp_a6_3 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_a6_2 >> 5) * 4));
        *temp_a6_3 |= 1 << (temp_a6_2 & 0x1F);
        *temp_a3 |= 1 << (temp_a0_2 & 0x1F);
loop_11:
        temp_v0_2 = FIELD((FIELD((temp_s2 + temp_s0_2), s32, 4) + (var_a0_2 & 0xFFFF)), s8, 0);
        temp_v1 = temp_a1 + temp_v0_2;
        if (temp_v0_2 >= 0) {
            var_a0_2 = (var_a0_2 + 1) & 0xFFFF;
            temp_v1_2 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_v1 >> 5) * 4));
            *temp_v1_2 |= 1 << (temp_v1 & 0x1F);
            goto loop_11;
        }
        var_v1 = var_s1 * 2;
        if (func_001AF4D0() == 1) {
            var_s4 = FIELD((temp_s2 + temp_s0_2), u8 *, 8);
            var_s2 = 0;
            while ((var_s2 & 0xFFFF) < (s32)F2_D_0024B2A8) {
                temp_v0_3 = F2_D_0076AE40 + ((var_s2 & 0xFFFF) * 0xC);
                func_00826420(FIELD(temp_v0_3, s32, 0), FIELD(temp_v0_3, s32, 4), FIELD(temp_v0_3, s32, 8));
                var_s2 = (var_s2 + 1) & 0xFFFF;
            }
            F2_D_0024B2A8 = 0;
            var_s2_2 = 0;
loop_18:
            temp_v1_3 = FIELD(var_s4, s8, 0);
            if (temp_v1_3 > 0) {
                temp_s3 = F2_D_0076AE40 + ((var_s2_2 & 0xFFFF) * 0xC);
                FIELD(temp_s3, s32, 0) = (s32)((s8)(temp_v1_3));
                FIELD(temp_s3, s32, 4) = (s32)FIELD(var_s4, s8, 1);
                FIELD(temp_s3, s32, 8) = func_008264C0((s32)FIELD(var_s4, s8, 0), (s32)FIELD(var_s4, s8, 1));
                func_00826420((s32)FIELD(var_s4, s8, 0), (s32)FIELD(var_s4, s8, 1), (s32)FIELD(var_s4, s8, 2));
                var_s2_2 = (var_s2_2 + 1) & 0xFFFF;
                var_s4 = (u8 *)((u8 *)var_s4 + 3);
                F2_D_0024B2A8 += 1;
                goto loop_18;
            }
            goto block_25;
        }
    } else {
        var_s1 = 0;
        if (func_001AF4D0() == 1) {
            var_s1_2 = 0;
            while ((var_s1_2 & 0xFFFF) < (s32)F2_D_0024B2A8) {
                temp_v0_4 = F2_D_0076AE40 + ((var_s1_2 & 0xFFFF) * 0xC);
                func_00826420(FIELD(temp_v0_4, s32, 0), FIELD(temp_v0_4, s32, 4), FIELD(temp_v0_4, s32, 8));
                var_s1_2 = (var_s1_2 + 1) & 0xFFFF;
            }
            F2_D_0024B2A8 = 0;
            var_s1 = 0;
        }
block_25:
        var_v1 = var_s1 * 2;
    }
    F2_D_00491278 = (s32)FIELD((temp_s0_2 + ((var_v1 + var_s1) * 4)), s16, 0);
}


void F2_func_006FC910(Job *arg0) {
    s8 temp_a0_2;

    if (func_00589C20() != 0) {
        arg0->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 3;
    }
    temp_a0_2 = arg0->step;
    switch (temp_a0_2) {
    case 0:
        arg0->step = temp_a0_2 + 1;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (arg0->args[3] != 0xFFFF) {
            func_0058EB70(arg0->args[3] & 0xFF, 0xFFFF);
        }
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 3))) == 2) {
            func_005403E0(arg0->args[1], 1);
            func_005405F0(0x81, 1, arg0->player);
            if (arg0->args[2] != 0xFFFF) {
                func_001B6FD0(NULL, 0x7D);
            }
        }
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        arg0->step = temp_a0_2 + 1;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[3]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FCB30(Job *arg0) {
    u8 frame[0x50];
    s16 temp_v1_2;
    s32 temp_s0;

    u8 temp_v0;

    FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0074FD40, s64, 0);
    FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0074FD40, f32, 8);
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    if (!(D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F)))) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->wait = 0;
        arg0->unkE = 0;
        D_00470090.partFlags[(func_00551690(FIELD(arg0, u8, 0x64)) & 0xFF)] |= 0x80;
        break;
    case 1:
        temp_v0 = func_00551690(FIELD(arg0, u8, 0x64));
        temp_v1_2 = arg0->wait - 1;
        arg0->wait = temp_v1_2;
        temp_s0 = temp_v0 & 0xFF;
        if (((s16)(temp_v1_2)) <= 0) {
            arg0->wait = 0x14;
            func_001B6FD0((f32 *)(frame + 0x40), 0x7E);
            D_00470090.partFlags[temp_s0] &= 0x7F;
            arg0->unkE = 8;
        }
        if (arg0->unkE > 0) {
            arg0->unkE--;
            return;
        }
        D_00470090.partFlags[temp_s0] |= 0x80;
        break;
    case 2:
        D_00470090.partFlags[(func_00551690(FIELD(arg0, u8, 0x64)) & 0xFF)] |= 0x80;
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FCCF0(u8 *arg0) {
    s8 temp_a0_2;

    u32 temp_a0;

    if (func_00589C20() != 0) {
        FIELD(arg0, s8, 4) = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    temp_a0 = FIELD(arg0, u32, 0x60);
    if (D_0048AD90[temp_a0 >> 5] & (1 << (temp_a0 & 0x1F))) {
        FIELD(arg0, s8, 4) = 3;
    }
    temp_a0_2 = FIELD(arg0, s8, 4);
    switch (temp_a0_2) {
    case 0:
        FIELD(arg0, s8, 4) = (s8)(temp_a0_2 + 1);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        FIELD(arg0, s16, 0x1A) = 0;
        FIELD(arg0, s16, 0x18) = 0;
        FIELD(arg0, s16, 0x16) = 0;
        FIELD(arg0, s16, 0x14) = 0;
        FIELD(arg0, s16, 0x12) = 0;
        F2_func_006FA8A0(arg0);
    case 1:
        F2_func_006FA6E0(arg0, 9, 3, FIELD(arg0, s32, 0x70));
        break;
    case 2:
        FIELD(arg0, s8, 4) = (s8)(temp_a0_2 + 1);
        if (F2_func_006FA680(arg0, F2_D_0024A568) == 1) {
            func_005403E0((s32)FIELD(arg0, u32, 0x60), 1);
            func_005405F0(FIELD(arg0, u32, 0x68), 1, FIELD(arg0, u8, 0x100));
            func_001B6FD0(NULL, 0x83);
            func_005400E0(0x27, 0x3C);
        }
    case 3:
        func_005405F0(FIELD(arg0, u32, 0x64), 0, FIELD(arg0, u8, 0x100));
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30((Job *) arg0);
        break;
    }
}


void F2_func_006FCEC0(Job *arg0) {
    u8 frame[0x30];


    FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_0074FD50, s64, 0);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_0074FD50, f32, 8);
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->wait = 0;
        arg0->unkE = 0;
        FIELD((frame + 0x10), s64, 0) = (s64)FIELD((frame + 0x20), s64, 0);
        FIELD((frame + 0x10), f32, 8) = (f32)FIELD((frame + 0x20), f32, 8);
        func_001B6FD0((f32 *)(frame + 0x10), 0x6D);
        break;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            if (arg0->unkE != 0) {
                arg0->wait = 0x384;
                arg0->unkE = 0;
                func_001B6FD0((f32 *)(frame + 0x10), 0x6E);
                return;
            }
            arg0->wait = 0x96;
            arg0->unkE = 1;
            func_001B6FD0((f32 *)(frame + 0x10), 0x6D);
        }
        break;
    case 2:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FCFF0(Job *arg0) {
    u8 frame[0x30];
    s32 var_v0;
    s32 var_v1;

    u8 *temp_a0;

    FIELD(frame, u128, 0x20) = FIELD(F2_D_0074FD60, u128, 0);
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    temp_a0 = (u8 *)(((func_001AF4D0() != 1) * 8) + (s32)frame);
    var_v0 = D_0048BF60.unkBA & 3;
    if ((s32)D_0048BF60.unkBA < 0) {
        var_v1 = var_v0 * 2;
        if (var_v0 != 0) {
            var_v0 -= 4;
            goto block_5;
        }
    } else {
block_5:
        var_v1 = var_v0 * 2;
    }
    if (FIELD(D_0048BF38, s32, 0) >= FIELD((var_v1 + (u8 *)temp_a0), s16, 0x20)) {
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
    }
    func_00588E30(arg0);
}


void F2_func_006FD0D0(Job *arg0) {
    s8 temp_a0;

    if (func_00589C20() != 0) {
        arg0->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    temp_a0 = arg0->step;
    switch (temp_a0) {
    case 0:
        arg0->step = temp_a0 + 1;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[2], 1);
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[2], 1);
        break;
    case 2:
        arg0->step = temp_a0 + 1;
        func_005405F0((u32)arg0->args[1], 1, arg0->player);
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FD260(Job *arg0) {
    u8 frame[0x70];
    Shot *temp_v0;
    s32 var_s0;

    s32 var_v1;

    func_0018F7C0((f32 *)(frame + 0x30));
    var_s0 = 0;
    var_v1 = 0 * 2;
    do {
        temp_v0 = F2_func_005521C0(NULL, (u8 *) (frame + 0x30), F2_D_0074FD70 + ((var_v1 + var_s0) * 4), 0xC);
        if (temp_v0 != NULL) {
            temp_v0->unkC = (s16)arg0->args[0];
            FIELD(temp_v0, s16, 0xE) = (s16)arg0->args[1];
        }
        var_s0 += 1;
        var_v1 = var_s0 * 2;
    } while (var_s0 < 4);
    func_00588E30(arg0);
}


void F2_func_006FD2F0(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_0074FDB0[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_0074FDA0[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_006FD380(Job *arg0) {
    switch (arg0->step) {
    case 0:
        F2_D_00491192 = 0;
        arg0->step += 1;
    case 1:
        if (arg0->args[0] == (F2_D_00491192 & (arg0->args[0] & 0xFF))) {
            func_005403E0(arg0->args[1], 1);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FD400(u8 *arg0) {
    Zone *temp_v0;
    s16 temp_v1;

    switch (FIELD(arg0, s8, 4)) {
    case 0:
        FIELD(arg0, s16, 0xC) = 0x96;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x28);
        func_0058EB70(FIELD(((u8 *)(u8 *)arg0 + 0x60), u8, 4), 0xFFFE);
        func_006AE930();
        FIELD(arg0, s8, 4) = (s8)(FIELD(arg0, s8, 4) + 1);
    case 1:
        temp_v1 = FIELD(arg0, s16, 0xC) - 1;
        FIELD(arg0, s16, 0xC) = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            temp_v0 = func_00551950(0);
            temp_v0->unk44 = FIELD(arg0, s32, 0x60);
            temp_v0->unk48 = (s32)D_0048BF60.unk1D;
            temp_v0->who = &D_00476DD0[D_0048BF60.unk1D];
            temp_v0->unk3E = temp_v0->unk31;
            func_005910F0(temp_v0);
            FIELD(arg0, s8, 4) = (s8)(FIELD(arg0, s8, 4) + 1);
        }
    case 2:
        break;
    }
}


void F2_func_006FD540(Job *arg0) {
    switch (arg0->step) {
    case 0:
        arg0->wait = (s16)arg0->args[1];
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        func_0058EB70(FIELD(arg0, u8, 0x60), 0xFFFE);
        func_006AE930();
        arg0->step += 1;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            func_0058EBC0();
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FD630(Job *arg0) {
    switch (arg0->step) {
    case 0:
        arg0->wait = (s16)arg0->args[1];
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        func_0058EB70(FIELD(arg0, u8, 0x60), 0xFFFE);
        func_006AE930();
        arg0->step += 1;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            func_005403E0(arg0->args[2], 1);
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FD720(u8 *arg0) {
    u8 frame[0x80];
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a0_2;
    s16 temp_v1;
    s32 temp_a1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a2_3;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 3) {
        var_s1 = 0;
        switch (temp_a0) {
        case 0:
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            FIELD(arg0, s16, 0x10) = 0xC;
            FIELD(arg0, u8, 6) = func_00551690(FIELD(arg0, u8, 4));
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            var_a0 = 8;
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
            return;
        case 1:
            temp_v1 = FIELD(arg0, s16, 0x10) - 1;
            FIELD(arg0, s16, 0x10) = temp_v1;
            if (((s16)(temp_v1)) <= 0) {
                FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                func_001B6FD0(NULL, 0x67);
            }
            var_s1 = 0;
        case 2:
            while ((var_s1 & 0xFFFF) < (D_00306590.unkC + 1)) {
                temp_a0_2 = FIELD(arg0, s16, 0xC);
                var_a2_2 = (u8 *)(F2_D_0024A56C + (FIELD(arg0, s16, 0xE) * 8));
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
                var_s1 = (var_s1 + 1) & 0xFFFF;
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


void F2_func_006FD9D0(u8 *arg0) {
    u8 frame[0xB0];
    Mat44 *var_a2;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_v0;
    s16 temp_a0_2;
    s16 temp_v0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_a0;
    s32 var_s1;
    u8 temp_a0;
    u8 temp_a3;
    u8 *temp_v1;
    u8 *var_a1;

    u8 *var_v1;

    FIELD((frame + 0x40), u128, 0) = (u128)FIELD(F2_D_0074FEC0, u128, 0);
    FIELD((frame + 0x40), s64, 0x10) = (s64)FIELD(F2_D_0074FEC0, s64, 0x10);
    temp_a0 = FIELD(arg0, u8, 8);
    switch (temp_a0) {
    case 0:
        var_a1 = (u8 *)(u8 *)arg0 + 0x30;
        FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
        var_a0 = 8;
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
        break;
    case 1:
        temp_v1 = FIELD(arg0, u8 *, 0x28);
        if ((temp_v1 != NULL) && (FIELD(temp_v1, s16, 0xC) != 0)) {
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            if (FIELD(arg0, u8, 4) == 0) {
                if (FIELD(arg0, u8, 5) == 0) {
                    FIELD((frame + 0xA0), s64, 0) = (s64)FIELD((frame + 0x40), s64, 0);
                    FIELD((frame + 0xA0), f32, 8) = (f32)FIELD((frame + 0x40), f32, 8);
                    func_001B6FD0((f32 *)(frame + 0xA0), 0x62);
                    return;
                }
                FIELD((frame + 0xA0), f32, 0) = FIELD((frame + 0x4C), f32, 0);
                FIELD((frame + 0xA0), f32, 4) = (f32)FIELD((frame + 0x4C), f32, 4);
                FIELD((frame + 0xA0), f32, 8) = (f32)FIELD((frame + 0x4C), f32, 8);
                func_001B6FD0((f32 *)(frame + 0xA0), 0x61);
            }
        }
        break;
    case 2:
        var_s1 = 0;
        while ((var_s1 & 0xFFFF) < (D_00306590.unkC + 1)) {
            temp_a3 = FIELD(arg0, u8, 4);
            var_v1 = (u8 *)(F2_D_0074FEB0[temp_a3] + (FIELD(arg0, s16, 0xE) * 8));
            switch (temp_a3) {
            case 0:
            case 2:
                temp_a2 = FIELD(var_v1, s32, 4);
                temp_f3 = FIELD(var_v1, f32, 0);
                temp_a0_2 = FIELD(arg0, s16, 0xC);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a0_2 + 1);
                temp_f1 = (((FIELD(var_v1, f32, 8) - temp_f3) * (f32)(temp_a0_2 - temp_a2)) / (f32)(FIELD(var_v1, s32, 0xC) - temp_a2)) + temp_f3;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_v1, s32, 0xC)) {
                    var_v1 = (u8 *)((u8 *)var_v1 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_v1, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) - 1);
                }
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1];
                FIELD(arg0, f32, 0x68) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2] + temp_f1);
                FIELD(arg0, f32, 0x6C) = D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
                break;
            case 1:
                temp_a1 = FIELD(var_v1, s32, 4);
                temp_f3_2 = FIELD(var_v1, f32, 0);
                temp_v0_2 = FIELD(arg0, s16, 0xC);
                FIELD(arg0, s16, 0xC) = (s16)(temp_v0_2 + 1);
                temp_f12 = (((FIELD(var_v1, f32, 8) - temp_f3_2) * (f32)(temp_v0_2 - temp_a1)) / (f32)(FIELD(var_v1, s32, 0xC) - temp_a1)) + temp_f3_2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_v1, s32, 0xC)) {
                    var_v1 = (u8 *)((u8 *)var_v1 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_v1, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) - 1);
                }
                func_00340310(0, func_001918C0(temp_f12) & 0xFFFF, 0, (f32 *)(frame + 0x60));
                func_00190D50((f32 *)((u8 *)(u8 *)arg0 + 0x30), D_00470090.partMtx[FIELD(arg0, u8, 6)].m[0], (const f32 *)(frame + 0x60));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1];
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
                break;
            }
            var_s1 = (var_s1 + 1) & 0xFFFF;
        }
        break;
    }
}


void F2_func_006FDD90(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = FIELD(arg0, u8, 4) * 0x10;
    F2_func_005B1210((f32 *)(F2_D_0074FEE0 + temp_v0), (s64)FIELD((F2_D_0074FEEC + temp_v0), s16, 0), 0x27, 2.0f);
    func_005436F0(arg0);
}


void F2_func_006FDDF0(u8 *arg0) {
    if (D_00306590.unk1C == 0xE) {
        F2_func_005AAE20(F2_D_0074FF10);
    }
    func_005436F0(arg0);
}


void F2_func_006FDE40(Thing *arg0) {
    if (arg0->scenario != FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0)) {
        arg0->act[0] = 9;
    }
    F2_D_0024B2C4 = (s32)arg0->target;
    if (arg0->pos[0] == arg0->prevPos[0]) {
        if (arg0->pos[2] == arg0->prevPos[2]) {
            F2_D_0024B2AC = 0;
        } else {
            goto block_6;
        }
    } else {
block_6:
        F2_D_0024B2AC = 1;
    }
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->visible = 1;
    arg0->shadow = 1;
    arg0->unk54A = 0x10;
    arg0->unkC36 = 0;
    arg0->unkC37 = 1;
    arg0->unkC94 &= ~1;
    arg0->unk32 = 0;
    arg0->unkBA5 = 0;
    F2_D_0024B2B0 = 0;
    arg0->unkC82 = 0;
    arg0->padC2D_ = 1;
    FIELD(arg0, s32, 0x4EC) = 0;
    FIELD(arg0, s32, 0x4E8) = 0;
    FIELD(arg0, s32, 0x4E4) = 0;
    if ((arg0->act[0] != 4) && (F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
        arg0->unk13F = 1;
        FIELD(arg0, s32, 0x138) = (s32)(arg0->hp + 1);
    }
    F2_D_0024B2C4 = (s32)arg0->target;
    if (arg0->target != NULL) {
        arg0->unkBD4 = func_00579440(arg0, FIELD(F2_D_0024B2C4, s8, 3));
    }
    if ((arg0->act[0] != 3) && (arg0->act[0] != 4)) {
        func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0);
    }
    if ((arg0->act[0] != 4) && (arg0->act[0] != 9) && (arg0->visible == 1)) {
        func_005AF710(arg0);
        if (arg0->unk13F != 0) {
            F2_func_00702940(arg0);
        }
    }
    if (arg0->act[0] != 3) {
        func_0060EB00(arg0);
    }
    if (arg0->act[0] != 0) {
        func_00576A70(arg0, 0);
    }
    ((s16 (*)(Thing *)) F2_D_0074FF30[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        if (F2_D_0024B2B0 != 0) {
            func_0060DD80(arg0);
        } else {
            func_0062CA30(arg0);
        }
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    F2_func_007031F0(arg0, 0);
    func_006031B0(arg0);
    F2_func_00702B90(arg0);
    switch (arg0->unkC37) {
    case 1:
        F2_D_0048FE7C |= 0x40;
        F2_D_0048FE7C &= ~0x80;
        break;
    case 0xFF:
        F2_D_0048FE7C &= ~0x40;
        F2_D_0048FE7C |= 0x80;
        break;
    }
    arg0->unkBAC[8] = (u8)arg0->unkC36;
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006FE170(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A570[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006FE190(Thing *arg0) {
    DrawObjFull *temp_v0;

    u8 *temp_a2;

    temp_v0 = &D_00476DD0[func_0060DFA0(arg0) & 0xFF];
    F2_D_0024B2C4 = (s32)temp_v0;
    arg0->target = temp_v0;
    arg0->unkD1C[9] = 0;
    arg0->unkC94 = 0;
    arg0->unkC37 = 0;
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    if ((arg0->hp <= 0) && (D_00306590.unk1C == FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0))) {
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 2;
        arg0->act[3] = 0;
        arg0->unk54A |= 4;
        arg0->unk32 = 0xFF;
        arg0->parts[0x21] |= 1;
        arg0->unkC94 |= 0x201;
        F2_func_00701F10(arg0, 0xA, 0, 328.0f, 10.0f);
        func_0055C4B0(arg0);
        return;
    }
    switch (arg0->unkC2B) {
    case 1:
        arg0->act[0] = 8;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 1;
        arg0->shadow = 1;
        F2_func_00701F10(arg0, 0, 0, 0.0f, 0.0f);
        break;
    case 2:
        arg0->act[0] = 9;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 3:
        arg0->act[0] = 0xB;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 4:
        arg0->act[0] = 0xB;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
        F2_func_00701F10(arg0, 0, 0, 0.0f, 0.0f);
        break;
    default:
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkC37 = 1;
        F2_func_00701F10(arg0, 0, 0, 0.0f, 0.0f);
        break;
    }
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    arg0->unkD55 = 0;
    arg0->unkC9B = 0;
    arg0->unkC9A = 0;
    arg0->unkC26 = 0;
    arg0->maxHp = arg0->hp;
    FIELD(F2_D_0024B2D0, s16, 0) = 0;
    while (FIELD(F2_D_0024B2D0, s16, 0) < (s32)arg0->anims->per) {
        arg0->layers[FIELD(F2_D_0024B2D0, s16, 0)].unk10[0xB] = 0;
        FIELD(F2_D_0024B2D0, s16, 0) += 1;
    }
    arg0->unkD1C[9] = 8;
    arg0->padD2D[0xA] = 0xC;
    arg0->unk1A8 = (u8 *) F2_D_00719FB0[arg0->def];
    arg0->unk1D8 = (u8 *) F2_D_0071A060[arg0->def];
    temp_a2 = FIELD((F2_D_007350E4 + (arg0->def * 4)), u8 *, 0);
    arg0->unkC70.v[0] = FIELD(temp_a2, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_a2, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_a2, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_a2, f32, 0xC);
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
    arg0->unk551 = 0xE;
    arg0->unk552 = 0xE;
    arg0->unkBDC = 0x960;
    arg0->unkBDA = 0x960;
}


void F2_func_006FE5E0(u8 *arg0) {
    FIELD(arg0, s8, 0xC4A) = 0;
    ((s16 (*)(u8 *)) F2_D_0024A580[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006FE600(Thing *arg0) {
    u8 temp_a3;

    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    arg0->unkC37 = 0;
    temp_a3 = arg0->act[2];
    switch (temp_a3) {
    case 0:
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] = temp_a3 + 1;
            arg0->act[3] = 0;
            arg0->visible = 1;
            arg0->shadow = 1;
            arg0->unkC2B = 0;
            FIELD(arg0, f32, 0xD58) = -2.0f;
            arg0->unkD0 = -3.0f;
            F2_func_00701F10(arg0, 0x18, 0, 0.0f, 0.0f);
            func_0055C4B0(arg0);
            arg0->unkC36 = 0x1E;
            return;
        }
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 1:
        arg0->pos[1] += FIELD(arg0, f32, 0xD58);
        FIELD(arg0, f32, 0xD58) += arg0->unkD0;
        if (arg0->pos[1] <= arg0->unk170) {
            arg0->act[2] += 1;
            arg0->pos[1] = arg0->unk170;
            arg0->parts[0x21] |= 1;
            F2_func_00701F10(arg0, 0x19, 0, 0.0f, 0.0f);
            func_0055C4B0(arg0);
            func_0058EC30(2.0f, 0, 0, (s16)((s16)((0x1E / (s32)D_0023BF7C))));
            F2_func_005B27E0(0x81, arg0->mtx, NULL, 0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->unkC37 = 1;
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_006FE7E0(Thing *arg0) {
    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    if (arg0->act[2] == 0) {
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
            arg0->act[3] = 0;
            arg0->unkC2B = 0;
            F2_func_00701FE0((u8 *)arg0);
        }
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_006FE870(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 0xF;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xC55) = 0;
}


void F2_func_006FE890(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074FF60[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006FE8B0(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 temp_v1;
    s16 var_v0;

    u8 temp_a0;

    if ((FIELD(arg0, u8, 0xD6B) == 0) && (func_00604000(arg0, 0xFA) != 0)) {
        if (F2_func_006FEF60(arg0, 0x8000, 150.0f) != 0) {
            if (F2_func_00702300((u8 *)arg0) != 0) {
                return;
            }
            goto block_6;
        }
        F2_func_00702220((u8 *)arg0);
        return;
    }
block_6:
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0xFF:
        arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, arg0->unkB9D, arg0->rot[1]);
        if ((u16)arg0->layers[0].frame != F2_D_0071A0C2) {
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        }
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        FIELD(arg0, s16, 0xD66) = 0;
        arg0->unkE = F2_D_0024A5A0[func_001ADEF0(1) & 0xFFFF & 3];
        arg0->unkE = (s16)((s16)arg0->unkE / (s32)D_0023BF7C);
        arg0->unkC36 = 0x3B;
        break;
    case 0:
        arg0->act[2] = temp_a0 + 1;
        FIELD(arg0, s16, 0xD66) = 0;
        arg0->unkE += (s16)((0x78 / (s32)D_0023BF7C));
        if ((u16)arg0->layers[0].frame != F2_D_0071A0C2) {
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        }
    default:
    case 2:
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    case 1:
        F2_D_0024B2BC = arg0->unkC44[0] - arg0->pos[0];
        temp_f0 = arg0->unkC44[2] - arg0->pos[2];
        F2_D_0024B2B8 = temp_f0;
        temp_f0_2 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
        F2_D_0024B2B4 = temp_f0_2;
        if (temp_f0_2 <= 40.0f) {
            arg0->unkC9A = (s8)arg0->unkC9B;
            arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, arg0->unkB9D, arg0->rot[1]);
            arg0->unkC36 = 0x44;
            if (func_006055F0(arg0, arg0->unkC44, 0x5550) == 0) {
                arg0->act[0] = 1;
                arg0->act[1] = 1;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
            }
        }
        if ((s8)arg0->padC83 != 0) {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0xE38, 0);
        } else {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v0;
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_006FEC20(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 1;
        F2_func_00701F10(arg0, 8, 0, 0.0f, 10.0f);
        arg0->unkC36 = 0x3C;
        break;
    case 0:
        arg0->act[2] = 1;
        F2_func_00701F10(arg0, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = 1;
        }
        break;
    case 2:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 4) {
            arg0->act[2] += 1;
            arg0->rot[1] ^= -0x8000;
            F2_func_00701F10(arg0, 9, 0, 4.0f, 0.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = 1;
        }
        break;
    case 4:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            if ((u16)arg0->layers[0].frame != 0x6E) {
                F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}


void F2_func_006FEDF0(Thing *arg0) {
    u16 temp_v1;
    u32 var_a0;

    switch (arg0->act[2]) {
    case 0:
    case 0xFF:
        arg0->act[2] = 1;
        temp_v1 = (u16)arg0->rot[1];
        var_a0 = func_00346C50(arg0->pos, arg0->unkC44) & 0xFFFF;
        if (var_a0 < temp_v1) {
            var_a0 += 0x10000;
        }
        if ((u32)(var_a0 - temp_v1) >= 0x8001) {
            arg0->unk9A = -(D_0023BF7C * 0xB6);
            F2_func_00701F10(arg0, 6, 0, 0.0f, 10.0f);
            return;
        }
        arg0->unk9A = D_0023BF7C * 0xB6;
        F2_func_00701F10(arg0, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->rot[1] += arg0->unk9A;
        if (func_006055F0(arg0, arg0->unkC44, 0x71C) != 0) {
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            if ((u16)arg0->layers[0].frame != 0x6E) {
                F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}


s32 F2_func_006FEF60(Thing *arg0, s32 arg1, f32 fparg0) {
    s32 temp_s0;

    if (!(F2_func_00701F00(arg0) & 0xFF)) {
        return 0;
    }
    if (F2_D_0024B2C4 == 0) {
        return 0;
    }
    if (!(arg0->unkBD4 < fparg0)) {
        return 0;
    }
    temp_s0 = ((s8)(func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, arg1, fparg0, 0xE))) & 0xFFFF;
    if (temp_s0 & 0x8000) {
        if (((s16)FIELD(F2_D_0024B2C4, s16, 0x542) / 3) >= FIELD(F2_D_0024B2C4, s16, 0x540)) {
            F2_D_0024B2C8 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B2C8 < (s32)arg0->unkBAC[0]) {
                return 0xFFFF;
            }
            return temp_s0;
        }
        return temp_s0;
    }
    return 0;
}


void F2_func_006FF070(Thing *arg0) {
    if ((FIELD(arg0, u8, 0xD6B) == 0) && (func_00604000(arg0, 0xFA) != 0)) {
        if (F2_func_006FEF60(arg0, 0x8000, 150.0f) != 0) {
            if (F2_func_00702300((u8 *)arg0) != 0) {
                return;
            }
            goto block_6;
        }
        F2_func_00702220((u8 *)arg0);
        return;
    }
block_6:
    ((s16 (*)(Thing *)) F2_D_0074FF70[arg0->act[1]])(arg0);
}


void F2_func_006FF110(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 1;
        F2_func_00701F10(arg0, (s64)arg0->act[1], 0, 0.0f, 20.0f);
        arg0->unkC36 = 0x3D;
        break;
    case 0:
        arg0->act[2] = 1;
        F2_func_00701F10(arg0, (s64)arg0->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        F2_D_0024B2CC = func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            if (F2_D_0024B2CC != 0) {
                F2_func_00701FE0((u8 *)arg0);
                return;
            }
            arg0->act[2] += 1;
        }
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_006FF230(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074FF90[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006FF250(Thing *arg0) {
    f32 temp_f1;
    f32 var_f1;
    u8 temp_v1_2;

    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        F2_func_00701F10(arg0, arg0->act[1] + 0x13, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        FIELD(arg0, f32, 0xD5C) = 6.0f;
        arg0->unkD4 = F2_D_002492C4;
        break;
    case 1:
        if (func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0)) != 0) {
            if (arg0->act[1] == 3) {
                arg0->act[2] += 1;
                arg0->unkC = (s16)(2 / (s32)D_0023BF7C);
                arg0->rot[1] ^= -0x8000;
                F2_func_00701F10(arg0, 0, 0, 0.0f, 0.0f);
            } else {
                F2_func_00701FE0((u8 *)arg0);
            }
        }
        if (arg0->act[1] == 4) {
            temp_f1 = FIELD(arg0, f32, 0xD5C);
            if (!(temp_f1 <= 0.0f)) {
                FIELD(arg0, f32, 0x4EC) += temp_f1;
                FIELD(arg0, f32, 0xD5C) += arg0->unkD4;
            }
        }
        break;
    case 2:
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0));
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
    if (F2_D_0024B2C4 != 0) {
        switch (arg0->act[3]) {
        case 0:
            temp_v1_2 = F2_D_0024A588[arg0->act[1]];
            if ((s32)temp_v1_2 >= 0) {
                var_f1 = (f32)temp_v1_2;
            } else {
                var_f1 = 2.0f * (f32)((temp_v1_2 >> 1) | (temp_v1_2 & 1));
            }
            if (!(arg0->layers[0].unk0 < var_f1)) {
                if (func_006055F0(arg0, (const f32 *)(F2_D_0024B2C4 + 0x38), 0x1554) == 0) {
                    arg0->act[3] = 1;
                    F2_func_006FF600((u8 *)arg0, (u8 *)(F2_D_0024B2C4 + 0x38), (s64)F2_D_0074FFF0[arg0->act[1]]);
                    return;
                }
                arg0->act[3] = 0x63;
                return;
            }
            break;
        case 1:
            if (func_006055F0(arg0, (const f32 *)(F2_D_0024B2C4 + 0x38), (u32)F2_D_0074FFE0[arg0->act[1]]) != 0) {
                arg0->act[3] += 1;
                return;
            }
            if (F2_func_006FF560((u8 *)arg0) != 0) {
                arg0->rot[1] += arg0->unk9A;
            }
            break;
        }
    }
}


s32 F2_func_006FF560(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    switch (FIELD(arg0, u16, 0x1F2)) {
    case 0x82:
        temp_f1 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1 < 0.0f) && (temp_f1 <= 28.0f)) {
            return 1;
        }
    default:
        return 0;
    case 0xD3:
        temp_f1_2 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1_2 < 150.0f) && (temp_f1_2 <= 168.0f)) {
            return 1;
        }
        return 0;
    }
}


void F2_func_006FF600(u8 *arg0, u8 *arg1, s64 arg2) {
    u8 frame[0x40];
    u16 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a2;
    u32 var_a2;

    u32 var_v1;

    FIELD((frame + 0x30), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x30), f32, 4) = (f32)FIELD(arg1, f32, 4);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(arg1, f32, 8);
    temp_a0 = FIELD(arg0, u16, 0x92);
    var_a2 = func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x30)) & 0xFFFF;
    if (var_a2 < temp_a0) {
        var_a2 += 0x10000;
    }
    temp_a2 = var_a2 - temp_a0;
    if (temp_a2 >= 0x8001) {
        temp_a0_2 = ((s16)(arg2)) * D_0023BF7C;
        var_v1 = (u32)(temp_a2 - 0x8000) / temp_a0_2;
        FIELD(arg0, s16, 0x9A) = (s16) -(s16)temp_a0_2;
    } else {
        temp_a0_3 = ((s16)(arg2)) * D_0023BF7C;
        FIELD(arg0, s16, 0x9A) = (s16)temp_a0_3;
        var_v1 = temp_a2 / temp_a0_3;
    }
    FIELD(arg0, s16, 0xC) = (s16)var_v1;
}


void F2_func_006FF6E0(Thing *arg0) {
    F2_D_0024B2C4 = (s32)arg0->target;
    if (arg0->target == NULL) {
        F2_func_00701FE0((u8 *)arg0);
        return;
    }
    if ((F2_func_00701F00(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, 0x8000, 200.0f, 0xE) != 0)) {
        if (arg0->act[1] == 1) {
            arg0->act[0] = 2;
            arg0->act[1] = 4;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            arg0->parts[0x21] |= 1;
            func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
            return;
        }
        if (F2_func_00702300((u8 *)arg0) == 0) {
            goto block_7;
        }
    } else {
block_7:
        ((s16 (*)(Thing *)) F2_D_0074FF80[arg0->act[1]])(arg0);
    }
}


void F2_func_006FF7F0(Thing *arg0) {
    f32 temp_f0;

    s16 var_v0;

    if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
        F2_func_00701FE0((u8 *)arg0);
        return;
    }
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->act[2] = 1;
        FIELD(arg0, s16, 0xD66) = 0;
        FIELD(arg0, s16, 0xD62) = 0;
        FIELD(arg0, s16, 0xD64) = 0;
        if (F2_D_0071A0C2 != (u16)arg0->layers[0].frame) {
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        }
    default:
block_21:
        if (F2_func_007025B0((u8 *)arg0, (u8 *) F2_D_0024B2C4) != 0) {
            F2_D_0024B2BC = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            F2_D_0024B2B8 = temp_f0;
            F2_D_0024B2B4 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
            if (arg0->padD56[0] != 0) {
                arg0->unkE--;
                if (((s16)(arg0->unkE)) <= 0) {
                    goto block_25;
                }
            } else {
block_25:
                F2_D_0024B2B4 = 0.0f;
            }
            if (F2_D_0024B2B4 <= 40.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)(F2_D_0024B2C4 + 0x38), arg0->pos);
                arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            arg0->padD56[0] = 1;
        } else {
            arg0->padD56[0] = 0;
            arg0->unkC44[0] = FIELD(F2_D_0024B2C4, f32, 0x38);
            arg0->unkC44[2] = FIELD(F2_D_0024B2C4, f32, 0x40);
        }
        if ((s8)arg0->padC83 != 0) {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v0;
        if (F2_func_006FFC20((u8 *)arg0) != 0) {
            if ((arg0->unkBD4 < 130.0f) && (func_006055F0(arg0, (const f32 *)(F2_D_0024B2C4 + 0x38), 0x5550) != 0)) {
                arg0->act[2] = 2;
                F2_func_00701F10(arg0, 0, 0, 0.0f, 10.0f);
                return;
            }
            goto block_38;
        }
block_38:
        if (F2_func_00701F00(arg0) & 0xFF) {
            if (!(arg0->unkBD4 < 300.0f)) {
                FIELD(arg0, s16, 0xD62) += 1;
                FIELD(arg0, s16, 0xD64) = 0;
                if (FIELD(arg0, s16, 0xD62) >= 0x3C) {
                    arg0->act[0] = 6;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0xFF;
                    goto block_44;
                }
            } else {
                FIELD(arg0, s16, 0xD64) += 1;
                FIELD(arg0, s16, 0xD62) = 0;
                if (FIELD(arg0, s16, 0xD64) >= 0x5A) {
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0xFF;
block_44:
                    arg0->act[3] = 0;
                }
            }
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if ((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) {
            if (!(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
                F2_func_00701F10(arg0, 5, 0, arg0->layers[0].unk0, 10.0f);
            }
        }
        if ((F2_func_00701F00(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, 0x8000, 200.0f, 0xE) != 0)) {
            F2_func_00702300((u8 *)arg0);
            return;
        }
        goto block_21;
    case 2:
        func_0055C030(arg0, 1.0f);
        if (F2_func_006FFCC0((u8 *)arg0) != 0) {
            arg0->act[2] = 0;
        }
        break;
    }
}


s32 F2_func_006FFC20(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B2C4, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        if (FIELD(arg0, u8, 0xC4A) == 0) {
            return 1;
        }
        return 0;
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B2C4, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B2C4, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B2C4, u8, 0x54B) == 0xA) || (temp_a0 & 8)) {
                goto block_7;
            }
            return 0;
        }
        return 1;
    }
block_7:
    return 1;
}


u8 F2_func_006FFCC0(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B2C4, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        return FIELD(arg0, u8, 0xC4A);
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B2C4, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B2C4, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B2C4, u8, 0x54B) != 0xA) && !(temp_a0 & 8)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}


void F2_func_006FFD50(Thing *arg0) {
    f32 temp_f0;

    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->act[2] = 1;
        FIELD(arg0, s16, 0xD66) = 0;
        FIELD(arg0, s16, 0xD62) = 0;
        if (F2_D_0071A110 != (u16)arg0->layers[0].frame) {
            F2_func_00701F10(arg0, 0x12, 0, 0.0f, 10.0f);
        }
        arg0->parts[0x21] = 0;
        func_005A9960(arg0, 0xA7, 1);
    default:
block_27:
        if (F2_func_007025B0((u8 *)arg0, (u8 *) F2_D_0024B2C4) != 0) {
            F2_D_0024B2BC = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            F2_D_0024B2B8 = temp_f0;
            F2_D_0024B2B4 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
            if (arg0->padD56[0] != 0) {
                arg0->unkE--;
                if (((s16)(arg0->unkE)) <= 0) {
                    goto block_31;
                }
            } else {
block_31:
                F2_D_0024B2B4 = 0.0f;
            }
            if (F2_D_0024B2B4 <= 40.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)(F2_D_0024B2C4 + 0x38), arg0->pos);
                arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            arg0->padD56[0] = 1;
        } else {
            arg0->padD56[0] = 0;
            arg0->unkC44[0] = FIELD(F2_D_0024B2C4, f32, 0x38);
            arg0->unkC44[2] = FIELD(F2_D_0024B2C4, f32, 0x40);
        }
        arg0->rot[1] += func_00605690(arg0, arg0->unkC44, (s32)((s16)((arg0->unkBDC * 2))), 0xE38, 0);
        FIELD(arg0, s16, 0xD62) += 1;
        break;
    case 1:
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        if (F2_func_00701F00(arg0) != 0) {
            if (FIELD(arg0, s16, 0xD62) >= 0xA) {
                if (func_00604000(arg0, 0xFA) & 0xFF) {
                    if ((arg0->unkBD4 <= 100.0f) || (((s8)(func_006055F0(arg0, arg0->unkC44, 0x9C68))) == 0)) {
                        arg0->act[1] = 2;
                        arg0->act[2] = 0xFF;
                        arg0->act[3] = 0;
                        return;
                    }
                    if ((F2_func_00701F00(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, 0x8000, 200.0f, 0xE) != 0)) {
                        arg0->parts[0x21] |= 1;
                        F2_func_00702300((u8 *)arg0);
                        return;
                    }
                    goto block_27;
                }
                arg0->act[1] = 2;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                return;
            }
            if ((F2_func_00701F00(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, 0x8000, 200.0f, 0xE) != 0)) {
                arg0->parts[0x21] |= 1;
                F2_func_00702300((u8 *)arg0);
                return;
            }
            goto block_27;
        }
        if ((F2_func_00701F00(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2C4, 0x8000, 200.0f, 0xE) != 0)) {
            arg0->parts[0x21] |= 1;
            F2_func_00702300((u8 *)arg0);
            return;
        }
        goto block_27;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
            F2_func_00701F10(arg0, 0x1B, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_007000E0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x43;
    case 0:
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        F2_func_00701F10(arg0, 0x1B, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00700190(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074FFB0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_007001B0(Thing *arg0) {
    s32 temp_s1;
    u16 temp_v1;
    u8 var_v0_2;

    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x47;
    case 0:
        arg0->padD56[0] = 0;
        if (func_00551550(arg0->unkAD0, arg0, (f32 *) &arg0->pushA.unk2[0xE], &arg0->unkAC8, 0) != 0) {
            temp_s1 = (((s32)arg0->unkAD0 >= 0x10) ? 3 : 0) & 0xFF;
            if (!(F2_func_00702680(arg0, 40.0f) & 0xFF)) {
                var_v0_2 = (temp_s1 & 0xFF) + 2;
            } else {
                var_v0_2 = (temp_s1 & 0xFF) + 1;
            }
            arg0->act[1] = var_v0_2;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            temp_v1 = (u16)arg0->layers[0].frame;
            if (temp_v1 != 0x6E) {
                if (temp_v1 == 0x6F) {
                    func_0055C030(arg0, 1.0f);
                    return;
                }
                F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
            } else {
                func_0055C030(arg0, 1.0f);
                return;
            }
        } else {
        }
        break;
    }
}


void F2_func_007002D0(Thing *arg0) {
    s16 var_v1;

    if (F2_func_00702650((s32)arg0) == 0) {
        arg0->act[1] += 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    } else {
        if (arg0->padD56[0] != 0) {
            arg0->unkE--;
            if (((s16)(arg0->unkE)) <= 0) {
                goto block_5;
            }
        } else {
block_5:
            arg0->unkBD4 = 0.0f;
        }
        if (arg0->unkBD4 <= 40.0f) {
            arg0->unkC9A = (s8)arg0->unkC9B;
            arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *) &arg0->pushA.unk2[0xE], arg0->pos);
            arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
        }
        arg0->padD56[0] = 1;
    }
    func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
    if ((s8)arg0->padC83 != 0) {
        var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0xE38, 0);
    } else {
        var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
    }
    arg0->rot[1] = var_v1;
}


void F2_func_00700B80(Thing *arg0) {
    u8 frame[0x30];


    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 1;
    switch (arg0->act[2]) {
    case 3:
        break;
    case 0xFF:
        arg0->unkC36 = 0x3C;
    case 0:
        arg0->act[2] = 1;
        F2_func_00701F10(arg0, 0x13, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            F2_func_00701F10(arg0, 0x11, 0, 290.0f, 10.0f);
        }
        break;
    case 2:
        if ((func_0055C030(arg0, 1.0f) != 0) && (func_005519C0(arg0->unkAD0, (frame + 0x2F), (frame + 0x2E), (frame + 0x2D)) != 0)) {
            if (FIELD(frame, u8, 0x2F) == 0) {
                F2_func_00701FE0((u8 *)arg0);
            } else {
                arg0->act[0] = 9;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->visible = 0;
                F2_func_00701590(arg0, (s64)FIELD(frame, u8, 0x2E), arg0->unkAD0);
                arg0->unkC36 = 0x48;
            }
        }
        break;
    }
    F2_func_00701600((u8 *)arg0, &arg0->pushA.unk2[0xE]);
}


void F2_func_00700D00(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f1;
    s16 var_v0;
    s16 var_v1;
    s16 var_v1_2;
    s64 temp_s1;
    u16 temp_v1_3;
    u16 var_a0_2;
    u16 var_a2;
    u32 temp_v1;
    u32 var_a0;

    u32 var_a0_3;

    F2_D_0024B2BC = FIELD(arg0, f32, 0xD20) - arg0->pos[0];
    temp_f0 = FIELD(arg0, f32, 0xD28) - arg0->pos[2];
    F2_D_0024B2B8 = temp_f0;
    F2_D_0024B2B4 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
    switch (arg0->act[2]) {
    case 0:
        if (F2_D_0024B2B4 <= 40.0f) {
            arg0->act[1] = 6;
            return;
        }
        if (F2_D_0024B2B4 < 130.0f) {
            switch ((F2_func_007017F0(arg0) & 0xFF)) {
            case 0:
                arg0->act[2] = 2;
                var_a2 = FIELD(arg0, u16, 0xAC8);
                var_a0 = (var_a2 - (u16)arg0->rot[1]) & 0xFFFF;
                if (var_a0 >= 0x8001) {
                    var_a0 = 0x10000 - var_a0;
                }
                temp_v1 = D_0023BF7C * 0xB6;
                arg0->unkC = (s16)(var_a0 / temp_v1);
                if (var_a2 < (u16)arg0->rot[1]) {
                    var_a2 += 0x10000;
                }
                if ((u32)(var_a2 - (u16)arg0->rot[1]) >= 0x8001) {
                    arg0->unk9A = -(s16)temp_v1;
                    F2_func_00701F10(arg0, 6, 0, 0.0f, 10.0f);
                } else {
                    arg0->unk9A = (s16)temp_v1;
                    F2_func_00701F10(arg0, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                arg0->act[2] = 3;
                if (!(F2_func_00702570((u8 *)arg0) & 0xFF)) {
                    F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                arg0->act[2] = 4;
                var_a0_2 = FIELD(arg0, u16, 0xAC8);
                if (var_a0_2 < (u16)arg0->rot[1]) {
                    var_a0_2 += 0x10000;
                }
                if ((u32)(var_a0_2 - (u16)arg0->rot[1]) >= 0x8001) {
                    var_v0 = -(D_0023BF7C * 0xB6);
                } else {
                    var_v0 = D_0023BF7C * 0xB6;
                }
                arg0->unk9A = var_v0;
                F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
                break;
            }
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4) != 0) {
            arg0->act[2] = 3;
            if (!(F2_func_00702570((u8 *)arg0) & 0xFF)) {
                F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
            }
        default:
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        arg0->act[2] = 1;
        temp_v1_3 = (u16)arg0->rot[1];
        var_a0_3 = func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[0xE]) & 0xFFFF;
        if (var_a0_3 < temp_v1_3) {
            var_a0_3 += 0x10000;
        }
        if ((u32)(var_a0_3 - temp_v1_3) >= 0x8001) {
            arg0->unk9A = -(D_0023BF7C * 0xB6);
            F2_func_00701F10(arg0, 6, 0, 0.0f, 10.0f);
        } else {
            arg0->unk9A = D_0023BF7C * 0xB6;
            F2_func_00701F10(arg0, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x71C) != 0) {
            arg0->act[2] = 3;
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 3;
            arg0->rot[1] = (s16)arg0->unkAC8;
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if (((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
            F2_func_00701F10(arg0, 5, 0, arg0->layers[0].unk0, 10.0f);
        }
        if (F2_D_0024B2B4 <= 40.0f) {
            arg0->act[1] = 6;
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
            if ((s32)D_0023BF7C >= 0) {
                var_f1 = (f32)D_0023BF7C;
            } else {
                var_f1 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            arg0->unk9A = (s16)(s32)((f32)temp_s1 / (temp_f0_2 / var_f1));
        }
        if ((s8)arg0->padC83 != 0) {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v1;
        break;
    case 4:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        F2_D_0024B2B0 = 1;
        if (F2_D_0024B2B4 <= 40.0f) {
            arg0->act[1] = 6;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        arg0->rot[1] += arg0->unk9A;
        arg0->unkBD8 = func_00346C50((f32 *) &arg0->pushA.unk2[0xE], arg0->pos);
        if ((s8)arg0->padC83 != 0) {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDC, 0xE38, 0, (s64)arg0->unk96);
        } else {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDA, 0x6AA4, (s64)arg0->unkC84, (s64)arg0->unk96);
        }
        arg0->unk96 = var_v1_2;
        break;
    }
}


void F2_func_00701450(Thing *arg0) {
    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 1;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x3C;
    case 0:
        arg0->act[2] = 1;
        arg0->unkE = (s16)(0xB4 / (s32)D_0023BF7C);
        if ((u16)arg0->layers[0].frame != 0x64) {
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            arg0->act[0] = 9;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->visible = 0;
            arg0->unk32 = 0xFF;
            F2_func_00701590(arg0, (s64)FIELD(arg0, u8, 0x1E2), arg0->unkAD0);
            arg0->unkC36 = 0x48;
        }
        break;
    }
    F2_func_00701600((u8 *)arg0, &arg0->pushA.unk2[0xE]);
}


void F2_func_00701590(Thing *arg0, s64 arg1, u8 arg2) {
    u8 frame[0x40];

    func_005CD370((f32 *)(frame + 0x30), (s8)((s8)(arg1)), FIELD(arg0, s8, 0x1E2));
    func_00576820(arg0, arg2, 0x23, (s16)((s16)((func_001ADEF0(1) & 0xFFFF & 7))));
}


void F2_func_00701600(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f0_2;
    s32 temp_v1;
    s32 var_v0;
    s32 temp_lo;
    s32 var_v1;
    s32 temp_a1;
    s32 var_a2;
    u32 var_a0;
    s32 temp_a0;

    FIELD((frame + 0x30), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x30), f32, 4) = (f32) FIELD(arg1, f32, 4);
    FIELD((frame + 0x30), f32, 8) = (f32) FIELD(arg1, f32, 8);
    temp_a0 = FIELD(arg0, u8, 0xB);
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            return;
        }
        F2_D_0024B2B0 = 1;
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        F2_D_0024B2BC = FIELD(arg0, f32, 0x38) - FIELD(frame, f32, 0x30);
        temp_f0 = FIELD(arg0, f32, 0x40) - FIELD(frame, f32, 0x38);
        F2_D_0024B2B8 = temp_f0;
        F2_D_0024B2B4 = func_00341860((F2_D_0024B2BC * F2_D_0024B2BC) + (temp_f0 * temp_f0));
        FIELD(arg0, s32, 0x4E4) = 0;
        FIELD(arg0, s32, 0x4E8) = 0;
        temp_lo = 0x28 / (s32) D_0023BF7C;
        temp_f0_2 = F2_D_0024B2B4 / (f32) temp_lo;
        FIELD(arg0, f32, 0x4EC) = temp_f0_2;
        FIELD(arg0, f32, 0xC8) = temp_f0_2;
        FIELD(arg0, s16, 0xC) = (s16) temp_lo;
        var_a2 = FIELD(arg0, u16, 0xAC8);
        temp_a1 = FIELD(arg0, u16, 0x92);
        var_a0 = temp_a1 - var_a2;
        if (temp_a1 < var_a2) {
            var_a0 = var_a2 - temp_a1;
        }
        if (var_a0 >= 0x8001U) {
            var_a0 = 0x10000 - var_a0;
        }
        if (var_a2 < temp_a1) {
            var_a2 += 0x10000;
        }
        if ((u32) (var_a2 - temp_a1) >= 0x8001U) {
            var_v0 = -(s16) (var_a0 / (u32) temp_lo);
        } else {
            var_v0 = (s16) (var_a0 / (u32) temp_lo);
        }
        FIELD(arg0, s16, 0x9A) = var_v0;
        func_00346CD0((s16 *)(frame + 0x28), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x30));
        FIELD(arg0, s16, 0x96) = FIELD(frame, Rot4, 0x28).v[1];
        return;
    }
    F2_D_0024B2B0 = 1;
    temp_v1 = FIELD(arg0, s16, 0xC) - 1;
    FIELD(arg0, s16, 0xC) = temp_v1;
    if (((s16)(temp_v1)) <= 0) {
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        FIELD(arg0, f32, 0x38) = (f32) FIELD(arg0, f32, 0xD20);
        FIELD(arg0, f32, 0x3C) = (f32) FIELD(arg0, f32, 0xD24);
        FIELD(arg0, f32, 0x40) = (f32) FIELD(arg0, f32, 0xD28);
        var_v1 = (s32) FIELD(arg0, s32, 0xAC8);
    } else {
        FIELD(arg0, f32, 0x4EC) = (f32) FIELD(arg0, f32, 0xC8);
        var_v1 = (s16) FIELD(arg0, u16, 0x92) + FIELD(arg0, s16, 0x9A);
    }
    FIELD(arg0, u16, 0x92) = (u16) var_v1;
}


s32 F2_func_007017F0(Thing *arg0) {
    if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4) != 0) {
        return 1;
    }
    if ((u16)arg0->rot[1] >= (u32)((arg0->unkAC8 - 0x4000) & 0xFFFF)) {
        if ((u32)((arg0->unkAC8 + 0x4000) & 0xFFFF) >= (u16)arg0->rot[1]) {
            return 2;
        }

        return 0;
    }
    return 0;
}


void F2_func_00701870(Thing *arg0) {
    u8 temp_a1;

    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        temp_a1 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        if ((s32)temp_a1 < 0x10) {
            func_00551590(1, temp_a1, arg0);
            F2_func_00701F10(arg0, 0x13, 0, 0.0f, 10.0f);
        } else {
            arg0->act[2] = 3;
            arg0->unkE = (s16)(0x78 / (s32)D_0023BF7C);
            func_00551590(2, (temp_a1 - 0x10) & 0xFF, arg0);
            F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        }
        arg0->rot[1] = (s16)arg0->unkAC8;
        arg0->pos[0] = arg0->unkABC[0];
        arg0->pos[1] = arg0->unkABC[1];
        arg0->pos[2] = arg0->unkABC[2];
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            F2_func_00701F10(arg0, 0x11, 0, 290.0f, 10.0f);
        }
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00701A70(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_0074FFD0[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_00701AC0(Thing *arg0) {
    arg0->unk54A = 4;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3E;
        }
        arg0->act[2] = 1;
        if (F2_D_0071A0D4 == (u16)arg0->layers[0].frame) {
            arg0->rot[1] -= 0x8000;
            func_0018F7F0((f32 *)(FIELD(arg0->model, s32, 0x824) + 0x40));
        }
        F2_func_00701F10(arg0, (s64)F2_D_0024A590[arg0->unkB1F], 0, 0.0f, 15.0f);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00701FE0((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00701BC0(u8 *arg0) {
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 1);
    ((s16 (*)(u8 *)) F2_D_0024A578[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00701BF0(Thing *arg0) {
    u8 frame[0xB0];
    Vec3 v;
    s16 *var_a1;
    s16 *var_a1_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a0_2;
    u8 temp_a1;
    u8 *var_a2;

    u8 *var_a2_2;

    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    F2_D_0024B2C0 = (s32)arg0->unk11C;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
        func_006352B0((DrawObjFull *) F2_D_0024B2C0);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x46;
            if (arg0->act[1] == 1) {
                func_005403E0(0x5B, 1);
            }
        }
        if (arg0->act[1] == 1) {
            var_a1 = (s16 *)(frame + 0x60);
            var_a0 = 8;
            var_a2 = FIELD(arg0->model, u8 *, 0x86C);
            do {
                var_a0 -= 1;
                temp_v0 = FIELD(var_a2, s32, 4);
                FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
                var_a2 = (u8 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, s32, 4) = temp_v0;
                var_a1 = (s16 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            v.x = FIELD(frame, f32, 0x90);
            v.y = FIELD(frame, f32, 0x94);
            v.z = FIELD(frame, f32, 0x98);
            func_005ADA40(&v.x, 2, F2_D_002492A4);
            func_001B79B0(arg0, 0xA, 0);
        }
        arg0->act[2] = 1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        *(D_0071A075 + (arg0->set * 0x60)) |= 1;
        if (F2_D_0071A0D4 == (u16)arg0->layers[0].frame) {
            arg0->rot[1] -= 0x8000;
            func_0018F7F0((f32 *)(FIELD(arg0->model, s32, 0x824) + 0x40));
        }
        F2_func_00701F10(arg0, 0xA, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 270.0f)) {
            F2_func_00702C10(arg0, 1, 0x64, 80.0f, -85.0f);
        }
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        if ((F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
            var_a0_2 = 8;
            arg0->act[2] = temp_a1 + 1;
            var_a1_2 = (s16 *)(frame + 0x20);
            var_a2_2 = FIELD(arg0->model, u8 *, 0x86C);
            do {
                var_a0_2 -= 1;
                temp_v0_2 = FIELD(var_a2_2, s32, 4);
                FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                FIELD(var_a1_2, s32, 4) = temp_v0_2;
                var_a1_2 = (s16 *)((u8 *)var_a1_2 + 8);
            } while (var_a0_2 > 0);
            v.x = FIELD(frame, f32, 0x50);
            v.y = FIELD(frame, f32, 0x54);
            v.z = FIELD(frame, f32, 0x58);
            func_005ADA40(&v.x, 2, F2_D_002492A4);
            func_001B79B0(arg0, 0xA, 0);
            func_005403E0(0x5B, 1);
        }
    default:
        arg0->unk54A |= 1;
        arg0->unkC37 = 0xFF;
        func_0055C030(arg0, 1.0f);
        break;
    }
}


s32 F2_func_00701F00(Thing *arg0) {
    return func_0060EF30(arg0);
}


void F2_func_00701F10(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    if ((u16)arg0->layers[0].frame != FIELD(((u8 *)F2_D_0071A0A4 + (arg1 * 6)), s16, 0)) {
        FIELD(F2_D_0024B2D0, s16, 0) = 0;
        while (FIELD(F2_D_0024B2D0, s16, 0) < (s32)arg0->anims->per) {
            arg0->layers[FIELD(F2_D_0024B2D0, s16, 0)].unk10[0xB] = FIELD((F2_D_00750000 + ((arg2 & 0xFF) * 5) + FIELD(F2_D_0024B2D0, s16, 0)), u8, 0);
            FIELD(F2_D_0024B2D0, s16, 0) += 1;
        }
        func_006030A0(arg0, (s16)((s16)(arg1)), (u32)(s32)fparg1, fparg0);
        func_0055C4E0(arg0);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


f32 F2_func_00701FE0(u8 *arg0) {
    f32 temp_f0;

    u8 *temp_v1;

    FIELD(arg0, s8, 0xD6B) = 0;
    FIELD(arg0, s16, 0xD6E) = 0;
    FIELD(arg0, s16, 0xC4C) = 0;
    FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    F2_func_007020D0(arg0);
    FIELD(arg0, s32, 0x1A8) = (s32)F2_D_00719FB0[FIELD(arg0, u16, 0xBD2)];
    FIELD(arg0, s32, 0x1D8) = (s32)F2_D_0071A060[FIELD(arg0, u16, 0xBD2)];
    temp_v1 = FIELD((F2_D_007350E4 + (FIELD(arg0, u16, 0xBD2) * 4)), u8 *, 0);
    FIELD(arg0, f32, 0xC8C) = (f32)FIELD(temp_v1, f32, 0);
    FIELD(arg0, f32, 0xC90) = (f32)FIELD(temp_v1, f32, 4);
    FIELD(arg0, f32, 0xC94) = (f32)FIELD(temp_v1, f32, 8);
    FIELD(arg0, f32, 0xC98) = (f32)FIELD(temp_v1, f32, 0xC);
    FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
    FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
    FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
    FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
    temp_f0 = FIELD(arg0, f32, 0x1B8);
    FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
    FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
    FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
    FIELD(arg0, f32, 0x1C8) = temp_f0;
    return temp_f0;
}


void F2_func_007020D0(u8 *arg0) {
    u8 temp_v0;

    if (F2_func_00701F00((Thing *) arg0) != 0) {
        if (((s8)(F2_func_007024A0((Thing *) arg0))) != -1) {
            F2_D_0024B2C8 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B2C8 < 8) {
                FIELD(arg0, s8, 8) = 1;
                FIELD(arg0, s8, 9) = 1;
                FIELD(arg0, s8, 0xA) = 0xFF;
                FIELD(arg0, s8, 0xB) = 0;
                return;
            }
            FIELD(arg0, s8, 8) = 2;
            FIELD(arg0, s8, 9) = 3;
            FIELD(arg0, s8, 0xA) = 0xFF;
            FIELD(arg0, s8, 0xB) = 0;
            return;
        }
        goto block_6;
    }
block_6:
    temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
    FIELD(F2_D_0024B2D0, s16, 0) = 0;
    F2_D_0024B2C8 = temp_v0;
    while (FIELD(F2_D_0024B2D0, s16, 0) < 4) {
        FIELD(((u8 *)(u8 *)arg0 + FIELD(F2_D_0024B2D0, s16, 0)), u8, 8) = (u8)FIELD((FIELD(F2_D_0024B2D0, s16, 0) + (F2_D_00750010 + (F2_D_0024B2C8 * 4))), u8, 0);
        FIELD(F2_D_0024B2D0, s16, 0) += 1;
    }
    FIELD(arg0, s8, 0xA) = 0xFF;
    FIELD(arg0, s16, 0xE) = (s16)F2_D_0024A598[func_001ADEF0(1) & 0xFFFF & 3];
    FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
}


void F2_func_00702220(u8 *arg0) {
    u8 temp_v0;

    temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
    FIELD(F2_D_0024B2D0, s16, 0) = 0;
    F2_D_0024B2C8 = temp_v0;
    while (FIELD(F2_D_0024B2D0, s16, 0) < 3) {
        FIELD(((u8 *)(u8 *)arg0 + FIELD(F2_D_0024B2D0, s16, 0)), u8, 8) = (u8)FIELD((FIELD(F2_D_0024B2D0, s16, 0) + (F2_D_00750050 + (F2_D_0024B2C8 * 4))), u8, 0);
        FIELD(F2_D_0024B2D0, s16, 0) += 1;
    }
    FIELD(arg0, s8, 0xA) = 0xFF;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, u8, 0xD6B) = (u8)FIELD((F2_D_00750053 + (F2_D_0024B2C8 * 4)), u8, 0);
    FIELD(arg0, s16, 0xE) = (s16)F2_D_0024A598[func_001ADEF0(1) & 0xFFFF & 3];
    FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
}


s32 F2_func_00702300(u8 *arg0) {
    s32 temp_s0;
    s32 temp_v1;

    s32 var_v0;

    if (!(FIELD(arg0, f32, 0xBEC) <= 200.0f)) {
        return 0;
    }
    if (!(F2_func_00701F00((Thing *) arg0) & 0xFF)) {
        return 0;
    }
    var_v0 = 1;
    if (FIELD(arg0, f32, 0xBEC) <= 150.0f) {
        var_v0 = 0;
    }
    temp_v1 = func_001ADEF0(1) & 0xFFFF;
    FIELD(F2_D_0024B2D0, s16, 0) = 0;
    temp_s0 = (var_v0 & 0xFF & 0xFF) << 6;
    F2_D_0024B2C8 = temp_v1 & 0xF;
    while (FIELD(F2_D_0024B2D0, s16, 0) < 3) {
        FIELD(((u8 *)(u8 *)arg0 + FIELD(F2_D_0024B2D0, s16, 0)), u8, 8) = (u8)FIELD((F2_D_00750090 + temp_s0 + (F2_D_0024B2C8 * 4) + FIELD(F2_D_0024B2D0, s16, 0)), u8, 0);
        FIELD(F2_D_0024B2D0, s16, 0) += 1;
    }
    FIELD(arg0, s8, 0xA) = 0xFF;
    if (FIELD(arg0, u8, 9) == 1) {
        F2_D_0024B2C8 = func_001ADEF0(1) & 0xFFFF & 0xF;
        if ((s32)F2_D_0024B2C8 < 4) {
            FIELD(arg0, u8, 9) = 2;
        }
    }
    FIELD(arg0, u8, 0xD6B) = (u8)FIELD(((F2_D_0024B2C8 * 4) + (F2_D_00750093 + temp_s0)), u8, 0);
    FIELD(arg0, s16, 0xE) = (s16)F2_D_0024A598[func_001ADEF0(1) & 0xFFFF & 3];
    FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
    FIELD(arg0, s16, 0x12) = func_006031E0(FIELD(arg0, u8, 0xCA4));
    return 1;
}


s8 F2_func_007024A0(Thing *arg0) {
    DrawObjFull *var_s0;

    var_s0 = D_00476DD0;
    arg0->rot[1] ^= -0x8000;
    arg0->unkC44[0] = FIELD(F2_D_0024B2C4, f32, 0x38);
    arg0->unkC44[1] = FIELD(F2_D_0024B2C4, f32, 0x3C);
    arg0->unkC44[2] = FIELD(F2_D_0024B2C4, f32, 0x40);
    FIELD(F2_D_0024B2D0, s16, 0) = 0;
loop_4:
    if (FIELD(F2_D_0024B2D0, s16, 0) >= 4) {
        arg0->rot[1] ^= -0x8000;
        return -1;
    }
    if (func_006035C0(arg0, var_s0, 0x1554, 500.0f, 0xE) != 0) {
        arg0->rot[1] ^= -0x8000;
        return (s8) *F2_D_0024B2D0;
    }
    var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
    FIELD(F2_D_0024B2D0, s16, 0) += 1;
    goto loop_4;
}


s32 F2_func_00702570(u8 *arg0) {
    s32 var_v0;

    u16 temp_v1;

    temp_v1 = FIELD(arg0, u16, 0x1F2);
    if (temp_v1 == FIELD(arg0, u16, 0x212)) {
        return 0;
    }
    if (((u32)(temp_v1 - 0x6E) < 2) || (var_v0 = 0, (temp_v1 == 0x70))) {
        var_v0 = 1;
    }
    return var_v0;
}


s64 F2_func_007025B0(u8 *arg0, u8 *arg1) {
    Vec3 v;
    s32 sp1C[0x10];         /* (what is known: its address is handed on) */

    s64 var_v0;

    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    v.y += 20.0f;
    if (FIELD(arg1, u8, 2) != 0) {
        var_v0 = (s64)func_00549860(&v.x, (const f32 *)((u8 *)(u8 *)arg1 + 0x38), 0x20FFFF, 0, sp1C) << 0x38;
    } else {
        var_v0 = (s64)func_00549860(&v.x, (const f32 *)((u8 *)(u8 *)arg1 + 0x38), 0x20FFFF, 0, sp1C) << 0x38;
    }
    return var_v0 >> 0x38;
}


s32 F2_func_00702650(s32 a0) {
    return F2_func_00702680((Thing *) a0, 40.0f) != 0;
}


s32 F2_func_00702680(Thing *arg0, f32 fparg0) {
    u8 frame[0x70];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;

    f32 var_f0;

    temp_f1 = arg0->pos[1];
    temp_f0 = FIELD(arg0, f32, 0xD24);
    if (!(temp_f0 <= temp_f1)) {
        var_f0 = temp_f0 - temp_f1;
    } else {
        var_f0 = temp_f1 - temp_f0;
    }
    if (!(var_f0 < 100.0f)) {
        return 1;
    }
    FIELD(frame, f32, 0x60) = fparg0;
    temp_f0_2 = 100.0f + arg0->pos[1];
    FIELD(frame, s32, 0x68) = 0;
    v.y = temp_f0_2;
    FIELD(frame, f32, 0x64) = temp_f0_2;
    func_006037B0(arg0, (f32 *)(frame + 0x60), &v2.x);
    v.x = arg0->pos[0] + v2.x;
    v.z = arg0->pos[2] + v2.z;
    if (func_00549860(&v.x, (f32 *) &arg0->pushA.unk2[0xE], 0x20FFFF, 0, (s32 *)(frame + 0x6C)) != 0) {
        return 1;
    }
    FIELD(frame, f32, 0x60) = -40.0f;
    func_006037B0(arg0, (f32 *)(frame + 0x60), &v2.x);
    v.x = arg0->pos[0] + v2.x;
    v.z = arg0->pos[2] + v2.z;
    return func_00549860(&v.x, (f32 *) &arg0->pushA.unk2[0xE], 0x20FFFF, 0, (s32 *)(frame + 0x6C)) & 0xFF;
}


void F2_func_007027C0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pull.time = 0xA;
        arg0->pull.step[0] /= (f32)arg0->pull.time;
        arg0->pull.step[1] /= (f32)arg0->pull.time;
        arg0->pull.step[2] /= (f32)arg0->pull.time;
        arg0->pull.turn = (s16)((s16)arg0->pull.turn / (s16)arg0->pull.time);
        F2_func_00701F10(arg0, 5, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pull.step), (const f32 *)((Vec3 *) arg0->pos));
        arg0->rot[1] += arg0->pull.turn;
        arg0->pull.time--;
        if (((s16)(arg0->pull.time)) <= 0) {
            arg0->pos[0] = arg0->pull.pos[0];
            arg0->pos[1] = arg0->pull.pos[1];
            arg0->pos[2] = arg0->pull.pos[2];
            arg0->rot[1] = arg0->pull.rot;
            arg0->act[0] = arg0->pull.act[0];
            arg0->act[1] = arg0->pull.act[1];
            arg0->act[2] = arg0->pull.act[2];
            arg0->act[3] = arg0->pull.act[3];
            arg0->unkC = arg0->pull.unkC;
            arg0->unkE = arg0->pull.unkE;
        }
        break;
    }
}


s32 F2_func_00702940(Thing *arg0) {
    u8 frame[0x40];
    s64 temp_s0;

    s64 temp_v0;

    func_00603260(arg0, arg0->unkC2A);
    F2_D_0024B2C0 = (s32)func_00605D80(arg0);
    arg0->unk11C = (DrawObjFull *) F2_D_0024B2C0;
    func_00346DE0(arg0, (u8 *) F2_D_0024B2C0, (Rot4 *)(frame + 0x38));
    arg0->unkB1F = ((u32)((arg0->rot[1] - FIELD(frame, Rot4, 0x38).v[1]) & 0xFFFF) >> 0xD) & 0xFFFF;
    arg0->unk10 = (s16)(8 / (s32)D_0023BF7C);
    temp_s0 = (s8)(func_0060F0C0(arg0, (DrawObjFull *) F2_D_0024B2C0, 0x3E8));
    D_006F74F0[arg0->pad140[1]](arg0, 0x29);
    func_006352F0((DrawObjFull *) F2_D_0024B2C0);
    temp_v0 = (s8)(temp_s0);
    switch (temp_v0) {
    default:
        switch (arg0->pad140[0]) {
        case 0:
        case 1:
            func_006057B0(arg0, arg0->unkC24);
            if (arg0->unkC94 & 0x20) {
                arg0->unkC36 = 0x58;
            }
            break;
        case 2:
            arg0->act[0] = 3;
            arg0->act[1] = 2;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            func_006057B0(arg0, arg0->unkC24);
            break;
        }
        if (F2_D_0071A128 == (u16)arg0->layers[0].frame) {
            if (!(arg0->layers[0].unk0 < 60.0f)) {
                arg0->rot[1] ^= -0x8000;
            }
        }
        break;
    case 2:
        arg0->act[0] = 3;
        arg0->act[1] = 3;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unkC2E = 0;
        arg0->unk32 = 0xFF;
        func_006057B0(arg0, arg0->unkC24);
        break;
    case 1:
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unk32 = 0xFF;
        if ((F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
            arg0->act[1] = 1;
        } else if (!(F2_func_00701F00(arg0) & 0xFF)) {
        } else {
            func_005403E0(0x72, 1);
        }
        break;
    }
    return 1;
}


void F2_func_00702B90(Thing *arg0) {
    if ((s8)arg0->padD2D[0xC] == 0) {
        FIELD(arg0, s16, 0xD2C) = 0;
        FIELD(arg0, s16, 0xD3E) = 0;
        return;
    }
    if (FIELD(arg0, s16, 0xD2C) != 0) {
        func_0055C480(arg0, (s32)arg0->unkD1C[9], (s16 *) &arg0->pushB.unk2[8]);
        func_0055C480(arg0, 4, (s16 *) &arg0->pushB.unk2[8]);
    }
    if (FIELD(arg0, s16, 0xD3E) != 0) {
        func_0055C480(arg0, (s32)arg0->padD2D[0xA], (s16 *) &arg0->unkD1C[0xA]);
    }
}


void F2_func_007031F0(Thing *arg0, s32 arg1) {
    u8 frame[0x50];
    f32 temp_f1;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_s0;
    s16 var_v0;
    u16 temp_v0_2;
    u16 temp_v1_2;
    u16 var_v0_2;
    u8 *temp_v0;

    u8 *temp_v1_3;

    F2_D_0024B2C4 = (s32)arg0->target;
    if (F2_D_0024B2C4 == 0) {
        FIELD(frame, s16, 0x44) = 0;
        FIELD(frame, s16, 0x42) = 0;
        FIELD(frame, u16, 0x40) = 0;
    } else if (FIELD(F2_D_0024B2C4, u8, 2) != 0) {
        if (func_00549860(arg0->pos, (const f32 *)(F2_D_0024B2C4 + 0x38), 0x4FFFF, 0, (s32 *)(frame + 0x4C)) == 1) {
            FIELD(frame, s16, 0x44) = 0;
            FIELD(frame, s16, 0x42) = 0;
            FIELD(frame, u16, 0x40) = 0;
        } else {
            goto block_8;
        }
    } else if (func_005797A0(arg0, FIELD(F2_D_0024B2C4, s8, 3)) != 0) {
        FIELD(frame, s16, 0x44) = 0;
        FIELD(frame, s16, 0x42) = 0;
        FIELD(frame, u16, 0x40) = 0;
    } else {
block_8:
        if (arg0->unkBF8[arg0->unkC26] < 0xFA) {
            FIELD(frame, s16, 0x44) = 0;
            FIELD(frame, s16, 0x42) = 0;
            FIELD(frame, u16, 0x40) = 0;
        } else {
            if ((arg0->act[0] == 0) || (arg0->act[0] == 3)) {
                FIELD(frame, s16, 0x44) = 0;
                FIELD(frame, s16, 0x42) = 0;
                FIELD(frame, u16, 0x40) = 0;
            } else {
                FIELD(F2_D_0024B2D0, s16, 0) = 0;
loop_14:
                if (!(arg1 & 0xFF)) {
                    temp_v1_2 = F2_D_007502C0[FIELD(F2_D_0024B2D0, s16, 0)];
                    if (temp_v1_2 != 0xFFFF) {
                        var_s0 = FIELD((F2_D_0071A0A0 + (temp_v1_2 * 6)), s16, 4);
                        goto block_17;
                    }
                    temp_v1_3 = FIELD(arg0->model, u8 *, 0x870);
                    temp_v0 = FIELD(FIELD(F2_D_0024B2C4, u8 *, 0x34), u8 *, 0x84C);
                    temp_f1 = FIELD(temp_v1_3, f32, 0x34);
                    FIELD(temp_v1_3, f32, 0x34) = (f32)FIELD(temp_v0, f32, 0x34);
                    FIELD(temp_v0, f32, 0x34) = temp_f1;
                    func_00346CD0((s16 *)((Rot4 *) (frame + 0x40)), (const f32 *)((u8 *)temp_v1_3 + 0x30), (const f32 *)((u8 *)temp_v0 + 0x30));
                    FIELD(frame, s16, 0x42) -= arg0->rot[1];
                    temp_v0_2 = (u16)FIELD(frame, s16, 0x42);
                    if ((s32)temp_v0_2 < 0x8000) {
                        if ((s32)temp_v0_2 >= 0x4001) {
                            FIELD(frame, s16, 0x42) = 0;
                            FIELD(frame, u16, 0x40) = 0;
                        } else {
                            var_v0 = 0x2800;
                            if ((s32)temp_v0_2 >= 0x2801) {
                                goto block_29;
                            }
                        }
                    } else if ((s32)temp_v0_2 < 0xC000) {
                        FIELD(frame, s16, 0x42) = 0;
                        FIELD(frame, u16, 0x40) = 0;
                    } else if ((s32)temp_v0_2 < 0xD800) {
                        var_v0 = -0x2800;
block_29:
                        FIELD(frame, s16, 0x42) = var_v0;
                    }
                    if ((s32)FIELD(frame, u16, 0x40) < 0x8000) {
                        if ((s32)FIELD(frame, u16, 0x40) >= 0x1801) {
                            var_v0_2 = 0x1800;
                            goto block_35;
                        }
                    } else if ((s32)FIELD(frame, u16, 0x40) < 0xEC00) {
                        var_v0_2 = -0x1400;
block_35:
                        FIELD(frame, u16, 0x40) = var_v0_2;
                    }
                } else {
block_17:
                    if (((s16)(var_s0)) == (u16)arg0->layers[0].frame) {
                        FIELD(frame, s16, 0x44) = 0;
                        FIELD(frame, s16, 0x42) = 0;
                        FIELD(frame, u16, 0x40) = 0;
                    } else {
                        FIELD(F2_D_0024B2D0, s16, 0) += 1;
                        goto loop_14;
                    }
                }
            }
        }
    }
    temp_v1_4 = FIELD(arg0, s16, 0xCF2);
    if (temp_v1_4 < FIELD(frame, s16, 0x42)) {
        FIELD(arg0, s16, 0xCF2) = (s16)(temp_v1_4 + 0x380);
        temp_v1_5 = FIELD(frame, s16, 0x42);
        if (FIELD(arg0, s16, 0xCF2) >= temp_v1_5) {
            FIELD(arg0, s16, 0xCF2) = temp_v1_5;
        }
    }
    temp_v1_6 = FIELD(arg0, s16, 0xCF2);
    if (FIELD(frame, s16, 0x42) < temp_v1_6) {
        FIELD(arg0, s16, 0xCF2) = (s16)(temp_v1_6 - 0x380);
        temp_v1_7 = FIELD(frame, s16, 0x42);
        if (temp_v1_7 >= FIELD(arg0, s16, 0xCF2)) {
            FIELD(arg0, s16, 0xCF2) = temp_v1_7;
        }
    }
    temp_v1_8 = FIELD(arg0, s16, 0xCF0);
    if (temp_v1_8 < (s16)FIELD(frame, u16, 0x40)) {
        FIELD(arg0, s16, 0xCF0) = (s16)(temp_v1_8 + 0x380);
        if (FIELD(arg0, s16, 0xCF0) >= (s16)FIELD(frame, u16, 0x40)) {
            FIELD(arg0, s16, 0xCF0) = (s16)FIELD(frame, u16, 0x40);
        }
    }
    temp_v1_9 = FIELD(arg0, s16, 0xCF0);
    if ((s16)FIELD(frame, u16, 0x40) < temp_v1_9) {
        FIELD(arg0, s16, 0xCF0) = (s16)(temp_v1_9 - 0x380);
        if ((s16)FIELD(frame, u16, 0x40) >= FIELD(arg0, s16, 0xCF0)) {
            FIELD(arg0, s16, 0xCF0) = (s16)FIELD(frame, u16, 0x40);
        }
    }
    FIELD(arg0, s16, 0xCF4) = 0;
    func_0055C480(arg0, 0x13, (s16 *) &arg0->padCD0[8]);
}









void F2_func_00703840(u8 *arg0) {
    FIELD(arg0, s8, 0xFEC) = 0;
    FIELD(arg0, s32, 0x1168) += 1;
    FIELD(arg0, s8, 0xFEE) = 0;
    FIELD(arg0, s8, 0xFEF) = 0;
}


void F2_func_00703AB0(Thing *arg0) {
    f32 temp_f0;
    s16 temp_v0_2;

    if ((arg0->def == 1) || (arg0->def == 3)) {
        F2_func_006FDE40(arg0);
        return;
    }
    if (arg0->scenario != FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0)) {
        arg0->act[0] = 9;
    }
    if (arg0->pos[0] == arg0->prevPos[0]) {
        if (arg0->pos[2] == arg0->prevPos[2]) {
            F2_D_0024B2D4 = 0;
        } else {
            goto block_9;
        }
    } else {
block_9:
        F2_D_0024B2D4 = 1;
    }
    arg0->visible = 1;
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unkC36 = 0;
    arg0->unkC37 = 1;
    arg0->unkC38 += 1;
    arg0->unkC94 &= ~0x201;
    arg0->unk32 = 0;
    arg0->unkBA5 = 0;
    F2_D_0024B2D8 = 0;
    arg0->unkC82 = 0;
    arg0->padC2D_ = 1;
    FIELD(arg0, s32, 0x4EC) = 0;
    FIELD(arg0, s32, 0x4E8) = 0;
    FIELD(arg0, s32, 0x4E4) = 0;
    if (arg0->act[0] != 4) {
        if ((((((s32)D_00306590.unk1A >= 0x15) && ((s32)D_00306590.unk1A < 0x18)) ? 1 : 0) == 0) && (F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
            arg0->unk13F = 1;
            FIELD(arg0, s32, 0x138) = (s32)(arg0->hp + 1);
        }
    }
    F2_D_0024B2EC = (s32)arg0->target;
    if (arg0->target != NULL) {
        if ((F2_D_0024B2EC != 0) && (FIELD(F2_D_0024B2EC, s8, 0) != 0) && (FIELD(F2_D_0024B2EC, s8, 1) == 1)) {
            switch (FIELD(F2_D_0024B2EC, u8, 2)) {
            case 0:
                arg0->unkBD4 = func_00579440(arg0, FIELD(F2_D_0024B2EC, s8, 3));
                break;
            case 2:
                F2_D_0024B2E4 = arg0->pos[0] - FIELD(F2_D_0024B2EC, f32, 0x38);
                temp_f0 = arg0->pos[2] - FIELD(F2_D_0024B2EC, f32, 0x40);
                F2_D_0024B2E0 = temp_f0;
                arg0->unkBD4 = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
                break;
            }
        } else {
            arg0->target = NULL;
        }
    }
    if ((arg0->act[0] != 3) && (arg0->act[0] != 4)) {
        func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0);
    }
    if ((arg0->act[0] != 4) && (arg0->unk13F != 0)) {
        F2_func_00708FE0(arg0);
    }
    if (arg0->act[0] != 3) {
        func_0060EB00(arg0);
    }
    if (arg0->act[0] != 0) {
        func_00576A70(arg0, 0);
    }
    ((s16 (*)(Thing *)) F2_D_00750110[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        if (F2_D_0024B2D8 != 0) {
            func_0060DD80(arg0);
        } else {
            func_0062CA30(arg0);
        }
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    F2_func_007092A0(arg0, 0);
    temp_v0_2 = FIELD(arg0, s16, 0xD60);
    if (temp_v0_2 != 0) {
        FIELD(arg0, s16, 0xD60) = (s16)(temp_v0_2 - 1);
    }
    func_006031B0(arg0);
    F2_func_00709220(arg0);
    switch (arg0->unkC37) {
    case 1:
        F2_D_0048FE7C |= 0x40;
        F2_D_0048FE7C &= ~0x80;
        break;
    case 0xFF:
        F2_D_0048FE7C &= ~0x40;
        F2_D_0048FE7C |= 0x80;
        break;
    }
    if ((arg0->unkBA4 == 5) || (arg0->unkBA4 == 3)) {
        arg0->unkC94 |= 0x201;
    }
    arg0->unkBAC[8] = (u8)arg0->unkC36;
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_00703ED0(u8 *arg0) {
    FIELD(arg0, s8, 0xC4A) = 0;
    ((s16 (*)(u8 *)) F2_D_0024A5A8[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00703EF0(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 temp_a0;
    u8 temp_v1;

    u8 *temp_a1;

    arg0->unkBAC[9] = 5;
    temp_v1 = arg0->unkBA4;
    temp_a0 = func_0060DFA0(arg0) & 0xFF;
    if ((temp_v1 != 3) && (temp_v1 != 5)) {
        temp_v0 = &D_00476DD0[temp_a0 & 0xFF];
        F2_D_0024B2EC = (s32)temp_v0;
        arg0->target = temp_v0;
    } else {
        F2_D_0024B2EC = 0;
        arg0->target = NULL;
    }
    arg0->unkD1C[9] = 0;
    arg0->unkC94 = 0;
    arg0->unkC37 = 0;
    arg0->unkBDA = 0x5B0;
    arg0->unkBDC = 0xB60;
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->visible = 1;
    arg0->shadow = 1;
    if ((arg0->hp <= 0) && (D_00306590.unk1C == FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0))) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 2;
        arg0->act[3] = 0;
        arg0->unk54A |= 4;
        arg0->unk32 = 0xFF;
        arg0->parts[0x21] |= 1;
        arg0->unkC94 |= 0x201;
        F2_func_00708360(arg0, 0xA, 0, 328.0f, 10.0f);
        func_0055C4B0(arg0);
        return;
    }
    FIELD(arg0, s16, 0xD60) = 0;
    FIELD(arg0, f32, 0xBF0) = (f32)F2_D_007501C0[arg0->unk5];
    switch (arg0->unkC2B) {
    default:
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        break;
    case 1:
        arg0->act[0] = 8;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 2:
        arg0->act[0] = 9;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 3:
        arg0->act[0] = 0xB;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->visible = 0;
        arg0->shadow = 0;
        break;
    case 4:
        arg0->act[0] = 0xB;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
        break;
    case 5:
        arg0->act[0] = 0xB;
        arg0->act[1] = 1;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
        break;
    }
    F2_func_00708360(arg0, 0, 0, 0.0f, 0.0f);
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    arg0->unkD55 = 0;
    arg0->unkC9B = 0;
    arg0->unkC9A = 0;
    arg0->unkC26 = 0;
    arg0->maxHp = arg0->hp;
    F2_D_0024B2F8 = 0;
    while (F2_D_0024B2F8 < (s32)arg0->anims->per) {
        arg0->layers[F2_D_0024B2F8].unk10[0xB] = 0;
        F2_D_0024B2F8 += 1;
    }
    arg0->unkD1C[9] = 8;
    arg0->padD2D[0xA] = 0xC;
    arg0->unk1A8 = (u8 *) F2_D_00719FB0[arg0->def];
    arg0->unk1D8 = (u8 *) F2_D_0071A060[arg0->def];
    temp_a1 = FIELD((F2_D_007350E4 + (arg0->def * 4)), u8 *, 0);
    arg0->unkC70.v[0] = FIELD(temp_a1, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_a1, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_a1, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_a1, f32, 0xC);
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
    arg0->unk551 = 0xE;
    arg0->unk552 = 0xE;
}


void F2_func_007043D0(u8 *arg0) {
    FIELD(arg0, s8, 0xC4A) = 0;
    ((s16 (*)(u8 *)) F2_D_0024A5B8[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_007043F0(Thing *arg0) {
    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    arg0->unkC37 = 0;
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            arg0->visible = 1;
            arg0->shadow = 1;
            arg0->unkC2B = 0;
            FIELD(arg0, f32, 0xD58) = -2.0f;
            arg0->unkD0 = -3.0f;
            F2_func_00708360(arg0, 0x18, 0, 0.0f, 0.0f);
            func_0055C4B0(arg0);
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            arg0->unkC2B = 0;
            func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
            func_00576690(arg0, 0x5A);
        }
        break;
    case 1:
        arg0->pos[1] += FIELD(arg0, f32, 0xD58);
        FIELD(arg0, f32, 0xD58) += arg0->unkD0;
        if (arg0->pos[1] <= arg0->unk170) {
            arg0->act[2] += 1;
            arg0->pos[1] = arg0->unk170;
            arg0->parts[0x21] |= 1;
            F2_func_00708360(arg0, 0x19, 0, 0.0f, 0.0f);
            func_0055C4B0(arg0);
            func_0058EC30(2.0f, 0, 0, (s16)((s16)((0x1E / (s32)D_0023BF7C))));
            F2_func_005B27E0(0x81, arg0->mtx, NULL, 0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->unkC37 = 1;
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00704610(Thing *arg0) {
    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    if (arg0->act[2] == 0 || arg0->act[2] == 0xFF) {
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            arg0->unkC2B = 0;
            F2_func_00708430(arg0);
        }
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_007046A0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 0xF;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xC55) = 0;
}


void F2_func_007046C0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00750140[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_007046E0(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 temp_v1;
    s16 var_v1;
    s32 var_s0;

    u8 temp_a0;

    if ((FIELD(arg0, u8, 0xD6B) == 0) && (func_00604000(arg0, 0xFA) != 0)) {
        if (F2_func_00704D90(arg0, 0x8000, 150.0f) != 0) {
            F2_func_00708780(arg0);
            return;
        }
        F2_func_007086A0((u8 *)arg0);
        return;
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0xFF:
        arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, arg0->unkB9D, arg0->rot[1]);
        if ((u16)arg0->layers[0].frame != F2_D_0071A0B6) {
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        }
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        FIELD(arg0, s16, 0xD66) = 0;
        arg0->unkE = F2_D_0024A5D8[func_001ADEF0(1) & 0xFFFF & 3];
        arg0->unkE = (s16)((s16)arg0->unkE / (s32)D_0023BF7C);
        arg0->unkC36 = 0x3B;
        break;
    case 0:
        arg0->act[2] = temp_a0 + 1;
        FIELD(arg0, s16, 0xD66) = 0;
        arg0->unkE += (s16)((0x78 / (s32)D_0023BF7C));
        if ((u16)arg0->layers[0].frame != 0x6E) {
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        }
    default:
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            F2_func_00708430(arg0);
        }
        break;
    case 1:
        var_s0 = 0;
        if (((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
            F2_func_00708360(arg0, 3, 0, arg0->layers[0].unk0, 10.0f);
            var_s0 = 1;
        }
        F2_D_0024B2E4 = arg0->unkC44[0] - arg0->pos[0];
        temp_f0 = arg0->unkC44[2] - arg0->pos[2];
        F2_D_0024B2E0 = temp_f0;
        temp_f0_2 = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
        F2_D_0024B2DC = temp_f0_2;
        if (temp_f0_2 <= 40.0f) {
            arg0->unkC9A = (s8)arg0->unkC9B;
            arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, arg0->unkB9D, arg0->rot[1]);
            arg0->unkC36 = 0x44;
        }
        if ((s8)arg0->padC83 != 0) {
            var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0xE38, 0);
        } else {
            var_v1 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v1;
        if (!(var_s0 & 0xFF)) {
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        }
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00704A70(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 1;
        F2_func_00708360(arg0, 8, 0, 0.0f, 10.0f);
        arg0->unkC36 = 0x3C;
        break;
    case 0:
        arg0->act[2] = 1;
        F2_func_00708360(arg0, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = 1;
        }
        break;
    case 2:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 4) {
            arg0->act[2] += 1;
            arg0->rot[1] ^= -0x8000;
            F2_func_00708360(arg0, 9, 0, 4.0f, 0.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        }
        break;
    case 4:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00704C20(Thing *arg0) {
    u16 temp_v1;
    u32 var_a0;

    switch (arg0->act[2]) {
    case 0:
    case 0xFF:
        arg0->act[2] = 1;
        temp_v1 = (u16)arg0->rot[1];
        var_a0 = func_00346C50(arg0->pos, arg0->unkC44) & 0xFFFF;
        if (var_a0 < temp_v1) {
            var_a0 += 0x10000;
        }
        if ((u32)(var_a0 - temp_v1) >= 0x8001) {
            arg0->unk9A = -(D_0023BF7C * 0xB6);
            F2_func_00708360(arg0, 6, 0, 0.0f, 10.0f);
            return;
        }
        arg0->unk9A = D_0023BF7C * 0xB6;
        F2_func_00708360(arg0, 7, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->rot[1] += arg0->unk9A;
        if (func_006055F0(arg0, arg0->unkC44, 0x71C) != 0) {
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            if ((u16)arg0->layers[0].frame != 0x6E) {
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}


s32 F2_func_00704D90(Thing *arg0, s32 arg1, f32 fparg0) {
    s32 temp_s0;

    if (!(F2_func_00708350(arg0) & 0xFF)) {
        return 0;
    }
    if (F2_D_0024B2EC == 0) {
        return 0;
    }
    if (!(arg0->unkBD4 < fparg0)) {
        return 0;
    }
    temp_s0 = ((s8)(func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2EC, arg1, fparg0, 0xE))) & 0xFFFF;
    if (temp_s0 & 0x8000) {
        if (((s16)FIELD(F2_D_0024B2EC, s16, 0x542) / 3) >= FIELD(F2_D_0024B2EC, s16, 0x540)) {
            F2_D_0024B2F0 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B2F0 < (s32)(u8)arg0->unkC36) {
                return 0xFFFF;
            }
            return temp_s0;
        }
        return temp_s0;
    }
    return 0;
}


void F2_func_00704EA0(Thing *arg0) {
    if ((FIELD(arg0, u8, 0xD6B) == 0) && (func_00604000(arg0, 0xFA) != 0)) {
        if (F2_func_00704D90(arg0, 0x8000, 150.0f) != 0) {
            F2_func_00708780(arg0);
            return;
        }
        F2_func_007086A0((u8 *)arg0);
        return;
    }
    ((s16 (*)(Thing *)) F2_D_00750150[arg0->act[1]])(arg0);
}


void F2_func_00704F40(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 1;
        F2_func_00708360(arg0, (s64)arg0->act[1], 0, 0.0f, 20.0f);
        arg0->unkC36 = 0x3D;
        break;
    case 0:
        arg0->act[2] = 1;
        F2_func_00708360(arg0, (s64)arg0->act[1], 0, 0.0f, 20.0f);
        break;
    case 1:
        F2_D_0024B2F4 = func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            if (F2_D_0024B2F4 != 0) {
                F2_func_00708430(arg0);
                return;
            }
            arg0->act[2] += 1;
        }
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00705060(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00750170[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00705080(Thing *arg0) {
    f32 var_f1;
    u8 temp_v1_3;

    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        arg0->act[3] = 0;
        F2_func_00708360(arg0, arg0->act[1] + 0xC, 0, 0.0f, 10.0f);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        break;
    case 1:
        if (func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0)) != 0) {
            FIELD(arg0, s16, 0xD60) = 0;
            switch (arg0->act[1]) {
            case 1:
            case 2:
                FIELD(arg0, s16, 0xD60) = (s16)(0x28 / (s32)D_0023BF7C);
            default:
                F2_func_00708430(arg0);
                break;
            case 4:
                arg0->act[2] += 1;
                arg0->unkC = (s16)(2 / (s32)D_0023BF7C);
                arg0->rot[1] ^= -0x8000;
                F2_func_00708360(arg0, 0, 0, 0.0f, 0.0f);
                break;
            }
        }
        break;
    case 2:
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0));
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
    if (F2_D_0024B2EC != 0) {
        switch (arg0->act[3]) {
        case 0:
            temp_v1_3 = F2_D_0024A5C0[arg0->act[1]];
            if ((s32)temp_v1_3 >= 0) {
                var_f1 = (f32)temp_v1_3;
            } else {
                var_f1 = 2.0f * (f32)((temp_v1_3 >> 1) | (temp_v1_3 & 1));
            }
            if (!(arg0->layers[0].unk0 < var_f1)) {
                if (func_006055F0(arg0, (const f32 *)(F2_D_0024B2EC + 0x38), 0x1554) == 0) {
                    arg0->act[3] = 1;
                    F2_func_00705530((u8 *)arg0, (u8 *)(F2_D_0024B2EC + 0x38), (s64)F2_D_007501E0[arg0->act[1]]);
                    return;
                }
                arg0->act[3] = 0x63;
                return;
            }
            break;
        case 1:
            if (func_006055F0(arg0, (const f32 *)(F2_D_0024B2EC + 0x38), (u32)F2_D_007501D0[arg0->act[1]]) != 0) {
                arg0->act[3] += 1;
                return;
            }
            if (F2_func_00705410((u8 *)arg0) != 0) {
                arg0->rot[1] += arg0->unk9A;
            }
            break;
        }
    }
}


void F2_func_00705370(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x3C;
    case 0:
        F2_func_00708360(arg0, 0x1B, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        arg0->act[2] = 1;
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


s32 F2_func_00705410(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;

    switch (FIELD(arg0, u16, 0x1F2)) {
    case 0x82:
        temp_f1 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1 < 0.0f) && (temp_f1 <= 28.0f)) {
            return 1;
        }
    default:
        return 0;
    case 0xC8:
        temp_f1_2 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1_2 < 26.0f) && (temp_f1_2 <= 40.0f)) {
            return 1;
        }
        return 0;
    case 0xC9:
        temp_f1_3 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1_3 < 120.0f) && (temp_f1_3 <= 148.0f)) {
            return 1;
        }
        return 0;
    case 0xCA:
        temp_f1_4 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f1_4 < 134.0f) && (temp_f1_4 <= 150.0f)) {
            return 1;
        }
        return 0;
    }
}


void F2_func_00705530(u8 *arg0, u8 *arg1, s64 arg2) {
    u8 frame[0x40];
    u16 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a2;
    u32 var_a2;

    u32 var_v1;

    FIELD((frame + 0x30), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x30), f32, 4) = (f32)FIELD(arg1, f32, 4);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(arg1, f32, 8);
    temp_a0 = FIELD(arg0, u16, 0x92);
    var_a2 = func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x30)) & 0xFFFF;
    if (var_a2 < temp_a0) {
        var_a2 += 0x10000;
    }
    temp_a2 = var_a2 - temp_a0;
    if (temp_a2 >= 0x8001) {
        temp_a0_2 = ((s16)(arg2)) * D_0023BF7C;
        var_v1 = (u32)(temp_a2 - 0x8000) / temp_a0_2;
        FIELD(arg0, s16, 0x9A) = (s16) -(s16)temp_a0_2;
    } else {
        temp_a0_3 = ((s16)(arg2)) * D_0023BF7C;
        FIELD(arg0, s16, 0x9A) = (s16)temp_a0_3;
        var_v1 = temp_a2 / temp_a0_3;
    }
    FIELD(arg0, s16, 0xC) = (s16)var_v1;
}


void F2_func_00705610(Thing *arg0) {
    u16 temp_v1;

    F2_D_0024B2EC = (s32)arg0->target;
    if (arg0->target == NULL) {
        F2_func_00708430(arg0);
        return;
    }
    if (F2_func_00708350(arg0) != 0) {
        temp_v1 = (u16)arg0->layers[0].frame;
        if ((temp_v1 != F2_D_0071A140) && (temp_v1 != F2_D_0071A146) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2EC, 0x4718, 100.0f, 0xE) != 0)) {
            F2_func_00708780(arg0);
            return;
        }
    }
    ((s16 (*)(Thing *)) F2_D_00750160[arg0->act[1]])(arg0);
}


void F2_func_007056D0(Thing *arg0) {
    f32 temp_f0;

    s16 var_v0;

    if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
        F2_func_00708430(arg0);
        return;
    }
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->act[2] = 1;
        FIELD(arg0, s16, 0xD66) = 0;
        if (F2_D_0071A0BC != (u16)arg0->layers[0].frame) {
            F2_func_00708360(arg0, 4, 0, 0.0f, 10.0f);
        }
    default:
block_19:
        if (F2_func_00708A50(arg0, (u8 *) F2_D_0024B2EC) != 0) {
            F2_D_0024B2E4 = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            F2_D_0024B2E0 = temp_f0;
            F2_D_0024B2DC = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
            if (arg0->padD56[0] != 0) {
                arg0->unkE--;
                if (((s16)(arg0->unkE)) <= 0) {
                    goto block_23;
                }
            } else {
block_23:
                F2_D_0024B2DC = 0.0f;
            }
            if (F2_D_0024B2DC <= 40.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)(F2_D_0024B2EC + 0x38), arg0->pos);
                arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            arg0->padD56[0] = 1;
        } else {
            arg0->padD56[0] = 0;
            arg0->unkC44[0] = FIELD(F2_D_0024B2EC, f32, 0x38);
            arg0->unkC44[2] = FIELD(F2_D_0024B2EC, f32, 0x40);
        }
        if ((s8)arg0->padC83 != 0) {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v0 = arg0->rot[1] + func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v0;
        if (F2_func_00705AA0((u8 *)arg0) != 0) {
            if ((arg0->unkBD4 < 100.0f) && (func_006055F0(arg0, (const f32 *)(F2_D_0024B2EC + 0x38), 0x5550) != 0)) {
                arg0->act[2] = 2;
                F2_func_00708360(arg0, 0, 0, 0.0f, 10.0f);
                func_0055C4E0(arg0);
                return;
            }
            goto block_36;
        }
block_36:
        if (F2_func_00708350(arg0) != 0) {
            if (!(arg0->unkBD4 < 300.0f)) {
                FIELD(arg0, s16, 0xD62) += 1;
                if (FIELD(arg0, s16, 0xD62) >= 0x3C) {
                    arg0->act[0] = 6;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0xFF;
                    arg0->act[3] = 0;
                    return;
                }
            }
        } else {
            FIELD(arg0, s16, 0xD62) = 0;
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if (((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
            F2_func_00708360(arg0, 4, 0, arg0->layers[0].unk0, 10.0f);
        }
        if (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2EC, 0x4718, 100.0f, 0xE) != 0) {
            F2_func_00708780(arg0);
            return;
        }
        goto block_19;
    case 2:
        func_0055C030(arg0, 1.0f);
        if (F2_func_00705B40((u8 *)arg0) != 0) {
            arg0->act[2] = 0;
        }
        break;
    }
}


s32 F2_func_00705AA0(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B2EC, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        if (FIELD(arg0, u8, 0xC4A) == 0) {
            return 1;
        }
        return 0;
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B2EC, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B2EC, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B2EC, u8, 0x54B) == 0xA) || (temp_a0 & 8)) {
                goto block_7;
            }
            return 0;
        }
        return 1;
    }
block_7:
    return 1;
}


u8 F2_func_00705B40(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B2EC, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        return FIELD(arg0, u8, 0xC4A);
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B2EC, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B2EC, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B2EC, u8, 0x54B) != 0xA) && !(temp_a0 & 8)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}


void F2_func_00705BD0(Thing *arg0) {
    f32 temp_f0;

    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->act[2] = 1;
        FIELD(arg0, s16, 0xD66) = 0;
        FIELD(arg0, s16, 0xD62) = 0;
        if (F2_D_0071A140 != (u16)arg0->layers[0].frame) {
            F2_func_00708360(arg0, 0x1A, 0, 0.0f, 10.0f);
        }
        func_001B79B0(arg0, 0x33, 0);
    default:
block_20:
        if (F2_func_00708A50(arg0, (u8 *) F2_D_0024B2EC) != 0) {
            F2_D_0024B2E4 = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            F2_D_0024B2E0 = temp_f0;
            F2_D_0024B2DC = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
            if (arg0->padD56[0] != 0) {
                arg0->unkE--;
                if (((s16)(arg0->unkE)) <= 0) {
                    goto block_24;
                }
            } else {
block_24:
                F2_D_0024B2DC = 0.0f;
            }
            if (F2_D_0024B2DC <= 40.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)(F2_D_0024B2EC + 0x38), arg0->pos);
                arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            }
            arg0->padD56[0] = 1;
        } else {
            arg0->padD56[0] = 0;
            arg0->unkC44[0] = FIELD(F2_D_0024B2EC, f32, 0x38);
            arg0->unkC44[2] = FIELD(F2_D_0024B2EC, f32, 0x40);
        }
        arg0->rot[1] += func_00605690(arg0, arg0->unkC44, (s32)arg0->unkBDC, 0x6AA4, 1);
        if ((F2_func_00705AA0((u8 *)arg0) != 0) && (arg0->unkBD4 < 100.0f) && (func_006055F0(arg0, (const f32 *)(F2_D_0024B2EC + 0x38), 0x5550) != 0)) {
            F2_func_00708430(arg0);
            return;
        }
        FIELD(arg0, s16, 0xD62) += 1;
        break;
    case 1:
        if ((func_0060EF30(arg0) != 0) && (FIELD(arg0, s16, 0xD62) >= 0xA) && (!(func_00604000(arg0, 0xFA) & 0xFF) || (((s8)(func_006055F0(arg0, arg0->unkC44, 0x9C68))) == 0))) {
            arg0->act[2] = 2;
            arg0->parts[0x21] |= 1;
            F2_func_00708360(arg0, 0x1B, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
            return;
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if ((F2_func_00708350(arg0) != 0) && (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2EC, 0x4718, 100.0f, 0xE) != 0)) {
            arg0->act[0] = 2;
            arg0->act[1] = 5;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        goto block_20;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00705F50(Thing *arg0) {
    arg0->padC2D_ = 0;
    if (((arg0->act[1] != 3) || (arg0->act[1] != 6)) && (func_00604000(arg0, 0xFA) != 0)) {
        if (F2_func_00704D90(arg0, 0x8000, 150.0f) != 0) {
            F2_func_00708780(arg0);
            return;
        }
        F2_func_007086A0((u8 *)arg0);
        return;
    }
    ((s16 (*)(Thing *)) F2_D_00750190[arg0->act[1]])(arg0);
    F2_func_00708F90(arg0);
}


void F2_func_00706010(Thing *arg0) {
    s32 temp_s1;
    u8 var_v0_2;

    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x47;
    case 0:
        arg0->padD56[0] = 0;
        FIELD(arg0, s16, 0xD66) = 0;
        if (func_00551550(arg0->unkAD0, arg0, (f32 *) &arg0->pushA.unk2[0xE], &arg0->unkAC8, 0) != 0) {
            temp_s1 = (((s32)arg0->unkAD0 >= 0x10) ? 3 : 0) & 0xFF;
            if (!(F2_func_00708B20(arg0, 40.0f) & 0xFF)) {
                var_v0_2 = (temp_s1 & 0xFF) + 2;
            } else {
                var_v0_2 = (temp_s1 & 0xFF) + 1;
            }
            arg0->act[1] = var_v0_2;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            if ((u16)arg0->layers[0].frame == 0x6E) {
                func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
                return;
            }
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        } else {
        }
        break;
    }
}


void F2_func_00706140(s32 arg0) {
    f32 temp_f0;
    s16 temp_v0;

    s16 var_v1;

    if (F2_func_00708AF0(arg0) == 0) {
        FIELD(arg0, u8, 9) = (u8)(FIELD(arg0, u8, 9) + 1);
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
    } else {
        F2_D_0024B2E4 = FIELD(arg0, f32, 0xC60) - FIELD(arg0, f32, 0x38);
        temp_f0 = FIELD(arg0, f32, 0xC68) - FIELD(arg0, f32, 0x40);
        F2_D_0024B2E0 = temp_f0;
        FIELD(arg0, f32, 0xBEC) = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
        if (FIELD(arg0, u8, 0xD6E) != 0) {
            temp_v0 = FIELD(arg0, s16, 0xE) - 1;
            FIELD(arg0, s16, 0xE) = temp_v0;
            if (((s16)(temp_v0)) <= 0) {
                goto block_5;
            }
        } else {
block_5:
            FIELD(arg0, f32, 0xBEC) = 0.0f;
        }
        if (FIELD(arg0, f32, 0xBEC) <= 40.0f) {
            FIELD(arg0, u8, 0xCB6) = (u8)FIELD(arg0, u8, 0xCB7);
            FIELD(arg0, u8, 0xCB7) = func_00602A20((f32 *)(arg0 + 0xC60), (f32 *)(arg0 + 0xD20), (f32 *)(arg0 + 0x38));
            FIELD(arg0, s16, 0xE) = (s16)(0x258 / (s32)D_0023BF7C);
        }
        FIELD(arg0, u8, 0xD6E) = 1;
    }
    func_0055C030((Thing *) arg0, *D_006F4DC0[FIELD(arg0, u8, 0xBB9)]);
    if (FIELD(arg0, s8, 0xC9F) != 0) {
        var_v1 = FIELD(arg0, s16, 0x92) + func_00605690((Thing *) arg0, (f32 *)(arg0 + 0xC60), (s32)FIELD(arg0, s16, 0xBF8), 0xE38, 0);
    } else {
        var_v1 = FIELD(arg0, s16, 0x92) + func_00605690((Thing *) arg0, (f32 *)(arg0 + 0xC60), (s32)FIELD(arg0, s16, 0xBF6), 0x6AA4, FIELD(arg0, s8, 0xCA0));
    }
    FIELD(arg0, s16, 0x92) = var_v1;
}


void F2_func_007062D0(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f1;
    s16 var_v0;
    s16 var_v1;
    s16 var_v1_2;
    s64 temp_s1;
    u16 temp_v1_3;
    u16 var_a0_2;
    u16 var_a2;
    u32 temp_v1;
    u32 var_a0;

    u32 var_a0_3;

    F2_D_0024B2E4 = FIELD(arg0, f32, 0xD20) - arg0->pos[0];
    temp_f0 = FIELD(arg0, f32, 0xD28) - arg0->pos[2];
    F2_D_0024B2E0 = temp_f0;
    F2_D_0024B2DC = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
    switch (arg0->act[2]) {
    case 0:
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 3;
            return;
        }
        if (F2_D_0024B2DC < 130.0f) {
            switch ((F2_func_007079F0(arg0) & 0xFF)) {
            case 0:
                arg0->act[2] = 2;
                var_a2 = FIELD(arg0, u16, 0xAC8);
                var_a0 = (var_a2 - (u16)arg0->rot[1]) & 0xFFFF;
                if (var_a0 >= 0x8001) {
                    var_a0 = 0x10000 - var_a0;
                }
                temp_v1 = D_0023BF7C * 0xB6;
                arg0->unkC = (s16)(var_a0 / temp_v1);
                if (var_a2 < (u16)arg0->rot[1]) {
                    var_a2 += 0x10000;
                }
                if ((u32)(var_a2 - (u16)arg0->rot[1]) >= 0x8001) {
                    arg0->unk9A = -(s16)temp_v1;
                    F2_func_00708360(arg0, 6, 0, 0.0f, 10.0f);
                } else {
                    arg0->unk9A = (s16)temp_v1;
                    F2_func_00708360(arg0, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                arg0->act[2] = 3;
                if (!(F2_func_00708A10(arg0) & 0xFF)) {
                    F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                arg0->act[2] = 4;
                var_a0_2 = FIELD(arg0, u16, 0xAC8);
                if (var_a0_2 < (u16)arg0->rot[1]) {
                    var_a0_2 += 0x10000;
                }
                if ((u32)(var_a0_2 - (u16)arg0->rot[1]) >= 0x8001) {
                    var_v0 = -(D_0023BF7C * 0xB6);
                } else {
                    var_v0 = D_0023BF7C * 0xB6;
                }
                arg0->unk9A = var_v0;
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
                break;
            }
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4) != 0) {
            arg0->act[2] = 3;
            if (!(F2_func_00708A10(arg0) & 0xFF)) {
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
            }
        default:
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        arg0->act[2] = 1;
        temp_v1_3 = (u16)arg0->rot[1];
        var_a0_3 = func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[0xE]) & 0xFFFF;
        if (var_a0_3 < temp_v1_3) {
            var_a0_3 += 0x10000;
        }
        if ((u32)(var_a0_3 - temp_v1_3) >= 0x8001) {
            arg0->unk9A = -(D_0023BF7C * 0xB6);
            F2_func_00708360(arg0, 6, 0, 0.0f, 10.0f);
        } else {
            arg0->unk9A = D_0023BF7C * 0xB6;
            F2_func_00708360(arg0, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x71C) != 0) {
            arg0->act[2] = 3;
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 3;
            arg0->rot[1] = (s16)arg0->unkAC8;
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if (((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
            F2_func_00708360(arg0, 3, 0, arg0->layers[0].unk0, 10.0f);
        }
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 3;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return;
        }
        if (F2_D_0024B2DC <= 250.0f) {
            arg0->act[2] += 1;
            arg0->unk96 = arg0->rot[1];
            temp_f12 = F2_D_0024B2DC - 40.0f;
            temp_s1 = (s16)((arg0->unkAC8 - arg0->rot[1]));
            F2_D_0024B2DC = temp_f12;
            temp_f0_2 = (f32)((double)temp_f12 / 0.95);
            if ((s32)D_0023BF7C >= 0) {
                var_f1 = (f32)D_0023BF7C;
            } else {
                var_f1 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            arg0->unk9A = (s16)(s32)((f32)temp_s1 / (temp_f0_2 / var_f1));
        }
        if ((s8)arg0->padC83 != 0) {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v1;
        break;
    case 4:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        F2_D_0024B2D8 = 1;
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 3;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        arg0->rot[1] += arg0->unk9A;
        arg0->unkBD8 = func_00346C50((f32 *) &arg0->pushA.unk2[0xE], arg0->pos);
        if ((s8)arg0->padC83 != 0) {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDC, 0xE38, 0, (s64)arg0->unk96);
        } else {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDA, 0x6AA4, (s64)arg0->unkC84, (s64)arg0->unk96);
        }
        arg0->unk96 = var_v1_2;
        break;
    }
}


void F2_func_00706A10(Thing *arg0) {
    u8 frame[0x60];
    s32 *var_a0;
    s32 *var_a1_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 *var_a0_2;

    u8 *var_a1;

    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->padC2D_ = 0;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x3C;
    case 0:
        if ((arg0->unkAB9 == 0x1A) || (arg0->unkAB9 == 0x29)) {
            switch (func_00551C20((s32)arg0->unkAD0)) {
            case 1:
            case 6:
                arg0->act[2] = 3;
                arg0->act[3] = 0;
                F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
                func_0055C4B0(arg0);
                func_00683590(arg0, arg0->unkAD0);
                break;
            case 5:
                if (*F2_D_0071A0A4 != (u16)arg0->layers[0].frame) {
                    F2_func_00708360(arg0, 0, 0, 0.0f, 20.0f);
                    func_0055C4E0(arg0);
                } else {
                    func_0055C030(arg0, 1.0f);
                }
                break;
            case 4:
                arg0->act[2] = 1;
                arg0->act[3] = 0;
                arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
                F2_func_00708360(arg0, 0, 0, 0.0f, 20.0f);
                func_0055C4E0(arg0);
                var_a1 = &arg0->unkAB8;
                var_a0 = (s32 *)(frame + 0x20);
                var_v1 = 7;
                do {
                    var_v1 -= 1;
                    *var_a0 = FIELD(var_a1, s32, 0);
                    var_a1 += 4;
                    var_a0 = (s32 *)((u8 *)var_a0 + 4);
                } while (var_v1 > 0);
                FIELD((frame + 0x50), f32, 0) = (f32)arg0->pos[0];
                FIELD((frame + 0x50), f32, 4) = (f32)arg0->pos[1];
                FIELD((frame + 0x50), f32, 8) = (f32)arg0->pos[2];
                FIELD((frame + 0x48), s16, 0) = (s16)arg0->rot[0];
                FIELD((frame + 0x48), s16, 2) = (s16)arg0->rot[1];
                FIELD((frame + 0x48), s16, 4) = (s16)arg0->rot[2];
                FIELD((frame + 0x48), s16, 6) = (s16)arg0->unk96;
                func_00551590(1, arg0->unkAD0, arg0);
                var_a1_2 = (s32 *)(frame + 0x20);
                var_a0_2 = &arg0->unkAB8;
                var_v1_2 = 7;
                do {
                    var_v1_2 -= 1;
                    FIELD(var_a0_2, s32, 0) = (s32) *var_a1_2;
                    var_a1_2 = (s32 *)((u8 *)var_a1_2 + 4);
                    var_a0_2 += 4;
                } while (var_v1_2 > 0);
                arg0->unkABB = arg0->unkABB;
                arg0->pos[0] = FIELD((frame + 0x50), f32, 0);
                arg0->pos[1] = FIELD((frame + 0x50), f32, 4);
                arg0->pos[2] = FIELD((frame + 0x50), f32, 8);
                arg0->rot[0] = FIELD((frame + 0x48), s16, 0);
                arg0->rot[1] = FIELD((frame + 0x48), s16, 2);
                arg0->rot[2] = FIELD((frame + 0x48), s16, 4);
                arg0->unk96 = FIELD((frame + 0x48), s16, 6);
                func_00540260(arg0, arg0->unkABB);
                break;
            }
        } else {
            arg0->act[2] = 2;
            F2_func_00708360(arg0, 0xC, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 3;
            F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        if ((func_0055C030(arg0, 1.0f) != 0) && (func_005519C0(arg0->unkAD0, (frame + 0x5F), (frame + 0x5E), (frame + 0x5D)) != 0)) {
            if (FIELD(frame, u8, 0x5F) == 0) {
                F2_func_00708430(arg0);
            } else {
                arg0->act[2] += 1;
                arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 4:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->unkC37 = 0xFF;
            if (func_005519C0(arg0->unkAD0, (frame + 0x5F), (frame + 0x5E), (frame + 0x5D)) != 0) {
                if (FIELD(frame, u8, 0x5F) == 0) {
                    F2_func_00708430(arg0);
                } else {
                    arg0->act[0] = 9;
                    arg0->act[1] = 0;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    arg0->visible = 0;
                    F2_func_00707740(arg0, (s64)FIELD(frame, u8, 0x5E), arg0->unkAD0);
                    arg0->unkC36 = 0x48;
                }
            }
        }
        break;
    }
    F2_func_00707800((u8 *)arg0, &arg0->pushA.unk2[0xE]);
}


void F2_func_00706EC0(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f1;
    s16 var_v0;
    s16 var_v1;
    s16 var_v1_2;
    s64 temp_s1;
    u16 temp_v1_3;
    u16 var_a0_2;
    u16 var_a2;
    u32 temp_v1;
    u32 var_a0;

    u32 var_a0_3;

    F2_D_0024B2E4 = FIELD(arg0, f32, 0xD20) - arg0->pos[0];
    temp_f0 = FIELD(arg0, f32, 0xD28) - arg0->pos[2];
    F2_D_0024B2E0 = temp_f0;
    F2_D_0024B2DC = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
    switch (arg0->act[2]) {
    case 0:
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 6;
            return;
        }
        if (F2_D_0024B2DC < 130.0f) {
            switch ((F2_func_007079F0(arg0) & 0xFF)) {
            case 0:
                arg0->act[2] = 2;
                var_a2 = FIELD(arg0, u16, 0xAC8);
                var_a0 = (var_a2 - (u16)arg0->rot[1]) & 0xFFFF;
                if (var_a0 >= 0x8001) {
                    var_a0 = 0x10000 - var_a0;
                }
                temp_v1 = D_0023BF7C * 0xB6;
                arg0->unkC = (s16)(var_a0 / temp_v1);
                if (var_a2 < (u16)arg0->rot[1]) {
                    var_a2 += 0x10000;
                }
                if ((u32)(var_a2 - (u16)arg0->rot[1]) >= 0x8001) {
                    arg0->unk9A = -(s16)temp_v1;
                    F2_func_00708360(arg0, 6, 0, 0.0f, 10.0f);
                } else {
                    arg0->unk9A = (s16)temp_v1;
                    F2_func_00708360(arg0, 7, 0, 0.0f, 10.0f);
                }
                break;
            case 1:
                arg0->act[2] = 3;
                if (!(F2_func_00708A10(arg0) & 0xFF)) {
                    F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
                }
                break;
            case 2:
                arg0->act[2] = 4;
                var_a0_2 = FIELD(arg0, u16, 0xAC8);
                if (var_a0_2 < (u16)arg0->rot[1]) {
                    var_a0_2 += 0x10000;
                }
                if ((u32)(var_a0_2 - (u16)arg0->rot[1]) >= 0x8001) {
                    var_v0 = -(D_0023BF7C * 0xB6);
                } else {
                    var_v0 = D_0023BF7C * 0xB6;
                }
                arg0->unk9A = var_v0;
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
                break;
            }
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4) != 0) {
            arg0->act[2] = 3;
            if (!(F2_func_00708A10(arg0) & 0xFF)) {
                F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
            }
        default:
            if ((s8)arg0->padC83 != 0) {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
            } else {
                var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
            }
            arg0->rot[1] = var_v1;
            return;
        }
        arg0->act[2] = 1;
        temp_v1_3 = (u16)arg0->rot[1];
        var_a0_3 = func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[0xE]) & 0xFFFF;
        if (var_a0_3 < temp_v1_3) {
            var_a0_3 += 0x10000;
        }
        if ((u32)(var_a0_3 - temp_v1_3) >= 0x8001) {
            arg0->unk9A = -(D_0023BF7C * 0xB6);
            F2_func_00708360(arg0, 6, 0, 0.0f, 10.0f);
        } else {
            arg0->unk9A = D_0023BF7C * 0xB6;
            F2_func_00708360(arg0, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x71C) != 0) {
            arg0->act[2] = 3;
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->rot[1] += arg0->unk9A;
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 3;
            arg0->rot[1] = (s16)arg0->unkAC8;
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if (((u16)arg0->layers[0].frame != (u16)arg0->layers[1].frame) && !(arg0->layers[1].unk0 < arg0->layers[1].unk4)) {
            F2_func_00708360(arg0, 3, 0, arg0->layers[0].unk0, 10.0f);
        }
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 6;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return;
        }
        if (F2_D_0024B2DC <= 250.0f) {
            arg0->act[2] += 1;
            arg0->unk96 = arg0->rot[1];
            temp_f12 = F2_D_0024B2DC - 40.0f;
            temp_s1 = (s16)((arg0->unkAC8 - arg0->rot[1]));
            F2_D_0024B2DC = temp_f12;
            temp_f0_2 = (f32)((double)temp_f12 / 0.95);
            if ((s32)D_0023BF7C >= 0) {
                var_f1 = (f32)D_0023BF7C;
            } else {
                var_f1 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            arg0->unk9A = (s16)(s32)((f32)temp_s1 / (temp_f0_2 / var_f1));
        }
        if ((s8)arg0->padC83 != 0) {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDC, 0xE38, 0);
        } else {
            var_v1 = arg0->rot[1] + func_00605690(arg0, (f32 *) &arg0->pushA.unk2[0xE], (s32)arg0->unkBDA, 0x6AA4, arg0->unkC84);
        }
        arg0->rot[1] = var_v1;
        break;
    case 4:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        F2_D_0024B2D8 = 1;
        if (F2_D_0024B2DC <= 40.0f) {
            arg0->act[1] = 6;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        arg0->rot[1] += arg0->unk9A;
        arg0->unkBD8 = func_00346C50((f32 *) &arg0->pushA.unk2[0xE], arg0->pos);
        if ((s8)arg0->padC83 != 0) {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDC, 0xE38, 0, (s64)arg0->unk96);
        } else {
            var_v1_2 = arg0->unk96 + F2_func_00613F90((u8 *) arg0, &arg0->pushA.unk2[0xE], arg0->unkBDA, 0x6AA4, (s64)arg0->unkC84, (s64)arg0->unk96);
        }
        arg0->unk96 = var_v1_2;
        break;
    }
}


void F2_func_00707600(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x3C;
    case 0:
        arg0->act[2] = 1;
        arg0->unkE = (s16)(0xB4 / (s32)D_0023BF7C);
        if ((u16)arg0->layers[0].frame != 0x64) {
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            arg0->act[0] = 9;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->visible = 0;
            arg0->unk32 = 0xFF;
            F2_func_00707740(arg0, (s64)FIELD(arg0, u8, 0x1E2), arg0->unkAD0);
            arg0->unkC36 = 0x48;
        }
        break;
    }
    F2_func_00707800((u8 *)arg0, &arg0->pushA.unk2[0xE]);
}


void F2_func_00707740(Thing *arg0, s64 arg1, u8 arg2) {
    u8 frame[0x50];

    s8 *temp_v0;

    temp_v0 = func_006A1ED0(&D_0071A030[arg0->set]);
    if (temp_v0 != NULL) {
        func_006A1FE0(&D_0071A030[arg0->set], temp_v0);
    }
    func_005CD370((f32 *)(frame + 0x40), (s8)((s8)(arg1)), FIELD(arg0, s8, 0x1E2));
    func_00576820(arg0, arg2, 0x23, (s16)((s16)((func_001ADEF0(1) & 0xFFFF & 7))));
}


void F2_func_00707800(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f0_2;
    s32 temp_v1;
    s32 var_v0;
    s32 temp_lo;
    s32 var_v1;
    s32 temp_a1;
    s32 var_a2;
    u32 var_a0;
    s32 temp_a0;

    FIELD((frame + 0x30), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x30), f32, 4) = (f32) FIELD(arg1, f32, 4);
    FIELD((frame + 0x30), f32, 8) = (f32) FIELD(arg1, f32, 8);
    temp_a0 = FIELD(arg0, u8, 0xB);
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            return;
        }
        F2_D_0024B2D8 = 1;
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        F2_D_0024B2E4 = FIELD(arg0, f32, 0x38) - FIELD(frame, f32, 0x30);
        temp_f0 = FIELD(arg0, f32, 0x40) - FIELD(frame, f32, 0x38);
        F2_D_0024B2E0 = temp_f0;
        F2_D_0024B2DC = func_00341860((F2_D_0024B2E4 * F2_D_0024B2E4) + (temp_f0 * temp_f0));
        FIELD(arg0, s32, 0x4E4) = 0;
        FIELD(arg0, s32, 0x4E8) = 0;
        temp_lo = 0x28 / (s32) D_0023BF7C;
        temp_f0_2 = F2_D_0024B2DC / (f32) temp_lo;
        FIELD(arg0, f32, 0x4EC) = temp_f0_2;
        FIELD(arg0, f32, 0xC8) = temp_f0_2;
        FIELD(arg0, s16, 0xC) = (s16) temp_lo;
        var_a2 = FIELD(arg0, u16, 0xAC8);
        temp_a1 = FIELD(arg0, u16, 0x92);
        var_a0 = temp_a1 - var_a2;
        if (temp_a1 < var_a2) {
            var_a0 = var_a2 - temp_a1;
        }
        if (var_a0 >= 0x8001U) {
            var_a0 = 0x10000 - var_a0;
        }
        if (var_a2 < temp_a1) {
            var_a2 += 0x10000;
        }
        if ((u32) (var_a2 - temp_a1) >= 0x8001U) {
            var_v0 = -(s16) (var_a0 / (u32) temp_lo);
        } else {
            var_v0 = (s16) (var_a0 / (u32) temp_lo);
        }
        FIELD(arg0, s16, 0x9A) = var_v0;
        func_00346CD0((s16 *)(frame + 0x28), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x30));
        FIELD(arg0, s16, 0x96) = FIELD(frame, Rot4, 0x28).v[1];
        return;
    }
    F2_D_0024B2D8 = 1;
    temp_v1 = FIELD(arg0, s16, 0xC) - 1;
    FIELD(arg0, s16, 0xC) = temp_v1;
    if (((s16)(temp_v1)) <= 0) {
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        FIELD(arg0, f32, 0x38) = (f32) FIELD(arg0, f32, 0xD20);
        FIELD(arg0, f32, 0x3C) = (f32) FIELD(arg0, f32, 0xD24);
        FIELD(arg0, f32, 0x40) = (f32) FIELD(arg0, f32, 0xD28);
        var_v1 = (s32) FIELD(arg0, s32, 0xAC8);
    } else {
        FIELD(arg0, f32, 0x4EC) = (f32) FIELD(arg0, f32, 0xC8);
        var_v1 = (s16) FIELD(arg0, u16, 0x92) + FIELD(arg0, s16, 0x9A);
    }
    FIELD(arg0, u16, 0x92) = (u16) var_v1;
}


s32 F2_func_007079F0(Thing *arg0) {
    if (func_006055F0(arg0, (f32 *) &arg0->pushA.unk2[0xE], 0x6AA4) != 0) {
        return 1;
    }
    if ((u16)arg0->rot[1] >= (u32)((arg0->unkAC8 - 0x4000) & 0xFFFF)) {
        if ((u32)((arg0->unkAC8 + 0x4000) & 0xFFFF) >= (u16)arg0->rot[1]) {
            return 2;
        }

        return 0;
    }
    return 0;
}


void F2_func_00707A70(Thing *arg0) {
    u8 temp_s0;

    arg0->unk54A = 0xB;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        temp_s0 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        arg0->unkAD0 = temp_s0;
        arg0->unkC37 = 0;
        if ((s32)temp_s0 < 0x10) {
            func_00551590(1, arg0->unkAD0, arg0);
            if ((arg0->unkAB9 == 0x1A) || (arg0->unkAB9 == 0x29)) {
                switch (func_00551C20((s32)arg0->unkAD0)) {
                case 1:
                case 6:
                    arg0->act[1] = 0;
                    arg0->act[2] = 2;
                    arg0->act[3] = 0;
                    F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
                    func_0055C4B0(arg0);
                    func_00683590(arg0, arg0->unkAD0);
                    break;
                case 5:
                    if (*F2_D_0071A0A4 != (u16)arg0->layers[0].frame) {
                        F2_func_00708360(arg0, 0, 0, 0.0f, 0.0f);
                        func_0055C4E0(arg0);
                    } else {
                        arg0->act[2] = 0;
                        func_0055C030(arg0, 1.0f);
                    }
                    break;
                case 4:
                    arg0->act[1] = 0;
                    arg0->act[2] = 3;
                    arg0->act[3] = 0;
                    arg0->unkC = (s16)(0x5A / (s32)D_0023BF7C);
                    F2_func_00708360(arg0, 0, 0, 0.0f, 0.0f);
                    func_0055C4E0(arg0);
                    func_00540260(arg0, arg0->unkABB);
                    break;
                }
                return;
            }
            switch (func_00551C20(temp_s0 & 0xFF)) {
            case 2:
            case 3:
            case 4:
                arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
                F2_func_00708360(arg0, 0xC, 0, 0.0f, 0.0f);
                break;
            case 5:
            case 6:
                arg0->act[2] = 2;
                func_00683590(arg0, temp_s0);
                F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
                func_0055C4B0(arg0);
                break;
            case 1:
                arg0->unkC = 1;
                break;
            }
            arg0->rot[1] = (s16)arg0->unkAC8;
            arg0->pos[0] = arg0->unkABC[0];
            arg0->pos[1] = arg0->unkABC[1];
            arg0->pos[2] = arg0->unkABC[2];
            return;
        }
        arg0->unkE = (s16)(0x78 / (s32)D_0023BF7C);
        F2_func_00707E90((u8 *)arg0, (s32)temp_s0);
        arg0->act[1] = 2;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        F2_func_00708360(arg0, 3, 0, 0.0f, 0.0f);
        func_0055C4E0(arg0);
        arg0->rot[1] = (s16)arg0->unkAC8;
        arg0->pos[0] = arg0->unkABC[0];
        arg0->pos[1] = arg0->unkABC[1];
        arg0->pos[2] = arg0->unkABC[2];
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            func_0055C520(arg0);
            F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
        }
        arg0->unkC82 = 1;
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00708430(arg0);
            func_006050D0(arg0);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->act[2] = 2;
            F2_func_00708360(arg0, 0x11, 0, 0.0f, 10.0f);
        }
        break;
    }
}


s32 F2_func_00707E90(u8 *arg0, s32 arg1) {
    func_00551590(2, ((arg1 & 0xFF) - 0x10) & 0xFF, arg0);
    return 2;
}


void F2_func_00707EC0(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    FIELD(arg0, s8, 0xC4A) = 0;
    ((s16 (*)(void *, u8 *, u8)) F2_D_007501B0[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_00707F10(Thing *arg0) {
    arg0->unk54A = 4;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3E;
        }
        arg0->act[2] = 1;
        if (F2_D_0071A0D4 == (u16)arg0->layers[0].frame) {
            arg0->rot[1] -= 0x8000;
            func_0018F7F0((f32 *)(FIELD(arg0->model, s32, 0x824) + 0x40));
        }
        F2_func_00708360(arg0, (s64)F2_D_0024A5C8[arg0->unkB1F], 0, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(arg0, 1.0f) != 0) {
            F2_func_00708430(arg0);
        }
        break;
    }
}


void F2_func_00708010(u8 *arg0) {
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    ((s16 (*)(u8 *)) F2_D_0024A5B0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00708040(Thing *arg0) {
    u8 frame[0xB0];
    Vec3 v;
    s16 *var_a1;
    s16 *var_a1_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a0_3;
    u8 *var_a2;

    u8 *var_a2_2;

    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    F2_D_0024B2E8 = (s32)arg0->unk11C;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
        func_006352B0((DrawObjFull *) F2_D_0024B2E8);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x46;
            if (arg0->act[1] == 1) {
                func_005403E0(0x5A, 1);
            }
        }
        if (arg0->act[1] == 1) {
            var_a1 = (s16 *)(frame + 0x60);
            var_a0 = 8;
            var_a2 = FIELD(arg0->model, u8 *, 0x86C);
            do {
                var_a0 -= 1;
                temp_v0 = FIELD(var_a2, s32, 4);
                FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
                var_a2 = (u8 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, s32, 4) = temp_v0;
                var_a1 = (s16 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            v.x = FIELD(frame, f32, 0x90);
            v.y = FIELD(frame, f32, 0x94);
            v.z = FIELD(frame, f32, 0x98);
            func_005ADA40(&v.x, 2, D_00239CF0);
            func_001B79B0(arg0, 0xA, 0);
        }
        arg0->act[2] = 1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        *(D_0071A075 + (arg0->set * 0x60)) |= 1;
        if (F2_D_0071A0D4 == (u16)arg0->layers[0].frame) {
            arg0->rot[1] -= 0x8000;
            func_0018F7F0((f32 *)(FIELD(arg0->model, s32, 0x824) + 0x40));
        }
        F2_func_00708360(arg0, 0xA, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        if ((((((s32)D_00306590.unk1A >= 0x15) && ((s32)D_00306590.unk1A < 0x18)) ? 1 : 0) == 0) && (F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
            var_a1_2 = (s16 *)(frame + 0x20);
            var_a0_3 = 8;
            arg0->act[2] += 1;
            var_a2_2 = FIELD(arg0->model, u8 *, 0x86C);
            do {
                var_a0_3 -= 1;
                temp_v0_2 = FIELD(var_a2_2, s32, 4);
                FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                FIELD(var_a1_2, s32, 4) = temp_v0_2;
                var_a1_2 = (s16 *)((u8 *)var_a1_2 + 8);
            } while (var_a0_3 > 0);
            v.x = FIELD(frame, f32, 0x50);
            v.y = FIELD(frame, f32, 0x54);
            v.z = FIELD(frame, f32, 0x58);
            func_005ADA40(&v.x, 2, D_00239CF0);
            func_001B79B0(arg0, 0xA, 0);
            func_005403E0(0x5A, 1);
        }
    default:
        arg0->unk54A |= 1;
        arg0->unkC37 = 0xFF;
        func_0055C030(arg0, 1.0f);
        break;
    }
}


s32 F2_func_00708350(Thing *arg0) {
    return func_0060EF30(arg0);
}


void F2_func_00708360(Thing *arg0, s64 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    if ((u16)arg0->layers[0].frame != FIELD(((u8 *)F2_D_0071A0A4 + (arg1 * 6)), s16, 0)) {
        F2_D_0024B2F8 = 0;
        while (F2_D_0024B2F8 < (s32)arg0->anims->per) {
            arg0->layers[F2_D_0024B2F8].unk10[0xB] = FIELD((F2_D_007501F0 + ((arg2 & 0xFF) * 5) + F2_D_0024B2F8), u8, 0);
            F2_D_0024B2F8 += 1;
        }
        func_006030A0(arg0, (s16)((s16)(arg1)), (u32)(s32)fparg1, fparg0);
        func_0055C4E0(arg0);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_00708430(Thing *arg0) {
    u8 *temp_v0;

    FIELD(arg0, s8, 0xD6B) = 0;
    FIELD(arg0, s16, 0xD6E) = 0;
    arg0->unkC2E = 0;
    arg0->parts[0x21] |= 1;
    arg0->unk1A8 = (u8 *) F2_D_00719FB0[arg0->def];
    arg0->unk1D8 = (u8 *) F2_D_0071A060[arg0->def];
    temp_v0 = FIELD((F2_D_007350E4 + (arg0->def * 4)), u8 *, 0);
    arg0->unkC70.v[0] = FIELD(temp_v0, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_v0, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_v0, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    if (F2_func_00708890(arg0) != 0) {
        arg0->act[0] = 7;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        return;
    }
    F2_func_00708550(arg0);
}


void F2_func_00708550(Thing *arg0) {
    u8 temp_v0;

    if (F2_func_00708350(arg0) != 0) {
        if (((s8)(F2_func_00708950(arg0))) != -1) {
            F2_D_0024B2F0 = func_001ADEF0(1) & 0xFFFF & 0xF;
            if ((s32)F2_D_0024B2F0 < 8) {
                arg0->act[0] = 1;
                arg0->act[1] = 1;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                return;
            }
            arg0->act[0] = 2;
            arg0->act[1] = 4;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            return;
        }
        goto block_6;
    }
block_6:
    temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
    F2_D_0024B2F8 = 0;
    F2_D_0024B2F0 = temp_v0;
    while (F2_D_0024B2F8 < 4) {
        arg0->act[F2_D_0024B2F8] = FIELD((F2_D_0024B2F8 + (F2_D_00750200 + (F2_D_0024B2F0 * 4))), u8, 0);
        F2_D_0024B2F8 += 1;
    }
    arg0->act[2] = 0xFF;
    arg0->unkE = F2_D_0024A5D0[func_001ADEF0(1) & 0xFFFF & 3];
    arg0->unkE = (s16)((s16)arg0->unkE / (s32)D_0023BF7C);
}


void F2_func_007086A0(u8 *arg0) {
    u8 temp_v0;

    temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
    F2_D_0024B2F8 = 0;
    F2_D_0024B2F0 = temp_v0;
    while (F2_D_0024B2F8 < 3) {
        FIELD(((u8 *)(u8 *)arg0 + F2_D_0024B2F8), u8, 8) = (u8)FIELD((F2_D_0024B2F8 + (F2_D_00750240 + (F2_D_0024B2F0 * 4))), u8, 0);
        F2_D_0024B2F8 += 1;
    }
    FIELD(arg0, s8, 0xA) = 0xFF;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, u8, 0xD6B) = (u8)FIELD((F2_D_00750243 + (F2_D_0024B2F0 * 4)), u8, 0);
    FIELD(arg0, s16, 0xE) = (s16)F2_D_0024A5D0[func_001ADEF0(1) & 0xFFFF & 3];
    FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
}

#endif

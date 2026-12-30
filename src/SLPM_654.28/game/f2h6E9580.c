#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "thanatos.h"
#include "thing.h"

Thing *F2_func_006E97A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E9CB0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EA0A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EA2E0(EnemySet *arg0, s16 *arg1);
Thing *F2_func_006EA510(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EA790(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EAA80(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EAC90(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EAE40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EB120(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EB2C0(EnemySet *arg0, s32 arg1);
Thing *F2_func_006EB400(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EB560(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EB870(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBB20(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBD20(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBF20(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC070(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC2A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC4F0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC930(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ECBE0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ECF10(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED1C0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED460(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED5A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED5F0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED810(EnemySet *arg0);
Thing *F2_func_006ED8D0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED960(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006ED9F0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EDC10(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EDF40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EE0E0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EE350(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EE520(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EE700(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EE980(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EEAE0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EEC40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EEEC0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EF0F0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EF240(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EF3F0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EF560(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EF6B0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EFA50(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EFB80(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EFC20(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
extern Thing D_003FFCA0[50];
extern f32 F2_D_0024928C;
extern s32 D_0023A7F4[];
extern s32 F2_D_0024A3F0;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_0074E600[];
extern s32 F2_D_0074E790[];
extern s32 F2_D_0074E920[];
extern s32 F2_D_0074E938[];
extern u16 D_0071A006;
extern u16 D_0071A00C;
extern u8 D_003E8230[][0x1170];
extern u8 D_0071A000[0x30];
extern u8 D_0071A004;
extern u8 D_0071A005;
extern u8 D_0071A008[];
extern u8 D_0071A00B;
extern u8 D_0071A00E[];
extern u8 D_0071A00F;
extern u8 D_0071A075[];
extern u8 F2_D_0074E948[];
extern u8 F2_D_0074E958[];
extern u8 F2_D_00760607;
extern u8 F2_D_00760609;
extern u8 F2_D_0076060A[];
extern u8 F2_D_0076060D;
extern u8 F2_D_00760610;
extern u8 F2_D_00760611;
extern u8 F2_D_00760612[];
extern u8 F2_D_00760613;
extern u8 F2_D_00760614[];
extern u8 F2_D_00760615;
extern u8 F2_D_00760616[];
extern u8 F2_D_00760617;
extern u8 F2_D_00760618[];
extern u8 F2_D_00760619;
extern u8 F2_D_0076061A[];
extern u8 F2_D_0076061B;
extern u8 F2_D_0076061C;
extern u8 F2_D_0076061D;
extern u8 F2_D_0076061E;
extern u8 F2_D_0076061F;
extern u8 F2_D_00760620;
extern u8 F2_D_00760621;
extern u8 F2_D_00760622;
extern u8 F2_D_00760623;
extern u8 F2_D_00760624;
extern u8 F2_D_00760625;
extern u8 F2_D_00760626;
extern u8 F2_D_00760627;
extern u8 F2_D_00760628;
extern u8 F2_D_00760669[];
extern u8 F2_D_00760670[];
s32 F2_func_006E9AA0(u8 *arg0, u8 *arg1);
s32 F2_func_006EA380(u8 *arg0, u8 *arg1);
s32 F2_func_006EAFE0(EnemySet *arg0, s16 *arg1);
s32 F2_func_006EB6B0(u8 *arg0, u8 *arg1);
s32 F2_func_006ED730(u8 *arg0, u8 *arg1);
s32 F2_func_006ED7B0(u8 *arg0, u8 *arg1);
s32 F2_func_006ED9E0(u8 *arg0, u8 *arg1);
s32 F2_func_006EF5D0(u8 *arg0, u8 *arg1);
s32 F2_func_006EF770(u8 *arg0, u8 *arg1);
s32 F2_func_006EF7E0(u8 *arg0, u8 *arg1);
s32 F2_func_006EF880(u8 *arg0, u8 *arg1);
s32 F2_func_006EF900(u8 *arg0, u8 *arg1);
s32 F2_func_006EFD90(u8 *arg0, u8 *arg1);
s32 F2_func_006F0460(void);
s32 F2_func_006F0480(u8 *arg0);
s32 F2_func_006F1DD0(Thing *arg0);
s32 func_005780F0(Thing *t);
s32 func_00605A10(Thing *t);
s64 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
u8 *F2_func_006F0310(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *F2_func_006F03B0(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *out);
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
void *memset(void *p, s32 c, u32 n);
void F2_func_00615CB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void F2_func_006E9580(u8 *arg0, EnemySet *arg1);
void F2_func_006E9A60(u8 *arg0);
void F2_func_006E9AD0(u8 *arg0, EnemySet *arg1);
void F2_func_006E9EE0(u8 *arg0, EnemySet *arg1);
void F2_func_006EA2C0(u8 *arg0, u8 *arg1);
void F2_func_006EA340(u8 *arg0, u8 *arg1);
void F2_func_006EA3E0(u8 *arg0, u8 *arg1);
void F2_func_006EA670(u8 *arg0, u8 *arg1);
void F2_func_006EA910(u8 *arg0, u8 *arg1);
void F2_func_006EABC0(u8 *arg0, u8 *arg1);
void F2_func_006EAD50(u8 *arg0, u8 *arg1);
void F2_func_006EAFC0(u8 *arg0);
void F2_func_006EB050(u8 *arg0, u8 *arg1);
void F2_func_006EB1F0(s32 arg0);
void F2_func_006EB390(u8 *arg0, u8 *arg1);
void F2_func_006EB460(u8 *arg0, u8 *arg1);
void F2_func_006EB630(u8 *arg0, u8 *arg1);
void F2_func_006EB720(u8 *arg0, u8 *arg1);
void F2_func_006EB9E0(u8 *arg0, u8 *arg1);
void F2_func_006EBC80(u8 *arg0, u8 *arg1);
void F2_func_006EBDD0(u8 *arg0);
void F2_func_006EC020(u8 *arg0, u8 *arg1);
void F2_func_006EC250(u8 *arg0, u8 *arg1);
void F2_func_006EC4A0(u8 *arg0, u8 *arg1);
void F2_func_006EC7E0(u8 *arg0, EnemySet *arg1);
void F2_func_006ECA70(u8 *arg0, EnemySet *arg1);
void F2_func_006ECD30(u8 *arg0, EnemySet *arg1);
void F2_func_006ED170(u8 *arg0, u8 *arg1);
void F2_func_006ED330(u8 *arg0, u8 *arg1);
void F2_func_006ED570(u8 *arg0, u8 *arg1);
void F2_func_006ED6E0(u8 *arg0, u8 *arg1);
void F2_func_006ED740(u8 *arg0, u8 *arg1);
void F2_func_006ED870(u8 *arg0, u8 *arg1);
void F2_func_006ED940(u8 *arg0);
void F2_func_006ED9B0(u8 *arg0);
void F2_func_006EDAE0(u8 *arg0, u8 *arg1);
void F2_func_006EDE40(u8 *arg0, u8 *arg1);
void F2_func_006EE020(u8 *arg0, u8 *arg1);
void F2_func_006EE220(u8 *arg0, u8 *arg1);
void F2_func_006EE470(u8 *arg0, u8 *arg1);
void F2_func_006EE5A0(u8 *arg0, u8 *arg1);
void F2_func_006EE890(u8 *arg0, u8 *arg1);
void F2_func_006EEA70(u8 *arg0, u8 *arg1);
void F2_func_006EEB60(u8 *arg0, u8 *arg1);
void F2_func_006EEDC0(u8 *arg0, u8 *arg1);
void F2_func_006EF040(u8 *arg0, u8 *arg1);
void F2_func_006EF170(u8 *arg0, u8 *arg1);
void F2_func_006EF330(u8 *arg0, u8 *arg1);
void F2_func_006EF530(u8 *arg0, u8 *arg1);
void F2_func_006EF5F0(u8 *arg0, u8 *arg1);
void F2_func_006EF970(u8 *arg0, u8 *arg1);
void F2_func_006EFB60(u8 *arg0, EnemySet *arg1);
void F2_func_006EFC10(s32 a0, s32 a1);
void F2_func_006EFCF0(u8 *arg0, u8 *arg1);
void F2_func_006EFF00(u8 *arg0, s32 arg1);
void F2_func_006F0470(void);
void F2_func_006F04A0(u8 *arg0);
void F2_func_006F04C0(u8 *arg0, u16 *arg1);
void F2_func_006F08A0(Thing *arg0, f32 fparg0);
void F2_func_006F0950(Thing *arg0);
void F2_func_006F0A80(Thing *arg0);
void F2_func_006F0C50(Thing *arg0);
void F2_func_006F0D60(Thing *arg0);
void F2_func_006F1CB0(void *arg0, u8 arg1, u8 arg2);
void F2_func_006F1D20(void *arg0);
void F2_func_006F1F50(Thing *arg0, s64 arg1);
void func_00554600(Thing *t, s32 n);
void func_00577EE0(Thing *t);
void func_00578910(Thing *t, EnemySet *e);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_00605BA0(EnemySet *e);
void func_0060EE50(Thing *t, u16 *src);

void F2_func_006E9580(u8 *arg0, EnemySet *arg1) {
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
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760610 = FIELD(arg0, u8, 0x149);
    F2_D_00760611 = FIELD(arg0, u8, 0x14B);
    F2_D_0076061D = arg1->unk45;
    F2_D_0076061E = FIELD(arg0, u8, 0xBBB);
    FIELD(frame, s8, 0x3F) = 0;
    temp_v0 = func_0060E700((s32)FIELD(arg0, u8, 0xB37), func_0060E700((s32)FIELD(arg0, u8, 0x141), func_0060E700((s32)FIELD(arg0, u8, 0x140), func_0060E700((s32)FIELD(arg0, u8, 0x14A), func_0060E700((s32)FIELD(arg0, u8, 0x148), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), F2_D_00760612, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 3, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 3, (s8 *)(frame + 0x3F));
    temp_a0 = FIELD(arg0, s16, 0xC4C);
    func_0060E700((FIELD(arg0, s32, 0xCB0) & 0x4000) != 0, func_0060E700(((temp_a0 >= 0x400) ? 0x3FF : temp_a0 & 0xFFFF) & 0xFFFF, temp_v0, FIELD(frame, s8, 0x3F), 0xA, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 1, (s8 *)(frame + 0x3F));
    func_00605BA0(arg1);
}


Thing *F2_func_006E97A0(EnemySet *arg0, u8 *arg1) {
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
    arg0->unk20 = FIELD(arg1, u8, 0x1A);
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
    temp_v0->unkBA3 = FIELD(arg1, u8, 0x1A);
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


void F2_func_006E9A60(u8 *arg0) {
    u8 var_a0;

    u8 var_a1;

    var_a1 = FIELD(arg0, u8, 0x14A);
    if (var_a1 != 0xFF) {
        var_a0 = FIELD(arg0, u8, 0x14B);
    } else {
        var_a1 = FIELD(arg0, u8, 0x148);
        var_a0 = FIELD(arg0, u8, 0x149);
    }
    if (!(var_a1 & 0xFF)) {
        D_0071A004 = var_a0;
    }
}


s32 F2_func_006E9AA0(u8 *arg0, u8 *arg1) {
    F2_func_00615CB0(arg0, 1, 0, (s32) *arg1, 0xFF, 0xFF);
    return 0;
}


void F2_func_006E9AD0(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;

    s32 var_a2;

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
    FIELD(D_0071A008, s16, 0) = FIELD(arg0, s16, 0xE);
    FIELD(F2_D_0076060A, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_00760628 = arg1->unk45;
    FIELD(&D_0071A00C, s8, 0) = (s8)(s32)(1.5f * FIELD(arg0, f32, 0xD18));
    F2_D_0076060D = (u8)(s32)(1.5f * FIELD(arg0, f32, 0xD1C));
    FIELD(frame, s8, 0x3F) = 0;
    D_0071A00E[0] = (u8)(s32)(1.5f * FIELD(arg0, f32, 0xD20));
    F2_func_006F0310((s32)arg0, F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 1, 6);
    D_0071A00F = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        D_0071A00F |= 0x80;
    }
    arg1->unk7 = D_0071A00F;
    func_00605BA0(arg1);
}


void F2_func_006E9EE0(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;

    s32 var_a2;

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
    FIELD(D_0071A008, s16, 0) = FIELD(arg0, s16, 0xE);
    FIELD(F2_D_0076060A, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_0076061E = arg1->unk45;
    FIELD(&D_0071A00C, s8, 0) = (s8)(s32)(1.5f * FIELD(arg0, f32, 0xD18));
    F2_D_0076060D = (u8)(s32)(1.5f * FIELD(arg0, f32, 0xD1C));
    FIELD(frame, s8, 0x3F) = 0;
    D_0071A00E[0] = (u8)(s32)(1.5f * FIELD(arg0, f32, 0xD20));
    F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4);
    D_0071A00F = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        D_0071A00F |= 0x80;
    }
    arg1->unk7 = D_0071A00F;
    func_00605BA0(arg1);
}


void F2_func_006EA2C0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = FIELD(arg0, s16, 0x540);
}


Thing *F2_func_006EA2E0(EnemySet *arg0, s16 *arg1) {
    Thing *temp_v0;

    arg0->hp = *arg1;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    D_00386310[temp_v0->set] = 0xFF;
    temp_v0->hp = *arg1;
    return temp_v0;
}


void F2_func_006EA340(u8 *arg0, u8 *arg1) {
    FIELD(arg1, u8, 0x21) = (u8)FIELD(arg0, u8, 0xBB6);
    D_0071A004 = D_00386310[FIELD(arg0, u8, 0xBB0)];
    D_0071A005 = FIELD(arg0, u8, 0xBB6);
}


s32 F2_func_006EA380(u8 *arg0, u8 *arg1) {
    u8 *temp_a2_2;

    D_00386310[FIELD(arg0, u8, 0)] = FIELD(arg1, u8, 0);
    *(&D_00386310[FIELD(arg0, u8, 0)]) += 1;
    temp_a2_2 = &D_00386310[FIELD(arg0, u8, 0)];
    if (*temp_a2_2 == 0xFF) {
        *temp_a2_2 = 0xFE;
    }
    FIELD(arg0, u8, 0x21) = (u8)FIELD(arg1, u8, 1);
    return 0;
}


void F2_func_006EA3E0(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a3;

    s32 var_a3_2;

    var_a3 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, u8, 0x20) = (u8)FIELD(arg0, u8, 0xBBB);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    do {
        temp_v1 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a3 < 4);
    var_a3_2 = 0;
    do {
        temp_v1_2 = (var_a3_2 & 0xFFFF) * 2;
        var_a3_2 = (var_a3_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a3_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760618[0] = FIELD(arg1, u8, 0x45);
    FIELD(frame, s8, 0x2F) = 0;
    func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x2F)), FIELD(frame, s8, 0x2F), 4, (s8 *)(frame + 0x2F));
}


Thing *F2_func_006EA510(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xA0];
    Thing *temp_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a2;

    s32 var_a2_2;

    FIELD(frame, s8, 0x9F) = 0;
    func_0060E830((s32 *)(frame + 0x50), func_0060E9D0((s32 *)(frame + 0x90), (u8 *)(u8 *)arg1 + 0xC, 0, (s8 *)(frame + 0x9F)), FIELD(frame, s8, 0x9F), 4, (s8 *)(frame + 0x9F));
    arg0->pos[0] = FIELD(frame, s32, 0x90);
    arg0->pos[1] = FIELD(frame, s32, 0x94);
    arg0->pos[2] = FIELD(frame, s32, 0x98);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x50);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk45 = FIELD(arg1, u8, 0x14);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x90);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x94);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x98);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->unkBA3 = arg0->unk20;
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        temp_v0->act[temp_a0] = FIELD(((u8 *)(u8 *)arg1 + temp_a0), u8, 0);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_a0_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_a0_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_a0_2), s16, 4);
    } while (var_a2_2 < 2);
    return temp_v0;
}


void F2_func_006EA670(u8 *arg0, u8 *arg1) {
    s32 temp_a1;

    s32 var_a4;

    var_a4 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    do {
        temp_a1 = (var_a4 & 0xFFFF) * 2;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a1], s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_a1), s16, 0xC00);
    } while (var_a4 < 4);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    FIELD(F2_D_00760614, s16, 0) = FIELD(arg0, s16, 0x92);
    FIELD(F2_D_00760616, s16, 0) = FIELD(arg0, s16, 0xE);
    F2_D_00760618[0] = FIELD(arg0, u8, 9);
    F2_D_00760619 = FIELD(arg0, u8, 0xD39);
    F2_D_0076061A[0] = FIELD(arg0, u8, 0xCB7);
    F2_D_0076061B = FIELD(arg0, u8, 0xD3B);
    F2_D_0076061C = FIELD(arg0, u8, 0xD3C);
}


Thing *F2_func_006EA790(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;

    u8 *temp_a1;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->act[0] = 1;
    temp_v0->act[1] = FIELD(arg1, u8, 0x14);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkC9B = FIELD(arg1, u8, 0x16);
    func_00602250(temp_v0->unkC44, temp_v0->unkC9B);
    var_a1 = 0;
    temp_v0->unkD1C[5] = FIELD(arg1, u8, 0x15);
    temp_v0->unkD1C[7] = FIELD(arg1, u8, 0x17);
    temp_v0->unkD1C[8] = FIELD(arg1, u8, 0x18);
    do {
        temp_v1 = (var_a1 & 0xFFFF) * 2;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1), s16, 0xC00) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1), s16, 8);
    } while (var_a1 < 4);
    var_a0 = 0;
    do {
        temp_a1 = (u8 *)temp_v0 + (var_a0 & 0xFFFF);
        var_a0 = (var_a0 + 1) & 0xFFFF;
        FIELD(temp_a1, u8, 0xCDA) = (u8)FIELD(temp_a1, u8, 8);
    } while (var_a0 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.unkE = FIELD(arg1, s16, 0x12);
    temp_v0->pull.rot = FIELD(arg1, s16, 0x10);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    return temp_v0;
}


void F2_func_006EA910(u8 *arg0, u8 *arg1) {
    s16 temp_v1;

    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    FIELD(&F2_D_00760610, s16, 0) = FIELD(arg0, s16, 0x92);
    FIELD(F2_D_00760612, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760616[0] = FIELD(arg0, u8, 9);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x10);
    F2_D_0076061D = FIELD(arg0, u8, 0xB37);
    F2_D_00760617 = FIELD(arg0, u8, 0x140);
    F2_D_00760618[0] = FIELD(arg0, u8, 0x148);
    F2_D_00760619 = FIELD(arg0, u8, 0x149);
    F2_D_0076061A[0] = FIELD(arg0, u8, 0x14A);
    F2_D_0076061B = FIELD(arg0, u8, 0x14B);
    F2_D_0076061C = FIELD(arg0, u8, 0x141);
    F2_D_0076061E = FIELD(arg0, u8, 0x13E);
    F2_D_0076061F = FIELD(arg0, u8, 0xD3A);
    F2_D_00760620 = FIELD(arg0, u8, 0xD3D);
    temp_v1 = FIELD(arg0, s16, 0xD2E);
    FIELD(D_0071A00E, s16, 0) = temp_v1;
    if (temp_v1 != 0) {
        F2_D_00760621 = FIELD(arg0, u8, 0xC43);
    }
    FIELD(F2_D_00760614, s16, 0) = FIELD(arg0, s16, 0xC4C);
}


Thing *F2_func_006EAA80(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    s16 temp_v1;

    arg0->rot[1] = (s32)FIELD(arg1, s16, 0xC);
    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->hp = FIELD(arg1, s16, 0xE);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->parts[0x21] |= 1;
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 0xC);
    temp_v0->hp = FIELD(arg1, s16, 0xE);
    temp_v0->act[0] = 3;
    temp_v0->act[1] = FIELD(arg1, u8, 0x12);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unk10 = FIELD(arg1, s16, 8);
    temp_v0->unkB1F = FIELD(arg1, u8, 0x19);
    temp_v0->pad140[0] = FIELD(arg1, u8, 0x13);
    temp_v0->pad143[5] = FIELD(arg1, u8, 0x14);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0x15);
    temp_v0->pad143[7] = FIELD(arg1, u8, 0x16);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0x17);
    temp_v0->pad140[1] = FIELD(arg1, u8, 0x18);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 0x1A);
    temp_v0->unkD1C[5] = FIELD(arg1, u8, 0x1B);
    temp_v0->unkD1C[9] = FIELD(arg1, u8, 0x1C);
    temp_v1 = FIELD(arg1, s16, 0xA);
    FIELD(temp_v0, s16, 0xD2E) = temp_v1;
    if (temp_v1 != 0) {
        temp_v0->unkC26 = FIELD(arg1, u8, 0x1D);
    }
    temp_v0->unkC2E = FIELD(arg1, s16, 0x10);
    return temp_v0;
}


void F2_func_006EABC0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    D_0071A00E[0] = FIELD(arg0, u8, 0xD39);
    D_0071A00F = FIELD(arg0, u8, 0xD3D);
    F2_D_00760610 = FIELD(arg0, u8, 0xC43);
    F2_D_00760611 = FIELD(arg0, u8, 0xD3E);
}


Thing *F2_func_006EAC90(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->unkD1C[5] = FIELD(arg1, u8, 0xA);
    temp_v0->unkD1C[9] = FIELD(arg1, u8, 0xB);
    temp_v0->unkC26 = FIELD(arg1, u8, 0xC);
    temp_v0->unkD1C[0xA] = FIELD(arg1, u8, 0xD);
    return temp_v0;
}


void F2_func_006EAD50(u8 *arg0, u8 *arg1) {
    s32 temp_a1;

    s32 var_a4;

    var_a4 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    do {
        temp_a1 = (var_a4 & 0xFFFF) * 2;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a1], s16, 0xE) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_a1), s16, 0xC00);
    } while (var_a4 < 4);
    F2_D_00760616[0] = FIELD(arg0, u8, 9);
    F2_D_00760617 = FIELD(arg0, u8, 0xC43);
}


Thing *F2_func_006EAE40(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;

    u8 *temp_a1;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->act[0] = 5;
    var_a1 = 0;
    temp_v0->act[1] = FIELD(arg1, u8, 0x12);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkC26 = FIELD(arg1, u8, 0x13);
    temp_v0->unkC25 = 0;
    temp_v0->target = &D_00476DD0[temp_v0->unkC26];
    do {
        temp_v1 = (var_a1 & 0xFFFF) * 2;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1), s16, 0xC00) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1), s16, 0xA);
    } while (var_a1 < 4);
    var_a0 = 0;
    do {
        temp_a1 = (u8 *)temp_v0 + (var_a0 & 0xFFFF);
        var_a0 = (var_a0 + 1) & 0xFFFF;
        FIELD(temp_a1, u8, 0xCDA) = (u8)FIELD(temp_a1, u8, 8);
    } while (var_a0 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    return temp_v0;
}


void F2_func_006EAFC0(u8 *arg0) {
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
}


s32 F2_func_006EAFE0(EnemySet *arg0, s16 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 != NULL) {
        temp_v0->pos[0] = (f32) *arg1;
        temp_v0->act[0] = 2;
        temp_v0->act[1] = 3;
        temp_v0->act[3] = 0;
        temp_v0->act[2] = 0;
        temp_v0->unkC37 = 1;
        temp_v0->parts[0x21] |= 1;
    }
    return (s32)temp_v0;
}


void F2_func_006EB050(u8 *arg0, u8 *arg1) {
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 var_a5;

    s32 var_a7;

    var_a7 = 0;
    do {
        temp_a2 = var_a7 & 0xFFFF;
        var_a7 = (var_a7 + 1) & 0xFFFF;
        temp_a2_2 = temp_a2 * 2;
        FIELD(&D_0071A000[temp_a2], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_a2), u8, 8);
        FIELD((D_0071A000 + temp_a2_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_a2_2), s16, 0xC00);
    } while (var_a7 < 4);
    var_a5 = 0;
    do {
        temp_a2_3 = (var_a5 & 0xFFFF) * 2;
        var_a5 = (var_a5 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a2_3], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_a2_3), s16, 0xC);
    } while (var_a5 < 2);
    F2_D_00760615 = FIELD(arg1, u8, 0x45);
    F2_D_00760614[0] = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        *F2_D_00760614 |= 0x80;
    }
    FIELD(arg1, u8, 7) = (u8) *F2_D_00760614;
}


Thing *F2_func_006EB120(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;

    s32 var_a3;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a3 = 0;
    do {
        temp_v1 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0);
        temp_v0->unkBF8[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + (temp_v1 * 2)), s16, 8);
    } while (var_a3 < 4);
    var_a1 = 0;
    do {
        temp_v1_2 = (var_a1 & 0xFFFF) * 2;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), s16, 4);
    } while (var_a1 < 2);
    arg0->unk7 = FIELD(arg1, u8, 0x10);
    arg0->unk45 = FIELD(arg1, u8, 0x11);
    F2_func_006EFF00((u8 *)temp_v0, (s32)FIELD(arg1, u8, 0x10));
    return temp_v0;
}


void F2_func_006EB1F0(s32 arg0) {
    u8 frame[0x30];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD((arg0 + temp_v1), u8, 8);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD((arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    FIELD(frame, s8, 0x2F) = 0;
    F2_func_006F0310(arg0, F2_func_006F0310(arg0, (u8 *) &D_0071A00C, 0, (s8 *)(frame + 0x2F), 0, 4), FIELD(frame, s8, 0x2F), (s8 *)(frame + 0x2F), 1, 6);
}


Thing *F2_func_006EB2C0(EnemySet *arg0, s32 arg1) {
    u8 frame[0x40];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;

    s32 var_a1_2;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD((arg1 + temp_v1), u8, 0);
    } while (var_a1 < 4);
    var_a1_2 = 0;
    do {
        temp_v1_2 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD((arg1 + temp_v1_2), s16, 4);
    } while (var_a1_2 < 4);
    FIELD(frame, s8, 0x3F) = 0;
    F2_func_006F03B0((s32)temp_v0, F2_func_006F03B0((s32)temp_v0, (u8 *)(arg1 + 8), 0, (s8 *)(frame + 0x3F), 0, 4), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 1, 6);
    return temp_v0;
}


void F2_func_006EB390(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A006, u8, 0) = FIELD(arg0, u8, 9);
    FIELD(&D_0071A004, s16, 0) = FIELD(arg0, s16, 0xE);
    F2_D_00760607 = FIELD(arg0, u8, 0xCFF);
}


Thing *F2_func_006EB400(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->act[0] = 1;
    temp_v0->act[1] = FIELD(arg1, u8, 2);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkE = FIELD(arg1, s16, 0);
    temp_v0->padCD0[0x17] = FIELD(arg1, u8, 3);
    return temp_v0;
}


void F2_func_006EB460(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    FIELD(&F2_D_00760610, s16, 0) = FIELD(arg0, s16, 0xCFC);
    F2_D_00760612[0] = FIELD(arg0, u8, 0x148);
    F2_D_00760613 = FIELD(arg0, u8, 0x149);
    F2_D_00760614[0] = FIELD(arg0, u8, 0x14A);
    F2_D_00760615 = FIELD(arg0, u8, 0x14B);
    F2_D_00760616[0] = FIELD(arg0, u8, 0x141);
}


Thing *F2_func_006EB560(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->parts[0x21] |= 1;
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    FIELD(temp_v0, s16, 0xCFC) = (s16)FIELD(arg1, s16, 0xC);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->pad143[5] = FIELD(arg1, u8, 0xE);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0xF);
    temp_v0->pad143[7] = FIELD(arg1, u8, 0x10);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0x11);
    temp_v0->pad140[1] = FIELD(arg1, u8, 0x12);
    temp_v0->act[0] = 3;
    temp_v0->act[1] = 0;
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    return temp_v0;
}


void F2_func_006EB630(u8 *arg0, u8 *arg1) {
    u8 frame[0x20];

    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0xC60);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0xC64);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0xC68);
    FIELD(arg1, u8, 0x2A) = (u8)FIELD(arg0, u8, 0xC48);
    D_0071A00B = FIELD(arg0, u8, 0xC48);
    FIELD(frame, s8, 0x1F) = 0;
    func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0xC60), &D_0071A004, 0, (s8 *)(frame + 0x1F));
}


s32 F2_func_006EB6B0(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, u8, 0x2A) = (u8)FIELD(arg1, u8, 7);
    return 0;
}


void F2_func_006EB720(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a3;

    s32 var_a3_2;

    var_a3 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(arg1, u8, 0x39) = (u8)FIELD(arg0, u8, 0xD93);
    do {
        temp_v1 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a3 < 4);
    var_a3_2 = 0;
    do {
        temp_v1_2 = (var_a3_2 & 0xFFFF) * 2;
        var_a3_2 = (var_a3_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a3_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760618[0] = FIELD(arg1, u8, 0x43);
    F2_D_00760619 = FIELD(arg1, u8, 0x45);
    F2_D_0076061A[0] = FIELD(arg1, u8, 0x39);
    FIELD(frame, s8, 0x2F) = 0;
    func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x2F)), FIELD(frame, s8, 0x2F), 4, (s8 *)(frame + 0x2F));
}


Thing *F2_func_006EB870(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xA0];
    Thing *temp_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a2;

    s32 var_a2_2;

    FIELD(frame, s8, 0x9F) = 0;
    func_0060E830((s32 *)(frame + 0x50), func_0060E9D0((s32 *)(frame + 0x90), (u8 *)(u8 *)arg1 + 0xC, 0, (s8 *)(frame + 0x9F)), FIELD(frame, s8, 0x9F), 4, (s8 *)(frame + 0x9F));
    arg0->pos[0] = FIELD(frame, s32, 0x90);
    arg0->pos[1] = FIELD(frame, s32, 0x94);
    arg0->pos[2] = FIELD(frame, s32, 0x98);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x50);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk43 = FIELD(arg1, u8, 0x14);
    arg0->unk45 = FIELD(arg1, u8, 0x15);
    arg0->unk39 = FIELD(arg1, u8, 0x16);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x90);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x94);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x98);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->unkD7B = FIELD(arg1, u8, 0x16);
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        temp_v0->act[temp_a0] = FIELD(((u8 *)(u8 *)arg1 + temp_a0), u8, 0);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_a0_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_a0_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_a0_2), s16, 4);
    } while (var_a2_2 < 2);
    return temp_v0;
}


void F2_func_006EB9E0(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a3;

    s32 var_a3_2;

    var_a3 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(arg1, u8, 0x39) = (u8)FIELD(arg0, u8, 0xD93);
    do {
        temp_v1 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a3 < 4);
    var_a3_2 = 0;
    do {
        temp_v1_2 = (var_a3_2 & 0xFFFF) * 2;
        var_a3_2 = (var_a3_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a3_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760618[0] = FIELD(arg1, u8, 0x43);
    F2_D_00760619 = FIELD(arg1, u8, 0x45);
    FIELD(frame, s8, 0x2F) = 0;
    func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x2F)), FIELD(frame, s8, 0x2F), 4, (s8 *)(frame + 0x2F));
}


Thing *F2_func_006EBB20(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xA0];
    Thing *temp_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a2;

    s32 var_a2_2;

    FIELD(frame, s8, 0x9F) = 0;
    func_0060E830((s32 *)(frame + 0x50), func_0060E9D0((s32 *)(frame + 0x90), (u8 *)(u8 *)arg1 + 0xC, 0, (s8 *)(frame + 0x9F)), FIELD(frame, s8, 0x9F), 4, (s8 *)(frame + 0x9F));
    arg0->pos[0] = FIELD(frame, s32, 0x90);
    arg0->pos[1] = FIELD(frame, s32, 0x94);
    arg0->pos[2] = FIELD(frame, s32, 0x98);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x50);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk43 = FIELD(arg1, u8, 0x14);
    arg0->unk45 = FIELD(arg1, u8, 0x15);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x90);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x94);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x98);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        temp_v0->act[temp_a0] = FIELD(((u8 *)(u8 *)arg1 + temp_a0), u8, 0);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_a0_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_a0_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_a0_2), s16, 4);
    } while (var_a2_2 < 2);
    return temp_v0;
}


void F2_func_006EBC80(u8 *arg0, u8 *arg1) {
    s32 temp_a2;
    s32 temp_a2_2;
    s32 var_a5;

    s32 var_a5_2;

    var_a5 = 0;
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    do {
        temp_a2 = var_a5 & 0xFFFF;
        var_a5 = (var_a5 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a2], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_a2), u8, 8);
    } while (var_a5 < 4);
    var_a5_2 = 0;
    do {
        temp_a2_2 = (var_a5_2 & 0xFFFF) * 2;
        var_a5_2 = (var_a5_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a2_2], s16, 8) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_a2_2), s16, 0xC);
    } while (var_a5_2 < 2);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760610 = FIELD(arg1, u8, 0x45);
}


Thing *F2_func_006EBD20(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a2;

    s32 var_a2_2;

    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk45 = FIELD(arg1, u8, 0xC);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a2 = 0;
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        temp_v0->act[temp_a0] = FIELD(((u8 *)(u8 *)arg1 + temp_a0), u8, 0);
    } while (var_a2 < 4);
    var_a2_2 = 0;
    do {
        temp_a0_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_a0_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_a0_2), s16, 4);
    } while (var_a2_2 < 2);
    return temp_v0;
}


void F2_func_006EBDD0(u8 *arg0) {
    u8 frame[0x20];
    s32 temp_v1;

    s32 var_a3;

    var_a3 = 0;
    do {
        temp_v1 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a3 < 4);
    FIELD(D_0071A008, s16, 0) = FIELD(arg0, s16, 0x92);
    FIELD(frame, s8, 0x1F) = 0;
    func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &F2_D_00760610, 0, (s8 *)(frame + 0x1F));
}


Thing *F2_func_006EBF20(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x70];

    Thing *temp_v0;

    FIELD(frame, s8, 0x6F) = 0;
    func_0060E9D0((s32 *)(frame + 0x60), (u8 *)(u8 *)arg1 + 4, 0, (s8 *)(frame + 0x6F));
    arg0->pos[0] = FIELD(frame, s32, 0x60);
    arg0->pos[1] = FIELD(frame, s32, 0x64);
    arg0->pos[2] = FIELD(frame, s32, 0x68);
    arg0->room = FIELD(arg1, u8, 0);
    arg0->door = FIELD(arg1, u8, 1);
    arg0->unk3E = FIELD(arg1, s16, 2);
    arg0->leg = FIELD(arg1, u8, 0xB);
    arg0->unk39 = 0;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x60);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x64);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x68);
    temp_v0->scenario = (u16)FIELD(arg1, u8, 0);
    func_00578910(temp_v0, arg0);
    return temp_v0;
}


void F2_func_006EC020(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, u8, 0x20) = (u8)FIELD(arg0, u8, 0xBBB);
    F2_func_006EC7E0(arg0, (EnemySet *) arg1);
}


void F2_func_006EC250(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, u8, 0x20) = (u8)FIELD(arg0, u8, 0xBBB);
    F2_func_006ECA70(arg0, (EnemySet *) arg1);
}


void F2_func_006EC4A0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    F2_func_006ECD30(arg0, (EnemySet *) arg1);
}


Thing *F2_func_006EC4F0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xF0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_a1_2;

    u8 temp_s2;

    FIELD(frame, s8, 0xEF) = 0;
    func_0060E830((s32 *)(frame + 0xB8), func_0060E830((s32 *)(frame + 0xB4), func_0060E830((s32 *)(frame + 0xB0), func_0060E830((s32 *)(frame + 0xAC), func_0060E830((s32 *)(frame + 0xA8), func_0060E830((s32 *)(frame + 0xA4), func_0060E830((s32 *)(frame + 0xA0), func_0060E9D0((s32 *)(frame + 0xE0), (u8 *)(u8 *)arg1 + 0xE, 0, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 4, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 3, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 5, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 1, (s8 *)(frame + 0xEF)), FIELD(frame, s8, 0xEF), 0xA, (s8 *)(frame + 0xEF));
    temp_v1 = FIELD(frame, s32, 0xA4);
    if (temp_v1 & 0x10) {
        FIELD(frame, s32, 0xA4) = temp_v1 | ~0xF;
    }
    temp_v1_2 = FIELD(frame, s32, 0xA8);
    if (temp_v1_2 & 0x10) {
        FIELD(frame, s32, 0xA8) = temp_v1_2 | ~0xF;
    }
    arg0->pos[0] = FIELD(frame, s32, 0xE0);
    arg0->pos[1] = FIELD(frame, s32, 0xE4);
    arg0->pos[2] = FIELD(frame, s32, 0xE8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    arg0->hp = FIELD(arg1, s16, 0xA);
    temp_s2 = arg0->unk45;
    arg0->unk45 = FIELD(arg1, u8, 0x1A);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0xE0);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0xE4);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0xE8);
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0xA0);
    do {
        temp_v1_3 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1_3] = FIELD(((u8 *)(u8 *)arg1 + temp_v1_3), u8, 0);
    } while (var_a1 < 4);
    var_a1_2 = 0;
    do {
        temp_v1_4 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_4), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_4), s16, 4);
    } while (var_a1_2 < 2);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0xC);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0xD);
    temp_v0->unkB1E = FIELD(arg1, u8, 0x19);
    temp_v0->pad143[5] = (u8)FIELD(frame, s32, 0xA4);
    temp_v0->pad143[7] = (u8)FIELD(frame, s32, 0xA8);
    temp_v0->pad140[0] = (u8)FIELD(frame, s32, 0xAC);
    temp_v0->pad140[1] = (u8)FIELD(frame, s32, 0xB0);
    temp_v0->unkB1F = (u8)FIELD(frame, s32, 0xB4);
    temp_v0->unkC2E = (s16)FIELD(frame, s32, 0xB8);
    temp_v0->unk11C = func_00605D80(temp_v0);
    temp_v0->parts[0x21] |= 1;
    if (arg0->unk45 & 8) {
        if (!(temp_s2 & 0xFF & 8)) {
            func_00554600(temp_v0, 3);
        }
    }
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006EC7E0(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 2);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 6) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    F2_D_0076061A[0] = FIELD(arg0, u8, 0xB);
    FIELD(F2_D_0076060A, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_0076061C = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), (u8 *) &D_0071A00C, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4);
    F2_D_0076061B = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        F2_D_0076061B |= 0x80;
    }
    arg1->unk7 = F2_D_0076061B;
    func_00605BA0(arg1);
}


Thing *F2_func_006EC930(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x90];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;

    u8 *temp_s0;

    FIELD(frame, s8, 0x8F) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x40), func_0060E9D0((s32 *)(frame + 0x80), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0x8F)), FIELD(frame, s8, 0x8F), 4, (s8 *)(frame + 0x8F));
    arg0->unk7 = FIELD(arg1, u8, 0x17);
    arg0->unk45 = FIELD(arg1, u8, 0x18);
    arg0->unk20 = (u8)FIELD(frame, s32, 0x40);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->act[3] = FIELD(arg1, u8, 0x16);
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x40);
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0);
    } while (var_a1 < 2);
    var_a1_2 = 0;
    do {
        temp_v1_2 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), s16, 2);
    } while (var_a1_2 < 2);
    F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0x8F), (s8 *)(frame + 0x8F), 0, 4);
    F2_func_006EFF00((u8 *)temp_v0, (s32)FIELD(arg1, u8, 0x17));
    temp_v0->act[2] = 0;
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006ECA70(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 2);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 6) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    F2_D_00760624 = FIELD(arg0, u8, 0xB);
    FIELD(F2_D_0076060A, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_00760626 = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    F2_func_006F0310((s32)arg0, F2_func_006F0310((s32)arg0, func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), (u8 *) &D_0071A00C, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 0, 4), FIELD(frame, s8, 0x3F), (s8 *)(frame + 0x3F), 1, 6);
    F2_D_00760625 = FIELD(arg0, u8, 0xC43);
    if (FIELD(arg0, u8, 0xC42) == 1) {
        F2_D_00760625 |= 0x80;
    }
    arg1->unk7 = F2_D_00760625;
    func_00605BA0(arg1);
}


Thing *F2_func_006ECBE0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x90];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;

    u8 *temp_s0;

    FIELD(frame, s8, 0x8F) = 0;
    temp_s0 = func_0060E830((s32 *)(frame + 0x40), func_0060E9D0((s32 *)(frame + 0x80), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0x8F)), FIELD(frame, s8, 0x8F), 4, (s8 *)(frame + 0x8F));
    arg0->unk7 = FIELD(arg1, u8, 0x21);
    arg0->unk45 = FIELD(arg1, u8, 0x22);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->act[3] = FIELD(arg1, u8, 0x20);
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x40);
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0);
    } while (var_a1 < 2);
    var_a1_2 = 0;
    do {
        temp_v1_2 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), s16, 2);
    } while (var_a1_2 < 2);
    F2_func_006F03B0((s32)temp_v0, F2_func_006F03B0((s32)temp_v0, temp_s0, FIELD(frame, s8, 0x8F), (s8 *)(frame + 0x8F), 0, 4), FIELD(frame, s8, 0x8F), (s8 *)(frame + 0x8F), 1, 6);
    F2_func_006EFF00((u8 *)temp_v0, (s32)FIELD(arg1, u8, 0x21));
    temp_v0->act[2] = 0;
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006ECD30(u8 *arg0, EnemySet *arg1) {
    u8 frame[0x40];
    s16 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a2_2;

    u8 *temp_v0;

    var_a2 = 0;
    arg1->hp = FIELD(arg0, s16, 0x540);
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
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x540);
    F2_D_00760611 = FIELD(arg0, u8, 0x149);
    F2_D_00760610 = FIELD(arg0, u8, 0x14B);
    F2_D_0076061D = FIELD(arg0, u8, 0xB36);
    F2_D_0076061E = arg1->unk45;
    FIELD(frame, s8, 0x3F) = 0;
    F2_D_0076061F = (FIELD(arg0, s32, 0xCB0) & 0x4000) != 0;
    temp_v0 = func_0060E700((s32)FIELD(arg0, u8, 0xB37), func_0060E700((s32)FIELD(arg0, u8, 0x141), func_0060E700((s32)FIELD(arg0, u8, 0x140), func_0060E700((s32)FIELD(arg0, u8, 0x14A), func_0060E700((s32)FIELD(arg0, u8, 0x148), func_0060E700((s32)FIELD(arg0, u8, 0xBBB), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), F2_D_00760612, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 4, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 3, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 5, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 1, (s8 *)(frame + 0x3F));
    temp_a0 = FIELD(arg0, s16, 0xC4C);
    func_0060E700(((temp_a0 >= 0x400) ? 0x3FF : temp_a0 & 0xFFFF) & 0xFFFF, temp_v0, FIELD(frame, s8, 0x3F), 0xA, (s8 *)(frame + 0x3F));
    func_00605BA0(arg1);
}


Thing *F2_func_006ECF10(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xE0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;

    s32 var_a1_2;

    FIELD(frame, s8, 0xDF) = 0;
    func_0060E830((s32 *)(frame + 0xA8), func_0060E830((s32 *)(frame + 0xA4), func_0060E830((s32 *)(frame + 0xA0), func_0060E830((s32 *)(frame + 0x9C), func_0060E830((s32 *)(frame + 0x98), func_0060E830((s32 *)(frame + 0x94), func_0060E830((s32 *)(frame + 0x90), func_0060E9D0((s32 *)(frame + 0xD0), (u8 *)(u8 *)arg1 + 0xE, 0, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 4, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 5, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 5, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 3, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 5, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 1, (s8 *)(frame + 0xDF)), FIELD(frame, s8, 0xDF), 0xA, (s8 *)(frame + 0xDF));
    temp_v1 = FIELD(frame, s32, 0x94);
    if (temp_v1 & 0x10) {
        FIELD(frame, s32, 0x94) = temp_v1 | ~0xF;
    }
    temp_v1_2 = FIELD(frame, s32, 0x98);
    if (temp_v1_2 & 0x10) {
        FIELD(frame, s32, 0x98) = temp_v1_2 | ~0xF;
    }
    arg0->hp = FIELD(arg1, s16, 0xA);
    arg0->unk45 = FIELD(arg1, u8, 0x1A);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    do {
        temp_v1_3 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1_3] = FIELD(((u8 *)(u8 *)arg1 + temp_v1_3), u8, 0);
    } while (var_a1 < 4);
    var_a1_2 = 0;
    do {
        temp_v1_4 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_4), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_4), s16, 4);
    } while (var_a1_2 < 2);
    temp_v0->hp = FIELD(arg1, s16, 0xA);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0xC);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0xD);
    temp_v0->unkB1E = FIELD(arg1, u8, 0x19);
    temp_v0->unkBA3 = (u8)FIELD(frame, s32, 0x90);
    temp_v0->pad143[5] = (u8)FIELD(frame, s32, 0x94);
    temp_v0->pad143[7] = (u8)FIELD(frame, s32, 0x98);
    temp_v0->pad140[0] = (u8)FIELD(frame, s32, 0x9C);
    temp_v0->pad140[1] = (u8)FIELD(frame, s32, 0xA0);
    temp_v0->unkB1F = (u8)FIELD(frame, s32, 0xA4);
    temp_v0->unkC2E = (s16)FIELD(frame, s32, 0xA8);
    temp_v0->unk11C = func_00605D80(temp_v0);
    temp_v0->parts[0x21] |= 1;
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006ED170(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    F2_func_006ED330(arg0, arg1);
}


Thing *F2_func_006ED1C0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0xB0];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;

    u8 *temp_s2;

    FIELD(frame, s8, 0xAF) = 0;
    temp_s2 = func_0060E9D0((s32 *)(frame + 0xA0), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0xAF));
    arg0->pos[0] = FIELD(frame, s32, 0xA0);
    arg0->pos[1] = FIELD(frame, s32, 0xA4);
    arg0->pos[2] = FIELD(frame, s32, 0xA8);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 6);
    arg0->unk7 = FIELD(arg1, u8, 0x11);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0xA0);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0xA4);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0xA8);
    temp_v0->rot[1] = FIELD(arg1, s16, 6);
    temp_v0->unkB1E = FIELD(arg1, u8, 0x10);
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0);
    } while (var_a1 < 2);
    var_a1_2 = 0;
    do {
        temp_v1_2 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), s16, 2);
    } while (var_a1_2 < 2);
    func_0060E830((s32 *)(frame + 0x60), temp_s2, FIELD(frame, s8, 0xAF), 2, (s8 *)(frame + 0xAF));
    temp_v0->unkB1F = (u8)FIELD(frame, s32, 0x60);
    F2_func_006EFF00((u8 *)temp_v0, (s32)FIELD(arg1, u8, 0x11));
    temp_v0->unkB24 = temp_v0->target;
    temp_v0->act[2] = 0;
    return temp_v0;
}


void F2_func_006ED330(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a2_2;

    u8 *temp_v1_3;

    var_a2 = 0;
    do {
        temp_v1 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1], u8, 4) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_v1), u8, 8);
    } while (var_a2 < 2);
    var_a2_2 = 0;
    do {
        temp_v1_2 = (var_a2_2 & 0xFFFF) * 2;
        var_a2_2 = (var_a2_2 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_v1_2], s16, 6) = (s16)FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s16, 0xC);
    } while (var_a2_2 < 2);
    FIELD(F2_D_0076060A, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_00760614[0] = FIELD(arg0, u8, 0xB36);
    FIELD(frame, s8, 0x3F) = 0;
    func_0060E700((s32)FIELD(arg0, u8, 0xB37), func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), (u8 *) &D_0071A00C, 0, (s8 *)(frame + 0x3F)), FIELD(frame, s8, 0x3F), 2, (s8 *)(frame + 0x3F));
    F2_D_00760615 = FIELD(arg0, u8, 0xC43);
    temp_v1_3 = FIELD(arg0, u8 *, 0x24);
    if ((temp_v1_3 != NULL) && (FIELD(temp_v1_3, u8, 2) == 1)) {
        F2_D_00760615 |= 0x80;
    }
    FIELD(arg1, u8, 7) = (u8)F2_D_00760615;
}


Thing *F2_func_006ED460(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x90];
    Thing *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;

    u8 *temp_s0;

    FIELD(frame, s8, 0x8F) = 0;
    temp_s0 = func_0060E9D0((s32 *)(frame + 0x80), (u8 *)(u8 *)arg1 + 8, 0, (s8 *)(frame + 0x8F));
    arg0->unk7 = FIELD(arg1, u8, 0x11);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->unkB1E = FIELD(arg1, u8, 0x10);
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0);
    } while (var_a1 < 2);
    var_a1_2 = 0;
    do {
        temp_v1_2 = (var_a1_2 & 0xFFFF) * 2;
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(((u8 *)temp_v0 + temp_v1_2), s16, 0xC) = (s16)FIELD(((u8 *)(u8 *)arg1 + temp_v1_2), s16, 2);
    } while (var_a1_2 < 2);
    func_0060E830((s32 *)(frame + 0x40), temp_s0, FIELD(frame, s8, 0x8F), 2, (s8 *)(frame + 0x8F));
    temp_v0->unkB1F = (u8)FIELD(frame, s32, 0x40);
    F2_func_006EFF00((u8 *)temp_v0, (s32)FIELD(arg1, u8, 0x11));
    temp_v0->unkB24 = temp_v0->target;
    temp_v0->act[2] = 0;
    return temp_v0;
}


void F2_func_006ED570(u8 *arg0, u8 *arg1) {
    D_0071A004 = FIELD(arg0, u8, 6);
    D_0071A005 = FIELD(arg0, u8, 0xC48);
    FIELD(arg1, u8, 0x2A) = (u8)D_0071A005;
}


Thing *F2_func_006ED5A0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->unk2A = FIELD(arg1, u8, 1);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkC2B = FIELD(arg1, u8, 1);
    return temp_v0;
}


Thing *F2_func_006ED5F0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x70];

    Thing *temp_v0;

    FIELD(frame, s8, 0x6F) = 0;
    func_0060E9D0((s32 *)(frame + 0x60), (u8 *)(u8 *)arg1 + 2, 0, (s8 *)(frame + 0x6F));
    arg0->pos[0] = FIELD(frame, s32, 0x60);
    arg0->pos[1] = FIELD(frame, s32, 0x64);
    arg0->pos[2] = FIELD(frame, s32, 0x68);
    arg0->room = FIELD(arg1, u8, 0);
    arg0->door = FIELD(arg1, u8, 1);
    arg0->unk39 = 0;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x60);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x64);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x68);
    temp_v0->scenario = (u16)FIELD(arg1, u8, 0);
    func_00578910(temp_v0, arg0);
    return temp_v0;
}


void F2_func_006ED6E0(u8 *arg0, u8 *arg1) {
    D_0071A004 = FIELD(arg0, u8, 6);
    D_0071A005 = FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0);
    FIELD(arg1, u8, 0x39) = (u8)D_0071A005;
}


s32 F2_func_006ED730(u8 *arg0, u8 *arg1) {
    FIELD(arg0, u8, 0x39) = (u8)FIELD(arg1, u8, 1);
    return 0;
}


void F2_func_006ED740(u8 *arg0, u8 *arg1) {
    u8 frame[0x20];

    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(frame, s8, 0x1F) = 0;
    func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0x38), &D_0071A004, 0, (s8 *)(frame + 0x1F));
}


s32 F2_func_006ED7B0(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];


    FIELD(frame, s8, 0x2F) = 0;
    func_0060E9D0((s32 *)(frame + 0x20), arg1, 0, (s8 *)(frame + 0x2F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x20);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x24);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x28);
    FIELD(arg0, s8, 0x39) = 0;
    return 0;
}


Thing *F2_func_006ED810(EnemySet *arg0) {
    Thing *temp_v0;

    arg0->hp = -1;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->act[0] = 2;
    temp_v0->act[1] = 0;
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unk1D8 = (u8 *) *D_0023A7F4;
    temp_v0->hp = -1;
    return temp_v0;
}


void F2_func_006ED870(u8 *arg0, u8 *arg1) {
    s32 temp_a1;

    s32 var_a4;

    var_a4 = 0;
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    do {
        temp_a1 = var_a4 & 0xFFFF;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a1], u8, 0xA) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_a1), u8, 8);
    } while (var_a4 < 4);
    FIELD(&D_0071A004, s16, 0) = FIELD(arg0, s16, 0xC);
    D_0071A006 = (u16)FIELD(arg0, s16, 0x12);
    D_0071A008[0] = FIELD(arg0, u8, 0xC43);
}


Thing *F2_func_006ED8D0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_a0;

    s32 var_a2;

    temp_v0 = func_0060D670(arg0);
    var_a2 = 0;
    if (temp_v0 == NULL) {
        return NULL;
    }
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        temp_v0->act[temp_a0] = FIELD(((u8 *)(u8 *)arg1 + temp_a0), u8, 6);
    } while (var_a2 < 4);
    temp_v0->unkC = FIELD(arg1, s16, 0);
    temp_v0->unk12 = FIELD(arg1, s16, 2);
    temp_v0->unkC26 = FIELD(arg1, u8, 4);
    return temp_v0;
}


void F2_func_006ED940(u8 *arg0) {
    D_0071A004 = FIELD(arg0, u8, 0xCB7);
    D_0071A005 = FIELD(arg0, u8, 0xCB6);
}


Thing *F2_func_006ED960(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkC9B = FIELD(arg1, u8, 0);
    temp_v0->unkC9A = (s8)FIELD(arg1, u8, 1);
    return temp_v0;
}


void F2_func_006ED9B0(u8 *arg0) {
    D_0071A004 = FIELD((F2_D_00760670 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0);
}


s32 F2_func_006ED9E0(u8 *arg0, u8 *arg1) {
    FIELD(arg0, u8, 0x40) = (u8) *arg1;
    return 0;
}


Thing *F2_func_006ED9F0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x70];

    Thing *temp_v0;

    FIELD(frame, s8, 0x6F) = 0;
    func_0060E9D0((s32 *)(frame + 0x60), (u8 *)(u8 *)arg1 + 4, 0, (s8 *)(frame + 0x6F));
    arg0->pos[0] = FIELD(frame, s32, 0x60);
    arg0->pos[1] = FIELD(frame, s32, 0x64);
    arg0->pos[2] = FIELD(frame, s32, 0x68);
    arg0->room = FIELD(arg1, u8, 0);
    arg0->door = FIELD(arg1, u8, 1);
    arg0->unk3E = FIELD(arg1, s16, 2);
    arg0->unk39 = 0;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(frame, s32, 0x60);
    temp_v0->pos[1] = (f32)FIELD(frame, s32, 0x64);
    temp_v0->pos[2] = (f32)FIELD(frame, s32, 0x68);
    temp_v0->scenario = (u16)FIELD(arg1, u8, 0);
    func_00578910(temp_v0, arg0);
    return temp_v0;
}


void F2_func_006EDAE0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    FIELD(F2_D_00760614, s16, 0) = FIELD(arg0, s16, 0x92);
    D_0071A00C = (u16)(s32)FIELD(arg0, f32, 0xC60);
    FIELD(D_0071A00E, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0xC64);
    FIELD(&F2_D_00760610, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0xC68);
    FIELD(F2_D_00760616, s16, 0) = FIELD(arg0, s16, 0xE);
    F2_D_00760618[0] = FIELD(arg0, u8, 8);
    F2_D_00760619 = FIELD(arg0, u8, 9);
    F2_D_0076061A[0] = FIELD(arg0, u8, 0xCB7);
    F2_D_0076061B = (u8)FIELD(arg0, u16, 0x1F2);
    F2_func_006F04C0(arg0, (u16 *) &F2_D_0076061C);
}


Thing *F2_func_006EDC10(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 var_a1;

    u8 *temp_a0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 0x10);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    if (arg0->type != 0x21) {
        temp_v0->unkE = FIELD(arg1, s16, 0x12);
    } else {
        FIELD(temp_v0, s8, 0xD83) = 1;
        FIELD(temp_v0, s16, 0xD6E) = (s16)FIELD(arg1, s16, 0x12);
    }
    temp_v0->act[0] = FIELD(arg1, u8, 0x14);
    temp_v0->act[1] = FIELD(arg1, u8, 0x15);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkC9B = FIELD(arg1, u8, 0x16);
    temp_v0->unkC44[0] = (f32)FIELD(arg1, s16, 8);
    temp_v0->unkC44[1] = (f32)FIELD(arg1, s16, 0xA);
    temp_v0->unkC44[2] = (f32)FIELD(arg1, s16, 0xC);
    func_0060EE50(temp_v0, (u16 *)((u8 *)(u8 *)arg1 + 0x18));
    switch (temp_v0->kind) {
    case 0x21:
        FIELD(temp_v0, f32, 0xD30) = (f32)temp_v0->unkC44[0];
        FIELD(temp_v0, f32, 0xD34) = (f32)temp_v0->unkC44[1];
        FIELD(temp_v0, f32, 0xD38) = (f32)temp_v0->unkC44[2];
        if ((temp_v0->act[0] == 1) && (temp_v0->act[1] == 6)) {
            return temp_v0;
        }
    default:
block_15:
        var_a1 = 0;
        do {
            temp_a0 = (u8 *)temp_v0 + (var_a1 & 0xFFFF);
            var_a1 = (var_a1 + 1) & 0xFFFF;
            FIELD(temp_a0, u8, 0xCDA) = (u8)FIELD(temp_a0, u8, 8);
        } while (var_a1 < 4);
        temp_v0->pull.unkC = 0;
        temp_v0->pull.unkE = FIELD(arg1, s16, 0x12);
        temp_v0->pull.rot = FIELD(arg1, s16, 0x10);
        temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
        temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
        temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
        if (F2_func_006F0480((u8 *)temp_v0) != 0) {
            F2_func_006F04A0((u8 *)temp_v0);
        } else {
            temp_v0->rot[1] = temp_v0->pull.rot;
            temp_v0->pos[0] = temp_v0->pull.pos[0];
            temp_v0->pos[1] = temp_v0->pull.pos[1];
            temp_v0->pos[2] = temp_v0->pull.pos[2];
        }
        return temp_v0;
    case 0x29:
        FIELD(temp_v0, s16, 0xD68) = (s16)FIELD(arg1, u8, 0x17);
        goto block_15;
    case 0x2B:
        FIELD(temp_v0, s8, 0xD81) = 1;
        goto block_15;
    }
}


void F2_func_006EDE40(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    F2_D_00760610 = FIELD(arg0, u8, 8);
    F2_D_00760611 = FIELD(arg0, u8, 9);
    F2_func_006F04C0(arg0, (u16 *) F2_D_00760612);
    if (FIELD(arg0, u8, 3) == 0x2B) {
        FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0xD6E);
    }
}


Thing *F2_func_006EDF40(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->act[0] = FIELD(arg1, u8, 0xC);
    temp_v0->act[1] = FIELD(arg1, u8, 0xD);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    func_0060EE50(temp_v0, (u16 *)((u8 *)(u8 *)arg1 + 0xE));
    if (temp_v0->kind == 0x2B) {
        FIELD(temp_v0, s16, 0xD6E) = (s16)FIELD(arg1, s16, 0xA);
    }
    return temp_v0;
}


void F2_func_006EE020(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0xE);
    F2_D_00760610 = FIELD(arg0, u8, 8);
    F2_D_00760611 = FIELD(arg0, u8, 9);
}


Thing *F2_func_006EE0E0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 var_a1;

    u8 *temp_a0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    temp_v0->unkE = FIELD(arg1, s16, 0xA);
    temp_v0->act[0] = FIELD(arg1, u8, 0xC);
    temp_v0->act[1] = FIELD(arg1, u8, 0xD);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    do {
        temp_a0 = (u8 *)temp_v0 + (var_a1 & 0xFFFF);
        var_a1 = (var_a1 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 0xCDA) = (u8)FIELD(temp_a0, u8, 8);
    } while (var_a1 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.unkE = FIELD(arg1, s16, 0xA);
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    return temp_v0;
}


void F2_func_006EE220(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    F2_D_0076061D = FIELD(arg1, u8, 0x45);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x92);
    F2_D_00760616[0] = FIELD(arg0, u8, 0x148);
    F2_D_00760617 = FIELD(arg0, u8, 0x149);
    F2_D_00760618[0] = FIELD(arg0, u8, 0x14A);
    F2_D_00760619 = FIELD(arg0, u8, 0x14B);
    F2_D_0076061A[0] = FIELD(arg0, u8, 0x141);
    F2_D_0076061C = FIELD(arg0, u8, 0x13E);
    F2_D_0076061B = FIELD(arg0, u8, 0xB37);
    F2_D_00760614[0] = FIELD(arg0, u8, 9);
    FIELD(&F2_D_00760610, s16, 0) = FIELD(arg0, s16, 0x540);
    FIELD(F2_D_00760612, s16, 0) = FIELD(arg0, s16, 0xC4C);
}


Thing *F2_func_006EE350(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 0xA);
    arg0->hp = FIELD(arg1, s16, 0xC);
    arg0->unk45 = FIELD(arg1, u8, 0x19);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->parts[0x21] |= 1;
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 0xA);
    temp_v0->hp = FIELD(arg1, s16, 0xC);
    temp_v0->act[0] = 3;
    temp_v0->act[1] = FIELD(arg1, u8, 0x10);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->pad143[5] = FIELD(arg1, u8, 0x12);
    temp_v0->pad143[6] = FIELD(arg1, u8, 0x13);
    temp_v0->pad143[7] = FIELD(arg1, u8, 0x14);
    temp_v0->pad143[8] = FIELD(arg1, u8, 0x15);
    temp_v0->pad140[1] = FIELD(arg1, u8, 0x16);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 0x18);
    temp_v0->unkB1F = FIELD(arg1, u8, 0x17);
    temp_v0->unkC2E = FIELD(arg1, s16, 0xE);
    return temp_v0;
}


void F2_func_006EE470(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A006, u8, 0) = FIELD(arg0, u8, 0x148);
    F2_D_00760607 = FIELD(arg0, u8, 0x149);
    D_0071A008[0] = FIELD(arg0, u8, 0x14A);
    F2_D_00760609 = FIELD(arg0, u8, 0x14B);
    F2_D_0076060A[0] = FIELD(arg0, u8, 0x141);
    FIELD(&D_0071A00C, u8, 0) = FIELD(arg0, u8, 0x13E);
    D_0071A00B = FIELD(arg0, u8, 0xB37);
}


Thing *F2_func_006EE520(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->hp = FIELD(arg1, s16, 0xC);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkD55 = 1;
    temp_v0->hp = FIELD(arg1, s16, 0);
    temp_v0->pad143[5] = FIELD(arg1, u8, 2);
    temp_v0->pad143[6] = FIELD(arg1, u8, 3);
    temp_v0->pad143[7] = FIELD(arg1, u8, 4);
    temp_v0->pad143[8] = FIELD(arg1, u8, 5);
    temp_v0->pad140[1] = FIELD(arg1, u8, 6);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 8);
    temp_v0->unkB1F = FIELD(arg1, u8, 7);
    return temp_v0;
}


void F2_func_006EE5A0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    FIELD(F2_D_00760614, s16, 0) = FIELD(arg0, s16, 0x92);
    FIELD(F2_D_00760616, s16, 0) = FIELD(arg0, s16, 0x540);
    FIELD(F2_D_00760618, s16, 0) = FIELD(arg0, s16, 0xE);
    F2_D_00760622 = FIELD(arg0, u8, 8);
    F2_D_00760623 = FIELD(arg0, u8, 9);
    F2_D_00760624 = 0;
    F2_D_00760625 = FIELD(arg0, u8, 0xB);
    F2_D_00760626 = FIELD(arg0, u8, 0xC43);
    D_0071A00C = (u16)(s32)FIELD(arg0, f32, 0xC60);
    FIELD(D_0071A00E, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0xC64);
    FIELD(&F2_D_00760610, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0xC68);
    F2_D_00760627 = FIELD(FIELD(arg0, u8 *, 0x24), u8, 2);
    F2_func_006F04C0(arg0, (u16 *) F2_D_0076061A);
}


Thing *F2_func_006EE700(EnemySet *arg0, u8 *arg1) {
    DrawObjFull *var_v0;

    Thing *temp_v0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 0x10);
    arg0->hp = FIELD(arg1, s16, 0x12);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkE = FIELD(arg1, s16, 0x14);
    temp_v0->act[0] = FIELD(arg1, u8, 0x1E);
    temp_v0->act[1] = FIELD(arg1, u8, 0x1F);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = FIELD(arg1, u8, 0x21);
    temp_v0->unkC26 = FIELD(arg1, u8, 0x22);
    temp_v0->unkC44[0] = (f32)FIELD(arg1, s16, 8);
    temp_v0->unkC44[1] = (f32)FIELD(arg1, s16, 0xA);
    temp_v0->unkC44[2] = (f32)FIELD(arg1, s16, 0xC);
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 0x10);
    switch (FIELD(arg1, u8, 0x23)) {
    case 0:
        var_v0 = &D_00476DD0[temp_v0->unkC26];
        break;
    case 2:
        var_v0 = (DrawObjFull *) &D_003FFCA0[temp_v0->unkC26];
        break;
    default:
        var_v0 = D_00476DD0;
        break;
    }
    temp_v0->target = var_v0;
    func_0060EE50(temp_v0, (u16 *)((u8 *)(u8 *)arg1 + 0x16));
    return temp_v0;
}


void F2_func_006EE890(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x12);
    F2_D_00760610 = FIELD(arg0, u8, 8);
    F2_D_00760611 = FIELD(arg0, u8, 9);
    F2_D_00760612[0] = FIELD(arg0, u8, 0xCB7);
    if (FIELD(arg0, u8, 3) == 0x2B) {
        F2_D_00760613 = FIELD(arg0, u8, 0xD3A);
    }
}


Thing *F2_func_006EE980(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->unk12 = FIELD(arg1, s16, 0xA);
    temp_v0->unkC9B = FIELD(arg1, u8, 0xE);
    func_00602250(temp_v0->unkC44, temp_v0->unkC9B);
    temp_v0->act[0] = FIELD(arg1, u8, 0xC);
    temp_v0->act[1] = FIELD(arg1, u8, 0xD);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    if (temp_v0->kind == 0x2B) {
        temp_v0->unkD1C[5] = FIELD(arg1, u8, 0xF);
    }
    return temp_v0;
}


void F2_func_006EEA70(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(arg1, u8, 0x45) = (u8)(FIELD(arg1, u8, 0x45) | 1);
    D_0071A004 = FIELD(arg0, u8, 0xD00);
}


Thing *F2_func_006EEAE0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->hp = -1;
    arg0->unk45 = 1;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unk32 = 0xFF;
    temp_v0->parts[0x21] |= 1;
    temp_v0->padCD0[0x18] = *arg1;
    temp_v0->act[0] = 4;
    temp_v0->act[1] = 0;
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->hp = -1;
    return temp_v0;
}


void F2_func_006EEB60(u8 *arg0, u8 *arg1) {
    s64 temp_a1;
    s64 var_a4;

    u8 *temp_v1;

    var_a4 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    do {
        temp_a1 = (s16)(var_a4);
        temp_v1 = (u8 *)(u8 *)arg0 + temp_a1;
        var_a4 = (s16)((var_a4 + 1));
        FIELD(&D_0071A000[temp_a1], u8, 0xE) = (u8)FIELD(temp_v1, u8, 8);
    } while (var_a4 < 4);
}


Thing *F2_func_006EEC40(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;

    u8 *temp_a0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0xA);
    } while (var_a1 < 4);
    temp_v0->act[2] = 0;
    if ((temp_v0->kind == 0x29) || (var_a1_2 = 0, (temp_v0->kind == 0x2B))) {
        temp_v0->pos[0] = (f32)arg0->pos[0];
        temp_v0->pos[1] = (f32)arg0->pos[1];
        temp_v0->pos[2] = (f32)arg0->pos[2];
        return temp_v0;
    }
    do {
        temp_a0 = (u8 *)temp_v0 + (var_a1_2 & 0xFFFF);
        var_a1_2 = (var_a1_2 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 0xCDA) = (u8)FIELD(temp_a0, u8, 8);
    } while (var_a1_2 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    return temp_v0;
}


void F2_func_006EEDC0(u8 *arg0, u8 *arg1) {
    s32 temp_a1;

    s32 var_a4;

    var_a4 = 0;
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    do {
        temp_a1 = var_a4 & 0xFFFF;
        var_a4 = (var_a4 + 1) & 0xFFFF;
        FIELD(&D_0071A000[temp_a1], u8, 0xE) = (u8)FIELD(((u8 *)(u8 *)arg0 + temp_a1), u8, 8);
    } while (var_a4 < 4);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    F2_D_00760612[0] = FIELD(arg0, u8, 0xCB7);
    F2_D_00760613 = FIELD(arg0, u8, 0xCB6);
    F2_D_00760614[0] = FIELD(arg0, u8, 0xBC7);
    F2_D_00760615 = FIELD(arg0, u8, 0xBC6);
}


Thing *F2_func_006EEEC0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s64 var_a1_2;

    u8 *temp_a0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    var_a1 = 0;
    do {
        temp_v1 = var_a1 & 0xFFFF;
        var_a1 = (var_a1 + 1) & 0xFFFF;
        temp_v0->act[temp_v1] = FIELD(((u8 *)(u8 *)arg1 + temp_v1), u8, 0xA);
    } while (var_a1 < 4);
    temp_v0->unkC9B = FIELD(arg1, u8, 0xE);
    temp_v0->unkC9A = (s8)FIELD(arg1, u8, 0xF);
    func_00602250(temp_v0->unkC44, temp_v0->unkC9B);
    var_a1_2 = 0;
    do {
        temp_a0 = (u8 *)temp_v0 + ((s16)(var_a1_2));
        var_a1_2 = (s16)((var_a1_2 + 1));
        FIELD(temp_a0, u8, 0xCDA) = (u8)FIELD(temp_a0, u8, 8);
    } while (var_a1_2 < 4);
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    if (temp_v0->kind == 0x21) {
        temp_v0->unkBAC[3] = FIELD(arg1, u8, 0x10);
        temp_v0->unkBAC[2] = FIELD(arg1, u8, 0x11);
        func_00602250((f32 *) &temp_v0->pushB.unk2[0xC], temp_v0->unkC39);
    }
    return temp_v0;
}


void F2_func_006EF040(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A004, s16, 0) = FIELD(arg0, s16, 0x540);
    FIELD(&D_0071A006, u8, 0) = FIELD(arg0, u8, 0x148);
    F2_D_00760607 = FIELD(arg0, u8, 0x149);
    D_0071A008[0] = FIELD(arg0, u8, 0x14A);
    F2_D_00760609 = FIELD(arg0, u8, 0x14B);
    F2_D_0076060A[0] = FIELD(arg0, u8, 0x141);
    FIELD(&D_0071A00C, u8, 0) = FIELD(arg0, u8, 0x13E);
    D_0071A00B = FIELD(arg0, u8, 0xB37);
}


Thing *F2_func_006EF0F0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->hp = FIELD(arg1, s16, 0);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkD2C = 1;
    temp_v0->hp = FIELD(arg1, s16, 0);
    temp_v0->pad143[5] = FIELD(arg1, u8, 2);
    temp_v0->pad143[6] = FIELD(arg1, u8, 3);
    temp_v0->pad143[7] = FIELD(arg1, u8, 4);
    temp_v0->pad143[8] = FIELD(arg1, u8, 5);
    temp_v0->pad140[1] = FIELD(arg1, u8, 6);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 8);
    temp_v0->unkB1F = FIELD(arg1, u8, 7);
    return temp_v0;
}


void F2_func_006EF170(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg0, s16, 0x540) = -1;
    FIELD(arg1, s16, 0x1C) = -1;
    FIELD(arg1, s8, 0x45) = 1;
    D_0071A004 = FIELD(arg0, u8, 9);
    D_0071A00B = FIELD(arg0, u8, 0xB37);
    D_0071A005 = FIELD(arg0, u8, 0x140);
    FIELD(&D_0071A006, u8, 0) = FIELD(arg0, u8, 0x148);
    F2_D_00760607 = FIELD(arg0, u8, 0x149);
    D_0071A008[0] = FIELD(arg0, u8, 0x14A);
    F2_D_00760609 = FIELD(arg0, u8, 0x14B);
    F2_D_0076060A[0] = FIELD(arg0, u8, 0x141);
    FIELD(&D_0071A00C, u8, 0) = FIELD(arg0, u8, 0x13E);
}


Thing *F2_func_006EF240(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->hp = -1;
    arg0->unk45 = 1;
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unk32 = 0xFF;
    temp_v0->parts[0x21] |= 1;
    temp_v0->act[0] = 4;
    temp_v0->act[1] = FIELD(arg1, u8, 0);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->pos[0] = (f32)arg0->pos[0];
    temp_v0->pos[1] = (f32)arg0->pos[1];
    temp_v0->pos[2] = (f32)arg0->pos[2];
    temp_v0->unkB1F = FIELD(arg1, u8, 7);
    temp_v0->pad140[0] = FIELD(arg1, u8, 1);
    temp_v0->pad143[5] = FIELD(arg1, u8, 2);
    temp_v0->pad143[6] = FIELD(arg1, u8, 3);
    temp_v0->pad143[7] = FIELD(arg1, u8, 4);
    temp_v0->pad143[8] = FIELD(arg1, u8, 5);
    temp_v0->pad140[1] = FIELD(arg1, u8, 6);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 8);
    temp_v0->hp = -1;
    return temp_v0;
}


void F2_func_006EF330(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(arg1, s16, 0x1C) = (s16)FIELD(arg0, s16, 0x540);
    D_0071A00E[0] = FIELD(arg0, u8, 8);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    D_0071A00F = FIELD(arg0, u8, 0xAD0);
}


Thing *F2_func_006EF3F0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;
    s32 var_a1;

    u8 *temp_a0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->unkAD0 = FIELD(arg1, u8, 0xB);
    if (temp_v0->act[0] == 7) {
        return temp_v0;
    }
    var_a1 = 0;
    temp_v0->act[0] = FIELD(arg1, u8, 0xA);
    temp_v0->act[1] = 0;
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    do {
        temp_a0 = (u8 *)temp_v0 + (var_a1 & 0xFFFF);
        var_a1 = (var_a1 + 1) & 0xFFFF;
        FIELD(temp_a0, u8, 0xCDA) = (u8)FIELD(temp_a0, u8, 8);
    } while (var_a1 < 4);
    temp_v0->pull.unkC = 0;
    temp_v0->pull.rot = FIELD(arg1, s16, 8);
    temp_v0->pull.pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pull.pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pull.pos[2] = (f32)FIELD(arg1, s16, 4);
    if (F2_func_006F0480((u8 *)temp_v0) != 0) {
        F2_func_006F04A0((u8 *)temp_v0);
    } else {
        temp_v0->rot[1] = temp_v0->pull.rot;
        temp_v0->pos[0] = temp_v0->pull.pos[0];
        temp_v0->pos[1] = temp_v0->pull.pos[1];
        temp_v0->pos[2] = temp_v0->pull.pos[2];
    }
    return temp_v0;
}


void F2_func_006EF530(u8 *arg0, u8 *arg1) {
    s16 temp_v1;

    D_0071A004 = FIELD(arg0, u8, 8);
    D_0071A005 = FIELD(arg0, u8, 9);
    temp_v1 = FIELD(arg0, s16, 0x540);
    FIELD(arg1, s16, 0x1C) = temp_v1;
    D_0071A006 = (u16)temp_v1;
}


Thing *F2_func_006EF560(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->act[0] = FIELD(arg1, u8, 0);
    temp_v0->act[1] = FIELD(arg1, u8, 1);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    arg0->hp = FIELD(arg1, s16, 2);
    temp_v0->hp = arg0->hp;
    return temp_v0;
}


s32 F2_func_006EF5D0(u8 *arg0, u8 *arg1) {
    D_00386310[*arg0] = *arg1;
    return 0;
}


void F2_func_006EF5F0(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    FIELD(D_0071A00E, s16, 0) = FIELD(arg0, s16, 0x12);
    F2_D_00760610 = FIELD(arg0, u8, 9);
    F2_D_00760611 = FIELD(arg0, u8, 0xD0A);
}


Thing *F2_func_006EF6B0(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    temp_v0->unk12 = FIELD(arg1, s16, 0xA);
    temp_v0->padCD0[0x22] = FIELD(arg1, u8, 0xD);
    temp_v0->act[0] = 2;
    temp_v0->act[1] = FIELD(arg1, u8, 0xC);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    return temp_v0;
}


s32 F2_func_006EF770(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, u8, 0x2A) = (u8)FIELD(arg1, u8, 7);
    return 0;
}


s32 F2_func_006EF7E0(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, s16, 0x1C) = (s16)FIELD(arg1, s16, 8);
    FIELD(arg0, u8, 0x45) = (u8)FIELD(arg1, u8, 0xA);
    FIELD(arg0, u8, 0x40) = (u8)FIELD(arg1, u8, 7);
    if ((FIELD(arg0, u8, 2) == 1) && (FIELD(arg0, u8, 0x46) == 1)) {
        FIELD(arg0, s8, 0x39) = 0;
    }
    return 0;
}


s32 F2_func_006EF880(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, s16, 0x1C) = (s16)FIELD(arg1, s16, 8);
    FIELD(arg0, u8, 0x45) = (u8)FIELD(arg1, u8, 0xA);
    FIELD(arg0, u8, 0x40) = (u8)FIELD(arg1, u8, 7);
    return 0;
}


s32 F2_func_006EF900(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, u8, 0x2A) = (u8)FIELD(arg1, u8, 7);
    FIELD(arg0, u8, 0x40) = (u8)FIELD(arg1, u8, 8);
    return 0;
}


void F2_func_006EF970(u8 *arg0, u8 *arg1) {
    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0x38);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0x3C);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0x40);
    FIELD(arg1, s32, 0xC) = (s32)FIELD(arg0, s16, 0x92);
    FIELD(&D_0071A004, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x38);
    D_0071A006 = (u16)(s32)FIELD(arg0, f32, 0x3C);
    FIELD(D_0071A008, s16, 0) = (s16)(s32)FIELD(arg0, f32, 0x40);
    D_0071A00C = (u16)FIELD(arg0, s16, 0x92);
    F2_D_00760616[0] = FIELD(arg0, u8, 8);
    F2_D_00760617 = FIELD(arg0, u8, 9);
    F2_D_00760618[0] = FIELD(arg0, u8, 0xB);
    F2_D_00760618[0] = FIELD(arg0, u8, 0xD8B);
    F2_D_00760619 = FIELD(arg0, u8, 0xC43);
    F2_func_006F04C0(arg0, (u16 *) D_0071A00E);
}


Thing *F2_func_006EFA50(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    arg0->pos[0] = (s32)FIELD(arg1, s16, 0);
    arg0->pos[1] = (s32)FIELD(arg1, s16, 2);
    arg0->pos[2] = (s32)FIELD(arg1, s16, 4);
    arg0->rot[1] = (s32)FIELD(arg1, s16, 8);
    temp_v0->pos[0] = (f32)FIELD(arg1, s16, 0);
    temp_v0->pos[1] = (f32)FIELD(arg1, s16, 2);
    temp_v0->pos[2] = (f32)FIELD(arg1, s16, 4);
    temp_v0->rot[1] = FIELD(arg1, s16, 8);
    FIELD(temp_v0, u8, 0xD8B) = (u8)FIELD(arg1, u8, 0x14);
    temp_v0->act[0] = FIELD(arg1, u8, 0x12);
    temp_v0->act[1] = FIELD(arg1, u8, 0x13);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkC25 = 0;
    temp_v0->unkC26 = FIELD(arg1, u8, 0x15);
    temp_v0->target = &D_00476DD0[temp_v0->unkC26];
    func_0060EE50(temp_v0, (u16 *)((u8 *)(u8 *)arg1 + 0xA));
    return temp_v0;
}


void F2_func_006EFB60(u8 *arg0, EnemySet *arg1) {
    D_0071A005 = arg1->unk45;
    D_0071A004 = FIELD(arg0, u8, 0xC43);
    func_00605BA0(arg1);
}


Thing *F2_func_006EFB80(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    arg0->unk45 = FIELD(arg1, u8, 1);
    temp_v0->unkC26 = FIELD(arg1, u8, 0);
    temp_v0->target = &D_00476DD0[temp_v0->unkC26];
    func_00605A10(temp_v0);
    return temp_v0;
}


void F2_func_006EFC10(s32 a0, s32 a1) {
    F2_func_006EF170((u8 *) a0, (u8 *) a1);
}


Thing *F2_func_006EFC20(EnemySet *arg0, u8 *arg1) {
    Thing *temp_v0;

    temp_v0 = func_0060D670(arg0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    if (temp_v0->act[0] == 4) {
        return temp_v0;
    }
    arg0->hp = -1;
    temp_v0->unk32 = 0xFF;
    temp_v0->parts[0x21] |= 1;
    temp_v0->act[0] = 4;
    temp_v0->act[1] = FIELD(arg1, u8, 0);
    temp_v0->act[2] = 0;
    temp_v0->act[3] = 0;
    temp_v0->unkB1F = FIELD(arg1, u8, 7);
    temp_v0->pad140[0] = FIELD(arg1, u8, 1);
    temp_v0->pad143[5] = FIELD(arg1, u8, 2);
    temp_v0->pad143[6] = FIELD(arg1, u8, 3);
    temp_v0->pad143[7] = FIELD(arg1, u8, 4);
    temp_v0->pad143[8] = FIELD(arg1, u8, 5);
    temp_v0->pad140[1] = FIELD(arg1, u8, 6);
    temp_v0->pad120[0x1E] = FIELD(arg1, u8, 8);
    temp_v0->hp = -1;
    return temp_v0;
}


void F2_func_006EFCF0(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];

    FIELD(arg1, s32, 0x10) = (s32)FIELD(arg0, f32, 0xC60);
    FIELD(arg1, s32, 0x14) = (s32)FIELD(arg0, f32, 0xC64);
    FIELD(arg1, s32, 0x18) = (s32)FIELD(arg0, f32, 0xC68);
    FIELD(arg1, u8, 0x2A) = (u8)FIELD(arg0, u8, 0xC48);
    D_0071A00B = FIELD(arg0, u8, 0xC48);
    FIELD(frame, s8, 0x2F) = 0;
    func_0060E940((f32 *)((u8 *)(u8 *)arg0 + 0xC60), &D_0071A004, 0, (s8 *)(frame + 0x2F));
    FIELD(&D_0071A00C, u8, 0) = FIELD(arg0, u8, 9);
}


s32 F2_func_006EFD90(u8 *arg0, u8 *arg1) {
    u8 frame[0x40];


    FIELD(frame, s8, 0x3F) = 0;
    func_0060E9D0((s32 *)(frame + 0x30), arg1, 0, (s8 *)(frame + 0x3F));
    FIELD(arg0, s32, 0x10) = FIELD(frame, s32, 0x30);
    FIELD(arg0, s32, 0x14) = FIELD(frame, s32, 0x34);
    FIELD(arg0, s32, 0x18) = FIELD(frame, s32, 0x38);
    FIELD(arg0, u8, 0x2A) = (u8)FIELD(arg1, u8, 7);
    return 0;
}


void F2_func_006EFF00(u8 *arg0, s32 arg1) {
    DrawObjFull *var_v1;

    s32 temp_a2;

    temp_a2 = arg1 & 0xFF;
    FIELD(arg0, u8, 0xC43) = (u8)(temp_a2 & ~0x80);
    if (temp_a2 & 0x80) {
        FIELD(arg0, s8, 0xC42) = 1;
        var_v1 = (DrawObjFull *)((u8 *)D_003E8230 + (((s32)FIELD(arg0, u8, 0xC43) % 10) * 0x1180));
    } else {
        FIELD(arg0, s8, 0xC42) = 0;
        var_v1 = &D_00476DD0[FIELD(arg0, u8, 0xC43) & 3];
    }
    FIELD(arg0, DrawObjFull *, 0x24) = var_v1;
}


u8 *F2_func_006F0310(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5) {
    u8 frame[0x60];
    s32 var_s2;

    u8 *var_a1;

    var_a1 = arg1;
    var_s2 = 0;
    FIELD(frame, s8, 0x5F) = arg2;
    while ((var_s2 & 0xFFFF) < (arg5 & 0xFFFF)) {
        var_a1 = func_0060E700((s32)FIELD((arg0 + ((arg4 & 0xFFFF) * 0x14) + ((var_s2 & 0xFFFF) * 2)), s16, 0xC00), var_a1, FIELD(frame, s8, 0x5F), 0xD, (s8 *)(frame + 0x5F));
        var_s2 = (var_s2 + 1) & 0xFFFF;
    }
    *arg3 = FIELD(frame, s8, 0x5F);
    return var_a1;
}


u8 *F2_func_006F03B0(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5) {
    u8 frame[0x60];
    s32 temp_v1;
    s32 var_s2;

    u8 *var_a1;

    var_a1 = arg1;
    var_s2 = 0;
    FIELD(frame, s8, 0x5F) = arg2;
    while ((var_s2 & 0xFFFF) < (arg5 & 0xFFFF)) {
        var_a1 = func_0060E830((s32 *)(frame + 0x58), var_a1, FIELD(frame, s8, 0x5F), 0xD, (s8 *)(frame + 0x5F));
        temp_v1 = (var_s2 & 0xFFFF) * 2;
        var_s2 = (var_s2 + 1) & 0xFFFF;
        FIELD((arg0 + ((arg4 & 0xFFFF) * 0x14) + temp_v1), s16, 0xC00) = (s16)FIELD(frame, s32, 0x58);
    }
    *arg3 = FIELD(frame, s8, 0x5F);
    return var_a1;
}


s32 F2_func_006F0460(void) {
    return 0;
}


void F2_func_006F0470(void) {
}


s32 F2_func_006F0480(u8 *arg0) {
    return ((s32 (*)(u8 *)) F2_D_0074E600[FIELD(arg0, u8, 3)])(arg0);
}


void F2_func_006F04A0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074E790[FIELD(arg0, u8, 3)])(arg0);
}


void F2_func_006F04C0(u8 *arg0, u16 *arg1) {
    u8 frame[0x20];
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_a2_6;
    s64 temp_a2_4;
    s64 temp_a3_2;
    s64 temp_a4_3;
    s64 temp_t5;
    s64 var_a2;
    s64 var_a2_2;
    s64 var_a3_2;
    s64 var_a4;
    s64 var_a7;
    s64 var_t4;
    s64 var_t4_2;
    s64 var_t6;
    s64 var_v1_3;
    u16 *var_a1;
    u16 *var_a3;
    u16 temp_a2_8;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_a2_5;
    u8 *temp_a2_7;
    u8 *temp_a3;
    u8 *temp_a4;
    u8 *temp_a4_2;
    u8 *temp_a4_4;
    u8 *temp_a6;

    u8 *temp_a6_2;

    var_a1 = arg1;
    var_a3 = var_a1;
    var_a4 = 0;
    do {
        *var_a3 = 0;
        var_a3 = (u16 *)((u8 *)var_a3 + 2);
        temp_a2 = (u8 *)((((s16)(var_a4)) * 2) + (s32)frame);
        FIELD(temp_a2, s16, 0x18) = 0;
        var_a4 = (s16)((var_a4 + 1));
        FIELD(temp_a2, s16, 0x10) = 0;
        FIELD(temp_a2, s16, 8) = 0;
    } while (var_a4 < 4);
    var_v1 = 0;
    if (FIELD(arg0, u8, 0xC3C) != 0) {
        var_a2 = (s64)0 << 0x30;
        do {
            temp_a3 = (u8 *)(u8 *)arg0 + ((var_a2 >> 0x30) * 2);
            var_a7 = 0;
            if (FIELD(temp_a3, s16, 0xC00) != 0) {
loop_12:
                temp_t5 = (s16)(var_a7);
                if (temp_t5 < 4) {
                    temp_a4 = (u8 *)((temp_t5 * 2) + (s32)frame);
                    if (FIELD(temp_a3, s16, 0xC00) >= (s32)FIELD(temp_a4, u16, 0x18)) {
                        var_t6 = 3;
loop_9:
                        temp_a3_2 = (s16)(var_t6);
                        if (temp_t5 < temp_a3_2) {
                            temp_a4_2 = (u8 *)((temp_a3_2 * 2) + (s32)frame);
                            var_t6 = (s16)((var_t6 - 1));
                            FIELD(temp_a4_2, u16, 0x18) = (u16)FIELD(((u8 *)temp_a4_2 + 0x18), u16, -2);
                            FIELD(temp_a4_2, u16, 0x10) = (u16)FIELD(((u8 *)temp_a4_2 + 0x10), u16, -2);
                            FIELD(temp_a4_2, u16, 8) = (u16)FIELD(((u8 *)temp_a4_2 + 8), u16, -2);
                            goto loop_9;
                        }
                        temp_a2_2 = (u8 *)((temp_t5 * 2) + (s32)frame);
                        FIELD(temp_a4, u16, 0x18) = (u16)FIELD(temp_a3, s16, 0xC00);
                        FIELD(temp_a2_2, s16, 0x10) = 0;
                        FIELD(temp_a2_2, s16, 8) = var_v1;
                    } else {
                        var_a7 = (s16)((var_a7 + 1));
                        goto loop_12;
                    }
                }
            }
            var_v1 = (s16)((s16)((var_v1 + 1)));
            var_a2 = (s64)(s64)var_v1 << 0x30;
        } while (var_v1 < 4);
    }
    var_a3_2 = 0;
    if (FIELD(arg0, u8, 0xC3D) != 0) {
        var_v1_2 = 0;
        var_a2_2 = (s64)0 << 0x30;
        do {
            temp_a2_3 = (u8 *)(u8 *)arg0 + ((var_a2_2 >> 0x30) * 2);
            var_t4 = 0;
            if (FIELD(temp_a2_3, s16, 0xC14) != 0) {
loop_24:
                temp_a2_4 = (s16)(var_t4);
                if (temp_a2_4 < 4) {
                    temp_a6 = (u8 *)((temp_a2_4 * 2) + (s32)frame);
                    if (FIELD(temp_a2_3, s16, 0xC14) >= (s32)FIELD(temp_a6, u16, 0x18)) {
                        var_t4_2 = 3;
loop_21:
                        temp_a4_3 = (s16)(var_t4_2);
                        if (temp_a2_4 < temp_a4_3) {
                            temp_a6_2 = (u8 *)((temp_a4_3 * 2) + (s32)frame);
                            var_t4_2 = (s16)((var_t4_2 - 1));
                            FIELD(temp_a6_2, u16, 0x18) = (u16)FIELD(((u8 *)temp_a6_2 + 0x18), u16, -2);
                            FIELD(temp_a6_2, u16, 0x10) = (u16)FIELD(((u8 *)temp_a6_2 + 0x10), u16, -2);
                            FIELD(temp_a6_2, u16, 8) = (u16)FIELD(((u8 *)temp_a6_2 + 8), u16, -2);
                            goto loop_21;
                        }
                        temp_a2_5 = (u8 *)((temp_a2_4 * 2) + (s32)frame);
                        FIELD(temp_a6, u16, 0x18) = (u16)FIELD(temp_a2_3, s16, 0xC14);
                        FIELD(temp_a2_5, s16, 0x10) = 1;
                        FIELD(temp_a2_5, s16, 8) = var_v1_2;
                    } else {
                        var_t4 = (s16)((var_t4 + 1));
                        goto loop_24;
                    }
                }
            }
            var_v1_2 = (s16)((s16)((var_v1_2 + 1)));
            var_a2_2 = (s64)(s64)var_v1_2 << 0x30;
        } while (var_v1_2 < 0xA);
        var_a3_2 = 0;
    }
    do {
        temp_a2_6 = ((s16)(var_a3_2)) * 2;
        var_a3_2 = (s16)((var_a3_2 + 1));
        temp_a2_7 = (u8 *)(u8 *)arg0 + temp_a2_6;
        FIELD(temp_a2_7, s16, 0xC00) = 0;
        FIELD(temp_a2_7, s16, 0xC14) = 0;
    } while (var_a3_2 < 0xA);
    var_v1_3 = 0;
    do {
        temp_a4_4 = (u8 *)((((s16)(var_v1_3)) * 2) + (s32)frame);
        temp_a2_8 = FIELD(temp_a4_4, u16, 0x18);
        if (temp_a2_8 != 0) {
            FIELD(((u8 *)(u8 *)arg0 + (FIELD(temp_a4_4, u16, 0x10) * 0x14) + (FIELD(temp_a4_4, u16, 8) * 2)), s16, 0xC00) = (s16)(temp_a2_8 & 0xFFFF & 0x1FF0);
            FIELD(temp_a4_4, u16, 0x18) = (u16)(FIELD(temp_a4_4, u16, 0x18) & 0x1FF0);
            FIELD(temp_a4_4, u16, 0x18) = (u16)(FIELD(temp_a4_4, u16, 0x18) | FIELD(temp_a4_4, u16, 8));
            FIELD(temp_a4_4, u16, 0x10) = (u16)(FIELD(temp_a4_4, u16, 0x10) << 0xD);
            FIELD(temp_a4_4, u16, 0x18) = (u16)(FIELD(temp_a4_4, u16, 0x18) | FIELD(temp_a4_4, u16, 0x10));
            *var_a1 = FIELD(temp_a4_4, u16, 0x18);
        }
        var_v1_3 = (s16)((var_v1_3 + 1));
        var_a1 = (u16 *)((u8 *)var_a1 + 2);
    } while (var_v1_3 < 4);
}


void F2_func_006F08A0(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        func_00578DB0(4, arg0, 0, 2, fparg0);
        func_00578DB0(0xC, arg0, 0, 2, fparg0);
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        break;
    case 0x6E:
        func_00578DB0(2, arg0, 4, 0, fparg0);
        break;
    }
}


void F2_func_006F0950(Thing *arg0) {
    s32 temp_a1;

    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unkBA5 = 1;
    arg0->unkC82 = 0;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if ((arg0->unk13F != 0) && (F2_func_006F1DD0(arg0) != 0)) {
        F2_func_006F1D20(arg0);
        func_00576690(arg0, 2);
    }
    arg0->unkC29 = arg0->unkBA3;
    arg0->unkC94 |= 0x201;
    temp_a1 = arg0->unkC94;
    arg0->unkC94 = temp_a1 & ~8;
    ((s16 (*)(Thing *, s32)) F2_D_0074E920[arg0->act[0]])(arg0, temp_a1);
    arg0->unk54A |= 0x25;
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006F0A80(Thing *arg0) {
    u8 var_v0;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    arg0->unkC94 |= 0x201;
    arg0->unkC9A = -1;
    arg0->unkC9B = 0xFF;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk1A8 = NULL;
    arg0->unk1D8 = (u8 *) F2_D_0024A3F0;
    arg0->unk551 = 0;
    arg0->unk552 = 0;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    if (FIELD((D_0071A075 + (arg0->set * 0x60)), u8, 0) & 3) {
        F2_func_006F1F50(arg0, 2);
        arg0->act[0] = 4;
        arg0->act[1] = arg0->unkB9E;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->hp = 0;
        arg0->visible = 0;
    } else {
        arg0->act[0] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        var_v0 = 2;
        if (D_00306590.unk1A == 0x28) {
            if (D_00306590.unk1C == 0x10) {
                if (F2_D_0048FFF8 & 0x200000) {
                    var_v0 = 2;
                    goto block_10;
                }
                if (F2_func_00615C30(F2_D_0074E948, (u8 *) arg0->pos, 70.0f) != 0) {
                    arg0->act[1] = 0;
                } else {
                    var_v0 = 1;
                    goto block_10;
                }
            } else {
                var_v0 = 2;
                goto block_10;
            }
        } else {
block_10:
            arg0->act[1] = var_v0;
        }
        F2_func_006F1F50(arg0, 0);
        func_0055C4E0(arg0);
        F2_func_006F1D20(arg0);
    }
    arg0->unk10 = 0;
    arg0->parts[0x21] |= 1;
    arg0->unkC36 = 1;
}


void F2_func_006F0C50(Thing *arg0) {
    if (arg0->parts[0x21] & 1) {
        arg0->unk10--;
        if (((s16)(arg0->unk10)) <= 0) {
            arg0->parts[0x21] &= 0xFE;
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                func_005A9960(arg0, 0x91, 1);
            } else {
                func_005A9960(arg0, 0xD0, 1);
            }
        }
    } else if (func_005780F0(arg0) != 0) {
        arg0->parts[0x21] |= 1;
        arg0->unk10 = (s16)(0x78 / (s32)D_0023BF7C);
        func_001B79B0(arg0, 0xB, 0);
    }
    arg0->visible = 1;
    ((s16 (*)(Thing *)) F2_D_0074E938[arg0->act[1]])(arg0);
}


void F2_func_006F0D60(Thing *arg0) {
    Vec3 v;
    f32 temp_f1_2;
    s32 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->unk9A = 0x1000;
        arg0->unkC = (s16)((s32)(func_001ADEF0(1) & 0xFFFF) % 8);
        arg0->unkE = 0;
        if ((100.0f + arg0->unk170) < arg0->pos[1]) {
            arg0->act[2] += 1;
            arg0->unkD0 = -8.0f;
        } else if (!((50.0f + arg0->unk170) <= arg0->pos[1])) {
            arg0->act[2] += 1;
            arg0->unkD0 = 8.0f;
        } else {
            arg0->act[2] += 2;
        }
        F2_func_006F1F50(arg0, 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        temp_f1_2 = arg0->pos[1] + arg0->unkD0;
        arg0->pos[1] = temp_f1_2;
        if (!((100.0f + arg0->unk170) < temp_f1_2)) {
            if ((50.0f + arg0->unk170) <= temp_f1_2) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        func_0055C030(arg0, 1.0f);
        if (arg0->unkE == 0) {
            arg0->rot[1] += arg0->unk9A;
            arg0->unkC--;
            if (((s16)(arg0->unkC)) <= 0) {
                var_v0 = 8;
                arg0->unkE = 1;
                goto block_19;
            }
        } else {
            arg0->rot[1] += 0x2000;
            arg0->unkC--;
            if (((s16)(arg0->unkC)) <= 0) {
                arg0->unkE = 0;
                var_v0 = (s32)(func_001ADEF0(1) & 0xFFFF) % 8;
block_19:
                arg0->unkC = (s16)var_v0;
            }
        }
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0074E958, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0074E958, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
        arg0->pos[0] += v.x;
        arg0->pos[2] += v.z;
        if (F2_D_0048FFF8 & 0x200000) {
            F2_func_006F1CB0(arg0, 1, 2);
        }
        break;
    }
}

#endif

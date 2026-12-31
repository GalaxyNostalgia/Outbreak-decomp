#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "model.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
void func_005F4BE0(Npc *n);
void func_005F40C0(Npc *n);

extern DrawObjFull *D_0023BF88;
extern DrawObjFull *D_0023BF8C;
extern Thing *D_0023BF98;
extern Vec3 D_006FBB58;
extern Vec3 D_006FC240;



extern Vec4f *D_0023B028;
extern f32 D_00239D30;
extern f32 D_00239D4C;
extern f32 D_00239E5C;
extern f32 D_006F4DC8[];
extern f32 D_006FC1EC[];
extern f32 F2_D_002492F0;
extern f32 F2_D_002492F4;
extern f32 F2_D_0073C938;
extern f32 F2_D_0073C93C;
extern f32 F2_D_0073C940;
extern f32 F2_D_00766760;
extern f32 F2_D_0076676C;
extern f32 F2_D_0076677C;
extern f32 F2_D_00766780;
extern f32 F2_D_0076678C;
extern f32 F2_D_00766790;
extern s16 D_0023AFF0[4];
extern s16 D_0023BF94;
extern s16 D_006FB8E0[8][2];
extern s16 D_006FBA74[];
extern s16 D_006FBAC8;
extern s16 F2_D_00249FC8[];
extern s16 F2_D_0024B200;
extern s16 F2_D_0073C524[];
extern s16 F2_D_0073C57E;
extern s16 F2_D_0073C58A;
extern s16 F2_D_0073C59C;
extern s16 F2_D_0073C5A2;
extern s16 F2_D_0073C680[];
extern s16 F2_D_0073C682[];
extern s16 F2_D_0073C684[];
extern s32 D_0023B070[];
extern s32 D_0023BED8;
extern s32 D_0048AD94;
extern s32 D_006FB870[];
extern s32 D_006FC1B0[];
extern s32 D_006FC210[];
extern s32 D_006FD120[];
extern s32 D_006FD130[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_0024A018[];
extern s32 F2_D_0024A028[];
extern s32 F2_D_0024A040[];
extern s32 F2_D_0024A088;
extern s32 F2_D_0024A08C;
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_007350C4;
extern s32 F2_D_0073C660[];
extern s32 F2_D_0073E030[];
extern s32 F2_D_0073E250;
extern s32 F2_D_0073E254;
extern s32 F2_D_0073E258;
extern u16 F2_D_0073C910[];
extern u8 D_0023AFD8[8];
extern u8 D_0023AFE8[8];
extern u8 D_0023BFA0[];
extern u8 D_006FB8E2[];
extern u8 D_006FBAD0[];
extern u8 D_006FBAD8[];
extern u8 D_006FBAE0[];
extern u8 D_006FC1D8[];
extern u8 D_0071A04C[];
extern u8 D_0071A050[][0x60];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 D_00720130[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024A030[];
extern u8 F2_D_0024A080[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0073C520[];
extern u8 F2_D_0073C790[];
extern u8 F2_D_0073C890[];
extern u8 F2_D_0073C893[];
extern u8 F2_D_0073C8D0[];
extern u8 F2_D_0073C928[];
extern u8 F2_D_0073CBC8[];
extern u8 F2_D_0073E0B8[];
extern u8 F2_D_00766758[];
extern u8 F2_D_00766768[];
extern u8 F2_D_00766778[];
extern u8 F2_D_00766788[];
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern void *D_0023B090[];
extern void *D_0023B094[];
f32 func_005794A0(Thing *t, s8 i);
f32 func_00634380(DrawObjFull *o, f32 *pos);
s16 func_00699120(Thing *t, f32 *normal, f32 *at);
s16 func_006A0A40(Thing *t, f32 *normal, f32 *at);
s16 func_006A1420(Thing *t, const f32 *at);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_0069E210(DrawObjFull *arg0);
s32 F2_func_0069E4B0(u8 *arg0);
s32 F2_func_0069E4E0(Npc *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069E920(Thing *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069EFE0(u8 *arg0);
s32 F2_func_0069F0D0(s32 arg0);
s32 F2_func_0069F3E0(u8 *arg0);
s32 F2_func_0069F590(Npc *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F7A0(Thing *arg0, f32 fparg0);
s32 F2_func_0069F850(u8 *arg0);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 F2_func_006AF830(Thing *arg0);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_005780F0(Thing *t);
s32 func_005A3890(DrawObjFull *o);
void func_005E5AF0(void *, void *, s32);
s32 func_005F4080(Npc *n);
void func_006037B0(void *, void *, void *);
s32 func_0060E050(Thing *t);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_00697C90(Thing *t);
s32 func_00698470(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 far);
s32 func_006A0760(Thing *t);
void *memset(void *p, s32 c, u32 n);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_00590640(s32 a0);
void F2_func_005B2BF0(f32 *arg0);
void F2_func_0069CBC0(Thing *arg0);
void F2_func_0069CDF0(Thing *arg0);
void F2_func_0069D0D0(Thing *arg0);
void F2_func_0069D500(Thing *arg0);
void F2_func_0069D7C0(Thing *arg0);
void F2_func_0069D9D0(u8 *arg0);
void F2_func_0069DA20(void);
void F2_func_0069DA30(Thing *arg0);
void F2_func_0069DBC0(Thing *arg0);
void F2_func_0069DD90(Thing *arg0);
void F2_func_0069DFC0(Thing *arg0);
void F2_func_0069E1F0(u8 *arg0);
void F2_func_0069E300(Thing *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069EDF0(u8 *arg0, s32 arg1);
void F2_func_0069EEE0(u8 *arg0);
void F2_func_0069F110(Thing *arg0, s32 arg1);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_0069F6D0(u8 *arg0);
void F2_func_0069FA50(Thing *arg0);
void F2_func_0069FA90(s32 arg0, u8 *arg1);
void F2_func_0069FB20(Thing *arg0);
void F2_func_0069FE70(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_006A0AB0(Npc *arg0);
void F2_func_006A4C70(Npc *arg0);
void F2_func_006A4CE0(Npc *arg0);
void F2_func_006A4E50(u8 *arg0);
void F2_func_006A5080(Thing *arg0);
void F2_func_006A7DD0(Thing *arg0);
void F2_func_006A8960(u8 *arg0);
void F2_func_006A89E0(Thing *arg0);
void F2_func_006A9C80(u8 *arg0);
void F2_func_006A9D30(Thing *arg0);
void F2_func_006AC260(Thing *arg0, f32 fparg0);
void F2_func_006ACB10(Thing *arg0);
void F2_func_006ACEC0(Thing *arg0);
void func_00190E00(f32 *out, const f32 *m);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_0055C450(Thing *t, u8 part, void *p);
void func_00577CA0(Thing *t, u8 motion);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_0058DD50(Npc *n);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);


void func_005B95C0(f32 *pos, f32 *size, s32 kind);



void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);

void func_005F4C10(Npc *n);



void func_00635920(DrawObjFull *o);
void func_00639CE0(DrawObjFull *o);
void func_00652B50(Npc *o, u8 kind);
void func_00658630(Thing *t);

void func_0068AE50(Npc *n, f32 *to);
void func_0068B630(Npc *n);
void func_0068B720(Npc *n);
void func_0068B800(Npc *n);
void func_0068B820(Npc *n);
void func_0068B830(Npc *n);
void func_0068B840(Npc *n);
void func_0068B850(Npc *n);
void func_0068B860(void);
void func_0068B870(Npc *n);
void func_0068B8F0(Npc *n);
void func_0068C2A0(Thing *t);
void func_0068C5D0(Thing *t);
void func_0068C860(Thing *t);
void func_0068D260(Thing *t);
void func_0068DA60(Thing *t);
void func_0068DF20(Thing *t, f32 start, s32 n, u32 blend);
void func_0068DF90(Thing *t, u8 how);
void func_0068E200(Thing *t);
void func_0068E6C0(Thing *t);
void func_0068E760(Thing *t);
void func_0068EAB0(Thing *t);
void func_0068EAF0(Thing *t);
void func_0068EBF0(Thing *t, u8 i);
void func_0068F690(DrawObjFull *o);
void func_0068FB70(Npc *n);
void func_0068FC60(Npc *n);
void func_0068FCE0(Npc *n);
void func_0068FD00(Npc *n);
void func_0068FD10(Npc *n);
void func_0068FD20(Npc *n);
void func_0068FD30(Npc *n);
void func_0068FD40(void);
void func_0068FD50(Npc *n);
void func_0068FDD0(Npc *n);
void func_0068FEE0(Npc *n);
void func_0068FFA0(Npc *n);
void func_00690380(Npc *n);
void func_00690670(Npc *n);
void func_00690760(Npc *n);
void func_006907E0(Npc *n);
void func_00690800(Npc *n);
void func_00690810(Npc *n);
void func_00690820(Npc *n);
void func_00690830(Npc *n);
void func_00690840(void);
void func_00690850(Npc *n);
void func_00690A90(Npc *n);
void func_00690B20(Npc *n);
void func_00691B20(Thing *t);
void func_00691C40(Thing *t);
void func_00691FB0(Thing *t, s32 motion);
void func_00692D80(Npc *n);
void func_00692E70(Npc *n);
void func_00692EB0(Npc *n);
void func_00692ED0(Npc *n);
void func_00692EE0(Npc *n);
void func_00692EF0(Npc *n);
void func_00692F00(Npc *n);
void func_00692F10(void);
void func_00692F20(Npc *n);
void func_00692FA0(Npc *n);
void func_00693040(Npc *n);
void func_00693170(Thing *t);
void func_00693460(Thing *t);
void func_00695660(Thing *t);
void func_00695FE0(Thing *t);
void func_00696270(Thing *t);
void func_00696450(Thing *t);
void func_006967D0(Thing *t);
void func_00696A60(Thing *t);
void func_00696AA0(Thing *t);
void func_006971D0(Thing *t);
void func_00697380(Thing *t);
void func_006973F0(Thing *t);
void func_00697930(Thing *t, u8 act, u8 step);
void func_006979D0(Thing *t);
void func_00697EA0(Thing *t);
void func_00697F10(Thing *t, u8 hard);
void func_00698060(Thing *t, s32 motion, f32 start);
void func_00698110(Thing *t, s32 motion, f32 start);
void func_00698160(Thing *t);
void func_00698350(Thing *t);
void func_006985C0(Thing *t);
void func_00698800(Thing *t);
void func_006994D0(Actor *a);
void func_00699540(Thing *t);
void func_0069D250(Thing *t);
void func_0069D590(Thing *t);
void func_0069DEA0(Thing *t);
void func_0069E3E0(Thing *t);
void func_0069EA50(Thing *t);
void func_0069EB40(Thing *t);
void func_0069EC30(Thing *t);
void func_0069EE30(Thing *t);
void func_0069EF20(Thing *t);
void func_0069F060(Thing *t);
void func_0069F120(Thing *t);
void func_0069F510(Thing *t, u8 act, u8 step);
void func_0069F5C0(Thing *t);
void func_0069F9A0(Thing *t);
void func_0069FA30(Thing *t);
void func_0069FAD0(Thing *t);
void func_0069FC90(Thing *t);
void func_0069FD90(Thing *t);
void func_006A0010(Thing *t);
void func_006A0CC0(Thing *t);
void func_006A0D90(Thing *t);
void func_006A11E0(Thing *t, s32 motion, f32 start);
void func_006A1310(Thing *t);
void func_006BE520(s8 n, DrawObjFull **o);
void func_006BE560(s8 n);

void F2_func_0069CBC0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        arg0->parts[0x21] |= 1;
        F2_func_0069F480(arg0, ((arg0->act[1] == 5) ? 0xD : 0x12), 0, 10.0f, 10.0f);
        func_0055C4B0(arg0);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        break;
    case 1:
        if ((func_0055C030(arg0, 1.0f) != 0) || (F2_func_0069F7A0(arg0, 50.0f) != 0)) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, ((arg0->act[1] == 6) ? 0xD : 0x12), 0, 12.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        if ((func_0055C030(arg0, 1.0f) != 0) || (F2_func_0069F7A0(arg0, 54.0f) != 0)) {
            arg0->act[2] += 1;
            if (F2_func_0069F7A0(arg0, 54.0f) != 0) {
                arg0->unkD60[4] = 0x3C;
                F2_func_0069E9E0((Npc *) arg0, 1);
                return;
            }
            arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
            F2_func_0069F480(arg0, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkD60[4] = 0x3C;
            F2_func_0069E9E0((Npc *) arg0, 1);
        }
        break;
    }
}


void F2_func_0069CDF0(Thing *arg0) {
    s16 var_v0;
    s64 var_a1;
    u8 *temp_a0;
    u8 *temp_v1;

    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        arg0->parts[0x21] |= 1;
        var_v0 = 0x888;
        if (arg0->act[1] == 7) {
            var_a1 = 0x14;
            FIELD(arg0, s16, 0x98) = 0x888;
            var_v0 = -FIELD(arg0, s16, 0x98);
        } else {
            var_a1 = 0x15;
        }
        FIELD(arg0, s16, 0x98) = var_v0;
        F2_func_0069F480(arg0, var_a1, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        temp_a0 = FIELD(((arg0->def * 4) + F2_D_007350C4), u8 *, 0xC);
        arg0->unkC70.v[0] = FIELD(temp_a0, f32, 0);
        arg0->unkC70.v[1] = FIELD(temp_a0, f32, 4);
        arg0->unkC70.v[2] = FIELD(temp_a0, f32, 8);
        arg0->unkC70.v[3] = FIELD(temp_a0, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        arg0->unk9A = arg0->rot[1];
        break;
    case 1:
        if (arg0->layers[0].unk0 < 30.0f) {
            arg0->unk9A += FIELD(arg0, s16, 0x98);
        }
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = (s16)(4 / (s32)D_0023BF7C);
            arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
            arg0->rot[1] ^= -0x8000;
            F2_func_0069F480(arg0, 0, 0, 0.0f, 0.0f);
            temp_v1 = FIELD((F2_D_007350C4 + (arg0->def * 4)), u8 *, 0);
            arg0->unkC70.v[0] = FIELD(temp_v1, f32, 0);
            arg0->unkC70.v[1] = FIELD(temp_v1, f32, 4);
            arg0->unkC70.v[2] = FIELD(temp_v1, f32, 8);
            arg0->unkC70.v[3] = FIELD(temp_v1, f32, 0xC);
            arg0->unk1AC.v[0] = arg0->unkC70.v[0];
            arg0->unk1AC.v[1] = arg0->unkC70.v[1];
            arg0->unk1AC.v[2] = arg0->unkC70.v[2];
            arg0->unk1AC.v[3] = arg0->unkC70.v[3];
            arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
            arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
            arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
            arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->unkC = 0x7FFF;
        }
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkD60[3] = 0x1E;
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069D0D0(Thing *arg0) {
    s16 temp_v1_3;

    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        FIELD(arg0, u8, 0xD82) = 0;
        arg0->unkC = 1;
        F2_func_0069F480(arg0, 0xE, 0, 0.0f, 10.0f);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        break;
    case 1:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0xF, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            FIELD(arg0, u8, 0xD82) = 0;
            switch (FIELD(arg0, u8, 0xD82)) {
            case 3:
                arg0->act[0] = 3;
                arg0->act[1] = 2;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                func_006057B0(arg0, arg0->unkC24);
                return;
            case 1:
                arg0->unk32 = 0xFF;
                arg0->act[0] = 4;
                arg0->act[1] = 0;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unkC2E = 0;
                func_006352B0((DrawObjFull *) F2_D_0024B1F0);
                return;
            case 2:
                arg0->act[0] = 3;
                arg0->act[1] = 4;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unk32 = 0xFF;
                func_006057B0(arg0, arg0->unkC24);
                return;
            default:
                arg0->act[2] += 1;
                F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
                func_0055C4B0(arg0);
            }
        }
        break;
    case 3:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 22.0f)) {
            arg0->act[2] += 1;
            arg0->unkC = (s16)(0x1E / (s32)D_0023BF7C);
            func_0055C520(arg0);
            F2_func_0069F480(arg0, 3, 0, 12.0f, 20.0f);
            if (arg0->def == 0) {
                arg0->parts[0x21] = 0;
                func_005A9960(arg0, 0x92, 1);
            }
        }
        break;
    case 4:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->act[2] += 1;
            arg0->unkC = (s16)(0x5A / (s32)D_0023BF7C);
        }
        break;
    case 5:
        func_0055C030(arg0, 1.0f);
        if ((arg0->pad143[0x29] != 0) || (temp_v1_3 = arg0->unkC - 1, arg0->unkC = temp_v1_3, (temp_v1_3 <= 0))) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
            F2_func_0069F480(arg0, 4, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 6:
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 34.0f) != 0) {
                goto block_35;
            }
        } else {
block_35:
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069D500(Thing *arg0) {
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        FIELD(arg0, u8, 0xD82) = 0;
        F2_func_0069F480(arg0, 0x13, 0, 0.0f, 10.0f);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        arg0->unkC = 0x69;
        break;
    case 1:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        if (arg0->layers[0].unk0 <= 120.0f) {
            arg0->rot[1] += func_00605690(arg0, (f32 *)(F2_D_0024B1F4 + 0x38), (s32)(s16)(arg0->unkBDA * 2), 0x8000, arg0->unkC84);
        }
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0xF, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            FIELD(arg0, u8, 0xD82) = 0;
            switch (FIELD(arg0, u8, 0xD82)) {
            case 3:
                arg0->act[0] = 3;
                arg0->act[1] = 2;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                func_006057B0(arg0, arg0->unkC24);
                return;
            case 1:
                arg0->unk32 = 0xFF;
                arg0->act[0] = 4;
                arg0->act[1] = 0;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unkC2E = 0;
                func_006352B0((DrawObjFull *) F2_D_0024B1F0);
                return;
            case 2:
                arg0->act[0] = 3;
                arg0->act[1] = 4;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unk32 = 0xFF;
                func_006057B0(arg0, arg0->unkC24);
                return;
            default:
                arg0->act[2] += 1;
                F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
                func_0055C4B0(arg0);
            }
        }
        break;
    case 3:
        arg0->unk32 = 0xFF;
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 24.0f) != 0) {
                goto block_25;
            }
        } else {
block_25:
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069D7C0(Thing *arg0) {
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        FIELD(arg0, u8, 0xD82) = 0;
        arg0->unkC = 1;
        F2_func_0069F480(arg0, 0xE, 0, 0.0f, 10.0f);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0xF, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        arg0->unk32 = 0xFF;
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            if (FIELD(arg0, u8, 0xD82) != 0) {
                arg0->act[0] = 3;
                arg0->act[1] = 2;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                func_006057B0(arg0, arg0->unkC24);
                FIELD(arg0, u8, 0xD82) = 0;
                return;
            }
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 3:
        arg0->unk32 = 0xFF;
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 24.0f) != 0) {
                goto block_18;
            }
        } else {
block_18:
            arg0->act[0] = 5;
            arg0->act[1] = 0;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            arg0->unkD60[3] = 0x1E;
        }
        break;
    }
}


void F2_func_0069DA20(void) {
}


void F2_func_0069DA30(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
    case 0xFF:
        func_0055C520(arg0);
        if (arg0->act[1] == 3) {
            F2_func_0069F480(arg0, 0x1A, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        } else {
            F2_func_0069F480(arg0, 0x16, 0, 0.0f, 5.0f);
            func_0055C4B0(arg0);
        }
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3E;
        }
        arg0->act[2] = 1;
        arg0->unk10 = func_00603260(arg0, arg0->unkC2A);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            if ((FIELD(arg0, u8, 0xD85) != 0) && (F2_func_0069F630((Npc *) arg0, (s64)FIELD(arg0, s8, 0xD87)) != 0)) {
                arg0->act[0] = 1;
                arg0->act[1] = 5;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unkC44[0] = FIELD(arg0, f32, 0xD30);
                arg0->unkC44[1] = FIELD(arg0, f32, 0xD34);
                arg0->unkC44[2] = FIELD(arg0, f32, 0xD38);
                arg0->unkD60[1] = arg0->hp - 0x4B0;
                return;
            }
            if (arg0->unkC94 & 0x20) {
                arg0->unkC36 = 0x58;
            }
            F2_func_0069E9E0((Npc *) arg0, 0);
        } else {
        }
        break;
    }
}


void F2_func_0069DBC0(Thing *arg0) {
    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
    case 0xFF:
        func_0055C520(arg0);
        F2_func_0069F480(arg0, 0x1A, 0, 0.0f, 10.0f);
        func_0055C4B0(arg0);
        arg0->unk10 = func_00603260(arg0, arg0->unkC2A);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3E;
        }
        arg0->act[2] = 1;
        arg0->unkD60[3] = 0;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->unk10--;
        if (arg0->unk10 <= 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x18, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069DD90(Thing *arg0) {
    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
    case 0xFF:
        func_0055C520(arg0);
        F2_func_0069F480(arg0, 0x16, 0, 0.0f, 10.0f);
        arg0->unk10 = func_00603260(arg0, arg0->unkC2A);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3E;
        }
        arg0->act[2] = 1;
        arg0->unkD60[3] = 0;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 44.0f)) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unk10--;
        if (arg0->unk10 <= 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x18, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 4:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069DFC0(Thing *arg0) {
    arg0->unk54A |= 4;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    arg0->unkC94 |= 0x201;
    F2_D_0024B1F0 = (s32)arg0->unk11C;
    switch (arg0->act[2]) {
    case 0:
        func_0060DE90(arg0, arg0->kind);
        func_006352B0((DrawObjFull *) F2_D_0024B1F0);
    case 0xFF:
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x46;
        }
        arg0->act[2] = 1;
        arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        *(D_0071A075 + (arg0->set * 0x60)) |= 1;
        F2_func_0069F480(arg0, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 44.0f)) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x1B, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    default:
        arg0->unk54A |= 1;
        func_0055C030(arg0, 1.0f);
        break;
    }
    arg0->unkE--;
    if (arg0->unkE <= 0) {
        arg0->unkE = 0x7530;
        if (arg0->def == 0) {
            func_005403E0(0x3D, 1);
        }
    }
}


void F2_func_0069E1F0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 0xF;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xC55) = 0;
}


s32 F2_func_0069E210(DrawObjFull *arg0) {
    f32 temp_f0;

    if (func_005A3890(arg0) != 0) {
        func_00340560((f32 *) &arg0->unkCB8, (f32 *) &arg0->unkCAA[2], arg0->unk38);
        temp_f0 = func_00191690((f32 *) &arg0->unkCB8);
        FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - arg0->unk92);
        if (!(temp_f0 < 500.0f)) {
            return 0;
        }
        if (temp_f0 <= 200.0f) {
            arg0->unkCDA[0] = 0;
        } else {
            arg0->unkCDA[0] = 1;
        }
        return 1;
    }
    return 0;
}


void F2_func_0069E300(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pull.time = 0x14;
        arg0->pull.step[0] /= (f32)arg0->pull.time;
        arg0->pull.step[1] /= (f32)arg0->pull.time;
        arg0->pull.step[2] /= (f32)arg0->pull.time;
        arg0->pull.turn = (s16)((s16)arg0->pull.turn / (s16)arg0->pull.time);
        if (arg0->pull.walk != 0) {
            F2_func_0069F480(arg0, 3, 0, 0.0f, 10.0f);
            return;
        }
        F2_func_0069F480(arg0, 2, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pull.step), (const f32 *)((Vec3 *) arg0->pos));
        arg0->rot[1] += arg0->pull.turn;
        arg0->pull.time--;
        if (arg0->pull.time <= 0) {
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


s32 F2_func_0069E4B0(u8 *arg0) {
    u8 temp_v0;

    temp_v0 = FIELD(arg0, u8, 8);
    if (temp_v0 == 0) {
        return 0;
    }
    return temp_v0 != 4;
}


s32 F2_func_0069E920(Thing *arg0) {
    if (func_006055F0(arg0, (const f32 *)(F2_D_0024B1F4 + 0x38), 0x71C) != 0) {
        arg0->act[0] = 1;
        arg0->act[1] = 2;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        func_0055C520(arg0);
        if ((u16)arg0->layers[0].frame == 0x6E) {
            F2_func_0069F480(arg0, 3, 0, 16.0f, 10.0f);
        } else {
            F2_func_0069F480(arg0, 3, 0, 0.0f, 10.0f);
        }
        return 1;
    }
    return 0;
}


void F2_func_0069EDF0(u8 *arg0, s32 arg1) {
    s32 temp_v1;

    if (F2_func_0069F590((Npc *) arg0) == 0) {
        temp_v1 = func_001ADEF0(1) & 0xFFFF;
        F2_D_0024B200 = 0;
        F2_D_0024B1F8 = temp_v1 & 0xF;
        while (F2_D_0024B200 < 4) {
            FIELD(((u8 *)(u8 *)arg0 + F2_D_0024B200), u8, 8) = (u8)FIELD((F2_D_0073C790 + ((arg1 & 0xFF) << 6) + (F2_D_0024B1F8 * 4) + F2_D_0024B200), u8, 0);
            F2_D_0024B200 += 1;
        }
        FIELD(arg0, s8, 0xA) = 0xFF;
        FIELD(arg0, s16, 0xE) = (s16)F2_D_00249FC8[func_001ADEF0(1) & 0xFFFF & 3];
        FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
    }
}


void F2_func_0069EEE0(u8 *arg0) {
    u8 temp_v0;

    u8 temp_v0_2;

    if (F2_func_0069F590((Npc *) arg0) == 0) {
        temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
        F2_D_0024B200 = 0;
        F2_D_0024B1F8 = temp_v0;
        while (F2_D_0024B200 < 3) {
            FIELD(((u8 *)(u8 *)arg0 + F2_D_0024B200), u8, 8) = (u8)FIELD((F2_D_0024B200 + (F2_D_0073C890 + (F2_D_0024B1F8 * 4))), u8, 0);
            F2_D_0024B200 += 1;
        }
        FIELD(arg0, s8, 0xA) = 0xFF;
        FIELD(arg0, s8, 0xB) = 0;
        temp_v0_2 = FIELD((F2_D_0073C893 + (F2_D_0024B1F8 * 4)), u8, 0);
        FIELD(arg0, u8, 0xD83) = temp_v0_2;
        if (temp_v0_2 != 0) {
            FIELD(arg0, s16, 0xD6E) = 0x1E;
        }
        FIELD(arg0, s16, 0xE) = (s16)F2_D_00249FC8[func_001ADEF0(1) & 0xFFFF & 3];
        FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
    }
}


s32 F2_func_0069EFE0(u8 *arg0) {
    u8 temp_v0;

    u8 temp_v0_2;

    temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
    F2_D_0024B200 = 0;
    F2_D_0024B1F8 = temp_v0;
    while (F2_D_0024B200 < 3) {
        FIELD(((u8 *)(u8 *)arg0 + F2_D_0024B200), u8, 8) = (u8)FIELD((F2_D_0024B200 + (F2_D_0073C8D0 + (F2_D_0024B1F8 * 4))), u8, 0);
        F2_D_0024B200 += 1;
    }
    FIELD(arg0, s8, 0xA) = 0xFF;
    FIELD(arg0, s8, 0xB) = 0;
    temp_v0_2 = FIELD((F2_D_0073C893 + (F2_D_0024B1F8 * 4)), u8, 0);
    FIELD(arg0, u8, 0xD83) = temp_v0_2;
    if (temp_v0_2 != 0) {
        FIELD(arg0, s16, 0xD6E) = 0x1E;
    }
    FIELD(arg0, s16, 0xE) = (s16)F2_D_00249FC8[func_001ADEF0(1) & 0xFFFF & 3];
    FIELD(arg0, s16, 0xE) = (s16)((s16)FIELD(arg0, s16, 0xE) / (s32)D_0023BF7C);
    return 1;
}


s32 F2_func_0069F0D0(s32 arg0) {
    s32 sp1C[0x10];         /* (what is known: its address is handed on) */

    return func_00549860((const f32 *)(arg0 + 0x38), (const f32 *)(F2_D_0024B1F4 + 0x38), 0x20FFFF, 0, sp1C) != 0;
}


void F2_func_0069F110(Thing *arg0, s32 arg1) {
    u8 frame[0x50];
    f32 temp_f1;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 var_s0;
    s16 var_v0;
    u16 temp_v0_2;
    u16 temp_v1;
    u16 var_v0_2;
    u8 *temp_v0;

    u8 *temp_v1_2;

    F2_D_0024B1F4 = (s32)arg0->target;
    if (F2_D_0024B1F4 == 0) {
        FIELD(frame, s16, 0x4C) = 0;
        FIELD(frame, s16, 0x4A) = 0;
        FIELD(frame, u16, 0x48) = 0;
    } else if (!(F2_func_0069F3E0((u8 *)arg0) & 0xFF)) {
        FIELD(frame, s16, 0x4C) = 0;
        FIELD(frame, s16, 0x4A) = 0;
        FIELD(frame, u16, 0x48) = 0;
    } else {
        F2_D_0024B200 = 0;
loop_5:
        if (!(arg1 & 0xFF)) {
            temp_v1 = F2_D_0073C910[F2_D_0024B200];
            if (temp_v1 != 0xFFFF) {
                var_s0 = FIELD((F2_D_0073C520 + (temp_v1 * 6)), s16, 4);
                goto block_8;
            }
            temp_v1_2 = FIELD(arg0->model, u8 *, 0x870);
            temp_v0 = FIELD(FIELD(F2_D_0024B1F4, u8 *, 0x34), u8 *, 0x84C);
            temp_f1 = FIELD(temp_v1_2, f32, 0x34);
            FIELD(temp_v1_2, f32, 0x34) = (f32)FIELD(temp_v0, f32, 0x34);
            FIELD(temp_v0, f32, 0x34) = temp_f1;
            func_00346CD0((s16 *)((Rot4 *) (frame + 0x48)), (const f32 *)((u8 *)temp_v1_2 + 0x30), (const f32 *)((u8 *)temp_v0 + 0x30));
            FIELD(frame, s16, 0x4A) -= arg0->rot[1];
            temp_v0_2 = (u16)FIELD(frame, s16, 0x4A);
            if ((s32)temp_v0_2 < 0x8000) {
                if ((s32)temp_v0_2 >= 0x4001) {
                    FIELD(frame, s16, 0x4A) = 0;
                    FIELD(frame, u16, 0x48) = 0;
                } else {
                    var_v0 = 0x2800;
                    if ((s32)temp_v0_2 >= 0x2801) {
                        goto block_20;
                    }
                }
            } else if ((s32)temp_v0_2 < 0xC000) {
                FIELD(frame, s16, 0x4A) = 0;
                FIELD(frame, u16, 0x48) = 0;
            } else if ((s32)temp_v0_2 < 0xD800) {
                var_v0 = -0x2800;
block_20:
                FIELD(frame, s16, 0x4A) = var_v0;
            }
            if ((s32)FIELD(frame, u16, 0x48) < 0x8000) {
                if ((s32)FIELD(frame, u16, 0x48) >= 0x1801) {
                    var_v0_2 = 0x1800;
                    goto block_26;
                }
            } else if ((s32)FIELD(frame, u16, 0x48) < 0xEC00) {
                var_v0_2 = -0x1400;
block_26:
                FIELD(frame, u16, 0x48) = var_v0_2;
            }
        } else {
block_8:
            if (var_s0 == (u16)arg0->layers[0].frame) {
                FIELD(frame, s16, 0x4C) = 0;
                FIELD(frame, s16, 0x4A) = 0;
                FIELD(frame, u16, 0x48) = 0;
            } else {
                F2_D_0024B200 += 1;
                goto loop_5;
            }
        }
    }
    temp_v1_3 = FIELD(arg0, s16, 0xCF2);
    if (temp_v1_3 < FIELD(frame, s16, 0x4A)) {
        FIELD(arg0, s16, 0xCF2) = (s16)(temp_v1_3 + 0x380);
        temp_v1_4 = FIELD(frame, s16, 0x4A);
        if (FIELD(arg0, s16, 0xCF2) >= temp_v1_4) {
            FIELD(arg0, s16, 0xCF2) = temp_v1_4;
        }
    }
    temp_v1_5 = FIELD(arg0, s16, 0xCF2);
    if (FIELD(frame, s16, 0x4A) < temp_v1_5) {
        FIELD(arg0, s16, 0xCF2) = (s16)(temp_v1_5 - 0x380);
        temp_v1_6 = FIELD(frame, s16, 0x4A);
        if (temp_v1_6 >= FIELD(arg0, s16, 0xCF2)) {
            FIELD(arg0, s16, 0xCF2) = temp_v1_6;
        }
    }
    temp_v1_7 = FIELD(arg0, s16, 0xCF0);
    if (temp_v1_7 < (s16)FIELD(frame, u16, 0x48)) {
        FIELD(arg0, s16, 0xCF0) = (s16)(temp_v1_7 + 0x380);
        if (FIELD(arg0, s16, 0xCF0) >= (s16)FIELD(frame, u16, 0x48)) {
            FIELD(arg0, s16, 0xCF0) = (s16)FIELD(frame, u16, 0x48);
        }
    }
    temp_v1_8 = FIELD(arg0, s16, 0xCF0);
    if ((s16)FIELD(frame, u16, 0x48) < temp_v1_8) {
        FIELD(arg0, s16, 0xCF0) = (s16)(temp_v1_8 - 0x380);
        if ((s16)FIELD(frame, u16, 0x48) >= FIELD(arg0, s16, 0xCF0)) {
            FIELD(arg0, s16, 0xCF0) = (s16)FIELD(frame, u16, 0x48);
        }
    }
    FIELD(arg0, s16, 0xCF4) = 0;
    func_0055C480(arg0, 0x13, (s16 *) &arg0->padCD0[8]);
}


s32 F2_func_0069F3E0(u8 *arg0) {
    u8 temp_a1;

    if (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + (u8 *)arg0), s16, 0xC00) < 0xFA) {
        return 0;
    }
    temp_a1 = FIELD(arg0, u8, 8);
    if (temp_a1 != 0) {
        if (temp_a1 == 3) {
            return 0;
        }
        if (temp_a1 == 1) {
            if (FIELD(arg0, u8, 9) == 6) {
                return 0;
            }
            if (temp_a1 == 1) {
                if (FIELD(arg0, u8, 9) == 5) {
                    return 0;
                }
            
                return 1;
            }
            return 1;
        }
        if (temp_a1 == 1) {
            if (FIELD(arg0, u8, 9) == 5) {
                return 0;
            }

            return 1;
        }
        return 1;
    }
    return 0;
}


void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    f32 var_f12;

    s16 temp_a3;

    var_f12 = fparg0;
    temp_a3 = FIELD(((u8 *)F2_D_0073C524 + (arg1 * 6)), s16, 0);
    if ((u16)arg0->layers[0].frame != temp_a3) {
        F2_D_0024B200 = 0;
        while (F2_D_0024B200 < (s32)arg0->anims->per) {
            arg0->layers[F2_D_0024B200].unk10[0xB] = FIELD((F2_D_0073C928 + ((arg2 & 0xFF) * 5) + F2_D_0024B200), u8, 0);
            F2_D_0024B200 += 1;
        }
        if (FIELD(arg0, s8, 0xD69) != 0) {
            if (temp_a3 == 0x64) {
                var_f12 = 60.0f;
            }
            func_006030A0(arg0, (s16)(s16)arg1, 0, var_f12);
            func_0055C4E0(arg0);
            return;
        }
        func_006030A0(arg0, (s16)(s16)arg1, (u32)(s32)fparg1, var_f12);
        func_0055C4E0(arg0);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_0069F6D0(u8 *arg0) {
    u8 frame[0x60];
    Vec3 v;
    s16 *var_a2;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_v1;
    s32 temp_v0;
    s32 var_a1;

    u8 *var_a0;

    temp_a2 = FIELD(arg0, s16, 0x540);
    if (temp_a2 > 0) {
        temp_a1 = FIELD(arg0, s16, 0x542);
        if (((temp_a1 < 0) ? (s32)(temp_a1 + 3) >> 2 : temp_a1 >> 2) >= temp_a2) {
            temp_v1 = FIELD(arg0, s16, 0xD76) - 1;
            FIELD(arg0, s16, 0xD76) = temp_v1;
            if (temp_v1 <= 0) {
                var_a2 = (s16 *)(frame + 0x10);
                var_a1 = 8;
                FIELD(arg0, s16, 0xD76) = (s16)(0x3C / (s32)D_0023BF7C);
                var_a0 = FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x870);
                do {
                    var_a1 -= 1;
                    temp_v0 = FIELD(var_a0, s32, 4);
                    FIELD(var_a2, s32, 0) = (s32)FIELD(var_a0, s32, 0);
                    var_a0 = (u8 *)((u8 *)var_a0 + 8);
                    FIELD(var_a2, s32, 4) = temp_v0;
                    var_a2 = (s16 *)((u8 *)var_a2 + 8);
                } while (var_a1 > 0);
                v.x = FIELD(frame, f32, 0x40);
                v.y = FIELD(frame, f32, 0x44);
                v.z = FIELD(frame, f32, 0x48);
                F2_func_005B2BF0(&v.x);
            }
        }
    }
}


s32 F2_func_0069F7A0(Thing *arg0, f32 fparg0) {
    if (arg0->layers[0].unk0 < fparg0) {
        return 0;
    }
    F2_D_0024B200 = 0;
loop_7:
    if (F2_D_0024B200 >= 4) {
        return 0;
    }
    if ((D_00476DD0[F2_D_0024B200].active != 0) && (func_005794A0(arg0, (s8)(s8)(s64)F2_D_0024B200) < 400.0f)) {
        return 1;
    }
    F2_D_0024B200 += 1;
    goto loop_7;
}


s32 F2_func_0069F850(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    switch (FIELD(arg0, u16, 0x1F2)) {
    case 0x78:
        temp_f1 = FIELD(arg0, f32, 0x1E4);
        if (temp_f1 <= 32.0f) {
            return 0x64;
        }
        if (temp_f1 <= 54.0f) {
            return 0x76;
        }
        return ((temp_f1 <= 122.0f) ? 0x4E : 0x64);
    case 0x79:
        temp_f1_2 = FIELD(arg0, f32, 0x1E4);
        if (temp_f1_2 <= 32.0f) {
            return 0x16;
        }
        if (temp_f1_2 <= 54.0f) {
            return 0x28;
        }
        return ((temp_f1_2 <= 122.0f) ? 0xAA : 0x16);
    default:
        return 0;
    }
}


s32 F2_func_0069F940(u8 *arg0, s32 arg1) {
    f32 temp_f1;
    f32 temp_f1_2;

    s32 var_v0;

    var_v0 = 0x6E;
    if (FIELD(arg0, u16, 0x1F2) != 0x6E) {
        return 0;
    }
    if (arg1 == 5) {
        temp_f1 = FIELD(arg0, f32, 0x1E4);
        if (temp_f1 <= 26.0f) {
            return 0x60;
        }
        if (temp_f1 <= 54.0f) {
            return 0x6C;
        }
        return ((temp_f1 <= 126.0f) ? 0 : 0x60);
    }
    if (arg1 == 6) {
        temp_f1_2 = FIELD(arg0, f32, 0x1E4);
        if (temp_f1_2 <= 26.0f) {
            return 0x1E;
        }
        if (temp_f1_2 <= 54.0f) {
            return 0x36;
        }
        if (temp_f1_2 <= 126.0f) {
        } else {
            var_v0 = 0x1E;
        }
        return var_v0;
    }
    return 0;
}


void F2_func_0069FA50(Thing *arg0) {
    if (FIELD(arg0, s8, 0xD69) == 0) {
        FIELD(arg0, s16, 0xD44) = 0;
        FIELD(arg0, s16, 0xD56) = 0;
        FIELD(arg0, s16, 0xD4C) = 0;
        FIELD(arg0, s16, 0xD5E) = 0;
        return;
    }
    func_0055C480(arg0, (s32)arg0->padD2D[0x10], (s16 *) &arg0->unkD2C);
}


void F2_func_0069FA90(s32 arg0, u8 *arg1) {
    FIELD(arg1, u8, 0x25) = (u8)FIELD((arg0 + ((func_001ADEF0(1) & 0xFFFF & 3) * 2)), u8, 0);
    FIELD(arg1, s8, 0x24) = 1;
    FIELD(arg1, s8, 0x26) = (s8)(2 / (s32)D_0023BF7C);
    if (FIELD(arg1, u8, 0x25) == 0xFF) {
        FIELD(arg1, s8, 0x24) = 0;
    }
}


void F2_func_0069FB20(Thing *arg0) {
    u8 frame[0x70];
    Vec3 v;
    f32 var_f1;
    f32 var_f2;

    s64 temp_v1;

    FIELD(arg0, s8, 0xD8A) = 0;
    switch (arg0->pushA.unk2[2]) {
    case 1:
        arg0->pushA.unk2[4]--;
        if (!(arg0->pushA.unk2[4] & 0xFF)) {
            arg0->pushA.unk2[2] += 1;
        }
    default:
block_28:
        func_0055C450(arg0, arg0->pushA.unk2[3], &arg0->padCD0[0x1C]);
    case 0:
        break;
    case 2:
        func_00190E00((f32 *)(frame + 0x20), arg0->mtx);
        func_001913A0(&v.x, (f32 *) &arg0->pad120[0xC], (const f32 *)(frame + 0x20));
        arg0->pushA.unk2[2] += 1;
        var_f2 = v.x;
        var_f1 = v.z;
        if (var_f2 < 0.0f) {
            var_f2 *= -1.0f;
        }
        if (var_f1 < 0.0f) {
            var_f1 *= -1.0f;
        }
        FIELD(arg0, s16, 0xD04) = (s16)FIELD(((u8 *)F2_D_0073C680 + (arg0->pushA.unk2[3] * 6)), s16, 0);
        FIELD(arg0, s16, 0xD06) = (s16)FIELD(((u8 *)F2_D_0073C682 + (arg0->pushA.unk2[3] * 6)), s16, 0);
        if (!(var_f2 <= var_f1)) {
            FIELD(arg0, s16, 0xD04) = (s16)(s32)((f32)FIELD(arg0, s16, 0xD04) * v.x);
            FIELD(arg0, s16, 0xD06) = (s16)(s32)((f32)FIELD(arg0, s16, 0xD06) * v.z);
        } else {
            FIELD(arg0, s16, 0xD06) = (s16)(s32)((f32)FIELD(arg0, s16, 0xD06) * v.x);
            FIELD(arg0, s16, 0xD04) = (s16)(s32)((f32)FIELD(arg0, s16, 0xD04) * v.z);
        }
        FIELD(arg0, s16, 0xD0C) = (s16) -((s16)FIELD(arg0, s16, 0xD04) / (s16)FIELD(((u8 *)F2_D_0073C684 + (arg0->pushA.unk2[3] * 6)), s16, 0));
        FIELD(arg0, s16, 0xD0E) = (s16) -((s16)FIELD(arg0, s16, 0xD06) / (s16)FIELD(((u8 *)F2_D_0073C684 + (arg0->pushA.unk2[3] * 6)), s16, 0));
        temp_v1 = (s16)((s64)D_0023BF7C);
        FIELD(arg0, s16, 0xD0C) = (s16)((s16)FIELD(arg0, s16, 0xD0C) / temp_v1);
        FIELD(arg0, s16, 0xD0E) = (s16)((s16)FIELD(arg0, s16, 0xD0E) / temp_v1);
        goto block_28;
    case 3:
        FIELD(arg0, s16, 0xD04) += FIELD(arg0, s16, 0xD0C);
        FIELD(arg0, s16, 0xD06) += FIELD(arg0, s16, 0xD0E);
        if (FIELD(arg0, s16, 0xD0C) > 0) {
            if (FIELD(arg0, s16, 0xD04) >= 0) {
                goto block_19;
            }
        } else if (FIELD(arg0, s16, 0xD04) <= 0) {
block_19:
            FIELD(arg0, s16, 0xD04) = 0;
        }
        if (FIELD(arg0, s16, 0xD0E) > 0) {
            if (FIELD(arg0, s16, 0xD06) >= 0) {
                goto block_24;
            }
        } else if (FIELD(arg0, s16, 0xD06) <= 0) {
block_24:
            FIELD(arg0, s16, 0xD06) = 0;
        }
        if ((FIELD(arg0, s16, 0xD04) == 0) && (FIELD(arg0, s16, 0xD06) == 0)) {
            arg0->pushA.unk2[2] = 0;
            FIELD(arg0, s8, 0xD8A) = 1;
            return;
        }
        goto block_28;
        break;
    }
}
























void F2_func_006A4C70(Npc *arg0) {
    switch (arg0->unk1150) {
    case 0:
        F2_func_006A4CE0(arg0);
        break;
    case 1:
        func_00690B20(arg0);
        break;
    case 2:
        F2_func_006A4E50((u8 *)arg0);
        break;
    }
}


void F2_func_006A4CE0(Npc *arg0) {
    switch (arg0->unkFD0[2]) {
    case 0:
        if (!(arg0->unkBA0 & 0x08000000)) {
            if (arg0->unkFB7 != 0) {
                arg0->act[0] = 0;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->unkFB8[0] = 0;
            }
            arg0->unkFB7 = 0;
            arg0->visible = 1;
        }
        if (D_0048AD94 & 0x4000) {
            arg0->unkFD0[2] += 1;
        }
        break;
    case 1:
        func_0068FEE0(arg0);
        break;
    }
}


void F2_func_006A4E50(u8 *arg0) {
    NpcRecord *temp_a2;

    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xFEE);
    temp_a2 = &D_003614F0[FIELD(arg0, u8, 0xFD1)];
    switch (temp_a1) {
    case 0:
        FIELD(arg0, s8, 1) = 0;
        temp_a2->flags &= 0xFE;
        FIELD(arg0, u8, 0xFEE) += 1;
    case 1:
        break;
    }
}


void F2_func_006A5080(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->unkC = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C);
    case 1:
        arg0->act[2] = 2;
        arg0->unkE = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
        func_00691FB0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x64);
        func_0055C4E0(arg0);
        break;
    case 2:
        arg0->unkC--;
        if (arg0->unkC < 0) {
            arg0->act[1] = 1;
            arg0->act[2] = 0;
        }
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->act[2] = 1;
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}










void F2_func_006A7DD0(Thing *arg0) {
    u8 frame[0x50];


    arg0->unkBA3 = 3;
    arg0->unkBA5 = 1;
    if (arg0->target != NULL) {
        switch (arg0->act[2]) {
        case 0:
            arg0->act[2]++;
            arg0->unkE = 0xF;
            arg0->unkD0 = 2.0f;
            func_00698060(arg0, 8, 0.0f);
            func_0055C4E0(arg0);
            return;
        case 1:
            func_0055C030(arg0, 1.0f);
            arg0->pos[1] += arg0->unkD0;
            arg0->rot[1] += func_006034E0(arg0->unkBD8, 0x800);
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                arg0->act[2] += 1;
                func_00698060(arg0, 0xB, 0.0f);
                func_0055C4E0(arg0);
                return;
            }
            break;
        case 2:
            func_0055C030(arg0, 1.0f);
            if (!(arg0->layers[0].unk0 < 24.0f)) {
                arg0->act[2] += 1;
                FIELD((frame + 0x20), s64, 0) = (s64)FIELD(&D_006FC240, s64, 0);
                FIELD((frame + 0x20), f32, 8) = (f32)D_006FC240.z;
                func_00191590((f32 *)(frame + 0x20), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
                arg0->unkCC = FIELD((frame + 0x20), f32, 0);
                arg0->unkD0 = FIELD((frame + 0x20), f32, 4);
                arg0->unkD4 = FIELD((frame + 0x20), f32, 8);
                arg0->unkE = 0xA;
                arg0->parts[0x21] &= 0xFE;
                func_005A9960(arg0, 0x6D, 1);
                return;
            }
            break;
        case 3:
            func_0055C030(arg0, 1.0f);
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
            if (arg0->unk174 != 0xFF) {
                if (!(arg0->unk170 < arg0->pos[1])) {
                    arg0->pos[1] = arg0->unk170;
                }
            }
            if (func_005780F0(arg0) != 0) {
                arg0->act[2] += 1;
                arg0->parts[0x21] |= 1;
                func_001B79B0(arg0, 8, 0);
                func_00698060(arg0, 0xC, 0.0f);
                return;
            }
            arg0->unkE--;
            if ((arg0->unkE <= 0) || (func_00698470(arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30), 0, 50.0f) != 0)) {
                arg0->act[2] += 1;
                arg0->parts[0x21] |= 1;
                func_00698060(arg0, 0xC, 0.0f);
                return;
            }
            break;
        case 4:
            if ((s8)func_0055C030(arg0, 1.0f) > 0) {
                arg0->rot[1] -= 0x8000;
                func_00698110(arg0, 2, 48.0f);
                func_00699540(arg0);
            }
            break;
        }
    }
}


void F2_func_006A8960(u8 *arg0) {
    u8 frame[0x30];
    Vec3 v;


    FIELD(arg0, s16, 0xC) = 0;
    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    v.y += 500.0f;
    FIELD(arg0, f32, 0xD60) = func_005E5B40(&v.x, (frame + 0x2F), 0x81);
    if (FIELD(frame, u8, 0x2F) == 0x81) {
        FIELD(arg0, s16, 0xC) = 1;
    }
}


void F2_func_006A89E0(Thing *arg0) {
    if ((arg0->unkC != 0) && (arg0->pos[1] <= arg0->unkD48[0])) {
        func_001B79B0(arg0, 0xD, 0);
        arg0->unkC = 0;
    }
}


void F2_func_006A9C80(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 5;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x209);
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0xBBB) = 3;
    FIELD(arg0, s8, 0xCE5) = 0xFF;
    FIELD(arg0, s8, 0xCE6) = 0xFF;
    FIELD(arg0, s8, 0xCE4) = 0xFF;
    FIELD(arg0, s8, 0xCE7) = 0xFF;
    FIELD(arg0, f32, 0x3C) = (f32)(400.0f + *D_006FC1EC);
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 0xD;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_006A9D30(Thing *arg0) {
    u8 var_v0;

    if ((arg0->unkBA3 == 1) || (arg0->unkBA3 == 2)) {
        arg0->unkBA0 = 0;
    } else if (func_001ADEF0(1) & 0xFFFF & 1) {
        arg0->unkBA0 = 0;
    } else {
        if (func_001ADEF0(1) & 0xFFFF & 3) {
            var_v0 = 1;
        } else {
            var_v0 = 8;
        }
        arg0->unkBA0 = var_v0;
    }
    arg0->act[0] = 1;
    arg0->act[1] = arg0->unkBA0;
    func_006979D0(arg0);
    arg0->unkC36 = 1;
}


void F2_func_006AC260(Thing *arg0, f32 fparg0) {
    u8 frame[0x40];
    Vec3 v;

    switch (((u16)arg0->layers[0].frame)) {
    case 0xA0:
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        func_00578DB0(0x26, arg0, 0, 2, fparg0);
        func_00578DB0(0x30, arg0, 0, 2, fparg0);
        func_00578DB0(0x38, arg0, 0, 2, fparg0);
        func_00578DB0(0x40, arg0, 0, 2, fparg0);
        func_00578DB0(0x48, arg0, 0, 2, fparg0);
        break;
    case 0xA1:
        func_00578DB0(8, arg0, 0, 2, fparg0);
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        func_00578DB0(0x28, arg0, 0, 2, fparg0);
        break;
    case 0xA2:
        func_00578DB0(2, arg0, 0, 2, fparg0);
        func_00578DB0(0xA, arg0, 0, 2, fparg0);
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        func_00578DB0(0x22, arg0, 0, 2, fparg0);
        func_00578DB0(0xE, arg0, 2, 0, fparg0);
        func_00578DB0(0x1C, arg0, 2, 0, fparg0);
        break;
    case 0xA3:
        func_00578DB0(2, arg0, 0, 2, fparg0);
        func_00578DB0(0xE, arg0, 0, 2, fparg0);
        func_00578DB0(0x16, arg0, 0, 2, fparg0);
        func_00578DB0(0x1E, arg0, 0, 2, fparg0);
        func_00578DB0(0x10, arg0, 2, 0, fparg0);
        break;
    case 0xC8:
        func_00578DB0(0x54, arg0, 0, 2, fparg0);
        func_00578DB0(0x5C, arg0, 0, 2, fparg0);
        func_00578DB0(0x64, arg0, 0, 2, fparg0);
        func_00578DB0(0x6C, arg0, 0, 2, fparg0);
        func_00578DB0(0x74, arg0, 0, 2, fparg0);
        func_00578DB0(0x7C, arg0, 0, 2, fparg0);
        func_00578DB0(0x6C, arg0, 0, 2, fparg0);
        break;
    case 0xFA:
        func_00578DB0(2, arg0, 0, 2, fparg0);
        func_00578DB0(0xA, arg0, 0, 2, fparg0);
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        break;
    case 0xFB:
        func_00578DB0(2, arg0, 0, 2, fparg0);
        func_00578DB0(0xA, arg0, 0, 2, fparg0);
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        func_00578DB0(0x22, arg0, 0, 2, fparg0);
        func_00578DB0(0x2A, arg0, 0, 2, fparg0);
        func_00578DB0(0x32, arg0, 0, 2, fparg0);
        func_00578DB0(0x3A, arg0, 0, 2, fparg0);
        func_00578DB0(0x42, arg0, 0, 2, fparg0);
        func_00578DB0(0x4A, arg0, 0, 2, fparg0);
        func_00578DB0(0x52, arg0, 0, 2, fparg0);
        func_00578DB0(0x5A, arg0, 0, 2, fparg0);
        func_00578DB0(0x18, arg0, 3, 0, fparg0);
        break;
    case 0xFC:
        func_00578DB0(4, arg0, 0, 2, fparg0);
        func_00578DB0(0xC, arg0, 0, 2, fparg0);
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        break;
    case 0x12C:
        func_00578DB0(2, arg0, 6, 0, fparg0);
        func_00578DB0(6, arg0, 0, 2, fparg0);
        func_00578DB0(0xE, arg0, 0, 2, fparg0);
        func_00578DB0(0x16, arg0, 0, 2, fparg0);
        func_00578DB0(0x1E, arg0, 0, 2, fparg0);
        func_00578DB0(0x26, arg0, 0, 2, fparg0);
        func_00578DB0(0x2E, arg0, 0, 2, fparg0);
        func_00578DB0(0x36, arg0, 0, 2, fparg0);
        break;
    case 0x12E:
        func_00578DB0(2, arg0, 7, 0, fparg0);
        func_00578DB0(6, arg0, 0, 2, fparg0);
        func_00578DB0(0xE, arg0, 0, 2, fparg0);
        func_00578DB0(0x16, arg0, 0, 2, fparg0);
        break;
    case 0x12F:
        FIELD(&v.x, f32, 0) = arg0->pos[0];
        FIELD(&v.x, f32, 4) = (f32)arg0->pos[1];
        FIELD(&v.x, f32, 8) = (f32)arg0->pos[2];
        v.y += 500.0f;
        func_005E5B40(&v.x, (frame + 0x3F), 0x81);
        if (FIELD(frame, u8, 0x3F) != 0x81) {
            func_00578DB0(2, arg0, 4, 0, fparg0);
        }
        break;
    case 0x131:
        func_00578DB0(0x2C, arg0, 2, 0, fparg0);
        func_00578DB0(8, arg0, 0, 2, fparg0);
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        func_00578DB0(0x24, arg0, 0, 2, fparg0);
        func_00578DB0(0x2C, arg0, 0, 2, fparg0);
        break;
    case 0x132:
        func_00578DB0(2, arg0, 9, 0, fparg0);
        func_00578DB0(2, arg0, 5, 0, fparg0);
        break;
    case 0x133:
        func_00578DB0(2, arg0, 7, 0, fparg0);
        func_00578DB0(6, arg0, 0, 2, fparg0);
        func_00578DB0(0x10, arg0, 0, 2, fparg0);
        break;
    case 0x134:
        if (arg0->hp > 0) {
            func_00578DB0(2, arg0, 6, 0, fparg0);
        } else {
            func_00578DB0(2, arg0, 7, 0, fparg0);
        }
        func_00578DB0(8, arg0, 0, 2, fparg0);
        func_00578DB0(0x10, arg0, 0, 2, fparg0);
        break;
    }
}


void F2_func_006ACB10(Thing *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_v1;
    s32 var_v0;
    u8 temp_v1_2;

    u8 *temp_s1;

    FIELD(arg0, f32, 0xD44) = (f32)arg0->unk170;
    if ((arg0->unkBE8[0] == 0) && (arg0->act[0] != 0)) {
        FIELD(arg0, f32, 0xD40) = (f32) *D_0047092C;
        if (arg0->unkBA3 == 2) {
            arg0->pos[1] = FIELD(arg0, f32, 0xD40);
        }
    }
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unkBA5 = 0;
    arg0->unkC82 = 0;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    temp_s1 = arg0->target;
    if (temp_s1 != NULL) {
        arg0->unkBD4 = func_00579AD0(arg0, (DrawObjFull *) temp_s1);
        arg0->unkBD8 = (s16)func_006A1420(arg0, (const f32 *)((u8 *)temp_s1 + 0x38)) - arg0->rot[1];
    }
    func_0060EB00(arg0);
    if (arg0->unk12 > 0) {
        arg0->unk12--;
    }
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_006AF830(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_0069F5C0(arg0);
            }
            func_00576690(arg0, 2);
        }
    }
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    arg0->unkC29 = arg0->unkBA3;
    ((s16 (*)(Thing *)) F2_D_0073E030[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        func_0069FAD0(arg0);
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    if (arg0->unkBA3 == 1) {
        arg0->unk54A |= 4;
    }
    if (arg0->unk4 == 0) {
        if (arg0->unkBA3 == 0) {
            var_f0 = FIELD(F2_D_0073E250, f32, 0xC);
            arg0->unk1AC.v[0] = FIELD(F2_D_0073E250, f32, 0);
            arg0->unk1AC.v[1] = FIELD(F2_D_0073E250, f32, 4);
            arg0->unk1AC.v[2] = FIELD(F2_D_0073E250, f32, 8);
        } else {
            var_f0 = FIELD(F2_D_0073E254, f32, 0xC);
            arg0->unk1AC.v[0] = FIELD(F2_D_0073E254, f32, 0);
            arg0->unk1AC.v[1] = FIELD(F2_D_0073E254, f32, 4);
            arg0->unk1AC.v[2] = FIELD(F2_D_0073E254, f32, 8);
        }
        arg0->unk1AC.v[3] = var_f0;
    }
    func_006A0D90(arg0);
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_0073E0B8, &arg0->padCD0[8]);
    if (arg0->unkBA3 != 0) {
        arg0->unkBA5 = 1;
    }
    if ((arg0->act[0] == 1) && ((temp_v1_2 = arg0->act[1], (temp_v1_2 == 1)) || (temp_v1_2 == 4)) && (arg0->act[2] != 0)) {
        switch (arg0->unkBA3) {
        case 0:
            func_0069FD90(arg0);
            break;
        case 1:
            func_006A0010(arg0);
            break;
        case 2:
            func_0069FD90(arg0);
            break;
        }
    }
    if (arg0->unkBA3 == 2) {
        temp_f1 = FIELD(arg0, f32, 0xD40);
        if (!(arg0->pos[1] <= temp_f1)) {
            arg0->pos[1] = temp_f1;
        }
    }
    if (arg0->act[1] != 7) {
        if (arg0->unkBA3 == 1) {
            temp_f2 = arg0->pos[1];
            var_f0_2 = 100.0f + FIELD(arg0, f32, 0xD44);
            if (temp_f2 < var_f0_2) {
                goto block_47;
            }
            var_f0_2 = FIELD(arg0, f32, 0xD40) - 100.0f;
            if (!(temp_f2 <= var_f0_2)) {
block_47:
                arg0->pos[1] = var_f0_2;
            }
        }
        func_0069FC90(arg0);
    }
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006ACEC0(Thing *arg0) {
    u8 frame[0x30];

    u8 temp_a0;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->shadow = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    if (arg0->unk4 != 0) {
        arg0->unkC70.v[0] = FIELD(F2_D_0073E258, f32, 0);
        arg0->unkC70.v[1] = FIELD(F2_D_0073E258, f32, 4);
        arg0->unkC70.v[2] = FIELD(F2_D_0073E258, f32, 8);
        arg0->unkC70.v[3] = FIELD(F2_D_0073E258, f32, 0xC);
        arg0->unkBA3 = 0;
        if (D_00306590.unk1A == 0x1E) {
            if (D_00306590.unk1C == 0xE) {
                arg0->unkC70.v[3] = F2_D_002492F0;
            } else {
                goto block_5;
            }
        } else {
block_5:
            if ((D_00306590.unk1A == 6) && (D_00306590.unk1C == 0x30)) {
                arg0->unkC70.v[3] = F2_D_002492F4;
            }
        }
    } else {
        arg0->unkC70.v[0] = FIELD(F2_D_0073E250, f32, 0);
        arg0->unkC70.v[1] = FIELD(F2_D_0073E250, f32, 4);
        arg0->unkC70.v[2] = FIELD(F2_D_0073E250, f32, 8);
        arg0->unkC70.v[3] = FIELD(F2_D_0073E250, f32, 0xC);
        arg0->unkC94 |= 0xC4;
    }
    arg0->unk1A8 = (u8 *) F2_D_0024A088;
    arg0->unk1D8 = (u8 *) F2_D_0024A08C;
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unkC94 |= 0x201;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 3;
    arg0->unk552 = 3;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
    if (arg0->unkBA3 != 0) {
        if (func_006A0A40(arg0, (f32 *) &arg0->pushA.unk2[6], (f32 *) arg0->pushB.unk2) != 0) {
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], (s8)arg0->unkBA3);
            if (arg0->unkBA3 == 1) {
                func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pushB.unk2), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
            }
        } else {
            arg0->unkBA3 = 0;
        }
    } else {
        FIELD(arg0, s32, 0xD18) = 0;
        FIELD(arg0, s32, 0xD1C) = 0x3F800000;
        FIELD(arg0, s32, 0xD20) = 0;
    }
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    FIELD(arg0, f32, 0xD44) = func_005E5B40(arg0->pos, (frame + 0x2F), 0xFF);
    if ((arg0->hp <= 0) || (temp_a0 = arg0->set, (D_00386310[temp_a0] != 0xFF)) || (FIELD((D_0071A075 + (temp_a0 * 0x60)), u8, 0) == 1)) {
        *D_0071A050[arg0->set] = 0;
        arg0->unkBA3 = 0;
        arg0->act[0] = 4;
        arg0->act[1] = arg0->unkB9E;
        arg0->act[2] = 5;
        arg0->act[3] = 0;
        arg0->hp = 0;
        if (arg0->act[1] != 2) {
            if (arg0->act[1] != 5) {
                arg0->act[1] = 5;
            }
        }
    } else {
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_0069F5C0(arg0);
    }
    arg0->unkC36 = 7;
    func_006A1310(arg0);
}


s32 F2_func_006AF830(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 var_v0;
    s64 temp_s0;
    s64 temp_s3;
    s64 var_s2;
    s8 *var_v0_2;
    s8 var_a1;
    u8 temp_v1;

    u8 var_s1;

    var_s2 = 0;
    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    arg0->unkB1F = (u8)((u32)(((func_005795F0(arg0, (s8)temp_v0->kind) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
    D_006F74F0[arg0->pad140[1]](arg0, 7);
    func_001B79B0(arg0, 6, 0);
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_a1 = 1;
    temp_s3 = (s8)(func_0060F0C0(arg0, temp_v0, 0x3E8));
    if (temp_s3 == 1) {
        var_v0_2 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
        goto block_8;
    }
    var_a1 = 2;
    if (temp_s3 == 2) {
        var_v0_2 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
block_8:
        *var_v0_2 = var_a1;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        arg0->parts[0x21] |= 1;
        if (arg0->act[1] == 1) {
            arg0->act[0] = 4;
            arg0->act[1] = 0;
        } else if (temp_s3 != 0) {
            func_0069F9A0(arg0);
        } else {
            func_0069FA30(arg0);
        }
        break;
    case 3:
        if (temp_s3 != 0) {
            if (arg0->act[1] == 0) {
                func_0069F9A0(arg0);
            } else {
                goto block_20;
            }
        } else {
block_20:
            func_005777B0(F2_D_0024A080, &arg0->padCD0[8]);
            var_s2 = 1;
        }
        break;
    case 4:
        if (temp_s3 == 1) {
            if ((arg0->act[1] == 0) || (arg0->act[1] == 3)) {
                arg0->act[0] = 4;
                arg0->act[1] += 2;
            } else {
                goto block_27;
            }
        } else {
block_27:
            func_005777B0(F2_D_0024A080, &arg0->padCD0[8]);
            var_s2 = 1;
        }
        break;
    default:
        temp_v1 = arg0->act[1];
        if (temp_v1 == 7) {
            func_005777B0(F2_D_0024A080, &arg0->padCD0[8]);
            var_s2 = 1;
        } else if (temp_v1 == 6) {
            func_005777B0(F2_D_0024A080, &arg0->padCD0[8]);
            var_s2 = 1;
        } else if (temp_s3 != 0) {
            func_0069F9A0(arg0);
        } else {
            func_0069FA30(arg0);
        }
        break;
    }
    temp_s0 = (s8)(var_s2);
    if (temp_s0 == 0) {
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    }
    if (temp_s3 != 1) {
        var_v0 = temp_s0 + 1;
        if (temp_s3 == 2) {
            if (D_00386310[arg0->set] != 0xFF) {
                goto block_40;
            }
            goto block_48;
        }
    } else {
block_40:
        if (arg0->act[0] == 3) {
            var_s1 = 2;
            if (arg0->act[1] == 0) {
                var_s1 = 5;
            }
        } else if (arg0->act[0] == 4) {
            var_s1 = 5;
            if (arg0->act[1] < 3) {
                var_s1 = 2;
            }
        }
        func_00577CA0(arg0, var_s1);
block_48:
        var_v0 = temp_s0 + 1;
    }
    return var_v0 & 0xFF;
}


void func_0068FFA0(Npc *n) {
    Vec3 v;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0073CBC8, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0073CBC8, f32, 8);
    n->goal[0] = v.x;
    n->goal[1] = v.y;
    n->goal[2] = v.z;
    func_0068AE50(n, n->goal);
    if (!(n->unkBA0 & 0x08000000)) {
        if (n->unkFB7 != 1) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 1;
        n->visible = 1;
    }
    if (!(func_00634380((DrawObjFull *) n, n->goal) >= 20.0f)) {
        func_0068FEE0(n);
    }
}


void func_0068C860(Thing *t) {
    u8 temp_s1;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        FIELD(t, s32, 0xD00) = 3;
        FIELD(t, s16, 0xD04) = (s16)(0xA / (s32)D_0023BF7C);
        temp_s1 = D_0023AFD8[t->act[1]];
        t->unkE = D_0023AFF0[func_001ADEF0(1) & 0xFFFF & 3];
        t->unkE = (s16)((s16)t->unkE / (s32)D_0023BF7C);
        if ((u16)t->layers[0].frame != FIELD(((u8 *)D_006FBA74 + ((temp_s1 & 0xFF) * 6)), s16, 0)) {
            func_0068DF20(t, 0.0f, (s16)D_0023AFD8[t->act[1]], 0xA);
            return;
        }
        t->unk12 = 1;
    default:
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    case 1:
        t->unkE--;
        if (t->unkE <= 0) {
            func_0068DF90(t, 1);
        }
        if ((func_00604000(t, 0xFA) != 0) && (func_006035C0(t, D_0023BF8C, 0x2AA8, (f32)0x44C, 0) != 0)) {
            func_0068E6C0(t);
            return;
        }
        func_0055C030(t, *D_006F4DC0[t->unkBA1]);
        break;
    }
}


void func_0068D260(Thing *t) {
    if (t->act[1] == 3) {
        t->padCD0[0x23] = 1;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x4A;
    case 0:
        t->act[2] += 1;
        func_0068DF20(t, 0.0f, 0xC, 0xA);
        break;
    case 1:
        func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0));
        if ((s8)t->layers[0].unk8[5] & 0x40) {
            t->act[2] += 1;
            func_0068DF20(t, 0.0f, (s16)D_0023AFE8[t->act[1]], 0xA);
            FIELD(t, s32, 0xD00) = 2;
            FIELD(t, s16, 0xD04) = (s16)(0xA / (s32)D_0023BF7C);
            func_0055C4B0(t);
            t->unkC37 = func_001ADEF0(1) & 0xFFFF & 7;
        }
        break;
    case 2:
        func_0055C030(t, FIELD(((u8 *)D_006F4DC8 + (t->unkBA1 * 0xC)), f32, 0));
        if ((s8)t->layers[0].unk8[5] & 0x40) {
            if (t->act[1] == 0) {
                FIELD(t, s16, 0xD06) = (s16)(0x168 / (s32)D_0023BF7C);
            }
            func_0068DF90(t, 0);
        }
        break;
    }
}


void func_0068DA60(Thing *t) {
    u8 frame[0x50];
    Vec3 v;
    f32 temp_f1;
    s16 temp_v0;
    s32 var_s0;

    u16 var_v1;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023BF88 = t->unk11C;
    switch (t->act[2]) {
    case 0:
        func_0060DE90(t, t->kind);
        func_006352B0(D_0023BF88);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x46;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->unkC39 = 0;
        t->rot[1] = -0x8000;
        t->hp = -1;
        FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = -1;
        t->unkC = (s16)(0x5A / (s32)D_0023BF7C);
        t->unkC38 = func_001ADEF0(1) & 0xFFFF & 7;
        t->unk12 = 1;
        func_0068DF20(t, 0.0f, 0xD, 0);
        func_0055C4B0(t);
        break;
    case 1:
        temp_v0 = t->unkC - 1;
        t->unkC = temp_v0;
        var_s0 = 0;
        if (temp_v0 <= 0) {
            var_s0 = 1 & 0xFF;
        }
        if (func_0055C030(t, D_00239D4C) != 0) {
            var_s0 = 1;
        }
        if (var_s0 != 0) {
            t->act[2] += 1;
            func_0068DF20(t, 0.0f, 0xE, 0xA);
            func_0055C4B0(t);
            func_006BE560(0);
            t->act[3] = 1;
            t->unkC = 1;
        }
        break;
    case 2:
        func_0055C030(t, D_00239D4C);
        if (!(t->layers[0].unk0 < 334.0f)) {
            t->act[2] += 1;
            var_v1 = t->unk54A | 7;
block_21:
            t->unk54A = var_v1;
        }
        break;
    case 3:
        t->unk54A |= 7;
        if (func_0055C030(t, D_00239D4C) != 0) {
            t->act[2] = 0x63;
            t->visible = 0;
            func_006BE560(0);
        }
        break;
    default:
        var_v1 = t->unk54A | 7;
        goto block_21;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        t->unkC--;
        if (t->unkC < 0) {
            t->act[3] += 1;
            t->unk54A |= 7;
            t->pos[0] = (f32)0x16A8;
            t->pos[1] = (f32) -0x3B6;
            t->pos[2] = (f32)0x11AD;
            t->prevPos[0] = t->pos[0];
            t->prevPos[1] = t->pos[1];
            t->prevPos[2] = t->pos[2];
        }
        break;
    default:
        t->unk54A |= 7;
        break;
    }
    if (D_006FBAC8 == (u16)t->layers[0].frame) {
        temp_f1 = t->layers[0].unk0;
        if (!(temp_f1 < 160.0f)) {
            if (temp_f1 <= 340.0f) {
                t->unk12--;
                if (t->unk12 <= 0) {
                    t->unk12 = (func_001ADEF0(1) & 0xFFFF & 7) + 0xA;
                    FIELD(frame, f32, 0x30) = 2.0f;
                    FIELD(frame, s32, 0x34) = 0x40000000;
                    FIELD(frame, s32, 0x38) = 0x40000000;
                    t->unkC38 &= 7;
                    v.x = t->pos[0] + (f32) *D_006FB8E0[t->unkC38];
                    v.y = 100.0f + t->pos[1];
                    v.z = t->pos[2] + (f32)FIELD((D_006FB8E2 + (t->unkC38 * 4)), s16, 0);
                    func_005B95C0(&v.x, (f32 *)(frame + 0x30), 1);
                    func_005B95C0(&v.x, (f32 *)(frame + 0x30), 4);
                    func_001B79B0(t, func_001ADEF0(1) & 0xFFFF & 1, 0);
                    t->unkC38 += 1;
                    if ((s32)t->unkC38 >= 7) {
                        t->unkC38 = func_001ADEF0(1) & 0xFFFF & 7;
                    }
                }
            }
        }
        if (func_0060E050(t) != 0) {
            t->unkC36 = 0x59;
        }
    }
}


void func_0068DF20(Thing *t, f32 start, s32 n, u32 blend) {
    if ((u16) t->layers[0].frame != FIELD(((u8 *)D_006FBA74 + (n * 6)), s16, 0)) {
        func_006030A0(t, (s16) ((s16)(n)), (u32) ((s8)(blend)), start);
        func_0055C4E0(t);
        return;
    }
    func_0055C030(t, 1.0f);
}


void func_0068C2A0(Thing *t) {
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s16 var_v0;
    s16 var_v0_2;
    u8 *temp_a4;

    u8 *temp_v0_6;

    t->unk54A = 0x10;
    t->unkC36 = 0;
    t->unkC94 &= ~1;
    t->padCD0[0x23] = 0;
    t->unkBA5 = 1;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    FIELD(t, s32, 0x4EC) = 0;
    FIELD(t, s32, 0x4E8) = 0;
    FIELD(t, s32, 0x4E4) = 0;
    D_0023BF8C = (DrawObjFull *) t->target;
    if (t->target != NULL) {
        t->unkBD4 = func_00579440(t, (s8)D_0023BF8C->kind);
    }
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0);
    if ((t->act[0] != 0) && (t->act[0] != 4) && (t->unk13F != 0)) {
        func_0068E760(t);
    }
    temp_v0_2 = FIELD(t, s16, 0xD06);
    if (temp_v0_2 > 0) {
        FIELD(t, s16, 0xD06) = (s16)(temp_v0_2 - 1);
    }
    temp_v0_3 = FIELD(t, s16, 0xD08);
    if (temp_v0_3 > 0) {
        FIELD(t, s16, 0xD08) = (s16)(temp_v0_3 - 1);
    }
    func_0060EB00(t);
    ((s16 (*)(Thing *)) D_006FB870[t->act[0]])(t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset(t->unkC0, 0, 0xC);
    }
    temp_v0_4 = FIELD(t, s16, 0xD04);
    if (temp_v0_4 != 0) {
        temp_v0_5 = temp_v0_4 - 1;
        FIELD(t, s16, 0xD04) = temp_v0_5;
        if (temp_v0_5 <= 0) {
            func_001B79B0(t, FIELD(t, s32, 0xD00), 0);
            FIELD(t, s16, 0xD04) = 0;
        }
    }
    func_006031B0(t);
    if (t->act[0] != 4) {
        var_v0 = 1;
        if (t->active != 0) {
loop_21:
            D_0023BF94 = var_v0;
            if (D_0023BF94 < 0x10) {
                func_0068EBF0(t, D_0023BF94 & 0xFF);
                var_v0 = D_0023BF94 + 2;
                goto loop_21;
            }
            var_v0_2 = 1;
loop_24:
            D_0023BF94 = var_v0_2;
            if (D_0023BF94 < 0x10) {
                temp_v0_6 = D_00720130 + (D_0023BF94 * 0x1C);
                func_0055C480(t, (s32)FIELD(temp_v0_6, u8, 0x1A), (s16 *)((u8 *)temp_v0_6 + 2));
                var_v0_2 = D_0023BF94 + 2;
                goto loop_24;
            }
            D_0023BF94 = 0;
            while (D_0023BF94 < 0x10) {
                temp_a4 = D_00720130 + (D_0023BF94 * 0x1C);
                FIELD(temp_a4, s16, 2) = (s16)FIELD(temp_a4, s16, 0x1E);
                FIELD(temp_a4, s16, 4) = (s16)FIELD(temp_a4, s16, 0x20);
                FIELD(temp_a4, s16, 6) = (s16)FIELD(temp_a4, s16, 0x22);
                FIELD(temp_a4, s16, 8) = (s16)FIELD(temp_a4, s16, 0x24);
                FIELD(temp_a4, s16, 2) = (s16) -FIELD(temp_a4, s16, 2);
                FIELD(temp_a4, s16, 4) = (s16) -FIELD(temp_a4, s16, 4);
                FIELD(temp_a4, s16, 6) = (s16) -FIELD(temp_a4, s16, 6);
                func_0055C480(t, (s32)FIELD(temp_a4, u8, 0x1A), (s16 *)((u8 *)temp_a4 + 2));
                D_0023BF94 += 2;
            }
        }
    }
    t->unkBAC[8] = (u8)t->unkC36;
    func_0068EAB0(t);
    if (t->act[0] != 4) {
        t->pos[1] = 20.0f + FIELD(t, f32, 0xCF0);
    }
    FIELD((D_0071A04C + (t->set * 0x60)), s16, 0) = t->hp;
}


void func_00691C40(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A018[t->act[1]])(t);
}


void func_00697380(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A040[t->act[1]])(t);
}


void func_006994D0(Actor *a) {
    if ((a->state == 1) && (a->substate == 7)) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00((f32 *)((u8 *)a + 0xD30), (f32 *) a->unkD18, (s8)a->unkBA4[0x17]);
    func_00698350((Thing *) a);
}

#endif

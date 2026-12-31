#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "camera.h"
#include "effect.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "thanatos.h"
#include "thing.h"
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);

DrawObjFull *func_00605D80(Thing *t);
DrawObjFull *func_0061F060(DrawObjFull *o);
DrawObjFull *func_00634FC0(DrawObjFull *o, f32 range, s32 test);
DrawObjFull *func_006350A0(DrawObjFull *o);
Obj250L *func_00620B70(s16 id);



extern Vec3 D_006DD8A8;
extern Vec3 D_006DD8B8;
extern Vec3 D_006DD8C8;
extern Vec3 D_006DD8D8;
extern Vec3 D_006DD8E8;
extern Vec3 D_006DD8F8;
extern f32 D_00239CCC;
extern f32 D_00239CD0;
extern f32 D_00239D30;
extern f32 D_00239D7C;
extern f32 D_00239D80;
extern f32 D_00239E20;
extern f32 D_00239E34;
extern f32 D_006DD910[2][3];
extern f32 D_006F4DC4[];
extern f32 D_006F4DC8[];
extern f32 F2_D_0024928C;
extern f32 F2_D_002492C0;
extern f32 F2_D_002492C8;
extern s32 D_0023BED8;
extern s32 D_00389664;
extern s32 D_006DD850[];
extern s32 D_006DDB30[];
extern s32 D_006DE5C0[];
extern s32 D_006DE5E0[];
extern s32 D_006DE630[];
extern s32 D_006DE640[];
extern s32 D_006DE660[];
extern s32 D_006DE680[];
extern s32 D_006DE968;
extern s32 D_006DE9A4;
extern s32 D_006DE9A8;
extern s32 F2_D_00249CE4;
extern s32 F2_D_0071F928;
extern s64 F2_D_00249CD8;
extern u16 D_0038968A[];
extern u16 D_003967D6[][0x1E];
extern u16 D_006DD9B0[][2];
extern u16 D_006DE964;
extern u32 D_006DE8AC;




extern u8 D_003E8230[][0x1170];
extern u8 D_006DC460[];
extern u8 D_006DD1A0[];

extern u8 D_006DD210[];
extern u8 D_006DD270[];
extern u8 D_006DD2D0[];
extern u8 D_006DD340[];
extern u8 D_006DD390[];
extern u8 D_006DD3D0[];
extern u8 D_006DD410[];
extern u8 D_006DD440[];
extern u8 D_006DD460[];
extern u8 D_006DD5E0[];
extern u8 D_006DD610[];
extern u8 D_006DD630[];
extern u8 D_006DD690[];
extern u8 D_006DD6F0[];
extern u8 D_006DD7B0[];
extern u8 D_006DD7D0[];
extern u8 D_006DD830[];
extern u8 D_006DD932[];
extern u8 D_006DD934[];
extern u8 D_006DD936[];
extern u8 D_006DD938[];
extern u8 D_006DD93A[];
extern u8 D_006DD93C[];
extern u8 D_006DD93E[];
extern u8 D_006DD940[];
extern u8 D_006DD942[];
extern u8 D_006DD944[];
extern u8 D_006DD946[];
extern u8 D_006DE6A8[];
extern u8 D_006DE6F0[];
extern u8 D_006DE700[];
extern u8 D_006DE710[];
extern u8 D_006DE720[];
extern u8 D_006F7B20[];
extern u8 D_0071A050[][0x60];
extern u8 D_0071A05A[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_003463B0[];
extern u8 F2_D_003466B0[];
extern u8 F2_D_0049010C[];
extern u8 F2_D_0071E7E0[];
extern u8 F2_D_0071E9C0[];
extern u8 F2_D_0071EAA0[];
extern u8 F2_D_0071EAB0[];
extern u8 F2_D_0071EB00[];
extern u8 F2_D_0071F728[];
extern u8 F2_D_0071F738[];
extern u8 F2_D_007374B0[];
extern u8 F2_D_00760631[];
extern u8 F2_D_00760669[];
extern u8 F2_D_00760670[];
f32 func_00340100(s16 a);
void func_0062BAA0(Thing *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_00605540(s16 a, f32 d, f32 k);

s32 F2_func_00613CA0(s32 arg0, f32 *arg1, u32 arg2);
s32 F2_func_00630940(Thing *arg0);
s32 F2_func_0063DF80(void *arg0);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B1460(void *fn, void *arg, f32 *pos);




s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
void func_005E5AF0(void *, void *, s32);
s32 func_005E6370(u32 kind);





s32 func_0060EA80(Thing *t);

s32 func_00619760(DrawObjFull *o, u8 i);

s32 func_006198F0(DrawObjFull *o);
s32 func_0061AA50(DrawObjFull *o);
s32 func_0061AE30(DrawObjFull *o);
s32 func_0061AEC0(DrawObjFull *o);
s32 func_0061B1D0(DrawObjFull *o);
s32 func_0061B580(DrawObjFull *o);
s32 func_0061B730(DrawObjFull *o);
s32 func_0061B8D0(DrawObjFull *o);
s32 func_0061BAA0(DrawObjFull *o);
s32 func_0061BC50(DrawObjFull *o);
s32 func_0061BE30(DrawObjFull *o);
s32 func_0061BF60(DrawObjFull *o);
s32 func_0061C2D0(DrawObjFull *o);
s32 func_0061C490(DrawObjFull *o, u8 set);
s32 func_0061C4F0(DrawObjFull *o, u8 set);
s32 func_0061C580(DrawObjFull *o, s32 a);
s32 func_0061C590(DrawObjFull *o, u8 set);
s32 func_0061C650(DrawObjFull *o, u8 set);
s32 func_0061CCF0(DrawObjFull *o, u8 set);
s32 func_0061CD90(DrawObjFull *o, u8 set);
s32 func_0061CE50(DrawObjFull *o);
s32 func_0061CF40(DrawObjFull *o);
s32 func_0061D000(DrawObjFull *o);
s32 func_0061D090(DrawObjFull *o);
s32 func_0061D0F0(DrawObjFull *o);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DB40(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_0061E020(DrawObjFull *o);
s32 func_0061E810(DrawObjFull *o);
s32 func_0061E8B0(DrawObjFull *o);
s32 func_0061EA40(DrawObjFull *o);
s32 func_0061EC50(DrawObjFull *o);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
s32 func_006295B0(Thing *arg0);
s32 func_0062C0E0(void *arg0, f32 *arg1);
s32 func_0062DA50(DrawObjFull *o, DrawObjFull *p, s8 mode);
s32 func_0062E880(DrawObjFull *o);
s32 func_00635500(DrawObjFull *o, s32 angle, f32 dist);
s32 func_00635970(DrawObjFull *o);
s32 func_00636F60(DrawObjFull *o);
s32 func_0067D590(u8 item, DrawObjFull *o);
s32 func_0067D6C0(DrawObjFull *o);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_006AC490(void);
s32 F2_func_00611600(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_00613F90(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 func_00628DC0(Thing *arg0);
s32 func_0062ABA0(void *arg0, void *arg1, void *arg2);
s8 func_006062C0(Thing *t, f32 *p);
s8 func_0060EF10(void *t);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u16 func_00635120(DrawObjFull *p);
u8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_00631920(u8 type, u8 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_005B3980(f32 *arg0);
void F2_func_00615C90(u8 *arg0);
void F2_func_00615CB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void F2_func_00615D30(Thing *arg0, s32 arg1);
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);
void F2_func_00615E80(Thing *arg0, f32 fparg0);
void F2_func_00617370(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);
void F2_func_006174B0(DrawObjFull *arg0);
void F2_func_0061AF90(DrawObjFull *arg0);
void F2_func_0061EE60(DrawObjFull *arg0);
void F2_func_00626BB0(u8 *arg0);
void F2_func_00629910(Obj250L *arg0);
void F2_func_0062B8A0(Thing *arg0);
void F2_func_00631CE0(DrawObjFull *arg0);
void F2_func_00639CF0(void *arg0, void *arg1, void *arg2, f32 fparg0, f32 fparg1);
void func_00190E00(f32 *out, const f32 *m);
void func_001AF240(s32 player);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7290(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_00345D00(Obj250L *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00540080(u16 n);
void func_00560080(Obj250L *p, void *out, u16 id, s32 n);
void func_00560400(s32 unused, void **out, s32 n);
void func_00560430(Obj250L *p, EffectPart *e);
void func_00560550(Obj250L *p, EffectPart *e, f32 f);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00581320(u8 i);
void func_00581560(u8 i);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);


void func_005ADB20(DrawObjFull *o);
void func_005C4260(void);
void func_005C5A90(DrawObjFull *o, s32 a);




void func_00606150(Thing *t, s8 *s);

void func_0060E2D0(Thing *t, s32 a);

void func_0060F3F0(DrawObjFull *o);
void func_0060FBA0(DrawObjFull *o);

void func_006110B0(DrawObjFull *o);
void func_00611B80(DrawObjFull *o);
void func_00612210(DrawObjFull *o);
void func_00612710(DrawObjFull *o);
void func_00615080(DrawObjFull *o);
void func_00615840(DrawObjFull *o);
void func_00615CC0(DrawObjFull *o);
void func_006168B0(DrawObjFull *o);
void func_00617440(DrawObjFull *o);
void func_006180F0(DrawObjFull *o);
void func_00618750(DrawObjFull *o);
void func_00618F60(DrawObjFull *o);
void func_006197E0(DrawObjFull *o);
void func_0061DF90(DrawObjFull *o, s32 k);
void func_0061EF30(DrawObjFull *o, DrawObjFull *p);
void func_0061F210(Thing *t, f32 speed);
void func_0061FBC0(Thing *t, f32 speed);
void func_006208B0(void);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_006214C0(Obj250L *p, EffectPart *e, f32 f);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_006216E0(Obj250L *p, s16 kind);
void func_00621710(Obj250L *p);
void func_006217F0(Obj250L *p);
void func_006219B0(Obj250L *p);
void func_00622780(Obj250L *p);
void func_00622960(Obj250L *p, f32 f);
void func_00622BC0(Obj250L *p);
void func_00622DD0(Obj250L *p);
void func_00623D20(Thing *arg0);
void func_00624070(Thing *arg0);
void func_006244F0(Thing *arg0);
void func_006245A0(Thing *arg0);
void func_006246B0(Thing *arg0);
void func_00624780(Thing *arg0);
void func_00624950(Thing *arg0);
void func_00624A80(Thing *arg0);
void func_00624BB0(Thing *arg0);
void func_00624D30(Thing *arg0);
void func_00624EF0(Thing *arg0);
void func_006250B0(Thing *arg0);
void func_00625570(Thing *arg0);
void func_006256A0(Thing *arg0);
void func_00625790(Thing *arg0);
void func_00625DA0(Thing *arg0);
void func_00625F40(u8 *arg0);
void func_00625F90(Thing *arg0);
void func_006263D0(Thing *arg0);
void func_00626880(Thing *arg0);
void func_00626C80(u8 *arg0);
void func_00626CF0(Thing *arg0);
void func_00626D70(Thing *arg0);
void func_00626DF0(Thing *arg0);
void func_00626E70(Thing *arg0);
void func_006270E0(Thing *arg0);
void func_006272C0(Thing *arg0);
void func_006274E0(u8 *arg0);
void func_00627530(Thing *arg0);
void func_00627650(Thing *arg0);
void func_00627740(Thing *arg0);
void func_00627830(Thing *arg0);
void func_00627980(Thing *arg0);
void func_00627AB0(u8 *arg0);
void func_00628390(Thing *arg0);
void func_00628560(Thing *arg0);
void func_00628770(Thing *arg0);
void func_00628880(u8 *arg0);
void func_006289C0(u8 *arg0);
void func_00628B50(u8 *arg0);
void func_00628F40(u8 *arg0);
void func_00628FA0(u8 *arg0);
void func_006290E0(u8 *arg0, u8 arg1, u8 arg2);
void func_00629130(u8 *arg0);
void func_00629340(s32 a0);
void func_00629920(void *arg0);
void func_00629B30(Actor *a);
void func_00629C30(Actor *arg0);
void func_00629F70(Actor *arg0);
void func_0062A8A0(void *arg0);
void func_0062AE20(void *arg0);
void func_0062B090(Thing *arg0);
void func_0062B880(void *arg0);
void func_0062B9F0(void *arg0, f32 fparg0, f32 fparg1);
void func_0062BC30(Thing *arg0);
void func_0062BD10(Thing *arg0, s32 arg1);
void func_0062BDC0(Thing *arg0);
void func_0062E1E0(DrawObjFull *o, s32 a);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00636770(DrawObjFull *o, u8 n);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_006373F0(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_00639D30(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);

s32 F2_func_00613F90(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 frame[0x70];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    s16 temp_v0;
    s64 temp_s1;

    s64 var_v0;

    FIELD(&v.x, f32, 0) = FIELD(arg1, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg1, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg1, f32, 8);
    FIELD(arg0, s8, 0xC9F) = 0;
    if (F2_func_00613CA0((s32)arg0, &v.x, arg3 & 0xFFFF) == 0) {
        FIELD(arg0, s8, 0xC9F) = 1;
        FIELD(arg0, s16, 0x12) = 1;
    }
    if (FIELD(arg0, u8, 0x16C) != 0) {
        FIELD(arg0, s16, 0x12) = 1;
    }
    temp_v0 = FIELD(arg0, s16, 0x12) - 1;
    FIELD(arg0, s16, 0x12) = temp_v0;
    var_v0 = 0;
    if (temp_v0 <= 0) {
        temp_f2 = v.x - FIELD(arg0, f32, 0x38);
        temp_f0 = v.z - FIELD(arg0, f32, 0x40);
        temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        FIELD(arg0, s16, 0x12) = (s16)(s8)arg4;
        temp_s1 = (s16)(func_00605540(arg2, temp_f0_2, F2_D_002492C0));
        func_00346CD0((s16 *)(frame + 0x58), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v.x);
        FIELD(arg0, s16, 0xBF4) = FIELD(frame, Rot4, 0x58).v[1];
        var_v0 = F2_func_00611600(arg5, (s32)FIELD(arg0, s16, 0xBF4), temp_s1);
    }
    return var_v0;
}


s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0) {
    f32 temp_f0;

    f32 temp_f2;

    temp_f2 = FIELD(arg0, f32, 0) - FIELD(arg1, f32, 0);
    temp_f0 = FIELD(arg0, f32, 8) - FIELD(arg1, f32, 8);
    return (s8)(((!(func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= fparg0)) ? 0 : 1));
}


void F2_func_00615C90(u8 *arg0) {
    FIELD(arg0, s8, 0xCE6) = 0xFF;
    FIELD(arg0, s8, 0xCE5) = 0xFF;
    FIELD(arg0, s8, 0xCE4) = 0xFF;
    FIELD(arg0, s8, 0xCE7) = 0xFF;
}


void F2_func_00615CB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_a0;
    s32 var_a1;
    u8 *temp_a0;

    u8 temp_v1;

    if (arg1 != 0) {
        var_a1 = arg4 & 0xFF;
        if (FIELD(arg0, u8, 0x2B) != 1) {
            var_a0 = arg5 & 0xFF;
            if (var_a1 == 0xFF) {
                var_a1 = arg2 & 0xFF;
                var_a0 = arg3 & 0xFF;
            }
            if (!(var_a1 & 0xFF)) {
                temp_a0 = &F2_D_0049010C[var_a0 & 0xFF];
                temp_v1 = *temp_a0 + 1;
                *temp_a0 = temp_v1;
                if ((temp_v1 & 0xFF) >= 0x64) {
                    *temp_a0 = 0x64;
                }
            }
        }
    }
}


void F2_func_00615D30(Thing *arg0, s32 arg1) {
    arg0->unkC2B = 0;
    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
    if (arg1 == 0) {
        func_00576690(arg0, 0x32);
        return;
    }
    func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
    func_00576690(arg0, 0x1E);
}


void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0) {
    Vec3 v;

    f32 temp_f2;

    if (F2_func_00615C30((u8 *)arg1, (u8 *)(u8 *)arg0 + 0x38, f0) == 0) {
        temp_f2 = (f32)((s16)func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), arg1) & 0xFFFF);
        FIELD(&v.x, f32, 0) = FIELD(arg2, f32, 0);
        FIELD(&v.x, f32, 4) = (f32)FIELD(arg2, f32, 4);
        FIELD(&v.x, f32, 8) = (f32)FIELD(arg2, f32, 8);
        func_00191590(&v.x, (F2_D_0024928C * temp_f2) / 65536.0f);
        FIELD(arg0, f32, 0x38) += v.x;
        FIELD(arg0, f32, 0x40) += v.z;
    }
}


void F2_func_006174B0(DrawObjFull *arg0) {
    arg0->unk54F = 0;
    arg0->unk548 &= ~1;
    arg0->act[0] = 1;
    arg0->act[1] = 0;
    arg0->act[2] = 1;
    arg0->act[3] = 0;
    func_00635920(arg0);
    func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
    func_0055C4E0((Thing *) arg0);
    func_0064C620(arg0, 1);
}


void F2_func_00626BB0(u8 *arg0) {
    Vec3 v;
    s32 sp7C;
    s32 var_s3;
    u8 *temp_a1;

    u8 *temp_v0;

    var_s3 = 0;
    while (var_s3 < (s32)FIELD(arg0, u8, 0x31)) {
        if (FIELD(((u8 *)(u8 *)arg0 + var_s3), u8, 0xF4) != 0) {
            temp_a1 = FIELD(((u8 *)(u8 *)arg0 + 0x114 + (var_s3 * 4)), u8 *, 0x20);
            v.x = FIELD(temp_a1, f32, 0x24);
            v.y = FIELD(temp_a1, f32, 0x28);
            v.z = FIELD(temp_a1, f32, 0x2C);
            sp7C = 0x3F800000;
            temp_v0 = FIELD(arg0, u8 *, 0x1F0);
            if (temp_v0 != NULL) {
                v.x += FIELD(temp_v0, f32, 0x30);
                v.y += FIELD(FIELD(arg0, u8 *, 0x1F0), f32, 0x34);
                v.z += FIELD(FIELD(arg0, u8 *, 0x1F0), f32, 0x38);
            }
            func_001B1460(FIELD(arg0, u8 *, 0x18), temp_a1, &v.x);
        }
        var_s3 += 1;
    }
}


void F2_func_00629910(Obj250L *arg0) {
    s32 var_s0;
    u8 temp_a0;
    u8 *temp_a2;

    if (arg0->unk8[0] == 0) {
        arg0->unk8[0]++;
        arg0->unk1 = 0;
        arg0->unkC = 0x3C;
        arg0->unk1F8 = FIELD(arg0->unk1F4, s32, 0x18);
        arg0->unkB4[2] = 0.5f;
        arg0->unkB4[1] = 0.5f;
        arg0->unkB4[0] = 0.5f;
    }
    if (arg0->unkC > 0) {
        arg0->unkC--;
        return;
    }
    temp_a2 = arg0->target;
    if ((FIELD(arg0->from, u8, 8) != 1) || ((temp_a0 = FIELD(arg0->from, u8, 9), (temp_a0 != 0xB6)) && (temp_a0 != 0x40)) || (FIELD(arg0->from, u16, 0x212) != 0x125)) {
        arg0->unk1 = 0;
        arg0->unkE = -1;
    } else {
        arg0->unk1 = 1;
        arg0->ofs[0] = FIELD(temp_a2, f32, 0x200);
        arg0->ofs[1] = FIELD(temp_a2, f32, 0x204);
        arg0->ofs[2] = FIELD(temp_a2, f32, 0x208);
    }
    if (arg0->unkE < 0) {
        func_00621540(arg0);
        func_00620530(arg0);
        return;
    }
    var_s0 = 0;
    while (var_s0 < (s32)arg0->nparts) {
        arg0->unkF4[var_s0] = func_00621060(arg0, FIELD(((u8 *)arg0->partIds + (var_s0 * 4)), EffectPart *, 0x20), (s32)arg0->partIds[var_s0], 4);
        var_s0 += 1;
    }
    arg0->unkE -= 2;
    arg0->unk10 += 2;
}


void func_00623D20(Thing *arg0) {
    f32 temp_f1;
    s32 temp_v1;
    s32 var_v0;
    u8 temp_v1_2;

    u8 *temp_s1;

    FIELD(arg0, f32, 0xD40) = (f32)arg0->unk170;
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
    arg0->unkC94 &= ~0x100;
    arg0->unkC94 &= ~0x2100;
    temp_s1 = arg0->target;
    if (temp_s1 != NULL) {
        arg0->unkBD4 = func_00579AD0(arg0, (DrawObjFull *) temp_s1);
        arg0->unkBD8 = (s16)func_0062C0E0(arg0, (f32 *)((u8 *)temp_s1 + 0x38)) - arg0->rot[1];
    }
    func_0060EB00(arg0);
    if (arg0->unk13F != 0) {
        temp_v1 = func_006295B0(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                func_00629340((s32)arg0);
            }
            func_00576690(arg0, 2);
        }
    }
    if ((arg0->hp <= 0) || (FIELD((F2_D_00760669 + (arg0->set * 0x60)), u8, 0) != 0)) {
        var_v0 = arg0->unkC94 | 0x301;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    arg0->unkC29 = arg0->unkBA3;
    ((s16 (*)(Thing *)) D_006DE5C0[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        func_00629920(arg0);
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    func_0062AE20(arg0);
    func_0062B090(arg0);
    if (arg0->unkBA3 == 1) {
        arg0->unk54A |= 4;
    }
    func_006031B0(arg0);
    func_00577870(arg0, D_006DE6A8, &arg0->padCD0[8]);
    if (arg0->unkBA3 != 0) {
        arg0->unkBA5 = 1;
    }
    if ((arg0->act[0] == 1) && ((temp_v1_2 = arg0->act[1], (temp_v1_2 == 2)) || (temp_v1_2 == 6) || (temp_v1_2 == 7)) && (arg0->act[2] != 0)) {
        switch (arg0->unkBA3) {
        case 0:
            func_00629C30((Actor *) arg0);
            break;
        case 1:
            func_00629F70((Actor *) arg0);
            break;
        }
    }
    if (arg0->act[1] != 0xB) {
        if (arg0->unkBA3 != 2) {
            if (arg0->unkBA3 == 1) {
                temp_f1 = FIELD(arg0, f32, 0xD40) + (50.0f * arg0->scale[2]);
                if (arg0->pos[1] < temp_f1) {
                    arg0->pos[1] = temp_f1;
                }
            }
            func_00629B30((Actor *) arg0);
        }
    }
    func_00576690(arg0, (s32)arg0->unkC36);
    if ((arg0->visible != 0) && (arg0->def == 0)) {
        func_0018F980(D_00239E34, (f32 *)(FIELD(arg0->model, s32, 0x8C4) + 0x40));
        func_0018F980(D_00239E34, (f32 *)(FIELD(arg0->model, s32, 0x8C8) + 0x40));
    }
}


void func_00624070(Thing *arg0) {
    u8 frame[0x30];
    u8 temp_a0;

    u8 temp_v1;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->shadow = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    if (arg0->def == 0) {
        arg0->unk1A8 = (u8 *) D_006DE8AC;
        arg0->unk1D8 = FIELD(&D_006DE964, u8 *, 0);
        arg0->unkC70.v[0] = FIELD(D_006DE9A4, f32, 0);
        arg0->unkC70.v[1] = FIELD(D_006DE9A4, f32, 4);
        arg0->unkC70.v[2] = FIELD(D_006DE9A4, f32, 8);
        arg0->unkC70.v[3] = FIELD(D_006DE9A4, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    } else {
        arg0->unk1A8 = (u8 *) F2_D_00249CE4;
        arg0->unk1D8 = (u8 *) D_006DE968;
        arg0->unkC70.v[0] = FIELD(D_006DE9A8, f32, 0);
        arg0->unkC70.v[1] = FIELD(D_006DE9A8, f32, 4);
        arg0->unkC70.v[2] = FIELD(D_006DE9A8, f32, 8);
        arg0->unkC70.v[3] = FIELD(D_006DE9A8, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    }
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    if ((D_00306590.unk1A == 0x1E) && (D_00306590.unk1C == 7)) {
        arg0->unkC70.v[0] = FIELD(F2_D_0071F928, f32, 0);
        arg0->unkC70.v[1] = FIELD(F2_D_0071F928, f32, 4);
        arg0->unkC70.v[2] = FIELD(F2_D_0071F928, f32, 8);
        arg0->unkC70.v[3] = FIELD(F2_D_0071F928, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    }
    arg0->unkC94 |= 4;
    arg0->unkC94 |= 0x201;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 3;
    arg0->unk552 = 0x19;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
    FIELD(arg0, s32, 0xBD4) = 0x43340000;
    FIELD(arg0, s32, 0xBD8) = 0x442F0000;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->unk12 = (s16)(0xB4 / (s32)D_0023BF7C);
    arg0->unkC38 = 0;
    if (((u32)(D_00306590.unk1A - 0x1A) < 2) || (D_00306590.unk1A == 0x1E)) {
        arg0->unkC38 |= 2;
    }
    if (!(arg0->unkC38 & 2)) {
        arg0->unkC94 |= 0xC0;
    }
    if (arg0->unk4 != 0) {
        arg0->unkC38 |= 1;
    }
    arg0->unkBDA = 0x16C;
    arg0->unkBDC = 0x2D8;
    if (arg0->unkBA3 == 1) {
        if (func_0062ABA0(arg0, &arg0->pushA.unk2[6], arg0->pushB.unk2) != 0) {
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], (s8)arg0->unkBA3);
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pushB.unk2), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        } else {
            arg0->unkBA3 = 0;
        }
    } else {
        FIELD(arg0, s32, 0xD18) = 0;
        FIELD(arg0, s32, 0xD1C) = 0x3F800000;
        FIELD(arg0, s32, 0xD20) = 0;
    }
    FIELD(arg0, f32, 0xD40) = func_005E5B40(arg0->pos, (frame + 0x2F), 0xFF);
    if (arg0->unkC2B != 0) {
        arg0->act[0] = 5;
        arg0->act[1] = arg0->unkC2B - 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 0;
    } else {
        temp_a0 = arg0->set;
        temp_v1 = FIELD((D_0071A075 + (temp_a0 * 0x60)), u8, 0);
        if (temp_v1 & 2) {
            *D_0071A050[temp_a0] = 0;
            arg0->unkBA3 = 0;
            arg0->act[0] = 4;
            arg0->act[1] = 3;
            arg0->act[2] = 5;
            arg0->act[3] = 0;
            func_00629340((s32)arg0);
            goto block_29;
        }
        if (temp_v1 & 1) {
            *D_0071A050[temp_a0] = 0;
            arg0->unkBA3 = 0;
            arg0->act[0] = 4;
            arg0->act[1] = 2;
            arg0->act[2] = 5;
            arg0->act[3] = 0;
        } else {
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            if (arg0->hp <= 0) {
                arg0->hp = arg0->maxHp;
            }
            if (FIELD((F2_D_00760669 + (arg0->set * 0x60)), u8, 0) != 0) {
                arg0->visible = 0;
            }
            func_00629340((s32)arg0);
block_29:
            arg0->unkC36 = 7;
        }
    }
    func_0062BC30(arg0);
}


void func_006244F0(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x19);
    if (FIELD((F2_D_00760669 + (arg0->set * 0x60)), u8, 0) == 0) {
        if ((arg0->act[1] >= 4) && (arg0->act[1] < 9)) {
            func_00604000(arg0, 0xFA);
        }
    }
    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->color[2] = 0xFF;
        arg0->color[1] = 0xFF;
        arg0->color[0] = 0xFF;
        arg0->color[3] = 0xFF;
    }
    ((s16 (*)(Thing *)) D_006DE5E0[arg0->act[1]])(arg0);
}


void func_006245A0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, (s64)arg0->act[3]);
        func_0055C4E0(arg0);
        if (arg0->act[3] != 0) {
            arg0->unkE = 1;
        }
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                func_00628880((u8 *)arg0);
                return;
            }
        } else if (F2_func_00630940(arg0) != 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_006246B0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 7);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_00628880((u8 *)arg0);
            return;
        }
        if (F2_func_00630940(arg0) != 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00624780(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 8);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 2)) {
                func_0060E190(arg0, 0, arg0->unkB9D);
                return;
            }
            func_0060E190(arg0, 1, arg0->unkB9D);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_00628880((u8 *)arg0);
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
            return;
        }
        if (F2_func_00630940(arg0) != 0) {
            func_006289C0((u8 *)arg0);
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
            return;
        }
        if (D_0023BED8 > 0) {
            func_0060E190(arg0, 1, arg0->unkB9D);
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), 0xB6);
            func_0062A8A0(arg0);
            func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
            return;
        }
        if (arg0->pad143[0x29] != 0) {
            func_006290E0((u8 *)arg0, 1, 3);
            return;
        }
        func_0062A8A0(arg0);
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00624950(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->act[3] != 0) {
            arg0->unk9A = D_0023BF7C * 0xB6;
            func_0062BAA0(arg0, 0x11);
        } else {
            arg0->unk9A = D_0023BF7C * -0xB6;
            func_0062BAA0(arg0, 0x10);
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->rot[1] += arg0->unk9A;
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_00628880((u8 *)arg0);
        } else if (F2_func_00630940(arg0) != 0) {
            func_006289C0((u8 *)arg0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00624A80(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, (s64)arg0->act[3]);
        func_0055C4E0(arg0);
        if (arg0->act[3] != 0) {
            arg0->act[2] = 2;
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_006289C0((u8 *)arg0);
        } else {
            if ((arg0->unkBD8 >= 0x4001) || (arg0->unkBD8 < -0x4000)) {
                func_006289C0((u8 *)arg0);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00624BB0(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        func_0062BAA0(arg0, arg0->act[3] + 3);
        func_0055C4E0(arg0);
        if (arg0->act[3] != 0) {
            arg0->act[2] = 2;
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_006289C0((u8 *)arg0);
        } else {
            if ((arg0->unkBD8 >= 0x4001) || (arg0->unkBD8 < -0x4000)) {
                func_006289C0((u8 *)arg0);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    case 5:
        arg0->act[2] = temp_a1 + 1;
        func_0062BAA0(arg0, 3);
        break;
    case 6:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    case 0xA:
        arg0->act[2] = 0;
        break;
    }
}


void func_00624D30(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 8);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 6)) {
                func_0060E2D0(arg0, 0);
                return;
            }
            func_0060E2D0(arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_006289C0((u8 *)arg0);
        } else if (arg0->unkBD4 < FIELD(arg0, f32, 0xBD4)) {
            func_006289C0((u8 *)arg0);
        } else {
            if (D_0023BED8 > 0) {
                arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDA);
                func_0060E2D0(arg0, 1);
            } else {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDA);
            }
            func_0062A8A0(arg0);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00624EF0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 9);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 7)) {
                func_0060E2D0(arg0, 0);
                return;
            }
            func_0060E2D0(arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_006289C0((u8 *)arg0);
        } else if (arg0->unkBD4 < FIELD(arg0, f32, 0xBD4)) {
            func_006289C0((u8 *)arg0);
        } else {
            if (D_0023BED8 > 0) {
                arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDC);
                func_0060E2D0(arg0, 1);
            } else {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDC);
            }
            func_0062A8A0(arg0);
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_006250B0(Thing *arg0) {
    s16 temp_a0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unkBD8 < 0) {
            func_0062BAA0(arg0, 0x10);
        } else {
            func_0062BAA0(arg0, 0x11);
        }
        func_0055C4E0(arg0);
        arg0->unk9A = D_0023BF7C * 0xB6;
        break;
    case 1:
        arg0->unkE--;
        if ((arg0->unkE < 0) || ((temp_a0 = arg0->unkBD8, ((temp_a0 < 0x800) != 0)) && (temp_a0 >= -0x7FF))) {
            func_006290E0((u8 *)arg0, 1, arg0->act[3]);
        } else {
            arg0->rot[1] += func_006034E0(temp_a0, arg0->unk9A);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 0xA:
    case 0xB:
        func_0062BDC0(arg0);
        break;
    }
}


void func_00625570(Thing *arg0) {
    Vec3 v;
    u8 *temp_a1_2;
    u8 temp_a1;

    u8 temp_v1;

    arg0->unk32 = 0xFF;
    arg0->unk54A |= 0xC;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 1;
        func_00576690(arg0, 0x34);
        func_0062BAA0(arg0, 0x2F);
        arg0->unk12 = (s16)(0xB4 / (s32)D_0023BF7C);
        func_006050D0(arg0);
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071F728, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071F728, f32, 8);
        v.z *= arg0->scale[2];
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) arg0->pos));
        F2_func_005B3980(&v.x);
        temp_a1_2 = F2_D_00760670 + (arg0->set * 0x60);
        temp_v1 = *temp_a1_2;
        if ((s32)temp_v1 < 3) {
            *temp_a1_2 = temp_v1 + 1;
            func_00576690(arg0, 0x39);
        }
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006050D0(arg0);
            func_006290E0((u8 *)arg0, 1, 2);
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        func_0062BAA0(arg0, 6);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
        case 0xA:
            arg0->act[2] = 0;
        }
        break;
    }
}


void func_006256A0(Thing *arg0) {
    Vec3 v;

    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unk54A |= 0xC;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 0;
        func_00576690(arg0, 0x34);
        arg0->visible = 1;
        arg0->pos[1] = FIELD(arg0, f32, 0xD40) - 150.0f;
        if ((s32)FIELD((F2_D_00760670 + (arg0->set * 0x60)), u8, 0) < 3) {
            arg0->hp = arg0->maxHp;
            func_00576690(arg0, 8);
        }
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071F738, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071F738, f32, 8);
        v.z *= arg0->scale[2];
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) arg0->pos));
        v.y = FIELD(arg0, f32, 0xD40);
        F2_func_005B3980(&v.x);
        func_0062BAA0(arg0, 0x2E);
        arg0->unk12 = (s16)(0xB4 / (s32)D_0023BF7C);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_00628880((u8 *)arg0);
        }
        break;
    case 0xA:
        arg0->act[2] = 0;
        break;
    }
}


void func_00625790(Thing *arg0) {
    arg0->unkBA5 = 1;
    arg0->unk54A |= 5;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xA);
        break;
    case 1:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xB);
        break;
    case 2:
        arg0->act[2] = 5;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xA);
        break;
    case 4:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkC82 = 1;
            arg0->unkBE8[0] = arg0->act[0];
            arg0->unkBE8[1] = arg0->act[1];
            arg0->act[1] = arg0->act[3];
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            func_0062BD10(arg0, (s64)(s8)arg0->act[1]);
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], (s8)arg0->unkBA3);
            memset(&arg0->pad264[0x280], 0, 0xC);
            func_0062B880(arg0);
            arg0->unkC36 = 7;
        }
        break;
    case 5:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkC82 = 1;
            arg0->unkBE8[0] = arg0->act[0];
            arg0->unkBE8[1] = arg0->act[1];
            arg0->act[1] = arg0->act[3];
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            if (arg0->unkBA3 == 1) {
                arg0->unkBA3 = 0;
            } else {
                arg0->unkBA3 = 1;
            }
            func_0062BD10(arg0, (s64)(s8)arg0->act[1]);
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], (s8)arg0->unkBA3);
            memset(&arg0->pad264[0x280], 0, 0xC);
            arg0->unkC36 = 7;
        }
        break;
    case 0xA:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xD);
        break;
    case 0xB:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xF);
        break;
    case 0xC:
        arg0->act[2] = 5;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xD);
        break;
    case 0x14:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xC);
        break;
    case 0x15:
        arg0->act[2] = 4;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xE);
        break;
    case 0x16:
        arg0->act[2] = 5;
        arg0->unkC82 = 1;
        func_0062BAA0(arg0, 0xC);
        break;
    }
    arg0->mtx[0xC] = arg0->pos[0];
    arg0->mtx[0xD] = arg0->pos[1];
    arg0->mtx[0xE] = arg0->pos[2];
}


void func_00625DA0(Thing *arg0) {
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
            func_0062BAA0(arg0, 9);
            func_0055C4E0(arg0);
            return;
        }
        func_0062BAA0(arg0, 8);
        func_0055C4E0(arg0);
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


void func_00625F40(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) D_006DE630[FIELD(arg0, u8, 9)])(arg0);
}


void func_00625F90(Thing *arg0) {
    if (arg0->target != NULL) {
        switch (arg0->act[2]) {
        case 0:
            arg0->act[2]++;
            arg0->parts[0x21] &= 0xFE;
            func_0062BAA0(arg0, 0x12);
            func_005A9960(arg0, 0x17, 1);
            return;
        case 1:
            if ((s8)func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0)) > 0) {
                func_006289C0((u8 *)arg0);
            }
            break;
        }
    }
}


void F2_func_0062B8A0(Thing *arg0) {
    u8 frame[0x40];
    f32 *var_a0;
    f32 temp_f1;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v1;
    s32 temp_a0;
    s32 var_v1_2;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x28);
    FIELD(frame, s64, 0x38) = F2_D_00249CD8;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 4) {
        if (temp_a0 != 3) {
            if (temp_a0 != 2) {
                if (temp_a0 != 1) {
                    if (temp_a0 != 0) {
                        return;
                    }
                    arg0->act[2] = temp_a0 + 1;
                    func_0062BAA0(arg0, 0x13);
                    func_0055C4E0(arg0);
                    arg0->unkB1E = 0;
                    return;
                }
                temp_v0 = arg0->unkE - 1;
                arg0->unkE = temp_v0;
                if (((s16)(temp_v0)) < 0) {
                    arg0->act[2] += 1;
                    func_0062BAA0(arg0, 0x14);
                    if ((s32) D_0023BF7C >= 0) {
                        var_f0 = (f32) D_0023BF7C;
                    } else {
                        var_f0 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
                    }
                    FIELD(frame, f32, 0x30) = var_f0 * (FIELD(((arg0->act[3] * 4) + (s32)frame), f32, 0x38) / 32.0f);
                    func_00191590((f32 *)(frame + 0x28), (F2_D_0024928C * (f32) (u16) arg0->rot[1]) / 65536.0f);
                    FIELD(arg0, f32, 0xA8) = (f32) FIELD((frame + 0x28), f32, 0);
                    FIELD(arg0, f32, 0xAC) = (f32) FIELD((frame + 0x28), f32, 4);
                    FIELD(arg0, f32, 0xB0) = (f32) FIELD((frame + 0x28), f32, 8);
                    if (arg0->act[3] == 0) {
                        var_f0_2 = 1.5f;
                    } else {
                        var_f0_2 = 1.0f;
                    }
                    arg0->unkC40 = var_f0_2;
                    arg0->unkC = 0;
                    arg0->parts[0x21] &= 0xFE;
                    func_005A9960(arg0, 0x18, 1U);
                    return;
                }
                func_0055C030(arg0, 1.0f);
                return;
            }
            arg0->unkBA5 = 1;
            arg0->pos[0] += FIELD(arg0, f32, 0xA8);
            arg0->pos[2] += FIELD(arg0, f32, 0xB0);
            temp_f3 = arg0->layers[0].unk0;
            temp_f1 = arg0->pos[1] - arg0->unk170;
            if (temp_f3 < 16.0f) {
                if (!(temp_f1 <= D_00239E20)) {
                    temp_v0_2 = arg0->unkC;
                    if (temp_v0_2 == 0) {
                        arg0->parts[0x21] |= 1;
                        arg0->unkC = 1;
                    } else if (temp_v0_2 == 1) {
                        arg0->parts[0x21] &= 0xFE;
                        func_005A9960(arg0, 0x19, 1U);
                        var_v0 = 2;
                        goto block_31;
                    }
                } else {
                    goto block_25;
                }
            } else {
block_25:
                if (!(temp_f3 <= 16.0f) && (temp_f1 < D_00239E20)) {
                    temp_v1 = arg0->unkC;
                    if (temp_v1 == 2) {
                        var_v0 = 3;
                        arg0->parts[0x21] |= 1;
                        goto block_31;
                    }
                    if (temp_v1 == 3) {
                        arg0->parts[0x21] &= 0xFE;
                        func_005A9960(arg0, 0x18, 1U);
                        var_v0 = 4;
block_31:
                        arg0->unkC = var_v0;
                    }
                }
            }
            if (arg0->layers[0].unk0 < 16.0f) {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, 0x71C);
                if ((s32) D_0023BF7C >= 0) {
                    var_f0_3 = (f32) D_0023BF7C;
                } else {
                    var_f0_3 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                FIELD(frame, f32, 0x30) = var_f0_3 * (FIELD(((arg0->act[3] * 4) + (s32)frame), f32, 0x38) / 32.0f);
                func_00191590((f32 *)(frame + 0x28), (F2_D_0024928C * (f32) (u16) arg0->rot[1]) / 65536.0f);
                FIELD(arg0, f32, 0xA8) = (f32) FIELD((frame + 0x28), f32, 0);
                FIELD(arg0, f32, 0xAC) = (f32) FIELD((frame + 0x28), f32, 4);
                FIELD(arg0, f32, 0xB0) = (f32) FIELD((frame + 0x28), f32, 8);
            }
            if (arg0->unkB1E == 1) {
                if (func_00579C10(arg0) != 0) {
                    arg0->unkB1F = func_0062DA50((DrawObjFull *) arg0, (DrawObjFull *) arg0->target, 0);
                    arg0->unkC94 |= 0x2000;
                    func_006290E0((u8 *)arg0, 2U, 3U);
                    return;
                }
                goto block_41;
            }
block_41:
            if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
                arg0->act[2] += 1;
                var_v1_2 = arg0->parts[0x21] | 1;
                goto block_48;
            }
        } else {
            arg0->act[2] = temp_a0 + 1;
            arg0->pos[1] = arg0->unk170;
            func_0062BAA0(arg0, 0x15);
            arg0->parts[0x21] &= 0xFE;
            func_005A9960(arg0, 0x18, 1U);
        }
    } else {
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            func_006289C0((u8 *)arg0);
            return;
        }
        if (arg0->layers[0].unk0 == 4.0f) {
            var_v1_2 = arg0->parts[0x21] | 1;
block_48:
            arg0->parts[0x21] = var_v1_2;
        }
    }
}


void func_006263D0(Thing *arg0) {
    u8 frame[0x40];
    Vec3 v;
    f32 *var_v1;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_v0;

    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        func_0062BAA0(arg0, 0x13);
        func_0055C4E0(arg0);
        arg0->unkB1E = 0;
        arg0->unkC = 0;
        arg0->unkE += (s64)(s16)(s16)(((s64)(s32)FIELD(arg0, f32, 0x1EC) / (s64)D_0023BF7C));
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            var_v1 = &v.x;
            var_v0 = 0xC;
            if (var_v1 != NULL) {
                do {
                    FIELD(var_v1, s8, 0) = 0;
                    var_v0 -= 1;
                    var_v1 = (f32 *)((u8 *)var_v1 + 1);
                } while (var_v0 != 0);
            }
            arg0->act[2] += 1;
            func_0062BAA0(arg0, 0x14);
            arg0->unkC = (s16)(0x16 / (s32)D_0023BF7C);
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            v.z = 15.625f * var_f0;
            func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            FIELD(arg0, f32, 0xA8) = (f32)FIELD(&v.x, f32, 0);
            FIELD(arg0, f32, 0xAC) = (f32)FIELD(&v.x, f32, 4);
            FIELD(arg0, f32, 0xB0) = (f32)FIELD(&v.x, f32, 8);
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            arg0->unkD0 = var_f0_2;
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        arg0->unkBA5 = 1;
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pad0A8));
        arg0->unkC--;
        if (arg0->unkC > 0) {
            FIELD((frame + 0x20), s64, 0) = (s64)FIELD(D_006DE6F0, s64, 0);
            FIELD(frame, Vec3, 0x20).z = FIELD(D_006DE6F0, f32, 8);
            arg0->unkC82 = 1;
            FIELD(arg0, f32, 0xAC) -= arg0->unkD0;
            FIELD(arg0, f32, 0xD1C) += D_00239D7C;
            func_00191750((f32 *) &arg0->pushA.unk2[6]);
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], 1);
            func_003404F0((f32 *)(frame + 0x20), (const f32 *)(frame + 0x20), (const f32 *)((Vec3 *) arg0->pos));
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_0062C0E0(arg0, (f32 *)(frame + 0x20)) - arg0->rot[1]))), arg0->unkBDA);
        } else if (arg0->unkC == 0) {
            FIELD(arg0, f32, 0xAC) = 0.0f;
            arg0->unkBA3 = 0;
            arg0->unkC40 = (arg0->pos[1] - FIELD(arg0, f32, 0xD40)) / 174.0f;
        }
        temp_f2 = arg0->unk170;
        if ((arg0->unkC == 0) && (arg0->layers[0].unk0 < 16.0f) && !((arg0->pos[1] - temp_f2) <= D_00239E20)) {
            arg0->parts[0x21] &= 0xFE;
            func_005A9960(arg0, 0x19, 1);
            arg0->unkC = 1;
        } else if (!(arg0->layers[0].unk0 <= 16.0f) && ((arg0->pos[1] - temp_f2) < D_00239E20)) {
            arg0->parts[0x21] |= 1;
        }
        if (arg0->unkB1E == 1) {
            if (func_00579C10(arg0) != 0) {
                arg0->unkB1F = func_0062DA50((DrawObjFull *) arg0, (DrawObjFull *) arg0->target, 0);
                arg0->unkC94 |= 0x2000;
                func_006290E0((u8 *)arg0, 2, 3);
                return;
            }
            if ((s8)func_0055C030(arg0, 1.0f) > 0) {
                arg0->act[2] += 1;
                arg0->parts[0x21] |= 1;
                return;
            }
            return;
        }
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
        }
        break;
    case 3:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = FIELD(arg0, f32, 0xD40);
        func_0062BAA0(arg0, 0x15);
        break;
    case 4:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006289C0((u8 *)arg0);
        }
        break;
    }
}


void func_00626C80(u8 *arg0) {
    u8 *temp_v1;

    u8 temp_a1;

    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 0x32) = 0xFF;
    }
    temp_a1 = FIELD(arg0, u8, 0xBB0);
    temp_v1 = D_0071A075 + (temp_a1 * 0x60);
    *temp_v1 |= 0x10;
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(void *, u8)) D_006DE640[FIELD(arg0, u8, 9)])(arg0, temp_a1);
}


void func_00626CF0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, arg0->act[3] + 0x1C);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_00628F40((u8 *)arg0);
        }
        break;
    }
}


void func_00626D70(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 0x20);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_00628F40((u8 *)arg0);
        }
        break;
    }
}


void func_00626DF0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 0x21);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006290E0((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void func_00626E70(Thing *arg0) {
    f32 *temp_a0;
    f32 temp_f1_2;
    f32 var_f0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 0x22);
        arg0->unkC = (s16)(0x14 / (s32)D_0023BF7C);
        if ((s32)D_0023BF7C >= 0) {
            var_f0 = (f32)D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        func_003405D0(7.0f * var_f0, (f32 *) arg0->pad0A8, (f32 *) &arg0->pushA.unk2[6]);
        arg0->unkD0 = 1.0f;
        FIELD(arg0, f32, 0xAC) = 0.0f;
        break;
    case 1:
        temp_a0 = arg0->pos;
        FIELD(arg0, f32, 0xAC) -= arg0->unkD0;
        func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) arg0->pad0A8));
        arg0->unkC--;
        if (arg0->unkC > 0) {
            FIELD(arg0, f32, 0xD1C) -= D_00239D7C;
            func_00191750((f32 *) &arg0->pushA.unk2[6]);
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], 1);
        } else if (arg0->unkC == 0) {
            FIELD(arg0, s32, 0xB0) = 0;
            FIELD(arg0, s32, 0xA8) = 0;
            FIELD(arg0, f32, 0xD1C) = -2.0f;
            func_00191750((f32 *) &arg0->pushA.unk2[6]);
            func_00577E00((f32 *) &arg0->pushB.unk2[0xC], (f32 *) &arg0->pushA.unk2[6], 1);
        }
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->unkBA5 = 1;
            func_0062BAA0(arg0, 0x23);
            func_0055C4E0(arg0);
            arg0->unkC40 = arg0->pos[1] - FIELD(arg0, f32, 0xD40);
            if (arg0->unkC40 == 0.0f) {
                arg0->unkC40 = D_00239E14;
            }
            arg0->unkBA3 = 0;
            func_00577F80(arg0, (f32 *) &arg0->pushA.unk2[6]);
            func_0062B9F0(arg0, arg0->unkC40, FIELD(arg0, f32, 0xAC));
        }
        break;
    case 2:
        arg0->unkBA5 = 1;
        temp_f1_2 = FIELD(arg0, f32, 0xAC) - arg0->unkD0;
        FIELD(arg0, f32, 0xAC) = temp_f1_2;
        arg0->pos[1] += temp_f1_2;
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->pos[1] = FIELD(arg0, f32, 0xD40);
            func_006290E0((u8 *)arg0, 4, 0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void func_006270E0(Thing *arg0) {
    u8 frame[0x40];
    DrawObjFull *temp_s1;

    f32 temp_f0;

    temp_s1 = arg0->unk11C;
    if (temp_s1 != NULL) {
        arg0->unkBA5 = 1;
        switch (arg0->act[2]) {
        case 0:
            arg0->act[2]++;
            arg0->unkBA3 = 0;
            arg0->rot[1] = func_00579590(arg0, (s8)temp_s1->kind);
            func_00340410((f32 *)(frame + 0x30), arg0->pos, temp_s1->unk38);
            FIELD(frame, s32, 0x34) = 0;
            temp_f0 = func_00191690((const f32 *)(frame + 0x30));
            if (temp_f0 != 0.0f) {
                func_003405D0(10.0f / temp_f0, (f32 *)(frame + 0x30), (const f32 *)(frame + 0x30));
            } else {
                FIELD(frame, f32, 0x38) = 0.0f;
                FIELD(frame, f32, 0x30) = 0.0f;
            }
            FIELD(arg0, f32, 0xA8) = (f32)FIELD((frame + 0x30), f32, 0);
            FIELD(arg0, f32, 0xAC) = (f32)FIELD((frame + 0x30), f32, 4);
            FIELD(arg0, f32, 0xB0) = (f32)FIELD((frame + 0x30), f32, 8);
            arg0->unkC = 0xA;
            arg0->unkC40 = arg0->pos[1] - FIELD(arg0, f32, 0xD40);
            if (arg0->unkC40 <= 0.0f) {
                arg0->unkC40 = D_00239E14;
            }
            func_0062B9F0(arg0, arg0->unkC40, 0.0f);
            func_0062BAA0(arg0, 0x24);
            func_0055C4E0(arg0);
            return;
        case 1:
            FIELD(arg0, f32, 0xAC) -= arg0->unkD0;
            arg0->unkC--;
            if (arg0->unkC > 0) {
                func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pad0A8));
            } else {
                arg0->pos[1] += FIELD(arg0, f32, 0xAC);
            }
            arg0->unkE--;
            if (arg0->unkE < 0) {
                arg0->pos[1] = FIELD(arg0, f32, 0xD40);
                func_006290E0((u8 *)arg0, 4, 0);
            }
            func_0055C030(arg0, 1.0f);
            break;
        }
    }
}


void func_006272C0(Thing *arg0) {
    u8 frame[0x50];
    DrawObjFull *temp_s0;
    f32 *temp_a0_2;

    f32 temp_f0;

    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(D_006DE710, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(D_006DE710, f32, 8);
    temp_s0 = arg0->unk11C;
    if (temp_s0 != NULL) {
        arg0->unkBA5 = 1;
        arg0->unk54A |= 4;
        switch (arg0->act[2]) {
        case 0:
            arg0->act[2]++;
            arg0->rot[1] = func_00579590(arg0, (s8)temp_s0->kind);
            func_00191590((f32 *)(frame + 0x30), (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x30)));
            func_00340410((f32 *)(frame + 0x40), arg0->pos, temp_s0->unk38);
            arg0->unkC40 = arg0->pos[1] - FIELD(arg0, f32, 0xD40);
            if (arg0->unkC40 <= 0.0f) {
                arg0->unkC40 = D_00239E14;
            }
            func_0062B9F0(arg0, arg0->unkC40, 0.0f);
            FIELD(frame, s32, 0x44) = 0;
            temp_f0 = func_00191690((const f32 *)(frame + 0x40));
            if (temp_f0 != 0.0f) {
                func_003405D0((150.0f / (f32)arg0->unkE) / temp_f0, (f32 *)(frame + 0x40), (const f32 *)(frame + 0x40));
                FIELD(arg0, f32, 0xA8) = FIELD(frame, f32, 0x40);
                FIELD(arg0, f32, 0xB0) = FIELD(frame, f32, 0x48);
            } else {
                FIELD(arg0, f32, 0xB0) = 0.0f;
                FIELD(arg0, f32, 0xA8) = 0.0f;
            }
            func_0062BAA0(arg0, 0x24);
            func_0055C4E0(arg0);
            return;
        case 1:
            temp_a0_2 = arg0->pos;
            FIELD(arg0, f32, 0xAC) -= arg0->unkD0;
            func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) arg0->pad0A8));
            arg0->unkE--;
            if (arg0->unkE < 0) {
                arg0->pos[1] = FIELD(arg0, f32, 0xD40);
                func_006290E0((u8 *)arg0, 4, 0);
            }
            func_0055C030(arg0, 1.0f);
            break;
        }
    }
}


void func_006274E0(u8 *arg0) {
    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 0x32) = 0xFF;
    }
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xBBB) = 0;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) D_006DE660[FIELD(arg0, u8, 9)])(arg0);
}


void func_00627530(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((arg0->unk520 == 0x23) || (arg0->unk520 == 0x24)) {
            arg0->rot[1] += 0xE39;
        }
        func_0062BAA0(arg0, 0x25);
        func_0055C4E0(arg0);
        if (arg0->hp <= 0) {
            arg0->act[2] = 2;
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            if (arg0->hp > 0) {
                func_006290E0((u8 *)arg0, 4, 1);
            } else {
                func_006290E0((u8 *)arg0, 4, 2);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006290E0((u8 *)arg0, 4, 2);
        }
        break;
    }
}


void func_00627650(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 0x28);
        D_00386310[arg0->set] = 0xFF;
        arg0->unkC2E = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                func_00628FA0((u8 *)arg0);
                return;
            }
            func_006290E0((u8 *)arg0, 4, 0);
        } else {
        }
        break;
    }
}


void func_00627740(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        func_0062BAA0(arg0, 0x26);
        func_006050D0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                func_006290E0((u8 *)arg0, 4, 4);
                return;
            }
            arg0->act[2] += 1;
            func_0062BAA0(arg0, 0x27);
            func_0055C4E0(arg0);
        }
        break;
    case 2:
        if (D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) {
            if (D_00386310[arg0->set] == 0xFF) {
                func_006290E0((u8 *)arg0, 4, 1);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        func_0062BAA0(arg0, 0x27);
        func_0055C4E0(arg0);
        break;
    }
}


void func_00627830(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0062BAA0(arg0, 0x27);
        func_0055C4E0(arg0);
        func_006050D0(arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            func_006290E0((u8 *)arg0, 4, 1);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 1;
        func_0062BAA0(arg0, 0x27);
        func_0055C4E0(arg0);
        break;
    }
}


void func_00627980(Thing *arg0) {
    s32 temp_lo;

    s32 temp_lo_2;

    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        temp_lo = 0x3C / (s32)D_0023BF7C;
        arg0->unkC = (s16)temp_lo;
        arg0->unkE = (s16)temp_lo;
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            func_006290E0((u8 *)arg0, 5, 0);
            arg0->unkC2B = 1;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 1;
            func_00576690(arg0, 0x32);
        } else {
            temp_lo_2 = (s32)(arg0->unkE * 0xFF) / (s16)arg0->unkC;
            arg0->color[2] = (u8)temp_lo_2;
            arg0->color[1] = (u8)temp_lo_2;
            arg0->color[0] = (u8)temp_lo_2;
            arg0->color[3] = (u8)temp_lo_2;
        }
        break;
    }
    func_0055C030(arg0, 0.0f);
}


void func_00627AB0(u8 *arg0) {
    FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) | 5);
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x301);
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) D_006DE680[FIELD(arg0, u8, 9)])(arg0);
}


void func_00628390(Thing *arg0) {
    u8 *temp_v0;

    arg0->unkBA5 = 1;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        break;
    case 1:
        if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
            temp_v0 = func_00602EA0(D_00306590.unk1C, D_00306590.unk1E, (u16)arg0->unkBAC[9]);
            if (temp_v0 != NULL) {
                arg0->pos[0] = (f32)FIELD(temp_v0, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0, u16, 2);
                switch (FIELD(temp_v0, u8, 0)) {
                case 2:
                    arg0->unkC2B = 2;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 2;
                    func_00576690(arg0, 0x32);
                    func_006290E0((u8 *)arg0, 5, 1);
                    return;
                case 4:
                    arg0->unkC2B = 3;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
                    func_00576690(arg0, 0x32);
                    func_006290E0((u8 *)arg0, 5, 2);
                    return;
                }
            } else {
                arg0->act[2] = 0xFF;
            }
        } else {
        }
        break;
    }
}


void func_00628560(Thing *arg0) {
    Vec3 v;
    f32 *var_v1;
    f32 var_f0;
    s32 var_v0;

    u8 temp_a1;

    arg0->unkBA5 = 1;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->visible = 1;
        func_0062BAA0(arg0, 0x14);
        var_v1 = &v.x;
        var_v0 = 0xC;
        if (var_v1 != NULL) {
            do {
                FIELD(var_v1, s8, 0) = 0;
                var_v0 -= 1;
                var_v1 = (f32 *)((u8 *)var_v1 + 1);
            } while (var_v0 != 0);
        }
        if ((s32)D_0023BF7C >= 0) {
            var_f0 = (f32)D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        v.z = 21.875f * var_f0;
        func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
        FIELD(arg0, f32, 0xA8) = (f32)FIELD(&v.x, f32, 0);
        FIELD(arg0, f32, 0xAC) = (f32)FIELD(&v.x, f32, 4);
        FIELD(arg0, f32, 0xB0) = (f32)FIELD(&v.x, f32, 8);
        arg0->color[2] = 0xFF;
        arg0->color[1] = 0xFF;
        arg0->color[0] = 0xFF;
        arg0->color[3] = 0xFF;
        arg0->unkC40 = 1.0f;
        arg0->hp = arg0->maxHp;
        func_00576690(arg0, 8);
        arg0->unkC2E = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        func_006050D0(arg0);
        break;
    case 1:
        arg0->pos[0] += FIELD(arg0, f32, 0xA8);
        arg0->pos[2] += FIELD(arg0, f32, 0xB0);
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = FIELD(arg0, f32, 0xD40);
        func_0062BAA0(arg0, 0x15);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_006289C0((u8 *)arg0);
            arg0->unkC2B = 0;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x32);
        }
        break;
    }
}


void func_00628770(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        func_0062BAA0(arg0, 8);
        func_0055C4E0(arg0);
        arg0->color[2] = 0xFF;
        arg0->color[1] = 0xFF;
        arg0->color[0] = 0xFF;
        arg0->color[3] = 0xFF;
        arg0->unkE = (s16)(0xB4 / (s32)D_0023BF7C);
        arg0->hp = arg0->maxHp;
        func_00576690(arg0, 8);
        arg0->unkC2E = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        func_006050D0(arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            if (F2_func_00630940(arg0) != 0) {
                func_006289C0((u8 *)arg0);
            } else {
                func_00628880((u8 *)arg0);
            }
            arg0->unkC2B = 0;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x32);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void func_00628880(u8 *arg0) {
    u8 temp_v0;

    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = 1;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    if ((FIELD(arg0, u8, 8) == 1) && (temp_v0 = FIELD(arg0, u8, 9), ((s32)temp_v0 >= 0)) && ((s32)temp_v0 < 4)) {
        switch ((func_001ADEF0(1) & 0xFFFF & 0xF)) {
        default:
            FIELD(arg0, u8, 9) = 2;
            break;
        case 0:
            goto block_11;
        case 1:
            FIELD(arg0, u8, 9) = 1;
            break;
        case 2:
            FIELD(arg0, u8, 9) = 3;
            break;
        }
    } else {
block_11:
        FIELD(arg0, u8, 9) = 0;
    }
    if (FIELD(arg0, u8, 0xBFC) == 1) {
        if (FIELD(arg0, u8, 0xBFD) == 5) {
            FIELD(arg0, s8, 0xA) = 0xA;
        }
    }
    func_00629340((s32)arg0);
    FIELD(arg0, s8, 0xC54) = 7;
}


void func_006289C0(u8 *arg0) {
    s16 temp_v1;
    s8 var_v0;

    u8 temp_a1;

    if (FIELD(arg0, s32, 0x24) != 0) {
        if (FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) != 0) {
            func_00628880(arg0);
            return;
        }
        if (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + ((FIELD(arg0, u8, 0xC42) * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA) {
            func_00628880(arg0);
            return;
        }
        FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
        FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, u8, 0xB) = 0;
        if ((s8)func_00628DC0((Thing *) arg0) >= 0) {
            temp_a1 = FIELD(arg0, u8, 8);
            if (temp_a1 == 2) {
                if (FIELD(arg0, u8, 9) == 0) {
                    if (FIELD(arg0, u8, 0xBFC) == 1) {
                        if (FIELD(arg0, u8, 0xBFD) != 5) {
                            var_v0 = 5;
                            FIELD(arg0, u8, 8) = 1;
                            FIELD(arg0, u8, 9) = 5;
                            goto block_22;
                        }
                        goto block_13;
                    }
                    var_v0 = 5;
                    FIELD(arg0, u8, 8) = 1;
                    FIELD(arg0, u8, 9) = 5;
                    goto block_22;
                }
                goto block_13;
            }
block_13:
            if ((temp_a1 == 1) && (FIELD(arg0, u8, 9) == 5)) {
                temp_v1 = FIELD(arg0, s16, 0xBF4);
                if ((temp_v1 < -0x800) || (temp_v1 >= 0x801)) {
                    FIELD(arg0, u8, 8) = 1;
                    FIELD(arg0, u8, 0xB) = (u8)FIELD(arg0, u8, 9);
                    FIELD(arg0, u8, 9) = 8;
                    FIELD(arg0, s8, 0xA) = 0;
                }
            } else if ((FIELD(arg0, u8, 0xBFC) == 1) && (FIELD(arg0, u8, 0xBFD) == 5) && (temp_a1 == 1)) {
                var_v0 = 0xA;
                if (FIELD(arg0, u8, 9) != 5) {
block_22:
                    FIELD(arg0, s8, 0xA) = var_v0;
                }
            }
            func_00629340((s32)arg0);
            FIELD(arg0, s8, 0xC54) = 7;
        }
    }
}


void func_00628B50(u8 *arg0) {
    u8 frame[0x40];
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s16 temp_v1_2;
    s64 temp_a0;
    s8 var_v1;
    s8 var_v1_2;
    u8 temp_v1;

    u8 *temp_s0;

    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(D_006DE720, s64, 0);
    FIELD(frame, Vec3, 0x30).z = FIELD(D_006DE720, f32, 8);
    temp_s0 = FIELD(arg0, u8 *, 0x24);
    if (temp_s0 != NULL) {
        if (FIELD(temp_s0, s32, 0xBB8) & 0x8DC8) {
            FIELD(arg0, s8, 8) = 1;
            if (FIELD(arg0, f32, 0xBEC) <= FIELD(arg0, f32, 0xBD4)) {
                var_v1 = 5;
            } else {
                var_v1 = 4;
            }
            FIELD(arg0, s8, 9) = var_v1;
            return;
        }
        FIELD(arg0, f32, 0xBD4) = (f32)(180.0f + func_001916E0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(FIELD(FIELD(arg0, u8 *, 0x34), s32, 0x884) + 0x30)));
        temp_v1 = FIELD(arg0, u8, 0xBBB);
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {
                FIELD(arg0, s8, 8) = 1;
                var_v1_2 = 4;
                goto block_31;
            }
            temp_f1 = FIELD(arg0, f32, 0xBEC);
            if (temp_f1 <= FIELD(arg0, f32, 0xBD4)) {
                FIELD(arg0, s8, 8) = 2;
                FIELD(arg0, s8, 9) = 0;
                return;
            }
            if (temp_f1 <= 700.0f) {
                temp_v1_2 = FIELD(arg0, s16, 0xBF4);
                if (temp_v1_2 >= -0x2AAA) {
                    if ((temp_v1_2 < 0x2AAB) && (func_00191A70(FIELD(temp_s0, f32, 0x3C) - FIELD(arg0, f32, 0x3C)) < 20.0f)) {
                        var_v1_2 = 1;
                        FIELD(arg0, s8, 8) = 2;
                    } else {
                        goto block_17;
                    }
                } else {
block_17:
                    var_v1_2 = 6;
                    FIELD(arg0, s8, 8) = 1;
                }
            } else {
                FIELD(arg0, s8, 8) = 1;
                var_v1_2 = 7;
            }
            goto block_31;
        }
        func_003404F0((f32 *)(frame + 0x30), (const f32 *)(frame + 0x30), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        temp_a0 = (s16)(((s16)func_0062C0E0(arg0, (f32 *)(frame + 0x30)) - FIELD(arg0, s16, 0x92)));
        temp_f3 = FIELD(arg0, f32, 0x3C) - FIELD(arg0, f32, 0xD40);
        if ((temp_a0 >= -0x2000) && (temp_a0 < 0x2001)) {
            temp_f2 = FIELD(arg0, f32, 0xBEC);
            if (!(temp_f2 < 200.0f)) {
                if ((temp_f2 <= 500.0f) && !(temp_f3 <= 200.0f) && (var_v1_2 = 2, (temp_f3 < 500.0f))) {
                    FIELD(arg0, s8, 8) = 2;
                } else {
                    goto block_26;
                }
            } else {
                goto block_27;
            }
        } else {
block_26:
block_27:
            FIELD(arg0, s8, 8) = 1;
            var_v1_2 = 4;
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                var_v1_2 = 6;
            }
        }
block_31:
        FIELD(arg0, s8, 9) = var_v1_2;
    }
}


s32 func_00628DC0(Thing *arg0) {
    s64 temp_s0;

    u8 *temp_s2;

    temp_s2 = arg0->target;
    if (temp_s2 == NULL) {
        return 0;
    }
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    temp_s0 = (s8)(func_00575E40(arg0, 0x2AA8, 0x19, FIELD(arg0, f32, 0xBD8)));
    switch (temp_s0) {
    default:
        arg0->act[0] = 1;
        arg0->act[1] = 4;
        break;
    case 1:
        arg0->act[0] = 1;
        if ((func_001ADEF0(1) & 0xFFFF & 0xF) < 0xA) {
            arg0->act[1] = 6;
        } else {
            arg0->act[1] = 7;
        }
        break;
    case 3:
        if (((func_001ADEF0(1) & 0xFFFF & 0xF) < 0xA) && !(FIELD(temp_s2, s32, 0xBB8) & 0x8DC8) && (arg0->unkBE8[0] != 2)) {
            func_00628B50((u8 *)arg0);
        } else if (arg0->unkBD4 <= FIELD(arg0, f32, 0xBD4)) {
            arg0->act[0] = 1;
            arg0->act[1] = 5;
        } else {
            arg0->act[0] = 1;
            arg0->act[1] = 4;
        }
        break;
    case 4:
        func_00628B50((u8 *)arg0);
        break;
    }
    return temp_s0;
}


void func_00628F40(u8 *arg0) {
    if (FIELD(arg0, s16, 0x540) > 0) {
        if (FIELD(arg0, u8, 9) == 1) {
            func_006290E0(arg0, 1, 0);
            return;
        }
        func_00628FA0(arg0);
        return;
    }
    func_006290E0(arg0, 4, 2);
}


void func_00628FA0(u8 *arg0) {
    f32 temp_f1;

    s32 var_s1;

    if (FIELD(arg0, u8, 0xC56) & 1) {
        if (FIELD(arg0, u8, 0xBBB) == 0) {
            temp_f1 = (f32)FIELD(arg0, s16, 0x540) / (f32)FIELD(arg0, s16, 0x542);
            if (!(temp_f1 < D_00239D80)) {
                var_s1 = 4;
            } else if (!(temp_f1 < F2_D_002492C8)) {
                var_s1 = 8;
            } else {
                var_s1 = 0x50;
                if (!(temp_f1 < D_00239D7C)) {
                    var_s1 = 0x14;
                }
            }
            if (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < (var_s1 & 0xFFFF)) {
                if (D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) {
                    func_006290E0(arg0, 1, 9);
                    switch (FIELD(arg0, s16, 0x520)) {
                    case 0x1F:
                    case 0x1E:
                        FIELD(arg0, s8, 0xA) = 2;
                        break;
                    }
                } else {
                    func_006290E0(arg0, 1, 4);
                }
            } else {
                goto block_18;
            }
        } else {
            goto block_19;
        }
    } else {
block_18:
block_19:
        func_006289C0(arg0);
    }
}


void func_006290E0(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    func_00629340((s32)arg0);
    FIELD(arg0, s8, 0xC54) = 7;
}


void func_00629130(u8 *arg0) {
    s16 temp_a0;
    s16 temp_v1;
    s32 var_v1;

    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 8);
    switch (temp_a1) {
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 0:
            var_v1 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
            FIELD(arg0, s8, 0xB) = (s8)var_v1;
            break;
        case 3:
            var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
            FIELD(arg0, s8, 0xB) = (s8)var_v1;
            break;
        case 4:
            var_v1 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
            FIELD(arg0, s8, 0xB) = (s8)var_v1;
            break;
        case 5:
            temp_a0 = FIELD(arg0, s16, 0x520);
            if (((u32)(temp_a0 - 3) < 2) || (temp_a0 == 5)) {
                var_v1 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
                FIELD(arg0, s8, 0xB) = (s8)var_v1;
                return;
            }
            break;
        }
        break;
    case 2:
        if (FIELD(arg0, u8, 9) == 1) {
            if (!(FIELD(arg0, f32, 0xBEC) <= 300.0f)) {
                FIELD(arg0, s8, 0xB) = 1;
                return;
            }
            FIELD(arg0, s8, 0xB) = 0;
        }
        break;
    case 3:
        if (FIELD(arg0, u8, 9) == 0) {
            temp_v1 = FIELD(arg0, s16, 0x520);
            if ((temp_v1 >= 3) && (temp_v1 < 6)) {
                var_v1 = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            } else {
                var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
            }
            FIELD(arg0, s8, 0xB) = (s8)var_v1;
            return;
        }
        if ((temp_a1 == 4) && (FIELD(arg0, u8, 9) == 3)) {
            var_v1 = func_001ADEF0(1) & 0xFFFF & 7;
            FIELD(arg0, s8, 0xB) = (s8)var_v1;
        }
        break;
    }
}


s32 func_00619880(DrawObjFull *o) {
    if ((o->unkCE2 & 0x80) && (o->ctrl.cur & 0xF3F)) {
        o->unkCE2 |= 0x20;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        func_0064C620(o, 1);
        func_00639D30(o);
        return 1;
    }
    return 0;
}


s32 func_0061AEC0(DrawObjFull *o) {
    if (o->act[3] != 1) {
        return 0;
    }
    if (((o->unkC40[2] - o->unk4E4[2]) <= 0.0f) && (o->ctrl.cur & 0xF3F)) {
        o->unkCE2 |= 0x20;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        func_0064C620(o, 1);
        func_00639D30(o);
        return 1;
    }
    return 0;
}


s32 func_0061B1D0(DrawObjFull *o) {
    u8 var_v0;

    var_v0 = 2;
    if (o->unkB34 != 2) {
        var_v0 = 1;
        if (o->unkB34 == 1) {
            goto block_4;
        }
    } else {
block_4:
        o->act[3] = var_v0;
    }
    o->unkB34 = 0;
    if (o->unkB35 != o->unkDA7) {
        o->act[3] = 0;
    }
    if ((o->act[2] != 2) && (o->act[2] != 1)) {
        return 0;
    }
    if (o->act[3] == 1) {
        o->act[2] = 3;
        func_0064C620(o, 1);
        return 1;
    }
    if (o->unkC != 0) {
        o->unkC--;
    }
    if ((o->unkC == 0) || (o->act[3] == 2)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return 1;
    }
    return 0;
}


s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n) {
    u8 frame[0xD0];


    if ((n != 0) && (e != NULL)) {
        FIELD(frame, f32, 0xB8) = 0.0f;
        FIELD(frame, f32, 0xB4) = 0.0f;
        FIELD(frame, f32, 0xB0) = 0.0f;
        FIELD(frame, s32, 0xC4) = 0x3F800000;
        FIELD(frame, s32, 0xC0) = 0x3F800000;
        FIELD((frame + 0xBC), f32, 0) = 1.0f;
        FIELD(frame, s16, 0xCC) = 0;
        FIELD(frame, s16, 0xCA) = 0;
        FIELD((frame + 0xC8), s16, 0) = 0;
        func_00560080(p, (f32 *)(frame + 0xB0), (u16)p->unk206, n - 1);
        func_00560430(p, e);
        if (p->mtx != NULL) {
            func_00191410((f32 *)(frame + 0xB0), p->mtx->m[0]);
        }
        if (e->unk4 & 0x80000) {
            func_00190E00((f32 *)(frame + 0x70), D_003062E0.m[0]);
            func_00191410((f32 *)(frame + 0xB0), (const f32 *)(frame + 0x70));
        }
        e->pos[0] = p->ofs[0] + FIELD(frame, f32, 0xB0);
        e->pos[1] = p->ofs[1] + FIELD(frame, f32, 0xB4);
        e->pos[2] = p->ofs[2] + FIELD(frame, f32, 0xB8);
        e->rot[0] = FIELD((frame + 0xC8), s16, 0);
        e->rot[1] = FIELD((frame + 0xC8), s16, 2);
        e->rot[2] = FIELD((frame + 0xC8), s16, 4);
        e->rot[3] = FIELD((frame + 0xC8), s16, 6);
        e->scale[0] = FIELD((frame + 0xBC), f32, 0);
        e->scale[1] = FIELD((frame + 0xBC), f32, 4);
        e->scale[2] = FIELD((frame + 0xBC), f32, 8);
        e->colour[0] = p->colour[0];
        e->colour[1] = p->colour[1];
        e->colour[2] = p->colour[2];
        FIELD(e, s32, 0x20) = 0;
        FIELD(e, s32, 0x1C) = 0;
        return 1;
    }
    return 0;
}


s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags) {
    u8 frame[0xC0];
    u32 var_v0;
    u8 *temp_a0;

    u8 *temp_v1;

    if (n != 0) {
        if (e != NULL) {
            FIELD(frame, f32, 0xA8) = 0.0f;
            FIELD(frame, f32, 0xA4) = 0.0f;
            FIELD(frame, f32, 0xA0) = 0.0f;
            FIELD(frame, f32, 0xB4) = 1.0f;
            FIELD(frame, f32, 0xB0) = 1.0f;
            FIELD((frame + 0xAC), f32, 0) = 1.0f;
            FIELD(frame, s16, 0xBC) = 0;
            FIELD(frame, s16, 0xBA) = 0;
            FIELD((frame + 0xB8), s16, 0) = 0;
            func_00560080(p, (f32 *)(frame + 0xA0), (u16)p->unk206, n - 1);
            if (flags & 8) {
                var_v0 = 0;
                temp_v1 = FIELD(p->unk1F4, u8 *, 0x18);
                while (var_v0 < (u32)FIELD(((FIELD(((e->unk1 * 2) + (((u16)e->unk2 << 5) + (u8 *)temp_v1)), s16, 0x1024) * 0x98) + FIELD(temp_v1, s32, 0x808)), u32, 4)) {
                    temp_a0 = (u8 *)e + (var_v0 * 4);
                    var_v0 += 1;
                    FIELD(temp_a0, s32, 0x50) = 0x3F800000;
                }
            } else if (flags & 0x100) {
                func_00560550(p, e, p->unkA8);
            } else {
                func_00560430(p, e);
            }
            if (flags & 1) {
                FIELD(frame, f32, 0xA0) += p->unkD8[0];
                FIELD(frame, f32, 0xA4) += p->unkD8[1];
                FIELD(frame, f32, 0xA8) += p->unkD8[2];
            }
            if (flags & 4) {
                FIELD(frame, f32, 0xA0) *= p->unkB4[0];
                FIELD(frame, f32, 0xA4) *= p->unkB4[1];
                FIELD(frame, f32, 0xA8) *= p->unkB4[2];
                FIELD((frame + 0xAC), f32, 0) = (f32)(FIELD((frame + 0xAC), f32, 0) * p->unkB4[0]);
                FIELD(frame, f32, 0xB0) *= p->unkB4[1];
                FIELD(frame, f32, 0xB4) *= p->unkB4[2];
            }
            e->scale[0] = FIELD((frame + 0xAC), f32, 0);
            e->scale[1] = FIELD((frame + 0xAC), f32, 4);
            e->scale[2] = FIELD((frame + 0xAC), f32, 8);
            if (p->mtx != NULL) {
                func_00191410((f32 *)(frame + 0xA0), p->mtx->m[0]);
            }
            e->pos[0] = p->ofs[0] + FIELD(frame, f32, 0xA0);
            e->pos[1] = p->ofs[1] + FIELD(frame, f32, 0xA4);
            e->pos[2] = p->ofs[2] + FIELD(frame, f32, 0xA8);
            if (flags & 2) {
                FIELD((frame + 0xB8), s16, 0) = (s16)(FIELD((frame + 0xB8), s16, 0) + p->rot[0]);
                FIELD(frame, s16, 0xBA) += p->rot[1];
                FIELD(frame, s16, 0xBC) += p->rot[2];
            }
            e->rot[0] = FIELD((frame + 0xB8), s16, 0);
            e->rot[1] = FIELD((frame + 0xB8), s16, 2);
            e->rot[2] = FIELD((frame + 0xB8), s16, 4);
            e->rot[3] = FIELD((frame + 0xB8), s16, 6);
            if (!(e->unk4 & 0x40)) {
                e->colour[2] = 1.0f;
                e->colour[1] = 1.0f;
                e->colour[0] = 1.0f;
            }
            FIELD(e, s32, 0x20) = 0;
            FIELD(e, s32, 0x1C) = 0;
            if (flags & 0x20) {
                func_006214C0(p, e, p->unkEC);
            }
            return 1;
        }

        return 0;
    }
    return 0;
}


void func_006217F0(Obj250L *p) {
    s16 *temp_s1;

    s32 var_s0;

    if (p->unk8[0] == 0) {
        if (p->unk8[1] == 0) {
            p->unk8[1] = 1;
            p->unk1 = 0;
            p->unk1F8 = FIELD(p->unk1F4, s32, 0x18);
        }
        p->unkC--;
        if (p->unkC < 0) {
            p->unk1 = 1;
            p->unk8[0] = 1;
            goto block_5;
        }
    } else {
block_5:
        if (p->unk8[2] != 1) {
            p->unkE -= 2;
            temp_s1 = p->partIds;
            if (p->unkE < 0) {
                if (p->unk1FF == 2) {
                    p->unk8[2] = 1;
                } else if (p->unk1FF == 1) {
                    func_00621540(p);
                    func_00620530(p);
                } else {
                    p->unk8[0] = 0;
                    p->unk8[1] = 0;
                    p->unkE = p->unk240;
                    p->unk10 = 0;
                }
                return;
            }
            var_s0 = 0;
            while (var_s0 < (s32)p->nparts) {
                p->unkF4[var_s0] = func_00620ED0(p, FIELD(((u8 *)temp_s1 + (var_s0 * 4)), EffectPart *, 0x20), (s32)temp_s1[var_s0]);
                var_s0 += 1;
            }
            p->unk10 += 2;
        }
    }
}


void func_006219B0(Obj250L *p) {
    EffectPart *temp_s1;
    s16 *temp_s2;
    s16 temp_v1;

    s32 var_s0;

    if (p->unk8[0] == 0) {
        p->unk8[0] = 1;
        p->unk1 = 1;
        p->unk1F8 = FIELD(p->unk1F4, s32, 0x18);
        FIELD(p, s16, 0x9C) = (s16)((func_001ADEF0(1) & 0xFFFF & 0xF) << 0xC);
        p->unkC = (u16)p->id == 0x32;
    }
    temp_v1 = p->unkE - 2;
    p->unkE = temp_v1;
    temp_s2 = p->partIds;
    if (temp_v1 < 0) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    var_s0 = 0;
    while (var_s0 < (s32)p->nparts) {
        temp_s1 = FIELD(((u8 *)temp_s2 + (var_s0 * 4)), EffectPart *, 0x20);
        p->unkF4[var_s0] = func_00620ED0(p, temp_s1, (s32)temp_s2[var_s0]);
        if ((p->unkF4[var_s0] & 0xFF) && (p->unkC == var_s0)) {
            temp_s1->rot[2] = FIELD(p, s16, 0x9C);
        }
        var_s0 += 1;
    }
    p->unk10 += 2;
}


void func_00622780(Obj250L *p) {
    f32 temp_f1;
    s16 *temp_s1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 temp_a2;

    temp_a2 = p->unk8[0];
    if (temp_a2 != 3) {
        if (temp_a2 != 2) {
            if (temp_a2 != 1) {
                if (temp_a2 != 0) {
                    return;
                }
                temp_v1 = p->unkC - 1;
                p->unkC = temp_v1;
                if (((s16)(temp_v1)) < 0) {
                    p->unk8[0] += 1;
                    p->unk1 = 1;
                    p->unk1F8 = FIELD(p->unk1F4, s32, 0x18);
                    p->pos.x = p->ofs[0];
                    p->pos.y = p->ofs[1];
                    p->pos.z = p->ofs[2];
                    if (p->unk23E & 0x80) {
                        p->rot[1] = func_001ADEF0(1);
                        p->unk23E |= 2;
                    }
                    goto block_8;
                }
            } else {
block_8:
                temp_s1 = p->partIds;
                if (p->unkE < 0) {
                    p->unk8[0] = 2;
                    return;
                }
                var_s0 = 0;
                while (var_s0 < (s32) p->nparts) {
                    p->unkF4[var_s0] = func_00621060(p, FIELD(((u8 *)temp_s1 + (var_s0 * 4)), EffectPart *, 0x20), (s32) temp_s1[var_s0], (s32) p->unk23E);
                    var_s0 += 1;
                }
                p->unkE -= 2;
                p->unk10 += 2;
            }
        } else {
            temp_v1_2 = p->unk12 - 1;
            p->unk12 = temp_v1_2;
            if (((s16)(temp_v1_2)) < 0) {
                p->unk8[0] = 3;
            }
        }
    } else {
        temp_f1 = p->colour[3] - p->unkF0;
        p->colour[3] = temp_f1;
        if (temp_f1 < 0.0f) {
            func_00621540(p);
            func_00620530(p);
            return;
        }
        func_00622960(p, -p->unkF0);
    }
}


void func_00622BC0(Obj250L *p) {
    u8 frame[0x60];
    f32 temp_f1;
    u16 temp_v0;
    u16 temp_v0_2;

    u16 temp_v0_3;

    if (p->unk8[0] == 0) {
        p->unkC--;
        if (p->unkC < 0) {
            p->unk1 = 1;
            p->unk8[0] = 1;
            func_00340310(0, func_001ADEF0(1) & 0xFFFF, 0, (f32 *)(frame + 0x20));
            func_00191410(p->vel, (const f32 *)(frame + 0x20));
            func_00191410(p->acc, (const f32 *)(frame + 0x20));
            temp_v0 = func_001ADEF0(1);
            FIELD(p, u16, 0x9A) = temp_v0;
            p->rot[0] = (s16)temp_v0;
            temp_v0_2 = func_001ADEF0(1);
            FIELD(p, u16, 0x9C) = temp_v0_2;
            p->rot[1] = (s16)temp_v0_2;
            temp_v0_3 = func_001ADEF0(1);
            FIELD(p, u16, 0x98) = temp_v0_3;
            p->rot[2] = (s16)temp_v0_3;
            func_00621710(p);
            return;
        }
        p->unk1 = 0;
        return;
    }
    p->rot[0] += (s16)FIELD(p, u16, 0x98);
    p->rot[1] += (s16)FIELD(p, u16, 0x9A);
    p->rot[2] += (s16)FIELD(p, u16, 0x9C);
    p->pos.x += p->vel[0];
    p->pos.y += p->vel[1];
    p->pos.z += p->vel[2];
    p->vel[0] += p->acc[0];
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    func_00621710(p);
    p->unk12--;
    if ((p->unk12 < 0) && ((temp_f1 = p->colour[3] - p->unkF0, p->colour[3] = temp_f1, (temp_f1 < 0.0f)) || (p->unk12 < -0x3E8))) {
        func_00620530(p);
    }
}


void func_00622DD0(Obj250L *p) {
    Vec3 v;
    Obj250L *temp_v0;

    u8 *temp_s0;

    temp_s0 = p->target;
    if (temp_s0 != NULL) {
        if (FIELD(temp_s0, s32, 0xBB8) & 2) {
            if ((func_0062E880((DrawObjFull *) temp_s0) & 0xFF) && (FIELD(temp_s0, u16, 0x1E2) == D_00306590.unk1C) && ((FIELD(temp_s0, u8, 0x188) != 1) || !(FIELD(temp_s0, f32, 0x3C) <= FIELD(temp_s0, f32, 0x184)))) {
                p->unkC--;
                if (p->unkC < 0) {
                    v.x = FIELD(temp_s0, f32, 0x38);
                    v.z = FIELD(temp_s0, f32, 0x40);
                    v.y = 5.0f + FIELD(temp_s0, f32, 0x170);
                    temp_v0 = (Obj250L *)func_00620DB0(NULL, &v.x, -1, 7, -1, 0x1A193, func_00622780);
                    if (temp_v0 != NULL) {
                        temp_v0->unk12 = 0x5A;
                        temp_v0->unkF0 = D_00239CCC;
                    }
                    p->unkC = (func_001ADEF0(1) & 0xFFFF & 7) + 0x1E;
                    func_001B7250((DrawObjFull *) temp_s0, 0x16);
                }
            }
        } else {
            goto block_11;
        }
    } else {
block_11:
        func_00621540(p);
        func_00620530(p);
    }
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "job.h"
#include "jobs.h"
#include "leech.h"
#include "message.h"
#include "npc.h"
#include "script.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"

ItemInfo *func_00583E30(u8 i);
ItemSlot *func_005626B0(u16 who, s16 id, s16 count);
ItemSlot *func_00584500(s16 id, u16 *who);
extern DrawObjFull *D_0023BF24;
extern Thing D_003FFCA0[50];
extern Vec3 D_00710A80[0x20];
extern Vec4f **D_006F4C84[];
extern f32 D_00239D80;
extern f32 D_00239DFC;
extern f32 D_00239E70;
extern f32 D_00239E78;
extern f32 D_00239E7C;
extern f32 D_006F4DC4[];
extern f32 D_00710A84[];
extern f32 D_00710A88[];
extern s16 D_0023BF30;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006E5330[];
extern s16 D_006E5380[][4];
extern s16 F2_D_00720774[];
extern s32 D_0023BF38;
extern s32 D_00306508;
extern s32 D_0048BE88;
extern s32 D_0048BE98;
extern s32 D_0048BEA0;
extern s32 D_0048BEB0;
extern s32 D_0048BED0;
extern s32 D_0048BEE0;
extern s32 D_0048BEE8[];
extern s32 D_006D67AC[];
extern s32 D_006DFD4C;
extern s32 D_006DFD50;
extern s32 D_006E0454;
extern s32 D_006E0458;
extern s32 D_006E045C;
extern s32 D_006E0460;
extern s32 D_006E0464;
extern s32 D_006E49E0[];
extern s32 D_006E4AB0[];
extern s32 D_006E4CF0[];
extern s32 D_006E5440[];
extern s32 F2_D_00249D60[];
extern s32 F2_D_00249D68[];
extern s32 F2_D_00249D70[];
extern s32 F2_D_00249D78[];
extern s32 F2_D_00249D80[];
extern s32 F2_D_00249D88[];
extern s32 F2_D_00249D90[];
extern s32 F2_D_00249D98[];
extern s32 F2_D_00249DA0[];
extern s32 F2_D_00249DA8[];
extern s32 F2_D_00249DB0[];
extern s32 F2_D_00249DB8[];
extern s32 F2_D_00249DC0[];
extern s32 F2_D_004911B0;
extern s32 F2_D_007251A0[];
extern s32 F2_D_00726850[];
extern s8 D_0023BF2C;
extern s8 D_0023BF40;
extern s8 D_0048BF50[];
extern s8 D_006E5230[][8];
extern u16 D_006E5280[];
extern u16 D_0070BF30[8];
extern u16 F2_D_00491190[][8];
extern u32 D_0023BE14;
extern u32 D_00306500;
extern u32 D_006E3510[];
extern u32 D_00719628[];


extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern u8 D_0023ACF8[8];
extern u8 D_0023AD08[8];
extern u8 D_0023AD18[];
extern u8 D_003632F0[];
extern u8 D_00395720[][0x3C];
extern u8 D_003967B3[];
extern u8 D_003AEF50[];
extern u8 D_0048AE10[];
extern u8 D_0048AE90[][3];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_0048BE80[];
extern u8 D_0048BF38[];
extern u8 D_0048BF51;
extern u8 D_006E0710[][6];
extern u8 D_006E36D0[];
extern u8 D_006E4A10[];
extern u8 D_006E4C78[];
extern u8 D_006E4CA0[];



extern u8 D_006E5382[];
extern u8 D_006E5384[];
extern u8 D_006E5386[];
extern u8 D_0070BBD0[];
extern u8 D_0070BBE0[];
extern u8 D_00710106[];
extern u8 D_00710107[];
extern u8 D_0071A040[];
extern u8 D_0071A044[];
extern u8 D_0071A048[];
extern u8 D_0071A04C[];
extern u8 D_0071A052[];
extern u8 D_0071A075[];
extern u8 F2_D_00308096;
extern u8 F2_D_00308097;
extern u8 F2_D_00476DD0[];
extern u8 F2_D_007213E0[];
extern u8 F2_D_007267C8[];
extern u8 F2_D_007267F0[];
extern void *D_006DFD48[3];
extern void *D_006E0450[6];
s16 func_006033A0(u8 n);
s16 func_0060DF00(Thing *t);
s32 F2_func_006634C0(s32 arg0, s32 arg1);
s32 F2_func_00663960(s32 arg0, s32 arg1);
s32 F2_func_0066C340(u8 *arg0);
s32 F2_func_0066CA50(u8 *arg0);
s32 F2_func_0066D090(u8 *arg0);
s32 F2_func_0066D420(u8 *arg0);
s32 F2_func_0066DB80(s32 *arg0);
s32 F2_func_0066E730(u8 *arg0);
s32 F2_func_0066E940(void);
s32 F2_func_0066EB50(s32 *arg0);
s32 F2_func_0066EB80(s32 *arg0);
s32 F2_func_0066EF40(u8 *arg0);
s32 F2_func_0066EF90(u32 *arg0);
s32 F2_func_0066FC30(u8 *arg0);
s32 F2_func_00670530(u8 *arg0);
s32 F2_func_006705C0(u8 *arg0);
s32 F2_func_006709C0(void);
s32 F2_func_00671450(u8 *arg0);
s32 F2_func_006716B0(u8 *arg0);
s32 F2_func_006720D0(void);
s32 F2_func_00672100(s32 *arg0);
s32 F2_func_00672150(void);
s32 F2_func_00672180(s32 *arg0);
s32 F2_func_00672240(u8 *arg0);
s32 F2_func_00673770(u8 *arg0);
s32 F2_func_00673870(u8 *arg0);
s32 F2_func_00673B70(u8 *arg0);
s32 F2_func_00673FC0(u8 *arg0);
s32 F2_func_00674190(void);
s32 F2_func_006741B0(u8 *arg0);
s32 F2_func_00674260(u8 *arg0);
s32 F2_func_00687AD0(Thing *arg0);
s32 func_001A8580(s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00554600();
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005A36E0(DrawObjFull *o);
s32 func_005E6200();


s32 func_0060E5B0();
s32 func_006598D0(Thing *t);
s32 func_0065B490(void);
s32 func_0065BB60(u32 *args);
s32 func_0065C4B0(u32 *args);
s32 func_0065D090(u32 *args);
s32 func_0065D270(u32 *args);
s32 func_0065DC70(void);
s32 func_0065E1B0(u32 *args);
s32 func_0065EB20(u32 *args);
s32 func_0065EBE0(u32 *args);
s32 func_0065ECA0(u32 *args);
s32 func_0065EDA0(u8 *args);
s32 func_0065EE30(u32 *args);
s32 func_0065EEC0(u32 *args);
s32 func_00660B40(u32 *args);
s32 func_00661040(u32 *args);
s32 func_00661E90(u32 *args);
s32 func_00662990(u32 *args);
s32 func_00676B70();
s32 func_00677190();
s32 func_00677260();
s32 func_00678180();
s32 func_006782F0();
s32 func_00678750(Thing *t, s32 n);
s32 func_00678E60();
s32 func_00679280();
s32 func_00679370();
s32 func_00679430();
s32 func_00679460(Thing *t);
s32 func_006798B0();
s32 func_00679E60();
s32 func_00679ED0();
s32 func_0067A370();
s32 func_0067AB10();
s64 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
u32 func_006038B0(Thing *t, u8 *o);
u32 func_00603900(Thing *t, u8 *o);
u8 func_00585920(u8 room, u16 id);
u8 func_00659F10(Thing *t);

void *func_001115F8(f32 x);
void *func_00551820(u8 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_00566D90(void);
void F2_func_0057D6F0(s32 arg0, s32 arg1, s32 arg2);
void F2_func_005B3A50(u8 *arg0);
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);
void F2_func_0066B670(void);
void F2_func_0066B860(u8 *arg0);
void F2_func_00674F70(Thing *arg0);
void F2_func_00675710(Thing *arg0);
void F2_func_00675730(Thing *arg0);
void F2_func_00675C80(void);
void F2_func_00675C90(void);
void F2_func_00676090(u8 *arg0);
void F2_func_006760B0(Thing *arg0);
void F2_func_00676100(Thing *arg0);
void F2_func_00676190(u8 *arg0);
void F2_func_006761B0(Thing *arg0);
void F2_func_00676230(Thing *arg0);
void F2_func_006762D0(void);
void F2_func_006762E0(void);
void F2_func_006762F0(u8 *arg0);
void F2_func_00676310(Thing *arg0);
void F2_func_00676FE0(u8 *arg0);
void F2_func_00677000(Thing *arg0);
void F2_func_00677100(Thing *arg0);
void F2_func_00677170(void);
void F2_func_00677180(void);
void F2_func_00677190(u8 *arg0);
void F2_func_006771B0(Thing *arg0);
void F2_func_00677320(Thing *arg0);
void F2_func_00677BB0(Thing *arg0);
void F2_func_00677D20(Thing *arg0);
void F2_func_00677E00(Thing *arg0);
void F2_func_006782C0(Thing *arg0);
void F2_func_006783F0(Thing *arg0);
void F2_func_006788B0(Thing *arg0);
void F2_func_006789C0(Thing *arg0);
void F2_func_00679180(Thing *arg0);
void F2_func_006794E0(u8 *arg0);
void F2_func_00688440(void *arg0, s32 arg1);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_005516D0(DrawObjFull *o);
void func_00551D40(void);
void func_00552680(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);

void func_005628C0(s16 id);
void func_00579A40(Thing *t, void *target);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00593FA0(void *a);
void func_005A7450(void);
void func_005A7630(void);
void func_005A8D50(Zone *z);
void func_005AF010(Thing *t, s8 n);
void func_005C1AC0(DrawObjFull *p, u8 slot);
void func_00635780(s32 a);
void func_0064F710(u8 type, s16 id);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006594D0(Thing *t);
void func_00659930(Thing *t);
void func_00659A50(Thing *t);
void func_00659BF0(Thing *t);
void func_00659C50(Thing *t);
void func_0065A370(void);
void func_0065A770(s8 t);
void func_0065A8C0(s32 arg);
void func_0065A9E0(void);
void func_0065AAF0(void);
void func_00663560(void);
void func_00664290(Thing *t);
void func_00664600(Thing *t);
void func_00664D00(Thing *t);
void func_00665810(Thing *t);
void func_00665890(Thing *t);
void func_00665A40(Thing *t);
void func_00665B00(Thing *t);
void func_00666140(Thing *t);
void func_00666270(Thing *t);
void func_00666400(Thing *t);
void func_00666C40(Thing *t);
void func_00666D40(Thing *t);
void func_00666ED0(Thing *t);
void func_006671B0(Thing *t);
void func_00667370(Thing *t);
void func_00667530(Thing *t);
void func_00667630(Thing *t);
void func_00667840(Thing *t);
void func_00668200(Thing *t);
void func_006683C0(Thing *t);
void func_006685A0(Thing *t);
void func_00668820(Thing *t);
void func_00668A40(Thing *t);
void func_00668B00(Thing *t);
void func_00669170(Thing *t);
void func_00669250(Thing *t);
void func_006693C0(Thing *t);
void func_00669530(Thing *t);
void func_00669710(Thing *t);
void func_00669840(Thing *t);
void func_00669880(Thing *t);
void func_00669960(Thing *t);
void func_00669AB0(Thing *t);
void func_00669B80(Thing *t);
void func_00669DD0(Thing *t);
void func_00669EE0(Thing *t);
void func_00669F30(Thing *t);
void func_0066A080(Thing *t);
void func_0066A6F0(Thing *t);
void func_0066A7A0(Thing *t);
void func_0066A950(Thing *t);
void func_0066A9A0(Thing *t);



void func_00677CA0(Thing *t);





void func_006798F0(Thing *t);


void func_0067A960(Thing *t);

void func_0067E460(u8 item);

void F2_func_0066B670(void) {
    s32 var_a0;
    s32 var_a2;
    s32 var_a4;
    u8 *temp_a1;

    D_0048BE88 = 0;
    var_a2 = 0;
    D_0048BE98 = 0;
    D_0048BE70.pc[0] = (u32 *) D_0023AD18;
    F2_D_004911B0 = (s32) D_0023AD18;
    do {
        temp_a1 = (u8 *)&D_0048BE70 + (var_a2 * 8);
        var_a2 += 1;
        FIELD(temp_a1, s32, 0x90) = 0;
        FIELD(temp_a1, s32, 0x94) = 0;
    } while (var_a2 < 3);
    var_a4 = 0;
    D_00306590.unk28 = 1;
    var_a0 = 0 * 4;
    do {
        FIELD(((u8 *)&D_0048BE70 + var_a0), s32, 0xC8) = 0;
        D_0048BE70.unkA8[var_a4] = -1;
        FIELD(((u8 *)&D_0048BE70 + var_a4), s8, 0xE8) = var_a4;
        var_a4 += 1;
        var_a0 = var_a4 * 4;
    } while (var_a4 < 8);
}


s32 F2_func_0066C340(u8 *arg0) {
    s32 *temp_v1;

    s32 temp_a1;

    temp_a1 = FIELD(arg0, s32, 0);
    temp_v1 = &D_0048BEE8[D_0048BF51];
    *temp_v1 += 1;
    if (FIELD(arg0, s32, 4) != 0) {
        if (!(func_001ADEF0(temp_a1) & 0xFFFF & 1)) {
            func_0065AAF0();
            return 2;
        }
        return 0;
    }
    if (func_001ADEF0(temp_a1) & 0xFFFF & 1) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}


s32 F2_func_0066CA50(u8 *arg0) {
    f32 var_f1;

    s32 temp_v0;

    temp_v0 = FIELD(arg0, s32, 0xC);
    if (temp_v0 >= 0) {
        var_f1 = (f32)temp_v0;
    } else {
        var_f1 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
    }
    func_0058EC30(var_f1 / 100.0f, FIELD(arg0, s16, 4), FIELD(arg0, u8, 0), FIELD(arg0, s16, 8));
    return 0;
}


s32 F2_func_0066D090(u8 *arg0) {
    ItemSlot *temp_v0;
    NpcRecord *var_a2;
    s16 temp_s0;
    s16 temp_s1;
    s16 temp_v1;
    s32 var_a3;

    s32 var_a4;

    temp_s0 = FIELD(arg0, s16, 0);
    temp_s1 = FIELD(arg0, s16, 0xC);
    temp_v1 = FIELD(arg0, s16, 4);
    if (temp_s0 >= 0 && temp_v1 >= 0) {
        temp_v0 = func_005626B0((temp_s0 + 4) & 0xFFFF, temp_v1 & 0xFFFF, FIELD(arg0, s16, 8));
        if (temp_v0 != NULL) {
            var_a2 = D_003614F0;
            var_a4 = 0;
            do {
                if ((var_a2->active != 0) && (var_a2->model == temp_s0)) {
                    var_a3 = 0;
                    if (var_a2->unk2[1] == temp_s1) {
loop_13:
                        if (var_a3 < 4) {
                            if (var_a2->unk4C[var_a3] == 0) {
                                var_a2->unk4C[var_a3] = temp_v0->index;
                            } else {
                                var_a3 += 1;
                                goto loop_13;
                            }
                        }
                    }
                }
                var_a4 += 1;
                var_a2 = (NpcRecord *)((u8 *)var_a2 + 0x78);
            } while (var_a4 < 0x40);
        }
    }
    return 0;
}


s32 F2_func_0066D420(u8 *arg0) {
    NpcRecord *var_a4;
    s32 var_a5;
    s32 var_a6;
    s64 temp_a1;

    s8 temp_a3;

    temp_a3 = FIELD(arg0, s8, 0);
    if ((temp_a3 < 0) || (temp_a1 = (s16)(FIELD(arg0, s16, 4)), (temp_a1 < 0))) {
    } else {
        var_a4 = D_003614F0;
        var_a6 = 0;
        do {
            if ((var_a4->active != 0) && (var_a4->model == temp_a3)) {
                var_a5 = 0;
                if (var_a4->unk2[1] == (s8)(s64)FIELD(arg0, s8, 8)) {
loop_12:
                    if (var_a5 < 4) {
                        if ((var_a4->unk4C[var_a5] != 0) && (temp_a1 == D_003967D0[var_a4->unk4C[var_a5]].unk6)) {
                            var_a4->item = var_a4->unk4C[var_a5];
                        } else {
                            var_a5 += 1;
                            goto loop_12;
                        }
                    }
                }
            }
            var_a6 += 1;
            var_a4 = (NpcRecord *)((u8 *)var_a4 + 0x78);
        } while (var_a6 < 0x40);
    }
    return 0;
}


s32 F2_func_0066DB80(s32 *arg0) {
    u16 *temp_a0;

    temp_a0 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
    *temp_a0 |= (1 << *arg0) & 0xFFFF;
    return 0;
}


s32 F2_func_0066E730(u8 *arg0) {
    u8 *temp_v1;

    temp_v1 = D_0048AE90[*arg0];
    if (*temp_v1 != 0) {
        *temp_v1 = 0xFF;
    }
    return 0;
}


s32 F2_func_0066E940(void) {
    s32 var_v0;
    u32 var_a2;

    u8 *temp_v0;

    var_a2 = 0;
    var_v0 = 0 * 2;
    do {
        temp_v0 = &D_0048AC10.unk0[var_v0 + var_a2];
        if (FIELD(temp_v0, u8, 0x280) != 0) {
            FIELD(temp_v0, u8, 0x280) = 0xFF;
        }
        var_a2 += 1;
        var_v0 = var_a2 * 2;
    } while (var_a2 < 4);
    return 0;
}


s32 F2_func_0066EB50(s32 *arg0) {
    func_001AD680(0, 0, *arg0);
    return 0;
}


s32 F2_func_0066EB80(s32 *arg0) {
    func_001AD680(0, 0x7F, *arg0);
    return 0;
}


s32 F2_func_0066EF40(u8 *arg0) {
    u32 var_v1;

    var_v1 = FIELD(arg0, u32, 0);
    if (var_v1 >= 0xC8) {
        var_v1 = D_0048BE80[var_v1] + 0xC8;
    }
    F2_func_006634C0((s32)var_v1, FIELD(arg0, s32, 4));
    return 0;
}


s32 F2_func_0066EF90(u32 *arg0) {
    NpcRecord *var_v1;
    s16 var_a1;
    u32 *var_v0;

    u32 var_s0;

    var_s0 = *arg0;
    var_v0 = (u32 *)((u8 *)arg0 + 4);
    if (var_s0 >= 0xC8) {
        var_s0 = D_0048BE80[var_s0] + 0xC8;
        var_v0 = (u32 *)((u8 *)arg0 + 4);
    }
    if (F2_func_00663960((s32)var_s0, (s32) *var_v0) != 0) {
        var_a1 = 0;
        var_v1 = D_003614F0;
loop_7:
        if (var_a1 < 0x40) {
            if (var_v1->model == var_s0) {
                func_0064F710(1, var_a1);
            } else {
                var_a1 += 1;
                var_v1 = (NpcRecord *)((u8 *)var_v1 + 0x78);
                goto loop_7;
            }
        }
    }
    return 0;
}


s32 F2_func_0066FC30(u8 *arg0) {
    F2_func_005B3A50(arg0);
    return 0;
}


s32 F2_func_006709C0(void) {
    *(&D_0048BEE8[D_0048BF51]) -= 1;
    return 0;
}


s32 F2_func_00671450(u8 *arg0) {
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v1;
    u16 *var_v0;

    u16 var_v1;

    temp_v0 = FIELD(arg0, s32, 8);
    temp_a2 = FIELD(arg0, s32, 4);
    temp_v1 = FIELD(arg0, s32, 0);
    if (temp_v0 < 0x64) {
        var_v0 = (u16 *)((temp_a2 * 2) + (F2_D_00476DD0 + 0x910 + (temp_v1 << 6)));
        var_v1 = FIELD((((temp_v0 & 0xF) * 2) + (D_006E36D0 + (D_0048BF60.unkBA << 5))), u16, 0);
    } else {
        var_v0 = (u16 *)((temp_a2 * 2) + (F2_D_00476DD0 + 0x910 + (temp_v1 << 6)));
        var_v1 = (u16)FIELD((FIELD(D_00306590.script, s32, 0x30) + (D_0048BF60.unkBA << 6) + (((temp_v0 - 0x64) & 0xF) * 4)), s32, 0);
    }
    *var_v0 = var_v1;
    return 0;
}


s32 F2_func_006716B0(u8 *arg0) {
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


s32 F2_func_006720D0(void) {
    s32 var_a0;

    u8 *temp_v0;

    var_a0 = 3;
    do {
        temp_v0 = &D_0048AC10.unk0[var_a0];
        var_a0 -= 1;
        FIELD(temp_v0, s8, 0x29C) = 0;
    } while (var_a0 >= 0);
    return 0;
}


s32 F2_func_00672100(s32 *arg0) {
    s32 var_a1;
    u32 var_a3;

    u8 temp_v1;

    var_a1 = 0;
    var_a3 = 0;
    do {
        temp_v1 = FIELD(&D_0048AC10.unk0[var_a3], u8, 0x29C);
        var_a3 += 1;
        var_a1 += temp_v1;
    } while (var_a3 < 4);
    FIELD((D_0048BF38 + (*arg0 * 4)), s32, 0) = var_a1;
    return 0;
}


s32 F2_func_00672150(void) {
    u32 var_a0;

    u8 *temp_v0;

    var_a0 = 0;
    do {
        temp_v0 = (u8 *)(u8 *)&D_0048AC10 + (var_a0 * 2);
        var_a0 += 1;
        FIELD(temp_v0, s16, 0x1318) = 0;
    } while (var_a0 < 4);
    return 0;
}


s32 F2_func_00672180(s32 *arg0) {
    F2_D_00491190[0][0] = (u16) *arg0;
    return 0;
}


s32 F2_func_00672240(u8 *arg0) {
    s32 *temp_a0;

    u32 temp_a2;

    temp_a2 = FIELD(arg0, u32, 0);
    temp_a0 = &D_0048BEE8[D_0048BF51];
    *temp_a0 += 1;
    if (temp_a2 >= 0x200) {
        func_0065AAF0();
        return 2;
    }
    if (FIELD(arg0, s32, 4) != 0) {
        if (!(D_00719628[temp_a2 >> 5] & (1 << (temp_a2 & 0x1F)))) {
            func_0065AAF0();
            return 2;
        }

        return 0;
    }
    if (D_00719628[temp_a2 >> 5] & (1 << (temp_a2 & 0x1F))) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}


s32 F2_func_00673770(u8 *arg0) {
    NpcRecord *var_a1;
    s32 *temp_v1;
    s32 temp_a0;
    s32 var_v1;

    u32 var_a2;

    var_a1 = D_003614F0;
    var_a2 = 0;
    temp_v1 = &D_0048BEE8[D_0048BF51];
    temp_a0 = FIELD(arg0, s32, 0x10);
    *temp_v1 += 1;
loop_4:
    if (var_a2 < 0x40) {
        if ((var_a1->model != FIELD(arg0, s32, 0)) || (var_a1->unk2[1] != FIELD(arg0, s32, 4))) {
            var_a1 = (NpcRecord *)((u8 *)var_a1 + 0x78);
            var_a2 += 1;
            goto loop_4;
        }
    }
    var_v1 = 0;
    if ((u32)var_a1 < (u32)D_003632F0) {
        if (FIELD(arg0, s32, 8) != 4) {
        } else if ((var_a1->flags & 1) && (var_a1->scenario == FIELD(arg0, s32, 0xC))) {
            var_v1 = 1;
        }
    } else {
        var_v1 = temp_a0 ^ 1;
    }
    if (var_v1 == temp_a0) {
        return 0;
    }
    func_0065AAF0();
    return 2;
}


s32 F2_func_00673870(u8 *arg0) {
    Thing *var_a2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    s32 var_a3;

    temp_v0 = FIELD(arg0, s32, 8);
    if (temp_v0 >= 0) {
        var_f2 = (f32)temp_v0;
    } else {
        var_f2 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
    }
    temp_v0_2 = FIELD(arg0, s32, 0xC);
    if (temp_v0_2 >= 0) {
        var_f1 = (f32)temp_v0_2;
    } else {
        var_f1 = 2.0f * (f32)(((u32)temp_v0_2 >> 1) | (temp_v0_2 & 1));
    }
    temp_v0_3 = FIELD(arg0, s32, 0x10);
    if (temp_v0_3 >= 0) {
        var_f0 = (f32)temp_v0_3;
    } else {
        var_f0 = 2.0f * (f32)(((u32)temp_v0_3 >> 1) | (temp_v0_3 & 1));
    }
    var_a2 = D_003FFCA0;
    var_a3 = 0;
loop_15:
    if (var_a3 < 0x32) {
        if ((var_a2->active != 0) && (var_a2->unkBA9 == FIELD(arg0, u8, 0)) && (var_a2->unkBAA == FIELD(arg0, u8, 4))) {
            var_a2->pos[0] = var_f2;
            var_a2->pos[1] = var_f1;
            var_a2->pos[2] = var_f0;
            var_a2->rot[1] = FIELD(arg0, s16, 0x14);
        } else {
            var_a3 += 1;
            var_a2 = (Thing *)((u8 *)var_a2 + 0xDB0);
            goto loop_15;
        }
    }
    return 0;
}


s32 F2_func_00673B70(u8 *arg0) {
    F2_func_0057D6F0((s32)FIELD(arg0, u8, 0), (s32)FIELD(arg0, u8, 4), (s32)FIELD(arg0, u8, 8));
    return 0;
}


s32 F2_func_00673FC0(u8 *arg0) {
    DrawObjFull *var_s1;
    DrawObjFull *var_v0;
    ItemSlot *temp_v0_3;
    s32 temp_s0;
    s32 var_a2;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    u16 temp_s7;

    u16 temp_v0_2;

    var_s6 = 0;
    var_s2 = 0;
    var_s3 = FIELD(arg0, s32, 4);
    temp_s7 = FIELD(arg0, u16, 0);
    var_s1 = D_00476DD0;
    if (var_s3 == 0) {
        return 0;
    }
    temp_s0 = temp_s7 & 0xFFFF;
    if ((temp_s0 < 0x12C) || (var_s5 = 0, ((temp_s0 < 0x12F) == 0))) {
        return 0;
    }
loop_25:
    if (var_s5 >= (s32)D_0023BE14) {
        return 0;
    }
    if (var_s1->active != 0) {
        var_a2 = 0;
        if (var_s1->unkB98 == 7) {
            var_v0 = var_s1;
            do {
                if (var_v0->unkC88[0] != 0) {
                    temp_v0_2 = D_003967D0[var_v0->unkC88[0] & 0xFF].unk6;
                    if (temp_v0_2 == 0x19D) {
                        var_s6 = 1;
                    } else if (temp_s0 == temp_v0_2) {
                        var_s2 += 1;
                    }
                }
                var_a2 += 1;
                var_v0 = (DrawObjFull *)((u8 *)var_s1 + var_a2);
            } while (var_a2 < 0x20);
            if ((var_s6 & 0xFF) && (var_s2 < 3)) {
                if ((var_s3 + var_s2) >= 4) {
                    var_s3 = 3 - var_s2;
                }
                var_s4 = 0;
loop_23:
                if (var_s4 >= var_s3) {
                    var_s5 += 1;
                    var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
                    goto loop_25;
                }
                temp_v0_3 = func_005626B0((u16)var_s1->kind, (s16)temp_s7, 1);
                if (temp_v0_3 == NULL) {
                    return 0;
                }
                func_005C1AC0(var_s1, temp_v0_3->index);
                var_s4 += 1;
                goto loop_23;
            }
            var_s5 += 1;
            var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
            goto loop_25;
        }
    }
    var_s5 += 1;
    var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
    goto loop_25;
}


s32 F2_func_00674190(void) {
    F2_func_00566D90();
    return 0;
}


s32 F2_func_006741B0(u8 *arg0) {
    s32 *temp_v1;
    s32 temp_s0;

    s64 temp_v0;

    temp_s0 = FIELD(arg0, s32, 8);
    temp_v1 = &D_0048BEE8[D_0048BF51];
    *temp_v1 += 1;
    temp_v0 = (s8)(func_00585920(FIELD(arg0, u8, 0), FIELD(arg0, u16, 4)));
    if (temp_s0 != 0) {
        if ((s8)temp_v0 <= 0) {
            func_0065AAF0();
            return 2;
        }
        return 0;
    }
    if ((s8)temp_v0 > 0) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}


s32 F2_func_00674260(u8 *arg0) {
    s32 var_a2;

    var_a2 = FIELD(arg0, s32, 0);
    if (var_a2 == 4) {
        var_a2 = (s32)D_0048BF60.unk1D;
    }
    func_005842A0(&D_00476DD0[var_a2], FIELD(arg0, s32, 4) & 0xFFFF);
    return 0;
}


void func_00663560(void) {
    Vec3 *temp_v1;
    Vec3 *temp_v1_2;
    f32 *temp_v0;
    f32 *temp_v1_3;
    s32 temp_s0;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_s1;
    u8 *temp_s2;

    if (func_001AF510() != 1) {
        var_v1 = D_00306508 & 8;
        if (D_00306508 & 4) {
            temp_v1 = &D_00710A80[D_0023BF38];
            temp_v1->x += 10.0f;
            var_v1 = D_00306508 & 8;
        }
        var_v1_2 = D_00306508 & 1;
        if (var_v1 != 0) {
            temp_v1_2 = &D_00710A80[D_0023BF38];
            temp_v1_2->x -= 10.0f;
            var_v1_2 = D_00306508 & 1;
        }
        if (var_v1_2 != 0) {
            temp_v1_3 = (f32 *)((u8 *)D_00710A88 + (D_0023BF38 * 0xC));
            *temp_v1_3 += 10.0f;
        }
        if (D_00306508 & 2) {
            temp_v0 = (f32 *)((u8 *)D_00710A88 + (D_0023BF38 * 0xC));
            *temp_v0 -= 10.0f;
        }
        if (D_00306500 == 0x20) {
            D_0023BF38 += 1;
        }
        if (D_0023BF38 >= D_0023BF40) {
            D_0023BF38 = 0;
        }
        func_001A8580(2, 0x2B, (s64) D_0070BBD0, (s64) D_0023BF38, 0);
        temp_s0 = D_0023BF38 * 0xC;
        temp_s2 = func_001115F8(D_00710A80[D_0023BF38].x);
        temp_s1 = func_001115F8(FIELD(((u8 *)D_00710A84 + temp_s0), f32, 0));
        func_001115F8(FIELD(((u8 *)D_00710A88 + temp_s0), f32, 0));
        func_001A8580(2, 0x2C, (s64) D_0070BBE0, (s64) temp_s2, (s64) temp_s1);
    }
}


void F2_func_00674F70(Thing *arg0) {
    if ((arg0->unk4 == 0) || (arg0->unk4 == 8)) {
        if (arg0->unkBA7 != 0) {
            func_00576A70(arg0, 2);
            return;
        }
        goto block_5;
    }
block_5:
    func_00576A70(arg0, 0);
}


void F2_func_00675C80(void) {
}


void F2_func_00675C90(void) {
}


void F2_func_00676090(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249D60[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_006760B0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkC40 = 3.0f;
    arg0->unkE = 3;
    func_00678E60(arg0, 2, 0);
    func_0055C4E0(arg0);
}


void F2_func_00676100(Thing *arg0) {
    arg0->unkC40 -= D_00239E78;
    if (arg0->unkC40 <= 1.0f) {
        arg0->unkC40 = 1.0f;
    }
    if ((s8)func_0055C030(arg0, arg0->unkC40) == 2) {
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            func_00676B70(arg0);
        }
    }
}


void F2_func_00676190(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249D68[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_006761B0(Thing *arg0) {
    arg0->act[2] += 1;
    if (arg0->unkBE8[1] != 6) {
        arg0->unkC38 = func_00679430(arg0);
    }
    func_00678E60(arg0, (s32)arg0->unkC38, 0);
    func_0055C4E0(arg0);
    arg0->unkC37 = 0;
    arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
}


void F2_func_00676230(Thing *arg0) {
    arg0->unkC--;
    if (arg0->unkC <= 0) {
        arg0->unkC = 0;
    }
    arg0->unkE--;
    if (arg0->unkE < 0) {
        func_00677260(arg0);
        return;
    }
    if (((s8)func_0055C030(arg0, 1.0f) == 2) && (arg0->unkC <= 0)) {
        F2_func_00687AD0(arg0);
    }
}


void F2_func_006762D0(void) {
}


void F2_func_006762E0(void) {
}


void F2_func_006762F0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249D70[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_00676310(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x22, 0);
    func_0055C4E0(arg0);
    arg0->unkBA3 = 1;
}


void F2_func_00676FE0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249D78[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_00677000(Thing *arg0) {
    Vec3 v2;
    Vec3 v;

    s32 sp3C[0x10];         /* (what is known: its address is handed on) */

    arg0->act[2] += 1;
    FIELD(&v2.x, f32, 0) = arg0->pos[0];
    FIELD(&v2.x, f32, 4) = (f32)arg0->pos[1];
    FIELD(&v2.x, f32, 8) = (f32)arg0->pos[2];
    FIELD(&v.x, f32, 0) = arg0->unkD6C[0];
    FIELD(&v.x, f32, 4) = (f32)arg0->unkD6C[1];
    FIELD(&v.x, f32, 8) = (f32)arg0->unkD6C[2];
    v2.y += 20.0f;
    v.y += 20.0f;
    if (func_00549860(&v2.x, &v.x, 0x20FFFF, 0, sp3C) == 1) {
        arg0->unkC9B = func_00602A20(arg0->unkC44, arg0->unkD6C, arg0->pos);
    } else {
        arg0->unkC44[0] = arg0->unkD6C[0];
        arg0->unkC44[1] = arg0->unkD6C[1];
        arg0->unkC44[2] = arg0->unkD6C[2];
    }
    func_00678E60(arg0, 3, 0);
    func_0055C4E0(arg0);
    arg0->unkC37 = 1;
}


void F2_func_00677100(Thing *arg0) {
    func_0055C030(arg0, 1.0f);
    if (F2_func_00687AD0(arg0) == 0) {
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDA);
        if (F2_func_00615C30((u8 *) arg0->unkC44, (u8 *) arg0->pos, 50.0f) != 0) {
            func_00677260(arg0);
        }
    }
}


void F2_func_00677170(void) {
}


void F2_func_00677180(void) {
}


void F2_func_00677190(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249D80[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_006771B0(Thing *arg0) {
    u8 frame[0x70];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;

    f32 temp_f2;

    arg0->act[2] += 1;
    FIELD(&v2.x, f32, 0) = arg0->pos[0];
    FIELD(&v2.x, f32, 4) = (f32)arg0->pos[1];
    FIELD(&v2.x, f32, 8) = (f32)arg0->pos[2];
    FIELD(&v.x, f32, 0) = arg0->unkD6C[0];
    FIELD(&v.x, f32, 4) = (f32)arg0->unkD6C[1];
    FIELD(&v.x, f32, 8) = (f32)arg0->unkD6C[2];
    temp_f2 = v.x - v2.x;
    temp_f0 = v.z - v2.z;
    v2.y += 20.0f;
    v.y += 20.0f;
    FIELD(frame, f32, 0x48) = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
    FIELD(frame, s32, 0x44) = 0x41A00000;
    FIELD(frame, f32, 0x40) = 0.0f;
    if ((func_005E6200(arg0, (frame + 0x40), (s16)(s16)func_00346C50(&v2.x, &v.x), (frame + 0x60), (frame + 0x50)) == 1) || (func_00549860(&v2.x, &v.x, 0x20FFFF, 0, (s32 *)(frame + 0x6C)) != 1)) {
        arg0->unkC44[0] = arg0->unkD6C[0];
        arg0->unkC44[1] = arg0->unkD6C[1];
        arg0->unkC44[2] = arg0->unkD6C[2];
    } else {
        arg0->unkC9A = (s8)arg0->unkC9B;
        arg0->unkC9B = func_00602A20(arg0->unkC44, arg0->unkD6C, arg0->pos);
    }
    func_00678E60(arg0, 3, 0);
    func_0055C4E0(arg0);
    arg0->unkC37 = 1;
}


void F2_func_00677320(Thing *arg0) {
    u8 frame[0x50];


    func_0055C030(arg0, D_00239D80);
    if (F2_func_00687AD0(arg0) == 0) {
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDA);
        FIELD(frame, f32, 0x20) = 0.0f;
        FIELD(frame, s32, 0x24) = 0x42DC0000;
        FIELD(frame, s32, 0x28) = 0x42C80000;
        if (func_005E6200(arg0, (frame + 0x20), arg0->rot[1], (frame + 0x40), (frame + 0x30)) == 1) {
            func_00678180(arg0, 1, 0x12);
            return;
        }
        if (F2_func_00615C30((u8 *) arg0->unkC44, (u8 *) arg0->pos, 50.0f) != 0) {
            func_00677260(arg0);
        }
    }
}


void F2_func_00677BB0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkD6C[0] = (f32) *D_006E5380[arg0->unkBA7];
    arg0->unkD6C[1] = (f32)FIELD((D_006E5382 + (arg0->unkBA7 * 8)), s16, 0);
    arg0->unkD6C[2] = (f32)FIELD((D_006E5384 + (arg0->unkBA7 * 8)), s16, 0);
    func_00678E60(arg0, 2, 0);
    func_0055C4E0(arg0);
}


void F2_func_00677D20(Thing *arg0) {
    arg0->act[2] += 1;
    func_0060E190(arg0, 0, arg0->unkB9D);
    func_00678E60(arg0, 2, 0);
    func_0055C4E0(arg0);
}


void F2_func_00677E00(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->visible = 1;
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
    arg0->pos[0] = (f32)FIELD((D_0071A040 + (arg0->set * 0x60)), s32, 0);
    arg0->pos[1] = (f32)FIELD((D_0071A044 + (arg0->set * 0x60)), s32, 0);
    arg0->pos[2] = (f32)FIELD((D_0071A048 + (arg0->set * 0x60)), s32, 0);
}


void F2_func_006782C0(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x22, 0);
    func_0055C4E0(arg0);
    func_0060E2D0(arg0, 0);
}


void F2_func_006783F0(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x13, 0);
    func_0055C4E0(arg0);
}


void F2_func_006788B0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkBA3 = 1;
    func_00678E60(arg0, 0x13, 0);
    func_0055C4E0(arg0);
}


void F2_func_006789C0(Thing *arg0) {
    arg0->act[2] += 1;
    func_0060E2D0(arg0, 0);
    func_00678E60(arg0, 2, 0);
    func_0055C4E0(arg0);
    arg0->unkC37 = 0;
}


void F2_func_00679180(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x13, 0);
    func_0055C4E0(arg0);
}


void F2_func_006794E0(u8 *arg0) {
    FIELD(arg0, u8, 0xA) += 1;
    FIELD(arg0, s16, 0x10) = (s16)(0x3C / (s32)D_0023BF7C);
    FIELD(arg0, s8, 0xC9E) = 1;
}


void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if ((u16)t->layers[0].frame != FIELD(((u8 *)F2_D_00720774 + (motion * 6)), s16, 0)) {
        D_0023BF30 = 0;
        while (D_0023BF30 < (s32)t->anims->per) {
            t->layers[D_0023BF30].unk10[0xB] = FIELD((F2_D_007213E0 + ((set & 0xFF) * 5) + D_0023BF30), u8, 0);
            D_0023BF30 += 1;
        }
        func_006030A0(t, (s16)motion, (u32)(s32)blend, start);
        func_0055C4E0(t);
        return;
    }
    func_0055C030(t, 1.0f);
}


void func_0065A9E0(void) {
    s32 var_a0;

    var_a0 = D_0048BF60.unk18;
    if (var_a0 >= F2_D_007251A0[F2_D_00308097]) {
        var_a0 = 1;
        if (D_0048BF60.unkA7 == 0) {
            func_00635780(1);
            return;
        }
    }
    func_0065A8C0(var_a0);
    func_0065A770(0);
    func_005A7630();
    func_0065A770(1);
    func_00551D40();
}


s32 func_0065B490(void) {
    s32 temp_v0;
    s32 temp_v1;

    s32 var_a1;

    var_a1 = 0;
    while (var_a1 < FIELD(D_003AEF50, s8, 1)) {
        temp_v1 = var_a1 * 0x11;
        temp_v0 = var_a1 * 0x44;
        var_a1 += 1;
        FIELD((D_003AEF50 + ((temp_v0 - temp_v1) * 8)), s8, 0x30) = 1;
    }
    return 0;
}


s32 func_0065EB20(u32 *args) {
    s32 temp_a0_2;
    s32 var_v0;
    s8 temp_v0;

    *(&D_0048BEE8[D_0048BF51]) += 1;
    temp_v0 = FIELD((D_003967B3 + (FIELD(args, s8, 0) * 4)), s8, 0);
    if (temp_v0 < 0) {
        func_0065AAF0();
        goto block_5;
    }
    temp_a0_2 = temp_v0 << 6;
    if (((s8)(s64)FIELD(args, s8, 4) != FIELD((&D_00395720[0][2] + temp_a0_2), u8, 0)) || (var_v0 = 0, ((FIELD((&D_00395720[0][0x20] + temp_a0_2), s32, 0) & 2) != 0))) {
        func_0065AAF0();
block_5:
        var_v0 = 2;
    }
    return var_v0;
}


s32 func_0065EBE0(u32 *args) {
    s64 temp_v0_2;
    s8 temp_v0;

    *(&D_0048BEE8[D_0048BF51]) += 1;
    temp_v0 = FIELD((D_003967B3 + (FIELD(args, s8, 0) * 4)), s8, 0);
    if (FIELD(args, u8, 4) != 0) {
        if ((s8)(s64)temp_v0 < 0) {
            func_0065AAF0();
            return 2;
        }
        return 0;
    }
    temp_v0_2 = (s8)((s64)temp_v0);
    if (temp_v0_2 >= 0) {
        if (!(FIELD((&D_00395720[0][0x20] + (temp_v0_2 << 6)), s32, 0) & 2)) {
            func_0065AAF0();
            return 2;
        }

        return 0;
    }
    return 0;
}


void func_00668A40(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_00249D88[t->act[2]])(t);
}


void func_00669170(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_00249D90[t->act[2]])(t);
}

#endif

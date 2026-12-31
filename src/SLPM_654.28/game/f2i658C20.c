#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "job.h"
#include "jobs.h"
#include "leech.h"
#include "npc.h"
#include "script.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"

typedef struct {
    u8 m[4];
} Motions4;

DrawObjFull *func_00634C00(s32 id);
ItemObj *func_005813A0(u8 i);
Npc *func_006510E0(s32 back);
extern Ctrl D_003063E0;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull *D_0023BF24;
extern Motions4 D_0023AE18;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern Vec3 D_006E5460;
extern Vec3 D_006E5470;
extern Vec3 D_006E54C0;
extern Vec3 D_006E54D0;
extern Vec3 D_006E5508;
extern Vec3 D_006E5548;
extern Vec3 D_006E5568;
extern Vec3 D_006E5598;
extern Vec3 D_006E5680;
extern f32 D_00239CCC;
extern f32 D_00239D30;
extern f32 D_00239E70;
extern f32 D_00239E74;
extern f32 D_00239E78;
extern f32 D_006E3F30[][4];
extern f32 D_006F4DC8[];
extern f32 F2_D_00249304;
extern f32 F2_D_00726D10[];
extern f32 F2_D_00726F9C[];
extern s16 D_0023BDFC;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006E5380[][4];
extern s16 F2_D_00726D80[];
extern s32 D_003967E8[];
extern s32 D_0048BE88;
extern s32 D_0048BE98;
extern s32 D_0048BEA0;
extern s32 D_0048BEB0;
extern s32 D_0048BED0;
extern s32 D_0048BEE0;
extern s32 D_006D67AC[];
extern s32 D_006E54A0[];
extern s32 D_006E54F0[];
extern s32 D_006E5580[];
extern s32 D_006E5600[];
extern s32 D_006E5620[];
extern s32 F2_D_00249DC8[];
extern s32 F2_D_00249DD0[];
extern s32 F2_D_00249DE8[];
extern s32 F2_D_0048FE74;
extern s32 F2_D_004911B0;
extern s32 F2_D_00720248[];
extern s32 F2_D_00720258[];
extern s32 F2_D_00721290[];
extern s32 F2_D_00726B58[];
extern u16 D_003967D6[][0x1E];
extern u32 D_0023BE14;
extern u8 D_00395720[][0x3C];
extern u8 D_003967F8[][0x3C];
extern u8 D_003E8230[][0x1170];
extern u8 D_00476968[];
extern u8 D_0048AEA9[];
extern u8 D_006E5384[];
extern u8 D_006E5386[];
extern u8 D_006E5670[];
extern u8 D_0071A040[];
extern u8 D_0071A048[];
extern u8 D_0071A04E[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00308096;
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_007267C8[];
extern u8 F2_D_00726C00[];
extern u8 F2_D_00726C78[];
extern u8 F2_D_00726CF0[];
extern u8 F2_D_00753730[];
extern u8 F2_D_00753760[];
extern u8 F2_D_00753770[];
extern void *D_003967EC[][15];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_00670530(u8 *arg0);
s32 F2_func_006705C0(u8 *arg0);
s32 F2_func_00687AD0(Thing *arg0);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
s32 func_00579B30(Thing *t, DrawObjFull *o);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item);
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
s32 func_00603640(Thing *t, void *o, s32 a, f32 r, u8 n);
s32 func_006371D0(DrawObjFull *o, u8 level);
s32 func_00650150(DrawObjFull *o, u8 *m);
s32 func_0065DC70(void);
s32 func_0065E1B0(u32 *args);
s32 func_0065ECA0(u32 *args);
s32 func_0065EDA0(u8 *args);
s32 func_0065EE30(u32 *args);
s32 func_0065EEC0(u32 *args);
s32 func_00660B40(u32 *args);
s32 func_00661040(u32 *args);
s32 func_00679F30(Thing *t);
s32 func_0067A830(Thing *t);
s32 printf(const char *f, ...);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_00584870(u8 i);
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n);
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot);
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop);
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
u16 func_00631F50(DrawObjFull *o);
u8 func_00637150(DrawObjFull *o);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
void *memset(void *p, s32 c, u32 n);
void F2_func_005B3E80(f32 *arg0);
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);
void F2_func_00658A80(u8 *arg0);
void F2_func_00658C20(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_00661020(u8 *arg0);
void F2_func_0066B860(u8 *arg0);
void F2_func_00675710(Thing *arg0);
void F2_func_00675730(Thing *arg0);
void F2_func_00679DC0(u8 *arg0);
void F2_func_0067AC40(void);
void F2_func_0067AC70(Thing *arg0);
void F2_func_0067B030(Thing *arg0);
void F2_func_0067C100(Thing *arg0);
void F2_func_0067C710(Thing *arg0);
void F2_func_0067C850(Thing *arg0);
void F2_func_0067CB60(Thing *arg0);
void F2_func_0067E100(Thing *arg0);
void F2_func_0067E3C0(Thing *arg0);
void F2_func_0067FE80(void);
void F2_func_0067FE90(void);
void F2_func_00681470(Thing *arg0);
void F2_func_006825F0(Thing *arg0);
void F2_func_006829C0(Thing *arg0);
void F2_func_00682B30(Thing *arg0);
void F2_func_00682BC0(Thing *arg0);
void F2_func_00682D90(Thing *arg0);
void F2_func_00682EE0(Thing *arg0);
void F2_func_00682F30(Thing *arg0);
void F2_func_00682FC0(Thing *arg0);
void F2_func_006830A0(Thing *arg0);
void F2_func_00683670(Thing *arg0);
void F2_func_00683780(Thing *arg0);
void F2_func_00683880(Thing *arg0);
void F2_func_00683BF0(Thing *arg0);
void F2_func_00683CE0(Thing *arg0);
void F2_func_00683D20(u8 *arg0);
void F2_func_00683DB0(Thing *arg0);
void F2_func_00683E10(Thing *arg0);
void F2_func_00683E60(Thing *arg0);
void F2_func_00684070(Thing *arg0);
void F2_func_00684150(Thing *arg0);
void F2_func_00684220(Thing *arg0);
void F2_func_00684350(u8 *arg0);
void F2_func_00684390(Thing *arg0);
void F2_func_006844B0(Thing *arg0);
void F2_func_00684680(Thing *arg0);
void F2_func_006854E0(Thing *arg0);
void F2_func_00688410(void *arg0);
void F2_func_00688440(void *arg0, s32 arg1);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_00540260(Thing *t, u8 a);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_00540970(u32 n);
void func_00554600(Thing *t, s32 n);
void func_00577CA0(Thing *t, u8 motion);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_00593FA0(void *a);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A7450(void);
void func_005A8D50(Zone *z);
void func_005AD2D0(f32 *pos, s16 *wait);
void func_005AF010(Thing *t, s8 n);
void func_005C15E0(DrawObjFull *p);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
void func_00635920(DrawObjFull *o);
void func_00636C70(DrawObjFull *o, u8 how);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064D140(s32 to, u8 *m, s32 own);
void func_0064F5C0(s32 to, u8 *m);
void func_00656F60(Thing *t);
void func_0065A370(void);
void func_00665A40(Thing *t);
void func_006671B0(Thing *t);
void func_0066AA50(Thing *t);
void func_0066AB50(Thing *t);
void func_0066AC30(Thing *t);
void func_0066AEA0(Thing *t);
void func_0066B070(Thing *t);
void func_0066B200(Thing *t);
void func_0066B2B0(Thing *t);
void func_0066B3B0(Thing *t);
void func_0066B490(Thing *t);
void func_0066B6F0(Thing *t);
void func_0066B8C0(Thing *t);
void func_0066BA50(Thing *t);
void func_0066BB60(Thing *t);
void func_0066BC10(Thing *t);
void func_0066BEA0(Thing *t);
void func_0066BF20(Thing *t);
void func_0066C1B0(Thing *t);
void func_0066C2C0(Thing *t);
void func_0066C450(Thing *t);
void func_0066C600(Thing *t);
void func_0066C630(Thing *t);
void func_0066C8F0(Thing *t);
void func_0066CA80(Thing *t);
void func_0066CB30(Thing *t);
void func_0066CFA0(Thing *t);
void func_0066D030(Thing *t);
void func_0066D150(Thing *t);
void func_0066D3C0(Thing *t);
void func_0066D550(Thing *t);
void func_0066D610(Thing *t);
void func_0066D890(Thing *t);
void func_0066DA20(Thing *t);
void func_0066DE60(Thing *t);
void func_0066E160(Thing *t);
void func_0066E5F0(Thing *t);
void func_0066EC90(Thing *t);
void func_0066F170(Thing *t);
void func_0066F430(Thing *t);
void func_0066F9B0(Thing *t);
void func_00670230(Thing *t);
void func_00670410(Thing *t);
void func_006705B0(Thing *t);
void func_00670DF0(Thing *t);
void func_00671770(Thing *t);
void func_00671910(Thing *t);
void func_00672060(Thing *t);
void func_00672330(Thing *t);
void func_006726A0(Thing *t);
void func_00672850(Thing *t);
void func_00672B60(Thing *t);
void func_00672D00(Thing *t);
void func_00673C50(Thing *t);
void func_00674370(Thing *t);
void func_00674490(Thing *t);
void func_00674730(Thing *t);
void func_006748D0(Thing *t);
void func_006749A0(Thing *t);
void func_00674D70(Thing *t);
void func_006761F0(Thing *t);
void func_00676680(Thing *t);
void func_00676830(Thing *t);
void func_00676A40(Thing *t);
void func_00676B70(Thing *t);
void func_00676C30(Thing *t);
void func_00676D30(Thing *t);
void func_00676F10(Thing *t);
void func_00677260(Thing *t);
void func_00677320(Thing *t);
void func_00677D40(Thing *t);
void func_00677EF0(Thing *t);
void func_00678100(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_006782F0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00679960(Thing *t, s8 n, s32 a2);
void func_00679D70(Thing *t, u8 room, u8 door);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0067A370(Thing *t, s8 n);
void func_0067A500(Thing *t, s32 a);
void func_0067A880(Thing *t);
void func_0067AB10(Thing *t);
void func_0067E290(u8 slot);
void func_0067E460(u8 item);
void func_00683590(void *o, u8 n);
void func_006AD4C0(s32 who);

void F2_func_00679DC0(u8 *arg0) {
    FIELD(arg0, u8, 0xA) += 1;
    FIELD(arg0, s16, 0x10) = (s16)(0x3C / (s32)D_0023BF7C);
    FIELD(arg0, s8, 0xC9E) = 1;
}


void F2_func_0067AC40(void) {
}


void F2_func_0067AC70(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkBA3 = 1;
    func_00678E60(arg0, 0x23, 0);
    arg0->unkB1E = 0;
    arg0->parts[0x21] &= 0xFE;
    arg0->unkC94 &= ~0x20;
}


void F2_func_0067B030(Thing *arg0) {
    if (arg0->unkB1E == 1) {
        if (func_00579C10(arg0) != 0) {
            func_001B79B0(arg0, 0xE, 0);
            arg0->unkC82 = 1;
            arg0->unkC94 |= 0x2000;
            if (arg0->unkB1F == 0) {
                func_00678180(arg0, 2, 0);
            } else {
                func_00678180(arg0, 2, 1);
            }
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0));
        return;
    }
    if (((s8)(func_0055C030(arg0, FIELD(((u8 *)D_006F4DC8 + (arg0->unkBA1 * 0xC)), f32, 0)))) > 0) {
        func_0067AB10(arg0);
    }
}


void F2_func_0067C100(Thing *arg0) {
    arg0->act[2] += 1;
    func_00679370(arg0, 0x1B, 0);
    arg0->parts[0x21] &= 0xFE;
}


void F2_func_0067C710(Thing *arg0) {
    if (arg0->hp <= 0) {
        arg0->unkC94 |= 0x201;
        arg0->unk32 = 0xFF;
    }
    *(D_0071A075 + (arg0->set * 0x60)) &= 0xF7;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_00678E60(arg0, 0x11, 0);
        break;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            if (func_0067A830(arg0) != 0) {
                func_00678180(arg0, 4, 0xB);
                return;
            }
            func_00678180(arg0, 4, 2);
            return;
        }
        if ((arg0->unkD45 != 0) && !(arg0->layers[0].unk0 <= 100.0f)) {
            func_00679960(arg0, 1, 0);
        }
        break;
    }
}


void F2_func_0067C850(Thing *arg0) {
    u8 frame[0x70];
    f32 temp_f1;
    f32 temp_f20;
    s32 temp_s0;
    s32 var_s1;
    s32 var_v1;

    s32 var_v1_2;

    if (arg0->hp <= 0) {
        arg0->unkC94 |= 0x201;
        arg0->unk32 = 0xFF;
    }
    *(D_0071A075 + (arg0->set * 0x60)) &= 0xF7;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unkBA3 == 2) {
            func_00678E60(arg0, 0xD, 0);
            return;
        }
        func_00678E60(arg0, 0xE, 0);
        break;
    case 1:
        temp_f20 = arg0->layers[0].unk0;
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            if (arg0->unkBA3 == 2) {
                if (func_0067A830(arg0) != 0) {
                    func_00678180(arg0, 4, 0xA);
                    return;
                }
                func_00678180(arg0, 4, 0);
                return;
            }
            if (func_0067A830(arg0) != 0) {
                func_00678180(arg0, 4, 0xB);
                return;
            }
            func_00678180(arg0, 4, 2);
            return;
        }
        var_s1 = 0;
        FIELD((frame + 0x50), u128, 0) = (u128)FIELD(F2_D_00726C00, u128, 0);
        FIELD((frame + 0x50), s64, 0x10) = (s64)FIELD(F2_D_00726C00, s64, 0x10);
        temp_s0 = ((arg0->unkBA3 != 2) * 3) & 0xFFFF;
        var_v1 = 0 & 0xFFFF;
        do {
            temp_f1 = FIELD((((var_v1 + temp_s0) * 4) + (s32)frame), f32, 0x50);
            var_v1_2 = var_s1 + 1;
            if (!(temp_f1 <= temp_f20)) {
                if (temp_f1 <= arg0->layers[0].unk0) {
                    F2_func_005B0640((u8 *) arg0, 0xB, 5.0f);
                }
                var_v1_2 = var_s1 + 1;
            }
            var_s1 = var_v1_2 & 0xFFFF;
            var_v1 = var_s1 & 0xFFFF;
        } while (var_s1 < 3);
        if ((arg0->unkD45 != 0) && !(arg0->layers[0].unk0 <= 50.0f)) {
            func_00679960(arg0, (s8)((s8)((arg0->act[3] & 1))), 0);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            if (arg0->unkBA3 == 2) {
                if (func_0067A830(arg0) != 0) {
                    func_00678180(arg0, 4, 0xA);
                    return;
                }
                func_00678180(arg0, 4, 0);
                return;
            }
            if (func_0067A830(arg0) != 0) {
                func_00678180(arg0, 4, 0xB);
                return;
            }
            func_00678180(arg0, 4, 2);
        }
        break;
    }
}


void F2_func_0067CB60(Thing *arg0) {
    arg0->unk54A = 0xC;
    arg0->unkC94 |= 0x2000;
    if (arg0->hp <= 0) {
        arg0->unkC94 |= 0x201;
        arg0->unk32 = 0xFF;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unkE != 0) {
            func_00678E60(arg0, 0x2C, 0);
            return;
        }
        func_00678E60(arg0, 0x21, 0);
        break;
    case 1:
        arg0->unk54A &= 0xFFDF;
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->unkC94 &= ~0x2000;
            if (arg0->hp > 0) {
                func_00678180(arg0, 4, 1);
                return;
            }
            if (func_0067A830(arg0) != 0) {
                func_00678180(arg0, 4, 0xA);
                return;
            }
            func_00678180(arg0, 4, 0);
            return;
        }
        if ((arg0->unk10 != 0) && !(arg0->layers[0].unk0 < (f32)arg0->unk10)) {
            arg0->unk10 = 0;
            if (arg0->hp > 0) {
                arg0->hp -= 0x1F4;
                if (arg0->hp <= 0) {
                    arg0->hp = 1;
                }
            }
            func_0066BA50(arg0);
        }
        break;
    }
}


void F2_func_0067E100(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkE = 0x14;
    func_006050D0(arg0);
    if (arg0->act[3] != 0) {
        func_00678E60(arg0, 0x12, 0);
        return;
    }
    func_00679370(arg0, 0x12, 0);
}


void F2_func_0067E3C0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkE = 0x14;
    func_006050D0(arg0);
    if (arg0->act[3] != 0) {
        func_00678E60(arg0, 0x13, 0);
        return;
    }
    func_00679370(arg0, 0x13, 0);
}


void F2_func_0067FE80(void) {
}


void F2_func_0067FE90(void) {
}


void F2_func_00681470(Thing *arg0) {
    u8 temp_v0_2;

    u8 temp_v0_3;

    arg0->unk54A = 5;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->visible = 0;
        if (F2_D_0048FE74 & 0x400) {
            arg0->act[2] += 1;
            arg0->visible = 1;
            arg0->unkC2B = 0x11;
            FIELD((D_0071A05A + (arg0->set * 0x60)), u8, 0) = arg0->unkC2B;
            func_00678E60(arg0, 0x1E, 0);
            return;
        }
        break;
    case 1:
        arg0->act[2]++;
        arg0->unkE = 0xF;
        arg0->unkC = 0;
    case 2:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
            arg0->unkE = 0x8A;
            func_00678E60(arg0, 0x21, 0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->unkC += 1;
            if (arg0->unkC & 1) {
                func_00678E60(arg0, 0x1F, 0);
                return;
            }
            func_00678E60(arg0, 0x1E, 0);
        }
        break;
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            func_00678E60(arg0, 0x12, 0);
            return;
        }
        if ((arg0->unkE != 0) && !(arg0->layers[0].unk0 < (f32)arg0->unkE)) {
            arg0->unkE = 0;
            func_0066BA50(arg0);
        }
        break;
    case 4:
        temp_v0_2 = arg0->color[0];
        if ((s32)temp_v0_2 < 8) {
            arg0->color[0] = 0;
            arg0->act[2] += 1;
            arg0->visible = 0;
            func_0067A880(arg0);
        } else {
            arg0->color[0] = temp_v0_2 - 8;
        }
        temp_v0_3 = arg0->color[0];
        arg0->color[2] = temp_v0_3;
        arg0->color[1] = temp_v0_3;
        arg0->color[3] = temp_v0_3;
        func_0055C030(arg0, 0.0f);
        break;
    case 5:
        arg0->visible = 0;
        break;
    }
}


void F2_func_006825F0(Thing *arg0) {
    u8 frame[0x70];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f20;

    u8 *temp_v0_2;

    arg0->unk54A = 5;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    arg0->unkBA5 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        func_00679370(arg0, 0xE, 0);
        break;
    case 1:
        func_0055C030(arg0, 0.0f);
        arg0->act[2] += 1;
        arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
        arg0->unkC = func_001ADEF0(1) & 0xFF;
        arg0->unk10 = arg0->unkC;
        break;
    case 2:
        func_0055C030(arg0, 0.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
        }
        break;
    case 3:
        FIELD((frame + 0x50), s64, 0) = (s64)FIELD(F2_D_00726C78, s64, 0);
        FIELD((frame + 0x50), f32, 8) = (f32)FIELD(F2_D_00726C78, f32, 8);
        arg0->unk10--;
        if (((s16)(arg0->unk10)) <= 0) {
            arg0->unk10 = arg0->unkC & 0xFFF;
            FIELD((frame + 0x40), s64, 0) = (s64)FIELD((frame + 0x50), s64, 0);
            FIELD((frame + 0x40), f32, 8) = (f32)FIELD((frame + 0x50), f32, 8);
            func_00191590((f32 *)(frame + 0x40), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x40)));
            func_005AD2D0((f32 *)(frame + 0x40), &arg0->unkC);
        }
        arg0->unkC94 |= 0x40;
        if (arg0->unkB9C != 1) {
            func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, arg0->unkD55);
        }
        func_00604000(arg0, 0xFA0);
        func_0055C030(arg0, 0.0f);
        if (arg0->unkC94 & 0x800) {
            var_f20 = 100.0f;
            if (100.0f < 150.0f) {
                var_f20 = 150.0f;
            }
            temp_v0_2 = arg0->target;
            temp_f2 = FIELD(temp_v0_2, f32, 0x38) - arg0->pos[0];
            temp_f0 = FIELD(temp_v0_2, f32, 0x40) - arg0->pos[2];
            if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= var_f20) {
                arg0->act[2] += 1;
                func_0067A500(arg0, 0);
                arg0->unkD0 = 36.0f;
                arg0->unkCC = F2_D_00249304;
                func_001B79B0(arg0, 8, 0);
                FIELD(&v.x, f32, 0) = arg0->pos[0];
                FIELD(&v.x, f32, 4) = (f32)arg0->pos[1];
                FIELD(&v.x, f32, 8) = (f32)arg0->pos[2];
                v.y += 200.0f;
                v.y = func_005E5B40(&v.x, (frame + 0x6F), 0xFF);
                F2_func_005B3E80(&v.x);
            }
        }
        break;
    case 4:
        arg0->pos[1] += arg0->unkD0;
        arg0->unkD0 += arg0->unkCC;
        if (arg0->unkD0 <= 0.0f) {
            if (!(arg0->unk170 < arg0->pos[1])) {
                arg0->pos[1] = arg0->unk170;
            }
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->pos[1] = arg0->unk170;
            arg0->unkBA5 = 0;
            func_00678180(arg0, 4, 0xC);
        }
        break;
    }
}


void F2_func_006829C0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_00678E60(arg0, 0, 0);
        func_0055C4E0(arg0);
        arg0->unkE = 0;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (D_003063E0.pressed & 0x100) {
            arg0->unkE = arg0->unkE ^ 1;
            if (((s16)(arg0->unkE)) == 0) {
                F2_func_00688410(arg0);
                func_00679370(arg0, 2, 0);
                func_00679370(arg0, 0, 0);
            }
        }
        if (arg0->unkE != 0) {
            F2_func_00688440(arg0, 1);
        }
        break;
    }
}


void F2_func_00682B30(Thing *arg0) {
    arg0->unk54A = 4;
    arg0->unkC82 = 1;
    if (func_00679E60(arg0, (s16)((s16)((arg0->unkAC8 - arg0->rot[1]))), 0x800) != 0) {
        arg0->act[2] += 1;
    }
    F2_func_00615DB0((u8 *) arg0, arg0->unkD48, F2_D_007267C8, 5.0f);
    func_0055C030(arg0, 1.0f);
}


void F2_func_00682D90(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->act[2] += 1;
    arg0->unkD7A = 1;
    arg0->unkE = (s16)(0x78 / (s32)D_0023BF7C);
    func_00678E60(arg0, 3, 0);
    func_0055C4E0(arg0);
    func_00683590(arg0, arg0->unkAD0);
}


void F2_func_00682EE0(Thing *arg0) {
    arg0->unk54A = 0xE;
    arg0->act[2] += 1;
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_00682F30(Thing *arg0) {
    s32 temp_v0;

    u8 var_v1;

    arg0->unk54A = 0xE;
    func_0055C030(arg0, 1.0f);
    temp_v0 = func_00551C20((s32)arg0->unkAD0);
    if (temp_v0 != 5) {
        if (temp_v0 != 4) {
            var_v1 = 3;
            switch (temp_v0) {
            case 1:
                var_v1 = 3;
            case 6:
                goto block_8;
            }
        } else {
            var_v1 = arg0->act[2] + 1;
block_8:
            arg0->act[2] = var_v1;
        }
    }
}


void F2_func_00682FC0(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->act[2] += 1;
    arg0->unkD7A = 1;
    arg0->unkE = 0x1E;
    func_00540260(arg0, arg0->unkABB);
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_006830A0(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x32, 0);
}


void F2_func_00683670(Thing *arg0) {
    u8 frame[0x30];


    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (((s16)(arg0->unkE)) <= 0) {
        if (func_005519C0((arg0->unkAD0 + 0x10) & 0xFF, (frame + 0x2F), (frame + 0x2E), (frame + 0x2D)) == 0) {
            func_00678180(arg0, 7, 2);
            return;
        }
        if (FIELD(frame, u8, 0x2F) == 0) {
            func_00677260(arg0);
            return;
        }
        func_00679D70(arg0, FIELD(frame, u8, 0x2E), (arg0->unkAD0 + 0x10) & 0xFF);
    }
}


void F2_func_00683780(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkE = (s16)(0x78 / (s32)D_0023BF7C);
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_00683CE0(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_00683D20(u8 *arg0) {
    switch (func_00551C20((s32)FIELD((D_0071A054 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0))) {
    case 1:
    case 6:
        FIELD(arg0, s8, 0xA) = 0xB;
        break;
    case 4:
        FIELD(arg0, s8, 0xA) = 5;
    case 5:
        break;
    }
}


void F2_func_00683DB0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unkD7A = 1;
    arg0->unkE = 0x1E;
    func_00540260(arg0, arg0->unkABB);
    func_00678E60(arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_00683E10(Thing *arg0) {
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (((s16)(arg0->unkE)) <= 0) {
        arg0->act[2] = 0xB;
    }
}


void F2_func_00683E60(Thing *arg0) {
    arg0->act[2] += 1;
    func_00678E60(arg0, 0x32, 0);
}


void F2_func_00684070(Thing *arg0) {
    arg0->unkC82 = 1;
    if (arg0->unk520 == 0x34) {
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            func_00678E60(arg0, 0, 0);
        }
    } else {
        func_0055C030(arg0, 1.0f);
    }
    switch (func_00551C20((s32)FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0))) {
    case 1:
    case 6:
        arg0->act[2] = 0xB;
        break;
    case 2:
    case 3:
    case 4:
        arg0->act[2] = 7;
        break;
    }
}


void F2_func_00684220(Thing *arg0) {
    u8 frame[0x40];


    if (arg0->layers[0].unk0 <= 74.0f) {
        FIELD(frame, s32, 0x34) = 0;
        FIELD(frame, f32, 0x30) = 0.0f;
        FIELD(frame, f32, 0x38) = F2_D_00726D10[arg0->unkC];
        func_00191590((f32 *)(frame + 0x30), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
        arg0->pos[0] += FIELD(frame, f32, 0x30);
        arg0->pos[2] += FIELD(frame, f32, 0x38);
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        arg0->parts[0x21] |= 1;
        func_00678180(arg0, 1, 1);
        return;
    }
    if (!(arg0->layers[0].unk0 < 76.0f)) {
        arg0->unk32 = 0;
        arg0->unkC94 &= ~0x201;
    }
}


void F2_func_00684350(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 0xF;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    ((s16 (*)(u8 *)) F2_D_00249DE8[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_006844B0(Thing *arg0) {
    arg0->unk54A = 0xC;
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (((s16)(arg0->unkE)) <= 0) {
        func_00678180(arg0, 1, 1);
    }
}


void F2_func_00684680(Thing *arg0) {
    s32 temp_v1;

    arg0->unk54A = 0xD;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unkC94 |= 8;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        func_005AF010(arg0, 3);
        func_00679370(arg0, 3, 0);
        func_0055C4E0(arg0);
        temp_v1 = arg0->set * 0x60;
        FIELD((D_0071A06E + temp_v1), s16, 0) = (s16)((s32)FIELD((D_0071A071 + temp_v1), u8, 0) % 8);
        arg0->unkE = F2_D_00726D80[FIELD((D_0071A06E + (arg0->set * 0x60)), s16, 0)];
        func_0067A880(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            func_00676B70(arg0);
        }
        break;
    }
}


void F2_func_006854E0(Thing *arg0) {
    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 != NULL) {
        arg0->unkBE8[0] = arg0->act[0];
        arg0->unkBE8[1] = arg0->act[1];
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        if ((func_00679F30(arg0) != 0) && (func_00603640(arg0, temp_s0, 0x10000, 150.0f, arg0->unkD55) != 0)) {
            func_00678180(arg0, 2, 0xC);
            return;
        }
        if (temp_s0 != NULL) {
            if (FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) >= 0xFA0) {
                F2_func_00615C30((u8 *)temp_s0 + 0x38, (u8 *) arg0->pos, 150.0f);
                arg0->act[0] = 1;
                arg0->act[1] = 4;
            } else {
                goto block_8;
            }
        } else {
block_8:
            arg0->act[0] = 1;
            arg0->act[1] = 0;
        }
        func_006782F0(arg0);
        func_0067A370(arg0, 0);
    }
}


void func_0066C600(Thing *t) {
    s32 temp_a1;

    t->unk54A = 0xD;
    t->unkC82 = 1;
    temp_a1 = t->unkC94;
    t->unkC94 = temp_a1 & ~0x2000;
    ((s16 (*)(Thing *, s32)) F2_D_00726B58[t->act[2]])(t, temp_a1);
}


void func_0066E160(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x12, 0);
        } else {
            func_00679370(t, 0x12, 0);
        }
        func_0055C4E0(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
            return;
        }
        break;
    case 1:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if ((func_0060EF30(t) != 0) && (t->unkE < 0)) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            func_00678180(t, 4, 1);
        } else {
            t->unkC--;
            if (((s16)(t->unkC)) < 0) {
                t->act[2] = 2;
            }
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (((s8)(func_0055C030(t, 1.0f))) == 1) {
            t->act[2] = 1;
            t->unkC = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C);
        }
        if ((func_0060EF30(t) != 0) && (t->unkE < 0)) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            func_00678180(t, 4, 1);
        }
        break;
    case 3:
        if (func_0060EF30(t) != 0) {
            if (D_00386310[t->set] == 0xFF) {
                FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
                t->hp = FIELD((D_0071A04E + (t->set * 0x60)), s16, 0);
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 1;
                t->act[2] = 0;
                func_006782F0(t);
                func_0067A370(t, 3);
            }
        }
        func_0055C030(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x12, 0);
        t->unkBA3 = 2;
        func_00679960(t, 0, 1);
        t->unkD45 = 2;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = func_00603260(t, t->unkC2A);
        t->unkC = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C);
        func_00678E60(t, 0x12, 0);
        t->unkBA3 = 2;
        func_00679960(t, 0, 1);
        t->unkD45 = 2;
        break;
    }
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "leech.h"
#include "thanatos.h"
#include "thing.h"
void func_00551590(u8 how, u8 id, void *o);

extern Vec3 D_006DAF18;
extern Vec3 F2_D_0071D9C0;
extern Vec4f **D_006F4CD8[];
extern Vec4f *F2_D_00249CC4[];
extern f32 D_00239E34;
extern f32 D_00239E3C;
extern f32 D_00239E98;
extern f32 D_00239E9C;
extern f32 D_006DB8A0[2][3];
extern f32 D_006F4DC8[];
extern f32 D_0070EE70[][3];
extern f32 D_0070EED0[][3];
extern f32 D_0070EF30[][3];
extern f32 F2_D_0024928C;
extern s16 D_0023BB98;
extern s16 D_0023BECC;
extern s16 D_00470928[];
extern s16 D_0070EE50[];
extern s16 D_0070EE60[];
extern s16 F2_D_0071CFD0[];
extern s32 D_0023BEC0;
extern s32 D_0023BEC4;
extern s32 D_006DBBA0[];
extern s32 D_006DBBC0[];
extern s32 D_0070E6D0[];
extern s32 F2_D_00249B04;
extern s32 F2_D_00249B08;
extern s32 F2_D_00249CC8;
extern s32 F2_D_00249CCC;
extern s32 F2_D_0071CE80[];
extern s32 F2_D_0071CEB0[];
extern s8 D_0023ABE8[8];
extern s8 D_0023ABF0[8];
extern s8 D_0023BEC8;
extern s8 D_0023BED0[];
extern u8 D_00239E70[];
extern u8 D_0023AB40[8];
extern u8 D_0023AB4C[4];
extern u8 D_0023ABA0[8];
extern u8 D_0023ABA8[8];
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern u8 D_006DBC98[];
extern u8 D_0070E750[];
extern u8 D_0070EF90[];
extern u8 D_0071A04C[];
extern u8 D_0071A04E[];
extern u8 D_0071A050[][0x60];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_00249B28[];
extern u8 F2_D_00249B38[];
extern u8 F2_D_00249B40[];
extern u8 F2_D_00249C20[8];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD50[];
extern u8 F2_D_0071CE58[];
extern u8 F2_D_0071CE68[];
extern u8 F2_D_0071CF30[];
extern u8 F2_D_0071CF40[];
extern u8 F2_D_0071CFA0[];
extern u8 F2_D_0071CFB0[];
extern u8 F2_D_0071D948[];
extern void *D_006DB890[];
void F2_func_005B0640(s32 a0, s32 a1, f32 f0);
f32 func_00191950(u32 a);
s16 func_005E7280(void *s, f32 *push);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s16 func_005F3570(Thing *t, const f32 *at);
s16 func_00603990(Thing *t, u8 *o);
s32 F2_func_005E9250(Thing *arg0);
s32 F2_func_005E9660(u8 *arg0);
s32 F2_func_005E9800(Thing *arg0);
s32 F2_func_005E9A70(u8 *arg0);
s32 F2_func_005E9AC0(u8 *arg0);
s32 F2_func_005E9B10(u8 *arg0);
s32 F2_func_005E9FC0(Thing *arg0);
s32 F2_func_005F0250(u8 *arg0);
s32 F2_func_005F54D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4);
s32 F2_func_005FCD30(Thing *arg0);
s32 F2_func_00615DB0(s32 a0, s32 a1, s32 a2, f32 f0);
f32 func_003400C0(u16);
f32 func_00340100(u16);
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
void func_00540260(void *, u8);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 kind, s32 skip);
s32 func_005519C0(u8, void *, void *, void *);
s32 func_00551C20(s32);
void func_00576820(void *, u8, u8, s16);
s8 func_005CD370(void *, s8, s8);
s32 func_005E31F0(Thing *t);
s32 func_005E3590(Thing *t);
s32 func_005E3790(Thing *t);
s32 func_005E3810(Thing *t);
s32 func_005E3850(Thing *t);
s32 func_005E43C0(Thing *t);
s32 func_005E55D0(void *s, const f32 *n, const f32 *p, f32 *out);
s32 func_005E57F0(const f32 *p, const f32 *v, const f32 *n);
void func_005E5AF0(void *, void *, s32);
s32 func_005E6200(void *, void *, s16, void *, void *);
s32 func_005E6370(u32 kind);
s32 func_005E6A90(void *s, void *t, f32 *hit, f32 *n);
s32 func_005E9EE0(f32 *p, void *c, f32 *out, f32 r);
s32 func_005F00B0(Thing *t);
s32 func_005F1D90(Thing *t);
s16 func_006033A0(u8);
s32 func_00603640(void *, void *, s32, f32);
void func_006037B0(void *, void *, void *);
u8 func_00679E60(void *, s16, s16);
void func_00679ED0(void *, void *, s16);
void func_00683590(void *, u8);
s8 * func_006A1ED0(void *);
void func_006A1FE0(void *, void *);
s32 F2_func_005EB980(u8 *arg0, s32 arg1);
s8 func_005E8180(void *s, f32 *out, s8 k);
u8 func_005797A0(Thing *t, s8 i);
u8 func_005F2C80(Thing *t, f32 speed);
void *memset(void *p, s32 c, u32 n);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_005E7CA0(Thing *arg0);
void F2_func_005E7D40(Thing *arg0);
void F2_func_005E7DB0(Thing *arg0);
void F2_func_005E7E20(Thing *arg0);
void F2_func_005E7E80(Thing *arg0);
void F2_func_005E7F20(u8 *arg0);
void F2_func_005E7FA0(Thing *arg0);
void F2_func_005E8020(Thing *arg0);
void F2_func_005E8310(Thing *arg0);
void F2_func_005E8990(Thing *arg0);
void F2_func_005E8AD0(Thing *arg0);
void F2_func_005E8BC0(Thing *arg0);
void F2_func_005E8CB0(Thing *arg0);
void F2_func_005E8D90(Thing *arg0);
void F2_func_005E8E70(Thing *arg0);
void F2_func_005E8EF0(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E9140(u8 *arg0);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void F2_func_005E96C0(Thing *arg0);
void F2_func_005E9730(Thing *arg0, s32 arg1, u8 arg2);
void F2_func_005E9BF0(u8 *arg0);
void F2_func_005E9C10(u8 *arg0);
void F2_func_005E9C40(u8 *arg0, s32 arg1);
void F2_func_005E9D30(u8 *arg0, u8 *arg1);
void F2_func_005EA0B0(u8 *arg0);
void F2_func_005EA0C0(u8 *arg0);
void F2_func_005EA0E0(Thing *arg0);
void F2_func_005EA340(Thing *arg0);
void F2_func_005EA630(Thing *arg0);
void F2_func_005EA690(Thing *arg0);
void F2_func_005EBA00(Thing *arg0);
void F2_func_005EBB50(Thing *arg0);
void F2_func_005EBCA0(Thing *arg0);
void F2_func_005EC2E0(Thing *arg0);
void F2_func_005EC680(Thing *arg0);
void F2_func_005ED090(Thing *arg0);
void F2_func_005EE6E0(Thing *arg0);
void F2_func_005EE9A0(Thing *arg0);
void F2_func_005EEB80(Thing *arg0);
void F2_func_005EF370(Thing *arg0);
void F2_func_005EFCD0(Thing *arg0);
void F2_func_005F0D60(DrawObjFull *arg0, s32 arg1, f32 fparg0);
void F2_func_005F1950(Thing *arg0, s32 arg1);
void F2_func_005F19D0(Thing *arg0);
void F2_func_005F1A50(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005F1D50(void);
void F2_func_005F6260(s32 arg0, DrawObjFull *arg1, f32 fparg0);
void F2_func_005FB5D0(Thing *arg0);
void F2_func_005FBA20(Thing *arg0);
void F2_func_005FBE80(void);
void F2_func_005FBE90(void);
void F2_func_005FBEA0(void);
void F2_func_005FBEB0(void);
void F2_func_005FF790(u8 *arg0);
void F2_func_00615C90(s32 a0);
void func_0018FB70(f32 a, f32 *m);
void func_00190E00(f32 *out, const f32 *m);
void func_001918A0(f32 *dst, const f32 *src);
void func_003408A0(Vec3 *out, Vec3 *v);
void func_0054DF70(void *k);
void func_0055C450(Thing *t, u8 part, void *p);
void func_00577CA0(Thing *t, u8 motion);
void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
void func_005DEA50(Thing *t);
void func_005DEB60(Thing *t);
void func_005DECE0(Thing *t);
void func_005DEDE0(Thing *t);
void func_005DF030(Thing *t);
void func_005DF240(Thing *t);
void func_005DF2E0(Thing *t);
void func_005DF5A0(Thing *t);
void func_005E0110(Thing *arg0);
void func_005E02B0(Thing *t);
void func_005E0B50(Thing *t);
void func_005E0F00(Thing *t);
void func_005E0FD0(Thing *t);
void func_005E1470(Thing *t);
void func_005E15A0(Thing *arg0);
void func_005E1670(Thing *t);
void func_005E17A0(Thing *arg0);
void func_005E1870(Thing *t);
void func_005E1FD0(Thing *t);
void func_005E3620(Thing *t);
void func_005E36D0(Thing *t);
void func_005E3900(Thing *t);
void func_005E3980(Thing *t);
void func_005E39E0(Thing *t);
void func_005E3A90(Thing *t);
void func_005E3AF0(Thing *t, s32 look);
void func_005E3ED0(Thing *t, s32 motion);
void func_005E3FB0(Thing *t, s32 motion);
void func_005E4000(Thing *t);
void func_005E41A0(Thing *t, u8 act, u8 step);
void func_005E4210(Thing *t, const f32 *to, s16 step);
void func_005E47A0(Thing *t);
void func_005E8410(const f32 *v, f32 *acc);
void func_005E9390(DrawObjFull *o);
void func_005E9600(DrawObjFull *o, u8 n);
void func_005E9CF0(void *bones, void *face, u8 n);
void func_005E9DA0(void *c, void *out);
void func_005EA470(DrawObjFull *o);
void func_005EAF10(Thing *t);
void func_005EB300(Thing *t);
void func_005EB680(Thing *t);
void func_005EB8B0(Thing *t);
void func_005ECFA0(Thing *t);
void func_005EDCC0(Thing *t);
void func_005EDE80(Thing *t);
void func_005EE070(Thing *t);
void func_005EEC80(Thing *t);
void func_005EEF00(Thing *t);
void func_005EF2B0(Thing *t);
void func_005EFCC0(Thing *t);
void func_005EFDD0(Thing *t);
void func_005F02B0(Thing *t);
void func_005F0440(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F0900(Thing *t);
void func_005F0EF0(Thing *t);
void func_005F10B0(Thing *t);
void func_005F11F0(Thing *t);
void func_005F15A0(Thing *t);
void func_005F22D0(Thing *t);
void func_005F23E0(Thing *t);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F28F0(Thing *t, const f32 *to);
void func_005F2D30(Thing *t);
void func_005F2F30(Thing *t);
void func_005F3060(Thing *t);

void F2_func_005E7CA0(Thing *arg0) {
    s32 temp_v0;

    u8 var_v1;

    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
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


void F2_func_005E7D40(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->act[2] += 1;
    arg0->unkE = 0x1E;
    func_00540260(arg0, arg0->unkABB);
    F2_func_005E94F0((DrawObjFull *) arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_005E7DB0(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (arg0->unkE <= 0) {
        arg0->act[2] = 3;
    }
}


void F2_func_005E7E20(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->act[2] += 1;
    F2_func_005E94F0((DrawObjFull *) arg0, 0, 0);
    func_0055C4E0(arg0);
}


void F2_func_005E7E80(Thing *arg0) {
    s32 temp_v0;

    u8 var_v1;

    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    func_0055C030(arg0, 1.0f);
    temp_v0 = func_00551C20((s32)arg0->unkAD0);
    var_v1 = 0xB;
    switch (temp_v0) {
    case 5:
        break;
    default:
        var_v1 = 3;
        if (temp_v0 != 1) {
            var_v1 = 0xB;
        } else {
block_6:;
        }
    case 4:
        arg0->act[2] = var_v1;
        break;
    case 6:
        var_v1 = 3;
        goto block_6;
        break;
    }
}


void F2_func_005E7F20(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 5;
    FIELD(arg0, s8, 0xC9E) = 1;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    FIELD(arg0, u8, 0xA) += 1;
    FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) & 0xFE);
    F2_func_005E94F0((DrawObjFull *) arg0, 5, 0);
    F2_func_00615DB0((s32)arg0, (s32)((u8 *)(u8 *)arg0 + 0xABC), (s32)F2_D_0071CD50, 5.0f);
}


void F2_func_005E7FA0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    arg0->unkC94 |= 0x201;
    if ((s8)func_0055C030(arg0, 1.0f) > 0) {
        arg0->act[2] = 9;
    }
    F2_func_00615DB0((s32)arg0, (s32)arg0->unkABC, (s32)F2_D_0071CD50, 5.0f);
}


void F2_func_005E8990(Thing *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x200;
    arg0->unkBA5 = 0;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        func_00551590(2, (FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0) - 0x10) & 0xFF, arg0);
        arg0->rot[1] = (s16)arg0->unkAC8;
        *(Vec3 *)arg0->pos = *(Vec3 *)arg0->unkABC;
        arg0->unkE = 0x28;
        F2_func_005E94F0((DrawObjFull *) arg0, 1, 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_005E90D0((u8 *)arg0, 1, 0);
        }
        break;
    }
}


void F2_func_005E8AD0(Thing *arg0) {
    s32 temp_a3;

    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    if (arg0->act[2] != 0) {
        return;
    }
    arg0->act[2]++;
    arg0->unkBA3 = 0;
    arg0->visible = 0;
    temp_a3 = arg0->set * 0x60;
    FIELD((D_0071A054 + temp_a3), u8, 0) = FIELD((D_0071A073 + temp_a3), u8, 0);
    F2_func_005E94F0((DrawObjFull *) arg0, 0, 0);
    func_0055C4E0(arg0);
    arg0->unkC2B = 0;
    func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
    func_00576690(arg0, 0x1E);
    F2_func_00615C90((s32)arg0);
    arg0->act[0] = 7;
    arg0->act[1] = 2;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
}


void F2_func_005E8BC0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->unkE = 0x28;
        F2_func_005E94F0((DrawObjFull *) arg0, 1, 0);
        func_0055C4E0(arg0);
        arg0->unkC2B = 0;
        func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
        func_00576690(arg0, 0x1E);
        F2_func_00615C90((s32)arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_005E8D90(arg0);
        }
        break;
    }
}


void F2_func_005E8CB0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        F2_func_005E94F0((DrawObjFull *) arg0, 0xD, 0);
        arg0->unkC2B = 0;
        func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
        func_00576690(arg0, 0x1E);
        F2_func_00615C90((s32)arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005E8D90(arg0);
        }
        break;
    }
}


void F2_func_005E8D90(Thing *arg0) {
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    if (func_0060EF30(arg0) == 0) {
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        F2_func_005E9140((u8 *)arg0);
        return;
    }
    if (arg0->unkB9A != 0) {
        if (!(func_001ADEF0(1) & 0xFFFF & 3)) {
            arg0->unkBA0 = 5;
        } else {
            goto block_6;
        }
    } else {
block_6:
        if (func_001ADEF0(1) & 0xFFFF & 3) {
            arg0->unkBA0 = 1;
        } else {
            arg0->unkBA0 = 0;
        }
    }
    arg0->act[0] = 1;
    arg0->act[1] = arg0->unkBA0;
    F2_func_005E9140((u8 *)arg0);
    arg0->unkC36 = 1;
}


void F2_func_005E8E70(Thing *arg0) {
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    if (func_0060EF30(arg0) == 0) {
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        F2_func_005E9140((u8 *)arg0);
        return;
    }
    arg0->act[0] = 1;
    arg0->act[1] = 3;
    F2_func_005E9140((u8 *)arg0);
    arg0->unkC36 = 1;
}


void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_005E9140(arg0);
    FIELD(arg0, s8, 0xC54) = ((arg1 & 0xFF) == 0xA) ? 0x20 : 1;
}


void F2_func_005E9140(u8 *arg0) {
    s16 var_v1;

    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    switch (FIELD(arg0, u8, 8)) {
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 1:
            FIELD(arg0, s16, 0xE) = (s16)(((func_001ADEF0(1) & 0xFFFF & 3) * 0x1E) + 0x3C);
            break;
        case 2:
            FIELD(arg0, s16, 0xE) = (s16)(((func_001ADEF0(1) & 0xFFFF & 1) * 0x1E) + 0x1E);
            break;
        case 6:
            var_v1 = FIELD(arg0, s16, 0x9A);
block_16:
            FIELD(arg0, s16, 0xC) = var_v1;
        case 3:
        case 4:
        case 5:
            break;
        }
        break;
    case 2:
        if (FIELD(arg0, u8, 9) != 0) {
            return;
        }
        var_v1 = func_001ADEF0(1) & 0xFFFF & 1;
        goto block_16;
        break;
    }
}


s32 F2_func_005E9250(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 var_s0;

    u8 temp_v0_2;

    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    if (temp_v0 != NULL) {
        arg0->unkB1F = (u8)((u32)(((((s16)func_00346C50(arg0->pos, temp_v0->unk38) - arg0->rot[1]) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
    } else {
        arg0->unkB1F = 0;
    }
    D_006F74F0[arg0->pad140[1]](arg0, 0x2D);
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_s0 = func_0060F0C0(arg0, temp_v0, 0x3E8) & 0xFF;
    if (var_s0 == 2) {
        var_s0 = 0;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        if (arg0->pad140[0] == 0) {
            if ((var_s0 & 0xFF) == 1) {
                arg0->act[0] = 3;
                arg0->act[1] = 1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->parts[0x21] |= 1;
            } else {
                func_005777B0(F2_D_00249B28, &arg0->padCD0[8]);
            }
        } else {
            arg0->parts[0x21] |= 1;
            F2_func_005E9660((u8 *)arg0);
        }
        break;
    case 3:
        if (F2_func_005E9A70((u8 *)arg0) != 0) {
            F2_func_005E9660((u8 *)arg0);
        } else {
            func_005777B0(F2_D_00249B28, &arg0->padCD0[8]);
        }
        break;
    case 4:
        func_005777B0(F2_D_00249B28, &arg0->padCD0[8]);
        break;
    default:
        if (arg0->pad140[0] == 0) {
            if ((var_s0 & 0xFF) == 1) {
                arg0->act[0] = 3;
                arg0->act[1] = 1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
            } else {
                func_005777B0(F2_D_00249B28, &arg0->padCD0[8]);
            }
        } else {
            F2_func_005E9660((u8 *)arg0);
        }
        break;
    }
    if ((var_s0 & 0xFF) == 1) {
        func_00577CA0(arg0, ((F2_func_005E9AC0((u8 *)arg0) == 0) ? 5 : 4) & 0xFF);
        if (arg0->unk4 == 1) {
            if (arg0->unkBAC[0] != 0) {
                func_005403E0((s32)arg0->unkBAC[0], 1);
            }
        }
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    return 1;
}


void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2) {
    f32 var_f0;

    f32 var_f13;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f13 = 10.0f * var_f0;
    if (arg0->unk520 != arg1) {
        switch (arg0->act[0]) {
        case 0:
            var_f13 = 0.0f;
            break;
        case 5:
            if ((arg0->act[1] == 3) && (arg1 == 0xD)) {
                var_f13 = 0.0f;
            }
            break;
        case 2:
            if ((arg0->act[1] == 2) && (arg1 == 4)) {
                var_f13 = 0.0f;
            }
            break;
        case 0xA:
            var_f13 = 0.0f;
            break;
        case 7:
            if (((arg0->act[1] == 2) || (arg0->act[1] == 3)) && (arg0->act[2] == 0)) {
                var_f13 = 0.0f;
            }
            break;
        }
        if ((s8)arg2 != 1) {
            F2_func_0057CB50(arg0, (s16)(arg1), 0.0f, var_f13);
            return;
        }
        func_00578250((Thing *) arg0, (s16)(s16)arg1, 1, 0.0f, var_f13);
        return;
    }
    func_0055C030((Thing *) arg0, 1.0f);
}


s32 F2_func_005E9660(u8 *arg0) {
    FIELD(arg0, s8, 8) = 3;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    switch (FIELD(arg0, u8, 0x140)) {
    case 0:
        FIELD(arg0, s8, 9) = 0;
        break;
    case 1:
    case 2:
        FIELD(arg0, s8, 9) = 1;
        break;
    }
    return 0;
}


void F2_func_005E96C0(Thing *arg0) {
    if (FIELD(arg0, s16, 0xD18) != 0) {
        func_0055C450(arg0, arg0->pushB.unk2[5], &arg0->pushA.unk2[6]);
    }
    if (FIELD(arg0, s16, 0xD2A) != 0) {
        func_0055C450(arg0, arg0->unkD1C[7], &arg0->pushB.unk2[6]);
    }
    if ((s8)arg0->unkD1C[9] == 0) {
        FIELD(arg0, s16, 0xD18) = 0;
        FIELD(arg0, s16, 0xD2A) = 0;
    }
}


void F2_func_005E9730(Thing *arg0, s32 arg1, u8 arg2) {
    f32 sp40[0x10];         /* (what is known: its address is handed on) */

    s8 *temp_v0;

    temp_v0 = (s8 *)func_006A1ED0(&D_0071A030[arg0->set]);
    if (temp_v0 != NULL) {
        func_006A1FE0(&D_0071A030[arg0->set], temp_v0);
    }
    func_005CD370(sp40, (s8)(s8)arg1, FIELD(arg0, s8, 0x1E2));
    func_00576820(arg0, arg2, 0x23, (s16)(s16)(func_001ADEF0(1) & 0xFFFF & 7));
    F2_func_005E90D0((u8 *)arg0, 5, 1);
}


s32 F2_func_005E9A70(u8 *arg0) {
    if (FIELD(arg0, u8, 8) != 3) {
        return 0;
    }
    switch (FIELD(arg0, u8, 9)) {
    case 1:
    default:
        return 0;
    case 0:
        return (s32)FIELD(arg0, u8, 0x140) > 0;
    }
}


s32 F2_func_005E9AC0(u8 *arg0) {
    if (FIELD(arg0, s16, 0x540) > 0) {
        return 0;
    }
    return *D_0071A074[FIELD(arg0, u8, 0xBB0)] == 1;
}


s32 F2_func_005E9B10(u8 *arg0) {
    f32 temp_f0;
    s32 var_v0;

    u8 temp_v1;

    var_v0 = 0;
    if (FIELD(arg0, u8, 0xCDA) != 1) {
        return var_v0;
    }
    temp_v1 = FIELD(arg0, u8, 0xCDB);
    if (temp_v1 >= 6) {
        return var_v0;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
    func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
    FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
    if (temp_f0 < 500.0f) {
        if (!(temp_f0 <= 100.0f)) {
            if (!(temp_f0 <= 200.0f)) {
                goto block_9;
            }
            FIELD(arg0, s8, 0xCE2) = 0;
            var_v0 = 1;
            return var_v0;
        }
        return 0;
    }
    return 0;
    if (!(temp_f0 <= 100.0f)) {
        if (!(temp_f0 <= 200.0f)) {
            goto block_9;
        }
        FIELD(arg0, s8, 0xCE2) = 0;
        var_v0 = 1;
        return var_v0;
    }
    return 0;
    if (!(temp_f0 <= 200.0f)) {
        goto block_9;
    }
    FIELD(arg0, s8, 0xCE2) = 0;
    var_v0 = 1;
    return var_v0;
block_9:
    FIELD(arg0, s8, 0xCE2) = 1;
    var_v0 = 1;
    return var_v0;
}


void F2_func_005E9BF0(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 8;
    FIELD(arg0, s8, 0xA) = 0;
}


void F2_func_005E9C10(u8 *arg0) {
    s16 temp_v1;

    FIELD(arg0, s8, 0xD40) = 0;
    temp_v1 = 0 & 0xFF;
    FIELD(arg0, s16, 0xD4A) = temp_v1;
    FIELD(arg0, s16, 0xD48) = temp_v1;
    FIELD(arg0, s16, 0xD46) = temp_v1;
    FIELD(arg0, s16, 0xD56) = temp_v1;
    FIELD(arg0, s16, 0xD54) = temp_v1;
    FIELD(arg0, s16, 0xD52) = temp_v1;
    FIELD(arg0, s16, 0xD50) = temp_v1;
    FIELD(arg0, s16, 0xD4E) = temp_v1;
    FIELD(arg0, s16, 0xD4C) = temp_v1;
}


void F2_func_005E9C40(u8 *arg0, s32 arg1) {
    u8 frame[0x20];
    s16 temp_v0;

    s32 var_v0;

    if (arg1 != 0) {
        if ((FIELD(arg0, s32, 0x24) == 0) || !(FIELD(arg0, f32, 0xBEC) < 2000.0f) || (temp_v0 = FIELD(arg0, s16, 0xBF4), ((temp_v0 < 0x6000) == 0)) || (var_v0 = 1, ((temp_v0 < -0x5FFF) != 0))) {
            FIELD(arg0, u8, 0xD40) = 0;
            goto block_7;
        }
    } else {
block_7:
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        FIELD(arg0, s16, 0xD52) = 0x1200;
        FIELD(arg0, s16, 0xD4C) = 0x1200;
        FIELD(arg0, s16, 0xD54) = (s16)FIELD(arg0, s16, 0xBF4);
        FIELD(arg0, s16, 0xD56) = 0;
    } else {
        FIELD(arg0, s16, 0xD52) = 0x1200;
        FIELD(arg0, s16, 0xD4C) = 0x1200;
        FIELD(arg0, s16, 0xD54) = 0;
        FIELD(arg0, s16, 0xD56) = 0;
        FIELD(arg0, u8, 0xD40) = 0;
    }
    if (FIELD(arg0, u8, 0xD40) == 0) {
        FIELD(arg0, s16, 0xD44) = 8;
        FIELD(arg0, u8, 0xD40) = 1;
    }
    FIELD(frame, s16, 0x18) = FIELD(arg0, s16, 0xD52);
    FIELD(frame, s16, 0x1A) = FIELD(arg0, s16, 0xD54);
    FIELD(frame, s16, 0x1C) = FIELD(arg0, s16, 0xD56);
    F2_func_005E9D30(arg0, (frame + 0x18));
}


void F2_func_005E9D30(u8 *arg0, u8 *arg1) {
    f32 sp20[0x10];         /* (what is known: its address is handed on) */
    u8 *temp_s0;

    u8 *temp_v0;

    if (FIELD(arg1, s16, 0) >= 0x3000) {
        FIELD(arg1, s16, 0) = 0x2FFF;
    }
    if (FIELD(arg1, s16, 0) < -0x2FFF) {
        FIELD(arg1, s16, 0) = -0x2FFF;
    }
    if (FIELD(arg1, s16, 2) >= 0x3000) {
        FIELD(arg1, s16, 2) = 0x2FFF;
    }
    if (FIELD(arg1, s16, 2) < -0x2FFF) {
        FIELD(arg1, s16, 2) = -0x2FFF;
    }
    if (FIELD(arg1, s16, 4) >= 0x3000) {
        FIELD(arg1, s16, 4) = 0x2FFF;
    }
    if (FIELD(arg1, s16, 4) < -0x2FFF) {
        FIELD(arg1, s16, 4) = -0x2FFF;
    }
    if (FIELD(arg0, s16, 0xD44) <= 0) {
        FIELD(arg0, s16, 0xD44) = 4;
    }
    FIELD(arg0, s16, 0xD46) = (s16)((s32)(FIELD(arg1, s16, 0) - FIELD(arg0, s16, 0xD4C)) / (s16)FIELD(arg0, s16, 0xD44));
    FIELD(arg0, s16, 0xD48) = (s16)((s32)(FIELD(arg1, s16, 2) - FIELD(arg0, s16, 0xD4E)) / (s16)FIELD(arg0, s16, 0xD44));
    FIELD(arg0, s16, 0xD4A) = (s16)((s32)(FIELD(arg1, s16, 4) - FIELD(arg0, s16, 0xD50)) / (s16)FIELD(arg0, s16, 0xD44));
    FIELD(arg0, s16, 0xD44) -= 1;
    FIELD(arg0, s16, 0xD4C) += FIELD(arg0, s16, 0xD46);
    FIELD(arg0, s16, 0xD4E) += FIELD(arg0, s16, 0xD48);
    FIELD(arg0, s16, 0xD50) += FIELD(arg0, s16, 0xD4A);
    FIELD(arg1, s16, 0) = (s16)FIELD(arg0, s16, 0xD4C);
    FIELD(arg1, s16, 2) = (s16)FIELD(arg0, s16, 0xD4E);
    FIELD(arg1, s16, 4) = (s16)FIELD(arg0, s16, 0xD50);
    temp_v0 = FIELD(arg0, u8 *, 0x34);
    temp_s0 = (u8 *)temp_v0 + 0x820;
    FIELD(arg1, s16, 0) = (s16)(FIELD(arg1, s16, 0) + (s16)((s16)(((s64)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_v0, u8 *, 0x874), f32, 0x110)) / F2_D_0024928C)) & 0xFFFF))));
    FIELD(arg1, s16, 2) = (s16)(FIELD(arg1, s16, 2) + (s16)((s16)(((s64)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_v0, u8 *, 0x874), f32, 0x114)) / F2_D_0024928C)) & 0xFFFF))));
    FIELD(arg1, s16, 4) = (s16)(FIELD(arg1, s16, 4) + (s16)((s16)(((s64)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_v0, u8 *, 0x874), f32, 0x118)) / F2_D_0024928C)) & 0xFFFF))));
    func_00340310(FIELD(arg1, s16, 0), FIELD(arg1, s16, 2), FIELD(arg1, s16, 4), (f32 *)(FIELD(temp_v0, u8 *, 0x874) + 0x40));
    func_00190E00(sp20, (const f32 *)(FIELD(temp_s0, s32, 0x2C) + 0x40));
    func_00190DB0((f32 *)(FIELD(temp_s0, s32, 0x54) + 0x40), sp20);
}


s32 F2_func_005E9FC0(Thing *arg0) {
    u8 frame[0x60];
    f32 *var_v1;
    s32 var_v0;

    u8 *temp_a0;

    var_v1 = (f32 *)(frame + 0x20);
    temp_a0 = arg0->target;
    var_v0 = 0xC;
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (f32 *)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    if (temp_a0 != NULL) {
        if ((FIELD(temp_a0, s32, 0xBB8) & 0x800) && (arg0->unkBD4 <= 150.0f)) {
            FIELD(frame, s32, 0x34) = 0x42DC0000;
            FIELD(frame, s32, 0x38) = 0x42F00000;
            FIELD(frame, f32, 0x30) = 0.0f;
            if (func_005E6200(arg0, (f32 *)(frame + 0x30), (s16)(s16)func_00346C50(arg0->pos, (const f32 *)((u8 *)temp_a0 + 0x38)), (f32 *)(frame + 0x50), (f32 *)(frame + 0x40)) == 2) {
                arg0->unk9A = func_00346C50((const f32 *)(frame + 0x40), (const f32 *)(frame + 0x20));
                F2_func_005E90D0((u8 *)arg0, 1, 6);
                return 1;
            }
        }

        return 0;
    }
    return 0;
}


void F2_func_005EA0B0(u8 *arg0) {
    FIELD(arg0, s16, 0xD58) = 0;
}


void F2_func_005EA0C0(u8 *arg0) {
    s16 temp_v1;

    temp_v1 = FIELD(arg0, s16, 0xD58);
    if (temp_v1 > 0) {
        FIELD(arg0, s16, 0xD58) = (s16)(temp_v1 - 1);
    }
}


void F2_func_005EA340(Thing *arg0) {
    Vec4f *temp_a2;

    s32 temp_a1;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    arg0->unkBA5 = 1;
    arg0->padC2D_ = 0;
    arg0->unkC94 |= 0x201;
    arg0->unkC9A = -1;
    arg0->unkC9B = 0xFF;
    arg0->unk1A8 = (u8 *) F2_D_00249B04;
    arg0->unk1D8 = (u8 *) F2_D_00249B08;
    temp_a2 = **D_006F4CD8;
    *(Vec3 *)arg0->unkC70.v = *(Vec3 *)temp_a2->v;
    arg0->unkC70.v[3] = temp_a2->v[3];
    *(Vec3 *)arg0->unk1AC.v = *(Vec3 *)arg0->unkC70.v;
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    *(Vec3 *)arg0->unk1BC.v = *(Vec3 *)arg0->unk1AC.v;
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk552 = 0x18;
    arg0->unk551 = 0xD;
    func_005E3A90(arg0);
    FIELD(D_0023BEC0, s8, 0x10) = 0;
    FIELD(D_0023BEC0, s8, 0x24) = 0;
    FIELD(D_0023BEC0, s8, 0x71) = 3;
    FIELD(D_0023BEC0, s8, 0x83) = 0xC;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    temp_a1 = arg0->set * 0x60;
    if (D_00306590.unk1C != FIELD((D_0071A052 + temp_a1), u8, 0)) {
        arg0->act[0] = 5;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 0;
        arg0->parts[1] = 0;
        arg0->unkCA0 = -1;
        arg0->unkCA1 = 0xFF;
        return;
    }
    if (FIELD((D_0071A075 + temp_a1), u8, 0) & 3) {
        func_005E3ED0(arg0, (s32)F2_D_00249B38[arg0->unkB9E]);
        arg0->act[0] = 4;
        arg0->act[1] = arg0->unkB9E;
        arg0->act[2] = 3;
        arg0->act[3] = 0;
        arg0->hp = 0;
        arg0->parts[1] = 0;
        arg0->unkCA0 = -1;
        arg0->unkCA1 = 0xFF;
        return;
    }
    if (arg0->unkC2B != 0) {
        func_005E3ED0(arg0, (s32)F2_D_00249B40[arg0->unkC2B & 0xFF]);
        arg0->act[0] = 5;
        arg0->act[1] = arg0->unkC2B;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 0;
        if (arg0->unkC2B != 2) {
            arg0->parts[1] = 0;
            arg0->unkCA0 = -1;
            arg0->unkCA1 = 0xFF;
        }
        arg0->unkC82 = 1;
        return;
    }
    func_005E3ED0(arg0, 0);
    arg0->unkBA3 = 0;
    arg0->act[0] = 1;
    arg0->act[1] = 0;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    arg0->parts[1] = 0;
    arg0->unkCA0 = -1;
    arg0->unkCA1 = 0xFF;
    arg0->unkBA5 = 0;
    func_005E4000(arg0);
    arg0->unkC36 = 1;
}


void F2_func_005EA630(Thing *arg0) {
    arg0->padC2D_ = 1;
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x18);
    ((s16 (*)(Thing *)) F2_D_0071CEB0[arg0->act[1]])(arg0);
}


void F2_func_005EA690(Thing *arg0) {
    arg0->unkBA5 = 0;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkE = func_00603480();
        func_005E3ED0(arg0, !(func_001ADEF0(1) & 0xFFFF & 1) ? 0x18 : 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_005DEA50(arg0);
        func_005AD890(arg0, (s8 *) &arg0->unkC38);
        break;
    }
}


void func_005DF2E0(Thing *t) {
    u8 frame[0x30];
    f32 temp_f0;
    u8 *temp_v0;
    u8 *temp_v0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2] += 1;
            t->unkCC = 20.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 20.0f * func_00340100(t->rot[1]);
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkBA5 = 1;
        temp_v0 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        if (t->layers[0].unk0 < 30.0f) {
            t->unk32 = 0xFF;
        }
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2] += 1;
        }
        break;
    case 3:
        t->unkBA5 = 1;
        temp_v0_2 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        temp_f0 = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
        if (!(temp_f0 < t->pos[1])) {
            t->act[2] += 1;
            t->pos[1] = temp_f0;
            t->unkBA5 = 0;
            func_005E3FB0(t, 5);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005E39E0(t);
        }
        break;
    }
}


void func_005DF5A0(Thing *t) {
    u8 frame[0x30];
    f32 temp_f0;
    u8 *temp_v0;
    u8 *temp_v0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005E3ED0(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2] += 1;
            t->unkCC = -(20.0f * func_003400C0(t->rot[1]));
            t->unkD0 = 32.0f;
            t->unkD4 = -(20.0f * func_00340100(t->rot[1]));
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkBA5 = 1;
        temp_v0 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        if (t->layers[0].unk0 < 30.0f) {
            t->unk32 = 0xFF;
        }
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2] += 1;
        }
        break;
    case 3:
        t->unkBA5 = 1;
        temp_v0_2 = FIELD(*D_006F4CD8, u8 *, 4);
        t->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        t->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        t->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        t->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        *(Vec3 *)t->unk1AC.v = *(Vec3 *)t->unkC70.v;
        t->unk1AC.v[3] = t->unkC70.v[3];
        *(Vec3 *)t->unk1BC.v = *(Vec3 *)t->unk1AC.v;
        t->unk1BC.v[3] = t->unk1AC.v[3];
        func_0055C030(t, 1.0f);
        func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) &t->unkCC));
        t->unkD0 += D_00239E3C;
        temp_f0 = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
        if (!(temp_f0 < t->pos[1])) {
            t->act[2] += 1;
            t->pos[1] = temp_f0;
            t->unkBA5 = 0;
            func_005E3FB0(t, 5);
        }
        break;
    case 4:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            func_005E39E0(t);
        }
        break;
    }
}


s32 F2_func_005EB980(u8 *arg0, s32 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    return (s16)(((s16)func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(arg1 + 0x38)) - FIELD(arg0, s16, 0x92)));
}


void F2_func_005EBA00(Thing *arg0) {
    f32 temp_f1;
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((u8)arg0->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)arg0, (s32)arg0->target) + arg0->rot[1];
        } else {
            var_v0 = arg0->unkBD8 + arg0->rot[1];
        }
        arg0->unk10 = var_v0;
        func_005E3ED0(arg0, 0x12);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 6.0f)) {
            if ((temp_f1 <= 15.0f) && (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xC00) != 0)) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E41A0(arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005EBB50(Thing *arg0) {
    f32 temp_f1;
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((u8)arg0->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)arg0, (s32)arg0->target) + arg0->rot[1];
        } else {
            var_v0 = arg0->unkBD8 + arg0->rot[1];
        }
        arg0->unk10 = var_v0;
        func_005E3ED0(arg0, 0x13);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 8.0f)) {
            if ((temp_f1 <= 22.0f) && (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xC00) != 0)) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E41A0(arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005EBCA0(Thing *arg0) {
    f32 temp_f1;
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((u8)arg0->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)arg0, (s32)arg0->target) + arg0->rot[1];
        } else {
            var_v0 = arg0->unkBD8 + arg0->rot[1];
        }
        arg0->unk10 = var_v0;
        func_005E3ED0(arg0, 0x14);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 154.0f)) {
            if ((temp_f1 <= 172.0f) && (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xC00) != 0)) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E41A0(arg0, 1, 2);
        }
        break;
    }
}


void func_005E0110(Thing *arg0) {
    f32 temp_f1;
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((u8)arg0->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)arg0, (s32)arg0->target) + arg0->rot[1];
        } else {
            var_v0 = arg0->unkBD8 + arg0->rot[1];
        }
        arg0->unk10 = var_v0;
        func_005E3ED0(arg0, 0x15);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 28.0f)) {
            if ((temp_f1 <= 68.0f) && (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xC00) != 0)) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E3FB0(arg0, 0);
            arg0->rot[1] += 0x5000;
            func_005E39E0(arg0);
        }
        break;
    }
}


void F2_func_005EC2E0(Thing *arg0) {
    f32 temp_f1;
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((u8)arg0->unkC25 == 2) {
            var_v0 = (s16)F2_func_005EB980((u8 *)arg0, (s32)arg0->target) + arg0->rot[1];
        } else {
            var_v0 = arg0->unkBD8 + arg0->rot[1];
        }
        arg0->unk10 = var_v0;
        func_005E3ED0(arg0, 0x1F);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 20.0f)) {
            if ((temp_f1 <= 36.0f) && (func_00679E60(arg0, (s16)(s16)(arg0->unk10 - arg0->rot[1]), 0xC00) != 0)) {
                arg0->act[2] += 1;
            }
        }
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E41A0(arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005EC680(Thing *arg0) {
    u8 frame[0x70];
    f32 temp_f1;
    f32 temp_f20;
    s32 temp_a0_2;
    s32 var_a0;
    s32 var_s2;
    s32 var_v1;

    s32 var_v1_2;

    if (arg0->hp <= 0) {
        arg0->unkC94 |= 0x201;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk10 = (s16)arg0->unkB1F;
        func_005E3ED0(arg0, (arg0->unkB1F == 0) ? 0xC : 0xD);
        break;
    case 1:
        temp_f20 = arg0->layers[0].unk0;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp <= 0) {
                arg0->act[2] += 1;
                if (arg0->unk10 != 0) {
                    func_005E3ED0(arg0, 0x22);
                    return;
                }
                func_005E3ED0(arg0, 0x21);
                return;
            }
            if (arg0->unk10 != 0) {
                func_005E41A0(arg0, 4, 3);
                return;
            }
            func_005E41A0(arg0, 4, 1);
            return;
        }
        FIELD(frame, u128, 0x60) = FIELD(F2_D_0071CF30, u128, 0);
        if (arg0->unk10 != 0) {
            var_v1 = 1;
            var_a0 = 1;
        } else {
            var_v1 = 0;
            var_a0 = 2;
        }
        var_s2 = 0;
loop_24:
        temp_a0_2 = var_s2 & 0xFFFF;
        if (temp_a0_2 < (var_a0 & 0xFFFF)) {
            temp_f1 = FIELD((((temp_a0_2 + (((var_v1 & 0xFFFF) * 2) & 0xFFFF)) * 4) + (s32)frame), f32, 0x60);
            var_v1_2 = var_s2 + 1;
            if (!(temp_f1 <= temp_f20)) {
                if (temp_f1 <= arg0->layers[0].unk0) {
                    F2_func_005B0640((s32)arg0, 3, 5.0f);
                }
                var_v1_2 = var_s2 + 1;
            }
            var_s2 = var_v1_2 & 0xFFFF;
            goto loop_24;
        }
        if ((arg0->unk174 == 1) && !(arg0->layers[0].unk0 <= 30.0f)) {
            F2_func_005F1A50((u8 *)arg0, (s8)((arg0->unk10 & 1)), 0);
        }
        break;
    case 2:
        arg0->unk54A = 4;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->unk10 != 0) {
                if (*D_0071A074[arg0->set] == 1) {
                    func_005E41A0(arg0, 4, 4);
                    return;
                }
                func_005E41A0(arg0, 4, 2);
                return;
            }
            if (*D_0071A074[arg0->set] == 1) {
                func_005E41A0(arg0, 4, 4);
                return;
            }
            func_005E41A0(arg0, 4, 0);
        }
        break;
    }
}


void F2_func_005ED090(Thing *arg0) {
    u8 frame[0x80];
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    s32 temp_a0_2;
    s32 var_a0;
    s32 var_s0;
    s32 var_s2;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_v1;
    u8 var_v0;
    u8 *temp_v0;

    u8 *temp_v0_2;

    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0:
        temp_v0 = FIELD(*D_006F4CD8, u8 *, 4);
        arg0->unkC70.v[0] = FIELD(temp_v0, f32, 0);
        arg0->unkC70.v[1] = FIELD(temp_v0, f32, 4);
        arg0->unkC70.v[2] = FIELD(temp_v0, f32, 8);
        arg0->unkC70.v[3] = FIELD(temp_v0, f32, 0xC);
        *(Vec3 *)arg0->unk1AC.v = *(Vec3 *)arg0->unkC70.v;
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        *(Vec3 *)arg0->unk1BC.v = *(Vec3 *)arg0->unk1AC.v;
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
        arg0->act[2] += 1;
        temp_v1 = (s16)(func_00603990(arg0, (u8 *) arg0->unk11C));
        if (arg0->unkB1F != 0) {
            var_s0 = 0xD;
            arg0->rot[1] = (s16)temp_v1 ^ 0x8000;
            arg0->unkD4 = 5.0f;
            var_v0 = 1;
            arg0->unkE = 0x2A;
            arg0->unk10 = 1;
        } else {
            arg0->rot[1] = (s16)temp_v1;
            arg0->unkD4 = -5.0f;
            arg0->unkE = 0x24;
            var_v0 = 2;
            arg0->unk10 = 0;
            var_s0 = 0xC;
        }
        arg0->unkBA3 = var_v0;
        arg0->unkD0 = 0.0f;
        arg0->unkCC = 0.0f;
        func_00191590(&arg0->unkCC, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
        arg0->unkD0 = 12.0f;
        func_005E3ED0(arg0, var_s0);
        break;
    case 1:
        temp_v0_2 = FIELD(*D_006F4CD8, u8 *, 4);
        arg0->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        arg0->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        arg0->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        arg0->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        *(Vec3 *)arg0->unk1AC.v = *(Vec3 *)arg0->unkC70.v;
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        *(Vec3 *)arg0->unk1BC.v = *(Vec3 *)arg0->unk1AC.v;
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
        if (arg0->layers[0].unk0 < (f32)arg0->unkE) {
            func_0055C030(arg0, 1.0f);
        }
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        arg0->unkD0 += D_00239E3C;
        temp_f0 = func_005E5B40(arg0->pos, (frame + 0x7F), 0xFF);
        if (!(temp_f0 < arg0->pos[1])) {
            arg0->act[2] += 1;
            arg0->unkBA5 = 0;
            arg0->pos[1] = temp_f0;
        }
        break;
    case 2:
        temp_f20 = arg0->layers[0].unk0;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                if (arg0->unk10 != 0) {
                    func_005E41A0(arg0, 4, 3);
                    return;
                }
                func_005E41A0(arg0, 4, 1);
                return;
            }
            arg0->act[2] += 1;
            if (arg0->unk10 != 0) {
                func_005E3ED0(arg0, 0x22);
                return;
            }
            func_005E3ED0(arg0, 0x21);
            return;
        }
        FIELD(frame, u128, 0x60) = FIELD(F2_D_0071CF40, u128, 0);
        if (arg0->unk10 != 0) {
            var_v1 = 1;
            var_a0 = 1;
        } else {
            var_v1 = 0;
            var_a0 = 2;
        }
        var_s2 = 0;
loop_30:
        temp_a0_2 = var_s2 & 0xFFFF;
        if (temp_a0_2 < (var_a0 & 0xFFFF)) {
            temp_f1 = FIELD((((temp_a0_2 + (((var_v1 & 0xFFFF) * 2) & 0xFFFF)) * 4) + (s32)frame), f32, 0x60);
            var_v1_2 = var_s2 + 1;
            if (!(temp_f1 <= temp_f20)) {
                if (temp_f1 <= arg0->layers[0].unk0) {
                    F2_func_005B0640((s32)arg0, 3, 5.0f);
                }
                var_v1_2 = var_s2 + 1;
            }
            var_s2 = var_v1_2 & 0xFFFF;
            goto loop_30;
        }
        if ((arg0->unk174 == 1) && !(arg0->layers[0].unk0 <= 30.0f)) {
            F2_func_005F1A50((u8 *)arg0, (s8)((arg0->unk10 & 1)), 0);
        }
        break;
    case 3:
        arg0->unk54A = 4;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                func_005E41A0(arg0, 4, 4);
                return;
            }
            if (arg0->unkBA3 == 1) {
                func_005E41A0(arg0, 4, 2);
                return;
            }
            func_005E41A0(arg0, 4, 0);
        }
        break;
    }
}


void func_005E1470(Thing *t) {
    s32 temp_a3;

    t->unkC94 |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        if (t->unkC == 0) {
            func_005E3ED0(t, 0xF);
        } else {
            func_005E3FB0(t, 0xF);
        }
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            t->hp = FIELD((D_0071A04E + (t->set * 0x60)), s16, 0);
            temp_a3 = t->set * 0x60;
            FIELD((D_0071A04C + temp_a3), s16, 0) = FIELD((D_0071A04E + temp_a3), s16, 0);
            func_005E41A0(t, 4, 1);
        }
        break;
    case 3:
        t->act[2] = 1;
        func_005E3ED0(t, 0xF);
        t->unkBA3 = 2;
        F2_func_005F1A50((u8 *)t, 0, 1);
        t->unk174 = 1;
        break;
    }
}


void func_005E15A0(Thing *arg0) {
    arg0->unkC94 |= 1;
    arg0->unk54A = 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkBA3 = 2;
        D_00386310[arg0->set] = 0xFF;
        arg0->unkC2E = 0;
        if (arg0->unkC == 0) {
            func_005E3ED0(arg0, 0xF);
        } else {
            func_005E3FB0(arg0, 0xF);
        }
        func_005E3ED0(arg0, 0x10);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkBA3 = 0;
            func_005E41A0(arg0, 1, 0);
            return;
        }
        if ((arg0->unk174 == 1) && !(arg0->layers[0].unk0 <= 56.0f)) {
            F2_func_005F1D50();
        }
        break;
    }
}


void func_005E1670(Thing *t) {
    s32 temp_a3;

    t->unkC94 |= 1;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        if (t->unkC == 0) {
            func_005E3ED0(t, 0xE);
        } else {
            func_005E3FB0(t, 0xE);
        }
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (D_00386310[t->set] == 0xFF) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            t->hp = FIELD((D_0071A04E + (t->set * 0x60)), s16, 0);
            temp_a3 = t->set * 0x60;
            FIELD((D_0071A04C + temp_a3), s16, 0) = FIELD((D_0071A04E + temp_a3), s16, 0);
            func_005E41A0(t, 4, 3);
        }
        break;
    case 3:
        t->act[2] = 1;
        func_005E3ED0(t, 0xE);
        t->unkBA3 = 1;
        F2_func_005F1A50((u8 *)t, 1, 1);
        t->unk174 = 1;
        break;
    }
}


void func_005E17A0(Thing *arg0) {
    arg0->unkC94 |= 1;
    arg0->unk54A = 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkBA3 = 1;
        D_00386310[arg0->set] = 0xFF;
        arg0->unkC2E = 0;
        if (arg0->unkC == 0) {
            func_005E3ED0(arg0, 0xE);
        } else {
            func_005E3FB0(arg0, 0xE);
        }
        func_005E3ED0(arg0, 0x11);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkBA3 = 0;
            func_005E41A0(arg0, 1, 0);
            return;
        }
        if ((arg0->unk174 == 1) && !(arg0->layers[0].unk0 <= 56.0f)) {
            F2_func_005F1D50();
        }
        break;
    }
}


void F2_func_005EE6E0(Thing *arg0) {
    u8 temp_v0;

    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        F2_func_005F0D60((DrawObjFull *) arg0, 4, 22.0f);
        break;
    case 1:
        arg0->unkC82 = 1;
        arg0->visible = 0;
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] += 1;
            arg0->unkE = (s16)((s32)((s16)(s64)FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0) * 0x3C) / (s32)D_0023BF7C);
            arg0->visible = 1;
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        arg0->unkC82 = 1;
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[2] += 1;
            arg0->unkCC = FIELD(F2_D_0071CE68, f32, 0);
            arg0->unkD0 = FIELD(F2_D_0071CE68, f32, 4);
            arg0->unkD4 = FIELD(F2_D_0071CE68, f32, 8);
            func_00191590(&arg0->unkCC, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
            temp_v0 = FIELD(arg0, u8, 0xC59);
            if (!(D_0048AD90[(s32)temp_v0 >> 5] & (1 << (temp_v0 & 0x1F)))) {
                func_005403E0((s32)arg0->unkBAC[5], 1);
            }
            F2_func_005F1950(arg0, 1);
            return;
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    case 4:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        arg0->unkD0 += D_00239E3C;
        if ((arg0->unk174 != 0xFF) && !(arg0->unk170 < arg0->pos[1])) {
            arg0->act[2] += 1;
            arg0->pos[1] = arg0->unk170;
            arg0->unkBA5 = 0;
            func_005E3FB0(arg0, 5);
        }
        break;
    case 5:
        arg0->unkBA5 = 0;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_005E3900(arg0);
        }
        break;
    }
}


void F2_func_005EE9A0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->unkC82 = 1;
        func_005E3ED0(arg0, 0x20);
        break;
    case 1:
        arg0->unkC82 = 1;
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] += 1;
            arg0->unkE = (s16)((s32)((s16)(s64)FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0) * 0x3C) / (s32)D_0023BF7C);
            F2_func_005F1950(arg0, 1);
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        arg0->unkC82 = 1;
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[2] += 1;
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 3:
        arg0->unkC94 &= ~8;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkBA5 = 0;
            func_005E3900(arg0);
        }
        break;
    }
}


void F2_func_005EEB80(Thing *arg0) {
    Vec3 v;
    f32 sp40[0x10];         /* (what is known: its address is handed on) */
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_a2;
    u8 temp_s0;

    u8 temp_s0_2;

    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unkBA5 = 0;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->visible = 1;
        func_005E3FB0(arg0, 0);
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        temp_s0 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        func_00551590(1, temp_s0, arg0);
        arg0->rot[1] = (s16)arg0->unkAC8;
        FIELD(sp40, s64, 0) = (s64)FIELD(F2_D_0071CFA0, s64, 0);
        FIELD(sp40, f32, 8) = (f32)FIELD(F2_D_0071CFA0, f32, 8);
        func_00191590(sp40, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)sp40);
        *(Vec3 *)arg0->pos = *(Vec3 *)arg0->unkABC;
        if (arg0->unkAB8 != 0) {
            if (arg0->unkAB9 != 0x28) {
                if ((arg0->unkAB9 != 0x27) && (arg0->unkAB9 != 6) && (arg0->unkAB9 != 5) && (arg0->unkAB9 != 4) && (arg0->unkAB9 != 2) && (arg0->unkAB9 != 3) && (arg0->unkAB9 != 1)) {
                    if ((arg0->unkAB9 != 0x29) && (arg0->unkAB9 != 0x1A)) {
                        if (arg0->unkAB9 != 7) {
                            if (arg0->unkAB9 != 0) {
                                return;
                            }
                        } else {
                            arg0->act[2] = 0xB;
                            return;
                        }
                    } else {
                        temp_v0 = func_00551C20(temp_s0 & 0xFF);
                        if (temp_v0 != 4) {
                            if (temp_v0 != 5) {
                                if (temp_v0 != 6) {
                                    if (temp_v0 != 1) {
                                        arg0->act[2] = 7;
                                        return;
                                    }
                                    arg0->act[2] = 0xB;
                                    return;
                                }
                                arg0->act[2] = 0xB;
                                return;
                            }
                            arg0->act[2] = 3;
                            return;
                        }
                        arg0->act[2] = 5;
                        return;
                    }
                } else {
                    arg0->act[2] = 7;
                    return;
                }
            } else {
                arg0->act[2] = 7;
                return;
            }
        } else {
        default:;
        }
        break;
    case 1:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x32;
        func_005E3FB0(arg0, 1);
        func_0055C4E0(arg0);
        func_00683590(arg0, FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0));
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            func_005E3900(arg0);
        }
        break;
    case 3:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        break;
    case 4:
        temp_v0_2 = func_00551C20((s32)FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0));
        if (temp_v0_2 != 5) {
            if (temp_v0_2 != 4) {
                if (temp_v0_2 != 6) {
                    if (temp_v0_2 != 1) {
                        return;
                    }
                    arg0->act[2] = 0xB;
                    return;
                }
                arg0->act[2] = 0xB;
                return;
            }
            arg0->act[2] = 5;
        }
        break;
    case 5:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x1E;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        func_00540260(arg0, arg0->unkABB);
        break;
    case 6:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[2] = 0xB;
        }
        break;
    case 7:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 8:
        func_0055C030(arg0, 1.0f);
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        temp_s0_2 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        func_00551590(1, temp_s0_2, arg0);
        arg0->rot[1] = (s16)arg0->unkAC8;
        FIELD(sp40, s64, 0) = (s64)FIELD(F2_D_0071CFA0, s64, 0);
        FIELD(sp40, f32, 8) = (f32)FIELD(F2_D_0071CFA0, f32, 8);
        func_00191590(sp40, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)sp40);
        *(Vec3 *)arg0->pos = *(Vec3 *)arg0->unkABC;
        temp_v0_3 = func_00551C20(temp_s0_2 & 0xFF);
        if ((temp_v0_3 == 1) || (temp_v0_3 == 6)) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
            return;
        }
        if (arg0->unkAB8 != 0) {
            if (arg0->unkAB9 != 7) {
                return;
            }
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
        }
        break;
    case 9:
        if ((s8)func_0055C030(arg0, 1.0f) == 1) {
            arg0->act[2] += 1;
            arg0->unkE = 0x1E;
            func_005E3ED0(arg0, 0);
            func_0055C4E0(arg0);
        }
        break;
    case 0xA:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[2] = 0xB;
        }
        break;
    case 0xB:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0x13);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 0xC:
        if (arg0->layers[0].unk0 <= 56.0f) {
            FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071CFB0, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071CFB0, f32, 8);
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
            arg0->pos[0] += v.x;
            arg0->pos[2] += v.z;
        }
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E3900(arg0);
        }
        break;
    }
}


void F2_func_005EFCD0(Thing *arg0) {
    arg0->unk54A = 0xD;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->unkE = F2_D_0071CFD0[FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0) & 7];
        func_005E3FB0(arg0, 1);
        func_0055C4E0(arg0);
        F2_func_00615C90((s32)arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            func_005E3900(arg0);
        }
        break;
    }
}


s32 F2_func_005F0250(u8 *arg0) {
    s32 var_v0;

    u8 temp_v1;

    if (FIELD(arg0, u8, 8) != 3) {
        return 0;
    }
    temp_v1 = FIELD(arg0, u8, 9);
    if (temp_v1 != 1) {
        var_v0 = 0;
        if (temp_v1 != 0) {
            return 0;
        }
        if ((var_v0 & 0xFF) < (s32)FIELD(arg0, u8, 0x140)) {
            return 1;
        }
        return 0;
    }
    var_v0 = 1 & 0xFF;
    if ((var_v0 & 0xFF) < (s32)FIELD(arg0, u8, 0x140)) {
        return 1;
    }
    return 0;
}


void F2_func_005F0D60(DrawObjFull *arg0, s32 arg1, f32 fparg0) {
    f32 var_f13;

    var_f13 = 10.0f;
    if (arg0->unk520 != arg1) {
        if ((arg0->act[0] == 5) && (arg0->act[1] == 5) && (arg1 == 4)) {
            var_f13 = 0.0f;
        }
        F2_func_0057CB50(arg0, (s16)(arg1), fparg0, var_f13);
        return;
    }
    func_0055C030((Thing *) arg0, 1.0f);
}


void F2_func_005F1950(Thing *arg0, s32 arg1) {
    arg0->unkC2B = 0;
    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
    if (arg1 == 0) {
        func_00576690(arg0, 0x32);
        return;
    }
    func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
    func_00576690(arg0, 0x1E);
}


void F2_func_005F19D0(Thing *arg0) {
    if (FIELD(D_0023BEC0, s16, 0x60) != 0) {
        func_0055C450(arg0, FIELD(D_0023BEC0, u8, 0x71), (void *)(D_0023BEC0 + 0x60));
    }
    if (FIELD(D_0023BEC0, s16, 0x72) != 0) {
        func_0055C450(arg0, FIELD(D_0023BEC0, u8, 0x83), (void *)(D_0023BEC0 + 0x72));
    }
    if (arg0->unk174 != 1) {
        FIELD(D_0023BEC0, s16, 0x60) = 0;
        FIELD(D_0023BEC0, s16, 0x72) = 0;
    }
}


void F2_func_005F1D50(void) {
    s16 *var_a0;
    s16 *var_a0_2;
    s16 temp_v1;

    s16 temp_v1_2;

    temp_v1 = FIELD(D_0023BEC0, s16, 0x60);
    if (temp_v1 > 0) {
        FIELD(D_0023BEC0, s16, 0x60) = (s16)(temp_v1 - 0x200);
        var_a0 = (s16 *)(D_0023BEC0 + 0x60);
        if (FIELD(D_0023BEC0, s16, 0x60) < 0) {
            goto block_5;
        }
    } else if (temp_v1 < 0) {
        FIELD(D_0023BEC0, s16, 0x60) = (s16)(temp_v1 + 0x200);
        var_a0 = (s16 *)(D_0023BEC0 + 0x60);
        if (FIELD(D_0023BEC0, s16, 0x60) > 0) {
block_5:
            *var_a0 = 0;
        }
    }
    temp_v1_2 = FIELD(D_0023BEC0, s16, 0x72);
    if (temp_v1_2 > 0) {
        FIELD(D_0023BEC0, s16, 0x72) = (s16)(temp_v1_2 - 0x200);
        var_a0_2 = (s16 *)(D_0023BEC0 + 0x72);
        if (FIELD(D_0023BEC0, s16, 0x72) < 0) {
            goto block_11;
        }
    } else if (temp_v1_2 < 0) {
        FIELD(D_0023BEC0, s16, 0x72) = (s16)(temp_v1_2 + 0x200);
        var_a0_2 = (s16 *)(D_0023BEC0 + 0x72);
        if (FIELD(D_0023BEC0, s16, 0x72) > 0) {
block_11:
            *var_a0_2 = 0;
        }
    }
}


void F2_func_005F6260(s32 arg0, DrawObjFull *arg1, f32 fparg0) {
    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        F2_func_005B0640((s32)arg1, 5, D_00239E34);
    }
}


void F2_func_005FB5D0(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        func_005F2810(arg0, 0x2B, 0.0f);
        func_006050D0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                func_005F06E0(arg0, 4, 8);
                return;
            }
            arg0->act[2] += 1;
            func_005F2810(arg0, 0x2C, 0.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 2:
        if (*D_0071A074[arg0->set] != 2) {
            if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
                func_005F06E0(arg0, 4, 1);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        func_005F2810(arg0, 0x2C, 0.0f);
        func_0055C4E0(arg0);
        break;
    }
}


void F2_func_005FBA20(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        func_005F2810(arg0, 0x2F, 0.0f);
        func_006050D0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                func_005F06E0(arg0, 4, 8);
                return;
            }
            arg0->act[2] += 1;
            func_005F2810(arg0, 0x30, 0.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 2:
        if (*D_0071A074[arg0->set] != 2) {
            if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
                func_005F06E0(arg0, 4, 5);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        func_005F2810(arg0, 0x30, 0.0f);
        func_0055C4E0(arg0);
        break;
    }
}


void F2_func_005FBE80(void) {
}


void F2_func_005FBE90(void) {
}


void F2_func_005FBEA0(void) {
}


void F2_func_005FBEB0(void) {
}


s32 F2_func_005FCD30(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 var_v0;
    s64 temp_s0;
    s64 temp_s3;
    s64 var_s2;
    s8 *var_v0_2;
    s32 var_a1;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_s1;
    s32 var_v0_3;
    u8 *temp_v1_2;

    var_s2 = 0;
    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    D_006F74F0[arg0->pad140[1]](arg0, 0);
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
    temp_v1 = arg0->act[0];
    if (temp_v1 == 2) {
        arg0->parts[0x21] |= 1;
        if (arg0->act[1] == 3) {
            if ((s32) arg0->act[2] < 2) {
                temp_v1_2 = arg0->unkB24;
                if (temp_v1_2 != NULL) {
                    FIELD(temp_v1_2, s8, 0xB36) = 6;
                }
                func_00635610(arg0);
                return 0;
            }
            func_005777B0(F2_D_00249C20, &arg0->padCD0[8]);
            var_s2 = 1;
            goto block_61;
        }
        if ((arg0->unkBA3 != 0) && (temp_s3 != 0)) {
            arg0->act[0] = 3;
            var_v0_3 = arg0->unkBA3 + 2;
            goto block_60;
        }
        arg0->act[0] = 3;
        temp_v1_3 = arg0->pad140[0];
        var_v0_3 = 1;
        if (temp_v1_3 != 2) {
            if (temp_v1_3 != 1) {
                if (temp_v1_3 != 0) {

                } else {
                    arg0->act[1] = 0;
                }
            } else {
                goto block_60;
            }
        } else {
            var_v0_3 = arg0->unkBA3 + 2;
            goto block_60;
        }
        goto block_61;
    }
    if (temp_v1 == 3) {
        if ((arg0->unkBA3 != 0) && ((temp_v1_4 = arg0->act[1], (temp_v1_4 == 0)) || (temp_v1_4 == 1)) && (temp_s3 != 0)) {
            arg0->act[0] = 3;
            var_v0_3 = arg0->unkBA3 + 2;
            goto block_60;
        }
        if (arg0->act[1] == 4) {
            var_v0_3 = 5;
            arg0->act[0] = 3;
            goto block_60;
        }
        func_005777B0(F2_D_00249C20, &arg0->padCD0[8]);
        var_s2 = 1;
    } else if (temp_v1 == 4) {
        if (temp_s3 == 1) {
            temp_v1_5 = arg0->act[1];
            if ((temp_v1_5 == 1) || (temp_v1_5 == 5)) {
                arg0->act[0] = 3;
                var_v0_3 = arg0->unkBA3 + 2;
                goto block_60;
            }
            if (temp_v1_5 != 3) {
                if (temp_v1_5 == 7) {
                    goto block_43;
                }
                func_005777B0(F2_D_00249C20, &arg0->padCD0[8]);
                var_s2 = 1;
            } else {
block_43:
                arg0->act[0] = 4;
                var_v0_3 = arg0->act[1] - 1;
                goto block_60;
            }
        } else {
            func_005777B0(F2_D_00249C20, &arg0->padCD0[8]);
            var_s2 = 1;
        }
    } else {
        temp_v1_6 = arg0->act[1];
        if (temp_v1_6 == 0xC) {
            func_005777B0(F2_D_00249C20, &arg0->padCD0[8]);
            var_s2 = 1;
        } else {
            if ((arg0->unkBA3 != 0) && (temp_s3 != 0)) {
                arg0->act[0] = 3;
                var_v0_3 = arg0->unkBA3 + 2;
                goto block_60;
            }
            if (temp_v1_6 == 0xB) {
                var_v0_3 = 5;
                arg0->act[0] = 3;
                goto block_60;
            }
            arg0->act[0] = 3;
            temp_v1_7 = arg0->pad140[0];
            var_v0_3 = 1;
            if (temp_v1_7 != 2) {
                if (temp_v1_7 != 1) {
                    if (temp_v1_7 != 0) {

                    } else {
                        arg0->act[1] = 0;
                    }
                } else {
                    goto block_60;
                }
            } else {
                var_v0_3 = arg0->unkBA3 + 2;
block_60:
                arg0->act[1] = var_v0_3;
            }
        }
    }
block_61:
    temp_s0 = (s8)(var_s2);
    if (temp_s0 == 0) {
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    }
    if (temp_s3 != 1) {
        var_v0 = temp_s0 + 1;
        if (temp_s3 == 2) {
            if (D_00386310[arg0->set] != 0xFF) {
                goto block_66;
            }
            goto block_84;
        }
    } else {
block_66:
        temp_v1_8 = arg0->act[0];
        if (temp_v1_8 == 3) {
            temp_v1_9 = arg0->act[1];
            if (temp_v1_9 != 0) {
                if (temp_v1_9 == 1) {
                    goto block_70;
                }
                var_s1 = 3 & 0xFF;
                if (temp_s3 == 1) {
                    var_s1 = 2;
                }
            } else {
block_70:
                var_s1 = 7;
                if (temp_s3 == 1) {
                    goto block_82;
                }
            }
        } else if (temp_v1_8 == 4) {
            if ((s32) arg0->act[1] < 4) {
                var_s1 = 3 & 0xFF;
                if (temp_s3 == 1) {
                    var_s1 = 2;
                }
            } else {
                var_s1 = 7;
                if (temp_s3 == 1) {
block_82:
                    var_s1 = 6;
                }
            }
        }
        func_00577CA0(arg0, var_s1);
block_84:
        var_v0 = temp_s0 + 1;
    }
    return var_v0 & 0xFF;
}


void F2_func_005FF790(u8 *arg0) {
    if ((s32)D_00306590.unk1A >= 0x15) {
        if ((s32)D_00306590.unk1A >= 0x18) {
            return;
        }
        if (D_0048AD90[(s32)D_00306590.unk1C >> 5] & (1 << (D_00306590.unk1C & 0x1F))) {
            FIELD(arg0, s8, 1) = 0;
        }
    }
}


s32 func_005E6A90(void *s, void *t, f32 *hit, f32 *n) {
    u8 frame[0x130];
    Vec3 v2;
    Vec3 v;
    Vec3 *temp_a0;
    Vec3 *temp_a0_2;
    f32 *temp_a3_3;
    f32 *temp_a4;
    f32 *temp_a6;
    f32 *temp_v1;
    f32 *temp_v1_2;
    f32 *var_s4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 var_f20;
    s16 var_v1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s7;
    s32 var_s7_2;
    s32 var_v0;
    s32 var_v0_2;
    s64 var_s6;
    u8 *temp_a3;
    u8 *temp_a3_2;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a2;

    u8 *var_a2_2;

    func_00340410((f32 *)(frame + 0x110), (const f32 *)((u8 *)(u8 *)s + 0xC), (const f32 *)((u8 *)(u8 *)t + 4));
    var_v0_2 = 1;
    if (func_001917C0((const f32 *)(frame + 0x110), (const f32 *)((u8 *)(u8 *)t + 0x28)) <= 0.0f) {
        var_v0_2 = 0;
    }
    func_00340410((f32 *)(frame + 0x110), (f32 *) s, (const f32 *)((u8 *)(u8 *)t + 4));
    temp_f0 = func_001917C0((const f32 *)(frame + 0x110), (const f32 *)((u8 *)(u8 *)t + 0x28));
    var_s6 = 1;
    if (!(temp_f0 <= 0.0f)) {
        var_s6 = 0;
    }
    FIELD((frame + 0x100), f32, 0) = FIELD(s, f32, 0);
    FIELD((frame + 0x100), f32, 4) = (f32)FIELD(s, f32, 4);
    FIELD((frame + 0x100), f32, 8) = (f32)FIELD(s, f32, 8);
    if (func_00191A70(temp_f0) < FIELD(s, f32, 0x18)) {
        func_003405D0(temp_f0, &v2.x, (const f32 *)((u8 *)(u8 *)t + 0x28));
        func_00340410(&v2.x, (f32 *) s, &v2.x);
        goto block_9;
    }
    if (func_005E55D0(s, (const f32 *)((u8 *)(u8 *)t + 0x28), (const f32 *)((u8 *)(u8 *)t + 4), &v2.x) == 0) {
        return 0;
    }
    var_s6 = (s8)((var_s6 | 2));
block_9:
    if ((s8)((s8)((var_v0_2 ^ 1))) & 1) {
        return 0;
    }
    if (func_005E57F0(&v2.x, (const f32 *)((u8 *)(u8 *)t + 4), (const f32 *)((u8 *)(u8 *)t + 0x28)) != 0) {
        if (D_0023BECC >= 6) {
            return 0;
        }
        var_a0 = 7;
        temp_a3 = D_0070EF90 + (D_0023BECC * 0x38);
        var_a2 = t;
        var_a1 = temp_a3;
        do {
            var_a0 -= 1;
            temp_v0 = FIELD(var_a2, s32, 4);
            FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
            FIELD(var_a1, s32, 4) = temp_v0;
            var_a1 = (u8 *)((u8 *)var_a1 + 8);
        } while (var_a0 > 0);
        temp_a0 = (Vec3 *)((u8 *)temp_a3 + 0x28);
        func_003408A0(temp_a0, temp_a0);
        temp_a4 = D_0070EF30[D_0023BECC];
        temp_v1 = D_0070EED0[D_0023BECC];
        FIELD(temp_a4, f32, 0) = FIELD((frame + 0x100), f32, 0);
        temp_a4[1] = FIELD((frame + 0x100), f32, 4);
        temp_a4[2] = FIELD((frame + 0x100), f32, 8);
        D_0070EE60[D_0023BECC] = (s16)(s8)var_s6;
        FIELD(temp_v1, f32, 0) = FIELD(&v2.x, f32, 0);
        temp_v1[1] = FIELD(&v2.x, f32, 4);
        temp_v1[2] = FIELD(&v2.x, f32, 8);
        D_0070EE50[D_0023BECC] = 0;
        if (!((f32)0x2710 <= func_001916E0((f32 *) s, &v2.x))) {
            FIELD(hit, f32, 0) = FIELD(&v2.x, f32, 0);
            FIELD(hit, f32, 4) = (f32)FIELD(&v2.x, f32, 4);
            FIELD(hit, f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            FIELD(n, f32, 0) = FIELD(t, f32, 0x28);
            FIELD(n, f32, 4) = (f32)FIELD(t, f32, 0x2C);
            FIELD(n, f32, 8) = (f32)FIELD(t, f32, 0x30);
        }
        var_v0 = 1;
        var_v1 = D_0023BECC + 1;
        D_0023BECC = var_v1;
        
        return var_v0;
    }
    var_f20 = 8000.0f;
    var_s4 = (f32 *)(frame + 0xA0);
    D_0070EE50[D_0023BECC] = 1;
    FIELD(var_s4, f32, 0) = FIELD(t, f32, 4);
    FIELD(var_s4, f32, 4) = (f32)FIELD(t, f32, 8);
    FIELD(var_s4, f32, 8) = (f32)FIELD(t, f32, 0xC);
    FIELD((frame + 0xAC), f32, 0) = (f32)FIELD(t, f32, 0x10);
    FIELD((frame + 0xAC), f32, 4) = (f32)FIELD(t, f32, 0x14);
    FIELD((frame + 0xAC), f32, 8) = (f32)FIELD(t, f32, 0x18);
    FIELD((frame + 0xB8), f32, 0) = (f32)FIELD(t, f32, 0x1C);
    FIELD((frame + 0xB8), f32, 4) = (f32)FIELD(t, f32, 0x20);
    FIELD((frame + 0xB8), f32, 8) = (f32)FIELD(t, f32, 0x24);
    FIELD((frame + 0xC4), f32, 0) = (f32)FIELD(t, f32, 4);
    FIELD((frame + 0xC4), f32, 4) = (f32)FIELD(t, f32, 8);
    FIELD((frame + 0xC4), f32, 8) = (f32)FIELD(t, f32, 0xC);
    v.x = v2.x;
    v.y = v2.y;
    v.z = v2.z;
    if (!((s8)var_s6 & 2)) {
        var_s7 = 0;
loop_37:
        if (var_s7 >= 3) {
            goto block_57;
        }
        var_s3 = 0;
        func_00340410((f32 *)(frame + 0x110), (f32 *) s, var_s4);
        func_00340410((f32 *)(frame + 0x100), (const f32 *)((u8 *)var_s4 + 0xC), var_s4);
        func_00191750((f32 *)(frame + 0x100));
        if (func_001917C0((const f32 *)(frame + 0x110), (const f32 *)(frame + 0x100)) < 0.0f) {
            var_s3 = 1;
        }
        func_00340410((f32 *)(frame + 0x110), (f32 *) s, (const f32 *)((u8 *)var_s4 + 0xC));
        temp_f0_2 = func_001917C0((const f32 *)(frame + 0x110), (const f32 *)(frame + 0x100));
        if (!(temp_f0_2 <= 0.0f)) {
            var_s3 |= 2;
        }
        switch (var_s3) {
        case 0:
            func_003405D0(temp_f0_2, &v2.x, (const f32 *)(frame + 0x100));
            func_003404F0((f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) ((u8 *)var_s4 + 0xC)));
        default:
            temp_f0_3 = func_001916E0((f32 *) s, &v2.x);
            if (temp_f0_3 < var_f20) {
                var_f20 = temp_f0_3;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_37;
        case 1:
            FIELD(&v2.x, f32, 0) = FIELD(var_s4, f32, 0);
            FIELD(&v2.x, f32, 4) = (f32)FIELD(var_s4, f32, 4);
            FIELD(&v2.x, f32, 8) = (f32)FIELD(var_s4, f32, 8);
            temp_f0_3 = func_001916E0((f32 *) s, &v2.x);
            if (temp_f0_3 < var_f20) {
                var_f20 = temp_f0_3;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_37;
        case 2:
            FIELD(&v2.x, f32, 0) = FIELD(var_s4, f32, 0xC);
            FIELD(&v2.x, f32, 4) = (f32)FIELD(var_s4, f32, 0x10);
            FIELD(&v2.x, f32, 8) = (f32)FIELD(var_s4, f32, 0x14);
            temp_f0_3 = func_001916E0((f32 *) s, &v2.x);
            if (temp_f0_3 < var_f20) {
                var_f20 = temp_f0_3;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_37;
        case 3:
            return 0;
        }
    } else {
        var_s7_2 = 0;
loop_56:
        if (var_s7_2 >= 3) {
block_57:
            var_v0 = 0;
            if (var_f20 < FIELD(s, f32, 0x18)) {
                if (D_0023BECC >= 6) {
                    return 0;
                }
                var_a0_2 = 7;
                temp_a3_2 = D_0070EF90 + (D_0023BECC * 0x38);
                var_a2_2 = t;
                var_a1_2 = temp_a3_2;
                do {
                    var_a0_2 -= 1;
                    temp_v0_2 = FIELD(var_a2_2, s32, 4);
                    FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                    var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                    FIELD(var_a1_2, s32, 4) = temp_v0_2;
                    var_a1_2 = (u8 *)((u8 *)var_a1_2 + 8);
                } while (var_a0_2 > 0);
                temp_a0_2 = (Vec3 *)((u8 *)temp_a3_2 + 0x28);
                func_003408A0(temp_a0_2, temp_a0_2);
                temp_a6 = D_0070EF30[D_0023BECC];
                temp_a3_3 = D_0070EED0[D_0023BECC];
                FIELD(temp_a6, f32, 0) = FIELD(s, f32, 0);
                temp_a6[1] = FIELD(s, f32, 4);
                temp_a6[2] = FIELD(s, f32, 8);
                temp_v1_2 = D_0070EE70[D_0023BECC];
                D_0070EE60[D_0023BECC] = (s16)(s8)var_s6;
                FIELD(temp_a3_3, f32, 0) = FIELD((frame + 0xF0), f32, 0);
                temp_a3_3[1] = FIELD((frame + 0xF0), f32, 4);
                temp_a3_3[2] = FIELD((frame + 0xF0), f32, 8);
                FIELD((frame + 0xD0), s64, 0) = (s64)FIELD(&v.x, s64, 0);
                FIELD((frame + 0xD0), f32, 8) = (f32)FIELD(&v.x, f32, 8);
                FIELD(temp_v1_2, f32, 0) = FIELD((frame + 0xD0), f32, 0);
                temp_v1_2[1] = FIELD((frame + 0xD0), f32, 4);
                temp_v1_2[2] = FIELD((frame + 0xD0), f32, 8);
                if (!((f32)0x2710 <= var_f20)) {
                    FIELD(hit, f32, 0) = FIELD((frame + 0xD0), f32, 0);
                    FIELD(hit, f32, 4) = (f32)FIELD((frame + 0xD0), f32, 4);
                    FIELD(hit, f32, 8) = (f32)FIELD((frame + 0xD0), f32, 8);
                    FIELD(n, f32, 0) = FIELD(t, f32, 0x28);
                    FIELD(n, f32, 4) = (f32)FIELD(t, f32, 0x2C);
                    FIELD(n, f32, 8) = (f32)FIELD(t, f32, 0x30);
                }
                var_v0 = 1;
                var_v1 = D_0023BECC + 1;
                D_0023BECC = var_v1;

                return var_v0;
            }
            return var_v0;
        }
        var_s3_2 = 0;
        func_00340410((f32 *)(frame + 0x110), &v.x, var_s4);
        func_00340410((f32 *)(frame + 0x100), (const f32 *)((u8 *)var_s4 + 0xC), var_s4);
        func_00191750((f32 *)(frame + 0x100));
        if (func_001917C0((const f32 *)(frame + 0x110), (const f32 *)(frame + 0x100)) < 0.0f) {
            var_s3_2 = 1;
        }
        func_00340410((f32 *)(frame + 0x110), &v.x, (const f32 *)((u8 *)var_s4 + 0xC));
        temp_f0_4 = func_001917C0((const f32 *)(frame + 0x110), (const f32 *)(frame + 0x100));
        if (!(temp_f0_4 <= 0.0f)) {
            var_s3_2 |= 2;
        }
        switch (var_s3_2) {
        case 0:
            func_003405D0(temp_f0_4, &v2.x, (const f32 *)(frame + 0x100));
            func_003404F0((f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) ((u8 *)var_s4 + 0xC)));
        default:
            temp_f0_5 = func_001916E0(&v.x, &v2.x);
            if (temp_f0_5 < var_f20) {
                var_f20 = temp_f0_5;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7_2 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_56;
        case 1:
            FIELD(&v2.x, f32, 0) = FIELD(var_s4, f32, 0);
            FIELD(&v2.x, f32, 4) = (f32)FIELD(var_s4, f32, 4);
            FIELD(&v2.x, f32, 8) = (f32)FIELD(var_s4, f32, 8);
            temp_f0_5 = func_001916E0(&v.x, &v2.x);
            if (temp_f0_5 < var_f20) {
                var_f20 = temp_f0_5;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7_2 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_56;
        case 2:
            FIELD(&v2.x, f32, 0) = FIELD(var_s4, f32, 0xC);
            FIELD(&v2.x, f32, 4) = (f32)FIELD(var_s4, f32, 0x10);
            FIELD(&v2.x, f32, 8) = (f32)FIELD(var_s4, f32, 0x14);
            temp_f0_5 = func_001916E0(&v.x, &v2.x);
            if (temp_f0_5 < var_f20) {
                var_f20 = temp_f0_5;
                FIELD((frame + 0xF0), s64, 0) = FIELD(&v2.x, s64, 0);
                FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            }
            var_s7_2 += 1;
            var_s4 = (f32 *)((u8 *)var_s4 + 0xC);
            goto loop_56;
        case 3:
            return 0;
        }
    }
}

#endif

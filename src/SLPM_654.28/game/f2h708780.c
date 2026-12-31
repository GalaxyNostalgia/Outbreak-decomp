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
#include "jobtasks.h"
#include "leech.h"
#include "motion.h"
#include "npc.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"

Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern DrawObjFull *D_0023BDF4;
extern Mat44 D_00470BB0[];
extern f32 D_00239CF0;
extern f32 D_00239D1C;
extern f32 D_00239D24;
extern f32 D_00239D7C;
extern f32 F2_D_0024922C;
extern f32 F2_D_00249244;
extern f32 F2_D_0024924C;
extern f32 F2_D_00249260;
extern f32 F2_D_0024928C;
extern f32 F2_D_002492B8;
extern f32 F2_D_002492BC;
extern f32 F2_D_00750858;
extern s16 F2_D_0024A5D0[];
extern s16 F2_D_0024B2F8;
extern s32 D_0023BED8;
extern s32 D_0048AD94;
extern s32 D_0048AE9C[];
extern s32 F2_D_0024A5E0[];
extern s32 F2_D_0024A5E8;
extern s32 F2_D_0024A5EC;
extern s32 F2_D_0024A5F0;
extern s32 F2_D_0024A600;
extern s32 F2_D_0024A604;
extern s32 F2_D_0024A608;
extern s32 F2_D_0024A60C;
extern s32 F2_D_0024B2E8;
extern s32 F2_D_0024B2EC;
extern s32 F2_D_0048FE7C;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_00490034;
extern s32 F2_D_00490038;
extern s32 F2_D_007502E0[];
extern s32 F2_D_00750340[];
extern s32 F2_D_007507D0[];
extern s32 F2_D_007507F0[];
extern s32 F2_D_00750820[];
extern s32 F2_D_00750830[];
extern s32 F2_D_00750AF0[];
extern s32 F2_D_00750B30[];
extern s64 F2_D_0024A610;
extern s8 F2_D_00750AC0[];
extern u16 F2_D_007502C0[];
extern u32 D_0023BE14;
extern u32 D_0048ACD0[];
extern u32 F2_D_0048FE78[];
extern u8 D_003614F7[];
extern u8 D_0048BBE0[];
extern u8 D_004BEEF0[][0x4C];
extern u8 D_0070E2A4[];
extern u8 D_0071A04E[];
extern u8 D_0071A075[];
extern u8 F2_D_0024A5F8[];
extern u8 F2_D_0024A618;
extern u8 F2_D_0024A619;
extern u8 F2_D_0024A61C;
extern u8 F2_D_0024A61D;
extern u8 F2_D_0024B2F0;
extern u8 F2_D_0071A0A0[];
extern u8 F2_D_00750280[];
extern u8 F2_D_00750283[];
extern u8 F2_D_00750330[];
extern u8 F2_D_00750360[];
extern u8 F2_D_00750390[];
extern u8 F2_D_007503C8[];
extern u8 F2_D_007503E0[];
extern u8 F2_D_00750400[];
extern u8 F2_D_00750420[];
extern u8 F2_D_00750550[];
extern u8 F2_D_00750580[];
extern u8 F2_D_007505D0[];
extern u8 F2_D_00750600[];
extern u8 F2_D_00750620[];
extern u8 F2_D_00750650[];
extern u8 F2_D_00750690[];
extern u8 F2_D_00750730[];
extern u8 F2_D_00750760[];
extern u8 F2_D_00750840[];
extern u8 F2_D_00750850[];
extern u8 F2_D_00750860[];
extern u8 F2_D_00750870[];
extern u8 F2_D_00750880[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
extern u8 F2_D_00750AE0[];
extern u8 F2_D_00750B70[];
extern u8 F2_D_00750BB0[];
extern u8 F2_D_00750BF0[];
extern u8 F2_D_00750C50[];
extern u8 F2_D_00750CB0[];
extern u8 F2_D_00750D10[];
extern u8 F2_D_00750D70[];
extern u8 F2_D_00750D90[];
extern u8 F2_D_00750DC0[];
extern u8 F2_D_00750E00[];
extern u8 F2_D_00750E40[];
extern u8 F2_D_00750E60[];
extern u8 F2_D_00750E90[];
extern u8 F2_D_00750EA8[];
extern u8 F2_D_00750EB8[];
extern u8 F2_D_00750EE0[];
extern u8 F2_D_00750F10[];
extern u8 F2_D_00750F30[];
extern u8 F2_D_00750F50[];
extern u8 F2_D_00760669[];
extern u8 F2_D_00760670[];
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 F2_func_0070F800(u8 *arg0);
f32 F2_func_0070FAC0(u8 *arg0, s32 arg1);
f32 func_00191950(u32 a);
f32 func_00191B60(f32 x);
f32 func_00634380(DrawObjFull *o, f32 *pos);
s16 F2_func_00710070(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_006031E0(u8 n);
s32 F2_func_00708350(Thing *arg0);
s32 F2_func_00708890(Thing *arg0);
s32 F2_func_00708950(Thing *arg0);
s32 F2_func_00708A10(u8 *arg0);
s32 F2_func_00708AF0(s32 a0);
s32 F2_func_00708B20(Thing *arg0, f32 fparg0);
s32 F2_func_00708C60(u8 *arg0);
s32 F2_func_00708D00(u8 *arg0);
s32 F2_func_00708FE0(Thing *arg0);
s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0);
s32 F2_func_0070ADD0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 F2_func_0070E070(Thing *arg0);
s32 F2_func_0070EFD0(Thing *arg0);
s32 F2_func_0070F1C0(Thing *arg0);
s32 F2_func_0070F8F0(u8 *arg0);
s32 F2_func_0070F9B0(u8 *arg0);
s32 F2_func_0070FC40(u8 *arg0, s32 arg1, s32 arg2);
s32 F2_func_007100D0(u8 *arg0);
s32 func_001AF4D0(void);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00589C20(void);
s32 func_005AC010(Zone *z, const f32 *pos);
s32 func_005F4080(Npc *n);
s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos);
s32 func_0064EC30(s32 n);
s32 func_0064FD50(s32 type, s32 id);
s32 func_0065CD90(u32 *args);
s32 func_006A2330(void *e, void *m);
s32 func_006A23D0(void *e, void *m);
s32 F2_func_00708A50(u8 *arg0, u8 *arg1);
s32 F2_func_00709E40(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_0070FA20(u8 *arg0);
s8 func_00574F30(Job *j, s8 yes, s8 no);
u8 *F2_func_005ABAA0(s32 arg0);
u8 func_005797A0(Thing *t, s8 i);
u8 func_00634640(DrawObjFull *p, s32 a);
void *memset(void *p, s32 c, u32 n);
void F2_func_005AAE20(u8 *arg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B36D0(u8 *arg0, f32 *arg1, s32 arg2);
void F2_func_00708360(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00708780(Thing *arg0);
void F2_func_00708D80(u8 *arg0);
void F2_func_00708DA0(Thing *arg0);
void F2_func_00708F90(Thing *arg0);
void F2_func_00709220(Thing *arg0);
void F2_func_007092A0(Thing *arg0, s32 arg1);
void F2_func_00709610(u8 *arg0);
void F2_func_00709660(u8 *arg0);
void F2_func_00709800(u8 *arg0);
void F2_func_00709870(DrawObjFull *arg0);
void F2_func_00709BF0(u8 *arg0);
void F2_func_00709C00(u8 *arg0);
void F2_func_00709C60(DrawObjFull *arg0, s16 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_00709FE0(u8 *arg0);
void F2_func_0070A0A0(u8 *arg0);
void F2_func_0070A140(u8 *arg0);
void F2_func_0070A270(Thing *arg0);
void F2_func_0070A2C0(Thing *arg0);
void F2_func_0070A9D0(Thing *arg0);
void F2_func_0070AB70(u8 *arg0);
void F2_func_0070AB80(u8 *arg0);
void F2_func_0070AE60(u8 *arg0);
void F2_func_0070B170(u8 *arg0);
void F2_func_0070B2B0(u8 *arg0);
void F2_func_0070B4E0(Thing *arg0);
void F2_func_0070B660(u8 *arg0);
void F2_func_0070B920(Thing *arg0);
void F2_func_0070BA50(Thing *arg0);
void F2_func_0070BB10(Thing *arg0);
void F2_func_0070BCC0(u8 *arg0);
void F2_func_0070BD50(Thing *arg0);
void F2_func_0070BF10(Thing *arg0);
void F2_func_0070C080(Thing *arg0);
void F2_func_0070C2B0(u8 *arg0);
void F2_func_0070C3B0(u8 *arg0);
void F2_func_0070C5C0(u8 *arg0);
void F2_func_0070C740(u8 *arg0);
void F2_func_0070C7D0(Thing *arg0);
void F2_func_0070C880(Thing *arg0);
void F2_func_0070CA10(Thing *arg0);
void F2_func_0070CD70(DrawObjFull *arg0);
void F2_func_0070D200(u8 *arg0);
void F2_func_0070D230(u8 *arg0);
void F2_func_0070D2D0(Thing *arg0);
void F2_func_0070D540(Thing *arg0);
void F2_func_0070D670(Thing *arg0);
void F2_func_0070D990(u8 *arg0);
void F2_func_0070DA60(Thing *arg0);
void F2_func_0070DD70(u8 *arg0);
void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0070DE90(Thing *arg0);
void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2);
void F2_func_0070E9D0(u8 *arg0);
void F2_func_0070EBA0(u8 *arg0);
void F2_func_0070EC30(DrawObjFull *arg0);
void F2_func_0070F340(DrawObjFull *arg0);
void F2_func_0070FDC0(Thing *arg0, s32 arg1);
void F2_func_0070FE80(Thing *arg0, s32 arg1);
void F2_func_00710190(u8 *arg0);
void F2_func_007101B0(Thing *arg0);
void F2_func_007102B0(Thing *arg0, f32 fparg0);
void F2_func_00710C10(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);
void F2_func_00710C80(s32 arg0, DrawObjFull *arg1, s8 arg2, s32 arg3, f32 fparg0);
void F2_func_00710D60(s32 arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0);
void F2_func_00710E20(u8 *arg0);
void F2_func_00710EB0(Job *arg0);
void F2_func_00711040(Job *arg0);
void F2_func_007111F0(Job *arg0);
void F2_func_00711470(Job *arg0);
void F2_func_00711910(u8 *arg0);
void F2_func_007119D0(Job *arg0);
void F2_func_00711C30(Job *arg0);
void F2_func_00711E10(Job *arg0);
void F2_func_007120D0(Job *arg0);
void F2_func_007120E0(Job *arg0);
void F2_func_00712780(Job *arg0);
void F2_func_00712790(Job *arg0);
void F2_func_00712A00(Job *arg0);
void F2_func_00712B50(u8 *arg0);
void F2_func_00712C60(Job *arg0);
void F2_func_00712E00(u8 *arg0);
void F2_func_00712EB0(Npc *arg0);
void F2_func_00712FA0(Npc *arg0);
void F2_func_00712FB0(Npc *arg0);
void F2_func_00712FC0(Npc *arg0);
void F2_func_00712FD0(Npc *arg0);
void F2_func_00712FE0(void);
void F2_func_00712FF0(Npc *arg0);
void F2_func_00713080(u8 *arg0);
void F2_func_007131A0(u8 *arg0);
void F2_func_007131C0(Npc *arg0);
void F2_func_00713260(Npc *arg0);
void F2_func_00713380(u8 *arg0);
void F2_func_007133F0(Npc *arg0);
void F2_func_007134E0(Npc *arg0);
void F2_func_007135B0(Npc *arg0);
void F2_func_00713670(u8 *arg0);
void F2_func_007136C0(u8 *arg0);
void F2_func_00713770(u8 *arg0);
void F2_func_00713970(u8 *arg0);
void F2_func_00713A40(u8 *arg0);
void F2_func_00713AC0(Npc *arg0, NpcCycle *arg1);
void F2_func_00713BB0(u8 *arg0);
void F2_func_00713C90(Npc *arg0);
void F2_func_00713CB0(Npc *arg0);
void F2_func_00713CC0(Npc *arg0);
void F2_func_00713CD0(Npc *arg0);
void F2_func_00713CE0(Npc *arg0, NpcCycle *arg1);
void F2_func_00713CF0(void);
void F2_func_00713D00(Npc *arg0);
void func_00190040(f32 rx, f32 ry, f32 rz, f32 *m);
void func_001908A0(f32 rx, f32 ry, f32 rz, f32 *m);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B70B0(f32 *pos, s32 id);
void func_00540120(u16 msg, s32 a, s32 b);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00588E30(Job *j);
void func_0058DD50(Npc *n);
void func_0058EB70(u8 a, u16 b);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005F3C90(Npc *n);
void func_005F40C0(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00639CE0(DrawObjFull *o);
void func_0064E600(s32 i, s32 take, s16 value);
void func_00652B50(Npc *o, u8 kind);
void func_00687E60(s32 n, s32 on);
void func_00689E50(Npc *n);
void func_0068AE50(Npc *n, f32 *to);

void F2_func_00708780(Thing *arg0) {
    u8 temp_v0;

    if (F2_func_00708350(arg0) & 0xFF) {
        temp_v0 = func_001ADEF0(1) & 0xFFFF & 0xF;
        F2_D_0024B2F8 = 0;
        F2_D_0024B2F0 = temp_v0;
        while (F2_D_0024B2F8 < 3) {
            arg0->act[F2_D_0024B2F8] = FIELD((F2_D_0024B2F8 + (F2_D_00750280 + (F2_D_0024B2F0 * 4))), u8, 0);
            F2_D_0024B2F8 += 1;
        }
        if (FIELD(arg0, s16, 0xD60) != 0) {
            arg0->act[1] = 3;
        }
        arg0->act[2] = 0xFF;
        FIELD(arg0, u8, 0xD6B) = (u8)FIELD((F2_D_00750283 + (F2_D_0024B2F0 * 4)), u8, 0);
        arg0->unkE = F2_D_0024A5D0[func_001ADEF0(1) & 0xFFFF & 3];
        arg0->unkE = (s16)((s16)arg0->unkE / (s32)D_0023BF7C);
        arg0->unk12 = func_006031E0(arg0->unkC88);
    }
}


s32 F2_func_00708890(Thing *arg0) {
    s64 temp_v1_2;

    s64 var_a0;

    if (!(F2_func_00708350(arg0) & 0xFF)) {
        return 0;
    }
    if (arg0->unkBA4 != 5) {
        var_a0 = 0;
        if (arg0->unkBA4 == 3) {
            return 0;
        }
loop_10:
        temp_v1_2 = (s16)(var_a0);
        if (temp_v1_2 >= 4) {
            return ((s8)(func_0060E5B0(arg0, (s8 *) &arg0->unkAD0, (s16 *) &arg0->unkAC8, arg0->unkABC))) != 0;
        }
        if (arg0->unkBF8[temp_v1_2] >= 0xFB) {
            return 0;
        }
        var_a0 = (s16)((var_a0 + 1));
        goto loop_10;
    }
    return 0;
}


s32 F2_func_00708950(Thing *arg0) {
    s16 var_v1;

    s32 var_v0;

    if (F2_D_0024B2EC == 0) {
        return -1;
    }
    if (!(arg0->unkBD4 < 500.0f)) {
        return -1;
    }
    arg0->rot[1] ^= -0x8000;
    arg0->unkC44[0] = FIELD(F2_D_0024B2EC, f32, 0x38);
    arg0->unkC44[1] = FIELD(F2_D_0024B2EC, f32, 0x3C);
    arg0->unkC44[2] = FIELD(F2_D_0024B2EC, f32, 0x40);
    if (func_006035C0(arg0, (DrawObjFull *) F2_D_0024B2EC, 0x1554, 500.0f, 0xE) != 0) {
        var_v0 = 1;
        var_v1 = arg0->rot[1] ^ -0x8000;
    } else {
        var_v0 = -1;
        var_v1 = arg0->rot[1] ^ -0x8000;
    }
    arg0->rot[1] = var_v1;
    return var_v0;
}


s32 F2_func_00708A10(u8 *arg0) {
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


s32 F2_func_00708A50(u8 *arg0, u8 *arg1) {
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


s32 F2_func_00708AF0(s32 a0) {
    return F2_func_00708B20((Thing *) a0, 40.0f) != 0;
}


s32 F2_func_00708B20(Thing *arg0, f32 fparg0) {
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


s32 F2_func_00708C60(u8 *arg0) {
    f32 temp_f0;

    if (F2_func_00708D00(arg0) != 0) {
        func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
        FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
        if (!(temp_f0 < 500.0f)) {
            return 0;
        }
        if (temp_f0 <= 200.0f) {
            FIELD(arg0, s8, 0xCE2) = 0;
        } else {
            FIELD(arg0, s8, 0xCE2) = 1;
        }
        return 1;
    }
    return 0;
}


s32 F2_func_00708D00(u8 *arg0) {
    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xCDA);
    if (temp_a1 == 1) {
        return 1;
    }
    if (FIELD(arg0, u16, 0xBD2) != 0) {
        if (temp_a1 == 6) {
            return 1;
        }
        if (temp_a1 == 5) {
            return 1;
        }
        return 0;
    }
    if (temp_a1 == 6) {
        return 1;
    }
    if (temp_a1 == 5) {
        return 1;
    }
    return 0;
}


void F2_func_00708D80(u8 *arg0) {
    FIELD(arg0, s8, 8) = 0xA;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_00708DA0(Thing *arg0) {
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
        switch (((u16)arg0->layers[0].frame)) {
        case 0x6E:
        case 0x6F:
            func_0055C030(arg0, 1.0f);
            break;
        default:
            if (arg0->pull.walk != 0) {
                F2_func_00708360(arg0, 4, 0, 0.0f, 10.0f);
                return;
            }
            F2_func_00708360(arg0, 3, 0, 0.0f, 10.0f);
            break;
        }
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


void F2_func_00708F90(Thing *arg0) {
    if (F2_func_00708350(arg0) != 0) {
        FIELD(arg0, s16, 0xD66) += 1;
        if (FIELD(arg0, s16, 0xD66) >= 0x1E) {
            arg0->unkC36 = 0x47;
            FIELD(arg0, s16, 0xD66) = 0;
        }
    }
}


s32 F2_func_00708FE0(Thing *arg0) {
    u8 frame[0x40];
    s64 temp_s0;

    s64 temp_v0;

    func_00603260(arg0, arg0->unkC2A);
    F2_D_0024B2E8 = (s32)func_00605D80(arg0);
    arg0->unk11C = (DrawObjFull *) F2_D_0024B2E8;
    func_00346DE0(arg0, (u8 *) F2_D_0024B2E8, (Rot4 *)(frame + 0x38));
    arg0->unkB1F = ((u32)((arg0->rot[1] - FIELD(frame, Rot4, 0x38).v[1]) & 0xFFFF) >> 0xD) & 0xFFFF;
    arg0->unk10 = (s16)(8 / (s32)D_0023BF7C);
    temp_s0 = (s8)(func_0060F0C0(arg0, (DrawObjFull *) F2_D_0024B2E8, 0x3E8));
    D_006F74F0[arg0->pad140[1]](arg0, 0x29);
    func_006352F0((DrawObjFull *) F2_D_0024B2E8);
    temp_v0 = (s8)(temp_s0);
    if (temp_v0 != 1) {
        if (temp_v0 != 2) {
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
        } else {
            arg0->act[0] = 3;
            arg0->act[1] = 3;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            arg0->unkC2E = 0;
            arg0->unk32 = 0xFF;
            func_006057B0(arg0, arg0->unkC24);
        }
        return 1;
    }
    arg0->act[0] = 4;
    arg0->act[1] = 0;
    arg0->act[2] = 0xFF;
    arg0->act[3] = 0;
    arg0->unk32 = 0xFF;
    if ((F2_D_0048FFF8 & 0x200000) && !(F2_D_00490038 & 0x200000)) {
        arg0->act[1] = 1;
        return 1;
    }
    if (!(F2_func_00708350(arg0) & 0xFF)) {
        return 1;
    }
    if ((arg0->unkBA9 == 5) || (arg0->unkBA9 == 0xF)) {
        func_005403E0(0x71, 1);
    } else {
        func_005403E0(0x70, 1);
    }
    return 1;
}


void F2_func_00709220(Thing *arg0) {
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


void F2_func_007092A0(Thing *arg0, s32 arg1) {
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

    F2_D_0024B2EC = (s32)arg0->target;
    if (F2_D_0024B2EC == 0) {
        FIELD(frame, s16, 0x44) = 0;
        FIELD(frame, s16, 0x42) = 0;
        FIELD(frame, u16, 0x40) = 0;
    } else if (FIELD(F2_D_0024B2EC, u8, 2) != 0) {
        if (func_00549860(arg0->pos, (const f32 *)(F2_D_0024B2EC + 0x38), 0x4FFFF, 0, (s32 *)(frame + 0x4C)) == 1) {
            FIELD(frame, s16, 0x44) = 0;
            FIELD(frame, s16, 0x42) = 0;
            FIELD(frame, u16, 0x40) = 0;
        } else {
            goto block_8;
        }
    } else if (func_005797A0(arg0, FIELD(F2_D_0024B2EC, s8, 3)) != 0) {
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
                F2_D_0024B2F8 = 0;
loop_14:
                if (!(arg1 & 0xFF)) {
                    temp_v1_2 = F2_D_007502C0[F2_D_0024B2F8];
                    if (temp_v1_2 != 0xFFFF) {
                        var_s0 = FIELD((F2_D_0071A0A0 + (temp_v1_2 * 6)), s16, 4);
                        goto block_17;
                    }
                    temp_v1_3 = FIELD(arg0->model, u8 *, 0x870);
                    temp_v0 = FIELD(FIELD(F2_D_0024B2EC, u8 *, 0x34), u8 *, 0x84C);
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
                        F2_D_0024B2F8 += 1;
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


void F2_func_00709610(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 0x17;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x309);
    ((s16 (*)(u8 *)) F2_D_007502E0[FIELD(arg0, u8, 8)])(arg0);
}


void F2_func_00709660(u8 *arg0) {
    DrawObjFull *var_s0;
    DrawObjFull *var_s1;

    u8 temp_v1;

    var_s1 = D_0023BDF4;
    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
    var_s0 = NULL;
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0x54F) = 0;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    if (FIELD(arg0, u8, 4) != 0) {
        FIELD(arg0, u8, 4) = 2;
        FIELD(arg0, u8, 8) = 3;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        return;
    }
loop_6:
    if (var_s1 != NULL) {
        if ((var_s1->active != 0) && (var_s1->kind == 0x2C)) {
            var_s0 = var_s1;
        } else {
            var_s1 = var_s1->next;
            goto loop_6;
        }
    }
    FIELD(arg0, DrawObjFull *, 0x24) = var_s0;
    if (var_s0 == NULL) {
        FIELD(arg0, u8, 8) = 3;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        return;
    }
    temp_v1 = FIELD(arg0, u8, 3);
    if (temp_v1 == 0xF) {
        FIELD(arg0, u8, 4) = 0;
    } else if (temp_v1 == 0x2A) {
        FIELD(arg0, u8, 4) = 1;
    }
    if (FIELD((D_0071A075 + (var_s0->unkB98 * 0x60)), u8, 0) & 1) {
        FIELD(arg0, u8, 8) = 4;
        FIELD(arg0, s8, 9) = 1;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        F2_func_00709C60((DrawObjFull *) arg0, 4, 136.0f);
        return;
    }
    FIELD(arg0, u8, 8) = 1;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    F2_func_00709C60((DrawObjFull *) arg0, 0, 0.0f);
}


void F2_func_00709800(u8 *arg0) {
    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 9);
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            FIELD(arg0, s8, 1) = 0;
            return;
        }
        FIELD(arg0, u8, 9) = (u8)(temp_a1 + 1);
        FIELD(arg0, s32, 0xBC) = 0x3F800000;
        FIELD(arg0, s32, 0xB4) = 0x3F800000;
        F2_func_00709C60((DrawObjFull *) arg0, 0, 0.0f);
        return;
    }
    F2_func_00709E40((DrawObjFull *) arg0, 1.0f);
}


void F2_func_00709870(DrawObjFull *arg0) {
    u8 frame[0x60];
    Vec3 v;
    s32 temp_s0;
    u8 *temp_v0_5;

    temp_s0 = arg0->unk24;
    switch (arg0->act[1]) {
    case 0:
        arg0->act[1]++;
        F2_func_00709C60(arg0, 1, 0.0f);
        arg0->unkC = (s16)(0x24 / (s32)D_0023BF7C);
        arg0->unk12 = 0xA;
        break;
    case 1:
        if (arg0->act[2] == 0) {
            arg0->unk12--;
            if (((s16)(arg0->unk12)) >= 0) {
                arg0->unkB4[0] -= D_00239D24;
                arg0->unkB4[2] -= D_00239D24;
            }
        }
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->act[1] += 1;
            arg0->unkC = (s16)(0x1E / (s32)D_0023BF7C);
        } else if (func_00543460(arg0, 1, 20.0f, 1.0f) != 0) {
            func_001B79B0((Thing *) temp_s0, 0xC, 0);
        }
        F2_func_00709E40(arg0, 1.0f);
        break;
    case 2:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            arg0->act[1] += 1;
            F2_func_00709C60(arg0, 3, 0.0f);
            arg0->unkC = (s16)(0x3E / (s32)D_0023BF7C);
            arg0->unk12 = 0xA;
        }
        if (arg0->unk4[0] == 1) {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                FIELD((frame + 0x40), u128, 0) = (u128)FIELD(F2_D_00750330, u128, 0);
                temp_v0_5 = FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x850);
                FIELD(&v.x, f32, 0) = FIELD(temp_v0_5, f32, 0x30);
                FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0_5, f32, 0x34);
                FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0_5, f32, 0x38);
                v.y = FIELD(temp_s0, f32, 0x3C);
                F2_func_005B2850(0x41, NULL, &v.x, 0, (frame + 0x40), 1.0f + (2.0f * arg0->unkB4[2]));
                func_001B79B0((Thing *) temp_s0, 0xE, 0);
                arg0->unkC = (s16)(0x1E / (s32)D_0023BF7C);
            }
        }
        F2_func_00709E40(arg0, 1.0f);
        break;
    case 3:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) < 0) {
            arg0->unkB4[2] = 1.0f;
            arg0->unkB4[0] = 1.0f;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[3] = 0;
            arg0->act[2] = 0;
        } else if (func_00543460(arg0, 1, 30.0f, 1.0f) != 0) {
            func_001B79B0((Thing *) temp_s0, 0xD, 0);
        }
        if (arg0->unkC < 0x24) {
            if (arg0->act[2] == 0) {
                arg0->unk12--;
                if (((s16)(arg0->unk12)) >= 0) {
                    arg0->unkB4[0] += D_00239D24;
                    arg0->unkB4[2] += D_00239D24;
                }
            }
        }
        F2_func_00709E40(arg0, 1.0f);
        break;
    }
}


void F2_func_00709BF0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
}


void F2_func_00709C00(u8 *arg0) {
    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 9);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u8, 9) = (u8)(temp_a1 + 1);
        F2_func_00709C60((DrawObjFull *) arg0, 4, 0.0f);
        break;
    case 1:
        F2_func_00709E40((DrawObjFull *) arg0, 1.0f);
        break;
    }
}


/* The motion of a layer, by how it is. */
extern s32 F2_D_00750300[];
extern s32 F2_D_00750310[];
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        return 0x6B;
    case 2:
        switch (FIELD(arg0, u8, 3)) {
        case 0xF:
            return F2_D_00750300[arg2] + (func_001ADEF0(1) & 0xFFFF) % 3;
        case 0x2A:
            return F2_D_00750310[arg2] + (func_001ADEF0(1) & 0xFFFF) % 3;
        }
        return 1;               /* (the original leaves what was there: 1) */
    case 3:
        return 0x6C;
    case 4:
        return 0x6D;
    }
    return 0x6A;
}


void F2_func_00709FE0(u8 *arg0) {
    s32 temp_v1_3;
    s32 var_a1;
    u8 temp_v1;
    u8 *temp_a1;
    u8 *temp_v1_2;
    u8 *var_a2;

    u8 *var_a3;

    if (FIELD(arg0, s8, 1) != 0) {
        temp_a1 = FIELD(arg0, u8 *, 0x24);
        if (temp_a1 != NULL) {
            temp_v1 = FIELD(arg0, u8, 4);
            if ((s32)temp_v1 < 2) {
                var_a2 = (u8 *)(u8 *)arg0 + 0x50;
                var_a1 = 8;
                temp_v1_2 = FIELD(((F2_D_0024A5E0[temp_v1] * 4) + FIELD(temp_a1, s32, 0x34)), u8 *, 0x820);
                FIELD(arg0, f32, 0x38) = (f32)FIELD(temp_v1_2, f32, 0x30);
                FIELD(arg0, f32, 0x3C) = (f32)FIELD(temp_v1_2, f32, 0x34);
                FIELD(arg0, f32, 0x40) = (f32)FIELD(temp_v1_2, f32, 0x38);
                var_a3 = FIELD((FIELD(FIELD(arg0, u8 *, 0x24), s32, 0x34) + (F2_D_0024A5E0[FIELD(arg0, u8, 4)] * 4)), u8 *, 0x820);
                do {
                    var_a1 -= 1;
                    temp_v1_3 = FIELD(var_a3, s32, 4);
                    FIELD(var_a2, s32, 0) = (s32)FIELD(var_a3, s32, 0);
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(var_a2, s32, 4) = temp_v1_3;
                    var_a2 = (u8 *)((u8 *)var_a2 + 8);
                } while (var_a1 > 0);
            }
        }
    }
}


void F2_func_0070A140(u8 *arg0) {
    DrawObjFull *var_s0;

    DrawObjFull *var_s1;

    var_s1 = D_0023BDF4;
    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
    var_s0 = NULL;
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x30D);
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0x54F) = 0;
    FIELD(arg0, u8 *, 0x1A8) = F2_D_00750390;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
loop_5:
    if (var_s1 != NULL) {
        if ((var_s1->active != 0) && (var_s1->kind == 0x2C)) {
            var_s0 = var_s1;
        } else {
            var_s1 = var_s1->next;
            goto loop_5;
        }
    }
    FIELD(arg0, DrawObjFull *, 0x24) = var_s0;
    if (var_s0 == NULL) {
        FIELD(arg0, u8, 8) = 4;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        goto block_10;
    }
    FIELD(arg0, u8, 0x550) = (u8)var_s0->unk554[0];
    FIELD(arg0, u8, 0x33) = (u8)var_s0->unk31[2];
    if (FIELD((D_0071A075 + (var_s0->unkB98 * 0x60)), u8, 0) & 1) {
        FIELD(arg0, u8, 8) = 4;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
block_10:
        FIELD(arg0, s8, 9) = 0;
    }
}


void F2_func_0070A270(Thing *arg0) {
    if (arg0->act[1] != 0) {
        return;
    }
    arg0->act[1]++;
    arg0->color[3] = 0xFF;
    arg0->visible = 0;
    arg0->shadow = 0;
    func_0055BC70(arg0, 0.0f, 0x66, 0.0f);
}


void F2_func_0070A2C0(Thing *arg0) {
    u8 frame[0xD0];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_9;
    f32 temp_f20_2;
    f32 var_f0;
    s32 temp_lo;
    s32 var_v0;
    u8 temp_a0;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if ((temp_s0 == NULL) || (arg0->unkE < 0)) {
        arg0->act[1] = 0xFF;
    }
    temp_a0 = arg0->act[1];
    switch (temp_a0) {
    default:
        arg0->visible = 0;
        arg0->parts[0x21] |= 1;
        arg0->act[0] = 1;
        arg0->act[3] = 0;
        arg0->act[2] = 0;
        arg0->act[1] = 0;
        break;
    case 0:
        arg0->act[1] = temp_a0 + 1;
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->color[3] = 0xFF;
        if ((FIELD(temp_s0, u8, 8) == 2) && (FIELD(temp_s0, u8, 9) == 3)) {
            FIELD((frame + 0xA8), s64, 0) = (s64)FIELD(F2_D_007503C8, s64, 0);
            FIELD((frame + 0xA8), f32, 8) = (f32)FIELD(F2_D_007503C8, f32, 8);
            FIELD((frame + 0x80), u128, 0) = (u128)FIELD(F2_D_007503E0, u128, 0);
            FIELD((frame + 0x80), s64, 0x10) = (s64)FIELD(F2_D_007503E0, s64, 0x10);
            FIELD((frame + 0x60), u128, 0) = (u128)FIELD(F2_D_00750400, u128, 0);
            FIELD((frame + 0x60), s64, 0x10) = (s64)FIELD(F2_D_00750400, s64, 0x10);
            FIELD((frame + 0x40), u128, 0) = (u128)FIELD(F2_D_00750420, u128, 0);
            FIELD((frame + 0x40), s64, 0x10) = (s64)FIELD(F2_D_00750420, s64, 0x10);
            temp_f0 = FIELD(((((s32)arg0->unk4 % 3) * 4) + (s32)frame), f32, 0xA8);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
            func_001913A0(&v2.x, (const f32 *)(F2_D_00750360 + (((s32)arg0->unk4 % 3) * 0xC)), FIELD(FIELD(temp_s0, u8 *, 0x34), f32 *, 0x874));
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) (FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x874) + 0x30)));
            temp_f0_2 = (f32)0x16A8;
            FIELD(&v2.x, f32, 0) = arg0->unkC44[0];
            FIELD(&v2.x, f32, 4) = (f32)arg0->unkC44[1];
            FIELD(&v2.x, f32, 8) = (f32)arg0->unkC44[2];
            if (v2.x < temp_f0_2) {
                v2.x = temp_f0_2;
            }
            temp_f0_3 = (f32)0x1C84;
            if (!(v2.x <= temp_f0_3)) {
                v2.x = temp_f0_3;
            }
            temp_f0_4 = (f32)0x17D4;
            if (v2.z < temp_f0_4) {
                v2.z = temp_f0_4;
            }
            temp_f0_5 = (f32)0x2198;
            if (!(v2.z <= temp_f0_5)) {
                v2.z = temp_f0_5;
            }
            temp_f0_6 = func_001916E0((const f32 *)((u8 *)temp_s0 + 0x38), &v2.x) / (f32)((s16)((((s16)(F2_func_0070AC80((u8 *)arg0, (f32 *)(frame + 0xC8), FIELD(((((s32)arg0->unk4 % 6) * 4) + (s32)frame), f32, 0x40)))) * 2)));
            v.x = FIELD(((((s32)arg0->unk4 % 6) * 4) + (s32)frame), f32, 0x80);
            v.y = FIELD(frame, f32, 0xC8);
            v.z = temp_f0_6 + FIELD(((((s32)arg0->unk4 % 6) * 4) + (s32)frame), f32, 0x60);
            arg0->rot[2] = 0;
            arg0->rot[0] = 0;
            arg0->rot[1] = func_00346C50(arg0->pos, &v2.x);
            func_00191590(&v.x, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            arg0->unkC0[0] = FIELD(&v.x, f32, 0);
            arg0->unkC0[1] = FIELD(&v.x, f32, 4);
            arg0->unkC0[2] = FIELD(&v.x, f32, 8);
            FIELD(arg0, s16, 0x9C) = (s16)(D_0023BF7C * 0x444);
            func_0055BC70(arg0, 0.0f, 0x64, 0.0f);
            func_0055C4E0(arg0);
            F2_func_005B36D0((u8 *) arg0, arg0->pos, 1);
            arg0->parts[0x21] |= 1;
            return;
        }
        arg0->act[1] = 0xFF;
        break;
    case 1:
        arg0->act[1] = temp_a0 + 1;
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x20, 1);
    case 2:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->unkC0));
        arg0->unkC0[1] += arg0->unkD0;
        if (arg0->unkC0[1] == 0.0f) {
            arg0->rot[0] = 0;
        } else {
            func_00340560(&v2.x, arg0->pos, arg0->prevPos);
            temp_f20_2 = func_00341860((v2.x * v2.x) + (v2.z * v2.z));
            var_f0 = func_00191690(&v2.x);
            if (var_f0 == 0.0f) {
                var_f0 = D_00239CE4;
            }
            temp_f0_7 = func_00191AD0(temp_f20_2 / var_f0);
            if (v2.y < 0.0f) {
                var_v0 = (s32)(0.5f + ((65536.0f * temp_f0_7) / F2_D_0024928C));
            } else {
                var_v0 = (s32) -((s16)((((s16)((s32)(0.5f + ((65536.0f * temp_f0_7) / F2_D_0024928C)))) & 0xFFFF)));
            }
            arg0->rot[0] = (s16)var_v0;
            func_00340560(&v2.x, arg0->pos, arg0->prevPos);
        }
        arg0->rot[2] += FIELD(arg0, s16, 0x9C);
        arg0->unk170 = func_005E5B40(arg0->pos, (frame + 0xCF), 0xFF);
        temp_f0_9 = arg0->unk170 + (120.0f * arg0->scale[1]);
        if (arg0->pos[1] < temp_f0_9) {
            arg0->act[1] += 1;
            arg0->rot[0] = -0x4000;
            arg0->pos[1] = temp_f0_9;
            func_005A9960(arg0, 0x21, 1);
            func_0055BC70(arg0, 0.0f, 0x65, 0.0f);
            temp_lo = (s64)((s16)((s32)(arg0->layers[0].unk4 - 20.0f))) / (s32)D_0023BF7C;
            arg0->unkE = (s16)temp_lo;
            arg0->unkC = (s16)temp_lo;
            return;
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[1] += 1;
            arg0->color[3] = 0;
            arg0->parts[0x21] |= 1;
            return;
        }
        switch ((s32)arg0->layers[0].unk0) {
        case 0x41000000:
            arg0->shadow = 0;
            func_001B79B0(arg0, 7, 0);
            break;
        case 0x41200000:
            F2_func_005B36D0((u8 *) arg0, arg0->pos, 2);
            break;
        default:
            arg0->unkE--;
            if (((s16)(arg0->unkE)) >= 0) {
                arg0->color[3] = (u8)((s32)(arg0->unkE * 0xFF) / (s16)arg0->unkC);
                return;
            }
            break;
        }
        break;
    }
}


void F2_func_0070A9D0(Thing *arg0) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f0_2;
    u8 temp_a1;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 != NULL) {
        if (FIELD(temp_s0, u8, 8) == 2) {
            if (FIELD(temp_s0, u8, 9) != 3) {
                goto block_3;
            }
            func_001913A0((f32 *)(frame + 0x30), (const f32 *)(F2_D_00750360 + (((s32)arg0->unk4 % 3) * 0xC)), FIELD(FIELD(temp_s0, u8 *, 0x34), f32 *, 0x874));
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x874) + 0x30)));
        } else {
            goto block_4;
        }
    } else {
block_3:
block_4:
        arg0->act[1] = 0xFF;
    }
    temp_a1 = arg0->act[1];
    switch (temp_a1) {
    default:
        arg0->visible = 0;
        arg0->act[0] = 1;
        arg0->act[3] = 0;
        arg0->act[2] = 0;
        arg0->act[1] = 0;
    case 2:
        break;
    case 0:
        arg0->act[1] = temp_a1 + 1;
        arg0->visible = 1;
        arg0->shadow = 0;
        arg0->color[3] = 0xFF;
        arg0->scale[2] = D_00239E14;
        arg0->scale[1] = D_00239E14;
        arg0->scale[0] = D_00239E14;
        arg0->unkC = arg0->unkE;
        func_0055BC70(arg0, 0.0f, 0x66, 0.0f);
        break;
    case 1:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            arg0->act[1] += 1;
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
            return;
        }
        temp_f0_2 = (f32)(arg0->unkC - arg0->unkE) / (f32)arg0->unkC;
        arg0->scale[2] = temp_f0_2;
        arg0->scale[1] = temp_f0_2;
        arg0->scale[0] = temp_f0_2;
        break;
    }
}


void F2_func_0070AB70(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
}


void F2_func_0070AB80(u8 *arg0) {
    Vec3 v;
    f32 *temp_s0;
    f32 temp_f20;

    f32 temp_f21;

    temp_s0 = (f32 *)((u8 *)(u8 *)arg0 + 0x50);
    func_0018F7C0(temp_s0);
    temp_f21 = func_00191950((u32)FIELD(arg0, u16, 0x90));
    temp_f20 = func_00191950((u32)FIELD(arg0, u16, 0x92));
    func_001908A0(temp_f21, temp_f20, func_00191950((u32)FIELD(arg0, u16, 0x94)), temp_s0);
    func_001913A0(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xD8), temp_s0);
    FIELD(arg0, f32, 0x38) += (v.x + FIELD(arg0, f32, 0xE4));
    FIELD(arg0, f32, 0x3C) += (v.y + FIELD(arg0, f32, 0xE8));
    FIELD(arg0, f32, 0x40) += (v.z + FIELD(arg0, f32, 0xEC));
    FIELD(arg0, s32, 0xE0) = 0;
    FIELD(arg0, s32, 0xDC) = 0;
    FIELD(arg0, s32, 0xD8) = 0;
    FIELD(arg0, f32, 0xEC) = 0.0f;
    FIELD(arg0, f32, 0xE8) = 0.0f;
    FIELD(arg0, f32, 0xE4) = 0.0f;
    FIELD(temp_s0, f32, 0x30) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(temp_s0, f32, 0x34) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(temp_s0, f32, 0x38) = (f32)FIELD(arg0, f32, 0x40);
}


s32 F2_func_0070ADD0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;

    s32 var_v0;

    var_v0 = 0;
    temp_s0 = arg3 & 0xFF;
    if (temp_s0 == 0) {
        if (arg2 & 0xFF) {
        } else {
            var_v0 = func_006A2330(arg0, arg1);
        }
    }
    if (temp_s0 == 1) {
        if (arg2 & 0xFF) {
            return var_v0;
        }
        var_v0 = func_006A23D0(arg0, arg1);

        return var_v0;
    }
    return var_v0;
}


void F2_func_0070AE60(u8 *arg0) {
    u8 frame[0xA0];
    Vec3 v;
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s3;
    u8 temp_a0;
    u8 *temp_a1_2;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a2_3;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_s3 = 0;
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
            func_001B6FD0(NULL, 0x70);
            return;
        case 1:
            while (((s8)(var_s3)) < (D_00306590.unkC + 1)) {
                temp_a0_2 = FIELD(arg0, s16, 0xC);
                var_a2_2 = (u8 *)(F2_D_0024A5EC + (FIELD(arg0, s16, 0xE) * 8));
                temp_a1 = FIELD(var_a2_2, s32, 4);
                temp_f2 = FIELD(var_a2_2, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a0_2 + 1);
                temp_f3 = (((FIELD(var_a2_2, f32, 8) - temp_f2) * (f32)(temp_a0_2 - temp_a1)) / (f32)(FIELD(var_a2_2, s32, 0xC) - temp_a1)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a2_2, s32, 0xC)) {
                    var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a2_2, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                }
                temp_a0_3 = FIELD(arg0, s16, 0x10);
                temp_a1_2 = (u8 *)(F2_D_0024A5E8 + (FIELD(arg0, s16, 0x12) * 8));
                temp_a2 = FIELD(temp_a1_2, s32, 4);
                temp_f2_2 = FIELD(temp_a1_2, f32, 0);
                FIELD(arg0, s16, 0x10) = (s16)(temp_a0_3 + 1);
                if (FIELD(arg0, s16, 0x10) >= FIELD(temp_a1_2, s32, 0xC)) {
                    FIELD(arg0, s16, 0x12) += 1;
                }
                FIELD(frame, f32, 0x90) = temp_f3;
                FIELD(frame, f32, 0x94) = (((FIELD(temp_a1_2, f32, 8) - temp_f2_2) * (f32)(temp_a0_3 - temp_a2)) / (f32)(FIELD(temp_a1_2, s32, 0xC) - temp_a2)) + temp_f2_2;
                FIELD(frame, s32, 0x98) = 0;
                func_001913A0(&v.x, (const f32 *)(frame + 0x90), (const f32 *)((u8 *)(u8 *)arg0 + 0x30));
                var_s3 = (s8)((var_s3 + 1));
                FIELD(arg0, f32, 0x60) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0] + v.x);
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + v.y);
                FIELD(arg0, f32, 0x68) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2] + v.z);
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


void F2_func_0070B170(u8 *arg0) {
    switch (D_00306590.unk1C) {
    case 6:
        F2_func_005AAE20(F2_D_00750550);
        break;
    case 7:
        F2_func_005AAE20(F2_D_00750580);
        break;
    case 0xC:
        F2_func_005AAE20(F2_D_007505D0);
        break;
    case 0xE:
        F2_func_005AAE20(F2_D_00750600);
        break;
    case 0xF:
        if (D_00306590.unk1E == 0) {
            F2_func_005AAE20(F2_D_00750620);
        } else {
            F2_func_005AAE20(F2_D_00750650);
        }
        break;
    case 0x10:
        F2_func_005AAE20(F2_D_00750690);
        break;
    case 0x16:
        F2_func_005AAE20(F2_D_00750730);
        break;
    case 0x1A:
        F2_func_005AAE20(F2_D_00750760);
        break;
    }
    func_005436F0(arg0);
}


void F2_func_0070B2B0(u8 *arg0) {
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
            func_001B6FD0(NULL, 0x9B);
            return;
        case 1:
            while (((s8)(var_v1)) < (D_00306590.unkC + 1)) {
                temp_a2 = FIELD(arg0, s16, 0xC);
                var_a4 = (u8 *)(F2_D_0024A5F0 + (FIELD(arg0, s16, 0xE) * 8));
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


void F2_func_0070B4E0(Thing *arg0) {
    s32 temp_v1;

    s32 var_v0;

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
    arg0->unkC94 &= ~0x2100;
    func_00579A40(arg0, arg0->target);
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_0070E070(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                F2_func_0070DE90(arg0);
            }
            func_00576690(arg0, 3);
        }
    }
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    if (F2_func_0070F1C0(arg0) == 0) {
        ((s16 (*)(Thing *)) F2_D_007507D0[arg0->act[0]])(arg0);
    }
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_00750840, &arg0->padCD0[8]);
    F2_func_0070F340((DrawObjFull *) arg0);
    F2_func_0070EC30((DrawObjFull *) arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_0070B660(u8 *arg0) {
    f32 temp_f0;

    u8 temp_v1;

    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0x54F) = 1;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    FIELD(arg0, s32, 0x1A8) = (s32)F2_D_0024A600;
    FIELD(arg0, s32, 0x1D8) = (s32)F2_D_0024A604;
    FIELD(arg0, f32, 0xC8C) = (f32)FIELD(F2_D_0024A608, f32, 0);
    FIELD(arg0, f32, 0xC90) = (f32)FIELD(F2_D_0024A608, f32, 4);
    FIELD(arg0, f32, 0xC94) = (f32)FIELD(F2_D_0024A608, f32, 8);
    FIELD(arg0, f32, 0xC98) = (f32)FIELD(F2_D_0024A608, f32, 0xC);
    FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
    FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
    FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
    FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
    FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
    FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
    FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
    FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    FIELD(arg0, s32, 0x190) = 0x20FFFF;
    FIELD(arg0, s32, 0x194) = 0;
    FIELD(arg0, s8, 0x54D) = 0x2E;
    FIELD(arg0, s8, 0x54E) = 0x2E;
    FIELD(arg0, s8, 0xD00) = 0;
    FIELD(arg0, s8, 0xD14) = 0;
    memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4);
    memset((u8 *)(u8 *)arg0 + 0xC, 0, 8);
    FIELD(arg0, s16, 0xBF6) = 0x5B;
    FIELD(arg0, s16, 0xBF8) = 0x222;
    temp_v1 = FIELD((D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0);
    if (temp_v1 & 2) {
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s8, 0xA) = 5;
        goto block_6;
    }
    if (temp_v1 & 1) {
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, s8, 9) = 2;
        FIELD(arg0, s8, 0xA) = 5;
        FIELD(arg0, s8, 0xB) = 0;
        if (!(F2_D_0048FFF8 & 0x80)) {
            func_005403E0(0x47, 1);
        }
    } else {
        FIELD(arg0, s8, 8) = 1;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s8, 0xA) = 0;
block_6:
        FIELD(arg0, s8, 0xB) = 0;
    }
    F2_func_0070EBA0(arg0);
    FIELD(arg0, s16, 0xD24) = (s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78);
    FIELD(arg0, s8, 0xBCA) = 0;
    FIELD(arg0, s16, 0xC) = (s16)(0x78 / (s32)D_0023BF7C);
    FIELD(arg0, s8, 0xC55) = 0xFF;
    temp_f0 = F2_func_0070FAC0(arg0, 0);
    FIELD(arg0, f32, 0xD30) = temp_f0;
    FIELD(arg0, f32, 0xD28) = temp_f0;
    FIELD(arg0, s16, 0xD26) = 0;
    FIELD(arg0, s32, 0xD34) = -1;
    F2_func_0070FC40(arg0, 1, (s64)FIELD(arg0, u8, 0xBBB));
    FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), s8, 0) = 0;
    FIELD(arg0, s16, 0xD40) = 0;
    FIELD(arg0, s8, 0xBC7) = 0xFF;
    FIELD(arg0, s8, 0xBC6) = 0xFF;
    FIELD(arg0, s8, 0xBC9) = 0;
    FIELD(arg0, s8, 0xBC8) = 0;
    FIELD(arg0, s16, 0xD44) = 0;
    FIELD(arg0, s16, 0xD42) = 0;
    F2_func_0070DE90((Thing *) arg0);
    FIELD(arg0, s8, 0xC54) = 1;
    F2_func_0070E9D0(arg0);
}


void F2_func_0070B920(Thing *arg0) {
    s16 temp_v0;

    if (arg0->act[1] < 4) {
        func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x25);
        if (D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) {
            temp_v0 = FIELD(arg0, s16, 0xD24);
            if (temp_v0 > 0) {
                FIELD(arg0, s16, 0xD24) = (s16)(temp_v0 - 1);
            }
        }
    }
    if ((arg0->act[1] >= 2) && (arg0->act[1] < 4)) {
        func_00604000(arg0, 0xFA);
    }
    if (arg0->act[2] == 0) {
        arg0->unkC70.v[0] = FIELD(F2_D_0024A608, f32, 0);
        arg0->unkC70.v[1] = FIELD(F2_D_0024A608, f32, 4);
        arg0->unkC70.v[2] = FIELD(F2_D_0024A608, f32, 8);
        arg0->unkC70.v[3] = FIELD(F2_D_0024A608, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    }
    ((s16 (*)(Thing *)) F2_D_007507F0[arg0->act[1]])(arg0);
}


void F2_func_0070BA50(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0070E6D0((u8 *)arg0, 0, 0);
        break;
    case 1:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            F2_func_0070D990((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_0070DA60(arg0);
            return;
        }
        if ((s32)arg0->unkBAC[6] > 0) {
            F2_func_0070DA60(arg0);
        }
        break;
    }
}


void F2_func_0070BB10(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((arg0->unkBE8[0] == 1) && (arg0->unkBE8[1] == 1)) {
            F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        } else {
            F2_func_0070E6D0((u8 *)arg0, 1, 2);
        }
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 1)) {
                func_0060E190(arg0, 0, arg0->unkB9D);
                return;
            }
            func_0060E190(arg0, 1, arg0->unkB9D);
        }
        break;
    case 1:
        arg0->unkE -= 1;
        if (((s8)(F2_func_0070F8F0((u8 *)arg0))) != 0) {
            if (arg0->unkE < 0) {
                F2_func_0070D990((u8 *)arg0);
            } else if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_0070DA60(arg0);
            }
        } else if ((s32)arg0->unkBAC[6] > 0) {
            F2_func_0070DA60(arg0);
        } else if (D_0023BED8 > 0) {
            func_0060E190(arg0, 1, arg0->unkB9D);
            arg0->rot[1] += func_006034E0((s16)((s16)((((s16)(func_00346C50(arg0->pos, arg0->unkC44))) - arg0->rot[1]))), arg0->unkBDA);
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    }
}


void F2_func_0070BCC0(u8 *arg0) {
    s16 temp_v0;

    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xA);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a1 + 1);
        F2_func_0070E6D0(arg0, 0, 0);
        break;
    case 1:
        temp_v0 = FIELD(arg0, s16, 0xE) - 1;
        FIELD(arg0, s16, 0xE) = temp_v0;
        if (((s16)(temp_v0)) < 0) {
            F2_func_0070DA60((Thing *) arg0);
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    }
}


void F2_func_0070BD50(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((arg0->unkBE8[0] == 1) && (arg0->unkBE8[1] == 3)) {
            F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        } else {
            F2_func_0070E6D0((u8 *)arg0, 1, 2);
        }
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 3)) {
                func_0060E2D0(arg0, 0);
                return;
            }
            func_0060E2D0(arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if (((((s16)(arg0->unkE)) < 0) || (arg0->unkBD4 < 400.0f)) && (((s8)(F2_func_0070F8F0((u8 *)arg0))) != 0)) {
            F2_func_0070DA60(arg0);
        } else if ((s32)arg0->unkBAC[6] > 0) {
            F2_func_0070DA60(arg0);
        } else if (!(FIELD(arg0, f32, 0x4EC) <= 0.0f) && (D_0023BED8 > 0)) {
            arg0->rot[1] += func_006034E0((s16)((s16)((((s16)(func_00346C50(arg0->pos, arg0->unkC44))) - arg0->rot[1]))), arg0->unkBDA);
            func_0060E2D0(arg0, 1);
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    }
}


void F2_func_0070BF10(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0070E6D0((u8 *)arg0, 1, 2);
        arg0->unkE = (s16)(0x384 / (s32)D_0023BF7C);
        func_006050D0(arg0);
        break;
    case 1:
        temp_f2 = FIELD(F2_D_00750850, f32, 0) - arg0->pos[0];
        temp_f0 = F2_D_00750858 - arg0->pos[2];
        temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        arg0->unkE--;
        if (((((s16)(arg0->unkE)) < 0) || (temp_f0_2 < 200.0f)) && (((s8)(F2_func_0070F8F0((u8 *)arg0))) != 0)) {
            F2_func_0070D990((u8 *)arg0);
        } else {
            if ((arg0->unk520 == 2) || (arg0->unk520 == 3)) {
                arg0->rot[1] += func_006034E0((s16)((s16)((((s16)(func_00346C50(arg0->pos, (f32 *) F2_D_00750850))) - arg0->rot[1]))), arg0->unkBDA);
            }
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    }
}


void F2_func_0070C080(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;

    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_0070E6D0((u8 *)arg0, 0, 4);
        arg0->unkE = (s16)(0x384 / (s32)D_0023BF7C);
        arg0->unkC70.v[0] = FIELD(F2_D_0024A60C, f32, 0);
        arg0->unkC70.v[1] = FIELD(F2_D_0024A60C, f32, 4);
        arg0->unkC70.v[2] = FIELD(F2_D_0024A60C, f32, 8);
        arg0->unkC70.v[3] = FIELD(F2_D_0024A60C, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
        func_006050D0(arg0);
        break;
    case 1:
        temp_f2 = FIELD(F2_D_00750850, f32, 0) - arg0->pos[0];
        temp_f0 = F2_D_00750858 - arg0->pos[2];
        temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        arg0->unkE--;
        if (((((s16)(arg0->unkE)) < 0) || (temp_f0_2 < 200.0f) || (arg0->hp <= 0)) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
        } else {
            arg0->rot[1] += func_006034E0((s16)((s16)((((s16)((((s16)(func_00346C50(arg0->pos, (f32 *) F2_D_00750850))) - arg0->rot[1]))) + 0x8000))), arg0->unkBDC);
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        F2_func_0070E6D0((u8 *)arg0, 0, 6);
        break;
    case 3:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            F2_func_0070D990((u8 *)arg0);
        }
        break;
    }
}


void F2_func_0070C2B0(u8 *arg0) {
    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xA);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a1 + 1);
        F2_func_0070E6D0(arg0, 0, 8);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x29, 4, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x29, 5, 0.0f);
        break;
    case 1:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            FIELD(arg0, u8, 0xA) += 1;
        }
        break;
    case 2:
        FIELD(arg0, s16, 0x92) -= 0x8000;
        F2_func_0070E6D0(arg0, 0, 0);
        if (((s8)(F2_func_0070F9B0(arg0))) == 0) {
            F2_func_0070DE40(arg0, 1, FIELD(arg0, u8, 0xB));
        }
        break;
    }
}


void F2_func_0070C3B0(u8 *arg0) {
    s16 temp_v1;
    s64 temp_a0;
    s64 temp_v0;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xA);
    switch (temp_a2) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a2 + 1);
        F2_func_0070E6D0(arg0, 1, 2);
        FIELD(arg0, u8, 0xC56) = (u8)(FIELD(arg0, u8, 0xB) & 3);
        break;
    case 1:
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
        temp_v1 = FIELD(arg0, s16, 0x520);
        temp_a0 = (s16)(F2_func_00710070(arg0, (s32) &D_00476DD0[FIELD(arg0, u8, 0xC56)]));
        switch (temp_v1) {
        case 0:
        case 1:
            temp_v0 = (s16)(temp_a0);
            if ((temp_v0 < -0x5FFF) || (temp_v0 >= 0x6000)) {
                F2_func_0070DE40(arg0, 2, 3);
                FIELD(arg0, u8, 0xB) = (u8)FIELD(arg0, u8, 0xC56);
            }
            break;
        case 2:
        case 3:
            FIELD(arg0, s16, 0x92) += func_006034E0((s16)((s16)((((s16)(temp_a0)) + 0x8000))), FIELD(arg0, s16, 0xBF6));
            break;
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    case 0xA:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a2 + 1);
        F2_func_0070E6D0(arg0, 0, 8);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x29, 4, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x29, 5, 0.0f);
        FIELD(arg0, u8, 0xC56) = (u8)FIELD(arg0, u8, 0xB);
        break;
    case 0xB:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            FIELD(arg0, u8, 0xA) += 1;
            break;
        }
        break;
    case 0xC:
        FIELD(arg0, s16, 0x92) -= 0x8000;
        F2_func_0070E6D0(arg0, 0, 0);
        if (((s8)(F2_func_0070F9B0(arg0))) == 0) {
            F2_func_0070DE40(arg0, 2, 3);
            FIELD(arg0, u8, 0xB) = (u8)FIELD(arg0, u8, 0xC56);
        }
        break;
    }
}


void F2_func_0070C5C0(u8 *arg0) {
    Vec3 *temp_a0;
    s16 temp_v1_2;

    u8 temp_v1;

    FIELD(arg0, s16, 0x546) = 5;
    FIELD(arg0, s8, 0xC9E) = 1;
    temp_v1 = FIELD(arg0, u8, 0xA);
    switch (temp_v1) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_v1 + 1);
        FIELD(arg0, s16, 0xCD4) = 0x14;
        FIELD(arg0, f32, 0xCC8) = (f32)(FIELD(arg0, f32, 0xCC8) / (f32)FIELD(arg0, s16, 0xCD4));
        FIELD(arg0, f32, 0xCCC) = (f32)(FIELD(arg0, f32, 0xCCC) / (f32)FIELD(arg0, s16, 0xCD4));
        FIELD(arg0, f32, 0xCD0) = (f32)(FIELD(arg0, f32, 0xCD0) / (f32)FIELD(arg0, s16, 0xCD4));
        FIELD(arg0, s16, 0xCD8) = (s16)((s16)FIELD(arg0, s16, 0xCD8) / (s16)FIELD(arg0, s16, 0xCD4));
        F2_func_0070E6D0(arg0, 0, 0);
        break;
    case 1:
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        temp_a0 = (Vec3 *)((u8 *)(u8 *)arg0 + 0x38);
        func_003404F0((f32 *)temp_a0, (const f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)temp_a0);
        FIELD(arg0, s16, 0x92) += FIELD(arg0, s16, 0xCD8);
        temp_v1_2 = FIELD(arg0, s16, 0xCD4) - 1;
        FIELD(arg0, s16, 0xCD4) = temp_v1_2;
        if (((s16)(temp_v1_2)) <= 0) {
            FIELD(arg0, f32, 0x38) = (f32)FIELD(arg0, f32, 0xCBC);
            FIELD(arg0, f32, 0x3C) = (f32)FIELD(arg0, f32, 0xCC0);
            FIELD(arg0, f32, 0x40) = (f32)FIELD(arg0, f32, 0xCC4);
            FIELD(arg0, s16, 0x92) = (s16)FIELD(arg0, s16, 0xCD6);
            FIELD(arg0, u8, 8) = (u8)FIELD(arg0, u8, 0xCDA);
            FIELD(arg0, u8, 9) = (u8)FIELD(arg0, u8, 0xCDB);
            FIELD(arg0, u8, 0xA) = (u8)FIELD(arg0, u8, 0xCDC);
            FIELD(arg0, u8, 0xB) = (u8)FIELD(arg0, u8, 0xCDD);
            FIELD(arg0, s16, 0xC) = (s16)FIELD(arg0, s16, 0xCDE);
            FIELD(arg0, s16, 0xE) = (s16)FIELD(arg0, s16, 0xCE0);
        }
        break;
    }
}


void F2_func_0070C740(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, f32, 0xC8C) = (f32)FIELD(F2_D_0024A608, f32, 0);
        FIELD(arg0, f32, 0xC90) = (f32)FIELD(F2_D_0024A608, f32, 4);
        FIELD(arg0, f32, 0xC94) = (f32)FIELD(F2_D_0024A608, f32, 8);
        FIELD(arg0, f32, 0xC98) = (f32)FIELD(F2_D_0024A608, f32, 0xC);
        FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
        FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
        FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
        FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
        FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
        FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
        FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
        FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
    }
    ((s16 (*)(u8 *)) F2_D_00750820[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0070C7D0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0070E6D0((u8 *)arg0, 0, 0xA);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x4B, 1);
        break;
    case 1:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_0070DE40((u8 *)arg0, 1, 2);
        }
        break;
    }
}


void F2_func_0070C880(Thing *arg0) {
    f32 temp_f1;
    u8 *temp_s0;

    temp_s0 = arg0->target;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0070E6D0((u8 *)arg0, 2, 0xC);
        arg0->unkB1E = 0;
        arg0->parts[0x21] &= 0xFE;
        if (F2_func_0070FA20((u8 *)arg0) != 0) {
            func_005A9960(arg0, 0x4C, 1);
            return;
        }
        func_005A9960(arg0, 0x4D, 1);
        break;
    case 1:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_0070DA60(arg0);
            return;
        }
        if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
            arg0->unkC94 |= 0x2000;
            F2_func_0070DE40((u8 *)arg0, 2, 2);
            return;
        }
        if (temp_s0 != NULL) {
            temp_f1 = arg0->layers[0].unk0;
            if (!(temp_f1 < 140.0f) && (temp_f1 <= 170.0f)) {
                arg0->rot[1] += func_006034E0((s16)((s16)(F2_func_00710070((u8 *)arg0, (s32)temp_s0))), arg0->unkBDC);
            }
        }
        break;
    }
}


void F2_func_0070CA10(Thing *arg0) {
    u8 temp_a2;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    arg0->unkC94 |= 0x2000;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        if ((temp_s0 == NULL) || (FIELD(temp_s0, u8, 0x54B) != 0xB0)) {
            F2_func_0070DA60(arg0);
            return;
        }
        if (D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) {
            if (arg0->unk520 != 0xE) {
                if (arg0->unk520 == 0xF) {
                    arg0->act[2] = 2;
                    arg0->unkE = 4;
                    F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
                    return;
                }
                arg0->act[2] += 1;
                arg0->unkB1E = 0;
                F2_func_0070E6D0((u8 *)arg0, 2, 0xC);
                return;
            }
            arg0->act[2] = 2;
            arg0->unkE = 4;
            F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
            return;
        }
        arg0->act[2] += 1;
        arg0->unkB1E = 0;
        F2_func_0070E6D0((u8 *)arg0, 2, 0xC);
        break;
    case 1:
        if (!(arg0->layers[0].unk0 < 192.0f)) {
            arg0->act[2] = temp_a2 + 1;
            FIELD(temp_s0, s8, 0xB36) = 0x62;
            F2_func_0070E6D0((u8 *)arg0, 2, 0xE);
            arg0->unkE = 4;
            return;
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    case 2:
        if (((s8)(func_00579C60(arg0))) == 0) {
            arg0->act[2] = 4;
            FIELD(temp_s0, s8, 0xB36) = 0x63;
            F2_func_0070E6D0((u8 *)arg0, 2, 0x10);
            return;
        }
        if (arg0->unkB1E != 4) {
            if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                arg0->act[2] = 4;
                F2_func_0070E6D0((u8 *)arg0, 2, 0x10);
                return;
            }
            if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) == 2) {
                arg0->unkE--;
                if (((s16)(arg0->unkE)) <= 0) {
                    arg0->act[2] = 3;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    arg0->unk10 = (s16)(0x708 / (s32)D_0023BF7C);
                    return;
                }
            }
        default:
            return;
        }
        arg0->act[2] = 4;
        F2_func_0070E6D0((u8 *)arg0, 2, 0x10);
        break;
    case 3:
        if (arg0->unkB1E == 0x62) {
            arg0->act[2] = 5;
            F2_func_0070E6D0((u8 *)arg0, 2, 0x12);
            return;
        }
        if (arg0->unkB1E == 4) {
            arg0->act[2] = 4;
            F2_func_0070E6D0((u8 *)arg0, 2, 0x10);
            return;
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        arg0->unk10--;
        if (((s16)(arg0->unk10)) < 0) {
            arg0->act[2] = 4;
            F2_func_0070E6D0((u8 *)arg0, 2, 0x10);
        }
        break;
    case 4:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            F2_func_0070DA60(arg0);
        }
        break;
    case 5:
        arg0->unk32 = 0xFF;
        if ((((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) && (((s8)(F2_func_0070F9B0((u8 *)arg0))) == 0)) {
            F2_func_0070DE40((u8 *)arg0, 1, 2);
        }
        break;
    }
}


void F2_func_0070D200(u8 *arg0) {
    *(D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)) |= 0x10;
}


void F2_func_0070D230(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, f32, 0xC8C) = (f32)FIELD(F2_D_0024A608, f32, 0);
        FIELD(arg0, f32, 0xC90) = (f32)FIELD(F2_D_0024A608, f32, 4);
        FIELD(arg0, f32, 0xC94) = (f32)FIELD(F2_D_0024A608, f32, 8);
        FIELD(arg0, f32, 0xC98) = (f32)FIELD(F2_D_0024A608, f32, 0xC);
        FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
        FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
        FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
        FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
        FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
        FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
        FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
        FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
        FIELD(arg0, s8, 0xBCA) = 0;
    }
    ((s16 (*)(u8 *)) F2_D_00750830[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0070D540(Thing *arg0) {
    s64 var_a2;
    s64 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0070E6D0((u8 *)arg0, 0, 0x1A);
        var_a2 = (s16)(((s32)((0x64 - ((s16)(arg0->unkBA3))) * 0x5A) / 100));
        var_v0 = (s64)var_a2 << 0x30;
        if (var_a2 < 0x19) {
            var_a2 = 0x19;
            var_v0 = (s64)0x19 << 0x30;
        }
        arg0->unkBA3 = 0x64 - (var_v0 >> 0x30);
        F2_func_0070FC40((u8 *)arg0, 1, var_a2);
        func_006050D0(arg0);
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        break;
    case 1:
        if ((((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) && (((s8)(F2_func_0070F9B0((u8 *)arg0))) == 0)) {
            F2_func_0070DE40((u8 *)arg0, 1, 0);
        }
        break;
    }
}


void F2_func_0070D670(Thing *arg0) {
    s32 temp_lo;
    s32 temp_lo_2;
    u8 *temp_v1_2;

    u8 temp_a1;

    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x301;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->hp = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
        FIELD((F2_D_00760670 + (arg0->set * 0x60)), s8, 0) = 0;
        func_00576690(arg0, 0x39);
        func_001B79B0(arg0, 0x32, 0);
        if ((arg0->unk520 == 0x18) || (arg0->unk520 == 0x19)) {
            if (!(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
                arg0->act[2] = 2;
                temp_lo = 0x3C / (s32)D_0023BF7C;
                arg0->unkE = (s16)temp_lo;
                arg0->unkC = (s16)temp_lo;
                F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
            } else {
                goto block_11;
            }
        } else {
block_11:
            F2_func_0070E6D0((u8 *)arg0, 0, 0x18);
        }
        if (!(F2_D_0048FFF8 & 0x80)) {
            func_005403E0(0x47, 1);
        }
        temp_lo_2 = 0x3C / (s32)D_0023BF7C;
        FIELD(arg0, s16, 0xD44) = (s16)temp_lo_2;
        FIELD(arg0, s16, 0xD42) = (s16)temp_lo_2;
        break;
    case 1:
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        if (!(arg0->layers[0].unk0 <= FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        F2_func_0070E6D0((u8 *)arg0, 0, 0x1C);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x21, 2, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x24, 3, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 4, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 5, 0.0f);
        break;
    case 3:
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        arg0->unkE = 0;
        arg0->unkC = 0;
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x1C, 1, 136.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x1C, 0, 136.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x21, 2, 156.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x24, 3, 8.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 4, 166.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 5, 162.0f);
        temp_v1_2 = D_004BEEF0[arg0->model->ids[4]];
        FIELD(temp_v1_2, f32, 0xC) = (f32)D_00239CF0;
        FIELD(temp_v1_2, f32, 8) = (f32)D_00239CF0;
        FIELD(temp_v1_2, f32, 4) = (f32)D_00239CF0;
        FIELD(temp_v1_2, s32, 0x2C) = 0;
        FIELD(temp_v1_2, s32, 0x28) = 0;
        FIELD(temp_v1_2, s32, 0x24) = 0;
        break;
    }
}


void F2_func_0070D990(u8 *arg0) {
    if (((s8)(F2_func_0070F9B0(arg0))) == 0) {
        FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
        FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
        if (D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) {
            if ((FIELD(arg0, s16, 0xD24) > 0) || (((s8)(F2_func_0070EFD0((Thing *) arg0))) == 0)) {
                goto block_5;
            }
        } else {
block_5:
            FIELD(arg0, u8, 8) = 1;
            FIELD(arg0, u8, 9) = (u8)((func_001ADEF0(1) & 0xFFFF & 7) ? 1 : 0);
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            F2_func_0070DE90((Thing *) arg0);
            FIELD(arg0, s8, 0xC54) = 1;
        }
    }
}


void F2_func_0070DA60(Thing *arg0) {
    s64 temp_a0;
    s64 temp_a0_2;
    u8 temp_s2;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if ((temp_s0 != NULL) && (((s8)(F2_func_0070F9B0((u8 *)arg0))) == 0) && ((arg0->unkBE8[0] = arg0->act[0], arg0->unkBE8[1] = arg0->act[1], arg0->act[2] = 0, arg0->act[3] = 0, temp_s2 = D_0048BF60.unk1D, (temp_s2 != func_001AF440((s32)arg0->scenario))) || ((s32)arg0->unkBAC[6] <= 0) || (((s8)(F2_func_0070EFD0(arg0))) == 0))) {
        if (FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA) {
            if ((arg0->unkBE8[0] == 2) && (arg0->unkBE8[1] == 3)) {
                F2_func_0070D990((u8 *)arg0);
            } else {
                F2_func_0070DD70((u8 *)arg0);
            }
            return;
        }
        if (arg0->unkBE8[0] == 2) {
            if (arg0->unkBD4 < 400.0f) {
                arg0->act[0] = 1;
                arg0->act[1] = 2;
                goto block_28;
            }
            goto block_15;
        }
block_15:
        if (func_005765B0(arg0, (DrawObjFull *) temp_s0, 0x8000, 400.0f) != 0) {
            if (((s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 5))) < 2) {
                var_v0 = 1;
                arg0->act[0] = 2;
                goto block_27;
            }
            arg0->act[0] = 2;
            arg0->act[1] = 0;
            goto block_28;
        }
        if (FIELD(arg0, s16, 0xD24) <= 0) {
            if (((s8)(F2_func_0070EFD0(arg0))) == 0) {
                var_v0 = 2;
                arg0->act[0] = 1;
                goto block_27;
            }
            goto block_29;
        }
        if (arg0->unkBD4 < 400.0f) {
            var_v0 = 2;
            arg0->act[0] = 1;
            goto block_27;
        }
        if (!(func_001916E0(arg0->pos, (f32 *) F2_D_00750850) <= 800.0f)) {
            F2_func_0070DD70((u8 *)arg0);
            return;
        }
        var_v0 = 3;
        arg0->act[0] = 1;
block_27:
        arg0->act[1] = var_v0;
block_28:
block_29:
        temp_a0 = (s16)(F2_func_00710070((u8 *)arg0, (s32)temp_s0));
        if (arg0->act[0] == 1) {
            if ((arg0->act[1] != 7) && ((temp_a0_2 = (s16)(temp_a0), ((temp_a0_2 < -0x6000) != 0)) || (temp_a0_2 >= 0x6001))) {
                arg0->act[3] = arg0->act[1];
                arg0->act[0] = 1;
                arg0->act[1] = 6;
            }
        }
        if (D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) {
            if (arg0->act[0] == 2) {
                arg0->act[0] = 1;
                arg0->act[1] = 2;
            }
        }
        F2_func_0070DE90(arg0);
        arg0->unkC36 = 1;
    }
}


void F2_func_0070DD70(u8 *arg0) {
    s64 temp_v1;

    if (D_0023BED8 <= 0) {
        F2_func_0070D990(arg0);
        return;
    }
    if (func_001916E0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (f32 *) F2_D_00750850) <= 500.0f) {
        F2_func_0070D990(arg0);
        return;
    }
    temp_v1 = (s16)((((s16)(func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (f32 *) F2_D_00750850))) - FIELD(arg0, s16, 0x92)));
    if (temp_v1 >= -0x4000) {
        if (temp_v1 < 0x4001) {
            F2_func_0070DE40(arg0, 1, 4);
            return;
        }
        goto block_8;
    }
block_8:
    F2_func_0070DE40(arg0, 1, 5);
}


void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_0070DE90((Thing *) arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_0070DE90(Thing *arg0) {
    s32 var_v1;

    arg0->unkE = 0;
    switch (arg0->act[0]) {
    case 1:
        switch (arg0->act[1]) {
        case 1:
        case 3:
            var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 300) + 0x12C) / (s32)D_0023BF7C;
            arg0->unkE = (s16)var_v1;
            break;
        case 2:
            var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C;
            arg0->unkE = (s16)var_v1;
            break;
        }
        break;
    case 2:
        if (arg0->act[1] == 3) {
            if ((arg0->unkBE8[0] == 2) && (arg0->unkBE8[1] == 3)) {
                var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x78) / (s32)D_0023BF7C;
            } else {
                var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C;
            }
            arg0->unkE = (s16)var_v1;
        }
        break;
    case 4:
        if (arg0->act[1] == 0) {
            var_v1 = ((s32)(((s16)(arg0->unkC2B)) * 0x3C) / (s32)D_0023BF7C) + ((s16)(func_00603260(arg0, arg0->unkC2A)));
            arg0->unkE = (s16)var_v1;
        }
        break;
    }
}


s32 F2_func_0070E070(Thing *arg0) {
    DrawObjFull *temp_v0;
    f32 temp_f1;
    s16 temp_a1;
    s32 var_v0;
    s64 temp_v1_2;
    s64 var_s1;
    s64 var_v1;
    s8 *var_v0_2;
    s8 var_a2;

    u8 temp_a0;

    var_s1 = 0;
    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    if (FIELD(arg0, s32, 0x138) == 0) {
        return 0;
    }
    D_006F74F0[arg0->pad140[1]](arg0, 0x2C);
    switch (arg0->pad120[0x1E]) {
    case 3:
        FIELD(arg0, f32, 0xD30) = F2_func_0070FAC0((u8 *)arg0, (s64)(s16)FIELD(arg0, s16, 0x138));
        F2_func_0070F800((u8 *)arg0);
        arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x1F, 2, 0.0f);
        func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x30, 0);
        func_005777B0(F2_D_0024A5F8, &arg0->padCD0[8]);
        return 0;
    case 4:
        if (arg0->hp <= 0) {
            var_s1 = 1;
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x20, 2, 0.0f);
            func_001B79B0(arg0, 0x32, 0);
            goto block_19;
        }
        temp_f1 = (f32)FIELD(arg0, s32, 0x138) * FIELD(arg0, f32, 0xD30);
        FIELD(arg0, s32, 0x138) = (s32)temp_f1;
        if (temp_f1 <= 0.0f) {
            return 0;
        }
        if (((s8)(func_0060F0C0(arg0, temp_v0, 0x3E8))) == 1) {
            var_s1 = (s8)(1);
        }
        FIELD((F2_D_00760670 + (arg0->set * 0x60)), s8, 0) = 1;
        func_00576690(arg0, 0x39);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x20, 2, 0.0f);
        func_001B79B0(arg0, 0x18, 0);
block_19:
        var_v1 = (s64)var_s1 << 0x38;
        if (FIELD(arg0, s32, 0x138) > 0) {
            func_006352F0(temp_v0);
            var_v1 = (s64)var_s1 << 0x38;
        }
        var_a2 = 1;
        temp_v1_2 = var_v1 >> 0x38;
        if (temp_v1_2 == 1) {
            var_v0_2 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
            goto block_25;
        }
        var_a2 = 2;
        if (temp_v1_2 == 2) {
            var_v0_2 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
block_25:
            *var_v0_2 = var_a2;
        }
        var_v0 = 2;
        arg0->unkBE8[0] = arg0->act[0];
        arg0->unkBE8[1] = arg0->act[1];
        temp_a0 = arg0->act[0];
        if (temp_a0 == 2) {
            if (arg0->act[1] == 2) {
                if (arg0->act[2] < 2) {
                    if (arg0->unkB24 != NULL) {
                        FIELD(arg0->unkB24, s8, 0xB36) = 6;
                    }
                    func_00635610(arg0);
                    return 0;
                }

                return var_v0;
            }
            if (temp_v1_2 == 1) {
                arg0->act[0] = 4;
                arg0->act[1] = 2;
                goto block_53;
            }
            if (temp_v1_2 == 2) {
                arg0->act[0] = 4;
                goto block_52;
            }

            return var_v0;
        }
        if (temp_a0 == 4) {
            if ((temp_v1_2 == 1) && (arg0->act[1] == 0)) {
                arg0->act[0] = 4;
                arg0->act[1] = 2;
                goto block_53;
            }
            return 2;
        }
        if ((arg0->act[1] == 5) || (temp_a1 = arg0->unk520, (temp_a1 == 8)) || (temp_a1 == 9)) {
            return 2;
        }
        if (temp_v1_2 == 1) {
            arg0->act[0] = 4;
            arg0->act[1] = 2;
            goto block_53;
        }
        if (temp_v1_2 == 2) {
            arg0->act[0] = 4;
block_52:
            arg0->act[1] = 0;
block_53:
            arg0->act[2] = 0;
            var_v0 = 1;
            arg0->act[3] = 0;
        }
        return var_v0;
    default:
        if (F2_func_0070FC40((u8 *)arg0, 0, (s64)(s16)FIELD(arg0, s16, 0x138)) != 0) {
            var_s1 = 2;
        }
        func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x30, 0);
        if (((s8)(var_s1)) != 2) {
            return 0;
        }
        goto block_19;
    }
}


void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2) {
    f32 var_f20;
    s16 temp_a0;
    s32 var_a2;

    s32 var_s0;

    var_s0 = arg2;
    temp_a0 = FIELD(arg0, s16, 0x520);
    var_f20 = 0.0f;
    var_a2 = F2_D_00750AC0[temp_a0] & 1;
    if (((temp_a0 == 2) || (temp_a0 == 3)) && (FIELD(arg0, f32, 0x1E4) < (0.5f * FIELD(arg0, f32, 0x1E8)))) {
        var_a2 ^= 1;
    }
    switch (arg1) {
    case 0:
        var_s0 += var_a2;
        break;
    case 1:
        var_s0 = 2;
        switch (temp_a0) {
        case 0:
            break;
        case 1:
            var_s0 = 3;
            break;
        case 3:
            var_s0 = 0;
            break;
        case 2:
            var_s0 = 1;
            break;
        default:
            var_s0 = var_a2 + 2;
            break;
        }
        if ((var_s0 == 0) || (var_s0 == 1)) {
            FIELD(arg0, s16, 0x12) = (s16)(0x3C / (s32)D_0023BF7C);
        }
        break;
    case 2:
        var_s0 += var_a2;
        if (var_s0 != 0x10) {
            if (var_s0 == 0x11) {
                goto block_25;
            }
        } else {
block_25:
            var_f20 = 194.0f;
        }
        break;
    case 3:
        var_s0 += var_a2;
        if (((var_s0 == 0x16) || (var_s0 == 0x17)) && (temp_a0 == var_s0)) {
            var_f20 = 4.0f;
        }
        break;
    }
    FIELD(arg0, s8, 0xC55) = arg1;
    F2_func_0070E4B0((DrawObjFull *) arg0, (s16)var_s0, 1, var_f20);
    F2_func_0070E4B0((DrawObjFull *) arg0, (s16)var_s0, 0, var_f20);
}


s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0) {
    s32 var_s1;
    s64 temp_s0;

    u16 temp_v1;

    var_s1 = 0;
    func_00543410(arg0, fparg0);
    func_0055BE60(arg0, 1, fparg0);
    temp_s0 = (s8)(func_0055BE60(arg0, 0, fparg0));
    if ((((s8)(func_0055BE60(arg0, 2, 1.0f))) > 0) && ((temp_v1 = FIELD(arg0, u16, 0x232), (temp_v1 == 0xC9)) || (temp_v1 == 0xCA))) {
        F2_func_0070E4B0(arg0, 0x1E, 2, 0.0f);
    }
    if (FIELD(arg0, u8, 0xC55) == 1) {
        if ((arg0->unk520 == 0) || (arg0->unk520 == 1)) {
            arg0->unk12--;
            if (((s16)(arg0->unk12)) < 0) {
                var_s1 = 1;
            }
        } else if (((s8)(temp_s0)) > 0) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            F2_func_0070E6D0((u8 *)arg0, 1, (s32)arg0->unk520);
        }
    }
    return temp_s0;
}


void F2_func_0070E9D0(u8 *arg0) {
    if (FIELD(arg0, u8, 8) == 4) {
        if (FIELD(arg0, u8, 9) == 2) {
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x1C, 1, 136.0f);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x1C, 0, 136.0f);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x21, 2, 156.0f);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x24, 3, 8.0f);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 4, 166.0f);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x28, 5, 162.0f);
            return;
        }
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x18, 1, 136.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x18, 0, 136.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x1E, 2, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x23, 3, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x25, 4, 0.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x26, 5, 0.0f);
        return;
    }
    F2_func_0070E4B0((DrawObjFull *) arg0, 0, 1, 0.0f);
    F2_func_0070E4B0((DrawObjFull *) arg0, 0, 0, 0.0f);
    F2_func_0070E4B0((DrawObjFull *) arg0, 0x1E, 2, 0.0f);
    F2_func_0070E4B0((DrawObjFull *) arg0, 0x23, 3, 0.0f);
    F2_func_0070E4B0((DrawObjFull *) arg0, 0x25, 4, 0.0f);
    F2_func_0070E4B0((DrawObjFull *) arg0, 0x26, 5, 0.0f);
}


void F2_func_0070EBA0(u8 *arg0) {
    DrawObjFull *var_a2;

    DrawObjFull *var_a2_2;

    if (FIELD(arg0, DrawObjFull *, 0xD38) == NULL) {
        var_a2 = D_0023BDF4;
loop_6:
        if (var_a2 != NULL) {
            if ((var_a2->active != 0) && (var_a2->kind == 0xF)) {
                FIELD(arg0, DrawObjFull *, 0xD38) = var_a2;
            } else {
                var_a2 = var_a2->next;
                goto loop_6;
            }
        }
    }
    if (FIELD(arg0, DrawObjFull *, 0xD3C) == NULL) {
        var_a2_2 = D_0023BDF4;
        while (var_a2_2 != NULL) {
            if ((var_a2_2->active != 0) && (var_a2_2->kind == 0x2A)) {
                FIELD(arg0, DrawObjFull *, 0xD3C) = var_a2_2;
                return;
            }
            var_a2_2 = var_a2_2->next;
        }
    }
}


void F2_func_0070EC30(DrawObjFull *arg0) {
    DrawObjFull *var_s0;
    f32 temp_f0;
    f32 var_f20;
    s16 temp_v1;
    s16 var_a1;
    s16 var_a1_2;
    s32 temp_s4;
    s32 var_s4;
    s64 temp_s3;
    s64 var_a1_3;
    u64 var_s1;
    u64 var_s2;
    u8 temp_a0;
    u8 temp_a0_2;

    u8 temp_v1_2;

    if (FIELD(arg0, u8, 0xBC8) == 0) {
        if (((s8)(func_0055BE60(arg0, 4, 1.0f))) > 0) {
            temp_a0 = FIELD(arg0, u8, 0xBC6);
            var_a1 = 0x25;
            if (temp_a0 != 0x29) {
                var_a1 = 0x25;
                if (temp_a0 != 0x26) {
                    var_a1 = 0x25;
                    if (temp_a0 != 0x25) {
                        if (temp_a0 != 0x27) {
                            return;
                        }
                        F2_func_0070E4B0(arg0, var_a1, 4, 0.0f);
                        goto block_15;
                    }
                    var_a1 = 0x26;
                    F2_func_0070E4B0(arg0, var_a1, 4, 0.0f);
                    goto block_15;
                }
                F2_func_0070E4B0(arg0, var_a1, 4, 0.0f);
                goto block_15;
            }
            F2_func_0070E4B0(arg0, var_a1, 4, 0.0f);
            goto block_15;
        }
        goto block_15;
    }
    FIELD(arg0, u8, 0xBC8) = 0;
block_15:
    if (FIELD(arg0, u8, 0xBC9) == 0) {
        if (((s8)(func_0055BE60(arg0, 5, 1.0f))) > 0) {
            temp_a0_2 = FIELD(arg0, u8, 0xBC7);
            var_a1_2 = 0x26;
            if (temp_a0_2 != 0x29) {
                var_a1_2 = 0x26;
                if (temp_a0_2 != 0x26) {
                    if ((temp_a0_2 != 0x25) && (temp_a0_2 != 0x27)) {
                        return;
                    }
                    F2_func_0070E4B0(arg0, var_a1_2, 5, 0.0f);
                    goto block_28;
                }
                var_a1_2 = 0x25;
                F2_func_0070E4B0(arg0, var_a1_2, 5, 0.0f);
                goto block_28;
            }
            F2_func_0070E4B0(arg0, var_a1_2, 5, 0.0f);
            goto block_28;
        }
        goto block_28;
    }
    FIELD(arg0, u8, 0xBC9) = 0;
block_28:
    if (arg0->unk544 > 0) {
        if (D_0048BF60.unk1D == func_001AF440((s32)arg0->unk1E2)) {
            temp_v1 = FIELD(arg0, s16, 0xD40);
            if (temp_v1 >= 0) {
                FIELD(arg0, s16, 0xD40) = (s16)(temp_v1 - 1);
            }
            if ((FIELD(arg0, s16, 0xD40) < 0) && (arg0->act[0] == 1) && (arg0->act[1] < 4)) {
                var_f20 = 300.0f;
                var_s1 = -1;
                var_s0 = D_00476DD0;
                var_s2 = 0;
                while (var_s2 < (u32)D_0023BE14) {
                    if ((var_s0->active != 0) && (var_s0->visible != 0) && !(var_s0->unkBA0 & 0x8DC8) && (func_00634640(var_s0, 0) == 0)) {
                        temp_s3 = (s16)(F2_func_00710070((u8 *)arg0, (s32)var_s0));
                        var_a1_3 = (s64)var_s2 << 0x38;
                        if (temp_s3 >= -0x3FFF) {
                            if (temp_s3 >= 0x4000) {
                                var_a1_3 = (s64)var_s2 << 0x38;
                                goto block_43;
                            }
                        } else {
block_43:
                            temp_f0 = func_00579440((Thing *) arg0, (s8)(var_a1_3 >> 0x38));
                            if (temp_f0 < var_f20) {
                                var_f20 = temp_f0;
                                var_s4 = temp_s3 < 0;
                                var_s1 = var_s2;
                            }
                        }
                    }
                    var_s2 += 1;
                    var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
                }
                if ((s32)var_s1 >= 0) {
                    FIELD((F2_D_00760669 + (arg0->unkB98 * 0x60)), s8, 0) = var_s4 + 1;
                    func_00576690((Thing *) arg0, 0x34);
                }
            }
        }
        temp_v1_2 = FIELD((F2_D_00760669 + (arg0->unkB98 * 0x60)), u8, 0);
        if ((s32)temp_v1_2 > 0) {
            temp_s4 = temp_v1_2 - 1;
            F2_func_0070E4B0(arg0, 0x27, (temp_s4 + 4) & 0xFFFF, 0.0f);
            arg0->unkF4[0x21] &= 0xFE;
            func_005A9960((Thing *) arg0, temp_s4 + 0xB2, 1);
            FIELD((F2_D_00760669 + (arg0->unkB98 * 0x60)), s8, 0) = 0;
            FIELD(arg0, s16, 0xD40) = (s16)(0xF0 / (s32)D_0023BF7C);
        }
    }
}


s32 F2_func_0070EFD0(Thing *arg0) {
    DrawObjFull *var_s0;
    f32 temp_f0;
    f32 var_f20;
    s32 var_v0;
    s64 temp_v1;
    u64 var_s1;
    u64 var_s2;

    u8 temp_s2;

    var_s1 = -1;
    var_f20 = (f32)0x2710;
    temp_s2 = D_0048BF60.unk1D;
    var_s0 = D_00476DD0;
    if (temp_s2 != func_001AF440((s32)arg0->scenario)) {
        return 0;
    }
    var_s2 = 0;
    while (var_s2 < (u32)D_0023BE14) {
        if ((var_s0->active != 0) && (var_s0->visible != 0) && !(var_s0->unkBA0 & 0x8DC8) && (func_00634640(var_s0, 0) == 0)) {
            temp_f0 = func_00579440(arg0, (s8)((s8)(var_s2)));
            if (temp_f0 < var_f20) {
                var_f20 = temp_f0;
                var_s1 = var_s2;
            }
        }
        var_s2 += 1;
        var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
    }
    if ((s32)var_s1 >= 0) {
        temp_v1 = (s16)(F2_func_00710070((u8 *)arg0, (s32) &D_00476DD0[var_s1]));
        if ((temp_v1 < -0x5FFF) || (temp_v1 >= 0x6000)) {
            F2_func_0070DE40((u8 *)arg0, 2, 3);
        } else if (temp_v1 >= -0x2000) {
            if (temp_v1 < 0x2001) {
                F2_func_0070DE40((u8 *)arg0, 1, 7);
                arg0->act[2] = 0xA;
            } else {
                goto block_19;
            }
        } else {
block_19:
            F2_func_0070DE40((u8 *)arg0, 1, 7);
        }
        arg0->act[3] = var_s1 & 3;
        if (arg0->unkBAC[6] == 0) {
            arg0->unkBAC[6] = 1;
        }
        return 1;
    }
    var_v0 = 0;
    if ((s32)arg0->unkBAC[6] > 0) {
        F2_func_0070DE40((u8 *)arg0, 2, 3);
        arg0->act[3] = 4;
        var_v0 = 1;
        if (arg0->unkBAC[6] == 0) {
            arg0->unkBAC[6] = 1;
            var_v0 = 1;
        }
    }
    return var_v0;
}


s32 F2_func_0070F1C0(Thing *arg0) {
    if (D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) {
        
                return 0;
    }
    if (arg0->act[0] == 0) {
        return 0;
    }
    if (arg0->hp <= 0) {
        
                return 0;
    }
    if ((F2_D_0048FFF8 & 0x200000) && (!(F2_D_00490038 & 0x200000) && !(F2_D_0048FFF8 & 0x10000000))) {
        func_005403E0(0x5C, 1);
        FIELD(arg0, f32, 0xD30) = F2_func_0070FAC0((u8 *)arg0, 0x270F);
        F2_func_0070FC40((u8 *)arg0, 0, 0x270F);
        if ((arg0->act[0] == 2) && (arg0->act[1] == 2)) {
            if (arg0->unkB24 != NULL) {
                FIELD(arg0->unkB24, s8, 0xB36) = 6;
            }
            func_00635610(arg0);
        }
        arg0->unkBE8[0] = arg0->act[0];
        arg0->unkBE8[1] = arg0->act[1];
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 1;
        arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
        func_00576690(arg0, 3);
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        return 1;
    }
    return 0;
}


void F2_func_0070F340(DrawObjFull *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f2_2;
    s16 temp_v0;
    s16 temp_v0_4;
    s16 temp_v0_5;
    u8 *temp_a0;
    u8 *temp_v0_3;
    u8 *temp_v0_6;

    u8 var_v0;

    func_0055BE60(arg0, 3, 1.0f);
    temp_v0 = FIELD(arg0, s16, 0xD26);
    if (temp_v0 > 0) {
        FIELD(arg0, s16, 0xD26) = (s16)(temp_v0 - 1);
        FIELD(arg0, f32, 0xD28) += (*(f32 *)&arg0->unkD28);
        if ((!((*(f32 *)&arg0->unkD28) <= 0.0f) && !(FIELD(arg0, f32, 0xD28) <= (*(f32 *)&arg0->unkD2C))) || (((*(f32 *)&arg0->unkD28) < 0.0f) && (FIELD(arg0, f32, 0xD28) < (*(f32 *)&arg0->unkD2C)))) {
            FIELD(arg0, f32, 0xD28) = (*(f32 *)&arg0->unkD2C);
            FIELD(arg0, s16, 0xD26) = 0;
        }
        if ((arg0->unk544 > 0) && (FIELD(arg0, s16, 0xD26) == 0)) {
            F2_func_0070E4B0(arg0, 0x23, 3, 0.0f);
        }
    }
    temp_a0 = F2_D_00760670 + (arg0->unkB98 * 0x60);
    if (*temp_a0 != 0) {
        if ((arg0->act[0] != 3) && (arg0->act[0] != 4)) {
            if (FIELD(arg0, f32, 0xD28) == 0.0f) {
                *temp_a0 = 0;
                func_00576690((Thing *) arg0, 0x39);
                if (D_0048BF60.unk1D == func_001AF440((s32)arg0->unk1E2)) {
                    FIELD(arg0, s16, 0xD24) = 0;
                    if (arg0->act[0] == 2) {
                        if (arg0->act[1] == 3) {
                            FIELD(arg0, s8, 0xBCA) = 2;
                        } else {
                            goto block_18;
                        }
                    } else {
block_18:
                        FIELD(arg0, s8, 0xBCA) = 3;
                    }
                }
            }
            if (!((*(f32 *)&arg0->unkD2C) <= 0.0f) && (FIELD(arg0, s16, 0xD26) <= 0)) {
                arg0->unkC--;
                if (((s16)(arg0->unkC)) < 0) {
                    arg0->unkD2C = (s32)float_bits(F2_func_0070FAC0((u8 *)arg0, -0xA));
                    F2_func_0070F800((u8 *)arg0);
                    arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
                }
            }
        }
    }
    if ((*(f32 *)&arg0->unkD2C) < 1.0f) {
        var_v0 = 0x2E;
        if (FIELD((F2_D_00760670 + (arg0->unkB98 * 0x60)), u8, 0) != 0) {
            goto block_26;
        }
        arg0->unk550[1] = 0x2E;
    } else {
block_26:
        var_v0 = 0x32;
        arg0->unk550[1] = 0x31;
    }
    arg0->unk552 = var_v0;
    temp_f2_2 = FIELD(arg0, f32, 0xD28);
    if (!(temp_f2_2 <= 0.0f)) {
        func_0018F980(0.5f + (4.0f * temp_f2_2), (f32 *)(FIELD(arg0->model, s32, 0x8E4) + 0x40));
    }
    if (arg0->unk544 > 0) {
        temp_f20 = D_00239D24 + (0.25f * FIELD(arg0, f32, 0xD28));
        var_f0 = D_00239D7C * func_00191B60(FIELD(arg0, f32, 0xC5C));
        if (var_f0 < F2_D_002492B8) {
            var_f0 = F2_D_002492B8;
        }
        temp_f0 = temp_f20 + var_f0;
        temp_v0_3 = D_004BEEF0[FIELD(arg0->model, u16, 0x10)];
        FIELD(temp_v0_3, f32, 0x2C) = temp_f0;
        FIELD(temp_v0_3, f32, 0x28) = temp_f0;
        FIELD(temp_v0_3, f32, 0x24) = temp_f0;
        if ((s32)D_0023BF7C >= 0) {
            var_f2 = (f32)D_0023BF7C;
        } else {
            var_f2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        temp_f1 = FIELD(arg0, f32, 0xC5C) + (F2_D_002492BC * var_f2);
        FIELD(arg0, f32, 0xC5C) = temp_f1;
        if (!(temp_f1 <= F2_D_0024928C)) {
            FIELD(arg0, f32, 0xC5C) = 0.0f;
        }
    } else {
        temp_v0_4 = FIELD(arg0, s16, 0xD42);
        if (temp_v0_4 > 0) {
            var_f1 = D_00239CF0;
            var_f2_2 = 0.0f;
            FIELD(arg0, s16, 0xD42) = (s16)(temp_v0_4 - 1);
            temp_v0_5 = FIELD(arg0, s16, 0xD44);
            if (temp_v0_5 > 0) {
                temp_f3 = (f32)temp_v0_5;
                var_f1 = D_00239CF0 + ((F2_D_0024924C * (f32)FIELD(arg0, s16, 0xD42)) / temp_f3);
                var_f2_2 = 0.5f / temp_f3;
            }
            temp_v0_6 = D_004BEEF0[FIELD(arg0->model, u16, 0x10)];
            FIELD(temp_v0_6, f32, 0xC) = var_f1;
            FIELD(temp_v0_6, f32, 8) = var_f1;
            FIELD(temp_v0_6, f32, 4) = var_f1;
            var_f1_2 = FIELD(temp_v0_6, f32, 0x24) - var_f2_2;
            if (var_f1_2 < 0.0f) {
                var_f1_2 = 0.0f;
            }
            FIELD(temp_v0_6, f32, 0x2C) = var_f1_2;
            FIELD(temp_v0_6, f32, 0x28) = var_f1_2;
            FIELD(temp_v0_6, f32, 0x24) = var_f1_2;
        }
    }
    if (D_0048BF60.unk1D != func_001AF440((s32)arg0->unk1E2)) {
        arg0->unkD2C = (s32)float_bits(F2_func_0070FAC0((u8 *)arg0, 0));
        if ((arg0->act[2] != 0) && (FIELD(arg0, s16, 0xD26) <= 0) && ((*(f32 *)&arg0->unkD2C) != FIELD(arg0, f32, 0xD28))) {
            F2_func_0070F800((u8 *)arg0);
            arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
        }
    }
}


f32 F2_func_0070F800(u8 *arg0) {
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;

    f32 var_f1_2;

    var_f0 = 0.0f;
    temp_f2 = FIELD(arg0, f32, 0xD30) - FIELD(arg0, f32, 0xD28);
    if (temp_f2 != 0.0f) {
        if (!(temp_f2 <= 0.0f)) {
            if ((s32)D_0023BF7C >= 0) {
                var_f1 = (f32)D_0023BF7C;
            } else {
                var_f1 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            var_f0_2 = D_00239D1C * var_f1;
        } else {
            if ((s32)D_0023BF7C >= 0) {
                var_f1_2 = (f32)D_0023BF7C;
            } else {
                var_f1_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            var_f0_2 = F2_D_00249260 * var_f1_2;
        }
        FIELD(arg0, f32, 0xD2C) = var_f0_2;
        FIELD(arg0, s16, 0xD26) = (s16)(((s16)((s32)(temp_f2 / FIELD(arg0, f32, 0xD2C)))) + 1);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x22, 3, 0.0f);
    }
    return var_f0;
}


s32 F2_func_0070F8F0(u8 *arg0) {
    s16 temp_a1;
    s16 temp_v1;
    s16 temp_v1_2;
    s64 var_a2;
    s64 var_a2_2;
    s64 var_a2_3;
    u8 *temp_v0;

    u8 *temp_v0_2;

    temp_v1 = FIELD(arg0, s16, 0x520);
    if ((temp_v1 == 0) || (temp_v1 == 1)) {
        temp_v0 = FIELD(arg0, u8 *, 0xD38);
        var_a2 = 0;
        if (temp_v0 == NULL) {
            var_a2_2 = (s64)1 << 0x38;
            goto block_7;
        }
        temp_a1 = FIELD(temp_v0, s16, 0x520);
        if ((temp_a1 != 1) && (temp_a1 != 2)) {
            var_a2_2 = (s64)1 << 0x38;
block_7:
            var_a2 = var_a2_2 >> 0x38;
        }
        temp_v0_2 = FIELD(arg0, u8 *, 0xD3C);
        if (temp_v0_2 == NULL) {
            var_a2_3 = (var_a2 + 1) << 0x38;
            goto block_13;
        }
        temp_v1_2 = FIELD(temp_v0_2, s16, 0x520);
        if ((temp_v1_2 != 1) && (temp_v1_2 != 2)) {
            var_a2_3 = (var_a2 + 1) << 0x38;
block_13:
            var_a2 = var_a2_3 >> 0x38;
        }
        if (((s8)(var_a2)) == 2) {
            return 1;
        }

        return 0;
    }
    return 0;
}


s32 F2_func_0070F9B0(u8 *arg0) {
    if (FIELD(arg0, s16, 0x540) <= 0) {
        F2_func_0070DE40(arg0, 4, 2);
        return 1;
    }
    if (F2_func_0070FC40(arg0, 0, 0) != 0) {
        F2_func_0070DE40(arg0, 4, 0);
        return 1;
    }
    return 0;
}


s32 F2_func_0070FA20(u8 *arg0) {
    f32 temp_f1;

    f32 temp_f1_2;

    temp_f1 = FIELD(arg0, f32, 0x38);
    if (temp_f1 < (f32)0x186A) {
        return 0;
    }
    if (!(temp_f1 <= (f32)0x1AC2)) {
        return 0;
    }
    temp_f1_2 = FIELD(arg0, f32, 0x40);
    if (temp_f1_2 < (f32)0x1996) {
        return 0;
    }
    return (s8)((((temp_f1_2 <= (f32)0x1BEE) ? 0 : 1) ^ 1));
}


s32 F2_func_0070FC40(u8 *arg0, s32 arg1, s32 arg2) {
    Thing *temp_s1;
    s16 temp_s0;
    s32 temp_lo;
    s32 var_s2;
    s32 var_v0;
    s64 temp_v1;
    s64 var_a2;

    s64 var_v0_2;

    var_a2 = arg2;
    temp_s1 = FIELD(arg0, Thing *, 0xD3C);
    var_s2 = 0;
    if (temp_s1 == NULL) {
        return 0;
    }
    temp_v1 = (s16)(var_a2);
    if (temp_v1 != 0) {
        if (arg1 == 0) {
            temp_s0 = temp_s1->hp;
            var_v0 = 0;
            if (temp_s0 != 0x7FFF) {
                FIELD(temp_s1, s32, 0x138) = (s32)temp_v1;
                temp_s1->hp -= var_a2;
                if (temp_s1->hp < 0) {
                    var_v0_2 = 0;
                } else {
                    var_v0_2 = (s16)(((temp_s1->maxHp >= temp_s1->hp) ? temp_s1->hp : temp_s1->maxHp));
                }
                temp_s1->hp = (s16)var_v0_2;
                if ((D_0048BF60.unk1D != func_001AF440((s32)temp_s1->scenario)) && (temp_s1->hp <= 0)) {
                    temp_s1->hp = 1;
                }
                if ((temp_s0 > 0) && (temp_s1->hp <= 0)) {
                    var_s2 = 1;
                }
                if (temp_s0 != temp_s1->hp) {
                    func_00576690(temp_s1, 8);
                }
                goto block_22;
            }
        } else {
            if (temp_v1 < 0x19) {
                var_a2 = 0x19;
            }
            temp_lo = (s32)(((s16)(var_a2)) * FIELD((D_0071A04E + (temp_s1->set * 0x60)), s16, 0)) / 100;
            temp_s1->maxHp = (s16)temp_lo;
            temp_s1->hp = (s16)temp_lo;
            goto block_22;
        }
    } else {
        if (temp_s1->hp <= 0) {
            var_s2 = 1;
        }
block_22:
        var_v0 = var_s2;
    }
    return var_v0;
}


void F2_func_0070FDC0(Thing *arg0, s32 arg1) {
    DrawObjFull *var_a3;

    DrawObjFull *var_s0;

    var_a3 = D_0023BDF4;
    var_s0 = NULL;
loop_6:
    if (var_a3 != NULL) {
        if ((var_a3->active != 0) && (var_a3->kind == 0x3E) && (var_a3->unk4[0] == (arg1 & 0xFF))) {
            var_s0 = var_a3;
        } else {
            var_a3 = var_a3->next;
            goto loop_6;
        }
    }
    if (var_s0 != NULL) {
        var_s0->unkE = arg0->unkE - 1;
        var_s0->unk94 = 0;
        var_s0->unk92 = 0;
        var_s0->unk90 = 0;
        if (arg0->unkC38 < (u32)D_0023BE14) {
            var_s0->unk92 = func_00579590(arg0, (s8)((s8)(arg0->unkC38)));
        }
        var_s0->act[0] = 3;
        var_s0->act[3] = 0;
        var_s0->act[2] = 0;
        var_s0->act[1] = 0;
    }
}


void F2_func_0070FE80(Thing *arg0, s32 arg1) {
    u8 frame[0x50];
    DrawObjFull *var_a2;
    DrawObjFull *var_s0;
    f32 var_f0;
    s64 temp_v1_2;
    s64 var_s1;

    u8 *temp_v1;

    var_a2 = D_0023BDF4;
    var_s0 = NULL;
loop_6:
    if (var_a2 != NULL) {
        if ((var_a2->active != 0) && (var_a2->kind == 0x3E) && (var_a2->unk4[0] == ((s32)(arg1 & 0xFF) % 6))) {
            var_s0 = var_a2;
        } else {
            var_a2 = var_a2->next;
            goto loop_6;
        }
    }
    if (var_s0 != NULL) {
        var_s0->unkE = 0x12C;
        if (arg0->unkC38 < (u32)D_0023BE14) {
            var_s1 = (s16)(F2_func_00710070((u8 *)arg0, (s32) &D_00476DD0[arg0->unkC38]));
            temp_v1 = (u8 *)((u8 *)D_00476DD0->unk38 + (arg0->unkC38 * 0x1100));
            FIELD((frame + 0x40), f32, 0) = FIELD(temp_v1, f32, 0);
            FIELD((frame + 0x40), f32, 4) = (f32)FIELD(temp_v1, f32, 4);
            FIELD((frame + 0x40), f32, 8) = (f32)FIELD(temp_v1, f32, 8);
        } else {
            FIELD(frame, s32, 0x44) = 0;
            FIELD(frame, s32, 0x48) = 0xC42F0000;
            FIELD(frame, f32, 0x40) = 0.0f;
            var_s1 = -0x8000;
            func_00191590((f32 *)(frame + 0x40), (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->pos));
        }
        temp_v1_2 = (s16)(var_s1);
        if ((temp_v1_2 < -0x4000) || (temp_v1_2 >= 0x4001)) {
            var_f0 = FIELD((frame + 0x40), f32, 8);
            FIELD(var_s0, f32, 0xC60) = (f32)FIELD((frame + 0x40), f32, 0);
            FIELD(var_s0, f32, 0xC64) = (f32)FIELD((frame + 0x40), f32, 4);
        } else {
            var_f0 = FIELD(arg0, f32, 0xD20);
            FIELD(var_s0, f32, 0xC60) = (f32)FIELD(arg0, f32, 0xD18);
            FIELD(var_s0, f32, 0xC64) = (f32)FIELD(arg0, f32, 0xD1C);
        }
        FIELD(var_s0, f32, 0xC68) = var_f0;
        var_s0->unk4[1] = arg0->unkC38;
        var_s0->act[0] = 2;
        var_s0->act[3] = 0;
        var_s0->act[2] = 0;
        var_s0->act[1] = 0;
        func_001B79B0(arg0, 5, 0);
    }
}


s16 F2_func_00710070(u8 *arg0, s32 arg1) {
    s16 var_v0;

    var_v0 = FIELD(arg0, s16, 0xBF4);
    if (arg0 != NULL) {
        if (arg1 == 0) {
            return var_v0;
        }
        var_v0 = (s16)((s16)((((s16)(func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(arg1 + 0x38)))) - FIELD(arg0, s16, 0x92))));

        return var_v0;
    }
    return var_v0;
}


s32 F2_func_007100D0(u8 *arg0) {
    f32 temp_f0;
    s32 var_v0;

    u8 temp_v1;

    var_v0 = 0;
    if (FIELD(arg0, u8, 0xCDA) != 1) {
        return var_v0;
    }
    temp_v1 = FIELD(arg0, u8, 0xCDB);
    if (temp_v1 >= 8) {
        return var_v0;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 7: goto swNone_7;
    case 6: goto swNone_6;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_7:;
    func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
    FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
    if (temp_f0 <= 10.0f) {
        return 0;
    }
    if (temp_f0 < 500.0f) {
        FIELD(arg0, s8, 0xCE2) = 0;
        var_v0 = 1;
        ne_6:;
        return var_v0;
    }
    return 0;
    FIELD(arg0, s8, 0xCE2) = 0;
    var_v0 = 1;
swNone_6:;
    return var_v0;
}


void F2_func_00710190(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 8;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_007101B0(Thing *arg0) {
    u8 *temp_v1;

    if ((arg0 != NULL) && (arg0->active != 0) && (arg0->kind == 0x2C)) {
        if (arg0->hp <= 0) {
            return;
        }
        if (FIELD(arg0, f32, 0xD30) < 1.0f) {
            temp_v1 = FIELD(arg0, u8 *, 0xD38);
            if (temp_v1 != NULL) {
                FIELD(arg0, f32, 0xD30) = F2_func_0070FAC0((u8 *)arg0, (s16)(((s16)FIELD(temp_v1, s16, 0x542) / 10)));
                F2_func_0070F800((u8 *)arg0);
                arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
                F2_func_0070E4B0((DrawObjFull *) arg0, 0x1F, 2, 0.0f);
                func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x30, 0);
            }
        }
    }
}


void F2_func_007102B0(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
    case 0x65:
        func_00578DB0(0xC8, arg0, 0x35, 2, fparg0);
        func_00578DB0(0x186, arg0, 0x35, 2, fparg0);
        break;
    case 0x66:
        if (((arg0->maxHp < 0) ? (s32)(arg0->maxHp + 1) >> 1 : arg0->maxHp >> 1) < arg0->hp) {
            F2_func_00710C80(0x8C, (DrawObjFull *) arg0, 0, 0, fparg0);
            F2_func_00710C80(0x8E, (DrawObjFull *) arg0, 0, 1, fparg0);
            func_00579240(0x9E, arg0, 0, 0xCC, fparg0);
        } else {
            F2_func_00710C80(0x8C, (DrawObjFull *) arg0, 1, 0, fparg0);
            F2_func_00710C80(0x8E, (DrawObjFull *) arg0, 1, 1, fparg0);
            func_00579240(0x9E, arg0, 0, 0x1F, fparg0);
        }
        func_00578DB0(0x46, arg0, 0x35, 2, fparg0);
        func_00578DB0(0x9E, arg0, 1, 0, fparg0);
        func_00578DB0(0xD2, arg0, 0x35, 2, fparg0);
        F2_func_00710C10(0x9E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0x9E, (DrawObjFull *) arg0, 0xC2, 0xC, fparg0);
        break;
    case 0x67:
        func_00578DB0(0x46, arg0, 0x35, 2, fparg0);
        func_00578DB0(0xA6, arg0, 0, 0, fparg0);
        func_00578DB0(0xD2, arg0, 0x35, 2, fparg0);
        F2_func_00710C10(0xA6, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0xA6, (DrawObjFull *) arg0, 0x92, 6, fparg0);
        break;
    case 0x68:
        func_00578DB0(0x30, arg0, 2, 2, fparg0);
        func_00578DB0(0x40, arg0, 0, 0, fparg0);
        func_00578DB0(0x4A, arg0, 2, 2, fparg0);
        func_00578DB0(0x54, arg0, 1, 0, fparg0);
        F2_func_00710C10(0x54, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710C10(0x40, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0x30, (DrawObjFull *) arg0, 0x92, 0x26, fparg0);
        F2_func_00710D60(0x40, (DrawObjFull *) arg0, 0x92, 6, fparg0);
        F2_func_00710D60(0x4A, (DrawObjFull *) arg0, 0x92, 0x26, fparg0);
        F2_func_00710D60(0x54, (DrawObjFull *) arg0, 0x92, 0x22, fparg0);
        F2_func_00710D60(0x54, (DrawObjFull *) arg0, 0xC2, 0xC, fparg0);
        break;
    case 0x69:
        func_00578DB0(0x30, arg0, 2, 2, fparg0);
        func_00578DB0(0x40, arg0, 1, 0, fparg0);
        func_00578DB0(0x4A, arg0, 2, 2, fparg0);
        func_00578DB0(0x54, arg0, 0, 0, fparg0);
        F2_func_00710C10(0x40, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710C10(0x54, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0x30, (DrawObjFull *) arg0, 0x92, 0x26, fparg0);
        F2_func_00710D60(0x40, (DrawObjFull *) arg0, 0x92, 0x26, fparg0);
        F2_func_00710D60(0x4A, (DrawObjFull *) arg0, 0x92, 0x22, fparg0);
        F2_func_00710D60(0x4A, (DrawObjFull *) arg0, 0xC2, 0xC, fparg0);
        F2_func_00710D60(0x54, (DrawObjFull *) arg0, 0x92, 6, fparg0);
        break;
    case 0x6A:
    case 0x6B:
        func_00578DB0(0x14, arg0, 0x12, 0, fparg0);
        func_00578DB0(0x64, arg0, 0x12, 0, fparg0);
        F2_func_00710D60(0x14, (DrawObjFull *) arg0, 0xC2, 0, fparg0);
        break;
    case 0x6C:
    case 0x6D:
        func_00578DB0(0x34, arg0, 0x14, 0, fparg0);
        func_00578DB0(0x72, arg0, 0x14, 0, fparg0);
        func_00578DB0(0xC8, arg0, 0x35, 2, fparg0);
        F2_func_00710D60(0x34, (DrawObjFull *) arg0, 0xC2, 0, fparg0);
        break;
    case 0x6E:
        func_00578DB0(0x12, arg0, 0x35, 2, fparg0);
        func_00578DB0(0x70, arg0, 0, 0, fparg0);
        F2_func_00710C10(0x70, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0x70, (DrawObjFull *) arg0, 0x92, 6, fparg0);
        break;
    case 0x6F:
        F2_func_00710C80(0, (DrawObjFull *) arg0, 2, 0, fparg0);
        F2_func_00710C80(0, (DrawObjFull *) arg0, 2, 1, fparg0);
        func_00578DB0(0x68, arg0, 4, 0, fparg0);
        func_00578DB0(0x7C, arg0, 4, 0, fparg0);
        F2_func_00710C10(0x68, (DrawObjFull *) arg0, 1, fparg0);
        func_00578DB0(0x92, arg0, 0x11, 0, fparg0);
        break;
    case 0x71:
        func_00578DB0(0x24, arg0, 1, 0, fparg0);
        func_00578DB0(0x64, arg0, 0x35, 2, fparg0);
        F2_func_00710C10(0x24, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00710D60(0x24, (DrawObjFull *) arg0, 0xC2, 0xC, fparg0);
        break;
    case 0x78:
    case 0x79:
        func_00578DB0(2, arg0, 0x33, 2, fparg0);
        func_00578DB0(0x6E, arg0, 9, 0, fparg0);
        func_00578DB0(0xC8, arg0, 8, 0, fparg0);
        break;
    case 0x7A:
    case 0x7B:
        func_00578DB0(2, arg0, 0x33, 2, fparg0);
        func_00578DB0(0x9C, arg0, 0x17, 0, fparg0);
        func_00578DB0(0xAE, arg0, 0xB, 0, fparg0);
        F2_func_00710C10(0xAE, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00710D60(0xAE, (DrawObjFull *) arg0, 0x81, 0x1E, fparg0);
        F2_func_00710D60(0xAE, (DrawObjFull *) arg0, 0x81, 0x22, fparg0);
        break;
    case 0x7C:
    case 0x7D:
        func_00578DB0(0x1E, arg0, 0x16, 0, fparg0);
        func_00578DB0(0x6E, arg0, 0x35, 2, fparg0);
        break;
    case 0x7E:
    case 0x7F:
        func_00578DB0(0xA, arg0, 0x12, 0, fparg0);
        break;
    case 0x80:
    case 0x81:
        func_00578DB0(2, arg0, 0x37, 0, fparg0);
        func_00578DB0(0x1E, arg0, 0x11, 0, fparg0);
        func_00578DB0(0x3C, arg0, 0x11, 0, fparg0);
        func_00578DB0(0x5A, arg0, 0x11, 0, fparg0);
        func_00578DB0(0x6E, arg0, 0x11, 0, fparg0);
        func_00578DB0(0x82, arg0, 0x11, 0, fparg0);
        func_00578DB0(0x92, arg0, 0x11, 0, fparg0);
        break;
    case 0x82:
    case 0x83:
        func_00578DB0(0x5A, arg0, 0x35, 2, fparg0);
        break;
    }
    if (arg0->hp > 0) {
        if (((u16)arg0->layers[3].frame == 0x12D) && (func_00543460((DrawObjFull *) arg0, 3, 34.0f, fparg0) != 0)) {
            func_001B79B0(arg0, 0x13, 0);
        }
        if (FIELD(arg0, u16, 0x272) == 0x192) {
            if (func_00543460((DrawObjFull *) arg0, 4, 12.0f, fparg0) != 0) {
                func_001B79B0(arg0, 0x17, 0);
            } else if (func_00543460((DrawObjFull *) arg0, 4, 26.0f, fparg0) != 0) {
                func_001B79B0(arg0, 0x17, 0);
            }
        }
        if (FIELD(arg0, u16, 0x292) == 0x192) {
            if (func_00543460((DrawObjFull *) arg0, 5, 12.0f, fparg0) != 0) {
                func_001B79B0(arg0, 0x17, 0);
                return;
            }
            if (func_00543460((DrawObjFull *) arg0, 5, 26.0f, fparg0) != 0) {
                func_001B79B0(arg0, 0x17, 0);
            }
        }
    }
}


void F2_func_00710C10(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0) {
    u8 frame[0x30];

    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        FIELD(frame, s64, 0x28) = F2_D_0024A610;
        func_0058EC30(FIELD(((arg2 * 4) + (s32)frame), f32, 0x28), 0, 0, 6);
    }
}


void F2_func_00710C80(s32 arg0, DrawObjFull *arg1, s8 arg2, s32 arg3, f32 fparg0) {
    u8 *var_a1;

    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        if (arg3 == 0) {
            var_a1 = FIELD(arg1, u8 *, 0xD38);
        } else {
            var_a1 = FIELD(arg1, u8 *, 0xD3C);
        }
        if (var_a1 != NULL) {
            switch (arg2) {
            case 0:
            case 1:
                if (FIELD(var_a1, u8, 8) == 1) {
                    FIELD(var_a1, u8, 8) = 2;
                    FIELD(var_a1, s8, 9) = 0;
                    FIELD(var_a1, s8, 0xA) = arg2;
                    FIELD(var_a1, s16, 0xE) = (s16)(0x78 / (s32)D_0023BF7C);
                    return;
                }
                break;
            case 2:
                FIELD(var_a1, u8, 8) = 4;
                FIELD(var_a1, s8, 9) = 0;
                FIELD(var_a1, s8, 0xA) = 0;
                break;
            }
        }
    }
}


void F2_func_00710D60(s32 arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0) {
    u8 frame[0x60];
    Vec3 v;

    u8 *temp_v0;

    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        FIELD((frame + 0x40), u128, 0) = (u128)FIELD(F2_D_00750AE0, u128, 0);
        temp_v0 = FIELD(((arg3 * 4) + (u8 *)arg1->model), u8 *, 0x820);
        FIELD(&v.x, f32, 0) = FIELD(temp_v0, f32, 0x30);
        FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0, f32, 0x34);
        FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0, f32, 0x38);
        v.y = arg1->unk38[1];
        F2_func_005B2850(arg2, NULL, &v.x, 0, (frame + 0x40), 1.0f);
    }
}


void F2_func_00710E20(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_00750B30[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_00750AF0[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_00710EB0(Job *arg0) {
    s32 *temp_v1_3;
    s32 *temp_v1_5;
    s32 *temp_v1_6;
    s32 *var_v1;
    s32 var_s1;

    s32 var_v0;

    if (FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0) == 2) {
        var_s1 = 1;
    } else {
        var_s1 = 3;
    }
    if (!(var_s1 & 0xFFFF & (func_001ADEF0(1) & 0xFFFF))) {
        var_v1 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4));
        var_v0 = *var_v1 | (1 << (arg0->args[1] & 0x1F));
        goto block_7;
    }
    temp_v1_3 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[2] >> 5) * 4));
    *temp_v1_3 |= 1 << (arg0->args[2] & 0x1F);
    if ((func_001ADEF0(1) & 0xFFFF & 0xF) == 9) {
        var_v1 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[3] >> 5) * 4));
        var_v0 = *var_v1 | (1 << (arg0->args[3] & 0x1F));
block_7:
        *var_v1 = var_v0;
    }
    temp_v1_5 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[0] >> 5) * 4));
    *temp_v1_5 |= 1 << (arg0->args[0] & 0x1F);
    temp_v1_6 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[4] >> 5) * 4));
    *temp_v1_6 |= 1 << (arg0->args[4] & 0x1F);
    func_00588E30(arg0);
}


void F2_func_00711040(Job *arg0) {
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
            func_00540CC0(temp_s0, 0);
            arg0->step = 3;
            arg0->wait = 0x9B;
            break;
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
    case 3:
        arg0->wait--;
        if (((s16)(arg0->wait)) < 0) {
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_007111F0(Job *arg0) {
    ItemSlot *var_a2;
    s16 temp_v1_2;
    s32 *temp_v1_4;

    s32 var_a1;

    if (func_00589C20() == 0) {
        if (D_0048AD94 & 0x10000) {
            goto block_3;
        }
        D_0048BF60.unkB9 = 3;
    } else {
block_3:
        arg0->step = 4;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 4;
        FIELD(arg0, s16, 0x1A) = 0x3C;
        var_a2 = D_003967D0;
        var_a1 = 0;
loop_19:
        if (var_a1 >= 0x100) {
            func_00588E30(arg0);
            return;
        }
        if ((var_a2->active != 0) && (var_a2->flags & 1) && (var_a2->unk6 == arg0->args[3]) && (((u16)var_a2->owner - 1) == D_0048BF60.unk1D) && (var_a2->unk24 == arg0->args[4])) {
            arg0->step = 1;
            func_0058EB70(FIELD(arg0, u8, 0x64), 0xFFFF);
            return;
        }
        var_a1 += 1;
        var_a2 = (ItemSlot *)((u8 *)var_a2 + 0x3C);
        goto loop_19;
    case 1:
        temp_v1_2 = FIELD(arg0, s16, 0x1A) - 1;
        FIELD(arg0, s16, 0x1A) = temp_v1_2;
        if (((s16)(temp_v1_2)) < 0) {
            arg0->step = 2;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[2], 1);
        }
        break;
    case 2:
        func_00574F30(arg0, 3, 4);
        func_00574C10(arg0->args[2], 1);
        if (arg0->step == 3) {
        case 3:
            func_005842A0(&D_00476DD0[D_0048BF60.unk1D], (u16)FIELD(arg0, s16, 0x6C));
            temp_v1_4 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[0] >> 5) * 4));
            *temp_v1_4 |= 1 << (arg0->args[0] & 0x1F);
        case 4:
            if (!((1 << (arg0->args[0] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[0] >> 5) * 4)), s32, 0))) {
                if (*D_003AEF55 == arg0->args[1]) {
                    *D_003AEF56 = 0;
                    D_003AEF84[*D_003AEF55].on = 0;
                }
            }
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_00711470(Job *arg0) {
    s16 temp_v0_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 var_s0;
    s16 var_s1;
    s32 *temp_v1_7;
    s32 temp_v1_5;
    s32 var_v1;
    u8 *temp_a0;
    u8 *var_v0_3;
    u8 *temp_v0;

    u8 *temp_v0_3;

    if (func_00589C20() == 0) {
        if (arg0->step < 4) {
            if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
                goto block_3;
            }
            goto block_5;
        }
block_5:
        D_0048BF60.unkB9 = 3;
    } else {
block_3:
        arg0->step = 4;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_00574ED0(arg0, 1);
        FIELD(arg0, s16, 0x12) = 0;
        if (arg0->args[2] == 0) {
            FIELD(arg0, s16, 0x1A) = 0xA;
            FIELD(arg0, s16, 0x18) = 0xA;
            FIELD(arg0, s16, 0x16) = 0xA;
            FIELD(arg0, s16, 0x14) = 0xA;
        } else {
            FIELD(arg0, s16, 0x1A) = 0;
            FIELD(arg0, s16, 0x18) = 0;
            FIELD(arg0, s16, 0x16) = 0;
            FIELD(arg0, s16, 0x14) = 0;
        }
        F2_func_00711910((u8 *)arg0);
        func_00574C10(arg0->args[3], 1);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 4))) == 2) {
            func_00574C00(arg0->args[4], 1);
            func_00574D30((char **)D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        func_00574C10(arg0->args[3], 1);
        break;
    case 2:
        var_s0 = 0;
        if (arg0->args[2] == 0) {
            var_s0 = 0xA;
            var_s1 = 0x23;
        } else {
            var_s1 = 9;
        }
        if ((D_003063F8.pressed & 3) || (D_003063E0.pressed & 0xC)) {
            func_001B6FD0(NULL, 0x85);
        }
        temp_v1_3 = FIELD(arg0, s16, 0x12);
        if (D_003063F8.pressed & 1) {
            temp_v0 = (u8 *)((temp_v1_3 * 2) + arg0);
            temp_v0_2 = FIELD(temp_v0, s16, 0x14);
            if (temp_v0_2 < var_s1) {
                var_s0 = temp_v0_2 + 1;
            }
            FIELD(temp_v0, s16, 0x14) = var_s0;
        } else if (D_003063F8.pressed & 2) {
            temp_v0_3 = (u8 *)((temp_v1_3 * 2) + arg0);
            temp_v1_4 = FIELD(temp_v0_3, s16, 0x14);
            if (var_s0 < temp_v1_4) {
                var_s1 = temp_v1_4 - 1;
            }
            FIELD(temp_v0_3, s16, 0x14) = var_s1;
        } else if (D_003063E0.pressed & 4) {
            FIELD(arg0, s16, 0x12) = (temp_v1_3 <= 0) ? 0 : temp_v1_3 - 1;
        } else if (D_003063E0.pressed & 8) {
            FIELD(arg0, s16, 0x12) = (temp_v1_3 >= 3) ? 3 : temp_v1_3 + 1;
        } else if (D_0048BF60.unkC0 & 0x20) {
            arg0->step = 3;
            func_001B6FD0(NULL, 0x84);
        } else if (D_0048BF60.unkC0 & 0x10) {
            arg0->step = 5;
        }
        F2_func_00711910((u8 *)arg0);
        func_00574C00(arg0->args[4], 1);
        func_00574D30((char **)D_0070E2A4, 1, 1, 0x50, 0x198);
        break;
    case 3:
        temp_v1_5 = func_001ADEF0(0) & 0xFFFF & 0xF;
        if (arg0->args[2] == 0) {
            var_v1 = temp_v1_5 * 4;
            var_v0_3 = F2_D_00750B70;
        } else {
            var_v1 = temp_v1_5 * 4;
            var_v0_3 = F2_D_00750BB0;
        }
        temp_a0 = &var_v0_3[var_v1];
        if ((FIELD(arg0, s16, 0x14) == (s8)FIELD(temp_a0, u8, 0)) && (FIELD(arg0, s16, 0x16) == FIELD(temp_a0, s8, 1)) && (FIELD(arg0, s16, 0x18) == FIELD(temp_a0, s8, 2)) && (FIELD(arg0, s16, 0x1A) == FIELD(temp_a0, s8, 3))) {
            func_005403E0(arg0->args[0], 1);
            if (arg0->args[2] == 0) {
                func_00687E60(0x98, 1);
            }
            func_00574C00(0x27, 0x3C);
        } else {
            temp_v1_7 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4));
            *temp_v1_7 |= 1 << (arg0->args[1] & 0x1F);
        }
    default:
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00711910(u8 *arg0) {
    s32 temp_a3;
    s32 var_a2;
    s32 var_a3;
    s32 temp_a5;
    s32 var_a4;
    u8 *temp_v1;

    var_a2 = 0;
    do {
        var_a4 = 0x37;
        if (var_a2 == FIELD(arg0, s16, 0x12)) {
            var_a4 = 0x31;
        }
        temp_v1 = (u8 *)(FIELD(D_0070E2A4, s32, 0) + (var_a2 * 6));
        FIELD(temp_v1, s8, 8) = var_a4;
        temp_a3 = FIELD(((u8 *)(u8 *)arg0 + (var_a2 * 2)), s16, 0x14);
        if (temp_a3 < 0xA) {
            var_a3 = ((((F2_D_0024A618 << 8) & 0xFFFF) | F2_D_0024A619) & 0xFFFF) + (temp_a3 & 0xFF);
        } else {
            var_a3 = ((((F2_D_0024A61C << 8) & 0xFFFF) | F2_D_0024A61D) & 0xFFFF) + ((temp_a3 - 0xA) & 0xFF);
        }
        temp_a5 = var_a3 & 0xFFFF & 0xFFFF;
        var_a2 += 1;
        FIELD(temp_v1, s8, 0xA) = (s8) (temp_a5 >> 8);
        FIELD(temp_v1, s8, 0xB) = temp_a5;
    } while (var_a2 < 4);
}


void F2_func_007119D0(Job *arg0) {
    u8 frame[0x200];
    s16 **var_v1;
    s16 *var_a1;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_a1_4;
    u128 temp_v0;
    u128 temp_v0_2;
    u128 temp_v0_3;
    u128 temp_v0_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_v0;
    u8 *var_a1_5;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *var_a2_4;
    u8 *var_s0;

    u8 var_s1;

    var_a2 = F2_D_00750BF0;
    var_a1 = (s16 *)(frame + 0x190);
    var_a0 = 3;
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_a2, u128, 0x10);
        FIELD(var_a1, u128, 0) = (u128)FIELD(var_a2, u128, 0);
        var_a2 += 0x20;
        FIELD(var_a1, u128, 0x10) = temp_v0;
        var_a1 = (s16 *)((u8 *)var_a1 + 0x20);
    } while (var_a0 > 0);
    var_a1_2 = (s16 *)(frame + 0x130);
    var_a2_2 = F2_D_00750C50;
    var_a0_2 = 3;
    do {
        var_a0_2 -= 1;
        temp_v0_2 = FIELD(var_a2_2, u128, 0x10);
        FIELD(var_a1_2, u128, 0) = (u128)FIELD(var_a2_2, u128, 0);
        var_a2_2 += 0x20;
        FIELD(var_a1_2, u128, 0x10) = temp_v0_2;
        var_a1_2 = (s16 *)((u8 *)var_a1_2 + 0x20);
    } while (var_a0_2 > 0);
    var_a1_3 = (s16 *)(frame + 0xD0);
    var_a2_3 = F2_D_00750CB0;
    var_a0_3 = 3;
    do {
        var_a0_3 -= 1;
        temp_v0_3 = FIELD(var_a2_3, u128, 0x10);
        FIELD(var_a1_3, u128, 0) = (u128)FIELD(var_a2_3, u128, 0);
        var_a2_3 += 0x20;
        FIELD(var_a1_3, u128, 0x10) = temp_v0_3;
        var_a1_3 = (s16 *)((u8 *)var_a1_3 + 0x20);
    } while (var_a0_3 > 0);
    var_a1_4 = (s16 *)(frame + 0x70);
    var_a2_4 = F2_D_00750D10;
    var_a0_4 = 3;
    do {
        var_a0_4 -= 1;
        temp_v0_4 = FIELD(var_a2_4, u128, 0x10);
        FIELD(var_a1_4, u128, 0) = (u128)FIELD(var_a2_4, u128, 0);
        var_a2_4 += 0x20;
        FIELD(var_a1_4, u128, 0x10) = temp_v0_4;
        var_a1_4 = (s16 *)((u8 *)var_a1_4 + 0x20);
    } while (var_a0_4 > 0);
    var_v1 = (s16 **)(frame + 0x60);
    var_v0 = 0x10;
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (s16 **)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    FIELD(frame, s16 *, 0x60) = (s16 *)(frame + 0x190);
    var_a1_5 = (frame + 0x40);
    FIELD(frame, s16 *, 0x64) = (s16 *)(frame + 0x130);
    FIELD(frame, s16 *, 0x68) = (s16 *)(frame + 0xD0);
    FIELD(frame, s16 *, 0x6C) = (s16 *)(frame + 0x70);
    FIELD(var_a1_5, u128, 0) = (u128)FIELD(F2_D_00750D70, u128, 0);
    FIELD(var_a1_5, s64, 0x10) = (s64)FIELD(F2_D_00750D70, s64, 0x10);
    FIELD(var_a1_5, f32, 0x18) = (f32)FIELD(F2_D_00750D70, f32, 0x18);
    FIELD(var_a1_5, s16, 0x1C) = (s16)FIELD(F2_D_00750D70, s16, 0x1C);
loop_11:
    if (*var_a1_5 != D_00306590.unk1C) {
        var_a1_5 += 3;
        if (var_a1_5 != NULL) {
            goto loop_11;
        }
    }
    if (FIELD(var_a1_5, u8, 0) != 0) {
        var_s1 = FIELD(var_a1_5, u8, 2);
        var_s0 = (u8 *)(FIELD(((D_0048BF60.unkBA * 4) + (s32)frame), s32, 0x60) + (FIELD(var_a1_5, u8, 1) * 8));
        do {
            FIELD(frame, u32, 0x1FC) = (u32)FIELD((var_s0 + (func_001ADEF0(1) & 0xFFFF & 7)), u8, 0);
            if ((D_00476DD0[D_0048BF60.unk1D].unkBB4 != 0) && (FIELD(frame, u32, 0x1FC) & 0x80)) {
                FIELD(frame, u32, 0x1FC) = (u32)((D_00306590.unk1C != 8) ? *var_s0 : 3);
            }
            FIELD(frame, u32, 0x1FC) &= 0x7F;
            func_0065CD90((u32 *)(frame + 0x1FC));
            var_s1 -= 1;
            var_s0 += 8;
        } while (var_s1 != 0);
    }
    func_00588E30(arg0);
}


void F2_func_00711C30(Job *arg0) {
    s32 temp_v0;

    if (func_001AF4D0() == 1) {
        arg0->wait = 1;
        if (arg0->args[2] != 0) {
            arg0->wait += 1;
        }
        if (arg0->args[3] != 0) {
            arg0->wait += 1;
        }
        arg0->unkE = (s16)((s32)(func_001ADEF0(1) & 0xFFFF & 0x7FFF) % (s16)arg0->wait);
        if ((arg0->unkE == 1) && (arg0->args[2] == 0)) {
            arg0->unkE = 2;
        }
        arg0->unkE += 1;
        func_005405F0((u32)arg0->args[arg0->unkE], 1, 0);
        if (arg0->unkE != 1) {
            func_005403E0(arg0->args[4], 1);
            D_0048BBE0[arg0->args[4]] = (u8)arg0->unkE;
        }
        func_00588E30(arg0);
        return;
    }
    if (arg0->step != 2) {
        if (arg0->step != 1) {
            if (arg0->step != 0) {
                return;
            }
            arg0->step = 1;
            arg0->wait = func_001ADEF0(1) & 0xFFFF & 0xF;
            goto block_16;
        }
block_16:
        arg0->wait--;
        if (((s16)(arg0->wait)) < 0) {
            arg0->step = 2;
            func_0064E600(arg0->args[0], 1, 0x12C);
        }
    } else {
        temp_v0 = func_0064EC30(arg0->args[0]);
        if (temp_v0 != 2) {
            if (temp_v0 != 1) {
                if (temp_v0 != 0) {
                    return;
                }
                func_005405F0((u32)arg0->args[1], 1, 0);
                goto block_23;
            }
block_23:
            func_00588E30(arg0);
        }
    }
}


void F2_func_00711E10(Job *arg0) {
    s32 *temp_v1_4;

    s32 temp_a0;

    if (func_00589C20() != 0) {
        arg0->step = 5;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        arg0->unk3 = 5;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_0064E600(arg0->args[0], 1, 0x12C);
        break;
    case 1:
        switch (func_0064EC30(arg0->args[0])) {
        case 0:
            arg0->step = 2;
            func_0058EB70(FIELD(arg0, u8, 0x6C), 0xFFFF);
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[4], 1);
            break;
        case 1:
            arg0->step = 5;
            break;
        default:
        case 2:
            break;
        }
        break;
    case 2:
        func_00574F30(arg0, 3, 5);
        func_00574C10(arg0->args[4], 1);
        if (arg0->step == 3) {
            *F2_D_0048FE78 |= 0x1000;
        }
        break;
    case 3:
        temp_a0 = arg0->args[1];
        if (!(D_0048AD90[(u32)temp_a0 >> 5] & (1 << (temp_a0 & 0x1F)))) {
            func_005403E0(temp_a0, 1);
        } else {
            func_005403E0(temp_a0, 0);
        }
        arg0->step = 4;
        arg0->wait = 0x14;
        break;
    case 4:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
        case 5:
            temp_v1_4 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[2] >> 5) * 4));
            *temp_v1_4 &= ~(1 << (arg0->args[2] & 0x1F));
            if (*D_003AEF55 == arg0->args[3]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_0064E600(arg0->args[0], 0, 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_007120D0(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_007120E0(Job *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_s0_2;
    s16 temp_v1_2;
    s32 *temp_v1_6;
    s32 var_a0;
    s32 var_a3;
    s32 var_s3;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_a2;
    u8 *temp_s0;
    u8 *temp_s2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 temp_a1;
    u8 *temp_a0_2;
    u8 *temp_a1_2;
    u8 *temp_s1;
    u8 *temp_v0_3;
    u8 *temp_v0_4;

    u8 *temp_v0_5;

    if (func_00589C20() != 0) {
        arg0->step = 6;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if ((D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) && (arg0->step != 5)) {
        arg0->step = 6;
    }
    temp_s2 = arg0->unk20;
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        var_s3 = 0;
        temp_s1 = F2_D_00750D90 + (((D_0048BF60.unkBA * 2) + (func_001ADEF0(1) & 0xFFFF & 1)) * 5);
        var_v1 = 0 * 2;
        do {
            FIELD(&arg0->unk12[var_v1], s16, 0) = (s16)FIELD(((u8 *)temp_s1 + var_s3), u8, 0);
            temp_v1_2 = FIELD(&arg0->unk12[var_v1], s16, 0);
            temp_s0 = &arg0->unk12[var_v1];
            if (temp_v1_2 != 0xFF) {
                temp_v0 = F2_func_005ABAA0(temp_v1_2 & 0xFF);
                FIELD((temp_s2 + (FIELD(temp_s0, s16, 0) * 4)), u8 *, 0) = temp_v0;
                if (temp_v0 != NULL) {
                    temp_a0_2 = F2_D_00750DC0 + (var_s3 * 0xC);
                    *D_0048AE9C |= 1 << FIELD(temp_s0, s16, 0);
                    FIELD(temp_v0, f32, 0x44) = (f32)FIELD(temp_a0_2, f32, 0);
                    FIELD(temp_v0, f32, 0x48) = (f32)FIELD(temp_a0_2, f32, 4);
                    FIELD(temp_v0, f32, 0x4C) = (f32)FIELD(temp_a0_2, f32, 8);
                    FIELD(temp_v0, f32, 0x38) = (f32)FIELD(temp_v0, f32, 0x44);
                    FIELD(temp_v0, f32, 0x3C) = (f32)FIELD(temp_v0, f32, 0x48);
                    FIELD(temp_v0, f32, 0x40) = (f32)FIELD(temp_v0, f32, 0x4C);
                    FIELD(temp_v0, s32, 0x214) = 0x3F800000;
                }
            } else {
                FIELD((temp_s2 + (temp_v1_2 * 4)), s32, 0) = 0;
            }
            var_s3 += 1;
            var_v1 = var_s3 * 2;
        } while (var_s3 < 5);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        func_0058EB70(FIELD(arg0, u8, 0x68), 0xFFFF);
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[3], 1);
        break;
    case 1:
        func_00574F30(arg0, 2, 5);
        func_00574C10(arg0->args[3], 1);
        if (arg0->step == 2) {
            arg0->wait = 0;
            temp_v0_2 = F2_func_005ABAA0(6);
            FIELD(arg0, u8 *, 0x40) = temp_v0_2;
            FIELD(temp_v0_2, f32, 0x44) = (f32)FIELD(F2_D_00750E00, f32, 0);
            FIELD(temp_v0_2, f32, 0x48) = (f32)FIELD(F2_D_00750E00, f32, 4);
            FIELD(temp_v0_2, f32, 0x4C) = (f32)FIELD(F2_D_00750E00, f32, 8);
            FIELD(temp_v0_2, f32, 0x38) = (f32)FIELD(temp_v0_2, f32, 0x44);
            FIELD(temp_v0_2, f32, 0x3C) = (f32)FIELD(temp_v0_2, f32, 0x48);
            FIELD(temp_v0_2, f32, 0x40) = (f32)FIELD(temp_v0_2, f32, 0x4C);
            *D_0048AE9C |= 0x40;
            return;
        }
        break;
    case 2:
        temp_s0_2 = arg0->wait;
        if (D_003063E0.pressed & 0xC) {
            func_001B6FD0(NULL, 0x8B);
        }
        if (D_003063E0.pressed & 4) {
            arg0->wait = (temp_s0_2 <= 0) ? 4 : temp_s0_2 - 1;
        } else if (D_003063E0.pressed & 8) {
            arg0->wait = (temp_s0_2 >= 4) ? 0 : temp_s0_2 + 1;
        } else if (D_0048BF60.unkC0 & 0x20) {
            func_001B6FD0(NULL, 0x8A);
            var_a3 = 0;
            do {
                temp_a1 = FIELD((var_a3 + (F2_D_00750E40 + (arg0->wait * 5))), u8, 0);
                if ((temp_a1 != 0xFF) && (FIELD(((u8 *)arg0 + (temp_a1 * 2)), s16, 0x12) == 0xFF)) {
                    arg0->step = 3;
                    arg0->unk5 = 0;
                    arg0->unkE = (s16)temp_a1;
                }
                var_a3 += 1;
            } while (var_a3 < 5);
        } else if (D_0048BF60.unkC0 & 0x10) {
            arg0->step = 6;
        }
        temp_a2 = FIELD(arg0, u8 *, 0x40);
        temp_v0_3 = F2_D_00750E00 + (arg0->wait * 0xC);
        FIELD(temp_a2, f32, 0x44) = (f32)FIELD(temp_v0_3, f32, 0);
        FIELD(temp_a2, f32, 0x48) = (f32)FIELD(temp_v0_3, f32, 4);
        FIELD(temp_a2, f32, 0x4C) = (f32)FIELD(temp_v0_3, f32, 8);
        FIELD(temp_a2, f32, 0x38) = (f32)FIELD(temp_a2, f32, 0x44);
        FIELD(temp_a2, f32, 0x3C) = (f32)FIELD(temp_a2, f32, 0x48);
        FIELD(temp_a2, f32, 0x40) = (f32)FIELD(temp_a2, f32, 0x4C);
        func_00574C00(arg0->args[4], 1);
        break;
    case 3:
        switch (((s8)arg0->unk5)) {
        case 0:
            arg0->unk5 = 1;
            FIELD(((arg0->unkE * 2) + (u8 *)arg0), s16, 0x12) = (s16)FIELD(((arg0->wait * 2) + (u8 *)arg0), s16, 0x12);
            FIELD(((arg0->wait * 2) + (u8 *)arg0), s16, 0x12) = 0xFF;
        case 1:
            temp_a1_2 = FIELD((temp_s2 + (FIELD(((arg0->unkE * 2) + (u8 *)arg0), s16, 0x12) * 4)), u8 *, 0);
            temp_f1 = FIELD(temp_a1_2, f32, 0x214) - F2_D_0024922C;
            FIELD(temp_a1_2, f32, 0x214) = temp_f1;
            if (temp_f1 <= 0.0f) {
                FIELD(temp_a1_2, f32, 0x214) = 0.0f;
                arg0->unk5 = 2;
                temp_v0_4 = F2_D_00750DC0 + (arg0->unkE * 0xC);
                FIELD(temp_a1_2, f32, 0x38) = (f32)FIELD(temp_v0_4, f32, 0);
                FIELD(temp_a1_2, f32, 0x3C) = (f32)FIELD(temp_v0_4, f32, 4);
                FIELD(temp_a1_2, f32, 0x40) = (f32)FIELD(temp_v0_4, f32, 8);
            }
            break;
        case 2:
            temp_v0_5 = FIELD((temp_s2 + (FIELD(((arg0->unkE * 2) + (u8 *)arg0), s16, 0x12) * 4)), u8 *, 0);
            temp_f1_2 = FIELD(temp_v0_5, f32, 0x214) + F2_D_0024922C;
            FIELD(temp_v0_5, f32, 0x214) = temp_f1_2;
            if (!(temp_f1_2 < 1.0f)) {
                FIELD(temp_v0_5, f32, 0x214) = 1.0f;
                arg0->unk5 = 3;
            }
            break;
        case 3:
            var_v1_2 = 0;
            var_a0 = 0;
            var_v0_3 = 0 * 2;
            do {
                if (FIELD(&arg0->unk12[var_v0_3], s16, 0) == var_a0) {
                    var_v1_2 += 1;
                }
                var_a0 += 1;
                var_v0_3 = var_a0 * 2;
            } while (var_a0 < 5);
            arg0->step = (var_v1_2 >= 4) ? 4 : 2;
            break;
        }
        func_00574C00(arg0->args[4], 1);
        break;
    case 4:
        arg0->step = 5;
        arg0->wait = 0x1E;
        func_005403E0(arg0->args[0], 1);
        func_00687E60(0x92, 1);
        break;
    case 5:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
        case 6:
            temp_v1_6 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4));
            *temp_v1_6 &= ~(1 << (arg0->args[1] & 0x1F));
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


void F2_func_00712780(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_00712790(Job *arg0) {
    s32 *temp_a2_2;

    u32 *temp_a0_3;

    if (func_00589C20() != 0) {
        arg0->step = 5;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if ((D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) && ((s8)arg0->unk5 == 0)) {
        arg0->step = 5;
    }
    switch (arg0->step) {
    case 0:
        arg0->step = 1;
        arg0->unk5 = 0;
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[2], 1);
    case 1:
        func_00574F30(arg0, 2, 5);
        func_00574C10(arg0->args[2], 1);
        break;
    case 2:
        arg0->step = 3;
        arg0->unk5 = 1;
        arg0->wait = 0x3C;
        func_005403E0(arg0->args[0], 1);
        func_0058EB70(FIELD(arg0, u8, 0x6C), 0xFFFF);
        func_00687E60(0x91, 1);
        break;
    case 3:
        arg0->wait--;
        if (((s16)(arg0->wait)) < 0) {
            arg0->step = 4;
            arg0->wait = 0x78;
            func_0058EB70(FIELD(arg0, u8, 0x70), 0xFFFF);
            return;
        }
        break;
    case 4:
        arg0->wait--;
        if (((s16)(arg0->wait)) < 0) {
        case 5:
            if ((*D_003AEF55 == arg0->args[3]) || (*D_003AEF55 == arg0->args[4])) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            temp_a2_2 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4));
            *temp_a2_2 &= ~(1 << (arg0->args[1] & 0x1F));
            temp_a0_3 = &D_0048ACD0[(u32)arg0->args[1] >> 5];
            *temp_a0_3 &= ~(1 << (arg0->args[1] & 0x1F));
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_00712A00(Job *arg0) {
    u8 frame[0x70];
    DrawObjFull *temp_s0;
    Shot *temp_v0;
    u8 var_a4;

    temp_s0 = &D_00476DD0[D_0048BF60.unk1D];
    switch (arg0->step) {
    case 0:
        arg0->wait = 0;
        arg0->step = 1;
    case 1:
        var_a4 = 0;
        if (func_001AF4D0() == 1) {
            var_a4 = arg0->player;
        }
        if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
            if ((1 << (arg0->args[1] & 0x1F)) & FIELD(((((u32)arg0->args[1] >> 5) * 4) + ((u8 *)(u8 *)&D_0048AC10 + (var_a4 << 6))), s32, 0)) {
                if (arg0->wait <= 0) {
                    arg0->wait = (s16)arg0->args[2];
                    func_0018F7C0((f32 *)(frame + 0x30));
                    temp_v0 = F2_func_005521C0(NULL, (u8 *) (frame + 0x30), (u8 *) temp_s0->unk38, 6);
                    if (temp_v0 != NULL) {
                        temp_v0->unkC = 5;
                    } else {
                        arg0->step = 2;
                    }
                }
                arg0->wait -= 1;
            }
        }
        break;
    default:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00712B50(u8 *arg0) {
    Zone *var_s1;
    s32 *temp_a0_2;
    s32 var_s0;
    s32 var_v1;
    u32 temp_a0;

    u8 *temp_a1;

    if (D_0023BD88 != 0x80) {
        var_s1 = D_0023BD90;
loop_6:
        if (var_s1 == NULL) {
            var_s0 = 0;
        } else if ((var_s1->kind != 0xC) || (var_s1->u.def != NULL) || (var_s0 = 0, (var_s1->unk44 != FIELD(arg0, s32, 0x60)))) {
            var_s1 = var_s1->next;
            goto loop_6;
        }
        var_v1 = 0 * 0x10;
        do {
            temp_a1 = (u8 *)D_00476DD0 + ((var_v1 + var_s0) << 8);
            if ((FIELD(temp_a1, u8, 8) == 1) && (FIELD(temp_a1, u8, 9) == 0x2C) && (func_005AC010(var_s1, (const f32 *)((u8 *)temp_a1 + 0x38)) == 1)) {
                temp_a0 = FIELD(arg0, u32, 0x64);
                temp_a0_2 = (s32 *)((u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4));
                *temp_a0_2 |= 1 << (temp_a0 & 0x1F);
            }
            var_s0 += 1;
            var_v1 = var_s0 * 0x10;
        } while (var_s0 < 4);
    }
}


void F2_func_00712C60(Job *arg0) {
    u8 frame[0xA0];
    u128 *var_a1;
    s32 var_s0;
    s32 var_v0;
    s32 var_v1;

    u8 *var_a0;

    var_v1 = 2;
    var_a1 = (u128 *)(frame + 0x70);
    var_a0 = F2_D_00750E60;
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a0, u128, 0);
        var_a0 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a1, f32, 0) = (f32)FIELD(var_a0, f32, 0);
    func_0018F7C0((f32 *)(frame + 0x30));
    var_s0 = 0;
    var_v0 = 0 * 2;
    do {
        F2_func_005521C0(NULL, (u8 *) (frame + 0x30), (u8 *)(((var_v0 + var_s0) * 4) + (s32)frame + 0x70), 5);
        var_s0 += 1;
        var_v0 = var_s0 * 2;
    } while (var_s0 < 3);
    func_00588E30(arg0);
}


void F2_func_00712E00(u8 *arg0) {
    (&D_003614F0[FIELD(arg0, u8, 0xFD1)])->flags2 |= 1;
    FIELD(arg0, s8, 0xFEF) = 0;
    FIELD(arg0, s8, 0xFEE) = 0;
    FIELD(arg0, s8, 0xFED) = 0;
    FIELD(arg0, s8, 0xFEC) = 0;
    FIELD(arg0, s8, 8) = 0;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, s8, 0xFD4) = 0;
    FIELD(arg0, u8, 0xFD3) = 0;
    FIELD(arg0, s8, 0xFEB) = 1;
    if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
        if (FIELD(arg0, u8, 0xFD3) != 0) {
            FIELD(arg0, s8, 8) = 0;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xFD4) = 0;
        }
        FIELD(arg0, u8, 0xFD3) = 0;
        FIELD(arg0, s8, 1) = 1;
    }
    FIELD(arg0, s8, 0x103E) = 0;
    FIELD(arg0, s32, 0x1168) = 0;
}


void F2_func_00712EB0(Npc *arg0) {
    if ((func_001AF510() == 1) && ((&D_003614F0[arg0->slot])->unk2[1] == 0)) {
        if (func_0064FD50(1, (s32)arg0->slot) != 0) {
            arg0->unkFD0[3] = 0;
            arg0->unkFD0[2] = 0;
            arg0->unkFD0[1] = 0;
            arg0->unkFD0[0] = 0;
            arg0->act[3] = 0;
            arg0->act[2] = 0;
            arg0->act[1] = 0;
            arg0->act[0] = 0;
            arg0->unkFCF = 2;
            arg0->visible = 1;
            func_00652B50(arg0, 0);
        }
    } else {
        arg0->unkFD0[3] = 0;
        arg0->unkFD0[2] = 0;
        arg0->unkFD0[1] = 0;
        arg0->unkFD0[0] = 0;
        arg0->act[3] = 0;
        arg0->act[2] = 0;
        arg0->act[1] = 0;
        arg0->act[0] = 0;
        arg0->unkFCF = 2;
        arg0->visible = 1;
    }
    func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
}


void F2_func_00712FA0(Npc *arg0) {
    arg0->unk31[1] = 0xFF;
    func_005F4380(arg0);
}


void F2_func_00712FB0(Npc *arg0) {
    func_005F46A0(arg0);
}


void F2_func_00712FC0(Npc *arg0) {
    func_005F40C0(arg0);
}


void F2_func_00712FD0(Npc *arg0) {
    func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
}


void F2_func_00712FE0(void) {
}


void F2_func_00712FF0(Npc *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080(arg0);
    if (temp_v0 == 0) {
        F2_func_00713080((u8 *)arg0);
        func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
        return;
    }
    if (temp_v0 == 1) {
        arg0->unkFCF = 3;
    } else {
        func_005403E0(0x50, 1);
        arg0->unkFCF = 4;
        arg0->unk544 = 0;
        func_005F4B30(arg0->slot);
    }
    func_00652B50(arg0, 0);
}


void F2_func_00713080(u8 *arg0) {
    NpcRecord *temp_s1;

    temp_s1 = &D_003614F0[FIELD(arg0, u8, 0xFD1)];
    if (temp_s1->unk2[1] == 0) {
        switch (FIELD(arg0, s32, 0x1168)) {
        case 0:
            F2_func_007133F0((Npc *) arg0);
            break;
        case 1:
            F2_func_007134E0((Npc *) arg0);
            break;
        case 2:
            F2_func_007135B0((Npc *) arg0);
            break;
        case 3:
            F2_func_00713670(arg0);
            break;
        }
    }
    if (temp_s1->unk2[1] == 1) {
        switch (FIELD(arg0, s32, 0x1168)) {
        case 0:
            F2_func_007131C0((Npc *) arg0);
            return;
        case 1:
            F2_func_00713260((Npc *) arg0);
            return;
        case 2:
            F2_func_00713380(arg0);
            break;
        }
    }
}


void F2_func_007131A0(u8 *arg0) {
    FIELD(arg0, s8, 0xFEC) = 0;
    FIELD(arg0, s32, 0x1168) += 1;
    FIELD(arg0, s8, 0xFEE) = 0;
    FIELD(arg0, s8, 0xFEF) = 0;
}


void F2_func_007131C0(Npc *arg0) {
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
    arg0->unkFD8 = 800.0f;
    arg0->unkFCD = 4;
    func_005F3C90(arg0);
    if ((arg0->unk1024 != NULL) && (arg0->unk1024->isNpc == 0)) {
        F2_func_007131A0((u8 *)arg0);
    }
}


void F2_func_00713260(Npc *arg0) {
    Vec3 v_[2];

    FIELD(&v_[0].x, u128, 0) = (u128)FIELD(F2_D_00750E90, u128, 0);
    FIELD(&v_[0].x, s64, 0x10) = (s64)FIELD(F2_D_00750E90, s64, 0x10);
    arg0->unk54A |= 1;
    arg0->goal[0] = v_[0].x;
    arg0->goal[1] = v_[0].y;
    arg0->goal[2] = v_[0].z;
    func_0068AE50(arg0, arg0->goal);
    if (!(arg0->unkBA0 & 0x08000000)) {
        if (arg0->unkFB7 != 2) {
            arg0->act[0] = 0;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->unkFB8[0] = 0;
        }
        arg0->unkFB7 = 2;
        arg0->visible = 1;
    }
    if (!(func_00634380((DrawObjFull *) arg0, arg0->goal) >= 20.0f)) {
        arg0->visible = 0;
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
        F2_func_007131A0((u8 *)arg0);
    }
}


void F2_func_00713380(u8 *arg0) {
    *(D_003614F7 + (FIELD(arg0, u8, 0xFD1) * 0x78)) &= 0xFE;
    if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
        if (FIELD(arg0, u8, 0xFD3) != 0) {
            FIELD(arg0, s8, 8) = 0;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xFD4) = 0;
        }
        FIELD(arg0, u8, 0xFD3) = 0;
        FIELD(arg0, s8, 1) = 1;
    }
    FIELD(arg0, s8, 1) = 0;
}


void F2_func_007133F0(Npc *arg0) {
    s32 var_v0;

    u8 temp_v0;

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
    if (func_0064FD50(1, (s32)arg0->slot) != 0) {
        arg0->unkFD8 = 800.0f;
        arg0->unkFCD = 4;
        func_005F3C90(arg0);
        if ((arg0->unk1024 != NULL) && (arg0->unk1024->isNpc == 0)) {
            temp_v0 = F2_D_00750EA8[arg0->unk1020];
            F2_func_007131A0((u8 *)arg0);
            if (temp_v0 != 0) {
                func_00602250(arg0->goal, temp_v0 & 0xFF);
                var_v0 = 1;
            } else {
                var_v0 = 2;
            }
            arg0->unk1150 = var_v0;
            func_00652B50(arg0, 1);
        }
    }
}


void F2_func_007134E0(Npc *arg0) {
    func_00602250(arg0->goal, F2_D_00750EA8[arg0->unk1020]);
    func_0068AE50(arg0, arg0->goal);
    if (!(arg0->unkBA0 & 0x08000000)) {
        if (arg0->unkFB7 != 2) {
            arg0->act[0] = 0;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->unkFB8[0] = 0;
        }
        arg0->unkFB7 = 2;
        arg0->visible = 1;
    }
    if (!(func_00634380((DrawObjFull *) arg0, arg0->goal) >= 40.0f)) {
        arg0->unk1020 += 1;
        F2_func_007131A0((u8 *)arg0);
        arg0->unk1150 = 0;
        func_00652B50(arg0, 1);
    }
}


void F2_func_007135B0(Npc *arg0) {
    arg0->goal[0] = FIELD(F2_D_00750EB8, f32, 0);
    arg0->goal[1] = FIELD(F2_D_00750EB8, f32, 4);
    arg0->goal[2] = FIELD(F2_D_00750EB8, f32, 8);
    func_0068AE50(arg0, arg0->goal);
    if (!(arg0->unkBA0 & 0x08000000)) {
        if (arg0->unkFB7 != 2) {
            arg0->act[0] = 0;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->unkFB8[0] = 0;
        }
        arg0->unkFB7 = 2;
        arg0->visible = 1;
    }
    if (!(func_00634380((DrawObjFull *) arg0, arg0->goal) >= 40.0f)) {
        F2_func_007131A0((u8 *)arg0);
        func_00652B50(arg0, 1);
    }
}


void F2_func_00713670(u8 *arg0) {
    if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
        if (FIELD(arg0, u8, 0xFD3) != 0) {
            FIELD(arg0, s8, 8) = 0;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xFD4) = 0;
        }
        FIELD(arg0, u8, 0xFD3) = 0;
        FIELD(arg0, s8, 1) = 1;
    }
}


void F2_func_007136C0(u8 *arg0) {
    switch (D_00306590.unk1C) {
    case 0x19:
        F2_func_005AAE20(F2_D_00750EE0);
        break;
    case 0x1D:
        F2_func_005AAE20(F2_D_00750F10);
        break;
    case 0x1F:
        F2_func_005AAE20(F2_D_00750F30);
        break;
    case 0x20:
        F2_func_005AAE20(F2_D_00750F50);
        break;
    }
    func_005436F0(arg0);
}


void F2_func_00713770(u8 *arg0) {
    Mat44 *var_a3;
    f32 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 var_a1;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1_2;
    u8 *var_a2;

    switch (FIELD(arg0, u8, 8)) {
    case 0:
        FIELD(arg0, u8, 8) = 1;
        FIELD(arg0, u8, 6) = (u8)FIELD((FIELD(D_00306590.script, s32, 0x8004) + (FIELD(arg0, u8, 4) & 0x7F)), u8, 0);
        func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
        var_a2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a1 = 8;
        var_a3 = &D_00470BB0[FIELD(arg0, u8, 6)];
        do {
            var_a1 -= 1;
            temp_v1 = var_a3->m[0][1];
            FIELD(var_a2, f32, 0) = (f32)var_a3->m[0][0];
            var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
            FIELD(var_a2, f32, 4) = temp_v1;
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
        } while (var_a1 > 0);
    case 1:
        temp_a0 = FIELD(arg0, u8, 5);
        if ((1 << (temp_a0 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((s32)temp_a0 >> 5) * 4)), s32, 0)) {
            FIELD(arg0, u8, 8) = 2;
            FIELD(arg0, s16, 0xC) = 0;
            if (FIELD(arg0, u8, 4) & 0x80) {
                func_001B6FD0((f32 *)((u8 *)(u8 *)arg0 + 0x60), 0x9F);
            }
        case 2:
            temp_v1_2 = FIELD(arg0, s16, 0xC);
            if (temp_v1_2 < 0xA) {
                FIELD(arg0, s16, 0xC) = (s16)(temp_v1_2 + 1);
                F2_func_00713970(arg0);
            }
            temp_a0_2 = FIELD(arg0, u8, 5);
            if (!((1 << (temp_a0_2 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((s32)temp_a0_2 >> 5) * 4)), s32, 0))) {
                FIELD(arg0, u8, 8) = 3;
                if ((FIELD(arg0, u8, 4) & 0x80) && (FIELD(arg0, s16, 0xC) >= 0xA)) {
                    func_001B6FD0((f32 *)((u8 *)(u8 *)arg0 + 0x60), 0x9F);
                    return;
                }
            }
        } else {
        }
        break;
    case 3:
        temp_a1_2 = FIELD(arg0, u8, 5);
        if ((1 << (temp_a1_2 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((s32)temp_a1_2 >> 5) * 4)), s32, 0)) {
            FIELD(arg0, u8, 8) = 2;
            return;
        }
        temp_v1_3 = FIELD(arg0, s16, 0xC);
        if (temp_v1_3 <= 0) {
            FIELD(arg0, u8, 8) = 1;
            return;
        }
        FIELD(arg0, s16, 0xC) = (s16)(temp_v1_3 - 1);
        F2_func_00713970(arg0);
        break;
    }
}


void F2_func_00713970(u8 *arg0) {
    Mat44 *temp_s1;

    f32 var_f20;

    var_f20 = F2_D_00249244;
    if (FIELD(arg0, u8, 4) & 0x80) {
        var_f20 = -var_f20;
    }
    temp_s1 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
    func_0018F7C0((f32 *)((u8 *)(u8 *)arg0 + 0x30));
    func_00190040(0.0f, (var_f20 * (f32)FIELD(arg0, s16, 0xC)) / 10.0f, 0.0f, (f32 *)((u8 *)(u8 *)arg0 + 0x30));
    func_00190DB0((f32 *)((u8 *)(u8 *)arg0 + 0x30), temp_s1->m[0]);
    FIELD(arg0, f32, 0x60) = (f32)temp_s1->m[3][0];
    FIELD(arg0, f32, 0x64) = (f32)temp_s1->m[3][1];
    FIELD(arg0, f32, 0x68) = (f32)temp_s1->m[3][2];
    FIELD(arg0, f32, 0x6C) = (f32)temp_s1->m[3][3];
}


void F2_func_00713A40(u8 *arg0) {
    if (F2_D_00490034 & 0x8000) {
        func_001B70B0(NULL, 0x29);
        if (!(F2_D_0048FE7C & 0x800)) {
            F2_D_0048FE7C |= 0x800;
            func_00540120(0x21, 0x3C, 1);
        }
        func_005436F0(arg0);
    }
}


void F2_func_00713AC0(Npc *arg0, NpcCycle *arg1) {
    switch (arg0->unkFCF) {
    case 0:
        F2_func_00713BB0((u8 *)arg0);
        break;
    case 1:
        F2_func_00713C90(arg0);
        break;
    case 2:
        F2_func_00713D00(arg0);
        break;
    case 3:
        F2_func_00713CD0(arg0);
        break;
    case 5:
        F2_func_00713CB0(arg0);
        break;
    case 6:
        F2_func_00713CC0(arg0);
        break;
    case 7:
        F2_func_00713CE0(arg0, arg1);
        break;
    case 4:
        F2_func_00713CF0();
        break;
    }
    func_00639CE0((DrawObjFull *) arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}


void F2_func_00713BB0(u8 *arg0) {
    s32 temp_a1;
    s32 var_v1;

    (&D_003614F0[FIELD(arg0, u8, 0xFD1)])->flags2 |= 9;
    FIELD(arg0, s8, 0xFEF) = 0;
    FIELD(arg0, s8, 0xFEE) = 0;
    FIELD(arg0, s8, 0xFED) = 0;
    FIELD(arg0, s8, 0xFEC) = 0;
    FIELD(arg0, s8, 8) = 0;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, s8, 0xFD4) = 0;
    FIELD(arg0, u8, 0xFD3) = 0;
    FIELD(arg0, s8, 0xFEB) = 1;
    if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
        if (FIELD(arg0, u8, 0xFD3) != 0) {
            FIELD(arg0, s8, 8) = 0;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xFD4) = 0;
        }
        FIELD(arg0, u8, 0xFD3) = 0;
        FIELD(arg0, s8, 1) = 1;
    }
    temp_a1 = FIELD(arg0, s32, 0x105C);
    var_v1 = 0x28;
    if (temp_a1 != 9) {
        var_v1 = 0x14;
        if (temp_a1 != 6) {
            FIELD(arg0, s32, 0x1168) = 0;
            return;
        }
        goto block_10;
    }
block_10:
    FIELD(arg0, s32, 0x1168) = var_v1;
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "leech.h"
#include "mapmenu.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"

ItemInfo *func_00583DD0(ItemSlot *e);
Npc *func_00651300(s32 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
extern MapSprite D_006FF188;
extern MapSprite D_006FF194;
extern Vec3 D_006D7BB8;
extern char D_0070DDF8[];
extern char D_0070DE00[];
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239DD8;
extern f32 D_00239E80;
extern f32 D_006E6D30[][8];
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006D7B30[0x44];
extern s32 D_0023BFB4;
extern s32 F2_D_00740AF0[];
extern u32 D_006E6C70[];
extern u32 D_00710C00[96][3];
extern u8 D_00395720[][0x40];
extern u8 D_006DC780[];
extern u8 D_006DD932[];
extern u8 D_006DD934[];
extern u8 D_006E5945[];
extern u8 D_006E5947[];
extern u8 D_0071A000[0x30];
extern u8 D_0071A001;
extern u8 D_0071A003;
extern u8 D_0071A052[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern void *D_003967EC[][15];
s16 func_005838F0(ItemSlot *a, ItemSlot *b, s16 *arg);
s32 F2_func_00587F40(ItemSlot *arg0, u8 *arg1);
void F2_func_00615DB0(void *, void *, void *, f32);
s32 func_001AF0A0(void);
s32 func_001AF110(s32 i);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00543300(void *e, void *m, s32 a, s32 b);
s32 func_005433B0(void *e, void *m, s32 a, s32 b);
s32 func_00582220(u8 i, DrawObjFull *o);
s32 func_005832D0(ItemSlot *a, ItemSlot *b, s16 n);
s32 func_00584150(DrawObjFull *o, u16 slot);
s32 func_00584440(DrawObjFull *o, u16 slot);
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
s32 func_0061ACA0(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061EC50(DrawObjFull *o);
s32 func_0067D6C0(DrawObjFull *o);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_0067DCD0(void *s);
s32 func_0067DDE0(void *s);
s32 func_006A1E40(void *e, void *m, s32 a, s32 b);
s32 func_006A2330(void *e, void *m);
s32 func_006A23D0(void *e, void *m);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_005870F0(u8 *arg0, u8 *arg1);
s8 *func_006A1ED0(EnemySet *e);
s8 func_00582320(ItemSlot *e);
s8 func_00582330(ItemSlot *e);
s8 func_00582390(ItemSlot *e);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_005827B0(ItemSlot *a, ItemSlot *b);
s8 func_00582870(ItemSlot *a, ItemSlot *b);
s8 func_00582920(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582970(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_005829B0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582B30(ItemSlot *a, ItemSlot *b);
s8 func_00582BA0(ItemSlot *a, ItemSlot *b);
s8 func_00582C60(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582CB0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582E30(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582EB0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00583140(u8 a, u8 b, s16 n);
s8 func_005CD370(f32 *out, s8 a, s8 b);
s8 func_0067D8B0(s8 x, s8 y);
u32 strlen(const char *s);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
u8 func_006BC9D0(DrawObjFull *obj);
void *memcpy(void *d, const void *s, u32 n);
void F2_func_0058A5D0(u8 *arg0, s32 arg1, u8 *arg2);
void F2_func_0058A9A0(s32 arg0);
void F2_func_0058AB30(u8 *arg0, s32 arg1);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_0068AA90(u8 arg0, s32 arg1);
void F2_func_006E8950(u8 *arg0, EnemySet *arg1);
void F2_func_006E8D00(u8 *arg0, EnemySet *arg1);
void F2_func_006E90D0(u8 *arg0, EnemySet *arg1);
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
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_001AF240(s32 player);
void func_001AF2C0(s32 player);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001BFFB0(char *src, char *dst);
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_00576820(Thing *t, u8 id, u8 a, s16 b);
void func_00577EE0(Thing *t);
void func_005811E0(u8 player);
void func_00584000(DrawObjFull *o, u16 slot);
void func_005843B0(DrawObjFull *o, u16 slot);
void func_00585490(u16 i, u8 who, u8 what, u8 *data);
void func_005858C0(u16 i);
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o);
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005E1B00(Thing *t);
void func_005E3900(Thing *t);
void func_005E3ED0(Thing *t, s32 motion);
void func_005EBDC0(Thing *t);
void func_005EE520(Thing *t);
void func_005EE5B0(Thing *t);
void func_005EE8B0(Thing *t);
void func_005EEA50(Thing *t);
void func_005EEC80(Thing *t);
void func_005EF060(Thing *t);
void func_005EF410(Thing *t);
void func_005F0440(Thing *t);
void func_005F05D0(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F2750(Thing *t, f32 drop, f32 up);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2F30(Thing *t);
void func_005F37D0(Actor *a);
void func_00606500(Thing *t, s8 se, u8 *done);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_006219B0(Obj250L *p);
void func_00622660(Obj250L *p);
void func_0062C1D0(Actor *a);
void func_0062CF10(DrawObjFull *o, u8 item);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_00634260(DrawObjFull *o, u8 a);
void func_00635920(DrawObjFull *o);
void func_00637ED0(DrawObjFull *o);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064E940(s8 a, s8 b, s8 c, s16 d);
void func_0064E9F0(void);
void func_006682D0(Thing *t);
void func_006699E0(Thing *t);
void func_00669AB0(Thing *t);
void func_00669B80(Thing *t);
void func_0066BF90(Thing *t);
void func_0066D2D0(Thing *t);
void func_0066D790(Thing *t);
void func_00674920(Thing *t);
void func_00677260(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679D70(Thing *t, u8 room, u8 door);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0067ECE0(u8 slot);
void func_006801A0(DrawObjFull *o, f32 *pos);
void func_00682090(DrawObjFull *o, s32 a);
void func_006994D0(Actor *a);
void func_006A1660(Thing *t);
void func_006A1FE0(EnemySet *e, s8 *route);
void func_006B6330(s8 *d, s8 *text, s32 from, s32 to);
void func_006B6380(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);

s32 func_0061EC50(DrawObjFull *o) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = 0;
    if (!(o->ctrl.cur & 2)) {
        switch (o->unk54F) {
        default:
            var_v1 = 0;
            break;
        case 2:
        case 1:
        case 3:
            var_v1 = 0;
            break;
        case 0x2E:
        case 0x2F:
            var_v1 = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            var_v1 = 1;
            break;
        }
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD932 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD934 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        var_v0 = 1;
        o->act[2] = 0xFF;

        return var_v0;
    }
    return var_v0;
}


void func_005E1B00(Thing *t) {
    u8 temp_a2;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    temp_a2 = t->act[2];
    switch (temp_a2) {
    case 0:
        t->act[2] = temp_a2 + 1;
        t->visible = 1;
        t->unkBA3 = 0;
        t->unk199 = 0x64;
        func_005E3ED0(t, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] = temp_a2 + 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            t->unkC2B = 0;
            func_00576690(t, 0x32);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            t->unkE = 0x1E;
            t->unkCA0 = 1;
            t->unkCA1 = 0xFF;
            func_005E3ED0(t, 0x19);
            return;
        }
        break;
    case 3:
        if ((s32)t->unkCA1 >= 3) {
            t->unkCA1 -= 3;
        } else {
            t->unkCA1 = 0;
        }
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] = 5;
            t->parts[1] = 0;
            t->unkCA0 = -1;
            t->unkCA1 = 0xFF;
            func_005E3ED0(t, 0x18);
        }
        break;
    case 4:
        if ((s32)t->unkCA1 >= 0x3C) {
            t->unkCA1 -= 0x3C;
        } else {
            t->unkCA1 = 0;
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            t->parts[1] = 0;
            t->unkCA0 = -1;
            t->unkCA1 = 0xFF;
            func_005E3ED0(t, 0x18);
            t->unk199 = func_006BC9D0((DrawObjFull *) t);
        }
        break;
    case 5:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_005E3900(t);
        }
        break;
    }
}


void func_00577EE0(Thing *t) {
    switch (t->kind) {
    case 0:
        func_005F37D0((Actor *) t);
        break;
    case 6:
        func_006994D0((Actor *) t);
        break;
    case 7:
        func_006A1660(t);
        break;
    case 0x24:
        func_0062C1D0((Actor *) t);
        break;
    }
}


void func_00585490(u16 i, u8 who, u8 what, u8 *data) {
    DrawObjFull *var_a0;
    s32 temp_a1;

    u32 temp_v1;

    temp_a1 = who & 0xFF;
    if (func_001AF510() == 0) {
        return;
    }
    if (temp_a1 >= 4) {
        goto block_3;
    }
    var_a0 = &D_00476DD0[temp_a1];
    goto block_4;
block_3:
    var_a0 = (DrawObjFull *)func_00651300(temp_a1 - 4);
block_4:
    temp_v1 = what & 0xFF;
    if (temp_v1 >= 8) {
        return;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    }
swNone_0:;
    func_00584000(var_a0, i);
    return;
swNone_1:;
    func_00584150(var_a0, i);
    return;
swNone_2:;
    func_005843B0(var_a0, i);
    return;
swNone_3:;
    F2_func_0058A5D0((u8 *) var_a0, (s32)i, data);
    return;
swNone_4:;
    func_005858C0(i);
    return;
swNone_5:;
    func_00584440(var_a0, i);
    return;
swNone_6:;
    F2_func_0058A9A0(i & 0xFF);
    return;
swNone_7:;
    F2_func_0058AB30((u8 *) var_a0, (s32)i);
    return;
}


s32 func_00582220(u8 i, DrawObjFull *o) {
    ItemSlot *temp_s0;
    s64 var_s1;
    s64 var_s1_2;
    s64 var_v0;

    u32 temp_v1;

    temp_s0 = &D_003967D0[i & 0xFF];
    var_s1 = 0;
    if ((temp_s0->active == 0) || (temp_s0->unk24 <= 0)) {
        return 0;
    }
    var_v0 = 0;
    if ((u16)temp_s0->owner != 0) {
        temp_v1 = func_00583DD0(temp_s0)->flags;
        if (temp_v1 & 4) {
            var_s1_2 = (s64)func_00582320(temp_s0) << 0x38;
            goto block_12;
        }
        if (temp_v1 & 1) {
            var_s1_2 = (s64)func_00582330(temp_s0) << 0x38;
            goto block_12;
        }
        if (temp_v1 & 8) {
            var_s1_2 = F2_func_005870F0((u8 *) temp_s0, (u8 *) o) << 0x38;
            goto block_12;
        }
        if (temp_v1 & 0x40) {
            var_s1_2 = (s64)func_00582390(temp_s0) << 0x38;
block_12:
            var_s1 = var_s1_2 >> 0x38;
        }
        var_v0 = var_s1;
    }
    return (s32)var_v0;
}


void func_006B6330(s8 *d, s8 *text, s32 from, s32 to) {
    u8 frame[0x130];

    u32 temp_s0;

    temp_s0 = to - from;
    memcpy((frame + 0x30), &text[from], temp_s0);
    FIELD((temp_s0 + (s32)frame), s8, 0x30) = 0;
    func_001BFFB0((char *)(frame + 0x30), (char *)d);
}


void func_006B6380(void) {
    u8 frame[0x260];
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s3;
    s32 var_v1;
    s8 *var_s1;
    s8 *var_s2;
    s8 temp_a0;
    u32 temp_s2;
    u32 temp_s4;

    u8 *var_a3;

    temp_s1 = D_0023BFB4;
    var_a3 = FIELD(D_0023BFBC, u8 *, 0x3100);
    var_a2 = 0;
    while (var_a2 < (s32)FIELD(D_0023BFBC, u8, 0x307F)) {
        var_a3 = (u8 *)((u8 *)var_a3 + 4);
        var_a2 += 1;
    }
    if (var_a2 == (FIELD(D_0023BFBC, u8, 0x307E) - 1)) {
        var_v1 = FIELD(D_0023BFBC, s32, 0x3104) - temp_s1;
    } else {
        var_v1 = FIELD(var_a3, s32, 4);
    }
    temp_s3 = FIELD(var_a3, s32, 0);
    temp_s2 = var_v1 - temp_s3;
    if (temp_s2 < 0x100) {
        func_001B4340(-2);
        func_001B4380(0x80808080);
        func_001B4370(0);
        func_001B4300(0x14);
        func_001B4320(0x8C, 0x7C);
        sprintf((char *)(frame + 0x160), D_0070DDF8, D_0023BFBC + 0x3080, var_a3);
        func_001B43C0((u8 *) (frame + 0x160));
        func_001B4300(0x14);
        sprintf((char *)(frame + 0x160), D_0070DE00, FIELD(D_0023BFBC, u8, 0x307F) + 1, FIELD(D_0023BFBC, u8, 0x307E));
        temp_v1 = strlen((const char *)(frame + 0x160)) - 3;
        func_001B4320(((temp_v1 > 0) ? 0x1D8 - (temp_v1 * 0xA) : 0x1D8), 0x60);
        func_001B43C0((u8 *) (frame + 0x160));
        memcpy((frame + 0x160), (const void *)(temp_s3 + temp_s1), temp_s2);
        FIELD((temp_s2 + (s32)frame), s8, 0x160) = 0;
        func_001B4300(0x14);
        var_s3 = 0x98;
        func_001BFFB0((char *)(frame + 0x160), (char *)(frame + 0x60));
        func_001B4320(0x8C, 0x98);
        func_001B4380(0x80808080);
        var_s1 = (s8 *)(frame + 0x60);
        FIELD(frame, s8, 0x160) = 0;
        var_s2 = (s8 *)(frame + 0x160);
        temp_s4 = strlen((const char *)var_s1);
        var_s0 = 0;
        while (var_s0 < (s32)temp_s4) {
            temp_a0 = FIELD(var_s1, s8, 0);
            if (temp_a0 == 0xA) {
                *var_s2 = 0;
                func_001B43C0((u8 *) (frame + 0x160));
                var_s3 += 0x14;
                func_001B4320(0x8C, var_s3);
                FIELD(frame, s8, 0x160) = 0;
                var_s2 = (s8 *)(frame + 0x160);
                var_s1 += 1;
            } else if (temp_a0 == 0x3C) {
                if ((FIELD(var_s1, s8, 1) == 0x63) && (FIELD(var_s1, s8, 3) == 0x3E)) {
                    *var_s2 = 0;
                    func_001B43C0((u8 *) (frame + 0x160));
                    FIELD(frame, s8, 0x160) = 0;
                    var_s2 = (s8 *)(frame + 0x160);
                    func_001B4380((u32)F2_D_00740AF0[FIELD(var_s1, s8, 2) - 0x30]);
                    var_s1 += 4;
                } else {
                    *var_s2 = temp_a0;
                    var_s1 += 1;
                    goto block_18;
                }
            } else {
                *var_s2 = temp_a0;
                var_s1 += 1;
block_18:
                var_s2 += 1;
            }
            var_s0 += 1;
        }
        *var_s2 = 0;
        func_001B43C0((u8 *) (frame + 0x160));
        if (FIELD(D_0023BFBC, u8, 0x307F) != 0) {
            func_006B9650(&D_006FF188, 1, -1);
        }
        if (FIELD(D_0023BFBC, u8, 0x307F) != (FIELD(D_0023BFBC, u8, 0x307E) - 1)) {
            func_006B9650(&D_006FF194, 1, -1);
        }
    }
}


void func_005EBDC0(Thing *t) {
    s16 temp_a0;

    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            func_005F2810(t, 0xD, 0.0f);
        } else {
            func_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = D_0023BF7C * 0x249;
        func_0055C4E0(t);
        break;
    case 1:
        t->unkE--;
        if ((((s16)(t->unkE)) < 0) || ((temp_a0 = t->unkBD8, ((temp_a0 < 0x800) != 0)) && (temp_a0 >= -0x7FF))) {
            func_005F06E0(t, 1, t->act[3]);
        } else {
            t->rot[1] += func_006034E0(temp_a0, t->unk9A);
        }
        func_0055C030(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        func_005F2F30(t);
        break;
    }
}



void func_005EE5B0(Thing *t) {
    f32 *temp_a0;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x24, 0.0f);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 8.0f)) {
            t->act[2] += 1;
            t->unkC = (s16)(0x10 / (s32)D_0023BF7C);
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            func_003405D0(5.0f * var_f0, (f32 *) t->pad0A8, (f32 *) &t->pushA.unk2[6]);
            FIELD(t, f32, 0xAC) = 0.0f;
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            t->unkD0 = var_f0_2;
        }
        break;
    case 2:
        temp_a0 = t->pos;
        FIELD(t, f32, 0xAC) -= t->unkD0;
        func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) t->pad0A8));
        t->unkC--;
        if (((s16)(t->unkC)) > 0) {
            FIELD(t, f32, 0xD1C) -= D_00239CF0;
            func_00191750((f32 *) &t->pushA.unk2[6]);
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], 1);
        } else if (t->unkC == 0) {
            FIELD(t, s32, 0xB0) = 0;
            FIELD(t, s32, 0xA8) = 0;
            FIELD(t, f32, 0xD1C) = -2.0f;
            func_00191750((f32 *) &t->pushA.unk2[6]);
            func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], 1);
        }
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            t->unkBA5 = 1;
            func_005F2810(t, 0x25, 0.0f);
            func_0055C4E0(t);
            t->unkC40 = t->pos[1] - (D_00239E80 + FIELD(t, f32, 0xD44));
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->unkBA3 = 0;
            func_00577F80(t, (f32 *) &t->pushA.unk2[6]);
            func_005F2750(t, t->unkC40, FIELD(t, f32, 0xAC));
        }
        break;
    case 3:
        t->unkBA5 = 1;
        temp_f1_2 = FIELD(t, f32, 0xAC) - t->unkD0;
        FIELD(t, f32, 0xAC) = temp_f1_2;
        t->pos[1] += temp_f1_2;
        t->unkE--;
        if ((((s16)(t->unkE)) < 0) || (t->pos[1] <= (D_00239E80 + FIELD(t, f32, 0xD44)))) {
            func_005F06E0(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}


void func_005EE8B0(Thing *t) {
    f32 temp_f1_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x26, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            t->unkBA5 = 1;
            t->unkC40 = t->pos[1] - (D_00239E80 + FIELD(t, f32, 0xD44));
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->unkBA3 = 0;
            func_00577F80(t, (f32 *) &t->pushA.unk2[6]);
            func_005F2750(t, t->unkC40, -10.0f);
            func_005F2810(t, 0x27, 0.0f);
            func_0055C4E0(t);
        }
        break;
    case 2:
        t->unkBA5 = 1;
        temp_f1_2 = FIELD(t, f32, 0xAC) - t->unkD0;
        FIELD(t, f32, 0xAC) = temp_f1_2;
        t->pos[1] += temp_f1_2;
        t->unkE--;
        if ((((s16)(t->unkE)) < 0) || (t->pos[1] <= (D_00239E80 + FIELD(t, f32, 0xD44)))) {
            t->pos[1] = D_00239E80 + FIELD(t, f32, 0xD44);
            func_005F06E0(t, 4, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    }
}


void func_005EEA50(Thing *t) {
    u8 frame[0x30];
    f32 temp_f0;

    if (t->unk11C != NULL) {
        t->unkBA5 = 1;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            func_00340410((f32 *)(frame + 0x20), t->pos, t->unk11C->unk38);
            FIELD(frame, s32, 0x24) = 0;
            temp_f0 = func_00191690((const f32 *)(frame + 0x20));
            if (temp_f0 != 0.0f) {
                func_003405D0(10.0f / temp_f0, (f32 *)(frame + 0x20), (const f32 *)(frame + 0x20));
            } else {
                FIELD(frame, f32, 0x28) = 0.0f;
                FIELD(frame, f32, 0x20) = 0.0f;
            }
            FIELD(t, f32, 0xA8) = (f32)FIELD((frame + 0x20), f32, 0);
            FIELD(t, f32, 0xAC) = (f32)FIELD((frame + 0x20), f32, 4);
            FIELD(t, f32, 0xB0) = (f32)FIELD((frame + 0x20), f32, 8);
            t->unkC = 0xA;
            t->unkC40 = t->pos[1] - (D_00239E80 + FIELD(t, f32, 0xD44));
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            func_005F2750(t, t->unkC40, 0.0f);
            func_005F2810(t, 0x28, 0.0f);
            func_0055C4E0(t);
            return;
        case 1:
            FIELD(t, f32, 0xAC) -= t->unkD0;
            t->unkC--;
            if (((s16)(t->unkC)) > 0) {
                func_003404F0((f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pos), (const f32 *)((Vec3 *) t->pad0A8));
            } else {
                t->pos[1] += FIELD(t, f32, 0xAC);
            }
            t->unkE--;
            if (((s16)(t->unkE)) < 0) {
                t->unkBA3 = 0;
                func_00577F80(t, (f32 *) &t->pushA.unk2[6]);
                t->pos[1] = FIELD(t, f32, 0xD44);
                func_005F06E0(t, 4, 0);
            }
            func_0055C030(t, 1.0f);
            break;
        }
    }
}


void func_005EEC80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x23) {
            t->rot[1] -= 0x8000;
        }
        t->pos[1] = FIELD(t, f32, 0xD44);
        func_005F2810(t, 0x29, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            if (t->hp > 0) {
                func_005F06E0(t, 4, 3);
                return;
            }
            func_005F06E0(t, 4, 2);
        } else {
        }
        break;
    }
}


void func_005EF060(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005F2810(t, 0x2D, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            if (t->hp > 0) {
                func_005F06E0(t, 4, 7);
                return;
            }
            func_005F06E0(t, 4, 6);
        } else {
        }
        break;
    }
}


void func_005EF410(Thing *t) {
    s32 temp_lo;

    s32 temp_lo_2;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        temp_lo = 0x3C / (s32)D_0023BF7C;
        t->unkC = (s16)temp_lo;
        t->unkE = (s16)temp_lo;
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_005F06E0(t, 5, 1);
            t->unkC2B = 2;
            FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 2;
            func_00576690(t, 0x32);
        } else {
            temp_lo_2 = (s32)(t->unkE * 0xFF) / (s16)t->unkC;
            t->color[2] = (u8)temp_lo_2;
            t->color[1] = (u8)temp_lo_2;
            t->color[0] = (u8)temp_lo_2;
            t->color[3] = (u8)temp_lo_2;
        }
        break;
    }
    func_0055C030(t, 0.0f);
}



void func_00637ED0(DrawObjFull *o) {
    u8 frame[0x30];
    s32 temp_a0_2;
    s32 temp_a1;
    s32 var_v0;
    u8 *temp_a0;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    if (func_001AF540(o) == 0) {
        func_001AF2C0((s32) o->kind);
        func_005811E0(o->kind);
        if (o->unk54F == 8) {
            temp_v1 = o->unkCB0;
            if (temp_v1 != 0) {
                temp_a0 = (u8 *)&D_00476DD0->unkCB0 + (D_0048BF60.unk1D * 0x1100);
                if ((temp_v1 & 0xFF) == *temp_a0) {
                    *temp_a0 = 0;
                }
                func_0067ECE0(o->unkCB0);
                o->unkCB0 = 0;
                o->unkBA0 &= 0xDFFFFFFF;
            }
        }
        temp_a0_2 = o->unkBA0;
        if (temp_a0_2 & 0x01000000) {
            o->unkBA0 = temp_a0_2 & 0xFEFFFFFF;
            o->unkCB0 = 0;
            if ((o->unk1E2 == D_00306590.unk1C) && (func_0067DA50((s8 *)(frame + 0x2F), o->unk38) != 0)) {
                F2_func_0068AA90((s32) (u8) FIELD(frame, s8, 0x2F), (s32) o->kind);
            }
        }
    }
    temp_a1 = o->unkBA0;
    if (!(temp_a1 & 0x200)) {
        o->unkBA0 = temp_a1 & ~8;
        func_0062EBF0(o, 5U);
        o->unkBA0 &= ~0x20;
        o->unkBA0 |= 0x10040;
        o->unkBA0 |= 0x200;
        o->unkBAC = (s32) D_006E6C70[o->unkB98];
        if (func_001AF540(o) == 0) {
            func_005C5A90(o, 1);
        }
        if (o->unk1E2 == D_00306590.unk1C) {
            if (o->unkBA4 & 0x100) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->unkBA0 |= 0x400000;
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                var_v0 = o->unkBA0 | 0x400000;
                goto block_38;
            }
        } else {
            temp_v0 = o->act[0];
            if (temp_v0 != 4) {
                if (temp_v0 != 1) {
                    o->unkBA0 |= 0x400000;
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    var_v0 = o->unkBA0 | 0x400000;
                    goto block_38;
                }
                temp_v1_2 = o->act[1];
                if ((temp_v1_2 != 0x15) && (temp_v1_2 != 0xB) && (temp_v1_2 != 0xA) && (temp_v1_2 != 9) && (temp_v1_2 != 8) && (temp_v1_2 != 7) && (temp_v1_2 != 6) && (temp_v1_2 != 5) && (temp_v1_2 != 4) && (temp_v1_2 != 3) && (temp_v1_2 != 2) && (temp_v1_2 != 1)) {
                    if (temp_v1_2 != 0) {
                        o->unkBA0 |= 0x400000;
                        func_005C5A90(o, 0);
                        o->unk54F = 0xA0;
                        o->act[0] = 4;
                        o->act[1] = 8;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        var_v0 = o->unkBA0 | 0x400000;
block_38:
                        o->unkBA0 = var_v0;
                    } else {
                        goto block_35;
                    }
                } else {
block_35:
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            }
        }
        if (func_001AF540(o) == 1) {
            func_001AF240((s32) o->kind);
            func_0064CF50(o, 1U);
            func_0064CF50(o, 7U);
        }
    }
}


s8 func_00583140(u8 a, u8 b, s16 n) {
    u8 frame[0x60];
    ItemSlot *temp_s0;
    ItemSlot *temp_s1;
    s64 var_s2;
    s64 var_v0;

    u32 temp_v1;

    var_s2 = 0;
    if (((s16)(n)) <= 0) {
        return 0;
    }
    temp_s1 = &D_003967D0[a & 0xFF];
    if (temp_s1->active == 0) {
        return 0;
    }
    var_v0 = 0;
    if ((u16)temp_s1->owner != 0) {
        temp_v1 = func_00583DD0(temp_s1)->flags;
        if ((temp_v1 & 0xC01) && (temp_v1 & 0x100000)) {
            temp_s0 = &D_003967D0[b & 0xFF];
            if ((temp_s0->active != 0) && ((u16)temp_s0->owner != 0)) {
                switch (((s16)(func_005838F0(temp_s1, temp_s0, (s16 *)(frame + 0x5E))))) {
                case 0xD:
                    var_s2 = (s8)(func_00582BA0(temp_s1, temp_s0));
                    break;
                case 0xB:
                    var_s2 = (s8)(func_00582B30(temp_s1, temp_s0));
                    break;
                case 0xC:
                    var_s2 = (s8)(func_00582B30(temp_s0, temp_s1));
                    break;
                case 1:
                    var_s2 = (s8)(func_005832D0(temp_s1, temp_s0, n));
                    break;
                }
            }
        }
        var_v0 = var_s2;
    }
    return (s8)var_v0;
}



#endif

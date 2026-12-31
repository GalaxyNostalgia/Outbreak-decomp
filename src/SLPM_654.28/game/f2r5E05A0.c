#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "effect.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "mapmenu.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

ItemInfo *func_00583E30(u8 i);
ItemObj *func_005813A0(u8 i);
Npc *func_00651300(s32 id);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern s16 D_003967F4[][0x1E];
extern u16 D_003967D6[][0x1E];
extern u16 D_006F17B8[][0x10];
extern u8 D_00306659[];
extern u8 D_00389744[];
extern u8 D_003967F8[][0x3C];
extern u8 D_006D79D0[];
extern u8 D_006E5945[];
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_001B3820(void);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B88D0(DrawObjFull *o, s32 n, s32 id);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_00558E70(DrawObjFull *o);
s32 func_00562C80(u16 who, u8 item);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_00620530(Obj250L *p);
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
s32 func_0062EFC0(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0064FD50(s32 type, s32 id);
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n);
s8 func_00631060(DrawObjFull *o);
u8 func_00556070(DrawObjFull *o, s32 slot, s32 kind);
u8 func_005C14C0(DrawObjFull *o, u16 id);
void F2_func_0068E100(u8 *arg0, u8 *arg1);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001AE010(void);
void func_001AE9D0(s32 x, s32 y);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001B6D70(s32 sound);
void func_001B6DA0(s32 vol);
void func_001B6E30(s32 vol);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001B9060(s32 n);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00540080(u16 n);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_005792F0(s32 frame, Thing *t, f32 speed);
void func_00581320(u8 i);
void func_005837B0(u8 i);
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A89C0(s32 a0);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005DA3C0(Thing *t, f32 speed);
void func_00621540(Obj250L *p);
void func_00622960(Obj250L *p, f32 f);
void func_00622F00(Obj250L *p);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00637ED0(DrawObjFull *o);
void func_006416B0(DrawObjFull *o);
void func_00642420(DrawObjFull *o, ItemSlot *it, u8 next);
void func_00642540(DrawObjFull *o, ItemSlot *it, u8 next);
void func_00642660(DrawObjFull *o, ItemSlot *it, u8 next);
void func_00642780(DrawObjFull *o);
void func_00643B50(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_00652B50(Npc *o, u8 kind);
void func_00680330(DrawObjFull *o, f32 *pos);
void func_0069D9F0(Thing *t);
void func_006A0CC0(Thing *t);
void func_006A11E0(Thing *t, s32 motion, f32 start);
void func_006A13A0(Thing *t, s8 step);
void func_006AB4E0(s32 which);
void func_006AC8A0(void);
void func_006AE930(void);
void func_006B95C0(void);
void func_006B9D20(void);

void func_00642780(DrawObjFull *o) {
    ItemSlot *temp_s0;
    f32 var_f12;
    s16 var_a1;
    s32 temp_a0;
    u8 temp_a0_6;
    u8 temp_s1;

    u8 var_v1;

    temp_s1 = o->unkB9B;
    o->unkBA4 |= 0x100;
    temp_s0 = &D_003967D0[o->unkC7C];
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1C;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (*D_003967F4[o->unkC7C] == 0) {
            o->unkBA4 |= 0x100000;
        }
        if (o->act[1] == 0x3F) {
            o->act[2] = 5;
            func_005A4490(o, (s32)(s16) *D_006F17B8[FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0)], 0.0f, 10.0f);
            return;
        }
    case 1:
        temp_a0 = D_006E5940[(u16)o->unkCA8].flags & 0x1E0;
        var_v1 = 0xA;
        if (temp_a0 != 0x200) {
            var_v1 = 0x78;
            if (temp_a0 != 0x100) {
                var_v1 = 0x5A;
                if (temp_a0 != 0x80) {
                    var_v1 = 0x32;
                    if (temp_a0 != 0x40) {
                        var_v1 = 0xA;
                        if (temp_a0 != 0x20) {
                            return;
                        }
                        o->act[2] = var_v1;
                        return;
                    }
                    o->act[2] = var_v1;
                    return;
                }
                o->act[2] = var_v1;
                return;
            }
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = var_v1;
        break;
    case 0xA:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 0xC);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        var_v1 = 0x14;
        if (o->unkC83 != 0xFF) {
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0xC;
    case 0xC:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 1);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        if (o->unkC83 != 0xFF) {
            var_v1 = 0x28;
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0xFF;
    case 0xFF:
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        break;
    case 0x14:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1);
        break;
    case 0x15:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x16;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x16:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2066, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x17:
        if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
            func_0055C030((Thing *) o, o->unkBA8);
            var_v1 = 0xFF;
            if ((s8)o->unk204[0xD] & 0x40) {
                o->act[2] = var_v1;
                return;
            }
        } else {
            func_0055C030((Thing *) o, o->unkBA8);
            var_v1 = 0x18;
            if ((s8)o->unk204[0xD] & 0x40) {
                o->act[2] = var_v1;
            }
        }
        break;
    case 0x18:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2067, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x19:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0xFF;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x28:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x29:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x2A;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x2A:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2065, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 0x2B:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
                if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                    o->act[3] = 0xFF;
                }
                func_0055C030((Thing *) o, o->unkBA8);
                if ((s8)o->unk204[0xD] & 0x40) {
                    if (((s8)(func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1))) == 3) {
                        o->act[2] = 0xFF;
                    }
                    if (o->act[3] == 0xFF) {
                        o->act[2] = 0xFF;
                    }
                    var_v1 = 0xFF;
                    if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                        o->act[2] = var_v1;
                        return;
                    }
                }
            } else {
                if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                    o->act[3] = 0xFF;
                }
                func_0055C030((Thing *) o, o->unkBA8);
                if ((s8)o->unk204[0xD] & 0x40) {
                    if (((s8)(func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1))) == 3) {
                        o->act[2] = 0x2C;
                    }
                    if (o->act[3] == 0xFF) {
                        o->act[2] = 0x2C;
                    }
                    var_v1 = 0x2C;
                    if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                        o->act[2] = var_v1;
                        return;
                    }
                }
            }
            break;
        case 0x38:
            if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
                func_00642420(o, temp_s0, 0xFF);
                return;
            }
            func_00642420(o, temp_s0, 0x2C);
            break;
        }
        break;
    case 0x2C:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2067, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x2D:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0xFF;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x32:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 0xC);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        var_v1 = 0x3C;
        if (o->unkC83 != 0xFF) {
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0x34;
    case 0x34:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 1);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        if (o->unkC83 != 0xFF) {
            var_v1 = 0x50;
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0xFF;
    case 0x3C:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1);
        break;
    case 0x3D:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x3E;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x3E:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2062, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3F:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x40;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x40:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2066, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x41:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x42;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x42:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2063, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x43:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0xFF;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x50:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x51:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x52;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x52:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2062, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x53:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0x54;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x54:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2065, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 0x55:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                o->act[3] = 0xFF;
            }
            func_0055C030((Thing *) o, o->unkBA8);
            if ((s8)o->unk204[0xD] & 0x40) {
                if (((s8)(func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1))) == 3) {
                    o->act[2] = 0x56;
                }
                if (o->act[3] == 0xFF) {
                    o->act[2] = 0x56;
                }
                var_v1 = 0x56;
                if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                    o->act[2] = var_v1;
                    return;
                }
            }
            break;
        case 0x38:
            func_00642540(o, temp_s0, 0x56);
            break;
        }
        break;
    case 0x56:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2063, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x57:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0xFF;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 0x5A:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 1);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        if (o->unkC83 != 0xFF) {
            var_v1 = 0x6E;
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0xFF;
    case 0x6E:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x206C, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x6F:
        if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
            o->act[3] = 0xFF;
        }
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            if (((s8)(func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1))) == 3) {
                o->act[2] = 0xFF;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0xFF;
            }
            var_v1 = 0xFF;
            if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                o->act[2] = var_v1;
            }
        }
        break;
    case 0x78:
        o->unkC83 = func_00556070(o, (s32)o->unkC7C, 1);
        var_v1 = 0xFF;
        if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
            o->act[2] = var_v1;
            return;
        }
        if (o->unkC83 != 0xFF) {
            var_v1 = 0x8C;
            o->act[2] = var_v1;
            return;
        }
        o->act[2] = 0xFF;
    case 0x8C:
        switch ((*D_003967D6[o->unkC7C])) {
        case 0xC:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2071, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        case 0xD:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206F, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        default:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206D, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        }
        break;
    case 0x8D:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                o->act[3] = 0xFF;
            }
            func_0055C030((Thing *) o, o->unkBA8);
            if ((s8)o->unk204[0xD] & 0x40) {
                if (((s8)(func_005C4270(o, 0, temp_s0->index, o->unkC84[o->unkC83], 1))) == 3) {
                    o->act[2] = 0x8E;
                }
                if (o->act[3] == 0xFF) {
                    o->act[2] = 0x8E;
                }
                var_v1 = 0x8E;
                if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                    o->act[2] = var_v1;
                    return;
                }
            }
            break;
        case 0x38:
            func_00642660(o, temp_s0, 0x8E);
            break;
        }
        break;
    case 0x8E:
        switch ((*D_003967D6[o->unkC7C])) {
        case 0xC:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2072, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            o->unkCAA[3] = 2;
            break;
        case 0xD:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2070, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            o->unkCAA[3] = 1;
            break;
        default:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206E, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            break;
        }
        break;
    case 0x8F:
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 0xFF;
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = var_v1;
        }
        break;
    case 5:
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            temp_a0_6 = FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0);
            if ((temp_a0_6 == 2) || (temp_a0_6 == 7)) {
                o->act[2] = 6;
                func_005A4490(o, 0x2050, 0.0f, 10.0f);
                return;
            }
            var_v1 = 1;
            o->act[2] = var_v1;
        }
        break;
    case 6:
        var_v1 = 1;
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            o->act[2] = var_v1;
        }
        break;
    case 7:
        if (o->unkB9B == 2) {
            var_f12 = 34.0f;
        } else {
            var_f12 = 26.0f;
        }
        if (func_00543460(o, 1, var_f12, 1.0f) != 0) {
            o->unkC7C = o->unkC7F;
            if (o->type == 0) {
                var_a1 = o->kind + 1;
            } else {
                var_a1 = o->unkBB4 + 5;
            }
            FIELD(D_003967F8[o->unkC7C], s16, 0) = var_a1;
            func_005813A0(o->unkC7C);
            o->unkCA8 = func_005C1240(o);
        }
        func_0055C030((Thing *) o, o->unkBA8);
        var_v1 = 1;
        if (!(FIELD(o, f32, 0x204) < FIELD(o, f32, 0x208))) {
            o->act[2] = var_v1;
        }
        break;
    }
}


void func_00643B50(DrawObjFull *o) {
    ItemSlot *temp_s0;

    u8 temp_s1;

    temp_s1 = o->unkB9B;
    o->unkBA4 |= 0x100;
    temp_s0 = &D_003967D0[o->unkCAA[0]];
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1C;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unkCAA[2] = o->act[3];
        switch (o->unkCAA[2]) {
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (o->unkC7C != o->unkCAA[0]) {
                o->unkD92 |= 0x40;
                o->unkC7F = o->unkCAA[0];
                o->act[0] = 1;
                o->act[1] = 0x2F;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->act[3] = 0x40;
                return;
            }
        default:
            break;
        }
        break;
    case 1:
        o->act[2] = o->unkCAA[2] * 0xA;
        if (*D_003967F4[o->unkC7C] == 0) {
            o->unkBA4 |= 0x100000;
        }
        switch (o->act[2]) {
        case 0x14:
            o->act[2] = 0x64;
            break;
        case 0x28:
            o->act[2] = 0x6E;
            break;
        case 0x5A:
            o->act[2] = 0x32;
            break;
        }
        break;
    case 0xFF:
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        break;
    case 0xA:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 6.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1);
        break;
    case 0xB:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xC;
        }
        break;
    case 0xC:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2066, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0xD:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xE;
        }
        break;
    case 0xE:
        if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2067, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0xF:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x1E:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1);
        break;
    case 0x1F:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x20;
        }
        break;
    case 0x20:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2062, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x21:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x22;
        }
        break;
    case 0x22:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2066, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x23:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x24;
        }
        break;
    case 0x24:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2063, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x25:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x32:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x33:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x34;
        }
        break;
    case 0x34:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2065, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 0x35:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (*D_00389744 == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            if (((s8)(func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1))) == 3) {
                o->act[2] = 0x36;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x36;
            }
            if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                o->act[2] = 0x36;
            }
        }
        break;
    case 0x36:
        if (o->unkCAA[2] == 9) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2067, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x37:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x3C:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2064, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3D:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x3E;
        }
        break;
    case 0x3E:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2062, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3F:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0x40;
        }
        break;
    case 0x40:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2065, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 0x41:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (*D_00389744 == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            if (((s8)(func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1))) == 3) {
                o->act[2] = 0x42;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x42;
            }
            if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                o->act[2] = 0x42;
            }
        }
        break;
    case 0x42:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x2063, 0.0f, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x43:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x46:
        o->act[2]++;
        o->unkB9B = 0;
        func_005A4490(o, 0x200D, 0.0f, 10.0f);
        o->unkB9B = temp_s1;
        func_005A4490(o, 0x206C, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 0x47:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (*D_00389744 == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            if (((s8)(func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1))) == 3) {
                o->act[2] = 0xFF;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0xFF;
            }
            if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                o->act[2] = 0xFF;
            }
        }
        break;
    case 0x50:
        switch ((*D_003967D6[o->unkC7C])) {
        case 0xC:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2071, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        case 0xD:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206F, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        default:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206D, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            break;
        }
        break;
    case 0x51:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (*D_00389744 == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            if (((s8)(func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1))) == 3) {
                o->act[2] = 0x52;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x52;
            }
            if (temp_s0->unk24 == func_00583E30(temp_s0->index)->max) {
                o->act[2] = 0x52;
            }
        }
        break;
    case 0x52:
        switch ((*D_003967D6[o->unkC7C])) {
        case 0xC:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2072, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            o->unkCAA[3] = 2;
            break;
        case 0xD:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x2070, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            o->unkCAA[3] = 1;
            break;
        default:
            o->act[2]++;
            o->unkB9B = 0;
            func_005A4490(o, 0x200D, 0.0f, 10.0f);
            o->unkB9B = temp_s1;
            func_005A4490(o, 0x206E, 0.0f, 10.0f);
            o->unk1E8[8] = 1;
            break;
        }
        break;
    case 0x53:
        func_0055C030((Thing *) o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x64:
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        break;
    case 0x6E:
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 0xFF);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        break;
    }
}


void func_00652B50(Npc *o, u8 kind) {
    u8 frame[0x70];
    NpcRecord *temp_s0;
    s32 var_a3;

    u32 temp_a0;

    if (o->type != 1) {
        return;
    }
    if (func_001AF510() != 1) {
        goto block_3;
    }
    if (func_0064FD50(1, (s32)o->slot) == 0) {
        return;
    }
block_3:
    FIELD(frame, s8, 0x43) = 0;
    FIELD(frame, s8, 0x42) = 0;
    FIELD(frame, u8, 0x40) = kind;
    FIELD(frame, s8, 0x41) = 0x2C;
    temp_s0 = &D_003614F0[o->slot];
    var_a3 = 0;
    if (temp_s0->unk2[1] == 0) {
        goto block_5;
    }
    var_a3 = 1;
block_5:
    temp_a0 = kind & 0xFF;
    if (temp_a0 >= 8) {
        return;
    }
    switch (temp_a0) {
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
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->scenario = (u8)o->unk1E2;
        temp_s0->hp = o->unk544;
        temp_s0->unk20 = o->unkB9B;
        temp_s0->unk28 = o->unk1150;
        temp_s0->state = 0;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x14;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, s16, 0x50) = o->unk544;
    FIELD(frame, u8, 0x46) = (u8)o->unk1E2;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x47) = o->unkB9B;
    FIELD(frame, s32, 0x4C) = o->unk1150;
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->scenario = (u8)o->unk1E2;
    temp_s0->hp = o->unk544;
    temp_s0->unk20 = o->unkB9B;
    temp_s0->unk28 = o->unk1150;
    temp_s0->state = 0;
    return;
swNone_1:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->heading = (u16)o->unk92;
        temp_s0->unk24 = (s8)o->unk1020;
        temp_s0->unk25[0] = o->unk101F;
        temp_s0->unk28 = o->unk1150;
        temp_s0->state = 0;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x20;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, s32, 0x4C) = o->unk38[0];
    FIELD(frame, s16, 0x50) = o->unk38[1];
    FIELD(frame, f32, 0x54) = o->unk38[2];
    FIELD(frame, s16, 0x5C) = o->unk92;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x46) = o->unk1020;
    FIELD(frame, u8, 0x47) = o->unk101F;
    FIELD(frame, s32, 0x58) = o->unk1150;
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->heading = (u16)o->unk92;
    temp_s0->unk24 = (s8)o->unk1020;
    temp_s0->unk25[0] = o->unk101F;
    temp_s0->unk28 = o->unk1150;
    temp_s0->state = 0;
    return;
swNone_2:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->scenario = (u8)o->unk1E2;
        temp_s0->unk21 = o->unk1156[2];
        temp_s0->unk28 = o->unk1150;
        temp_s0->state = 2;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x1C;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, s32, 0x4C) = o->unk38[0];
    FIELD(frame, s16, 0x50) = o->unk38[1];
    FIELD(frame, f32, 0x54) = o->unk38[2];
    FIELD(frame, u8, 0x46) = (u8)o->unk1E2;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x47) = o->unk1156[2];
    FIELD(frame, s32, 0x58) = o->unk1150;
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->scenario = (u8)o->unk1E2;
    temp_s0->unk21 = o->unk1156[2];
    temp_s0->unk28 = o->unk1150;
    temp_s0->state = 2;
    return;
swNone_3:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->scenario = (u8)o->unk1E2;
        temp_s0->unk24 = (s8)o->unk1020;
        temp_s0->unk25[0] = o->unk101F;
        temp_s0->state = 0;
        return;
    }
    FIELD(frame, s8, 0x41) = 0xC;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, u8, 0x46) = o->unk1020;
    FIELD(frame, u8, 0x47) = o->unk101F;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->scenario = (u8)o->unk1E2;
    temp_s0->unk24 = (s8)o->unk1020;
    temp_s0->unk25[0] = o->unk101F;
    temp_s0->state = 0;
    return;
swNone_4:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->scenario = (u8)o->unk1E2;
        temp_s0->unk21 = o->unk1156[2];
        temp_s0->state = 1;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x1C;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, s32, 0x4C) = o->unk38[0];
    FIELD(frame, s16, 0x50) = o->unk38[1];
    FIELD(frame, f32, 0x54) = o->unk38[2];
    FIELD(frame, u8, 0x46) = (u8)o->unk1E2;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x47) = o->unk1156[2];
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->scenario = (u8)o->unk1E2;
    temp_s0->unk21 = o->unk1156[2];
    temp_s0->state = 1;
    return;
swNone_5:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->unk24 = (s8)o->unk1020;
        temp_s0->unk25[0] = o->unk101F;
        temp_s0->unk28 = o->unk1150;
        temp_s0->state = 0;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x20;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x46) = o->unk1020;
    FIELD(frame, u8, 0x47) = o->unk101F;
    FIELD(frame, s32, 0x58) = o->unk1150;
    FIELD(frame, s32, 0x4C) = o->unk38[0];
    FIELD(frame, s16, 0x50) = o->unk38[1];
    FIELD(frame, f32, 0x54) = o->unk38[2];
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->unk24 = (s8)o->unk1020;
    temp_s0->unk25[0] = o->unk101F;
    temp_s0->unk28 = o->unk1150;
    temp_s0->state = 0;
    return;
swNone_6:;
    if (var_a3 != 0) {
        temp_s0->unk30 = (s32)o->unkFCF;
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->scenario = (u8)o->unk1E2;
        temp_s0->heading = (u16)o->unk92;
        temp_s0->hp = o->unk544;
        temp_s0->unk20 = o->unkB9B;
        temp_s0->unk28 = o->unk1150;
        temp_s0->state = 0;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x24;
    FIELD(frame, f32, 0x48) = (*(f32 *)&o->unkFCF);
    FIELD(frame, s32, 0x4C) = o->unk38[0];
    FIELD(frame, s16, 0x50) = o->unk38[1];
    FIELD(frame, f32, 0x54) = o->unk38[2];
    FIELD(frame, s32, 0x58) = o->unk92;
    FIELD(frame, s16, 0x5A) = o->unk544;
    FIELD(frame, u8, 0x46) = (u8)o->unk1E2;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, u8, 0x47) = o->unkB9B;
    FIELD(frame, s16, 0x5C) = o->unk1150;
    FIELD(frame, s32, 0x60) = (s32)o->unk113C;
    func_001AF000(9, (frame + 0x40), 0, 4);
    temp_s0->unk30 = (s32)o->unkFCF;
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->scenario = (u8)o->unk1E2;
    temp_s0->heading = (u16)o->unk92;
    temp_s0->hp = o->unk544;
    temp_s0->unk20 = o->unkB9B;
    temp_s0->unk28 = o->unk1150;
    temp_s0->state = 0;
    return;
swNone_7:;
    if (var_a3 != 0) {
        temp_s0->pos[0] = o->unk38[0];
        temp_s0->pos[1] = o->unk38[1];
        temp_s0->pos[2] = o->unk38[2];
        temp_s0->heading = (u16)o->unk92;
        return;
    }
    FIELD(frame, s8, 0x41) = 0x18;
    FIELD(frame, u16, 0x44) = o->unkBB4;
    FIELD(frame, f32, 0x48) = o->unk38[0];
    FIELD(frame, s32, 0x4C) = o->unk38[1];
    FIELD(frame, s16, 0x50) = o->unk38[2];
    FIELD(frame, f32, 0x54) = o->unk92;
    func_001AF000(9, (frame + 0x40), 0, 2);
    temp_s0->pos[0] = o->unk38[0];
    temp_s0->pos[1] = o->unk38[1];
    temp_s0->pos[2] = o->unk38[2];
    temp_s0->heading = (u16)o->unk92;
    return;
}

#endif

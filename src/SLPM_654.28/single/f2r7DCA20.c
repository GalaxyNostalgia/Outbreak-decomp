#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "sgl.h"
#include "thing.h"
#include "zone.h"
extern u8 D_0048AEB0[];

ItemInfo *func_00583E30(u8 i);
SglLink *func_00829350(s32 room, s32 variant, s32 place);
Zone *func_0082A030(DrawObjFull *obj, s32 n);
extern Thing D_003FFCA0[50];
extern char D_0083B0C0[];
extern f32 D_006E6EE4[];
extern s16 D_003967F4[][0x1E];
extern s32 D_0084E048[];
extern s8 D_0084E045[];
extern u16 D_0023BBA0;
extern u16 D_0038968E[];
extern u16 D_003967D6[][0x1E];
extern u16 D_00838D80[8];
extern u8 D_0023BB28;
extern u8 D_003967F8[][0x3C];
extern u8 D_006E5940[];
extern u8 D_00839AB0[];
extern u8 D_00839D50[];
extern u8 D_00839DF0[];
extern u8 D_00839ED0[];
extern u8 D_00839FD0[];
extern u8 D_0083A020[];
extern u8 D_0083A0A0[];
extern u8 D_0083A180[];
extern void (*D_00839BA0[])(s32 a0);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
s16 func_00583880(u8 a, u8 b);
s16 func_00584910(u8 i);
s32 F2_func_007E3A20(u8 *arg0);
s32 F2_func_007E4B20(u8 *arg1, s32 a1);
s32 F2_func_007E8870(DrawObjFull *arg0, u8 *arg1, s32 arg2);
s32 F2_func_007E8AD0(DrawObjFull *arg0, s32 arg1);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B6980(s32 a);
s32 func_005494C0();
s32 func_00549860();
s32 func_00551C20();
s32 func_00562BF0(void *z, DrawObjFull *o);
s32 func_00562C80(u16 who, u8 item);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s32 func_00635450(DrawObjFull *o, s32 a);
s32 func_00823780(DrawObjFull *obj);
s32 func_00823980(DrawObjFull *obj, s32 mask);
s32 func_00823DB0(DrawObjFull *obj);
s32 func_00823FF0(DrawObjFull *obj);
s32 func_008257E0(DrawObjFull *obj);
s32 func_00825CA0(s32 lo, s32 hi);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
s32 func_00826BD0(DrawObjFull *obj);
s32 func_008270C0(f32 r, f32 *pos, f32 *to);
s32 func_0082A1C0(DrawObjFull *obj);
s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit);
s32 func_0082B870(DrawObjFull *obj, s32 sw);
s32 func_0082C8C0(DrawObjFull *obj);
s32 func_00831C80(DrawObjFull *obj, s32 n);
s32 func_00831E30(DrawObjFull *obj);
s32 func_00831EF0(DrawObjFull *obj, u32 brave);
s32 func_008344E0(DrawObjFull *obj, u8 item, u8 at);
s32 func_00834630(DrawObjFull *obj, u8 item, u8 at);
s8 func_00581230(u8 i, u16 who);
s8 func_00582F40(u8 ia, u8 ib);
s8 func_00584800(u8 i);
s8 func_008264F0(DrawObjFull *obj, s32 not, s32 room, s32 check);
s8 func_00833250(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at);
s8 func_00833530(DrawObjFull *obj, u8 item, u8 *out);
s8 func_00833740(DrawObjFull *obj, s32 item, u8 *out);
s8 func_00835C50(DrawObjFull *obj, DrawObjFull *player, u8 *item, u16 id);
u8 func_00836150(DrawObjFull *obj, u8 slot);
u8 func_00836490(DrawObjFull *obj, u8 w);
void F2_func_001AC0B0(void);
void F2_func_006E84A0(u8 *arg1, s32 a1);
void func_001B27B0(s32 x, s32 line, s8 *fmt, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_005C15E0(DrawObjFull *p);
void func_005C1AC0(DrawObjFull *p, u8 slot);
void func_0064C130(u8 *m);
void func_0064E590(s32 to, s32 r, s32 req);
void func_0064FCB0(s32 unused, u8 *msg);
void func_006531C0(u8 *m);
void func_00820AC0(s32 n, u8 *data);
void func_00821950(s32 p, s32 obj, s32 take);
void func_00821B10(s32 player, s32 room, s32 gone);
void func_00821FE0(u8 *m, u8 from);
void func_00822090(u8 a, u8 *p);
void func_00823090(DrawObjFull *obj, u32 what);
void func_00823340(DrawObjFull *obj, u16 v);
void func_00827130(f32 *out, s32 id, s32 place);
void func_0082A690(DrawObjFull *obj, u16 v);
void func_0082AB20(DrawObjFull *obj);
void func_0082BB30(DrawObjFull *obj, s32 how);
void func_00831D80(DrawObjFull *obj);
void func_00831DD0(DrawObjFull *obj);

u8 func_00836150(DrawObjFull *obj, u8 slot) {
    ItemSlot *temp_s0;
    s16 temp_a0_2;
    s32 temp_a2;
    s32 var_a4;
    u16 temp_a0;
    u16 temp_v1;
    u8 *var_a3;
    u8 var_s1;

    u8 *temp_a1;

    temp_s0 = &D_003967D0[slot & 0xFF];
    var_s1 = 0xFF;
    if ((temp_s0 == NULL) || (temp_s0->active == 0)) {
        return 0xFF;
    }
    if (((s32)temp_s0->unk6 >= 0x2710) || ((s32)func_00583E30(slot)->unk15[0] > 0)) {
        if ((s32)(u16)temp_s0->owner > 0) {
            return (3 - func_00583E30(slot)->unk15[0]) & 0xFF;
        }
        return 0xFF;
    }
    if ((((s8)(func_00584800(slot))) == 0) || (temp_v1 = temp_s0->unk6, (temp_v1 == 0x135)) || (temp_v1 == 0x1C2)) {
        if (obj != NULL) {
            if (obj->unkB98 == 0) {
                if (temp_s0->unk6 == 0x106) {
                    return 0x35;
                }
                if (temp_s0->unk6 == 0xD2) {
                    return 0x36;
                }
                if (func_00583EA0(slot, 4) != 0) {
                    var_a3 = D_0083A020;
                } else if (func_00583EA0(slot, 0xC02) != 0) {
                    var_a3 = D_0083A0A0;
                } else {
                    var_a3 = D_0083A180;
                }
                goto block_33;
            }
            if (func_00583EA0(slot, 4) != 0) {
                var_a3 = D_0083A020;
            } else if (func_00583EA0(slot, 0xC02) != 0) {
                var_a3 = D_0083A0A0;
            } else {
                var_a3 = D_0083A180;
            }
            goto block_33;
        }
        if (func_00583EA0(slot, 4) != 0) {
            var_a3 = D_0083A020;
        } else if (func_00583EA0(slot, 0xC02) != 0) {
            var_a3 = D_0083A0A0;
        } else {
            var_a3 = D_0083A180;
        }
        goto block_33;
    }
    switch (func_00583EA0(slot, 0xF000)) {
    case 0x1000:
        var_a3 = D_00839D50;
block_33:
        var_a4 = 0;
        if (var_a3 == NULL) {
            return 0xFF;
        }
loop_41:
        temp_a2 = var_a4 * 6;
        temp_a1 = var_a3 + temp_a2;
        temp_a0 = FIELD(temp_a1, u16, 0);
        if (temp_a0 != 0xFFFF) {
            if ((temp_s0->unk6 == temp_a0) && (temp_a0_2 = temp_s0->unk24, ((temp_a0_2 < ((s16)(FIELD(temp_a1, u8, 2)))) == 0)) && (((s16)(FIELD(temp_a1, u8, 3))) >= temp_a0_2)) {
                var_s1 = FIELD((temp_a2 + var_a3), u8, 4);
            } else {
                var_a4 += 1;
                goto loop_41;
            }
        }
        return var_s1;
    case 0x2000:
        var_a3 = D_00839DF0;
        goto block_33;
    case 0x4000:
        var_a3 = D_00839ED0;
        goto block_33;
    case 0x8000:
        var_a3 = D_00839FD0;
        goto block_33;
    default:
        return 0xFF;
    }
}


s32 func_0082A1C0(DrawObjFull *obj) {
    u8 frame[0x60];
    Vec3 v;

    s32 var_s0;

    var_s0 = 0;
    v.x = obj->unk101C[0];
    v.z = obj->unk101C[2];
    v.y = 10.0f + obj->unk38[1];
    if (func_005494C0(obj->unk38, &v.x, (f32 *)(frame + 0x30), (f32 *)(frame + 0x50), -1, 0, (s32 *)(frame + 0x5C)) != 0) {
        switch ((u16)FIELD(frame, u16, 0x5C)) {
        case 4:
        case 0x10:
        case 8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
            if ((func_001916E0(obj->unk38, (const f32 *)(frame + 0x30)) < 55.0f) && (func_00191A70((f32)((s16)((obj->unk92 - obj->unk1038)))) <= (f32)0xE39) && (func_00635450(obj, 0x2000) != 0)) {
                var_s0 = 1;
            }
            break;
        }
    }
    return var_s0;
}

#endif

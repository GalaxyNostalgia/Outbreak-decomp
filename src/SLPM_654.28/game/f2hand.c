#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"

void *memset(void *p, s32 c, u32 n);
void F2_func_0066B860(u8 *arg0);

void F2_func_0066B860(u8 *arg0) {
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a3_3;
    s32 var_a4_2;
    s32 var_a6;
    s32 var_v0;
    u16 *var_a3_2;
    u16 *var_a4;
    u16 *var_a6_2;
    u16 temp_a2;
    u16 temp_a2_2;
    u16 temp_a4;
    u8 *temp_a3;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v1;

    var_a4 = FIELD(arg0, u16 *, 0x20);
    var_a3 = 0;
loop_2:
    temp_a2 = *var_a4;
    if (temp_a2 != 0xFF) {
        var_a4 = (u16 *)((u8 *)var_a4 + 2);
        temp_v1 = (u8 *)(u8 *)&D_0048AC10 + (var_a3 * 2);
        var_a3 += 1;
        FIELD(temp_v1, u16, 0x9A0) = temp_a2;
        goto loop_2;
    }
    var_a6 = 0;
    var_a2 = 0 * 4;
    do {
        temp_a3 = FIELD(((u8 *)(u8 *)arg0 + var_a2), u8 *, 0x24);
        var_a2_2 = 0;
        D_0048AC10.type[var_a6] = FIELD(temp_a3, u16, 0);
        D_0048AC10.sub[var_a6] = FIELD(temp_a3, u16, 2);
        var_a3_2 = (u16 *)((u8 *)temp_a3 + 4);
loop_6:
        temp_a4 = *var_a3_2;
        if (temp_a4 != 0xFF) {
            var_a3_2 = (u16 *)((u8 *)var_a3_2 + 2);
            temp_v0 = (u8 *)(u8 *)&D_0048AC10 + (var_a6 << 8) + (var_a2_2 * 2);
            var_a2_2 += 1;
            FIELD(temp_v0, u16, 0xAA0) = temp_a4;
            goto loop_6;
        }
        var_a6 += 1;
        var_a2 = var_a6 * 4;
    } while (var_a6 < 3);
    var_a3_3 = 0;
    var_v0 = 0 * 4;
    do {
        var_a4_2 = 0;
        var_a6_2 = FIELD(((u8 *)(u8 *)arg0 + var_v0), u16 *, 0x34);
loop_11:
        temp_a2_2 = *var_a6_2;
        if (temp_a2_2 != 0xFFFF) {
            var_a6_2 = (u16 *)((u8 *)var_a6_2 + 2);
            temp_v0_2 = (u8 *)(u8 *)&D_0048AC10 + (var_a3_3 << 8) + (var_a4_2 * 2);
            var_a4_2 += 1;
            FIELD(temp_v0_2, u16, 0xDB4) = temp_a2_2;
            goto loop_11;
        }
        var_a3_3 += 1;
        var_v0 = var_a3_3 * 4;
    } while (var_a3_3 < 3);
    memset(D_0048A010, 0xFF, 0x800);
}

/* Script op: starts the zones of kind 5 whose 0x40 is the op's first word anew, one use less, with three new numbers (the top byte of
   the third word: a mask for a random part of the second). */
extern s16 D_0023BD88;
extern u8 *D_0023BD90;
u16 func_001ADEF0(s32 a);
void func_00593FA0(u8 *p);
void func_005A8D50(u8 *p);
s32 F2_func_006723F0(s32 *op) {
    s32 def = op[0];
    u16 a = op[1];
    s32 b = op[2];
    u16 c = op[3];
    s32 n = (b & 0xFFFF) + (((u32)b >> 24) & (func_001ADEF0(0) & 0xFFFF));
    u8 *p;

    if (D_0023BD88 != 0x80) {
        for (p = (u8 *)D_0023BD90; p != NULL; p = *(u8 **)(p + 0x28)) {
            if (p[0x30] == 5 && *(s32 *)(p + 0x40) == def) {
                if (p[0x3C] == 0) {
                    func_005A8D50(p);
                }
                func_00593FA0(p);
                p[0x3C] = 1;
                p[0x32]--;
                *(s16 *)(p + 0x50) = a;
                *(s16 *)(p + 0x52) = n;
                *(s16 *)(p + 0x54) = c;
            }
        }
    }
    return 0;
}

#endif

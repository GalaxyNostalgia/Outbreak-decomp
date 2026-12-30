#include "common.h"

/* What our shots were fired with, in percent. */

extern u8 D_00389650[];         /* this match's counts (0x18: shots by kind of weapon) */
extern u8 D_00301D60[];         /* each player's records, 0x1CE4 bytes */

void *memset(void *p, s32 c, u32 n);


void func_0034CE90(u8 *p);
#ifdef NON_MATCHING   /* first draft */
void func_0034CE90(u8 *p) {
    u32 sum = 0;
    s16 left = 100;
    s16 i;

    memset(p, 0, 8);
    for (i = 0; i < 8; i++) {
        sum += FIELD(D_00389650, u32, 0x18 + i * 4);
    }
    if (sum != 0) {
        for (i = 1; i < 8; i++) {
            p[i] = FIELD(D_00389650, u32, 0x18 + i * 4) * 100 / sum;
            left -= p[i];
            if (left < 0) {
                left = 0;
            }
        }
    }
    p[0] = left;
}
#endif

void func_0034D120(u8 who, u8 *p);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0034D120(u8 who, u8 *p) {
    u8 *r = &D_00301D60[who * 0x1CE4];
    s32 shots = 0;
    u32 sum = 0;
    s16 left;
    s16 i;

    memset(p, 0, 8);
    for (i = 0; i < 48; i++) {
        shots += FIELD(r, u16, 0x6D4 + i * 0x98);
    }
    if (shots == 0) {
        return;
    }
    left = 0;
    for (i = 0; i < 8; i++) {
        sum += FIELD(r, u32, 0x2354 + i * 4);
    }
    if (sum != 0) {
        left = 100;
        for (i = 1; i < 8; i++) {
            p[i] = FIELD(r, u32, 0x2354 + i * 4) * 100 / sum;
            left -= p[i];
        }
        left = left < 0 ? 0 : left > 100 ? 100 : left;
    }
    p[0] = left;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0034D120(u8 who, u8 *p) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 var_a6;
    s64 temp_a2_2;
    s64 var_a0;
    s64 var_a3;
    s64 var_a4;
    s64 var_a4_2;
    s64 var_a5;
    s64 var_a6_2;
    s64 var_v1;
    u32 var_a0_2;
    u8 *temp_a5;

    u8 *temp_v1;

    memset(p, 0, 8);
    temp_a1 = (who & 0xFF) * 0x964;
    var_a6 = 0;
    var_a5 = 0;
    var_a0 = (s64)0 << 0x30;
    do {
        var_a4 = 0;
loop_2:
        temp_a0 = (s16)var_a4 * 2;
        var_a4 = (s16)((var_a4 + 1));
        var_a6 += FIELD((D_00301D60 + temp_a1 + ((var_a0 >> 0x30) * 0x90) + temp_a0), u16, 0xE8);
        if (var_a4 < 4) {
            goto loop_2;
        }
        var_a5 = (s16)((var_a5 + 1));
        var_a0 = (s64)var_a5 << 0x30;
    } while (var_a5 < 0x10);
    temp_v1 = D_00301D60 + temp_a1;
    if (var_a6 != 0) {
        var_a0_2 = 0;
        var_a3 = 0;
        do {
            temp_a2 = (s16)var_a3 * 4;
            var_a3 = (s16)((var_a3 + 1));
            var_a0_2 += FIELD(((u8 *)temp_v1 + temp_a2), s32, 0x9E8);
        } while (var_a3 < 8);
        var_a6_2 = 0x64;
        if (var_a0_2 != 0) {
            var_a4_2 = 1;
            do {
                temp_a2_2 = (s16)((s64)var_a4_2);
                temp_a5 = &p[temp_a2_2];
                var_a4_2 = (s16)((var_a4_2 + 1));
                *temp_a5 = (u8)((u32)(FIELD(((u8 *)temp_v1 + (temp_a2_2 * 4)), s32, 0x9E8) * 0x64) / var_a0_2);
                var_a6_2 = (s16)((var_a6_2 - *temp_a5));
            } while (var_a4_2 < 8);
            var_v1 = (s16)((s64)var_a6_2);
            if (var_v1 < 0) {
                var_v1 = 0;
            } else if (var_v1 >= 0x65) {
                var_v1 = 0x64;
            }
            var_a6_2 = (s16)((s64)var_v1);
        }
        *p = (u8)var_a6_2;
    }
}
#endif
#endif

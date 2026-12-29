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
#endif

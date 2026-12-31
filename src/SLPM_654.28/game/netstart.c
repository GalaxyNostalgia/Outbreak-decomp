#include "common.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "game.h"

/* State 7: a match begins: the consoles find each other and tell which characters they play. */

typedef struct {
    s32 unk0;
    u8 n;               /* 0x04 */
    u8 unk5[3];
    u8 kind[4];         /* 0x08 */
    u8 dress[4];        /* 0x0C */
    s16 unk10[4];
} Cast;

extern Cast D_002F88B0;
extern u16 D_0023BBA0[];        /* a number that all have: for what is random */
extern s32 D_0023BE9C[];        /* how long it has taken */
extern GameState *D_0023BEA0[];
extern s8 D_0023C290[];
extern u8 D_00825400[4][3];     /* (NETAQ.BIN) */

#define LINE FIELD(&D_0048BF60, s8, 0xC9)       /* the connection: below 0 it is gone */

void func_001AEE30(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 prio);
s32 func_001AF0A0(void);
void func_001B2C90(void);
void func_001B9140(s32 frames);
s32 func_008219A0(void);        /* NETAQ.BIN */
void func_008219F0(s32 n);
void func_00822300(void);
s32 func_00822330(void);
s32 func_00822940(void);

/* Our character, for the others. */
void func_005CE820(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = 0;
    m[3] = 0;
    m[4] = D_0048BF60.unk1D;
    m[5] = D_002F88B0.kind[0];
    m[6] = D_002F88B0.dress[0];
    m[7] = D_002F88B0.unk10[0];
    func_001AF000(6, m, 0, 4);
}

/* The first console's number for all. */
void func_005CE890(void);
#ifdef NON_MATCHING   /* first draft */
void func_005CE890(void) {
    u8 m[8];

    if (func_001AF0A0() != 0) {
        m[1] = 8;
        m[0] = 0;
        m[2] = 0;
        m[3] = 0;
        m[4] = 0;
        m[5] = 0;
        m[6] = D_0023BBA0[0];
        m[7] = (D_0023BBA0[0] & 0xFF00) >> 8;
        func_001AF000(6, m, 0, 4);
    }
}
#endif

void func_005CE900(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005CE900(void) {
    s32 i;
    s32 k;

    D_0023BEA0[0] = &D_0048BF60;
    switch (D_0023BEA0[0]->step) {
    case 0:
        func_00822300();
#ifdef PLATFORM_PC
        pc_online_names();
#endif
        D_0023BEA0[0]->step++;
        D_0023BEA0[0]->step2 = 0;
        break;
    case 1:
        if (func_00822330() != 0) {
            D_0023BE9C[0] = 0;
            D_0023BEA0[0]->step++;
            D_0023BEA0[0]->unkB6 = 0;
            D_0023BEA0[0]->unk62 = -1;
            for (i = 0; i < 4; i++) {
                for (k = 2; k >= 0; k--) {
                    D_00825400[i][k] = 0xFF;
                }
            }
        }
        break;
    case 2:
        D_0023BEA0[0]->unk62 = func_00822940();
        if ((u8)D_0023BEA0[0]->unk62 != 0) {
            D_0023BEA0[0]->step++;
        }
        break;
    case 3:
        D_0023BEA0[0]->step++;
        func_005CE820();
        func_001B2C90();
        break;
    case 4:
        if (func_008219A0() == (u8)D_0023BEA0[0]->unk62) {
            D_0023BEA0[0]->step++;
        } else {
            D_0023BEA0[0]->unkA++;
            if ((D_0023BEA0[0]->unkA & 0x1F) == 0) {
                func_005CE820();
            }
        }
        break;
    case 5:
        func_005CE890();
        D_0023BEA0[0]->step++;
        break;
    case 6:
        if (D_0023BEA0[0]->step2 != 0) {
            D_0023BEA0[0]->step++;
        }
        break;
    case 7:
        func_008219F0((u8)D_0023BEA0[0]->unk62);
        func_001B9140(3);
        func_005CE710(14);
        break;
    }
    if (D_0023BEA0[0]->step >= 2 && D_0023BEA0[0]->step < 7) {
        D_0023BE9C[0]++;
        if (D_0023BE9C[0] >= 3600) {
            LINE = -2;
        }
    }
    if (LINE < 0) {
        D_0023C290[0] = 1;
        LINE = -2;
        func_001AEE30();
        func_005CE710(12);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005CE900(void) {
    s32 var_a3;
    s32 var_a4;
    s32 var_v1;
    s8 temp_a0;
    s8 temp_a1;

    u8 *temp_v1;

    *D_0023BEA0 = &D_0048BF60;
    temp_a1 = (*D_0023BEA0)->step;
    switch (temp_a1) {
    case 0:
        func_00822300();
        (*D_0023BEA0)->step += 1;
        (*D_0023BEA0)->step2 = 0;
        break;
    case 1:
        if (func_00822330() != 0) {
            *D_0023BE9C = 0;
            var_a4 = 0;
            (*D_0023BEA0)->step += 1;
            (*D_0023BEA0)->unkB6 = 0;
            (*D_0023BEA0)->unk62 = -1;
            var_v1 = 0 * 2;
            do {
                var_a3 = 2;
loop_6:
                temp_v1 = &(&(*D_00825400)[var_v1 + var_a4])[var_a3];
                var_a3 -= 1;
                *temp_v1 = 0xFF;
                if (var_a3 >= 0) {
                    goto loop_6;
                }
                var_a4 += 1;
                var_v1 = var_a4 * 2;
            } while (var_a4 < 4);
        }
        break;
    case 2:
        (*D_0023BEA0)->unk62 = func_00822940();
        if ((u8)(*D_0023BEA0)->unk62 != 0) {
            (*D_0023BEA0)->step += 1;
        }
        break;
    case 3:
        (*D_0023BEA0)->step = temp_a1 + 1;
        func_005CE820();
        func_001B2C90();
        break;
    case 4:
        if (func_008219A0() == (u8)(*D_0023BEA0)->unk62) {
            (*D_0023BEA0)->step += 1;
        } else {
            (*D_0023BEA0)->unkA += 1;
            if (!((*D_0023BEA0)->unkA & 0x1F)) {
                func_005CE820();
            }
        }
        break;
    case 5:
        func_005CE890();
        (*D_0023BEA0)->step += 1;
        break;
    case 6:
        if ((*D_0023BEA0)->step2 != 0) {
            (*D_0023BEA0)->step = temp_a1 + 1;
        }
        break;
    case 7:
        func_008219F0((s32)(u8)(*D_0023BEA0)->unk62);
        func_001B9140(3);
        func_005CE710(0xE);
        break;
    }
    temp_a0 = (*D_0023BEA0)->step;
    if ((temp_a0 >= 2) && (temp_a0 < 7)) {
        *D_0023BE9C += 1;
        if (*D_0023BE9C >= 0xE10) {
            D_0048BF60.unkCC[1] = -2;
        }
    }
    if ((s8)D_0048BF60.unkCC[1] < 0) {
        *D_0023C290 = 1;
        D_0048BF60.unkCC[1] = -2;
        func_001AEE30();
        func_005CE710(0xC);
    }
}
#endif
#endif

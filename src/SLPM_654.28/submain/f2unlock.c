#include "common.h"
#ifdef VERSION_F2
#include "options.h"
#include "object.h"
#include "game.h"

extern DrawObjFull D_00476DD0[8];
extern u32 **F2_D_0035DA40[];               /* the groups of things to unlock */
extern u16 *F2_D_0035DAE0[];                /* lists of things a condition asks for, to 0xFFFF */
extern u16 F2_D_0038AE28;
extern u8 D_002F88B6[];                     /* the scenario */
extern u8 D_00389650[];
extern u8 D_00389696[];                     /* it was won */

/* ---- what the save has unlocked (func_003512D0), by hand from the asm for the PC ---- */

/* A save's two tables of results, played alone and with others: [scenario][character][difficulty], and the
   scenarios' own four. */
#define DONE(row, ch, diff) (FIELD(save, u16, 0x118 + (row) * 0x90 + (ch) * 8 + (diff) * 2) | \
                             FIELD(save, u16, 0xA7C + (row) * 0x90 + (ch) * 8 + (diff) * 2))
#define CLEAR(row, diff) (FIELD(save, u16, 0xF0 + (row) * 0x90 + (diff) * 2) | \
                          FIELD(save, u16, 0xA54 + (row) * 0x90 + (diff) * 2))
#define BIT(p, n) ((FIELD(p, u32, ((n) >> 5) * 4) >> ((n) & 0x1F)) & 1)

/* Some character did the scenario at this difficulty (or some difficulty with this character). */
static s32 by_anyone(u8 *save, s32 row, s32 diff) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 9; i++) {
        r |= DONE(row, i, diff) & 0xFF;
    }
    return r != 0;
}

static s32 with_him(u8 *save, s32 row, s32 ch) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        r |= DONE(row, ch, i) & 0xFF;
    }
    return r != 0;
}

/* One condition: its kind and two numbers. */
static s32 unlocked(u8 *save, u8 kind, u8 a, u8 b) {
    DrawObjFull *me = &D_00476DD0[D_0048BF60.unk1D];
    u16 *list;
    s32 i;
    s32 j;
    s32 n;

    switch (kind) {
    case 0:
        return 1;
    case 1:
        return (FIELD(save, u8, 8 + a) >> b) & 1;
    case 2:                             /* so many scenarios done */
        for (n = 0, i = 1; i < 6; i++) {
            for (j = 0; j < 4; j++) {
                if (CLEAR(i, j) != 0) {
                    n++;
                    break;
                }
            }
        }
        return n >= a;
    case 3:
        return BIT(save + 0x50 + a * 8, b);
    case 4:
        for (n = 0, i = 0; i < 4; i++) {
            n |= CLEAR(a, i) & 0xFF;
        }
        return n != 0;
    case 5:                             /* a list of things, all of them */
        for (list = F2_D_0035DAE0[a]; *list != 0xFFFF; list++) {
            if (!BIT(save + 0x28, *list)) {
                return 0;
            }
        }
        return 1;
    case 6:
        return *D_002F88B6 == a && BIT(D_00389650 + 0x48, b);
    case 7:                             /* the scenario at every difficulty */
    case 0xF:                           /* (at three) */
        for (i = 0; i < (kind == 7 ? 4 : 3); i++) {
            if (!by_anyone(save, a, i)) {
                return 0;
            }
        }
        return 1;
    case 8:                             /* every scenario with every character */
        for (i = 0; i < 8; i++) {
            for (j = 1; j < 6; j++) {
                if (!with_him(save, j, i)) {
                    return 0;
                }
            }
        }
        return 1;
    case 9:
        return with_him(save, b, a);
    case 0xA:
        return by_anyone(save, a, b);
    case 0xB:
        for (i = 0; i < 0xD * 0x14; i++) {
            if (!BIT(save + 0x28, i)) {
                return 0;
            }
        }
        return 1;
    case 0xC:                           /* the twenty of one group */
        for (i = 0; i < 0x14; i++) {
            if (!BIT(save + 0x28, a * 0x14 + i)) {
                return 0;
            }
        }
        return 1;
    case 0xD:                           /* every scenario at this difficulty */
        for (i = 1; i < 6; i++) {
            if (!by_anyone(save, i, a)) {
                return 0;
            }
        }
        return 1;
    case 0xE:                           /* so many scenarios with this character */
        for (n = 0, i = 1; i < 6; i++) {
            for (j = 0; j < 4; j++) {
                if (DONE(i, a, j) != 0) {
                    n++;
                    break;
                }
            }
        }
        return n >= b;
    case 0x10:
        return me->unkB98 == a && *D_00389696 != 0;
    case 0x11:
        return *D_002F88B6 == a && *D_00389696 != 0;
    case 0x12:
        return me->unkB98 == a && *D_002F88B6 == b && *D_00389696 != 0;
    }
    return 0;
}

/* Goes through the groups of things to unlock: sets the bit of each whose conditions now hold, and
   remembers which kinds are new (F2_D_0038AE28). An entry is a word (0: all of its conditions, else one
   of them), the conditions, and an end 0xFF with the kind of thing. */
void F2_func_003512D0(s32 at) {
    u8 *save = (u8 *)at;
    s32 g;
    s32 i;

    for (g = 0; F2_D_0035DA40[g] != NULL; g++) {
        for (i = 0; F2_D_0035DA40[g][i] != NULL; i++) {
            u32 *w = F2_D_0035DA40[g][i];
            u32 any = *w++;
            u32 *set = &FIELD(save, u32, 0x13A8 + g * 0x14 + (i >> 5) * 4);
            s32 ok = any == 0;

            for (; (*w & 0xFF) != 0xFF; w++) {
                s32 r = unlocked(save, *w & 0xFF, (*w >> 8) & 0xFF, (*w >> 16) & 0xFF);

                ok = any == 0 ? ok & r : ok | r;
            }
            if (ok && !(*set & (1u << (i & 0x1F)))) {
                *set |= 1u << (i & 0x1F);
                F2_D_0038AE28 |= 1 << ((*w >> 8) & 0xFF);
            }
        }
    }
}

#endif

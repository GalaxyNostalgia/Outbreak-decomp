#include "common.h"
#ifdef VERSION_F2
/* File 2's partners and what they are asked to use ("tell him to use it" on the item page, func_00823780's 0x20). */
#include "options.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "enemy.h"

typedef struct {
    u32 flags;          /* 0x10: a gun */
    u8 unk4[0x40];
} UseWeapon;

extern UseWeapon D_006E5940[];
s32 func_00583EA0(u8 slot, s32 mask);
s16 func_00583880(u8 with, u8 slot);
s8 func_00584800(u8 slot);
s16 func_00584910(u8 slot);
s8 func_00581B30(u8 slot, DrawObjFull *o);
s8 func_008366A0(DrawObjFull *o, u8 *items, s32 n);
s32 func_00834E60(DrawObjFull *o, u8 a, u8 b);
void func_005C15E0(DrawObjFull *o);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 F2_func_007E8870(DrawObjFull *o, u8 *items, s32 max);
s32 F2_func_007E8BA0(u8 *o, s32 slot, u8 *with);

void func_00820040(void) {
}

/* Uses what is used at once: 1 if anything came of it. */
static s32 useNow(DrawObjFull *o, u8 slot) {
    switch (func_00581B30(slot, o)) {
    case 1:
    case 3:
        return 1;
    case 2:                                         /* (used up) */
        func_005C13D0(o, slot);
        return 1;
    }
    return 0;
}

/* What partner o does when asked to use the item in slot: 0 nothing, 1 it's done, 2 takes it in hand, 3 loads the gun
   in his hand with it, 4 it can't be used now, 5 it's used up, 6 loads a gun that he must take in hand first (*gun). */
#ifdef NON_MATCHING   /* written for the PC */
s32 F2_func_007E74C0(DrawObjFull *o, u8 slot, u8 *gun) {
    u8 items[15];
    u8 pick = 0;
    s16 most, least, best;
    s16 kind;
    s32 found = 0;
    s32 r = 0;
    s32 n, i;
    s16 left;
    u16 id;
    ItemSlot *it;

    if ((o->unkBA4 & 0x02000000) || (FIELD(o, u16, 0x10BA) & 0x80) || slot == 0) {
        return 0;
    }
    left = D_003967D0[slot].unk24;
    id = D_003967D0[slot].unk6;
    if (func_00583EA0(slot, 2) != 0) {              /* rounds: the fullest gun that takes them */
        most = -1;
        best = -1;
        n = F2_func_007E8870(o, items, 8);
        for (i = 0; i < n; i++) {
            if (items[i] == 0 || items[i] == slot) {
                continue;
            }
            it = &D_003967D0[items[i]];
            if (it->active == 0 || func_00583EA0(items[i], 0xC01) == 0 || it->unk24 >= func_00584910(items[i])) {
                continue;
            }
            kind = func_00583880(slot, items[i]);
            if ((kind == 2 || kind == 0x17) && most < it->unk24) {
                *gun = items[i];
                most = it->unk24;
                r = o->unkC7C != items[i] ? 6 : 3;
                found = 1;
            } else if (!found && kind == 0xE && best < it->unk24) {
                best = it->unk24;
                r = 1;
                pick = items[i];
            }
        }
        if (r == 1) {
            func_00834E60(o, slot, pick);
        }
    } else if (func_00583EA0(slot, 0xC00) != 0) {   /* a magazine: filled from the emptiest box, or into its gun */
        least = 0x100;
        best = 0x100;
        n = F2_func_007E8870(o, items, 8);
        for (i = 0; i < n; i++) {
            if (items[i] == 0 || items[i] == slot) {
                continue;
            }
            it = &D_003967D0[items[i]];
            if (it->active == 0 || func_00583EA0(items[i], 3) == 0) {
                continue;
            }
            kind = func_00583880(slot, items[i]);
            if (kind == 0xD && left < func_00584910(slot) && it->unk24 < least) {
                r = 1;
                least = it->unk24;
                found = 1;
                pick = items[i];
            } else if (!found && kind == 0xB && it->unk24 < best) {
                *gun = items[i];
                best = it->unk24;
                r = o->unkC7C != items[i] ? 6 : 3;
            }
        }
        if (r == 1) {
            func_00834E60(o, slot, pick);
        }
    } else {
        switch (id) {
        case 0x2CF4:
            i = o->unk1E2 + 0x40;
            if (!(((u32 *)&D_0048AC10)[i >> 5] & (1 << (i & 0x1F)))) {
                return 0;
            }
            /* fall through */
        case 0xA0:
        case 0x2B02:
            if (func_00581B30(slot, o) == 2) {
                r = 5;
                func_005C13D0(o, slot);
            }
            break;
        case 0x136:
        case 0x137:
        case 0x13A:
        case 0x13C:
            if ((F2_func_007E8BA0((u8 *)o, slot, &pick) & 0xFF) != 0) {
                *gun = pick;
                r = o->unkC7C != pick ? 6 : 3;
            } else {
                r = useNow(o, slot);
            }
            break;
        default:
            if (func_00584800(slot) == 0 || id == 0x135 || id == 0x1C2) {
                r = useNow(o, slot);
            } else if (func_00583EA0(slot, 1) != 0 && left > 0) {
                if (id == 0x13 || id == 0x6C) {
                    return 0;
                }
                if (o->unkC7C != slot) {
                    r = 2;
                }
            } else if (func_00583EA0(slot, 0x10) != 0) {
                r = 4;
            }
            break;
        }
    }
    func_005C15E0(o);
    return r;
}

/* What the gun that o would choose is loaded with, once he has the item in slot too: 2, the gun in *gun and the fullest of
   what fits in *with; 0 nothing fits. */
s32 F2_func_007E4960(DrawObjFull *o, u8 slot, u8 *gun, u8 *with) {
    u8 items[8 + 1];
    u8 best = 0;
    s16 most = -1;
    s32 n, i;
    s16 kind;
    s8 k;
    u8 g;

    if (func_00583EA0(slot, 0xC02) == 0) {
        return 0;
    }
    n = F2_func_007E8870(o, items, 8);
    i = func_008366A0(o, items, n);
    if (i < 0) {                                    /* (no weapon: the original reads the byte before the list) */
        return 0;
    }
    g = items[i];
    if (g == 0) {
        return 0;
    }
    k = func_00584800(g);
    if (k <= 0 || !(D_006E5940[k].flags & 0x10)) {
        return 0;
    }
    items[n] = slot;
    for (i = 0; i < n + 1; i++) {
        kind = func_00583880(g, items[i]);
        if ((kind == 0x16 || kind == 12 || kind == 7 || kind == 1) && most < D_003967D0[items[i]].unk24) {
            most = D_003967D0[items[i]].unk24;
            best = items[i];
        }
    }
    if (best == 0) {
        return 0;
    }
    *gun = g;
    *with = best;
    return 2;
}
#endif
#endif

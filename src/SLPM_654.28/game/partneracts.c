#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "actions.h"

/* GAME.BIN: what a partner (single/pmoves.c) or the item page has a player do with items: 0 when it starts,
   1 when it can't. */

s16 func_00583880(u8 a, u8 b);
s8 func_005823A0(u8 a, u8 b);
s8 func_00581B30(u8 item, DrawObjFull *to);
void func_00581560(u8 item);
s32 func_005C0F30(DrawObjFull *o, s32 what);
s16 func_005C1240(DrawObjFull *o);
s32 func_005C1430(DrawObjFull *o, u8 item);
void func_005C15E0(DrawObjFull *o);
u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b);
void func_0061EF30(DrawObjFull *o, DrawObjFull *other);
DrawObjFull *func_0061F060(DrawObjFull *o);
void func_0064E360(DrawObjFull *o, s32 kind, u8 item);
void func_00346DE0(void *from, void *to, s16 *ang);

/* Puts items a and b together: loads or mixes them at once (kinds 7, 8, 0x16, 0x17), else action
   0x40 with func_005C2940's way. */
s32 func_006375B0(DrawObjFull *o, u8 a, u8 b) {
    s16 kind;
    u8 how;

    if (D_003967D0[a].active == 0) {
        return 1;
    }
    if (D_003967D0[b].active == 0) {
        return 1;
    }
    kind = func_00583880(a, b);
    switch (kind & 0xFF) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
        switch (func_005823A0(a, b)) {
        case 3:
            func_005C1430(o, b);
            break;
        }
        o->unkCA8 = func_005C1240(o);
        return 1;
    }
    how = func_005C2940(o, &a, &b);
    switch (how) {
    case 0:
    case 0xFF:
        return 1;
    }
    o->unk54F = 0x1C;
    GO_ON(o, 0x40);
    o->unkCAA[0] = a;
    o->unkCAA[1] = b;
    o->act[3] = how;
    return 0;
}

/* Holds item out for someone to take. */
s32 func_00637740(DrawObjFull *o, u8 item) {
    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (func_005C0F30(o, 6) != 0) {
        return 1;
    }
    o->unkC7F = item;
    if (o->unkC7C == item) {
        func_00581560(item);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    o->unk54F = 0x15;
    GO_ON(o, 0x24);
    func_0064E360(o, 2, item);
    return 0;
}

/* Gives item to `to`, turning to them. */
s32 func_00637990(DrawObjFull *o, DrawObjFull *to, u8 item) {
    s16 ang[4];

    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (func_005C0F30(o, 9) != 0) {
        return 1;
    }
    o->unk54F = 0x12;
    GO_ON(o, 0x21);
    func_00346DE0(o, to, ang);
    o->unkC = FRAMES(10);
    o->unkC4E = (s16)((u16)ang[1] - (u16)o->unk92) / o->unkC;
    switch (func_00581B30(item, to)) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        func_005C1430(o, item);
        func_005C15E0(o);
        break;
    case 3:
        break;
    }
    return 0;
}

/* Helps up the one next to o. */
s32 func_00637AF0(DrawObjFull *o) {
    DrawObjFull *other = func_0061F060(o);

    if (other == NULL) {
        return 1;
    }
    func_0061EF30(o, other);
    o->unkAB8 = 0;
    o->unkC78 = 0;
    o->unkC74 = 0;
    return 0;
}

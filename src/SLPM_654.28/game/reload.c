#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "actions.h"

/* GAME.BIN: putting rounds in a weapon, and putting two items together: the counts, and the
   actions that show it. */

extern ItemSlot D_003967D0[];
extern s16 D_003967F4[][0x1E];  /* their counts (ItemSlot.unk24) */
extern s16 D_003967F8[][0x1E];  /* their owners */
extern u16 D_006F17B8[][0x10];  /* per weapon hold, its motion for having it in hand */
extern u8 D_00389744[];          /* (1) the item page is up */
ItemInfo *func_00583DD0(ItemSlot *e);
ItemInfo *func_00583E30(u8 i);
s16 func_005838F0(ItemSlot *a, ItemSlot *b, s16 *arg);
void func_005815C0(u8 i);
s32 func_005C1430(DrawObjFull *o, u8 slot);
void func_005C15E0(DrawObjFull *p);
s16 func_005C1240(DrawObjFull *o);
u8 func_00556070(DrawObjFull *o, s32 slot, s32 kind);
s32 func_00543460(DrawObjFull *o, s32 track, f32 at, f32 speed);
ItemObj *func_005813A0(u8 i);
void func_0064C620(DrawObjFull *o, s32 kind);

/* Moves up to n from b to a: 1 done, 3 b is used up (and gone), 0 nothing to do. */
s32 func_005832D0(ItemSlot *a, ItemSlot *b, s16 n);
#ifdef NON_MATCHING   /* close */
s32 func_005832D0(ItemSlot *a, ItemSlot *b, s16 n) {
    s32 r = 0;
    s16 max = func_00583DD0(a)->max;

    if (max - a->unk24 < n) {
        n = max - a->unk24;
    }
    if (a->unk24 >= max) {
        return 0;
    }
    if (n > 0 && b != NULL && b->unk24 > 0) {
        if (b->unk24 >= n) {
            a->unk24 += n;
            b->unk24 -= n;
        } else {
            a->unk24 += b->unk24;
            b->unk24 = 0;
        }
        r = 1;
        if (b->unk24 <= 0) {
            func_005815C0(b->index);
            r = 3;
        }
    }
    return r;
}
#endif

/* The same, for the other kind of combination. */
s32 func_00583450(ItemSlot *a, ItemSlot *b, s16 n);
#ifdef NON_MATCHING   /* close */
s32 func_00583450(ItemSlot *a, ItemSlot *b, s16 n) {
    s32 r = 0;
    s16 max = func_00583DD0(a)->max;

    if (max - a->unk24 < n) {
        n = max - a->unk24;
    }
    if (a->unk24 >= max) {
        return 0;
    }
    if (n > 0 && b != NULL && b->unk24 > 0) {
        if (b->unk24 >= n) {
            a->unk24 += n;
            b->unk24 -= n;
        } else {
            a->unk24 += b->unk24;
            b->unk24 = 0;
        }
        r = 1;
        if (b->unk24 <= 0) {
            func_005815C0(b->index);
            r = 3;
        }
    }
    return r;
}
#endif

/* A magazine: a and b change what they hold (when a isn't full and b isn't empty). */
GAME_T(s32, ret_s8) func_005833D0(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 n = a->unk24;

    if (n < func_00583DD0(a)->max && b->unk24 > 0) {
        a->unk24 = b->unk24;
        r = 1;
        b->unk24 = n;
    }
    return r;
}

/* Item a (a weapon, carried) loaded from item b, up to n: 0 no, 1 yes, 2 / 3 one is used up. */
s8 func_00583140(u8 a, u8 b, s16 n);
#ifdef NON_MATCHING   /* close */
s8 func_00583140(u8 a, u8 b, s16 n) {
    ItemSlot *x;
    ItemSlot *y;
    s8 r = 0;
    u32 flags;
    s16 arg;

    if (n <= 0) {
        return 0;
    }
    x = &D_003967D0[a];
    if (x->active == 0) {
        return 0;
    }
    if ((u16)x->owner == 0) {
        return 0;
    }
    flags = func_00583DD0(x)->flags;
    if ((flags & 0xC01) && (flags & 0x100000)) {
        y = &D_003967D0[b];
        if (y->active != 0 && (u16)y->owner != 0) {
            switch (func_005838F0(x, y, &arg)) {
            case 1:
                r = func_00583450(x, y, n);
                break;
            case 0xB:
                r = func_005833D0(y, x);
                break;
            case 0xC:
                r = func_005833D0(x, y);
                break;
            case 0xD:
                r = func_005832D0(x, y, n);
                break;
            }
        }
    }
    return r;
}
#endif

/* o loads item a from item b (how 0: only our own player, 1: only the others; an NPC always): as
   func_00583140, what is used up leaves its hands, and the others are told (unkDA2-4). */
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n) {
    s8 r = 0;

    if (o->type != 1) {
        switch (how & 0xFF) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    switch (func_00583140(a, b, n)) {
    case 0:
        return 0;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        func_005C1430(o, a);
        func_005C15E0(o);
        break;
    case 3:
        r = 3;
        func_005C1430(o, b);
        func_005C15E0(o);
        break;
    }
    if ((how & 0xFF) == 1) {
        return r;
    }
    o->unkD92 |= 0x1000;
    o->unkDA2 = a;
    o->unkDA3 = b;
    o->unkDA4 = n;
    return r;
}

/* The next step's motion for the arms, over the legs' as when not hurt. */
#define HANDS(o, hurt, id, blend) \
    do { \
        (o)->act[2]++; \
        (o)->unkB9B = 0; \
        func_005A4490(o, 0x200D, 0.0f, 10.0f); \
        (o)->unkB9B = hurt; \
        func_005A4490(o, id, 0.0f, blend); \
    } while (0)

/* The arms' motion has come to its end. */
#define MOTION_OVER(o) ((s8)(o)->unk204[0xD] & 0x40)

#define ONCE_DONE(o, next) \
    do { \
        func_0055C030(o, (o)->unkBA8); \
        if (MOTION_OVER(o)) { \
            (o)->act[2] = next; \
        } \
    } while (0)

/* How the weapon in hand is held (WeaponInfo.hold). */
#define WEAPON_KIND(o) (D_006E5940[(u16)(o)->unkCA8].hold)

/* Action 0x38, reloading round by round for as long as the button (0x800) is held: a round goes in at
   the motion's frame, and the last one, or letting go, leads to step next. */
void func_00642420(DrawObjFull *o, ItemSlot *it, u8 next);
#ifdef NON_MATCHING   /* close */
void func_00642420(DrawObjFull *o, ItemSlot *it, u8 next) {
    if (func_00543460(o, 1, ((f32 *)o->unk204)[2], 1.0f) != 0) {
        switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    func_0055C030(o, o->unkBA8);
    if (MOTION_OVER(o)) {
        if (it->unk24 == func_00583E30(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        } else if (o->kind == D_0048BF60.unk1D && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        }
    }
}
#endif

/* (the same again, for the other kinds of weapon) */
void func_00642540(DrawObjFull *o, ItemSlot *it, u8 next);
#ifdef NON_MATCHING   /* close */
void func_00642540(DrawObjFull *o, ItemSlot *it, u8 next) {
    if (func_00543460(o, 1, ((f32 *)o->unk204)[2], 1.0f) != 0) {
        switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    func_0055C030(o, o->unkBA8);
    if (MOTION_OVER(o)) {
        if (it->unk24 == func_00583E30(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        } else if (o->kind == D_0048BF60.unk1D && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        }
    }
}
#endif

void func_00642660(DrawObjFull *o, ItemSlot *it, u8 next);
#ifdef NON_MATCHING   /* close */
void func_00642660(DrawObjFull *o, ItemSlot *it, u8 next) {
    if (func_00543460(o, 1, ((f32 *)o->unk204)[2], 1.0f) != 0) {
        switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    func_0055C030(o, o->unkBA8);
    if (MOTION_OVER(o)) {
        if (it->unk24 == func_00583E30(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        } else if (o->kind == D_0048BF60.unk1D && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = next;
        }
    }
}
#endif

/* Actions 0x38, 0x3E, 0x3F: reloading the weapon in hand, in the way its kind asks for (steps 0xA, 0x32,
   0x5A, 0x78 on): with a magazine or loose rounds (unkC83, among those carried), until it is full or
   there are none left. 0x3F takes it out first. */
void func_00642780(DrawObjFull *o) {
    u8 hurt = o->unkB9B;
    ItemSlot *it = &D_003967D0[o->unkC7C];

    o->unkBA4 |= 0x100;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1C;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (D_003967F4[o->unkC7C][0] == 0) {
            o->unkBA4 |= 0x100000;
        }
        if (o->act[1] == 0x3F) {
            o->act[2] = 5;
            func_005A4490(o, D_006F17B8[WEAPON_KIND(o)][0], 0.0f, 10.0f);
            return;
        }
    case 1:
        switch (D_006E5940[(u16)o->unkCA8].flags & 0x1E0) {
        case 0x20:
            o->act[2] = 0xA;
            break;
        case 0x40:
            o->act[2] = 0x32;
            break;
        case 0x80:
            o->act[2] = 0x5A;
            break;
        case 0x100:
            o->act[2] = 0x78;
            break;
        case 0x200:
            o->act[2] = 0xA;
            break;
        }
        break;
    case 0xA:
        o->unkC83 = func_00556070(o, o->unkC7C, 0xC);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x14;
            return;
        }
        o->act[2] = 0xC;
    case 0xC:
        o->unkC83 = func_00556070(o, o->unkC7C, 1);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x28;
            return;
        }
        o->act[2] = 0xFF;
    case 0xFF:
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        GO_ON_AT(o, 0, 1, 0);
        break;
    case 0x14:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1);
        break;
    case 0x15:
        ONCE_DONE(o, 0x16);
        break;
    case 0x16:
        HANDS(o, hurt, 0x2066, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x17:
        if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
            ONCE_DONE(o, 0xFF);
        } else {
            ONCE_DONE(o, 0x18);
        }
        break;
    case 0x18:
        HANDS(o, hurt, 0x2067, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x19:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x28:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x29:
        ONCE_DONE(o, 0x2A);
        break;
    case 0x2A:
        HANDS(o, hurt, 0x2065, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x2B:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
                if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                    o->act[3] = 0xFF;
                }
                func_0055C030(o, o->unkBA8);
                if (MOTION_OVER(o)) {
                    switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
                    case 3:
                        o->act[2] = 0xFF;
                        break;
                    }
                    if (o->act[3] == 0xFF) {
                        o->act[2] = 0xFF;
                    }
                    if (it->unk24 == func_00583E30(it->index)->max) {
                        o->act[2] = 0xFF;
                        return;
                    }
                }
            } else {
                if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                    o->act[3] = 0xFF;
                }
                func_0055C030(o, o->unkBA8);
                if (MOTION_OVER(o)) {
                    switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
                    case 3:
                        o->act[2] = 0x2C;
                        break;
                    }
                    if (o->act[3] == 0xFF) {
                        o->act[2] = 0x2C;
                    }
                    if (it->unk24 == func_00583E30(it->index)->max) {
                        o->act[2] = 0x2C;
                        return;
                    }
                }
            }
            break;
        case 0x38:
            if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
                func_00642420(o, it, 0xFF);
                return;
            }
            func_00642420(o, it, 0x2C);
            break;
        }
        break;
    case 0x2C:
        HANDS(o, hurt, 0x2067, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x2D:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x32:
        o->unkC83 = func_00556070(o, o->unkC7C, 0xC);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x3C;
            return;
        }
        o->act[2] = 0x34;
    case 0x34:
        o->unkC83 = func_00556070(o, o->unkC7C, 1);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x50;
            return;
        }
        o->act[2] = 0xFF;
    case 0x3C:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1);
        break;
    case 0x3D:
        ONCE_DONE(o, 0x3E);
        break;
    case 0x3E:
        HANDS(o, hurt, 0x2062, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3F:
        ONCE_DONE(o, 0x40);
        break;
    case 0x40:
        HANDS(o, hurt, 0x2066, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x41:
        ONCE_DONE(o, 0x42);
        break;
    case 0x42:
        HANDS(o, hurt, 0x2063, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x43:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x50:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x51:
        ONCE_DONE(o, 0x52);
        break;
    case 0x52:
        HANDS(o, hurt, 0x2062, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x53:
        ONCE_DONE(o, 0x54);
        break;
    case 0x54:
        HANDS(o, hurt, 0x2065, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x55:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                o->act[3] = 0xFF;
            }
            func_0055C030(o, o->unkBA8);
            if (MOTION_OVER(o)) {
                switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
                case 3:
                    o->act[2] = 0x56;
                    break;
                }
                if (o->act[3] == 0xFF) {
                    o->act[2] = 0x56;
                }
                if (it->unk24 == func_00583E30(it->index)->max) {
                    o->act[2] = 0x56;
                    return;
                }
            }
            break;
        case 0x38:
            func_00642540(o, it, 0x56);
            break;
        }
        break;
    case 0x56:
        HANDS(o, hurt, 0x2063, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x57:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x5A:
        o->unkC83 = func_00556070(o, o->unkC7C, 1);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x6E;
            return;
        }
        o->act[2] = 0xFF;
    case 0x6E:
        HANDS(o, hurt, 0x206C, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x6F:
        if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
            o->act[3] = 0xFF;
        }
        func_0055C030(o, o->unkBA8);
        if (MOTION_OVER(o)) {
            switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
            case 3:
                o->act[2] = 0xFF;
                break;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0xFF;
            }
            if (it->unk24 == func_00583E30(it->index)->max) {
                o->act[2] = 0xFF;
            }
        }
        break;
    case 0x78:
        o->unkC83 = func_00556070(o, o->unkC7C, 1);
        if (it->unk24 == func_00583E30(it->index)->max) {
            o->act[2] = 0xFF;
            return;
        }
        if (o->unkC83 != 0xFF) {
            o->act[2] = 0x8C;
            return;
        }
        o->act[2] = 0xFF;
    case 0x8C:
        HANDS(o, hurt, 0x206D, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x8D:
        switch (o->act[1]) {
        case 0x3E:
        case 0x3F:
            if ((o->kind == D_0048BF60.unk1D) && (o->ctrl.pressed & 0x10)) {
                o->act[3] = 0xFF;
            }
            func_0055C030(o, o->unkBA8);
            if (MOTION_OVER(o)) {
                switch (func_005C4270(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
                case 3:
                    o->act[2] = 0x8E;
                    break;
                }
                if (o->act[3] == 0xFF) {
                    o->act[2] = 0x8E;
                }
                if (it->unk24 == func_00583E30(it->index)->max) {
                    o->act[2] = 0x8E;
                    return;
                }
            }
            break;
        case 0x38:
            func_00642660(o, it, 0x8E);
            break;
        }
        break;
    case 0x8E:
        HANDS(o, hurt, 0x206E, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x8F:
        ONCE_DONE(o, 0xFF);
        break;
    case 5:
        if (func_0055C030(o, o->unkBA8) > 0) {
            if (WEAPON_KIND(o) == 2 || WEAPON_KIND(o) == 7) {
                o->act[2] = 6;
                func_005A4490(o, 0x2050, 0.0f, 10.0f);
                return;
            }
            o->act[2] = 1;
        }
        break;
    case 6:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 1;
        }
        break;
    case 7:
        if (func_00543460(o, 1, (o->unkB9B == 2) ? 34.0f : 26.0f, 1.0f)) {
            o->unkC7C = o->unkC7F;
            D_003967F8[o->unkC7C][0] = (o->type == 0) ? o->kind + 1 : o->unkBB4 + 5;
            func_005813A0(o->unkC7C);
            o->unkCA8 = func_005C1240(o);
        }
        func_0055C030(o, o->unkBA8);
        if (!(((f32 *)o->unk204)[0] < ((f32 *)o->unk204)[1])) {
            o->act[2] = 1;
        }
        break;
    }
}

/* Action 0x40: two items put together by the item page (unkCAA: [0] the one kept, [1] the one used, [2]
   how, 0x64 and 0x6E at once). */
void func_00643B50(DrawObjFull *o) {
    u8 hurt = o->unkB9B;
    ItemSlot *it = &D_003967D0[o->unkCAA[0]];

    o->unkBA4 |= 0x100;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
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
                GO_ON(o, 0x2F);
                o->act[3] = 0x40;
                return;
            }
            break;
        }
        break;
    case 1:
        o->act[2] = o->unkCAA[2] * 0xA;
        if (D_003967F4[o->unkC7C][0] == 0) {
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
        func_0055C4E0(o);
        GO_ON_AT(o, 0, 1, 0);
        break;
    case 0xA:
        HANDS(o, hurt, 0x2064, 6.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1);
        break;
    case 0xB:
        ONCE_DONE(o, 0xC);
        break;
    case 0xC:
        HANDS(o, hurt, 0x2066, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0xD:
        ONCE_DONE(o, 0xE);
        break;
    case 0xE:
        if (D_006E5940[(u16)o->unkCA8].flags & 0x200) {
            TAKE_STOP(o);
            return;
        }
        HANDS(o, hurt, 0x2067, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0xF:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x1E:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1);
        break;
    case 0x1F:
        ONCE_DONE(o, 0x20);
        break;
    case 0x20:
        HANDS(o, hurt, 0x2062, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x21:
        ONCE_DONE(o, 0x22);
        break;
    case 0x22:
        HANDS(o, hurt, 0x2066, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x23:
        ONCE_DONE(o, 0x24);
        break;
    case 0x24:
        HANDS(o, hurt, 0x2063, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x25:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x32:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x33:
        ONCE_DONE(o, 0x34);
        break;
    case 0x34:
        HANDS(o, hurt, 0x2065, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x35:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (D_00389744[0] == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030(o, o->unkBA8);
        if (MOTION_OVER(o)) {
            switch (func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1)) {
            case 3:
                o->act[2] = 0x36;
                break;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x36;
            }
            if (it->unk24 == func_00583E30(it->index)->max) {
                o->act[2] = 0x36;
            }
        }
        break;
    case 0x36:
        if (o->unkCAA[2] == 9) {
            TAKE_STOP(o);
            return;
        }
        HANDS(o, hurt, 0x2067, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x37:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x3C:
        HANDS(o, hurt, 0x2064, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3D:
        ONCE_DONE(o, 0x34);
        break;
    case 0x3E:
        HANDS(o, hurt, 0x2062, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x3F:
        ONCE_DONE(o, 0x36);
        break;
    case 0x40:
        HANDS(o, hurt, 0x2065, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x41:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (D_00389744[0] == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030(o, o->unkBA8);
        if (MOTION_OVER(o)) {
            switch (func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1)) {
            case 3:
                o->act[2] = 0x42;
                break;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x42;
            }
            if (it->unk24 == func_00583E30(it->index)->max) {
                o->act[2] = 0x42;
            }
        }
        break;
    case 0x42:
        HANDS(o, hurt, 0x2063, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x43:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x46:
        HANDS(o, hurt, 0x206C, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x47:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (D_00389744[0] == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030(o, o->unkBA8);
        if (MOTION_OVER(o)) {
            switch (func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1)) {
            case 3:
                o->act[2] = 0xFF;
                break;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0xFF;
            }
            if (it->unk24 == func_00583E30(it->index)->max) {
                o->act[2] = 0xFF;
            }
        }
        break;
    case 0x50:
        HANDS(o, hurt, 0x206D, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x51:
        if (o->kind == D_0048BF60.unk1D) {
            if (o->ctrl.pressed & 0x10) {
                o->act[3] = 0xFF;
            }
            if (D_00389744[0] == 1) {
                o->act[3] = 0xFF;
            }
        }
        func_0055C030(o, o->unkBA8);
        if (MOTION_OVER(o)) {
            switch (func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 1)) {
            case 3:
                o->act[2] = 0x52;
                break;
            }
            if (o->act[3] == 0xFF) {
                o->act[2] = 0x52;
            }
            if (it->unk24 == func_00583E30(it->index)->max) {
                o->act[2] = 0x52;
            }
        }
        break;
    case 0x52:
        HANDS(o, hurt, 0x206E, 10.0f);
        o->unk1E8[8] = 1;
        break;
    case 0x53:
        ONCE_DONE(o, 0xFF);
        break;
    case 0x64:
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 0xFF);
        GO_ON_AT(o, 0, 1, 0);
        func_0064C620(o, 1);
        break;
    case 0x6E:
        func_005C4270(o, 0, o->unkCAA[0], o->unkCAA[1], 0xFF);
        GO_ON_AT(o, 0, 1, 0);
        func_0064C620(o, 1);
        break;
    }
}

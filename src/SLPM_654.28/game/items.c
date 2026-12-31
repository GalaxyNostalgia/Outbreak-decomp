#include "common.h"
#include "item.h"

/* Item lookups by slot. */

s32 func_00583EA0(u8 i, s32 mask) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return mask & D_00716980[e->type].flags;
}

s8 func_00584790(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    return D_00716980[e->type].weapon;
}

s8 func_00584800(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return D_00716980[e->type].unkF;
}

extern s8 D_00716510[600];

/* By item id (ids from 10000 are id % 100 + 500). */
s8 func_00583D60(s16 id) {
    if (id >= 10000) {
        id = id % 100 + 500;
    }
    if (id < 0 || id >= 600) {
        return 0;
    }
    return D_00716510[id];
}

extern ItemInfo D_00717580;     /* (for no type) */

/* The type info of the item in slot i. */
ItemInfo *func_00583E30(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0 || e->type == 0xFF) {
        return &D_00717580;
    }
    return &D_00716980[e->type];
}

#include "object.h"
#include "options.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
s32 func_001AF510(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
#endif

s32 func_00584440(DrawObjFull *o, u8 slot);
void func_00585370(u8 slot, s32 player, s32 a);

/* (Room 0x29) the timed items (id 0x3717) o has on it count down (0xC84; 0xC88 too for
   character 6); one at 0 that func_00584440 takes goes through func_00585370. 1 when one did. */
#ifndef VERSION_F2
s32 func_00585EF0(DrawObjFull *o) {
    s32 i;
    s32 r = 0;
    ItemSlot *it;
    u8 *p;
    u8 s;

    if (o == NULL) {
        return 0;
    }
    if (D_00306590.unk1A != 0x29) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &o->unkC84[i];
        if (*p != 0) {
            it = &D_003967D0[*p];
            if (it->unk6 == 0x3717) {
                if (it->unk24 >= 0) {
                    it->unk24--;
                }
                if (it->unk24 == 0) {
                    s = *p;
                    if ((s8)func_00584440(o, s)) {
                        func_00585370(s, o->kind, 5);
                        r = 1;
                    }
                }
            }
        }
    }
    if (o->unkB98 == 6) {
        for (i = 0; i < 0x20; i++) {
            p = &o->unkC88[i];
            if (*p != 0) {
                it = &D_003967D0[*p];
                if (it->unk6 == 0x3717) {
                    if (it->unk24 >= 0) {
                        it->unk24--;
                    }
                    if (it->unk24 == 0) {
                        s = *p;
                        if ((s8)func_00584440(o, s)) {
                            func_00585370(s, o->kind, 5);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00585EF0(DrawObjFull *o) {
    return 0;
}
#endif

s16 func_00584910(u8 i);
#include "model.h"
s16 func_00342450(s16 id);
extern RoomObjModel D_0039A3D0;
extern void *D_006D5C30[];      /* the items' updates, by their type's kind */
void func_00561270(ItemSlot *e);
void func_005614B0(ItemSlot *e);

/* Item thing o turns into item id: its model's bones in their bind pose. */
void func_00561160(void *obj, u16 id) {
    ItemObj *o = obj;
    s32 i;

    if (o != NULL) {
        o->id = id;
        o->update = D_006D5C30[(s8)func_00583E30(o->index)->unk14];
        o->model = func_00342450((s16)id);
        if (o->model >= 0) {
            o->unk1 = 1;
            for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
                o->partOn[i] = 1;
                o->parts[i] = D_0039A3D0.world[o->model][i];
            }
        } else {
            o->unk1 = 0;
        }
    }
}

/* An item that comes back after a while (frame counts down): put in the room again if it's one of this room's and nobody
   has it. */
void func_00563170(ItemObj *o);
#ifdef NON_MATCHING   /* branch layout */
void func_00563170(ItemObj *o) {
    ItemSlot *e;

    o->unk1 = 0;
    o->frame--;
    if (o->frame == 0) {
        e = &D_003967D0[o->index];
        if (e != NULL) {
            if (e->active == 0) {
                return;
            }
            if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                func_00561270(e);
                if (e->flags & 0x200000) {
                    e->flags &= ~0x200000;
                    if ((u16)e->owner == 0) {
                        func_005614B0(e);
                    }
                }
            } else {
                e->flags &= ~0x200000;
            }
        }
    }
}
#endif

/* Slot e now holds item id: its type, and its thing in the room's look. */
void func_00584740(ItemSlot *e, s16 id) {
    e->unk6 = id;
    e->type = func_00583D60(id);
    if (e->obj != NULL) {
        func_00561160(e->obj, id);
    }
}

/* Turns the carried item in slot i into item id (with its count, func_00584910); 1 if done. */
s32 func_005846A0(u8 i, s16 id) {
    ItemSlot *e = &D_003967D0[i];
    s32 r = 0;

    if (e->active == 0) {
        return 0;
    }
    if (e->unk6 == id) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        func_00584740(e, id);
        e->unk24 = func_00584910(i);
        r = 1;
    }
    return r;
}

/* A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC). */
#ifndef VERSION_F2
s16 func_00584910(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    if (e->unk6 == 0x3717) {
        return D_00306590.unkC != 0 ? 0x258 : 0x4B0;
    }
    return D_00716980[e->type].max;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00716988[];

s16 func_00584910(u8 i) {
    ItemSlot *temp_v1;

    temp_v1 = &D_003967D0[i & 0xFF];
    if (temp_v1->active == 0) {
        return 0;
    }
    if (temp_v1->type == 0xFF) {
        return 0;
    }
    return FIELD((D_00716988 + (temp_v1->type * 0x18)), s16, 0);
}
#endif

s32 func_001AF540(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);

#ifdef NON_MATCHING   /* the original's jump table is indexed with addi (see CLAUDE.md) */
/* After combining (kind, giving item arg), the file notes it unlocks for o's character
   (func_0034B7D0): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19. */
#ifndef VERSION_F2
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (func_001AF540(o) == 0) {
        return;
    }
    c = o->unkB98;
    if (c == 3 && (kind == 15 || kind == 16)) {
        switch (arg) {
        case 0x136:
            func_0034B7D0(0x13, (u16)x, 0);
            return;
        case 0x13A:
            func_0034B7D0(0x14, (u16)x, 0);
            return;
        case 0x137:
            func_0034B7D0(0x15, (u16)x, 0);
            return;
        case 0x13B:
            func_0034B7D0(0x16, (u16)x, 0);
            return;
        case 0x13C:
            func_0034B7D0(0x17, (u16)x, 0);
            return;
        case 0x13D:
            func_0034B7D0(0x18, (u16)x, 0);
            return;
        }
        return;
    }
    if (c == 4 && ((u32)(kind - 0x11) < 2 || kind == 0x13)) {
        switch (arg) {
        case 0x71:
            func_0034B7D0(0x1A, 0, 0);
            return;
        case 0x1D:
            func_0034B7D0(0x1B, 0, 0);
            return;
        case 0x73:
            func_0034B7D0(0x1C, 0, 0);
            return;
        case 0:
        case 1:
            func_0034B7D0(0x1D, 0, 0);
            return;
        case 0xB:
            func_0034B7D0(0x1E, 0, 0);
            return;
        }
        return;
    }
    if ((kind == 9 || kind == 10) && arg == 0x72) {
        func_0034B7D0(0x19, 0, 0);
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o) {
    s64 temp_a0_2;
    s64 temp_v1;
    s64 var_v1;

    u8 temp_a0;

    if (func_001AF540(o) == 0) {
        return;
    }
    temp_a0 = o->unkB98;
    if (temp_a0 != 3) {
        goto block_12;
    }
    var_v1 = (s64)(s64)arg << 0x30;
    if (kind == 0xF) {
        goto block_5;
    }
    if (kind != 0x10) {
        goto block_11;
    }
    var_v1 = (s64)(s64)arg << 0x30;
block_5:
    temp_v1 = var_v1 >> 0x30;
    if ((u32)(temp_v1 - 0x136) >= 8) {
        return;
    }
    switch (temp_v1) {
    case 0x136: goto swNone_0x136;
    case 0x13B: goto swNone_0x13B;
    case 0x13A: goto swNone_0x13A;
    case 0x137: goto swNone_0x137;
    case 0x13C: goto swNone_0x13C;
    case 0x13D: goto swNone_0x13D;
    }
swNone_0x136:;
swNone_0x13B:;
    func_0034B7D0(0x13, x & 0xFFFF, 0);
    return;
swNone_0x13A:;
    func_0034B7D0(0x14, x & 0xFFFF, 0);
    return;
swNone_0x137:;
    func_0034B7D0(0x15, x & 0xFFFF, 0);
    return;
swNone_0x13C:;
swNone_0x13D:;
    func_0034B7D0(0x17, x & 0xFFFF, 0);
    return;
block_11:
block_12:
    if (temp_a0 != 4) {
        goto block_34;
    }
    if ((u32)(kind - 0x11) < 2) {
        goto block_15;
    }
    if (kind != 0x13) {
        goto block_33;
    }
block_15:
    temp_a0_2 = (s16)(arg);
    if (temp_a0_2 == 0xA0) {
        func_0034B7D0(0x27, 0, 0);
        return;
    }
    if (temp_a0_2 == 0xB) {
        func_0034B7D0(0x1E, 0, 0);
        return;
    }
    if (temp_a0_2 == 1) {
        func_0034B7D0(0x1D, 0, 0);
        return;
    }
    if (temp_a0_2 == 0) {
        func_0034B7D0(0x1D, 0, 0);
        return;
    }
    if (temp_a0_2 == 0x73) {
        func_0034B7D0(0x1C, 0, 0);
        return;
    }
    if (temp_a0_2 == 0x1D) {
        func_0034B7D0(0x1B, 0, 0);
        return;
    }
    if (temp_a0_2 == 0x71) {
        func_0034B7D0(0x1A, 0, 0);
        return;
    }
    if (temp_a0_2 == 0x75) {
        func_0034B7D0(0x18, 0, 0);
        return;
    }
    if (temp_a0_2 == 0x6A) {
        func_0034B7D0(0x16, 0, 0);
        return;
    }
    return;
    func_0034B7D0(0x16, 0, 0);
    return;
    func_0034B7D0(0x18, 0, 0);
    return;
    func_0034B7D0(0x1A, 0, 0);
    return;
    func_0034B7D0(0x1B, 0, 0);
    return;
    func_0034B7D0(0x1C, 0, 0);
    return;
    func_0034B7D0(0x1D, 0, 0);
    return;
    func_0034B7D0(0x1E, 0, 0);
    return;
    func_0034B7D0(0x27, 0, 0);
    return;
block_33:
block_34:
    if (kind == 9) {
        if (((s16)(arg)) == 0x72) {
            func_0034B7D0(0x19, 0, 0);
            return;
        }
        return;
    }
    if (kind != 0xA) {
        return;
    }
    if (((s16)(arg)) == 0x72) {
        func_0034B7D0(0x19, 0, 0);
        return;
    }
    return;
    func_0034B7D0(0x19, 0, 0);
    return;
}
#endif
#endif

/* The map mark of the item in slot i: 1 (flag 4), 2 (1), 3 (2), else 4; 0 for none. */
s8 func_00584C40(u8 i);
#ifdef NON_MATCHING   /* the last test folds into movz */
s8 func_00584C40(u8 i) {
    ItemSlot *e = &D_003967D0[i];
    u32 f;

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    f = D_00716980[e->type].flags;
    if (f & 4) {
        return 1;
    }
    if (f & 1) {
        return 2;
    }
    if (f & 2) {
        return 3;
    }
    return 4;
}
#endif

/* The flag (func_00540970) the item in slot i sets when taken, if it has flag 0x10; else -1. */
#ifndef VERSION_F2
s8 func_00584870(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (func_00583EA0(i, 0x10) == 0) {
        return -1;
    }
    return (s8)D_00716980[e->type].unkA[0];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0075D10A[];

s8 func_00584870(u8 i) {
    ItemSlot *temp_s0;

    temp_s0 = &D_003967D0[i & 0xFF];
    if (temp_s0->active == 0) {
        return -1;
    }
    if (temp_s0->type == 0xFF) {
        return -1;
    }
    if (func_00583EA0(i, 0x10) == 0) {
        return -1;
    }
    return ((temp_s0->unk6 == 0x2D1E) ? 0x12 : FIELD((F2_D_0075D10A + (temp_s0->type * 0x18)), s8, 0));
}
#endif

/* How an item's model shows on the menu, in hundredths and 0x10000ths of a turn. */
typedef struct {
    u16 scale;
    u16 rx;
    u16 rz;
    s16 y;
} ItemView;

extern ItemView D_00716100[];

/* Item id's model on the menu: its scale, angles about x and z, height. */
f32 func_005849B0(u16 id) {
    f32 r = 0.5f;
    s16 k;

    if (id >= 10000) {
        k = id % 100 + 500;
    } else {
        k = id;
    }
    if (k >= 0 && k < 600) {
        r = D_00716100[(s16)(u8)D_00716510[k]].scale / 100.0f;
    }
    return r;
}

u16 func_00584A80(u16 id) {
    u16 r = 0;
    s16 k;

    if (id >= 10000) {
        k = id % 100 + 500;
    } else {
        k = id;
    }
    if (k >= 0 && k < 600) {
        r = D_00716100[(s16)(u8)D_00716510[k]].rx;
    }
    return r;
}

u16 func_00584B10(u16 id) {
    u16 r = 0;
    s16 k;

    if (id >= 10000) {
        k = id % 100 + 500;
    } else {
        k = id;
    }
    if (k >= 0 && k < 600) {
        r = D_00716100[(s16)(u8)D_00716510[k]].rz;
    }
    return r;
}

f32 func_00584BA0(u16 id) {
    f32 r = 0.0f;
    s16 k;

    if (id >= 10000) {
        k = id % 100 + 500;
    } else {
        k = id;
    }
    if (k >= 0 && k < 600) {
        r = D_00716100[(s16)(u8)D_00716510[k]].y / 100.0f;
    }
    return r;
}

/* Tells the others: the item in slot is player's (5: 9, 8). */
#ifdef NON_MATCHING   /* a mask of slot that the original leaves out */
void func_00585370(u8 slot, s32 player, s32 a) {
    u8 msg[0x30];

    if (func_001AF510()) {
        msg[0] = 9;
        msg[1] = 8;
        *(s16 *)(msg + 4) = slot;
        msg[6] = player;
        msg[7] = a;
        func_001AF000(5, msg, 0, 4);
    }
}
#endif

#include "common.h"
#include "object.h"
#include "item.h"

/* GAME.BIN: the characters' item slots (unkC88). Character 6 has 4 more slots (1-4); character 7
   a pouch of 9 for each of the items 0x12C-0x12E (slots 1, 10, 19). */

void func_005C15E0(DrawObjFull *p);

/* Puts item slot in the first free of o's four (then func_005C15E0). */
void func_005C1A60(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] == 0) {
            o->unkC84[i] = D_003967D0[slot].index;
            break;
        }
    }
    func_005C15E0(o);
}

/* Item slot is added to p's extra slots. */
void func_005C1AC0(DrawObjFull *p, u8 slot) {
    u32 i;
    u16 id;

    if (p->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (p->unkC88[1 + i] == 0) {
                p->unkC88[1 + i] = D_003967D0[slot].index;
                break;
            }
        }
    }
    if (p->unkB98 == 7) {
        id = D_003967D0[slot].unk6;
        if (id >= 0x12C && id < 0x12F) {
            switch (id) {
            case 0x12C:
                for (i = 0; i < 9; i++) {
                    if (p->unkC88[1 + i] == 0) {
                        break;
                    }
                }
                p->unkC88[1 + i] = D_003967D0[slot].index;
                break;
            case 0x12D:
                for (i = 0; i < 9; i++) {
                    if (p->unkC88[10 + i] == 0) {
                        break;
                    }
                }
                p->unkC88[10 + i] = D_003967D0[slot].index;
                break;
            case 0x12E:
                for (i = 0; i < 9; i++) {
                    if (p->unkC88[19 + i] == 0) {
                        break;
                    }
                }
                p->unkC88[19 + i] = D_003967D0[slot].index;
                break;
            }
        }
    }
    func_005C15E0(p);
}

s32 func_00583EA0(u8 slot, s32 mask);
void func_0018D630(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);

/* Tidies p's slots: unkC84 (4: those with flag 0x20000 first, no repeats, packed) and unkC88
   (from 1: flag 0x20000 first, packed; character 7: sorted into her pouches). */
#ifdef NON_MATCHING   /* first draft */
void func_005C15E0(DrawObjFull *p) {
    u8 a[5];
    u8 b[0x21];
    u8 c[0x1D];
    u8 i;
    u8 n;
    u8 j;
    u8 k;
    u8 n1;
    u8 n2;
    u8 n3;

    for (i = 0; i < 5; i++) {
        a[i] = 0;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (p->unkC84[i] != 0 && func_00583EA0(p->unkC84[i], 0x20000) != 0) {
            a[n++] = p->unkC84[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->unkC84[i] != 0 && func_00583EA0(p->unkC84[i], 0x20000) == 0 && n < 4) {
            a[n++] = p->unkC84[i];
        }
    }
    if (n >= 2) {
        for (j = 0; j < n; j++) {
            if (a[j] != 0) {
                for (k = j + 1; k < n; k++) {
                    if (j != k && a[j] == a[k]) {
                        a[k] = 0;
                    }
                }
            }
        }
    }
    k = 0;
    for (j = 0; j < n; j++) {
        if (a[j] != 0) {
            k++;
        } else {
            a[k] = a[j + 1];
            a[j + 1] = 0;
            if (a[k] != 0) {
                k++;
            }
        }
    }
    n = k;
    for (i = 0; i < 4; i++) {
        if (i < n) {
            p->unkC84[i] = a[i];
        } else {
            p->unkC84[i] = 0;
        }
    }

    for (i = 0; i < 0x21; i++) {
        b[i] = 0;
    }
    if (p->unkB98 == 7) {
        memset(c, 0, 0x1D);
        n2 = 0;
        n3 = 0;
        n1 = n2;
        c[0] = p->unkC88[0];
        for (i = 1; i < 0x1D; i++) {
            k = p->unkC88[i];
            if (k != 0) {
                switch (D_003967D0[k].unk6) {
                case 0x12C:
                    c[1 + n1++] = k;
                    break;
                case 0x12D:
                    c[10 + n2++] = k;
                    break;
                case 0x12E:
                    c[19 + n3++] = k;
                    break;
                default:
                    c[0x1C] = k;
                    break;
                }
            }
        }
        func_0018D630(p->unkC88, c, 0x1D);
        return;
    }
    n = 1;
    for (i = 1; i < 0x20; i++) {
        if (p->unkC88[i] != 0 && func_00583EA0(p->unkC88[i], 0x20000) != 0) {
            b[n++] = p->unkC88[i];
        }
    }
    for (i = 1; i < 0x20; i++) {
        if (p->unkC88[i] != 0 && func_00583EA0(p->unkC88[i], 0x20000) == 0 && n < 0x20) {
            b[n++] = p->unkC88[i];
        }
    }
    for (i = 1; i < 0x20; i++) {
        if (i < n) {
            p->unkC88[i] = b[i];
        } else {
            p->unkC88[i] = 0;
        }
    }
}
#endif

#include "game.h"

extern DrawObjFull D_00476DD0[8];

s32 func_001AF540(DrawObjFull *o);
void func_001B6E80(s32 id, s32 bank);
s32 func_005C1C50(DrawObjFull *o);
s32 func_005C1CD0(DrawObjFull *o, s32 item);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s16 func_00583880(u8 a, u8 b);
s8 func_00584870(u8 i);
s8 func_00584C40(u8 i);
s8 func_00581230(u8 i, u16 who);
void func_00540970(u32 n);
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot);
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
void func_00585C20(s8 player, u8 slot);
void func_00585DA0(s8 player);
void func_006ACD70(u16 id, u8 player);
void func_006B9B50(s32 slot);
void func_006B9A20(void *m);
void func_0034B7D0(s32 a, s32 b, s32 c);
DrawObjFull *func_00651300(s32 i);
void func_0064E360(DrawObjFull *o, s32 kind, u8 item);
void func_006AE420(s32 mode, u8 player);
s32 func_006AC490(void);
s32 func_006AE410(void);
void func_006AE930(void);
s32 func_001AF510(void);
extern u8 D_00389740[];         /* the slot picked on the item menu */
extern u8 D_0048BF7D[];         /* our player number */
extern u8 D_0048BF7E[];
extern u16 D_0038968E[];        /* (file notes) items taken from others */
extern u16 D_00389690[];        /* items given */

/* (Nothing.) */
void func_005C3950(DrawObjFull *o, s32 a) {
}

/* Puts the mark of item slot (taken, so nobody holds it) on the map. */
void func_005C5FB0(DrawObjFull *o, u8 slot) {
    s32 k;
    struct {
        s8 kind;
        u8 slot;
        u16 room;
        s16 x;
        s16 y;
    } m;

    k = (s8)func_00584C40(slot);
    if (k != 0 && (u16)D_003967D0[slot].owner == 0) {
        m.slot = slot;
        m.kind = (s8)k - 1;
        m.room = (u8)D_003967D0[slot].unk1;
        m.x = D_003967D0[slot].pos[0];
        m.y = D_003967D0[slot].pos[2];
        func_006B9A20(&m);
    }
}

/* Takes item slot's mark off the map when nobody else holds it. */
void func_005C6080(DrawObjFull *o, u8 slot);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
void func_005C6080(DrawObjFull *o, u8 slot) {
    u16 own;

    func_00584C40(slot);
    own = D_003967D0[slot].owner;
    if (own == 0 || own == (o->type == 0 ? o->kind + 1 : o->unkBB4 + 5)) {
        func_006B9B50(slot);
    }
}
#endif

/* The file notes for taking item slot (from player from + 1, or the floor). */
void func_005C5E20(DrawObjFull *o, u8 from, u8 slot);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_005C5E20(DrawObjFull *o, u8 from, u8 slot) {
    DrawObjFull *p;

    if (from != 0) {
        p = &D_00476DD0[from - 1];
        if (p->unkBA0 & GAME(0x5E4, 0x3F0)) {
            return;
        }
        if (func_001AF540(o) == 1) {
            D_00389690[0]++;
            func_0034B7D0(0xB, D_003967D0[slot].unk6, p->unkB98);
        }
        if (func_001AF540(p) == 1) {
            D_0038968E[0]++;
            func_0034B7D0(0xA, D_003967D0[slot].unk6, o->unkB98);
        }
    } else if (func_001AF540(o) == 1) {
        func_0034B7D0(0x20, D_003967D0[slot].unk6, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_003967D6[][0x1E];
extern u8 D_00476888[];
extern u8 D_00476890[];
extern u8 F2_D_0047B7F8[];

void func_005C5E20(DrawObjFull *o, u8 from, u8 slot) {
    s32 temp_a3;
    s32 temp_s0;

    s32 var_a0;

    if (from != 0) {
        temp_s0 = from & 0xFF;
        if (!(FIELD((D_00476890 + (temp_s0 * 0x1100)), s32, 0) & 0x3F0)) {
            var_a0 = temp_s0 - 1;
            if (func_001AF540(o) == 1) {
                temp_a3 = temp_s0 * 0x1100;
                *D_00389690 += 1;
                func_0034B7D0(0xB, (s32) *D_003967D6[slot & 0xFF], (((FIELD((D_00476888 + temp_a3), u8, 0) & 0xF) << 0xC) | (FIELD((F2_D_0047B7F8 + temp_a3), u16, 0) & 0xFFF)) & 0xFFFF);
                var_a0 = temp_s0 - 1;
            }
            if (func_001AF540(&D_00476DD0[var_a0]) == 1) {
                *D_0038968E += 1;
                func_0034B7D0(0xA, (s32) *D_003967D6[slot & 0xFF], (((o->unkB98 & 0xF) << 0xC) | (o->unkBB4 & 0xFFF)) & 0xFFFF);
            }
        }
    } else if (func_001AF540(o) == 1) {
        func_0034B7D0(0x20, (s32) *D_003967D6[slot & 0xFF], 0);
    }
}
#endif
#endif

/* o takes item slot (from player from + 1, else the floor): only ours (mode 0) or another's
   (mode 1); func_00581230 says 0/2 no, 1 yes (from a player able to give: its slot freed, else
   handed over), the message; the notes; then (not mode 1) unkD92 records it. -1 not for o. */
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot) {
    DrawObjFull *p;

    if (o->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == D_0048BF7D[0]) {
            return -1;
        }
        break;
    }
    switch (func_00581230(slot, o->kind)) {
    case 2:
        return 0;
    case 0:
        return 0;
    case 1:
        if (from != 0) {
            if (D_00476DD0[from - 1].unkBA0 & GAME(0x5E4, 0x3F0)) {
                func_00585C20(from - 1, slot);
                func_00585DA0(from - 1);
            } else {
                o->unk54F = 0x3E;
                p = &D_00476DD0[from - 1];
                func_005C1430(p, slot);
                func_005C15E0(p);
            }
        }
        func_006ACD70(D_003967D0[slot].unk6, o->kind);
        break;
    }
    func_005C5E20(o, from, slot);
    if (mode != 1) {
        o->unkD92 |= 1;
        o->unkDA2 = slot;
        o->unkDA3 = from;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot) {
    DrawObjFull *temp_s4_2;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_a0;

    s64 temp_s4;

    if (o->type != 0) {
        return -1;
    }
    temp_s0 = mode & 0xFF;
    switch (temp_s0) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
    default:
block_9:
        switch (((s8)(func_00581230(slot, (u16)o->kind)))) {
        case 0:
            return 0;
        case 1:
            var_a0 = slot & 0xFF;
            if (from != 0) {
                temp_a0 = from & 0xFF;
                if (FIELD((D_00476890 + (temp_a0 * 0x1100)), s32, 0) & 0x3F0) {
                    temp_s4 = temp_a0 - 1;
                    func_00585C20((s8)((s8)(temp_s4)), slot);
                    func_00585DA0((s8)((s8)(temp_s4)));
                } else {
                    o->unk54F = 0x3E;
                    temp_s4_2 = &D_00476DD0[temp_a0 - 1];
                    func_005C1430(temp_s4_2, slot);
                    func_005C15E0(temp_s4_2);
                }
                var_a0 = slot & 0xFF;
            }
            func_006ACD70(*D_003967D6[var_a0], o->kind);
        default:
            func_005C5E20(o, from, slot);
            if (temp_s0 == 1) {
                return 1;
            }
            o->unkD92 |= 1;
            o->unkDA2 = slot;
            o->unkDA3 = from;
            return 1;
        case 2:
            return 0;
        }
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        goto block_9;
    }
}
#endif
#endif

/* o takes the item it picks up (unkC7A), giving up drop (one of its slots' items, 0 none):
   room for it, then a swap with the floor (func_005C4730) or its holder (func_005C4B00), or a
   combination (func_005C4400); the slot list, the map mark, the take's flag. 0 if it can't. */
s32 func_005C1E20(DrawObjFull *o, u8 drop);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
s32 func_005C1E20(DrawObjFull *o, u8 drop) {
    ItemSlot *s;
    u32 need;
    s32 have;
    s8 k;

    o->unkC7F = drop;
    s = &D_003967D0[o->unkC7A];
    o->unkC80[0] = s->index;
    if (o->type == 1) {
        return 0;
    }
    if (drop == 0) {
        if (D_00389740[0] < 4 || o->unkB98 < 6) {
            need = func_00583EA0(s->index, 0x20000) == 0 ? 1 : 2;
            if ((u32)func_005C1C50(o) < need) {
                return 0;
            }
        } else if (func_005C1CD0(o, s->index) == 0) {
            return 0;
        }
        if (func_005C4900(o, 0, (u8)s->owner, s->index) == 0) {
            return 1;
        }
        if (func_001AF540(o) == 1) {
            func_001B6E80(7, 0);
        }
        func_005C6080(o, s->index);
        goto add;
    }
    if ((D_0048BF60.unkB4[0] >= 2 && D_0048BF60.unkB4[1] == 1) ||
        func_00583880(drop, s->index) == 3) {
        switch (func_005C4400(o, 0, (u8)s->owner, drop, s->index)) {
        case 2:
            func_005C6080(o, s->index);
        case 1:
            if (func_001AF540(o) == 1) {
                func_001B6E80(5, 0);
            }
        case 0:
            return 1;
        }
    }
    need = func_00583EA0(s->index, 0x20000) == 0 ? 1 : 2;
    have = func_00583EA0(drop, 0x20000) == 0 ? 1 : 2;
    if (func_005C1C50(o) + have < need) {
        return 0;
    }
    if ((u16)s->owner == 0) {
        if (func_005C4730(o, 0, s->index, drop) == 0) {
            return 1;
        }
        func_005C6080(o, s->index);
        func_005C5FB0(o, drop);
        if (func_001AF540(o) == 1) {
            func_001B6E80(8, 0);
        }
        goto add;
    }
    if (func_005C4B00(o, 0, (u8)s->owner, s->index, drop) != 1) {
        return 1;
    }
    if (func_001AF540(o) == 1) {
        func_001B6E80(8, 0);
    }
    if (func_001AF540(o) == 1 && func_00583EA0(drop, 0x10) != 0) {
        k = func_00584870(drop);
        if (k != -1) {
            func_00540970(k);
        }
    }
    return 1;
add:
    if (D_00389740[0] >= 4 && o->unkB98 >= 6) {
        func_005C1AC0(o, s->index);
    } else {
        func_005C1A60(o, s->index);
    }
    if (func_001AF540(o) == 1 && func_00583EA0(s->index, 0x10) != 0) {
        k = func_00584870(s->index);
        if (k != -1) {
            func_00540970(k);
        }
    }
    return 1;
}
#endif

/* Each frame while o picks an item up with the item menu open: our choice of slot to give up
   (X takes, cancel drops the pick-up), after the holder lets go; closes the menu. 1 when done. */
s32 func_005C3C70(DrawObjFull *o, s32 busy);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
s32 func_005C3C70(DrawObjFull *o, s32 busy) {
    GameState *g = &D_0048BF60;
    u8 st;
    u8 h;
    DrawObjFull *p;
    s32 i;

    func_001AF510();
    func_006AE420(0, o->kind);
    if (func_006AC490() == 0) {
        return 0;
    }
    if (func_006AE410() == 1) {
        if (o->ctrl.pressed & 0x10) {
            func_006AE930();
            return 1;
        }
        return 0;
    }
    if (D_0048BF7E[0] == D_0048BF7D[0] + 1 && o->unk54F != 9 && (o->ctrl.pressed & 0xF30) == 0x200) {
        func_006AE930();
        func_006AE420(1, o->kind);
        return 0;
    }
    if (busy != 0) {
        return 0;
    }
    func_005C5FB0(o, o->unkC7A);
    func_005C3950(o, 0);
    st = g->unkB4[0];
    if (st < 2 && !(o->ctrl.pressed & 0x20)) {
        if (o->ctrl.pressed & 0x10) {
            func_0064E360(o, 2, o->unkC7A);
            func_006AE930();
            return 1;
        }
        return 0;
    }
    if (st != 0) {
        if (st < 2) {
            g->unkB4[0]++;
            return 0;
        }
        h = D_003967D0[o->unkC7A].owner;
        if (h != 0) {
            if (h < 5) {
                p = &D_00476DD0[h - 1];
            } else {
                p = func_00651300(h - 5);
                if (p == NULL) {
                    func_0064E360(o, 2, o->unkC7A);
                    func_006AE930();
                    return 1;
                }
            }
            if (p->act[0] != 1 || p->act[1] != 0x24) {
                func_0064E360(o, 2, o->unkC7A);
                func_006AE930();
                return 1;
            }
        }
        if (o->ctrl.pressed & 0x10) {
            func_0064E360(o, 2, o->unkC7A);
            func_006AE930();
            return 1;
        }
        if (!(o->ctrl.pressed & 0x20)) {
            return 0;
        }
        func_001B6E80(g->unkB4[1] == 1 ? 5 : 8, 0);
    }
    if (D_00389740[0] < 4) {
        func_005C1E20(o, o->unkC84[D_00389740[0]]);
    } else {
        if (o->unkB98 == 6) {
            for (i = 0; i < 4; i++) {
                if (o->unkC88[1 + i] == 0) {
                    func_005C1E20(o, o->unkC88[1 + i]);
                    break;
                }
            }
            if (i == 4) {
                func_0064E360(o, 2, o->unkC7A);
            }
        }
        if (o->unkB98 == 7) {
            switch (D_003967D0[o->unkC7A].unk6) {
            case 0x12C:
                for (i = 0; i < 3; i++) {
                    if (o->unkC88[1 + i] == 0) {
                        func_005C1E20(o, o->unkC88[1 + i]);
                        break;
                    }
                }
                if (i == 3) {
                    func_0064E360(o, 2, o->unkC7A);
                }
                break;
            case 0x12D:
                for (i = 0; i < 3; i++) {
                    if (o->unkC88[10 + i] == 0) {
                        func_005C1E20(o, o->unkC88[10 + i]);
                        break;
                    }
                }
                if (i == 3) {
                    func_0064E360(o, 2, o->unkC7A);
                }
                break;
            case 0x12E:
                for (i = 0; i < 3; i++) {
                    if (o->unkC88[19 + i] == 0) {
                        func_005C1E20(o, o->unkC88[19 + i]);
                        break;
                    }
                }
                if (i == 3) {
                    func_0064E360(o, 2, o->unkC7A);
                }
                break;
            default:
                func_0064E360(o, 2, o->unkC7A);
                break;
            }
        }
    }
    g->unkB4[0] = 0;
    func_006AE930();
    return 1;
}
#endif

s8 func_00582F40(u8 ia, u8 ib);
s8 func_005816C0(u8 ia, u8 ib);
s8 func_005818B0(u8 ia, u8 ib);
void func_00581320(u8 i);
void func_00581560(u8 slot);
void func_005810A0(u8 i, u8 who);
void func_005810E0(u8 i, u8 who);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);

/* mode 0: o must be us, 1: must not be (func_005C4900). */
#define CHECK_MODE(o, mode) \
    if ((o)->type != 0) { \
        return -1; \
    } \
    switch (mode) { \
    case 0: \
        if ((o)->kind != D_0048BF7D[0]) { \
            return -1; \
        } \
        break; \
    case 1: \
        if ((o)->kind == D_0048BF7D[0]) { \
            return -1; \
        } \
        break; \
    }

/* Combines o's item drop with slot, being taken from player from + 1 (0: the floor): 0 they
   don't, 1 some of slot is left (o takes it if there's room), 2 it is used up. */
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot) {
    s8 r = 0;
    DrawObjFull *p;

    CHECK_MODE(o, mode)
    switch (func_00582F40(drop, slot)) {
    case 0:
        return 0;
    case 1:
        r = 1;
        o->unk54F = 0x3E;
        if (func_005C1C50(o) == 0) {
            if (from) {
                func_00581320(slot);
            }
        } else if (func_00581230(slot, o->kind) == 1) {
            func_005C1A60(o, slot);
            func_005C15E0(o);
            if (from) {
                if (D_00476DD0[from - 1].unkBA0 & GAME(0x5E4, 0x3F0)) {
                    func_00585C20(from - 1, slot);
                    func_00585DA0(from - 1);
                } else {
                    o->unk54F = 0x3E;
                    p = &D_00476DD0[from - 1];
                    func_005C1430(p, slot);
                    func_005C15E0(p);
                }
            }
            func_005C5E20(o, from, slot);
        }
        break;
    case 2:
        r = 2;
        if (from) {
            if (D_00476DD0[from - 1].unkBA0 & GAME(0x5E4, 0x3F0)) {
                func_00585C20(from - 1, slot);
                func_00585DA0(from - 1);
            } else {
                o->unk54F = 0x3E;
                p = &D_00476DD0[from - 1];
                func_005C1430(p, slot);
                func_005C15E0(p);
            }
        }
        func_006ACD70(D_003967D0[drop].unk6, o->kind);
        func_005C5E20(o, from, drop);
        break;
    }
    if (mode == 1) {
        return r;
    }
    o->unkD92 |= 0x100;
    o->unkDA2 = drop;
    o->unkDA3 = slot;
    o->unkDA4 = from;
    return r;
}

/* o swaps its item drop for slot, on the floor (func_005816C0's 1; 0 when it can't). */
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop) {
    s8 r;

    CHECK_MODE(o, mode)
    if (o->unkC7C == drop) {
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    func_00581560(drop);
    r = func_005816C0(slot, drop);
    switch (r) {
    case 1:
        func_005C1430(o, drop);
        if (func_001AF0A0() != 0) {
            func_005810E0(drop, o->kind);
        }
        func_006ACD70(D_003967D0[slot].unk6, o->kind);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0x20, D_003967D0[slot].unk6, 0);
        }
        break;
    case 0:
    case 2:
        func_0064E360(o, 2, slot);
        return 0;
    }
    if (mode == 1) {
        return r;
    }
    o->unkD92 |= 2;
    o->unkDA2 = slot;
    o->unkDA3 = drop;
    return r;
}

extern u8 D_00476890[];         /* D_00476DD0[-1].unkBA0 */

/* o swaps its item drop for slot, carried by player from + 1 (as func_005C4730); our notes count
   it both ways. */
#ifdef NON_MATCHING   /* two loads swapped before the last func_0034B7D0 */
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop) {
    DrawObjFull *us;
    u8 got;
    u8 gave;
    s32 *st;
    DrawObjFull *other;
    s8 r;

    if (o->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != D_0048BF7D[0]) {
            return -1;
        }
        other = &D_00476DD0[from - 1];
        us = o;
        got = slot;
        gave = drop;
        break;
    case 1:
        if (o->kind == D_0048BF7D[0]) {
            return -1;
        }
        us = &D_00476DD0[from - 1];
        other = o;
        gave = slot;
        got = drop;
        break;
    }
    if (o->unkC7C == drop) {
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    func_00581560(drop);
    r = func_005818B0(slot, drop);
    switch (r) {
    case 1:
        if (from) {
            if (func_001AF0A0() != 0) {
                if (D_00476DD0[from - 1].unkBA0 & GAME(0x5E4, 0x3F0)) {
                    func_005810E0(slot, from - 1);
                } else {
                    func_005810A0(slot, from - 1);
                }
                func_005810A0(drop, o->kind);
                if (func_001AF4D0() == 1) {
                    func_005810E0(slot, 0xFF);
                    func_005810E0(drop, 0xFF);
                }
            }
            st = (s32 *)((u8 *)D_00476890 + from * sizeof(DrawObjFull));
            if (*st & 0x5E4) {
                func_00585DA0(from - 1);
            } else {
                o->unk54F = 0x3E;
                func_005C15E0(&D_00476DD0[from - 1]);
            }
            func_005C15E0(o);
            func_006ACD70(D_003967D0[drop].unk6, o->kind);
            if (func_001AF540(us) == 1 && !(*st & 0x5E4)) {
                D_0038968E[0]++;
                func_0034B7D0(0xA, D_003967D0[got].unk6, other->unkB98);
                D_00389690[0]++;
                func_0034B7D0(0xB, D_003967D0[gave].unk6, other->unkB98);
            }
        }
        break;
    case 0:
    case 2:
        func_0064E360(o, 2, slot);
        return 0;
    }
    if (mode == 1) {
        return r;
    }
    o->unkD92 |= 4;
    o->unkDA2 = slot;
    o->unkDA3 = drop;
    o->unkDA4 = from;
    return r;
}
#endif

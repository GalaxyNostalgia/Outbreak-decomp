#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"

/* File 2 says how many slots there is room for. */
#ifdef VERSION_F2
#define SLOTS8 , 8
#define F2_SLOTS , s32 room
#else
#define SLOTS8
#define F2_SLOTS
#endif

/* SINGLE.BIN: what a partner thinks of an item lying about: leave it, take it, or take it for one
   of its own. */

/* Per character: when it takes healing items. */
typedef struct {
    s8 virus;           /* below this virus gauge: none of those against it */
    s8 health;          /* at this % of its health or less */
    u16 flags;          /* 1, 2, 4: its three lists from their ends */
} CareRow;

/* (weapon flags, D_006E5940: 0x10 a gun) */
typedef struct {
    s32 flags;
    u8 unk4[0x40];
} PickWeapon;

typedef struct {
    s16 v[6];
} Ids6;

typedef struct {
    s16 v[3];
} Ids3;

typedef struct {
    s16 v[10];
} Ids10;

extern CareRow D_0083A1B0[8];
extern u8 D_00839D20[][5];      /* per character, the kinds of item it keeps first (D_0083A1D0's + 1) */
extern s8 (*D_0083A1D0[5])(DrawObjFull *obj, u8 *items, s32 n);
extern Ids6 D_0083A200;         /* against poison and bleeding */
extern Ids3 D_0023B988;         /* against the virus */
extern Ids10 D_0083A210;        /* healing */
extern PickWeapon D_006E5940[];

void *memset(void *p, s32 c, u32 n);
s32 func_00562C80(u8 who, u8 item);
ret_s16 func_00583880(u8 a, u8 b);
ItemInfo *func_00583E30(u8 i);
s32 func_00583EA0(u8 i, s32 mask);
ret_s8 func_00584800(u8 i);
ret_s16 func_00584910(u8 slot);
s32 func_005C1C50(DrawObjFull *obj);
s32 func_005C1CD0(DrawObjFull *obj, s32 item);
f32 func_00636540();            /* (our own player's virus gauge) */
u8 func_008360C0(DrawObjFull *obj, u16 id);
u8 func_00836150(DrawObjFull *obj, u8 slot);
s32 func_00836BD0(DrawObjFull *obj, u8 *slots F2_SLOTS);

/* How many slots an item takes. */
#define SIZE(i) (func_00583EA0(i, 0x20000) ? 2 : 1)

s8 func_00833530(DrawObjFull *obj, u8 item, u8 *out);
s8 func_00833740(DrawObjFull *obj, u8 item, u8 *out);
s8 func_00833C90(DrawObjFull *obj, u8 item, u8 *out);

/* What obj makes of item: 0 leaves it, 1 and 3 takes it, 2 takes it for *out, 4 adds it to *out. */
#ifndef VERSION_F2
s8 func_008333F0(DrawObjFull *obj, u8 item, u8 *out) {
    ItemSlot *e;
    s8 r;

    *out = 0;
    if (item == 0) {
        return 0;
    }
    e = &D_003967D0[item];
    if (e->active == 0 || !(e->flags & 1)) {
        return 0;
    }
    if ((u16)e->owner == 0) {
        if ((u8)e->unk1 != (u8)obj->unk1E2) {
            return 0;
        }
        if (func_00583E30(item)->unk15[1] != 0) {
            return 0;
        }
    } else if (obj->unk1E2 != D_00306590.unk1C) {
        return 0;
    }
    if (func_00562C80(obj->kind, item) == 0) {
        return 0;
    }
    r = func_00833530(obj, item, out);
    if (r != 0 && r == 2) {
        r = func_00833740(obj, item, out);
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_008333F0(DrawObjFull *obj, u8 item, u8 *out) {
    ItemSlot *temp_v1;
    s32 temp_a0;

    s64 var_v0;

    *out = 0;
    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    temp_a0 = item & 0xFF;
    if (FIELD(obj, u16, 0x10BA) & 1) {
        return 0;
    }
    if (temp_a0 == 0) {
        return 0;
    }
    temp_v1 = &D_003967D0[temp_a0];
    if (temp_v1->active != 0) {
        if (!(temp_v1->flags & 1)) {
            return 0;
        }
        if ((u16)temp_v1->owner == 0) {
            if ((u8)temp_v1->unk1 != FIELD(obj, u8, 0x1E2)) {
                return 0;
            }
            if (func_00583E30(item)->unk15[1] != 0) {
                return 0;
            }
            if (func_00562C80((u16)obj->kind, item) == 0) {
                return 0;
            }
            var_v0 = (s8)(func_00833530(obj, item, out));
            if ((var_v0 != 0) && (var_v0 == 2)) {
                var_v0 = (s8)(func_00833740(obj, (s32)item, out));
            }
            return (s8)var_v0;
        }
        if (obj->unk1E2 != D_00306590.unk1C) {
            return 0;
        }
        if (func_00562C80((u16)obj->kind, item) == 0) {
            return 0;
        }
        var_v0 = (s8)(func_00833530(obj, item, out));
        if ((var_v0 != 0) && (var_v0 == 2)) {
            var_v0 = (s8)(func_00833740(obj, (s32)item, out));
        }
        return (s8)var_v0;
    }
    return 0;
}
#endif

/* Is there room for it: 1 yes, 3 in the bag (character 6), 4 on top of *out, 2 if something goes. */
#ifdef NON_MATCHING   /* registers */
s8 func_00833530(DrawObjFull *obj, u8 item, u8 *out) {
    s32 size = SIZE(item);
    s32 room = func_005C1C50(obj);
    s32 bag;
    s32 i;
    u8 w;

    if (room >= size) {
        return 1;
    }
    if (obj->unkB98 == 6) {
        bag = func_005C1CD0(obj, item);
        if (bag >= size) {
            return 3;
        }
    }
    w = func_008360C0(obj, D_003967D0[item].unk6);
    if (w > 0 && (s16)func_00583880(item, w) == 3) {
        *out = w;
        return 4;
    }
    for (i = 0; i < 4; i++) {
        u8 *p = &obj->unkC84[i];
        if (*p != 0 && func_00583E30(*p)->unk15[0] <= 0) {
            if (room + SIZE(*p) >= size) {
                return 2;
            }
        }
    }
    if (obj->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->unkC84[i] != 0) {
                u8 *p = &FIELD(obj, u8, GAME(0xC89, 0xC99) + i);
                if (func_00583E30(*p)->unk15[0] <= 0) {
                    if (bag + SIZE(*p) >= size) {
                        return 2;
                    }
                }
            }
        }
    }
    return 0;
}
#endif

/* Which of its items (with the new one) go first when there isn't room for all: 1 none has to, 2
   *out does, 0 the new one. */
#ifdef NON_MATCHING   /* first draft */
s8 func_00833740(DrawObjFull *obj, u8 item, u8 *out) {
    u8 spare[9];        /* those that can go */
    u8 keep[9];
    u8 slots[8];
    u8 gun;
    s32 spares = 0;
    s32 used = 0;
    s32 kept = 0;
    s32 room, n, i, k, total, pick, size;
    s8 r = 0;
    u8 kind, v, best;

    if (item == 0) {
        return 0;
    }
    memset(spare, 0, 9);
    memset(keep, 0, 9);
    room = 4;
    if (obj->unkB98 == 6) {
        room = 8;
    }
    n = func_00836BD0(obj, slots SLOTS8);
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p == 0) {
            continue;
        }
        if (func_00583E30(*p)->unk15[0] > 0) {
            keep[kept++] = *p;
            used += SIZE(*p);
        } else {
            spare[spares++] = *p;
        }
    }
    if ((u16)D_003967D0[item].owner != 0) {
        gun = 0;
        if (func_00583E30(item)->unk15[0] > 0) {
            keep[kept++] = item;
            used += SIZE(item);
        } else {
            r = func_00833C90(obj, item, &gun);
            if (r != 0) {
                if (r == 2 && gun != 0) {
                    for (i = 0; i < spares; i++) {
                        if (spare[i] == gun) {
                            keep[kept++] = gun;
                            used += SIZE(gun);
                            for (; i < spares; i++) {
                                spare[i] = spare[i + 1];
                            }
                            spares--;
                            break;
                        }
                    }
                }
                keep[kept++] = item;
                used += SIZE(item);
            } else {
                spare[spares++] = item;
            }
        }
    } else {
        spare[spares++] = item;
    }

    if (room < used && spares == 0) {
        best = 0;
        pick = -1;
        for (i = 0; i < kept; i++) {
            if (keep[i] != 0) {
                v = func_00836150(obj, keep[i]);
                if (v >= best) {
                    best = v;
                    pick = i;
                }
            }
        }
        if (pick < 0) {
            return 0;
        }
        if (keep[pick] == item) {
            return 0;
        }
        *out = keep[pick];
        return 2;
    }

    total = spares;
    for (k = 0; spares > 0; k++) {
        kind = k < 5 ? D_00839D20[obj->unkB98][k] : 0;
        if (kind != 0) {
            if (r == 2 && (kind == 1 || kind == 2)) {
                r = 0;
                continue;
            }
            pick = (s8)D_0083A1D0[kind - 1](obj, spare, total);
        } else {
            best = 0xFF;
            pick = -1;
            for (i = 0; i < total; i++) {
                if (spare[i] != 0) {
                    v = func_00836150(obj, spare[i]);
                    if (v < best) {
                        best = v;
                        pick = i;
                    } else if (v == 0xFF && best == 0xFF) {
                        best = v;
                        pick = i;
                    }
                }
            }
            if (pick < 0) {
                break;
            }
        }
        if (pick >= 0) {
            size = SIZE(spare[pick]);
            if (kept >= room || room < used + size) {
                break;
            }
            used += size;
            spares--;
            keep[kept++] = spare[pick];
            spare[pick] = 0;
        }
    }
    if (spares >= 2) {
        return 0;
    }
    if (spares == 0) {
        return 1;
    }
    for (i = 0; i < total; i++) {
        if (spare[i] != 0) {
            if (spare[i] == item) {
                return 0;
            }
            *out = spare[i];
            return 2;
        }
    }
    return 0;
}
#endif

/* Does it need item now: ammunition for a gun (*out) that isn't full (2); medicine it could use (1). */
#ifdef NON_MATCHING   /* the order of the lists' loops */
s8 func_00833C90(DrawObjFull *obj, u8 item, u8 *out) {
    u8 slots[8];
    s32 i;

    if (func_00583EA0(item, 2)) {
        u8 gun = 0;
        s16 most = -1;
        s32 n = func_00836BD0(obj, slots SLOTS8);

        for (i = 0; i < n; i++) {
            u8 *p = &slots[i];
            if (*p != 0 && (s16)func_00583880(item, *p) == 2 && most < D_003967D0[*p].unk24) {
                most = D_003967D0[*p].unk24;
                gun = *p;
            }
        }
        if (gun == 0) {
            return 0;
        }
        if (most < (s16)func_00584910(gun)) {
            *out = gun;
            return 2;
        }
    } else if (func_00583EA0(item, 4)) {
        if ((obj->unkBA0 & 2) && D_003967D0[item].unk6 == 0x137) {
            return 1;
        }
        if (obj->unkBA0 & 1) {
            Ids6 ids = D_0083A200;
            u16 *id = &D_003967D0[item].unk6;

            for (i = 0; i < 6; i++) {
                if (*id == ids.v[(D_0083A1B0[obj->unkB98].flags & 1) ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        if (!(obj->unkBA4 & 0x1000) && obj->unkBB6 == 0 && obj->unkBB8 == 0 && obj->unkBBA == 0) {
            CareRow *row = &D_0083A1B0[obj->unkB98];
            if (!(func_00636540() < row->virus)) {
                Ids3 ids = D_0023B988;
            u16 *id = &D_003967D0[item].unk6;

                for (i = 0; i < 3; i++) {
                    if (*id == ids.v[(row->flags & 2) ? 2 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        if (100.0f * ((f32)FIELD(obj, s16, 0x544) / (f32)FIELD(obj, s16, 0x546)) <= D_0083A1B0[obj->unkB98].health) {
            Ids10 ids = D_0083A210;
            u16 *id = &D_003967D0[item].unk6;

            for (i = 0; i < 10; i++) {
                if (*id == ids.v[(D_0083A1B0[obj->unkB98].flags & 4) ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#endif

/* D_0083A1D0: the best (lowest func_00836150) of one kind among items, -1 none. */

/* A gun; failing that, another weapon. */
s8 func_008366A0(DrawObjFull *obj, u8 *items, s32 n);
#ifdef NON_MATCHING   /* registers */
s8 func_008366A0(DrawObjFull *obj, u8 *items, s32 n) {
    u8 bestGun;
    s32 i = 0;
    s8 w;
    s8 gun = -1;
    s8 other = gun;
    u8 bestOther = 0xFF;
    u8 v;

    bestGun = bestOther;
    for (; i < n; i++) {
        u8 *p = &items[i];
        if (*p != 0 && func_00583EA0(*p, 1) && D_003967D0[*p].unk6 != 0x135 F1_ONLY(&& D_003967D0[*p].unk6 != 0x20)) {
            w = func_00584800(*p);
            if (w != 0) {
                v = func_00836150(obj, *p);
                if (D_006E5940[w].flags & 0x10) {
                    if (v < bestGun) {
                        gun = i;
                        bestGun = v;
                    }
                } else if (v < bestOther) {
                    other = i;
                    bestOther = v;
                }
            }
        }
    }
    if (gun < 0 && other >= 0) {
        gun = other;
    }
    return gun;
}
#endif

/* A weapon. */
#ifndef VERSION_F2
s8 func_00836840(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 r = -1;
    u8 best = 0xFF;
    u8 v;

    for (i = 0; i < n; i++) {
        u8 *p = &items[i];
        if (*p != 0 && func_00583EA0(*p, 1) && D_003967D0[*p].unk6 != 0x135 && D_003967D0[*p].unk6 != 0x20) {
            v = func_00836150(obj, *p);
            if (v < best) {
                r = i;
                best = v;
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00836840(DrawObjFull *obj, u8 *items, s32 n) {
    s32 temp_v1;
    s32 var_s0;
    s64 var_s1;
    s64 var_s2;
    u8 *temp_s6;
    u8 temp_a0;

    u8 temp_a1;

    var_s2 = 0;
    var_s1 = -1;
    var_s0 = 0xFF;
loop_7:
    temp_s6 = &items[var_s2];
    if (var_s2 < n) {
        temp_a0 = *temp_s6;
        if ((temp_a0 != 0) && (func_00583EA0(temp_a0, 1) != 0)) {
            temp_a1 = *temp_s6;
            if (D_003967D0[temp_a1].unk6 != 0x135) {
                temp_v1 = func_00836150(obj, temp_a1) & 0xFF;
                if (temp_v1 < (var_s0 & 0xFF)) {
                    var_s0 = temp_v1;
                    var_s1 = (s8)(var_s2);
                }
            }
        }
        var_s2 += 1;
        goto loop_7;
    }
    return (s8)var_s1;
}
#endif

/* Medicine. */
s8 func_00836940(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 r = -1;
    u8 best = 0xFF;
    u8 v;

    for (i = 0; i < n; i++) {
        u8 *p = &items[i];
        if (*p != 0 && func_00583EA0(*p, 4)) {
            v = func_00836150(obj, *p);
            if (v < best) {
                r = i;
                best = v;
            }
        }
    }
    return r;
}

/* Ammunition (not used up). */
s8 func_00836A10(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 r = -1;
    u8 best = 0xFF;
    u8 v;

    for (i = 0; i < n; i++) {
        u8 *p = &items[i];
        if (*p != 0 && D_003967D0[*p].unk24 != 0 && func_00583EA0(*p, 0xC02)) {
            v = func_00836150(obj, *p);
            if (v < best) {
                r = i;
                best = v;
            }
        }
    }
    return r;
}

/* (kinds 0x218) */
s8 func_00836B00(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 r = -1;
    u8 best = 0xFF;
    u8 v;

    for (i = 0; i < n; i++) {
        u8 *p = &items[i];
        if (*p != 0 && func_00583EA0(*p, 0x218)) {
            v = func_00836150(obj, *p);
            if (v < best) {
                r = i;
                best = v;
            }
        }
    }
    return r;
}

/* A weapon's worth in a fight by how full it is (tables by class: item flags 0xF000), 0xFFFF ends. */
typedef struct {
    u16 id;
    u8 min;             /* 0x2: from ... */
    u8 max;             /* 0x3: ... to so many shots left */
    s8 unk4;
    s8 worth;           /* 0x5 */
} WeaponWorth;

extern WeaponWorth D_00839D50[];
extern WeaponWorth D_00839DF0[];
extern WeaponWorth D_00839ED0[];
extern WeaponWorth D_00839FD0[];

/* How brave having item in its hand makes a partner (5: bare hands). */
s8 func_00835EF0(u8 item) {
    s8 r = 0;
    ItemSlot *e;
    s32 i;
    WeaponWorth *t;

    if (item == 0) {
        return 5;
    }
    e = &D_003967D0[item];
    if (e == NULL || e->active == 0) {
        return 0;
    }
    switch (func_00583EA0(item, 0xF000)) {
    case 0x1000:
        t = D_00839D50;
        break;
    case 0x2000:
        t = D_00839DF0;
        break;
    case 0x4000:
        t = D_00839ED0;
        break;
    case 0x8000:
        t = D_00839FD0;
        break;
    default:
        return 0;
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->unk6 == t[i].id && e->unk24 >= (s16)t[i].min && e->unk24 <= (s16)t[i].max) {
            r = t[i].worth;
            break;
        }
    }
    return r;
}

/* The place of the weapon item among our player's (func_00836150), 0xFF if it isn't a weapon. */
u8 func_00836050(u8 item) {
    u8 r = 0xFF;

    if (item == 0) {
        return 0xFF;
    }
    if (func_00583EA0(item, 1)) {
        r = func_00836150(NULL, item);
    }
    return r;
}

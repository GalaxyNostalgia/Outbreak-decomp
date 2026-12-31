#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void func_00584740(ItemSlot *e, s16 id);
#endif

/* The room's items: placements (item%03d%02d.tbl, by difficulty and a random pick), the item
   types and spots (item%03d.dat) and what the NPCs carry. */

extern s32 D_0023BE5C;          /* items placed */
extern s16 D_0023BF6C;          /* item types */
extern u8 D_007177A0[0x300];
extern u8 D_007175A0[0x200];
extern u8 D_00716770[0x204];
extern s8 D_00716510[600];
extern u8 D_0048BDE2[0x20];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk716100;

extern Unk716100 D_00716100[0x81];
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);

void func_00561640(void) {
    s32 i;

    memset(D_003967D0, 0, sizeof(D_003967D0));
    D_0023BE5C = 0;
    D_0023BF6C = 0;
    memset(D_007177A0, 0, sizeof(D_007177A0));
    memset(D_007175A0, 0, sizeof(D_007175A0));
    memset(D_00716980, 0, 0xC18);
    memset(D_00716770, 0, sizeof(D_00716770));
    memset(D_00716510, 0xFF, sizeof(D_00716510));
    for (i = 0; i < 0x81; i++) {
        D_00716100[i].unk0 = 0x32;
        D_00716100[i].unk4 = 0;
        D_00716100[i].unk2 = 0;
        D_00716100[i].unk6 = 0;
    }
    memset(D_0048BDE2, 0, sizeof(D_0048BDE2));
}

s8 func_00583D60(s16 id);

/* A free item slot (not 0), set up for item id at place. */
ItemSlot *func_00561720(s8 a, s16 place, s16 id) {
    s32 i;
    ItemSlot *found = NULL;
    ItemSlot *e;

    if (D_0023BE5C >= 0xFF) {
        return NULL;
    }
    for (i = 1; i < 0x100; i++) {
        e = &D_003967D0[i];
        if (e->active == 0) {
            memset(e, 0, sizeof(ItemSlot));
            e->active = 1;
            e->unk1 = a;
            e->place = place;
            e->index = i;
            e->unk6 = id;
            e->unk3 = 1;
            found = e;
            e->type = func_00583D60(e->unk6);
            D_0023BE5C++;
            break;
        }
    }
    return found;
}

extern char D_00709810[];   /* "%s/item%03d%02d.tbl" */
extern char D_00709830[];   /* "data/rom/scene/item_set" */
extern char D_00709850[];   /* "item%03d%02d.tbl" */
u16 func_001ADEF0(s32 n);
s32 func_0018D530(const char *name);
s32 func_0018D2A0(const char *name, void *buf, s32 size);
s32 func_001A96E0(const char *name, void *buf);
s32 sprintf(char *dst, const char *fmt, ...);

/* Placements, online: per spot three picks {id, count, weight %}. */
s32 func_00561970(u16 room);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00561970(u16 room) {
    char name[0x40];
    s32 table = D_0048BF60.unkBA * 4 + (func_001ADEF0(2) & 3);
    s32 *buf = (s32 *)D_00306590.unk4C;
    s32 r = func_001ADEF0(0) % 100;
    s32 n;
    s32 size;
    s32 i;
    s32 k;
    s32 left;
    u8 *spot;
    u8 *pick;
    ItemSlot *e;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709810, D_00709830, room);
        size = func_0018D530(name);
        if (size == 0) {
            return 0;
        }
        if (func_0018D2A0(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, table);
        if (func_001A96E0(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        left = r;
        pick = spot;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = func_00561720(0, i + 1, 0);
                    if (e != NULL) {
                        e->unk6 = *(u16 *)pick;
                        e->unk24 = (s8)pick[2];
                        e->flags = 0x800;
                        if (e->unk6 == 0x3717) {
                            e->unk24 = D_00306590.unkC == 0 ? 1200 : 600;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);

s32 func_00561970(u16 room) {
    u8 frame[0xA0];
    ItemSlot *temp_v0;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_a0;
    s32 var_s4;
    s32 var_v1;
    u8 *var_s1;
    u8 *var_s2;

    temp_s2 = (D_0048BF60.unkBA * 4) + (func_001ADEF0(2) & 0xFFFF & 3);
    temp_s1 = D_00306590.unk4C;
    temp_s0 = (s32) (func_001ADEF0(0) & 0xFFFF) % 100;
    if (D_00306590.unk17 == 0) {
        sprintf((char *)(frame + 0x60), D_00709810, D_00709830, room & 0xFFFF, temp_s2);
        if (func_001CFBB0((const char *)(frame + 0x60), (u8 *) temp_s1, 1, 0) == 0) {
            return 0;
        }
        goto block_5;
    }
    sprintf((char *)(frame + 0x60), D_00709850, room & 0xFFFF, temp_s2);
    if (func_001A96E0((const char *)(frame + 0x60), (u8 *) temp_s1) == 0) {
        return 0;
    }
block_5:
    temp_s3 = FIELD(temp_s1, s32, 4);
    if ((FIELD(temp_s1, s32, 0) != 4) || (temp_s3 == 0)) {
        return 0;
    }
    var_s1 = (u8 *)(temp_s1 + 8);
    var_s4 = 0;
loop_18:
    var_s2 = var_s1;
    if (var_s4 < temp_s3) {
        var_a0 = temp_s0;
        var_v1 = 0;
loop_16:
        if (var_v1 < 3) {
            var_a0 -= FIELD(var_s2, u8, 3);
            if (var_a0 < 0) {
                if (FIELD(var_s2, u16, 0) != 0xFFFF) {
                    temp_v0 = func_00561720(0, (var_s4 + 1) & 0xFFFF, 0);
                    if (temp_v0 != NULL) {
                        temp_v0->unk6 = FIELD(var_s2, u16, 0);
                        temp_v0->unk24 = (s16) FIELD(var_s2, u8, 2);
                        temp_v0->flags = 0x800;
                        if (temp_v0->unk6 == 0xA0) {
                            FIELD(temp_v0, s16, 0x26) = (s16) ((D_00306590.unkC == 0) ? 0x258 : 0x12C);
                        }
                    }
                }
            } else {
                var_v1 += 1;
                var_s2 = (u8 *)((u8 *)var_s2 + 4);
                goto loop_16;
            }
        }
        var_s4 += 1;
        var_s1 = (u8 *)((u8 *)var_s1 + 0xC);
        goto loop_18;
    }
    return 1;
}
#endif
#endif

/* Placements, offline: one {id, count} per spot (table 0x10 + difficulty). */
s32 func_00561B60(u16 room);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00561B60(u16 room) {
    char name[0x20];
    s32 *buf = (s32 *)D_00306590.unk4C;
    s32 n;
    s32 size;
    s32 i;
    u8 *spot;
    ItemSlot *e;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709810, D_00709830, room);
        size = func_0018D530(name);
        if (size == 0) {
            return 0;
        }
        if (func_0018D2A0(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, D_0048BF60.unkBA + 0x10);
        if (func_001A96E0(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 4) {
        if (*(u16 *)spot != 0xFFFF) {
            e = func_00561720(0, i + 1, 0);
            if (e == NULL) {
                break;
            }
            e->unk6 = *(u16 *)spot;
            e->unk24 = (s8)spot[2];
            e->flags = 0x800;
            if (e->unk6 == 0x3717) {
                e->unk24 = D_00306590.unkC == 0 ? 1200 : 600;
            }
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00561B60(u16 room) {
    u8 frame[0x80];
    ItemSlot *temp_v0;
    s32 temp_a4;
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s2;
    u8 *var_s0;

    temp_s0 = D_00306590.unk4C;
    temp_a4 = D_0048BF60.unkBA + 0x10;
    if (D_00306590.unk17 == 0) {
        sprintf((char *)(frame + 0x40), D_00709810, D_00709830, room & 0xFFFF, temp_a4);
        if (func_001CFBB0((const char *)(frame + 0x40), (u8 *) temp_s0, 1, 0) == 0) {
            return 0;
        }
        goto block_5;
    }
    sprintf((char *)(frame + 0x40), D_00709850, room & 0xFFFF, temp_a4, temp_a4);
    if (func_001A96E0((const char *)(frame + 0x40), (u8 *) temp_s0) == 0) {
        return 0;
    }
block_5:
    temp_s1 = FIELD(temp_s0, s32, 4);
    if ((FIELD(temp_s0, s32, 0) != 4) || (temp_s1 == 0)) {
        return 0;
    }
    var_s0 = (u8 *)(temp_s0 + 8);
    var_s2 = 0;
loop_14:
    if (var_s2 < temp_s1) {
        if (FIELD(var_s0, u16, 0) != 0xFFFF) {
            temp_v0 = func_00561720(0, (var_s2 + 1) & 0xFFFF, 0);
            if (temp_v0 != NULL) {
                temp_v0->unk6 = FIELD(var_s0, u16, 0);
                temp_v0->unk24 = (s16) FIELD(var_s0, u8, 2);
                temp_v0->flags = 0x800;
                if (temp_v0->unk6 == 0xA0) {
                    FIELD(temp_v0, s16, 0x26) = (s16) ((D_00306590.unkC == 0) ? 0x258 : 0x12C);
                }
                goto block_13;
            }
        } else {
block_13:
            var_s2 += 1;
            var_s0 = (u8 *)((u8 *)var_s0 + 4);
            goto loop_14;
        }
    }
    return 1;
}
#endif
#endif

s32 func_00561DF0(s32 *p);
s32 func_00561F90(s32 *p);
s32 func_005620C0(s32 *p);
extern char D_00709870[];   /* "%s/item%03d.dat" */
extern char D_00709880[];   /* "item%03d.dat" */

/* The room's item file: {types, spots, D_00716100}, each {offset, count}. */
void func_00561CE0(u16 room);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00561CE0(u16 room) {
    char name[0x40];
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 *f;
    s32 size;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00709870, D_00709830, room);
        size = func_0018D530(name);
        if (size == 0) {
            return;
        }
        if (func_0018D2A0(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00709880, room);
        if (func_001A96E0(name, buf) == 0) {
            return;
        }
    }
    f = (s32 *)D_00306590.unk60;
    if (f[0] != 0 && f[1] != 0) {
        func_00561DF0((s32 *)((u8 *)f + f[0]));
    }
    if (f[2] != 0 && f[3] != 0) {
        func_00561F90((s32 *)(D_00306590.unk60 + f[2]));
    }
    if (f[4] != 0 && f[5] != 0) {
        func_005620C0((s32 *)(D_00306590.unk60 + f[4]));
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00561CE0(u16 room) {
    u8 frame[0x60];
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0;
    u8 *temp_s0_2;

    temp_s0 = D_00306590.unk4C;
    if (D_00306590.unk17 == 0) {
        sprintf((char *)(frame + 0x20), D_00709870, D_00709830, room & 0xFFFF);
        if (func_001CFBB0((const char *)(frame + 0x20), (u8 *) temp_s0, 1, 0) == 0) {
            return;
        }
        goto block_4;
    }
    sprintf((char *)(frame + 0x20), D_00709880, room & 0xFFFF);
    if (func_001A96E0((const char *)(frame + 0x20), (u8 *) temp_s0) != 0) {
block_4:
        temp_s0_2 = D_00306590.unk60;
        temp_a0 = FIELD(temp_s0_2, s32, 0);
        if ((temp_a0 != 0) && (FIELD(temp_s0_2, s32, 4) != 0)) {
            func_00561DF0((s32 *) &temp_s0_2[temp_a0]);
        }
        temp_a0_2 = FIELD(temp_s0_2, s32, 8);
        if ((temp_a0_2 != 0) && (FIELD(temp_s0_2, s32, 0xC) != 0)) {
            func_00561F90((s32 *) &D_00306590.unk60[temp_a0_2]);
        }
        temp_a0_3 = FIELD(temp_s0_2, s32, 0x10);
        if ((temp_a0_3 != 0) && (FIELD(temp_s0_2, s32, 0x14) != 0)) {
            func_005620C0((s32 *) &D_00306590.unk60[temp_a0_3]);
        }
    }
}
#endif
#endif

/* Item types: {3, n, m, k, offsets of n * 0x18 (D_00716980), n * 4, k * 4, m * 2}. */
#ifdef NON_MATCHING   /* first draft */
s32 func_00561DF0(s32 *p) {
    s32 n = p[1];
    s32 m = p[2];
    s32 k = p[3];
    s32 *offs = p + 4;
    s16 id;
    s8 i;

    if (p[0] != 3 || n == 0) {
        return 0;
    }
    D_0023BF6C = n;
    if (offs[0] != 0 && n > 0) {
        memcpy(D_00716980, (u8 *)p + offs[0], n * 0x18);
    }
    if (offs[1] != 0 && n > 0) {
        memcpy(D_00716770, (u8 *)p + offs[1], n * 4);
    }
    if (offs[2] != 0 && k > 0) {
        memcpy(D_007175A0, (u8 *)p + offs[2], k * 4);
    }
    if (offs[3] != 0 && m > 0) {
        memcpy(D_007177A0, (u8 *)p + offs[3], m * 2);
    }
    for (i = 0; i < n; i++) {
        id = D_00716980[i].id;
        if (D_00716980[i].id >= 10000) {
            id = D_00716980[i].id % 100 + 500;
        }
        if (id >= 0 && id < 600) {
            D_00716510[id] = i;
        }
    }
    return 1;
}
#endif

/* Item spots: {3, n, n * 0x24 byte spots}, matched to the placed items by place. */
typedef struct {
    u16 unk0;
    u16 place;          /* 0x02 */
    f32 pos[3];         /* 0x04 */
    u16 unk10;
    u16 unk12;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    f32 unk18[3];       /* 0x18 */
} ItemSpot;

#ifdef NON_MATCHING   /* first draft */
s32 func_00561F90(s32 *p) {
    s32 n = p[1];
    ItemSpot *s = (ItemSpot *)(p + 2);
    ItemSlot *e;
    s32 i;
    s32 k;

    if (p[0] != 3 || n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++, s++) {
        for (k = 0, e = D_003967D0; k < 0x100; k++, e++) {
            if (e->active != 0 && e->place == s->place) {
                e->unk1 = s->unk0;
                e->pos[0] = s->pos[0];
                e->pos[1] = s->pos[1];
                e->pos[2] = s->pos[2];
                e->unk14 = s->unk10;
                e->unk16 = s->unk12;
                e->unk2C = s->unk14;
                e->unk2D = s->unk15;
                e->unk2E = s->unk16;
                e->unk30[0] = s->unk18[0];
                e->unk30[1] = s->unk18[1];
                e->unk30[2] = s->unk18[2];
                e->flags |= 1;
                e->type = func_00583D60(e->unk6);
                break;
            }
        }
    }
    return 1;
}
#endif

s32 func_005620C0(s32 *p) {
    s32 n = p[0];

    if (n <= 0) {
        return 0;
    }
    memcpy(D_00716100, p + 1, n * 8);
    return 1;
}

/* What the NPCs carry (D_006EF550 per NPC model: {item, count}). */
typedef struct {
    u16 item;
    u16 count;
} NpcItem;

extern NpcItem D_006EF550[];
extern u32 D_0023BE14;
extern DrawObjFull D_00476DD0[];
s32 func_005C1C50(DrawObjFull *obj);
void func_005C1A60(DrawObjFull *obj, s8 slot);

void func_00562100(void);
#ifdef NON_MATCHING   /* first draft */
void func_00562100(void) {
    DrawObjFull *obj;
    NpcItem *ni;
    ItemSlot *e;
    s32 i;
    u16 item;
    u16 count;

    for (i = 0, obj = D_00476DD0; i < (s32)D_0023BE14; i++, obj++) {
        if (obj->unkBB4 == 0 || obj->unkBB4 >= 0x99) {
            continue;
        }
        if (func_005C1C50(obj) == 0) {
            continue;
        }
        ni = &D_006EF550[(u16)(obj->unkBB4 - 1)];
        item = ni->item;
        count = ni->count;
        if (item == 0xFFFF || count == 0) {
            continue;
        }
        e = func_00561720(0, 0, item);
        if (e == NULL) {
            return;
        }
        e->flags = 1;
        e->unk3 = 0;
        e->unk24 = count;
        e->owner = i + 1;
        func_005C1A60(obj, e->index);
    }
}
#endif

void func_00560880(void);
extern ItemObj D_003C51B0[0x40];
extern ItemObj *D_00386950[0x40];   /* the free ones */
extern s16 D_0023BDB0;              /* how many */
extern ItemObj *D_0023BDB4;         /* the list's first */
extern ItemObj *D_0023BDB8;         /* its last */

/* A new (cleared) item thing, put last in the list (first when at != 0); NULL when none is free. */
ItemObj *func_00560900(s32 at) {
    ItemObj *o;

    if (D_0023BDB0 == 0) {
        return NULL;
    }
    D_0023BDB0--;
    o = D_00386950[D_0023BDB0];
    memset(o, 0, sizeof(ItemObj));
    o->slot = (u32)((u8 *)o - (u8 *)D_003C51B0) / sizeof(ItemObj);
    if (D_0023BDB8 == NULL) {
        D_0023BDB4 = o;
        D_0023BDB8 = o;
        o->next = NULL;
        o->prev = NULL;
    } else if (at == 0) {
        o->prev = D_0023BDB8;
        o->next = NULL;
        D_0023BDB8->next = o;
        D_0023BDB8 = o;
    } else {
        o->prev = NULL;
        o->next = D_0023BDB4;
        D_0023BDB4->prev = o;
        D_0023BDB4 = o;
    }
    return o;
}

/* Gives an item thing back (0 when the pool is full). */
s32 func_005609F0(ItemObj *o) {
    if (D_0023BDB0 == 0x40) {
        return 0;
    }
    D_00386950[D_0023BDB0] = o;
    D_0023BDB0++;
    if (D_0023BDB8 == o) {
        if (o->prev == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->prev->next = NULL;
            D_0023BDB8 = o->prev;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    if (D_0023BDB4 == o) {
        if (o->next == NULL) {
            D_0023BDB4 = NULL;
            D_0023BDB8 = NULL;
        } else {
            o->next->prev = NULL;
            D_0023BDB4 = o->next;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    o->next->prev = o->prev;
    o->prev->next = o->next;
    memset(o, 0, sizeof(ItemObj));
    return 1;
}

extern RoomObjModel D_0039A3D0;
extern void *D_006D5C30[];
extern u8 D_00341EB0[];
s16 func_00342450(s16 id);
void func_0018F7C0(f32 *m);
void func_005AEA90(ItemObj *o, s32 a);

/* A new thing for item id. */
#ifndef VERSION_F2
ItemObj *func_00560E80(s32 id, s32 a) {
    u8 kind = 0;
    ItemObj *o;
    u8 type;
    s32 i;
    s16 sid;

    if ((o = func_00560900(1)) == NULL) {
        return NULL;
    }
    sid = id;
    type = func_00583D60(sid);
    if (type != 0xFF) {
        kind = D_00716980[type].unk14;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = D_00341EB0;
    o->unk238 = 0xFF;
    o->update = D_006D5C30[kind];
    o->model = func_00342450(sid);
    if (o->model >= 0) {
        o->unk1 = 1;
        for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
            o->partOn[i] = 1;
            o->parts[i] = D_0039A3D0.world[o->model][i];
        }
    } else {
        o->unk1 = 0;
    }
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    func_0018F7C0(o->mat);
    func_005AEA90(o, a);
    return o;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00716994[];
s16 F2_func_00345610(u8 *arg0, s32 arg1);

ItemObj *func_00560E80(s32 id, s32 a) {
    ItemObj *temp_v0;
    s32 temp_a0;
    s64 temp_s0;
    s32 var_s4;

    var_s4 = 0;
    temp_v0 = func_00560900(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_s0 = (s16)(id);
    temp_a0 = func_00583D60((s16) temp_s0) & 0xFF;
    if (temp_a0 != 0xFF) {
        var_s4 = FIELD((D_00716994 + (temp_a0 * 0x18)), u8, 0);
    }
    temp_v0->active = 1;
    temp_v0->unk2 = 8;
    temp_v0->id = (u16) id;
    temp_v0->unk4 = 0;
    temp_v0->draw = D_00341EB0;
    temp_v0->unk238 = 0xFF;
    temp_v0->update = D_006D5C30[var_s4 & 0xFF];
    temp_v0->unk218 = 0.0f;
    if (((s16)(F2_func_00345610((u8 *) temp_v0, temp_s0))) >= 0) {
        temp_v0->unk1 = 1;
    } else {
        temp_v0->unk1 = 0;
    }
    temp_v0->pos[2] = 0.0f;
    temp_v0->pos[1] = 0.0f;
    temp_v0->pos[0] = 0.0f;
    temp_v0->rot[2] = 0;
    temp_v0->rot[1] = 0;
    temp_v0->rot[0] = 0;
    temp_v0->scale[2] = 1.0f;
    temp_v0->scale[1] = 1.0f;
    temp_v0->scale[0] = 1.0f;
    func_0018F7C0(temp_v0->mat);
    func_005AEA90(temp_v0, a);
    return temp_v0;
}
#endif

void *func_00561270(ItemSlot *e);

/* The room's item things again (from the slots), and the items lying in this scenario. */
void func_00561570(void) {
    s32 i;
    ItemSlot *e;
    u8 *o;

    func_00560880();
    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        e->obj = NULL;
        if (e->flags & 0x20000) {
            e->obj = func_00560E80(e->unk6, 0);
            if ((o = e->obj) != NULL) {
                *(s32 *)(o + 0x23C) = e->flags;
                ((u8 *)e->obj)[0x240] = (u8)e->index;
            }
        }
        e->unk20 = 0;
        if ((e->flags & 1) && (u16)e->owner == 0 && D_00306590.unk1C == (u8)e->unk1) {
            func_00561270(e);
        }
    }
}


typedef struct {
    f32 v[3];
} ItemVec3;

typedef struct {
    u16 v;
    u8 unk2[2];
} Unk6EF3A0;

extern Unk6EF3A0 D_006EF3A0[][7];
ItemInfo *func_00583E30(u8 i);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
u16 func_001ADEF0(s32 n);
void func_005614B0(ItemSlot *e);

/* Makes the thing of the item lying in slot e (again): placed, raised by its type or with its
   own pose (D_006EF3A0), and its collision. */
#ifndef VERSION_F2
void *func_00561270(ItemSlot *e) {
    s8 posed = 0;
    ItemObj *o;
    s8 col;
    s8 k;
    u16 v;

    if (e->obj != NULL) {
        func_005609F0(e->obj);
        e->obj = NULL;
    }
    o = func_00560E80(e->unk6, 0);
    if (o == NULL) {
        return NULL;
    }
    *(ItemVec3 *)o->pos = *(ItemVec3 *)e->pos;
    o->rot[2] = e->unk14;
    o->rot[1] = e->unk16;
    o->flags = e->flags;
    o->index = e->index;
    e->obj = o;
    if (e->unk6 == 0x3200) {
        func_005E5B80(o->pos, o->unk241, 0xFF);
    } else if ((u16)e->owner == 0) {
        o->flags |= 0x80000;
        col = func_00583E30(e->index)->unkC;
        k = func_00583E30(e->index)->unkD;
        if (e->unk3 == 0) {
            v = D_006EF3A0[(s8)e->unk2D][col].v;
            if (v != 0) {
                o->rot[2] = v;
                posed = 1;
                o->unk218 = ((f32 *)D_007175A0)[k];
            }
        }
        if (posed == 0) {
            o->pos[1] += ((f32 *)D_00716770)[e->type];
            o->unk218 = 0.0f;
        }
        if (e->unk3 == 0) {
            e->flags &= ~0x200000;
            o->flags &= ~0x200000;
        }
        if (!(e->flags & 0x200000)) {
            func_005614B0(e);
        }
        if (o->flags & 0x800) {
            o->unkE = (s16)(func_001ADEF0(1) & 0x1F) + 0x3C;
            o->unk12 = 0;
        }
        func_005E5B80(o->pos, o->unk241, 0xFF);
    }
    return o;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void *func_00561270(ItemSlot *e) {
    ItemObj *temp_v0;
    s64 var_s1;
    s32 temp_a1;
    s32 temp_s3;
    s32 temp_v0_2;
    s32 temp_v1;
    u8 *temp_a0;

    temp_a0 = e->obj;
    var_s1 = 0;
    if (temp_a0 != NULL) {
        func_005609F0((ItemObj *) temp_a0);
        e->obj = NULL;
    }
    temp_v0 = func_00560E80((s32) e->unk6, 0);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->pos[0] = e->pos[0];
    temp_v0->pos[1] = e->pos[1];
    temp_v0->pos[2] = e->pos[2];
    temp_v0->rot[2] = (s16) e->unk14;
    temp_v0->rot[1] = (s16) e->unk16;
    temp_v0->flags = e->flags;
    temp_v0->index = e->index;
    e->obj = temp_v0;
    temp_v1 = e->unk6;
    if (temp_v1 != 0x2CF7) {
        if ((temp_v1 == 0x2B01) || (temp_v1 == 0xA1)) {
            goto block_8;
        }
        if ((u16) e->owner == 0) {
            temp_v0->flags |= 0x80000;
            temp_s3 = func_00583E30(e->index)->unkC;
            temp_a1 = func_00583E30(e->index)->unkD;
            if (e->unk3 == 0) {
                temp_v0_2 = FIELD(((((s8)(temp_s3)) * 4) + ((u8 *)D_006EF3A0 + ((s8) e->unk2D * 0x10))), u16, 0);
                if (temp_v0_2 != 0) {
                    temp_v0->rot[2] = (s16) temp_v0_2;
                    var_s1 = 1;
                    temp_v0->unk218 = FIELD((D_007175A0 + (((s8)(temp_a1)) * 4)), f32, 0);
                }
            }
            if (((s8)(var_s1)) == 0) {
                temp_v0->pos[1] += FIELD((D_00716770 + (e->type * 4)), f32, 0);
                temp_v0->unk218 = 0.0f;
            }
            if (e->unk3 == 0) {
                e->flags &= 0xFFDFFFFF;
                temp_v0->flags &= 0xFFDFFFFF;
            }
            if (!(e->flags & 0x200000)) {
                func_005614B0(e);
            }
            if (temp_v0->flags & 0x800) {
                temp_v0->unkE = ((s16)((func_001ADEF0(1) & 0xFFFF & 0x1F))) + 0x3C;
                temp_v0->unk12 = 0;
            }
            func_005E5B80(temp_v0->pos, temp_v0->unk241, 0xFF);
        }
    } else {
block_8:
        func_005E5B80(temp_v0->pos, temp_v0->unk241, 0xFF);
    }
    return temp_v0;
}
#endif

/* Per item shape (D_006EF080, 0x28 bytes): its footprint's corners (x, z) and its top and
   bottom. */
typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} ItemShape;

extern ItemShape D_006EF080[];
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_00590CC0(s32 h);
s32 func_00595CD0(s32 index, s32 (*corners)[2], s32 top, s32 bottom);

/* Item e's footprint corners in the room (its shape turned by its heading, at its place). */
void func_00562410(ItemSlot *e, s8 shape, s32 (*out)[2]);
#ifdef NON_MATCHING   /* v[1]/v[2] addresses kept in s registers (the usual unsolved pattern) */
void func_00562410(ItemSlot *e, s8 shape, s32 (*out)[2]) {
    f32 m[16];
    f32 v[3];
    s32 i;

    for (i = 0; i < 4; i++) {
        func_00340310(0, e->unk16, 0, m);
        v[0] = D_006EF080[shape].corner[i][0];
        v[1] = 0.0f;
        v[2] = D_006EF080[shape].corner[i][1];
        func_00191410(v, m);
        out[i][0] = e->pos[0] + v[0];
        out[i][1] = e->pos[2] + v[2];
    }
}
#endif

/* (Re)makes item e's pick-up area. */
void func_005614B0(ItemSlot *e) {
    s32 c[4][2];
    s32 top;
    s32 bottom;
    s32 y;

    if (e == NULL) {
        return;
    }
    func_00562410(e, e->unk2C, c);
    y = e->pos[1];
    top = y + D_006EF080[(s8)e->unk2C].top;
    bottom = y + D_006EF080[(s8)e->unk2C].bottom;
    if (e->unk20 != 0) {
        func_00590CC0(e->unk20);
    }
    e->unk20 = func_00595CD0(e->index, c, top, bottom);
}

/* The slot of the item at place (> 0). */
static ItemSlot *func_00562520(s16 place) {
    ItemSlot *e;
    s32 i;

    if (place <= 0) {
        return NULL;
    }
    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->place == place) {
            return e;
        }
    }
    return NULL;
}

void func_00581320(u8 i);

/* The functions on the item at a place return the slot only when it's inactive (they fall off
   the end otherwise, as the original does; callers don't use it). */

/* The item at place is placed again (flag 1, not 0x200000): its thing made if it hasn't one. */
ItemSlot *func_00562580(s16 place);
#ifdef NON_MATCHING   /* a nop the original leaves in a branch's delay slot */
ItemSlot *func_00562580(s16 place) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (e->obj == NULL || e->unk20 == 0) {
                if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                    func_00561270(e);
                }
            }
        }
    }
}
#endif

/* The item at place is taken: no longer placed, its thing and its (unk20) gone. */
ItemSlot *func_00562630(s16 place) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags &= ~0x200001;
            if (e->obj != NULL || e->unk20 != 0) {
                func_00581320(e->index);
            }
        }
    }
}


void func_00581320(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->obj != NULL) {
            func_005609F0(e->obj);
            e->obj = NULL;
        }
        if (e->unk20 != 0) {
            func_00590CC0(e->unk20);
            e->unk20 = 0;
        }
    }
}

ItemSlot *func_00561720(s8 a, s16 place, s16 id);

/* A new item id (count of it) that character who holds. */
ItemSlot *func_005626B0(u16 who, s16 id, s16 count) {
    ItemSlot *e = func_00561720(0, 0, id);

    if (e == NULL) {
        return NULL;
    }
    e->flags = 1;
    e->unk3 = 0;
    e->unk24 = count;
    e->owner = who + 1;
    return e;
}

void func_005614B0(ItemSlot *e);

/* The item at place: shown (lying here: its thing made). */
ItemSlot *func_00562720(s16 place) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 0x200001;
            if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                func_00561270(e);
            }
        }
    }
}

ItemSlot *func_005627B0(s16 place) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                func_005614B0(e);
            }
        }
    }
}

/* Whether the item at place has been taken. */
s32 func_00562840(s16 place) {
    ItemSlot *e = func_00562520(place);

    if (e == NULL) {
        return 0;
    }
    if (e->active != 0 && e->unk3 == 0) {
        return 1;
    }
    if (e->active == 0 && (e->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

ItemSlot *func_00584500(s16 id, u16 *who);
DrawObjFull *func_00651300(s32 i);
void func_005C1430(DrawObjFull *o, u8 slot);
void func_005C15E0(DrawObjFull *o);
/* Frees slot i (flag 0x20000000: gone). */
void func_00561810(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        e->active = 0;
        e->flags &= ~1;
        e->flags |= 0x20000000;
        D_0023BE5C--;
    }
}
extern DrawObjFull D_00476DD0[];

/* Item id is taken from whoever holds it (players 0-3, then NPCs). */
void func_005628C0(s16 id) {
    u16 who;
    ItemSlot *e = func_00584500(id, &who);
    DrawObjFull *o;

    if (e != NULL) {
        if (e->obj != NULL) {
            func_00581320(e->index);
        }
        if (who < 4) {
            o = &D_00476DD0[who];
        } else {
            o = func_00651300(who - 4);
        }
        func_005C1430(o, e->index);
        func_005C15E0(o);
        func_00561810(e->index);
    }
}

/* Flag 0x800 (0x400) of the item at place, and of its thing. */
ItemSlot *func_00562970(s16 place, s32 on) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            if (on != 0) {
                e->flags |= 0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x800;
                }
            } else {
                e->flags &= ~0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x800;
                }
            }
        }
    }
    return e;
}

ItemSlot *func_00562A10(s16 place, s32 on) {
    ItemSlot *e = func_00562520(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            if (on != 0) {
                e->flags |= 0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x400;
                }
            } else {
                e->flags &= ~0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x400;
                }
            }
        }
    }
    return e;
}

void *func_00561050(u16 id, s32 a F2_ARG(s32 third));

/* The item at place is put (back) here: its thing made if it lies in this room. */
ItemSlot *func_00562AB0(s16 place, s32 a);
#ifdef NON_MATCHING   /* a delay slot left empty */
ItemSlot *func_00562AB0(s16 place, s32 a) {
    ItemSlot *e = func_00562520(place);
    u8 *o;

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->unk3 != 0) {
            e->flags |= 1;
            if (e->obj == NULL) {
                if (D_00306590.unk1C == (u8)e->unk1 && (u16)e->owner == 0) {
                    e->flags &= ~0x200000;
                    o = func_00561050(e->unk6, a F2_ARG(0));
                    if (o != NULL) {
                        o[0x240] = e->index;
                        e->obj = o;
                    }
                }
            }
        }
    }
}
#endif

/* Clears every room item's unk2A. */
void func_005811A0(void) {
    s32 i;
    ItemSlot *e;

    for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
        if (e->active != 0) {
            e->unk2A = 0;
        }
    }
}

/* The item type flags of mask that item thing o's type has. */
u32 func_00562B70(ItemObj *o, u32 mask) {
    u8 t;

    if (o == NULL) {
        return 0;
    }
    t = D_00716510[func_00583D60(o->id)];
    if (t == 0xFF) {
        return 0;
    }
    return mask & D_00716980[t].flags;
}

/* An item thing's glint: when its wait runs out it shines for 4 frames at its point (or off it
   by unk218 along rot), then waits again. */
f32 func_00340100(s16 a);
f32 func_003400C0(s16 a);
void func_005AD2D0(f32 *pos, s16 *wait);

#ifndef VERSION_F2
void func_005621E0(ItemObj *o) {
    s16 z;
    f32 p[3];

    switch (o->id) {
    case 0x12C:
    case 0x12E:
    case 0x12D:
    case 0x27A6:
        break;
    default:
        switch (o->glint) {
        case 0:
            if (--o->unkE < 0) {
                o->flags |= 0x1000;
                o->glint = 1;
                o->unkE = 0;
                if (o->unk218 != 0.0f && (z = o->rot[2]) != 0) {
                    p[0] = o->pos[0] + o->unk218 * (func_00340100(o->rot[1]) * func_00340100(z));
                    p[1] = o->pos[1] + -o->unk218 * func_003400C0(o->rot[2]);
                    p[2] = o->pos[2] + o->unk218 * (func_003400C0(o->rot[1]) * func_00340100(o->rot[2]));
                    func_005AD2D0(p, &o->unk12);
                } else {
                    func_005AD2D0(o->pos, &o->unk12);
                }
            }
            break;
        case 1:
            o->unkE++;
            if (o->unkE >= 4) {
                o->flags &= ~0x1000;
                o->unkE = o->unk12 & 0xFFF;
                o->glint = 0;
            }
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005621E0(ItemObj *o) {
    Vec3 v;

    if ((o->id != 0x76) && (o->id != 0x2CF5) && (o->id != 0x2B2C) && (o->id != 0x2B2B) && (o->id != 0x2B2A) && (o->id != 0x299C) && (o->id != 0x299B) && (o->id != 0x299A) && (o->id != 0x12D) && (o->id != 0x12E) && (o->id != 0x12C)) {
        switch (o->glint) {
        case 0:
            o->unkE--;
            if (((s16)(o->unkE)) < 0) {
                o->flags |= 0x1000;
                o->glint = 1;
                o->unkE = 0;
                if (o->unk218 != 0.0f) {
                    if (o->rot[2] != 0) {
                        v.x = o->pos[0] + (o->unk218 * (func_00340100(o->rot[1]) * func_00340100(o->rot[2])));
                        v.y = o->pos[1] + (-o->unk218 * func_003400C0(o->rot[2]));
                        v.z = o->pos[2] + (o->unk218 * (func_003400C0(o->rot[1]) * func_00340100(o->rot[2])));
                        func_005AD2D0(&v.x, &o->unk12);
                        return;
                    }
                    func_005AD2D0(o->pos, &o->unk12);
                    return;
                }
                func_005AD2D0(o->pos, &o->unk12);
                return;
            }
            break;
        case 1:
            o->unkE += 1;
            if (o->unkE >= 4) {
                o->flags &= ~0x1000;
                o->unkE = o->unk12 & 0xFFF;
                o->glint = 0;
            }
            break;
        }
    }
}
#endif

/* Each frame, an item thing: one carried (flag 0x20000) shows only while its holder is
   drawn in our game (and isn't us aiming); otherwise its matrix from rot and scale. */
extern DrawObjFull D_00476DD0[];
extern u8 D_0048AEA0[];
void func_00581560(u8 slot);
void func_005621E0(ItemObj *o);
void func_00562390(ItemObj *o);
f32 func_00191950(u32 a);
void func_0018FE70(f32 rx, f32 ry, f32 rz, f32 *m);
void func_0018F9F0(f32 *m, f32 *s);

void func_00562F10(ItemObj *o);
#ifdef NON_MATCHING   /* the original repeats a branch's delay-slot instruction after each early-return b (dead code ours lacks) */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_00562F10(ItemObj *o) {
    s16 c;
    DrawObjFull *h;

    if (o == NULL) {
        return;
    }
    if (o->active == 0) {
        return;
    }
    o->unk1 = 1;
    if (o->flags & 0x80000000) {
        o->unk1 = 0;
    }
    if (o->flags & 0x20000) {
        c = (u16)D_003967D0[o->index].owner - 1;
        if (c < 0) {
            o->unk1 = 0;
            return;
        }
        if (c < 4) {
            h = &D_00476DD0[c];
        } else {
            h = func_00651300(c - 4);
        }
        if (h == NULL || h->active == 0 || (h->unkBA0 & GAME(0x5E0, 0x1F0))) {
            func_00581560(o->index);
            return;
        }
        if (D_00306590.unk1C != h->unk1E2) {
            o->unk1 = 0;
            return;
        }
        if (h->visible == 0) {
            o->unk1 = 0;
            return;
        }
        if (c < 4 && ((D_0048AEA0[0] != 0 && D_0048BF60.unk1D == c) ||
                      (D_0048AEA0[1] != 0 && D_0048BF60.unk1D != c))) {
            o->unk1 = 0;
            return;
        }
        o->unk241[0] = h->unk175;
        return;
    }
    if ((o->flags & 0x800) && !(o->flags & 0x400)) {
        func_005621E0(o);
    }
    if (o->flags & 0x100000) {
        func_00562390(o);
    }
    if (o->flags & 0x80000) {
        func_0018FE70(func_00191950((u16)o->rot[0]), func_00191950((u16)o->rot[1]),
                      func_00191950((u16)o->rot[2]), o->mat);
        func_0018F9F0(o->mat, o->scale);
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003967F8[][0x3C];

void func_00562F10(ItemObj *o) {
    DrawObjFull *var_a1;
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_a0;
    s64 temp_a1;

    if (o != NULL) {
        if (o->active == 0) {
            return;
        }
        o->unk1 = 1;
        if (o->flags & 0x80000000) {
            o->unk1 = 0;
        }
        temp_a0 = o->flags;
        if (temp_a0 & 0x20000) {
            temp_a1 = (s16)((FIELD(D_003967F8[o->index], u16, 0) - 1));
            if (temp_a1 < 4) {
                var_a1 = &D_00476DD0[temp_a1];
            } else {
                var_a1 = (DrawObjFull *)func_00651300(temp_a1 - 4);
            }
            if ((var_a1 == NULL) || (var_a1->active == 0) || (var_a1->unkBA0 & 0x1F0)) {
                func_00581560(o->index);
                return;
            }
            if (D_00306590.unk1C != var_a1->unk1E2) {
                o->unk1 = 0;
                return;
            }
            if (var_a1->visible == 0) {
                o->unk1 = 0;
                return;
            }
            o->unk241[0] = var_a1->unk175;
            return;
        }
        if ((temp_a0 & 0x800) && !(temp_a0 & 0x400)) {
            func_005621E0(o);
        }
        if (o->flags & 0x100000) {
            func_00562390(o);
        }
        if (o->flags & 0x80000) {
            temp_f21 = func_00191950((u32) (u16) o->rot[0]);
            temp_f20 = func_00191950((u32) (u16) o->rot[1]);
            func_0018FE70(temp_f21, temp_f20, func_00191950((u32) (u16) o->rot[2]), o->mat);
            func_0018F9F0(o->mat, o->scale);
        }
    }
}
#endif
#endif

/* An item spot zone's who-may-take test (0x44: 0 anyone, 1 the player numbered 0x46, 2 the
   character 0x46; 0x48 says whether that must or mustn't be so). */
typedef struct {
    u8 unk0[0x20];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    u8 unk28[0x34 - 0x28];
    DrawObjFull *who;   /* 0x34: who stepped in */
    u8 unk38[0x40 - 0x38];
    s32 item;           /* 0x40: the item slot it holds */
    u16 test;           /* 0x44 */
    u16 val;            /* 0x46 */
    u16 want;           /* 0x48 */
    u16 msg;            /* 0x4A: said when who may not take it (0xFFFF: nothing) */
} ZoneWho;

s32 func_00562BF0(ZoneWho *z, DrawObjFull *o) {
    s32 r = 0;
    s32 m;
    u16 t;

    if (z == NULL || o == NULL) {
        return 0;
    }
    t = z->test;
    if (t == 0) {
        return 1;
    }
    m = (s32)o;
    if (t == 1) {
        if (o->kind == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    } else if (t == 2) {
        if (o->unkB98 == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    }
    if (m == z->want) {
        r = 1;
    }
    return r;
}

extern u16 D_003065AA[];        /* the scenario */
s32 func_00583EA0(u8 item, s32 flag);
ret_u8 func_005C14C0(DrawObjFull *o, u16 id);

/* Whether character who (players 0-3, NPCs 4 on) may take item slot item: not a one-of-a-kind
   (0x8000000) it has, nor (scenario 0x23) one of the 0x34BC-0x34BE set it can't hold together. */
#ifndef VERSION_F2
s32 func_00562C80(u16 who, u8 item) {
    ItemSlot *it = &D_003967D0[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &D_00476DD0[who];
    } else {
        o = func_00651300(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (func_00583EA0(item, 0x8000000) && (u8)func_005C14C0(o, it->unk6)) {
        return 0;
    }
    if (D_003065AA[0] == 0x23) {
        switch (it->unk6) {
        case 0x34BE:
            if ((u8)func_005C14C0(o, 0x34BC) || (u8)func_005C14C0(o, 0x34BD)) {
                return 0;
            }
            break;
        case 0x34BC:
            if ((u8)func_005C14C0(o, 0x34BE)) {
                return 0;
            }
            break;
        case 0x34BD:
            if ((u8)func_005C14C0(o, 0x34BE)) {
                return 0;
            }
            break;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00562C80(u16 who, u8 item) {
    DrawObjFull *var_v0;
    ItemSlot *temp_s1;
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;

    temp_s1 = &D_003967D0[item & 0xFF];
    if (temp_s1->active == 0) {
        return 0;
    }
    temp_a0 = who & 0xFFFF;
    if (temp_a0 < 4) {
        var_v0 = &D_00476DD0[temp_a0];
    } else {
        var_v0 = (DrawObjFull *)func_00651300(temp_a0 - 4);
    }
    if (var_v0 == NULL) {
        return 0;
    }
    if ((func_00583EA0(item, 0x08000000) != 0) && (func_005C14C0(var_v0, temp_s1->unk6) & 0xFF)) {
        return 0;
    }
    if (D_00306590.unk1A == 6) {
        temp_v1 = temp_s1->unk6;
        if (temp_v1 != 0x296D) {
            if (temp_v1 != 0x296C) {
                if (temp_v1 != 0x296B) {
                    if (temp_v1 != 0x2972) {
                        if (temp_v1 != 0x2971) {
                            goto block_38;
                        }
                        if (func_005C14C0(var_v0, 0x2972U) & 0xFF) {
                            return 0;
                        }
                        goto block_38;
                    }
                    if (func_005C14C0(var_v0, 0x2971U) & 0xFF) {
                        return 0;
                    }
                    goto block_38;
                }
                if ((func_005C14C0(var_v0, 0x296CU) & 0xFF) || (func_005C14C0(var_v0, 0x296DU) & 0xFF)) {
                    return 0;
                }
                goto block_38;
            }
            if ((func_005C14C0(var_v0, 0x296BU) & 0xFF) || (func_005C14C0(var_v0, 0x296DU) & 0xFF)) {
                return 0;
            }
            goto block_38;
        }
        if ((func_005C14C0(var_v0, 0x296BU) & 0xFF) || (func_005C14C0(var_v0, 0x296CU) & 0xFF)) {
            return 0;
        }
        goto block_38;
    }
    if (D_00306590.unk1A == 0xF) {
        temp_v1_2 = temp_s1->unk6;
        if (temp_v1_2 != 0x2D1E) {
            if (temp_v1_2 != 0x2CEE) {
                goto block_38;
            }
            if (func_005C14C0(var_v0, 0x2D1EU) & 0xFF) {
                return 0;
            }
            goto block_38;
        }
        if (func_005C14C0(var_v0, 0x2CEEU) & 0xFF) {
            return 0;
        }
        goto block_38;
    }
block_38:
    return 1;
}
#endif

extern f32 D_006E76E0[4];       /* the pick-up heights: how high the item sits above the feet */
void func_00540120(u16 msg, s32 a, s32 b);

/* Who stepped into an item spot zone picks its item up, when it may (the pick-up's height by how
   high the zone sits; 3 when it can't take this item); else the zone's message. */
void func_00562E10(ZoneWho *z);
#ifdef NON_MATCHING   /* z is tested before it's copied to s1; 0xFFFF built with dli */
void func_00562E10(ZoneWho *z) {
    DrawObjFull *o;
    s32 k;
    f32 h;

    if (z == NULL) {
        return;
    }
    o = z->who;
    if (func_00562BF0(z, o) == 0) {
        if (z->msg != 0xFFFF) {
            func_00540120(z->msg, 0x3C, 3);
        }
        return;
    }
    o->unkC78 = 1;
    o->unkC7A = z->item;
    h = 0.5f * (z->bottom + z->top) - o->unk38[1];
    for (k = 0; k < 4; k++) {
        if (h < D_006E76E0[k]) {
            break;
        }
    }
    o->unkC79 = k;
    if (func_00562C80(o->kind, z->item) == 0) {
        o->unkC78 = 3;
    }
}
#endif

s8 func_005827B0(ItemSlot *a, ItemSlot *b);
s8 func_00582870(ItemSlot *a, ItemSlot *b);
s8 func_00582B30(ItemSlot *a, ItemSlot *b);
s8 func_00582BA0(ItemSlot *a, ItemSlot *b);
void func_005846A0(u8 slot, s32 id);
void func_005815C0(u8 slot);

/* Combine kind: a becomes item arg, b is used up (3). */
s8 func_00582920(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        func_005846A0(a->index, arg);
        func_005815C0(b->index);
        r = 3;
    }
    return r;
}

/* Combine kind: a becomes item arg, b stays (1). */
#ifndef VERSION_F2
s8 func_00582970(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        func_005846A0(a->index, arg);
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00582970(ItemSlot *a, ItemSlot *b, s32 arg) {
    s64 temp_s0;

    s8 var_v0;

    var_v0 = 0;
    temp_s0 = (s16)(arg);
    if (temp_s0 >= 0) {
        func_005846A0(a->index, (s16)arg);
        var_v0 = 1;
        if (temp_s0 == 0x72) {
            a->unk24 = 5;
            var_v0 = 1;
        }
    }
    return var_v0;
}
#endif
s8 func_005829B0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582C60(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582CB0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582E30(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00582EB0(ItemSlot *a, ItemSlot *b, s32 arg);
typedef struct {
    s16 with;           /* the other item's id */
    s16 arg;
    s16 kind;           /* how they combine (func_005823A0) */
} ItemCombo;
s16 func_00583AD0(ItemSlot *a, ItemSlot *b, s16 *arg);
ItemInfo *func_00583DD0(ItemSlot *a);

/* How items a and b combine (and its arg): character 4 carrying both has her own ways for some
   (func_00583AD0); else a's entries in D_007177A0. 0: they don't. */
s16 func_005838F0(ItemSlot *a, ItemSlot *b, s16 *arg);
#ifdef NON_MATCHING   /* first draft: the id switch's layout */
s16 func_005838F0(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s16 *info;
    s16 first;
    s16 n;
    s32 i;
    ItemCombo *c;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && D_00476DD0[a->owner - 1].unkB98 == 4 &&
        D_00476DD0[b->owner - 1].unkB98 == 4) {
        switch (a->unk6) {
        case 0x1C:
        case 0x66:
        case 0x67:
        case 0x6A:
        case 0x6F:
        case 0x76:
        case 0x1C2:
        case 0x1C7:
            kind = func_00583AD0(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    first = func_00583DD0(a)->combo;
    n = func_00583DD0(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    for (i = 0, c = (ItemCombo *)((s16 *)D_007177A0 + first); i < n; i++, c++) {
        if (b->unk6 == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}

#endif

/* How items in slots a and b combine (func_005838F0); 0 when either slot is empty. */
s16 func_00583880(u8 a, u8 b) {
    s16 arg;
    ItemSlot *x = &D_003967D0[a];
    ItemSlot *y = &D_003967D0[b];

    if (x->active == 0 || y->active == 0) {
        return 0;
    }
    return func_005838F0(x, y, &arg);
}
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o);

/* Combines item slots ia and ib (both carried): func_005838F0 says how, each way its function;
   0 nothing, 2 ia used up, 3 ib used up (as the combining functions say it). */
s8 func_005823A0(u8 ia, u8 ib);
#ifdef NON_MATCHING   /* first draft: the switch's layout and registers */
#ifndef VERSION_F2
s8 func_005823A0(u8 ia, u8 ib) {
    ItemSlot *a = &D_003967D0[ia];
    s8 r = 0;
    s16 x = 0;
    ItemSlot *b = &D_003967D0[ib];
    s16 kind;
    s16 arg;

    if (*(s8 *)a == 0 || *(s8 *)b == 0) {
        return 0;
    }
    if (a->owner == 0) {
        return r;
    }
    if (b->owner == 0) {
        return r;
    }
    kind = func_005838F0(a, b, &arg);
    switch ((u8)kind) {
    case 1:
        r = func_005827B0(a, b);
        break;
    case 2:
        r = func_005827B0(b, a);
        if (r == 3) {
            r = 2;
        }
        break;
    case 3:
        r = func_00582870(a, b);
        break;
    case 4:
        r = func_00582920(a, b, arg);
        break;
    case 5:
        r = func_00582920(a, b, arg);
        break;
    case 6:
        r = func_00582920(b, a, arg);
        if (r == 3) {
            r = 2;
        }
        break;
    case 7:
        r = func_005829B0(a, b, arg);
        break;
    case 8:
        r = func_005829B0(b, a, arg);
        if (r == 3) {
            r = 2;
        }
        break;
    case 9:
        r = func_00582970(a, b, arg);
        break;
    case 10:
        r = func_00582970(b, a, arg);
        break;
    case 11:
        r = func_00582B30(a, b);
        break;
    case 12:
        r = func_00582B30(b, a);
        break;
    case 13:
        r = func_00582BA0(a, b);
        break;
    case 14:
        r = func_00582BA0(b, a);
        if (r == 3) {
            r = 2;
        }
        break;
    case 15:
        x = b->unk6;
        r = func_00582C60(a, b, arg);
        break;
    case 16:
        x = a->unk6;
        r = func_00582C60(b, a, arg);
        break;
    case 17:
        r = func_00582CB0(a, b, arg);
        break;
    case 18:
        r = func_00582E30(a, b, arg);
        break;
    case 19:
        r = func_00582E30(b, a, arg);
        if (r == 2) {
            r = 3;
        }
        break;
    case 20:
        r = func_00582EB0(a, b, arg);
        break;
    case 22:
        r = func_005827B0(a, b);
        break;
    case 23:
        r = func_005827B0(b, a);
        if (r == 3) {
            r = 2;
        }
        break;
    }
    if (r != 0) {
        DrawObjFull *o;

        if (*(s8 *)a != 0) {
            o = &D_00476DD0[a->owner - 1];
        } else {
            o = &D_00476DD0[b->owner - 1];
        }
        func_005861E0(kind, arg, x, o);
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00587F40(ItemSlot *arg0, u8 *arg1);

s8 func_005823A0(u8 ia, u8 ib) {
    u8 frame[0x70];
    ItemSlot *temp_s0;
    ItemSlot *temp_s1;
    s16 var_s2;
    s32 var_v1;
    s64 temp_s3;
    s64 var_s4;
    s64 var_v0;

    u32 temp_v0;

    temp_s1 = &D_003967D0[ia & 0xFF];
    var_s4 = 0;
    var_s2 = 0;
    temp_s0 = &D_003967D0[ib & 0xFF];
    if ((temp_s1->active == 0) || (temp_s0->active == 0)) {
        return 0;
    }
    var_v0 = 0;
    if ((u16)temp_s1->owner != 0) {
        if ((u16)temp_s0->owner != 0) {
            temp_s3 = (s16)(func_005838F0(temp_s1, temp_s0, (s16 *)(frame + 0x6E)));
            temp_v0 = temp_s3 & 0xFF;
            switch (temp_v0) {
            case 1:
                var_s4 = (s8)(func_005827B0(temp_s1, temp_s0));
                break;
            case 2:
                var_s4 = (s8)(func_005827B0(temp_s0, temp_s1));
                if (var_s4 == 3) {
block_37:
                    var_s4 = 2;
                }
                break;
            case 3:
                var_s4 = (s8)(func_00582870(temp_s1, temp_s0));
                break;
            case 4:
                var_s4 = (s8)(func_00582920(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 5:
                var_s4 = (s8)(func_00582920(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 6:
                var_s4 = (s8)(func_00582920(temp_s0, temp_s1, (s32)FIELD(frame, s16, 0x6E)));
                if (var_s4 == 3) {
                    goto block_37;
                }
                break;
            case 7:
                var_s4 = (s8)(func_005829B0(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 8:
                var_s4 = (s8)(func_005829B0(temp_s0, temp_s1, (s32)FIELD(frame, s16, 0x6E)));
                if (var_s4 == 3) {
                    goto block_37;
                }
                break;
            case 9:
                var_s4 = (s8)(func_00582970(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0xA:
                var_s4 = (s8)(func_00582970(temp_s0, temp_s1, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0xB:
                var_s4 = (s8)(func_00582B30(temp_s1, temp_s0));
                break;
            case 0xC:
                var_s4 = (s8)(func_00582B30(temp_s0, temp_s1));
                break;
            case 0xD:
                var_s4 = (s8)(func_00582BA0(temp_s1, temp_s0));
                break;
            case 0xE:
                var_s4 = (s8)(func_00582BA0(temp_s0, temp_s1));
                if (var_s4 == 3) {
                    goto block_37;
                }
                break;
            case 0xF:
                var_s2 = (s16)temp_s0->unk6;
                var_s4 = (s8)(func_00582C60(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0x10:
                var_s2 = (s16)temp_s1->unk6;
                var_s4 = (s8)(func_00582C60(temp_s0, temp_s1, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0x11:
                var_s4 = (s8)(func_00582CB0(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0x12:
                var_s4 = (s8)(func_00582E30(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0x13:
                var_s4 = (s8)(func_00582E30(temp_s0, temp_s1, (s32)FIELD(frame, s16, 0x6E)));
                if (var_s4 == 2) {
                    var_s4 = 3;
                }
                break;
            case 0x14:
                var_s4 = (s8)(func_00582EB0(temp_s1, temp_s0, (s32)FIELD(frame, s16, 0x6E)));
                break;
            case 0x16:
                var_s4 = (s8)(func_005827B0(temp_s1, temp_s0));
                break;
            case 0x17:
                var_s4 = (s8)(func_005827B0(temp_s0, temp_s1));
                if (var_s4 == 3) {
                    goto block_37;
                }
                break;
            case 0x18:
                var_s4 = (s8)(F2_func_00587F40(temp_s1, (u8 *) temp_s0));
                break;
            case 0x19:
                var_s4 = (s8)(F2_func_00587F40(temp_s0, (u8 *) temp_s1));
                if (var_s4 == 3) {
                    goto block_37;
                }
                break;
            }
            if (((s8)(var_s4)) != 0) {
                if (temp_s1->active != 0) {
                    var_v1 = ((u16)temp_s1->owner - 1) * 0x1100;
                } else {
                    var_v1 = ((u16)temp_s0->owner - 1) * 0x1100;
                }
                func_005861E0((s16)temp_s3, FIELD(frame, s16, 0x6E), var_s2, (DrawObjFull *)((u8 *)D_00476DD0 + var_v1));
            }
        }
        var_v0 = var_s4;
    }
    return (s8)var_v0;
}
#endif
#endif

/* Slot e's item type (the empty one, D_00716980[0x80], for none). */
ItemInfo *func_00583DD0(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &D_00716980[0x80];
    }
    if (e->type == 0xFF) {
        return &D_00716980[0x80];
    }
    return &D_00716980[e->type];
}

/* Uses up the carried item in slot i (func_00581320, and its thing). */
void func_005815C0(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0 && (u16)e->owner != 0) {
        func_00581320(i);
        func_00561810(e->index);
    }
}

void func_001D6C30(DrawObjFull *o);

/* Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing. */
ItemObj *func_005813A0(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return NULL;
    }
    if (!((u16)e->owner > 0)) {
        return NULL;
    }
    func_00581320(i);
    e->flags |= 0x20000;
    e->obj = func_00560E80(e->unk6, 0);
    if (e->obj != NULL) {
        ((ItemObj *)e->obj)->flags = e->flags;
        ((ItemObj *)e->obj)->index = i;
    }
    if (func_00583DD0(e)->flags & 1) {
        if ((u16)e->owner <= D_0023BE14) {
            func_001D6C30(&D_00476DD0[(u16)e->owner - 1]);
        }
    }
    return e->obj;
}

/* Player who reserves slot i (being picked up). */
void func_005810A0(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        e->unk2A = who + 1;
    }
}

/* Player who (0xFF: anyone) lets go of slot i's reservation. */
void func_005810E0(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->unk2A == who + 1) {
            e->unk2A = 0;
        }
        if (who == 0xFF) {
            e->unk2A = 0;
        }
    }
}

/* Whether slot i is reserved by someone other than who. */
s32 func_00581140(u8 i, u8 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->unk2A == 0) {
        return 0;
    }
    return e->unk2A != who + 1;
}

/* Player who picks up the item in slot i: 2 if func_00562C80 says no; else it's carried (its
   thing and collision go), 1. */
s8 func_00581230(u8 i, u16 who) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    e->flags |= 1;
    if (func_00562C80(who, i) == 0) {
        return 2;
    }
    e->owner = who + 1;
    e->unk3 = 0;
    e->flags |= 0x800;
    e->flags &= ~0x400;
    e->unk2C = func_00583DD0(e)->unkC + 2;
    if (e->obj != NULL) {
        func_005609F0(e->obj);
        e->obj = NULL;
    }
    if (e->unk20 != 0) {
        func_00590CC0(e->unk20);
        e->unk20 = 0;
    }
    return 1;
}

/* The ways to combine two items (func_005823A0's by kind; a kept, b going into it): 0 nothing, 1
   done, 2 a is used up, 3 b is. arg: the item that comes out. */

/* b's count goes into a (a weapon: the types differ), up to its maximum. */
s8 func_005827B0(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 sum;

    if (b->unk24 <= 0) {
        return 0;
    }
    max = func_00583DD0(a)->max;
    if (a->unk24 < max) {
        sum = a->unk24 + b->unk24;
        if (sum > max) {
            a->unk24 = max;
            sum = sum - max;
        } else {
            a->unk24 = sum;
            sum = 0;
        }
        b->unk24 = sum;
        r = 1;
        if (b->unk24 <= 0) {
            func_005815C0(b->index);
            r = 3;
        }
    }
    return r;
}

/* The same for two of one item; nothing when either is full. */
s8 func_00582870(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 sum;

    if (a->unk6 == b->unk6) {
        max = func_00583DD0(a)->max;
        if (a->unk24 == max || b->unk24 == max) {
            return 0;
        }
        sum = a->unk24 + b->unk24;
        if (sum > max) {
            a->unk24 = max;
            b->unk24 = sum - max;
        } else {
            a->unk24 = sum;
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

/* Loads weapon a with rounds b of another kind: a becomes arg, and its old rounds (0x101-0x105)
   come out in b. */
#ifdef NON_MATCHING   /* register allocation (r shares a's s4) */
#ifndef VERSION_F2
s8 func_005829B0(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r;
    s32 n;
    s32 old;
    s32 id;
    s16 max;

    if (b->unk24 < 0) {
        return 0;
    }
    switch (a->unk6) {
    case 0x17:
        id = 0x101;
        break;
    case 0x18:
        id = 0x102;
        break;
    case 0x19:
        id = 0x103;
        break;
    case 0x1A:
        id = 0x104;
        break;
    case 0x1B:
        id = 0x105;
        break;
    default:
        id = -1;
        break;
    }
    if ((s16)id < 0) {
        return 0;
    }
    old = a->unk24;
    a->unk24 = 0;
    func_00584740(a, arg);
    n = b->unk24;
    max = func_00583DD0(a)->max;
    if ((s16)n > max) {
        a->unk24 = max;
        n = (s16)(n - max);
    } else {
        a->unk24 = n;
        n = 0;
    }
    r = 1;
    if ((s16)old > 0) {
        func_00584740(b, id);
        b->unk24 = old;
    } else if ((s16)n > 0) {
        b->unk24 = n;
    } else {
        func_005815C0(b->index);
        r = 3;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_005829B0(ItemSlot *a, ItemSlot *b, s32 arg) {
    s16 temp_s1;
    s16 temp_s4;
    s16 temp_s5;
    s16 temp_v1_3;
    s16 var_s3;
    s64 temp_s2;
    s64 temp_v1_4;
    s64 var_s5;

    s8 var_s6;

    if (b->unk24 < 0) {
        return 0;
    }
    switch (a->unk6) {
    case 0x17:
        var_s3 = 0x101;
block_14:
        temp_s4 = a->unk24;
        a->unk24 = 0;
        func_00584740(a, (s16)arg);
        temp_s5 = b->unk24;
        if ((s32)a->unk6 >= 0x17) {
            if ((s32)a->unk6 < 0x1C) {
                if ((u32)D_0023BE14 >= (u16)a->owner) {
                    func_001D6C30(&D_00476DD0[(u16)a->owner - 1]);
                }
            }
        }
        temp_v1_3 = func_00583DD0(a)->max;
        if (temp_v1_3 < ((s16)(temp_s5))) {
            a->unk24 = temp_v1_3;
            var_s5 = (s16)((temp_s5 - temp_v1_3));
        } else {
            a->unk24 = temp_s5;
            var_s5 = 0;
        }
        var_s6 = 1;
        temp_s2 = (s16)(temp_s4);
        temp_s1 = func_00583DD0(b)->max;
        if (temp_s2 > 0) {
            func_00584740(b, var_s3);
            if (((s16)(temp_s1)) < temp_s2) {
                b->unk24 = temp_s1;
            } else {
                b->unk24 = temp_s4;
            }
        } else {
            temp_v1_4 = (s16)(var_s5);
            if (temp_v1_4 > 0) {
                if (((s16)(temp_s1)) < temp_v1_4) {
                    b->unk24 = temp_s1;
                } else {
                    b->unk24 = (s16)var_s5;
                }
            } else {
                func_005815C0(b->index);
                var_s6 = 3;
            }
        }
        return var_s6;
    case 0x18:
        var_s3 = 0x102;
        goto block_14;
    case 0x19:
        var_s3 = 0x103;
        goto block_14;
    case 0x1A:
        var_s3 = 0x104;
        goto block_14;
    case 0x1B:
        var_s3 = 0x105;
        goto block_14;
    case 0xF:
        var_s3 = 0x136;
        goto block_14;
    case 0x10:
        var_s3 = 0x137;
        goto block_14;
    case 0x11:
        var_s3 = 0x13A;
        goto block_14;
    case 0x12:
        var_s3 = 0x13C;
        goto block_14;
    default:
        return 0;
    }
}
#endif
#endif

/* The two trade counts (two of a weapon). */
#ifndef VERSION_F2
s8 func_00582B30(ItemSlot *a, ItemSlot *b) {
    s16 n = b->unk24;

    if (n < func_00583DD0(b)->max) {
        if (a->unk24 > 0) {
            b->unk24 = a->unk24;
            a->unk24 = n;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00582B30(ItemSlot *a, ItemSlot *b) {
    s16 temp_a2;

    temp_a2 = b->unk24;
    b->unk24 = a->unk24;
    a->unk24 = temp_a2;
    return 1;
}
#endif

/* a is filled up from b. */
s8 func_00582BA0(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max = func_00583DD0(a)->max;
    s16 need;

    if (b->unk24 <= 0) {
        return 0;
    }
    if (a->unk24 < max) {
        need = max - a->unk24;
        if (need < b->unk24) {
            a->unk24 = max;
            b->unk24 -= need;
        } else {
            a->unk24 = a->unk24 + b->unk24;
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

/* b becomes arg with an a of 0x195 (which stays). */
#ifndef VERSION_F2
s8 func_00582C60(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if (a->unk6 != 0x195) {
        return 0;
    }
    if ((s16)arg >= 0) {
        func_00584740(b, arg);
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00582C60(ItemSlot *a, ItemSlot *b, s32 arg) {
    s16 var_v1;
    s32 var_a2;
    s64 temp_a0;

    s8 var_v0;

    var_a2 = arg;
    var_v0 = 0;
    if (a->unk6 != 0x195) {
        return 0;
    }
    temp_a0 = (s16)(var_a2);
    if (temp_a0 == 0x13B) {
        var_v1 = 3;
        var_a2 = 0x136;
        b->unk24 = var_v1;
        return;
    }
    if (temp_a0 == 0x13D) {
        var_v1 = 3;
        var_a2 = 0x13C;
        b->unk24 = var_v1;
        return;
    }
    switch (b->unk6) {
    case 0x133:
        var_v1 = 2;
        b->unk24 = var_v1;
        break;
    case 0x12F:
        var_v1 = 2;
        var_a2 = 0x13A;
        b->unk24 = var_v1;
        break;
    case 0x130:
        var_v1 = 3;
        var_a2 = 0x13A;
        b->unk24 = var_v1;
        break;
    case 0x131:
        var_v1 = 3;
        var_a2 = 0x13A;
        b->unk24 = var_v1;
        break;
    }
    if (((s16)(var_a2)) >= 0) {
        func_00584740(b, (s16)var_a2);
        var_v0 = 1;
    }
    return var_v0;
}
#endif

void func_005846A0(u8 slot, s32 id);

/* Character 4's (func_00583AD0): a becomes arg and b goes, for one of the 0x199 in her extra
   slots. */
#ifdef NON_MATCHING   /* a->owner goes to v1, and its compare to at */
#ifndef VERSION_F2
s8 func_00582CB0(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;
    s16 n = 1;
    DrawObjFull *o;
    ItemSlot *e;
    s32 i;
    u8 s;

    if ((u16)a->owner >= 5) {
        return 0;
    }
    if ((s16)arg >= 0) {
        o = &D_00476DD0[(u16)a->owner - 1];
        for (i = 0; i < 0x20; i++) {
            s = o->unkC88[i];
            if (s == 0) {
                continue;
            }
            e = &D_003967D0[s];
            if (e->active != 0 && e->unk6 == 0x199 && e->unk24 > 0) {
                e->unk24--;
                if (e->unk24 <= 0) {
                    func_005C1430(o, o->unkC88[i]);
                    func_005815C0(o->unkC88[i]);
                }
                break;
            }
        }
        if ((s16)arg == 0x1D) {
            if (a->unk6 == 0x1C) {
                n = a->unk24;
            } else {
                n = b->unk24;
            }
        }
        func_005846A0(a->index, arg);
        if ((s16)arg == 0x1D) {
            a->unk24 = n;
        }
        func_005815C0(b->index);
        r = 3;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00582CB0(ItemSlot *a, ItemSlot *b, s32 arg) {
    DrawObjFull *temp_a0_2;
    ItemSlot *temp_a2_2;
    s16 temp_v0;
    s16 var_s1;
    s32 var_a4;
    s64 temp_s0;
    s8 var_v0;

    u8 *temp_s5;

    var_v0 = 0;
    var_s1 = 1;
    if ((s32)(u16)a->owner >= 5) {
        return 0;
    }
    if ((a->unk24 <= 0) || (b->unk24 <= 0)) {
        return 0;
    }
    temp_s0 = (s16)((s64)arg);
    if (temp_s0 >= 0) {
        var_a4 = 0;
        temp_a0_2 = &D_00476DD0[(u16)a->owner - 1];
loop_14:
        if (var_a4 < 0x20) {
            if ((temp_a0_2->unkC88[var_a4] != 0) && (temp_a2_2 = &D_003967D0[temp_a0_2->unkC88[var_a4]], (temp_a2_2->active != 0)) && (temp_a2_2->unk6 == 0x199) && (temp_v0 = temp_a2_2->unk24, (temp_v0 > 0))) {
                temp_a2_2->unk24 = temp_v0 - 1;
                if (temp_a2_2->unk24 <= 0) {
                    temp_s5 = &temp_a0_2->unkC88[var_a4];
                    func_005C1430(temp_a0_2, temp_a0_2->unkC88[var_a4]);
                    func_005815C0(*temp_s5);
                }
            } else {
                var_a4 += 1;
                goto loop_14;
            }
        }
        if (temp_s0 == 0x1D) {
            if (a->unk6 == 0x1C) {
                var_s1 = a->unk24;
            } else {
                var_s1 = b->unk24;
            }
        }
        func_005846A0(a->index, (s16)arg);
        if (temp_s0 == 0x1D) {
            a->unk24 = var_s1;
        }
        func_005815C0(b->index);
        var_v0 = 3;
    }
    return var_v0;
}
#endif
#endif

/* b becomes arg with one use of an a of 0x19A. */
#ifndef VERSION_F2
s8 func_00582E30(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if (a->unk6 != 0x19A) {
        return 0;
    }
    if ((s16)arg >= 0) {
        func_00584740(b, arg);
        a->unk24--;
        r = 1;
        if (a->unk24 <= 0) {
            func_005815C0(a->index);
            r = 2;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00582E30(ItemSlot *a, ItemSlot *b, s32 arg) {
    s64 temp_s2;

    s8 var_v0;

    var_v0 = 0;
    if (a->unk6 != 0x19A) {
        return 0;
    }
    temp_s2 = (s16)(arg);
    if (temp_s2 >= 0) {
        func_00584740(b, (s16)arg);
        var_v0 = 1;
        if (temp_s2 == 0x17) {
            b->unk24 = 0;
        } else if (temp_s2 == 0xA0) {
            FIELD(b, s16, 0x26) = (s16)((D_00306590.unkC == 0) ? 0x258 : 0x12C);
        }
        if ((D_0048BF60.unkC6 & 1) && (b->unk24 <= 0)) {
            b->unk24 = 1;
        }
        a->unk24 -= 1;
        if (a->unk24 <= 0) {
            func_005815C0(a->index);
            var_v0 = 2;
        }
    }
    return var_v0;
}
#endif

/* a becomes arg, and b what it becomes with the new a. */
s8 func_00582EB0(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;
    s16 x;

    if ((s16)arg >= 0) {
        func_00584740(a, arg);
        r = 1;
        if (func_005838F0(b, a, &x) == 0x14) {
            if (x >= 0) {
                func_00584740(b, x);
            }
        }
    }
    return r;
}

/* Character 4's ways to combine a with b (kind 0x11, the result in arg), while she has a 0x199 in
   her extra slots; 0 if there's none. */
s16 func_00583AD0(ItemSlot *a, ItemSlot *b, s16 *arg) {
    extern s16 D_006D6540[];        /* {with, result} */
    s32 n = 0;
    s16 r = 0;
    s32 i;
    s32 base;
    s16 *t;
    ItemSlot *e;
    DrawObjFull *o = &D_00476DD0[(u16)a->owner - 1];
    u8 s;

    for (i = 0; i < 0x20; i++) {
        s = o->unkC88[i];
        if (s != 0) {
            e = &D_003967D0[s];
            if (e->unk6 == 0x199 && e->unk24 > 0) {
                n = 1;
                break;
            }
        }
    }
    if ((s16)n == 0) {
        return 0;
    }
    switch (a->unk6) {
    case 0x1C:
        base = 0;
        n = 1;
        break;
    case 0x66:
        base = 2;
        n = 2;
        break;
    case 0x67:
        base = 6;
        n = 2;
        break;
    case 0x6A:
        base = 0xA;
        n = 1;
        break;
    case 0x6F:
        base = 0xC;
        n = 2;
        break;
    case 0x76:
        base = 0x10;
        n = 1;
        break;
    case 0x1C2:
        base = 0x12;
        n = 1;
        break;
    case 0x1C7:
        base = 0x14;
        n = 1;
        break;
    default:
        n = 0;
        break;
    }
    if (n <= 0) {
        return 0;
    }
    t = &D_006D6540[base];
    for (i = 0; i < n; i++, t += 2) {
        if (b->unk6 == t[0]) {
            *arg = t[1];
            r = 0x11;
            break;
        }
    }
    return r;
}

/* Item i goes, carried or in the room (with its thing and its collision). */
void func_00581620(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if ((u16)e->owner != 0) {
            func_005815C0(i);
        } else {
            if (e->obj != NULL) {
                func_005609F0(e->obj);
                e->obj = NULL;
            }
            if (e->unk20 != 0) {
                func_00590CC0(e->unk20);
                e->unk20 = 0;
            }
            func_00561810(e->index);
        }
    }
}

/* Combining a carried item (a) with one being picked up (b): the counts; 1, 2 when b is used
   up. */
s8 func_00583040(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 sum;

    if (a->unk6 == b->unk6) {
        sum = a->unk24 + b->unk24;
        max = func_00583DD0(a)->max;
        if (sum > max) {
            a->unk24 = max;
            b->unk24 = sum - max;
        } else {
            a->unk24 = sum;
            b->unk24 = 0;
        }
        r = 1;
        if (b->unk24 <= 0) {
            func_00581620(b->index);
            r = 2;
        }
    }
    return r;
}

/* a becomes id and b goes (2). */
s8 func_005830F0(ItemSlot *a, ItemSlot *b, s32 id) {
    s8 r = 0;

    if ((s16)id >= 0) {
        func_00584740(a, id);
        func_00581620(b->index);
        r = 2;
    }
    return r;
}

/* Combines carried item ia with ib, being picked up: 0 they don't, 1 some of ib is left, 2 it is
   used up. */
s8 func_00582F40(u8 ia, u8 ib) {
    s8 r = 0;
    ItemSlot *a = &D_003967D0[ia];
    ItemSlot *b = &D_003967D0[ib];
    s16 arg;
    s16 kind;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    a->flags |= 1;
    b->flags |= 1;
    kind = func_005838F0(a, b, &arg);
    switch ((u8)kind) {
    case 3:
        r = func_00583040(a, b);
        break;
    case 4:
        r = func_005830F0(a, b, arg);
        break;
    }
    return r;
}

/* Swaps ia, on the floor, with ib, carried: 1; 2 when func_00562C80 says no. */
#ifndef VERSION_F2
s8 func_005816C0(u8 ia, u8 ib) {
    extern s32 D_006EF3AC[][7];     /* D_006EF3A0 from its column 3: on the floor, by unkC */
    ItemInfo *info;
    s8 r = 0;
    ItemSlot *a = &D_003967D0[ia];
    ItemSlot *b = &D_003967D0[ib];

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    a->flags |= 1;
    b->flags |= 1;
    if ((u16)a->owner == 0 && (u16)b->owner != 0) {
        if (func_00562C80((u16)b->owner - 1, ia) == 0) {
            return 2;
        }
        a->owner = *(u16 *)&b->owner;
        a->unk2C = func_00583DD0(a)->unkC + 2;
        a->flags |= 0x800;
        b->unk1 = *(u8 *)&a->unk1;
        b->place = a->place;
        b->owner = 0;
        b->unk2D = *(s8 *)&a->unk2D;
        b->flags |= a->flags & 0xC00;
        info = func_00583DD0(b);
        b->unk2C = D_006EF3AC[(s8)b->unk2D][info->unkC];
        a->flags &= ~0x400;
        if (a->unk3 != 0) {
            *(Vec3 *)b->pos = *(Vec3 *)a->unk30;
            b->unk14 = 0;
            b->unk16 = a->unk2E;
            a->unk3 = 0;
        } else {
            *(Vec3 *)b->pos = *(Vec3 *)a->pos;
            memcpy(&b->unk14, &a->unk14, 4);
        }
        func_00581320(ia);
        func_00561270(b);
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0073039C[][7];

s8 func_005816C0(u8 ia, u8 ib) {
    ItemSlot *temp_s0;
    ItemSlot *temp_s1;

    s8 var_v0;

    var_v0 = 0;
    temp_s1 = &D_003967D0[ia & 0xFF];
    temp_s0 = &D_003967D0[ib & 0xFF];
    if ((temp_s1->active == 0) || (temp_s0->active == 0)) {
        return 0;
    }
    temp_s1->flags |= 1;
    temp_s0->flags |= 1;
    if ((u16)temp_s1->owner == 0) {
        if ((u16)temp_s0->owner != 0) {
            if (func_00562C80(((u16)temp_s0->owner - 1) & 0xFFFF, ia) == 0) {
                return 2;
            }
            temp_s1->owner = (s16)(u16)temp_s0->owner;
            temp_s1->unk2C = func_00583DD0(temp_s1)->unkC + 2;
            temp_s1->flags |= 0x800;
            temp_s0->unk1 = (s8)(u8)temp_s1->unk1;
            temp_s0->place = temp_s1->place;
            temp_s0->owner = 0;
            temp_s0->unk2D = (u8)(s8)temp_s1->unk2D;
            temp_s0->flags |= temp_s1->flags & 0xC00;
            temp_s0->unk2C = FIELD((func_00583DD0(temp_s0)->unkC + ((u8 *)F2_D_0073039C + ((s8)temp_s0->unk2D * 0x10))), u8, 0);
            temp_s1->flags &= ~0x400;
            if (temp_s1->unk3 != 0) {
                *(Vec3 *)temp_s0->pos = *(Vec3 *)temp_s1->unk30;
                temp_s0->unk14 = 0;
                temp_s0->unk16 = temp_s1->unk2E;
                temp_s1->unk3 = 0;
            } else {
                *(Vec3 *)temp_s0->pos = *(Vec3 *)temp_s1->pos;
                memcpy(&temp_s0->unk14, &temp_s1->unk14, 4);
            }
            func_00581320(ia);
            var_v0 = 1;
            if ((u8)temp_s0->unk1 == D_00306590.unk1C) {
                func_00561270(temp_s0);
                var_v0 = 1;
            }

            return var_v0;
        }
    }
    return var_v0;
}
#endif

/* Swaps two carried items (their holders and slots): 1; 2 when func_00562C80 says no. */
s8 func_005818B0(u8 ia, u8 ib) {
    s8 r = 0;
    ItemSlot *a = &D_003967D0[ia];
    ItemSlot *b = &D_003967D0[ib];
    ItemSlot t;
    u16 own;
    u8 idx;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    if ((u16)a->owner != 0 && (u16)b->owner != 0) {
        if (func_00562C80((u16)b->owner - 1, ia) == 0) {
            return 2;
        }
        if (func_00562C80((u16)a->owner - 1, ib) == 0) {
            return 2;
        }
        func_00581320(ia);
        func_00581320(ib);
        memcpy(&t, a, sizeof(ItemSlot));
        memcpy(a, b, sizeof(ItemSlot));
        memcpy(b, &t, sizeof(ItemSlot));
        own = *(u16 *)&a->owner;
        a->owner = *(u16 *)&b->owner;
        b->owner = own;
        idx = a->index;
        a->index = b->index;
        b->index = idx;
        r = 1;
    }
    return r;
}

typedef struct {
    u8 unk0[0x11D2];
    u8 items[4][8];     /* 0x11D2: (D_0048BDE2) the NPCs' items, by player */
} NpcItems;

extern NpcItems D_0048AC10;

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

/* Takes item (if set) from the NPC who's: the rest close up, by kind (ItemInfo.unk15, the last
   first); whether it had it. */
s8 func_00585C20(s8 who, u8 item);
#ifdef NON_MATCHING   /* matches with func_00583DD0 static (kept a/t registers across it), once all its callers are in C */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s8 func_00585C20(s8 who, u8 item) {
    u8 list[4][8];
    s32 n[4];
    s8 found = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 s;

    clear((u8 *)n, sizeof(n));
    for (i = 0; i < 8; i++) {
        s = D_0048AC10.items[who][i];
        if (s == 0) {
            continue;
        }
        if (s == item) {
            found = 1;
            continue;
        }
        if (D_003967D0[s].active == 0) {
            continue;
        }
        k = func_00583DD0(&D_003967D0[s])->unk15[0];
        list[k][n[k]] = s;
        n[k]++;
    }
    if (found == 0) {
        return 0;
    }
    memset(D_0048AC10.items[who], 0, 8);
    for (k = 3, m = 0; k >= 0; k--) {
        for (j = 0; j < n[k]; j++) {
            if (m >= 12) {
                break;
            }
            D_0048AC10.items[who][m++] = list[k][j];
        }
    }
    return found;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00585C20(s8 who, u8 item) {
    u8 frame[0x60];
    ItemSlot *temp_a0;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_a4;
    s32 var_v0;
    s32 var_v0_3;
    s64 var_s1;
    s8 *var_v1;
    u8 temp_a3;
    u8 temp_v0;
    u8 temp_v1;
    u8 *temp_a0_2;
    u8 *temp_s0;
    u8 *temp_v0_2;

    u8 *var_v0_2;

    var_v0 = 0x10;
    var_v1 = (s8 *)(frame + 0x30);
    var_s1 = 0;
    if (var_v1 != NULL) {
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 != 0);
    }
    var_a2 = 0;
    temp_s0 = (u8 *)(u8 *)&D_0048AC10 + ((s8)(s64)who * 8);
    var_v0_2 = temp_s0;
    do {
        temp_a3 = FIELD(var_v0_2, u8, 0x12D6);
        if (temp_a3 != 0) {
            if (temp_a3 == (item & 0xFF)) {
                var_s1 = 1;
            } else {
                temp_a0 = &D_003967D0[temp_a3];
                if (temp_a0->active != 0) {
                    temp_v0 = func_00583DD0(temp_a0)->unk15[0];
                    temp_a0_2 = (u8 *)((temp_v0 * 4) + (s32)frame);
                    FIELD((FIELD(temp_a0_2, s32, 0x30) + ((temp_v0 * 8) + (s32)frame)), u8, 0x40) = temp_a3;
                    FIELD(temp_a0_2, s32, 0x30) += 1;
                }
            }
        }
        var_a2 += 1;
        var_v0_2 = (u8 *)temp_s0 + var_a2;
    } while (var_a2 < 8);
    if ((s8)var_s1 == 0) {
        return 0;
    }
    memset((u8 *)temp_s0 + 0x12D6, 0, 8);
    var_a0 = 3;
    var_a3 = 0;
    var_v0_3 = 3 * 8;
    do {
        var_a4 = 0;
loop_15:
        if (var_a4 < FIELD(((var_a0 * 4) + (s32)frame), s32, 0x30)) {
            if (var_a3 < 0xC) {
                temp_v0_2 = (u8 *)temp_s0 + var_a3;
                temp_v1 = FIELD((var_v0_3 + (s32)frame + 0x40 + var_a4), u8, 0);
                var_a3 += 1;
                var_a4 += 1;
                FIELD(temp_v0_2, u8, 0x12D6) = temp_v1;
                goto loop_15;
            }
        }
        var_a0 -= 1;
        var_v0_3 = var_a0 * 8;
    } while (var_a0 >= 0);
    return (s8)var_s1;
}
#endif
#endif

/* Sorts the NPC who's items the same way; how many it has. */
s8 func_00585DA0(s8 who);
#ifdef NON_MATCHING   /* matches with func_00583DD0 static (kept a/t registers across it), once all its callers are in C */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s8 func_00585DA0(s8 who) {
    u8 list[4][8];
    s32 n[4];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 s;

    clear((u8 *)n, sizeof(n));
    for (i = 0; i < 8; i++) {
        s = D_0048AC10.items[who][i];
        if (s == 0) {
            continue;
        }
        if (D_003967D0[s].active == 0) {
            continue;
        }
        k = func_00583DD0(&D_003967D0[s])->unk15[0];
        list[k][n[k]] = s;
        n[k]++;
    }
    memset(D_0048AC10.items[who], 0, 8);
    for (k = 3, m = 0; k >= 0; k--) {
        for (j = 0; j < n[k]; j++) {
            if (m >= 12) {
                break;
            }
            D_0048AC10.items[who][m++] = list[k][j];
        }
    }
    return m;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00585DA0(s8 who) {
    u8 frame[0x50];
    ItemSlot *temp_a0;
    s32 var_a0;
    s32 var_a2;
    s32 var_a4;
    s32 var_v0;
    s32 var_v0_3;
    s64 temp_v0;
    s64 var_a3;
    s8 *var_v1;
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v1;
    u8 *temp_a0_2;
    u8 *temp_s0;
    u8 *temp_v0_3;
    u8 *var_v0_2;

    var_v0 = 0x10;
    var_v1 = (s8 *)(frame + 0x20);
    if (var_v1 != NULL) {
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 != 0);
    }
    var_a2 = 0;
    temp_v0 = (s8)(who);
    temp_s0 = (u8 *)(u8 *)&D_0048AC10 + (temp_v0 * 8);
    var_v0_2 = temp_s0;
    do {
        temp_a3 = FIELD(var_v0_2, u8, 0x12D6);
        if (temp_a3 != 0) {
            temp_a0 = &D_003967D0[temp_a3];
            if ((temp_a0->active != 0) && ((u16) temp_a0->owner == (temp_v0 + 1))) {
                temp_v0_2 = func_00583DD0(temp_a0)->unk15[0];
                temp_a0_2 = (u8 *)((temp_v0_2 * 4) + (s32)frame);
                FIELD((FIELD(temp_a0_2, s32, 0x20) + ((temp_v0_2 * 8) + (s32)frame)), u8, 0x30) = temp_a3;
                FIELD(temp_a0_2, s32, 0x20) = (s32) (FIELD(temp_a0_2, s32, 0x20) + 1);
            }
        }
        var_a2 += 1;
        var_v0_2 = (u8 *)temp_s0 + var_a2;
    } while (var_a2 < 8);
    memset((u8 *)temp_s0 + 0x12D6, 0, 8U);
    var_a0 = 3;
    var_a3 = 0;
    var_v0_3 = 3 * 8;
    do {
        var_a4 = 0;
loop_12:
        if (var_a4 < FIELD(((var_a0 * 4) + (s32)frame), s32, 0x20)) {
            if (var_a3 < 0xC) {
                temp_v0_3 = (u8 *)temp_s0 + var_a3;
                temp_v1 = FIELD((var_v0_3 + (s32)frame + 0x30 + var_a4), u8, 0);
                var_a3 += 1;
                var_a4 += 1;
                FIELD(temp_v0_3, u8, 0x12D6) = temp_v1;
                goto loop_12;
            }
        }
        var_a0 -= 1;
        var_v0_3 = var_a0 * 8;
    } while (var_a0 >= 0);
    return (s8) ((s8)(var_a3));
}
#endif
#endif

/* What item s goes with in combinations of kind (the first of them; 0 nothing), and in *made what
   they make. */
s32 func_00583C90(ItemSlot *s, s32 kind, s16 *made);
#ifdef NON_MATCHING   /* the count and the index swap registers */
s32 func_00583C90(ItemSlot *s, s32 kind, s16 *made) {
    s32 with = 0;
    s32 first;
    s32 n;
    s32 i;
    s16 *c;

    if (s == NULL) {
        return 0;
    }
    first = func_00583DD0(s)->combo;
    n = func_00583DD0(s)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    c = (s16 *)D_007177A0 + first;
    for (i = 0; i < n; i++, c += 3) {
        if ((s16)kind == c[2]) {
            with = c[0];
            *made = c[1];
            break;
        }
    }
    return with;
}
#endif

void func_00540140(u16 kind, s32 id, s32 a, s32 b, s32 c);

void func_00540120(u16 msg, s32 a, s32 b) {
    func_00540140(msg, 0, 0, a, b);
}

void func_00581320(u8 i);
s32 func_00583EA0(u8 i, s32 mask);
void func_00561810(u8 i);

/* Item o goes (flag 0x40000000): used up, its slot is free. */
void func_00562390(ItemObj *o) {
    u8 i;

    if (*(u32 *)((u8 *)o + 0x23C) & 0x40000000) {
        i = o->index;
        func_00581320(i);
        if (D_003967D0[i].unk24 <= 0 && func_00583EA0(i, 0x40000)) {
            func_00561810(i);
        }
    }
}

/* The item id somebody holds, and who. */
ItemSlot *func_00584500(s16 id, u16 *who) {
    ItemSlot *e = D_003967D0;
    s32 i;

    for (i = 0; i < 0x100; i++, e++) {
        if (((s8 *)e)[0] != 0 && (*(s32 *)((u8 *)e + 0x18) & 1) && *(u16 *)((u8 *)e + 6) == id
            && *(u16 *)((u8 *)e + 0x28) > 0) {
            *who = *(u16 *)((u8 *)e + 0x28) - 1;
            return e;
        }
    }
    return NULL;
}

void func_00563170(ItemObj *o);
void func_0018F7C0(f32 *m);

/* The thing of an item (id) that is put down: shows after `wait` frames (func_00563170). */
void *func_00561050(u16 id, s32 wait F2_ARG(s32 third)) {
    extern u8 D_00341EB0[];
    ItemObj *o;

    if ((o = func_00560900(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = D_00341EB0;
    o->unk238 = 0xFF;
    o->update = func_00563170;
    o->model = func_00342450(id);
    o->unk1 = 0;
    o->frame = D_00306590.unkC != 0 ? (s16)wait / 2 : (s16)wait;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    func_0018F7C0(o->mat);
    return o;
}

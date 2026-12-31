#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "mapmenu.h"
#include "weapon.h"

/* What the item menu's actions do (D_006D8B30, run each frame by itemmenu.c's func_005C22D0 with
   ACT[5] as their step until they return 1): put an item in hand, use it, combine two, hand one
   over; and what the healing items cure. */

extern DrawObjFull D_00476DD0[8];
extern u8 D_00389740[0x10];     /* (itemmenu.c) */
extern u16 D_00389688[];        /* items we used up */
extern u8 D_0048BF7D[];         /* our player number */
extern u8 D_0048BF7E[];
extern u32 D_0023BE14;          /* players */
extern char *D_0023BE94;        /* the last message */
extern s16 D_0023BE90;          /* and its time */

#define ACT D_00389740
#define SCR D_00720BE0

void *memcpy(void *d, const void *s, u32 n);
char *strcpy(char *d, const char *s);
s32 sprintf(char *d, const char *f, ...);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6ED0(void);
void func_001B9060(s32 n);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
char *func_001C0020(s32 id);
char *func_001C00E0(s32 i);
f32 func_00191A70(f32 x);
void func_0034B330(u16 id);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00346DE0(void *from, void *to, s16 *ang);
s32 func_005561A0(DrawObjFull *o, u8 item);
ItemObj *func_00560E80(s32 id, s32 a);
void func_00581320(u8 i);
void func_00581560(u8 slot);
void func_005815C0(u8 i);
void func_005810E0(u8 i, u8 who);
s8 func_005823A0(u8 ia, u8 ib);
ret_s16 func_00583880(u8 a, u8 b);
ItemInfo *func_00583DD0(ItemSlot *e);
ItemInfo *func_00583E30(u8 i);
s32 func_00583EA0(u8 i, s32 mask);
void func_00584740(ItemSlot *e, s16 id);
s8 func_00584800(u8 i);
s32 func_005C0E20();
s32 func_005C0F30(DrawObjFull *o, u8 what);
s16 func_005C1240(DrawObjFull *o);
void func_005C15E0(DrawObjFull *p);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
DrawObjFull *func_00634C30(DrawObjFull *o, DrawObjFull *p, f32 *range, s32 test);
void func_00635920(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, s32 kind, u8 item);
void func_006ADE30(ItemSlot *s, MenuItem *e);
void func_006AE930(void);
void func_006B99B0(DrawObjFull *o);

void func_005C4260(void);

/* The number of item 0x3200 in the room (0x3201 set down). */
s32 func_005855A0(void);
s32 func_005855A0(void) {
    extern ItemObj *D_0023BDB8;
    ItemObj *p = D_0023BDB8;
    s32 n = 0;

    while (p != NULL) {
        if (p->active && *(s8 *)&p->unk1 && p->id == 0x3200 && D_003967D0[p->index].active) {
            n = (s8)(n + 1);
        }
        p = p->prev;
    }
    return n;
}

/* (Online) tells the others that kind set down (what 3) item i at pos. */
void func_005853F0(s16 i, u8 kind, u8 what, f32 *pos) {
    struct {
        u8 op;
        u8 size;
        u8 unk2[2];
        s16 item;
        u8 kind;
        u8 what;
        Vec3 pos;
        u8 unk14[0x10];
    } m;

    if (func_001AF510() != 0) {
        m.op = 9;
        m.item = i;
        m.size = 0x14;
        m.kind = kind;
        m.what = what;
        m.pos = *(Vec3 *)pos;
        func_001AF000(5, &m, 0, 4);
    }
}

/* o sets item i (0x3201) down at pos, as 0x3200. */
void func_00585750(DrawObjFull *o, u16 i, f32 *pos) {
    ItemSlot *e = &D_003967D0[i];
    ItemObj *t;

    if (e->unk6 == 0x3201) {
        func_00584740(e, 0x3200);
        e->owner = 0;
        e->flags |= 0x200000;
        e->flags &= ~0x800;
        e->unk1 = o->unk1E2;
        *(Vec3 *)e->pos = *(Vec3 *)pos;
        e->pos[1] += 2.0f;
        e->unk16 = 0;
        e->unk14 = 0;
        e->place = 0;
        if (D_00306590.unk1C == (u8)e->unk1) {
            t = func_00560E80(e->unk6, 1);
            if (t != NULL) {
                *(Vec3 *)t->pos = *(Vec3 *)e->pos;
                t->flags = e->flags;
                t->index = e->index;
                e->obj = t;
                func_005E5B80(t->pos, t->unk241, 0xFF);
            }
        }
    }
}

/* The controller shakes for o, if it is ours: firing (3: by unkF4's count, 5: by its weapon) ... */
void func_00634260(DrawObjFull *o, u8 a);
#ifdef NON_MATCHING   /* the jump table's index uses addi (handwritten?) where ours has addiu */
void func_00634260(DrawObjFull *o, u8 a) {
    s32 n;

    if (func_001AF540(o) == 0) {
        return;
    }
    switch (a) {
    case 3:
        n = *(s32 *)&o->unkF4[0x138 - 0xF4];
        func_001B9060(n < 201 ? 1 : n < 700 ? 2 : 3);
        break;
    case 4:
        func_001B9060(4);
        break;
    case 5:
        n = (u16)func_005C1240(o);
        if (D_006E5940[n].vibe != 0) {
            extern u8 D_006DEC68[];
            func_001B9060(GAME(D_006DEC68[D_006E5940[n].vibe], D_006E5940[n].vibe));
        }
        break;
    case 6:
        func_001B9060(1);
        break;
    case 7:
        func_001B9060(2);
        break;
    case 8:
        func_001B9060(3);
        break;
    }
}
#endif

/* o heals: all its health (1, 4, 6, 7, 9), no more bleeding (2, 4, 5, 6, 9) or poison (3, 4, 5,
   7, 9). */
#ifndef VERSION_F2
void func_0062EBF0(DrawObjFull *o, u8 what) {
    switch (what) {
    case 1:
        o->unk544 = o->unk546;
        break;
    case 2:
        o->unkBA0 &= ~1;
        break;
    case 3:
        o->unkBA0 &= ~2;
        break;
    case 4:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    case 5:
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    case 6:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        break;
    case 7:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~2;
        break;
    case 9:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        break;
    case 0:
    case 8:
        break;
    }
    func_0064C620(o, 0xE);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062EBF0(DrawObjFull *o, u8 what) {
    switch ((what & 0xFF)) {
    case 1:
        o->unk544 = o->unk546;
block_12:
        func_0064C620(o, 0xE);
        break;
    case 2:
        o->unkBA0 &= ~1;
        goto block_12;
    case 3:
        o->unkBA0 &= ~2;
        goto block_12;
    case 4:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        goto block_12;
    case 5:
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        goto block_12;
    case 6:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        goto block_12;
    case 7:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~2;
        goto block_12;
        break;
    case 9:
        o->unk544 = o->unk546;
        o->unkBA0 &= ~1;
        o->unkBA0 &= ~2;
        goto block_12;
        break;
    }
}
#endif

/* Counts (for the results) what our item e did (did: 1 health, 2 protection, 4 bleeding, 8
   poison) to o. */
#ifndef VERSION_F2
void func_005860B0(ItemSlot *e, s32 did, DrawObjFull *o) {
    s32 id;

    if (func_001AF540(&D_00476DD0[(u16)e->owner - 1]) == 0) {
        return;
    }
    if ((u16)e->owner - 1 != o->kind) {
        func_0034B7D0(0x1F, o->unkB98, 0);
    } else if (did & 8) {
        func_0034B7D0(4, e->unk6, 0);
    } else if (did & 4) {
        func_0034B7D0(3, e->unk6, 0);
    } else if ((did & 2) && ((id = e->unk6) == 0x13C || id == 0x13D)) {
        func_0034B7D0(2, id, 0);
    } else if (did & 3) {
        func_0034B7D0(1, e->unk6, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005860B0(ItemSlot *e, s32 did, DrawObjFull *o) {
    s32 var_v1;

    if (func_001AF540(&D_00476DD0[(u16)e->owner - 1]) != 0) {
        if (((u16)e->owner - 1) != o->kind) {
            func_0034B7D0(0x1F, (((o->unkB98 & 0xF) << 0xC) | (o->unkBB4 & 0xFFF)) & 0xFFFF, 0);
            return;
        }
        if (did & 8) {
            func_0034B7D0(4, (s32)e->unk6, 0);
            return;
        }
        if (did & 4) {
            func_0034B7D0(3, (s32)e->unk6, 0);
            return;
        }
        if (did & 2) {
            if ((e->unk6 == 0x13C) || (var_v1 = did & 3, (e->unk6 == 0x13D))) {
                func_0034B7D0(2, (s32)e->unk6, 0);
                return;
            }
            goto block_12;
        }
        var_v1 = did & 3;
block_12:
        if (var_v1 != 0) {
            func_0034B7D0(1, (s32)e->unk6, 0);
        }
    }
}
#endif

/* Item e used on o: heals, cures, protects (the type's effects, unkA[0]); 1 if it did
   something. */
#ifndef VERSION_F2
s8 func_00581CE0(ItemSlot *e, DrawObjFull *o) {
    extern s16 D_006D62B8[];        /* the health an item gives back, by id */
    s8 r = 0;
    s32 cure = 0;
    s32 did = 0;
    u16 fx;
    s16 n;

    if (o == NULL) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        return 0;
    }
    fx = func_00583DD0(e)->unkA[0];
    if (o->unk546 > o->unk544 && (fx & 1)) {
        if (o->unkBA0 & 8) {
            n = 300;
        } else {
            n = D_006D62B8[e->unk6];
        }
        o->unk544 += n;
        if (o->unk544 > o->unk546) {
            o->unk544 = o->unk546;
        }
        r = 1;
        did |= 1;
    }
    if (fx & 0xE) {
        if (fx & 2) {
            o->unkBA4 |= 0x20;
        } else if (fx & 4) {
            o->unkBA4 |= 8;
        } else if (fx & 8) {
            o->unkBA4 |= 0x10;
        }
        r = 1;
        did |= 2;
    }
    if (fx & 0x10) {
        if (o->unkBA0 & 1) {
            cure |= 2;
            r = 1;
            did |= 4;
        }
    }
    if (fx & 0x20) {
        if (o->unkBA0 & 2) {
            cure |= 4;
            r = 1;
            did |= 8;
        }
    }
    if (e->unk6 == 0x138) {
        if (!(o->unkBA4 & 0x1000)) {
            o->unkBA4 |= 0x1000;
            r = 1;
            if (func_001AF540(o) == 1) {
                func_005C4260();
                func_00634260(o, 6);
                func_001B3720(0, 0x50, 0x17C, 0x3C, 0x18, (u8 *)func_001C0020(0x20));
                func_001B3720(0, 0x50, 0x198, 0x3C, 0x18, (u8 *)func_001C0020(0x21));
            }
        }
    }
    if (r) {
        switch (cure) {
        case 1:
            func_0062EBF0(o, 1);
            break;
        case 2:
            func_0062EBF0(o, 2);
            break;
        case 4:
            func_0062EBF0(o, 3);
            break;
        case 7:
            func_0062EBF0(o, 4);
            break;
        case 6:
            func_0062EBF0(o, 5);
            break;
        case 3:
            func_0062EBF0(o, 6);
            break;
        case 5:
            func_0062EBF0(o, 7);
            break;
        case 8:
            func_0062EBF0(o, 8);
            break;
        case 0xF:
            func_0062EBF0(o, 9);
            break;
        }
        func_005860B0(e, did, o);
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 F2_D_007183E8[];
void F2_func_0068FCB0(void *arg0, s32 arg1);

s8 func_00581CE0(ItemSlot *e, DrawObjFull *o) {
    s16 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s8 var_s2;

    u8 temp_v0;

    var_s2 = 0;
    var_s1 = 0;
    var_s0 = 0;
    if (o == NULL) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        return 0;
    }
    temp_v0 = func_00583DD0(e)->unkA[0];
    if (o->unk544 < o->unk546) {
        var_v1 = temp_v0 & 0xFFFF;
        if (temp_v0 & 0xFFFF & 1) {
            var_a0 = 0x12C;
            if (o->unkBA0 & 8) {
            } else {
                var_a0 = F2_D_007183E8[e->unk6];
            }
            if (D_0048BF60.unkC6 & 8) {
                var_a0 = (s16)(s16)(s64)(s32)(0.75f * (f32)var_a0);
            }
            o->unk544 += var_a0;
            var_s2 = 1;
            if (o->unk546 < o->unk544) {
                o->unk544 = o->unk546;
            }
            var_s0 = 1;
            goto block_16;
        }
    } else {
block_16:
        var_v1 = temp_v0 & 0xFFFF;
    }
    if (var_v1 & 0xE) {
        if (var_v1 & 2) {
            var_v0 = o->unkBA4 | 0x20;
            goto block_24;
        }
        if (var_v1 & 4) {
            var_v0 = o->unkBA4 | 8;
            goto block_24;
        }
        var_s2 = 1;
        if (var_v1 & 8) {
            var_v0 = o->unkBA4 | 0x10;
block_24:
            o->unkBA4 = var_v0;
            var_s2 = 1;
        }
        var_s0 |= 2;
    }
    var_v0_2 = var_v1 & 0x20;
    if (var_v1 & 0x10) {
        if (o->unkBA0 & 1) {
            var_s1 = 2;
            var_s2 = 1;
            var_s0 |= 4;
        }
        var_v0_2 = var_v1 & 0x20;
    }
    if ((var_v0_2 != 0) && (o->unkBA0 & 2)) {
        var_s1 |= 4;
        var_s2 = 1;
        var_s0 |= 8;
    }
    if (var_s2 != 0) {
        switch (var_s1) {
        case 1:
            func_0062EBF0(o, 1);
            break;
        case 2:
            func_0062EBF0(o, 2);
            break;
        case 4:
            func_0062EBF0(o, 3);
            break;
        case 7:
            func_0062EBF0(o, 4);
            break;
        case 6:
            func_0062EBF0(o, 5);
            break;
        case 3:
            func_0062EBF0(o, 6);
            break;
        case 5:
            func_0062EBF0(o, 7);
            break;
        case 8:
            func_0062EBF0(o, 8);
            break;
        case 0xF:
            func_0062EBF0(o, 9);
            break;
        }
        if ((func_001AF540(o) == 1) || (func_001AF4D0() == 1)) {
            if (((u16)e->owner - 1) != o->kind) {
                if (var_s1 == 2) {
                    F2_func_0068FCB0(o, 2);
                } else {
                    F2_func_0068FCB0(o, 3);
                }
            }
        }
        func_005860B0(e, var_s0, o);
    }
    return var_s2;
}
#endif

/* o sets down item e, if it is a 0x3201 and there are at most 10; 4 if it did. */
s8 func_00582180(ItemSlot *e, DrawObjFull *o) {
    if (e->unk6 == 0x3201) {
        if ((s8)func_005855A0() > 10) {
            return 0;
        }
        func_005853F0(e->index, o->kind, 3, o->unk38);
        func_00585750(o, e->index, o->unk38);
        return 4;
    }
    return 0;
}

#ifndef VERSION_F2
s8 func_00582210(ItemSlot *e, DrawObjFull *o) {
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0058A4D0(u8 *arg1, u8 *arg2, s32 a2);
u8 func_00585920(u8 room, u16 id);
u8 func_005C14C0(DrawObjFull *o, u16 id);

s8 func_00582210(ItemSlot *e, DrawObjFull *o) {
    u8 frame[0x40];

    if (func_001AF540(o) == 1) {
        if (o->unkBA0 & 0x01000000) {
            return 0;
        }
        switch (e->unk6) {
        case 0x2CF4:
            if ((s8)func_00585920(FIELD(o, u8, 0x1E2), 0x2CF7) > 0) {
                return 0;
            }
            F2_func_0058A4D0((u8 *)e, (u8 *)o, (s32) (frame + 0x30));
            func_00585750(o, e->index, (f32 *)(frame + 0x30));
            return 4;
        case 0x2B02:
            if ((s8)func_00585920(FIELD(o, u8, 0x1E2), 0x2B01) >= 0xA) {
                return 0;
            }
            F2_func_0058A4D0((u8 *)e, (u8 *)o, (s32) (frame + 0x30));
            func_00585750(o, e->index, (f32 *)(frame + 0x30));
            return 4;
        case 0xA0:
            if ((s8)func_00585920(FIELD(o, u8, 0x1E2), 0xA1) >= 0xA) {
                return 0;
            }
            if ((func_001AF4D0() == 1) && (o->isNpc != 0) && !(func_005C14C0(o, 0x1C2) & 0xFF)) {
                return 0;
            }
            F2_func_0058A4D0((u8 *)e, (u8 *)o, (s32) (frame + 0x30));
            func_00585750(o, e->index, (f32 *)(frame + 0x30));
            return 4;
        default:
            return 0;
        }
    } else {
        if ((e->unk6 != 0x2CF4) && (e->unk6 != 0x2B02) && (e->unk6 != 0xA0)) {
            return 0;
        }
        F2_func_0058A4D0((u8 *)e, (u8 *)o, (s32) (frame + 0x30));
        func_00585750(o, e->index, (f32 *)(frame + 0x30));
        return 4;
    }
}
#endif

/* Item i used on o, by its type's flags (4 healing, 8 set down, 0x40 ...): 0 nothing, 1 done, 2
   done and used up. */
#ifndef VERSION_F2
s8 func_00581B30(u8 i, DrawObjFull *o) {
    u32 fl;
    s32 r = 0;
    s8 ret = 0;
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0 || e->unk24 <= 0) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        fl = func_00583DD0(e)->flags;
        switch (fl & 0x4C) {
        case 4:
            r = (s8)func_00581CE0(e, o);
            break;
        case 8:
            r = (s8)func_00582180(e, o);
            break;
        case 0x40:
            r = (s8)func_00582210(e, o);
            break;
        }
        if (e->unk24 > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    e->unk24--;
                }
                ret = 1;
                if (func_001AF540(o) == 1) {
                    func_0034B330(e->unk6);
                }
                if (e->unk24 <= 0 && (fl & 0x40000)) {
                    func_005815C0(i);
                    ret = 2;
                }
            }
        }
        if ((s8)r == 3) {
            ret = 3;
        }
        if ((s8)r == 4) {
            ret = 2;
        }
    }
    return ret;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00581B30(u8 slot, DrawObjFull *obj) {
    ItemSlot *temp_s0;
    s32 temp_v1;
    s64 temp_v1_2;
    s64 var_s1;
    s64 var_s2;
    s64 var_v0;
    s64 var_v1;

    u32 temp_s3;

    temp_s0 = &D_003967D0[slot & 0xFF];
    var_s2 = 0;
    var_s1 = 0;
    if ((temp_s0->active == 0) || (temp_s0->unk24 <= 0)) {
        return 0;
    }
    if (obj != NULL) {
        FIELD(obj, u16, 0xCBE) = (u16)temp_s0->unk6;
    }
    var_v0 = 0;
    if ((u16)temp_s0->owner != 0) {
        temp_s3 = func_00583DD0(temp_s0)->flags;
        temp_v1 = temp_s3 & 0xC;
        switch (temp_v1) {
        case 4:
            var_s2 = (s8)(func_00581CE0(temp_s0, obj));
            break;
        case 8:
            var_s2 = (s8)(func_00582210(temp_s0, obj));
            break;
        }
        var_v1 = (s64)var_s2 << 0x38;
        if (temp_s0->unk24 > 0) {
            if (var_s2 != 0) {
                if ((s8)var_s2 == 1) {
                    temp_s0->unk24--;
                }
                var_s1 = 1;
                if (func_001AF540(obj) == 1) {
                    func_0034B330((s32)temp_s0->unk6);
                }
                if ((temp_s0->unk24 <= 0) && (temp_s3 & 0x40000)) {
                    func_005815C0(slot);
                    var_s1 = 2;
                }
            }
            var_v1 = (s64)var_s2 << 0x38;
        }
        temp_v1_2 = var_v1 >> 0x38;
        if (temp_v1_2 == 3) {
            var_s1 = (s8)(3);
        }
        if (temp_v1_2 == 4) {
            var_s1 = 2;
        }
        var_v0 = var_s1;
    }
    return (s8)var_v0;
}
#endif

/* Whether each kind of item can be used now. */
s8 func_00582320(ItemSlot *e) {
    return 1;
}

s8 func_00582330(ItemSlot *e) {
    return 1;
}

s8 func_00582340(ItemSlot *e F2_ARG(DrawObjFull *o)) {
    if (e->unk6 == 0x3201) {
        if ((s8)func_005855A0() > 10) {
            return 0;
        }
    }
    return 1;
}

s8 func_00582390(ItemSlot *e) {
    return 1;
}

s32 func_00582220(u8 i, DrawObjFull *o) {
    s32 r = 0;
    ItemSlot *e = &D_003967D0[i];
    u32 fl;

    if (e->active == 0 || e->unk24 <= 0) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        fl = func_00583DD0(e)->flags;
        if (fl & 4) {
            r = (s8)func_00582320(e);
        } else if (fl & 1) {
            r = (s8)func_00582330(e);
        } else if (fl & 8) {
            r = (s8)func_00582340(e F2_ARG(o));
        } else if (fl & 0x40) {
            r = (s8)func_00582390(e);
        }
    }
    return r;
}

/* The menu's message: s for t frames. */
void func_006B98C0(char *s, s32 t) {
    SCR.msgTimer = t >> D_00306590.unkC;
    memcpy(SCR.msg, s, 0x80);
    SCR.msg[0x7F] = 0;
}

/* Item s's description. */
char *func_006AEF10(ItemSlot *s) {
    extern MenuItem D_007205E0;

    func_006ADE30(s, &D_007205E0);
    return D_007205E0.desc;
}

/* "(The item) was used." */
char *func_006B59B0(void) {
    extern char D_007204E0[0x100];
    extern char D_0070DDD0[];       /* with its name */
    extern char D_0070DDE8[];       /* without */

    if (MW->used != NULL) {
        sprintf(D_007204E0, D_0070DDD0, MW->used->name);
    } else {
        strcpy(D_007204E0, D_0070DDE8);
    }
    MW->textDelay = 0;
    return D_007204E0;
}

/* Why item i did nothing. */
#ifndef VERSION_F2
char *func_005C1150(u8 i) {
    extern char D_0070E550[0x100];

    strcpy(D_0070E550, func_001C00E0(0));
    switch (D_003967D0[i].unk6) {
    case 0x3201:
        strcpy(D_0070E550, func_001C00E0(1));
        break;
    }
    return D_0070E550;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_003967D6[][0x1E];
extern char D_0070E550[0x100];

char *func_005C1150(u8 i) {
    strcpy(D_0070E550, F2_func_001C16E0(0));
    switch ((*D_003967D6[i & 0xFF])) {
    case 0x2B02:
    case 0x3201:
    case 0x2CF4:
        strcpy(D_0070E550, F2_func_001C16E0(1));
        break;
    }
    return (char *)D_0070E550;
}
#endif

/* o uses item i on to; with the message. As func_00581B30. */
#ifndef VERSION_F2
s8 func_005C1270(u8 i, DrawObjFull *o, DrawObjFull *to, s32 a) {
    s8 r = func_00581B30(i, to);

    o->unkC82 = i;
    o->unkC7F = i;
    o->unkD92 |= 0x10;
    o->unkDA2 = to->kind;
    func_00631760(o, 1, 2);
    switch (r) {
    case 0:
        D_0023BE94 = func_005C1150(i);
        D_0023BE90 = 120;
        func_006B98C0(D_0023BE94, 120);
        break;
    case 1:
        if (ACT[8 + ACT[1]] != 7) {
            D_0023BE94 = func_006B59B0();
            D_0023BE90 = 120;
            func_006B98C0(D_0023BE94, 120);
        }
        break;
    case 2:
        if (ACT[8 + ACT[1]] != 7) {
            D_0023BE94 = func_006B59B0();
            D_0023BE90 = 120;
            func_006B98C0(D_0023BE94, 120);
        }
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389741;
extern u8 D_00389748[];

s8 func_005C1270(u8 i, DrawObjFull *o, DrawObjFull *to, s32 a) {
    s64 temp_s0;
    s8 temp_v0;

    u16 temp_v1_2;

    temp_v0 = func_00581B30(i, to);
    o->unkC82 = i;
    o->unkC7F = i;
    temp_s0 = (s8)(temp_v0);
    o->unkD92 |= 0x10;
    o->unkDA2 = to->kind;
    func_00631760(o, 1, 2);
    switch (((s8)(temp_s0))) {
    case 0:
        temp_v1_2 = *D_003967D6[i & 0xFF];
        if (temp_v1_2 == 0x2CF4 || temp_v1_2 == 0x2B02 || temp_v1_2 == 0x3201) {
            o->unkD92 &= 0xFFEF;
        }
        D_0023BE94 = func_005C1150(i);
        D_0023BE90 = 0x78;
        func_006B98C0(D_0023BE94, 0x78);
        break;
    case 1:
        if (D_00389748[D_00389741] != 7) {
            D_0023BE94 = func_006B59B0();
            D_0023BE90 = 0x78;
            func_006B98C0(D_0023BE94, 0x78);
        }
        break;
    case 2:
        if (D_00389748[D_00389741] != 7) {
            D_0023BE94 = func_006B59B0();
            D_0023BE90 = 0x78;
            func_006B98C0(D_0023BE94, 0x78);
        }
        break;
    }
    return (s8)temp_s0;
}
#endif

/* The player nearest to o within range (and test); NULL if none. */
DrawObjFull *func_00634F10(DrawObjFull *o, s32 test, f32 range) {
    DrawObjFull *best = NULL;
    DrawObjFull *p;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        p = &D_00476DD0[i];
        if (o->kind != p->kind) {
            p = func_00634C30(o, p, &range, test);
            if (p != NULL) {
                best = p;
            }
        }
    }
    return best;
}

/* Taking drugs of the two special kinds: their own motions. */
void func_005F5480(DrawObjFull *o, u8 i) {
    o->act[0] = 1;
    o->act[1] = 0xB6;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    func_0064C620(o, 1);
}

void func_005F54D0(DrawObjFull *o, u8 i) {
    o->act[0] = 1;
    o->act[1] = 0xB8;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    func_0064C620(o, 1);
}

/* o starts the motion item i needs; 0 if it needs none. */
#ifndef VERSION_F2
s32 func_00619760(DrawObjFull *o, u8 i) {
    switch (D_003967D0[i].unk6) {
    case 0x193:
        func_005F5480(o, i);
        break;
    case 0x3201:
        func_005F54D0(o, i);
        break;
    default:
        return 0;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00389664;
extern u8 D_00389695[];

s32 func_00619760(DrawObjFull *o, u8 i) {
    switch ((*D_003967D6[i & 0xFF])) {
    case 0x193:
        func_005F5480(o, i);
        return 1;
    case 0xA0:
        if (func_001AF540(o) == 1) {
            *D_00389695 = 1;
            D_00389664 += 1;
        case 0x2B02:
        case 0x2CF4:;
        }
    case 0x3201:
        func_005F54D0(o, i);
        return 1;
    default:
        return 0;
    }
}
#endif

/* o turns with the stick; it snaps to the stick's heading when near. */
s32 func_0061AE30(DrawObjFull *o) {
    if (o->ctrl.cur & 8) {
        o->unk92 -= 0x800;
    }
    if (o->ctrl.cur & 4) {
        o->unk92 += 0x800;
    }
    if (func_00191A70((f32)(o->unkBCE - o->unk92)) < 2048.0f) {
        o->unk92 = o->unkBCE;
    }
    return 0;
}

/* The map closes when the menu does. */
void func_005C4260(void) {
    D_0048BF7E[0] = 0;
    func_006AE930();
}

/* Item i leaves o's hands (a 0: o must be us, 1: must not be); -1 if it can't. */
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i) {
    if (o->type != 1) {
        switch (a) {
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
    }
    func_00581320(i);
    if (a == 1) {
        return 1;
    }
    o->unkD92 |= 0x800;
    o->unkDA2 = i;
    return 1;
}

/* Whether o can't hold item i. */
u8 func_005C11E0(DrawObjFull *o, u8 i) {
    return func_00583EA0(i, 1) == 0;
}

/* Action 0: nothing. */
s32 func_005C2370(DrawObjFull *o, u8 *slot) {
    return 1;
}

/* Action 1: takes the item in hand. */
s32 func_005C2380(DrawObjFull *o, u8 *slot) {
    if (func_005C0F30(o, 1) != 0) {
        return 1;
    }
    switch (func_005C11E0(o, *slot)) {
    case 0:
        if (!(o->unkBA0 & GAME(0x1B8, 0x168)) && o->act[1] != 0x2F) {
            o->unkC7F = *slot;
            o->unkD92 |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            if (o->unkC7C != o->unkC7F) {
                func_001B6E80(6, 0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
    return 1;
}

/* Action 2: uses the item, on itself or (ACT[2] 1) on the player in front. */
s32 func_005C2470(DrawObjFull *o, u8 *slot) {
    DrawObjFull *to = o;
    s16 ang[4];

    if (func_00583EA0(*slot, 4) == 0) {
        ACT[5] = 1;
    }
    if (o->unkBA0 & GAME(0x18, 0x8)) {
        if (ACT[5] != 0 || ACT[2] != 0) {
            return 1;
        }
    }
    switch (ACT[5]) {
    case 0:
        switch (ACT[2]) {
        case 1:
            if (func_005C0F30(o, 9) != 0) {
                return 1;
            }
            o->unkC7F = *slot;
            o->act[0] = 1;
            o->act[1] = 0x21;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            to = func_00634F10(o, 2, 100.0f);
            if (to != NULL) {
                func_00346DE0(o, to, ang);
                o->unkC = D_00306590.unkC ? 5 : 10;
                o->unkC4E = (s16)((u16)ang[1] - (u16)o->unk92) / o->unkC;
            } else {
                o->unkC4E = 0;
                o->unkC = 0;
                return 1;
            }
        case 0:
            switch (func_005C1270(*slot, o, to, 1)) {
            case 0:
                break;
            case 1:
                if (func_001AF540(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            case 2:
                *slot = 0;
                func_005C15E0(o);
                if (func_001AF540(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            }
            return 1;
        }
        break;
    case 1:
        o->unkC82 = *slot;
        o->unkC7F = *slot;
        if (func_00582220(o->unkC7F, o) != 0) {
            if (func_005C0E20(o) != 0) {
                return 1;
            }
            if (func_00619760(o, o->unkC7F) != 0) {
                if (func_001AF540(o) == 1) {
                    func_005C4260();
                }
            }
        }
        switch (func_005C1270(*slot, o, o, 1)) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            *slot = 0;
            func_005C15E0(o);
            break;
        }
        return 1;
    }
    return 0;
}

/* Action 3: takes the item in hand, then works on it (action 0x3E). */
#ifndef VERSION_F2
s32 func_005C2780(DrawObjFull *o, u8 *slot) {
    if (func_005C0F30(o, 3) != 0) {
        ACT[5] = 0xFF;
    }
    switch (ACT[5]) {
    case 0:
        if (func_005561A0(o, *slot) == 0) {
            return 1;
        }
        if (o->unkC7C != *slot) {
            o->unkC7F = *slot;
            ACT[5]++;
            o->unkD92 |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            o->unk54F = 0x17;
        } else {
            ACT[5] = 2;
            o->unk54F = 0x1C;
            o->act[0] = 1;
            o->act[1] = 0x3E;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
        }
        break;
    case 1:
        if (o->unk54F != 0x17) {
            ACT[5]++;
            o->act[0] = 1;
            o->act[1] = 0x3E;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
        }
        break;
    case 2:
        if (o->unk54F != 0x1C) {
            ACT[5] = 0xFF;
        }
        break;
    case 0xFF:
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389745;

s32 func_005C2780(DrawObjFull *o, u8 *slot) {
    u8 temp_v1;

    if (func_005C0F30(o, 3) != 0) {
        D_00389745 = 0xFF;
    }
    switch (D_00389745) {
    case 0:
        if (func_005561A0(o, (s32) *slot) == 0) {
            return 1;
        }
        temp_v1 = *slot;
        if (o->unkC7C != temp_v1) {
            o->unkC7F = temp_v1;
            D_00389745 += 1;
            o->unkD92 |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = 0x3E;
            func_0064C620(o, 1);
            o->unk54F = 0x17;
        } else {
            D_00389745 = 2;
            o->unk54F = 0x1C;
            o->act[0] = 1;
            o->act[1] = 0x3E;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
        }
    default:
        return 0;
    case 1:
        if (o->unk54F != 0x17) {
            D_00389745 += 1;
        }
        return 0;
    case 2:
        if (o->unk54F != 0x1C) {
            D_00389745 = 0xFF;
        }
        return 0;
    case 0xFF:
        return 1;
    }
}
#endif

/* Which kind of thing item *x is to a combination: 1 a weapon, 3 and 4 two that hold another's
   rounds, 5 rounds; 0 none. */
#define COMBINE_KIND(k, x) \
    k = func_00583E30(x)->unk10[0] == 2 || func_00583E30(x)->unk10[0] == 6; \
    k = func_00583EA0(x, 2) ? 5 : k; \
    k = func_00583EA0(x, 0x400) ? 3 : k; \
    k = func_00583EA0(x, 0x800) ? 4 : k; \
    k = D_003967D0[x].unk6 == 0x138 ? 5 : k;

#define SWAP(a, b) { u8 t = *(a); *(a) = *(b); *(b) = t; }

/* How o loads one of items *a and *b with the other (swapped to have the one loaded first ...):
   0 not a loading, 0xFF it can't, else the motion (1-9, 0xA, 0xB). */
u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b);
#ifdef NON_MATCHING   /* register allocation only (r, ka and the rest rotate s0-s2) */
#ifndef VERSION_F2
u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b) {
    u8 na;
    u8 nb;
    u8 ka;
    u8 kb;
    u8 k;
    u8 wa;
    u8 wb;
    u32 fl;
    u8 r = 0;

    if (*a == 0xFF || *b == 0xFF) {
        return 0;
    }
    COMBINE_KIND(k, *a)
    ka = k;
    COMBINE_KIND(k, *b)
    kb = k;
    nb = D_003967D0[*b].unk24;
    na = D_003967D0[*a].unk24;
    if (ka == 0) {
        return 0;
    }
    if (func_005C0F30(o, 3) != 0) {
        return 0xFF;
    }
    switch (ka) {
    case 1:
        switch (kb) {
        case 1:
            return 0;
        case 3:
            r = na < nb ? 1 : 0xFF;
            break;
        case 4:
            r = na < nb ? 3 : 0xFF;
            break;
        case 5:
            r = na < func_00583E30(*a)->max ? (nb ? 5 : 0xFF) : 0xFF;
            break;
        }
        break;
    case 3:
        switch (kb) {
        case 1:
            r = nb < na ? 1 : 0xFF;
            break;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            r = na < func_00583E30(*a)->max ? (nb ? 0xA : 0xFF) : 0xFF;
            break;
        }
        switch (r) {
        case 1:
            SWAP(a, b)
            break;
        }
        break;
    case 4:
        switch (kb) {
        case 1:
            r = nb < na ? 3 : 0xFF;
            break;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            r = na < func_00583E30(*a)->max ? (nb ? 0xB : 0xFF) : 0xFF;
            break;
        }
        switch (r) {
        case 3:
            SWAP(a, b)
            break;
        }
        break;
    case 5:
        switch (kb) {
        case 1:
            r = nb < func_00583E30(*b)->max ? (na ? 5 : 0xFF) : 0xFF;
            break;
        case 3:
            r = nb < func_00583E30(*b)->max ? (na ? 0xA : 0xFF) : 0xFF;
            break;
        case 4:
            r = nb < func_00583E30(*b)->max ? (na ? 0xB : 0xFF) : 0xFF;
            break;
        case 5:
            return 0;
        }
        switch (r) {
        case 5:
        case 0xA:
        case 0xB:
            SWAP(a, b)
            break;
        }
        break;
    }
    wa = func_00584800(D_003967D0[*a].index);
    wb = func_00584800(D_003967D0[*b].index);
    switch (r) {
    case 1:
        if (!(D_006E5940[wa].flags & 0x20)) {
            return 0;
        }
        break;
    case 2:
        if (!(D_006E5940[wb].flags & 0x20)) {
            return 0;
        }
        break;
    case 3:
        if (!(D_006E5940[wa].flags & 0x40)) {
            return 0;
        }
        break;
    case 4:
        if (!(D_006E5940[wb].flags & 0x40)) {
            return 0;
        }
        break;
    case 5:
        fl = D_006E5940[wa].flags;
        k = (fl & 0x20) ? 5 : 0;
        k = (fl & 0x40) ? 6 : k;
        k = (fl & 0x80) ? 7 : k;
        k = (fl & 0x100) ? 8 : k;
        k = (fl & 0x200) ? 9 : k;
        r = k;
        break;
    case 0xA:
        break;
    case 0xB:
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003967D2[][0x3C];
extern s16 D_003967F4[][0x1E];

u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b) {
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_13;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    u32 temp_a0_4;
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_s3;
    u8 temp_s4;
    u8 var_s0;
    u8 var_v0;

    u8 var_v1_2;

    temp_a0 = *a;
    var_s0 = 0;
    if ((temp_a0 == 0xFF) || (*b == 0xFF)) {
        return 0;
    }
    var_v0_2 = func_00583E30(temp_a0)->unk10[0] == 2;
    if (var_v0_2 == 0) {
        var_v0_2 = func_00583E30(*a)->unk10[0] == 6;
    }
    if (func_00583EA0(*a, 2) != 0) {
        var_v0_3 = 5;
    } else {
        var_v0_3 = var_v0_2 & 0xFF & 0xFF;
    }
    if (func_00583EA0(*a, 0x400) != 0) {
        var_v0_4 = 3;
    } else {
        var_v0_4 = var_v0_3 & 0xFF & 0xFF;
    }
    if (func_00583EA0(*a, 0x800) != 0) {
        var_v0_5 = 4;
    } else {
        var_v0_5 = var_v0_4 & 0xFF & 0xFF;
    }
    if (*D_003967D6[*a] == 0x138) {
        var_v0_6 = 5;
    } else {
        var_v0_6 = var_v0_5 & 0xFF & 0xFF;
    }
    var_v0_7 = func_00583E30(*b)->unk10[0] == 2;
    if (var_v0_7 == 0) {
        var_v0_7 = func_00583E30(*b)->unk10[0] == 6;
    }
    if (func_00583EA0(*b, 2) != 0) {
        var_v0_8 = 5;
    } else {
        var_v0_8 = var_v0_7 & 0xFF & 0xFF;
    }
    if (func_00583EA0(*b, 0x400) != 0) {
        var_v0_9 = 3;
    } else {
        var_v0_9 = var_v0_8 & 0xFF & 0xFF;
    }
    if (func_00583EA0(*b, 0x800) != 0) {
        var_v0_10 = 4;
    } else {
        var_v0_10 = var_v0_9 & 0xFF & 0xFF;
    }
    temp_a1 = *b;
    if (*D_003967D6[temp_a1] == 0x138) {
        var_v0_11 = 5;
    } else {
        var_v0_11 = var_v0_10 & 0xFF & 0xFF;
    }
    temp_s1 = var_v0_11 & 0xFF;
    temp_s2 = var_v0_6 & 0xFF & 0xFF;
    temp_s3 = FIELD(D_003967F4[temp_a1], u8, 0);
    temp_s4 = FIELD(D_003967F4[*a], u8, 0);
    if (temp_s2 == 0) {
        return 0;
    }
    if (func_005C0F30(o, 3) != 0) {
        return 0xFF;
    }
    temp_v1 = temp_s1 & 0xFF;
    if (temp_s2 != 5) {
        temp_a0_2 = temp_s1 & 0xFF;
        if (temp_s2 != 4) {
            temp_v1_2 = temp_s1 & 0xFF;
            if (temp_s2 != 3) {
                temp_v0 = temp_s1 & 0xFF;
                if (temp_s2 != 1) {
                    goto block_92;
                }
                switch (temp_v0) {
                case 1:
                    return 0;
                case 3:
                    var_s0 = 1 & 0xFF;
                    goto block_92;
                case 4:
                    var_s0 = 3 & 0xFF;
                    goto block_92;
                case 5:
                    var_s0 = (((temp_s4 & 0xFF) < func_00583E30(*a)->max) ? (temp_s3 == 0) ? 0xFF : 5 : 0xFF) & 0xFF;
                    goto block_92;
                }
            } else {
                switch (temp_v1_2) {
                case 1:
                    var_s0 = 1 & 0xFF;
                default:
                    if ((var_s0 & 0xFF) == 1) {
                        var_v1_2 = *a;
                        *a = *b;
                        goto block_91;
                    }
                    goto block_92;
                case 3:
                    return 0;
                case 4:
                    return 0;
                case 5:
                    return 0;
                }
            }
        } else {
            switch (temp_a0_2) {
            case 1:
                var_s0 = 3 & 0xFF;
            default:
                if ((var_s0 & 0xFF) == 3) {
                    var_v1_2 = *a;
                    *a = *b;
                    goto block_91;
                }
                goto block_92;
            case 3:
                return 0;
            case 4:
                return 0;
            case 5:
                return 0;
            }
        }
    } else {
        switch (temp_v1) {
        case 1:
            var_s0 = (((temp_s3 & 0xFF) < func_00583E30(*b)->max) ? (temp_s4 == 0) ? 0xFF : 5 : 0xFF) & 0xFF;
        default:
            temp_v1_3 = var_s0 & 0xFF;
            if (temp_v1_3 == 0xB || temp_v1_3 == 0xA || temp_v1_3 == 5) {
                var_v1_2 = *a;
                *a = *b;
block_91:
                *b = var_v1_2;
            }
block_92:
            temp_s1_2 = func_00584800(*D_003967D2[*a]) & 0xFF;
            temp_a0_3 = func_00584800(*D_003967D2[*b]) & 0xFF;
            temp_v1_4 = var_s0 & 0xFF;
            if (temp_v1_4 != 0xB) {
                var_v0 = var_s0;
                switch (temp_v1_4) {
                case 1:
                    if (!(D_006E5940[temp_s1_2 & 0xFF].flags & 0x20)) {
                        return 0;
                    }
                    goto block_121;
                case 2:
                    if (!(D_006E5940[temp_a0_3 & 0xFF].flags & 0x20)) {
                        return 0;
                    }
                    goto block_121;
                case 3:
                    if (!(D_006E5940[temp_s1_2 & 0xFF].flags & 0x40)) {
                        return 0;
                    }
                    goto block_121;
                case 4:
                    if (!(D_006E5940[temp_a0_3 & 0xFF].flags & 0x40)) {
                        return 0;
                    }
                    goto block_121;
                case 5:
                    temp_a0_4 = D_006E5940[temp_s1_2 & 0xFF].flags;
                    if (temp_a0_4 & 0x40) {
                        var_v0_12 = 6;
                    } else {
                        var_v0_12 = (!(temp_a0_4 & 0x20) ? 0 : 5) & 0xFF & 0xFF;
                    }
                    if (temp_a0_4 & 0x80) {
                        var_v0_13 = 7;
                    } else {
                        var_v0_13 = var_v0_12 & 0xFF & 0xFF;
                    }
                    if (temp_a0_4 & 0x100) {
                        var_v0_14 = 8;
                    } else {
                        var_v0_14 = var_v0_13 & 0xFF & 0xFF;
                    }
                    if (temp_a0_4 & 0x200) {
                        var_v0_15 = 9;
                    } else {
                        var_v0_15 = var_v0_14 & 0xFF & 0xFF;
                    }
                    var_s0 = var_v0_15 & 0xFF;
                    goto block_121;
                }
            } else {
block_121:
                var_v0 = var_s0;
            case 0xA:
                return var_v0;
            }
            break;
        case 3:
            return 0;
        case 4:
            return 0;
        case 5:
            return 0;
        }
    }
}
#endif
#endif

/* The other item of a combination: slot ACT[2], or (4 on) the first extra one. */
#define OTHER(o) (ACT[2] < 4 ? (o)->unkC84[ACT[2]] : (o)->unkC88[0])

/* If item i is in o's hand, it no longer is. */
#define LETGO(o, i) \
    if ((i) == (o)->unkC7C) { \
        func_00581560((o)->unkC7C); \
        (o)->unkC7C = 0; \
        (o)->unkCA8 = 0; \
    }

/* Action 4: combines the item with the other one picked; a weapon and its rounds with the
   loading's motion (action 0x40, step 1 waits for it). */
#ifndef VERSION_F2
s32 func_005C3150(DrawObjFull *o, u8 *slot) {
    s32 how;
    s32 id;

    switch (ACT[5]) {
    case 0:
        if (o->ctrl.pressed & 0x20) {
            if (o->unkBA0 & GAME(0x80, 0x20)) {
                func_001B6ED0();
                return 1;
            }
            if (ACT[2] < 4) {
                id = (s16)func_00583880(*slot, o->unkC84[ACT[2]]);
                if (id == 0) {
                    func_001B6ED0();
                    return 1;
                }
            } else {
                if (o->unkB98 >= 6) {
                    return 1;
                }
                id = (s16)(u8)(s16)func_00583880(*slot, o->unkC88[0]);
                if (id == 0) {
                    func_001B6ED0();
                    return 1;
                }
            }
            o->unkCAA[0] = *slot;
            if (ACT[2] < 4) {
                o->unkCAA[1] = o->unkC84[ACT[2]];
            } else {
                o->unkCAA[1] = o->unkC88[0];
            }
            how = (u8)func_005C2940(o, &o->unkCAA[0], &o->unkCAA[1]);
            switch ((s16)id) {
            case 7:
            case 8:
            case 0x16:
            case 0x17:
                how = 0;
                break;
            }
            if ((u8)how == 0xFF) {
                func_001B6ED0();
                return 1;
            }
            if (how != 0) {
                o->unkC7F = o->unkCAA[0];
                o->unk54F = 0x1C;
                o->act[0] = 1;
                o->act[1] = 0x40;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->act[3] = how;
                func_0064C620(o, 1);
                ACT[5] = 1;
                o->ctrl.pressed &= ~0x20;
                func_001B6EA0();
                return 0;
            }
            if ((s16)id != 0x17 && (s16)id != 0x16) {
                if (o->unkCAA[0] == o->unkC7C || o->unkCAA[1] == o->unkC7C) {
                    func_00581560(o->unkC7C);
                    o->unkC7C = 0;
                    o->unkCA8 = 0;
                }
            }
            o->unkDA2 = *slot;
            if (ACT[2] < 4) {
                o->unkDA3 = o->unkC84[ACT[2]];
            } else {
                o->unkDA3 = o->unkC88[0];
            }
            switch (func_005823A0(*slot, OTHER(o))) {
            case 0:
                func_001B6ED0();
                break;
            case 1:
                func_001B6E80(5, 0);
                func_006B99B0(o);
                func_001B6EA0();
                break;
            case 2:
                func_001B6E80(5, 0);
                if (*slot == o->unkC7C) {
                    func_00581560(*slot);
                    o->unkC7C = 0;
                    o->unkCA8 = 0;
                }
                *slot = 0;
                func_005C15E0(o);
                func_006B99B0(o);
                func_001B6EA0();
                break;
            case 3:
                func_001B6E80(5, 0);
                if (ACT[2] < 4) {
                    LETGO(o, o->unkC84[ACT[2]])
                    o->unkC84[ACT[2]] = 0;
                } else {
                    LETGO(o, o->unkC88[0])
                    o->unkC88[0] = 0;
                }
                func_005C15E0(o);
                func_006B99B0(o);
                func_001B6EA0();
                break;
            }
        }
        break;
    case 1:
        switch (o->unk54F) {
        case 0x17:
        case 0x1C:
            break;
        default:
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389742;
s32 F2_func_005C8220(DrawObjFull *arg0, u8 *arg1);
u8 func_005C1570(DrawObjFull *obj, u8 slot);

s32 func_005C3150(DrawObjFull *o, u8 *slot) {
    s64 temp_a0;
    s64 var_s0;
    u8 temp_a0_3;
    u8 var_a1;
    u8 var_s1;
    u8 var_v0;

    u8 var_v0_2;

    switch (D_00389745) {
    case 0:
        if (o->ctrl.pressed & 0x20) {
            if (o->unkBA0 & 0x20) {
                func_001B6ED0();
                return 1;
            }
            if ((s32)D_00389742 < 4) {
                var_s0 = (s16)(func_00583880(*slot, o->unkC84[D_00389742]));
                if (var_s0 == 0) {
                    func_001B6ED0();
                    return 1;
                }
                goto block_13;
            }
            if ((s32)o->unkB98 >= 6) {
                return 1;
            }
            var_s0 = (s16)(((s16)func_00583880(*slot, o->unkC88[0]) & 0xFF));
            if (var_s0 == 0) {
                func_001B6ED0();
                return 1;
            }
block_13:
            o->unkCAA[0] = *slot;
            if ((s32)D_00389742 < 4) {
                var_v0 = o->unkC84[D_00389742];
            } else {
                var_v0 = o->unkC88[0];
            }
            o->unkCAA[1] = var_v0;
            var_s1 = func_005C2940(o, o->unkCAA, &o->unkCAA[1]) & 0xFF;
            temp_a0 = (s16)(var_s0);
            if (temp_a0 == 0x19 || temp_a0 == 0x18 || temp_a0 == 0x17 || temp_a0 == 0x16 || temp_a0 == 8 || temp_a0 == 7) {
                var_s1 = 0;
            }
            if ((var_s1 & 0xFF) == 0xFF) {
                func_001B6ED0();
                return 1;
            }
            if (var_s1 != 0) {
                o->unkC7F = o->unkCAA[0];
                o->unk54F = 0x1C;
                o->act[0] = 1;
                o->act[1] = 0x40;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->act[3] = var_s1;
                func_0064C620(o, 1);
                D_00389745 = 1;
                o->ctrl.pressed &= ~0x20;
                func_001B6EA0();
                return 0;
            }
            switch (temp_a0) {
            default:
                if ((o->unkCAA[0] == o->unkC7C) || (o->unkCAA[1] == o->unkC7C)) {
                    func_00581560(o->unkC7C);
                    o->unkC7C = 0;
                    o->unkCA8 = 0;
                }
            case 7:
            case 8:
            case 0x16:
            case 0x17:
            case 0x18:
            case 0x19:
                o->unkDA2 = *slot;
                if ((s32)D_00389742 < 4) {
                    var_v0_2 = o->unkC84[D_00389742];
                } else {
                    var_v0_2 = o->unkC88[0];
                }
                o->unkDA3 = var_v0_2;
                if ((s32)D_00389742 < 4) {
                    var_a1 = o->unkC84[D_00389742];
                } else {
                    var_a1 = o->unkC88[0];
                }
                switch (((s8)(func_005823A0(*slot, var_a1)))) {
                case 0:
                    func_001B6ED0();
                    break;
                case 1:
                    func_001B6E80(5, 0);
                    func_006B99B0(o);
                    func_001B6EA0();
                    break;
                case 2:
                    func_001B6E80(5, 0);
                    temp_a0_3 = *slot;
                    if (temp_a0_3 == o->unkC7C) {
                        func_00581560(temp_a0_3);
                        o->unkC7C = 0;
                        o->unkCA8 = 0;
                    }
                    *slot = 0;
                    func_005C15E0(o);
                    func_006B99B0(o);
                    func_001B6EA0();
                    break;
                case 3:
                    func_001B6E80(5, 0);
                    if ((s32)D_00389742 < 4) {
                        if (o->unkC84[D_00389742] == o->unkC7C) {
                            func_00581560(o->unkC7C);
                            o->unkC7C = 0;
                            o->unkCA8 = 0;
                        }
                        o->unkC84[D_00389742] = 0;
                    } else {
                        if (o->unkC88[0] == o->unkC7C) {
                            func_00581560(o->unkC7C);
                            o->unkC7C = 0;
                            o->unkCA8 = 0;
                        }
                        o->unkC88[0] = 0;
                    }
                    func_005C15E0(o);
                    func_006B99B0(o);
                    func_001B6EA0();
                    break;
                }
                o->unkCA8 = func_005C1240(o);
                return 0;
            case 0x1A:
                F2_func_005C8220(o, &o->unkC84[func_005C1570(o, o->unkCAA[0]) & 0xFF]);
                return 1;
            case 0x1B:
                F2_func_005C8220(o, &o->unkC84[func_005C1570(o, o->unkCAA[1]) & 0xFF]);
                return 1;
            }
        } else {
        default:
            return 0;
        }
        break;
    case 1:
        if ((o->unk54F != 0x1C) && (o->unk54F != 0x17)) {
            return 1;
        }
        return 0;
    }
}
#endif

/* Action 5: looks at the item. */
s32 func_005C35C0(DrawObjFull *o, u8 *slot) {
    D_0023BE94 = func_006AEF10(&D_003967D0[*slot]);
    D_0023BE90 = 120;
    func_006B98C0(D_0023BE94, 120);
    return 1;
}

/* Action 6: holds the item out (action 0x24) for another player to take, until button 0x10 or,
   online, the server says someone did. */
s32 func_005C3610(DrawObjFull *o, u8 *slot) {
    s32 h;

    if (func_005C0F30(o, 6) != 0) {
        return 1;
    }
    switch (ACT[5]) {
    case 0:
        ACT[5] = 2;
        h = o->unkC7C;
        if (h != 0 && (u8)h == *slot) {
            o->unkD92 |= 0x40;
            o->unkC7F = o->unkC7C;
            func_00581560(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        break;
    case 1:
        if (o->unk54F != 0x17) {
            ACT[5]++;
        }
        break;
    case 2:
        ACT[5]++;
        o->unkC7F = *slot;
        o->act[0] = 1;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        func_0064E360(o, 2, *slot);
        if (func_001AF4D0() == 1) {
            func_005810E0(*slot, 0xFF);
        }
        break;
    case 3:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (o->ctrl.pressed & 0x10) {
            func_0064E360(o, 1, o->unkC7F);
            ACT[5]++;
            o->unk12 = 1200;
        }
        if (func_001AF510() == 0) {
            ACT[5] = 5;
        }
        func_0061AE30(o);
        break;
    case 4:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (func_001AF510() == 1) {
            if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
                o->unkB34 = 0;
            }
            switch (o->unkB34) {
            case 1:
                func_005C4EE0(o, 0, o->unkC7F);
                ACT[5]++;
                break;
            case 2:
                ACT[5] = 3;
                break;
            default:
                if (o->unk12 != 0) {
                    --o->unk12;
                }
                if (o->unk12 == 0) {
                    ACT[5] = 3;
                }
                break;
            }
            o->unkB34 = 0;
        }
        break;
    case 5:
        if (o->act[1] != 0x24) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        return 1;
    }
    return 0;
}

/* Action 7: sets the item down (a bag of blood). */
s32 func_005C3900(DrawObjFull *o, u8 *slot) {
    if (func_005C0F30(o, 7) != 0) {
        return 1;
    }
    return func_005C2470(o, slot);
}

s32 func_00584150(DrawObjFull *o, u16 slot);
void func_005843B0(DrawObjFull *o, u16 slot);
void func_005C1430(DrawObjFull *o, u8 slot);
void func_00585370(u8 slot, s32 player, s32 a);
s16 func_00584910(u8 i);

/* o uses one of item id (its first; the others are told). */
void func_00584090(DrawObjFull *o, u16 id);
#ifdef NON_MATCHING   /* func_00585370's slot parameter (a register, an order) */
#ifndef VERSION_F2
void func_00584090(DrawObjFull *o, u16 id) {
    u16 k;
    s32 i;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] != 0 && D_003967D0[o->unkC84[i]].unk6 == id) {
            k = o->unkC84[i];
            if ((s8)func_00584150(o, k) != 0) {
                func_00585370(k, o->kind, 1);
                return;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00584090(DrawObjFull *o, u16 id) {
    s32 temp_v1;

    u16 temp_s0;

    if (o != NULL) {
        temp_v1 = func_005C14C0(o, id) & 0xFF;
        temp_s0 = temp_v1 & 0xFFFF;
        if ((temp_v1 != 0) && ((s8)func_00584150(o, temp_s0) != 0)) {
            func_00585370((u8)temp_s0, (s32)o->kind, 1);
        }
    }
}
#endif
#endif

/* One use of the item in slot: it's gone with the last, or turns into another. 1 when it did. */
#ifndef VERSION_F2
s32 func_00584150(DrawObjFull *o, u16 slot) {
    s32 r = 0;
    ItemSlot *e;

    if (o == NULL) {
        return 0;
    }
    e = &D_003967D0[slot];
    if (e->active == 0) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        func_0034B330(e->unk6);
    }
    if (func_00583DD0(e)->flags & 0x40000) {
        e->unk24--;
        if (e->unk24 <= 0) {
            func_005C1430(o, slot);
            func_005C15E0(o);
            func_005815C0(slot);
        }
        r = 1;
    } else if (func_00583DD0(e)->flags & 0x80000) {
        func_00584740(e, *(s16 *)func_00583DD0(e)->unkA);
        if (e->unk6 == 0x3717) {
            e->unk24 = func_00584910(slot);
        }
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00584150(DrawObjFull *o, u16 slot) {
    ItemSlot *temp_s0;

    s32 var_s1;

    var_s1 = 0;
    if (o == NULL) {
        return 0;
    }
    temp_s0 = &D_003967D0[slot & 0xFFFF];
    if (temp_s0->active == 0) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        func_0034B330((s32)temp_s0->unk6);
    }
    if (func_00583DD0(temp_s0)->flags & 0x80000) {
        if ((temp_s0->unk6 == 0x2971) && (o->unk1E2 != 0x1F)) {
            return 0;
        }
        func_00584740(temp_s0, FIELD(func_00583DD0(temp_s0), s16, 0xA));
        goto block_14;
    }
    if (func_00583DD0(temp_s0)->flags & 0x40000) {
        temp_s0->unk24 -= 1;
        var_s1 = 1;
        if (temp_s0->unk24 <= 0) {
            func_005C1430(o, slot & 0xFF);
            func_005C15E0(o);
            func_005815C0(slot & 0xFF);
block_14:
            var_s1 = 1;
        }
    }
    return var_s1;
}
#endif

/* Item id is taken from o (character 6: her bag's too). */
void func_005842A0(DrawObjFull *o, u16 id);
#ifdef NON_MATCHING   /* func_00585370's slot parameter (a register, an order) */
#ifndef VERSION_F2
void func_005842A0(DrawObjFull *o, u16 id) {
    s32 i;
    ItemSlot *e;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] != 0) {
            e = &D_003967D0[o->unkC84[i]];
            if (e->unk6 == id) {
                func_00585370(e->index, o->kind, 2);
                func_005843B0(o, e->index);
                return;
            }
        }
    }
    if (o->unkB98 == 6) {
        for (i = 1; i < 0x20; i++) {
            if (o->unkC88[i] != 0) {
                e = &D_003967D0[o->unkC88[i]];
                if (e->unk6 == id) {
                    func_00585370(e->index, o->kind, 2);
                    func_005843B0(o, e->index);
                    return;
                }
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005842A0(DrawObjFull *o, u16 id) {
    s32 temp_v1;

    u8 temp_s0;

    if (o != NULL) {
        temp_v1 = func_005C14C0(o, id) & 0xFF;
        if (temp_v1 != 0) {
            temp_s0 = temp_v1 & 0xFFFF;
            func_00585370(temp_s0, (s32)o->kind, 2);
            func_005843B0(o, (u16)temp_s0);
        }
    }
}
#endif
#endif

/* The item in slot is gone. */
#ifndef VERSION_F2
void func_005843B0(DrawObjFull *o, u16 slot) {
    if (o == NULL) {
        return;
    }
    if (func_001AF540(o) == 1) {
        func_0034B330(D_003967D0[slot].unk6);
    }
    func_005C1430(o, slot);
    func_005C15E0(o);
    func_005815C0(slot);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00491188[];
extern u16 F2_D_00491190[][8];

void func_005843B0(DrawObjFull *o, u16 slot) {
    ItemSlot *temp_s2;
    u16 *temp_v1;

    if (o != NULL) {
        temp_s2 = &D_003967D0[slot & 0xFFFF];
        if (temp_s2->active != 0) {
            if (func_001AF540(o) == 1) {
                func_0034B330((s32) temp_s2->unk6);
            }
            if (temp_s2->unk6 == F2_D_00491190[0][0]) {
                temp_v1 = (u16 *)(F2_D_00491188 + (o->kind * 2));
                *temp_v1 += 1;
            }
            func_005C1430(o, slot & 0xFF);
            func_005C15E0(o);
            func_005815C0(slot & 0xFF);
        }
    }
}
#endif

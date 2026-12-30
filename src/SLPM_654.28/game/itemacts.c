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
            func_001B9060(D_006DEC68[D_006E5940[n].vibe]);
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

/* Counts (for the results) what our item e did (did: 1 health, 2 protection, 4 bleeding, 8
   poison) to o. */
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

/* Item e used on o: heals, cures, protects (the type's effects, unkA[0]); 1 if it did
   something. */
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

s8 func_00582210(ItemSlot *e, DrawObjFull *o) {
    return 0;
}

/* Item i used on o, by its type's flags (4 healing, 8 set down, 0x40 ...): 0 nothing, 1 done, 2
   done and used up. */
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

/* Whether each kind of item can be used now. */
s8 func_00582320(ItemSlot *e) {
    return 1;
}

s8 func_00582330(ItemSlot *e) {
    return 1;
}

s8 func_00582340(ItemSlot *e) {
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
            r = (s8)func_00582340(e);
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

/* o uses item i on to; with the message. As func_00581B30. */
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
#endif

/* One use of the item in slot: it's gone with the last, or turns into another. 1 when it did. */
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

/* Item id is taken from o (character 6: her bag's too). */
void func_005842A0(DrawObjFull *o, u16 id);
#ifdef NON_MATCHING   /* func_00585370's slot parameter (a register, an order) */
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
#endif

/* The item in slot is gone. */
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

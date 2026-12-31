#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "mapmenu.h"

/* The pause menu's item page: its cursors, the item actions (use, combine, give ...), drawing. */

extern DrawObjFull D_00476DD0[8];
extern ItemSlot D_003967D0[];
extern u8 D_00389740[0x10];     /* [0] the slot picked, [1] the action's place in the list, [2] the
                                   other slot, [3] (taking) the slot given for it, [4] steps to go,
                                   [5] sub-step, [8..] the action list (func_005C2250) */
extern u8 D_0048BF7D[];         /* our player number */
extern u32 D_0023BE14;          /* players */
extern u16 D_00723EA0[];        /* D_00720BE0.pad */

#define ACT D_00389740
#define ME D_0048BF7D[0]
#define SCR D_00720BE0

void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 sprintf(char *d, const char *f, ...);
s32 strlen(const char *s);
s32 func_001AF510(void);
s32 func_001AF500(void);
s32 func_001AF3C0(s32 i);
s32 func_001AF540(DrawObjFull *o);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B6ED0(void);
void func_001B6EE0(void);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 rgba);
void func_001B43C0(const char *s);
char *func_001C0180(s32 n);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
ItemInfo *func_00583E30(u8 i);
s16 func_00583880(u8 a, u8 b);
s8 func_005823A0(u8 ia, u8 ib);
void func_00581320(u8 i);
s32 func_005C0F30(DrawObjFull *o, u8 what);
void func_005C15E0(DrawObjFull *p);
s32 func_005C1E20(DrawObjFull *o, u8 drop);
void func_005C3950(DrawObjFull *o, s32 a);
void func_00635920(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, s32 kind, u8 item);
s32 func_006AAFC0(s32 id);
void func_006ADE30(ItemSlot *s, MenuItem *e);
void func_006AE930(void);
void func_006B95C0(void);

/* Text: actions' messages, the action names, ... */
char *func_001C0100(s32 i);
char *func_001C0120(s32 i);
char *func_001C0140(s32 i);
char *func_001C0160(s32 i);

/* The message (func_006B5930 draws it) goes. */
void func_006B9910(void) {
    SCR.msgTimer = 0;
    SCR.msg[0] = 0;
}

/* (Nothing.) */
void func_006B9930(DrawObjFull *o, s32 pad, s32 repeat) {
}

typedef s32 (*ItemActFn)(DrawObjFull *o, u8 *slot);

extern u8 D_006D8AB0[][8];      /* the action lists by item kind (ItemInfo.unk10) */
extern ItemActFn D_006D8B30[];  /* the actions */
extern ItemActFn D_006FFEB0[];  /* those on an extra slot's item */

/* Whether kind's action list has act. */
u8 func_005C6120(u8 kind, u8 act) {
    u8 r = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (act == D_006D8AB0[kind][i]) {
            r = 1;
        }
    }
    return r;
}

/* The picked item's action list to ACT[8..]; 0 if it has none. */
s32 func_005C2250(DrawObjFull *o) {
    s8 k = (s8)func_00583E30(o->unkC84[ACT[0]])->unk10[0];
    u32 i;
    u8 *t;

    if (k == -1) {
        return 0;
    }
    t = D_006D8AB0[k];
    for (i = 0; i < 8; i++) {
        ACT[8 + i] = t[i];
    }
    return 1;
}

/* Runs the picked action on the picked item (telling the server what it did); 1 when done. */
u8 func_005C22D0(DrawObjFull *o) {
    u8 *p;
    u8 r;

    if (o->unkC84[ACT[0]] == 0) {
        return 1;
    }
    p = &o->unkC84[ACT[0]];
    r = D_006D8B30[ACT[8 + ACT[1]]](o, p);
    if (o->unkD92 != 0) {
        func_0064C620(o, 7);
        o->unkD92 = 0;
    }
    return r;
}

/* The same for an action (k) on an extra slot. */
u8 func_006B9940(s32 k, DrawObjFull *o, u8 *slot) {
    u8 r = D_006FFEB0[k](o, slot);

    if (o->unkD92 != 0) {
        func_0064C620(o, 7);
        o->unkD92 = 0;
    }
    return r;
}

/* Our own items changed. */
void func_006B99B0(DrawObjFull *o) {
    if (o == &D_00476DD0[ME]) {
        o->unkD92 |= 0x80;
        D_0048BF60.unk9F[1] = 1;
    }
}

typedef struct {
    u32 repeat;
    u8 unk4[0x2C];
} CtrlRepeat;

extern CtrlRepeat D_003064E8[]; /* per pad: Ctrl.repeat (from D_003064D0) */

/* Moves an item cursor (k) with left and right: 0 the slots, 1 the action list, 4 yes/no, 6 the
   other item's slots. */
void func_005C3960(DrawObjFull *o, u8 k) {
    u8 i;
    u32 r;
    s32 old;

    if (func_001AF510() == 1) {
        i = 0;
    } else {
        i = o->kind;
    }
    switch (k) {
    case 0:
        r = D_003064E8[i].repeat;
        switch ((r | ((r & 0xF0000) >> 16)) & 0xF) {
        case 1:
            if (ACT[0] > 0) {
                ACT[0]--;
                func_001B6EC0();
            }
            break;
        case 2:
            if (ACT[0] < 3) {
                ACT[0]++;
                func_001B6EC0();
            }
            break;
        }
        break;
    case 1:
        old = ACT[1];
        r = D_003064E8[i].repeat;
        switch ((r | ((r & 0xF0000) >> 16)) & 0xF) {
        case 1:
            ACT[1] = old - (old > 0);
            break;
        case 2:
            ACT[1] += (u8)(old >= 7 ? 0 : ACT[9 + old] != 0);
            break;
        }
        if (old != ACT[1]) {
            func_001B6EC0();
        }
        break;
    case 4:
        old = ACT[2];
        r = D_003064E8[i].repeat;
        switch ((r | ((r & 0xF0000) >> 16)) & 0xF) {
        case 1:
            ACT[2] = old - (old > 0);
            break;
        case 2:
            ACT[2] = old + (old < 1);
            break;
        }
        if (old != ACT[2]) {
            func_001B6EC0();
        }
        break;
    case 6:
        r = D_003064E8[i].repeat;
        switch ((r | ((r & 0xF0000) >> 16)) & 0xF) {
        case 1:
            if (ACT[2] > 0) {
                ACT[2]--;
                func_001B6EC0();
            }
            break;
        case 2:
            if (ACT[2] < 3) {
                ACT[2]++;
                func_001B6EC0();
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
        break;
    }
}

/* Moves *sel on a grid two wide (max slots) as the pad says; 1 if it moved. */
s32 func_006AF0C0(MapScreen *m, u8 *sel, s32 max) {
    u16 r = m->repeat;

    if ((r & 1) && *sel - 2 >= 0) {
        *sel = *sel - 2;
        goto moved;
    }
    if ((r & 2) && *sel + 2 < max) {
        *sel = *sel + 2;
        goto moved;
    }
    if ((r & 8) && *sel < max - 1) {
        *sel = *sel + 1;
        goto moved;
    }
    if ((r & 4) && *sel > 0) {
        *sel = *sel - 1;
        goto moved;
    }
    return 0;
moved:
    return 1;
}

/* The same, but two-slot items (flag 0x80) take a row of their own; with the sound. */
void func_006AF180(MapScreen *m, s32 max, u8 *sel);
#ifdef NON_MATCHING   /* address sums and the shared k-- come out differently */
void func_006AF180(MapScreen *m, s32 max, u8 *sel) {
    s32 k;
    s32 i = 0;
    u8 *p;
    MenuWork *w;
    u8 old = *sel;
    s32 n = 0;

    w = MW;
    k = old;
    p = &w->player;
    for (; i < k; i++) {
        if (w->items[*p][i].flags & 0x80) {
            n += 2;
        } else {
            n++;
        }
    }
    switch (m->repeat & 0xF) {
    case 1:
        if (k >= 2) {
            if (w->items[*p][k].flags & 0x80) {
                k--;
            } else {
                k--;
                if (!(w->items[*p][k].flags & 0x80) && k > 0) {
                    k--;
                }
            }
        }
        break;
    case 2:
        if (n + 2 < max && k != max - 1) {
            if (w->items[*p][k].flags & 0x80) {
                k++;
            } else {
                k++;
                if (!(w->items[*p][k].flags & 0x80) && k < max - 1) {
                    k++;
                }
            }
        }
        break;
    case 8:
        if (!(w->items[*p][k].flags & 0x80) && n % 2 == 0) {
            k++;
        }
        break;
    case 4:
        if (!(w->items[*p][k].flags & 0x80) && n % 2 != 0) {
            k--;
        }
        break;
    }
    if (k != old) {
        *sel = k;
        func_001B6EC0();
    }
}
#endif

/* How many choices list i of D_006FFC30 has. */
extern s16 D_006FFC30[][5];

s32 func_006AF450(s32 i) {
    s16 *p = D_006FFC30[i];
    s32 n = 0;
    s32 k;

    for (k = 1; k < 5; k++, p++) {
        if (*p != -1) {
            n++;
        }
    }
    return n;
}

/* Shows the extra slots, or the four. */
void func_006AF4A0(void) {
    IM.where = 0;
    IM.extraPage = 1;
}

void func_006AF4C0(void) {
    IM.extraPage = 0;
}

/* Back to the first slot of whoever's items are shown. */
void func_006B1C60(void) {
    ACT[0] = 0;
    SCR.cursor = 0;
    IM.curShown = 1;
    IM.cur2Shown = 0;
    IM.cur.idx = 0;
    IM.cur2.idx = 0;
    IM.listShown = 0;
    SCR.unk0[2] = 0;
    func_001B6EC0();
}

/* The cursor goes back to us when its player isn't shown any more. */
void func_006AD910(void);
#ifdef NON_MATCHING   /* register order of the loop's two loads */
void func_006AD910(void) {
    s32 i;
    u8 *p;
    MenuWork *w = MW;
    u8 me = ME;

    p = &w->player;

    if (*p != me) {
        for (i = 0; i < 4; i++) {
            if (*p == w->shown[i]) {
                return;
            }
        }
        *p = me;
    }
}
#endif

/* The next (pad 8) or previous player shown, or -1. */
s32 func_006B3200(u16 pad) {
    s32 i;
    s32 at = 0;
    MenuWork *w = MW;
    s32 k;
    u8 *p = &w->player;

    for (; at < 4; at++) {
        if (w->shown[at] == *p) {
            break;
        }
    }
    k = at;
    if (pad & 8) {
        for (i = 0; i < 4; i++) {
            k = (k + 1) & 3;
            if (k == at) {
                break;
            }
            if (w->shown[k] != 0xFF) {
                return w->shown[k];
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            k = (k - 1) & 3;
            if (k == at) {
                break;
            }
            if (w->shown[k] != 0xFF) {
                return w->shown[k];
            }
        }
    }
    return -1;
}

/* The item under the cursor isn't the one with these any more. */
s32 func_006B1CB0(s32 flags, s32 index, s32 id) {
    MenuItem *e = IM.item;

    if (e->flags != flags) {
        return 1;
    }
    if (e->id != id) {
        return 1;
    }
    return e->index != index;
}

/* Item i's action list (of the slots, or with extra the extra ones); 0 for none. */
#ifndef VERSION_F2
s32 func_006AEE70(s32 i, s32 extra) {
    MenuItem *e;
    s32 r;

    if (extra == 0) {
        e = &MW->items[MW->player][i];
    } else {
        e = &MW->extra[i];
    }
    if (e->flags == 0) {
        r = 0;
    } else {
        r = (s8)func_00583E30(e->index)->unk10[0];
    }
    SCR.action = r;
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00723F98;

s32 func_006AEE70(s32 i, s32 extra) {
    s32 temp_a0;
    s8 var_v0;
    u8 temp_v1;

    u8 *var_a1;

    if (extra == 0) {
        var_a1 = D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (i * 0x98) + 0x20;
    } else {
        var_a1 = D_0023BFBC + (i * 0x98) + 0x1D38;
    }
    if (FIELD(var_a1, u8, 0) == 0) {
        var_v0 = 0;
    } else {
        temp_a0 = FIELD(var_a1, s32, 0x48);
        if (((temp_a0 & 2) || (temp_a0 & 0x400) || (temp_a0 & 0x800)) && ((temp_v1 = D_00476DD0[D_0048BF60.unk1D].unk54F, (temp_v1 == 0x17)) || (temp_v1 == 0x1C))) {
            var_v0 = 0;
        } else {
            var_v0 = func_00583E30(FIELD(var_a1, u8, 1))->unk10[0];
        }
    }
    D_00723F98 = (u8)var_v0;
    return (s32)var_v0;
}
#endif

/* Refreshes player's items on the menu (and ours, the extra ones). */
#ifdef NON_MATCHING
static void menuSlot(u8 slot, MenuItem *e) {
    if (slot != 0) {
        func_006ADE30(&D_003967D0[slot], e);
    } else {
        memset(e, 0, sizeof(MenuItem));
    }
}
#endif
extern u8 D_0048AC10[];

void func_006AE0F0(s32 player);
#ifdef NON_MATCHING   /* first draft (the original repeats menuSlot inline) */
#ifndef VERSION_F2
void func_006AE0F0(s32 player) {
    DrawObjFull *o = &D_00476DD0[player];
    MenuItem *e = MW->items[player];
    u8 *s;
    s32 i;

    if (IM.dropped[player] == 1) {
        s = &D_0048AC10[player * 8 + 0x11D2];
    } else {
        s = o->unkC84;
    }
    if (player != ME && o->unkB98 == 6 && IM.dropped[player] != 1) {
        for (i = 0; i < 4; i++) {
            menuSlot(*s++, e++);
        }
        s = &o->unkC88[1];
        for (; i < MW->slots[player]; i++) {
            menuSlot(*s++, e++);
        }
        return;
    }
    for (i = 0; i < MW->slots[player]; i++) {
        menuSlot(*s++, e++);
    }
    if (player == ME) {
        for (i = 0; i < 0x20; i++) {
            menuSlot(o->unkC88[i], &MW->extra[i]);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00720BD5[];

void func_006AE0F0(s32 player) {
    DrawObjFull *temp_s0;
    MenuItem *var_s4;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_s2_2;
    u8 *var_s0;
    u8 *var_s1;
    u8 *var_s2_3;
    u8 *var_s3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a4;

    temp_s0 = &D_00476DD0[player];
    temp_a4 = D_00720BD5[player];
    var_s4 = (MenuItem *)(D_0023BFBC + (player * 0x720) + 0x20);
    if (temp_a4 == 1) {
        var_s3 = (u8 *)(u8 *)&D_0048AC10 + (player * 8) + 0x12D6;
    } else {
        var_s3 = temp_s0->unkC84;
    }
    var_s2 = 0;
    if (player != D_0048BF60.unk1D) {
        if (temp_s0->unkB98 == 6) {
            var_s2_2 = 0;
            if (temp_a4 != 1) {
                do {
                    temp_a0 = *var_s3;
                    if (temp_a0 != 0) {
                        func_006ADE30(&D_003967D0[temp_a0], var_s4);
                    } else {
                        memset(var_s4, 0, 0x98U);
                    }
                    var_s2_2 += 1;
                    var_s3 += 1;
                    var_s4 = (MenuItem *)((u8 *)var_s4 + 0x98);
                } while (var_s2_2 < 4);
                var_s0 = &temp_s0->unkC88[1];
                while (var_s2_2 < (s32) FIELD(&D_0023BFBC[player], u8, 0x3109)) {
                    temp_a0_2 = *var_s0;
                    if (temp_a0_2 != 0) {
                        func_006ADE30(&D_003967D0[temp_a0_2], var_s4);
                    } else {
                        memset(var_s4, 0, 0x98U);
                    }
                    var_s0 += 1;
                    var_s4 = (MenuItem *)((u8 *)var_s4 + 0x98);
                    var_s2_2 += 1;
                }
                return;
            }
        }
        var_s2 = 0;
        goto block_18;
    }
block_18:
    while (var_s2 < (s32) FIELD(&D_0023BFBC[player], u8, 0x3109)) {
        temp_a0_3 = *var_s3;
        if (temp_a0_3 != 0) {
            func_006ADE30(&D_003967D0[temp_a0_3], var_s4);
        } else {
            memset(var_s4, 0, 0x98U);
        }
        var_s3 += 1;
        var_s4 = (MenuItem *)((u8 *)var_s4 + 0x98);
        var_s2 += 1;
    }
    if (player == D_0048BF60.unk1D) {
        var_s1 = temp_s0->unkC88;
        var_s2_3 = D_0023BFBC + 0x1D38;
        var_s0_2 = 0;
        do {
            temp_a0_4 = *var_s1;
            if (temp_a0_4 != 0) {
                func_006ADE30(&D_003967D0[temp_a0_4], (MenuItem *) var_s2_3);
            } else {
                memset(var_s2_3, 0, 0x98U);
            }
            var_s0_2 += 1;
            var_s1 += 1;
            var_s2_3 += 0x98;
        } while (var_s0_2 < 0x20);
    }
}
#endif
#endif

extern s16 D_006FFC80[4][2];    /* where each player's slots are, by their place on the menu */

/* Puts a cursor (second: the other item's) on slot idx of player: which 0 the slots, 1 the
   special extra slot, 2 the extra slots. */
void func_006AEA40(s32 idx, u8 *out, s32 player, s32 which, s32 second);
#ifdef NON_MATCHING   /* first draft */
void func_006AEA40(s32 idx, u8 *out, s32 player, s32 which, s32 second) {
    MenuItem *e;
    s16 row = 0;
    s16 x0;
    s16 x;
    s16 y;
    s32 n;
    s32 k;
    u32 i;

    if (player != ME) {
        for (i = 0; i < D_0023BE14; i++) {
            if (i == ME) {
                continue;
            }
            if (func_001AF3C0(i) == 1 && D_00306590.unk1C == D_00476DD0[i].unk1E2) {
                row++;
            }
            if (i == player) {
                break;
            }
        }
    }
    idx &= 0xFF;
    if (which == 0 && idx < 4) {
        e = MW->items[player];
        x0 = D_006FFC80[row][0] - 2;
        y = D_006FFC80[row][1] + 0x30;
    } else {
        e = which == 0 ? MW->items[player] : which == 1 ? MW->extra : &MW->extra[1];
        x0 = D_006FFC80[0][0] - 2;
        y = D_006FFC80[0][1] + 0x30;
    }
    x = x0;
    if (which == 1 || (which == 0 && idx >= 4)) {
        x += 0x34;
        y += (MW->slots[player] >> 1) * 0x34 + 4;
    } else {
        n = 0;
        for (k = 0; k < idx; k++, e++) {
            if (e->flags & 0x80) {
                y += 0x34;
                x = x0;
                n += 2;
            } else {
                if (n % 2 == 0) {
                    x += 0x34;
                } else {
                    y += 0x34;
                    x = x0;
                }
                n++;
            }
        }
    }
    if (second == 0) {
        IM.cur.idx = idx;
        IM.cur.wide = (e->flags & 0x80) != 0;
        IM.cur.x = x;
        IM.cur.y = y;
    } else {
        IM.cur2.idx = idx;
        IM.cur2.wide = (e->flags & 0x80) != 0;
        IM.cur2.x = x;
        IM.cur2.y = y;
        IM.cur2Shown = 1;
    }
    *out = idx;
}
#endif

extern s32 D_006FFCE0[];        /* by character: its voice for asking */
void func_001B88D0(DrawObjFull *o, s32 a, s32 id);

/* o asks aloud for an item. */
#ifndef VERSION_F2
void func_006ACE50(DrawObjFull *o) {
    func_001B88D0(o, 0, D_006FFCE0[o->unkB98]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006ACE50(DrawObjFull *o) {
    if ((o->unkBB4 == 0) || ((o->unkBB4 & 0xFFFF) == 0x5B)) {
        func_001B88D0(o, 0, D_006FFCE0[o->unkB98]);
        return;
    }
    func_001B88D0(o, 0, 0xBD);
}
#endif

extern char D_00720890[];       /* the message */
extern char D_0070DC78[];       /* its format: a name, the text */

/* Shows that we asked o for an item (0), or something of it (1). */
void func_006AD3A0(DrawObjFull *o, u8 what);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006AD3A0(DrawObjFull *o, u8 what) {
    char name[0x40];
    s32 k;

    if (o->unkBB4 == 0) {
        strcpy(name, func_001C0160(o->unkB98));
    } else {
        k = func_006AAFC0(o->unkBB4 - 1);
        if (k >= 0) {
            strcpy(name, func_001C0180(k));
        } else {
            name[0] = 0;
        }
    }
    sprintf(D_00720890, D_0070DC78, name, func_001C0100(what == 0 ? 0x13 : 0x16));
    func_001B3720(7, (0x280 - (s32)(strlen(D_00720890) * 10)) / 2, 0x17C, 0x5A, 0x14,
                  (u8 *)D_00720890);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00755098[];
extern u8 F2_D_007550A0[];
s32 F2_func_001B6150(char *s);
void F2_func_006BC7B0(u8 *arg0, s8 *arg1, s8 *arg2);

void func_006AD3A0(DrawObjFull *o, u8 what) {
    u8 frame[0xE0];
    s32 temp_v0_2;
    s32 temp_v0_3;

    u16 temp_v0;

    temp_v0 = o->unkBB4;
    if (temp_v0 == 0) {
        strcpy((char *)(frame + 0xC0), F2_func_001C17D0((s32)o->unkB98));
    } else {
        temp_v0_2 = func_006AAFC0(temp_v0 - 1);
        if (temp_v0_2 >= 0) {
            strcpy((char *)(frame + 0xC0), F2_func_001C1800(temp_v0_2));
        } else {
            FIELD(frame, s8, 0xC0) = 0;
        }
    }
    if (!(what & 0xFF)) {
        strcpy((char *)(frame + 0x40), F2_func_001C1710(0x13));
    } else {
        strcpy((char *)(frame + 0x40), F2_func_001C1710(0x16));
    }
    F2_func_006BC7B0((frame + 0x40), (s8 *)(frame + 0x20), (s8 *) F2_D_00755098);
    sprintf((char *)D_00720890, (const char *)F2_D_007550A0, (frame + 0x40), (frame + 0xC0), (frame + 0x20));
    temp_v0_3 = 0x280 - (F2_func_001B6150((char *)D_00720890) * 0xA);
    func_001B3720(7, ((temp_v0_3 < 0) ? (s32)(temp_v0_3 + 1) >> 1 : temp_v0_3 >> 1), 0x17C, 0x5A, 0x14, (u8 *)D_00720890);
}
#endif
#endif

/* The item in slot i stops being in hand. */
void func_00581560(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        func_00581320(i);
        e->flags &= ~0x20000;
    }
}

extern char D_00720910[];       /* the message's second line */
extern char D_0070DC28[];       /* its formats: a name, the text */
extern char D_0070DC30[];
extern char D_0070DC50[];       /* the English patch's: a name, an item */
void func_001B38B0(char *s);
s32 func_006AC490(void);
char *func_006ACBC0(u16 id);
s32 func_001AF4D0(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);

/* Online: shows that player asks for item id (kind 0, with its voice), or offers ... (1). */
void func_006ACE70(u16 id, u8 player, u8 kind);
#ifdef NON_MATCHING   /* first draft (the original looks the item's name up inline) */
#ifndef VERSION_F2
void func_006ACE70(u16 id, u8 player, u8 kind) {
    char item[0x100];
    char name[0x40];
    DrawObjFull *o;
    s32 k;
    s32 x;

    if (func_001AF500() != 1 || func_006AC490() != 0) {
        return;
    }
    if (strlen(D_00720890) != 0) {
        func_001B38B0(D_00720890);
    }
    if (strlen(D_00720910) != 0) {
        func_001B38B0(D_00720910);
    }
    D_00720890[0] = 0;
    D_00720910[0] = 0;
    strcpy(item, func_006ACBC0(id));
    if (item[0] == 0) {
        return;
    }
    o = &D_00476DD0[player];
    if (o->unkBB4 == 0) {
        strcpy(name, func_001C0160(o->unkB98));
    } else {
        k = func_006AAFC0(o->unkBB4 - 1);
        if (k >= 0) {
            strcpy(name, func_001C0180(k));
        } else {
            name[0] = 0;
        }
    }
    if (D_00306590.unk3D == 0) {
        sprintf(D_00720890, D_0070DC28, name, func_001C0100(kind == 0 ? 0x19 : 0x1A));
        sprintf(D_00720910, D_0070DC30, item, func_001C0100(kind == 0 ? 0x17 : 0x18));
        x = (0x280 - (s32)((strlen(D_00720910) - 8) * 10)) / 2;
        func_001B3720(6, x, 0x17C, 0x5A, 0x14, (u8 *)D_00720890);
        func_001B3720(6, x, 0x192, 0x5A, 0x14, (u8 *)D_00720910);
    } else {
        sprintf(D_00720890, D_0070DC50, func_001C0160(o->unkB98), item);
        x = (0x280 - (s32)(strlen(D_00720890) * 10)) / 2;
        func_001B3720(6, x, 0x17C, 0x5A, 0x14, (u8 *)D_00720890);
    }
    if (kind == 0) {
        func_006ACE50(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 *D_0023BFC0;
extern u16 D_006FE4E0[9][2];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern u8 F2_D_00755088[];
extern u8 F2_D_00755090[];
s32 F2_func_001B6350(u8 *arg0);
s32 F2_func_006BCF00(void);
void func_001BFFB0(char *src, char *dst);
u8 *func_006B9860(u8 room);

void func_006ACE70(u16 id, u8 player, u8 kind) {
    u8 frame[0x200];
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a4;
    s32 var_at;
    s32 var_s0;
    s32 var_s1;
    s8 *var_a0;
    u16 *temp_a1;
    s32 temp_v0_2;
    u8 *temp_v0;
    u8 *var_a1;
    s32 temp_a4;
    s32 var_a5;
    u8 *var_a3;

    if (func_001AF500() == 1) {
        if (strlen((const char *)D_00720890) != 0) {
            func_001B38B0(D_00720890);
        }
        if (strlen(D_00720910) != 0) {
            func_001B38B0((char *)D_00720910);
        }
        temp_a0 = id & 0xFFFF;
        *D_00720890 = 0;
        *D_00720910 = 0;
        if (temp_a0 >= 0x2710) {
            temp_v0 = func_006B9860(FIELD(&D_00306590, u8, 0x1A));
            if (temp_v0 != NULL) {
                var_a1 = temp_v0 + 4;
                var_a2 = 0;
loop_10:
                if (var_a2 < 0x20) {
                    if (((id & 0xFFFF) - *D_00723EC4) != FIELD(var_a1, u8, 3)) {
                        var_a2 += 1;
                        var_a1 += 4;
                        goto loop_10;
                    }
                }
                if ((s32) FIELD(temp_v0, u8, 3) >= var_a2) {
                    var_a0 = (s8 *)(temp_v0 + (var_a2 << 6) + 0x84);
                    goto block_29;
                }
            }
        } else if (D_0023BFC0 != NULL) {
            var_a4 = 0;
loop_18:
            if (var_a4 >= 9) {
                var_a1_2 = var_a4 < 9;
            } else {
                temp_a1 = D_006FE4E0[var_a4];
                var_a1_2 = var_a4 < 9;
                if (temp_a0 >= (FIELD(temp_a1, u16, 0) + temp_a1[1])) {
                    var_a4 += 1;
                    goto loop_18;
                }
            }
            if (var_a1_2 == 0) {
                var_a4 = 8;
            }
            var_a5 = D_006FE508[var_a4];
            temp_a4 = D_006FE509[var_a4];
            var_a3 = D_0023BFC0 + 4 + (var_a5 * 4);
loop_25:
            if ((s32) temp_a4 < (s32) var_a5) {
                var_at = (s32) temp_a4 < (s32) var_a5;
            } else {
                var_at = (s32) temp_a4 < (s32) var_a5;
                if ((temp_a0 - *D_006FE4E0[var_a4]) != FIELD(var_a3, u8, 3)) {
                    var_a5 += 1;
                    var_a3 = (u8 *)((u8 *)var_a3 + 4);
                    goto loop_25;
                }
            }
            if (var_at == 0) {
                var_a0 = (s8 *)(D_0023BFC0 + (var_a5 << 6) + 0x204);
block_29:
                func_001BFFB0((char *)var_a0, (char *)(frame + 0x100));
                temp_a0_2 = player & 0xFF;
                temp_s0 = temp_a0_2 * 0x1100;
                temp_v0_2 = FIELD(((u8 *)&D_00476DD0->unkBB4 + temp_s0), u16, 0);
                if (temp_v0_2 == 0) {
                    strcpy((char *)(frame + 0x40), F2_func_001C17D0((s32) FIELD(((u8 *)&D_00476DD0->unkB98 + temp_s0), u8, 0)));
                } else {
                    temp_v0_3 = func_006AAFC0(temp_v0_2 - 1);
                    if (temp_v0_3 >= 0) {
                        strcpy((char *)(frame + 0x40), F2_func_001C1800(temp_v0_3));
                    } else {
                        FIELD(frame, s8, 0x40) = 0;
                    }
                }
                if (!(kind & 0xFF)) {
                    if ((u32) (F2_func_006BCF00() - 5) >= 2U) {
                        strcpy((char *)(frame + 0x180), F2_func_001C1710(0x19));
                        F2_func_006BC7B0((u8 *) (frame + 0x180), (s8 *)(frame + 0x80), (s8 *) F2_D_00755098);
                        sprintf((char *)D_00720890, (const char *)F2_D_00755090, (frame + 0x180), (frame + 0x40), (frame + 0x80));
                        strcpy((char *)(frame + 0x180), F2_func_001C1710(0x17));
                        F2_func_006BC7B0((u8 *) (frame + 0x180), (s8 *)(frame + 0x80), (s8 *) F2_D_00755088);
                        sprintf(D_00720910, (const char *)F2_D_00755090, (frame + 0x180), (frame + 0x100), (frame + 0x80));
                        temp_v0_4 = 0x280 - ((F2_func_001B6350((u8 *) D_00720910) - 8) * 0xA);
                        var_s1 = temp_v0_4 >> 1;
                        if (temp_v0_4 < 0) {
                            var_s1 = (s32) (temp_v0_4 + 1) >> 1;
                        }
                        func_001B3720(6, var_s1, 0x17C, 0x5A, 0x14, (u8 *)D_00720890);
                        func_001B3720(6, var_s1, 0x192, 0x5A, 0x14, (u8 *) D_00720910);
                    }
                    func_006ACE50(&D_00476DD0[temp_a0_2]);
                    return;
                }
                temp_v0_5 = F2_func_006BCF00();
                if (temp_v0_5 != 5) {
                    if (temp_v0_5 == 6) {
                        return;
                    }
                    strcpy((char *)(frame + 0x180), F2_func_001C1710(0x1A));
                    F2_func_006BC7B0((u8 *) (frame + 0x180), (s8 *)(frame + 0x80), (s8 *) F2_D_00755098);
                    sprintf((char *)D_00720890, (const char *)F2_D_00755090, (frame + 0x180), (frame + 0x40), (frame + 0x80));
                    strcpy((char *)(frame + 0x180), F2_func_001C1710(0x18));
                    F2_func_006BC7B0((u8 *) (frame + 0x180), (s8 *)(frame + 0x80), (s8 *) F2_D_00755088);
                    sprintf(D_00720910, (const char *)F2_D_00755090, (frame + 0x180), (frame + 0x100), (frame + 0x80));
                    temp_v0_6 = 0x280 - ((F2_func_001B6350((u8 *) D_00720910) - 8) * 0xA);
                    var_s0 = temp_v0_6 >> 1;
                    if (temp_v0_6 < 0) {
                        var_s0 = (s32) (temp_v0_6 + 1) >> 1;
                    }
                    func_001B3720(6, var_s0, 0x17C, 0x5A, 0x14, (u8 *)D_00720890);
                    func_001B3720(6, var_s0, 0x192, 0x5A, 0x14, (u8 *) D_00720910);
                }
            }
        }
    }
}
#endif
#endif

typedef struct {
    u8 kind;            /* 0xD */
    u8 len;             /* 8 */
    u8 unk2;
    u8 player;          /* asked */
    u16 id;             /* the item */
    u8 what;            /* 0 asks for it, 1 */
    u8 unk7;
} AskMsg;

/* We (me) ask player for its item id (slot index): shown here offline, sent online; a computer
   partner in our room takes note. */
void func_0064F470(s32 me, s32 player, u16 id, s32 index, u8 what);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0064F470(s32 me, s32 player, u16 id, s32 index, u8 what) {
    AskMsg m;
    DrawObjFull *p;

    if (func_001AF510() == 0) {
        func_006ACE70(id, me, what);
        return;
    }
    if (me != ME) {
        return;
    }
    m.kind = 0xD;
    m.len = 8;
    m.unk2 = 0;
    m.player = player;
    m.id = id;
    m.what = what;
    func_001AF000(me + 1, &m, 0, 4);
    if (func_001AF4D0() == 1) {
        p = &D_00476DD0[player];
        if (p->isNpc != 0 && D_00476DD0[me].unk1E2 == p->unk1E2) {
            p->unk108A = 0x96;
            *(s32 *)p->unk108C = index;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064F470(s32 me, s32 player, u16 id, s32 index, u8 what) {
    u8 frame[0x70];
    s32 temp_a2;

    s8 *var_v1;

    if (func_001AF510() == 0) {
        func_006ACE70(id & 0xFFFF, me & 0xFF, what & 0xFF);
        return;
    }
    if (me == D_0048BF60.unk1D) {
        FIELD(frame, s8, 0x68) = 0xD;
        FIELD(frame, s8, 0x69) = 8;
        FIELD(frame, u16, 0x6C) = id;
        FIELD(frame, s8, 0x6A) = 0;
        FIELD(frame, s8, 0x6B) = (s8)player;
        FIELD(frame, u8, 0x6E) = what;
        func_001AF000(me + 1, (frame + 0x68), 0, 4);
        if (func_001AF4D0() == 1) {
            temp_a2 = player * 0x1100;
            if ((FIELD(((u8 *)&D_00476DD0->isNpc + temp_a2), u8, 0) != 0) && (FIELD(((u8 *)&D_00476DD0->unk1E2 + (me * 0x1100)), u16, 0) == FIELD(((u8 *)&D_00476DD0->unk1E2 + temp_a2), u16, 0))) {
                if (what == 0) {
                    FIELD(((u8 *)&D_00476DD0->unk108C[2] + temp_a2), s16, 0) = 0x96;
                    var_v1 = (s8 *)((u8 *)&D_00476DD0->unk1090_ + temp_a2);
                } else {
                    FIELD(((u8 *)&D_00476DD0->unk109A + temp_a2), s16, 0) = 0x96;
                    var_v1 = (s8 *)((u8 *)&FIELD(D_00476DD0, u8, 0x10B6) + temp_a2);
                }
                *var_v1 = (s8)index;
            }
        }
    }
}
#endif
#endif

/* Asks the player whose items are shown for item e when confirmed (what 0; 1 ...), closing the
   menu; 0 when cancelled. */
s32 func_006AF4D0(MapScreen *m, MenuItem *e) {
    SCR.unk33B4 = 1;
    if (m->pad & 0x20) {
        if (D_003967D0[e->index].active != 0) {
            func_0064F470(ME, MW->player, e->id, e->index, 0);
            func_001B6EA0();
        } else {
            func_001B6EB0();
        }
        ACT[4]--;
        func_006B9910();
        if (D_003967D0[e->index].active != 0) {
            func_006AD3A0(&D_00476DD0[MW->player], 0);
            func_006ACE50(&D_00476DD0[ME]);
        }
        func_006AE930();
    }
    if (m->pad & 0x10) {
        func_001B6EB0();
        ACT[4]--;
        func_006B9910();
        return 0;
    }
    return 1;
}

s32 func_006AF650(MapScreen *m, MenuItem *e) {
    SCR.unk33B4 = 1;
    if (m->pad & 0x20) {
        if (D_003967D0[e->index].active != 0) {
            func_0064F470(ME, MW->player, e->id, e->index, 1);
            func_001B6EA0();
        } else {
            func_001B6EB0();
        }
        ACT[4]--;
        func_006B9910();
        if (D_003967D0[e->index].active != 0) {
            func_006AD3A0(&D_00476DD0[MW->player], 1);
        }
        func_006AE930();
    }
    if (m->pad & 0x10) {
        func_001B6EB0();
        ACT[4]--;
        func_006B9910();
        return 0;
    }
    return 1;
}

/* Taking an item from a downed player: with take 0 whether it's called off (1); with 1 takes it
   for the slot picked. */
s32 func_006AFA90(DrawObjFull *o, s32 take);
#ifdef NON_MATCHING   /* the slot's item goes straight to a1 */
s32 func_006AFA90(DrawObjFull *o, s32 take) {
    s32 drop;

    switch (take) {
    case 0:
        func_005C3950(o, 0);
        if (D_0048BF60.unkB4[0] < 2 && !(o->ctrl.pressed & 0x20)) {
            if (o->ctrl.pressed & 0x10) {
                func_0064E360(o, 2, o->unkC7A);
                return 1;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            func_0064E360(o, 2, o->unkC7A);
            return 1;
        }
        break;
    case 1:
        if (D_0048BF60.unkB4[1] == 1) {
            func_001B6E80(5, 0);
        } else {
            func_001B6E80(8, 0);
        }
        func_005C1E20(o, drop = o->unkC84[ACT[0]]);
        if (drop != 0 && drop == o->unkC84[ACT[0]]) {
            func_0064E360(o, 2, drop);
        }
        func_0064E360(o, 2, o->unkC7A);
        D_0048BF60.unkB4[0] = 0;
        return 1;
    }
    return 0;
}
#endif

/* The steps of taking item e from the downed player shown (ACT[5]): asks the server, waits for
   its answer (or the time it takes), waits for the button, picks our slot. 0 when over. */
s32 func_006AF7A0(MapScreen *m, MenuItem *e);
#ifdef NON_MATCHING   /* one load earlier, one sum swapped */
s32 func_006AF7A0(MapScreen *m, MenuItem *e) {
    DrawObjFull *o = &D_00476DD0[ME];

    switch (ACT[5]) {
    case 0:
        o->unkC7A = e->index;
        func_0064E360(o, 1, o->unkC7A);
        MW->taking = 1;
        o->unkC = D_00306590.unkC != 0 ? 0x258 : 0x4B0;
        ACT[1] = MW->player;
        ACT[5]++;
        ACT[3] = 0;
        break;
    case 1:
        ACT[1] = MW->player;
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        if (o->unkB34 == 1) {
            ACT[5]++;
        }
        if (--o->unkC == 0 || o->unkB34 == 2) {
            return 0;
        }
        break;
    case 2:
        ACT[1] = MW->player;
        if (func_006AFA90(o, 0) == 1) {
            func_0064E360(o, 2, o->unkC7A);
            MW->taking = 0;
            return 0;
        }
        ACT[3] = ACT[0];
        if (D_00723EA0[0] & 0x20) {
            MW->player = ME;
            MW->takeCursor = 0;
            ACT[0] = 0;
            IM.cur.idx = 0;
            ACT[5]++;
        }
        break;
    case 3:
        if (func_006AF0C0(m, &MW->takeCursor, *(MW->player + MW->slots)) == 1) {
            func_001B6EC0();
        }
        func_006AEA40(MW->takeCursor, &MW->takeCursor, MW->player, 0, 0);
        IM.cur.idx = MW->takeCursor;
        ACT[0] = MW->takeCursor;
        if (D_00723EA0[0] & 0x20) {
            func_006AFA90(o, 1);
            MW->taking = 0;
            if (o->unkD92 != 0) {
                func_0064C620(o, 7);
                o->unkD92 = 0;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            func_0064E360(o, 2, o->unkC7A);
            MW->taking = 0;
            return 0;
        }
        break;
    }
    return 1;
}
#endif

/* A free place among an extra bag's slots (k 0-2: three each; 3: the last one), in unkC88; -1. */
s32 func_006B0990(DrawObjFull *o, s32 k) {
    u8 *p = o->unkC88;
    u8 *q;
    s32 i;
    s32 base = 0;

    switch (k) {
    case 0:
        q = p + 1;
        base = 1;
        break;
    case 1:
        q = p + 10;
        base = 10;
        break;
    case 2:
        q = p + 0x13;
        base = 0x13;
        break;
    case 3:
        return p[0x1C] == 0 ? 0x1C : -1;
    }
    for (i = 0; i < 3; i++) {
        if (*q == 0) {
            return i + base;
        }
        q++;
    }
    return -1;
}

/* Moves o's item *slot to its extra slot ACT[2], as func_005823A0 says: 0 can't, 1 joined, 2
   swapped through the last extra slot (unkC88[0x1C]), 3 used up. */
void func_006B3000(DrawObjFull *o, u8 *slot) {
    o->unkDA2 = *slot;
    o->unkDA3 = o->unkC88[ACT[2]];
    switch (func_005823A0(*slot, o->unkC88[ACT[2]])) {
    case 0:
        func_001B6ED0();
        break;
    case 1:
        func_001B6E80(5, 0);
        func_006B99B0(o);
        if (o->unkD92 != 0) {
            func_0064C620(o, 7);
            o->unkD92 = 0;
        }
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
        o->unkC88[0x1C] = o->unkC88[ACT[2]];
        o->unkC88[ACT[2]] = 0;
        func_005C15E0(o);
        func_006B99B0(o);
        if (o->unkD92 != 0) {
            func_0064C620(o, 7);
            o->unkD92 = 0;
        }
        func_001B6EA0();
        break;
    case 3:
        func_001B6E80(5, 0);
        if (o->unkC88[ACT[2]] == o->unkC7C) {
            func_00581560(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        o->unkC88[ACT[2]] = 0;
        if (slot != &o->unkC88[0x1C]) {
            o->unkC88[0x1C] = *slot;
            *slot = 0;
        }
        func_005C15E0(o);
        func_006B99B0(o);
        if (o->unkD92 != 0) {
            func_0064C620(o, 7);
            o->unkD92 = 0;
        }
        func_001B6EA0();
        break;
    }
}

#ifdef NON_MATCHING
/* The actions are over: their messages and the second cursor go. */
static s32 actionsOver(void) {
    IM.cur2Shown = 0;
    func_006B9910();
    MW->unk1 = 0;
    MW->unk3046 = 0;
    return 0;
}

/* Tells the server what o did with its items. */
static void sendItems(DrawObjFull *o) {
    if (o->unkD92 != 0) {
        func_0064C620(o, 7);
        o->unkD92 = 0;
    }
}

/* Puts our picked item into a free extra slot, first to first + n - 1; 0 if there's none. */
static s32 toExtra(DrawObjFull *o, s32 first, s32 n) {
    s32 i;

    for (i = first; i < first + n; i++) {
        if (o->unkC88[i] == 0) {
            o->unkC88[i] = o->unkC84[ACT[0]];
            o->unkC84[ACT[0]] = 0;
            func_005C15E0(o);
            func_006B99B0(o);
            sendItems(o);
            return 1;
        }
    }
    return 0;
}
#endif

/* The actions of item e, picked among the four slots (MW->step): 0 when over. ACT[4] 1 the list
   (D_00720BE0.unk5[0]: 0xF, 0x11 asking another player, 0x10 taking), 2 the action chosen. */
s32 func_006AFBE0(MenuItem *e);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
s32 func_006AFBE0(MenuItem *e) {
    MapScreen *m = &SCR;
    DrawObjFull *o;
    u8 r = 0;
    s32 last = -1;
    s32 act;
    s32 ok;

    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x9A, 0x14A);
    o = &D_00476DD0[MW->player];
    switch (ACT[4]) {
    case 0:
        return 0;
    case 1:
        switch (SCR.unk5[0]) {
#ifdef VERSION_F2
        case 0x11:                  /* a partner's item: ask for it, or tell him to use it */
#endif
        case 0xF:
            if ((m->pad & 1) && IM.choice != 0) {
                func_001B6EC0();
                IM.choice = 0;
                return 1;
            }
            if ((m->pad & 2) && IM.choice == 0) {
                func_001B6EC0();
                IM.choice = 1;
                return 1;
            }
            if (IM.choice == 0) {
                return func_006AF4D0(m, e);
            }
            return func_006AF650(m, e);
#ifndef VERSION_F2
        case 0x11:
            return func_006AF4D0(m, e);
#endif
        case 0x10:
            return func_006AF7A0(m, e);
        }
        func_005C3960(o, 1);
        IM.choice = ACT[1];
        break;
    case 2:
        if (ACT[8 + ACT[1]] == 4) {
            if (ACT[2] != 4) {
                last = ACT[2];
                func_006AF180(m, MW->slots[MW->player], &ACT[2]);
                if ((m->pad & 2) && o->unkB98 != 2 && o->unkB98 != 4 && o->unkB98 != 5 &&
                    ACT[2] >= 2 && last == ACT[2]) {
                    ACT[2] = 4;
                    func_001B6EC0();
                }
            } else if (m->pad & 1) {
                ACT[2] = 3;
                func_001B6EC0();
            }
        } else {
            func_005C3960(o, ACT[8 + ACT[1]] + 2);
        }
        if (ACT[8 + ACT[1]] == 6) {
            r = func_005C22D0(o);
            if (r == 1) {
                ACT[4]--;
                func_001B6EB0();
            }
        } else if (m->pad & 0x10) {
            ACT[4]--;
            func_006B9910();
            func_001B6EB0();
        } else if (MW->step < 5) {
            r = func_005C22D0(o);
            if (r == 1) {
                ACT[4]--;
            }
        }
        IM.choice = ACT[1];
        break;
    }
    IM.cur2Shown = 0;
    switch (MW->step) {
    case 0:
        func_006B9910();
        MW->unk3046 = 0;
        MW->step++;
        return 1;
    case 1:
        MW->choice = ACT[1];
        IM.choice = MW->choice;
        act = ACT[8 + ACT[1]];
        if (e->flags != 0 && (m->pad & 0x20)) {
            if (act == 6 && func_005C0F30(o, 6) != 0) {
                func_001B6ED0();
                return 1;
            }
            ACT[5] = 0;
            ACT[4]++;
            if (act != 4 && !(act == 2 && (e->iflags & 4))) {
                if (func_005C22D0(o) == 1) {
                    ACT[4]--;
                }
            }
            func_001B6EA0();
            MW->unk3044 = 2;
            switch (ACT[8 + ACT[1]]) {
            case 0:
            case 1:
                func_006B9910();
                break;
            case 3:
                func_006B9910();
                MW->step = 4;
                break;
            case 4:
                func_006B9910();
                MW->step = 2;
                MW->depth = ACT[4];
                ACT[2] = 0;
                break;
            case 2:
                func_006B9910();
                if (e->iflags & 4) {
                    ACT[2] = 0;
                    MW->choice2 = 0;
                    ACT[4] = 1;
                    func_006B9940(2, o, &o->unkC84[ACT[0]]);
                    return actionsOver();
                }
                break;
            case 5:
                SCR.unk33B4 = 1;
                MW->unk3046 = 0x78;
                break;
            case 6:
                func_006B9910();
                MW->step = 3;
                break;
            case 8:
                func_001B6EA0();
                break;
            }
            return 1;
        }
        if (m->pad & 0x10) {
            func_006B9910();
            IM.cur2Shown = 0;
            MW->unk1 = 0;
            MW->unk3046 = 0;
            func_001B6EB0();
            return 0;
        }
        if (r == 1) {
            return actionsOver();
        }
        return 1;
    case 2:
        /* the other item */
        if (ACT[2] == 4) {
            if (m->pad & 1) {
                ACT[2]--;
                func_001B6EC0();
            }
        } else if (func_006AF0C0(m, &MW->otherCursor, MW->slots[MW->player]) == 1) {
            func_001B6EC0();
            ACT[2] = MW->otherCursor;
        } else if ((m->pad & 2) && o->unkB98 != 2 && o->unkB98 != 4 && o->unkB98 != 5 &&
                   ACT[2] >= 2 && last == ACT[2]) {
            ACT[2] = 4;
            func_001B6EC0();
        }
        func_006AEA40(ACT[2], &MW->otherCursor, MW->player, 0, 1);
        if (ACT[2] < 4) {
            IM.other = &MW->items[MW->player][MW->otherCursor];
        } else {
            IM.other = &MW->extra[MW->otherCursor - 4];
        }
        if (ACT[2] >= 4 && o->unkB98 >= 6) {
            if (m->pad & 0x20) {
                if (o->unkB98 == 6) {
                    ok = o->unkC84[ACT[0]] != o->unkC7C && toExtra(o, 1, 4);
                    MW->step = 1;
                    func_006B9910();
                    if (ok) {
                        func_001B6EA0();
                    } else {
                        func_001B6ED0();
                    }
                    return 1;
                }
                switch (MW->items[MW->player][ACT[0]].id) {
                case 0x12C:
                    ok = toExtra(o, 1, 3);
                    break;
                case 0x12D:
                    ok = toExtra(o, 10, 3);
                    break;
                case 0x12E:
                    ok = toExtra(o, 0x13, 3);
                    break;
                default:
                    ok = 0;
                    break;
                }
                MW->step = 1;
                func_006B9910();
                if (ok) {
                    func_001B6EA0();
                } else {
                    func_001B6ED0();
                }
                return actionsOver();
            }
        } else if (m->pad & 0x20) {
            MW->step = o->unk54F == 0x1C ? 4 : 8;
            return actionsOver();
        }
        if (m->pad & 0x10) {
            MW->step = 1;
        }
        if (MW->depth != ACT[4]) {
            MW->step = 1;
        }
        return 1;
    case 3:
        if (r == 1 || o->act[0] != 1 || o->act[1] != 0x24) {
            MW->step = 1;
            return actionsOver();
        }
        func_001B43C0(func_001C0100(0xE));
        return 1;
    case 4:
        if (o->act[0] != 1 || ACT[5] == 0xFF) {
            return actionsOver();
        }
        if (o->unk54F != 0x17 && o->unk54F != 0x1C) {
            MW->step = 1;
            return actionsOver();
        }
        func_001B43C0(func_001C0100(0xF));
        return 1;
    case 5:
        if (m->pad & 0x10) {
            MW->step = 1;
            func_001B6EB0();
        }
        return 1;
    case 6:
        if (m->pad & 0x20) {
            func_006B9940(2, o, &o->unkC84[ACT[0]]);
            func_001B6EA0();
            MW->unk3048 = 1;
            if (MW->choice2 == 0) {
                MW->step++;
            }
            ACT[4] = 1;
        } else if (m->pad & 0x10) {
            func_001B6EB0();
            MW->step++;
            ACT[4] = 1;
        }
        return 1;
    case 7:
        MW->step = 1;
        return 1;
    case 8:
        ACT[4]--;
        func_006B9910();
        return 0;
    }
    return 1;
}
#endif

extern u8 *D_006FE520[];        /* the action lists (0xFF ends) by D_00720BE0.unk5[0] */

#ifdef NON_MATCHING
/* The actions are over, the menu's step and message too. */
static s32 extraOver(void) {
    MW->unk3044 = 0;
    MW->step = 0;
    return actionsOver();
}

/* Back to the four slots after moving an item between them and the extra ones. */
static s32 extraMoved(void) {
    func_006B9910();
    MW->unk3046 = 0;
    SCR.unk0[2] = 0;
    SCR.extraCursor = 0;
    func_006AF4C0();
    MW->onExtra = 0;
    return 1;
}

/* Calling that off: back to the extra slots. */
static s32 extraBack(void) {
    func_006AF4A0();
    func_006B9910();
    MW->unk3046 = 0;
    SCR.unk0[2]--;
    IM.other = NULL;
    IM.item = &MW->extra[SCR.extraCursor + 1];
    return 0;
}

/* The bag (step 9): the cursor's back on the extra slots. */
static void bagStep(void) {
    func_006AF4A0();
    MW->step = 7;
    func_006AEA40(SCR.extraCursor, &SCR.extraCursor, MW->player, 0, 0);
}
#endif

/* The same for an item among our extra slots; character 7's are three bags of nine. */
s32 func_006B0A40(MenuItem *e);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
s32 func_006B0A40(MenuItem *e) {
    MapScreen *m = &SCR;
    DrawObjFull *o;
    MenuItem *c;
    u8 *list;
    s32 n;
    s32 act;
    s32 base;
    s32 j;
    u8 r;
    s16 a;
    s16 b;

    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x9A, 0x14A);
    o = &D_00476DD0[MW->player];
    switch (MW->step) {
    case 0:
        MW->step = 1;
        MW->choice = 0;
        if (o->unkB98 == 7 && m->unk0[2] == 3 && IM.item->flags == 0) {
            MW->choice = 3;
        }
        IM.choice = MW->choice;
        return 1;
    case 1:
        list = D_006FE520[IM.list];
        for (n = 0; list[n] != 0xFF; n++) {
        }
        act = list[MW->choice];
        if (o->unkB98 == 7 && m->unk0[2] == 3 && IM.item->flags == 0) {
            MW->choice = 3;
        } else if ((m->repeat & 2) && MW->choice < n - 1) {
            MW->choice++;
            func_001B6EC0();
            return 1;
        } else if ((m->repeat & 1) && MW->choice > 0) {
            MW->choice--;
            func_001B6EC0();
            return 1;
        }
        IM.choice = MW->choice;
        r = 0;
        if (m->pad & 0x20) {
            ACT[5] = 0;
            if (e->flags == 0 && act != 8 && act != 0xA) {
                func_001B6ED0();
                return 1;
            }
            if (o->unkB98 == 4 && act == 4) {
                func_001B6EA0();
                MW->step = 10;
                MW->extraPicked = SCR.extraCursor;
                m->slotCursor = 0;
                MW->otherCursor = 0;
                IM.cur2.idx = 0;
                IM.listShown = 0;
                IM.curShown = 0;
                IM.item = &MW->extra[IM.cur.idx + 1];
                return 1;
            }
            if (!(o->unkB98 == 7 && act == 2)) {
                if (o->unkB98 == 7 && act == 4) {
                    ACT[2] = 0;
                    MW->otherCursor = 0;
                }
                if (act != 4 && act != 8 && act != 0xA && act != 9) {
                    r = func_006B9940(act, o, &o->unkC88[MW->extraSlot]);
                }
            }
            if (act == 8 || act == 0xA) {
                IM.listShown = 0;
                func_001B6EE0();
            } else {
                func_001B6EA0();
            }
            MW->unk3044 = 2;
            switch (act) {
            case 0:
            case 1:
                func_006B9910();
                break;
            case 3:
                func_006B9910();
                MW->step = 4;
                break;
            case 4:
                func_006B9910();
                MW->step = 2;
                MW->depth = 0;
                MW->otherCursor = 0;
                break;
            case 2:
                func_006B9910();
                if (e->iflags & 4) {
                    ACT[2] = 0;
                    ACT[5] = 0;
                }
                if (o->unkB98 == 5) {
                    r = func_006B9940(act, o, &o->unkC88[MW->extraSlot]);
                } else if (o->unkB98 != 7) {
                    r = func_006B9940(2, o, &o->unkC88[m->extraCursor + 1]);
                } else {
                    r = func_006B9940(2, o, &o->unkC88[m->extraCursor * 9 + 1]);
                }
                break;
            case 5:
                MW->unk3046 = 0x78;
                SCR.unk33B4 = 1;
                break;
            case 6:
                func_006B9910();
                MW->step = 3;
                break;
            case 8:
                func_006B9910();
                MW->step = 8;
                MW->extraPicked = SCR.extraCursor;
                m->slotCursor = 0;
                break;
            case 9:
                func_006B9910();
                ACT[5] = 0;
                ACT[2] = 1;
                func_006B9940(2, o, &o->unkC88[m->extraCursor * 9 + 1]);
                func_001B6EA0();
                return extraOver();
            case 10:
                func_006B9910();
                MW->step = 9;
                MW->extraPicked = SCR.extraCursor;
                m->slotCursor = 0;
                break;
            }
        }
        if (m->pad & 0x10) {
            func_006B9910();
            MW->unk3046 = 0;
            if (SCR.unk5[0] == 0xE) {
                IM.curShown = 1;
            }
            m->unk0[2]--;
            func_001B6EB0();
            return 0;
        }
        if (r == 1) {
            return actionsOver();
        }
        return 1;
    case 2:
        /* the item to combine it with */
        if (func_006AF0C0(m, &MW->otherCursor, MW->slots[MW->player]) == 1) {
            func_001B6EC0();
        }
        func_006AEA40(MW->otherCursor, &MW->otherCursor, MW->player, 0, 1);
        if (o->unkB98 == 7) {
            IM.other = &MW->extra[MW->otherCursor * 9 + 1];
        } else {
            IM.other = &MW->items[MW->player][MW->otherCursor];
        }
        if (m->pad & 0x10) {
            MW->step = 1;
            IM.cur2Shown = 0;
            func_001B6EB0();
            return 1;
        }
        if (e->flags != 0 && (m->pad & 0x20)) {
            ACT[5] = 0;
            if (o->unkB98 == 7) {
                ACT[2] = MW->otherCursor * 9 + 1;
                base = m->extraCursor * 9;
                j = ACT[2] == base + 1 ? base + 2 : base + 1;
                if (ACT[2] != 0x1C && j != 0x1C && o->unkC88[0x1C] != 0) {
                    func_001B6ED0();
                } else {
                    func_006B3000(o, &o->unkC88[j]);
                }
                IM.cur2Shown = 0;
                D_0048BF60.unk9F[1] = 1;
                return extraOver();
            }
            ACT[2] = MW->otherCursor;
            IM.cur2Shown = 0;
            D_0048BF60.unk9F[1] = 1;
            MW->unk3044 = 2;
            MW->step = 1;
        }
        if (o->unkB98 != 7 && o->unkB98 != 4 && func_006B9940(4, o, o->unkC88) == 1) {
            return extraOver();
        }
        return 1;
    case 3:
        if (o->act[0] != 1 || o->act[1] == 0x25) {
            return extraOver();
        }
        func_001B43C0(func_001C0100(0xE));
        return 1;
    case 4:
        if (func_006B9940(3, o, &o->unkC88[MW->extraSlot]) != 0) {
            MW->step = 1;
            return actionsOver();
        }
        func_001B43C0(func_001C0100(0xF));
        return 1;
    case 5:
        if (m->pad & 0x10) {
            MW->step = 1;
            func_001B6EB0();
        }
        return 1;
    case 6:
        if (MW->asking == 0xB) {
            if ((m->repeat & 1) && MW->choice2 == 1) {
                MW->choice2 = 0;
                func_001B6EC0();
                return 1;
            }
            if ((m->repeat & 2) && MW->choice2 == 0) {
                MW->choice2 = 1;
                func_001B6EC0();
                return 1;
            }
        }
        if (m->pad & 0x20) {
            if (MW->asking == 0xB) {
                ACT[5] = 0;
                ACT[2] = MW->choice2;
                func_006B9940(2, o, &o->unkC88[MW->extraPicked + 1]);
            } else {
                func_006B9940(2, o, &o->unkC84[ACT[0]]);
            }
            func_001B6EA0();
            MW->unk3048 = 1;
            if (MW->choice2 == 0) {
                MW->step++;
            }
            ACT[4] = 1;
        } else if (m->pad & 0x10) {
            func_001B6EB0();
            MW->step++;
            ACT[4] = 1;
        }
        return 1;
    case 7:
        IM.listShown = 1;
        MW->step = 1;
        return 1;
    case 8:
        /* swapping it with one of the four slots */
        func_006AF4C0();
        func_006AF180(m, MW->slots[MW->player], &m->slotCursor);
        func_006AEA40(m->slotCursor, &m->slotCursor, MW->player, 0, 0);
        IM.item = &MW->items[MW->player][m->slotCursor];
        IM.other = &MW->extra[m->extraCursor + 1];
        if (m->pad & 0x20) {
            a = o->unkC84[m->slotCursor];
            b = o->unkC88[m->extraCursor + 1];
            if (a != 0 && a == o->unkC7C) {
                func_001B6ED0();
                return 1;
            }
            if (a == 0 && b == 0) {
                func_006AF4A0();
                func_001B6EB0();
            } else {
                o->unkC84[m->slotCursor] = b;
                o->unkC88[m->extraCursor + 1] = a;
                func_005C15E0(o);
                func_001B6EA0();
            }
            return extraMoved();
        }
        if (m->pad & 0x10) {
            func_001B6EB0();
            return extraBack();
        }
        return 1;
    case 9:
        /* a bag's item with one of the four slots */
        func_006AF4C0();
        func_006AF180(m, MW->slots[MW->player], &m->slotCursor);
        func_006AEA40(m->slotCursor, &m->slotCursor, MW->player, 0, 0);
        if (m->pad & 0x20) {
            a = o->unkC84[m->slotCursor];
            b = o->unkC88[m->extraCursor * 9 + 1];
            if (a == 0) {
                if (b == 0) {
                    func_001B6ED0();
                } else {
                    o->unkC84[m->slotCursor] = b;
                    o->unkC88[m->extraCursor * 9 + 1] = 0;
                    func_005C15E0(o);
                    func_001B6EA0();
                }
                return extraMoved();
            }
            c = &MW->items[MW->player][m->slotCursor];
            if (c->id < 0x12C || c->id >= 0x12F) {
                func_001B6ED0();
                return 1;
            }
            j = func_006B0990(o, c->id - 0x12C);
            if (j == -1) {
                func_001B6ED0();
                return 1;
            }
            if (b == 0) {
                o->unkC84[m->slotCursor] = b;
                o->unkC88[j] = a;
                bagStep();
                func_005C15E0(o);
                func_001B6EA0();
                return 1;
            }
            if (MW->extra[m->extraCursor * 9 + 1].id != c->id) {
                func_001B6ED0();
                return 1;
            }
            o->unkC84[m->slotCursor] = 0;
            o->unkC88[j] = a;
            bagStep();
            func_005C15E0(o);
            func_001B6EA0();
        }
        if (m->pad & 0x10) {
            bagStep();
            func_001B6EB0();
        }
        return 1;
    case 10:
        /* character 4's: one of the four slots to combine */
        func_006AF4C0();
        IM.curShown = 0;
        if (func_006AF0C0(m, &MW->otherCursor, MW->slots[MW->player]) == 1) {
            func_001B6EC0();
        }
        func_006AEA40(MW->otherCursor, &MW->otherCursor, MW->player, 0, 1);
        IM.item = &MW->items[MW->player][MW->otherCursor];
        IM.other = &MW->extra[m->extraCursor + 1];
        if (m->pad & 0x20) {
            ACT[2] = MW->otherCursor;
            func_006B9940(4, o, &o->unkC88[m->extraCursor + 1]);
            IM.cur2Shown = 0;
            IM.cur2.idx = 0;
            IM.other = NULL;
            IM.item = &MW->extra[0];
            return extraMoved();
        }
        if (m->pad & 0x10) {
            func_001B6EB0();
            IM.cur2Shown = 0;
            IM.cur2.idx = 0;
            IM.other = NULL;
            IM.item = &MW->extra[0];
            return extraBack();
        }
        return 1;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389742;
extern u8 D_00389744[];
extern u8 D_00389745;
extern u8 D_00720B82;
extern s32 D_00720B84;
extern s32 D_00720B88;
extern u8 D_00720B8C;
extern u8 D_00720B92;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA2;
extern u8 D_00720BA3;
extern u8 D_00720BE5;
extern s8 D_00723F94;
extern u8 D_00723F9C;

s32 func_006B0A40(MenuItem *e) {
    DrawObjFull *temp_s0;
    s32 temp_a1_2;
    s32 temp_a1_5;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_a0;
    s64 temp_a1_4;
    s64 temp_a2_3;
    s64 temp_v0;
    s64 temp_v1_5;
    s64 var_v1_3;
    u16 temp_v1_6;
    u8 *temp_a4;
    u8 *var_a2;
    u8 *var_v0_2;
    u8 temp_a1;
    u8 temp_a1_3;
    u8 temp_a2;
    u8 temp_a2_2;
    u8 temp_a3;
    u8 temp_s2;
    u8 temp_v1_2;
    u8 *temp_v0_2;
    u8 *var_a0;

    u8 *var_v0_4;

    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x9A, 0x14A);
    temp_a3 = FIELD(D_0023BFBC, u8, 5);
    temp_a2 = FIELD(D_0023BFBC, u8, 0x3038);
    temp_s0 = &D_00476DD0[temp_a3];
    if (temp_a2 >= 0xB) {
        return 1;
    }
    switch (temp_a2) {
    case 0: goto sw1_0;
    case 1: goto sw1_1;
    case 2: goto sw1_2;
    case 3: goto sw1_3;
    case 4: goto sw1_4;
    case 5: goto sw1_5;
    case 6: goto sw1_6;
    case 7: goto sw1_7;
    case 8: goto sw1_8;
    case 9: goto sw1_9;
    case 0xA: goto sw1_10;
    }
sw1_0:;
    FIELD(D_0023BFBC, u8, 0x3038) = (u8)(temp_a2 + 1);
    FIELD(D_0023BFBC, u8, 0x303C) = 0;
    if (temp_s0->unkB98 != 7) {
        D_00720B82 = FIELD(D_0023BFBC, u8, 0x303C);
        return 1;
    }
    if (D_00720BE0.unk0[2] != 3) {
        D_00720B82 = FIELD(D_0023BFBC, u8, 0x303C);
        return 1;
    }
    if (FIELD(D_00720B84, u8, 0) != 0) {
        D_00720B82 = FIELD(D_0023BFBC, u8, 0x303C);
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x303C) = 3;
    D_00720B82 = FIELD(D_0023BFBC, u8, 0x303C);
    return 1;
sw1_1:;
    var_v1 = 0;
    temp_a4 = D_006FE520[D_00720BA1];
    var_a2 = temp_a4;
    goto loop_9;
block_8:
    var_v1 += 1;
    var_a2 += 1;
loop_9:
    if (*var_a2 != 0xFF) {
        goto block_8;
    }
    temp_a2_2 = FIELD(D_0023BFBC, u8, 0x303C);
    temp_s2 = temp_a4[temp_a2_2];
    if (temp_s0->unkB98 != 7) {
        var_v0 = D_00720BE0.repeat & 1;
        if (!(D_00720BE0.repeat & 2)) {
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        if ((s32)temp_a2_2 >= (var_v1 - 1)) {
            var_v0 = D_00720BE0.repeat & 1;
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        FIELD(D_0023BFBC, u8, 0x303C) += 1;
        func_001B6EC0();
        return 1;
    }
    if (D_00720BE0.unk0[2] != 3) {
        var_v0 = D_00720BE0.repeat & 1;
        if (!(D_00720BE0.repeat & 2)) {
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        if ((s32)temp_a2_2 >= (var_v1 - 1)) {
            var_v0 = D_00720BE0.repeat & 1;
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        FIELD(D_0023BFBC, u8, 0x303C) += 1;
        func_001B6EC0();
        return 1;
    }
    if (FIELD(D_00720B84, u8, 0) != 0) {
        var_v0 = D_00720BE0.repeat & 1;
        if (!(D_00720BE0.repeat & 2)) {
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        if ((s32)temp_a2_2 >= (var_v1 - 1)) {
            var_v0 = D_00720BE0.repeat & 1;
            if (var_v0 == 0) {
                goto block_21;
            }
            if ((s32)temp_a2_2 <= 0) {
                goto block_21;
            }
            FIELD(D_0023BFBC, u8, 0x303C) -= 1;
            func_001B6EC0();
            return 1;
        }
        FIELD(D_0023BFBC, u8, 0x303C) += 1;
        func_001B6EC0();
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x303C) = 3;
    goto block_21;
    var_v0 = D_00720BE0.repeat & 1;
    if (!(D_00720BE0.repeat & 2)) {
        if (var_v0 == 0) {
            goto block_21;
        }
        if ((s32)temp_a2_2 <= 0) {
            goto block_21;
        }
        FIELD(D_0023BFBC, u8, 0x303C) -= 1;
        func_001B6EC0();
        return 1;
    }
    if ((s32)temp_a2_2 >= (var_v1 - 1)) {
        var_v0 = D_00720BE0.repeat & 1;
        if (var_v0 == 0) {
            goto block_21;
        }
        if ((s32)temp_a2_2 <= 0) {
            goto block_21;
        }
        FIELD(D_0023BFBC, u8, 0x303C) -= 1;
        func_001B6EC0();
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x303C) += 1;
    func_001B6EC0();
    return 1;
    var_v0 = D_00720BE0.repeat & 1;
    if (var_v0 == 0) {
        goto block_21;
    }
    if ((s32)temp_a2_2 <= 0) {
        goto block_21;
    }
    FIELD(D_0023BFBC, u8, 0x303C) -= 1;
    func_001B6EC0();
    return 1;
block_21:
    D_00720B82 = FIELD(D_0023BFBC, u8, 0x303C);
    var_s5 = 0;
    if (!(D_00720BE0.pad & 0x20)) {
        goto block_65;
    }
    D_00389745 = 0;
    temp_v1 = temp_s2 & 0xFF;
    if (e->flags != 0) {
        goto block_26;
    }
    if (temp_v1 == 8) {
        goto block_26;
    }
    if (temp_v1 == 0xA) {
        goto block_26;
    }
    func_001B6ED0();
    return 1;
block_26:
    temp_a1 = temp_s0->unkB98;
    if (temp_a1 != 4) {
        goto block_30;
    }
    if ((temp_s2 & 0xFF) != 4) {
        goto block_29;
    }
    func_001B6EA0();
    FIELD(D_0023BFBC, u8, 0x3038) = 0xA;
    FIELD(D_0023BFBC, u8, 0x3071) = (u8)D_00723F9C;
    D_00720BE0.slotCursor = 0;
    FIELD(D_0023BFBC, u8, 0x12) = 0;
    D_00720B92 = 0;
    D_00720BA0 = 0;
    D_00720BA2 = 0;
    D_00720B84 = (s32)(D_0023BFBC + ((D_00720B8C + 1) * 0x98) + 0x1D38);
    return 1;
block_29:
block_30:
    if (temp_a1 != 7) {
        goto block_33;
    }
    var_s4 = temp_s2 & 0xFF;
    if (var_s4 == 2) {
        if (var_s4 == 8) {
            goto block_46;
        }
        if (var_s4 == 0xA) {
            goto block_46;
        }
        func_001B6EA0();
        goto block_47;
    }
block_33:
    var_s4 = temp_s2 & 0xFF;
    if (temp_a1 != 7) {
        goto block_37;
    }
    if ((temp_s2 & 0xFF) != 4) {
        goto block_36;
    }
    D_00389742 = 0;
    FIELD(D_0023BFBC, u8, 0x12) = 0;
block_36:
    var_s4 = temp_s2 & 0xFF;
block_37:
    if (var_s4 == 4) {
        if (var_s4 == 8) {
            goto block_46;
        }
        if (var_s4 == 0xA) {
            goto block_46;
        }
        func_001B6EA0();
        goto block_47;
    }
    if (var_s4 == 8) {
        if (var_s4 == 8) {
            goto block_46;
        }
        if (var_s4 == 0xA) {
            goto block_46;
        }
        func_001B6EA0();
        goto block_47;
    }
    if (var_s4 == 0xA) {
        if (var_s4 == 8) {
            goto block_46;
        }
        if (var_s4 == 0xA) {
            goto block_46;
        }
        func_001B6EA0();
        goto block_47;
    }
    if (var_s4 == 9) {
        if (var_s4 == 8) {
            goto block_46;
        }
        if (var_s4 == 0xA) {
            goto block_46;
        }
        func_001B6EA0();
        goto block_47;
    }
    var_s5 = func_006B9940(var_s4, temp_s0, &temp_s0->unkC88[FIELD(D_0023BFBC, u8, 0x306B)]) & 0xFF;
    if (var_s4 == 8) {
        goto block_46;
    }
    if (var_s4 == 0xA) {
        goto block_46;
    }
    func_001B6EA0();
    goto block_47;
block_46:
    D_00720BA0 = 0;
    func_001B6EE0();
block_47:
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    if ((u32)var_s4 >= 0xB) {
        goto block_65;
    }
    switch (var_s4) {
    case 0: goto sw2_0;
    case 1: goto sw2_1;
    case 3: goto sw2_3;
    case 4: goto sw2_4;
    case 2: goto sw2_2;
    case 5: goto sw2_5;
    case 6: goto sw2_6;
    case 8: goto sw2_8;
    case 9: goto sw2_9;
    case 0xA: goto sw2_10;
    case 7: goto sw2_7;
    }
sw2_0:;
sw2_1:;
    func_006B9910();
    goto block_65;
sw2_3:;
    func_006B9910();
    FIELD(D_0023BFBC, u8, 0x3038) = 4;
    goto block_65;
sw2_4:;
    func_006B9910();
    FIELD(D_0023BFBC, u8, 0x3038) = 2;
    FIELD(D_0023BFBC, s8, 0x303A) = 0;
    FIELD(D_0023BFBC, u8, 0x12) = 0;
    goto block_65;
sw2_2:;
    func_006B9910();
    if (!(e->iflags & 4)) {
        temp_v1_2 = temp_s0->unkB98;
        if (temp_v1_2 != 5) {
            if (temp_v1_2 == 7) {
                var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + ((D_00720BE0.extraCursor * 9) + 1) + 0xC98) & 0xFF;
                goto block_65;
            }
            var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + (D_00720BE0.extraCursor + 1) + 0xC98) & 0xFF;
            goto block_65;
        }
        var_s5 = func_006B9940(temp_s2 & 0xFF, temp_s0, &temp_s0->unkC88[FIELD(D_0023BFBC, u8, 0x306B)]) & 0xFF;
        goto block_65;
    }
    D_00389742 = 0;
    D_00389745 = 0;
    temp_v1_2 = temp_s0->unkB98;
    if (temp_v1_2 != 5) {
        if (temp_v1_2 == 7) {
            var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + ((D_00720BE0.extraCursor * 9) + 1) + 0xC98) & 0xFF;
            goto block_65;
        }
        var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + (D_00720BE0.extraCursor + 1) + 0xC98) & 0xFF;
        goto block_65;
    }
    var_s5 = func_006B9940(temp_s2 & 0xFF, temp_s0, &temp_s0->unkC88[FIELD(D_0023BFBC, u8, 0x306B)]) & 0xFF;
    goto block_65;
    if (temp_v1_2 == 7) {
        var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + ((D_00720BE0.extraCursor * 9) + 1) + 0xC98) & 0xFF;
        goto block_65;
    }
    var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + (D_00720BE0.extraCursor + 1) + 0xC98) & 0xFF;
    goto block_65;
    var_s5 = func_006B9940(2, temp_s0, (u8 *)temp_s0 + ((D_00720BE0.extraCursor * 9) + 1) + 0xC98) & 0xFF;
    goto block_65;
sw2_5:;
    FIELD(D_0023BFBC, s16, 0x3046) = 0x78;
    D_00723F94 = 1;
    goto block_65;
sw2_6:;
    func_006B9910();
    FIELD(D_0023BFBC, u8, 0x3038) = 3;
    goto block_65;
sw2_8:;
    func_006B9910();
    FIELD(D_0023BFBC, u8, 0x3038) = 8;
    FIELD(D_0023BFBC, u8, 0x3071) = (u8)D_00723F9C;
    goto block_64;
sw2_9:;
    func_006B9910();
    D_00389745 = 0;
    D_00389742 = 1;
    func_006B9940(2, temp_s0, (u8 *)temp_s0 + ((D_00720BE0.extraCursor * 9) + 1) + 0xC98);
    func_001B6EA0();
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
sw2_10:;
    func_006B9910();
    FIELD(D_0023BFBC, u8, 0x3038) = 9;
    FIELD(D_0023BFBC, u8, 0x3071) = (u8)D_00723F9C;
block_64:
    D_00720BE0.slotCursor = 0;
sw2_7:;
block_65:
    if (!(D_00720BE0.pad & 0x10)) {
        if (var_s5 != 1) {
            return 1;
        }
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    if (D_00720BE5 != 0xE) {
        D_00720BE0.unk0[2] -= 1;
        func_001B6EB0();
        return 0;
    }
    D_00720BA2 = 1;
    D_00720BE0.unk0[2] -= 1;
    func_001B6EB0();
    return 0;
    if (var_s5 != 1) {
        return 1;
    }
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
sw1_2:;
    if (func_006AF0C0((MapScreen *)&D_00720BE0, D_0023BFBC + 0x12, (s32)FIELD(&D_0023BFBC[temp_a3], u8, 0x3109)) != 1) {
        func_006AEA40((s32)FIELD(D_0023BFBC, u8, 0x12), D_0023BFBC + 0x12, (s32)FIELD(D_0023BFBC, u8, 5), 0, 1);
        if (temp_s0->unkB98 != 7) {
            goto block_75;
        }
        var_v0_2 = D_0023BFBC + 0x12;
        var_a0 = D_0023BFBC + (((FIELD(D_0023BFBC, u8, 0x12) * 9) + 1) * 0x98) + 0x1D38;
        D_00720B88 = (s32)var_a0;
        if (!(D_00720BE0.pad & 0x10)) {
            goto block_78;
        }
        FIELD(D_0023BFBC, s8, 0x3038) = 1;
        D_00720BA3 = 0;
        func_001B6EB0();
        return 1;
    }
    func_001B6EC0();
    func_006AEA40((s32)FIELD(D_0023BFBC, u8, 0x12), D_0023BFBC + 0x12, (s32)FIELD(D_0023BFBC, u8, 5), 0, 1);
    if (temp_s0->unkB98 != 7) {
        goto block_75;
    }
    var_v0_2 = D_0023BFBC + 0x12;
    var_a0 = D_0023BFBC + (((FIELD(D_0023BFBC, u8, 0x12) * 9) + 1) * 0x98) + 0x1D38;
    D_00720B88 = (s32)var_a0;
    if (!(D_00720BE0.pad & 0x10)) {
        goto block_78;
    }
    FIELD(D_0023BFBC, s8, 0x3038) = 1;
    D_00720BA3 = 0;
    func_001B6EB0();
    return 1;
block_75:
    var_v0_2 = D_0023BFBC + 0x12;
    var_a0 = D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (FIELD(D_0023BFBC, u8, 0x12) * 0x98) + 0x20;
    D_00720B88 = (s32)var_a0;
    if (!(D_00720BE0.pad & 0x10)) {
        goto block_78;
    }
    FIELD(D_0023BFBC, s8, 0x3038) = 1;
    D_00720BA3 = 0;
    func_001B6EB0();
    return 1;
block_78:
    if (e->flags == 0) {
        goto block_96;
    }
    if (!(D_00720BE0.pad & 0x20)) {
        goto block_96;
    }
    D_00389745 = 0;
    if (temp_s0->unkB98 != 7) {
        goto block_95;
    }
    D_00389742 = (*var_v0_2 * 9) + 1;
    temp_a1_2 = D_00720BE0.extraCursor * 9;
    temp_v1_3 = temp_a1_2 + 1;
    if (D_00389742 != temp_v1_3) {
        if (D_00389742 == 0x1C) {
            goto block_92;
        }
        if (temp_v1_3 == 0x1C) {
            goto block_92;
        }
        var_v0_4 = (u8 *)temp_s0 + temp_v1_3;
        if (temp_s0->unkC88[0x1C] == 0) {
            func_006B3000(temp_s0, (u8 *)var_v0_4 + 0xC98);
            D_00720BA3 = 0;
            D_0048BF60.unk9F[1] = 1;
            FIELD(D_0023BFBC, s16, 0x3044) = 2;
            FIELD(D_0023BFBC, u8, 0x3038) = 1;
            FIELD(D_0023BFBC, s16, 0x3044) = 0;
            FIELD(D_0023BFBC, u8, 0x3038) = 0;
            D_00720BA3 = 0;
            func_006B9910();
            FIELD(D_0023BFBC, s8, 1) = 0;
            FIELD(D_0023BFBC, s16, 0x3046) = 0;
            return 0;
        }
        func_001B6ED0();
        D_00720BA3 = 0;
        D_0048BF60.unk9F[1] = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 2;
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    var_v0_3 = temp_a1_2 + 2;
    if (D_00389742 == 0x1C) {
        func_006B3000(temp_s0, &temp_s0->unkC88[var_v0_3]);
        D_00720BA3 = 0;
        D_0048BF60.unk9F[1] = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 2;
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    if ((temp_a1_2 + 2) == 0x1C) {
        var_v0_3 = temp_a1_2 + 2;
        func_006B3000(temp_s0, &temp_s0->unkC88[var_v0_3]);
        D_00720BA3 = 0;
        D_0048BF60.unk9F[1] = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 2;
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    if (temp_s0->unkC88[0x1C] == 0) {
        var_v0_3 = temp_a1_2 + 2;
        func_006B3000(temp_s0, &temp_s0->unkC88[var_v0_3]);
        D_00720BA3 = 0;
        D_0048BF60.unk9F[1] = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 2;
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    func_001B6ED0();
    D_00720BA3 = 0;
    D_0048BF60.unk9F[1] = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
    var_v0_3 = temp_a1_2 + 2;
    func_006B3000(temp_s0, &temp_s0->unkC88[var_v0_3]);
    D_00720BA3 = 0;
    D_0048BF60.unk9F[1] = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
    if (D_00389742 == 0x1C) {
        goto block_92;
    }
    if (temp_v1_3 == 0x1C) {
        goto block_92;
    }
    var_v0_4 = (u8 *)temp_s0 + temp_v1_3;
    if (temp_s0->unkC88[0x1C] == 0) {
        func_006B3000(temp_s0, (u8 *)var_v0_4 + 0xC98);
        D_00720BA3 = 0;
        D_0048BF60.unk9F[1] = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 2;
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    func_001B6ED0();
    D_00720BA3 = 0;
    D_0048BF60.unk9F[1] = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
block_92:
    var_v0_4 = (u8 *)temp_s0 + temp_v1_3;
    func_006B3000(temp_s0, (u8 *)var_v0_4 + 0xC98);
    D_00720BA3 = 0;
    D_0048BF60.unk9F[1] = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
block_95:
    D_00389742 = *var_v0_2;
    D_00720BA3 = 0;
    D_0048BF60.unk9F[1] = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 2;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
block_96:
    if (temp_s0->unkB98 == 7) {
        return 1;
    }
    if (temp_s0->unkB98 == 4) {
        return 1;
    }
    if ((func_006B9940(4, temp_s0, temp_s0->unkC88) & 0xFF) != 1) {
        return 1;
    }
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
sw1_3:;
    if (temp_s0->act[0] != 1) {
        FIELD(D_0023BFBC, u8, 0x3038) = 1;
        FIELD(D_0023BFBC, s16, 0x3044) = 0;
        FIELD(D_0023BFBC, u8, 0x3038) = 0;
        D_00720BA3 = 0;
        func_006B9910();
        FIELD(D_0023BFBC, s8, 1) = 0;
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        return 0;
    }
    if (temp_s0->act[1] != 0x25) {
        func_001B43C0((const char *)F2_func_001C1710(0xE));
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    FIELD(D_0023BFBC, s16, 0x3044) = 0;
    FIELD(D_0023BFBC, u8, 0x3038) = 0;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
    func_001B43C0((const char *)F2_func_001C1710(0xE));
    return 1;
sw1_4:;
    if (func_006B9940(3, temp_s0, &temp_s0->unkC88[FIELD(D_0023BFBC, u8, 0x306B)]) == 0) {
        func_001B43C0((const char *)F2_func_001C1710(0xF));
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
    func_001B43C0((const char *)F2_func_001C1710(0xF));
    return 1;
sw1_5:;
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    func_001B6EB0();
    return 1;
sw1_6:;
    temp_a1_3 = FIELD(D_0023BFBC, u8, 0x303F);
    if (temp_a1_3 != 0xB) {
        if (!(D_00720BE0.pad & 0x20)) {
            if (!(D_00720BE0.pad & 0x10)) {
                return 1;
            }
            func_001B6EB0();
            FIELD(D_0023BFBC, u8, 0x3038) += 1;
            *D_00389744 = 1;
            return 1;
        }
        if (temp_a1_3 != 0xB) {
            goto block_121;
        }
        D_00389745 = 0;
        D_00389742 = FIELD(D_0023BFBC, u8, 0x303D);
        func_006B9940(2, temp_s0, (u8 *)temp_s0 + (FIELD(D_0023BFBC, u8, 0x3071) + 1) + 0xC98);
        goto block_122;
    }
    var_v1_2 = D_00720BE0.repeat & 2;
    if (!(D_00720BE0.repeat & 1)) {
        goto block_115;
    }
    if (FIELD(D_0023BFBC, u8, 0x303D) != 1) {
        goto block_114;
    }
    FIELD(D_0023BFBC, u8, 0x303D) = 0;
    func_001B6EC0();
    return 1;
block_114:
    var_v1_2 = D_00720BE0.repeat & 2;
block_115:
    if (var_v1_2 == 0) {
        if (!(D_00720BE0.pad & 0x20)) {
            if (!(D_00720BE0.pad & 0x10)) {
                return 1;
            }
            func_001B6EB0();
            FIELD(D_0023BFBC, u8, 0x3038) += 1;
            *D_00389744 = 1;
            return 1;
        }
        if (temp_a1_3 != 0xB) {
            goto block_121;
        }
        D_00389745 = 0;
        D_00389742 = FIELD(D_0023BFBC, u8, 0x303D);
        func_006B9940(2, temp_s0, (u8 *)temp_s0 + (FIELD(D_0023BFBC, u8, 0x3071) + 1) + 0xC98);
        goto block_122;
    }
    if (FIELD(D_0023BFBC, u8, 0x303D) != 0) {
        if (!(D_00720BE0.pad & 0x20)) {
            if (!(D_00720BE0.pad & 0x10)) {
                return 1;
            }
            func_001B6EB0();
            FIELD(D_0023BFBC, u8, 0x3038) += 1;
            *D_00389744 = 1;
            return 1;
        }
        if (temp_a1_3 != 0xB) {
            goto block_121;
        }
        D_00389745 = 0;
        D_00389742 = FIELD(D_0023BFBC, u8, 0x303D);
        func_006B9940(2, temp_s0, (u8 *)temp_s0 + (FIELD(D_0023BFBC, u8, 0x3071) + 1) + 0xC98);
        goto block_122;
    }
    FIELD(D_0023BFBC, u8, 0x303D) = 1;
    func_001B6EC0();
    return 1;
    if (!(D_00720BE0.pad & 0x20)) {
        if (!(D_00720BE0.pad & 0x10)) {
            return 1;
        }
        func_001B6EB0();
        FIELD(D_0023BFBC, u8, 0x3038) += 1;
        *D_00389744 = 1;
        return 1;
    }
    if (temp_a1_3 != 0xB) {
        goto block_121;
    }
    D_00389745 = 0;
    D_00389742 = FIELD(D_0023BFBC, u8, 0x303D);
    func_006B9940(2, temp_s0, (u8 *)temp_s0 + (FIELD(D_0023BFBC, u8, 0x3071) + 1) + 0xC98);
    goto block_122;
block_121:
    func_006B9940(2, temp_s0, &temp_s0->unkC84[*D_00389740]);
block_122:
    func_001B6EA0();
    FIELD(D_0023BFBC, s16, 0x3048) = 1;
    if (FIELD(D_0023BFBC, u8, 0x303D) != 0) {
        *D_00389744 = 1;
        return 1;
    }
    FIELD(D_0023BFBC, u8, 0x3038) += 1;
    *D_00389744 = 1;
    return 1;
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    func_001B6EB0();
    FIELD(D_0023BFBC, u8, 0x3038) += 1;
    *D_00389744 = 1;
    return 1;
sw1_7:;
    D_00720BA0 = 1;
    FIELD(D_0023BFBC, u8, 0x3038) = 1;
    return 1;
sw1_8:;
    func_006AF4C0();
    func_006AF180((MapScreen *)&D_00720BE0, (s32)FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109), &D_00720BE0.slotCursor);
    func_006AEA40((s32)D_00720BE0.slotCursor, &D_00720BE0.slotCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720BE0.slotCursor * 0x98) + 0x20);
    D_00720B88 = (s32)(D_0023BFBC + ((D_00720BE0.extraCursor + 1) * 0x98) + 0x1D38);
    if (!(D_00720BE0.pad & 0x20)) {
        goto block_137;
    }
    temp_a1_4 = (s16)(temp_s0->unkC84[D_00720BE0.slotCursor]);
    temp_v1_5 = (s16)(FIELD((D_00720BE0.extraCursor + (u8 *)temp_s0), u8, 0xC99));
    if (temp_a1_4 == 0) {
        if (temp_a1_4 != 0) {
            goto block_135;
        }
        if (((s16)(temp_v1_5)) != 0) {
            goto block_135;
        }
        func_006AF4A0();
        func_001B6EB0();
        func_006B9910();
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.extraCursor = 0;
        func_006AF4C0();
        FIELD(D_0023BFBC, s8, 0x306E) = 0;
        return 1;
    }
    if (temp_a1_4 != temp_s0->unkC7C) {
        if (temp_a1_4 != 0) {
            goto block_135;
        }
        if (((s16)(temp_v1_5)) != 0) {
            goto block_135;
        }
        func_006AF4A0();
        func_001B6EB0();
        func_006B9910();
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.extraCursor = 0;
        func_006AF4C0();
        FIELD(D_0023BFBC, s8, 0x306E) = 0;
        return 1;
    }
    func_001B6ED0();
    return 1;
    if (temp_a1_4 != 0) {
        goto block_135;
    }
    if (((s16)(temp_v1_5)) != 0) {
        goto block_135;
    }
    func_006AF4A0();
    func_001B6EB0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] = 0;
    D_00720BE0.extraCursor = 0;
    func_006AF4C0();
    FIELD(D_0023BFBC, s8, 0x306E) = 0;
    return 1;
block_135:
    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_v1_5;
    FIELD((D_00720BE0.extraCursor + (u8 *)temp_s0), s8, 0xC99) = (s8)temp_a1_4;
    func_005C15E0(temp_s0);
    func_001B6EA0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] = 0;
    D_00720BE0.extraCursor = 0;
    func_006AF4C0();
    FIELD(D_0023BFBC, s8, 0x306E) = 0;
    return 1;
block_137:
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    func_001B6EB0();
    func_006AF4A0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] -= 1;
    D_00720B88 = 0;
    D_00720B84 = (s32)(D_0023BFBC + ((D_00720BE0.extraCursor + 1) * 0x98) + 0x1D38);
    return 0;
sw1_9:;
    func_006AF4C0();
    func_006AF180((MapScreen *)&D_00720BE0, (s32)FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109), &D_00720BE0.slotCursor);
    func_006AEA40((s32)D_00720BE0.slotCursor, &D_00720BE0.slotCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    if (!(D_00720BE0.pad & 0x20)) {
        if (!(D_00720BE0.pad & 0x10)) {
            return 1;
        }
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_001B6EB0();
        return 1;
    }
    temp_a2_3 = (s16)(temp_s0->unkC84[D_00720BE0.slotCursor]);
    if (temp_a2_3 != 0) {
        goto block_145;
    }
    temp_v0 = (s16)(FIELD(((D_00720BE0.extraCursor * 9) + (u8 *)temp_s0), u8, 0xC99));
    if (temp_v0 != 0) {
        temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_v0;
        FIELD(((D_00720BE0.extraCursor * 9) + (u8 *)temp_s0), s8, 0xC99) = 0;
        func_005C15E0(temp_s0);
        func_001B6EA0();
        func_006B9910();
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.extraCursor = 0;
        func_006AF4C0();
        FIELD(D_0023BFBC, s8, 0x306E) = 0;
        return 1;
    }
    func_001B6ED0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] = 0;
    D_00720BE0.extraCursor = 0;
    func_006AF4C0();
    FIELD(D_0023BFBC, s8, 0x306E) = 0;
    return 1;
    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_v0;
    FIELD(((D_00720BE0.extraCursor * 9) + (u8 *)temp_s0), s8, 0xC99) = 0;
    func_005C15E0(temp_s0);
    func_001B6EA0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] = 0;
    D_00720BE0.extraCursor = 0;
    func_006AF4C0();
    FIELD(D_0023BFBC, s8, 0x306E) = 0;
    return 1;
block_145:
    temp_v0_2 = D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720BE0.slotCursor * 0x98);
    temp_v1_6 = FIELD(temp_v0_2, u16, 0x22);
    if ((s32)temp_v1_6 < 0x12C) {
        func_001B6ED0();
        return 1;
    }
    if ((s32)temp_v1_6 < 0x12F) {
        var_a1 = 2;
        if (temp_v1_6 == 0x12E) {
            temp_v0_3 = func_006B0990(temp_s0, var_a1);
            if (temp_v0_3 != -1) {
                temp_a1_5 = D_00720BE0.extraCursor * 9;
                temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
                if (temp_a2_3 != 0) {
                    goto block_161;
                }
                var_v1_3 = (s64)temp_a0 << 0x30;
                if (((s16)(temp_a0)) != 0) {
                    if ((var_v1_3 >> 0x30) != 0) {
                        goto block_164;
                    }
                    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                    temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                    func_006AF4A0();
                    FIELD(D_0023BFBC, u8, 0x3038) = 7;
                    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                    func_005C15E0(temp_s0);
                    func_001B6EA0();
                    return 1;
                }
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_001B6EB0();
                return 1;
            }
            func_001B6ED0();
            return 1;
        }
        var_a1 = 1;
        if (temp_v1_6 == 0x12D) {
            temp_v0_3 = func_006B0990(temp_s0, var_a1);
            if (temp_v0_3 != -1) {
                temp_a1_5 = D_00720BE0.extraCursor * 9;
                temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
                if (temp_a2_3 != 0) {
                    goto block_161;
                }
                var_v1_3 = (s64)temp_a0 << 0x30;
                if (((s16)(temp_a0)) != 0) {
                    if ((var_v1_3 >> 0x30) != 0) {
                        goto block_164;
                    }
                    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                    temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                    func_006AF4A0();
                    FIELD(D_0023BFBC, u8, 0x3038) = 7;
                    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                    func_005C15E0(temp_s0);
                    func_001B6EA0();
                    return 1;
                }
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_001B6EB0();
                return 1;
            }
            func_001B6ED0();
            return 1;
        }
        var_a1 = 0;
        if (temp_v1_6 == 0x12C) {
            temp_v0_3 = func_006B0990(temp_s0, var_a1);
            if (temp_v0_3 != -1) {
                temp_a1_5 = D_00720BE0.extraCursor * 9;
                temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
                if (temp_a2_3 != 0) {
                    goto block_161;
                }
                var_v1_3 = (s64)temp_a0 << 0x30;
                if (((s16)(temp_a0)) != 0) {
                    if ((var_v1_3 >> 0x30) != 0) {
                        goto block_164;
                    }
                    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                    temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                    func_006AF4A0();
                    FIELD(D_0023BFBC, u8, 0x3038) = 7;
                    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                    func_005C15E0(temp_s0);
                    func_001B6EA0();
                    return 1;
                }
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_001B6EB0();
                return 1;
            }
            func_001B6ED0();
            return 1;
        }
        func_001B6ED0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    var_a1 = 2;
    if (temp_v1_6 == 0x12E) {
        temp_v0_3 = func_006B0990(temp_s0, var_a1);
        if (temp_v0_3 != -1) {
            temp_a1_5 = D_00720BE0.extraCursor * 9;
            temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
            if (temp_a2_3 != 0) {
                goto block_161;
            }
            var_v1_3 = (s64)temp_a0 << 0x30;
            if (((s16)(temp_a0)) != 0) {
                if ((var_v1_3 >> 0x30) != 0) {
                    goto block_164;
                }
                temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_005C15E0(temp_s0);
                func_001B6EA0();
                return 1;
            }
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_001B6EB0();
            return 1;
        }
        func_001B6ED0();
        return 1;
    }
    var_a1 = 1;
    if (temp_v1_6 == 0x12D) {
        temp_v0_3 = func_006B0990(temp_s0, var_a1);
        if (temp_v0_3 != -1) {
            temp_a1_5 = D_00720BE0.extraCursor * 9;
            temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
            if (temp_a2_3 != 0) {
                goto block_161;
            }
            var_v1_3 = (s64)temp_a0 << 0x30;
            if (((s16)(temp_a0)) != 0) {
                if ((var_v1_3 >> 0x30) != 0) {
                    goto block_164;
                }
                temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_005C15E0(temp_s0);
                func_001B6EA0();
                return 1;
            }
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_001B6EB0();
            return 1;
        }
        func_001B6ED0();
        return 1;
    }
    var_a1 = 0;
    if (temp_v1_6 == 0x12C) {
        temp_v0_3 = func_006B0990(temp_s0, var_a1);
        if (temp_v0_3 != -1) {
            temp_a1_5 = D_00720BE0.extraCursor * 9;
            temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
            if (temp_a2_3 != 0) {
                goto block_161;
            }
            var_v1_3 = (s64)temp_a0 << 0x30;
            if (((s16)(temp_a0)) != 0) {
                if ((var_v1_3 >> 0x30) != 0) {
                    goto block_164;
                }
                temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
                temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
                func_006AF4A0();
                FIELD(D_0023BFBC, u8, 0x3038) = 7;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                func_005C15E0(temp_s0);
                func_001B6EA0();
                return 1;
            }
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_001B6EB0();
            return 1;
        }
        func_001B6ED0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    temp_v0_3 = func_006B0990(temp_s0, var_a1);
    if (temp_v0_3 != -1) {
        temp_a1_5 = D_00720BE0.extraCursor * 9;
        temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
        if (temp_a2_3 != 0) {
            goto block_161;
        }
        var_v1_3 = (s64)temp_a0 << 0x30;
        if (((s16)(temp_a0)) != 0) {
            if ((var_v1_3 >> 0x30) != 0) {
                goto block_164;
            }
            temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
            temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_005C15E0(temp_s0);
            func_001B6EA0();
            return 1;
        }
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_001B6EB0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    temp_v0_3 = func_006B0990(temp_s0, var_a1);
    if (temp_v0_3 != -1) {
        temp_a1_5 = D_00720BE0.extraCursor * 9;
        temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
        if (temp_a2_3 != 0) {
            goto block_161;
        }
        var_v1_3 = (s64)temp_a0 << 0x30;
        if (((s16)(temp_a0)) != 0) {
            if ((var_v1_3 >> 0x30) != 0) {
                goto block_164;
            }
            temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
            temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_005C15E0(temp_s0);
            func_001B6EA0();
            return 1;
        }
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_001B6EB0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    temp_v0_3 = func_006B0990(temp_s0, var_a1);
    if (temp_v0_3 != -1) {
        temp_a1_5 = D_00720BE0.extraCursor * 9;
        temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
        if (temp_a2_3 != 0) {
            goto block_161;
        }
        var_v1_3 = (s64)temp_a0 << 0x30;
        if (((s16)(temp_a0)) != 0) {
            if ((var_v1_3 >> 0x30) != 0) {
                goto block_164;
            }
            temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
            temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_005C15E0(temp_s0);
            func_001B6EA0();
            return 1;
        }
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_001B6EB0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    func_001B6ED0();
    return 1;
    temp_v0_3 = func_006B0990(temp_s0, var_a1);
    if (temp_v0_3 != -1) {
        temp_a1_5 = D_00720BE0.extraCursor * 9;
        temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
        if (temp_a2_3 != 0) {
            goto block_161;
        }
        var_v1_3 = (s64)temp_a0 << 0x30;
        if (((s16)(temp_a0)) != 0) {
            if ((var_v1_3 >> 0x30) != 0) {
                goto block_164;
            }
            temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
            temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
            func_006AF4A0();
            FIELD(D_0023BFBC, u8, 0x3038) = 7;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            func_005C15E0(temp_s0);
            func_001B6EA0();
            return 1;
        }
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_001B6EB0();
        return 1;
    }
    func_001B6ED0();
    return 1;
    temp_a1_5 = D_00720BE0.extraCursor * 9;
    temp_a0 = (s16)(FIELD((temp_a1_5 + (u8 *)temp_s0), u8, 0xC99));
    if (temp_a2_3 != 0) {
        goto block_161;
    }
    var_v1_3 = (s64)temp_a0 << 0x30;
    if (((s16)(temp_a0)) != 0) {
        if ((var_v1_3 >> 0x30) != 0) {
            goto block_164;
        }
        temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
        temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
        func_006AF4A0();
        FIELD(D_0023BFBC, u8, 0x3038) = 7;
        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
        func_005C15E0(temp_s0);
        func_001B6EA0();
        return 1;
    }
    func_006AF4A0();
    FIELD(D_0023BFBC, u8, 0x3038) = 7;
    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    func_001B6EB0();
    return 1;
block_161:
    var_v1_3 = (s64)temp_a0 << 0x30;
    if ((var_v1_3 >> 0x30) != 0) {
        goto block_164;
    }
    temp_s0->unkC84[D_00720BE0.slotCursor] = (u8)temp_a0;
    temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
    func_006AF4A0();
    FIELD(D_0023BFBC, u8, 0x3038) = 7;
    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    func_005C15E0(temp_s0);
    func_001B6EA0();
    return 1;
block_164:
    if (FIELD((D_0023BFBC + ((temp_a1_5 + 1) * 0x98)), u16, 0x1D3A) != FIELD(((u8 *)temp_v0_2 + 0x20), u16, 2)) {
        func_001B6ED0();
        return 1;
    }
    temp_s0->unkC84[D_00720BE0.slotCursor] = 0;
    temp_s0->unkC88[temp_v0_3] = (u8)temp_a2_3;
    func_006AF4A0();
    FIELD(D_0023BFBC, u8, 0x3038) = 7;
    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    func_005C15E0(temp_s0);
    func_001B6EA0();
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    func_006AF4A0();
    FIELD(D_0023BFBC, u8, 0x3038) = 7;
    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    func_001B6EB0();
    return 1;
    func_001B6ED0();
    return 1;
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    func_006AF4A0();
    FIELD(D_0023BFBC, u8, 0x3038) = 7;
    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
    func_001B6EB0();
    return 1;
sw1_10:;
    func_006AF4C0();
    D_00720BA2 = 0;
    if (func_006AF0C0((MapScreen *)&D_00720BE0, D_0023BFBC + 0x12, (s32)FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109)) != 1) {
        goto block_171;
    }
    func_001B6EC0();
block_171:
    func_006AEA40((s32)FIELD(D_0023BFBC, u8, 0x12), D_0023BFBC + 0x12, (s32)FIELD(D_0023BFBC, u8, 5), 0, 1);
    D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (FIELD(D_0023BFBC, u8, 0x12) * 0x98) + 0x20);
    D_00720B88 = (s32)(D_0023BFBC + ((D_00720BE0.extraCursor + 1) * 0x98) + 0x1D38);
    if (!(D_00720BE0.pad & 0x20)) {
        if (!(D_00720BE0.pad & 0x10)) {
            return 1;
        }
        func_001B6EB0();
        D_00720BA3 = 0;
        D_00720B92 = 0;
        D_00720B88 = 0;
        D_00720B84 = (s32)(D_0023BFBC + 0x1D38);
        func_006AF4A0();
        func_006B9910();
        FIELD(D_0023BFBC, s16, 0x3046) = 0;
        D_00720BE0.unk0[2] -= 1;
        D_00720B88 = 0;
        D_00720B84 = (s32)(D_0023BFBC + ((D_00720BE0.extraCursor + 1) * 0x98) + 0x1D38);
        return 0;
    }
    D_00389742 = FIELD(D_0023BFBC, u8, 0x12);
    func_006B9940(4, temp_s0, (u8 *)temp_s0 + (D_00720BE0.extraCursor + 1) + 0xC98);
    D_00720BA3 = 0;
    D_00720B92 = 0;
    D_00720B88 = 0;
    D_00720B84 = (s32)(D_0023BFBC + 0x1D38);
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] = 0;
    D_00720BE0.extraCursor = 0;
    func_006AF4C0();
    FIELD(D_0023BFBC, s8, 0x306E) = 0;
    return 1;
    if (!(D_00720BE0.pad & 0x10)) {
        return 1;
    }
    func_001B6EB0();
    D_00720BA3 = 0;
    D_00720B92 = 0;
    D_00720B88 = 0;
    D_00720B84 = (s32)(D_0023BFBC + 0x1D38);
    func_006AF4A0();
    func_006B9910();
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    D_00720BE0.unk0[2] -= 1;
    D_00720B88 = 0;
    D_00720B84 = (s32)(D_0023BFBC + ((D_00720BE0.extraCursor + 1) * 0x98) + 0x1D38);
    return 0;
    return 1;
    D_00720BA3 = 0;
    func_006B9910();
    FIELD(D_0023BFBC, s8, 1) = 0;
    FIELD(D_0023BFBC, s16, 0x3046) = 0;
    return 0;
}
#endif
#endif

extern s8 D_0023B228[];         /* by character: its extra slots */

#ifdef NON_MATCHING
/* The cursor's item is the one drawn. */
static void pickCursorItem(void) {
    IM.item = &MW->items[MW->player][IM.cur.idx];
    SCR.unk33B4 = IM.item != NULL;
}

/* Opens the action list of the item under the cursor. */
static void openList(DrawObjFull *o, u8 list) {
    SCR.unk5[0] = list;
    ACT[1] = 0;
    ACT[4] = 1;
    func_005C2250(o);
    func_006B9910();
    MW->step = 0;
    IM.list = list;
    IM.choice = 0;
    IM.listShown = 1;
}

/* To the extra slots, the cursor on the first. */
static void openExtra(DrawObjFull *o) {
    SCR.unk0[2] = 2;
    SCR.extraCursor = 0;
    func_006AEA40(SCR.extraCursor, &SCR.extraCursor, MW->player, 2, 0);
    IM.item = &MW->extra[IM.cur.idx + 1];
    func_006AF4A0();
    IM.extras = func_006AF450(o->unkB98);
}

/* The four slots (D_00720BE0.unk0[1] 1). */
static void slotsInput(DrawObjFull *o) {
    MapScreen *m = &SCR;
    MenuItem *e;
    s32 last;
    s32 k;
    s32 n;
    s32 i;

    switch (m->unk0[2]) {
    case 0:
        if (m->pad & 0x8010) {
            func_006AE930();
            return;
        }
        if (m->pad & 0x400) {
            m->unk33C0 = 1;
            return;
        }
        if (m->pad & 0x800) {
            m->unk33C0 = 2;
            return;
        }
        last = ACT[0];
        func_006AF180(m, MW->slots[MW->player], ACT);
        if ((m->pad & 2) && last == ACT[0] && MW->player == ME) {
            m->unk0[1] = 2;
            m->unk0[2] = 0;
            m->extraCursor = 0;
            MW->onExtra = 0;
            func_001B6EC0();
            return;
        }
        if ((m->pad & 0xC) && last == ACT[0]) {
            k = func_006B3200(m->pad);
            if (k != -1 && k != MW->player) {
                MW->player = k;
                func_006B1C60();
                return;
            }
        }
        func_006AEA40(ACT[0], &m->cursor, MW->player, 0, 0);
        pickCursorItem();
        if (m->pad & 0x20) {
            if (MW->player != ME) {
                if (IM.item->flags == 0) {
                    func_001B6ED0();
                    return;
                }
                SCR.unk5[0] = func_001AF500() == 0 ? 0x11 : 0xF;
                ACT[1] = 0;
                ACT[4] = 1;
                func_006B9910();
                MW->step = 0;
                IM.choice = 0;
                IM.listShown = 1;
                SCR.action = SCR.unk5[0];
                IM.list = SCR.unk5[0];
                m->unk0[2] = 1;
                if (IM.dropped[MW->player] == 1) {
                    ACT[5] = 0;
                    SCR.unk5[0] = 0x10;
                    SCR.action = 0x10;
                    IM.list = 0x10;
                }
                func_001B6EE0();
                return;
            }
            k = func_006AEE70(m->cursor, 0);
            if (k == 0) {
                func_001B6ED0();
                return;
            }
            openList(o, k);
            m->unk0[2] = 1;
            func_001B6EE0();
            return;
        }
        if ((m->pad & 0x100) && MW->player == ME) {
            /* drops it at once */
            k = func_006AEE70(m->cursor, 0);
            if (k == 0) {
                return;
            }
            if (func_005C6120(k, 6) == 0 || func_005C0F30(o, 6) != 0) {
                func_001B6ED0();
                return;
            }
            o->unkC7F = IM.item->index;
            o->act[0] = 1;
            o->act[1] = 0x24;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            func_006AE930();
            if (D_00306590.unk2C != 1) {
                *(u32 *)&D_0048BF60.unkC0 &= ~0x100;
            }
        }
        break;
    case 1:
        pickCursorItem();
        e = IM.item;
        i = e->index;
        k = e->flags;
        n = e->id;
        if (func_006AFBE0(e) == 0) {
            m->unk0[2] = 0;
            IM.listShown = 0;
            return;
        }
        if (IM.item->flags == 0 && SCR.unk5[0] == 0x10) {
            return;
        }
        if (func_006B1CB0(k, i, n) != 0) {
            actionsOver();
            m->unk0[2] = 0;
            IM.listShown = 0;
        }
        break;
    case 2:
        /* picking an item up with the slots full: the one to give up, or to combine it with */
        if (D_0048BF60.unkB4[0] >= 2) {
            if (MW->room == 0 || m->combine == 0) {
                return;
            }
            if ((m->pad & 4) && m->combineSel == 0) {
                m->combineSel = 1;
                func_001B6E80(0xB, 0);
            } else if ((m->pad & 8) && m->combineSel == 1) {
                m->combineSel = 0;
                func_001B6E80(0xB, 0);
            }
            D_0048BF60.unkB4[1] = m->combineSel;
            return;
        }
        last = ACT[0];
        if (last != 4) {
            func_006AF180(m, MW->slots[MW->player], ACT);
            if ((m->pad & 2) && o->unkB98 >= 6 && ACT[0] >= 2 && last == ACT[0]) {
                ACT[0] = 4;
                func_001B6EC0();
                return;
            }
        } else if (m->pad & 1) {
            ACT[0] = last - 1;
            func_001B6EC0();
            return;
        }
        func_006AEA40(ACT[0], &m->cursor, MW->player, 0, 0);
        k = ACT[0];
        if (k < 4) {
            pickCursorItem();
        }
        if (k == 4) {
            MW->room = 1;
            IM.item = &MW->extra[k - 4];
            return;
        }
        m->combine = 0;
        if (k < 4) {
            /* room once this one is given up (as the original counts, from the cursor on) */
            e = IM.item;
            n = 0;
            for (i = 0; i < MW->slots[MW->player]; i++, e++) {
                if (e->flags != 0) {
                    n += (e->flags & 0x80) ? 2 : 1;
                }
            }
            e = &MW->items[MW->player][k];
            n++;
            if (e->flags != 0) {
                n--;
            }
            if (e->flags & 0x80) {
                n--;
            }
            MW->room = !(MW->slots[MW->player] < n);
            if (func_00583880(e->slot, o->unkC7A) == 4) {
                m->combine = 1;
            }
        }
        if (D_0048BF60.unkB4[0] != m->combine) {
            D_0048BF60.unkB4[0] = m->combine;
        }
        break;
    }
}

/* The extra slots (D_00720BE0.unk0[1] 2). */
static void extraInput(DrawObjFull *o) {
    MapScreen *m = &SCR;
    s32 k;
    s32 i;
    s32 f;
    s32 id;

    switch (m->unk0[2]) {
    case 0:
        if (m->pad & 0x400) {
            m->unk33C0 = 1;
            return;
        }
        if (m->pad & 0x800) {
            m->unk33C0 = 2;
            return;
        }
        IM.where = 1;
        func_006AEA40(m->extraCursor, &m->extraCursor, MW->player, 1, 0);
        IM.item = &MW->extra[IM.cur.idx];
        MW->extraSlot = IM.cur.idx;
        if (m->pad & 0x8010) {
            func_006AE930();
            return;
        }
        if (m->pad & 0x20) {
            k = func_006AEE70(m->extraCursor, 1);
            if (k != 0) {
                if (o->unkB98 >= 4) {
                    openExtra(o);
                } else {
                    openList(o, k);
                    m->unk0[2] = 1;
                }
                func_001B6EE0();
            } else if (MW->extra[0].flags != 0 && o->unkB98 >= 4) {
                MW->onExtra = 1;
                openExtra(o);
                func_001B6EE0();
            } else {
                func_001B6ED0();
            }
            return;
        }
        if (m->pad & 1) {
            m->unk0[1] = 1;
            m->unk0[2] = 0;
            func_001B6EC0();
            return;
        }
        func_006B9930(o, m->pad, m->repeat);
        break;
    case 1:
        IM.where = 1;
        if (func_006B0A40(IM.item) == 0) {
            m->unk0[2] = 0;
            IM.listShown = 0;
        }
        break;
    case 2:
        if (m->pad & 0x400) {
            m->unk33C0 = 1;
            return;
        }
        if (m->pad & 0x800) {
            m->unk33C0 = 2;
            return;
        }
        IM.where = 2;
        IM.extras = D_0023B228[o->unkB98];
        func_006AF180(m, IM.extras, &m->extraCursor);
        func_006AEA40(m->extraCursor, &m->extraCursor, MW->player, 2, 0);
        MW->extraSlot = IM.cur.idx + 1;
        if (o->unkB98 == 7) {
            IM.item = &MW->extra[IM.cur.idx * 9 + 1];
        } else {
            IM.item = &MW->extra[IM.cur.idx + 1];
        }
        SCR.unk33B4 = o->unkB98 >= 6 && IM.item != NULL;
        if (m->pad & 0x10) {
            m->unk0[2] = 0;
            m->extraCursor = 0;
            SCR.unk33B4 = 0;
            func_006AF4C0();
            MW->onExtra = 0;
            func_001B6EB0();
            return;
        }
        if (m->pad & 0x20) {
            switch (o->unkB98) {
            case 7:
                if (IM.item->flags != 0) {
                    k = 0xB;
                } else {
                    k = 0;
                    func_001B6ED0();
                }
                break;
            case 6:
                k = 0xA;
                break;
            default:
                k = func_006AEE70(m->extraCursor + 1, 1);
                break;
            }
            if (k != 0) {
                openList(o, k);
                m->unk0[2] = 3;
                func_001B6EE0();
            }
        }
        break;
    case 3:
        SCR.unk33B4 = o->unkB98 >= 6 && IM.item != NULL;
        IM.where = 2;
        id = IM.item->id;
        i = IM.item->index;
        f = IM.item->flags;
        if (func_006B0A40(IM.item) == 0) {
            m->unk0[2] = 2;
            IM.listShown = 0;
            return;
        }
        if (SCR.unk5[0] == 0xA || SCR.unk5[0] == 0xE || func_006B1CB0(f, i, id) == 0) {
            return;
        }
        m->unk0[2] = 2;
        func_006AEA40(m->extraCursor, &m->extraCursor, MW->player, 2, 0);
        IM.item = &MW->extra[IM.cur.idx + 1];
        func_006AF4A0();
        IM.other = NULL;
        actionsOver();
        IM.listShown = 0;
        break;
    }
}
#endif

/* The item page's input (D_00720BE0.unk0[1]: 0 set up, 1 the four slots, 2 the extra ones). */
void func_006B1D00(void);
#ifdef NON_MATCHING   /* first draft (one function in the original) */
#ifndef VERSION_F2
void func_006B1D00(void) {
    MapScreen *m = &SCR;
    DrawObjFull *o;
    ItemInfo *info;
    s32 k;
    s32 old;

    switch (m->unk0[1]) {
    case 0:
        memset(&IM, 0, sizeof(ItemMenu));
        memset(MW, 0, sizeof(MenuWork));
        MW->player = ME;
        for (k = 0; k < 4; k++) {
            MW->slots[k] = 4;
        }
        ACT[0] = 0;
        m->cursor = 0;
        o = &D_00476DD0[MW->player];
        m->unk0[1] = 1;
        if (o->unk54F == 9) {
            /* picking an item up */
            m->unk0[2] = 2;
            D_0048BF60.unkB4[0] = 0;
            D_0048BF60.unkB4[1] = 0;
            m->combine = 0;
            m->combineSel = 0;
            MW->pickup.flags = 0;
            MW->pickup.id = o->unkC7A;
            info = func_00583E30(MW->pickup.id);
            MW->pickup.iflags = info->flags;
            MW->pickup.unk4F = info->unkC;
            func_006ADE30(&D_003967D0[MW->pickup.id], &MW->pickup);
            for (k = 0; k < MW->slots[MW->player]; k++) {
                if (o->unkC84[k] == 0) {
                    break;
                }
            }
            ACT[0] = k == MW->slots[MW->player] ? 0 : k;
            m->cursor = ACT[0];
        } else {
            m->unk0[2] = 0;
        }
        IM.unk0 = 1;
        for (k = 0; k < 4; k++) {
            MW->shown[k] = 0xFF;
        }
        func_006AF4C0();
        break;
    case 1:
        IM.where = 0;
        func_006B95C0();
        old = MW->player;
        func_006AD910();
        if (MW->player != old) {
            func_006B1C60();
            return;
        }
        IM.curShown = 1;
        o = &D_00476DD0[MW->player];
        func_006AE0F0(MW->player);
        if (m->unk0[2] != 2) {
            IM.item = &MW->items[MW->player][IM.cur.idx];
        } else {
            MW->pickup.flags = 1;
        }
        slotsInput(o);
        break;
    case 2:
        SCR.unk33B4 = 0;
        IM.curShown = 1;
        func_006AE0F0(MW->player);
        extraInput(&D_00476DD0[MW->player]);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389741;
extern u8 D_00389744[];
extern u8 D_00389745;
extern u8 D_00720B82;
extern s32 D_00720B84;
extern s32 D_00720B88;
extern u8 D_00720B8C;
extern u8 D_00720B98;
extern u8 D_00720B9F;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA2;
extern u8 D_00720BA3;
extern u8 D_00720BE1;
extern u8 D_00720BE5;
extern s8 D_00723F94;
extern u8 D_00723F96;
extern u8 D_00723F97;

void func_006B1D00(void) {
    DrawObjFull *temp_s1;
    DrawObjFull *temp_s1_2;
    DrawObjFull *temp_s2_5;
    ItemInfo *temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a4;
    s32 var_s1;
    s32 var_v0;
    s32 var_v1;
    u16 temp_s2_6;
    u16 temp_s3;
    u8 *temp_s2;
    u8 temp_a0;
    u8 temp_a0_3;
    u8 temp_a1;
    u8 temp_a2;
    u8 temp_a5;
    u8 temp_s1_3;
    u8 temp_s1_4;
    u8 temp_s2_2;
    u8 temp_s2_3;
    u8 temp_s2_4;
    u8 temp_s3_2;
    u8 temp_v1;
    u8 var_v0_2;
    u8 *temp_a0_2;

    u8 *var_v1_2;

    switch (D_00720BE1) {
    case 0:
        memset(&D_00720B80, 0, 0x5C);
        memset(D_0023BFBC, 0, 0x3138);
        FIELD(D_0023BFBC, u8, 5) = (u8)D_0048BF60.unk1D;
        FIELD(D_0023BFBC, s8, 0x3109) = 4;
        FIELD(D_0023BFBC, s8, 0x310A) = 4;
        FIELD(D_0023BFBC, s8, 0x310B) = 4;
        FIELD(D_0023BFBC, s8, 0x310C) = 4;
        *D_00389740 = 0;
        D_00720BE0.cursor = 0;
        temp_s1 = &D_00476DD0[FIELD(D_0023BFBC, u8, 5)];
        if (temp_s1->unk54F == 9) {
            D_00720BE0.unk0[1] = 1;
            D_00720BE0.unk0[2] = 2;
            D_0048BF60.unkB4[0] = 0;
            D_0048BF60.unkB4[1] = 0;
            D_00723F96 = 0;
            D_00723F97 = 0;
            FIELD(D_0023BFBC, s8, 0x1CA0) = 0;
            FIELD(D_0023BFBC, s16, 0x1CA2) = (s16)temp_s1->unkC7A;
            temp_s2 = D_0023BFBC + 0x1CA0;
            temp_v0 = func_00583E30((u8)FIELD(D_0023BFBC, s8, 0x1CA2));
            FIELD(temp_s2, s32, 0x48) = (s32)temp_v0->flags;
            FIELD(temp_s2, s8, 0x4F) = (s8)temp_v0->unkC;
            func_006ADE30(&D_003967D0[FIELD(temp_s2, u16, 2)], (MenuItem *) temp_s2);
            temp_a1 = FIELD(D_0023BFBC, u8, 5);
            var_a3 = 0;
loop_8:
            if (var_a3 >= (s32)FIELD(&D_0023BFBC[temp_a1], u8, 0x3109)) {
            } else if (temp_s1->unkC84[var_a3] != 0) {
                var_a3 += 1;
                goto loop_8;
            }
            if (var_a3 == FIELD(&D_0023BFBC[temp_a1], u8, 0x3109)) {
                *D_00389740 = 0;
            } else {
                *D_00389740 = (u8)var_a3;
            }
            D_00720BE0.cursor = *D_00389740;
        } else {
            D_00720BE0.unk0[1] = 1;
            D_00720BE0.unk0[2] = 0;
        }
        var_a1 = 0;
        D_00720B80.unk0 = 1;
        do {
            FIELD(&D_0023BFBC[var_a1], s8, 0x14) = 0xFF;
            var_a1 += 1;
        } while (var_a1 < 4);
        func_006AF4C0();
        break;
    case 1:
        D_00720B98 = 0;
        func_006B95C0();
        temp_a5 = FIELD(D_0023BFBC, u8, 5);
        func_006AD910();
        temp_a0 = FIELD(D_0023BFBC, u8, 5);
        if (temp_a0 != temp_a5) {
            func_006B1C60();
            return;
        }
        D_00720BA2 = 1;
        temp_s1_2 = &D_00476DD0[temp_a0];
        func_006AE0F0((s32)FIELD(D_0023BFBC, u8, 5));
        if (D_00720BE0.unk0[2] != 2) {
            D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720B8C * 0x98) + 0x20);
        } else {
            FIELD(D_0023BFBC, s8, 0x1CA0) = 1;
        }
        switch (D_00720BE0.unk0[2]) {
        case 0:
            if (D_00720BE0.pad & 0x8010) {
                func_006AE930();
                return;
            }
            if (D_00720BE0.pad & 0x400) {
                D_00720BE0.unk33C0 = 1;
                return;
            }
            if (D_00720BE0.pad & 0x800) {
                D_00720BE0.unk33C0 = 2;
                return;
            }
            temp_s2_2 = *D_00389740;
            func_006AF180((MapScreen *)&D_00720BE0, (s32)FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109), D_00389740);
            var_v0 = D_00720BE0.pad & 0xC;
            if (D_00720BE0.pad & 2) {
                if ((temp_s2_2 == *D_00389740) && (FIELD(D_0023BFBC, u8, 5) == D_0048BF60.unk1D)) {
                    D_00720BE0.unk0[1] = 2;
                    D_00720BE0.unk0[2] = 0;
                    D_00720BE0.extraCursor = 0;
                    FIELD(D_0023BFBC, s8, 0x306E) = 0;
                    func_001B6EC0();
                    return;
                }
                var_v0 = D_00720BE0.pad & 0xC;
                goto block_41;
            }
block_41:
            if ((var_v0 != 0) && (temp_s2_2 == *D_00389740)) {
                temp_v0_2 = func_006B3200(D_00720BE0.pad);
                if ((temp_v0_2 != -1) && (temp_v0_2 != FIELD(D_0023BFBC, u8, 5))) {
                    FIELD(D_0023BFBC, u8, 5) = (u8)temp_v0_2;
                    func_006B1C60();
                    return;
                }
            }
            func_006AEA40((s32) *D_00389740, &D_00720BE0.cursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
            D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720B8C * 0x98) + 0x20);
            if (D_00720B84 != 0) {
                D_00723F94 = 1;
            } else {
                D_00723F94 = 0;
            }
            if (D_00720BE0.pad & 0x20) {
                if (FIELD(D_0023BFBC, u8, 5) != D_0048BF60.unk1D) {
                    if (FIELD(D_00720B84, u8, 0) != 0) {
                        if (func_001AF500() == 0) {
                            var_v0_2 = 0x11;
                        } else {
                            var_v0_2 = 0xF;
                        }
                        D_00720BE5 = var_v0_2;
                        D_00389741 = 0;
                        *D_00389744 = 1;
                        func_006B9910();
                        FIELD(D_0023BFBC, s8, 0x3038) = 0;
                        D_00720B82 = 0;
                        D_00720BA0 = 1;
                        D_00723F98 = D_00720BE5;
                        D_00720BA1 = D_00720BE5;
                        D_00720BE0.unk0[2] = 1;
                        if (D_00720BD5[FIELD(D_0023BFBC, u8, 5)] == 1) {
                            D_00389745 = 0;
                            D_00720BE5 = 0x10;
                            D_00723F98 = 0x10;
                            D_00720BA1 = 0x10;
                        }
                        func_001B6EE0();
                        return;
                    }
                    func_001B6ED0();
                    return;
                }
                temp_v0_3 = func_006AEE70((s32)D_00720BE0.cursor, 0);
                if (temp_v0_3 != 0) {
                    D_00720BE5 = (u8)temp_v0_3;
                    D_00389741 = 0;
                    *D_00389744 = 1;
                    func_005C2250(temp_s1_2);
                    func_006B9910();
                    FIELD(D_0023BFBC, s8, 0x3038) = 0;
                    D_00720BA1 = (u8)temp_v0_3;
                    D_00720B82 = 0;
                    D_00720BA0 = 1;
                    D_00720BE0.unk0[2] = 1;
                    func_001B6EE0();
                    return;
                }
                func_001B6ED0();
                return;
            }
            if ((D_00720BE0.pad & 0x100) && (FIELD(D_0023BFBC, u8, 5) == D_0048BF60.unk1D)) {
                temp_v0_4 = func_006AEE70((s32)D_00720BE0.cursor, 0);
                if (temp_v0_4 != 0) {
                    if ((func_005C6120(temp_v0_4 & 0xFF, 6) != 0) && (func_005C0F30(temp_s1_2, 6) == 0)) {
                        temp_s1_2->unkC7F = FIELD(D_00720B84, u8, 1);
                        temp_s1_2->act[0] = 1;
                        temp_s1_2->act[1] = 0x24;
                        temp_s1_2->act[2] = 0;
                        temp_s1_2->act[3] = 0;
                        func_00635920(temp_s1_2);
                        func_0064C620(temp_s1_2, 1);
                        func_006AE930();
                        D_0048BF60.unkC0 &= ~0x100;
                        return;
                    }
                    func_001B6ED0();
                    return;
                }
            }
            break;
        case 1:
            D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720B8C * 0x98) + 0x20);
            if (D_00720B84 != 0) {
                D_00723F94 = 1;
            } else {
                D_00723F94 = 0;
            }
            temp_s3 = FIELD(D_00720B84, u16, 2);
            temp_s1_3 = FIELD(D_00720B84, u8, 1);
            temp_s2_3 = FIELD(D_00720B84, u8, 0);
            if (func_006AFBE0((MenuItem *) D_00720B84) == 0) {
                D_00720BE0.unk0[2] = 0;
                goto block_196;
            }
            if (FIELD(D_00720B84, u8, 0) == 0) {
                if (D_00720BE5 != 0x10) {
                    goto block_78;
                }
            } else {
block_78:
                if (func_006B1CB0((s32)temp_s2_3, (s32)temp_s1_3, (s32)temp_s3) != 0) {
                    D_00720BA3 = 0;
                    func_006B9910();
                    FIELD(D_0023BFBC, s8, 1) = 0;
                    FIELD(D_0023BFBC, s16, 0x3046) = 0;
                    D_00720BE0.unk0[2] = 0;
block_196:
                    D_00720BA0 = 0;
                }
            }
            break;
        case 2:
            if ((s32)D_0048BF60.unkB4[0] < 2) {
                temp_s2_4 = *D_00389740;
                if (temp_s2_4 != 4) {
                    func_006AF180((MapScreen *)&D_00720BE0, (s32)FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109), D_00389740);
                    if ((D_00720BE0.pad & 2) && ((s32)temp_s1_2->unkB98 >= 6) && ((s32) *D_00389740 >= 2) && (temp_s2_4 == *D_00389740)) {
                        *D_00389740 = 4;
                        func_001B6EC0();
                        return;
                    }
                    goto block_89;
                }
                if (D_00720BE0.pad & 1) {
                    *D_00389740 = temp_s2_4 - 1;
                    func_001B6EC0();
                    return;
                }
block_89:
                func_006AEA40((s32) *D_00389740, &D_00720BE0.cursor, (s32)FIELD(D_0023BFBC, u8, 5), 0, 0);
                if ((s32) *D_00389740 < 4) {
                    D_00720B84 = (s32)(D_0023BFBC + (FIELD(D_0023BFBC, u8, 5) * 0x720) + (D_00720B8C * 0x98) + 0x20);
                    if (D_00720B84 != 0) {
                        D_00723F94 = 1;
                    } else {
                        D_00723F94 = 0;
                    }
                }
                if (*D_00389740 == 4) {
                    D_00720BE0.combine = 0;
                    if (D_0048BF60.unkB4[0] != D_00720BE0.combine) {
                        D_0048BF60.unkB4[0] = D_00720BE0.combine;
                    }
                    FIELD(D_0023BFBC, u8, 0x306A) = 1;
                    D_00720B84 = (s32)(D_0023BFBC + ((*D_00389740 - 4) * 0x98) + 0x1D38);
                    return;
                }
                if ((s32) *D_00389740 < 4) {
                    var_a4 = D_00720B84;
                    var_a3_2 = 0;
                    temp_v1 = FIELD(D_0023BFBC, u8, 5);
                    var_a1_2 = 0;
                    while (var_a3_2 < (s32)FIELD(&D_0023BFBC[temp_v1], u8, 0x3109)) {
                        temp_a2 = FIELD(var_a4, u8, 0);
                        if (temp_a2 != 0) {
                            if (temp_a2 & 0xFF & 0x80) {
                                var_a1_2 += 2;
                            } else {
                                var_a1_2 += 1;
                            }
                        }
                        var_a4 += 0x98;
                        var_a3_2 += 1;
                    }
                    temp_a0_2 = D_0023BFBC + (temp_v1 * 0x720) + ((*D_00389740 & 0xFF) * 0x98);
                    temp_a0_3 = FIELD(temp_a0_2, u8, 0x20);
                    var_a1_3 = var_a1_2 + 1;
                    if (temp_a0_3 != 0) {
                        var_a1_3 -= 1;
                    }
                    if (temp_a0_3 & 0xFF & 0x80) {
                        var_a1_3 -= 1;
                    }
                    if ((s32)FIELD(&D_0023BFBC[temp_v1], u8, 0x3109) < var_a1_3) {
                        FIELD(D_0023BFBC, u8, 0x306A) = 0;
                    } else {
                        FIELD(D_0023BFBC, u8, 0x306A) = 1;
                    }
                    D_00720BE0.combine = 0;
                    if (((s16)(func_00583880(FIELD(((u8 *)temp_a0_2 + 0x20), u8, 0x4C), temp_s1_2->unkC7A))) == 4) {
                        D_00720BE0.combine = 1;
                    }
                    if (D_0048BF60.unkB4[0] != D_00720BE0.combine) {
                        D_0048BF60.unkB4[0] = D_00720BE0.combine;
                        return;
                    }
                } else {
                    D_00720BE0.combine = 0;
                    if (D_0048BF60.unkB4[0] != D_00720BE0.combine) {
                        D_0048BF60.unkB4[0] = D_00720BE0.combine;
                        return;
                    }
                }
            } else if ((FIELD(D_0023BFBC, u8, 0x306A) != 0) && (D_00723F96 != 0)) {
                var_v1 = D_00720BE0.pad & 8;
                if (D_00720BE0.pad & 4) {
                    if (D_00720BE0.combineSel == 0) {
                        D_00720BE0.combineSel = 1;
                        func_001B6E80(0xB, 0);
                    } else {
                        var_v1 = D_00720BE0.pad & 8;
                        goto block_126;
                    }
                } else {
block_126:
                    if ((var_v1 != 0) && (D_00720BE0.combineSel == 1)) {
                        D_00720BE0.combineSel = 0;
                        func_001B6E80(0xB, 0);
                    }
                }
                D_0048BF60.unkB4[1] = D_00720BE0.combineSel;
                return;
            }
            break;
        }
        break;
    case 2:
        D_00723F94 = 0;
        D_00720BA2 = 1;
        func_006AE0F0((s32)FIELD(D_0023BFBC, u8, 5));
        temp_s2_5 = &D_00476DD0[FIELD(D_0023BFBC, u8, 5)];
        switch (D_00720BE0.unk0[2]) {
        case 0:
            if (D_00720BE0.pad & 0x400) {
                D_00720BE0.unk33C0 = 1;
                return;
            }
            if (D_00720BE0.pad & 0x800) {
                D_00720BE0.unk33C0 = 2;
                return;
            }
            D_00720B98 = 1;
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 1, 0);
            D_00720B84 = (s32)(D_0023BFBC + (D_00720B8C * 0x98) + 0x1D38);
            FIELD(D_0023BFBC, u8, 0x306B) = (u8)D_00720B8C;
            if (D_00720BE0.pad & 0x8010) {
                func_006AE930();
                return;
            }
            if (D_00720BE0.pad & 0x20) {
                temp_v0_5 = func_006AEE70((s32)D_00720BE0.extraCursor, 1);
                if (temp_v0_5 != 0) {
                    if ((s32)temp_s2_5->unkB98 >= 4) {
                        D_00720BE0.unk0[2] = 2;
                        D_00720BE0.extraCursor = 0;
                        func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 2, 0);
                        D_00720B84 = (s32)(D_0023BFBC + ((D_00720B8C + 1) * 0x98) + 0x1D38);
                        func_006AF4A0();
                        D_00720B9F = func_006AF450((s32)temp_s2_5->unkB98);
                    } else {
                        D_00720BE5 = (u8)temp_v0_5;
                        D_00389741 = 0;
                        *D_00389744 = 1;
                        func_005C2250(temp_s2_5);
                        func_006B9910();
                        FIELD(D_0023BFBC, s8, 0x3038) = 0;
                        D_00720BA1 = (u8)temp_v0_5;
                        D_00720B82 = 0;
                        D_00720BA0 = 1;
                        D_00720BE0.unk0[2] = 1;
                    }
                    func_001B6EE0();
                } else if ((FIELD(D_0023BFBC, u8, 0x1D38) != 0) && ((s32)temp_s2_5->unkB98 >= 4)) {
                    FIELD(D_0023BFBC, s8, 0x306E) = 1;
                    D_00720BE0.unk0[2] = 2;
                    D_00720BE0.extraCursor = 0;
                    func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 2, 0);
                    D_00720B84 = (s32)(D_0023BFBC + ((D_00720B8C + 1) * 0x98) + 0x1D38);
                    func_006AF4A0();
                    D_00720B9F = func_006AF450((s32)temp_s2_5->unkB98);
                    func_001B6EE0();
                } else {
                    func_001B6ED0();
                }
                return;
            }
            if (D_00720BE0.pad & 1) {
                D_00720BE0.unk0[1] = 1;
                D_00720BE0.unk0[2] = 0;
                func_001B6EC0();
                return;
            }
            func_006B9930(temp_s2_5, (s32)D_00720BE0.pad, (s32)D_00720BE0.repeat);
            break;
        case 1:
            D_00720B98 = 1;
            if (func_006B0A40((MenuItem *) D_00720B84) == 0) {
                D_00720BE0.unk0[2] = 0;
                goto block_196;
            }
            break;
        case 2:
            if (D_00720BE0.pad & 0x400) {
                D_00720BE0.unk33C0 = 1;
                return;
            }
            if (D_00720BE0.pad & 0x800) {
                D_00720BE0.unk33C0 = 2;
                return;
            }
            D_00720B98 = 2;
            D_00720B9F = (u8)D_0023B228[temp_s2_5->unkB98];
            func_006AF180((MapScreen *)&D_00720BE0, (s32)D_00720B9F, &D_00720BE0.extraCursor);
            func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 2, 0);
            FIELD(D_0023BFBC, u8, 0x306B) = (u8)(D_00720B8C + 1);
            if (temp_s2_5->unkB98 == 7) {
                var_v1_2 = D_0023BFBC + (((D_00720B8C * 9) + 1) * 0x98) + 0x1D38;
            } else {
                var_v1_2 = D_0023BFBC + ((D_00720B8C + 1) * 0x98) + 0x1D38;
            }
            D_00720B84 = (s32)var_v1_2;
            D_00723F94 = 0;
            if (((s32)temp_s2_5->unkB98 >= 6) && (D_00720B84 != 0)) {
                D_00723F94 = 1;
            }
            if (D_00720BE0.pad & 0x10) {
                D_00720BE0.unk0[2] = 0;
                D_00720BE0.extraCursor = 0;
                D_00723F94 = 0;
                func_006AF4C0();
                FIELD(D_0023BFBC, s8, 0x306E) = 0;
                func_001B6EB0();
                return;
            }
            if (D_00720BE0.pad & 0x20) {
                if (temp_s2_5->unkB98 != 7) {
                    var_s1 = 0xA;
                    if (temp_s2_5->unkB98 != 6) {
                        var_s1 = func_006AEE70(D_00720BE0.extraCursor + 1, 1);
                    }
                } else {
                    var_s1 = 0;
                    if (FIELD(D_00720B84, u8, 0) != 0) {
                        var_s1 = 0xB;
                    } else {
                        func_001B6ED0();
                    }
                }
                if (var_s1 != 0) {
                    D_00720BE5 = (u8)var_s1;
                    D_00389741 = 0;
                    *D_00389744 = 1;
                    func_005C2250(temp_s2_5);
                    func_006B9910();
                    FIELD(D_0023BFBC, s8, 0x3038) = 0;
                    D_00720BA0 = 1;
                    D_00720BA1 = (u8)var_s1;
                    D_00720B82 = 0;
                    D_00720BE0.unk0[2] = 3;
                    func_001B6EE0();
                    return;
                }
            }
            break;
        case 3:
            D_00723F94 = 0;
            if (((s32)temp_s2_5->unkB98 >= 6) && (D_00720B84 != 0)) {
                D_00723F94 = 1;
            }
            D_00720B98 = 2;
            temp_s2_6 = FIELD(D_00720B84, u16, 2);
            temp_s1_4 = FIELD(D_00720B84, u8, 1);
            temp_s3_2 = FIELD(D_00720B84, u8, 0);
            if (func_006B0A40((MenuItem *) D_00720B84) == 0) {
                D_00720BE0.unk0[2] = 2;
                goto block_196;
            }
            if ((D_00720BE5 != 0xA) && (D_00720BE5 != 0xE) && (func_006B1CB0((s32)temp_s3_2, (s32)temp_s1_4, (s32)temp_s2_6) != 0)) {
                D_00720BE0.unk0[2] = 2;
                func_006AEA40((s32)D_00720BE0.extraCursor, &D_00720BE0.extraCursor, (s32)FIELD(D_0023BFBC, u8, 5), 2, 0);
                D_00720B84 = (s32)(D_0023BFBC + ((D_00720B8C + 1) * 0x98) + 0x1D38);
                func_006AF4A0();
                D_00720B88 = 0;
                D_00720BA3 = 0;
                func_006B9910();
                FIELD(D_0023BFBC, s8, 1) = 0;
                FIELD(D_0023BFBC, s16, 0x3046) = 0;
                goto block_196;
            }
            break;
        }
        break;
    }
}
#endif
#endif

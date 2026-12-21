#ifndef MAPMENU_H
#define MAPMENU_H

#include "common.h"

/* The map screen and the pause menu (GAME.BIN, game/mapdata.c and game/itemmenu.c). */

/* A sprite of the map screen's (func_006B9650 draws them). */
typedef struct {
    s16 id;             /* 0x0 */
    s8 unk2;
    s8 unk3;
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MapSprite;

/* A slot of the item menu that a cursor is on. */
typedef struct {
    s16 on;             /* 0x0 */
    s16 player;         /* 0x2 */
    s32 unk4;
    void *item;         /* 0x8: MenuItem */
} MenuMark;

typedef struct {
    u8 unk0[4];
    u8 open;            /* 0x04: 0 closed, 1 the menu, 2 ..., 4, 5 */
    u8 unk5[0x10 - 5];
    u8 unk10[0x3048 - 0x10]; /* 0x10: (func_006AD960) */
    u8 unk3048[3];      /* 0x3048 */
    u8 pad304B[0x3054 - 0x304B];
    s16 unk3054[3];     /* 0x3054 */
    u8 pad305A[0x32BC - 0x305A];
    f32 scale;          /* 0x32BC: 1, or D_00239D4C on the narrower screen */
    u16 pad;            /* 0x32C0: buttons pressed */
    u16 held;           /* 0x32C2: (swapped as the button setting says) */
    u16 repeat;         /* 0x32C4 */
    s16 rx;             /* 0x32C6 */
    s16 lx;             /* 0x32C8 */
    s16 ry;             /* 0x32CA */
    s16 ly;             /* 0x32CC */
    s16 rmag;           /* 0x32CE */
    s16 lmag;           /* 0x32D0 */
    u8 unk32D2[0x32D4 - 0x32D2];
    s32 tex[4];         /* 0x32D4: the map screen's textures (D_00723EB4) */
    s32 unk32E4;        /* 0x32E4 */
    MenuMark marks[2];  /* 0x32E8: the slots under the cursors (func_006B4470) */
    s32 msgTimer;       /* 0x3300: frames left of the message (D_00723EE0) */
    char msg[0x33B4 - 0x3304]; /* 0x3304 */
    u8 unk33B4;         /* 0x33B4: (D_00723F94) an item is picked: its model is drawn */
    u8 unk33B5;         /* 0x33B5 */
    u8 combine;         /* 0x33B6: the item picked goes with the one being picked up */
    u8 combineSel;      /* 0x33B7: 0 swap, 1 combine */
    u8 action;          /* 0x33B8: the item's action list (func_006AEE70) */
    u8 unk33B9;
    u8 cursor;          /* 0x33BA: on the four slots */
    u8 unk33BB;
    u8 extraCursor;     /* 0x33BC: on the extra slots */
    u8 slotCursor;      /* 0x33BD: on the four slots, for an extra one */
    u8 tab;             /* 0x33BE: the menu's page (D_00723F9E: 0 items, 1, 2) */
    u8 prevTab;         /* 0x33BF */
    u8 unk33C0;         /* 0x33C0: 1 next page, 2 the one before */
    u8 unk33C1;         /* 0x33C1: (leaving the game) the scene it was asked in */
} MapScreen;

extern MapScreen D_00720BE0;

/* A texture tile of the map screen's (8 bytes): which of its textures (D_00723EB4), where. */
typedef struct {
    s32 tex;            /* 0x0 */
    u8 u;               /* 0x4 */
    u8 v;               /* 0x5 */
    u8 w;               /* 0x6 */
    u8 h;               /* 0x7 */
} MapTile;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} MapSprite2D;

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;
} MapRect2D;

/* An item on the item menu (0x98 bytes; per player 12 from D_00720BE0.unk10 + 0x20, and our
   0x20 extra slots at D_0023BFBC + 0x1D38). */
typedef struct {
    u8 flags;           /* 0x00: bit 0 shown, bit 7 its message's flag */
    u8 index;           /* 0x01: the slot's index */
    u16 id;             /* 0x02: the item id */
    s16 count;          /* 0x04 */
    s16 unk6;           /* 0x06 */
    char name[0x40];    /* 0x08 */
    u32 iflags;         /* 0x48: its type's flags */
    u8 slot;            /* 0x4C */
    u8 room;            /* 0x4D: 1 a room item (id 10000 on) */
    s8 unk4E;           /* 0x4E: its type's byte 0x10 */
    s8 unk4F;           /* 0x4F: its type's unkC */
    s8 unk50;           /* 0x50: the slot's unk2C */
    u8 entry;           /* 0x51: its message entry in its range */
    u16 first;          /* 0x52: its range's first id */
    char desc[0x40];    /* 0x54 */
    u8 *msg;            /* 0x94: its message entry */
} MenuItem;

/* The item menu's lists and state (D_0023BFBC, 0x3138 bytes, built by func_006AD960). */
typedef struct {
    u8 unk0;            /* 0x0000 */
    u8 unk1;            /* 0x0001 */
    u8 unk2[5 - 2];
    u8 player;          /* 0x0005: whose items the cursor is on */
    u16 spin;           /* 0x0006: the model's angle (+0x100 a frame) */
    u8 unk8[0x11 - 8];
    u8 takeCursor;      /* 0x0011: taking from a downed player */
    u8 otherCursor;     /* 0x0012: the other item, when combining */
    u8 unk13;
    u8 shown[4];        /* 0x0014: the players shown (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    MenuItem items[4][12]; /* 0x0020: by player */
    MenuItem pickup;    /* 0x1CA0: the item being picked up */
    MenuItem extra[32]; /* 0x1D38: our extra slots (unkC88) */
    u8 step;            /* 0x3038: of the item's actions */
    u8 unk3039;
    u8 depth;           /* 0x303A: D_00389740[4] when the step began */
    u8 unk303B;
    u8 choice;          /* 0x303C: the action picked */
    u8 choice2;         /* 0x303D */
    u8 unk303E;
    u8 asking;          /* 0x303F: 0xB a two-way question */
    MenuItem *used;     /* 0x3040: (nothing sets it) an item func_006B59B0 names */
    s16 unk3044;        /* 0x3044 */
    s16 unk3046;        /* 0x3046 */
    s16 unk3048;        /* 0x3048 */
    s16 unk304A;
    s16 inHand[4];      /* 0x304C: per player, the item in hand */
    u8 unk3054[0x306A - 0x3054];
    u8 room;            /* 0x306A: there is room for the item being picked up */
    u8 extraSlot;       /* 0x306B */
    u8 unk306C[2];
    u8 onExtra;         /* 0x306E */
    u8 unk306F[2];
    u8 extraPicked;     /* 0x3071 */
    u8 unk3072;
    u8 textDelay;       /* 0x3073: frames before the text shows */
    u8 unk3074[2];
    u8 row;             /* 0x3076: (the lists of files and special items) the cursor's row */
    u8 unk3077[3];
    s16 count;          /* 0x307A: entries */
    s16 top;            /* 0x307C: the first shown */
    u8 pages;           /* 0x307E: the file's pages */
    u8 page;            /* 0x307F */
    char fileName[0x3100 - 0x3080]; /* 0x3080 */
    s32 *pageOfs;       /* 0x3100: where each page starts in the text */
    s32 textEnd;        /* 0x3104 */
    u8 filePic;         /* 0x3108: the file's picture */
    u8 slots[4];        /* 0x3109: per player, how many slots are shown */
    u8 taking;          /* 0x310D */
    char names[4][10];  /* 0x310E */
} MenuWork;

/* A cursor on the item menu. */
typedef struct {
    u8 idx;             /* 0x0 */
    u8 wide;            /* 0x1: on a two-slot item */
    s16 x;              /* 0x2 */
    s16 y;              /* 0x4 */
} MenuCursor;

/* The item menu's drawing state (D_00720B80, 0x5C bytes). */
typedef struct {
    u8 unk0;            /* 0x00 */
    u8 extraPage;       /* 0x01: 1 the extra slots are shown instead */
    u8 choice;          /* 0x02: the action list's cursor */
    u8 unk3;
    MenuItem *item;     /* 0x04: the item the cursor is on */
    MenuItem *other;    /* 0x08: the one to combine it with */
    MenuCursor cur;     /* 0x0C */
    MenuCursor cur2;    /* 0x12 */
    u8 where;           /* 0x18: 0 the four slots, 1 the special one, 2 the extra ones */
    u8 unk19[0x1F - 0x19];
    u8 extras;          /* 0x1F: how many extra slots */
    u8 listShown;       /* 0x20: the action list is shown */
    u8 list;            /* 0x21: which (D_006FE520) */
    u8 curShown;        /* 0x22 */
    u8 cur2Shown;       /* 0x23 */
    u8 unk24[0x49 - 0x24];
    u8 icon[4];         /* 0x49: per player: its status icon (6 down, 5, 4, else its condition) */
    u8 cond[4];         /* 0x4D: its condition (func_005C6170; 4 when down) */
    u8 virus[4];        /* 0x51: func_005C6240 */
    u8 dropped[4];      /* 0x55: the menu shows its dropped items */
    u8 unk59[0x5C - 0x59];
} ItemMenu;

extern ItemMenu D_00720B80;
extern u8 *D_0023BFBC;          /* the MenuWork */

#define MW ((MenuWork *)D_0023BFBC)
#define IM D_00720B80

#endif

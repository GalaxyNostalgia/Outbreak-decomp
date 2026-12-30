#ifndef HDDWORK_H
#define HDDWORK_H

#include "common.h"

/* The work of the screens that load and save (0x100 bytes; hddwork.c, savescreens.c). */
typedef struct {
    u8 unk0;
    s8 state;           /* 0x01 */
    s8 step;            /* 0x02 */
    s8 sub;             /* 0x03 */
    u8 unk4[4];
    s16 held;           /* 0x08 */
    u16 pressed;        /* 0x0A */
    s16 trigger;        /* 0x0C */
    u8 unkE[2];
    s32 unk10;
    s32 unk14;
    u8 unk18[4];
    s32 kind;           /* 0x1C */
    s32 mode;           /* 0x20 */
    s32 unk24;
    s32 unk28;
    s32 msg;            /* 0x2C: message shown */
    s32 yesNo;          /* 0x30: a yes/no choice is shown */
    s32 error;          /* 0x34 */
    s32 cursor;         /* 0x38: 1 yes, 0 no */
    s32 unk3C;          /* 0x3C: what the yes/no asks: 0 make a save, 1 format, 2 save over it */
    s32 loaded;         /* 0x40 */
    u8 unk44[0xD4 - 0x44];
    s32 x;              /* 0xD4 */
    s32 y;              /* 0xD8 */
    s32 wide;           /* 0xDC */
    s32 unkE0;
    s32 buf0;           /* 0xE4: 0x100 bytes */
    s32 buf1;           /* 0xE8: 0x40000 bytes */
    s32 buf2;           /* 0xEC: 0x40000 bytes */
    s32 buf3;           /* 0xF0 */
    F2_ONLY(s32 unkF4;)
    F2_ONLY(s32 which;)  /* 0xF8: which of the saves: 0 the system's, 1 and 2 the games */
} HddWork;

extern HddWork *D_0023BBE0;

/* A yes/no question comes up, on no. */
#define ASK(w) \
    (w)->yesNo = 1; \
    (w)->cursor = 1; \
    (w)->unk10 = 5;

/* It is answered: with the choice or a change of it. */
#define MOVE_CURSOR(w) \
    if ((w)->unk10 != 0) { \
        (w)->unk10--; \
    } else if ((((w)->pressed & 8) && (w)->cursor == 0) || (((w)->pressed & 4) && (w)->cursor == 1)) { \
        func_001C3BC0(); \
        (w)->cursor ^= 1; \
        (w)->unk10 = 5; \
    }

/* What the card's error says. */
#define SAY_ERROR(w, e) \
    (w)->step = 0x63; \
    (w)->error = (e) & 0xFF; \
    switch ((w)->error) { \
    case 1: \
        (w)->msg = 5; \
        break; \
    case 2: \
        (w)->msg = 6; \
        break; \
    case 3: \
        (w)->msg = 7; \
        break; \
    case 4: \
        (w)->msg = 0x17; \
        break; \
    }

/* The question before a save (0 make a new one, 1 format the card, 2 save over it). */
#define ASK_SAVE(w, m, what, st) \
    (w)->msg = m; \
    (w)->step = st; \
    (w)->sub = 1; \
    (w)->unk3C = what; \
    ASK(w) \
    func_001BE7A0(); \
    (w)->unkE0 = 0;

/* (File 2) Writes what lies in buf1. */
#define WRITE(w, st) \
    (w)->step = st; \
    (w)->msg = 0x14; \
    func_001BED20((w)->unk24, (w)->buf1);

#endif

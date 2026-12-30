#ifndef NPC_H
#define NPC_H

#include "common.h"
#include "object.h"

/* The rooms' NPCs: their records, and what the code of each kind shares (npcs.c, npckinds.c). */

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (D_006E2490) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    s16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

extern NpcRecord D_003614F0[0x40];

/* An NPC's turn in a conversation (at 0x10A4). */
typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

/* Unless held (0xBA0 & 0x80000): its mode 0xFB7 becomes m (restarting its actions if it changes),
   and it's shown. */
#define NPC_MODE(n, m)                      \
    if (!((n)->unkBA0 & GAME(0x80000, 0x8000000))) {         \
        if ((n)->unkFB7 != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->unkFB8[0] = 0;             \
        }                                   \
        (n)->unkFB7 = (m);                  \
        (n)->visible = 1;                   \
    }
#define NPC_WAKE(n) NPC_MODE(n, 0)

/* Its steps, its action from the start. */
#define NPC_STEPS0(n)    \
    (n)->unkFD0[3] = 0; \
    (n)->unkFD0[2] = 0; \
    (n)->unkFD0[1] = 0; \
    (n)->unkFD0[0] = 0;
#define NPC_ACT0(n)   \
    (n)->act[0] = 0; \
    (n)->act[1] = 0; \
    (n)->act[2] = 0; \
    (n)->act[3] = 0;

/* Its mode becomes m at action 2, held or not. */
#define NPC_ACT(n, m)               \
    if ((n)->unkFB7 != (m)) {       \
        (n)->act[0] = 2;            \
        (n)->act[1] = 0;            \
        (n)->act[2] = 0;            \
        (n)->act[3] = 0;            \
        (n)->unkFB8[0] = 0;         \
    }                               \
    (n)->visible = 1;               \
    (n)->unkFB7 = (m);

/* It plays motion m (unkFCC until it's done). */
#define NPC_PLAY(n, m)     \
    (n)->unkFD4 = (m);     \
    (n)->unk1155 = 1;      \
    (n)->unkFCC = 1;       \
    (n)->unkFB7 = 0xFF;    \
    NPC_MODE(n, 8)

#define NPC_STEP(n) ((n)->unkFD0[2])
#define NPC_NEXT(n) ((n)->unkFD0[2]++)
#define NPC_DONE(n) ((s8)(n)->unkFCC == 0)

#define NPC_GOAL(n, v)          \
    (n)->goal[0] = (v).x;       \
    (n)->goal[1] = (v).y;       \
    (n)->goal[2] = (v).z;
#define NPC_PUT(n, v) *(Vec3 *)(n)->unk38 = *(Vec3 *)&(v);

#endif

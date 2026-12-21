#ifndef SHOT_H
#define SHOT_H

#include "common.h"

/* A shot, or a thrown thing (0x1F0 bytes; 0x40 of them, D_003BD5B0; pools.c). */
typedef struct Shot {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 type;            /* 0x002: 9 */
    u8 item;            /* 0x003: the item slot it came from */
    u8 kind;            /* 0x004: 0, 1 a gun's, 2 ..., 9 ..., 0xF ... */
    u8 weapon;          /* 0x005: (0xF) its weapon */
    u8 index;           /* 0x006: its place in the pool */
    u8 unk7;
    u8 act[4];          /* 0x008: its step */
    s16 unkC;           /* 0x00C: (a timer) */
    u8 unkE[0x12 - 0xE];
    s16 unk12;          /* 0x012: frames left (-1: until it stops itself) */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Shot *next;  /* 0x01C */
    struct Shot *prev;  /* 0x020 */
    void *unk24;        /* 0x024 */
    void *owner;        /* 0x028: whose it is */
    u8 unk2C[4];
    u8 unk30;           /* 0x030: 0xFF */
    u8 unk31;           /* 0x031: how many there were */
    u8 unk32[0x38 - 0x32];
    f32 pos[3];         /* 0x038 */
    f32 unk44[3];       /* 0x044 */
    Mat44 mtx;          /* 0x050 */
    s16 rot[4];         /* 0x090 */
    u8 unk98[0xC0 - 0x98];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 unkD8[0x115 - 0xD8];
    u8 unk115;          /* 0x115: (a hit's fields, as a character's at 0xF4) bit 0 over */
    u8 unk116;          /* 0x116: it hit something */
    u8 unk117[4];       /* 0x117: what (0xFF: nothing) */
    u8 unk11B[0x13F - 0x11B];
    u8 unk13F;          /* 0x13F: it hit */
    u8 unk140[0x170 - 0x140];
    f32 floor;          /* 0x170: under it */
    u8 unk174[0x1AC - 0x174];
    f32 unk1AC[4];      /* 0x1AC */
    f32 unk1BC[4];      /* 0x1BC */
    u8 unk1CC[0x1F0 - 0x1CC];
} Shot;

#endif

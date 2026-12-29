#ifndef NETSESS_H
#define NETSESS_H
#include "common.h"

/* A buffer that is written at its end and read from its place. */
typedef struct {
    u8 unk0;
    s32 pos;            /* 0x04 */
    u8 *data;           /* 0x08 */
    s32 len;            /* 0x0C */
    s32 size;           /* 0x10 */
} NetBuf;               /* 0x14 */

typedef struct {
    NetBuf b;
    s32 unk14;
} NetBufX;              /* 0x18 */

/* The match as one of its consoles sees it (netsess.c). */
typedef struct {
    s32 state;          /* 0x00: 1, 2 on the way, 3 there, 5 ended */
    NetBuf buf[3];      /* 0x04 */
    s32 me;             /* 0x40: our number */
    s8 first;           /* 0x44: we are the first of those who are left */
    s32 n;              /* 0x48: who is there: how many, their numbers */
    s32 ids[8];         /* 0x4C */
    f32 start;          /* 0x6C */
    f32 time;           /* 0x70: seconds since then */
    f32 dt;             /* 0x74 */
    s32 unk78;
    char name[0x100];   /* 0x7C */
    s32 unk17C;
} NetMatch;             /* 0x180 */

/* Messages on their way: ours to be packed, the others' as they came. */
typedef struct {
    u16 id;             /* 0x0 */
    u8 prio;            /* 0x2: 4 first, 1 last; below 4 it may be left out */
    u8 len;             /* 0x3 */
    u32 time;           /* 0x4 */
    u16 num;            /* 0x8 */
    u8 unkA;
    u8 from;            /* 0xB: whose (its low five bits) */
    u8 data[4];         /* 0xC */
} NetMsg;
typedef struct {
    NetMsg m;
    u8 more[0xF0];      /* the longest message's bytes */
} NetMsgRoom;

typedef struct {
    NetBuf in;          /* 0x000 */
    NetBuf out;         /* 0x014 */
    NetMatch m;         /* 0x028 */
    u8 *pool;           /* 0x1A8: the messages to send, slots of one size */
    u8 *next;           /* 0x1AC */
    u16 poolSize;       /* 0x1B0 */
    u16 unk1B2;
    u16 slot;           /* 0x1B4 */
    u16 unk1B6;
    u8 *pack;           /* 0x1B8: them in one packet */
    u8 *packEnd;        /* 0x1BC */
    u16 packSize;       /* 0x1C0 */
    u16 unk1C2;
    u8 count;           /* 0x1C4 */
    s32 bytes;          /* 0x1C8 */
    u16 unk1CC;
    u8 left;            /* 0x1CE: who left last */
    u8 unk1CF[0x1E0 - 0x1CF];
    u16 ticks;          /* 0x1E0: since we could send */
    u8 unk1E2[6];
    u16 maxTicks;       /* 0x1E8 */
} NetSess;

#endif

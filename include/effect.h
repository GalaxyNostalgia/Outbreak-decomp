#ifndef EFFECT_H
#define EFFECT_H

#include "common.h"
#include "object.h"

/* The effects (0x250 bytes): 0xA8 of them in two lists (by list) plus a free list. In a list,
   next/prev link them; in the free list, prev is the next free one. */
typedef struct Obj250L {
    s8 unk0;            /* 0x000: in use */
    s8 unk1;            /* 0x001: visible */
    u8 unk2;            /* 0x002: list + 6 */
    u8 kind;            /* 0x003 */
    u8 unk4;
    u8 unk5;            /* 0x005 */
    u8 unk6;            /* 0x006: its number in the list when made */
    u8 list;            /* 0x007 */
    u8 unk8[0xC - 8];
    s16 unkC;           /* 0x00C */
    s16 unkE;           /* 0x00E */
    s16 unk10;
    s16 unk12;
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    struct Obj250L *next; /* 0x01C */
    struct Obj250L *prev; /* 0x020 */
    void *target;       /* 0x024 */
    void *from;         /* 0x028: (a shot's) whose it is */
    DrawObjFull *owner; /* 0x02C: drawn only when its owner was */
    u8 unk30;
    u8 nparts;          /* 0x031 */
    u8 unk32;           /* 0x032: (a shot's) the kind of who shot it */
    u8 unk33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044: (with mtx) the offset from it */
    Mat44 unk50;        /* 0x050: its own copy of the matrix it follows */
    union {
        s16 rot[4];     /* 0x090: (a shot's) */
        struct {
            s16 unk90;
            s16 unk92;
        };
    };
    u8 unk98[0xA8 - 0x98];
    f32 unkA8;          /* 0x0A8: how much of its light shows */
    u8 unkAC[0xB4 - 0xAC];
    f32 unkB4[3];       /* 0x0B4: its velocity */
    f32 vel[3];         /* 0x0C0: (a shot's) */
    f32 acc[3];         /* 0x0CC */
    f32 unkD8[3];       /* 0x0D8 */
    f32 unkE4[2];       /* 0x0E4 */
    f32 unkEC;          /* 0x0EC */
    f32 unkF0;          /* 0x0F0 */
    u8 unkF4[0x114 - 0xF4];
    s16 partIds[16];    /* 0x114 */
    void *parts[16];    /* 0x134 */
    u8 unk174[0x1E4 - 0x174];
    f32 near[3];        /* 0x1E4: a part's place nearer the camera */
    Mat44 *mtx;         /* 0x1F0: follows this matrix (pos is then an offset) */
    void *unk1F4;       /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[3];
    s8 unk1FF;          /* 0x1FF */
    u32 flags;          /* 0x200 */
    s16 id;             /* 0x204 */
    s16 unk206;         /* 0x206 */
    f32 colour[4];      /* 0x208: red, green, blue, how much it shows */
    u8 unk218[0x234 - 0x218];
    s32 unk234;         /* 0x234: (on an item) its id */
    u8 unk238[2];
    s16 unk23A;         /* 0x23A */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
    s16 unk240;         /* 0x240 */
    u8 unk242[0x250 - 0x242];
} Obj250L;

/* An effect's definition and its parts'. */
typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

/* A part of an effect (0x70 bytes, 0x100 of them at Options.unk84). */
typedef struct {
    s8 active;          /* 0x0 */
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0xC */
    u8 unk1C[0x24 - 0x1C];
    f32 pos[3];         /* 0x24 */
    s16 rot[4];         /* 0x30 */
    f32 scale[3];       /* 0x38 */
    u8 unk44[0x70 - 0x44];
} EffectPart;

/* An effect's own parts (from partIds on). */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartList;

#define STATE(p, i) ((p)->unk8[i])

#endif

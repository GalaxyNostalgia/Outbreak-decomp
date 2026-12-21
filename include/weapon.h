#ifndef WEAPON_H
#define WEAPON_H

#include "common.h"

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run, 0x20-0x200 how it
                           reloads (func_005C2940) */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[2];
    u8 vibe;            /* 0x08: the controller's shake when it fires (0 none; D_006DEC68) */
    u8 unk9;
    u8 unkA;            /* 0x0A */
    u8 unkB;
    f32 crit;           /* 0x0C: the chance (%) of a critical hit */
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

extern WeaponInfo D_006E5940[];

#endif

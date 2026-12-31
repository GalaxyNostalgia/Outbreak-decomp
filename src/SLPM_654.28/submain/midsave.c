#include "common.h"
#include "options.h"
#include "object.h"
#include "game.h"

/* Leaving a scenario at a typewriter and going on later: the game's state packed into the 0x7000
   bytes that the system save carries (main/savescreens.c), and taken back out in three steps as
   the game starts again. */

typedef struct {
    s32 unk0;               /* 0x0000: GameState.unk18 */
    s8 room;                /* 0x0004 */
    u8 unk5;                /* 0x0005: GameState.unkBA */
    u16 unk6;               /* 0x0006 */
    u16 unk8;               /* 0x0008 */
    u8 unkA;                /* 0x000A: GameState.unkC6 */
    s8 players;             /* 0x000B */
    u8 unkC[0xC0];          /* 0x000C: D_0048AC10 */
    u8 unkCC[0xC0];         /* 0x00CC: D_0048ACD0 */
    u8 flags[0x40];         /* 0x018C: D_0048AD90 */
    u8 unk1CC[0x40];        /* 0x01CC: D_0048ADD0 */
    u8 unk20C[0x10];        /* 0x020C: D_0048AE10 */
    u8 unk21C;
    u8 unk21D;
    u8 unk21E;
    u16 unk220;
    u8 unk222[3];
    u8 variants[0x80];      /* 0x0225: D_0048AEB0, by room */
    u8 unk2A5[0x81];        /* 0x02A5: D_0048AF30 */
    u8 doors[0x600];        /* 0x0326: D_0048AFB0 */
    u8 unk926[0x400];       /* 0x0926: D_0048B5B0 */
    u8 unkD26[0x202];       /* 0x0D26: D_0048B9C0 */
    u8 unkF28[0x20];        /* 0x0F28: D_0048BBC0 */
    u16 unkF48;
    u8 unkF4A[0x20];        /* 0x0F4A: D_0048BDE2 */
    u8 unkF6A[0x10];        /* 0x0F6A: D_0048BE02 */
    s8 roomSets[0x80][4];   /* 0x0F7A: func_008264C0 */
    u16 open[0x80];         /* 0x117A: a bit for each of a room's places at 500 or less */
    s8 windows[0x80][8];    /* 0x127A: -1 none, or how much is left / 256 */
    u8 unk167A[2];
    u8 record[0xE8];        /* 0x167C: D_00389650 */
    u8 player[3][0x10C];    /* 0x1764 */
    u8 npc[0x40][0x20];     /* 0x1A88 */
    u8 npc29[0x78];         /* 0x2288: model 0x1D's whole record */
    u8 enemy[0x100][0x18];  /* 0x2300 */
    u8 msg[0x900];          /* 0x3B00: func_00650000 */
    u8 item[0x100][0x20];   /* 0x4400 */
    u8 hole[0x20][8];       /* 0x6400: D_00395720 */
    u8 timers[0x48];        /* 0x6500 */
    u8 map[0x7000 - 0x6548]; /* 0x6548: func_006AB010 */
} MidSave;                  /* 0x7000 */

extern MidSave D_002FAD60;
extern u8 D_002FCFE8[];

extern u8 D_0023BB28;
extern u16 D_0023BBA0;
extern s32 D_0023BE14;          /* players */
extern u8 D_00389650[];
extern u8 D_003614F0[][0x78];
extern u8 D_00395720[][GAME(0x3C, 0x40)];
extern u8 D_003967D0[][0x3C];
extern s16 D_00470090[];
extern DrawObjFull D_00476DD0[8];
extern u8 D_0048AC10[];
extern u8 D_0048ACD0[];
extern u8 D_0048AD90[];
extern u8 D_0048ADD0[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u16 D_0048AEAA[];
extern u8 D_0048AEB0[];
extern u8 D_0048AF30[];
extern u8 D_0048AFB0[];
extern u8 D_0048B5B0[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBC0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BE02[];
extern u8 D_0048BE80[];
extern u8 D_0048BF18[];
extern u8 D_0048BF28[];
extern u8 D_0071A030[][0x60];

void *memcpy(void *d, const void *s, u32 n);
void *memset(void *d, s32 c, u32 n);
s8 func_00583D60(s16 id);
s16 func_005C1240(DrawObjFull *o);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00650000(void *buf, s32 load);
void func_006AB010(void *buf);
void func_006AB0C0(void *buf);
void func_008223C0(DrawObjFull *obj, s32 mode);
void func_00826420(s32 room, s32 variant, s32 v);
s32 func_008264C0(s32 room, s32 variant);

/* What is kept of a player: X(type, where in the save, where in the player). First what func_0034F050
   puts back, then what func_0034E9E0 already does. */
#define PLAYER_FIELDS(X)                                                                           \
    X(f32, 0x00, 0x38) X(f32, 0x04, 0x3C) X(f32, 0x08, 0x40)                                       \
    X(s16, 0x0C, 0x90) X(s16, 0x0E, 0x92) X(s16, 0x10, 0x94) X(s16, 0x12, 0x96)                    \
    X(u16, 0x14, 0x1E2) X(s16, 0x16, 0x544) X(u8, 0x19, 0xB9B) X(s32, 0x28, 0xBAC)                 \
    X(s32, 0x2C, 0xBB0) X(u16, 0x30, 0xBB6) X(u16, 0x32, 0xBB8) X(u16, 0x34, 0xBBA)                \
    X(u16, 0x36, 0xC5A) X(u16, 0x38, 0xC62) X(u8, 0x3A, 0xC7C)                                     \
    X(u16, 0x60, 0xD14) X(u16, 0x62, 0xD16) X(s32, 0x74, 0xD28) X(s32, 0x78, 0xD2C)                \
    X(u16, 0x7C, 0xD30) X(u8, 0x7E, 0xD32) X(u8, 0x7F, 0xD33)                                      \
    X(u8, 0x3B, 0x100C) X(u8, 0x1D, 0x10A8) X(u8, 0x1E, 0x1067) X(u8, 0x1F, 0xFF1)                 \
    X(s32, 0x100, 0x109C) X(s32, 0x104, 0x10A0) X(s32, 0x108, 0x1034)
#define PLAYER_FIELDS_FIRST(X)                                                                     \
    X(u16, 0x14, 0x1E2) X(u8, 0x18, 0xB98) X(u8, 0x1C, 0xBBC) X(u16, 0x1A, 0xBB4)

/* Blocks: X(size, where in the save, where in the player). */
#define PLAYER_BLOCKS(X)                                                                           \
    X(4, 0x3C, 0xC84) X(0x20, 0x40, 0xC88) X(0x10, 0x64, 0xD18) X(0x20, 0x80, 0xD34)               \
    X(0x20, 0xA0, 0xD54) X(0x40, 0xC0, 0xFB0)

/* An NPC's record. */
#define NPC_FIELDS(X)                                                                              \
    X(u16, 0x00, 0x04) X(u8, 0x02, 0x07) X(u8, 0x03, 0x01) X(f32, 0x04, 0x08) X(f32, 0x08, 0x0C)   \
    X(f32, 0x0C, 0x10) X(u16, 0x10, 0x14) X(u16, 0x12, 0x22) X(s32, 0x14, 0x38)                    \
    X(s32, 0x18, 0x3C) X(s32, 0x1C, 0x40)

/* An enemy's entry in the sets. */
#define ENEMY_FIELDS(X)                                                                            \
    X(s32, 0x00, 0x10) X(s32, 0x04, 0x14) X(s32, 0x08, 0x18) X(s16, 0x0C, 0x1C) X(u8, 0x0E, 0x20)  \
    X(u8, 0x0F, 0x21) X(u8, 0x10, 0x22) X(u8, 0x11, 0x2A) X(u8, 0x12, 0x2E) X(u8, 0x13, 0x40)

/* An item on the map. */
#define ITEM_FIELDS(X)                                                                             \
    X(u8, 0x00, 0x00) X(u8, 0x01, 0x01) X(u8, 0x02, 0x02) X(u8, 0x03, 0x03) X(f32, 0x04, 0x08)     \
    X(f32, 0x08, 0x0C) X(f32, 0x0C, 0x10) X(u16, 0x10, 0x04) X(u16, 0x12, 0x06) X(s16, 0x18, 0x24) \
    X(u16, 0x1A, 0x28) X(u8, 0x1C, 0x2C) X(u8, 0x1D, 0x2D)

#define HOLE_FIELDS(X) X(u8, 0, 0x00) X(u8, 1, 0x03) X(u8, 2, 0x18) X(u8, 3, 0x19)

#define TO_SAVE(T, a, b) FIELD(s, T, a) = FIELD(o, T, b);
#define FROM_SAVE(T, a, b) FIELD(o, T, b) = FIELD(s, T, a);
#define BLOCK_TO_SAVE(n, a, b) memcpy(s + (a), o + (b), n);
#define BLOCK_FROM_SAVE(n, a, b) memcpy(o + (b), s + (a), n);

/* The flags kept of ours, and of the partners. */
#define PLAYER_KEEP(i) ((i) == 0 ? 0x1003 : 0x200057FB)
#define ITEM_KEEP 0x202A0C01

/* A room's 0x30 bytes at 0x2F00: 16 places, then 8 windows. */
#define ROOM_ROW(r) (&D_00470090[0x2F00 / 2 + (r) * 0x18])

/* Writes the save. */
void func_0034E1C0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0034E1C0(void) {
    MidSave *m = &D_002FAD60;
    u8 *s;
    u8 *o;
    s16 *row;
    s32 i;
    s32 k;
    s16 v;

    memset(m, 0, sizeof(MidSave));
    m->unk8 = D_0023BB28;
    m->room = D_00306590.unk1A;
    m->unk5 = D_0048BF60.unkBA;
    m->unk6 = D_0023BBA0;
    m->unk0 = FIELD(&D_0048BF60, s32, 0x18);
    m->unkA = D_0048BF60.unkC6;
    m->players = D_0048BF60.unkBF;
    memcpy(m->unkC, D_0048AC10, 0xC0);
    memcpy(m->unkCC, D_0048ACD0, 0xC0);
    memcpy(m->flags, D_0048AD90, 0x40);
    memcpy(m->unk1CC, D_0048ADD0, 0x40);
    memcpy(m->unk20C, D_0048AE10, 0x10);
    m->unk21C = D_0048AEA4[0];
    m->unk21D = D_0048AEA5[0];
    m->unk21E = D_0048AEA9[0];
    m->unk220 = D_0048AEAA[0];
    memcpy(m->variants, D_0048AEB0, 0x80);
    memcpy(m->unk2A5, D_0048AF30, 0x80);
    memcpy(m->doors, D_0048AFB0, 0x600);
    memcpy(m->unk926, D_0048B5B0, 0x400);
    memcpy(m->unkD26, D_0048B9C0, 0x200);
    memcpy(m->unkF28, D_0048BBC0, 0x20);
    m->unkF48 = D_0048BDE0[0];
    memcpy(m->unkF4A, D_0048BDE2, 0x20);
    memcpy(m->unkF6A, D_0048BE02, 0x10);

    for (i = 0; i < 0x80; i++) {
        for (k = 0; k < 4; k++) {
            m->roomSets[i][k] = (s8)func_008264C0(i, k);
        }
    }
    for (i = 0; i < 0x80; i++) {
        row = ROOM_ROW(i);
        for (k = 0; k < 0x10; k++) {
            if (row[k] <= 500) {
                m->open[i] |= 1 << k;
            }
        }
        for (k = 0; k < 8; k++) {
            v = row[0x10 + k];
            m->windows[i][k] = (v == 0) ? -1 : v >> 8;
        }
    }

    memcpy(m->record, D_00389650, 0xE8);
    for (i = 0; i < 3; i++) {
        s = m->player[i];
        o = (u8 *)&D_00476DD0[i];
        PLAYER_FIELDS(TO_SAVE)
        PLAYER_FIELDS_FIRST(TO_SAVE)
        PLAYER_BLOCKS(BLOCK_TO_SAVE)
        FIELD(s, s32, 0x20) = FIELD(o, s32, 0xBA0) & PLAYER_KEEP(i);
        FIELD(s, s32, 0x24) = FIELD(o, s32, 0xBA4) & 0x1038;
    }
    for (i = 0; i < 0x40; i++) {
        s = m->npc[i];
        o = D_003614F0[i];
        if (o[0] != 0) {
            NPC_FIELDS(TO_SAVE)
            if (D_00306590.unk1A == 1 && FIELD(o, u16, 4) == 0x1D) {
                memcpy(m->npc29, o, 0x78);
            }
        }
    }
    for (i = 0; i < D_0048BF60.unkBE; i++) {
        s = m->enemy[i];
        o = D_0071A030[i];
        ENEMY_FIELDS(TO_SAVE)
        s[0x14] = o[0x45] & 7;
    }
    func_00650000(m->msg, 0);
    for (i = 0; i < 0x100; i++) {
        s = m->item[i];
        o = D_003967D0[i];
        ITEM_FIELDS(TO_SAVE)
        FIELD(s, s32, 0x14) = FIELD(o, s32, 0x18) & ITEM_KEEP;
        FIELD(s, u16, 0x1E) = FIELD(o, u16, 0x16);
    }
    for (i = 0; i < 0x20; i++) {
        s = m->hole[i];
        o = D_00395720[i];
        HOLE_FIELDS(TO_SAVE)
        FIELD(s, s32, 4) = FIELD(o, s32, 0x24) & 0x403D;
    }
    memcpy(m->timers, D_0048BE80 + 0x80, 0x18);
    memcpy(m->timers + 0x18, D_0048BF18, 0x10);
    memcpy(m->timers + 0x28, D_0048BF28, 0x10);
    memcpy(m->timers + 0x38, D_0048BF28 + 0x10, 0x10);
    func_006AB010(m->map);
}
#endif

/* Out of the save, first: the room, the flags and who the players are. */
void func_0034E9E0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0034E9E0(void) {
    MidSave *m = &D_002FAD60;
    u8 *s;
    u8 *o;
    s32 i;

    D_0023BB28 = m->unk8;
    D_00306590.unk1A = (u8)m->room;
    D_0048BF60.unkBA = m->unk5;
    D_0023BBA0 = m->unk6;
    D_00306590.unk1C = FIELD(m->player[0], u16, 0x14);
    memcpy(D_0048AEB0, m->variants, 0x80);
    D_00306590.unk1E = D_0048AEB0[D_00306590.unk1C];
    FIELD(&D_0048BF60, s32, 0x18) = m->unk0;
    D_0048BF60.unkC6 = m->unkA;
    D_0048BF60.unkBF = m->players;
    D_0023BE14 = (u8)m->players;
    memcpy(D_0048AC10, m->unkC, 0xC0);
    memcpy(D_0048ACD0, m->unkCC, 0xC0);
    memcpy(D_0048AD90, m->flags, 0x40);
    memcpy(D_0048ADD0, m->unk1CC, 0x40);
    for (i = 0; i < 3; i++) {
        s = m->player[i];
        o = (u8 *)&D_00476DD0[i];
        o[0xFF0] = i != 0;
        PLAYER_FIELDS_FIRST(FROM_SAVE)
        FIELD(o, s32, 0xBA0) |= FIELD(s, s32, 0x20) & PLAYER_KEEP(i);
        FIELD(o, s32, 0xBA4) |= FIELD(s, s32, 0x24) & 0x1038;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_002FAD64;
extern u8 D_002FAD65;
extern u16 D_002FAD66;
extern u16 D_002FAD68;
extern u8 D_002FAD6A;
extern u8 D_002FAD6B;
extern u8 D_002FAD6C[];
extern u8 D_002FAE2C[];
extern u8 D_002FAEEC[];
extern u8 D_002FAF2C[];
extern u8 D_002FAF85[];
extern u8 D_002FC4C4[];
extern u16 D_002FC4D8;

void func_0034E9E0(void) {
    DrawObjFull *var_a1;
    s32 temp_a5;
    s32 var_a2;
    s32 var_a3;

    u8 *var_a0;

    D_0023BBA0 = D_002FAD66;
    D_0023BB28 = (u8)D_002FAD68;
    D_00306590.unk1A = (u16)D_002FAD64;
    D_0048BF60.unkBA = D_002FAD65;
    D_00306590.unk1C = D_002FC4D8;
    memcpy(D_0048AEB0, D_002FAF85, 0x80);
    D_00306590.unk1E = (u16)D_0048AEB0[D_00306590.unk1C];
    D_0048BF60.unk18 = FIELD((u8 *)&D_002FAD60, s32, 0);
    D_0048BF60.unkC6 = D_002FAD6A;
    D_0048BF60.unkBF = (s8)D_002FAD6B;
    D_0023BE14 = (u32)(u8)D_0048BF60.unkBF;
    memcpy((u8 *)&D_0048AC10, D_002FAD6C, 0xC0);
    memcpy(D_0048ACD0, D_002FAE2C, 0xC0);
    memcpy(D_0048AD90, D_002FAEEC, 0x40);
    memcpy(D_0048ADD0, D_002FAF2C, 0x40);
    var_a1 = D_00476DD0;
    var_a0 = D_002FC4C4;
    var_a2 = 0;
    do {
        if (var_a2 == 0) {
            var_a1->isNpc = 0;
        } else {
            var_a1->isNpc = 1;
        }
        var_a1->unk1E2 = FIELD(var_a0, u16, 0x14);
        var_a1->unkB98 = FIELD(var_a0, u8, 0x18);
        var_a1->costume = FIELD(var_a0, u8, 0x1C);
        var_a1->unkBB4 = FIELD(var_a0, u16, 0x1A);
        if (var_a2 == 0) {
            var_a3 = var_a1->unkBA0 | (FIELD(var_a0, s32, 0x20) & 0x400003);
        } else {
            var_a3 = var_a1->unkBA0 | (FIELD(var_a0, s32, 0x20) & 0x01400DFB);
        }
        var_a1->unkBA0 = var_a3;
        var_a2 += 1;
        temp_a5 = FIELD(var_a0, s32, 0x24) & 0x1038;
        var_a0 += 0x10C;
        var_a1->unkBA4 |= temp_a5;
        var_a1 = (DrawObjFull *)((u8 *)var_a1 + 0x1100);
    } while (var_a2 < 3);
}
#endif
#endif

/* Then the scenario's state: doors, NPCs, enemies, items. */
void func_0034EBC0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0034EBC0(void) {
    MidSave *m = &D_002FAD60;
    u8 *s;
    u8 *o;
    s32 i;

    memcpy(D_0048AC10, m->unkC, 0xC0);
    memcpy(D_0048ACD0, m->unkCC, 0xC0);
    memcpy(D_0048AD90, m->flags, 0x40);
    memcpy(D_0048ADD0, m->unk1CC, 0x40);
    memcpy(D_0048AE10, m->unk20C, 0x10);
    D_0048AEA4[0] = m->unk21C;
    D_0048AEA5[0] = m->unk21D;
    D_0048AEA9[0] = m->unk21E;
    D_0048AEAA[0] = m->unk220;
    memcpy(D_0048AF30, m->unk2A5, 0x80);
    memcpy(D_0048AFB0, m->doors, 0x600);
    memcpy(D_0048B5B0, m->unk926, 0x400);
    memcpy(D_0048B9C0, m->unkD26, 0x200);
    memcpy(D_0048BBC0, m->unkF28, 0x40);    /* (twice what was saved, as in the original) */
    D_0048BDE0[0] = m->unkF48;
    memcpy(D_0048BDE2, m->unkF4A, 0x20);
    memcpy(D_0048BE02, m->unkF6A, 0x10);

    for (i = 0; i < 0x40; i++) {
        s = m->npc[i];
        o = D_003614F0[i];
        if (o[0] != 0) {
            if (D_00306590.unk1A == 1 && FIELD(o, u16, 4) == 0x1D) {
                memcpy(o, m->npc29, 0x78);
            } else {
                NPC_FIELDS(FROM_SAVE)
            }
        }
    }
    for (i = 0; i < D_0048BF60.unkBE; i++) {
        s = m->enemy[i];
        o = D_0071A030[i];
        ENEMY_FIELDS(FROM_SAVE)
        o[0x45] = s[0x14];
    }
    for (i = 0; i < 0x100; i++) {
        s = m->item[i];
        o = D_003967D0[i];
        ITEM_FIELDS(FROM_SAVE)
        o[0x2B] = func_00583D60(FIELD(o, s16, 6));
        FIELD(o, s32, 0x18) = (FIELD(o, s32, 0x18) & ~ITEM_KEEP) | (FIELD(s, s32, 0x14) & ITEM_KEEP);
        if ((s8)o[3] == 0) {
            FIELD(o, s16, 0x14) = 0;
            FIELD(o, u16, 0x16) = FIELD(s, u16, 0x1E);
        }
    }
    for (i = 0; i < 3; i++) {
        func_00635390(&D_00476DD0[i], m->player[i][0x3A]);
    }
    for (i = 0; i < 0x20; i++) {
        s = m->hole[i];
        o = D_00395720[i];
        HOLE_FIELDS(FROM_SAVE)
        FIELD(o, s32, 0x24) = (FIELD(o, s32, 0x24) & ~0x403D) | (FIELD(s, s32, 4) & 0x403D);
    }
}
#endif

/* Last, with the room set up: the players, the countdowns and the map. */
void func_0034F050(void);
#ifdef NON_MATCHING   /* first draft */
void func_0034F050(void) {
    MidSave *m = &D_002FAD60;
    u8 *s;
    u8 *o;
    s16 *row;
    s32 i;
    s32 k;
    s8 v;

    memcpy(D_00389650, m->record, 0xE8);
    for (i = 0; i < 3; i++) {
        s = m->player[i];
        o = (u8 *)&D_00476DD0[i];
        PLAYER_FIELDS(FROM_SAVE)
        FIELD(o, s16, 0xCA8) = func_005C1240((DrawObjFull *)o);
        PLAYER_BLOCKS(BLOCK_FROM_SAVE)
        func_008223C0((DrawObjFull *)o, o[0x1067]);
    }
    memcpy(D_0048BE80 + 0x80, m->timers, 0x18);
    memcpy(D_0048BF18, m->timers + 0x18, 0x10);
    memcpy(D_0048BF28, m->timers + 0x28, 0x10);
    memcpy(D_0048BF28 + 0x10, m->timers + 0x38, 0x10);
    func_00650000(m->msg, 1);
    func_006AB0C0(m->map);
    for (i = 0; i < 0x80; i++) {
        for (k = 0; k < 4; k++) {
            v = m->roomSets[i][k];
            if (v != -1) {
                func_00826420(i, k, v);
            }
        }
    }
    for (i = 0; i < 0x80; i++) {
        row = ROOM_ROW(i);
        for (k = 0; k < 0x10; k++) {
            if (m->open[i] & (1 << k)) {
                row[k] = 500;
            }
        }
        for (k = 0; k < 8; k++) {
            v = m->windows[i][k];
            row[0x10 + k] = (v < 0) ? 0 : (v == 0) ? 1 : v << 8;
        }
    }
}
#endif

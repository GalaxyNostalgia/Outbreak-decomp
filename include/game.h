#ifndef GAME_H
#define GAME_H

#include "common.h"

/* The game's state while a scenario runs (0x48BF60, 0xD0 bytes; cleared when a game starts). */
typedef struct {
    s8 state;           /* 0x00: the game task's state (func_005CD660's switch) */
    s8 step;            /* 0x01: steps inside a state */
    s8 step2;           /* 0x02 */
    s8 step3;           /* 0x03 */
    u8 unk4[4];
    s16 timer;          /* 0x08 */
    s16 unkA;           /* 0x0A */
    s16 unkC;           /* 0x0C */
    u8 unkE[0x18 - 0xE];
    s32 unk18;          /* 0x18: frames played (the game ends at 540000, 2.5 hours) */
    u8 unk1C;
    u8 unk1D;           /* 0x1D: our player number */
    u8 unk1E[0x20 - 0x1E];
    s8 unk20[7];        /* 0x20: (indexed by unk27) the player-id table to use */
    s8 unk27;           /* 0x27 */
    s8 unk28;           /* 0x28 */
    s8 unk29;           /* 0x29 */
    u8 unk2A;
    s8 unk2B;           /* 0x2B: the characters are set up already */
    u8 unk2C[3];
    u8 unk2F;           /* 0x2F */
    u8 timeH;           /* 0x30: play time (hours, minutes, seconds, frames) */
    u8 timeM;           /* 0x31 */
    u8 timeS;           /* 0x32 */
    u8 timeF;           /* 0x33 */
    u8 unk34;
    u8 unk35;           /* 0x35 */
    s8 unk36;           /* 0x36 */
    u8 unk37;           /* 0x37 */
    u8 unk38;
    s8 unk39;           /* 0x39: a message is up */
    u8 unk3A;           /* 0x3A: a line of text is up (msgline.c) */
    u8 unk3B;           /* 0x3B: messages in msgs */
    s8 unk3C;           /* 0x3C: a movie is playing */
    u8 unk3D;
    u8 skip;            /* 0x3E: who asked to skip the message (bits) */
    u8 unk3F;           /* 0x3F: the player motions are loaded */
    u8 unk40[0x54 - 0x40];
    s32 bgm[3];         /* 0x54: the music on each ADX stream (main's options.c) */
    s8 unk60;           /* 0x60: (set by script op func_0065D480) */
    u8 unk61;
    s8 unk62;           /* 0x62: offline */
    s8 unk63;           /* 0x63 */
    u8 unk64;           /* 0x64: a room is being set up */
    u8 unk65;
    u8 msgs[19][3];     /* 0x66: the messages being shown: text (two bytes), speaker */
    u8 unk9F[0xA1 - 0x9F];
    u8 unkA1[5];        /* 0xA1: per player, its voice bank (character kind + 1; 0: none) */
    s8 unkA6;           /* 0xA6 */
    s8 unkA7;           /* 0xA7 */
    u8 unkA8[0xAC - 0xA8];
    u8 unkAC;           /* 0xAC: the common item messages are loaded */
    u8 unkAD;           /* 0xAD: the room's map (and its messages) are loaded */
    u8 unkAE;           /* 0xAE: the files screen is loaded */
    u8 unkAF;
    u8 unkB0;           /* 0xB0: the map was opened for the virus gauge */
    u8 unkB1;           /* 0xB1: 0 watching the gauge, 1/2 the map open for it */
    s16 unkB2;          /* 0xB2: frames before it closes */
    u8 unkB4[2];
    u8 unkB6;           /* 0xB6: (offline) a bit per ... */
    s8 unkB7;           /* 0xB7 */
    u8 unkB8;
    u8 unkB9;           /* 0xB9: 1 the map can't be opened, 2 ... */
    u8 unkBA;           /* 0xBA: (game start byte 2) */
    u8 unkBB;
    s8 unkBC;           /* 0xBC */
    u8 unkBD;
    u8 unkBE;           /* 0xBE: enemy set entries (D_0071A030) */
    s8 unkBF;           /* 0xBF: characters in the game */
    s32 unkC0;          /* 0xC0: the pad's answers this frame (0x20 confirm, 0x10 cancel) */
    u8 unkC4;           /* 0xC4: the offline overlay's per-frame work is paused */
    u8 unkC5;
    u8 unkC6;           /* 0xC6: (game start byte 1) */
#ifdef VERSION_F2
    u8 unkC7[0xCC - 0xC7];
    u8 unkCC[4];
    s8 unkCA;           /* (File 2: 0xD0) */
    u8 unkCB;           /* (0xD1) */
    u8 unkD2[2];
#else
    u8 unkC7[0xCA - 0xC7];
    s8 unkCA;           /* 0xCA */
    u8 unkCB;           /* 0xCB: (online) a bit per player */
    u8 unkCC[0xD0 - 0xCC];
#endif
} GameState;

extern GameState D_0048BF60;

void func_005CE710(s8 state);

#endif

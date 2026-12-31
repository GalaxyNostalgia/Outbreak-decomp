#ifndef OBJECT_H
#define OBJECT_H

#include "common.h"
#include "ctrl.h"

/* A two-bone chain (an arm or a leg) the model bends towards a target (game/ik.c). */
typedef struct {
    f32 m0[16];         /* 0x00: bone 0 relative to its aim */
    f32 m1[16];         /* 0x40: bone 1 relative to its aim */
    s16 mode;           /* 0x80 */
    u16 on;             /* 0x82 */
    f32 angle;          /* 0x84 */
    u8 *b0;             /* 0x88 */
    u8 *b1;             /* 0x8C */
    f32 len0;           /* 0x90 */
    f32 len1;           /* 0x94 */
    u8 unk98[8];
    f32 up[3];          /* 0xA0 */
    f32 tgt[3];         /* 0xAC: where its end reaches */
    u8 unkB8[4];
    f32 unkBC;          /* 0xBC: the end's twist */
} IkChain;              /* 0xC0 */

/* The game's characters and things (players 0x10E0 bytes, enemies 0x1170, ...). Their layouts share
   this start. */

typedef struct {
    u8 unk0[0x824];
    void *unk824;       /* 0x824: its bone 1 */
    u32 unk828;
    u32 unk82C;
} ObjModel;

/* The fields every character shares (up to 0xDA2); T is the struct's own tag. The offsets are File 1's. In File 2 fields came and went (found by comparing the
   code of the functions that use them, tools/dev/f2diff.py): GAME(File 1's, File 2's) sizes; where in a gap that happened isn't known. A field that is
   gone there keeps its name in one of the gaps, so that the source still compiles. */
#define OBJ_FIELDS(T) \
    s8 active;          /* 0x000 */ \
    s8 visible; \
    u8 type;            /* 0x002 */ \
    u8 kind;            /* 0x003 */ \
    u8 unk4[2]; \
    u8 unk6;            /* 0x006 */ \
    u8 unk7; \
    u8 act[4];          /* 0x008: action, its step and sub-steps */ \
    s16 unkC;           /* 0x00C: (players) frames of a status left */ \
    s16 unkE;           /* 0x00E: (players) frames of an action left */ \
    s16 unk10;          /* 0x010: (players) a timer of an action step */ \
    s16 unk12;          /* 0x012: another */ \
    void *update;       /* 0x014 */ \
    void (*draw)(struct T *o); /* 0x018 */ \
    struct T *next; /* 0x01C: next in its pool's list */ \
    struct T *prev;     /* 0x020 */ \
    s32 unk24;          /* 0x024: (players) the aim's target */ \
    u8 unk28[0x30 - 0x28]; \
    u8 unk30;           /* 0x030 */ \
    u8 unk31[3];        /* 0x031: [1] 0xFF while picking up */ \
    ObjModel *model;    /* 0x034 */ \
    f32 unk38[3];       /* 0x038: position */ \
    f32 unk44[3];       /* 0x044: the position before the last move */ \
    u8 unk50[0x80 - 0x50]; \
    f32 unk80[3];       /* 0x080: the position last frame */ \
    u8 unk8C[0x90 - 0x8C]; \
    s16 unk90;          /* 0x090 */ \
    s16 unk92;          /* 0x092: heading */ \
    s16 unk94;          /* 0x094 */ \
    s16 unk96; \
    u8 unk98[8]; \
    s16 unkA0[4];       /* 0x0A0: unk90-96 before the last move */ \
    s32 unkA8;          /* 0x0A8 */ \
    s32 unkAC; \
    s32 unkB0; \
    f32 unkB4[3];       /* 0x0B4 */ \
    f32 unkC0[3];       /* 0x0C0: (a speed) */ \
    f32 unkCC[3];       /* 0x0CC: (falling) speed */ \
    f32 unkD8[3];       /* 0x0D8 */ \
    f32 unkE4[3];       /* 0x0E4 */ \
    f32 unkF0;          /* 0x0F0 */ \
    u8 unkF4[0x170 - 0xF4]; /* 0x0F4: per model part, drawn */ \
    f32 unk170;         /* 0x170: the height it falls from */ \
    u8 unk174;          /* 0x174: the floor's kind */ \
    u8 unk175; \
    u16 unk176;         /* 0x176: the floor's id */ \
    f32 unk178[3];      /* 0x178: the floor's normal */ \
    f32 unk184;         /* 0x184 */ \
    u8 unk188;          /* 0x188 */ \
    u8 unk189[0x190 - 0x189]; \
    u32 unk190;         /* 0x190: (draw flags) */ \
    u8 unk194[0x198 - 0x194]; \
    s8 drawn;           /* 0x198 */ \
    s8 unk199;          /* 0x199 */ \
    u8 unk19A[2]; \
    f32 unk19C;         /* 0x19C: where the shadow falls (x, z) */ \
    f32 unk1A0;         /* 0x1A0 */ \
    u16 unk1A4;         /* 0x1A4: the shadow's length (two-point shadows) */ \
    s16 unk1A6;         /* 0x1A6: and its direction */ \
    s32 unk1A8;         /* 0x1A8: the blob shadow (s16 [1]: its size) */ \
    f32 unk1AC[2];      /* 0x1AC */ \
    f32 unk1B4[2]; \
    f32 unk1BC[2]; \
    f32 unk1C4[2]; \
    f32 unk1CC[3];      /* 0x1CC: the collision sphere's offset last frame */ \
    s32 unk1D8;         /* 0x1D8 */ \
    void *unk1DC;       /* 0x1DC: -> unkAEC */ \
    u8 unk1E0[2]; \
    u16 unk1E2;         /* 0x1E2: the player's id (Options.unk1C is ours) */ \
    f32 unk1E4;         /* 0x1E4: the motion's frame */ \
    u8 unk1E8[0x1F2 - 0x1E8]; \
    u16 unk1F2;         /* 0x1F2: the second motion's id */ \
    u8 unk1F4[0x200 - 0x1F4]; \
    u8 unk200[4];       /* 0x200 */ \
    u8 unk204[0xE];     /* 0x204: the motion's state */ \
    u16 unk212;         /* 0x212: the motion's id */ \
    u8 unk214[0x224 - 0x214]; \
    u8 unk224[0x241 - 0x224]; \
    u8 unk241; \
    u8 unk242[0x4E4 - 0x242]; \
    f32 unk4E4[3];      /* 0x4E4 */ \
    u8 unk4F0[0x514 - 0x4F0]; \
    void *motions[3];   /* 0x514: shared, player and own MotionSets */ \
    s16 unk520;         /* 0x520 */ \
    OBJ_522             /* 0x522: the same in the own motions */ \
    s8 unk524;          /* 0x524 */ \
    u8 unk525[GAME(3, 1)]; \
    f32 unk528[3];      /* 0x528: (players) where the probe hit */ \
    f32 unk534[3];      /* 0x534: (players) the direction pushed against */ \
    u8 unk540;          /* 0x540: (players) the probe hit something */ \
    u8 unk541[3]; \
    s16 unk544;         /* 0x544: health */ \
    s16 unk546;         /* 0x546: maximum health */ \
    s16 unk548;         /* 0x548 */ \
    u16 unk54A;         /* 0x54A */ \
    u8 unk54C; \
    u8 unk54D;          /* 0x54D */ \
    u8 unk54E;          /* 0x54E */ \
    u8 unk54F;          /* 0x54F */ \
    u8 unk550[2]; \
    u8 unk552;          /* 0x552: the bone others look at */ \
    u8 unk553;          /* 0x553: casts a shadow */ \
    u8 unk554[0x560 - 0x554]; \
    F2_ONLY(s16 unk522; u8 unkB9A; u8 unk554_;) \
    IkChain ik[7];      /* 0x560: (players) legs (0, 1), arms, ... */ \
    f32 unkAA0;         /* 0xAA0: (feet) the floor under the left foot */ \
    f32 unkAA4;         /* 0xAA4: under the right */ \
    f32 unkAA8;         /* 0xAA8 */ \
    u8 unkAAC[4]; \
    s32 unkAB0;         /* 0xAB0 */ \
    u8 unkAB4[4]; \
    u8 unkAB8;          /* 0xAB8 */ \
    u8 unkAB9;          /* 0xAB9 */ \
    u8 unkABA;          /* 0xABA */ \
    s8 unkABB;          /* 0xABB: (a door's) model */ \
    f32 unkABC[3];      /* 0xABC: where to stand to go through */ \
    s32 unkAC8;         /* 0xAC8: the heading for it */ \
    f32 unkACC;         /* 0xACC */ \
    s8 unkAD0;          /* 0xAD0: the door's switch */ \
    u8 unkAD1;          /* 0xAD1 */ \
    u8 unkAD2[2]; \
    u8 unkAD4;          /* 0xAD4: a reaction pending */ \
    u8 unkAD5;          /* 0xAD5: which (D_006DDA80) */ \
    u16 unkAD6;         /* 0xAD6: a flag to set (func_005403E0) */ \
    u8 unkAD8[0xAEA - 0xAD8]; \
    s16 unkAEA;         /* 0xAEA: frames to wait first */ \
    u8 unkAEC[0xB1C - 0xAEC + GAME(0, 0x18)]; \
    u8 unkB1C;          /* 0xB1C: (enemies) it holds someone */ \
    u8 unkB1D;          /* 0xB1D: the set (D_0071A030) of the enemy that has hold of it */ \
    u8 unkB1E;          /* 0xB1E: what that one tells it (zombieattack.c) */ \
    u8 unkB1F; \
    u8 unkB20[2]; \
    s16 unkB22;         /* 0xB22 */ \
    void *unkB24;       /* 0xB24: the enemy that has hold of it */ \
    f32 unkB28[3];      /* 0xB28 */ \
    u8 unkB34;          /* 0xB34: (online) the server's answer to picking up (1 yes, 2 no) */ \
    u8 unkB35;          /* 0xB35: (online) for which request (cf. 0xDA7) */ \
    u8 unkB36[2]; \
    s8 unkB38;          /* 0xB38: (in a scene) 1 a motion to start, 2 it plays */ \
    u8 unkB39[3]; \
    s32 unkB3C;         /* 0xB3C: (in a scene) a bit per kind of move not taken up yet */ \
    s8 unkB40;          /* 0xB40 */ \
    s8 unkB41;          /* 0xB41 */ \
    s8 unkB42;          /* 0xB42 */ \
    s8 unkB43;          /* 0xB43: (in a scene) its motion */ \
    f32 unkB44;         /* 0xB44 */ \
    s32 unkB48;         /* 0xB48: what look mode 4 looks at: 0 the point 0xB54, 1 0xB4C */ \
    struct DrawObjFull *unkB4C; /* 0xB4C: the character (its bone 2, at bone 0's height + 0xB50) */ \
    s32 unkB50;         /* 0xB50 */ \
    f32 unkB54[3];      /* 0xB54 */ \
    s32 unkB60;         /* 0xB60: look mode 4's frames */ \
    s16 unkB64[3];      /* 0xB64 */ \
    u8 unkB6A[2]; \
    s16 unkB6C;         /* 0xB6C: (in a scene) moves on its own: which way (x, y), */ \
    s16 unkB6E; \
    f32 unkB70;         /* 0xB70: how fast, */ \
    s32 unkB74;         /* 0xB74: the turn per frame, */ \
    s32 unkB78;         /* 0xB78: frames left */ \
    s16 unkB7C;         /* 0xB7C: a third motion to add */ \
    u8 unkB7E[0xB8B - 0xB7E]; \
    u8 unkB8B;          /* 0xB8B: (in a scene) 0: the scale is 1 */ \
    void *unkB8C;       /* 0xB8C: where in a motion sequence */ \
    f32 unkB90;         /* 0xB90: how far tilted to the ground (0-1) */ \
    f32 unkB94;         /* 0xB94: its speed */ \
    u8 unkB98;          /* 0xB98: the character */ \
    s8 unkB99;          /* 0xB99: uses the shared motions */ \
    OBJ_B9A             /* 0xB9A */ \
    u8 unkB9B;          /* 0xB9B: condition (0 fine, 1 caution, 2 danger, 3 ...) */ \
    u8 unkB9C;          /* 0xB9C */ \
    F2_ONLY(u8 isNpc;)  /* (File 2: here, 0xBB4) */ \
    u8 unkB9D[0xBA0 - 0xB9D]; \
    s32 unkBA0;         /* 0xBA0: status (2: danger, 8: poisoned...) */ \
    s32 unkBA4;         /* 0xBA4: flags */ \
    f32 unkBA8;         /* 0xBA8: its motion's speed */ \
    s32 unkBAC;         /* 0xBAC */ \
    OBJ_BB0 \
    f32 unkBC0;         /* 0xBC0 */ \
    f32 unkBC4;         /* 0xBC4 */ \
    s16 unkBC8;         /* 0xBC8 */ \
    u8 unkBCA[3]; \
    u8 unkBCD;          /* 0xBCD: (aiming) 1 while the aim holds */ \
    s16 unkBCE;         /* 0xBCE: (players) the stick's heading in the world */ \
    u8 unkBD0;          /* 0xBD0 */ \
    u8 unkBD1;          /* 0xBD1: the head's look mode (func_0062F9B0) */ \
    s16 unkBD2;         /* 0xBD2: frames left of its turn */ \
    s16 unkBD4[2];      /* 0xBD4: the turn per frame (x, y) */ \
    s16 unkBD8[2];      /* 0xBD8: the head's angles (x, y; 0x10000 a turn) */ \
    s16 unkBDC[2];      /* 0xBDC: the same, as last set */ \
    struct DrawObjFull *unkBE0; /* 0xBE0: who it looks at */ \
    u8 unkBE4[0xBF0 - 0xBE4 - GAME(0, 8)]; \
    f32 unkBF0[16];     /* 0xBF0: the head bone's matrix */ \
    s16 unkC30;         /* 0xC30: frames before it looks for someone else */ \
    u16 unkC32;         /* 0xC32: the last hit's motion */ \
    f32 unkC34[3];      /* 0xC34: (going through a door) where it started */ \
    f32 unkC40[3];      /* 0xC40: the motion's root moves meanwhile */ \
    s16 unkC4C;         /* 0xC4C: the heading */ \
    s16 unkC4E;         /* 0xC4E: (aiming) the turn per frame */ \
    u16 unkC50;         /* 0xC50: the breathing timer */ \
    u8 unkC52;          /* 0xC52: its key */ \
    u8 unkC53[0xC58 - 0xC53]; \
    u16 unkC58;         /* 0xC58: (poison) frames to its next hurt */ \
    u16 unkC5A;         /* 0xC5A: (poison) frames left */ \
    u16 unkC5C;         /* 0xC5C: (down) frames to the next crawl */ \
    u16 unkC5E;         /* 0xC5E: frames before a dying player falls */ \
    u16 unkC60;         /* 0xC60: (bleeding) frames to its next hurt */ \
    u16 unkC62;         /* 0xC62: (0xBA4 & 0x1000) frames before it turns */ \
    u8 unkC64;          /* 0xC64 */ \
    u8 unkC65;          /* 0xC65: what hit it (1-4) */ \
    s16 unkC66;         /* 0xC66 */ \
    u8 unkC68[0xC74 - 0xC68]; \
    u8 unkC74;          /* 0xC74: (1) the action button asks for something */ \
    u8 unkC75;          /* 0xC75: what (1 a thing to open, 2 ...) */ \
    u8 unkC76;          /* 0xC76 */ \
    u8 unkC77; \
    u8 unkC78;          /* 0xC78: a pending pick-up (1) or 3 */ \
    u8 unkC79;          /* 0xC79: how it picks up an item (0-3 the height, 2 a carried one) */ \
    u8 unkC7A;          /* 0xC7A: the item it picks up */ \
    u8 unkC7B; \
    u8 unkC7C;          /* 0xC7C: the item in hand (0xFF: none) */ \
    u8 unkC7D;          /* 0xC7D */ \
    u8 unkC7E;          /* 0xC7E */ \
    u8 unkC7F;          /* 0xC7F */ \
    u8 unkC80[2]; \
    u8 unkC82;          /* 0xC82: the item slot in hand */ \
    u8 unkC83; \
    u8 unkC84[4];       /* 0xC84: effects on the character (script ops 0x39, 0x3A) */ \
    u8 unkC88[0x20];    /* 0xC88: (effects 400-420) */ \
    s16 unkCA8;         /* 0xCA8 */ \
    u8 unkCAA[0xCB0 - 0xCAA]; \
    u8 unkCB0;          /* 0xCB0 */ \
    u8 unkCB1[0xCB8 - 0xCB1]; \
    s32 unkCB8;         /* 0xCB8 */ \
    u8 unkCBC[0xCCC - 0xCBC - GAME(0, 8)]; \
    u8 color[4];        /* 0xCCC: r, g, b, a */ \
    u8 unkCD0[4]; \
    s16 unkCD4;         /* 0xCD4: (aiming) the aim's pitch */ \
    s16 unkCD6;         /* 0xCD6: its heading */ \
    s16 unkCD8;         /* 0xCD8 */ \
    u8 unkCDA[2]; \
    u8 unkCDC;          /* 0xCDC */ \
    u8 unkCDD; \
    u16 unkCDE;         /* 0xCDE: frames pushed against a wall */ \
    u8 unkCE0;          /* 0xCE0: (0xFF) its motion set is another character's */ \
    u8 unkCE1;          /* 0xCE1: which set (or that character's kind) */ \
    u8 unkCE2;          /* 0xCE2: 0x80 past frame unkCE3, 0x40 ... */ \
    u8 unkCE3;          /* 0xCE3 */ \
    u8 unkCE4[4]; \
    u32 unkCE8;         /* 0xCE8 */ \
    s32 unkCEC;         /* 0xCEC */ \
    s32 unkCF0;         /* 0xCF0 */ \
    f32 unkCF4[3];      /* 0xCF4: the last move */ \
    OBJ_D00 \
    void *motions2[3];  /* 0xD04: (as motions) */ \
    u8 unkD10[0xD28 - 0xD10]; \
    s32 unkD28;         /* 0xD28 */ \
    s32 unkD2C;         /* 0xD2C */ \
    u16 unkD30;         /* 0xD30: (players) enemies killed */ \
    u8 unkD32;          /* 0xD32 */ \
    u8 unkD33[0xD74 - 0xD33]; \
    f32 unkD74[3];      /* 0xD74: where a push ends */ \
    f32 unkD80[3];      /* 0xD80: the push per frame */ \
    s16 unkD8C;         /* 0xD8C: the heading a push ends on */ \
    s16 unkD8E;         /* 0xD8E: the turn per frame */ \
    u16 unkD90;         /* 0xD90: the push's frames left */ \
    u16 unkD92;         /* 0xD92: what it did with items this frame (1 took, 4 combined) */ \
    f32 unkD94[3];      /* 0xD94: the start position */ \
    s16 unkDA0;         /* 0xDA0: the start heading */

#ifdef VERSION_F2
#define OBJ_522
#define OBJ_B9A
#define OBJ_BB0 \
    u16 unkBB4;         /* 0xBC8 */ \
    u16 unkBB6; \
    u16 unkBB8; \
    u8 unkBBE; \
    u8 unkBBF; \
    u8 costume;         /* 0xBD0 */ \
    u8 unkBBD; \
    u16 unkBBA;         /* 0xBD2 */ \
    f32 unkBB0;
#define OBJ_D00
#else
#define OBJ_522 s16 unk522;
#define OBJ_B9A u8 unkB9A;
#define OBJ_BB0 \
    f32 unkBB0;         /* 0xBB0: D_00712280[kind] */ \
    u16 unkBB4;         /* 0xBB4: (NPCs) their model + 1 */ \
    u16 unkBB6;         /* 0xBB6: (players) the virus held back: 1 */ \
    u16 unkBB8;         /* 0xBB8: 2 */ \
    u16 unkBBA;         /* 0xBBA */ \
    u8 costume;         /* 0xBBC */ \
    u8 unkBBD; \
    u8 unkBBE;          /* 0xBBE: (NPCs) the model's virus rate (D_006E6BF0, by its low 3 bits) */ \
    u8 unkBBF;
#define OBJ_D00 u8 unkD00[4];
#endif

typedef struct DrawObjFull {
    OBJ_FIELDS(DrawObjFull)
    u8 unkDA2;          /* 0xDA2: the item (unkD92) */
    u8 unkDA3;          /* 0xDA3: the other one, or its holder */
    u8 unkDA4;          /* 0xDA4: the holder */
    u8 unkDA5;
    u8 unkDA6;          /* 0xDA6: (online) the last request's number */
    u8 unkDA7;          /* 0xDA7: (online) the current request */
    s8 talk;            /* 0xDA8: (players) wants to ad-lib */
    s8 talkCmd;         /* 0xDA9: which (D_0023AFA8 / D_0023AFB0) */
    s16 unkDAA;         /* 0xDAA */
    s8 others[4];       /* 0xDAC: (players) the other players' characters (-1: none) */
    s32 talkWait;       /* 0xDB0: frames before it may talk again */
    s32 unkDB4;         /* 0xDB4: the reply it talks with */
    u8 unkDB8[0xDBC - 0xDB8 + GAME(0, 0xC)];
    s16 unkDBC;         /* 0xDBC: frames left of ... */
    s16 unkDBE;         /* 0xDBE */
    s8 unkDC0;          /* 0xDC0 */
    s8 unkDC1;          /* 0xDC1 */
    s16 unkDC2;         /* 0xDC2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 unkDC4;
    s8 unkDC5;          /* 0xDC5: keep unkDC2 while within 300 */
    s8 unkDC6;
    s8 unkDC7;          /* 0xDC7: (an NPC) our player number, else -1 */
    s32 unkDC8;         /* 0xDC8: it has talked */
    s32 unkDCC;         /* 0xDCC: frames between its last two talks */
    s32 unkDD0;         /* 0xDD0: frames since it last talked */
    u8 unkDD4[0xE58 - 0xDD4];
    f32 unkE58[4][2][9];  /* 0xE58: the eyes' drift (func_005E9600; 3 used of each 9) */
    Ctrl ctrl;          /* 0xF78: (players) the controls */
    s16 unkFA8;         /* 0xFA8: (players) the stick's angle when the camera cut */
    s8 unkFAA;          /* 0xFAA: (players) keep the old direction since the cut */
    u8 unkFAB;
    s32 unkFAC;         /* 0xFAC: (players, online) */
    u8 unkFB0[0xFB4 - 0xFB0 + GAME(0, 0xC)];
    u8 held;            /* 0xFB4: (enemies) what they hold, 0xFF nothing */
    u8 unkFB5[2];
    u8 way;             /* 0xFB7: how it moves (func_0058C240) */
    u8 wayStep;         /* 0xFB8 */
    u8 unkFB9[0xFCC - 0xFB9];
    u8 unkFCC;          /* 0xFCC */
    u8 unkFCD[0xFDC - 0xFCD + GAME(0, 4)];
    f32 unkFDC[3];      /* 0xFDC: (way 1) where it walks to */
    u8 unkFE8[0xFF0 - 0xFE8 - GAME(0, 3)];
#ifndef VERSION_F2
    u8 isNpc;           /* 0xFF0: (players) a computer-controlled partner */
#endif
    /* the partner's AI (SINGLE.BIN) */
    u8 unkFF1;          /* 0xFF1 */
    u8 unkFF2[2];
    u16 unkFF4;         /* 0xFF4 */
    u16 unkFF6;         /* 0xFF6: unkFF4 before */
    u16 unkFF8;         /* 0xFF8 */
    u16 unkFFA;         /* 0xFFA: unkFF8 before */
    u8 unkFFC[4];       /* 0xFFC: (partners) the thinking step's state */
    u16 unk1000[4];     /* 0x1000: (partners) its timers */
    u8 unk1008[4];      /* 0x1008: (partners) the thinking step's sub-step */
    s8 unk100C;         /* 0x100C: (partners) the place they wait at */
    s8 unk100D;         /* 0x100D: (partners) the place it heads for */
    s8 unk100E;         /* 0x100E: (partners) the place it goes to next */
    s8 unk100F;         /* 0x100F: unk100E before */
    f32 unk1010[3];     /* 0x1010: (partners) where it heads */
    f32 unk101C[3];     /* 0x101C: unk100E's point */
    f32 unk1028[3];     /* 0x1028: unk100F's */
    s32 unk1034;        /* 0x1034 */
    u16 unk1038;        /* 0x1038: (partners) the heading it wants */
    u8 unk103A;         /* 0x103A: (partners) the moving step's state */
    u8 aim;             /* 0x103B: (partners fighting) how it aims (0 not, 2 lets go) */
    u8 foe;             /* 0x103C: its enemy's class (D_00839AB0) */
    u8 arms;            /* 0x103D: what it fights with */
    u8 plan;            /* 0x103E: its D_00839BA0 entry */
    u8 unk103F;         /* 0x103F */
    u16 unk1040;        /* 0x1040: a timer */
    u16 unk1042;        /* 0x1042 */
    u16 unk1044;        /* 0x1044: a timer */
    u16 unk1046;        /* 0x1046 */
    s32 fight;          /* 0x1048: flags (8: over) */
    s32 unk104C;        /* 0x104C */
    u8 unk1050;         /* 0x1050 */
    u8 unk1051[3];      /* 0x1051 */
    u16 unk1054;        /* 0x1054: (partners) how it moves (1, 2, 8, 9: climbing...) */
    u16 unk1056;        /* 0x1056 */
    u16 unk1058;        /* 0x1058: (partners) the room it heads for */
    s8 unk105A;         /* 0x105A */
    u8 unk105B;         /* 0x105B */
    u8 unk105C[4];
    s32 unk1060;        /* 0x1060: (partners) frames left */
    u8 unk1064;         /* 0x1064 */
    s8 unk1065;         /* 0x1065: (partners) the place it was at when it last looked for a way */
    s8 unk1066;         /* 0x1066: (partners) unk100C when it set out */
    s8 mode;            /* 0x1067: its D_00838860 entry */
    void *unk1068;      /* 0x1068: (partners) the thing it aims at */
    u8 unk106C;         /* 0x106C: (partners) how near the nearest dangerous enemy is (0-2, 3 none) */
    u8 unk106D;         /* 0x106D: unk106C last frame */
    s8 unk106E;         /* 0x106E: that enemy (D_003FFCA0 index; -1 none) */
    u8 unk106F;         /* 0x106F: unk54F last frame */
    u16 unk1070;        /* 0x1070 */
    u16 unk1072;        /* 0x1072: (partners) frames to the next idle remark */
    s8 unk1074;         /* 0x1074 */
    u8 unk1075;         /* 0x1075 */
    u8 unk1076;         /* 0x1076: unk1075 last frame */
    F2_ONLY(u8 unk1077_;)
    u8 unk1077;         /* 0x1077: in danger (by D_00838CD0) */
    F2_ONLY(u8 unk1078_[3];)
    u8 unk1078;         /* 0x1078: func_005C6170's */
    u8 unk1079;         /* 0x1079: unk1078 last frame */
    u8 unk107A;         /* 0x107A: func_005C6240's */
    u8 unk107B;         /* 0x107B: unk107A last frame */
    u16 unk107C;        /* 0x107C */
    u8 unk107E;         /* 0x107E: (partners) enemies in view */
    u8 unk107F;         /* 0x107F: unk107E last frame */
    u8 unk1080;         /* 0x1080 */
    u8 unk1081;         /* 0x1081: (partners) 1/2 when the other partner leads */
    u8 unk1082;         /* 0x1082: unk1075 changed */
    u8 unk1083;         /* 0x1083 */
    u16 unk1084;        /* 0x1084: frames unk10B8 holds */
    u16 unk1086;        /* 0x1086 */
    u16 unk1088;        /* 0x1088 */
    u16 unk108A;        /* 0x108A */
#ifdef VERSION_F2
    u8 unk108C;
    u8 unk1090;
#else
    u8 unk108C[4];
    s32 unk1090;        /* 0x1090: (partners) an item (func_00835C50's, or ours in hand) */
#endif
    u8 unk1094;         /* 0x1094: (partners) where the item is */
    u8 unk1095;         /* 0x1095: (partners) an item was found */
    u16 unk1096;        /* 0x1096 */
    u8 unk1098;         /* 0x1098 */
    u8 unk1099;         /* 0x1099 */
    u16 unk109A;        /* 0x109A */
    s32 unk109C;        /* 0x109C */
    s32 unk10A0;        /* 0x10A0 */
    u32 unk10A4;        /* 0x10A4: (partners) frames stuck */
    F2_ONLY(u8 unk10A8_[0xC];)
    s8 unk10A8;         /* 0x10A8 */
    u8 unk10A9;         /* 0x10A9 */
    s16 unk10AA;        /* 0x10AA */
    void *modeInfo;     /* 0x10AC: &D_00838860[mode] */
    u8 unk10B0[8];      /* 0x10B0: from modeInfo */
    u8 unk10B8[8];      /* 0x10B8 */
    u8 unk10C0[8];      /* 0x10C0 */
    u8 unk10C8[8];      /* 0x10C8: unk10B0 + unk10B8 + unk10C0 */
    u8 unk10D0[0x10E0 - 0x10D0 - GAME(0, 8)];
} DrawObjFull;          /* 0x10E0: a player's size (enemies are 0x1170, things 0xD90) */

/* The NPCs (survivors and such, pool D_003E8230[10]: 0x1170 bytes). */
typedef struct Npc {
    OBJ_FIELDS(Npc)
    u8 unkDA2[0xE58 - 0xDA2 + GAME(0, 0xC)];
    s32 unkE58[4][2][9]; /* 0xE58 */
    u8 unkF78[0xFB4 - 0xF78 + GAME(0, 0xC)];
    u8 held;            /* 0xFB4 */
    u8 slot;            /* 0xFB5: its D_003614F0 record */
    u8 unkFB6;
    u8 unkFB7;          /* 0xFB7 */
    s8 unkFB8[4];       /* 0xFB8 */
    u8 unkFBC[8];
    s16 unkFC4[3];      /* 0xFC4: its kind's own counters */
    s16 unkFCA;         /* 0xFCA: frames before it looks for a player again */
    u8 unkFCC;
    s8 unkFCD;          /* 0xFCD: how it looks for a player (func_005F3C90) */
    u8 unkFCE;
    s8 unkFCF;          /* 0xFCF: state */
    u8 unkFD0[4];       /* 0xFD0 */
    s16 unkFD4;         /* 0xFD4: the motion in mode 8 */
    u8 unkFD6;          /* 0xFD6 */
    s8 unkFD7;          /* 0xFD7 */
    F2_ONLY(u8 unkFD8_[4];)
    f32 unkFD8;         /* 0xFD8: how near it follows */
    f32 unkFDC[3];      /* 0xFDC: where it walks to */
    u8 unkFE8[12];
    u16 unkFF4;         /* 0xFF4: the heading in mode 3 or 0xD */
    u8 unkFF6;          /* 0xFF6: what it looks for (a player number, character, NPC model...) */
    u8 unkFF7[0x101F - 0xFF7 - GAME(0, 2)];
    u8 unk101F;         /* 0x101F */
    u8 unk1020;         /* 0x1020 */
    u8 unk1021[GAME(3, 1)];
    DrawObjFull *unk1024; /* 0x1024: the player it found */
    u8 unk1028[0x102C - 0x1028];
    s8 unk102C;         /* 0x102C */
    u8 unk102D[0x1040 - 0x102D];
    s32 unk1040[3];     /* 0x1040 */
    u8 unk104C[0x10A4 - 0x104C];
    u8 unk10A4[0x1124 - 0x10A4 - GAME(0, 4)]; /* 0x10A4: (NpcCycle) */
    f32 goal[3];        /* 0x1124: where its kind sends it */
    u8 unk1130[4];
    u8 unk1134[4];      /* 0x1134 */
    s8 unk1138;         /* 0x1138: a func_00652B50 request pending */
    u8 unk1139;         /* 0x1139: its argument */
    u8 unk113A[2];
    u8 unk113C;         /* 0x113C */
    u8 unk113D[0x1150 - 0x113D - GAME(0, 1)];
    F2_ONLY(u8 unk1155;)
    s32 unk1150;        /* 0x1150 */
    F2_ONLY(s32 unk1154_;)
    u8 unk1154;         /* 0x1154 */
#ifndef VERSION_F2
    u8 unk1155;         /* 0x1155 */
    u8 unk1156[6];
#endif
    u8 unk115C;         /* 0x115C */
#ifndef VERSION_F2
    u8 unk115D;
#endif
    s16 unk115E;        /* 0x115E */
    u8 unk1160[2];
    s8 unk1162;         /* 0x1162 */
    u8 unk1163[0x1170 - 0x1163 - GAME(0, 4)];
} Npc;                  /* 0x1170 */

#endif

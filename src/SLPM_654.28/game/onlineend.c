#include "common.h"
#ifdef VERSION_F2
#include "enemy.h"
#endif
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"

/* (Online) The end of a match: we died, "continue" or got out, then the results screen. The screen is single/results.c's with more to it: the other
   players with their numbers, who can be put on our list; what we have done, in numbers; the events seen. */

/* A piece of the screen: a part of a texture (parts[what]) or, kind 1, a plain rectangle. */
typedef struct {
    s16 what;           /* 0x0 */
    s8 kind;            /* 0x2 */
    s8 flip;            /* 0x3 */
    s16 x, y, w, h;     /* 0x4 */
} Piece;

typedef struct {
    s32 tex;            /* 0x0 */
    u16 x, y, w, h;     /* 0x4 */
} TexPart;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} Rect2D;

/* The screen's work (0x540 bytes, in the script's buffer). */
typedef struct {
    u8 step;            /* 0x000: 0 starts, 1 the results, 3 and 4 end */
    u8 page;            /* 0x001: 0 the players, 1 our numbers, 2 the events */
    u8 unk2[6];
    u16 pressed;        /* 0x008 */
    u16 repeat;         /* 0x00A */
    s32 tex[6];         /* 0x00C */
    u8 unk24[0x4C - 0x24];
    u8 *names;          /* 0x04C: the events' names: 64 of 0x40 bytes per scenario, inverted */
    u8 name[0x40];      /* 0x050: one of them, readable */
    u8 *unk90;          /* 0x090 */
    u8 unk94[0xB4 - 0x94];
    u8 *lines;          /* 0x0B4 */
    s32 nevents;        /* 0x0B8 */
    s32 top;            /* 0x0BC: the first one shown */
    s32 events[0x40];   /* 0x0C0: the events seen, -1 ended */
    s32 hours;          /* 0x1C0 */
    s32 minutes;        /* 0x1C4 */
    s32 seconds;        /* 0x1C8 */
    s32 scen;           /* 0x1CC: its place in D_006DA310 */
    u8 unk1D0[0x318 - 0x1D0];
    s32 timer;          /* 0x318 */
    u16 spin;           /* 0x31C */
    s16 wait;           /* 0x31E */
    char ourName[0x40]; /* 0x320 */
    char ourId[0x40];   /* 0x360 */
    char othersName[3][0x40];   /* 0x3A0 */
    char othersId[3][0x40];     /* 0x460 */
    s8 others;          /* 0x520: how many */
    s8 who[3];          /* 0x521: their characters */
    s8 cursor;          /* 0x524: 3 the way out */
    u8 chosen;          /* 0x525: a bit each: he comes on our list */
    s8 nchosen;         /* 0x526: those who aren't on it */
    u8 unk527;
    s32 idle;           /* 0x528: frames without a button */
    s32 room;           /* 0x52C: places on our list */
    s32 known[3];       /* 0x530: 1 he can't be put on it, 2 he is */
    u8 unk53C[4];
} OnlineResults;

typedef struct {
    s16 x, y;
} Pos2;

typedef struct {
    char c[7];
} Ranks;

extern OnlineResults *D_0023BEA4;
extern u8 D_0023BEA8[];         /* our shots in % (submain/shotstats.c) */
extern DrawObjFull D_00476DD0[];
extern u32 D_003063E0[];        /* the buttons pressed, */
extern u32 D_003063F8[];        /* with repeat */
extern u32 D_003064D0[];
extern u8 D_003065CC[];         /* a movie on the whole screen */
extern u8 D_002F88B3[];         /* the scenario's number */
extern u8 D_0048AEA9[];         /* files found */
extern u16 D_0048BE02[];        /* and which */
extern u8 D_0048BF9B[];
extern u32 D_00389654[];        /* the points */
extern u16 D_00389688[];        /* what we have done, in numbers */
extern u8 D_00389694[];         /* 0: a bonus */
extern u8 D_00389695[];         /* 0: a bonus */
extern struct {
    u8 unk0[0x48];
    u32 events[2];
    u8 unk50[8];
    u16 unlocked;
} D_00389650;                   /* what was played: a bit per event seen */
extern u8 D_003896A5[];         /* a new best score */
extern u8 D_003896A6[];         /* a new best time */
extern u8 D_003896A7[];         /* the rank */
extern u16 D_00358F00[][6];     /* the extra characters, 999 ended */
extern s32 D_006DA310[5];       /* the scenarios' numbers */
extern s32 D_006DA2F0[6];       /* where each texture is in the file */
extern TexPart D_006D8F80[];
extern u8 D_006D8F60[];         /* a picture on the whole screen */
extern u32 D_006D9520[];        /* colours */
extern u32 D_006D9524[];
extern u32 D_006D9528[];
extern u32 D_006D9530[];
extern Piece D_006D9540[], D_006D9580[], D_006D9688[], D_006D96A0[], D_006D9720[], D_006D975C[], D_006D9830[], D_006D983C[], D_006D9848[];
extern Piece D_006D986C[], D_006D9878[], D_006D9890[], D_006D989C[], D_006D98A8[], D_006D98F0[], D_006D98FC[], D_006D9950[], D_006D9A40[];
extern Piece D_006D9A60[], D_006D9A78[], D_006D9AE0[], D_006D9B28[], D_006D9C50[], D_006D9C80[], D_006D9CE0[], D_006D9D58[];
extern Piece D_006DA0B0[], D_006DA0BC[], D_006DA11C[], D_006DA29C[], D_006DA2A8[];
extern Pos2 D_006D98C0[], D_006D9A90[], D_006D9C20[], D_006D9FE0[], D_006DA060[], D_006DA090[], D_006DA2C0[], D_0023AAA0[], D_0023AAB0[];
extern char *D_006DA020[];
extern char *D_0023AAA8;
extern char *D_0023AAAC;
extern Ranks D_0023AAB8;        /* the ranks' letters */
extern Ranks D_0023AAC0;
extern GameState *D_0023AAD0;
extern s8 D_008B90A3;           /* (NETAQ.BIN) */
extern char D_0070A7A0[], D_0070A7D0[], D_0070A7F0[], D_0070AA00[], D_0070AA30[], D_0070AA60[], D_0070AA90[];
extern char D_0070AAB8[], D_0070AAC0[], D_0070AAC8[], D_0070AAD0[], D_0070AAE8[], D_0070AAF0[], D_0070AB00[], D_0070AB20[], D_0070AB38[], D_0070AB40[];
extern char D_0070AB48[], D_0070AB50[], D_0070AB58[], D_0070AB60[], D_0070AB68[], D_0070AB88[], D_0070AB90[], D_0070AB98[], D_0070ABD0[];

void *memset(void *p, s32 c, u32 n);
u32 strlen(const char *s);
char *strcat(char *d, const char *s);
s32 sprintf(char *s, const char *f, ...);
void func_0018D730(void);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(Sprite2D *s);
s32 func_001AAE10(Rect2D *r);
void func_001AC210(void);
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid);
void func_001AD1E0(s32 n);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 a, s32 b, char *name, s32 d);
s32 func_001ADBA0(s32 a);
void func_001ADC30(s32 a);
void func_001AE290(void);
void func_001AE430(s32 a, s32 b);
void func_001AE810(void *src, void *dst);
void func_001AE8E0(s32 a);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC00(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
void func_001B6EF0(s32 se);
void func_001B9E90(void);
s32 func_001B9EB0(void);
void func_001BA0B0(s32 a, s32 b);
void func_001BA0F0(s32 a);
void func_001BA7A0(s32 frames);
void func_001BA870(void);
char *func_001C0180(s32 n);
char *func_001C01C0(s32 n);
char *func_001C0240(s32 n);
char *func_001C0280(s32 n);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
void func_001CFC50(void);
void *func_001CFE20(s32 id, u32 addr);
void func_001D0300(s32 id, s32 n);
void func_001D0440(s32 id);
s32 func_001D04D0(s32 id);
void func_001D6CF0(void);
void func_003419C0(void);
void func_00349E20(void);
s32 func_0034A290(void);
s32 func_0034A2F0(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034BBC0(u8 offline);
void func_0034CE90(u8 *p);
u8 func_0034D0C0(DrawObjFull *o);
u8 func_0034D570(void);
void func_005D21E0(void);
void func_005D2240(void);
void func_005D2270(void);
f32 func_00636540(DrawObjFull *o);
void func_006AB4E0(s32 which);
char *func_006AB9D0(s32 id);
void func_006B9420(void);
s32 func_008241F0(s8 num, char *id, char *name);        /* NETAQ.BIN: a player's names, */
s32 func_008243B0(void);                                /* the room on our list, */
s32 func_008243F0(char *id, char *name);                /* is he on it, */
void func_00824490(s32 num);                            /* he comes on it */
void func_008244F0(s32 a);

void func_005CFA30(void);
s32 func_005CFB00(void);
void func_005D04B0(void);
void func_005D0D10(void);
void func_005D15C0(void);
void func_005D1940(void);
void func_005D1B20(Piece *p, s32 n, u32 color, s32 add);
void func_005D1D50(Piece *p, TexPart *t, s32 n, u32 color, s32 add);
char *func_005D1F70(s32 scen, s32 n);
u16 func_005D1FF0(u16 id);
void func_005D2050(void);
void func_005D20E0(u16 n);
void func_005D2170(void);

#define W D_0023BEA4
#define LINE FIELD(&D_0048BF60, s8, 0xC9)       /* the connection: below 0 it is gone, -2 for good */
#define SHOW(pieces, n) func_005D1B20(pieces, n, 0xFFFFFFFF, 0)
#define TEXT(at, s) { \
    func_001B4320((at).x, (at).y); \
    func_001B43C0(s); \
}

/* The picture with "please wait". */
void func_005CEB60(void) {
    func_001CFC50();
    if (func_001D04D0(0x4000) == 0) {
        u32 p = (u32)D_00306590.unk4C;

        if (func_001CFBB0(D_0070A7A0, (void *)p, 1, 0) != 0) {
            func_001CFE20(0x4000, p);
        }
    }
}

void func_005CEBC0(void) {
    func_001D0300(0x4000, 1);
    func_0018D730();
}

void func_005CEBF0(void) {
    s32 h = func_001D04D0(0x4000);

    if (h != 0) {
        func_001AE8E0(0);
        func_001AE290();
        func_001AE9C0(0xD, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, &h);
        func_001AE9C0(4, h);
        func_001AE430(4, 5);
        func_001AAB10((Sprite2D *)D_006D8F60);
    }
}

#define NEXT_STEP(frames) { \
    g->timer = (frames); \
    g->step++; \
}
#define GO(n, frames) { \
    g->timer = (frames); \
    g->step = (n); \
}
#define SKIPPED (D_003064D0[0] & 0x8000)

/* State 12, online: how it ended (gametask.c's func_005CECA0); if the line is down, a picture says so. */
void func_005CF250(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005CF250(void) {
    GameState *g = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        D_00306590.unk1A = D_002F88B3[0];
        if (LINE < 0) {
            if (LINE == -2) {
                func_001AEC00();
                g->step = 3;
                break;
            }
        } else {
            func_008244F0(2);
        }
        if (g->unkA6 != 0 && g->unkA7 != 0) {
            func_001AEC00();
            g->step = 3;
            break;
        }
        func_001AEC00();
        switch (D_00306590.unk1A) {
        case 0x29:
            g->step = 13;
            func_001AD470();
            break;
        case 0x23:
            g->step = 6;
            func_001AD470();
            break;
        default:
            GO(11, 30)
            break;
        }
        break;
    case 1:
        if (func_001B9EB0() != 0) {
            func_001AE8E0(0);
            g->step++;
        }
        break;
    case 2:
        func_001AC210();
        func_001AD470();
        func_003419C0();
        func_005CE710(13);
        break;
    case 3:
        if (LINE < 0) {
            func_005CEB60();
            GO(9, 150)
            func_001BA7A0(10);
        } else {
            D_0048BF9B[0] = 1;
            func_0034A600();
            NEXT_STEP(150)
        }
        break;
    case 4:
        g->timer--;
        if (func_0034A290() == 2 || g->timer <= 0) {
            func_001AD1E0(1);
            func_001BA870();
            NEXT_STEP(0)
        }
        break;
    case 5:
        if (func_0034A2F0() == 0) {
            func_00349E20();
            GO(11, 30)
        } else if (SKIPPED) {
            func_001AD470();
            D_003065CC[0] = 0;
            func_00349E20();
            GO(11, 30)
        }
        break;
    case 6:
        func_0034A6F0();
        g->timer = 150;
        func_001BA870();
        g->step++;
        break;
    case 7:
        g->timer--;
        if (func_0034A290() == 2 || g->timer <= 0) {
            func_001AD1E0(1);
            NEXT_STEP(0)
        }
        break;
    case 8:
        if (func_0034A2F0() == 0) {
            func_00349E20();
            GO(11, 30)
        } else if (SKIPPED) {
            func_001AD470();
            D_003065CC[0] = 0;
            func_00349E20();
            GO(11, 30)
        }
        break;
    case 9:
        if (g->timer != 0) {
            g->timer--;
        }
        if (g->timer < 31 && ((D_003064D0[0] & 0xFFF0) || g->timer == 0)) {
            g->step++;
            func_001BA7A0(9);
            g->timer = 10;
        }
        func_005CEBF0();
        break;
    case 10:
        if (--g->timer == 0) {
            func_005CEBC0();
            g->step++;
        } else {
            func_005CEBF0();
        }
        break;
    case 11:
        if (--g->timer <= 0) {
            func_001AC210();
            func_001AD470();
            func_003419C0();
            NEXT_STEP(0)
        }
        break;
    case 12:
        if (LINE == -2) {
            func_001B9E90();
            func_001BA870();
            func_001BA0F0(0);
            func_001BA0B0(1, 1);
            func_001CFC50();
            func_005CE710(15);
        } else {
            func_005CE710(13);
        }
        break;
    case 13:
        func_001ADA60(1, 0, D_0070A7D0, 0);
        NEXT_STEP(150)
        /* fallthrough */
    case 14:
        g->timer--;
        if (func_001ADBA0(1) != 0 || g->timer == 0) {
            func_0034A480(0);
            NEXT_STEP(150)
        }
        break;
    case 15:
        g->timer--;
        if (func_0034A290() == 2 || g->timer == 0) {
            func_001ADC30(1);
            g->step++;
        }
        break;
    case 16:
        if (func_0034A2F0() == 0) {
            D_003065CC[0] = 0;
            func_00349E20();
            NEXT_STEP(10)
        } else if (SKIPPED) {
            func_001AD470();
            D_003065CC[0] = 0;
            func_00349E20();
            NEXT_STEP(10)
        }
        break;
    case 17:
        if (--g->timer == 0) {
            func_001ADA60(1, 0, D_0070A7F0, 0);
            NEXT_STEP(150)
        }
        break;
    case 18:
        if (--g->timer == 0) {
            func_0034A480(1);
            NEXT_STEP(150)
        }
        break;
    case 19:
        g->timer--;
        if (func_0034A290() == 2 || g->timer == 0) {
            func_001ADC30(1);
            g->step++;
        }
        break;
    case 20:
        if (func_0034A2F0() == 0) {
            D_003065CC[0] = 0;
            func_00349E20();
            GO(11, 30)
        } else if (SKIPPED) {
            D_003065CC[0] = 0;
            func_00349E20();
            GO(11, 30)
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_002F88B6[];
extern u8 F2_D_001B3FA0[];
void F2_func_001C2920(void);
void F2_func_001C2930(void);
s32 F2_func_001CE640(void);
void F2_func_0034DBC0(s32 arg0);
s32 F2_func_0034E530(s32 arg0);
void func_001AEC40(s32 arg0);
void func_001AECB0(void *);
void func_001AEE30(void);
void func_001B3960(void);
void F2_func_0034DFD0(void);
s32 func_0034B080(s32 x);

void func_005CF250(void) {
    s16 temp_v0;
    s16 temp_v1;
    s16 temp_v1_2;

    s8 var_v1;

    switch (D_0048BF60.step) {
    case 0:
        if (((s8)D_0048BF60.unkCC[1] < 0) || (F2_func_001CE640() == 0)) {
            func_001AEE30();
            *D_002F88B3 = (u8)D_00306590.unk1A;
            *D_002F88B6 = func_0034B080((s32)D_00306590.unk1A);
            if ((s8)D_0048BF60.unkCC[1] < 0) {
                if ((s8)D_0048BF60.unkCC[1] == -2) {
                    func_001AEC00();
                    var_v1 = 3;
                    goto block_77;
                }
                goto block_8;
            }
            func_008244F0(2);
block_8:
            if ((D_0048BF60.unkA6 != 0) && (D_0048BF60.unkA7 != 0)) {
                func_001AEC00();
                var_v1 = 3;
block_77:
                D_0048BF60.step = var_v1;
            } else {
                func_001AEC00();
                if (D_00306590.unk1A != 6) {
                    D_0048BF60.step = 6;
                    func_001AD470();
                    return;
                }
                D_0048BF60.step = 0xD;
                func_001AD470();
                return;
            }
        } else {
        default:;
        }
        break;
    case 1:
        if (func_001B9EB0() != 0) {
            func_001AE8E0(0);
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 2:
        func_001AC210();
        func_001AD470();
        func_003419C0();
        func_005CE710(0xD);
        break;
    case 3:
        if ((s8)D_0048BF60.unkCC[1] < 0) {
            func_005CEB60();
            D_0048BF60.timer = 0x96;
            D_0048BF60.step = 9;
            func_001BA7A0(0xA);
            return;
        }
        D_0048BF60.unk3B = 1;
        func_0034A600();
        D_0048BF60.timer = 0x96;
        var_v1 = D_0048BF60.step + 1;
        goto block_77;
    case 4:
        D_0048BF60.timer -= 1;
        if ((func_0034A290() == 2) || (D_0048BF60.timer <= 0)) {
            func_001AD1E0(0);
            func_001BA870();
            D_0048BF60.timer = 0;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 5:
        if (func_0034A2F0() == 0) {
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        if (*D_003064D0 & 0x8000) {
            func_001AD470();
            D_00306590.unk3C = 0;
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        break;
    case 6:
        if (F2_func_0034E530((s32)D_00306590.unk1A) != 0) {
            F2_func_0034DFD0();
        } else {
            func_0034A6F0();
        }
        D_0048BF60.timer = 0x96;
        func_001BA870();
        var_v1 = D_0048BF60.step + 1;
        goto block_77;
    case 7:
        D_0048BF60.timer -= 1;
        if ((func_0034A290() == 2) || (D_0048BF60.timer <= 0)) {
            func_001AD1E0(0);
            D_0048BF60.timer = 0;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 8:
        if (func_0034A2F0() == 0) {
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        if (*D_003064D0 & 0x8000) {
            func_001AD470();
            D_00306590.unk3C = 0;
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        break;
    case 9:
        if (D_0048BF60.timer != 0) {
            D_0048BF60.timer -= 1;
        }
        if ((D_0048BF60.timer < 0x1F) && ((*D_003064D0 & 0xFFF0) || (D_0048BF60.timer == 0))) {
            D_0048BF60.step += 1;
            func_001BA7A0(9);
            D_0048BF60.timer = 0xA;
        }
        func_005CEBF0();
        break;
    case 0xA:
        temp_v0 = D_0048BF60.timer - 1;
        D_0048BF60.timer = temp_v0;
        if (((s16)(temp_v0)) == 0) {
            func_005CEBC0();
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        func_005CEBF0();
        break;
    case 0xB:
        temp_v1 = D_0048BF60.timer - 1;
        D_0048BF60.timer = temp_v1;
        if (((s16)(temp_v1)) <= 0) {
            func_001AC210();
            func_001AD470();
            func_003419C0();
            D_0048BF60.timer = 0;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0xC:
        if ((s8)D_0048BF60.unkCC[1] == -2) {
            func_001B9E90();
            func_001BA870();
            func_001BA0F0(0);
            func_001BA0B0(1, 1);
            func_001CFC50();
            func_005CE710(0xF);
            return;
        }
        func_005CE710(0xD);
        break;
    case 0xD:
        func_001ADA60(0, 0, (char *)D_0070A7D0, 0);
        D_0048BF60.timer = 0x96;
        D_0048BF60.step += 1;
    case 0xE:
        D_0048BF60.timer -= 1;
        if ((func_001ADBA0(0) != 0) || (D_0048BF60.timer == 0)) {
            func_0034A480(0);
            D_0048BF60.timer = 0x96;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0xF:
        D_0048BF60.timer -= 1;
        if ((func_0034A290() == 2) || (D_0048BF60.timer == 0)) {
            func_001ADC30(0);
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0x10:
        if (func_0034A2F0() == 0) {
            D_00306590.unk3C = 0;
            func_00349E20();
            D_0048BF60.timer = 0xA;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        if (*D_003064D0 & 0x8000) {
            func_001AD470();
            D_00306590.unk3C = 0;
            func_00349E20();
            D_0048BF60.timer = 0xA;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0x11:
        temp_v1_2 = D_0048BF60.timer - 1;
        D_0048BF60.timer = temp_v1_2;
        if (((s16)(temp_v1_2)) == 0) {
            func_001AEC40((s32)F2_D_001B3FA0);
            F2_func_0034DBC0((s32)FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0));
            D_0048BF60.timer = 0x96;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0x12:
        D_0048BF60.timer -= 1;
        if ((func_001ADBA0(0) == 1) || (D_0048BF60.timer == 0)) {
            func_0034A480(FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0) + 1);
            D_0048BF60.timer = 0x96;
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0x13:
        D_0048BF60.timer -= 1;
        if ((func_0034A290() == 2) || (D_0048BF60.timer == 0)) {
            F2_func_001C2920();
            func_001ADC30(0);
            var_v1 = D_0048BF60.step + 1;
            goto block_77;
        }
        break;
    case 0x14:
        if (func_0034A2F0() == 0) {
            D_00306590.unk3C = 0;
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        F2_func_001C2930();
        if (*D_003064D0 & 0x8000) {
            func_001AECB0(F2_D_001B3FA0);
            func_001B3960();
            D_00306590.unk3C = 0;
            func_00349E20();
            var_v1 = 0xB;
            D_0048BF60.timer = 0x1E;
            goto block_77;
        }
        break;
    }
}
#endif
#endif

/* Reads the screen's textures. */
void func_005CF940(void) {
    u8 *buf;
    u8 *tex;
    s32 *h;
    s32 i;

    func_001D0440(0x2600);
    buf = (u8 *)D_00306590.unk4C;
    tex = (u8 *)((u32)buf + 0x100000);
    if (func_001CFBB0(D_0070AA00, buf, 1, 0) != 0) {
        func_001AE810(buf, tex);
        h = W->tex;
        for (i = 0; i < 6; i++, h++) {
            func_001CFE20(i + 0x2600, (u32)(tex + D_006DA2F0[i]));
            *h = func_001D04D0(i + 0x2600);
        }
        D_0048BF60.unkAE = 0;
        D_0048BF60.unkAC = 0;
        D_0048BF60.unkAD = 0;
        D_0048BF60.unk28 = 0;
        D_0048BF60.unkCA = 0;
        func_006AB4E0(0);
    }
}

/* Starts the screen: its files are read and what was played is counted. */
#ifndef VERSION_F2
void func_005CFA30(void) {
    s32 n;

    W = (OnlineResults *)D_00306590.script;
    memset(W, 0, sizeof(OnlineResults));
    func_005CF940();
    W->names = D_00306590.unk6C;
    n = func_001CFBB0(D_0070AA30, W->names, 1, 0);
    W->unk90 = W->names + n;
    n = func_001CFBB0(D_0070AA60, W->unk90, 1, 0);
    W->lines = W->unk90 + n;
    func_001CFBB0(D_0070AA90, W->lines, 1, 0);
    func_001D6CF0();
    func_0034BBC0(0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0034F0B0(s32 arg0);
void F2_func_005D0E40(void);
s32 F2_func_006BA8B0(void);

void func_005CFA30(void) {
    D_0023BEA4 = (OnlineResults *)((s32) D_00306590.script);
    memset((u8 *) D_0023BEA4, 0, 0x540U);
    FIELD(D_0023BEA4, u8 *, 0x4C) = (u8 *) D_00306590.unk6C;
    FIELD(D_0023BEA4, u8 *, 0xB4) = &FIELD(D_0023BEA4, u8 *, 0x4C)[func_001CFBB0((const char *)D_0070AA30, FIELD(D_0023BEA4, u8 *, 0x4C), 1, 0)];
    func_001CFBB0((const char *)D_0070AA60, FIELD(D_0023BEA4, u8 *, 0xB4), 1, 0);
    func_001D6CF0();
    F2_func_005D0E40();
    FIELD(D_0023BEA4, s32, 0x90) = F2_func_006BA8B0();
    F2_func_0034F0B0(0);
}
#endif

/* The screen, a frame: 1 once it is over. */
#ifdef NON_MATCHING   /* first draft */
s32 func_005CFB00(void) {
    DrawObjFull *p;
    s32 n;
    s32 i;
    s32 t;

    W->pressed = D_003063E0[0];
    W->repeat = D_003063F8[0];
    switch (W->step) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (D_00306590.unk1A == D_006DA310[i]) {
                break;
            }
        }
        W->scen = i;
        t = D_0048BF60.unk18;
        W->hours = t / 108000;
        if (W->hours > 999) {
            W->hours = 999;
            W->minutes = 59;
            W->seconds = 59;
        } else {
            t -= W->hours * 108000;
            W->minutes = t / 1800;
            t -= W->minutes * 1800;
            W->seconds = t / 30;
        }
        n = 0;
        for (i = 0; i < 0x40; i++) {
            W->events[i] = -1;
        }
        for (i = 0; i < 0x40; i++) {
            if (D_00389650.events[i >> 5] & (1 << (i & 0x1F))) {
                W->events[n++] = i;
            }
        }
        W->nevents = n;
        W->top = 0;
        W->others = 0;
        W->chosen = 0;
        W->nchosen = 0;
        W->ourName[0] = 0;
        W->ourId[0] = 0;
        for (i = 0; i < 3; i++) {
            W->othersName[i][0] = 0;
            W->othersId[i][0] = 0;
        }
        W->room = func_008243B0();
        n = 0;
        for (i = 0; i < 4; i++) {
            p = &D_00476DD0[i];
            if (p->active == 0) {
                continue;
            }
            if (D_0048BF60.unk1D == p->kind) {
                func_008241F0((s8)p->unkB98, W->ourId, W->ourName);
            } else {
                func_008241F0((s8)p->unkB98, W->othersId[n], W->othersName[n]);
                W->who[n] = i;
                W->known[n] = func_008243F0(W->othersId[n], W->othersName[n]);
                n++;
            }
        }
        W->others = n;
        if (D_00306590.unk1A == 0x29) {
            func_001ACCC0(0, 0x3B, 0);
        } else {
            func_001ACCC0(0, 0x3A, 0);
        }
        W->step++;
        W->cursor = 3;
        W->wait = 30;
        W->idle = 0;
        break;
    case 1:
        if (W->wait > 0) {
            W->wait--;
        }
        if (W->pressed != 0 || W->repeat != 0) {
            W->idle = 0;
            if (W->pressed == 0x20) {
                if (W->page != 0 || W->cursor == 3) {
                    if (W->wait <= 0) {
                        func_001B6EF0(3);
                        W->step = 3;
                        W->timer = 20;
                        func_001AD680(0, 0, 10);
                        for (i = 0; i < 3; i++) {
                            if (W->chosen & (1 << i)) {
                                func_00824490(D_00476DD0[W->who[i]].unkB98);
                            }
                        }
                    }
                } else if (W->chosen & (1 << W->cursor)) {
                    func_001B6EF0(6);
                    W->chosen &= (u8)~(1 << W->cursor);
                    func_005D2170();
                } else if (W->known[W->cursor] != 1 && W->room > 0 && W->nchosen < W->room) {
                    func_001B6EF0(3);
                    W->chosen |= (u8)(1 << W->cursor);
                    func_005D2170();
                }
            }
        } else if (++W->idle >= 18000) {        /* (ten minutes) */
            W->step = 3;
            W->timer = 20;
            func_001AD680(0, 0, 10);
        }
        switch (W->page) {
        case 0:
            if (W->pressed == 0x200) {
                W->page++;
                func_001B6EF0(4);
            }
            if (W->repeat & 2) {
                if (W->cursor == 3) {
                    if (W->others > 0) {
                        func_001B6EF0(2);
                        W->cursor = 0;
                    }
                } else {
                    func_001B6EF0(2);
                    W->cursor++;
                    if (W->cursor >= W->others) {
                        W->cursor = 3;
                    }
                }
            } else if (W->repeat & 1) {
                if (W->cursor == 3) {
                    if (W->others > 0) {
                        func_001B6EF0(2);
                        W->cursor = W->others - 1;
                    }
                } else {
                    func_001B6EF0(2);
                    W->cursor--;
                    if (W->cursor < 0) {
                        W->cursor = 3;
                    }
                }
            }
            if (D_008B90A3 == 0) {
                func_005D04B0();
            } else {
                func_005D0D10();
            }
            break;
        case 1:
            if (W->pressed == 0x200) {
                W->page++;
                func_001B6EF0(4);
            }
            func_005D15C0();
            break;
        case 2:
            if (W->pressed == 0x200) {
                W->page = 0;
                W->cursor = 3;
                func_001B6EF0(4);
            }
            if (W->repeat & 2) {
                if (W->top + 8 < W->nevents) {
                    W->top++;
                    func_001B6EF0(2);
                }
            } else if (W->repeat & 1) {
                if (W->top > 0) {
                    W->top--;
                    func_001B6EF0(2);
                }
            }
            func_005D1940();
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (--W->timer == 0) {
            W->timer = 10;
            W->step++;
            func_001AD470();
        }
        break;
    case 4:
        if (--W->timer == 0) {
            func_001D0300(0x2600, 5);
            W = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/* What all pages have: the background, the title, our names. */
void func_005D0370(void);
#ifdef NON_MATCHING   /* first draft */
void func_005D0370(void) {
    func_001AE9C0(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0x30000060, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_005D1B20(D_006D98A8, 1, 0, 0);
    SHOW(D_006D9580, 0x16);
    func_005D1B20(D_006D9688, 2, 0xFFB712FF, 0);
    SHOW(D_006D96A0, 10);
    func_005D1B20(&D_006D9540[W->scen], 1, 0xFFFFFFFF, 1);
    func_001B4340(-2);
    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(D_006D9524[0]);
    TEXT(D_0023AAA0[0], W->ourName)
    TEXT(D_0023AAA0[1], W->ourId)
}
#endif

/* The character's name: an extra one's or one of the eight's. */
#define NAME_OF(p, s, buf) \
    if ((p)->unkBB4 != 0) { \
        id = func_005D1FF0(((p)->unkBB4 & 0xFFFF) - 1); \
        if (id != 999) { \
            s = func_001C0180(id); \
        } else { \
            s = buf; \
            sprintf(s, D_0070AAC0); \
        } \
    } else { \
        s = func_001C01C0((p)->unkB98); \
    }

/* Page 0's lower half: the other players. */
#define OTHERS \
    func_001B4380(D_006D9520[0]); \
    func_001B4300(0x12); \
    x = D_0023AAB0[0].x; \
    y = D_0023AAB0[0].y; \
    s = buf; \
    if (W->room - W->nchosen > 0) { \
        sprintf(s, D_0070AB20, W->room - W->nchosen); \
    } else { \
        sprintf(s, D_0070AB00); \
    } \
    func_001B4320(x, y); \
    func_001B43C0(s); \
    func_001B4380(D_006D9520[0]); \
    at = D_006D9A90; \
    for (i = 0; i < 3; i++) { \
        func_001B4300(0x12); \
        if (i >= W->others) { \
            TEXT(at[0], D_0023AAAC) \
            at += 6; \
            continue; \
        } \
        p = &D_00476DD0[W->who[i]]; \
        x = at[0].x; \
        y = at[0].y; \
        NAME_OF(p, s, buf) \
        func_001B4320(x, y); \
        func_001B43C0(s); \
        TEXT(at[1], W->othersName[i]) \
        TEXT(at[2], W->othersId[i]) \
        if (func_0034D0C0(&D_00476DD0[W->who[i]]) != 0) { \
            sprintf(buf, D_0070AB38); \
        } else { \
            sprintf(buf, D_0070AB40); \
        } \
        TEXT(at[3], buf) \
        if (W->chosen & (1 << i)) { \
            sprintf(buf, D_0070AB48); \
            TEXT(at[4], buf) \
        } \
        func_001B4300(0x10); \
        switch (W->known[i]) { \
        case 0: \
            sprintf(buf, D_0070AB50); \
            break; \
        case 1: \
            sprintf(buf, D_0070AB58); \
            break; \
        case 2: \
            sprintf(buf, D_0070AB60); \
            break; \
        default: \
            sprintf(buf, D_0070AAC0); \
            break; \
        } \
        TEXT(at[5], buf) \
        at += 6; \
    } \
    func_001AE9C0(0x6C, 1);

#define CURSOR \
    for (i = 0; i < 3; i++) { \
        if (W->cursor == i) { \
            func_005D20E0(i); \
        } else { \
            func_005D1B20(&D_006D98F0[i + 2], 1, 0xFF2006C0, 0); \
        } \
    } \
    SHOW(D_006D9950, 0x13); \
    if (W->cursor == 3) { \
        func_005D2050(); \
    } else { \
        SHOW(D_006D9A40, 2); \
    }

/* Page 0: our result and the other players. */
#ifdef NON_MATCHING   /* first draft */
void func_005D04B0(void) {
    Ranks ranks = D_0023AAB8;
    char buf[0x40];
    char **label;
    char *s;
    DrawObjFull *p;
    Pos2 *at;
    s32 i;
    s32 x;
    s32 y;
    u16 id;

    func_005D0370();
    func_005D1B20(D_006D9720, 5, 0xFF2006C0, 0);
    SHOW(D_006D975C, 0x11);
    if (D_0048BF60.unkA7 != 0) {
        SHOW(D_006D9830, 1);
    } else {
        SHOW(D_006D983C, 1);
    }
    SHOW(D_006D9848, 2);
    func_005D1B20(D_006D98F0, 1, 0xFFB712FF, 0);
    func_005D1B20(D_006D98FC, 1, 0xFF2006C0, 0);
    CURSOR
    if (D_003896A6[0] != 0) {
        SHOW(D_006D986C, 1);
    }
    if (D_003896A5[0] != 0) {
        SHOW(D_006D9878, 1);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(D_006D9524[0]);
    label = (char **)func_001C0280(0);
    at = D_006D98C0;
    TEXT(at[0], label[0])
    TEXT(at[1], label[2])
    TEXT(at[2], label[3])
    TEXT(at[3], label[5])
    x = at[4].x;
    y = at[4].y;
    sprintf(buf, D_0070AAB8, D_0023AAA8);
    func_001B4300(0x18);
    func_001B4320(x, y);
    func_001B43C0(buf);
    at += 5;
    for (i = 0; i < 5; i++) {
        x = at->x;
        y = at->y;
        at++;
        func_001B4300(0x14);
        func_001B4380(D_006D9520[0]);
        s = buf;
        switch (i) {
        case 0:
            p = &D_00476DD0[D_0048BF60.unk1D];
            NAME_OF(p, s, buf)
            break;
        case 1:
            sprintf(s, D_0070AAC8, func_0034D570());
            break;
        case 2:
            sprintf(s, D_0070AAD0, ranks.c[D_003896A7[0]], W->hours, W->minutes, W->seconds);
            if (D_003896A6[0] != 0) {
                func_001B4380(D_006D9528[0]);
            }
            break;
        case 3:
            sprintf(s, D_0070AAE8, D_0048AEA9[0]);
            break;
        case 4:
            func_001B4300(0x18);
            sprintf(s, D_0070AAF0, D_00389654[0]);
            if (D_003896A5[0] != 0) {
                func_001B4380(D_006D9528[0]);
            }
            break;
        }
        if (i != 6) {
            x -= strlen(s) * 10;
        }
        func_001B4320(x, y);
        func_001B43C0(s);
    }
    OTHERS
}
#endif

/* The same with the difficulty (free play). */
#ifdef NON_MATCHING   /* first draft */
void func_005D0D10(void) {
    Ranks ranks = D_0023AAC0;
    char buf[0x40];
    char **label;
    char *s;
    DrawObjFull *p;
    Pos2 *at;
    s32 i;
    s32 x;
    s32 y;
    u16 id;

    func_005D0370();
    func_005D1B20(D_006D9AE0, 6, 0xFF2006C0, 0);
    SHOW(D_006D9B28, 0x14);
    if (D_0048BF60.unkA7 != 0) {
        SHOW(D_006D9830, 1);
    } else {
        SHOW(D_006D983C, 1);
    }
    SHOW(D_006D9848, 2);
    func_005D1B20(D_006D98F0, 1, 0xFFB712FF, 0);
    func_005D1B20(D_006D98FC, 1, 0xFF2006C0, 0);
    func_005D1B20(D_006D9950, 1, 0xFF2006C0, 0);
    CURSOR
    if (D_003896A6[0] != 0) {
        SHOW(D_006D9890, 1);
    }
    if (D_003896A5[0] != 0) {
        SHOW(D_006D989C, 1);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(D_006D9524[0]);
    label = (char **)func_001C0280(0);
    at = D_006D9C20;
    TEXT(at[0], label[0])
    TEXT(at[1], label[1])
    TEXT(at[2], label[2])
    TEXT(at[3], label[3])
    TEXT(at[4], label[5])
    x = at[5].x;
    y = at[5].y;
    sprintf(buf, D_0070AAB8, D_0023AAA8);
    func_001B4300(0x18);
    func_001B4320(x, y);
    func_001B43C0(buf);
    at += 6;
    for (i = 0; i < 6; i++) {
        x = at->x;
        y = at->y;
        at++;
        func_001B4300(0x14);
        func_001B4380(D_006D9520[0]);
        s = buf;
        switch (i) {
        case 0:
            p = &D_00476DD0[D_0048BF60.unk1D];
            NAME_OF(p, s, buf)
            break;
        case 1:
            s = func_001C0240(D_0048BF60.unkBA + 10);
            break;
        case 2:
            sprintf(s, D_0070AAC8, func_0034D570());
            break;
        case 3:
            sprintf(s, D_0070AAD0, ranks.c[D_003896A7[0]], W->hours, W->minutes, W->seconds);
            if (D_003896A6[0] != 0) {
                func_001B4380(D_006D9528[0]);
            }
            break;
        case 4:
            sprintf(s, D_0070AAE8, D_0048AEA9[0]);
            break;
        case 5:
            func_001B4300(0x18);
            sprintf(s, D_0070AB68, D_00389654[0]);
            if (D_003896A5[0] != 0) {
                func_001B4380(D_006D9528[0]);
            }
            break;
        }
        if (i != 6) {
            x -= strlen(s) * 10;
        }
        func_001B4320(x, y);
        func_001B43C0(s);
    }
    OTHERS
}
#endif

/* Page 1: what we have done, in numbers, and the files found. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005D15C0(void) {
    char buf[0x40];
    char **text;
    Pos2 *at;
    s32 i;
    s32 x;
    s32 y;
    s32 v;

    func_005D0370();
    func_005D1B20(D_006D9C50, 4, 0xFFB712FF, 0);
    SHOW(D_006D9C80, 8);
    func_005D1B20(D_006D9CE0, 10, 0xFF2006C0, 0);
    SHOW(D_006D9D58, 0x35);
    func_005D2050();
    func_001B4340(-2);
    func_001B4370(0);
    at = D_006D9FE0;
    text = D_006DA020;
    for (i = 0; i < 14; i++, text++) {
        func_001B4380(D_006D9530[0]);
        x = at->x;
        y = at->y;
        at++;
        if (i == 5) {
            func_001B4380(D_006D9520[0]);
            if (D_00389695[0] == 0) {
                func_001B4300(0x12);
                func_001B4320(x, y);
                func_001B43C0(*text);
            }
        } else if (i == 6) {
            func_001B4380(D_006D9520[0]);
            if (D_00389694[0] == 0) {
                func_001B4300(0x12);
                func_001B4320(x, y);
                func_001B43C0(*text);
            }
        } else {
            if (i < 7) {
                func_001B4300(0x12);
            } else {
                func_001B4300(0x10);
            }
            func_001B4320(x, y);
            func_001B43C0(*text);
        }
    }
    func_001B4380(D_006D9520[0]);
    at = D_006DA060;
    func_0034CE90(D_0023BEA8);
    v = 0;
    for (i = 0; i < 12; i++) {
        switch (i) {
        case 0:
            v = D_0023BEA8[0];
            break;
        case 1:
            v = D_0023BEA8[1];
            break;
        case 2:
            v = D_0023BEA8[2];
            break;
        case 3:
            v = D_0023BEA8[3];
            break;
        case 4:
            v = D_0023BEA8[4];
            break;
        case 5:
            v = func_00636540((DrawObjFull *)buf);     /* (it takes our player, whatever it is given) */
            break;
        case 6:
            v = D_00389688[0];
            break;
        case 7:
            v = D_00389688[1];
            break;
        case 8:
            v = D_00389688[2];
            break;
        case 9:
            v = D_00389688[3];
            break;
        case 10:
            v = D_00389688[4];
            break;
        case 11:
            v = D_00389688[5];
            break;
        }
        sprintf(buf, D_0070AB88, v);
        if (i < 6) {
            strcat(buf, D_0070AB98);
        } else {
            strcat(buf, D_0070AB90);
        }
        func_001B4300(0x10);
        TEXT(at[0], buf)
        at++;
    }
    func_001B4300(0x10);
    at = D_006DA090;
    for (i = 0; i < D_0048AEA9[0]; i++) {
        func_001B4320(at->x, at->y);
        at++;
        func_001B43C0(func_006AB9D0(D_0048BE02[i]));
    }
    func_001AE9C0(0x6C, 1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_0038968A[];
extern u16 D_0038968C[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_00389692;
extern u8 F2_D_0024B0F8[];
extern u8 F2_D_0024B0F9;
extern u8 F2_D_0024B0FA;
extern u8 F2_D_0024B0FB;
extern u8 F2_D_0024B0FC[8];
extern u8 F2_D_0071BFB0[];
extern u8 F2_D_0071BFF0[];
extern u8 F2_D_0071C020[];
s32 func_00193920(void *l);
s8 *func_001C02F0(s32 arg0);

void func_005D15C0(void) {
    u8 frame[0xC0];
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_s0;
    s16 temp_s0_2;
    s16 temp_s1;
    s16 temp_s5;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 var_a0;
    s32 temp_v1;
    s32 var_at;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    s8 *temp_s2;
    s8 *var_s4;
    u8 *var_s0;
    u8 *var_s3;
    u8 *var_s4_2;

    u8 var_s3_2;

    func_005D0370();
    func_005D1B20(D_006D9C50, 4, 0xFFB712FF, 0);
    func_005D1B20(D_006D9C80, 8, -1, 0);
    func_005D1B20(D_006D9CE0, 0xA, 0xFF2006C0, 0);
    func_005D1B20(D_006D9D58, 0x35, -1, 0);
    func_005D2050();
    func_001B4340(-2);
    func_001B4370(0);
    var_s4 = (s8 *)F2_func_001C1AA0(0);
    var_s3 = F2_D_0071BFB0;
    var_s2 = 0;
    do {
        func_001B4380(*D_006D9530);
        temp_s1 = FIELD(var_s3, s16, 0);
        temp_s0 = FIELD(var_s3, s16, 2);
        var_s3 += 4;
        if (var_s2 == 5) {
            func_001B4380(*D_006D9520);
            if (*D_00389695 == 0) {
                func_001B4300(0x12);
                func_001B4320((s32)temp_s1, (s32)temp_s0);
                func_001B43C0((char *)FIELD(var_s4, u8 *, 0));
            }
        } else if (var_s2 == 6) {
            func_001B4380(*D_006D9520);
            if (*D_00389694 == 0) {
                func_001B4300(0x12);
                func_001B4320((s32)temp_s1, (s32)temp_s0);
                func_001B43C0((char *)FIELD(var_s4, u8 *, 0));
            }
        } else {
            if (var_s2 < 7) {
                func_001B4300(0x12);
            } else {
                func_001B4300(0x10);
            }
            func_001B4320((s32)temp_s1, (s32)temp_s0);
            func_001B43C0((char *)FIELD(var_s4, u8 *, 0));
        }
        var_s2 += 1;
        var_s4 += 4;
    } while (var_s2 < 0xE);
    temp_s2 = (s8 *)F2_func_001C1AA0(0);
    func_001B4380(*D_006D9520);
    var_s4_2 = F2_D_0071BFF0;
    var_s3_2 = 0;
    func_0034CE90(F2_D_0024B0F8);
    var_s1 = 0;
    var_at = 0 < 0xC;
    do {
        if (var_at != 0) {
            switch (var_s1) {
            case 0:
                var_s3_2 = *F2_D_0024B0F8;
                break;
            case 1:
                var_s3_2 = F2_D_0024B0F9;
                break;
            case 2:
                var_s3_2 = F2_D_0024B0FA;
                break;
            case 3:
                var_s3_2 = F2_D_0024B0FB;
                break;
            case 4:
                var_s3_2 = *F2_D_0024B0FC;
                break;
            case 5:
                var_s3_2 = (u8)(s32)func_00636540(0);
                break;
            case 6:
                var_s3_2 = (u8) *D_00389688;
                break;
            case 7:
                var_s3_2 = (u8) *D_0038968A;
                break;
            case 8:
                var_s3_2 = (u8) *D_0038968C;
                break;
            case 9:
                var_s3_2 = (u8) *D_0038968E;
                break;
            case 0xA:
                var_s3_2 = (u8) *D_00389690;
                break;
            case 0xB:
                var_s3_2 = (u8)D_00389692;
                break;
            }
        }
        sprintf((char *)(frame + 0x70), (const char *)D_0070AB88, var_s3_2);
        if (D_00306590.unk3D == 0) {
            if (var_s1 >= 6) {
                strcat((char *)(frame + 0x70), (const char *)FIELD(temp_s2, s8 *, 0x64));
            } else {
                strcat((char *)(frame + 0x70), (const char *)FIELD(temp_s2, s8 *, 0x68));
            }
        } else if (var_s1 < 6) {
            strcat((char *)(frame + 0x70), (const char *)FIELD(temp_s2, s8 *, 0x68));
        }
        temp_s0_2 = FIELD(var_s4_2, s16, 0);
        temp_s5 = FIELD(var_s4_2, s16, 2);
        var_s4_2 += 4;
        func_001B4300(0x10);
        func_001B4320((s32)temp_s0_2, (s32)temp_s5);
        func_001B43C0((char *)((u8 *) (frame + 0x70)));
        var_s1 += 1;
        var_at = (u32)var_s1 < 0xC;
    } while (var_s1 < 0xC);
    func_001B4300(0x10);
    temp_v1 = FIELD(D_0023BEA4, s32, 0x1CC);
    var_s0 = F2_D_0071C020;
    if (temp_v1 >= 6) {
        var_s1_2 = 0;
        if (temp_v1 < 0xC) {
            var_s1_3 = 0;
            do {
                var_a0 = FIELD(var_s0, s16, 0);
                temp_v1_2 = FIELD(var_s0, s16, 2);
                var_s0 += 4;
                if (var_a0 == 0x140) {
                    var_a0 = 0x113;
                }
                temp_v1_3 = temp_v1_2 + 8;
                FIELD(frame, s16, 0xB0) = var_a0;
                FIELD(frame, s16, 0xB2) = temp_v1_3;
                FIELD(frame, s16, 0xB4) = var_a0 + 0xA0;
                FIELD(frame, s16, 0xB6) = temp_v1_3;
                FIELD(frame, s32, 0xB8) = -1;
                func_00193920((frame + 0xB0));
                var_s1_3 += 1;
            } while (var_s1_3 < 8);
        } else {
            goto block_42;
        }
    } else {
        var_s1_2 = 0;
block_42:
        while (var_s1_2 < (s32) *D_0048AEA9) {
            temp_a0 = FIELD(var_s0, s16, 0);
            temp_a1 = FIELD(var_s0, s16, 2);
            var_s0 += 4;
            func_001B4320((s32)temp_a0, (s32)temp_a1);
            func_001B43C0((char *)((u8 *)(func_001C02F0((s32)FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s1_2 * 2)), u16, 0x12F6)))));
            var_s1_2 += 1;
        }
    }
    func_001AE9C0(0x6C, 1);
}
#endif
#endif

/* Page 2: the events seen, eight at a time. */
#ifdef NON_MATCHING   /* first draft */
void func_005D1940(void) {
    char buf[0x40];
    char *s;
    Pos2 *at;
    s32 scen;
    s32 end;
    s32 i;
    s32 x;
    s32 y;

    func_005D0370();
    func_005D1B20(D_006DA0B0, 1, 0xFFB712FF, 0);
    func_005D1B20(D_006DA0BC, 8, 0xFF2006C0, 0);
    SHOW(D_006DA11C, 0x20);
    if (W->top > 0) {
        SHOW(D_006DA29C, 1);
    }
    if (W->top + 8 < W->nevents) {
        SHOW(D_006DA2A8, 1);
    }
    func_005D2050();
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4300(0x14);
    func_001B4380(D_006D9520[0]);
    at = D_006DA2C0;
    sprintf(buf, D_0070ABD0, func_0034D570());
    TEXT(at[0], buf)
    at++;
    func_001B4300(0x12);
    i = W->top;
    scen = W->scen;
    end = i + 8;
    for (; i < end; i++) {
        if (W->events[i] == -1) {
            break;
        }
        x = at->x;
        y = at->y;
        at++;
        s = func_005D1F70(scen, W->events[i]);
        func_001B4320(x, y);
        func_001B43C0(s);
    }
    func_001AE9C0(0x6C, 1);
}
#endif

/* Draws one piece with texture part t. */
static inline void piece(Piece *p, TexPart *t, u32 color, s32 add) {
    Sprite2D s;
    Rect2D r;
    s32 h;

    if (p->kind == 0) {
        h = W->tex[t->tex];
        if (h != 0) {
            if (add == 0) {
                func_001AE430(4, 5);
            } else {
                func_001AE430(4, 1);
            }
            func_001AE9C0(0x63, 0x10000);
            func_001AE9C0(0x6C, 0);
            func_0019CD60(1, &h);
            func_001AE9C0(4, h);
            s.x = p->x;
            s.y = p->y;
            s.w = p->w;
            s.h = p->h;
            s.color = color;
            if (p->flip != 0) {
                s.u0 = t->x + t->w - 1;
                s.u1 = t->x;
                s.v0 = t->y;
                s.v1 = t->y + t->h - 1;
            } else {
                s.u0 = t->x;
                s.u1 = t->x + t->w - 1;
                s.v0 = t->y;
                s.v1 = t->y + t->h - 1;
            }
            func_001AAB10(&s);
        }
    } else {
        func_001AE430(4, 5);
        r.x0 = p->x;
        r.y0 = p->y;
        r.x1 = r.x0 + p->w;
        r.y1 = r.y0 + p->h;
        r.color = color;
        func_001AAE10(&r);
    }
}

/* Draws n pieces. */
#ifdef NON_MATCHING   /* first draft */
void func_005D1B20(Piece *p, s32 n, u32 color, s32 add) {
    s32 i;

    for (i = 0; i < n; i++, p++) {
        piece(p, &D_006D8F80[p->what], color, add);
    }
}
#endif

/* And with one part for all. */
#ifdef NON_MATCHING   /* first draft */
void func_005D1D50(Piece *p, TexPart *t, s32 n, u32 color, s32 add) {
    s32 i;

    for (i = 0; i < n; i++, p++) {
        piece(p, t, color, add);
    }
}
#endif

/* Event n's name of the scenario (they are kept inverted). */
char *func_005D1F70(s32 scen, s32 n) {
    s8 *s = (s8 *)W->names;
    s8 *d = (s8 *)W->name;
    s32 len;
    s32 i;

    s += scen << 12;
    s += n << 6;
    len = strlen((char *)s);
    for (i = 0; i < len; i++) {
        *d++ = *s++ ^ 0xFF;
    }
    *d = 0;
    return (char *)W->name;
}

/* Which of the extra characters id is, 999 when none. */
#ifdef NON_MATCHING   /* registers */
u16 func_005D1FF0(u16 id) {
    u16 (*t)[6] = D_00358F00;
    u16 r = 999;
    u16 i;

    for (i = 0; t[i][0] != 999; i++) {
        if (id == t[i][0]) {
            r = i;
            break;
        }
    }
    return r;
}
#endif

/* The moving line behind the way out, */
void func_005D2050(void) {
    TexPart t;

    t.tex = 5;
    t.x = W->spin;
    t.w = 0x20;
    t.h = 0x19;
    t.y = 0;
    func_005D1D50(D_006D9A78, &t, 1, 0xFF804000, 0);
    func_005D1B20(D_006D9A60, 2, 0xFFFFFFFF, 0);
    W->spin = (W->spin + 1) & 0x1F;
}

/* and behind player n. */
void func_005D20E0(u16 n) {
    TexPart t;

    t.tex = 5;
    t.x = W->spin;
    t.w = 0x20;
    t.h = 0x20;
    t.y = 0;
    func_005D1D50(&D_006D98F0[n + 5], &t, 1, 0xFF804000, 0);
    W->spin = (W->spin + 1) & 0x1F;
}

/* Counts those chosen who aren't on the list yet. */
#ifdef NON_MATCHING   /* first draft */
void func_005D2170(void) {
    u16 i;

    W->nchosen = 0;
    for (i = 0; i < 3; i++) {
        if ((W->chosen & (1 << i)) && W->known[i] != 2) {
            W->nchosen++;
        }
    }
}
#endif

/* State 13, online: the results, then the system save is written. */
#ifndef VERSION_F2
void func_005D2390(void) {
    switch (D_0023AAD0->step) {
    case 0:
        func_001B9E90();
        func_001BA870();
        func_001BA0F0(0);
        func_001BA0B0(1, 1);
        func_001CFC50();
        D_0023AAD0->step++;
        break;
    case 1:
        func_005CFA30();
        D_0023AAD0->step++;
        /* fallthrough */
    case 2:
        if (func_005CFB00() != 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 3:
        if (--D_0023AAD0->step2 == 0) {
            D_0023AAD0->step++;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 4:
        if (--D_0023AAD0->step2 == 0) {
            func_005D21E0();
            func_001BA7A0(10);
            D_0023AAD0->step2 = 10;
            D_0023AAD0->step++;
        }
        break;
    case 5:
        if (--D_0023AAD0->step2 == 0) {
            func_001C0940(2, 1);
            D_0023AAD0->step++;
        }
        func_005D2270();
        break;
    case 6:
        if (func_001C0C20() == 0) {
            D_0023AAD0->step++;
            func_001BA7A0(9);
            D_0023AAD0->step2 = 10;
        }
        func_005D2270();
        break;
    case 7:
        if (--D_0023AAD0->step2 == 0) {
            func_001BA870();
            func_005D2240();
            D_0023AAD0->step2 = 10;
            D_0023AAD0->step++;
        } else {
            func_005D2270();
        }
        break;
    case 8:
        func_005CE710(15);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_001C2E20(void);
void func_0034B7D0(s32 a, s32 b, s32 c);

void func_005D2390(void) {
    switch (D_0023AAD0->step) {
    case 0:
        func_001B9E90();
        func_001BA870();
        func_001BA0F0(0);
        func_001BA0B0(1, 1);
        func_001CFC50();
        if (D_0023AAD0->unk2A != 0) {
            func_0034B7D0(0xD, 0, 0);
        }
        D_0023AAD0->step += 1;
        break;
    case 1:
        func_005CFA30();
        D_0023AAD0->step += 1;
    case 2:
        if (func_005CFB00() != 0) {
            D_0023AAD0->step += 1;
            D_0023AAD0->step2 = 1;
            return;
        }
        break;
    case 3:
        D_0023AAD0->step2--;
        if ((s8)(s64)D_0023AAD0->step2 == 0) {
            D_0023AAD0->step += 1;
            D_0023AAD0->step2 = 1;
        }
        break;
    case 4:
        D_0023AAD0->step2--;
        if ((s8)(s64)D_0023AAD0->step2 == 0) {
            func_005D21E0();
            func_001BA7A0(0xA);
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step += 1;
        }
        break;
    case 5:
        D_0023AAD0->step2--;
        if ((s8)(s64)D_0023AAD0->step2 == 0) {
            func_001C0940(2, 5);
            D_0023AAD0->step += 1;
        }
        func_005D2270();
        break;
    case 6:
        if (F2_func_001C2E20() == 0) {
            D_0023AAD0->step += 1;
            func_001BA7A0(9);
            D_0023AAD0->step2 = 0xA;
        }
        func_005D2270();
        break;
    case 7:
        D_0023AAD0->step2--;
        if ((s8)(s64)D_0023AAD0->step2 == 0) {
            func_001BA870();
            func_005D2240();
            D_0023AAD0->step2 = 0xA;
            D_0023AAD0->step += 1;
            return;
        }
        func_005D2270();
        break;
    case 8:
        func_005CE710(0xF);
        break;
    }
}
#endif

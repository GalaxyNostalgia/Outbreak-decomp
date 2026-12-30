#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* SINGLE.BIN: the results screen after a scenario played offline: the time, the rank and the points; with
   triangle the events seen and the files found; then what was unlocked, one line after another. */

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

/* The screen's work (0x320 bytes, in the script's buffer). */
typedef struct {
    u8 step;            /* 0x000: 0 starts, 1 the results, 2 what was unlocked, 3 ends */
    u8 page;            /* 0x001: 1 the events and files */
    u8 leaving;         /* 0x002 */
    u8 unk3;
    u8 unk4;
    u8 unk5[3];
    u16 pressed;        /* 0x008 */
    u16 repeat;         /* 0x00A */
    s32 tex[6];         /* 0x00C */
    u8 unk24[0x4C - 0x24];
    u8 *names;          /* 0x04C: the events' names: 64 of 0x40 bytes per scenario, inverted */
    u8 name[0x40];      /* 0x050: one of them, readable */
    u8 *unk90;          /* 0x090 */
    u8 unk94[0xB4 - 0x94];
    u8 *lines;          /* 0x0B4: what was unlocked: 15 of 0x100 bytes, inverted */
    s32 nevents;        /* 0x0B8 */
    s32 top;            /* 0x0BC: the first one shown */
    s32 events[0x40];   /* 0x0C0: the events seen, -1 ended */
    s32 hours;          /* 0x1C0 */
    s32 minutes;        /* 0x1C4 */
    s32 seconds;        /* 0x1C8 */
    s32 scen;           /* 0x1CC: its place in D_0083B030 */
    s32 unlocked[0x10]; /* 0x1D0: 1, or -1 */
    s32 nunlocked;      /* 0x210 */
    s32 line;           /* 0x214: the one shown */
    u8 text[0x100];     /* 0x218: readable */
    s32 timer;          /* 0x318 */
    u16 spin;           /* 0x31C */
    s16 wait;           /* 0x31E */
} Results;

typedef struct {
    s16 x, y;
} Pos2;

typedef struct {
    char c[7];
} Ranks;

extern Results *D_0023C268;
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;          /* players */
extern u32 D_003063E0[];        /* the buttons pressed, */
extern u32 D_003063F8[];        /* with repeat */
extern u32 D_00306500[];
extern u8 D_0048AEA9[];         /* files found */
extern u16 D_0048BE02[];        /* and which */
extern u32 D_00389654[];        /* the points */
extern u8 D_00389694[];         /* 0: a bonus */
extern u8 D_00389695[];         /* 0: a bonus */
extern struct {
    u8 unk0[0x48];
    u32 events[2];
    u8 unk50[8];
    u16 unlocked;
} D_00389650;                   /* what was played: a bit per event seen, and per line unlocked */
extern u8 D_003896A5[];         /* a new best score */
extern u8 D_003896A6[];         /* a new best time */
extern u8 D_003896A7[];         /* the rank */
extern u16 D_00358F00[][6];     /* the extra characters, 999 ended */
extern s32 D_0083B030[5];       /* the scenarios' numbers */
extern s32 D_0083B010[6];       /* where each texture is in result.tex */
extern TexPart D_0083A2A0[];
extern u32 D_0083A830[];        /* colours: white, a bonus got, a new best, no bonus */
extern u32 D_0083A834[];
extern u32 D_0083A838[];
extern u32 D_0083A83C[];
extern Piece D_0083A840[];      /* the title, by the scenario */
extern Piece D_0083A880[];
extern Piece D_0083A898[];
extern Piece D_0083A8B0[];
extern Piece D_0083A9C0[];
extern Piece D_0083AA20[];
extern Piece D_0083AB40[];
extern Piece D_0083AB4C[];
extern Piece D_0083AB58[];
extern Piece D_0083AB9C[];
extern Piece D_0083ABA8[];
extern Piece D_0083ABB8[];
extern Pos2 D_0083ABD0[];       /* the labels' places */
extern Pos2 D_0083AC00[];       /* the values' */
extern Piece D_0083AC30[];
extern Piece D_0083AC48[];
extern Piece D_0083AC90[];
extern Piece D_0083AEA0[];
extern Piece D_0083AEAC[];
extern Pos2 D_0083AEC0[];       /* page 1's texts' */
extern Piece D_0083AF00[];
extern Piece D_0083AF0C[];
extern char D_0083B600[], D_0083B630[], D_0083B660[], D_0083B690[];     /* the files read */
extern char D_0083B6B8[], D_0083B6C0[], D_0083B6D0[], D_0083B6E8[], D_0083B6F8[];
extern char D_0083B700[], D_0083B710[], D_0083B718[], D_0083B760[];     /* formats */
extern char *D_0023B998;
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern Ranks D_0023B9A8;        /* the ranks' letters */

void *memset(void *p, s32 c, u32 n);
u32 strlen(const char *s);
s32 sprintf(char *s, const char *f, ...);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(Sprite2D *s);
s32 func_001AAE10(Rect2D *r);
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid);
void func_001AD470(void);
void func_001AE430(s32 a, s32 b);
void func_001AE810(void *src, void *dst);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
void func_001B6EF0(s32 se);
char *func_001C0180(s32 n);
char *func_001C01C0(s32 n);
char *func_001C0240(s32 n);
char *func_001C0280(s32 n);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
void *func_001CFE20(s32 id, u32 addr);
void func_001D0300(s32 id, s32 n);
void func_001D0440(s32 id);
s32 func_001D04D0(s32 id);
void func_001D6CF0(void);
void func_0034BBC0(u8 offline);
s8 func_0034CF90(void);
u8 func_0034D570(void);
void func_006AB4E0(s32 which);
char *func_006AB9D0(s32 id);
void func_006B9420(void);

void func_00836E80(void);
void func_008377A0(void);
void func_00837D00(void);
char *func_00837FF0(s32 scen, s32 n);
void func_00838070(void);
char *func_008381D0(s32 n);
void func_00838260(Piece *p, s32 n, u32 color, s32 add);
void func_00838490(Piece *p, TexPart *t, s32 n, u32 color, s32 add);
u16 func_008386B0(u16 id);
void func_00838710(void);

#define SHOW(pieces, n) func_00838260(pieces, n, 0xFFFFFFFF, 0)

/* Reads the screen's textures. */
void func_00836E80(void) {
    u8 *buf;
    u8 *tex;
    s32 *h;
    s32 i;

    func_001D0440(0x2600);
    buf = (u8 *)D_00306590.unk4C;
    tex = (u8 *)((u32)buf + 0x100000);
    if (func_001CFBB0(D_0083B600, buf, 1, 0) != 0) {
        func_001AE810(buf, tex);
        h = D_0023C268->tex;
        for (i = 0; i < 6; i++, h++) {
            func_001CFE20(i + 0x2600, (u32)(tex + D_0083B010[i]));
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
void func_00836F70(void) {
    s32 n;

    D_0023C268 = (Results *)D_00306590.script;
    memset(D_0023C268, 0, sizeof(Results));
    func_00836E80();
    D_0023C268->names = D_00306590.unk6C;
    n = func_001CFBB0(D_0083B630, D_0023C268->names, 1, 0);
    D_0023C268->unk90 = D_0023C268->names + n;
    n = func_001CFBB0(D_0083B660, D_0023C268->unk90, 1, 0);
    D_0023C268->lines = D_0023C268->unk90 + n;
    func_001CFBB0(D_0083B690, D_0023C268->lines, 1, 0);
    func_001D6CF0();
    func_0034BBC0(1);
}

/* The next line of what was unlocked. */
#define NEXT_LINE() \
    for (i = 0; i < 0x10; i++) { \
        if (D_0023C268->unlocked[i] != -1) { \
            D_0023C268->line = i; \
            break; \
        } \
    }

/* The screen, a frame: 1 once it is over. */
s32 func_00837040(void);
#ifdef NON_MATCHING   /* registers */
s32 func_00837040(void) {
    s32 n;
    s32 i;
    s32 t;

    D_0023C268->pressed = D_003063E0[0];
    D_0023C268->repeat = D_003063F8[0];
    if (D_00306500[0] & 0x100) {        /* (a test: everything) */
        for (i = 0; i < 0x1B; i++) {
            D_0023C268->events[i] = i;
        }
        D_0023C268->nevents = 0x1B;
        D_0023C268->top = 0;
        D_0023C268->nunlocked = 0xF;
        D_0023C268->line = 0;
        for (i = 0; i < 0xF; i++) {
            D_0023C268->unlocked[i] = 1;
        }
        D_0048AEA9[0] = 8;
        for (i = 7; i >= 0; i--) {
            D_0048BE02[i] = i;
        }
    }
    switch (D_0023C268->step) {
    case 0:
        for (i = 0; i < 5; i++) {
            if (D_00306590.unk1A == D_0083B030[i]) {
                break;
            }
        }
        D_0023C268->scen = i;
        n = 0;
        for (i = 0; i < 0x40; i++) {
            D_0023C268->events[i] = -1;
        }
        for (i = 0; i < 0x40; i++) {
            if (D_00389650.events[i >> 5] & (1 << (i & 0x1F))) {
                D_0023C268->events[n++] = i;
            }
        }
        D_0023C268->nevents = n;
        D_0023C268->top = 0;
        t = D_0048BF60.unk18;
        D_0023C268->hours = t / 108000;
        if (D_0023C268->hours > 999) {
            D_0023C268->hours = 999;
            D_0023C268->minutes = 59;
            D_0023C268->seconds = 59;
        } else {
            t -= D_0023C268->hours * 108000;
            D_0023C268->minutes = t / 1800;
            t -= D_0023C268->minutes * 1800;
            D_0023C268->seconds = t / 30;
        }
        D_0023C268->nunlocked = 0;
        D_0023C268->line = 0;
        for (i = 0; i < 0x10; i++) {
            D_0023C268->unlocked[i] = -1;
        }
        for (i = 0; i < 0xF; i++) {
            if (D_00389650.unlocked & (1 << i)) {
                D_0023C268->unlocked[i] = 1;
                D_0023C268->nunlocked++;
            }
        }
        if (D_00306590.unk1A == 0x29) {
            func_001ACCC0(0, 0x3B, 0);
        } else {
            func_001ACCC0(0, 0x3A, 0);
        }
        D_0023C268->step++;
        D_0023C268->page = 0;
        D_0023C268->leaving = 0;
        D_0023C268->wait = 30;
        break;
    case 1:
        if (D_0023C268->wait > 0) {
            D_0023C268->wait--;
        }
        switch (D_0023C268->leaving) {
        case 0:
            if (D_0023C268->wait <= 0 && D_0023C268->pressed == 0x20) {
                func_001B6EF0(3);
                if (D_0023C268->nunlocked == 0) {
                    D_0023C268->step = 3;
                    D_0023C268->timer = 10;
                    func_001AD470();
                } else {
                    NEXT_LINE();
                    D_0023C268->leaving++;
                    D_0023C268->timer = 10;
                }
            }
            switch (D_0023C268->page) {
            case 0:
                if (D_0023C268->pressed == 0x200) {
                    D_0023C268->page++;
                    D_0023C268->unk4 = 0;
                    func_001B6EF0(4);
                }
                func_008377A0();
                break;
            case 1:
                if (D_0023C268->pressed == 0x200) {
                    D_0023C268->page--;
                    func_001B6EF0(4);
                }
                if (D_0023C268->top + 5 < D_0023C268->nevents && (D_0023C268->repeat & 2)) {
                    D_0023C268->top++;
                    func_001B6EF0(2);
                } else if (D_0023C268->top != 0 && (D_0023C268->repeat & 1)) {
                    D_0023C268->top--;
                    func_001B6EF0(2);
                }
                func_00837D00();
                break;
            }
            break;
        case 1:
            switch (D_0023C268->page) {
            case 0:
                func_008377A0();
                break;
            case 1:
                func_00837D00();
                break;
            }
            if (--D_0023C268->timer <= 0) {
                D_0023C268->step++;
                D_0023C268->page = 0;
            }
            break;
        }
        break;
    case 2:
        switch (D_0023C268->page) {
        case 0:
            if (--D_0023C268->timer <= 0) {
                D_0023C268->page++;
                if (D_0023C268->nunlocked > 1) {
                    func_001B6EF0(1);
                } else {
                    func_001B6EF0(0);
                }
            }
            break;
        case 1:
            if (D_0023C268->pressed == 0x20) {
                D_0023C268->page++;
                D_0023C268->timer = 10;
                func_001B6EF0(3);
            }
            break;
        case 2:
            if (--D_0023C268->timer <= 0) {
                D_0023C268->unlocked[D_0023C268->line] = -1;
                NEXT_LINE();
                D_0023C268->nunlocked--;
                if (D_0023C268->nunlocked == 0) {
                    D_0023C268->step = 3;
                    D_0023C268->timer = 10;
                    func_001AD470();
                } else {
                    D_0023C268->page = 0;
                    D_0023C268->timer = 0;
                }
            }
            break;
        }
        func_00838070();
        break;
    case 3:
        if (--D_0023C268->timer == 0) {
            func_001D0300(0x2600, 5);
            D_0023C268 = NULL;
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/* The results: a label and its value each. */
void func_008377A0(void);
#ifdef NON_MATCHING   /* registers */
void func_008377A0(void) {
    Ranks ranks = D_0023B9A8;
    char buf[0x40];
    char *s;
    Pos2 *val;
    s32 i;
    char **label;
    s32 x;
    Pos2 *at;
    s32 y;
    u16 id;

    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    SHOW(D_0083A8B0, 0x16);
    func_00838260(&D_0083A840[D_0023C268->scen], 1, 0xFFFFFFFF, 1);
    func_00838260(D_0083A9C0, 8, 0xFF2006C0, 0);
    SHOW(D_0083AA20, 0x18);
    func_00838710();
    if (D_0048BF60.unkA7 != 0) {
        SHOW(D_0083AB4C, 1);
    } else {
        SHOW(D_0083AB40, 1);
    }
    SHOW(D_0083AB58, 4);
    if (D_003896A6[0] != 0) {
        SHOW(D_0083AB9C, 1);
    }
    if (D_003896A5[0] != 0) {
        SHOW(D_0083ABA8, 1);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(D_0083A834[0]);
    label = (char **)func_001C0280(0);
    at = D_0083ABD0;
    for (i = 0; i < 6; i++) {
        func_001B4320(at->x, at->y);
        at++;
        func_001B43C0(*label);
        label++;
    }
    if (D_00389694[0] == 0) {
        func_001B4380(D_0083A834[0]);
    } else {
        func_001B4380(D_0083A83C[0]);
    }
    func_001B4320(at[0].x, at[0].y);
    func_001B43C0(label[0]);
    if (D_00389695[0] == 0) {
        func_001B4380(D_0083A834[0]);
    } else {
        func_001B4380(D_0083A83C[0]);
    }
    func_001B4320(at[1].x, at[1].y);
    func_001B43C0(label[1]);
    func_001B4300(0x18);
    func_001B4380(D_0083A830[0]);
    s = D_0023B998;
    func_001B4320(at[2].x, at[2].y);
    func_001B43C0(s);
    val = D_0083AC00;
    for (i = 0; i < 9; i++) {
        x = val->x;
        y = val->y;
        val++;
        func_001B4300(0x14);
        func_001B4380(D_0083A830[0]);
        switch (i) {
        case 0:
            if (D_00476DD0[0].unkBB4 != 0) {
                id = func_008386B0((D_00476DD0[0].unkBB4 & 0xFFFF) - 1);
                if (id != 999) {
                    s = func_001C0180(id);
                } else {
                    s = buf;
                    sprintf(s, D_0083B6B8);
                }
            } else {
                s = func_001C01C0(D_00476DD0[0].unkB98);
            }
            break;
        case 1:
            s = func_001C0240(D_0048BF60.unkBA + 10);
            break;
        case 2:
            s = buf;
            sprintf(s, D_0083B6C0, func_0034D570());
            break;
        case 3:
            s = buf;
            sprintf(s, D_0083B6D0, ranks.c[D_003896A7[0]], D_0023C268->hours, D_0023C268->minutes,
                    D_0023C268->seconds);
            if (D_003896A6[0] != 0) {
                func_001B4380(D_0083A838[0]);
            }
            break;
        case 4:
            s = buf;
            sprintf(s, D_0083B6E8, func_0034CF90());
            break;
        case 5:
            func_001B4300(0x12);
            s = buf;
            sprintf(s, D_0083B6F8);
            break;
        case 6:
            s = buf;
            sprintf(s, D_0083B700, D_0023BE14);
            break;
        case 7:
            s = buf;
            sprintf(s, D_0083B710, D_0048AEA9[0]);
            break;
        case 8:
            func_001B4300(0x18);
            s = buf;
            sprintf(s, D_0083B718, D_00389654[0]);
            if (D_003896A5[0] != 0) {
                func_001B4380(D_0083A838[0]);
            }
            break;
        }
        if (i != 8) {
            x -= strlen(s) * 10;
        }
        func_001B4320(x, y);
        func_001B43C0(s);
    }
    func_001AE9C0(0x6C, 1);
}
#endif

/* Page 1: the events seen (five at a time) and the files found. */
void func_00837D00(void);
#ifdef NON_MATCHING   /* registers */
void func_00837D00(void) {
    char buf[0x100];
    s32 scen;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s32 end;
    char *s;

    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    SHOW(D_0083A8B0, 0x16);
    func_00838260(&D_0083A840[D_0023C268->scen], 1, 0xFFFFFFFF, 1);
    func_00838260(D_0083AC30, 2, D_0023B9A0, 0);
    func_00838260(D_0083AC48, 6, D_0023B9A4, 0);
    SHOW(D_0083AC90, 0x2C);
    func_00838710();
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    func_001B4370(0);
    sprintf(buf, D_0083B760, func_0034D570());
    func_001B4320(D_0083AEC0[0].x, D_0083AEC0[0].y);
    func_001B43C0(buf);
    func_001B4300(0x12);
    n = 1;
    i = D_0023C268->top;
    scen = D_0023C268->scen;
    end = i + 5;
    for (; i < end; i++) {
        if (D_0023C268->events[i] == -1) {
            break;
        }
        x = D_0083AEC0[n].x;
        y = D_0083AEC0[n].y;
        s = func_00837FF0(scen, D_0023C268->events[i]);
        func_001B4320(x, y);
        func_001B43C0(s);
        n++;
    }
    if (D_0023C268->top != 0) {
        SHOW(D_0083AEA0, 1);
    }
    if (D_0023C268->top + 5 < D_0023C268->nevents) {
        SHOW(D_0083AEAC, 1);
    }
    func_001B4300(0x10);
    {
        s32 m = 6;
        s32 k;

        for (k = 0; k < D_0048AEA9[0]; k++) {
            func_001B4320(D_0083AEC0[m].x, D_0083AEC0[m].y);
            func_001B43C0(func_006AB9D0(D_0048BE02[k]));
            m++;
        }
    }
    func_001AE9C0(0x6C, 1);
}
#endif

/* Event n's name of the scenario (they are kept inverted). */
char *func_00837FF0(s32 scen, s32 n) {
    s8 *s = (s8 *)D_0023C268->names;
    s8 *d = (s8 *)D_0023C268->name;
    s32 len;
    s32 i;

    s += scen << 12;
    s += n << 6;
    len = strlen((char *)s);
    for (i = 0; i < len; i++) {
        *d++ = *s++ ^ 0xFF;
    }
    *d = 0;
    return (char *)D_0023C268->name;
}

/* What was unlocked: the line, each of its rows in the middle. */
void func_00838070(void);
#ifdef NON_MATCHING   /* registers */
void func_00838070(void) {
    char row[0x100];
    s32 y;
    char *s;
    s32 n;

    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    SHOW(D_0083AF00, 1);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    SHOW(D_0083AF0C, 0x15);
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    func_001B4370(0);
    y = 0x90;
    s = func_008381D0(D_0023C268->line);
    for (n = 0; *s != 0; s++) {
        if (*s == '\n') {
            row[n] = 0;
            n = strlen(row);
            func_001B4320((0x280 - n * 10) / 2, y);
            func_001B43C0(row);
            y += 0x18;
            n = 0;
        } else {
            row[n++] = *s;
        }
    }
}
#endif

/* Line n of what can be unlocked. */
char *func_008381D0(s32 n) {
    s8 *s;
    s8 *d;
    s32 len;
    s32 i;

    if (n < 0 || n > GAME(14, 16)) {
        return NULL;
    }
    s = (s8 *)D_0023C268->lines;
    d = (s8 *)D_0023C268->text;
    s += n << 8;
    len = strlen((char *)s);
    for (i = 0; i < len; i++) {
        *d++ = *s++ ^ 0xFF;
    }
    *d = 0;
    return (char *)D_0023C268->text;
}

/* Draws one piece with texture part t. */
static inline void piece(Piece *p, TexPart *t, u32 color, s32 add) {
    Sprite2D s;
    Rect2D r;
    s32 h;

    if (p->kind == 0) {
        h = D_0023C268->tex[t->tex];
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
void func_00838260(Piece *p, s32 n, u32 color, s32 add);
#ifdef NON_MATCHING   /* first draft */
void func_00838260(Piece *p, s32 n, u32 color, s32 add) {
    s32 i;

    for (i = 0; i < n; i++, p++) {
        piece(p, &D_0083A2A0[p->what], color, add);
    }
}
#endif

/* And with one part for all. */
void func_00838490(Piece *p, TexPart *t, s32 n, u32 color, s32 add);
#ifdef NON_MATCHING   /* first draft */
void func_00838490(Piece *p, TexPart *t, s32 n, u32 color, s32 add) {
    s32 i;

    for (i = 0; i < n; i++, p++) {
        piece(p, t, color, add);
    }
}
#endif

/* Which of the extra characters id is, 999 when none. */
#ifdef NON_MATCHING   /* registers */
u16 func_008386B0(u16 id) {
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

/* The moving line at the top. */
void func_00838710(void) {
    TexPart t;

    t.tex = 5;
    t.x = D_0023C268->spin;
    t.w = 0x20;
    t.h = 0x20;
    t.y = 0;
    func_00838490(D_0083A898, &t, 1, 0xFF804000, 0);
    func_00838260(D_0083A880, 2, 0xFFFFFFFF, 0);
    D_0023C268->spin = (D_0023C268->spin + 1) & 0x1F;
}

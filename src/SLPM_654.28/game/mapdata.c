#include "common.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "system.h"
#include "item.h"
#include "mapmenu.h"

/* The map: the rooms seen (per room, its parts {count, count parts of 8 bytes}). */

typedef struct {
    s32 loaded;         /* 0x00 */
    u8 *end;            /* 0x04 */
    s32 *rooms;         /* 0x08 */
    u8 unkC[0x18 - 0xC];
    u8 *seen;           /* 0x18: per room */
} MapData;

extern MapData D_00720990;
void func_006AB4B0(void);
void func_006A7BE0(s32 room, s32 *parts);

/* Marks room (and the map parts it shows) seen. */
void func_006AB300(s32 room);
#ifdef NON_MATCHING   /* first draft */
void func_006AB300(s32 room) {
    s32 parts[16];
    s32 *r;
    u8 *e;
    s32 n = 0;
    s32 i;
    s32 k;

    func_006AB4B0();
    if (D_00720990.loaded == 0) {
        return;
    }
    D_00720990.seen[room] = 1;
    for (i = 15; i >= 0; i--) {
        parts[i] = -1;
    }
    func_006A7BE0(room, parts);
    for (i = 0; i < 16; i++) {
        if (parts[i] != -1) {
            n++;
        }
    }
    for (i = 0; i < 16; i++) {
        if (parts[i] == -1) {
            continue;
        }
        r = D_00720990.rooms;
        for (k = 0; k < parts[i]; k++) {
            r = (s32 *)((u8 *)r + 4 + r[0] * 8);
        }
        if ((u8 *)r >= D_00720990.end) {
            continue;
        }
        e = (u8 *)(r + 1);
        if (e != NULL && *(s16 *)e != -1) {
            for (k = 0; k < r[0]; k++, e += 8) {
                e[6] = 1;
            }
        }
    }
}
#endif

/* The item messages (itmsg, and the English patch's itmsg...e files), the room's, and the
   special items'. */

extern char D_0070D9B0[];   /* "data\\rom\\scene\\item_msg\\" */
extern char D_0070DAB8[];   /* "%sitmsg.dat" */
extern char D_0070DAC8[];   /* "%sitmsge.dat" */
extern char D_0070DAE0[];   /* "%sitmsg%03d.dat" */
extern char D_0070DAF0[];   /* "%sitmsg%03de.dat" */
extern char D_0070DB08[];   /* "itmsg%03d.dat" */
extern char D_0070DB18[];   /* "itmsg%03de.dat" */
extern char D_0070DB30[];   /* "data\\rom\\scene\\item_msg\\spitem.dat" */
extern char D_0070DB58[];   /* "%sspitem.dat" */
extern void *D_0023BFB8;
extern s32 D_0023BFB4;
extern u8 *D_0023BFC0;      /* the common messages */
extern u8 *D_0023BFC4;      /* the room's */
extern u8 *D_0023BFD0;      /* the special items' */
s32 sprintf(char *dst, const char *fmt, ...);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 unused);
s32 func_001A96E0(const char *name, void *buf);
s32 func_006A5BA0(s32 which, s32 a);

extern char D_0070DA38[];   /* "%smap%03d.dat" */
extern char D_0070DA48[];   /* "map%03d.dat" */
s32 func_0018D530(const char *name);

/* Loads the room's map file into buf: its size, or 0 if it is missing or over 0x78000 bytes. */
s32 func_006A6620(void *buf) {
    char name[0x100];
    s32 size;

    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA38, D_0070D9B0, D_00306590.unk1A);
        size = func_0018D530(name);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
        func_001CFBB0(name, buf, 1, size);
    } else {
        sprintf(name, D_0070DA48, D_00306590.unk1A);
        size = func_001A96E0(name, buf);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
    }
    return size;
}

/* The map screen's state (D_0023BFB8). */
typedef struct {
    u8 phase;           /* 0x00: 0 looking, 1 zooming, 2 picking a floor */
    u8 zoomDir;         /* 0x01: 0 in, 1 out */
    u8 zoomStep;        /* 0x02: 0 (0.5), 1 (1.0), 2 (1.5) */
    u8 unk3;
    u8 state;           /* 0x04: 0 shown, 1 opening, 2 picking the floor we are on */
    u8 unk5[3];
    s16 hold;           /* 0x08: frames a button is held while opening */
    s16 wait;           /* 0x0A: frames before the stick zooms again */
    s16 unkC;
    s16 frames;         /* 0x0E */
    u8 unk10[4];
    u8 floor;           /* 0x14: the floor shown */
    u8 nrooms;          /* 0x15: floors to cycle through */
    s16 x;              /* 0x16 */
    s16 y;              /* 0x18 */
    u8 here;            /* 0x1A: the floor we are on */
    u8 unk1B;
    f32 zoom;           /* 0x1C */
    f32 unk20;          /* 0x20: the floor's scale */
    s16 scroll[4];      /* 0x24 */
    s16 panX;           /* 0x2C */
    s16 panY;           /* 0x2E */
    u8 *file;           /* 0x30: the map file: a header of 8 words, offsets from here */
    u8 unk34;           /* 0x34 */
    u8 nfloors;         /* 0x35: floor records (D_00720B18, 0x5C bytes) */
    u8 nused;           /* 0x36: floors with rooms */
    u8 unk37;           /* 0x37: the shown floor's record byte 0x40 */
    u8 *unk38;          /* 0x38 */
    u8 *unk3C;          /* 0x3C */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 *unk44;          /* 0x44 */
    u8 unk48[0x58 - 0x48]; /* 0x48: (func_006A8970) */
    u8 level[16];       /* 0x58: per floor record, its level (0xFF: not shown) */
    s32 group;          /* 0x68: the floors shown together */
    f32 zoomScale;      /* 0x6C */
    u8 shown[4];        /* 0x70: per player, in a room drawn this frame */
    u8 room[4];         /* 0x74: per player, the room last heard of */
    s32 timer[4];       /* 0x78: frames it stays known (counts down) */
    u8 unk88[0xB8 - 0x88];
    char name[0x20];    /* 0xB8: the floor's name */
    char title[0x20];   /* 0xD8: (func_006A7360 / func_006A7D60 fill them) */
    char sub[0x30];     /* 0xF8 */
    u8 items[0x40];     /* 0x128: the room items shown (D_00724030), 0xFF ends */
    u8 pstate[4];       /* 0x168: per player, 0xFF fine, else a mark (1-3) */
    s16 left;           /* 0x16C: the floor's extent, for panning */
    s16 top;            /* 0x16E */
    s16 right;          /* 0x170 */
    s16 bottom;         /* 0x172 */
} MapView;

extern DrawObjFull D_00476DD0[8];
/* A floor record of the map file (0x5C bytes). */
typedef struct {
    char name[0x20];    /* 0x00: its name (bytes inverted) */
    char title[0x20];   /* 0x20: the map's title */
    u8 level;           /* 0x40: its level (func_00540A10 says whether it is shown) */
    u8 group;           /* 0x41: floors of a group are stacked by height */
    s16 nparts;         /* 0x42 */
    s32 parts;          /* 0x44: in the map file, 6 bytes each (byte 0: its room record) */
    s16 zoom;           /* 0x48 */
    s16 originX;        /* 0x4A: (-1, with the height and originZ: none) */
    s16 height;         /* 0x4C: the floor above starts here */
    s16 originZ;        /* 0x4E */
    u8 unk50[0x58 - 0x50];
    f32 scale;          /* 0x58 */
} MapFloor;

/* A room's record in the map file (0x58 bytes). */
typedef struct {
    u8 page;            /* 0x00: its texture page (bits 0-1: u / 256, bits 2-: v / 256) */
    u8 id;              /* 0x01: the room (0: a picture only) */
    u8 u;               /* 0x02 */
    u8 v;               /* 0x03 */
    u16 w;              /* 0x04 */
    u16 h;              /* 0x06 */
    char name[0x20];    /* 0x08: its name (bytes inverted) */
    char nameE[0x30];   /* 0x28: the English patch's */
} MapRoom;

/* A picture of the map module (0x48 bytes; MapState starts the same way, a second at 0x8C). */
typedef struct {
    s32 unk0;
    u32 width;          /* 0x04 */
    u32 height;         /* 0x08 */
    s32 unkC;           /* 0x0C */
    s32 unk10;          /* 0x10 */
    u32 nclut;          /* 0x14 */
    u8 *unk18;          /* 0x18: the image */
    u8 *clut;           /* 0x1C */
    u8 *pkt[2];         /* 0x20 */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    u8 *unk34;          /* 0x34 */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C */
    s32 used;           /* 0x40 */
    s32 unk44;          /* 0x44 */
} MapPic;

/* The map module's state (0xD4 bytes, cleared when the map opens). */
typedef struct {
    s32 unk0;
    u32 width;          /* 0x04: the map texture's (0x100-0x400) */
    u32 height;         /* 0x08 */
    s32 unkC;           /* 0x0C */
    s32 unk10;          /* 0x10 */
    u32 nclut;          /* 0x14: palettes (3: the plain one and two highlighted) */
    u8 *unk18;          /* 0x18 */
    u8 *clut;           /* 0x1C: 16 colours each */
    u8 *pkt[2];         /* 0x20: the two draw packets */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    u8 *unk34;          /* 0x34 */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C */
    s32 used;           /* 0x40: bytes of the map buffer used */
    s32 unk44;          /* 0x44: packet entries */
    s32 unk48;          /* 0x48: the map packet's entries this frame */
    s32 unk4C;          /* 0x4C: last frame's */
    s32 unk50;          /* 0x50: the next room picture's width on screen */
    s32 unk54;          /* 0x54: height */
    s32 unk58;          /* 0x58: the next room picture's x (func_006A7170) */
    s32 unk5C;          /* 0x5C: y */
    s32 unk60;          /* 0x60 */
    s32 unk64;          /* 0x64: its palette (0 plain, 1 visited, 2 here; func_006A7190) */
    u32 rgba;           /* 0x68: (func_006A71A0) */
    u32 nfloors;        /* 0x6C */
    u32 unk70;          /* 0x70 */
    MapRoom *rooms;     /* 0x74 */
    MapFloor *floors;   /* 0x78 */
    s32 u;              /* 0x7C: the next room picture's texture place */
    s32 v;              /* 0x80 */
    s32 tw;             /* 0x84: log2 of width (8-10) */
    s32 th;             /* 0x88 */
    MapPic pic2;        /* 0x8C: the second picture (the item message screen's frames) */
} MapState;

extern MapState D_00720AA0;
void func_003478F0(void);
void *memset(void *p, s32 c, u32 n);
s32 func_00540A10(s32 level);

extern char D_0070D970[];   /* "data\\rom\\scene\\item_msg\\cp_back.img" */
extern char D_0070D998[];   /* "%sfile%03d.dat" */
extern char D_0070D9D0[];   /* "%sfile%03de.dat" */
/* The files screen's background (0x594 bytes; its start is laid out as MapState's). */
typedef struct {
    u8 unk0[0x14];
    u32 nclut;          /* 0x14 */
    u8 *src;            /* 0x18: the image file */
    u8 *clut;           /* 0x1C */
    u8 *pkt[2];         /* 0x20 */
    u8 *pktEnd[2];      /* 0x28 */
    s32 unk30;          /* 0x30 */
    u8 *unk34;          /* 0x34 */
    s32 tbp;            /* 0x38 */
    s32 tbp2;           /* 0x3C */
    s32 used;           /* 0x40 */
    s32 unk44;          /* 0x44 */
    u8 unk48[0x50 - 0x48];
    u64 *unk50[2];      /* 0x50: the scroll's registers in each packet */
    u64 *unk58[2];      /* 0x58: the marked item's frame's registers in each packet */
    u8 unk60[0x68 - 0x60];
    s32 unk68[4];       /* 0x68: [0] the scroll */
    s32 frameV;         /* 0x78: the frame's texture's row */
    s32 beat;           /* 0x7C: where the status line's beat is (-0x30 to 0x280) */
    u8 unk80[0x84 - 0x80];
    s32 unk84;          /* 0x84 */
    u8 unk88[0xA6 - 0x88];
    u8 last1E;          /* 0xA6: the last sprite's blend */
    u8 last1F;          /* 0xA7 */
    u8 unkA8[0xAC - 0xA8];
    u32 ang[32];        /* 0xAC: the sparks' */
    f32 vel[32][2];     /* 0x12C */
    f32 step[32][2];    /* 0x22C: the sparks' drift */
    f32 pos[32][2];     /* 0x32C */
    s32 unk42C[32];     /* 0x42C */
    s32 unk4AC[32];     /* 0x4AC */
    s8 ofs[32][2];      /* 0x52C */
    u8 unk56C[32];      /* 0x56C: which way each spark turns */
    s32 unk58C;         /* 0x58C */
    s32 unk590;         /* 0x590: our character */
} FileBg;

/* An upload of part of the image: where in the file, its size and where in VRAM. */
typedef struct {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

extern FileBg *D_0023BFD4;      /* the files screen's background */
extern u32 D_006FF680[];         /* palettes 0-2 (16 words each), then for 3-12 a colour and the one for the other 15 */
extern u8 D_006FF790[32];       /* palettes 13-15: alphas */
extern FileBgPart D_006FF7C0[]; /* ended by w 0 */
extern f32 D_00239D30;          /* 2 pi */
extern void *D_006FF8A4[];
f32 func_00191B60(f32 x);
f32 func_00191B70(f32 x);
u16 func_001ADEF0(s32 n);
u8 *func_006A9550(MapState *st, u8 *p);
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

void func_006AA0E0(void) {
    D_006FF8A4[0] = (u8 *)D_0023BFD4 + 0x50;
}

/* Sets the files screen's background up from its image file: 16 palettes after the image, two
   upload packets after them, and 32 sparks at random. */
void func_006A6140(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
#ifdef NON_MATCHING   /* register allocation; logic follows the asm */
void func_006A6140(s32 a, u8 *img, s32 count, s32 tbp, s32 size) {
    FileBg *bg = D_0023BFD4;
    u32 *c;
    u32 *src;
    u8 *b;
    u8 *p;
    u8 *q;
    FileBgPart *e;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;

    if (bg == NULL) {
        return;
    }
    bg->nclut = 16;
    bg->unk44 = count;
    bg->src = img;
    bg->clut = (u8 *)(((u32)img + size + 0x3F) & ~0x3F);
    c = (u32 *)bg->clut;
    p = (u8 *)(((u32)bg->clut + bg->nclut * 64 + 0x3F) & ~0x3F);
    memset(c, 0, 4);
    src = D_006FF680;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *src++;
        }
    }
    for (; i < 13; i++) {
        *c++ = src[0];
        for (j = 1; j < 16; j++) {
            *c++ = src[1];
        }
        src += 2;
    }
    b = D_006FF790;
    for (; i < 14; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = (*b++ << 24) | 0xFFFFFF;
        }
    }
    for (; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *b++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    for (i = 0; i < 2; i++) {
        bg->pkt[i] = p;
        q = func_006A9550((MapState *)bg, p);
        p += 0x8000;
        for (e = D_006FF7C0; e->w != 0; e++) {
            bw = e->w / 64;
            if (bw == 0) {
                bw = 1;
            }
            q = (u8 *)func_001B56E0((u32 *)q, (u32)(bg->src + e->ofs), bg->tbp + e->tbp, bw, 0x14, 0, 0,
                                    e->w, e->h);
        }
        bg->pktEnd[i] = q;
    }
    func_006AA0E0();
    bg->unk30 = 0;
    bg->unk34 = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->unk68[0] = 0x7F0;
    bg->unk68[1] = 0x3F0;
    bg->unk68[2] = 0x9D0;
    bg->unk68[3] = 0x5A0;
    bg->unk68[4] = 0x1F0;
    bg->unk68[5] = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((func_001ADEF0(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        bg->step[i][0] = 0;
        bg->step[i][1] = 0;
        bg->unk56C[i] = (func_001ADEF0(1) & 0xFFFF) % 2;
        bg->vel[i][0] = 0.5f * func_00191B60(D_00239D30 * (func_001ADEF0(1) & 0xFFFF) / 65536.0f);
        bg->vel[i][1] = 0.5f * func_00191B70(D_00239D30 * (func_001ADEF0(1) & 0xFFFF) / 65536.0f);
        bg->ofs[i][0] = (s32)(16.0f * func_00191B60(D_00239D30 * (func_001ADEF0(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i][1] = (s32)(16.0f * func_00191B70(D_00239D30 * (func_001ADEF0(1) & 0xFFFF) / 65536.0f)) - 8;
        x = 0x21E;
        bg->pos[i][0] = x + bg->ofs[i][0];
        bg->pos[i][1] = 368.0f + bg->ofs[i][1];
    }
}
#endif

/* Loads the files screen's background (once, into VRAM) and the room's file texts after it,
   past the map in the map buffer: where they are, or 0. */
s32 func_006A5A30(void);
#ifdef NON_MATCHING   /* memset's argument is reloaded from the global in the original */
s32 func_006A5A30(void) {
    char name[0x100];
    u8 *buf;
    s32 n;

    if (D_0048BF60.unkAE == 0) {
        D_0023BFD4 = (FileBg *)(buf = (u8 *)(((s32)D_00306590.mapBuf + 0x8003F) / 64 * 64));
        memset(D_0023BFD4, 0, 0x594);
        buf = (u8 *)(((s32)buf + 0x5D3) / 64 * 64);
        n = func_001CFBB0(D_0070D970, buf, 1, 0);
        if (n == 0) {
            D_0023BFD4 = NULL;
        } else {
            func_006A6140(0, buf, 0x20, D_00306590.mapTbp + 0x400, n);
            D_0048BF60.unkAE = 1;
        }
        if (D_0023BFD4 != NULL) {
            buf += (D_0023BFD4->used + 0x3F) & ~0x3F;
        }
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070D998, D_0070D9B0, D_00306590.unk1A);
        } else {
            sprintf(name, D_0070D9D0, D_0070D9B0, D_00306590.unk1A);
        }
        if (func_001CFBB0(name, buf, 0x10001, 0) == 0) {
            buf = NULL;
        }
    } else {
        buf = (u8 *)D_0023BFB4;
    }
    return (s32)buf;
}
#endif

extern u32 D_006FF640[16];      /* the map's palette */
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

/* Packets uploading 256-colour palettes (16x16, four pages apart from tbp2). */
u8 *func_006A8E80(MapState *st, u8 *p) {
    u32 i;
    s32 dbp = st->tbp2;

    for (i = 0; i < st->nclut; i++) {
        p = (u8 *)func_001B56E0((u32 *)p, (u32)&st->clut[i << 10], dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* The same for the second picture. */
u8 *func_006A8F10(MapState *st, u8 *p) {
    u32 i;
    s32 dbp = st->pic2.tbp2;

    for (i = 0; i < st->pic2.nclut; i++) {
        p = (u8 *)func_001B56E0((u32 *)p, (u32)&st->pic2.clut[i << 10], dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* A palette colour with its alpha apart. */
typedef struct {
    u32 rgb : 24;
    u32 a : 8;
} Rgb24;

extern Rgb24 D_006FFC00[];  /* by character */
s32 func_005C6240(s32 i);

/* The files screen in our character's colour: colours 1-15 of its third palette, and how far
   it pans (0x58C). */
void func_006AA980(void) {
    FileBg *bg = D_0023BFD4;
    s32 i;
    u32 *c;
    s32 k;

    bg->unk84 = 0;
    k = func_005C6240(D_0048BF60.unk1D);
    switch (k) {
    case 3:
        bg->unk58C = 0x20;
        break;
    case 2:
        bg->unk58C = 0x18;
        break;
    case 1:
        bg->unk58C = 0x10;
        break;
    case 0:
        bg->unk58C = 4;
        break;
    }
    bg->unk590 = k;
    c = (u32 *)bg->clut;
    c += 0x21;
    for (i = 1; i < 16; i++, c++) {
        *c = (*c & 0xFF000000) | D_006FFC00[k].rgb;
    }
}

/* The same each frame, the colours redone only when the pan changed (another character). */
void func_006AA8A0(void) {
    FileBg *bg = D_0023BFD4;
    u32 *c;
    Rgb24 *col;
    s32 old = bg->unk58C;
    s32 i;
    s32 k;

    k = func_005C6240(D_0048BF60.unk1D);
    switch (k) {
    case 3:
        bg->unk58C = 0x20;
        break;
    case 2:
        bg->unk58C = 0x18;
        break;
    case 1:
        bg->unk58C = 0x10;
        break;
    case 0:
        bg->unk58C = 4;
        break;
    }
    bg->unk590 = k;
    col = &D_006FFC00[k];
    if (bg->unk58C != old) {
        c = (u32 *)bg->clut;
        c += 0x21;
        for (i = 1; i < 16; i++, c++) {
            *c = (*c & 0xFF000000) | col->rgb;
        }
    }
}

/* Packets uploading the map's palettes. */
u8 *func_006A9550(MapState *st, u8 *p) {
    u32 i;

    for (i = 0; i < st->nclut; i++) {
        p = (u8 *)func_001B56E0((u32 *)p, (u32)&st->clut[i * 64], st->tbp2 + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

u8 *func_006A8E80(MapState *st, u8 *p);

/* The item message screen's background in the map module: its 0x30-wide image (0x75 x 0x900)
   at buf, two palettes after it (their alphas halved, once), the two draw packets after them. */
u8 *func_006A5CB0(s32 a, u8 *buf, s32 n, s32 tbp);
#ifdef NON_MATCHING   /* register allocation (the state pointer and the buffer) */
#ifndef VERSION_F2
u8 *func_006A5CB0(s32 a, u8 *buf, s32 n, s32 tbp) {
    MapState *st = &D_00720AA0;
    s32 i;
    s32 size;
    u8 *c;
    u8 *q;
    u8 *p;

    D_00720AA0.unk18 = buf;
    D_00720AA0.width = 0x30;
    D_00720AA0.unkC = 0x75;
    D_00720AA0.unk10 = 0x900;
    D_00720AA0.nclut = 2;
    D_00720AA0.unk44 = 0x28;
    buf = (u8 *)(((s32)buf + D_00720AA0.unk10 * D_00720AA0.unkC + 0x3F) & ~0x3F);
    p = (u8 *)(((s32)buf + (D_00720AA0.nclut << 10) + 0x3F) & ~0x3F);
    D_00720AA0.clut = buf;
    if (D_0048BF60.unkAC == 0) {
        c = st->clut + 3;
        for (i = 0; i < (s32)(st->nclut << 8); i++, c += 4) {
            if (*c != 0) {
                if (*c == 0xFF) {
                    *c = 0x80;
                } else {
                    *c = *c >> 1;
                    if (*c == 0) {
                        *c = 1;
                    }
                }
            }
        }
    }
    st->tbp = tbp;
    st->tbp2 = tbp + 0x20;
    size = (st->nclut * 0x90 + 0x9F + st->unk44 * 0x120) & ~0x3F;
    for (i = 0; i < 2; i++) {
        q = p;
        st->pkt[i] = p;
        p += size;
        ((u32 *)q)[0] = 0x10000004;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000004;
        ((u64 *)q)[2] = 0x1000000000000003;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x3000F;
        ((u64 *)q)[5] = 0x47;
        ((u64 *)q)[6] = 0x44;
        ((u64 *)q)[7] = 0x42;
        ((u64 *)q)[8] = 5;
        ((u64 *)q)[9] = 8;
        st->pktEnd[i] = func_006A8E80(st, q + 0x50);
    }
    st->unk30 = 0;
    st->unk34 = st->pktEnd[0];
    st->used = p - st->unk18;
    st->unk50 = st->width;
    st->unk58 = 0;
    st->unk5C = 0;
    st->unk60 = -2;
    st->unk64 = 0;
    st->rgba = 0x80808080;
    return p;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00720AA4;
extern s32 D_00720AB0;
extern s32 D_00720AB4;
extern s32 D_00720AB8;
extern s32 D_00720AE4;
extern s32 F2_D_0076711C;
extern s32 F2_D_0076712C;
extern s32 F2_D_0076A6EC;

u8 *func_006A5CB0(s32 a, u8 *buf, s32 n, s32 tbp) {
    s32 temp_s4;
    s32 var_a5;
    s32 var_s0;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *var_a4;
    u8 *var_s1;
    u8 temp_v0;

    u8 *temp_s2;

    D_00720AA4 = 0x30;
    F2_D_0076711C = 0x81;
    D_00720AB4 = 0x900;
    D_00720AE4 = 0x28;
    D_00720AB0 = 2;
    D_00720AB8 = F2_D_0076A6EC;
    F2_D_0076712C = (F2_D_0076A6EC + (D_00720AB4 * F2_D_0076711C) + 0x3F) & ~0x3F;
    if (D_0048BF60.unkAC == 2) {
        var_a5 = 0;
        var_a4 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x1C) + 3);
        while (var_a5 < (FIELD((u8 *)&D_00720AA0, s32, 0x14) << 8)) {
            temp_v0 = *var_a4;
            if (temp_v0 != 0) {
                if (temp_v0 == 0xFF) {
                    *var_a4 = 0x80;
                } else {
                    *var_a4 = (u8)((s32)temp_v0 >> 1);
                    if (*var_a4 == 0) {
                        *var_a4 = 1;
                    }
                }
            }
            var_a5 += 1;
            var_a4 += 4;
        }
    }
    var_s1 = buf;
    var_s0 = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x38) = tbp;
    FIELD((u8 *)&D_00720AA0, s32, 0x3C) = (s32)(tbp + 0x20);
    temp_s4 = ((FIELD((u8 *)&D_00720AA0, s32, 0x14) * 0x90) + 0x9F + (FIELD((u8 *)&D_00720AA0, s32, 0x44) * 0x120)) & ~0x3F;
    do {
        temp_a2 = var_s1;
        temp_s2 = (u8 *)&D_00720AA0 + (var_s0 * 4);
        temp_a1 = temp_a2 + 0x50;
        FIELD(temp_s2, u8 *, 0x20) = var_s1;
        var_s1 = &var_s1[temp_s4];
        FIELD(temp_a2, s32, 0) = 0x10000004;
        FIELD(temp_a2, s32, 4) = 0;
        FIELD(temp_a2, s32, 8) = 0;
        FIELD(temp_a2, s32, 0xC) = 0x51000004;
        FIELD(temp_a2, s64, 0x10) = (s64)(3 | ((s64)0x10000000 << 0x20));
        FIELD(temp_a2, s64, 0x18) = 0xE;
        FIELD(temp_a2, s64, 0x20) = 0x3000F;
        FIELD(temp_a2, s64, 0x28) = 0x47;
        FIELD(temp_a2, s64, 0x30) = 0x44;
        FIELD(temp_a2, s64, 0x38) = 0x42;
        FIELD(temp_a2, s64, 0x40) = 5;
        FIELD(temp_a2, s64, 0x48) = 8;
        FIELD(temp_s2, u8 *, 0x28) = func_006A8E80((MapState *)&D_00720AA0, temp_a1);
        var_s0 += 1;
    } while (var_s0 < 2);
    FIELD((u8 *)&D_00720AA0, s32, 0x30) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x34) = (s32)FIELD((u8 *)&D_00720AA0, s32, 0x28);
    FIELD((u8 *)&D_00720AA0, s32, 0x40) = (s32)(var_s1 - FIELD((u8 *)&D_00720AA0, s32, 0x18));
    FIELD((u8 *)&D_00720AA0, s32, 0x50) = (s32)FIELD((u8 *)&D_00720AA0, s32, 4);
    FIELD((u8 *)&D_00720AA0, s32, 0x58) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x5C) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x60) = -2;
    FIELD((u8 *)&D_00720AA0, s32, 0x64) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x68) = 0x80808080;
    return (u8 *) ((s32)(var_s1 + 0x3F) & ~0x3F);
}
#endif
#endif
u8 *func_006A8F10(MapState *st, u8 *p);

/* The second picture: 0x80 high (7 x 0x4000) at buf, seven palettes after it (their alphas
   halved, once), its two draw packets after them. */
u8 *func_006A5F20(s32 a, u8 *buf, s32 n, s32 tbp);
#ifdef NON_MATCHING   /* register allocation, as func_006A5CB0 */
#ifndef VERSION_F2
u8 *func_006A5F20(s32 a, u8 *buf, s32 n, s32 tbp) {
    MapState *st = &D_00720AA0;
    s32 i;
    s32 size;
    u8 *c;
    u8 *q;
    u8 *p;

    D_00720AA0.pic2.unk18 = buf;
    D_00720AA0.pic2.height = 0x80;
    D_00720AA0.pic2.unkC = 7;
    D_00720AA0.pic2.unk10 = 0x4000;
    D_00720AA0.pic2.nclut = 7;
    buf = (u8 *)(((s32)buf + D_00720AA0.pic2.unk10 * D_00720AA0.pic2.unkC + 0x3F) & ~0x3F);
    p = (u8 *)(((s32)buf + (D_00720AA0.pic2.nclut << 10) + 0x3F) & ~0x3F);
    D_00720AA0.pic2.clut = buf;
    if (D_0048BF60.unkAC == 0) {
        c = st->pic2.clut + 3;
        for (i = 0; i < (s32)(st->pic2.nclut << 8); i++, c += 4) {
            if (*c != 0) {
                if (*c == 0xFF) {
                    *c = 0x80;
                } else {
                    *c = *c >> 1;
                    if (*c == 0) {
                        *c = 1;
                    }
                }
            }
        }
    }
    st->pic2.tbp = tbp;
    st->pic2.tbp2 = tbp + 0x40;
    size = (st->pic2.nclut * 0x90 + 0x1BF) & ~0x3F;
    for (i = 0; i < 2; i++) {
        q = p;
        st->pic2.pkt[i] = p;
        p += size;
        ((u32 *)q)[0] = 0x10000004;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000004;
        ((u64 *)q)[2] = 0x1000000000000003;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x3000F;
        ((u64 *)q)[5] = 0x47;
        ((u64 *)q)[6] = 0x44;
        ((u64 *)q)[7] = 0x42;
        ((u64 *)q)[8] = 5;
        ((u64 *)q)[9] = 8;
        st->pic2.pktEnd[i] = func_006A8F10(st, q + 0x50);
    }
    st->pic2.unk44 = 0;
    st->pic2.unk30 = 0;
    st->pic2.unk34 = st->pic2.pktEnd[0];
    st->pic2.used = p - st->pic2.unk18;
    return p;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00720B44;
extern s32 F2_D_007671A4;
extern s32 F2_D_007671A8;
extern s32 F2_D_007671AC;
extern s32 F2_D_007671B0;
extern s32 F2_D_007671B8;
extern s32 F2_D_0076A6E8;

u8 *func_006A5F20(s32 a, u8 *buf, s32 n, s32 tbp) {
    s32 temp_s4;
    s32 var_a4;
    s32 var_s0;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *var_a2;
    u8 *var_s1;
    u8 temp_v0;

    u8 *temp_s2;

    F2_D_007671A4 = 0x80;
    F2_D_007671AC = 0x4000;
    F2_D_007671A8 = 7;
    F2_D_007671B0 = 7;
    D_00720B44 = F2_D_0076A6E8;
    F2_D_007671B8 = (F2_D_0076A6E8 + (F2_D_007671AC * F2_D_007671A8) + 0x3F) & ~0x3F;
    if (D_0048BF60.unkAC == 2) {
        var_a4 = 0;
        var_a2 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0xA8) + 3);
        while (var_a4 < (FIELD((u8 *)&D_00720AA0, s32, 0xA0) << 8)) {
            temp_v0 = *var_a2;
            if (temp_v0 != 0) {
                if (temp_v0 == 0xFF) {
                    *var_a2 = 0x80;
                } else {
                    *var_a2 = (u8)((s32)temp_v0 >> 1);
                    if (*var_a2 == 0) {
                        *var_a2 = 1;
                    }
                }
            }
            var_a4 += 1;
            var_a2 += 4;
        }
    }
    var_s1 = buf;
    var_s0 = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0xC4) = tbp;
    FIELD((u8 *)&D_00720AA0, s32, 0xC8) = (s32)(tbp + 0x40);
    temp_s4 = ((FIELD((u8 *)&D_00720AA0, s32, 0xA0) * 0x90) + 0x1BF) & ~0x3F;
    do {
        temp_a2 = var_s1;
        temp_s2 = (u8 *)&D_00720AA0 + (var_s0 * 4);
        temp_a1 = temp_a2 + 0x50;
        FIELD(temp_s2, u8 *, 0xAC) = var_s1;
        var_s1 = &var_s1[temp_s4];
        FIELD(temp_a2, s32, 0) = 0x10000004;
        FIELD(temp_a2, s32, 4) = 0;
        FIELD(temp_a2, s32, 8) = 0;
        FIELD(temp_a2, s32, 0xC) = 0x51000004;
        FIELD(temp_a2, s64, 0x10) = (s64)(3 | ((s64)0x10000000 << 0x20));
        FIELD(temp_a2, s64, 0x18) = 0xE;
        FIELD(temp_a2, s64, 0x20) = 0x3000F;
        FIELD(temp_a2, s64, 0x28) = 0x47;
        FIELD(temp_a2, s64, 0x30) = 0x44;
        FIELD(temp_a2, s64, 0x38) = 0x42;
        FIELD(temp_a2, s64, 0x40) = 5;
        FIELD(temp_a2, s64, 0x48) = 8;
        FIELD(temp_s2, u8 *, 0xB4) = func_006A8F10((MapState *)&D_00720AA0, temp_a1);
        var_s0 += 1;
    } while (var_s0 < 2);
    FIELD((u8 *)&D_00720AA0, s32, 0xD0) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0xBC) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0xC0) = (s32)FIELD((u8 *)&D_00720AA0, s32, 0xB4);
    FIELD((u8 *)&D_00720AA0, s32, 0xCC) = (s32)(var_s1 - FIELD((u8 *)&D_00720AA0, s32, 0xA4));
    return (u8 *) ((s32)(var_s1 + 0x3F) & ~0x3F);
}
#endif
#endif
extern char D_0070D9E0[];
extern char D_0070DA10[];

/* Opens the map module: its two image files (read only the first time, 0xAC) into the room map
   buffer, the textures sent from tbp; then the map itself (func_006A5A30). */
s32 func_006A5BA0(s32 which, s32 a) {
    u8 *buf;

    func_003478F0();
    if (D_00306590.unk45 != 1) {
        return 0;
    }
    if (D_00306590.mapBuf == NULL) {
        return 0;
    }
    buf = (u8 *)(((s32)D_00306590.mapBuf + 0x3F) / 64 * 64);
    memset(&D_00720AA0, 0, 0xD4);
    if (D_0048BF60.unkAC == 0) {
        func_001CFBB0(D_0070D9E0, buf, 1, 0);
    }
    buf = func_006A5CB0(0, buf, 0x28, D_00306590.mapTbp);
    if (D_0048BF60.unkAC == 0) {
        func_001CFBB0(D_0070DA10, buf, 1, 0);
    }
    func_006A5F20(0, buf, 1, D_00306590.mapTbp + 0x600);
    D_0048BF60.unkAC = 1;
    return func_006A5A30();
}

/* And its texture. */
u8 *func_006A95D0(MapState *st, u8 *p);
#ifdef NON_MATCHING   /* argument scheduling (the original copies st aside first) */
u8 *func_006A95D0(MapState *st, u8 *p) {
    return (u8 *)func_001B56E0((u32 *)p, (u32)st->unk18, st->tbp, st->width >> 6, 0x14, 0, 0,
                               st->width, st->height);
}
#endif

/* Sets the map module up from the opened map: its tables, its palettes (the second colour
   lit in the two other copies) and its two draw packets after them in p. */
GAME_T(void, u8 *) func_006A69F0(s32 a, u8 *p, u16 tbp, MapView *m);
#ifdef NON_MATCHING   /* register allocation */
#ifndef VERSION_F2
GAME_T(void, u8 *) func_006A69F0(s32 a, u8 *p, u16 tbp, MapView *m) {
    MapState *st = &D_00720AA0;
    u8 *c;
    u32 *src;
    u8 *q;
    u32 i;
    s32 j;
    s32 k;
    s32 size;

    D_00720AA0.nfloors = m->nfloors;
    D_00720AA0.unk70 = m->unk34;
    D_00720AA0.rooms = (MapRoom *)m->unk38;
    D_00720AA0.floors = (MapFloor *)m->unk3C;
    D_00720AA0.width = (u16)m->unk40 << 8;
    D_00720AA0.height = (u16)m->unk42 << 8;
    switch (D_00720AA0.width) {
    case 0x100:
        st->tw = 8;
        break;
    case 0x200:
        st->tw = 9;
        break;
    case 0x300:
        st->tw = 10;
        break;
    case 0x400:
        st->tw = 10;
        break;
    default:
        st->tw = 8;
        break;
    }
    switch (st->height) {
    case 0x100:
        st->th = 8;
        break;
    case 0x200:
        st->th = 9;
        break;
    case 0x300:
        st->th = 10;
        break;
    case 0x400:
        st->th = 10;
        break;
    default:
        st->th = 8;
        break;
    }
    st->unk18 = m->unk44;
    st->nclut = 3;
    st->unk44 = 0x80;
    st->clut = p;
    c = st->clut;
    for (i = 0; i < st->nclut; i++) {
        src = D_006FF640;
        for (j = 0; j < 16; j++, src++, c += 4) {
            if (j == 1 && i != 0) {
                if (i == 1) {
                    c[3] = 7;
                    c[0] = 0;
                    c[1] = 0x15;
                    c[2] = 0;
                } else {
                    c[3] = 7;
                    c[0] = 0x15;
                    c[1] = 0;
                    c[2] = 0;
                }
            } else {
                c[3] = (*src & 0xFF000000) >> 24;
                c[2] = (*src & 0xFF0000) >> 16;
                c[1] = (*src & 0xFF00) >> 8;
                c[0] = *src;
            }
        }
    }
    p += st->nclut * 64;
    size = (st->unk44 * 0x90 + (st->nclut * 0x90 + 0x11F)) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;
    for (k = 0; k < 2; k++) {
        q = p;
        st->pkt[k] = p;
        p += size;
        ((u32 *)q)[0] = 0x10000003;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000003;
        ((u64 *)q)[2] = 0x1000000000000002;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x0000008000000068;
        ((u64 *)q)[5] = 0x42;
        ((u64 *)q)[6] = 5;
        ((u64 *)q)[7] = 8;
        st->pktEnd[k] = func_006A95D0(st, func_006A9550(st, q + 0x40));
    }
    st->unk30 = 0;
    st->unk34 = st->pktEnd[0];
    st->used = p - m->file;
    st->unk58 = 0;
    st->unk5C = 0;
    st->unk60 = -2;
    st->unk64 = 0;
    st->rgba = 0x80808080;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00720AA8;
extern s32 D_00720B0C;
extern s32 D_00720B10;
extern s32 D_00720B14;
extern s32 D_00720B18;
extern s32 F2_D_0076A714;

GAME_T(void, u8 *) func_006A69F0(s32 a, u8 *p, u16 tbp, MapView *m) {
    s32 temp_s5;
    s32 var_s2;
    s32 var_t4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 *var_a7;
    u32 var_v1;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *temp_s3;

    u8 *var_s1;

    D_00720B0C = (s32)FIELD(m, u8, 0x35);
    D_00720B10 = (s32)FIELD(m, u8, 0x34);
    D_00720B14 = FIELD(m, s32, 0x38);
    D_00720B18 = FIELD(m, s32, 0x3C);
    D_00720AA4 = FIELD(m, u16, 0x40) << 8;
    D_00720AA8 = FIELD(m, u16, 0x42) << 8;
    if (D_00720AA4 != 0x400) {
        var_v0 = 0xA;
        if (D_00720AA4 != 0x300) {
            var_v0 = 9;
            if (D_00720AA4 != 0x200) {
                var_v0 = 8;
                if (D_00720AA4 != 0x100) {
                    var_v0 = 8;
                }
            }
        }
    } else {
        var_v0 = 0xA;
    }
    FIELD((u8 *)&D_00720AA0, s32, 0x84) = var_v0;
    var_v0_2 = 0xA;
    if (FIELD((u8 *)&D_00720AA0, s32, 8) != 0x400) {
        var_v0_2 = 0xA;
        if (FIELD((u8 *)&D_00720AA0, s32, 8) != 0x300) {
            var_v0_2 = 9;
            if (FIELD((u8 *)&D_00720AA0, s32, 8) != 0x200) {
                var_v0_2 = 8;
                if (FIELD((u8 *)&D_00720AA0, s32, 8) != 0x100) {
                    var_v0_2 = 8;
                }
            }
        }
    }
    FIELD((u8 *)&D_00720AA0, s32, 0x88) = var_v0_2;
    var_v1 = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x18) = (s32)FIELD(m, s32, 0x44);
    FIELD((u8 *)&D_00720AA0, u32, 0x14) = 3;
    FIELD((u8 *)&D_00720AA0, s32, 0x44) = 0x80;
    FIELD((u8 *)&D_00720AA0, s32, 0x1C) = (s32)F2_D_0076A714;
    var_v0_3 = FIELD((u8 *)&D_00720AA0, s32, 0x1C);
    while (var_v1 < (u32)FIELD((u8 *)&D_00720AA0, u32, 0x14)) {
        var_t4 = 0;
        var_a7 = D_006FF640;
        do {
            if ((var_t4 == 1) && (var_v1 != 0)) {
                if (var_v1 == 1) {
                    FIELD(var_v0_3, s8, 3) = 7;
                    FIELD(var_v0_3, s8, 0) = 0;
                    FIELD(var_v0_3, s8, 1) = 0x15;
                    FIELD(var_v0_3, s8, 2) = 0;
                } else {
                    FIELD(var_v0_3, s8, 3) = 7;
                    FIELD(var_v0_3, s8, 0) = 0x15;
                    FIELD(var_v0_3, s8, 1) = 0;
                    FIELD(var_v0_3, s8, 2) = 0;
                }
            } else {
                FIELD(var_v0_3, s8, 3) = (s8)((u32)(*var_a7 & 0xFF000000) >> 0x18);
                FIELD(var_v0_3, s8, 2) = (s8)((u32)(*var_a7 & 0xFF0000) >> 0x10);
                FIELD(var_v0_3, s8, 1) = (s8)((u32)(*var_a7 & 0xFF00) >> 8);
                FIELD(var_v0_3, s8, 0) = (s8) *var_a7;
            }
            var_t4 += 1;
            var_a7 = (u32 *)((u8 *)var_a7 + 4);
            var_v0_3 += 4;
        } while (var_t4 < 0x10);
        var_v1 += 1;
    }
    var_s1 = (u8 *)(F2_D_0076A714 + (FIELD((u8 *)&D_00720AA0, u32, 0x14) << 6));
    var_s2 = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x38) = (s32)tbp;
    FIELD((u8 *)&D_00720AA0, s32, 0x3C) = (s32)(tbp + 0x600);
    temp_s5 = ((FIELD((u8 *)&D_00720AA0, u32, 0x14) * 0x90) + 0x11F + (FIELD((u8 *)&D_00720AA0, s32, 0x44) * 0x90)) & ~0x3F;
    do {
        temp_a2 = var_s1;
        temp_s3 = (u8 *)&D_00720AA0 + (var_s2 * 4);
        temp_a1 = (u8 *)temp_a2 + 0x40;
        FIELD(temp_s3, u8 *, 0x20) = var_s1;
        var_s1 = (u8 *)((u8 *)var_s1 + temp_s5);
        FIELD(temp_a2, s32, 0) = 0x10000003;
        FIELD(temp_a2, s32, 4) = 0;
        FIELD(temp_a2, s32, 8) = 0;
        FIELD(temp_a2, s32, 0xC) = 0x51000003;
        FIELD(temp_a2, s64, 0x10) = (s64)(2 | ((s64)0x10000000 << 0x20));
        FIELD(temp_a2, s64, 0x18) = 0xE;
        FIELD(temp_a2, s64, 0x20) = (s64)(0x68 | ((s64)0x80 << 0x20));
        FIELD(temp_a2, s64, 0x28) = 0x42;
        FIELD(temp_a2, s64, 0x30) = 5;
        FIELD(temp_a2, s64, 0x38) = 8;
        FIELD(temp_s3, u8 *, 0x28) = func_006A95D0((MapState *)&D_00720AA0, func_006A9550((MapState *)&D_00720AA0, temp_a1));
        var_s2 += 1;
    } while (var_s2 < 2);
    FIELD((u8 *)&D_00720AA0, s32, 0x30) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x34) = (s32)FIELD((u8 *)&D_00720AA0, s32, 0x28);
    FIELD((u8 *)&D_00720AA0, s32, 0x40) = (s32)((u8 *)var_s1 - FIELD(m, s32, 0x30));
    FIELD((u8 *)&D_00720AA0, s32, 0x58) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x5C) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x60) = -2;
    FIELD((u8 *)&D_00720AA0, s32, 0x64) = 0;
    FIELD((u8 *)&D_00720AA0, s32, 0x68) = 0x80808080;
    return (u8 *)(((u32)var_s1 + 0x3F) & ~0x3F);
}
#endif
#endif

/* The floor of room at height y: the first whose parts include the room, among those of its
   group y is below the next one of; -1 if none. */
s32 func_006A8860(u8 room, s16 y);
#ifdef NON_MATCHING   /* the next floor is recomputed from its index in the original */
#ifndef VERSION_F2
s32 func_006A8860(u8 room, s16 y) {
    u8 *buf = D_00306590.mapBuf;
    MapState *st = &D_00720AA0;
    u32 n = D_00720AA0.nfloors;
    MapFloor *f;
    u8 *p;
    u32 i;
    s32 k;

    for (i = 0; i < n; i++) {
        f = &st->floors[i];
        if (i == n - 1 || st->floors[i + 1].group != f->group || y < st->floors[i + 1].height) {
            p = f->parts + buf;
            for (k = 0; k < f->nparts; p += 6, k++) {
                if (st->rooms[p[0]].id == room) {
                    return i;
                }
            }
        }
    }
    return -1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00306620;
s32 F2_func_006B80C0(void);

s32 func_006A8860(u8 room, s16 y) {
    s32 var_t7;
    u32 var_v0;
    u8 *var_t5;
    u8 *temp_t5;

    u8 *temp_t6;

    if (F2_func_006B80C0() != 0) {
        return 0xB;
    }
    var_v0 = 0;
loop_13:
    if (var_v0 >= (u32)FIELD((u8 *)&D_00720AA0, u32, 0x6C)) {
        return -1;
    }
    temp_t6 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x78) + (var_v0 * 0x5C));
    if ((FIELD(temp_t6, u8, 0x40) == 0xFF) || (var_v0 == (FIELD((u8 *)&D_00720AA0, u32, 0x6C) - 1)) || (temp_t5 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x78) + ((var_v0 + 1) * 0x5C)), (FIELD(temp_t5, u8, 0x41) != FIELD(temp_t6, u8, 0x41))) || (y < (s16)(s64)FIELD(temp_t5, s16, 0x4C))) {
        var_t7 = 0;
        var_t5 = (u8 *)(FIELD(temp_t6, s32, 0x44) + D_00306620);
loop_11:
        if (var_t7 >= (s32)FIELD(temp_t6, u8, 0x42)) {
            var_v0 += 1;
            goto loop_13;
        }
        if (FIELD((FIELD((u8 *)&D_00720AA0, s32, 0x74) + (*var_t5 * 0x58)), u8, 1) == (room & 0xFF)) {
            return (s32)var_v0;
        }
        var_t5 += 6;
        var_t7 += 1;
        goto loop_11;
    }
    var_v0 += 1;
    goto loop_13;
}
#endif
#endif

/* The floors' levels, at most 16. */
void func_006A8970(u8 *out) {
    u32 i;
    MapFloor *f = D_00720AA0.floors;
    MapState *st = &D_00720AA0;

    for (i = 0; i < st->nfloors; i++, f++) {
        *out++ = f->level;
        if (i == 15) {
            break;
        }
    }
}

/* Floor n's scale. */
f32 func_006A89C0(s32 n) {
    s32 i;
    MapFloor *f = D_00720AA0.floors;

    for (i = 0; i < n; i++, f++) {
    }
    return f->scale;
}

s32 func_001AF500(void);

/* The map parts (byte 1 of each) of the floor room is on that belong to this scenario's
   variant of it, for the rooms with such parts. */
#ifndef VERSION_F2
void func_006A7BE0(s32 room, s32 *parts) {
    MapState *st = &D_00720AA0;
    MapFloor *f;
    DrawObjFull *p;
    u8 *q;
    s32 n;
    s32 k;
    s32 cnt;
    u8 id;

    if (D_00720AA0.unk18 == NULL) {
        return;
    }
    if (D_00306590.unk1A == 1 || D_00306590.unk1A == 0x1C || D_00306590.unk1A == 2 ||
        D_00306590.unk1A == 0x29 || D_00306590.unk1A == 0 || D_00306590.unk1A == 0x23) {
        if (func_001AF500() == 1) {
            p = &D_00476DD0[D_0048BF60.unk1D];
        } else {
            p = &D_00476DD0[0];
        }
        f = st->floors;
        n = func_006A8860(room, p->unk38[1]);
        if (n == -1) {
            return;
        }
        f += n;
        q = (u8 *)(f->parts + (s32)D_00306590.mapBuf);
        cnt = f->nparts;
        for (k = 0; k < cnt; k++, q += 6) {
            id = st->rooms[q[0]].id;
            if (id != 0 && D_00306590.unk1C == id) {
                *parts++ = q[1];
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00306620;
s32 F2_func_006B6A80(void);

void func_006A7BE0(s32 room, s32 *parts) {
    DrawObjFull *var_v0;
    s32 *var_s2;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a3;
    u8 temp_a0;
    u8 *temp_s0_2;

    u8 *var_a4;

    var_s2 = parts;
    if ((D_00720AB8 != 0) && (F2_func_006B6A80() == 0)) {
        if (func_001AF500() == 1) {
            var_v0 = &D_00476DD0[D_0048BF60.unk1D];
        } else {
            var_v0 = D_00476DD0;
        }
        temp_s0 = FIELD((u8 *)&D_00720AA0, s32, 0x78);
        temp_v0 = func_006A8860(room & 0xFF, (s16)(s32)var_v0->unk38[1]);
        if (temp_v0 != -1) {
            var_a3 = 0;
            temp_s0_2 = (u8 *)(temp_s0 + (temp_v0 * 0x5C));
            var_a4 = (u8 *)(FIELD(temp_s0_2, s32, 0x44) + D_00306620);
            while (var_a3 < (s32)FIELD(temp_s0_2, u8, 0x42)) {
                temp_a0 = FIELD((FIELD((u8 *)&D_00720AA0, s32, 0x74) + (FIELD(var_a4, u8, 0) * 0x58)), u8, 1);
                if ((temp_a0 != 0) && (D_00306590.unk1C == temp_a0)) {
                    *var_s2 = (s32)FIELD(var_a4, u8, 1);
                    var_s2 = (s32 *)((u8 *)var_s2 + 4);
                }
                var_a3 += 1;
                var_a4 = (u8 *)((u8 *)var_a4 + 6);
            }
        }
    }
}
#endif

/* Opens the map: loads its file (once per room), reads its header, and sets up the floors
   with the one we are on shown. */
s32 func_006A6710(MapView *m);
#ifdef NON_MATCHING   /* the last floor lookup's registers */
s32 func_006A6710(MapView *m) {
    u8 cnt[16];
    u8 *buf;
    MapFloor *r;
    s32 *hdr;
    u8 *q;
    s32 i;
    s32 j;
    s32 f;

    func_003478F0();
    if (D_00306590.unk45 != 1) {
        return 0;
    }
    buf = D_00306590.mapBuf;
    memset(&D_00720AA0, 0, 0xD4);
    if (D_0048BF60.unkAD == 0) {
        if (func_006A6620(buf) == 0) {
            return 0;
        }
        D_0048BF60.unkAD = 1;
    }
    m->file = buf;
    hdr = (s32 *)buf;
    q = m->file + hdr[0];
    m->unk34 = hdr[1];
    m->unk38 = m->file + hdr[2];
    m->nfloors = hdr[3];
    m->unk3C = m->file + hdr[4];
    m->unk40 = hdr[5];
    m->unk42 = hdr[6];
    m->unk44 = m->file + hdr[7];
    func_006A69F0(0, q, D_00306590.mapTbp, m);
    r = D_00720AA0.floors;
    m->nused = 0;
    for (i = 0; i < m->nfloors; r++, i++) {
        if (func_00540A10(r->level) == 1) {
            m->level[i] = r->level;
        } else {
            m->level[i] = 0xFF;
        }
    }
    for (; i < 16; i++) {
        m->level[i] = 0xFF;
    }
    for (i = 0; i < 16; i++) {
        cnt[i] = 0xFF;
        for (j = 0; j < 16; j++) {
            if (m->level[j] == i) {
                cnt[i]++;
            }
        }
    }
    m->nused = 0;
    for (i = 0; i < 16; i++) {
        if (cnt[i] != 0xFF) {
            m->nused++;
        }
    }
    f = func_006A8860(D_00476DD0[D_0048BF60.unk1D].unk1E2, D_00476DD0[D_0048BF60.unk1D].unk38[1]);
    if (f < 0) {
        f = 0;
    }
    m->here = f;
    m->floor = m->here;
    m->nrooms = m->nfloors;
    m->zoom = 1.0f;
    m->scroll[0] = 0;
    m->scroll[1] = 0;
    m->scroll[2] = 0;
    m->scroll[3] = 0;
    func_006A8970(m->unk48);
    m->unk20 = func_006A89C0(m->floor);
    m->unk37 = D_00720AA0.floors[m->floor].level;
    return func_006A5A30();
}
#endif

/* Reloads the map, when there is one. */
#ifndef VERSION_F2
void func_006AB4B0(void) {
    if (D_0023BFB8 != NULL) {
        func_006A6620(D_00306590.mapBuf);
        func_006A6710(D_0023BFB8);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A718;
s32 F2_func_006B5E40(u8 *arg0);

void func_006AB4B0(void) {
    if (D_0023BFB8 != NULL) {
        F2_D_0076A718 = F2_D_0076A708;
        F2_func_006B5E40((u8 *) D_0023BFB8);
    }
}
#endif

/* Loads the item messages (which -1: as the state says). */
void func_006AB4E0(s32 which);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006AB4E0(s32 which) {
    char name[0x100];
    u8 *buf;
    s32 size;

    if (D_0048BF60.unk28 != 0) {
        return;
    }
    if (which == -1) {
        if (FIELD(&D_0048BF60, u8, 0xAC) == 0 && FIELD(&D_0048BF60, u8, 0xAD) == 0) {
            which = 0;
        } else if (FIELD(&D_0048BF60, u8, 0xAC) != 0) {
            which = 0;
        } else {
            which = 1;
        }
        FIELD(&D_0048BF60, u8, 0xAC) = 0;
        FIELD(&D_0048BF60, u8, 0xAD) = 0;
        FIELD(&D_0048BF60, s8, 0xAE) = 0;
    }
    switch (which) {
    case 0:
    case 2:
    case 3:
        FIELD(&D_0048BF60, u8, 0xAD) = 0;
        break;
    case 1:
        FIELD(&D_0048BF60, u8, 0xAC) = 0;
        break;
    }
    if (which == 1) {
        if (D_0023BFB8 != NULL) {
            D_0023BFB4 = func_006A6710(D_0023BFB8);
        }
        FIELD(D_0023BFB8, s16, 0x2C) = 0;
        FIELD(D_0023BFB8, s16, 0x2E) = 0;
        if (D_0023BFB4 == 0) {
            FIELD(&D_0048BF60, u8, 0xAD) = 0;
            return;
        }
        D_0023BFC0 = NULL;
        buf = (u8 *)FIELD(&D_00306590, s32, 0x80);
        D_0023BFC4 = NULL;
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DAB8, D_0070D9B0);
        } else {
            sprintf(name, D_0070DAC8, D_0070D9B0);
        }
        size = func_001CFBB0(name, buf, 1, 0);
        if (size != 0) {
            D_0023BFC0 = buf;
        }
        buf += size;
        if (D_00306590.unk17 == 0) {
            if (D_00306590.unk3D == 0) {
                sprintf(name, D_0070DAE0, D_0070D9B0, D_00306590.unk1A);
            } else {
                sprintf(name, D_0070DAF0, D_0070D9B0, D_00306590.unk1A);
            }
            size = func_001CFBB0(name, buf, 1, 0);
        } else {
            if (D_00306590.unk3D == 0) {
                sprintf(name, D_0070DB08, D_00306590.unk1A);
            } else {
                sprintf(name, D_0070DB18, D_00306590.unk1A);
            }
            size = func_001A96E0(name, buf);
        }
        if (size != 0) {
            D_0023BFC4 = buf;
        }
        buf += size;
        if (func_001CFBB0(D_0070DB30, buf, 1, 0) != 0) {
            D_0023BFD0 = buf;
        }
        FIELD(&D_0048BF60, u8, 0xAD) = 1;
        return;
    }
    if (FIELD(&D_0048BF60, u8, 0xAC) != 0) {
        D_0023BFB4 = func_006A5BA0(which, -1);
        return;
    }
    D_0023BFC0 = NULL;
    buf = (u8 *)FIELD(&D_00306590, s32, 0x80);
    D_0023BFC4 = NULL;
    if (D_00306590.unk3D == 0) {
        sprintf(name, D_0070DAB8, D_0070D9B0);
    } else {
        sprintf(name, D_0070DAC8, D_0070D9B0);
    }
    size = func_001CFBB0(name, buf, 1, 0);
    if (size != 0) {
        D_0023BFC0 = buf;
    }
    buf += size;
    if (D_00306590.unk17 == 0) {
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DAE0, D_0070D9B0, D_00306590.unk1A);
        } else {
            sprintf(name, D_0070DAF0, D_0070D9B0, D_00306590.unk1A);
        }
        size = func_001CFBB0(name, buf, 1, 0);
    } else {
        if (D_00306590.unk3D == 0) {
            sprintf(name, D_0070DB08, D_00306590.unk1A);
        } else {
            sprintf(name, D_0070DB18, D_00306590.unk1A);
        }
        size = func_001A96E0(name, buf);
    }
    if (size != 0) {
        D_0023BFC4 = buf;
    }
    buf += size;
    sprintf(name, D_0070DB58, D_0070D9B0);
    if (func_001CFBB0(name, buf, 1, 0) != 0) {
        D_0023BFD0 = buf;
    }
    D_0023BFB4 = func_006A5BA0(which, -1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */

void func_006AB4E0(s32 which) {
    s32 var_a0;

    s32 var_s0;

    var_s0 = which;
    if (D_0048BF60.unk28 == 0) {
        var_a0 = var_s0;
        if (var_s0 != 1) {
            var_s0 = 0;
            var_a0 = 0;
        }
        func_006A5BA0(var_a0, 0);
        if (var_s0 == 1) {
            FIELD(D_0023BFB8, s16, 0x2C) = 0;
            FIELD(D_0023BFB8, s16, 0x2E) = 0;
        }
    }
}
#endif
#endif

/* A sprite of the files screen (0x24 bytes; func_006A9E20 draws it). */
typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 unk10;          /* 0x10 */
    u32 rgba;           /* 0x14 */
    s8 tex;             /* 0x18: its texture (D_006FF7C0) */
    s8 clut;            /* 0x19: its palette */
    u8 flip;            /* 0x1A */
    u8 unk1B[2];
    u8 unk1D;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 unk1F;           /* 0x1F */
    s32 *unk20;         /* 0x20: per packet */
} FileSprite;

extern FileSprite D_006FF860[4];   /* the files screen's sparks */
extern FileSprite D_006FFB40;
extern u8 D_00720BE4[];
extern u8 D_00723F9E[];
/* A sprite's GIF header (mode 0 the first of a frame: TEST and the rest; 1 only the blend;
   2, 3 also the depth test) and its blend (ALPHA) in p. */
u8 *func_006A9990(u8 *p, s32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        ((u64 *)p)[2] = 0x1000000000000003;
        ((u64 *)p)[3] = 0xE;
        ((u64 *)p)[4] = 0x3000F;
        ((u64 *)p)[5] = 0x47;
        p += 0x30;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        ((u64 *)p)[2] = 0x1000000000000001;
        ((u64 *)p)[3] = 0xE;
        p += 0x20;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        ((u64 *)p)[2] = 0x1000000000000002;
        ((u64 *)p)[3] = 0xE;
        ((u64 *)p)[4] = 0x3400F;
        ((u64 *)p)[5] = 0x47;
        p += 0x30;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        ((u64 *)p)[2] = 0x1000000000000002;
        ((u64 *)p)[3] = 0xE;
        ((u64 *)p)[4] = 0x3000F;
        ((u64 *)p)[5] = 0x47;
        p += 0x30;
        break;
    }
    switch (blend) {
    case 0:
        *(u64 *)p = 0x80000000A1;
        p += 8;
        break;
    case 1:
        *(u64 *)p = 0x8000000068;
        p += 8;
        break;
    case 2:
        *(u64 *)p = 0x58;
        p += 8;
        break;
    case 3:
        *(u64 *)p = 0x44;
        p += 8;
        break;
    case 4:
        *(u64 *)p = 0x54;
        p += 8;
        break;
    case 5:
        *(u64 *)p = 0x54;
        p += 8;
        break;
    }
    *(u64 *)p = 0x42;
    p += 8;
    if (mode == 0) {
        ((u64 *)p)[0] = 0;
        ((u64 *)p)[1] = 8;
        p += 0x10;
    }
    return p;
}
/* Its texture: TEST (c 1) or just the GIF tag, TEX0 (w x h, 8-bit at tbp, palette cbp) and
   TEX1 (d: bilinear). */
u8 *func_006A9BB0(u8 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 c, s32 d);
#ifdef NON_MATCHING   /* the loops' compares go to t3 (the original's at) */
u8 *func_006A9BB0(u8 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 c, s32 d) {
    s32 tw = 0;
    s32 th = 0;
    s32 t;

    if (w > 0x200) {
        tw = 10;
    } else {
        t = w;
        for (;;) {
            if ((t >>= 1) < 2) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        if ((h >>= 1) < 2) {
            break;
        }
        th++;
    }
    if (c == 1) {
        ((u64 *)p)[0] = 0x1000000000000003;
        ((u64 *)p)[1] = 0xE;
        ((u64 *)p)[2] = 0;
        ((u64 *)p)[3] = 0x3F;
        p += 0x20;
    } else {
        ((u64 *)p)[0] = 0x1000000000000002;
        ((u64 *)p)[1] = 0xE;
        p += 0x10;
    }
    ((u64 *)p)[0] = (s64)cbp << 37 | ((s64)(th + 1) << 30 | ((s64)tw << 26 | ((s64)tbp | (s64)(w / 64) << 14 | 0x1400000)) | (u64)4 << 32) | (u64)0x20000000 << 32;
    ((u64 *)p)[1] = 6;
    ((u64 *)p)[2] = (s64)d << 5 | (s64)d << 6;
    ((u64 *)p)[3] = 0x14;
    return p + 0x20;
}
#endif

/* The sprite's rectangle as SPRITE vertices: r x0, y0, x1, y1, u0, v0, u1, v1, z, colour; q
   (when set) gets where its first UV lives. */
u8 *func_006A9D10(u8 *p, s32 *r, u64 **q) {
    ((u64 *)p)[0] = 0x6400000000008001;
    ((u64 *)p)[1] = 0x535310;
    ((u64 *)p)[2] = 0x156;
    ((u64 *)p)[3] = (u32)r[9];
    if (q != NULL) {
        *q = (u64 *)(p + 0x20);
    }
    ((u64 *)p)[4] = (s64)(r[4] + 8) | (s64)(r[5] + 8) << 16;
    ((u64 *)p)[5] = (u64)(u32)r[8] << 32 | ((s64)r[0] | (s64)r[1] << 16);
    ((u64 *)p)[6] = (s64)(r[6] + 8) | (s64)(r[7] + 8) << 16;
    ((u64 *)p)[7] = (u64)(u32)r[8] << 32 | ((s64)r[2] | (s64)r[3] << 16);
    return p + 0x40;
}

/* The GIF tag of n quadwords at p. */
void func_006A9DF0(u8 *p, u32 n) {
    ((u32 *)p)[0] = n | 0x10000000;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = n | 0x51000000;
}

/* Draws a files screen sprite into the current packet: the blend when it changed, its texture,
   its rectangle (x scaled to the screen's width, centred in the GS's 4096). */
void func_006A9E20(FileSprite *s);
#ifdef NON_MATCHING   /* the original keeps everything in t registers across its leaf callees */
void func_006A9E20(FileSprite *s) {
    FileBg *bg = D_0023BFD4;
    FileBgPart *e = &D_006FF7C0[s->tex];
    s32 tbp = bg->tbp + e->tbp;
    s32 cbp = bg->tbp2 + s->clut;
    u8 *p = bg->unk34;
    u8 *head;
    u8 *q;
    s32 r[10];
    s32 mode;
    s32 t;
    f32 k;
    s32 *pq;

    if (bg->unk84 == 0) {
        bg->last1E = s->blend;
        bg->last1F = 0;
        head = func_006A9990(p, s->blend, 0);
        q = func_006A9BB0(head + 0x10, tbp, cbp, e->w, e->h, s->unk1D, 0);
    } else {
        if (bg->last1F == s->unk1F) {
            mode = 1;
        } else if (s->unk1F != 0) {
            mode = 2;
        } else {
            mode = 3;
        }
        bg->last1E = s->blend;
        bg->last1F = s->unk1F;
        head = func_006A9990(p, s->blend, mode);
        q = func_006A9BB0(head + 0x10, tbp, cbp, e->w, e->h, s->unk1D, 1);
    }
    k = (f32)D_00281DB0.width / 640.0f;
    r[0] = (0x1000 - D_00281DB0.width) / 2 * 16 + (s32)(16.0f * (s->x * k));
    r[1] = ((0x1000 - D_00281DB0.dispHeight) / 2 + s->y) * 16;
    r[2] = r[0] + (s32)(16.0f * (s->w * k));
    r[3] = r[1] + s->h * 16;
    r[4] = s->u * 16;
    r[5] = s->v * 16;
    r[6] = r[4] + (s->tw - 1) * 16;
    r[7] = r[5] + s->th * 16;
    r[8] = s->unk10;
    r[9] = s->rgba;
    if (s->flip) {
        t = r[4];
        r[4] = r[6];
        r[6] = t;
    }
    pq = s->unk20;
    if (pq != NULL) {
        pq += bg->unk30;
    }
    q = func_006A9D10(q, r, (u64 **)pq);
    func_006A9DF0(head, (u32)(q - (head + 0x10)) >> 4);
    bg->unk34 = q;
    bg->unk84++;
}
#endif

/* The marked frame's texture rectangle in the packet: 512 x 512 from (0, frameV); q its first
   UV. */
void func_006A8A00(FileBg *bg, u64 *q) {
    s32 v0 = bg->frameV;
    s32 v1 = v0 + 0x200;
    s32 u0 = 0;
    s32 u1 = 0x200;

    if (D_00281DB0.field == 0) {
        u0 >>= 1;
        u1 >>= 1;
    }
    q[0] = (s64)v0 | (s64)u0 << 16;
    q[2] = (s64)v1 | (s64)u1 << 16;
}

extern FileSprite D_006FF8F0[7];
extern FileSprite D_006FF9F0;   /* a player's panel */
extern FileSprite D_006FFA14;
extern FileSprite D_006FFA38;   /* the frame round the item the cursor is on */
extern FileSprite D_006FFA5C;   /* an action */
extern FileSprite D_006FFA80;   /* the one the cursor is on */
extern FileSprite D_006FFAEC;
extern FileSprite D_006FFB10;
extern u32 D_006FF840[4];       /* by condition: the status line's colour */
extern u32 D_006FF850[4];       /* its beat's */
extern s16 D_006FEBB0[][2];     /* the panels' places */
extern s16 D_006FF150[][2];     /* by panel: its two columns' x */
extern s16 D_0023B210[];        /* the rows' y */
extern s16 D_0023B218[2];       /* the special slot's place */
extern u8 *D_006FE520[];        /* the action lists (0xFF ends) */
extern s16 D_006FED50[][2];     /* the actions' places */
extern u8 D_0048BF7D[];

/* The menu's three tabs, the page's framed. */
void func_006AA100(void);
#ifdef NON_MATCHING   /* keeps bg and &s.y in t9/t8 across func_006A9E20 (a leaf: needs it matching) */
void func_006AA100(void) {
    extern FileSprite D_006FFAA4;
    extern FileSprite D_006FFAC8;   /* the frame */
    extern s16 D_0023B208[3];       /* their x */
    extern u8 D_00723F9E[];         /* the page */
    FileBg *bg = D_0023BFD4;
    FileSprite s;
    s32 i;

    s = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        s.x = D_0023B208[i] + 7;
        s.y = 0x1C;
        func_006A9E20(&s);
    }
    s = D_006FFAC8;
    s.unk20 = (s32 *)bg->unk58;
    s.x = D_0023B208[D_00723F9E[0]] + 7;
    s.y = 0x1C;
    func_006A9E20(&s);
    func_006A8A00(bg, bg->unk58[bg->unk30]);
}
#endif

/* The frame's texture scrolls. */
void func_006A8A60(FileBg *bg) {
    bg->frameV += 0x10;
    if (bg->frameV > 0x200) {
        bg->frameV -= 0x200;
    }
}

/* The item page's backdrop: our status line with its beat, the players' panels, the frame of the
   item the cursor is on, the action list. */
void func_006AA210(s32 a);
#ifdef NON_MATCHING   /* keeps pointers in t8/t9 across func_006A9E20 (a leaf: needs it matching) */
void func_006AA210(s32 a) {
    FileBg *bg = D_0023BFD4;
    s16 cond = IM.cond[D_0048BF7D[0]];
    FileSprite s;
    FileSprite *src;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    u32 *col;
    u8 who;
    u8 idx;
    u8 *l;

    if (cond >= 4) {
        return;
    }
    bg->beat += 0x18;
    if (bg->beat >= 0x280) {
        bg->beat = -0x30;
    }
    for (i = 0, src = D_006FF8F0; i < 7; i++, src++) {
        s = *src;
        if (i == 1) {
            s.v = cond * 64;
        }
        if (i == 2) {
            col = (u32 *)(bg->clut + 0x3C4);
            for (j = 1; j < 16; j++) {
                *col = (*col & 0xFF000000) | (D_006FF850[cond] & 0xFFFFFF);
                col++;
            }
            s.x = bg->beat;
        }
        if (i >= 4) {
            s.rgba = D_006FF840[cond];
        }
        func_006A9E20(&s);
    }
    s = D_006FF9F0;
    s.x += D_006FEBB0[0][0];
    s.y += D_006FEBB0[0][1];
    s.rgba = IM.extraPage == 1 ? 0x19003000 : 0x19300000;
    func_006A9E20(&s);
    for (i = 1; i < 4; i++) {
        who = MW->shown[i];
        if (who == 0xFF) {
            continue;
        }
        s = D_006FF9F0;
        s.x += D_006FEBB0[i][0];
        s.y += D_006FEBB0[i][1];
        if (MW->slots[who] == 8 && IM.dropped[who] == 1) {
            s.h *= 2;
        }
        s.rgba = 0x19300000;
        func_006A9E20(&s);
        if (who != D_0048BF7D[0] && IM.dropped[who] == 0 && D_00476DD0[who].unkB98 == 6) {
            s.y += 0x62;
            s.rgba = 0x19003000;
            func_006A9E20(&s);
        }
    }
    if (IM.extraPage == 0) {
        func_006A9E20(&D_006FFA14);
    }
    for (i = 0; i < 4; i++) {
        if (MW->shown[i] == MW->player) {
            break;
        }
    }
    if (IM.cur2Shown || IM.curShown || IM.where == 1) {
        idx = IM.cur2Shown ? IM.cur2.idx : IM.cur.idx;
        if ((IM.where == 1 && !IM.cur2Shown) ||
            (idx == 4 && (IM.cur2Shown || MW->player == D_0048BF7D[0]))) {
            x = D_0023B218[0];
            y = D_0023B218[1];
        } else {
            x = D_006FF150[i][idx % 2];
            y = D_0023B210[idx / 2];
        }
        s = D_006FFA38;
        s.x = x;
        s.y = y;
        s.unk20 = (s32 *)bg->unk58;
        func_006A9E20(&s);
        func_006A8A00(bg, bg->unk58[bg->unk30]);
    }
    if (IM.listShown) {
        l = D_006FE520[IM.list];
        if (l != NULL) {
            for (i = 0; *l != 0xFF; l++, i++) {
                s = D_006FFA5C;
                s.x = x = D_006FED50[i][0] + 7;
                s.y = y = D_006FED50[i][1] + 3;
                func_006A9E20(&s);
                if (IM.choice == i) {
                    s = D_006FFA80;
                    s.unk20 = (s32 *)bg->unk58;
                    s.x = x;
                    s.y = y;
                    func_006A9E20(&s);
                    func_006A8A00(bg, bg->unk58[bg->unk30]);
                }
            }
        }
    }
    func_006A9E20(&D_006FFAEC);
    func_006A9E20(&D_006FFB10);
}
#endif
s32 func_0018C9A0(u32 entry, DmaQueue *q);

/* Spark i bounces off the edges of its box (522-580 across, 334-392 down). */
void func_006AAA50(s32 i);
#ifdef NON_MATCHING   /* the row offset is recomputed in ours after each store */
void func_006AAA50(s32 i) {
    FileBg *bg = D_0023BFD4;

    if (bg->pos[i][0] <= 522) {
        bg->pos[i][0] = 522;
        bg->vel[i][0] *= -1.0f;
    }
    if (bg->pos[i][1] <= 334.0f) {
        bg->pos[i][1] = 334.0f;
        bg->vel[i][1] *= -1.0f;
    }
    if (!(bg->pos[i][0] < 580.0f)) {
        bg->pos[i][0] = 580.0f;
        bg->vel[i][0] *= -1.0f;
    }
    if (!(bg->pos[i][1] < 392.0f)) {
        bg->pos[i][1] = 392.0f;
        bg->vel[i][1] *= -1.0f;
    }
}
#endif

/* The files screen's sparks each frame (unless the virus is held back): every 16 frames each
   turns by 1/16 (the way unk56C says) and drifts along it; every 64 it picks a new speed and way
   at random. */
#ifdef NON_MATCHING   /* the angle's mask (the original's ori+and on a reloaded word) and temporaries */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_006AAB60(void) {
    s32 i;
    FileBg *bg = D_0023BFD4;
    f32 c;

    if (bg == NULL) {
        return;
    }
    if (D_00476DD0[D_0048BF60.unk1D].unkBB6 != 0 || D_00476DD0[D_0048BF60.unk1D].unkBB8 != 0 ||
        D_00476DD0[D_0048BF60.unk1D].unkBBA != 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        bg->unk42C[i] = (bg->unk42C[i] + 1) & 0x3F;
        bg->unk4AC[i] = (bg->unk4AC[i] + 1) & 0xF;
        if (bg->unk4AC[i] == 0) {
            if (bg->unk56C[i] != 0) {
                bg->ang[i] = (bg->ang[i] + 0x1000) & 0xFFFF;
            } else {
                bg->ang[i] = (bg->ang[i] - 0x1000) & 0xFFFF;
            }
            c = func_00191B60(D_00239D30 * (bg->ang[i] & 0xFFFF) / 65536.0f);
            bg->step[i][0] = c * bg->vel[i][0];
            bg->step[i][1] = c * bg->vel[i][1];
        }
        if (bg->unk42C[i] == 0) {
            bg->unk56C[i] = (s32)(func_001ADEF0(1) & 0xFFFF) % 2;
            bg->vel[i][0] = 0.5f * func_00191B60(D_00239D30 * (s32)(func_001ADEF0(1) & 0xFFFF) / 65536.0f);
            bg->vel[i][1] = 0.5f * func_00191B70(D_00239D30 * (s32)(func_001ADEF0(1) & 0xFFFF) / 65536.0f);
        }
        bg->pos[i][0] += bg->step[i][0];
        bg->pos[i][1] += bg->step[i][1];
        func_006AAA50(i);
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006AAB60(void) {
    f32 temp_f0;
    f32 var_f2;
    s32 *var_a1;
    s32 temp_a0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s8 var_a0;
    u8 *temp_a0_2;
    u8 *temp_s0;
    u8 *temp_v1;
    u8 *temp_v1_2;

    u8 *var_v1_3;

    temp_s1 = (s32)D_0023BFD4;
    if ((temp_s1 != 0) && (temp_a0 = D_0048BF60.unk1D * 0x1100, (FIELD(((u8 *)&D_00476DD0->unkBB6 + temp_a0), u16, 0) == 0)) && (FIELD(((u8 *)&D_00476DD0->unkBB8 + temp_a0), u16, 0) == 0)) {
        var_s2 = 0;
        if (FIELD(((u8 *)&D_00476DD0->unkBBE + temp_a0), u16, 0) != 0) {
            return;
        }
        var_v1 = 0 * 4;
        do {
            temp_a0_2 = (u8 *)(temp_s1 + var_v1);
            FIELD(temp_a0_2, s32, 0x42C) = (s32)((FIELD(temp_a0_2, s32, 0x42C) + 1) & 0x3F);
            FIELD(temp_a0_2, s32, 0x4AC) = (s32)((FIELD(temp_a0_2, s32, 0x4AC) + 1) & 0xF);
            if (FIELD(temp_a0_2, s32, 0x4AC) == 0) {
                if (FIELD((temp_s1 + var_s2), u8, 0x56C) != 0) {
                    var_a1 = (s32 *)((u8 *)temp_a0_2 + 0xAC);
                    var_v0 = (FIELD(temp_a0_2, s32, 0xAC) + 0x1000) & 0xFFFF;
                } else {
                    var_a1 = (s32 *)((u8 *)temp_a0_2 + 0xAC);
                    var_v0 = (FIELD(temp_a0_2, s32, 0xAC) - 0x1000) & 0xFFFF;
                }
                FIELD(temp_a0_2, s32, 0xAC) = var_v0;
                temp_v0 = *var_a1 & 0xFFFF;
                if (temp_v0 >= 0) {
                    var_f2 = (f32)temp_v0;
                } else {
                    var_f2 = 2.0f * (f32)(((u32)temp_v0 >> 1) | (temp_v0 & 1));
                }
                temp_f0 = func_00191B60((D_00239D30 * var_f2) / 65536.0f);
                temp_v1 = (u8 *)(temp_s1 + (var_s2 * 8));
                FIELD(temp_v1, f32, 0x22C) = (f32)(temp_f0 * FIELD(temp_v1, f32, 0x12C));
                FIELD(temp_v1, f32, 0x230) = (f32)(temp_f0 * FIELD(temp_v1, f32, 0x130));
            }
            var_v1_2 = var_s2 * 8;
            if (FIELD(temp_a0_2, s32, 0x42C) == 0) {
                temp_v0_2 = func_001ADEF0(1) & 0xFFFF;
                var_a0 = temp_v0_2 & 1;
                if (temp_v0_2 < 0) {
                    var_v1_3 = (u8 *)(temp_s1 + var_s2);
                    if (var_a0 != 0) {
                        var_a0 -= 2;
                        goto block_19;
                    }
                } else {
block_19:
                    var_v1_3 = (u8 *)(temp_s1 + var_s2);
                }
                FIELD(var_v1_3, s8, 0x56C) = var_a0;
                temp_s0 = (u8 *)(temp_s1 + (var_s2 * 8));
                FIELD(temp_s0, f32, 0x12C) = (f32)(0.5f * func_00191B60((D_00239D30 * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f));
                FIELD(temp_s0, f32, 0x130) = (f32)(0.5f * func_00191B70((D_00239D30 * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f));
                var_v1_2 = var_s2 * 8;
            }
            temp_v1_2 = (u8 *)(temp_s1 + var_v1_2);
            FIELD(temp_v1_2, f32, 0x32C) += FIELD(temp_v1_2, f32, 0x22C);
            FIELD(temp_v1_2, f32, 0x330) += FIELD(temp_v1_2, f32, 0x230);
            func_006AAA50(var_s2);
            var_s2 += 1;
            var_v1 = var_s2 * 4;
        } while (var_s2 < 0x20);
    }
}
#endif
#endif

extern FileSprite D_006FFB70[4];
extern u32 D_006FFC10[];        /* by character */
void func_006AAB60(void);

/* The files screen's own sprites (when it is loaded and we aren't 0x1000): the second in our
   character's colour, the third once at each spark. */
void func_006AAE20(void);
#ifdef NON_MATCHING   /* keeps &s.y and &s.rgba in t8/t9 across func_006A9E20 (a leaf: needs it in C earlier in the file) */
void func_006AAE20(void) {
    FileBg *bg = D_0023BFD4;
    FileSprite s;
    FileSprite *src;
    s32 i;
    s32 j;

    if (D_0048BF60.unkAE == 0) {
        return;
    }
    if (D_00476DD0[D_0048BF60.unk1D].unkBA4 & 0x1000) {
        return;
    }
    func_006AAB60();
    for (i = 0, src = D_006FFB70; i < 4; i++, src++) {
        switch (i) {
        case 1:
            s = *src;
            s.rgba = D_006FFC10[bg->unk590];
            func_006A9E20(&s);
            break;
        case 2:
            s = *src;
            for (j = 0; j < bg->unk58C; j++) {
                s.x = bg->pos[j][0];
                s.y = bg->pos[j][1];
                func_006A9E20(&s);
            }
            break;
        default:
            func_006A9E20(src);
            break;
        }
    }
}
#endif

/* The files screen's background each frame (a = 1: only its sparks' part, once open): scrolls
   (2 a frame over 0x800, halved in field mode), its sparks, the screen's own parts in mode 1, and
   the packet sent; then the other packet. */
void func_006A8A90(s32 a) {
    FileBg *bg = D_0023BFD4;
    s32 i;
    FileSprite *sp;
    u64 *q;
    s32 y0;
    s32 y1;
    u32 *p;

    if (bg == NULL) {
        return;
    }
    if (D_00306590.unk45 != 1) {
        D_00720AA0.unk0 = 0;
    } else {
        if (D_00720AA0.unk0 != 0 && a == 1) {
            return;
        }
        if (a == 1) {
            func_006AAE20();
        } else {
            bg->unk68[0] -= 2;
            if (bg->unk68[0] < 0) {
                bg->unk68[0] += 0x800;
            }
            for (i = 0, sp = D_006FF860; i < 4; i++, sp++) {
                func_006A9E20(sp);
            }
            q = bg->unk50[bg->unk30];
            if (q != NULL) {
                y0 = bg->unk68[0];
                y1 = y0 + 0x1800;
                if (D_00281DB0.field == 0) {
                    y0 >>= 1;
                    y1 >>= 1;
                }
                q[0] = (s64)y0 << 16;
                q[2] = ((s64)y1 << 16) | 0x1800;
            }
            if (D_00720BE4[0] == 1) {
                switch (D_00723F9E[0]) {
                case 0:
                    func_006AA210(a);
                    func_006AAE20();
                    break;
                case 1:
                case 2:
                    break;
                }
                func_006AA100();
                func_006A8A60(bg);
            }
        }
        if (bg->unk84 != 0) {
            func_006A9E20(&D_006FFB40);
            p = (u32 *)bg->unk34;
            p[0] = 0xF0000000;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            func_0018C9A0((u32)bg->pkt[bg->unk30] & 0x0FFFFFFF, &D_00281AF0);
        }
    }
    bg->unk30 ^= 1;
    bg->unk34 = bg->pktEnd[bg->unk30];
    bg->unk84 = 0;
}

void func_001AE9C0(s32 id, s32 on);
/* Sends the map's packet (when the map is shown and has entries) and flips to the other. */
void func_006A8C90(void) {
    MapState *st = &D_00720AA0;
    u32 *p;

    if (D_00306590.unk45 != 1) {
        D_00720AA0.unk0 = 0;
    } else if (st->unk0 != 0 && st->unk48 != 0) {
        func_001AE9C0(0x63, 0x10000);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x6C, 0);
        p = (u32 *)st->unk34;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        func_0018C9A0((u32)st->pkt[st->unk30] & 0x0FFFFFFF, &D_00281AF0);
        func_001AE9C0(0x6C, 1);
    }
    st->unk30 ^= 1;
    st->unk34 = st->pktEnd[st->unk30];
    st->unk4C = st->unk48;
    st->unk48 = 0;
}

extern MapSprite D_006FEDEC;    /* the virus gauge's frame */
extern char D_0070DE08[];       /* the percentage's format */
extern u8 D_00723F95[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
void func_001AE9C0(s32 id, s32 on);
void func_001AE430(s32 a, s32 b);
s32 func_001D04D0(s32 id);
double func_001115F8(f32 x);
f32 func_00636540();
extern MapTile D_006FE570[];
void func_0019CD60(s32 n, s32 *h);
s32 func_001AAB10(MapSprite2D *s);
s32 func_001AAE10(MapRect2D *r);

/* Draws n map screen sprites in colour c: a tile of its textures (mirrored with unk3), or with
   unk2 a plain rectangle. */
void func_006B9650(MapSprite *s, s32 n, s32 c);
#ifdef NON_MATCHING   /* the loop index and the colour swap registers; the colour's store goes through a pointer in the original */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_006B9650(MapSprite *s, s32 n, s32 c) {
    MapSprite2D sp;
    MapRect2D r;
    s32 h;
    s32 i;
    MapSprite2D *p;
    MapTile *t;
    s16 *py0 = &r.y0;
    s16 *px1 = &r.x1;
    s16 *py1 = &r.y1;

    for (i = 0; i < n; i++, s++) {
        if (s->unk2 == 0) {
            t = &D_006FE570[s->id];
            h = D_00720BE0.tex[t->tex];
            p = &sp;
            if (h == 0) {
                continue;
            }
            func_001AE430(4, 5);
            func_001AE9C0(0x63, 0x10000);
            func_001AE9C0(0x6C, 0);
            func_0019CD60(1, &h);
            func_001AE9C0(4, h);
            p->x = s->x;
            p->y = s->y;
            p->w = s->w;
            p->h = s->h;
            p->color = c;
            if (s->unk3 != 0) {
                p->u0 = t->u + t->w - 1;
                p->u1 = t->u;
                p->v0 = t->v;
                p->v1 = t->v + t->h - 1;
            } else {
                p->u0 = t->u;
                p->u1 = t->u + t->w - 1;
                p->v0 = t->v;
                p->v1 = t->v + t->h - 1;
            }
            func_001AAB10(p);
        } else {
            r.x0 = s->x;
            *py0 = s->y;
            *px1 = r.x0 + s->w;
            *py1 = *py0 + s->h;
            r.color = c;
            func_001AAE10(&r);
        }
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006B9650(MapSprite *s, s32 n, s32 c) {
    u8 frame[0xD0];
    MapSprite *var_s5;
    MapTile *temp_s1;
    s16 var_v0;
    s32 temp_v0;

    s32 var_s0;

    var_s5 = s;
    var_s0 = 0;
    while (var_s0 < n) {
        if (var_s5->unk2 == 0) {
            temp_s1 = &D_006FE570[var_s5->id];
            temp_v0 = D_00720BE0.tex[temp_s1->tex];
            FIELD(frame, s32, 0xCC) = temp_v0;
            if (temp_v0 != 0) {
                func_001AE430(4, 5);
                func_001AE9C0(0x63, 0);
                func_001AE9C0(0x6C, 0);
                func_0019CD60(1, (s32 *)(frame + 0xCC));
                func_001AE9C0(4, (u32)FIELD(frame, s32, 0xCC));
                FIELD((frame + 0xA0), s16, 0) = (s16)var_s5->x;
                FIELD((frame + 0xA0), s16, 2) = (s16)var_s5->y;
                FIELD((frame + 0xA0), s16, 4) = (s16)var_s5->w;
                FIELD((frame + 0xA0), s16, 6) = (s16)var_s5->h;
                FIELD((frame + 0xA0), s32, 8) = c;
                if (var_s5->unk3 != 0) {
                    FIELD((frame + 0xA0), s16, 0xC) = (s16)((temp_s1->u + temp_s1->w) - 1);
                    FIELD((frame + 0xA0), s16, 0x10) = (s16)temp_s1->u;
                    FIELD((frame + 0xA0), s16, 0xE) = (s16)temp_s1->v;
                    var_v0 = (temp_s1->v + temp_s1->h) - 1;
                } else {
                    FIELD((frame + 0xA0), s16, 0xC) = (s16)temp_s1->u;
                    FIELD((frame + 0xA0), s16, 0x10) = (s16)((temp_s1->u + temp_s1->w) - 1);
                    FIELD((frame + 0xA0), s16, 0xE) = (s16)temp_s1->v;
                    var_v0 = (temp_s1->v + temp_s1->h) - 1;
                }
                FIELD((frame + 0xA0), s16, 0x12) = var_v0;
                func_001AAB10((MapSprite2D *)(frame + 0xA0));
            }
        } else {
            FIELD(frame, s16, 0xC0) = var_s5->x;
            FIELD(frame, s16, 0xC2) = var_s5->y;
            FIELD(frame, s16, 0xC4) = var_s5->x + var_s5->w;
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + var_s5->h;
            FIELD(frame, s32, 0xC8) = c;
            func_001AAE10((MapRect2D *)(frame + 0xC0));
        }
        var_s0 += 1;
        var_s5 = (MapSprite *)((u8 *)var_s5 + 0xC);
    }
    func_001AE9C0(0x63, 0x10000);
}
#endif
#endif
s32 strlen(const char *s);

/* The map screen's virus gauge (per frame while the map is open for it): unless paused or we
   are 0x1000, its frame and the percentage in digits (smaller after the point), right-aligned
   at 0x214 for six characters, then the % sign. */
void func_006B7020(void);
#ifdef NON_MATCHING   /* register allocation of the digit loop */
void func_006B7020(void) {
    char buf[32];
    MapSprite sp;
    s32 n;
    s32 i;
    s16 *ph;
    s16 *py;
    s32 x;
    s32 dot;
    s16 *px;
    s16 *pw;
    s32 d;

    if (D_0048BF60.unkC4 == 0 && !(D_00476DD0[D_0048BF60.unk1D].unkBA4 & 0x1000)) {
        func_001AE9C0(0x6C, 1);
        if (D_00723F95[0] == 0) {
            func_006A8A90(1);
        }
        func_001AE9C0(0x6C, 0);
        func_001AE430(4, 5);
        D_00723EB4[0] = func_001D04D0(0x2600);
        D_00723EB8[0] = func_001D04D0(0x2601);
        D_00723EBC[0] = func_001D04D0(0x2602);
        D_00723EC0[0] = func_001D04D0(0x2603);
        if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
            return;
        }
        func_006B9650(&D_006FEDEC, 1, -1);
        sprintf(buf, D_0070DE08, func_001115F8(func_00636540()));
        n = strlen(buf);
        x = 0x214;
        if (6 - n > 0) {
            x += (6 - n) * 14;
        }
        sp.unk2 = 0;
        dot = 0;
        sp.unk3 = 0;
        px = &sp.x;
        pw = &sp.w;
        ph = &sp.h;
        py = &sp.y;
        for (i = 0; i < n; i++) {
            if (buf[i] == '.') {
                d = 10;
                dot = 1;
            } else {
                d = buf[i] - '0';
            }
            sp.id = d + 0x26;
            *px = x;
            if (!dot) {
                *pw = 14;
                *ph = 24;
                *py = 0x190;
            } else {
                *pw = 10;
                *ph = 16;
                *py = 0x198;
            }
            func_006B9650(&sp, 1, -1);
            if (!dot) {
                x += 14;
            } else {
                x += 10;
            }
        }
        sp.id = 0x31;
        *px = x;
        func_006B9650(&sp, 1, -1);
        func_001AE9C0(0x6C, 1);
    }
}
#endif

/* The map screen. */
void func_001AECB0(void (*fn)(void));

void func_006AC8A0(void) {
    func_001AECB0(func_006B7020);
    D_0048BF60.unkB0 = 0;
    D_0048BF60.unkB1 = 0;
}


extern s8 D_00723F94;
void *memset(void *p, s32 c, u32 n);
void func_0064E360(void *p, s32 a, u8 b);
void func_006B9910(void);
void func_001B6EB0(void);
void func_006B9450(void);

/* Stops the menu screens' per-frame drawing. */
void func_006B9610(void) {
    if (D_00723F95[0] == 1) {
        D_00723F95[0] = 0;
        func_001AECB0(func_006B9450);
    }
}
/* Shows the map module's picture (a), only once it has an image. */
void func_006A5A10(s32 a) {
    if (D_00720AA0.unk18 == NULL) {
        a = 0;
    }
    D_00720AA0.unk0 = a;
}

/* Whether the map screen is up (with 0x63 on; open 2 only when unk1E is set). */
s32 func_006AC490(void);
#ifdef NON_MATCHING   /* the compiler folds the last two returns into set-if-not-zero */
s32 func_006AC490(void) {
    u8 open;

    if ((u8)D_0048BF60.unk63 == 0) {
        return 0;
    }
    open = D_00720BE0.open;
    if (open == 0) {
        return 0;
    }
    if (open == 2) {
        if (D_0048BF60.unk1E[0] != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
#endif

/* Closes the map screen. */
void func_006AE930(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006AE930(void) {
    u8 *p = (u8 *)&D_00476DD0[D_0048BF60.unk1D];

    FIELD(p, u32, 0xBA0) &= ~GAME(0x8000, 0x40000000);
    switch (D_00720BE0.open) {
    case 0:
        return;
    case 1:
        if (D_0023BFBC[0x310D] != 0) {
            func_0064E360(p, 2, p[0xC7A]);
        }
        D_00723F94 = 0;
        func_006B9910();
        func_001B6EB0();
        FIELD(&D_0048BF60, s8, 0xB0) = 0;
        break;
    case 2:
        func_001B6EB0();
        break;
    }
    D_00720BE0.open = 0;
    func_006B9610();
    FIELD(&D_0048BF60, s8, 0x1E) = 0;
    func_006A5A10(0);
    func_006AC8A0();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006AE930(void) {
    s32 *temp_a2;

    s32 temp_a3;

    temp_a3 = D_0048BF60.unk1D * 0x1100;
    temp_a2 = (s32 *)((u8 *)&D_00476DD0->unkBA4 + temp_a3);
    *temp_a2 &= 0xBFFFFFFF;
    switch (*D_00720BE4) {
    case 0:
        break;
    case 1:
        if (FIELD(D_0023BFBC, u8, 0x310D) != 0) {
            func_0064E360(&D_00476DD0[D_0048BF60.unk1D], 2, FIELD(((u8 *)&D_00476DD0->unkC7A + temp_a3), u8, 0));
        }
        D_00723F94 = 0;
        func_006B9910();
        func_001B6EB0();
        D_0048BF60.unkB0 = 0;
    default:
        D_00720BE0.open = 0;
        func_006B9610();
        D_0048BF60.unk1E[0] = 0;
        func_006A5A10(0);
        func_006AC8A0();
        break;
    case 2:
        if (F2_func_006B6A80() == 0) {
            func_001B6EB0();
        }
        D_00720BE0.open = 0;
        func_006B9610();
        D_0048BF60.unk1E[0] = 0;
        func_006A5A10(0);
        func_006AC8A0();
        break;
    }
}
#endif
#endif

extern u8 D_00389740[0x10];
extern u8 D_00723F9E[];

/* Each frame: the virus gauge opens the map at 95% and at the marks of D_006FFCB0 (when nothing
   holds the virus back), and closes it again below 95% once its time is up. */
void func_006AA980(void);
void func_001AEC40(void (*fn)(void));
void func_001B6E80(s32 id, s32 bank);
extern u8 D_00720BE4[];

/* The virus gauge opens the map (for 300 frames), with a warning sound unless we're down. */
void func_006AC7D0(void) {
    GameState *g = &D_0048BF60;

    if (D_00306590.unk10[2] == 0 && g->unkBD == 0 && D_00720BE4[0] == 0) {
        func_006AB4E0(0);
        if (g->unkB0 != 0) {
            g->unkB2 = 300;
        } else {
            g->unkB0 = 1;
            g->unkB1 = 1;
            g->unkB2 = 300;
            if (!(D_00476DD0[g->unk1D].unkBA0 & 8)) {
                func_001B6E80(9, 0);
            }
        }
        func_006AA980();
        func_001AEC40(func_006B7020);
    }
}
extern f32 D_006FFCB0[12];
extern DrawObjFull D_00476DD0[];

void func_006AC8D0(u8 mode) {
    GameState *g = &D_0048BF60;
    f32 v = func_00636540();
    s16 pct = v;
    s32 i;
    u32 t;

    if (D_0048BF60.unkBD != 0) {
        func_006AC8A0();
        return;
    }
    t = 10.0f * v;
    switch (g->unkB1) {
    case 0:
        if (!(v < 95.0f)) {
            func_006AC7D0();
            return;
        }
        for (i = 0; i < 12; i++) {
            if (t == (u32)(10.0f * D_006FFCB0[i])) {
                if (D_00476DD0[D_0048BF60.unk1D].unkBB6 != 0 ||
                    D_00476DD0[D_0048BF60.unk1D].unkBB8 != 0 ||
                    D_00476DD0[D_0048BF60.unk1D].unkBBA != 0) {
                    return;
                }
                func_006AC7D0();
                return;
            }
        }
        break;
    case 1:
        func_006AA8A0();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            g->unkB2--;
            if (g->unkB2 <= 0) {
                func_006AC8A0();
            }
        }
        break;
    case 2:
        func_006AA8A0();
        if (D_00720BE0.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (D_00720BE0.open != 1 && pct < 0x5F) {
            if (--g->unkB2 <= 0) {
                goto close;
            }
        }
        break;
    }
    return;
close:
    func_001AECB0(func_006B7020);
    g->unkB0 = 0;
    g->unkB1 = 0;
}

/* The map screen's controls this frame: the menu pad's, with the two buttons the button setting
   (D_00306590.unk2C) swaps swapped. */
#include "ctrl.h"
extern Ctrl D_003063E0;
extern s32 D_006FFC90[][2];      /* per button setting: the two buttons swapped */
extern s32 D_006FFC94[][2];
extern s32 D_0048C020[];

void func_006AC230(void) {
    Ctrl *c;
    MapScreen *m;
    u32 b;
    s32 x;
    s32 y;
    u32 r;

    b = D_003063E0.cur;
    m = &D_00720BE0;
    c = &D_003063E0;
    x = D_006FFC90[D_00306590.unk2C][0];
    y = D_006FFC94[D_00306590.unk2C][0];
    r = 0;

    if (x != 0 || y != 0) {
        if (b & x) {
            r |= y;
        }
        if (b & y) {
            r |= x;
        }
        b = r | (b & ~(x | y));
    }
    m->pad = D_0048C020[0];
    m->held = b;
    m->repeat = c->repeat;
    m->rx = c->rx;
    m->ry = c->ry;
    m->rmag = c->rmag;
    m->lx = c->lx;
    m->ly = c->ly;
    m->lmag = c->lmag;
}
s32 func_001AF510(void);
s32 func_001AF500(void);
void func_006AC8D0(u8 mode);
/* Whether player p may open the map now (in one of its plain standing or moving actions):
   0 no, 1 yes, 2 yes but hurt (status 0x480). */
#ifndef VERSION_F2
s32 func_005C1060(DrawObjFull *p) {
    if (p->unkBD0 != 0) {
        return 0;
    }
    if (D_0048BF60.unkB9 & 1) {
        return 0;
    }
    if (p->unkBA0 & GAME(0x160, 0x1C0)) {
        return 0;
    }
    if (p->act[0] != 1) {
        return 0;
    }
    switch (p->act[1]) {
    case 0:
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
        return (p->unkBA0 & GAME(0x480, 0x30)) != 0 ? 2 : 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C1060(DrawObjFull *p) {
    s32 var_v0;

    s32 var_v0_2;

    if (p->unkBD0 == 0) {
        if (D_0048BF60.unkBD != 0) {
            return 0;
        }
        if (D_0048BF60.unkB9 & 1) {
            return 0;
        }
        if (p->unkBA0 & 0x1C0) {
            return 0;
        }
        if (p->act[0] != 1) {
            return 0;
        }
        var_v0_2 = p->unkBA0 & 0x30;
        switch (p->act[1]) {
        case 0xA3:
            if (p->ctrl.pressed & 0x200) {
                return 2;
            }
        case 0:
        case 0x1A:
        case 0x34:
        case 0x4A:
        case 0x6D:
        case 0x74:
        case 0x81:
        case 0x98:
        case 0xC5:
        case 0xCD:
            var_v0_2 = p->unkBA0 & 0x30;
        case 0xBA:
            var_v0 = 1;
            if (var_v0_2 != 0) {
                var_v0 = 2;
            }
            return var_v0;
        default:
            return 0;
        }
    } else {
        return 0;
    }
}
#endif
extern s16 D_0023BB98;
extern s16 D_0048BDE0[];
extern u8 D_00720BA4[];
extern s32 D_00723EC4[];
extern f32 D_00239D4C;
void func_001B3840(void);
void func_001B6EE0(void);
s32 func_001B6980(s32 id);
void func_006AD960(void *p, u8 player, s32 a);
/* Resets the menu's three ... (a = 0: also its 0x303B mode, 3 kept as 2). */
void func_006AE370(s32 a) {
    s32 i;

    if (a == 0) {
        u8 *m = &D_0023BFBC[0x303B];

        if (*m == 3) {
            *m = 2;
        } else {
            *m = 0;
        }
    }
    for (i = 2; i >= 0; i--) {
        D_00720BE0.unk3048[i] = 0;
        D_00720BE0.unk3054[i] = 0;
    }
}

/* Clears the map screen's state (0x174 bytes) and sets its byte 4. */
#ifndef VERSION_F2
void func_006AE3D0(u8 *p) {
    memset(p, 0, 0x174);
    p[4] = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006AE3D0(u8 *p) {
    memset(p, 0, 0x174);
    FIELD(p, s8, 4) = 1;
    FIELD(p, s16, 6) = -1;
}
#endif
u8 func_006B6C00(void);
s32 func_006B6B20(u32 a);
void func_001A0170(s32 a, s32 b);
void func_001AE9B0(void);

/* The menu screens' draw state, with the files screen's background under them. */
#ifndef VERSION_F2
void func_006B9390(void) {
    func_001AE9C0(0x6C, 1);
    func_001A0170(0, 0);
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x6C, 0);
    func_006A8A90((s32)D_0023BFBC);
    func_001AE9C0(0x6C, 1);
    func_001AE9B0();
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006B9390(void) {
    func_001AE9C0(0x6C, 1);
    func_001A0170(0, 0);
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x6C, 0);
    func_006A8A90((s32)D_0023BFBC);
    func_001AE9B0();
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#endif
void func_006B9300(void);
void func_006B72D0(void);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 rgba);
void func_001B43C0(const char *s);
/* Black borders round the menu screens (16 wide at the sides, top and bottom 16 high). */
#ifndef VERSION_F2
void func_006B5A20(void) {
    MapRect2D r;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    func_001AE9C0(0x6C, 0);
    func_001AE430(4, 5);
    r.x0 = 0;
    y0 = &r.y0;
    *y0 = 0;
    x1 = &r.x1;
    *x1 = 0x280;
    y1 = &r.y1;
    *y1 = 0x10;
    c = &r.color;
    *c = 0xFF000000;
    func_001AAE10(&r);
    r.x0 = 0;
    *y0 = 0x1B0;
    *x1 = 0x280;
    *y1 = 0x1C0;
    *c = 0xFF000000;
    func_001AAE10(&r);
    r.x0 = 0;
    *y0 = 0;
    *x1 = 0x10;
    *y1 = 0x1C0;
    *c = 0xFF000000;
    func_001AAE10(&r);
    r.x0 = 0x270;
    *y0 = 0;
    *x1 = 0x280;
    *y1 = 0x1C0;
    *c = 0xFF000000;
    func_001AAE10(&r);
    func_001AE9C0(0x6C, 1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006B5A20(void) {
    u8 frame[0x60];


    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x6C, 0);
    func_001AE430(4, 5);
    FIELD(frame, s16, 0x50) = 0;
    FIELD(frame, s16, 0x52) = 0;
    FIELD(frame, s16, 0x54) = 0x280;
    FIELD(frame, s16, 0x56) = 0x10;
    FIELD(frame, s32, 0x58) = 0xFF000000;
    func_001AAE10((MapRect2D *)(frame + 0x50));
    FIELD(frame, s16, 0x50) = 0;
    FIELD(frame, s16, 0x52) = 0x1B0;
    FIELD(frame, s16, 0x54) = 0x280;
    FIELD(frame, s16, 0x56) = 0x1C0;
    FIELD(frame, s32, 0x58) = 0xFF000000;
    func_001AAE10((MapRect2D *)(frame + 0x50));
    FIELD(frame, s16, 0x50) = 0;
    FIELD(frame, s16, 0x52) = 0;
    FIELD(frame, s16, 0x54) = 0x10;
    FIELD(frame, s16, 0x56) = 0x1C0;
    FIELD(frame, s32, 0x58) = 0xFF000000;
    func_001AAE10((MapRect2D *)(frame + 0x50));
    FIELD(frame, s16, 0x50) = 0x270;
    FIELD(frame, s16, 0x52) = 0;
    FIELD(frame, s16, 0x54) = 0x280;
    FIELD(frame, s16, 0x56) = 0x1C0;
    FIELD(frame, s32, 0x58) = 0xFF000000;
    func_001AAE10((MapRect2D *)(frame + 0x50));
    func_001AE9C0(0x6C, 1);
}
#endif

/* How many sprites a list holds (ended by a negative id). */
s32 func_006B5B30(MapSprite *s) {
    s32 n = 0;

    while (s->id >= 0) {
        n++;
        s++;
    }
    return n;
}
char *strcpy(char *d, const char *s);
extern MapSprite D_006FF1F0[];  /* the options screen's sprites (offline) */
extern MapSprite D_006FF350[];  /* (online) */
extern s16 D_006FF4B0[7][2];    /* where its headings go */
extern char *D_006FF4D0[];      /* its headings */
extern s16 D_006FF4F0[16][2];   /* where its values go */
extern char *D_006FF530[];      /* subtitle words */
extern u8 D_006FF540[][3];      /* by subtitle setting: its three words */
extern char *D_006FFE90[];      /* the quit question's lines */
extern char D_0070DEA0[], D_0070DEA8[], D_0070DEB8[], D_0070DEC0[], D_0070DEC8[], D_0070DED0[];
extern char D_0070DEE0[], D_0070DEF0[], D_0070DEF8[], D_0070DF08[], D_0070DF10[], D_0070DF18[];
extern char D_0070DF20[], D_0070DF28[], D_0070DF30[], D_0070DF38[], D_0070DF40[];

/* Draws the options screen (func_006B9D20's): its sprites, then either the quit question
   (yes/no, line 9 asked or 11) or the headings (the current one green) and the settings' values. */
void func_006B89A0(void);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006B89A0(void) {
    char buf[0x80];
    MapSprite *tbl;
    s32 x;
    s32 y;
    s32 i;
    s32 k;
    s32 hl;
    s32 d;
    u8 *w;
    u8 line = D_00720BE0.unk0[1];

    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    if ((line == 9 && D_00720BE0.unk0[2] != 0) || line == 11) {
        tbl = func_001AF500() == 1 ? D_006FF350 : D_006FF1F0;
        func_006B9650(tbl, func_006B5B30(tbl) - 3, -1);
        func_006B5A20();
        func_001B4380(0x80808080);
        x = 0x96;
        y = 0xB4;
        for (i = 0; i < 5; i++) {
            if (i == 1 && func_001AF500() == 1) {
                continue;
            }
            if (i == 2 && func_001AF500() == 0) {
                continue;
            }
            if (i == 4) {
                x += 0xA0;
                func_001B4320(x, y);
                if (D_00720BE0.unk0[3] != 0) {
                    func_001B4380(0x80808080);
                    strcpy(buf, D_006FFE90[i]);
                    buf[5] = 0;
                    func_001B43C0(buf);
                    func_001B4380(0x80000080);
                    strcpy(buf, D_006FFE90[i] + 5);
                    func_001B43C0(buf);
                } else {
                    func_001B4380(0x80000080);
                    strcpy(buf, D_006FFE90[i]);
                    buf[4] = 0;
                    func_001B43C0(buf);
                    func_001B4380(0x80808080);
                    strcpy(buf, D_006FFE90[i] + 4);
                    func_001B43C0(buf);
                }
            } else {
                func_001B4320(x, y);
                func_001B43C0(D_006FFE90[i]);
            }
            y += 0x14;
        }
        return;
    }
    tbl = func_001AF500() == 1 ? D_006FF350 : D_006FF1F0;
    func_006B9650(tbl, func_006B5B30(tbl), -1);
    func_006B5A20();
    for (i = 0, k = 0; i < 7; i++, k++) {
        func_001B4320(D_006FF4B0[i][0], D_006FF4B0[i][1]);
        hl = 0;
        switch (i) {
        case 0:
            if (line < 2) {
                hl = 1;
            }
            break;
        case 1:
            if (line >= 2 && line < 5) {
                hl = 1;
            }
            break;
        case 2:
            if (line == 5) {
                hl = 1;
            }
            break;
        case 3:
            if (line >= 6 && line < 8) {
                hl = 1;
            }
            break;
        case 4:
            if (line == 8) {
                hl = 1;
            }
            break;
        case 5:
            if (line == 9) {
                hl = 1;
            }
            if (func_001AF500() == 1) {
                k++;
            }
            break;
        case 6:
            k = 7;
            if (line == 10) {
                hl = 1;
            }
            break;
        }
        func_001B4380(hl == 1 ? 0x80008000 : 0x80404040);
        func_001B43C0(D_006FF4D0[k]);
    }
    func_001B4320(D_006FF4F0[0][0], D_006FF4F0[0][1]);
    func_001B4380(line == 0 ? 0x80808080 : 0x80404040);
    strcpy(buf, D_0070DEA0);
    buf[6] = 0;
    buf[5] = (s8)D_00306590.unk2C + 0x41;
    func_001B43C0(buf);
    w = D_006FF540[D_00306590.unk2C];
    func_001B4320(D_006FF4F0[1][0], D_006FF4F0[1][1]);
    func_001B43C0(D_006FF530[w[0]]);
    func_001B4320(D_006FF4F0[2][0], D_006FF4F0[2][1]);
    func_001B43C0(D_006FF530[w[1]]);
    func_001B4320(D_006FF4F0[3][0], D_006FF4F0[3][1]);
    func_001B43C0(D_006FF530[w[2]]);
    func_001B4320(D_006FF4F0[4][0], D_006FF4F0[4][1]);
    func_001B4380(line == 1 ? 0x80808080 : 0x80404040);
    func_001B43C0(D_0070DEA8);
    func_001B4320(D_006FF4F0[5][0], D_006FF4F0[5][1]);
    func_001B43C0(D_00306590.vibration != 0 ? D_0070DEB8 : D_0070DEC0);
    func_001B4320(D_006FF4F0[8][0], D_006FF4F0[8][1]);
    func_001B4380(line == 2 ? 0x80808080 : 0x80404040);
    func_001B43C0(D_00306590.sound == 0 ? D_0070DEC8 : D_0070DED0);
    func_001B4320(D_006FF4F0[9][0], D_006FF4F0[9][1]);
    func_001B4380(line == 3 ? 0x80808080 : 0x80404040);
    func_001B43C0(D_0070DEE0);
    func_001B4320(D_006FF4F0[10][0], D_006FF4F0[10][1]);
    sprintf(buf, D_0070DEF0, D_00306590.bgmVol);
    func_001B43C0(buf);
    func_001B4320(D_006FF4F0[11][0], D_006FF4F0[11][1]);
    func_001B4380(line == 4 ? 0x80808080 : 0x80404040);
    func_001B43C0(D_0070DEF8);
    func_001B4320(D_006FF4F0[12][0], D_006FF4F0[12][1]);
    sprintf(buf, D_0070DEF0, D_00306590.seVol);
    func_001B43C0(buf);
    func_001B4380(line == 5 ? 0x80808080 : 0x80404040);
    func_001B4320(D_006FF4F0[13][0], D_006FF4F0[13][1]);
    d = D_00306590.brightness - 0x80;
    if (d == 0) {
        sprintf(buf, D_0070DF08, d);
    } else if (d > 0) {
        sprintf(buf, D_0070DF10, d);
    } else {
        sprintf(buf, D_0070DEF0, d / 2);
    }
    func_001B43C0(buf);
    func_001B4380(line == 6 ? 0x80808080 : 0x80404040);
    func_001B4320(D_006FF4F0[14][0], D_006FF4F0[14][1]);
    d = D_00306590.adjustX;
    if (d == 0) {
        sprintf(buf, D_0070DF18, d);
    } else if (d > 0) {
        sprintf(buf, D_0070DF20, d);
    } else {
        sprintf(buf, D_0070DF28, d);
    }
    func_001B43C0(buf);
    func_001B4380(line == 7 ? 0x80808080 : 0x80404040);
    func_001B4320(D_006FF4F0[15][0], D_006FF4F0[15][1]);
    d = D_00306590.adjustY / 2;
    if (d == 0) {
        sprintf(buf, D_0070DF30, d);
    } else if (d > 0) {
        sprintf(buf, D_0070DF38, d);
    } else {
        sprintf(buf, D_0070DF40, d);
    }
    func_001B43C0(buf);
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_006FF4F2;
extern u8 D_006FF510[];
extern s16 D_006FF512;
extern char D_0070DDB0[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;

void func_006B89A0(void) {
    u8 frame[0xE0];
    MapSprite *var_a1;
    MapSprite *var_a2;

    s16 (*var_s1_2)[2];
    s16 temp_a0;
    s16 temp_a1;
    s32 temp_a2;
    s32 var_a2_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v1;
    u32 var_s0_2;
    u8 *temp_s1;

    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    if (D_00720BE1 == 9) {
        if (D_00720BE2 == 0) {
            goto block_3;
        }
        goto block_4;
    }
block_3:
    if (D_00720BE1 == 0xB) {
block_4:
        if (func_001AF500() == 1) {
            var_a2 = D_006FF350;
        } else {
            var_a2 = D_006FF1F0;
        }
        func_006B9650(var_a2, func_006B5B30(var_a2) - 3, -1);
        func_006B5A20();
        func_001B4380(0x80808080);
        var_s0 = 0xB4;
        var_s1 = 0;
        do {
            if (var_s1 == 0) {
                if (func_001AF500() != 1) {
                    goto block_11;
                }
            } else {
block_11:
                var_v1 = var_s1 < 3;
                if (var_s1 == 1) {
                    if (func_001AF500() != 0) {
                        var_v1 = var_s1 < 3;
                        goto block_14;
                    }
                } else {
block_14:
                    if ((var_v1 == 0) && (D_00306590.unk1A == 0x14)) {
                    } else if (var_s1 == 2) {
                        func_001B4320(0x136, var_s0);
                        if (D_00720BE3 != 0) {
                            func_001B4380(0x80808080);
                            func_001B43C0((const char *)F2_func_001C1770(0));
                            func_001B43C0((const char *)D_0070DDB0);
                            func_001B4380(0x80000080);
                            func_001B43C0((const char *)F2_func_001C1770(1));
                        } else {
                            func_001B4380(0x80000080);
                            func_001B43C0((const char *)F2_func_001C1770(0));
                            func_001B4380(0x80808080);
                            func_001B43C0((const char *)D_0070DDB0);
                            func_001B43C0((const char *)F2_func_001C1770(1));
                        }
                    } else {
                        if (var_s1 >= 3) {
                            func_001B4380(0x80008080);
                        }
                        func_001B4320(0x96, var_s0);
                        func_001B43C0((const char *)(FIELD(((u8 *)F2_func_001C1D40() + (var_s1 * 4)), u8 *, 0)));
                        func_001B4380(0x80808080);
                    }
                    var_s0 += 0x14;
                }
            }
            var_s1 += 1;
        } while (var_s1 < 5);
        return;
    }
    if (func_001AF500() == 1) {
        var_a1 = D_006FF350;
    } else {
        var_a1 = D_006FF1F0;
    }
    func_006B9650(var_a1, func_006B5B30(var_a1), -1);
    func_006B5A20();
    var_s0_2 = 0;
    var_s1_2 = D_006FF4B0;
    var_s3 = 0;
    do {
        temp_a0 = var_s1_2[0][0];
        temp_a1 = var_s1_2[0][1];
        var_s1_2 += 1;
        func_001B4320((s32)temp_a0, (s32)temp_a1);
        var_s2 = 0;
        switch (var_s0_2) {
        case 0:
            if ((s32)D_00720BE1 < 2) {
block_50:
                var_s2 = 1;
            }
        default:
            break;
        case 1:
            if (((s32)D_00720BE1 >= 2) && ((s32)D_00720BE1 < 5)) {
                goto block_50;
            }
            break;
        case 2:
            if (D_00720BE1 == 5) {
                goto block_50;
            }
            break;
        case 3:
            if (((s32)D_00720BE1 >= 6) && ((s32)D_00720BE1 < 8)) {
                goto block_50;
            }
            break;
        case 4:
            if (D_00720BE1 == 8) {
                goto block_50;
            }
            break;
        case 5:
            if (D_00720BE1 == 9) {
                var_s2 = 1;
            }
            if (func_001AF500() == 1) {
                var_s3 += 1;
            }
            break;
        case 6:
            var_s3 = 7;
            if (D_00720BE1 == 0xA) {
                goto block_50;
            }
            break;
        }
        if (var_s2 == 1) {
            func_001B4380(0x80008000);
        } else {
            func_001B4380(0x80404040);
        }
        func_001B43C0((const char *)(FIELD(((u8 *)F2_func_001C1D80() + (var_s3 * 4)), u8 *, 0)));
        var_s0_2 += 1;
        var_s3 += 1;
    } while ((s32)var_s0_2 < 7);
    func_001B4320((s32)D_006FF4F0[0][0], (s32)D_006FF4F2);
    if (D_00720BE1 == 0) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    strcpy((char *)(frame + 0x50), (const char *)(FIELD(F2_func_001C1D80(), s8 *, 0x20)));
    FIELD(frame, u8, 0xD8) = 0x20;
    FIELD(frame, s8, 0xDA) = 0;
    FIELD(frame, s8, 0xD9) = (s8)D_00306590.unk2C + 0x41;
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    func_001B43C0((const char *)(frame + 0xD8));
    temp_s1 = D_006FF540[D_00306590.unk2C];
    func_001B4320((s32)D_006FF4F0[1][0], (s32)D_006FF4F0[1][1]);
    func_001B43C0((const char *)(FIELD(((u8 *)F2_func_001C1D60() + (FIELD(temp_s1, u8, 0) * 4)), u8 *, 0)));
    func_001B4320((s32)D_006FF4F0[2][0], (s32)D_006FF4F0[2][1]);
    func_001B43C0((const char *)(FIELD(((u8 *)F2_func_001C1D60() + (temp_s1[1] * 4)), u8 *, 0)));
    func_001B4320((s32)D_006FF4F0[3][0], (s32)D_006FF4F0[3][1]);
    func_001B43C0((const char *)(FIELD(((u8 *)F2_func_001C1D60() + (temp_s1[2] * 4)), u8 *, 0)));
    func_001B4320((s32)D_006FF4F0[4][0], (s32)D_006FF4F0[4][1]);
    if (D_00720BE1 == 1) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B43C0((const char *)(FIELD(F2_func_001C1D80(), u8 *, 0x3C)));
    func_001B4320((s32)D_006FF4F0[5][0], (s32)D_006FF4F0[5][1]);
    if (D_00306590.vibration != 0) {
        func_001B43C0((const char *)(FIELD(F2_func_001C1D80(), u8 *, 0x24)));
    } else {
        func_001B43C0((const char *)(FIELD(F2_func_001C1D80(), u8 *, 0x28)));
    }
    func_001B4320((s32)FIELD(D_006FF510, s16, 0), (s32)D_006FF512);
    if (D_00720BE1 == 3) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B43C0((const char *)(FIELD(F2_func_001C1D80(), u8 *, 0x34)));
    func_001B4320((s32)FIELD(D_006FF510, s16, 4), (s32)FIELD(D_006FF510, s16, 6));
    sprintf((char *)(frame + 0x50), (const char *)D_0070DEF0, D_00306590.bgmVol);
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    func_001B4320((s32)FIELD(D_006FF510, s16, 8), (s32)FIELD(D_006FF510, s16, 0xA));
    if (D_00720BE1 == 4) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B43C0((const char *)(FIELD(F2_func_001C1D80(), u8 *, 0x38)));
    func_001B4320((s32)FIELD(D_006FF510, s16, 0xC), (s32)FIELD(D_006FF510, s16, 0xE));
    sprintf((char *)(frame + 0x50), (const char *)D_0070DEF0, D_00306590.seVol);
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    if (D_00720BE1 == 5) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B4320((s32)FIELD(D_006FF510, s16, 0x10), (s32)FIELD(D_006FF510, s16, 0x12));
    temp_a2 = D_00306590.brightness - 0x80;
    if (temp_a2 == 0) {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF08, temp_a2);
    } else {
        var_v0 = temp_a2 >> 1;
        if (temp_a2 > 0) {
            sprintf((char *)(frame + 0x50), (const char *)D_0070DF10, temp_a2);
        } else {
            if (temp_a2 < 0) {
                var_v0 = (s32)(temp_a2 + 1) >> 1;
            }
            sprintf((char *)(frame + 0x50), (const char *)D_0070DEF0, var_v0);
        }
    }
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    if (D_00720BE1 == 6) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B4320((s32)FIELD(D_006FF510, s16, 0x14), (s32)FIELD(D_006FF510, s16, 0x16));
    if (D_00306590.adjustX == 0) {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF18, D_00306590.adjustX);
    } else if (D_00306590.adjustX > 0) {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF20, D_00306590.adjustX);
    } else {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF28, D_00306590.adjustX);
    }
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    if (D_00720BE1 == 7) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80404040);
    }
    func_001B4320((s32)FIELD(D_006FF510, s16, 0x18), (s32)FIELD(D_006FF510, s16, 0x1A));
    var_a2_2 = (D_00306590.adjustY < 0) ? (s32)(D_00306590.adjustY + 1) >> 1 : (s8)D_00306590.adjustY >> 1;
    if (var_a2_2 == 0) {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF30, var_a2_2);
    } else if (var_a2_2 > 0) {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF38, var_a2_2);
    } else {
        sprintf((char *)(frame + 0x50), (const char *)D_0070DF40, var_a2_2);
    }
    func_001B43C0((const char *)((u8 *) (frame + 0x50)));
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#endif
#endif
void func_006B92B0(void);

/* The menu screens each frame: their textures (0x2600-0x2603) and the open screen's drawing:
   the menu, the map, the status screens; else the virus gauge while playing. */
void func_006B9450(void);
void func_006B9450(void) {
    if (D_00720BE0.open != 5) {
        func_006B9390();
    }
    D_00723EB4[0] = func_001D04D0(0x2600);
    D_00723EB8[0] = func_001D04D0(0x2601);
    D_00723EBC[0] = func_001D04D0(0x2602);
    D_00723EC0[0] = func_001D04D0(0x2603);
    if (D_00723EB4[0] == 0 || D_00723EB8[0] == 0 || D_00723EBC[0] == 0 || D_00723EC0[0] == 0) {
        return;
    }
    switch (D_00720BE0.open) {
    case 1:
        func_006B9300();
        break;
    case 2:
        func_006B72D0();
        break;
    case 4:
        func_006B89A0();
        break;
    case 5:
        func_006B92B0();
        break;
    default:
        if (D_0048BF60.unk28 == 0 && D_0048BF60.state == 2) {
            func_006B7020();
        }
        break;
    }
}

/* Starts the menu screens' per-frame drawing (func_006B9450), once. */
void func_006B95C0(void) {
    if (D_00723F95[0] == 0) {
        func_006A5A10(1);
        D_00723F95[0] = 1;
        func_001AEC40(func_006B9450);
    }
}

/* Opens a screen of the pause menu (mode's low half; its high half an argument for 3) for
   player: 0 the menu (the files from slot 0 ...), 1 the map, 2 ..., 3 a file, 4/5 the
   (online) status screens. Only when the menu may open (not during an event, nothing else
   open). */
void func_006AE420(s32 mode, u8 player);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006AE420(s32 what, u8 player) {
    DrawObjFull *o;
    u32 mode;
    u32 arg;
    s32 i;

    if (D_0023BB98 == 1) {
        return;
    }
    mode = what & 0xFFFF;
    arg = (what & 0xFFFF0000) >> 16;
    o = &D_00476DD0[D_0048BF60.unk1D];
    if (mode != 4) {
        if (D_00720BE0.open == 2 && mode == 0) {
            func_006AE930();
        }
        if (D_0048BF60.unkBC == 0) {
            return;
        }
        if (D_0048BF60.unkB9 & 1) {
            return;
        }
        if (D_0048BF60.unkBD != 0) {
            return;
        }
        if (D_00720BE0.open != 0) {
            return;
        }
        func_001B3840();
        D_00723EC4[0] = D_00306590.unk1A * 100 + 10000;
        func_006AC8A0();
    }
    switch (mode) {
    case 0:
        if (o->unk54F == 9) {
            for (i = 0; i < 4; i++) {
                if (o->unkC84[i] == 0) {
                    D_00389740[0] = i;
                    break;
                }
            }
            if (i == 4) {
                D_00389740[0] = 0;
            }
        }
        func_006AB4E0(mode);
        D_00720BE0.unk0[3] = 0;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.unk0[1] = 0;
        D_00720BE0.unk0[0] = 0;
        D_00723F9E[0] = 0;
        D_0023BFBC[0] = 0;
        D_0023BFBC[5] = player;
        D_0023BFBC[0x3073] = 0;
        func_006AD960(D_00720BE0.unk10, D_0023BFBC[5], 1);
        func_006AE370(0);
        D_00720BE0.open = 1;
        func_006AC7D0();
        func_001B6EE0();
        func_006AA980();
        break;
    case 1:
        if (func_001B6980(0x5A)) {
            D_0048BF60.unk61 = 1;
            D_0048BDE0[0] = 0x1F;
        }
        D_0023BFBC[5] = player;
        func_006AE3D0(D_0023BFB8);
        func_006AB4E0(mode);
        D_00720BE0.open = 2;
        FIELD(D_0023BFB8, f32, 0x6C) = 1.0f;
        switch (D_00306590.unk1A) {
        case 1:
        case 2:
        case 0x1C:
        case 0x29:
        case 0x23:
            func_001B6EE0();
            break;
        default:
            func_006AE930();
            return;
        }
        break;
    case 2:
        func_006AB4E0(0);
        D_00720BE0.open = 3;
        *(s16 *)(D_0023BFBC + 8) = 150;
        func_006B95C0();
        break;
    case 3:
        func_006AB4E0(mode);
        D_00720BE0.unk0[3] = 0;
        D_00720BE0.unk0[0] = 3;
        D_00723F9E[0] = 2;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.unk0[1] = 0;
        D_0023BFBC[0] = 0;
        D_0023BFBC[5] = player;
        D_0023BFBC[0x3073] = 0;
        D_00720BE0.open = 1;
        func_006AA980();
        D_00720BA4[0] = 1;
        D_0023BFBC[0x3074] = 0;
        D_0023BFBC[0x3075] = 0;
        D_0023BFBC[0x3076] = 0;
        *(s16 *)(D_0023BFBC + 0x307A) = func_006B6C00();
        *(s16 *)(D_0023BFBC + 0x307C) = 0;
        D_0023BFBC[0x307F] = 0;
        if (func_006B6B20(arg) == 0) {
            func_006AE930();
            return;
        }
        func_001B6EE0();
        func_006B95C0();
        D_0048BF60.unk1E[0] = 1;
        break;
    case 4:
        if (D_00720BE0.open == 5) {
            return;
        }
        if (D_00720BE0.open == 4) {
            return;
        }
        func_001B3840();
        func_006AB4E0(0);
        D_00720BE0.unk0[3] = 0;
        D_0048BF60.unk1E[0] = 1;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.unk0[1] = 0;
        D_00720BE0.unk0[0] = 0;
        if (D_0048BF60.unkC7[0] == 1) {
            D_00720BE0.open = 5;
        } else {
            D_00720BE0.open = 4;
        }
        func_001B6EE0();
        break;
    case 5:
        func_006AB4E0(0);
        D_00720BE0.unk0[3] = 0;
        D_00720BE0.unk0[2] = 0;
        D_00720BE0.unk0[1] = 0;
        D_00720BE0.unk0[0] = 0;
        D_00720BE0.open = 5;
        func_006B95C0();
        break;
    }
    if (D_00306590.unkF == 0) {
        D_00720BE0.scale = 1.0f;
    } else {
        D_00720BE0.scale = D_00239D4C;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;

void func_006AE420(s32 mode, u8 player) {
    DrawObjFull *temp_s1;
    s32 var_v1;

    u32 temp_s0;

    if (D_0023BB98 != 1) {
        temp_s0 = mode & 0xFFFF;
        temp_s1 = &D_00476DD0[D_0048BF60.unk1D];
        if (temp_s0 != 4) {
            if ((D_00720BE0.open == 2) && (temp_s0 == 0)) {
                func_006AE930();
            }
            if ((u8)D_0048BF60.unkBC == 0) {
                D_0048BF60.unk1E[0] = 0;
                return;
            }
            if (!(D_0048BF60.unkB9 & 1)) {
                if (D_0048BF60.unkBD != 0) {
                    return;
                }
                if (D_00720BE0.open == 0) {
                    func_001B3840();
                    *D_00723EC4 = (D_00306590.unk1A * 0x64) + 0x2710;
                    func_006AC8A0();
                    goto block_12;
                }
            }
        } else {
block_12:
            switch (temp_s0) {
            case 0:
                if (temp_s1->unk54F == 9) {
                    var_v1 = 0;
loop_20:
                    if (var_v1 < 4) {
                        if (temp_s1->unkC84[var_v1] == 0) {
                            *D_00389740 = (u8)var_v1;
                        } else {
                            var_v1 += 1;
                            goto loop_20;
                        }
                    }
                    if (var_v1 == 4) {
                        *D_00389740 = 0;
                    }
                }
                func_006AB4E0((s32)temp_s0);
                D_00720BE3 = 0;
                D_00720BE2 = 0;
                D_00720BE1 = 0;
                D_00720BE0.unk0[0] = 0;
                *D_00723F9E = 0;
                FIELD(D_0023BFBC, u8, 0) = 0;
                FIELD(D_0023BFBC, u8, 5) = player;
                FIELD(D_0023BFBC, s8, 0x3073) = 0;
                func_006AD960(D_00720BE0.unk10, FIELD(D_0023BFBC, u8, 5), 1);
                func_006AE370(0);
                D_00720BE0.open = 1;
                func_006AC7D0();
                func_001B6EE0();
                func_006AA980();
            default:
                if (D_00306590.unkF == 0) {
                    D_00720BE0.scale = 1.0f;
                    return;
                }
                D_00720BE0.scale = D_00239D4C;
                break;
            case 1:
                if (func_001B6980(0x5A) != 0) {
                    D_0048BF60.unk61 = 1;
                    *D_0048BDE0 = 0x3F;
                }
                FIELD(D_0023BFBC, u8, 5) = player;
                func_006AE3D0((u8 *) D_0023BFB8);
                func_006AB4E0((s32)temp_s0);
                D_00720BE0.open = 2;
                FIELD(D_0023BFB8, s32, 0x6C) = 0x3F800000;
                if (F2_func_006B6A80() != 0) {
                    func_006AE930();
                    return;
                }
                func_001B6EE0();
                if (D_00306590.unkF == 0) {
                    D_00720BE0.scale = 1.0f;
                    return;
                }
                D_00720BE0.scale = D_00239D4C;
                break;
            case 2:
                func_006AB4E0(0);
                D_00720BE0.open = 3;
                FIELD(D_0023BFBC, s16, 8) = 0x96;
                func_006B95C0();
                if (D_00306590.unkF == 0) {
                    D_00720BE0.scale = 1.0f;
                    return;
                }
                D_00720BE0.scale = D_00239D4C;
                break;
            case 3:
                func_006AB4E0((s32)temp_s0);
                D_00720BE3 = 0;
                D_00720BE0.unk0[0] = 3;
                *D_00723F9E = 2;
                D_00720BE2 = 0;
                D_00720BE1 = 0;
                FIELD(D_0023BFBC, u8, 0) = 0;
                FIELD(D_0023BFBC, u8, 5) = player;
                FIELD(D_0023BFBC, s8, 0x3073) = 0;
                D_00720BE0.open = 1;
                func_006AA980();
                *D_00720BA4 = 1;
                FIELD(D_0023BFBC, s8, 0x3074) = 0;
                FIELD(D_0023BFBC, s8, 0x3075) = 0;
                FIELD(D_0023BFBC, s8, 0x3076) = 0;
                FIELD(D_0023BFBC, s16, 0x307A) = (s16)(func_006B6C00() & 0xFF);
                FIELD(D_0023BFBC, s16, 0x307C) = 0;
                FIELD(D_0023BFBC, s8, 0x307F) = 0;
                if (func_006B6B20((s32)((u32)(mode & 0xFFFF0000) >> 0x10)) == 0) {
                    func_006AE930();
                    return;
                }
                func_001B6EE0();
                func_006B95C0();
                D_0048BF60.unk1E[0] = 1;
                if (D_00306590.unkF == 0) {
                    D_00720BE0.scale = 1.0f;
                    return;
                }
                D_00720BE0.scale = D_00239D4C;
                break;
            case 4:
                if (D_00720BE0.open != 5) {
                    if (D_00720BE0.open == 4) {
                        return;
                    }
                    func_001B3840();
                    func_006AB4E0(0);
                    D_00720BE3 = 0;
                    D_0048BF60.unk1E[0] = 1;
                    D_00720BE2 = 0;
                    D_00720BE1 = 0;
                    D_00720BE0.unk0[0] = 0;
                    D_00720BE0.open = (D_0048BF60.unkC7[0] == 1) ? 5 : 4;
                    func_001B6EE0();
                    if (D_00306590.unkF == 0) {
                        D_00720BE0.scale = 1.0f;
                        return;
                    }
                    D_00720BE0.scale = D_00239D4C;
                    break;
                }
                break;
            case 5:
                func_006AB4E0(0);
                D_00720BE3 = 0;
                D_00720BE2 = 0;
                D_00720BE1 = 0;
                D_00720BE0.unk0[0] = 0;
                D_00720BE0.open = 5;
                func_006B95C0();
                if (D_00306590.unkF == 0) {
                    D_00720BE0.scale = 1.0f;
                    return;
                }
                D_00720BE0.scale = D_00239D4C;
                break;
            }
        }
    }
}
#endif
#endif
void func_005C15E0(DrawObjFull *p);
void func_006AC3C0(void);
void func_006AA8A0(void);
void func_006AF010(void);
void func_006B3600(void);
void func_006B32D0(void);
/* Sets the map view up for its floor: its scale and zoom, and where the floor (from its origin)
   and we stand on it, at the centre when the floor has no origin; its level. */
#ifndef VERSION_F2
void func_006A6D60(MapView *v) {
    MapState *st = &D_00720AA0;
    MapFloor *f;

    if (D_00720AA0.floors == NULL) {
        return;
    }
    f = st->floors;
    f += v->floor;
    v->unk20 = func_006A89C0(v->floor);
    v->zoom = f->zoom;
    if (f->originX == -1 && f->height == -1 && f->originZ == -1) {
        v->scroll[0] = 0;
        v->scroll[1] = 0;
        v->scroll[2] = 0;
        v->scroll[3] = 0;
        v->x = 0x140;
        v->y = 0xE0;
    } else {
        v->scroll[0] = v->unk20 * (f->originX / 100.0f * v->zoom);
        v->scroll[1] = v->unk20 * (f->originZ / 100.0f * v->zoom);
        v->scroll[2] = 0;
        v->scroll[3] = 0;
        v->x = v->unk20 * (v->zoom * ((D_00476DD0[D_0048BF60.unk1D].unk38[0] - f->originX) / 100.0f));
        v->y = v->unk20 * (v->zoom * ((D_00476DD0[D_0048BF60.unk1D].unk38[2] - f->originZ) / 100.0f));
    }
    v->group = f->level;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A6D60(MapView *v) {
    s16 temp_a1;
    s32 var_v1;
    u8 temp_a0;

    u8 *temp_s0;

    if (D_00720B18 != 0) {
        temp_a0 = FIELD(v, u8, 0x14);
        temp_s0 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x78) + (temp_a0 * 0x5C));
        FIELD(v, f32, 0x20) = func_006A89C0((s32)temp_a0);
        FIELD(v, f32, 0x1C) = (f32)FIELD(temp_s0, s16, 0x48);
        temp_a1 = FIELD(temp_s0, s16, 0x4A);
        if ((temp_a1 == -1) && (FIELD(temp_s0, s16, 0x4C) == -1) && (FIELD(temp_s0, s16, 0x4E) == -1)) {
            FIELD(v, s16, 0x24) = 0;
            FIELD(v, s16, 0x26) = 0;
            var_v1 = 0xE0;
            FIELD(v, s16, 0x28) = 0;
            FIELD(v, s16, 0x2A) = 0;
            FIELD(v, s16, 0x16) = 0x140;
        } else {
            FIELD(v, s16, 0x24) = (s16)(s32)(FIELD(v, f32, 0x20) * (((f32)temp_a1 / 100.0f) * FIELD(v, f32, 0x1C)));
            FIELD(v, s16, 0x26) = (s16)(s32)(FIELD(v, f32, 0x20) * (((f32)FIELD(temp_s0, s16, 0x4E) / 100.0f) * FIELD(v, f32, 0x1C)));
            FIELD(v, s16, 0x28) = 0;
            FIELD(v, s16, 0x2A) = 0;
            FIELD(v, s16, 0x16) = (s16)(s32)(FIELD(v, f32, 0x20) * (FIELD(v, f32, 0x1C) * ((FIELD(((u8 *)D_00476DD0->unk38 + (D_0048BF60.unk1D * 0x1100)), f32, 0) - (f32)FIELD(temp_s0, s16, 0x4A)) / 100.0f)));
            var_v1 = (s32)(FIELD(v, f32, 0x20) * (FIELD(v, f32, 0x1C) * ((FIELD(((u8 *)&D_00476DD0->unk38[2] + (D_0048BF60.unk1D * 0x1100)), f32, 0) - (f32)FIELD(temp_s0, s16, 0x4E)) / 100.0f)));
        }
        FIELD(v, s16, 0x18) = (s16)var_v1;
        FIELD(v, s16, 0x68) = (s16)FIELD(temp_s0, u8, 0x40);
        FIELD(v, s16, 0x6A) = (s16)FIELD(temp_s0, u8, 0x43);
    }
}
#endif
/* Where a point of the room (x, z) is on the map view's floor, in pos (x, y); 0 if the floor
   has no origin. */
s32 func_006A7080(MapView *v, s32 x, s32 y, f32 *pos) {
    MapState *st = &D_00720AA0;
    MapFloor *f;

    if (D_00720AA0.floors == NULL) {
        return 0;
    }
    f = st->floors;
    f += v->floor;
    v->zoom = f->zoom;
    if (f->originX == -1 && f->height == -1 && f->originZ == -1) {
        return 0;
    }
    pos[0] = v->unk20 * (v->zoom * (((f32)x - f->originX) / 100.0f));
    pos[1] = v->unk20 * (v->zoom * (((f32)y - f->originZ) / 100.0f));
    return 1;
}

/* The same for player i. */
s32 func_006A6F60(MapView *v, s32 i, f32 *pos) {
    MapState *st = &D_00720AA0;
    MapFloor *f;

    if (D_00720AA0.floors == NULL) {
        return 0;
    }
    f = st->floors;
    f += v->floor;
    v->zoom = f->zoom;
    if (f->originX == -1 && f->height == -1 && f->originZ == -1) {
        return 0;
    }
    pos[0] = v->unk20 * (v->zoom * ((D_00476DD0[i].unk38[0] - f->originX) / 100.0f));
    pos[1] = v->unk20 * (v->zoom * ((D_00476DD0[i].unk38[2] - f->originZ) / 100.0f));
    return 1;
}
void func_006A7170(s32 x, s32 y) {
    D_00720AA0.unk58 = x;
    D_00720AA0.unk5C = y;
}

void func_006A7190(s32 clut) {
    D_00720AA0.unk64 = clut;
}

void func_006A71A0(u32 rgba) {
    D_00720AA0.rgba = rgba;
}

s32 func_00540A10(s32 level);
s32 func_006AB470(s32 part, s32 room);
u8 *func_006A9620(MapState *st, u8 *p);
char *func_0010AA28(const char *s, s32 c);
s32 strlen(const char *s);
extern u8 D_00724030[];         /* the room's items (8 bytes each: flags, -, room, x, y) */
extern u8 D_0048BF7D[];         /* our player number */

/* A room picture's sprite into p (the map texture at st->u, v, its size, the palette unk64)
   at unk58, unk5C (640x448), unk50 x unk54 on screen: TEX0, TEX1, then the sprite. */
#ifdef NON_MATCHING   /* scheduling and register allocation; values follow the asm */
u8 *func_006A9620(MapState *st, u8 *p) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 dy;
    u32 h;
    u32 vh;
    u32 u0;
    u32 u1;
    u32 v0;
    u32 v1;
    f32 sx;

    dy = st->unk5C << 4;
    v0 = st->v << 4;
    u0 = st->u << 4;
    ox = (0x1000 - D_00281DB0.width) / 2 << 4;
    oy = (0x1000 - D_00281DB0.dispHeight) / 2 << 4;
    h = (u32)st->unk54 << 4;
    sx = D_00281DB0.width / 640.0f;
    vh = st->pic2.width << 4;
    u1 = st->pic2.unk0 << 4;
    x0 = ox + (s32)(16.0f * (st->unk58 * sx));
    x1 = x0 + (u32)(16.0f * ((u32)st->unk50 * sx));
    y0 = oy + dy;
    if (D_00281DB0.field == 0) {
        dy >>= 1;
        h >>= 1;
        vh >>= 1;
        y0 = oy + dy;
    }
    y1 = y0 + h;
    v1 = v0 + vh;
    u1 = u0 + u1;
    if (u0 >= 8) {
        u0 -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v0 >= 8) {
        v0 -= 8;
    }
    if (v1 >= 8) {
        v1 -= 8;
    }
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    ((u64 *)p)[2] = 0x1000000000000003;
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = (u64)(u32)st->tbp | ((u64)(st->width >> 6) << 14) | 0x1400000 |
                    ((u64)(u32)st->tw << 26) | ((u64)(u32)st->th << 30) | ((u64)4 << 32) |
                    ((u64)(u32)(st->tbp2 + st->unk64) << 37) | ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x6400000000008001;
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = st->rgba;
    ((u64 *)p)[14] = (u64)(u0 + 8) | ((u64)(v0 + 8) << 16);
    ((u64 *)p)[15] = ((u64)(u32)st->unk60 << 32) | ((s64)x0 | ((s64)y0 << 16));
    ((u64 *)p)[16] = (u64)(u1 + 8) | ((u64)(v1 + 8) << 16);
    ((u64 *)p)[17] = ((u64)(u32)st->unk60 << 32) | ((s64)x1 | ((s64)y1 << 16));
    return p + 0x90;
}
#endif

#define MV ((MapView *)D_0023BFB8)

/* The English patch always takes a room's second name (its one change to the code). */
#ifdef PLATFORM_PC
extern int pc_translated;
#define TRANSLATED pc_translated
#elif defined(ENGLISH)
#define TRANSLATED 1
#else
#define TRANSLATED 0
#endif

/* Builds the floor's picture into the map packet: each room part at (ox, oy) + its place *
   scale, its palette by whether the room was visited or is ours (only shown floors draw the
   unvisited ones); the floor's extent; the room under the screen's centre names it and lists its
   items and the players in it (in danger, or ...); the floor's names. */
#ifdef NON_MATCHING   /* register allocation (ours spills ox/oy); logic follows the asm */
#ifndef VERSION_F2
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale) {
    MapState *st = &D_00720AA0;
    MapFloor *f;
    MapRoom *r;
    u8 *e;
    u8 *d;
    u8 *it;
    char *c;
    char *t;
    DrawObjFull *o;
    s32 lit;
    s32 count;
    s32 nparts;
    s32 k;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    u16 cur;
    s32 sts;

    MV->title[0] = 0;
    MV->sub[0] = 0;
    MV->right = 0;
    MV->left = 0;
    MV->bottom = 0;
    MV->top = 0;
    for (i = 0; i < 0x40; i++) {
        MV->items[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        MV->pstate[i] = 0xFF;
    }
    if (st->unk18 == NULL) {
        return 0;
    }
    if (D_00306590.unk45 != 1) {
        return 0;
    }
    if (MV != NULL) {
        for (i = 0; i < 4; i++) {
            s32 *tm = &MV->timer[i];
            if (*tm != 0) {
                *tm = *tm - 1;
                if (MV->timer[i] == 0) {
                    MV->room[i] = 0;
                }
            }
            MV->shown[i] = 0;
        }
    }
    f = st->floors;
    f += floor;
    lit = func_00540A10(f->level);
    count = 0;
    nparts = f->nparts;
    e = f->parts + D_00306590.mapBuf;
    func_006A71A0(0x80808080);
    for (k = 0; k < nparts; k++, e += 6) {
        cur = D_00306590.unk1A;
        if (cur == 0x1C || cur == 0x29 || cur < 3U || cur == 0x23) {
            r = &st->rooms[e[0]];
            if (r->id != 0) {
                if (func_006AB470(e[1], r->id) == 0) {
                    if (lit == 0) {
                        continue;
                    }
                    func_006A7190(0);
                } else if (D_00306590.unk1C == r->id) {
                    func_006A7190(2);
                } else {
                    func_006A7190(1);
                }
                if (MV != NULL) {
                    for (i = 0; i < 4; i++) {
                        if (r->id == MV->room[i] && MV->timer[i] != 0) {
                            MV->shown[i] = 1;
                        }
#ifdef PLATFORM_PC   /* wherever they are, among the rooms the map has */
                        if (i != D_0048BF7D[0] && pc_improved(PC_KEYS) && D_00476DD0[i].active != 0 && r->id == D_00476DD0[i].unk1E2) {
                            MV->shown[i] = 1;
                            if (D_00476DD0[i].unkBA0 & GAME(0x4A0, 0x70)) {
                                MV->pstate[i] = 1;
                            } else if (D_00476DD0[i].unkBA0 & GAME(0x18, 0x8)) {
                                MV->pstate[i] = 2;
                            }
                        }
#endif
                    }
                }
            } else {
                if (lit == 0 || r->w == 0 || r->h == 0) {
                    continue;
                }
                func_006A7190(0);
            }
        } else {
            func_006A7190(0);
        }
        count++;
        r = &st->rooms[e[0]];
        x = ox + (s32)(*(s16 *)(e + 2) * scale);
        y = oy + (s32)(*(s16 *)(e + 4) * scale);
        func_006A7170(x, y);
        st->u = r->u + ((r->page % 4) << 8);
        st->v = r->v + ((r->page >> 2) << 8);
        st->pic2.unk0 = r->w;
        st->pic2.width = r->h;
        st->unk50 = (u32)(r->w * scale);
        st->unk54 = (u32)(r->h * scale);
        if (count == 1) {
            MV->left = *(s16 *)(e + 2);
            MV->top = *(s16 *)(e + 4);
            MV->right = *(s16 *)(e + 2) + r->w;
            MV->bottom = *(s16 *)(e + 4) + r->h;
        } else {
            if (*(s16 *)(e + 2) < MV->left) {
                MV->left = *(s16 *)(e + 2);
            }
            if (*(s16 *)(e + 4) < MV->top) {
                MV->top = *(s16 *)(e + 4);
            }
            if (MV->right < *(s16 *)(e + 2) + r->w) {
                MV->right = *(s16 *)(e + 2) + r->w;
            }
            if (MV->bottom < *(s16 *)(e + 4) + r->h) {
                MV->bottom = *(s16 *)(e + 4) + r->h;
            }
        }
        if (x + st->unk50 < 0 || x >= 0x280 || y + st->unk54 < 0 || y >= 0x1C0) {
            continue;
        }
        if (r->id != 0 && x <= 0x140 && x + st->unk50 >= 0x140 && y <= 0xE0 && y + st->unk54 >= 0xE0) {
            if (D_00306590.unk3D != 0 || TRANSLATED) {
                c = r->nameE;
                n = 0x30;
            } else {
                c = r->name;
                n = 0x20;
            }
            t = MV->sub;
            for (i = 0; i < n; i++) {
                if (*c == 0) {
                    break;
                }
                *t++ = *c++ ^ 0xFF;
            }
            *t = 0;
            t = func_0010AA28(MV->sub, '\n');
            if (t != NULL) {
                *t = ' ';
            }
            d = MV->items;
            for (i = 0; i < 0x40; i++, d++) {
                if (*d == 0xFF) {
                    break;
                }
            }
            it = D_00724030;
            for (i = 0; i < 0x40; i++, it += 8) {
                if ((it[0] & 0x80) && *(u16 *)(it + 2) == r->id) {
                    *d++ = i;
                }
            }
            for (i = 0; i < 4; i++) {
                if (i == D_0048BF7D[0]) {
                    continue;
                }
                o = &D_00476DD0[i];
                sts = o->unkBA0;
                if ((sts & 0x4A0) && r->id == o->unk1E2 && MV->pstate[i] == 0xFF) {
                    MV->pstate[i] = 1;
                    continue;
                }
                if ((sts & 0x18) && r->id == o->unk1E2 && MV->pstate[i] == 0xFF) {
                    MV->pstate[i] = 2;
                }
            }
        }
        st->unk34 = func_006A9620(st, st->unk34);
        st->unk48++;
    }
    st->unk48++;
    func_006A7190(0);
    c = f->title;
    t = MV->title;
    n = strlen(c);
    for (i = 0; i < n; i++) {
        *t++ = *c++ ^ 0xFF;
    }
    *t = 0;
    c = f->name;
    t = MV->name;
    n = strlen(c);
    for (i = 0; i < n; i++) {
        *t++ = *c++ ^ 0xFF;
    }
    *t = 0;
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale) {
    s32 spB0;
    DrawObjFull *temp_a0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 var_a0;
    s16 var_a1_4;
    s32 temp_a2_3;
    s32 temp_a3_2;
    s32 temp_a6;
    s32 temp_s6;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a0_3;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_5;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_4;
    s32 var_s3;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_5;
    s8 *temp_v0_6;
    s8 *var_a0_2;
    s8 *var_s0_2;
    s8 *var_s0_3;
    s8 *var_s1;
    s8 *var_s4;
    s8 *var_v1_4;
    s8 temp_v0_5;
    s8 temp_v1_6;
    s8 temp_v1_7;
    s8 var_a0_4;
    u16 temp_v0_3;
    u16 temp_v0_4;
    u32 temp_v0_8;
    u32 temp_v0_9;
    u8 *temp_v0_7;
    u8 *var_a1_6;
    u8 *var_a2_3;
    u8 temp_a1;
    u8 temp_v1_2;
    u8 temp_v1_5;
    u8 *temp_a0_2;
    u8 *temp_a2_4;
    u8 *temp_a3;
    u8 *temp_s2;
    u8 *temp_s2_2;
    u8 *temp_v0;

    u8 *var_s0;

    var_a1 = 0;
    FIELD(D_0023BFB8, s8, 0xD8) = 0;
    FIELD(D_0023BFB8, s8, 0xF8) = 0;
    FIELD(D_0023BFB8, s16, 0x170) = 0;
    FIELD(D_0023BFB8, s16, 0x16C) = 0;
    FIELD(D_0023BFB8, s16, 0x172) = 0;
    FIELD(D_0023BFB8, s16, 0x16E) = 0;
    FIELD(D_0023BFB8, s16, 6) = -1;
    do {
        FIELD(((u8 *)D_0023BFB8 + var_a1), s8, 0x128) = 0xFF;
        var_a1 += 1;
    } while (var_a1 < 0x40);
    var_a1_2 = 0;
    do {
        FIELD(((u8 *)D_0023BFB8 + var_a1_2), s8, 0x168) = 0xFF;
        var_a1_2 += 1;
    } while (var_a1_2 < 4);
    if (FIELD((u8 *)&D_00720AA0, s32, 0x18) == 0) {
        return 0;
    }
    if (D_00306590.unk45 != 1) {
        return 0;
    }
    var_a2 = 0;
    if (D_0023BFB8 != NULL) {
        do {
            temp_v1 = var_a2 * 4;
            temp_v0 = (u8 *)D_0023BFB8 + temp_v1;
            temp_v0_2 = FIELD(temp_v0, s32, 0x78);
            if (temp_v0_2 != 0) {
                FIELD(temp_v0, s32, 0x78) = (s32)(temp_v0_2 - 1);
                if (FIELD(((u8 *)D_0023BFB8 + temp_v1), s32, 0x78) == 0) {
                    FIELD(((u8 *)D_0023BFB8 + var_a2), s8, 0x74) = 0;
                }
            }
            FIELD(((u8 *)D_0023BFB8 + var_a2), s8, 0x70) = 0;
            var_a2 += 1;
        } while (var_a2 < 4);
    }
    var_s4 = (s8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x78) + (floor * 0x5C));
    temp_s6 = func_00540A10((s32)FIELD(var_s4, u8, 0x40));
    var_s3 = 0;
    spB0 = (s32)FIELD(var_s4, u8, 0x42);
    var_s0 = (u8 *)(FIELD(var_s4, s32, 0x44) + D_00306620);
    func_006A71A0(0x80808080);
    var_s5 = 0;
    while (var_s5 < spB0) {
        if (F2_func_006B6A80() == 0) {
            temp_s2 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x74) + (FIELD(var_s0, u8, 0) * 0x58));
            temp_a1 = FIELD(temp_s2, u8, 1);
            if (temp_a1 != 0) {
                if ((FIELD(var_s4, u8, 0x40) != 0xFF) && (func_006AB470((s32)FIELD(var_s0, u8, 1), (s32)temp_a1) == 0)) {
                    if (temp_s6 != 0) {
                        func_006A7190(0);
                        var_a1_3 = 0;
                        if (D_0023BFB8 != NULL) {
                            do {
                                temp_a3 = (u8 *)D_0023BFB8 + var_a1_3;
                                if ((FIELD(temp_s2, u8, 1) == FIELD(temp_a3, u8, 0x74)) && (FIELD(((u8 *)D_0023BFB8 + (var_a1_3 * 4)), s32, 0x78) != 0)) {
                                    FIELD(temp_a3, s8, 0x70) = 1;
                                }
                                var_a1_3 += 1;
                            } while (var_a1_3 < 4);
                        }
                        goto block_35;
                    }
                } else {
                    if (D_00306590.unk1C == FIELD(temp_s2, u8, 1)) {
                        func_006A7190(2);
                    } else {
                        func_006A7190(1);
                    }
                    var_a1_3 = 0;
                    if (D_0023BFB8 != NULL) {
                        do {
                            temp_a3 = (u8 *)D_0023BFB8 + var_a1_3;
                            if ((FIELD(temp_s2, u8, 1) == FIELD(temp_a3, u8, 0x74)) && (FIELD(((u8 *)D_0023BFB8 + (var_a1_3 * 4)), s32, 0x78) != 0)) {
                                FIELD(temp_a3, s8, 0x70) = 1;
                            }
                            var_a1_3 += 1;
                        } while (var_a1_3 < 4);
                    }
                    goto block_35;
                }
            } else if ((temp_s6 != 0) && (FIELD(temp_s2, u16, 4) != 0) && (FIELD(temp_s2, u16, 6) != 0)) {
                func_006A7190(0);
                goto block_35;
            }
        } else {
            func_006A7190(0);
block_35:
            var_s3 += 1;
            temp_s2_2 = (u8 *)(FIELD((u8 *)&D_00720AA0, s32, 0x74) + (FIELD(var_s0, u8, 0) * 0x58));
            if (FIELD(var_s4, u8, 0x40) == 0xFF) {
                var_a1_4 = FIELD(var_s4, s16, 0x52);
                var_a0 = FIELD(var_s4, s16, 0x50);
            } else {
                var_a0 = ox + (s32)((f32)FIELD(var_s0, s16, 2) * scale);
                var_a1_4 = oy + (s32)((f32)FIELD(var_s0, s16, 4) * scale);
            }
            func_006A7170((s32)var_a0, (s32)var_a1_4);
            temp_v1_2 = FIELD(temp_s2_2, u8, 0);
            var_v0 = temp_v1_2 & 3;
            if ((s32)temp_v1_2 < 0) {
                var_v1 = var_v0 << 8;
                if (var_v0 != 0) {
                    var_v0 -= 4;
                    goto block_41;
                }
            } else {
block_41:
                var_v1 = var_v0 << 8;
            }
            FIELD((u8 *)&D_00720AA0, s32, 0x7C) = (s32)(FIELD(temp_s2_2, u8, 2) + var_v1);
            FIELD((u8 *)&D_00720AA0, s32, 0x80) = (s32)(FIELD(temp_s2_2, u8, 3) + (((u8)FIELD(temp_s2_2, u8, 0) >> 2) << 8));
            FIELD((u8 *)&D_00720AA0, s32, 0x8C) = (s32)FIELD(temp_s2_2, u16, 4);
            FIELD((u8 *)&D_00720AA0, s32, 0x90) = (s32)FIELD(temp_s2_2, u16, 6);
            temp_v0_3 = FIELD(temp_s2_2, u16, 4);
            if ((s32)temp_v0_3 >= 0) {
                var_f0 = (f32)temp_v0_3;
            } else {
                var_f0 = 2.0f * (f32)((temp_v0_3 >> 1) | (temp_v0_3 & 1));
            }
            temp_f1 = var_f0 * scale;
            if (!(temp_f1 >= 2.1474836e9f)) {
                var_v1_2 = (s32)temp_f1;
            } else {
                var_v1_2 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
            }
            FIELD((u8 *)&D_00720AA0, s32, 0x50) = var_v1_2;
            temp_v0_4 = FIELD(temp_s2_2, u16, 6);
            if ((s32)temp_v0_4 >= 0) {
                var_f0_2 = (f32)temp_v0_4;
            } else {
                var_f0_2 = 2.0f * (f32)((temp_v0_4 >> 1) | (temp_v0_4 & 1));
            }
            temp_f1_2 = var_f0_2 * scale;
            if (!(temp_f1_2 >= 2.1474836e9f)) {
                var_v1_3 = (s32)temp_f1_2;
            } else {
                var_v1_3 = (s32)(temp_f1_2 - 2.1474836e9f) | 0x80000000;
            }
            FIELD((u8 *)&D_00720AA0, s32, 0x54) = var_v1_3;
            if (var_s3 == 1) {
                FIELD(D_0023BFB8, s16, 0x16C) = (s16)FIELD(var_s0, s16, 2);
                FIELD(D_0023BFB8, s16, 0x16E) = (s16)FIELD(var_s0, s16, 4);
                FIELD(D_0023BFB8, s16, 0x170) = (s16)(FIELD(var_s0, s16, 2) + FIELD(temp_s2_2, u16, 4));
                FIELD(D_0023BFB8, s16, 0x172) = (s16)(FIELD(var_s0, s16, 4) + FIELD(temp_s2_2, u16, 6));
            } else {
                temp_v1_3 = FIELD(var_s0, s16, 2);
                if (temp_v1_3 < FIELD(D_0023BFB8, s16, 0x16C)) {
                    FIELD(D_0023BFB8, s16, 0x16C) = temp_v1_3;
                }
                temp_v1_4 = FIELD(var_s0, s16, 4);
                if (temp_v1_4 < FIELD(D_0023BFB8, s16, 0x16E)) {
                    FIELD(D_0023BFB8, s16, 0x16E) = temp_v1_4;
                }
                temp_a2 = FIELD(var_s0, s16, 2) + FIELD(temp_s2_2, u16, 4);
                if (FIELD(D_0023BFB8, s16, 0x170) < temp_a2) {
                    FIELD(D_0023BFB8, s16, 0x170) = temp_a2;
                }
                temp_a2_2 = FIELD(var_s0, s16, 4) + FIELD(temp_s2_2, u16, 6);
                if (FIELD(D_0023BFB8, s16, 0x172) < temp_a2_2) {
                    FIELD(D_0023BFB8, s16, 0x172) = temp_a2_2;
                }
            }
            temp_a3_2 = var_a0 + FIELD((u8 *)&D_00720AA0, s32, 0x50);
            if ((temp_a3_2 >= 0) && (var_a0 < 0x280)) {
                temp_a2_3 = var_a1_4 + FIELD((u8 *)&D_00720AA0, s32, 0x54);
                if ((temp_a2_3 >= 0) && (var_a1_4 < 0x1C0)) {
                    temp_v1_5 = FIELD(temp_s2_2, u8, 1);
                    if ((temp_v1_5 != 0) && (var_a0 < 0x141) && (temp_a3_2 >= 0x140) && (var_a1_4 < 0xE1) && (temp_a2_3 >= 0xE0)) {
                        FIELD(D_0023BFB8, s16, 6) = (s16)temp_v1_5;
                        var_a0_2 = (s8 *)((u8 *)temp_s2_2 + 0x28);
                        if (D_00306590.unk3D == 0) {
                            var_a0_2 = (s8 *)((u8 *)temp_s2_2 + 8);
                            var_a1_5 = 0x20;
                        } else {
                            var_a1_5 = 0x30;
                        }
                        var_a2_2 = 0;
                        var_v1_4 = (s8 *)((u8 *)D_0023BFB8 + 0xF8);
loop_79:
                        if (var_a2_2 < var_a1_5) {
                            temp_v0_5 = *var_a0_2;
                            if (temp_v0_5 != 0) {
                                var_a0_2 += 1;
                                *var_v1_4 = temp_v0_5 ^ 0xFF;
                                var_a2_2 += 1;
                                var_v1_4 += 1;
                                goto loop_79;
                            }
                        }
                        *var_v1_4 = 0;
                        temp_v0_6 = (s8 *)(func_0010AA28((const char *)((u8 *)D_0023BFB8 + 0xF8), 0xA));
                        if (temp_v0_6 != NULL) {
                            *temp_v0_6 = 0x20;
                        }
                    }
                    var_a2_3 = D_00724030;
                    var_a0_3 = 0;
                    var_a1_6 = (u8 *)D_0023BFB8 + 0x128;
loop_85:
                    if (var_a0_3 < 0x40) {
                        if (*var_a1_6 != 0xFF) {
                            var_a0_3 += 1;
                            var_a1_6 += 1;
                            goto loop_85;
                        }
                    }
                    var_a0_4 = 0;
                    do {
                        if ((FIELD(var_a2_3, u8, 0) & 0x80) && (FIELD(var_a2_3, u16, 2) == FIELD(temp_s2_2, u8, 1))) {
                            *var_a1_6 = var_a0_4;
                            var_a1_6 += 1;
                        }
                        var_a0_4 += 1;
                        var_a2_3 += 8;
                    } while (var_a0_4 < 0x40);
                    var_v1_5 = 0;
                    do {
                        if (var_v1_5 != D_0048BF60.unk1D) {
                            temp_a0 = &D_00476DD0[var_v1_5];
                            temp_a6 = temp_a0->unkBA0;
                            var_a2_4 = temp_a6 & 8;
                            if (temp_a6 & 0x70) {
                                if ((FIELD(temp_s2_2, u8, 1) == temp_a0->unk1E2) && (temp_a2_4 = (u8 *)D_0023BFB8 + var_v1_5, (FIELD(temp_a2_4, u8, 0x168) == 0xFF))) {
                                    FIELD(temp_a2_4, u8, 0x168) = 1;
                                } else {
                                    var_a2_4 = temp_a6 & 8;
                                    goto block_98;
                                }
                            } else {
block_98:
                                if ((var_a2_4 != 0) && (FIELD(temp_s2_2, u8, 1) == temp_a0->unk1E2)) {
                                    temp_a0_2 = (u8 *)D_0023BFB8 + var_v1_5;
                                    if (FIELD(temp_a0_2, u8, 0x168) == 0xFF) {
                                        FIELD(temp_a0_2, u8, 0x168) = 2;
                                    }
                                }
                            }
                        }
                        var_v1_5 += 1;
                    } while (var_v1_5 < 4);
                    temp_v0_7 = func_006A9620((MapState *)&D_00720AA0, FIELD((u8 *)&D_00720AA0, u8 *, 0x34));
                    FIELD((u8 *)&D_00720AA0, s32, 0x48) += 1;
                    FIELD((u8 *)&D_00720AA0, u8 *, 0x34) = temp_v0_7;
                }
            }
        }
        var_s0 = (u8 *)((u8 *)var_s0 + 6);
        var_s5 += 1;
    }
    FIELD((u8 *)&D_00720AA0, s32, 0x48) += 1;
    FIELD((u8 *)&D_00720AA0, u8 *, 0x34) = (u8 *) FIELD((u8 *)&D_00720AA0, u8 *, 0x34);
    func_006A7190(0);
    var_s1 = var_s4 + 0x20;
    var_s0_2 = (s8 *)((u8 *)D_0023BFB8 + 0xD8);
    temp_v0_8 = strlen((const char *)var_s1);
    var_a0_5 = 0;
    while (var_a0_5 < (s32)temp_v0_8) {
        var_a0_5 += 1;
        temp_v1_6 = *var_s1 ^ 0xFF;
        var_s1 += 1;
        *var_s0_2 = temp_v1_6;
        var_s0_2 += 1;
    }
    *var_s0_2 = 0;
    var_s0_3 = (s8 *)((u8 *)D_0023BFB8 + 0xB8);
    temp_v0_9 = strlen((const char *)var_s4);
    var_a0_6 = 0;
    while (var_a0_6 < (s32)temp_v0_9) {
        var_a0_6 += 1;
        temp_v1_7 = *var_s4 ^ 0xFF;
        var_s4 += 1;
        *var_s0_3 = temp_v1_7;
        var_s0_3 += 1;
    }
    *var_s0_3 = 0;
    return 0;
}
#endif
#endif
#undef MV

/* A door of a room's (func_006AB240 lists them, 8 bytes each). */
typedef struct {
    s16 x;              /* 0x0: (-1, -1: none) */
    s16 y;              /* 0x2 */
    u8 type;            /* 0x4: bits 4-7 its kind (2, 3, 5, 6 arrows by their way; 4 wide; 7),
                           bit 4 ... */
    u8 to;              /* 0x5: where it leads */
    u8 unk6[2];
} MapDoor;

/* A flat triangle (func_00193E00). */
typedef struct {
    s16 xy[3][2];
    u32 color;
} MapTri3;

extern u8 D_0048AC10[];         /* the scene's data: + 0x3A0, by room, 12 bytes (u16 doors
                                   known, u16 doors unlocked, a bit each) */
extern f32 D_00239D4C;
extern f32 D_00239D30;          /* 2 pi */
void func_00193E00(MapTri3 *t);
void func_001AE9C0(s32 id, s32 on);
s32 func_001AAE10(MapRect2D *r);
void func_00191610(f32 *v, f32 angle);

/* Whether room was seen (part unused). */
#ifdef NON_MATCHING   /* if (x) return 1; return 0; folds into sltu */
#ifndef VERSION_F2
s32 func_006AB470(s32 part, s32 room) {
    MapData *m = &D_00720990;

    if (D_00720990.loaded != 0) {
        if (m->seen[room] != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006AB470(s32 part, s32 room) {
    if (FIELD((u8 *)&D_00720990, s32, 0) == 0) {
        return 0;
    }
    return FIELD((FIELD((u8 *)&D_00720990, s32, 0x18) + room), u8, 0) != 0;
}
#endif
#endif

/* Map part i's doors (their count in *n); with no n, marks them all seen and gives NULL. */
MapDoor *func_006AB240(s32 i, s32 *n);
#ifdef NON_MATCHING   /* register allocation */
MapDoor *func_006AB240(s32 i, s32 *n) {
    s32 cnt;
    s32 k;
    MapData *m = &D_00720990;
    MapDoor *d;
    s32 *r;

    if (n != NULL) {
        *n = 0;
    }
    if (m->loaded == 0) {
        return NULL;
    }
    r = m->rooms;
    for (k = 0; k < i; k++) {
        d = (MapDoor *)(r + 1);
        r = (s32 *)(d + r[0]);
    }
    if ((u8 *)r >= m->end) {
        return NULL;
    } else {
        d = (MapDoor *)(r + 1);
    }
    cnt = r[0];
    if (d == NULL) {
        return NULL;
    }
    if (n != NULL) {
        *n = cnt;
        return d;
    }
    for (k = 0; k < cnt; k++, d++) {
        d->unk6[0] = 1;
    }
    return NULL;
}
#endif

/* Draws the floor's doors over its picture: for each visited room part, each of its doors once
   (by where it leads; ours always): an arrow (kinds 2, 3, 5, 6, turned by the kind) or a bar,
   yellow when locked, red when unlocked and known, blue when unlocked. */
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale) {
    MapState *st = &D_00720AA0;
    MapFloor *f;
    MapRoom *r;
    MapDoor *d;
    u8 *e;
    u8 seen[0x80];
    MapTri3 tri;
    MapRect2D rect;
    f32 p[4][3];
    s32 nparts;
    s32 n;
    s32 k;
    s32 j;
    s32 t;
    s32 type;
    s32 ok;
    s32 ang;
    u16 known;
    u16 open;
    s16 sox;
    s16 soy;
    s16 sx;
    s16 cx;
    s16 cy;
    f32 w8;
    f32 w3;
    f32 w7;
    f32 w16;
    f32 z;
    f32 w;
    f32 h;
    f32 a;
    u32 color;

    if (D_00720AA0.unk18 == NULL || D_00306590.unk45 != 1) {
        return;
    }
    func_001AE9C0(0x6C, 0);
    f = st->floors;
    f += floor;
    e = f->parts + D_00306590.mapBuf;
    nparts = f->nparts;
    for (t = 0x7F; t >= 0; t--) {
        seen[t] = 0xFF;
    }
    soy = oy;
    sx = (s32)(D_00239D4C * (f32)ox);
    sox = ox;
    w8 = 8.0f * scale;
    w3 = 3.0f * scale;
    w7 = 7.0f * scale;
    w16 = 16.0f * scale;
    ang = 0;
    for (k = 0; k < nparts; k++, e += 6) {
        if (e[0] == 0) {
            continue;
        }
        r = &st->rooms[e[0]];
        if (func_006AB470(e[1], r->id) == 0) {
            continue;
        }
        known = *(u16 *)(D_0048AC10 + 0x3A0 + r->id * 12);
        open = *(u16 *)(D_0048AC10 + 0x3A2 + r->id * 12);
        d = func_006AB240(e[1], &n);
        for (j = 0; j < n; j++, d++, open >>= 1, known >>= 1) {
            if (d->x == -1 && d->y == -1) {
                continue;
            }
            ok = 0;
            for (t = 0; t < 0x80; t++) {
                if (seen[t] == 0xFF) {
                    seen[t] = d->to;
                    ok = 1;
                    break;
                }
                if (r->id != D_00306590.unk1C && seen[t] == d->to) {
                    break;
                }
            }
            if (!ok) {
                continue;
            }
            type = (u8)((d->type & 0xF0) >> 4);
            if (type == 7 || type == 6 || type == 5 || type == 3 || type == 2) {
                if (!(open & 1)) {
                    if (type == 7) {
                        continue;
                    }
                    color = 0xFFFFFF00;
                } else if (type == 7) {
                    type = 0;
                    goto bar;
                } else if (known & 1) {
                    color = 0xFFFF0000;
                } else {
                    color = 0xFF0000FF;
                }
                /* an arrow: a w x h box turned by the kind, as two triangles */
                z = f->zoom / 6.0f;
                w = w8 * z;
                if (w < 2.0f) {
                    w = 2.0f;
                }
                h = w3 * z;
                if (h < 1.0f) {
                    h = 1.0f;
                }
                tri.color = color;
                cx = (s32)(D_00239D4C * ((d->x + 1) * scale));
                cy = (s32)((d->y - 1) * scale);
                p[0][0] = -(w / 2.0f);
                p[0][1] = -(h / 2.0f);
                p[0][2] = 0.0f;
                p[1][0] = p[0][0] + w;
                p[1][1] = p[0][1];
                p[1][2] = 0.0f;
                p[2][0] = p[0][0];
                p[2][1] = p[0][1] + h;
                p[2][2] = 0.0f;
                p[3][0] = p[0][0] + w;
                p[3][1] = p[0][1] + h;
                p[3][2] = 0.0f;
                switch (type) {
                case 6:
                    ang = 0xF000;
                    break;
                case 5:
                    ang = 0x1000;
                    break;
                case 3:
                    ang = 0xE000;
                    break;
                case 2:
                    ang = 0x2000;
                    break;
                }
                a = (D_00239D30 * (f32)(u32)(ang & 0xFFFF)) / 65536.0f;
                func_00191610(p[0], a);
                func_00191610(p[1], a);
                func_00191610(p[2], a);
                func_00191610(p[3], a);
                for (t = 0; t < 2; t++) {
                    tri.xy[0][0] = sx + ((s16)(s32)p[t][0] + cx);
                    tri.xy[0][1] = soy + ((s16)(s32)p[t][1] + cy);
                    tri.xy[1][0] = sx + ((s16)(s32)p[t + 1][0] + cx);
                    tri.xy[1][1] = soy + ((s16)(s32)p[t + 1][1] + cy);
                    tri.xy[2][0] = sx + ((s16)(s32)p[t + 2][0] + cx);
                    tri.xy[2][1] = soy + ((s16)(s32)p[t + 2][1] + cy);
                    if (tri.xy[1][0] < 0 || tri.xy[0][0] >= 0x280 ||
                        tri.xy[1][1] < 0 || tri.xy[0][1] >= 0x1C0) {
                        break;
                    }
                    func_00193E00(&tri);
                }
                continue;
            }
            if (d->type & 0x10) {
                /* a narrow upright bar */
                z = f->zoom / 6.0f;
                cx = (s32)((d->x + 1) * scale);
                cy = (s32)((d->y - 1) * scale);
                w = w3 * z;
                h = w7 * z;
            } else {
bar:
                z = f->zoom / 6.0f;
                w = ((u8)type == 4 ? w16 : w8) * z;
                h = w3 * z;
                cx = (s32)(d->x * scale);
                cy = (s32)(d->y * scale);
            }
            if (w < 2.0f) {
                w = 2.0f;
            }
            if (h < 1.0f) {
                h = 1.0f;
            }
            rect.x0 = cx + sox;
            rect.y0 = cy + soy;
            rect.x1 = rect.x0 + (s16)(s32)w;
            rect.y1 = rect.y0 + (s16)(s32)h;
            if (rect.x1 < 0 || rect.x0 >= 0x280 || rect.y1 < 0 || rect.y0 >= 0x1C0) {
                continue;
            }
            if (!(open & 1)) {
                rect.color = 0xFFFFFF00;
            } else if (known & 1) {
                rect.color = 0xFFFF0000;
            } else {
                rect.color = 0xFF0000FF;
            }
            func_001AAE10(&rect);
        }
    }
    func_001AE9C0(0x6C, 1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale) {
    u8 frame[0x210];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    f32 var_f5;
    f32 var_f6;
    s16 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a4;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_3;
    s64 temp_s0;
    s64 temp_s3;
    s64 temp_s4;
    s64 temp_s5;
    s64 var_a0_2;
    s64 var_v1_2;
    u16 var_fp;
    u16 var_s7;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 *temp_s2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1;
    u8 *var_s1;

    u8 *var_s6;

    FIELD(frame, u8 *, 0x100) = (u8 *)&D_00720AA0;
    if ((D_00720AB8 != 0) && (D_00306590.unk45 == 1)) {
        func_001AE9C0(0x6C, 0);
        var_a1 = 0x7F;
        temp_s2 = (u8 *)(FIELD(FIELD(frame, u8 *, 0x100), s32, 0x78) + (floor * 0x5C));
        var_s6 = (u8 *)(FIELD(temp_s2, s32, 0x44) + D_00306620);
        FIELD(frame, s32, 0x110) = (s32)FIELD(temp_s2, u8, 0x42);
        do {
            temp_v0 = (u8 *)(var_a1 + (s32)frame);
            var_a1 -= 1;
            FIELD(temp_v0, s8, 0x140) = 0xFF;
        } while (var_a1 >= 0);
        temp_s0 = (s16)((s64)oy);
        FIELD(frame, s32, 0xC0) = 0;
        FIELD(frame, s32, 0xD0) = (s32)ox;
        temp_f24 = 8.0f * scale;
        temp_f23 = 3.0f * scale;
        temp_s5 = (s16)((s32)(D_00239D4C * (f32)ox));
        while (FIELD(frame, s32, 0xC0) < FIELD(frame, s32, 0x110)) {
            temp_v0_2 = (u8 *)(FIELD(FIELD(frame, u8 *, 0x100), s32, 0x74) + (FIELD(var_s6, u8, 0) * 0x58));
            FIELD(frame, u8 *, 0xF0) = temp_v0_2;
            if (func_006AB470((s32)FIELD(var_s6, u8, 1), (s32)FIELD(temp_v0_2, u8, 1)) != 0) {
                temp_v0_3 = (u8 *)(u8 *)&D_0048AC10 + (FIELD(FIELD(frame, u8 *, 0xF0), u8, 1) * 0xC);
                var_s7 = FIELD(temp_v0_3, u16, 0x3A0);
                var_fp = FIELD(temp_v0_3, u16, 0x3A2);
                var_s1 = (u8 *)(func_006AB240((s32)FIELD(var_s6, u8, 1), (s32 *)(frame + 0x20C)));
                FIELD(frame, s32, 0x120) = 0;
                while (FIELD(frame, s32, 0x120) < FIELD(frame, s32, 0x20C)) {
                    temp_v0_4 = FIELD(var_s1, s16, 0);
                    if ((temp_v0_4 != -1) || (FIELD(var_s1, s16, 2) != -1)) {
                        var_a4 = 0;
loop_15:
                        temp_v1 = (u8 *)(var_a4 + (s32)frame);
                        if (var_a4 < 0x80) {
                            temp_a1 = FIELD(temp_v1, u8, 0x140);
                            if (temp_a1 == 0xFF) {
                                FIELD(temp_v1, u8, 0x140) = (u8)FIELD(var_s1, u8, 5);
                                temp_a1_2 = FIELD(var_s1, u8, 4);
                                var_v1 = ((s32)(temp_a1_2 & 0xF0) >> 4) & 0xFF;
                                if (var_v1 != 5) {
                                    if (var_v1 != 7) {
                                        var_a0 = var_fp & 0xFFFF;
                                        if (var_v1 != 6) {
                                            if ((var_v1 != 3) && (var_v1 != 2)) {
                                                if (temp_a1_2 & 0x10) {
                                                    temp_f2 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                                    var_f3 = temp_f23 * temp_f2;
                                                    var_f2 = 7.0f * scale * temp_f2;
                                                    var_a0_2 = (s16)((s32)((f32)(temp_v0_4 + 1) * scale));
                                                    var_v1_2 = (s64)(s32)((f32)(FIELD(var_s1, s16, 2) - 1) * scale) << 0x30;
                                                } else {
                                                    if ((var_v1 & 0xFF) == 4) {
                                                        var_f0 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                                        var_f3 = 16.0f * scale * var_f0;
                                                    } else {
                                                        var_f0 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                                        var_f3 = temp_f24 * var_f0;
                                                    }
                                                    var_f2 = temp_f23 * var_f0;
                                                    var_v1_2 = (s64)(s32)((f32)FIELD(var_s1, s16, 2) * scale) << 0x30;
                                                    var_a0_2 = (s16)((s32)((f32)temp_v0_4 * scale));
                                                    goto block_65;
                                                }
                                                goto block_65;
                                            }
                                            goto block_23;
                                        }
                                        goto block_24;
                                    }
block_23:
                                    var_a0 = var_fp & 0xFFFF;
block_24:
                                    if (var_a0 & 1) {
                                        if (var_v1 == 7) {
                                            var_v1 = 0;
                                            if ((var_v1 & 0xFF) == 4) {
                                                var_f0 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                                var_f3 = 16.0f * scale * var_f0;
                                            } else {
                                                var_f0 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                                var_f3 = temp_f24 * var_f0;
                                            }
                                            var_f2 = temp_f23 * var_f0;
                                            var_v1_2 = (s64)(s32)((f32)FIELD(var_s1, s16, 2) * scale) << 0x30;
                                            var_a0_2 = (s16)((s32)((f32)temp_v0_4 * scale));
                                            goto block_65;
                                        }
                                        if (var_s7 & 0xFFFF & 1) {
                                            var_a0_3 = 0xFFFF0000;
                                        } else {
                                            var_a0_3 = 0xFF0000FF;
                                        }
                                        goto block_32;
                                    }
                                    var_a0_3 = -0x100;
                                    if (var_v1 != 7) {
block_32:
                                        FIELD(frame, s32, 0x13C) = var_a0_3;
                                        temp_f1 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                        var_f6 = temp_f24 * temp_f1;
                                        var_f5 = temp_f23 * temp_f1;
                                        if (var_f6 < 2.0f) {
                                            var_f6 = 2.0f;
                                        }
                                        if (var_f5 < 1.0f) {
                                            var_f5 = 1.0f;
                                        }
                                        temp_f4 = -(var_f6 / 2.0f);
                                        FIELD(frame, f32, 0x1F0) = temp_f4;
                                        temp_f1_2 = -(var_f5 / 2.0f);
                                        FIELD(frame, f32, 0x1F4) = temp_f1_2;
                                        FIELD(frame, s32, 0x1F8) = 0;
                                        temp_s3 = (s16)((s32)((f32)(FIELD(var_s1, s16, 2) - 1) * scale));
                                        FIELD(frame, f32, 0x1E0) = FIELD(frame, f32, 0x1F0) + var_f6;
                                        FIELD(frame, f32, 0x1E4) = temp_f1_2;
                                        FIELD(frame, s32, 0x1E8) = 0;
                                        FIELD(frame, f32, 0x1D0) = temp_f4;
                                        temp_s4 = (s16)((s32)(D_00239D4C * ((f32)(FIELD(var_s1, s16, 0) + 1) * scale)));
                                        FIELD(frame, f32, 0x1D4) = FIELD(frame, f32, 0x1F4) + var_f5;
                                        FIELD(frame, s32, 0x1D8) = 0;
                                        FIELD(frame, f32, 0x1C0) = FIELD(frame, f32, 0x1F0) + var_f6;
                                        FIELD(frame, f32, 0x1C4) = FIELD(frame, f32, 0x1F4) + var_f5;
                                        FIELD(frame, s32, 0x1C8) = 0;
                                        if (var_v1 != 6) {
                                            var_v0 = 0x1000;
                                            if (var_v1 != 5) {
                                                var_v0 = 0xE000;
                                                if (var_v1 != 3) {
                                                    var_v0 = 0x2000;
                                                    if (var_v1 == 2) {
                                                        goto block_45;
                                                    }
                                                } else {
                                                    goto block_45;
                                                }
                                            } else {
                                                goto block_45;
                                            }
                                        } else {
                                            var_v0 = 0xF000;
block_45:
                                            FIELD(frame, s32, 0xE0) = var_v0;
                                        }
                                        temp_v0_5 = FIELD(frame, s32, 0xE0) & 0xFFFF;
                                        if (temp_v0_5 >= 0) {
                                            var_f2_2 = (f32)temp_v0_5;
                                        } else {
                                            var_f2_2 = 2.0f * (f32)(((u32)temp_v0_5 >> 1) | (temp_v0_5 & 1));
                                        }
                                        temp_f26 = (D_00239D30 * var_f2_2) / 65536.0f;
                                        func_00191610((f32 *)(frame + 0x1F0), temp_f26);
                                        func_00191610((f32 *)(frame + 0x1E0), temp_f26);
                                        func_00191610((f32 *)(frame + 0x1D0), temp_f26);
                                        func_00191610((f32 *)(frame + 0x1C0), temp_f26);
                                        FIELD(frame, s16, 0x130) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1F0) + temp_s4);
                                        FIELD(frame, s16, 0x132) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1F4) + temp_s3);
                                        FIELD(frame, s16, 0x134) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1E0) + temp_s4);
                                        FIELD(frame, s16, 0x136) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1E4) + temp_s3);
                                        FIELD(frame, s16, 0x138) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1D0) + temp_s4);
                                        FIELD(frame, s16, 0x13A) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1D4) + temp_s3);
                                        if ((FIELD(frame, s16, 0x134) >= 0) && (FIELD(frame, s16, 0x130) < 0x280) && (FIELD(frame, s16, 0x136) >= 0) && (FIELD(frame, s16, 0x132) < 0x1C0)) {
                                            func_00193E00((MapTri3 *)(frame + 0x130));
                                            FIELD(frame, s16, 0x130) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1E0) + temp_s4);
                                            FIELD(frame, s16, 0x132) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1E4) + temp_s3);
                                            FIELD(frame, s16, 0x134) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1D0) + temp_s4);
                                            FIELD(frame, s16, 0x136) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1D4) + temp_s3);
                                            FIELD(frame, s16, 0x138) = temp_s5 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1C0) + temp_s4);
                                            FIELD(frame, s16, 0x13A) = temp_s0 + ((s16)(s64)(s32)FIELD(frame, f32, 0x1C4) + temp_s3);
                                            if ((FIELD(frame, s16, 0x134) >= 0) && (FIELD(frame, s16, 0x130) < 0x280) && (FIELD(frame, s16, 0x136) >= 0) && (FIELD(frame, s16, 0x132) < 0x1C0)) {
                                                func_00193E00((MapTri3 *)(frame + 0x130));
                                            }
                                        }
                                    }
                                } else {
                                    temp_f2_2 = (f32)FIELD(temp_s2, s16, 0x48) / 6.0f;
                                    var_f3 = temp_f23 * temp_f2_2;
                                    var_f2 = 22.0f * scale * temp_f2_2;
                                    var_a0_2 = (s16)((s32)((f32)(temp_v0_4 + 1) * scale));
                                    var_v1_2 = (s64)(s32)((f32)(FIELD(var_s1, s16, 2) - 1) * scale) << 0x30;
block_65:
                                    if (var_f3 < 2.0f) {
                                        var_f3 = 2.0f;
                                    }
                                    if (var_f2 < 1.0f) {
                                        var_f2 = 1.0f;
                                    }
                                    FIELD(frame, s16, 0x200) = var_a0_2 + FIELD(frame, s32, 0xD0);
                                    FIELD(frame, s16, 0x202) = (var_v1_2 >> 0x30) + temp_s0;
                                    FIELD(frame, s16, 0x204) = FIELD(frame, s16, 0x200) + (s16)(s64)(s32)var_f3;
                                    FIELD(frame, s16, 0x206) = FIELD(frame, s16, 0x202) + (s16)(s64)(s32)var_f2;
                                    if ((FIELD(frame, s16, 0x204) >= 0) && (FIELD(frame, s16, 0x200) < 0x280) && (FIELD(frame, s16, 0x206) >= 0) && (FIELD(frame, s16, 0x202) < 0x1C0)) {
                                        var_v1_3 = -0x100;
                                        if (var_fp & 0xFFFF & 1) {
                                            if (var_s7 & 0xFFFF & 1) {
                                                var_v1_3 = 0xFFFF0000;
                                            } else {
                                                var_v1_3 = 0xFF0000FF;
                                            }
                                        }
                                        FIELD(frame, s32, 0x208) = var_v1_3;
                                        func_001AAE10((MapRect2D *)(frame + 0x200));
                                    }
                                }
                            } else if ((FIELD(FIELD(frame, u8 *, 0xF0), u8, 1) == D_00306590.unk1C) || (temp_a1 != FIELD(var_s1, u8, 5))) {
                                var_a4 += 1;
                                goto loop_15;
                            }
                        }
                    }
                    var_fp = (var_fp >> 1) & 0xFFFF;
                    var_s7 = (var_s7 >> 1) & 0xFFFF;
                    var_s1 = (u8 *)((u8 *)var_s1 + 8);
                    FIELD(frame, s32, 0x120) += 1;
                }
            }
            var_s6 = (u8 *)((u8 *)var_s6 + 6);
            FIELD(frame, s32, 0xC0) += 1;
        }
        func_001AE9C0(0x6C, 1);
    }
}
#endif
#endif

/* The floor the player stands on (by its room and height). */
s32 func_006A87D0(DrawObjFull *o) {
    return func_006A8860(o->unk1E2, o->unk38[1]);
}

/* The next floor after the shown one (wrapping over the 16 records) with another level that is
   shown; -1 if none. */
s32 func_006A87F0(void) {
    s32 n;
    s32 i;
    u8 *cur;
    MapView *v;

    v = D_0023BFB8;
    n = 0;
    i = v->floor;
    cur = &v->unk37;

    for (; n < 16; n++) {
        i++;
        if (i >= 16) {
            i -= 16;
        }
        if (v->level[i] != *cur && v->level[i] != 0xFF) {
            return i;
        }
    }
    return -1;
}
extern f32 D_00239CF0;              /* the zoom's speed */

#define MV ((MapView *)D_0023BFB8)

/* The map screen's input each frame (closed when the player is gone): while it opens, holding
   the map button for 10 frames keeps it (else the button opens the files); the floor we are on
   picked; then L1/R1 cycle the floors, the left stick up/down zooms (0.5, 1, 1.5), the right
   stick pans within the floor's extent, X picks another floor, triangle closes. */
void func_006B38E0(void);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006B38E0(void) {
    MapScreen *m = &D_00720BE0;
    DrawObjFull *o = &D_00476DD0[D_0023BFBC[5]];
    u16 btn;
    s32 i;
    s16 ox;
    s16 oy;
    s16 x0;
    s16 y0;

    if (o->act[0] != 1) {
        func_006AE930();
        return;
    }
    MV->frames++;
    switch (MV->state) {
    case 0:
        break;
    case 1:
        func_006A6D60(MV);
        if (D_0023BB98 == 1) {
            MV->state = 0;
        } else if ((m->held & 0xF30) == 0x200) {
            MV->hold++;
            if (MV->hold >= 10) {
                MV->hold = 0;
                MV->wait = 0;
                MV->state = 2;
                D_0048BF60.unk1E[0] = 0;
                MV->zoomStep = 1;
                func_006B95C0();
            }
        } else {
            D_00476DD0[D_0048BF60.unk1D].unkBA0 |= GAME(0x8000, 0x40000000);
            MV->hold = 0;
            MV->wait = 0;
            MV->state = 0;
            func_006B95C0();
            MV->zoomStep = 1;
        }
        break;
    case 2:
        func_006A6D60(MV);
        if ((m->held & 0x200) && !(m->held & 0xD20)) {
            MV->floor = func_006A87D0(o);
            if (MV->floor == 0xFF) {
                func_006AE930();
            }
            MV->here = MV->floor;
        } else {
            func_006AE930();
        }
        return;
    }
    switch (MV->phase) {
    case 0:
        btn = m->pad;
        if (btn & 0x10) {
            func_006AE930();
            return;
        }
        if (MV->nused >= 2 && (btn & 0x20)) {
            MV->phase = 2;
            return;
        }
        if (MV->nrooms != 0) {
            if (btn & 0x400) {
                func_001B6E80(10, 0);
                i = MV->floor;
                for (;;) {
                    if (i == MV->nrooms - 1) {
                        i = 0;
                    } else {
                        i++;
                    }
                    if (MV->group != MV->unk48[i]) {
                        continue;
                    }
                    if (func_00540A10(MV->unk48[i])) {
                        break;
                    }
                    if (i == MV->floor) {
                        break;
                    }
                }
                MV->floor = i;
                return;
            }
            if (btn & 0x800) {
                func_001B6E80(10, 0);
                i = MV->floor;
                for (;;) {
                    if (i == 0) {
                        i = MV->nrooms - 1;
                    } else {
                        i--;
                    }
                    if (MV->group != MV->unk48[i]) {
                        continue;
                    }
                    if (func_00540A10(MV->unk48[i])) {
                        break;
                    }
                    if (i == MV->floor) {
                        break;
                    }
                }
                MV->floor = i;
                return;
            }
        }
        if (MV->wait != 0) {
            MV->wait--;
        } else if (m->ly != 0) {
            if (m->ly < -0x40 && MV->zoomStep != 2) {
                MV->zoomDir = 0;
                MV->phase++;
                return;
            }
            if (!(m->ly < 0x41) && MV->zoomStep != 0) {
                MV->zoomDir = 1;
                MV->phase++;
                return;
            }
        }
        ox = MV->panX;
        oy = MV->panY;
        if (m->ry != 0) {
            if (m->ry < -0x40) {
                MV->panY -= (s32)(4.0f * ((u16)m->rmag / 127.0f));
            } else if (!(m->ry < 0x41)) {
                MV->panY += (s32)(4.0f * ((u16)m->rmag / 127.0f));
            }
        }
        if (m->rx != 0) {
            if (m->rx < -0x40) {
                MV->panX -= (s32)(4.0f * ((u16)m->rmag / 127.0f));
            } else if (!(m->rx < 0x41)) {
                MV->panX += (s32)(4.0f * ((u16)m->rmag / 127.0f));
            }
        }
        if (ox == MV->panX && oy == MV->panY) {
            return;
        }
        x0 = 0x140 - (s32)(1.5f * MV->panX) - (s32)(1.5f * MV->x);
        y0 = 0xE0 - (s32)(1.5f * MV->panY) - (s32)(1.5f * MV->y);
        if (m->rx < 0) {
            if (!((s16)(x0 + (s32)(1.5f * (MV->left * MV->unk20)) + 0x140) < 0x280)) {
                MV->panX = ox;
            }
        } else if (!((s16)(x0 + (s32)(1.5f * (MV->right * MV->unk20)) - 0x140) > 0)) {
            MV->panX = ox;
        }
        if (m->ry < 0) {
            if (!((s16)(y0 + (s32)(1.5f * (MV->top * MV->unk20)) + 0xE0) < 0x1C0)) {
                MV->panY = oy;
            }
        } else if (!((s16)(y0 + (s32)(1.5f * (MV->bottom * MV->unk20)) - 0xE0) > 0)) {
            MV->panY = oy;
        }
        break;
    case 1:
        switch (MV->zoomDir) {
        case 0:
            MV->zoomScale += D_00239CF0;
            switch (MV->zoomStep) {
            case 0:
                if (!(MV->zoomScale < 1.0f)) {
                    MV->zoomScale = 1.0f;
                    MV->zoomStep = 1;
                    MV->phase--;
                    MV->wait = 8;
                }
                break;
            case 1:
                if (!(MV->zoomScale < 1.5f)) {
                    MV->zoomScale = 1.5f;
                    MV->zoomStep = 2;
                    MV->phase--;
                    MV->wait = 8;
                }
                break;
            }
            break;
        case 1:
            MV->zoomScale -= D_00239CF0;
            switch (MV->zoomStep) {
            case 2:
                if (MV->zoomScale <= 1.0f) {
                    MV->zoomScale = 1.0f;
                    MV->zoomStep = 1;
                    MV->phase--;
                    MV->wait = 8;
                }
                break;
            case 1:
                if (MV->zoomScale <= 0.5f) {
                    MV->zoomScale = 0.5f;
                    MV->zoomStep = 0;
                    MV->phase--;
                    MV->wait = 8;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        i = func_006A87F0();
        if (i >= 0) {
            MV->floor = i;
            MV->unk37 = MV->level[i];
            func_006A6D60(MV);
        }
        MV->phase = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_006B8070(s32 arg0);

void func_006B38E0(void) {
    DrawObjFull *temp_s1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    s16 temp_a1_3;
    s16 temp_a2;
    s16 temp_a4;
    s16 temp_v1_2;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_v0;
    s32 var_at;
    s64 temp_a5;
    s64 temp_a7;
    u8 temp_a1;
    u8 temp_v1;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 var_s1;
    u8 var_s1_2;

    u8 *temp_a1_2;

    temp_s1 = &D_00476DD0[FIELD(D_0023BFBC, u8, 5)];
    if (temp_s1->act[0] != 1) {
        func_006AE930();
        return;
    }
    FIELD(D_0023BFB8, s16, 0xE) += 1;
    temp_a1 = FIELD(D_0023BFB8, u8, 4);
    if (temp_a1 != 2) {
        if (temp_a1 != 1) {
            if (temp_a1 != 0) {
            }
        } else {
            func_006A6D60(D_0023BFB8);
            if (D_0023BB98 == 1) {
                FIELD(D_0023BFB8, u8, 4) = 0;
            } else if ((D_00720BE0.held & 0xF30) == 0x200) {
                FIELD(D_0023BFB8, s16, 8) = (s16)(FIELD(D_0023BFB8, s16, 8) + 1);
                if (FIELD(D_0023BFB8, s16, 8) >= 0xA) {
                    FIELD(D_0023BFB8, s16, 8) = 0;
                    FIELD(D_0023BFB8, s16, 0xA) = 0;
                    FIELD(D_0023BFB8, u8, 4) = 2;
                    D_0048BF60.unk1E[0] = 0;
                    FIELD(D_0023BFB8, u8, 2) = 1;
                    func_006B95C0();
                }
            } else {
                *((u8 *)&D_00476DD0->unkBA4 + (D_0048BF60.unk1D * 0x1100)) |= 0x40000000;
                FIELD(D_0023BFB8, s16, 8) = 0;
                FIELD(D_0023BFB8, s16, 0xA) = 0;
                FIELD(D_0023BFB8, u8, 4) = 0;
                func_006B95C0();
                FIELD(D_0023BFB8, u8, 2) = 1;
            }
        }
        temp_v1 = FIELD(D_0023BFB8, u8, 0);
        switch (temp_v1) {
        default:
                            if (temp_v1 != 0) {
                                return;
                            }
                            if (D_00720BE0.pad & 0x10) {
                                func_006AE930();
                                return;
                            }
                            if (((s32)FIELD(D_0023BFB8, u8, 0x36) >= 2) && (D_00720BE0.pad & 0x20)) {
                                FIELD(D_0023BFB8, u8, 0) = 2;
                                return;
                            }
                            if (F2_func_006B80C0() == 0) {
                                temp_a1_2 = D_0023BFB8;
                                if (FIELD(temp_a1_2, u8, 0x15) != 0) {
                                    if ((D_00720BE0.pad & 0x400) && (FIELD(temp_a1_2, s16, 0x68) != 0xFF)) {
                                        var_s1 = FIELD(temp_a1_2, u8, 0x14);
            loop_33:
                                        if (var_s1 == (FIELD(D_0023BFB8, u8, 0x15) - 1)) {
                                            var_s1 = 0;
                                        } else {
                                            var_s1 += 1;
                                        }
 #ifdef PLATFORM_PC   /* (round once and no other floor: the original would look for one forever; only where its own rules hide the floor he is on) */
                                        if (var_s1 == FIELD(D_0023BFB8, u8, 0x14)) {
                                            goto block_41;
                                        }
 #endif
                                        if (F2_func_006B8070((s32)var_s1) != 0) {
                                            goto loop_33;
                                        }
                                        if ((func_00540A10((s32)FIELD(((u8 *)D_0023BFB8 + var_s1), u8, 0x48)) == 0) && (var_s1 != FIELD(D_0023BFB8, u8, 0x14))) {
                                            goto loop_33;
                                        }
                                        if (FIELD(D_0023BFB8, u8, 0x14) != var_s1) {
                                            FIELD(D_0023BFB8, u8, 0x14) = var_s1;
                                            func_001B6E80(0xA, 0);
                                            return;
                                        }
                                        goto block_41;
                                    }
            block_41:
                                    if ((D_00720BE0.pad & 0x800) && (FIELD(temp_a1_2, s16, 0x68) != 0xFF)) {
                                        var_s1_2 = FIELD(temp_a1_2, u8, 0x14);
            loop_44:
                                        if (var_s1_2 == 0) {
                                            var_s1_2 = FIELD(D_0023BFB8, u8, 0x15) - 1;
                                        } else {
                                            var_s1_2 -= 1;
                                        }
 #ifdef PLATFORM_PC   /* (round once and no other floor: the original would look for one forever; only where its own rules hide the floor he is on) */
                                        if (var_s1_2 == FIELD(D_0023BFB8, u8, 0x14)) {
                                            goto block_52;
                                        }
 #endif
                                        if (F2_func_006B8070((s32)var_s1_2) != 0) {
                                            goto loop_44;
                                        }
                                        if ((func_00540A10((s32)FIELD(((u8 *)D_0023BFB8 + var_s1_2), u8, 0x48)) == 0) && (var_s1_2 != FIELD(D_0023BFB8, u8, 0x14))) {
                                            goto loop_44;
                                        }
                                        if (FIELD(D_0023BFB8, u8, 0x14) != var_s1_2) {
                                            FIELD(D_0023BFB8, u8, 0x14) = var_s1_2;
                                            func_001B6E80(0xA, 0);
                                            return;
                                        }
                                        goto block_52;
                                    }
                                    goto block_52;
                                }
                            }
            block_52:
                            if (FIELD(D_0023BFB8, s16, 0x68) != 0xFF) {
                                temp_v1_2 = FIELD(D_0023BFB8, s16, 0xA);
                                if (temp_v1_2 != 0) {
                                    FIELD(D_0023BFB8, s16, 0xA) = (s16)(temp_v1_2 - 1);
                                    goto block_63;
                                }
                                if (D_00720BE0.ly != 0) {
                                    if (D_00720BE0.ly < -0x40) {
                                        var_at = D_00720BE0.ly < 0x41;
                                        if (FIELD(D_0023BFB8, u8, 2) != 2) {
                                            FIELD(D_0023BFB8, u8, 1) = 0;
                                            FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) + 1);
                                            return;
                                        }
                                        if ((var_at == 0) && (FIELD(D_0023BFB8, u8, 2) != 0)) {
                                            FIELD(D_0023BFB8, u8, 1) = 1;
                                            FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) + 1);
                                            return;
                                        }
                                        goto block_63;
                                    }
                                    var_at = D_00720BE0.ly < 0x41;
                                    if ((var_at == 0) && (FIELD(D_0023BFB8, u8, 2) != 0)) {
                                        FIELD(D_0023BFB8, u8, 1) = 1;
                                        FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) + 1);
                                        return;
                                    }
                                    goto block_63;
                                }
            block_63:
                                temp_a2 = FIELD(D_0023BFB8, s16, 0x2C);
                                temp_a1_3 = FIELD(D_0023BFB8, s16, 0x2E);
                                if (D_00720BE0.ry != 0) {
                                    if (D_00720BE0.ry < -0x40) {
                                        if ((s32)(u16)D_00720BE0.rmag >= 0) {
                                            var_f2 = (f32)(u16)D_00720BE0.rmag;
                                        } else {
                                            var_f2 = 2.0f * (f32)(((u16)D_00720BE0.rmag >> 1) | ((u16)D_00720BE0.rmag & 1));
                                        }
                                        var_v1 = FIELD(D_0023BFB8, s16, 0x2E) - (s32)(4.0f * (var_f2 / 127.0f));
                                        goto block_74;
                                    }
                                    if (D_00720BE0.ry >= 0x41) {
                                        if ((s32)(u16)D_00720BE0.rmag >= 0) {
                                            var_f2_2 = (f32)(u16)D_00720BE0.rmag;
                                        } else {
                                            var_f2_2 = 2.0f * (f32)(((u16)D_00720BE0.rmag >> 1) | ((u16)D_00720BE0.rmag & 1));
                                        }
                                        var_v1 = FIELD(D_0023BFB8, s16, 0x2E) + (s32)(4.0f * (var_f2_2 / 127.0f));
            block_74:
                                        FIELD(D_0023BFB8, s16, 0x2E) = var_v1;
                                    }
                                }
                                if (D_00720BE0.rx != 0) {
                                    if (D_00720BE0.rx < -0x40) {
                                        if ((s32)(u16)D_00720BE0.rmag >= 0) {
                                            var_f2_3 = (f32)(u16)D_00720BE0.rmag;
                                        } else {
                                            var_f2_3 = 2.0f * (f32)(((u16)D_00720BE0.rmag >> 1) | ((u16)D_00720BE0.rmag & 1));
                                        }
                                        var_v1_2 = FIELD(D_0023BFB8, s16, 0x2C) - (s32)(4.0f * (var_f2_3 / 127.0f));
                                        goto block_86;
                                    }
                                    if (D_00720BE0.rx >= 0x41) {
                                        if ((s32)(u16)D_00720BE0.rmag >= 0) {
                                            var_f2_4 = (f32)(u16)D_00720BE0.rmag;
                                        } else {
                                            var_f2_4 = 2.0f * (f32)(((u16)D_00720BE0.rmag >> 1) | ((u16)D_00720BE0.rmag & 1));
                                        }
                                        var_v1_2 = FIELD(D_0023BFB8, s16, 0x2C) + (s32)(4.0f * (var_f2_4 / 127.0f));
            block_86:
                                        FIELD(D_0023BFB8, s16, 0x2C) = var_v1_2;
                                    }
                                }
                                temp_a4 = FIELD(D_0023BFB8, s16, 0x2C);
                                if ((((s16)(temp_a2)) != temp_a4) || (((s16)(temp_a1_3)) != FIELD(D_0023BFB8, s16, 0x2E))) {
                                    temp_a7 = (s16)(((0x140 - (s32)(1.5f * (f32)temp_a4)) - (s32)(1.5f * (f32)FIELD(D_0023BFB8, s16, 0x16))));
                                    temp_a5 = (s16)(((0xE0 - (s32)(1.5f * (f32)FIELD(D_0023BFB8, s16, 0x2E))) - (s32)(1.5f * (f32)FIELD(D_0023BFB8, s16, 0x18))));
                                    if (D_00720BE0.rx < 0) {
                                        if (((s16)((((s16)(temp_a7)) + (s32)(1.5f * ((f32)FIELD(D_0023BFB8, s16, 0x16C) * FIELD(D_0023BFB8, f32, 0x20))) + 0x140))) >= 0x280) {
                                            goto block_93;
                                        }
                                    } else if (((s16)(((((s16)(temp_a7)) + (s32)(1.5f * ((f32)FIELD(D_0023BFB8, s16, 0x170) * FIELD(D_0023BFB8, f32, 0x20)))) - 0x140))) <= 0) {
            block_93:
                                        FIELD(D_0023BFB8, s16, 0x2C) = temp_a2;
                                    }
                                    if (D_00720BE0.ry < 0) {
                                        if (((s16)((((s16)(temp_a5)) + (s32)(1.5f * ((f32)FIELD(D_0023BFB8, s16, 0x16E) * FIELD(D_0023BFB8, f32, 0x20))) + 0xE0))) >= 0x1C0) {
                                            FIELD(D_0023BFB8, s16, 0x2E) = temp_a1_3;
                                        }
                                    } else if (((s16)(((((s16)(temp_a5)) + (s32)(1.5f * ((f32)FIELD(D_0023BFB8, s16, 0x172) * FIELD(D_0023BFB8, f32, 0x20)))) - 0xE0))) <= 0) {
                                        FIELD(D_0023BFB8, s16, 0x2E) = temp_a1_3;
                                    }
                                }
                            }
            break;
        case 1:
            temp_v1_3 = FIELD(D_0023BFB8, u8, 1);
            if (temp_v1_3 != 1) {
                if (temp_v1_3 != 0) {
                    return;
                }
                FIELD(D_0023BFB8, f32, 0x6C) += D_00239CF0;
                temp_v1_4 = FIELD(D_0023BFB8, u8, 2);
                if (temp_v1_4 != 2) {
                    if (temp_v1_4 != 1) {
                        if (temp_v1_4 != 0) {
                            return;
                        }
                        if (!(FIELD(D_0023BFB8, f32, 0x6C) < 1.0f)) {
                            FIELD(D_0023BFB8, f32, 0x6C) = 1.0f;
                            FIELD(D_0023BFB8, u8, 2) = 1;
                            FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) - 1);
                            FIELD(D_0023BFB8, s16, 0xA) = 8;
                        }
                    } else if (!(FIELD(D_0023BFB8, f32, 0x6C) < 1.5f)) {
                        FIELD(D_0023BFB8, f32, 0x6C) = 1.5f;
                        FIELD(D_0023BFB8, u8, 2) = 2;
                        FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) - 1);
                        FIELD(D_0023BFB8, s16, 0xA) = 8;
                    }
                }
            } else {
                FIELD(D_0023BFB8, f32, 0x6C) -= D_00239CF0;
                temp_v1_5 = FIELD(D_0023BFB8, u8, 2);
                if (temp_v1_5 != 2) {
                    if (temp_v1_5 != 1) {
                        if (temp_v1_5 != 0) {
                        }
                    } else if (FIELD(D_0023BFB8, f32, 0x6C) <= 0.5f) {
                        FIELD(D_0023BFB8, f32, 0x6C) = 0.5f;
                        FIELD(D_0023BFB8, u8, 2) = 0;
                        FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) - 1);
                        FIELD(D_0023BFB8, s16, 0xA) = 8;
                    }
                } else if (FIELD(D_0023BFB8, f32, 0x6C) <= 1.0f) {
                    FIELD(D_0023BFB8, f32, 0x6C) = 1.0f;
                    FIELD(D_0023BFB8, u8, 2) = 1;
                    FIELD(D_0023BFB8, u8, 0) = (u8)(FIELD(D_0023BFB8, u8, 0) - 1);
                    FIELD(D_0023BFB8, s16, 0xA) = 8;
                }
            }
            break;
        case 2:
                        if ((D_00306590.unk1A != 0xA) || (FIELD(D_0023BFB8, u8, 0x37) != 3)) {
            loop_120:
                            temp_v0 = func_006A87F0();
                            if (temp_v0 >= 0) {
                                FIELD(D_0023BFB8, u8, 0x14) = (u8)temp_v0;
                                FIELD(D_0023BFB8, u8, 0x37) = (u8)FIELD(((u8 *)D_0023BFB8 + temp_v0), u8, 0x58);
                                func_006A6D60(D_0023BFB8);
                            }
                            if ((D_00306590.unk1A == 0xA) && (FIELD(D_0023BFB8, u8, 0x37) == 3)) {
                                goto loop_120;
                            }
                        }
                        FIELD(D_0023BFB8, u8, 0) = 0;
            break;
        }
    } else {
        func_006A6D60(D_0023BFB8);
        if ((D_00720BE0.held & 0x200) && !(D_00720BE0.held & 0xD20)) {
            FIELD(D_0023BFB8, u8, 0x14) = func_006A87D0(temp_s1);
            if (FIELD(D_0023BFB8, u8, 0x14) == 0xFF) {
                func_006AE930();
            }
            FIELD(D_0023BFB8, u8, 0x1A) = (u8)FIELD(D_0023BFB8, u8, 0x14);
        } else {
            func_006AE930();
        }
    }
}
#endif
#endif
#undef MV
void func_001AE010(void);
void func_001AE9D0(s32 x, s32 y);
void func_001B6D70(u8 sound);
void func_001B6DA0(u8 vol);
void func_001B6E30(u8 vol);
void func_001B6EA0(void);
void func_001B6EC0(void);
void func_001B9060(s32 a);
void func_00637ED0(DrawObjFull *o);
extern Ctrl D_003063E0;
extern u8 D_00306659[];

/* The options screen of the menu (MapScreen unk0[0]: 0 opening, 1 open; [1] the line, [2] a
   sub-step, [3] yes/no): up/down picks the line (0-10), right/left changes it (subtitles 0-5,
   vibration, sound, BGM and SE volume 0-7, brightness 0x39-0xA3, screen position -10..10), line 8
   resets them, 9 asks before quitting the game (11 then quits), 10 closes. */
void func_006B9D20(void);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006B9D20(void) {
    MapScreen *m = &D_00720BE0;
    u16 held = D_003063E0.pressed;
    u16 dir = D_003063E0.repeat | held;
    u16 btn = *(u16 *)&D_0048BF60.unkC0;
    u8 old;
    s32 d;

    switch (D_00720BE0.unk0[0]) {
    case 0:
        func_006AC8A0();
        m->unk0[0]++;
        m->unk0[1] = 10;
        m->unk0[2] = 0;
        func_006B95C0();
        return;
    case 1:
        break;
    default:
        return;
    }
    if (func_001AF500() == 1 && (held & 0x4000)) {
        func_006AE930();
        D_0048BF60.unkC4 = 0;
        func_006AB4E0(0);
        return;
    }
    if (m->unk0[2] == 0) {
        if (dir & 1) {
            if (m->unk0[1] == 0) {
                m->unk0[1] = 10;
            } else {
                m->unk0[1]--;
            }
            func_001B6EC0();
            return;
        }
        if (dir & 2) {
            if (m->unk0[1] == 10) {
                m->unk0[1] = 0;
            } else {
                m->unk0[1]++;
            }
            func_001B6EC0();
            return;
        }
    }
    switch (m->unk0[1]) {
    case 0:
        if (dir & 8) {
            D_00306590.unk2C = D_00306590.unk2C == 5 ? 0 : D_00306590.unk2C + 1;
            func_001B6EC0();
        } else if (dir & 4) {
            D_00306590.unk2C = D_00306590.unk2C == 0 ? 5 : D_00306590.unk2C - 1;
            func_001B6EC0();
        }
        break;
    case 1:
        old = D_00306590.vibration;
        if (dir & 8) {
            D_00306590.vibration = (old + 1) & 1;
            func_001B6EC0();
        } else if (dir & 4) {
            D_00306590.vibration = (old - 1) & 1;
            func_001B6EC0();
        }
        if (old != D_00306590.vibration && D_00306590.vibration == 1) {
            func_001B9060(2);
        }
        break;
    case 2:
        if (dir & 8) {
            D_00306590.sound = (D_00306590.sound + 1) & 1;
            func_001B6D70(D_00306590.sound);
            func_001B6EC0();
        } else if (dir & 4) {
            D_00306590.sound = (D_00306590.sound - 1) & 1;
            func_001B6D70(D_00306590.sound);
            func_001B6EC0();
        }
        break;
    case 3:
        if ((dir & 8) && D_00306590.bgmVol != 7) {
            D_00306590.bgmVol++;
            func_001B6E30(D_00306590.bgmVol);
            func_001B6EC0();
        } else if ((dir & 4) && D_00306590.bgmVol != 0) {
            D_00306590.bgmVol--;
            func_001B6E30(D_00306590.bgmVol);
            func_001B6EC0();
        }
        break;
    case 4:
        if ((dir & 8) && D_00306590.seVol != 7) {
            D_00306590.seVol++;
            func_001B6DA0(D_00306590.seVol);
            func_001B6EC0();
        } else if ((dir & 4) && D_00306590.seVol != 0) {
            D_00306590.seVol--;
            func_001B6DA0(D_00306590.seVol);
            func_001B6EC0();
        }
        break;
    case 5:
        if (dir & 8) {
            d = D_00306590.brightness - 0x80;
            if (d == 0) {
                D_00306590.brightness++;
            } else if (d > 0) {
                if (D_00306590.brightness + 1 < 0xA4) {
                    D_00306590.brightness++;
                }
            } else if (D_00306590.brightness + 2 < 0xA4) {
                D_00306590.brightness += 2;
            }
            if (d != D_00306590.brightness - 0x80) {
                func_001B6EC0();
            }
        } else if (dir & 4) {
            d = D_00306590.brightness - 0x80;
            if (d == 0) {
                D_00306590.brightness -= 2;
            } else if (d > 0) {
                if (!(D_00306590.brightness - 1 < 0x39)) {
                    D_00306590.brightness--;
                }
            } else if (!(D_00306590.brightness - 2 < 0x39)) {
                D_00306590.brightness -= 2;
            }
            if (d != D_00306590.brightness - 0x80) {
                func_001B6EC0();
            }
        }
        break;
    case 6:
        if ((dir & 8) && D_00306590.adjustX < 10) {
            D_00306590.adjustX++;
            func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
            func_001B6EC0();
        } else if ((dir & 4) && !(D_00306590.adjustX < -9)) {
            D_00306590.adjustX--;
            func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
            func_001B6EC0();
        }
        break;
    case 7:
        if ((dir & 8) && D_00306590.adjustY < 10) {
            D_00306590.adjustY += 2;
            func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
            func_001B6EC0();
        } else if ((dir & 4) && !(D_00306590.adjustY < -9)) {
            D_00306590.adjustY -= 2;
            func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
            func_001B6EC0();
        }
        break;
    case 8:
        if (btn & 0x20) {
            D_00306590.unk2C = 0;
            D_00306590.vibration = 1;
            D_00306590.sound = 0;
            D_00306590.brightness = 0x80;
            D_00306590.bgmVol = 7;
            D_00306590.seVol = 7;
            D_00306590.adjustX = 0;
            D_00306590.adjustY = 0;
            func_001B6D70(D_00306590.sound);
            func_001B6E30(D_00306590.bgmVol);
            func_001B6DA0(D_00306590.seVol);
            func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
            func_001B6EA0();
        }
        break;
    case 9:
        switch (m->unk0[2]) {
        case 0:
            if (btn & 0x20) {
                *(u32 *)&D_0048BF60.unkC0 &= ~0x20;
                func_001B6EA0();
                m->unk0[2]++;
                m->unk0[3] = 1;
            }
            break;
        case 1:
            if (dir & 8) {
                if (m->unk0[3] == 0) {
                    m->unk0[3] = 1;
                    func_001B6EC0();
                }
            } else if (dir & 4) {
                if (m->unk0[3] == 1) {
                    m->unk0[3] = 0;
                    func_001B6EC0();
                }
            } else if (btn & 0x20) {
                *(u32 *)&D_0048BF60.unkC0 &= ~0x20;
                func_001B6EA0();
                if (m->unk0[3] == 0) {
                    m->unk0[2] = 10;
                    m->unk0[1] = 11;
                } else {
                    m->unk0[2] = 0;
                }
            } else if (dir & 0x10) {
                func_001B6EB0();
                m->unk0[2] = 0;
            }
            break;
        }
        break;
    case 10:
        if (btn & 0x20) {
            *(u32 *)&D_0048BF60.unkC0 &= ~0x20;
            func_001B6EA0();
            func_006AE930();
            D_0048BF60.unkC4 = 0;
            func_006AB4E0(0);
        }
        break;
    case 11:
        if (--m->unk0[2] == 0) {
            func_00637ED0(&D_00476DD0[D_0048BF60.unk1D]);
            D_0048BF60.unkA7 = 1;
            D_0048BF60.unkA6 = 1;
            func_006AE930();
            if (!func_001AF500()) {
                D_00306659[0] = 1;
            }
        }
        break;
    }
    func_001AE010();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern Ctrl D_003063F8;
s32 F2_func_001B3820(void);

void func_006B9D20(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_7;
    s32 var_v0_8;
    s8 var_v0_5;
    s8 var_v0_6;
    u16 temp_s0;
    u16 temp_s2;
    u8 temp_s0_2;
    u8 temp_v0_2;
    u8 var_v0;

    u8 var_v0_2;

    temp_s2 = FIELD(&D_003063E0, u16, 0);
    temp_s0 = FIELD(&D_0048BF60, u16, 0xC0);
    temp_s1 = (FIELD(&D_003063F8, u16, 0) | temp_s2) & 0xFFFF;
    switch (D_00720BE0.unk0[0]) {
    case 0:
        func_006AC8A0();
        D_00720BE0.unk0[0] += 1;
        D_00720BE0.unk0[1] = 0xA;
        D_00720BE0.unk0[2] = 0;
        func_006B95C0();
        break;
    case 1:
        if ((func_001AF500() == 1) && (temp_s2 & 0xFFFF & 0x4000)) {
            func_006AE930();
            D_0048BF60.unkC4 = 0;
            func_006AB4E0(0);
            return;
        }
        temp_v1 = temp_s1 & 0xFFFF;
        if (D_00720BE0.unk0[2] == 0) {
            if (temp_v1 & 1) {
                if (D_00720BE0.unk0[1] == 0) {
                    var_v0 = 0xA;
                } else {
                    var_v0 = D_00720BE0.unk0[1] - 1;
                }
                D_00720BE0.unk0[1] = var_v0;
                if (D_00720BE0.unk0[1] == 2) {
                    D_00720BE0.unk0[1] = 1;
                }
                func_001B6EC0();
                return;
            }
            if (temp_v1 & 2) {
                if (D_00720BE0.unk0[1] == 0xA) {
                    D_00720BE0.unk0[1] = 0;
                } else {
                    D_00720BE0.unk0[1] += 1;
                }
                if (D_00720BE0.unk0[1] == 2) {
                    D_00720BE0.unk0[1] = 3;
                }
                func_001B6EC0();
                return;
            }
            goto block_22;
        }
block_22:
        switch (D_00720BE0.unk0[1]) {
        case 0:
            temp_v1_2 = temp_s1 & 0xFFFF;
            if (temp_v1_2 & 8) {
                if (D_00306590.unk2C == 5) {
                    D_00306590.unk2C = 0;
                } else {
                    D_00306590.unk2C += 1;
                }
                func_001B6EC0();
            } else if (temp_v1_2 & 4) {
                if (D_00306590.unk2C == 0) {
                    var_v0_2 = 5;
                } else {
                    var_v0_2 = D_00306590.unk2C - 1;
                }
                D_00306590.unk2C = var_v0_2;
                func_001B6EC0();
            }
            break;
        case 1:
            temp_v1_3 = temp_s1 & 0xFFFF;
            temp_s0_2 = D_00306590.vibration;
            if (temp_v1_3 & 8) {
                D_00306590.vibration = (temp_s0_2 + 1) & 1;
                func_001B6EC0();
            } else if (temp_v1_3 & 4) {
                D_00306590.vibration = (temp_s0_2 - 1) & 1;
                func_001B6EC0();
            }
            if ((temp_s0_2 != D_00306590.vibration) && (D_00306590.vibration == 1)) {
                func_001B9060(2);
            }
            break;
        case 2:
            temp_v1_4 = temp_s1 & 0xFFFF;
            if (temp_v1_4 & 8) {
                D_00306590.sound = (D_00306590.sound + 1) & 1;
                func_001B6D70((s32)D_00306590.sound);
                func_001B6EC0();
            } else if (temp_v1_4 & 4) {
                D_00306590.sound = (D_00306590.sound - 1) & 1;
                func_001B6D70((s32)D_00306590.sound);
                func_001B6EC0();
            }
            break;
        case 3:
            temp_a0 = temp_s1 & 0xFFFF;
            var_v0_3 = temp_a0 & 4;
            if (temp_a0 & 8) {
                if (D_00306590.bgmVol != 7) {
                    D_00306590.bgmVol += 1;
                    func_001B6E30((s32)D_00306590.bgmVol);
                    func_001B6EC0();
                } else {
                    var_v0_3 = temp_a0 & 4;
                    goto block_49;
                }
            } else {
block_49:
                if ((var_v0_3 != 0) && (D_00306590.bgmVol != 0)) {
                    D_00306590.bgmVol -= 1;
                    func_001B6E30((s32)D_00306590.bgmVol);
                    func_001B6EC0();
                }
            }
            break;
        case 4:
            temp_a0_2 = temp_s1 & 0xFFFF;
            var_v0_4 = temp_a0_2 & 4;
            if (temp_a0_2 & 8) {
                if (D_00306590.seVol != 7) {
                    D_00306590.seVol += 1;
                    func_001B6DA0((s32)D_00306590.seVol);
                    func_001B6EC0();
                } else {
                    var_v0_4 = temp_a0_2 & 4;
                    goto block_56;
                }
            } else {
block_56:
                if ((var_v0_4 != 0) && (D_00306590.seVol != 0)) {
                    D_00306590.seVol -= 1;
                    func_001B6DA0((s32)D_00306590.seVol);
                    func_001B6EC0();
                }
            }
            break;
        case 5:
            temp_v1_5 = temp_s1 & 0xFFFF;
            if (temp_v1_5 & 8) {
                temp_v1_6 = D_00306590.brightness - 0x80;
                if (temp_v1_6 == 0) {
                    var_v0_5 = D_00306590.brightness + 1;
                    goto block_67;
                }
                if (temp_v1_6 > 0) {
                    var_v0_5 = D_00306590.brightness + 1;
                    if (var_v0_5 < 0xA4) {
                        goto block_67;
                    }
                } else {
                    var_v0_5 = D_00306590.brightness + 2;
                    if (var_v0_5 < 0xA4) {
block_67:
                        D_00306590.brightness = var_v0_5;
                    }
                }
                if (temp_v1_6 != (D_00306590.brightness - 0x80)) {
                    func_001B6EC0();
                }
            } else if (temp_v1_5 & 4) {
                temp_v1_7 = D_00306590.brightness - 0x80;
                if (temp_v1_7 == 0) {
                    var_v0_6 = D_00306590.brightness - 2;
                    goto block_78;
                }
                if (temp_v1_7 > 0) {
                    var_v0_6 = D_00306590.brightness - 1;
                    if (var_v0_6 >= 0x39) {
                        goto block_78;
                    }
                } else {
                    var_v0_6 = D_00306590.brightness - 2;
                    if (var_v0_6 >= 0x39) {
block_78:
                        D_00306590.brightness = var_v0_6;
                    }
                }
                if (temp_v1_7 != (D_00306590.brightness - 0x80)) {
                    func_001B6EC0();
                }
            }
            break;
        case 6:
            temp_v1_8 = temp_s1 & 0xFFFF;
            var_v0_7 = temp_v1_8 & 4;
            if (temp_v1_8 & 8) {
                if (D_00306590.adjustX < 0xA) {
                    D_00306590.adjustX += 1;
                    func_001AE9D0((s32)D_00306590.adjustX, (s32)D_00306590.adjustY);
                    func_001B6EC0();
                } else {
                    var_v0_7 = temp_v1_8 & 4;
                    goto block_85;
                }
            } else {
block_85:
                if ((var_v0_7 != 0) && (D_00306590.adjustX >= -9)) {
                    D_00306590.adjustX -= 1;
                    func_001AE9D0((s32)D_00306590.adjustX, (s32)D_00306590.adjustY);
                    func_001B6EC0();
                }
            }
            break;
        case 7:
            temp_v1_9 = temp_s1 & 0xFFFF;
            var_v0_8 = temp_v1_9 & 4;
            if (temp_v1_9 & 8) {
                if (D_00306590.adjustY < 0xA) {
                    D_00306590.adjustY += 2;
                    func_001AE9D0((s32)D_00306590.adjustX, (s32)D_00306590.adjustY);
                    func_001B6EC0();
                } else {
                    var_v0_8 = temp_v1_9 & 4;
                    goto block_92;
                }
            } else {
block_92:
                if ((var_v0_8 != 0) && (D_00306590.adjustY >= -9)) {
                    D_00306590.adjustY -= 2;
                    func_001AE9D0((s32)D_00306590.adjustX, (s32)D_00306590.adjustY);
                    func_001B6EC0();
                }
            }
            break;
        case 8:
            if (temp_s0 & 0xFFFF & 0x20) {
                D_00306590.unk2C = 0;
                D_00306590.vibration = 1;
                D_00306590.sound = 0;
                D_00306590.brightness = 0x80;
                D_00306590.bgmVol = 7;
                D_00306590.seVol = 7;
                D_00306590.adjustX = 0;
                D_00306590.adjustY = 0;
                func_001B6D70((s32)D_00306590.sound);
                func_001B6E30((s32)D_00306590.bgmVol);
                func_001B6DA0((s32)D_00306590.seVol);
                func_001AE9D0((s32)D_00306590.adjustX, (s32)D_00306590.adjustY);
                func_001B6EA0();
            }
            break;
        case 9:
            switch ((D_00720BE0.unk0[2] & 0xFF)) {
            case 0:
                if (temp_s0 & 0xFFFF & 0x20) {
                    D_0048BF60.unkC0 &= ~0x20;
                    func_001B6EA0();
                    D_00720BE0.unk0[2] += 1;
                    D_00720BE0.unk0[3] = 1;
                }
                break;
            case 1:
                temp_a0_3 = temp_s1 & 0xFFFF;
                if (temp_a0_3 & 8) {
                    if (D_00720BE0.unk0[3] == 0) {
                        D_00720BE0.unk0[3] = 1;
                        func_001B6EC0();
                    }
                } else if (temp_a0_3 & 4) {
                    if (D_00720BE0.unk0[3] == 1) {
                        D_00720BE0.unk0[3] = 0;
                        func_001B6EC0();
                    }
                } else if (temp_s0 & 0xFFFF & 0x20) {
                    D_0048BF60.unkC0 &= ~0x20;
                    func_001B6EA0();
                    if (D_00720BE0.unk0[3] == 0) {
                        D_00720BE0.unk0[2] = 0xA;
                        D_00720BE0.unk0[1] = 0xB;
                    } else {
                        goto block_123;
                    }
                } else if (temp_a0_3 & 0x10) {
                    func_001B6EB0();
block_123:
                    D_00720BE0.unk0[2] = 0;
                }
                break;
            }
            break;
        case 0xA:
            if (temp_s0 & 0xFFFF & 0x20) {
                D_0048BF60.unkC0 &= ~0x20;
                func_001B6EA0();
                func_006AE930();
                D_0048BF60.unkC4 = 0;
                func_006AB4E0(0);
            }
            break;
        case 0xB:
            temp_v0_2 = D_00720BE0.unk0[2] - 1;
            D_00720BE0.unk0[2] = temp_v0_2;
            if (!(temp_v0_2 & 0xFF)) {
                func_00637ED0(&D_00476DD0[D_0048BF60.unk1D]);
                D_0048BF60.unkA7 = 1;
                D_0048BF60.unkA6 = 1;
                D_0048BF60.unk2A = 1;
                func_006AE930();
                if (func_001AF500() == 0) {
                    *D_00306659 = 1;
                }
            }
            break;
        case 0xC:
            if (!(D_00720BE0.unk0[2] & 0xFF)) {
                if (temp_s0 & 0xFFFF & 0x20) {
                    D_00720BE0.unk0[2] = 1;
                }
            } else if (F2_func_001B3820() != 0) {
                goto block_123;
            }
            break;
        }
        func_001AE010();
        break;
    }
}
#endif
#endif
void func_006BA610(void);

/* Once a frame: the in-game menu (opened with its buttons when it is closed). */
void func_006AC510(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006AC510(void) {
    MapScreen *m = &D_00720BE0;
    DrawObjFull *p;
    u8 r;

    if (FIELD(&D_0048BF60, u8, 0x63) == 0) {
        return;
    }
    func_006AC230();
    if (func_001AF510() == 1) {
        p = &D_00476DD0[D_0048BF60.unk1D];
    } else {
        p = &D_00476DD0[0];
    }
    if (m->open != 1 && m->open < 4) {
        func_006AC8D0(m->open);
    }
    switch (m->open) {
    case 0:
        if (FIELD(&D_0048BF60, u8, 0x1E) != 0) {
            break;
        }
        r = func_005C1060(p);
        if (func_001AF500() == 1 && (m->pad & 0x4000)) {
            if (r != 0) {
                func_006AE420(4, D_0048BF60.unk1D);
            }
            break;
        }
        if (r != 1) {
            break;
        }
        if (m->pad & 0x200) {
            FIELD(&D_0048BF60, s8, 0x38) = 0;
            FIELD(&D_0048BF60, u8, 0x1E) = p->kind + 1;
            memset(D_00389740, 0, sizeof(D_00389740));
            func_006AE420(1, p->kind);
        } else if (m->pad & 0x8000) {
            m->pad &= 0x7FFF;
            FIELD(&D_0048BF60, s8, 0x38) = 0;
            FIELD(&D_0048BF60, u8, 0x1E) = p->kind + 1;
            memset(D_00389740, 0, sizeof(D_00389740));
            func_005C15E0(p);
            func_006AE420(0, p->kind);
            D_00389740[0] = 0;
        }
        break;
    case 1:
        func_006AC3C0();
        func_006AA8A0();
        switch (D_00723F9E[0]) {
        case 0:
            func_006AF010();
            break;
        case 1:
            func_006B3600();
            break;
        case 2:
            func_006B32D0();
            break;
        default:
            if (m->pad & 0x10) {
                func_006AE930();
            } else if (D_00720BE0.pad & 0x400) {
                m->unk33C0 = 1;
            } else if (m->pad & 0x800) {
                m->unk33C0 = 2;
            }
            break;
        }
        break;
    case 2:
        func_006B38E0();
        break;
    case 4:
        func_006B9D20();
        break;
    case 5:
        func_006BA610();
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_00723EA0[];
void F2_func_006BBA00(void);

void func_006AC510(void) {
    DrawObjFull *var_s0;

    s32 temp_s2;

    if (D_0048BF60.unkBD == 0) {
        if ((u8)D_0048BF60.unk63 == 0) {
            return;
        }
        F2_func_006BBA00();
        if (func_001AF510() != 1) {
            goto block_5;
        }
        var_s0 = &D_00476DD0[D_0048BF60.unk1D];
        goto block_6;
    }
    func_006AE930();
    return;
    if ((u8)D_0048BF60.unk63 == 0) {
        return;
    }
    F2_func_006BBA00();
    if (func_001AF510() != 1) {
        goto block_5;
    }
    var_s0 = &D_00476DD0[D_0048BF60.unk1D];
    goto block_6;
block_5:
    var_s0 = D_00476DD0;
block_6:
    if (D_00720BE0.open == 1) {
        goto block_9;
    }
    if ((s32)D_00720BE0.open >= 4) {
        goto block_9;
    }
    func_006AC8D0(D_00720BE0.open);
block_9:
    if ((u8)D_00720BE0.open >= 6) {
        return;
    }
    switch (D_00720BE0.open) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    }
swNone_0:;
    if (D_0048BF60.unk1E[0] != 0) {
        return;
    }
    temp_s2 = func_005C1060(var_s0) & 0xFF;
    if (func_001B6980(0x54) != 0) {
        if (temp_s2 != 1) {
            return;
        }
        if (!(D_00720BE0.pad & 0x200)) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        if (F2_func_006B6A80() != 0) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        D_0048BF60.unk38 = 0;
        D_0048BF60.unk1E[0] = var_s0->kind + 1;
        memset(D_00389740, 0, 0x10);
        func_006AE420(1, var_s0->kind);
        return;
    }
    if (func_001AF500() != 1) {
        if (temp_s2 != 1) {
            return;
        }
        if (!(D_00720BE0.pad & 0x200)) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        if (F2_func_006B6A80() != 0) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        D_0048BF60.unk38 = 0;
        D_0048BF60.unk1E[0] = var_s0->kind + 1;
        memset(D_00389740, 0, 0x10);
        func_006AE420(1, var_s0->kind);
        return;
    }
    if (!(D_00720BE0.pad & 0x4000)) {
        if (temp_s2 != 1) {
            return;
        }
        if (!(D_00720BE0.pad & 0x200)) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        if (F2_func_006B6A80() != 0) {
            if (!(D_00720BE0.pad & 0x8000)) {
                return;
            }
            D_00720BE0.pad &= 0x7FFF;
            D_0048BF60.unk38 = 0;
            D_0048BF60.unk1E[0] = var_s0->kind + 1;
            memset(D_00389740, 0, 0x10);
            func_005C15E0(var_s0);
            func_006AE420(0, var_s0->kind);
            *D_00389740 = 0;
            return;
        }
        D_0048BF60.unk38 = 0;
        D_0048BF60.unk1E[0] = var_s0->kind + 1;
        memset(D_00389740, 0, 0x10);
        func_006AE420(1, var_s0->kind);
        return;
    }
    if (temp_s2 == 0) {
        return;
    }
    func_006AE420(4, D_0048BF60.unk1D);
    return;
    if (temp_s2 != 1) {
        return;
    }
    if (!(D_00720BE0.pad & 0x200)) {
        if (!(D_00720BE0.pad & 0x8000)) {
            return;
        }
        D_00720BE0.pad &= 0x7FFF;
        D_0048BF60.unk38 = 0;
        D_0048BF60.unk1E[0] = var_s0->kind + 1;
        memset(D_00389740, 0, 0x10);
        func_005C15E0(var_s0);
        func_006AE420(0, var_s0->kind);
        *D_00389740 = 0;
        return;
    }
    if (F2_func_006B6A80() != 0) {
        if (!(D_00720BE0.pad & 0x8000)) {
            return;
        }
        D_00720BE0.pad &= 0x7FFF;
        D_0048BF60.unk38 = 0;
        D_0048BF60.unk1E[0] = var_s0->kind + 1;
        memset(D_00389740, 0, 0x10);
        func_005C15E0(var_s0);
        func_006AE420(0, var_s0->kind);
        *D_00389740 = 0;
        return;
    }
    D_0048BF60.unk38 = 0;
    D_0048BF60.unk1E[0] = var_s0->kind + 1;
    memset(D_00389740, 0, 0x10);
    func_006AE420(1, var_s0->kind);
    return;
    if (!(D_00720BE0.pad & 0x8000)) {
        return;
    }
    D_00720BE0.pad &= 0x7FFF;
    D_0048BF60.unk38 = 0;
    D_0048BF60.unk1E[0] = var_s0->kind + 1;
    memset(D_00389740, 0, 0x10);
    func_005C15E0(var_s0);
    func_006AE420(0, var_s0->kind);
    *D_00389740 = 0;
    return;
swNone_1:;
    func_006AC3C0();
    func_006AA8A0();
    if (*D_00723F9E == 2) {
        func_006B32D0();
        return;
    }
    if (*D_00723F9E == 1) {
        func_006B3600();
        return;
    }
    if (*D_00723F9E == 0) {
        func_006AF010();
        return;
    }
    if (!(D_00720BE0.pad & 0x10)) {
        if (!(*D_00723EA0 & 0x400)) {
            if (!(D_00720BE0.pad & 0x800)) {
                return;
            }
            D_00720BE0.unk33C0 = 2;
            return;
        }
        D_00720BE0.unk33C0 = 1;
        return;
    }
    func_006AE930();
    return;
    func_006AF010();
    return;
    func_006B3600();
    return;
    func_006B32D0();
    return;
    if (!(D_00720BE0.pad & 0x10)) {
        if (!(*D_00723EA0 & 0x400)) {
            if (!(D_00720BE0.pad & 0x800)) {
                return;
            }
            D_00720BE0.unk33C0 = 2;
            return;
        }
        D_00720BE0.unk33C0 = 1;
        return;
    }
    func_006AE930();
    return;
    if (!(*D_00723EA0 & 0x400)) {
        if (!(D_00720BE0.pad & 0x800)) {
            return;
        }
        D_00720BE0.unk33C0 = 2;
        return;
    }
    D_00720BE0.unk33C0 = 1;
    return;
    if (!(D_00720BE0.pad & 0x800)) {
        return;
    }
    D_00720BE0.unk33C0 = 2;
    return;
swNone_2:;
    func_006B38E0();
    return;
swNone_4:;
    func_006B9D20();
    return;
swNone_5:;
    func_006BA610();
    return;
}
#endif
#endif

extern s32 *D_0023BFC8;         /* the texts */
extern u8 *D_0023BFCC;          /* the font's place (NULL: none) */
/* The title window's state (func_006ABD70 shows one): a line below, one down the right side. */
typedef struct {
    s32 on;
    s32 n;              /* 0x04: how many titles */
    s32 timer;          /* 0x08 */
    s32 index;          /* 0x0C: this one */
    u8 *a;              /* 0x10: their numbers */
    u8 *b;              /* 0x14 */
    char (*low)[0x40];  /* 0x18: their lines below */
    char (*side)[0x80]; /* 0x1C: and down the side */
    u8 *glyphs;         /* 0x20: the glyphs of the line below */
    u8 *glyphs2;        /* 0x24: of the one down the side */
    char text[0x40];    /* 0x28 */
    char text2[0x80];   /* 0x68 */
} TitleWin;             /* 0xE8 */
extern TitleWin D_007209B0;
/* (empty) */
void func_006A5A00(void) {
}

/* Clears the text window. */
void func_006ABBA0(void) {
    D_0023BFCC = NULL;
    D_0023BFC8 = NULL;
    memset(&D_007209B0, 0, sizeof(D_007209B0));
    D_00306590.unk2A = 0;
    func_006A5A00();
    D_00306590.unk3E = 0;
}

/* The message's demo stream: its name from the text and speaker, then demo\<name>.adx. */
#include "message.h"
extern char D_0070D868[];   /* "%02d_%02d_%d" */
extern char D_0070D878[];   /* "%s%s.adx" */
extern char D_0070D888[];   /* "demo\\" */
s32 strcmp(const char *a, const char *b);

/* Per room, its demo streams by key. */
typedef struct {
    char *key;
    char *name;
} DemoName;

typedef struct {
    s32 room;           /* negative ends it */
    DemoName *names;    /* NULL key ends it */
} DemoRoom;

extern DemoRoom D_006FE340[];

char *func_006A4E40(char *key);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
s32 sprintf(char *dst, const char *fmt, ...);

#ifndef VERSION_F2
void func_006A4D10(void) {
    char file[0x80];
    char key[0x80];
    char *name;

    sprintf(key, D_0070D868, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    if ((name = func_006A4E40(key)) != NULL) {
        sprintf(file, D_0070D878, D_0070D888, name);
        func_001ADA60(1, 0, (s32)file, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A4D10(void) {
    u8 frame[0x120];

    s8 *temp_v0;

    sprintf((char *)(frame + 0x20), D_0070D868, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who);
    temp_v0 = (s8 *)(func_006A4E40((char *)(frame + 0x20)));
    if (temp_v0 != NULL) {
        memset((frame + 0xA0), 0, 0x80);
        sprintf((char *)(frame + 0xA0), D_0070D878, D_0070D888, temp_v0);
        func_001ADA60(0, 0, (s32) (frame + 0xA0), 0);
    }
}
#endif

void func_001ADC80(s32 n, const char *name);
void func_001ADD00(s32 n);
s32 func_001AD190(s32 n);

/* The same for each of the messages that are up, one after another. */
#ifndef VERSION_F2
void func_006A4D90(void) {
    char file[0x80];
    char key[0x80];
    char *name;
    s32 i;

    for (i = 0; i < D_0048BF60.unk3B; i++) {
        sprintf(key, D_0070D868, D_0048BF60.msgs[i][0], D_0048BF60.msgs[i][1], D_0048BF60.msgs[i][2]);
        if ((name = func_006A4E40(key)) != NULL) {
            sprintf(file, D_0070D878, D_0070D888, name);
            func_001ADC80(1, file);
        }
    }
    func_001ADD00(1);
    func_001AD190(1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006A4D90(void) {
    u8 frame[0x120];
    s32 var_s0;
    s8 *temp_v0_2;

    u8 *temp_v0;

    var_s0 = 0;
    while (var_s0 < (s32)D_0048BF60.unk3B) {
        temp_v0 = (u8 *)&D_0048BF60 + (var_s0 * 3);
        sprintf((char *)(frame + 0x20), D_0070D868, FIELD(temp_v0, u8, 0x66), FIELD(temp_v0, u8, 0x67), FIELD(temp_v0, u8, 0x68));
        temp_v0_2 = (s8 *)(func_006A4E40((char *)(frame + 0x20)));
        if (temp_v0_2 != NULL) {
            sprintf((char *)(frame + 0xA0), D_0070D878, D_0070D888, temp_v0_2);
            func_001ADC80(0, (const char *)(frame + 0xA0));
        }
        var_s0 += 1;
    }
    func_001ADD00(0);
    func_001AD190(0);
}
#endif

/* The demo stream for key in this room (NULL: none). */
char *func_006A4E40(char *key) {
    DemoRoom *r;
    DemoName *n;
    u16 room;

    room = D_00306590.unk1A;
    if (room == 0) {
        return NULL;
    }
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return NULL;
    }
    for (; n->key != NULL; n++) {
        if (strcmp(n->key, key) == 0) {
            return n->name;
        }
    }
    return NULL;
}

/* The titles: a room's file of them (a room's own is in its map file), shown when we come into a room or a
   message plays. */
extern s16 D_0023BB98;
extern char D_0070DB70[];
extern char D_0070DB98[];
extern char D_0070DBA8[];
extern char D_0070DBB8[];
extern char D_0070DBC8[];
extern u8 D_0048BBE0[];         /* per event flag: who set it + 1 */
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001A96E0(const char *name, void *buf);
s32 func_006A6620(void *buf);
char *strcpy(char *d, const char *s);
char *func_0010AA28(const char *s, s32 c);
void func_006AB960(const char *s, char *d);
u8 *func_001B4290(s32 mode, u8 *font);
u8 *func_001B4600(char *s, u8 *dst);
u8 *func_001B5C40(char *s, u8 *glyphs, s32 down);
void func_001B4300(s32 size);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B9140(s32 frames);

/* Finds the texts: kind 0 the message's titles (loaded, 0x2000 bytes at most), else the room's. */
void func_006ABA70(s32 kind) {
    char name[0x100];
    s32 *buf;
    u32 n;

    if (D_0023BB98 == 1) {
        return;
    }
    memset(&D_007209B0, 0, sizeof(D_007209B0));
    D_0023BFCC = (u8 *)(0x236000 + (u32)D_00306590.unk48);
    if (kind == 0) {
        buf = (s32 *)(0x214000 + (u32)D_00306590.unk48);
        if (D_00306590.unk17 == 0) {
            sprintf(name, D_0070DB70, D_00306590.unk1A);
            n = func_001CFBB0(name, buf, 1, 0);
            if (n != 0 && n <= 0x2000) {
                D_0023BFC8 = buf;
            } else {
                D_0023BFC8 = NULL;
            }
        } else {
            sprintf(name, D_0070DB98, D_00306590.unk1A);
            n = func_001A96E0(name, buf);
            if (n != 0 && n <= 0x2000) {
                D_0023BFC8 = buf;
            } else {
                D_0023BFC8 = NULL;
            }
        }
    } else {
        D_0023BFC8 = (s32 *)D_00306590.unk4C;
        if (func_006A6620(D_0023BFC8) == 0) {
            D_0023BFC8 = NULL;
        }
    }
}

/* The line below; when we have the message's item its first line may be a mark to leave out. */
#ifndef VERSION_F2
void func_006ABBF0(TitleWin *w, char *s) {
    char text[0x40];
    char first[0x40];
    char *e;

    func_006AB960(s, text);
    if (D_0048BBE0[D_0035FFD0.item] == D_0048BF60.unk1D + 1) {
        strcpy(first, text);
        e = func_0010AA28(first, '\n');
        if (e != NULL) {
            *e = 0;
            if (strcmp(first, D_0070DBA8) == 0) {
                strcpy(w->text, func_0010AA28(text, '\n') + 1);
                return;
            }
        }
    }
    strcpy(w->text, text);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_001B6150(char *s);
void func_001BFFB0(const char *src, char *dst);

void func_006ABBF0(TitleWin *w, char *s) {
    u8 frame[0xA0];

    s8 *temp_v0;

    func_001BFFB0((char *)s, (char *)(frame + 0x60));
    if (D_0048BBE0[D_0035FFD0.item] == (D_0048BF60.unk1D + 1)) {
        strcpy((char *)(frame + 0x20), (const char *)(frame + 0x60));
        temp_v0 = (s8 *)(func_0010AA28((const char *)(frame + 0x20), 0xA));
        if (temp_v0 != NULL) {
            *temp_v0 = 0;
            if ((F2_func_001B6150((char *)(frame + 0x20)) != 0) && (FIELD(frame, s8, 0x20) == 0x40)) {
                strcpy((char *)((u8 *)(u8 *)w + 0x28), func_0010AA28((const char *)(frame + 0x60), 0xA) + 1);
                return;
            }
        }
    }
    if (FIELD(frame, s8, 0x60) == 0x40) {
        strcpy((char *)((u8 *)(u8 *)w + 0x28), (const char *)(frame + 0x61));
        return;
    }
    strcpy((char *)((u8 *)(u8 *)w + 0x28), (const char *)(frame + 0x60));
}
#endif

/* The line down the side, likewise. */
void func_006ABCB0(TitleWin *w, char *s);
#ifdef NON_MATCHING   /* the order of sprintf's arguments */
#ifndef VERSION_F2
void func_006ABCB0(TitleWin *w, char *s) {
    char text[0x80];
    char first[0x80];
    char *e;

    func_006AB960(s, text);
    if (D_0048BBE0[D_0035FFD0.item] == D_0048BF60.unk1D + 1) {
        strcpy(first, text);
        e = func_0010AA28(first, '\n');
        if (e != NULL) {
            *e = 0;
            if (strcmp(first, D_0070DBB8) == 0) {
                sprintf(w->text2, D_0070DBC8, func_0010AA28(text, '\n') + 1);
                return;
            }
        }
    }
    strcpy(w->text2, text);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006ABCB0(TitleWin *w, char *s) {
    u8 frame[0x120];
    s8 *temp_v0;

    s8 *var_a0;

    func_001BFFB0((char *)s, (char *)(frame + 0xA0));
    var_a0 = (s8 *)((u8 *)(u8 *)w + 0x68);
    if (D_0048BBE0[D_0035FFD0.item] == (D_0048BF60.unk1D + 1)) {
        strcpy((char *)(frame + 0x20), (const char *)(frame + 0xA0));
        temp_v0 = (s8 *)(func_0010AA28((const char *)(frame + 0x20), 0xA));
        if (temp_v0 != NULL) {
            *temp_v0 = 0;
            if (strcmp((const char *)(frame + 0x20), D_0070DBB8) == 0) {
                sprintf((char *)((u8 *)(u8 *)w + 0x68), D_0070DBC8, func_0010AA28((const char *)(frame + 0xA0), 0xA) + 1);
                return;
            }
        }
        var_a0 = (s8 *)((u8 *)(u8 *)w + 0x68);
        goto block_5;
    }
block_5:
    strcpy((char *)var_a0, (const char *)(frame + 0xA0));
}
#endif
#endif

/* A room's title in the room's own file (0x58 bytes each). */
typedef struct {
    u8 unk0;
    u8 room;            /* 0x01 */
    u8 unk2[6];
    char side[0x20];    /* 0x08 */
    char low[0x30];     /* 0x28 */
} RoomTitle;

/* Shows the title of message a, b (kind 0; 2 with what's already loaded) or of room a (kind 1). */
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
#ifdef NON_MATCHING   /* register choice (166 vs 165) */
#ifndef VERSION_F2
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind) {
    TitleWin *w;
    RoomTitle *r;
    s32 i;
    u8 *pa;
    u8 *pb;
    u8 *p;

    if (kind != 2) {
        D_0023BFCC = NULL;
        D_0023BFC8 = NULL;
    }
    if (kind == 1 && D_0048BF60.unk28 != 0) {
        return;
    }
    func_006ABA70(kind);
    if (D_0023BFCC == NULL || D_0023BFC8 == NULL) {
        return;
    }
    w = &D_007209B0;
    w->on = 1;
    w->timer = 0x17;
    w->glyphs = func_001B4290(6, (u8 *)(0x216000 + (u32)D_00306590.unk48));
    if (kind == 0) {
        p = (u8 *)D_0023BFC8;
        w->n = ((s32 *)p)[1];
        p += 8;
        w->a = p;
        p += w->n;
        w->b = p;
        p += w->n;
        w->low = (char (*)[0x40])p;
        p += w->n * 0x40;
        w->side = (char (*)[0x80])p;
        pa = w->a;
        pb = w->b;
        for (i = 0; i < w->n; i++, pa++, pb++) {
            if (*pa == a && *pb == b) {
                break;
            }
        }
        if (i >= w->n) {
            return;
        }
        w->index = i;
        func_006ABBF0(w, w->low[w->index]);
        w->glyphs2 = func_001B4600(w->text, w->glyphs);
        func_006ABCB0(w, w->side[w->index]);
        func_001B4600(w->text2, w->glyphs2);
    } else {
        p = (u8 *)D_0023BFC8;
        i = 0;
        r = (RoomTitle *)(p + ((s32 *)p)[2]);
        for (; r->room != a; r++) {
            if (++i >= 0x7F) {
                return;
            }
        }
        for (i = 0; i < 0x40; i++) {
            w->text[i] = 0;
        }
        for (i = 0; i < 0x80; i++) {
            w->text2[i] = 0;
        }
        func_006AB960(r->low, w->text);
        w->glyphs2 = func_001B4600(w->text, w->glyphs);
        func_006AB960(r->side, w->text2);
        func_001B4600(w->text2, w->glyphs2);
        w->timer = 0x80;
    }
    func_001B9140(1);
    D_00306590.unk3E = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_007209B8;
extern s32 D_007209D0;
extern s32 F2_D_0031388C;
void F2_func_006BB200(s32 arg0);

void func_006ABD70(u8 a, u8 b, s32 c, s32 kind) {
    s32 *temp_a0;
    s32 *var_a4;
    s32 var_a2;
    s32 var_a5;
    s32 var_at;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_a0_2;
    u8 *var_a3;
    u8 *temp_a0_3;

    u8 *var_s0;

    if (kind != 2) {
        D_0023BFCC = NULL;
        D_0023BFC8 = NULL;
    }
    if (kind == 1) {
        if (D_0048BF60.unk28 == 0) {
            goto block_5;
        }
    } else {
block_5:
        F2_func_006BB200(kind);
        if (D_0023BFCC != NULL) {
            if (D_0023BFC8 == NULL) {
                return;
            }
            FIELD((u8 *)&D_007209B0, s32, 0) = 1;
            D_007209B8 = 0x17;
            D_007209D0 = (s32)(func_001B4290(6, (u8 *)(F2_D_0031388C + 0x2000)));
            if (kind == 0) {
                temp_a0 = (s32 *)((u8 *)D_0023BFC8 + 8);
                FIELD((u8 *)&D_007209B0, s32, 4) = (s32)FIELD(D_0023BFC8, s32, 4);
                FIELD((u8 *)&D_007209B0, s32 *, 0x10) = temp_a0;
                temp_a0_2 = (u8 *)temp_a0 + FIELD((u8 *)&D_007209B0, s32, 4);
                FIELD((u8 *)&D_007209B0, u8 *, 0x14) = temp_a0_2;
                temp_a0_3 = temp_a0_2 + FIELD((u8 *)&D_007209B0, s32, 4);
                FIELD((u8 *)&D_007209B0, u8 *, 0x18) = temp_a0_3;
                FIELD((u8 *)&D_007209B0, u8 *, 0x1C) = (u8 *) ((u8 *)temp_a0_3 + (FIELD((u8 *)&D_007209B0, s32, 4) << 6));
                var_a4 = FIELD((u8 *)&D_007209B0, s32 *, 0x10);
                var_a3 = FIELD((u8 *)&D_007209B0, u8 *, 0x14);
                var_a5 = 0;
loop_13:
                if (var_a5 >= FIELD((u8 *)&D_007209B0, s32, 4)) {
                    var_at = var_a5 < FIELD((u8 *)&D_007209B0, s32, 4);
                } else if ((FIELD(var_a4, u8, 0) != (a & 0xFF)) || (var_at = var_a5 < FIELD((u8 *)&D_007209B0, s32, 4), (*var_a3 != (b & 0xFF)))) {
                    var_a4 = (s32 *)((u8 *)var_a4 + 1);
                    var_a3 += 1;
                    var_a5 += 1;
                    goto loop_13;
                }
                if (var_at != 0) {
                    FIELD((u8 *)&D_007209B0, s32, 0xC) = var_a5;
                    func_006ABBF0((TitleWin *)&D_007209B0, (char *)(FIELD((u8 *)&D_007209B0, u8 *, 0x18) + (FIELD((u8 *)&D_007209B0, s32, 0xC) << 6)));
                    FIELD((u8 *)&D_007209B0, u16 *, 0x24) = (u16 *)(func_001B4600((char *)((u8 *)&D_007209B0 + 0x28), (u8 *)(FIELD((u8 *)&D_007209B0, u16 *, 0x20))));
                    func_006ABCB0((TitleWin *)&D_007209B0, (char *)(FIELD((u8 *)&D_007209B0, u8 *, 0x1C) + (FIELD((u8 *)&D_007209B0, s32, 0xC) << 7)));
                    func_001B4600((char *)((u8 *)&D_007209B0 + 0x68), (u8 *)(FIELD((u8 *)&D_007209B0, u16 *, 0x24)));
                    goto block_25;
                }
            } else {
                var_a2 = 0;
                var_s0 = (u8 *)((u8 *)D_0023BFC8 + FIELD(D_0023BFC8, s32, 8));
loop_19:
                if (FIELD(var_s0, u8, 1) == (a & 0xFF)) {
                    var_v1 = 0;
                    do {
                        FIELD((u8 *)&D_007209B0 + var_v1, s8, 0x28) = 0;
                        var_v1 += 1;
                    } while (var_v1 < 0x40);
                    var_v1_2 = 0;
                    do {
                        FIELD((u8 *)&D_007209B0 + var_v1_2, s8, 0x68) = 0;
                        var_v1_2 += 1;
                    } while (var_v1_2 < 0x80);
                    func_001BFFB0((char *)((u8 *)var_s0 + 0x28), (char *)((s8 *) ((u8 *)&D_007209B0 + 0x28)));
                    FIELD((u8 *)&D_007209B0, u16 *, 0x24) = (u16 *)(func_001B4600((char *)((u8 *)&D_007209B0 + 0x28), (u8 *)(FIELD((u8 *)&D_007209B0, u16 *, 0x20))));
                    func_001BFFB0((char *)((u8 *)var_s0 + 8), (char *)((s8 *) ((u8 *)&D_007209B0 + 0x68)));
                    func_001B4600((char *)((u8 *)&D_007209B0 + 0x68), (u8 *)(FIELD((u8 *)&D_007209B0, u16 *, 0x24)));
                    FIELD((u8 *)&D_007209B0, s32, 8) = 0x80;
block_25:
                    func_001B9140(1);
                    D_00306590.unk3E = 1;
                } else {
                    var_a2 += 1;
                    var_s0 = (u8 *)((u8 *)var_s0 + 0x58);
                    if (var_a2 < 0x7F) {
                        goto loop_19;
                    }
                }
            }
        }
    }
}
#endif
#endif

#define TITLE_X(s) ((0x280 - strlen(s) * 12) / 2)

/* Draws the title (the last 20 frames fading), into the second list. */
void func_006AC010(void);
#ifdef NON_MATCHING   /* two registers swapped in the centring */
void func_006AC010(void) {
    TitleWin *w = &D_007209B0;
    char line[0x100];
    char *e;
    u8 *g;

    if (w->on == 0) {
        return;
    }
    if (w->timer == 0) {
        func_006A5A00();
        D_00306590.unk2A = 0;
        D_00306590.unk3E = 0;
        return;
    }
    w->timer--;
    if (D_00306590.unk2A == 0) {
        w->timer = 0;
        return;
    }
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    if (w->timer >= 0x15) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380((((w->timer * 6) & 0xFF) << 24) | 0x808080);
    }
    func_001B4320(0x40, 0x154);
    strcpy(line, w->text);
    e = func_0010AA28(line, '\n');
    if (e != NULL) {
        *e = 0;
        func_001B4320(TITLE_X(line), 0x150);
        g = func_001B5C40(line, w->glyphs, 0);
        strcpy(line, func_0010AA28(w->text, '\n') + 1);
        func_001B4320(TITLE_X(line), 0x168);
        func_001B5C40(line, g, 0);
    } else {
        func_001B4320(TITLE_X(w->text), 0x150);
        func_001B5C40(w->text, w->glyphs, 0);
    }
    func_001B4320(0x228, 0x40);
    func_001B5C40(w->text2, w->glyphs2, 1);
}
#endif

/* The map screen's pictures (func_006B72D0). */
typedef struct {
    s16 xy[3][2];
    u32 color[3];
} MapTri;

extern MapTile D_006FE758;      /* a player's mark: in danger */
extern MapTile D_006FE780;      /* dead */
extern MapSprite D_006FEE10[];  /* the screen's frame */
extern MapSprite D_006FEFF0[];  /* the floor list's frame */
extern s16 D_006FFE38[];        /* by scenario: the frame's title tile */
extern s16 D_006FFE48[];        /* the floor list's */
extern MapTri D_006FFE60[2];    /* our arrow */
extern u8 D_0023B230[];         /* by item kind: its tile */
extern u8 D_00724030[];         /* the room's items (8 bytes each: flags, -, -, -, x, y) */
extern s32 D_00281DBC[];        /* the screen's width */
extern u8 D_0048BF7D[];         /* our player number */
extern f32 D_00239D30;          /* 2 pi */
extern f32 D_00239CA0;          /* pi */
void func_00193920(MapRect2D *line);
void func_001940B0(MapTri *t);
void func_00191610(f32 *v, f32 angle);
void func_00191510(f32 *v, f32 angle);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A7D60(f32 zoom, s32 floor, s32 x, s32 y, f32 scale);
void func_006A8C90(void);
s32 func_006A7080(MapView *v, s32 x, s32 y, f32 *pos);
s32 func_006A6F60(MapView *v, s32 player, f32 *pos);
s32 strlen(const char *s);

/* Draws the map screen: the cross lines, the floor (func_006A7360, func_006A7D60), the room's
   items, our arrow when the floor shown is ours, the other players' marks, the frames, and the
   floor's names. */
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#define MV ((MapView *)D_0023BFB8)
static void mapItems(f32 scale, s16 ox, s16 oy) {
    s32 i;
    u8 *e;
    MapTile *t;
    MapSprite2D sp;
    f32 pos[3];

    for (i = 0; i < 0x40; i++) {
        if (MV->items[i] == 0xFF) {
            break;
        }
        e = &D_00724030[MV->items[i] * 8];
        if (!(e[0] & 0x80)) {
            continue;
        }
        t = &D_006FE570[D_0023B230[e[0] & 0x7F]];
        func_001AE430(4, 5);
        func_0019CD60(1, &D_00720BE0.tex[t->tex]);
        func_001AE9C0(4, D_00720BE0.tex[t->tex]);
        sp.w = t->w;
        sp.h = t->h;
        sp.u0 = t->u;
        sp.v0 = t->v;
        sp.u1 = sp.u0 + sp.w;
        sp.v1 = sp.v0 + sp.h;
        if (MV->zoomStep == 2) {
            sp.w = (s32)(sp.w * scale);
            sp.h = (s32)(sp.h * scale);
        }
        sp.color = -1;
        if (func_006A7080(MV, *(s16 *)(e + 4), *(s16 *)(e + 6), pos) == 1) {
            pos[0] *= MV->zoomScale;
            pos[1] *= MV->zoomScale;
            sp.x = (s16)(s32)pos[0] + ox;
            sp.y = (s16)(s32)pos[1] + oy;
            sp.x -= (s16)(sp.w / 2);
            sp.y -= (s16)(sp.h / 2);
            if (sp.x < 0x280 && sp.x + sp.w > 0 && sp.y < 0x1C0 && sp.y + sp.h > 0) {
                func_001AAB10(&sp);
            }
        }
    }
}

static void mapTileSprite(MapSprite2D *sp, s32 *h, MapTile *t) {
    *h = D_00723EB4[t->tex];
    sp->w = t->w;
    sp->h = t->h;
    sp->u0 = t->u;
    sp->v0 = t->v;
    sp->u1 = sp->u0 + sp->w;
    sp->color = -1;
    sp->v1 = sp->v0 + sp->h;
}

#ifdef PLATFORM_PC
/* Whether player i carries one of the scenario's own items (keys and the like: their ids start at 10000). */
static s32 pc_carries_key(s32 i) {
    s32 k;

    for (k = 0; k < 0x100; k++) {
        if (D_003967D0[k].active != 0 && D_003967D0[k].owner == D_00476DD0[i].unkB98 + 1 && D_003967D0[k].unk6 >= 10000) {
            return 1;
        }
    }
    return 0;
}
#endif

static void mapTextCentred(const char *s, u32 color, s32 w, s32 cw, s32 x, s32 y) {
    s32 n;

    func_001B4380(color);
    n = strlen(s);
    if (n != 0) {
        func_001B4320((w - n * cw) / 2 + x, y);
        func_001B43C0(s);
    }
}

#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006B72D0(void) {
    f32 scale;
    MapRect2D line;
    s32 x0;
    s32 ox;
    s32 oy;
    s16 fx;
    s16 fy;
    f32 zs;
    f32 pos[3];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    MapSprite s;
    MapTri tri;
    MapSprite2D marks[4];
    s32 h[4];

    scale = MV->zoomScale;
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    line.x0 = 0;
    line.y0 = 0xE0;
    line.x1 = D_00281DBC[0];
    line.y1 = 0xE0;
    line.color = 0xA0C00000;
    func_00193920(&line);
    line.x0 = D_00281DBC[0] / 2;
    line.y0 = 0;
    line.x1 = D_00281DBC[0] / 2;
    line.y1 = 0x1C0;
    func_00193920(&line);

    MV->title[0] = 0;
    MV->sub[0] = 0;
    zs = MV->zoomScale;
    x0 = 0x140 - (s32)(MV->panX * zs);
    ox = x0 - (s32)(MV->x * zs);
    oy = (0xE0 - (s32)(MV->panY * zs)) - (s32)(MV->y * zs);
    func_006A7360(MV->zoom, MV->floor, ox, oy, MV->unk20 * zs);
    func_006A8C90();
    func_001AE9C0(0x63, 0x10000);
    func_001AE9C0(0x6C, 0);
    func_001AE430(4, 5);
    func_006A7D60(MV->zoom, MV->floor, ox, oy, MV->unk20 * MV->zoomScale);
    fx = ox;
    fy = oy;

    mapItems(scale, fx, fy);

    if (MV->floor == MV->here) {
        u8 me = D_0048BF7D[0];
        f32 sx = (f32)D_00281DBC[0] / 640.0f;
        f32 a = (D_00239D30 * (f32)((D_00476DD0[me].unk92 + 0x4000) & 0xFFFF)) / 65536.0f;
        s32 cx;
        s16 cy;

        func_0019CD60(1, D_00723EB8);
        func_001AE9C0(4, D_00723EB8[0]);
        zs = MV->zoomScale;
        cx = ox + (s32)(MV->x * zs);
        cy = oy + (s32)(MV->y * zs);
        for (i = 0; i < 2; i++) {
            tri = D_006FFE60[i];
            if (MV->zoomStep == 2) {
                for (j = 0; j < 3; j++) {
                    tri.xy[j][0] = (s32)(tri.xy[j][0] * scale);
                    tri.xy[j][1] = (s32)(tri.xy[j][1] * scale);
                }
            }
            for (j = 0; j < 3; j++) {
                pos[0] = tri.xy[j][0];
                pos[1] = tri.xy[j][1];
                pos[2] = 0.0f;
                func_00191610(pos, a);
                func_00191510(pos, D_00239CA0);
                tri.xy[j][0] = (s32)(sx * ((f32)cx + pos[0]));
                tri.xy[j][1] = cy + (s16)(s32)pos[1];
            }
            if (tri.xy[0][0] < -0x14 || tri.xy[0][0] >= 0x295 ||
                tri.xy[0][1] < -0x14 || tri.xy[0][1] >= 0x1D7) {
                break;
            }
            func_001940B0(&tri);
        }
    }

    /* The other players: [3] fine (animated), [2] tile 0x42+, [1] dead, [0] in danger. */
    func_001AE430(4, 5);
    k = (MV->frames & 0xC) >> 2;
    mapTileSprite(&marks[3], &h[3], &D_006FE570[k + 0x3E]);
    mapTileSprite(&marks[2], &h[2], &D_006FE570[k + 0x42]);
    mapTileSprite(&marks[1], &h[1], &D_006FE780);
    mapTileSprite(&marks[0], &h[0], &D_006FE758);
    if (MV->zoomStep == 2) {
        for (j = 0; j < 4; j++) {
            marks[j].w = (s32)(marks[j].w * scale);
            marks[j].h = (s32)(marks[j].h * scale);
        }
    }
    for (i = 0; i < 4; i++) {
        if (i == D_0048BF7D[0]) {
            continue;
        }
        if (MV->pstate[i] == 0xFF) {
            if (MV->shown[i] == 0 || func_006A6F60(MV, i, pos) != 1) {
                continue;
            }
            k = 3;
        } else {
            if (func_006A6F60(MV, i, pos) != 1) {
                continue;
            }
            k = MV->pstate[i] - 1;
            if (k == 1 && MV->shown[i] != 0) {
                k = 2;
            }
        }
        pos[0] *= MV->zoomScale;
        pos[1] *= MV->zoomScale;
        marks[k].x = (s16)(s32)pos[0] + fx;
        marks[k].y = (s16)(s32)pos[1] + fy;
        marks[k].x -= (s16)(marks[k].w / 2);
        marks[k].y -= (s16)(marks[k].h / 2);
        func_0019CD60(1, &h[k]);
        func_001AE9C0(4, h[k]);
        if (marks[k].x < 0x280 && marks[k].x + marks[k].w > 0 &&
            marks[k].y < 0x1C0 && marks[k].y + marks[k].h > 0) {
            func_001AAB10(&marks[k]);
#ifdef PLATFORM_PC
            if (pc_improved(PC_KEYS) && pc_carries_key(i)) {    /* the map's mark of such an item, at its upper right */
                MapTile *t = &D_006FE570[D_0023B230[3]];
                MapSprite2D key;
                s32 tex;

                mapTileSprite(&key, &tex, t);
                if (MV->zoomStep == 2) {
                    key.w = (s32)(key.w * scale);
                    key.h = (s32)(key.h * scale);
                }
                key.x = marks[k].x + marks[k].w * 3 / 4;
                key.y = marks[k].y - key.h / 2;
                tex = D_00720BE0.tex[t->tex];
                func_0019CD60(1, &tex);
                func_001AE9C0(4, tex);
                func_001AAB10(&key);
            }
#endif
        }
    }

    n = func_006B5B30(D_006FEE10);
    for (i = 0; i < n; i++) {
        s = D_006FEE10[i];
        if (s.id == 0x18) {
            s.id = D_006FFE38[D_00306590.unk2C];
        }
        func_006B9650(&s, 1, -1);
    }
    if (MV->nused >= 2) {
        n = func_006B5B30(D_006FEFF0);
        for (i = 0; i < n; i++) {
            s = D_006FEFF0[i];
            if (s.id == 0x17) {
                s.id = D_006FFE48[D_00306590.unk2C];
            }
            func_006B9650(&s, 1, -1);
        }
        func_001B4340(-2);
        func_001B4300(0x12);
        func_001B4370(0);
        mapTextCentred(MV->name, 0x80808080, 0xD0, 9, 0x104, 0x174);
    }

    mapItems(scale, fx, fy);

    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    mapTextCentred(MV->title, 0x80508080, 0x160, 12, 0x90, 0x1E);
    func_001B4300(0x14);
    mapTextCentred(MV->sub, 0x80808080, 0xD4, 10, 0xD6, 0x43);
    func_006B5A20();
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_001A09A0(void);

void func_006B72D0(void) {
    u8 frame[0x1B0];
    MapSprite *var_a2_3;
    MapSprite *var_a2_4;
    MapSprite *var_s1_3;
    MapSprite *var_s3_3;
    MapTile *temp_s1;
    MapTile *temp_s4_2;
    MapTile *temp_s6_2;
    MapTile *temp_v0_2;
    f32 temp_f0;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f20;
    s16 *var_a1;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_s2_2;
    s16 *var_s3;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a3;
    s16 temp_f0_2;
    s16 temp_v0;
    s16 temp_v0_5;
    s16 temp_v0_6;
    s16 temp_v1_10;
    s16 temp_v1_11;
    s16 temp_v1_15;
    s16 temp_v1_16;
    s16 temp_v1_17;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s6;
    s32 temp_v1_12;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_3;
    s32 var_s3_2;
    s32 var_s3_4;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_v1;
    s64 temp_fp;
    s64 temp_s5;
    u32 temp_v0_7;
    u32 temp_v0_8;
    u32 temp_v0_9;
    u8 temp_v1;
    u8 temp_v1_13;
    u8 temp_v1_14;
    u8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a1;
    u8 *temp_s5_2;
    u8 *temp_s7;
    u8 *temp_v0_3;
    u8 *temp_v0_4;

    u8 *var_a2;

    F2_func_001A09A0();
    func_001AE9B0();
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE430(4, 5);
    func_001AE9C0(0x6C, 0);
    var_f20 = FIELD(D_0023BFB8, f32, 0x6C);
    if (var_f20 < 1.0f) {
        var_f20 = 1.0f;
    }
    FIELD(frame, s16, 0x180) = 0;
    FIELD(frame, s16, 0x182) = 0xE0;
    FIELD(frame, s16, 0x184) = (s16) *D_00281DBC;
    FIELD(frame, s16, 0x186) = 0xE0;
    FIELD(frame, s32, 0x188) = 0xA0C00000;
    func_00193920((MapRect2D *)(frame + 0x180));
    FIELD(frame, s16, 0x180) = (s16)(var_v1 = (*D_00281DBC < 0) ? (s32)(*D_00281DBC + 1) >> 1 : (s32) *D_00281DBC >> 1);
    FIELD(frame, s16, 0x182) = 0;
    FIELD(frame, s16, 0x184) = (s16)var_v1;
    FIELD(frame, s16, 0x186) = 0x1C0;
    func_00193920((MapRect2D *)(frame + 0x180));
    FIELD(D_0023BFB8, s8, 0xD8) = 0;
    FIELD(D_0023BFB8, s8, 0xF8) = 0;
    temp_f3 = FIELD(D_0023BFB8, f32, 0x6C);
    temp_s4 = (0x140 - (s32)((f32)FIELD(D_0023BFB8, s16, 0x2C) * temp_f3)) - (s32)((f32)FIELD(D_0023BFB8, s16, 0x16) * temp_f3);
    temp_s3 = (0xE0 - (s32)((f32)FIELD(D_0023BFB8, s16, 0x2E) * temp_f3)) - (s32)((f32)FIELD(D_0023BFB8, s16, 0x18) * temp_f3);
    func_006A7360(FIELD(D_0023BFB8, f32, 0x1C), (s32)FIELD(D_0023BFB8, u8, 0x14), temp_s4, temp_s3, FIELD(D_0023BFB8, f32, 0x20) * temp_f3);
    func_006A8C90();
    func_006A7D60(FIELD(D_0023BFB8, f32, 0x1C), (s32)FIELD(D_0023BFB8, u8, 0x14), temp_s4, temp_s3, FIELD(D_0023BFB8, f32, 0x20) * FIELD(D_0023BFB8, f32, 0x6C));
    F2_func_001A09A0();
    func_001AE9B0();
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE430(4, 5);
    func_001AE9C0(0x6C, 0);
    var_s2 = 0;
    temp_fp = (s16)(temp_s4);
    FIELD(frame, s32, 0xB0) = (s32)((s16)(temp_s3));
loop_20:
    if (var_s2 < 0x40) {
        temp_v1 = FIELD(((u8 *)D_0023BFB8 + var_s2), u8, 0x128);
        if (temp_v1 != 0xFF) {
            temp_s7 = D_00724030 + (temp_v1 * 8);
            temp_v1_2 = FIELD(temp_s7, u8, 0);
            if (temp_v1_2 & 0x80) {
                temp_s1 = &D_006FE570[D_0023B230[temp_v1_2 & 0x7F]];
                func_001AE430(4, 5);
                func_0019CD60(1, &D_00720BE0.tex[temp_s1->tex]);
                func_001AE9C0(4, (u32)D_00720BE0.tex[temp_s1->tex]);
                FIELD(frame, s16, 0x164) = (s16)temp_s1->w;
                FIELD(frame, s16, 0x166) = (s16)temp_s1->h;
                FIELD(frame, s16, 0x16C) = (s16)temp_s1->u;
                FIELD(frame, s16, 0x16E) = (s16)temp_s1->v;
                FIELD(frame, s16, 0x170) = FIELD(frame, s16, 0x16C) + FIELD(frame, s16, 0x164);
                FIELD(frame, s16, 0x172) = FIELD(frame, s16, 0x16E) + FIELD(frame, s16, 0x166);
                if (FIELD(D_0023BFB8, u8, 2) == 2) {
                    FIELD(frame, s16, 0x164) = (s16)(s32)((f32)FIELD(frame, s16, 0x164) * var_f20);
                    FIELD(frame, s16, 0x166) = (s16)(s32)((f32)FIELD(frame, s16, 0x166) * var_f20);
                }
                FIELD(frame, s32, 0x168) = -1;
                if (func_006A7080(D_0023BFB8, (s32)FIELD(temp_s7, s16, 4), (s32)FIELD(temp_s7, s16, 6), (f32 *)(frame + 0x190)) == 1) {
                    temp_f0 = FIELD(frame, f32, 0x190) * FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, f32, 0x190) = temp_f0;
                    FIELD(frame, f32, 0x194) *= FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, s16, 0x160) = ((s16)((s32)temp_f0)) + temp_fp;
                    FIELD(frame, s16, 0x162) = ((s16)((s32)FIELD(frame, f32, 0x194))) + FIELD(frame, s32, 0xB0);
                    temp_v1_3 = FIELD(frame, s16, 0x164);
                    FIELD(frame, s16, 0x160) -= (s16)(((temp_v1_3 < 0) ? (s32)(temp_v1_3 + 1) >> 1 : temp_v1_3 >> 1));
                    temp_v1_4 = FIELD(frame, s16, 0x166);
                    FIELD(frame, s16, 0x162) -= ((s16)(((temp_v1_4 < 0) ? (s32)(temp_v1_4 + 1) >> 1 : temp_v1_4 >> 1)));
                    if ((FIELD(frame, s16, 0x160) < 0x280) && ((FIELD(frame, s16, 0x160) + FIELD(frame, s16, 0x164)) > 0)) {
                        temp_v1_5 = FIELD(frame, s16, 0x162);
                        if ((temp_v1_5 < 0x1C0) && ((temp_v1_5 + FIELD(frame, s16, 0x166)) > 0)) {
                            func_001AAB10((MapSprite2D *)(frame + 0x160));
                        }
                    }
                }
            }
            var_s2 += 1;
            goto loop_20;
        }
    }
    if (FIELD(D_0023BFB8, u8, 0x14) == FIELD(D_0023BFB8, u8, 0x1A)) {
        temp_f21 = (f32) *D_00281DBC / 640.0f;
        temp_f22 = (D_00239D30 * (f32)((FIELD(((u8 *)&D_00476DD0->unk92 + (D_0048BF60.unk1D * 0x1100)), s16, 0) + 0x4000) & 0xFFFF)) / 65536.0f;
        func_0019CD60(1, D_00723EB8);
        func_001AE9C0(4, (u32) *D_00723EB8);
        var_s1 = 0;
        temp_f2 = FIELD(D_0023BFB8, f32, 0x6C);
        temp_s6 = temp_s4 + (s32)((f32)FIELD(D_0023BFB8, s16, 0x16) * temp_f2);
        temp_s5 = (s16)((temp_s3 + (s32)((f32)FIELD(D_0023BFB8, s16, 0x18) * temp_f2)));
loop_34:
        if (var_s1 < 2) {
            var_a1 = (s16 *)(frame + 0x140);
            var_a0 = 6;
            var_a2 = (u8 *)((u8 *)D_006FFE60 + (var_s1 * 0x18));
            do {
                var_a0 -= 1;
                temp_v0 = FIELD(var_a2, s16, 2);
                FIELD(var_a1, s16, 0) = FIELD(var_a2, s16, 0);
                var_a2 = (u8 *)((u8 *)var_a2 + 4);
                FIELD(var_a1, s16, 2) = temp_v0;
                var_a1 = (s16 *)((u8 *)var_a1 + 4);
            } while (var_a0 > 0);
            var_s2_2 = (s16 *)(frame + 0x140);
            if (FIELD(D_0023BFB8, u8, 2) == 2) {
                FIELD(frame, s16, 0x140) = (s16)(s32)((f32)FIELD(frame, s16, 0x140) * var_f20);
                FIELD(frame, s16, 0x142) = (s16)(s32)((f32)FIELD(frame, s16, 0x142) * var_f20);
                FIELD(frame, s16, 0x144) = (s16)(s32)((f32)FIELD(frame, s16, 0x144) * var_f20);
                FIELD(frame, s16, 0x146) = (s16)(s32)((f32)FIELD(frame, s16, 0x146) * var_f20);
                FIELD(frame, s16, 0x148) = (s16)(s32)((f32)FIELD(frame, s16, 0x148) * var_f20);
                FIELD(frame, s16, 0x14A) = (s16)(s32)((f32)FIELD(frame, s16, 0x14A) * var_f20);
            }
            var_s4 = 0;
            var_s3 = var_s2_2;
            do {
                FIELD(frame, f32, 0x190) = (f32)FIELD(var_s2_2, s16, 0);
                temp_f0_2 = FIELD(var_s2_2, s16, 2);
                var_s2_2 = (s16 *)((u8 *)var_s2_2 + 4);
                FIELD(frame, f32, 0x194) = (f32)temp_f0_2;
                FIELD(frame, s32, 0x198) = 0;
                func_00191610((f32 *)(frame + 0x190), temp_f22);
                func_00191510((f32 *)(frame + 0x190), D_00239CA0);
                var_s4 += 1;
                FIELD(var_s3, s16, 0) = (s16)(s32)(temp_f21 * ((f32)temp_s6 + FIELD(frame, f32, 0x190)));
                FIELD(var_s3, s16, 2) = (s16)(temp_s5 + ((s16)((s32)FIELD(frame, f32, 0x194))));
                var_s3 = (s16 *)((u8 *)var_s3 + 4);
            } while (var_s4 < 3);
            if ((FIELD(frame, s16, 0x140) >= -0x14) && (FIELD(frame, s16, 0x140) < 0x295)) {
                temp_v1_6 = FIELD(frame, s16, 0x142);
                if ((temp_v1_6 >= -0x14) && (temp_v1_6 < 0x1D7)) {
                    func_001940B0((MapTri *)(frame + 0x140));
                    var_s1 += 1;
                    goto loop_34;
                }
            }
        }
    }
    func_001AE430(4, 5);
    temp_s6_2 = &D_006FE570[((s32)(FIELD(D_0023BFB8, s16, 0xE) & 0xC) >> 2) + 0x3E];
    FIELD(frame, s32, 0xEC) = D_00723EB4[temp_s6_2->tex];
    FIELD(frame, s16, 0x130) = (s16)temp_s6_2->w;
    FIELD(frame, s16, 0x132) = (s16)temp_s6_2->h;
    FIELD(frame, s16, 0x138) = (s16)temp_s6_2->u;
    FIELD(frame, s16, 0x13A) = (s16)temp_s6_2->v;
    FIELD(frame, s16, 0x13C) = FIELD(frame, s16, 0x138) + FIELD(frame, s16, 0x130);
    FIELD(frame, s32, 0x134) = -1;
    FIELD(frame, s16, 0x13E) = FIELD(frame, s16, 0x13A) + FIELD(frame, s16, 0x132);
    temp_v0_2 = &D_006FE570[((s32)(FIELD(D_0023BFB8, s16, 0xE) & 0xC) >> 2) + 0x42];
    FIELD(frame, s32, 0xE8) = D_00723EB4[temp_v0_2->tex];
    FIELD(frame, s16, 0x11C) = (s16)temp_v0_2->w;
    FIELD(frame, s16, 0x11E) = (s16)temp_v0_2->h;
    FIELD(frame, s16, 0x124) = (s16)temp_v0_2->u;
    FIELD(frame, s16, 0x126) = (s16)temp_v0_2->v;
    FIELD(frame, s16, 0x128) = FIELD(frame, s16, 0x124) + FIELD(frame, s16, 0x11C);
    FIELD(frame, s32, 0x120) = -1;
    FIELD(frame, s16, 0x12A) = FIELD(frame, s16, 0x126) + FIELD(frame, s16, 0x11E);
    FIELD(frame, s32, 0xE4) = D_00723EB4[D_006FE780.tex];
    FIELD(frame, s16, 0x108) = (s16)D_006FE780.w;
    FIELD(frame, s16, 0x10A) = (s16)D_006FE780.h;
    FIELD(frame, s16, 0x110) = (s16)D_006FE780.u;
    FIELD(frame, s16, 0x112) = (s16)D_006FE780.v;
    FIELD(frame, s16, 0x114) = FIELD(frame, s16, 0x110) + FIELD(frame, s16, 0x108);
    FIELD(frame, s32, 0x10C) = -1;
    FIELD(frame, s16, 0x116) = FIELD(frame, s16, 0x112) + FIELD(frame, s16, 0x10A);
    FIELD(frame, s32, 0xE0) = D_00723EB4[D_006FE758.tex];
    FIELD(frame, s16, 0xF4) = (s16)D_006FE758.w;
    FIELD(frame, s16, 0xF6) = (s16)D_006FE758.h;
    FIELD(frame, s16, 0xFC) = (s16)D_006FE758.u;
    FIELD(frame, s16, 0xFE) = (s16)D_006FE758.v;
    FIELD(frame, s16, 0x100) = FIELD(frame, s16, 0xFC) + FIELD(frame, s16, 0xF4);
    FIELD(frame, s32, 0xF8) = -1;
    FIELD(frame, s16, 0x102) = FIELD(frame, s16, 0xFE) + FIELD(frame, s16, 0xF6);
    var_s4_2 = 0;
    if (FIELD(D_0023BFB8, u8, 2) == 2) {
        FIELD(frame, s16, 0xF4) = (s16)(s32)((f32)FIELD(frame, s16, 0xF4) * var_f20);
        FIELD(frame, s16, 0xF6) = (s16)(s32)((f32)FIELD(frame, s16, 0xF6) * var_f20);
        FIELD(frame, s16, 0x108) = (s16)(s32)((f32)FIELD(frame, s16, 0x108) * var_f20);
        FIELD(frame, s16, 0x10A) = (s16)(s32)((f32)FIELD(frame, s16, 0x10A) * var_f20);
        FIELD(frame, s16, 0x11C) = (s16)(s32)((f32)FIELD(frame, s16, 0x11C) * var_f20);
        FIELD(frame, s16, 0x11E) = (s16)(s32)((f32)FIELD(frame, s16, 0x11E) * var_f20);
        FIELD(frame, s16, 0x130) = (s16)(s32)((f32)FIELD(frame, s16, 0x130) * var_f20);
        FIELD(frame, s16, 0x132) = (s16)(s32)((f32)FIELD(frame, s16, 0x132) * var_f20);
        var_s4_2 = 0;
    }
    do {
        if (var_s4_2 != D_0048BF60.unk1D) {
            temp_a1 = (u8 *)D_0023BFB8 + var_s4_2;
            if (FIELD(temp_a1, u8, 0x168) == 0xFF) {
                if ((FIELD(temp_a1, u8, 0x70) != 0) && (func_006A6F60(D_0023BFB8, var_s4_2, (f32 *)(frame + 0x190)) == 1)) {
                    temp_f0_3 = FIELD(frame, f32, 0x190) * FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, f32, 0x190) = temp_f0_3;
                    FIELD(frame, f32, 0x194) *= FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, s16, 0x12C) = ((s16)((s32)temp_f0_3)) + temp_fp;
                    FIELD(frame, s16, 0x12E) = ((s16)((s32)FIELD(frame, f32, 0x194))) + FIELD(frame, s32, 0xB0);
                    temp_v1_7 = FIELD(frame, s16, 0x130);
                    FIELD(frame, s16, 0x12C) -= (s16)(((temp_v1_7 < 0) ? (s32)(temp_v1_7 + 1) >> 1 : temp_v1_7 >> 1));
                    temp_v1_8 = FIELD(frame, s16, 0x132);
                    FIELD(frame, s16, 0x12E) -= (s16)(((temp_v1_8 < 0) ? (s32)(temp_v1_8 + 1) >> 1 : temp_v1_8 >> 1));
                    func_0019CD60(1, (s32 *)(frame + 0xEC));
                    func_001AE9C0(4, (u32)FIELD(frame, s32, 0xEC));
                    temp_v1_9 = FIELD(frame, s16, 0x12C);
                    if ((temp_v1_9 < 0x280) && ((temp_v1_9 + FIELD(frame, s16, 0x130)) > 0)) {
                        temp_v1_10 = FIELD(frame, s16, 0x12E);
                        if ((temp_v1_10 < 0x1C0) && ((temp_v1_10 + FIELD(frame, s16, 0x132)) > 0)) {
                            func_001AAB10((MapSprite2D *)(frame + 0x12C));
                        }
                    }
                }
            } else if (func_006A6F60(D_0023BFB8, var_s4_2, (f32 *)(frame + 0x190)) == 1) {
                temp_a0 = (u8 *)D_0023BFB8 + var_s4_2;
                var_s3_2 = FIELD(temp_a0, u8, 0x168) - 1;
                if ((var_s3_2 == 1) && (FIELD(temp_a0, u8, 0x70) != 0)) {
                    var_s3_2 = 2;
                }
                temp_v0_3 = (u8 *)((var_s3_2 * 4) + (s32)frame);
                temp_f0_4 = FIELD(frame, f32, 0x190) * FIELD(D_0023BFB8, f32, 0x6C);
                FIELD(frame, f32, 0x190) = temp_f0_4;
                FIELD(frame, f32, 0x194) *= FIELD(D_0023BFB8, f32, 0x6C);
                func_0019CD60(1, (s32 *)((u8 *)temp_v0_3 + 0xE0));
                func_001AE9C0(4, FIELD(temp_v0_3, u32, 0xE0));
                temp_v0_4 = (u8 *)((var_s3_2 * 0x14) + (s32)frame);
                temp_a0_2 = (u8 *)temp_v0_4 + 0xF0;
                FIELD(temp_v0_4, s16, 0xF0) = (s16)(((s16)((s32)temp_f0_4)) + temp_fp);
                FIELD(temp_a0_2, s16, 2) = (s16)(((s16)((s32)FIELD(frame, f32, 0x194))) + FIELD(frame, s32, 0xB0));
                temp_a2 = FIELD(temp_a0_2, s16, 4);
                FIELD(temp_v0_4, s16, 0xF0) -= ((s16)(((temp_a2 < 0) ? (s32)(temp_a2 + 1) >> 1 : temp_a2 >> 1)));
                temp_a3 = FIELD(temp_a0_2, s16, 6);
                FIELD(temp_a0_2, s16, 2) = (s16)(FIELD(temp_a0_2, s16, 2) - ((s16)(((temp_a3 < 0) ? (s32)(temp_a3 + 1) >> 1 : temp_a3 >> 1))));
                temp_a2_2 = FIELD(temp_v0_4, s16, 0xF0);
                if ((temp_a2_2 < 0x280) && ((temp_a2_2 + FIELD(temp_a0_2, s16, 4)) > 0)) {
                    temp_v1_11 = FIELD(temp_a0_2, s16, 2);
                    if ((temp_v1_11 < 0x1C0) && ((temp_v1_11 + FIELD(temp_a0_2, s16, 6)) > 0)) {
                        func_001AAB10((MapSprite2D *)temp_a0_2);
                    }
                }
            }
        }
        var_s4_2 += 1;
    } while (var_s4_2 < 4);
    var_s3_3 = D_006FEE10;
    temp_s1_2 = func_006B5B30(D_006FEE10);
    var_s2_3 = 0;
loop_72:
    var_a1_2 = (s16 *)(frame + 0x1A0);
    if (var_s2_3 < temp_s1_2) {
        var_a0_2 = 3;
        var_a2_3 = var_s3_3;
        do {
            var_a0_2 -= 1;
            temp_v0_5 = FIELD(var_a2_3, s16, 2);
            FIELD(var_a1_2, s16, 0) = var_a2_3->id;
            var_a2_3 = (MapSprite *)((u8 *)var_a2_3 + 4);
            FIELD(var_a1_2, s16, 2) = temp_v0_5;
            var_a1_2 = (s16 *)((u8 *)var_a1_2 + 4);
        } while (var_a0_2 > 0);
        if (FIELD(frame, s16, 0x1A0) == 0x18) {
            FIELD(frame, s16, 0x1A0) = D_006FFE38[D_00306590.unk2C];
        }
        func_006B9650((MapSprite *) (frame + 0x1A0), 1, -1);
        var_s2_3 += 1;
        var_s3_3 = (MapSprite *)((u8 *)var_s3_3 + 0xC);
        goto loop_72;
    }
    var_s1_2 = 0;
    if ((s32)FIELD(D_0023BFB8, u8, 0x36) >= 2) {
        if (F2_func_006B80C0() == 0) {
            var_s1_3 = D_006FEFF0;
            temp_s2 = func_006B5B30(D_006FEFF0);
            var_s3_4 = 0;
loop_81:
            var_a1_3 = (s16 *)(frame + 0x1A0);
            if (var_s3_4 < temp_s2) {
                var_a0_3 = 3;
                var_a2_4 = var_s1_3;
                do {
                    var_a0_3 -= 1;
                    temp_v0_6 = FIELD(var_a2_4, s16, 2);
                    FIELD(var_a1_3, s16, 0) = var_a2_4->id;
                    var_a2_4 = (MapSprite *)((u8 *)var_a2_4 + 4);
                    FIELD(var_a1_3, s16, 2) = temp_v0_6;
                    var_a1_3 = (s16 *)((u8 *)var_a1_3 + 4);
                } while (var_a0_3 > 0);
                if (FIELD(frame, s16, 0x1A0) == 0x17) {
                    FIELD(frame, s16, 0x1A0) = D_006FFE48[D_00306590.unk2C];
                }
                func_006B9650((MapSprite *) (frame + 0x1A0), 1, -1);
                var_s3_4 += 1;
                var_s1_3 = (MapSprite *)((u8 *)var_s1_3 + 0xC);
                goto loop_81;
            }
            func_001B4340(-2);
            func_001B4300(0x12);
            func_001B4370(0);
            func_001B4380(0x80808080);
            temp_v0_7 = strlen((const char *)((u8 *)D_0023BFB8 + 0xB8));
            if (temp_v0_7 != 0) {
                temp_v1_12 = 0xD0 - (temp_v0_7 * 9);
                func_001B4320(((temp_v1_12 < 0) ? (s32)(temp_v1_12 + 1) >> 1 : temp_v1_12 >> 1) + 0x104, 0x174);
                func_001B43C0((const char *)((u8 *)D_0023BFB8 + 0xB8));
            }
        }
        var_s1_2 = 0;
    }
loop_103:
    if (var_s1_2 < 0x40) {
        temp_v1_13 = FIELD(((u8 *)D_0023BFB8 + var_s1_2), u8, 0x128);
        if (temp_v1_13 != 0xFF) {
            temp_s5_2 = D_00724030 + (temp_v1_13 * 8);
            temp_v1_14 = FIELD(temp_s5_2, u8, 0);
            if (temp_v1_14 & 0x80) {
                temp_s4_2 = &D_006FE570[D_0023B230[temp_v1_14 & 0x7F]];
                func_001AE430(4, 5);
                func_0019CD60(1, &D_00720BE0.tex[temp_s4_2->tex]);
                func_001AE9C0(4, (u32)D_00720BE0.tex[temp_s4_2->tex]);
                FIELD(frame, s16, 0xC4) = (s16)temp_s4_2->w;
                FIELD(frame, s16, 0xC6) = (s16)temp_s4_2->h;
                FIELD(frame, s16, 0xCC) = (s16)temp_s4_2->u;
                FIELD(frame, s16, 0xCE) = (s16)temp_s4_2->v;
                FIELD(frame, s16, 0xD0) = FIELD(frame, s16, 0xCC) + FIELD(frame, s16, 0xC4);
                FIELD(frame, s16, 0xD2) = FIELD(frame, s16, 0xCE) + FIELD(frame, s16, 0xC6);
                if (FIELD(D_0023BFB8, u8, 2) == 2) {
                    FIELD(frame, s16, 0xC4) = (s16)(s32)((f32)FIELD(frame, s16, 0xC4) * var_f20);
                    FIELD(frame, s16, 0xC6) = (s16)(s32)((f32)FIELD(frame, s16, 0xC6) * var_f20);
                }
                FIELD(frame, s32, 0xC8) = -1;
                if (func_006A7080(D_0023BFB8, (s32)FIELD(temp_s5_2, s16, 4), (s32)FIELD(temp_s5_2, s16, 6), (f32 *)(frame + 0x190)) == 1) {
                    temp_f0_5 = FIELD(frame, f32, 0x190) * FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, f32, 0x190) = temp_f0_5;
                    FIELD(frame, f32, 0x194) *= FIELD(D_0023BFB8, f32, 0x6C);
                    FIELD(frame, s16, 0xC0) = ((s16)((s32)temp_f0_5)) + temp_fp;
                    FIELD(frame, s16, 0xC2) = ((s16)((s32)FIELD(frame, f32, 0x194))) + FIELD(frame, s32, 0xB0);
                    temp_v1_15 = FIELD(frame, s16, 0xC4);
                    FIELD(frame, s16, 0xC0) -= (s16)(((temp_v1_15 < 0) ? (s32)(temp_v1_15 + 1) >> 1 : temp_v1_15 >> 1));
                    temp_v1_16 = FIELD(frame, s16, 0xC6);
                    FIELD(frame, s16, 0xC2) -= (s16)(((temp_v1_16 < 0) ? (s32)(temp_v1_16 + 1) >> 1 : temp_v1_16 >> 1));
                    if ((FIELD(frame, s16, 0xC0) < 0x280) && ((FIELD(frame, s16, 0xC0) + FIELD(frame, s16, 0xC4)) > 0)) {
                        temp_v1_17 = FIELD(frame, s16, 0xC2);
                        if ((temp_v1_17 < 0x1C0) && ((temp_v1_17 + FIELD(frame, s16, 0xC6)) > 0)) {
                            func_001AAB10((MapSprite2D *)(frame + 0xC0));
                        }
                    }
                }
            }
            var_s1_2 += 1;
            goto loop_103;
        }
    }
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80508080);
    temp_v0_8 = strlen((const char *)((u8 *)D_0023BFB8 + 0xD8));
    if (temp_v0_8 != 0) {
        temp_v1_18 = 0x160 - (temp_v0_8 * 0xC);
        func_001B4320(((temp_v1_18 < 0) ? (s32)(temp_v1_18 + 1) >> 1 : temp_v1_18 >> 1) + 0x90, 0x1E);
        func_001B43C0((const char *)((u8 *)D_0023BFB8 + 0xD8));
    }
    func_001B4300(0x14);
    func_001B4380(0x80808080);
    temp_v0_9 = strlen((const char *)((u8 *)D_0023BFB8 + 0xF8));
    if (temp_v0_9 != 0) {
        temp_v1_19 = 0xD4 - (temp_v0_9 * 0xA);
        func_001B4320(((temp_v1_19 < 0) ? (s32)(temp_v1_19 + 1) >> 1 : temp_v1_19 >> 1) + 0xD6, 0x43);
        func_001B43C0((const char *)((u8 *)D_0023BFB8 + 0xF8));
    }
    func_006B5A20();
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#endif
#endif
#undef MV
#endif

/* A room item's mark on the map (D_00724030, 0x40 of them). */
typedef struct {
    u8 flags;           /* 0x0: 0x80 used, bits 0-6 its kind (func_00584C40 - 1) */
    u8 slot;            /* 0x1: its item slot */
    u16 room;           /* 0x2 */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
} MapItem;

/* Takes the mark of item slot off the map. */
void func_006B9CD0(s32 slot) {
    MapItem *e = (MapItem *)D_00724030;
    s32 i;

    for (i = 0; i < 0x40; i++, e++) {
        if ((e->flags & 0x80) && e->slot == slot) {
            e->flags &= 0x7F;
            return;
        }
    }
}

/* Puts mark m on the map (kind 5 as 4): over the item's own mark only when that is a kind 4;
   when the map is full the oldest goes. */
void func_006B9A20(MapItem *m);
#ifdef NON_MATCHING   /* a nop left in the first test's delay slot */
void func_006B9A20(MapItem *m) {
    MapItem *e;
    s32 i;

    if (m->flags == 5) {
        m->flags = 4;
    }
    e = (MapItem *)D_00724030;
    for (i = 0; i < 0x40; i++, e++) {
        if (!(e->flags & 0x80)) {
            break;
        }
        if (e->slot == m->slot) {
            if ((e->flags & 0x7F) != 4) {
                return;
            }
            func_006B9CD0(e->slot);
            break;
        }
    }
    if (i >= 0x40) {
        MapItem *f;
        e = (MapItem *)D_00724030;
        f = (MapItem *)D_00724030 + 1;
        for (i = 0; i < 0x3F; i++) {
            *e++ = *f++;
        }
    }
    *e = *m;
    e->flags = (e->flags & 0x7F) | 0x80;
}
#endif

/* Whether the virus gauge holds the map open (D_00720BE0.open - 1). */
s32 func_006AE410(void) {
    return D_00720BE0.open - 1;
}

/* Takes the mark of item slot off the map, closing the gap. */
void func_006B9B50(s32 slot) {
    MapItem *e = (MapItem *)D_00724030;
    MapItem *f;
    s32 i;

    for (i = 0; i < 0x40; i++, e++) {
        if ((e->flags & 0x80) && e->slot == slot) {
            e->flags &= 0x7F;
            break;
        }
    }
    for (f = e + 1; i < 0x3F; i++) {
        *e++ = *f++;
    }
}

/* Takes the kind 4 marks off the map, and closes the gaps. */
void func_006B9BE0(void) {
    MapItem *e;
    MapItem *f;
    MapItem *d;
    s32 i;
    s32 j;

    for (e = (MapItem *)D_00724030, i = 0; i < 0x40; i++, e++) {
        if ((e->flags & 0x80) && (e->flags & 0x7F) == 4) {
            func_006B9CD0(e->slot);
        }
    }
    for (i = 0, e = (MapItem *)D_00724030; i < 0x40; i++, e++) {
        if (!(e->flags & 0x80)) {
            d = e;
            f = e + 1;
            for (j = i; j < 0x3F; j++) {
                *d++ = *f++;
            }
            d->flags = 0;
        }
    }
}

extern char D_00720790[];       /* the message */
extern char D_0070DBF0[];       /* "... を手に入れた" style format */
extern char D_0070DC10[];       /* the English patch's */
char *func_006ACBC0(u16 id);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);

/* Tells player (when it is us and the map isn't in mode 0x10) that item id was taken. */
void func_006ACD70(u16 id, u8 player);
#ifdef NON_MATCHING   /* the centring's registers swap */
void func_006ACD70(u16 id, u8 player) {
    char *name;

    if (player != D_0048BF7D[0]) {
        return;
    }
    if (D_00720BE0.unk5[0] == 0x10) {
        return;
    }
    D_00720790[0] = 0;
    name = func_006ACBC0(id);
    if (D_00306590.unk3D == 0) {
        sprintf(D_00720790, D_0070DBF0, name);
    } else {
        sprintf(D_00720790, D_0070DC10, name);
    }
    func_001B3720(7, (0x280 - (s32)((strlen(D_00720790) - 8) * 10)) / 2, 0x17C, 0x5A, 0x14, (u8 *)D_00720790);
}
#endif

/* Copies message s (bytes inverted) into d. */
void func_006AB960(const char *s, char *d) {
    s32 n = strlen(s);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*s == 0) {
            break;
        }
        *d++ = *s++ ^ 0xFF;
    }
    *d = 0;
}

/* The room messages' block (of four, 0x1084 bytes) for room, or NULL. */
u8 *func_006B9860(u8 room) {
    u8 *p = D_0023BFC4;
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; p += 0x1084, i++) {
        if (p[0] == room) {
            return p;
        }
    }
    return NULL;
}

extern char D_00723FA2[];       /* an item's name */
extern u16 D_006FE4E0[9][2];    /* item id ranges: first, count */
extern u8 D_006FE508[];         /* each range's first and last entry in the common messages */

/* Item id's name: a room item's from the room's messages (ids from 10000), else from the common
   ones; "" when it has none. */
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
char *func_006ACBC0(u16 id) {
    char *e = NULL;
    u8 *t;
    u8 *q;
    s32 i;
    s32 j;
    s32 k;
    s32 last;

    D_00723FA2[0] = 0;
    if (id >= 10000) {
        t = func_006B9860(D_00306590.unk1A);
        if (t != NULL) {
            k = id - D_00723EC4[0];
            for (i = 0, q = t + 4; i < 0x20; i++, q += 4) {
                if (q[3] == k) {
                    break;
                }
            }
            if (t[3] >= i) {
                e = (char *)t + (i << 6) + 0x84;
            }
        }
    } else {
        t = D_0023BFC0;
        if (t != NULL) {
            for (j = 0; j < 9; j++) {
                if (id < D_006FE4E0[j][0] + D_006FE4E0[j][1]) {
                    break;
                }
            }
            if (j >= 9) {
                j = 8;
            }
            i = D_006FE508[j];
            last = D_006FE508[j + 1];
            k = id - D_006FE4E0[j][0];
            for (q = t + 4 + i * 4; i <= last; i++, q += 4) {
                if (q[3] == k) {
                    break;
                }
            }
            if (i <= last) {
                e = (char *)t + (i << 6) + 0x204;
            }
        }
    }
    if (e == NULL) {
        return D_00723FA2;
    }
    func_006AB960(e, D_00723FA2);
    return D_00723FA2;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006FE509[];

char *func_006ACBC0(u16 id) {
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_a3;
    s32 var_at;
    s8 *var_s0;
    u16 *temp_a0;
    u8 *temp_v0;
    u8 *var_a2;
    u8 temp_a3;
    u8 var_a4;

    u8 *var_a2_2;

    temp_v1 = id & 0xFFFF;
    *D_00723FA2 = 0;
    var_s0 = NULL;
    if (temp_v1 >= 0x2710) {
        temp_v0 = func_006B9860(FIELD(&D_00306590, u8, 0x1A));
        if (temp_v0 != NULL) {
            var_a2 = temp_v0 + 4;
            var_a1 = 0;
loop_5:
            if (var_a1 < 0x20) {
                if (((id & 0xFFFF) - *D_00723EC4) != FIELD(var_a2, u8, 3)) {
                    var_a1 += 1;
                    var_a2 += 4;
                    goto loop_5;
                }
            }
            if ((s32)FIELD(temp_v0, u8, 3) >= var_a1) {
                var_s0 = (s8 *)(temp_v0 + (var_a1 << 6) + 0x84);
            }
        }
    } else if (D_0023BFC0 != NULL) {
        var_a3 = 0;
loop_12:
        if (var_a3 >= 9) {
            var_a0 = var_a3 < 9;
        } else {
            temp_a0 = D_006FE4E0[var_a3];
            var_a0 = var_a3 < 9;
            if (temp_v1 >= (FIELD(temp_a0, u16, 0) + temp_a0[1])) {
                var_a3 += 1;
                goto loop_12;
            }
        }
        if (var_a0 == 0) {
            var_a3 = 8;
        }
        var_a4 = D_006FE508[var_a3];
        temp_a3 = D_006FE509[var_a3];
        var_a2_2 = D_0023BFC0 + 4 + (var_a4 * 4);
loop_19:
        if ((s32)temp_a3 < (s32)var_a4) {
            var_at = (s32)temp_a3 < (s32)var_a4;
        } else {
            var_at = (s32)temp_a3 < (s32)var_a4;
            if ((temp_v1 - *D_006FE4E0[var_a3]) != FIELD(var_a2_2, u8, 3)) {
                var_a4 += 1;
                var_a2_2 = (u8 *)((u8 *)var_a2_2 + 4);
                goto loop_19;
            }
        }
        if (var_at == 0) {
            var_s0 = (s8 *)(D_0023BFC0 + (var_a4 << 6) + 0x204);
        }
    }
    if (var_s0 == NULL) {
        return (char *)D_00723FA2;
    }
    func_001BFFB0((char *)var_s0, D_00723FA2);
    return (char *)D_00723FA2;
}
#endif
#endif

extern u16 D_00358F00[][6];     /* the characters' models (0x3E7 ends) */
extern char *D_0023B1A8[];      /* an item with no name: common, room */
ItemInfo *func_00583E30(u8 i);
char *func_001C0180(s32 n);
char *strcpy(char *d, const char *s);
extern u8 D_00720BD5[];         /* per player: the menu shows its dropped items */
extern u8 D_0048AC10[];

/* Model id's entry in D_00358F00, or -1. */
s32 func_006AAFC0(s32 id) {
    u16 *p = D_00358F00[0];
    s32 i = 0;

    for (;;) {
        if (*p == 0x3E7) {
            return -1;
        }
        if (*p == id) {
            return i;
        }
        p += 6;
        i++;
    }
}

/* Fills item menu entry e from item slot s: its id, count, name and description (from the
   room's or the common messages; else D_0023B1A8's). */
void func_006ADE30(ItemSlot *s, MenuItem *e);
#ifdef NON_MATCHING   /* first draft (the original repeats the type fill inline) */
#ifndef VERSION_F2
void func_006ADE30(ItemSlot *s, MenuItem *e) {
    char name[0x40];
    char desc[0x40];
    u8 *t;
    u8 *q;
    u8 *p;
    s32 i;
    s32 j;
    s32 k;
    s32 last;

    e->index = s->index;
    e->id = s->unk6;
    e->count = s->unk24;
    e->unk6 = *(s16 *)s->unk26;
    e->unk50 = s->unk2C;
    if (e->id >= 10000) {
        e->room = 1;
    } else {
        e->room = 0;
    }
    if (e->room != 0) {
        t = func_006B9860(D_00306590.unk1A);
        if (t == NULL) {
            goto none;
        }
        k = e->id - D_00723EC4[0];
        for (i = 0, q = t + 4; i < 0x20; i++, q += 4) {
            if (q[3] == k) {
                break;
            }
        }
        if (t[3] < i) {
            goto none;
        }
        p = t + (i << 6);
        strcpy(name, (char *)p + 0x84);
        strcpy(desc, (char *)p + 0x884);
        e->msg = q;
    } else {
        t = D_0023BFC0;
        if (t == NULL) {
            goto none;
        }
        for (j = 0; j < 9; j++) {
            if (e->id < D_006FE4E0[j][0] + D_006FE4E0[j][1]) {
                break;
            }
        }
        if (j >= 9) {
            j = 8;
        }
        e->first = D_006FE4E0[j][0];
        e->entry = e->id - e->first;
        i = D_006FE508[j];
        last = D_006FE508[j + 1];
        for (q = D_0023BFC0 + 4 + i * 4; i <= last; i++, q += 4) {
            if (e->entry == q[3]) {
                break;
            }
        }
        if (last < i) {
            goto none;
        }
        strcpy(name, (char *)D_0023BFC0 + (i << 6) + 0x204);
        strcpy(desc, (char *)D_0023BFC0 + (i << 6) + 0x2204);
        e->msg = q;
    }
    func_006AB960(name, e->name);
    func_006AB960(desc, e->desc);
    return;
none:
    strcpy(e->name, D_0023B1A8[e->room]);
    e->desc[0] = 0;
    e->msg = NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006ADE30(ItemSlot *s, MenuItem *e) {
    u8 frame[0xC0];
    s32 temp_s2_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_at;
    s32 var_v0;
    u16 *temp_v0_2;
    u8 *temp_v0;
    u8 *var_s0;
    u8 temp_a0;
    u8 temp_v1;
    u8 var_a2_2;

    u8 *temp_s2;

    e->index = s->index;
    e->id = s->unk6;
    e->count = s->unk24;
    e->unk6 = FIELD(s, s16, 0x26);
    e->unk50 = (s8)s->unk2C;
    if ((s32)e->id >= 0x2710) {
        e->room = 1;
    } else {
        e->room = 0;
    }
    temp_v1 = e->room;
    if (temp_v1 != 0) {
        temp_v0 = func_006B9860(FIELD(&D_00306590, u8, 0x1A));
        if (temp_v0 == NULL) {
            strcpy(e->name, D_0023B1A8[e->room]);
            e->desc[0] = 0;
            e->msg = NULL;
            return;
        }
        var_s0 = temp_v0 + 4;
        var_a1 = 0;
loop_9:
        if (var_a1 < 0x20) {
            if ((e->id - *D_00723EC4) != FIELD(var_s0, u8, 3)) {
                var_a1 += 1;
                var_s0 += 4;
                goto loop_9;
            }
        }
        if ((s32)FIELD(temp_v0, u8, 3) < var_a1) {
            strcpy(e->name, D_0023B1A8[e->room]);
            e->desc[0] = 0;
            e->msg = NULL;
            return;
        }
        temp_s2 = temp_v0 + (var_a1 << 6);
        strcpy((char *)(frame + 0x80), (const char *)((u8 *)temp_s2 + 0x84));
        strcpy((char *)(frame + 0x40), (const char *)((u8 *)temp_s2 + 0x884));
        goto block_30;
    }
    if (D_0023BFC0 == NULL) {
        strcpy(e->name, D_0023B1A8[temp_v1 & 0xFF]);
        e->desc[0] = 0;
        e->msg = NULL;
        return;
    }
    var_a2 = 0;
loop_18:
    if (var_a2 >= 9) {
        var_v0 = var_a2 < 9;
    } else {
        temp_v0_2 = D_006FE4E0[var_a2];
        var_v0 = var_a2 < 9;
        if ((s32)e->id >= (FIELD(temp_v0_2, u16, 0) + temp_v0_2[1])) {
            var_a2 += 1;
            goto loop_18;
        }
    }
    if (var_v0 == 0) {
        var_a2 = 8;
    }
    e->first = *D_006FE4E0[var_a2];
    e->entry = (e->id - e->first) & 0xFFFF;
    var_a2_2 = D_006FE508[var_a2];
    temp_a0 = D_006FE509[var_a2];
    var_s0 = D_0023BFC0 + 4 + (var_a2_2 * 4);
loop_25:
    if ((s32)temp_a0 < (s32)var_a2_2) {
        var_at = (s32)temp_a0 < (s32)var_a2_2;
    } else {
        var_at = (s32)temp_a0 < (s32)var_a2_2;
        if (e->entry != FIELD(var_s0, u8, 3)) {
            var_a2_2 += 1;
            var_s0 += 4;
            goto loop_25;
        }
    }
    temp_s2_2 = var_a2_2 << 6;
    if (var_at != 0) {
        strcpy(e->name, D_0023B1A8[e->room]);
        e->desc[0] = 0;
        e->msg = NULL;
        return;
    }
    strcpy((char *)(frame + 0x80), (const char *)(D_0023BFC0 + temp_s2_2 + 0x204));
    strcpy((char *)(frame + 0x40), (const char *)(D_0023BFC0 + temp_s2_2 + 0x2204));
block_30:
    e->msg = var_s0;
    func_001BFFB0((char *)(frame + 0x80), e->name);
    func_001BFFB0((char *)(frame + 0x40), e->desc);
}
#endif
#endif

#ifdef NON_MATCHING
/* The rest of e from its type (0 when the slot has none). */
static void menuItemType(MenuItem *e) {
    ItemInfo *info;

    func_006ADE30(&D_003967D0[e->slot], e);
    info = func_00583E30(e->slot);
    if (info == NULL) {
        e->flags = 0;
        return;
    }
    e->iflags = info->flags;
    e->unk4F = info->unkC;
    e->unk4E = info->unk10[0];
    e->flags |= ((e->msg != NULL ? e->msg[2] : 0) & 1) << 7;
}
#endif

/* Our character's 0x20 extra slots (unkC88) on the item menu. */
void func_006AD550(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft (the original repeats the type fill inline) */
void func_006AD550(DrawObjFull *o) {
    MenuItem *e;
    s32 i;

    if (o->kind != D_0048BF7D[0]) {
        return;
    }
    e = (MenuItem *)(D_0023BFBC + 0x1D38);
    for (i = 0; i < 0x20; i++, e++) {
        e->flags = o->unkC88[i] != 0;
        if (e->flags == 0) {
            continue;
        }
        e->slot = o->unkC88[i];
        menuItemType(e);
        if (e->flags != 0 && e->slot == o->unkC7C) {
            *(s16 *)(D_0023BFBC + 0x304C + o->kind * 2) = o->unkC7C;
        }
    }
}
#endif

/* Fills the item menu m (cleared with init 1) for player: its name, its items (a downed other
   player's dropped ones, character 6's eight when not ours, else the four) and which is in
   hand (0x304C), then our extra slots. */
#ifdef NON_MATCHING   /* first draft (the original repeats the type fill inline) */
void func_006AD960(void *mp, u8 player, s32 init) {
    u8 *m = mp;
    DrawObjFull *o;
    MenuItem *e;
    s32 k;
    s32 i;
    u8 v;

    if (init == 1) {
        memset(m, 0, 0x3138);
        m[5] = player;
        player = m[5];
    }
    o = &D_00476DD0[player];
    D_0023BFBC[0x310E + player * 10] = 0;
    k = func_006AAFC0(o->unkBB4 - 1);
    if (k >= 0) {
        strcpy((char *)&D_0023BFBC[0x310E + player * 10], func_001C0180(k));
    }
    *(s16 *)(m + 0x304C + player * 2) = -1;
    e = (MenuItem *)(m + 0x20 + player * 0x720);
    if (player != D_0048BF7D[0] && (o->unkBA0 & GAME(0x4A0, 0x70))) {
        D_00720BD5[player] = 1;
        D_0023BFBC[0x3109 + player] = 8;
        for (i = 0; i < D_0023BFBC[0x3109 + player]; i++, e++) {
            v = D_0048AC10[player * 8 + i + 0x11D2];
            e->flags = v != 0;
            if (e->flags == 0) {
                memset(e, 0, sizeof(MenuItem));
                continue;
            }
            e->slot = v;
            menuItemType(e);
        }
    } else {
        D_00720BD5[player] = 0;
        if (player != D_0048BF7D[0] && o->unkB98 == 6) {
            D_0023BFBC[0x3109 + player] = 8;
        } else {
            D_0023BFBC[0x3109 + player] = 4;
        }
        for (i = 0; i < D_0023BFBC[0x3109 + player]; i++, e++) {
            v = i < 4 ? o->unkC84[i] : o->unkC88[i - 3];
            e->flags = v != 0;
            if (e->flags == 0) {
                memset(e, 0, sizeof(MenuItem));
                continue;
            }
            e->slot = v;
            menuItemType(e);
            if (e->flags != 0 && e->slot == o->unkC7C) {
                *(s16 *)(m + 0x304C + player * 2) = o->unkC7C;
            }
        }
    }
    func_006AD550(o);
}
#endif

/* Leaving a page of the menu: its cursor (unk0) cleared. */
void func_006AC370(void) {
    MapScreen *m = &D_00720BE0;

    switch (D_00720BE0.prevTab) {
    case 0:
    case 1:
    case 2:
        m->unk0[3] = 0;
        m->unk0[2] = 0;
        m->unk0[1] = 0;
        m->unk0[0] = 0;
        m->unk33B4 = 0;
        break;
    }
}

void func_001B6EC0(void);

/* Turns the menu's page as unk33C0 asks (1 on, 2 back, wrapping round three), with a sound. */
void func_006AC3C0(void) {
    MapScreen *m = &D_00720BE0;

    switch (D_00720BE0.unk33C0) {
    case 0:
        break;
    case 1:
        m->prevTab = m->tab;
        if (m->tab == 2) {
            m->tab = 0;
        } else {
            m->tab++;
        }
        func_006AC370();
        func_001B6EC0();
        break;
    case 2:
        m->prevTab = m->tab;
        if (m->tab == 0) {
            m->tab = 2;
        } else {
            m->tab--;
        }
        func_006AC370();
        func_001B6EC0();
        break;
    }
    m->unk33C0 = 0;
}

extern u8 D_00720BC9[];         /* per player: its status icon (6 down, 5, 4, else its condition) */
extern u8 D_00720BCD[];         /* its condition (func_005C6170; 4 when down) */
extern u8 D_00720BD1[];         /* func_005C6240 */
extern u8 D_0048BF7E[];
extern u32 D_0023BE14;          /* players */
s32 func_005C6170(s32 i);
s32 func_005C6240(s32 i);
s32 func_001AF3C0(s32 i);
void func_006B1D00(void);
void func_006B60E0(void);
void func_006B8670(void);
void func_006B66F0(void);

/* Player i's status on the menu. */
void func_006AD690(s32 i);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006AD690(s32 i) {
    s32 st = D_00476DD0[i].unkBA0;
    s32 k;
    u8 c;

    if (st & 0x4A0) {
        D_00720BCD[i] = 4;
        D_00720BC9[i] = 6;
    } else {
        k = 0;
        if (st & 2) {
            k = 5;
            D_00720BC9[i] = k;
        } else if (st & 1) {
            k = 4;
            D_00720BC9[i] = k;
        }
        c = func_005C6170(i);
        D_00720BCD[i] = c;
        if (k == 0) {
            D_00720BC9[i] = c;
        }
    }
    D_00720BD1[i] = func_005C6240(i);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006AD690(s32 i) {
    s32 temp_v1;
    u8 temp_v0;

    u8 var_s0;

    temp_v1 = D_00476DD0[i].unkBA0;
    if (temp_v1 & 0x70) {
        D_00720BCD[i] = 4;
        D_00720BC9[i] = 6;
    } else {
        if (temp_v1 & 2) {
            var_s0 = 5;
            goto block_6;
        }
        var_s0 = 0;
        if (temp_v1 & 1) {
            var_s0 = 4;
block_6:
            D_00720BC9[i] = var_s0;
        }
        temp_v0 = func_005C6170(i);
        D_00720BCD[i] = temp_v0;
        if (var_s0 == 0) {
            D_00720BC9[i] = temp_v0 & 0xFF;
        }
    }
    D_00720BD1[i] = func_005C6240(i);
}
#endif
#endif

/* The players the item menu shows (D_0023BFBC + 0x14, 0xFF ends): us, then those in our room
   (online: the downed ones there, and the others around). */
void func_006AD7A0(void);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
#ifndef VERSION_F2
void func_006AD7A0(void) {
    DrawObjFull *o;
    s32 n;
    u32 i;

    D_0023BFBC[0x14] = D_0048BF7D[0];
    func_006AD690(D_0048BF7D[0]);
    n = 1;
    for (i = 0; i < D_0023BE14; i++) {
        o = &D_00476DD0[i];
        if (i == D_0048BF7D[0]) {
            continue;
        }
        if (func_001AF500() == 1) {
            if (o->unkBA0 & GAME(0x4A0, 0x70)) {
                if (o->unk1E2 != D_00306590.unk1C) {
                    continue;
                }
            } else if (func_001AF3C0(i) != 1) {
                continue;
            }
        } else if (o->unk1E2 != D_00306590.unk1C) {
            continue;
        }
        D_0023BFBC[0x14 + n] = i;
        func_006AD690(i);
        n++;
    }
    for (; n < 4; n++) {
        D_0023BFBC[0x14 + n] = 0xFF;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006AD7A0(void) {
    DrawObjFull *temp_s2;
    s32 var_s0;

    u8 var_s1;

    FIELD(D_0023BFBC, u8, 0x14) = (u8)D_0048BF60.unk1D;
    func_006AD690((s32)D_0048BF60.unk1D);
    var_s0 = 1;
    var_s1 = 0;
    while (var_s1 < (u32)D_0023BE14) {
        temp_s2 = &D_00476DD0[var_s1];
        if (var_s1 != D_0048BF60.unk1D) {
            if (func_001AF500() == 1) {
                if (temp_s2->unkBA0 & 0x70) {
                    if (temp_s2->unk1E2 == D_00306590.unk1C) {
                        FIELD(&D_0023BFBC[var_s0], u8, 0x14) = var_s1;
                        func_006AD690((s32)var_s1);
                        goto block_10;
                    }
                } else if (func_001AF3C0((s32)var_s1) == 1) {
                    FIELD(&D_0023BFBC[var_s0], u8, 0x14) = var_s1;
                    func_006AD690((s32)var_s1);
                    goto block_10;
                }
            } else if (temp_s2->unk1E2 == D_00306590.unk1C) {
                FIELD(&D_0023BFBC[var_s0], u8, 0x14) = var_s1;
                func_006AD690((s32)var_s1);
block_10:
                var_s0 += 1;
            }
        }
        var_s1 += 1;
    }
    while (var_s0 < 4) {
        FIELD(&D_0023BFBC[var_s0], s8, 0x14) = 0xFF;
        var_s0 += 1;
    }
}
#endif
#endif

/* Whether the item menu must close (we're down or busy, ...); closes it. */
s32 func_006AEF40(void);
#ifdef NON_MATCHING   /* first draft (follows the asm) */
s32 func_006AEF40(void) {
    u8 me = D_0048BF7D[0];
    DrawObjFull *o;

    if (D_0023BFBC[5] != me) {
        return 0;
    }
    o = &D_00476DD0[D_0023BFBC[5]];
    if (o->unkBA0 & GAME(0x120, 0x140)) {
        func_006AE930();
        return 1;
    }
    if (o->unk54F != 9 && D_0048BF7E[0] == 0) {
        func_006AE930();
        return 1;
    }
    if ((D_0048BF60.unkB6 & (1 << me)) == 1) {
        func_006AE930();
        return 1;
    }
    return 0;
}
#endif

/* The item menu's page each frame: the shown players' lists refreshed, the input (cursor 0). */
void func_006AF010(void) {
    MapScreen *m = &D_00720BE0;
    s32 i;

    if (func_006AEF40() == 1) {
        return;
    }
    func_006AD7A0();
    for (i = 0; i < 4; i++) {
        if (D_0023BFBC[0x14 + i] != 0xFF) {
            func_006AD960(D_0023BFBC, D_0023BFBC[0x14 + i], 0);
        }
    }
    switch (m->unk0[0]) {
    case 0:
        func_006B1D00();
    case 1:
        break;
    }
    *(u16 *)(D_0023BFBC + 6) += 0x100;
}

/* Draws the menu's page. */
void func_006B9300(void) {
    switch (D_00720BE0.tab) {
    case 0:
        func_006B60E0();
        break;
    case 1:
        func_006B8670();
        break;
    case 2:
        func_006B66F0();
        break;
    }
    func_006B5A20();
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}

extern char D_00720770[];       /* a special item's name, its text */
extern char D_00720680[];

/* Special item id's name (its block of 0x108 bytes at D_0023BFD0), and its text; NULL when they
   aren't loaded. */
char *func_006AB9D0(s32 id) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((char *)D_0023BFD0 + id * 0x108 + 4, D_00720770);
    return D_00720770;
}

char *func_006ABA20(s32 id) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    func_006AB960((char *)D_0023BFD0 + id * 0x108 + 0x18, D_00720680);
    return D_00720680;
}

/* Picture n of the image; of the second one (a file's). */
u8 *func_006A71B0(MapState *st, s32 n) {
    return st->unk18 + st->unk10 * n;
}

u8 *func_006A72D0(MapState *st, s32 n) {
    return st->pic2.unk18 + st->pic2.unk10 * n;
}

/* A small picture (src, square, 8 bit; its palette unk64) into p: uploads it, then the sprite at
   unk58, unk5C, unk50 square. shr: its width halved. */
u8 *func_006A8FA0(MapState *st, u8 *p, u8 *src, s32 shr);
#ifdef NON_MATCHING   /* first draft */
u8 *func_006A8FA0(MapState *st, u8 *p, u8 *src, s32 shr) {
    f32 sx = D_00281DB0.width / 640.0f;
    s32 dy = st->unk5C << 4;
    u32 h = (u32)st->unk50 << 4;
    u32 w = (u32)(((u32)(st->unk50 << 4) >> shr) * sx);
    s32 x0 = ((0x1000 - D_00281DB0.width) / 2 << 4) + (s32)((st->unk58 << 4) * sx);
    s32 y0 = (0x1000 - D_00281DB0.dispHeight) / 2 << 4;
    s32 x1 = x0 + w;
    s32 y1;
    u32 tw = st->width << 4;
    u64 *q;

    q = (u64 *)func_001B56E0((u32 *)p, (u32)src, st->tbp, 1, 0x13, 0, 0, st->width, st->width);
    if (D_00281DB0.field == 0) {
        dy >>= 1;
        h >>= 1;
    }
    y0 += dy;
    y1 = y0 + h;
    ((u32 *)q)[0] = 0x10000008;
    ((u32 *)q)[1] = 0;
    ((u32 *)q)[2] = 0;
    ((u32 *)q)[3] = 0x51000008;
    q[2] = 0x1000000000000003;
    q[3] = 0xE;
    q[4] = 0;
    q[5] = 0x3F;
    q[6] = (u64)(u32)st->tbp | 0x599304000 | ((u64)(u32)(st->tbp2 + st->unk64 * 4) << 37) |
           ((u64)0x20000000 << 32);
    q[7] = 6;
    q[8] = 0x60;
    q[9] = 0x14;
    q[10] = 0x6400000000008001;
    q[11] = 0x535310;
    q[12] = 0x156;
    q[13] = st->rgba;
    q[14] = 0;
    q[15] = ((u64)(u32)st->unk60 << 32) | (u32)(x0 | (y0 << 16));
    q[16] = (u64)((tw >> shr) - 8) | ((u64)(tw - 8) << 16);
    q[17] = ((u64)(u32)st->unk60 << 32) | (u32)(x1 | (y1 << 16));
    return (u8 *)(q + 18);
}
#endif

/* A file's picture (src, 128 square, 8 bit; palette clut) into p, at its place on the screen. */
u8 *func_006A92A0(MapState *st, u8 *p, u8 *src, s32 clut);
#ifdef NON_MATCHING   /* first draft */
u8 *func_006A92A0(MapState *st, u8 *p, u8 *src, s32 clut) {
    f32 sx = D_00281DB0.width / 640.0f;
    s32 x0 = ((0x1000 - D_00281DB0.width) / 2 << 4) + (s32)(16.0f * (256.0f * sx));
    s32 x1 = x0 + (u32)(16.0f * (128.0f * sx));
    s32 dy = GAME(0xB80, 0x980);
    u32 h = 0x800;
    s32 y0;
    s32 y1;
    u64 *q;

    q = (u64 *)func_001B56E0((u32 *)p, (u32)src, st->pic2.tbp, 2, 0x13, 0, 0, 0x80, 0x80);
    if (D_00281DB0.field == 0) {
        dy >>= 1;
        h >>= 1;
    }
    y0 = ((0x1000 - D_00281DB0.dispHeight) / 2 << 4) + dy;
    y1 = y0 + h;
    ((u32 *)q)[0] = 0x10000008;
    ((u32 *)q)[1] = 0;
    ((u32 *)q)[2] = 0;
    ((u32 *)q)[3] = 0x51000008;
    q[2] = 0x1000000000000003;
    q[3] = 0xE;
    q[4] = 0;
    q[5] = 0x3F;
    q[6] = (u64)(u32)st->pic2.tbp | 0x5DD308000 | ((u64)(u32)(st->pic2.tbp2 + clut * 4) << 37) |
           ((u64)0x20000000 << 32);
    q[7] = 6;
    q[8] = 0x60;
    q[9] = 0x14;
    q[10] = 0x6400000000008001;
    q[11] = 0x535310;
    q[12] = 0x156;
    q[13] = 0x80404040;
    q[14] = 0;
    q[15] = 0xFFFFFFF000000000 | (u32)(x0 | (y0 << 16));
    q[16] = 0x07F807F8;
    q[17] = 0xFFFFFFF000000000 | (u32)(x1 | (y1 << 16));
    return (u8 *)(q + 18);
}
#endif

/* An item's icon (n pictures from i, side by side; palette clut) at (x, y), dim unless bright. */
void func_006A71D0(s32 i, s32 clut, s32 n, s32 x, s32 y, s32 bright);
#ifdef NON_MATCHING   /* the original keeps its arguments in a/t registers across the leaf calls */
void func_006A71D0(s32 i, s32 clut, s32 n, s32 x, s32 y, s32 bright) {
    MapState *st = &D_00720AA0;
    s32 k;

    if (D_00720AA0.unk18 != NULL && D_00306590.unk45 == 1) {
        func_006A7190(clut);
        func_006A7170(x, y);
        if (bright == 1) {
            func_006A71A0(0x80808080);
        } else {
            func_006A71A0(0x40808080);
        }
        for (k = 0; k < n; k++) {
            u8 *p = st->unk34;

            st->unk34 = func_006A8FA0(st, p, func_006A71B0(st, i), 0);
            st->unk48++;
            i++;
            st->unk58 += st->unk50;
        }
    }
}
#endif

/* Queues file picture n. */
void func_006A72F0(s32 n);
#ifdef NON_MATCHING   /* the original keeps its arguments in a/t registers across the leaf calls */
void func_006A72F0(s32 n) {
    MapState *st = &D_00720AA0;

    if (D_00720AA0.pic2.unk18 != NULL && D_00306590.unk45 == 1) {
        u8 *p = st->pic2.unk34;

        st->pic2.unk34 = func_006A92A0(st, p, func_006A72D0(st, n), n);
        st->pic2.unk44 = 1;
    }
}
#endif

/* Sends the second picture's packet (func_006A8C90's for the first). */
void func_006A8D90(void) {
    MapState *st = &D_00720AA0;
    u32 *p;

    if (D_00306590.unk45 != 1) {
        D_00720AA0.unk0 = 0;
    } else if (st->pic2.unk44 != 0) {
        func_001AE9C0(0x63, 0x10000);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x6C, 0);
        p = (u32 *)st->pic2.unk34;
        p[0] = 0xF0000000;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        func_0018C9A0((u32)st->pic2.pkt[st->pic2.unk30] & 0x0FFFFFFF, &D_00281AF0);
        func_001AE9C0(0x6C, 1);
    }
    st->pic2.unk44 = 0;
    st->pic2.unk30 ^= 1;
    st->pic2.unk34 = st->pic2.pktEnd[st->pic2.unk30];
}

void func_006B9420(void) {
    func_006B9390();
    func_006B5A20();
}

/* The map's part of a mid-scenario save (submain/midsave.c): the marks list, what is known of each
   floor and 0x200 bytes more, after a head of where they are. */
typedef struct {
    u32 size;               /* 0x00: of the first part, up to 0x5C0 */
    u8 *part[3];            /* 0x04 */
    u8 unk10[0x30];
    u8 data[0x5C0];         /* 0x40 */
    u8 floors[0x80];        /* 0x600 */
    u8 last[0x200];         /* 0x680 */
} MapSave;
typedef struct {
    u8 *data;               /* 0x00 */
    u8 unk4[0x10];
    u32 size;               /* 0x14 */
    u8 *floors;             /* 0x18 */
} MapWork;
void *memcpy(void *d, const void *s, u32 n);
extern u8 D_00724030[];

void func_006AB010(MapSave *s);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_006AB010(MapSave *s) {
    MapWork *w;

    memset(s, 0, 0x800);
    s->size = ((MapWork *)&D_00720990)->size + 0x80;
    w = (MapWork *)&D_00720990;
    if (s->size >= 0x5C0) {
        s->size = 0x5C0;
    }
    s->part[0] = s->data;
    s->part[1] = s->floors;
    s->part[2] = s->last;
    memcpy(s->part[0], w->data, s->size);
    memcpy(s->part[1], w->floors, 0x80);
    memcpy(s->part[2], D_00724030, 0x200);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_007209A4;

void func_006AB010(MapSave *s) {
    memset(s, 0, 0x800);
    FIELD(s, u32, 0) = (u32)(D_007209A4 + 0x80);
    if ((u32)FIELD(s, u32, 0) >= 0x5C0) {
        FIELD(s, u32, 0) = 0x5C0;
    }
    memcpy((u8 *)(u8 *)s + 0x40, FIELD((u8 *)&D_00720990, u8 *, 0), FIELD(s, u32, 0));
    FIELD(s, s32, 4) = 0x40;
    memcpy((u8 *)(u8 *)s + 0x600, FIELD((u8 *)&D_00720990, u8 *, 0x18), 0x80);
    FIELD(s, s32, 8) = 0x600;
    memcpy((u8 *)(u8 *)s + 0x680, D_00724030, 0x200);
    FIELD(s, s32, 0xC) = 0x680;
}
#endif
#endif

/* (The original reads the parts through the head's addresses. In a save of ours those come from
   another run of the program, where the block may have been somewhere else.) */
void func_006AB0C0(MapSave *s);
#ifdef NON_MATCHING   /* on purpose: see above */
void func_006AB0C0(MapSave *s) {
    memcpy(((MapWork *)&D_00720990)->data, s->data, s->size);
    memcpy(((MapWork *)&D_00720990)->floors, s->floors, 0x80);
    memcpy(D_00724030, s->last, 0x200);
}
#endif

s32 func_001AF540(DrawObjFull *o);
void func_001AF2C0(s32 player);
void func_001AF240(s32 player);
void func_005811E0(u8 player);
void func_0067ECE0(u8 slot);
s32 func_0067DA50(s8 *item, f32 *p);
void func_0067D0C0(u8 item F2_ARG(s32 who));
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_00635920(DrawObjFull *o);
void func_0064CF50(DrawObjFull *o, u8 kind);
extern u32 D_006E6C70[];

/* The player gives up (the options' last line): what it holds is dropped, and it is infected
   through; in our room it dies as it lies or, if it's still up, falls (4 / 8). */
#ifdef NON_MATCHING   /* first draft */
void func_00637ED0(DrawObjFull *o) {
    s8 item;
    s32 lying;
    u8 a;

    if (func_001AF540(o) == 0) {
        func_001AF2C0(o->kind);
        func_005811E0(o->kind);
        if (FIELD(o, u8, 0x54F) == 8 && FIELD(o, u8, 0xCB0) != 0) {
            u8 *held = (u8 *)&D_00476DD0[D_0048BF60.unk1D] + 0xCB0;

            if (FIELD(o, u8, 0xCB0) == held[0]) {
                held[0] = 0;
            }
            func_0067ECE0(FIELD(o, u8, 0xCB0));
            FIELD(o, u8, 0xCB0) = 0;
            o->unkBA0 &= ~GAME(0x4000000, 0x20000000);
        }
        if (o->unkBA0 & GAME(0x4000, 0x1000000)) {
            o->unkBA0 &= ~GAME(0x4000, 0x1000000);
            FIELD(o, u8, 0xCB0) = 0;
            if (o->unk1E2 == D_00306590.unk1C && func_0067DA50(&item, o->unk38) != 0) {
                func_0067D0C0(item F2_ARG(FIELD(o, u8, 3)));
            }
        }
    }
    if (o->unkBA0 & GAME(4, 0x200)) {
        return;
    }
    o->unkBA0 &= ~GAME(0x18, 0x8);
    func_0062EBF0(o, 5);
    o->unkBA0 &= ~GAME(0x80, 0x20);
    o->unkBA0 |= GAME(0x40000020, 0x10040);
    o->unkBA0 |= GAME(4, 0x200);
    o->unkBAC = D_006E6C70[o->unkB98];
    if (func_001AF540(o) == 0) {
        func_005C5A90(o, 1);
    }
    a = o->act[0];
    if (o->unk1E2 == D_00306590.unk1C) {
        lying = (o->unkBA4 & 0x100) != 0;
    } else if (a == 4) {
        goto told;
    } else {
        lying = a == 1 && (o->act[1] <= 0xB || o->act[1] == 0x15);
    }
    if (!lying) {
        o->unkBA0 |= GAME(0x1000, 0x400000);
    }
    func_005C5A90(o, 0);
    FIELD(o, u8, 0x54F) = 0xA0;
    o->act[0] = 4;
    o->act[1] = lying ? 0 : 8;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    if (!lying) {
        o->unkBA0 |= GAME(0x1000, 0x400000);
    }
told:
    if (func_001AF540(o) == 1) {
        func_001AF240(o->kind);
        func_0064CF50(o, 1);
        func_0064CF50(o, 7);
    }
}
#endif

#include "common.h"
#include "options.h"
#include "sce.h"
#include "ps2mem.h"
#include "libgraph.h"
#include "libdma.h"
#include "cri.h"
#include "game.h"

/* SUBMAIN.BIN: the game's movie player on CRI Sofdec. Movies come from the AFS archives; each
   decoded frame (RGBA, 16x16 macroblocks one after another) is uploaded to GS memory and drawn
   as a sprite. */

/* The player */
typedef struct {
    MwPly *ply;             /* 0x00 */
    MwsfdCrePrm cprm;       /* 0x04 */
    MwsfdFrmObj frm;        /* 0x34: the last frame shown */
    u8 stat;                /* 0x80 */
    u8 unk81[0xB];
    s16 width;              /* 0x8C */
    s16 height;             /* 0x8E */
    u8 unk90;
    s8 unk91;               /* 0x91 */
    u8 unk92;               /* 0x92 */
    u8 unk93;
    u16 unk94;              /* 0x94 */
    u16 errFrames;          /* 0x96: frames in state 1 */
} Movie;

/* Its memory: Sofdec's work area, then the GS packets */
typedef struct {
    u32 work;               /* 0x00: Sofdec's work area (64-byte aligned) */
    u32 workSize;           /* 0x04 */
    s16 width;              /* 0x08 */
    s16 height;             /* 0x0A */
    u32 *upload;            /* 0x0C: upload packet (and the end of the work area) */
    u128 *sprite[2];        /* 0x10: two sprite packets, used in turn */
    u32 vram;               /* 0x18: GS block address of the picture */
    s32 which;              /* 0x1C */
    u32 *blocks;            /* 0x20: the upload packet's per-macroblock part */
    s32 packetSize;         /* 0x24 */
} MovieMem;

extern Movie D_003209B0;
extern Movie *D_0023BC70;
extern s32 D_0023BC74;
extern s32 D_0023BD18;      /* picture width */
extern s32 D_0023BD1C;      /* picture height */
extern s32 D_0023BD20;      /* frame number (for the debug display) */
extern u32 D_0023BD24;      /* the frame being shown */
extern MovieMem *D_0023BD28;
extern s32 D_0023A148;
extern s8 D_0035D350[];
extern u8 D_0048BF88[];
extern u8 D_0048BF9B[];
extern s8 D_0048BF9C[];
extern struct { u8 used, id; } D_0035C810[0x14];

/* Options */
extern u8 D_003065A5[];     /* run func_00349EC0 every frame */
extern u8 D_003065CC[];     /* movie kind: 0 none, 1/2 full screen, 3 small */
extern u8 D_003065CD[];     /* English titles */
extern u8 D_003065CF[];     /* the movie is preparing */
extern u8 D_003065D5[];     /* GS memory for movies: 0 none, 1 small, 2 a movie's */
extern u16 D_003065E6[];    /* its GS address */
extern s32 D_003065E8[];    /* its size */
extern u32 D_003065DC[];
extern u32 D_0030662C[];

/* SysWork */
extern s32 D_00281DBC[];    /* width */
extern s32 D_00281DC0[];    /* display height */
extern void *D_0028217C[];  /* the GIF DMA channel */

s32 func_001AA5C0(const char *name);
s32 func_001B6980(s32 slot);
void func_001B9140(s32 a);
u32 func_0019BF60(u32 size);
void func_0019C020(u32 addr);
s32 func_001937B0(u32 *pkt);
s32 func_0018D0E0(void);
void func_001B2600(s32 a, s32 line, s32 color, const char *s);

void func_003479A0(void);
void func_003478F0(void);
void func_00348DB0(s32 w, s32 h);
void func_00348E60(void);
u32 *func_00348EC0(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h);
void func_00349070(u32 *p, u32 src, s32 w, s32 h);
u32 *func_003490F0(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h);
void func_003493B0(void);
void func_00349530(u32 frame, s32 w, s32 h, s32 justDraw);
void func_00349680(u32 frame, s32 w, s32 h);
void func_00349700(u32 frame, s32 w, s32 h);
void func_00349780(s16 w, s16 h);
void func_003498B0(s16 w, s16 h);
void func_00349DE0(void);
void func_00349E20(void);

#ifdef NON_MATCHING   /* first draft */
void func_003479A0(void) {
    s8 i;

    for (i = 0; i < 0x14; i++) {
        D_0035C810[i].used = 0;
        D_0035C810[i].id = i;
    }
}
#endif

/* GS memory for a full-width 448-line picture. */
#ifndef VERSION_F2
void func_003478F0(void) {
    if (D_003065D5[0] == 0) {
        D_003065E8[0] = D_00281DBC[0] * 0x380;
        D_003065E6[0] = func_0019BF60(D_003065E8[0]);
        D_003065D5[0] = 1;
        func_003479A0();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024B004;

void func_003478F0(void) {
    u32 temp_v0;

    if (D_00306590.unk45 != 0) {
        F2_D_0024B004 = 0;
        func_003479A0();
        return;
    }
    FIELD(&D_00306590, u32, 0x68) = (u32)(*D_00281DBC * 0x380);
    temp_v0 = func_0019BF60(FIELD(&D_00306590, u32, 0x68));
    F2_D_0024B004 = 0;
    D_00306590.mapTbp = (u16)temp_v0;
    D_00306590.unk45 = 1;
    func_003479A0();
}
#endif

s32 func_0019E4B0(void);

/* Drops the textures cached in GS memory. */
void func_00348DA0(void) {
    func_0019E4B0();
}

/* GS memory for a w x h movie. */
#ifndef VERSION_F2
void func_00348DB0(s32 w, s32 h) {
    if (func_001B6980(0xE) == 0) {
        func_001B9140(3);
        if (D_003065D5[0] != 0) {
            func_0019C020(D_003065E6[0]);
            D_003065D5[0] = 0;
            D_003065E6[0] = 0;
            D_003065E8[0] = 0;
        }
        D_003065E8[0] = w * h * 4;
        D_003065E6[0] = func_0019BF60(D_003065E8[0]);
        D_003065D5[0] = 2;
        D_0023BD18 = w;
        D_0023BD1C = h;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00348DB0(s32 w, s32 h) {
    s32 var_v1;

    u32 temp_v0;

    if (func_001B6980(0xE) == 0) {
        func_001B9140(3);
        var_v1 = h;
        if (D_00306590.unk45 != 0) {
            func_0019C020((u32)D_00306590.mapTbp);
            D_00306590.unk45 = 0;
            D_00306590.mapTbp = 0;
            FIELD(&D_00306590, u32, 0x68) = 0;
            var_v1 = h;
        }
        if ((h % 32) != 0) {
            var_v1 = (((h < 0) ? (s32)(h + 0x1F) >> 5 : h >> 5) + 1) << 5;
        }
        FIELD(&D_00306590, u32, 0x68) = (u32)(w * var_v1 * 4);
        temp_v0 = func_0019BF60(FIELD(&D_00306590, u32, 0x68));
        D_00306590.unk45 = 2;
        D_0023BD18 = w;
        D_0023BD1C = h;
        D_00306590.mapTbp = (u16)temp_v0;
    }
}
#endif

#ifndef VERSION_F2
void func_00348E60(void) {
    if (D_003065D5[0] != 0) {
        func_0019C020(D_003065E6[0]);
        D_003065D5[0] = 0;
        D_003065E6[0] = 0;
        D_003065E8[0] = 0;
        if (D_00306590.unk0 != 0) {
            func_003478F0();
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00348E60(void) {
    if (D_00306590.unk45 != 0) {
        func_0018D0E0();
        func_001B9140(3);
        func_0019C020((u32)D_00306590.mapTbp);
        D_00306590.unk45 = 0;
        D_00306590.mapTbp = 0;
        FIELD(&D_00306590, s32, 0x68) = 0;
        if (D_00306590.unk0 != 0) {
            func_003478F0();
        }
    }
}
#endif

/* The upload packet: a w x h picture of psm to dbp, as 16x16 IMAGE transfers of 0x40
   quadwords each, column by column (their source addresses are filled in per frame). */
#ifdef NON_MATCHING   /* first draft */
u32 *func_00348EC0(u32 *p, u32 src, s32 dbp, s32 psm, s32 w, s32 h) {
    s32 bw, bh;
    s32 x, y;

    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    ((u64 *)p)[2] = 0x8003 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((u64)psm << 56) | ((u64)dbp << 32) | ((u64)(D_0023BD18 / 64) << 48);
    ((u64 *)p)[7] = 0x50;
    ((u64 *)p)[8] = 0x10 | ((u64)0x10 << 32);
    ((u64 *)p)[9] = 0x52;
    p += 20;
    D_0023BD28->blocks = p;
    bh = h / 16;
    bw = w / 16;
    for (x = 0; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[0] = 0x10000004;
            p[1] = 0;
            p[2] = 0;
            p[3] = 0;
            ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
            ((u64 *)p)[3] = 0xE;
            ((u64 *)p)[4] = ((u64)(x * 16) << 32) | ((u64)(y * 16) << 48);
            ((u64 *)p)[5] = 0x51;
            ((u64 *)p)[6] = 0;
            ((u64 *)p)[7] = 0x53;
            ((u64 *)p)[8] = 0x8040 | ((u64)0x08000000 << 32);
            ((u64 *)p)[9] = 0;
            p[20] = 0x30000040;
            p[21] = src;
            p[22] = 0;
            p[23] = 0x51000040;
            p += 24;
        }
    }
    p[0] = 0x70000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}
#endif

#ifdef NON_MATCHING   /* first draft */
/* Points the upload packet's macroblock transfers at a frame. */
void func_00349070(u32 *p, u32 src, s32 w, s32 h) {
    s32 bh = h / 16;
    s32 bw = w / 16;
    s32 y, x;

    /* macroblocks column by column */
    for (x = 0; x < bw; x++) {
        for (y = 0; y < bh; y++) {
            p[21] = src;
            p += 24;
            src += 0x400;
        }
        if (D_0023BD1C == 0x1E0) {
            src += 0x800;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
/* The sprite packet: the picture at (x, y), w x h on screen. */
u32 *func_003490F0(u32 *p, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 tw, th;
    s32 v, r = 0;
    s32 ox;

    for (tw = 0, v = D_0023BD18; v >= 2; tw++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        tw++;
    }
    v = D_0023BD1C;
    th = 0;
    if (v > 0x100 && v < 0x200) {
        v = 0x200;
    }
    for (; v >= 2; th++) {
        r = v % 2;
        v /= 2;
    }
    if (r != 0) {
        th++;
    }
    p[0] = 0xF000000A;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x5100000A;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;           /* ALPHA_1 */
    ((u64 *)p)[6] = 5;
    ((u64 *)p)[7] = 8;              /* TEST_1 */
    ((u64 *)p)[8] = 0;
    ((u64 *)p)[9] = 0x3F;           /* TEXFLUSH */
    ((u64 *)p)[10] = ((u64)th << 30) | ((u64)tw << 26) | (D_0023BD28->vram | ((u64)(D_0023BD18 / 64) << 14)) |
                     ((u64)8 << 32);
    ((u64 *)p)[11] = 6;             /* TEX0_1 */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x14;          /* TEX1_1 */
    ((u64 *)p)[14] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[15] = 0x535310;
    ox = (0x1000 - D_00281DBC[0]) / 2 * 16;
    ((u64 *)p)[16] = 0x116;
    ((u64 *)p)[17] = (0x80808080) | ((u64)0x3F800000 << 32);
    ((u64 *)p)[18] = 0;
    ((u64 *)p)[19] = ((u64)z << 32) | (s64)(ox + x * 16) | ((s64)(y * 16 + 0x7200) << 16);
    ((u64 *)p)[20] = (D_0023BD18 * 16) | ((s64)((D_003065CC[0] == 3 ? D_0023BD1C : h) * 16) << 16);
    ((u64 *)p)[21] = ((u64)z << 32) | (s64)(ox + (x + w) * 16) | ((s64)((y + h) * 16 + 0x7200) << 16);
    return p + 44;
}
#endif

/* (Re)builds the packets for the current picture size. */
void func_003493B0(void) {
    u8 zero[0x400];
    s32 h;

    D_0023BD28->vram = D_003065E6[0];
    memset(zero, 0, sizeof(zero));
    D_0023BD28->sprite[0] = (u128 *)((u32)D_0023BD28->upload + D_0023BD28->packetSize);
    D_0023BD28->sprite[1] = (u128 *)((u32)D_0023BD28->upload + D_0023BD28->packetSize + 0xC0);
    h = D_0023BD1C;
    if (h > 0x1C0) {
        h = 0x1C0;
    }
    func_00348EC0(D_0023BD28->upload, (u32)zero, D_0023BD28->vram, 0, D_0023BD18, h);
    if (D_003065CC[0] == 3) {
        func_003490F0((u32 *)D_0023BD28->sprite[0], 0, 0, 1, D_0023BD18 * 2, D_0023BD1C * 2);
        func_003490F0((u32 *)D_0023BD28->sprite[1], 0, 0, 1, D_0023BD18 * 2, D_0023BD1C * 2);
        return;
    }
    func_003490F0((u32 *)D_0023BD28->sprite[0], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
    func_003490F0((u32 *)D_0023BD28->sprite[1], 0, (D_00281DC0[0] - h) / 2, 1, D_00281DBC[0], h);
}

#ifdef NON_MATCHING   /* first draft */
/* Uploads frame (unless it's 0, or justDraw) and draws the picture. */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_00349530(u32 frame, s32 w, s32 h, s32 justDraw) {
    if (D_003065D5[0] == 2) {
        if (D_0023BD28->vram != D_003065E6[0]) {
            func_003493B0();
        }
        if (justDraw != 1) {
            if (frame != 0) {
                if (D_0023BD1C == 0x1E0) {
                    frame += 0x400;
                }
                D_0023BD24 = frame;
                func_00349070(D_0023BD28->blocks, frame, w, h);
                FlushCache(0);
                func_0018D0E0();
                sceDmaSend((sceDmaChan *)D_0028217C[0], D_0023BD28->upload);
                sceGsSyncPath(0, 0);
            }
            if (D_0023BD24 != 0) {
                func_001937B0((u32 *)(D_0023BD28->which != 0 ? D_0023BD28->sprite[0] : D_0023BD28->sprite[1]));
                D_0023BD28->which ^= 1;
            }
        }
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00349530(u32 frame, s32 w, s32 h, s32 justDraw) {
    u32 *var_s0;
    u32 var_s3;

    u8 temp_a1;

    var_s3 = frame;
    if (D_00306590.unk45 == 2) {
        if (FIELD(D_0023BD28, s32, 0x18) != D_00306590.mapTbp) {
            func_003493B0();
        }
        if (justDraw != 1) {
            if (var_s3 != 0) {
                if (D_0023BD1C == 0x1E0) {
                    var_s3 += 0x400;
                }
                D_0023BD24 = var_s3;
                func_00349070(FIELD(D_0023BD28, u32 *, 0x20), var_s3, w, h);
                temp_a1 = FIELD(*D_0028217C, u8, 0);
                FIELD(*D_0028217C, u8, 0) = (u8)((temp_a1 & ~0x40) | ((0 & 1) << 6));
                FlushCache(0);
                func_0018D0E0();
                sceDmaSend(*D_0028217C, (void *)FIELD(D_0023BD28, s32, 0xC));
                sceGsSyncPath(0, 0);
            }
            if (D_0023BD24 != 0) {
                if (FIELD(D_0023BD28, s32, 0x1C) != 0) {
                    var_s0 = FIELD(D_0023BD28, u32 *, 0x10);
                } else {
                    var_s0 = FIELD(D_0023BD28, u32 *, 0x14);
                }
                func_0018D0E0();
                func_001937B0(var_s0);
                FIELD(D_0023BD28, s32, 0x1C) = (s32)(FIELD(D_0023BD28, s32, 0x1C) ^ 1);
            }
        }
    }
}
#endif
#endif

void func_00349680(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != D_0023BD1C) {
            D_0023BD18 = w;
            D_0023BD1C = h;
            func_003493B0();
        }
        func_00349530(frame, w, h, 0);
    }
}

void func_00349700(u32 frame, s32 w, s32 h) {
    if (D_003065D5[0] == 2) {
        if (w != D_0023BD18 || h != D_0023BD1C) {
            D_0023BD18 = w;
            D_0023BD1C = h;
            func_003493B0();
        }
        func_00349530(frame, w, h, 1);
    }
}

#ifdef NON_MATCHING   /* first draft */
/* The player's memory for movie kind D_003065CC. */
void func_00349780(s16 w, s16 h) {
    u32 size;
    s32 packets;

    switch (D_003065CC[0]) {
    case 0:
        size = 0x2C0000;
        packets = 0x10000;
        D_0023BD28 = (MovieMem *)D_003065DC[0];
        break;
    case 3:
        size = 0x1C0000;
        packets = 0x10000;
        D_0023BD28 = (MovieMem *)(D_003065DC[0] + 0x100000);
        break;
    case 1:
    case 2:
        size = 0x4E4000;
        packets = 0x16000;
        D_0023BD28 = (MovieMem *)D_0030662C[0];
        break;
    }
    memset(D_0023BD28, 0, size);
    D_0023BD28->work = ((u32)D_0023BD28 + 0x6B) & ~0x3F;
    D_0023BD28->packetSize = packets;
    D_0023BD28->workSize = size - ((packets + 0x1EB) & ~0x3F);
    D_0023BD28->upload = (u32 *)(D_0023BD28->work + D_0023BD28->workSize);
    D_0023BD28->width = w;
    D_0023BD28->height = h;
}
#endif

#ifdef NON_MATCHING   /* first draft */
/* Creates the player for movies up to w x h. */
void func_003498B0(s16 w, s16 h) {
    MwsfdCrePrm *c;

    D_0023BD20 = 0;
    if (D_003065CC[0] == 0 && D_00306590.unk0 != 0 && D_0048BF88[0] != 0 && D_0048BF9B[0] == 0) {
        return;
    }
    func_00349780(w, h);
    D_0023BC70 = &D_003209B0;
    D_0023BC70->width = w;
    D_0023BC70->height = h;
    c = &D_0023BC70->cprm;
    memset(c, 0, sizeof(MwsfdCrePrm));
    c->unk20 = 0x11;
    D_0023BC70->cprm.ftype = 3;
    if (D_003065CC[0] != 3 && D_003065CC[0] != 0) {
        if (D_00306590.unk0 == 0) {
            c->nfrmPool = 2;
            c->maxBps = 4800000;
        } else if (D_003065CC[0] == 2) {
            c->nfrmPool = 2;
            c->maxBps = 4000000;
        } else {
            c->nfrmPool = 2;
            c->maxBps = 3000000;
        }
    } else {
        c->maxBps = 1500000;
        c->nfrmPool = 1;
    }
    c->maxWidth = (u16)D_0023BD28->width;
    c->maxHeight = (u16)D_0023BD28->height;
    c->unk14 = 2;
    c->workSize = mwPlyCalcWorkCprmSfd(c);
    if (c->workSize >= D_0023BD28->workSize) {
        D_0023BD28 = NULL;
        return;
    }
    D_0023BC74 = D_0023BD28->work;
    c->work = D_0023BC74;
    func_00348DB0((u16)D_0023BD28->width, (u16)D_0023BD28->height);
    if (D_003065D5[0] != 2) {
        D_0023BD28 = NULL;
        return;
    }
    D_0048BF9C[0] = 0;
    D_0023BD24 = 0;
    D_003065A5[0] = 1;
    D_0023BD28->vram = 0;
    func_00349700(0, (u16)D_0023BD28->width, (u16)D_0023BD28->height);
    D_0023BC70->ply = mwPlyCreateSofdec(c);
    if (D_0023BC70->ply == NULL) {
        D_0023BD28 = NULL;
        D_003065A5[0] = 0;
        return;
    }
    D_0023BC70->unk91 = 0;
    D_0023BC70->errFrames = 0;
    D_0035D350[0] = 0;
}
#endif

extern char D_0035BA70[];
extern char D_0035BA80[];           /* (English titles) */

/* An event's movie (the scenario's movie archive, file named by the two strings). */
void func_00349D00(GAME_T(void, s32 other)) {
    s32 fid;

    if (func_001B6980(0xE) != 0) {
        return;
    }
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        func_003498B0(0x200, GAME(0x170, 0x140));
        if (D_0023BC70->ply == NULL) {
            return;
        }
    }
    if (GAME(D_003065CD[0], other) == 0) {
        fid = func_001AA5C0(D_0035BA70);
    } else {
        fid = func_001AA5C0(D_0035BA80);
    }
    if (fid == -1) {
        func_00349E20();
        return;
    }
    mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
}

void func_001AE8E0(s32 a);
char *strcpy(char *dst, const char *src);
s32 sprintf(char *s, const char *fmt, ...);
extern char D_0035BA50[];   /* "PS2continue.sfd" */
extern char D_0035BA60[];   /* "%02d_%d_%d" */

s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);

/* The message movies by room: names (each byte inverted) and their AFS file ids. */
typedef struct {
    char *name;
    u8 fid;
} MsgMovie;

typedef struct {
    s32 room;           /* -1 ends the table */
    MsgMovie *movies;   /* ends with a NULL name */
} RoomMsgMovies;

extern RoomMsgMovies D_00358B60[];

/* The AFS file id of this room's message movie name (-1: none; room 6: 0). */
#ifndef VERSION_F2
s32 func_003418C0(const char *name) {
    char buf[0x100];
    RoomMsgMovies *r;
    MsgMovie *m;
    s32 len;
    s32 i;
    char *d;
    char *s;

    if (D_00306590.unk1A == 6) {
        return 0;
    }
    m = NULL;
    for (r = D_00358B60; r->room >= 0; r++) {
        if (r->room == D_00306590.unk1A) {
            m = r->movies;
            break;
        }
    }
    if (m == NULL) {
        return -1;
    }
    for (; (s = m->name) != NULL; m++) {
        len = strlen(s);
        d = buf;
        for (i = 0; i < len; i++) {
            if (*s == 0) {
                break;
            }
            *d++ = *s++ ^ 0xFF;
        }
        *d = 0;
        if (strcmp(buf, name) == 0) {
            return m->fid;
        }
    }
    return -1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00359CD0[];

s32 func_003418C0(const char *name) {
    u8 frame[0x130];
    s32 temp_v0;
    s8 *temp_a1;
    u8 *var_a0;

    u8 *var_s0;

    var_a0 = F2_D_00359CD0;
    var_s0 = NULL;
loop_4:
    temp_v0 = FIELD(var_a0, s32, 0);
    if (temp_v0 >= 0) {
        if (temp_v0 == D_00306590.unk1A) {
            var_s0 = FIELD(var_a0, u8 *, 4);
        } else {
            var_a0 += 8;
            goto loop_4;
        }
    }
    if (var_s0 == NULL) {
        return -1;
    }
loop_10:
    temp_a1 = FIELD(var_s0, s8 *, 0);
    if (temp_a1 == NULL) {
        return -1;
    }
    strcpy((char *)(frame + 0x30), (const char *)temp_a1);
    if (strcmp((const char *)(frame + 0x30), (const char *)name) == 0) {
        return (s32)FIELD(var_s0, u8, 4);
    }
    var_s0 = (u8 *)((u8 *)var_s0 + 8);
    goto loop_10;
}
#endif

/* Queue the continue movie. */
s32 func_00349AF0(void) {
    strcpy((char *)D_0035D350, D_0035BA50);
    mwPlyEntryAfs(D_0023BC70->ply, 3, func_001AA5C0((char *)D_0035D350));
    return 1;
}

/* Play the movies of the messages being shown ("<text>_<text>_<speaker>"; kind 0x63: the
   continue movie); none found stops the player. */
void func_00349B40(void);
#ifdef NON_MATCHING   /* first draft: the message bytes' loads and the counters' registers */
#ifndef VERSION_F2
void func_00349B40(void) {
    s32 skip;
    s32 i;
    s32 n;
    s32 fid;
    u8 a;
    u8 t;
    u8 c;

    if (func_001B6980(0xE) != 0) {
        return;
    }
    skip = 0;
    if (D_00306590.unk0 != 0 && D_003065CC[0] == 2) {
        skip = 1;
        D_003065CC[0] = 1;
    }
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        func_003498B0(0x200, 0x140);
        if (D_0023BC70->ply == NULL) {
            return;
        }
    }
    if (skip) {
        return;
    }
    D_0023BC70->unk91 = 1;
    n = 0;
    if (D_00306590.unk0 != 0) {
        for (i = 0; i < D_0048BF60.unk3B; i++) {
            a = D_0048BF60.msgs[i][0];
            t = D_0048BF60.msgs[i][1];
            c = D_0048BF60.msgs[i][2];
            if (a == 0x63) {
                if (func_00349AF0() == 0) {
                    continue;
                }
                n++;
            } else {
                sprintf((char *)D_0035D350, D_0035BA60, a, t, c);
                fid = func_003418C0((char *)D_0035D350);
                if (fid != -1) {
                    D_0023A148 = fid;
                    mwPlyEntryAfs(D_0023BC70->ply, 2, fid);
                    n++;
                }
            }
        }
        if (n == 0) {
            func_00349E20();
            return;
        }
    }
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
    D_0023BC70->unk91 = 0;
    func_001AE8E0(0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0034CFD0(s32 arg0, s32 arg1);
void F2_func_0034D0F0(s32 arg0, s32 arg1);

void func_00349B40(void) {
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s2;
    u8 *temp_a0;
    u8 temp_a1;
    u8 temp_a2;
    u8 temp_a3;

    u8 *temp_v0;

    if (func_001B6980(0xE) == 0) {
        var_s0 = 0;
        if ((D_00306590.unk0 != 0) && (D_00306590.unk3C == 2)) {
            var_s0 = 1;
            D_00306590.unk3C = 1;
        }
        D_0023BC70 = (Movie *)&D_003209B0;
        temp_a0 = (u8 *)D_0023BC70;
        if (((FIELD(temp_a0, s32, 0) != 0) || (func_003498B0(0x200, 0x140), (FIELD(D_0023BC70, s32, 0) != 0))) && (var_s0 == 0)) {
            var_s1 = 0;
            FIELD(temp_a0, s8, 0x91) = 1;
            var_s0_2 = 0;
loop_8:
            var_s2 = 0;
            if (D_00306590.unk0 != 0) {
loop_23:
                if (var_s2 >= (s32)D_0048BF60.unk3B) {
                    if (var_s1 == 0) {
                        func_00349E20();
                        return;
                    }
                    goto block_26;
                }
                temp_v0 = (u8 *)&D_0048BF60 + (var_s2 * 3);
                temp_a3 = FIELD(temp_v0, u8, 0x67);
                temp_a1 = FIELD(temp_v0, u8, 0x68);
                temp_a2 = FIELD(temp_v0, u8, 0x66);
                if (var_s0_2 == 0) {
                    var_a4 = temp_a1 & 0xFF;
                    if (D_00306590.unk1A == 6) {
                        temp_v1 = temp_a2 & 0xFF;
                        if (temp_v1 == 0x16) {
                            if (!(temp_a3 & 0xFF)) {
                                F2_func_0034CFD0(var_s2, D_0048BF60.unk3B & 0xFF);
                                var_s0_2 = 1;
                                goto loop_8;
                            }
                            if ((temp_v1 == 0x17) && !(temp_a3 & 0xFF)) {
                                F2_func_0034D0F0(var_s2, D_0048BF60.unk3B & 0xFF);
                                var_s0_2 = 1;
                                goto loop_8;
                            }
                            goto block_19;
                        }
                        if ((temp_v1 == 0x17) && !(temp_a3 & 0xFF)) {
                            F2_func_0034D0F0(var_s2, D_0048BF60.unk3B & 0xFF);
                            var_s0_2 = 1;
                            goto loop_8;
                        }
                        goto block_19;
                    }
                    sprintf((char *)D_0035D350, D_0035BA60, temp_a2 & 0xFF, temp_a3 & 0xFF, var_a4);
                    temp_v0_2 = func_003418C0((const char *)D_0035D350);
                    if (temp_v0_2 != -1) {
                        D_0023A148 = temp_v0_2;
                        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 2, temp_v0_2);
                        var_s1 += 1;
                    }
                    var_s2 += 1;
                    goto loop_23;
                }
block_19:
                var_a4 = temp_a1 & 0xFF;
                sprintf((char *)D_0035D350, D_0035BA60, temp_a2 & 0xFF, temp_a3 & 0xFF, var_a4);
                temp_v0_2 = func_003418C0((const char *)D_0035D350);
                if (temp_v0_2 != -1) {
                    D_0023A148 = temp_v0_2;
                    mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 2, temp_v0_2);
                    var_s1 += 1;
                }
                var_s2 += 1;
                goto loop_23;
            }
block_26:
            mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
            mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            FIELD(D_0023BC70, s8, 0x91) = 0;
            func_001AE8E0(0);
        }
    }
}
#endif
#endif

/* Stops the movie (it ends at its end). */
void func_00349DE0(void) {
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply != NULL) {
        D_0023BC70->ply->vtbl->stop(D_0023BC70->ply);
    }
}

/* Stops and destroys the player. */
void func_00349E20(void) {
    D_0023BC70 = &D_003209B0;
    D_0023A148 = -1;
    D_0035D350[0] = 0;
    if (D_0023BC70->ply != NULL) {
        D_0023BC70->ply->vtbl->stop(D_0023BC70->ply);
        D_0023BC70->ply->vtbl->destroy(D_0023BC70->ply);
        D_0023BC70->ply = NULL;
    }
    D_003065A5[0] = 0;
    D_0048BF9C[0] = 1;
    D_003065CC[0] = 0;
    func_00348E60();
    D_0023BD28 = NULL;
}

typedef struct {
    const char *n[5];
} StatNames;
extern StatNames D_00358E80;        /* state names */
extern char D_0035BAC0[], D_0035BAD0[], D_0035BAE0[], D_0035BAF0[], D_0035BAF8[], D_0035BB08[],
    D_0035BB18[], D_0035BB28[], D_0035BB38[];

#ifdef NON_MATCHING   /* first draft */
/* Every frame while a movie plays: show its next frame. */
void func_00349EC0(void) {
    char s[0x100];
    MwsfdPlyInf inf;
    StatNames names;
    MwsfdFrmObj frm;
    s32 time, tunit;
    s32 t;
    s32 line;
    Movie *m;

    names = D_00358E80;
    m = D_0023BC70;
    D_003065CF[0] = 0;
    if (m == NULL || m->ply == NULL) {
        return;
    }
    mwPlyGetPlyInf(D_0023BC70->ply, &inf);
    if (func_001B6980(0x76) != 0) {
        D_0023BC70->ply->vtbl->getTime(D_0023BC70->ply, &time, &tunit);
        t = time / tunit;
    }
    D_0023BC70->stat = D_0023BC70->ply->vtbl->getStat(D_0023BC70->ply);
    switch (D_0023BC70->stat) {
    case 0:
        break;
    case 1:
        D_003065CF[0] = 1;
        D_0023BC70->errFrames++;
        if (D_0023BC70->errFrames >= 300) {
            func_00349E20();
        }
        break;
    case 2:
        mwPlyGetCurFrm(D_0023BC70->ply, &frm);
        func_00349680(frm.bufadr, (u16)D_0023BC70->width, (u16)D_0023BC70->height);
        if (frm.bufadr != 0) {
            D_0023BC70->width = frm.width;
            D_0023BC70->height = frm.height;
            D_0023BD20 = frm.frmno;
            D_0023BC70->frm = frm;
            mwPlyRelCurFrm(D_0023BC70->ply, &frm);
        }
        break;
    case 3:
        func_00349E20();
        break;
    case 4:
        func_00349E20();
        break;
    }
    if (func_001B6980(0xE) != 0) {
        func_00349DE0();
    }
    if (func_001B6980(0x76) != 0) {
        sprintf(s, D_0035BAC0, t);
        func_001B2600(0xA, 2, -1, s);
        sprintf(s, D_0035BAD0, D_0023BD20);
        func_001B2600(0xA, 3, -1, s);
        sprintf(s, D_0035BAE0, names.n[D_0023BC70->stat]);
        line = 5;
        func_001B2600(0xA, 4, -1, s);
        if (D_00306590.unk0 != 0) {
            sprintf(s, D_0035BAF0, D_0035D350, D_0023A148);
            line = 6;
            func_001B2600(0xA, 5, -1, s);
        }
        if (func_001B6980(0x56) != 0) {
            sprintf(s, D_0035BAF8, inf.dropFrm);
            func_001B2600(0xA, line++, -1, s);
            sprintf(s, D_0035BB08, inf.skipDec);
            func_001B2600(0xA, line++, -1, s);
            sprintf(s, D_0035BB18, inf.skipDisp);
            func_001B2600(0xA, line++, -1, s);
            sprintf(s, D_0035BB28, inf.unkC);
            func_001B2600(0xA, line++, -1, s);
            sprintf(s, D_0035BB38, inf.unk10);
            func_001B2600(0xA, line, -1, s);
        }
    }
}
#endif

/* 2 when no movie is playing, else its Sofdec state. */
u8 func_0034A290(void) {
    if (func_001B6980(0xE) != 0) {
        return 2;
    }
    if (D_0023BC70 == NULL) {
        return 2;
    }
    if (D_0023BC70->ply == NULL) {
        return 2;
    }
    return D_0023BC70->stat;
}

/* A movie is loaded and running. */
s32 func_0034A2F0(void) {
    Movie *m = D_0023BC70;

    if (m->ply == NULL) {
        return 0;
    }
    return m->stat != 0;
}

extern char D_0035BBC0[], D_0035BBE0[], D_0035BC00[], D_0035BC20[];   /* PS2title1/2_jpn/eng.sfd */

#ifdef NON_MATCHING   /* first draft */
/* The title movie: part 1 once, then part 2 over and over. */
#ifndef VERSION_F2
void func_0034A7E0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0034A7E0(void) {
    s32 fid1, fid2;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = &D_003209B0;
        D_003065CC[0] = 2;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if (D_003065CD[0] == 0) {
            fid1 = func_001AA5C0(D_0035BBC0);
            fid2 = func_001AA5C0(D_0035BBE0);
        } else {
            fid1 = func_001AA5C0(D_0035BC00);
            fid2 = func_001AA5C0(D_0035BC20);
        }
        if (fid1 == -1 || fid2 == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid1);
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid2);
        mwPlySetLpFlg(D_0023BC70->ply, 0);
        mwPlyStartSeamless(D_0023BC70->ply);
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0035BC38[];

void func_0034A7E0(void) {
    s32 temp_s0;

    s32 temp_s1;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = (Movie *)&D_003209B0;
        D_00306590.unk3C = 2;
        if (FIELD(D_0023BC70, s32, 0) == 0) {
            func_003498B0(0x200, 0x1C0);
            if (FIELD(D_0023BC70, s32, 0) == 0) {
                D_00306590.unk3C = 0;
                return;
            }
        }
        temp_s1 = func_001AA5C0((const char *)D_0035BC00);
        temp_s0 = func_001AA5C0((const char *)D_0035BC38);
        if ((temp_s1 == -1) || (temp_s0 == -1)) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s1);
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s0);
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s0);
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s0);
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s0);
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_s0);
        mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
        mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
    }
}
#endif
#endif

void func_0034A970(void);
#ifdef NON_MATCHING   /* first draft (like func_0034A7E0) */
/* The menu background: part 2 of the title movie, looping. */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_0034A970(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = &D_003209B0;
        D_003065CC[0] = 2;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if (D_003065CD[0] == 0) {
            fid = func_001AA5C0(D_0035BBE0);
        } else {
            fid = func_001AA5C0(D_0035BC20);
        }
        if (fid == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        mwPlySetLpFlg(D_0023BC70->ply, 1);
        mwPlyStartSeamless(D_0023BC70->ply);
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0035F8C8[];
extern u8 F2_D_0035F8E0[];
s32 func_001ACDD0(s32 n, const char *name);
void func_001AD190(s32 n);

void func_0034A970(void) {
    s32 temp_v0;

    if ((func_001B6980(0xE) == 0) && ((D_0023BC70 = (Movie *)&D_003209B0, D_00306590.unk3C = 2, (FIELD(D_0023BC70, s32, 0) != 0)) || (func_003498B0(0x200, 0x1C0), (FIELD(D_0023BC70, s32, 0) != 0)))) {
        temp_v0 = func_001AA5C0((const char *)F2_D_0035F8C8);
        if (temp_v0 == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_v0);
            mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
            mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        }
        func_001ACDD0(0, (const char *)F2_D_0035F8E0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}
#endif
#endif

extern char D_0035BB48[];        /* "PS2select.sfd" */

void func_0034A3D0(void);
#ifdef NON_MATCHING   /* first draft (like func_0034A7E0) */
/* The select screen's background movie, looping. */
void func_0034A3D0(void) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = &D_003209B0;
        D_003065CC[0] = 2;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x1A0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        fid = func_001AA5C0(D_0035BB48);
        if (fid == -1) {
            func_00349E20();
            return;
        }
        mwPlyStartAfsLp(D_0023BC70->ply, 3, fid);
    }
}
#endif

extern char D_0035BC48[], D_0035BC58[];     /* PS2demo01/02.sfd */

#ifdef NON_MATCHING   /* first draft */
/* An attract-mode movie. */
void func_0034AFB0(s32 which) {
    s32 fid;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = &D_003209B0;
        D_003065CC[0] = 2;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        if (which == 0) {
            fid = func_001AA5C0(D_0035BC48);
        } else {
            fid = func_001AA5C0(D_0035BC58);
        }
        if (fid == -1) {
            func_00349E20();
            return;
        }
        mwPlyStartAfs(D_0023BC70->ply, 3, fid);
    }
}
#endif

void func_001CF7B0(void);
void *memset(void *p, s32 c, u32 n);

/* The player starts empty, for a (room 1 of scenario 0: 0x80). */
void func_003419F0(s32 a) {
    extern u16 D_003065AA[];
    extern u16 D_003065AC[];

    func_001CF7B0();
    if (D_003065AA[0] == 0 && D_003065AC[0] == 1) {
        a = 0x80;
    }
    memset(&D_003209B0, 0, sizeof(Movie));
    D_003209B0.unk94 = a;
    D_003209B0.unk92 = 1;
}

extern char D_0035BB58[];   /* the last scenario's ending: two movies */
extern char D_0035BB68[];
extern char D_0035BB78[];   /* we died */
extern char D_0035BB88[];   /* and its sound */
extern char D_0035BBA0[];   /* "PS2continue"'s sound */

s32 func_001ACDD0(s32 n, const char *name);
void func_001AD190(s32 n);
void func_001AE8E0(s32 n);

/* The last scenario's ending: its first or its second movie. */
#ifndef VERSION_F2
void func_0034A480(s32 second) {
    s32 fid;

    if (func_001B6980(0xE) != 0) {
        return;
    }
    D_003065CC[0] = 2;
    if (second == 0) {
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x1C0);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        fid = func_001AA5C0(D_0035BB58);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        }
    } else {
        D_0023BC70 = &D_003209B0;
        if (D_0023BC70->ply == NULL) {
            func_003498B0(0x200, 0x140);
            if (D_0023BC70->ply == NULL) {
                D_003065CC[0] = 0;
                return;
            }
        }
        fid = func_001AA5C0(D_0035BB68);
        if (fid == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        }
    }
    mwPlySetLpFlg(D_0023BC70->ply, 0);
    mwPlyStartSeamless(D_0023BC70->ply);
    mwPlyReleaseSeamless(D_0023BC70->ply);
    D_0023BC70->unk91 = 0;
    func_001AE8E0(0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0024B044;
extern u8 F2_D_0035F860[];
extern u8 F2_D_0035F878[];

void func_0034A480(s32 second) {
    u8 frame[0x120];
    s32 var_s0;

    s32 var_v0;

    var_s0 = second;
    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = (Movie *)&D_003209B0;
        D_00306590.unk3C = 2;
        if (FIELD(D_0023BC70, s32, 0) == 0) {
            func_003498B0(0x200, 0x1C0);
            if (FIELD(D_0023BC70, s32, 0) == 0) {
                D_00306590.unk3C = 0;
                return;
            }
        }
        if ((var_s0 != 0) && (F2_D_0024B044 != 0)) {
            var_s0 = 9;
        }
        if (var_s0 != 0) {
            sprintf((char *)(frame + 0x20), (const char *)F2_D_0035F860, F2_D_0035F878, var_s0 - 1);
            var_v0 = func_001AA5C0((const char *)(frame + 0x20));
        } else {
            var_v0 = func_001AA5C0(D_0035BB58);
        }
        if (var_v0 == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, var_v0);
        }
        mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
        mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        FIELD(D_0023BC70, s8, 0x91) = 0;
        func_001AE8E0(0);
        if (var_s0 != 0) {
            F2_D_0024B044 = 0;
        }
    }
}
#endif

/* The movie of our death, and its sound. */
#ifndef VERSION_F2
void func_0034A600(void) {
    s32 fid;

    if (func_001B6980(0xE) != 0) {
        return;
    }
    D_003065CC[0] = 0;
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        func_003498B0(0x200, 0x140);
        if (D_0023BC70->ply == NULL) {
            return;
        }
    }
    fid = func_001AA5C0(D_0035BB78);
    if (fid == -1) {
        func_00349E20();
    } else {
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        mwPlySetLpFlg(D_0023BC70->ply, 0);
        mwPlyStartSeamless(D_0023BC70->ply);
        mwPlyReleaseSeamless(D_0023BC70->ply);
    }
    func_001ACDD0(1, D_0035BB88);
    func_001AD190(1);
    func_001AE8E0(0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0034A600(void) {
    s32 temp_v0;

    if ((func_001B6980(0xE) == 0) && ((D_00306590.unk3C = 0, D_0023BC70 = (Movie *)&D_003209B0, (FIELD(D_0023BC70, s32, 0) != 0)) || (func_003498B0(0x200, 0x140), (FIELD(D_0023BC70, s32, 0) != 0)))) {
        temp_v0 = func_001AA5C0(D_0035BB78);
        if (temp_v0 == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_v0);
            mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
            mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        }
        func_001ACDD0(0, D_0035BB88);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}
#endif

/* The one that says that it goes on (scenario 0x23's end). */
#ifndef VERSION_F2
void func_0034A6F0(void) {
    s32 fid;

    if (func_001B6980(0xE) != 0) {
        return;
    }
    D_003065CC[0] = 0;
    D_0023BC70 = &D_003209B0;
    if (D_0023BC70->ply == NULL) {
        func_003498B0(0x200, 0x140);
        if (D_0023BC70->ply == NULL) {
            return;
        }
    }
    fid = func_001AA5C0(D_0035BA50);
    if (fid == -1) {
        func_00349E20();
    } else {
        mwPlyEntryAfs(D_0023BC70->ply, 3, fid);
        mwPlySetLpFlg(D_0023BC70->ply, 0);
        mwPlyStartSeamless(D_0023BC70->ply);
        mwPlyReleaseSeamless(D_0023BC70->ply);
    }
    func_001ACDD0(1, D_0035BBA0);
    func_001AD190(1);
    func_001AE8E0(0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0034A6F0(void) {
    s32 temp_v0;

    if ((func_001B6980(0xE) == 0) && ((D_00306590.unk3C = 0, D_0023BC70 = (Movie *)&D_003209B0, (FIELD(D_0023BC70, s32, 0) != 0)) || (func_003498B0(0x200, 0x140), (FIELD(D_0023BC70, s32, 0) != 0)))) {
        temp_v0 = func_001AA5C0(D_0035BA50);
        if (temp_v0 == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_v0);
            mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
            mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        }
        func_001ACDD0(0, D_0035BBA0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}
#endif

void func_0019C020(u32 addr);

/* Gives back the GS memory kept for movies. */
void func_00347950(void) {
    if (D_003065D5[0] != 0) {
        func_0019C020(D_003065E6[0]);
        D_003065D5[0] = 0;
        D_003065E6[0] = 0;
        D_003065E8[0] = 0;
    }
}

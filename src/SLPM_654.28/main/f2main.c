#include "common.h"
#ifdef VERSION_F2
/* What only File 2 has in the main program. Its own names are F2_func_X and F2_D_X (include/f2names.h); the others are File 1's, as everywhere here. */
#include "options.h"

void func_001A8990(u32 ovl);
void func_001A02A0(s32 wait);

extern u8 F2_D_0031387A[];

/* Frames per game frame, kept in the options too. */
void F2_func_001AEFE0(s32 a) {
    func_001A02A0(a);
    D_00306590.unkC = a;
}

/* The DNAS overlay for this kind of start: NETDNAS, or INSDNAS when it is on the hard disk. */
void F2_func_001A9030(s32 install) {
    if (install == 0) {
        func_001A8990(4);
        F2_D_0031387A[0] = 4;
    } else {
        func_001A8990(6);
        F2_D_0031387A[0] = 6;
    }
}

void memset(void *p, s32 v, u32 n);
void F2_func_001AFF00(void);
extern u8 F2_D_00311D30[0x1474];    /* what is kept between games: the collection, names, options */
extern u8 F2_D_0021BF00[];          /* the characters' names that are there from the start, 0xFF after the last */

/* Sets the bits whose numbers list has. */
void F2_func_001AFE50(u8 *list, u32 *bits, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        s32 b = *list++;
        bits[b >> 5] |= 1 << (b & 0x1F);
    }
}

extern u8 F2_D_0021C000[], F2_D_0021C0B0[];
extern u8 F2_D_0024AD34[4];
extern u32 F2_D_003130EC[], F2_D_00313100[], F2_D_003130D8[];

/* What the collection has from the start. */
void F2_func_001AFF00(void) {
    F2_func_001AFE50(F2_D_0021C000, F2_D_003130EC, 0x1F);
    F2_func_001AFE50(F2_D_0024AD34, F2_D_00313100, 1);
    F2_func_001AFE50(F2_D_0021C0B0, F2_D_003130D8, 0x2D);
}

/* Nothing played yet. */
void F2_func_001AE830(void) {
    s32 n;

    memset(F2_D_00311D30, 0, sizeof(F2_D_00311D30));
    *(s32 *)&F2_D_00311D30[0x138C] = 0x1F;
    *(s32 *)&F2_D_00311D30[0xA28] = 0x1E;
    F2_D_00311D30[0x21] = 1;
    F2_D_00311D30[0x25] |= 3;
    F2_func_001AFF00();
    for (n = 0; F2_D_0021BF00[n] != 0xFF; n++) {
    }
    F2_D_00311D30[0x24] = n;
}

extern s32 D_0023BA8C;
void func_00197330(u32 flags, s32 what);

void F2_func_001A09A0(void) {
    func_00197330(D_0023BA8C, 2);
}

void F2_func_001AC0C0(void) {
}

void F2_func_001AC0E0(void) {
}

void F2_func_001CC130(void) {
}

s32 F2_func_001AFEA0(u32 *bits, s32 n) {
    return (bits[n >> 5] & (1 << (n & 0x1F))) != 0;
}

void F2_func_001AFED0(u32 *bits, s32 n) {
    bits[n >> 5] |= 1 << (n & 0x1F);
}

extern u8 F2_D_002493E8[8];     /* the bits both games have */
extern u32 F2_D_0021C100[4];
extern u8 F2_D_0021C110[16][5]; /* costumes that belong together, 0xFF after the last */
extern u8 F2_D_0021BFE0[0x1F];  /* the collection's entries that both have: File 1's number, File 2's */
extern u16 F2_D_0035A080[][6];  /* the costumes, 0x3E7 after the last */

/* What File 1's save has is here too: characters, costumes, entries of the collection. */
void F2_func_001AFF60(u8 *old) {
    s32 i, k, n;
    s32 all;

    for (i = 0; i < 8; i++) {
        F2_D_00311D30[i + 8] |= old[i + 4] & F2_D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        ((u32 *)F2_D_00311D30)[i + 4] |= ((u32 *)old)[i + 3] & F2_D_0021C100[i];
    }
    for (i = 0; i < 16; i++) {
        all = 1;
        for (k = 0; k < 5; k++) {
            if (F2_D_0021C110[i][k] == 0xFF) {
                break;
            }
            for (n = 0; F2_D_0035A080[n][0] != 0x3E7; n = (n + 1) & 0xFF) {
                if (F2_D_0035A080[n][0] == F2_D_0021C110[i][k]) {
                    break;
                }
            }
            if (F2_D_0035A080[n][0] != 0x3E7 && (((u32 *)F2_D_00311D30)[(n >> 5) + 4] & (1 << (n & 0x1F))) == 0) {
                all = 0;
                break;
            }
        }
        if (all) {
            F2_func_001AFED0((u32 *)&F2_D_00311D30[0x13BC], i + 0x16);
            F2_func_001AFED0((u32 *)&F2_D_00311D30[0x1420], i + 0x16);
        }
    }
    for (i = 0; i < 0x1F; i++) {
        if (F2_func_001AFEA0((u32 *)&old[0x40F4], F2_D_0021BFE0[i]) != 0) {
            F2_func_001AFED0((u32 *)&F2_D_00311D30[0x13BC], F2_D_0021C000[i]);
            F2_func_001AFED0((u32 *)&F2_D_00311D30[0x1420], F2_D_0021C000[i]);
        }
    }
    *(u32 *)&F2_D_00311D30[0x13F8] |= 0x100;
}

extern u8 F2_D_0021C020[], F2_D_0021C060[], F2_D_0021C0A0[];
extern u8 F2_D_002493E0[4];

/* And the other way. */
void F2_func_001B0150(u8 *old) {
    s32 i;

    F2_func_001AFE50(F2_D_0021BFE0, (u32 *)&old[0x4094], 0x1F);
    F2_func_001AFE50(F2_D_0021C020, (u32 *)&old[0x4094], 0x3E);
    F2_func_001AFE50(F2_D_0021C060, (u32 *)&old[0x4094], 0x3B);
    F2_func_001AFE50(F2_D_0021C0A0, (u32 *)&old[0x4094], 0x10);
    F2_func_001AFE50(F2_D_002493E0, (u32 *)&old[0x4094], 4);
    for (i = 0; i < 8; i++) {
        old[i + 4] |= F2_D_00311D30[i + 8] & F2_D_002493E8[i];
    }
    for (i = 0; i < 4; i++) {
        ((u32 *)old)[i + 3] |= ((u32 *)F2_D_00311D30)[i + 4] & F2_D_0021C100[i];
    }
    for (i = 0; i < 0x1F; i++) {
        if (F2_func_001AFEA0((u32 *)&F2_D_00311D30[0x1420], F2_D_0021C000[i]) != 0) {
            F2_func_001AFED0((u32 *)&old[0x40F4], F2_D_0021BFE0[i]);
        }
    }
}
#endif

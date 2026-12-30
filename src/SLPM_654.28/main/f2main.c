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

void F2_func_001AC0C0(void) {
}

void F2_func_001AC0E0(void) {
}

void F2_func_001CC130(void) {
}
#endif

#include "common.h"
#ifdef VERSION_F2
/* File 2 has its texts in up to eight languages: a table of each kind for every one (Options.unk3D). */
#include "options.h"

/* One text of a table. */
#define TEXT(f, tables) \
    extern char **tables[]; \
    char *f(s32 i) { \
        return tables[D_00306590.unk3D][i]; \
    }

/* The table itself. */
#define TABLE(f, tables) \
    extern char **tables[]; \
    char **f(void) { \
        return tables[D_00306590.unk3D]; \
    }



TEXT(F2_func_001C1610, F2_D_0021EAE0)
TEXT(F2_func_001C16E0, F2_D_0021EB00)
TEXT(F2_func_001C1710, F2_D_0021EB20)
TEXT(F2_func_001C1740, F2_D_0021EB40)
TEXT(F2_func_001C1770, F2_D_0021EB60)
TEXT(F2_func_001C17A0, F2_D_0021EB80)
TEXT(F2_func_001C17D0, F2_D_0021EBA0)
TEXT(F2_func_001C18A0, F2_D_0021EBC0)
TEXT(F2_func_001C19B0, F2_D_0021EC80)
TEXT(F2_func_001C1A10, F2_D_0021EBE0)
TEXT(F2_func_001C1A40, F2_D_0021EC00)
TEXT(F2_func_001C1A70, F2_D_0021ED00)
TEXT(F2_func_001C1AA0, F2_D_0021ED20)
TABLE(F2_func_001C1BC0, F2_D_0021ED60)
TABLE(F2_func_001C1BE0, F2_D_0021ED80)
TABLE(F2_func_001C1C00, F2_D_0021EDA0)
TABLE(F2_func_001C1C20, F2_D_0021EDC0)
TABLE(F2_func_001C1C40, F2_D_0021EDE0)
TABLE(F2_func_001C1C60, F2_D_0021EE00)
TABLE(F2_func_001C1C80, F2_D_0021EE20)
TABLE(F2_func_001C1CA0, F2_D_0021EE40)
TABLE(F2_func_001C1CC0, F2_D_0021EC20)
TABLE(F2_func_001C1CE0, F2_D_0021EC40)
TABLE(F2_func_001C1D00, F2_D_0021EE60)
TABLE(F2_func_001C1D20, F2_D_0021EE80)
TABLE(F2_func_001C1D40, F2_D_0021EEA0)
TABLE(F2_func_001C1D60, F2_D_0021EEC0)
TABLE(F2_func_001C1D80, F2_D_0021EEE0)
TABLE(F2_func_001C1DA0, F2_D_0021EF00)
TABLE(F2_func_001C1DC0, F2_D_0021EF20)
TABLE(F2_func_001C1DE0, F2_D_0021EF40)
TABLE(F2_func_001C1E00, F2_D_0021EF60)
TABLE(F2_func_001C1E20, F2_D_0021EF80)
TABLE(F2_func_001C1E40, F2_D_0021EFA0)
TABLE(F2_func_001C1E60, F2_D_0021EFC0)
TABLE(F2_func_001C1E80, F2_D_0021EFE0)
TABLE(F2_func_001C1EA0, F2_D_0021F000)
TEXT(F2_func_001C1EC0, F2_D_0021F020)
TEXT(F2_func_001C1EF0, F2_D_0021F040)
TEXT(F2_func_001C1F40, F2_D_0021F080)

extern char **F2_D_0021ECC0[];

/* The names of the costumes. */
char *F2_func_001C1800(s32 n) {
    if (n < 0) {
        return NULL;
    }
    if (n >= 0x5D) {
        return NULL;
    }
    return F2_D_0021ECC0[D_00306590.unk3D][n];
}

char *func_001C0180(s32 n);
extern u16 F2_D_0035A080[][6];  /* the costumes, 0x3E7 after the last */
extern char *F2_D_00249550;       /* "" */

/* The same by a character and a costume's own number (0: as he comes). */
char *F2_func_001C18D0(s32 who, s32 costume) {
    u16 i;
    u16 at;

    costume &= 0xFFFF;
    at = 0x3E7;
    if (costume == 0) {
        return F2_func_001C17D0((s8)who);
    }
    for (i = 0; F2_D_0035A080[i][0] != 0x3E7; i++) {
        if (costume - 1 == F2_D_0035A080[i][0]) {
            at = i;
            break;
        }
    }
    if (at != 0x3E7) {
        return func_001C0180(at);
    }
    return F2_D_00249550;
}

extern s32 D_0030664C[];        /* (Options) */
extern u8 D_00308E30[];
void func_001BFFB0(void *from, void *to);

char *F2_func_001C1B70(s32 n) {
    if (D_0030664C[0] == 0) {
        return NULL;
    }
    func_001BFFB0((void *)(D_0030664C[0] + n * 0x108 + 0x18), D_00308E30);
    return (char *)D_00308E30;
}
#endif

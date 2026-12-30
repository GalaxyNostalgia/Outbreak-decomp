#include "common.h"
#ifdef VERSION_F2
#include "options.h"
#endif

/* Text tables: the title menus, the save files' descriptions, item names from the event list. */

extern char *D_00217870[];          /* menu labels */
extern char **D_00217900[];         /* description lines of each save file */
extern char *D_0023A078[2];
extern u8 *D_00306650[];            /* (Options) the event list (evelist.dat) */
extern char D_00308F30[];           /* converted text */
u32 strlen(const char *s);

/* Text as the disc has it (every byte turned over) made readable. */
void func_001BFFB0(char *src, char *dst) {
    s32 n = strlen(src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}

char *func_001C0240(s32 n) {
    return D_00217870[n];
}

char **func_001C0260(s32 file) {
    return D_00217900[file];
}

char *func_001C0280(s32 n) {
    return D_0023A078[n];
}

/* An item's name: entry `item` of file `file` in the event list, converted for the font. */
char *func_001C02A0(s32 file, s32 item) {
    u8 *p = D_00306650[0];

    if (p == NULL) {
        return NULL;
    }
    p += file * 0x1000;
    p += item * 0x40;
    func_001BFFB0((char *)p, D_00308F30);
    return D_00308F30;
}

F1_ONLY(extern char *D_002180F0[90];)       /* the extra characters' names */
F2_ONLY(extern char **F2_D_0021ECE0[];)     /* (in each language) */

char *func_001C0180(s32 n) {
    if (n < 0 || n >= GAME(90, 93)) {
        return NULL;
    }
    return GAME(D_002180F0[n], F2_D_0021ECE0[D_00306590.unk3D][n]);
}

/* System message id's text. */
extern char *D_002176F0[];

char *func_001C0020(s32 id) {
    return D_002176F0[id];
}

/* The room's own texts (its message file): how many, then where each one's list of lines starts and how
   many it has. */
typedef struct {
    s32 lines;
    s32 n;
} RoomText;
extern u8 *D_0030660C[];

void func_001B3720(s32 rank, s32 x, s32 y, s32 timer, s32 size, u8 *text);

/* Room text id, this frame. */
s32 *func_001C0040(s32 id) {
    u8 *p = D_0030660C[0];
    RoomText *t = (RoomText *)(p + 4);
    s32 *lines;
    s32 i;
    s32 n;

    t += id;
    n = t->n;
    lines = (s32 *)(p + t->lines);
    i = 0;
    while (i < n) {
        func_001B3720(0, 0x50, 0x17C + i * 0x1C, 1, 0x18, p + lines[i]);
        i++;
    }
    return lines;
}

/* The item menu's own texts, five small tables: the use messages, ... */
extern char *D_00239FF0[2];
extern char *D_00217780[];
extern char *D_002177F0[];
extern char *D_00239FF8[2];
extern char *D_00217830[];

/* Why an item did nothing (1: more, for item 0x3201). */
char *func_001C00E0(s32 i) {
    return D_00239FF0[i];
}

/* The menu's words. */
char *func_001C0100(s32 i) {
    return D_00217780[i];
}

char *func_001C0120(s32 i) {
    return D_002177F0[i];
}

char *func_001C0140(s32 i) {
    return D_00239FF8[i];
}

char *func_001C0160(s32 i) {
    return D_00217830[i];
}

extern char *D_00217850[];          /* the characters' names */

char *func_001C01C0(s32 n) {
    return D_00217850[n];
}

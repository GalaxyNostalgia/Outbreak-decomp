#include "common.h"
#ifdef VERSION_F2
/* Three of File 2's own in the main program: a room file by its name, the title's font, how wide a line of text is. */
#include "options.h"
#include "cri.h"
#include "f2names.h"

typedef struct RoomFile RoomFile;
extern u8 *D_0023BAFC;
extern u8 *D_0023BB00;
extern s32 F2_D_0024AD48;               /* the memory for it */
extern const char *F2_D_0021C4FC[];     /* its file */
extern char D_00231CB8[];               /* two marks in a text that take no place */
extern char D_00231CC0[];

s32 func_001A90C0(void *file, const char *name);
s32 func_0018D6D0(s32 size, s32 a);
s32 func_0018D720(s32 handle);
s32 func_001CFBB0(const char *name, void *buf, s32 a, s32 b);
void F2_func_001B4710(void);
void func_001B3DB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 strcmp(const char *a, const char *b);

ADXF F2_func_001A9770(const char *name, s32 which) {
    u8 *file = which == 0 ? D_0023BAFC : D_0023BB00;
    s32 n = func_001A90C0(file, name);

    if (n == -1) {
        return 0;
    }
    return ADXF_OpenAfs(FIELD(file, s32, 0x20), n);
}

void F2_func_001B4750(void) {
    s32 at;

    if (F2_D_0024AD48 == 0) {
        F2_D_0024AD48 = func_0018D6D0(0x280000, 1);
        if (F2_D_0024AD48 == 0) {
            return;
        }
    }
    at = func_0018D720(F2_D_0024AD48);
    if (at == 0) {
        F2_func_001B4710();
        return;
    }
    func_001CFBB0(F2_D_0021C4FC[0], (void *)at, 1, 0);
    D_00306590.unk2B = 1;
    func_001B3DB0(7, at, 0x600, D_00306590.fontTbp);
}

/* In letters of half a width; a new line isn't one, nor are the marks "<..>" (three letters each). */
s32 F2_func_001B6220(const u8 *s) {
    char mark[8];
    s32 n = 0;
    s32 c, i;

    while ((c = *s++) != 0) {
        if (c == '\n') {
            continue;
        }
        if ((c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100)) {
            if (*s++ == 0) {
                break;
            }
            n += 2;
            continue;
        }
        if (c == '<') {
            mark[0] = c;
            for (i = 1; i < 4 && s[i - 1] != 0; i++) {
                mark[i] = s[i - 1];
            }
            mark[i] = 0;
            if (mark[2] != 0) {
                mark[2] = ' ';
            }
            if (strcmp(mark, D_00231CB8) == 0 || strcmp(mark, D_00231CC0) == 0) {
                s += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}
#endif

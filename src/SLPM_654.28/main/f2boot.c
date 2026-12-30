#include "common.h"
#ifdef VERSION_F2
/* File 2's start: "no controller", the memory card, the hard disk, the health warnings and logos, then the title. */
#include "options.h"
#include "task.h"

typedef struct {
    s16 v[10];
} Sprite;               /* (logo.c's Sprite2D) */

void func_001AEC40(void (*draw)(void));     /* draws every frame until... */
void func_001AECB0(void (*draw)(void));     /* ...this */
void func_001AE290(void);
void func_001AE430(s32 a, s32 b);
s32 func_001AE9C0(s32 cmd, u32 arg);
s32 func_001AFB10(void);
s32 func_001AAB10(void *s);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4360(s32 off);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
s32 func_001B52A0(char **s);
void func_001B53D0(void *f, s32 c);
s32 func_001B5440(void *f, s32 c);
s32 func_001B65D0(void *fn, s32 slot);
void func_001B66A0(s16 slot);
void func_001B6850(void);
void func_001B8D00(void *t);
void func_001B9240(void);
void func_001B9CC0(void);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001BAD20(void);
void func_001BAE20(void);
void func_001BAE50(void);
s32 func_001BB210(Task *t);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
s32 func_0019CD60(s32 n, s32 *tex);
s32 func_001D04D0(s32 n);
s32 func_001D7DD0(void);
void func_001D99A0(void);
void func_001D9810(s32 a);
s32 F2_func_6AF1D0(void *a, void *b, void *work, s32 size, s32 most);
void *memcpy(void *d, const void *s, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
u32 strlen(const char *s);

extern s16 F2_D_00313884;               /* (Options) which warning or logo is up */
extern u32 F2_D_00313890[], F2_D_00313894[], F2_D_00313898[];
extern u32 D_003064D0[];                /* pad 1: what was just pressed */
extern u8 *D_0023BAB8;                  /* pad 1 as it was read */
extern s32 D_0023BBB0;                  /* the update check's answer */
extern Sprite F2_D_0021CC10[2], F2_D_0021CC40;
extern char **F2_D_0021F060[], *F2_D_0021F0A0[];
extern u8 D_0029CD80[];                 /* the font's state */
extern s8 D_0023BCA8, D_0023BCAC, D_0023BCB0, D_0023BCB4;
extern u8 D_00324580[], D_0032C580[], D_00334580[], D_002F87F0[];

/* A dual shock controller is in. */
s32 F2_func_001B0CE0(void) {
    return *(u16 *)(D_0023BAB8 + 2) == 1 && D_0023BAB8[1] == 0x73;
}

void F2_func_001BC1A0(void) {
    func_001D99A0();
}

void F2_func_001BBF70(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        ((u8 *)&D_00306590)[0xE0 + i] = 0;
        *(s16 *)((u8 *)&D_00306590 + 0xE4 + i * 2) = 0;
    }
}

/* The health warning in the console's language, NULL-terminated. */
char **F2_func_001C1F20(void) {
    return F2_D_0021F060[D_00306590.unk3D];
}

/* "Connect a controller", while there is none. */
void F2_func_001C1F70(void) {
    char **line;
    s32 y;

    func_001B4300(20);
    func_001B4380(0x80808080);
    func_001B4360(1);
    y = 180;
    for (line = F2_D_0021F0A0; *line != NULL; line++) {
        func_001B4320(30, y);
        func_001B43C0(*line);
        y += 20;
    }
    func_001B4360(0);
}

/* How wide a line of text is, in half characters. */
s32 F2_func_001B6150(char *s) {
    s32 n;
    s32 c;

    if (*(s32 *)(D_0029CD80 + 8) != 2) {
        return strlen(s);
    }
    n = 0;
    while ((c = func_001B52A0(&s)) != 0) {
        if (*(s32 *)(D_0029CD80 + 0x94) == 0) {
            if (c < 0x10) {
                n += 2;
                continue;
            }
            if (c < 0x80) {
                n++;
                continue;
            }
        }
        func_001B53D0(D_0029CD80, c);
        n += func_001B5440(D_0029CD80, c) != 0 ? 1 : 2;
    }
    return n;
}

#define PLAIN() \
    func_001AE290(); \
    func_001AE9C0(0xD, 0); \
    func_001AE9C0(0x5F, 5); \
    func_001AE9C0(0x60, 0); \
    func_001AE9C0(0x63, 0); \
    func_001AE9C0(0x6C, 0);

/* The picture behind everything until the warnings are over. */
void F2_func_001BC200(void) {
    s32 tex = func_001D04D0(10);

    if (tex != 0) {
        PLAIN()
        func_0019CD60(1, &tex);
        func_001AE9C0(4, tex);
        func_001AE430(4, 5);
        func_001AAB10(&F2_D_0021CC40);
    }
}

/* The warning or logo that is up, with the health warning's text in the middle. */
void F2_func_001BBFB0(void) {
    s32 which = F2_D_00313884;
    s32 wide;
    s32 tex;
    s32 n;
    s32 y;
    s32 x;
    char **line;

    if (which == 0) {
        return;
    }
    if (which == 4) {
        F2_func_001BC200();
        return;
    }
    wide = which >= 2;
    tex = func_001D04D0(which);
    if (tex == 0) {
        return;
    }
    PLAIN()
    func_0019CD60(1, &tex);
    func_001AE9C0(4, tex);
    func_001AE430(4, 5);
    func_001AAB10(&F2_D_0021CC10[wide]);
    if (which != 3) {
        return;
    }
    line = F2_func_001C1F20();
    for (n = 0; line[n] != NULL; n++) {
    }
    n += n - 1;
    func_001B4300(32);
    func_001B4370(0);
    func_001B4380(0x80808080);
    y = (448 - n * 32) / 2 + 16;
    for (line = F2_func_001C1F20(); *line != NULL; line++) {
        x = (640 - F2_func_001B6150(*line) * 16) / 2;
        func_001B4320(x, y);
        func_001B43C0(*line);
        y += 48;
    }
}

/* The update on the disc or the hard disk (DNAS): 1 nothing to check, 2 passed, -1 failed, 0 still at it. */
s32 F2_func_001DD9C0(u8 *data, u8 *work, u8 *head) {
    s32 r;

    if (D_0023BCA8 != 0) {
        return D_0023BCA8;
    }
    switch (D_0023BCB4) {
    case 0:
        if (data == NULL || work == NULL || head == NULL || *(s32 *)(head + 0x14) == 0) {
            D_0023BCA8 = 1;
            break;
        }
        D_0023BCB4++;
        D_0023BCB0 = 0;
        D_0023BCAC = 0;
        memcpy(work, data, 0x8000);
        /* fallthrough */
    case 1:
        D_0023BCB4++;
        /* fallthrough */
    case 2:
        D_0023BCB4++;
        break;
    case 3:
        r = F2_func_6AF1D0(&D_0023BCB0, &D_0023BCAC, work, *(s32 *)(head + 0x14), 0x8000);
        if (r > 0) {
            if (memcmp(D_002F87F0, head, 8) < 0) {
                memcpy(D_00324580, data, 0x8000);
                memcpy(D_0032C580, work, 0x8000);
                memcpy(D_00334580, head, 0x18);
                memcpy(D_002F87F0, head, 10);
                func_001D9810(0);
            }
            D_0023BCB4 = 0;
            D_0023BCA8 = 2;
            D_0023BCB0 = 0;
            D_0023BCAC = 0;
        } else if (r < 0) {
            D_0023BCB4 = 0;
            D_0023BCA8 = -1;
            D_0023BCB0 = 0;
            D_0023BCAC = 0;
        }
        break;
    }
    return D_0023BCA8;
}

void F2_func_001C69D0(void) {
    F2_D_00313890[0] = (u32)D_00324580;
    F2_D_00313894[0] = (u32)D_0032C580;
    F2_D_00313898[0] = (u32)D_00334580;
}

void func_001BAE50(void) {
    if (D_0023BBB0 == 0) {
        D_0023BBB0 = F2_func_001DD9C0((u8 *)F2_D_00313890[0], (u8 *)F2_D_00313894[0], (u8 *)F2_D_00313898[0]);
        if (D_0023BBB0 != 0) {
            F2_func_001C69D0();
        }
    }
}

/* The start, a step at a time. */
void F2_func_001BC2A0(Task *t) {
    s8 pad;

    switch (t->sub) {
    case 0:
        pad = func_001AFB10();
        if (pad == -1) {
            break;
        }
        if (pad == -2) {        /* none that will do */
            t->sub = 11;
            t->count = 0;
            func_001AEC40(F2_func_001C1F70);
            break;
        }
        func_001B65D0(func_001B8D00, 14);
        t->sub++;
        func_001BAD20();
        F2_func_001BBF70();
        func_001AEC40(F2_func_001BBFB0);
        func_001AEC40(func_001B9CC0);
        break;
    case 1:
        if (func_001BB210(t) == 0) {
            t->sub++;
            t->count = 20;
            func_001BA7A0(8);
            F2_D_00313884 = 4;
        }
        break;
    case 2:
        if (t->count != 0) {
            t->count--;
            break;
        }
        func_001C0940(0, 0);
        t->sub = 3;
        break;
    case 3:
        if (func_001C0C20() == 0) {
            t->count = 20;
            func_001BA7A0(7);
            t->sub++;
        }
        break;
    case 4:
        if (t->count != 0) {
            t->count--;
        } else {
            t->sub++;
        }
        break;
    case 5:
        F2_func_001BC1A0();
        D_0023BBB0 = 0;
        t->sub++;
        F2_D_00313884 = 3;
        func_001BA7A0(8);
        break;
    case 6:
        if (func_001D7DD0() == 0) {
            t->sub++;
        }
        func_001BA7A0(8);
        t->count = 0x80;
        break;
    case 7:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            F2_D_00313884 = 1;
        }
        break;
    case 8:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            t->count = 0x80;
            func_001BA7A0(8);
            F2_D_00313884 = 2;
        }
        break;
    case 9:
        if (--t->count != 0) {
            if (t->count == 20) {
                func_001BA7A0(7);
            }
        } else {
            t->sub++;
            F2_D_00313884 = 0;
        }
        break;
    case 10:
        if (D_0023BBB0 == 0) {
            func_001BAE50();
            return;
        }
        func_001AECB0(F2_func_001BBFB0);
        func_001AECB0(func_001B9CC0);
        func_001B9240();
        func_001BA870();
        func_001B6850();
        func_001B66A0(0);
        break;
    case 11:
        if (t->count == 0) {
            if (F2_func_001B0CE0() != 0) {
                t->count = 1;
            }
        } else if (D_003064D0[0] & 0x20) {
            func_001B65D0(func_001B8D00, 14);
            t->sub = 1;
            t->count = 0;
            F2_func_001BBF70();
            func_001BAD20();
            func_001AECB0(F2_func_001C1F70);
            func_001AEC40(F2_func_001BBFB0);
            func_001AEC40(func_001B9CC0);
        } else if (F2_func_001B0CE0() == 0) {
            t->count = 0;
        }
        break;
    }
    if (t->sub >= 7 && t->sub < 10) {
        func_001BAE50();
    }
}
#endif

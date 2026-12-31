#include "common.h"
#include "options.h"
#include "game.h"
#include "ctrl.h"
#include "mapmenu.h"

/* The pause menu's other pages: the list of files read (page 2) and of special items (page 1),
   and the question whether to leave the game. */

extern u8 *D_0023BFB4;          /* the files' texts: their number, then the entries, each with the
                                   offsets of the next, its end and its pages */
extern Ctrl D_003063E0;         /* menus: player 1 with repeat */

#define SCR D_00720BE0

void func_001AE9C0(s32 id, s32 on);
void func_001AE430(s32 a, s32 b);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 rgba);
void func_001B43C0(const char *s);
s32 func_001B6980(s32 slot);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
s32 func_001BF5B0(void);
void func_001C0940(s32 mode, s32 kind);
s32 func_001C0C20(void);
void func_0034E1C0(void);
s32 func_005409B0(u32 n);
void func_006AB4E0(s32 which);
void func_006AC8A0(void);
void func_006AE930(void);
s32 func_006AEF40(void);
s32 func_006B5B30(MapSprite *s);
void func_006B6330(char *d, u8 *text, s32 from, s32 to);
void func_006B95C0(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);

/* A file's entry in D_0023BFB4. */
typedef struct {
    s32 next;           /* 0x0: the next entry */
    u32 pages;          /* 0x4: how many; its picture in the high half */
    s32 name;           /* 0x8: where the name starts */
    s32 page[1];        /* 0xC: where each page does (the name ends at the first) */
} FileText;

/* Opens file n (all of them counted). */
s32 func_006B6B20(s32 n);
#ifdef NON_MATCHING   /* the entry's register reused for the file's start */
#ifndef VERSION_F2
s32 func_006B6B20(s32 n) {
    u8 *p;
    FileText *e;
    s32 i;
    s32 end;
    u32 pages;
    s32 name;

    MW->pages = 0;
    MW->page = 0;
    MW->pageOfs = NULL;
    e = (FileText *)D_0023BFB4;
    p = (u8 *)e;
    if (e == NULL) {
        return 0;
    }
    e = (FileText *)((u8 *)e + 4);
    for (i = 0; i < n; i++) {
        e = (FileText *)(p + e->next);
    }
    end = e->next;
    pages = e->pages;
    name = e->name;
    MW->pageOfs = e->page;
    func_006B6330(MW->fileName, p, name, e->page[0]);
    MW->pages = pages & 0xFFFF;
    MW->filePic = (pages & 0xFFFF0000) >> 16;
    MW->textEnd = (s32)(p + end);
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0076A6B8;

s32 func_006B6B20(s32 n) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 var_v1;

    u8 *var_a0;

    FIELD(D_0023BFBC, s8, 0x307E) = 0;
    FIELD(D_0023BFBC, s8, 0x307F) = 0;
    FIELD(D_0023BFBC, u8 *, 0x3100) = NULL;
    if (F2_D_0076A6B8 == 0) {
        return 0;
    }
    temp_s2 = (s32)D_0023BFB4;
    if (D_0023BFB4 == 0) {
        return 0;
    }
    var_a0 = (u8 *)(D_0023BFB4 + 4);
    var_v1 = 0;
    while (var_v1 < n) {
        var_v1 += 1;
        var_a0 = (u8 *)(temp_s2 + FIELD(var_a0, s32, 0));
    }
    temp_s1 = FIELD(var_a0, s32, 0);
    temp_s0 = FIELD(var_a0, s32, 4);
    FIELD(D_0023BFBC, u8 *, 0x3100) = (u8 *) ((u8 *)var_a0 + 0xC);
    func_006B6330((char *)((s8 *) (D_0023BFBC + 0x3080)), (u8 *)temp_s2, FIELD(var_a0, s32, 8), FIELD(var_a0, s32, 0xC));
    FIELD(D_0023BFBC, s8, 0x307E) = (s8)(temp_s0 & 0xFFFF);
    FIELD(D_0023BFBC, s8, 0x3108) = (s8)((u32)(temp_s0 & 0xFFFF0000) >> 0x10);
    FIELD(D_0023BFBC, s32, 0x3104) = (s32)(temp_s2 + temp_s1);
    FIELD(D_0023BFBC, s8, 0x3077) = (s8)n;
    return 1;
}
#endif
#endif

/* Opens file n of the ones read (all of them once 0x5B says so). */
void func_006B69D0(s32 n);
#ifdef NON_MATCHING   /* the entry's register reused for the file's start */
#ifndef VERSION_F2
void func_006B69D0(s32 n) {
    u8 *p;
    FileText *e;
    s32 i;
    s32 k;
    s32 end;
    u32 pages;
    s32 name;

    MW->pages = 0;
    MW->page = 0;
    MW->pageOfs = NULL;
    e = (FileText *)D_0023BFB4;
    p = (u8 *)e;
    if (e == NULL) {
        return;
    }
    e = (FileText *)((u8 *)e + 4);
    if (func_001B6980(0x5B) == 0) {
        for (i = 0, k = 0; i < *(s16 *)&MW->unk3077[1]; i++) {
            if (func_005409B0(i) == 1) {
                if (k == n) {
                    break;
                }
                k++;
            }
            e = (FileText *)(p + e->next);
        }
    } else {
        for (i = 0; i < n; i++) {
            e = (FileText *)(p + e->next);
        }
    }
    end = e->next;
    pages = e->pages;
    name = e->name;
    MW->pageOfs = e->page;
    func_006B6330(MW->fileName, p, name, e->page[0]);
    MW->pages = pages & 0xFFFF;
    MW->filePic = (pages & 0xFFFF0000) >> 16;
    MW->textEnd = (s32)(p + end);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0076A6B8;

void func_006B69D0(s32 n) {
    s32 *var_s2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    s32 var_s0;
    s32 var_v1;
    s32 var_s3;

    FIELD(D_0023BFBC, s8, 0x307E) = 0;
    FIELD(D_0023BFBC, s8, 0x307F) = 0;
    FIELD(D_0023BFBC, u8 *, 0x3100) = NULL;
    FIELD(D_0023BFBC, s8, 0x3077) = -1;
    if (F2_D_0076A6B8 != 0) {
        temp_s1 = (s32)D_0023BFB4;
        if (D_0023BFB4 != 0) {
            var_s2 = (s32 *)(D_0023BFB4 + 4);
            var_v1 = 0;
            if (func_001B6980(0x5B) == 0) {
                var_s0 = 0;
                var_s3 = 0;
loop_9:
                if (var_s3 >= FIELD(D_0023BFBC, s16, 0x3078)) {

                } else if (func_005409B0((u32) var_s3) == 1) {
                    if (var_s0 == n) {
                        FIELD(D_0023BFBC, s8, 0x3077) = var_s3;
                    } else {
                        var_s0 += 1;
                        goto block_8;
                    }
                } else {
block_8:
                    var_s3 += 1;
                    var_s2 = (s32 *)(temp_s1 + *var_s2);
                    goto loop_9;
                }
            } else {
                while (var_v1 < n) {
                    var_v1 += 1;
                    var_s2 = (s32 *)(temp_s1 + *var_s2);
                }
                FIELD(D_0023BFBC, s8, 0x3077) = (s8) n;
            }
            temp_s3 = FIELD(var_s2, s32, 0);
            temp_s0 = FIELD(var_s2, s32, 4);
            FIELD(D_0023BFBC, u8 *, 0x3100) = (u8 *) ((u8 *)var_s2 + 0xC);
            func_006B6330((char *)((s8 *) (D_0023BFBC + 0x3080)), (u8 *)temp_s1, FIELD(var_s2, s32, 8), FIELD(var_s2, s32, 0xC));
            FIELD(D_0023BFBC, s8, 0x307E) = (s8) (temp_s0 & 0xFFFF);
            FIELD(D_0023BFBC, s8, 0x3108) = (s8) ((u32) (temp_s0 & 0xFFFF0000) >> 0x10);
            FIELD(D_0023BFBC, s32, 0x3104) = (s32) (temp_s1 + temp_s3);
        }
    }
}
#endif
#endif

/* How many files were read. */
s32 func_006B6C00(void) {
    s32 n;
    s32 i;

    if (D_0023BFB4 == NULL) {
        return 0;
    }
    *(s16 *)&MW->unk3077[1] = D_0023BFB4[0];
    for (i = 0, n = 0; i < *(s16 *)&MW->unk3077[1]; i++) {
        if (func_001B6980(0x5B) == 0) {
            if (func_005409B0(i) == 1) {
                n++;
            }
        } else {
            n++;
        }
    }
    return n;
}

/* The pages' own sprites. */
void func_006B92B0(void) {
    extern MapSprite D_006FF560[];

    func_006B9650(D_006FF560, func_006B5B30(D_006FF560), -1);
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}

/* L1 / R1 on the lists: the menu's page before or after. */
#define PAGE_KEYS() \
    if (m->unk0[0] == 1 || m->unk0[0] == 2) { \
        if (m->pad & 0x400) { \
            m->unk33C0 = 1; \
            return; \
        } \
        if (m->pad & 0x800) { \
            m->unk33C0 = 2; \
            return; \
        } \
    }

/* Up and down a list of 6 shown rows. */
#define LIST_KEYS() \
    if (m->repeat & 1) { \
        if (MW->row != 0) { \
            MW->row--; \
            func_001B6EC0(); \
            return; \
        } \
        if (MW->top != 0) { \
            MW->top--; \
            func_001B6EC0(); \
            return; \
        } \
    } \
    if (m->repeat & 2) { \
        if (MW->row != 5) { \
            if (MW->row != MW->count - 1) { \
                MW->row++; \
                func_001B6EC0(); \
                return; \
            } \
        } else if (MW->top + 5 != MW->count - 1) { \
            MW->top++; \
            func_001B6EC0(); \
            return; \
        } \
    }

/* The files page's input: the list, then a file's pages. */
void func_006B32D0(void);
#ifdef NON_MATCHING   /* branch targets keep their first instruction (a return inside the switch) */
#ifndef VERSION_F2
void func_006B32D0(void) {
    MapScreen *m = &SCR;

    if (func_006AEF40() == 1) {
        return;
    }
    PAGE_KEYS()
    switch (m->unk0[0]) {
    case 0:
        IM.unk24[0] = 1;
        MW->unk3074[0] = 0;
        MW->unk3074[1] = 0;
        MW->row = 0;
        MW->count = (u8)func_006B6C00();
        MW->top = 0;
        m->unk0[0]++;
        break;
    case 1:
        if (MW->count != 0) {
            m->unk0[0]++;
        } else if (m->pad & 0x8010) {
            func_006AE930();
        }
        break;
    case 2:
        LIST_KEYS()
        if (m->pad & 0x8010) {
            func_006AE930();
        } else if (m->pad & 0x20) {
            MW->page = 0;
            m->unk0[0]++;
            func_006B69D0(MW->row + MW->top);
            func_001B6EA0();
        }
        break;
    case 3:
        if (m->pad & 0x8000) {
            func_006AE930();
        } else if (m->pad & 0x10) {
            m->unk0[0]--;
            func_001B6EB0();
        } else {
            if (m->repeat & 8) {
                if (MW->page != MW->pages - 1) {
                    MW->page++;
                    func_001B6E80(0xA, 0);
                    break;
                }
            }
            if (m->repeat & 4) {
                if (MW->page != 0) {
                    MW->page--;
                    func_001B6E80(0xA, 0);
                }
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00720BA4[];

void func_006B32D0(void) {
    s16 temp_a1;
    s16 temp_v1_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_v1;

    u8 temp_v1_3;

    if (func_006AEF40() != 1) {
        if ((D_00720BE0.unk0[0] == 1) || (D_00720BE0.unk0[0] == 2)) {
            if (D_00720BE0.pad & 0x400) {
                D_00720BE0.unk33C0 = 1;
                return;
            }
            if (D_00720BE0.pad & 0x800) {
                D_00720BE0.unk33C0 = 2;
                return;
            }
            goto block_9;
        }
block_9:
        switch (D_00720BE0.unk0[0]) {
        case 0:
            *D_00720BA4 = 1;
            FIELD(D_0023BFBC, s8, 0x3074) = 0;
            FIELD(D_0023BFBC, s8, 0x3075) = 0;
            FIELD(D_0023BFBC, u8, 0x3076) = 0;
            FIELD(D_0023BFBC, s8, 0x3077) = 0xFF;
            FIELD(D_0023BFBC, s16, 0x307A) = (s16)(func_006B6C00() & 0xFF);
            FIELD(D_0023BFBC, s16, 0x307C) = 0;
            D_00720BE0.unk0[0] += 1;
            return;
        case 1:
            if (FIELD(D_0023BFBC, s16, 0x307A) != 0) {
                D_00720BE0.unk0[0] += 1;
                return;
            }
            if (D_00720BE0.pad & 0x8010) {
                func_006AE930();
                return;
            }
            break;
        case 2:
            var_v1 = D_00720BE0.repeat & 2;
            if (D_00720BE0.repeat & 1) {
                temp_v1 = FIELD(D_0023BFBC, u8, 0x3076);
                if (temp_v1 != 0) {
                    FIELD(D_0023BFBC, u8, 0x3076) = (u8)(temp_v1 - 1);
                    func_001B6EC0();
                    return;
                }
                temp_v1_2 = FIELD(D_0023BFBC, s16, 0x307C);
                if (temp_v1_2 != 0) {
                    FIELD(D_0023BFBC, s16, 0x307C) = (s16)(temp_v1_2 - 1);
                    func_001B6EC0();
                    return;
                }
                var_v1 = D_00720BE0.repeat & 2;
                goto block_25;
            }
block_25:
            if (var_v1 != 0) {
                temp_a0 = FIELD(D_0023BFBC, u8, 0x3076);
                if (temp_a0 != 5) {
                    if (temp_a0 != (FIELD(D_0023BFBC, s16, 0x307A) - 1)) {
                        FIELD(D_0023BFBC, u8, 0x3076) = (u8)(temp_a0 + 1);
                        func_001B6EC0();
                        return;
                    }
                    if (D_00720BE0.pad & 0x8010) {
                        func_006AE930();
                        return;
                    }
                    if (D_00720BE0.pad & 0x20) {
                        FIELD(D_0023BFBC, u8, 0x307F) = 0;
                        D_00720BE0.unk0[0] += 1;
                        func_006B69D0(FIELD(D_0023BFBC, u8, 0x3076) + FIELD(D_0023BFBC, s16, 0x307C));
                        func_001B6EA0();
                        return;
                    }
                    break;
                }
                temp_a1 = FIELD(D_0023BFBC, s16, 0x307C);
                if ((temp_a1 + 5) != (FIELD(D_0023BFBC, s16, 0x307A) - 1)) {
                    FIELD(D_0023BFBC, s16, 0x307C) = (s16)(temp_a1 + 1);
                    func_001B6EC0();
                    return;
                }
                if (D_00720BE0.pad & 0x8010) {
                    func_006AE930();
                    return;
                }
                if (D_00720BE0.pad & 0x20) {
                    FIELD(D_0023BFBC, u8, 0x307F) = 0;
                    D_00720BE0.unk0[0] += 1;
                    func_006B69D0(FIELD(D_0023BFBC, u8, 0x3076) + FIELD(D_0023BFBC, s16, 0x307C));
                    func_001B6EA0();
                    return;
                }
                break;
            }
            if (D_00720BE0.pad & 0x8010) {
                func_006AE930();
                return;
            }
            if (D_00720BE0.pad & 0x20) {
                FIELD(D_0023BFBC, u8, 0x307F) = 0;
                D_00720BE0.unk0[0] += 1;
                func_006B69D0(FIELD(D_0023BFBC, u8, 0x3076) + FIELD(D_0023BFBC, s16, 0x307C));
                func_001B6EA0();
                return;
            }
            break;
        case 3:
            if (D_00720BE0.pad & 0x8000) {
                func_006AE930();
                return;
            }
            if (D_00720BE0.pad & 0x10) {
                D_00720BE0.unk0[0] -= 1;
                func_001B6EB0();
                return;
            }
            var_v1_2 = D_00720BE0.repeat & 4;
            if (D_00720BE0.repeat & 8) {
                temp_a0_2 = FIELD(D_0023BFBC, u8, 0x307F);
                if (temp_a0_2 != (FIELD(D_0023BFBC, u8, 0x307E) - 1)) {
                    FIELD(D_0023BFBC, u8, 0x307F) = (u8)(temp_a0_2 + 1);
                    func_001B6E80(0xA, 0);
                    return;
                }
                var_v1_2 = D_00720BE0.repeat & 4;
                if (var_v1_2 != 0) {
                    temp_v1_3 = FIELD(D_0023BFBC, u8, 0x307F);
                    if (temp_v1_3 != 0) {
                        FIELD(D_0023BFBC, u8, 0x307F) = (u8)(temp_v1_3 - 1);
                        func_001B6E80(0xA, 0);
                    }
                }
                break;
            }
            if (var_v1_2 != 0) {
                temp_v1_3 = FIELD(D_0023BFBC, u8, 0x307F);
                if (temp_v1_3 != 0) {
                    FIELD(D_0023BFBC, u8, 0x307F) = (u8)(temp_v1_3 - 1);
                    func_001B6E80(0xA, 0);
                }
            }
            break;
        }
    }
}
#endif
#endif

extern u8 D_0048AEA9[];         /* how many special items we have */

/* The special items page's input. */
void func_006B3600(void);
#ifdef NON_MATCHING   /* as func_006B32D0 */
void func_006B3600(void) {
    MapScreen *m = &SCR;

    if (func_006AEF40() == 1) {
        return;
    }
    PAGE_KEYS()
    switch (m->unk0[0]) {
    case 0:
        IM.unk24[0] = 1;
        MW->unk3074[0] = 0;
        MW->unk3074[1] = 0;
        MW->row = 0;
        if (func_001B6980(0x5B) != 0) {
            MW->count = 0x104;
        } else {
            MW->count = D_0048AEA9[0];
        }
        MW->top = 0;
        m->unk0[0]++;
        break;
    case 1:
        if (MW->count != 0) {
            m->unk0[0]++;
        } else if (m->pad & 0x8010) {
            func_006AE930();
        }
        break;
    case 2:
        if (func_001B6980(0x5B) != 0) {
            MW->count = 0x104;
        } else {
            MW->count = D_0048AEA9[0];
        }
        LIST_KEYS()
        if (m->pad & 0x8010) {
            func_006AE930();
        } else if (m->pad & 0x20) {
            MW->page = 0;
            m->unk0[0]++;
            func_001B6EA0();
        }
        break;
    case 3:
        if (m->pad & 0x8000) {
            func_006AE930();
        } else if (m->pad & 0x10) {
            m->unk0[0]--;
            func_001B6EB0();
        }
        break;
    }
}
#endif

extern char *D_0023B238;        /* the question's two lines */
extern char *D_0023B23C;
extern char D_0070DFE0[];       /* the answers, marked and not */
extern char D_0070DFE8[];
extern char D_0070DFF0[];
extern char D_0070DFF8[];

/* Whether to leave the game: asks (no is marked first), then waits for the fade. */
#ifndef VERSION_F2
void func_006BA610(void) {
    MapScreen *m;
    Ctrl *c;
    u16 pressed;
    u32 keys;

    c = &D_003063E0;
    m = &SCR;
    pressed = *(u16 *)&D_0048BF60.unkC0;

    switch (SCR.unk0[0]) {
    case 0:
        func_006AC8A0();
        func_006B95C0();
        FIELD(&D_00306590, u8, 0xC8) = 0;
        func_0034E1C0();
        m->unk0[1] = 1;
        m->unk0[0]++;
    case 1:
        keys = c->pressed | c->repeat;
        if (keys & 8) {
            if (m->unk0[1] == 0) {
                func_001B6EC0();
                m->unk0[1] = 1;
                goto draw;
            }
        }
        if (keys & 4) {
            if (m->unk0[1] == 1) {
                func_001B6EC0();
                m->unk0[1] = 0;
                goto draw;
            }
        }
        if (pressed & 0x20) {
            if (m->unk0[1] == 1) {
                func_001B6EB0();
                FIELD(&D_0048BF60, u8, 0xC7) = 0;
                D_0048BF60.unkC4 = 0;
                func_006AE930();
                func_006AB4E0(0);
                break;
            }
            D_0048BF60.unkAE = 0;
            D_0048BF60.unkAC = 0;
            D_0048BF60.unkAD = 0;
            func_001B6EA0();
            FIELD(&D_00306590, u8, 0xC8) = 1;
            m->unk33C1 = FIELD(&D_00306590, u8, 0xB6);
            func_001C0940(3, 1);
            m->unk0[0]++;
        }
    draw:
        func_001B4340(-2);
        func_001B4300(0x14);
        func_001B4370(0);
        func_001B4380(0x80808080);
        func_001B4320(0x96, 0xB8);
        func_001B43C0(D_0023B238);
        func_001B4320(0x96, 0xCC);
        func_001B43C0(D_0023B23C);
        if (m->unk0[1] == 0) {
            func_001B4380(0x80000080);
            func_001B43C0(D_0070DFE0);
            func_001B4380(0x80808080);
            func_001B43C0(D_0070DFE8);
        } else {
            func_001B4380(0x80808080);
            func_001B43C0(D_0070DFF0);
            func_001B4380(0x80000080);
            func_001B43C0(D_0070DFF8);
        }
        break;
    case 2:
        if (func_001C0C20() == 0) {
            if (func_001BF5B0() >= 0 && m->unk33C1 == FIELD(&D_00306590, u8, 0xB6)) {
                FIELD(&D_0048BF60, u8, 0xC7) = 2;
                m->unk0[0]++;
            } else {
                FIELD(&D_00306590, u8, 0xC8) = 0;
                m->unk0[0] = 0;
            }
        }
        break;
    case 3:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00306646[];
s32 F2_func_001C2E20(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
void F2_func_0058FD10(s32 arg0);
void F2_func_006CA1C0(void);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
void func_001AEC40(s32 arg0);
void func_001AECB0(void *);

void func_006BA610(void) {
    s32 temp_a0;
    s32 var_v1;
    s32 var_v1_2;

    u16 temp_s0;

    temp_s0 = FIELD(&D_0048BF60, u16, 0xC0);
    switch (D_00720BE0.unk0[0]) {
    case 0:
        func_001AD190(0);
        func_001AD190(0);
        func_006AC8A0();
        func_006B95C0();
        func_0034E1C0();
        F2_func_001C6870();
        D_00720BE0.unk0[1] = 1;
        D_00720BE0.unk0[0] += 1;
        func_001AEC40((s32)F2_func_006CA1C0);
    case 1:
        temp_a0 = D_003063E0.pressed | D_003063E0.repeat;
        var_v1 = temp_a0 & 4;
        if (temp_a0 & 8) {
            if (D_00720BE0.unk0[1] == 0) {
                func_001B6EC0();
                D_00720BE0.unk0[1] = 1;
                return;
            }
            var_v1 = temp_a0 & 4;
            goto block_10;
        }
block_10:
        var_v1_2 = temp_s0 & 0xFFFF;
        if (var_v1 != 0) {
            if (D_00720BE0.unk0[1] == 1) {
                func_001B6EC0();
                D_00720BE0.unk0[1] = 0;
                return;
            }
            var_v1_2 = temp_s0 & 0xFFFF;
            goto block_14;
        }
block_14:
        if (var_v1_2 & 0x20) {
            if (D_00720BE0.unk0[1] == 1) {
                F2_func_00351EF0();
                F2_func_001C6940();
                F2_func_0058FD10(1);
                func_001AD1E0(0);
                func_001AD1E0(0);
                func_001B6EB0();
                func_001AECB0(F2_func_006CA1C0);
                D_0048BF60.unkC7[0] = 0;
                D_0048BF60.unkC4 = 0;
                func_006AE930();
                func_006AB4E0(0);
                return;
            }
            func_001B6EA0();
            D_00720BE0.unk33C1 = *D_00306646;
            func_001C0940(3, 1);
            func_001AECB0(F2_func_006CA1C0);
            D_00720BE0.unk0[0] += 1;
            return;
        }
    case 3:
        break;
    case 2:
        if (F2_func_001C2E20() == 0) {
            if (func_001BF5B0() >= 0) {
                F2_func_00351EF0();
                F2_func_001C6940();
                func_001AD1E0(0);
                func_001AD1E0(0);
                D_0048BF60.unkC7[0] = 0;
                D_0048BF60.unkC4 = 0;
                func_006AE930();
                func_006AB4E0(0);
                return;
            }
            D_00720BE0.unk0[0] = 0;
        }
        break;
    }
}
#endif

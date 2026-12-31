#include "common.h"
#ifdef VERSION_F2
#include "enemy.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "mapmenu.h"

/* The pause menu's item page (game/itemmenu.c), drawn: the players' panels and slots, the texts,
   the picked item's model; then the pages of special items and files. */

extern DrawObjFull D_00476DD0[8];
extern u8 D_00389740[0x10];     /* (itemmenu.c) */
extern u8 D_0048BF7D[];         /* our player number */

#define ACT D_00389740
#define ME D_0048BF7D[0]
#define SCR D_00720BE0

void *memcpy(void *d, const void *s, u32 n);
char *strcpy(char *d, const char *s);
s32 sprintf(char *d, const char *f, ...);
s32 strlen(const char *s);
void func_001AE9C0(s32 id, s32 on);
void func_001AE430(s32 a, s32 b);
void func_001B4300(s32 a);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 a);
void func_001B4370(s32 a);
void func_001B4380(u32 rgba);
void func_001B43C0(const char *s);
char *func_001C0100(s32 i);
char *func_001C0120(s32 i);
char *func_001C0140(s32 i);
s32 func_001B6980(void);
s32 func_001D04D0(s32 id);
void func_0019CD60(s32 n, s32 *h);
s32 func_001AAB10(MapSprite2D *s);
s32 func_005409B0(u32 n);
void func_006A71D0(s32 i, s32 clut, s32 n, s32 x, s32 y, s32 bright);
void func_006A72F0(s32 n);
void func_006A8C90(void);
void func_006A8D90(void);
char *func_006AB9D0(s32 id);
char *func_006ABA20(s32 id);
void func_006AB960(const char *s, char *d);
void func_006B5A20(void);
s32 func_006B5B30(MapSprite *s);
void func_006B7020(void);
void func_006B9650(MapSprite *s, s32 n, u32 color);

extern MapTile D_006FE570[];

/* An item's icon from the icon texture: n of its cells (48 square, five a row), w cells wide. */
void func_006B42E0(s32 n, s32 clut, s32 w, s32 x, s32 y, s32 bright) {
    s32 h;
    MapSprite2D s;

    h = func_001D04D0(0x2604);
    if (h != 0) {
        func_0019CD60(1, &h);
        func_001AE9C0(4, h);
        if (bright == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = w * 48;
        s.h = 48;
        s.u0 = (u32)n % 5 * 48;
        s.v0 = (u32)n / 5 * 48;
        s.u1 = s.u0 + 48;
        s.v1 = s.v0 + 48;
        func_001AAB10(&s);
    }
}

/* Item e's icon at (x, y). */
void func_006B4400(s32 col, s32 x, s32 y, MenuItem *e, s32 marked, s32 bright) {
    u8 *m;
    s32 n;
    s32 clut;
    s32 w;

    if (e->flags != 0 && (m = e->msg) != NULL && (n = m[1]) != 0xFF) {
        clut = m[0];
        w = m[2];
        if (e->room == 0) {
            func_006A71D0(n, clut, w + 1, x, y, bright);
        } else {
            func_006B42E0(n, clut, w + 1, x, y, bright);
        }
    }
}

extern s16 D_0023B218[2];       /* the special slot's place */

/* Our special slot's icon. */
void func_006B4940(DrawObjFull *o) {
    if (IM.extraPage == 0 && o->kind == ME) {
        func_006B4400(0, D_0023B218[0], D_0023B218[1], &MW->extra[0], 0, 1);
    }
}

/* Taking an item from a downed player. */
s32 func_006B49A0(void) {
    if (SCR.unk0[1] != 1) {
        return 0;
    }
    if (SCR.unk0[2] != 1) {
        return 0;
    }
    if (ACT[4] != 1) {
        return 0;
    }
    return SCR.unk5[0] == 0x10;
}

/* Item id (its type's flags) has a count to show. */
s32 func_006B4A00(u32 flags, s32 id);
#ifdef NON_MATCHING   /* the pairs of ids are tested into at (sltiu) */
#ifndef VERSION_F2
s32 func_006B4A00(u32 flags, s32 id) {
    if (!(D_0048BF60.unkC6 & 1)) {
        if ((flags & 1) && (id < 0x64 || id == 0x190 || id == 0x191)) {
            return 1;
        }
        if (flags & 0xC02) {
            return 1;
        }
        if (id >= GAME(0x9C, 0x9B) && id < 0xA0) {
            return 1;
        }
        if (id == 0x72) {
            return 1;
        }
        if (id == 0x198) {
            return 1;
        }
    }
    if (id >= 0x199 && id < 0x19B) {
        return 1;
    }
    if (id == 0x136 || id == 0x137 || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006B4A00(u32 flags, s32 id) {
    s32 var_at;
    s32 var_v0;
    s32 var_v0_2;

    u32 temp_v0;

    var_v0_2 = id < 0x199;
    if (!(D_0048BF60.unkC6 & 1)) {
        if (id == 0x13) {
            return 0;
        }
        if (flags & 1) {
            if (id >= 0x64) {
                if ((u32)(id - 0x190) >= 2) {
                    goto block_6;
                }
                goto block_7;
            }
            return 1;
        }
block_6:
        if (flags & 0xC02) {
block_7:
            return 1;
        }
        if (id >= 0x9B) {
            if (id < 0xA0) {
                goto block_25;
            }
            if (id == 0x72) {
                goto block_25;
            }
            if (id == 0x198) {
                goto block_25;
            }
            var_v0_2 = id < 0x199;
            goto block_18;
        }
        if (id == 0x72) {
            goto block_25;
        }
        if (id == 0x198) {
            goto block_25;
        }
        var_v0_2 = id < 0x199;
        goto block_18;

        return var_v0;
    }
block_18:
    temp_v0 = id - 0x136;
    if (var_v0_2 == 0) {
        var_at = temp_v0 < 2;
        if (id < 0x19B) {
            goto block_25;
        }
        goto block_22;
    }
    var_at = temp_v0 < 2;
block_22:
    if ((var_at != 0) || ((var_v0 = 0, ((id < 0x13A) == 0)) && (id < 0x13E))) {
block_25:
        var_v0 = 1;
    }
    return var_v0;
}
#endif
#endif

/* Its count is of uses ("... left") rather than of rounds. */
s32 func_006B4AE0(s32 id);
#ifdef NON_MATCHING   /* the pairs of ids are tested into at (sltiu) */
s32 func_006B4AE0(s32 id) {
    if ((id >= 0x198 && id < 0x19B) || id == 0x136 || id == 0x137 || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    if (id >= GAME(0x9C, 0x9B) && id < 0xA0) {
        return 1;
    }
    if (id == 0x72) {
        return 1;
    }
    if (id == 0x1D) {
        return 1;
    }
    return id == 0x1C;
}
#endif

/* a (ours) and b (being picked up) are the same item that stacks. */
s32 func_006B4B80(MenuItem *a, MenuItem *b);
#ifdef NON_MATCHING   /* the pairs of ids are tested into at (sltiu) */
s32 func_006B4B80(MenuItem *a, MenuItem *b) {
    if (b->flags == 0) {
        return 0;
    }
    if ((a->iflags & 2) && b->flags != 0 && (b->iflags & 2) && a->id == b->id) {
        return 1;
    }
    if ((a->id == 0x136 || a->id == 0x137 || (a->id >= 0x13A && a->id < 0x13E)) && a->id == b->id) {
        return 1;
    }
    if (a->id >= GAME(0x9C, 0x9B) && a->id < 0xA0 && a->id == b->id) {
        return 1;
    }
    if (a->id == 0x72 && a->id == b->id) {
        return 1;
    }
    return 0;
}
#endif

extern u16 D_0023B220[];        /* by panel: its name's x */
extern s16 D_006FF150[][2];     /* by panel: its two columns' x */
extern s16 D_0023B210[];        /* the rows' y */
extern u8 D_006FFC20[][2];      /* by character: ..., its extra slots + 1 */
extern s32 D_00723EB4[];

/* Panel place's name and item icons, for player; ours can show the extra slots instead. */
void func_006B4470(s32 player, s32 place);
#ifdef NON_MATCHING   /* first draft */
void func_006B4470(s32 player, s32 place) {
    DrawObjFull *o = &D_00476DD0[player];
    MenuItem *e = MW->items[player];
    MenuMark *a = &SCR.marks[0];
    MenuMark *b = &SCR.marks[1];
    s32 rows;
    s32 row;
    s32 col;
    s32 step;
    s32 n = 0;
    s32 marked;
    s32 extra = IM.extraPage == 1 && player == ME;

    func_001B4300(0xF);
    func_001B4370(0);
    func_001B4380(0x80808080);
    if (strlen(MW->names[player]) != 0) {
        func_001B4320(D_0023B220[place], 0x3A);
        func_001B43C0(MW->names[player]);
    }
    if (extra) {
        rows = (D_006FFC20[o->unkB98][1] - 1) / 2;
        e = &MW->extra[1];
        step = o->unkB98 == 7 ? 9 : 1;
    } else {
        rows = (MW->slots[player] + 1) / 2;
        step = 1;
    }
    func_001AE9C0(4, D_00723EB4[0]);
    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(0x80508080);
    if (!extra && player == MW->player) {
        a->on = 0;
        b->on = 0;
    }
    for (row = 0; row < rows; row++) {
        for (col = 0; col < 2; col++) {
            marked = 0;
            if (extra || player == MW->player) {
                if (n == MW->takeCursor) {
                    marked = 1;
                    a->on = 1;
                    a->player = player;
                    a->item = e;
                }
                if (!extra && MW->step == 2 && MW->otherCursor == n) {
                    marked = 1;
                    b->on = 1;
                    b->player = player;
                    b->item = e;
                }
            }
            func_006B4400(col, D_006FF150[place][n % 2], D_0023B210[n / 2], e, marked,
                          extra || player == MW->player);
            n++;
            if (!extra && col == 0 && (e->flags & 0x80)) {
                /* a two-slot item has the row */
                e++;
                break;
            }
            e += step;
        }
    }
    if (!extra) {
        func_006B4940(o);
    }
}
#endif

extern char D_0070DD80[];       /* the item's name's format */
extern char D_0070DD88[];       /* "%s%d": uses, rounds */
extern char D_0070DD90[];
extern char D_0070DDA8[];       /* the other item's name's */
extern char D_0070DDB0[];       /* between the two answers */
extern char D_0070DDB8[];       /* an empty slot */

/* The item page's texts: the item's name, count, what the buttons do with it, its description. */
void func_006B4C70(void);
#ifdef NON_MATCHING   /* first draft */
static void textAt(s32 y, u32 color) {
    func_001B4320(0x9A, y);
    func_001B4380(color);
}

#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006B4C70(void) {
    char buf[0x100];
    char num[0x100];
    MenuItem *p = &MW->pickup;
    MenuItem *e;
    s32 pick;
    s32 y = 0x14A;
    s32 k;

    if (MW->textDelay != 0) {
        MW->textDelay--;
        return;
    }
    func_001B4300(0x14);
    pick = p->flags & 1;
    e = IM.item;
    buf[0] = 0;
    if (func_006B49A0() == 1) {
        if (e != NULL) {
            if (e->flags & 1) {
                sprintf(buf, D_0070DD80, e->name);
            }
            textAt(0x14A, 0x80508080);
            func_001B43C0(buf);
        }
        return;
    }
    if (pick) {
        if (MW->room == 0) {
            return;
        }
        textAt(y, 0x80508080);
        sprintf(buf, D_0070DD80, p->name);
        func_001B43C0(buf);
        y += 0x14;
    }
    if (e == NULL) {
        return;
    }
    if ((e->flags & 1) && ACT[0] != MW->slots[MW->player]) {
        sprintf(buf, D_0070DD80, e->name);
        if (!pick && func_006B4A00(e->iflags, e->id) == 1) {
            textAt(y, 0x80808080);
            if (func_006B4AE0(e->id) == 1) {
                sprintf(num, D_0070DD88, func_001C0100(0x12), e->count);
            } else {
                sprintf(num, D_0070DD90, func_001C0100(0xD), e->count);
            }
            func_001B43C0(num);
        }
        if (IM.cur2Shown != 0) {
            textAt(y, 0x80508080);
            func_001B43C0(buf);
            if (IM.other != NULL) {
                sprintf(buf, D_0070DDA8, IM.other->name);
                textAt(y + 0x14, 0x80508080);
                func_001B43C0(buf);
                textAt(y + 0x14, 0x80808080);
                func_001B43C0(func_001C0100(IM.list == 9 ? 0x14 : 0x10));
            } else {
                textAt(y, 0x80808080);
                func_001B43C0(func_001C0100(IM.list == 9 ? 0x15 : 0x11));
            }
            return;
        }
        if (pick) {
            textAt(y, 0x80808080);
            if (SCR.combine != 0) {
                func_001B43C0(func_001C0100(9));
                if (D_0048BF60.unkB4[0] >= 2) {
                    if (SCR.combineSel == 0) {
                        func_001B43C0(func_001C0140(0));
                        func_001B43C0(D_0070DDB0);
                        func_001B4380(0x80000080);
                        func_001B43C0(func_001C0140(1));
                        func_001B4380(0x80808080);
                    } else {
                        func_001B4380(0x80000080);
                        func_001B43C0(func_001C0140(0));
                        func_001B4380(0x80808080);
                        func_001B43C0(D_0070DDB0);
                        func_001B43C0(func_001C0140(1));
                    }
                }
            } else {
                func_001B43C0(func_001C0100(func_006B4B80(e, p) != 0 ? 9 : 0xA));
            }
            textAt(y + 0x14, 0x80508080);
            func_001B43C0(buf);
        } else {
            textAt(y, 0x80508080);
            func_001B43C0(buf);
        }
    } else if (pick) {
        textAt(y, 0x80808080);
        func_001B43C0(func_001C0100(0xB));
    } else {
        textAt(y, 0x80508080);
        func_001B43C0(D_0070DDB8);
    }
    k = SCR.unk0[1];
    if ((k == 1 && SCR.unk0[2] == 0) || (k == 2 && (SCR.unk0[2] == 0 || SCR.unk0[2] == 2))) {
        if (e->flags != 0) {
            textAt(y + 0x28, 0x80808080);
            if (SCR.msgTimer == 0) {
                func_001B43C0(e->desc);
            }
        }
    }
    textAt(y, 0x80808080);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0070DD60[];
extern u8 D_0070DD70[];
extern u8 D_0070DDA0[];
extern s32 D_00720B84;
extern s32 D_00720B88;
extern u8 D_00720BA1;
extern u8 D_00720BA3;
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern s32 D_00723EE0;
extern u8 D_00723F96;
extern u8 D_00723F97;

void func_006B4C70(void) {
    u8 frame[0x250];
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_s1;
    s32 temp_s2;
    s32 var_a1;
    s32 var_s3;
    u8 *temp_a2;
    u8 *temp_s0;

    u8 temp_v1;

    temp_v1 = FIELD(D_0023BFBC, u8, 0x3073);
    if (temp_v1 != 0) {
        FIELD(D_0023BFBC, u8, 0x3073) = (u8)(temp_v1 - 1);
        return;
    }
    var_s3 = 0x14A;
    func_001B4300(0x14);
    temp_s0 = D_0023BFBC + 0x1CA0;
    temp_s2 = FIELD(D_0023BFBC, u8, 0x1CA0) & 1;
    if (func_006B49A0() != 1) {
        if (temp_s2 != 0) {
            if (FIELD(D_0023BFBC, u8, 0x306A) != 0) {
                func_001B4320(0x9A, 0x14A);
                func_001B4380(0x80508080);
                temp_a2 = temp_s0 + 8;
                if (temp_a2 == NULL) {
                    if (FIELD(temp_s0, u8, 0x4D) == 0) {
                        sprintf((char *)(frame + 0x150), (const char *)D_0070DD60, FIELD(temp_s0, u16, 2));
                    } else {
                        sprintf((char *)(frame + 0x150), (const char *)D_0070DD70, FIELD(temp_s0, u16, 2));
                    }
                } else {
                    sprintf((char *)(frame + 0x150), D_0070DD80, temp_a2);
                }
                func_001B43C0((const char *)((u8 *) (frame + 0x150)));
                var_s3 = 0x15E;
                goto block_11;
            }
        } else {
block_11:
            temp_s1 = D_00720B84;
            if (temp_s1 != 0) {
                if (FIELD(temp_s1, u8, 0) & 1) {
                    if (*D_00389740 != FIELD(&D_0023BFBC[FIELD(D_0023BFBC, u8, 5)], u8, 0x3109)) {
                        temp_a2_2 = temp_s1 + 8;
                        if (temp_a2_2 != 0) {
                            if (temp_a2_2 == 0) {
                                if (FIELD(temp_s1, u8, 0x4D) == 0) {
                                    sprintf((char *)(frame + 0x150), (const char *)D_0070DD60, FIELD(temp_s1, u16, 2));
                                } else {
                                    sprintf((char *)(frame + 0x150), (const char *)D_0070DD70, FIELD(temp_s1, u16, 2));
                                }
                            } else {
                                sprintf((char *)(frame + 0x150), D_0070DD80, temp_a2_2);
                            }
                            if ((temp_s2 == 0) && (func_006B4A00(FIELD(temp_s1, u32, 0x48), (s32)FIELD(temp_s1, u16, 2)) == 1)) {
                                func_001B4380(0x80808080);
                                func_001B4320(0x9A, var_s3);
                                if (func_006B4AE0((s32)FIELD(temp_s1, u16, 2)) == 1) {
                                    sprintf((char *)(frame + 0x50), D_0070DD88, F2_func_001C1710(0x12), FIELD(temp_s1, s16, 4));
                                } else {
                                    sprintf((char *)(frame + 0x50), D_0070DD90, F2_func_001C1710(0xD), FIELD(temp_s1, s16, 4));
                                }
                                func_001B43C0((const char *)((u8 *) (frame + 0x50)));
                            }
                        } else {
                            strcpy((char *)(frame + 0x150), (const char *)D_0070DDA0);
                        }
                        if (D_00720BA3 != 0) {
                            func_001B4320(0x9A, var_s3);
                            func_001B4380(0x80508080);
                            func_001B43C0((const char *)((u8 *) (frame + 0x150)));
                            if (D_00720B88 != 0) {
                                temp_a2_3 = D_00720B88 + 8;
                                if (temp_a2_3 != 0) {
                                    sprintf((char *)(frame + 0x150), D_0070DDA8, temp_a2_3);
                                    func_001B4320(0x9A, var_s3 + 0x14);
                                    func_001B4380(0x80508080);
                                    func_001B43C0((const char *)((u8 *) (frame + 0x150)));
                                    func_001B4320(0x9A, var_s3 + 0x14);
                                    func_001B4380(0x80808080);
                                    if (D_00720BA1 == 9) {
                                        func_001B43C0((const char *)F2_func_001C1710(0x14));
                                    } else {
                                        func_001B43C0((const char *)F2_func_001C1710(0x10));
                                    }
                                } else {
                                    goto block_34;
                                }
                            } else {
block_34:
                                func_001B4320(0x9A, var_s3);
                                func_001B4380(0x80808080);
                                if (D_00720BA1 == 9) {
                                    func_001B43C0((const char *)F2_func_001C1710(0x15));
                                } else {
                                    func_001B43C0((const char *)F2_func_001C1710(0x11));
                                }
                            }
                            return;
                        }
                        if (temp_s2 != 0) {
                            func_001B4320(0x9A, var_s3);
                            func_001B4380(0x80808080);
                            if (D_00723F96 != 0) {
                                func_001B43C0((const char *)F2_func_001C1710(9));
                                var_a1 = var_s3 + 0x14;
                                if ((s32)D_0048BF60.unkB4[0] >= 2) {
                                    if (D_00723F97 == 0) {
                                        func_001B43C0((const char *)F2_func_001C1770(0));
                                        func_001B43C0((const char *)D_0070DDB0);
                                        func_001B4380(0x80000080);
                                        func_001B43C0((const char *)F2_func_001C1770(1));
                                        func_001B4380(0x80808080);
                                    } else {
                                        func_001B4380(0x80000080);
                                        func_001B43C0((const char *)F2_func_001C1770(0));
                                        func_001B4380(0x80808080);
                                        func_001B43C0((const char *)D_0070DDB0);
                                        func_001B43C0((const char *)F2_func_001C1770(1));
                                    }
                                    goto block_47;
                                }
                            } else {
                                if (func_006B4B80((MenuItem *) temp_s1, (MenuItem *) temp_s0) != 0) {
                                    func_001B43C0((const char *)F2_func_001C1710(9));
                                } else {
                                    func_001B43C0((const char *)F2_func_001C1710(0xA));
                                }
block_47:
                                var_a1 = var_s3 + 0x14;
                            }
                            func_001B4320(0x9A, var_a1);
                            func_001B4380(0x80508080);
                            func_001B43C0((const char *)((u8 *) (frame + 0x150)));
                        } else {
                            func_001B4320(0x9A, var_s3);
                            func_001B4380(0x80508080);
                            func_001B43C0((const char *)((u8 *) (frame + 0x150)));
                        }
                        goto block_54;
                    }
                    goto block_51;
                }
block_51:
                func_001B4320(0x9A, var_s3);
                if (temp_s2 != 0) {
                    func_001B4380(0x80808080);
                    func_001B43C0((const char *)F2_func_001C1710(0xB));
                } else {
                    func_001B4380(0x80508080);
                    func_001B43C0((const char *)D_0070DDB8);
                }
block_54:
                if ((D_00720BE1 != 1) || (D_00720BE2 != 0)) {
                    if (D_00720BE1 == 2) {
                        if ((D_00720BE2 == 0) || (D_00720BE2 == 2)) {
                            goto block_59;
                        }
                    }
                } else {
block_59:
                    if ((FIELD(temp_s1, u8, 0) != 0) && ((temp_s1 + 0x54) != 0)) {
                        func_001B4320(0x9A, var_s3 + 0x28);
                        func_001B4380(0x80808080);
                        if (D_00723EE0 == 0) {
                            func_001B43C0((const char *)((u8 *)(temp_s1 + 0x54)));
                        }
                    }
                }
                func_001B4320(0x9A, var_s3);
                func_001B4380(0x80808080);
            }
        }
    } else if (D_00720B84 != 0) {
        if (FIELD(D_00720B84, u8, 0) & 1) {
            temp_a2_4 = D_00720B84 + 8;
            if (temp_a2_4 != 0) {
                if (temp_a2_4 == 0) {
                    if (FIELD(D_00720B84, u8, 0x4D) == 0) {
                        sprintf((char *)(frame + 0x150), (const char *)D_0070DD60, FIELD(D_00720B84, u16, 2));
                    } else {
                        sprintf((char *)(frame + 0x150), (const char *)D_0070DD70, FIELD(D_00720B84, u16, 2));
                    }
                } else {
                    sprintf((char *)(frame + 0x150), D_0070DD80, temp_a2_4);
                }
            } else {
                strcpy((char *)(frame + 0x150), (const char *)D_0070DDA0);
            }
        }
        func_001B4320(0x9A, 0x14A);
        func_001B4380(0x80508080);
        func_001B43C0((const char *)((u8 *) (frame + 0x150)));
    }
}
#endif
#endif
#endif

extern s16 D_006FEDC0[][2];     /* the slots' counts' places */
extern s16 D_006FEDA0[][2];     /* the "in hand" mark's */
extern char D_0070DDC8[];       /* a count's format */

/* Slot i's count, in small digits (without its leading zeros). */
void func_006B5330(s32 i, char *str) {
    MapSprite s;
    s32 on;
    s32 c;

    s.id = 0x65;
    s.unk2 = 0;
    s.unk3 = 0;
    s.x = D_006FEDC0[i][0];
    s.y = D_006FEDC0[i][1];
    s.w = 10;
    s.h = 16;
    for (on = 0; (c = *str) != 0; str++) {
        if (on || c != '0') {
            on = 1;
            s.id = (s8)c + 0x35;
            func_006B9650(&s, 1, -1);
        }
        s.x += 10;
    }
    if (!on) {
        s.x -= 10;
        s.id = 0x65;
        func_006B9650(&s, 1, -1);
    }
}

/* Slot i's item is in hand. */
void func_006B5440(s32 i) {
    MapSprite s;

    s.id = 0x12;
    s.unk2 = 0;
    s.unk3 = 0;
    s.x = D_006FEDA0[i][0];
    s.y = D_006FEDA0[i][1];
    s.w = 40;
    s.h = 16;
    func_006B9650(&s, 1, -1);
}

/* Our slots' counts and the item in hand. */
void func_006B54B0(s32 player);
#ifdef NON_MATCHING   /* first draft */
static void slotMarks(DrawObjFull *o, MenuItem *e, s32 i) {
    char buf[0x10];

    if (func_006B4A00(e->iflags, e->id) == 1) {
        sprintf(buf, D_0070DDC8, e->count);
        func_006B5330(i, buf);
    }
    if (o->unkC7C != 0 && e->index == o->unkC7C) {
        func_006B5440(i);
    }
}

#ifdef NON_MATCHING   /* first draft */
void func_006B54B0(s32 player) {
    DrawObjFull *o;
    MenuItem *e;
    char buf[0x10];
    s32 i;
    s32 k;
    s32 n;

    if (player != ME) {
        return;
    }
    o = &D_00476DD0[player];
    if (IM.extraPage == 0) {
        e = MW->items[player];
        for (i = 0; i < MW->slots[player]; i++, e++) {
            if (e->flags != 0) {
                slotMarks(o, e, i);
            }
        }
        if (MW->extra[0].flags != 0) {
            slotMarks(o, &MW->extra[0], i);
        }
    } else if (o->unkB98 == 7) {
        /* how many items each bag holds */
        e = &MW->extra[1];
        for (i = 0; i < 3; i++) {
            n = 0;
            for (k = 0; k < 9; k++, e++) {
                if (e->flags != 0) {
                    n++;
                }
            }
            if (n != 0) {
                sprintf(buf, D_0070DDC8, n);
                func_006B5330(i, buf);
            }
        }
    } else {
        e = &MW->extra[1];
        for (i = 0; i < MW->slots[player]; i++, e++) {
            slotMarks(o, e, i);
        }
    }
}
#endif
#endif

extern u8 *D_006FE520[];        /* the action lists (0xFF ends) */
extern MapSprite D_006FED70[2]; /* an action's frame, and the one under the cursor */
extern s16 D_006FED50[][2];     /* the actions' places */

/* The item's action list. */
void func_006B5740(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006B5740(void) {
    u8 *l;
    MapSprite bg;
    MapSprite cur;
    s32 i;

    if (IM.listShown == 0) {
        return;
    }
    l = D_006FE520[IM.list];
    if (l == NULL || MW->step >= 5) {
        return;
    }
    func_001B4300(0x10);
    func_001B4380(0x80808080);
    bg = D_006FED70[0];
    cur = D_006FED70[1];
    for (i = 0; *l != 0xFF; i++, l++) {
        bg.x = D_006FED50[i][0];
        bg.y = D_006FED50[i][1];
        func_006B9650(&bg, 1, -1);
        if (IM.choice == i) {
            cur.x = bg.x;
            cur.y = bg.y;
            func_006B9650(&cur, 1, -1);
        }
        func_001B4320(bg.x + 0x12, bg.y + 4);
        if (IM.list == 9 && *l == 4) {
            func_001B43C0(func_001C0120(0xB));
        } else {
            func_001B43C0(func_001C0120(*l - 1));
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006FED7C[];
extern u8 D_00720B82;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
s32 F2_func_001B6150(char *s);

void func_006B5740(void) {
    u8 frame[0xC0];
    MapSprite *var_a2;
    s16 *temp_v0;
    s16 temp_s0;
    s16 temp_s1;
    s16 temp_v1;
    s32 temp_s1_2;
    s32 temp_v0_2;
    s32 var_a1;
    s32 var_s5;
    s64 temp_s0_2;
    s64 var_v0;
    s8 *var_v0_2;
    u8 *var_a3;

    u8 *var_s4;

    if (D_00720BA0 != 0) {
        var_s4 = D_006FE520[D_00720BA1];
        if ((var_s4 != NULL) && ((s32)FIELD(D_0023BFBC, u8, 0x3038) < 5)) {
            func_001B4300(0x10);
            func_001B4380(0x80808080);
            var_s5 = 0;
            var_a3 = D_006FED7C;
            var_a2 = (MapSprite *)(frame + 0xA0);
            FIELD((frame + 0xB0), s64, 0) = (s64)FIELD(D_006FED70, s64, 0);
            var_a1 = 3;
            FIELD((frame + 0xB0), f32, 8) = (f32)FIELD(D_006FED70, f32, 8);
            do {
                var_a1 -= 1;
                temp_v1 = FIELD(var_a3, s16, 2);
                var_a2->id = FIELD(var_a3, s16, 0);
                var_a3 += 4;
                FIELD(var_a2, s16, 2) = temp_v1;
                var_a2 = (MapSprite *)((u8 *)var_a2 + 4);
            } while (var_a1 > 0);
            while (*var_s4 != 0xFF) {
                temp_v0 = D_006FED50[var_s5];
                temp_s1 = FIELD(temp_v0, s16, 0);
                temp_s0 = temp_v0[1];
                FIELD(frame, MapSprite, 0xB0).x = temp_s1;
                FIELD(frame, MapSprite, 0xB0).y = temp_s0;
                func_006B9650((MapSprite *)(frame + 0xB0), 1, -1);
                var_v0 = (s64)(s64)temp_s0 << 0x30;
                if (D_00720B82 == var_s5) {
                    FIELD(frame, MapSprite, 0xA0).x = temp_s1;
                    FIELD(frame, MapSprite, 0xA0).y = temp_s0;
                    func_006B9650((MapSprite *)(frame + 0xA0), 1, -1);
                    var_v0 = (s64)(s64)temp_s0 << 0x30;
                }
                temp_s0_2 = (s16)((s64)temp_s1);
                temp_s1_2 = (var_v0 >> 0x30) + 4;
                func_001B4320(temp_s0_2 + 0x12, temp_s1_2);
                if ((D_00720BA1 == 9) && (*var_s4 == 4)) {
                    var_v0_2 = (s8 *)F2_func_001C1740(0xB);
                } else {
                    var_v0_2 = (s8 *)F2_func_001C1740(*var_s4 - 1);
                }
                temp_v0_2 = 0x70 - (F2_func_001B6150((char *)var_v0_2) * 8);
                func_001B4320(temp_s0_2 + ((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), temp_s1_2);
                func_001B43C0((const char *)var_v0_2);
                var_s4 += 1;
                var_s5 += 1;
            }
        }
    }
}
#endif
#endif

/* The page's message, while its time lasts. */
void func_006B5930(void) {
    MapScreen *m = &SCR;

    if (SCR.msgTimer != 0) {
        func_001B4340(-2);
        func_001B4300(0x14);
        func_001B4380(0x80808080);
        func_001B4320(0x9A, 0x172);
        func_001B43C0(m->msg);
        m->msgTimer--;
        if (m->msgTimer == 0) {
            m->msg[0] = 0;
        }
    }
}

extern MapSprite D_006FEB60[];  /* a panel: its frame, ..., the face, the virus, the condition */
extern s16 D_006FEB30[][2];     /* the panels' places */
extern u32 D_006FEB40[];        /* the frame's colour by condition */
extern s16 D_006FEBB0[][2];     /* their slots' */
extern MapSprite D_006FEBC0[];  /* four slots, and the cursor on each */
extern MapSprite D_006FECA0[];
extern MapSprite D_006FEC00[];  /* eight */
extern MapSprite D_006FECE0[];
extern MapSprite D_006FEC70;    /* our special slot, and its cursor */
extern MapSprite D_006FEC7C;

/* Player's panel, at place. */
void func_006B5B60(s32 player, s32 place);
#ifdef NON_MATCHING   /* first draft */
void func_006B5B60(s32 player, s32 place) {
    DrawObjFull *o = &D_00476DD0[player];
    MapSprite s;
    MapSprite *t;
    MapSprite *c;
    u32 color = -1;
    s32 i;

    for (i = 0; D_006FEB60[i].id >= 0; i++) {
        s = D_006FEB60[i];
        s.x += D_006FEB30[place][0];
        s.y += D_006FEB30[place][1];
        switch (i) {
        case 0:
            color = D_006FEB40[IM.icon[player]];
            break;
        case 1:
            color = -1;
            break;
        case 2:
            if (o->unkBB4 != 0) {
                continue;
            }
            color = -1;
            s.id += o->unkB98;
            s.w = D_006FE570[s.id].w;
            s.h = D_006FE570[s.id].h;
            break;
        case 3:
            color = -1;
            s.id += IM.virus[player];
            if (s.id >= 0x79) {
                s.id = 0x78;
            }
            break;
        case 4:
            color = -1;
            s.id += IM.icon[player];
            s.w = D_006FE570[s.id].w;
            s.h = D_006FE570[s.id].h;
            break;
        }
        func_006B9650(&s, 1, color);
    }
    if (player != ME && (IM.dropped[player] == 1 || o->unkB98 == 6)) {
        t = D_006FEC00;
        c = D_006FECE0;
    } else {
        t = D_006FEBC0;
        c = D_006FECA0;
    }
    for (i = 0; t[i].id >= 0; i++) {
        s = t[i];
        s.x += D_006FEBB0[place][0];
        s.y += D_006FEBB0[place][1];
        func_006B9650(&s, 1, -1);
        if (IM.where != 1 && IM.curShown != 0 && player == MW->player && i == IM.cur.idx) {
            s = c[i];
            s.x += D_006FEBB0[place][0];
            s.y += D_006FEBB0[place][1];
            func_006B9650(&s, 1, -1);
        }
        if (IM.cur2Shown != 0 && player == MW->player && i == IM.cur2.idx) {
            s = c[i];
            s.x += D_006FEBB0[place][0];
            s.y += D_006FEBB0[place][1];
            func_006B9650(&s, 1, 0xFFFF0000);
        }
    }
    if (player == ME && IM.where != 1) {
        if (IM.curShown != 0 && player == MW->player && i == IM.cur.idx) {
            func_006B9650(&D_006FEC7C, 1, -1);
        }
        if (IM.cur2Shown != 0 && player == MW->player && i == IM.cur2.idx) {
            func_006B9650(&D_006FEC7C, 1, 0xFFFF0000);
        }
    }
    func_006B4470(player, place);
    if (player == ME && IM.extraPage != 1) {
        func_006B9650(&D_006FEC70, 1, -1);
        if (IM.where == 1) {
            func_006B9650(&D_006FEC7C, 1, -1);
        }
    }
}
#endif

extern RoomObjModel D_0039A3D0;
extern f32 D_00239D30;          /* 2 pi */
extern f32 D_00239D3C;          /* the model's x */
f32 func_005849B0(u16 id);
u16 func_00584A80(u16 id);
u16 func_00584B10(u16 id);
f32 func_00584BA0(u16 id);
void func_0018F7C0(f32 *m);
void func_0018F930(f32 s, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190570(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
s16 func_00342450(s16 id);

/* Sets item thing o up to show menu item e's model, turning. */
void func_006B6CA0(ItemObj *o, MenuItem *e, s32 roomItem, s32 a3);
#ifdef NON_MATCHING   /* first draft */
void func_006B6CA0(ItemObj *o, MenuItem *e, s32 roomItem, s32 a3) {
    f32 m[16];
    u16 id = e->id;
    f32 scale = func_005849B0(id);
    u16 rx = func_00584A80(id);
    u16 rz = func_00584B10(id);
    f32 y = func_00584BA0(id);
    s16 i;

    o->active = 1;
    o->unk1 = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = roomItem;
    o->draw = NULL;
    o->unk238 = 0xFF;
    func_0018F7C0(o->mat);
    o->model = func_00342450(id);
    o->flags = 0;
    if (o->model >= 0) {
        for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
            o->partOn[i] = 1;
            o->parts[i] = D_0039A3D0.world[o->model][i];
        }
    }
    func_0018F930(scale, o->mat);
    func_00190570(D_00239D30 * rx / 65536.0f, 0.0f, D_00239D30 * rz / 65536.0f, o->mat);
    func_0018F7C0(m);
    func_0018FB70(D_00239D30 * MW->spin / 65536.0f, m);
    func_00190DB0(o->mat, m);
    o->pos[0] = D_00239D3C;
    o->pos[1] = y - 27.0f;
    o->pos[2] = -100.0f;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = 0;
    o->scale[0] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[2] = 1.0f;
}
#endif

extern u8 D_006FFD00[];         /* the model's lights */
extern u8 D_006FFD68[];
extern u8 D_006FFDD0[];
s32 func_001A0170(u8 mode, u32 c);
void func_00345800(void);
void func_003424B0(void *obj);
void func_00345740(void);

/* The model of the item under the cursor (or being picked up). */
void func_006B6F00(void) {
    ItemObj o;
    MenuItem *e;

    if (MW->unk0 != 0) {
        return;
    }
    if (D_00476DD0[ME].unk54F == 9) {
        e = &MW->pickup;
    } else {
        e = IM.item;
    }
    if (e->flags == 0) {
        return;
    }
    func_001AE9C0(0x6C, 1);
    func_001A0170(0, 0);
    func_00345800();
    func_001AE9C0(0x63, 0);
    func_001AE9C0(0x67, -1);
    func_001AE9C0(0xE, -1);
    func_001AE9C0(0x5A, (s32)D_006FFD00);
    func_001AE9C0(0x5B, (s32)D_006FFD68);
    func_001AE9C0(0x5C, (s32)D_006FFDD0);
    func_006B6CA0(&o, e, e->room != 0, 0);
    func_003424B0(&o);
    func_00345740();
}

extern MapSprite D_006FEA80[5]; /* the page's background */
extern MapSprite D_006FE9F0[];  /* its frame */
extern MapSprite D_006FEAD0[];  /* the menu's tabs, the last the cursor on them */
extern MapSprite D_006FEDE0;
extern s16 D_0023B208[3];        /* the cursor's x by tab */

/* Draws the item page. */
void func_006B60E0(void) {
    MapSprite s;
    s32 i;
    MapSprite *t;
    s16 *w;
    s16 *h;
    s32 n;
    MapTile *k;

    if (MW->player == 0xFF) {
        return;
    }
    i = 0;
    t = D_006FEA80;
    w = &s.w;
    h = &s.h;
    for (; i < 5; i++) {
        s = *t++;
        if (i == 3 || i == 4) {
            s.id += IM.icon[ME];
            k = &D_006FE570[s.id];
            *w = k->w;
            *h = k->h;
            func_006B9650(&s, 1, 0x80FFFFFF);
        } else {
            func_006B9650(&s, 1, -1);
        }
    }
    func_006B9650(D_006FE9F0, func_006B5B30(D_006FE9F0), -1);
    t = D_006FEAD0;
    n = func_006B5B30(t) - 1;
    func_006B9650(t, n, -1);
    t += n;
    s = *t;
    s.x = D_0023B208[0];
    func_006B9650(&s, 1, -1);
    func_006B9650(&D_006FEDE0, 1, -1);
    for (i = 0; i < 4; i++) {
        if (D_0023BFBC[0x14 + i] != 0xFF) {
            func_006B5B60(D_0023BFBC[0x14 + i], i);
        }
    }
    func_006B5740();
    func_006A8C90();
    func_006B54B0(ME);
    func_006B4C70();
    func_006B5930();
    func_006B7020();
    if (SCR.unk33B4 != 0) {
        func_006B6F00();
    }
}

/* Characters from to to - 1 of text (bytes inverted) into d. */
void func_006B6330(char *d, char *text, s32 from, s32 to) {
    char buf[0x100];
    s32 n = to - from;

    memcpy(buf, text + from, n);
    buf[n] = 0;
    func_006AB960(buf, d);
}

extern MapSprite D_006FF060[];  /* the lists' frame */
extern s16 D_006FF160[];        /* their rows' y */
extern MapSprite D_006FF170;    /* more above, more below */
extern MapSprite D_006FF17C;
extern MapSprite D_006FF188;    /* the page before, the next */
extern MapSprite D_006FF194;
extern MapSprite D_006FF1B0[3]; /* the row under the cursor */
extern s16 D_006FF1E0[];        /* its y by row */
extern char D_0070DDF8[];       /* the title's format */
extern char D_0070DE00[];       /* "%d/%d" */
extern u16 D_0048BE02[];        /* the special items found */
extern s32 D_0023BFB4;          /* the files' texts */

#ifdef NON_MATCHING
/* What the two lists' pages share: the tabs (the cursor on tab), the frame. */
static void listFrame(s32 tab) {
    MapSprite s;
    s32 n;

    func_001B4300(0x14);
    func_001B4380(0x80808080);
    n = func_006B5B30(D_006FEAD0) - 1;
    func_006B9650(D_006FEAD0, n, -1);
    s = D_006FEAD0[n];
    s.x = D_0023B208[tab];
    func_006B9650(&s, 1, -1);
    func_006B9650(D_006FF060, func_006B5B30(D_006FF060), -1);
}

/* The bar on the cursor's row. */
static void listCursor(void) {
    MapSprite s;
    s32 i;

    for (i = 0; i < 3; i++) {
        s = D_006FF1B0[i];
        s.y = D_006FF1E0[MW->row];
        func_006B9650(&s, 1, -1);
    }
}

static void textOrNone(const char *s) {
    if (s != NULL) {
        func_001B43C0(s);
    }
}
#endif

/* The file being read: its title, the page's number, its text ("<c1>" colours it, "<c0>" ends
   that). */
void func_006B6380(void);
#ifdef NON_MATCHING   /* first draft (the original's text loop runs on past the end) */
void func_006B6380(void) {
    char buf[0x100];
    char txt[0x100];
    char *c;
    char *q;
    s32 size = D_00306590.unk3D != 0 ? 0x12 : 0x14;
    s32 *p = &MW->pageOfs[MW->page];
    s32 start = p[0];
    s32 end = MW->page == MW->pages - 1 ? MW->textEnd - D_0023BFB4 : p[1];
    s32 n = end - start;
    s32 x;
    s32 y;

    if ((u32)n >= 0x100) {
        return;
    }
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4370(0);
    func_001B4300(size);
    func_001B4320(0x90, 0x88);
    sprintf(buf, D_0070DDF8, MW->fileName);
    func_001B43C0(buf);
    x = 0x1D8;
    if (D_00306590.unk3D != 0) {
        func_001B4300(size - 2);
        y = 0x78;
    } else {
        func_001B4300(size);
        y = 0x80;
    }
    sprintf(buf, D_0070DE00, MW->page + 1, MW->pages);
    if ((s32)strlen(buf) - 3 > 0) {
        x -= ((s32)strlen(buf) - 3) * (size / 2);
    }
    func_001B4320(x, y);
    func_001B43C0(buf);

    memcpy(buf, (char *)(D_0023BFB4 + start), n);
    buf[n] = 0;
    func_001B4300(size);
    x = D_00306590.unk3D != 0 ? 0x80 : 0x8C;
    y = 0xB8;
    func_006AB960(buf, txt);
    func_001B4320(x, y);
    func_001B4380(0x80808080);
    q = buf;
    for (c = txt; *c != 0;) {
        if (*c == '\n') {
            *q = 0;
            func_001B43C0(buf);
            q = buf;
            y += size;
            func_001B4320(x, y);
            c++;
        } else if (*c == '<' && c[1] == 'c' && c[3] == '>') {
            *q = 0;
            func_001B43C0(buf);
            q = buf;
            func_001B4380(c[2] == '0' ? 0x80808080 : 0x80008000);
            c += 4;
        } else {
            *q++ = *c++;
        }
    }
    *q = 0;
    func_001B43C0(buf);
    if (MW->page != 0) {
        func_006B9650(&D_006FF188, 1, -1);
    }
    if (MW->page != MW->pages - 1) {
        func_006B9650(&D_006FF194, 1, -1);
    }
}
#endif

/* Draws the files' page: their list, or the one being read. */
void func_006B66F0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006B66F0(void) {
    char buf[0x100];
    u8 *text;
    s32 *p;
    s16 *y = D_006FF160;
    s32 row = 0;
    s32 n;
    s32 i;

    listFrame(2);
    if (SCR.unk0[0] == 3) {
        func_006A72F0(MW->filePic);
        func_006A8D90();
        func_006B6380();
        return;
    }
    text = (u8 *)D_0023BFB4;
    if (text == NULL) {
        return;
    }
    func_001B4300(0x14);
    n = *(s32 *)text;
    p = (s32 *)text + 1;
    for (i = 0; i < n; i++, p = (s32 *)(text + p[0])) {
        if (func_001B6980() == 0 && func_005409B0(i) == 0) {
            continue;
        }
        if (row >= MW->top) {
            if (row > MW->top + 5) {
                break;
            }
            func_006B6330(buf, (char *)text, p[2], p[3]);
            func_001B4320(0x90, *y++);
            func_001B43C0(buf);
            if (row == MW->row + MW->top) {
                listCursor();
            }
        }
        row++;
    }
    if (MW->top != 0) {
        func_006B9650(&D_006FF170, 1, -1);
    }
    if (row < MW->count && row != 0) {
        func_006B9650(&D_006FF17C, 1, -1);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_0023B20C;
extern s32 F2_D_0076A6B8;

void func_006B66F0(void) {
    u8 frame[0x1A0];
    MapSprite *var_a1;
    MapSprite *var_a1_2;
    MapSprite *var_s0;
    s16 *var_s1;
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_v0;
    s16 temp_v0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0_2;
    s32 var_s2_2;
    s32 var_s4;
    s32 var_v1;
    u8 *var_a2;

    u8 *var_s2;

    func_001B4300(0x14);
    func_001B4380(0x80808080);
    temp_s1 = func_006B5B30(D_006FEAD0) - 1;
    func_006B9650(D_006FEAD0, temp_s1, -1);
    var_a1 = (MapSprite *)(frame + 0x190);
    var_a0 = 3;
    var_s0 = &D_006FEAD0[temp_s1];
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_s0, s16, 2);
        var_a1->id = var_s0->id;
        var_s0 = (MapSprite *)((u8 *)var_s0 + 4);
        FIELD(var_a1, s16, 2) = temp_v0;
        var_a1 = (MapSprite *)((u8 *)var_a1 + 4);
    } while (var_a0 > 0);
    FIELD(frame, MapSprite, 0x190).x = D_0023B20C;
    func_006B9650((MapSprite *)(frame + 0x190), 1, -1);
    func_006B9650(D_006FF060, func_006B5B30(D_006FF060), -1);
    if (D_00720BE0.unk0[0] == 3) {
        func_006A72F0((s32)FIELD(D_0023BFBC, u8, 0x3108));
        func_006A8D90();
        func_006B6380();
        return;
    }
    if (F2_D_0076A6B8 != 0) {
        temp_s2 = D_0023BFB4;
        temp_s3 = temp_s2;
        if (temp_s2 != 0) {
            func_001B4300(0x14);
            temp_s6 = FIELD(temp_s2, s32, 0);
            var_s1 = D_006FF160;
            var_s4 = 0;
            var_s0_2 = 0;
            var_s2 = (u8 *)(temp_s2 + 4);
loop_18:
            if (var_s0_2 < temp_s6) {
                temp_s5 = FIELD(var_s2, s32, 0);
                if ((func_001B6980() != 0) || (func_005409B0((u32)var_s0_2) != 0)) {
                    temp_a0 = FIELD(D_0023BFBC, s16, 0x307C);
                    if (var_s4 >= temp_a0) {
                        if ((temp_a0 + 5) >= var_s4) {
                            func_006B6330((char *)(frame + 0x90), (char *)temp_s3, FIELD(var_s2, s32, 8), FIELD(var_s2, s32, 0xC));
                            temp_a1 = *var_s1;
                            var_s1 = (s16 *)((u8 *)var_s1 + 2);
                            func_001B4320(0x90, (s32)temp_a1);
                            func_001B43C0((const char *)((u8 *) (frame + 0x90)));
                            var_s2_2 = 0;
                            if (var_s4 == (FIELD(D_0023BFBC, u8, 0x3076) + FIELD(D_0023BFBC, s16, 0x307C))) {
                                var_v1 = 0 * 2;
                                do {
                                    var_a1_2 = (MapSprite *)(frame + 0x190);
                                    var_a0_2 = 3;
                                    var_a2 = (u8 *)D_006FF1B0 + ((var_v1 + var_s2_2) * 4);
loop_14:
                                    var_a0_2 -= 1;
                                    temp_v0_2 = FIELD(var_a2, s16, 2);
                                    var_a1_2->id = FIELD(var_a2, s16, 0);
                                    var_a2 = (u8 *)((u8 *)var_a2 + 4);
                                    FIELD(var_a1_2, s16, 2) = temp_v0_2;
                                    var_a1_2 = (MapSprite *)((u8 *)var_a1_2 + 4);
                                    if (var_a0_2 > 0) {
                                        goto loop_14;
                                    }
                                    FIELD(frame, MapSprite, 0x190).y = D_006FF1E0[FIELD(D_0023BFBC, u8, 0x3076)];
                                    func_006B9650((MapSprite *)(frame + 0x190), 1, -1);
                                    var_s2_2 += 1;
                                    var_v1 = var_s2_2 * 2;
                                } while (var_s2_2 < 3);
                            }
                            var_s4 += 1;
                            var_s2 = (u8 *)(temp_s3 + temp_s5);
                            var_s0_2 += 1;
                            goto loop_18;
                        }
                    } else {
                        var_s4 += 1;
                        var_s2 = (u8 *)(temp_s3 + temp_s5);
                        var_s0_2 += 1;
                        goto loop_18;
                    }
                } else {
                    var_s2 = (u8 *)(temp_s3 + temp_s5);
                    var_s0_2 += 1;
                    goto loop_18;
                }
            }
            if (FIELD(D_0023BFBC, s16, 0x307C) != 0) {
                func_006B9650(&D_006FF170, 1, -1);
            }
            if ((var_s4 < FIELD(D_0023BFBC, s16, 0x307A)) && (var_s4 != 0)) {
                func_006B9650(&D_006FF17C, 1, -1);
            }
        }
    }
}
#endif
#endif

/* Draws the special items' page: their list, or the one being read. */
void func_006B8670(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006B8670(void) {
    s16 *y = D_006FF160;
    s32 row = 0;
    s32 i;

    listFrame(1);
    if (SCR.unk0[0] == 3) {
        i = MW->row + MW->top;
        if (func_001B6980() == 0) {
            i = D_0048BE02[i];
        }
        func_001B4300(0x14);
        func_001B4380(0x80808080);
        func_001B4320(0x8C, 0x8C);
        textOrNone(func_006AB9D0(i));
        func_001B4320(0x8C, 0xB4);
        textOrNone(func_006ABA20(i));
    } else {
        if (MW->count == 0) {
            return;
        }
        func_001B4300(0x14);
        for (i = MW->top; i < MW->count; i++, row++) {
            if (row >= 6) {
                continue;
            }
            func_001B4320(0x90, *y++);
            textOrNone(func_006AB9D0(func_001B6980() != 0 ? i : D_0048BE02[i]));
            if (row == MW->row) {
                listCursor();
            }
        }
        if (MW->top != 0) {
            func_006B9650(&D_006FF170, 1, -1);
        }
        if (row >= 7) {
            func_006B9650(&D_006FF17C, 1, -1);
        }
    }
    func_006B5A20();
    func_001AE9C0(0x6C, 1);
    func_001AE430(4, 5);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_0023B20A;

void func_006B8670(void) {
    u8 frame[0x80];
    MapSprite *var_a1;
    MapSprite *var_a1_2;
    MapSprite *var_s0;
    s16 *var_s1;
    s16 temp_a1;
    s16 temp_s0;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_s3;
    s32 temp_s1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_at;
    s32 var_s2;
    s32 var_s4;
    s32 var_v1;
    u16 var_s0_2;

    u8 *var_a2;

    func_001B4300(0x14);
    func_001B4380(0x80808080);
    temp_s1 = func_006B5B30(D_006FEAD0) - 1;
    func_006B9650(D_006FEAD0, temp_s1, -1);
    var_a1 = (MapSprite *)(frame + 0x70);
    var_a0 = 3;
    var_s0 = &D_006FEAD0[temp_s1];
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_s0, s16, 2);
        var_a1->id = var_s0->id;
        var_s0 = (MapSprite *)((u8 *)var_s0 + 4);
        FIELD(var_a1, s16, 2) = temp_v0;
        var_a1 = (MapSprite *)((u8 *)var_a1 + 4);
    } while (var_a0 > 0);
    FIELD(frame, MapSprite, 0x70).x = D_0023B20A;
    func_006B9650((MapSprite *)(frame + 0x70), 1, -1);
    func_006B9650(D_006FF060, func_006B5B30(D_006FF060), -1);
    if (D_00720BE0.unk0[0] == 3) {
        var_s0_2 = FIELD(D_0023BFBC, u8, 0x3076) + FIELD(D_0023BFBC, s16, 0x307C);
        if (func_001B6980() == 0) {
            var_s0_2 = D_0048BE02[var_s0_2];
        }
        func_001B4300(0x14);
        func_001B4380(0x80808080);
        func_001B4320(0x8C, 0x6C);
        func_001B43C0((const char *)((u8 *)(func_006AB9D0((s32)var_s0_2))));
        func_001B4320(0x8C, 0x94);
        func_001B43C0((const char *)((u8 *)(func_006ABA20((s32)var_s0_2))));
        goto block_24;
    }
    if (FIELD(D_0023BFBC, s16, 0x307A) != 0) {
        func_001B4300(0x14);
        var_s1 = D_006FF160;
        var_s4 = 0;
        temp_s0 = FIELD(D_0023BFBC, s16, 0x307A);
        var_s3 = FIELD(D_0023BFBC, s16, 0x307C);
        while (var_s3 < temp_s0) {
            if ((var_s4 < 6) && (var_s3 < temp_s0)) {
                temp_a1 = *var_s1;
                var_s1 = (s16 *)((u8 *)var_s1 + 2);
                func_001B4320(0x90, (s32)temp_a1);
                if (func_001B6980() != 0) {
                    func_001B43C0((const char *)((u8 *)(func_006AB9D0((s32)var_s3))));
                } else {
                    func_001B43C0((const char *)((u8 *)(func_006AB9D0((s32)FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s3 * 2)), u16, 0x12F6)))));
                }
                var_s2 = 0;
                if (var_s4 == FIELD(D_0023BFBC, u8, 0x3076)) {
                    var_v1 = 0 * 2;
                    do {
                        var_a1_2 = (MapSprite *)(frame + 0x70);
                        var_a0_2 = 3;
                        var_a2 = (u8 *)D_006FF1B0 + ((var_v1 + var_s2) * 4);
loop_16:
                        var_a0_2 -= 1;
                        temp_v0_2 = FIELD(var_a2, s16, 2);
                        var_a1_2->id = FIELD(var_a2, s16, 0);
                        var_a2 = (u8 *)((u8 *)var_a2 + 4);
                        FIELD(var_a1_2, s16, 2) = temp_v0_2;
                        var_a1_2 = (MapSprite *)((u8 *)var_a1_2 + 4);
                        if (var_a0_2 > 0) {
                            goto loop_16;
                        }
                        FIELD(frame, MapSprite, 0x70).y = D_006FF1E0[FIELD(D_0023BFBC, u8, 0x3076)];
                        func_006B9650((MapSprite *)(frame + 0x70), 1, -1);
                        var_s2 += 1;
                        var_v1 = var_s2 * 2;
                    } while (var_s2 < 3);
                }
            }
            var_s4 += 1;
            var_s3 += 1;
        }
        var_at = var_s4 < 7;
        if (FIELD(D_0023BFBC, s16, 0x307C) != 0) {
            func_006B9650(&D_006FF170, 1, -1);
            var_at = var_s4 < 7;
        }
        if (var_at == 0) {
            func_006B9650(&D_006FF17C, 1, -1);
        }
block_24:
        func_006B5A20();
        func_001AE9C0(0x6C, 1);
        func_001AE430(4, 5);
    }
}
#endif
#endif

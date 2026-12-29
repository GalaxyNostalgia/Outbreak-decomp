#include "common.h"

/* NETAQ.BIN: who the others are, and the story of a match for the screen after it: each thing that happened (kind 2), and the rooms
   between (kind 1), as one to three lines of text. */

typedef struct {
    u32 time;           /* 0x0: in 1/1800 s */
    u16 what;           /* 0x4 (a room's number, for kind 1) */
    u8 kind;            /* 0x6: 1 a place, 2 a deed, 0 the end */
    u8 unk7[3];
    u16 place;          /* 0xA */
    u16 arg;            /* 0xC: an item, or who */
    u16 arg2;           /* 0xE */
} Deed;

typedef struct {
    s8 used;            /* 0x00 */
    s8 num;             /* 0x01: his character */
    s8 unk2;
    s8 unk3;
    s8 other;           /* 0x04: not one of the eight: his number in a table */
    s8 kind;            /* 0x05 */
    u8 unk6[2];
    char id[8];         /* 0x08 */
    char name[0x14];    /* 0x10 */
} Player;               /* 0x24 */

typedef struct {
    u16 kind;           /* 999: the end */
    u8 num;
    u8 unk3[9];
} OtherKind;

typedef struct {
    s8 used;
    char id[7];
    char name[0x28];
} Known;                /* 0x30: (the names begin at its start) */

/* What is told of our match (0xC8). */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[4];
    u16 shots[16];      /* 0x1C: by weapon */
    u16 hits[16];       /* 0x3C */
    s32 best[16];       /* 0x5C */
    u8 unk9C[16];
    u16 unkAC[5];
    u16 unkB6;
    u8 share[9];        /* 0xB8: percent */
    u8 unkC1;
    u8 rate;            /* 0xC2 */
    u8 mean;            /* 0xC3 */
    u8 share2[4];       /* 0xC4 */
} Summary;

typedef struct {
    u16 shots;          /* 0x00 */
    u16 hits;           /* 0x02 */
    u32 times[4][2];    /* 0x04 */
    u8 unk24[0x94 - 0x24];
    u8 unk94;
    u8 unk95[0x98 - 0x95];
} Weapon;               /* 0x98 */

typedef struct {
    u8 unk0[0x6CC];
    s32 unk6CC;
    s32 unk6D0;
    Weapon weapon[48];  /* 0x06D4 */
} Records;

extern Records D_00301D60;
extern Player D_008B4BB0[4];
extern Deed D_008B4C40[0x80];
extern s32 D_008B910C;
extern s8 D_00824640[];         /* a deed's lines */
extern OtherKind D_00358F00[];
extern Known D_0035E270[50];
extern u8 D_0023C280;
extern u32 D_0023C284;
extern s32 D_0023C288;
extern u8 D_002F88B6;
extern char D_00824BC8[];
extern char D_00824BE0[];
extern char D_00824BF8[];
extern char D_00824C08[];
extern char D_00824C10[];
extern char D_00824C30[];
extern char D_00824C50[];
extern char D_00824C70[];
extern char D_00824C90[];
extern char D_00824CB0[];
extern char D_00824CD0[];
extern char D_00824D00[];
extern char D_00824D20[];
extern char D_00824D30[];
extern char D_00824D50[];
extern char D_00824D70[];
extern char D_00824D90[];
extern char D_00824DB0[];
extern char D_00824DC8[];
extern char D_00824DE0[];
extern char D_00824E00[];
extern char D_00824E20[];
extern char D_00824E40[];
extern char D_00824E60[];
extern char D_00824E80[];
extern char D_00824EA0[];
extern char D_00824EC0[];
extern char D_00824EF0[];
extern char D_00824F10[];
extern char D_00824F40[];
extern char D_00824F60[];
extern char D_00824F90[];
extern char D_00824FC0[];
extern char D_00824FE0[];
extern char D_00825000[];
extern char D_00825020[];
extern char D_00825050[];
extern char D_00825080[];
extern char D_008250A0[];
extern char D_008250C0[];
extern char D_008250E0[];
extern char D_00825110[];
extern char D_00825130[];
extern char D_00825160[];
extern char D_00825180[];
extern char D_008251A0[];
extern char D_008251C0[];
extern char D_008251E0[];
extern char D_00825210[];
extern char D_00825230[];
extern char D_00825240[];
extern char D_00825260[];
extern char D_00825280[];
extern char D_008252A0[];
extern char D_008252C0[];
extern char D_008252E0[];
extern char D_00825300[];
extern char D_00825320[];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
s32 sprintf(char *d, const char *f, ...);
char *strcpy(char *d, const char *s);
s32 strncmp(const char *a, const char *b, u32 n);
char *func_001C0160(s32 i);
char *func_001C02A0(s32 a, s32 room);
void func_0034D120(u8 who, s32 *p);
char *func_00599C80(u16 place);       /* (NETWK.BIN: the screens after a match) */
char *func_00599D00(u16 item);

void func_00822F90(Deed *e, char *a);
void func_00823050(Deed *e, char *a, char *b, char *c);
void func_00823EE0(char *d, u16 place);
s32 func_00823F60(u8 num);

#define R(type, o) FIELD(&D_00301D60, type, o)

void func_00822A30(Summary *s);
#ifdef NON_MATCHING   /* first draft */
void func_00822A30(Summary *s) {
    s32 shots = 0;
    s32 hits = 0;
    s32 sum = 0;
    s32 i;
    s32 k;
    s32 n;
    u32 best;
    u32 t;

    for (i = 0; i < 48; i++) {
        shots += D_00301D60.weapon[i].shots;
        hits += D_00301D60.weapon[i].hits;
    }
    for (i = 0; i < 4; i++) {
        sum += R(s32, 0x2378 + i * 4);
    }
    s->unk0 = R(s32, 0x6CC);
    s->unk4 = R(s32, 0x41B4);
    for (i = 0; i < 9; i++) {
        s->share[i] = 0;
    }
    if (shots != 0) {
        for (i = 0; i < 9; i++) {
            s->share[i] = R(u16, 0x239C + i * 2) * 100 / shots;
        }
    }
    s->unk8 = R(s32, 0x6D0);
    s->rate = 0;
    if (shots != 0) {
        s->rate = hits * 100 / shots;
    }
    func_0034D120(0, s->unkC);
    s->mean = 0;
    if (shots != 0) {
        s->mean = R(u32, 0x2374) / (u32)shots;
    }
    s->unkB6 = R(u16, 0x2388);
    if (sum != 0) {
        for (i = 0; i < 4; i++) {
            s->share2[i] = (u32)(R(s32, 0x2378 + i * 4) * 100) / (u32)sum;
        }
    }
    s->unkAC[0] = R(u16, 0x238A);
    s->unkAC[1] = R(u16, 0x238C);
    s->unkAC[2] = R(u16, 0x238E);
    s->unkAC[3] = R(u16, 0x2390);
    s->unkAC[4] = R(u16, 0x2392);
    for (i = 0; i < 16; i++) {
        best = 0;
        for (k = 0; k < 4; k++) {
            for (n = 0; n < 2; n++) {
                t = D_00301D60.weapon[i].times[k][n];
                if (t != 0) {
                    if (best == 0) {
                        best = t;
                    } else if (t < best) {
                        best = t;
                    }
                }
            }
        }
        s->best[i] = best;
    }
    for (i = 0; i < 16; i++) {
        s->unk9C[i] = D_00301D60.weapon[i].unk94;
    }
    for (i = 0; i < 16; i++) {
        s->shots[i] = D_00301D60.weapon[i].shots;
        s->hits[i] = D_00301D60.weapon[i].hits;
    }
}
#endif

void func_00822D40(u32 n);
#ifdef NON_MATCHING   /* first draft */
void func_00822D40(u32 n) {
    if (n >= 1000000000) {
        n = 999999999;
    }
    D_0023C284 = n;
}
#endif

void func_00822D60(s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_00822D60(s32 n) {
    D_0023C288 = n;
    D_0023C288 = D_0023C288 < 0 ? 0 : D_0023C288 >= 0x405F76F9 ? 0x405F76F8 : D_0023C288;
}
#endif

void func_00822DA0(s32 *a, u32 *b) {
    *a = D_0023C288;
    *b = D_0023C284;
}

void func_00822DC0(Deed *d) {
    memcpy(d, D_008B4C40, sizeof(D_008B4C40));
}

/* How many lines the story has. */
s32 func_00822DD0(Deed *e) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 0x80; i++, e++) {
        switch (e->kind) {
        case 1:
            n++;
            break;
        case 2:
            n += D_00824640[e->what];
            break;
        default:
            i = 0x80;
            break;
        }
    }
    return n;
}

/* Its line number line. */
void func_00822E40(Deed *e, u16 line, char *d);
#ifdef NON_MATCHING   /* first draft */
void func_00822E40(Deed *e, u16 line, char *d) {
    char c[0x40];
    char b[0x40];
    char a[0x40];
    s32 n = 0;
    s32 left = line;
    s32 to = left;

    do {
        switch (e->kind) {
        case 1:
            func_00822F90(e, a);
            n++;
            if (left > 0) {
                left--;
            }
            break;
        case 2:
            func_00823050(e, a, b, c);
            n += D_00824640[e->what];
            if (left >= D_00824640[e->what]) {
                left -= D_00824640[e->what];
            }
            break;
        default:
            *d = 0;
            return;
        }
        e++;
    } while (n - 1 < to);
    switch (left) {
    case 0:
        strcpy(d, a);
        break;
    case 1:
        strcpy(d, b);
        break;
    case 2:
        strcpy(d, c);
        break;
    default:
        *d = 0;
        break;
    }
}
#endif

#define CLOCK \
    t = e->time; \
    min = t / 108000; \
    t -= min * 108000; \
    if (min >= 100) { \
        min = 99; \
    }

#ifdef NON_MATCHING   /* first draft */
void func_00822F90(Deed *e, char *a) {
    u32 t;
    u16 min;

    CLOCK
    sprintf(a, D_00824BC8, min, (u16)(t / 1800), func_001C02A0(D_002F88B6, e->what));
}
#endif

#define PLACE(d) \
    func_00823EE0(at, e->place); \
    sprintf(d, D_00824BF8, at);
#define LAST sprintf(c, D_00824C08);
#define BY(who, other, one) \
    if (func_00823F60(who)) { \
        sprintf(b, other); \
    } else { \
        sprintf(b, one, func_001C0160(who)); \
    }

/* A deed's lines. */
#ifdef NON_MATCHING   /* first draft */
void func_00823050(Deed *e, char *a, char *b, char *c) {
    char at[0x40];
    u32 t;
    u16 min;
    u16 sec;

    CLOCK
    sec = t / 1800;
    switch (e->what) {
    case 1:
        sprintf(a, D_00824BE0, min, sec, func_00599D00(e->arg));
        PLACE(b)
        LAST
        break;
    case 2:
        sprintf(a, D_00824BE0, min, sec, func_00599D00(e->arg));
        PLACE(b)
        LAST
        break;
    case 3:
        sprintf(a, D_00824C10, min, sec, func_00599D00(e->arg));
        PLACE(b)
        LAST
        break;
    case 4:
        sprintf(a, D_00824C30, min, sec, func_00599D00(e->arg));
        PLACE(b)
        LAST
        break;
    case 5:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_00824C50, min, sec);
        } else {
            sprintf(a, D_00824C70, min, sec, func_001C0160(e->arg));
        }
        PLACE(b)
        LAST
        break;
    case 6:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_00824C90, min, sec);
        } else {
            sprintf(a, D_00824CB0, min, sec, func_001C0160(e->arg));
        }
        PLACE(b)
        LAST
        break;
    case 7:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_00824CD0, min, sec);
        } else {
            sprintf(a, D_00824D00, min, sec, func_001C0160(e->arg));
        }
        sprintf(b, D_00824D20);
        PLACE(c)
        break;
    case 8:
        sprintf(a, D_00824D30, min, sec);
        BY(e->arg, D_00824D50, D_00824D70)
        PLACE(c)
        break;
    case 9:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_00824D90, min, sec);
        } else {
            sprintf(a, D_00824DB0, min, sec, func_001C0160(e->arg));
        }
        sprintf(b, D_00824D20);
        PLACE(c)
        break;
    case 10:
        sprintf(a, D_00824DC8, min, sec, func_00599D00(e->arg));
        BY(e->arg2, D_00824DE0, D_00824E00)
        PLACE(c)
        break;
    case 11:
        sprintf(a, D_00824DC8, min, sec, func_00599D00(e->arg));
        BY(e->arg2, D_00824E20, D_00824E40)
        PLACE(c)
        break;
    case 14:
        sprintf(a, D_00824E60, min, sec);
        BY(e->arg, D_00824D50, D_00824D70)
        PLACE(c)
        break;
    case 15:
        sprintf(a, D_00824E80, min, sec);
        PLACE(b)
        LAST
        break;
    case 16:
        sprintf(a, D_00824EA0, min, sec);
        PLACE(b)
        LAST
        break;
    case 17:
        sprintf(a, D_00824EC0, min, sec);
        sprintf(b, D_00824EF0);
        PLACE(c)
        break;
    case 18:
        sprintf(a, D_00824F10, min, sec);
        PLACE(b)
        LAST
        break;
    case 19:
        sprintf(a, D_00824F40, min, sec, func_00599D00(e->arg));
        PLACE(b)
        LAST
        break;
    case 20:
        sprintf(a, D_00824F60, min, sec);
        PLACE(b)
        LAST
        break;
    case 21:
        sprintf(a, D_00824F90, min, sec);
        PLACE(b)
        LAST
        break;
    case 22:
        sprintf(a, D_00824FC0, min, sec);
        sprintf(b, D_00824FE0);
        PLACE(c)
        break;
    case 23:
        sprintf(a, D_00824FC0, min, sec);
        sprintf(b, D_00825000);
        PLACE(c)
        break;
    case 24:
        sprintf(a, D_00824FC0, min, sec);
        sprintf(b, D_00825020);
        PLACE(c)
        break;
    case 25:
        sprintf(a, D_00825050, min, sec);
        sprintf(b, D_00825080);
        PLACE(c)
        break;
    case 26:
        sprintf(a, D_008250A0, min, sec);
        sprintf(b, D_008250C0);
        PLACE(c)
        break;
    case 27:
        sprintf(a, D_008250E0, min, sec);
        sprintf(b, D_00825110);
        PLACE(c)
        break;
    case 28:
        sprintf(a, D_00825130, min, sec);
        sprintf(b, D_00825160);
        PLACE(c)
        break;
    case 29:
        sprintf(a, D_00825180, min, sec);
        sprintf(b, D_008251A0);
        PLACE(c)
        break;
    case 30:
        sprintf(a, D_00825180, min, sec);
        sprintf(b, D_008251C0);
        PLACE(c)
        break;
    case 31:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_008251E0, min, sec);
        } else {
            sprintf(a, D_00825210, min, sec, func_001C0160(e->arg));
        }
        PLACE(b)
        LAST
        break;
    case 32:
        sprintf(a, D_00824DC8, min, sec, func_00599D00(e->arg));
        sprintf(b, D_00825230);
        PLACE(c)
        break;
    case 33:
        sprintf(a, D_00825240, min, sec);
        PLACE(b)
        LAST
        break;
    case 34:
        sprintf(a, D_00825260, min, sec);
        PLACE(b)
        LAST
        break;
    case 35:
        sprintf(a, D_00825280, min, sec);
        PLACE(b)
        LAST
        break;
    case 36:
        sprintf(a, D_008252A0, min, sec);
        sprintf(b, D_008252C0);
        PLACE(c)
        break;
    case 37:
        if (func_00823F60(e->arg)) {
            sprintf(a, D_008252E0, min, sec);
        } else {
            sprintf(a, D_00825300, min, sec, func_001C0160(e->arg));
        }
        PLACE(b)
        LAST
        break;
    case 38:
        sprintf(a, D_00825320, min, sec);
        PLACE(b)
        LAST
        break;
    }
}
#endif

/* A place's name on one line. */
#ifdef NON_MATCHING   /* first draft */
void func_00823EE0(char *d, u16 place) {
    char *s = func_00599C80(place);
    s32 i;

    if (s == NULL) {
        *d = 0;
        return;
    }
    strcpy(d, s);
    for (i = 0; d[i] != 0; i++) {
        if (d[i] == '\n') {
            d[i] = ' ';
        }
    }
}
#endif

/* Is he one of the many that have no name of their own? */
s32 func_00823F60(u8 num) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_008B4BB0[i].num == num && D_008B4BB0[i].used != 0 && D_008B4BB0[i].other != 0) {
            return 1;
        }
    }
    return 0;
}

void func_00823FD0(void) {
    memset(D_008B4BB0, 0, sizeof(D_008B4BB0));
}

void func_00823FF0(s8 slot, s8 kind, s8 other, char *id, char *name);
#ifdef NON_MATCHING   /* first draft */
void func_00823FF0(s8 slot, s8 kind, s8 other, char *id, char *name) {
    u16 i;

    if (slot >= 4) {
        return;
    }
    if (other != 0) {
        for (i = 0; D_00358F00[i].kind != 999; i++) {
            if ((u8)kind - 1 == D_00358F00[i].kind) {
                D_008B4BB0[slot].num = D_00358F00[i].num;
                break;
            }
        }
    } else {
        D_008B4BB0[slot].num = kind;
    }
    D_008B4BB0[slot].used = 1;
    D_008B4BB0[slot].unk2 = 1;
    D_008B4BB0[slot].other = other;
    D_008B4BB0[slot].kind = kind;
    memcpy(D_008B4BB0[slot].id, id, 8);
    memcpy(D_008B4BB0[slot].name, name, 0x14);
}
#endif

s8 func_00824140(s8 slot, s8 *kind, s8 *other, char *id, char *name) {
    *kind = D_008B4BB0[slot].kind;
    *other = D_008B4BB0[slot].other;
    memcpy(id, D_008B4BB0[slot].id, 8);
    memcpy(name, D_008B4BB0[slot].name, 0x10);
    return D_008B4BB0[slot].unk3;
}

s32 func_008241F0(s8 num, char *id, char *name) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_008B4BB0[i].num == num && D_008B4BB0[i].used != 0) {
            memcpy(id, D_008B4BB0[i].id, 8);
            memcpy(name, D_008B4BB0[i].name, 0x10);
            return 1;
        }
    }
    return 0;
}

void func_00824290(s8 v, u8 num);
#ifdef NON_MATCHING   /* first draft */
void func_00824290(s8 v, u8 num) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_008B4BB0[i].num == num && D_008B4BB0[i].used != 0) {
            D_008B4BB0[i].unk2 = v;
        }
    }
}
#endif

s32 func_008242F0(s8 num) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_008B4BB0[i].num == num && D_008B4BB0[i].used != 0) {
            return D_008B4BB0[i].unk2;
        }
    }
    return 0;
}

void func_00824360(u8 n) {
    D_0023C280 = n;
}

u8 func_00824370(void) {
    return D_0023C280;
}

void func_00824380(u8 i) {
    memset((u8 *)&D_00301D60 + i * 12 + 0x4154, 0, 12);
}

/* How many of the fifty kept names are free. */
s32 func_008243B0(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_008243B0(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 50; i++) {
        if (D_0035E270[i].used == 0) {
            n++;
        }
    }
    return n;
}
#endif

/* Do we know him? 1 yes, 2 under another name. */
s32 func_008243F0(char *id, char *name);
#ifdef NON_MATCHING   /* first draft */
s32 func_008243F0(char *id, char *name) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (D_0035E270[i].used != 0 && strncmp((char *)&D_0035E270[i], id, 8) == 0) {
            return strncmp(D_0035E270[i].name, name, 0x10) == 0 ? 1 : 2;
        }
    }
    return 0;
}
#endif

void func_00824490(s32 num) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_008B4BB0[i].num == num) {
            D_008B4BB0[i].unk3 = 1;
            return;
        }
    }
}

void func_008244F0(s32 a);
#ifdef NON_MATCHING   /* first draft */
void func_008244F0(s32 a) {
    D_008B910C = a;
}
#endif

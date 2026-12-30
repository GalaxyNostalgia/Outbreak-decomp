#include "common.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"

/* The scenario's record points (the "events" a room's table lists: conditions met once give
   points and a log entry with the time). */

typedef struct {
    u8 cond[2];         /* 0x0: both must hold */
    u16 arg[2];         /* 0x2 */
    u16 id;             /* 0x6 */
    u16 points;         /* 0x8 */
} RoomEvent;            /* 0xA */

typedef struct {
    u8 unk0[0x30];
} RoomEventSet;

extern s8 D_00359AC0[];         /* per room: its event table */
extern RoomEvent *D_00359AF0[][2];
extern u8 D_0035D430[];         /* each event done */
extern u8 D_0048BBE0[];         /* per item: who has it (player + 1) */
extern u32 D_0048AD90[];
extern u32 D_0048AC10[];        /* the scene flags */
extern s16 D_0048BDE0;
extern DrawObjFull D_00476DD0[];
s32 func_005409B0(u16 id);
u8 func_00634640(DrawObjFull *p, s32 a);

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

s32 func_0034B410(RoomEvent *e, u8 cond);
#ifdef NON_MATCHING   /* first draft */
s32 func_0034B410(RoomEvent *e, u8 cond) {
    u8 me;

    switch (cond) {
    case 0:
        return 1;
    case 2:
        if (D_0048BBE0[e->arg[0]] == D_0048BF60.unk1D + 1) {
            return 1;
        }
        return 0;
    case 3:
        if (BIT(D_0048AD90, e->arg[0])) {
            return 1;
        }
        break;
    case 4:
        if (BIT(D_0048AC10, e->arg[0])) {
            return 1;
        }
        break;
    case 5:
        if (func_005409B0(e->arg[0]) != 0) {
            return 1;
        }
        break;
    case 6:
        if (D_0048BDE0 == e->arg[0]) {
            return 1;
        }
        break;
    case 7:
        me = D_0048BF60.unk1D + 1;
        if (D_0048BBE0[e->arg[0]] == me && D_0048BBE0[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 11:
        if (D_0048BF60.unkBA == 3) {
            return 1;
        }
        break;
    case 12:
        me = D_0048BF60.unk1D + 1;
        if (D_0048BBE0[e->arg[0]] == me || D_0048BBE0[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 13:
        if (BIT(D_0048AC10, e->arg[0]) && BIT(D_0048AC10, e->arg[1])) {
            return 1;
        }
        break;
    case 14:
        if (BIT(D_0048AD90, e->arg[0]) && BIT(D_0048AD90, e->arg[1])) {
            return 1;
        }
        break;
    case 15:
        if (func_00634640(&D_00476DD0[D_0048BF60.unk1D], 0) == 0 &&
            !(D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x80, 0x20))) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif

/* The record log: nodes of 0x18 bytes from a pool of 0x80. */
typedef struct RecordNode {
    struct RecordNode *next;    /* 0x00 */
    struct RecordNode *prev;    /* 0x04 */
    u32 time;           /* 0x08: frames played */
    s16 id;             /* 0x0C */
    s8 used;            /* 0x0E */
    u8 level;           /* 0x0F */
    u16 room;           /* 0x10 */
    s16 a;              /* 0x12: (what the kind of note needs) */
    s16 b;              /* 0x14 */
    u8 unk16[2];
} RecordNode;

extern RecordNode *D_0035E070[0x80];    /* the free ones */
extern s16 D_0023BD30;          /* free */
extern RecordNode *D_0023BD34;  /* last */
extern RecordNode *D_0023BD38;  /* first */
extern s8 D_0023BD2C;
void *memset(void *p, s32 c, u32 n);
s32 func_0034B9F0(RecordNode *n);

RecordNode *func_0034B950(void) {
    RecordNode *n;

    if (D_0023BD30 == 0) {
        return NULL;
    }
    D_0023BD30--;
    n = D_0035E070[D_0023BD30];
    memset(n, 0, sizeof(RecordNode));
    if (D_0023BD38 == NULL) {
        D_0023BD34 = n;
        D_0023BD38 = n;
        n->prev = NULL;
        n->next = NULL;
    } else {
        n->next = NULL;
        n->prev = D_0023BD34;
        D_0023BD34->next = n;
        D_0023BD34 = n;
    }
    return n;
}

/* Makes room in the log by dropping the oldest entries of the lowest levels (up to 9). */
s32 func_0034BAC0(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_0034BAC0(void) {
    RecordNode *n;
    RecordNode *next;

    if (D_0023BD2C >= 9) {
        return 0;
    }
    if (D_0023BD30 == 0x80) {
        return 0;
    }
    n = D_0023BD38;
    while (n != NULL) {
        if (D_0023BD2C >= n->level) {
            next = n->next;
            if (func_0034B9F0(n) == 0) {
                return 0;
            }
            n = next;
        } else {
            n = n->next;
        }
    }
    D_0023BD2C++;
    return 1;
}
#endif

/* Logs event id now. */
void func_0034B720(u16 id);
#ifdef NON_MATCHING   /* first draft */
void func_0034B720(u16 id) {
    RecordNode *n;
    u32 t;

    for (;;) {
        if (D_0023BD30 != 0) {
            n = func_0034B950();
            if (n != NULL) {
                n->used = 1;
                n->time = D_0048BF60.unk18;
                t = n->time;
                if (t > 0xA4C478) {
                    t = 0xA4C478;
                }
                n->time = t;
                n->id = id;
                n->level = 9;
            }
            return;
        }
        if (D_0023BD2C >= 9 || func_0034BAC0() == 0) {
            return;
        }
    }
}
#endif

extern u32 D_00389698[];        /* events done */
extern s32 D_003896A0[];        /* [0]: points */

void func_0034BB70(RoomEvent *e) {
    D_00389698[e->id >> 5] |= 1 << (e->id & 0x1F);
    D_003896A0[0] += e->points;
}

/* Once a frame: the room's events whose conditions hold now. */
void func_0034B260(void) {
    RoomEvent *e = D_00359AF0[D_00359AC0[D_00306590.unk1A]][0];
    u8 *done;
    s32 i;

#ifdef PLATFORM_PC
    /* hellfire's bell: event 25 waits for our flag 112, which nothing sets. The question about zone 96 (flags 96, 111)
       was ours, and then it rings (event flag 298). */
    if (D_00359AC0[D_00306590.unk1A] == 1 &&
        pc_bell_rung(D_00306590.unk1C == 35 && BIT(D_0048AC10, 96) && BIT(D_0048AC10, 111), BIT(D_0048AD90, 298) != 0) &&
        pc_improved(PC_BELL)) {
        D_0048AC10[112 >> 5] |= 1 << (112 & 0x1F);
    }
#endif
    for (i = 0; e->cond[0] != 0xFF; e++, i++) {
        done = &D_0035D430[i];
        if (*done == 0 && func_0034B410(e, e->cond[0]) == 1 && func_0034B410(e, e->cond[1]) == 1) {
            func_0034BB70(e);
            *done = 1;
            func_0034B720(e->id);
        }
    }
}

/* Node n goes back to the free ones; 0 if they are all there already. */
s32 func_0034B9F0(RecordNode *n) {
    if (D_0023BD30 == 0x80) {
        return 0;
    }
    D_0035E070[D_0023BD30] = n;
    D_0023BD30++;
    if (D_0023BD38 == n) {
        if (n->next == NULL) {
            D_0023BD34 = NULL;
            D_0023BD38 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BD38 = n->next;
        }
        return 1;
    }
    if (D_0023BD34 == n) {
        if (n->prev == NULL) {
            D_0023BD34 = NULL;
            D_0023BD38 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD34 = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

extern s8 D_00359350[];         /* by kind of note: its level */

static inline s32 anyFree(void) {
    return D_0023BD30 != 0;
}

/* Notes something the player did (kind; a and b its own), when the log takes its level. */
void func_0034B7D0(s32 kind, s32 a, s32 b);
#ifdef NON_MATCHING   /* the free count's test (sltu, xori) and the loop's exits */
#ifndef VERSION_F2
void func_0034B7D0(s32 kind, s32 a, s32 b) {
    RecordNode *n;
    s8 *lv;

    for (;;) {
        if (anyFree()) {
            lv = &D_00359350[(u16)kind];
            if (*lv < D_0023BD2C) {
                return;
            }
            n = func_0034B950();
            if (n != NULL) {
                n->used = 2;
                n->time = D_0048BF60.unk18;
                if (n->time > 0xA4C478) {
                    n->time = 0xA4C478;
                }
                n->id = kind;
                n->level = *lv;
                n->a = a;
                n->b = b;
                n->room = D_00306590.unk1C;
            }
            return;
        }
        if (D_0023BD2C >= 9) {
            return;
        }
        if (func_0034BAC0() == 0) {
            return;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0034B7D0(s32 a, s32 b, s32 c) {
    s32 var_v1;
    s8 *temp_s0;

    u8 *temp_v0;

    if ((a & 0xFFFF) < 0x28) {
loop_1:
        if (D_0023BD30 != 0) {
            temp_s0 = &D_00359350[a & 0xFFFF];
            if (*temp_s0 >= D_0023BD2C) {
                temp_v0 = (u8 *)func_0034B950();
                if (temp_v0 != NULL) {
                    FIELD(temp_v0, s8, 0xE) = 2;
                    FIELD(temp_v0, s32, 8) = (s32)D_0048BF60.unk18;
                    var_v1 = FIELD(temp_v0, s32, 8);
                    if ((u32)var_v1 >= 0xA4C479) {
                        var_v1 = 0xA4C478;
                    }
                    FIELD(temp_v0, s32, 8) = var_v1;
                    FIELD(temp_v0, s16, 0xC) = (s16)a;
                    FIELD(temp_v0, s8, 0xF) = (s8) *temp_s0;
                    FIELD(temp_v0, s16, 0x12) = (s16)b;
                    FIELD(temp_v0, s16, 0x14) = (s16)c;
                    FIELD(temp_v0, u16, 0x10) = (u16)D_00306590.unk1C;
                }
            }
        } else if ((D_0023BD2C >= 9) || (func_0034BAC0() == 0)) {
        } else {
            goto loop_1;
        }
    }
}
#endif
#endif

extern s8 D_0035D3F0[];         /* each of the second table's done */
s32 func_001AF4D0(void);

/* Item id was used: the room's events that wait for it. */
void func_0034B330(s32 item);
#ifdef NON_MATCHING   /* id and done swap s0/s1 */
void func_0034B330(s32 item) {
    RoomEvent *e;
    s32 i;
    u16 id;
    s8 *done;

    func_001AF4D0();
    id = item;
    e = D_00359AF0[D_00359AC0[D_00306590.unk1A]][1];
    for (i = 0; e->cond[0] != 0xFF; e++, i++) {
        done = &D_0035D3F0[i];
        if (*done == 0) {
            switch (e->cond[0]) {
            case 1:
                if (e->arg[0] == id) {
                    func_0034BB70(e);
                    *done = 1;
                    func_0034B720(e->id);
                }
                break;
            }
        }
    }
}
#endif

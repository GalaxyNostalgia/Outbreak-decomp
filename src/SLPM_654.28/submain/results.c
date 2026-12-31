#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* SUBMAIN.BIN: what a scenario played counts for: the points and the rank, the totals of the system
   save (D_00301D60), and what it unlocks (the results screen, single/results.c, shows it). */

/* What we did in this scenario (0xE8 bytes, cleared at its start). */
typedef struct {
    s32 dist;           /* 0x00: moved */
    u32 score;          /* 0x04 */
    s32 uses[4];        /* 0x08: blows, ..., punches, throws */
    s32 frames[8];      /* 0x18: spent in each condition */
    u16 counts[6];      /* 0x38: [4] items given, [5] enemies beaten */
    u8 helped;          /* 0x44: (0: a bonus) */
    u8 fought;          /* 0x45: (0: a bonus) */
    u8 cleared;         /* 0x46 */
    u8 unk47;
    u32 events[2];      /* 0x48: a bit per event */
    u32 points;         /* 0x50: the events' */
    u8 nevents;         /* 0x54: events the scenario has */
    u8 bestScore;       /* 0x55: a new best score */
    u8 bestTime;        /* 0x56: a new best time */
    u8 rank;            /* 0x57 */
    u16 unlocked;       /* 0x58: bits: what the screen says was unlocked */
} Played;

/* A scenario's totals (by the difficulty, then [1] when it was played alone online). */
typedef struct {
    u16 plays;          /* 0x00 */
    u16 clears;         /* 0x02 */
    u32 time[4][2];     /* 0x04: the best */
    u32 score[4][2];    /* 0x24 */
    u16 by[9][4];       /* 0x44: clears by each character (8: any of the extra ones) */
    u8 unk8C[8];
    u8 bonus;           /* 0x94: bits: by the difficulty, without a fight; from 4, without `helped` */
    u8 unk95[3];
} ScenarioTotals;       /* 0x98 */

/* The totals offline ([0]) and online ([1]). */
typedef struct {
    u32 time;           /* 0x0000: frames */
    u32 dist;           /* 0x0004 */
    ScenarioTotals scen[48];    /* 0x0008 */
    u32 frames[8];      /* 0x1C88 */
    u32 virus;          /* 0x1CA8 */
    u32 uses[4];        /* 0x1CAC */
    u16 counts[6];      /* 0x1CBC */
    s32 open[2];        /* 0x1CC8: scenarios that can be chosen */
    u16 played[8];      /* 0x1CD0: by each character */
    u16 playedExtra;    /* 0x1CE0 */
    u16 unk1CE2;
} Totals;               /* 0x1CE4 */

/* A character's other clothes: after `need` clears (what: the scenarios) they come. */
typedef struct {
    u8 costume;
    u8 need;            /* 3 to 5, 0: not set yet */
    u8 count;
    u8 times;
    u8 what[8];
} Wardrobe;

typedef struct {
    u32 points;         /* 0x0000: to spend */
    u8 unk4[0x1D - 4];
    u8 unk1D[2];        /* 0x001D */
    u8 unk1F[0x24 - 0x1F];
    s32 files[(0x51C - 0x24) / 4];  /* 0x0024: bits: the files found */
    s32 events[48][2];  /* 0x051C: bits: each scenario's events seen */
    u8 nevents[0x6CC - 0x69C];      /* 0x069C: and how many it has */
    Totals totals[2];   /* 0x06CC */
    s32 unlocked[(0x4154 - 0x4094) / 4];    /* 0x4094: bits: what the collection has */
    Wardrobe wardrobe[8];           /* 0x4154 */
    u32 allPoints;      /* 0x41B4 */
} SystemSave;

/* A record of the log (records.c). */
typedef struct RecordNode {
    struct RecordNode *next;
    struct RecordNode *prev;
    s32 time;           /* 0x08 */
    u16 id;             /* 0x0C */
    u8 level;           /* 0x0E */
    u8 used;
    u16 a;              /* 0x10 */
    u16 b;              /* 0x12 */
    u16 room;           /* 0x14 */
} RecordNode;

/* The same as it is kept (sent, saved). */
typedef struct {
    s32 time;
    u16 id;
    u8 level;
    u8 unk7;
    u8 unk8[2];
    u16 a;              /* 0xA */
    u16 b;              /* 0xC */
    u16 room;           /* 0xE */
} LogEntry;

extern Played D_00389650;
extern SystemSave D_00301D60;
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;          /* players */
extern u8 D_002F88B6[];         /* the scenario */
extern u8 D_008B90A3[];         /* (online) alone */
extern u8 D_0048AEA9[];         /* files found now */
extern u16 D_0048BE02[];        /* and which */
extern s32 D_00359B20[];        /* time played for each new scenario offline */
extern f32 D_00359B40[4];       /* factors: the bonuses */
extern f32 D_00359B50[4];       /* the difficulty offline */
extern f32 D_00359B60[4];       /* and online */
extern f32 D_00359B70[5];       /* partners alive */
extern f32 D_00359D70[];        /* the rank offline */
extern f32 D_00359D90[];        /* and online */
extern s32 *D_00359DB0[];       /* by scenario: the times of the ranks */
extern s32 *D_00359DD0[];
extern s32 *D_00359DF0[];
extern u16 *D_00359E90[11];     /* sets of files, 0xFFFF ended */
extern u16 D_00359EC0[][3];     /* a fact, and the event (scenario, number) it needs */
extern u8 *D_00359EF0[];        /* by collection entry: the facts any of which opens it, 0xFF ended */
extern u8 D_0035A1C0[0x100];    /* by collection entry: its line of the screen */
extern u8 D_0035D370[0x74];     /* the facts */
extern f32 D_00239CF0;
extern RecordNode *D_0023BD38;
extern s16 D_0023BD30;
extern LogEntry D_008B4C40[0x80];
extern s32 D_0023C28C;          /* entries in it */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF500(void);
u16 func_001ADEF0(s32 a);
f32 func_00191BD0(f32 x);       /* the fraction */
ret_u8 func_00634640(DrawObjFull *o, s32 a);
f32 func_00636540(DrawObjFull *o);
void func_00822D40(u32 score);
void func_00822D60(s32 time);
void func_00824290(u8 state, u8 character);
void func_00824360(s32 a);

s32 func_0034CAD0(u8 scen);
s32 func_0034CD10(u8 scen);
u8 func_0034D0C0(DrawObjFull *o);
f32 func_0034D790(u8 offline, u8 scen);
void func_0034D8B0(void);
void func_0034D9C0(void);
u8 func_0034D6F0(void);
void func_0034DFD0(void);

#define MAX_TIME 0x405F76F8
#define MAX_POINTS 999999999

static inline u32 upto(u32 x, u32 max) {
    return x > max ? max : x;
}

static inline s32 upto_s(s32 x, s32 max) {
    if (x < 0) {
        return 0;
    }
    return x > max ? max : x;
}

/* Adds n to a total that stops at max. */
#define ADD(x, n, max) ((x) += (n), (x) = upto(x, max))
#define COUNT(x, n, max) ((x) += (n), (x) = upto_s(x, max))

/* The scenario is over: offline (1) or online (0). */
void func_0034BBC0(u8 offline);
#ifdef NON_MATCHING   /* written out for the PC */
void func_0034BBC0(u8 offline) {
    Played *r = &D_00389650;
    SystemSave *s = &D_00301D60;
    DrawObjFull *me = &D_00476DD0[D_0048BF60.unk1D];
    Totals *t = &s->totals[offline];
    Totals *other = &s->totals[offline ^ 1];
    ScenarioTotals *sc;
    Wardrobe *w;
    u8 scen = D_002F88B6[0];
    s32 level = D_0048BF60.unkBA % 4;
    s32 alone = 0;
    s32 i;
    s32 n;

    r->bestScore = 0;
    r->bestTime = 0;
    r->unlocked = 0;
    if (offline == 0) {
        alone = D_008B90A3[0];
        if (func_001AF500() == 1) {
            func_00824360(0);
            for (i = 0; i < D_0023BE14; i++) {
                func_00824290(func_0034D0C0(&D_00476DD0[i]), D_00476DD0[i].unkB98);
            }
        }
        if (alone == 0 && r->cleared != 0) {
            w = &s->wardrobe[me->unkB98];
            w->what[w->count] = scen;
            COUNT(w->count, 1, 99);
            if (w->need == 0) {
                w->costume = me->costume;
                w->count = 1;
                w->need = func_001ADEF0(1) % 3 + 3;
            } else if (w->count >= w->need) {
                w->need = 0;
                w->count = 0;
                COUNT(w->times, 1, 99);
                memset(w->what, 0, sizeof(w->what));
                if (func_001AF500() == 1) {
                    func_00824360(1);
                }
            }
        }
        r->score = func_0034CD10(scen);
        if (func_001AF500() == 1) {
            func_00822D40(r->score);
        }
    } else {
        r->score = func_0034CAD0(scen);
    }

    ADD(t->time, D_0048BF60.unk18, MAX_TIME);
    ADD(t->dist, r->dist, 0x3B9AC99C);
    for (i = 0; i < 8; i++) {
        ADD(t->frames[i], r->frames[i], MAX_TIME);
    }
    for (i = 0; i < 4; i++) {
        ADD(t->uses[i], r->uses[i], 99999999);
    }
    ADD(t->virus, (s32)func_00636540(me), MAX_POINTS);
    for (i = 0; i < 6; i++) {
        COUNT(t->counts[i], r->counts[i], 9999);
    }
    if (me->unkBB4 != 0) {
        COUNT(t->playedExtra, 1, 9999);
    } else {
        COUNT(t->played[me->unkB98], 1, 9999);
    }
    for (i = 0; i < D_0048AEA9[0]; i++) {
        s->files[D_0048BE02[i] >> 5] |= 1 << (D_0048BE02[i] & 0x1F);
    }
    s->events[scen][0] |= r->events[0];
    s->events[scen][1] |= r->events[1];
    s->nevents[scen] = r->nevents;
    ADD(s->points, r->score, MAX_POINTS);
    ADD(s->allPoints, r->score, MAX_POINTS);
    sc = &t->scen[scen];
    COUNT(sc->plays, 1, 9999);
    if (offline == 1) {
        for (i = 1; i < 5; i++) {
            if (t->time >= (u32)D_00359B20[i]) {
                if (!(t->open[0] & (1 << i))) {
                    r->unlocked |= 1 << (i + 4);
                }
                t->open[0] |= 1 << i;
            }
        }
    }
    if (offline == 0 && func_001AF500() == 1) {
        func_00822D60(0);
    }

    if (r->cleared != 0) {
        if (offline == 1) {
            if (scen > 0) {
                other->open[scen >> 5] |= 1 << (scen & 0x1F);
                t->open[scen >> 5] |= 1 << (scen & 0x1F);
            }
            n = scen + 1;
            if (scen < 4) {
                if (!(t->open[n >> 5] & (1 << n))) {
                    r->unlocked |= 1 << (scen + 5);
                }
                t->open[n >> 5] |= 1 << n;
                if ((t->open[0] & 0xF) == 0xF && (other->open[0] & 0xF) == 0xF) {
                    if (!(t->open[0] & 0x10)) {
                        r->unlocked |= 0x100;
                    }
                    t->open[0] |= 0x10;
                }
            }
        } else if (scen > 0) {
            t->open[scen >> 5] |= 1 << (scen & 0x1F);
            if (!(s->totals[1].open[scen >> 5] & (1 << (scen & 0x1F)))) {
                r->unlocked |= 1 << (scen + 4);
            }
            other->open[scen >> 5] |= 1 << (scen & 0x1F);
        }
        if (r->helped == 0) {
            sc->bonus |= 1 << (level + 4);
        }
        if (r->fought == 0) {
            sc->bonus |= 1 << level;
        }
        COUNT(sc->clears, 1, 9999);
        if (sc->time[level][alone] == 0 || (u32)D_0048BF60.unk18 < sc->time[level][alone]) {
            sc->time[level][alone] = upto(D_0048BF60.unk18, MAX_TIME);
            r->bestTime = 1;
        }
        if (offline == 0 && func_001AF500() == 1) {
            func_00822D60(D_0048BF60.unk18);
        }
        if (me->unkBB4 != 0) {
            COUNT(sc->by[8][level], 1, 9999);
        } else {
            COUNT(sc->by[me->unkB98][level], 1, 9999);
        }
    } else {
        r->fought = 1;
        r->helped = 1;
    }
    if (sc->score[level][alone] < r->score) {
        sc->score[level][alone] = r->score;
        r->bestScore = 1;
    }
    func_0034D8B0();
    func_0034D9C0();
}
#endif

/* Whether the ending with the credits comes (not after the first clear of scenario 4 offline). */
#ifndef VERSION_F2
s32 func_0034CA70(void) {
    if (D_00389650.cleared == 0) {
        return 1;
    }
    if (D_002F88B6[0] != 4) {
        return 1;
    }
    return D_00301D60.totals[1].scen[D_002F88B6[0]].clears != 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00389696[];

s32 func_0034CA70(void) {
    s32 var_a1;
    s32 var_a2;

    u8 *temp_v0;

    if (*D_00389696 == 0) {
        return 1;
    }
    if (*D_002F88B6 != 5) {
        return 1;
    }
    var_a1 = 0;
    var_a2 = 0;
    do {
        temp_v0 = (u8 *)&D_00301D60 + (*D_002F88B6 * 0x90) + (var_a2 * 2);
        var_a2 += 1;
        var_a1 += FIELD(temp_v0, u16, 0xA54);
    } while (var_a2 < 4);
    return var_a1 != 1;
}
#endif

/* The points offline: the events', the files, 500 for getting out, by the difficulty, the partners
   alive, the bonuses and the rank. */
s32 func_0034CAD0(u8 scen);
#ifdef NON_MATCHING   /* first draft */
s32 func_0034CAD0(u8 scen) {
    f32 x;
    f32 clear = 0.0f;
    s32 r;
    u8 bonus = 0;
    u8 alive;

    if (D_00389650.cleared != 0) {
        clear = 500.0f;
        if (D_0023BE14 == 1) {
            alive = 3;
        } else {
            alive = 0;
            if (func_00634640(&D_00476DD0[1], 0) == 0) {
                alive++;
            }
            if (func_00634640(&D_00476DD0[2], 0) == 0) {
                alive++;
            }
        }
        if (D_00389650.helped == 0) {
            bonus = 1;
        }
        if (D_00389650.fought == 0) {
            bonus |= 2;
        }
    } else {
        alive = 4;
    }
    x = clear + ((f32)D_00389650.points + (f32)(D_0048AEA9[0] * 10));
    x = D_00359B50[D_0048BF60.unkBA % 4] * (D_00359B70[alive] * x);
    x = D_00359B40[bonus] * (func_0034D790(1, scen) * x);
    x = ((D_0048BF60.unkC6 & 1) ? D_00239CF0 : 1.0f) * x;
    r = (s32)x;
    if (!(func_00191BD0(x) < 0.5f)) {
        r++;
    }
    return r;
}
#endif

/* And online. */
s32 func_0034CD10(u8 scen);
#ifdef NON_MATCHING   /* first draft */
s32 func_0034CD10(u8 scen) {
    f32 x;
    f32 clear = 0.0f;
    s32 r;
    u8 bonus = 0;

    if (D_00389650.cleared != 0) {
        clear = 500.0f;
        if (D_00389650.helped == 0) {
            bonus = 1;
        }
        if (D_00389650.fought == 0) {
            bonus |= 2;
        }
    }
    x = clear + ((f32)D_00389650.points + (f32)(D_0048AEA9[0] * 10));
    x = D_00359B60[D_0048BF60.unkBA % 4] * x;
    x = D_00359B40[bonus] * (func_0034D790(0, scen) * x);
    r = (s32)x;
    if (!(func_00191BD0(x) < 0.5f)) {
        r++;
    }
    return r;
}
#endif

/* How many players and partners are alive, once out. */
s8 func_0034CF90(void) {
    u32 i;
    s8 n = 0;

    if (D_00389650.cleared != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            if ((func_00634640(&D_00476DD0[i], 0) & 0xFF) == 0) {
                n++;
            }
        }
    }
    return n;
}

/* Whether o got out. */
u8 func_0034D0C0(DrawObjFull *o) {
    if (func_00634640(o, 0) != 0 || (o->unkBA0 & GAME(0x80, 0x20))) {
        if (o->unkBA4 & 0x20000000) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/* How many of the scenario's events were seen, in percent. */
u8 func_0034D570(void);
#ifdef NON_MATCHING   /* registers */
u8 func_0034D570(void) {
    s32 i;
    u8 n = 0;

    for (i = 0; i < 64; i++) {
        if (D_00389650.events[i >> 5] & (1 << (i & 0x1F))) {
            n++;
        }
    }
    return D_00389650.nevents != 0 ? (u8)(n * 100 / D_00389650.nevents) : 100;
}
#endif

/* Whether every event of the five scenarios has been seen. */
#ifdef NON_MATCHING   /* registers */
u8 func_0034D6F0(void) {
    s32 i;
    s32 j;
    u16 all = 0;
    u16 n = 0;

    for (i = 0; i < 5; i++) {
        u8 k = D_00301D60.nevents[i];

        if (k == 0) {
            return 0;
        }
        all += k;
        for (j = 0; j < k; j++) {
            if (D_00301D60.events[i][j >> 5] & (1 << (j & 0x1F))) {
                n++;
            }
        }
    }
    return n == all;
}
#endif

/* The rank for the time (0: not out; 1, the best, and on), and its factor. */
#ifdef NON_MATCHING   /* registers */
f32 func_0034D790(u8 offline, u8 scen) {
    s32 *t;

    D_00389650.rank = 0;
    if (D_00389650.cleared != 0) {
        D_00389650.rank++;
        if (offline == 1) {
            t = D_00359DB0[scen];
        } else if (FIELD(&D_00306590, u8, 0xB7) != 0) {
            t = D_00359DF0[scen];
        } else {
            t = D_00359DD0[scen];
        }
        while (D_0048BF60.unk18 < *t) {
            t++;
            D_00389650.rank++;
        }
    }
    if (offline == 1) {
        return D_00359D70[D_00389650.rank];
    } else {
        return D_00359D90[D_00389650.rank];
    }
}
#endif

static inline void keep(LogEntry *e, RecordNode *n) {
    e->time = n->time;
    e->id = n->id;
    e->level = n->level;
    e->a = n->a;
    e->b = n->b;
    e->room = n->room;
}

/* The log as it is kept, the end (0x26) last. */
#ifdef NON_MATCHING   /* registers */
void func_0034D8B0(void) {
    LogEntry *e = D_008B4C40;
    RecordNode *n;
    RecordNode *end = NULL;

    memset(D_008B4C40, 0, sizeof(D_008B4C40));
    D_0023C28C = 0;
    if (D_0023BD30 == 0x80) {
        return;
    }
    for (n = D_0023BD38; n != NULL; n = n->next) {
        if (n->id == 0x26) {
            end = n;
        } else {
            keep(e, n);
            e++;
            D_0023C28C++;
        }
    }
    if (end != NULL) {
        keep(e, end);
        D_0023C28C++;
    }
}
#endif

/* What is true of all that was played so far (D_0035D370), then what that opens. */
void func_0034D9C0(void);
#ifdef NON_MATCHING   /* written out for the PC */
void func_0034D9C0(void) {
    SystemSave *s = &D_00301D60;
    u8 *fact = D_0035D370;
    u16 *p;
    s32 i;
    s32 j;
    s32 k;
    s32 all;
    s32 any;
    s32 by[4];
    s32 n[4];
    s32 full = 0;
    s32 with;
    u16 wins[8];

    memset(D_0035D370, 0, sizeof(D_0035D370));
    fact[0] = 1;
    fact[1] = s->unk1D[0];
    fact[2] = s->unk1D[1];
    /* sets of files */
    for (i = 0; i < 11; i++) {
        all = 1;
        for (p = D_00359E90[i]; *p != 0xFFFF; p++) {
            if (!(s->files[*p >> 5] & (1 << (*p & 0x1F)))) {
                all = 0;
                break;
            }
        }
        fact[3 + i] = all;
    }
    /* the files twenty by twenty, and all */
    any = 1;
    for (i = 0; i < 13; i++) {
        all = 1;
        for (j = 0; j < 20; j++) {
            k = i * 20 + j;
            if (!(s->files[k >> 5] & (1 << (k & 0x1F)))) {
                all = 0;
                any = 0;
                break;
            }
        }
        fact[0xE + i] = all;
    }
    fact[0x73] = any;
    /* the scenarios cleared, by whom and how hard */
    memset(wins, 0, sizeof(wins));
    memset(n, 0, sizeof(n));
    for (i = 0; i < 5; i++) {
        memset(by, 0, sizeof(by));
        with = 0;
        for (j = 0; j < 9; j++) {
            for (k = 0, any = 0; k < 4; k++) {
                all = s->totals[0].scen[i].by[j][k] | s->totals[1].scen[i].by[j][k];
                by[k] |= all;
                any |= all;
            }
            if (any != 0 && j < 8) {
                with++;
                fact[0x1B + i * 8 + j] = 1;
                wins[j]++;
            }
        }
        if (with >= 8) {
            full++;
        }
        if ((by[0] | by[1] | by[2] | by[3]) != 0) {
            fact[0x43 + i] = 1;
            n[0]++;
        }
        if (by[2] != 0) {
            fact[0x48 + i] = 1;
            n[2]++;
        }
        if (by[3] != 0) {
            fact[0x4D + i] = 1;
            n[3]++;
        }
        if (by[1] != 0) {
            n[1]++;
        }
    }
    if (n[0] >= 5) {
        fact[0x52] = 1;
    }
    if (n[2] >= 5) {
        fact[0x53] = 1;
    }
    if (n[1] >= 5) {
        fact[0x5E] = 1;
    }
    if (n[3] >= 5) {
        fact[0x72] = 1;
    }
    if (full != 0) {
        if (full >= 5) {
            fact[0x55] = 1;
        } else {
            fact[0x54] = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        if (wins[i] >= 3) {
            fact[0x56 + i] = 1;
        }
    }
    fact[0x60] = func_0034D6F0();
    fact[0x5F] = 0;
    if (D_00389650.score >= 3000) {
        fact[0x61] = 1;
    }
    if (D_00389650.score >= 500) {
        fact[0x62] = 1;
    }
    for (i = 0; D_00359EC0[i][0] != 0xFFFF; i++) {
        if (s->events[D_00359EC0[i][1]][D_00359EC0[i][2] >> 5] & (1 << (D_00359EC0[i][2] & 0x1F))) {
            fact[D_00359EC0[i][0]] = 1;
        }
    }
    if (D_00389650.events[1] & 0x800) {
        fact[0x6A + D_00476DD0[D_0048BF60.unk1D].unkB98] = 1;
    }
    func_0034DFD0();
}
#endif

/* The collection's entries that the facts open: into the save, and the screen's line of each new one. */
void func_0034DFD0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0034DFD0(void) {
    s32 *open = (s32 *)D_00306590.unk4C;
    s32 *fresh = (s32 *)(D_00306590.unk4C + 0x2000);
    u8 *p;
    s32 i;

    memset(open, 0, 0x100);
    memset(fresh, 0, 0x100);
    for (i = 0; D_00359EF0[i] != NULL; i++) {
        if (!(D_00301D60.unlocked[i >> 5] & (1 << (i & 0x1F)))) {
            for (p = D_00359EF0[i]; *p != 0xFF; p++) {
                if (D_0035D370[*p] != 0) {
                    open[i >> 5] |= 1 << (i & 0x1F);
                    break;
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        fresh[i] = open[i] & (D_00301D60.unlocked[i] ^ open[i]);
    }
    for (i = 0; i < 0x100; i++) {
        if (fresh[i >> 5] & (1 << (i & 0x1F))) {
            D_00389650.unlocked |= 1 << D_0035A1C0[i];
        }
    }
    for (i = 0; i < 8; i++) {
        D_00301D60.unlocked[i] |= open[i];
    }
}
#endif

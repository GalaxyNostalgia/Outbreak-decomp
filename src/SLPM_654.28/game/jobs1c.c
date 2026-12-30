#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "job.h"
#include "zone.h"
#include "script.h"
#include "actions.h"
#include "effect.h"
#include "jobs.h"

/* GAME.BIN: scenario 0x1C's jobs ("the hive": the hospital; D_006D52D0 lists them by kind): what is where,
   the numbers' lock, the elevators' questions, the lift's choice of floor, the ducts' lids. */

extern Ctrl D_003063E0;         /* player 1's pad */
extern Ctrl D_003063F8;         /* the same with repeat */
extern u32 D_0048AC10[];        /* the scene's bits */
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048ADD0[];

int sprintf(char *buf, const char *fmt, ...);
u32 strlen(const char *s);
s32 func_001AF4D0(void);
u16 func_001ADEF0(s32 which);
void func_001B3720(s32 rank, s32 x, s32 y, s32 timer, s32 size, char *text);
void func_001B6E80(s32 id, s32 bank);
void func_001B6FD0(void *pos, s32 se);
char *func_001C0020(s32 id);
void func_0018F7C0(f32 *m);
void func_005400E0(u16 id, s32 timer);
void func_00540370(u32 n);
void func_005403E0(s32 id, u8 arg);
void func_005405F0(u32 id, s32 on, u8 player);
void *func_00543800(void *owner, void *fn);
u8 func_00551690(u8 model);
Zone *func_00551950(u8 n);
void func_00552800(void *owner, f32 *m, f32 *pos, u8 k);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
s8 func_00574F30(Job *j, s8 yes, s8 no);
void func_00586C80(Job *j, s16 last, s8 off, s32 msg);
void func_00588E30(Job *j);
s32 func_00589B70(Job *j, s8 last, s32 letgo);
s32 func_00589C20(void);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);
void func_005910F0(void *a);
void func_005A7AB0(u8 k, u32 colour);
void func_005A7AF0(void);
s32 func_005AC010(Zone *z, const f32 *pos);
void func_005AC1C0(s32 n);
void func_005AC1F0(s32 n);
void func_005AE470(f32 *pos, s16 heading, s32 se);
void func_0062EBF0(DrawObjFull *o, u8 what);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
void func_00637BD0(DrawObjFull *o, f32 *pos);
void func_006383C0(DrawObjFull *o);
void func_006A3850(Obj250L *o);
void func_006AE930(void);
void func_00829640(f32 *out, DrawObjFull *obj);

typedef void (*JobFn)(Job *j);
extern JobFn D_006D5300[12];    /* online, when it is another's */
extern JobFn D_006D52D0[12];

void func_005446E0(Job *j) {
    if (func_001AF4D0() == 1 && j->player != 0) {
        D_006D5300[j->kind](j);
    } else {
        D_006D52D0[j->kind](j);
    }
}

typedef struct {
    s8 room;            /* (a duct's lid: the room, */
    s8 which;           /* which of its, */
    s8 part;            /* and the script's room part) */
    s8 how;             /* 1 its routine runs, 2 its flag is set, 3 by chance 0 or 1 */
} Place;
extern Place D_006D5240[0x22];

/* Kind 0: at the start: what is where in this game. */
void func_00544770(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00544770(Job *j) {
    u16 r = (func_001ADEF0(0) & 6) >> 1;
    Place *p;
    s32 n;
    s32 id;
    u32 i;

    if (r & 1) {
        func_005405F0(j->args[1], 1, j->player);
    }
    if (r & 2) {
        func_005405F0(j->args[2], 1, j->player);
    }
    n = (func_001ADEF0(2) & 3) - 1;
    if (n >= 0) {
        func_005405F0(n + 0x40, 1, j->player);
    }
    for (i = 0; i < 0x22; i++) {
        p = &D_006D5240[i];
        if (p->how == 3) {
            p->how = func_001ADEF0(1) & 1;
        }
        switch (p->how) {
        case 0:
            break;
        case 1:
            func_005405F0(i + 0x60, 1, j->player);
            break;
        case 2:
            id = i + 0x60;
            D_0048AD90[id / 32] |= 1 << (id % 32);
            D_0048ADD0[id / 32] |= 1 << (id % 32);
            break;
        }
    }
    D_0048ACD0[2] |= 0x4000;
    if (func_001AF4D0() == 1) {
        D_0048ACD0[0x12] |= 0x4000;
        D_0048ACD0[0x22] |= 0x4000;
    }
    func_00588E30(j);
}
#endif

typedef struct {
    Vec3 v[2];
} BlastPlaces;
typedef struct {
    Vec3 v[4];
} FirePlaces;
typedef struct {
    s16 v[4];
} Headings;
typedef struct {
    u8 v[4];
} Sounds;
extern BlastPlaces D_006D5330;
extern FirePlaces D_006D5350;
extern Headings D_0023A7A8;
extern Sounds D_0023A7B0;

/* Kind 7: something blows up at place args[0], and there is fire at places args[1..4] (0xFF: none). */
void func_00544960(Job *j);
#ifdef NON_MATCHING   /* one register */
void func_00544960(Job *j) {
    f32 m[16];
    BlastPlaces at = D_006D5330;
    FirePlaces fire = D_006D5350;
    Headings to = D_0023A7A8;
    Sounds se = D_0023A7B0;
    s32 i;

    if (j->args[0] != 0xFF) {
        func_0018F7C0(m);
        func_00552800(NULL, m, &at.v[j->args[0]].x, 1);
    }
    for (i = 1; i < 5; i++) {
        if (j->args[i] != 0xFF) {
            func_005AE470(&fire.v[j->args[i]].x, to.v[j->args[i]], se.v[j->args[i]]);
        }
    }
    func_00588E30(j);
}
#endif

/* Kind 8: a question (args[1]) while we carry someone; yes: message args[2]; alone message args[3]. */
void func_00544A80(Job *j) {
    DrawObjFull *o = US;

    func_00589B70(j, 3, 0);
    if (!(o->unkBA0 & 2)) {
        func_005400E0(j->args[3], 60);
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        func_00574ED0(j, 1);
        func_00574C10(j->args[1], 1);
        BUSY(o, 5)
        j->step++;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[1], 1);
        break;
    case 2:
        func_0062EBF0(o, 3);
        func_005400E0(j->args[2], 60);
        /* fallthrough */
    case 3:
        func_00588E30(j);
        func_00540CC0(o, 0);
        break;
    }
}

extern u8 D_006D4F40[4][4];     /* the numbers: the first three by which of flags args[3], args[4] is set */

/* Kind 2: a lock with four digits: flag args[0] or, with the fourth number, the next; args[1] the camera
   set, args[2] the first of its messages. */
void func_00544BC0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00544BC0(Job *j) {
    s32 open = 0;
    s32 say;
    s32 n;

    if (US->unkBA0 & GAME(0x20000, 0x4000000)) {
        j->step = 5;
        func_0058EBC0();
    }
    D_0048BF60.unkB9 = 3;
    if (BIT(D_0048AD90, j->args[0])) {
        open = 1;
    } else if (BIT(D_0048AD90, j->args[0] + 1)) {
        open = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        func_0058EB70(j->args[1], 0xFFFF);
        if (!(D_0048AD90[1] & 0x400000)) {
            j->step = 6;
            j->wait = 60;
            func_005400E0(j->args[2] + 9, 60);
            break;
        }
        func_00574ED0(j, 1);
        DIAL_STARTS(j)
        func_00574C10(j->args[2] + open, 1);
        break;
    case 1:
        if (func_00574F30(j, 2, 5) == 2) {
            func_00574C00(j->args[2] + 4, 1);
            func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
        } else {
            func_00574C10(j->args[2] + open, 1);
        }
        break;
    case 2:
        func_00586C80(j, 9, 5, j->args[2] + 4);
        break;
    case 3:
        n = 0;
        if (BIT(D_0048AC10, j->args[3])) {
            n = 1;
        } else if (BIT(D_0048AC10, j->args[4])) {
            n = 2;
        }
        if (DIAL(j)->digit[0] == D_006D4F40[n][0] && DIAL(j)->digit[1] == D_006D4F40[n][1]
            && DIAL(j)->digit[2] == D_006D4F40[n][2] && DIAL(j)->digit[3] == D_006D4F40[n][3]) {
            j->step = 5;
            if (open != 1) {
                func_005403E0(j->args[0], 1);
                say = 7;
                func_001B6FD0(NULL, 0x4F);
            } else {
                say = 6;
            }
        } else if (DIAL(j)->digit[0] == D_006D4F40[3][0] && DIAL(j)->digit[1] == D_006D4F40[3][1]
            && DIAL(j)->digit[2] == D_006D4F40[3][2] && DIAL(j)->digit[3] == D_006D4F40[3][3]) {
            j->step = 5;
            if (open != 2) {
                func_005403E0(j->args[0] + 1, 1);
                say = 8;
                func_001B6FD0(NULL, 0x4F);
            } else {
                say = 6;
            }
        } else {
            say = 5;
            j->step = 4;
        }
        func_005400E0(j->args[2] + say, 60);
        break;
    case 6:
        if (--j->wait > 0) {
            break;
        }
        /* fallthrough */
    case 4:
    case 5:
        if (j->args[1] != 0xFF) {
            CAMERA_BACK(j->args[1])
        }
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* The n choices (<c.>) of message id's second line: `pick` in colour. */
void func_00545710(s32 id, s32 pick, s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_00545710(s32 id, s32 pick, s32 n) {
    u8 *base = (u8 *)D_00306590.message;
    s32 *tbl = (s32 *)(base + 4);
    s32 left = 0x40;
    s32 k = 0;
    s8 *p;

    if (tbl[0] == 0 || tbl[id * 2 + 1] == 0) {
        return;
    }
    p = (s8 *)(base + ((s32 *)(base + tbl[id * 2]))[1]);
    while (n != 0 && left-- != 0) {
        if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
            if (pick == k++) {
                p[2] = '1';
            } else {
                p[2] = '7';
            }
            n--;
        }
        p++;
    }
}
#endif

extern Vec3 D_006D5380;

/* Kind 3: up or down (message args[2], with "neither"): flag args[0], or args[4]; the camera set args[1]. */
void func_00545050(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00545050(Job *j) {
    Vec3 at = D_006D5380;
    s32 here;
    s32 off;
    s32 low;
    s32 say;

    if (func_00589C20() != 0) {
        j->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(US, 5)
        func_0058EB70(j->args[1], 0xFFFF);
        j->wait = 2;
        func_00545710(j->args[2], j->wait, 3);
        func_00574C00(j->args[2], 1);
        break;
    case 1:
        if (D_003063E0.pressed & 0xC) {
            func_001B6E80(0xB, 0);
            if (D_003063E0.pressed & 4) {
                j->wait = j->wait == 0 ? 2 : j->wait - 1;
            } else {
                j->wait = j->wait == 2 ? 0 : j->wait + 1;
            }
        } else if (D_0048BF60.unkC0 & 0x20) {
            func_001B6E80(0xC, 0);
            if (j->wait == 2) {
                j->step = 3;
            } else {
                j->step = 2;
            }
        } else if (D_0048BF60.unkC0 & 0x10) {
            j->step = 3;
        }
        func_00545710(j->args[2], j->wait, 3);
        func_00574C00(j->args[2], 1);
        break;
    case 2:
        say = 0;
        here = BIT(D_0048ADD0, j->args[0]);
        low = BIT(D_0048AC10, j->args[3]);
        off = BIT(D_0048AC10, j->args[3] + 1);
        if (j->wait == 0) {
            if (here != 0) {
                say = 1;
            } else if (off != 0) {
                say = 2;
            } else if (low != 0) {
                func_005403E0(j->args[0], 1);
            } else {
                say = 3;
                func_001B6FD0(&at, 0x7D);
            }
        }
        if (j->wait == 1) {
            if (here == 0) {
                say = 2;
                if (off == 0) {
                    say = 3;
                    func_001B6FD0(&at, 0x7D);
                }
            } else {
                say = 1;
                if (!BIT(D_0048AD90, j->args[4])) {
                    say = 2;
                    if (off == 0) {
                        say = 3;
                        func_001B6FD0(&at, 0x7D);
                        func_005403E0(j->args[4], 1);
                    }
                }
            }
        }
        if (say != 0) {
            func_005400E0(j->args[2] + say, 60);
        }
        /* fallthrough */
    case 3:
        if (j->args[1] != 0xFF) {
            CAMERA_BACK(j->args[1])
        }
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 4: a question (args[2]); while someone isn't in room 0x21 yet, another (args[3]); yes: flag args[0]
   and routine args[1]. */
void func_00545480(Job *j) {
    extern u32 D_0023BE14;      /* players */
    DrawObjFull *o;
    u32 i;
    s32 all;

    if (func_00589C20() != 0) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(US, 5)
        func_00574ED0(j, 1);
        func_00574C10(j->args[2], 1);
        break;
    case 1:
        if (func_00574F30(j, 2, 4) == 2) {
            all = 1;
            for (i = 0; i < D_0023BE14; i++) {
                o = &D_00476DD0[i];
                if ((u8)func_00634640(o, 0) == 0 && o->unk1E2 != 0x21) {
                    all = 0;
                }
            }
            if (all != 0) {
                j->step = 3;
            } else {
                func_00574ED0(j, 1);
                func_00574C10(j->args[3], 1);
            }
        } else {
            func_00574C10(j->args[2], 1);
        }
        break;
    case 2:
        func_00574F30(j, 3, 4);
        func_00574C10(j->args[3], 1);
        break;
    case 3:
        func_005403E0(j->args[0], 1);
        func_005405F0(j->args[1], 1, j->player);
        D_0048ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
        /* fallthrough */
    case 4:
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}

typedef struct {
    u16 v[2];
} TwoFlags;
extern TwoFlags D_0023A7B4;

/* In room 0x21: what 0x13 (0 or 1) does: its flag. */
void func_005457D0(s32 what, s32 which) {
    TwoFlags f = D_0023A7B4;

    if (what == 0x13 && D_00306590.unk1A == 0x1C && D_00306590.unk1C == 0x21 && (which == 0 || which == 1)) {
        func_005403E0(f.v[which], 1);
    }
}

/* Kind 9: a question (args[1]), looked at through camera set args[3]; yes: through args[4] for a while,
   flag args[0]. */
void func_00545A30(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00545A30(Job *j) {
    if (func_00589C20() != 0) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(US, 5)
        func_0058EB70(j->args[3], 0xFFFF);
        func_00574ED0(j, 1);
        func_00574C10(j->args[1], 1);
        break;
    case 1:
        func_00574F30(j, 2, 4);
        func_00574C10(j->args[1], 1);
        break;
    case 2:
        j->step = 3;
        j->wait = 40;
        CAMERA_BACK(j->args[3])
        func_0058EB70(j->args[4], 0xFFFF);
        func_005403E0(j->args[0], 1);
        break;
    case 3:
        if (--j->wait > 0) {
            break;
        }
        func_005400E0(j->args[1] + 1, 60);
        /* fallthrough */
    case 4:
        if (D_003AEF55[0] == j->args[3] || D_003AEF55[0] == j->args[4]) {
            D_003AEF56[0] = 0;
            D_003AEF84[D_003AEF55[0]].on = 0;
        }
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 10: a question (args[0]); yes: flag args[1] (once event 7 has come), bits args[2] and args[3]. */
void func_00545C80(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00545C80(Job *j) {
    if (func_00589C20() != 0) {
        j->step = 3;
    } else if (D_0048BF60.unkBD != 0) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(US, 5)
        func_00574ED0(j, 1);
        func_00574C10(j->args[0], 1);
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[0], 1);
        break;
    case 2:
        if ((D_0048ADD0[0] & 0x80) && !(D_0048AD90[(u32)j->args[1] >> 5] & (1 << (j->args[1] & 0x1F)))) {
            func_005403E0(j->args[1], 1);
        }
        D_0048ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
        D_0048AC10[(u32)j->args[3] >> 5] |= 1 << (j->args[3] & 0x1F);
        func_005400E0(j->args[0] + 1, 60);
        /* fallthrough */
    case 3:
        func_00540CC0(US, 0);
        /* fallthrough */
    case 4:
        func_00588E30(j);
        break;
    }
}
#endif

/* What kind 5 keeps from args on. */
typedef struct {
    s32 unk0;
    s32 routine;        /* 0x04 */
    s32 model;          /* 0x08: the first of its two room parts */
    s32 zone;           /* 0x0C */
    u32 bit;            /* 0x10: when it ends */
    Obj250L *part[2];   /* 0x14: what moves them */
    u8 n;               /* 0x1C */
    u8 done;            /* 0x1D: counted up by them */
} Doors;

/* Kind 5: two parts of the room open and close (func_006A3850), for a time or until bit `bit`. */
void func_00545EB0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00545EB0(Job *j) {
    Doors *d = (Doors *)j->args;
    Obj250L *p;
    s16 time;
    s16 i;

    switch (j->step) {
    case 0:
        j->step = 1;
        d->n = 0;
        d->done = 0;
        time = D_00306590.unkC != 0 ? 0x78 : 0xF0;
        for (i = 0; i < 2; i++) {
            p = func_00543800(j, func_006A3850);
            if (p != NULL) {
                p->unk6 = func_00551690(d->model + i);
                p->unk12 = time;
                d->part[i] = p;
                d->n++;
            } else {
                d->part[i] = NULL;
            }
        }
        func_005405F0(d->routine, 1, j->player);
        j->unk3 = 6;
        return;
    case 1:
        if (d->done == d->n) {
            j->step = 2;
            func_005AC1F0(d->zone);
            for (i = 0; i < 2; i++) {
                if (d->part[i] == NULL) {
                    d->done++;
                }
            }
        }
        break;
    case 2:
        if (d->done == d->n * 2) {
            j->step = 3;
            func_005AC1C0(d->zone);
            for (i = 0; i < 2; i++) {
                if (d->part[i] == NULL) {
                    d->done++;
                }
            }
        }
        break;
    case 3:
        if (d->done >= d->n * 3) {
            j->step = 4;
            j->unk9[0] = D_00306590.unkC != 0 ? 0x258 : 0x4B0;
        }
        break;
    case 4:
        if ((s8)j->unk9[0] == 0) {
            j->step = 5;
        }
        j->unk9[0]--;
        break;
    case 5:
        func_005405F0(d->routine, 0, j->player);
        func_00588E30(j);
        return;
    case 6:
        func_005AC1C0(d->zone);
        func_005405F0(d->routine, 0, j->player);
        func_00588E30(j);
        return;
    }
    if (BIT(D_0048AC10, d->bit)) {
        func_005AC1C0(d->zone);
        func_005405F0(d->routine, 0, j->player);
        for (i = 0; i < 2; i++) {
            if (d->part[i] != NULL) {
                d->part[i]->unk8[0] = 0x63;
                d->part[i] = NULL;
            }
        }
        func_00588E30(j);
    }
}
#endif

/* ---- the air ducts ---- */

/* What moves a room part (scriptops2.c). */
typedef struct {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 unk7[0x10 - 7];
    s16 wait;           /* 0x10 */
    u8 unk12[0x24 - 0x12];
    void *moves;        /* 0x24 */
    u8 unk28[0x30 - 0x28];
    Mat44 mtx;          /* 0x30 (its place: 0x60) */
} PartTask;

extern void *D_0023A7A0[2];     /* how a lid moves: open, or once it is open */
void func_001B70B0(f32 *pos, s32 se);
void func_005A79E0(u8 k, Mat44 *m);
void func_00684930(void *t);

/* The man of leeches at lid `which` of room: opens it (its flag 0x60.., while we are there): 0, 1 its bit was
   set already, 2 it is open, -1 for none. */
s8 func_00545840(s8 room, s8 which);
#ifdef NON_MATCHING   /* first draft */
s8 func_00545840(s8 room, s8 which) {
    Place *p = D_006D5240;
    PartTask *t;
    s8 part = -1;
    s8 was;
    s32 id;
    u32 i;

    was = 2;
    for (i = 0; i < 0x22; i++, p++) {
        if (p->room == room && p->which == which) {
            part = p->part;
            was = BIT(D_0048AC10, i + 0x60) != 0;
            break;
        }
    }
    if (part == -1) {
        return was;
    }
    id = i + 0x60;
    if (BIT(D_0048ADD0, id) || D_00306590.unk1C != room) {
        return 2;
    }
    func_005403E0(id, 1);
    D_0048ADD0[id / 32] |= 1 << (id & 0x1F);
    if (was >= 2) {
        was = 0;
    }
    t = func_00543800(NULL, func_00684930);
    if (t != NULL) {
        t->model = (*(u8 **)(D_00306590.script + 0x8004))[part];
        t->unk4 = 0;
        func_005A79E0(t->model, &t->mtx);
        t->moves = D_0023A7A0[was];
        t->wait = 0;
        func_001B70B0(t->mtx.m[3], was + 0x29);
    }
    return was;
}
#endif

typedef struct {
    u16 room;
    u16 zone;           /* its message zone there */
    u16 model;          /* the first of the plan's parts */
} Duct;
extern Duct D_006D5390[6];      /* the lift's stops: rooms 30, 25, 6, 22, 9, 34 (B2F to the roof) */
extern u8 D_0023A7B8[8];        /* the camera set of the plan */
extern char D_00709640[];

/* What the zone of one has (from 0x44 on). */
typedef struct {
    s32 room;           /* 0x44: where to */
    s32 zone;           /* 0x48 */
    Vec3 out;           /* 0x4C: where one climbs down, */
    s32 outHeading;     /* 0x58 */
    Vec3 in;            /* 0x5C: and to */
    s32 inHeading;      /* 0x68 */
    u8 unk6C[4];
    u32 time;           /* 0x70 */
} DuctZone;
#define DUCT(z) ((DuctZone *)&(z)->unk44)

/* The one in this room. */
static inline s32 duct_here(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_00306590.unk1C == D_006D5390[i].room) {
            break;
        }
    }
    return i;
}

/* Kind 6: in the lift (named Duct here by an earlier mistake): the plan, and where to (the ones whose bits 0x10.. are set); it goes there (flag
   routine args[2]) or back down (args[1] ends). args[0]: which. */
void func_00546210(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00546210(Job *j) {
    DrawObjFull *o = US;
    Zone *z;
    char buf[0x5C];
    char *text;
    char *s;
    char *t;
    s32 i;
    s32 k;
    s32 n;
    s16 was;

    D_0048BF60.unkB9 = 7;
    switch (j->step) {
    case 0:
        i = duct_here();
        func_006AE930();
        func_00637BD0(o, &DUCT(func_00551950(D_006D5390[i].zone))->out.x);
        func_00540CC0(o, 0x29);
        func_0058EB70(D_0023A7B8[j->args[0]], 0xFFFE);
        j->step = 1;
        j->unk5 = 3;
        j->wait = 0;
        j->unkE = 0;
        j->unk3 = 8;
        func_005A7AF0();
        for (i = 0; i < 6; i++) {
            if (BIT(D_0048AC10, i + 0x10)) {
                if (D_00306590.unk1C != D_006D5390[i].room) {
                    j->unk74[j->unkE] = i;
                    j->unkE++;
                }
            } else {
                func_005A7AB0(i + D_006D5390[j->args[0]].model, 0xFF808080);
            }
        }
        /* fallthrough */
    case 1:
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, func_001C0020(0xE));
        j->wait++;
        if (!(D_003063E0.cur & 0xF) || j->wait >= 31) {
            j->unk5 = 3;
            j->step = 3;
            j->wait = 0;
        }
        break;
    case 3:
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, func_001C0020(0xE));
        was = j->wait;
        if (D_003063F8.pressed & 4) {
            j->wait = was - 1;
        }
        if (D_003063F8.pressed & 8) {
            j->wait++;
        }
        if (j->wait != was) {
            func_001B6E80(0xB, 0);
        }
        if (j->wait < 0) {
            j->wait = 0;
        } else {
            j->wait = j->unkE < j->wait ? j->unkE : j->wait;
        }
        if (D_0048BF60.unkC0 & 0x20) {
            if (j->wait == j->unkE) {
                j->unk5 = 5;
                j->step = 5;
            } else {
                j->unk5 = 4;
                j->step = 4;
            }
        } else if (D_0048BF60.unkC0 & 0x10) {
            j->unk5 = 5;
            j->step = 5;
        }
        s = buf;
        sprintf(s, D_00709640);
        strlen(s);
        for (i = 0; i < j->unkE + 1; i++) {
            if (i == j->unkE) {
                t = func_001C0020(0x15);
            } else {
                t = func_001C0020(j->unk74[i] + 0xF);
            }
            n = strlen(t);
            for (k = 0; k < n; k++) {
                *s++ = *t++;
                if (j->wait == i && k == 2) {
                    s[-1] = '1';
                }
            }
        }
        *s = 0;
        text = buf;
        func_00574D30(&text, 1, 1, 0x50, 0x198);
        break;
    case 4:
        z = func_00551950(D_006D5390[duct_here()].zone);
        DUCT(z)->room = D_006D5390[j->unk74[j->wait]].room;
        DUCT(z)->zone = D_006D5390[j->unk74[j->wait]].zone;
        z->who = o;
        z->unk3E = z->unk31;
        func_005405F0(j->args[2], 1, j->player);
        func_005910F0(z);
        func_001B6FD0(NULL, 0x87);
        j->unk5 = 7;
        j->step = 7;
        break;
    case 5:
        z = func_00551950(D_006D5390[duct_here()].zone);
        o->unkAC8 = DUCT(z)->outHeading;
        o->unk92 = DUCT(z)->outHeading;
        *(Vec3 *)o->unkABC = DUCT(z)->out;
        o->unkACC = DUCT(z)->time;
        o->unkAEA = 0;
        func_00540CC0(o, 0x1D);
        func_006383C0(o);
        D_003AEF56[0] = 0;
        func_00540370(j->args[1]);
        j->unk5 = 6;
        j->step = 6;
        break;
    case 6:
        if (o->act[0] != 1 || o->act[1] != 0x61) {
            func_00588E30(j);
        }
        break;
    case 7:
        break;
    case 8:
        j->step = 2;
        j->unk3 = 8;
        break;
    case 2:
        j->step = j->unk5;
        if ((s8)j->unk5 == 3) {
            func_0058EB70(D_0023A7B8[j->args[0]], 0xFFFE);
            func_005A7AF0();
            for (i = 0; i < 6; i++) {
                if (!BIT(D_0048AC10, i + 0x10)) {
                    func_005A7AB0(i + D_006D5390[j->args[0]].model, 0xFF808080);
                }
            }
        }
        if ((s8)j->unk5 != 6) {
            func_00540CC0(o, 0x29);
        }
        break;
    }
}
#endif

/* Kind 11: we climb out of one; once clear of its zone we stand where the way goes. */
void func_00546980(Job *j) {
    DrawObjFull *o = US;
    Zone *z;
    f32 at[4];
    s32 i;

    if (o->unkBA0 & GAME(0x20000, 0x4000000)) {
        j->step = 2;
    }
    o->unkBA4 |= 0x4000000;
    switch (j->step) {
    case 0:
        i = duct_here();
        j->step = 1;
        j->wait = i;
        z = func_00551950(D_006D5390[j->wait].zone);
        o->unkAEA = 60;
        o->unkAC8 = DUCT(z)->inHeading;
        *(Vec3 *)o->unkABC = DUCT(z)->in;
        o->unkACC = DUCT(z)->time;
        o->unkAEA = 0;
        func_00540CC0(o, 0x1D);
        break;
    case 1:
        if (func_005AC010(func_00551950(D_006D5390[j->wait].zone), o->unk38) == 0) {
            break;
        }
        func_00829640(at, o);
        func_00540CC0(o, 0x27);
        func_00637BD0(o, at);
        j->step = 2;
        /* fallthrough */
    case 2:
        func_00588E30(j);
        break;
    }
}

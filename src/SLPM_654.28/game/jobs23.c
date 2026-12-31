#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "pad.h"
#include "job.h"
#include "zone.h"
#include "script.h"
#include "actions.h"
#include "jobs.h"

/* GAME.BIN: scenario 0x23's jobs ("below freezing point"; D_006D65A0 lists them by kind): the locks'
   numbers, the elevator, what breaks on its own. The switches below (func_0064E600: take, func_0064EC30:
   0 it is ours, 1 it is taken, 2 not known yet) keep two players from using the same thing. */

extern Ctrl D_003063E0;         /* player 1's pad */
extern Ctrl D_003063F8;         /* the same with repeat */
extern u32 D_0048AC10[];        /* the scene's bits */
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */

s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001AF5C0(DrawObjFull *o);
u16 func_001ADEF0(s32 which);
void func_001B3720(s32 rank, s32 x, s32 y, s32 timer, s32 size, char *text);
void func_001B6E80(s32 id, s32 bank);
void func_001B6FD0(void *pos, s32 se);
void func_0018F7C0(f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_005400E0(u16 id, s32 timer);
void func_00540CC0(DrawObjFull *o, u8 how);
void func_005403E0(s32 id, u8 arg);
void func_005405F0(u32 id, s32 on, u8 player);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
void func_00574E70(s32 timer);
void func_00574ED0(Job *j, s8 first);
s8 func_00574F30(Job *j, s8 yes, s8 no);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00588E30(Job *j);
s32 func_00589B70(Job *j, s8 last, s32 letgo);
s32 func_00589C90(void);
void func_0058EB70(u8 a, u16 b);
void func_005910F0(void *a);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id);
ret_u8 func_005C14C0(DrawObjFull *o, s32 id);
void *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
void func_0064E600(s32 i, s32 take, s16 value);
s32 func_0064EC30(s32 n);
void func_00684C70(void *t);
void func_00687DC0(s32 a, s32 id);

/* ---- texts ---- */

/* Message id (one or two lines) for timer frames, from the room's messages. */
void func_00574C40(s32 id, s32 timer, s32 rank);
#ifdef NON_MATCHING   /* first draft */
void func_00574C40(s32 id, s32 timer, s32 rank) {
    u8 *base = (u8 *)D_00306590.message;
    s32 *tbl = (s32 *)(base + 4);
    s32 *ofs;
    s32 lines;
    s32 was;

    if (tbl[0] == 0) {
        return;
    }
    lines = tbl[id * 2 + 1];
    ofs = (s32 *)(base + tbl[id * 2]);
    was = lines--;
    if (was != 0) {
        func_001B3720(rank, 0x50, 0x17C, (u16)timer, 0x18, (char *)base + ofs[0]);
        if (lines != 0) {
            func_001B3720(rank, 0x50, 0x198, (u16)timer, 0x18, (char *)D_00306590.message + ofs[1]);
        }
    }
    func_00687DC0(0, id);
}
#endif

void func_00574C00(s32 id, s32 timer) {
    func_00574C40(id, timer, 0);
}

/* With the two answers. */
void func_00574C10(s32 id, s32 timer) {
    func_00574C40(id, timer, 0);
    func_00574E70(timer);
}

/* n lines at x, y. */
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
#ifdef NON_MATCHING   /* first draft */
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y) {
    s32 was = n;

    n = (u8)(was - 1);
    if (was != 0) {
        func_001B3720(0, x, y, (u16)timer, 0x18, text[0]);
        if (n != 0) {
            func_001B3720(0, x, y + 0x16, (u16)timer, 0x18, text[1]);
        }
    }
}
#endif

void func_00574DD0(char **text, s32 timer, s32 n, s32 rank);
#ifdef NON_MATCHING   /* first draft */
void func_00574DD0(char **text, s32 timer, s32 n, s32 rank) {
    s32 was = n;

    n = (u8)(was - 1);
    if (was != 0) {
        func_001B3720(rank, 0x50, 0x17C, (u16)timer, 0x18, text[0]);
        if (n != 0) {
            func_001B3720(rank, 0x50, 0x198, (u16)timer, 0x18, text[1]);
        }
    }
}
#endif

void func_00574D20(char **text, s32 timer, s32 n) {
    func_00574DD0(text, timer, n, 0);
}


/* ---- shared ---- */

/* Whether we can't go on with it: we were hurt or a menu is up. */
s32 func_00589C20(void) {
    DrawObjFull *o = US;

    if ((o->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90() != 0) {
        return 1;
    }
    return 0;
}

/* ---- the locks' numbers ---- */

extern u8 D_006D6570[][4];      /* the numbers that open them */
extern u8 D_006D6594[4];
extern u8 D_0023A860[2];        /* the letters of 0 (two bytes each), */
extern u8 D_0023A864[2];        /* and of 10 */


static inline u16 two_bytes(u8 *p) {
    return (u16)(p[0] << 8) | p[1];
}

/* The dialled number into its text: the digit chosen in colour. */
void func_00586E40(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00586E40(Job *j) {
    char *t = DIAL_TEXT;
    char *p;
    s32 i;
    s32 colour;
    u16 c;
    s16 d;

    for (i = 0; i < 4; i++) {
        colour = 0x37;
        if (i == DIAL(j)->at) {
            colour = 0x31;
        }
        p = t + i * 6;
        p[8] = colour;
        d = DIAL(j)->digit[i];
        if (d < 10) {
            c = (u8)d + two_bytes(D_0023A860);
        } else {
            c = (u8)(d - 10) + two_bytes(D_0023A864);
        }
        p[10] = c >> 8;
        p[11] = c;
    }
}
#endif

/* Whether the number is `n`. */
s32 func_00586C20(Job *j, u8 *n) {
    if (n[0] == *(u8 *)&DIAL(j)->digit[0] && n[1] == *(u8 *)&DIAL(j)->digit[1] && n[2] == *(u8 *)&DIAL(j)->digit[2]
        && n[3] == *(u8 *)&DIAL(j)->digit[3]) {
        return 1;
    }
    return 0;
}

/* The dial, digits 0 to `last`: confirmed the next step comes, cancelled step `off`. */
void func_00586C80(Job *j, s16 last, s8 off, s32 msg);
#ifdef NON_MATCHING   /* first draft */
void func_00586C80(Job *j, s16 last, s8 off, s32 msg) {
    s16 *d;
    s16 v;

    if ((D_003063F8.pressed & 3) || (D_003063E0.pressed & 0xC)) {
        func_001B6E80(0xB, 0);
    }
    if (D_003063F8.pressed & 1) {
        d = &DIAL(j)->digit[DIAL(j)->at];
        v = *d;
        *d = v >= last ? 0 : v + 1;
    } else if (D_003063F8.pressed & 2) {
        d = &DIAL(j)->digit[DIAL(j)->at];
        v = *d;
        *d = v <= 0 ? last : v - 1;
    } else if (D_003063E0.pressed & 4) {
        v = DIAL(j)->at;
        DIAL(j)->at = v <= 0 ? 0 : v - 1;
    } else if (D_003063E0.pressed & 8) {
        v = DIAL(j)->at;
        DIAL(j)->at = v >= 3 ? 3 : v + 1;
    } else if (D_0048BF60.unkC0 & 0x20) {
        j->step++;
        func_001B6E80(0xC, 0);
        return;
    } else if (D_0048BF60.unkC0 & 0x10) {
        j->step = off;
    }
    func_00586E40(j);
    func_00574C00(msg, 1);
    func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
}
#endif


/* Kind 0: a door with four digits (0 to 9): flag args[1] when it opens; args[3] the camera set,
   args[4] the message. */
void func_005864D0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005864D0(Job *j) {
    s32 n;

    if (func_00589C20() != 0) {
        j->step = 6;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (j->step < 4 && BIT(D_0048AD90, j->args[1])) {   /* someone else opened it */
        BUSY(US, 5)
        j->args[3] = 3;
        func_0058EB70(j->args[3], 0xFFFF);
        j->step = 4;
        j->wait = 0x78;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        BUSY(US, 5)
        func_0058EB70(j->args[3], 0xFFFF);
        func_00574ED0(j, 1);
        DIAL_STARTS(j)
        func_00574C10(j->args[4], 1);
        break;
    case 1:
        if (func_00574F30(j, 2, 6) == 2) {
            j->args[4]++;
            func_00574C00(j->args[4], 1);
            func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
        } else {
            func_00574C10(j->args[4], 1);
        }
        break;
    case 2:
        func_00586C80(j, 9, 6, j->args[4]);
        break;
    case 3:
        n = 0;
        if (D_0048AC10[0] & 0x20000000) {
            n = 1;
        }
        if (D_0048AC10[0] & 0x40000000) {
            n = 2;
        }
        if (func_00586C20(j, D_006D6570[n]) == 1) {
            func_005403E0(j->args[1], 1);
            j->args[3] = 3;
            func_0058EB70(j->args[3], 0xFFFF);
            j->step = 4;
            j->wait = 0x78;
            func_001B6FD0(NULL, 0x4F);
        } else {
            j->step = 5;
            j->args[4]++;
            func_005400E0(j->args[4], 60);
        }
        break;
    case 4:
        if (--j->wait >= 0) {
            break;
        }
        /* fallthrough */
    case 5:
    case 6:
        if (j->args[3] != 0xFF) {
            CAMERA_BACK(j->args[3])
        }
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 15: one with digits and letters, which opens three things (flags args[0..2], the last one once
   event 19 has come). */
void func_005868A0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005868A0(Job *j) {
    s32 n;
    s32 which;
    u16 say;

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
        DIAL_STARTS(j)
        func_00574C10(j->args[4], 1);
        break;
    case 1:
        if (func_00574F30(j, 2, 4) == 2) {
            func_00574C00(j->args[4] + 1, 1);
            func_00574D30(&DIAL_TEXT, 1, 1, 0x50, 0x198);
        } else {
            func_00574C10(j->args[4], 1);
        }
        break;
    case 2:
        func_00586C80(j, 0x23, 4, j->args[4] + 1);
        break;
    case 3:
        n = 3;
        if (D_0048AC10[1] & 0x40000000) {
            n = 4;
        }
        if (D_0048AC10[1] & 0x80000000) {
            n = 5;
        }
        which = -1;
        say = 6;
        if (func_00586C20(j, D_006D6570[n]) == 1) {
            which = 0;
        }
        if (func_00586C20(j, D_006D6570[n + 3]) == 1) {
            which = 1;
        }
        if (func_00586C20(j, D_006D6594) == 1) {
            if (D_0048AD90[0] & 0x80000) {
                which = 2;
            } else {
                say = 7;
            }
        }
        if (which != -1) {
            say = 5;
            if (!BIT(D_0048AD90, j->args[which])) {
                func_005403E0(j->args[which], 1);
                func_001B6FD0(NULL, 0x4F);
                say = which + 2;
            }
        }
        if (say != 4) {
            func_005400E0(j->args[4] + say, 60);
        }
        /* fallthrough */
    case 4:
        CAMERA_BACK(j->args[3])
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}
#endif

/* ---- the rest, by kind ---- */

extern s16 D_00473160[2];    /* (D_00472F90) what the room's two shutters can still take */

typedef struct {
    u8 unk0[4];
    u8 *models;         /* 0x04 */
    u8 unk8[8];
    s32 *moves;         /* 0x10 */
} ScriptData;
#define SCRIPT_DATA ((ScriptData *)(D_00306590.script + 0x8000))

/* What the shutters' job keeps from args on (by shutter). */
typedef struct {
    s32 flag;           /* 0x00: when it breaks */
    s32 unk4;
    s32 model;          /* 0x08: its room part (the next: the other's) */
    s32 unkC;
    s32 unk10;
    u8 *task;           /* 0x14: its shaking */
} Shutter;

/* Kind 16: two shutters: each shakes when it is hit and is gone when it can't take more. */
void func_00586F00(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00586F00(Job *j) {
    s32 gone = 0;
    s32 i;
    u8 *a;
    u8 *t;
    s16 *was;
    ScriptData *d;

    if (j->step == 0) {
        j->step = 1;
        j->wait = D_00473160[0];
        j->unkE = D_00473160[1];
        *(s32 *)&j->unk74[0] = 0;
        *(s32 *)&j->unk74[4] = 0;
    }
    for (i = 0; i < 2; i++) {
        a = (u8 *)&j->args[i];
        if (BIT(D_0048AD90, *(s32 *)a)) {
            gone++;
            continue;
        }
        was = &j->wait + i;
        if (D_00473160[i] <= 0) {
            t = FIELD(a, u8 *, 0x14);
            if (t != NULL && *(s8 *)t == 1 && FIELD(t, Job *, 0x28) == j) {
                func_005A7A60(t[6]);
                func_005436F0(t);
            }
            func_005403E0(*(s32 *)a, 1);
        } else if (D_00473160[i] < *was) {
            t = FIELD(a, u8 *, 0x14);
            if (t != NULL && *(s8 *)t == 1 && FIELD(t, Job *, 0x28) == j) {
                func_005A7A60(t[6]);
                func_005436F0(t);
            }
            FIELD(a, u8 *, 0x14) = NULL;
            t = func_00543800(j, func_00684C70);
            if (t != NULL) {
                d = SCRIPT_DATA;
                t[6] = d->models[FIELD(a, s32, 8)];
                func_005A79E0(t[6], (Mat44 *)(t + 0x30));
                t[4] = 0;
                FIELD(t, u8 *, 0x24) = (u8 *)d + d->moves[2];
                FIELD(t, s16, 0x10) = 0;
                FIELD(a, u8 *, 0x14) = t;
            }
            *was = D_00473160[i];
        }
    }
    if (gone == 2) {
        func_00588E30(j);
    }
}
#endif

/* Kind 1: something to do, asked first (message args[4]; Alyssa's is the next): flag args[1]. */
void func_00587120(Job *j) {
    DrawObjFull *o = US;

    if (func_00589C20() != 0) {
        j->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(o, 8)
        func_00574ED0(j, 1);
        if (o->unkB98 == 6) {
            j->args[4]++;
        }
        func_00574C10(j->args[4], 1);
        break;
    case 1:
        func_00574F30(j, 2, 4);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_005403E0(j->args[1], 1);
        func_00540CC0(o, 0);
        func_001B6FD0(o->unk38, 0x66);
        /* fallthrough */
    case 4:
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}

typedef struct {
    f32 pos[3];
    s16 heading;
    s16 unkE;
} StandAt;

extern StandAt D_006D6660[];

/* Kind 2: we go to a place (args[2]) and do something there: flag args[1] after a while. */
void func_005872A0(Job *j) {
    DrawObjFull *o;
    StandAt *p;

    switch (j->step) {
    case 0:
        p = &D_006D6660[j->args[2]];
        o = US;
        o->unkABC[0] = p->pos[0];
        o->unkABC[1] = p->pos[1];
        o->unkABC[2] = p->pos[2];
        o->unkAC8 = p->heading;
        func_00540CC0(US, 0x16);
        o->unkAD4 = 2;
        if (D_00306590.unk1C == 0x13) {
            j->wait = 30;
        } else {
            j->wait = 60;
        }
        j->step++;
        j->unk3 = 2;
        /* fallthrough */
    case 1:
        if (--j->wait >= 0) {
            break;
        }
        /* fallthrough */
    case 2:
        func_005403E0(j->args[1], 1);
        func_00588E30(j);
        break;
    }
}

extern Vec3 D_006D6680;

/* Kind 3: a switch (message args[4]): routine args[0] runs. */
void func_005873F0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005873F0(Job *j) {
    u8 on = 0;
    Vec3 at = D_006D6680;

    if (func_00589C20() != 0) {
        j->step = 3;
        DIAL(j)->digit[3] = 0;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        BUSY(US, 7)
        func_00574ED0(j, 1);
        func_00574C10(j->args[4], 1);
        DIAL(j)->digit[3] = 0;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_001B6FD0(&at, 0x75);
        on = 1;
        DIAL(j)->digit[3] = 20;
        /* fallthrough */
    case 3:
        j->step = 4;
        func_005405F0(j->args[0], on, j->player);
        /* fallthrough */
    case 4:
        if (--DIAL(j)->digit[3] < 0) {
            func_00540CC0(US, 0);
            func_00588E30(j);
        }
        break;
    }
}
#endif

/* Kind 4: a look (camera set args[3]) and a question (args[4]); yes: message args[2]. */
void func_005875C0(Job *j) {
    func_00589B70(j, 3, 0);
    switch (j->step) {
    case 0:
        if (j->args[3] != 0xFF) {
            func_0058EB70(j->args[3], 0xFFFF);
        }
        BUSY(US, 5)
        func_00574ED0(j, 1);
        func_00574C10(j->args[4], 1);
        j->step++;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_005400E0(j->args[2], 60);
        /* fallthrough */
    case 3:
        CAMERA_BACK(j->args[3])
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}

/* Kind 6: how many rooms were gone through: enough of them, and in room 0x18 routine args[0] runs. */
void func_00587770(Job *j) {
    DrawObjFull *o = &D_00476DD0[j->player];

    if ((D_0048AD90[2] & 0x8000)
        || func_001AF4D0() == 1 || (u8)func_00634640(o, 0) != 0 || (o->unkBA0 & 8)) {
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        if (D_0048BE70.unkCC != D_00306590.unk1C) {
            D_0048BE70.unkCC = D_00306590.unk1C;
            if (D_0048BE70.unkCC == 0x18 && D_0048BE70.unkC8 != 0xFF) {
                D_0048BE70.unkC8++;
            }
        }
        if (D_00306590.unk1C == 0x18 && D_0048BE70.unkC8 >= D_0048BE70.unkD0) {
            j->step = 1;
        } else {
            func_00588E30(j);
        }
        break;
    case 1:
        func_0064E600(0, 1, 30);
        j->step = 2;
        break;
    case 2:
        switch (func_0064EC30(0)) {
        case 0:
            func_005403E0(j->args[1], 1);
            func_005405F0(j->args[0], 1, j->player);
            /* fallthrough */
        case 1:
            j->step = 3;
            break;
        case 2:
            break;
        }
        break;
    case 3:
        func_00588E30(j);
        break;
    }
}

/* Lets camera set n and us go. */
void func_00588A00(s32 n) {
    CAMERA_BACK((u8)n)
    func_00540CC0(US, 0);
}

/* Kind 8: the elevator's panel (switch 1): flag args[1] and routine args[3]; then flag args[0]. */
void func_00587940(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00587940(Job *j) {
    u8 was = j->step;

    if (func_00589B70(j, 6, 0) != 0) {
        switch (was) {
        case 0:
            j->step = 7;
            /* fallthrough */
        case 1:
        case 2:
            func_00588A00(7);
            break;
        default:
            j->step = was;
            j->unk5 = 1;
            break;
        }
    }
    switch (j->step) {
    case 0:
        func_0064E600(1, 1, 300);
        j->step = 1;
        break;
    case 1:
        switch (func_0064EC30(1)) {
        case 0:
            j->step = 2;
            func_0058EB70(7, 0xFFFF);
            func_00574ED0(j, 1);
            func_00574C10(j->args[4], 1);
            break;
        case 1:
            func_00540CC0(US, 0);
            j->step = 6;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (func_00574F30(j, 3, 6) == 6) {
            func_00588A00(7);
        }
        func_00574C10(j->args[4], 1);
        break;
    case 3:
        func_005403E0(j->args[1], 1);
        func_005405F0(j->args[3], 1, j->player);
        j->step = 4;
        j->wait = 40;
        break;
    case 4:
        if (--j->wait < 0) {
            j->step = 5;
            func_005403E0(j->args[0], 1);
            if ((s8)j->unk5 == 0) {
                func_00588A00(7);
            }
        }
        break;
    case 5:
        if (BIT(D_0048AD90, j->args[0])) {
            break;
        }
        /* fallthrough */
    case 6:
        func_0064E600(1, 0, 0);
        /* fallthrough */
    case 7:
        D_0048AC10[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        D_0048ACD0[(u32)j->args[2] >> 5] &= ~(1 << (j->args[2] & 0x1F));
        func_00588E30(j);
        break;
    }
}
#endif

/* Whether o has an item of kind id. */
s32 func_005889D0(DrawObjFull *o, s32 id) {
    return (u8)func_005C14C0(o, id) != 0;
}

/* Kind 14: item 0x135 is used here (switch 2, messages args[1] on): flag args[0]. */
void func_00587C10(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00587C10(Job *j) {
    DrawObjFull *o = US;

    if (func_00589C20() != 0) {
        j->step = 5;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        func_005400E0(j->args[1], 60);
        if (func_005889D0(o, 0x135) == 1) {
            j->step = 1;
            j->wait = 60;
            j->unk3 = 6;
            BUSY(o, 5)
            func_0064E600(2, 1, 300);
        } else {
            j->step = 7;
            break;
        }
        /* fallthrough */
    case 1:
        switch (func_0064EC30(2)) {
        case 0:
            if (BIT(D_0048AD90, j->args[0])) {
                j->step = 5;
            } else {
                j->step = 2;
            }
            break;
        case 1:
            j->step = 5;
            break;
        case 2:
            j->wait--;
            break;
        }
        /* fallthrough */
    case 2:
        if (--j->wait < 0) {
            func_00574ED0(j, 1);
            func_00574C10(j->args[1] + 1, 1);
            j->step = 3;
        }
        break;
    case 3:
        func_00574F30(j, 4, 5);
        func_00574C10(j->args[1] + 1, 1);
        break;
    case 4:
        func_005400E0(j->args[1] + 2, 60);
        func_005403E0(j->args[0], 1);
        func_005842A0(o, 0x135);
        /* fallthrough */
    case 5:
        func_00540CC0(o, 0);
        /* fallthrough */
    case 6:
        func_0064E600(2, 0, 0);
        /* fallthrough */
    case 7:
        func_00588E30(j);
        break;
    }
}
#endif

/* Kind 9: a question (args[1]); yes: flag args[0] and message args[2]. */
void func_00587E50(Job *j) {
    if (func_00589C20() != 0) {
        j->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        BUSY(US, 5)
        func_00574ED0(j, 1);
        func_00574C10(j->args[1], 1);
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[1], 1);
        break;
    case 2:
        func_005403E0(j->args[0], 1);
        func_005400E0(j->args[2], 60);
        /* fallthrough */
    case 3:
        func_00540CC0(US, 0);
        func_00588E30(j);
        break;
    }
}

extern u8 D_0023A868[8];        /* by chance: rooms to go through before someone comes, */
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];

/* Kind 5: at the start: what is where in this game. */
void func_00587FC0(Job *j) {
    s32 r = func_001ADEF0(0) & 7;
    s32 n;

    D_0048BE70.unkD0 = D_0023A868[r];
    D_0048BE70.unkCC = 1;
    D_0048BE70.unkC8 = 0;
    n = j->args[0] + D_0023A870[(r + (func_001ADEF0(0) >> 3)) & 7];
    func_005405F0(n, 1, j->player);
    n = (n + (func_001ADEF0(0) >> 6)) % 3;
    func_005405F0(n + 0x1C, 1, j->player);
    func_005405F0((n ^ func_001ADEF0(0)) % 3 + 0x3D, 1, j->player);
    func_005405F0(D_006D6690[(func_001ADEF0(0) + func_001ADEF0(2)) & 0xF][D_0048BF60.unk1D] + 0x45, 1, j->player);
    D_0048ACD0[2] |= 0x1000000;
    if (func_001AF4D0() == 1) {
        func_005403E0(0x70, func_001ADEF0(1) & 1);
        func_005403E0(0x71, func_001ADEF0(1) & 1);
        func_005403E0(0x72, func_001ADEF0(1) & 1);
        D_0048ACD0[0x12] |= 0x1000000;
        D_0048ACD0[0x22] |= 0x1000000;
    }
    func_00588E30(j);
}

/* Kind 10: switch args[0] ours: routine args[1]. */
void func_005881C0(Job *j) {
    DrawObjFull *o = US;

    if (func_00589C20() != 0) {
        j->step = 2;
    } else {
        D_0048BF60.unkB9 = 3;
        o->unk31[1] = 0xFF;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        BUSY(o, 5)
        func_0064E600(j->args[0], 1, 300);
        j->unk3 = 2;
        break;
    case 1:
        switch (func_0064EC30(j->args[0])) {
        case 0:
            func_005405F0(j->args[1], 1, j->player);
            /* fallthrough */
        case 1:
            func_00540CC0(o, 0);
            func_00588E30(j);
            break;
        case 2:
            break;
        }
        break;
    case 2:
        func_0064E600(j->args[0], 0, 0);
        func_00540CC0(o, 0);
        func_00588E30(j);
        break;
    }
}

extern Vec3 D_006D66D0;

/* Kind 11 */
void func_00588310(Job *j) {
    Vec3 at = D_006D66D0;
    f32 m[16];

    func_0018F7C0(m);
    m[0] = 0.0f;
    func_005ACD50((u8 *)US, m, (f32 *)&at, 1);
    func_00588E30(j);
}

void func_005883A0(Job *j) {
    if (D_00306590.unk1A == 0x23 && D_00306590.unk1C == 0x20) {
        func_005403E0(0x28, 1);
    }
}

/* Kind 12: in the cold: everyone's breath, now and then. */
void func_005883E0(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_005883E0(Job *j) {
    DrawObjFull *o;
    f32 *m;
    f32 v[3];
    s16 *left;
    u8 *e;
    s32 i;

    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (o->unk1E2 != D_00306590.unk1C || (o->unkBA0 & GAME(0x160, 0x1C0))) {
            continue;
        }
        left = &j->wait + i;
        if (--*left < 0) {
            m = FIELD(FIELD(o, u8 *, 0x34), f32 *, 0x874);
            v[0] = 0.0f;
            v[1] = -10.0f;
            v[2] = 20.0f;
            func_00191410(v, m);
            v[0] += m[12];
            v[1] += m[13];
            v[2] += m[14];
            e = func_00620DA0(NULL, v, 0, 0x1F, 0, 0x1A193);
            if (e != NULL) {
                e[1] = 0;
                FIELD(e, DrawObjFull *, 0x24) = o;
                e[3] = 0x16;
                e[4] = 0;
                *left = FIELD(e, s16, 0x240) / 2 + (func_001ADEF0(1) & 0xF);
            }
        }
    }
}
#endif

typedef struct {
    s16 t[8];
} Waits;
extern Waits D_006D66E0;

/* Kind 17: routine args[0] after a time by chance (or never). */
void func_00588570(Job *j) {
    Waits w = D_006D66E0;

    if (j->step == 0) {
        j->wait = w.t[func_001ADEF0(1) & 7];
        if (j->wait == 0) {
            func_00588E30(j);
            return;
        }
        j->step = 1;
    }
    if (--j->wait < 0) {
        func_005405F0(j->args[0], 1, j->player);
        func_00588E30(j);
    }
}

/* Kind 18: the player's item 0x34C2 is gone. */
void func_00588620(Job *j) {
    func_005842A0(&D_00476DD0[j->player], 0x34C2);
    func_00588E30(j);
}

/* The message zone (kind 1) with id n, or NULL. */
Zone *func_00551950(u8 n) {
    extern s16 D_0023BD88;
    extern Zone *D_0023BD90;
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 1) {
            if (z->u.id == n) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

typedef struct {
    u8 n[4];
} FourBytes;
extern FourBytes D_0023A878;

/* Kind 13: message zone 0 set off by us. */
void func_00588680(Job *j) {
    FourBytes which = D_0023A878;
    Zone *z = func_00551950(0);

    z->unk48 = which.n[D_0048BF60.unk1D];
    z->who = US;
    z->unk3E = z->unk31;
    func_005910F0(z);
    func_00588E30(j);
}

extern u8 D_0023A880[5];        /* the rooms it can come up in */

/* Kind 19: whom it is after next: flag args[3], routine args[4]. */
void func_00588710(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00588710(Job *j) {
    s32 who = 0;
    s32 p;
    s32 i;
    DrawObjFull *o;

    if (D_0048AD90[2] & 0x8000) {
        func_00588E30(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (func_001ADEF0(1) & 3) {
            func_005403E0(j->args[3], 1);
            func_005405F0(j->args[4], 1, 0);
            func_005405F0(0x85, 1, 0);
            who = 1;
            D_0048ACD0[(u32)j->args[2] >> 5] |= 1 << (j->args[2] & 0x1F);
        }
    } else {
        for (p = 1; p < 3; p++) {
            o = &D_00476DD0[p];
            if ((u8)func_00634640(o, 0) != 0 || (o->unkBA0 & 8)) {
                continue;
            }
            for (i = 0; i < 5; i++) {
                if (D_0023A880[i] == o->unk1E2) {
                    func_005403E0(j->args[3], 1);
                    ((u8 *)D_0048AC10)[0xFD0 + j->args[3]] = p + 1;
                    func_005405F0(j->args[4], 1, p);
                    func_005405F0(p + 0x85, 1, 0);
                    who = p + 1;
                    break;
                }
            }
            if (who != 0) {
                break;
            }
        }
    }
    if (who != 0) {
        for (p = 0; p < 3; p++) {
            o = &D_00476DD0[p];
            if ((u8)func_00634640(o, 0) == 0 && o->unk1E2 == 0x14 && p != who - 1) {
                if (who != 1) {
                    func_005405F0(0x54, 1, 0);
                }
                func_005405F0(0x8B, 1, 0);
                func_005405F0((u8)o->unkB99 + 0x88, 1, 0);
                func_005405F0(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    func_00588E30(j);
}
#endif

void func_00588A70(Job *j) {
    func_00588E30(j);
}

extern void (*D_006D65A0[])(Job *j);    /* by kind (us, or offline) */
extern void (*D_006D6600[])(Job *j);    /* (another player's) */

/* The scenario's jobs (D_006D66F0). */
void func_00586440(Job *j) {
    if (func_001AF4D0() == 1 && j->player != 0) {
        D_006D6600[j->kind](j);
        return;
    }
    D_006D65A0[j->kind](j);
}

/* ---- zones ---- */

/* What a zone of kind 0 to 2 wants of who steps in: 0x7C a condition, 0x80 its argument. */
typedef struct {
    u8 unk0[0x31];
    u8 unk31;
    u8 unk32[0x6C - 0x32];
    s32 item;           /* 0x6C */
    u8 unk70[0x7C - 0x70];
    s32 cond;           /* 0x7C */
    s32 arg;            /* 0x80 */
} ZoneWants;

/* Whether o may set zone z off. */
s32 func_005924E0(ZoneWants *z, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005924E0(ZoneWants *z, DrawObjFull *o) {
    if (z->unk31 == 2) {
        return 0;
    }
    if (z->item == 6) {
        return 0;
    }
    switch (((u8 *)o)[2]) {
    case 0:
        switch (z->cond) {
        case 0:
            break;
        case 1:
            if (func_001AF540(o) != 1) {
                return 0;
            }
            break;
        case 2:
            if (func_001AF540(o) != 1 || o->unkB98 != z->arg) {
                return 0;
            }
            break;
        case 3:
            if (func_001AF540(o) != 1 || o->kind != z->arg) {
                return 0;
            }
            break;
        case 4:
            if (func_001AF5C0(o) != 1) {
                return 0;
            }
            break;
        case 5:
            if (func_001AF5C0(o) != 1 || o->unkB98 != z->arg) {
                return 0;
            }
            break;
        case 6:
            if (func_001AF5C0(o) != 1 || o->kind != z->arg) {
                return 0;
            }
            break;
        default:
            return 0;
        }
        return o->kind == D_0048BF60.unk1D;
    case 1:
        return z->cond == 0;
    case 2:
        switch (z->cond) {
        case 0:
        case 7:
            return 1;
        case 8:
            return z->arg == o->kind;
        default:
            return 0;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005924E0(ZoneWants *z, DrawObjFull *o) {
    u32 temp_v1_2;

    if (FIELD(z, u8, 0x31) == 2) {
        return 0;
    }
    if (FIELD(z, s32, 0x6C) == 6) {
        return 0;
    }
    switch (o->type) {
    default:
        if (o->type != 0) {
            return 1;
        }
        switch (FIELD(z, u32, 0x7C)) {
        case 1:
            if (func_001AF540(o) != 1) {
                return 0;
            }
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 2:
            if (func_001AF540(o) != 1) {
                return 0;
            }
            if (o->unkB98 != FIELD(z, s32, 0x80)) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 3:
            if (func_001AF540(o) != 1) {
                return 0;
            }
            if (o->kind != FIELD(z, s32, 0x80)) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 4:
            if (func_001AF5C0(o) != 1) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 5:
            if (func_001AF5C0(o) != 1) {
                return 0;
            }
            if (o->unkB98 != FIELD(z, s32, 0x80)) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 6:
            if (func_001AF5C0(o) != 1) {
                return 0;
            }
            if (o->kind != FIELD(z, s32, 0x80)) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        case 9:
            if (o->unkB98 != FIELD(z, s32, 0x80)) {
                return 0;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return 0;
            }
            return 1;
        default:
            return 0;
        }
        break;
    case 1:
        if (FIELD(z, u32, 0x7C) != 0) {
            return 0;
        }
        return 1;
    case 2:
        temp_v1_2 = FIELD(z, u32, 0x7C);
        if (temp_v1_2 != 8) {
            if ((temp_v1_2 != 7) && (temp_v1_2 != 0)) {
                return 0;
            }
            return 1;
        }
        if (FIELD(z, s32, 0x80) != o->kind) {
            return 0;
        }
        return 1;
    }
}
#endif
#endif

/* A kind that is nothing: over at once. */
void func_0058A950(Job *j) {
    func_00588E30(j);
}

/* (Another player's, offline) routine args[0] ends. */
void func_0058A960(Job *j) {
    func_005405F0(j->args[0], 0, j->player);
    func_00588E30(j);
}

/* (Another player's, offline) routine args[0] goes on. */
void func_0058A9A0(Job *j) {
    func_005405F0(j->args[0], 1, j->player);
    func_00588E30(j);
}

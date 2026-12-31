/* The line of text at the bottom of the screen ("it's locked"...): a task that shows it for a
   while, and the texts by kind and number. */
#include "common.h"
#include "options.h"
#include "game.h"

/* The task (its common part and what this one keeps). */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[4];
    u8 rank;            /* 0x05: how much it matters: lower takes the place of higher */
    u8 unk6[2];
    u8 state;           /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C: frames it stays */
    s16 kind;           /* 0x0E */
    s16 wait;           /* 0x10: frames before it shows */
    s16 id;             /* 0x12 */
    void (*update)(void *t); /* 0x14 */
    u8 unk18[0x70 - 0x18];
    f32 x;              /* 0x70 */
    f32 y;              /* 0x74 */
} LineTask;

typedef struct {
    s32 kind;           /* 0x00 */
    s32 id;             /* 0x04 */
    s32 x;              /* 0x08 */
    s32 y;              /* 0x0C */
    s32 timer;          /* 0x10 */
    s32 size;           /* 0x14 */
    s32 step;           /* 0x18: from one line to the next */
} Line;

/* A file of texts: where each one's list of lines is, and how many. */
typedef struct {
    s32 ofs;
    s32 n;
} LineEntry;

extern LineTask *D_00476DC0[];  /* the task that shows one now */
extern u8 D_00476DC4[];         /* its rank */

void *func_00543800(void *owner, void *fn);
s32 func_005436F0(void *t);
char *func_001C0020(s32 id);
void func_001B38B0(char *text);
void func_001B3720(s32 rank, s32 x, s32 y, s32 timer, s32 size, char *text);
void func_00687E60(s32 n, s32 on);
void func_00687BD0(s32 kind, s32 id);
void func_00687B60(s32 kind, s32 id, s32 x, s32 y, s32 timer, s32 rank);
void func_006844F0(LineTask *t);

/* Shows text id of a kind (0 the room's messages, 1 its speech, 2 an item's) after wait frames,
   for timer frames, unless one that matters more is up. */
void func_00540140(u16 id, s32 kind, s32 wait, s32 timer, s32 rank) {
    LineTask *t;

    if (D_0048BF60.unk3A != 0) {
        if (D_00476DC4[0] < (u8)rank) {
            return;
        }
        t = D_00476DC0[0];
        if (t->active != 0 && t->update == (void (*)(void *))func_006844F0) {
            func_00687BD0(t->kind, t->id);
            t->state = 2;
            D_0048BF60.unk3A = 0;
        }
    }
    t = func_00543800(NULL, func_006844F0);
    if (t != NULL) {
        D_00476DC0[0] = t;
        D_0048BF60.unk3A = 1;
        t->rank = rank;
        D_00476DC4[0] = rank;
        t->timer = timer;
        t->kind = (u8)kind;
        t->wait = wait;
        t->id = id;
        t->x = 64.0f;
        t->y = 380.0f;
    }
}

/* Its task: waits, shows it, takes it away; at once when something else ended it. */
#ifndef VERSION_F2
void func_006844F0(LineTask *t) {
    if (D_0048BF60.unk3A == 0 || D_0048BF60.unk1E[0] != 0) {
        func_00687BD0(0, t->id);
        D_0048BF60.unk3A = 0;
        t->state = 2;
    }
    switch (t->state) {
    case 0:
        if (t->wait != 0) {
            t->wait--;
            return;
        }
        func_00687B60(t->kind, t->id, t->x, t->y, t->timer, t->rank);
        t->state++;
    case 1:
        if (--t->timer <= 0) {
            t->state++;
            D_0048BF60.unk3A = 0;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006844F0(LineTask *t) {
    s16 temp_v1;

    s16 temp_v1_2;

    if ((D_0048BF60.unk3A == 0) || (D_0048BF60.unk1E[0] != 0)) {
        func_00687BD0((s32)FIELD(t, s16, 0xE), (s32)FIELD(t, s16, 0x12));
        D_0048BF60.unk3A = 0;
        FIELD(t, u8, 8) = 2;
    }
    switch (FIELD(t, u8, 8)) {
    case 0:
        temp_v1 = FIELD(t, s16, 0x10);
        if (temp_v1 != 0) {
            FIELD(t, s16, 0x10) = (s16)(temp_v1 - 1);
            return;
        }
        func_00687B60((s32)FIELD(t, s16, 0xE), (s32)FIELD(t, s16, 0x12), (s32)FIELD(t, f32, 0x70), (s32)FIELD(t, f32, 0x74), (s32)FIELD(t, s16, 0xC), (s32)FIELD(t, u8, 5));
        FIELD(t, u8, 8) = (u8)(FIELD(t, u8, 8) + 1);
    case 1:
        temp_v1_2 = FIELD(t, s16, 0xC) - 1;
        FIELD(t, s16, 0xC) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            FIELD(t, u8, 8) = (u8)(FIELD(t, u8, 8) + 1);
            D_0048BF60.unk3A = 0;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#endif

/* A text's lines on screen, from (x, y) down; returns its list of lines. */
s32 *func_00687CA0(Line *l, s32 rank);
#ifdef NON_MATCHING   /* first drafts */
#ifndef VERSION_F2
s32 *func_00687CA0(Line *l, s32 rank) {
    u8 *file;
    LineEntry *e;
    s32 *lines;
    s32 n;
    s32 i;

    switch (l->kind) {
    case 0:
        file = (u8 *)D_00306590.message;
        break;
    case 1:
        file = (u8 *)D_00306590.speech;
        break;
    case 2:
        func_001B3720(rank, l->x, l->y, l->timer, l->size, func_001C0020(l->id));
        return NULL;
    default:
        return NULL;
    }
    e = (LineEntry *)(file + 4) + l->id;
    lines = (s32 *)(file + e->ofs);
    n = e->n;
    for (i = 0; i < n; i++) {
        func_001B3720(rank, l->x, l->y + i * l->step, l->timer, l->size, (char *)(file + lines[i]));
    }
    return lines;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 *func_00687CA0(Line *l, s32 rank) {
    s32 *temp_s2;
    s32 *var_s3;
    s32 temp_s0;
    s32 var_s1;
    u8 *temp_s5;
    u8 *temp_v1_2;

    u8 *var_a0;

    var_a0 = (u8 *)l;
    temp_s5 = var_a0;
    switch (FIELD(var_a0, s32, 0)) {
    case 0:
        var_s3 = D_00306590.message;
        var_a0 = (u8 *)var_s3 + 4;
    default:
        var_s1 = 0;
        temp_v1_2 = (u8 *)var_a0 + (FIELD(temp_s5, s32, 4) * 8);
        temp_s0 = FIELD(temp_v1_2, s32, 4);
        temp_s2 = (s32 *)((u8 *)var_s3 + FIELD(temp_v1_2, s32, 0));
loop_9:
        if (var_s1 < temp_s0) {
            func_001B3720(rank, FIELD(temp_s5, s32, 8), FIELD(temp_s5, s32, 0xC) + (var_s1 * FIELD(temp_s5, s32, 0x18)), FIELD(temp_s5, s32, 0x10), FIELD(temp_s5, s32, 0x14), (char *)((u8 *)var_s3 + FIELD(((u8 *)temp_s2 + (var_s1 * 4)), s32, 0)));
            var_s1 += 1;
            goto loop_9;
        }
        return temp_s2;
    case 1:
        var_s3 = (s32 *) D_00306590.speech;
        var_a0 = (u8 *)var_s3 + 4;
        var_s1 = 0;
        temp_v1_2 = (u8 *)var_a0 + (FIELD(temp_s5, s32, 4) * 8);
        temp_s0 = FIELD(temp_v1_2, s32, 4);
        temp_s2 = (s32 *)((u8 *)var_s3 + FIELD(temp_v1_2, s32, 0));
        
        if (var_s1 < temp_s0) {
            func_001B3720(rank, FIELD(temp_s5, s32, 8), FIELD(temp_s5, s32, 0xC) + (var_s1 * FIELD(temp_s5, s32, 0x18)), FIELD(temp_s5, s32, 0x10), FIELD(temp_s5, s32, 0x14), (char *)((u8 *)var_s3 + FIELD(((u8 *)temp_s2 + (var_s1 * 4)), s32, 0)));
            var_s1 += 1;
            goto loop_9;
        }
        return temp_s2;
    case 2:
        func_001B3720(rank, FIELD(temp_s5, s32, 8), FIELD(temp_s5, s32, 0xC), FIELD(temp_s5, s32, 0x10), FIELD(temp_s5, s32, 0x14), (char *)((u8 *)(F2_func_001C1610(FIELD(temp_s5, s32, 4)))));
        return NULL;
    }
}
#endif

/* Takes a text's lines off the screen. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00687BD0(s32 kind, s32 id) {
    u8 *file;
    LineEntry *e;
    s32 *lines;
    s32 n;
    s32 i;

    switch (kind) {
    case 0:
        file = (u8 *)D_00306590.message;
        break;
    case 1:
        file = (u8 *)D_00306590.speech;
        break;
    case 2:
        func_001B38B0(func_001C0020(id));
        return;
    default:
        return;
    }
    e = (LineEntry *)(file + 4) + id;
    lines = (s32 *)(file + e->ofs);
    n = e->n;
    for (i = 0; i < n; i++) {
        func_001B38B0((char *)(file + lines[i]));
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00687BD0(s32 kind, s32 id) {
    s32 *var_s1;
    s32 temp_s2;
    s32 var_a0;
    s32 var_s0;
    u8 *temp_a0;

    u8 *temp_s3;

    var_a0 = kind;
    switch (var_a0) {
    case 0:
        var_s1 = D_00306590.message;
        var_a0 = (s32)((u8 *)var_s1 + 4);
    default:
        var_s0 = 0;
        temp_a0 = (u8 *)(var_a0 + (id * 8));
        temp_s2 = FIELD(temp_a0, s32, 4);
        temp_s3 = (u8 *)var_s1 + FIELD(temp_a0, s32, 0);
loop_9:
        if (var_s0 < temp_s2) {
            func_001B38B0((char *)((u8 *)var_s1 + FIELD(((u8 *)temp_s3 + (var_s0 * 4)), s32, 0)));
            var_s0 += 1;
            goto loop_9;
        }
        break;
    case 1:
        var_s1 = (s32 *) D_00306590.speech;
        var_a0 = (s32)((u8 *)var_s1 + 4);
        var_s0 = 0;
        temp_a0 = (u8 *)(var_a0 + (id * 8));
        temp_s2 = FIELD(temp_a0, s32, 4);
        temp_s3 = (u8 *)var_s1 + FIELD(temp_a0, s32, 0);
        
        if (var_s0 < temp_s2) {
            func_001B38B0((char *)((u8 *)var_s1 + FIELD(((u8 *)temp_s3 + (var_s0 * 4)), s32, 0)));
            var_s0 += 1;
            goto loop_9;
        }
        break;
    case 2:
        func_001B38B0((char *)F2_func_001C1610(id));
        break;
    }
}
#endif
#endif
#endif

void func_00687DC0(s32 kind, s32 id);

void func_00687B60(s32 kind, s32 id, s32 x, s32 y, s32 timer, s32 rank) {
    Line l;

    l.kind = kind;
    l.id = id;
    l.x = x;
    l.y = y;
    l.timer = timer;
    l.size = 0x18;
    l.step = 0x16;
    func_00687CA0(&l, rank);
    func_00687DC0(kind, id);
}

/* The scenario flags reading a text sets (0x8000) or clears: eight, 0xFFFF for none. */
#ifdef NON_MATCHING   /* first draft */
void func_00687DC0(s32 kind, s32 id) {
    u8 *file;
    u16 *f;
    s32 i;

    if (kind == 2) {
        return;
    }
    file = (u8 *)D_00306590.message;
    f = (u16 *)(file + *(u16 *)file) + id * 8;
    for (i = 0; i < 8; i++, f++) {
        if (*f == 0xFFFF) {
            continue;
        }
        if (*f & 0x8000) {
            func_00687E60(*f & 0x7FFF, 1);
        } else {
            func_00687E60(*f & 0x7FFF, 0);
        }
    }
}
#endif

/* The usual line n: kind 2, at once, for 60 frames. */
void func_00540080(u16 n) {
    func_00540140(n, 2, 0, 0x3C, 1);
}

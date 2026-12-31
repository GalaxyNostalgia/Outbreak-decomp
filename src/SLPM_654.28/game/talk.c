#include "common.h"
#include "game.h"
#include "object.h"

/* The characters' ad-libs (the R2 "talk" commands): who wants to talk this frame, and the
   speech that follows. */

extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;          /* players */
extern Npc *D_0023BE04;
extern s16 D_006EF7B0[];
s32 func_001AF4D0(void);
s32 func_006859A0(DrawObjFull *p);
void func_00686CF0(void);
void func_00685D80(DrawObjFull *p);
void func_00686090(DrawObjFull *p);
void func_006871E0(void);
void func_00685CF0(void);

/* Whether our player p asks for an ad-lib this frame (L2 or a right-stick direction), and
   which (the second set while R1 is held; online, not the 0x82 one). */
#include "ctrl.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
s32 func_00687130(DrawObjFull *p);
void *memset(void *p, int v, __SIZE_TYPE__ n);
void *memcpy(void *d, const void *s, __SIZE_TYPE__ n);
#endif
extern Ctrl D_003063E0;
extern u8 D_0023AFA8[8];
extern u8 D_0023AFB0[8];
s32 func_006AC490(void);

#ifndef VERSION_F2
s32 func_006859A0(DrawObjFull *p) {
    s32 r;
    u32 dir;

    if (func_006AC490() != 0) {
        return 0;
    }
    r = 0;
    if (D_003063E0.pressed & 0x2000) {
        r = 1;
        dir = 4;
        p->talk = r;
    } else if (D_003063E0.pressed & 0xF00000) {
        r = 1;
        dir = (u32)(u16)(D_003063E0.langle + 0x2000) >> 14;
        p->talk = r;
    }
    if (p->talk != 0) {
        if (D_003063E0.cur & 0x80) {
            p->talkCmd = D_0023AFB0[dir];
        } else {
            p->talkCmd = D_0023AFA8[dir];
            if (func_001AF4D0() == 1 && p->talkCmd == 0x82) {
                p->talkCmd = 0;
                r = 0;
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_003063E8[];
extern s16 D_0030640A;
extern u8 F2_D_00249F68[];
extern u8 F2_D_00249F70[];
ret_s16 F2_func_006BBCB0(void);
s32 F2_func_006BBD10(void);

s32 func_006859A0(DrawObjFull *p) {
    s32 var_v0;

    u32 var_v1;

    if ((F2_func_006BBD10() != -1) || (F2_func_006BBCB0() >= 0)) {
        return 0;
    }
    var_v0 = 0;
    if (D_003063E0.pressed & 0x2000) {
        var_v1 = 4;
        goto block_7;
    }
    if (D_003063E0.pressed & 0xF00000) {
        var_v1 = (u32)((D_0030640A + 0x2000) & 0xFFFF) >> 0xE;
block_7:
        p->talk = 1;
        if (*D_003063E8 & 0x80) {
            p->talkCmd = (s8)F2_D_00249F70[var_v1];
            goto block_12;
        }
        p->talkCmd = (s8)F2_D_00249F68[var_v1];
        if (func_001AF4D0() == 1) {
            var_v0 = 1;
            if (p->talkCmd == 0x82) {
                p->talkCmd = 0;
                FIELD(p, s32, 0xDE4) = 0;
                goto block_12;
            }
        } else {
block_12:
            var_v0 = 1;
        }
    }
    return var_v0;
}
#endif

void func_00685AA0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00685AA0(void) {
    DrawObjFull *p;
    Npc *n;
    u32 i;
    s8 v;

    if (func_001AF4D0() == 0) {
        p = &D_00476DD0[D_0048BF60.unk1D];
        if (func_006859A0(p) == 0 && (FIELD(&D_0048BF60, u32, 0xC0) & 0x100)) {
            FIELD(&D_00476DD0[D_0048BF60.unk1D], s8, 0xDA8) = 1;
            FIELD(&D_00476DD0[D_0048BF60.unk1D], s8, 0xDA9) = 0;
        }
    } else {
        for (i = 0, p = D_00476DD0; i < D_0023BE14; i++, p++) {
            if (p->kind == 0) {
                if (func_006859A0(p) == 0 && (FIELD(&D_0048BF60, u32, 0xC0) & 0x100)) {
                    FIELD(p, s8, 0xDA8) = 1;
                    FIELD(p, s8, 0xDA9) = 0;
                }
            } else if (FIELD(p, u8, 0x1098) != 0) {
                FIELD(p, s8, 0xDA8) = 1;
                v = D_006EF7B0[FIELD(p, u8, 0x1098) - 1];
                FIELD(p, s8, 0xDA9) = v;
                if (v < 0) {
                    FIELD(p, s8, 0xDA8) = 0;
                    FIELD(p, s8, 0xDA9) = 0;
                }
                FIELD(p, u8, 0x1098) = 0;
            }
        }
    }
    func_00686CF0();
    if (func_001AF4D0() == 1) {
        for (i = 0, p = D_00476DD0; i < D_0023BE14; i++, p++) {
            func_00685D80(p);
            func_00686090(p);
        }
    } else {
        func_00685D80(&D_00476DD0[D_0048BF60.unk1D]);
        for (i = 0, p = D_00476DD0; i < D_0023BE14; i++, p++) {
            func_00686090(p);
        }
    }
    for (n = D_0023BE04; n != NULL; n = n->next) {
        func_00685D80((DrawObjFull *)n);
        func_00686090((DrawObjFull *)n);
    }
    func_006871E0();
    func_00685CF0();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00730730[];
f32 F2_func_0063BCD0(void *arg0);

void func_00685AA0(void) {
    DrawObjFull *var_s0_4;
    DrawObjFull *var_s1;
    DrawObjFull *var_s1_2;
    DrawObjFull *var_s1_3;
    s16 temp_v1;
    s32 temp_a0;
    u32 var_s0;
    u32 var_s0_2;

    u32 var_s0_3;

    if (func_001AF4D0() == 0) {
        if ((func_006859A0(&D_00476DD0[D_0048BF60.unk1D]) == 0) && (D_0048BF60.unkC0 & 0x100)) {
            temp_a0 = D_0048BF60.unk1D * 0x1100;
            FIELD(((u8 *)&D_00476DD0->talk + temp_a0), s8, 0) = 1;
            if (*D_003063E8 & 0x80) {
                FIELD(((u8 *)&D_00476DD0->talkCmd + temp_a0), s8, 0) = 8;
            } else {
                FIELD(((u8 *)&D_00476DD0->talkCmd + temp_a0), s8, 0) = 0;
            }
            FIELD((D_00476DD0->unkDD4 + temp_a0), s32, 0) = 0;
        }
    } else {
        var_s0 = 0;
        var_s1 = D_00476DD0;
        while (var_s0 < (u32)D_0023BE14) {
            if (var_s1->kind == 0) {
                if ((func_006859A0(var_s1) == 0) && (D_0048BF60.unkC0 & 0x100)) {
                    var_s1->talk = 1;
                    if (*D_003063E8 & 0x80) {
                        var_s1->talkCmd = 8;
                    } else {
                        var_s1->talkCmd = 0;
                    }
                    FIELD(var_s1, s32, 0xDE4) = 0;
                }
            } else if (FIELD(var_s1, u8, 0x10BC) != 0) {
                if (func_006AC490() == 0) {
                    var_s1->talk = 1;
                    temp_v1 = FIELD((F2_D_00730730 + (FIELD(var_s1, u8, 0x10BC) * 2)), s16, -2);
                    var_s1->talkCmd = (s8)temp_v1;
                    if ((s8)(s64)temp_v1 == -1) {
                        var_s1->talk = 0;
                        var_s1->talkCmd = 0;
                        FIELD(var_s1, s32, 0xDE4) = 0;
                        goto block_25;
                    }
                    FIELD(var_s1, s32, 0xDC8) = (F2_func_0063BCD0(var_s1) < 90.0f) ? 0 : 1;
                    FIELD(var_s1, s32, 0xDE4) = 0;
                    if ((var_s1->talkCmd == 0) && (var_s1->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2)) {
                        var_s1->talk = 0;
                        var_s1->talkCmd = 0;
                        FIELD(var_s1, s32, 0xDE4) = 0;
block_25:
                        FIELD(var_s1, s32, 0xDC8) = 0;
                    }
                }
                FIELD(var_s1, u8, 0x10BC) = 0;
            }
            var_s0 += 1;
            var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
        }
    }
    func_00686CF0();
    if (func_001AF4D0() == 1) {
        var_s0_2 = 0;
        var_s1_2 = D_00476DD0;
        while (var_s0_2 < (u32)D_0023BE14) {
            func_00685D80(var_s1_2);
            func_00686090(var_s1_2);
            var_s0_2 += 1;
            var_s1_2 = (DrawObjFull *)((u8 *)var_s1_2 + 0x1100);
        }
    } else {
        func_00685D80(&D_00476DD0[D_0048BF60.unk1D]);
        var_s0_3 = 0;
        var_s1_3 = D_00476DD0;
        while (var_s0_3 < (u32)D_0023BE14) {
            func_00686090(var_s1_3);
            var_s0_3 += 1;
            var_s1_3 = (DrawObjFull *)((u8 *)var_s1_3 + 0x1100);
        }
    }
    var_s0_4 = (DrawObjFull *)D_0023BE04;
    while (var_s0_4 != NULL) {
        func_00685D80(var_s0_4);
        func_00686090(var_s0_4);
        var_s0_4 = var_s0_4->next;
    }
    func_006871E0();
    func_00685CF0();
}
#endif
#endif

extern DrawObjFull *D_00719578[];   /* the player talking */
extern DrawObjFull *D_00719574[];   /* the NPC talking */

/* The one talking (which: 1 the player, 2 the NPC) as model, when its 0xDC7 >= 0 is a. */
void *func_00686150(s32 a, s32 model, s32 which) {
    DrawObjFull *o;

    if (which & 1) {
        o = D_00719578[0];
        if (o != NULL && (FIELD(o, s8, 0xDC7) >= 0) == a && FIELD(o, s16, 0xDC2) == model) {
            return o;
        }
    }
    if (which & 2) {
        o = D_00719574[0];
        if (o != NULL && (FIELD(o, s8, 0xDC7) >= 0) == a && FIELD(o, s16, 0xDC2) == model) {
            return o;
        }
    }
    return NULL;
}

/* The character's talk entries (func_00685190: id, then kind); D_007194C0 seen from here. */
typedef struct {
    s16 id;             /* 0x0: (negative: none) */
    s8 kind;            /* 0x2 */
    s8 unk3;            /* 0x3: 0 once only, 1 once to each player */
    u8 unk4[4];         /* 0x4: (talk) four conditions of 8 bytes from here (func_005C6480) */
    s16 unk8;           /* 0x8 */
    s16 unkA;           /* 0xA */
    u16 replies[4];     /* 0xC: (as a reply set) the entries that answer it */
    u8 unk14[0x24 - 0x14];
    s8 ops[3];          /* 0x24: how each condition joins the ones before (0 and, 1 or, -1 not at all) */
    u8 unk27;
    s8 res[4];          /* 0x28: the conditions' results */
    s32 unk2C;          /* 0x2C: (unk3 1) the players it was said to */
} TalkEntry;

typedef struct {
    u8 unk0[0xA8];
    u16 unkA8;          /* 0xA8: (the speech playing on channel 0) its unk60 */
    u16 unkAA;          /* 0xAA: (channel 1) */
    u8 unkAC[0xB4 - 0xAC];
    DrawObjFull *unkB4; /* 0xB4: the last to talk to us */
    DrawObjFull *unkB8; /* 0xB8 */
    u8 unkBC[0xC4 - 0xBC];
    s32 unkC4[8];       /* 0xC4: per kind */
    s32 unkE4[0x20];    /* 0xE4 */
    u8 unk164[4];
    u32 said[0x10];     /* 0x168: a bit per talk entry: said this frame */
    s32 since[0x200];   /* 0x1A8: per talk entry, frames it has been said for */
} TalkWork;

extern TalkWork D_007194C0;
#include "options.h"
extern s32 *D_00719EB8[5];      /* per speech slot: its entries' offsets */
extern s32 *D_00719ECC[5];      /* the same, the other set */
extern u8 D_00719EF4[];         /* per character: its speech slot */

/* Talk entry i of character who (8: the room's own, slot 4), from the room's speech data. */
TalkEntry *func_00685190(s32 who, s32 i, s32 alt);
#ifdef NON_MATCHING   /* the slot-4 return's last addu sits in its b's delay slot in the original */
#ifndef VERSION_F2
TalkEntry *func_00685190(s32 who, s32 i, s32 alt) {
    s32 *tbl;

    if (who == 8) {
        if (alt != 0) {
            tbl = D_00719ECC[4];
        } else {
            tbl = D_00719EB8[4];
        }
        if (tbl == NULL) {
            return NULL;
        }
        who = tbl[i];
        if (who == 0) {
            return NULL;
        }
        return (TalkEntry *)((s32)D_00306590.speech + 0x50000 + who);
    }
    who = D_00719EF4[who];
    if (alt != 0) {
        tbl = D_00719ECC[who];
    } else {
        tbl = D_00719EB8[who];
    }
    if (tbl == NULL) {
        return NULL;
    }
    i = tbl[i];
    if (i == 0) {
        return NULL;
    }
    return (TalkEntry *)(D_00306590.speech + 0x6000 + who * 0x12800 + i);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00719EC8;
extern s32 D_00719EDC;
extern u8 F2_D_007604F4[];

TalkEntry *func_00685190(s32 who, s32 i, s32 alt) {
    s32 **var_v0;
    s32 *temp_v1;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 var_v1;

    u8 temp_a0;

    if (who == 8) {
        if (alt != 0) {
            var_v1 = D_00719EDC;
        } else {
            var_v1 = D_00719EC8;
        }
        if (var_v1 == 0) {
            return NULL;
        }
        temp_a0_2 = FIELD((var_v1 + (i * 4)), s32, 0);
        if (temp_a0_2 == 0) {
            return NULL;
        }
        return (TalkEntry *)(&(D_00306590.speech + 0x50000)[temp_a0_2]);
    }
    temp_a0 = F2_D_007604F4[who];
    if (temp_a0 == 0xFF) {
        return NULL;
    }
    if (alt != 0) {
        var_v0 = &D_00719ECC[temp_a0];
    } else {
        var_v0 = (s32 **) &D_00719EB8[temp_a0];
    }
    temp_v1 = *var_v0;
    if (temp_v1 == NULL) {
        return NULL;
    }
    temp_a1 = temp_v1[i];
    if (temp_a1 == 0) {
        return NULL;
    }
    return (TalkEntry *)(D_00306590.speech + 0x6000 + (temp_a0 * 0x12800) + temp_a1);
}
#endif
#endif
s8 func_005C6480(u8 *cond, DrawObjFull *p);

/* Whether talk entry e may be said by p: its conditions (anded or ored as e->ops say), not
   blocked by its entry for p's character, and (unk3 2) not said to this player before; the
   kind's slot gets e->id + 1 then, else 0. */
#ifndef VERSION_F2
void func_00686F80(DrawObjFull *p, TalkEntry *e) {
    TalkEntry *c;
    s32 i;
    s32 ok;
    s32 op;

    for (i = 0; i < 4; i++) {
        e->res[i] = func_005C6480(e->unk4 + i * 8, p);
    }
    ok = e->res[0];
    for (i = 0; i < 3; i++) {
        op = e->ops[i];
        if (op == 0) {
            ok &= e->res[i + 1];
        } else if ((s8)op > 0) {

            ok |= e->res[i + 1];
        }
    }
    if (p->type == 0) {
        c = func_00685190(p->unkB98, e->id, 1);
    } else {
        c = func_00685190(8, e->id, 1);
    }
    if (c != NULL) {
        if (c->unk8 != 0) {
            ok = 0;
        }
        if (func_00687130(p) <= c->unkA) {
            ok = 0;
        }
    }
    if (e->unk3 == 2 && p->unkDC7 < 0 && p->unkDC2 >= 0 && (e->unk2C & (1 << p->unkDC2))) {
        ok = 0;
    }
    if (ok == 0) {
        D_007194C0.unkC4[e->kind] = 0;
    } else {
        D_007194C0.unkC4[e->kind] = e->id + 1;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00719584[];

void func_00686F80(DrawObjFull *p, TalkEntry *e) {
    s32 var_s0;
    s32 var_v1;
    s8 temp_v0;
    s8 var_s0_2;
    u8 *var_a0;

    u8 *var_v0;

    var_s0 = 0;
    do {
        FIELD(((u8 *)(u8 *)e + var_s0), s8, 0x3A) = func_005C6480((u8 *)(u8 *)e + (var_s0 * 8) + 4, p);
        var_s0 += 1;
    } while (var_s0 < 6);
    var_s0_2 = FIELD(e, s8, 0x3A);
    var_v1 = 0;
    var_a0 = (u8 *)e;
    do {
        temp_v0 = FIELD(var_a0, s8, 0x34);
        if (temp_v0 == 0) {
            var_s0_2 &= FIELD(var_a0, s8, 0x3B);
        } else if ((s8)(s64)temp_v0 > 0) {
            var_s0_2 |= FIELD(var_a0, s8, 0x3B);
        }
        var_v1 += 1;
        var_a0 = (u8 *)(u8 *)e + var_v1;
    } while (var_v1 < 5);
    if (p->type == 0) {
        var_v0 = (u8 *)(func_00685190((s32)p->kind, (s32)FIELD(e, s16, 0), 1));
    } else {
        var_v0 = (u8 *)(func_00685190(8, (s32)FIELD(e, s16, 0), 1));
    }
    if (var_v0 != NULL) {
        if (FIELD(var_v0, s16, 8) != 0) {
            var_s0_2 = 0;
        }
        if (FIELD(var_v0, s16, 0xA) >= func_00687130(p)) {
            var_s0_2 = 0;
        }
    }
    if ((FIELD(e, s8, 3) == 1) && (FIELD(e, s32, 0x40) >= 3)) {
        var_s0_2 = 0;
    }
    if (var_s0_2 == 0) {
        D_00719584[FIELD(e, s8, 2)] = 0;
        return;
    }
    D_00719584[FIELD(e, s8, 2)] = FIELD(e, s16, 0) + 1;
}
#endif
/* Kind 3's pick becomes the first of the list (func_00686CF0 fills it). */
void func_00686F10(void) {
    D_007194C0.unkC4[3] = D_007194C0.unkE4[0];
}
void func_00686DF0(s32 a);

/* Runs our character's kind-3 talk entries. */
#ifndef VERSION_F2
void func_00686CF0(void) {
    TalkEntry *e;
    s32 i;

    D_007194C0.unkE4[0] = -1;
    for (i = 0; i < 5000; i++) {
        e = func_00685190(D_00476DD0[D_0048BF60.unk1D].unkB98, i, 0);
        if (e != NULL && e->id >= 0 && e->kind == 3) {
            func_00686F80(&D_00476DD0[D_0048BF60.unk1D], e);
            if (D_007194C0.unkC4[e->kind] != 0) {
                func_00686DF0(D_007194C0.unkC4[e->kind]);
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_007195A4;

void func_00686CF0(void) {
    s32 temp_a0;
    s32 var_s0;

    u8 *temp_v0;

    D_007195A4 = -1;
    var_s0 = 0;
    do {
        temp_v0 = (u8 *)(func_00685190((s32)D_00476DD0[D_0048BF60.unk1D].kind, var_s0, 0));
        if ((temp_v0 != NULL) && (FIELD(temp_v0, s16, 0) >= 0) && (FIELD(temp_v0, s8, 2) == 3)) {
            func_00686F80(&D_00476DD0[D_0048BF60.unk1D], (TalkEntry *)temp_v0);
            temp_a0 = FIELD(((u8 *)&D_007194C0 + (FIELD(temp_v0, s8, 2) * 4)), s32, 0xC4);
            if (temp_a0 != 0) {
                func_00686DF0(temp_a0);
            }
        }
        var_s0 += 1;
    } while (var_s0 < 0xBB8);
}
#endif

/* Each frame, character p's talking: its timers, and when it asks to talk (func_006859A0),
   picks what to say: a reply, a call, or one of its entries. */
s16 func_00346C50(const f32 *from, const f32 *to);
f32 func_00191A70(f32 x);
f32 func_00634380(DrawObjFull *p, f32 *pos);

/* Who p talks to: the nearest shown character or NPC in front of it (within a quarter turn
   each way) in its game, unless the last one (unkDC5) is still within 300. */
#ifndef VERSION_F2
void func_00686530(DrawObjFull *p) {
    s16 n;
    DrawObjFull *o;
    s16 i;
    f32 best;
    u16 who;
    u16 pl;
    DrawObjFull *q;
    DrawObjFull *list[20];

    for (i = 0, n = 0; i < 8; i++) {
        o = &D_00476DD0[i];
        if (o->active != 0 && o->visible != 0) {
            list[n++] = o;
        }
    }
    for (o = (DrawObjFull *)D_0023BE04; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0) {
            list[n++] = o;
        }
    }
    best = 100.0f;
    who = 0xFFFF;
    pl = who;
    for (i = 0; i < n; i++) {
        q = list[i];
        if (q->active == 0) {
            continue;
        }
        if (q->type == 0 && q->kind == p->kind) {
            continue;
        }
        if (q->unk1E2 != p->unk1E2) {
            continue;
        }
        if (func_00191A70((s16)(func_00346C50(p->unk38, q->unk38) - p->unk92)) < 24576.0f) {
            f32 d = func_00634380(p, q->unk38);

            if (!(best <= d)) {
                best = d;
                if (q->type == 0) {
                    who = q->unkB98;
                    pl = 0xFFFF;
                } else {
                    who = q->unkBB4;
                    pl = p->kind;
                }
            }
        }
    }
    if (p->unkDC5 != 0) {
        if (p->unkDC7 < 0) {
            if (p->unkDC2 >= 0 && func_00634380(p, D_00476DD0[p->unkDC2].unk38) < 300.0f) {
                return;
            }
        } else {
            for (o = (DrawObjFull *)D_0023BE04; o != NULL; o = o->next) {
                if (o->active != 0 && o->unkBB4 == p->unkDC2 && func_00634380(p, o->unk38) < 300.0f) {
                    return;
                }
            }
        }
    }
    p->unkDC5 = 0;
    if (who < 0) {
        p->unkDC2 = -1;
        p->unkDC7 = -1;
    } else {
        p->unkDC2 = who;
        p->unkDC7 = pl;
    }
    if (p->type != 0) {
        p->unkDC2 = -1;
        p->unkDC7 = -1;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00686530(DrawObjFull *p) {
    u8 frame[0xD0];
    DrawObjFull *temp_a2;
    DrawObjFull *var_a1;
    DrawObjFull *var_s0_2;
    f32 temp_f0;
    f32 var_f20;
    s32 temp_a0_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_v1_3;
    s64 temp_a0_3;
    s64 var_a0;
    s64 var_a3;
    s64 var_a4;
    s64 var_s0;
    s64 var_v1;
    s64 var_v1_2;
    s32 var_s2;
    s32 var_s3;
    u8 *temp_s1;

    var_a4 = 0;
    var_a3 = 0;
    var_a0 = (s64)0 << 0x30;
    do {
        temp_a2 = &D_00476DD0[var_a0 >> 0x30];
        var_v1 = var_a4 + 1;
        if (temp_a2->active != 0) {
            if (temp_a2->visible != 0) {
                temp_a0 = ((s16)(var_a3)) * 4;
                var_a3 = (s16)((var_a3 + 1));
                FIELD((temp_a0 + (s32)frame), DrawObjFull *, 0x80) = temp_a2;
            }
            var_v1 = var_a4 + 1;
        }
        var_a4 = (s16)(var_v1);
        var_a0 = (s64)var_a4 << 0x30;
    } while (var_a4 < 8);
    var_a1 = (DrawObjFull *)D_0023BE04;
    while (var_a1 != NULL) {
        if ((var_a1->active != 0) && (var_a1->visible != 0)) {
            temp_a0_2 = ((s16)(var_a3)) * 4;
            var_a3 = (s16)((var_a3 + 1));
            FIELD((temp_a0_2 + (s32)frame), DrawObjFull *, 0x80) = var_a1;
        }
        var_a1 = var_a1->next;
    }
    var_f20 = 250.0f;
    var_s0 = 0;
    var_s3 = 0xFFFF & 0xFFFF;
    var_s2 = var_s3;
loop_24:
    temp_a0_3 = (s16)(var_s0);
    if (temp_a0_3 < ((s16)(var_a3))) {
        temp_s1 = FIELD(((temp_a0_3 * 4) + (s32)frame), u8 *, 0x80);
        var_v1_2 = var_s0 + 1;
        if (FIELD(temp_s1, s8, 0) != 0) {
            if (((FIELD(temp_s1, u8, 2) != 0) || (FIELD(temp_s1, u8, 3) != p->kind)) && (FIELD(temp_s1, u16, 0x1E2) == p->unk1E2) && !(FIELD(temp_s1, s32, 0xBB8) & 0x40)) {
                temp_f0 = func_00634380(p, (f32 *)((u8 *)temp_s1 + 0x38));
                if (!(var_f20 <= temp_f0)) {
                    var_f20 = temp_f0;
                    if (FIELD(temp_s1, u8, 2) == 0) {
                        var_s3 = FIELD(temp_s1, u8, 3);
                        var_s2 = 0xFFFF & 0xFFFF;
                    } else {
                        var_s3 = FIELD(temp_s1, u16, 0xBC8);
                        var_s2 = p->kind;
                    }
                }
            }
            var_v1_2 = var_s0 + 1;
        }
        var_s0 = (s16)(var_v1_2);
        goto loop_24;
    }
    var_v1_3 = var_s3 & 0xFFFF;
    if (p->unkDC5 != 0) {
        if (p->unkDC7 < 0) {
            temp_a0_4 = p->unkDC2;
            if ((temp_a0_4 >= 0) && (func_00634380(p, D_00476DD0[temp_a0_4].unk38) < 300.0f)) {
                return;
            }
            goto block_36;
        }
        var_s0_2 = (DrawObjFull *)D_0023BE04;
loop_35:
        if (var_s0_2 == NULL) {
block_36:
            var_v1_3 = var_s3 & 0xFFFF;
            goto block_37;
        }
        if ((var_s0_2->active == 0) || (var_s0_2->unkBB4 != p->unkDC2) || !(func_00634380(p, var_s0_2->unk38) < 300.0f)) {
            var_s0_2 = var_s0_2->next;
            goto loop_35;
        }
    } else {
block_37:
        p->unkDC5 = 0;
        if (var_v1_3 < 0) {
            p->unkDC2 = -1;
            p->unkDC7 = -1;
        } else {
            p->unkDC2 = (s16) var_s3;
            p->unkDC7 = (s8) var_s2;
        }
        if (p->type != 0) {
            p->unkDC2 = -1;
            p->unkDC7 = -1;
        }
    }
}
#endif

extern s16 D_0071956A[];        /* (1-based) a talk entry asked for */

/* For our own player: unkA of the talk entry asked for (D_0071956A), else 0x63. */
s32 func_00687130(DrawObjFull *p);
#ifdef NON_MATCHING   /* the 0x63 returns (the first jumps past ld ra) and D_0071956A's sign-extension in its own block */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00687130(DrawObjFull *p) {
    TalkEntry *e;
    u8 me;
    s16 n;

    if (p->type == 0) {
        me = D_0048BF60.unk1D;
        if (p->kind != me) {
            return 0x63;
        }
        n = D_0071956A[0];
        if (n == 0) {
            return 0x63;
        }
        e = func_00685190(D_00476DD0[me].unkB98, n - 1, 1);
        if (e == NULL) {
            return 0x63;
        }
        return e->unkA;
    }
    return 0x63;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00687130(DrawObjFull *p) {
    u8 *temp_v0;

    if (p->type == 0) {
        if (p->kind != D_0048BF60.unk1D) {
            return 0x63;
        }
        if (*D_0071956A == 0) {
            return 0x63;
        }
        temp_v0 = (u8 *)(func_00685190((s32)FIELD(((u8 *)&D_00476DD0->kind + (D_0048BF60.unk1D * 0x1100)), u8, 0), (s16)(s64) *D_0071956A - 1, 1));
        if (temp_v0 == NULL) {
            return 0x63;
        }
        return (s32)FIELD(temp_v0, s16, 0xA);
    }
    return 0x63;
}
#endif
#endif

/* Replies (kind 6): the first p's character may give now; 1 if it is to talk. */
s32 func_00686BB0(DrawObjFull *p);
#ifndef VERSION_F2
s32 func_00686BB0(DrawObjFull *p) {
    TalkEntry *e;
    s32 i;
    s32 r;
    TalkEntry *f;

    r = 0;
    for (i = 0; i < 5000; i++) {
        if (p->type != 0) {
            continue;
        }
        e = func_00685190(p->unkB98, i, 0);
        if (e == NULL || e->id < 0 || e->kind != 6) {
            continue;
        }
        if (p->type == 0) {
            f = func_00685190(p->unkB98, e->id, 1);
        } else {
            f = func_00685190(8, e->id, 1);
        }
        if (f == NULL || func_00687130(p) > f->unkA) {
            func_00686F80(p, e);
            if (D_007194C0.unkC4[6] != 0) {
                p->unkDB4 = D_007194C0.unkC4[6];
                D_007194C0.unkC4[6] = 0;
                p->unkDC0 = 1;
                p->unkDBE = 0;
                p->talk = 1;
                break;
            }
        }
    }
    if (p->talkCmd != 0) {
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0071959C;

s32 func_00686BB0(DrawObjFull *p) {
    s16 temp_a1;
    s32 var_s1;
    u8 *temp_v0;
    u8 *var_v0_2;

    if (p->talkCmd & 0x80) {
        var_s1 = 0;
        if (FIELD((((p->talkCmd & 0x7F) * 2) + (u8 *)p), s16, 0xDB0) != 0xFF) {
            D_0071959C = 0;
            p->unkDC0 = 1;
            p->unkDBE = 0;
            p->talk = 1;
            FIELD(p, s32, 0xDE4) = 1;
            FIELD(p, s32, 0xDC4) = (s32)FIELD((((p->talkCmd & 0x7F) * 2) + (u8 *)p), s16, 0xDB0);
            p->unkDC1 = (s8)FIELD((((p->talkCmd & 0x7F) * 2) + (u8 *)p), s16, 0xDB8);
            return 1;
        }
        goto block_4;
    }
    var_s1 = 0;
block_4:
loop_18:
    if (var_s1 < 0xBB8) {
        if ((p->type == 0) && (temp_v0 = (u8 *)(func_00685190((s32)p->kind, var_s1, 0)), (temp_v0 != NULL)) && (temp_a1 = FIELD(temp_v0, s16, 0), (temp_a1 >= 0)) && (FIELD(temp_v0, s8, 2) == 6)) {
            if (p->type == 0) {
                var_v0_2 = (u8 *)(func_00685190((s32)p->kind, (s32)temp_a1, 1));
            } else {
                var_v0_2 = (u8 *)(func_00685190(8, (s32)temp_a1, 1));
            }
            if (var_v0_2 != NULL) {
                if (FIELD(var_v0_2, s16, 0xA) < func_00687130(p)) {
                    goto block_15;
                }
                var_s1 += 1;
                goto loop_18;
            }
block_15:
            func_00686F80(p, (TalkEntry *)temp_v0);
            if (D_0071959C != 0) {
                FIELD(p, s32, 0xDC4) = (s32)D_0071959C;
                D_0071959C = 0;
                p->unkDC0 = 1;
                p->unkDBE = 0;
                p->talk = 1;
            } else {
                var_s1 += 1;
                goto loop_18;
            }
        } else {
            var_s1 += 1;
            goto loop_18;
        }
    }
    return ((p->talkCmd != 0) ? 1 : 0);
}
#endif

void func_00686F10(void);
s32 func_006862A0(DrawObjFull *p);

void func_00686F30(void);

/* Says the first talk picked (D_007194C0.unkC4, by kind; kind 3 not for NPCs) that is due and
   whose listener can hear; once-only talks are used up. 1 if one was said. */
#ifdef NON_MATCHING   /* keeps &unkC4[k] in a3 across func_00685190 (a leaf, once that matches) */
#ifndef VERSION_F2
s32 func_006862A0(DrawObjFull *p) {
    s32 k;
    s32 r;
    s32 *c;
    TalkEntry *e;
    TalkEntry *f;
    s32 j;
    u32 m;
    DrawObjFull *o;

    for (k = 0, r = 0; k < 5; k++) {
        c = &D_007194C0.unkC4[k];
        if (*c <= 0) {
            continue;
        }
        if (p->type == 0) {
            e = func_00685190(p->unkB98, *c - 1, 0);
            f = func_00685190(p->unkB98, *c - 1, 1);
        } else {
            if (k == 3) {
                continue;
            }
            e = func_00685190(8, *c - 1, 0);
            f = func_00685190(8, *c - 1, 1);
        }
        if (f != NULL && !(func_00687130(p) > f->unkA)) {
            continue;
        }
        if (e == NULL) {
            continue;
        }
        if (p->unkDC7 < 0 && (D_00476DD0[p->unkDC2].unkBA0 & GAME(0x20, 0x40))) {
            continue;
        }
        if (e->kind != 4) {
            if (e->unk3 == 0) {
                e->id = -1;
            } else if (e->unk3 == 1 && k != 1) {
                if (p->unkDC7 < 0 && p->unkDC2 >= 0) {
                    e->unk2C |= 1 << p->unkDC2;
                }
                m = 0;
                for (j = 0; j < 8; j++) {
                    o = &D_00476DD0[j];
                    if (D_0048BF60.unk1D != o->kind && o->active != 0) {
                        m |= 1 << j;
                    }
                }
                if (m == 0) {
                    e->id = -1;
                } else if ((e->unk2C ^ (m & ~(1 << D_0048BF60.unk1D))) == 0) {
                    e->id = -1;
                }
            }
        }
        if (k == 3) {
            func_00686F30();
        }
        p->unkDB4 = D_007194C0.unkC4[k];
        D_007194C0.unkC4[k] = 0;
        r = 1;
        p->unkDC0 = r;
        p->unkDBE = 0;
        p->talk = r;
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00719584[];

s32 func_006862A0(DrawObjFull *p) {
    s32 *temp_v1_2;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s2;
    s8 temp_v0_2;
    u8 *temp_v0;
    u8 *var_s3;

    u8 *var_v0;

    var_s2 = 0;
    var_s1 = 0;
loop_20:
    if (var_s2 < 5) {
        temp_v0 = (u8 *)&D_007194C0 + (var_s2 * 4);
        temp_v1 = FIELD(temp_v0, s32, 0xC4);
        if (temp_v1 > 0) {
            if (p->type == 0) {
                var_s3 = (u8 *)(func_00685190((s32)p->kind, temp_v1 - 1, 0));
                var_v0 = (u8 *)(func_00685190((s32)p->kind, FIELD(temp_v0, s32, 0xC4) - 1, 1));
                goto block_6;
            }
            if (var_s2 != 3) {
                var_s3 = (u8 *)func_00685190(8, temp_v1 - 1, 0);
                var_v0 = (u8 *)(func_00685190(8, FIELD(temp_v0, s32, 0xC4) - 1, 1));
block_6:
                if (((var_v0 == NULL) || (FIELD(var_v0, s16, 0xA) < func_00687130(p))) && (var_s3 != NULL)) {
                    if (FIELD(var_s3, s8, 2) != 4) {
                        temp_v0_2 = FIELD(var_s3, s8, 3);
                        if (temp_v0_2 == 0) {
                            FIELD(var_s3, s16, 0) = -1;
                        } else if ((s8)(s64)temp_v0_2 == 1) {
                            FIELD(var_s3, s32, 0x40) += 1;
                            if (FIELD(var_s3, s32, 0x40) >= 0x64) {
                                FIELD(var_s3, s32, 0x40) = 0x63;
                            }
                        }
                    }
                    if (var_s2 == 3) {
                        func_00686F30();
                    }
                    var_s1 = 1;
                    temp_v1_2 = &D_00719584[var_s2];
                    FIELD(p, s32, 0xDC4) = (s32) *temp_v1_2;
                    *temp_v1_2 = 0;
                    p->unkDC0 = 1;
                    p->unkDBE = 0;
                    p->talk = 1;
                } else {
                    var_s2 += 1;
                    goto loop_20;
                }
            } else {
                var_s2 += 1;
                goto loop_20;
            }
        } else {
            var_s2 += 1;
            goto loop_20;
        }
    }
    return var_s1;
}
#endif
#endif

/* p answers o when o's last talk was to p (or to everyone): with one of the kind-4 entries
   o's talk lists as its replies. */
s32 func_00686910(DrawObjFull *p, DrawObjFull *o);
#ifdef NON_MATCHING   /* the original sets match with daddiu and tests it with one beqz to the end */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00686910(DrawObjFull *p, DrawObjFull *o) {
    s32 r;
    s32 match;
    TalkEntry *f;
    s32 i;
    TalkEntry *e;
    s32 id;

    if (o == NULL) {
        return 0;
    }
    if (o->active == 0) {
        return 0;
    }
    if (o->kind == p->kind) {
        return 0;
    }
    match = 0;
    if (o->unkDC2 < 0 && o->unkDC7 < 0) {
        match = 1;
    } else if (p->type == 0) {
        if (o->unkDC7 < 0) {
            if (o->unkDC2 == p->unkB98) {
                match = 1;
            }
        } else {
            match = 0;
        }
    } else {
        if (o->unkDC7 < 0) {
            match = 0;
        } else if (o->unkDC2 == p->unkBB4) {
            match = 1;
        }
    }
    if (match == 0) {
        return 0;
    }
    r = o->unkDB4;
    if (r == 0) {
        return 0;
    }
    if (p->type == 0) {
        if (o->type == 0) {
            f = func_00685190(o->unkB98, r - 1, 1);
        } else {
            f = func_00685190(8, r - 1, 1);
        }
    } else {
        if (o->type == 0) {
            f = func_00685190(o->unkB98, r - 1, 1);
        } else {
            return 0;
        }
    }
    if (f == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        id = f->replies[i];
        if (id == 0) {
            continue;
        }
        if (p->type == 0) {
            e = func_00685190(p->unkB98, id & 0xFFFF, 0);
        } else {
            e = func_00685190(8, id & 0xFFFF, 0);
        }
        if (e != NULL && e->id >= 0 && e->kind == 4 && D_007194C0.unkC4[e->kind] == 0) {
            func_00686F80(p, e);
        }
    }
    if (D_007194C0.unkC4[4] != 0) {
        D_007194C0.unkC4[7] = 0;
        D_007194C0.unkC4[6] = 0;
        D_007194C0.unkC4[5] = 0;
        D_007194C0.unkC4[3] = 0;
        D_007194C0.unkC4[2] = 0;
        D_007194C0.unkC4[1] = 0;
        D_007194C0.unkC4[0] = 0;
        if (func_001AF4D0() == 1) {
            o->unkDB4 = 0;
        }
    }
    func_006862A0(p);
    if (p->unkDC0) {
        p->unkDC0 = 2;
    }
    return p->unkDC0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00719588;
extern s32 D_0071958C;
extern s32 D_00719590[];
extern s32 D_00719594;
extern s32 D_00719598;
extern s32 D_0071959C;
extern s32 D_007195A0;

s32 func_00686910(DrawObjFull *p, DrawObjFull *o) {
    s16 temp_v1;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_s0;
    s32 var_v0_2;
    s8 temp_a0;
    s8 var_v0;
    u16 temp_v1_3;
    u8 temp_a1;
    u8 *var_s1;

    u8 *var_v0_3;

    if (o == NULL) {
        return 0;
    }
    if (o->active == 0) {
        return 0;
    }
    temp_a1 = o->kind;
    if (temp_a1 == p->kind) {
        return 0;
    }
    temp_v1 = o->unkDC2;
    var_a2 = 0;
    if ((temp_v1 < 0) && (o->unkDC7 < 0)) {
        goto block_17;
    }
    if (p->type == 0) {
        if (o->unkDC7 < 0) {
            if (p->unkB98 == FIELD(((u8 *)&D_00476DD0->unkB98 + (temp_v1 * 0x1100)), u8, 0)) {
                goto block_17;
            }
        } else {
            var_a2 = 0;
        }
    } else if (o->unkDC7 < 0) {
        var_a2 = 0;
    } else if (temp_v1 == p->unkBB4) {
block_17:
        var_a2 = 1;
    }
    var_v0 = 0;
    if (var_a2 != 0) {
        temp_v1_2 = FIELD(o, s32, 0xDC4);
        if (temp_v1_2 == 0) {
            return 0;
        }
        if (p->type == 0) {
            if (o->type == 0) {
                var_s1 = (u8 *)func_00685190(temp_a1 & 0xFF, temp_v1_2 - 1, 1);
            } else {
                var_s1 = (u8 *)func_00685190(8, temp_v1_2 - 1, 1);
            }
            goto block_28;
        }
        if (o->type == 0) {
            var_s1 = (u8 *)func_00685190(temp_a1 & 0xFF, temp_v1_2 - 1, 1);
block_28:
            var_s0 = 0;
            if (var_s1 == NULL) {
                return 0;
            }
            var_v0_2 = 0 * 2;
            do {
                temp_v1_3 = FIELD(((u8 *)var_s1 + var_v0_2), u16, 0xC);
                if (temp_v1_3 != 0) {
                    if (p->type == 0) {
                        var_v0_3 = (u8 *)(func_00685190((s32)p->kind, temp_v1_3 & 0xFFFF, 0));
                    } else {
                        var_v0_3 = (u8 *)func_00685190(8, temp_v1_3 & 0xFFFF, 0);
                    }
                    if ((var_v0_3 != NULL) && (FIELD(var_v0_3, s16, 0) >= 0)) {
                        temp_a0 = FIELD(var_v0_3, s8, 2);
                        if ((temp_a0 == 4) && (FIELD(((u8 *)&D_007194C0 + (temp_a0 * 4)), s32, 0xC4) == 0)) {
                            func_00686F80(p, (TalkEntry *)var_v0_3);
                        }
                    }
                }
                var_s0 += 1;
                var_v0_2 = var_s0 * 2;
            } while (var_s0 < 4);
            if (D_00719594 != 0) {
                D_007195A0 = 0;
                D_0071959C = 0;
                D_00719598 = 0;
                *D_00719590 = 0;
                D_0071958C = 0;
                D_00719588 = 0;
                *D_00719584 = 0;
                if (func_001AF4D0() == 1) {
                    FIELD(o, s32, 0xDC4) = 0;
                }
            }
            func_006862A0(p);
            if (p->unkDC0 != 0) {
                p->unkDC0 = 2;
            }
            var_v0 = p->unkDC0;

            return (s32)var_v0;
        }
        return 0;
    }
    return (s32)var_v0;
}
#endif
#endif

/* Whether p answers someone who talked to it: our player answers the last talker (others
   answer us); NPCs answer unkB8, then unkB4. */
s32 func_00686840(DrawObjFull *p) {
    if (p->type == 0) {
        if (p->kind == D_0048BF60.unk1D) {
            if (func_00686910(p, D_007194C0.unkB4) != 0) {
                return 1;
            }
        } else if (func_00686910(p, &D_00476DD0[D_0048BF60.unk1D]) != 0) {
            return 1;
        }
    } else {
        if (func_00686910(p, D_007194C0.unkB8) != 0) {
            return 1;
        }
        if (func_00686910(p, D_007194C0.unkB4) != 0) {
            return 1;
        }
    }
    return 0;
}
s32 func_006862A0(DrawObjFull *p);

#ifndef VERSION_F2
void func_00685D80(DrawObjFull *p) {
    s32 i;
    s32 k;
    u32 j;
    s32 n;
    TalkEntry *e;

    if (p->type == 0) {
        if (D_0048BF60.unk1D == p->kind) {
            if (D_0048BF60.unkA7 != 0) {
                return;
            }
            p->talkWait--;
            if (p->talkWait > 0) {
                p->talk = 0;
                p->talkCmd = 0;
                return;
            }
            p->talkWait = 0;
        }
        for (i = 0; i < 4; i++) {
            p->others[i] = -1;
        }
        for (j = 0, k = 0; j < D_0023BE14; j++) {
            if (p->unkB98 != D_00476DD0[j].unkB98) {
                p->others[k] = D_00476DD0[j].unkB98;
                k++;
            }
        }
    }
    if (p->active == 0) {
        return;
    }
    if (p->unkDBC != 0) {
        p->unkDBC--;
        if (p->unkDBC == 0) {
            p->unkDC0 = 0;
            p->unkDAA = 0;
            p->unkDC5 = 0;
        }
    }
    if (p->unkDBE != 0) {
        p->unkDBE--;
        if (p->unkDBE == 0) {
            p->unkDC1 = 0;
        }
    }
    if (p->unkDC8 != 0) {
        p->unkDD0++;
    }
    if (p->type == 0 && func_001AF4D0() == 0 && p->kind != D_0048BF60.unk1D) {
        return;
    }
    if (p->talk == 0) {
        return;
    }
    if (func_006AC490() != 0) {
        p->talk = 0;
        p->talkCmd = 0;
        return;
    }
    func_00686530(p);
    D_007194C0.unkC4[7] = 0;
    D_007194C0.unkC4[6] = 0;
    D_007194C0.unkC4[5] = 0;
    D_007194C0.unkC4[4] = 0;
    D_007194C0.unkC4[3] = 0;
    D_007194C0.unkC4[2] = 0;
    D_007194C0.unkC4[1] = 0;
    D_007194C0.unkC4[0] = 0;
    p->unkDC0 = 0;
    p->unkDC8 = 1;
    p->unkDCC = p->unkDD0;
    p->unkDD0 = 0;
    if (func_00686BB0(p) == 0) {
        if (p->kind == D_0048BF60.unk1D) {
            func_00686F10();
        }
        if (func_00686840(p) == 0) {
            n = p->type == 0 ? 5000 : 6000;
            for (i = 0; i < n; i++) {
                if (p->type == 0) {
                    e = func_00685190(p->unkB98, i, 0);
                } else {
                    e = func_00685190(8, i, 0);
                }
                if (e != NULL && e->id >= 0 && e->kind < 3 && D_007194C0.unkC4[e->kind] == 0) {
                    func_00686F80(p, e);
                }
            }
            func_006862A0(p);
        }
    }
    p->talk = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00719584[];
extern s32 D_00719588;
extern s32 D_0071958C;
extern s32 D_00719590[];
extern s32 D_00719594;
extern s32 D_00719598;
extern s32 D_0071959C;
extern s32 D_007195A0;

void func_00685D80(DrawObjFull *p) {
    DrawObjFull *temp_a6;
    s32 temp_s1;
    s32 var_a2;
    s32 var_s0;
    s32 var_v1;
    u32 var_a3;
    u8 temp_a5;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

    u8 *var_v0;

    if (p->type == 0) {
        var_a2 = 0;
        if (D_0048BF60.unk1D == p->kind) {
            if (D_0048BF60.unkA7 != 0) {
                p->talk = 0;
                p->talkCmd = 0;
                FIELD(p, s32, 0xDE4) = 0;
                return;
            }
            FIELD(p, s32, 0xDC0) -= 1;
            if (FIELD(p, s32, 0xDC0) > 0) {
                p->talk = 0;
                p->talkCmd = 0;
                FIELD(p, s32, 0xDE4) = 0;
                return;
            }
            FIELD(p, s32, 0xDC0) = 0;
            var_a2 = 0;
            goto block_7;
        }
block_7:
        do {
            temp_a1 = (u8 *)p + (var_a2 * 2);
            var_a2 += 1;
            FIELD(temp_a1, s16, 0xDB0) = 0xFF;
            FIELD(temp_a1, s16, 0xDB8) = 0;
        } while (var_a2 < 4);
        var_a3 = 0;
        var_v1 = 0;
        while (var_a3 < (u32)D_0023BE14) {
            temp_a6 = &D_00476DD0[var_a3];
            temp_a5 = temp_a6->unkB98;
            if ((p->unkB98 != temp_a5) || (p->unkBB4 != temp_a6->unkBB4)) {
                if (temp_a6->unkBB4 != 0) {
                    temp_a1_2 = (u8 *)p + (var_v1 * 2);
                    FIELD(temp_a1_2, s16, 0xDB0) = (s16)(temp_a5 & 0xFF);
                    FIELD(temp_a1_2, u16, 0xDB8) = (u16)temp_a6->unkBB4;
                } else {
                    temp_a1_3 = (u8 *)p + (var_v1 * 2);
                    FIELD(temp_a1_3, s16, 0xDB0) = (s16)(temp_a5 & 0xFF);
                    FIELD(temp_a1_3, s16, 0xDB8) = 0;
                }
                var_v1 += 1;
            }
            var_a3 += 1;
        }
        goto block_18;
    }
block_18:
    if (p->active == 0) {
        p->talk = 0;
        p->talkCmd = 0;
        FIELD(p, s32, 0xDE4) = 0;
        return;
    }
    if (p->unkDBC != 0) {
        p->unkDBC--;
        if (p->unkDBC == 0) {
            p->unkDC0 = 0;
            p->unkDAA = 0;
            p->unkDC5 = 0;
        }
    }
    if (p->unkDC8 != 0) {
        p->unkDD0 += 1;
    }
    if ((p->type == 0) && (func_001AF4D0() == 0) && (p->kind != D_0048BF60.unk1D)) {
        p->talk = 0;
        p->talkCmd = 0;
        FIELD(p, s32, 0xDE4) = 0;
        return;
    }
    if (p->talk != 0) {
        if (func_006AC490() != 0) {
            if ((F2_func_006BBD10() == -1) && (F2_func_006BBCB0() < 0)) {
                p->talk = 0;
                p->talkCmd = 0;
                FIELD(p, s32, 0xDE4) = 0;
                return;
            }
            goto block_35;
        }
block_35:
        func_00686530(p);
        D_007195A0 = 0;
        D_0071959C = 0;
        D_00719598 = 0;
        D_00719594 = 0;
        *D_00719590 = 0;
        D_0071958C = 0;
        D_00719588 = 0;
        *D_00719584 = 0;
        p->unkDC0 = 0;
        p->unkDC8 = 1;
        p->unkDCC = p->unkDD0;
        p->unkDD0 = 0;
        if (func_00686BB0(p) == 0) {
            if (p->kind == D_0048BF60.unk1D) {
                func_00686F10();
            }
            if (func_00686840(p) == 0) {
                var_s0 = 0;
                temp_s1 = (p->type != 0) ? 0x64 : 0xBB8;
                while (var_s0 < temp_s1) {
                    if (p->type == 0) {
                        var_v0 = (u8 *)(func_00685190((s32)p->kind, var_s0, 0));
                    } else {
                        var_v0 = (u8 *)func_00685190(8, var_s0, 0);
                    }
                    if ((var_v0 != NULL) && (FIELD(var_v0, s16, 0) >= 0)) {
                        if (p->type == 0) {
                            if (FIELD(var_v0, s8, 2) < 3) {
                                goto block_49;
                            }
                        } else if (FIELD(var_v0, s8, 2) < 0) {
block_49:
                            if (FIELD(((u8 *)&D_007194C0 + (FIELD(var_v0, s8, 2) * 4)), s32, 0xC4) == 0) {
                                func_00686F80(p, (TalkEntry *)var_v0);
                            }
                        }
                    }
                    var_s0 += 1;
                }
                func_006862A0(p);
            }
        }
        p->talk = 0;
    }
}
#endif

void func_00686290(DrawObjFull *p, s32 n) {
}

s32 func_00685590(DrawObjFull *p);
void func_0064C620(DrawObjFull *o, u8 kind);

/* Each frame after the talk is picked: says it (func_00685590) when one was chosen; our player
   then waits a second (half online) before the next. */
#ifndef VERSION_F2
void func_00686090(DrawObjFull *p) {
    s32 r;

    if (p->unkDC0) {
        if (p->unkDC0 == 2) {
            p->unkDC1 = 1;
        }
        func_00686290(p, 2);
        r = func_00685590(p);
        if (p->type == 0) {
            if (p->kind == D_0048BF60.unk1D && r != 0) {
                p->talkWait = D_00306590.unkC != 0 ? 30 : 60;
                func_0064C620(p, 0xB);
            }
        }
        p->unkDAA = 1;
        p->unkDC0 = 0;
    } else {
        func_00686290(p, 1);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00686090(DrawObjFull *p) {
    s32 temp_v0;

    if (p->unkDC0 != 0) {
        func_00686290(p, 2);
        temp_v0 = func_00685590(p);
        if (p->type == 0) {
            if ((p->kind == D_0048BF60.unk1D) && (temp_v0 != 0)) {
                FIELD(p, s32, 0xDC0) = (s32)((D_00306590.unkC == 0) ? 0x3C : 0x1E);
                func_0064C620(p, 0xB);
            }
        }
        p->unkDAA = 1;
        p->unkDC0 = 0;
        return;
    }
    func_00686290(p, 1);
}
#endif

/* The speeches being said (16 of 0x98 bytes, D_00718B40), and per channel which are heard
   (D_00718AC0: [0] the one playing). */
typedef struct {
    s16 active;         /* 0x00 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    s16 unk6;           /* 0x06 */
    s16 timer;          /* 0x08 */
    s8 fade;            /* 0x0A: steps left of the fade in/out */
    s8 wait;            /* 0x0B: frames to the next letter */
    u8 alpha;           /* 0x0C */
    s8 unkD;            /* 0x0D: our own player's */
    s16 shown;          /* 0x0E: bytes of the line shown */
    s16 len;            /* 0x10: bytes of the line */
    u8 unk12[2];
    u8 *text;           /* 0x14 */
    u8 buf[0x40];       /* 0x18: what's drawn (name, then the line) */
    s16 unk58;          /* 0x58 */
    s16 x;              /* 0x5A */
    DrawObjFull *who;   /* 0x5C */
    u16 unk60;          /* 0x60: the talk entry */
    s16 chars;          /* 0x62: letters of the line */
    u8 unk64;
    s8 unk65;           /* 0x65: letters garbled */
    s8 at;              /* 0x66: the letter being shown */
    u8 unk67;           /* 0x67: shown whole, not garbled */
    s8 line;            /* 0x68 */
    s8 lines;           /* 0x69 */
    char name[8];       /* 0x6A */
    s8 garbled[0x20];   /* 0x72 */
    u8 unk92;           /* 0x92: the speaker's colour */
    u8 unk93[0x98 - 0x93];
} Speech;

extern s8 D_0048BF88[];
extern s16 D_0023BF7A;
extern s16 D_0023BF78;
extern Speech *D_00718AC0[2][0x10];
extern Speech D_00718B40[0x10];
void func_00687AD0(Speech *s, s32 ch);
void func_00687420(Speech *s, s32 ch);

/* A free speech (marked in use, reset), or NULL. */
Speech *func_006854F0(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (D_00718B40[i].active == 0) {
            D_00718B40[i].active = 1;
            D_00718B40[i].timer = 0;
            D_00718B40[i].unk2 = 0;
            D_00718B40[i].unkD = 0;
            D_00718B40[i].unk60 = 0;
            return &D_00718B40[i];
        }
    }
    return NULL;
}
void func_00687E60(s32 id, s32 a);
s32 sprintf(char *dst, const char *fmt, ...);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_00191A70(f32 x);
extern char D_0070BF08[];
extern char D_0070BF10[];

/* Starts p's chosen talk entry (0xDB4) as a speech: near enough our player (800, a room apart
   only within 200 in height), its text from the room's speech data (players' or NPCs' part),
   its colour and name; 1 unless the text starts with D_0070BF08's mark. */
#ifdef NON_MATCHING   /* first draft: the speech data's address arithmetic, registers */
#ifndef VERSION_F2
s32 func_00685590(DrawObjFull *p) {
    TalkEntry *e;
    Speech *s;
    u8 *base;
    u16 *ids;
    s32 r;
    s32 i;
    u8 *t;
    char mark[4];

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (D_0048BF60.unkBD != 0) {
        return 0;
    }
    if (D_0048BF60.unkB9 & 4) {
        return 0;
    }
    if (!p->active) {
        return 0;
    }
    if (800.0f < func_00634380(p, D_00476DD0[D_0048BF60.unk1D].unk38)) {
        return 0;
    }
    if (p->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2 &&
        !(func_00191A70(p->unk38[1] - D_00476DD0[D_0048BF60.unk1D].unk38[1]) <= 200.0f)) {
        return 0;
    }
    if (p->type == 0) {
        e = func_00685190(p->unkB98, p->unkDB4 - 1, 1);
    } else {
        e = func_00685190(8, p->unkDB4 - 1, 1);
    }
    if (e == NULL) {
        return 0;
    }
    s = func_006854F0();
    if (s == NULL) {
        return 0;
    }
    p->unkDBC = *(s16 *)e->unk4;
    s->unk4 = *(s16 *)e->unk4;
    s->unk6 = *(s16 *)e->unk4;
    if (p->type == 0) {
        base = D_00306590.speech + 0x5C000 + p->kind * 0x5C00;
    } else {
        base = D_00306590.speech + 0x73000;
    }
    t = base + *(s32 *)(base + *(s32 *)(base + 4 + *(u16 *)&e->kind * 8));
    if (p->talkCmd != 0) {
        s->timer = 9999;
        if (p->talkCmd & 0x80) {
            s->unk92 = (p->talkCmd & 0x7F) + 9;
        } else {
            s->unk92 = (p->talkCmd & 0x7F) + 1;
        }
    } else {
        s->unk92 = 1;
    }
    s->text = t + 8;
    s->unk60 = p->unkDB4;
    s->unkD = 0;
    if (p->type == 0 && p->kind == D_0048BF60.unk1D) {
        s->unkD = 1;
    }
    s->unk58 = -1;
    s->who = p;
    s->unk58 = *(s16 *)(e->unk4 + 2);
    s->unk67 = 0;
    r = 1;
    t = s->text;
    mark[3] = 0;
    mark[2] = 0;
    mark[1] = 0;
    mark[0] = 0;
    sprintf(mark, D_0070BF08);
    if (t[0] == mark[0] && t[1] == mark[1]) {
        r = 0;
        s->unk67 = 1;
    }
    sprintf(s->name, D_0070BF10);
    if (s->name != NULL) {
        s->name[2] = p->unkB99 == 0 ? 0x3B : 0x3C;
        if (p->type == 0 && p->kind == D_0048BF60.unk1D) {
            s->name[2] = p->unkB99 == 0 ? 0x39 : 0x3A;
        }
    }
    ids = (u16 *)(base + *(s32 *)base + *(u16 *)&e->kind * 16);
    for (i = 0; i < 8; i++, ids++) {
        if (*ids != 0xFFFF) {
            if (*ids & 0x8000) {
                func_00687E60(*ids & 0x7FFF, 1);
            } else {
                func_00687E60(*ids & 0x7FFF, 0);
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00730710[];
s8 F2_func_00692D90(u8 *arg0, s32 arg1, s32 arg2);

s32 func_00685590(DrawObjFull *p) {
    u8 frame[0x90];
    s32 temp_a0;
    s32 temp_a0_3;
    s32 var_s2;
    s32 var_s3;
    s8 *temp_s0;
    s8 *var_v0_2;
    s8 var_v0_3;
    u16 *var_s0;
    u16 temp_v1_2;
    u8 *var_s1;
    u8 *var_s4;
    u8 *var_v0;
    u8 *temp_a0_2;

    u8 *temp_v0;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (D_0048BF60.unkBD != 0) {
        return 0;
    }
    if (D_0048BF60.unkB9 & 4) {
        return 0;
    }
    if (p->active == 0) {
        return 0;
    }
    if ((f32)0x5DC < func_00634380(p, D_00476DD0[D_0048BF60.unk1D].unk38)) {
        return 0;
    }
    temp_a0 = D_0048BF60.unk1D * 0x1100;
    if ((p->unk1E2 != FIELD(((u8 *)&D_00476DD0->unk1E2 + temp_a0), u16, 0)) && !(func_00191A70(p->unk38[1] - FIELD(((u8 *)&D_00476DD0->unk38[1] + temp_a0), f32, 0)) <= 100.0f)) {
        return 0;
    }
    if (FIELD(p, s32, 0xDE4) != 0) {
        var_s4 = F2_D_00730710;
    } else {
        if (p->type == 0) {
            var_v0 = (u8 *)(func_00685190((s32)p->kind, FIELD(p, s32, 0xDC4) - 1, 1));
        } else {
            var_v0 = (u8 *)(func_00685190(8, FIELD(p, s32, 0xDC4) - 1, 1));
        }
        var_s4 = var_v0;
    }
    if (var_s4 == NULL) {
        return 0;
    }
    temp_v0 = (u8 *)func_006854F0();
    if (temp_v0 == NULL) {
        return 0;
    }
    p->unkDBC = FIELD(var_s4, s16, 4);
    FIELD(temp_v0, s16, 4) = (s16)FIELD(var_s4, s16, 4);
    FIELD(temp_v0, s16, 6) = (s16)FIELD(var_s4, s16, 4);
    if (FIELD(p, s32, 0xDE4) != 0) {
        FIELD(temp_v0, s16, 8) = 0x270F;
        FIELD(temp_v0, s8, 0x92) = (s8)((p->talkCmd & 0x7F) + 9);
        var_v0_2 = (s8 *)(F2_func_001C18D0((s32)(s8)p->unkDB8[8], (s32)(u8)p->unkDC1));
    } else {
        if (p->type == 0) {
            var_s1 = D_00306590.speech + 0x5C000 + (p->kind << 0xF);
        } else {
            var_s1 = D_00306590.speech + 0x7C000;
        }
        if (p->talkCmd != 0) {
            FIELD(temp_v0, s16, 8) = 0x270F;
            if (p->talkCmd & 0x80) {
                var_v0_3 = (p->talkCmd & 0x7F) + 9;
            } else {
                var_v0_3 = (p->talkCmd & 0x7F) + 1;
            }
        } else {
            var_v0_3 = 1;
        }
        FIELD(temp_v0, s8, 0x92) = var_v0_3;
        var_v0_2 = (s8 *) (&var_s1[FIELD(&var_s1[FIELD((var_s1 + 4 + (FIELD(var_s4, u16, 2) * 8)), s32, 0)], s32, 0)] + 8);
    }
    FIELD(temp_v0, s8 *, 0x14) = var_v0_2;
    FIELD(temp_v0, s16, 0x60) = (s16)FIELD(p, s32, 0xDC4);
    FIELD(temp_v0, s8, 0xD) = 0;
    if (p->type == 0) {
        if (p->kind == D_0048BF60.unk1D) {
            FIELD(temp_v0, s8, 0xD) = 1;
        }
    }
    FIELD(temp_v0, s16, 0x58) = -1;
    FIELD(temp_v0, DrawObjFull *, 0x5C) = p;
    var_s2 = 1;
    FIELD(temp_v0, s16, 0x58) = (s16)FIELD(var_s4, s16, 6);
    FIELD(temp_v0, s8, 0x67) = 0;
    temp_s0 = FIELD(temp_v0, s8 *, 0x14);
    FIELD(frame, s8, 0x8F) = 0;
    FIELD(frame, s8, 0x8E) = 0;
    FIELD(frame, s8, 0x8D) = 0;
    FIELD(frame, s8, 0x8C) = 0;
    sprintf((char *)(frame + 0x8C), D_0070BF08);
    if ((FIELD(temp_s0, s8, 0) == FIELD(frame, s8, 0x8C)) && (FIELD(temp_s0, s8, 1) == FIELD(frame, s8, 0x8D))) {
        var_s2 = 0;
        FIELD(temp_v0, s8, 0x67) = 1;
    }
    sprintf((char *)((u8 *)temp_v0 + 0x6A), D_0070BF10);
    temp_a0_2 = (u8 *)temp_v0 + 0x6A;
    if (temp_a0_2 != NULL) {
        FIELD(temp_a0_2, s8, 2) = ((u8)p->unkB99 == 0) ? 0x3B : 0x3C;
        if ((p->type == 0) && (p->kind == D_0048BF60.unk1D)) {
            FIELD(temp_a0_2, s8, 2) = ((u8)p->unkB99 == 0) ? 0x39 : 0x3A;
        }
    }
    if (FIELD(p, s32, 0xDE4) == 0) {
        var_s3 = 0;
        var_s0 = (u16 *)((u8 *)&var_s1[FIELD(var_s1, s32, 0)] + (FIELD(var_s4, u16, 2) * 0x10));
        do {
            temp_v1_2 = *var_s0;
            if (temp_v1_2 != 0xFFFF) {
                temp_a0_3 = temp_v1_2 & 0x7FFF;
                if (temp_v1_2 & 0x8000) {
                    func_00687E60(temp_a0_3, 1);
                } else {
                    func_00687E60(temp_a0_3, 0);
                }
            }
            var_s3 += 1;
            var_s0 = (u16 *)((u8 *)var_s0 + 2);
        } while (var_s3 < 8);
    } else {
        FIELD(temp_v0, s16, 0x58) = F2_func_00692D90((u8 *) p, (s32)p->unkDB8[8], (s32)(u8)p->unkDC1);
    }
    return var_s2;
}
#endif
#endif

extern f32 D_00239CF0;          /* 0.3 */
extern u8 *D_0023AFB8;          /* the letter shown for a garbled one (two bytes) */
/* The start of line n of text. */
u8 *func_006873A0(u8 *text, s32 n) {
    s32 i = 0;
    u8 c;

loop:
    if (i != n) {
        c = *text++;
        if (c != 0) {
            if (c == '\n') {
                i++;
            }
            goto loop;
        }
    }
    return text;
}

/* The bytes of a line (to its end, '\n' or '\r'). */
s32 func_006873E0(u8 *line) {
    s32 n = 0;
    u8 c;

    while (1) {
        c = *line++;
        if (c == 0 || c == '\n' || c == '\r') {
            break;
        }
        n++;
    }
    return n;
}

/* 0 for the first byte of a two-byte (Shift-JIS) letter, else 1. */
s32 func_00687A80(u8 c) {
    if (c >= 0x80 && c < 0xA0) {
        return 0;
    }
    if (c >= 0xE0 && c < 0x100) {
        return 0;
    }
    return 1;
}

u16 func_001ADEF0(s32 n);
s32 func_001B88D0(DrawObjFull *who, s32 a, s32 b);
void func_001B38B0(u8 *buf);
void func_001B37E0(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);

/* Plays speech s on channel ch (0 ours, 1 the other's): fades in each line of its text, shows it
   letter by letter (some letters garbled when the speaker's unkDB8 is set), holds it, fades it out,
   and goes on to the next line. */
#ifdef NON_MATCHING   /* registers and scheduling differ throughout (405 vs 409) */
void func_00687420(Speech *s, s32 ch) {
    DrawObjFull *who = s->who;
    u8 *p;
    s8 n;
    s32 i;
    s32 j;
    s32 step;
    s32 r;
    s8 left;
    u8 c;

    switch (s->unk2) {
    case 0:
        s->unk2 = 1;
        n = 0;
        p = s->text;
        while ((c = *p++) != 0) {
            if (c == '\n') {
                n++;
            }
        }
        s->lines = n;
        s->line = 0;
        who->unk1075 = s->unk92;
        /* fall through */
    case 1:
        s->fade = 8;
        s->alpha = 0;
        s->unk2 = 2;
        s->wait = 0;
        s->shown = 0;
        s->unk4 = s->unk6;
        memset(s->buf, 0, 0x40);
        s->len = func_006873E0(func_006873A0(s->text, s->line));
        s->x = 0x140 - s->len * 10 / 2;
        if (ch == 1) {
            func_001B88D0(s->who, 0, s->unk58);
        } else if (D_007194C0.unkB8 == NULL) {
            func_001B88D0(s->who, 0, s->unk58);
        } else if (*(s16 *)((u8 *)D_007194C0.unkB8 + 0x58) >= 0) {
            func_001B88D0(s->who, 0, s->unk58);
        }
        p = s->text;
        memset(s->garbled, 0, 0x20);
        s->chars = 0;
        for (i = 0; i < s->len; s->chars++) {
            /* (the original tests the first byte every time) */
            if (func_00687A80(*p) == 0) {
                i += 2;
            } else {
                i += 1;
            }
        }
        if (s->chars >= 3) {
            left = 0;
            if (s->who != NULL && *(s32 *)s->who->unkDB8 != 0) {
                s->unk65 = (s32)(D_00239CF0 * (f32)s->chars);
                if (s->unk67 == 0) {
                    left = s->unk65 + (func_001ADEF0(1) & 0xFFFF & 1);
                } else {
                    s->unk65 = 0;
                    left = 0;
                }
            }
            while (left != 0) {
                n = s->chars;
                if (n < 2) {
                    break;
                }
                r = (func_001ADEF0(1) & 0xFFFF) % n;
                if (r != 0 && r < n) {
                    left--;
                    if (s->garbled[r] == 0) {
                        s->garbled[r] = 1;
                    }
                }
            }
        }
        s->at = 0;
        /* fall through */
    case 2:
        if (--s->fade < 0) {
            s->unk2 = 3;
            s->fade = 0;
            s->alpha = 0x80;
        } else {
            s->alpha += 0x10;
            if (s->alpha > 0x80) {
                s->alpha = 0x80;
            }
        }
        break;
    case 3:
        if (s->shown >= s->len) {
            if (--s->unk4 < 0) {
                s->fade = 8;
                s->unk2 = 4;
            }
        }
        break;
    case 4:
        if (--s->fade < 0) {
            s->line++;
            if (s->line < s->lines) {
                s->unk2 = 1;
            } else {
                s->active = 0;
                who->unk1075 = 0;
            }
            s->fade = 0;
            s->alpha = 0;
            func_001B38B0(s->buf);
            return;
        }
        s->alpha -= 0x10;
        if (s->alpha > 0x80) {
            s->alpha = 0;
        }
        break;
    }

    s->wait--;
    step = 0;
    if (s->wait < 0) {
        s->wait = 0;
        step = 1;
    }
    func_001B38B0(s->buf);
    if (step != 0) {
        memset(s->buf, 0, 0x40);
        p = s->text;
        memcpy(s->buf, s->name, 4);
        j = 0;
        if (s->unk67 != 0) {
            memcpy(s->buf + 4, p, s->shown);
        } else {
            for (i = 0; i < s->shown; j++) {
                u8 *q = s->text + i;
                if (func_00687A80(*q) == 0) {
                    if (s->garbled[j] != 0) {
                        memcpy(s->buf + 4 + i, D_0023AFB8, 2);
                    } else {
                        memcpy(s->buf + 4 + i, q, 2);
                    }
                    i += 2;
                } else {
                    memcpy(s->buf + 4 + i, q, 1);
                    i += 1;
                }
            }
        }
        if (s->shown < s->len) {
            p += s->shown;
            if (func_00687A80(*p) == 0) {
                if (s->garbled[s->at] != 0) {
                    memcpy(s->buf + 4 + s->shown, D_0023AFB8, 2);
                } else {
                    memcpy(s->buf + 4 + s->shown, p, 2);
                }
                s->shown += 2;
            } else {
                memcpy(s->buf + 4 + s->shown, p, 1);
                s->shown += 1;
            }
            s->at++;
        }
    }
    if (func_006AC490() == 0) {
        if (ch == 0) {
            func_001B37E0(s->x, 0x140, 1, 0x14, s->buf, s->alpha);
        } else {
            func_001B37E0(s->x, 0x15A, 1, 0x14, s->buf, s->alpha);
        }
    }
    if (s->unk4 < 0x1E && (&D_0023BF78)[ch] >= 2) {
        Speech *t = D_00718AC0[ch][1];
        if (t != NULL && t->active != 0) {
            s->unk4 = 0;
        }
    }
}
#endif

/* Queues speech s on channel ch, kept in order of timer (largest first); 16 at most. */
#ifdef NON_MATCHING   /* the swap's second store isn't moved into the loop branch's delay slot */
void func_00687AD0(Speech *s, s32 ch) {
    s16 *n;
    s32 i;
    s32 j;
    Speech *t;
    Speech **q;

    if (s->active != 0) {
        n = &(&D_0023BF78)[ch];
        if (*n < 0x10) {
            q = D_00718AC0[ch];
            q[(*n)++] = s;
            i = *n - 2;
            j = *n - 1;
            if (i >= 0) {
                do {
                    t = q[j - 1];
                    if (!(t->timer < s->timer)) {
                        break;
                    }
                    q[j - 1] = s;
                    q[j] = t;
                    i--;
                    j--;
                } while (i >= 0);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING   /* the second clearing loop's store stays out of its bnez delay slot in the original */
void func_006871E0(void) {
    s32 i;
    s32 j;
    Speech *s;

    if (D_0048BF88[0] == 0 && D_0048BF60.unkBD == 0 && !(D_0048BF60.unkB9 & 4)) {
        D_0023BF7A = 0;
        D_0023BF78 = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0xF; j >= 0; j--) {
                D_00718AC0[i][j] = 0;
            }
        }
        for (i = 0, s = D_00718B40; i < 0x10; i++, s++) {
            if (s->active != 0) {
                s->timer++;
                func_00687AD0(s, s->unkD);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 1; j < 0x10; j++) {
                if (D_00718AC0[i][j] != NULL) {
                    D_00718AC0[i][j]->active = 0;
                }
                D_00718AC0[i][j] = NULL;
            }
        }
        D_007194C0.unkB4 = NULL;
        D_007194C0.unkA8 = 0;
        if ((s = D_00718AC0[0][0]) != NULL) {
            func_00687420(s, 0);
            D_007194C0.unkA8 = s->unk60;
            D_007194C0.unkB4 = s->who;
        }
        D_007194C0.unkB8 = NULL;
        D_007194C0.unkAA = 0;
        if ((s = D_00718AC0[1][0]) != NULL) {
            func_00687420(s, 1);
            D_007194C0.unkAA = s->unk60;
            D_007194C0.unkB8 = s->who;
        }
    }
}
#endif

/* Counts how long each talk entry has been going (0 once it stops). */
void func_00685CF0(void) {
    s32 i;

    for (i = 0; i < 0x200; i++) {
        if (D_007194C0.said[i / 32] & (1 << (i % 32))) {
            D_007194C0.since[i]++;
        } else {
            D_007194C0.since[i] = 0;
        }
    }
}

/* Whether one of the two speaking now (D_007194C0.unkB8, unkB4) is character id (by == 0) or the
   NPC of model id (+ 1). */
s32 func_006861F0(s32 by, s32 id) {
    if (by == 0) {
        if (D_007194C0.unkB8 != NULL && D_007194C0.unkB8->unkB98 == id) {
            return 1;
        }
        if (D_007194C0.unkB4 != NULL && D_007194C0.unkB4->unkB98 == id) {
            return 1;
        }
    } else {
        if (D_007194C0.unkB8 != NULL && D_007194C0.unkB8->unkBB4 == id) {
            return 1;
        }
        if (D_007194C0.unkB4 != NULL && D_007194C0.unkB4->unkBB4 == id) {
            return 1;
        }
    }
    return 0;
}

s16 *func_00686EA0(s32 id);

/* Once more said (0x2, 9999 at most). */
void func_00686F30(void) {
    extern s32 D_00719590[];
    s16 *p = func_00686EA0(D_00719590[0]);

    if (p != NULL) {
        p[1]++;
        if (p[1] > 9999) {
            p[1] = 9999;
        }
    }
}

extern s16 D_00717B20[1000][2];     /* the entries said so far: id, how often (-1 free) */

/* The record of entry id, a new one if it has none (NULL when full). */
s16 *func_00686EA0(s32 id) {
    s32 i;
    s16 *p = D_00717B20[0];
    s16 *r = NULL;

    for (i = 0; i < 1000; i++, p += 2) {
        if (p[0] == id) {
            r = p;
            break;
        }
        if (r == NULL && p[0] < 0) {
            r = p;
        }
    }
    if (r != NULL) {
        r[0] = id;
    }
    return r;
}

/* The entry of kind 3 to say becomes a if it was said less often than the one picked (or as
   often, and its number is lower). */
void func_00686DF0(s32 a) {
    s16 *p;
    s16 *q;

    if (D_007194C0.unkE4[0] < 0) {
        func_00686EA0(a);
        D_007194C0.unkE4[0] = a;
        return;
    }
    p = func_00686EA0(D_007194C0.unkE4[0]);
    q = func_00686EA0(a);
    if (p != NULL && q != NULL) {
        if (p[1] > q[1]) {
            D_007194C0.unkE4[0] = a;
        } else if (p[1] == q[1] && p[0] > q[0]) {
            D_007194C0.unkE4[0] = a;
        }
    }
}

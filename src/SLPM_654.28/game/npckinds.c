#include "common.h"
#ifdef VERSION_F2
#include "enemy.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "npc.h"

/* The NPCs by kind (func_00651EF0 picks the update by model; model 0x1D's is in npcs.c): each has the same
   states and its own story, by room and step (unk1150). */

extern DrawObjFull D_00476DD0[];
extern u32 D_0048AD90[];        /* the event flags */

u16 func_001ADEF0(s32 which);
void func_001AC8B0(char *name, s32 a);
s32 func_001AC9A0(s32 a);
s32 func_001B7A50(s32 a, s32 b, s32 c);
void func_005400E0(u16 id, s32 timer);
void func_00540370(s32 a);
void func_005403E0(s32 a, s32 b);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void func_00551AB0(u8 n, Npc *o);
void func_0058DD50(Npc *n);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);
void func_005F3C90(Npc *n);
s32 func_005F4080(Npc *n);
void func_005F40C0(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
f32 func_00634380(Npc *n, f32 *pos);
void func_00639CE0(Npc *n);
void func_00652B50(Npc *n, s32 a);

/* An NPC's update: its state's part, then the common ones. */
#define NPC_KIND(name, s0, s1, s2, s3, s4, s5, s6, s7) \
    void name(Npc *n) {                                \
        switch (n->unkFCF) {                           \
        case 0:                                        \
            s0(n);                                     \
            break;                                     \
        case 1:                                        \
            s1(n);                                     \
            break;                                     \
        case 2:                                        \
            s2(n);                                     \
            break;                                     \
        case 3:                                        \
            s3(n);                                     \
            break;                                     \
        case 5:                                        \
            s5(n);                                     \
            break;                                     \
        case 6:                                        \
            s6(n);                                     \
            break;                                     \
        case 7:                                        \
            s7(n);                                     \
            break;                                     \
        case 4:                                        \
            s4(n);                                     \
            break;                                     \
        }                                              \
        func_00639CE0(n);                              \
        func_005F4BE0(n);                              \
        func_0058DD50(n);                              \
        func_005F4C10(n);                              \
    }

/* The states all kinds have alike: 1 starts, 2 alive (its story, until it dies), 3 dying, 4 dead,
   5 and 6 with a player, 7 talking. */
#define NPC_STATES(s1, s2, s3, s4, s5, s6, s7, story)     \
    void s1(Npc *n) {                                     \
        n->unkFCF = 2;                                    \
        n->visible = 1;                                   \
        func_005F41F0(n, (NpcCycle *)n->unk10A4);         \
    }                                                     \
    NPC_STATES2(s2, s3, s4, s5, s6, s7, story)
#define NPC_STATES2(s2, s3, s4, s5, s6, s7, story)        \
    void s5(Npc *n) {                                     \
        func_005F4380(n);                                 \
    }                                                     \
    void s6(Npc *n) {                                     \
        func_005F46A0(n);                                 \
    }                                                     \
    void s3(Npc *n) {                                     \
        func_005F40C0(n);                                 \
    }                                                     \
    void s7(Npc *n) {                                     \
        func_005F41F0(n, (NpcCycle *)n->unk10A4);         \
    }                                                     \
    void s4(Npc *n) {                                     \
    }                                                     \
    void s2(Npc *n) {                                     \
        s32 r = func_005F4080(n);                         \
                                                          \
        if (r == 0) {                                     \
            story(n);                                     \
            func_005F41F0(n, (NpcCycle *)n->unk10A4);     \
            return;                                       \
        }                                                 \
        if (r == 1) {                                     \
            n->unkFCF = 3;                                \
        } else {                                          \
            n->unkFCF = 4;                                \
            n->unk544 = 0;                                \
            func_005F4B30(n->slot);                       \
        }                                                 \
        func_00652B50(n, 0);                              \
    }

/* Everything from the start, then state 1. */
#define NPC_RESET(n)       \
    NPC_STEPS0(n)          \
    NPC_ACT0(n)            \
    (n)->unkFB8[0] = 0;    \
    (n)->unkFB7 = 0;       \
    (n)->unkFCF = 1;

/* The story's next step. */
#define NPC_ON(n)          \
    (n)->unkFD0[0] = 0;    \
    (n)->unk1150++;        \
    (n)->unkFD0[2] = 0;    \
    (n)->unkFD0[3] = 0;

/* Walking to `to`: straight, or by the room's way nodes past walls. */
void func_0068AE50(Npc *n, f32 *to);
#ifdef NON_MATCHING   /* registers, delay slots */
void func_0068AE50(Npc *n, f32 *to) {
    s32 hit;

    switch (n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)to;
        if (func_00549860(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        func_00602A20(n->unkFDC, to, n->unk38);
        /* fallthrough */
    case 1:
        if (func_00549860(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (func_00634380(n, n->unkFDC) < 50.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}
#endif

/* ---- models 0x64, 0x6A: leads the way out ---- */

void func_0068B720(Npc *n);
void func_0068B800(Npc *n);
void func_0068B870(Npc *n);
void func_0068B840(Npc *n);
void func_0068B820(Npc *n);
void func_0068B830(Npc *n);
void func_0068B850(Npc *n);
void func_0068B860(Npc *n);
void func_0068B8F0(Npc *n);

NPC_KIND(func_0068B630, func_0068B720, func_0068B800, func_0068B870, func_0068B840, func_0068B860, func_0068B820,
         func_0068B830, func_0068B850)
NPC_STATES(func_0068B800, func_0068B870, func_0068B840, func_0068B860, func_0068B820, func_0068B830, func_0068B850, func_0068B8F0)

static void func_0068BA00(Npc *n);
void func_0068BA20(Npc *n);
void func_0068BAF0(Npc *n, s32 i);
void func_0068BC00(Npc *n, s32 i);
void func_0068BD30(Npc *n);
void func_0068BEB0(Npc *n);
void func_0068BFA0(Npc *n);
void func_0068C160(Npc *n);

void func_0068B720(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 9;
    NPC_RESET(n)
    NPC_WAKE(n)
    switch (n->unk1040[0]) {
    case 3:
    default:
        n->unk1150 = 0;
        break;
    case 6:
        n->unk1150 = 0x14;
        break;
    case 9:
        n->unk1150 = 0x28;
        break;
    }
}

/* (model 0x64) Five stops: waits for us at each, walks on, fires at what follows; the other: to a door. */
#ifndef VERSION_F2
void func_0068B8F0(Npc *n) {
    if (n->unkBB4 == 0x64) {
        switch (n->unk1150) {
        case 0:
        case 3:
        case 6:
        case 9:
        case 12:
            func_0068BA20(n);
            break;
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            func_0068BAF0(n, (n->unk1150 - 1) / 3);
            break;
        case 2:
        case 5:
        case 8:
        case 11:
            func_0068BC00(n, (n->unk1150 - 2) / 3);
            break;
        case 14:
            func_0068BD30(n);
            break;
        case 20:
            n->unkBA0 |= GAME(0x400000, 0x10000000);
            func_0068BEB0(n);
            break;
        case 21:
            n->unkBA0 |= GAME(0x400000, 0x10000000);
            func_0068BFA0(n);
            break;
        }
    } else {
        n->unkBA0 |= GAME(0x400000, 0x10000000);
        n->unk31[1] = 0xFF;
        func_0068C160(n);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_006A0AB0(Npc *arg0);

void func_0068B8F0(Npc *n) {
    n->unkBA0 |= 0x10000000;
    F2_func_006A0AB0(n);
}
#endif

static void func_0068BA00(Npc *n) {
    NPC_ON(n)
}

/* Looks out for a player within 300. */
void func_0068BA20(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_ACT(n, 9)
        n->unkFCD = 8;
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        func_005F3C90(n);
        if (n->unk1024 != NULL && !(300.0f <= func_00634380(n, n->unk1024->unk38))) {
            func_00652B50(n, 1);
            func_0068BA00(n);
        }
        break;
    }
}

typedef struct {
    Vec3 at[5];
} FiveStops;
extern FiveStops D_006FB800;

#ifdef NON_MATCHING   /* registers, delay slots */
void func_0068BAF0(Npc *n, s32 i) {
    FiveStops s = D_006FB800;

    NPC_GOAL(n, s.at[i])
    func_0068AE50(n, &s.at[i].x);
    NPC_MODE(n, 7)
    if (!(100.0f <= func_00634380(n, n->goal))) {
        func_00652B50(n, 1);
        func_0068BA00(n);
    }
}
#endif

void func_0068BC00(Npc *n, s32 i) {
    switch (NPC_STEP(n)) {
    case 0:
        func_005F3C90(n);
        if (n->unk1024 != NULL) {
            *(Vec3 *)n->unkFDC = *(Vec3 *)n->unk1024->unk38;
        }
        n->unk113C = (func_001ADEF0(1) & 3) + 1;
        NPC_ACT(n, 0xC)
        n->unkFD0[2] = 2;
        n->unkFCC = 1;
        break;
    case 1:
        NPC_ACT(n, 0xC)
        NPC_NEXT(n);
        n->unkFCC = 1;
        /* fallthrough */
    case 2:
        if (NPC_DONE(n)) {
            func_00652B50(n, 1);
            func_0068BA00(n);
        }
        break;
    }
}

void func_0068BD30(Npc *n) {
    DrawObjFull *p;

    switch (NPC_STEP(n)) {
    case 0:
        NPC_ACT(n, 9)
        n->unkFCD = 8;
        func_005F3C90(n);
        p = n->unk1024;
        if (p != NULL && !(300.0f <= func_00634380(n, p->unk38))) {
            *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
            n->unk113C = 1;
            NPC_ACT(n, 0xC)
            n->unkFD0[2] = 2;
            n->unkFCC = 1;
        }
        break;
    case 1:
        NPC_ACT(n, 0xC)
        NPC_NEXT(n);
        n->unkFCC = 1;
        /* fallthrough */
    case 2:
        if (NPC_DONE(n)) {
            func_00652B50(n, 1);
            n->unkFD0[2] = 0;
        }
        break;
    }
}

extern Vec3 D_006FB840;
extern Vec3 D_006FB850;
extern Vec3 D_006FB860;

#ifdef NON_MATCHING   /* registers, delay slots */
void func_0068BEB0(Npc *n) {
    Vec3 v = D_006FB840;

    n->visible |= 1;
    NPC_GOAL(n, v)
    func_0068AE50(n, &v.x);
    NPC_MODE(n, 2)
    if (!(100.0f <= func_00634380(n, n->goal))) {
        func_00652B50(n, 1);
        func_0068BA00(n);
    }
}
#endif

#ifdef NON_MATCHING   /* registers, delay slots */
void func_0068BFA0(Npc *n) {
    Vec3 v = D_006FB850;
    Vec3 look = D_006FB860;

    NPC_GOAL(n, v)
    n->unkFD0[2] = 0;
    if (!(50.0f <= func_00634380(n, n->goal))) {
        n->unkFD0[2] = 1;
    }
    switch (NPC_STEP(n)) {
    case 0:
        NPC_MODE(n, 2)
        NPC_GOAL(n, v)
        func_0068AE50(n, n->goal);
        break;
    case 1:
        NPC_NEXT(n);
        n->unkFCC = 1;
        NPC_ACT(n, 0xE)
        if (n->unkFB7 != 0xE) {
            func_00652B50(n, 1);
        }
        /* fallthrough */
    case 2:
        *(Vec3 *)n->unkFDC = *(Vec3 *)&look;
        if (NPC_DONE(n)) {
            func_00652B50(n, 1);
        }
        break;
    }
}
#endif

/* Lies there until it is wanted (0x114C), then plays its motion once. */
void func_0068C160(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        if (n->unk113D[0xF] != 0) {
            n->unkFD0[2] = 1;
            n->unkFD4 = 0x640;
            n->unk1155 = 1;
            n->unkFCC = 1;
            NPC_MODE(n, 8)
            func_00652B50(n, 1);
        } else {
            NPC_WAKE(n)
        }
        break;
    case 1:
        if (NPC_DONE(n)) {
            NPC_NEXT(n);
            NPC_WAKE(n)
        }
        break;
    }
}

/* ---- model 0xCE (scenario 0x23, "below freezing point") ---- */

void func_0068FC60(Npc *n);
void func_0068FCE0(Npc *n);
void func_0068FD50(Npc *n);
void func_0068FD20(Npc *n);
void func_0068FD00(Npc *n);
void func_0068FD10(Npc *n);
void func_0068FD30(Npc *n);
void func_0068FD40(Npc *n);
void func_0068FDD0(Npc *n);

NPC_KIND(func_0068FB70, func_0068FC60, func_0068FCE0, func_0068FD50, func_0068FD20, func_0068FD40, func_0068FD00,
         func_0068FD10, func_0068FD30)
NPC_STATES(func_0068FCE0, func_0068FD50, func_0068FD20, func_0068FD40, func_0068FD00, func_0068FD10, func_0068FD30, func_0068FDD0)

static void func_0068FEE0(Npc *n);
void func_0068FF00(Npc *n);
void func_0068FFA0(Npc *n);
void func_006900F0(Npc *n);
void func_00690300(Npc *n);
void func_00690380(Npc *n);
void func_00690620(Npc *n);

void func_0068FC60(Npc *n) {
    NPC_RESET(n)
    NPC_WAKE(n)
}

#ifndef VERSION_F2
void func_0068FDD0(Npc *n) {
    if (n->unk1E2 == 1) {
        switch (n->unk1150) {
        case 0:
            func_0068FF00(n);
            break;
        case 1:
            func_0068FFA0(n);
            break;
        case 2:
            NPC_WAKE(n)
            break;
        }
    } else if (n->unk1E2 == 2) {
        switch (n->unk1150) {
        case 0:
            func_006900F0(n);
            break;
        case 1:
            func_00690300(n);
            break;
        case 2:
            func_00690380(n);
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00690A90(Npc *n);

void func_0068FDD0(Npc *n) {
    switch (n->unk1150) {
    case 0:
        func_00690A90(n);
        break;
    case 1:
        func_0068FFA0(n);
        break;
    case 2:
        func_00690380(n);
        break;
    }
}
#endif

static void func_0068FEE0(Npc *n) {
    NPC_ON(n)
}

/* Waits for event 32. */
void func_0068FF00(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_WAKE(n)
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        if (D_0048AD90[1] & 1) {
            func_0068FEE0(n);
        }
        break;
    }
}

extern Vec3 D_006FBAE8;
extern Vec3 D_006FBAF8;

/* Walks out to room 2 (at once when we leave). */
void func_0068FFA0(Npc *n) {
    Vec3 door = D_006FBAE8;
    Vec3 in = D_006FBAF8;

    NPC_GOAL(n, door)
    func_0068AE50(n, &door.x);
    NPC_MODE(n, 1)
    if (!(50.0f <= func_00634380(n, n->goal)) || (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x10000, 0x2000000))) {
        n->visible = 0;
        n->unk1E2 = 2;
        NPC_PUT(n, in)
        n->unk92 = -0x4000;
        func_0068FEE0(n);
        n->unk1150 = 0;
        func_00690620(n);
    }
}

extern Vec3 D_006FBB08;
extern Vec3 D_006FBB18;

void func_006900F0(Npc *n) {
    Vec3 in = D_006FBB08;
    Vec3 to = D_006FBB18;

    if (D_0048AD90[1] & 0x400) {
        n->unkFD0[0] = 0;
        n->unk1150 = 2;
        n->unkFD0[2] = 0;
        n->unkFD0[3] = 0;
        func_00690620(n);
        return;
    }
    switch (NPC_STEP(n)) {
    case 0:
        NPC_MODE(n, 1)
        NPC_NEXT(n);
        NPC_PUT(n, in)
        n->unk92 = -0x4000;
        /* fallthrough */
    case 1:
        NPC_GOAL(n, to)
        func_0068AE50(n, &to.x);
        NPC_MODE(n, 1)
        if (!(50.0f <= func_00634380(n, n->goal))) {
            n->unkFD0[0] = 0;
            n->unk1150 = 1;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            NPC_WAKE(n)
            func_00690620(n);
        }
        break;
    case 2:
        break;
    }
}

/* Waits for event 42. */
void func_00690300(Npc *n) {
    if (D_0048AD90[1] & 0x400) {
        func_0068FEE0(n);
        func_00690620(n);
    } else {
        NPC_WAKE(n)
    }
}

typedef struct {
    Vec3 at[2];
} TwoStops;
extern TwoStops D_006FBB30;
extern Vec3 D_006FBB48;

#ifndef VERSION_F2
void func_00690380(Npc *n) {
    TwoStops s = D_006FBB30;
    Vec3 in = D_006FBB48;

    switch (NPC_STEP(n)) {
    case 0:
        NPC_MODE(n, 1)
        NPC_NEXT(n);
        NPC_PUT(n, in)
        n->unk92 = -0x4000;
        break;
    case 1:
    case 2:
        n->goal[0] = s.at[NPC_STEP(n) - 1].x;
        n->goal[1] = s.at[NPC_STEP(n) - 1].y;
        n->goal[2] = s.at[NPC_STEP(n) - 1].z;
        func_0068AE50(n, &s.at[NPC_STEP(n) - 1].x);
        NPC_MODE(n, 1)
        if (!(50.0f <= func_00634380(n, n->goal))) {
            NPC_NEXT(n);
        }
        break;
    case 3:
        n->unkFF4 = 0x8000;
        n->unkFCC = 1;
        NPC_NEXT(n);
        NPC_MODE(n, 0xD)
        break;
    case 4:
        if (NPC_DONE(n)) {
            NPC_WAKE(n)
            NPC_NEXT(n);
        }
        break;
    case 5:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00690380(Npc *n) {
    NpcRecord *temp_a5;
    u8 temp_a4;

    u8 var_v1;

    temp_a4 = n->unkFD0[2];
    temp_a5 = &D_003614F0[n->slot];
    switch (temp_a4) {
    case 0:
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 3) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 3;
            n->visible = 1;
        }
        n->unkFD0[2] += 1;
        n->unkFCC = 1;
        n->unkFF4 = (u16)n->unk92;
        break;
    case 1:
        if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x02000000) {
            var_v1 = temp_a5->flags & 0xFE;
block_15:
            temp_a5->flags = var_v1;
        } else {
            if ((s8)n->unkFCC == 0) {
                n->unkFD0[2] = temp_a4 + 1;
                n->visible = 0;
                return;
            }
        case 3:;
        }
        break;
    case 2:
        var_v1 = temp_a5->flags & 0xFE;
        goto block_15;
        break;
    }
}
#endif

/* Its record keeps where it is. */
void func_00690620(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    *(Vec3 *)r->pos = *(Vec3 *)n->unk38;
    r->heading = n->unk92;
    r->scenario = n->unk1E2;
    r->unk28 = n->unk1150;
}

/* ---- model 0xCB (scenario 0x29) ---- */

void func_00690760(Npc *n);
void func_006907E0(Npc *n);
void func_00690850(Npc *n);
void func_00690820(Npc *n);
void func_00690800(Npc *n);
void func_00690810(Npc *n);
void func_00690830(Npc *n);
void func_00690840(Npc *n);
void func_006908D0(Npc *n);

NPC_KIND(func_00690670, func_00690760, func_006907E0, func_00690850, func_00690820, func_00690840, func_00690800,
         func_00690810, func_00690830)
NPC_STATES(func_006907E0, func_00690850, func_00690820, func_00690840, func_00690800, func_00690810, func_00690830, func_006908D0)

void func_00690910(Npc *n);
void func_00690A90(Npc *n);
void func_00690B20(Npc *n);
void func_00690BF0(Npc *n);

void func_00690760(Npc *n) {
    NPC_RESET(n)
    NPC_WAKE(n)
}

void func_006908D0(Npc *n) {
    switch (D_00306590.unk1A) {
    case GAME(0x29, 0x1A):
        func_00690910(n);
        break;
    }
}

#ifndef VERSION_F2
void func_00690910(Npc *n) {
    if (n->unk1E2 == 0x50) {
        switch (n->unk1150) {
        case 0:
            func_00690A90(n);
            break;
        case 1:
            func_00690B20(n);
            break;
        case 2:
            func_00690BF0(n);
            break;
        }
    } else if (n->unk1E2 == 0x4C) {
        switch (n->unk1150) {
        case 0:
            NPC_PLAY(n, 0x64D)
            n->unkFD0[1]++;
            break;
        case 1:
            if (NPC_DONE(n)) {
                NPC_PLAY(n, 0x64D)
            }
            break;
        case 2:
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00740CC0[];

void func_00690910(Npc *n) {
    u8 frame[0x30];
    NpcRecord *temp_v1;
    s32 temp_a1;

    u8 var_v1;

    FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_00740CC0, s64, 0);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_00740CC0, f32, 8);
    temp_v1 = &D_003614F0[n->slot];
    switch (n->unkFD0[2]) {
    case 0:
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 0) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 0;
            n->visible = 1;
        }
        n->unkFD0[2] += 1;
        n->unk1156[9] = 1;
        break;
    case 1:
        temp_a1 = n->unk4[1] + 0x1A;
        if ((1 << (temp_a1 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a1 >> 5) * 4)), s32, 0)) {
            n->unk1156[9] = 0;
            if (n->unkBB4 == 0x65) {
                var_v1 = n->unkFD0[2] + 1;
block_33:
                n->unkFD0[2] = var_v1;
            } else {
                n->unkFD0[2] = 4;
                n->unkFD4 = (s16)FIELD(temp_v1, u16, 0x54);
                FIELD(n, u16, 0xFF2) = (u16)FIELD(temp_v1, u16, 0x56);
                FIELD(n, u16, 0xFF2) = 0;
                n->unk113D[0x12] = 1;
                n->unkFCC = 1;
                n->unkFB7 = 0xFF;
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 8) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 8;
                    n->visible = 1;
                    return;
                }
            }
        } else {
        }
        break;
    case 2:
        func_0068AE50(n, (f32 *)(frame + 0x20));
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 1) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 1;
            n->visible = 1;
        }
        if (func_00634380((Npc *)n, (f32 *)(frame + 0x20)) < 20.0f) {
            n->unkFD0[2] += 1;
            if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
                n->visible = 1;
            }
        }
        break;
    case 3:
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 0) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 0;
            n->visible = 1;
        }
        n->unk1156[9] = 1;
        break;
    case 4:
        var_v1 = 3;
        if ((s8)n->unkFCC == 0) {
            goto block_33;
        }
        break;
    }
}
#endif

void func_00690A90(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_WAKE(n)
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        func_0068FEE0(n);
        break;
    }
}

extern Vec3 D_006FBB58;
extern Vec3 D_006FBB68;

#ifndef VERSION_F2
void func_00690B20(Npc *n) {
    Vec3 v = D_006FBB58;

    NPC_GOAL(n, v)
    func_0068AE50(n, n->goal);
    NPC_MODE(n, 1)
    if (!(50.0f <= func_00634380(n, n->goal))) {
        func_0068FEE0(n);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00690B20(Npc *n) {
    Vec3 v;

    FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006FBB58, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)D_006FBB58.z;
    n->goal[0] = v.x;
    n->goal[1] = v.y;
    n->goal[2] = v.z;
    func_0068AE50(n, n->goal);
    if (!(n->unkBA0 & 0x08000000)) {
        if (n->unkFB7 != 1) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 1;
        n->visible = 1;
    }
    if (!(func_00634380((Npc *)n, n->goal) >= 20.0f)) {
        func_0068FEE0(n);
    }
}
#endif

/* Out of the door, and into room 0x4C. */
void func_00690BF0(Npc *n) {
    Vec3 in = D_006FBB68;
    NpcRecord *r = &D_003614F0[n->slot];

    switch (NPC_STEP(n)) {
    case 0:
        NPC_MODE(n, 3)
        NPC_NEXT(n);
        n->unkFCC = 1;
        n->unkFF4 = 0x4000;
        break;
    case 1:
        if (NPC_DONE(n)) {
            NPC_NEXT(n);
            n->visible = 0;
        }
        break;
    case 2:
        NPC_PUT(n, in)
        NPC_NEXT(n);
        *(Vec3 *)r->pos = *(Vec3 *)n->unk38;
        r->heading = n->unk92 = -0x4370;
        r->scenario = 0x4C;
        r->unk28 = 0;
        break;
    case 3:
        break;
    }
}

/* ---- model 0xC (scenario 0x1C's demo) ---- */

void func_00692170(Npc *n);
void func_006921F0(Npc *n);
void func_00692260(Npc *n);
void func_00692230(Npc *n);
void func_00692210(Npc *n);
void func_00692220(Npc *n);
void func_00692240(Npc *n);
void func_00692250(Npc *n);
void func_006922E0(Npc *n);

NPC_KIND(func_00692080, func_00692170, func_006921F0, func_00692260, func_00692230, func_00692250, func_00692210,
         func_00692220, func_00692240)
void func_006921F0(Npc *n) {
    n->unkFCF = 2;
    n->visible = 1;
}
NPC_STATES2(func_00692260, func_00692230, func_00692250, func_00692210, func_00692220, func_00692240, func_006922E0)

static void func_00692390(Npc *n);
void func_006923B0(Npc *n);
void func_00692480(Npc *n);
void func_00692560(Npc *n);
void func_00692820(Npc *n);
void func_00692A20(Npc *n);

void func_00692170(Npc *n) {
    NPC_RESET(n)
    NPC_WAKE(n)
}

#ifndef VERSION_F2
void func_006922E0(Npc *n) {
    if (n->unk1E2 == 8) {
        switch (n->unk1150) {
        case 0:
            func_006923B0(n);
            break;
        case 1:
            func_00692480(n);
            break;
        case 2:
            func_00692560(n);
            break;
        case 3:
            func_00692820(n);
            break;
        }
    } else if (n->unk1E2 == 0xB) {
        func_00692A20(n);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006922E0(Npc *n) {
    switch (n->unk1150) {
    case 0:
        func_006923B0(n);
        break;
    case 1:
        func_00692480(n);
        break;
    case 2:
        func_00692560(n);
        break;
    case 3:
        func_00692820(n);
        break;
    }
}
#endif

static void func_00692390(Npc *n) {
    NPC_ON(n)
}

extern char D_0070C180[];       /* the demo's file */

/* Not there until event 2; then put on its spot and its scene is loaded. */
#ifndef VERSION_F2
void func_006923B0(Npc *n) {
    NPC_WAKE(n)
    if (D_0048AD90[0] & 4) {
        n->visible = 0;
        func_00551AB0(0, n);
        *(Vec3 *)n->unk38 = *(Vec3 *)n->unkABC;
        n->unk92 = n->unkAC8;
        func_001AC8B0(D_0070C180, 0xC);
        func_00692390(n);
    } else {
        n->visible = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0048FE74;
void F2_func_00703840(u8 *arg0);

void func_006923B0(Npc *n) {
    n->unkBA0 |= 0x4000;
    if (!(n->unkBA0 & 0x08000000)) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
    if (F2_D_0048FE74 & 0x400) {
        F2_func_00703840((u8 *)n);
        func_00690620(n);
    }
}
#endif

#ifndef VERSION_F2
void func_00692480(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_MODE(n, 6)
        NPC_NEXT(n);
        n->unkFCC = 1;
        n->visible = 1;
        func_0058EB70(7, 0xFFFF);
        /* fallthrough */
    case 1:
        if (NPC_DONE(n) && func_001AC9A0(0xC) >= 0) {
            func_00652B50(n, 1);
            func_00692390(n);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00692480(Npc *n) {
    n->unkBA0 |= 0x4000;
    n->unk54A &= 0xFFFE;
    n->unkBA0 |= 0x10000000;
    n->unk31[1] = 0xFF;
    n->unkFD4 = 0x65B;
    FIELD(n, s16, 0xFF2) = 0;
    n->unk113D[0x12] = 1;
    n->unkFCC = 1;
    n->unkFB7 = 0xFF;
    if (!(n->unkBA0 & 0x08000000)) {
        if (n->unkFB7 != 8) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 8;
        n->visible = 1;
    }
    n->unk544 = 2;
    F2_func_00703840((u8 *)n);
    func_00690620(n);
}
#endif

extern s16 D_006FC0E0[];        /* the scene's cuts: when, */
extern s8 D_0023B030[6];         /* what is said (-1 nothing), */
extern u8 D_0023B038[6];         /* and through which camera */

/* The scene. */
#ifdef NON_MATCHING   /* registers, delay slots */
#ifndef VERSION_F2
void func_00692560(Npc *n) {
    s16 timer;
    s8 line;

    switch (NPC_STEP(n)) {
    case 0:
        NPC_PLAY(n, 0x64A)
        n->unkFC4[0] = 0;
        n->unkFC4[1] = 0;
        n->unkFC4[2] = 0;
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        if (NPC_DONE(n)) {
            n->unkFC4[2]++;
            if (n->unkFC4[2] >= 3) {
                n->unkFD0[2] = 2;
            } else {
                n->unk92 = 0x271C;
                NPC_PLAY(n, 0x64C)
            }
        }
        break;
    case 2:
        NPC_NEXT(n);
        NPC_PLAY(n, 0x64B)
        break;
    case 3:
        if (NPC_DONE(n)) {
            func_00652B50(n, 1);
            func_00692390(n);
            return;
        }
        break;
    }
    if (n->unkFD0[3] == 0) {
        if (n->unkFC4[0] == D_006FC0E0[n->unkFC4[1]]) {
            if (n->unkFC4[0] == 0x12) {
                func_001B7A50(0xC, 0, 0);
                timer = 0xCD;
            } else if (n->unkFC4[0] == 0xE2) {
                timer = 0xB3;
            } else {
                timer = 0x59;
            }
            line = D_0023B030[n->unkFC4[1]];
            if (line >= 0) {
                func_005400E0(line, timer);
            }
            func_0058EB70(D_0023B038[n->unkFC4[1]], 0xFFFF);
            n->unkFC4[1]++;
            if (n->unkFC4[1] >= 6) {
                n->unkFD0[3] = 1;
            }
        }
        n->unkFC4[0]++;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00692560(Npc *n) {
    n->unkBA0 |= 0x4000;
    n->unk54A &= 0xFFFE;
    if ((s8)n->unkFCC == 0) {
        F2_func_00703840((u8 *)n);
        func_00690620(n);
    }
}
#endif
#endif

extern Vec3 D_006FC0F0;

/* Leaves for room 0xB. */
#ifndef VERSION_F2
void func_00692820(Npc *n) {
    Vec3 in = D_006FC0F0;
    NpcRecord *r = &D_003614F0[n->slot];

    switch (NPC_STEP(n)) {
    case 0:
        n->unk92 += 0x58E4;
        NPC_MODE(n, 3)
        NPC_NEXT(n);
        n->unkFCC = 1;
        n->unkFF4 = 0x8000;
        func_0058EBC0();
        func_00540370(3);
        /* fallthrough */
    case 1:
        if (!(D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x10000, 0x2000000))) {
            if (NPC_DONE(n)) {
                NPC_NEXT(n);
                n->visible = 0;
            }
            break;
        }
        /* fallthrough */
    case 2:
        NPC_PUT(n, in)
        NPC_NEXT(n);
        *(Vec3 *)r->pos = *(Vec3 *)n->unk38;
        r->heading = n->unk92;
        r->scenario = 0xB;
        r->unk28 = 0;
        n->unkFC4[0] = 60;
        break;
    case 3:
        if (--n->unkFC4[0] < 0) {
            NPC_NEXT(n);
        }
        break;
    case 4:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00692820(Npc *n) {
    n->unkBA0 |= 0x4000;
    if (!(n->unkBA0 & 0x08000000)) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
}
#endif

extern Vec3 D_006FC100[3];      /* its beat, */
extern u8 D_0023B048[3];         /* where it stops */
extern u16 D_0023B040[3];        /* and what it faces there */

/* To and fro on its beat. */
#ifdef NON_MATCHING   /* registers, delay slots */
void func_00692A20(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        n->unkFC4[0] = 0;
        NPC_WAKE(n)
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        n->goal[0] = D_006FC100[n->unkFC4[0]].x;
        n->goal[1] = D_006FC100[n->unkFC4[0]].y;
        n->goal[2] = D_006FC100[n->unkFC4[0]].z;
        NPC_NEXT(n);
        break;
    case 2:
        func_0068AE50(n, n->goal);
        NPC_MODE(n, 1)
        if (!(30.0f <= func_00634380(n, n->goal))) {
            if (D_0023B048[n->unkFC4[0]] != 0) {
                n->unkFC4[1] = 90;
                NPC_NEXT(n);
                n->unkFF4 = D_0023B040[n->unkFC4[0]];
                n->unkFCC = 1;
                NPC_MODE(n, 0xD)
            } else {
                if (n->unkFC4[2] == 0) {
                    n->unkFC4[0]++;
                    if (n->unkFC4[0] >= 3) {
                        n->unkFC4[2] ^= 1;
                    }
                } else {
                    n->unkFC4[0]--;
                    if (n->unkFC4[0] < 0) {
                        n->unkFC4[2] ^= 1;
                    }
                }
                n->unkFD0[2] = 1;
            }
        }
        break;
    case 3:
        if (NPC_DONE(n)) {
            NPC_NEXT(n);
            NPC_WAKE(n)
        }
        break;
    case 4:
        if (--n->unkFC4[1] < 0) {
            if (n->unkFC4[2] == 0) {
                n->unkFC4[0]++;
                if (n->unkFC4[0] >= 3) {
                    n->unkFC4[0] = 2;
                    n->unkFC4[2] ^= 1;
                }
            } else {
                n->unkFC4[0]--;
                if (n->unkFC4[0] < 0) {
                    n->unkFC4[0] = 0;
                    n->unkFC4[2] ^= 1;
                }
            }
            n->unkFD0[2] = 1;
        }
        break;
    }
}
#endif

/* ---- models 0x26, 0x79, 0x7C, 0x84: play one motion all along ---- */

void func_00692E70(Npc *n);
void func_00692EB0(Npc *n);
void func_00692F20(Npc *n);
void func_00692EF0(Npc *n);
void func_00692ED0(Npc *n);
void func_00692EE0(Npc *n);
void func_00692F00(Npc *n);
void func_00692F10(Npc *n);
void func_00692FA0(Npc *n);

NPC_KIND(func_00692D80, func_00692E70, func_00692EB0, func_00692F20, func_00692EF0, func_00692F10, func_00692ED0,
         func_00692EE0, func_00692F00)
NPC_STATES(func_00692EB0, func_00692F20, func_00692EF0, func_00692F10, func_00692ED0, func_00692EE0, func_00692F00, func_00692FA0)

void func_00693040(Npc *n);

void func_00692E70(Npc *n) {
    NPC_RESET(n)
}

void func_00692FA0(Npc *n) {
    switch (D_00306590.unk1A) {
    case 1:
        func_00693040(n);
        break;
    case 2:
        func_00693040(n);
        break;
    case 0x1C:
        func_00693040(n);
        break;
    case 0x23:
        if (n->unkBB4 == 0x84 || n->unkBB4 == 0x26) {
            func_00693040(n);
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00693040(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_PLAY(n, 0x64D)
        NPC_NEXT(n);
        break;
    case 1:
        if (D_00306590.unk1A != 1 && n->unkBB4 == 0x79 && (D_0048AD90[1] & 0x100)) {
            NPC_NEXT(n);
        }
        if (NPC_DONE(n)) {
            NPC_PLAY(n, 0x64D)
        }
        break;
    case 2:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0048AD94;

void func_00693040(Npc *n) {
    u8 temp_a3;

    temp_a3 = n->unkFD0[2];
    switch (temp_a3) {
    case 0:
        n->unkFD4 = 0x64D;
        FIELD(n, s16, 0xFF2) = 0;
        n->unk113D[0x12] = 1;
        n->unkFCC = 1;
        n->unkFB7 = 0xFF;
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 8) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 8;
            n->visible = 1;
        }
        n->unkFD0[2] += 1;
        break;
    case 1:
        if ((D_00306590.unk1A != 1) && (n->unkBB4 == 0x79) && (D_0048AD94 & 0x100)) {
            n->unkFD0[2] = temp_a3 + 1;
        }
        if ((s8)n->unkFCC == 0) {
            n->unkFD4 = 0x64D;
            FIELD(n, s16, 0xFF2) = 0;
            n->unk113D[0x12] = 1;
            n->unkFCC = 1;
            n->unkFB7 = 0xFF;
            if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 8) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 8;
                n->visible = 1;
            }
        }
    case 2:
        break;
    }
}
#endif

/* ---- model 0x67 (room 0x16) ---- */

void func_006A47F0(Npc *n);
void func_006A4890(Npc *n);
void func_006A4900(Npc *n);
void func_006A48D0(Npc *n);
void func_006A48B0(Npc *n);
void func_006A48C0(Npc *n);
void func_006A48E0(Npc *n);
void func_006A48F0(Npc *n);
void func_006A4980(Npc *n);

NPC_KIND(func_006A4700, func_006A47F0, func_006A4890, func_006A4900, func_006A48D0, func_006A48F0, func_006A48B0,
         func_006A48C0, func_006A48E0)
NPC_STATES(func_006A4890, func_006A4900, func_006A48D0, func_006A48F0, func_006A48B0, func_006A48C0, func_006A48E0, func_006A4980)

static void func_006A4A90(Npc *n);
void func_006A4AB0(Npc *n);
void func_006A4B50(Npc *n);
void func_006A4C70(Npc *n);
void func_006A4CC0(Npc *n);

void func_006A47F0(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 9;
    NPC_RESET(n)
    NPC_WAKE(n)
}

void func_006A4980(Npc *n) {
    if (n->unk1E2 == 0x16) {
        switch (n->unk1150) {
        case 0:
            func_006A4AB0(n);
            break;
        case 1:
            func_006A4B50(n);
            break;
        case 2:
            func_006A4C70(n);
            break;
        case 3:
            NPC_WAKE(n)
            break;
        }
    } else {
        NPC_WAKE(n)
    }
}

static void func_006A4A90(Npc *n) {
    NPC_ON(n)
}

/* Waits for event 121. */
void func_006A4AB0(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_WAKE(n)
        NPC_NEXT(n);
        /* fallthrough */
    case 1:
        if (D_0048AD90[3] & 0x2000000) {
            func_006A4A90(n);
        }
        break;
    }
}

extern Vec3 D_006FD8E0;

void func_006A4B50(Npc *n) {
    Vec3 v = D_006FD8E0;

    NPC_GOAL(n, v)
    func_0068AE50(n, &v.x);
    NPC_MODE(n, 1)
    if (!(20.0f <= func_00634380(n, n->goal))) {
        n->unkFF4 = 0x5780;
        n->unkFCC = 1;
        NPC_MODE(n, 0xD)
        func_006A4A90(n);
    }
}

void func_006A4C70(Npc *n) {
    if (NPC_DONE(n)) {
        func_005403E0(0x7A, 1);
        func_006A4A90(n);
        func_006A4CC0(n);
    }
}

void func_006A4CC0(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    *(Vec3 *)r->pos = *(Vec3 *)n->unk38;
    r->heading = n->unk92;
    r->scenario = n->unk1E2;
    r->unk28 = n->unk1150;
}

/* ---- model 0x65 (scenario 0x1C) ---- */

void func_006BA9C0(Npc *n);
void func_006BAA20(Npc *n);
void func_006BAA90(Npc *n);
void func_006BAA60(Npc *n);
void func_006BAA40(Npc *n);
void func_006BAA50(Npc *n);
void func_006BAA70(Npc *n);
void func_006BAA80(Npc *n);
void func_006BAB10(Npc *n);

NPC_KIND(func_006BA8D0, func_006BA9C0, func_006BAA20, func_006BAA90, func_006BAA60, func_006BAA80, func_006BAA40,
         func_006BAA50, func_006BAA70)
NPC_STATES(func_006BAA20, func_006BAA90, func_006BAA60, func_006BAA80, func_006BAA40, func_006BAA50, func_006BAA70, GAME(func_006BAB10, func_006908D0))

void func_006BAB50(Npc *n);

void func_006BA9C0(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 9;
    NPC_RESET(n)
}

void func_006BAB10(Npc *n) {
    switch (D_00306590.unk1A) {
    case GAME(0x1C, 0x1A):
        func_006BAB50(n);
        break;
    }
}

/* Plays its motion over and over until event 39. */
void func_006BAB50(Npc *n) {
    switch (NPC_STEP(n)) {
    case 0:
        NPC_PLAY(n, 0x64D)
        NPC_NEXT(n);
        break;
    case 1:
        if (D_0048AD90[1] & 0x80) {
            NPC_NEXT(n);
        }
        if (NPC_DONE(n)) {
            NPC_PLAY(n, 0x64D)
        }
        break;
    case 2:
        break;
    }
}

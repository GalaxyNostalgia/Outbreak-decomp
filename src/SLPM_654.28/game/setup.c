#include "common.h"
#ifdef VERSION_F2
#include "enemy.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void *memset(void *p, int v, __SIZE_TYPE__ n);
#endif

/* GAME.BIN: setting up a game from what the select screens chose (D_002F88B0). */

extern u8 D_002F88B0[0x30];
extern DrawObjFull D_00476DD0[8];   /* the players */
extern u32 D_0023BE14;              /* characters in the game */
extern s8 D_0023BB28;
s32 func_001AF500(void);
u16 func_001ADEF0(s32 which);

void func_005BA5A0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005BA5A0(void) {
    Options *opt = &D_00306590;
    GameState *g = &D_0048BF60;
    u8 *sel = D_002F88B0;
    DrawObjFull *o;
    s32 i;

    if (func_001AF500() == 0) {
        g->unk62 = 1;
    }
    o = D_00476DD0;
    g->unkC6 = sel[1];
    opt->unk1A = sel[3];
    for (i = 0; i < sel[4]; i++, o++) {
        o->unkB98 = sel[8 + i];
        o->costume = sel[0xC + i];
        o->unkBB4 = ((s16 *)&sel[0x10])[i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel[5]; i++, o++) {
        o->unkB98 = sel[0x18 + i];
        o->costume = sel[0x1A + i];
        o->unkBB4 = ((s16 *)&sel[0x1C])[i];
        o->isNpc = 1;
    }
    D_0023BE14 = sel[4] + sel[5];
    g->unkBF = D_0023BE14;
    g->unkBA = sel[2];
    D_0023BB28 = func_001ADEF0(3) & 3;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0034E530(s32 arg0);

void func_005BA5A0(void) {
    DrawObjFull *var_v0;
    s32 var_a2;
    s32 var_a2_2;
    u8 *temp_a1;
    u8 *temp_a3;
    u8 temp_a0;
    u8 temp_a1_2;
    u8 *temp_v1;

    u8 *temp_v1_2;

    D_0048BF60.unkC6 = 0;
    if (func_001AF500() == 0) {
        D_0048BF60.unk62 = 1;
        if (F2_func_0034E530((s32)D_002F88B0[3]) == 1) {
            D_0048BF60.unkC6 |= 4;
            D_002F88B0[5] = 0;
        }
    } else if (func_001AF500() == 1) {
        D_0048BF60.unkC6 = D_002F88B0[1];
    }
    if (D_002F88B0[0x20] != 0) {
        D_0048BF60.unkC6 |= 1;
    }
    if (D_002F88B0[0x21] != 0) {
        D_0048BF60.unkC6 |= 8;
    }
    var_v0 = D_00476DD0;
    var_a2 = 0;
    D_00306590.unk1A = (u16)D_002F88B0[3];
loop_11:
    temp_a1 = &D_002F88B0[var_a2];
    if (var_a2 < (s32)D_002F88B0[4]) {
        temp_a0 = FIELD(temp_a1, u8, 8);
        temp_v1 = D_002F88B0 + (var_a2 * 2);
        var_a2 += 1;
        var_v0->unkB98 = temp_a0;
        var_v0->costume = FIELD(temp_a1, u8, 0xC);
        var_v0->unkBB4 = (u16)FIELD(temp_v1, s16, 0x10);
        var_v0->isNpc = 0;
        var_v0 = (DrawObjFull *)((u8 *)var_v0 + 0x1100);
        goto loop_11;
    }
    var_a2_2 = 0;
loop_14:
    temp_a3 = &D_002F88B0[var_a2_2];
    if (var_a2_2 < (s32)D_002F88B0[5]) {
        temp_a1_2 = FIELD(temp_a3, u8, 0x18);
        temp_v1_2 = D_002F88B0 + (var_a2_2 * 2);
        var_a2_2 += 1;
        var_v0->unkB98 = temp_a1_2;
        var_v0->costume = FIELD(temp_a3, u8, 0x1A);
        var_v0->unkBB4 = (u16)FIELD(temp_v1_2, s16, 0x1C);
        var_v0->isNpc = 1;
        var_v0 = (DrawObjFull *)((u8 *)var_v0 + 0x1100);
        goto loop_14;
    }
    D_0023BE14 = D_002F88B0[4] + D_002F88B0[5];
    D_0048BF60.unkBF = (s8)D_0023BE14;
    D_0048BF60.unkBA = D_002F88B0[2];
    D_0023BB28 = func_001ADEF0(3) & 0xFFFF & 3;
}
#endif
#endif

extern u8 D_00718B40[0x980];
extern u8 D_0023BF78[2];
extern s32 D_00718AC0[2][0x10];

void func_00685470(void) {
    s32 i;
    s32 j;

    memset(D_00718B40, 0, sizeof(D_00718B40));
    memset(D_0023BF78, 0, sizeof(D_0023BF78));
    for (i = 0; i < 2; i++) {
        for (j = 0xF; j >= 0; j--) {
            D_00718AC0[i][j] = 0;
        }
    }
}

typedef struct {
    s16 a;
    s16 b;
} Pair16;

typedef struct {
    u8 unk0[0xE4];
    s32 unkE4[0x20];
    u8 unk164[0xA3C - 0x164];
} Work7194C0;

extern Work7194C0 D_007194C0;
extern Pair16 D_00717B20[0x3E8];
extern s32 D_0023BF74;
extern s32 D_0023BF70;

typedef struct {
    u8 unk0[0xDB0];
    s32 unkDB0;
    s32 unkDB4;
    s32 unkDB8;
    s16 unkDBC;
    s16 unkDBE;
    s8 unkDC0;
    s8 unkDC1;
    s16 unkDC2;
    s8 unkDC4;
    s8 unkDC5;
    s8 unkDC6;
    s8 unkDC7;
    u8 unkDC8[0x10E0 - 0xDC8];
} PlayerDB0;

void func_00685280(void);
#ifdef NON_MATCHING   /* first draft */
void func_00685280(void) {
    s32 i;
    u32 n;
    PlayerDB0 *p;

    memset(&D_007194C0, 0, sizeof(D_007194C0));
    func_00685470();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < D_0023BE14; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}
#endif

/* The same without clearing D_007194C0. */
void func_00685380(void);
#ifdef NON_MATCHING   /* like func_00685280 */
void func_00685380(void) {
    s32 i;
    u32 n;
    PlayerDB0 *p;

    func_00685470();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < D_0023BE14; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}
#endif

extern u8 D_0048BE24[0x40];

void func_0064EF00(void) {
    memset(D_0048BE24, 0, sizeof(D_0048BE24));
}

extern u8 D_0048AE20[0x10];
extern u8 D_0048AE30[0x10];
extern u8 D_0048AE70[0x10];
extern u8 D_0048AE50[0x10];

#ifndef VERSION_F2
void func_0064EE90(void) {
    memset(D_0048AE20, 0xFF, sizeof(D_0048AE20));
    memset(D_0048AE30, 0, sizeof(D_0048AE30));
    memset(D_0048AE70, 0, sizeof(D_0048AE70));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
    func_0064EF00();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064EE90(void) {
    memset(D_0048AE20, 0xFF, 0x10);
    memset(D_0048AE30, 0, 0x10);
    memset(D_0048AE70, 0, 0x10);
    memset(D_0048AE50, -1, 0x10);
}
#endif

extern u8 D_0048AEA4[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
void func_005BA390(void);
s32 func_001AF510(void);

#ifndef VERSION_F2
void func_005BA6D0(void) {
    func_005BA390();
    func_005BA5A0();
    func_00685280();
    D_0048BF60.unk36 = 1;
    D_0048AEA4[0] = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    func_0064EE90();
    func_001AF510();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_002F88B3[];
extern s8 F2_D_0024AF3C;

void func_005BA6D0(void) {
    s32 var_a0;

    s8 *temp_v0;

    func_005BA390();
    func_005BA5A0();
    func_00685280();
    var_a0 = 2;
    do {
        temp_v0 = &(&F2_D_0024AF3C)[var_a0];
        var_a0 -= 1;
        *temp_v0 = 0;
    } while (var_a0 >= 0);
    D_0048BF60.unk36 = 1;
    *D_0048AEA4 = 0xFF;
    func_0064EE90();
    D_00306590.unk1A = (u16) *D_002F88B3;
}
#endif

void func_001AB970(u16 scenario);
void func_001D6E30(u16 scenario);
void func_001AA600(s32 scenario);
void func_001AA640(void);
void func_001D7720(void);
void func_00688640(void);
void func_001D6FC0(void);
void func_0034B100(void);
void func_001D7090(void);
s32 func_001B6980(s32 slot);

/* Per-scenario set-up. */
void func_005BA750(void) {
    func_001AB970(D_00306590.unk1A);
    func_001D6E30(D_00306590.unk1A);
    func_001AA600(D_00306590.unk1A);
    func_001AA640();
    func_001D7720();
    func_00688640();
    func_001D6FC0();
    func_0034B100();
    if (func_001B6980(0x58) == 0) {
        func_001D7090();
    }
}

/* The scenario's enemy placements (em_set/e%03d.emd, or sgl_e%03d.emd offline): records of 0x60
   bytes for this difficulty and this game's variant (0-3), copied into D_0071A030 by room. */

typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyRec;

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

extern EnemySlot D_0071A030[0x100];
extern u8 D_00386310[0x100];
extern s8 D_007200B0[0x80];         /* each room's first slot */
extern s8 D_00720030[0x80];         /* each room's number of slots */
extern s16 D_006F5EC0[][4][8];      /* hit points by type, difficulty and index */
extern s16 D_006F4F40[][4][8];
extern u8 D_0023AFD0[];
extern char D_0070BFB0[];           /* "data/rom/scene/em_set/sgl_e%03d.emd" */
extern char D_0070BFE0[];           /* "data/rom/scene/em_set/e%03d.emd" */
extern s8 D_0048C01E[];
s32 sprintf(char *buf, const char *fmt, ...);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 unused);
s32 func_001AF4D0(void);
u8 func_00688C10(void);
void func_0064F690(u8 type, s16 id);
void func_00689DF0(EnemySlot *s);
void func_001B1DE0(void);

#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00688640(void) {
    char name[0x100];
    s32 *file;
    EnemyRec *r;
    EnemySlot *s;
    s16 i;
    s16 n;
    s8 count;
    u16 room;
    u16 slot8;
    u16 variant;
    u8 diff;
    s16 hp;

    memset(D_0071A030, 0, sizeof(D_0071A030));
    for (i = 0; i < 0x100; i++) {
        D_00386310[i] = 0xFF;
    }
    file = (s32 *)D_00306590.unk4C;
    for (i = 0; i < 0x100; i++) {
        name[i] = 0;
    }
    if (func_001AF4D0() == 1) {
        sprintf(name, D_0070BFB0, D_00306590.unk1A);
    } else {
        sprintf(name, D_0070BFE0, D_00306590.unk1A);
    }
    if (func_001CFBB0(name, file, 0x10001, 0) == 0) {
        return;
    }
    diff = 1 << D_0048BF60.unkBA;
    r = (EnemyRec *)&file[file[0] / 4];
    for (i = 0; i < 0x80; i++) {
        D_007200B0[i] = 0;
        D_00720030[i] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    slot8 = func_001ADEF0(0) & 7;
    variant = func_001ADEF0(2) & 3;
    if (func_001AF4D0() == 1) {
        variant = D_0048BF60.unkBA & 3;
    }
    for (; r->type != 0xFF; r++) {
        if (r->variant != variant || !(r->difficulties & diff)) {
            continue;
        }
        s = &D_0071A030[n];
        s->index = count;
        s->unk27 = count;
        s->type = r->type;
        s->pos[0] = (f32)r->pos[0];
        s->pos[1] = (f32)r->pos[1];
        s->pos[2] = (f32)r->pos[2];
        s->unk8 = r->unk8;
        s->unkC = r->unkC;
        s->unk3 = r->unk3;
        s->unk4 = r->unk22;
        s->unk5 = r->unk4;
        s->room = r->room;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk5;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        hp = 0x7FFF;
        if (r->hpIndex < 8) {
            if (func_00688C10()) {
                hp = D_006F5EC0[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            } else {
                hp = D_006F4F40[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            }
            s->hp = hp;
        } else {
            s->hp = 0x7FFF;
        }
        s->hpMax = hp;
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48[0] = r->unk34[0];
        s->unk48[1] = r->unk34[1];
        s->unk48[2] = r->unk34[2];
        s->unk48[3] = r->unk34[3];
        s->unk48[4] = r->unk34[4];
        s->unk48[5] = r->unk34[5];
        s->unk4E[0] = r->unk3B[0];
        s->unk4E[1] = r->unk3B[1];
        s->unk4E[2] = r->unk3B[2];
        s->unk4E[3] = r->unk3B[3];
        s->unk4E[4] = r->unk3B[4];
        s->unk4E[5] = r->unk3B[5];
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57[0] = r->unk45[0];
        s->unk57[1] = r->unk45[1];
        s->unk57[2] = r->unk45[2];
        if (s->unk57[0] != 0) {
            s->unk57[0] += 0x31;
        }
        if (s->unk57[1] != 0) {
            s->unk57[1] += 0x31;
        }
        if (s->unk57[2] != 0) {
            s->unk57[2] += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->difficulties;
        s->unk5C = D_0023AFD0[r->unk4A];
        s->unk5D = r->unk4B;
        if (r->room != room) {
            room = r->room;
            D_007200B0[room] = n;
        }
        s->index = n;
        if (s->unk26 != 0) {
            func_0064F690(2, n);
        }
        n++;
        count++;
        D_00720030[room]++;
        s->unk42 = slot8;
        slot8 = (slot8 + 1) & 7;
        if (s->unk26 != 0) {
            func_00689DF0(s);
        }
    }
    D_0048C01E[0] = n;
    func_001B1DE0();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00697B70(s32 arg0);

void func_00688640(void) {
    u8 frame[0x190];
    EnemySet *temp_s6_2;
    s32 var_v0_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v1_3;
    s32 var_a0_2;
    s32 var_s2;
    s32 var_v0;
    s64 temp_a0;
    s64 temp_a2;
    s64 temp_v1;
    s64 temp_v1_2;
    s64 var_a0;
    s64 var_a1;
    s64 var_a2;
    s64 var_a2_2;
    s64 var_s0;
    s64 var_v0_2;
    s8 *temp_a0_2;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_4;
    s32 var_s3;
    s32 var_s4;
    u8 *var_s5;

    memset(D_0071A030, 0, 0x6000U);
    var_a2 = 0;
    do {
        temp_v1 = (s16)(var_a2);
        var_a2 = (s16)((var_a2 + 1));
        D_00386310[temp_v1] = 0xFF;
    } while (var_a2 < 0x100);
    var_a0 = 0;
    temp_s5 = D_00306590.unk4C;
    do {
        temp_v1_2 = (s16)(var_a0);
        var_a0 = (s16)((var_a0 + 1));
        FIELD((temp_v1_2 + (s32)frame), s8, 0x90) = 0;
    } while (var_a0 < 0x100);
    if (func_001AF4D0() == 1) {
        sprintf((char *)(frame + 0x90), D_0070BFB0, D_00306590.unk1A);
    } else {
        sprintf((char *)(frame + 0x90), D_0070BFE0, D_00306590.unk1A);
    }
    if (func_001CFBB0((const char *)(frame + 0x90), (u8 *) temp_s5, 0x10001, 0) != 0) {
        temp_v1_3 = FIELD(temp_s5, s32, 0);
        temp_s6 = (1 << D_0048BF60.unkBA) & 0xFF;
        var_v0 = temp_v1_3 >> 2;
        if (temp_v1_3 < 0) {
            var_v0 = (s32) (temp_v1_3 + 3) >> 2;
        }
        var_a1 = 0;
        var_s5 = (u8 *)(temp_s5 + (var_v0 * 4));
        var_a2_2 = (s64)0 << 0x30;
        do {
            temp_a2 = var_a2_2 >> 0x30;
            var_a1 = (s16)((var_a1 + 1));
            D_007200B0[temp_a2] = 0;
            D_00720030[temp_a2] = 0;
            var_a2_2 = (s64)var_a1 << 0x30;
        } while (var_a1 < 0x80);
        var_s0 = 0;
        var_s4 = 0;
        var_s2 = 0xFF;
        var_s3 = func_001ADEF0(0) & 0xFFFF & 7;
        temp_s1 = func_001ADEF0(2) & 0xFFFF & 3;
        var_a0_2 = temp_s1;
        if (func_001AF4D0() == 1) {
            var_a0_2 = D_0048BF60.unkBA & 3;
        }
        temp_s1_2 = F2_func_00697B70(var_a0_2) & 0xFFFF;
        while (FIELD(var_s5, u8, 2) != 0xFF) {
            if (!(FIELD(var_s5, u8, 0x1E) & temp_s1_2)) {
                var_s5 = (u8 *)((u8 *)var_s5 + 0x60);
            } else if (!(FIELD(var_s5, u8, 0x49) & (temp_s6 & 0xFF))) {
                var_s5 = (u8 *)((u8 *)var_s5 + 0x60);
            } else {
                var_v0_2 = 0;
                temp_s6_2 = (EnemySet *)&D_0071A030[(s16)(var_s0)];
                temp_s6_2->index = var_s4;
                temp_s6_2->unk27[0] = var_s4;
                temp_s6_2->type = FIELD(var_s5, u8, 2);
                temp_s6_2->pos[0] = (s32) (f32) FIELD(var_s5, s32, 0x10);
                temp_s6_2->pos[1] = (s32) (f32) FIELD(var_s5, s32, 0x14);
                temp_s6_2->pos[2] = (s32) (f32) FIELD(var_s5, s32, 0x18);
                temp_s6_2->rot[0] = FIELD(var_s5, s32, 8);
                temp_s6_2->rot[1] = FIELD(var_s5, s32, 0xC);
                temp_s6_2->variant = FIELD(var_s5, u8, 3);
                temp_s6_2->flag = FIELD(var_s5, u8, 0x22);
                temp_s6_2->unk5 = FIELD(var_s5, u8, 4);
                temp_s6_2->room = FIELD(var_s5, u8, 0x1C);
                temp_s6_2->unk29 = FIELD(var_s5, u8, 0x1F);
                temp_s6_2->unk2A = FIELD(var_s5, u8, 0x20);
                temp_s6_2->unk2B = FIELD(var_s5, u8, 5);
                temp_s6_2->unk3A = (u8) FIELD(var_s5, s8, 0x21);
                temp_s6_2->unk2D = FIELD(var_s5, u8, 0x23);
                temp_s6_2->unk41 = FIELD(var_s5, u8, 0x24);
                temp_s6_2->unk43 = FIELD(var_s5, u8, 0x25);
                temp_s6_2->unk44 = FIELD(var_s5, u8, 0x26);
                temp_s6_2->unk45 = 0;
                do {
                    temp_a0 = (s16)(var_v0_2);
                    temp_a1 = FIELD(((u8 *)var_s5 + temp_a0), u8, 0x27);
                    var_v0_2 = (s16)((var_v0_2 + 1));
                    temp_s6_2->unk2F[temp_a0] = temp_a1;
                } while (var_v0_2 < 0xA);
                var_v0_3 = 0x7FFF;
                if ((s32) FIELD(var_s5, u8, 0x33) < 8) {
                    if (func_00688C10() & 0xFF) {
                        var_v0_3 = D_006F5EC0[temp_s6_2->type][D_0048BF60.unkBA & 3][FIELD(var_s5, u8, 0x33)];
                        temp_s6_2->hp = var_v0_3;
                    } else {
                        var_v0_3 = D_006F4F40[temp_s6_2->type][D_0048BF60.unkBA & 3][FIELD(var_s5, u8, 0x33)];
                        temp_s6_2->hp = var_v0_3;
                    }
                } else {
                    temp_s6_2->hp = 0x7FFF;
                }
                temp_s6_2->maxHp = var_v0_3;
                temp_s6_2->wait = (s16) FIELD(var_s5, u8, 0x44);
                temp_s6_2->unk20 = FIELD(var_s5, u8, 0x3A);
                temp_s6_2->always = FIELD(var_s5, u8, 0x1D);
                temp_s6_2->unk46 = FIELD(var_s5, u8, 0x31);
                temp_s6_2->unk47 = FIELD(var_s5, u8, 0x32);
                temp_s6_2->unk48 = FIELD(var_s5, u8, 0x34);
                temp_s6_2->unk49 = FIELD(var_s5, u8, 0x35);
                temp_s6_2->unk4A = FIELD(var_s5, u8, 0x36);
                temp_s6_2->unk4B = FIELD(var_s5, u8, 0x37);
                temp_s6_2->unk4C = FIELD(var_s5, u8, 0x38);
                temp_s6_2->unk4D = FIELD(var_s5, u8, 0x39);
                temp_s6_2->unk4E = FIELD(var_s5, u8, 0x3B);
                temp_s6_2->unk4F = FIELD(var_s5, u8, 0x3C);
                temp_s6_2->unk50 = FIELD(var_s5, u8, 0x3D);
                temp_s6_2->unk51 = FIELD(var_s5, u8, 0x3E);
                temp_s6_2->unk52 = FIELD(var_s5, u8, 0x3F);
                temp_s6_2->unk53 = FIELD(var_s5, u8, 0x40);
                temp_s6_2->unk55 = FIELD(var_s5, u8, 0x42);
                temp_s6_2->unk56 = FIELD(var_s5, u8, 0x43);
                temp_s6_2->scale[0] = FIELD(var_s5, u8, 0x45);
                temp_s6_2->scale[1] = FIELD(var_s5, u8, 0x46);
                temp_s6_2->scale[2] = FIELD(var_s5, u8, 0x47);
                temp_v0 = temp_s6_2->scale[0];
                if (temp_v0 != 0) {
                    temp_s6_2->scale[0] = temp_v0 + 0x31;
                }
                temp_v0_2 = temp_s6_2->scale[1];
                if (temp_v0_2 != 0) {
                    temp_s6_2->scale[1] = temp_v0_2 + 0x31;
                }
                temp_v0_3 = temp_s6_2->scale[2];
                if (temp_v0_3 != 0) {
                    temp_s6_2->scale[2] = temp_v0_3 + 0x31;
                }
                temp_s6_2->unk5A = FIELD(var_s5, u8, 0x48);
                temp_s6_2->unk5B[0] = FIELD(var_s5, u8, 0x49);
                temp_s6_2->unk5B[1] = D_0023AFD0[FIELD(var_s5, u8, 0x4A)];
                temp_s6_2->unk5B[2] = FIELD(var_s5, u8, 0x4B);
                temp_s6_2->unk5B[3] = FIELD(var_s5, u8, 0x4D);
                temp_v1_4 = FIELD(var_s5, u8, 0x1C);
                if (temp_v1_4 != (var_s2 & 0xFFFF)) {
                    var_s2 = temp_v1_4 & 0xFFFF;
                    D_007200B0[var_s2] = (s8) var_s0;
                }
                temp_s6_2->index = (u8) var_s0;
                if (temp_s6_2->always != 0) {
                    func_0064F690(2U, (s16) ((s16)(var_s0)));
                }
                if ((temp_s6_2->type == 0x12) && (temp_s6_2->variant == 1)) {
                    temp_s6_2->unk20 = temp_s6_2->unk2F[0] + 1;
                }
                var_s5 = (u8 *)((u8 *)var_s5 + 0x60);
                temp_a0_2 = &D_00720030[var_s2 & 0xFFFF];
                var_s0 = (s16)((var_s0 + 1));
                var_s4 = ((s16)((var_s4 + 1)));
                *temp_a0_2 = (u8) *temp_a0_2 + 1;
                temp_s6_2->unk42 = var_s3;
                var_s3 = (var_s3 + 1) & 0xFFFF & 7;
                if (temp_s6_2->always != 0) {
                    func_00689DF0((EnemySlot *)temp_s6_2);
                }
            }
        }
        D_0048BF60.unkBE = (u8) var_s0;
        func_001B1DE0();
    }
}
#endif
#endif

/* Which loaded enemy model set (2) holds a type, and its index per room. */
extern u16 D_0048B9B0[2];
extern u16 D_0048B7B0[2][0x80];

u16 func_00577730(s8 type, s16 room);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
u16 func_00577730(s8 type, s16 room) {
    s8 i;

    for (i = 0; i < GAME(2, 3); i++) {
        if (type == D_0048B9B0[i]) {
            return D_0048B7B0[i][room];
        }
    }
    return 0xFFFF;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00490910[];

u16 func_00577730(s8 type, s16 room) {
    s64 temp_a0;
    s64 var_a3;

    var_a3 = 0;
loop_4:
    temp_a0 = (s8)(var_a3);
    if (temp_a0 >= 3) {
        return 0xFFFFU;
    }
    if (((s8)(type)) == D_0048AC10.type[temp_a0]) {
        return FIELD(((((s16)(room)) * 2) + (F2_D_00490910 + (temp_a0 << 8))), u16, 0);
    }
    var_a3 = (s8)((var_a3 + 1));
    goto loop_4;
}
#endif
#endif

extern s8 **D_006FD570[];           /* by scenario: by model index: by unk5D: rooms (-1 ends) */

s8 *func_006A1ED0(EnemySlot *s) {
    u16 m = func_00577730((s8)s->type, s->room);
    s8 **t;
    s8 *list;

    if (m == 0xFFFF) {
        return NULL;
    }
    t = (s8 **)D_006FD570[D_00306590.unk1A][m];
    if (t == NULL) {
        return NULL;
    }
    list = t[s->unk5D];
    if (list == NULL) {
        return NULL;
    }
    if (list[0] < 0) {
        return NULL;
    }
    return list;
}

s8 func_006A1F80(s8 room, s8 *list);
#ifdef NON_MATCHING   /* first draft */
s8 func_006A1F80(s8 room, s8 *list) {
    s8 i;

    for (i = 0; list[i] >= 0; i++) {
        if (room == list[i]) {
            return i;
        }
    }
    return -1;
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_00689DF0(EnemySlot *s) {
    s8 *list;
    s8 r = -1;

    list = func_006A1ED0(s);
    if (list != NULL) {
        r = func_006A1F80(s->room, list);
        if (r < 0) {
            r = -1;
        }
    }
    s->unk40 = r;
}
#endif

/* The room's items, then (offline, with the start option's bit 0) the ones left alone get
   unk24 = 1. */
#include "item.h"
void func_00561640(void);
void func_00561970(u16 room);
void func_00561B60(u16 room);
void func_00561CE0(u16 room);
void func_00562100(void);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_001AF4D0(void);

#ifndef VERSION_F2
void func_00561870(void) {
    u16 room = D_00306590.unk1A;
    s32 i;
    ItemSlot *e;

    func_00561640();
    if (func_001AF4D0() == 1) {
        func_00561B60(room);
    } else {
        func_00561970(room);
    }
    func_00561CE0(room);
    if (func_001AF4D0() == 1 && (D_0048BF60.unkC6 & 1)) {
        for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
            if (e->active != 0 && e->unk6 != 0x20 && func_00583EA0(i, 1) != 0
                && func_00583EA0(i, 0x6000) != 0 && e->unk24 <= 0) {
                e->unk24 = 1;
            }
        }
    }
    func_00562100();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00561870(void) {
    ItemSlot *var_s0;
    s32 var_s1;
    s32 temp_s0;

    temp_s0 = D_00306590.unk1A;
    func_00561640();
    if (func_001AF4D0() == 1) {
        func_00561B60(temp_s0);
    } else {
        func_00561970(temp_s0);
    }
    func_00561CE0(temp_s0);
    if (D_0048BF60.unkC6 & 1) {
        var_s1 = 0;
        var_s0 = D_003967D0;
        do {
            if ((var_s0->active != 0) && (var_s0->unk6 != 0x20) && (func_00583EA0(var_s1 & 0xFF, 1) != 0) && (func_00583EA0(var_s1 & 0xFF, 0x6000) != 0) && (var_s0->unk24 <= 0)) {
                var_s0->unk24 = 1;
            }
            var_s1 += 1;
            var_s0 = (ItemSlot *)((u8 *)var_s0 + 0x3C);
        } while (var_s1 < 0x100);
    }
    func_00562100();
}
#endif

/* Ten message strings (D_006D5F20's ids) copied out, at most 38 characters each. */
extern u16 D_006D5F20[10];
extern char *D_0070E280[10];
extern char D_0070E2B0[10][0x28];
char *func_001C0020(s32 id);
u32 strlen(const char *s);

void func_00574B40(void) {
    s32 n;
    s32 i;
    char *src;
    s32 j;
    char *dst;

    for (i = 0; i < GAME(10, 11); i++) {
        src = func_001C0020(D_006D5F20[i]);
        n = strlen(src);
        if (n >= 0x27) {
            n = 0x26;
        }
        dst = D_0070E2B0[i];
        D_0070E280[i] = dst;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* The room's doors (door%03d.dat). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

extern DoorData D_00720990;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 unused);
s32 func_001A96E0(const char *name, void *buf);

void func_006AB120(void);
#ifdef NON_MATCHING   /* the d->buf load is scheduled before the branch join */
#ifndef VERSION_F2
void func_006AB120(void) {
    char name[0x100];
    DoorData *d;
    u8 *buf;

    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    d = &D_00720990;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA80, D_00306590.unk1A);
        d->size = func_001CFBB0(name, D_00720990.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, D_00306590.unk1A);
        d->size = func_001A96E0(name, D_00720990.buf);
    }
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0023BFB4;
extern void *D_0023BFB8;
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern s32 D_0030664C[];
extern s32 F2_D_0024B240;
extern char F2_D_00755000[];
extern u8 F2_D_00755030[];
extern u8 F2_D_0076A6A0[];
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern u8 F2_D_0076A6E0[];
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
s32 F2_func_006B53D0(void);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);

void func_006AB120(void) {
    u8 frame[0x140];
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_v1;
    u8 *var_s1;
    u8 *var_s2;
    u8 *temp_s0;
    u8 *var_a2;

    u8 *var_a2_2;

    D_0048BF60.unkAC = 2;
    D_0048BF60.unkAD = 1;
    D_0048BF60.unkAE = 1;
    memset(F2_D_0076A6E0, 0, 0x3C);
    temp_s0 = (u8 *)(D_00306590.unk4C + 0xA0000);
    temp_v0 = func_001CFBB0((const char *)F2_D_00755000, temp_s0, 1, 0);
    if (temp_v0 != 0) {
        var_s2 = F2_D_0076A6E0;
        var_s1 = F2_D_0076A6A0;
        var_a2 = temp_s0 + 8;
        var_a0 = 0;
        while (var_a0 < FIELD(D_00306590.unk4C, s32, 0xA0004)) {
            var_a0 += 1;
            FIELD(var_s2, u8 *, 0) = (u8 *) ((u8 *)temp_s0 + FIELD(var_a2, s32, 0));
            var_s2 += 4;
            FIELD(var_s1, s32, 0) = (s32)FIELD(var_a2, s32, 4);
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
            var_s1 += 4;
        }
    }
    temp_s0_2 = (s32)((u8 *)temp_s0 + temp_v0 + 0x3F) & ~0x3F;
    sprintf((char *)(frame + 0x40), (const char *)F2_D_00755030, D_00306590.unk1A);
    temp_v0_2 = func_001CFBB0((const char *)(frame + 0x40), (u8 *) temp_s0_2, 0x10001, 0);
    var_v1 = temp_s0_2 + temp_v0_2;
    if (temp_v0_2 != 0) {
        var_a2_2 = (u8 *)(temp_s0_2 + 8);
        var_a0_2 = 0;
        while (var_a0_2 < FIELD(temp_s0_2, s32, 4)) {
            var_a0_2 += 1;
            FIELD(var_s2, s32, 0) = (s32)(temp_s0_2 + FIELD(var_a2_2, s32, 0));
            var_s2 += 4;
            FIELD(var_s1, s32, 0) = (s32)FIELD(var_a2_2, s32, 4);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_s1 += 4;
        }
        var_v1 = temp_s0_2 + temp_v0_2;
    }
    temp_v0_3 = (var_v1 + 0x3F) & ~0x3F;
    F2_D_0076A708 = temp_v0_3;
    F2_D_0076A718 = temp_v0_3;
    F2_D_0076A70C = F2_D_0076A718;
    F2_D_0076A718 = F2_func_006B53D0();
    F2_D_0076A710 = F2_D_0076A718;
    F2_D_0076A718 = F2_func_006B5440();
    F2_D_0076A714 = F2_D_0076A718;
    temp_v0_4 = F2_func_006B5E40((u8 *) D_0023BFB8);
    D_0023BFC0 = NULL;
    F2_D_0076A718 = temp_v0_4;
    D_0023BFC4 = NULL;
    F2_D_0024B240 = 0;
    D_0023BFB4 = 0;
    if (F2_D_0076A6B0 != 0) {
        D_0023BFC0 = (u8 *) F2_D_0076A6F0;
    }
    if (F2_D_0076A6B4 != 0) {
        D_0023BFC4 = (u8 *) F2_D_0076A6F4;
    }
    if (FIELD(F2_D_0076A6A0, s32, 0) != 0) {
        F2_D_0024B240 = FIELD(F2_D_0076A6E0, s32, 0);
    }
    if (F2_D_0076A6B8 != 0) {
        D_0023BFB4 = F2_D_0076A6F8;
    }
    D_0048BF60.unkAC = 0;
    D_0048BF60.unkAD = 0;
    *D_0030664C = F2_D_0024B240;
}
#endif
#endif

extern u32 D_0048BBC0[];
void func_0064F710(u8 type, s32 id);

/* Script op: enemy group args[0] off (its bit in D_0048BBC0 cleared; the marks of its enemies
   gone). */
s32 func_006623C0(u32 *args) {
    EnemySlot *s = D_0071A030;
    u32 n = args[0];
    s32 i;

    D_0048BBC0[n >> 5] &= ~(1 << (n & 0x1F));
    for (i = 0; i < 0x100; i++, s++) {
        if (s->unk26 != 0 && s->unk4 == n) {
            func_0064F710(2, i);
        }
    }
    return 0;
}

void func_0064F390(u8 i, s8 v, u8 group);

/* The enemy of group (its number sub in it): unk2E = v, told on. */
void func_00578AA0(u8 group, u8 sub, s8 v);
#ifdef NON_MATCHING   /* first draft */
void func_00578AA0(u8 group, u8 sub, s8 v) {
    EnemySlot *s = D_0071A030;
    s16 i;

    for (i = 0; i < D_0048BF60.unkBE; i++, s++) {
        if (s->unk4 == group && s->unk2D == sub) {
            s->unk2E = v;
            func_0064F390(i, v, group);
            return;
        }
    }
}
#endif

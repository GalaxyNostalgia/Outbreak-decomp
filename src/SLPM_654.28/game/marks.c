#include "common.h"
#include "game.h"
#include "object.h"

/* GAME.BIN: a table of 64 marks, each a (type, id) pair (e.g. type 2: an enemy slot). */

typedef struct {
    u8 used;            /* 0x00 */
    u8 type;            /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    s16 id;             /* 0x04 */
    u8 state;           /* 0x06 */
    u8 unk7;            /* 0x07 */
    s8 unk8;            /* 0x08 */
    u8 unk9[0x10 - 9];
    u16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18[4];
} Mark;                 /* 0x1C */

extern Mark D_0070F9F8[0x40];

static s32 func_0064F620(u8 type, s16 id) {
    s32 i;
    Mark *m = D_0070F9F8;

    for (i = 0; i < 0x40; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id) {
            return 1;
        }
    }
    return 0;
}

extern u8 D_0048BF7D[];         /* our player number */

/* Whether (type, id) is marked by us (unk3: the player + 1). */
s32 func_0064FD50(s32 type, s32 id) {
    Mark *m;
    s32 i;

    for (m = D_0070F9F8, i = 0; i < 0x40; i++, m++) {
        if (m->used == 1 && m->type == type && m->id == id && m->unk3 == D_0048BF7D[0] + 1) {
            return 1;
        }
    }
    return 0;
}

/* The mark of (type, id) goes. */
void func_0064F710(u8 type, s16 id) {
    s32 i;
    s32 found = 0;
    Mark *m;

    for (i = 0, m = D_0070F9F8; i < 0x40; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id) {
            found = 1;
            break;
        }
    }
    if (found) {
        m->used = 0;
        m->type = 0;
        m->id = 0;
        m->unk16 = 0;
        m->unk14 = 0;
        m->unk12 = 0;
        m->unk10 = 0;
    }
}

void func_0064F690(u8 type, s16 id) {
    Mark *m;
    s32 i;

    if (func_0064F620(type, id) != 0) {
        return;
    }
    for (i = 0, m = D_0070F9F8; i < 0x40; i++, m++) {
        if (m->used == 0) {
            m->used = 1;
            m->type = type;
            m->id = id;
            m->unk16 = 0;
            m->unk14 = 0;
            m->unk12 = 0;
            m->unk10 = 0;
            m->unk3 = 0xFF;
            return;
        }
    }
}

/* Who holds each of 8 shared things (online: told to the others). */

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    u8 data[0x6C];
} NetMsg;

extern u8 D_0048AE20[0x10];         /* holder, 0xFF none */
extern s16 D_0048AE30[8];
extern s16 D_0048AE70[8];
s32 func_001AF510(void);
s32 func_001AF4D0(void);
void func_001AF000(s32 to, NetMsg *m, s32 kind, s32 a3);

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 i;
    s8 take;
    s16 count;
} LockMsg;

void func_0064E600(s32 i, s32 take, s16 value);
#ifdef NON_MATCHING   /* the message's stack slot and store order differ */
#ifndef VERSION_F2
void func_0064E600(s32 i, s32 take, s16 value) {
    LockMsg m;

    if (func_001AF510() == 1 && func_001AF4D0() == 0) {
        if (take != 0) {
            if (D_0048AE20[i] != 0xFF && D_0048AE20[i] != D_0048BF60.unk1D) {
                D_0048AE30[i] = 0;
                return;
            }
            D_0048AE30[i] = value;
            D_0048AE70[i]++;
        } else {
            D_0048AE30[i] = value;
        }
        m.i = i;
        m.type = 2;
        m.take = take;
        m.len = 8;
        m.unk3 = 3;
        m.count = D_0048AE70[i];
        func_001AF000(5, (NetMsg *)&m, 1, 4);
        return;
    }
    if (take != 0) {
        if (D_0048AE20[i] != 0xFF && D_0048AE20[i] != D_0048BF60.unk1D) {
            D_0048AE30[i] = 0;
            return;
        }
        D_0048AE20[i] = D_0048BF60.unk1D;
        return;
    }
    D_0048AE20[i] = 0xFF;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064E600(s32 i, s32 take, s16 value) {
    u8 frame[0x70];
    s32 var_a0;
    u8 temp_a0;
    u8 temp_a0_2;

    u8 var_v1;

    if ((func_001AF510() == 1) && (func_001AF4D0() == 0)) {
        if (take != 0) {
            temp_a0 = D_0048AE20[i];
            if ((temp_a0 != 0xFF) && (temp_a0 != D_0048BF60.unk1D)) {
                D_0048AE30[i] = 0;
                return;
            }
            var_a0 = i * 2;
            D_0048AE30[i] = value;
            *(&D_0048AE70[i]) += 1;
            FIELD(frame, s8, 0x44) = (s8)i;
            FIELD(frame, s8, 0x40) = 2;
            FIELD(frame, s8, 0x45) = (s8)take;
            FIELD(frame, s8, 0x41) = 8;
            FIELD(frame, s8, 0x43) = 3;
            FIELD(frame, s16, 0x46) = FIELD(((u8 *)D_0048AE70 + var_a0), s16, 0);
            func_001AF000(5, (NetMsg *)(frame + 0x40), 1, 4);
            return;
        }
        var_a0 = i * 2;
        D_0048AE30[i] = value;
        FIELD(frame, s8, 0x44) = (s8)i;
        FIELD(frame, s8, 0x40) = 2;
        FIELD(frame, s8, 0x45) = (s8)take;
        FIELD(frame, s8, 0x41) = 8;
        FIELD(frame, s8, 0x43) = 3;
        FIELD(frame, s16, 0x46) = FIELD(((u8 *)D_0048AE70 + var_a0), s16, 0);
        func_001AF000(5, (NetMsg *)(frame + 0x40), 1, 4);
        return;
    }
    if (take != 0) {
        temp_a0_2 = D_0048AE20[i];
        if ((temp_a0_2 != 0xFF) && (temp_a0_2 != D_0048BF60.unk1D)) {
            D_0048AE30[i] = 0;
            return;
        }
        var_v1 = D_0048BF60.unk1D;
        goto block_15;
    }
    var_v1 = 0xFF;
    if (D_0048AE20[i] == D_0048BF60.unk1D) {
block_15:
        D_0048AE20[i] = var_v1;
    }
}
#endif
#endif

typedef struct {
    u8 unk0[0x180];
    u32 unk180;             /* 0x180: (room 1: 0x1000 / 0x2000) */
    u32 unk184;             /* 0x184: (room 1: per route room) */
    u8 unk188[0x210 - 0x188];
    u8 owner[0x10];         /* 0x210 */
    s16 timer[0x10];        /* 0x220 */
    s16 unk240[0x10];       /* 0x240 */
    u8 unk260[0x3A4 - 0x260];
    u16 rooms[0x40][6];     /* 0x3A4: per room, [0] its switches done (D_0048AFB4) */
} SceneData210;

extern SceneData210 D_0048AC10;

void func_0064EE00(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        if (D_0048AC10.owner[i] != D_0048BF60.unk1D && D_0048AC10.timer[i] != 0) {
            D_0048AC10.timer[i]--;
            if (D_0048AC10.timer[i] == 0) {
                func_0064E600(i, 0, 0);
            }
        }
    }
}

typedef struct {
    u8 type;
    u8 len;
    s8 idx;
    u8 unk3;
    s8 a;
    s8 b;
    s8 c;
    u8 pad;
    s16 d;
} OwnerMsg;

void func_0064E940(s8 a, s8 b, s8 c, s16 d);
#ifdef NON_MATCHING   /* first draft */
/* Online: tells the others about a thing's holder. */
void func_0064E940(s8 a, s8 b, s8 c, s16 d) {
    OwnerMsg m;

    if (func_001AF510() == 0) {
        return;
    }
    if (func_001AF4D0() == 1) {
        return;
    }
    m.len = 0xA;
    m.type = 3;
    m.unk3 = 3;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    func_001AF000(7, (NetMsg *)&m, 0, 4);
}
#endif

typedef struct {
    u8 unk0[0x1214];
    u8 unk1214[4];
    u8 unk1218[4];
    u16 unk121C[4];
} SceneData1214;

extern u32 D_0023BE14;              /* players */
s32 func_001AF110(s32 i);
void func_0064BFC0(s32 id, u8 on, s32 player);

void func_0064EB50(void);
#ifdef NON_MATCHING   /* first draft */
/* Online: drops what players who left were holding. */
void func_0064EB50(void) {
    s32 i;
    s32 j;
    SceneData1214 *d;

    if (func_001AF4D0() == 1) {
        return;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (func_001AF110(i) != 0) {
            continue;
        }
        d = (SceneData1214 *)((u8 *)&D_0048AC10 + i * 0x10);
        for (j = 0; j < 4; j++) {
            if (d->unk1214[j] != 0) {
                func_0064BFC0(d->unk121C[j], d->unk1218[j], 0);
                d->unk1214[j] = 0;
                d->unk1218[j] = 0;
                d->unk121C[j] = 0;
            }
        }
    }
}
#endif

s32 func_001AF0A0(void);
u8 func_00634640(DrawObjFull *o, s32 a);
extern DrawObjFull D_00476DD0[8];

void func_0064E9F0(void);
#ifdef NON_MATCHING   /* first draft */
/* Things whose holder is gone (dead offline, out of the session online) are let go. */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0064E9F0(void) {
    s32 i;

    if (func_001AF510() == 0) {
        return;
    }
    func_0064EB50();
    if (func_001AF0A0() == 0) {
        return;
    }
    if (func_001AF4D0() == 1) {
        for (i = 0; i < 0x10; i++) {
            if (D_0048AC10.owner[i] != 0xFF && func_00634640(&D_00476DD0[D_0048AC10.owner[i]], 0) != 0) {
                D_0048AC10.owner[i] = 0xFF;
                D_0048AC10.unk240[i] = -1;
                func_0064E940(D_0048AC10.owner[i], 0xFF, 0, -1);
            }
        }
        return;
    }
    for (i = 0; i < 0x10; i++) {
        if (D_0048AC10.owner[i] != 0xFF && func_001AF110(D_0048AC10.owner[i]) == 0) {
            D_0048AC10.owner[i] = 0xFF;
            D_0048AC10.unk240[i] = -1;
            func_0064E940(D_0048AC10.owner[i], 0xFF, 0, -1);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064E9F0(void) {
    s8 var_s0;
    s8 var_s1;
    u8 *temp_a0;
    u8 *temp_a0_3;
    u8 temp_a0_2;

    u8 temp_a0_4;

    if ((func_001AF510() != 0) && (func_001AF0A0() != 0)) {
        var_s0 = 0;
        if (func_001AF4D0() == 1) {
            var_s1 = 0;
            do {
                temp_a0 = &D_0048AC10.unk0[var_s1];
                temp_a0_2 = FIELD(temp_a0, u8, 0x210);
                if ((temp_a0_2 != 0xFF) && (func_00634640(&D_00476DD0[temp_a0_2], 0) != 0)) {
                    FIELD(temp_a0, u8, 0x210) = 0xFF;
                    FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s1 * 2)), s16, 0x240) = -1;
                    func_0064E940(var_s1, -1, 0, -1);
                }
                var_s1 += 1;
            } while (var_s1 < 0x10);
            return;
        }
        do {
            temp_a0_3 = &D_0048AC10.unk0[var_s0];
            temp_a0_4 = FIELD(temp_a0_3, u8, 0x210);
            if ((temp_a0_4 != 0xFF) && (func_001AF110((s32)temp_a0_4) == 0)) {
                FIELD(temp_a0_3, u8, 0x210) = 0xFF;
                FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s0 * 2)), s16, 0x240) = -1;
                func_0064E940(var_s0, -1, 0, -1);
            }
            var_s0 += 1;
        } while (var_s0 < 0x10);
    }
}
#endif
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064E9F0(void) {
    s8 var_s0;
    s8 var_s1;
    u8 *temp_a0;
    u8 *temp_a0_3;
    u8 temp_a0_2;

    u8 temp_a0_4;

    if ((func_001AF510() != 0) && (func_001AF0A0() != 0)) {
        var_s0 = 0;
        if (func_001AF4D0() == 1) {
            var_s1 = 0;
            do {
                temp_a0 = &D_0048AC10.unk0[var_s1];
                temp_a0_2 = FIELD(temp_a0, u8, 0x210);
                if ((temp_a0_2 != 0xFF) && (func_00634640(&D_00476DD0[temp_a0_2], 0) != 0)) {
                    FIELD(temp_a0, u8, 0x210) = 0xFF;
                    FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s1 * 2)), s16, 0x240) = -1;
                    func_0064E940(var_s1, -1, 0, -1);
                }
                var_s1 += 1;
            } while (var_s1 < 0x10);
            return;
        }
        do {
            temp_a0_3 = &D_0048AC10.unk0[var_s0];
            temp_a0_4 = FIELD(temp_a0_3, u8, 0x210);
            if ((temp_a0_4 != 0xFF) && (func_001AF110((s32)temp_a0_4) == 0)) {
                FIELD(temp_a0_3, u8, 0x210) = 0xFF;
                FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s0 * 2)), s16, 0x240) = -1;
                func_0064E940(var_s0, -1, 0, -1);
            }
            var_s0 += 1;
        } while (var_s0 < 0x10);
    }
}
#endif
#endif

extern u8 D_0048BFF8[4];        /* our effects as last seen */
extern u8 D_0048BFFC[4];
extern DrawObjFull D_00476DD0[];
void func_0064C620(DrawObjFull *p, s32 what);
void func_00107B50(void *dst, const void *src, s32 n);

/* Once a frame: tells (func_0064C620) when our character's effects change. */
void func_0064FE20(void);
#ifdef NON_MATCHING   /* first draft */
void func_0064FE20(void) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];
    u8 *a;
    u8 *b;
    s32 i;

    if (p->active == 0) {
        return;
    }
    for (i = 0, a = p->unkC84, b = D_0048BFF8; i < 4; i++, a++, b++) {
        if (*a != *b) {
            if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                func_0064C620(p, 0xC);
                func_00107B50(D_0048BFF8, p->unkC84, 4);
            }
            break;
        }
    }
    if (p->unkB98 == 6) {
        for (i = 0, a = &p->unkC88[1], b = D_0048BFFC; i < 4; i++, a++, b++) {
            if (*a != *b) {
                if (FIELD(&D_0048BF60, u8, 0xA0) == 0) {
                    func_0064C620(p, 0xF);
                    func_00107B50(D_0048BFFC, &p->unkC88[1], 4);
                }
                break;
            }
        }
    }
    FIELD(&D_0048BF60, u8, 0xA0) = 0;
}
#endif

s32 func_001AF0A0(void);
void func_0064FDD0(u8 player);

/* (Online) tells the others we are leaving the game. */
void func_00650050(void);
#ifdef NON_MATCHING   /* first draft */
void func_00650050(void) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];     /* (who sends it is written here) */
    } m;

    if (func_001AF510() == 1) {
        func_0064FDD0(D_0048BF60.unk1D);
        if (func_001AF0A0() == 0) {
            m.type = 5;
            m.len = 4;
            func_001AF000(5, (NetMsg *)&m, 0, 4);
        }
    }
}
#endif

extern u8 D_0070F8B0[0x848];   /* {queued, changes, the message (to 0x148)}, then the marks */
u8 func_0064F7A0(Mark *m);
void func_0055D150(Mark *m, u8 state);
void func_0055D330(Mark *m);

/* Once a frame: sends the marks' changes (and the queued 5-byte messages) to the others. */
void func_0064F8C0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0064F8C0(void) {
    u8 msg[0x10];               /* a header of 4 and the mark */
    s32 up = func_001AF0A0();
    u8 *q = D_0070F8B0 + 8;
    u8 *out;
    Mark *m;
    s32 i;
    u8 s;

    if (up != 0) {
        for (i = 0, m = D_0070F9F8; i < 0x40; i++, m++) {
            if (m->used != 0) {
                if (m->unk2 == 0) {
                    m->unk2 = 1;
                } else if (m->unk3 == 0xFF) {
                    func_0055D330(m);
                }
            }
        }
        q = D_0070F8B0 + 8;
    }
    while (((s32 *)D_0070F8B0)[0] != 0) {
        msg[0] = 0;
        msg[1] = 9;
        msg[3] = 0;
        msg[2] = D_0048BF60.unk1D | 0x80;
        func_00107B50(msg + 4, q, 5);
        func_001AF000(0xA, (NetMsg *)msg, 0, 4);
        q += 5;
        ((s32 *)D_0070F8B0)[0]--;
    }
    if (up == 0) {
        return;
    }
    out = D_0070F8B0 + 0xC + ((s32 *)D_0070F8B0)[1] * 2;
    if ((u32)(((s32 *)D_0070F8B0)[1] * 2 + 4) >= 0x141) {
        return;
    }
    for (i = 0, m = D_0070F9F8; i < 0x40; i++, m++) {
        if (m->used == 0) {
            continue;
        }
        s = func_0064F7A0(m);
        if (m->unk3 != s) {
            m->unk3 = s;
            out[0] = i;
            out[1] = s;
            out += 2;
            ((s32 *)D_0070F8B0)[1]++;
            if (s == 0xFF) {
                func_0055D150(m, s);
            }
        }
    }
    if (((s32 *)D_0070F8B0)[1] > 0) {
        D_0070F8B0[8] = 1;
        D_0070F8B0[9] = ((s32 *)D_0070F8B0)[1] * 2 + 4;
        D_0070F8B0[0xB] = 0;
        D_0070F8B0[0xA] = 0xFF;
        func_001AF000(0xA, (NetMsg *)(D_0070F8B0 + 8), 0, 4);
    }
}
#endif

/* The mark (type, id) of a player (-1: none), or -1. */
static s32 func_0064FAF0(Mark *m, s32 type, s32 id, s32 player) {
    u8 p;
    s32 i;

    if (player == -1) {
        p = 0xFF;
    } else {
        p = (u8)player + 1;
    }
    for (i = 0; i < 0x40; i++, m++) {
        if (m->used != 0 && m->type == type && m->id == id && m->unk3 == p) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    s32 n;              /* 0x00: queued */
    s32 changes;        /* 0x04 */
    u8 msg[0x40][5];    /* 0x08 */
} MarkQueue;

/* Queues a 5-byte message about that mark: its index and b[0..3]. */
void func_0064FB70(s32 type, s32 id, u8 *b, s32 player) {
    MarkQueue *q = (MarkQueue *)D_0070F8B0;
    s32 i = func_0064FAF0(D_0070F9F8, type, id, player);

    if (i != -1 && q->n != 0x40) {
        u8 *e = q->msg[q->n];

        e[0] = i & 0x3F;
        e[1] = b[0];
        e[2] = b[1];
        e[3] = b[2];
        e[4] = b[3];
        q->n++;
    }
}

/* Event flag changes, online told to the others; who changed each flag last (0xFF: kept). */
extern u8 D_0048BBE0[];

typedef struct {
    u8 type;
    u8 len;
    u8 unk2[2];
    s16 id;
    s8 on;
    u8 unk7[0x29];
} FlagMsg;

void func_0064BFC0(s32 id, u8 on, s32 player) {
    FlagMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x5C0, 0x1B0)) {
        return;
    }
    if (func_001AF510() == 0) {
        D_0048BBE0[id] = player;
        return;
    }
    m.len = 8;
    m.on = on;
    m.type = 0;
    m.id = id;
    func_001AF000(5, (NetMsg *)&m, 0, 4);
    if (D_0048BBE0[id] != 0xFF) {
        D_0048BBE0[id] = player;
    }
}

/* Tells the others enemy i's unk2E (v). */
void func_0064F390(s8 i, s8 v) {
    struct {
        u8 type;
        u8 len;
        u8 unk2[2];
        s8 i;
        s8 v;
        u8 unk6[0x2A];
    } m;

    if (func_001AF510() != 0) {
        m.type = 6;
        m.len = 6;
        m.i = i;
        m.v = v;
        func_001AF000(5, (NetMsg *)&m, 0, 4);
    }
}

/* Whether o's enemy slot (type 2, id unkB98) has a mark of our player's (unk3: player + 1). */
s32 func_0064FF60(DrawObjFull *o) {
    u8 me = D_0048BF60.unk1D;
    s32 found = 0;
    Mark *m = D_0070F9F8;
    u16 i;
    u8 p;

    if (me == -1) {
        p = 0xFF;
    } else {
        p = (me & 0xFF) + 1;
    }
    for (i = 0; i < 0x40; i++, m++) {
        if (m->used != 0 && m->id == o->unkB98 && m->type == 2 && m->unk3 == p) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Each frame: the room's switches being worked (their progress at D_00470090 + 0x4700) move
   on (func_00540A30), and the switches their zones stand for; online, the changes go out in
   one message (up to 10). */
#include "options.h"
typedef struct {
    u8 room;
    u8 bit;
    s16 value;
} SwitchMove;

typedef struct {
    u8 type;            /* 0x0 */
    u8 len;             /* 0x1 */
    u8 unk2[2];
    u8 n;               /* 0x4 */
    u8 unk5[3];
    SwitchMove e[10];   /* 0x8 */
} SwitchMsg;

typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x44 - 0x31];
    s32 room;           /* 0x44 */
    s32 bit;            /* 0x48 */
} SwitchZoneRef;

typedef struct {
    u8 unk0[0x4700];
    s16 sw[0x18];           /* 0x4700: per switch, how far it is worked */
} RoomSwitches;
extern RoomSwitches D_00470090;
void func_00540A30(u8 room, u8 bit, s32 value);
void func_005406B0(s32 row, s32 bit, s32 col);
SwitchZoneRef *func_00551820(u8 id);

#ifndef VERSION_F2
void func_0064EF20(void) {
    s32 i;
    u32 b;
    f32 f;
    u8 *n;
    SwitchZoneRef *z;
    SwitchMsg m;

    n = &m.n;
    for (i = 0, *n = 0; i < 0x18; i++) {
        f = D_00470090.sw[i];
        if (f < 1.0f) {
            continue;
        }
        b = 1 << i;
        if (!(D_0048AC10.rooms[D_00306590.unk1C][0] & b)) {
            func_00540A30(D_00306590.unk1C, i, (s32)f);
            if (!(D_0048AC10.rooms[D_00306590.unk1C][0] & b)) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = i;
                m.e[*n].room = D_00306590.unk1C;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                func_005406B0(D_00306590.unk1C, i, 2);
            }
        }
        if (i < 0x10 && (z = func_00551820(i)) != NULL && z->kind == 0 &&
            !(D_0048AC10.rooms[z->room][0] & (1 << z->bit))) {
            func_00540A30(z->room, z->bit, (s32)f);
            if (!(D_0048AC10.rooms[z->room][0] & (1 << z->bit))) {
                m.e[*n].value = (s32)f;
                m.e[*n].bit = z->bit;
                m.e[*n].room = z->room;
                (*n)++;
                if (*n >= 10) {
                    break;
                }
            } else {
                func_005406B0(z->room, z->bit, 2);
            }
        }
    }
    if (*n != 0) {
        m.type = 4;
        m.len = 0x30;
        if (func_001AF510() == 1) {
            func_001AF000(5, (NetMsg *)&m, 0, 2);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0064EF20(void) {
    u8 frame[0x80];
    f32 temp_f20;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_s0;
    s32 var_at;
    s8 var_s2;

    u8 *temp_v0;

    var_s2 = 0;
    FIELD(frame, u8, 0x54) = 0;
loop_17:
    if (var_s2 < 0x20) {
        temp_f20 = (f32)FIELD(((u8 *)&D_00470090 + (var_s2 * 2)), s16, 0x4F00);
        if (!(temp_f20 < 1.0f)) {
            temp_s0 = 1 << var_s2;
            if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + (D_00306590.unk1C * 0xC)), u16, 0x3A4) & temp_s0)) {
                func_00540A30(D_00306590.unk1C & 0xFF, var_s2 & 0xFF, (s32)temp_f20);
                if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + (D_00306590.unk1C * 0xC)), u16, 0x3A4) & temp_s0)) {
                    FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s16, 0x5A) = (s16)(s32)temp_f20;
                    FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s8, 0x59) = var_s2;
                    FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s8, 0x58) = (s8)D_00306590.unk1C;
                    FIELD(frame, u8, 0x54) += 1;
                    var_at = var_s2 < 0x10;
                    if ((s32)FIELD(frame, u8, 0x54) >= 0xA) {
                    } else {
                        goto block_8;
                    }
                } else {
                    func_005406B0((s32)D_00306590.unk1C, (s32)var_s2, 2);
                    goto block_7;
                }
            } else {
block_7:
                var_at = var_s2 < 0x10;
block_8:
                if ((var_at != 0) && (temp_v0 = (u8 *)func_00551820(var_s2 & 0xFF), (temp_v0 != NULL)) && (FIELD(temp_v0, u8, 0x30) == 0) && (temp_a2 = FIELD(temp_v0, s32, 0x44), temp_a3 = FIELD(temp_v0, s32, 0x48), ((FIELD(((u8 *)(u8 *)&D_0048AC10 + (temp_a2 * 0xC)), u16, 0x3A4) & (1 << temp_a3)) == 0))) {
                    func_00540A30(temp_a2 & 0xFF, temp_a3 & 0xFF, (s32)temp_f20);
                    temp_a0 = FIELD(temp_v0, s32, 0x44);
                    temp_a1 = FIELD(temp_v0, s32, 0x48);
                    if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + (temp_a0 * 0xC)), u16, 0x3A4) & (1 << temp_a1))) {
                        FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s16, 0x5A) = (s16)(s32)temp_f20;
                        FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s8, 0x59) = (s8)FIELD(temp_v0, s32, 0x48);
                        FIELD(((FIELD(frame, u8, 0x54) * 4) + (s32)frame), s8, 0x58) = (s8)FIELD(temp_v0, s32, 0x44);
                        FIELD(frame, u8, 0x54) += 1;
                        if ((s32)FIELD(frame, u8, 0x54) >= 0xA) {
                        } else {
                            var_s2 += 1;
                            goto loop_17;
                        }
                    } else {
                        func_005406B0(temp_a0, temp_a1, 2);
                        var_s2 += 1;
                        goto loop_17;
                    }
                } else {
                    var_s2 += 1;
                    goto loop_17;
                }
            }
        } else {
            var_s2 += 1;
            goto loop_17;
        }
    }
    if (FIELD(frame, u8, 0x54) != 0) {
        FIELD(frame, s8, 0x50) = 4;
        FIELD(frame, s8, 0x51) = (FIELD(frame, u8, 0x54) * 4) + 8;
        if (func_001AF510() == 1) {
            func_001AF000(5, (NetMsg *)(frame + 0x50), 0, 2);
        }
    }
}
#endif

/* Which net player (+ 1, 0xFF: none) has the room a mark's thing is in: a player's (type 0),
   a D_003614F0 record's (1) or an enemy set entry's (2). */
typedef struct {
    u8 unk0;
    u8 room;            /* 0x01 */
    u8 unk2[0x78 - 2];
} Rec3614F0;

typedef struct {
    u8 unk0;            /* 0x00 */
    u8 unk1[0x1C - 1];
    s16 hp;             /* 0x1C */
    s16 maxHp;          /* 0x1E */
    u8 unk20[2];
    u8 room;            /* 0x22 */
    u8 unk23[0x2E - 0x23];
    u8 unk2E;           /* 0x2E */
    u8 unk2F[0x39 - 0x2F];
    u8 unk39;           /* 0x39 */
    u8 unk3A[2];
    s16 unk3C;          /* 0x3C */
    u8 unk3E[0x45 - 0x3E];
    u8 unk45;           /* 0x45 */
    u8 unk46[0x60 - 0x46];
} EnemySetRoom;         /* an enemy set entry (EnemySet) */

extern Rec3614F0 D_003614F0[];
extern EnemySetRoom D_0071A030[];
extern DrawObjFull D_00476DD0[];
s32 func_001AF440(u16 room);

u8 func_0064F7A0(Mark *m) {
    Rec3614F0 *rec;
    EnemySetRoom *es;
    DrawObjFull *o;
    s32 r;
    u8 v;

    switch (m->type) {
    case 1:
        rec = &D_003614F0[m->id];
        r = func_001AF440(rec->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 2:
        es = &D_0071A030[m->id];
        r = func_001AF440(es->room);
        if (r == -1) {
            v = 0xFF;
        } else {
            v = r + 1;
        }
        return v;
    case 0:
        o = &D_00476DD0[m->id];
        r = func_001AF440(o->unk1E2);
        if (r == -1) {
            return 0xFF;
        }
        return r + 1;
    default:
        return 0;
    }
}

/* A mark's thing gets ... by its type (0 a player: single's func_00825DA0, 1 a D_003614F0
   record, 2 an enemy). */
void func_0055D3A0(Mark *m);
void func_0055D510(Mark *m);
void func_00825DA0(Mark *m);

void func_0055D330(Mark *m) {
    switch (m->type) {
    case 1:
        func_0055D3A0(m);
        break;
    case 2:
        func_0055D510(m);
        break;
    case 0:
        func_00825DA0(m);
        break;
    }
}

s8 func_005CCE40(s8 room, s8 a, u8 *out);
void func_00576B30(EnemySetRoom *e, u8 a, u8 b);
s32 func_005A0720(EnemySetRoom *e, Mark *m);
s32 func_005A12D0(EnemySetRoom *e, Mark *m);
s32 func_006A2330(EnemySetRoom *e, Mark *m);
s32 func_005A07C0(EnemySetRoom *e, Mark *m);
s32 func_005A1260(EnemySetRoom *e, Mark *m);
s32 func_005A1370(EnemySetRoom *e, Mark *m);
s32 func_006A23D0(EnemySetRoom *e, Mark *m);

s8 *func_006A1ED0(EnemySetRoom *e);
s8 func_006A1F80(s8 room, s8 *route);
void func_006A2D30(EnemySetRoom *e, s8 *route, s8 n, s8 *out);
s32 func_006A2080(EnemySetRoom *e);
s32 func_006A20A0(EnemySetRoom *e);
/* Room 1: whether route room a is open (D_0048AC10.unk184's bits). */
s8 func_005A0D00(s8 a) {
    s8 r = 0;

    switch (a) {
    case 1:
        if (D_0048AC10.unk184 & 0x4000) {
            r = 1;
        }
        break;
    case 5:
        if (D_0048AC10.unk184 & 0x8000) {
            r = 1;
        }
        break;
    case 0xB:
        if (D_0048AC10.unk184 & 0x10000) {
            r = 1;
        }
        break;
    case 0xD:
        if (D_0048AC10.unk184 & 0x400000) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);
void func_00576CC0(EnemySetRoom *e, f32 *pos);
u8 func_005A0DD0(Mark *m, s8 a);
void func_00576E30(EnemySetRoom *e, u8 n);
s8 func_005A1000(EnemySetRoom *e, Mark *m, s8 a);
s32 func_005A1100(EnemySetRoom *e, Mark *m, s8 a);
void func_005403E0(s32 id, s32 arg);
void func_005A0BD0(EnemySetRoom *e, Mark *m, s32 a);
void func_006A20F0(EnemySetRoom *e, Mark *m);
void func_006A2240(EnemySetRoom *e, Mark *m, s32 hp, u8 flags, s8 *buf, u8 n);
extern u8 D_00386310[];

/* Room 1's enemy marks (b 1): an enemy set's spawning steps (Mark.unk18[0]). */
#ifdef NON_MATCHING   /* e and m swapped between s2 and s3; the rest matches */
s32 func_005A07C0(EnemySetRoom *e, Mark *m) {
    s32 r = 0;
    s8 *h;
    s8 n;
    f32 pos[3];
    s8 buf[4];
    u8 k;
    s8 *p;

    if ((h = func_006A1ED0(e)) == NULL) {
        return 0;
    }
    if ((n = func_006A1F80(e->room, h)) < 0) {
        return 0;
    }
    func_006A2D30(e, h, n, buf);
    switch (m->unk18[0]) {
    case 0:
        if (e->unk2E == 0) {
            m->unk18[0] = 8;
            break;
        }
        if (e->unk45 & 1) {
            if (func_006A2080(e) != 0) {
                m->unk18[0] = 0x14;
            } else {
                m->unk18[0] = 0x15;
            }
            break;
        }
        if (e->unk45 & 2) {
            m->unk18[0] = 0x16;
            break;
        }
        if (D_0048BF60.unk28 != 0) {
            m->unk18[0] = 0xA;
            break;
        }
        p = &buf[1];
        if (m->unk16 < 0) {
            return 0;
        }
        if (func_005A0D00(*p) != 0) {
            if (--m->unk12 <= 0) {
                m->unk12 = e->unk3C * 30;
                if (m->unk16 == 0) {
                    m->unk10++;
                    m->unk16 = func_005CD130(pos, *p, buf[2], buf[0], (s8)m->unk10);
                    func_00576CC0(e, pos);
                    k = func_005A0DD0(m, *p);
                    if (e->unk39 < k) {
                        e->unk39 = k;
                        func_00576E30(e, e->unk39);
                    }
                } else {
                    m->unk18[0]++;
                    m->unk12 = 0x96;
                }
            }
        }
        break;
    case 1:
        switch (func_005A1000(e, m, buf[2])) {
        case 1:
            r = 1;
            if (buf[1] == 0xB && !(D_0048AC10.unk180 & 0x1000) && !(D_0048AC10.unk180 & 0x2000)) {
                func_005403E0(0xC, 1);
                func_005403E0(0xD, r);
            }
            break;
        case -1:
            m->unk18[0]++;
            break;
        }
        break;
    case 2:
        if (func_005A1100(e, m, buf[2]) != 0) {
            r = 1;
            if (buf[1] == 0xB && !(D_0048AC10.unk180 & 0x1000) && !(D_0048AC10.unk180 & 0x2000)) {
                func_005403E0(0xC, r);
                func_005403E0(0xD, r);
            }
        }
        break;
    case 8:
        if (e->unk2E != 0) {
            func_005A0BD0(e, m, 1);
        }
        break;
    case 0xA:
        if (D_0048BF60.unk28 == 0) {
            m->unk18[0] = 0;
        }
        break;
    case 0x14:
        if (func_006A20A0(e) != 0) {
            m->unk18[0] = 0;
            func_006A20F0(e, m);
        }
        break;
    case 0x15:
        if (D_00386310[e->unk0] == 0xFF) {
            func_006A2240(e, m, e->maxHp, 0, buf, n);
            m->unk18[0] = 0;
        }
        break;
    case 0x16:
        func_006A2240(e, m, e->hp, e->unk45 & ~2, buf, n);
        m->unk18[0] = 0;
        break;
    }
    return r;
}
#endif

s32 func_005A1250(EnemySetRoom *e, Mark *m) {
    return 0;
}

/* Room 1's marks: by kind a, b 0 or 1 picks the handler set. */
s32 func_005A1410(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    s32 r = 0;
    u8 k = b;

    if (k == 0) {
        switch ((u8)a) {
        case 0:
            r = func_005A0720(e, m);
            break;
        case 1:
            r = func_005A1250(e, m);
            break;
        case 2:
            r = func_005A12D0(e, m);
            break;
        case 3:
            r = func_006A2330(e, m);
            break;
        }
    }
    if (k == 1) {
        switch ((u8)a) {
        case 0:
            r = func_005A07C0(e, m);
            break;
        case 1:
            r = func_005A1260(e, m);
            break;
        case 2:
            r = func_005A1370(e, m);
            break;
        case 3:
            r = func_006A23D0(e, m);
            break;
        }
    }
    return r;
}
s32 func_006A1E40(EnemySetRoom *e, Mark *m, s32 a, s32 b);
s32 func_00543300(EnemySetRoom *e, Mark *m, s32 a, s32 b);
s32 func_005433B0(EnemySetRoom *e, Mark *m, s32 a, s32 b);
s32 func_0069C9C0(EnemySetRoom *e, Mark *m, s32 a, s32 b);
s32 func_0058A9E0(EnemySetRoom *e, Mark *m, s32 a, s32 b);

/* The room's own handler for a mark (rooms 1, 2, 6, 0x1A, 0x1C, 0x23 and 0x29). */
#ifndef VERSION_F2
s32 func_0055D5F0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    s32 r = 0;

    switch (D_00306590.unk1A) {
    case 1:
        r = func_005A1410(e, m, a, b);
        break;
    case 2:
        r = func_006A1E40(e, m, a, b);
        break;
    case 6:
        r = func_00543300(e, m, a, b);
        break;
    case 0x1A:
        r = func_005433B0(e, m, a, b);
        break;
    case 0x1C:
        r = func_0069C9C0(e, m, a, b);
        break;
    case 0x23:
        r = func_0058A9E0(e, m, a, b);
        break;
    case 0x29:
        r = func_0058A9E0(e, m, a, b);
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0070ADD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_0055D5F0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    switch (D_00306590.unk1A) {
    case 6:
        return func_00543300(e, m, a, b);
    case 0xA:
        return func_006A1E40(e, m, a, b);
    case 0xF:
        return F2_func_0070ADD0((s32)e, (s32)m, a, b);
    case 0x1A:
        return func_005433B0(e, m, a, b);
    case 0x28:
        return func_0069C9C0(e, m, a, b);
    default:
        return 0;
    }
}
#endif

typedef struct {
    u8 unk0;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: the NPC's model + 1 */
    u8 unk6[2];
    Vec3 pos;           /* 0x08 */
    u16 unk14;          /* 0x14: heading */
    u16 unk16;          /* 0x16: health */
    u8 unk18[0x1E - 0x18];
    u8 unk1E;           /* 0x1E */
    u8 unk1F;
    u8 unk20;           /* 0x20 */
    u8 unk21;           /* 0x21 */
    u8 unk22[2];
    s8 unk24;           /* 0x24 */
    s8 unk25;           /* 0x25 */
    u8 unk26[2];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    u8 unk34[0x78 - 0x34];
} ThingRec;             /* 0x78 */

extern ThingRec D_3614F0[];
extern Vec3 D_006D59C0[];
void func_006530F0(ThingRec *t, u8 a, u8 b);
void func_00653090(ThingRec *t);

/* A thing mark's step: 1 places it after its wait, 2 moves it round 7 spots every 150 frames. */
#ifdef NON_MATCHING   /* loads the stack byte r before m->unk8 for func_006530F0 (as func_0055D510) */
void func_0055D3A0(Mark *m) {
    ThingRec *t = &D_3614F0[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            if (m->unk12 <= 0) {
                if (func_005CCE40((s8)t->room, m->unk8, &r) >= 0) {
                    func_006530F0(t, m->unk8, r);
                }
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        if (m->unk12 == 0) {
            m->unk10 = (m->unk10 + 1) % 7;
            m->unk12 = 150;
            t->pos = D_006D59C0[m->unk10];
            func_00653090(t);
        } else {
            m->unk12--;
        }
        break;
    case 3:
        func_0055D5F0((EnemySetRoom *)t, m, m->unk7, 1);
        break;
    }
}
#endif

/* An enemy mark's step: 1 after its wait, 3 ... */
#ifdef NON_MATCHING   /* argument load order of r vs m->unk8 in the func_00576B30 call */
void func_0055D510(Mark *m) {
    EnemySetRoom *e = &D_0071A030[m->id];
    u8 r;

    switch (m->state) {
    case 0:
        break;
    case 1:
        switch (m->unk7) {
        case 1:
            if (m->unk12 <= 0) {
                func_005CCE40((s8)e->room, m->unk8, &r);
                func_00576B30(e, m->unk8, r);
                m->state = 0;
            } else {
                m->unk12--;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_0055D5F0(e, m, m->unk7, 1);
        break;
    }
}
#endif

s32 func_1AF0A0(void);

/* One mark's state from a message: kind 0 the four state bytes, kind 1 (unless func_1AF0A0) unk3. */
void func_0064FC00(u8 id, u8 *data, u8 a, u8 kind) {
    s32 r = func_1AF0A0();
    Mark *m = (Mark *)((u8 *)&((Mark *)D_0070F8B0)[id & 0x3F] + 0x148);

    if (kind == 0) {
        m->state = data[0];
        m->unk7 = data[1];
        m->unk8 = data[2];
        m->unk9[0] = data[3];
    } else if (kind == 1 && r == 0) {
        m->unk3 = data[0];
    }
}

/* A mark-state message: kind 0 carries one mark, otherwise pairs of (id, byte) fill the rest. */
void func_0064FCB0(s32 unused, u8 *msg);
#ifdef NON_MATCHING   /* p = msg + 4 computed from s3, not a1 */
void func_0064FCB0(s32 unused, u8 *msg) {
    u8 *p = msg + 4;
    s32 i;
    s32 n;

    if (msg[0] == 0) {
        func_0064FC00(p[0], p + 1, msg[2], msg[0]);
        return;
    }
    n = (u32)(msg[1] - 4) >> 1;
    for (i = 0; i < n; i++) {
        func_0064FC00(p[0], p + 1, msg[2], msg[0]);
        p += 2;
    }
}
#endif

/* An NPC's message: its header, then what each kind carries. */
typedef struct {
    u16 model;          /* 0x04 */
    u8 b6;              /* 0x06 */
    u8 b7;              /* 0x07 */
    union {
        struct { s32 state; s32 w; u16 hp; } k0;
        struct { s32 state; f32 pos[3]; s32 w; u16 dir; } k1;
        struct { s32 state; f32 pos[3]; u16 dir; u16 hp; s32 w; s32 b; } k6;
        struct { f32 pos[3]; u16 dir; } k7;
    } u;
    u8 unk2C[4];
} NpcBody;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 from;            /* 0x02: the sender's player number */
    u8 unk3;
    NpcBody b;          /* 0x04 */
} NpcMsg;               /* 0x30 */

void func_1AF000(s32 type, void *msg, s32 a, s32 b);

/* Sends an NPC's state (kinds 0-7) to the other players, keeping its D_3614F0 record up to date. */
void func_00652B50(Npc *o, u8 kind) {
    NpcMsg msg;
    ThingRec *t;

    if (o->type == 1 && func_0064FD50(1, o->slot)) {
        msg.unk3 = 0;
        msg.from = 0;
        msg.kind = kind;
        msg.size = 0x2C;
        t = &D_3614F0[o->slot];
        switch (kind) {
        case 0:
            msg.size = 0x14;
            msg.b.u.k0.state = o->unkFCF;
            msg.b.u.k0.hp = o->unk544;
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unkB9B;
            msg.b.u.k0.w = o->unk1150;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->room = o->unk1E2;
            t->unk16 = o->unk544;
            t->unk20 = o->unkB9B;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            break;
        case 1:
            msg.size = 0x20;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.u.k1.dir = o->unk92;
            msg.b.model = o->unkBB4;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->unk1150;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk14 = o->unk92;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 2:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unk1154;
            msg.b.u.k1.w = o->unk1150;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk21 = o->unk1154;
            t->unk28 = o->unk1150;
            t->unk1E = 2;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 3:
            msg.size = 0xC;
            msg.b.u.k0.state = o->unkFCF;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.model = o->unkBB4;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->room = o->unk1E2;
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk1E = 0;
            break;
        case 4:
            msg.size = 0x1C;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unk1154;
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk21 = o->unk1154;
            t->unk1E = 1;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 5:
            msg.size = 0x20;
            msg.b.u.k1.state = o->unkFCF;
            msg.b.model = o->unkBB4;
            msg.b.b6 = o->unk1020;
            msg.b.b7 = o->unk101F;
            msg.b.u.k1.w = o->unk1150;
            msg.b.u.k1.pos[0] = o->unk38[0];
            msg.b.u.k1.pos[1] = o->unk38[1];
            msg.b.u.k1.pos[2] = o->unk38[2];
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk24 = o->unk1020;
            t->unk25 = o->unk101F;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            func_1AF000(9, &msg, 0, 4);
            break;
        case 6:
            msg.size = 0x24;
            msg.b.u.k6.state = o->unkFCF;
            msg.b.u.k6.pos[0] = o->unk38[0];
            msg.b.u.k6.pos[1] = o->unk38[1];
            msg.b.u.k6.pos[2] = o->unk38[2];
            msg.b.u.k6.dir = o->unk92;
            msg.b.u.k6.hp = o->unk544;
            msg.b.b6 = o->unk1E2;
            msg.b.model = o->unkBB4;
            msg.b.b7 = o->unkB9B;
            msg.b.u.k6.w = o->unk1150;
            msg.b.u.k6.b = o->unk113C;
            func_1AF000(9, &msg, 0, 4);
            t->unk30 = o->unkFCF;
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->room = o->unk1E2;
            t->unk14 = o->unk92;
            t->unk16 = o->unk544;
            t->unk20 = o->unkB9B;
            t->unk28 = o->unk1150;
            t->unk1E = 0;
            break;
        case 7:
            msg.size = 0x18;
            msg.b.model = o->unkBB4;
            msg.b.u.k7.pos[0] = o->unk38[0];
            msg.b.u.k7.pos[1] = o->unk38[1];
            msg.b.u.k7.pos[2] = o->unk38[2];
            msg.b.u.k7.dir = o->unk92;
            func_1AF000(9, &msg, 0, 2);
            t->pos.x = o->unk38[0];
            t->pos.y = o->unk38[1];
            t->pos.z = o->unk38[2];
            t->unk14 = o->unk92;
            break;
        }
    }
}

extern Npc *D_0023BE04;
void func_0058DBD0(Npc *n, Vec3 *to, s32 a);

/* Receives an NPC's state message (func_00652B50's kinds) into its D_3614F0 record and the NPC. */
void func_006531C0(NpcMsg *msg) {
    u8 kind = msg->kind;
    s32 from = msg->from;
    Npc *found;
    NpcBody *b = &msg->b;
    s32 i;
    Npc *n;
    ThingRec *t = NULL;

    for (i = 0; i < 0x40; i++) {
        if (b->model == D_3614F0[i].model) {
            t = &D_3614F0[i];
        }
    }
    n = D_0023BE04;
    found = NULL;
    if (D_0048BF60.unk28 == 0) {
        while (n != NULL) {
            if (n->active && n->unkBB4 == b->model) {
                found = n;
                break;
            }
            n = n->next;
        }
    }
    n = found;
    if (t != NULL && t->unk30 != 4 && t->unk30 != 7) {
        switch (kind) {
        case 0:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk28 = b->u.k0.w;
            t->unk16 = b->u.k0.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1;
            if (t->room != n->unk1E2) {
                n->visible = 0;
            }
            n->unk1E2 = t->room;
            n->unk544 = t->unk16;
            n->unkB9B = b->b7;
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~GAME(0x01000000, 0x4000);
            }
            n->unk1150 = t->unk28;
            n->unkFCF = t->unk30;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            t->unk1E = 0;
            break;
        case 1:
        case 5:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->unk14 = b->u.k1.dir;
            t->model = b->model;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->unk28 = b->u.k1.w;
            if (n != NULL) {
                n->visible = 1;
                if (t->room != n->unk1E2) {
                    n->visible = 0;
                    n->unk38[0] = t->pos.x;
                    n->unk38[1] = t->pos.y;
                    n->unk38[2] = t->pos.z;
                    n->unk92 = t->unk14;
                } else if (!(n->unkBA0 & GAME(0x80000, 0x8000000))) {
                    if (kind == 5) {
                        n->unk38[0] = t->pos.x;
                        n->unk38[1] = t->pos.y;
                        n->unk38[2] = t->pos.z;
                        n->unk92 = t->unk14;
                    } else {
                        func_0058DBD0(n, &t->pos, 15);
                        n->unkD8C = t->unk14;
                        n->unk92 = t->unk14;
                    }
                }
                if (n->unkFCF == 5 && t->unk30 != 5) {
                    n->unkBA0 &= ~GAME(0x01000000, 0x4000);
                }
                n->unk1020 = t->unk24;
                n->unk101F = t->unk25;
                if (n->unk1150 != t->unk28) {
                    n->unk1150 = t->unk28;
                    n->unkFCF = t->unk30;
                    n->unkFD0[0] = 0;
                    n->unkFD0[1] = 0;
                    n->unkFD0[2] = 0;
                    n->unkFD0[3] = 0;
                }
            }
            t->unk1E = 0;
            break;
        case 2:
        case 8:
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk21 = b->b7;
            t->unk1E = 2;
            if (n == NULL) {
                break;
            }
            n->unkFCF = 5;
            n->unk1154 = t->unk21;
            n->unk1E2 = t->room;
            n->visible = 0;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            n->unkFB7 = 0x10;
            n->unkBA0 &= ~GAME(0x80000, 0x8000000);
            break;
        case 3:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->unk30 = b->u.k0.state;
            t->unk24 = *(s8 *)&b->b6;
            t->unk25 = *(s8 *)&b->b7;
            t->model = b->model;
            if (n == NULL) {
                break;
            }
            if (t->room != n->unk1E2) {
                n->visible = 0;
            } else {
                n->visible = 1;
            }
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~GAME(0x01000000, 0x4000);
                n->unkFCF = t->unk30;
                n->unkFD0[0] = 0;
                n->unkFD0[1] = 0;
                n->unkFD0[2] = 0;
                n->unkFD0[3] = 0;
            }
            n->unk1E2 = t->room;
            n->unk1020 = t->unk24;
            n->unk101F = t->unk25;
            break;
        case 4:
            t->unk30 = b->u.k1.state;
            t->pos.x = b->u.k1.pos[0];
            t->pos.y = b->u.k1.pos[1];
            t->pos.z = b->u.k1.pos[2];
            t->model = b->model;
            t->room = b->b6;
            t->unk1E = 1;
            if (n == NULL) {
                break;
            }
            n->unkFCF = 5;
            n->unk1E2 = t->room;
            n->visible = 0;
            n->unk1150 = t->unk28;
            n->unkFD0[0] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[3] = 0;
            n->unkFB7 = 0x10;
            break;
        case 7:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->pos.x = b->u.k7.pos[0];
            t->pos.y = b->u.k7.pos[1];
            t->pos.z = b->u.k7.pos[2];
            t->model = b->model;
            if (n != NULL) {
                func_0058DBD0(n, &t->pos, 15);
            }
            t->unk1E = 0;
            break;
        case 6:
            if (from == D_0048BF60.unk1D) {
                break;
            }
            t->unk30 = b->u.k6.state;
            t->pos.x = b->u.k6.pos[0];
            t->pos.y = b->u.k6.pos[1];
            t->pos.z = b->u.k6.pos[2];
            t->unk28 = b->u.k6.w;
            t->unk14 = b->u.k6.dir;
            t->unk16 = b->u.k6.hp;
            t->room = b->b6;
            t->model = b->model;
            t->unk20 = b->b7;
            if (n == NULL) {
                break;
            }
            n->visible = 1;
            if (t->room != n->unk1E2) {
                n->visible = 0;
                n->unk38[0] = t->pos.x;
                n->unk38[1] = t->pos.y;
                n->unk38[2] = t->pos.z;
                n->unk92 = t->unk14;
            } else if (!(n->unkBA0 & GAME(0x80000, 0x8000000))) {
                func_0058DBD0(n, &t->pos, 15);
                n->unkD8C = t->unk14;
                n->unk92 = t->unk14;
            }
            n->unk1E2 = t->room;
            n->unk544 = t->unk16;
            n->unkB9B = b->b7;
            n->unk113C = b->u.k6.b;
            if (n->unkFCF == 5 && t->unk30 != 5) {
                n->unkBA0 &= ~GAME(0x01000000, 0x4000);
            }
            if (n->unk1150 != t->unk28) {
                n->unk1150 = t->unk28;
                n->unkFCF = t->unk30;
                n->unkFD0[0] = 0;
                n->unkFD0[1] = 0;
                n->unkFD0[2] = 0;
                n->unkFD0[3] = 0;
            }
            t->unk1E = 0;
            n->unkFD0[2] = 1;
            break;
        }
    }
}

/* Player's marks lose their owner (0xFF) when it leaves. */
void func_0064FDD0(u8 player) {
    Mark *m;
    s32 i;

    for (m = D_0070F9F8, i = 0; i < 0x40; i++, m++) {
        if (m->used == 1 && m->unk3 == player + 1) {
            m->unk3 = 0xFF;
        }
    }
}

/* Around place n of a route (rooms, 0 or less ends it): out[1] the set's room, out[0] the room
   before (or the room itself / the last one), out[2] the room after (or the room / the first). */
void func_006A2D30(EnemySetRoom *e, s8 *route, s8 n, s8 *out) {
    s32 i;

    out[1] = e->room;
    i = (s8)(n - 1);
    if (i < 0) {
        for (i = 0; route[(s8)i] > 0; i = (s8)(i + 1)) {
        }
    }
    if ((out[0] = route[(s8)i]) <= 0) {
        if (out[0] == 0) {
            out[0] = out[1];
        } else {
            out[0] = route[(s8)i - 1];
        }
    }
    if ((out[2] = route[n + 1]) <= 0) {
        if (out[2] == 0) {
            out[2] = out[1];
        } else {
            out[2] = route[0];
        }
    }
}

#ifdef NON_MATCHING   /* ours folds the test */
s32 func_006A2080(EnemySetRoom *e) {
    s8 r = 0;

    if (((u8 *)e)[0x44] == 1) {
        r = 1;
    }
    return r;
}
#endif

/* n heads for to (its 0xD90: a, or 1). */
void func_0058DBD0(Npc *n, Vec3 *to, s32 a) {
    *(u16 *)((u8 *)n + GAME(0xD90, 0xD94)) = a ? a & 0xFFFF : 1;
    *(Vec3 *)((u8 *)n + GAME(0xD74, 0xD78)) = *to;
    *(f32 *)((u8 *)n + GAME(0xD80, 0xD84)) = 0.0f;
    *(f32 *)((u8 *)n + GAME(0xD84, 0xD88)) = 0.0f;
    *(f32 *)((u8 *)n + GAME(0xD88, 0xD8C)) = 0.0f;
    *(s16 *)((u8 *)n + GAME(0xD8E, 0xD92)) = 0;
}

#ifdef NON_MATCHING   /* the result's sign extension */
s32 func_006A20A0(EnemySetRoom *e) {
    s8 r = 0;

    if (((u8 *)e)[0x45] & 1) {
        if (((u8 *)e)[0x44] == 1 && D_00386310[((u8 *)e)[0]] == 0xFF) {
            r = 1;
        }
    }
    return r;
}
#endif

/* (nothing) */
s32 func_00543390(EnemySetRoom *e, Mark *m) {
    return 0;
}

s32 func_005433A0(EnemySetRoom *e, Mark *m) {
    return 0;
}

#ifdef NON_MATCHING   /* ours saves the arguments across the empty callees */
#ifndef VERSION_F2
s32 func_005433B0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    u8 when = b;
    s32 r = 0;

    if (when == 0) {
        switch ((u8)a) {
        case 0:
            r = func_00543390(e, m);
            break;
        }
    }
    if (when == 1) {
        switch ((u8)a) {
        case 0:
            r = func_005433A0(e, m);
            break;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005433B0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    s32 temp_s0;

    s32 var_v0;

    var_v0 = 0;
    temp_s0 = b & 0xFF;
    if (temp_s0 == 0) {
        if (a & 0xFF) {
        } else {
            var_v0 = func_006A2330(e, m);
        }
    }
    if (temp_s0 == 1) {
        if (a & 0xFF) {
            return var_v0;
        }
        var_v0 = func_006A23D0(e, m);

        return var_v0;
    }
    return var_v0;
}
#endif
#endif

void func_0055D1B0(Mark *m);
void func_0055D270(Mark *m);

/* By the mark's kind. */
void func_0055D150(Mark *m, u8 state) {
    switch (((u8 *)m)[1]) {
    case 1:
        func_0055D1B0(m);
        break;
    case 2:
        func_0055D270(m);
        break;
    case 0:
        break;
    }
}

/* Tells the others of a thing left behind: message (9: 7, 0x18), where and its turn. */
void func_00653090(ThingRec *t) {
    u8 msg[0x30];

    msg[0] = 7;
    msg[3] = 0;
    msg[2] = 0;
    msg[1] = 0x18;
    *(f32 *)(msg + 8) = *(f32 *)((u8 *)t + 8);
    *(f32 *)(msg + 0xC) = *(f32 *)((u8 *)t + 0xC);
    *(f32 *)(msg + 0x10) = *(f32 *)((u8 *)t + 0x10);
    *(u16 *)(msg + 0x14) = *(u16 *)((u8 *)t + 0x14);
    func_001AF000(9, (void *)msg, 0, 4);
}

void func_005403E0(s32 id, s32 arg);

/* A mark that shows for 30 of its 8, then calls for its thing. */
s32 func_005A1260(EnemySetRoom *e, Mark *m) {
    extern s8 D_006D7190[];
    u8 *p = (u8 *)m;

    ++*(s16 *)(p + 0x14);
    if (*(s16 *)(p + 0x14) > p[8] * 30) {
        func_005403E0(D_006D7190[((u8 *)e)[1]] + 0x32, 1);
        p[6] = 0;
    }
    return 0;
}

/* A mark's state set: 1 waits for unk9 half seconds (kind 1), 2 the first move, 3 its first step. */
#define ENTER(o) \
    switch (m->state) { \
    case 0: \
        break; \
    case 1: \
        switch (m->unk7) { \
        case 1: \
            m->unk12 = m->unk9[0] * 30; \
            break; \
        } \
        break; \
    case 2: \
        m->unk10 = 0; \
        m->unk12 = 0x96; \
        break; \
    case 3: \
        m->unk10 = 0; \
        m->unk12 = 0; \
        func_0055D5F0((EnemySetRoom *)(o), m, m->unk7, 0); \
        break; \
    }

void func_0055D1B0(Mark *m) {
    ThingRec *t = &D_3614F0[m->id];

    ENTER(t);
}

void func_0055D270(Mark *m) {
    EnemySetRoom *e = &D_0071A030[m->id];

    ENTER(e);
}

void func_005F4B30(u8 slot);

/* Thing t is now in room a, by its place b; the others hear of it (9: 8, 0x1C). */
#ifdef NON_MATCHING   /* registers */
void func_006530F0(ThingRec *t, u8 a, u8 b) {
    s32 i;
    u8 msg[0x30];

    msg[3] = 0;
    msg[2] = 0;
    msg[0] = 8;
    msg[1] = 0x1C;
    *(f32 *)(msg + 0xC) = t->pos.x;
    *(f32 *)(msg + 0x10) = t->pos.y;
    *(f32 *)(msg + 0x14) = t->pos.z;
    *(u16 *)(msg + 4) = t->model;
    t->unk21 = b;
    msg[7] = b;
    t->room = a;
    msg[6] = a;
    func_001AF000(9, (void *)msg, 0, 4);
    for (i = 0; i < 0x40; i++) {
        if (t->model == D_3614F0[i].model) {
            func_005F4B30(i);
            return;
        }
    }
}
#endif

void *memcpy(void *d, const void *s, u32 n);

/* The marks into the mid-scenario save, or out of it. */
void func_00650000(void *buf, s8 load) {
    if (load == 0) {
        memcpy(buf, D_0070F8B0, 0x848);
    } else {
        memcpy(D_0070F8B0, buf, 0x848);
    }
}

#include "common.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"

/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (func_0065AAF0). */

#define CUR ((u8)D_0048BE70.cur)
#define BIT_TEST(a, n) ((1 << ((n) & 0x1F)) & (a)[(u32)(n) >> 5])
#define BIT_SET(a, n) ((a)[(u32)(n) >> 5] |= 1 << ((n) & 0x1F))
#define BIT_CLR(a, n) ((a)[(u32)(n) >> 5] &= ~(1 << ((n) & 0x1F)))

/* The scene's bit arrays (inside D_0048AC10). */
extern u32 D_0048AC10[];
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048ADD0[];

/* (0x198 bytes each; the first also holds the globals) */
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x34 - 0x26];
    s8 unk34;           /* 0x34 */
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;

extern Unk3AEF50 D_003AEF50[];

void func_0065AAF0(void);
u32 *func_0065AA60(u32 *pc, u32 n);

/* 0x00, and the unused opcodes */
s32 func_0065AE90(u32 *args) {
    return 0;
}

/* 0x01: marks the loop start (the next instruction) */
s32 func_0065AEA0(u32 *args) {
    D_0048BE70.loop[CUR] = D_0048BE70.pc[CUR] + SCRIPT_LEN(*D_0048BE70.pc[CUR]);
    return 0;
}

/* 0x02: back to the loop start */
s32 func_0065AF00(u32 *args) {
    D_0048BE70.pc[CUR] = D_0048BE70.loop[CUR];
    return 1;
}

/* 0x03: goes forward args[0] instructions */
s32 func_0065AF40(u32 *args) {
    D_0048BE70.pc[CUR] = func_0065AA60(D_0048BE70.pc[CUR], args[0]);
    return 1;
}

/* 0x04: sleeps args[0] frames */
s32 func_0065AFA0(u32 *args) {
    D_0048BE70.wait[CUR] = args[0];
    return 0;
}

s32 func_0065AFD0(u32 *args);
#ifdef NON_MATCHING   /* regalloc: two address registers swapped */
/* 0x05: starts our timer args[0] (args[1] frames, args[2] what for) unless it runs */
s32 func_0065AFD0(u32 *args) {
    u32 i = args[0];
    s32 c = args[1];
    u8 a = args[2];

    if (D_0048BE24[D_0048BF60.unk1D].on[i] != 0) {
        return 0;
    }
    D_0048BE24[D_0048BF60.unk1D].on[i] = 1;
    D_0048BE24[D_0048BF60.unk1D].arg[i] = a;
    D_0048BE24[D_0048BF60.unk1D].count[i] = c;
    return 0;
}
#endif

/* 0x06: stops our timer args[0] */
s32 func_0065B050(u32 *args) {
    D_0048BE24[D_0048BF60.unk1D].on[args[0]] = 0;
    return 0;
}

/* 0x07, 0x0E: on to the next routine */
s32 func_0065B080(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}

s32 func_0065B0F0(u32 *args);
#ifdef NON_MATCHING   /* the bit test's mask is computed before the word address */
/* 0x08: if event flag args[0] is (byte) args[1] */
s32 func_0065B0F0(u32 *args) {
    u32 n = args[0];
    s8 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (!BIT_TEST(D_0048AD90, n)) {
            func_0065AAF0();
            return 2;
        }
    } else {
        if (BIT_TEST(D_0048AD90, n)) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}
#endif

/* 0x0B: back to the loop start */
s32 func_0065B1C0(u32 *args) {
    D_0048BE70.pc[CUR] = D_0048BE70.loop[CUR];
    return 1;
}

void func_005403E0(s32 id, u8 arg);
void func_00540450(s32 id, u8 arg);

/* 0x0C: args[0] 0: func_005403E0, 1: sets/clears a scene bit, 2: func_00540450 */
s32 func_0065B200(u32 *args) {
    u32 n = args[1];
    u8 v = args[2];

    switch (args[0]) {
    case 0:
        func_005403E0(n, v);
        break;
    case 1:
        if (v == 0) {
            BIT_CLR(D_0048AC10, n);
        } else {
            BIT_SET(D_0048AC10, n);
        }
        break;
    case 2:
        func_00540450(n, v);
        break;
    }
    return 0;
}

/* 0x0D: sets/clears (args[2]) bit args[1] of D_0048ADD0 (args[0] 0) or D_0048ACD0 */
s32 func_0065B2C0(u32 *args) {
    u32 n = args[1];
    s32 v = args[2];

    if (args[0] == 0) {
        if (v == 0) {
            D_0048ADD0[n >> 5] &= ~(1 << (n & 0x1F));
        } else {
            D_0048ADD0[n >> 5] |= 1 << (n & 0x1F);
        }
    } else if (v == 0) {
        D_0048ACD0[n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        D_0048ACD0[n >> 5] |= 1 << (n & 0x1F);
    }
    return 0;
}

/* 0x0E */
s32 func_0065B3B0(u32 *args) {
    D_0048BE70.entry[CUR]++;
    D_0048BE70.pc[CUR] = D_0048BE70.base[CUR][D_0048BE70.entry[CUR]];
    return 1;
}

/* 0x11 */
s32 func_0065B420(u32 *args) {
    D_003AEF50[args[0]].unk34 = 1;
    return 0;
}

/* 0x12 */
s32 func_0065B460(u32 *args) {
    D_003AEF50[args[0]].unk34 = 0;
    return 0;
}

/* 0x13 */
s32 func_0065B490(u32 *args) {
    Unk3AEF50 *p = D_003AEF50;
    s32 i;

    for (i = 0; i < p->count; i++) {
        p[i].unk34 = 1;
    }
    return 0;
}

void func_0058EB70(u8 a, u16 b);

/* 0x14 */
s32 func_0065B4E0(u32 *args) {
    func_0058EB70(args[0], args[1]);
    return 0;
}

/* 0x16 */
s32 func_0065B510(u32 *args) {
    u8 cur = D_003AEF50[0].cur;

    if (cur == *(u8 *)args) {
        D_003AEF50[0].unk6 = 0;
        D_003AEF50[cur].unk34 = 0;
    }
    return 0;
}

/* 0x15: if (D_003AEF50.unk25 != 4) is args[0] */
s32 func_0065B560(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (D_003AEF50[0].unk25 == 4) {
            func_0065AAF0();
            return 2;
        }
    } else {
        if (D_003AEF50[0].unk25 != 4) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}

void func_0058EC30(f32 scale, s16 a, u8 b, s16 c);

s32 func_0065B5F0(u32 *args);
#ifdef NON_MATCHING   /* the args pointer is copied to a2 */
/* 0x17: args[3] is a percentage */
s32 func_0065B5F0(u32 *args) {
    func_0058EC30((f32)args[3] / 100.0f, *(s16 *)&args[1], *(u8 *)&args[0], *(s16 *)&args[2]);
    return 0;
}
#endif

/* 0x18: if (D_003AEF50.unk3 == args[0]) is args[1] */
s32 func_0065B660(u32 *args) {
    s32 a = args[0];
    s32 b = args[1];

    D_0048BE70.unk78[CUR]++;
    if ((D_003AEF50[0].unk3 == a && b == 1) || (D_003AEF50[0].unk3 != a && b == 0)) {
        return 0;
    }
    func_0065AAF0();
    return 2;
}

void func_0067FC90(u8 a);
void func_0067FCD0(u8 a);
void func_0067FE20(u8 a);

/* 0x21 */
s32 func_0065B6E0(u32 *args) {
    func_0067FC90(*(u8 *)args);
    return 0;
}

/* 0x24 */
s32 func_0065B700(u32 *args) {
    func_0067FCD0(*(u8 *)args);
    return 0;
}

/* 0x25 */
s32 func_0065B720(u32 *args) {
    func_0067FE20(*(u8 *)args);
    return 0;
}

/* 0x26 */
s32 func_0065B740(u32 *args) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        func_0067FCD0(i);
    }
    return 0;
}

void func_00562580(s16 a);
void func_00562630(s16 a);
void func_00562720(s16 a);
void func_005627B0(s16 a);
s8 func_00562840(s16 a);
void func_005628C0(s16 a);

/* 0x31 */
s32 func_0065B780(u32 *args) {
    func_00562580(*(s16 *)args);
    return 0;
}

/* 0x32 */
s32 func_0065B7A0(u32 *args) {
    func_00562630(*(s16 *)args);
    return 0;
}

/* 0x33 */
s32 func_0065B7C0(u32 *args) {
    func_00562720(*(s16 *)args);
    return 0;
}

/* 0x34 */
s32 func_0065B7E0(u32 *args) {
    func_005627B0(*(s16 *)args);
    return 0;
}

/* 0x35: if func_00562840(args[0]) */
s32 func_0065B800(u32 *args) {
    s16 a = *(s16 *)args;

    D_0048BE70.unk78[CUR]++;
    if (func_00562840(a) == 0) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}

/* 0x36 */
s32 func_0065B870(u32 *args) {
    func_005628C0(*(s16 *)args);
    return 0;
}

typedef struct {
    s8 unk0;
    u8 unk1[0x24 - 1];
    s16 unk24;          /* 0x24 */
} Unk584500;

Unk584500 *func_00584500(s16 id, s16 *out);

/* 0x37: compares func_00584500(args[0])->unk24 with args[1] (args[2]: ==, !=, >=, <=, <, >) */
s32 func_0065B890(u32 *args) {
    s16 v = *(s16 *)&args[1];
    s16 mode = *(s16 *)&args[2];
    s16 tmp;
    Unk584500 *e;

    e = func_00584500(*(s16 *)&args[0], &tmp);
    if (e == NULL || e->unk0 == 0) {
        func_0065AAF0();
        return 2;
    }
    switch (mode) {
    case 0:
        if (e->unk24 != v) {
            func_0065AAF0();
            return 2;
        }
        break;
    case 1:
        if (e->unk24 == v) {
            func_0065AAF0();
            return 2;
        }
        break;
    case 2:
        if (e->unk24 < v) {
            func_0065AAF0();
            return 2;
        }
        break;
    case 3:
        if (e->unk24 > v) {
            func_0065AAF0();
            return 2;
        }
        break;
    case 4:
        if (e->unk24 <= v) {
            func_0065AAF0();
            return 2;
        }
        break;
    case 5:
        if (e->unk24 >= v) {
            func_0065AAF0();
            return 2;
        }
        break;
    }
    return 0;
}

void func_00562970(s16 a, s8 b);

s32 func_0065BA00(u32 *args);
#ifdef NON_MATCHING   /* first draft: registers/order differ */
/* 0x38 */
s32 func_0065BA00(u32 *args) {
    s16 a = *(s16 *)&args[0];

    func_00562970(a, *(s8 *)&args[1]);
    return 0;
}
#endif

ItemSlot *func_005626B0(u16 owner, u16 id, s16 arg);
extern s8 D_0023BE14;                   /* characters in the game */
extern DrawObjFull D_00476DD0[];

s32 func_0065BA30(u32 *args);
#ifdef NON_MATCHING   /* first draft: registers/order differ */
/* 0x39: puts effect args[1] on character args[0] */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0065BA30(u32 *args) {
    s16 n = *(s16 *)&args[0];
    s16 id = *(s16 *)&args[1];
    ItemSlot *e;
    DrawObjFull *obj;
    s32 i;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = func_005626B0(n, id, *(s16 *)&args[2]);
    if (e == NULL) {
        return 0;
    }
    if (n >= D_0023BE14) {
        return 0;
    }
    obj = &D_00476DD0[n];
    if (obj->active == 0) {
        return 0;
    }
    if (id >= 400 && id < 421) {
        for (i = 0; i < 0x20; i++) {
            if (obj->unkC88[i] == 0) {
                obj->unkC88[i] = e->index;
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (obj->unkC84[i] == 0) {
                obj->unkC84[i] = e->index;
                break;
            }
        }
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065BA30(u32 *args) {
    DrawObjFull *temp_a2;
    ItemSlot *temp_v0_2;
    s16 temp_s1;
    s16 temp_v0;
    s32 var_a1;
    s32 var_a1_2;

    s64 temp_s0;

    temp_s1 = FIELD(args, s16, 0);
    temp_v0 = FIELD(args, s16, 4);
    if ((temp_s1 < 0) || (temp_s0 = (s16)(temp_v0), (temp_s0 < 0))) {
    } else {
        temp_v0_2 = func_005626B0(temp_s1 & 0xFFFF, temp_v0 & 0xFFFF, FIELD(args, s16, 8));
        if (temp_v0_2 == NULL) {
        } else if (temp_s1 < FIELD(&D_0023BE14, s8, 0)) {
            temp_a2 = &D_00476DD0[temp_s1];
            if (temp_a2->active != 0) {
                var_a1 = 0;
                if ((temp_s0 >= 0x190) && (temp_s0 < 0x1A2)) {
                    var_a1_2 = 0;
loop_14:
                    if (var_a1_2 >= 0x20) {
                    } else if (temp_a2->unkC88[var_a1_2] == 0) {
                        temp_a2->unkC88[var_a1_2] = temp_v0_2->index;
                    } else {
                        var_a1_2 += 1;
                        goto loop_14;
                    }
                } else {
loop_20:
                    if (var_a1 < 4) {
                        if (temp_a2->unkC84[var_a1] == 0) {
                            temp_a2->unkC84[var_a1] = temp_v0_2->index;
                        } else {
                            var_a1 += 1;
                            goto loop_20;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#endif
#endif

s32 func_0065BB60(u32 *args);
#ifdef NON_MATCHING   /* first draft: registers/order differ */
/* 0x3A: puts effect args[1] on the character of kind args[0] */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0065BB60(u32 *args) {
    s8 kind = *(s8 *)&args[0];
    s16 arg = *(s16 *)&args[2];
    s16 id = *(s16 *)&args[1];
    ItemSlot *e;
    DrawObjFull *obj;
    s32 n;
    s32 i;

    if (kind < 0 || id < 0) {
        return 0;
    }
    obj = D_00476DD0;
    for (n = 0; n < D_0023BE14; n++, obj++) {
        if (obj->active == 0 || obj->unkB98 != kind) {
            continue;
        }
        e = func_005626B0(n, id, arg);
        if (e == NULL) {
            return 0;
        }
        if (id >= 400 && id < 421) {
            for (i = 0; i < 0x20; i++) {
                if (obj->unkC88[i] == 0) {
                    obj->unkC88[i] = e->index;
                    return 0;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (obj->unkC84[i] == 0) {
                    obj->unkC84[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065BB60(u32 *args) {
    DrawObjFull *var_s3;
    ItemSlot *temp_v0_2;
    s16 temp_s4;
    s16 temp_v0;
    s32 var_a0;
    s32 var_a1;
    s32 var_s5;
    s64 temp_s0;

    s8 temp_s2;

    temp_s2 = FIELD(args, s8, 0);
    temp_s4 = FIELD(args, s16, 8);
    temp_v0 = FIELD(args, s16, 4);
    if ((temp_s2 < 0) || (temp_s0 = (s16)((s64)temp_v0), (temp_s0 < 0))) {
        return 0;
    }
    var_s3 = D_00476DD0;
    var_s5 = 0;
loop_22:
    if (var_s5 >= FIELD(&D_0023BE14, s8, 0)) {
        return 0;
    }
    if ((var_s3->active != 0) && (var_s3->unkB98 == temp_s2)) {
        temp_v0_2 = func_005626B0(var_s5 & 0xFFFF, temp_v0 & 0xFFFF, temp_s4);
        if (temp_v0_2 == NULL) {
            return 0;
        }
        var_a0 = 0;
        if ((temp_s0 >= 0x190) && (var_a1 = 0, ((temp_s0 < 0x1A2) != 0))) {
loop_14:
            if (var_a1 >= 0x20) {
            } else if (var_s3->unkC88[var_a1] == 0) {
                var_s3->unkC88[var_a1] = temp_v0_2->index;
            } else {
                var_a1 += 1;
                goto loop_14;
            }
        } else {
loop_20:
            if (var_a0 < 4) {
                if (var_s3->unkC84[var_a0] == 0) {
                    var_s3->unkC84[var_a0] = temp_v0_2->index;
                } else {
                    var_a0 += 1;
                    goto loop_20;
                }
            }
        }
        var_s5 += 1;
        var_s3 = (DrawObjFull *)((u8 *)var_s3 + 0x1100);
        goto loop_22;
    }
    var_s5 += 1;
    var_s3 = (DrawObjFull *)((u8 *)var_s3 + 0x1100);
    goto loop_22;
}
#endif
#endif

typedef struct {
    u8 unk0;
    u8 unk1[3];
    u16 unk4;           /* 0x04 */
    u8 unk6[0x4C - 6];
    u8 unk4C[4];        /* 0x4C */
    u8 unk50[0x78 - 0x50];
} Unk3614F0;

extern Unk3614F0 D_003614F0[0x40];

s32 func_0065BCB0(u32 *args);
#ifdef NON_MATCHING   /* first draft: registers/order differ */
/* 0x3B: puts effect args[1] on enemy args[0] */
s32 func_0065BCB0(u32 *args) {
    s16 n = *(s16 *)&args[0];
    s16 arg = *(s16 *)&args[2];
    s16 id = *(s16 *)&args[1];
    ItemSlot *e;
    Unk3614F0 *q;
    s32 k;
    s32 i;

    if (n < 0 || id < 0) {
        return 0;
    }
    e = func_005626B0(n + 4, id, arg);
    if (e == NULL) {
        return 0;
    }
    q = D_003614F0;
    for (k = 0; k < 0x40; k++, q++) {
        if (q->unk0 != 0 && q->unk4 == n) {
            for (i = 0; i < 4; i++) {
                if (q->unk4C[i] == 0) {
                    q->unk4C[i] = e->index;
                    return 0;
                }
            }
        }
    }
    return 0;
}
#endif

#include "message.h"

extern s8 D_0048BF50[];
extern u32 D_006E3510[];        /* the message when our character can't talk */
void func_00635780(s32 a);

/* Queue an event message. */
void func_005BF4C0(EventMsg *m) {
    D_003839B0[D_0023BD78].v[0] = m->v[0];
    D_003839B0[D_0023BD78].v[1] = m->v[1];
    D_003839B0[D_0023BD78].v[2] = m->v[2];
    D_003839B0[D_0023BD78].v[3] = m->v[3];
    D_003839B0[D_0023BD78].v[4] = m->v[4];
    D_003839B0[D_0023BD78].v[5] = m->v[5];
    D_003839B0[D_0023BD78].v[6] = m->v[6];
    D_003839B0[D_0023BD78].v[7] = m->v[7];
    D_0023BD78++;
    D_0023BD78 &= 0xF;
}

/* 0x62: a message (args[0..4]); a stock one when our character is in no state to (status 0x80) */
#ifndef VERSION_F2
s32 func_0065D090(u32 *args) {
    EventMsg m;

    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x80, 0x20)) {
        if (D_0048BF60.unk28 == 0) {
            args = D_006E3510;
            D_0048BF60.unkA7 = 1;
        } else {
            return 0;
        }
    }
    D_0048BF60.unk28 = 1;
    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x120, 0x140)) {
        D_0048BF60.unkA7 = 1;
    } else {
        D_0048BF60.unk28 = 1;
        m.v[0] = args[0];
        m.v[1] = args[1];
        m.v[2] = args[2];
        m.v[3] = args[3];
        m.v[4] = args[4];
        m.v[7] = 0;
        m.v[6] = 0;
        m.v[5] = 0;
        func_005BF4C0(&m);
    }
    if (D_0048BF60.unkA7 != 0) {
        func_00635780(0);
    }
    D_0048BF50[0] = 0;
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065D090(u32 *args) {
    u8 frame[0x20];
    s32 temp_v1;

    u32 *var_a0;

    var_a0 = args;
    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x30) {
        if (D_0048BF60.unk28 == 0) {
            var_a0 = D_006E3510;
            D_0048BF60.unkA7 = 1;
            goto block_4;
        }
        return 0;
    }
block_4:
    D_0048BF60.unk28 = 1;
    temp_v1 = FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0);
    if (temp_v1 & 0x140) {
        if (temp_v1 & 0x30) {
            FIELD(frame, s16, 0x10) = (s16)FIELD(var_a0, u32, 0);
            FIELD(frame, s16, 0x12) = (s16)FIELD(var_a0, s32, 4);
            FIELD(frame, s16, 0x14) = (s16)FIELD(var_a0, s32, 8);
            FIELD(frame, s16, 0x16) = (s16)FIELD(var_a0, s32, 0xC);
            FIELD(frame, s16, 0x18) = (s16)FIELD(var_a0, s32, 0x10);
            FIELD(frame, s16, 0x1E) = 0;
            FIELD(frame, s16, 0x1C) = 0;
            FIELD(frame, s16, 0x1A) = 0;
            func_005BF4C0((EventMsg *) (frame + 0x10));
        } else {
            D_0048BF60.unkA7 = 1;
        }
    } else {
        FIELD(frame, s16, 0x10) = (s16)FIELD(var_a0, u32, 0);
        FIELD(frame, s16, 0x12) = (s16)FIELD(var_a0, s32, 4);
        FIELD(frame, s16, 0x14) = (s16)FIELD(var_a0, s32, 8);
        FIELD(frame, s16, 0x16) = (s16)FIELD(var_a0, s32, 0xC);
        FIELD(frame, s16, 0x18) = (s16)FIELD(var_a0, s32, 0x10);
        FIELD(frame, s16, 0x1E) = 0;
        FIELD(frame, s16, 0x1C) = 0;
        FIELD(frame, s16, 0x1A) = 0;
        func_005BF4C0((EventMsg *) (frame + 0x10));
    }
    if (D_0048BF60.unkA7 != 0) {
        func_00635780(0);
    }
    *D_0048BF50 = 0;
    return 0;
}
#endif

/* if character kind args[0] is (args[1] 1) or isn't (0) one of the players */
s32 func_0065F770(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    u32 i;
    u8 v = *(u8 *)&args[1];
    u8 found = 0;

    D_0048BE70.unk78[CUR]++;
    for (i = 0; i < *(u32 *)&D_0023BE14; i++) {
        if (kind == D_00476DD0[i].unkB98) {
            found = 1;
            break;
        }
    }
    if ((v == 1 && found == 0) || (v == 0 && found == 1)) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}

void func_0065ACF0(void);

/* 0xE4: else (reached from the true branch: skip to the endif) */
s32 func_0065F2A0(u32 *args) {
    func_0065ACF0();
    return 2;
}

/* if our character is (args[1] != 0) or isn't kind args[0] */
s32 func_00661850(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (kind != D_00476DD0[D_0048BF60.unk1D].unkB98) {
            func_0065AAF0();
            return 2;
        }
    } else {
        if (kind == D_00476DD0[D_0048BF60.unk1D].unkB98) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}

#ifdef PLATFORM_PC
u8 func_00634640(DrawObjFull *p, s32 a);
#else
ret_u8 func_00634640(DrawObjFull *p, s32 a);   /* (returns u8, but this file saw s32: no masking) */
#endif

/* if character args[0] (4: ours) is (args[2] != 0) or isn't player args[1], and alive */
s32 func_00661320(u32 *args) {
    s32 n = args[0];
    u16 id = args[1];
    s32 v = args[2];

    if (n == 4) {
        n = D_0048BF60.unk1D;
    }
    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if ((u8)func_00634640(&D_00476DD0[n], 0) == 0 && id == D_00476DD0[n].unk1E2) {
            return 0;
        }
    } else {
        if ((u8)func_00634640(&D_00476DD0[n], 0) != 0 || id != D_00476DD0[n].unk1E2) {
            return 0;
        }
    }
    func_0065AAF0();
    return 2;
}

/* 0xE5: an if that's always true */
s32 func_0065F2C0(u32 *args) {
    D_0048BE70.unk78[CUR]++;
    return 0;
}

/* if bit args[0] of D_0048ADD0 is args[1] */
s32 func_0065F2F0(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 *w;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        w = &D_0048ADD0[n >> 5];
        if (!(*w & (1 << (n & 0x1F)))) {
            func_0065AAF0();
            return 2;
        }
    } else {
        w = &D_0048ADD0[n >> 5];
        if (*w & (1 << (n & 0x1F))) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}

/* if event flag args[0] is set and its D_0048ADD0 bit clear, is args[1] */
s32 func_0065F910(u32 *args);
#ifdef NON_MATCHING   /* and operand order in the flag tests */
s32 func_0065F910(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if ((D_0048AD90[n >> 5] & (1 << (n & 0x1F)))) {
            if ((D_0048ADD0[n >> 5] & (1 << (n & 0x1F)))) {
                func_0065AAF0();
                return 2;
            }
        } else {
            func_0065AAF0();
            return 2;
        }
    } else {
        if ((D_0048AD90[n >> 5] & (1 << (n & 0x1F))) && !(D_0048ADD0[n >> 5] & (1 << (n & 0x1F)))) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}
#endif

/* if D_0048BF60.unkBA compares with (byte) args[0] by (byte) args[1]: ==, !=, >=, <=, >, < */
s32 func_0065FB30(u32 *args) {
    u8 v = *(u8 *)&args[0];
    u8 op = *(u8 *)&args[1];

    D_0048BE70.unk78[CUR]++;
    switch (op) {
    case 0:
        if (D_0048BF60.unkBA == v) {
            return 0;
        }
        break;
    case 1:
        if (D_0048BF60.unkBA != v) {
            return 0;
        }
        break;
    case 2:
        if (D_0048BF60.unkBA >= v) {
            return 0;
        }
        break;
    case 3:
        if (D_0048BF60.unkBA <= v) {
            return 0;
        }
        break;
    case 4:
        if (D_0048BF60.unkBA > v) {
            return 0;
        }
        break;
    case 5:
        if (D_0048BF60.unkBA < v) {
            return 0;
        }
        break;
    }
    func_0065AAF0();
    return 2;
}

extern u8 D_0048BBE0[];        /* per item: who has it (player + 1) */
void func_00341B50(void);
void func_00341AB0(void);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);

/* Who says a message of this kind: 2 our character, 3 the item's holder (or us), 1 and 5 whether
   the item's holder (unkB99) ... */
#ifdef NON_MATCHING   /* the item holder's number is masked late */
u8 func_005BF590(s32 kind) {
    u8 n;
    u8 r = 0;

    switch (kind) {
    case 1:
    case 5:
        if (D_0035FFD0.item < 0) {
            return 0;
        }
        n = D_0048BBE0[D_0035FFD0.item];
        if (n == 0) {
            return 0;
        }
        if (*(u8 *)&(D_00476DD0 - 1)[n].unkB99 != 0) {
            r = 1;
        } else {
            return 0;
        }
        break;
    case 2:
        r = D_00476DD0[D_0048BF60.unk1D].unkB98;
        break;
    case 3:
        n = D_0048BBE0[D_0035FFD0.item];
        if (n == 0) {
            r = D_00476DD0[D_0048BF60.unk1D].unkB98;
        } else {
            r = (D_00476DD0 - 1)[n].unkB98;
        }
        break;
    }
    return r;
}
#endif

/* Show the next queued message, with the ones of the same exchange after it. */
void func_005BF6E0(s16 unused);
#ifdef NON_MATCHING   /* keeps registers across func_005BF590, which has to match first */
void func_005BF6E0(s16 unused) {
    s16 r = D_0023BD7C;
    s32 i;
    s16 k;

    D_0035FFD0.kind = D_003839B0[r].v[0];
    D_0035FFD0.a = D_003839B0[r].v[1];
    D_0035FFD0.b = D_003839B0[r].v[2];
    D_0035FFD0.who = D_003839B0[r].v[3];
    D_0035FFD0.who2 = D_0035FFD0.who;
    D_0035FFD0.item = D_003839B0[r].v[4];
    D_0023BD7C = r + 1;
    D_0023BD7C &= 0xF;
    D_0035FFD0.who = func_005BF590(D_0035FFD0.who);
    if (D_0035FFD0.kind == 3) {
        D_0035FFD0.kind = 1;
    }
    D_0048BF60.unk3B = 0;
    if (D_0035FFD0.kind != 0) {
        D_0048BF60.unk39 = 1;
        D_0048BF60.unk3B++;
        D_0048BF60.msgs[0][0] = D_0035FFD0.a;
        D_0048BF60.msgs[0][1] = D_0035FFD0.b;
        D_0048BF60.msgs[0][2] = D_0035FFD0.who;
        k = D_0023BD7C;
        for (i = 0; i < 0x10; i++) {
            if (k == D_0023BD78) {
                break;
            }
            if (D_003839B0[k].v[0] == 0) {
                break;
            }
            D_0048BF60.msgs[D_0048BF60.unk3B][0] = D_003839B0[k].v[1];
            D_0048BF60.msgs[D_0048BF60.unk3B][1] = D_003839B0[k].v[2];
            D_0048BF60.msgs[D_0048BF60.unk3B][2] = func_005BF590(D_003839B0[k].v[3]);
            k = (k + 1) & 0xF;
            D_0048BF60.unk3B++;
        }
        D_0023BD7C = k;
    }
    if (D_0035FFD0.kind == 3 || D_0035FFD0.kind == 1) {
        func_00341B50();
        func_006ABBA0();
    } else {
        func_00341AB0();
        func_006ABD70(D_0035FFD0.a, D_0035FFD0.b, 0, 0);
    }
}
#endif

void *memset(void *p, s32 c, u32 n);
s32 func_005BCEA0(s32 mode);
void func_001BA0F0(u32 color);
s32 func_001B9C30(s16 frames, u32 color);

/* After a message: its work cleared, func_005BCEA0(1), the fade reset. */
void func_005BDC20(void) {
    D_0048BF60.unk3A = 0;
    D_0048BF60.unk1E[0] = 0;
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    func_005BCEA0(1);
    func_001BA0F0(0xFF000000);
    func_001B9C30(1, 0xFF000000);
}

/* A message file's tables, found by func_005BD4C0. */
typedef struct {
    s32 unk0;           /* the file's word 0x20 */
    s32 n1;             /* 0x04: entries in t1 (0x18 bytes each) */
    s32 n2;             /* 0x08: in t2 (0x28 bytes) */
    s32 n3;             /* 0x0C: in t3 (0x28 bytes) */
    u8 *t1;             /* 0x10 */
    u8 *t2;             /* 0x14 */
    u8 *t3;             /* 0x18 */
    s32 unk1C;
} MsgFile;

/* past a table: a count, then count entries of size bytes (rounded down to words) */
#define MSG_SKIP(p, size)                \
    {                                    \
        c = *(s32 *)(p);                 \
        (p) += 4;                        \
        (p) += (c * (size)) & ~3;        \
    }

/* Find the tables in a message file. */
s32 func_005BD4C0(u8 *file, MsgFile *f) {
    s32 n;
    s32 i;
    s32 j;
    s32 c;

    f->unk0 = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n * 16) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x38);
        }
    }
    n = *(s32 *)file;
    f->n1 = n;
    file += 4;
    f->t1 = file;
    file += (n * 0x18) & ~3;
    MSG_SKIP(file, 0x24);
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    f->n2 = n;
    file += 4;
    f->t2 = file;
    file += (n * 0x28) & ~3;
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x30);
        }
    }
    f->n3 = *(s32 *)file;
    f->t3 = file + 4;
    return 0;
}

extern char D_0070A1E0[];       /* "data/edit/eve/r%03d/dm%02d%02d%c.bin" */
extern char D_0070A210[];       /* "dm%02d%02d%c.bin" */
extern s32 D_0023BD40;
extern u8 *D_0023BD50;          /* the loaded messages' data */
extern s32 D_0023BD54;
extern s32 D_0023BD58;
extern s32 D_0023BD5C;
extern s32 D_0023BD60;
extern s32 D_0023BD64;
extern s32 D_0023BD70;
s32 sprintf(char *s, const char *fmt, ...);
s32 func_0018D530(const char *name);
void func_0018D630(void *dst, const void *src, s32 n);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 size);
s32 func_001A96E0(const char *name, void *buf);
s32 func_005BD4C0(u8 *file, MsgFile *out);
s32 func_005BD280(MsgFile *src, MsgFile *acc);
void func_001D7260(s32 mode);

/* Append a message file's tables (src) to the ones gathered so far (acc): a table's closing
   entry (0xFFFF) is dropped first, and the new entries' indices (field 2) are moved past acc's. */
s32 func_005BD280(MsgFile *src, MsgFile *acc) {
    s32 base = acc->unk0;
    u8 *q;
    s32 i;
    s32 j;
    u8 *p;

    acc->unk0 = base + src->unk0;
    p = acc->t1 + acc->n1 * 0x18;
    if (acc->n1 != 0 && *(u16 *)(p - 0x16) == 0xFFFF) {
        p -= 0x18;
        acc->n1--;
    }
    for (i = 0; i < src->n1; i++, p += 0x18) {
        func_0018D630(p, src->t1 + i * 0x18, 0x18);
        if (*(u16 *)(p + 2) != 0xFFFF) {
            *(u16 *)(p + 2) += base;
        }
    }
    acc->n1 += src->n1;
    q = acc->t2 + acc->n2 * 0x28;
    if (acc->n2 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n2--;
    }
    for (j = 0; j < src->n2; j++, q += 0x28) {
        func_0018D630(q, src->t2 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n2 += src->n2;
    q = acc->t3 + acc->n3 * 0x28;
    if (acc->n3 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n3--;
    }
    for (j = 0; j < src->n3; j++, q += 0x28) {
        func_0018D630(q, src->t3 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n3 += src->n3;
    return 0;
}

/* Load the messages being shown (D_0048BF60.msgs: file dm<text><text><speaker>.bin each) and
   merge their tables in work memory. mode 0 uses unk4C/unk68's memory, 1 unk6C's. */
#ifdef NON_MATCHING   /* register allocation: the original keeps &acc.n1 in fp */
#ifndef VERSION_F2
s32 func_005BCEA0(s32 mode) {
    char name[0x80];
    MsgFile f;
    MsgFile acc;
    u8 *buf;
    u8 *p;
    u8 *q;
    s32 i;

    acc.unk0 = 0;
    acc.n1 = 0;
    acc.n2 = 0;
    acc.n3 = 0;
    if (mode == 0) {
        p = (u8 *)D_00306590.unk4C;
        acc.t1 = p;
        acc.t2 = p + 0x4000;
        acc.t3 = p + 0x8000;
        memset(p, 0, 0x3000);
    } else {
        q = D_00306590.unk6C;
        acc.t1 = p = q + 0x18000;
        acc.t2 = q + 0x19000;
        acc.t3 = q + 0x1A000;
        memset(p, 0, 0x3000);
    }
    for (i = 0; i < D_0048BF60.unk3B; i++) {
        if (mode != 0) {
            buf = D_00306590.unk6C;
        } else {
            buf = (u8 *)D_00306590.unk4C + 0x40000;
        }
        memset(name, 0, sizeof(name));
        if (D_00306590.unk17 == 0) {
            sprintf(name, D_0070A1E0, D_00306590.unk1A, D_0048BF60.msgs[i][0], D_0048BF60.msgs[i][1],
                    D_0048BF60.msgs[i][2] + 'a');
            if (func_001CFBB0(name, buf, 1, func_0018D530(name)) == 0) {
                continue;
            }
        } else {
            sprintf(name, D_0070A210, D_0048BF60.msgs[i][0], D_0048BF60.msgs[i][1], D_0048BF60.msgs[i][2] + 'a');
            if (func_001A96E0(name, buf) == 0) {
                continue;
            }
        }
        if (func_005BD4C0(buf, &f) == 0) {
            func_005BD280(&f, &acc);
        }
    }
    D_0023BD70 = 0;
    D_0035FFD0.unk14 = 0;
    D_0023BD64 = 0;
    D_0035FFD0.unk16 = 0;
    D_0023BD60 = 0;
    D_0035FFD0.unk18 = 0;
    D_0023BD5C = 0;
    D_0035FFD0.unk1C = 0;
    D_0023BD58 = 0;
    D_0035FFD0.unk20 = 0;
    D_0023BD54 = 0;
    D_0035FFD0.unk22 = 0;
    D_0023BD40 = 0;
    D_0035FFD0.unk2E = 0;
    D_0035FFD0.n2 = acc.n2;
    D_0035FFD0.n3 = acc.n3;
    D_0035FFD0.count = acc.unk0;
    if (mode == 0) {
        D_0023BD50 = p = D_00306590.unk68 + 0x40000;
        memset(p, 0, 0x18000);
    } else {
        D_0023BD50 = p = D_00306590.unk6C;
        memset(p, 0, 0x18000);
    }
    func_0018D630(p, acc.t1, acc.n1 * 0x18);
    if (acc.n1 != 0) {
        D_0023BD74 = (MsgCue *)p;
    } else {
        D_0023BD74 = NULL;
    }
    D_0023BD6C = (MsgAction *)(q = (u8 *)(((u32)p + acc.n1 * 0x60 + 3) & ~3));
    func_0018D630(q, acc.t2, acc.n2 * 0x28);
    p = (u8 *)(((u32)q + acc.n2 * 0xA0 + 3) & ~3);
    func_0018D630(p, acc.t3, acc.n3 * 0x28);
    if (acc.n3 != 0) {
        D_0023BD68 = (MsgCall *)p;
    } else {
        D_0023BD68 = NULL;
    }
    func_001D7260(mode);
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005BCEA0(s32 mode) {
    u8 frame[0x160];
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_s1;
    s32 var_s3;
    u8 *temp_a0;
    u8 *var_s2;
    u8 *var_s2_2;
    u8 *temp_v0;

    u8 *temp_v0_2;

    FIELD(frame, s32, 0xA0) = 0;
    FIELD(frame, s32, 0xA4) = 0;
    FIELD(frame, s32, 0xA8) = 0;
    FIELD(frame, s32, 0xAC) = 0;
    if (mode == 0) {
        FIELD(frame, s32, 0xB0) = D_00306590.unk4C;
        FIELD(frame, u8 *, 0xB4) = (u8 *)(D_00306590.unk4C + 0x4000);
        FIELD(frame, u8 *, 0xB8) = (u8 *)(D_00306590.unk4C + 0x8000);
        memset((u8 *) D_00306590.unk4C, 0, 0x3000);
    } else {
        temp_a0 = D_00306590.unk6C + 0x18000;
        FIELD(frame, s32, 0xB0) = (s32)temp_a0;
        FIELD(frame, u8 *, 0xB4) = D_00306590.unk6C + 0x19000;
        FIELD(frame, u8 *, 0xB8) = D_00306590.unk6C + 0x1A000;
        memset(temp_a0, 0, 0x3000);
    }
    var_s3 = 0;
    while (var_s3 < (s32)D_0048BF60.unk3B) {
        if (mode != 0) {
            var_s2 = D_00306590.unk6C;
        } else {
            var_s2 = (u8 *)(D_00306590.unk4C + 0x40000);
        }
        memset((frame + 0xE0), 0, 0x80);
        if (D_00306590.unk17 == 0) {
            temp_v0 = (u8 *)&D_0048BF60 + (var_s3 * 3);
            sprintf((char *)(frame + 0xE0), D_0070A1E0, D_00306590.unk1A, FIELD(temp_v0, u8, 0x66), FIELD(temp_v0, u8, 0x67), FIELD(temp_v0, u8, 0x68) + 0x61);
            if (func_001CFBB0((const char *)(frame + 0xE0), var_s2, 1, 0) != 0) {
                goto block_12;
            }
        } else {
            temp_v0_2 = (u8 *)&D_0048BF60 + (var_s3 * 3);
            sprintf((char *)(frame + 0xE0), D_0070A210, FIELD(temp_v0_2, u8, 0x66), FIELD(temp_v0_2, u8, 0x67), FIELD(temp_v0_2, u8, 0x68) + 0x61);
            if (func_001A96E0((const char *)(frame + 0xE0), var_s2) != 0) {
block_12:
                if (func_005BD4C0(var_s2, (MsgFile *)(frame + 0xC0)) == 0) {
                    func_005BD280((MsgFile *)(frame + 0xC0), (MsgFile *)(frame + 0xA0));
                }
            }
        }
        var_s3 += 1;
    }
    D_0023BD70 = NULL;
    D_0035FFD0.unk14 = 0;
    D_0023BD64 = 0;
    D_0035FFD0.unk16 = 0;
    D_0023BD60 = 0;
    D_0035FFD0.unk18 = 0;
    D_0023BD5C = 0;
    D_0035FFD0.unk1C = 0;
    D_0023BD58 = NULL;
    D_0035FFD0.unk20 = 0;
    D_0023BD54 = 0;
    D_0035FFD0.unk22 = 0;
    D_0023BD40 = 0;
    D_0035FFD0.unk2E = 0;
    D_0035FFD0.n2 = (s16)FIELD(frame, s32, 0xA8);
    D_0035FFD0.n3 = (s16)FIELD(frame, s32, 0xAC);
    D_0035FFD0.count = FIELD(frame, s32, 0xA0);
    if (mode == 0) {
        var_s2_2 = D_00306590.unk68 + 0x40000;
        D_0023BD50 = var_s2_2;
        memset(var_s2_2, 0, 0x18000);
    } else {
        var_s2_2 = D_00306590.unk6C;
        D_0023BD50 = var_s2_2;
        memset(var_s2_2, 0, 0x18000);
    }
    func_0018D630((s8 *) var_s2_2, (s8 *)FIELD(frame, s32, 0xB0), FIELD(frame, s32, 0xA4) * 0x18);
    temp_a0_2 = FIELD(frame, s32, 0xA4);
    if (temp_a0_2 != 0) {
        D_0023BD74 = (MsgCue *) var_s2_2;
    } else {
        D_0023BD74 = NULL;
    }
    temp_s1 = (s32)(var_s2_2 + (temp_a0_2 * 0x60) + 3) & ~3;
    D_0023BD6C = (MsgAction *) temp_s1;
    func_0018D630((s8 *) temp_s1, (s8 *)FIELD(frame, u8 *, 0xB4), FIELD(frame, s32, 0xA8) * 0x28);
    temp_s0 = (temp_s1 + (FIELD(frame, s32, 0xA8) * 0xA0) + 3) & ~3;
    func_0018D630((s8 *) temp_s0, (s8 *)FIELD(frame, u8 *, 0xB8), FIELD(frame, s32, 0xAC) * 0x28);
    if (FIELD(frame, s32, 0xAC) != 0) {
        D_0023BD68 = (MsgCall *) temp_s0;
    } else {
        D_0023BD68 = NULL;
    }
    func_001D7260(mode);
    return 0;
}
#endif
#endif

void func_005BF080(void);
void func_005BF2A0(void);
void func_005BF200(void);
void func_001BA180(void);
void func_005BF480(void);

/* Once a frame while a message is up. */
void func_005BDC80(void) {
    func_005BF080();
    func_005BF2A0();
    func_005BF200();
    func_001BA180();
    func_005BF480();
    if (D_00306590.unkC != 0) {
        D_0035FFD0.frames += 2;
    } else {
        D_0035FFD0.frames += 1;
    }
}

/* The cue's effect, from the room's dm file. */
typedef struct {
    s32 unk0;
    s32 index;          /* 0x04 */
    s16 dur;            /* 0x08 */
    s16 unkA;
    s32 unkC;
    s32 *data;          /* 0x10: offsets in the dm file */
} MsgFx;

extern MsgFx D_0070E530;
extern u8 *D_0023A950[2];
void func_001B3720(s32 a, s32 b, u8 *c, s16 d, s32 e, u8 *f);

/* Start the current cue's effect when its time comes. */
#ifdef NON_MATCHING   /* register allocation */
void func_005BF080(void) {
    MsgCue *e = D_0023BD74;
    u16 t;
    u16 now;
    u8 *base;
    s32 *tab;
    u8 **pp;
    s32 n;
    s32 i;

    if (e == NULL) {
        return;
    }
    now = D_0035FFD0.frames;
    t = e->time;
    if (D_00306590.unkC != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = D_00306590.unk6C + 0x10000;
        tab = (s32 *)(base + 4);
        memset(&D_0070E530, 0, sizeof(D_0070E530));
        if (*tab != 0) {
            D_0070E530.dur = GAME(e->dur / 2, D_00306590.unkC != 0 ? e->dur / 2 : e->dur);
            D_0070E530.index = e->fx;
            D_0070E530.data = (s32 *)(base + tab[D_0070E530.index * 2]);
            n = tab[D_0070E530.index * 2 + 1];
            pp = &D_0023A950[n - 1];
            for (i = 0; i < n; i++) {
                func_001B3720(0, 0, *pp + i * 0x16, D_0070E530.dur, 0x18, base + D_0070E530.data[i]);
            }
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    D_0023BD74 = e;
}
#endif

extern u8 *D_0023A948[2];

/* The same from the room's speech data. */
void func_005BEC50(void);
#ifdef NON_MATCHING   /* register allocation, like func_005BF080 */
void func_005BEC50(void) {
    MsgCue *e = D_0023BD74;
    u16 t;
    u16 now;
    u8 *base;
    s32 *tab;
    u8 **pp;
    s32 n;
    s32 i;

    if (e == NULL) {
        return;
    }
    now = D_0035FFD0.frames;
    t = e->time;
    if (D_00306590.unkC != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = D_00306590.speech;
        tab = (s32 *)(base + 4);
        memset(&D_0070E530, 0, sizeof(D_0070E530));
        if (*tab != 0) {
#ifdef VERSION_F2
            D_0070E530.dur = D_00306590.unkC != 0 ? e->dur / 2 : e->dur;
#else
            D_0070E530.dur = e->dur / 2;
#endif
            D_0070E530.index = e->fx;
            D_0070E530.data = (s32 *)(base + tab[D_0070E530.index * 2]);
            n = tab[D_0070E530.index * 2 + 1];
            pp = &D_0023A948[n - 1];
            for (i = 0; i < n; i++) {
                func_001B3720(0, 0, *pp + i * 0x16, D_0070E530.dur, 0x18, base + D_0070E530.data[i]);
            }
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    D_0023BD74 = e;
}
#endif


extern u8 D_00470090[];
void func_001BA160(MsgAction *e);

/* Do the actions whose time has come. */
void func_005BF2A0(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n2; i++, e++) {
        now = D_0035FFD0.frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 0x10; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                D_003AEF50[0].unk1C = e->a[0];
                D_003AEF50[0].unk1C |= e->a[1] << 16;
                D_003AEF50[0].unk20 = e->b[0];
                D_003AEF50[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                func_001BA160(e);
            }
        }
    }
}

extern MsgWork *D_0023BE7C;

/* The same while a message plays in a room change (through D_0023BE7C). */
void func_005BEAE0(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n2; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 0x10; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                D_003AEF50[0].unk1C = e->a[0];
                D_003AEF50[0].unk1C |= e->a[1] << 16;
                D_003AEF50[0].unk20 = e->b[0];
                D_003AEF50[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                func_001BA160(e);
            }
        }
    }
}

void func_001B9060(s32 arg);

/* Start the vibrations whose time has come. */
void func_005BF200(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n3; i++, e++) {
        now = D_0035FFD0.frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            func_001B9060(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* The same while a message plays in a room change. */
void func_005BEDD0(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n3; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            func_001B9060(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* Count the cue effect down. */
void func_005BF480(void) {
    MsgFx *fx = &D_0070E530;
    s16 d;

    if (D_0070E530.dur != 0) {
        d = fx->dur - 1;
        fx->dur = d;
        if (d <= 0) {
            fx->dur = 0;
            fx->data = NULL;
        }
    }
}

/* Room table entry [args[0]][args[1]] = the difficulty's value args[2] (< 100), or the script's
   own table's (100 and up). */
typedef struct {
    u16 v[0x10];
} DiffVals;

extern DiffVals D_006E36D0[];
extern u16 D_00472F90[0x80][0x18];
s32 func_0065FD70(s32 *args) {
    s32 a = args[0];
    s32 b = args[1];
    s32 v = args[2];

    if (v < 100) {
        D_00472F90[a][b] = D_006E36D0[D_0048BF60.unkBA].v[v & 0xF];
    } else {
        D_00472F90[a][b] =
            ((s32 *)(*(s32 *)(D_00306590.script + 0x34) + (D_0048BF60.unkBA << 6)))[(v - 100) & 0xF];
    }
    return 0;
}

/* Sets bit args[1] of entry args[0]'s flags. */
#include "job.h"
extern void (*D_006D67A0[])(Job *j);      /* the jobs' functions by kind (us) */
extern void (*D_006D67D0[])(Job *j);      /* (the other players, offline) */
s32 func_001AF4D0(void);
void func_00588D30(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);

/* Script op: start job args[1] of kind args[0] for us (offline: for player 1 or 2 when they
   are "us") with args[2..6], unless it runs already. */
extern void (*D_006D66F0[])(Job *j); /* the room's job, by room */

extern void (*D_006D5CD0[])(Job *j);   /* room 1's jobs, by kind */
extern void (*D_006D5D30[])(Job *j);   /* the same, another player's online */

DrawObjFull *func_006350A0(DrawObjFull *o);
void func_005405F0(s32 id, s32 on, u8 player);

/* Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in
   action 0x16 with object 0x1D (of type 1). */
void func_00571D30(Job *j) {
    s32 *args = j->args;
    DrawObjFull *h;
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 8; i++) {
        o = &D_00476DD0[i];
        h = func_006350A0(o);
        if (o->active == 0 || o->kind != D_0048BF60.unk1D) {
            continue;
        }
        func_005405F0(args[1], 0, j->player);
        if (o->unkB98 == 1 && o->unk54F == 0x16 && h->type == 1 && h->unkBB4 == 0x1D) {
            func_005405F0(args[1], 1, j->player);
        }
    }
}

void *func_00543800(void *owner, void *fn);
void func_005D3F50(void *t);
u8 func_00551690(u8 model);
u16 func_001ADEF0(s32 n);
void func_001B6FD0(f32 *pos, s32 sound);
void func_00588E30(Job *j);

/* What room 1's jobs keep in their args. */
typedef struct {
    u8 unk0[8];
    u8 part;            /* 0x08: (args[2]) */
    u8 unk9[0x18 - 9];
    u8 *task;           /* 0x18 */
    u8 unk1C[0x28 - 0x1C];
    u8 n;               /* 0x28: tasks started */
    u8 n2;              /* 0x29 */
} JobRoom1;

/* Room 1's job kind 0x12: starts func_005D3F50 for room part args[2], then every 90 frames
   pokes it (0x10) and plays sound 0x73 or 0x74; step 2 ends the job. */
void func_00573CD0(Job *j) {
    JobRoom1 *d = (JobRoom1 *)j->args;
    u8 *t;

    switch (j->step) {
    case 0:
        j->step++;
        d->n = 0;
        d->n2 = 0;
        if ((t = func_00543800(j, func_005D3F50)) != NULL) {
            t[6] = func_00551690(d->part);
            t[4] = 0;
            d->task = t;
            d->n++;
        }
        break;
    case 1:
        if ((D_0048AD90[0] & 2) == 1) {
            j->step++;
            break;
        }
        if (++j->count == 0x5A) {
            j->count = 0;
            *(u16 *)(d->task + 0x10) = 1;
            func_001B6FD0(NULL, (func_001ADEF0(1) & 0xFFFF & 1) + 0x73);
        }
        break;
    case 2:
        func_00588E30(j);
        break;
    }
}

/* Room 1's (and 2's) job: by its kind, the online version for another player's. */
void func_005707C0(Job *j) {
    if (func_001AF4D0() == 1 && j->player != 0) {
        D_006D5D30[j->kind](j);
        return;
    }
    D_006D5CD0[j->kind](j);
}

/* Script op: start job args[1] (kind args[0]) running the room's function with args[2..6],
   unless it runs. */
s32 func_0065EF50(u32 *args);
#ifdef NON_MATCHING   /* the original compares with slti at (as func_0065F070), ours with sltiu v0 */
s32 func_0065EF50(u32 *args) {
    s32 p = 0;
    u8 slot;
    u8 kind;
    Job *j;
    s32 me;

    if (func_001AF4D0() == 1) {
        me = D_0048BF60.unk1D;
        if (me != 0) {
            if (me >= 3) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &D_00387670[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    func_00588D30(slot, kind, D_006D66F0[D_00306590.unk1A], D_0048BF60.unk1D);
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}
#endif

s32 func_0065F070(u32 *args);
#ifdef NON_MATCHING   /* the original compares with sltiu at (an expanded bgeu) after a nop; registers differ */
s32 func_0065F070(u32 *args) {
    u32 p = 0;
    u8 slot;
    u8 kind;
    Job *j;
    u32 me;

    if (func_001AF4D0() == 1) {
        me = D_0048BF60.unk1D;
        if (me != 0) {
            if (me >= 3) {
                return 0;
            }
            p = me;
        }
    }
    slot = *(u8 *)&args[1];
    j = &D_00387670[p][slot];
    kind = *(u8 *)&args[0];
    if (j->active != 0) {
        return 0;
    }
    memset(j, 0, sizeof(Job));
    if (p == 0) {
        func_00588D30(slot, kind, D_006D67A0[kind], D_0048BF60.unk1D);
    } else {
        func_00588D30(slot, kind, D_006D67D0[kind], D_0048BF60.unk1D);
    }
    j->args[0] = args[2];
    j->args[1] = args[3];
    j->args[2] = args[4];
    j->args[3] = args[5];
    j->args[4] = args[6];
    return 0;
}
#endif

extern u16 D_0048AFB0[][6];

s32 func_0065FEC0(s32 *args);
#ifdef NON_MATCHING   /* the constant 1's register */
s32 func_0065FEC0(s32 *args) {
    D_0048AFB0[args[0]][5] |= 1 << args[1];
    return 0;
}
#endif

void func_00540620(s32 row, s32 bit, s32 col);
void func_00540670(s32 row, s32 bit, s32 col);
void func_005406B0(s32 row, s32 bit, s32 col);
void func_00540700(s32 row, s32 bit, s32 col);

/* Flag word bits (D_0048AFB0, column 0): set, clear, and set/clear telling the others. */
s32 func_0065C220(s32 *args);
#ifdef NON_MATCHING   /* args[1] is read through args + 1 first */
s32 func_0065C220(s32 *args) {
    func_00540670(args[0], args[1], 0);
    return 0;
}
#endif

s32 func_0065C250(s32 *args);
#ifdef NON_MATCHING   /* args[1] is read through args + 1 first */
s32 func_0065C250(s32 *args) {
    func_00540620(args[0], args[1], 0);
    return 0;
}
#endif

s32 func_0065C280(s32 *args);
#ifdef NON_MATCHING   /* args[1] is read through args + 1 first */
s32 func_0065C280(s32 *args) {
    func_005406B0(args[0], args[1], 0);
    return 0;
}
#endif

s32 func_0065C2B0(s32 *args);
#ifdef NON_MATCHING   /* args[1] is read through args + 1 first */
s32 func_0065C2B0(s32 *args) {
    func_00540700(args[0], args[1], 0);
    return 0;
}
#endif

extern u16 D_0048AFB0[][6];

/* if flag word args[0]'s bit args[1] (column 0) is args[2] */
s32 func_0065EA10(u32 *args);
#ifdef NON_MATCHING   /* the bit test's and takes its operands the other way round */
s32 func_0065EA10(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (!((1 << bit) & D_0048AFB0[row][0])) {
            func_0065AAF0();
            return 2;
        }
    } else {
        if ((1 << bit) & D_0048AFB0[row][0]) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}
#endif

extern u16 D_0048BF28[8];
extern s16 D_0048BF18[8];

/* Script op: entry args[2] (of 8) of a table: args[1] (| 0x8000 with args[0]) and args[3]. */
s32 func_0065C300(s32 *args) {
    s32 f = args[0];
    s32 a = args[1];
    u32 i = args[2];
    s32 w = args[3];
    u16 v;

    if (i >= 8) {
        return 0;
    }
    v = a;
    if (f != 0) {
        v |= 0x8000;
    }
    D_0048BF28[i] = v;
    D_0048BF18[i] = w;
    return 0;
}

/* For the players playing character args[0]: their 3-byte state in the scene (0x280) = {0,
   args[1], args[2]}; when that's us, a flag for the script. */
#ifndef VERSION_F2
s32 func_0065D270(u32 *args) {
    u8 kind;
    u8 me;
    s32 i;
    u8 b;
    u8 c;
    DrawObjFull *p;
    u8 *s;

    kind = args[0];
    b = args[1];
    c = args[2];
    me = D_0048BF60.unk1D;

    for (i = 0; i < 4; i++) {
        p = &D_00476DD0[i];
        if (kind == p->unkB98) {
            s = (u8 *)D_0048AC10 + i * 3;
            s[0x280] = 0;
            s[0x281] = b;
            s[0x282] = c;
            if (me == p->kind) {
                D_0048BE70.unkE0 = 1;
            }
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065D270(u32 *args) {
    s32 var_a7;
    s32 var_v0;
    u8 *temp_a2;

    u8 *temp_v0;

    var_a7 = 0;
    var_v0 = 0 * 0x10;
    do {
        temp_a2 = (u8 *)D_00476DD0 + ((var_v0 + var_a7) << 8);
        if (FIELD(args, u8, 0) == FIELD(temp_a2, u8, 0xBB0)) {
            temp_v0 = (u8 *)(u8 *)&D_0048AC10 + (var_a7 * 3);
            FIELD(temp_v0, s8, 0x280) = 0;
            FIELD(temp_v0, u8, 0x281) = (u8)FIELD(args, u8, 4);
            FIELD(temp_v0, u8, 0x282) = (u8)FIELD(args, u8, 8);
            if (D_0048BF60.unk1D == FIELD(temp_a2, u8, 3)) {
                *D_0048BF50 = 1;
            }
        }
        var_a7 += 1;
        var_v0 = var_a7 * 0x10;
    } while (var_a7 < 4);
    return 0;
}
#endif

void func_005C1AC0(DrawObjFull *p, u8 slot);

/* Gives the player playing character 7 (if she has item 0x19D) args[1] of item args[0]
   (0x12C-0x12E), up to 3 in all. */
s32 func_00662BB0(u32 *args);
#ifdef NON_MATCHING   /* first draft: registers */
s32 func_00662BB0(u32 *args) {
    s32 n = 0;
    u8 has = 0;
    s32 count = args[1];
    u16 id = args[0];
    s32 who = -1;
    DrawObjFull *p;
    s32 i;
    s32 k;
    ItemSlot *e;
    u16 it;
    u8 slot;

    if (count == 0) {
        return 0;
    }
    if (id < 0x12C || id >= 0x12F) {
        return 0;
    }
    for (i = 0, p = D_00476DD0; i < *(s32 *)&D_0023BE14; i++, p++) {
        if (p->active != 0 && p->unkB98 == 7) {
            who = i;
            for (k = 0; k < 0x20; k++) {
                if ((slot = p->unkC88[k]) != 0) {
                    it = D_003967D0[slot].unk6;
                    if (it == 0x19D) {
                        has = 1;
                    } else if (id == it) {
                        n++;
                    }
                }
            }
            break;
        }
    }
    if (who < 0 || has == 0 || n >= 3) {
        return 0;
    }
    if (count + n >= 4) {
        count = 3 - n;
    }
    for (k = 0; k < count; k++) {
        e = func_005626B0(who, id, 1);
        if (e == NULL) {
            return 0;
        }
        func_005C1AC0(p, e->index);
    }
    return 0;
}
#endif

/* Adds (args[1], args[2]) to room args[0]'s 4 pairs (in the first free one). */
typedef struct {
    u16 a;
    u16 b;
} RoomPair;

extern RoomPair D_0048A010[][4];

s32 func_0065DE30(u32 *args);
#ifdef NON_MATCHING   /* registers, the room offset recomputed */
s32 func_0065DE30(u32 *args) {
    s32 room = args[0];
    u16 a = args[1];
    u16 b = args[2];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_0048A010[room][i].a == 0xFFFF && D_0048A010[room][i].b == 0xFFFF) {
            D_0048A010[room][i].a = a;
            D_0048A010[room][i].b = b;
            break;
        }
    }
    return 0;
}
#endif

/* NPCs by model id: ids from 200 are the room's (D_0048BE80[id] + 200). */
extern u8 D_0048BE80[];
void func_00652820(u32 id);
void func_00652540(u16 id, s32 a, f32 *pos, u16 b);
void func_00652610(u16 id, s32 a, s32 flags);

s32 func_0065D480(u32 *args) {
    D_0048BF60.unk60 = 1;
    return 0;
}

s32 func_0065DA70(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = D_0048BE80[id] + 200;
    }
    func_00652820(id);
    return 0;
}

/* A sound at (args[2..4]). */
s32 func_0065DAB0(u32 *args) {
    s32 id = *(u16 *)args;
    f32 pos[3];
    s32 a;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    a = args[1];
    pos[0] = (s32)args[2];
    pos[1] = (s32)args[3];
    pos[2] = (s32)args[4];
    func_00652540(id, a, pos, args[5]);
    return 0;
}

s32 func_0065DB30(u16 *args);
#ifdef NON_MATCHING   /* args[1]'s address is made in both paths */
s32 func_0065DB30(u16 *args) {
    s32 id = args[0];

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    func_00652610(id, *(s32 *)(args + 2), 0x40000000);
    return 0;
}
#endif

s32 func_0065DB90(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    func_00652610(id, -1, 0x40000008);
    return 0;
}

s32 func_0065DBF0(u32 *args) {
    s32 id = *(u16 *)args;

    if (id >= 200) {
        id = (u16)(D_0048BE80[id] + 200);
    }
    func_00652610(id, -1, (args[1] != 0 ? 0x80000000 : 0x40000000) | 0x10);
    return 0;
}

extern s8 D_0048AF30[];

s32 func_0065DC50(u32 *args) {
    D_0048AF30[args[0]] = args[1];
    return 0;
}

/* Script variable args[0] (0-3, at 0xC8) = args[1] */
s32 func_00660740(u32 *args) {
    s32 i = args[0];

    if ((u32)i > GAME(3, 7)) {
        return 0;
    }
    (&D_0048BE70.unkC8)[i] = args[1];
    return 0;
}

s32 func_006609A0(u32 *args) {
    s32 i;

    for (i = GAME(3, 7); i >= 0; i--) {
        (&D_0048BE70.unkC8)[i] = 0;
    }
    return 0;
}

void func_00687E60(s32 a, s32 on);

s32 func_006609D0(u32 *args) {
    func_00687E60(args[0], 1);
    return 0;
}

s32 func_00660A00(u32 *args) {
    func_00687E60(args[0], 0);
    return 0;
}

/* The scene's bytes 0x294-0x295 (in D_0048AC10). */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xE];
} Scene294;

extern Scene294 D_0048AEA4;

/* Byte 0x295 = args[0]; when it changes, byte 0x294 = 0xFF. */
s32 func_00660A30(u32 *args) {
    if (D_0048AEA4.unk1 != args[0]) {
        D_0048AEA4.unk1 = args[0];
        D_0048AEA4.unk0 = 0xFF;
    }
    return 0;
}

#include "zone.h"

void func_00593FA0(Zone *z);

/* The zones of kind 0 and 2 with id args[0]: flag 0x73 (kind 0) or 0x72 (kind 2) set and
   0x74 = args[1] << 12 | args[2]. */
s32 func_0065C570(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 a = args[1];
    s32 b = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk73 = 1;
                GAME(*(u16 *)&z->unk74, FIELD(z, u16, 0x6A)) = (a << 12) | b;
            }
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk72 = 1;
                GAME(*(u16 *)&z->unk74, FIELD(z, u16, 0x6A)) = (a << 12) | b;
            }
        }
    }
    return 0;
}

/* The zones of kind 0 and 2 with id args[0]: 0x68 (unk5A[7]) = args[1]. */
s32 func_0065CF50(u32 *args) {
    Zone *z;
    s32 id = args[0];
    u16 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk5A[7] = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

void func_00685140(s32 n);

/* Runs the script routines of the kind-11 zones that ask for it. */
void func_00551D40(void) {
    Zone *z;

    if (D_0023BD88 != 0x80) {
        for (z = D_0023BD90; z != NULL; z = z->next) {
            if (z->kind == 11 && z->unk4C == 1) {
                func_00685140(z->unk48);
            }
        }
    }
}

/* The zone of kind 0 or 2 with id `id` (the last one first), or NULL. */
void *func_00551820(u8 id) {
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

/* The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one
   first), or NULL. */
Zone *func_005518B0(u8 id, u8 sub) {
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                return z;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id && *(s32 *)&z->unk50 == sub) {
                return z;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return NULL;
}

void func_00683A80(u8 id);

/* The zones of kind 0 with id args[0], and of kind 2 (when unk50 is set): unk71 = args[1],
   and func_00683A80 on their id. */
s32 func_0065E880(u32 *args) {
    Zone *z;
    s32 id;
    u8 v;

    id = args[0];
    v = *(u8 *)&args[1];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk71 = v;
                func_00683A80(*(u8 *)&z->u.id);
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id) {
                z->unk71 = v;
                if (*(s32 *)&z->unk50 != 0) {
                    func_00683A80(*(u8 *)&z->u.id);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

extern u8 D_006E3860[][4];      /* by difficulty: which of four choices, by a random 0-3 */
extern u8 D_0048C01A[];         /* the difficulty */
extern u8 D_0048AEA9[];         /* (in D_0048AC10) how many of ids are set */
typedef struct {
    u8 unk0[0x11F2];
    u16 ids[8];         /* 0x11F2: (of the zones func_00661040 armed) */
} SceneArmed;           /* (D_0048AC10's view here) */
u16 func_001ADEF0(s32 n);
s32 func_001AF540(DrawObjFull *o);

/* The kind-5 zone with id args[0] armed with one of args[1..4] (picked at random by the
   difficulty's table): none when it's -1, already among the scene's (up to 8) or meant for
   another character (high half: 8 any). */
#ifndef VERSION_F2
s32 func_00661040(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 c[4];
    s32 *e;
    s32 i;
    u32 k;

    c[0] = args[1];
    c[1] = args[2];
    c[2] = args[3];
    c[3] = args[4];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    if (func_001AF540(&D_00476DD0[D_0048BF60.unk1D]) == 0) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id != id) {
                z = z->next;
            } else {
                if (D_0048AEA9[0] >= 8) {
                    return 0;
                }
                e = &c[D_006E3860[D_0048C01A[0]][func_001ADEF0(2) & 3]];
                if (*e == -1) {
                    return 0;
                }
                for (i = 0; i < D_0048AEA9[0]; i++) {
                    if (((SceneArmed *)D_0048AC10)->ids[i] == *(u16 *)e) {
                        return 0;
                    }
                }
                k = (*e & 0xFFFF0000) >> 16;
                if (k != 8 && k != D_00476DD0[D_0048BF60.unk1D].unkB98) {
                    return 0;
                }
                func_00593FA0(z);
                z->on = 1;
                z->unk32--;
                z->unk52 = *(u16 *)e | 0x4000;
                return 0;
            }
        } else {
            z = z->next;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00308096;
void func_005A8D50(Zone *z);

s32 func_00661040(u32 *args) {
    u8 frame[0x40];
    Zone *var_s1;
    s32 temp_a1;
    s32 var_a3;
    u32 temp_a1_2;
    u32 temp_s0;

    u8 *temp_v1;

    temp_s0 = FIELD(args, u32, 0);
    FIELD(frame, s32, 0x30) = FIELD(args, s32, 4);
    FIELD(frame, s32, 0x34) = FIELD(args, s32, 8);
    FIELD(frame, s32, 0x38) = FIELD(args, s32, 0xC);
    FIELD(frame, s32, 0x3C) = FIELD(args, s32, 0x10);
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    if (func_001AF540(&D_00476DD0[D_0048BF60.unk1D]) == 0) {
        return 0;
    }
    var_s1 = D_0023BD90;
loop_24:
    if (var_s1 == NULL) {
        return 0;
    }
    if (var_s1->kind == 5) {
        if (var_s1->u.id != temp_s0) {
            var_s1 = var_s1->next;
            goto loop_24;
        }
        temp_v1 = (u8 *)((D_0048BF60.unkBA * 4) + (s32)frame);
        temp_a1 = FIELD(temp_v1, s32, 0x30);
        if (temp_a1 == -1) {
            return 0;
        }
        var_a3 = 0;
loop_14:
        if (var_a3 >= (s32) *D_0048AEA9) {
            temp_a1_2 = (u32)(temp_a1 & 0xFFFF0000) >> 0x10;
            if ((temp_a1_2 != 8) && (temp_a1_2 != FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0))) {
                return 0;
            }
            if (var_s1->on == 0) {
                if (F2_D_00308096 != 0) {
                    func_005A8D50(var_s1);
                }
            }
            func_00593FA0(var_s1);
            var_s1->on = 1;
            var_s1->unk32 -= 1;
            var_s1->unk52 = (u16)FIELD(temp_v1, s16, 0x30) | 0x4000;
            return 0;
        }
        if (FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_a3 * 2)), u16, 0x12F6) == (u16)FIELD(temp_v1, s16, 0x30)) {
            return 0;
        }
        var_a3 += 1;
        goto loop_14;
    }
    var_s1 = var_s1->next;
    goto loop_24;
}
#endif

void func_005A8D50(Zone *z);

/* The kind-5 zones with id args[0]: armed (unk3C) with args[1..3]. */
s32 func_00660B40(u32 *args) {
    Zone *z;
    s32 id;
    u16 b;
    u16 a;
    u16 c;

    id = args[0];
    a = args[1];
    b = args[2];
    c = args[3];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
                func_005A8D50(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* The kind-5 zones with id args[0]: armed (unk3C) with args[1], byte 0x6E set. */
s32 func_00661250(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;

    id = args[0];
    v = args[1];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                z->on = 1;
                z->unk50 = v;
                ((u8 *)&z->unk6C)[2] = 1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* The kind-5 zones with id args[0]: armed (unk3C) afresh, with args[1] and args[2]. */
s32 func_0065CA10(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s16 w;

    id = args[0];
    v = args[1];
    w = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                z->on = 1;
                z->unk50 = v;
                GAME(z->unk6A, FIELD(z, s16, 0x68)) = w;
                GAME(*(s16 *)&z->unk6C, FIELD(z, s16, 0x6A)) = 0;
                z->unk74 = -1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* The kind-5 zones with id args[0]: armed (unk3C), with args[1] for its slot args[2] & 7. */
s32 func_00660A70(u32 *args) {
    Zone *z;
    s32 id;
    u16 v;
    s32 slot;

    id = args[0];
    v = args[1];
    slot = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                slot &= 7;
                z->on = 1;
                z->unk50 = v;
                GAME(z->unk59, FIELD(z, u8, 0x6D)) |= 1 << slot;
                GAME(z->unk5A[slot], FIELD(z, u16, 0x58 + slot * 2)) = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

s32 func_00652370(s32 model, s32 x, s32 y, s32 z);

/* The NPC of model args[0] placed at (args[1..3]). */
s32 func_0065D990(u32 *args) {
    u32 id = args[0];

    if (id >= 200) {
        id = D_0048BE80[id] + 200;
    }
    func_00652370(id, args[1], args[2], args[3]);
    return 0;
}

extern u32 D_0048BBC0[];

/* Enemy group args[0] on: its sets are placed from now on (its bit in D_0048BBC0; things.c). */
s32 func_00662380(u32 *args) {
    u32 n = args[0];

    D_0048BBC0[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

void func_00578AA0(u8 a, u8 b, u8 c);

s32 func_00662460(u32 *args) {
    func_00578AA0(args[0], args[1], args[2]);
    return 0;
}

s32 func_001AF440(s32 room);


/* if every player still in the game is in room args[0] (args[1] 1) / none is (args[1] 0);
   false when nobody is left */
s32 func_00661450(u32 *args) {
    s32 n = 0;
    u16 room = args[0];
    s32 v = args[1];
    s32 i;
    DrawObjFull *p;

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &D_00476DD0[i];
            if (func_00634640(p, 0) == 0) {
                if (room != p->unk1E2) {
                    func_0065AAF0();
                    return 2;
                }
                n++;
            }
        }
    } else {
        for (i = 0; i < *(s32 *)&D_0023BE14; i++) {
            p = &D_00476DD0[i];
            if (func_00634640(p, 0) == 0) {
                if (room == p->unk1E2) {
                    func_0065AAF0();
                    return 2;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}


/* if we are the player in this room is args[0] */
s32 func_00661DE0(u32 *args) {
    s32 v = args[0];

    D_0048BE70.unk78[CUR]++;
    if (v != 0) {
        if (D_0048BF60.unk1D != func_001AF440(D_00306590.unk1C)) {
            func_0065AAF0();
            return 2;
        }
    } else {
        if (D_0048BF60.unk1D == func_001AF440(D_00306590.unk1C)) {
            func_0065AAF0();
            return 2;
        }
    }
    return 0;
}

s32 func_001AF4D0(void);

/* if func_001AF4D0 (the talk state) is 1 (args[0] 0) or 0 (args[0] 1) */
s32 func_00662D90(u32 *args) {
    s32 r;

    D_0048BE70.unk78[CUR]++;
    r = 2;
    switch (args[0]) {
    case 0:
        if (func_001AF4D0() == 1) {
            r = 0;
        }
        break;
    case 1:
        if (func_001AF4D0() == 0) {
            r = 0;
        }
        break;
    }
    if (r != 0) {
        func_0065AAF0();
    }
    return r;
}

void func_001B2C70(void);

/* 0x190 (does nothing in the release) */
s32 func_00662E40(u32 *args) {
    func_001B2C70();
    return 0;
}

void func_001B2C80(void);

/* (does nothing in the release either) */
s32 func_00662E60(u32 *args) {
    func_001B2C80();
    return 0;
}

extern s32 D_0048AE9C[];

/* resets D_0048AE9C to -1 (as lights.c does on some frames) */
s32 func_0065E410(u32 *args) {
    D_0048AE9C[0] = -1;
    return 0;
}

s32 func_001B87F0(s32 n, s32 bgm, s32 c);

/* plays music args[0] */
s32 func_0065D5F0(u32 *args) {
    func_001B87F0(0, args[0], 0);
    return 0;
}

u8 func_00551690(u8 model);

/* hides the room part of model args[0] */
s32 func_0065E6B0(u32 *args) {
    D_00470090[0x8A0 + func_00551690(*(u8 *)args)] |= 0x80;
    return 0;
}

extern u8 D_0048BF7E[];
/* Two hooks: a job and the per-frame function (func_001AEC40) it runs. */
typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;
extern JobHook D_00387650[];
void func_00589FB0(Job *j);
void func_0058A880(s32 a, Job *j, void (*fn)(Job *j));

/* Room job: once scene bit args[2] is set (and no menu is up), hands over to func_00589FB0. */
void func_00589EF0(Job *j) {
    if (!BIT_TEST(D_0048AC10, j->args[2])) {
        func_00588E30(j);
        return;
    }
    switch (j->step) {
    case 0:
        j->unk3 = 2;
        j->step = 1;
    case 1:
        if (D_0048BF7E[0] != 0) {
            break;
        }
        D_00387650[1].unk0 = 1;
        func_0058A880(1, j, func_00589FB0);
    case 2:
        j->step = 1;
        break;
    }
}

void func_0058A8B0(s32 a);

/* Clears a job, unhooking it first. */
void func_00588E30(Job *j) {
    if (D_00387650[0].j == j) {
        func_0058A8B0(0);
    } else if (D_00387650[1].j == j) {
        func_0058A8B0(1);
    }
    memset(j, 0, sizeof(Job));
}

void func_001AEC40(void (*fn)(Job *j));
void func_001AECB0(void (*fn)(Job *j));

void func_0058A880(s32 a, Job *j, void (*fn)(Job *j)) {
    JobHook *h = &D_00387650[a];

    h->j = j;
    h->fn = fn;
    func_001AEC40(fn);
}

void func_0058A8B0(s32 a) {
    JobHook *h = &D_00387650[a];

    if (h->fn != NULL) {
        func_001AECB0(h->fn);
    }
    memset(h, 0, sizeof(JobHook));
}

/* Script op: if placed thing (D_003967B0[args[0]][3]) is in state args[1] and not moving. */
typedef struct {
    u8 unk0[2];
    u8 state;           /* 0x02 */
    u8 unk3[0x24 - 3];
    s32 flags;          /* 0x24: 2 moving */
    u8 unk28[0x3C - 0x28];
} PlacedView;

extern s8 D_003967B0[][4];
extern PlacedView D_00395720[32];

s32 func_0065EB20(u32 *args) {
    s32 i = (s8)args[0];
    s8 a = args[1];
    s8 k;

    D_0048BE70.unk78[CUR]++;
    k = D_003967B0[i][3];
    if (k < 0) {
        func_0065AAF0();
        return 2;
    }
    if (a != D_00395720[k].state || (D_00395720[k].flags & 2)) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}

/* Script op: the doors' zones (kind 5) of switch args[0] are set off (func_00593FA0). */
s32 func_0065CAC0(u32 *args) {
    s32 id = args[0];
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* (part of D_0048AC10) */
typedef struct {
    u8 unk0[0x280];
    u8 e[4][3];         /* 0x280: four entries of 3 bytes (0xFF first: none) */
} SceneSlots;

/* Script op: clears the four entries at D_0048AC10 + 0x280. */
s32 func_0065D440(u32 *args) {
    u32 i;

    for (i = 0; i < 4; i++) {
        ((SceneSlots *)D_0048AC10)->e[i][0] = 0xFF;
    }
    return 0;
}

extern u8 D_00470930[];

/* Script op: bit 7 of the door flag for model args[0] cleared. */
s32 func_0065E670(u8 *args) {
    D_00470930[func_00551690(args[0])] &= 0x7F;
    return 0;
}

/* The camera's shake 5. */
void func_0058EC30(f32 scale, s16 a, u8 b, s16 c) {
    extern u8 D_003AEF77[];
    extern s16 D_003AEF7E[];
    extern u8 D_003AEF75[];
    extern s16 D_003AEF7C[];
    extern f32 D_003AEF80[];
    extern u8 D_003AEF52[];

    D_003AEF77[0] = b;
    D_003AEF7E[0] = c;
    D_003AEF75[0] = 5;
    D_003AEF7C[0] = a;
    D_003AEF80[0] = scale;
    D_003AEF52[0] = 0;
}

/* The camera's set a, shot b, at once. */
void func_0058EB70(u8 a, u16 b) {
    typedef struct {
        u8 unk0;
        u8 unk1[0x198 - 1];
    } CamSet;
    extern s16 D_003AEF56[];
    extern u8 D_003AEF55[];
    extern u8 D_003AEF75[];
    extern CamSet D_003AEF84[];

    D_003AEF56[0] = b;
    D_003AEF55[0] = a;
    D_003AEF75[0] = 4;
    D_003AEF84[a].unk0 = 1;
}

/* A start point for the players (players.c). */
typedef struct {
    s32 x;
    s32 z;
    s16 angle;
    s16 unkA[5];
    s32 y;              /* 0x14 */
    s32 unk18[2];
} OpStart;

extern OpStart D_00489C10[];
extern u8 D_0048AE90[][3];
void func_005F5320(DrawObjFull *o);

/* Script op: player args[0] (4: ours) goes to room args[4], start point args[8]; room 0xF0: a
   start point of this room; 0xF1: where it was already told. */
s32 func_0065D300(u8 *args) {
    u8 n = args[0];
    u8 room = args[4];
    u8 at = args[8];
    DrawObjFull *p;

    if (n == 4) {
        n = D_0048BF60.unk1D;
    }
    p = &D_00476DD0[n];
    switch (room) {
    case 0xF0:
        p->unkABC[0] = D_00489C10[at].x;
        p->unkABC[1] = D_00489C10[at].y;
        p->unkABC[2] = D_00489C10[at].z;
        p->unkAC8 = D_00489C10[at].angle;
    case 0xF1:
        func_005F5320(p);
        break;
    default:
        D_0048AE90[n][0] = 0;
        D_0048AE90[n][1] = room;
        D_0048AE90[n][2] = at;
        break;
    }
    if (p->kind == D_0048BF60.unk1D) {
        D_0048BF50[0] = 1;
    }
    return 0;
}

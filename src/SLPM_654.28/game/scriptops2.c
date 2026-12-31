#include "common.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "job.h"
#include "task.h"
#include "actions.h"

/* More of the room script's instructions (scriptops.c explains them): those the other scenarios
   use. The opcode is given first. */

#define CUR ((u8)D_0048BE70.cur)
#define U8(i) (*(u8 *)&args[i])
#define S8(i) (*(s8 *)&args[i])
#define U16(i) (*(u16 *)&args[i])
#define S16(i) (*(s16 *)&args[i])
#define IF_BEGINS() (D_0048BE70.unk78[CUR]++)
#define SKIP() \
    do { \
        func_0065AAF0(); \
        return 2; \
    } while (0)
#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))
#define ZS32(z, ofs) FIELD(z, s32, ofs)

extern s32 D_0023BE14;          /* characters in the game */
extern DrawObjFull D_00476DD0[];
extern s16 D_0023BD88;          /* how many zones are free (0x80: none is in use) */
extern Zone *D_0023BD90;        /* the last */
extern u32 D_0048AC10[];        /* the scene's bits */
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];        /* the event flags */
extern ItemSlot D_003967D0[];

void *memset(void *p, s32 c, u32 n);
void func_0065AAF0(void);
void func_005403E0(s32 id, u8 arg);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
s32 func_005AC010(void *z, f32 *pos);

/* 0x5B-0x5C and the like: every zone, `body` for those that `test` picks. */
#define FOR_ZONES(test, body) \
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    z = D_0023BD90; \
    while (z != NULL) { \
        if (test) { \
            body; \
            z = z->next; \
        } else { \
            z = z->next; \
        } \
    }

/* ---- items ---- */

void func_00635390(DrawObjFull *o, u8 slot);

/* 0x3B: player args[0] loses item kind args[1] (400 to 420: one of the 32 of unkC88, else of the
   four in hand). */
s32 func_0065BD80(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0065BD80(u32 *args) {
    s8 p = S8(0);
    s16 kind = S16(1);
    DrawObjFull *o;
    s32 i;

    if (p < 0 || kind < 0 || p >= D_0023BE14) {
        return 0;
    }
    o = &D_00476DD0[p];
    if (o->active == 0) {
        return 0;
    }
    if (kind >= 400 && kind < 421) {
        for (i = 0; i < 0x20; i++) {
            if (o->unkC88[i] != 0 && kind == D_003967D0[o->unkC88[i]].unk6) {
                func_00635390(o, o->unkC88[i]);
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (o->unkC84[i] != 0 && kind == D_003967D0[o->unkC84[i]].unk6) {
                func_00635390(o, o->unkC84[i]);
                break;
            }
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065BD80(u32 *args) {
    DrawObjFull *temp_a0;
    s32 var_a3;
    s32 var_a3_2;
    s64 temp_v0;

    s8 temp_a1;

    temp_a1 = FIELD(args, s8, 0);
    if ((temp_a1 < 0) || (temp_v0 = (s16)(FIELD(args, s16, 4)), (temp_v0 < 0))) {
    } else if (temp_a1 < FIELD(&D_0023BE14, s8, 0)) {
        temp_a0 = &D_00476DD0[temp_a1];
        if (temp_a0->active == 0) {
        } else if (temp_v0 >= 0x190) {
            var_a3 = 0;
            if (temp_v0 < 0x1A2) {
                var_a3_2 = 0;
loop_13:
                if (var_a3_2 < 0x20) {
                    if ((temp_a0->unkC88[var_a3_2] != 0) && (temp_v0 == D_003967D0[temp_a0->unkC88[var_a3_2]].unk6)) {
                        func_00635390(temp_a0, temp_a0->unkC88[var_a3_2]);
                    } else {
                        var_a3_2 += 1;
                        goto loop_13;
                    }
                }
            } else {
                goto block_16;
            }
        } else {
            var_a3 = 0;
block_16:
loop_21:
            if (var_a3 < 4) {
                if ((temp_a0->unkC84[var_a3] != 0) && (temp_v0 == D_003967D0[temp_a0->unkC84[var_a3]].unk6)) {
                    func_00635390(temp_a0, temp_a0->unkC84[var_a3]);
                } else {
                    var_a3 += 1;
                    goto loop_21;
                }
            }
        }
    }
    return 0;
}
#endif
#endif

/* 0x3C: the same for character args[0]. */
s32 func_0065BEC0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0065BEC0(u32 *args) {
    s8 who = S8(0);
    s16 kind = S16(1);
    DrawObjFull *o;
    s32 p;
    s32 i;

    if (who < 0 || kind < 0) {
        return 0;
    }
    for (p = 0, o = D_00476DD0; p < D_0023BE14; p++, o++) {
        if (o->active != 0 && o->unkB98 == who) {
            if (kind >= 400 && kind < 421) {
                for (i = 0; i < 0x20; i++) {
                    if (o->unkC88[i] != 0 && kind == D_003967D0[o->unkC88[i]].unk6) {
                        func_00635390(o, o->unkC88[i]);
                        return 0;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (o->unkC84[i] != 0 && kind == D_003967D0[o->unkC84[i]].unk6) {
                        func_00635390(o, o->unkC84[i]);
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065BEC0(u32 *args) {
    DrawObjFull *var_s2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s3;
    s64 temp_s0;

    s8 temp_s1;

    temp_s1 = FIELD(args, s8, 0);
    if ((temp_s1 < 0) || (temp_s0 = (s16)(FIELD(args, s16, 4)), (temp_s0 < 0))) {
        return 0;
    }
    var_s3 = 0;
    var_s2 = D_00476DD0;
    while (var_s3 < FIELD(&D_0023BE14, s8, 0)) {
        if ((var_s2->active != 0) && (var_s2->unkB98 == temp_s1)) {
            if (temp_s0 >= 0x190) {
                var_a0 = 0;
                if (temp_s0 < 0x1A2) {
                    var_a0_2 = 0;
loop_13:
                    if (var_a0_2 < 0x20) {
                        if ((var_s2->unkC88[var_a0_2] != 0) && (temp_s0 == D_003967D0[var_s2->unkC88[var_a0_2]].unk6)) {
                            func_00635390(var_s2, var_s2->unkC88[var_a0_2]);
                        } else {
                            var_a0_2 += 1;
                            goto loop_13;
                        }
                    }
                } else {
                    goto block_16;
                }
            } else {
                var_a0 = 0;
block_16:
loop_21:
                if (var_a0 < 4) {
                    if ((var_s2->unkC84[var_a0] != 0) && (temp_s0 == D_003967D0[var_s2->unkC84[var_a0]].unk6)) {
                        func_00635390(var_s2, var_s2->unkC84[var_a0]);
                    } else {
                        var_a0 += 1;
                        goto loop_21;
                    }
                }
            }
        }
        var_s3 += 1;
        var_s2 = (DrawObjFull *)((u8 *)var_s2 + 0x1100);
    }
    return 0;
}
#endif
#endif

/* An item's zone (kind 0x80): what happens when item kind args[0] is taken. */
typedef struct {
    u8 unk0[0x28];
    Zone *next;
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 item;           /* 0x40 */
    s16 what;           /* 0x44: 1, 2 */
    u16 arg[3];         /* 0x46 */
} ItemZone;

#define ITEM_ZONE(n) \
    Zone *z; \
\
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    for (z = D_0023BD90; z != NULL; z = z->next) { \
        ItemZone *t = (ItemZone *)z; \
        ItemSlot *it = &D_003967D0[t->item]; \
\
        if (t->kind == 0x80 && it->place == U16(0) && it->unk3 != 0) { \
            t->what = n; \
            t->arg[0] = U16(1); \
            t->arg[1] = U16(2); \
            t->arg[2] = U16(3); \
            break; \
        } \
    } \
    return 0;

/* 0x3E */
s32 func_0065C0E0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065C0E0(u32 *args) {
    ITEM_ZONE(1)
}
#endif

/* 0x3F */
s32 func_0065C180(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065C180(u32 *args) {
    ITEM_ZONE(2)
}
#endif

void func_00540970(u32 n);
void func_005409E0(s32 n);
void func_0064E600(s32 n, s32 on, s32 v);

/* 0x44: a bit of D_0048AE10 */
s32 func_0065C2E0(u32 *args) {
    func_00540970(args[0]);
    return 0;
}

/* ---- the switches everybody shares ---- */

extern u8 D_0048AE20[0x10];     /* per switch: who holds it (0xFF: nobody) */
extern s16 D_0048AE30[0x10];
extern s16 D_0048AE50[0x10];    /* (online) the use answered */
extern s16 D_0048AE70[0x10];    /* and counted */

void func_001AF000(s32 cmd, void *msg, s32 all, s32 n);

/* Switch n let go (on 0) or taken by `who`. */
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
#ifdef NON_MATCHING   /* first draft */
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who) {
    u8 msg[8];

    if (func_001AF510() == 1 && func_001AF4D0() == 0) {
        if (on != 0) {
            if (D_0048AE20[n] != 0xFF && D_0048AE20[n] != D_0048BF60.unk1D) {
                D_0048AE30[n] = 0;
            }
            D_0048AE30[n] = v;
            D_0048AE70[n]++;
        } else {
            D_0048AE30[n] = v;
        }
        msg[0] = 2;
        msg[1] = 8;
        msg[3] = 3;
        msg[4] = n;
        msg[5] = on;
        *(s16 *)&msg[6] = D_0048AE70[n];
        func_001AF000(5, msg, 1, 4);
    } else if (on != 0) {
        if (D_0048AE20[n] != 0xFF && D_0048AE20[n] != (who & 0xFF)) {
            D_0048AE30[n] = 0;
        } else {
            D_0048AE20[n] = who;
        }
    } else {
        D_0048AE20[n] = 0xFF;
    }
}
#endif

/* Switch n for us: 0 we hold it, 1 it is free, 2 it isn't. */
s32 func_0064EC30(s32 n);
#ifdef NON_MATCHING   /* first draft */
s32 func_0064EC30(s32 n) {
    if (func_001AF4D0() == 1 || func_001AF510() == 0) {
        if (D_0048BF60.unk1D == D_0048AE20[n]) {
            return 0;
        }
    } else if (D_0048BF60.unk1D == D_0048AE20[n] && D_0048AE70[n] == D_0048AE50[n]) {
        return 0;
    }
    return D_0048AE30[n] != 0 ? 2 : 1;
}
#endif

/* Switch n for player `who`: 0 he holds it, 1 it is free, 2 it isn't. */
s32 func_0064ED10(s32 n, s32 who);
#ifdef NON_MATCHING   /* first draft */
s32 func_0064ED10(s32 n, s32 who) {
    if (func_001AF4D0() == 1 || func_001AF510() == 0) {
        if ((who & 0xFF) == D_0048AE20[n]) {
            return 0;
        }
    } else if (D_0048BF60.unk1D == D_0048AE20[n] && D_0048AE70[n] == D_0048AE50[n]) {
        return 0;
    }
    return D_0048AE30[n] != 0 ? 2 : 1;
}
#endif

/* 0x46 */
s32 func_0065C360(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065C360(u32 *args) {
    func_0064E600(args[0], U8(1), args[2]);
    return 0;
}
#endif

/* 0x47: if we hold switch args[0] (args[1] 0: if we don't) */
s32 func_0065C390(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (func_0064EC30(n) != 0) {
            SKIP();
        }
    } else if (func_0064EC30(n) == 0) {
        SKIP();
    }
    return 0;
}

/* 0x48: if it is free (or not) */
s32 func_0065C420(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (func_0064EC30(n) != 1) {
            SKIP();
        }
    } else if (func_0064EC30(n) == 1) {
        SKIP();
    }
    return 0;
}

extern u8 D_0048AE10[];         /* flags, a bit each */

/* 0x49: if flag args[0] of D_0048AE10 is args[1] */
#ifndef VERSION_F2
s32 func_0065C4B0(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (!(D_0048AE10[n >> 3] & (1 << (n & 7)))) {
            SKIP();
        }
    } else if (D_0048AE10[n >> 3] & (1 << (n & 7))) {
        SKIP();
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0048BEE8[];
extern u8 D_0048BF51;
ret_u16 func_001ADEF0(s32 n);

s32 func_0065C4B0(u32 *args) {
    u32 temp_a0;

    u32 temp_s0;

    temp_s0 = FIELD(args, u32, 0);
    temp_a0 = (temp_s0 & 0xFF) + (((u32)(temp_s0 & 0xFF000000) >> 0x18) & (func_001ADEF0(0) & 0xFFFF));
    *(&D_0048BEE8[D_0048BF51]) += 1;
    if (FIELD(args, s32, 4) != 0) {
        if (!(D_0048AE10[temp_a0 >> 3] & (1 << (temp_a0 & 7)))) {
            func_0065AAF0();
            return 2;
        }

        return 0;
    }
    if (D_0048AE10[temp_a0 >> 3] & (1 << (temp_a0 & 7))) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}
#endif

/* ---- the zones ---- */

/* 0x4B: message zones (kind 1) args[0] get message args[1] << 12 | args[2] */
s32 func_0065C600(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 a = args[1];
    s32 b = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 1 && z->u.id == id) {
            FIELD(z, u8, 0x88) = 1;
            FIELD(z, u16, 0x84) = (a << 12) | b;
        }
    }
    return 0;
}

/* 0x4C: a map level shown */
s32 func_0065C670(u32 *args) {
    func_005409E0(args[0]);
    return 0;
}

extern u16 D_0048BDE0[];        /* the map levels shown, a bit each */

/* 0x4D: if map level args[0] is shown (args[1]) */
s32 func_0065C690(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (!(D_0048BDE0[0] & (1 << n))) {
            SKIP();
        }
    } else if (D_0048BDE0[0] & (1 << n)) {
        SKIP();
    }
    return 0;
}

/* 0x50: door args[0] (kind 2: its part args[2]) wants item args[1] */
s32 func_0065C730(u32 *args) {
    Zone *z;
    s32 v;
    s32 id = args[0];
    s32 sub;

    v = args[1];
    sub = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk6C = v;
                z->unk72 = 0;
            }
            z = z->next;
        } else if (z->kind == 2) {
            if (z->u.id == id && ZS32(z, 0x50) == sub) {
                z->unk6C = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* 0x51 */
s32 func_0065C7D0(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 1 && z->u.id == id) {
            FIELD(z, s16, 0x86) = v;
        }
    }
    return 0;
}

/* 0x52, 0x58: the flag zones (kind 3, sub-kind a or b; kind 4 with 0x64 = a) args[0] on; sub-kind
   b gets args[1] too */
#define FLAG_ZONES_ON(a, b) \
    Zone *z; \
    s32 id = args[0]; \
    u16 v = args[1]; \
\
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    z = D_0023BD90; \
    while (z != NULL) { \
        if (z->kind == 3 && (z->unk44 == a || z->unk44 == b)) { \
            if (z->u.id == id) { \
                z->on = 1; \
                if (z->unk44 == b) { \
                    FIELD(z, u16, 0x58) = v; \
                } \
            } \
            z = z->next; \
        } else if (z->kind == 4 && ZS32(z, 0x64) == a) { \
            if (z->u.id == id) { \
                z->on = 1; \
            } \
            z = z->next; \
        } else { \
            z = z->next; \
        } \
    } \
    return 0;

/* 0x53, 0x59: and off */
#define FLAG_ZONES_OFF(a, b) \
    Zone *z; \
    s32 id = args[0]; \
\
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    z = D_0023BD90; \
    while (z != NULL) { \
        if (z->kind == 3 && (z->unk44 == a || z->unk44 == b)) { \
            if (z->u.id == id) { \
                z->on = 0; \
            } \
            z = z->next; \
        } else if (z->kind == 4 && ZS32(z, 0x64) == a) { \
            if (z->u.id == id) { \
                z->on = 0; \
            } \
            z = z->next; \
        } else { \
            z = z->next; \
        } \
    } \
    return 0;

s32 func_0065C830(u32 *args) {
    FLAG_ZONES_ON(0, 2)
}

s32 func_0065C8F0(u32 *args) {
    FLAG_ZONES_OFF(0, 2)
}

/* 0x54 */
s32 func_0065C9A0(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 v = args[1];
    u8 w = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->u.id == id) {
                z->unk6C = v;
                z->unk72 = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

void func_00593FA0(Zone *z);

/* 0x57: switch args[0]'s zones (kind 5) set off and on again with new sounds */
s32 func_0065CB40(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065CB40(u32 *args) {
    Zone *z;
    s32 id;
    u8 b;
    u16 c;
    u16 a;

    a = args[1];
    b = args[2];
    c = args[3];
    id = args[0];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                z->on = 1;
                z->unk50 = a;
                FIELD(z, u8, GAME(0x58, 0x6C)) = b;
                FIELD(z, u16, 0x56) = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
#endif

s32 func_0065CC00(u32 *args) {
    FLAG_ZONES_ON(1, 3)
}

s32 func_0065CCC0(u32 *args) {
    FLAG_ZONES_OFF(1, 3)
}

extern u8 D_0048AEB0[];         /* per room: its variant */

/* 0x5A */
s32 func_0065CD70(u32 *args) {
    D_0048AEB0[args[0]] = args[1];
    return 0;
}

/* 0x5B, 0x5C: message zones args[0] on, off */
s32 func_0065CD90(u32 *args) {
    Zone *z;
    s32 id = args[0];

    FOR_ZONES(z->kind == 1, if (z->u.id == id) { z->on = 1; })
    return 0;
}

s32 func_0065CDF0(u32 *args) {
    Zone *z;
    s32 id = args[0];

    FOR_ZONES(z->kind == 1, if (z->u.id == id) { z->on = 0; })
    return 0;
}

/* 0x5D, 0x5E: doors args[0] on, off */
#define DOORS_ON(v) \
    Zone *z; \
    s32 id = args[0]; \
\
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    z = D_0023BD90; \
    while (z != NULL) { \
        if (z->kind == 0) { \
            if (z->u.id == id) { \
                z->on = v; \
            } \
            z = z->next; \
        } else if (z->kind == 2) { \
            if (z->u.id == id) { \
                z->on = v; \
            } \
            z = z->next; \
        } else { \
            z = z->next; \
        } \
    } \
    return 0;

s32 func_0065CE50(u32 *args) {
    DOORS_ON(1)
}

s32 func_0065CED0(u32 *args) {
    DOORS_ON(0)
}

/* ---- the end, the players ---- */

extern u8 D_00389696[];         /* (what was played) we got out */

s32 func_001AF540(DrawObjFull *o);
void func_001AF240(u8 player);
void func_0064CF50(DrawObjFull *o, s32 a);
void func_005C5A90(DrawObjFull *o, s32 a);

/* (online) Tells the others that o got out: its state as it will be there. */
void func_006382B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006382B0(DrawObjFull *o) {
    s32 ba0;
    u8 act[4];
    u16 room;

    if (func_001AF540(o) != 0) {
        o->unkBA0 |= GAME(4, 512);
        o->unkBA4 |= 0x20000000;
        func_001AF240(o->kind);
        ba0 = o->unkBA0;
        act[0] = o->act[0];
        act[1] = o->act[1];
        act[2] = o->act[2];
        act[3] = o->act[3];
        room = o->unk1E2;
        o->unk1E2 = 0;
        o->act[0] = 1;
        o->act[1] = 0x30;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064CF50(o, 1);
        o->unkD92 = 0;
        func_005C5A90(o, 0);
        if (o->unkD92 != 0) {
            func_0064CF50(o, 7);
            o->unkD92 = 0;
        }
        o->unkBA0 = ba0;
        o->act[0] = act[0];
        o->act[1] = act[1];
        o->act[2] = act[2];
        o->act[3] = act[3];
        o->unk1E2 = room;
    }
}
#endif

/* 0x60: the scenario is cleared, if we are alive */
s32 func_0065CFD0(u32 *args) {
    if (func_00634640(&D_00476DD0[D_0048BF60.unk1D], 0) != 0) {
        return 0;
    }
    D_0048BF60.unk29 = 1;
    D_00389696[0] = 1;
    func_006382B0(&D_00476DD0[D_0048BF60.unk1D]);
    return 0;
}

void func_00635780(s32 a);

/* 0x61 */
s32 func_0065D070(u32 *args) {
    func_00635780(args[0]);
    return 0;
}

void func_006AB4E0(s32 which);

void func_005D3160(void) {
    D_0048BF60.unkBD = 1;
}

void func_005D3170(void) {
    D_0048BF60.unkBD = 0;
    D_0048BF60.unkAE = 0;
    D_0048BF60.unkAC = 0;
    D_0048BF60.unkAD = 0;
    func_006AB4E0(0);
}

/* 0x63 */
s32 func_0065D1C0(u32 *args) {
    if (args[0] != 0) {
        func_005D3160();
    } else {
        func_005D3170();
    }
    return 0;
}

/* 0x64: every character's unk54D */
s32 func_0065D200(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < D_0023BE14; i++) {
        D_00476DD0[i].unk54D = v;
    }
    return 0;
}

extern s8 D_0048AEA7[];

/* 0x65 */
s32 func_0065D250(u32 *args) {
    D_0048AEA7[0] = args[0];
    return 0;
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
extern u8 D_0048AE90[][3];      /* per player: where it is to go */
extern s8 D_0048BF50[];
void func_005F5320(DrawObjFull *o);

/* 0x6C: as op 0x69 (scriptops.c), with reaction args[3] */
s32 func_0065D4A0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065D4A0(u32 *args) {
    u8 n = U8(0);
    u8 room = U8(1);
    u8 at = U8(2);
    DrawObjFull *p;

    if (n == 4) {
        n = D_0048BF60.unk1D;
    }
    p = &D_00476DD0[n];
    p->unkAD4 = 1;
    p->unkAD5 = U8(3);
    switch (room) {
    case 0xF0:
        p->unkABC[0] = D_00489C10[at].x;
        p->unkABC[1] = D_00489C10[at].y;
        p->unkABC[2] = D_00489C10[at].z;
        p->unkAC8 = D_00489C10[at].angle;
        /* fallthrough */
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
#endif

/* ---- sounds ---- */

void func_001AD420(s32 n);
void func_001B6FD0(void *pos, s32 se);
void *func_00543800(void *owner, void *fn);

/* 0x71: the music stops */
s32 func_0065D620(u32 *args) {
    func_001AD420(0);
    return 0;
}

/* 0x72: zones of kind 9 with id args[0]: on, for args[1] */
s32 func_0065D640(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 9) {
            if (z->u.id == id) {
                z->on = 1;
                z->unk44 = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* 0x73: sound args[0]: everywhere (args[1] 0), at player args[2] (1; 4: us), at a place (2) */
s32 func_0065D6B0(u32 *args) {
    s32 *a = (s32 *)args;
    s32 se = a[0];
    s32 p;
    Vec3 v;

    switch (a[1]) {
    case 0:
        func_001B6FD0(NULL, se);
        break;
    case 1:
        p = a[2];
        if (p == 4) {
            p = D_0048BF60.unk1D;
        }
        func_001B6FD0(D_00476DD0[p].unk38, se);
        break;
    case 2:
        v.x = a[2];
        v.y = a[3];
        v.z = a[4];
        func_001B6FD0(&v, se);
        break;
    }
    return 0;
}

typedef struct {
    u8 unk0[0x84];
    f32 (*m)[4];
} SoundPosArg;

/* (func_005A8B10's work: a sound that stays at a place while we move) */
typedef struct {
    s16 volLeft;        /* 0x00: frames until the new volume, */
    s16 panLeft;        /* 0x02: and pan */
    s32 vol;            /* 0x04: now */
    s32 pan;            /* 0x08 */
    s32 newVol;         /* 0x0C */
    s32 newPan;         /* 0x10 */
    f32 volStep;        /* 0x14 */
    f32 panStep;        /* 0x18 */
    u16 se;             /* 0x1C */
} PlacedSound;

extern s32 D_00217084[];
void func_001B7B50(f32 *pos, s32 range, s32 *vol, s32 *pan);
void func_001ABAA0(s32 kind, u16 se, s32 a, s32 vol, s32 pan, s32 b, s32 c);
void func_001ABE10(s32 kind, u16 se, s32 a, s32 vol, s32 pan, s32 b);

void func_005A8B10(Task *t);
#ifdef NON_MATCHING   /* first draft */
void func_005A8B10(Task *t) {
    PlacedSound *s = (PlacedSound *)((u8 *)t + 0x80);
    f32 *pos = (f32 *)((u8 *)t + 0x70);
    s32 vol;
    s32 pan;
    s32 changed;

    switch (FIELD(t, u8, 8)) {
    case 0:
        FIELD(t, u8, 8)++;
        F2_ONLY(FIELD(s, u8, 0x1E) = D_00306590.sound;)
        s->se = FIELD(t, s16, 0xC);
        func_001B7B50(pos, D_00217084[0], &s->newVol, &s->newPan);
        s->vol = s->newVol;
        s->pan = s->newPan;
        func_001ABAA0(2, s->se, 0, s->newVol, s->newPan, -1, 0);
        func_001ABE10(2, s->se, 0, s->newVol, s->newPan, 0x2000);
        FIELD(t, s16, 0xC) = 4;
        /* fallthrough */
    case 1:
#ifdef VERSION_F2
        changed = 0;
        if (FIELD(s, u8, 0x1E) != D_00306590.sound) {       /* (stereo or mono chosen: at once) */
            FIELD(s, u8, 0x1E) = D_00306590.sound;
            changed = 1;
        }
#endif
        func_001B7B50(pos, D_00217084[0], &vol, &pan);
#ifdef VERSION_F2
        if (changed != 0) {
            s->vol = s->newVol = vol;
            s->pan = s->newPan = pan;
            func_001ABE10(2, s->se, 0, s->vol, s->pan, 0x2000);
            break;
        }
#endif
        if (s->newVol != vol) {
            s->vol = s->newVol;
            s->newVol = vol;
            s->volLeft = 4;
            s->volStep = (f32)(s->newVol - s->vol) / 4.0f;
        }
        if (s->newPan != pan) {
            s->pan = s->newPan;
            s->newPan = pan;
            s->panLeft = 4;
            s->panStep = (f32)(s->newPan - s->pan) / 4.0f;
        }
        changed = 0;
        if (s->volLeft != 0) {
            if (--s->volLeft == 0) {
                s->vol = s->newVol;
            } else {
                s->vol = (s32)((f32)s->vol + s->volStep);
            }
            changed = 1;
        }
        if (s->panLeft != 0) {
            if (--s->panLeft == 0) {
                s->pan = s->newPan;
            } else {
                s->pan = (s32)((f32)s->pan + s->panStep);
            }
            changed = 1;
        }
        if (changed != 0) {
            func_001ABE10(2, s->se, 0, s->vol, s->pan, 0x2000);
        }
        break;
    }
}
#endif

/* 0x74: sound args[0] at a place, for good */
s32 func_0065D780(u32 *args) {
    u8 *t = func_00543800(NULL, func_005A8B10);

    if (t != NULL) {
        FIELD(t, s16, 0xC) = args[0];
        FIELD(t, f32, 0x70) = args[1];
        FIELD(t, f32, 0x74) = args[2];
        FIELD(t, f32, 0x78) = args[3];
    }
    return 0;
}

/* The room's sound sources (pools.c). */
typedef struct {
    u8 used;
    u8 flags;           /* 0x01: 1 silent */
    u8 unk2[0x66];
} OpSoundSrc;           /* 0x68 */

extern OpSoundSrc D_003941A0[];

/* 0x7E, 0x7F */
s32 func_0065D860(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags |= 1;
    return 0;
}

s32 func_0065D8D0(u32 *args) {
    u32 n = args[0];

    if (n >= 0x20) {
        return 0;
    }
    if (D_003941A0[n].used == 0) {
        return 0;
    }
    D_003941A0[n].flags &= 0xFE;
    return 0;
}

/* ---- the NPCs ---- */

/* (npcs.c) */
typedef struct {
    u8 used;
    u8 unk1[3];
    u16 model;          /* 0x04 */
    u8 unk6[0x78 - 6];
} OpNpc;

typedef struct {
    u16 model;          /* (0xFFFF: none) */
    u16 unk2;
} OpNpcModel;

/* (include/enemy.h's EnemySet) */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 variant;         /* 0x03 */
    u8 flag;            /* 0x04 */
    u8 unk5[3];
    s32 rot[2];         /* 0x08 */
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    u8 unk1E[0x22 - 0x1E];
    u8 room;            /* 0x22 */
    u8 unk23[0x2A - 0x23];
    u8 group;           /* 0x2A */
    u8 unk2B[2];
    u8 number;          /* 0x2D */
    u8 unk2E;
    u8 arg[4];          /* 0x2F: [0] awake, ... */
    u8 unk33[0x60 - 0x33];
} OpEnemySet;

extern OpNpc D_003614F0[0x40];
extern OpNpcModel D_0048A010[0x80][4];      /* per room */
extern OpEnemySet D_0071A030[0x100];
extern u8 D_0048BE80[];         /* (from 200) the characters who aren't played: D_0048BE70.unkD8 */
#define UNPLAYED(n) GAME(D_0048BE80[n], D_0048BE70.unkD8[(n) - 200])

void func_00652370(s32 model, s32 a, s32 b, s32 c);
void func_006527B0(u16 model);
void func_0064F710(u8 type, s16 id);

/* 0x80: NPC args[0] (200 and on: the n-th character who isn't played) */
s32 func_0065D940(u32 *args) {
    u32 n = args[0];

    if (n >= 200) {
        n = UNPLAYED(n) + 200;
    }
    func_00652370(n, 0, 0, 0);
    return 0;
}

/* 0x81: takes it away */
s32 func_0065D9E0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065D9E0(u32 *args) {
    u32 n = args[0];
    s32 i;

    if (n >= 200) {
        n = UNPLAYED(n) + 200;
    }
    func_006527B0(n);
    for (i = 0; i < 0x40; i++) {
        if (D_003614F0[i].model == n) {
            func_0064F710(1, i);
            break;
        }
    }
    return 0;
}
#endif

/* 0x84: who isn't played stands in for the "200 and on" NPCs, everywhere */
s32 func_0065DC70(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065DC70(u32 *args) {
    s32 n = 0;
    s8 who;
    s32 played;
    s32 i;
    s32 j;

    for (who = 0; who < 8; who++) {
        played = 0;
        for (i = 0; i < D_0023BE14; i++) {
            if (who == D_00476DD0[i].unkB98) {
                played = 1;
            }
        }
        if (played == 0) {
            D_0048BE70.unkD8[n] = who;
            n++;
        }
    }
    for (i = 0; i < 0x40; i++) {
        if (D_003614F0[i].used != 0 && D_003614F0[i].model >= 200) {
            D_003614F0[i].model = UNPLAYED(D_003614F0[i].model) + 200;
        }
    }
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < 4; j++) {
            if (D_0048A010[i][j].model >= 200 && D_0048A010[i][j].model != 0xFFFF) {
                D_0048A010[i][j].model = UNPLAYED(D_0048A010[i][j].model) + 200;
            }
        }
    }
    for (i = 0; i < 0x100; i++) {
        if (D_0071A030[i].type == 1 && D_0071A030[i].variant >= 60 && D_0071A030[i].variant < 70) {
            D_0071A030[i].variant = D_0048BE70.unkD8[D_0071A030[i].variant - 60] + 70;
        }
    }
    return 0;
}
#endif

/* 0x86: no room loads NPC model args[0] any more, */
s32 func_0065DEB0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065DEB0(u32 *args) {
    u16 n = args[0];
    s32 i;
    s32 j;
    OpNpcModel *m;

    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < 4; j++) {
            m = &D_0048A010[i][j];
            if (n == m->model) {
                m->model = 0xFFFF;
                m->unk2 = 0xFFFF;
            }
        }
    }
    return 0;
}
#endif

/* 0x87: room args[0] doesn't load args[1] */
s32 func_0065DF20(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065DF20(u32 *args) {
    s32 i;
    u32 room = args[0];
    u16 n = args[1];
    OpNpcModel *m;

    for (i = 0; i < 4; i++) {
        m = &D_0048A010[room][i];
        if (n == m->model) {
            m->model = 0xFFFF;
            m->unk2 = 0xFFFF;
        }
    }
    return 0;
}
#endif

/* ---- the room's look ---- */

extern s32 D_00470924[];        /* a colour over the room (0xFFrrggbb) */
extern s16 D_00470928[];
void func_005436F0(void *t);

/* A colour's way through time: from `rgb` over key[0], then over each next one (next[] < 0: ends).
   Frames, then r, g, b (all but the first at +8 bytes), then where it goes next. */
extern s16 *D_0023A908[];

void func_005A7F90(Task *t);
#ifdef NON_MATCHING   /* first draft */
void func_005A7F90(Task *t) {
    s16 *k;
    s16 *e;
    s32 n;
    s32 at;
    s32 r;
    s32 g;
    s32 b;

    switch (FIELD(t, u8, 8)) {
    case 0:
        FIELD(t, u8, 8)++;
        FIELD(t, u8, 9) = 0;
        FIELD(t, s16, 0xC) = 0;
        FIELD(t, s16 *, 0x24) = D_0023A908[FIELD(t, u8, 3)];
        k = FIELD(t, s16 *, 0x24);
        if (k == NULL) {
            FIELD(t, u8, 8) = 2;
            break;
        }
        D_00470924[0] = (k[1] << 16) | 0xFF000000 | (k[2] << 8) | k[3];
        break;
    case 1:
        FIELD(t, s16, 0xC)++;
        k = FIELD(t, s16 *, 0x24);
        e = k + FIELD(t, u8, 9);
        at = FIELD(t, s16, 0xC);
        n = e[4];
        if (at >= n) {
            if (e[8] < 0) {
                FIELD(t, u8, 8)++;
            } else {
                FIELD(t, u8, 9) += 4;
                FIELD(t, s16, 0xC) = 0;
            }
            D_00470924[0] = (e[5] << 16) | 0xFF000000 | (e[6] << 8) | e[7];
            break;
        }
        r = e[1] + at * (e[5] - e[1]) / n;
        g = e[2] + at * (e[6] - e[2]) / n;
        b = e[3] + at * (e[7] - e[3]) / n;
        D_00470924[0] = ((s16)r << 16) | 0xFF000000 | ((s16)g << 8) | (s16)b;
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#endif

/* 0x90 */
s32 func_0065DF80(u32 *args) {
    u8 *t = func_00543800(NULL, func_005A7F90);

    if (t != NULL) {
        t[3] = args[0];
    }
    return 0;
}

/* 0x91 */
s32 func_0065DFD0(u32 *args) {
    D_00470924[0] = args[0];
    return 0;
}

/* The room's parts (D_00470090): a matrix each, from 0xB20. */
typedef struct {
    u8 unk0[0xB20];
    f32 part[0x40][16];
} RoomParts;

extern RoomParts D_00470090;

u8 func_00551690(u8 model);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_0018F7C0(f32 *m);
void func_00190040(f32 rx, f32 ry, f32 rz, f32 *m);
void func_001903E0(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
u32 func_001918C0(f32 rad);
void func_00340310(u16 rx, u16 ry, u16 rz, f32 *m);

/* A turn of a room part. */
typedef struct {
    f32 from;           /* 0x00: radians */
    s32 start;          /* 0x04: frame */
    f32 to;             /* 0x08 */
    s32 end;            /* 0x0C: frame, | sound << 16 */
    u8 unk10[4];
    s32 next;           /* 0x14: -1: the last */
} PartTurn;             /* (0x18 bytes, each starting at the one before's `to`: 8 apart) */

typedef struct {
    f32 v;
    s32 t;
} PartKey;

extern PartKey *D_006EF070[];   /* the turns: {angle, frame | sound << 16} */
extern u8 D_0023AFA0[];         /* per turn: put it back at the end */
extern u8 D_0030659C[];

/* A room part turns about x or z, as D_006EF070[unk4] says. */
void func_00684600(Task *t);
#ifdef NON_MATCHING   /* first draft */
void func_00684600(Task *t) {
    u8 *w = (u8 *)t;
    f32 *old = (f32 *)(w + 0x30);
    f32 *pos = (f32 *)(w + 0x60);
    f32 m[16];
    f32 *part;
    PartKey *k;
    s32 i;
    s32 j;
    s32 n;
    s32 se;
    u16 a;

    switch (w[8]) {
    case 0:
        FIELD(w, s16, 0xC) = 0;
        FIELD(w, s16, 0xE) = 0;
        w[8]++;
        part = D_00470090.part[w[6]];
        for (i = 0; i < 16; i++) {
            old[i] = part[i];
        }
        se = D_006EF070[w[4]][0].t & 0x7FFF0000;
        if (se != 0) {
            func_001B6FD0(pos, (se >> 16) & 0xFFFF);
        }
        /* fallthrough */
    case 1:
        n = D_0030659C[0] == 0 ? 1 : 2;
        for (i = 0; i < n; i++) {
            k = &D_006EF070[w[4]][FIELD(w, s16, 0xE)];
            a = func_001918C0((k[1].v - k[0].v) * (f32)(FIELD(w, s16, 0xC) - k[0].t) / (f32)(k[1].t - k[0].t)
                              + k[0].v);
            if (w[4] == 0 || w[4] == 3) {
                func_00340310(0, a, 0, m);
            } else {
                func_00340310(a, 0, 0, m);
            }
            func_0018F7C0(old);
            part = D_00470090.part[w[6]];
            func_00190D50(old, m, part);
            for (j = 0; j < 4; j++) {
                pos[j] = part[12 + j];
            }
            FIELD(w, s16, 0xC)++;
            if (k[1].t < FIELD(w, s16, 0xC)) {
                FIELD(w, s16, 0xE)++;
                se = k[1].t & 0x7FFF0000;
                if (se != 0) {
                    func_001B6FD0(pos, (se >> 16) & 0xFFFF);
                }
                if (k[2].t == -1) {
                    w[8] = 2;
                    break;
                }
            }
        }
        break;
    case 2:
        if (D_0023AFA0[w[4]] != 0) {
            part = D_00470090.part[w[6]];
            for (i = 0; i < 16; i++) {
                part[i] = old[i];
            }
        }
        func_005A7A60(w[6]);
        func_005436F0(t);
        break;
    }
}
#endif

/* 0x92: room part args[0] turns, as args[1] says */
s32 func_0065DFF0(u32 *args) {
    u8 *t;

    if ((t = func_00543800(NULL, func_00684600)) != NULL) {
        t[6] = func_00551690(U8(0));
        func_005A79E0(t[6], (Mat44 *)(t + 0x30));
        t[4] = args[1];
    }
    return 0;
}

/* The script's own data (from 0x8000 of its buffer). */
typedef struct {
    u8 unk0[4];
    u8 *models;         /* 0x04 */
    u8 unk8[8];
    s32 *moves;         /* 0x10: where each move is */
} ScriptData;

#define SCRIPT_DATA ((ScriptData *)(D_00306590.script + 0x8000))

typedef struct {
    s32 ofs;            /* 0x0: in the script's data: its keys (0: none) */
    s32 back;           /* 0x4: (of the first) put the part back at the end */
} MoveTrack;

/* A room part moves as the script's tracks say: turns x, y, z, a place added, ..., the last the
   sound. */
void func_00684C70(Task *t);
#ifdef NON_MATCHING   /* first draft */
void func_00684C70(Task *t) {
    u8 *w = (u8 *)t;
    f32 *old = (f32 *)(w + 0x30);
    f32 *pos = (f32 *)(w + 0x60);
    f32 v[10];
    f32 m[16];
    f32 *part;
    MoveTrack *tr;
    PartKey *k;
    s8 done;
    s32 i;

    switch (w[8]) {
    case 0:
        if (--FIELD(w, s16, 0x10) >= 0) {
            break;
        }
        FIELD(w, s16, 0xC) = 0;
        FIELD(w, s16, 0xE) = 0;
        FIELD(w, s16, 0x10) = 0;
        w[8]++;
        part = D_00470090.part[w[6]];
        for (i = 0; i < 16; i++) {
            old[i] = part[i];
        }
        /* fallthrough */
    case 1:
        tr = FIELD(w, MoveTrack *, 0x24);
        done = 0;
        for (i = 0; i < 10; i++) {
            v[i] = 0.0f;
        }
        for (i = 0; i < 10; i++, tr++) {
            if (tr->ofs == 0) {
                done++;
                continue;
            }
            k = (PartKey *)(tr->ofs + (u8 *)SCRIPT_DATA);
            while (k[1].t != -1 && FIELD(w, s16, 0xC) >= k[1].t) {
                k++;
            }
            if (k[1].t == -1) {
                v[i] = k[0].v;
                done++;
            } else {
                v[i] = (k[1].v - k[0].v) * (f32)(FIELD(w, s16, 0xC) - k[0].t) / (f32)(k[1].t - k[0].t) + k[0].v;
            }
            if (i == 9 && FIELD(w, s16, 0xC) == k[0].t) {
                func_001B6FD0(pos, (s32)v[9]);
            }
        }
        FIELD(w, s16, 0xC)++;
        func_0018F7C0(m);
        func_00190040(v[0], v[1], v[2], m);
        func_0018F7C0(old);
        part = D_00470090.part[w[6]];
        func_00190D50(old, m, part);
        pos[0] = part[12] + v[3];
        pos[1] = part[13] + v[4];
        pos[2] = part[14] + v[5];
        pos[3] = part[15];
        if (done == 10) {
            w[8] = 2;
        }
        break;
    case 2:
        if (FIELD(w, MoveTrack *, 0x24)->back != 0) {
            part = D_00470090.part[w[6]];
            for (i = 0; i < 16; i++) {
                part[i] = old[i];
            }
        }
        func_005A7A60(w[6]);
        func_005436F0(t);
        break;
    }
}
#endif

/* The same with its keys at tr->ofs itself (the ducts' lids: jobs1c.c func_00545840). */
void func_00684930(Task *t);
#ifdef NON_MATCHING   /* first draft */
void func_00684930(Task *t) {
    u8 *w = (u8 *)t;
    f32 *old = (f32 *)(w + 0x30);
    f32 *pos = (f32 *)(w + 0x60);
    f32 v[10];
    f32 m[16];
    f32 *part;
    MoveTrack *tr;
    PartKey *k;
    s8 done;
    s32 i;

    switch (w[8]) {
    case 0:
        if (--FIELD(w, s16, 0x10) >= 0) {
            break;
        }
        FIELD(w, s16, 0xC) = 0;
        FIELD(w, s16, 0xE) = 0;
        FIELD(w, s16, 0x10) = 0;
        w[8]++;
        part = D_00470090.part[w[6]];
        for (i = 0; i < 16; i++) {
            old[i] = part[i];
        }
        /* fallthrough */
    case 1:
        tr = FIELD(w, MoveTrack *, 0x24);
        done = 0;
        for (i = 0; i < 10; i++) {
            v[i] = 0.0f;
        }
        for (i = 0; i < 10; i++, tr++) {
            if (tr->ofs == 0) {
                done++;
                continue;
            }
            k = (PartKey *)tr->ofs;
            while (k[1].t != -1 && FIELD(w, s16, 0xC) >= k[1].t) {
                k++;
            }
            if (k[1].t == -1) {
                v[i] = k[0].v;
                done++;
            } else {
                v[i] = (k[1].v - k[0].v) * (f32)(FIELD(w, s16, 0xC) - k[0].t) / (f32)(k[1].t - k[0].t) + k[0].v;
            }
            if (i == 9 && FIELD(w, s16, 0xC) == k[0].t) {
                func_001B6FD0(pos, (s32)v[9]);
            }
        }
        FIELD(w, s16, 0xC)++;
        func_0018F7C0(m);
        func_00190040(v[0], v[1], v[2], m);
        func_0018F7C0(old);
        part = D_00470090.part[w[6]];
        func_00190D50(old, m, part);
        pos[0] = part[12] + v[3];
        pos[1] = part[13] + v[4];
        pos[2] = part[14] + v[5];
        pos[3] = part[15];
        if (done == 10) {
            w[8] = 2;
        }
        break;
    case 2:
        if (FIELD(w, MoveTrack *, 0x24)->back != 0) {
            part = D_00470090.part[w[6]];
            for (i = 0; i < 16; i++) {
                part[i] = old[i];
            }
        }
        func_005A7A60(w[6]);
        func_005436F0(t);
        break;
    }
}
#endif

/* 0x93: room part args[0] makes the script's move args[2] after args[3] frames */
s32 func_0065E060(u32 *args) {
    u8 *t;
    ScriptData *d;

    if ((t = func_00543800(NULL, func_00684C70)) != NULL) {
        d = SCRIPT_DATA;
        t[6] = d->models[U8(0)];
        func_005A79E0(t[6], (Mat44 *)(t + 0x30));
        t[4] = args[1];
        FIELD(t, u8 *, 0x24) = (u8 *)d + d->moves[U8(2)];
        FIELD(t, s16, 0x10) = args[3];
    }
    return 0;
}

/* ---- effects ---- */

extern void *D_006DA3A0[];      /* each scenario's own effects */
extern void *D_006D4F20[];
extern void *D_006FD7C0[];
extern void *D_006FD720[];
extern void *D_00707F30[];

#ifndef VERSION_F2
void *func_005438C0(u8 n) {
    switch (D_00306590.unk1A) {
    case 1:
        return D_006DA3A0[n];
    case 2:
        return D_006D4F20[n];
    case 0x1C:
        return D_006FD7C0[n];
    case 0x23:
        return D_006FD720[n];
    case 0x29:
        return D_00707F30[n];
    default:
        return NULL;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0076AE20[];

void *func_005438C0(u8 n) {
    switch (D_00306590.unk1A) {
    case 6:
        return *(&D_006DA3A0[n & 0xFF]);
    case 0xA:
        return *(&D_006D4F20[n & 0xFF]);
    case 0xF:
        return *(&D_006FD7C0[n & 0xFF]);
    case 0x1A:
        return *(&D_006FD720[n & 0xFF]);
    case 0x1E:
        return *(&D_00707F30[n & 0xFF]);
    case 0x28:
        return *((u8 **) &F2_D_0076AE20[n & 0xFF]);
    default:
        return NULL;
        break;
    }
}
#endif

Task *func_00543600(s32 last);

/* 0x94: starts the scenario's own effect args[0] */
s32 func_0065E110(u32 *args) {
    void *fn;
    u8 n = U8(0);
    u8 *t;

    if ((fn = func_005438C0(n)) == NULL) {
        return 0;
    }
    if ((t = (u8 *)func_00543600(1)) == NULL) {
        return 0;
    }
    t[0] = 1;
    t[2] = 5;
    FIELD(t, s32, 0x18) = 0;
    t[3] = n;
    FIELD(t, s32, 0x28) = 0;
    t[4] = args[1];
    t[5] = args[2];
    FIELD(t, void *, 0x14) = fn;
    return 0;
}

/* ---- doors ---- */

extern s16 D_00472F90[][0x18];  /* what each room's doors can still take */
extern void (*D_006D67AC[])(Job *j);
void func_005405F0(s32 a, s32 b, s32 c);
void func_00540270(DrawObjFull *o, u8 b, u8 c);

/* What a job watching a door keeps at args[1]. */
typedef struct {
    u8 unk0[0x58];
    s32 kind;           /* 0x58 */
    s32 arg;            /* 0x5C */
} JobDoor;

/* 0x95: when door args[2] breaks (or is whole again) while flag args[4] says otherwise: its job
   (args[3]) is told, and camera or cue args[0] comes */
s32 func_0065E1B0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0065E1B0(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    s16 *left = &D_00472F90[D_00306590.unk1C][args[2]];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 go = 0;
    Job *j;

    if (*left <= 0) {
        if (!BIT(D_0048AD90, flag)) {
            go = 1;
        }
    } else if (BIT(D_0048AD90, flag)) {
        *left = 0;
        go = 1;
    }
    if (go != 0) {
        j = &D_00387670[func_001AF4D0() == 1 ? D_0048BF60.unk1D : 0][slot];
        if (j->active != 0 && j->fn == D_006D67AC[0]) {
            j->args[3] = 1;
            if (((JobDoor *)j->args[1])->kind == 2) {
                func_005405F0(((JobDoor *)j->args[1])->arg, 0, 0);
            }
        }
        func_00540270(&D_00476DD0[D_0048BF60.unk1D], SCRIPT_DATA->models[n], v != 0 ? 6 : v);
        func_005403E0(flag, 1);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00476DD0[];

s32 func_0065E1B0(u32 *args) {
    Job *temp_a0;
    s16 *temp_a3;
    s32 temp_a0_2;
    s32 temp_s1;
    s32 var_s2;
    s32 var_v0;
    u32 temp_s0;

    u32 temp_s3;

    temp_s3 = FIELD(args, u32, 0);
    var_s2 = FIELD(args, s32, 4);
    temp_s1 = FIELD(args, s32, 0xC);
    temp_s0 = FIELD(args, u32, 0x10);
    temp_a3 = (s16 *)((FIELD(args, s32, 8) * 2) + (F2_D_00476DD0 + 0x910 + (D_00306590.unk1C << 6)));
    var_v0 = 0;
    if (*temp_a3 <= 0) {
        if (!(D_0048AD90[temp_s0 >> 5] & (1 << (temp_s0 & 0x1F)))) {
            goto block_5;
        }
    } else if (D_0048AD90[temp_s0 >> 5] & (1 << (temp_s0 & 0x1F))) {
        *temp_a3 = 0;
block_5:
        var_v0 = 1;
    }
    if (var_v0 != 0) {
        temp_a0 = &D_00387670[(func_001AF4D0() == 1) ? D_0048BF60.unk1D : 0][temp_s1];
        if ((temp_a0->active != 0) && (temp_a0->fn == (void *)*D_006D67AC)) {
            temp_a0->args[3] = 1;
            temp_a0_2 = temp_a0->args[1];
            if (FIELD(temp_a0_2, s32, 0x58) == 2) {
                func_005405F0(FIELD(temp_a0_2, u32, 0x5C), 0, 0);
            }
        }
        if (var_s2 != 0) {
            var_s2 = 6;
        }
        func_00540270(&D_00476DD0[D_0048BF60.unk1D], FIELD((FIELD(D_00306590.script, s32, 0x8004) + temp_s3), u8, 0) & 0xFF, var_s2 & 0xFF);
        func_005403E0((s32)temp_s0, 1);
    }
    return 0;
}
#endif
#endif

/* ---- lights, bits ---- */

extern s32 D_0048AE9C[];

/* 0xA0, 0xA1, 0xA3 */
s32 func_0065E3B0(u32 *args) {
    D_0048AE9C[0] |= 1 << args[0];
    return 0;
}

s32 func_0065E3E0(u32 *args) {
    D_0048AE9C[0] &= ~(1 << args[0]);
    return 0;
}

s32 func_0065E430(u32 *args) {
    D_0048AE9C[0] = 0;
    return 0;
}

/* 0xA4, 0xA5: bit args[0] of D_0048BF60.unk40 */
s32 func_0065E440(u32 *args) {
    u32 n = args[0];

    ((s32 *)D_0048BF60.unk40)[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

s32 func_0065E480(u32 *args) {
    u32 n = args[0];

    ((s32 *)D_0048BF60.unk40)[n >> 5] &= ~(1 << (n & 0x1F));
    return 0;
}

void func_005479C0(s32 n);

/* 0xA6 */
s32 func_0065E4C0(u32 *args) {
    func_005479C0(args[0]);
    return 0;
}

/* The placed effects end. */
void func_00547A10(s32 n) {
    extern u8 *D_0023BDDC;
    u8 *e;

    for (e = D_0023BDDC; e != NULL; e = FIELD(e, u8 *, 0x1C)) {
        if (FIELD(e, s32, 0x200) & 0x20000) {
            e[8] = 2;
        }
    }
}

/* 0xA7 */
s32 func_0065E4E0(u32 *args) {
    func_00547A10(args[0]);
    return 0;
}

extern u16 D_0048AEAA[];
extern f32 D_0048BE14[4];
extern u8 D_00341EB0[];         /* (submain) */
Task *func_00620280(s32 a, s32 b, s32 c);
void func_005B9E50(Task *t);

/* Effect 0x17 on every character. */
void func_005AF0B0(void) {
    u32 i;
    u8 *t;

    for (i = 0; i < (u32)D_0023BE14; i++) {
        t = (u8 *)func_00620280(0, 0, 1);
        if (t != NULL) {
            t[0] = 1;
            t[1] = 0;
            FIELD(t, void *, 0x14) = func_005B9E50;
            FIELD(t, void *, 0x18) = D_00341EB0;
            t[3] = 0x17;
            t[4] = i;
            FIELD(t, DrawObjFull *, 0x24) = &D_00476DD0[i];
        }
    }
}

/* 0xA8: that, as args[1..4] / 1000 say */
s32 func_0065E500(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065E500(u32 *args) {
    if (args[0] == 1) {
        D_0048AEAA[0] |= 1;
        D_0048BE14[0] = (f32)args[1] / 1000.0f;
        D_0048BE14[1] = (f32)args[2] / 1000.0f;
        D_0048BE14[2] = (f32)args[3] / 1000.0f;
        D_0048BE14[3] = (f32)args[4] / 1000.0f;
        func_005AF0B0();
    }
    return 0;
}
#endif

extern u8 D_00470930[];         /* per room part: 0x80 ... */

/* The script's model n (of its first 16). */
u8 func_00551650(u8 n) {
    if (n >= 0x10) {
        return 0;
    }
    return FIELD(SCRIPT_DATA, u8 *, 0)[n];
}

/* 0xB2, 0xB3 */
s32 func_0065E6F0(u32 *args) {
    D_00470930[func_00551650(U8(0))] &= 0x7F;
    return 0;
}

s32 func_0065E730(u32 *args) {
    D_00470930[func_00551650(U8(0))] |= 0x80;
    return 0;
}

typedef struct {
    f32 rot[3];
    f32 ofs[3];
} PartMove;

extern PartMove D_006E3530[];

/* 0xB4: room part args[0] turned and moved, as D_006E3530[args[1]] says */
s32 func_0065E770(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065E770(u32 *args) {
    s32 n = args[1];
    f32 v[3];
    f32 m[16];
    f32 *part;
    PartMove *p;

    memset(v, 0, sizeof(v));
    part = D_00470090.part[func_00551690(U8(0))];
    p = &D_006E3530[n];
    func_0018F7C0(m);
    func_001913A0(v, p->ofs, part);
    func_001903E0(p->rot[0], p->rot[1], p->rot[2], m);
    func_00190DB0(m, part);
    func_00190F00((Mat44 *)part, (Mat44 *)m);
    part[12] += v[0];
    part[13] += v[1];
    part[14] += v[2];
    return 0;
}
#endif

extern u16 D_0048AFB0[][6];     /* the room's words of flags */

/* 0xB7: if flag word args[0]'s bit args[1] (column 2) is args[2] */
s32 func_0065E940(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065E940(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];
    s32 v = args[2];

    IF_BEGINS();
    if (v != 0) {
        if (!((1 << bit) & D_0048AFB0[row][2])) {
            SKIP();
        }
    } else if ((1 << bit) & D_0048AFB0[row][2]) {
        SKIP();
    }
    return 0;
}
#endif

/* ---- what can be pushed ---- */

typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    u8 id;              /* 0x02 */
    u8 slot;            /* 0x03 */
    u8 unk4[0x18 - 4];
    u8 x;               /* 0x18 */
    u8 y;               /* 0x19 */
    u8 unk1A[0x24 - 0x1A];
    s32 flags;          /* 0x24: 2 ..., 0x10 ..., 0x20 ... */
    u8 unk28[0x3C - 0x28];
} OpPushed;             /* (roomsets.c's RoomExtraSlot) */

extern OpPushed D_00395720[0x20];
extern s16 D_00395EAC[];        /* the room's grid: its width, */
extern s16 D_00395EAE[];        /* its depth */
extern s8 D_003967B0[][4];

void func_0067C000(s8 n);
void func_0067C080(s8 n);
void func_0067E460(u8 item);

/* 0xC0, 0xC1 */
s32 func_0065EAE0(u32 *args) {
    func_0067C000(S8(0));
    return 0;
}

s32 func_0065EB00(u32 *args) {
    func_0067C080(S8(0));
    return 0;
}

/* 0xC3: if something stands on spot args[0] (args[1] 0: nothing, or it moves) */
s32 func_0065EBE0(u32 *args) {
    s8 n = S8(0);
    u8 v = U8(1);
    s8 k;

    IF_BEGINS();
    k = D_003967B0[n][3];
    if (v != 0) {
        if (k < 0) {
            SKIP();
        }
    } else if (k >= 0 && !(D_00395720[k].flags & 2)) {
        SKIP();
    }
    return 0;
}

/* 0xC4: thing args[0] goes to square (args[1], args[2]) */
s32 func_0065ECA0(u32 *args);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_0065ECA0(u32 *args) {
    u8 id = U8(0);
    u8 x = U8(1);
    u8 y = U8(2);
    s16 i;
    OpPushed *p;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    if (x < 0 || x >= D_00395EAC[0]) {
        return 0;
    }
    if (y < 0 || y >= D_00395EAE[0]) {
        return 0;
    }
    for (i = 0, p = D_00395720; i < 0x20; i++, p++) {
        if (p->used != 0 && p->id == id) {
            p->x = x;
            p->y = y;
            func_0067E460(p->slot);
            return 0;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065ECA0(u32 *args) {
    s32 temp_v1;
    s32 temp_v1_2;
    s64 var_a3;
    s64 var_v0;

    u8 (*var_v1)[0x40];
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_a2;

    temp_a2 = FIELD(args, u8, 4);
    temp_a1 = FIELD(args, u8, 8);
    temp_a0 = FIELD(args, u8, 0);
    if ((s32)temp_a0 >= 0) {
        temp_v1 = temp_a2 & 0xFF;
        if ((s32)temp_a0 >= 0x10) {
            return 0;
        }
        if (temp_v1 >= 0) {
            if (temp_v1 >= *D_00395EAC) {
                return 0;
            }
            temp_v1_2 = temp_a1 & 0xFF;
            if (temp_v1_2 >= 0) {
                if (temp_v1_2 >= *D_00395EAE) {
                    return 0;
                }
                var_a3 = 0;
                var_v1 = (void *)D_00395720;
loop_18:
                if (((s16)(var_a3)) < 0x10) {
                    var_v0 = var_a3 + 1;
                    if ((s8)var_v1[0][0] != 0) {
                        if (var_v1[0][2] == temp_a0) {
                            var_v1[0][0x16] = temp_a2;
                            var_v1[0][0x17] = temp_a1;
                            func_0067E460(var_v1[0][3]);
                        } else {
                            var_v0 = var_a3 + 1;
                            var_v1 += 1;
                            var_a3 = (s16)(var_v0);
                            goto loop_18;
                        }
                    } else {
                        var_v1 += 1;
                        var_a3 = (s16)(var_v0);
                        goto loop_18;
                    }
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
#endif
#endif

/* 0xC6 */
s32 func_0065EE30(u32 *args);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_0065EE30(u32 *args) {
    u8 id = U8(0);
    s16 i;
    OpPushed *p;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, p = D_00395720; i < 0x20; i++, p++) {
        if (p->used != 0 && p->id == id) {
            p->flags &= ~0x10;
            return 0;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065EE30(u32 *args) {
    s64 var_a1;
    s64 var_v0;

    u8 (*var_a0)[0x40];
    u8 temp_v1;

    temp_v1 = FIELD(args, u8, 0);
    if ((s32)temp_v1 >= 0) {
        if ((s32)temp_v1 >= 0x10) {
            return 0;
        }
        var_a1 = 0;
        var_a0 = (void *)D_00395720;
loop_10:
        if (((s16)(var_a1)) < 0x10) {
            var_v0 = var_a1 + 1;
            if ((s8)var_a0[0][0] != 0) {
                if (var_a0[0][2] == temp_v1) {
                    FIELD(var_a0, s32, 0x20) = (s32)(FIELD(var_a0, s32, 0x20) & ~0x10);
                } else {
                    var_v0 = var_a1 + 1;
                    var_a0 += 1;
                    var_a1 = (s16)(var_v0);
                    goto loop_10;
                }
            } else {
                var_a0 += 1;
                var_a1 = (s16)(var_v0);
                goto loop_10;
            }
        }
        return 0;
    }
    return 0;
}
#endif
#endif

/* 0xC7 */
s32 func_0065EEC0(u32 *args);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_0065EEC0(u32 *args) {
    u8 id = U8(0);
    s16 i;
    OpPushed *p;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, p = D_00395720; i < 0x20; i++, p++) {
        if (p->used != 0 && p->id == id) {
            p->flags |= 0x20;
            return 0;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065EEC0(u32 *args) {
    s64 var_a1;
    s64 var_v0;

    u8 (*var_a0)[0x40];
    u8 temp_v1;

    temp_v1 = FIELD(args, u8, 0);
    if ((s32)temp_v1 >= 0) {
        if ((s32)temp_v1 >= 0x10) {
            return 0;
        }
        var_a1 = 0;
        var_a0 = (void *)D_00395720;
loop_10:
        if (((s16)(var_a1)) < 0x10) {
            var_v0 = var_a1 + 1;
            if ((s8)var_a0[0][0] != 0) {
                if (var_a0[0][2] == temp_v1) {
                    FIELD(var_a0, s32, 0x20) = (s32)(FIELD(var_a0, s32, 0x20) | 0x20);
                } else {
                    var_v0 = var_a1 + 1;
                    var_a0 += 1;
                    var_a1 = (s16)(var_v0);
                    goto loop_10;
                }
            } else {
                var_a0 += 1;
                var_a1 = (s16)(var_v0);
                goto loop_10;
            }
        }
        return 0;
    }
    return 0;
}
#endif
#endif

/* ---- ifs ---- */

/* 0xE3: if scene bit args[0] is args[1] */
s32 func_0065F1D0(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (!((1 << (n & 0x1F)) & D_0048AC10[n >> 5])) {
            SKIP();
        }
    } else if ((1 << (n & 0x1F)) & D_0048AC10[n >> 5]) {
        SKIP();
    }
    return 0;
}

/* The flag zone (kind 3, sub-kind 0 or 2) with id n, or NULL. */
static inline Zone *flag_zone(s32 n) {
    Zone *z;

    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 3 && (z->unk44 == 0 || z->unk44 == 2) && z->u.id == n) {
            return z;
        }
    }
    return NULL;
}

/* 0xE7: flag args[0] is set when everyone alive is in its zone (args[1] 0), or no one (1) */
s32 func_0065F3C0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065F3C0(u32 *args) {
    s32 n = args[0];
    Zone *z;
    DrawObjFull *o;
    u32 i;
    s32 k = 0;

    if (args[1] != 0 && args[1] != 1) {
        return 0;
    }
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = flag_zone(n);
    if (z == NULL) {
        return 0;
    }
    if (args[1] == 0) {
        for (i = 0; i < (u32)D_0023BE14; i++) {
            o = &D_00476DD0[i];
            if (func_00634640(o, 0) != 0 || func_005AC010(z, o->unk38) != 0) {
                k++;
            }
        }
        if (D_0023BE14 == k) {
            func_005403E0(n, 1);
        }
    } else {
        for (i = 0; i < (u32)D_0023BE14; i++) {
            o = &D_00476DD0[i];
            if (func_00634640(o, 0) == 0 && func_005AC010(z, o->unk38) != 0) {
                k++;
            }
        }
        if (k == 0) {
            func_005403E0(n, 1);
        }
    }
    return 0;
}
#endif

/* 0xE8, 0xE9: a count of ours: set; if it isn't 0 yet (args[1]; it goes down by one) */
s32 func_0065F610(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk90[func_001AF4D0() == 1 ? D_0048BF60.unk1D : 0][n] = v;
    return 0;
}

s32 func_0065F680(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_0065F680(u32 *args) {
    s32 n = args[0];
    s32 v = args[1];
    s32 *c;

    IF_BEGINS();
    c = &D_0048BE70.unk90[func_001AF4D0() == 1 ? D_0048BF60.unk1D : 0][n];
    if (v != 0) {
        if (*c == 0) {
            SKIP();
        }
        (*c)--;
    } else if (*c != 0) {
        (*c)--;
        SKIP();
    }
    return 0;
}
#endif

/* The motion file of o's hands: which. */
u8 func_00633D50(DrawObjFull *o) {
    if (FIELD(o, u8, 0x14A) != 0xFF) {
        return FIELD(o, u8, 0x14B);
    }
    return FIELD(o, u8, 0x149);
}

u8 *func_00631920(s32 a, u8 n);

/* 0xEB: flag args[2] is set when a character holds (args[0], args[1]) */
s32 func_0065F850(u32 *args) {
    s32 flag = args[2];
    u8 a = U8(0);
    u8 b = U8(1);
    u32 i;
    u8 *p;

    for (i = 0; i < (u32)D_0023BE14; i++) {
        p = func_00631920(2, func_00633D50(&D_00476DD0[i]));
        if (p != NULL && p[3] == a && p[4] == b) {
            func_005403E0(flag, 1);
            break;
        }
    }
    return 0;
}

/* 0xED: if scene bit args[0] is set and wasn't handled (args[1]: or not so) */
s32 func_0065FA20(u32 *args);
#ifdef NON_MATCHING   /* and operand order in the bit tests */
s32 func_0065FA20(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    IF_BEGINS();
    if (v != 0) {
        if (BIT(D_0048AC10, n)) {
            if (BIT(D_0048ACD0, n)) {
                SKIP();
            }
        } else {
            SKIP();
        }
    } else if (BIT(D_0048AC10, n) && !BIT(D_0048ACD0, n)) {
        SKIP();
    }
    return 0;
}
#endif

/* 0xEF: if it was handled (args[1]) */
s32 func_0065FC60(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065FC60(u32 *args) {
    u8 n = U8(0);
    u8 v = U8(1);

    IF_BEGINS();
    if (v != 0) {
        if (!BIT(D_0048ACD0, n)) {
            SKIP();
        }
    } else if (BIT(D_0048ACD0, n)) {
        SKIP();
    }
    return 0;
}
#endif

void func_005AC1C0(s32 n);
void func_005AC1F0(s32 n);
Zone *func_005518B0(u8 id, u8 sub);

/* 0xF0, 0xF1 */
s32 func_0065FD30(u32 *args) {
    func_005AC1C0(args[0]);
    return 0;
}

s32 func_0065FD50(u32 *args) {
    func_005AC1F0(args[0]);
    return 0;
}

/* 0xF3: door args[0] (both its sides) gets args[1] */
s32 func_0065FE30(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065FE30(u32 *args) {
    s32 id = args[0];
    u16 v = args[1];
    Zone *z = func_005518B0(id, 0);

    if (z != NULL) {
        if (z->kind == 0) {
            z->unk5A[6] = v;
        } else if (z->kind == 2) {
            z->unk5A[6] = v;
            func_005518B0(id, 1)->unk5A[6] = v;
        }
    }
    return 0;
}
#endif

/* 0xF5 */
s32 func_0065FF00(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065FF00(u32 *args) {
    D_0048AFB0[args[0]][5] &= ~(1 << args[1]);
    return 0;
}
#endif

/* 0xF6: zones of kind 13 with id args[0] on, for args[1] */
s32 func_0065FF50(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065FF50(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s16 v = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 13) {
            if (z->unk44 == id) {
                z->on = 1;
                FIELD(z, s16, 0x62) = v;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
#endif

/* 0xF7 */
s32 func_0065FFC0(u32 *args) {
    D_00470928[0] = args[0];
    return 0;
}

/* 0x100: our reaction args[0] */
s32 func_0065FFE0(u32 *args) {
    u8 v = args[0];

    D_00476DD0[D_0048BF60.unk1D].unkAD4 = 1;
    D_00476DD0[D_0048BF60.unk1D].unkAD5 = v;
    D_00476DD0[D_0048BF60.unk1D].unkAD6 = 0xFFFF;
    return 0;
}

/* 0x101 */
s32 func_00660040(u32 *args) {
    Zone *z;
    s32 id = args[0];
    s32 sub = args[1];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->u.id == id) {
            if (z->unk44 == sub) {
                z->on = 1;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

extern u8 D_00719F80[];

void func_0060DC60(u8 n, u8 v) {
    D_00719F80[n] = v;
}

/* 0x102 */
s32 func_006600B0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006600B0(u32 *args) {
    func_0060DC60(U8(0), U8(0));
    return 0;
}
#endif

/* 0x103 */
s32 func_006600E0(u32 *args) {
    D_00476DD0[args[0]].unk54D = args[1];
    return 0;
}

/* 0x104, 0x105: the zones of kind args[0] with id args[1] (and args[2]) on, off */
#define ANY_ZONE_ON(v) \
    Zone *z; \
    s32 kind = args[0]; \
    s32 id = args[1]; \
    s32 sub = args[2]; \
\
    if (D_0023BD88 == 0x80) { \
        return 0; \
    } \
    z = D_0023BD90; \
    while (z != NULL) { \
        if (kind != z->kind) { \
            z = z->next; \
            continue; \
        } \
        switch (z->kind) { \
        case 0: \
            if (z->u.id == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 1: \
            if (z->u.id == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 2: \
            if (z->u.id == id && ZS32(z, 0x50) == sub) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 3: \
            if (z->u.id == id && (z->unk44 & 1) == sub) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 4: \
            if (z->unk44 == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 6: \
            if (ZS32(z, 0x54) == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 7: \
            if (ZS32(z, 0x70) == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 11: \
            if (z->u.id == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        case 13: \
            if (z->unk44 == id) { \
                z->on = v; \
            } \
            z = z->next; \
            break; \
        default: \
            z = z->next; \
            break; \
        } \
    } \
    return 0;

s32 func_00660120(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00660120(u32 *args) {
    ANY_ZONE_ON(1)
}
#endif

s32 func_006602F0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006602F0(u32 *args) {
    ANY_ZONE_ON(0)
}
#endif

/* 0x106: where player args[0] (4: us) will stand */
s32 func_006604B0(u32 *args) {
    u32 p = args[0];
    DrawObjFull *o;

    if (p == 4) {
        p = D_0048BF60.unk1D;
    }
    o = &D_00476DD0[p];
    o->unkABC[0] = args[1];
    o->unkABC[1] = args[2];
    o->unkABC[2] = args[3];
    o->unkAC8 = S16(4);
    return 0;
}

/* 0x107 */
s32 func_006605A0(u32 *args) {
    s32 id = args[0];
    s32 v = args[1];
    Zone *z;

    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 4 && z->unk44 == id) {
            ZS32(z, 0x68) = v;
        }
    }
    return 0;
}

void func_005C4260(void);

/* 0x108: nothing can hurt us, no map: something is shown */
s32 func_006605F0(u32 *args) {
    D_00476DD0[D_0048BF60.unk1D].unkBA4 |= 0x400;
    D_0048BF60.unkB9 |= 3;
    func_005C4260();
    return 0;
}

/* 0x109: our reaction args[0], then flag args[1] */
s32 func_00660660(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00660660(u32 *args) {
    u8 v = args[0];
    u16 flag = args[1];

    D_00476DD0[D_0048BF60.unk1D].unkAD4 = 1;
    D_00476DD0[D_0048BF60.unk1D].unkAD5 = v;
    D_00476DD0[D_0048BF60.unk1D].unkAD6 = flag;
    return 0;
}
#endif

/* 0x10A: the map can't be opened */
s32 func_006606C0(u32 *args) {
    D_0048BF60.unkB9 |= 1;
    return 0;
}

/* 0x10B */
s32 func_006606E0(u32 *args) {
    u32 p = args[0];

    if (p == 4) {
        p = D_0048BF60.unk1D;
    }
    if (p < 4) {
        D_00476DD0[p].unkBA4 |= 0x80000;
    }
    return 0;
}

/* ---- the scenario's counters ---- */

/* 0x111, 0x112: counter args[0] up, down by args[1] */
s32 func_00660780(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00660780(u32 *args) {
    u32 n = args[0];

    if (n > GAME(3, 7)) {
        return 0;
    }
    (&D_0048BE70.unkC8)[n] += args[1];
    return 0;
}
#endif

s32 func_006607C0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006607C0(u32 *args) {
    u32 n = args[0];

    if (n > GAME(3, 7)) {
        return 0;
    }
    (&D_0048BE70.unkC8)[n] -= args[1];
    return 0;
}
#endif

/* 0x113: if counter args[0] is (args[2]) ==, !=, >=, <=, >, < args[1] */
s32 func_00660800(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00660800(u32 *args) {
    u32 n = args[0];
    u32 v = args[1];
    u32 op = args[2];

    if (n >= GAME(4, 8)) {
        return 0;
    }
    IF_BEGINS();
    switch (op) {
    case 0:
        if ((&D_0048BE70.unkC8)[n] != v) {
            SKIP();
        }
        break;
    case 1:
        if ((&D_0048BE70.unkC8)[n] == v) {
            SKIP();
        }
        break;
    case 2:
        if ((u32)(&D_0048BE70.unkC8)[n] < v) {
            SKIP();
        }
        break;
    case 3:
        if (v < (u32)(&D_0048BE70.unkC8)[n]) {
            SKIP();
        }
        break;
    case 4:
        if (v >= (u32)(&D_0048BE70.unkC8)[n]) {
            SKIP();
        }
        break;
    case 5:
        if ((u32)(&D_0048BE70.unkC8)[n] >= v) {
            SKIP();
        }
        break;
    }
    return 0;
}
#endif

void func_00540120(u16 n, s32 frames, s32 a);

/* 0x132 */
s32 func_00660C10(u32 *args) {
    func_00540120(args[0], 60, 1);
    return 0;
}

/* ---- the countdown on the screen ---- */

typedef struct {
    s8 u, v, w, h;
} DigitUv;

typedef struct {
    DigitUv d[12];
} DigitUvs;

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

extern DigitUvs D_006E3610;     /* 0 to 9, the colon */
extern s16 D_006E35F0[];        /* each digit's x */
extern s16 D_0048BF18[8];       /* the countdowns (frames) */
extern u8 D_003065D2[];
extern u32 D_00239F60[];
s32 func_001AAB10(Sprite2D *s);
s32 func_001D04D0(s32 id);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AE430(s32 a, s32 b);
s32 func_0019CD60(s32 n, s32 *handles);
void func_001AE480(s32 n);

/* Digit n (10: the colon) at place `at`. */
void func_00660E90(s8 at, s8 n);
#ifdef NON_MATCHING   /* first draft */
void func_00660E90(s8 at, s8 n) {
    DigitUvs t = D_006E3610;
    Sprite2D s;

    s.x = D_006E35F0[at];
    s.y = 0x18;
    s.w = t.d[n].w;
    s.h = t.d[n].h;
    s.color = 0xFFFFFFFF;
    s.u0 = t.d[n].u;
    s.v0 = t.d[n].v;
    s.u1 = s.u0 + s.w;
    s.v1 = s.v0 + s.h;
    func_001AAB10(&s);
}
#endif

/* 0x133: countdown args[2] is shown */
s32 func_00660C40(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00660C40(u32 *args) {
    s32 h;
    s32 t;
    s32 min;
    s32 sec;
    s32 cs;

    if (D_0048BF60.unk1E[0] == 0) {
        h = func_001D04D0(0x2500);
        func_001AE9C0(0x6C, 1);
        func_001AE430(4, 5);
        func_0019CD60(1, &h);
        func_001AE9C0(4, h);
        func_001AE480(0);
        t = D_0048BF18[args[2]];
        min = t / 1800;
        sec = (t % 1800) / 30;
        cs = (t % 30) * 100 / 30;
        if (min >= 100) {
            min = 99;
        }
        if (min < 0) {
            min = 0;
        }
        if (sec >= 60) {
            sec = 59;
        }
        if (sec < 0) {
            sec = 0;
        }
        if (cs >= 100) {
            cs = 99;
        }
        if (cs < 0) {
            cs = 0;
        }
        func_00660E90(0, (s8)min / 10);
        func_00660E90(1, (s8)min % 10);
        func_00660E90(2, 10);
        func_00660E90(3, (s8)sec / 10);
        func_00660E90(4, (s8)sec % 10);
        func_00660E90(5, 10);
        func_00660E90(6, (s8)cs / 10);
        func_00660E90(7, (s8)cs % 10);
        func_001AE9C0(0x6C, 0);
    }
    return 0;
}
#endif

/* 0x134: switch args[0]'s zones set off, and on again: a sound (args[3]) for args[2] frames... */
s32 func_00660F70(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00660F70(u32 *args) {
    s32 id = args[0];
    s32 a = args[1];
    s32 b = U16(2);
    u16 c = U16(3);
    s16 d = S16(4);
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                func_00593FA0(z);
                z->on = 1;
                z->unk50 = c;
                GAME(z->unk6A, FIELD(z, s16, 0x68)) = d;
                FIELD(z, s16, GAME(0x6C, 0x6A)) = 0;
                z->unk74 = a;
                ZS32(z, 0x70) = b;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}
#endif

extern s16 D_0048B5B0[][0x80];

/* 0x140 */
s32 func_006612F0(u32 *args) {
    D_0048B5B0[args[0]][args[1]] = args[2];
    return 0;
}

/* 0x152: if everyone is alive (args[0] 0: if someone isn't) */
s32 func_006615C0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006615C0(u32 *args) {
    s32 i;

    IF_BEGINS();
    if (args[0] != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            if (func_00634640(&D_00476DD0[i], 0) != 0) {
                SKIP();
            }
        }
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (func_00634640(&D_00476DD0[i], 0) != 0) {
            return 0;
        }
    }
    SKIP();
}
#endif

/* 0x153: if args[1] characters are in room args[0] alive (6: all; 7 to 11: 1 to 5 there dead);
   room -1: if args[1] play; args[2] 0: if not */
s32 func_006616D0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006616D0(u32 *args) {
    u32 room = args[0];
    u32 want = args[1];
    s32 v = args[2];
    s32 n = 0;
    s32 alive = 1;
    s32 dead = 0;
    u32 i;

    IF_BEGINS();
    if (room == 0xFFFFFFFF) {
        if (want == (u32)D_0023BE14) {
            n = 1;
        }
    } else {
        if (want >= 7) {
            want -= 6;
            alive = 0;
            dead = 1;
        }
        if (want == 6) {
            want = (u32)D_0023BE14;
        }
        for (i = 0; i < (u32)D_0023BE14; i++) {
            if (room == D_00476DD0[i].unk1E2) {
                if (func_00634640(&D_00476DD0[i], 0) == 0) {
                    n += alive;
                } else {
                    n += dead;
                }
            }
        }
        if (want != 5) {
            n = want == n;
        }
    }
    if ((v == 1 && n == 0) || (v == 0 && n != 0)) {
        SKIP();
    }
    return 0;
}
#endif

extern u8 D_0048BBE0[];         /* per item: who has it (player + 1) */

/* 0x156: if player (args[0] 0) or character (1) args[1] is what args[2] and args[3] say (args[4]) */
s32 func_00661930(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00661930(u32 *args) {
    u32 by = args[0];
    u32 who = args[1];
    u32 what = args[2];
    s32 a = args[3];
    s32 v = args[4];
    u32 p = 0xFF;
    s32 is = 0;
    DrawObjFull *o;
    u32 i;

    IF_BEGINS();
    if (by == 0) {
        p = who;
        if (who == 4) {
            p = D_0048BF60.unk1D;
        }
    } else if (by == 1) {
        for (i = 0; i < (u32)D_0023BE14; i++) {
            if (who == D_00476DD0[i].unkB98) {
                p = i;
                break;
            }
        }
    }
    if (p < (u32)D_0023BE14) {
        o = &D_00476DD0[p];
        switch (what) {
        case 0:             /* the player (bit 31: any of these) */
            if (a & 0x80000000) {
                if (a & 0xF & (1 << o->kind)) {
                    is = 1;
                }
            } else if (o->kind == a) {
                is = 1;
            }
            break;
        case 1:             /* the character */
            if (a & 0x80000000) {
                if (a & 0xFF & (1 << o->unkB98)) {
                    is = 1;
                }
            } else if (o->unkB98 == a) {
                is = 1;
            }
            break;
        case 2:
            if ((u8)o->unkB99 == a) {
                is = 1;
            }
            break;
        case 3:             /* dead (1: or down) */
            if (func_00634640(o, 0) != 0) {
                is = 1;
            }
            if (a == 1 && is == 0 && (o->unkBA0 & 8)) {
                is = 1;
            }
            break;
        case 4:             /* in room a */
            if (func_00634640(o, 0) == 0 && o->unk1E2 == a) {
                is = 1;
            }
            break;
        case 5:             /* who has item a */
            if (o->kind + 1 == D_0048BBE0[a]) {
                is = 1;
            }
            break;
        case 6:
            if (func_001AF4D0() == 1) {
                if (o->unkBA0 & GAME(0x20, 0x40)) {
                    is = 1;
                }
            } else if (o->unkBA0 & 0x100) {
                is = 1;
            }
            break;
        case 7:             /* a partner */
            if (func_001AF4D0() == 1 && o->isNpc != 0) {
                is = 1;
            }
            break;
        }
    } else {
        is = v ^ 1;
    }
    if (is == v) {
        return 0;
    }
    SKIP();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00661930(u32 *args) {
    DrawObjFull *temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s0;
    u32 temp_a2;
    u32 temp_a4;
    u32 temp_v1;
    u32 var_a3;

    u32 var_v0;

    var_v0 = 0xFF;
    temp_a2 = FIELD(args, u32, 0);
    temp_a4 = FIELD(args, u32, 4);
    temp_v1 = FIELD(args, u32, 8);
    temp_s3 = FIELD(args, s32, 0xC);
    temp_s2 = FIELD(args, s32, 0x10);
    *(&D_0048BEE8[D_0048BF51]) += 1;
    if (temp_a2 == 0) {
        var_v0 = temp_a4;
        if (temp_a4 == 4) {
            var_v0 = (u32)D_0048BF60.unk1D;
        }
    } else if (temp_a2 == 1) {
        var_a3 = 0;
loop_8:
        if (var_a3 < (u32)D_0023BE14) {
            if (temp_a4 == D_00476DD0[var_a3].unkB98) {
                var_v0 = var_a3;
            } else {
                var_a3 += 1;
                goto loop_8;
            }
        }
    }
    var_s0 = 0;
    if (var_v0 < (u32)D_0023BE14) {
        temp_s1 = &D_00476DD0[var_v0];
        switch (temp_v1) {
        case 0:
            if (temp_s3 & 0x80000000) {
                if (temp_s3 & 0xF & (1 << temp_s1->kind)) {
                    var_s0 = 1;
                }
            } else if (temp_s1->kind == temp_s3) {
                var_s0 = 1;
            }
            break;
        case 1:
            if (temp_s3 & 0x80000000) {
                if (temp_s3 & 0xFF & (1 << temp_s1->unkB98)) {
                    var_s0 = 1;
                }
            } else if (temp_s1->unkB98 == temp_s3) {
                var_s0 = 1;
            }
            break;
        case 2:
            if ((u8)temp_s1->unkB99 == temp_s3) {
                var_s0 = 1;
            }
            break;
        case 6:
            if (func_001AF4D0() == 1) {
                if (temp_s1->unkBA0 & 0x40) {
                    var_s0 = 1;
                }
            } else if (temp_s1->unkBA0 & 0x100) {
                var_s0 = 1;
            }
            break;
        case 8:
            if (!(func_00634640(temp_s1, 0) & 0xFF)) {
                if (D_00306590.unk22 == temp_s3) {
                    var_s0 = 1;
                } else {
                case 4:
                    goto block_33;
                }
            } else {
block_33:
                if (!(func_00634640(temp_s1, 0) & 0xFF) && (temp_s1->unk1E2 == temp_s3)) {
                    var_s0 = 1;
                }
            }
            break;
        case 5:
            if ((temp_s1->kind + 1) == D_0048BBE0[temp_s3]) {
                var_s0 = 1;
            }
            break;
        case 3:
            if (func_00634640(temp_s1, 0) != 0) {
                var_s0 = 1;
            }
            if ((temp_s3 == 1) && (var_s0 == 0) && (temp_s1->unkBA0 & 8)) {
                var_s0 = 1;
            }
            break;
        case 7:
            if ((func_001AF4D0() == 1) && (temp_s1->isNpc != 0)) {
                var_s0 = 1;
            }
            break;
        }
    } else {
        var_s0 = temp_s2 ^ 1;
    }
    if (var_s0 == temp_s2) {
        return 0;
    }
    func_0065AAF0();
    return 2;
}
#endif
#endif

/* The zone of kind 12 (sub-kind 0) with id n, or NULL. */
static inline Zone *area_zone(s32 n) {
    Zone *z;

    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 12 && z->u.id == 0 && z->unk44 == n) {
            return z;
        }
    }
    return NULL;
}

/* 0x157: event flag (args[1] 0) or scene bit args[2] is set when player (args[3] 0) or character
   args[4] is alive in area args[0] */
s32 func_00661C30(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00661C30(u32 *args) {
    s32 scene = args[1];
    u32 flag = args[2];
    u8 who = U8(4);
    Zone *z;
    DrawObjFull *o;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = area_zone(args[0]);
    if (z == NULL) {
        return 0;
    }
    z->on = 1;
    if (args[3] == 0) {
        if (who == 4) {
            who = D_0048BF60.unk1D;
        }
        o = &D_00476DD0[who];
    } else {
        for (o = D_00476DD0; o < &D_00476DD0[4]; o++) {
            if (o->unkB98 == who) {
                break;
            }
        }
    }
    if (o <= &D_00476DD0[3]) {
        if (func_00634640(o, 0) != 0) {
            return 0;
        }
        if (func_005AC010(z, o->unk38) == 1) {
            if (scene == 0) {
                func_005403E0(flag, 1);
            } else {
                D_0048AC10[flag >> 5] |= 1 << (flag & 0x1F);
            }
        }
    }
    return 0;
}
#endif

/* 0x159 */
s32 func_00661E90(u32 *args);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_00661E90(u32 *args) {
    IF_BEGINS();
    if (args[0] == 0) {
        if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x80, 0x20)) {
            SKIP();
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00661E90(u32 *args) {
    *(&D_0048BEE8[D_0048BF51]) += 1;
    if (*args != 0) {
        if (!(FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x20)) {
            func_0065AAF0();
            return 2;
        }

        return 0;
    }
    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x20) {
        func_0065AAF0();
        return 2;
    }
    return 0;
}
#endif
#endif

/* ---- items again ---- */

ItemSlot *func_00584500(s16 kind, u16 *n);
ItemInfo *func_00583E30(u8 item);
s32 func_00583EA0(u8 item, u32 mask);
void func_005628C0(s16 n);
void func_00562A10(s16 n, s8 a);
void func_00562AB0(s16 n, s16 a);
u8 func_005C14C0(DrawObjFull *o, u16 kind);
void func_00650050(void);

/* 0x170: item args[0] has args[1] left */
#ifndef VERSION_F2
s32 func_00662990(u32 *args) {
    u16 n;
    u16 kind = U16(0);
    s16 left = S16(1);
    ItemSlot *it;

    if (func_001AF4D0() == 1 && (D_0048BF60.unkC6 & 1) && kind == 0x1F) {
        return 0;
    }
    it = func_00584500(kind, &n);
    if (it != NULL && it->active != 0) {
        if (func_00583E30(it->index)->max < left) {
            left = func_00583E30(it->index)->max;
        }
        if (func_00583EA0(it->index, 0x40000) != 0 && left == 0) {
            func_005628C0(kind);
        } else {
            it->unk24 = left;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00662990(u32 *args) {
    u8 frame[0x50];
    ItemSlot *temp_v0;
    s16 var_s0;
    s64 temp_s1;
    s64 var_s1;

    u16 temp_a1;

    var_s0 = FIELD(args, s16, 4);
    temp_a1 = FIELD(args, u16, 0);
    if (D_0048BF60.unkC6 & 1) {
        var_s1 = (s64)(s64)temp_a1 << 0x30;
        if ((temp_a1 & 0xFFFF) != 0x1F) {
            goto block_4;
        }
    } else {
        var_s1 = (s64)(s64)temp_a1 << 0x30;
block_4:
        temp_s1 = var_s1 >> 0x30;
        temp_v0 = func_00584500((s16)temp_s1, (u16 *)(frame + 0x4E));
        if (temp_v0 != NULL) {
            if (temp_v0->active != 0) {
                if (func_00583E30(temp_v0->index)->max < var_s0) {
                    var_s0 = func_00583E30(temp_v0->index)->max;
                }
                if ((func_00583EA0(temp_v0->index, 0x40000) != 0) && (var_s0 == 0)) {
                    func_005628C0((s16)temp_s1);
                } else {
                    temp_v0->unk24 = var_s0;
                }
            }
        }
    }
    return 0;
}
#endif

/* 0x171 */
s32 func_00662A90(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00662A90(u32 *args) {
    s16 n = S16(0);

    func_00562A10(n, S8(1));
    return 0;
}
#endif

/* 0x172: scene bit args[1]: whether we have item kind args[0] */
s32 func_00662AC0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00662AC0(u32 *args) {
    DrawObjFull *o = &D_00476DD0[D_0048BF60.unk1D];
    u32 n = args[1];
    u16 kind = U16(0);

    if (o == NULL || o->active == 0 || o->isNpc != 0) {
        return 0;
    }
    if (func_005C14C0(o, kind) != 0) {
        D_0048AC10[n >> 5] |= 1 << (n & 0x1F);
    } else {
        D_0048AC10[n >> 5] &= ~(1 << (n & 0x1F));
    }
    return 0;
}
#endif

/* 0x174 */
s32 func_00662D60(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00662D60(u32 *args) {
    s16 n = S16(0);

    func_00562AB0(n, S16(1));
    return 0;
}
#endif

/* 0x192: nothing (in the release) */
s32 func_00662E80(u32 *args) {
    return 0;
}

/* 0x193 */
s32 func_00662E90(u32 *args) {
    func_00650050();
    return 0;
}

/* ---- offline (the table D_00708490): for the partners' rooms too, whether it is ours or not ---- */

#include "sgl.h"

extern s32 D_0023C008;          /* the room it runs for */
extern s32 D_0023C00C;          /* 0: ours */
void func_00540CC0(DrawObjFull *o, s32 a);
void func_00588E30(Job *j);
void func_00825E30(s32 mode);

/* 0x95 */
s32 func_006CD740(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006CD740(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];
    u32 flag = args[4];
    Job *j;

    if (D_00472F90[D_00306590.unk1C][args[2]] <= 0 && !BIT(D_0048AD90, flag)) {
        j = &D_00387670[D_0048BF60.unk1D][args[3]];
        if (j->active != 0 && j->fn == D_006D67AC[0] && j->step == 6) {
            func_005C4260();
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x1C);
            if (((JobDoor *)j->args[1])->kind == 2) {
                func_005405F0(((JobDoor *)j->args[1])->arg, 0, D_0048BF60.unk1D);
            }
            if (j->shown != 0) {
                func_0064E7A0(j->args[0], 0, 0, D_0048BF60.unk1D);
            }
            func_00588E30(j);
        }
        func_00540270(&D_00476DD0[D_0048BF60.unk1D], SCRIPT_DATA->models[n], v != 0 ? 6 : v);
        func_005403E0(flag, 1);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006CD740(u32 *args) {
    Job *temp_s0;
    s32 temp_a0;
    s32 var_s2;
    u32 temp_s1;

    u32 temp_s3;

    temp_s3 = FIELD(args, u32, 0);
    var_s2 = FIELD(args, s32, 4);
    temp_s1 = FIELD(args, u32, 0x10);
    if ((((FIELD(((FIELD(args, s32, 8) * 2) + (F2_D_00476DD0 + 0x910 + (D_00306590.unk1C << 6))), s16, 0) <= 0) ? 1 : 0) != 0) && !(D_0048AD90[temp_s1 >> 5] & (1 << (temp_s1 & 0x1F)))) {
        temp_s0 = &D_00387670[D_0048BF60.unk1D][FIELD(args, s32, 0xC)];
        if ((temp_s0->active != 0) && (temp_s0->fn == (void *)*D_006D67AC) && (temp_s0->step == 6)) {
            func_005C4260();
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x1C);
            temp_a0 = temp_s0->args[1];
            if (FIELD(temp_a0, s32, 0x58) == 2) {
                func_005405F0(FIELD(temp_a0, u32, 0x5C), 0, D_0048BF60.unk1D);
            }
            if (temp_s0->shown != 0) {
                func_0064E7A0(temp_s0->args[0], 0, 0, (s32)D_0048BF60.unk1D);
            }
            func_00588E30(temp_s0);
        }
        if (var_s2 != 0) {
            var_s2 = 6;
        }
        func_00540270(&D_00476DD0[D_0048BF60.unk1D], FIELD((FIELD(D_00306590.script, s32, 0x8004) + temp_s3), u8, 0) & 0xFF, var_s2 & 0xFF);
        func_005403E0((s32)temp_s1, 1);
    }
    return 0;
}
#endif
#endif

/* Every switch of the partners' copy of the room. */
#define FOR_SWITCHES(test, body) \
    w = D_0084E2B0[D_0023C008].sw; \
    for (i = 0; i < D_0084E2B0[D_0023C008].n; i++, w++) { \
        if (test) { \
            body; \
        } \
    }

/* 0x54 */
s32 func_006CDEE0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CDEE0(u32 *args) {
    Zone *z;
    SglSwitch *w;
    s32 i;
    s32 id = args[0];
    s32 v = args[1];
    u8 b = args[2];

    if (D_0023C00C == 0) {
        FOR_ZONES(z->kind == 0, if (z->u.id == id) { z->unk6C = v; z->unk72 = b; })
    }
    FOR_SWITCHES(w->on != 0 && w->kind == 0 && w->id == id, w->val = v)
    return 0;
}
#endif

/* 0x59 */
s32 func_006CE160(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CE160(u32 *args) {
    Zone *z;
    SglSwitch *w;
    s32 i;
    s32 id = args[0];

    if (D_0023C00C == 0) {
        if (D_0023BD88 == 0x80) {
            return 0;
        }
        z = D_0023BD90;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && ZS32(z, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    FOR_SWITCHES(w->kind == 3 && w->id == id && (w->id2 == 1 || w->id2 == 3), w->on = 0)
    return 0;
}
#endif

/* 0x5A */
s32 func_006CE2C0(u32 *args) {
    D_0048AEB0[args[0]] = args[1];
    func_00825E30(2);
    return 0;
}

/* 0x5B, 0x5C */
s32 func_006CE300(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CE300(u32 *args) {
    Zone *z;
    SglSwitch *w;
    s32 i;
    s32 id = args[0];

    if (D_0023C00C == 0) {
        FOR_ZONES(z->kind == 1, if (z->u.id == id) { z->on = 1; })
    }
    FOR_SWITCHES(w->kind == 1 && w->id == id, w->on = 1)
    return 0;
}
#endif

s32 func_006CE400(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CE400(u32 *args) {
    Zone *z;
    SglSwitch *w;
    s32 i;
    s32 id = args[0];

    if (D_0023C00C == 0) {
        FOR_ZONES(z->kind == 1, if (z->u.id == id) { z->on = 0; })
    }
    FOR_SWITCHES(w->kind == 1 && w->id == id, w->on = 0)
    return 0;
}
#endif

/* 0x5D, 0x5E */
#define SGL_DOORS_ON(v) \
    Zone *z; \
    SglSwitch *w; \
    s32 i; \
    s32 id = args[0]; \
\
    if (D_0023C00C == 0) { \
        if (D_0023BD88 == 0x80) { \
            return 0; \
        } \
        z = D_0023BD90; \
        while (z != NULL) { \
            if (z->kind == 0) { \
                if (z->u.id == id) { \
                    z->on = v; \
                } \
                z = z->next; \
            } else if (z->kind == 2) { \
                if (z->u.id == id) { \
                    z->on = v; \
                } \
                z = z->next; \
            } else { \
                z = z->next; \
            } \
        } \
    } \
    FOR_SWITCHES((w->kind == 0 || w->kind == 2) && w->id == id, w->on = v) \
    return 0;

s32 func_006CE500(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CE500(u32 *args) {
    SGL_DOORS_ON(1)
}
#endif

s32 func_006CE630(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CE630(u32 *args) {
    SGL_DOORS_ON(0)
}
#endif

void func_00827130(f32 *pos, s32 room, s32 place);
void func_00823340(DrawObjFull *o, s32 a);
void func_0082A690(DrawObjFull *o, s32 a);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *o, s32 a);
void func_00822150(DrawObjFull *o, s32 a);
void func_006196E0(DrawObjFull *o);

/* A partner who isn't in our room isn't drawn. */
#define NOT_HERE(o) \
    if ((o)->unk1E2 != D_00306590.unk1C) { \
        (o)->visible = 0; \
        (o)->unkBA4 &= 0xFFFF3FFF; \
        (o)->unkCEC = 0; \
        (o)->unkCF0 = 0; \
        (o)->unkCE8 = -1; \
    }

/* 0x1A2: partner args[0] is at place args[2] of room args[1] now */
s32 func_006CF160(u32 *args);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006CF160(u32 *args) {
    s32 room = args[1];
    s32 place = args[2];
    DrawObjFull *o = &D_00476DD0[args[0]];
    s32 n;

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->unk1E2 = room;
    o->unk100C = place;
    func_00827130(o->unk38, room, place);
    func_00823340(o, 0);
    func_0082A690(o, 0);
    NOT_HERE(o)
    o->unk54F = 0;
    GO_ON(o, 0);
    n = func_00829690(room, place);
    if (n != -1) {
        o->unk1054 = n;
        o->unk100D = place;
        o->unk1058 = room;
        if (func_00829830(o, 1) == -1) {
            return 0;
        }
    }
    func_00822150(o, 1);
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_007E94E0(DrawObjFull *arg0, s32 arg1);

s32 func_006CF160(u32 *args) {
    DrawObjFull *temp_s2;
    s32 temp_s0;
    s32 temp_s1;

    s32 temp_v0;

    temp_s1 = FIELD(args, s32, 4);
    temp_s0 = FIELD(args, s32, 8);
    temp_s2 = &D_00476DD0[FIELD(args, u32, 0)];
    if (temp_s2->active != 0) {
        if (temp_s2->isNpc == 0) {
            return 0;
        }
        temp_s2->unk1E2 = (u16)temp_s1;
        temp_s2->unk100C = (s8)temp_s0;
        func_00827130(temp_s2->unk38, temp_s1, temp_s0);
        func_00823340(temp_s2, 0);
        func_0082A690(temp_s2, 0);
        if (temp_s2->unk1E2 != D_00306590.unk1C) {
            temp_s2->visible = 0;
            temp_s2->unkBA4 &= 0xFFFF3FFF;
            temp_s2->unkCEC = 0;
            temp_s2->unkCF0 = 0;
            temp_s2->unkCE8 = -1;
        }
        temp_s2->unk54F = 0;
        temp_s2->act[0] = 1;
        temp_s2->act[1] = 0;
        temp_s2->act[2] = 0;
        temp_s2->act[3] = 0;
        func_00635920(temp_s2);
        temp_v0 = func_00829690(temp_s1, temp_s0);
        if (temp_v0 != -1) {
            temp_s2->unk1054 = (u16)temp_v0;
            temp_s2->unk100D = (s8)temp_s0;
            temp_s2->unk1058 = (u16)temp_s1;
            if (func_00829830(temp_s2, 1) == -1) {
            } else {
                goto block_10;
            }
        } else {
block_10:
            F2_func_007E94E0(temp_s2, 1);
        }
        return 0;
    }
    return 0;
}
#endif
#endif

/* 0x1A3: partner args[0]'s reaction args[1] */
s32 func_006CF2C0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006CF2C0(u32 *args) {
    u32 p = args[0];
    s32 a = args[1];
    DrawObjFull *o = &D_00476DD0[p];

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->unkAD4 = 1;
    o->unkAD5 = a;
    o->unk92 = S16(2);
    NOT_HERE(o)
    o->unk54F = 0;
    GO_ON(o, 0);
    if (p != 0 && D_00306590.unk1C != o->unk1E2 && a == 0x25) {
        func_006196E0(o);
    }
    func_00823340(o, 0);
    func_0082A690(o, 0);
    return 0;
}
#endif

/* 0x1AC: if bit args[1] of set args[0] (0x40 bytes each) of the scene's is args[2] */
s32 func_006CF9B0(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_006CF9B0(u32 *args) {
    u32 set = args[0];
    u32 n = args[1];
    s32 v = args[2];

    if (set >= 3) {
        return 0;
    }
    IF_BEGINS();
    if (v != 0) {
        if (!((1 << (n & 0x1F)) & (&D_0048AC10[set * 0x10])[n >> 5])) {
            SKIP();
        }
    } else if ((1 << (n & 0x1F)) & (&D_0048AC10[set * 0x10])[n >> 5]) {
        SKIP();
    }
    return 0;
}
#endif

/* 0x1AD */
s32 func_006CFAA0(u32 *args) {
    u32 p = args[0];
    DrawObjFull *o;

    if (p >= 3) {
        return 0;
    }
    o = &D_00476DD0[p];
    if (o->active == 0) {
        return 0;
    }
    o->unk31[1] = 1;
    o->unkBA0 |= GAME(0x400000, 0x10000000);
    return 0;
}

ItemSlot *func_005626B0(u16 a, u16 kind, s16 n);
void func_00836C40(DrawObjFull *o, u8 item, s16 n);

/* 0x175: partner args[0] gets item kind args[1] */
s32 func_006CFB10(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006CFB10(u32 *args) {
    s16 p = S16(0);
    s16 kind = S16(1);
    s16 a = S16(3);
    DrawObjFull *o;
    ItemSlot *it;

    if (kind < 0 || p < 0 || p >= D_0023BE14) {
        return 0;
    }
    o = &D_00476DD0[p];
    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    it = func_005626B0(p, kind, S16(2));
    if (it != NULL) {
        func_00836C40(o, it->index, a);
    }
    return 0;
}
#endif

/* 0x176: the same for character args[0] */
s32 func_006CFBF0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006CFBF0(u32 *args) {
    s8 who = S8(0);
    s16 kind = S16(1);
    s16 a = S16(3);
    DrawObjFull *o = NULL;
    ItemSlot *it;
    s32 p;

    if (kind < 0 || who < 0 || who >= 8) {
        return 0;
    }
    for (p = 0; p < D_0023BE14; p++) {
        if (D_00476DD0[p].active != 0 && who == D_00476DD0[p].unkB98) {
            o = &D_00476DD0[p];
            break;
        }
    }
    if (o == NULL || o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    it = func_005626B0(p, kind, S16(2));
    if (it != NULL) {
        func_00836C40(o, it->index, a);
    }
    return 0;
}
#endif

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "actions.h"
#include "sce.h"

/* The other consoles' players, as their messages (NETAQ.BIN hands them out) tell us: where they are, what they do, their things. */

typedef struct {
    u8 unk0[0x74];
    u8 room[4];         /* 0x74 */
    s32 time[4];        /* 0x78 */
    f32 x[4];           /* 0x88 */
    f32 y[4];           /* 0x98 */
    f32 z[4];           /* 0xA8 */
} MapMarks;             /* the map's marks of who called */

extern DrawObjFull D_00476DD0[];
extern u8 D_003967D0[][0x3C];   /* the items */
extern u8 D_00395720[][GAME(0x3C, 0x40)];
extern MapMarks *D_0023BFB8[];
extern f32 D_00239D30;

#define ITEM_LIST(i) FIELD(D_003967D0[i], s32, 0x18)
#define ITEM_OBJ(i) FIELD(D_003967D0[i], void *, 0x1C)
#define ITEM_OWNER(i) FIELD(D_003967D0[i], s16, 0x28)
#define OWNER(o) ((o)->type == 0 ? (o)->kind + 1 : (o)->unkBB4 + 5)
#define ASKED(who, a, b) FIELD(&D_00476DD0[(who) - 1], u8, 0xC78 + (a)) = (b)

void *memset(void *p, s32 c, u32 n);
void func_0018D630(void *dst, const void *src, s32 n);
void func_00191590(f32 *v, f32 angle);
s32 func_001AF0A0(void);
void func_001AF1C0(u8 player);
void func_001AF240(u8 player);
s32 func_001AF510(void);
void func_001B7760(DrawObjFull *o, s32 a);
void func_00556BD0(DrawObjFull *player);
void func_005810E0(u8 item, u8 who);
void *func_005813A0(u8 slot);
void func_00581560(u8 slot);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_005823A0(u8 ia, u8 ib);
ret_s16 func_00583880(u8 a, u8 b);
s8 func_00585C20(s8 door, u8 item);
s8 func_00585DA0(s8 door);
void func_005C0CF0(u8 player, u16 *m);
s16 func_005C1240(DrawObjFull *o);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
void func_005C15E0(DrawObjFull *p);
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n);
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot);
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop);
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, u8 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
void func_005C5A90(DrawObjFull *o, s32 a);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
DrawObjFull *func_00634C00(s32 n);
void func_00635920(DrawObjFull *o);
s32 func_006366C0(DrawObjFull *o, f32 f);
void func_006ACE70(u16 a, u8 b, u8 c);
s32 func_00650150(DrawObjFull *o, u8 *m);

/* A door's lock opened with an item: -1 it isn't for us (how 0: ours, 1: another's). */
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item);
#ifdef NON_MATCHING   /* first draft */
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item) {
    s8 r;

    if (o->type != 0) {
        return -1;
    }
    switch (how) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        break;
    }
    r = func_00585C20(door - 1, item);
    func_00585DA0(door - 1);
    if (how != 1) {
        o->unkD92 |= 0x4000;
        o->unkDA2 = item;
        o->unkDA3 = door;
    }
    return r;
}
#endif

u16 func_00631F50(DrawObjFull *o) {
    return o->unkD90;
}

/* Walks there within so many steps, instead of jumping. */
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
#ifdef NON_MATCHING   /* first draft */
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps) {
    o->unkD90 = steps != 0 ? steps : 1;
    o->unkD74[0] = to[0];
    o->unkD74[1] = to[1];
    o->unkD74[2] = to[2];
    FIELD(o, f32, 0xD80) = 0.0f;
    FIELD(o, f32, 0xD84) = 0.0f;
    FIELD(o, f32, 0xD88) = 0.0f;
    FIELD(o, s16, 0xD8E) = 0;
}
#endif

/* What is heard of him from another room. */
void func_00636C70(DrawObjFull *o, u8 how);
#ifdef NON_MATCHING   /* first draft */
void func_00636C70(DrawObjFull *o, u8 how) {
    if (o->unk1E2 == D_00306590.unk1C) {
        return;
    }
    switch (how) {
    case 0:
        func_001B7760(o, 0);
        break;
    case 1:
        if (o->act[0] == 2 && o->act[1] == 2) {
            func_001B7760(o, how);
        }
        break;
    }
}
#endif

/* The virus gauge, sent as one of four levels. */
s32 func_006371D0(DrawObjFull *o, u8 level) {
    f32 f;

    switch (level) {
    case 0:
        f = 0.0f;
        break;
    case 1:
        f = 50.0f;
        break;
    case 2:
        f = 80.0f;
        break;
    case 3:
        f = 90.0f;
        break;
    }
    return func_006366C0(o, f);
}

/* An item's change (kind 6, 0). */
void func_0064C5E0(u8 *m) {
    if (func_001AF510() != 0) {
        func_005C0CF0(m[2], (u16 *)&m[4]);
    }
}

void func_0064F5C0(s32 to, u8 *m) {
    if (m[3] == D_0048BF60.unk1D) {
        func_006ACE70(*(u16 *)&m[4], m[2], m[6]);
    }
}

/* A console tells that it is ready (GameState.unkCB). */
void func_00650100(u8 *m);
#ifdef NON_MATCHING   /* first draft */
void func_00650100(u8 *m) {
    u8 bit = 1 << m[4];

    D_0048BF60.unkCB &= ~bit;
    D_0048BF60.unkCB |= bit;
}
#endif

/* An action that brings its own place along (3: its steps as well): 0xA2, 0xAD. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00650150(DrawObjFull *o, u8 *m) {
    s32 r;

    if (m[0] != 1) {
        return 0;
    }
    switch (m[1]) {
    case 0xA2:
        if (o->unk54F == 0x16 && o->act[1] != 0xA2) {
            r = 1;
        } else {
            r = 3;
        }
        break;
    case 0xAD:
        if (o->unk54F == 0x3B && o->act[1] != 0xAD) {
            r = 1;
        } else {
            r = 3;
        }
        break;
    default:
        r = 0;
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00650150(DrawObjFull *o, u8 *m) {
    s32 var_v0;

    var_v0 = 1;
    if (FIELD(m, u8, 0) != 1) {
        var_v0 = 0;
        
        return var_v0;
    }
    switch (FIELD(m, u8, 1)) {
    case 0xA3:
        switch (o->act[1]) {
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
            return 3;
        default:
            return 1;
        }
        break;
    case 0xA2:
        if ((o->unk54F != 0x16) || (o->act[1] == 0xA2)) {
            return 3;
        }
        return var_v0;
    case 0xAD:
        if ((o->unk54F != 0x3B) || (o->act[1] == 0xAD)) {
            return 3;
        }

        return var_v0;
    default:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
    case 0xAC:
        var_v0 = 0;

        return var_v0;
    }
}
#endif
#endif

/* Someone calls: a mark on the map where he is, for a while. */
void func_006AD4C0(s32 who);
#ifdef NON_MATCHING   /* first draft */
void func_006AD4C0(s32 who) {
    DrawObjFull *o;

    if (who == D_0048BF60.unk1D || D_0023BFB8[0] == NULL) {
        return;
    }
    o = &D_00476DD0[who];
    D_0023BFB8[0]->room[who] = o->unk1E2;
    D_0023BFB8[0]->x[who] = o->unk38[0];
    D_0023BFB8[0]->y[who] = o->unk38[1];
    D_0023BFB8[0]->z[who] = o->unk38[2];
    D_0023BFB8[0]->time[who] = 90;
}
#endif

#define B(n) (p[n])
#define H(n) (*(s16 *)&p[n])
#define UH(n) (*(u16 *)&p[n])
#define W(n) (*(s32 *)&p[n])
#define F(n) (*(f32 *)&p[n])
#define PUT(o, X, Y, Z, ANGLE) { \
    (o)->unkD90 = 0; \
    (o)->unkD74[0] = X; \
    (o)->unkD74[1] = Y; \
    (o)->unkD74[2] = Z; \
    (o)->unkD8C = ANGLE; \
    (o)->unk38[0] = X; \
    (o)->unk38[1] = Y; \
    (o)->unk38[2] = Z; \
    (o)->unk92 = ANGLE; \
    FIELD(o, f32, 0xA8) = 0.0f; \
    FIELD(o, f32, 0xAC) = 0.0f; \
    FIELD(o, f32, 0xB0) = 1.0f; \
    func_00191590(&FIELD(o, f32, 0xA8), D_00239D30 * (f32)(u16)(o)->unk92 / 65536.0f); \
}

/* One message about console to - 1's player (kinds 1 to 4 of NETAQ.BIN); own: also when that is ours. */
void func_0064D140(s32 to, u8 *m, s32 own);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0064D140(s32 to, u8 *m, s32 own) {
    DrawObjFull *o;
    DrawObjFull *q;
    u8 *p;
    s32 i;
    f32 *d;
    s16 r;

    if (func_001AF510() == 0) {
        return;
    }
    if (own == 0 && to - 1 == D_0048BF60.unk1D) {
        return;
    }
    o = &D_00476DD0[to - 1];
    p = &m[4];
    o->unkD92 = 0;
    q = o;
    if (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(4, 0x200)) {
        return;
    }
    switch (m[0]) {
    case 0:
        return;
    case 1:             /* a new action */
        if (W(0x14) & 0x10000000) {         /* (of a character that he leads) */
            W(0x14) &= ~0x10000000;
            q = func_00634C00(B(0x22));
            if (q == NULL) {
                break;
            }
        }
        if (q->type == 0 && o->unk1E2 != B(0x20)) {
            func_001AF240(o->kind);
            o->unk1E2 = B(0x20);
            func_001AF1C0(o->kind);
            if (o->unk1E2 == D_00306590.unk1C) {
                func_00556BD0(o);
            }
        }
        q->unkBA0 = W(0x14);
        if (B(0x26) != 0) {
            q->unkBA4 |= 0x20000000;
        }
        if (q->unk1E2 == D_00306590.unk1C && (q->unkBA0 & GAME(0x08000000, 0x20000))) {
            q->unkBA0 &= ~GAME(0x08000000, 0x20000);
            q->unkD90 = 15;
            func_00632D80(q, &F(4), func_00631F50(q));
            q->unkD8C = H(0x10);
        } else if (!(func_00650150(q, p) & 1)) {
            PUT(q, F(4), F(8), F(0xC), H(0x10))
        }
        q->unk544 = H(0x12);
        q->unkC7C = B(0x18);
        q->unkC7F = B(0x19);
        q->unkC80[0] = B(0x1A);
        q->unkCB0 = B(0x1B);
        q->unkBC8 = H(0x1C);
        q->unkCD4 = H(0x1E);
        q->unkCDC = B(0x21);
        q->unkBAC = func_006371D0(q, B(0x23));
        q->unkCAA[0] = B(0x24);
        q->unkCAA[1] = B(0x25);
        if (func_005C1240(q) == 0 && (u16)q->unkCA8 != 0) {
            q->unkCA8 = 0;
        }
        if (q->unkC7C != 0 && (u16)q->unkCA8 == 0) {
            q->unkCA8 = func_005C1240(q);
        }
        if (q->unkB9D[1] == 0) {
            if (!(func_00650150(q, p) & 2)) {
                q->act[0] = B(0);
                q->act[1] = B(1);
                q->act[2] = B(2);
                q->act[3] = B(3);
            }
            if (func_001AF0A0() != 0 && q->act[0] == 1 && q->act[1] == 0x24 && q->act[2] == 0) {
                func_005810E0(q->unkC7F, 0xFF);
            }
            if (q->unk1E2 != D_00306590.unk1C) {
                func_00635920(q);
            }
            func_00636C70(q, 1);
        }
        break;
    case 2:             /* where he is, now and then */
        o->unkBA0 = W(0xC);
        o->unkBAC = func_006371D0(o, B(0x12));
        if (o->unk544 != 0 && (o->unkBA0 & 0x100)) {
            if (o->unk1E2 == D_00306590.unk1C) {
                o->visible = 1;
            }
            TAKE_STOP_IN(o, 0.0f);
        }
        if (o->unk1E2 == D_00306590.unk1C && (o->unkBA0 & GAME(0x08000000, 0x20000))) {
            o->unkBA0 &= ~GAME(0x08000000, 0x20000);
            o->unkD90 = 15;
            func_00632D80(o, &F(0), func_00631F50(o));
            o->unkD8C = H(0x10);
        } else {
            PUT(o, F(0), F(4), F(8), H(0x10))
            func_00636C70(q, 0);
        }
        break;
    case 3:             /* where he shoots */
        d = &FIELD(o, f32, 0xAB8);
        for (i = 7; i > 0; i--) {
            *d++ = F(0);
            p += 4;
        }
        o->unkD32 = 0;
        break;
    case 4:
        o->unkC78 = B(0);
        o->unkC79 = B(1);
        o->unkC7A = B(2);
        o->unkC7B = B(3);
        break;
    case 5:             /* hit */
        if (W(0x10) & 0x10000000) {
            W(0x10) &= ~0x10000000;
            q = func_00634C00(B(0xF));
            if (q == NULL) {
                break;
            }
        }
        q->act[0] = B(0);
        q->act[1] = B(1);
        q->act[2] = B(2);
        q->act[3] = B(3);
        q->unk1E2 = B(0xE);
        PUT(q, H(4), H(6), H(8), H(0xA))
        q->unk544 = H(0xC);
        q->unkBA0 = W(0x10);
        q->unkF4[0x54] = B(0x14);
        q->unkF4[0x55] = B(0x15);
        q->unkF4[0x56] = B(0x16);
        q->unkF4[0x57] = B(0x17);
        q->unkF4[0x4C] = B(0x18);
        q->unkF4[0x4A] = B(0x19);
        q->unkF4[0x58] = B(0x1A);
        q->unkF4[0x4D] = B(0x1B);
        q->unkF4[0x4F] = B(0x1C);
        q->unkF4[0x49] = q->act[1];
        q->unkBAC = func_006371D0(q, B(0x1D));
        FIELD(q, f32, 0x12C) = F(0x20);
        FIELD(q, f32, 0x130) = F(0x24);
        FIELD(q, f32, 0x134) = F(0x28);
        FIELD(q, s32, 0x11C) = W(0x2C);
        memset(&FIELD(q, u8, 0xB1C), 0, 0x18);
        if (q->unk1E2 != D_00306590.unk1C) {
            func_00635920(q);
        }
        break;
    case 6:
        o->unkC34[0] = F(0);
        o->unkC34[1] = F(4);
        o->unkC34[2] = F(8);
        o->unkC4C = H(0xC);
        break;
    case 7:             /* things done with items: a bit each */
        o->unkD92 = UH(0);
        o->unkDA2 = B(2);
        o->unkDA3 = B(3);
        o->unkDA4 = B(4);
        o->unkDA5 = B(5);
        o->unkC7F = B(6);
        if (o->unkD92 == 0) {
            break;
        }
        if (o->unkD92 & 0x40) {             /* something else in hand */
            if (o->unkC7C != o->unkC7F) {
                ITEM_LIST(o->unkC7C) |= 1;
                func_00581560(o->unkC7C);
                o->unkC7C = o->unkC7F;
                ITEM_LIST(o->unkC7C) |= 1;
                ITEM_OWNER(o->unkC7C) = OWNER(o);
                func_005813A0(o->unkC7C);
                o->unkCA8 = func_005C1240(o);
            } else {
                ITEM_LIST(o->unkC7C) |= 1;
                func_00581560(o->unkC7C);
                o->unkC7C = 0;
                o->unkCA8 = 0;
            }
        }
        if (o->unkD92 & 1) {
            func_005C4900(o, 1, o->unkDA3, o->unkDA2);
            if (o->unkDA3 != 0) {
                ASKED(o->unkDA3, 0, 2);
                ASKED(o->unkDA3, 1, 0);
                ASKED(o->unkDA3, 2, o->unkC7A);
            }
        }
        if (o->unkD92 & 2) {
            func_005C4730(o, 1, o->unkDA2, o->unkDA3);
        }
        if (o->unkD92 & 4) {
            func_005C4B00(o, 1, o->unkDA4, o->unkDA2, o->unkDA3);
            if (o->unkDA4 != 0) {
                ASKED(o->unkDA4, 0, 2);
                ASKED(o->unkDA4, 1, 1);
            }
        }
        if (o->unkD92 & 0x10) {
            ITEM_LIST(o->unkC7F) |= 1;
            r = func_00581B30(o->unkC7F, &D_00476DD0[o->unkDA2]);
            switch (r) {
            case 2:
                func_005C13D0(o, o->unkC7F);
                func_005C15E0(o);
                o->unkC7F = 0;
                if (o->unkC7F == o->unkC7C) {
                    o->unkC7C = 0;
                }
                o->unkCA8 = func_005C1240(o);
                break;
            case 3:
                o->unkCA8 = func_005C1240(o);
                break;
            }
        }
        if (o->unkD92 & 0x20) {
            ITEM_LIST(o->unkC7F) |= 1;
            r = func_00581A00(o->unkC7F, &D_00476DD0[o->unkDA2]);
            switch (r) {
            case 2:
                func_005C13D0(o, o->unkC7F);
                func_005C15E0(o);
                if (o->unkC7F == o->unkC7C) {
                    o->unkC7C = 0;
                }
                o->unkCA8 = func_005C1240(o);
                o->unkC7F = 0;
                break;
            case 3:
                o->unkCA8 = func_005C1240(o);
                break;
            }
        }
        if (o->unkD92 & 0x80) {             /* two put together */
            r = func_00583880(o->unkDA2, o->unkDA3);
            if (r != 0x17 && r != 0x16 && (o->unkDA2 == o->unkC7C || o->unkDA3 == o->unkC7C)) {
                func_00581560(o->unkC7C);
                o->unkC7C = 0;
                o->unkCA8 = 0;
            }
            r = func_005823A0(o->unkDA2, o->unkDA3);
            switch (r) {
            case 2:
                func_005C13D0(o, o->unkDA2);
                break;
            case 3:
                func_005C13D0(o, o->unkDA3);
                break;
            }
            func_005C15E0(o);
        }
        if (o->unkD92 & 0x100) {
            if (o->unkDA4 != 0) {
                ASKED(o->unkDA4, 0, 2);
                ASKED(o->unkDA4, 1, 0);
                ASKED(o->unkDA4, 2, o->unkC7A);
            }
            func_005C4400(o, 1, o->unkDA4, o->unkDA2, o->unkDA3);
        }
        if (o->unkD92 & 0x200) {
            func_005C4FB0(o, 1);
        }
        if (o->unkD92 & 0x400) {
            func_005C5560(o, 1);
        }
        if (o->unkD92 & 0x800) {
            func_005C4EE0(o, 1, o->unkDA2);
        }
        if (o->unkD92 & 0x1000) {
            func_005C4270(o, 1, o->unkDA2, o->unkDA3, o->unkDA4);
        }
        if (o->unkD92 & 0x2000) {
            func_005C5A90(o, 1);
        }
        if (o->unkD92 & 0x4000) {
            func_005C5C00(o, 1, o->unkDA3, o->unkDA2);
        }
        if (o->unkD92 & 0x8000) {
            func_005C5D10(o, 1, o->unkDA2);
        }
        o->unkD92 = 0;
        break;
    case 8:             /* he and another */
        FIELD(o, s16, 0xC64) = H(0);
        o->unkC66 = H(2);
        FIELD(o, s16, 0xC68) = H(4);
        FIELD(o, s16, 0xC6A) = H(6);
        switch ((UH(2) & 0x8000) >> 15) {
        case 0:
            q = &D_00476DD0[UH(2) & 0x7FFF];
            break;
        case 1:
            q = func_00634C00(UH(2) & 0x7FFF);
            break;
        }
        if (q == NULL) {
            return;
        }
        FIELD(q, s16, 0xC64) = H(0);
        q->unkC66 = H(2);
        FIELD(q, s16, 0xC68) = H(4);
        FIELD(q, s16, 0xC6A) = H(6);
        q->unkC66 = o->kind;
        break;
    case 9:
        o->unkCB0 = B(0);
        D_00395720[o->unkCB0][0x18] = B(1);
        D_00395720[o->unkCB0][0x19] = B(2);
        break;
    case 10:
        o->unkCAA[0] = B(0);
        o->unkCAA[1] = B(1);
        func_0018D630(o->unkC84, &B(2), 4);
        break;
    case 11:            /* he says something */
        func_006AD4C0(to - 1);
        o->talkCmd = H(0xA);
        if (o->talkCmd != 0 || o->unk1E2 == D_00306590.unk1C) {
            o->unkDB4 = W(0);
            o->unkDC2 = H(4);
            o->unkDC7 = H(6);
            o->unkDC1 = B(0xC);
            o->unkDC0 = B(8);
            FIELD(o, s32, 0xDB8) = (s8)B(9);
        }
        break;
    case 12:
        func_0018D630(o->unkC84, &B(0), 4);
        break;
    case 13:
        func_0064F5C0(to, m);
        return;
    case 14:
        o->unkBA0 = W(0);
        o->unk544 = H(4);
        break;
    case 15:
        func_0018D630(&o->unkC88[1], &B(0), 4);
        break;
    }
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unkA0[0] = o->unk90;
    o->unkA0[1] = o->unk92;
    o->unkA0[2] = o->unk94;
    o->unkA0[3] = o->unk96;
    NO_STEP(o);
    if (o->unkC7C != 0) {
        if (ITEM_OBJ(o->unkC7C) == NULL || ITEM_OWNER(o->unkC7C) != OWNER(o)) {
            ITEM_OWNER(o->unkC7C) = OWNER(o);
            ITEM_LIST(o->unkC7C) |= 1;
            ITEM_OWNER(o->unkC7C) = OWNER(o);
            func_005813A0(o->unkC7C);
        }
        o->unkCA8 = func_005C1240(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u32 D_0023BE14;
extern u16 D_003967D6[][0x1E];
extern s32 D_003967E8[];
extern void *D_003967EC[][15];
extern u8 D_003967F8[][0x3C];
extern u8 D_00476968[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_00753730[];
extern u8 F2_D_00753760[];
extern u8 F2_D_00753770[];
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
f32 func_001916E0(const f32 *a, const f32 *b);
s32 func_001AF540(DrawObjFull *o);
void func_00540970(u32 n);
s32 func_00583EA0(u8 i, s32 mask);
s8 func_00584870(u8 i);
void func_0067E290(u8 slot);

void func_0064D140(s32 to, u8 *m, s32 own) {
    u8 frame[0xA0];
    Vec3 v2;
    Vec3 v;
    DrawObjFull *temp_s2;
    DrawObjFull *var_s1;
    DrawObjFull *var_s5;
    s16 var_a1;
    s16 var_a1_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_v1;
    s32 temp_v1_5;
    s32 var_a0_2;
    s32 var_v0;
    s64 temp_a0_4;
    s64 temp_v1_13;
    u16 temp_a2;
    u16 var_a0;
    u32 var_v1;
    u8 *var_a1_2;
    u8 *var_a3;
    u8 *var_s0;
    u8 temp_a0_10;
    u8 temp_a0_3;

    u8 temp_a4;

    if ((func_001AF510() != 0) && ((own != 0) || ((to - 1) != D_0048BF60.unk1D)) && (temp_a4 = FIELD(m, u8, 0), temp_a0 = to - 1, temp_s2 = &D_00476DD0[temp_a0], var_s0 = m + 4, temp_s2->unkD92 = 0, var_s1 = temp_s2, ((FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x200) == 0))) {
        switch ((temp_a4 & 0xFF)) {
            return;
        case 1:
            temp_v1 = FIELD(var_s0, s32, 0x10);
            if (!(temp_v1 & 0x80000) || (FIELD(var_s0, s32, 0x10) = (s32)(temp_v1 & ~0x80000), var_s1 = func_00634C00((s32)FIELD(var_s0, u8, 0x1D)), (var_s1 != NULL))) {
                if ((var_s1->type == 0) && (temp_s2->unk1E2 != FIELD(var_s0, u8, 0x14))) {
                    func_001AF240((s32)temp_s2->kind);
                    temp_s2->unk1E2 = (u16)FIELD(var_s0, u8, 0x14);
                    func_001AF1C0(temp_s2->kind);
                }
                var_s1->unkBA0 = FIELD(var_s0, s32, 0x10);
                if (FIELD(var_s0, u8, 0x20) != 0) {
                    var_s1->unkBA4 |= 0x20000000;
                }
                if (var_s1->unk1E2 == D_00306590.unk1C) {
                    if (var_s1->unkBA0 & 0x20000) {
                        v2.x = (f32)FIELD(var_s0, s16, 4);
                        v2.y = FIELD(var_s0, f32, 8);
                        v2.z = (f32)FIELD(var_s0, s16, 6);
                        var_s1->unkBA0 &= 0xFFFDFFFF;
                        var_s1->unkD90 = 0xF;
                        func_00632D80(var_s1, &v2.x, func_00631F50(var_s1));
                        var_s1->unkD8C = FIELD(var_s0, s16, 0xC);
                    } else {
                        goto block_18;
                    }
                } else {
block_18:
                    if (!(func_00650150(var_s1, var_s0) & 1)) {
                        var_s1->unkD90 = 0;
                        var_s1->unkD74[0] = (f32)FIELD(var_s0, s16, 4);
                        var_s1->unkD74[1] = FIELD(var_s0, f32, 8);
                        var_s1->unkD74[2] = (f32)FIELD(var_s0, s16, 6);
                        var_s1->unkD8C = FIELD(var_s0, s16, 0xC);
                        var_s1->unk38[0] = (f32)FIELD(var_s0, s16, 4);
                        var_s1->unk38[1] = FIELD(var_s0, f32, 8);
                        var_s1->unk38[2] = (f32)FIELD(var_s0, s16, 6);
                        var_s1->unk92 = FIELD(var_s0, s16, 0xC);
                        var_s1->unkA8 = 0;
                        var_s1->unkAC = 0;
                        var_s1->unkB0 = 0x3F800000;
                        func_00191590((f32 *) &var_s1->unkA8, (D_00239D30 * (f32)(u16)var_s1->unk92) / 65536.0f);
                    }
                }
                var_s1->unk544 = FIELD(var_s0, s16, 0xE);
                var_s1->unkC7C = FIELD(var_s0, u8, 0x16);
                var_s1->unkC7F = FIELD(var_s0, u8, 0x17);
                var_s1->unkC80[0] = FIELD(var_s0, u8, 0x18);
                var_s1->unkCB0 = FIELD(var_s0, u8, 0x19);
                var_s1->unkBC8 = FIELD(var_s0, s16, 0x1A);
                var_s1->unkCDC = FIELD(var_s0, u8, 0x1C);
                var_s1->unkBAC = func_006371D0(var_s1, FIELD(var_s0, u8, 0x15));
                var_s1->unkCAA[0] = FIELD(var_s0, u8, 0x1E);
                var_s1->unkCAA[1] = FIELD(var_s0, u8, 0x1F);
                if ((func_005C1240(var_s1) == 0) && ((u16)var_s1->unkCA8 != 0)) {
                    var_s1->unkCA8 = 0;
                }
                if ((var_s1->unkC7C != 0) && ((u16)var_s1->unkCA8 == 0)) {
                    var_s1->unkCA8 = func_005C1240(var_s1);
                }
                if (var_s1->unkB9D[1] == 0) {
                    if (!(func_00650150(var_s1, var_s0) & 2)) {
                        var_s1->act[0] = FIELD(m, u8, 4);
                        var_s1->act[1] = FIELD(var_s0, u8, 1);
                        var_s1->act[2] = FIELD(var_s0, u8, 2);
                        var_s1->act[3] = FIELD(var_s0, u8, 3);
                    }
                    if (var_s1->act[0] == 2) {
                        if (var_s1->act[1] == 0x32 || var_s1->act[1] == 0x15 || var_s1->act[1] == 0x12 || var_s1->act[1] == 0xE || var_s1->act[1] == 0xD || var_s1->act[1] == 0xC || var_s1->act[1] == 4 || var_s1->act[1] == 3 || var_s1->act[1] == 2) {
                            FIELD(var_s1, u8, 0xBD3) = (u8)FIELD(var_s0, u8, 0x21);
                        }
                    }
                    if ((func_001AF0A0() != 0) && (var_s1->act[0] == 1) && (var_s1->act[1] == 0x24) && (var_s1->act[2] == 0)) {
                        func_005810E0(var_s1->unkC7F, 0xFF);
                    }
                    if (var_s1->unk1E2 != D_00306590.unk1C) {
                        func_00635920(var_s1);
                    } else if (var_s1->act[2] == 0) {
                        func_00635920(var_s1);
                    }
                    func_00636C70(var_s1, 1);
                }
            }
        default:
block_178:
            temp_s2->unk44[0] = temp_s2->unk38[0];
            temp_s2->unk44[1] = temp_s2->unk38[1];
            temp_s2->unk44[2] = temp_s2->unk38[2];
            temp_s2->unkA0[0] = temp_s2->unk90;
            temp_s2->unkA0[1] = temp_s2->unk92;
            temp_s2->unkA0[2] = temp_s2->unk94;
            temp_s2->unkA0[3] = temp_s2->unk96;
            NO_STEP(temp_s2);
            if (temp_s2->unkC7C != 0) {
                temp_a0_2 = temp_s2->unkC7C & 0xFF;
                if (*D_003967EC[temp_a0_2] != NULL) {
                    if (temp_s2->type == 0) {
                        var_v0 = temp_s2->kind + 1;
                    } else {
                        var_v0 = temp_s2->unkBB4 + 5;
                    }
                    if (FIELD(D_003967F8[temp_a0_2], u16, 0) != var_v0) {
                        goto block_184;
                    }
                } else {
block_184:
                    if (temp_s2->type == 0) {
                        var_a0 = temp_s2->kind + 1;
                    } else {
                        var_a0 = temp_s2->unkBB4 + 5;
                    }
                    FIELD(D_003967F8[temp_a0_2], u16, 0) = var_a0;
                    *((u8 *)D_003967E8 + (temp_s2->unkC7C * 0x3C)) |= 1;
                    if (temp_s2->type == 0) {
                        var_a1 = temp_s2->kind + 1;
                    } else {
                        var_a1 = temp_s2->unkBB4 + 5;
                    }
                    FIELD(D_003967F8[temp_s2->unkC7C], s16, 0) = var_a1;
                    func_005813A0(temp_s2->unkC7C);
                }
                temp_s2->unkCA8 = func_005C1240(temp_s2);
            }
            break;
        case 2:
            temp_s2->unkBA0 = (s32)FIELD(m, s32, 4);
            temp_s2->unkBAC = func_006371D0(temp_s2, (u8)FIELD(var_s0, s8, 0xE));
            if ((temp_s2->unk544 != 0) && (temp_s2->unkBA0 & 0x100)) {
                if (temp_s2->unk1E2 == D_00306590.unk1C) {
                    temp_s2->visible = 1;
                }
                temp_s2->unk54F = 0;
                temp_s2->unk548 &= ~1;
                temp_s2->act[0] = 1;
                temp_s2->act[1] = 0;
                temp_s2->act[2] = 1;
                temp_s2->act[3] = 0;
                func_00635920(temp_s2);
                func_005A4490(temp_s2, 0x2050, 0.0f, 0.0f);
                func_0055C4E0((void *) temp_s2);
            }
            FIELD((frame + 0x70), f32, 0) = temp_s2->unk38[0];
            FIELD((frame + 0x70), f32, 4) = (f32)temp_s2->unk38[1];
            FIELD((frame + 0x70), f32, 8) = (f32)temp_s2->unk38[2];
            v.x = (f32)FIELD(var_s0, s16, 4);
            v.y = FIELD(var_s0, f32, 8);
            v.z = (f32)FIELD(var_s0, s16, 6);
            if ((temp_s2->unk1E2 == D_00306590.unk1C) && (temp_a1_2 = temp_s2->unkBA0, ((temp_a1_2 & 0x20000) != 0))) {
                temp_s2->unkBA0 = temp_a1_2 & 0xFFFDFFFF;
                temp_s2->unkD90 = 0xF;
                func_00632D80(temp_s2, &v.x, func_00631F50(temp_s2));
                temp_s2->unkD8C = FIELD(var_s0, s16, 0xC);
            } else {
                temp_s2->unkD90 = 0;
                temp_s2->unkD74[0] = FIELD(&v.x, f32, 0);
                temp_s2->unkD74[1] = FIELD(&v.x, f32, 4);
                temp_s2->unkD74[2] = FIELD(&v.x, f32, 8);
                temp_s2->unkD8C = FIELD(var_s0, s16, 0xC);
                temp_s2->unk38[0] = FIELD(&v.x, f32, 0);
                temp_s2->unk38[1] = FIELD(&v.x, f32, 4);
                temp_s2->unk38[2] = FIELD(&v.x, f32, 8);
                temp_s2->unk92 = FIELD(var_s0, s16, 0xC);
                temp_s2->unkA8 = 0;
                temp_s2->unkAC = 0;
                temp_s2->unkB0 = 0x3F800000;
                func_00191590((f32 *) &temp_s2->unkA8, (D_00239D30 * (f32)(u16)temp_s2->unk92) / 65536.0f);
                if (!(func_001916E0(&v.x, (const f32 *)(frame + 0x70)) <= 10.0f)) {
                    func_00636C70(var_s1, 0);
                }
            }
            goto block_178;
        case 3:
            var_a1_2 = &temp_s2->unkAB8;
            var_a0_2 = 7;
            do {
                var_a0_2 -= 1;
                FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_s0, s32, 0);
                var_s0 += 4;
                var_a1_2 += 4;
            } while (var_a0_2 > 0);
            temp_s2->unkD32 = 0;
            goto block_178;
        case 4:
            temp_s2->unkC78 = FIELD(m, u8, 4);
            temp_s2->unkC79 = FIELD(var_s0, u8, 1);
            temp_s2->unkC7A = FIELD(var_s0, u8, 2);
            temp_s2->unkC7B = FIELD(var_s0, u8, 3);
            goto block_178;
        case 5:
            temp_v1_5 = FIELD(var_s0, s32, 0x10);
            if (!(temp_v1_5 & 0x80000) || (FIELD(var_s0, s32, 0x10) = (s32)(temp_v1_5 & ~0x80000), var_s1 = func_00634C00((s32)FIELD(var_s0, u8, 0x15)), (var_s1 != NULL))) {
                var_s1->act[0] = FIELD(m, u8, 4);
                var_s1->act[1] = FIELD(var_s0, u8, 1);
                var_s1->act[2] = FIELD(var_s0, u8, 2);
                var_s1->act[3] = FIELD(var_s0, u8, 3);
                var_s1->unk1E2 = (u16)FIELD(var_s0, u8, 0x14);
                var_s1->unkD90 = 0;
                var_s1->unkD74[0] = (f32)FIELD(var_s0, s16, 4);
                var_s1->unkD74[1] = FIELD(var_s0, f32, 8);
                var_s1->unkD74[2] = (f32)FIELD(var_s0, s16, 6);
                var_s1->unkD8C = FIELD(var_s0, s16, 0xC);
                var_s1->unk38[0] = (f32)FIELD(var_s0, s16, 4);
                var_s1->unk38[1] = FIELD(var_s0, f32, 8);
                var_s1->unk38[2] = (f32)FIELD(var_s0, s16, 6);
                var_s1->unk92 = FIELD(var_s0, s16, 0xC);
                var_s1->unkA8 = 0;
                var_s1->unkAC = 0;
                var_s1->unkB0 = 0x3F800000;
                func_00191590((f32 *) &var_s1->unkA8, (D_00239D30 * (f32)(u16)var_s1->unk92) / 65536.0f);
                var_s1->unk544 = FIELD(var_s0, s16, 0xE);
                var_s1->unkBA0 = FIELD(var_s0, s32, 0x10);
                var_s1->unkF4[0x54] = FIELD(var_s0, u8, 0x16);
                var_s1->unkF4[0x55] = FIELD(var_s0, u8, 0x17);
                var_s1->unkF4[0x56] = FIELD(var_s0, u8, 0x18);
                var_s1->unkF4[0x57] = FIELD(var_s0, u8, 0x19);
                var_s1->unkF4[0x4C] = (u8)FIELD(var_s0, s8, 0x1A);
                var_s1->unkF4[0x4A] = FIELD(var_s0, u8, 0x1B);
                var_s1->unkF4[0x58] = FIELD(var_s0, u8, 0x1C);
                var_s1->unkF4[0x4D] = FIELD(var_s0, u8, 0x1D);
                var_s1->unkF4[0x4E] = FIELD(var_s0, u8, 0x20);
                var_s1->unkF4[0x4F] = FIELD(var_s0, u8, 0x1E);
                var_s1->unkF4[0x49] = var_s1->act[1];
                var_s1->unkBAC = func_006371D0(var_s1, FIELD(var_s0, u8, 0x1F));
                FIELD(var_s1, f32, 0x12C) = (f32)FIELD(var_s0, f32, 0x24);
                FIELD(var_s1, f32, 0x130) = (f32)FIELD(var_s0, f32, 0x28);
                FIELD(var_s1, f32, 0x134) = (f32)FIELD(var_s0, f32, 0x2C);
                FIELD(var_s1, s32, 0x11C) = (s32)FIELD(var_s0, s32, 0x30);
                if (var_s1->act[0] == 4) {
                    if (var_s1->act[1] != 9) {
                        goto block_70;
                    }
                } else {
block_70:
                    memset(&var_s1->unkB1C, 0, 0x18);
                }
                if (var_s1->unk1E2 != D_00306590.unk1C) {
                    func_00635920(var_s1);
                }
            }
            goto block_178;
        case 6:
            *((u8 *)D_003967E8 + (FIELD(m, u8, 4) * 0x3C)) |= 1;
            F2_func_00586650((s32)FIELD(m, u8, 4), (s64)temp_s2, (s32)FIELD(var_s0, u8, 1));
            goto block_178;
        case 7:
            temp_s2->unkD92 = (u16)FIELD(m, s16, 4);
            temp_s2->unkDA2 = FIELD(var_s0, u8, 2);
            temp_s2->unkDA3 = FIELD(var_s0, u8, 3);
            temp_s2->unkDA4 = (u8)FIELD(var_s0, s8, 4);
            temp_s2->unkDA5 = FIELD(var_s0, u8, 5);
            temp_s2->unkC7F = (u8)FIELD(var_s0, s8, 6);
            if (temp_s2->unkD92 != 0) {
                if (temp_s2->unkD92 & 0xFFFF & 0x40) {
                    temp_a0_3 = temp_s2->unkC7C;
                    if (temp_a0_3 != temp_s2->unkC7F) {
                        *((u8 *)D_003967E8 + (temp_a0_3 * 0x3C)) |= 1;
                        func_00581560(temp_s2->unkC7C);
                        temp_s2->unkC7C = temp_s2->unkC7F;
                        *((u8 *)D_003967E8 + (temp_s2->unkC7C * 0x3C)) |= 1;
                        if (temp_s2->type == 0) {
                            var_a1_3 = temp_s2->kind + 1;
                        } else {
                            var_a1_3 = temp_s2->unkBB4 + 5;
                        }
                        FIELD(D_003967F8[temp_s2->unkC7C], s16, 0) = var_a1_3;
                        func_005813A0(temp_s2->unkC7C);
                        temp_s2->unkCA8 = func_005C1240(temp_s2);
                    } else {
                        *((u8 *)D_003967E8 + (temp_a0_3 * 0x3C)) |= 1;
                        func_00581560(temp_s2->unkC7C);
                        temp_s2->unkC7C = 0;
                        temp_s2->unkCA8 = 0;
                    }
                }
                if (temp_s2->unkD92 & 1) {
                    func_005C4900(temp_s2, 1, temp_s2->unkDA3, temp_s2->unkDA2);
                    if (temp_s2->unkDA3 != 0) {
                        FIELD((D_00476968 + ((temp_s2->unkDA3 & 0xFF) * 0x1100)), s8, 0) = 2;
                        FIELD((F2_D_0047B8B9 + (temp_s2->unkDA3 * 0x1100)), s8, 0) = 0;
                        FIELD((F2_D_0047B8BA + (temp_s2->unkDA3 * 0x1100)), u8, 0) = temp_s2->unkC7A;
                    }
                }
                if (temp_s2->unkD92 & 2) {
                    func_005C4730(temp_s2, 1, temp_s2->unkDA2, temp_s2->unkDA3);
                }
                if (temp_s2->unkD92 & 4) {
                    func_005C4B00(temp_s2, 1, temp_s2->unkDA4, temp_s2->unkDA2, temp_s2->unkDA3);
                    if (temp_s2->unkDA4 != 0) {
                        FIELD((D_00476968 + ((temp_s2->unkDA4 & 0xFF) * 0x1100)), s8, 0) = 2;
                        FIELD((F2_D_0047B8B9 + (temp_s2->unkDA4 * 0x1100)), s8, 0) = 1;
                        if ((func_001AF540(&D_00476DD0[temp_s2->unkDA4 - 1]) == 1) && (func_00583EA0(temp_s2->unkDA2, 0x10) != 0)) {
                            temp_a0_4 = (s8)(func_00584870(temp_s2->unkDA2));
                            if (temp_a0_4 != -1) {
                                func_00540970((u32)temp_a0_4);
                            }
                        }
                    }
                }
                if (temp_s2->unkD92 & 0x10) {
                    *((u8 *)D_003967E8 + (temp_s2->unkC7F * 0x3C)) |= 1;
                    switch (((s8)(func_00581B30(temp_s2->unkC7F, &D_00476DD0[temp_s2->unkDA2])))) {
                    case 2:
                        func_005C13D0(temp_s2, temp_s2->unkC7F);
                        func_005C15E0(temp_s2);
                        temp_s2->unkC7F = 0;
                        if (temp_s2->unkC7F == temp_s2->unkC7C) {
                            temp_s2->unkC7C = 0;
                        }
                        temp_s2->unkCA8 = func_005C1240(temp_s2);
                        break;
                    case 3:
                        temp_s2->unkCA8 = func_005C1240(temp_s2);
                        break;
                    }
                }
                if (temp_s2->unkD92 & 0x20) {
                    *((u8 *)D_003967E8 + (temp_s2->unkC7F * 0x3C)) |= 1;
                    switch (((s8)(func_00581A00(temp_s2->unkC7F, &D_00476DD0[temp_s2->unkDA2])))) {
                    case 2:
                        func_005C13D0(temp_s2, temp_s2->unkC7F);
                        func_005C15E0(temp_s2);
                        if (temp_s2->unkC7F == temp_s2->unkC7C) {
                            temp_s2->unkC7C = 0;
                        }
                        temp_s2->unkCA8 = func_005C1240(temp_s2);
                        temp_s2->unkC7F = 0;
                        break;
                    case 3:
                        if (*D_003967D6[temp_s2->unkC7C] == 0x1C2) {
                            func_00581560(temp_s2->unkC7C);
                            temp_s2->unkC7C = 0;
                            temp_s2->unkCA8 = func_005C1240(temp_s2);
                            func_005C15E0(temp_s2);
                        } else {
                            temp_s2->unkCA8 = func_005C1240(temp_s2);
                        }
                        break;
                    }
                }
                if (temp_s2->unkD92 & 0x80) {
                    temp_v1_13 = (s16)(func_00583880(temp_s2->unkDA2, temp_s2->unkDA3));
                    if ((temp_v1_13 != 0x19) && (temp_v1_13 != 0x18) && (temp_v1_13 != 0x17) && (temp_v1_13 != 0x16) && (temp_v1_13 != 8) && (temp_v1_13 != 7) && ((temp_a0_10 = temp_s2->unkC7C, (temp_s2->unkDA2 == temp_a0_10)) || (temp_s2->unkDA3 == temp_a0_10))) {
                        func_00581560(temp_a0_10);
                        temp_s2->unkC7C = 0;
                        temp_s2->unkCA8 = 0;
                    }
                    switch (((s8)(func_005823A0(temp_s2->unkDA2, temp_s2->unkDA3)))) {
                    case 2:
                        func_005C13D0(temp_s2, temp_s2->unkDA2);
                        break;
                    case 3:
                        func_005C13D0(temp_s2, temp_s2->unkDA3);
                        break;
                    }
                    func_005C15E0(temp_s2);
                    temp_s2->unkCA8 = func_005C1240(temp_s2);
                }
                if (temp_s2->unkD92 & 0x100) {
                    if (temp_s2->unkDA4 != 0) {
                        FIELD((D_00476968 + ((temp_s2->unkDA4 & 0xFF) * 0x1100)), s8, 0) = 2;
                        FIELD((F2_D_0047B8B9 + (temp_s2->unkDA4 * 0x1100)), s8, 0) = 0;
                        FIELD((F2_D_0047B8BA + (temp_s2->unkDA4 * 0x1100)), u8, 0) = temp_s2->unkC7A;
                    }
                    func_005C4400(temp_s2, 1, temp_s2->unkDA4, temp_s2->unkDA2, temp_s2->unkDA3);
                }
                if (temp_s2->unkD92 & 0x200) {
                    func_005C4FB0(temp_s2, 1);
                }
                if (temp_s2->unkD92 & 0x400) {
                    func_005C5560(temp_s2, 1);
                }
                if (temp_s2->unkD92 & 0x800) {
                    func_005C4EE0(temp_s2, 1, temp_s2->unkDA2);
                }
                if (temp_s2->unkD92 & 0x1000) {
                    func_005C4270(temp_s2, 1, temp_s2->unkDA2, temp_s2->unkDA3, (s16)temp_s2->unkDA4);
                }
                if (temp_s2->unkD92 & 0x2000) {
                    func_005C5A90(temp_s2, 1);
                }
                if (temp_s2->unkD92 & 0x4000) {
                    func_005C5C00(temp_s2, 1, (s8)temp_s2->unkDA3, temp_s2->unkDA2);
                }
                if (temp_s2->unkD92 & 0x8000) {
                    func_005C5D10(temp_s2, 1, temp_s2->unkDA2);
                }
                temp_s2->unkD92 = 0;
            }
            goto block_178;
        case 8:
            FIELD(temp_s2, s16, 0xC74) = (s16)FIELD(m, s16, 4);
            temp_s2->unkC66 = (s16)FIELD(var_s0, s16, 2);
            FIELD(temp_s2, s16, 0xC78) = (s16)FIELD(var_s0, s16, 4);
            FIELD(temp_s2, s16, 0xC7A) = (s16)FIELD(var_s0, s16, 6);
            temp_a2 = (u16)FIELD(var_s0, s16, 2);
            temp_a1_3 = (s32)(temp_a2 & 0x8000) >> 0xF;
            switch (temp_a1_3) {
            case 0:
                var_s5 = &D_00476DD0[temp_a2 & 0x7FFF];
                break;
            case 1:
                var_s5 = func_00634C00(temp_a2 & 0x7FFF);
                break;
            }
            if (var_s5 != NULL) {
                FIELD(var_s5, s16, 0xC74) = (s16)FIELD(m, s16, 4);
                var_s5->unkC66 = (s16)FIELD(var_s0, s16, 2);
                FIELD(var_s5, s16, 0xC78) = (s16)FIELD(var_s0, s16, 4);
                FIELD(var_s5, s16, 0xC7A) = (s16)FIELD(var_s0, s16, 6);
                var_s5->unkC66 = (s16)temp_s2->kind;
                goto block_178;
            }
            break;
        case 9:
            temp_s2->unkCB0 = FIELD(m, u8, 4);
            if (temp_s2->unk1E2 != D_00306590.unk1C) {
                FIELD((&D_00395720[0][0x16] + (temp_s2->unkCB0 << 6)), s8, 0) = (s8)FIELD(var_s0, u8, 1);
                FIELD((&D_00395720[0][0x17] + (temp_s2->unkCB0 << 6)), s8, 0) = (s8)FIELD(var_s0, u8, 2);
            } else {
                FIELD((&D_00395720[0][0x1B] + (temp_s2->unkCB0 << 6)), u8, 0) = FIELD(var_s0, u8, 3);
                if (temp_s2->unkBA0 & 0x20000000) {
                    var_a3 = F2_D_00753760;
                } else {
                    var_a3 = F2_D_00753770;
                }
                printf((const char *)F2_D_00753730, D_0048BF60.unk18, temp_s2->kind, var_a3, temp_a4);
                func_0067E290(temp_s2->unkCB0);
            }
            var_v1 = 0;
            while (var_v1 < (u32)D_0023BE14) {
                if (var_v1 == temp_s2->kind) {
                    temp_s2->unkBA0 |= 0x20000000;
                } else if ((1 << var_v1) & D_00395720[temp_s2->unkCB0][0x1B]) {
                    (&D_00476DD0[var_v1])->unkBA0 &= 0xDFFFFFFF;
                }
                var_v1 += 1;
            }
            goto block_178;
        case 0xA:
            temp_s2->unkCAA[0] = FIELD(m, u8, 4);
            temp_s2->unkCAA[1] = FIELD(var_s0, u8, 1);
            func_0018D630((s8 *) temp_s2->unkC84, (s8 *) (var_s0 + 2), 4);
            goto block_178;
        case 0xB:
            func_006AD4C0(temp_a0);
            temp_s2->talkCmd = FIELD(var_s0, s8, 0xA);
            if ((temp_s2->talkCmd != 0) || (temp_s2->unk1E2 == D_00306590.unk1C)) {
                FIELD(temp_s2, s32, 0xDC4) = (s32)FIELD(m, s32, 4);
                temp_s2->unkDC2 = (s16)(u16)FIELD(var_s0, s16, 4);
                temp_s2->unkDC7 = (s8)(u16)FIELD(var_s0, s16, 6);
                temp_s2->unkDC1 = (s8)(s32)FIELD(var_s0, s32, 0xC);
                temp_s2->unkDC0 = FIELD(var_s0, s8, 8);
                FIELD(temp_s2, s32, 0xDC8) = (s32)FIELD(var_s0, s8, 9);
                FIELD(temp_s2, s32, 0xDE4) = (s32)FIELD(var_s0, s8, 0xB);
            }
            goto block_178;
        case 0xC:
            func_0018D630((s8 *) temp_s2->unkC84, (s8 *) var_s0, 4);
            goto block_178;
        case 0xD:
            func_0064F5C0(to, m);
            return;
        case 0xE:
            temp_s2->unkBA0 = (s32)FIELD(m, s32, 4);
            temp_s2->unk544 = FIELD(var_s0, s16, 4);
            goto block_178;
        case 0xF:
            func_0018D630((s8 *) &temp_s2->unkC88[1], (s8 *) var_s0, 4);
            goto block_178;
        }
    }
}
#endif
#endif

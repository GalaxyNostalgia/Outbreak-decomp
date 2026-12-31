#include "common.h"
#ifdef VERSION_F2
#include "weapon.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void *memset(void *p, int v, __SIZE_TYPE__ n);
#endif

/* GAME.BIN: telling the others (online the other players, offline the partners' code) about a
   character's state: one message kind per call, not the same kind twice in a row. */

typedef struct {
    u8 kind;            /* 0x00 */
    u8 len;             /* 0x01 */
    u8 unk2;
    u8 unk3;
    u8 data[0x3C];      /* 0x04 */
} CharMsg;

typedef struct {
    s8 used;
    u8 room;
    u8 unk2[0x16];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 unk1A[0x3C - 0x1A];
} PlacedSlot;

extern s8 D_0048BF88;
extern u16 D_0023BF0C;          /* the last kind sent */
extern DrawObjFull D_00476DD0[];
extern PlacedSlot D_00395720[32];
s32 func_001AF510(void);
s32 func_001AF4D0(void);
s32 func_001AF440(u16 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
/* Whether o (action 1) is in one of the steps that count as standing for the others. */
s32 func_006332D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* the return blocks' order */
#ifndef VERSION_F2
s32 func_006332D0(DrawObjFull *o) {
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->act[1]) {
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0x31:
    case 0x32:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0x24:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0xCD:
    case 0xD0:
    case 0xD1:
    case 0x81:
    case 0x82:
    case 0x83:
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006332D0(DrawObjFull *o) {
    switch (o->act[0]) {
    case 1:
        if ((o->act[1] != 0x83) && (o->act[1] != 0x82) && (o->act[1] != 0x81) && (o->act[1] != 0xD1) && (o->act[1] != 0xD0) && (o->act[1] != 0xCD) && (o->act[1] != 0x55) && (o->act[1] != 0x54) && (o->act[1] != 0x53) && (o->act[1] != 0x52) && (o->act[1] != 0x51) && (o->act[1] != 0x50) && (o->act[1] != 0x4F) && (o->act[1] != 0x4E) && (o->act[1] != 0x4D) && (o->act[1] != 0x4C) && (o->act[1] != 0x4B) && (o->act[1] != 0x4A) && (o->act[1] != 0x7C) && (o->act[1] != 0x7B) && (o->act[1] != 0x7A) && (o->act[1] != 0x79) && (o->act[1] != 0x78) && (o->act[1] != 0x77) && (o->act[1] != 0x76) && (o->act[1] != 0x75) && (o->act[1] != 0x74) && (o->act[1] != 0x24) && (o->act[1] != 0xA0) && (o->act[1] != 0x9F) && (o->act[1] != 0x9E) && (o->act[1] != 0x9D) && (o->act[1] != 0x9C) && (o->act[1] != 0x9B) && (o->act[1] != 0x9A) && (o->act[1] != 0x99) && (o->act[1] != 0x98) && (o->act[1] != 0x31) && (o->act[1] != 0xB) && (o->act[1] != 0xA) && (o->act[1] != 9) && (o->act[1] != 8) && (o->act[1] != 7) && (o->act[1] != 6) && (o->act[1] != 5) && (o->act[1] != 4) && (o->act[1] != 3) && (o->act[1] != 2) && (o->act[1] != 1) && (o->act[1] != 0)) {
        default:
            return 0;
        }
        return 1;
    case 2:
        switch (o->act[1]) {
        case 0x32:
        case 1:
            return 1;
        case 2:
            if (D_006E5940[(u16)o->unkCA8].flags & 8) {
                return 1;
            }
            return 0;
        }
        break;
    }
}
#endif
#endif
DrawObjFull *func_00634C00(s32 i);
void func_0018D630(void *dst, void *src, s32 size);
extern u32 D_006E6C70[];        /* per character: the virus count that is 100% */

/* Player i's health in four steps: 0 from 75%, 1 from 50%, 2 from 25%, 3 below. */
s32 func_005C6170(s32 i);
#ifdef NON_MATCHING   /* close: the last two returns are laid out the other way */
s32 func_005C6170(s32 i) {
    DrawObjFull *p = &D_00476DD0[i];
    f32 v;

    if (p->unk546 != 0) {
        v = (f32)p->unk544 / (f32)p->unk546;
    } else {
        v = 1.0f;
    }
    if (!(v < 0.75f)) {
        return 0;
    }
    if (!(v < 0.5f)) {
        return 1;
    }
    return v < 0.25f ? 3 : 2;
}
#endif

/* Player i's virus gauge in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3. */
s32 func_005C6240(s32 i) {
    DrawObjFull *p = &D_00476DD0[i];
    s32 v = 100.0f * ((f32)(u32)p->unkBAC / (f32)D_006E6C70[p->unkB98]);

    if (v >= 90) {
        return 3;
    }
    if (v >= 80) {
        return 2;
    }
    return v >= 50;
}

s32 func_001AF540(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
f32 func_00636600(u32 n);

/* (Online) the message for our virus passing 50, 70 or 90% (0x21-0x23) going from to to. */
void func_00636440(DrawObjFull *o, u32 from, u32 to);
#ifdef NON_MATCHING   /* close: three delay slots the original leaves empty */
void func_00636440(DrawObjFull *o, u32 from, u32 to) {
    f32 a;
    f32 b;

    if (func_001AF540(o)) {
        a = func_00636600(from);
        b = func_00636600(to);
        if (a < 50.0f && !(b < 50.0f)) {
            func_0034B7D0(0x21, 0, 0);
            return;
        }
        if (a < 70.0f && !(b < 70.0f)) {
            func_0034B7D0(0x22, 0, 0);
            return;
        }
        if (a < 90.0f && !(b < 90.0f)) {
            func_0034B7D0(0x23, 0, 0);
        }
    }
}
#endif

/* Our player's virus gauge, in % (o isn't used). */
f32 func_00636540(DrawObjFull *o) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    return 100.0f * ((f32)(u32)p->unkBAC / (f32)D_006E6C70[p->unkB98]);
}

/* A virus count n as our player's %. */
f32 func_00636600(u32 n) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    return 100.0f * ((f32)n / (f32)D_006E6C70[p->unkB98]);
}

/* That in four steps: 0 below 50%, 1 below 80%, 2 below 90%, 3. */
u8 func_00637150(DrawObjFull *o) {
    f32 v = func_00636540(o);
    u8 r;

    if (!(v < 90.0f)) {
        r = 3;
    } else if (!(v < 80.0f)) {
        r = 2;
    } else if (!(v < 50.0f)) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* An item message to the server (8 bytes). */
typedef struct {
    u8 kind;            /* 1 ask to pick up, 2 give up ... */
    u8 len;
    u8 unk2;
    u8 unk3;
    u8 item;
    u8 who;             /* the player's id */
    u8 req;             /* the request's number */
    s8 dir;             /* the heading's high byte (3, 5) */
} ItemMsg;

/* About item: online, our player tells the server (kinds 1, 3, 5 are new requests, answered in
   unkB34); offline those are granted at once. */
void func_0064E360(DrawObjFull *o, u8 kind, u8 item) {
    ItemMsg m;

    memset(&o->unkB34, 0, 4);
    if (func_001AF510() == 1) {
        if (o->type == 0 && o->kind == D_0048BF60.unk1D && item != 0) {
            m.unk3 = 0;
            m.unk2 = 0;
            switch (kind) {
            case 1:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 2:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 3:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 4:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 5:
                o->unkDA7 = ++o->unkDA6;
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.dir = o->unk92 >> 8;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            case 6:
                m.kind = kind;
                m.len = 8;
                m.item = item;
                m.who = o->unk1E2;
                m.req = o->unkDA6;
                break;
            }
            func_001AF000(o->kind + 1, &m, 1, 4);
        }
    } else {
        switch (kind) {
        case 1:
            o->unkB34 = 1;
            break;
        case 3:
            o->unkB34 = 1;
            break;
        case 5:
            o->unkB34 = 1;
            break;
        }
    }
}

/* The server's answer r (1 yes, 2 no) to player to's (1-based) item request req. */
void func_0064E590(s32 to, s32 r, s32 req) {
    DrawObjFull *p;

    if (func_001AF510() != 0) {
        p = &D_00476DD0[to - 1];
        p->unkB34 = r;
        p->unkB35 = req;
    }
}

/* The message's bytes by their place in the original's stack frame (the message is at 0x50). */
#define M8(off) (*(u8 *)&m.data[(off) - 0x54])
#define M16(off) (*(s16 *)&m.data[(off) - 0x54])
#define M32(off) (*(s32 *)&m.data[(off) - 0x54])
#define MF(off) (*(f32 *)&m.data[(off) - 0x54])

void func_0064C620(DrawObjFull *o, u8 kind);
#ifdef NON_MATCHING   /* first draft */
void func_0064C620(DrawObjFull *o, u8 kind) {
    CharMsg m;
    s32 pri = 4;
    DrawObjFull *p;
    s32 i;
    u16 v;

    if (!func_001AF510() || D_0048BF88 != 0) {
        return;
    }
    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        break;
    case 1:
        if (!(o->unkBA0 & GAME(0x10000000, 0x80000))) {
            return;
        }
        break;
    default:
        return;
    }
    if (o->unkBA0 & GAME(4, 0x200)) {
        return;
    }
    if (D_0023BF0C == kind) {
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        pri = 4;
        if (func_006332D0(o)) {
            o->unkBA0 |= GAME(0x8000000, 0x20000);
        } else {
            o->unkBA0 &= ~GAME(0x8000000, 0x20000);
        }
        m.kind = kind;
        m.len = 0x2C;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M8(0x74) = o->unk1E2;
        MF(0x58) = o->unk38[0];
        MF(0x5C) = o->unk38[1];
        MF(0x60) = o->unk38[2];
        M16(0x64) = o->unk92;
        M16(0x66) = o->unk544;
        M32(0x68) = o->unkBA0;
        M8(0x6C) = o->unkC7C;
        M8(0x6D) = FIELD(o, u8, 0xC7F);
        M8(0x6E) = FIELD(o, u8, 0xC80);
        M8(0x6F) = FIELD(o, u8, 0xCB0);
        M16(0x70) = FIELD(o, s16, 0xBC8);
        M16(0x72) = FIELD(o, s16, 0xCD4);
        M8(0x75) = FIELD(o, u8, 0xCDC);
        M8(0x77) = func_00637150(o);
        M8(0x78) = FIELD(o, u8, 0xCAA);
        M8(0x79) = FIELD(o, u8, 0xCAB);
        if (o->unkBA4 & 0x20000000) {
            M8(0x7A) = 1;
        } else {
            M8(0x7A) = 0;
        }
        if (o->type == 1) {
            M8(0x76) = o->unkBB4;
        }
        D_0023BF0C = kind;
        break;
    case 2:
        pri = 2;
        if (func_006332D0(o)) {
            o->unkBA0 |= GAME(0x8000000, 0x20000);
        } else {
            o->unkBA0 &= ~GAME(0x8000000, 0x20000);
        }
#ifdef PLATFORM_PC
        if (o->act[0] == 2) {           /* (only when he walks while aiming: they are to walk him there, not to put him there) */
            o->unkBA0 |= GAME(0x8000000, 0x20000);
        }
#endif
        m.kind = kind;
        m.len = 0x18;
        MF(0x54) = o->unk38[0];
        MF(0x58) = o->unk38[1];
        MF(0x5C) = o->unk38[2];
        M16(0x64) = o->unk92;
        M32(0x60) = o->unkBA0;
        M8(0x66) = func_00637150(o);
        break;
    case 3:
        m.kind = kind;
        pri = 4;
        m.len = 0x20;
        for (i = 0; i < 7; i++) {
            M32(0x54 + i * 4) = FIELD(o, s32, 0xAB8 + i * 4);
        }
        break;
    case 4:
        m.kind = kind;
        m.len = 8;
        pri = 4;
        M8(0x54) = FIELD(o, u8, 0xC78);
        M8(0x55) = FIELD(o, u8, 0xC79);
        M8(0x56) = FIELD(o, u8, 0xC7A);
        M8(0x57) = FIELD(o, u8, 0xC7B);
        break;
    case 5:
        m.kind = kind;
        m.len = 0x34;
        pri = 4;
        M8(0x54) = o->act[0];
        M8(0x55) = o->act[1];
        M8(0x56) = o->act[2];
        M8(0x57) = o->act[3];
        M16(0x58) = o->unk38[0];
        M16(0x5A) = o->unk38[1];
        M16(0x5C) = o->unk38[2];
        M16(0x5E) = o->unk92;
        M16(0x60) = o->unk544;
        M8(0x62) = o->unk1E2;
        M32(0x64) = o->unkBA0;
        M8(0x68) = FIELD(o, u8, 0x148);
        M8(0x69) = FIELD(o, u8, 0x149);
        M8(0x6A) = FIELD(o, u8, 0x14A);
        M8(0x6B) = FIELD(o, u8, 0x14B);
        M8(0x6C) = FIELD(o, u8, 0x140);
        M8(0x6D) = FIELD(o, u8, 0x13E);
        M8(0x6E) = FIELD(o, u8, 0x14C);
        M8(0x6F) = FIELD(o, u8, 0x141);
        M8(0x70) = FIELD(o, u8, 0x143);
        M8(0x71) = func_00637150(o);
        *(Vec3 *)&MF(0x74) = FIELD(o, Vec3, 0x12C);
        M32(0x80) = FIELD(o, s32, 0x11C);
        if (o->type == 1) {
            M8(0x63) = o->unkBB4;
        }
        D_0023BF0C = kind;
        break;
    case 6:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        MF(0x54) = FIELD(o, f32, 0xC34);
        MF(0x58) = FIELD(o, f32, 0xC38);
        MF(0x5C) = FIELD(o, f32, 0xC3C);
        M16(0x60) = FIELD(o, s16, 0xC4C);
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, u16, 0xD92);
        M8(0x56) = FIELD(o, u8, 0xDA2);
        M8(0x57) = FIELD(o, u8, 0xDA3);
        M8(0x58) = FIELD(o, u8, 0xDA4);
        M8(0x59) = FIELD(o, u8, 0xDA5);
        M8(0x5A) = FIELD(o, u8, 0xC7F);
        if (func_001AF4D0() == 1) {
            if ((FIELD(o, u16, 0xD92) & 1) && FIELD(o, u8, 0xDA3) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC79) = 0;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA3) - 1], u8, 0xC7A) = FIELD(o, u8, 0xC7A);
            }
            if ((FIELD(o, u16, 0xD92) & 4) && FIELD(o, u8, 0xDA4) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC79) = 1;
            }
            if ((FIELD(o, u16, 0xD92) & 0x100) && FIELD(o, u8, 0xDA4) != 0) {
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC78) = 2;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC79) = 0;
                FIELD(&D_00476DD0[FIELD(o, u8, 0xDA4) - 1], u8, 0xC7A) = FIELD(o, u8, 0xC7A);
            }
        }
        break;
    case 8:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M16(0x54) = FIELD(o, s16, 0xC64);
        M16(0x56) = FIELD(o, s16, 0xC66);
        M16(0x58) = FIELD(o, s16, 0xC68);
        M16(0x5A) = FIELD(o, s16, 0xC6A);
        if (func_001AF4D0() == 1) {
            v = M16(0x56);
            switch ((v & 0x8000) >> 15) {
            case 0:
                p = &D_00476DD0[v & 0x7FFF];
                break;
            case 1:
                p = func_00634C00(v & 0x7FFF);
                break;
            }
            if (p == NULL) {
                return;
            }
            FIELD(p, s16, 0xC64) = M16(0x54);
            FIELD(p, s16, 0xC66) = M16(0x56);
            FIELD(p, s16, 0xC68) = M16(0x58);
            FIELD(p, s16, 0xC6A) = M16(0x5A);
            FIELD(p, u16, 0xC66) = o->kind;
        }
        break;
    case 9:
        m.len = 8;
        m.kind = kind;
        pri = 4;
        M8(0x54) = FIELD(o, u8, 0xCB0);
        M8(0x55) = D_00395720[FIELD(o, u8, 0xCB0)].x;
        M8(0x56) = D_00395720[FIELD(o, u8, 0xCB0)].y;
        break;
    case 10:
        pri = 4;
        m.kind = kind;
        m.len = 0x10;
        M8(0x54) = FIELD(o, u8, 0xCAA);
        M8(0x55) = FIELD(o, u8, 0xCAB);
        func_0018D630(&M8(0x56), (u8 *)o + 0xC84, pri);
        break;
    case 11:
        m.kind = kind;
        m.len = 0x14;
        pri = 4;
        M32(0x54) = FIELD(o, s32, 0xDB4);
        M16(0x58) = FIELD(o, s16, 0xDC2);
        M16(0x5A) = FIELD(o, s8, 0xDC7);
        M32(0x60) = FIELD(o, s8, 0xDC1);
        M8(0x5C) = FIELD(o, s8, 0xDC0);
        M8(0x5E) = FIELD(o, s8, 0xDA9);
        M8(0x5D) = !(func_00636540(o) < 90.0f);
        FIELD(o, s32, 0xDB8) = (s8)M8(0x5D);
        break;
    case 12:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        func_0018D630(&M8(0x54), (u8 *)o + 0xC84, pri);
        break;
    case 13:
        return;
    case 14:
        m.kind = kind;
        m.len = 0xC;
        pri = 4;
        M32(0x54) = o->unkBA0;
        M16(0x58) = o->unk544;
        break;
    case 15:
        pri = 4;
        m.len = 8;
        m.kind = kind;
        func_0018D630(&M8(0x54), (u8 *)o + 0xC89, pri);
        break;
    }
    switch (o->type) {
    case 0:
        func_001AF000(o->kind + 1, &m, 0, pri);
        break;
    case 1:
        func_001AF000(func_001AF440(D_00306590.unk1C) + 1, &m, 0, pri);
        break;
    }
}
#endif

/* A talk condition: its kind (func_005C6480), whether it's negated, and a value. */
typedef struct {
    u8 kind;
    u8 not;             /* 0x1: (or the comparison) */
    u16 arg;            /* 0x2 */
    s32 val;            /* 0x4 */
} TalkCond;

u16 func_001ADEF0(s32 n);

/* Kind 0xE: a random 0-9 against val (op c->not: ==, !=, <, >, <=, >=). */
s32 func_005C74D0(TalkCond *c, DrawObjFull *p) {
    u8 r = (func_001ADEF0(1) & 0xFFFF) % 10;

    switch (c->not) {
    case 0:
        return r == c->val;
    case 1:
        return r != c->val;
    case 2:
        return r < c->val;
    case 3:
        return r > c->val;
    case 4:
        return r <= c->val;
    case 5:
        return r >= c->val;
    default:
        return 0;
    }
}

DrawObjFull *func_00651300(s16 id);

/* Kind 0x16: the state (0xBA0) of the one p talks to (0xDC2: a player, or an NPC by id). */
#ifndef VERSION_F2
s32 func_005C7CC0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s32 f;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        q = &D_00476DD0[p->unkDC2];
    } else {
        q = func_00651300(p->unkDC2);
        if (q == NULL) {
            return 0;
        }
    }
    f = q->unkBA0;
    if (c->not == 0) {
        switch (c->val) {
        case 0:
            return !((f & 0x33) != 0);
        case 1:
            return (f & 1) != 0;
        case 2:
            return (f & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (f & 0x10) != 0;
        case 5:
            return (f & 0x20) != 0;
        default:
            return 0;
        }
    } else if (c->not == 1) {
        switch (c->val) {
        case 0:
            return (f & 0x33) != 0;
        case 1:
            return !((f & 1) != 0);
        case 2:
            return !((f & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((f & 0x10) != 0);
        case 5:
            return !((f & 0x20) != 0);
        default:
            return 0;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C7CC0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *var_v0;
    s32 temp_a0;

    u8 temp_v1;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            
                        return 0;
        }
        var_v0 = &D_00476DD0[p->unkDC2];
        goto block_6;
    }
    var_v0 = (DrawObjFull *)(func_00651300((s32)p->unkDC2));
    if (var_v0 == NULL) {
        
                    return 0;
    }
block_6:
    temp_v1 = FIELD(c, u8, 1);
    temp_a0 = var_v0->unkBA0;
    if (temp_v1 == 0) {
        switch (FIELD(c, u32, 4)) {
        case 0:
            return (temp_a0 & 0x6B) == 0;
        case 1:
            return (temp_a0 & 1) != 0;
        case 2:
            return (temp_a0 & 2) != 0;
        case 3:
            
                        return 0;
        case 4:
            return (temp_a0 & 8) != 0;
        case 5:
            return (temp_a0 & 0x40) != 0;
        case 6:
            return (temp_a0 & 0x20) != 0;
        default:
            
                        return 0;
        }
    } else if (temp_v1 == 1) {
        switch (FIELD(c, u32, 4)) {
        case 0:
            return (temp_a0 & 0x6B) != 0;
        case 1:
            return (temp_a0 & 1) == 0;
        case 2:
            return (temp_a0 & 2) == 0;
        default:

            return 0;
        case 4:
            return (temp_a0 & 8) == 0;
        case 5:
            return (temp_a0 & 0x40) == 0;
        case 6:
            return (temp_a0 & 0x20) == 0;
        }
    } else {
        return 0;
    }
}
#endif

/* Kind 0x13: p's health against val (op c->not: ==, !=, <, >, <=, >=). */
#ifndef VERSION_F2
s32 func_005C7980(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->unk544 == c->val;
    case 1:
        return p->unk544 != c->val;
    case 2:
        return p->unk544 < c->val;
    case 3:
        return p->unk544 > c->val;
    case 4:
        return p->unk544 <= c->val;
    case 5:
        return p->unk544 >= c->val;
    default:
        return 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C7980(TalkCond *c, DrawObjFull *p) {
    f32 temp_f1;
    s32 temp_a1;
    s32 var_v1;

    u8 temp_v0;

    temp_f1 = 100.0f * ((f32)p->unk544 / (f32)p->unk546);
    if (!(temp_f1 >= 2.1474836e9f)) {
        var_v1 = (s32)temp_f1;
    } else {
        var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
    }
    temp_v0 = FIELD(c, u8, 1);
    temp_a1 = var_v1 & 0xFFFF;
    switch (temp_v0) {
    case 0:
        return (temp_a1 & 0xFFFF) == FIELD(c, s32, 4);
    case 1:
        return (temp_a1 & 0xFFFF) != FIELD(c, s32, 4);
    case 2:
        return (temp_a1 & 0xFFFF) < FIELD(c, s32, 4);
    case 3:
        return FIELD(c, s32, 4) < (temp_a1 & 0xFFFF);
    case 4:
        return FIELD(c, s32, 4) >= (temp_a1 & 0xFFFF);
    case 5:
        return (temp_a1 & 0xFFFF) >= FIELD(c, s32, 4);
    default:
        return 0;
    }
}
#endif

extern u8 D_30659C[];
extern u32 D_00719628[];        /* the timers running (a bit each) */
extern s32 D_00719668[];        /* the timers (frames) */

/* Kind 0: timer arg is running (or not, as val says). */
s32 func_005C6A40(TalkCond *c, DrawObjFull *p) {
    s32 t = c->arg;
    s32 on = 0;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {
        on = 1;
    }
    if (c->not == 0) {
        return on == c->val;
    }
    if (c->not == 1) {
        return on != c->val;
    }
    return 0;
}

/* Kind 1: timer arg (in seconds) against val, while it runs. */
s32 func_005C6AD0(TalkCond *c, DrawObjFull *p);
s32 func_005C6AD0(TalkCond *c, DrawObjFull *p) {
    s32 fps = D_30659C[0] != 0 ? 0x1E : 0x3C;
    s32 t = c->arg;
    u32 w;

    w = D_00719628[(u32)t >> 5];
    if (w & (1 << (t % 32))) {

        switch (c->not) {
        case 0:
            return c->val == D_00719668[t] / fps;
        case 1:
            return c->val != D_00719668[t] / fps;
        case 2:
            return D_00719668[t] / fps < c->val;
        case 3:
            return D_00719668[t] / fps > c->val;
        case 4:
            return D_00719668[t] / fps <= c->val;
        case 5:
            return D_00719668[t] / fps >= c->val;
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x17: p's 0xD28 in seconds against val (op c->not: ==, !=, <, >, <=, >=). */
s32 func_005C7E50(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD28 / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

/* Kind 0x18: p's 0xD2C in seconds against val (op c->not: ==, !=, <, >, <=, >=). */
s32 func_005C7EF0(TalkCond *c, DrawObjFull *p) {
    u32 t = (u32)p->unkD2C / 60;

    switch (c->not) {
    case 0:
        return t == (u32)c->val;
    case 1:
        return t != (u32)c->val;
    case 2:
        return t < (u32)c->val;
    case 3:
        return t > (u32)c->val;
    case 4:
        return t <= (u32)c->val;
    case 5:
        return t >= (u32)c->val;
    default:
        return 0;
    }
}

extern DrawObjFull *D_0023BE04;     /* the NPCs in use */

/* Kind 0xB: p talks to an NPC (unkDC2 its model + 1) whose model is val (or not). */
s32 func_005C7370(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->unkDC7 < 0) {
        return 0;
    }
    m = p->unkDC2;
    if (m < 0) {
        return 0;
    }
    q = D_0023BE04;
    while (q != NULL) {
        /* (an inactive one in the list keeps it here, as in the original) */
        if (q->active != 0) {
            if (q->unkBB4 == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == q->unkBB4;
    }
    if (c->not == 1) {
        return c->val != q->unkBB4;
    }
    return 0;
}

/* Kind 0xA: p talks to the player numbered val (or not). */
s32 func_005C7290(TalkCond *c, DrawObjFull *p) {
    if (p->unkDC7 >= 0) {
        return 0;
    }
    if (p->unkDC2 < 0) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == p->unkDC2;
    }
    if (c->not == 1) {
        return c->val != p->unkDC2;
    }
    return 0;
}

/* Kind 0x1A: the one p talks to stands on floor kind val (0x54F). */
#ifndef VERSION_F2
s32 func_005C7FB0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        q = &D_00476DD0[p->unkDC2];
    } else {
        q = func_00651300(p->unkDC2);
        if (q == NULL) {
            return 0;
        }
    }
    if (c->val == q->unk54F) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C7FB0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *var_v0;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        var_v0 = &D_00476DD0[p->unkDC2];
        if (FIELD(c, s32, 4) != 0) {
            return FIELD(c, u16, 2) == var_v0->unk54F;
        }
        return FIELD(c, u16, 2) != var_v0->unk54F;
    }
    var_v0 = (DrawObjFull *)(func_00651300((s32)p->unkDC2));
    if (var_v0 == NULL) {
        return 0;
    }
    if (FIELD(c, s32, 4) != 0) {
        return FIELD(c, u16, 2) == var_v0->unk54F;
    }
    return FIELD(c, u16, 2) != var_v0->unk54F;
}
#endif

/* Kind 0x14: the health of the one p talks to (read as a player's even for an NPC) against val. */
s32 func_005C7A30(TalkCond *c, DrawObjFull *p);
#ifdef NON_MATCHING   /* where &p->unkDC2 is taken (the original after each test) */
#ifndef VERSION_F2
s32 func_005C7A30(TalkCond *c, DrawObjFull *p) {
    s16 *who = &p->unkDC2;
    DrawObjFull *q;

    if (p->unkDC7 < 0) {
        if (*who < 0) {
            return 0;
        }
    } else if (func_00651300(*who) == NULL) {
        return 0;
    }
    q = &D_00476DD0[*who];
    switch (c->not) {
    case 0:
        return q->unk544 == c->val;
    case 1:
        return q->unk544 != c->val;
    case 2:
        return q->unk544 < c->val;
    case 3:
        return q->unk544 > c->val;
    case 4:
        return q->unk544 <= c->val;
    case 5:
        return q->unk544 >= c->val;
    default:
        return 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C7A30(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *var_v0;
    f32 temp_f1;
    s32 temp_a0;
    s32 var_v1;

    u8 temp_v0;

    if (p->unkDC7 < 0) {
        if (p->unkDC2 < 0) {
            return 0;
        }
        var_v0 = &D_00476DD0[p->unkDC2];
        goto block_6;
    }
    var_v0 = (DrawObjFull *)(func_00651300((s32)p->unkDC2));
    if (var_v0 == NULL) {
        return 0;
    }
block_6:
    temp_f1 = 100.0f * ((f32)var_v0->unk544 / (f32)var_v0->unk546);
    if (!(temp_f1 >= 2.1474836e9f)) {
        var_v1 = (s32)temp_f1;
    } else {
        var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
    }
    temp_v0 = FIELD(c, u8, 1);
    temp_a0 = var_v1 & 0xFFFF;
    switch (temp_v0) {
    case 0:
        return (temp_a0 & 0xFFFF) == FIELD(c, s32, 4);
    case 1:
        return (temp_a0 & 0xFFFF) != FIELD(c, s32, 4);
    case 2:
        return (temp_a0 & 0xFFFF) < FIELD(c, s32, 4);
    case 3:
        return FIELD(c, s32, 4) < (temp_a0 & 0xFFFF);
    case 4:
        return FIELD(c, s32, 4) >= (temp_a0 & 0xFFFF);
    case 5:
        return (temp_a0 & 0xFFFF) >= FIELD(c, s32, 4);
    default:
        return 0;
    }
}
#endif
#endif

/* The slot holding item id: the character's four (0xC84), then the 0x20 extra ones (0xC88). */
#ifndef VERSION_F2
u8 func_005C14C0(DrawObjFull *o, u16 id) {
    u32 i;
    u8 k;

    for (i = 0; i < 4; i++) {
        k = o->unkC84[i];
        if (k != 0 && id == D_003967D0[k].unk6) {
            return k;
        }
    }
    for (i = 0; i < 0x20; i++) {
        k = o->unkC88[i];
        if (k != 0 && id == D_003967D0[k].unk6) {
            return k;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005C14C0(DrawObjFull *o, u16 id) {
    ItemSlot *temp_a2;
    ItemSlot *temp_a3;
    s32 temp_a4;
    u32 var_a2;

    u32 var_a3;

    temp_a4 = id & 0xFFFF;
    var_a3 = 0;
loop_6:
    if (var_a3 >= 4) {
        var_a2 = 0;
loop_13:
        if (var_a2 >= 0x20) {
            return 0;
        }
        if (o->unkC88[var_a2] != 0) {
            temp_a3 = &D_003967D0[o->unkC88[var_a2]];
            if ((temp_a3->active != 0) && (temp_a4 == temp_a3->unk6)) {
                return o->unkC88[var_a2];
            }
        }
        var_a2 += 1;
        goto loop_13;
    }
    if (o->unkC84[var_a3] != 0) {
        temp_a2 = &D_003967D0[o->unkC84[var_a3]];
        if ((temp_a2->active != 0) && (temp_a4 == temp_a2->unk6)) {
            return o->unkC84[var_a3];
        }
    }
    var_a3 += 1;
    goto loop_6;
}
#endif

s32 func_00583EA0(u8 slot, s32 mask);
/* Whether o is busy (not standing, or in an action that can't be cut) for picking up item: a
   partner offline is free in actions 0-11, anyone in all but nine. */
s32 func_005C0E20(DrawObjFull *o, u8 item);
#ifdef NON_MATCHING   /* delay slots of the action compares filled differently */
#ifndef VERSION_F2
s32 func_005C0E20(DrawObjFull *o, u8 item) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == 0 && func_001AF4D0() == 1 && o->isNpc != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
        return 1;
    case 0xCD:
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C0E20(DrawObjFull *o, u8 item) {
    if (o->act[0] != 1) {
        return 1;
    }
    if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0)) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            return 0;
        default:
            return 1;
        }
    } else {
        switch (o->act[1]) {
        case 0x1A:
        case 0x34:
        case 0x4A:
        case 0x6D:
        case 0x74:
        case 0x81:
        case 0x98:
        case 0xA3:
        case 0xC5:
        case 0xCD:
        case 0xBA:
            return 1;
        default:
            return 0;
        }
    }
}
#endif
#endif

/* Whether o can't do what now (1 pick up, 3 / 9 / 6 / 7 ...): its status, not standing, or
   func_005C0E20 busy (7 also on floor kind 1). */
#ifndef VERSION_F2
s32 func_005C0F30(DrawObjFull *o, u8 what) {
    s32 f = o->unkBA0;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (func_005C0E20(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (func_005C0E20(o, what) != 0) {
            return 1;
        }
        if (o->unk174 == 1) {
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C0F30(DrawObjFull *o, u8 what) {
    s32 temp_a0_2;

    if (o->unkBA0 & 0x1C0) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (o->unkBA0 & 0x20) {
        return 1;
    }
    if ((o->unkBA0 & 8) && ((what & 0xFF) != 2)) {
        return 1;
    }
    temp_a0_2 = what & 0xFF;
    if (o->act[1] == 0xBA) {
        return 1;
    }
    switch (temp_a0_2) {
    case 9:
        if (o->act[0] == 1) {
            if (o->act[1] != 0x98) {
            case 1:
            case 3:
            case 6:
                goto block_22;
            }
            return 0;
        }
block_22:
        if (func_005C0E20(o, what) != 0) {
            return 1;
        }
    default:
        return 0;
    case 7:
        if (func_005C0E20(o, what) != 0) {
            return 1;
        }
        if (o->unk174 == 1) {
            return 1;
        }
        return 0;
    }
}
#endif

s8 func_00584800(u8 i);

/* The weapon kind of item slot i. */
s16 func_005C1210(u8 i) {
    return func_00584800(i);
}

/* The weapon kind of the item in o's hand (0 none). */
s16 func_005C1240(DrawObjFull *o) {
    s16 r = 0;

    if (o->unkC7C != 0) {
        r = func_00584800(o->unkC7C);
    }
    return r;
}


/* Where o keeps item slot: 0-3 its four, 0x80 + n the extra ones; 0xFF nowhere. */
#ifndef VERSION_F2
u8 func_005C1570(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (o->unkC88[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005C1570(DrawObjFull *obj, u8 slot) {
    s32 temp_a1;
    u32 var_v1;

    u32 var_v1_2;

    temp_a1 = slot & 0xFF;
    var_v1 = 0;
    if (temp_a1 == 0) {
        return 0xFF;
    }
loop_6:
    if (var_v1 >= 4) {
        var_v1_2 = 0;
loop_11:
        if (var_v1_2 >= 0x20) {
            return 0xFF;
        }
        if (obj->unkC88[var_v1_2] == temp_a1) {
            return (var_v1_2 | 0x80) & 0xFF;
        }
        var_v1_2 += 1;
        goto loop_11;
    }
    if (obj->unkC84[var_v1] == temp_a1) {
        return var_v1 & 0xFF;
    }
    var_v1 += 1;
    goto loop_6;
}
#endif
void func_00581560(u8 slot);

/* Takes item slot out of o's slots (func_005C1570: its place, bit 0x80 the extra ones); 1 if it
   wasn't there. */
s32 func_005C13D0(DrawObjFull *o, u8 slot) {
    u8 k = func_005C1570(o, slot);

    if (k == 0xFF) {
        return 1;
    }
    if (k & 0x80) {
        o->unkC88[k & 0x7F] = 0;
    } else {
        o->unkC84[k] = 0;
    }
    return 0;
}

/* o lets go of item slot (out of its hand too); 1 if it didn't have it. */
s32 func_005C1430(DrawObjFull *o, u8 slot) {
    if (func_005C13D0(o, slot) != 0) {
        return 1;
    }
    if (o->unkC7D == slot) {
        func_00581560(slot);
        o->unkC7D = 0;
        o->unkCA8 = 0;
    }
    if (o->unkC7C == slot) {
        func_00581560(slot);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    return 0;
}

/* Room left in the character's four slots (an item with flag 0x20000 takes two). */
s32 func_005C1C50(DrawObjFull *o);
#ifdef NON_MATCHING   /* the original picks 1 or 2 with movz; ours branches */
s32 func_005C1C50(DrawObjFull *o) {
    u32 i = 0;
    s32 n = 0;

    do {
        if (o->unkC84[i] != 0) {
            n += func_00583EA0(o->unkC84[i], 0x20000) != 0 ? 2 : 1;
        }
        i++;
    } while (i < 4);
    return 4 - n;
}
#endif

/* Room for item (slot) in character 6's extra four, or character 7's three for each of the
   items 0x12C-0x12E. */
s32 func_005C1CD0(DrawObjFull *o, s32 item) {
    u8 c = o->unkB98;
    s32 n = 0;
    u32 i;
    u16 id;

    if (c == 6) {
        for (i = 0; i < 4; i++) {
            if (o->unkC88[1 + i] == 0) {
                n++;
            }
        }
    }
    if (D_003967D0[item].active == 0) {
        return n;
    }
    id = D_003967D0[item].unk6;
    if (c == 7 && id >= 0x12C && id < 0x12F) {
        switch (id) {
        case 0x12C:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[1 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12D:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[10 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12E:
            for (i = 0; i < 3; i++) {
                if (o->unkC88[0x13 + i] == 0) {
                    n++;
                }
            }
            break;
        }
    }
    return n;
}

/* Kind 2: p has item arg (or not, val 0). */
s32 func_005C6CA0(TalkCond *c, DrawObjFull *p) {
    if (func_005C14C0(p, c->arg)) {
        return c->val != 0;
    }
    return !(c->val != 0);
}

/* Kind 0x10: p's room is val (or not). */
s32 func_005C7600(TalkCond *c, DrawObjFull *p) {
    if (c->not == 0) {
        return c->val == p->unk1E2;
    }
    if (c->not == 1) {
        return c->val != p->unk1E2;
    }
    return 0;
}

/* Kind 0x15: p's state (0xBA0): 0 fine (none of 0xB3), 1, 2, 4 0x10, 5 0x20, 6 0x80 (or not). */
s32 func_005C7B50(TalkCond *c, DrawObjFull *p) {
    if (c->not == 0) {
        switch (c->val) {
        case 0:
            return !((p->unkBA0 & GAME(0xB3, 0x6B)) != 0);
        case 1:
            return (p->unkBA0 & 1) != 0;
        case 2:
            return (p->unkBA0 & 2) != 0;
        case 3:
            return 0;
        case 4:
            return (p->unkBA0 & GAME(0x10, 0x8)) != 0;
        case 5:
            return (p->unkBA0 & GAME(0x20, 0x40)) != 0;
        case 6:
            return (p->unkBA0 & GAME(0x80, 0x20)) != 0;
        default:
            return 0;
        }
    } else if (c->not == 1) {
        switch (c->val) {
        case 0:
            return (p->unkBA0 & GAME(0xB3, 0x6B)) != 0;
        case 1:
            return !((p->unkBA0 & 1) != 0);
        case 2:
            return !((p->unkBA0 & 2) != 0);
        case 3:
            return 0;
        case 4:
            return !((p->unkBA0 & GAME(0x10, 0x8)) != 0);
        case 5:
            return !((p->unkBA0 & GAME(0x20, 0x40)) != 0);
        case 6:
            return !((p->unkBA0 & GAME(0x80, 0x20)) != 0);
        default:
            return 0;
        }
    }
    return 0;
}

/* Kind 0x30: the character of the other player p's 0x80 talk command names is val (or not). */
s16 func_005C92E0(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if (!((s8)k & 0x80)) {
        return 0;
    }
    if (c->not == 0) {
        return p->others[(s8)k & 0x7F] == c->val;
    }
    return p->others[(s8)k & 0x7F] != c->val;
}

f32 func_00341860(f32 x);

/* Kind 0x2C: whether another character in p's room is within (op c->not) arg across the floor;
   val 0 asks for none. */
s32 func_005C9060(TalkCond *c, DrawObjFull *p) {
    f32 r = c->arg;
    DrawObjFull *q;
    s32 i;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    f = 0;
    q = D_00476DD0;
    for (i = 0; i < 8; i++, q++) {
        if ((q->active & q->visible) && (p->type != 0 || q != p) && p->unk1E2 == q->unk1E2) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !(f != 0);
    }
    return f != 0;
}

extern DrawObjFull *D_0023BDF4;     /* the things */
s8 func_0060EF10(DrawObjFull *t);

/* Kind 0x11: whether a (shown, func_0060EF10) thing is within (op c->not) 800 of p across the
   floor, as val says. */
#ifndef VERSION_F2
s32 func_005C7650(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = D_0023BDF4;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !(q->unk548 & 1) && func_0060EF10(q)) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C7650(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *var_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    s32 var_s0;

    u8 temp_v0;

    var_s1 = D_0023BDF4;
    var_s0 = 0;
    while (var_s1 != NULL) {
        if ((var_s1->active != 0) && (var_s1->visible != 0) && !(FIELD(var_s1, s32, 0xCB0) & 1) && (func_0060EF10(var_s1) != 0)) {
            temp_f2 = var_s1->unk38[0] - p->unk38[0];
            temp_f0 = var_s1->unk38[2] - p->unk38[2];
            temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
            temp_v0 = FIELD(c, u8, 1);
            switch (temp_v0) {
            case 0:
                if (temp_f0_2 <= 800.0f) {
block_18:
                    var_s0 = 1;
                }
                break;
            case 1:
                if (!(temp_f0_2 <= 800.0f)) {
                    goto block_18;
                }
                break;
            case 2:
                if (temp_f0_2 < 800.0f) {
                    goto block_18;
                }
                break;
            case 3:
                if (!(temp_f0_2 <= 800.0f)) {
                    goto block_18;
                }
                break;
            case 4:
                if (temp_f0_2 <= 800.0f) {
                    goto block_18;
                }
                break;
            case 5:
                if (!(temp_f0_2 < 800.0f)) {
                    goto block_18;
                }
                break;
            }
        }
        var_s1 = var_s1->next;
    }
    return FIELD(c, s32, 4) == var_s0;
}
#endif

/* Kind 0x12: whether a (shown, func_0060EF10) thing is within (op c->not) arg of p across the
   floor, as val says. */
#ifndef VERSION_F2
s32 func_005C77F0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q = D_0023BDF4;
    f32 r = c->arg;
    s32 f;
    f32 d;
    f32 dx;
    f32 dz;

    for (f = 0; q != NULL; q = q->next) {
        if (q->active && q->visible && !(q->unk548 & 1) && func_0060EF10(q)) {
            dx = q->unk38[0] - p->unk38[0];
            dz = q->unk38[2] - p->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 1:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 2:
                if (d < r) {
                    f = 1;
                }
                break;
            case 3:
                if (!(d <= r)) {
                    f = 1;
                }
                break;
            case 4:
                if (d <= r) {
                    f = 1;
                }
                break;
            case 5:
                if (!(d < r)) {
                    f = 1;
                }
                break;
            }
        }
    }
    return c->val == f;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005C77F0(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *var_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;
    s32 var_s0;
    u16 temp_v0;

    u8 temp_v0_2;

    temp_v0 = FIELD(c, u16, 2);
    var_s1 = D_0023BDF4;
    if ((s32)temp_v0 >= 0) {
        var_f20 = (f32)temp_v0;
    } else {
        var_f20 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
    }
    var_s0 = 0;
    while (var_s1 != NULL) {
        if ((var_s1->active != 0) && (var_s1->visible != 0) && !(FIELD(var_s1, s32, 0xCB0) & 1) && (func_0060EF10(var_s1) != 0)) {
            temp_f2 = var_s1->unk38[0] - p->unk38[0];
            temp_f0 = var_s1->unk38[2] - p->unk38[2];
            temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
            temp_v0_2 = FIELD(c, u8, 1);
            switch (temp_v0_2) {
            case 0:
                if (temp_f0_2 <= var_f20) {
block_21:
                    var_s0 = 1;
                }
                break;
            case 1:
                if (!(temp_f0_2 <= var_f20)) {
                    goto block_21;
                }
                break;
            case 2:
                if (temp_f0_2 < var_f20) {
                    goto block_21;
                }
                break;
            case 3:
                if (!(temp_f0_2 <= var_f20)) {
                    goto block_21;
                }
                break;
            case 4:
                if (temp_f0_2 <= var_f20) {
                    goto block_21;
                }
                break;
            case 5:
                if (!(temp_f0_2 < var_f20)) {
                    goto block_21;
                }
                break;
            }
        }
        var_s1 = var_s1->next;
    }
    return FIELD(c, s32, 4) == var_s0;
}
#endif

/* Kind 0x2E: p's talk command (0xDA9) is val (or not); none, or 0x80 ones, never. */
s16 func_005C9210(TalkCond *c, DrawObjFull *p) {
    s32 k = p->talkCmd;

    if (k == 0) {
        return 0;
    }
    if ((s8)k & 0x80) {
        return 0;
    }
    if (c->not == 0) {
        return (s8)k == c->val;
    }
    return (s8)k != c->val;
}

/* What a condition compares by (its byte 1). */
#define COMPARE(c, x, T) \
    switch ((c)[1]) { \
    case 0: \
        return (x) == *(T *)((c) + 4); \
    case 1: \
        return (x) != *(T *)((c) + 4); \
    case 2: \
        return (x) < *(T *)((c) + 4); \
    case 3: \
        return (x) > *(T *)((c) + 4); \
    case 4: \
        return (x) <= *(T *)((c) + 4); \
    case 5: \
        return (x) >= *(T *)((c) + 4); \
    } \
    return 0

s16 func_005C6CF0(u8 *c, DrawObjFull *p);
s16 func_005C6DA0(u8 *c, DrawObjFull *p);
s16 func_005C6E50(u8 *c, DrawObjFull *p);
s16 func_005C6F40(u8 *c, DrawObjFull *p);
s16 func_005C7090(u8 *c, DrawObjFull *p);
s16 func_005C71A0(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 func_005C7300(u8 *c, DrawObjFull *p);
s16 func_005C7420(u8 *c, DrawObjFull *p);
s16 func_005C75B0(u8 *c, DrawObjFull *p);
s16 func_005C7F90(u8 *c, DrawObjFull *p);
s16 func_005C8040(u8 *c, DrawObjFull *p);
s16 func_005C80F0(u8 *c, DrawObjFull *p);
s16 func_005C8130(u8 *c, DrawObjFull *p);
s16 func_005C81E0(u8 *c, DrawObjFull *p);
s16 func_005C8390(u8 *c, DrawObjFull *p);
s16 func_005C8540(u8 *c, DrawObjFull *p);
s16 func_005C8650(u8 *c, DrawObjFull *p);
s16 func_005C8730(u8 *c, DrawObjFull *p);
s16 func_005C8820(u8 *c, DrawObjFull *p);
s16 func_005C8910(u8 *c, DrawObjFull *p);
s16 func_005C89B0(u8 *c, DrawObjFull *p);
s16 func_005C8CF0(u8 *c, DrawObjFull *p);
s16 func_005C8DA0(u8 *c, DrawObjFull *p);
s16 func_005C8E50(u8 *c, DrawObjFull *p);
s16 func_005C8F00(u8 *c, DrawObjFull *p);
s16 func_005C8FB0(u8 *c, DrawObjFull *p);
s16 func_005C9270(u8 *c, DrawObjFull *p);

/* A talk (or event) condition (8 bytes: its kind first) for p: each kind's check; 0xFF is
   always true. */
s16 func_005C6480(u8 *c, DrawObjFull *p);
#ifdef NON_MATCHING   /* the compare chain: the original fills every other beq's delay slot */
s16 func_005C6480(u8 *c, DrawObjFull *p) {
    s16 r;

    switch (c[0]) {
    default:
        r = 0;
        break;
    case 0x0:
        r = func_005C6A40((TalkCond *)c, p);
        break;
    case 0x1:
        r = func_005C6AD0((TalkCond *)c, p);
        break;
    case 0x2:
        r = func_005C6CA0((TalkCond *)c, p);
        break;
    case 0x3:
        r = func_005C6CF0(c, p);
        break;
    case 0x4:
        r = func_005C6DA0(c, p);
        break;
    case 0x5:
        r = func_005C6E50(c, p);
        break;
    case 0x6:
        r = func_005C6F40(c, p);
        break;
    case 0x7:
        r = func_005C7090(c, p);
        break;
    case 0x8:
        r = func_005C71A0(c, p);
        break;
    case 0x9:
        r = func_005C7210(c, p);
        break;
    case 0xA:
        r = func_005C7290((TalkCond *)c, p);
        break;
    case 0xB:
        r = func_005C7300(c, p);
        break;
    case 0xC:
        r = func_005C7370((TalkCond *)c, p);
        break;
    case 0xD:
        r = func_005C7420(c, p);
        break;
    case 0xE:
        r = func_005C74D0((TalkCond *)c, p);
        break;
    case 0xF:
        r = func_005C75B0(c, p);
        break;
    case 0x10:
        r = func_005C7600((TalkCond *)c, p);
        break;
    case 0x11:
        r = func_005C7650((TalkCond *)c, p);
        break;
    case 0x12:
        r = func_005C77F0((TalkCond *)c, p);
        break;
    case 0x13:
        r = func_005C7980((TalkCond *)c, p);
        break;
    case 0x14:
        r = func_005C7A30((TalkCond *)c, p);
        break;
    case 0x15:
        r = func_005C7B50((TalkCond *)c, p);
        break;
    case 0x16:
        r = func_005C7CC0((TalkCond *)c, p);
        break;
    case 0x17:
        r = func_005C7E50((TalkCond *)c, p);
        break;
    case 0x18:
        r = func_005C7EF0((TalkCond *)c, p);
        break;
    case 0x19:
        r = func_005C7F90(c, p);
        break;
    case 0x1A:
        r = func_005C7FB0((TalkCond *)c, p);
        break;
    case 0x1B:
        r = func_005C8040(c, p);
        break;
    case 0x1D:
        r = func_005C80F0(c, p);
        break;
    case 0x1E:
        r = func_005C8130(c, p);
        break;
    case 0x1F:
        r = func_005C81E0(c, p);
        break;
    case 0x20:
        r = func_005C8390(c, p);
        break;
    case 0x21:
        r = func_005C8540(c, p);
        break;
    case 0x22:
        r = func_005C8650(c, p);
        break;
    case 0x23:
        r = func_005C8910(c, p);
        break;
    case 0x24:
        r = func_005C8730(c, p);
        break;
    case 0x25:
        r = func_005C89B0(c, p);
        break;
    case 0x26:
        r = func_005C8820(c, p);
        break;
    case 0x27:
        r = func_005C8CF0(c, p);
        break;
    case 0x28:
        r = func_005C8DA0(c, p);
        break;
    case 0x29:
        r = func_005C8E50(c, p);
        break;
    case 0x2A:
        r = func_005C8F00(c, p);
        break;
    case 0x2B:
        r = func_005C8FB0(c, p);
        break;
    case 0x2C:
        r = func_005C9060((TalkCond *)c, p);
        break;
    case 0x2E:
        r = func_005C9210((TalkCond *)c, p);
        break;
    case 0x2F:
        r = func_005C9270(c, p);
        break;
    case 0x30:
        r = func_005C92E0((TalkCond *)c, p);
        break;
    case 0xFF:
        r = 1;
        break;
    }
    return r;
}
#endif

/* Whether character o (character 2 only) is in state 0x41. */
s32 func_00636F60(DrawObjFull *o) {
    if (o->unkB98 != 2) {
        return 0;
    }
    return o->unk54F == 0x41;
}

/* Whether p's 0xD32 is what c wants (1: isn't). */
s16 func_005C80F0(u8 *c, DrawObjFull *p) {
    if (p->unkD32 == *(u16 *)(c + 2)) {
        return c[1] == 0;
    }
    return c[1] == 1;
}

/* The same of its 0xD33. */
s16 func_005C89B0(u8 *c, DrawObjFull *p) {
    if (((u8 *)p)[GAME(0xD33, 0xD37)] == *(s32 *)(c + 4)) {
        return c[1] == 0;
    }
    return c[1] == 1;
}

/* Whether scene bit c[2] is set. */
#ifdef NON_MATCHING   /* ours knows the bit number isn't negative */
s16 func_005C75B0(u8 *c, DrawObjFull *p) {
    extern u32 D_0048AD90[];
    s32 n = *(u16 *)(c + 2);

    return (D_0048AD90[(u32)n >> 5] & (1 << (n % 32))) != 0;
}
#endif

u8 func_00634640(DrawObjFull *p, s32 a);
s32 func_005409B0(u16 id);

/* Whether player c[2] is dead (1: isn't). */
s16 func_005C71A0(u8 *c, DrawObjFull *p) {
    if (func_00634640(&D_00476DD0[*(u16 *)(c + 2)], 0)) {
        return c[1] == 1;
    }
    return c[1] == 0;
}

/* The same of the NPC of id c[2]. */
#ifdef NON_MATCHING   /* branch layout */
s16 func_005C7210(u8 *c, DrawObjFull *p) {
    extern DrawObjFull *D_0023BE04;
    DrawObjFull *o;

    for (o = D_0023BE04; o != NULL; o = o->next) {
        if (o->active != 0 && FIELD(o, u16, 0xBB4) == *(u16 *)(c + 2)) {
            if (func_00634640(o, 0)) {
                return c[1] == 1;
            }
            return c[1] == 0;
        }
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s16 func_005C7300(u8 *c, DrawObjFull *p) {
    s32 v;

    if (FIELD(p, s8, 0xDC7) >= 0) {
        return 0;
    }
    v = FIELD(p, s16, 0xDC2);
    if (v < 0) {
        return 0;
    }
    if (c[1] == 0) {
        return *(s32 *)(c + 4) == v;
    }
    if (c[1] == 1) {
        return *(s32 *)(c + 4) != v;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s16 func_005C7300(u8 *c, DrawObjFull *p) {
    s16 temp_a1;

    if (p->unkDC7 >= 0) {
        return 0;
    }
    temp_a1 = p->unkDC2;
    if (temp_a1 < 0) {
        return 0;
    }
    switch (FIELD(c, u8, 1)) {
    case 0:
        return FIELD(c, s32, 4) == FIELD(((u8 *)&D_00476DD0->unkB98 + (temp_a1 * 0x1100)), u8, 0);
    case 1:
        return FIELD(c, s32, 4) != FIELD(((u8 *)&D_00476DD0->unkB98 + (temp_a1 * 0x1100)), u8, 0);
    default:
        return 0;
    }
}
#endif

/* Whether bit c[2] of 0x48BDE0 is c[4]. */
s16 func_005C9270(u8 *c, DrawObjFull *p) {
    s32 on = 0;

    if (func_005409B0(*(u16 *)(c + 2)) == 1) {
        on = 1;
    }
    if (c[1] == 0) {
        return on == *(s32 *)(c + 4);
    }
    return on != *(s32 *)(c + 4);
}

/* Conditions on p's counts: its health's drain, ... */
s16 func_005C6CF0(u8 *c, DrawObjFull *p) {
    COMPARE(c, FIELD(p, u16, 0xD14), s32);
}

s16 func_005C6DA0(u8 *c, DrawObjFull *p) {
    COMPARE(c, FIELD(p, u16, 0xD16), s32);
}

#ifdef NON_MATCHING   /* the equality tests' operands the other way round */
s16 func_005C6E50(u8 *c, DrawObjFull *p) {
    COMPARE(c, ((u16 *)((u8 *)p + GAME(0xD18, 0xD1C)))[*(u16 *)(c + 2)], s32);
}
#endif

/* The others there where we are. */
#ifdef NON_MATCHING   /* two registers */
s16 func_005C6F40(u8 *c, DrawObjFull *p) {
    u8 me = D_0048BF60.unk1D;
    u16 *room = &D_00476DD0[me].unk1E2;
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (D_00476DD0[i].active != 0 && D_00476DD0[i].visible != 0 && me != D_00476DD0[i].kind
            && D_00476DD0[i].unk1E2 == *room) {
            n++;
        }
    }
    COMPARE(c, n, s32);
}
#endif

/* The others anywhere. */
s16 func_005C7090(u8 *c, DrawObjFull *p) {
    u8 me = D_0048BF60.unk1D;
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (D_00476DD0[i].active != 0 && me != D_00476DD0[i].kind) {
            n++;
        }
    }
    COMPARE(c, n, s32);
}

/* Whether the NPC it talks to is c[4]. */
#ifdef NON_MATCHING   /* a branch's target */
#ifndef VERSION_F2
s16 func_005C7420(u8 *c, DrawObjFull *p) {
    extern DrawObjFull *D_0023BE04;
    DrawObjFull *o;
    s32 id;

    if (FIELD(p, s8, 0xDC7) < 0) {
        return 0;
    }
    id = FIELD(p, s16, 0xDC2);
    if (id < 0) {
        return 0;
    }
    for (o = D_0023BE04; o != NULL; o = o->next) {
        if (o->active != 0 && FIELD(o, u16, 0xBB4) == id) {
            break;
        }
    }
    if (o == NULL) {
        return 0;
    }
    if (c[1] == 0) {
        return *(s32 *)(c + 4) == FIELD(o, u16, 0xBB4);
    }
    if (c[1] == 1) {
        return *(s32 *)(c + 4) != FIELD(o, u16, 0xBB4);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s16 func_005C7420(u8 *c, DrawObjFull *p) {
    DrawObjFull *var_a1;

    if (p->unkDC7 < 0) {
        return 0;
    }
    if (p->unkDC2 < 0) {
        return 0;
    }
    var_a1 = D_0023BE04;
loop_8:
    if (var_a1 != NULL) {
        if (var_a1->active != 0) {
            if (var_a1->unkBB4 != p->unkDC2) {
                var_a1 = var_a1->next;
                goto loop_8;
            }
        } else {
            goto loop_8;
        }
    }
    if (var_a1 == NULL) {
        return 0;
    }
    switch (FIELD(c, u8, 1)) {
    case 0:
        return FIELD(c, s32, 4) == var_a1->unkBB4;
    case 1:
        return FIELD(c, s32, 4) != var_a1->unkBB4;
    default:
        return 0;
    }
}
#endif
#endif

/* How many play. */
s16 func_005C8040(u8 *c, DrawObjFull *p) {
    extern u8 D_0023BE14;
    u8 n = D_0023BE14;

    COMPARE(c, n, s32);
}

s16 func_005C8130(u8 *c, DrawObjFull *p) {
    COMPARE(c, p->unkD30, s32);
}

#define NEAR(c, d) \
    switch ((c)[1]) { \
    case 0: \
        if (r <= d) { \
            found = 1; \
        } \
        break; \
    case 1: \
        if (!(r <= d)) { \
            found = 1; \
        } \
        break; \
    case 2: \
        if (r < d) { \
            found = 1; \
        } \
        break; \
    case 3: \
        if (!(r <= d)) { \
            found = 1; \
        } \
        break; \
    case 4: \
        if (r <= d) { \
            found = 1; \
        } \
        break; \
    case 5: \
        if (!(r < d)) { \
            found = 1; \
        } \
        break; \
    }

/* Whether another player is within 800 of it (c[4]: 0 none is). */
#ifdef NON_MATCHING   /* nops */
s16 func_005C81E0(u8 *c, DrawObjFull *p) {
    DrawObjFull *o;
    s32 i;
    s32 found;
    f32 x;
    f32 z;
    f32 r;

    o = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, o++) {
        if ((o->active & o->visible) && o != p && p->unk1E2 == o->unk1E2) {
            x = o->unk38[0] - p->unk38[0];
            z = o->unk38[2] - p->unk38[2];
            r = func_00341860(x * x + z * z);
            NEAR(c, 800.0f);
        }
    }
    if (*(s32 *)(c + 4) == 0) {
        return !(found != 0);
    }
    return found != 0;
}
#endif

/* Within 200. */
#ifdef NON_MATCHING   /* nops */
s16 func_005C8390(u8 *c, DrawObjFull *p) {
    DrawObjFull *o;
    s32 i;
    s32 found;
    f32 x;
    f32 z;
    f32 r;

    o = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, o++) {
        if ((o->active & o->visible) && o != p && p->unk1E2 == o->unk1E2) {
            x = o->unk38[0] - p->unk38[0];
            z = o->unk38[2] - p->unk38[2];
            r = func_00341860(x * x + z * z);
            NEAR(c, 200.0f);
        }
    }
    if (*(s32 *)(c + 4) == 0) {
        return !(found != 0);
    }
    return found != 0;
}
#endif

/* The enemies about (standing); 1, unequal, asks for more. */
s16 func_005C8540(u8 *c, DrawObjFull *p) {
    extern DrawObjFull *D_0023BDF4;
    DrawObjFull *o;
    s32 n = 0;

    for (o = D_0023BDF4; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0 && !(o->unk548 & 1)) {
            n++;
        }
    }
    switch (c[1]) {
    case 0:
        if (n == *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    case 1:
        if (n > *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    case 2:
        if (n < *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    case 3:
        if (n > *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    case 4:
        if (n <= *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    case 5:
        if (n >= *(s32 *)(c + 4)) {
            return 1;
        }
        break;
    }
    return 0;
}

#ifdef NON_MATCHING   /* the equality tests' operands the other way round */
s16 func_005C8650(u8 *c, DrawObjFull *p) {
    COMPARE(c, *(u8 *)(*(u16 *)(c + 2) + (s32)p + GAME(0xFB0, 0xFCC)), s32);
}
#endif

#ifdef NON_MATCHING   /* the equality tests' operands the other way round */
s16 func_005C8730(u8 *c, DrawObjFull *p) {
    COMPARE(c, ((u32 *)((u8 *)p + GAME(0xD34, 0xD38)))[*(u16 *)(c + 2)], u32);
}
#endif

#ifdef NON_MATCHING   /* the equality tests' operands the other way round */
s16 func_005C8820(u8 *c, DrawObjFull *p) {
    COMPARE(c, ((u32 *)((u8 *)p + GAME(0xD54, 0xD58)))[*(u16 *)(c + 2)], u32);
}
#endif

/* The frames between its last two talks. */
s16 func_005C8FB0(u8 *c, DrawObjFull *p) {
    COMPARE(c, p->unkDCC, s32);
}

typedef struct {
    u8 unk0[0xA];
    s16 unkA;           /* 0xA */
} ItemKind;

s32 func_00583EA0(u8 i, s32 mask);
ItemKind *func_00583E30(u8 i);

/* An item of p's (what character 6 keeps too) that ok takes. */
#define ANY_ITEM(ok) \
    for (i = 0; i < 4; i++) { \
        if ((s = p->unkC84[i]) != 0 && ok) { \
            r = 1; \
            break; \
        } \
    } \
    if (p->unkB98 == 6) { \
        for (i = 0; i < 0x20; i++) { \
            if ((s = p->unkC88[i]) != 0 && ok) { \
                r = 1; \
                break; \
            } \
        } \
    }

/* Whether p has an item of that kind: 0 a weapon, 1 flags 0xC02, 2 to 4 one that heals (a wound,
   bleeding, neither), 5 anything kept, 6 flags 0x208, 7 flag 0x10. */
s32 func_00584E00(DrawObjFull *p, s32 kind) {
    s32 r = 0;
    s32 i;
    u8 s;

    switch ((s8)kind) {
    case 0:
        ANY_ITEM(func_00583EA0(s, 1));
        break;
    case 1:
        ANY_ITEM(func_00583EA0(s, 0xC02));
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            if ((s = p->unkC84[i]) != 0 && func_00583EA0(s, 4) && (func_00583E30(s)->unkA & 0xF)) {
                r = 1;
                break;
            }
        }
        if (p->unkB98 == 6 && p->unkB98 == 7) {     /* (never) */
            for (i = 0; i < 0x20; i++) {
                if ((s = p->unkC88[i]) != 0 && func_00583EA0(s, 4) && (func_00583E30(s)->unkA & 0xF)) {
                    r = 1;
                    break;
                }
            }
        }
        break;
    case 3:
        ANY_ITEM(func_00583EA0(s, 4) && (func_00583E30(s)->unkA & 0x10));
        break;
    case 4:
        ANY_ITEM(func_00583EA0(s, 4) && !(func_00583E30(s)->unkA & 0x1F));
        break;
    case 5:
        if (p->unkC88[0] != 0) {
            r = 1;
        }
        break;
    case 6:
        ANY_ITEM(func_00583EA0(s, 0x208));
        break;
    case 7:
        ANY_ITEM(func_00583EA0(s, 0x10));
        break;
    }
    return r;
}

/* Whether p has such an item. */
#ifdef NON_MATCHING   /* a delay slot */
s16 func_005C8910(u8 *c, DrawObjFull *p) {
    s32 r;

    if (*(s32 *)(c + 4) == 0) {
        if (func_00584E00(p, ((s8 *)c)[2]) == 0) {
            r = c[1] == 0;
        } else {
            r = c[1] == 1;
        }
    } else {
        if (func_00584E00(p, ((s8 *)c)[2]) != 0) {
            r = c[1] == 0;
        } else {
            r = c[1] == 1;
        }
    }
    return r;
}
#endif

/* How p is, for its talk: the virus (0 to 2 by its gauge), the health (3 a step), poisoned or
   bleeding (0x10, 0x20). By who it is: set and the gauge's steps. */
#define STATE_OF(base, a, b) \
    s32 hp = (s32)(100.0f * ((f32)FIELD(p, s16, 0x544) / (f32)FIELD(p, s16, 0x546))); \
    s32 r = FIELD(p, u16, 0xD14); \
\
    if (r < a) { \
        r = base; \
    } else if (r < b) { \
        r = base + 1; \
    } else { \
        r = base + 2; \
    } \
    if (hp < 2) { \
    } else if (hp < 20) { \
        r += 3; \
    } else if (hp < 50) { \
        r += 6; \
    } else { \
        r += 9; \
    } \
    if (p->unkBA0 & 1) { \
        r |= 0x10; \
    } else if (p->unkBA0 & 2) { \
        r |= 0x20; \
    } \
    return r

s32 func_005C89F0(DrawObjFull *p);
#ifdef NON_MATCHING   /* the empty first case */
s32 func_005C89F0(DrawObjFull *p) {
    STATE_OF(0, 300, 700);
}
#endif

s32 func_005C8AB0(DrawObjFull *p);
#ifdef NON_MATCHING   /* the empty first case */
s32 func_005C8AB0(DrawObjFull *p) {
    STATE_OF(0x100, 400, 600);
}
#endif

s32 func_005C8B70(DrawObjFull *p);
#ifdef NON_MATCHING   /* the empty first case */
s32 func_005C8B70(DrawObjFull *p) {
    STATE_OF(0x200, 200, 800);
}
#endif

s32 func_005C8C30(DrawObjFull *p);
#ifdef NON_MATCHING   /* the empty first case */
s32 func_005C8C30(DrawObjFull *p) {
    STATE_OF(0x300, 400, 800);
}
#endif

/* Whether p is just as c[4] says (0x40: with something that heals). */
#define IS_STATE(f) \
    s32 r; \
    s32 heal; \
\
    heal = (s8)func_00584E00(p, 2); \
    heal |= (s8)func_00584E00(p, 3); \
    heal |= (s8)func_00584E00(p, 4); \
    r = f(p); \
    if (heal) { \
        r |= 0x40; \
    } \
    if (*(s32 *)(c + 4) == r) { \
        return 1; \
    } \
    return 0

s16 func_005C8CF0(u8 *c, DrawObjFull *p) {
    IS_STATE(func_005C89F0);
}

s16 func_005C8DA0(u8 *c, DrawObjFull *p) {
    IS_STATE(func_005C8AB0);
}

s16 func_005C8E50(u8 *c, DrawObjFull *p) {
    IS_STATE(func_005C8B70);
}

s16 func_005C8F00(u8 *c, DrawObjFull *p) {
    IS_STATE(func_005C8C30);
}

/* What our own player is doing, for the others online: 1 all of its state, 7 what it did with items. */
void func_0064CF50(DrawObjFull *o, u8 kind);
#ifdef NON_MATCHING   /* first draft: registers */
void func_0064CF50(DrawObjFull *o, u8 kind) {
    s32 to = 4;
    struct {
        u8 kind;                /* 0x00 */
        u8 len;                 /* 0x01 */
        u8 unk2;
        u8 unk3;
        union {
            struct {
                u8 act[4];      /* 0x04 */
                f32 pos[3];     /* 0x08 */
                s16 heading;    /* 0x14 */
                s16 health;     /* 0x16 */
                s32 status;     /* 0x18 */
                u8 held;        /* 0x1C */
                u8 unk1D;
                u8 unk1E;
                u8 unk1F;
                s16 unk20;
                s16 pitch;      /* 0x22 */
                u8 id;          /* 0x24 */
                u8 unk25;
                u8 unk26;
                u8 unk27;
                u8 unk28;
                u8 unk29;
                u8 unk2A;
            } all;
            struct {
                u16 did;        /* 0x04 */
                u8 item[4];     /* 0x06 */
                u8 unkA;
            } items;
        } u;
    } m;

    if (func_001AF510() == 0) {
        return;
    }
    if (o->type != 0) {
        return;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return;
    }
    m.unk3 = 0;
    m.unk2 = 0;
    switch (kind) {
    case 0:
        return;
    case 1:
        o->unkBA0 &= ~GAME(0x08000000, 0x20000);
        m.kind = kind;
        m.len = 0x2C;
        m.u.all.act[0] = o->act[0];
        m.u.all.act[1] = o->act[1];
        m.u.all.act[2] = o->act[2];
        m.u.all.act[3] = o->act[3];
        m.u.all.id = o->unk1E2;
        m.u.all.pos[0] = o->unk38[0];
        m.u.all.pos[1] = o->unk38[1];
        m.u.all.pos[2] = o->unk38[2];
        m.u.all.heading = o->unk92;
        m.u.all.health = o->unk544;
        m.u.all.status = o->unkBA0;
        m.u.all.held = o->unkC7C;
        m.u.all.unk1D = o->unkC7F;
        m.u.all.unk1E = FIELD(o, u8, 0xC80);
        m.u.all.unk1F = o->unkCB0;
        m.u.all.unk20 = o->unkBC8;
        m.u.all.pitch = o->unkCD4;
        m.u.all.unk25 = o->unkCDC;
        m.u.all.unk27 = func_00637150(o);   /* (the original leaves the status in a0) */
        m.u.all.unk28 = FIELD(o, u8, 0xCAA);
        m.u.all.unk29 = FIELD(o, u8, 0xCAB);
        if (o->unkBA4 & 0x20000000) {
            m.u.all.unk2A = 1;
        } else {
            m.u.all.unk2A = 0;
        }
        break;
    case 7:
        m.kind = kind;
        m.len = 0xC;
        m.u.items.did = o->unkD92;
        m.u.items.item[0] = FIELD(o, u8, 0xDA2);
        m.u.items.item[1] = FIELD(o, u8, 0xDA3);
        m.u.items.item[2] = FIELD(o, u8, 0xDA4);
        m.u.items.item[3] = FIELD(o, u8, 0xDA5);
        m.u.items.unkA = o->unkC7F;
        break;
    }
    func_001AF000(o->kind + 1, &m, 0, to);
}
#endif

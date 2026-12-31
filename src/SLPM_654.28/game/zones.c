#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "job.h"

/* GAME.BIN: what the room's zones do to the one who steps in (aots.c has the zones themselves, the
   doors' and the messages'; D_006D6D00 lists these by kind). */

/* A zone, as its kind reads it. */
typedef struct Zone {
    s32 corner[4][2];   /* 0x00: x, z */
    s32 y[2];           /* 0x20: floor, ceiling */
    u8 unk28[0x34 - 0x28];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x3C - 0x38];
    u8 on;              /* 0x3C */
    u8 unk3D;
    u8 how;             /* 0x3E: by doing what (2 a key's use, 6 hitting it) */
    u8 unk3F;
    union {
        s32 w[0x20];
        struct {
            s32 id;         /* 0x40 */
            s32 room2;      /* 0x44 */
            s32 id2;        /* 0x48: its number there */
            f32 out[3];     /* 0x4C */
            s32 outDir;     /* 0x58 */
            f32 pos[3];     /* 0x5C: where to stand */
            s32 dir;        /* 0x68 */
            u32 kind;       /* 0x6C */
            u8 unk70[0x84 - 0x70];
            u16 callArg;    /* 0x84 */
            u8 unk86[2];
            s8 call;        /* 0x88: (1) func_00593920 when gone through */
        } climb;            /* kind 1 */
        struct {
            s32 flag;       /* 0x40 */
            s32 unk44;
            u16 item;       /* 0x48 */
            u8 unk4A[2];
            s32 how;        /* 0x4C: 0 takes one of the item, 1 with it, 2 with both, 3 takes it */
            u8 unk50[4];
            u16 item2;      /* 0x54 */
            u8 unk56[2];
            s32 who;        /* 0x58: 0 anyone, 1 player arg, 2 character arg, 3 the others, 4 us */
            s32 arg;        /* 0x5C */
            s32 not;        /* 0x60: 1 anyone but that one */
            s32 per;        /* 0x64: the flag is 0 everyone's, 1 the player's */
            s32 msg;        /* 0x68: (-1 none) */
        } use;              /* kind 4 */
        struct {
            s32 a;          /* 0x40 */
            s32 b;          /* 0x44 */
            s32 c;          /* 0x48 */
            s32 d;          /* 0x4C */
        } call;             /* kinds 8 to 0xB */
        struct {
            s32 unk40;
            s32 unk44;
            s32 dir;        /* 0x48 */
            s32 kind;       /* 0x4C: 2 in, 4 / 5 its two ends, 6 ... */
            u8 unk50[8];
            s32 room2;      /* 0x58 */
            s32 id2;        /* 0x5C */
            s32 model;      /* 0x60 */
        } hole;             /* kind 6 */
        struct {
            s32 flag;       /* 0x40 */
            s32 unk44;
            s32 per;        /* 0x48 */
            s32 unk4C;
            f32 pos[3];     /* 0x50 */
            s32 dir;        /* 0x5C */
            s16 left;       /* 0x60: what's left to break it */
            s16 weapon;     /* 0x62 */
        } lock;             /* kind 0xD */
        struct {
            u8 slot;        /* 0x40 + 4 */
        } raw;
        struct {
            u8 unk40[4];
            u8 item;        /* 0x44: the thing (D_00395720) */
            u8 side;        /* 0x45 */
        } thing;            /* kinds 0x82, 0x83 */
        struct {
            struct Zone *door; /* 0x40 */
            u8 unk44[0x54 - 0x44];
            s32 type;       /* 0x54 */
        } part;             /* kinds 0x84, 0x85: about a door's zone */
        struct {
            s32 id;         /* 0x40 */
            s32 room2;      /* 0x44 */
            s32 id2;        /* 0x48 */
            s32 model;      /* 0x4C */
            s32 unk50;
            s32 type;       /* 0x54 */
            s32 dir;        /* 0x58 */
            u8 unk5C[0x73 - 0x5C];
            s8 call;        /* 0x73 */
            u16 callArg;    /* 0x74 */
        } door;             /* kind 0 */
        struct {
            s32 id;         /* 0x40: the door's switch */
            s32 model;      /* 0x44 */
            s32 type;       /* 0x48 */
            s32 dir;        /* 0x4C */
            s32 there;      /* 0x50: its other side */
            s32 unk54;
            s32 state;      /* 0x58 */
            u8 unk5C[8];
            s16 left;       /* 0x64: what's left to break it */
            s16 weapon;     /* 0x66 */
            u16 msg;        /* 0x68 (0xFFFF none) */
            u8 unk6A[2];
            s32 key;        /* 0x6C: the item that opens it (-2: none) */
            u8 unk70[2];
            s8 call;        /* 0x72 */
            u8 unk73;
            u16 callArg;    /* 0x74 */
        } inner;            /* kind 2 */
        struct {
            s32 unk40;
            s32 door;       /* 0x44 */
            s32 dir;        /* 0x48 */
            s32 react;      /* 0x4C: what it makes one do (actreact.c) */
            s32 set1;       /* 0x50: 1 a flag for everyone, 2 for the player */
            s32 flag1;      /* 0x54 */
            s32 set2;       /* 0x58 */
            s32 flag2;      /* 0x5C */
            u8 unk60[0x78 - 0x60];
            s32 model;      /* 0x78 */
        } act;              /* kind 7 */
    } u;
} Zone;

/* (part of D_00470090) */
typedef struct {
    u8 unk0[0xB20];
    f32 mats[0x80][16];         /* 0xB20: per model its matrix */
    u8 unk2B20[0x4730 - 0x2B20];
    u8 entries[0x10][0x60];     /* 0x4730: per door */
} ZoneWork;

/* The grid a room's placed things stand on (roomsets.c). */
typedef struct {
    f32 pos[3];
    s16 w;              /* 0x0C */
    s16 h;              /* 0x0E */
    u8 unk10[0x490 - 0x10];
    u32 wall[0x60][3];  /* 0x490: by x, a bit per y: nobody can stand there */
} ZoneGrid;
typedef struct {
    s8 used;
    u8 unk1[0x18 - 1];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 unk1A[5];
    s8 w;               /* 0x1F */
    s8 d;
    s8 h;               /* 0x21 */
    u8 unk22[0x3C - 0x22];
} ZoneSlot;

extern ZoneGrid D_00395EA0;
extern ZoneSlot D_00395720[32];
extern ZoneWork D_00470090;
extern u16 D_0048AFB0[][6];     /* per room: its doors' bits (aots.c) */
extern u8 D_0023A8F0[];         /* per door type: its first message */
extern u8 D_006D6D70[];         /* per ladder kind: its message */
extern Vec3 D_006D6D80;         /* ahead */
extern Vec3 D_006D6D90;
extern u8 D_00476DC5[];         /* per player */
extern f32 D_006D7600[][3];     /* per door type: where to stand */
extern f32 D_006D7630[][3];     /* the same, for 0x1A / 0x29 */
extern f32 D_006D7660[][3];     /* the enemies' */
extern f32 D_006D7690[][3];     /* the same, for 0x27 / 0x28 */
extern f32 D_006D7810[][3];     /* per body: before what one pushes */
extern f32 D_006D7840[3];
extern f32 D_006D7860[3];
extern f32 D_006D7880[][3];     /* (0x1A, 0x1B) per body */
extern f32 D_006D78B0[3];
extern f32 D_006D78C0[3];
extern void (*D_006D67AC[])(Job *j);
extern void (*D_006D67B0[])(Job *j);
extern f32 D_006D7740[][3];     /* per body: where to stand at a ladder's top */
extern f32 D_006D7760[][3];     /* at a ledge */
extern f32 D_006D77A0[3];       /* before a hole */
extern f32 D_006D77B8[3];
extern f32 D_006D77D0[3];
extern s16 *D_006E3850[4];      /* by difficulty: a gun's damage to what's locked, by the gun and what */
extern u32 D_0048AC10[];
extern u32 D_0048AD90[];
extern ItemSlot D_003967D0[];
extern void (*D_006D67C4[])(Job *j);
extern s32 D_00387F50[];        /* (that job's args[0]) */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
void func_0018FAB0(f32 *out, const f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_001918A0(f32 *out, const f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B70B0(f32 *pos, s32 id);
u16 func_001ADEF0(s32 n);
void func_005400A0(s32 a, s32 b, s32 c);
void func_00540100(s32 id, s32 a, s32 b, s32 c);
void func_005403E0(s32 id, s32 arg);
void func_005405F0(u32 n, s32 on, u8 player);
void func_00584090(DrawObjFull *o, u16 id);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00588D30(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
ret_u8 func_005C14C0(DrawObjFull *o, u16 id);
void func_005C4260(void);
void func_00583F10(DrawObjFull *o, u16 item);
void func_005406B0(s32 row, s32 bit, s32 col);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540E10(u8 room, u8 id, s32 v);
void func_0064F3F0(u8 room, u8 id, s32 v);
s32 func_00540ED0(u8 model, s32 a);
void func_00590B40(s32 a);
void func_00540CC0(DrawObjFull *o, u8 how);
s8 func_0067D110(u8 item);
s8 func_0067D8B0(s8 x, s8 y);
void func_006850F0(s32 n);
void func_00685140(s32 n);
void func_00593920(s32 what, s32 id);

/* A flag, everyone's or the player's own (per 1). */
#define SET_FLAG(per, id, o) \
    do { \
        if (per == 0) { \
            func_005403E0(id, 1); \
        } else if (per == 1) { \
            if (func_001AF4D0() == 1) { \
                func_005405F0(id, 1, (o)->kind); \
            } else { \
                func_005405F0(id, 1, 0); \
            } \
        } \
    } while (0)

/* Once: what a door or ladder sets off. */
#define GONE_THROUGH(o, z) \
    do { \
        if ((o)->type == 0 && (o)->kind == D_0048BF60.unk1D && (z).call == 1) { \
            (z).call = -1; \
            func_00593920(((z).callArg & 0xF000) >> 12, (z).callArg & 0x1FF); \
        } \
    } while (0)

/* Flag id (what 0: an event's, else the scene's) is set if it isn't. */
#ifdef NON_MATCHING   /* registers (z and o swapped) */
void func_00593920(s32 what, s32 id) {
    u32 n;

    if (what == 0) {
        n = id & 0xFFFF;
        if (!(D_0048AD90[n >> 5] & (1 << (n & 0x1F)))) {
            func_005403E0(n, 1);
        }
    } else {
        id &= 0xFFFF;
        if (!((1 << (id & 0x1F)) & D_0048AC10[id >> 5])) {
            D_0048AC10[id >> 5] |= 1 << (id & 0x1F);
        }
    }
}
#endif

/* What a shot of the gun in slot item takes from something locked (weapon: which): at random. */
s32 func_00540F40(s16 weapon, u8 item) {
    u16 id = D_003967D0[item].unk6;
    u32 gun;
    s32 n;
    s16 *t;

    if (id < 0x19E || id > 0x1A1) {
        return 0;
    }
    gun = id - 0x19E;
    t = D_006E3850[D_0048BF60.unkBA & 3];
    if (gun >= 4) {
        return 0;
    }
    n = t[weapon + gun * 8] + 1;
    return (func_001ADEF0(1) & 0xFFFF) % n;
}

/* Kind 1: a ladder or a ledge. */
void func_005921B0(Zone *z);
#ifdef NON_MATCHING   /* first draft */
void func_005921B0(Zone *z) {
    DrawObjFull *o = z->who;
    f32 v[4];
    f32 m[16];

    switch (o->type) {
    case 0:
        o->unkAD0 = z->u.climb.id + 0x10;
        o->unkAD1 = 0xFF;
        o->unkAB8 = 1;
        o->unkAB9 = D_006D6D70[z->u.climb.kind];
        o->unkABA = 1;
        if (func_001AF540(o) != 0) {
            D_0048BF60.unk35 = z->u.climb.id2;
            D_0048BF60.unk37 = 2;
            D_00306590.unk20 = D_00306590.unk1A;
            D_00306590.unk22 = z->u.climb.room2;
        }
        break;
    case 1:
        o->unkAD0 = z->u.climb.id;
        o->unkAD1 = 0xFF;
        o->unkAB8 = 1;
        o->unkAB9 = D_006D6D70[z->u.climb.kind];
        o->unkABA = 1;
        ((u8 *)o)[0x102D] = z->u.climb.id2;
        ((u8 *)o)[GAME(0x115C, 0x1171)] = z->u.climb.room2;
        break;
    case 2:
        o->unkAD0 = z->u.climb.id;
        o->unkAD1 = 0xFF;
        o->unkAB8 = 1;
        o->unkAB9 = D_006D6D70[z->u.climb.kind];
        o->unkABA = 1;
        break;
    }
    switch (z->u.climb.kind) {
    case 0:
        o->unkAEA = 0;
        /* fall through */
    case 7:
        o->unkAC8 = z->u.climb.dir;
        *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
        o->unkACC = 168.0f;
        break;
    case 8:
        o->unkAEA = 0;
        o->unkAC8 = z->u.climb.dir;
        *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
        o->unkACC = 0.0f;
        break;
    case 1:
        o->unkAC8 = z->u.climb.dir;
        func_00340310(0, z->u.climb.dir, 0, m);
        func_001913A0(v, D_006D7740[(u8)o->unkB99], m);
        func_003404F0(o->unkABC, z->u.climb.pos, v);
        break;
    case 2:
    case 4:
        o->unkAC8 = z->u.climb.dir;
        func_00340310(0, z->u.climb.dir, 0, m);
        func_001913A0(v, D_006D7760[(u8)o->unkB99], m);
        func_003404F0(o->unkABC, z->u.climb.pos, v);
        o->unkACC = 168.0f;
        break;
    case 3:
    case 5:
        o->unkAC8 = z->u.climb.dir;
        func_00340310(0, z->u.climb.dir, 0, m);
        func_001913A0(v, D_006D7760[(u8)o->unkB99], m);
        func_003404F0(o->unkABC, z->u.climb.pos, v);
        o->unkACC = 168.0f;
        break;
    }
    GONE_THROUGH(o, z->u.climb);
}
#endif

#define SEEN(id) (D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << (id)))
#define DOOR_BIT(col, id) (D_0048AFB0[D_00306590.unk1C][col] & (1 << (id)))

/* Where to stand before the door (at, then to is added). */
#define DOOR_SPOT(o, d) \
    do { \
        func_0018FAB0(at, D_00470090.mats[(d).model]); \
        if ((o)->unkAB9 == 0x1A || (o)->unkAB9 == 0x29) { \
            func_001913A0(to, D_006D7630[(d).type], D_00470090.mats[(d).model]); \
        } else { \
            func_001913A0(to, D_006D7600[(d).type], D_00470090.mats[(d).model]); \
        } \
    } while (0)

/* Kind 2: a door inside the room (the ones to other rooms are kind 0, aots.c func_00591160). */
void func_005929E0(Zone *z);
#ifdef NON_MATCHING   /* first draft */
void func_005929E0(Zone *z) {
    DrawObjFull *o = z->who;
    s32 id = z->u.inner.id;
    s32 through = 0;
    f32 at[4];
    f32 to[4];
    u16 it;
    u8 st;

    switch (o->type) {
    case 0:
        if (z->u.inner.state == 2) {
            if (D_00470090.entries[id][1] == 1) {
                return;
            }
        } else if (D_00470090.entries[id][1] != 0 || DOOR_BIT(2, id)) {
            return;
        }
        o->unkAD0 = id;
        if (z->how == 5) {
            /* hiding behind it */
            if (o->kind != D_0048BF60.unk1D || z->u.inner.state != 0) {
                return;
            }
            if (D_00470090.entries[id][1] != 0 || DOOR_BIT(3, id)) {
                return;
            }
            o->unkAB8 = 1;
            o->unkAD0 = id;
            o->unkAD1 = z->u.inner.there;
            o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x18;
            if (!DOOR_BIT(5, id)) {
                func_005406B0(D_00306590.unk1C, id, 3);
            }
            D_00476DC5[D_0048BF60.unk1D] = 1;
            if (func_001AF540(o) != 0) {
                SEEN(id);
            }
        } else if (DOOR_BIT(0, id)) {
            /* locked */
            if (z->u.inner.state != 0) {
                o->unkAB9 = 0;
            } else {
                switch (z->how) {
                case 2:
                    it = D_003967D0[o->unkC82].unk6;
                    if (it >= 0x19E && it < 0x1A2) {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x21;
                        o->unkAB8 = 1;
                        z->u.inner.left = 200;
                        if (func_001AF540(o) != 0) {
                            SEEN(id);
                        }
                        func_005C4260();
                    } else if (z->u.inner.key == it) {
                        if (func_001AF540(o) != 0) {
                            func_00590B40(1);
                            func_005400A0(2, 0x28, 0x3C);
                            SEEN(id);
                        }
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 3;
                        o->unkAB8 = 1;
                        func_00540700(D_00306590.unk1C, id, 0);
                        func_00583F10(o, z->u.inner.key);
                        func_005C4260();
                    } else {
                        o->unkAB9 = 0;
                    }
                    break;
                case 6:
                    if (z->u.inner.left == 0) {
                        break;
                    }
                    if (!DOOR_BIT(5, id)) {
                        z->u.inner.left -= (s16)func_00540F40(z->u.inner.weapon, o->unkC82);
                    }
                    if (z->u.inner.left <= 0) {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x25;
                        if (func_001AF540(o) != 0) {
                            func_005400A0(2, 0x1E, 0x28);
                        }
                        func_00540700(D_00306590.unk1C, id, 0);
                        o->unkAB8 = 1;
                    } else {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x23;
                        o->unkAB8 = 0;
                        func_001B70B0((f32 *)(*(u8 **)((u8 *)o->model + 0x85C) + 0x30),
                                      func_00540ED0(z->u.inner.model, 1));
                    }
                    break;
                default:
                    if (func_001AF540(o) != 0) {
                        func_00590B40(1);
                        SEEN(id);
                    }
                    if (z->u.inner.key == -2) {
                        if (func_001AF540(o) != 0) {
                            func_005400A0(2, 0x28, 0x3C);
                        }
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 9;
                        func_00540700(D_00306590.unk1C, id, 0);
                    } else {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 5;
                        if (func_001AF540(o) != 0) {
                            if (z->u.inner.msg != 0xFFFF) {
                                func_00540100(z->u.inner.msg, 0x14, 0x28, 3);
                            }
                            func_00590B40(1);
                            SEEN(id);
                        }
                    }
                    o->unkAB8 = 1;
                    break;
                }
            }
            o->unkABA = 0;
        } else {
            if (z->how == 2 || z->how == 6) {
                return;
            }
            switch (z->u.inner.state) {
            case 0:
                if (func_001AF540(o) != 0) {
                    func_00590B40(1);
                    SEEN(id);
                }
                if (DOOR_BIT(3, id)) {
                    o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x27;
                    if (func_001AF540(o) != 0) {
                        func_005400A0(1, 0x28, 0x3C);
                    }
                } else {
                    o->unkAB9 = D_0023A8F0[z->u.inner.type] + 1;
                    func_00540700(D_00306590.unk1C, id, 3);
                }
                through = 1;
                break;
            case 1:
                if (func_001AF540(o) != 0) {
                    func_00590B40(1);
                    SEEN(id);
                }
                o->unkACC = 168.0f;
                through = 1;
                o->unkAB9 = 0x1A;
                break;
            case 2:
                if (D_00470090.entries[id][1] == 0) {
                    func_0064F3F0(D_00306590.unk1C, id, 1);
                    func_00540E10(D_00306590.unk1C, id, 1);
                    o->unkAB9 = 0x1D;
                } else {
                    func_0064F3F0(D_00306590.unk1C, id, 0);
                    func_00540E10(D_00306590.unk1C, id, 0);
                    o->unkAB9 = 0x1E;
                }
                break;
            case 3:
                if (func_001AF540(o) != 0) {
                    func_00590B40(1);
                    SEEN(id);
                }
                o->unkACC = 168.0f;
                through = 1;
                o->unkAB9 = 0x29;
                break;
            default:
                return;
            }
            o->unkAB8 = 1;
            o->unkABA = 0;
            o->unkAD0 = id;
            o->unkAD1 = z->u.inner.there;
        }
        DOOR_SPOT(o, z->u.inner);
        if (through != 0 && z->u.inner.call == 1) {
            z->u.inner.call = -1;
            func_00593920((z->u.inner.callArg & 0xF000) >> 12, z->u.inner.callArg & 0x1FF);
        }
        break;
    case 1:
        o->unkABA = 0;
        o->unkAD0 = id;
        o->unkAD1 = z->u.inner.there;
        if (DOOR_BIT(0, id)) {
            o->unkAB9 = D_0023A8F0[z->u.inner.type] + 5;
        } else {
            o->unkAB9 = D_0023A8F0[z->u.inner.type] + 1;
        }
        DOOR_SPOT(o, z->u.inner);
        break;
    case 2:
        st = D_00470090.entries[id][1];
        if (st == 1) {
            return;
        }
        if (st == 2) {
            o->unkAB9 = 7;
            o->unkAB8 = 1;
            func_0018FAB0(at, D_00470090.mats[z->u.inner.model]);
            if (o->kind == 0x29 || o->kind == 0x1B || o->kind == 0x16 || o->kind == 1) {
                func_001913A0(to, D_006D7660[z->u.inner.type], D_00470090.mats[z->u.inner.model]);
            }
        } else if (st == 0) {
            if (DOOR_BIT(0, id)) {
                o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x27;
            } else {
                switch (z->u.inner.state) {
                case 0:
                    if (DOOR_BIT(2, id)) {
                        o->unkAB9 = 7;
                    } else if (DOOR_BIT(3, id)) {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 0x27;
                    } else {
                        o->unkAB9 = D_0023A8F0[z->u.inner.type] + 1;
                    }
                    break;
                case 1:
                    o->unkACC = 168.0f;
                    o->unkAB9 = 0x1A;
                    break;
                case 2:
                    break;
                case 3:
                    o->unkACC = 168.0f;
                    o->unkAB9 = 0x29;
                    break;
                default:
                    return;
                }
            }
            func_0018FAB0(at, D_00470090.mats[z->u.inner.model]);
            if (o->kind == 0x29 || o->kind == 0x1B || o->kind == 0x16 || o->kind == 1) {
                if (o->unkAB9 == 0x27 || o->unkAB9 == 0x28) {
                    func_001913A0(to, D_006D7690[z->u.inner.type], D_00470090.mats[z->u.inner.model]);
                } else {
                    func_001913A0(to, D_006D7660[z->u.inner.type], D_00470090.mats[z->u.inner.model]);
                }
            }
            o->unkAB8 = 1;
        }
        break;
    }
    func_003404F0(o->unkABC, at, to);
    o->unkAC8 = z->u.inner.dir;
    o->unkAB8 = 1;
    o->unkABB = z->u.inner.model;
}
#endif

/* The two flags a kind-7 zone sets. */
#define ACT_FLAG(set, flag, o) \
    do { \
        switch (set) { \
        case 1: \
            func_005403E0(flag, 1); \
            break; \
        case 2: \
            if (func_001AF4D0() == 1) { \
                func_005405F0(flag, 1, (o)->kind); \
            } else { \
                func_005405F0(flag, 1, 0); \
            } \
            break; \
        } \
    } while (0)

/* Kind 7: something one does there (reaction z->u.act.react), or is asked about (3, 4: askjobs.c). */
void func_005947C0(Zone *z);
#ifdef NON_MATCHING   /* first draft */
void func_005947C0(Zone *z) {
    Vec3 ahead = D_006D6D90;
    DrawObjFull *o = z->who;
    f32 to[4];
    f32 fwd[4];
    f32 at[4];
    f32 pos[4];
    f32 m[16];
    s32 player = 0;
    s32 slot;
    Job *j;

    if (o->type != 0) {
        return;
    }
    if (func_001AF4D0() == 1) {
        player = o->kind;
    }
    func_00340310(0, z->u.act.dir, 0, m);
    func_0018FAB0(at, D_00470090.mats[z->u.act.model]);
    switch (z->u.act.react) {
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xF:
    case 0x10:
        break;
    case 2:
    case 0x22:
        /* facing it */
        o->unkAC8 = z->u.act.dir;
        o->unkABB = z->u.act.model;
        if (z->u.act.react == 2) {
            func_001913A0(to, D_006D7810[(u8)o->unkB99], m);
        } else {
            func_001913A0(to, D_006D78C0, D_00470090.mats[z->u.act.model]);
        }
        func_003404F0(pos, at, to);
        func_00191750(to);
        func_00340310(0, o->unk92, 0, m);
        func_001913A0(fwd, &ahead.x, m);
        if (!(func_001917C0(to, fwd) <= 0.0f)) {
            return;
        }
        func_001918A0(o->unkABC, pos);
        if (z->u.act.react == 0x22) {
            ACT_FLAG(z->u.act.set1, z->u.act.flag1, o);
            ACT_FLAG(z->u.act.set2, z->u.act.flag2, o);
        }
        break;
    case 3:
        slot = z->u.act.flag1;
        j = &D_00387670[player][slot];
        memset(j, 0, sizeof(Job));
        func_00588D30(slot, 4, D_006D67B0[0], o->kind);
        j->args[0] = z->u.act.set1;
        j->args[1] = (s32)z;
        return;
    case 4:
        slot = z->u.act.flag1;
        j = &D_00387670[player][slot];
        memset(j, 0, sizeof(Job));
        func_00588D30(slot, 3, D_006D67AC[0], o->kind);
        j->args[0] = z->u.act.set1;
        j->args[1] = (s32)z;
        return;
    case 0xD:
    case 0xE:
        o->unkAC8 = z->u.act.dir;
        o->unkABB = z->u.act.model;
        o->unkAB9 = 0x13;
        func_001913A0(to, z->u.act.react == 0xE ? D_006D7840 : D_006D7860, m);
        func_003404F0(o->unkABC, at, to);
        ACT_FLAG(z->u.act.set1, z->u.act.flag1, o);
        ACT_FLAG(z->u.act.set2, z->u.act.flag2, o);
        break;
    case 0x1A:
    case 0x1B:
        o->unkAC8 = z->u.act.dir;
        o->unkABB = z->u.act.model;
        func_001913A0(to, D_006D7880[(u8)o->unkB99 + (z->u.act.react - 0x1A) * 2],
                      D_00470090.mats[z->u.act.model]);
        func_003404F0(o->unkABC, at, to);
        break;
    case 0x1F:
        o->unkAC8 = z->u.act.dir;
        o->unkABB = z->u.act.model;
        func_001913A0(to, D_006D78B0, D_00470090.mats[z->u.act.model]);
        func_003404F0(o->unkABC, at, to);
        break;
    case 0x21:
        o->unkAC8 = z->u.act.dir;
        o->unkABB = z->u.act.model;
        o->unkAB9 = 0x2E;
        func_0018FAB0(at, D_00470090.mats[z->u.act.model]);
        func_001913A0(to, D_006D7600[z->u.act.door], D_00470090.mats[z->u.act.model]);
        func_003404F0(o->unkABC, at, to);
        ACT_FLAG(z->u.act.set1, z->u.act.flag1, o);
        ACT_FLAG(z->u.act.set2, z->u.act.flag2, o);
        break;
    default:
        return;
    }
    func_00540CC0(o, z->u.act.react);
}
#endif

/* Kind 4: a place where an item does something: sets a flag. */
void func_00593C10(Zone *z);
#ifdef NON_MATCHING   /* registers (z and o swapped) */
void func_00593C10(Zone *z) {
    DrawObjFull *o = z->who;
    s32 id;

    if (o->type != 0) {
        return;
    }
    switch (z->u.use.who) {
    case 0:
        break;
    case 1:
        if ((o->kind != z->u.use.arg) != z->u.use.not) {
            return;
        }
        break;
    case 2:
        if ((o->unkB98 != z->u.use.arg) != z->u.use.not) {
            return;
        }
        break;
    case 3:
        if (func_001AF4D0() == 0) {
            return;
        }
        if (func_001AF540(o) != 0) {
            return;
        }
        break;
    case 4:
        if (func_001AF540(o) == 0) {
            return;
        }
        break;
    }
    switch (z->u.use.how) {
    case 0:
        id = z->u.use.flag & 0x1FF;
        SET_FLAG(z->u.use.per, id, o);
        if (func_001AF540(o) != 0) {
            func_00584090(o, z->u.use.item);
            func_005C4260();
            if (z->u.use.msg != -1) {
                func_00540100((u16)z->u.use.msg, 0x14, 0x28, 3);
            }
        }
        break;
    case 1:
        if (func_005C14C0(o, z->u.use.item) != 0) {
            id = z->u.use.flag & 0x1FF;
            SET_FLAG(z->u.use.per, id, o);
        }
        break;
    case 2:
        if (func_005C14C0(o, z->u.use.item) != 0 && func_005C14C0(o, z->u.use.item2) != 0) {
            id = z->u.use.flag & 0x1FF;
            SET_FLAG(z->u.use.per, id, o);
        }
        break;
    case 3:
        id = z->u.use.flag & 0x1FF;
        SET_FLAG(z->u.use.per, id, o);
        func_005842A0(o, z->u.use.item);
        if (func_001AF540(o) != 0) {
            func_005C4260();
            if (z->u.use.msg != -1) {
                func_00540100((u16)z->u.use.msg, 0x14, 0x28, 3);
            }
        }
        break;
    }
}
#endif

/* Kind 6: a hole to crawl through. */
void func_00594320(Zone *z);
#ifdef NON_MATCHING   /* first draft */
void func_00594320(Zone *z) {
    Vec3 ahead = D_006D6D80;
    DrawObjFull *o = z->who;
    f32 to[4];
    f32 fwd[4];
    f32 at[4];
    f32 pos[4];
    f32 m[16];
    s32 k = z->u.hole.kind;

    if ((o->type != 0 && o->type != 1) || k == 3) {
        return;
    }
    func_00340310(0, z->u.hole.dir, 0, m);
    func_0018FAB0(at, D_00470090.mats[z->u.hole.model]);
    if (o->unk54F == 0x1A) {
        /* crawling: out of it */
        if (k == 2 || (o->type == 0 && k == 6)) {
            return;
        }
        if (k == 4 || k == 5) {
            if (o->type == 0) {
                if (func_001AF540(o) != 0) {
                    D_0048BF60.unk37 = 4;
                    D_0048BF60.unk35 = k == 4 ? z->u.hole.id2 | 0x80 : z->u.hole.id2;
                    D_00306590.unk20 = D_00306590.unk1A;
                    D_00306590.unk22 = z->u.hole.room2;
                }
                o->unkABA = 1;
            }
            o->unkAB9 = k == 4 ? 0xF : 0x10;
            o->unkAB8 = 1;
            return;
        }
        o->unkAB9 = 0xE;
        func_001918A0(o->unkABC, at);
        o->unkABC[1] = z->y[0];
    } else {
        /* into it, facing it */
        if (k == 4) {
            return;
        }
        if (k == 2) {
            func_001913A0(to, D_006D77B8, m);
        } else if (o->type == 0 && k == 6) {
            func_001913A0(to, D_006D77D0, m);
        } else {
            func_001913A0(to, D_006D77A0, m);
        }
        func_003404F0(pos, at, to);
        func_00191750(to);
        func_00340310(0, o->unk92, 0, m);
        func_001913A0(fwd, &ahead.x, m);
        if (!(func_001917C0(to, fwd) <= 0.0f)) {
            return;
        }
        func_001918A0(o->unkABC, pos);
        if (o->type == 0 && k == 6) {
            o->unkAB9 = 0x16;
        } else if (k == 2) {
            o->unkAB9 = 0xD;
        } else {
            o->unkAB9 = 0xB;
        }
    }
    o->unkAB8 = 1;
    o->unkAC8 = z->u.hole.dir;
    o->unkABB = z->u.hole.model;
}
#endif

/* Kind 8: a script of the room's (func_006850F0). */
void func_005950C0(Zone *z) {
    if (z->who->type != 0) {
        return;
    }
    switch (z->u.call.a) {
    case 0:
        func_006850F0(z->u.call.c);
        break;
    case 1:
        break;
    }
}

/* Kind 9: a sound from its middle, once. */
void func_00595110(Zone *z) {
    f32 pos[3];

    if (z->who->type == 0) {
        pos[0] = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) / 4.0f;
        pos[2] = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) / 4.0f;
        pos[1] = (z->y[0] + z->y[1]) / 2.0f;
        func_001B6FD0(pos, z->u.call.b);
        z->on = 0;
    }
}

/* Kind 0xA: nothing. */
void func_005951E0(Zone *z) {
}

/* Kind 0xB: a script starts or stops (once, with d 0). */
void func_005951F0(Zone *z) {
    if (z->u.call.b != 0) {
        func_006850F0(z->u.call.c);
    } else {
        func_00685140(z->u.call.c);
    }
    if (z->u.call.d == 0) {
        z->on = 0;
    }
}

/* Kind 0xC: goes at once. */
void func_00595240(Zone *z) {
    z->on = 0;
}

/* Kind 0xD: something locked: opened (how 2) or shot off (6). */
void func_00595250(Zone *z) {
    DrawObjFull *o = z->who;

    if (o->type != 0) {
        return;
    }
    switch (z->how) {
    case 2:
        o->unkAB9 = 0x2A;
        z->u.lock.left = 200;
        func_005C4260();
        o->unkAB8 = 1;
        break;
    case 6:
        if (z->u.lock.left != 0) {
            z->u.lock.left -= (s16)func_00540F40(z->u.lock.weapon, o->unkC82);
            if (z->u.lock.left <= 0) {
                o->unkAB9 = 0x2C;
                if (func_001AF540(o) != 0) {
                    func_005400A0(2, 0x28, 0x3C);
                }
                SET_FLAG(z->u.lock.per, z->u.lock.flag, o);
                o->unkAB8 = 1;
            } else {
                o->unkAB9 = 0x2B;
                o->unkAB8 = 0;
                func_001B70B0(z->u.lock.pos, 0xD);
            }
        }
        break;
    }
    o->unkAC8 = z->u.lock.dir;
    *(Vec3 *)o->unkABC = *(Vec3 *)z->u.lock.pos;
    o->unkAB8 = 1;
}

/* Kind 0x82: beside a placed thing one can climb on. */
void func_00595530(Zone *z);
#ifdef NON_MATCHING   /* registers (z and o swapped) */
#ifndef VERSION_F2
void func_00595530(Zone *z) {
    DrawObjFull *o = z->who;

    if (func_0067D110(z->u.thing.item) != 0) {
        if (!(o->unkBA0 & GAME(0x4000, 0x1000000)) || o->unkCB0 != z->u.thing.item) {
            o->unkC74 = 1;
            o->unkC75 = 1;
            o->unkC76 = z->u.thing.side;
            o->unkCB0 = z->u.thing.item;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0068ABA0(s32 arg0, s32 arg1, s32 arg2);

void func_00595530(Zone *z) {
    u8 *temp_s1;

    temp_s1 = (u8 *)z->who;
    if ((s8)F2_func_0068ABA0((s32)FIELD(z, u8, 0x44), (s32)((u8 *)temp_s1 + 0x38), (s32)FIELD(temp_s1, u8, 3)) != 0) {
        if (FIELD(temp_s1, s32, 0xBB8) & 0x01000000) {
            if (FIELD(temp_s1, u8, 0xCC0) != FIELD(z, u8, 0x44)) {
                goto block_4;
            }
        } else {
block_4:
            FIELD(temp_s1, s8, 0xC84) = 1;
            FIELD(temp_s1, s8, 0xC85) = 1;
            FIELD(temp_s1, u8, 0xC86) = (u8)FIELD(z, u8, 0x45);
            FIELD(temp_s1, u8, 0xCC0) = (u8)FIELD(z, u8, 0x44);
        }
    }
}
#endif
#endif

/* Which side (1 z up, 2 x up, 4 z down, 8 x down) of the zone o at pos faces, and to, 50 in from it. */
u8 func_0054D5A0(f32 *pos, s16 dir, Zone *z, f32 *to);
#ifdef NON_MATCHING   /* first draft */
u8 func_0054D5A0(f32 *pos, s16 dir, Zone *z, f32 *to) {
    f32 v[3];
    f32 fwd[3];
    f32 m[16];
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 dx = 0.0f;
    f32 dz = 0.0f;
    f32 tx;
    f32 tz;
    u8 sx = 0;
    u8 sz = 0;
    s32 i;

    *(Vec3 *)to = *(Vec3 *)pos;
    x0 = x1 = z->corner[0][0];
    z0 = z1 = z->corner[0][1];
    for (i = 1; i < 4; i++) {
        if (!(x0 <= z->corner[i][0])) {
            x0 = z->corner[i][0];
        }
        if (x1 < z->corner[i][0]) {
            x1 = z->corner[i][0];
        }
        if (!(z0 <= z->corner[i][1])) {
            z0 = z->corner[i][1];
        }
        if (z1 < z->corner[i][1]) {
            z1 = z->corner[i][1];
        }
    }
    fwd[2] = 1.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    func_00340310(0, dir, 0, m);
    func_001913A0(v, fwd, m);
    if (!(v[0] <= 0.0f)) {
        sx = 2;
        x = x1 - 50.0f;
        dx = x1 - pos[0];
    }
    if (v[0] < 0.0f) {
        sx = 8;
        x = 50.0f + x0;
        dx = x0 - pos[0];
    }
    if (!(v[2] <= 0.0f)) {
        sz = 1;
        y = z1 - 50.0f;
        dz = z1 - pos[2];
    }
    if (v[2] < 0.0f) {
        sz = 4;
        y = 50.0f + z0;
        dz = z0 - pos[2];
    }
    tx = 1000.0f;
    tz = 1000.0f;
    if (v[2] != 0.0f) {
        tz = dz / v[2];
    }
    if (v[0] != 0.0f) {
        tx = dx / v[0];
    }
    if (!(tz <= tx)) {
        to[0] = x;
        return sx;
    }
    to[2] = y;
    return sz;
}
#endif

/* Whether thing item can be left on that side: no wall there and nothing else. */
s32 func_0067D190(u8 item, u8 side);
#ifdef NON_MATCHING   /* first draft */
s32 func_0067D190(u8 item, u8 side) {
    ZoneSlot *s = &D_00395720[item & 0x1F];
    s8 x;
    s8 y;
    s32 i;

    if (s->used == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= D_00395EA0.w || s->y < 0 || s->y >= D_00395EA0.h) {
        return 0;
    }
    x = s->x + 1;
    y = s->y + 1;
    switch (side) {
    case 2:
        x += s->w;
        for (i = 0; i < s->h; i++, y++) {
            if ((D_00395EA0.wall[x][y >> 5] & (1 << (y & 0x1F))) || func_0067D8B0(x - 1, y - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 1:
        y += s->h;
        for (i = 0; i < s->w; i++, x++) {
            if ((D_00395EA0.wall[x][y >> 5] & (1 << (y & 0x1F))) || func_0067D8B0(x - 1, y - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 8:
        x -= 1;
        for (i = 0; i < s->h; i++, y++) {
            if ((D_00395EA0.wall[x][y >> 5] & (1 << (y & 0x1F))) || func_0067D8B0(x - 1, y - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 4:
        y -= 1;
        for (i = 0; i < s->w; i++, x++) {
            if ((D_00395EA0.wall[x][y >> 5] & (1 << (y & 0x1F))) || func_0067D8B0(x - 1, y - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
#endif

/* Kind 0x83: on top of a placed thing: the way down one faces. */
void func_005955B0(Zone *z);
#ifdef NON_MATCHING   /* registers (z and o swapped) */
#ifndef VERSION_F2
void func_005955B0(Zone *z) {
    DrawObjFull *o = z->who;
    f32 to[4];
    u8 side;

    if (!(o->unkBA0 & GAME(0x4000, 0x1000000)) && o->unkCB0 == z->u.thing.item) {
        return;
    }
    side = func_0054D5A0(o->unk38, o->unk92, z, to);
    if ((s8)func_0067D190(z->u.thing.item, side) == 0) {
        return;
    }
    o->unkC74 = 1;
    o->unkC75 = 2;
    o->unkCB0 = z->u.thing.item;
    switch (side) {
    case 2:
        o->unkAC8 = 0x4000;
        break;
    case 8:
        o->unkAC8 = 0xC000;
        break;
    case 1:
        o->unkAC8 = 0;
        break;
    case 4:
        o->unkAC8 = 0x8000;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0068ACB0(s32 arg0, s32 arg1);

void func_005955B0(Zone *z) {
    f32 sp40[0x10];         /* (what is known: its address is handed on) */
    s32 temp_a0;
    s32 temp_s2;
    s32 var_v1;

    u8 *temp_s1;

    temp_s1 = (u8 *)z->who;
    if (((FIELD(temp_s1, s32, 0xBB8) & 0x01000000) || (FIELD(temp_s1, u8, 0xCC0) != FIELD(z, u8, 0x44))) && (temp_s2 = func_0054D5A0((f32 *)((u8 *)temp_s1 + 0x38), FIELD(temp_s1, s16, 0x92), z, sp40) & 0xFF, ((s8)F2_func_0068ACB0((s32)((u8 *)temp_s1 + 0x38), temp_s2) != 0))) {
        FIELD(temp_s1, s8, 0xC84) = 1;
        temp_a0 = temp_s2 & 0xFF;
        FIELD(temp_s1, s8, 0xC85) = 2;
        FIELD(temp_s1, u8, 0xCC0) = (u8)FIELD(z, u8, 0x44);
        switch (temp_a0) {
        default:
            var_v1 = 0x4000;
            if (temp_a0 != 2) {
                return;
            }
            FIELD(temp_s1, s32, 0xAC8) = var_v1;
            break;
        case 8:
            var_v1 = 0xC000;
            FIELD(temp_s1, s32, 0xAC8) = var_v1;
            break;
        case 1:
            FIELD(temp_s1, s32, 0xAC8) = 0;
            return;
        case 4:
            var_v1 = 0x8000;
            FIELD(temp_s1, s32, 0xAC8) = var_v1;
            break;
        }
    }
}
#endif
#endif

/* Kind 0x84: behind a broken door (z->u.part.door): through it. */
void func_00592720(Zone *z) {
    Zone *d = z->u.part.door;
    DrawObjFull *o = z->who;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        if (func_001AF540(o) != 0) {
            D_00306590.unk20 = D_00306590.unk1A;
            D_00306590.unk22 = d->u.door.room2;
            D_0048BF60.unk35 = d->u.door.id2;
            D_0048BF60.unk37 = 5;
            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << d->u.door.id);
        }
        o->unkACC = 168.0f;
        o->unkAB9 = D_0023A8F0[z->u.part.type] + 0x1F;
        o->unkAB8 = 1;
        o->unkABA = 1;
        o->unkAD0 = d->u.door.id;
        o->unkAD1 = 0xFF;
        break;
    case 1:
        return;
    case 2:
        o->unkAB9 = 7;
        o->unkAB8 = 1;
        o->unkACC = 168.0f;
        o->unkAD1 = 0xFF;
        break;
    }
    o->unkAC8 = (d->u.door.dir - 0x8000) & 0xFFFF;
    o->unkABB = d->u.door.model;
    GONE_THROUGH(o, d->u.door);
}

/* Kind 0x85: in a door's way: it is held open. */
void func_005928E0(Zone *z) {
    Zone *d = z->u.part.door;
    DrawObjFull *o = z->who;

    switch (o->type) {
    case 0:
        if (func_001AF540(o) != 0) {
            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << d->u.door.id);
            o->unkBA4 |= 0x20000;
        }
        if (func_001AF4D0() == 1) {
            o->unkBA4 |= 0x20000;
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
    D_00470090.entries[d->u.door.id][2] = 1;
}

/* Kind 0x86: a look through another camera (job kind 9). */
void func_005956A0(Zone *z) {
    DrawObjFull *o = z->who;

    if (o->type == 0 && func_001AF540(o) != 0) {
        func_00588D30(8, 9, D_006D67C4[0], o->kind);
        D_00387F50[0] = *(u8 *)&z->u.w[0];
    }
}

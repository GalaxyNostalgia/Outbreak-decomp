#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "actions.h"

/* GAME.BIN: where a character stands as it comes into a room, by how (Options and D_0048BF60.unk37 say,
   roomreset.c): out of a door, off a ladder or a ledge, out of a hole. */

/* A zone (aots.c), as its kind reads it. */
typedef struct ArriveZone {
    u8 unk0[0x20];
    s32 floor;          /* 0x20 */
    u8 unk24[4];
    struct ArriveZone *prev; /* 0x28 */
    u8 unk2C[4];
    u8 type;            /* 0x30: 0 a door, 1 a ladder or a ledge, 6 a hole */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    union {
        struct {
            s32 room2;  /* 0x44: the room on the other side */
            s32 id2;    /* 0x48: its door there */
            s32 model;  /* 0x4C: whose matrix */
            s32 inType; /* 0x50: the door's type, coming in */
            s32 type;   /* 0x54: going out */
            s32 dir;    /* 0x58 */
            s32 unk5C;
            s32 state;  /* 0x60 */
        } door;
        struct {
            u8 unk44[8];
            f32 pos[3]; /* 0x4C */
            s32 dir;    /* 0x58 */
            u8 unk5C[0x6C - 0x5C];
            u32 kind;   /* 0x6C */
            u32 height; /* 0x70 */
            u8 unk74[4];
            s32 model;  /* 0x78 */
            u8 unk7C[0x86 - 0x7C];
            u16 flag;   /* 0x86: set by a partner using it (0xFFFF none) */
        } climb;
        struct {
            u8 unk44[4];
            s32 dir;    /* 0x48 */
            s32 kind;   /* 0x4C: 4 one end, 5 the other */
            u8 unk50[4];
            s32 id;     /* 0x54 */
            u8 unk58[8];
            s32 model;  /* 0x60 */
        } hole;
    } u;
} ArriveZone;

/* (part of D_00470090) */
typedef struct {
    u8 unk0[0xB20];
    f32 mats[0x80][16];         /* 0xB20: per model its matrix */
    u8 unk2B20[0x4730 - 0x2B20];
    u8 entries[0x10][0x60];     /* 0x4730: per door */
} ArriveWork;

extern ArriveWork D_00470090;
extern DrawObjFull D_00476DD0[8];
extern s16 D_0023BD88;          /* how many zones are free (0x80: none is in use) */
extern ArriveZone *D_0023BD90;  /* the last */
extern u16 D_0048AFB0[][6];     /* per room: its doors' bits (aots.c) */
extern u8 D_0023A8F0[];         /* per door type: its first message */
extern u8 D_006D6D70[];         /* per ladder kind: its message */
extern f32 D_006D7600[][3];     /* per door type: where to stand (this side) */
extern f32 D_006D7630[][3];     /* the same, for 0x1A / 0x29 */
extern f32 D_006D76C0[][3];     /* the same, for the enemies that use doors */
extern f32 D_006D7720[][3];     /* per body: at a ladder's top */
extern f32 D_006D7780[][3];     /* at a ledge */
extern f32 D_006D77F0[][3];     /* at a hole */

void func_0018FAB0(f32 *out, const f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540CC0(DrawObjFull *o, u8 how);
void func_00590B40(s32 a);
void func_005403E0(s32 id, s32 arg);
void func_00822150(DrawObjFull *o, s32 mode);     /* SINGLE.BIN */

#define FOR_ZONES(z) for (z = D_0023BD90; z != NULL; z = z->prev)

/* Stand (unkAC8 the heading) where the others are told too. */
#define STAND(o, d) \
    do { \
        s32 h = d; \
        (o)->unkAC8 = h; \
        (o)->unk92 = h; \
        *(Vec3 *)(o)->unkABC = *(Vec3 *)(o)->unk38; \
        (o)->unkAB8 = 1; \
    } while (0)

/* Out of door id (how 1; 5: a door that is in use): the action that ends it (unkAB9). */
void func_00550220(u8 how, u8 id, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00550220(u8 how, u8 id, DrawObjFull *o) {
    ArriveZone *q;
    ArriveZone *z;
    f32 v[4];

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = NULL;
    FOR_ZONES(q) {
        if (q->type == 0 && q->id == id) {
            z = q;
        }
    }
    if (z == NULL) {
        return;
    }
    func_0018FAB0(o->unk38, D_00470090.mats[z->u.door.model]);
    switch (o->type) {
    case 0:
        if (D_0048BF60.unk64 != 0) {
            func_001913A0(v, D_006D7600[z->u.door.type], D_00470090.mats[z->u.door.model]);
            break;
        }
        o->unkABB = z->u.door.model;
        if (o->kind == D_0048BF60.unk1D) {
            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << z->id);
        }
        switch (z->u.door.state) {
        case 0:
            func_00540700(D_00306590.unk1C, z->id, 3);
            func_00540700(z->u.door.room2, z->u.door.id2, 3);
            if (D_0048AFB0[D_00306590.unk1C][2] & (1 << z->id)) {
                o->unkACC = 168.0f;
                o->unkAB9 = D_0023A8F0[z->u.door.inType] + 0x1F;
            } else if (how == 5 && o->kind == D_0048BF60.unk1D) {
                o->unkACC = 168.0f;
                o->unkAB9 = D_0023A8F0[z->u.door.inType] + 0x1F;
            } else {
                o->unkAB9 = D_0023A8F0[z->u.door.inType] + 1;
                func_00590B40(2);
            }
            break;
        case 1:
            if (how == 5 && o->kind == D_0048BF60.unk1D) {
                o->unkACC = 168.0f;
                o->unkAB9 = 0x2F;
            } else {
                o->unkACC = 168.0f;
                o->unkAB9 = 0x1A;
                func_00590B40(2);
            }
            break;
        case 2:
            break;
        case 3:
            if (how == 5 && o->kind == D_0048BF60.unk1D) {
                o->unkACC = 168.0f;
                o->unkAB9 = 0x30;
            } else {
                o->unkACC = 168.0f;
                o->unkAB9 = 0x29;
                func_00590B40(2);
            }
            break;
        }
        if (o->unkAB9 == 0x1A || o->unkAB9 == 0x29) {
            func_001913A0(v, D_006D7630[z->u.door.inType], D_00470090.mats[z->u.door.model]);
        } else {
            func_001913A0(v, D_006D7600[z->u.door.inType], D_00470090.mats[z->u.door.model]);
        }
        break;
    case 1:
        o->unkABB = z->u.door.model;
        o->unkAB9 = D_0023A8F0[z->u.door.inType] + 1;
        func_001913A0(v, D_006D7600[z->u.door.inType], D_00470090.mats[z->u.door.model]);
        break;
    case 2:
        if (o->kind != 1 && o->kind != 0x29 && o->kind != 0x16 && o->kind != 0x2B) {
            return;
        }
        o->unkABB = z->u.door.model;
        switch (z->u.door.state) {
        case 0:
            if (D_00470090.entries[z->id][1] != 0 || how == 5
                || (D_0048AFB0[D_00306590.unk1C][2] & (1 << z->id))) {
                o->unkAB9 = 7;
                o->unkACC = 168.0f;
            } else {
                o->unkAB9 = D_0023A8F0[z->u.door.inType] + 1;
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
        }
        if (o->kind == 0x2B && (o->unkAB9 == 0x1A || o->unkAB9 == 0x29)) {
            func_001913A0(v, D_006D7630[z->u.door.inType], D_00470090.mats[z->u.door.model]);
        } else {
            func_001913A0(v, D_006D76C0[z->u.door.inType], D_00470090.mats[z->u.door.model]);
        }
        break;
    }
    func_003404F0(o->unk38, o->unk38, v);
    STAND(o, z->u.door.dir);
}
#endif

/* Off ladder or ledge id. */
void func_005508A0(u8 id, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005508A0(u8 id, DrawObjFull *o) {
    ArriveZone *q;
    ArriveZone *z;
    f32 v[4];
    f32 m[16];

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = NULL;
    FOR_ZONES(q) {
        if (q->type == 1 && q->id == id) {
            z = q;
        }
    }
    if (z == NULL) {
        return;
    }
    switch (o->type) {
    case 0:
        o->unkAB9 = D_006D6D70[z->u.climb.kind];
        switch (z->u.climb.kind) {
        case 0:
        case 7:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
            o->unkACC = z->u.climb.height;
            break;
        case 1:
            o->unkAC8 = z->u.climb.dir - 0x8000;
            o->unk92 = o->unkAC8;
            func_00340310(0, o->unk92, 0, m);
            func_001913A0(v, D_006D7720[o->unkB99], m);
            func_003404F0(o->unk38, z->u.climb.pos, v);
            *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
            o->unkACC = 0.0f;
            o->unkABB = z->u.climb.model;
            break;
        case 2:
        case 4:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            func_00340310(0, o->unk92, 0, m);
            func_001913A0(v, D_006D7780[o->unkB99], m);
            func_003404F0(o->unk38, z->u.climb.pos, v);
            *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
            o->unkACC = z->u.climb.height;
            break;
        case 3:
        case 5:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            func_00340310(0, o->unk92, 0, m);
            func_001913A0(v, D_006D7780[o->unkB99], m);
            func_003404F0(o->unk38, z->u.climb.pos, v);
            *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
            o->unkACC = z->u.climb.height;
            break;
        case 6:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
            func_00540CC0(o, 0xB);
            return;
        }
        break;
    case 1:
        switch (z->u.climb.kind) {
        case 0:
        case 7:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
            break;
        }
        break;
    case 2:
        switch (z->u.climb.kind) {
        case 0:
        case 7:
            o->unkAC8 = z->u.climb.dir;
            o->unk92 = o->unkAC8;
            *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
            break;
        }
        break;
    }
    o->unkAB8 = 1;
}
#endif

/* Out of hole id & 0x7F (0x80: at its other end). */
void func_00550CF0(u8 id, DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00550CF0(u8 id, DrawObjFull *o) {
    ArriveZone *q;
    ArriveZone *z;
    f32 at[4];
    f32 v[4];
    f32 m[16];
    s32 n;
    s32 far;

    if (D_0023BD88 == 0x80) {
        return;
    }
    n = id & 0x7F;
    far = id & 0x80;
    z = NULL;
    FOR_ZONES(q) {
        if (q->type != 6) {
            continue;
        }
        if (q->u.hole.kind != 4 && q->u.hole.kind != 5) {
            continue;
        }
        if (q->u.hole.id != n) {
            continue;
        }
        if (q->u.hole.kind == 4 && far != 0) {
            continue;
        }
        if (q->u.hole.kind == 5 && far == 0) {
            continue;
        }
        z = q;
    }
    if (z == NULL) {
        return;
    }
    func_00340310(0, z->u.hole.dir, 0, m);
    func_001913A0(v, D_006D77F0[o->unkB99], m);
    func_0018FAB0(at, D_00470090.mats[z->u.hole.model]);
    func_003404F0(o->unk38, v, at);
    o->unk38[1] = z->floor;
    *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
    o->unkAC8 = z->u.hole.dir;
    o->unk92 = z->u.hole.dir;
    o->unkACC = 200.0f;
    o->unkABB = z->u.hole.model;
    o->unkAB8 = 1;
}
#endif

/* Player o into the room by way of how (1 a door, 2 a ladder, 4 a hole, 5 a door in use), number id. */
void func_00551590(u8 how, u8 id, DrawObjFull *o) {
    switch (how) {
    case 0:
        break;
    case 1:
    case 5:
        func_00550220(how, id, o);
        break;
    case 2:
        func_005508A0(id, o);
        break;
    case 3:
        break;
    case 4:
        func_00550CF0(id, o);
        break;
    }
}

/* The same for a partner that comes into our room (func_006C6170). */
void func_006C5950(DrawObjFull *o, u8 id, u8 how);
#ifdef NON_MATCHING   /* first draft */
void func_006C5950(DrawObjFull *o, u8 id, u8 how) {
    ArriveZone *q;
    ArriveZone *z;
    f32 v[4];

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = NULL;
    FOR_ZONES(q) {
        if (q->type == 0 && q->id == id) {
            z = q;
        }
    }
    if (z == NULL) {
        return;
    }
    func_0018FAB0(o->unk38, D_00470090.mats[z->u.door.model]);
    o->unkABB = z->u.door.model;
    switch (z->u.door.state) {
    case 0:
        if (D_0048AFB0[D_00306590.unk1C][2] & (1 << z->id)) {
            o->unkACC = 168.0f;
            o->unkAB9 = D_0023A8F0[z->u.door.inType] + 0x1F;
        } else if (how == 5) {
            o->unkACC = 168.0f;
            o->unkAB9 = D_0023A8F0[z->u.door.inType] + 0x1F;
        } else {
            o->unkAB9 = D_0023A8F0[z->u.door.inType] + 1;
        }
        break;
    case 1:
        o->unkACC = 168.0f;
        o->unkAB9 = how == 5 ? 0x2F : 0x1A;
        break;
    case 2:
        break;
    case 3:
        o->unkACC = 168.0f;
        o->unkAB9 = how == 5 ? 0x30 : 0x29;
        break;
    }
    if (o->unkAB9 == 0x1A || o->unkAB9 == 0x29) {
        func_001913A0(v, D_006D7630[z->u.door.inType], D_00470090.mats[z->u.door.model]);
    } else {
        func_001913A0(v, D_006D7600[z->u.door.inType], D_00470090.mats[z->u.door.model]);
    }
    func_003404F0(o->unk38, o->unk38, v);
    STAND(o, z->u.door.dir);
}
#endif

void func_006C5C20(DrawObjFull *o, u8 id);
#ifdef NON_MATCHING   /* first draft */
void func_006C5C20(DrawObjFull *o, u8 id) {
    ArriveZone *q;
    ArriveZone *z;
    f32 v[4];
    f32 m[16];

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = NULL;
    FOR_ZONES(q) {
        if (q->type == 1 && q->id == id) {
            z = q;
        }
    }
    if (z == NULL) {
        return;
    }
    o->unkAB9 = D_006D6D70[z->u.climb.kind];
    if (z->u.climb.flag != 0xFFFF) {
        func_005403E0(z->u.climb.flag, 1);
        o->unkAB9 = 0x31;
    }
    switch (z->u.climb.kind) {
    case 0:
    case 7:
        o->unkAC8 = z->u.climb.dir;
        o->unk92 = o->unkAC8;
        *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        o->unkACC = z->u.climb.height;
        break;
    case 1:
        o->unkAC8 = z->u.climb.dir - 0x8000;
        o->unk92 = o->unkAC8;
        func_00340310(0, o->unk92, 0, m);
        func_001913A0(v, D_006D7720[o->unkB99], m);
        func_003404F0(o->unk38, z->u.climb.pos, v);
        *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
        o->unkACC = 0.0f;
        o->unkABB = z->u.climb.model;
        break;
    case 2:
    case 4:
    case 3:
    case 5:
        o->unkAC8 = z->u.climb.dir;
        o->unk92 = o->unkAC8;
        func_00340310(0, o->unk92, 0, m);
        func_001913A0(v, D_006D7780[o->unkB99], m);
        func_003404F0(o->unk38, z->u.climb.pos, v);
        *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
        o->unkACC = z->u.climb.height;
        break;
    case 6:
        o->unkAC8 = z->u.climb.dir;
        o->unk92 = o->unkAC8;
        *(Vec3 *)o->unkABC = *(Vec3 *)z->u.climb.pos;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        func_00540CC0(o, 0xB);
        return;
    }
    o->unkAB8 = 1;
}
#endif

void func_006C5FB0(DrawObjFull *o, u8 id);
#ifdef NON_MATCHING   /* first draft */
void func_006C5FB0(DrawObjFull *o, u8 id) {
    ArriveZone *q;
    ArriveZone *z;
    f32 at[4];
    f32 v[4];
    f32 m[16];
    s32 n;
    s32 far;

    if (D_0023BD88 == 0x80) {
        return;
    }
    n = id & 0x7F;
    far = id & 0x80;
    z = NULL;
    FOR_ZONES(q) {
        if (q->type != 6 || q->u.hole.id != n) {
            continue;
        }
        if ((q->u.hole.kind == 4 && far == 0) || (q->u.hole.kind == 5 && far != 0)) {
            z = q;
        }
    }
    if (z == NULL) {
        return;
    }
    func_00340310(0, z->u.hole.dir, 0, m);
    func_001913A0(v, D_006D77F0[o->unkB99], m);
    func_0018FAB0(at, D_00470090.mats[z->u.hole.model]);
    func_003404F0(o->unk38, v, at);
    o->unk38[1] = z->floor;
    *(Vec3 *)o->unkABC = *(Vec3 *)o->unk38;
    o->unkAC8 = z->u.hole.dir;
    o->unk92 = z->u.hole.dir;
    o->unkACC = 200.0f;
    o->unkABB = z->u.hole.model;
    o->unkAB8 = 1;
    if (z->u.hole.kind == 4) {
        o->unkAB9 = 0x10;
    } else {
        o->unkAB9 = 0xF;
    }
}
#endif

/* Partner o goes to room, by way of how (1, 5 a door, 2, 6 a ladder, 4 a hole) number id; seen if it's ours. */
void func_006C6170(DrawObjFull *o, u16 room, u8 id, u8 how) {
    if (D_00306590.unk1C == room) {
        switch (how) {
        case 1:
        case 5:
            func_006C5950(o, id, how);
            break;
        case 2:
            func_006C5C20(o, id);
            break;
        case 4:
            func_006C5FB0(o, id);
            break;
        case 6:
            func_006C5C20(o, id);
            break;
        }
    }
    o->unk1E2 = room;
    func_00822150(o, 1);
}

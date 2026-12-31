#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "thing.h"
#include "zone.h"
#include "room.h"
#include "effect.h"

/* GAME.BIN: small functions from all over the overlay, which only a scenario played through reaches:
   doors as enemies see them, items used up, death in a scene, the zombies' climb down. */

extern DrawObjFull D_00476DD0[4];
s32 func_001AF540(DrawObjFull *o);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_001913A0(f32 *out, const f32 *v, const Mat44 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* A door's zones as these read them. */
typedef struct DoorSide {
    s32 corner[4][2];   /* 0x00 */
    s32 y[2];           /* 0x20 */
    struct DoorSide *next; /* 0x28 */
    u8 unk2C[4];
    u8 kind;            /* 0x30 */
    u8 unk31[3];
    void *who;          /* 0x34 */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D[3];
    s32 id;             /* 0x40 */
    s32 model2;         /* 0x44: (kind 2) */
    s32 type2;          /* 0x48 */
    s32 model0;         /* 0x4C: (kind 0) */
    s32 there;          /* 0x50: (kind 2) its other side */
    s32 type0;          /* 0x54 */
    s32 dir0;           /* 0x58 */
} DoorSide;

/* (part of D_00470090) */
typedef struct {
    u8 unk0[0xB20];
    Mat44 mats[0x80];   /* 0xB20 */
    u8 unk2B20[0x4730 - 0x2B20];
} DoorMats;

#define DOOR_MATS ((DoorMats *)&D_00470090)->mats
extern f32 D_006D7600[][3];     /* per door type: where to stand */
extern f32 D_006D7660[][3];     /* the enemies' */
extern f32 D_006D76F0[][3];     /* the big ones' */

/* Where t stands to go through door n of the room (x: the side of an inner one), and its heading then: 0 when
   there's no such door. */
s32 func_005510C0(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_005510C0(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x) {
    f32 v[4];
    DoorSide *z;
    DoorSide *d = NULL;

    v[0] = v[1] = v[2] = 0.0f;  /* (the original adds what the stack holds for the other kinds) */
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = (DoorSide *)D_0023BD90;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->id == n) {
                d = z;
            } else {
                z = z->next;
                continue;
            }
        }
        if (z->kind == 2) {
            if (z->id == n && z->there == x) {
                d = z;
            } else {
                z = z->next;
                continue;
            }
        }
        z = z->next;
    }
    if (d == NULL) {
        return 0;
    }
    if (d->kind == 0) {
        func_0018FAB0(pos, &DOOR_MATS[d->model0]);
    } else {
        func_0018FAB0(pos, &DOOR_MATS[d->model2]);
    }
    switch (t->type) {
    case 1:
        if (d->kind == 0) {
            func_001913A0(v, D_006D7600[d->type0], &DOOR_MATS[d->model0]);
            *rot = (d->dir0 - 0x8000) & 0xFFFF;
        } else {
            func_001913A0(v, D_006D7600[d->type2], &DOOR_MATS[d->model2]);
            *rot = *(u16 *)&d->model0;
        }
        break;
    case 2:
        switch (t->kind) {
        case 1:
        case 0x16:
        case 0x29:
            if (d->kind == 0) {
                func_001913A0(v, D_006D7660[d->type0], &DOOR_MATS[d->model0]);
                *rot = (d->dir0 - 0x8000) & 0xFFFF;
            } else {
                func_001913A0(v, D_006D7660[d->type2], &DOOR_MATS[d->model2]);
                *rot = *(u16 *)&d->model0;
            }
            break;
        case 0x2B:
            if (d->kind == 0) {
                func_001913A0(v, D_006D76F0[d->type0], &DOOR_MATS[d->model0]);
                *rot = (d->dir0 - 0x8000) & 0xFFFF;
            } else {
                func_001913A0(v, D_006D76F0[d->type2], &DOOR_MATS[d->model2]);
                *rot = *(u16 *)&d->model0;
            }
            break;
        }
        break;
    default:
        return 0;
    }
    func_003404F0(pos, pos, v);
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00719550[];

s32 func_005510C0(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x) {
    u8 frame[0x60];
    Zone *var_a3;
    Zone *var_s0;

    s32 temp_a2;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    var_a3 = D_0023BD90;
    temp_a2 = n & 0xFF;
    var_s0 = NULL;
    while (var_a3 != NULL) {
        if (var_a3->kind == 0) {
            if (var_a3->u.id == temp_a2) {
                var_s0 = var_a3;
                goto block_7;
            }
        } else {
block_7:
            if (var_a3->kind == 2) {
                if ((var_a3->u.id == temp_a2) && (FIELD(var_a3, s32, 0x50) == (x & 0xFF))) {
                    var_s0 = var_a3;
                }
            }
        }
        var_a3 = var_a3->next;
    }
    if (var_s0 == NULL) {
        return 0;
    }
    if (var_s0->kind == 0) {
        func_0018FAB0(pos, &D_00470090.partMtx[var_s0->unk4C]);
    } else {
        func_0018FAB0(pos, &D_00470090.partMtx[var_s0->unk44]);
    }
    switch (t->type) {
    case 1:
        if (var_s0->kind == 0) {
            func_001913A0((f32 *)(frame + 0x50), D_006D7600[FIELD(var_s0, s32, 0x54)], (const Mat44 *)(D_00470090.partMtx[var_s0->unk4C].m[0]));
            *rot = (FIELD(var_s0, s32, 0x58) - 0x8000) & 0xFFFF;
        } else {
            func_001913A0((f32 *)(frame + 0x50), D_006D7600[var_s0->unk48], (const Mat44 *)(D_00470090.partMtx[var_s0->unk44].m[0]));
            *rot = (s32)(u16)FIELD(var_s0, s16, 0x4C);
        }
        func_003404F0((f32 *)pos, (const f32 *)pos, (const f32 *)((Vec3 *) (frame + 0x50)));
        return 1;
    case 2:
        switch (t->kind) {
        case 1:
        case 0x16:
        case 0x2D:
            if (var_s0->kind == 0) {
                func_001913A0((f32 *)(frame + 0x50), (const f32 *)(F2_D_00719550 + (FIELD(var_s0, s32, 0x54) * 0xC)), (const Mat44 *)(D_00470090.partMtx[var_s0->unk4C].m[0]));
                *rot = (FIELD(var_s0, s32, 0x58) - 0x8000) & 0xFFFF;
            } else {
                func_001913A0((f32 *)(frame + 0x50), (const f32 *)(F2_D_00719550 + (var_s0->unk48 * 0xC)), (const Mat44 *)(D_00470090.partMtx[var_s0->unk44].m[0]));
                *rot = (s32)(u16)FIELD(var_s0, s16, 0x4C);
            }
            break;
        case 0x29:
            if (var_s0->kind == 0) {
                func_001913A0((f32 *)(frame + 0x50), D_006D7660[FIELD(var_s0, s32, 0x54)], (const Mat44 *)(D_00470090.partMtx[var_s0->unk4C].m[0]));
                *rot = (FIELD(var_s0, s32, 0x58) - 0x8000) & 0xFFFF;
            } else {
                func_001913A0((f32 *)(frame + 0x50), D_006D7660[var_s0->unk48], (const Mat44 *)(D_00470090.partMtx[var_s0->unk44].m[0]));
                *rot = (s32)(u16)FIELD(var_s0, s16, 0x4C);
            }
            break;
        case 0x2B:
            if (var_s0->kind == 0) {
                func_001913A0((f32 *)(frame + 0x50), D_006D76F0[FIELD(var_s0, s32, 0x54)], (const Mat44 *)(D_00470090.partMtx[var_s0->unk4C].m[0]));
                *rot = (FIELD(var_s0, s32, 0x58) - 0x8000) & 0xFFFF;
            } else {
                func_001913A0((f32 *)(frame + 0x50), D_006D76F0[var_s0->unk48], (const Mat44 *)(D_00470090.partMtx[var_s0->unk44].m[0]));
                *rot = (s32)(u16)FIELD(var_s0, s16, 0x4C);
            }
            break;
        }
        func_003404F0((f32 *)pos, (const f32 *)pos, (const f32 *)((Vec3 *) (frame + 0x50)));
        return 1;
    default:
        return 0;
    }
}
#endif
#endif

/* The same for ladder n (kind 1): its place and heading are in the zone. */
s32 func_00551450(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00551450(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x) {
    DoorSide *z;
    DoorSide *d = NULL;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = (DoorSide *)D_0023BD90;
    while (z != NULL) {
        if (z->kind == 1 && z->id == n) {
            d = z;
        }
        z = z->next;
    }
    if (d == NULL) {
        return 0;
    }
    if (t->type == 2) {
        switch (t->kind) {
        case 1:
        case 0x16:
        case 0x29:
        case 0x2B:
            pos[0] = *(f32 *)&d->model0;
            pos[1] = *(f32 *)&d->there;
            pos[2] = *(f32 *)&d->type0;
            *rot = (d->dir0 - 0x8000) & 0xFFFF;
            break;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00551450(u8 n, Thing *t, f32 *pos, s32 *rot, u8 x) {
    Zone *var_a4;

    Zone *var_a5;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    var_a5 = D_0023BD90;
    var_a4 = NULL;
    while (var_a5 != NULL) {
        if (var_a5->kind != 1) {
        } else if (var_a5->u.id != (n & 0xFF)) {
        } else {
            var_a4 = var_a5;
        }
        var_a5 = var_a5->next;
    }
    if (var_a4 == NULL) {
        return 0;
    }
    if (t->type == 2) {
        if (t->kind == 0x2D || t->kind == 0x2B || t->kind == 0x29 || t->kind == 0x16 || t->kind == 1) {
            FIELD(pos, f32, 0) = (*(f32 *)&var_a4->unk4C);
            FIELD(pos, f32, 4) = (f32)FIELD(var_a4, f32, 0x50);
            FIELD(pos, f32, 8) = (f32)FIELD(var_a4, f32, 0x54);
            *rot = (FIELD(var_a4, s32, 0x58) - 0x8000) & 0xFFFF;
        }
    }
    return 1;
}
#endif
#endif

ItemInfo *func_00583DD0(ItemSlot *e);
void func_00584740(ItemSlot *e, s16 id);
void func_00585370(u8 slot, s32 player, s32 a);
s32 func_005C1430(DrawObjFull *o, u8 slot);
void func_005C15E0(DrawObjFull *p);
void func_005815C0(u8 slot);
void func_0034B330(u16 id);

/* Item slot 0 (a gun with its last ...), 1 or 0xB becomes the empty one. */
s8 func_00583720(u8 slot);
#ifdef NON_MATCHING   /* first draft */
s8 func_00583720(u8 slot) {
    ItemSlot *e = &D_003967D0[slot];

    if (e->active == 0) {
        return 0;
    }
    switch (e->unk6) {
    case 0:
        func_00584740(e, 0x1C5);
        return 1;
    case 1:
        func_00584740(e, 0x1C8);
        return 1;
    case 0xB:
        func_00584740(e, 0x1C6);
        return 1;
    }
    return 0;
}
#endif

/* One of item slot is used up: the last one leaves o's slots. */
void func_00584000(DrawObjFull *o, u16 slot);
#ifdef NON_MATCHING   /* first draft */
void func_00584000(DrawObjFull *o, u16 slot) {
    ItemSlot *e;

    if (o == NULL) {
        return;
    }
    e = &D_003967D0[slot];
    if (e->active == 0) {
        return;
    }
    if (--e->unk24 <= 0) {
        func_005C1430(o, slot);
        func_005C15E0(o);
        func_005815C0(slot);
    }
}
#endif

/* o has used a key (item): noted, and gone if it's one that works once. */
void func_00583F10(DrawObjFull *o, u16 item);
#ifdef NON_MATCHING   /* first draft */
void func_00583F10(DrawObjFull *o, u16 item) {
    ItemSlot *e;
    s32 i;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] == 0) {
            continue;
        }
        e = &D_003967D0[o->unkC84[i]];
        if (e->unk6 != item || !(func_00583DD0(e)->flags & 0x200)) {
            continue;
        }
        if (func_001AF540(o) == 1) {
            func_0034B330(e->unk6);
        }
        if (func_00583DD0(e)->flags & 0x40000) {
            func_00585370(e->index, o->kind, 0);
            func_00584000(o, e->index);
        }
        return;
    }
}
#endif

/* o has used item slot: it turns into what it leaves behind (1), if anything. */
s32 func_00584440(DrawObjFull *o, u16 slot) {
    s32 r = 0;
    ItemSlot *e;

    if (o == NULL) {
        return 0;
    }
    e = &D_003967D0[slot];
    if (e->active == 0) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        func_0034B330(e->unk6);
    }
    if (func_00583DD0(e)->flags & 0x80000) {
        func_00584740(e, *(s16 *)func_00583DD0(e)->unkA);
        r = 1;
    }
    return r;
}

/* What player's reservations (items being picked up) there were are free again. */
void func_005811E0(u8 player);
#ifdef NON_MATCHING   /* first draft */
void func_005811E0(u8 player) {
    ItemSlot *e = D_003967D0;
    s32 i;

    for (i = 0; i < 0x100; i++, e++) {
        if (e->active != 0 && e->unk2A == player + 1) {
            e->unk2A = 0;
        }
    }
}
#endif

extern u16 D_0048AFB0[][6];     /* per room: its doors' bits (aots.c) */
void func_0064C0A0(s32 row, s32 bit, s32 on, s32 col);

/* Door id of room is held shut (v) or not, for everyone. */
void func_00540E10(u8 room, u8 id, s32 v) {
    if (v != 0) {
        D_0048AFB0[room][2] |= 1 << id;
        func_0064C0A0(room, id, 1, 2);
    } else {
        D_0048AFB0[room][2] &= ~(1 << id);
        func_0064C0A0(room, id, 0, 2);
    }
}

/* The zombies' part of action 4 that lets no one stop it: its step, by act[2]. */
extern void (*D_006E5700[])(Thing *t);
extern void (*D_006E5720[])(Thing *t);

void func_00674FE0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_006E5700[t->act[2]](t);
}

void func_00675D00(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_006E5720[t->act[2]](t);
}

extern EnemySet D_0071A030[];
extern void (*D_006E5320[])(Thing *t);
extern void (*D_006E53D0[])(Thing *t);
extern void (*D_006E5600[])(Thing *t);
extern void (*D_006E5690[])(Thing *t);

/* The same of other actions: (4, 0xC) */
void func_00667160(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    D_006E5320[t->act[2]](t);
}

/* (4, 0x16) */
void func_00668E30(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    D_006E53D0[t->act[2]](t);
}

/* (out of a hiding place: its set no longer waits) */
#ifndef VERSION_F2
void func_0066F170(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A030[t->set].unk45 &= ~8;
    D_006E5600[t->act[2]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

void func_0066F170(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    D_006E5600[t->act[2]]((Thing *)t);
}
#endif

void func_00673C30(Thing *t) {
    D_006E5690[t->act[2]](t);
}

void func_0018D630(void *dst, const void *src, s32 n);
extern s32 D_0023BE0C;
extern u8 D_00489810[];

/* Takes the room's list p: how many, then 32 bytes each. */
void func_00652B30(s32 *p) {
    D_0023BE0C = *p;
    func_0018D630(D_00489810, p + 1, D_0023BE0C << 5);
}

void func_0062CA30(Thing *t);
extern void (*D_0023B018[2])(Thing *t);

/* The work of an enemy that only stands there (kind ...): by its action. */
void func_00691A70(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00691A70(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x14;
    t->unkBA5 = 0;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    D_0023B018[t->act[0] & 1](t);
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
}
#endif

/* The room's animated switches (frame.c) */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03 */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 anim;            /* 0x07 */
    u8 step;            /* 0x08 */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    u8 unkC[0x20 - 0xC];
    Mat44 mtx;          /* 0x20 */
} SwitchEntry;          /* 0x60 */

typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x44 - 0x31];
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48 */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54 */
    u8 type2;           /* 0x58 */
    u8 unk59[7];
    u8 type0;           /* 0x60 */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71 */
} SwitchZone;

extern SwitchEntry D_004747C0[0x10];
extern u8 D_0023A8F0[];
extern u8 *D_006ED840[];        /* the switch animations */
extern u8 D_006ED780[][2];
extern u8 D_00472F10[];         /* per room model, the kind of door it is */
void *func_00551820(u8 id);
void func_005A79E0(u8 k, Mat44 *m);
void func_006838D0(u8 n);
void *func_00543800(void *owner, void *fn);

/* Door n is broken in from the other side: its animation starts (as func_006838D0's from this one). */
void func_00683720(u8 n);
#ifdef NON_MATCHING   /* first draft */
void func_00683720(u8 n) {
    SwitchEntry *e = &D_004747C0[n];
    SwitchZone *z = func_00551820(n);
    u8 model;
    u8 dir;
    u8 type;
    u8 base;
    u8 *a;

    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        dir = z->dir;
        type = z->type0;
        base = D_0023A8F0[z->base0];
        break;
    case 2:
        model = z->model2;
        dir = z->dir;
        type = z->type2;
        base = D_0023A8F0[z->base2];
        break;
    }
    switch (type) {
    case 0:
        e->anim = base + (dir * 2 + 0xC);
        break;
    case 1:
        e->anim = 0x18;
        break;
    case 3:
        e->anim = 0x19;
        break;
    }
    func_005A79E0(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    e->unk9 = a[e->step] << 2;
}
#endif

/* Door bit of room gives way (another player's news). */
void func_00540C00(u8 room, u8 bit);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00540C00(u8 room, u8 bit) {
    if (bit >= 0x10) {
        return;
    }
    if (D_0048AFB0[room][4] & (1 << bit)) {
        if (room == D_00306590.unk1C) {
            D_004747C0[bit].unkB = 0;
            func_006838D0(bit);
        }
    } else if (room == D_00306590.unk1C) {
        D_004747C0[bit].unkB = 0;
        func_00683720(bit);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0048AFB8[];
extern u8 F2_D_0047972B[];
extern u8 F2_D_00479736[];

void func_00540C00(u8 room, u8 bit) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;

    s32 temp_a4;

    temp_a4 = bit & 0xFF;
    if (temp_a4 < 0x10) {
        temp_a3 = room & 0xFF;
        if (FIELD((D_0048AFB8 + (temp_a3 * 0xC)), u16, 0) & (1 << temp_a4)) {
            if (temp_a3 == D_00306590.unk1C) {
                temp_a1 = temp_a4 * 0x60;
                FIELD((F2_D_0047972B + temp_a1), s8, 0) = 0;
                FIELD((F2_D_00479736 + temp_a1), s16, 0) = 0;
                func_006838D0(bit);
            }
        } else if (temp_a3 == D_00306590.unk1C) {
            temp_a1_2 = temp_a4 * 0x60;
            FIELD((F2_D_0047972B + temp_a1_2), s8, 0) = 0;
            FIELD((F2_D_00479736 + temp_a1_2), s16, 0) = 0;
            func_00683720(bit);
        }
    }
}
#endif
#endif

/* (Nothing.) */
void func_00682800(void *p) {
}

/* A task made by func_00543800 */
typedef struct {
    u8 unk0[5];
    u8 unk5;            /* 0x05 */
    u8 model;           /* 0x06 */
    u8 unk7[0x28 - 7];
    s32 unk28;          /* 0x28 */
    s32 unk2C;
    Mat44 mtx;          /* 0x30 */
} DoorTask;

/* Door b of room a is shut for good (c) or not; in this room its model gets a task of its own. */
void func_00540CD0(u8 a, u8 b, u8 c);
#ifdef NON_MATCHING   /* first draft */
void func_00540CD0(u8 a, u8 b, u8 c) {
    SwitchZone *z;
    DoorTask *t;
    u8 model;

    if (c != 0) {
        D_0048AFB0[a][2] |= 1 << b;
    } else {
        D_0048AFB0[a][2] &= ~(1 << b);
    }
    if (a != D_00306590.unk1C) {
        return;
    }
    z = func_00551820(b);
    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        model = z->model0;
        break;
    case 2:
        model = z->model2;
        break;
    }
    t = func_00543800(NULL, func_00682800);
    if (t != NULL) {
        func_005A79E0(model, &t->mtx);
        t->model = model;
        t->unk28 = 0;
        t->unk5 = D_00472F10[model];
    }
}
#endif

void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
extern s16 D_006DC3C8[];
extern s16 D_006DC3D0[];

/* Motion m of a kind that has a matching one for the others' hands: that one is started. */
#ifndef VERSION_F2
s32 func_005A4390(DrawObjFull *o, s16 m, f32 a, f32 b) {
    switch (m) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (o->unk1F2 != (u16)D_006DC3C8[3]) {
            func_005A4880(o, a, b, D_006DC3C8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (o->unk1F2 != (u16)D_006DC3D0[3]) {
            func_005A4880(o, a, b, D_006DC3D0);
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0071DEF8[];
extern u16 F2_D_0071DEFE;
extern u16 F2_D_0071DF06;
void func_0055C520(DrawObjFull *o);

s32 func_005A4390(DrawObjFull *o, s16 m, f32 a, f32 b) {
    switch (((s16)(m))) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (o->unk1F2 != F2_D_0071DEFE) {
            func_0055C520((DrawObjFull *)o);
            func_005A4880(o, a, 2.0f * b, (s16 *) F2_D_0071DEF8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (o->unk1F2 != F2_D_0071DF06) {
            func_005A4880(o, a, b, D_006DC3C8);
        }
        return 1;
    default:
        return 0;
    }
}
#endif

/* Bones 24 and 26 of a model (what 0x820 points to) */
typedef struct {
    u8 unk0[0x74];
    f32 unk74;          /* 0x74 */
} EyeBone;
typedef struct {
    u8 unk0[0x880];
    EyeBone *a;         /* 0x880 */
    u8 unk884[4];
    EyeBone *b;         /* 0x888 */
} EyeModel;
extern f32 D_006D75A0[3];
extern f32 D_006D75D0[3];

/* o's eyes: 0 open, 1 half, 2 shut, 3 open and hidden (unkF4[1]). */
void func_005A6630(DrawObjFull *o, u8 a);
#ifdef NON_MATCHING   /* first draft */
void func_005A6630(DrawObjFull *o, u8 a) {
    f32 *y;
    EyeModel *m;

    if (o->unk54D != 0) {
        return;
    }
    y = (o->unkB98 != 0) ? D_006D75D0 : D_006D75A0;
    m = (EyeModel *)o->model;
    switch (a) {
    case 0:
        m->a->unk74 = y[0];
        o->unkF4[1] = 0;
        break;
    case 1:
        m->a->unk74 = y[2] + (y[0] - y[2]) / 2.0f;
        o->unkF4[1] = 0;
        break;
    case 2:
        m->a->unk74 = y[2];
        o->unkF4[1] = 0;
        break;
    case 3:
        m->a->unk74 = y[0];
        o->unkF4[1] = 1;
        break;
    }
    m->b->unk74 = m->a->unk74;
}
#endif

s32 func_00340940(Zone *z, s32 *xz, s32 n);
void func_005910F0(Zone *z);

/* o at pos is on top of placed thing a: its zone (kind 0x83) is set off. */
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a);
#ifdef NON_MATCHING   /* first draft */
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a) {
    Zone *z = D_0023BD90;
    s32 p[2];

    p[0] = pos[0];
    p[1] = pos[2];
    while (z != NULL) {
        if (z->kind != 0x83 || ((u8 *)&z->unk44)[0] != a || z->on == 0) {
            z = z->next;
            continue;
        }
        if (func_00340940(z, p, 4) == 0) {
            z->who = o;
            func_005910F0(z);
        }
        return;
    }
}
#endif

extern u32 D_006E6C70[];        /* per character: the most virus */

/* a percent of what o can bear of the virus, and 5. */
u32 func_006366C0(DrawObjFull *o, f32 a) {
    return (u32)(a / 100.0f * (f32)D_006E6C70[o->unkB98]) + 5;
}

s32 func_001AF4D0(void);
void func_005C4260(void);
void func_0034B7D0(s32 kind, s32 a, s32 b);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_00635920(DrawObjFull *o);
void func_0064CF50(DrawObjFull *o, u8 kind);

/* Our player dies as far as the others can tell (action 4, 7); with a 1 only they are told. */
void func_00635780(s32 a);
#ifdef NON_MATCHING   /* first draft */
void func_00635780(s32 a) {
    DrawObjFull *o;
    s16 hp;
    s32 status;
    u8 act[4];
    u8 how;

    if (func_001AF4D0() == 1) {
        o = &D_00476DD0[0];
    } else {
        o = &D_00476DD0[D_0048BF60.unk1D];
    }
    D_0048BF60.unkA7 = 1;
    func_005C4260();
    func_0034B7D0(0x26, 0, 0);
    if (a == 1) {
        hp = o->unk544;
        status = o->unkBA0;
        act[0] = o->act[0];
        act[1] = o->act[1];
        act[2] = o->act[2];
        act[3] = o->act[3];
        how = o->unk54F;
    }
    o->unkBA0 |= GAME(0x40000000, 0x10000);
    o->unk544 = 0;
    o->unkBA0 |= GAME(0x120, 0x140);
    o->unkD92 = 0;
    func_005C5A90(o, 0);
    o->unk54F = 0xA0;
    o->act[0] = 4;
    o->act[1] = 7;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    o->unkBA0 |= GAME(0x1000, 0x400000);
    func_0064CF50(o, 1);
    if (o->unkD92 != 0) {
        func_0064CF50(o, 7);
        o->unkD92 = 0;
    }
    if (a == 1) {
        o->unk544 = hp;
        o->unkBA0 = status;
        o->act[0] = act[0];
        o->act[1] = act[1];
        o->act[2] = act[2];
        o->act[3] = act[3];
        o->unk54F = how;
    }
}
#endif

s32 func_005436F0(void *p);
void func_001B7210(DrawObjFull *o, s32 se, s32 flag);
extern DrawObjFull *D_0023BE04; /* the NPCs in use */
extern s16 D_0023AAE0[];        /* the NPC models that speak now and then */

/* A task's work: NPC D_0023AAE0[0] says something every two seconds, until it's gone or busy. */
void func_005D36F0(DrawObjFull *p);
#ifdef NON_MATCHING   /* first draft */
void func_005D36F0(DrawObjFull *p) {
    DrawObjFull *n;

    switch (p->act[0]) {
    case 0:
        p->unkC = 0;
        p->unkE = 0;
        p->unk4[0] = 0;
        for (n = D_0023BE04; n != NULL; n = n->next) {
            if (n->active != 0 && n->unkBB4 == D_0023AAE0[p->unk4[0]]) {
                p->act[0]++;
                p->unk24 = (s32)n;
                return;
            }
        }
        break;
    case 1:
        n = (DrawObjFull *)p->unk24;
        if (n->active == 0 || ((s8 *)n)[0xFCF] == 7 || ((s8 *)n)[0xFCF] == 4) {
            p->act[0] = 2;
            break;
        }
        if (--p->unkC < 0) {
            p->unkC = 0x78;
            func_001B7210(n, 5, 0);     /* (the original leaves whatever a2 holds) */
        }
        break;
    case 2:
        func_005436F0(p);
        break;
    }
}
#endif

/* Door n shakes: something bangs on it (state 3: held shut; column 3 the longer motion). */
void func_006833D0(u8 n);
#ifdef NON_MATCHING   /* first draft */
void func_006833D0(u8 n) {
    SwitchEntry *e = &D_004747C0[n];
    SwitchZone *z = func_00551820(n);
    u8 model;
    u8 type;
    u8 *a;

    if (z == NULL) {
        return;
    }
    switch (z->kind) {
    case 0:
        type = z->type0;
        model = z->model0;
        break;
    case 2:
        model = z->model2;
        type = z->type2;
        break;
    }
    switch (type) {
    case 0:
        e->anim = 0x10;
        break;
    case 1:
    case 3:
        e->anim = 0x1C;
        break;
    }
    func_005A79E0(model, &e->mtx);
    e->model = model;
    e->state = 1;
    e->unk4 = 1;
    a = D_006ED840[e->anim];
    e->step = 0;
    e->unkA = a[e->step];
    e->step++;
    e->unk1 = D_006ED780[a[e->step]][0];
    if (D_0048AFB0[D_00306590.unk1C][3] & (1 << n)) {
        e->unk9 = a[e->step] * 4 + 2;
    } else {
        e->unk9 = a[e->step] * 4;
    }
}
#endif

/* A switch's animation: values at frames */
typedef struct {
    f32 v;              /* 0x0 */
    s32 frame;          /* 0x4 */
} SwitchKey;

extern SwitchKey *D_006ED8D0[];
s32 func_001918C0(f32 deg);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_0018F7C0(f32 *m);

/* Switch e's model where its animation has it on this frame: turned (0), or moved along x, y or z (1-3). */
void func_00682CC0(SwitchEntry *e, u8 *anim);
#ifdef NON_MATCHING   /* first draft */
void func_00682CC0(SwitchEntry *e, u8 *anim) {
    f32 m[16];
    f32 to[4];
    f32 v[3];
    f32 x;
    SwitchKey *k;
    Mat44 *at = &DOOR_MATS[e->model];
    f32 *o = (f32 *)&e->mtx;
    const f32 *b = (const f32 *)at;

    e->mtx = *at;
    k = D_006ED8D0[e->unk9];
    x = (k[1].v - k[0].v) * (f32)(*(s16 *)&e->unkC[0] - k[0].frame) / (f32)(k[1].frame - k[0].frame) + k[0].v;
    switch (e->unkA) {
    case 0:
        func_00340310(0, func_001918C0(x) & 0xFFFF, 0, m);
        func_0018F7C0(o);
        func_00190D50(o, m, b);
        o[12] = b[12];
        o[13] = b[13];
        o[14] = b[14];
        o[15] = b[15];
        break;
    case 1:
        v[0] = x;
        v[1] = v[2] = 0.0f;
        func_001913A0(to, v, &e->mtx);
        o[12] = b[12] + to[0];
        o[14] = b[14] + to[2];
        break;
    case 2:
        o[13] = b[13] + x;
        break;
    case 3:
        v[2] = x;
        v[0] = v[1] = 0.0f;
        func_001913A0(to, v, &e->mtx);
        o[12] = b[12] + to[0];
        o[14] = b[14] + to[2];
        break;
    }
}
#endif

s16 func_00346C50(const f32 *a, const f32 *b);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00622660(Obj250L *p);
s8 *func_005CD060(s8 a, s8 **lists);
u16 func_001ADEF0(s32 n);
extern s8 **D_006D8EB0[];       /* the rooms' ways, by scenario */

Obj250L *func_00620B70(s16 id);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00621DA0(Obj250L *p);
void func_00622BC0(Obj250L *p);
void func_00341EB0(Obj250L *p);
extern u8 D_00363950[];
extern s16 D_006F78C0[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239D20;
extern f32 D_00239E40;

static inline u16 rnd_small(void) {
    return func_001ADEF0(1);
}

/* Turns t by d, but no more than step; whether that was all of it. */
GAME_T(s32, ret_u8) func_00606430(Thing *t, s16 d, s16 step);
#ifdef NON_MATCHING   /* first draft */
GAME_T(s32, ret_u8) func_00606430(Thing *t, s16 d, s16 step) {
    if (d <= step && -step <= d) {
        t->rot[1] += d;
        return 1;
    }
    if (d > 0) {
        t->rot[1] += step;
    } else {
        t->rot[1] -= step;
    }
    return 0;
}
#endif

/* The same, towards `to`. */
s32 func_006064A0(Thing *t, const f32 *to, s16 step) {
    return func_00606430(t, func_00346C50(t->pos, to) - t->rot[1], step);
}

/* Dust about a winged one (func_005CCD60, and when it is hit): far 0 or 1, 2 three clouds. */
void func_005AD430(Thing *t, s16 far);
#ifdef NON_MATCHING   /* first draft */
void func_005AD430(Thing *t, s16 far) {
    f32 at[4];
    s32 big = far >= 2;
    Obj250L *p;
    s32 i;

    p = func_00620DB0(NULL, t->pos, 0, 0x82, big, 0x1A193, func_00622660);
    if (p != NULL) {
        p->unk23E = 0x100;
        p->unkA8 = big == 1 ? 0.5f : 1.0f;
    }
    if (far == 2) {
        at[0] = t->pos[0];
        at[2] = t->pos[2];
        for (i = 0; i < 2; i++) {
            at[1] = t->pos[1] + (f32)(rnd_small() & 0x1F);
            p = func_00620DB0(NULL, at, 0, 0x82, big, 0x1A193, func_00622660);
            if (p != NULL) {
                p->unk23E = 0x100;
                p->unkA8 = 0.5f;
            }
        }
    }
}
#endif

/* Whether door b is one of room a's. */
s32 func_005CD0B0(s8 a, s8 b);
#ifdef NON_MATCHING   /* first draft */
s32 func_005CD0B0(s8 a, s8 b) {
    s8 *p = func_005CD060(a, D_006D8EB0[D_00306590.unk1A]);

    if (p != NULL) {
        for (; *p != -1; p += 3) {
            if (p[1] == b) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* Glass breaks (the clawed one gets out of it, func_005E1B00): a cloud and eight bits of what runs out. */
void func_005AF150(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_005AF150(Thing *t) {
    f32 at[4];
    Obj250L *p;
    s32 n;

    at[0] = t->pos[0];
    at[1] = 100.0f + t->pos[1];
    at[2] = t->pos[2];
    p = func_00620DB0(NULL, at, 0xC, 0x7D, 0, 0x1A193, func_00621DA0);
    if (p != NULL) {
        p->unkC = 0;
        p->unkF0 = 80.0f;
    }
    n = 8;
    do {
        p = func_00620B70(0x7E);
        if (p != NULL) {
            func_00621600(p, 0x7E, 0);
            p->unk0 = 1;
            p->unk1 = 0;
            p->update = func_00622BC0;
            p->draw = func_00341EB0;
            p->kind = 0x24;
            p->mtx = NULL;
            p->flags = 0x8193;
            p->unk1F4 = D_00363950;
            p->unk30 = 0;
            p->pos.x = t->pos[0] + (f32)(rnd_small() & 0x3F) - 32.0f;
            p->pos.y = 120.0f + (t->pos[1] + (f32)(rnd_small() & 0x3F) - 32.0f);
            p->pos.z = t->pos[2] + (f32)(rnd_small() & 0x3F) - 32.0f;
            p->vel[1] = 3.0f + (f32)(rnd_small() & 3);
            p->vel[2] = (f32)(rnd_small() & 0x3F) / 10.0f;
            p->acc[1] = D_00239D20;
            p->unkC = (rnd_small() & 7) + 0x1E;
            p->unk12 = 3;
            p->unkF0 = D_00239E40;
        }
    } while (--n != 0 && p != NULL);
}
#endif

/* A time to wait, in game frames (one of eight). */
s16 func_00603420(u8 n);
#ifdef NON_MATCHING   /* first draft */
s16 func_00603420(u8 n) {
    s16 r = D_006F78C0[rnd_small() & 7] / D_0023BF7C;

    if (r == 0) {
        r = 1;
    }
    return r;
}
#endif

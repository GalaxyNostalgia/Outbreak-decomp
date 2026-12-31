#include "common.h"
#ifdef VERSION_F2
#include "leech.h"
#endif
#include "options.h"
#include "item.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
s32 func_001AF510(void);
void *func_0067B7A0(void *r);
#endif

/* GAME.BIN: four room data records of 0x34-byte entries (kind unknown yet), and the tables reset
   with them. */

/* A light as the records give it (scene.c's RoomLight from 0x04). */
typedef struct {
    f32 color[4];       /* 0x00 */
    f32 unk10[4];       /* 0x10 */
    f32 pos[3];         /* 0x20 */
    f32 range;          /* 0x2C */
    f32 reach;          /* 0x30 */
} LightDef;

typedef struct {
    u16 unk0;           /* 0x000: (non-zero: present) */
    u16 n;              /* 0x002 */
    u8 unk4[0x34];      /* 0x004 */
    u8 unk38[0x38];     /* 0x038 */
    LightDef entries[32]; /* 0x070 */
    u32 lit;            /* 0x6F0: the entries made lights */
} RoomSet;              /* 0x6F4 */

typedef struct {
    s32 unk0;
    s32 n;              /* 0x04 */
    u8 unk8[0x34];      /* 0x08 */
    u8 unk3C[0x38];     /* 0x3C */
    u8 entries[1][0x34]; /* 0x74 */
} RoomSetDef;

typedef struct {
    s32 version;        /* 0x0: 4 */
    s32 n;              /* 0x4 */
    s32 offs[1];        /* 0x8 */
} RoomSetFile;

extern RoomSet D_003AD380[4];
extern s32 D_0023BF58;
extern s32 D_0023BF5C;
extern u8 D_0023BF60;
extern u8 D_0023BF64;
extern s8 D_003062BD[];
extern s8 D_003062BE[];
extern u8 D_00306290[];
extern u8 D_0030629C[];
extern u8 D_003062A4[];
extern u8 D_003062B0[];
extern s32 D_007122A0[32];
extern void *D_00712320[32];   /* the lights made from the entries */
extern u8 D_007123A0[];
extern u8 D_007131A0[];
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);

/* Resets the tables that go with them. */
#ifndef VERSION_F2
void func_0067FA80(void) {
    s32 i;

    D_003062BE[0] = -1;
    D_0023BF5C = 0;
    memset(D_00712320, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_0023BF64 = 0;
    memset(D_007123A0, 0, 0xE00);
    D_003062BD[0] = -1;
    D_0023BF60 = 0;
    memset(D_00306290, 0, 8);
    memset(D_0030629C, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    for (i = 31; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_0023BF58 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s8 F2_D_003134E4[];
extern u8 F2_D_003134E5;
extern u8 F2_D_003134E6;
extern u8 F2_D_003134E7;
extern s8 F2_D_003134E8[];
extern u8 F2_D_003134E9;
extern u8 F2_D_003134EA;
extern u8 F2_D_003134EB;

void func_0067FA80(void) {
    s32 *temp_v1;

    s32 var_a1;

    *D_003062BE = -1;
    D_0023BF5C = 0;
    memset(D_00712320, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_0023BF64 = 0;
    memset(D_007123A0, 0, 0xE00);
    *D_003062BD = -1;
    D_0023BF60 = 0;
    memset(D_00306290, 0, 8);
    memset(D_0030629C, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    var_a1 = 0x1F;
    do {
        temp_v1 = &D_007122A0[var_a1];
        var_a1 -= 1;
        *temp_v1 = 0;
    } while (var_a1 >= 0);
    F2_D_003134E7 = -1;
    D_0023BF58 = 0;
    F2_D_003134E6 = -1;
    F2_D_003134E5 = -1;
    *F2_D_003134E4 = -1;
    F2_D_003134EB = 0;
    F2_D_003134EA = 0;
    F2_D_003134E9 = 0;
    *F2_D_003134E8 = 0;
}
#endif

/* Copies the records in f (version 4 only). */
#ifndef VERSION_F2
void func_0067FB70(RoomSetFile *f) {
    s32 i;
    s32 j;
    s32 n;
    s32 *off;
    RoomSetDef *d;
    RoomSet *s;

    s = D_003AD380;
    memset(s, 0, sizeof(D_003AD380));
    n = f->n;
    off = f->offs;
    if (f->version == 4) {
        for (i = 0; i < n; i++, s++, off++) {
            d = (RoomSetDef *)((u8 *)f + *off);
            s->unk0 = d->unk0;
            s->n = d->n;
            memcpy(s->unk4, d->unk8, 0x34);
            memcpy(s->unk38, d->unk3C, 0x38);
            for (j = 0; j < s->n; j++) {
                memcpy(&s->entries[j], d->entries[j], 0x34);
            }
        }
        func_0067FA80();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067FB70(RoomSetFile *f) {
    s32 *var_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_s4;
    s32 var_s5;
    u8 *var_s0;

    u8 *temp_s1;

    var_s0 = (u8 *)D_003AD380;
    memset(D_003AD380, 0, 0x1A20);
    temp_s3 = FIELD(f, s32, 4);
    var_s2 = (s32 *)((u8 *)(u8 *)f + 8);
    if (FIELD(f, s32, 0) == 4) {
        var_s5 = 0;
        while (var_s5 < temp_s3) {
            var_s4 = 0;
            temp_s1 = (u8 *)f + *var_s2;
            FIELD(var_s0, s16, 0) = (s16)FIELD(temp_s1, s32, 0);
            FIELD(var_s0, u16, 2) = (u16)FIELD(temp_s1, s32, 4);
            while (var_s4 < (s32)FIELD(var_s0, u16, 2)) {
                temp_v0 = var_s4 * 0x34;
                memcpy(var_s0 + temp_v0 + 4, (u8 *)temp_s1 + temp_v0 + 0x74, 0x34);
                var_s4 += 1;
            }
            var_s5 += 1;
            var_s0 += 0x688;
            var_s2 = (s32 *)((u8 *)var_s2 + 4);
        }
        func_0067FA80();
    }
}
#endif

/* Picks record n (when it's there). */
void func_0067FC90(u8 n) {
    if (n < 4 && D_003AD380[n].unk0 != 0) {
        D_003062BE[0] = n;
    }
}

void func_0067FE20(u8 i);
void *func_00680D00(void *def, u8 group, u8 kind);
s32 func_00680CA0(void *l);

/* Makes entry i of the picked record a light (the second set, kind 1). */
void func_0067FCD0(u8 i);
#ifdef NON_MATCHING   /* the original's early return jumps to ld ra with the index masked in its delay slot */
void func_0067FCD0(u8 i) {
    RoomSet *s = &D_003AD380[D_003062BE[0]];
    LightDef l;

    if (D_003062BE[0] < 0) {
        return;
    }
    if (s->unk0 == 0) {
        return;
    }
    if (s->entries[i].range <= 0.0f) {
        return;
    }
    func_0067FE20(i);
    memcpy(l.color, s->entries[i].color, 0x10);
    memcpy(l.unk10, s->entries[i].unk10, 0x10);
    memcpy(l.pos, s->entries[i].pos, 0xC);
    l.range = s->entries[i].range;
    l.reach = s->entries[i].reach;
    D_00712320[i] = func_00680D00(&l, 0, 1);
    s->lit |= 1 << i;
}
#endif

/* Takes entry i's light away again. */
void func_0067FE20(u8 i) {
    RoomSet *s = &D_003AD380[D_003062BE[0]];

    if (D_00712320[i] != NULL) {
        func_00680CA0(D_00712320[i]);
    }
    s->lit &= ~(1 << i);
}

/* Another room data block (kind unknown yet): a position, two 0x480-byte tables and eight
   switchable entries. */
typedef struct {
    f32 pos[3];         /* 0x000 */
    s32 unkC;           /* 0x00C */
    s32 unk10;          /* 0x010 */
    u8 a[0x480];        /* 0x014 */
    u8 b[0x480];        /* 0x494 */
    u32 flags[8];       /* 0x914: bit 0 on, bits 16-22 and 24-30 */
} RoomExtraDef;

typedef struct {
    f32 pos[3];         /* 0x000 */
    s16 unkC;           /* 0x00C */
    s16 unkE;           /* 0x00E */
    u8 a[0x480];        /* 0x010 */
    u8 b[0x480];        /* 0x490 */
    struct {
        u8 on;
        u8 x;
        u8 y;
        s8 unk3;
    } e[8];             /* 0x910 */
} RoomExtra;

/* Something placed in a room that takes up cells of its grid. */
typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 kind;           /* 0x04: D_00716000 entry */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14: its turn (& 3) */
    u8 unk16[2];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 sides;           /* 0x1A: which sides it is reached from (by turn) */
    s8 on;              /* 0x1B: how many stand on it (at most its kind's unk1) */
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed (1 +y, 2 +x, 4 -y, 8 -x) */
    u8 unk1E;
    s8 w;               /* 0x1F */
    s8 d;               /* 0x20: (own size) its height */
    s8 h;               /* 0x21 */
    u8 unk22[2];
    s32 flags;          /* 0x24: 1 placed, 4 own size (w, h) */
    ItemObj *obj;       /* 0x28: its thing */
    s32 unk2C;          /* 0x2C: its area (an Aot) */
    s32 unk30;          /* 0x30: its side areas */
    s32 unk34;
    s32 unk38;          /* 0x38: the area on top of it */
} RoomExtraSlot;        /* 0x3C */

typedef struct {
    s8 shape;
    s8 unk1;            /* 0x1: (> 0) it has side areas (func_0067BA30) */
    s8 unk2;            /* 0x2: (> 0) it has an area of its own */
    u8 unk3[5];
} PlaceKind;

typedef struct {
    s8 rect[4][4];      /* per turn: x0, y0, x1, y1 */
    u8 unk10;
    s8 height;          /* 0x11: in cells (50 units) */
    u8 unk12[2];
} PlaceShape;           /* 0x14 */

extern PlaceKind D_00716000[];
extern PlaceShape D_006EF480[];
extern u32 D_00711080[96][3];   /* the room grid's taken cells */

extern s8 D_0023BF54;
extern u8 D_0023BF50;
extern RoomExtraSlot D_00395720[32];
extern RoomExtra D_00395EA0;
void func_0067C6E0(void);

/* With D_0023BF54: when a slot is for this room, takes d (and sets D_0023BF50). */
void func_0067B550(RoomExtraDef *d);
#ifdef NON_MATCHING   /* loop registers; the flags address is kept */
#ifndef VERSION_F2
void func_0067B550(RoomExtraDef *d) {
    s32 i;
    RoomExtraSlot *s;
    s32 j;
    u16 room;

    if (D_0023BF54 != 0) {
        room = D_00306590.unk1C;
        for (i = 0, s = D_00395720; i < 32; i++, s++) {
            if (s->used != 0 && s->room == room) {
                *(Vec3 *)D_00395EA0.pos = *(Vec3 *)d->pos;
                D_00395EA0.unkC = d->unkC;
                D_00395EA0.unkE = d->unk10;
                memcpy(D_00395EA0.a, d->a, sizeof(d->a));
                memcpy(D_00395EA0.b, d->b, sizeof(d->b));
                for (j = 0; j < 8; j++) {
                    if (d->flags[j] & 1) {
                        D_00395EA0.e[j].on = 1;
                        D_00395EA0.e[j].x = (d->flags[j] >> 16) & 0x7F;
                        D_00395EA0.e[j].y = (d->flags[j] >> 24) & 0x7F;
                    }
                    D_00395EA0.e[j].unk3 = -1;
                }
                D_0023BF50 = 1;
                break;
            }
        }
        func_0067C6E0();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern u8 D_00395EB0[];
extern u8 D_00396330[];

void func_0067B550(RoomExtraDef *d) {
    s32 temp_a3;
    s32 var_a1;
    s32 var_a5;

    u8 (*var_a0)[0x40];
    u8 *temp_a2;
    u8 *temp_a4;
    u8 *var_v0;

    if (D_0023BF54 != 0) {
        var_a0 = (void *)D_00395720;
        var_a1 = 0;
loop_10:
        if (var_a1 < 0x10) {
            if (((s8)var_a0[0][0] != 0) && (var_a0[0][1] == D_00306590.unk1C)) {
                FIELD((u8 *)&D_00395EA0, f32, 0) = (f32)FIELD(d, f32, 0);
                FIELD((u8 *)&D_00395EA0, f32, 4) = (f32)FIELD(d, f32, 4);
                FIELD((u8 *)&D_00395EA0, f32, 8) = (f32)FIELD(d, f32, 8);
                *D_00395EAC = (s16)FIELD(d, s32, 0xC);
                *D_00395EAE = (s16)FIELD(d, s32, 0x10);
                memcpy(D_00395EB0, (u8 *)(u8 *)d + 0x14, 0x480);
                memcpy(D_00396330, (u8 *)(u8 *)d + 0x494, 0x480);
                var_a5 = 0;
                do {
                    temp_a3 = var_a5 * 4;
                    temp_a2 = (u8 *)(u8 *)d + temp_a3;
                    var_v0 = (u8 *)&D_00395EA0 + temp_a3;
                    if (FIELD(temp_a2, u32, 0x914) & 1) {
                        temp_a4 = (u8 *)&D_00395EA0 + temp_a3;
                        FIELD(temp_a4, s8, 0x910) = 1;
                        FIELD(temp_a4, s8, 0x911) = (s8)(((u32)FIELD(temp_a2, u32, 0x914) >> 0x10) & 0x7F);
                        FIELD(temp_a4, s8, 0x912) = (s8)(((u32)FIELD(temp_a2, u32, 0x914) >> 0x18) & 0x7F);
                        var_v0 = (u8 *)&D_00395EA0 + temp_a3;
                    }
                    var_a5 += 1;
                    FIELD(var_v0, s8, 0x913) = -1;
                } while (var_a5 < 8);
                D_0023BF50 = 1;
            } else {
                var_a1 += 1;
                var_a0 += 1;
                goto loop_10;
            }
        }
        func_0067C6E0();
    }
}
#endif
#endif

/* The cells (x0, y0, x1, y1) slot s takes for its turn. (Static: its callers keep values in
   a/t registers across it, which only a static callee gives. doors.c's callers, from the same
   original file, use their own copy.) */
static s8 *func_0067B020(RoomExtraSlot *s) {
    return D_006EF480[D_00716000[s->kind].shape].rect[s->dir & 3];
}

typedef struct {
    f32 v[3];
} SlotVec3;

/* Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on
   what it takes up. */
#ifndef VERSION_F2
void func_0067B070(f32 *out, RoomExtraSlot *s) {
    s8 *r;

    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(SlotVec3 *)out = *(SlotVec3 *)D_00395EA0.pos;
    out[0] += 50.0f * s->x;
    out[2] += 50.0f * s->y;
    if (s->flags & 4) {
        out[0] += 0.5f * (50.0f * s->w);
        out[2] += 0.5f * (50.0f * s->h);
    } else {
        r = func_0067B020(s);
        out[0] += 0.5f * (50.0f * (r[0] + r[2]));
        out[2] += 0.5f * (50.0f * (r[1] + r[3]));
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067B070(f32 *out, RoomExtraSlot *s) {
    if (s != NULL) {
        if (FIELD(s, s8, 0) == 0) {
            return;
        }
        if (out != NULL) {
            FIELD(out, f32, 0) = FIELD((u8 *)&D_00395EA0, f32, 0);
            FIELD(out, f32, 4) = (f32)FIELD((u8 *)&D_00395EA0, f32, 4);
            FIELD(out, f32, 8) = (f32)FIELD((u8 *)&D_00395EA0, f32, 8);
            FIELD(out, f32, 0) += 50.0f * (f32)FIELD(s, s8, 0x16);
            FIELD(out, f32, 8) = (f32)(FIELD(out, f32, 8) + (50.0f * (f32)FIELD(s, s8, 0x17)));
            FIELD(out, f32, 0) += 0.5f * (50.0f * (f32)FIELD(s, s8, 0x1D));
            FIELD(out, f32, 8) = (f32)(FIELD(out, f32, 8) + (0.5f * (50.0f * (f32)FIELD(s, s8, 0x1F))));
        }
    }
}
#endif

f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);

typedef struct {
    f32 v[4][2];
} SlotDirs;

extern SlotDirs D_006E5800;     /* the corners' directions */
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00191410(f32 *v, const f32 *m);

/* Slot s's own area: its size (w x h cells) turned by its heading, 10 units larger. */
void func_0067B890(RoomExtraSlot *s, s32 (*out)[2]);
#ifdef NON_MATCHING   /* element addresses (&c[2], &v[1], &v[2]) kept in s registers */
void func_0067B890(RoomExtraSlot *s, s32 (*out)[2]) {
    SlotDirs dirs = D_006E5800;
    f32 m[16];
    f32 c[3];
    f32 v[3];
    f32 w;
    f32 d;
    s32 i;

    if (s == NULL || s->used == 0) {
        return;
    }
    w = 50.0f * s->w;
    d = 50.0f * s->h;
    func_0067B070(c, s);
    for (i = 0; i < 4; i++) {
        func_00340310(0, s->dir << 14, 0, m);
        v[0] = w * dirs.v[i][0];
        v[1] = 0.0f;
        v[2] = d * dirs.v[i][1];
        func_00191410(v, m);
        out[i][0] = c[0] + v[0] + 10.0f * dirs.v[i][0];
        out[i][1] = c[2] + v[2] + 10.0f * dirs.v[i][1];
    }
}
#endif

/* Puts slot s (and its thing) where it stands. */
#ifndef VERSION_F2
void func_0067AF70(RoomExtraSlot *s) {
    f32 p[3];

    if (s == NULL || s->used == 0) {
        return;
    }
    func_0067B070(p, s);
    *(SlotVec3 *)s->pos = *(SlotVec3 *)p;
    if (s->obj != NULL) {
        *(SlotVec3 *)s->obj->pos = *(SlotVec3 *)p;
        func_005E5B80(s->pos, s->obj->unk241, 0xFF);
    }
    if (s->unk2C != 0) {
        func_0067B890(s, (s32 (*)[2])s->unk2C);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067BDD0(RoomExtraSlot *s);

void func_0067AF70(RoomExtraSlot *s) {
    u8 frame[0x30];

    u8 *temp_v1;

    if (s != NULL) {
        if (FIELD(s, s8, 0) == 0) {
            return;
        }
        func_0067B070((f32 *)(frame + 0x20), s);
        FIELD(s, f32, 8) = (f32)FIELD((frame + 0x20), f32, 0);
        FIELD(s, f32, 0xC) = (f32)FIELD((frame + 0x20), f32, 4);
        FIELD(s, f32, 0x10) = (f32)FIELD((frame + 0x20), f32, 8);
        temp_v1 = FIELD(s, u8 *, 0x2C);
        if (temp_v1 != NULL) {
            FIELD(temp_v1, f32, 0x200) = (f32)FIELD((frame + 0x20), f32, 0);
            FIELD(temp_v1, f32, 0x204) = (f32)FIELD((frame + 0x20), f32, 4);
            FIELD(temp_v1, f32, 0x208) = (f32)FIELD((frame + 0x20), f32, 8);
            func_005E5B80((const f32 *)((u8 *)(u8 *)s + 8), FIELD(s, u8 *, 0x2C) + 0x241, 0xFF);
        }
        func_0067BDD0(s);
    }
}
#endif

void func_00590CC0(s32 h);
s32 func_00595D90(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
s32 func_00595E60(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side);
s32 func_00595F30(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
void func_0067BA30(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]);
void func_0067BC50(RoomExtraSlot *s, s32 (*c)[2]);

/* (Re)makes slot s's areas: its own, its sides and its top, by its kind. */
#ifndef VERSION_F2
void func_0067BDD0(RoomExtraSlot *s) {
    s32 c[4][2];
    s32 b[4][2];
    s32 y;
    s32 top;
    s8 shape;

    if (s == NULL || s->obj == NULL) {
        return;
    }
    shape = D_00716000[s->kind].shape;
    if (shape == 7) {
        return;
    }
    y = s->obj->pos[1];
    top = y + D_006EF480[shape].height * 50 - 1;
    if (D_00716000[s->kind].unk2 > 0 && (s->sides & 0xF)) {
        func_0067B890(s, c);
        if (s->unk2C != 0) {
            func_00590CC0(s->unk2C);
        }
        s->unk2C = func_00595D90(s->obj, c, y, top);
    }
    if (D_00716000[s->kind].unk1 > 0) {
        func_0067BA30(s, c, b);
        if (s->unk30 != 0) {
            func_00590CC0(s->unk30);
        }
        if (s->unk34 != 0) {
            func_00590CC0(s->unk34);
        }
        s->unk30 = func_00595E60(s->obj, c, y, top, 0);
        s->unk34 = func_00595E60(s->obj, b, y, top, 1);
        func_0067BC50(s, c);
        if (s->unk38 != 0) {
            func_00590CC0(s->unk38);
        }
        s->unk38 = func_00595F30(s->obj, c, top, top + 50);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067BDD0(RoomExtraSlot *o) {
    u8 frame[0x80];
    s32 temp_s0;
    s32 temp_s1;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;

    u8 *temp_v1;

    if (o != NULL) {
        temp_v1 = FIELD(o, u8 *, 0x2C);
        if (temp_v1 == NULL) {
            return;
        }
        temp_s1 = (s32)FIELD(temp_v1, f32, 0x204);
        temp_s0 = (temp_s1 + (FIELD(o, s8, 0x1E) * 0x32)) - 1;
        if ((FIELD(o, s8, 0x25) > 0) && (FIELD(o, u8, 0x18) & 0xF)) {
            func_0067B890(o, (void *)((s32) (frame + 0x60)));
            temp_a0 = FIELD(o, u8 *, 0x30);
            if (temp_a0 != NULL) {
                func_00590CC0((s32)temp_a0);
            }
            FIELD(o, u8 *, 0x30) = (u8 *)(func_00595D90((ItemObj *)FIELD(o, u8 *, 0x2C), (void *)(frame + 0x60), temp_s1, temp_s0));
        }
        if (FIELD(o, s8, 0x24) > 0) {
            func_0067BA30(o, (void *)((s32) (frame + 0x60)), (void *)((s32) (frame + 0x40)));
            temp_a0_2 = FIELD(o, u8 *, 0x34);
            if (temp_a0_2 != NULL) {
                func_00590CC0((s32)temp_a0_2);
            }
            temp_a0_3 = FIELD(o, u8 *, 0x38);
            if (temp_a0_3 != NULL) {
                func_00590CC0((s32)temp_a0_3);
            }
            FIELD(o, u8 *, 0x34) = (u8 *)(func_00595E60((ItemObj *)FIELD(o, u8 *, 0x2C), (void *)(frame + 0x60), temp_s1, temp_s0, 0));
            FIELD(o, u8 *, 0x38) = (u8 *)(func_00595E60((ItemObj *)FIELD(o, u8 *, 0x2C), (void *)(frame + 0x40), temp_s1, temp_s0, 1));
            func_0067BC50(o, (void *)((s32) (frame + 0x60)));
            temp_a0_4 = FIELD(o, u8 *, 0x3C);
            if (temp_a0_4 != NULL) {
                func_00590CC0((s32)temp_a0_4);
            }
            FIELD(o, u8 *, 0x3C) = (u8 *)(func_00595F30((ItemObj *)FIELD(o, u8 *, 0x2C), (void *)(frame + 0x60), temp_s0, temp_s0 + 0x32));
        }
    }
}
#endif

typedef struct {
    f32 v[4][3];
} SlotNormals;

typedef struct {
    s8 v[8][3];
} SlotTris;

extern SlotNormals D_006E58C0;  /* the sides' normals */
extern SlotTris D_006E58F0;     /* the sides' triangles (corner numbers) */
extern SlotNormals D_006E5910;  /* the sides' outward directions */
void *memset(void *p, s32 c, u32 n);
void func_003405D0(f32 s, f32 *out, const f32 *v);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void func_005E84F0(f32 *a, f32 *b, f32 *c, f32 *n);

/* Slot s's box (its cells, at least 300 units high unless it has side areas) as collision
   walls; a side with something within 90 units in front of it is pushed out by that much. */
void func_0067CB00(RoomExtraSlot *s);
#ifdef NON_MATCHING   /* first draft: stack layout, &c[1]/&c[2] kept in s registers */
#ifndef VERSION_F2
void func_0067CB00(RoomExtraSlot *s) {
    SlotNormals nrm = D_006E58C0;
    SlotTris tris = D_006E58F0;
    SlotNormals dirs = D_006E5910;
    f32 offs[8][3];
    f32 box[8][3];
    f32 dir[3];
    f32 to[3];
    f32 c[3];
    s32 hit;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s8 *r;
    s32 i;

    if (s->flags & 4) {
        x0 = D_00395EA0.pos[0] + 50.0f * s->x;
        x1 = D_00395EA0.pos[0] + 50.0f * (s->x + s->w);
        y0 = D_00395EA0.pos[1];
        y1 = D_00395EA0.pos[1] + 50.0f * s->d;
        z0 = D_00395EA0.pos[2] + 50.0f * s->y;
        z1 = D_00395EA0.pos[2] + 50.0f * (s->y + s->h);
    } else {
        r = func_0067B020(s);
        x0 = D_00395EA0.pos[0] + 50.0f * (s->x + r[0]);
        x1 = D_00395EA0.pos[0] + 50.0f * (s->x + r[2]);
        y0 = D_00395EA0.pos[1];
        y1 = D_00395EA0.pos[1] + 50.0f * D_006EF480[D_00716000[s->kind].shape].height;
        z0 = D_00395EA0.pos[2] + 50.0f * (s->y + r[1]);
        z1 = D_00395EA0.pos[2] + 50.0f * (s->y + r[3]);
    }
    if (D_00716000[s->kind].unk1 <= 0 && y1 - y0 < 300.0f) {
        y1 = 300.0f + y0;
    }
    box[0][0] = x0;
    box[0][1] = y1;
    box[0][2] = z0;
    box[1][0] = x0;
    box[1][1] = y0;
    box[1][2] = z0;
    box[2][0] = x0;
    box[2][1] = y1;
    box[2][2] = z1;
    box[3][0] = x0;
    box[3][1] = y0;
    box[3][2] = z1;
    box[4][0] = x1;
    box[4][1] = y1;
    box[4][2] = z1;
    box[5][0] = x1;
    box[5][1] = y0;
    box[5][2] = z1;
    box[6][0] = x1;
    box[6][1] = y1;
    box[6][2] = z0;
    box[7][0] = x1;
    box[7][1] = y0;
    box[7][2] = z0;
    memset(offs, 0, sizeof(offs));
    for (i = 0; i < 8; i += 2) {
        c[0] = (box[(i + 3) & 7][0] + (box[(i + 2) & 7][0] + (box[i][0] + box[i + 1][0]))) / 4.0f;
        c[1] = (box[(i + 3) & 7][1] + (box[(i + 2) & 7][1] + (box[i][1] + box[i + 1][1]))) / 4.0f;
        c[2] = (box[(i + 3) & 7][2] + (box[(i + 2) & 7][2] + (box[i][2] + box[i + 1][2]))) / 4.0f;
        func_003405D0(90.0f, dir, dirs.v[i / 2]);
        func_003404F0(to, c, dir);
        if (func_00549860(c, to, 0x4FFFF, 0, &hit)) {
            func_003404F0(offs[i], offs[i], dir);
            func_003404F0(offs[i + 1], offs[i + 1], dir);
            func_003404F0(offs[(i + 2) & 7], offs[(i + 2) & 7], dir);
            func_003404F0(offs[(i + 3) & 7], offs[(i + 3) & 7], dir);
        }
    }
    for (i = 0; i < 8; i++) {
        func_003404F0(box[i], box[i], offs[i]);
    }
    for (i = 0; i < 8; i++) {
        func_005E84F0(box[tris.v[i][0]], box[tris.v[i][1]], box[tris.v[i][2]], nrm.v[i / 2]);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00395EA4;
extern f32 D_00395EA8;
extern f32 F2_D_00249E18;
extern u8 F2_D_00726F10[];
extern u8 F2_D_00726F40[];
extern u8 F2_D_00726F60[];
s32 F2_func_005F54D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4);

void func_0067CB00(RoomExtraSlot *s) {
    u8 frame[0x230];
    Vec3 v;
    Vec3 *temp_a0_10;
    Vec3 *temp_a0_2;
    Vec3 *temp_a0_3;
    Vec3 *temp_a0_4;
    Vec3 *temp_a0_5;
    Vec3 *temp_a0_6;
    Vec3 *temp_a0_7;
    Vec3 *temp_a0_8;
    Vec3 *temp_a0_9;
    f32 *temp_s6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    u128 *var_a0;
    u128 *var_a0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s8 temp_a5;
    s8 temp_v1;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v1_2;
    u8 *temp_v1_3;

    u8 *temp_v1_4;

    var_a1 = F2_D_00726F10;
    var_v1 = 3;
    var_a0 = (u128 *)(frame + 0x100);
    do {
        var_v1 -= 1;
        *var_a0 = FIELD(var_a1, u128, 0);
        var_a1 += 0x10;
        var_a0 = (u128 *)((u8 *)var_a0 + 0x10);
    } while (var_v1 > 0);
    var_a1_2 = F2_D_00726F60;
    var_a0_2 = (u128 *)(frame + 0xB0);
    var_v1_2 = 3;
    FIELD((frame + 0xE0), u128, 0) = (u128)FIELD(F2_D_00726F40, u128, 0);
    FIELD((frame + 0xE0), s64, 0x10) = (s64)FIELD(F2_D_00726F40, s64, 0x10);
    do {
        var_v1_2 -= 1;
        *var_a0_2 = FIELD(var_a1_2, u128, 0);
        var_a1_2 += 0x10;
        var_a0_2 = (u128 *)((u8 *)var_a0_2 + 0x10);
    } while (var_v1_2 > 0);
    FIELD(frame, f32, 0x22C) = F2_D_00249E18;
    temp_a5 = FIELD(s, s8, 0x16);
    temp_v1 = FIELD(s, s8, 0x17);
    temp_f20 = D_00395EA4 + (50.0f * (f32)FIELD(s, s8, 0x1E));
    temp_f2 = FIELD((u8 *)&D_00395EA0, f32, 0) + (50.0f * (f32)(temp_a5 + FIELD(s, s8, 0x1D)));
    FIELD(frame, f32, 0x1E4) = temp_f2;
    FIELD(frame, f32, 0x1D8) = temp_f2;
    FIELD(frame, f32, 0x1CC) = temp_f2;
    FIELD(frame, f32, 0x1C0) = temp_f2;
    temp_f2_2 = D_00395EA8 + (50.0f * (f32)(temp_v1 + FIELD(s, s8, 0x1F)));
    temp_f1 = FIELD((u8 *)&D_00395EA0, f32, 0) + (50.0f * (f32)temp_a5);
    temp_f21 = D_00395EA4 - 50.0f;
    FIELD(frame, f32, 0x1B4) = temp_f1;
    FIELD(frame, f32, 0x1A8) = temp_f1;
    FIELD(frame, f32, 0x19C) = temp_f1;
    FIELD(frame, f32, 0x190) = temp_f1;
    FIELD(frame, f32, 0x1E8) = temp_f21;
    FIELD(frame, f32, 0x1D0) = temp_f21;
    FIELD(frame, f32, 0x1B8) = temp_f21;
    FIELD(frame, f32, 0x1A0) = temp_f21;
    FIELD(frame, f32, 0x1DC) = temp_f20;
    FIELD(frame, f32, 0x1C4) = temp_f20;
    FIELD(frame, f32, 0x1AC) = temp_f20;
    FIELD(frame, f32, 0x194) = temp_f20;
    temp_f0 = D_00395EA8 + (50.0f * (f32)temp_v1);
    FIELD(frame, f32, 0x1BC) = temp_f2_2;
    FIELD(frame, f32, 0x1B0) = temp_f2_2;
    FIELD(frame, f32, 0x1D4) = temp_f2_2;
    FIELD(frame, f32, 0x1C8) = temp_f2_2;
    FIELD(frame, f32, 0x1EC) = temp_f0;
    FIELD(frame, f32, 0x1E0) = temp_f0;
    FIELD(frame, f32, 0x1A4) = temp_f0;
    FIELD(frame, f32, 0x198) = temp_f0;
    memset((frame + 0x130), 0, 0x60);
    FIELD(s, u8, 0x2B) = 0;
    var_s5 = 0;
    var_v1_3 = 2;
    do {
        temp_s3 = var_s5 * 0xC;
        temp_s2 = (var_v1_3 & 7) * 0xC;
        temp_v1_2 = (u8 *)(temp_s3 + (s32)frame);
        temp_v0 = (u8 *)(temp_s2 + (s32)frame);
        temp_a1 = (u8 *)temp_v1_2 + 0x190;
        temp_a0 = (u8 *)temp_v0 + 0x190;
        temp_s1 = ((var_s5 + 3) & 7) * 0xC;
        var_s4 = var_s5 >> 1;
        temp_v1_3 = (u8 *)(temp_s1 + (s32)frame);
        temp_v1_4 = (u8 *)temp_v1_3 + 0x190;
        v.x = (FIELD(temp_v1_3, f32, 0x190) + (FIELD(temp_v0, f32, 0x190) + (FIELD(temp_v1_2, f32, 0x190) + FIELD(temp_a1, f32, 0xC)))) / 4.0f;
        v.y = (FIELD(temp_v1_4, f32, 4) + (FIELD(temp_a0, f32, 4) + (FIELD(temp_a1, f32, 4) + FIELD(temp_a1, f32, 0x10)))) / 4.0f;
        v.z = (FIELD(temp_v1_4, f32, 8) + (FIELD(temp_a0, f32, 8) + (FIELD(temp_a1, f32, 8) + FIELD(temp_a1, f32, 0x14)))) / 4.0f;
        if (var_s5 < 0) {
            var_s4 = (s32)(var_s5 + 1) >> 1;
        }
        temp_s6 = (f32 *)((var_s4 * 0xC) + (s32)frame + 0xB0);
        func_003405D0(90.0f, (f32 *)(frame + 0x1F8), temp_s6);
        func_003404F0((f32 *)(frame + 0x208), (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) (frame + 0x1F8)));
        if (func_00549860(&v.x, (f32 *)(frame + 0x208), 0x5FFFF, 0, (s32 *)(frame + 0x228)) != 0) {
            temp_a0_2 = (Vec3 *)(temp_s3 + (s32)frame + 0x130);
            func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) (frame + 0x1F8)));
            temp_a0_3 = (Vec3 *)(((var_s5 + 1) * 0xC) + (s32)frame + 0x130);
            func_003404F0((f32 *)temp_a0_3, (const f32 *)temp_a0_3, (const f32 *)((Vec3 *) (frame + 0x1F8)));
            temp_a0_4 = (Vec3 *)(temp_s2 + (s32)frame + 0x130);
            func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) (frame + 0x1F8)));
            temp_a0_5 = (Vec3 *)(temp_s1 + (s32)frame + 0x130);
            func_003404F0((f32 *)temp_a0_5, (const f32 *)temp_a0_5, (const f32 *)((Vec3 *) (frame + 0x1F8)));
            FIELD(s, u8, 0x2B) = (u8)(FIELD(s, u8, 0x2B) | FIELD((var_s4 + (s32)frame), u8, 0x22C));
        }
        func_003405D0(-1.0f, (f32 *)(frame + 0x1F8), temp_s6);
        temp_a0_6 = (Vec3 *)(temp_s3 + (s32)frame + 0x130);
        func_003404F0((f32 *)temp_a0_6, (const f32 *)temp_a0_6, (const f32 *)((Vec3 *) (frame + 0x1F8)));
        temp_a0_7 = (Vec3 *)(((var_s5 + 1) * 0xC) + (s32)frame + 0x130);
        func_003404F0((f32 *)temp_a0_7, (const f32 *)temp_a0_7, (const f32 *)((Vec3 *) (frame + 0x1F8)));
        temp_a0_8 = (Vec3 *)(temp_s2 + (s32)frame + 0x130);
        func_003404F0((f32 *)temp_a0_8, (const f32 *)temp_a0_8, (const f32 *)((Vec3 *) (frame + 0x1F8)));
        temp_a0_9 = (Vec3 *)(temp_s1 + (s32)frame + 0x130);
        func_003404F0((f32 *)temp_a0_9, (const f32 *)temp_a0_9, (const f32 *)((Vec3 *) (frame + 0x1F8)));
        var_s5 += 2;
        var_v1_3 = var_s5 + 2;
    } while (var_s5 < 8);
    var_s0 = 0;
    var_v0 = 0 * 2;
    do {
        temp_v0_2 = (u8 *)(((var_v0 + var_s0) * 4) + (s32)frame);
        temp_a0_10 = (Vec3 *)((u8 *)temp_v0_2 + 0x190);
        func_003404F0((f32 *)temp_a0_10, (const f32 *)temp_a0_10, (const f32 *)((u8 *)temp_v0_2 + 0x130));
        var_s0 += 1;
        var_v0 = var_s0 * 2;
    } while (var_s0 < 8);
    var_s0_2 = 0;
    do {
        var_v1_4 = var_s0_2 >> 1;
        temp_v0_3 = (u8 *)((var_s0_2 * 3) + (s32)frame);
        temp_v0_4 = (u8 *)temp_v0_3 + 0xE0;
        if (var_s0_2 < 0) {
            var_v1_4 = (s32)(var_s0_2 + 1) >> 1;
        }
        F2_func_005F54D0((f32 *)((FIELD(temp_v0_3, s8, 0xE0) * 0xC) + (s32)frame + 0x190), (f32 *)((FIELD(temp_v0_4, s8, 1) * 0xC) + (s32)frame + 0x190), (f32 *)((FIELD(temp_v0_4, s8, 2) * 0xC) + (s32)frame + 0x190), (f32 *)((var_v1_4 * 0xC) + (s32)frame + 0x100), 0x270000);
        var_s0_2 += 1;
    } while (var_s0_2 < 8);
    if (!((300.0f - (temp_f20 - temp_f21)) <= 50.0f)) {
        FIELD(frame, f32, 0x1E8) = temp_f20;
        FIELD(frame, f32, 0x1D0) = temp_f20;
        var_s0_3 = 0;
        FIELD(frame, f32, 0x1B8) = temp_f20;
        FIELD(frame, f32, 0x1A0) = temp_f20;
        temp_f0_2 = 300.0f + temp_f21;
        FIELD(frame, f32, 0x1DC) = temp_f0_2;
        FIELD(frame, f32, 0x1C4) = temp_f0_2;
        FIELD(frame, f32, 0x1AC) = temp_f0_2;
        FIELD(frame, f32, 0x194) = temp_f0_2;
        do {
            var_v1_5 = var_s0_3 >> 1;
            temp_v0_5 = (u8 *)((var_s0_3 * 3) + (s32)frame);
            temp_v0_6 = (u8 *)temp_v0_5 + 0xE0;
            if (var_s0_3 < 0) {
                var_v1_5 = (s32)(var_s0_3 + 1) >> 1;
            }
            F2_func_005F54D0((f32 *)((FIELD(temp_v0_5, s8, 0xE0) * 0xC) + (s32)frame + 0x190), (f32 *)((FIELD(temp_v0_6, s8, 1) * 0xC) + (s32)frame + 0x190), (f32 *)((FIELD(temp_v0_6, s8, 2) * 0xC) + (s32)frame + 0x190), (f32 *)((var_v1_5 * 0xC) + (s32)frame + 0x100), 0x250000);
            var_s0_3 += 1;
        } while (var_s0_3 < 8);
    }
}
#endif
#endif

/* The room grid: the room's own cells (from the room data) plus what is placed. */
void func_0067C1A0(void);
#ifdef NON_MATCHING   /* loop registers (the row pointer and y counter) */
void func_0067C1A0(void) {
    RoomExtraSlot *s;
    s32 i;
    s32 x;
    s32 y1;
    s32 x1;
    s8 *r;
    s32 y0;
    s32 y;

    memcpy(D_00711080, D_00395EA0.a, sizeof(D_00395EA0.a));
    for (i = 0, s = D_00395720; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == D_00306590.unk1C) {
            if (s->flags & 4) {
                x = s->x;
                x1 = s->x + s->w;
                y0 = s->y;
                y1 = s->y + s->h;
            } else {
                r = func_0067B020(s);
                x = s->x + r[0];
                x1 = s->x + r[2];
                y0 = s->y + r[1];
                y1 = s->y + r[3];
            }
            for (; x < x1; x++) {
                for (y = y0; y < y1; y++) {
                    D_00711080[x][y >> 5] |= 1 << (y & 0x1F);
                }
            }
        }
    }
}
#endif

/* The slot that takes cell (x, y) of the room grid, or -1. */
s8 func_0067D8B0(s8 x, s8 y);
#ifndef VERSION_F2
s8 func_0067D8B0(s8 x, s8 y) {
    s32 i;
    RoomExtraSlot *s;
    s8 x1;
    s8 x0;
    s8 y0;
    s8 y1;
    s8 *r;

    if (x < 0 || x >= D_00395EA0.unkC || y < 0 || y >= D_00395EA0.unkE) {
        return -1;
    }
    for (i = 0, s = D_00395720; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == D_00306590.unk1C) {
            if (s->flags & 4) {
                x0 = s->x;
                x1 = s->x + s->w - 1;
                y0 = s->y;
                y1 = s->y + s->h - 1;
            } else {
                r = func_0067B020(s);
                x0 = s->x + r[0];
                x1 = s->x + r[2] - 1;
                y0 = s->y + r[1];
                y1 = s->y + r[3] - 1;
            }
            if (x >= x0 && x <= x1 && y >= y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_0067D8B0(s8 x, s8 y) {
    s64 temp_v0;
    s64 temp_v1;
    s64 var_a2;
    s8 temp_a5;
    s8 temp_a7;

    u8 (*var_a1)[0x40];

    temp_v1 = (s8)(x);
    if (temp_v1 >= 0) {
        if ((temp_v1 >= *D_00395EAC) || (temp_v0 = (s8)(y), (temp_v0 < 0)) || (temp_v0 >= *D_00395EAE)) {
            return -1;
        }
        var_a1 = (void *)D_00395720;
        var_a2 = 0;
loop_16:
        if (var_a2 >= 0x10) {
            return -1;
        }
        if (((s8)var_a1[0][0] != 0) && (FIELD(var_a1, s32, 0x20) & 1) && (var_a1[0][1] == D_00306590.unk1C)) {
            temp_a7 = (s8)var_a1[0][0x16];
            temp_a5 = (s8)var_a1[0][0x17];
            if ((temp_v1 >= temp_a7) && (((s8)(((s8)(((temp_a7 + (s8)var_a1[0][0x1D]) - 1))))) >= temp_v1) && (temp_v0 >= ((s8)(temp_a5))) && (((s8)(((s8)(((temp_a5 + (s8)var_a1[0][0x1F]) - 1))))) >= temp_v0)) {
                return (s8)((s8)(var_a2));
            }
        }
        var_a2 += 1;
        var_a1 += 1;
        goto loop_16;
    }
    return -1;
}
#endif

#include "object.h"

void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
/* The room grid's cell (50 units each from its origin) under p, into cell when given: whether
   it is inside the grid. */
s32 func_0067E490(s32 *cell, const f32 *p);
#ifdef NON_MATCHING   /* close: the last test's branch sense */
#ifndef VERSION_F2
s32 func_0067E490(s32 *cell, const f32 *p) {
    f32 x;
    f32 z;

    if (p == NULL) {
        return 0;
    }
    x = (p[0] - D_00395EA0.pos[0]) / 50.0f;
    z = (p[2] - D_00395EA0.pos[2]) / 50.0f;
    if (cell != NULL) {
        cell[0] = x;
        cell[1] = z;
    }
    if (!(x < 0.0f) && x < D_00395EA0.unkC && !(z < 0.0f)) {
        if (z < D_00395EA0.unkE) {
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];

s32 func_0067E490(s32 *cell, const f32 *p) {
    f32 temp_f2;
    f32 temp_f3;

    s32 var_v0;

    if (p == NULL) {
        return 0;
    }
    if (D_0023BF50 == 0) {
        goto block_10;
    }
    temp_f3 = (FIELD(p, f32, 0) - FIELD((u8 *)&D_00395EA0, f32, 0)) / 50.0f;
    temp_f2 = (FIELD(p, f32, 8) - D_00395EA8) / 50.0f;
    if (cell != NULL) {
        FIELD(cell, s32, 0) = (s32)temp_f3;
        FIELD(cell, s32, 4) = (s32)temp_f2;
    }
    var_v0 = 0;
    if (!(temp_f3 < 0.0f) && (!(temp_f3 < (f32) *D_00395EAC) || (temp_f2 < 0.0f) || (var_v0 = 1, !(temp_f2 < (f32) *D_00395EAE)))) {
block_10:
        var_v0 = 0;
    }
    return var_v0;
}
#endif
#endif

/* Whether o, at the point it reaches (0x1AC through its matrix), is at a side of slot item's
   thing it faces from (by its heading, the slot's sides) and not on a cell of the slot. */
s32 func_0067E9C0(DrawObjFull *o, u8 item);
#ifdef NON_MATCHING   /* close: delay slots in the side switch (the original leaves nops) */
#ifndef VERSION_F2
s32 func_0067E9C0(DrawObjFull *o, u8 item) {
    s32 c[2];
    Vec3 p;
    s32 r;
    RoomExtraSlot *s;
    s32 lo;
    s32 hi;

    s = &D_00395720[item & 0x1F];
    r = 0;

    if (s == NULL || s->used == 0) {
        return 0;
    }
    func_001913A0(&p.x, o->unk1AC, (f32 *)((u8 *)o + 0x50));
    func_003404F0(&p.x, &p.x, o->unk38);
    if (func_0067E490(c, &p.x) && item == (s8)func_0067D8B0((s8)c[0], (s8)c[1])) {
        return 0;
    }
    switch ((1 << ((((u16)o->unk92 + 0x2000) / 0x4000) & 3)) & s->sides & 0xFF) {
    case 2:
    case 8:
        lo = (s32)D_00395EA0.pos[2] + s->y * 50;
        hi = lo + s->h * 50;
        if (!(p.z < (f32)lo) && p.z <= (f32)hi) {
            r = 1;
        }
        break;
    case 1:
    case 4:
        lo = (s32)D_00395EA0.pos[0] + s->x * 50;
        hi = lo + s->w * 50;
        if (!(p.x < (f32)lo) && p.x <= (f32)hi) {
            r = 1;
        }
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067E9C0(DrawObjFull *o, u8 item) {
    u8 frame[0x70];
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_s2;
    s32 var_v0;
    u8 *temp_s1;

    temp_s0 = item & 0xFF;
    temp_s1 = (u8 *)D_00395720 + ((temp_s0 & 0x1F) << 6);
    var_s2 = 0;
    if ((temp_s1 == NULL) || (FIELD(temp_s1, s8, 0) == 0)) {
        return 0;
    }
    func_001913A0((f32 *)(frame + 0x58), o->unk1AC, (f32 *) o->unk50);
    func_003404F0((f32 *)((Vec3 *) (frame + 0x58)), (const f32 *)((Vec3 *) (frame + 0x58)), (const f32 *)((Vec3 *) o->unk38));
    if ((func_0067E490((s32 *)(frame + 0x68), (f32 *)(frame + 0x58)) != 0) && (temp_s0 == ((s8)(func_0067D8B0((s8) FIELD(frame, s8, 0x68), FIELD(frame, s8, 0x6C)))))) {
        return 0;
    }
    temp_v1 = (u16) o->unk92 + 0x2000;
    var_v0 = temp_v1 >> 0xE;
    if (temp_v1 < 0) {
        var_v0 = (s32) (temp_v1 + 0x3FFF) >> 0xE;
    }
    temp_v1_2 = (1 << (var_v0 & 3)) & FIELD(temp_s1, u8, 0x18) & 0xFF;
    if ((temp_v1_2 != 4) && (temp_v1_2 != 1)) {
        if ((temp_v1_2 != 8) && (temp_v1_2 != 2)) {

        } else {
            temp_v1_3 = (s32) D_00395EA8 + (FIELD(temp_s1, s8, 0x17) * 0x32);
            if (!(FIELD(frame, f32, 0x60) < (f32) temp_v1_3) && (FIELD(frame, f32, 0x60) <= (f32) (temp_v1_3 + (FIELD(temp_s1, s8, 0x1F) * 0x32)))) {
                goto block_18;
            }
        }
    } else {
        temp_v1_4 = (s32) FIELD((u8 *)&D_00395EA0, f32, 0) + (FIELD(temp_s1, s8, 0x16) * 0x32);
        if (!(FIELD(frame, f32, 0x58) < (f32) temp_v1_4) && (FIELD(frame, f32, 0x58) <= (f32) (temp_v1_4 + (FIELD(temp_s1, s8, 0x1D) * 0x32)))) {
block_18:
            var_s2 = 1;
        }
    }
    return var_s2;
}
#endif
#endif

/* A placed thing's item update: once pushed long enough it moves a cell the way it is pushed
   and its areas follow. */
extern u8 D_0023BF44;
void func_0067BA30(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]);
void func_0067BC50(RoomExtraSlot *s, s32 (*c)[2]);

void func_0067C8C0(ItemObj *o) {
    RoomExtraSlot *s = &D_00395720[o->index];

    if (o->flags & 8) {
        o->unk1 = 0;
    } else {
        o->unk1 = 1;
    }
    if (D_00716000[s->kind].unk2 > 0) {
        if (s->flags & 2) {
            if (s->unk2C != 0) {
                func_0067B890(s, (s32 (*)[2])s->unk2C);
                *(SlotVec3 *)s->pos = *(SlotVec3 *)o->pos;
            }
        } else if (s->push >= D_00716000[s->kind].unk2) {
            if (s->move != 0) {
                switch (s->move) {
                case 1:
                    s->y++;
                    break;
                case 2:
                    s->x++;
                    break;
                case 4:
                    s->y--;
                    break;
                case 8:
                    s->x--;
                    break;
                }
                if (s->unk30 != 0 && s->unk34 != 0) {
                    func_0067BA30(s, (s32 (*)[2])s->unk30, (s32 (*)[2])s->unk34);
                }
                if (s->unk38 != 0) {
                    func_0067BC50(s, (s32 (*)[2])s->unk38);
                }
                s->flags |= 2;
                s->move = 0;
                D_0023BF44 = 1;
            }
        }
    }
    if (o->flags & 8) {
        *(SlotVec3 *)&o->mat[12] = *(SlotVec3 *)o->pos;
    }
}

/* Script op: the room's extra thing args[0] (0-0x1F) gets flag 0x10. */
#ifndef VERSION_F2
s32 func_0065EDA0(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = D_00395720; i < 32; i++, s++) {
        if (s->used != 0 && s->unk2[0] == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0065EDA0(u8 *args) {
    s64 var_a1;
    s64 var_v0;

    u8 (*var_a0)[0x40];
    u8 temp_v1;

    temp_v1 = *args;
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
                    FIELD(var_a0, s32, 0x20) = (s32)(FIELD(var_a0, s32, 0x20) | 0x10);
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

/* ---- pushing and climbing on placed things ---- */

extern u32 D_00710C00[96][3];   /* the cells taken right now: the room's and everybody's */
extern u8 D_00476DD0[][0x10E0];
extern u8 D_003E8230[][0x1170];
extern u8 D_003FFCA0[][0xD90];

typedef struct {
    f32 v[8][2];
} CellRing;
extern CellRing D_006E5880;     /* eight points around somebody (x, z) */

/* Marks the cells around o when it stands on the room's lowest level. */
#define TAKE_CELLS(o)                                                                               \
    if (*(s8 *)(o) != 0 && ((s8 *)(o))[1] != 0                                                      \
        && (s32)(1.0f + (*(f32 *)((o) + 0x3C) - D_00395EA0.pos[1])) / 50 == 0) {                    \
        for (j = 0; j < 8; j++) {                                                                   \
            p[0] = *(f32 *)((o) + 0x38) + ring.v[j][0];                                             \
            p[2] = *(f32 *)((o) + 0x40) + ring.v[j][1];                                             \
            if (func_0067E490(c, p) != 0) {                                                         \
                D_00710C00[c[0]][c[1] >> 5] |= 1 << (c[1] & 0x1F);                                  \
            }                                                                                       \
        }                                                                                           \
    }

/* The cells taken right now: the room's own, and those around the players, NPCs and enemies. */
void func_0067C2D0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0067C2D0(void) {
    CellRing ring = D_006E5880;
    f32 p[3];
    s32 c[2];
    s32 i;
    s32 j;
    u8 *o;

    p[1] = 0.0f;
    memcpy(D_00710C00, D_00711080, 0x480);
    for (i = 0; i < 8; i++) {
        o = D_00476DD0[i];
        TAKE_CELLS(o);
    }
    for (i = 0; i < 10; i++) {
        o = D_003E8230[i];
        TAKE_CELLS(o);
    }
    for (i = 0; i < 0x32; i++) {
        o = D_003FFCA0[i];
        TAKE_CELLS(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern u32 D_0023BE14;
extern f32 D_00395EA4;
void F2_func_006899A0(void);

void func_0067C2D0(void) {
    u8 frame[0xC0];
    Vec3 v;
    DrawObjFull *var_s0;
    DrawObjFull *var_s3_2;
    DrawObjFull *var_s3_3;
    u128 *var_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s3;
    s32 var_v1;
    u32 *temp_a0;
    u32 *temp_a0_2;
    u32 *temp_a0_3;
    u32 var_s4;
    u8 *var_a1;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    var_a1 = (u8 *)&D_006E5880;
    var_a0 = (u128 *)(frame + 0x60);
    var_v1 = 4;
    do {
        var_v1 -= 1;
        *var_a0 = FIELD(var_a1, u128, 0);
        var_a1 += 0x10;
        var_a0 = (u128 *)((u8 *)var_a0 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a0, s64, 0) = (s64)FIELD(var_a1, s64, 0);
    F2_func_006899A0();
    var_s4 = 0;
    var_s0 = (DrawObjFull *)D_00476DD0;
    while (var_s4 < (u32)D_0023BE14) {
        if ((var_s0->active != 0) && (var_s0->visible != 0) && !(var_s0->unkBA0 & 0x3C0)) {
            var_s3 = 0;
            if (((s32)(1.0f + (var_s0->unk38[1] - D_00395EA4)) / 50) == 0) {
                do {
                    temp_v0 = (u8 *)((var_s3 * 8) + (s32)frame);
                    v.x = var_s0->unk38[0] + FIELD(temp_v0, f32, 0x60);
                    v.z = var_s0->unk38[2] + FIELD(((u8 *)temp_v0 + 0x60), f32, 4);
                    if (func_0067E490((s32 *)(frame + 0xB8), &v.x) != 0) {
                        temp_v1 = FIELD(frame, s32, 0xBC);
                        temp_a0 = &D_00710C00[FIELD(frame, s32, 0xB8)][temp_v1 >> 5];
                        *temp_a0 |= 1 << (temp_v1 & 0x1F);
                    }
                    var_s3 += 1;
                } while (var_s3 < 9);
            }
        }
        var_s4 += 1;
        var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
    }
    var_s3_2 = D_0023BE04;
    while (var_s3_2 != NULL) {
        if ((var_s3_2->active != 0) && (var_s3_2->visible != 0)) {
            if (var_s3_2->unkBA0 & 0x3C0) {
            } else {
                var_s0_2 = 0;
                if (((s32)(1.0f + (var_s3_2->unk38[1] - D_00395EA4)) / 50) == 0) {
                    do {
                        temp_v0_2 = (u8 *)((var_s0_2 * 8) + (s32)frame);
                        v.x = var_s3_2->unk38[0] + FIELD(temp_v0_2, f32, 0x60);
                        v.z = var_s3_2->unk38[2] + FIELD(((u8 *)temp_v0_2 + 0x60), f32, 4);
                        if (func_0067E490((s32 *)(frame + 0xB8), &v.x) != 0) {
                            temp_v1_2 = FIELD(frame, s32, 0xBC);
                            temp_a0_2 = &D_00710C00[FIELD(frame, s32, 0xB8)][temp_v1_2 >> 5];
                            *temp_a0_2 |= 1 << (temp_v1_2 & 0x1F);
                        }
                        var_s0_2 += 1;
                    } while (var_s0_2 < 9);
                }
            }
        }
        var_s3_2 = var_s3_2->next;
    }
    var_s3_3 = D_0023BDF4;
    while (var_s3_3 != NULL) {
        if ((var_s3_3->active != 0) && (var_s3_3->visible != 0)) {
            if ((var_s3_3->unk544 <= 0) || (D_0071A030[var_s3_3->unkB98].unk45 & 1)) {
            } else {
                var_s0_3 = 0;
                if (((s32)(1.0f + (var_s3_3->unk38[1] - D_00395EA4)) / 50) == 0) {
                    do {
                        temp_v0_3 = (u8 *)((var_s0_3 * 8) + (s32)frame);
                        v.x = var_s3_3->unk38[0] + FIELD(temp_v0_3, f32, 0x60);
                        v.z = var_s3_3->unk38[2] + FIELD(((u8 *)temp_v0_3 + 0x60), f32, 4);
                        if (func_0067E490((s32 *)(frame + 0xB8), &v.x) != 0) {
                            temp_v1_3 = FIELD(frame, s32, 0xBC);
                            temp_a0_3 = &D_00710C00[FIELD(frame, s32, 0xB8)][temp_v1_3 >> 5];
                            *temp_a0_3 |= 1 << (temp_v1_3 & 0x1F);
                        }
                        var_s0_3 += 1;
                    } while (var_s0_3 < 9);
                }
            }
        }
        var_s3_3 = var_s3_3->next;
    }
}
#endif
#endif

/* Whether s has a free row of cells ahead: pushed towards +y (1), +x (2), -y (4), -x (8). */
s32 func_0067DEE0(RoomExtraSlot *s);
s32 func_0067DCD0(RoomExtraSlot *s);
s32 func_0067DFF0(RoomExtraSlot *s);
s32 func_0067DDE0(RoomExtraSlot *s);
#ifdef NON_MATCHING   /* first drafts */
#ifndef VERSION_F2
s32 func_0067DEE0(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 last;
    s32 y;

    if (s->flags & 4) {
        x = s->x;
        last = x + s->w - 1;
        y = s->y + s->h;
    } else {
        r = func_0067B020(s);
        last = s->x + (r[2] - 1);
        y = s->y + r[3];
        x = s->x + r[0];
    }
    if (y >= D_00395EA0.unkE) {
        return 0;
    }
    for (; x <= last; x++) {
        if (x < 0 || x >= D_00395EA0.unkC) {
            return 0;
        }
        if (D_00710C00[x][y >> 5] & (1 << (y & 0x1F))) {
            return 0;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067DEE0(RoomExtraSlot *s) {
    s32 temp_a0;
    s32 temp_a4;

    s8 var_v0;

    var_v0 = FIELD(s, s8, 0x16);
    temp_a0 = FIELD(s, s8, 0x17) + FIELD(s, s8, 0x1F);
    temp_a4 = var_v0 + (FIELD(s, s8, 0x1D) - 1);
    if (temp_a0 >= *D_00395EAE) {
        return 0;
    }
loop_9:
    if (temp_a4 < var_v0) {
        return 1;
    }
    if ((var_v0 < 0) || (var_v0 >= *D_00395EAC)) {
        return 0;
    }
    if ((1 << (temp_a0 & 0x1F)) & FIELD(((u8 *)(&(*D_00710C00)[temp_a0 >> 5]) + (var_v0 * 0xC)), s32, 0)) {
        return 0;
    }
    var_v0 += 1;
    goto loop_9;
}
#endif

#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0067DCD0(RoomExtraSlot *s) {
    s8 *r;
    s32 y;
    s32 last;
    s32 x;

    if (s->flags & 4) {
        y = s->y;
        last = y + (s->h - 1);
        x = s->x + s->w;
    } else {
        r = func_0067B020(s);
        last = s->y + (r[3] - 1);
        x = s->x + r[2];
        y = s->y + r[1];
    }
    if (x >= D_00395EA0.unkC) {
        return 0;
    }
    for (; y <= last; y++) {
        if (y < 0 || y >= D_00395EA0.unkE) {
            return 0;
        }
        if (D_00710C00[x][y >> 5] & (1 << (y & 0x1F))) {
            return 0;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067DCD0(RoomExtraSlot *s) {
    s32 temp_a1;
    s32 temp_a4;

    s8 var_v0;

    var_v0 = FIELD(s, s8, 0x17);
    temp_a1 = FIELD(s, s8, 0x16) + FIELD(s, s8, 0x1D);
    temp_a4 = var_v0 + (FIELD(s, s8, 0x1F) - 1);
    if (temp_a1 >= *D_00395EAC) {
        return 0;
    }
loop_9:
    if (temp_a4 < var_v0) {
        return 1;
    }
    if ((var_v0 < 0) || (var_v0 >= *D_00395EAE)) {
        return 0;
    }
    if ((1 << (var_v0 & 0x1F)) & D_00710C00[temp_a1][var_v0 >> 5]) {
        return 0;
    }
    var_v0 += 1;
    goto loop_9;
}
#endif
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];

s32 func_0067DCD0(RoomExtraSlot *s) {
    s32 temp_a1;
    s32 temp_a4;

    s8 var_v0;

    var_v0 = FIELD(s, s8, 0x17);
    temp_a1 = FIELD(s, s8, 0x16) + FIELD(s, s8, 0x1D);
    temp_a4 = var_v0 + (FIELD(s, s8, 0x1F) - 1);
    if (temp_a1 >= *D_00395EAC) {
        return 0;
    }
loop_9:
    if (temp_a4 < var_v0) {
        return 1;
    }
    if ((var_v0 < 0) || (var_v0 >= *D_00395EAE)) {
        return 0;
    }
    if ((1 << (var_v0 & 0x1F)) & D_00710C00[temp_a1][var_v0 >> 5]) {
        return 0;
    }
    var_v0 += 1;
    goto loop_9;
}
#endif

#ifdef NON_MATCHING   /* first draft */
s32 func_0067DFF0(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 last;
    s32 y;

    if (s->flags & 4) {
        x = s->x;
        last = x + (s->w - 1);
        y = s->y - 1;
    } else {
        r = func_0067B020(s);
        last = s->x + (r[2] - 1);
        y = s->y + r[1] - 1;
        x = s->x + r[0];
    }
    if (y < 0) {
        return 0;
    }
    for (; x <= last; x++) {
        if (x < 0 || x >= D_00395EA0.unkC) {
            return 0;
        }
        if (D_00710C00[x][y >> 5] & (1 << (y & 0x1F))) {
            return 0;
        }
    }
    return 1;
}
#endif

#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0067DDE0(RoomExtraSlot *s) {
    s8 *r;
    s32 y;
    s32 last;
    s32 x;

    if (s->flags & 4) {
        x = s->x - 1;
        y = s->y;
        last = y + (s->h - 1);
    } else {
        r = func_0067B020(s);
        x = s->x + r[0] - 1;
        y = s->y + r[1];
        last = s->y + (r[3] - 1);
    }
    if (x < 0) {
        return 0;
    }
    for (; y <= last; y++) {
        if (y < 0 || y >= D_00395EA0.unkE) {
            return 0;
        }
        if (D_00710C00[x][y >> 5] & (1 << (y & 0x1F))) {
            return 0;
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067DDE0(RoomExtraSlot *s) {
    s32 temp_a3;
    s32 temp_v1;

    s8 var_a4;

    var_a4 = FIELD(s, s8, 0x17);
    temp_v1 = FIELD(s, s8, 0x16) - 1;
    temp_a3 = var_a4 + (FIELD(s, s8, 0x1F) - 1);
    if (temp_v1 < 0) {
        return 0;
    }
loop_10:
    if (temp_a3 < var_a4) {
        return 1;
    }
    if (var_a4 >= 0) {
        if (var_a4 >= *D_00395EAE) {
            return 0;
        }
        if ((1 << (var_a4 & 0x1F)) & D_00710C00[temp_v1][var_a4 >> 5]) {
            return 0;
        }
        var_a4 += 1;
        goto loop_10;
    }
    return 0;
}
#endif
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067DDE0(RoomExtraSlot *s) {
    s32 temp_a3;
    s32 temp_v1;

    s8 var_a4;

    var_a4 = FIELD(s, s8, 0x17);
    temp_v1 = FIELD(s, s8, 0x16) - 1;
    temp_a3 = var_a4 + (FIELD(s, s8, 0x1F) - 1);
    if (temp_v1 < 0) {
        return 0;
    }
loop_10:
    if (temp_a3 < var_a4) {
        return 1;
    }
    if (var_a4 >= 0) {
        if (var_a4 >= *D_00395EAE) {
            return 0;
        }
        if ((1 << (var_a4 & 0x1F)) & D_00710C00[temp_v1][var_a4 >> 5]) {
            return 0;
        }
        var_a4 += 1;
        goto loop_10;
    }
    return 0;
}
#endif
#endif

/* Whether slot item's thing can be pushed from side: nobody on it, its kind can move, and the
   way is free. */
#ifndef VERSION_F2
s32 func_0067DB70(u8 item, u8 side) {
    s32 r = 0;
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s->used == 0 || side == 0) {
        return 0;
    }
    if (s->flags & 0x10) {
        return 0;
    }
    if (s->on > 0) {
        return 0;
    }
    if (D_00716000[s->kind].unk2 <= 0) {
        return 0;
    }
    func_0067C2D0();
    switch (s->sides & side) {
    case 1:
        r = (s8)func_0067DEE0(s);
        break;
    case 2:
        r = (s8)func_0067DCD0(s);
        break;
    case 4:
        r = (s8)func_0067DFF0(s);
        break;
    case 8:
        r = (s8)func_0067DDE0(s);
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0068B650(u8 *arg0);

s32 func_0067DB70(u8 slot, u8 side) {
    s32 temp_s0;
    s64 var_s2;

    u8 *temp_s1;

    temp_s1 = (u8 *)D_00395720 + ((slot & 0xFF & 0x1F) << 6);
    var_s2 = 0;
    if ((FIELD(temp_s1, s8, 0) == 0) || (temp_s0 = side & 0xFF, (temp_s0 == 0))) {
        return 0;
    }
    if (FIELD(temp_s1, s32, 0x20) & 0x10) {
        return 0;
    }
    if (FIELD(temp_s1, u8, 0x19) != 0) {
        return 0;
    }
    if (FIELD(temp_s1, s8, 0x25) <= 0) {
        return 0;
    }
    func_0067C2D0();
    switch ((FIELD(temp_s1, u8, 0x18) & temp_s0)) {
    case 1:
        var_s2 = (s8)(func_0067DEE0((RoomExtraSlot *)temp_s1));
        break;
    case 2:
        var_s2 = (s8)(func_0067DCD0((RoomExtraSlot *)temp_s1));
        break;
    case 4:
        var_s2 = (s8)(F2_func_0068B650(temp_s1));
        break;
    case 8:
        var_s2 = (s8)(func_0067DDE0((RoomExtraSlot *)temp_s1));
        break;
    }
    return (s32)var_s2;
}
#endif

/* Somebody gets on slot item's thing. */
void func_0067D060(u8 item F2_ARG(s32 who)) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s->used != 0 && s->on < D_00716000[s->kind].unk1) {
        s->on++;
    }
}

/* Somebody gets off it. */
void func_0067D0C0(u8 item F2_ARG(s32 who)) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s->used != 0 && s->on > 0) {
        s->on--;
    }
}

/* Whether there is room for one more on it (and it isn't moving). */
s32 func_0067D110(u8 item) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s->used == 0) {
        return 0;
    }
    if (s->flags & 2) {
        return 0;
    }
    return s->on < D_00716000[s->kind].unk1;
}

/* The level (50 units each) o stands on. */
#define LEVEL(o) (s8)((s32)(1.0f + (*(f32 *)((u8 *)(o) + 0x3C) - D_00395EA0.pos[1])) / 50)

/* o climbs on slot item's thing (offline it counts as on it now): half the levels up, 0 when it
   can't. */
s32 func_0067D590(u8 item, DrawObjFull *o);
s32 func_0067DA50(s8 *item, f32 *p);
/* o climbs down from the thing under it: half the levels down, 0 when it isn't on one. */
s32 func_0067D6C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first drafts */
#ifndef VERSION_F2
s32 func_0067D590(u8 item, DrawObjFull *o) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s == NULL || s->used == 0) {
        return 0;
    }
    if (s->flags & 2) {
        return 0;
    }
    if (s->on >= D_00716000[s->kind].unk1) {
        return 0;
    }
    if (func_001AF510() == 0) {
        func_0067D060(item);
    }
    return (s8)((s->d - LEVEL(o)) / 2);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0068BDF0(u8 *arg0, s32 arg1);

s32 func_0067D590(u8 item, DrawObjFull *o) {
    s32 temp_v1;
    s64 var_s1;
    s8 temp_v1_2;

    u8 *temp_s0;

    temp_s0 = (u8 *)D_00395720 + ((item & 0xFF & 0x1F) << 6);
    var_s1 = 0;
    if ((temp_s0 == NULL) || (FIELD(temp_s0, s8, 0) == 0)) {
        return 0;
    }
    temp_v1 = FIELD(temp_s0, s32, 0x20);
    if (temp_v1 & 2) {
        return 0;
    }
    if (temp_v1 & 0x40) {
        return 0;
    }
    if (FIELD(temp_s0, s8, 0x24) >= (s8)F2_func_0068BDF0(temp_s0, (s32)o->kind)) {
        temp_v1_2 = FIELD(temp_s0, s8, 0x1E);
        var_s1 = (s8)(((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1));
    }
    return (s32)var_s1;
}
#endif

#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0067D6C0(DrawObjFull *o) {
    u8 item = 0xFF;
    s8 level = LEVEL(o);
    RoomExtraSlot *s;

    if (level <= 0) {
        return 0;
    }
    func_0067DA50((s8 *)&item, (f32 *)((u8 *)o + 0x38));
    s = &D_00395720[item & 0x1F];
    if (s->used == 0 || s->on <= 0) {
        return 0;
    }
    if (func_001AF510() == 0) {
        func_0067D0C0(item);
    }
    return (s8)(level / 2);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067D6C0(DrawObjFull *o) {
    s8 temp_v1_2;
    u8 *temp_v1;

    if ((s32)o->unkCB0 < 0) {
        return 0;
    }
    temp_v1 = D_00395720[o->unkCB0 & 0x1F];
    if ((s8)FIELD(temp_v1, u8, 0) != 0) {
        if (temp_v1[0x19] == 0) {
            return 0;
        }
        temp_v1_2 = (s8)temp_v1[0x1E];
        return (s32)((s8)(((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1)));
    }
    return 0;
}
#endif
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067D6C0(DrawObjFull *o) {
    s8 temp_v1_2;
    u8 *temp_v1;

    if ((s32)o->unkCB0 < 0) {
        return 0;
    }
    temp_v1 = (u8 *)D_00395720 + ((o->unkCB0 & 0x1F) << 6);
    if (FIELD(temp_v1, s8, 0) != 0) {
        if (FIELD(temp_v1, u8, 0x19) == 0) {
            return 0;
        }
        temp_v1_2 = FIELD(temp_v1, s8, 0x1E);
        return (s32)(s8)(s64)((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1);
    }
    return 0;
}
#endif
#endif

/* Each placed thing of this room, set up again. */
void func_005E8600(void);
void func_0067CB00(RoomExtraSlot *s);
#ifndef VERSION_F2
void func_0067CA80(void) {
    s32 i;
    RoomExtraSlot *s;

    func_005E8600();
    for (i = 0, s = D_00395720; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == D_00306590.unk1C) {
            func_0067CB00(s);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067CA80(void) {
    s32 var_s1;

    u8 (*var_s0)[0x40];

    func_005E8600();
    var_s1 = 0;
    var_s0 = (void *)D_00395720;
    do {
        if (((s8)var_s0[0][0] != 0) && (FIELD(var_s0, s32, 0x20) & 1) && (var_s0[0][1] == D_00306590.unk1C)) {
            func_0067CB00((RoomExtraSlot *)var_s0);
        }
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 0x10);
}
#endif

typedef struct {
    f32 v[4][2];
} Corners;
typedef struct {
    f32 v[4];
} Four;
extern Corners D_006E5820;
extern Four D_006E5840;
extern Four D_006E5850;
extern Corners D_006E5860;
#ifdef NON_MATCHING   /* first drafts */
/* The corners of s's two side areas (a along y, b along x), around where it stands now. */
void func_0067BA30(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]) {
    Corners k = D_006E5820;
    Four dz = D_006E5840;
    Four dx = D_006E5850;
    Mat44 m;
    f32 pos[3];
    f32 p[3];
    f32 w;
    f32 h;
    s32 i;

    if (s == NULL || s->used == 0) {
        return;
    }
    w = 50.0f * s->w;
    h = 50.0f * s->h;
    func_0067B070(pos, s);
    for (i = 0; i < 4; i++) {
        func_00340310(0, s->dir << 14, 0, (f32 *)&m);
        p[0] = w * k.v[i][0];
        p[1] = 0.0f;
        p[2] = h * k.v[i][1];
        func_00191410(p, (f32 *)&m);
        a[i][0] = pos[0] + p[0] + 10.0f * k.v[i][0];
        a[i][1] = pos[2] + p[2] + dz.v[i];
        b[i][0] = pos[0] + p[0] + dx.v[i];
        b[i][1] = pos[2] + p[2] + 10.0f * k.v[i][1];
    }
}

/* The corners of the area on top of it. */
#ifdef NON_MATCHING   /* first draft */
void func_0067BC50(RoomExtraSlot *s, s32 (*c)[2]) {
    Corners k = D_006E5860;
    Mat44 m;
    f32 pos[3];
    f32 p[3];
    f32 w;
    f32 h;
    s32 i;

    if (s == NULL || s->used == 0) {
        return;
    }
    w = 50.0f * s->w;
    h = 50.0f * s->h;
    func_0067B070(pos, s);
    for (i = 0; i < 4; i++) {
        func_00340310(0, s->dir << 14, 0, (f32 *)&m);
        p[0] = w * k.v[i][0];
        p[1] = 0.0f;
        p[2] = h * k.v[i][1];
        func_00191410(p, (f32 *)&m);
        c[i][0] = pos[0] + p[0];
        c[i][1] = pos[2] + p[2];
    }
}
#endif
#endif

/* Slot item's thing is pushed once more by somebody facing ang, when it's a side it can be moved
   from and nobody pushes it another way. */
void func_0067E1F0(u8 item, u16 ang) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];
    u8 side;

    if (s == NULL || s->used == 0) {
        return;
    }
    side = (1 << (((s32)(ang + 0x2000) / 0x4000) & 3)) & s->sides;
    if (s->move == 0) {
        s->move = side;
    }
    if (s->move == side) {
        s->push++;
    }
}

/* One pusher less; with none left (or once it has moved) it can be pushed again, any way. */
void func_0067E2D0(u8 item) {
    RoomExtraSlot *s = &D_00395720[item & 0x1F];

    if (s == NULL || s->used == 0) {
        return;
    }
    if (s->push > 0) {
        s->push--;
    }
    if ((s->flags & 2) || s->push == 0) {
        s->flags &= ~2;
        s->move = 0;
    }
}

void func_0067AF70(RoomExtraSlot *s);
/* Its cells in the grid, where it is now. */
#ifndef VERSION_F2
void func_0067E460(u8 item) {
    func_0067AF70(&D_00395720[item & 0x1F]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067E460(u8 item) {
    func_0067AF70((RoomExtraSlot *)((u8 *)D_00395720 + ((item & 0xFF & 0x1F) << 6)));
}
#endif

/* The room object of area kind n (NULL: none). */
#ifndef VERSION_F2
RoomExtraSlot *func_0067BFA0(s8 n) {
    s32 i;
    RoomExtraSlot *s;

    if (n < 0) {
        return NULL;
    }
    for (i = 0, s = D_00395720; i < 32; i++, s++) {
        if (FIELD(s, u8, 2) == n) {
            return s;
        }
    }
    return NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
RoomExtraSlot *func_0067BFA0(s8 n) {
    s32 var_a1;
    s64 temp_a0;

    u8 (*var_v0)[0x40];

    temp_a0 = (s8)(n);
    if (temp_a0 < 0) {
        return NULL;
    }
    var_a1 = 0;
    var_v0 = (void *)D_00395720;
loop_6:
    if (var_a1 >= 0x10) {
        return NULL;
    }
    if (var_v0[0][2] == temp_a0) {
        return (RoomExtraSlot *)var_v0;
    }
    var_a1 += 1;
    var_v0 += 1;
    goto loop_6;
}
#endif

void func_005609F0(ItemObj *o);
void func_00590CC0(s32 aot);
u8 func_00551690(u8 part);
void func_005A7A60(u8 model);
void func_0067CA80(void);
void func_0067AF70(RoomExtraSlot *s);

extern Mat44 D_00470BB0[];      /* the room's parts, as drawn */

/* The room object of kind n gets its place on the grid (and its thing, in this room). */
void func_0067C000(s8 n);
#ifdef NON_MATCHING   /* a nop in a delay slot */
#ifndef VERSION_F2
void func_0067C000(s8 n) {
    RoomExtraSlot *s = func_0067BFA0(n);

    if (s != NULL) {
        if (s->used == 0) {
            return;
        }
        s->flags |= 1;
        if (s->room == D_00306590.unk1C && s->obj == NULL) {
            func_0067B7A0(s);
        }
        func_0067CA80();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067C000(s8 n) {
    u8 *temp_v0;

    temp_v0 = (u8 *)func_0067BFA0(n);
    if (temp_v0 != NULL) {
        if (FIELD(temp_v0, s8, 0) == 0) {
            return;
        }
        FIELD(temp_v0, s32, 0x20) = (s32)(FIELD(temp_v0, s32, 0x20) | 1);
        if ((FIELD(temp_v0, u8, 1) == D_00306590.unk1C) && (FIELD(temp_v0, s32, 0x2C) == 0)) {
            func_0067B7A0(temp_v0);
        }
        func_0067CA80();
    }
}
#endif
#endif

/* It is taken away: its areas and its thing go (the matrix of the room's part it is kept). */
void func_0067C080(s8 n);
#ifdef NON_MATCHING   /* a nop in a delay slot */
#ifndef VERSION_F2
void func_0067C080(s8 n) {
    RoomExtraSlot *s = func_0067BFA0(n);
    ItemObj *o;
    u8 part;

    if (s != NULL) {
        if (s->used == 0) {
            return;
        }
        s->flags &= ~1;
        o = s->obj;
        if (o != NULL) {
            if (o->flags & 8) {
                part = func_00551690(*(u8 *)&o->model);
                func_005A7A60(part);
                D_00470BB0[part] = *(Mat44 *)o->mat;
            }
            if (s->unk2C != 0) {
                func_00590CC0(s->unk2C);
            }
            if (s->unk30 != 0) {
                func_00590CC0(s->unk30);
            }
            if (s->unk34 != 0) {
                func_00590CC0(s->unk34);
            }
            func_005609F0(s->obj);
            s->obj = NULL;
        }
        func_0067CA80();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067C080(s8 n) {
    ItemObj *temp_s1;
    Mat44 *var_a2;
    f32 temp_v0_2;
    s32 var_a0;
    u8 temp_s2;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_v0;

    u8 *var_a1;

    temp_v0 = (u8 *)func_0067BFA0(n);
    if (temp_v0 != NULL) {
        if (FIELD(temp_v0, s8, 0) == 0) {
            return;
        }
        FIELD(temp_v0, s32, 0x20) = (s32)(FIELD(temp_v0, s32, 0x20) & ~1);
        temp_s1 = FIELD(temp_v0, ItemObj *, 0x2C);
        if (temp_s1 != NULL) {
            if (temp_s1->flags & 8) {
                temp_s2 = func_00551690(FIELD(temp_s1, u8, 0x242)) & 0xFF;
                func_005A7A60(temp_s2);
                var_a1 = (u8 *)temp_s1 + 0x1C0;
                var_a0 = 8;
                var_a2 = &D_00470BB0[temp_s2 & 0xFF];
                do {
                    var_a0 -= 1;
                    temp_v0_2 = FIELD(var_a1, f32, 4);
                    var_a2->m[0][0] = FIELD(var_a1, f32, 0);
                    var_a1 = (u8 *)((u8 *)var_a1 + 8);
                    var_a2->m[0][1] = temp_v0_2;
                    var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                } while (var_a0 > 0);
            }
            temp_a0 = FIELD(temp_v0, u8 *, 0x30);
            if (temp_a0 != NULL) {
                func_00590CC0((s32)temp_a0);
            }
            temp_a0_2 = FIELD(temp_v0, u8 *, 0x34);
            if (temp_a0_2 != NULL) {
                func_00590CC0((s32)temp_a0_2);
            }
            temp_a0_3 = FIELD(temp_v0, u8 *, 0x38);
            if (temp_a0_3 != NULL) {
                func_00590CC0((s32)temp_a0_3);
            }
            func_005609F0(FIELD(temp_v0, ItemObj *, 0x2C));
            FIELD(temp_v0, ItemObj *, 0x2C) = NULL;
        }
        func_0067CA80();
    }
}
#endif
#endif

/* Room object n is let go of. */
#ifndef VERSION_F2
void func_0067ECE0(u8 n) {
    RoomExtraSlot *s = &D_00395720[n];

    if (s->used != 0) {
        s->flags &= ~2;
        s->push = 0;
        s->move = 0;
        s->unk1E = 0;
        if ((s->flags & 1) && s->room == D_00306590.unk1C) {
            func_0067AF70(s);
        }
        func_0067CA80();
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0067ECE0(u8 slot) {
    u8 *temp_a0;

    temp_a0 = (u8 *)D_00395720 + ((slot & 0xFF) << 6);
    if (FIELD(temp_a0, s8, 0) != 0) {
        FIELD(temp_a0, s32, 0x20) = (s32)(FIELD(temp_a0, s32, 0x20) & ~0x82);
        FIELD(temp_a0, s8, 0x1B) = 0;
        FIELD(temp_a0, s8, 0x1C) = 0;
        FIELD(temp_a0, s8, 0x27) = 0;
        FIELD(temp_a0, s8, 0x28) = 0;
        if ((FIELD(temp_a0, s32, 0x20) & 1) && (FIELD(temp_a0, u8, 1) == D_00306590.unk1C)) {
            func_0067AF70((RoomExtraSlot *)temp_a0);
        }
        func_0067CA80();
    }
}
#endif

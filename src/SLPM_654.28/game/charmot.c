#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#ifdef VERSION_F2
#include "effect.h"
#endif

/* GAME.BIN: starting characters' motions by id (0x2000s: the common ones), with the variants
   for their condition and for carrying a heavy weapon. */

/* A motion reference: which set and entry, and two more numbers. */
typedef struct {
    s16 v[4];
} MotRef;

/* (0x44 bytes each, by DrawObjFull.unkCA8) */
typedef struct {
    u8 heavy;           /* 0x00: (1) a weapon with its own walk */
    u8 unk1[0x43];
} WeaponMot;

/* The motion state that a temporary start must not change (0x204-0x223). */
typedef struct {
    u32 w[8];
} MotState;

extern WeaponMot D_006E5944[];
extern MotRef D_006F2780[];     /* the motions */
extern u16 D_006F26D0[];        /* ids 0x1nnn: one motion each */
extern u16 *D_006F1980[];       /* ids 0x2nnn: per weapon kind, four (by condition) each */
extern u16 D_006F2250[][4];     /* ids 0x3nnn: four (by condition) each */

/* The motion for id (0x1000s: plain, 0x2000s: by weapon and condition, 0x3000s: by
   condition; the condition is 3 when poisoned or bleeding, 0 with status 0x20). */
MotRef *func_005A3E60(DrawObjFull *o, s32 id) {
    u16 n;
    u8 cond = o->unkB9B;
    u16 *tbl;
    u16 x;

    if (o->unkBA0 & GAME(0x18, 0x8)) {
        cond = 3;
    }
    if (o->unkBA0 & GAME(0x20, 0x40)) {
        cond = 0;
    }
    x = id;
    n = x & 0xFFF;
    switch ((u16)((x & 0xF000) >> 12)) {
    default:
        return D_006F2780;
    case 1:
        return &D_006F2780[D_006F26D0[n]];
    case 2:
        if ((u16)o->unkCA8 != 0) {
            tbl = D_006F1980[D_006E5944[(u16)o->unkCA8].heavy];
        } else {
            tbl = D_006F1980[0];
        }
        return &D_006F2780[tbl[n * 4 + cond]];
    case 3:
        return &D_006F2780[D_006F2250[n][cond]];
    }
}
s32 func_005A4390(DrawObjFull *o, s16 m, f32 a, f32 b);
void func_005A4890(DrawObjFull *o, MotRef *m, f32 a, f32 b F2_ARG(s32 which));

/* Starts the motion m names directly (its id kept in unk520). */
void func_005A4880(DrawObjFull *o, f32 a, f32 b, MotRef *m) {
    o->unk520 = *(u16 *)&m->v[3];
    func_005A4890(o, m, a, b F2_ARG(0xFF));
}

/* Starts motion id on o (a and b: the blend and the start frame, it seems). */
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b) {
    MotState save;
    MotRef m;
    s16 alt;
    s32 flags = o->unkBA4;

    if ((o->unkBA0 & GAME(0x80, 0x20)) && func_005A4390(o, id, a, b) != 0) {
        return;
    }
    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9C = 3;
    }
    o->unk520 = id;
    switch (id) {
    case 0x2050:
    case 0x2051:
        if (D_006E5944[(u16)o->unkCA8].heavy == 1 && o->unkB9B < 2) {
            m = *func_005A3E60(o, (u16)id);
            func_005A4890(o, &m, a, b F2_ARG(0xFF));
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            func_005A4490(o, 0x2002, 0.0f, 10.0f);
            o->unk204[0xC] = 1;
            o->unk520 = id;
            return;
        }
        if (o->unkB9B == 1) {
            save = *(MotState *)o->unk204;
            o->unkB9B = 0;
            alt = id == 0x2050 ? 0x200C : 0x200D;
            m = *func_005A3E60(o, (u16)alt);
            func_005A4890(o, &m, a, b F2_ARG(0xFF));
            o->unkB9B = 1;
            if (((u16 *)&save)[7] == 0x82) {
                *(MotState *)o->unk204 = save;
                return;
            }
            m = *func_005A3E60(o, (u16)id);
            if (flags & 2) {
                o->unkBA4 |= 2;
            }
            func_005A4890(o, &m, a, b F2_ARG(0xFF));
            return;
        }
        m = *func_005A3E60(o, (u16)id);
        func_005A4890(o, &m, a, b F2_ARG(0xFF));
        return;
    case 0x2003:
        if (o->unkB98 == 5 && a < 1.0f && D_006E5944[(u16)o->unkCA8].heavy == 1
            && o->unkB9B < 2) {
            m = *func_005A3E60(o, (u16)id);
            func_005A4890(o, &m, 62.0f, b F2_ARG(0xFF));
            return;
        }
        break;
    }
    m = *func_005A3E60(o, (u16)id);
    func_005A4890(o, &m, a, b F2_ARG(0xFF));
}

/* A motion reference unpacked (func_005A3D10). */
typedef struct {
    s8 set;             /* 0x0: which of the character's motion sets */
    u8 unk1;
    s8 unk2;            /* 0x2: (nonzero) func_005A50F0 */
    s8 unk3;            /* 0x3: its D_006E7C30 entry */
    s8 unk4;            /* 0x4: its D_006E7C50 entry (the move per frame) */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 pad7;
    s16 frame1;         /* 0x8: layer 1's (and 2-4's) motion */
    s16 frame0;         /* 0xA: layer 0's */
} MotInfo;              /* 0xC */

/* A move: its distance and its length in frames. */
typedef struct {
    f32 v[4];
    s32 frames;         /* 0x10 */
} MotMove;

typedef struct {
    f32 v[4];
} Vec4;

extern s32 *D_006E7C30[];       /* per character */
extern MotMove **D_006E7C50[];  /* per character */
extern f32 D_0023A8E0;
void func_005A3D10(DrawObjFull *o, MotInfo *info, MotRef *m);
void func_005A50F0(DrawObjFull *o, s32 a);
s32 func_0055B6D0(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);
void func_00192500(void *anim, u16 layer);
void *memset(void *p, s32 c, u32 n);

/* Unpacks motion reference m (set 0xF: the character's own entry, m's last number on). */
void func_005A3D10(DrawObjFull *o, MotInfo *info, MotRef *m) {
    info->set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (info->set == 0xF) {
        switch (o->type) {
        case 0:
            m = &D_006F2780[(u16)m->v[3] + o->unkB98];
            info->set = (((u8 *)m)[0] & 0xF0) >> 4;
            break;
        case 1:
            m = &D_006F2780[(u16)m->v[3] + o->unk4[0]];
            break;
        }
    }
    if (o->type == 1) {
        switch (info->set) {
        case 2:
        case 0xF:
            info->set = 1;
            break;
        }
    }
    info->unk3 = (((u8 *)m)[2] & 0xF0) >> 4;
    info->unk4 = ((u8 *)m)[2] & 0xF;
    info->unk2 = ((u8 *)m)[0] & 0xF;
    info->unk5 = (((u16)m->v[2] & 0xF000) >> 8) | (((u16)m->v[3] & 0xF000) >> 12);
    info->frame1 = (u16)m->v[2] & 0xFFF;
    info->frame0 = (u16)m->v[3] & 0xFFF;
    info->unk6 = ((u8 *)m)[3];
    info->unk2 = ((info->unk2 & 0xC) << 3) | ((info->unk2 & 3) << 1);
}

DrawObjFull *func_00631920(u8 a, u8 b);

void func_00190ED0(f32 *dst, const f32 *src);

/* Copies the local matrices and scales of o's bones that motion layer layer moves into the
   second skeleton (model unk4). */
void func_005A3A70(DrawObjFull *o, u16 layer);
#ifdef NON_MATCHING   /* the call's second argument is computed later; a0/a1 swapped */
void func_005A3A70(DrawObjFull *o, u16 layer) {
    u8 i;
    Slot1468 *m;
    FlBone **src;
    FlBone **dst;

    m = (Slot1468 *)o->model;
    dst = (FlBone **)m->unk4;
    src = (FlBone **)m->unk0;
    if (*dst == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if (layer == src[i]->layer) {
            func_00190ED0(dst[i]->local[0], src[i]->local[0]);
            dst[i]->cur[0][0] = src[i]->cur[0][0];
            dst[i]->cur[0][1] = src[i]->cur[0][1];
            dst[i]->cur[0][2] = src[i]->cur[0][2];
        }
    }
}
#endif

/* Notes (0xCE0, 0xCE1) which motion set a motion comes from: the shared or own (by unkB99),
   the character's (players: +2; NPCs: 10), or another character's (0xFF and its kind). */
void func_005A3C10(DrawObjFull *o, u8 set) {
    u8 a = 0;
    u8 b = 0;
    DrawObjFull *p;

    switch (set) {
    case 0:
    case 1:
        b = (u8)o->unkB99 != 0;
        break;
    case 2:
        switch (o->type) {
        case 0:
            b = o->unkB98 + 2;
            break;
        case 1:
            b = 10;
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, 0xB24);
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 9:
    case 10:
    case 11:
        p = func_00631920(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    case 12:
    case 13:
    case 14:
        p = func_00631920(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p != NULL) {
            b = p->kind;
            a = 0xFF;
        }
        break;
    }
    o->unkCE0 = a;
    o->unkCE1 = b;
}

/* The motion set number set means for o: its own three, or those of another character. */
void *func_005A3FB0(DrawObjFull *o, s8 set) {
    void *r;
    DrawObjFull *p;

    func_005A3C10(o, set);
    switch (set) {
    case 0:
    case 1:
    case 2:
        r = o->motions[set];
        if (o->type == 1) {
            r = o->motions[1];
        }
        break;
    case 3:
    case 4:
    case 5:
        r = o->motions[(u32)(set - 3)];
        break;
    case 6:
    case 7:
    case 8:
        p = FIELD(o, DrawObjFull *, 0xB24);
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 6)];
        break;
    case 9:
    case 10:
    case 11:
        p = func_00631920(FIELD(o, u8, 0x148), FIELD(o, u8, 0x149));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 9)];
        break;
    case 12:
    case 13:
    case 14:
        p = func_00631920(FIELD(o, u8, 0x14A), FIELD(o, u8, 0x14B));
        if (p == NULL) {
            return NULL;
        }
        r = p->motions[(u32)(set - 12)];
        break;
    }
    return r;
}

/* A character's motion layer (0x20 bytes from 0x1E4; cf. objmot.c's ObjLayer). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04: the frame it ends on */
    f32 begin;          /* 0x08: the frame it began on */
    u8 unkC;
    s8 flags;           /* 0x0D: 0x80 keep (once) */
    s16 id;             /* 0x0E */
    u8 unk10[0x10];
} MotLayer;

s8 func_00192760(s32 motion, f32 *out);

/* The length (in frames, 0 or more) of motion id's layer-0 (which 0) or layer-1 (1) motion. */
#ifndef VERSION_F2
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    f32 len = 0.0f;
    u16 f;
    MotionSet *set;
    u16 *row;

    m = *func_005A3E60(o, id);
    func_005A3D10(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = func_005A3FB0(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    row = (u16 *)set + (f & 0x7FFF);
    func_00192760(set->anims[row[0x7D2] + which], &len);
    if (len < 0.0f) {
        len = 0.0f;
    }
    return len;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which) {
    u8 frame[0x60];
    s32 temp_s0;
    u16 var_s1;
    u8 *temp_v0;

    u8 *temp_v0_2;

    FIELD(frame, f32, 0x5C) = 0.0f;
    temp_v0 = (u8 *)func_005A3E60(o, id);
    FIELD((frame + 0x48), s16, 0) = (s16)FIELD(temp_v0, s16, 0);
    FIELD((frame + 0x48), s16, 2) = (s16)FIELD(temp_v0, s16, 2);
    FIELD((frame + 0x48), s16, 4) = (s16)FIELD(temp_v0, s16, 4);
    FIELD((frame + 0x48), s16, 6) = (s16)FIELD(temp_v0, s16, 6);
    func_005A3D10(o, (MotInfo *)(frame + 0x50), (MotRef *)(frame + 0x48));
    temp_s0 = which & 0xFFFF;
    switch (temp_s0) {
    case 0:
        var_s1 = FIELD(frame, u16, 0x5A);
        break;
    case 1:
        var_s1 = FIELD(frame, u16, 0x58);
        break;
    }
    temp_v0_2 = func_005A3FB0(o, FIELD(frame, s8, 0x50));
    if (temp_v0_2 == NULL) {
        return 0.0f;
    }
    func_00192760((s32)FIELD(((((FIELD(((u8 *)temp_v0_2 + ((var_s1 & 0xFFFF & 0x7FFF) * 2)), u16, 0xFA4) & 0x7FFF) + temp_s0) * 2) + temp_v0_2), u16, 4), (f32 *)(frame + 0x5C));
    if (FIELD(frame, f32, 0x5C) < 0.0f) {
        FIELD(frame, f32, 0x5C) = 0.0f;
    }
    return FIELD(frame, f32, 0x5C);
}
#endif

typedef struct {
    u8 unk0[0x1E4];
    MotLayer l[2];      /* 0x1E4 */
} MotLayers2;
#define LAYER(o, i) (((MotLayers2 *)(o))->l[i])

f32 func_00192740(s32 motion);

/* The last frame of motion id's layer-0 (which 0) or layer-1 (1) motion. */
#ifndef VERSION_F2
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which) {
    MotInfo info;
    MotRef m;
    u16 f;
    MotionSet *set;
    u16 *row;

    m = *func_005A3E60(o, id);
    func_005A3D10(o, &info, &m);
    switch (which) {
    case 0:
        f = info.frame0;
        break;
    case 1:
        f = info.frame1;
        break;
    }
    set = func_005A3FB0(o, info.set);
    if (set == NULL) {
        return 0.0f;
    }
    row = (u16 *)set + (f & 0x7FFF);
    return func_00192740(set->anims[row[0x7D2] + which]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which) {
    u8 frame[0x60];
    s32 temp_s0;
    u16 var_s1;
    u8 *temp_v0;

    u8 *temp_v0_2;

    temp_v0_2 = (u8 *)func_005A3E60(o, id);
    FIELD((frame + 0x48), s16, 0) = (s16)FIELD(temp_v0_2, s16, 0);
    FIELD((frame + 0x48), s16, 2) = (s16)FIELD(temp_v0_2, s16, 2);
    FIELD((frame + 0x48), s16, 4) = (s16)FIELD(temp_v0_2, s16, 4);
    FIELD((frame + 0x48), s16, 6) = (s16)FIELD(temp_v0_2, s16, 6);
    func_005A3D10(o, (MotInfo *)(frame + 0x50), (MotRef *)(frame + 0x48));
    temp_s0 = which & 0xFFFF;
    switch (temp_s0) {
    case 0:
        var_s1 = FIELD(frame, u16, 0x5A);
        break;
    case 1:
        var_s1 = FIELD(frame, u16, 0x58);
        break;
    }
    temp_v0 = func_005A3FB0(o, FIELD(frame, s8, 0x50));
    if (temp_v0 == NULL) {
        return 0.0f;
    }
    return func_00192740((s32)FIELD(((((FIELD(((u8 *)temp_v0 + ((var_s1 & 0xFFFF & 0x7FFF) * 2)), u16, 0xFA4) & 0x7FFF) + temp_s0) * 2) + (u8 *)temp_v0), u16, 4));
}
#endif

/* Where layer `which` is in motion id, mapped from its own frames (begin..end) onto id's
   (func_005A41B0..func_005A40D0). */
f32 func_005A42B0(DrawObjFull *o, s32 id, u16 which);
#ifdef NON_MATCHING   /* the layer's address: the original recomputes which*32 + o for end */
f32 func_005A42B0(DrawObjFull *o, s32 id, u16 which) {
    f32 end;
    f32 a;
    f32 t;
    f32 begin = LAYER(o, which).begin;
    f32 b;

    if (LAYER(o, which).frame < begin) {
        t = 0.0f;
    } else {
        t = LAYER(o, which).frame - begin;
    }
    end = LAYER(o, which).end;
    a = func_005A41B0(o, id, which);
    b = func_005A40D0(o, id, which);
    if (end - begin <= 0.0f) {
        return 0.0f;
    }
    return a + t * (b - a) / (end - begin);
}
#endif

/* Starts motion m on o: its move per frame, its layers' motions. */
void func_005A4890(DrawObjFull *o, MotRef *m, f32 a, f32 b F2_ARG(s32 which));
#ifdef NON_MATCHING   /* first draft */
void func_005A4890(DrawObjFull *o, MotRef *m, f32 a, f32 b F2_ARG(s32 which)) {
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    MotMove *mv;
    void *set;
    u32 i;
    s8 *p;

    func_005A3D10(o, &info, m);
    switch (o->type) {
    case 0:
        t50 = D_006E7C50[o->unkB98];
        t30 = D_006E7C30[o->unkB98];
        break;
    case 1:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->unk1A8 = (s32)&t30[info.unk3];
    FIELD(o, MotMove *, 0xCB8) = t50[info.unk4];
    mv = FIELD(o, MotMove *, 0xCB8);
    FIELD(o, f32, 0xCC8) = mv->v[0] - o->unk1AC[0];
    FIELD(o, f32, 0xCCC) = FIELD(o, MotMove *, 0xCB8)->v[1] - o->unk1AC[1];
    FIELD(o, f32, 0xCD0) = FIELD(o, MotMove *, 0xCB8)->v[2] - o->unk1B4[0];
    FIELD(o, u8, 0xCB2) = t50[info.unk4]->frames;
    if (FIELD(o, u8, 0xCB2) != 0) {
        FIELD(o, f32, 0xCC8) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCCC) /= (u32)FIELD(o, u8, 0xCB2);
        FIELD(o, f32, 0xCD0) /= (u32)FIELD(o, u8, 0xCB2);
    } else {
        *(Vec4 *)o->unk1AC = *(Vec4 *)FIELD(o, MotMove *, 0xCB8)->v;
    }
    for (i = 0; i < 2; i++) {
        p = &FIELD(o, s8, 0x1F1 + i * 0x20);
        if (*p & 0x80) {
            *p &= 0x7F;
        } else {
            switch (i) {
            case 0:
                if (info.frame0 != 0) {
                    *p = 0;
                }
                break;
            case 1:
                if (info.frame1 != 0) {
                    *p = 0;
                }
                break;
            default:
                *p = 0;
                break;
            }
        }
    }
    if (info.unk2 != 0) {
        func_005A50F0(o, info.unk2);
    }
    set = func_005A3FB0(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == 0 && (o->unkCE2 & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->unkBA4 & 2) {
        o->unkBA4 &= ~2;
        b = 0.0f;
    }
    func_0055B6D0(o, set, info.frame1, 1, info.frame1 != 0 ? a : FIELD(o, f32, 0x204), b);
    func_0055B6D0(o, set, info.frame0, 0, info.frame0 != 0 ? a : FIELD(o, f32, 0x1E4), b);
    FIELD(o, s16, 0x212) = info.frame1;
    FIELD(o, s16, 0x1F2) = info.frame0;
    func_00192500(FIELD(o->model, void *, 0x820), 2);
    func_00192500(FIELD(o->model, void *, 0x820), 3);
    func_00192500(FIELD(o->model, void *, 0x820), 4);
    memset(&FIELD(o, u8, 0x224), 0, 0x20);
    memset(&FIELD(o, u8, 0x244), 0, 0x20);
    memset(&FIELD(o, u8, 0x264), 0, 0x20);
    func_0055B6D0(o, set, info.frame1, 2, a, b);
    func_0055B6D0(o, set, info.frame1, 3, a, b);
    func_0055B6D0(o, set, info.frame1, 4, a, b);
    if (o->type == 0) {
        o->unkCE3 = o->unkB99 != 0 ? info.unk6 : info.unk5;
        o->unkCE2 = 0;
    }
}
#endif

s32 func_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
u16 func_001ADEF0(s32 n);
void func_001B7410(DrawObjFull *o, s8 se F2_ARG(s32 bone));
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B71C0(DrawObjFull *o, s32 se);
void func_001B7310(DrawObjFull *o, u16 se);
void *func_00543800(void *owner, void *fn);
void func_005A81A0(void);
void func_00565B30(DrawObjFull *o, s32 a);
void func_005A9960(DrawObjFull *o, u8 a, s32 b);
void func_005521B0(DrawObjFull *o, void *a, void *b, u8 c);
void func_00682090(DrawObjFull *o, s32 a);

void func_001B6FD0(f32 *pos, s32 a);
void func_0056E7D0(DrawObjFull *o, f32 speed);

/* Motion events: each fires when layer 1's (0's for func_00565820) motion passes frame. */

/* A footstep: sound se, then one of 12/13. */
void func_00565790(s32 frame, DrawObjFull *o, s32 se, f32 speed F2_ARG(s32 bone)) {
    if (func_00543460(o, 1, frame, speed)) {
        func_001B7410(o, se F2_ARG(0));
        func_001B7250(o, (func_001ADEF0(1) & 0xFFFF) % 2 + 12);
    }
}

void func_00565820(s32 frame, DrawObjFull *o, s32 se, f32 speed F2_ARG(s32 bone)) {
    if (func_00543460(o, 0, frame, speed)) {
        func_001B7410(o, se F2_ARG(0));
        func_001B7250(o, (func_001ADEF0(1) & 0xFFFF) % 2 + 12);
    }
}

/* Sound base (or one of the n from it). */
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            func_001B7250(o, (u16)base + (u16)func_001ADEF0(1) % (u16)n);
        } else {
            func_001B7250(o, (u16)base);
        }
    }
}

void func_00565950(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        if (n != 0) {
            func_001B71C0(o, (u16)base + (u16)func_001ADEF0(1) % (u16)n);
        } else {
            func_001B71C0(o, (u16)base);
        }
    }
}

void func_005659F0(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        func_001B7310(o, se);
    }
}

/* The weapon in hand's effect (func_005A81A0's) gets its timer set. */
void func_00565A50(s32 frame, DrawObjFull *o, f32 speed) {
    s16 *p;

    if (func_00543460(o, 1, frame, speed) && o->unkC7C != 0
        && (p = func_00543800(o, func_005A81A0)) != NULL) {
        p[6] = D_00306590.unkC ? 0x20 : 0x40;
    }
}

void func_00565BC0(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        func_00565B30(o, a);
    }
}

/* The hit of an attack (what: 0 by b, 1 the weapon's, 2 a thrust, 3 flag only). */
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed) {
    u8 k;

    if (func_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 1:
            k = D_006E5944[(u16)o->unkCA8].unk1[1];
            o->unkF4[0x115 - 0xF4] &= ~1;
            func_005A9960(o, k, 0);
            break;
        case 2:
            o->unkF4[0x115 - 0xF4] &= ~1;
            func_005521B0(o, (u8 *)o + 0x50, o->unk38, o->unkC7C);
            break;
        case 3:
            o->unkF4[0x115 - 0xF4] |= 1;
            break;
        case 0:
            o->unkF4[0x115 - 0xF4] &= ~1;
            func_005A9960(o, b, 0);
            break;
        }
    }
}

/* Effect events: 0 a muzzle (D_006D5C40[c]'s offset from bone b), 1 ..., 2 at its feet,
   3/6 by b, 4/5 the weapon in hand's. */
typedef struct {
    f32 ry;
    f32 rx;
    f32 dy;
    f32 ofs[3];
} MuzzleDef;            /* 0x18 */

typedef struct {
    u8 unk0[0x1C];
    u8 *obj;            /* 0x1C */
    u8 unk20[0x3C - 0x20];
} HeldItem;

extern MuzzleDef D_006D5C40[];
extern HeldItem D_003967D0[];
void func_0018F830(f32 x, f32 y, f32 z, Mat44 *m);
void func_0018F7C0(Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_00190CD0(Mat44 *a, const Mat44 *b);
void func_00190F00(Mat44 *dst, void *src);
void func_005AC3D0(s32 a, Mat44 *m, f32 *pos, s32 b);
void func_005AC6E0(DrawObjFull *o);
void func_0062CDA0(DrawObjFull *o);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_00556AE0(f32 *pos);
void func_0055E400(DrawObjFull *o, void *mtx, s32 n);
void *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00622590(void *e);

#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    Mat44 **bones = (Mat44 **)((u8 *)o->model + 0x820);
    u8 *obj;
    u32 *e;
    Mat44 m;
    f32 pos[4];

    if (func_00543460(o, 1, frame, speed)) {
        switch ((u16)a) {
        case 0:
            if ((u8)D_0048BF60.unk60 != 0 && o->type == 2 && o->kind == 1) {
                b = 0x12;
            }
            func_0018F7C0(&m);
            c = (u16)c;
            func_0018FCA0(D_006D5C40[c].rx, D_006D5C40[c].ry, 0.0f, &m);
            m.m[3][0] = D_006D5C40[c].ofs[0];
            m.m[3][1] = D_006D5C40[c].ofs[1];
            m.m[3][2] = D_006D5C40[c].ofs[2] + D_006D5C40[c].dy;
            func_00190CD0(&m, bones[(u16)b]);
            func_0018FAB0(pos, &m);
            func_0018F830(1.0f, 1.0f, 1.0f, &m);
            func_005AC3D0(0, &m, pos, 1);
            func_005AC6E0(o);
            return;
        case 1:
            o->unkBA0 |= 0x80000000;
            func_0062CDA0(o);
            break;
        case 6:
            if (D_00306590.unk1A == 0x23) {
                func_005B8FB0(o, (u16)b);
            }
            break;
        case 3:
            func_005B93D0(o, (u16)b);
            break;
        case 2:
            func_00556AE0(o->unk38);
            break;
        case 4:
            if (D_003967D0[o->unkC7C].obj != NULL) {
                func_0055E400(o, D_003967D0[o->unkC7C].obj + 0x1C0, o->unkCA8 - 1);
            }
            break;
        case 5:
            obj = D_003967D0[o->unkC7C].obj;
            if (obj != NULL) {
                func_0018F7C0(&m);
                func_00190F00(&m, (u8 *)o + 0x50);
                e = func_00620DB0(&m, pos, 0xFF, (u16)b, 0, 0x1A193, func_00622590);
                if (e != NULL) {
                    e[9] = (u32)o;
                    e[10] = (u32)obj;
                }
            }
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern void *D_003967EC[][15];
extern u8 D_006D5C44[];
extern u8 D_006D5C48[];
extern u8 D_006D5C4C[];
extern u8 D_006D5C50[];
extern u8 D_006D5C54[];
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
void func_005AEF10(DrawObjFull *o, f32 *pos);

void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed) {
    u8 frame[0xB0];
    Obj250L *temp_v0;
    s32 temp_s1;
    s32 var_s3;
    u32 temp_v1;
    u8 *temp_s2;
    u8 *temp_s1_2;

    u8 *temp_v1_2;

    var_s3 = b;
    temp_s2 = &o->model->unk0[0x820];
    temp_v1 = a & 0xFFFF;
    if (func_00543460(o, 1, (f32)frame_, speed) == 0) {
        return;
    }
    if (temp_v1 >= 9) {
        return;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 6: goto swNone_6;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 8: goto swNone_8;
    case 7: goto swNone_7;
    }
swNone_0:;
    if ((u8)D_0048BF60.unk60 == 0) {
        func_0018F7C0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        temp_s1 = (c & 0xFFFF) * 0x18;
        func_0018FCA0(FIELD((D_006D5C44 + temp_s1), f32, 0), FIELD(((u8 *)D_006D5C40 + temp_s1), f32, 0), 0.0f, (Mat44 *)(frame + 0x60));
        FIELD(frame, Mat44, 0x60).m[3][0] = FIELD((D_006D5C4C + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][1] = FIELD((D_006D5C50 + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][2] = FIELD((D_006D5C54 + temp_s1), f32, 0) + FIELD((D_006D5C48 + temp_s1), f32, 0);
        func_00190CD0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (const Mat44 *)(FIELD((temp_s2 + ((var_s3 & 0xFFFF) * 4)), f32 *, 0)));
        func_0018FAB0((f32 *)(frame + 0xA0), (const Mat44 *)(frame + 0x60));
        func_0018F830(1.0f, 1.0f, 1.0f, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        func_005AC3D0(NULL, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (f32 *)(frame + 0xA0), 1);
        func_005AC6E0(o);
        return;
    }
    if (o->type != 2) {
        func_0018F7C0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        temp_s1 = (c & 0xFFFF) * 0x18;
        func_0018FCA0(FIELD((D_006D5C44 + temp_s1), f32, 0), FIELD(((u8 *)D_006D5C40 + temp_s1), f32, 0), 0.0f, (Mat44 *)(frame + 0x60));
        FIELD(frame, Mat44, 0x60).m[3][0] = FIELD((D_006D5C4C + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][1] = FIELD((D_006D5C50 + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][2] = FIELD((D_006D5C54 + temp_s1), f32, 0) + FIELD((D_006D5C48 + temp_s1), f32, 0);
        func_00190CD0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (const Mat44 *)(FIELD((temp_s2 + ((var_s3 & 0xFFFF) * 4)), f32 *, 0)));
        func_0018FAB0((f32 *)(frame + 0xA0), (const Mat44 *)(frame + 0x60));
        func_0018F830(1.0f, 1.0f, 1.0f, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        func_005AC3D0(NULL, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (f32 *)(frame + 0xA0), 1);
        func_005AC6E0(o);
        return;
    }
    if (o->kind != 1) {
        func_0018F7C0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        temp_s1 = (c & 0xFFFF) * 0x18;
        func_0018FCA0(FIELD((D_006D5C44 + temp_s1), f32, 0), FIELD(((u8 *)D_006D5C40 + temp_s1), f32, 0), 0.0f, (Mat44 *)(frame + 0x60));
        FIELD(frame, Mat44, 0x60).m[3][0] = FIELD((D_006D5C4C + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][1] = FIELD((D_006D5C50 + temp_s1), f32, 0);
        FIELD(frame, Mat44, 0x60).m[3][2] = FIELD((D_006D5C54 + temp_s1), f32, 0) + FIELD((D_006D5C48 + temp_s1), f32, 0);
        func_00190CD0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (const Mat44 *)(FIELD((temp_s2 + ((var_s3 & 0xFFFF) * 4)), f32 *, 0)));
        func_0018FAB0((f32 *)(frame + 0xA0), (const Mat44 *)(frame + 0x60));
        func_0018F830(1.0f, 1.0f, 1.0f, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
        func_005AC3D0(NULL, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (f32 *)(frame + 0xA0), 1);
        func_005AC6E0(o);
        return;
    }
    var_s3 = 0x12;
    func_0018F7C0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
    temp_s1 = (c & 0xFFFF) * 0x18;
    func_0018FCA0(FIELD((D_006D5C44 + temp_s1), f32, 0), FIELD(((u8 *)D_006D5C40 + temp_s1), f32, 0), 0.0f, (Mat44 *)(frame + 0x60));
    FIELD(frame, Mat44, 0x60).m[3][0] = FIELD((D_006D5C4C + temp_s1), f32, 0);
    FIELD(frame, Mat44, 0x60).m[3][1] = FIELD((D_006D5C50 + temp_s1), f32, 0);
    FIELD(frame, Mat44, 0x60).m[3][2] = FIELD((D_006D5C54 + temp_s1), f32, 0) + FIELD((D_006D5C48 + temp_s1), f32, 0);
    func_00190CD0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (const Mat44 *)(FIELD((temp_s2 + ((var_s3 & 0xFFFF) * 4)), f32 *, 0)));
    func_0018FAB0((f32 *)(frame + 0xA0), (const Mat44 *)(frame + 0x60));
    func_0018F830(1.0f, 1.0f, 1.0f, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
    func_005AC3D0(NULL, (Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]), (f32 *)(frame + 0xA0), 1);
    func_005AC6E0(o);
    return;
swNone_1:;
    o->unkBA0 |= 0x80000000;
    func_0062CDA0(o);
    return;
swNone_6:;
    if (D_00306590.unk1A != 0x1B) {
        return;
    }
    if (D_00306590.unk1C != 0xF) {
        return;
    }
    func_005B8FB0(o, var_s3 & 0xFFFF);
    return;
swNone_3:;
    func_005B93D0(o, var_s3 & 0xFFFF);
    return;
swNone_4:;
    temp_v1_2 = *D_003967EC[o->unkC7C];
    if (temp_v1_2 == NULL) {
        return;
    }
    func_0055E400(o, (f32 *)((u8 *)temp_v1_2 + 0x1C0), (u16)o->unkCA8 - 1);
    return;
swNone_5:;
    temp_s1_2 = *D_003967EC[o->unkC7C];
    if (temp_s1_2 == NULL) {
        return;
    }
    func_0018F7C0((Mat44 *)(FIELD(frame, Mat44, 0x60).m[0]));
    func_00190F00((Mat44 *)(frame + 0x60), (Mat44 *) o->unk50);
    temp_v0 = func_00620DB0((Mat44 *)(frame + 0x60), (f32 *)(frame + 0xA0), 0xFF, var_s3 & 0xFFFF, 0, 0x1A193, func_00622590);
    if (temp_v0 == NULL) {
        return;
    }
    temp_v0->target = o;
    temp_v0->from = temp_s1_2;
    return;
swNone_8:;
    F2_func_005B3D10((u8 *) o, (u8 *) *D_003967EC[o->unkC7C]);
    return;
swNone_7:;
    func_005AEF10(o, o->unk38);
    return;
}
#endif
#endif

void func_00566090(s32 frame, DrawObjFull *o, s32 what, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        switch ((u16)what) {
        case 0:
        case 1:
            break;
        case 5:
            if (o->unkBA4 & 0x100000) {
                func_00682090(o, 0);
                o->unkBA4 &= ~0x100000;
            }
            break;
        case 2:
            func_00682090(o, 1);
            break;
        case 3:
            func_00682090(o, 2);
            break;
        case 4:
            func_00682090(o, 3);
            break;
        }
    }
}

void func_00565C20(s32 frame, DrawObjFull *o, s32 a, f32 speed) {
    if (func_00543460(o, 1, frame, speed)) {
        func_001B6FD0(o->unk38, a);
    }
}

/* The motion events (sounds, effects, steps at given frames) of the players' own motions:
   by layer 0's motion (0x1F2) and then layer 1's (0x212); the rest in func_0056E7D0. */
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
extern u8 D_006E5940[];         /* (WeaponMot entries, flags first) */

void func_005661C0(DrawObjFull *o, f32 speed);
#ifdef NON_MATCHING   /* a transliteration of the original's compare chains (4256 instructions) */
void func_005661C0(DrawObjFull *o, f32 speed) {
    s32 v0, v1, a0, a2, a3, t0, c;
    f32 f12 = speed;
    f32 f20;

    v0 = 379;
    v1 = *(u16 *)((u8 *)o + 498);
    c = v1 == v0;
    f20 = f12;
    if (c) goto L00566428;
    v0 = 378;
    c = v1 == v0;
    a0 = 18;
    if (c) goto L00566400;
    v0 = 176;
    c = v1 == v0;
    a0 = 25;
    if (c) goto L005663D8;
    v0 = 175;
    c = v1 == v0;
    a0 = 1;
    if (c) goto L005663B0;
    v0 = 167;
    c = v1 == v0;
    a0 = 36;
    if (c) goto L00566388;
    v0 = 166;
    c = v1 == v0;
    a0 = 30;
    if (c) goto L00566360;
    v0 = 165;
    c = v1 == v0;
    a0 = 40;
    if (c) goto L00566338;
    v0 = 164;
    c = v1 == v0;
    a0 = 18;
    if (c) goto L00566310;
    v0 = 163;
    c = v1 == v0;
    a0 = 24;
    if (c) goto L005662E8;
    v0 = 162;
    c = v1 == v0;
    a0 = 24;
    if (c) goto L005662C0;
    v0 = 161;
    c = v1 == v0;
    a0 = 14;
    if (c) goto L00566298;
    v0 = 160;
    c = v1 == v0;
    a0 = 14;
    if (c) goto L00566270;
    v0 = *(u16 *)((u8 *)o + 530);
    goto L00566450;
L00566270:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566298:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L005662C0:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L005662E8:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566310:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566338:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566360:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 62;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566388:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L005663B0:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 31;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L005663D8:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 65;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566400:;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056644C;
L00566428:;
    a0 = 4;
    a2 = 0;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 10;
    a2 = 0;
    f12 = f20;
    func_00565820(a0, o, (s8)a2, f12 F2_ARG(0));
L0056644C:;
    v0 = *(u16 *)((u8 *)o + 530);
L00566450:;
    v1 = 403;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L0056A3F0;
    v1 = 402;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L0056A380;
    v1 = 401;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L0056A364;
    v1 = 400;
    c = v0 == v1;
    if (c) goto L0056A420;
    v1 = 398;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L0056A330;
    v1 = 397;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L0056A2E4;
    v1 = 926;
    c = v0 == v1;
    a0 = 4;
    if (c) goto L0056A2CC;
    v1 = 923;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L0056A298;
    v1 = 922;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L0056A264;
    v1 = 921;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L0056A248;
    v1 = 186;
    c = v0 == v1;
    a0 = 200;
    if (c) goto L0056A21C;
    v1 = 178;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L0056A1C8;
    v1 = 170;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L0056A174;
    v1 = 151;
    c = v0 == v1;
    a0 = 76;
    if (c) goto L0056A134;
    v1 = 902;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L0056A0C8;
    v1 = 899;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L0056A0AC;
    v1 = 898;
    c = v0 == v1;
    a0 = 13;
    if (c) goto L0056A06C;
    v1 = 897;
    c = v0 == v1;
    a0 = 215;
    if (c) goto L0056A018;
    v1 = 896;
    c = v0 == v1;
    a0 = 340;
    if (c) goto L00569FD4;
    v1 = 895;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00569FB8;
    v1 = 891;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00569F9C;
    v1 = 890;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00569F30;
    v1 = 889;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L00569EA0;
    v1 = 868;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00569DE8;
    v1 = 782;
    c = v0 == v1;
    a0 = 334;
    if (c) goto L00569DA4;
    v1 = 779;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00569D8C;
    v1 = 778;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L00569D24;
    v1 = 777;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L00569CBC;
    v1 = 776;
    c = v0 == v1;
    a0 = 38;
    if (c) goto L00569C7C;
    v1 = 775;
    c = v0 == v1;
    a0 = 38;
    if (c) goto L00569C3C;
    v1 = 774;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00569BFC;
    v1 = 773;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00569BBC;
    v1 = 771;
    c = v0 == v1;
    a0 = 38;
    if (c) goto L00569B90;
    v1 = 770;
    c = v0 == v1;
    a0 = 38;
    if (c) goto L00569B64;
    v1 = 735;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00569B38;
    v1 = 734;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L00569B0C;
    v1 = 733;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00569ACC;
    v1 = 729;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00569A78;
    v1 = 728;
    c = v0 == v1;
    a0 = 38;
    if (c) goto L005699FC;
    v1 = 727;
    c = v0 == v1;
    a0 = 48;
    if (c) goto L005699A8;
    v1 = 726;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L00569990;
    v1 = 725;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00569950;
    v1 = 619;
    c = v0 == v1;
    a0 = 58;
    if (c) goto L00569938;
    v1 = 617;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L005698F8;
    v1 = 616;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L005698E0;
    v1 = 614;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L005698A0;
    v1 = 611;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00569860;
    v1 = 607;
    c = v0 == v1;
    a0 = 24;
    if (c) goto L00569834;
    v1 = 606;
    c = v0 == v1;
    a0 = 52;
    if (c) goto L00569808;
    v1 = 605;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L005697DC;
    v1 = 604;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00569764;
    v1 = 603;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L005696EC;
    v1 = 602;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L00569674;
    v1 = 601;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L00569648;
    v1 = 600;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L0056961C;
    v1 = 598;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00569588;
    v1 = 597;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00569510;
    v1 = 596;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00569498;
    v1 = 590;
    c = v0 == v1;
    a0 = 2;
    if (c) goto L005693EC;
    v1 = 589;
    c = v0 == v1;
    a0 = 54;
    if (c) goto L00569374;
    v1 = 587;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00569348;
    v1 = 586;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L0056931C;
    v1 = 585;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L005692B4;
    v1 = 584;
    c = v0 == v1;
    a0 = 22;
    if (c) goto L00569288;
    v1 = 583;
    c = v0 == v1;
    a0 = 54;
    if (c) goto L00569234;
    v1 = 582;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00569208;
    v1 = 737;
    c = v0 == v1;
    a0 = 24;
    if (c) goto L005691C8;
    v1 = 567;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L00569138;
    v1 = 566;
    c = v0 == v1;
    a0 = 96;
    if (c) goto L00569120;
    v1 = 565;
    c = v0 == v1;
    a0 = 267;
    if (c) goto L005690E0;
    v1 = 564;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L0056900C;
    v1 = 558;
    c = v0 == v1;
    a0 = 66;
    if (c) goto L00568FF4;
    v1 = 554;
    c = v0 == v1;
    a0 = 13;
    if (c) goto L00568FDC;
    v1 = 553;
    c = v0 == v1;
    a0 = 92;
    if (c) goto L00568FC4;
    v1 = 547;
    c = v0 == v1;
    a0 = 94;
    if (c) goto L00568F98;
    v1 = 546;
    c = v0 == v1;
    a0 = 102;
    if (c) goto L00568F54;
    v1 = 542;
    c = v0 == v1;
    a0 = 113;
    if (c) goto L00568F28;
    v1 = 541;
    c = v0 == v1;
    a0 = 35;
    if (c) goto L00568EFC;
    v1 = 540;
    c = v0 == v1;
    a0 = 7;
    if (c) goto L00568ED0;
    v1 = 539;
    c = v0 == v1;
    a0 = 47;
    if (c) goto L00568EA4;
    v1 = 538;
    c = v0 == v1;
    a0 = 54;
    if (c) goto L00568E78;
    v1 = 534;
    c = v0 == v1;
    a0 = 6;
    if (c) goto L00568E34;
    v1 = 533;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00568E08;
    v1 = 532;
    c = v0 == v1;
    a0 = 6;
    if (c) goto L00568DDC;
    v1 = 531;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L00568D98;
    v1 = 530;
    c = v0 == v1;
    a0 = 2;
    if (c) goto L00568D6C;
    v1 = 529;
    c = v0 == v1;
    a0 = 44;
    if (c) goto L00568D40;
    v1 = 528;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00568CFC;
    v1 = 527;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L00568CB8;
    v1 = 526;
    c = v0 == v1;
    a0 = 2;
    if (c) goto L00568C74;
    v1 = 525;
    c = v0 == v1;
    a0 = 11;
    if (c) goto L00568C30;
    v1 = 524;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L00568BEC;
    v1 = 523;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00568BA8;
    v1 = 522;
    c = v0 == v1;
    a0 = 6;
    if (c) goto L00568B64;
    v1 = 521;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00568B38;
    v1 = 520;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00568B0C;
    v1 = 519;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00568AC8;
    v1 = 518;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00568A9C;
    v1 = 517;
    c = v0 == v1;
    a0 = 4;
    if (c) goto L00568A70;
    v1 = 513;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00568A1C;
    v1 = 512;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L005689C8;
    v1 = 511;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L00568988;
    v1 = 507;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L00568948;
    v1 = 505;
    c = v0 == v1;
    a0 = 24;
    if (c) goto L00568908;
    v1 = 849;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L005688C8;
    v1 = 848;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L0056889C;
    v1 = 846;
    c = v0 == v1;
    a0 = 22;
    if (c) goto L00568870;
    v1 = 841;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00568830;
    v1 = 840;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L00568804;
    v1 = 838;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L005687D8;
    v1 = 282;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L005687AC;
    v1 = 281;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00568780;
    v1 = 279;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L0056871C;
    v1 = 278;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L005686B8;
    v1 = 277;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L00568654;
    v1 = 272;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00568638;
    v1 = 271;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L0056861C;
    v1 = 270;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00568600;
    v1 = 269;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L005685E8;
    v1 = 268;
    c = v0 == v1;
    a0 = 22;
    if (c) goto L005685D0;
    v1 = 266;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L0056856C;
    v1 = 265;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L00568508;
    v1 = 264;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L005684A4;
    v1 = 236;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L00568478;
    v1 = 235;
    c = v0 == v1;
    a0 = 13;
    if (c) goto L0056844C;
    v1 = 477;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00568420;
    v1 = 476;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L005683F4;
    v1 = 475;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00568374;
    v1 = 473;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00568348;
    v1 = 472;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L0056831C;
    v1 = 471;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L005682F0;
    v1 = 469;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L005682C4;
    v1 = 467;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00568298;
    v1 = 466;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L0056826C;
    v1 = 464;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00568240;
    v1 = 460;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L00568214;
    v1 = 459;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L005681E8;
    v1 = 458;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L005681BC;
    v1 = 457;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L00568190;
    v1 = 452;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00568164;
    v1 = 449;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00568138;
    v1 = 436;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L0056810C;
    v1 = 435;
    c = v0 == v1;
    a0 = 14;
    if (c) goto L005680E0;
    v1 = 434;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L005680C8;
    v1 = 433;
    c = v0 == v1;
    a0 = 34;
    if (c) goto L005680B0;
    v1 = 428;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00568084;
    v1 = 425;
    c = v0 == v1;
    a0 = 22;
    if (c) goto L0056806C;
    v1 = 423;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00568050;
    v1 = 422;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L0056801C;
    v1 = 421;
    c = v0 == v1;
    a0 = 30;
    if (c) goto L00567FF0;
    v1 = 420;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00567FC4;
    v1 = 419;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L00567F98;
    v1 = 418;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L00567F6C;
    v1 = 413;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00567F40;
    v1 = 417;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L00567F08;
    v1 = 415;
    c = v0 == v1;
    v1 = 412;
    if (c) goto L00567F04;
    c = v0 == v1;
    if (c) goto L00567F04;
    v1 = 410;
    c = v0 == v1;
    a0 = 22;
    if (c) goto L00567EEC;
    v1 = 381;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00567ED4;
    v1 = 372;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00567EBC;
    v1 = 370;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00567EA4;
    v1 = 361;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00567E64;
    v1 = 357;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00567E38;
    v1 = 352;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L00567E20;
    v1 = 349;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00567E08;
    v1 = 348;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00567DF0;
    v1 = 347;
    c = v0 == v1;
    v1 = 346;
    if (c) goto L00567DAC;
    c = v0 == v1;
    if (c) goto L00567DAC;
    v1 = 345;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00567D94;
    v1 = 344;
    c = v0 == v1;
    a0 = 36;
    if (c) goto L00567D7C;
    v1 = 343;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L00567D00;
    v1 = 342;
    c = v0 == v1;
    a0 = 84;
    if (c) goto L00567CAC;
    v1 = 341;
    c = v0 == v1;
    a0 = 60;
    if (c) goto L00567C58;
    v1 = 340;
    c = v0 == v1;
    a0 = 42;
    if (c) goto L00567C18;
    v1 = 286;
    c = v0 == v1;
    a0 = 58;
    if (c) goto L00567BB8;
    v1 = 237;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00567B78;
    v1 = 233;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00567B04;
    v1 = 232;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L00567A88;
    v1 = 231;
    c = v0 == v1;
    a0 = 2;
    if (c) goto L00567A20;
    v1 = 227;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00567A08;
    v1 = 253;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L005679D4;
    v1 = 252;
    c = v0 == v1;
    a0 = 18;
    if (c) goto L005679A0;
    v1 = 215;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00567958;
    v1 = 213;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00567940;
    v1 = 194;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00567914;
    v1 = 193;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L005678E8;
    v1 = 192;
    c = v0 == v1;
    a0 = 50;
    if (c) goto L005678D0;
    v1 = 191;
    c = v0 == v1;
    a0 = 46;
    if (c) goto L005678B8;
    v1 = 190;
    c = v0 == v1;
    a0 = 55;
    if (c) goto L00567864;
    v1 = 189;
    c = v0 == v1;
    a0 = 6;
    if (c) goto L00567810;
    v1 = 188;
    c = v0 == v1;
    a0 = 44;
    if (c) goto L005677F8;
    v1 = 185;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L005677CC;
    v1 = 177;
    c = v0 == v1;
    a0 = 20;
    if (c) goto L00567778;
    v1 = 174;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00567724;
    v1 = 173;
    c = v0 == v1;
    a0 = 39;
    if (c) goto L005676D0;
    v1 = 172;
    c = v0 == v1;
    a0 = 29;
    if (c) goto L005676A4;
    v1 = 169;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L00567650;
    v1 = 159;
    c = v0 == v1;
    v1 = 156;
    if (c) goto L0056A41C;
    c = v0 == v1;
    if (c) goto L0056A41C;
    v1 = 154;
    c = v0 == v1;
    a0 = 126;
    if (c) goto L005675F4;
    v1 = 153;
    c = v0 == v1;
    a0 = 92;
    if (c) goto L005675C8;
    v1 = 149;
    c = v0 == v1;
    a0 = 32;
    if (c) goto L0056759C;
    v1 = 143;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L0056756C;
    v1 = 142;
    c = v0 == v1;
    a0 = 80;
    if (c) goto L0056753C;
    v1 = 141;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00567510;
    v1 = 146;
    c = v0 == v1;
    a0 = 42;
    if (c) goto L005674E4;
    v1 = 139;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L005674B4;
    v1 = 138;
    c = v0 == v1;
    a0 = 40;
    if (c) goto L00567484;
    v1 = 137;
    c = v0 == v1;
    a0 = 48;
    if (c) goto L00567418;
    v1 = 136;
    c = v0 == v1;
    a0 = 42;
    if (c) goto L005673D4;
    v1 = 135;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00567368;
    v1 = 134;
    c = v0 == v1;
    a0 = 12;
    if (c) goto L00567350;
    v1 = 133;
    c = v0 == v1;
    a0 = 10;
    if (c) goto L00567338;
    v1 = 132;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L0056731C;
    v1 = 131;
    c = v0 == v1;
    a0 = 64;
    if (c) goto L00567300;
    v1 = 127;
    c = v0 == v1;
    a0 = 0;
    if (c) goto L005672D4;
    v1 = 126;
    c = v0 == v1;
    a0 = 16;
    if (c) goto L00567210;
    v1 = 125;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L005671AC;
    v1 = 124;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00567148;
    v1 = 104;
    c = v0 == v1;
    a0 = 8;
    if (c) goto L0056711C;
    v1 = 103;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00567018;
    v1 = 102;
    c = v0 == v1;
    a0 = 28;
    if (c) goto L00566F54;
    v1 = 101;
    c = v0 == v1;
    a0 = 26;
    if (c) goto L00566EC0;
    goto L0056A41C;
L00566EC0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 116;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 26;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 70;
    a2 = 6;
    a3 = 130;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 116;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L00566F54:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 114;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 160;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 28;
    a2 = 6;
    a3 = 65;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 70;
    a2 = 6;
    a3 = 66;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 114;
    a2 = 6;
    a3 = 65;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 160;
    a2 = 6;
    a3 = 66;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L00567018:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 130;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    v0 = *(u8 *)((u8 *)o + 2);
    c = v0 != 0;
    a0 = 88;
    if (c) goto L00567090;
    a0 = 88;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 26;
    goto L005670A8;
L00567090:;
    a2 = 0;
    a3 = 5;
    f12 = f20;
    func_00565950(a0, o, a2, a3, f12);
    a0 = 26;
L005670A8:;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 60;
    a2 = 6;
    a3 = 130;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 96;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 130;
    a2 = 6;
    a3 = a0;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L0056711C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 24;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567148:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 86;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 28;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 86;
    a2 = 6;
    a3 = 130;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L005671AC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 26;
    a2 = 6;
    a3 = 129;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 50;
    a2 = 6;
    a3 = 130;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L00567210:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 102;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 150;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 16;
    a2 = 6;
    a3 = 65;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 60;
    a2 = 6;
    a3 = 66;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 102;
    a2 = 6;
    a3 = 65;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 150;
    a2 = 6;
    a3 = 66;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056A41C;
L005672D4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 20;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567300:;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056731C:;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567338:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567350:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567368:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 82;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 92;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 104;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005673D4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 44;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 112;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567418:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 76;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 108;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 88;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 126;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567484:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005674B4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005674E4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 76;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567510:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 22;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056753C:;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056756C:;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 10;
    a2 = 2;
    a3 = a0;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056759C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005675C8:;
    a2 = 2;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 186;
    a2 = 2;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005675F4:;
    a2 = 2;
    a3 = 0;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 48;
    a2 = 2;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 94;
    a2 = 2;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 126;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567650:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 24;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 98;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 126;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005676A4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005676D0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 113;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 150;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567724:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 104;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 141;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567778:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 122;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 140;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005677CC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005677F8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567810:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 51;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 134;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567864:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 82;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 134;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 163;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005678B8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005678D0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005678E8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 94;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567914:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 134;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567940:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567958:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 18;
    a2 = 1;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 18;
    a2 = 0;
    a3 = 0;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005679A0:;
    a2 = 1;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 18;
    a2 = 0;
    a3 = 0;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005679D4:;
    a2 = 1;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 18;
    a2 = 0;
    a3 = 0;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567A08:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567A20:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 41;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 73;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 116;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 190;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567A88:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 24;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 104;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 133;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 165;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 196;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567B04:;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 20;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 10;
    a2 = 1;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 24;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567B78:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 30;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567BB8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 18;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 0;
    a3 = 126;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 22;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567C18:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 122;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567C58:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 106;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 138;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567CAC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 110;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 138;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 178;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567D00:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 92;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 112;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 132;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 158;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 184;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567D7C:;
    a2 = 0;
    f12 = f20;
    func_00565BC0(a0, o, a2, f12);
    goto L0056A41C;
L00567D94:;
    a2 = 0;
    f12 = f20;
    func_00565BC0(a0, o, a2, f12);
    goto L0056A41C;
L00567DAC:;
    v1 = *(u8 *)((u8 *)o + 1359);
    v0 = 57;
    c = v1 != v0;
    a0 = 1;
    if (c) goto L0056A41C;
    a2 = 0;
    a3 = 200;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 100;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567DF0:;
    a2 = 0;
    f12 = f20;
    func_00565BC0(a0, o, a2, f12);
    goto L0056A41C;
L00567E08:;
    a2 = 0;
    f12 = f20;
    func_00565BC0(a0, o, a2, f12);
    goto L0056A41C;
L00567E20:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567E38:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567E64:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567EA4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567EBC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567ED4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567EEC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567F04:;
    a0 = 40;
L00567F08:;
    a2 = 4;
    a3 = 0;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 40;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00567F40:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 28;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567F6C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 48;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567F98:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567FC4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00567FF0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056801C:;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00566090(a0, o, a2, f12);
    a0 = 14;
    a2 = 0;
    a3 = 2;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568050:;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056806C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568084:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 28;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005680B0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005680C8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005680E0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056810C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 68;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568138:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 22;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568164:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 28;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568190:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005681BC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005681E8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568214:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568240:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 24;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056826C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568298:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005682C4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005682F0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056831C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568348:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568374:;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00566090(a0, o, a2, f12);
    a0 = 0;
    a2 = 5;
    a3 = 29;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 16;
    a2 = 0;
    a3 = 2;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 56;
    a2 = 0;
    a3 = 3;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 98;
    a2 = 0;
    a3 = 24;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005683F4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568420:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056844C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 31;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568478:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005684A4:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 22;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568508:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 22;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056856C:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 22;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L005685D0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005685E8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568600:;
    a2 = 0;
    a3 = 17;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056861C:;
    a2 = 0;
    a3 = 17;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568638:;
    a2 = 0;
    a3 = 17;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568654:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 18;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L005686B8:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 20;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056871C:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 18;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568780:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005687AC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 48;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005687D8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568804:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568830:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568870:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 40;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056889C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005688C8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568908:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 90;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568948:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568988:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005689C8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 56;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 80;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568A1C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 2;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 304;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 370;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568A70:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568A9C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 80;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568AC8:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 36;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568B0C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568B38:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 76;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568B64:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 26;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 28;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568BA8:;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 14;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 78;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568BEC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 78;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568C30:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 16;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 40;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568C74:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 12;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 20;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568CB8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 20;
    a2 = 2;
    a3 = 10;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 80;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568CFC:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 10;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 14;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568D40:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 104;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568D6C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568D98:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 30;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 32;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568DDC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568E08:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568E34:;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 24;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 26;
    a2 = 1;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568E78:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568EA4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 106;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568ED0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 17;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568EFC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 42;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568F28:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 153;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568F54:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 132;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00568F98:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 95;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568FC4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568FDC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00568FF4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056900C:;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 150;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 150;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 224;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 282;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 424;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 460;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 436;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 472;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005690E0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 8;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 58;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569120:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569138:;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 150;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 150;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 224;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 282;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 424;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005691C8:;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 64;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569208:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569234:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 124;
    a2 = 3;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 162;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569288:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 62;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005692B4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 102;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 132;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 172;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 202;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056931C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569348:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569374:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 114;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 178;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 234;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 274;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L005693EC:;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 56;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 110;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 148;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 204;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 242;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 288;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 316;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569498:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 16;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 30;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569510:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 16;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 16;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 28;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569588:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 22;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 22;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 24;
    a2 = 3;
    a3 = 18;
    t0 = 0;
    f12 = f20;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    a0 = 22;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 30;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056961C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 18;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569648:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569674:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 30;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 32;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 40;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 101;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005696EC:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 30;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 30;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 44;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569764:;
    a2 = 0;
    a3 = 1;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 36;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 40;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 46;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056A41C;
L005697DC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 61;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569808:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 105;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569834:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 74;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569860:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005698A0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005698E0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005698F8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 62;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569938:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569950:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 94;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569990:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005699A8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 102;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 123;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L005699FC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 90;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 116;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 138;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 180;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569A78:;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 50;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 84;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 118;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569ACC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569B0C:;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 72;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569B38:;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 76;
    a2 = 4;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569B64:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569B90:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 70;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569BBC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 80;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569BFC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 52;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 80;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569C3C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569C7C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569CBC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 104;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 138;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 172;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569D24:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 104;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 136;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 172;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569D8C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569DA4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 376;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 62;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569DE8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 22;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 144;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 162;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 208;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 226;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 244;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 410;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 444;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569EA0:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 108;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 120;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 158;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 176;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569F30:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 38;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 0;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 134;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 188;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L00569F9C:;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569FB8:;
    a2 = 2;
    a3 = 1;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L00569FD4:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 384;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 74;
    a2 = 0;
    a3 = 6;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A018:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 238;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 297;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 313;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A06C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 127;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 336;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A0AC:;
    a2 = 0;
    a3 = 5;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A0C8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 22;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    a2 = 2;
    a3 = 3;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 74;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 78;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A134:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 128;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 151;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A174:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 48;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 156;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 168;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A1C8:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 152;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 170;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A21C:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 248;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A248:;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A264:;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 38;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A298:;
    a2 = 2;
    a3 = 8;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 38;
    a2 = 2;
    a3 = 12;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A2CC:;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056A41C;
L0056A2E4:;
    a2 = 0;
    a3 = 4;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 32;
    a2 = 0;
    a3 = 4;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 0;
    a2 = 2;
    a3 = 0;
    f12 = f20;
    func_00566090(a0, o, a2, f12);
    goto L0056A41C;
L0056A330:;
    a2 = 0;
    a3 = 2;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 0;
    a2 = 3;
    a3 = 0;
    f12 = f20;
    func_00566090(a0, o, a2, f12);
    goto L0056A41C;
L0056A364:;
    a2 = 0;
    a3 = 25;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A380:;
    a2 = 0;
    f12 = f20;
    func_00565A50(a0, o, f12);
    a0 = *(u16 *)((u8 *)o + 3240);
    v0 = *(s32 *)(D_006E5940 + (u16)a0 * 0x44) & 0x20;
    c = v0 == 0;
    a0 = 10;
    if (c) goto L0056A41C;
    a2 = 0;
    a3 = 7;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 50;
    a2 = 0;
    a3 = 2;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    goto L0056A41C;
L0056A3F0:;
    a2 = 0;
    a3 = 24;
    f12 = f20;
    func_005659F0(a0, o, a2, a3, f12);
    a0 = 34;
    a2 = 5;
    a3 = 0;
    f12 = f20;
    func_00566090(a0, o, a2, f12);
L0056A41C:;
L0056A420:;
    f12 = f20;
    func_0056E7D0(o, f12);
    return;
}
#endif

/* The rest of the players' motion events, by layer 1's motion. */
#ifdef NON_MATCHING   /* a transliteration of the original's compare chain */
#ifndef VERSION_F2
void func_0056E7D0(DrawObjFull *o, f32 speed) {
    s32 v1, a0, a2, a3, t0, c;
    f32 f12 = speed;
    f32 f20;

    v1 = *(u16 *)((u8 *)o + 530);
    a0 = 926;
    c = v1 == a0;
    f20 = f12;
    if (c) goto L0056F200;
    a0 = 917;
    c = v1 == a0;
    if (c) goto L0056F1EC;
    a0 = 863;
    c = v1 == a0;
    if (c) goto L0056F1D8;
    a0 = 859;
    c = v1 == a0;
    if (c) goto L0056F1C4;
    a0 = 856;
    c = v1 == a0;
    if (c) goto L0056F1B0;
    a0 = 855;
    c = v1 == a0;
    if (c) goto L0056F19C;
    a0 = 853;
    c = v1 == a0;
    if (c) goto L0056F188;
    a0 = 850;
    c = v1 == a0;
    if (c) goto L0056F174;
    a0 = 793;
    c = v1 == a0;
    a0 = 60;
    if (c) goto L0056F14C;
    a0 = 792;
    c = v1 == a0;
    a0 = 72;
    if (c) goto L0056F110;
    a0 = 767;
    c = v1 == a0;
    if (c) goto L0056F0F8;
    a0 = 766;
    c = v1 == a0;
    a0 = 54;
    if (c) goto L0056F0D0;
    a0 = 760;
    c = v1 == a0;
    a0 = 15;
    if (c) goto L0056F0A8;
    a0 = 762;
    c = v1 == a0;
    if (c) goto L0056F094;
    a0 = 761;
    c = v1 == a0;
    if (c) goto L0056F080;
    a0 = 759;
    c = v1 == a0;
    if (c) goto L0056F06C;
    a0 = 758;
    c = v1 == a0;
    if (c) goto L0056F058;
    a0 = 757;
    c = v1 == a0;
    a0 = 78;
    if (c) goto L0056F030;
    a0 = 755;
    c = v1 == a0;
    if (c) goto L0056F01C;
    a0 = 754;
    c = v1 == a0;
    if (c) goto L0056F008;
    a0 = 753;
    c = v1 == a0;
    if (c) goto L0056EFF4;
    a0 = 752;
    c = v1 == a0;
    if (c) goto L0056EFE0;
    a0 = 751;
    c = v1 == a0;
    if (c) goto L0056EFCC;
    a0 = 750;
    c = v1 == a0;
    a0 = 0;
    if (c) goto L0056EF90;
    a0 = 749;
    c = v1 == a0;
    a0 = 70;
    if (c) goto L0056EF68;
    a0 = 748;
    c = v1 == a0;
    a0 = 86;
    if (c) goto L0056EF40;
    a0 = 747;
    c = v1 == a0;
    a0 = 70;
    if (c) goto L0056EF18;
    a0 = 746;
    c = v1 == a0;
    a0 = 62;
    if (c) goto L0056EEF0;
    a0 = 745;
    c = v1 == a0;
    a0 = 218;
    if (c) goto L0056EEC4;
    a0 = 744;
    c = v1 == a0;
    if (c) goto L0056EEB0;
    a0 = 743;
    c = v1 == a0;
    a0 = 28;
    if (c) goto L0056EE88;
    a0 = 742;
    c = v1 == a0;
    a0 = 22;
    if (c) goto L0056EE4C;
    a0 = 843;
    c = v1 == a0;
    if (c) goto L0056EE38;
    a0 = 500;
    c = v1 == a0;
    a0 = 2;
    if (c) goto L0056EDFC;
    a0 = 446;
    c = v1 == a0;
    a0 = 16;
    if (c) goto L0056EDD4;
    a0 = 445;
    c = v1 == a0;
    a0 = 32;
    if (c) goto L0056EDAC;
    a0 = 440;
    c = v1 == a0;
    a0 = 12;
    if (c) goto L0056ED84;
    a0 = 437;
    c = v1 == a0;
    a0 = 8;
    if (c) goto L0056ED5C;
    a0 = 390;
    c = v1 == a0;
    a0 = 24;
    if (c) goto L0056ED34;
    a0 = 389;
    c = v1 == a0;
    a0 = 16;
    if (c) goto L0056ED0C;
    a0 = 366;
    c = v1 == a0;
    a0 = 34;
    if (c) goto L0056ECE4;
    a0 = 365;
    c = v1 == a0;
    a0 = 35;
    if (c) goto L0056ECBC;
    a0 = 361;
    c = v1 == a0;
    a0 = 22;
    if (c) goto L0056EC6C;
    a0 = 356;
    c = v1 == a0;
    a0 = 8;
    if (c) goto L0056EC30;
    a0 = 354;
    c = v1 == a0;
    if (c) goto L0056EC1C;
    a0 = 353;
    c = v1 == a0;
    a0 = 24;
    if (c) goto L0056EBE0;
    a0 = 352;
    c = v1 == a0;
    a0 = 22;
    if (c) goto L0056EBB8;
    a0 = 246;
    c = v1 == a0;
    a0 = 36;
    if (c) goto L0056EB08;
    a0 = 245;
    c = v1 == a0;
    a0 = 34;
    if (c) goto L0056EAE0;
    a0 = 217;
    c = v1 == a0;
    if (c) goto L0056EACC;
    a0 = 216;
    c = v1 == a0;
    if (c) goto L0056EAB8;
    a0 = 243;
    c = v1 == a0;
    a0 = 0;
    if (c) goto L0056EA88;
    a0 = 242;
    c = v1 == a0;
    if (c) goto L0056EA6C;
    goto L0056F214;
L0056EA6C:;
    a0 = 26;
    a2 = 0;
    a3 = 12;
    t0 = 1;
    func_00565DA0(a0, o, a2, a3, t0, f12);
    goto L0056F210;
L0056EA88:;
    a2 = 2;
    a3 = 3;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 10;
    f12 = f20;
    a2 = 0;
    a3 = 122;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056F210;
L0056EAB8:;
    a0 = 10;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EACC:;
    a0 = 23;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EAE0:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 66;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EB08:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 74;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 110;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 162;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 20;
    a2 = 0;
    a3 = 21;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 20;
    a2 = 0;
    a3 = 201;
    f12 = f20;
    func_00565C80(a0, o, a2, a3, f12);
    a0 = 42;
    a2 = 0;
    a3 = 21;
    f12 = f20;
    func_005658B0(a0, o, a2, a3, f12);
    a0 = 42;
    f12 = f20;
    a2 = 0;
    a3 = 202;
    func_00565C80(a0, o, a2, a3, f12);
    goto L0056F210;
L0056EBB8:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EBE0:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 140;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EC1C:;
    a0 = 20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EC30:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 18;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 33;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EC6C:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 54;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 82;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ECBC:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 288;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ECE4:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 230;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ED0C:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ED34:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 40;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ED5C:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 23;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056ED84:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 32;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EDAC:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 46;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EDD4:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 36;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EDFC:;
    a2 = a0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 37;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EE38:;
    a0 = 0;
    a2 = 2;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EE4C:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 34;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 88;
    f12 = f20;
    a2 = 2;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EE88:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 48;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EEB0:;
    a0 = 21;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EEC4:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    f12 = f20;
    a2 = 0;
    a3 = 6;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056F210;
L0056EEF0:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 155;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EF18:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 166;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EF40:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 172;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EF68:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 150;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EF90:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 65;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 140;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EFCC:;
    a0 = 90;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EFE0:;
    a0 = 32;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056EFF4:;
    a0 = 10;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F008:;
    a0 = 26;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F01C:;
    a0 = 20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F030:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 136;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F058:;
    a0 = 18;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F06C:;
    a0 = 16;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F080:;
    a0 = 10;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F094:;
    a0 = 10;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F0A8:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 20;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F0D0:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 60;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F0F8:;
    a0 = 130;
    a2 = 0;
    a3 = 6;
    func_005658B0(a0, o, a2, a3, f12);
    goto L0056F210;
L0056F110:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 96;
    a2 = 0;
    f12 = f20;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 125;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F14C:;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    a0 = 63;
    f12 = f20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F174:;
    a0 = 32;
    a2 = 65;
    func_00565C20(a0, o, a2, f12);
    goto L0056F210;
L0056F188:;
    a0 = 25;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F19C:;
    a0 = 25;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F1B0:;
    a0 = 20;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F1C4:;
    a0 = 28;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F1D8:;
    a0 = 10;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
    goto L0056F210;
L0056F1EC:;
    a0 = 0;
    a2 = 61;
    func_00565C20(a0, o, a2, f12);
    goto L0056F210;
L0056F200:;
    a0 = 6;
    a2 = 0;
    func_00565790(a0, o, (s8)a2, f12 F2_ARG(0));
L0056F210:;
L0056F214:;
    return;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0056E7D0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0xA9:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        func_00565790(0x62, o, 0, speed, 0);
        func_00565790(0x7E, o, 0, speed, 0);
        break;
    case 0xAC:
        func_00565790(0x1D, o, 0, speed, 0);
        func_00565790(0x32, o, 0, speed, 0);
        break;
    case 0xAD:
        func_00565790(0x27, o, 0, speed, 0);
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x71, o, 0, speed, 0);
        func_00565790(0x96, o, 0, speed, 0);
        break;
    case 0xAE:
        func_00565790(0xC, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0x68, o, 0, speed, 0);
        func_00565790(0x8D, o, 0, speed, 0);
        break;
    case 0xB9:
        func_00565790(0xA, o, 0, speed, 0);
        func_00565790(0x2A, o, 0, speed, 0);
        break;
    case 0xBC:
        func_00565790(0x2C, o, 0, speed, 0);
        break;
    case 0xBD:
        func_00565790(6, o, 0, speed, 0);
        func_00565790(0x33, o, 0, speed, 0);
        func_00565790(0x54, o, 0, speed, 0);
        func_00565790(0x86, o, 0, speed, 0);
        break;
    case 0xBE:
        func_00565790(0x37, o, 0, speed, 0);
        func_00565790(0x52, o, 0, speed, 0);
        func_00565790(0x86, o, 0, speed, 0);
        func_00565790(0xA3, o, 0, speed, 0);
        break;
    case 0xF2:
        func_00565DA0(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 0xF3:
        func_005658B0(0, o, 2, 3, speed);
        func_00565C80(0xA, o, 0, 0x7A, speed);
        break;
    case 0xD8:
        func_00565790(0xA, o, 0, speed, 0);
        break;
    case 0xD9:
        func_00565790(0x17, o, 0, speed, 0);
        break;
    case 0xF5:
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x42, o, 0, speed, 0);
        break;
    case 0xF6:
        func_00565790(0x24, o, 0, speed, 0);
        func_00565790(0x4A, o, 0, speed, 0);
        func_00565790(0x6E, o, 0, speed, 0);
        func_00565790(0xA2, o, 0, speed, 0);
        func_005658B0(0x14, o, 0, 0x15, speed);
        func_00565C80(0x14, o, 0, 0xC9, speed);
        func_005658B0(0x2A, o, 0, 0x15, speed);
        func_00565C80(0x2A, o, 0, 0xCA, speed);
        break;
    case 0x160:
        func_00565790(0x16, o, 0, speed, 0);
        func_00565790(0x36, o, 0, speed, 0);
        break;
    case 0x161:
        func_00565790(0x18, o, 0, speed, 0);
        func_00565790(0x2E, o, 0, speed, 0);
        func_00565790(0x8C, o, 0, speed, 0);
        break;
    case 0x162:
        func_00565790(0x14, o, 0, speed, 0);
        break;
    case 0x164:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x12, o, 0, speed, 0);
        func_00565790(0x21, o, 0, speed, 0);
        break;
    case 0x169:
        func_00565790(0x16, o, 0, speed, 0);
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x36, o, 0, speed, 0);
        func_00565790(0x52, o, 0, speed, 0);
        break;
    case 0x16D:
        func_00565790(0x23, o, 0, speed, 0);
        func_00565790(0x120, o, 0, speed, 0);
        break;
    case 0x16E:
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0xE6, o, 0, speed, 0);
        break;
    case 0x185:
        func_00565790(0x10, o, 0, speed, 0);
        func_00565790(0x24, o, 0, speed, 0);
        break;
    case 0x186:
        func_00565790(0x18, o, 0, speed, 0);
        func_00565790(0x28, o, 0, speed, 0);
        break;
    case 0x18D:
        func_00565DA0(0x14, o, 8, 0, 0, speed);
        break;
    case 0x1B5:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x17, o, 0, speed, 0);
        break;
    case 0x1B8:
        func_00565790(0xC, o, 0, speed, 0);
        func_00565790(0x20, o, 0, speed, 0);
        break;
    case 0x1BD:
        func_00565790(0x20, o, 0, speed, 0);
        func_00565790(0x2E, o, 0, speed, 0);
        break;
    case 0x1BE:
        func_00565790(0x10, o, 0, speed, 0);
        func_00565790(0x24, o, 0, speed, 0);
        break;
    case 0x1F4:
        func_00565790(2, o, 2, speed, 0);
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x25, o, 0, speed, 0);
        break;
    case 0x34B:
        func_00565790(0, o, 2, speed, 0);
        break;
    case 0x2E6:
        func_00565790(0x16, o, 0, speed, 0);
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x58, o, 2, speed, 0);
        break;
    case 0x2E7:
        func_00565790(0x1C, o, 0, speed, 0);
        func_00565790(0x30, o, 0, speed, 0);
        break;
    case 0x2E8:
        func_00565790(0x15, o, 0, speed, 0);
        break;
    case 0x2E9:
        func_00565790(0xDA, o, 0, speed, 0);
        func_005658B0(0x60, o, 0, 6, speed);
        break;
    case 0x2EA:
        func_00565790(0x3E, o, 0, speed, 0);
        func_00565790(0x9B, o, 0, speed, 0);
        break;
    case 0x2EB:
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0xA6, o, 0, speed, 0);
        break;
    case 0x2EC:
        func_00565790(0x56, o, 0, speed, 0);
        func_00565790(0xAC, o, 0, speed, 0);
        break;
    case 0x2ED:
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0x96, o, 0, speed, 0);
        break;
    case 0x2EE:
        func_00565790(0, o, 0, speed, 0);
        func_00565790(0x41, o, 0, speed, 0);
        func_00565790(0x8C, o, 0, speed, 0);
        break;
    case 0x2EF:
        func_00565790(0x5A, o, 0, speed, 0);
        break;
    case 0x2F0:
        func_00565790(0x20, o, 0, speed, 0);
        break;
    case 0x2F1:
        func_00565790(0xA, o, 0, speed, 0);
        break;
    case 0x2F2:
        func_00565790(0x1A, o, 0, speed, 0);
        break;
    case 0x2F3:
        func_00565790(0x14, o, 0, speed, 0);
        break;
    case 0x2F5:
        func_00565790(0x4E, o, 0, speed, 0);
        func_00565790(0x88, o, 0, speed, 0);
        break;
    case 0x2F6:
        func_00565790(0x12, o, 0, speed, 0);
        break;
    case 0x2F7:
        func_00565790(0x10, o, 0, speed, 0);
        break;
    case 0x2F9:
        func_00565790(0xA, o, 0, speed, 0);
        break;
    case 0x2FA:
        func_00565790(0xA, o, 0, speed, 0);
        break;
    case 0x2F8:
        func_00565790(0xE, o, 0, speed, 0);
        func_00565790(0x14, o, 0, speed, 0);
        func_00565790(0x1E, o, 0, speed, 0);
        break;
    case 0x2FE:
        func_00565790(0x36, o, 0, speed, 0);
        func_00565790(0x3C, o, 0, speed, 0);
        break;
    case 0x2FF:
        func_005658B0(0x82, o, 0, 6, speed);
        break;
    case 0x318:
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x60, o, 0, speed, 0);
        func_00565790(0x7D, o, 0, speed, 0);
        break;
    case 0x319:
        func_00565790(0x3C, o, 0, speed, 0);
        func_00565790(0x3F, o, 0, speed, 0);
        break;
    case 0x352:
        func_00565C20(0x20, o, 0x32, speed);
        break;
    case 0x355:
        func_00565790(0x19, o, 0, speed, 0);
        break;
    case 0x357:
        func_00565790(0x19, o, 0, speed, 0);
        break;
    case 0x358:
        func_00565790(0x14, o, 0, speed, 0);
        break;
    case 0x35B:
        func_00565790(0x1C, o, 0, speed, 0);
        break;
    case 0x35F:
        func_00565790(0xA, o, 0, speed, 0);
        break;
    case 0x394:
        func_00565C20(0x44, o, 0x3F, speed);
        break;
    case 0x395:
        func_00565C20(0, o, 0x3F, speed);
        break;
    case 0x39E:
        func_00565790(6, o, 0, speed, 0);
        break;
    }
}
#endif
#endif

/* Motion events of one character's own motions (layer 1's, then layer 0's). */
void func_005BB880(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 0x65:
        func_00565790(0x1E, o, 0, speed F2_ARG(0));
        func_00565790(0x48, o, 0, speed F2_ARG(0));
        func_00565790(0x7C, o, 0, speed F2_ARG(0));
        func_00565DA0(0x1E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x48, o, 6, 0x82, 0, speed);
        func_00565DA0(0x7C, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1A, o, 0, speed F2_ARG(0));
        func_00565790(0x48, o, 0, speed F2_ARG(0));
        func_00565790(0x76, o, 0, speed F2_ARG(0));
        func_00565790(0xA2, o, 0, speed F2_ARG(0));
        func_00565DA0(0x1A, o, 6, 0x41, 0, speed);
        func_00565DA0(0x48, o, 6, 0x42, 0, speed);
        func_00565DA0(0x76, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1C, o, 1, speed F2_ARG(0));
        func_00565790(0x32, o, 1, speed F2_ARG(0));
        func_005658B0(0x3A, o, 2, 8, speed);
        func_00565DA0(0x1C, o, 6, 0x81, 0, speed);
        func_00565DA0(0x32, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(0x8, o, 0, speed F2_ARG(0));
        func_00565790(0x12, o, 0, speed F2_ARG(0));
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x12D:
        func_00565790(0x34, o, 0, speed F2_ARG(0));
        func_005658B0(0x10, o, 2, 3, speed);
        func_00565C80(0xE, o, 0, 0x78, speed);
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    case 0x172:
        func_00565790(0x10, o, 0, speed F2_ARG(0));
        break;
    case 0x174:
        func_00565790(0x10, o, 0, speed F2_ARG(0));
        break;
    }
    switch (FIELD(o, u16, 0x1F2)) {
    case 0x17A:
        func_00565790(0xA, o, 0, speed F2_ARG(0));
        break;
    case 0x17B:
        func_00565790(0x8, o, 0, speed F2_ARG(0));
        break;
    }
}

/* The fields func_005A7320 reads: layer 0's play state and the move per frame. */
typedef struct {
    u8 unk0[0x1E4];
    f32 pos;            /* 0x1E4: layer 0's frame */
    f32 unk1E8;
    f32 end;            /* 0x1EC: its last frame */
    u8 unk1F0;
    s8 flags;           /* 0x1F1 */
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0x4EC - 0x1F4];
    f32 move;           /* 0x4EC */
    u8 unk4F0[0xCE4 - 0x4F0];
    f32 start;          /* 0xCE4 */
} StepView;

/* Takes the root's forward move out of the step motions into o's 0x4EC (0-10): motion 0x67
   (as layer 0) while it runs (from where it started, 0xCE4); 10 for other characters. */
void func_005A7320(DrawObjFull *o) {
    StepView *v = (StepView *)o;
    FlBone *root = (FlBone *)o->model->unk828;
    f32 z = root->local[3][2];
    f32 *t = root->local[3];

    if (o->unkB98 != 0) {
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        return;
    }
    switch (v->motion) {
    case 0x65:
        break;
    case 0x67:
        if (v->flags & 0x20) {
            break;
        }
        if (!(v->pos <= v->end)) {
            break;
        }
        if (v->pos < 3.0f - (D_00306590.unkC != 0 ? 1 : 2)) {
            v->start = z;
        }
        if (v->flags & 2) {
            break;
        }
        z -= v->start;
        v->start = t[2];
        t[2] = 0.0f;
        v->move += z;
        if (!(v->move < 10.0f)) {
            v->move = 10.0f;
        }
        if (v->move < 0.0f) {
            v->move = 0.0f;
        }
        break;
    }
}

extern s16 D_006F17B0[][0x10];  /* by how a weapon is held: the aiming motions, and the pairs [1]-[3],
                                   [5]-[7] this mixes (up, level, down) */
extern s16 D_006F1950[9];       /* hold 8: three of them at random */
extern s16 D_006F1962[9];       /* hold 9 */
void func_0055CB30(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void func_0055CB90(DrawObjFull *o, void *ms, u32 motion, u16 layer, f32 start, s32 which);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void func_00543410(DrawObjFull *o, f32 speed);
void func_0055C3D0(DrawObjFull *o, void *a);
f32 func_00191A70(f32 x);

/* A motion layer while two poses are mixed on it (0x20 bytes from 0x1E4). */
typedef struct {
    u8 unk0[0xD];
    s8 flags;           /* 0x0D */
    s16 motion;         /* 0x0E */
    f32 step;           /* 0x10 */
    f32 pos;            /* 0x14: the level pose's share */
    s16 frames;         /* 0x18 */
    u8 unk1A[6];
} MixLayer;

typedef struct {
    u8 unk0[0x1E4];
    MixLayer l[2];      /* 0x1E4 */
} MixLayers;
#define MIX(o, i) (((MixLayers *)(o))->l[i])

/* Starts the aiming (a 0) or firing (1) motions of weapons aimed at any height: the level one,
   and on the second skeleton the one up or down, mixed by the aim's pitch. */
void func_005A69B0(DrawObjFull *o, u8 a) {
    u16 hold;
    u16 id;
    u8 cond = o->unkB9B;
    s32 r = (func_001ADEF0(1) & 0xFFFF) % 3;
    void *ms;
    s16 f1;
    s16 f0;
    f32 t;
    MixLayer *l;
    u16 i;
    u16 down;
    MotRef *m;
    s8 set;

    if (o->unkBA0 & GAME(0x18, 0x8)) {
        cond = 3;
    }
    if (o->unkBA0 & GAME(0xA0, 0x60)) {
        cond = 0;
    }
    hold = D_006E5944[(u16)o->unkCA8].unk1[0];
    switch (a) {
    case 0:
        func_005A4490(o, D_006F17B0[hold][2], 0.0f, 0.0f);
        break;
    case 1:
        switch (hold) {
        case 8:
            func_005A4490(o, D_006F1950[r * 3 + 1], 0.0f, 0.0f);
            break;
        case 9:
            func_005A4490(o, D_006F1962[r * 3 + 1], 0.0f, 0.0f);
            break;
        default:
            func_005A4490(o, D_006F17B0[hold][6], 0.0f, 0.0f);
            break;
        }
        break;
    }
    down = 0;
    for (i = 0; i < (u8)o->unk524; i++) {
        l = &MIX(o, i);
        *(Vec3 *)((u8 *)o + 0x4FC) = *(Vec3 *)((u8 *)o + 0x4E4);
        MIX(o, i).flags |= 8;
        MIX(o, i).frames = 2;
        MIX(o, i).step = 0.0f;
        t = (o->unkCD4 + o->unkBC8) / 8192.0f;
        MIX(o, i).pos = t;
        if (t < 0.0f) {
            down = 1;
            t *= -1.0f;
            l->pos = t;
        }
        l->pos = 1.0f - (l->pos > 1.0f ? 1.0f : l->pos);
    }
    switch (a) {
    case 0:
        id = D_006F17B0[hold][down ? 3 : 1];
        break;
    case 1:
        switch (hold) {
        case 8:
            id = D_006F1950[r * 3 + (down ? 2 : 0)];
            break;
        case 9:
            id = D_006F1962[r * 3 + (down ? 2 : 0)];
            break;
        default:
            id = D_006F17B0[hold][down ? 7 : 5];
            break;
        }
        break;
    }
    m = &D_006F2780[D_006F2250[id & 0xFFF][cond]];
    set = (((u8 *)m)[0] & 0xF0) >> 4;
    if (set == 0xF) {
        m = &D_006F2780[(u16)m->v[3] + o->unkB98];
        set = (((u8 *)m)[0] & 0xF0) >> 4;
    }
    f1 = (u16)m->v[2] & 0xFFF;
    f0 = (u16)m->v[3] & 0xFFF;
    ms = func_005A3FB0(o, set);
    func_0055CB90(o, ms, f1, 1, 0.0f, 1);
    func_0055CB90(o, ms, f0, 0, 0.0f, 1);
    func_0055CB30(o, 1, MIX(o, 1).pos, 1.0f - MIX(o, 1).pos);
    func_0055CB30(o, 0, MIX(o, 0).pos, 1.0f - MIX(o, 0).pos);
}

/* Advances those motions by speed, their shares following the aim; func_0055BC80's result for
   layer 0 (whether it ended). */
#ifndef VERSION_F2
u8 func_005A6E30(DrawObjFull *o, f32 speed) {
    u32 i;
    u8 r;

    func_00543410(o, speed);
    for (i = 0; i < (u8)o->unk524; i++) {
        *(Vec3 *)((u8 *)o + 0x4FC) = *(Vec3 *)((u8 *)o + 0x4E4);
        MIX(o, i).frames = 2;
        MIX(o, i).step = 0.0f;
        MIX(o, i).pos = func_00191A70((s16)(o->unkCD4 + o->unkBC8) / 8192.0f);
        MIX(o, i).pos = 1.0f - (MIX(o, i).pos > 1.0f ? 1.0f : MIX(o, i).pos);
    }
    func_0055CE10(o, 1, speed, 1);
    func_0055CE10(o, 0, speed, 1);
    func_0055CE10(o, 1, speed, 0);
    r = func_0055CE10(o, 0, speed, 0);
    func_0055CB30(o, 1, MIX(o, 1).pos, 1.0f - MIX(o, 1).pos);
    func_0055CB30(o, 0, MIX(o, 0).pos, 1.0f - MIX(o, 0).pos);
    func_0055C3D0(o, *(void **)o->model);
    for (i = 0; i < (u8)o->unk524; i++) {
        MIX(o, i).frames = 0;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005A6E30(DrawObjFull *o, f32 speed) {
    f32 temp_f12;
    f32 var_f0;
    u32 var_s1;
    u32 var_v1;
    s32 temp_s0;
    u8 *temp_a0;
    u8 *temp_v0;

    func_00543410(o, speed);
    var_s1 = 1;
    while (var_s1 < (u8) o->unk524) {
        temp_a0 = (u8 *)o + (var_s1 << 5);
        FIELD(o, f32, 0x4FC) = (f32) o->unk4E4[0];
        FIELD(o, f32, 0x500) = (f32) o->unk4E4[1];
        FIELD(o, f32, 0x504) = (f32) o->unk4E4[2];
        FIELD(temp_a0, s16, 0x1FC) = 2;
        FIELD(temp_a0, s32, 0x1F4) = 0;
        var_f0 = func_00191A70((f32) o->unkBC8 / 8192.0f);
        FIELD(temp_a0, f32, 0x1F8) = var_f0;
        if (!(var_f0 <= 1.0f)) {
            var_f0 = 1.0f;
        }
        var_s1 += 1;
        FIELD(temp_a0, f32, 0x1F8) = (f32) (1.0f - var_f0);
    }
    func_0055CE10(o, 1U, speed, 1);
    temp_f12 = FIELD(o, f32, 0x218);
    temp_s0 = func_0055CE10(o, 1U, speed, 0) & 0xFF;
    func_0055CB30(o, 1U, temp_f12, 1.0f - temp_f12);
    var_v1 = 1;
    while (var_v1 < (u8) o->unk524) {
        temp_v0 = (u8 *)o + (var_v1 << 5);
        var_v1 += 1;
        FIELD(temp_v0, s16, 0x1FC) = 0;
    }
    return temp_s0;
}
#endif

/* Both motions' flags: a's low half and its high one. */
void func_005A50F0(DrawObjFull *o, s32 a) {
    FIELD(o, s8, 0x1F1) |= (s8)((s8)a & 0xF);
    FIELD(o, s8, 0x211) |= (s8)(((s8)a & 0xF0) >> 4);
}

extern u8 D_00472F10[];         /* per room model, the kind of door it is */
void func_001B70B0(f32 *pos, s32 id);

/* The sound of o trying (how 0) or knocking on (1) the door it's at, by the door's kind; from its hand. */
void func_00565B30(DrawObjFull *o, s32 how) {
    s32 se = 0;

    switch (how & 0xFFFF) {
    case 0:
        se = 0xB;
        break;
    case 1:
        se = 0xD;
        break;
    }
    switch (D_00472F10[(u8)o->unkABB]) {
    case 0:
        break;
    case 1:
        se += 8;
        break;
    }
    if (se != 0) {
        func_001B70B0((f32 *)(FIELD(o->model, u8 *, 0x85C) + 0x30), se);
    }
}

void func_00543410(DrawObjFull *o, f32 speed);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);

/* Two motions at once: id, and over it other with weight w (func_005A4F70 plays them). */
void func_005A4D20(DrawObjFull *o, s32 id, s32 other, f32 w) {
    MotInfo info;
    MotRef m;
    void *set;

    o->unkB9C = o->unkB9B;
    if (o->unkBA0 & 8) {
        o->unkB9B = 3;
        o->unkB9C = 3;
    }
    func_005A4490(o, id, 0.0f, 0.0f);
    o->unk4E4[0] = 0.0f;
    o->unk4E4[1] = 0.0f;
    o->unk4E4[2] = 0.0f;
    m = *func_005A3E60(o, other);
    func_005A3D10(o, &info, &m);
    o->unk520 = other;
    set = func_005A3FB0(o, info.set);
    if (set != NULL) {
        func_0055CB90(o, set, info.frame1, 1, 0.0f, 1);
        func_0055CB90(o, set, info.frame0, 0, 0.0f, 1);
        FIELD(o, f32, 0x1F8) = w;
        FIELD(o, f32, 0x218) = w;
        func_0055CB30(o, 1, w, 1.0f - w);
        func_0055CB30(o, 0, w, 1.0f - w);
    }
}

/* Two motions at once, given themselves (as func_005A4D20). */
void func_005A4E70(DrawObjFull *o, MotRef *a, MotRef *b, f32 w) {
    MotInfo info;
    void *set;

    func_005A4890(o, a, 0.0f, 0.0f F2_ARG(0xFF));
    o->unk4E4[0] = 0.0f;
    o->unk4E4[1] = 0.0f;
    o->unk4E4[2] = 0.0f;
    func_005A3D10(o, &info, b);
    set = func_005A3FB0(o, info.set);
    if (set != NULL) {
        func_0055CB90(o, set, info.frame1, 1, 0.0f, 1);
        func_0055CB90(o, set, info.frame0, 0, 0.0f, 1);
        FIELD(o, f32, 0x1F8) = w;
        FIELD(o, f32, 0x218) = w;
        func_0055CB30(o, 1, w, 1.0f - w);
        func_0055CB30(o, 0, w, 1.0f - w);
    }
}

/* A frame of the two motions, the second with weight w from now on; 1 at its end. Our own player can
   break it off from frame unkCE3 on (unkCE2 bit 7), with any button (bit 6). */
u8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w);
#ifdef NON_MATCHING   /* the weight's address kept in a register */
u8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w) {
    u8 r;

    func_00543410(o, speed);
    func_0055CE10(o, 1, speed, 1);
    func_0055CE10(o, 0, speed, 1);
    func_0055CE10(o, 1, speed, 0);
    r = func_0055CE10(o, 0, speed, 0);
    FIELD(o, f32, 0x1F8) = w;
    FIELD(o, f32, 0x218) = w;
    func_0055CB30(o, 1, w, 1.0f - w);
    func_0055CB30(o, 0, FIELD(o, f32, 0x1F8), 1.0f - FIELD(o, f32, 0x1F8));
    if (o->type == 0) {
        if (o->unkCE3 != 0) {
            o->unkCE2 = !(o->unk1E4 < (f32)(u32)o->unkCE3) ? 0x80 : 0;
            if (o->kind == D_0048BF60.unk1D) {
                o->unkCE2 |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->unkCE2 = 0;
        }
    }
    return r;
}
#endif

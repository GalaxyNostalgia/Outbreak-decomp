#include "common.h"
#include "options.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "effect.h"

/* The effects each frame: their parts moved along their curves. */

extern u8 D_00363950[];         /* the effects' data: [6], [7] its two tables */

void func_0018F7C0(f32 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_001B2870(const char *fmt, ...);
void func_00541EC0(DrawObjFull *o, f32 *m, f32 *pos, s32 a, u32 b);
s32 func_00620530(Obj250L *p);

/* A key of a curve. */
typedef struct {
    s16 v;
    s16 frame;
} CurveKey;

f32 func_005607B0(CurveKey *k, s32 frame, s32 n);

/* Part p goes back to the free ones. */
void func_00620670(EffectPart *p) {
    extern s16 D_0023BDBC;          /* free */
    extern char D_0070B570[];

    if (p != NULL && p->active != 0) {
        p->active = 0;
        D_0023BDBC++;
        if (D_0023BDBC > 0x100) {
            func_001B2870(D_0070B570);
        }
    }
}

typedef struct {
    s16 ids[16];
    void *parts[16];
} PartList;

/* All of effect p's parts do. */
void func_00621540(Obj250L *p) {
    PartList *l = (PartList *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        func_00620670(l->parts[i]);
    }
}

/* A curve of an effect's part (8 bytes): its keys, how many, what it moves. */
typedef struct {
    s32 keys;           /* 0x0: offset */
    s16 n;              /* 0x4 */
    s16 what;           /* 0x6: 0-2 scale, 3-5 rotation, 6-8 position */
} EffectCurve;

typedef struct {
    s32 curves;         /* 0x0: offset of its EffectCurves */
    u8 unk4[3];
    u8 n;               /* 0x7: how many */
} EffectTrack;

typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 scale[3];       /* 0x0C */
    s16 rot[4];         /* 0x18 */
} EffectPose;

/* Where effect p's part n (its kind id's track) is at p's frame, into out. */
void func_00560080(Obj250L *p, EffectPose *out, u16 id, s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_00560080(Obj250L *p, EffectPose *out, u16 id, s32 n) {
    u8 *base = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    EffectTrack *t = (EffectTrack *)(base + *(s32 *)(base + id * 0x14)) + n;
    EffectCurve *c = (EffectCurve *)(base + t->curves);
    s32 i;
    f32 v;

    for (i = 0; i < t->n; i++, c++) {
        if ((u32)c->what >= 9) {
            continue;
        }
        v = func_005607B0((CurveKey *)(base + c->keys), p->unk10, c->n);
        switch (c->what) {
        case 0:
        case 1:
        case 2:
            out->scale[c->what] = v / 16.0f;
            break;
        case 3:
        case 4:
        case 5:
            out->rot[c->what - 3] = (s32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 6:
        case 7:
        case 8:
            out->pos[c->what - 6] = v / 16.0f;
            break;
        }
    }
}
#endif

/* The brightness of part e's pieces at p's frame (e's 0x50 on: 1 less their curve). */
void func_00560430(Obj250L *p, EffectPart *e);
#ifdef NON_MATCHING   /* first draft */
void func_00560430(Obj250L *p, EffectPart *e) {
    u8 *a = *(u8 **)((u8 *)p->unk1F4 + 0x18);
    u8 *b = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    s32 k = *(s16 *)(a + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024);
    u8 *t = *(u8 **)(a + 0x808) + k * 0x98;
    EffectCurve *c;
    u32 i;

    for (i = 0; i < *(u32 *)(t + 4); i++) {
        c = (EffectCurve *)(b + *(s32 *)(b + 4)) + *(s32 *)(t + i * 4 + 8);
        if (c->what == 0xB) {
            *(f32 *)((u8 *)e + 0x50 + i * 4) = 1.0f - func_005607B0((CurveKey *)(b + c->keys), p->unk10, c->n) / 16.0f;
        }
    }
}
#endif

/* Moves part e (number n + 1 of them) of effect p to its frame's place. */
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
#ifdef NON_MATCHING   /* first draft */
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n) {
    extern f32 D_003062E0[16];      /* the camera's matrix */
    f32 m[16];
    f32 v[4];
    EffectPose pose;
    u8 *q = (u8 *)e;

    if (n == 0 || e == NULL) {
        return 0;
    }
    pose.pos[0] = 0.0f;
    pose.pos[1] = 0.0f;
    pose.pos[2] = 0.0f;
    pose.scale[0] = 1.0f;
    pose.scale[1] = 1.0f;
    pose.scale[2] = 1.0f;
    pose.rot[0] = 0;
    pose.rot[1] = 0;
    pose.rot[2] = 0;
    pose.rot[3] = 0;
    func_00560080(p, &pose, p->unk206, n - 1);
    func_00560430(p, e);
    if (p->mtx != NULL) {
        func_001913A0(v, pose.pos, (f32 *)p->mtx);
    } else {
        v[0] = pose.pos[0];
        v[1] = pose.pos[1];
        v[2] = pose.pos[2];
    }
    if (e->unk4 & 0x80000) {
        func_00190E00(m, D_003062E0);
        func_00191410(v, m);
    }
    *(f32 *)(q + 0x24) = p->ofs[0] + v[0];
    *(f32 *)(q + 0x28) = p->ofs[1] + v[1];
    *(f32 *)(q + 0x2C) = p->ofs[2] + v[2];
    *(s16 *)(q + 0x30) = pose.rot[0];
    *(s16 *)(q + 0x32) = pose.rot[1];
    *(s16 *)(q + 0x34) = pose.rot[2];
    *(s16 *)(q + 0x36) = pose.rot[3];
    *(f32 *)(q + 0x38) = pose.scale[0];
    *(f32 *)(q + 0x3C) = pose.scale[1];
    *(f32 *)(q + 0x40) = pose.scale[2];
    *(f32 *)(q + 0xC) = *(f32 *)&p->unk208[0];
    *(f32 *)(q + 0x10) = *(f32 *)&p->unk208[4];
    *(f32 *)(q + 0x14) = *(f32 *)&p->unk208[8];
    *(s32 *)(q + 0x20) = 0;
    *(s32 *)(q + 0x1C) = 0;
    return 1;
}
#endif

#define STATE(p, i) ((p)->unk8[i])

/* All its parts, then a frame (2) on. */
#define MOVE_PARTS(p) \
    l = (PartList *)(p)->partIds; \
    for (i = 0; i < (p)->nparts; i++) { \
        (p)->unkF4[i] = func_00620ED0(p, l->parts[i], l->ids[i]); \
    } \
    (p)->unk10 += 2;

/* An effect that plays: after its wait (unkC), for its length (unkE); then it goes (unk1FF 1: its
   parts too when they are its own), stays hidden (2) or starts again. */
void func_006217F0(Obj250L *p);
#ifdef NON_MATCHING   /* a jump to a jump kept in the original */
void func_006217F0(Obj250L *p) {
    PartList *l;
    s32 i;

    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0)++;
        p->unk1 = 0;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    case 1:
        switch (STATE(p, 1)) {
        case 0:
            if (--p->unkC >= 0) {
                break;
            }
            p->unk1 = 1;
            STATE(p, 1)++;
            p->pos.x = p->ofs[0];
            p->pos.y = p->ofs[1];
            p->pos.z = p->ofs[2];
        case 1:
            p->unkE -= 2;
            if (p->unkE < 0) {
                if (p->unk1FF == 2) {
                    STATE(p, 1)++;
                } else {
                    STATE(p, 0) = 0;
                    STATE(p, 1) = 0;
                    if (p->unk1FF == 1) {
                        if (p->flags & 0x2000) {
                            func_00621540(p);
                        }
                        func_00620530(p);
                    } else {
                        p->unkE = p->unk240;
                        p->unk10 = 0;
                    }
                }
                break;
            }
            MOVE_PARTS(p)
            break;
        case 2:
            break;
        }
        break;
    }
}
#endif

/* A flame at the muzzle keeps to it: the item's place and the way it points. */
void func_00542290(Obj250L *p) {
    extern f32 D_00239E94;
    extern f32 D_00239CDC;          /* pi / 2 */
    DrawObjFull *o = p->target;
    ItemObj *it = D_003967D0[o->unkC7C].obj;
    Vec3 v;
    f32 m[16];

    func_001913A0(&v.x, (f32 *)D_006E5940[(u16)o->unkCA8].unk38, it->mat);
    v.x += it->pos[0];
    v.y += it->pos[1];
    v.z += it->pos[2];
    func_0018F7C0(m);
    func_0018FB70(D_00239E94, m);
    func_0018FAD0(D_00239CDC, m);
    func_00190DB0(m, it->mat);
    func_00190ED0((f32 *)&p->unk50, m);
    *(Vec3 *)p->ofs = v;
}

/* The flame thrown while o fires (unk5 0): every 5 frames another puff (unk5 1), until o stops. */
void func_00542030(Obj250L *p) {
    DrawObjFull *o = p->target;
    PartList *l;
    s32 i;

    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0)++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->unk12 = 5;
        p->unk174[0x1E0 - 0x174] = 0;
    case 1:
        if (p->unk174[0x1E0 - 0x174] == 0) {
            if (o->act[0] != 2 || o->act[1] != 2) {
                p->unk174[0x1E0 - 0x174] = 1;
            }
        }
        switch (STATE(p, 1)) {
        case 0:
            p->unk1 = 1;
            STATE(p, 1)++;
            p->pos = *(Vec3 *)p->ofs;
        case 1:
            if (p->unk5 == 0) {
                if (p->unk1 != 0) {
                    if (--p->unkE < 0) {
                        p->unk1 = 0;
                    }
                }
                if (p->unk174[0x1E0 - 0x174] != 0) {
                    STATE(p, 0)++;
                    STATE(p, 1) = 0;
                    p->unk1 = 0;
                    break;
                }
                if (--p->unk12 <= 0) {
                    p->unk12 = 5;
                    p->unkC++;
                    if (p->unkC >= 4) {
                        p->unkC = 0;
                    }
                    func_00542290(p);
                    func_00541EC0(o, (f32 *)p->mtx, p->ofs, p->unk4, p->unkC | 0x80000000);
                }
            } else {
                if (--p->unkE < 0) {
                    STATE(p, 0)++;
                    STATE(p, 1) = 0;
                    p->unk1 = 0;
                    break;
                }
            }
            MOVE_PARTS(p)
            break;
        }
        break;
    case 2:
        func_00621540(p);
        func_00620530(p);
        break;
    }
}

/* What comes off an empty weapon: by its step. */
void func_0055F870(Obj250L *p) {
    extern void (*D_006D5BE8[])(Obj250L *p);

    D_006D5BE8[STATE(p, 0)](p);
}

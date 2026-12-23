#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "message.h"
#include "vecinl.h"

/* A cutscene's effects: made and moved like the others (effects.c, effectupd.c), but from the scene's own
   data (defdat<room>.bin and the model def<room>, func_001D43E0). */

/* The scene's effect data in the work memory (unk4C). */
#define SCENE_MODEL (D_00306590.unk4C + 0x2FF000)   /* its model slot, then the kinds it has */
#define SCENE_DATA (D_00306590.unk4C + 0x301000)    /* (Obj250L.unk1F4) [6] the slot, [7] the definitions */
#define SCENE_FIRST (D_00306590.unk4C + 0x301100)   /* by effect: its first definition */
#define SCENE_COUNT (D_00306590.unk4C + 0x301300)   /* and how many */

typedef struct {
    s32 parts;          /* 0x00: offset of its parts */
    u8 unk4[8];
    u16 nparts;         /* 0x0C */
    u8 unkE[4];
    s16 frames;         /* 0x12 */
} SceneEffectDef;       /* 0x14 */

/* What effects a scene can ask for (6 bytes each, a negative id ends them). */
typedef struct {
    s16 id;
    u8 shown;           /* 0x02: a bit per part */
    u8 every;           /* 0x03: (0x100) made again after so many frames; (0x400) nearer the camera */
    u16 flags;          /* 0x04: 1 follows its matrix, 2 over and over, 4 stays, 0x10 only at its place, 0x40 / 0x60 turned,
                           0x80 from it alone, 0x100 again and again, 0x800 any way round, 0x1000 faces the camera */
} SceneEffect;

typedef struct {
    s16 v[4];
} Rot4;

extern SceneEffect D_006DFAB0[];
extern u8 D_00343030[];
extern f32 D_00239E94;          /* -pi / 2 */
extern f32 D_00239CDC;          /* pi / 2 */
extern f32 D_00306338[3];       /* the camera */
extern f32 D_00306344[3];       /* and what it looks at */
extern f32 D_0030635C[3];       /* its up */

ret_u16 func_001ADEF0(s32 a);
void func_0018F7C0(f32 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_00190DB0(f32 *a, const f32 *b);
void func_001911F0(f32 *m, const f32 *dir, const f32 *up);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_006216E0(Obj250L *p, s16 kind);
EffectPart *func_00620610(void);
void func_00621540(Obj250L *p);
void func_00620530(Obj250L *p);
void func_00650960(Obj250L *p);
void func_00650DE0(Obj250L *p);
void func_00650E30(Obj250L *p);

/* The matrix an effect of a scene follows: bone n of set (or, thing != 0, of thing) i. */
s32 func_005BF410(s32 i, s32 n, s32 thing) {
    if (thing != 0) {
        return *(s32 *)(*(s32 *)((u8 *)D_0035FFD0.things + i * 0x11A0 + 0x70) + n * 4);
    }
    return *(s32 *)(FIELD((void *)D_0035FFD0.sets[i].id, s32, 0x34) + n * 4 + 0x820);
}

/* Which of the scene's kinds id is (-1: it hasn't got it). */
s16 func_00650890(s16 id) {
    u8 *m = (u8 *)SCENE_MODEL;
    s32 i;

    for (i = 0; i < *(s16 *)(m + 0x820); i++) {
        if (id == *(s16 *)(m + i * 2 + 0x824)) {
            return i;
        }
    }
    return -1;
}

void func_00650800(Obj250L *p, u16 id, s16 variant);
#ifdef NON_MATCHING   /* a store scheduled earlier */
void func_00650800(Obj250L *p, u16 id, s16 variant) {
    u8 *first = (u8 *)SCENE_FIRST;

    p->id = id;
    p->unk23A = func_00650890(id);
    p->unk206 = variant + first[id];
}
#endif

/* A new effect id. */
Obj250L *func_006508F0(s32 id);
#ifdef NON_MATCHING   /* s0 and s1 swapped */
Obj250L *func_006508F0(s32 id) {
    s16 kind = func_00650890((s16)id);
    Obj250L *p;

    if (kind != -1) {
        if ((p = func_00620280(NULL, 0, 1)) != NULL) {
            func_006216E0(p, kind);
        }
        return p;
    }
    return NULL;
}
#endif

#define BUILT(p) ((void *)&(p)->unk50)

/* Makes the scene's effect id at pos, turned by rot, of the matrix m (each may be NULL). A negative id: one
   made again by another (func_00650DE0). */
s32 func_00650200(s16 id, f32 *m, f32 *pos, s16 *rot);
#ifdef NON_MATCHING   /* register allocation */
s32 func_00650200(s16 id, f32 *m, f32 *pos, s16 *rot) {
    f32 turn[16];
    s16 any[4];
    SceneEffect *e;
    SceneEffectDef *def;
    EffectPartDef *part;
    PartList *l;
    EffectPart *ep;
    Obj250L *p;
    u8 *counts;
    s32 *data;
    s32 again;
    s32 i;

    counts = (u8 *)SCENE_COUNT;
    if (id < 0) {
        id = -id;
        again = 1;
    } else {
        again = 0;
    }
    for (e = D_006DFAB0; e->id != id; e++) {
        if (e->id < 0) {
            return -1;
        }
    }
    p = func_006508F0(e->id);
    if (p == NULL) {
        return -1;
    }
    func_00650800(p, e->id, (u16)func_001ADEF0(1) % counts[e->id]);
    data = (s32 *)SCENE_DATA;
    def = (SceneEffectDef *)data[7] + (u16)p->unk206;
    part = (EffectPartDef *)(data[7] + def->parts);
    p->unk0 = 1;
    p->unk1 = 0;
    p->unkC = 0;
    p->unk240 = def->frames;
    p->unkE = def->frames;
    p->unk10 = 0;
    p->unk12 = e->every;
    p->update = func_00650960;
    p->kind = 0xDE;
    p->unk4 = id;
    p->draw = D_00343030;
    p->unk23C = e->flags & ~0x100;
    p->unk1F4 = data;
    p->unk1F8 = data[6];
    p->ofs[2] = 0.0f;
    p->ofs[1] = 0.0f;
    p->ofs[0] = 0.0f;
    if ((e->flags & 0x100) && again == 0) {
        p->unkC = 0;
        p->unkE = e->every != 0 ? e->every : p->unkE / 2;
        p->unk23E = -id;
        if (pos != NULL) {
            p->pos = *(Vec3 *)pos;
        } else {
            p->pos.z = 0.0f;
            p->pos.y = 0.0f;
            p->pos.x = 0.0f;
        }
        if (rot != NULL) {
            *(Rot4 *)p->rot = *(Rot4 *)rot;
        } else {
            p->rot[2] = 0;
            p->rot[1] = 0;
            p->rot[0] = 0;
        }
        p->mtx = (Mat44 *)m;
        p->update = func_00650DE0;
        return 0;
    }
    if (m != NULL) {
        p->unk50 = *(Mat44 *)m;
        p->mtx = &p->unk50;
        p->target = m;
    } else {
        func_0018F7C0(BUILT(p));
        p->mtx = NULL;
        p->unk23C &= ~1;
    }
    if (e->flags & 0x800) {
        any[1] = func_001ADEF0(1);
        if (rot == NULL) {
            any[2] = 0;
            rot = any;
            any[0] = 0;
        } else {
            rot[1] += any[1];
        }
    }
    if (rot != NULL && (rot[0] != 0 || rot[1] != 0 || rot[2] != 0)) {
        p->unk23C |= 8;
        p->rot[0] = rot[0];
        p->rot[1] = rot[1];
        p->rot[2] = rot[2];
        p->rot[3] = rot[3];
        func_0018F7C0(turn);
        func_00340310(rot[0], rot[1], rot[2], turn);
        func_00190DB0(BUILT(p), turn);
        if (m == NULL) {
            p->mtx = &p->unk50;
        }
    }
    l = (PartList *)p->partIds;
    p->flags = 0x5A193;
    p->nparts = 0;
    for (i = 0; i < def->nparts; i++, part++) {
        ep = func_00620610();
        if (ep != NULL) {
            ep->owner = p;
            ep->unk2 = func_00650890(part->unk4);
            ep->unk1 = part->unk5;
            ep->unk4 = p->flags;
            l->ids[i] = part->unk6;
            l->parts[i] = ep;
            p->nparts++;
            if (!(e->shown & (1 << i))) {
                ep->unk4 |= 0x800;
            }
        } else {
            l->ids[i] = -1;
            l->parts[i] = NULL;
        }
    }
    p->unk23E = 0;
    if (pos != NULL) {
        *(Vec3 *)p->ofs = *(Vec3 *)pos;
        if (m != NULL) {
            *(Vec3 *)p->unkD8 = *(Vec3 *)pos;
            if (p->unk23C & 0x80) {
                func_003404F0(p->ofs, m + 12, pos);
                func_0018F7C0(BUILT(p));
            } else {
                func_001913A0(p->ofs, p->unkD8, BUILT(p));
            }
        }
    } else {
        p->unkD8[2] = 0.0f;
        p->unkD8[1] = 0.0f;
        p->unkD8[0] = 0.0f;
        p->ofs[2] = 0.0f;
        p->ofs[1] = 0.0f;
        p->ofs[0] = 0.0f;
    }
    if ((p->unk23C & 0x10) && m != NULL) {
        func_0018F7C0(BUILT(p));
        p->unk50.m[3][0] = m[12];
        p->unk50.m[3][1] = m[13];
        p->unk50.m[3][2] = m[14];
    }
    if (e->flags & 0x60) {
        func_0018F7C0(turn);
        func_0018FB70(D_00239E94, turn);
        if (e->flags & 0x40) {
            func_0018FAD0(D_00239CDC, turn);
        }
        func_00190D50(BUILT(p), turn, BUILT(p));
    }
    if (e->flags & 0x1000) {
        p->update = func_00650E30;
        return 0;
    }
    return 0;
}
#endif

s8 func_00650AE0(Obj250L *p, EffectPart *e, s16 n, s16 flags);

/* All its parts at this frame; gone at its end. */
#define PLAY(p, l, i, flags)                                                 \
    l = (PartList *)(p)->partIds;                                           \
    if ((p)->unkE < 0) {                                                    \
        if (!((p)->unk23C & 4)) {                                           \
            func_00621540(p);                                               \
            func_00620530(p);                                               \
        }                                                                   \
    } else {                                                                \
        for (i = 0; i < (p)->nparts; i++) {                                 \
            (p)->unkF4[i] = func_00650AE0(p, l->parts[i], l->ids[i], flags); \
        }                                                                   \
        (p)->unkE -= 2;                                                     \
        (p)->unk10 += 2;                                                    \
    }

/* A scene's effect each frame: after its matrix when it follows it, over and over when it's one of those. */
#ifdef NON_MATCHING   /* a load scheduled later */
void func_00650960(Obj250L *p) {
    f32 turn[16];
    PartList *l;
    s32 i;

    if (p->unk8[0] == 0) {
        p->unk8[0] = 1;
        p->unk1 = 1;
    }
    if (p->unk23C & 1) {
        p->unk50 = *(Mat44 *)p->target;
        if (p->unk23C & 8) {
            func_0018F7C0(turn);
            func_00340310(p->rot[0], p->rot[1], p->rot[2], turn);
            func_00190DB0(BUILT(p), turn);
        }
        func_001913A0(p->ofs, p->unkD8, BUILT(p));
    }
    if (p->unkE < 0 && (p->unk23C & 2)) {
        p->unkE = p->unk240;
        p->unk10 = 0;
    }
    PLAY(p, l, i, p->unk23E)
}
#endif

/* One that makes another every so many frames. */
void func_00650DE0(Obj250L *p) {
    if (p->unkC-- < 0) {
        func_00650200(p->unk23E, (f32 *)p->mtx, &p->pos.x, p->rot);
        p->unkC = p->unkE;
    }
}

/* One that stays at a place of the picture: the camera's matrix is its own. */
#ifdef NON_MATCHING   /* a load scheduled later */
void func_00650E30(Obj250L *p) {
    f32 m[16];
    f32 dir[3];
    PartList *l;
    s32 i;

    func_0018F7C0(m);
    if (p->unk8[0] == 0) {
        p->unk8[0] = 1;
        p->unk1 = 1;
        p->unk50 = *(Mat44 *)m;
        p->mtx = NULL;
        p->pos = *(Vec3 *)p->ofs;
    }
    dir[0] = -(D_00306344[0] - D_00306338[0]);
    dir[1] = -(D_00306344[1] - D_00306338[1]);
    dir[2] = -(D_00306344[2] - D_00306338[2]);
    func_001911F0(m, dir, D_0030635C);
    func_001913A0(p->ofs, &p->pos.x, m);
    p->unk50 = *(Mat44 *)m;
    p->mtx = &p->unk50;
    p->ofs[0] += D_00306338[0];
    p->ofs[1] += D_00306338[1];
    p->ofs[2] += D_00306338[2];
    PLAY(p, l, i, 0)
}
#endif

typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 scale[3];       /* 0x0C */
    s16 rot[4];         /* 0x18 */
} EffectPose;

/* A curve of an effect's part (8 bytes): its keys, how many, what it moves. */
typedef struct {
    s32 keys;           /* 0x0: offset */
    s16 n;              /* 0x4 */
    s16 what;           /* 0x6 */
} EffectCurve;

void func_00560080(Obj250L *p, EffectPose *out, u16 id, s32 n);
void func_00560680(Obj250L *p, EffectPart *e, u16 id, s32 n);
f32 func_005607B0(void *k, s32 frame, s32 n);
void func_006214C0(Obj250L *p, EffectPart *e, f32 f);

/* Moves part e (number n + 1 of them) of effect p to its frame's place (flags: unused). */
#ifdef NON_MATCHING   /* register allocation */
s8 func_00650AE0(Obj250L *p, EffectPart *e, s16 n, s16 flags) {
    EffectPose pose;
    Vec3 v;
    s32 *data;
    u8 *model;
    u8 *b;
    EffectCurve *c;
    s32 mesh;
    u32 i;

    if (n == 0 || e == NULL) {
        return 0;
    }
    pose.pos[2] = 0.0f;
    pose.pos[1] = 0.0f;
    pose.pos[0] = 0.0f;
    pose.scale[2] = 1.0f;
    pose.scale[1] = 1.0f;
    pose.scale[0] = 1.0f;
    pose.rot[2] = 0;
    pose.rot[1] = 0;
    pose.rot[0] = 0;
    pose.rot[3] = 0;                    /* (the original leaves it) */
    func_00560080(p, &pose, p->unk206, n - 1);
    data = p->unk1F4;
    model = (u8 *)data[6];
    b = (u8 *)data[7];
    mesh = *(s16 *)(model + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024) * 0x98;
    for (i = 0; i < *(u32 *)(mesh + *(s32 *)(model + 0x808) + 4); i++) {
        c = (EffectCurve *)(b + *(s32 *)(b + 4)) + *(s32 *)(mesh + *(s32 *)(model + 0x808) + i * 4 + 8);
        if (c->what == 0xB) {
            *(f32 *)((u8 *)e + 0x50 + i * 4) = 1.0f - func_005607B0(b + c->keys, p->unk10, c->n) / 16.0f;
        }
    }
    if (p->unk23C & 0x200) {
        func_00560680(p, e, p->unk206, n - 1);
    } else {
        *(f32 *)((u8 *)e + 0x20) = 0.0f;
        *(f32 *)((u8 *)e + 0x1C) = 0.0f;
    }
    if (p->mtx != NULL) {
        func_001913A0(&v.x, pose.pos, (f32 *)p->mtx);
    } else {
        v = *(Vec3 *)pose.pos;
    }
    e->pos[0] = p->ofs[0] + v.x;
    e->pos[1] = p->ofs[1] + v.y;
    e->pos[2] = p->ofs[2] + v.z;
    e->rot[0] = pose.rot[0];
    e->rot[1] = pose.rot[1];
    e->rot[2] = pose.rot[2];
    e->rot[3] = pose.rot[3];
    *(Vec3 *)e->scale = *(Vec3 *)pose.scale;
    e->colour[2] = 1.0f;
    e->colour[1] = 1.0f;
    e->colour[0] = 1.0f;
    if (p->unk23C & 0x400) {
        vec_add(e->pos, p->unk50.m[3]);
        func_006214C0(p, e, p->unk12);
        e->pos[0] -= p->unk50.m[3][0];
        e->pos[1] -= p->unk50.m[3][1];
        e->pos[2] -= p->unk50.m[3][2];
    }
    return 1;
}
#endif

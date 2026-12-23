#include "common.h"
#include "options.h"
#include "object.h"
#include "thing.h"
#include "effect.h"

/* GAME.BIN: the leeches the man of leeches (leechman.c) is made of: 25 effects (0xA0 on), each at a place
   of one of his bones, and one (0xB9) that lets single ones fall as he goes, beats and is hit. */

typedef struct {
    s16 id;             /* 0x0: the effect */
    s16 part;           /* 0x2: the bone */
    f32 ofs[3];         /* 0x4 */
} BodyLeech;

typedef struct {
    s32 v[16];
} MtxWords;

/* Where a part is on a frame (effectupd.c). */
typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 scale[3];       /* 0x0C */
    s16 rot[4];         /* 0x18 */
} EffectPose;

typedef void (*EffectFn)(Obj250L *p);

extern BodyLeech D_006D4D10[27];
extern EffectFn D_006D4EC0[];   /* one of his body, by step */
extern u8 *D_006D4F00[3];       /* the bones they fall from, by why */
extern EffectFn D_006D4F10[];   /* one that falls, by step */
extern s8 D_0023A790[8];        /* how long one waits, by why */
extern u8 D_00343030[];         /* (their usual drawing) */
extern f32 D_00239D20;          /* -0.98 */
extern f32 D_00239D24;          /* 0.05 */

ret_u16 func_001ADEF0(s32 which);
void func_0018F7C0(f32 *m);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
f32 func_00191BD0(f32 x);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00560080(Obj250L *p, EffectPose *out, u16 id, s32 n);
void func_00560400(s32 unused, void **out, s32 n);
void func_00560430(Obj250L *p, EffectPart *e);
void func_00560680(Obj250L *p, EffectPart *e, u16 id, s32 n);
s32 func_00620530(Obj250L *p);
Obj250L *func_00620B70(s16 id);
void func_00620C50(Obj250L *p, void *def, void *parts, s32 mask);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_006214C0(Obj250L *p, EffectPart *e, f32 a);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);

void func_00542680(Obj250L *p);
s32 func_005427C0(Obj250L *p, EffectPart *e, s32 n);
void func_00542A10(Obj250L *p);
Obj250L *func_00542BA0(Thing *t, u8 why, u8 n);
void func_00542D00(Obj250L *p);
void func_00543240(Obj250L *p);

#define RND(mask) (func_001ADEF0(1) & 0xFFFF & (mask))
#define HAS_BODY(t) FIELD(t, u8, 0xD33)

/* Makes them for t (def 8: two more; or a player's character that is one). */
void func_00542390(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00542390(Thing *t) {
    void *def[2];
    BodyLeech *b;
    Obj250L *p;
    s32 n;
    s32 i;

    if (D_00306590.unk1A != 0x1C || t == NULL || t->kind != 0x1B) {
        return;
    }
    HAS_BODY(t)++;
    n = 25;
    if (t->type == 2) {
        if (t->def == 8) {
            n += 2;
        }
    } else if (t->type != 0) {
        return;
    }
    p = func_00620B70(0xB9);
    if (p != NULL) {
        p->unk1 = 0;
        p->unk4 = 0x80;
        p->update = func_00542A10;
        p->kind = 0xB;
        p->unk4 = 0x80;
        p->draw = D_00343030;
        p->target = t;
        p->unkC = 0;
    }
    for (i = 0; i < n; i++) {
        b = &D_006D4D10[i];
        p = func_00620B70(b->id);
        if (p != NULL) {
            func_00621600(p, b->id, 0);
            func_00560400((s32)p, def, (u16)p->unk206);
            p->update = func_00542680;
            p->kind = 0xB;
            p->unk4 = i;
            p->draw = D_00343030;
            p->mtx = ((Mat44 **)((u8 *)t->model + 0x820))[b->part];
            func_00190ED0((f32 *)&p->unk50, (f32 *)p->mtx);
            *(Vec3 *)p->unkD8 = *(Vec3 *)b->ofs;
            p->flags = 0x1A193;
            func_00620C50(p, def[0], def[1], 0);
            p->target = t;
            p->owner = (DrawObjFull *)t;
        }
    }
}
#endif

/* Three to six fall at pos (his attack, func_006039D0). */
void func_00542590(Thing *t, f32 *pos);
#ifdef NON_MATCHING   /* first draft */
void func_00542590(Thing *t, f32 *pos) {
    s32 n = RND(3) + 3;
    Obj250L *p;
    s32 i;

    for (i = 0; i < n; i++) {
        p = func_00620DB0(NULL, pos, 0, 0xB9, 0, 0x1A193, func_00542D00);
        if (p != NULL) {
            p->kind = 0xB;
            p->unk4 = 0x80;
            p->unk5 = 3;
            p->unk1 = 0;
            p->unkE4[1] = 5.0f + t->pos[1];
            p->unkC = RND(7);
            p->target = t;
        }
    }
}
#endif

/* One of his body: gone when he is in another room. */
void func_00542680(Obj250L *p) {
    Thing *t = p->target;

    if (t == NULL || D_00306590.unk1C != t->scenario) {
        p->unk8[0] = 2;
        if (t != NULL) {
            HAS_BODY(t) = 0;
        }
    }
    D_006D4EC0[p->unk8[0]](p);
}

void func_005426E0(Obj250L *p);

void func_005426D0(Obj250L *p) {
    p->unk8[0] = 1;
    p->unk1 = 1;
    func_005426E0(p);
}

/* Goes with its bone, over and over. */
void func_005426E0(Obj250L *p) {
    PartList *l;
    s32 i;

    *(MtxWords *)&p->unk50 = *(MtxWords *)p->mtx;
    func_001913A0(p->ofs, p->unkD8, (f32 *)p->mtx);
    if (p->unkE < 0) {
        p->unkE = p->unk240;
        p->unk10 = 0;
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        p->unkF4[i] = func_005427C0(p, l->parts[i], l->ids[i]);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

/* Moves part e (number n + 1 of them) of p to its frame's place (as func_00620ED0), its texture too. */
s32 func_005427C0(Obj250L *p, EffectPart *e, s32 n);
#ifdef NON_MATCHING   /* first draft */
s32 func_005427C0(Obj250L *p, EffectPart *e, s32 n) {
    EffectPose pose;
    f32 v[4];
    s32 i;

    if (e == NULL || n == 0) {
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
    pose.rot[3] = 0;
    func_00560080(p, &pose, p->unk206, n - 1);
    func_00560430(p, e);
    func_00560680(p, e, p->unk206, n - 1);
    if (p->mtx != NULL) {
        func_001913A0(v, pose.pos, (f32 *)p->mtx);
    } else {
        v[0] = pose.pos[0];
        v[1] = pose.pos[1];
        v[2] = pose.pos[2];
    }
    for (i = 0; i < 3; i++) {
        e->pos[i] = p->ofs[i] + v[i];
    }
    e->colour[0] = p->colour[0];
    e->colour[1] = p->colour[1];
    e->colour[2] = p->colour[2];
    if (!(p->unk4 & 0x80)) {        /* (nearer the camera, with its bone's place) */
        for (i = 0; i < 3; i++) {
            e->pos[i] += p->unk50.m[3][i];
        }
        func_006214C0(p, e, 20.0f);
        for (i = 0; i < 3; i++) {
            e->pos[i] -= p->unk50.m[3][i];
        }
    } else {
        pose.rot[2] += p->rot[2];
    }
    e->rot[0] = pose.rot[0];
    e->rot[1] = pose.rot[1];
    e->rot[2] = pose.rot[2];
    e->rot[3] = pose.rot[3];
    *(Vec3 *)e->scale = *(Vec3 *)pose.scale;
    return 1;
}
#endif

void func_005429E0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* Lets them fall, as his unkC37 says: 1 now and then, 2, 4 when he beats, 8, 0x10 when he hits (left, right). */
void func_00542A10(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_00542A10(Obj250L *p) {
    Thing *t = p->target;
    s32 i;

    if (t == NULL || D_00306590.unk1C != t->scenario) {
        if (t != NULL) {
            HAS_BODY(t) = 0;
        }
        func_00621540(p);
        func_00620530(p);
        return;
    }
    if ((t->unkC37 & 1) && --p->unkC < 0) {
        func_00542BA0(t, 0, 0);
        p->unkC = RND(0xF) + 15;
    }
    if (t->unkC37 & 2) {
        for (i = 0; i < 6; i++) {
            func_00542BA0(t, 1, i);
        }
    } else if (t->unkC37 & 4) {
        for (i = 0; i < 6; i++) {
            func_00542BA0(t, 1, i | 0x80);
        }
    }
    if (t->unkC37 & 8) {
        for (i = 0; i < 10; i++) {
            func_00542BA0(t, 2, i);
        }
    } else if (t->unkC37 & 0x10) {
        for (i = 0; i < 10; i++) {
            func_00542BA0(t, 2, i | 0x80);
        }
    }
}
#endif

/* One falls from one of the bones for `why` (n & 0x80: the other arm's, 5 on). */
Obj250L *func_00542BA0(Thing *t, u8 why, u8 n);
#ifdef NON_MATCHING   /* first draft */
Obj250L *func_00542BA0(Thing *t, u8 why, u8 n) {
    f32 at[3] = { 0 };
    Obj250L *p;
    u8 bone;

    bone = D_006D4F00[why][RND(0xF)];
    if (n & 0x80) {
        bone += 5;
    }
    p = func_00620DB0(NULL, at, 0, 0xB9, 0, 0x1A193, func_00542D00);
    if (p != NULL) {
        p->kind = 0xB;
        p->unk4 = 0x80;
        p->unk5 = why;
        p->unk1 = 0;
        p->unkE4[1] = 5.0f + t->pos[1];
        p->unk32 = bone;
        p->unkC = D_0023A790[why] + RND(0xF);
        p->target = t;
        p->owner = (DrawObjFull *)t;
        FIELD(p, s16, 0x9C) = func_001ADEF0(1);
    }
    return p;
}
#endif

void func_00542D00(Obj250L *p) {
    D_006D4F10[p->unk8[0]](p);
}

void func_005430A0(Obj250L *p);

/* One that falls starts: by why (unk5) how fast. */
void func_00542D20(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_00542D20(Obj250L *p) {
    s16 skip;
    f32 *m;

    p->unk8[0] = 1;
    p->unk1 = 1;
    skip = RND(0xE);
    if (skip >= p->unk240) {
        skip = 0;
    }
    p->unkE -= skip;
    p->unk10 = skip;
    if (p->unk5 != 3) {
        m = ((f32 **)((u8 *)((Thing *)p->target)->model + 0x820))[p->unk32];
        p->pos.x = m[12] + (f32)(s32)(RND(0x1F) - 15);
        p->pos.y = m[13] + (f32)(s32)(RND(0x1F) - 15);
        p->pos.z = m[14] + (f32)(s32)(RND(0x1F) - 15);
    } else {
        p->pos.x = p->ofs[0] + (f32)(s32)(RND(0xF) - 7);
        p->pos.y = p->ofs[1] + (f32)(s32)(RND(0xF) - 7);
        p->pos.z = p->ofs[2] + (f32)(s32)(RND(0xF) - 7);
    }
    p->unk234 = RND(0xFFFF);
    p->acc[0] = 0.0f;
    p->acc[1] = D_00239D20;
    p->acc[2] = 0.0f;
    p->rot[2] = func_001ADEF0(1);
    p->vel[0] = 0.0f;
    switch (p->unk5) {
    case 0:
        p->vel[1] = (f32)(s32)RND(3);
        p->vel[2] = (f32)(s32)RND(3) / 10.0f;
        break;
    case 1:
        p->vel[1] = 1.0f + (f32)(s32)RND(3);
        p->vel[2] = (f32)(s32)RND(0xF) / 10.0f;
        break;
    case 2:
        p->vel[1] = 3.0f + (f32)(s32)RND(7);
        p->vel[2] = (f32)(s32)RND(0x1F) / 10.0f;
        break;
    case 3:
        p->vel[1] = 3.0f + (f32)(s32)RND(3);
        p->vel[2] = (f32)(s32)RND(0x1F) / 10.0f;
        break;
    }
    p->unkF0 = D_00239D24;
    func_005430A0(p);
}
#endif

/* It falls; on the ground (unkE4[1]) it lies on a side for 15 frames. */
void func_005430A0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_005430A0(Obj250L *p) {
    f32 m[16];
    f32 v[3];
    s32 i;

    func_0018F7C0(m);
    func_00340310(0, p->unk234, 0, m);
    func_001913A0(v, p->unkD8, m);
    p->ofs[0] = p->pos.x + v[0];
    p->ofs[1] = p->pos.y + v[1];
    p->ofs[2] = p->pos.z + v[2];
    for (i = 0; i < 3; i++) {
        p->unkD8[i] += p->vel[i];
        p->vel[i] += p->acc[i];
    }
    if (p->ofs[1] <= p->unkE4[1]) {
        p->ofs[1] = p->unkE4[1];
        p->rot[2] = RND(1) ? 0x4000 : 0xC000;
        p->unk12 = 15;
        p->unk8[0] = 2;
    }
    func_00543240(p);
}
#endif

/* Then it fades. */
void func_005431D0(Obj250L *p) {
    func_00543240(p);
    if (--p->unk12 < 0) {
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f) {
            func_00621540(p);
            func_00620530(p);
        }
    }
}

/* Its parts, turned as it is. */
void func_00543240(Obj250L *p) {
    PartList *l;
    EffectPart *e;
    s32 i;

    if (p->unkE < 0) {
        p->unkE = p->unk240;
        p->unk10 = 0;
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        e = l->parts[i];
        p->unkF4[i] = func_005427C0(p, e, l->ids[i]);
        e->rot[2] += FIELD(p, s16, 0x9C);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

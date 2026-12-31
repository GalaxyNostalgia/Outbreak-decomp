#include "common.h"
#include "options.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "effect.h"
#include "shot.h"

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
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00340FC0(f32 len, const f32 *dir, const f32 *base, f32 *out);
ret_u16 func_001ADEF0(s32 a);
void func_001B2870(const char *fmt, ...);
void func_00541EC0(DrawObjFull *o, f32 *m, f32 *pos, s32 a, u32 b);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);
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

f32 func_00191BD0(f32 x);       /* the fraction */

/* Its texture moves (curves 9 and 10 of part n of definition id). */
void func_00560680(Obj250L *p, EffectPart *e, u16 id, s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_00560680(Obj250L *p, EffectPart *e, u16 id, s32 n) {
    u8 *b = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    EffectTrack *t = (EffectTrack *)(b + *(s32 *)(b + id * 0x14 + 8)) + n;
    EffectCurve *c = (EffectCurve *)(b + t->curves);
    s32 i;

    for (i = 0; i < t->n; i++, c++) {
        switch (c->what) {
        case 9:
            FIELD(e, f32, 0x1C) = func_00191BD0(func_005607B0((CurveKey *)(b + c->keys), p->unk10, c->n) / 4096.0f);
            break;
        case 0xA:
            FIELD(e, f32, 0x20) = func_00191BD0(func_005607B0((CurveKey *)(b + c->keys), p->unk10, c->n) / 4096.0f);
            break;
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
    *(f32 *)(q + 0xC) = p->colour[0];
    *(f32 *)(q + 0x10) = p->colour[1];
    *(f32 *)(q + 0x14) = p->colour[2];
    *(s32 *)(q + 0x20) = 0;
    *(s32 *)(q + 0x1C) = 0;
    return 1;
}
#endif

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}


/* The end of an effect that played (unk1FF 1: it goes, 2: it stays hidden, else again). */
static inline void played(Obj250L *p) {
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
}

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
                played(p);
            } else {
                MOVE_PARTS(p)
            }
            break;
        case 2:
            break;
        }
        break;
    }
}
#endif

/* A flame at the muzzle keeps to it: the item's place and the way it points. */
#ifndef VERSION_F2
GAME_T(void, void *) func_00542290(Obj250L *p) {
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239CDC;
extern f32 D_00239DD8;
extern void *D_003967EC[][15];

GAME_T(void, void *) func_00542290(Obj250L *p) {
    Vec3 v;
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    u8 *temp_a1;

    u8 *temp_s0;

    temp_a1 = p->target;
    temp_s0 = *D_003967EC[FIELD(temp_a1, u8, 0xC8C)];
    if (temp_s0 != NULL) {
        func_001913A0(&v.x, (f32 *) D_006E5940[FIELD(temp_a1, u16, 0xCB8)].unk38, (const f32 *)((u8 *)temp_s0 + 0x1C0));
        v.x += FIELD(temp_s0, f32, 0x200);
        v.y += FIELD(temp_s0, f32, 0x204);
        v.z += FIELD(temp_s0, f32, 0x208);
        func_0018F7C0(sp30);
        func_0018FB70(D_00239DD8, sp30);
        func_0018FAD0(D_00239CDC, sp30);
        func_00190DB0(sp30, (const f32 *)((u8 *)temp_s0 + 0x1C0));
        func_00190ED0(p->unk50.m[0], sp30);
        p->ofs[0] = FIELD(&v.x, f32, 0);
        p->ofs[1] = FIELD(&v.x, f32, 4);
        p->ofs[2] = FIELD(&v.x, f32, 8);
    }
    return temp_s0;
}
#endif

/* The flame thrown while o fires (unk5 0): every 5 frames another puff (unk5 1), until o stops. */
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);

void func_00542030(Obj250L *p) {
    s32 var_s0;
    u8 temp_a1;
    u8 *temp_s0;

    temp_s0 = p->target;
    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 1;
        p->unk1F8 = FIELD(p->unk1F4, s32, 0x18);
        p->unk12 = 5;
        p->unk174[0x6C] = 0;
    case 1:
        if (p->unk174[0x6C] == 0) {
            if (FIELD(temp_s0, u8, 8) == 2) {
                temp_a1 = FIELD(temp_s0, u8, 9);
                if (((temp_a1 != 0x32) && (temp_a1 != 2)) || ((temp_a1 == 0x32) && ((s32)FIELD(temp_s0, u8, 0xA) < 0x14))) {
                    goto block_12;
                }
            } else {
block_12:
                p->unk174[0x6C] = 1;
            }
        }
        switch (p->unk8[1]) {
        case 0:
            p->unk1 = 1;
            p->unk8[1] += 1;
            p->pos.x = p->ofs[0];
            p->pos.y = p->ofs[1];
            p->pos.z = p->ofs[2];
        case 1:
            if (p->unk5 == 0) {
                if (p->unk1 != 0) {
                    p->unkE--;
                    if (((s16)(p->unkE)) < 0) {
                        p->unk1 = 0;
                    }
                }
                if (p->unk174[0x6C] != 0) {
                    func_00621540(p);
                    func_00620530(p);
                    return;
                }
                p->unk12--;
                if (((s16)(p->unk12)) <= 0) {
                    p->unk12 = 5;
                    p->unkC += 1;
                    if (p->unkC >= 4) {
                        p->unkC = 0;
                    }
                    if (func_00542290(p) == NULL) {
                        func_00621540(p);
                        func_00620530(p);
                        return;
                    }
                    F2_func_00544E90((u8 *) temp_s0, p->mtx->m[0], (u8 *) p->ofs, p->unk4, p->unkC | 0x80000000);
                    goto block_31;
                }
                var_s0 = 0;
                
                if (var_s0 < (s32)p->nparts) {
                    p->unkF4[var_s0] = func_00620ED0(p, FIELD((p->partIds + (var_s0 * 4)), EffectPart *, 0x20), (s32)FIELD((p->partIds + (var_s0 * 2)), s16, 0));
                    var_s0 += 1;
                    goto loop_34;
                }
                p->unk10 += 2;
                return;
            }
            p->unkE--;
            if (((s16)(p->unkE)) < 0) {
                p->unk8[0] += 1;
                p->unk8[1] = 0;
                p->unk1 = 0;
                return;
            }
block_31:
            var_s0 = 0;
loop_34:
            if (var_s0 < (s32)p->nparts) {
                p->unkF4[var_s0] = func_00620ED0(p, FIELD((p->partIds + (var_s0 * 4)), EffectPart *, 0x20), (s32)FIELD((p->partIds + (var_s0 * 2)), s16, 0));
                var_s0 += 1;
                goto loop_34;
            }
            p->unk10 += 2;
            break;
        }
        break;
    case 2:
        func_00621540(p);
        func_00620530(p);
        break;
    }
}
#endif

/* What comes off an empty weapon: starts from its place (0xD8), up and to a side at random. */
void func_0055F890(Obj250L *p);
#ifdef NON_MATCHING   /* the mask with 0 isn't folded */
#ifndef VERSION_F2
void func_0055F890(Obj250L *p) {
    extern f32 D_00239D20;
    extern f32 D_00239D24;

    p->unk1 = 1;
    STATE(p, 0) = 1;
    STATE(p, 1) = 0;
    p->pos = *(Vec3 *)p->unkD8;
    *(Vec3 *)p->ofs = p->pos;
    FIELD(p, s16, 0x9A) = rnd() & 0x7FFF;
    FIELD(p, s16, 0x98) = rnd() & 0x7FFF;
    FIELD(p, s16, 0x9C) = rnd() & 0;
    p->vel[0] = (f32)(rnd() & 7) - 3.5f;
    p->vel[1] = 5.0f;
    p->vel[2] = (f32)(rnd() & 0xF) / 10.0f;
    p->vel[2] = 0.0f;
    p->acc[0] = 0.0f;
    p->acc[1] = D_00239D20;
    p->acc[2] = 0.0f;
    p->unkC = 5;
    p->unkF0 = D_00239D24;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239D20;
extern f32 F2_D_002491C0;
void func_00190F00(Mat44 *dst, const f32 *src);

void func_0055F890(Obj250L *p) {
    u8 frame[0x80];
    f32 temp_f1;
    u8 *temp_s1;

    p->unk1 = 1;
    p->unk8[0] = 1;
    p->unk8[1] = 0;
    p->pos.x = p->unkD8[0];
    p->pos.y = p->unkD8[1];
    p->pos.z = p->unkD8[2];
    p->ofs[0] = p->pos.x;
    p->ofs[1] = p->pos.y;
    p->ofs[2] = p->pos.z;
    FIELD(p, s16, 0x9A) = (s16) (func_001ADEF0(1) & 0xFFFF & 0x7FFF);
    FIELD(p, s16, 0x98) = (s16) (func_001ADEF0(1) & 0xFFFF & 0x7FFF);
    temp_s1 = p->from;
    if (temp_s1 != NULL) {
        func_0018F7C0((f32 *)(frame + 0x30));
        func_00190F00((Mat44 *) (frame + 0x30), (const f32 *)((Mat44 *)((u8 *)temp_s1 + 0x50)));
        temp_f1 = (f32) (func_001ADEF0(1) & 0xFFFF & 0xF);
        FIELD(frame, s32, 0x74) = 0x40A00000;
        FIELD(frame, f32, 0x70) = -(temp_f1 / 10.0f) - 4.5f;
        FIELD(frame, f32, 0x78) = -((f32) (func_001ADEF0(1) & 0xFFFF & 0xF) / 10.0f) - 4.5f;
        func_001913A0(p->vel, (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x30));
    } else {
        p->vel[0] = (f32) (func_001ADEF0(1) & 0xFFFF & 7) - 3.5f;
        p->vel[1] = 5.0f;
        p->vel[2] = 0.0f;
    }
    p->acc[0] = 0.0f;
    p->acc[1] = D_00239D20;
    p->acc[2] = 0.0f;
    p->unkC = 5;
    p->unkF0 = F2_D_002491C0;
}
#endif
#endif

/* It flies, and is gone when it has faded or hits something. */
void func_0055F9B0(Obj250L *p) {
    u8 what[4];
    f32 hit[3];
    f32 n[3];

    p->rot[0] += FIELD(p, s16, 0x98);
    p->rot[1] += FIELD(p, s16, 0x9A);
    p->rot[2] += FIELD(p, s16, 0x9C);
    *(Vec3 *)p->ofs = p->pos;
    p->pos.x += p->vel[0];
    p->pos.y += p->vel[1];
    p->pos.z += p->vel[2];
    p->vel[0] += p->acc[0];
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    if (--p->unkC < 0) {
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f) {
            p->colour[3] = 0.0f;
            STATE(p, 0) = 2;
            p->unk1 = 0;
        }
    }
    if (func_0054D420(p->ofs, &p->pos.x, hit, n, 0, 0, what) != 0) {
        STATE(p, 0) = 2;
        p->unk1 = 0;
    }
}

void func_0055FAF0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* What comes off an empty weapon: by its step. */
void func_0055F870(Obj250L *p) {
    extern void (*D_006D5BE8[])(Obj250L *p);

    D_006D5BE8[STATE(p, 0)](p);
}

/* As func_00560430, times f. */
void func_00560550(Obj250L *p, EffectPart *e, f32 f);
#ifdef NON_MATCHING   /* first draft, as func_00560430 */
void func_00560550(Obj250L *p, EffectPart *e, f32 f) {
    u8 *a = *(u8 **)((u8 *)p->unk1F4 + 0x18);
    u8 *b = *(u8 **)((u8 *)p->unk1F4 + 0x1C);
    s32 k = *(s16 *)(a + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024);
    u8 *t = *(u8 **)(a + 0x808) + k * 0x98;
    EffectCurve *c;
    f32 *v;
    u32 i;

    for (i = 0; i < *(u32 *)(t + 4); i++) {
        c = (EffectCurve *)(b + *(s32 *)(b + 4)) + *(s32 *)(t + i * 4 + 8);
        if (c->what == 0xB) {
            v = (f32 *)((u8 *)e + 0x50 + i * 4);
            *v = 1.0f - func_005607B0((CurveKey *)(b + c->keys), p->unk10, c->n) / 16.0f;
            *v = *v * f;
        }
    }
}
#endif

/* Part e drawn f nearer the camera (its place kept in p's 0x1E4). */
void func_006214C0(Obj250L *p, EffectPart *e, f32 f) {
    extern f32 D_00306338[3];       /* the camera */
    f32 v[4];

    func_00340410(v, D_00306338, e->pos);
    func_00340FC0(f, v, e->pos, p->near);
    e->pos[0] = p->near[0];
    e->pos[1] = p->near[1];
    e->pos[2] = p->near[2];
}

/* What part e of an effect moves by, besides its curves (Obj250L.unk23E). */
#define FX_MOVE 1               /* the effect's 0xD8 */
#define FX_TURN 2               /* its 0x90 */
#define FX_SCALE 4              /* its 0xB4 */
#define FX_BRIGHT 8             /* fully lit */
#define FX_NEARER 0x20          /* drawn 0xEC nearer the camera */
#define FX_DIM 0x100            /* lit times its 0xA8 */

/* As func_00620ED0, with the effect's own movement by flags. */
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
#ifdef NON_MATCHING   /* first draft */
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags) {
    f32 v[4];
    EffectPose pose;
    u8 *q = (u8 *)e;
    u8 *a;
    u8 *t;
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
    pose.rot[3] = 0;
    func_00560080(p, &pose, p->unk206, n - 1);
    if (flags & FX_BRIGHT) {
        a = *(u8 **)((u8 *)p->unk1F4 + 0x18);
        t = (u8 *)(*(s16 *)(a + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024) * 0x98);
        for (i = 0; i < *(u32 *)(t + *(u32 *)(a + 0x808) + 4); i++) {
            *(f32 *)(q + 0x50 + i * 4) = 1.0f;
        }
    } else if (flags & FX_DIM) {
        func_00560550(p, e, *(f32 *)((u8 *)p + 0xA8));
    } else {
        func_00560430(p, e);
    }
    if (flags & FX_MOVE) {
        pose.pos[0] += *(f32 *)((u8 *)p + 0xD8);
        pose.pos[1] += *(f32 *)((u8 *)p + 0xDC);
        pose.pos[2] += *(f32 *)((u8 *)p + 0xE0);
    }
    if (p->mtx != NULL) {
        func_001913A0(v, pose.pos, (f32 *)p->mtx);
    } else {
        *(Vec3 *)v = *(Vec3 *)pose.pos;
    }
    *(f32 *)(q + 0x24) = p->ofs[0] + v[0];
    *(f32 *)(q + 0x28) = p->ofs[1] + v[1];
    *(f32 *)(q + 0x2C) = p->ofs[2] + v[2];
    if (flags & FX_TURN) {
        pose.rot[0] += *(s16 *)((u8 *)p + 0x90);
        pose.rot[1] += *(s16 *)((u8 *)p + 0x92);
        pose.rot[2] += *(s16 *)((u8 *)p + 0x94);
    }
    *(s16 *)(q + 0x30) = pose.rot[0];
    *(s16 *)(q + 0x32) = pose.rot[1];
    *(s16 *)(q + 0x34) = pose.rot[2];
    *(s16 *)(q + 0x36) = pose.rot[3];
    if (flags & FX_SCALE) {
        pose.scale[0] *= p->unkB4[0];
        pose.scale[1] *= p->unkB4[1];
        pose.scale[2] *= p->unkB4[2];
    }
    *(f32 *)(q + 0x38) = pose.scale[0];
    *(f32 *)(q + 0x3C) = pose.scale[1];
    *(f32 *)(q + 0x40) = pose.scale[2];
    if (!(e->unk4 & 0x40)) {
        *(f32 *)(q + 0x14) = 1.0f;
        *(f32 *)(q + 0x10) = 1.0f;
        *(f32 *)(q + 0xC) = 1.0f;
    }
    *(s32 *)(q + 0x20) = 0;
    *(s32 *)(q + 0x1C) = 0;
    if (flags & FX_NEARER) {
        func_006214C0(p, e, p->unkEC);
    }
    return 1;
}
#endif

/* Effect p and its parts take the colour (r, g, b). */
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b) {
    PartList *l;
    u8 *q;
    s32 i;

    if (p != NULL) {
        l = (PartList *)p->partIds;
        p->flags |= 0x40;
        p->colour[0] = r;
        p->colour[1] = g;
        p->colour[2] = b;
        p->colour[3] = 1.0f;
        for (i = 0; i < p->nparts; i++) {
            q = l->parts[i];
            if (q != NULL) {
                *(s32 *)(q + 4) |= 0x40;
                *(f32 *)(q + 0xC) = r;
                *(f32 *)(q + 0x10) = g;
                *(f32 *)(q + 0x14) = b;
                *(f32 *)(q + 0x18) = 1.0f;
            }
        }
    }
}

/* Effect p takes the room's colour for effects, and shows as much as it says. */
void func_005BA250(Obj250L *p) {
    extern f32 D_0048BE14[4];

    func_00621770(p, D_0048BE14[0], D_0048BE14[1], D_0048BE14[2]);
    *(f32 *)((u8 *)p + 0xA8) = D_0048BE14[3];
    p->unk23E |= 0x100;
}

/* An effect that plays once with its own movement (func_00621060; 0x23E bit 7: turned at random). */
void func_00622660(Obj250L *p) {
    PartList *l;
    s32 i;

    if (STATE(p, 0) == 0) {
        STATE(p, 0)++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        if (p->unk23E & 0x80) {
            p->unk92 = func_001ADEF0(1);
            p->unk23E |= FX_TURN;
        }
    }
    if (p->unkE < 0) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        p->unkF4[i] = func_00621060(p, l->parts[i], l->ids[i], p->unk23E);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

/* As func_006217F0, its second part turned by one of 16 steps at random (a hole in a wall). */
void func_006219B0(Obj250L *p);
#ifdef NON_MATCHING   /* a jump to a jump kept in the original */
void func_006219B0(Obj250L *p) {
    PartList *l;
    EffectPart *e;
    s32 i;

    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0)++;
        p->unk1 = 0;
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
            *(s16 *)((u8 *)p + 0x9C) = (rnd() & 0xF) << 12;
        case 1:
            p->unkE -= 2;
            if (p->unkE < 0) {
                played(p);
            } else {
                l = (PartList *)p->partIds;
                for (i = 0; i < p->nparts; i++) {
                    e = l->parts[i];
                    if (func_00620ED0(p, e, l->ids[i])) {
                        if (i == 1) {
                            *(s16 *)((u8 *)e + 0x34) = *(s16 *)((u8 *)p + 0x9C);
                        }
                        p->unkF4[i] = 1;
                    } else {
                        p->unkF4[i] = 0;
                    }
                }
                p->unk10 += 2;
            }
            break;
        case 2:
            break;
        }
        break;
    }
}
#endif

void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_001B71C0(void *o, s32 se);

/* Sound se at pos by what thing o is on. */
void func_00623520(u8 *o, s32 se, f32 *pos) {
    if (o[GAME(0x554, 0x550)] != 0 || o[0x33] != 0) {
        func_001B7A70(0xC, se, o[GAME(0x554, 0x550)], pos, 1, 0, o[0x33]);
    }
}

/* An effect that waits (0xC), then plays once, with a sound 0x12 frames in, by its 4. */
void func_00622A30(Obj250L *p) {
    PartList *l;
    u8 *o;
    s32 i;

    if (STATE(p, 0) == 0) {
        if (--p->unkC >= 0) {
            p->unk1 = 0;
            return;
        }
        p->unk1 = 1;
        STATE(p, 0) = 1;
        STATE(p, 1) = 0;
    }
    if (STATE(p, 1) == 0 && --p->unk12 < 0) {
        switch (p->unk4) {
        case 1:
            o = p->target;
            func_001B7A70(o[3] + 8, p->unk23C, o[3], (f32 *)(o + 0x38), 1, 0, 0);
            break;
        case 2:
            func_00623520(p->target, p->unk23C, &p->pos.x);
            break;
        case 3:
            func_001B71C0(p->target, p->unk23C);
            break;
        case 0:
            break;
        }
        STATE(p, 1) = 1;
    }
    if (p->unkE < 0) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        p->unkF4[i] = func_00620ED0(p, l->parts[i], l->ids[i]);
    }
    p->unkE -= 2;
    p->unk10 += 2;
}

/* The matrix of p's own turn and place. */
void func_00621710(Obj250L *p) {
    extern void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

    func_00340310(p->rot[0], p->rot[1], p->rot[2], (f32 *)&p->unk50);
    FIELD(p, f32, 0x80) = p->pos.x;
    FIELD(p, f32, 0x84) = p->pos.y;
    FIELD(p, f32, 0x88) = p->pos.z;
    FIELD(p, f32, 0x8C) = 1.0f;
}

/* A piece of a head: by its step. */
void func_00547F30(Obj250L *p) {
    extern void (*D_006D53C8[])(Obj250L *p);

    D_006D53C8[STATE(p, 0)](p);
}

/* After its wait it flies off, any way round. */
void func_00547F50(Obj250L *p);
#ifdef NON_MATCHING   /* registers */
void func_00547F50(Obj250L *p) {
    extern f32 D_00239D20;
    extern f32 D_00239D24;

    if (--p->unkC <= 0) {
        p->unk1 = 1;
        STATE(p, 0) = 1;
        p->pos.x = p->ofs[0] + (rnd() & 0xF) - 7.0f;
        p->pos.y = p->ofs[1] + (rnd() & 0xF) - 7.0f;
        p->pos.z = p->ofs[2] + (rnd() & 0xF) - 7.0f;
        *(Vec3 *)p->ofs = p->pos;
        p->rot[0] = FIELD(p, s16, 0x9A) = func_001ADEF0(1);
        p->rot[1] = FIELD(p, s16, 0x9C) = func_001ADEF0(1);
        p->rot[2] = FIELD(p, s16, 0x98) = func_001ADEF0(1);
        func_00621710(p);
        p->vel[0] = 0;
        p->vel[1] = 5.0f + (rnd() & 0xF);
        p->vel[2] = (rnd() & 0x7F) / 10.0f;
        p->unk234 = rnd();
        p->acc[0] = 0;
        p->acc[1] = D_00239D20;
        p->acc[2] = 0;
        p->unkC = 3;
        p->unkF0 = D_00239D24;
    }
}
#endif

/* It flies and turns; after 3 frames it fades. */
void func_00548110(Obj250L *p) {
    extern void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
    f32 m[16];
    Vec3 v;

    p->rot[0] += FIELD(p, s16, 0x98);
    p->rot[1] += FIELD(p, s16, 0x9A);
    p->rot[2] += FIELD(p, s16, 0x9C);
    func_0018F7C0(m);
    func_00340310(0, p->unk234, 0, m);
    func_001913A0(&v.x, p->unkD8, m);
    p->pos.x = p->ofs[0] + v.x;
    p->pos.y = p->ofs[1] + v.y;
    p->pos.z = p->ofs[2] + v.z;
    p->unkD8[0] += p->vel[0];
    p->unkD8[1] += p->vel[1];
    p->unkD8[2] += p->vel[2];
    p->vel[0] += p->acc[0];
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    func_00621710(p);
    if (--p->unkC < 0) {
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f) {
            p->colour[3] = 0.0f;
            STATE(p, 0) = 2;
            p->unk1 = 0;
        }
    }
}

void func_00548270(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* As func_006217F0, played once, turned and sized at random and nearer the camera. */
void func_00621BA0(Obj250L *p) {
    extern f32 func_003400C0(s16 a);
    PartList *l;
    EffectPart *e;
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
            FIELD(p, s16, 0x9C) = (rnd() & 0xF) << 12;
            p->acc[0] = func_003400C0((rnd() & 0xF) << 12) / 2.0f;
        case 1:
            p->unkE -= 2;
            if (p->unkE < 0) {
                if (p->flags & 0x2000) {
                    func_00621540(p);
                }
                func_00620530(p);
                break;
            }
            l = (PartList *)p->partIds;
            for (i = 0; i < p->nparts; i++) {
                e = l->parts[i];
                if (func_00620ED0(p, e, l->ids[i]) != 0) {
                    e->scale[0] = e->scale[1] = e->scale[2] = p->acc[0];
                    func_006214C0(p, e, 45.0f);
                    p->unkF4[i] = 1;
                } else {
                    p->unkF4[i] = 0;
                }
            }
            p->unk10 += 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

/* Adds f to how much each piece of p's parts shows (0 to 1). */
void func_00622960(Obj250L *p, f32 f);
#ifdef NON_MATCHING   /* registers */
void func_00622960(Obj250L *p, f32 f) {
    PartList *l = (PartList *)p->partIds;
    EffectPart *e;
    u8 *a;
    f32 *v;
    s32 k;
    s32 i;
    u32 j;

    for (i = 0; i < p->nparts; i++) {
        e = l->parts[i];
        a = *(u8 **)((u8 *)p->unk1F4 + 0x18);
        k = *(s16 *)(a + (u16)e->unk2 * 0x20 + e->unk1 * 2 + 0x1024);
        for (j = 0; j < *(u32 *)(*(u8 **)(a + 0x808) + k * 0x98 + 4); j++) {
            v = (f32 *)((u8 *)e + 0x50) + j;
            *v += f;
            if (*v < 0.0f) {
                *v = 0.0f;
            } else if (*v > 1.0f) {
                *v = 1.0f;
            }
        }
    }
}
#endif

/* As func_00622660, but it stays: after unk12 more frames it fades by unkF0 a frame. */
void func_00622780(Obj250L *p) {
    PartList *l;
    s32 i;

    switch (STATE(p, 0)) {
    case 0:
        if (--p->unkC >= 0) {
            break;
        }
        STATE(p, 0)++;
        p->unk1 = 1;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        if (p->unk23E & 0x80) {
            p->unk92 = func_001ADEF0(1);
            p->unk23E |= FX_TURN;
        }
    case 1:
        if (p->unkE < 0) {
            STATE(p, 0) = 2;
            break;
        }
        l = (PartList *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            p->unkF4[i] = func_00621060(p, l->parts[i], l->ids[i], p->unk23E);
        }
        p->unkE -= 2;
        p->unk10 += 2;
        break;
    case 2:
        if (--p->unk12 < 0) {
            STATE(p, 0) = 3;
        }
        break;
    case 3:
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f) {
            if (p->flags & 0x2000) {
                func_00621540(p);
            }
            func_00620530(p);
            break;
        }
        func_00622960(p, -p->unkF0);
        break;
    }
}

/* It waits, then plays as func_00622660. */
void func_00622D80(Obj250L *p) {
    if (--p->unkC < 0) {
        p->unkC = 0;
        p->update = func_00622660;
        func_00622660(p);
    }
}

extern Vec3 D_006DE5B0;
extern f32 D_00239D30;

f32 func_00191690(const f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
f32 func_00191AD0(f32 x);       /* arc cosine */

/* A door's splinters: its parts turn, the more the steeper the camera looks along the door. */
void func_00623A10(Obj250L *p);
#ifdef NON_MATCHING   /* the order of two operands */
void func_00623A10(Obj250L *p) {
    extern f32 D_003062E0[16];
    Vec3 v = D_006DE5B0;
    PartList *l;
    EffectPart *e;
    s32 i;
    s32 ang;
    s16 turn;
    f32 n;
#ifdef NON_MATCHING
    ang = 0;            /* (the original leaves it unset when n is 0) */
#endif

    if (STATE(p, 0) == 0) {
        STATE(p, 0)++;
        p->kind = 0x33;
        p->unk1 = 1;
        p->vel[2] = 1.0f;
        func_00191410(p->vel, (f32 *)&p->unk50);
        p->vel[1] = 0.0f;
    }
    p->unkE -= 2;
    if (p->unkE < 0) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    func_00191410((f32 *)&v, D_003062E0);
    v.y = 0.0f;
    n = func_00191690(p->vel);
    n = func_00191690((f32 *)&v) * n;
    if (n != 0.0f) {
        ang = (u16)(s16)(s32)(0.5f + 65536.0f * func_00191AD0(func_001917C0((f32 *)&v, p->vel) / n) / D_00239D30);
    }
    if (ang > 0x4000) {
        ang = 0x8000 - ang;
    }
    turn = (ang + ang * 4) / 9;
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        e = l->parts[i];
        if ((p->unkF4[i] = func_00620ED0(p, e, l->ids[i]))) {
            e->rot[2] += turn;
        }
    }
    p->unk10 += 2;
}
#endif

void func_006214C0(Obj250L *p, EffectPart *e, f32 k);

/* An effect that waits hidden (unkC), then plays once; each part moves on by unkF0. */
void func_00621DA0(Obj250L *p) {
    PartList *l;
    EffectPart *e;
    s32 i;

    if (STATE(p, 0) == 0) {
        if (--p->unkC > 0) {
            p->unk1 = 0;
            return;
        }
        STATE(p, 0)++;
        p->unk1 = 1;
    }
    p->unkE -= 2;
    if (p->unkE < 0) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        e = l->parts[i];
        if ((p->unkF4[i] = func_00620ED0(p, e, l->ids[i]))) {
            func_006214C0(p, e, p->unkF0);
        }
    }
    p->unk10 += 2;
}

extern f32 D_00239CCC;

s32 func_0062E880(DrawObjFull *o);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void func_001B7250(DrawObjFull *o, s32 se);

/* A poisoned player's (func_005AEDB0): now and then something on the floor, with its sound,
   while the poison lasts. */
void func_00622DD0(Obj250L *p) {
    DrawObjFull *o = p->target;
    Obj250L *q;
    Vec3 v;

    if (o != NULL && (o->unkBA0 & 2)) {
        if ((u8)func_0062E880(o) && o->unk1E2 == D_00306590.unk1C) {
            if (--p->unkC < 0) {
                v.x = o->unk38[0];
                v.z = o->unk38[2];
                v.y = 5.0f + FIELD(o, f32, 0x170);
                q = func_00620DB0(NULL, &v.x, 0xFFFF, 7, -1, 0x1A193, func_00622780);
                if (q != NULL) {
                    q->unk12 = 90;
                    q->unkF0 = D_00239CCC;
                }
                p->unkC = (rnd() & 7) + 30;
                func_001B7250(o, 0x16);
            }
        }
    } else {
        func_00621540(p);
        func_00620530(p);
    }
}

void func_0018FA40(f32 *m, f32 x, f32 y, f32 z);
s32 func_001B1460(void *fn, void *arg, f32 *pos);

/* Queues an effect's parts for drawing (its draw function), each at its place. */
void func_00620770(Obj250L *p);
#ifdef NON_MATCHING   /* the addresses of its vectors kept in registers */
void func_00620770(Obj250L *p) {
    EffectPart *e;
    s32 i;
    f32 v[3];
    f32 m[16];
    f32 at[4];

    for (i = 0; i < p->nparts; i++) {
        if (p->unkF4[i] != 0) {
            e = p->parts[i];
            *(Vec3 *)v = *(Vec3 *)e->pos;
            if (p->mtx != NULL) {
                func_00190ED0(m, (f32 *)p->mtx);
                func_0018FA40(m, v[0], v[1], v[2]);
                at[0] = m[12];
                at[1] = m[13];
                at[2] = m[14];
            } else {
                at[0] = v[0];
                at[1] = v[1];
                at[2] = v[2];
            }
            at[3] = 1.0f;
            func_001B1460(p->draw, e, at);
        }
    }
}
#endif

extern DrawObjFull D_00476DD0[];
extern u8 D_003967F8[][0x3C];   /* whose each item is (1 to 4: a player's) */

void func_0018F7C0(f32 *m);
void func_00190F00(Mat44 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00680330(DrawObjFull *o, f32 *pos);
void func_001B7310(DrawObjFull *o, s32 se);

/* unk23C of an item's effect: what it goes by. */
#define ITEMFX_LEVEL    1       /* not turned with the item */
#define ITEMFX_STAYS    2       /* placed once */
#define ITEMFX_OWNED    4       /* only while someone has it */
#define ITEMFX_USED     8       /* only while they use it (action 2, 0xB) */
#define ITEMFX_IDLE     0x10    /* only while they don't */

#define USES_IT(o) ((o)->act[0] == 2 && (o)->act[1] == 0xB)

/* An item's effect (func_005AEA90): goes where the item is; when it has played it starts again, or
   as unk1FF says: 1 it goes, 2 keeps its last frame, 3 waits for the next use, 5 for a while,
   6 fades once the item is gone. */
void func_00622F00(Obj250L *p);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00622F00(Obj250L *p) {
    ItemObj *it = p->target;
    u8 n = it->index;
    u16 id = p->unk234;
    u16 own = *(u16 *)D_003967F8[n];
    DrawObjFull *o = NULL;
    PartList *l;
    s32 i;

    if (own > 0 && own < 5) {
        o = &D_00476DD0[own - 1];
    }
    switch (STATE(p, 0)) {
    case 0:
        p->pos = *(Vec3 *)p->ofs;
        p->unk5 = it->index;
        STATE(p, 1) = 0;
        STATE(p, 2) = 0;
        STATE(p, 3) = 0;
        if (p->unk23C & ITEMFX_USED) {
            p->unk1 = 0;
            STATE(p, 0) = 4;
            break;
        }
        STATE(p, 0) = 1;
        p->unk23E = (p->unk23C & 0x20) | 6;
        if (p->unk23C & ITEMFX_OWNED) {
            p->owner = o;
        }
    case 1:
        if (it->active == 0 || it->id != id || p->unk5 != it->index) {
            func_00621540(p);
            func_00620530(p);
            break;
        }
        p->unk1 = it->unk1;
        *(Vec3 *)p->unkB4 = *(Vec3 *)it->scale;
        if (p->unk23C & ITEMFX_OWNED) {
            if (o == NULL) {
                STATE(p, 0) = 2;
                break;
            }
            if ((p->unk23C & ITEMFX_IDLE) && USES_IT(o)) {
                p->unk1 = 0;
                STATE(p, 0) = 4;
                break;
            }
            if ((p->unk23C & ITEMFX_USED) && !USES_IT(o)) {
                p->unkE = 0;
                p->unk12 = 1;
            }
        }
        if (STATE(p, 2) == 0) {
            func_0018F7C0((f32 *)&p->unk50);
            if (!(p->unk23C & ITEMFX_LEVEL)) {
                func_00190F00(&p->unk50, it->mat);
            }
            func_001913A0(p->ofs, &p->pos.x, it->mat);
            func_003404F0(p->ofs, p->ofs, it->pos);
            if (p->unk23C & ITEMFX_STAYS) {
                STATE(p, 2) = 1;
            }
        }
        if ((p->unk23C & 0x44) == 0x44 && STATE(p, 3) == 0) {
            STATE(p, 3) = 1;
            func_00680330(o, p->ofs);
        }
        if ((p->unkE -= 2) < 0) {
            p->unkE = p->unk240;
            p->unk10 = 0;
            switch (p->unk1FF) {
            case 0:
                break;
            case 1:
            default:
                p->unk1 = 0;
                STATE(p, 0) = 2;
                return;
            case 2:
                STATE(p, 0) = 3;
                return;
            case 3:
                p->unk1 = 0;
                STATE(p, 0) = 4;
                STATE(p, 1) = 1;
                return;
            case 4:
                STATE(p, 1) = 1;
                break;
            case 5:
                p->unk1 = 0;
                STATE(p, 0) = 5;
                p->unkC = rnd() & 0x3F;
                if (p->unk23C & 0x80) {
                    p->rot[2] = func_001ADEF0(1);
                }
                return;
            case 6:
                STATE(p, 0) = 6;
                STATE(p, 1) = 0;
                STATE(p, 2) = 0;
                return;
            }
        }
        if (it->flags & 0x100) {
            p->unk23E |= 0x100;
            p->unkA8 = (f32)it->unk238 / 255.0f;
        } else {
            p->unk23E &= ~0x100;
        }
        l = (PartList *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            p->unkF4[i] = func_00621060(p, l->parts[i], l->ids[i], p->unk23E);
        }
        p->unk10 += 2;
        break;
    case 2:
        func_00621540(p);
        func_00620530(p);
        break;
    case 4:
        if (o == NULL) {
            STATE(p, 0) = 2;
            break;
        }
        if (USES_IT(o)) {
            if (STATE(p, 1) == 0 && (p->unk23C & ITEMFX_USED)) {
                STATE(p, 0) = 5;
                p->unkC = 8;
            }
        } else {
            STATE(p, 1) = 0;
            if (p->unk23C & ITEMFX_IDLE) {
                STATE(p, 0) = 1;
            }
        }
        break;
    case 5:
        if (--p->unkC < 0) {
            STATE(p, 0) = 1;
            STATE(p, 2) = 0;
            STATE(p, 3) = 0;
            p->unkC = 0;
            if (id == 0x75 && o != NULL) {
                func_001B7310(o, (rnd() & 1) ? 0x14 : 0x15);
            }
        }
        break;
    case 6:
        if (STATE(p, 1) == 0) {
            if (it->active == 0 || it->id != id || p->unk5 != n || p->unk1 == 0) {
                STATE(p, 1) = 1;
                p->unkF0 = p->colour[3] / 30.0f;
            }
        } else {
            p->colour[3] -= p->unkF0;
            if (p->colour[3] < 0.0f) {
                func_00621540(p);
                func_00620530(p);
            } else {
                func_00622960(p, -p->unkF0);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0068E100(u8 *arg0, u8 *arg1);

void func_00622F00(Obj250L *p) {
    DrawObjFull *var_s2;
    f32 *temp_a0_3;
    f32 temp_f1;
    s16 *temp_s2;
    s32 temp_a1_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_a0_5;
    s32 temp_s1;
    s32 var_s1;
    s32 var_v1;
    s32 temp_v1_3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a1_2;
    s32 temp_v1;
    u8 *temp_s3;

    temp_s3 = p->target;
    temp_v1 = FIELD(temp_s3, u8, 0x240);
    temp_a0 = FIELD(p, u16, 0x234);
    temp_a1 = FIELD(D_003967F8[temp_v1], u16, 0);
    var_s2 = NULL;
    if ((s32) temp_a1 <= 0) {
        goto block_3;
    }
    if ((s32) temp_a1 >= 5) {
        goto block_3;
    }
    var_s2 = &D_00476DD0[temp_a1 - 1];
block_3:
    temp_a1_2 = p->unk8[0];
    if (temp_a1_2 >= 7U) {
        goto block_90;
    }
    switch (temp_a1_2) {
    case 0: goto sw1_0;
    case 1: goto sw1_1;
    case 2: goto sw1_2;
    case 4: goto sw1_4;
    case 5: goto sw1_5;
    case 6: goto sw1_6;
    }
sw1_0:;
    p->pos.x = p->ofs[0];
    p->pos.y = p->ofs[1];
    p->pos.z = p->ofs[2];
    p->unk5 = FIELD(temp_s3, u8, 0x240);
    p->unk8[1] = 0;
    p->unk8[2] = 0;
    p->unk8[3] = 0;
    if (!(p->unk23C & 8)) {
        goto block_8;
    }
    p->unk1 = 0;
    p->unk8[0] = 4;
    return;
block_8:
    p->unk8[0] = 1;
    p->unk23E = (p->unk23C & 0x20) | 6;
    if (p->unk23C & 4) {
        goto block_10;
    }
    if ((u16) p->id != 0x27) {
        goto block_11;
    }
block_10:
    p->owner = var_s2;
sw1_1:;
block_11:
    if (FIELD(temp_s3, s8, 0) == 0) {
        goto block_62;
    }
    temp_s1 = temp_a0 & 0xFFFF;
    if (FIELD(temp_s3, u16, 0x36) != temp_s1) {
        goto block_62;
    }
    if (p->unk5 != FIELD(temp_s3, u8, 0x240)) {
        goto block_63;
    }
    p->unk1 = FIELD(temp_s3, s8, 1);
    p->unkB4[0] = FIELD(temp_s3, f32, 0x22C);
    p->unkB4[1] = FIELD(temp_s3, f32, 0x230);
    p->unkB4[2] = FIELD(temp_s3, f32, 0x234);
    temp_a1_3 = p->unk23C;
    if (!(temp_a1_3 & 4)) {
        goto block_28;
    }
    if (var_s2 != NULL) {
        goto block_18;
    }
    p->unk8[0] = 2;
    return;
block_18:
    var_v1 = temp_a1_3 & 8;
    if (!(temp_a1_3 & 0x10)) {
        goto block_23;
    }
    if (var_s2->act[0] != 2) {
        goto block_22;
    }
    if (var_s2->act[1] != 0xB) {
        goto block_22;
    }
    p->unk1 = 0;
    p->unk8[0] = 4;
    return;
block_22:
    var_v1 = temp_a1_3 & 8;
block_23:
    if (var_v1 == 0) {
        goto block_28;
    }
    if (var_s2->act[0] != 2) {
        goto block_27;
    }
    temp_a0_2 = var_s2->act[1];
    if (temp_a0_2 == 0xB) {
        goto block_28;
    }
    if (temp_a0_2 == 0x12) {
        goto block_28;
    }
block_27:
    p->unkE = 0;
    p->unk12 = 1;
block_28:
    if (p->unk8[2] != 0) {
        goto block_35;
    }
    if (p->unk23C & 0x100) {
        goto block_31;
    }
    func_0018F7C0(p->unk50.m[0]);
block_31:
    if (p->unk23C & 1) {
        goto block_33;
    }
    func_00190F00(&p->unk50, (const f32 *)((Mat44 *)((u8 *)temp_s3 + 0x1C0)));
block_33:
    func_001913A0(p->ofs, &p->pos.x, (const f32 *)((u8 *)temp_s3 + 0x1C0));
    temp_a0_3 = p->ofs;
    func_003404F0((f32 *)temp_a0_3, (const f32 *)temp_a0_3, (const f32 *)((u8 *)temp_s3 + 0x200));
    if (!(p->unk23C & 2)) {
        goto block_35;
    }
    p->unk8[2] = 1;
block_35:
    if ((p->unk23C & 0x44) != 0x44) {
        goto block_40;
    }
    if (p->unk8[3] != 0) {
        goto block_40;
    }
    p->unk8[3] = 1;
    if (temp_s1 != 0x1E) {
        goto block_39;
    }
    F2_func_0068E100((u8 *) var_s2, (u8 *) p->ofs);
    goto block_40;
block_39:
    func_00680330(var_s2, p->ofs);
block_40:
    temp_v1_2 = p->unkE - 2;
    p->unkE = temp_v1_2;
    if (((s16)(temp_v1_2)) >= 0) {
        goto block_54;
    }
    p->unkE = p->unk240;
    p->unk10 = 0;
    temp_v1_3 = p->unk1FF;
    if ((u32) temp_v1_3 >= 8U) {
        goto block_43;
    }
    switch (temp_v1_3) {
    case 1: goto sw2_1;
    case 2: goto sw2_2;
    case 7: goto sw2_7;
    case 3: goto sw2_3;
    case 4: goto sw2_4;
    case 5: goto sw2_5;
    case 6: goto sw2_6;
    case 0: goto sw2_0;
    }
sw2_1:;
block_43:
    p->unk1 = 0;
    p->unk8[0] = 2;
    return;
sw2_2:;
    p->unk8[0] = 3;
    return;
sw2_7:;
    if (var_s2->act[0] != 2) {
        goto block_49;
    }
    if (var_s2->act[1] != 0x12) {
        goto block_49;
    }
    p->rot[2] = func_001ADEF0(1);
    if (var_s2->unk1E2 != D_00306590.unk1C) {
        goto block_54;
    }
    func_001B7310(var_s2, !(func_001ADEF0(1) & 0xFFFF & 1) ? 0x15 : 0x14);
    goto block_54;
sw2_3:;
block_49:
    p->unk1 = 0;
    p->unk8[0] = 4;
    p->unk8[1] = 1;
    return;
sw2_4:;
    p->unk8[1] = 1;
    goto block_54;
sw2_5:;
    p->unk1 = 0;
    p->unk8[0] = 5;
    p->unkC = func_001ADEF0(1) & 0xFFFF & 0x3F;
    if (!(p->unk23C & 0x80)) {
        goto block_90;
    }
    p->rot[2] = func_001ADEF0(1);
    return;
sw2_6:;
    p->unk8[0] = 6;
    p->unk8[1] = 0;
    p->unk8[2] = 0;
    return;
sw2_0:;
block_54:
    if (!(FIELD(temp_s3, s32, 0x23C) & 0x2000)) {
        goto block_56;
    }
    p->unk23E |= 0x100;
    p->unkA8 = (f32) FIELD(temp_s3, s16, 0x238) / 255.0f;
    goto block_57;
block_56:
    p->unk23E &= ~0x100;
block_57:
    temp_s2 = p->partIds;
    var_s1 = 0;
    goto loop_60;
block_59:
    p->unkF4[var_s1] = func_00621060(p, FIELD(((u8 *)temp_s2 + (var_s1 * 4)), EffectPart *, 0x20), (s32) temp_s2[var_s1], (s32) p->unk23E);
    var_s1 += 1;
loop_60:
    if (var_s1 < (s32) p->nparts) {
        goto block_59;
    }
    p->unk10 += 2;
    return;
sw1_2:;
block_62:
block_63:
    func_00621540(p);
    func_00620530(p);
    return;
sw1_4:;
    if (var_s2 != NULL) {
        goto block_66;
    }
    p->unk8[0] = 2;
    return;
block_66:
    if (var_s2->act[0] != 2) {
        goto block_72;
    }
    temp_a0_4 = var_s2->act[1];
    if (temp_a0_4 == 0xB) {
        goto block_69;
    }
    if (temp_a0_4 != 0x12) {
        goto block_72;
    }
block_69:
    if (p->unk8[1] != 0) {
        goto block_90;
    }
    if (!(p->unk23C & 8)) {
        goto block_90;
    }
    p->unk8[0] = 5;
    p->unkC = 8;
    return;
block_72:
    p->unk8[1] = 0;
    if (!(p->unk23C & 0x10)) {
        goto block_90;
    }
    p->unk8[0] = 1;
    return;
sw1_5:;
    temp_v1_4 = p->unkC - 1;
    p->unkC = temp_v1_4;
    if (((s16)(temp_v1_4)) >= 0) {
        goto block_90;
    }
    p->unk8[0] = 1;
    p->unk8[2] = 0;
    p->unk8[3] = 0;
    p->unkC = 0;
    if (var_s2 == NULL) {
        goto block_90;
    }
    temp_a0_5 = temp_a0 & 0xFFFF;
    if (temp_a0_5 == 0x75) {
        goto block_78;
    }
    if (temp_a0_5 != 0x1E) {
        goto block_90;
    }
block_78:
    if (var_s2->unk1E2 != D_00306590.unk1C) {
        goto block_90;
    }
    func_001B7310(var_s2, !(func_001ADEF0(1) & 0xFFFF & 1) ? 0x15 : 0x14);
    return;
sw1_6:;
    if (p->unk8[1] != 0) {
        goto block_87;
    }
    if (FIELD(temp_s3, s8, 0) == 0) {
        goto block_85;
    }
    if (FIELD(temp_s3, u16, 0x36) != (temp_a0 & 0xFFFF)) {
        goto block_85;
    }
    if (p->unk5 != (temp_v1 & 0xFF)) {
        goto block_86;
    }
    if (p->unk1 != 0) {
        goto block_90;
    }
block_85:
block_86:
    p->unk8[1] = 1;
    p->unkF0 = p->colour[3] / 30.0f;
    return;
block_87:
    temp_f1 = p->colour[3] - p->unkF0;
    p->colour[3] = temp_f1;
    if (!(temp_f1 < 0.0f)) {
        goto block_89;
    }
    func_00621540(p);
    func_00620530(p);
    return;
block_89:
    func_00622960(p, -p->unkF0);
block_90:
    return;
}
#endif
#endif

void func_0018FAB0(f32 *v, const f32 *m);
void func_0018F9F0(f32 *m, const f32 *s);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340290(s32 rx, s32 ry, s32 rz, f32 *m);

/* The matrix a part is drawn with: its scale and turn, then the effect's own (or, with flag 0x800,
   facing the camera), its place and the effect's. */
void func_00621370(Obj250L *p, EffectPart *e, s32 flags, f32 *out) {
    extern f32 D_003062E0[16];
    f32 at[3];
    f32 m[16];

    at[2] = 0.0f;
    at[1] = 0.0f;
    at[0] = 0.0f;
    if (flags & 0x800) {
        func_00190E00(m, D_003062E0);
        if (p->mtx != NULL) {
            func_0018FAB0(at, (f32 *)p->mtx);
        }
    } else if (p->mtx == NULL) {
        func_0018F7C0(m);
    } else {
        func_00190ED0(m, (f32 *)p->mtx);
        func_0018FAB0(at, m);
    }
    func_0018F7C0(out);
    func_0018F9F0(out, e->scale);
    if (p->kind == 0x12) {
        func_00340290(e->rot[0], e->rot[1], e->rot[2], out);
    } else {
        func_00340210(e->rot[0], e->rot[1], e->rot[2], out);
    }
    func_00190DB0(out, m);
    func_0018FA40(out, e->pos[0], e->pos[1], e->pos[2]);
    func_0018FA40(out, at[0], at[1], at[2]);
}

/* ---- blasts and what goes with a thrown thing ---- */

f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_001B6FD0(f32 *pos, s32 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void func_00622780(Obj250L *p);

typedef struct {
    s32 v[16];
} MtxWords;

/* Fire at pos, blown the way of heading, with sound se (-1: none). */
void func_005AE470(f32 *pos, s16 heading, s32 se) {
    extern Vec3 D_006D7D98;
    extern void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
    Vec3 at = D_006D7D98;
    f32 m[16];
    u8 kind;
    Obj250L *p;

    func_0018F7C0(m);
    func_00340310(0, heading, 0, m);
    func_00620DA0(m, pos, -1, 0x3C, 0, 0x1A193);
    func_00620DA0(m, pos, -1, 0x3D, 0, 0x1A193);
    func_00191410(&at.x, m);
    at.x += pos[0];
    at.y = pos[1];
    at.z += pos[2];
    at.y = 1.0f + func_005E5B40(&at.x, &kind, 0xFF);
    p = func_00620DB0(m, &at.x, -1, 0x3E, 0, 0x1A193, func_00622780);
    if (p != NULL) {
        p->unkC = 10;
        p->unk12 = 0x384;
        p->unkF0 = D_00239CCC;
    }
    if (se != -1) {
        func_001B6FD0(pos, se);
    }
}

/* The smoke a thrown thing trails (func_005AE5E0): as long as it flies. */
void func_006224A0(Obj250L *p) {
    extern u8 D_006DE480[];
    Shot *t;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0] = 1;
        p->unk1 = 1;
    case 1:
        t = p->target;
        if (t->active == 0 || t->kind != 0xF) {
            p->unk8[0] = 2;
            p->unk1 = 0;
            break;
        }
        *(MtxWords *)&p->unk50 = *(MtxWords *)&t->mtx;
        p->unk50.m[3][0] = t->pos[0];
        p->unk50.m[3][1] = t->pos[1];
        p->unk50.m[3][2] = t->pos[2];
        func_00620DA0(NULL, t->pos, D_006DE480[0x10], 0x10, -1, 0x1A193);
        break;
    default:
    case 2:
        func_00620530(p);
        break;
    }
}

/* Something burning (effect 0x12) goes with shot t. */
void func_005AE5E0(Shot *t) {
    extern u8 D_00341EB0[];
    Obj250L *func_00620B70(s16 id);
    Obj250L *p = func_00620B70(0x12);

    if (p != NULL) {
        p->unk0 = 1;
        p->unk2 = 6;
        p->unk1 = 0;
        p->unk30 = 0;
        p->id = 0x12;
        p->unk1F4 = D_00363950;
        p->kind = 0x1A;
        p->update = func_006224A0;
        p->unk4 = 0;
        p->draw = D_00341EB0;
        p->target = t;
        *(MtxWords *)&p->unk50 = *(MtxWords *)&t->mtx;
        p->mtx = &p->unk50;
        p->flags = 0x8193;
    }
}

/* What o breaks open: sparks and dust to both sides (effects 0x72 to 0x74). */
void func_005AE6A0(DrawObjFull *o) {
    extern void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
    Vec3 at;
    f32 m[16];
    Obj250L *p;

    at = *(Vec3 *)o->unk38;
    at.y += 2.0f;
    func_0018F7C0(m);
    func_00340310(0, o->unk92, 0, m);
    func_00620DA0(m, &at.x, 0, 0x72, 0, 0x1A193);
    func_00620DA0(m, &at.x, 0, 0x73, 0, 0x1A193);
    func_00340310(0x4000, o->unk92, 0, m);
    p = func_00620DB0(m, &at.x, 0xFF, 0x74, 0, 0x1A193, func_00622780);
    if (p != NULL) {
        p->unk12 = 0x12C;
        p->unkF0 = D_00239CCC;
    }
}

/* What comes out of the weapon in hand (func_00565DA0's 5): stays with it. */
void func_00622590(Obj250L *p) {
    u8 *obj = p->from;

    if (p->unk8[3] == 0) {
        if (obj != NULL) {
            p->unk8[3] = 1;
            if (((DrawObjFull *)p->target)->type == 0) {
                p->unk4 = 1;
                p->unk23C = 4;
            } else {
                p->unk4 = 3;
                p->unk23C = 7;
            }
            p->unk12 = 0x18;
            p->unkE -= 2;
            p->unk10 += 2;
        } else {
            func_00621540(p);
            func_00620530(p);
            return;
        }
    }
    *(Vec3 *)p->ofs = *(Vec3 *)(obj + 0x1F0);
    func_00622A30(p);
}

/* ---- a drop from a mouth (dog.c func_005AD890) ---- */

void func_0018FAB0(f32 *out, const f32 *m);

/* By its step. */
void func_00547A50(Obj250L *p) {
    extern void (*D_006D53B8[])(Obj250L *p);

    D_006D53B8[STATE(p, 0)](p);
}

void func_00547AA0(Obj250L *p);

void func_00547A70(Obj250L *p) {
    p->unk1 = 1;
    STATE(p, 0) = 1;
    STATE(p, 2) = 0;
    STATE(p, 3) = 0;
    p->unk1F8 = ((s32 *)p->unk1F4)[6];
    p->vel[2] = 0.0f;
    p->vel[1] = 0.0f;
    p->vel[0] = 0.0f;
    func_00547AA0(p);
}

/* The fallen drop's sound, and the spot it leaves. */
void func_00547E10(Obj250L *p, f32 *at);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00547E10(Obj250L *p, f32 *at) {
    f32 hit[3];
    f32 n[3];
    f32 to[3];
    f32 from[3];
    f32 spot[3];
    u8 what[4];

    if (p->unk10 == 0) {
        func_00623520(p->from, p->unk12, at);
    }
    if (STATE(p, 3) != 0) {
        return;
    }
    func_0018FAB0(hit, (f32 *)&p->unk50);
    to[0] = at[0];
    to[1] = at[1];
    to[2] = at[2];
    from[0] = at[0];
    from[1] = at[1];
    from[2] = at[2];
    to[1] -= 30.0f;
    if (func_0054D420(from, to, hit, n, 0, 0, what) != 0) {
        STATE(p, 3) = 1;
        spot[0] = at[0];
        spot[1] = 3.0f + hit[1];
        spot[2] = at[2];
        func_00620DA0(NULL, spot, 0xFFFF, 0x6A, 0, 0x1A193);
        STATE(p, 2) = 1;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00547E10(Obj250L *p, f32 *at) {
    u8 frame[0x80];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;


    if (p->unk10 == 0) {
        if (p->unk12 != 0) {
            func_00623520((u8 *) p->from, (s32)p->unk12, at);
        }
    }
    if (p->unk8[3] == 0) {
        func_0018FAB0(&v3.x, (const f32 *)&p->unk50);
        FIELD(&v2.x, f32, 0) = FIELD(at, f32, 0);
        FIELD(&v2.x, f32, 4) = (f32)FIELD(at, f32, 4);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(at, f32, 8);
        FIELD((frame + 0x40), f32, 0) = FIELD(at, f32, 0);
        FIELD((frame + 0x40), f32, 4) = (f32)FIELD(at, f32, 4);
        FIELD((frame + 0x40), f32, 8) = (f32)FIELD(at, f32, 8);
        v2.y -= 30.0f;
        if (func_0054D420((const f32 *)(frame + 0x40), &v2.x, &v3.x, (f32 *)(frame + 0x60), 0, 0, (frame + 0x7C)) != 0) {
            p->unk8[3] = 1;
            v.x = FIELD(at, f32, 0);
            v.y = 3.0f + v3.y;
            v.z = FIELD(at, f32, 8);
            func_00620DA0(NULL, &v.x, 0xFFFF, 0x6A, 0, 0x1A193);
            p->unk8[2] = 1;
        }
    }
}
#endif
#endif

/* It hangs from the bone (target) until frame 0x18, then falls from where that was. */
#ifdef NON_MATCHING   /* first draft */
void func_00547AA0(Obj250L *p) {
    f32 own[4][4];
    f32 (*m)[4];
    f32 v[4];
    EffectPose pose;
    EffectPart *e;
    u8 *q;
    s32 i;
    s32 id;

    p->unkE -= 2;
    if (p->unkE < 0) {
        p->unk1 = 0;
        STATE(p, 0) = 2;
        return;
    }
    m = p->target;
    if (p->unk10 >= 0x18) {
        func_0018F7C0(own[0]);
        m = own;
        for (i = 0; i < 3; i++) {
            m[0][i] = FIELD(p, f32, 0x98 + i * 4);
            m[1][i] = FIELD(p, f32, 0xA8 + i * 4);
            m[2][i] = FIELD(p, f32, 0xB4 + i * 4);
            m[3][i] = FIELD(p, f32, 0xCC + i * 4);
        }
    } else {
        for (i = 0; i < 3; i++) {
            FIELD(p, f32, 0x98 + i * 4) = m[0][i];
            FIELD(p, f32, 0xA8 + i * 4) = m[1][i];
            FIELD(p, f32, 0xB4 + i * 4) = m[2][i];
            FIELD(p, f32, 0xCC + i * 4) = m[3][i];
        }
    }
    func_001913A0(v, p->ofs, m[0]);
    for (i = 0; i < p->nparts; i++) {
        id = p->partIds[i];
        e = p->parts[i];
        q = (u8 *)e;
        if (i == 1) {
            p->vel[0] = *(f32 *)(q + 0x24);
            p->vel[1] = *(f32 *)(q + 0x28);
            p->vel[2] = *(f32 *)(q + 0x2C);
        }
        if (id != 0 && e != NULL) {
            pose.pos[2] = 0.0f;
            pose.pos[1] = 0.0f;
            pose.pos[0] = 0.0f;
            pose.scale[2] = 1.0f;
            pose.scale[1] = 1.0f;
            pose.scale[0] = 1.0f;
            pose.rot[2] = 0;
            pose.rot[1] = 0;
            pose.rot[0] = 0;
            func_00560080(p, &pose, p->unk206, id - 1);
            func_00560430(p, e);
            *(f32 *)(q + 0x24) = m[3][0] + (v[0] + pose.pos[0]);
            *(f32 *)(q + 0x28) = m[3][1] + (v[1] + pose.pos[1]);
            *(f32 *)(q + 0x2C) = m[3][2] + (v[2] + pose.pos[2]);
            *(s16 *)(q + 0x30) = pose.rot[0];
            *(s16 *)(q + 0x32) = pose.rot[1];
            if (!(e->unk4 & 0x800)) {
                *(s16 *)(q + 0x32) += p->unk92;
            }
            *(s16 *)(q + 0x34) = pose.rot[2];
            *(f32 *)(q + 0x38) = pose.scale[0];
            *(f32 *)(q + 0x3C) = pose.scale[1];
            *(f32 *)(q + 0x40) = pose.scale[2];
            *(f32 *)(q + 0x14) = 1.0f;
            *(f32 *)(q + 0x10) = 1.0f;
            *(f32 *)(q + 0xC) = 1.0f;
            *(s32 *)(q + 0x20) = 0;
            *(s32 *)(q + 0x1C) = 0;
            p->unkF4[i] = 1;
        } else {
            p->unkF4[i] = 0;
        }
        if (i == 1) {
            func_00547E10(p, (f32 *)(q + 0x24));
        }
    }
    p->unk10 += 2;
}
#endif

void func_00547DE0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* An effect of its own kind at pos (D_006D7D08's n: which, and its sound), as big as size. */
void func_005ADA40(f32 *pos, s32 n, f32 size) {
    extern s16 D_006D7D08[][2];
    extern u8 D_006DE480[];
    extern void func_00622660(Obj250L *p);
    extern void func_001B6FD0(f32 *pos, s32 id);
    s16 id = D_006D7D08[n][0];
    s16 se = D_006D7D08[n][1];
    Obj250L *p = func_00620DB0(NULL, pos, D_006DE480[id], id, 0, 0x1A193, func_00622660);

    if (p != NULL && size != 1.0f) {
        FIELD(p, f32, 0xBC) = size;
        FIELD(p, f32, 0xB8) = size;
        FIELD(p, f32, 0xB4) = size;
        p->unk23E = 4;
    }
    if (se != -1) {
        func_001B6FD0(pos, se);
    }
}

/* ---- a piece of a body (func_005ADF20's), by its step ---- */

void func_0055F560(Obj250L *p) {
    extern void (*D_006D5BD8[])(Obj250L *p);

    D_006D5BD8[STATE(p, 0)](p);
}

void func_0055F580(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0055F580(Obj250L *p) {
    extern f32 D_00239D20;
    extern f32 D_00239DA4;
    f32 r;

    p->unk1 = 1;
    STATE(p, 0) = 1;
    STATE(p, 1) = 0;
    func_00621710(p);
    *(Vec3 *)p->ofs = p->pos;
    if (p->unk4 < 2) {
        FIELD(p, s16, 0x9A) = func_001ADEF0(1);
    } else {
        FIELD(p, s16, 0x9A) = 0;
    }
    FIELD(p, s16, 0x98) = func_001ADEF0(1);
    FIELD(p, s16, 0x9C) = func_001ADEF0(1);
    p->unkC = 5;
    p->unkF0 = D_00239DA4;
    p->acc[0] = 0.0f;
    p->acc[1] = D_00239D20;
    p->acc[2] = 0.0f;
    p->vel[1] = 5.0f;
    if (p->unk5 == 0) {
        p->vel[0] = 5.0f;
        p->vel[2] = 0.0f;
        if (rnd() & 1) {
            p->acc[0] = -p->acc[0];
            p->vel[0] = -p->vel[0];
        }
    } else if (p->unk32 != 5) {
        r = rnd() & 3;
        p->vel[2] = -3.0f - r;
        r -= 1.5f;
        p->vel[1] += r;
        p->vel[0] = r / 10.0f;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239D20;
extern f32 D_00239D24;

void func_0055F580(Obj250L *p) {
    f32 temp_f3;
    f32 temp_f3_2;

    p->unk1 = 1;
    p->unk8[0] = 1;
    p->unk8[1] = 0;
    func_00621710(p);
    p->ofs[0] = p->pos.x;
    p->ofs[1] = p->pos.y;
    p->ofs[2] = p->pos.z;
    if ((s32) p->unk4 < 2) {
        FIELD(p, u16, 0x9A) = func_001ADEF0(1);
    } else {
        FIELD(p, u16, 0x9A) = 0U;
    }
    FIELD(p, u16, 0x98) = func_001ADEF0(1);
    FIELD(p, u16, 0x9C) = func_001ADEF0(1);
    p->unkC = 5;
    p->unkF0 = D_00239D24;
    p->acc[0] = 0.0f;
    p->acc[1] = D_00239D20;
    p->acc[2] = 0.0f;
    p->vel[1] = 5.0f;
    if (p->unk5 == 0) {
        p->vel[0] = 5.0f;
        p->vel[2] = 0.0f;
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            p->acc[0] = -p->acc[0];
            p->vel[0] = -p->vel[0];
        }
    } else if ((s32) p->unk32 < 5) {
        temp_f3 = (f32) (func_001ADEF0(1) & 0xFFFF & 3);
        p->vel[2] = -3.0f - temp_f3;
        temp_f3_2 = temp_f3 - 1.5f;
        p->vel[1] += temp_f3_2;
        p->vel[0] = temp_f3_2 / 10.0f;
    }
}
#endif
#endif

/* It flies, and is gone when it fades or hits something. */
void func_0055F6F0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_0055F6F0(Obj250L *p) {
    f32 hit[4];
    f32 n[4];
    u8 what[4];

    p->rot[0] += FIELD(p, s16, 0x98);
    p->rot[1] += FIELD(p, s16, 0x9A);
    p->rot[2] += FIELD(p, s16, 0x9C);
    *(Vec3 *)p->ofs = p->pos;
    p->pos.x += p->vel[0];
    p->pos.y += p->vel[1];
    p->pos.z += p->vel[2];
    p->vel[0] += p->acc[0];
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    if (--p->unkC < 0) {
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f) {
            p->colour[3] = 0.0f;
            STATE(p, 0) = 2;
            p->unk1 = 0;
        }
    }
    func_00621710(p);
    if (func_0054D420(p->ofs, &p->pos.x, hit, n, 0, 0, what) != 0) {
        STATE(p, 0) = 2;
        p->unk1 = 0;
    }
}
#endif

void func_0055F840(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);

/* A crow's feather (func_005AD5B0): waits a moment, flies off (unk8[3] frames), then sinks. */
#ifdef NON_MATCHING   /* first draft */
void func_00621EB0(Obj250L *p) {
    PartList *l;
    s32 i;

    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0)++;
        STATE(p, 1) = rnd() % 5;
        p->kind = 0x12;
        p->unk1 = 0;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
        p->rot[2] = 0;
        p->rot[0] = 0;
        p->rot[1] = rnd();
        FIELD(p, s16, 0x9A) = (rnd() & 0xFFF) - 0x800;
    case 1:
        if (STATE(p, 1) != 0) {
            STATE(p, 1)--;
            break;
        }
        STATE(p, 0) = 2;
        p->unk1 = 1;
    case 2:
        if (p->unkE < 0) {
            func_00621540(p);
            func_00620530(p);
            break;
        }
        p->rot[1] += FIELD(p, s16, 0x9A);
        p->ofs[1] += p->vel[1];
        p->vel[1] += p->acc[1];
        if (STATE(p, 3) != 0) {
            p->ofs[0] += p->vel[0];
            p->vel[0] += p->acc[0];
            p->ofs[2] += p->vel[2];
            p->vel[2] += p->acc[2];
            if (--STATE(p, 3) == 0) {
                p->vel[1] = ((rnd() & 0x3F) + 0x30) / -30.0f;
                p->acc[1] = (rnd() & 0x3F) / -300.0f;
            }
        }
        l = (PartList *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            p->unkF4[i] = func_00621060(p, l->parts[i], l->ids[i], 10);
        }
        p->unkE -= 2;
        p->unk10 += 2;
        break;
    }
}
#endif

void func_00622660(Obj250L *p);

/* The pool under a dead one (or a thing, 0x37): spreads, stays a while and fades. Under an enemy drops still
   fall into it for a second. */
#ifdef NON_MATCHING   /* first draft */
void func_00622140(Obj250L *p) {
    extern f32 D_00239D4C;          /* 0.8 */
    extern f32 D_00239D7C;          /* 0.2 */
    extern f32 D_00239E0C;          /* -0.01 */
    u8 *of = p->target;
    PartList *l;
    Obj250L *q;
    Vec3 v;
    s32 i;
    s16 r;

    if (of == NULL) {
        func_00621540(p);
        func_00620530(p);
        return;
    }
    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0) = 1;
        STATE(p, 1) = 0;
        p->unk1 = 1;
        p->unkC = 0x38;
        p->unk12 = 0x1E;
        if (of[3] == 0x37) {
            p->unk5 = of[0x188];
        }
    case 1:
        if (p->unkE > 0) {
            l = (PartList *)p->partIds;
            for (i = 0; i < p->nparts; i++) {
                p->unkF4[i] = func_00620ED0(p, l->parts[i], l->ids[i]);
            }
            p->unkE -= 2;
            p->unk10 += 2;
        } else {
            STATE(p, 0) = 2;
            if (p->unk5 == 0) {
                p->unkE = 300;
            } else {
                p->unkE = 30;
            }
        }
        break;
    case 2:
        if (--p->unkE < 0) {
            STATE(p, 0) = 3;
            p->unkF0 = D_00239E0C;
            p->unkE = 100;
        }
        break;
    case 3:
        if (--p->unkE < 0) {
            func_00621540(p);
            func_00620530(p);
        } else {
            func_00622960(p, p->unkF0);
        }
        break;
    }
    if (p->unk0 != 0 && of[3] == 0x1E) {
        if (STATE(p, 1) == 1 && --p->unk12 < 0) {
            STATE(p, 1) = 2;
        }
        if (--p->unkC < 0 && STATE(p, 1) != 2) {
            STATE(p, 1) = 1;
            r = rnd();
            p->unkC = (r & 3) + 6;
            v = *(Vec3 *)p->ofs;
            v.x += (r & 0x1F) - 15.0f;
            v.z += ((r >> 8) & 0x1F) - 15.0f;
            q = func_00620DB0(NULL, &v.x, 0, 0x73, 0, 0x1A193, func_00622660);
            if (q != NULL) {
                q->unkB4[0] = q->unkB4[1] = q->unkB4[2] = D_00239D4C + (rnd() % 4) / 10.0f;
                q->unk23E = 4;
                q->unk4 = 2;
                func_00621770(q, D_00239D7C, 0.0f, 0.0f);
            }
        }
    }
}
#endif

/* Splinters (func_005ADE70), by kind: the effect, how many (at least, and a mask of more), and eight sizes. */
typedef struct {
    u8 id;
    u8 n;
    u8 more;
    u8 size[8];
} Splinters;
extern Splinters D_006D7D20[];
extern u8 D_006DE480[];

/* Splinters of kind `how` at pos (0 to 2 glass, 3 and 4 wood, 5 something that flies). */
void func_005ADE70(f32 *pos, s16 heading, s32 how);
#ifdef NON_MATCHING   /* first draft */
void func_005ADE70(f32 *pos, s16 heading, s32 how) {
    extern u8 D_00341EB0[];
    extern void func_0055F560(Obj250L *p);
    extern void func_00621600(Obj250L *p, s32 id, s32 a);
    Obj250L *func_00620B70(s16 id);
    u8 pad[12] = { 0 };
    f32 m[16];
    Splinters *k = &D_006D7D20[how];
    Obj250L *p;
    s32 id = k->id;
    s32 other = D_00306590.unk1A != 1;
    s32 n;
    f32 by;
    u32 size;

    n = k->n + (func_001ADEF0(1) & k->more);
    func_0018F7C0(m);
    func_00340210(0, heading, 0, m);
    do {
        if ((p = func_00620B70(id)) != NULL) {
            func_00621600(p, id, 0);
            p->unk0 = 1;
            p->unk1 = 0;
            p->kind = 0x19;
            p->update = func_0055F560;
            p->draw = D_00341EB0;
            p->kind = 0x19;
            p->unk5 = other;
            p->flags = 0x8193;
            p->unk1F4 = D_00363950;
            *(Vec3 *)p->unkD8 = *(Vec3 *)pos;
            p->mtx = NULL;
            p->unk32 = how;
            p->unk234 = heading;
            if (how == 5) {
                by = (f32)(func_001ADEF0(1) % 201) - 70.0f;
            } else {
                by = (f32)(func_001ADEF0(1) % 101) - 50.0f;
            }
            p->pos.y = p->unkD8[1] + by;
            by = (f32)(func_001ADEF0(1) % 101) - 50.0f;
            size = k->size[func_001ADEF0(1) & 7];
            if (other == 0) {
                p->pos.x = p->unkD8[0];
                p->pos.z = p->unkD8[2] + by;
                p->unk4 = size;
                p->unk30 = size;
            } else {
                p->pos.x = p->unkD8[0] + by;
                p->pos.z = p->unkD8[2];
                p->unk4 = 0;
                p->unk30 = 0;
                p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = (f32)size / 10.0f;
                if (how == 5) {
                    p->vel[0] = (f32)(func_001ADEF0(1) & 7);
                    if (by < 0.0f) {
                        p->vel[0] = -p->vel[0];
                    }
                    p->vel[1] = (f32)(func_001ADEF0(1) & 3);
                    p->vel[2] = 1.0f + (f32)(func_001ADEF0(1) & 0xF);
                    func_00191410(p->vel, m);
                }
            }
        }
    } while (--n != 0);
    if (how == 4) {
        func_00620DA0(NULL, pos, 0, 0x2D, 0, 0x1A193);
    }
}
#endif

/* Dust from a door that is beaten. */
void func_005AE240(f32 *pos, s16 heading) {
    Obj250L *p = func_00620DB0(NULL, pos, 0xC, 0x62, 0, 0x1A193, func_00622660);

    if (p != NULL) {
        p->unk23E = 0x80;
    }
}

/* Something that is blown to pieces: splinters of kind 5 and the blast. */
void func_005AE290(f32 *pos, s16 heading) {
    f32 m[16];

    func_0018F7C0(m);
    func_00340210(0, heading, 0, m);
    func_00620DA0(m, pos, D_006DE480[0x5C], 0x5C, 0, 0x1A193);
    func_005ADE70(pos, heading, 5);
}

typedef struct {
    Vec3 v[3];
} FireSpots;
extern FireSpots D_006D7D70;

/* A blast (as big as half of effect 0x5C) with fire at three places round it, and sound se (-1: none). */
void func_005AE310(f32 *pos, s16 heading, s32 se);
#ifdef NON_MATCHING   /* first draft */
void func_005AE310(f32 *pos, s16 heading, s32 se) {
    extern void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
    FireSpots spots = D_006D7D70;
    f32 m[16];
    Vec3 at;
    Obj250L *p;
    s32 i;

    func_0018F7C0(m);
    func_00340310(0, heading, 0, m);
    p = func_00620DB0(m, pos, D_006DE480[0x5C], 0x5C, 0, 0x1A193, func_00622660);
    if (p != NULL) {
        p->unk23E = 0x100;
        p->unkA8 = 0.5f;
    }
    for (i = 0; i < 3; i++) {
        func_001913A0(&at.x, &spots.v[i].x, m);
        func_003404F0(&at.x, pos, &at.x);
        func_00620DA0(m, &at.x, -1, 0x3C, 1, 0x1A193);
        func_00620DA0(m, &at.x, -1, 0x3D, 1, 0x1A193);
    }
    if (se != -1) {
        func_001B6FD0(pos, se);
    }
}
#endif

typedef struct {
    f32 v[3];
} DoorFireOfs;
extern Vec3 D_006D7DF0;
extern u8 D_00470090[];

/* The fire (effect 0x51, sound 0xC3) at room model `model`, event id with it. */
void func_005AF5A0(u8 model, s32 id);
#ifdef NON_MATCHING   /* first draft */
void func_005AF5A0(u8 model, s32 id) {
    extern u8 func_00551650(u8 model);
    extern void func_00623C20(Obj250L *p);
    Vec3 at = D_006D7DF0;
    f32 *m = (f32 *)(D_00470090 + 0xB20 + func_00551650(model) * 0x40);
    Obj250L *p;

    func_00191410(&at.x, m);
    p = func_00620DB0(m, &at.x, -1, 0x51, 0, 0x1A193, func_00623C20);
    if (p != NULL) {
        p->unk1FF = 0;
        p->unk12 = id;
        at.x += m[12];
        at.y += m[13];
        at.z += m[14];
        func_001B6FD0(&at.x, 0xC3);
    }
}
#endif

/* A task (func_00543800's) that goes with one of the room's parts that move: its sounds. */
typedef struct {
    u8 unk0[4];
    u8 which;           /* 0x04 */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 wait;           /* 0x0C */
    u8 unkE[0x24 - 0xE];
    Obj250L *effect;    /* 0x24 */
    u8 unk28[0x70 - 0x28];
    Vec3 was;           /* 0x70 */
} EffectTask;

typedef struct {
    u16 v[2];
} EffectKinds;
extern EffectKinds D_0023A794;
extern EffectKinds D_0023A798;
extern Obj250L *D_0023BDDC;
void func_0018FAB0(f32 *out, const f32 *m);
s32 func_005436F0(void *t);

/* The first part of that kind; none: it is over. */
#define ITS_EFFECT(k, kinds, p) \
    for (p = D_0023BDDC; p != NULL; p = p->next) { \
        if (p->unk0 != 0 && p->unk30 == kinds.v[(k)->which]) { \
            break; \
        } \
    } \
    if (p == NULL) { \
        (k)->step = 2; \
        break; \
    } \
    (k)->effect = p;

#define ITS_PLACE(p, at) \
    func_0018FAB0(&at.x, (f32 *)(p)->mtx); \
    at.x += (p)->pos.x; \
    at.y += (p)->pos.y; \
    at.z += (p)->pos.z;

/* A splash whenever it gets below 1117, at most once a second. */
void func_005439A0(EffectTask *k);
#ifdef NON_MATCHING   /* first draft */
void func_005439A0(EffectTask *k) {
    Obj250L *p;
    Vec3 at;

    switch (k->step) {
    case 0:
        ITS_EFFECT(k, D_0023A794, p)
        k->wait = 0;
        k->step++;
    case 1:
        p = k->effect;
        ITS_PLACE(p, at)
        if (k->wait == 0) {
            if (at.y < 1117) {
                if (func_001ADEF0(1) & 1) {
                    func_001B6FD0(&at.x, 0x2E);
                } else {
                    func_001B6FD0(&at.x, 0x2F);
                }
                k->wait = 60;
            }
        } else {
            k->wait--;
        }
        break;
    case 2:
        func_005436F0(k);
        break;
    }
}
#endif

/* A swish whenever it comes past the middle. */
void func_00543B20(EffectTask *k) {
    Obj250L *p;
    Vec3 at;

    switch (k->step) {
    case 0:
        ITS_EFFECT(k, D_0023A798, p)
        k->step++;
        k->was = p->pos;
    case 1:
        p = k->effect;
        ITS_PLACE(p, at)
        if (!(p->pos.z <= 0.0f) && k->was.z <= 0.0f) {
            func_001B6FD0(&at.x, 0x72);
        }
        k->was = p->pos;
        break;
    case 2:
        func_005436F0(k);
        break;
    }
}

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* A drop or splinter thrown up (func_005AF150): waits unkC frames, flies off its own way, and fades. */
void func_00622BC0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_00622BC0(Obj250L *p) {
    Mat44 m;
    s16 *spin = (s16 *)p->unk98;    /* how it tumbles */
    s16 *rot = p->rot;

    if (STATE(p, 0) == 0) {
        p->unkC--;
        if (p->unkC >= 0) {
            p->unk1 = 0;
            return;
        }
        p->unk1 = 1;
        STATE(p, 0) = 1;
        func_00340310(0, func_001ADEF0(1) & 0xFFFF, 0, m.m[0]);
        func_00191410(p->vel, m.m[0]);
        func_00191410(p->acc, m.m[0]);
        rot[0] = spin[1] = func_001ADEF0(1);
        rot[1] = spin[2] = func_001ADEF0(1);
        rot[2] = spin[0] = func_001ADEF0(1);
        func_00621710(p);
        return;
    }
    rot[0] += spin[0];
    rot[1] += spin[1];
    rot[2] += spin[2];
    p->pos.x += p->vel[0];
    p->pos.y += p->vel[1];
    p->pos.z += p->vel[2];
    p->vel[0] += p->acc[0];
    p->vel[1] += p->acc[1];
    p->vel[2] += p->acc[2];
    func_00621710(p);
    p->unk12--;
    if (p->unk12 < 0) {
        p->colour[3] -= p->unkF0;
        if (p->colour[3] < 0.0f || p->unk12 < -1000) {
            func_00621540(p);
            func_00620530(p);
        }
    }
}
#endif

extern u32 D_0048AD90[];        /* the event flags */
extern f32 D_00239DB0;
void func_00622960(Obj250L *p, f32 d);

/* Goes on until the event unk12 has come, then fades over 30 frames. */
void func_00623C20(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_00623C20(Obj250L *p) {
    func_006217F0(p);
    if (STATE(p, 3) == 0) {
        if (D_0048AD90[p->unk12 >> 5] & (1 << (p->unk12 & 0x1F))) {
            STATE(p, 3) = 1;
            p->unk12 = 30;
            p->unkF0 = D_00239DB0;
            func_001B6FD0(NULL, 0xC4);
        }
    } else if (p->unk12-- != 0) {
        p->colour[3] -= p->unkF0;
        p->unkF0 += D_00239DB0;
        if (p->colour[3] < 0.0f) {
            func_00621540(p);
            func_00620530(p);
        } else {
            func_00622960(p, -p->unkF0);
        }
    }
}
#endif

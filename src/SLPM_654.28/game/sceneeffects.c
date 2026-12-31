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
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_003463B0[];

s32 func_00650200(s16 id, f32 *m, f32 *pos, s16 *rot) {
    u8 frame[0x100];
    EffectPart *temp_v0_4;
    Mat44 *var_a1;
    Obj250L *temp_v0;
    f32 *temp_a0_2;
    f32 *var_a2;
    f32 temp_f0;
    f32 temp_v0_3;
    s16 *temp_s7;
    s16 *var_s0;
    s16 temp_a0;
    s16 temp_s6;
    s16 var_s5;
    s32 temp_a6;
    s32 temp_fp;
    s32 var_a0;
    s32 var_s0_2;
    s32 var_s7;
    u8 *var_s2;
    u8 var_v0;
    u8 *temp_fp_2;
    u8 *temp_v0_2;

    u8 *var_s6;

    var_s5 = id;
    var_s0 = rot;
    temp_fp = D_00306590.unk4C + 0x301300;
    if (id < 0) {
        var_s7 = 1;
        var_s5 = (s16)(s16)(s64) -var_s5;
    } else {
        var_s7 = 0;
    }
    FIELD(frame, s32, 0xA0) = (s32)var_s5;
    var_s2 = (u8 *)((u8 *)D_006DFAB0 - 6);
loop_4:
    var_s2 += 6;
    temp_a0 = FIELD(var_s2, s16, 0);
    if (temp_a0 < 0) {
        return 0;
    }
    if (temp_a0 == FIELD(frame, s32, 0xA0)) {
        temp_v0 = func_006508F0((s32)temp_a0);
        if (temp_v0 != NULL) {
            temp_s6 = FIELD(var_s2, s16, 0);
            func_00650800(temp_v0, temp_s6 & 0xFFFF, (s16)(s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % (s32)FIELD((temp_fp + temp_s6), u8, 0)) & 0xFFFF));
            temp_v0_2 = (u8 *)(D_00306590.unk4C + 0x301000);
            temp_a6 = FIELD(temp_v0_2, s32, 0x1C);
            temp_fp_2 = (u8 *)(temp_a6 + ((u16)temp_v0->unk206 * 0x14));
            temp_v0->unk0 = 1;
            temp_v0->unk1 = 0;
            temp_v0->unkC = 0;
            temp_v0->unk240 = FIELD(temp_fp_2, s16, 0x12);
            temp_v0->unkE = FIELD(temp_fp_2, s16, 0x12);
            temp_v0->unk10 = 0;
            temp_v0->unk12 = (s16)FIELD(var_s2, u8, 3);
            temp_v0->update = func_00650960;
            temp_v0->kind = 0xDE;
            temp_v0->unk4 = (u8)var_s5;
            temp_v0->draw = F2_D_003463B0;
            temp_v0->unk23C = FIELD(var_s2, u16, 4) & ~0x100;
            temp_v0->unk1F4 = temp_v0_2;
            temp_v0->unk1F8 = FIELD(temp_v0_2, s32, 0x18);
            temp_v0->ofs[2] = 0.0f;
            temp_v0->ofs[1] = 0.0f;
            temp_v0->ofs[0] = 0.0f;
            var_s6 = (u8 *)(temp_a6 + FIELD(temp_fp_2, s32, 0));
            if ((FIELD(var_s2, u16, 4) & 0x100) && (var_s7 == 0)) {
                temp_v0->unkC = 0;
                var_v0 = FIELD(var_s2, u8, 3);
                if (var_v0 == 0) {
                    var_v0 = (u8)(temp_v0->unkE >> 1);
                    if (temp_v0->unkE < 0) {
                        var_v0 = (u8)((s32)(temp_v0->unkE + 1) >> 1);
                    }
                }
                temp_v0->unkE = (s16)var_v0;
                temp_v0->unk23E = (s16) -FIELD(frame, s32, 0xA0);
                if (pos != NULL) {
                    temp_v0->pos.x = FIELD(pos, f32, 0);
                    temp_v0->pos.y = FIELD(pos, f32, 4);
                    temp_v0->pos.z = FIELD(pos, f32, 8);
                } else {
                    temp_v0->pos.z = 0.0f;
                    temp_v0->pos.y = 0.0f;
                    temp_v0->pos.x = 0.0f;
                }
                if (var_s0 != NULL) {
                    temp_v0->rot[0] = FIELD(var_s0, s16, 0);
                    temp_v0->rot[1] = FIELD(var_s0, s16, 2);
                    temp_v0->rot[2] = FIELD(var_s0, s16, 4);
                    temp_v0->rot[3] = FIELD(var_s0, s16, 6);
                } else {
                    temp_v0->rot[2] = 0;
                    temp_v0->rot[1] = 0;
                    temp_v0->rot[0] = 0;
                }
                temp_v0->mtx = (Mat44 *) m;
                temp_v0->update = func_00650DE0;
                return 0;
            }
            if (m != NULL) {
                var_a1 = &temp_v0->unk50;
                var_a0 = 8;
                var_a2 = m;
                do {
                    var_a0 -= 1;
                    temp_v0_3 = FIELD(var_a2, f32, 4);
                    var_a1->m[0][0] = FIELD(var_a2, f32, 0);
                    var_a2 = (f32 *)((u8 *)var_a2 + 8);
                    var_a1->m[0][1] = temp_v0_3;
                    var_a1 = (Mat44 *)((u8 *)var_a1 + 8);
                } while (var_a0 > 0);
                temp_v0->mtx = &temp_v0->unk50;
                temp_v0->target = m;
            } else {
                func_0018F7C0(temp_v0->unk50.m[0]);
                temp_v0->mtx = NULL;
                temp_v0->unk23C &= ~0x2001;
            }
            if (FIELD(var_s2, u16, 4) & 0x800) {
                FIELD(frame, u16, 0xFA) = func_001ADEF0(1);
                if (var_s0 == NULL) {
                    FIELD(frame, s16, 0xFC) = 0;
                    var_s0 = (s16 *)(frame + 0xF8);
                    FIELD(frame, s16, 0xF8) = 0;
                } else {
                    FIELD(var_s0, s16, 2) = (s16)(FIELD(var_s0, s16, 2) + (s16)FIELD(frame, u16, 0xFA));
                }
            }
            if (var_s0 != NULL) {
                if ((FIELD(var_s0, s16, 0) != 0) || (FIELD(var_s0, s16, 2) != 0) || (FIELD(var_s0, s16, 4) != 0)) {
                    temp_v0->unk23C |= 8;
                    temp_v0->rot[0] = FIELD(var_s0, s16, 0);
                    temp_v0->rot[1] = FIELD(var_s0, s16, 2);
                    temp_v0->rot[2] = FIELD(var_s0, s16, 4);
                    temp_v0->rot[3] = FIELD(var_s0, s16, 6);
                    func_0018F7C0((f32 *)(frame + 0xB0));
                    func_00340310(FIELD(var_s0, s16, 0), FIELD(var_s0, s16, 2), FIELD(var_s0, s16, 4), (f32 *)(frame + 0xB0));
                    func_00190DB0(temp_v0->unk50.m[0], (const f32 *)(frame + 0xB0));
                    if (m == NULL) {
                        temp_v0->mtx = &temp_v0->unk50;
                    }
                }
            }
            temp_s7 = temp_v0->partIds;
            var_s0_2 = 0;
            temp_v0->flags = 0x5A193;
            temp_v0->nparts = 0;
            while (var_s0_2 < (s32)FIELD(temp_fp_2, u16, 0xC)) {
                temp_v0_4 = func_00620610();
                if (temp_v0_4 != NULL) {
                    temp_v0_4->owner = temp_v0;
                    temp_v0_4->unk2 = func_00650890((s16)FIELD(var_s6, u8, 4));
                    temp_v0_4->unk1 = FIELD(var_s6, u8, 5);
                    temp_v0_4->unk4 = (s32)temp_v0->flags;
                    temp_s7[var_s0_2] = (s16)FIELD(var_s6, u8, 6);
                    FIELD(((u8 *)temp_s7 + (var_s0_2 * 4)), EffectPart *, 0x20) = temp_v0_4;
                    temp_v0->nparts += 1;
                    if (!(FIELD(var_s2, u8, 2) & (1 << var_s0_2))) {
                        temp_v0_4->unk4 |= 0x800;
                    }
                } else {
                    temp_s7[var_s0_2] = -1;
                    FIELD(((u8 *)temp_s7 + (var_s0_2 * 4)), s32, 0x20) = 0;
                }
                var_s0_2 += 1;
                var_s6 = (u8 *)((u8 *)var_s6 + 8);
            }
            temp_v0->unk23E = 0;
            if (pos != NULL) {
                temp_a0_2 = temp_v0->ofs;
                temp_v0->ofs[0] = FIELD(pos, f32, 0);
                temp_v0->ofs[1] = FIELD(pos, f32, 4);
                temp_v0->ofs[2] = FIELD(pos, f32, 8);
                if (m != NULL) {
                    temp_v0->unkD8[0] = FIELD(pos, f32, 0);
                    temp_v0->unkD8[1] = FIELD(pos, f32, 4);
                    temp_v0->unkD8[2] = FIELD(pos, f32, 8);
                    if (temp_v0->unk23C & 0x80) {
                        func_003404F0((f32 *)temp_a0_2, (const f32 *)((Vec3 *) ((u8 *)m + 0x30)), (const f32 *)pos);
                        func_0018F7C0(temp_v0->unk50.m[0]);
                    } else {
                        func_001913A0(temp_a0_2, temp_v0->unkD8, temp_v0->unk50.m[0]);
                    }
                }
            } else {
                temp_v0->unkD8[2] = 0.0f;
                temp_v0->unkD8[1] = 0.0f;
                temp_v0->unkD8[0] = 0.0f;
                temp_v0->ofs[2] = 0.0f;
                temp_v0->ofs[1] = 0.0f;
                temp_v0->ofs[0] = 0.0f;
            }
            if (FIELD(var_s2, u16, 4) & 0x1000) {
                temp_f0 = 0.5f + ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 6) / 10.0f);
                temp_v0->unkB4[2] = temp_f0;
                temp_v0->unkB4[1] = temp_f0;
                temp_v0->unkB4[0] = temp_f0;
                temp_v0->unk23E |= 4;
            }
            if ((temp_v0->unk23C & 0x10) && (m != NULL)) {
                func_0018F7C0(temp_v0->unk50.m[0]);
                temp_v0->unk50.m[3][0] = FIELD(m, f32, 0x30);
                temp_v0->unk50.m[3][1] = FIELD(m, f32, 0x34);
                temp_v0->unk50.m[3][2] = FIELD(m, f32, 0x38);
            }
            if (FIELD(var_s2, u16, 4) & 0x60) {
                func_0018F7C0((f32 *)(frame + 0xB0));
                func_0018FB70(D_00239E94, (f32 *)(frame + 0xB0));
                if (FIELD(var_s2, u16, 4) & 0x40) {
                    func_0018FAD0(D_00239CDC, (f32 *)(frame + 0xB0));
                }
                func_00190D50(temp_v0->unk50.m[0], (const f32 *)(frame + 0xB0), temp_v0->unk50.m[0]);
            }

            return (s32)temp_v0;
        }
        return (s32)temp_v0;
    }
    goto loop_4;
}
#endif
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
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00650960(Obj250L *p) {
    u8 frame[0x80];
    Mat44 *var_a1;
    Mat44 *var_a1_2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 *temp_s1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    u8 *var_a2;

    u8 *var_a2_2;

    if (p->unk8[0] == 0) {
        p->unk8[0] = 1;
        p->unk1 = 1;
    }
    if (p->unk23C & 1) {
        var_a2 = p->target;
        var_a1 = &p->unk50;
        var_a0 = 8;
        do {
            var_a0 -= 1;
            temp_v0 = FIELD(var_a2, f32, 4);
            var_a1->m[0][0] = FIELD(var_a2, f32, 0);
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
            var_a1->m[0][1] = temp_v0;
            var_a1 = (Mat44 *)((u8 *)var_a1 + 8);
        } while (var_a0 > 0);
        if (p->unk23C & 8) {
            func_0018F7C0((f32 *)(frame + 0x40));
            func_00340310(p->rot[0], p->rot[1], p->rot[2], (f32 *)(frame + 0x40));
            func_00190DB0(p->unk50.m[0], (const f32 *)(frame + 0x40));
        }
        func_001913A0(p->ofs, p->unkD8, p->unk50.m[0]);
    }
    if (p->unk23C & 0x2000) {
        var_a2_2 = p->target;
        var_a1_2 = &p->unk50;
        var_a0_2 = 8;
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_001913A0(p->ofs, p->unkD8, p->unk50.m[0]);
        func_003404F0((f32 *)((Vec3 *) p->ofs), (const f32 *)((Vec3 *) p->unk50.m[3]), (const f32 *)((Vec3 *) p->ofs));
        func_0018F7C0(p->unk50.m[0]);
    }
    if ((p->unkE < 0) && (p->unk23C & 2)) {
        p->unkE = p->unk240;
        p->unk10 = 0;
    }
    temp_s1 = p->partIds;
    if (p->unkE < 0) {
        if (!(p->unk23C & 4)) {
            func_00621540(p);
            func_00620530(p);
        }
    } else {
        var_s0 = 0;
        while (var_s0 < (s32)p->nparts) {
            p->unkF4[var_s0] = func_00650AE0(p, FIELD(((u8 *)temp_s1 + (var_s0 * 4)), EffectPart *, 0x20), temp_s1[var_s0], p->unk23E);
            var_s0 += 1;
        }
        p->unkE -= 2;
        p->unk10 += 2;
    }
}
#endif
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
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00650AE0(Obj250L *p, EffectPart *e, s16 n, s16 flags) {
    u8 frame[0xF0];
    Vec3 v2;
    s32 temp_fp;
    u32 var_s2;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 *temp_s1;
    u8 *temp_s7;

    u8 *temp_v1;

    FIELD(frame, s32, 0xBC) = (s32)flags;
    if (n != 0) {
        if (e != NULL) {
            FIELD(frame, f32, 0xC8) = 0.0f;
            FIELD(frame, f32, 0xC4) = 0.0f;
            FIELD(frame, f32, 0xC0) = 0.0f;
            FIELD(frame, f32, 0xD4) = 1.0f;
            FIELD(frame, f32, 0xD0) = 1.0f;
            FIELD((frame + 0xCC), f32, 0) = 1.0f;
            FIELD(frame, s16, 0xDC) = 0;
            FIELD(frame, s16, 0xDA) = 0;
            FIELD((frame + 0xD8), s16, 0) = 0;
            func_00560080(p, (EffectPose *)(f32 *)(frame + 0xC0), (u16)p->unk206, n - 1);
            temp_a0 = p->unk1F4;
            var_s2 = 0;
            temp_s7 = FIELD(temp_a0, u8 *, 0x18);
            temp_s1 = FIELD(temp_a0, u8 *, 0x1C);
            FIELD(frame, s32, 0xA0) = FIELD(((e->unk1 * 2) + (((u16)e->unk2 << 5) + (u8 *)temp_s7)), s16, 0x1024) * 0x98;
loop_7:
            temp_v1 = (u8 *)(FIELD(frame, s32, 0xA0) + FIELD(temp_s7, s32, 0x808));
            temp_fp = var_s2 * 4;
            if (var_s2 < (u32)FIELD(temp_v1, u32, 4)) {
                temp_a1 = (u8 *)temp_s1 + FIELD(temp_s1, s32, 4) + (FIELD(((u8 *)temp_v1 + temp_fp), s32, 8) * 8);
                if (FIELD(temp_a1, s16, 6) == 0xB) {
                    FIELD(((u8 *)e + temp_fp), f32, 0x50) = (f32)(1.0f - (func_005607B0((u8 *)temp_s1 + FIELD(temp_a1, s32, 0), (s32)p->unk10, (s32)FIELD(temp_a1, s16, 4)) / 16.0f));
                }
                var_s2 += 1;
                goto loop_7;
            }
            if (p->unk23C & 0x200) {
                func_00560680(p, e, (u16)p->unk206, n - 1);
            } else {
                FIELD(e, s32, 0x20) = 0;
                FIELD(e, s32, 0x1C) = 0;
            }
            if (FIELD(frame, s32, 0xBC) & 4) {
                FIELD(frame, f32, 0xC0) *= p->unkB4[0];
                FIELD(frame, f32, 0xC4) *= p->unkB4[1];
                FIELD(frame, f32, 0xC8) *= p->unkB4[2];
                FIELD((frame + 0xCC), f32, 0) = (f32)(FIELD((frame + 0xCC), f32, 0) * p->unkB4[0]);
                FIELD(frame, f32, 0xD0) *= p->unkB4[1];
                FIELD(frame, f32, 0xD4) *= p->unkB4[2];
            }
            if (p->mtx != NULL) {
                func_001913A0(&v2.x, (f32 *)(frame + 0xC0), p->mtx->m[0]);
            } else {
                FIELD(&v2.x, s64, 0) = (s64)FIELD((f32 *)(frame + 0xC0), s64, 0);
                FIELD(&v2.x, f32, 8) = (f32)FIELD((f32 *)(frame + 0xC0), f32, 8);
            }
            e->pos[0] = p->ofs[0] + v2.x;
            e->pos[1] = p->ofs[1] + v2.y;
            e->pos[2] = p->ofs[2] + v2.z;
            e->rot[0] = FIELD((frame + 0xD8), s16, 0);
            e->rot[1] = FIELD((frame + 0xD8), s16, 2);
            e->rot[2] = FIELD((frame + 0xD8), s16, 4);
            e->rot[3] = FIELD((frame + 0xD8), s16, 6);
            e->scale[0] = FIELD((frame + 0xCC), f32, 0);
            e->scale[1] = FIELD((frame + 0xCC), f32, 4);
            e->scale[2] = FIELD((frame + 0xCC), f32, 8);
            e->colour[2] = 1.0f;
            e->colour[1] = 1.0f;
            e->colour[0] = 1.0f;
            if (p->unk23C & 0x400) {
                e->pos[0] += p->unk50.m[3][0];
                e->pos[1] += p->unk50.m[3][1];
                e->pos[2] += p->unk50.m[3][2];
                func_006214C0(p, e, (f32)p->unk12);
                e->pos[0] -= p->unk50.m[3][0];
                e->pos[1] -= p->unk50.m[3][1];
                e->pos[2] -= p->unk50.m[3][2];
            }
            return 1;
        }

        return 0;
    }
    return 0;
}
#endif
#endif

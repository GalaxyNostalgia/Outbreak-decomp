#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "enemy.h"
#include "enemykind.h"

/* GAME.BIN: an enemy on fire (EnemySet.unk45 & 8): three effects on one of its bones, the flames, their
   glow and the smoke, and its colour, which goes black meanwhile and comes back as the fire dies. */

typedef struct {
    u16 id;
    s32 flags;          /* 0x4 */
} FireDef;              /* 0x8 */

typedef struct {
    f32 unk0;
    f32 colour[3];      /* 0x04 */
    u8 unk10[0x4C - 0x10];
} TexLight;             /* 0x4C */

extern FireDef D_006D5660[4];   /* by which: 0 flames, 1 their glow, 2 smoke, 3 (elsewhere) */
extern void (*D_006D5680[4])(Obj250L *p);
extern s32 D_006D5690[4];       /* how high each starts */
extern EnemySet D_0071A030[];
extern TexLight D_004BEEF0[];   /* by a texture's number */
extern u8 D_00343030[];
extern f32 D_00239D14;          /* a burnt one's red, */
extern f32 D_00239D18;          /* green and blue */
extern f32 D_00239D1C;          /* 1 / 120: they fade so much a frame */

#define SMOKE_ALPHA(p)  ((p)->colour[3])
#define FADED(p)        ((p)->vel[0])
#define MATERIAL(t)     (&D_004BEEF0[FIELD((t)->model, u16, 8)])

void func_0018F7C0(f32 *m);
void func_00560400(Obj250L *p, void **out, s32 n);
void func_00620530(Obj250L *p);
Obj250L *func_00620B70(s16 id);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00622960(Obj250L *p, f32 f);
void func_00554740(Obj250L *p, s32 which, s32 bone, Thing *t);
void func_00554810(Obj250L *p);
void func_00554CF0(Obj250L *p);
void func_00554D20(Obj250L *p);
s32 func_00554DB0(Obj250L *p);
void func_005A8160(Thing *t, f32 r, f32 g, f32 b);

/* Sets t on fire, at a bone. */
void func_00554600(Thing *t, s32 bone) {
    Obj250L *p;
    Obj250L *q;
    TexLight *m;

    if ((p = func_00620B70(0x70)) == NULL) {
        return;
    }
    if ((q = func_00620B70(0x6E)) != NULL) {
        func_00554740(q, 1, bone, t);
    }
    if ((q = func_00620B70(0x6F)) != NULL) {
        func_00554740(q, 2, bone, t);
    }
    func_00554740(p, 0, bone, t);
    m = MATERIAL(t);
    p->unkB4[0] = m->colour[0];
    p->unkB4[1] = m->colour[1];
    p->unkB4[2] = m->colour[2];
    p->acc[0] = (m->colour[0] - D_00239D14) / 120.0f;
    p->acc[1] = (m->colour[1] - D_00239D18) / 120.0f;
    p->acc[2] = (m->colour[2] - D_00239D18) / 120.0f;
    func_005A8160(t, D_00239D14, D_00239D18, D_00239D18);
}

/* Makes p the fire's effect which. */
void func_00554740(Obj250L *p, s32 which, s32 bone, Thing *t) {
    void *def[2];

    p->kind = 0xF;
    p->unk4 = which;
    p->unk5 = bone;
    p->update = func_00554810;
    p->draw = NULL;
    p->unk32 = 0;
    p->unk33[0] = t->set;
    p->flags = D_006D5660[which].flags;
    p->target = t;
    func_00621600(p, D_006D5660[which].id, 0);
    func_00560400(p, def, (u16)p->unk206);
    func_00620C50(p, def[0], def[1], -(((p->flags & 0x800) != 0) ^ 1));
    FIELD(p, Thing *, 0x98) = t;
}

/* Each frame. */
void func_00554810(Obj250L *p) {
    func_00554D20(p);
    D_006D5680[STATE(p, 0)](p);
}

/* 0: starts. */
void func_00554860(Obj250L *p);
#ifdef NON_MATCHING   /* registers */
void func_00554860(Obj250L *p) {
    Thing *t = p->target;

    p->unk1 = 1;
    STATE(p, 0) = 1;
    STATE(p, 2) = 0;
    STATE(p, 3) = 0;
    if (p->unk32 == 0 || p->unk12 != -1) {
        FADED(p) = p->unkF0 = D_00239D1C;
    }
    p->ofs[0] = 0.0f;
    p->ofs[1] = 0.0f;
    p->ofs[2] = 0.0f;
    p->unkD8[0] = 0.0f;
    p->unkD8[1] = D_006D5690[p->unk4] - (s32)(func_001ADEF0(1) & 0xFFFF) % 6;
    p->unkD8[2] = 0.0f;
    p->rot[2] = 0;
    p->rot[1] = 0;
    p->rot[0] = 0;
    p->unkB4[2] = 1.0f;
    p->unkB4[1] = 1.0f;
    p->unkB4[0] = 1.0f;
    func_00190ED0(p->unk50.m[0], (f32 *)BONE(t, p->unk5));
    p->mtx = &p->unk50;
    switch (p->unk4) {
    case 1:
    case 2:
        p->unk23E = 1;
        break;
    default:
        p->unk23E = 0x21;
        p->unkEC = 10.0f;
        break;
    }
    p->unkC = 15;
    p->draw = D_00343030;
    p->owner = (DrawObjFull *)t;
}
#endif

/* 1: burns; once it is out (unk9) it fades, and the colour comes back. */
void func_005549B0(Obj250L *p);
#ifdef NON_MATCHING   /* registers */
void func_005549B0(Obj250L *p) {
    Thing *t = p->target;
    Obj250L *q;
    f32 left;

    switch (p->unk4) {
    case 0:
    case 4:
        if (--p->unkC == 0) {
            p->unkC = 15;
            if ((q = func_00620B70(0x6E)) != NULL) {
                func_00554740(q, 1, p->unk5, t);
                if (p->unk32 != 0) {
                    q->unk32 = 1;
                    STATE(q, 1) = 1;
                    q->unk12 = -1;
                    FADED(q) = FADED(p);
                    SMOKE_ALPHA(q) -= q->unkF0 * STATE(p, 3);
                }
            }
        }
        func_00554DB0(p);
        break;
    case 1:
        if (func_00554DB0(p) != 0) {
            STATE(p, 0) = 3;
        }
        break;
    case 2:
        func_00554DB0(p);
        break;
    case 3:
        if (func_00554DB0(p) != 0) {
            STATE(p, 0) = 3;
        }
        break;
    default:
        func_00554CF0(p);
        break;
    }
    if (STATE(p, 1) == 0) {
        return;
    }
    if (p->unk12 >= 0) {
        p->unk12--;
        return;
    }
    switch (p->unk4) {
    case 0:
        if (STATE(p, 2) == 0) {
            STATE(p, 2) = 1;
        } else {
            p->unk4 = 4;
        }
        break;
    case 4:
        STATE(p, 3)++;
        func_005A8160(t, D_00239D14 + p->acc[0] * STATE(p, 3), D_00239D18 + p->acc[1] * STATE(p, 3),
                      D_00239D18 + p->acc[2] * STATE(p, 3));
        /* fall through */
    case 1:
    case 2:
        left = SMOKE_ALPHA(p) - p->unkF0;
        SMOKE_ALPHA(p) = left;
        if (left < 0.0f) {
            SMOKE_ALPHA(p) = 0.0f;
            p->unk1 = 0;
            STATE(p, 0) = 3;
        }
        func_00622960(p, -FADED(p));
        FADED(p) += p->unkF0;
        break;
    }
}
#endif

/* 2 */
void func_00554CC0(Obj250L *p) {
    if (func_00554DB0(p) != 0) {
        STATE(p, 0) = 3;
    }
}

/* 3: ends. */
void func_00554CF0(Obj250L *p) {
    func_00621540(p);
    func_00620530(p);
}

/* Is the enemy still there and on fire? Else it burns down, from half a second on. */
void func_00554D20(Obj250L *p) {
    Thing *t = p->target;
    s32 fire = D_0071A030[t->set].unk45 & 8;

    if (p->unk32 == 0 && p->unk4 != 3) {
        if (fire == 0 || t == NULL || t->active == 0 || p->unk33[0] != t->set) {
            p->unk32 = 1;
            STATE(p, 1) = 1;
            p->unk12 = 30;
        }
    }
}

/* Moves with its bone, and its parts one frame on: 1 every 30 frames, -1 when it isn't seen. */
s32 func_00554DB0(Obj250L *p) {
    f32 **bones;
    f32 *m;
    PartList *l;
    s32 i;

    if (p->unk1 == 0) {
        return -1;
    }
    bones = (f32 **)((u8 *)((Thing *)p->target)->model + 0x820);
    if (p->unk4 != 3) {
        func_00190ED0(p->unk50.m[0], bones[p->unk5]);
    } else {
        func_0018F7C0((f32 *)&p->unk50);
        m = bones[p->unk5];
        *(Vec3 *)p->ofs = *(Vec3 *)&m[12];
    }
    l = (PartList *)p->partIds;
    for (i = 0; i < p->nparts; i++) {
        p->unkF4[i] = func_00621060(p, l->parts[i], l->ids[i], p->unk23E);
    }
    p->unk10 += 2;
    p->unkE -= 2;
    if (p->unkE < 0) {
        p->unkE = 59;
        p->unk10 = 30;
        return 1;
    }
    return 0;
}

/* The colour of its (first) material. */
void func_005A8160(Thing *t, f32 r, f32 g, f32 b) {
    TexLight *m = MATERIAL(t);

    m->colour[0] = r;
    m->colour[1] = g;
    m->colour[2] = b;
}

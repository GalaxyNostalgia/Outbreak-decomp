#include "common.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "options.h"
#include "shot.h"
#include "thing.h"
#include "vecinl.h"

/* GAME.BIN: what flies and isn't a bullet: things thrown (kind 9), what a launcher shoots (0xF) and what an
   enemy spits (6), and the street's flames and smoke of scenario 1 (func_0055D6D0) and what passes there
   (func_00558620). shots.c has the rest and calls these. */

void func_0018F7C0(f32 *m);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const f32 *m);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
void func_001B79B0(void *t, s32 se, s32 a);
void func_001B8C60(u8 *o, u8 sound);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
Shot *func_00551E30(s32 where);
void func_00552940(Shot *t);
void func_00552BA0(Shot *t);
void func_00560400(s32 unused, void **out, s32 n);
void func_00560430(Obj250L *p, EffectPart *e);
void func_005A9960(void *o, s32 id, u8 kind);
void func_005AE5E0(Shot *t);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_005E5BC0(const f32 *p, f32 *m, s32 want);
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
void func_00620530(Obj250L *p);
Obj250L *func_00620B70(s16 id);
void func_00620C50(Obj250L *p, void *def, void *parts, s32 mask);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
void func_006214C0(Obj250L *p, EffectPart *e, f32 k);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00680260(f32 *pos);
void func_00680410(void *t, f32 *pos);
void *memset(void *p, s32 c, u32 n);

/* Where a part is on a frame (effectupd.c). */
typedef struct {
    f32 pos[3];         /* 0x00 */
    f32 scale[3];       /* 0x0C */
    s16 rot[4];         /* 0x18 */
} PartPose;
void func_00560080(Obj250L *p, PartPose *out, u16 id, s32 n);

extern ThingKind D_00357500[];  /* (SUBMAIN.BIN) by enemy type */
extern u8 D_00341EB0[];         /* (submain) the things' draw function */
extern u8 D_00343030[];         /* the effects' */
extern u8 D_0036397C[];
extern s16 D_0023BDA4;
extern f32 D_006D54F8[3];
extern f32 D_006D5508[3];
extern f32 D_00239D50;
extern f32 D_00239D54;
extern f32 D_00239CF0;          /* 0.3 */

/* The mouth of what spat (bone 0x15 or 0xE, by its variant). */
static inline f32 *spit_bone(Thing *o) {
    s32 n = (D_00357500[o->kind].defs[o->def].unk5 == 1) ? 0xE : 0x15;

    return ((f32 **)((u8 *)o->model + 0x820))[n];
}

/* A part of the spit's effect p at its place on this frame: up is what is added to its height. */
static inline void spit_part(Obj250L *p, Thing *from, EffectPart *e, s32 id, f32 up, PartPose *pose) {
    f32 v[4];

    pose->pos[0] = pose->pos[1] = pose->pos[2] = 0.0f;
    pose->scale[0] = pose->scale[1] = pose->scale[2] = 1.0f;
    pose->rot[0] = pose->rot[1] = pose->rot[2] = pose->rot[3] = 0;
    func_00560080(p, pose, p->unk206, id - 1);
    func_00560430(p, e);
    if (p->mtx != NULL) {
        pose->pos[0] += p->unkD8[0];
        pose->pos[1] = from->pos[1];
        pose->pos[2] += p->unkD8[2];
        func_001913A0(v, pose->pos, (f32 *)p->mtx);
    } else {
        v[0] = pose->pos[0] + p->unkD8[0];
        v[1] = pose->pos[1] + p->unkD8[1];
        v[2] = pose->pos[2] + p->unkD8[2];
    }
    e->pos[0] = p->ofs[0] + v[0];
    e->pos[1] = up + (p->ofs[1] + v[1]);
    e->pos[2] = p->ofs[2] + v[2];
}

/* The spit's splash where it lands: once at its height, once on the floor. */
void func_0054FAD0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_0054FAD0(Obj250L *p) {
    f32 m[16];
    f32 v[4];
    Thing *from = p->target;

    func_00190ED0(m, (f32 *)&p->unk50);
    func_0018FAB0(v, m);
    func_0018FA30(0.0f, 0.0f, 0.0f, m);
    v[0] += p->pos.x;
    v[1] += from->pos[1];
    v[2] += p->pos.z;
    func_00620DA0(m, v, 0, 0x66, 0, 0x1A193);
    func_0018F7C0(m);
    func_005E5BC0(v, m, 0xFF);
    func_0018FAB0(v, m);
    v[1] += 3.0f;
    func_0018FA30(0.0f, 0.0f, 0.0f, m);
    func_00620DA0(m, v, 0xFFFF, 0x67, 0, 0x1A193);
}
#endif

/* The spit's trail (effect 0x65): waits, follows it, and splashes when it's gone. */
void func_0054FBF0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_0054FBF0(Obj250L *p) {
    Thing *from = p->target;
    PartPose pose;
    EffectPart *e;
    s32 i;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 0;
        p->unk1F8 = ((s32 *)p->unk1F4)[6];
        p->unkC = 5;
        p->unk12 = 0xA;
    case 1:
        break;
    default:
        return;
    }
    switch (p->unk8[1]) {
    case 0:
        if (--p->unkC >= 0) {
            return;
        }
        p->unkC = 0;
        p->unk1 = 1;
        p->unk8[1]++;
        *(Vec3 *)&p->pos = *(Vec3 *)p->ofs;
    case 1:
        if (--p->unk12 < 0) {
            p->unk8[1]++;
        }
        break;
    case 2:
        if (from->active != 0) {
            for (i = 0; i < p->nparts; i++) {
                e = p->parts[i];
                spit_part(p, from, e, p->partIds[i], 0.0f, &pose);
                func_006214C0(p, e, 15.0f);
            }
            p->unk10 += 2;
            return;
        }
        p->unk8[1]++;
        p->acc[1] = 0.0f;
        p->unkD8[1] = 0.0f;
        func_0054FAD0(p);
        break;
    case 3:
        if (p->unkE < 0) {
            func_00621540(p);
            func_00620530(p);
            return;
        }
        break;
    default:
        return;
    }
    p->unkE--;
    for (i = 0; i < p->nparts; i++) {
        e = p->parts[i];
        spit_part(p, from, e, p->partIds[i], 40.0f, &pose);
        e->rot[0] = pose.rot[0];
        e->rot[1] = pose.rot[1];
        e->rot[2] = pose.rot[2];
        e->rot[3] = pose.rot[3];
        *(Vec3 *)e->scale = *(Vec3 *)pose.scale;
        e->colour[2] = 1.0f;
        e->colour[1] = 1.0f;
        e->colour[0] = 1.0f;
        *(s32 *)&e->unk1C[4] = 0;
        *(s32 *)&e->unk1C[0] = 0;
    }
    p->unk10 += 2;
}
#endif

/* An effect that runs twice as fast. */
void func_005500D0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_005500D0(Obj250L *p) {
    EffectPart *e;
    s32 i;
    u8 on;

    switch (p->unk8[0]) {
    case 0:
        p->unk8[0]++;
        p->unk1 = 1;
        p->flags |= 0x8000;
        p->unk1F8 = ((s32 *)p->unk1F4)[6];
        *(Vec3 *)&p->pos = *(Vec3 *)p->ofs;
    case 1:
        p->unkE -= 2;
        if (p->unkE < 0) {
            if (p->flags & 0x2000) {
                func_00621540(p);
            }
            func_00620530(p);
            return;
        }
        for (i = 0; i < p->nparts; i++) {
            e = p->parts[i];
            on = func_00620ED0(p, e, p->partIds[i]);
            p->unkF4[i] = on;
            if (on) {
                func_006214C0(p, e, 15.0f);
            }
        }
        p->unk10 += 2;
        break;
    case 2:
        break;
    }
}
#endif

/* What spits: a puff at its mouth. */
void func_0054F830(Shot *t);
#ifdef NON_MATCHING   /* first draft */
void func_0054F830(Shot *t) {
    f32 m[16];
    f32 at[4];
    f32 v[4];
    Thing *o = t->unk24;

    *(Vec3 *)v = *(Vec3 *)D_006D54F8;
    if (o == NULL) {
        return;
    }
    func_0018F7C0(m);
    func_00340210(0, o->rot[1], 0, m);
    func_001913A0(v, v, spit_bone(o));
    func_0018FAB0(at, spit_bone(o));
    func_003404F0(at, at, v);
    func_00620DB0(m, at, 0, 0x64, 0, 0x1A193, func_005500D0);
}
#endif

/* And the trail behind what it spat. */
void func_0054F940(Shot *t);
#ifdef NON_MATCHING   /* first draft */
void func_0054F940(Shot *t) {
    f32 m[16];
    void *def[2];
    f32 at[4];
    f32 v[4];
    Obj250L *p;
    Thing *o = t->unk24;

    *(Vec3 *)v = *(Vec3 *)D_006D5508;
    if (o == NULL) {
        return;
    }
    func_0018F7C0(m);
    func_00340210(0, o->rot[1], 0, m);
    func_001913A0(v, v, spit_bone(o));
    func_0018FAB0(at, spit_bone(o));
    func_003404F0(at, at, v);
    p = func_00620B70(0x65);
    if (p != NULL) {
        func_00621600(p, 0x65, 0);
        func_00560400((s32)p, def, (u16)p->unk206);
        p->update = func_0054FBF0;
        p->unk4 = 0;
        p->draw = D_00343030;
        p->kind = 5;
        p->ofs[0] = at[0];
        p->ofs[1] = 0.0f;
        p->ofs[2] = at[2];
        func_00190ED0((f32 *)&p->unk50, m);
        p->mtx = &p->unk50;
        p->flags = 0x1A193;
        func_00620C50(p, def[0], def[1], -1);
        p->target = t;
    }
}
#endif

/* Kind 6: something spat, which falls. */
void func_00552DF0(Shot *t);
#ifdef NON_MATCHING   /* first draft */
void func_00552DF0(Shot *t) {
    f32 m[16];
    f32 ahead[4];
    f32 v[3];
    u8 kind;

    func_0018F7C0(m);
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->vel[1] = -2.0f;
        t->acc[1] = D_00239D50;
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        func_005A9960(t, 3, 1);
        func_0054F830(t);
        func_0054F940(t);
        break;
    case 1:
        func_00340210(t->rot[0], t->rot[1], t->rot[2], m);
        ahead[2] = 1.0f;
        ahead[0] = 0.0f;
        ahead[1] = 0.0f;
        func_001913A0(v, ahead, m);
        t->pos[0] += (f32)(1.5 * v[0]);
        t->pos[2] += (f32)(1.5 * v[2]);
        t->pos[1] += t->vel[1];
        if (t->pos[1] <= t->floor) {
            t->act[0]++;
            t->pos[1] = t->floor;
            t->unk115 |= 1;
            func_00552BA0(t);
            func_001B79B0(t->owner, 7, 0);
        } else {
            t->vel[1] += t->acc[1];
        }
        break;
    }
}
#endif

/* A new shot of kind for item, whose it is, at pos turned as m, hitting with hit (part), for time frames. */
Shot *func_00552080(void *owner, s32 part, u8 kind, u8 item, const s32 *m, const f32 *pos, s16 time);
#ifdef NON_MATCHING   /* first draft */
Shot *func_00552080(void *owner, s32 part, u8 kind, u8 item, const s32 *m, const f32 *pos, s16 time) {
    Shot *t = func_00551E30(1);
    s32 i;

    if (t != NULL) {
        t->active = 1;
        t->type = 9;
        t->item = item;
        t->kind = kind;
        t->unk30 = 0xFF;
        t->update = func_00552940;
        t->draw = D_00341EB0;
        t->owner = owner;
        t->unk31 = 0x40 - D_0023BDA4;
        t->unk12 = time;
        if (pos != NULL) {
            t->pos[0] = pos[0];
            t->pos[1] = pos[1];
            t->pos[2] = pos[2];
        }
        if (m != NULL) {
            for (i = 0; i < 16; i++) {
                ((s32 *)&t->mtx)[i] = m[i];
            }
        }
        func_005A9960(t, item, part);
    }
    return t;
}
#endif

/* What it does when it hits something: an item (or weapon), the hit it becomes (0 none), a sound. */
extern u8 D_006D55F0[6][3];
extern u8 D_006D5610[6][3];

#define HIT_NOBODY(t) ((t)->unk117[0] == 0xFF && (t)->unk117[1] == 0xFF && (t)->unk117[2] == 0xFF && (t)->unk117[3] == 0xFF)

/* Kind 9: an item thrown, till it lies: what it hits, it bounces off; some break. */
void func_005539F0(Shot *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005539F0(Shot *t) {
    ItemObj *o = D_003967D0[t->item].obj;
    f32 v[4];
    f32 at[3];
    u8 kind;
    s32 i;

    if (o == NULL || (o->flags & 0x20000)) {
        t->act[0] = 0xFF;
    }
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 0;
        t->unkC = 0x3C;
        *(Vec3 *)t->vel = *(Vec3 *)o->unk20C;
        for (i = 0; i < 4; i++) {
            ((s16 *)t->unk98)[i] = *(s16 *)((u8 *)o + 0x224 + i * 2);
        }
        o->rot[1] += t->rot[1];
    case 1:
        t->unkC -= (s16)(1 << D_00306590.unkC);
        if (t->unkC < 0) {
            t->act[0]++;
        } else if (t->unk116 != 0) {
            switch (o->id) {
            case 0x72:
                *(Vec3 *)at = *(Vec3 *)t->pos;
                at[1] = 3.0f + func_005E5B40(at, &kind, 0xFF);
                if (kind != 0xFF) {
                    func_00552080(t->owner, 0, 0x14, 0x6A, NULL, at, 2);
                    func_00680410(t->owner, at);
                }
            case 0x9C:
            case 0x9F:
            case 0x9D:
            case 0x9E:
            case 0x9B:
                for (i = 0; i < 6; i++) {
                    if (o->id == D_006D55F0[i][0]) {
                        if (HIT_NOBODY(t) && (t->unk116 == 1 || t->unk116 == 2)) {
                            func_001B8C60((u8 *)t, D_006D55F0[i][2]);
                        }
                        if (D_006D55F0[i][1] != 0) {
                            t->unk115 &= 0xFE;
                            func_005A9960(t, D_006D55F0[i][1], 0);
                        }
                        break;
                    }
                }
                t->act[0]++;
                break;
            default:
                if (HIT_NOBODY(t)) {
                    if (t->unk116 == 1) {
                        func_00191820(v, (f32 *)&t->unk140[0x20], t->vel);
                        func_003405D0(2.0f, v, v);
                        func_00191820(v, v, (f32 *)&t->unk140[0x20]);
                        func_00340560(v, v, t->vel);
                        t->vel[0] = D_00239CF0 * v[0];
                        t->vel[2] = D_00239CF0 * v[2];
                    } else {
                        t->act[0]++;
                    }
                } else {
                    t->vel[0] *= D_00239D54;
                    t->vel[2] *= D_00239D54;
                }
                break;
            }
            t->unk116 = 0;
        }
        t->vel[1] -= (D_00306590.unkC != 0) ? 2.0f : 1.0f;
        func_003404F0(t->pos, t->pos, t->vel);
        *(Vec3 *)o->pos = *(Vec3 *)t->pos;
        o->rot[0] += ((s16 *)t->unk98)[0];
        o->rot[1] += ((s16 *)t->unk98)[1];
        o->rot[2] += ((s16 *)t->unk98)[2];
        break;
    case 2:
        if (o != NULL) {
            o->flags |= 0x40000000;
        }
    default:
        t->unk115 |= 1;
        t->unk12 = 1;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern void *D_003967EC[][15];
extern u8 D_006D55F1[];
extern u8 D_006D55F2[];

void func_005539F0(Shot *t) {
    u8 frame[0x70];
    f32 *temp_a0_3;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f1;
    s32 temp_s0;
    s32 var_a1;
    s32 temp_a0_2;
    u8 *temp_v1_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    u8 *temp_s2;

    temp_s2 = *D_003967EC[t->item];
    if (temp_s2 != NULL) {
        if (FIELD(temp_s2, s32, 0x23C) & 0x20000) {
            goto block_3;
        }
    } else {
block_3:
        t->act[0] = 0xFF;
    }
    temp_a0 = t->act[0];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                goto block_57;
            }
            t->act[0] = temp_a0 + 1;
            t->visible = 0;
            t->unkC = 0x3C;
            t->vel[0] = FIELD(temp_s2, f32, 0x20C);
            t->vel[1] = FIELD(temp_s2, f32, 0x210);
            t->vel[2] = FIELD(temp_s2, f32, 0x214);
            FIELD(t, s16, 0x98) = (s16) FIELD(temp_s2, s16, 0x224);
            FIELD(t, s16, 0x9A) = (s16) FIELD(temp_s2, s16, 0x226);
            FIELD(t, s16, 0x9C) = (s16) FIELD(temp_s2, s16, 0x228);
            FIELD(t, s16, 0x9E) = (s16) FIELD(temp_s2, s16, 0x22A);
            FIELD(temp_s2, s16, 0x21E) = (s16) (FIELD(temp_s2, s16, 0x21E) + t->rot[1]);
            goto block_9;
        }
block_9:
        t->unkC -= (s16)((1 << D_00306590.unkC));
        if (t->unkC < 0) {
            t->act[0] += 1;
        } else {
            temp_a1 = t->unk116;
            if (temp_a1 != 0) {
                temp_a0_2 = FIELD(temp_s2, u16, 0x36);
                if ((temp_a0_2 != 0x9B) && (temp_a0_2 != 0x9E) && (temp_a0_2 != 0x9D) && (temp_a0_2 != 0x9F) && (temp_a0_2 != 0x9C)) {
                    if (temp_a0_2 != 0x72) {
                        if ((t->unk117[0] == 0xFF) && (t->unk117[1] == 0xFF) && (t->unk117[2] == 0xFF) && (t->unk117[3] == 0xFF)) {
                            if ((temp_a1 & 0xFF) == 1) {
                                func_00191820((f32 *)(frame + 0x50), (f32 *) &t->unk140[0x20], t->vel);
                                func_003405D0(2.0f, (f32 *)(frame + 0x50), (const f32 *)(frame + 0x50));
                                func_00191820((f32 *)(frame + 0x50), (const f32 *)(frame + 0x50), (f32 *) &t->unk140[0x20]);
                                func_00340560((f32 *)(frame + 0x50), (const f32 *)(frame + 0x50), t->vel);
                                t->vel[0] = D_00239CF0 * FIELD(frame, f32, 0x50);
                                var_f0 = D_00239CF0 * FIELD(frame, s32, 0x58);
                                goto block_43;
                            }
                            t->act[0] += 1;
                        } else {
                            t->vel[0] *= D_00239D54;
                            var_f0 = t->vel[2] * D_00239D54;
block_43:
                            t->vel[2] = var_f0;
                        }
                    } else {
                        FIELD((frame + 0x60), f32, 0) = t->pos[0];
                        FIELD((frame + 0x60), f32, 4) = (f32) t->pos[1];
                        FIELD((frame + 0x60), f32, 8) = (f32) t->pos[2];
                        FIELD(frame, f32, 0x64) = 3.0f + func_005E5B40((const f32 *)(frame + 0x60), (frame + 0x6F), 0xFF);
                        if (FIELD(frame, u8, 0x6F) != 0xFF) {
                            func_00552080(t->owner, 0, 0x14U, 0x6AU, NULL, (const f32 *)(frame + 0x60), 2);
                            func_00680410((Thing *) t->owner, (f32 *)(frame + 0x60));
                        }
                        goto block_21;
                    }
                } else {
block_21:
                    var_a1 = 0;
loop_33:
                    if (var_a1 < 6) {
                        temp_s0 = var_a1 * 3;
                        if (FIELD(temp_s2, u16, 0x36) == *D_006D55F0[var_a1]) {
                            if ((t->unk117[0] == 0xFF) && (t->unk117[1] == 0xFF) && (t->unk117[2] == 0xFF) && (t->unk117[3] == 0xFF) && ((temp_v1 = t->unk116, (temp_v1 == 1)) || (temp_v1 == 2))) {
                                func_001B8C60((u8 *) t, FIELD((D_006D55F2 + temp_s0), u8, 0));
                            }
                            temp_v1_2 = D_006D55F1 + temp_s0;
                            if (*temp_v1_2 != 0) {
                                t->unk115 &= 0xFE;
                                func_005A9960((Thing *) t, (s32) *temp_v1_2, 0U);
                            }
                        } else {
                            var_a1 += 1;
                            goto loop_33;
                        }
                    }
                    t->act[0] += 1;
                }
                t->unk116 = 0;
            }
        }
        temp_f0 = func_005E5B40(t->pos, (frame + 0x6F), 0xFF);
        if ((t->vel[1] < 0.0f) && (FIELD(frame, u8, 0x6F) != 0xFF) && (t->pos[1] < temp_f0) && (temp_s2 != NULL)) {
            FIELD(temp_s2, s32, 0x23C) = (s32) (FIELD(temp_s2, s32, 0x23C) | 0x40000000);
        }
        if (D_00306590.unkC != 0) {
            var_f1 = 2.0f;
        } else {
            var_f1 = 1.0f;
        }
        temp_a0_3 = t->pos;
        t->vel[1] -= var_f1;
        func_003404F0((f32 *)temp_a0_3, (const f32 *)temp_a0_3, (const f32 *)((Vec3 *) t->vel));
        FIELD(temp_s2, f32, 0x200) = (f32) t->pos[0];
        FIELD(temp_s2, f32, 0x204) = (f32) t->pos[1];
        FIELD(temp_s2, f32, 0x208) = (f32) t->pos[2];
        FIELD(temp_s2, s16, 0x21C) = (s16) (FIELD(temp_s2, s16, 0x21C) + FIELD(t, s16, 0x98));
        FIELD(temp_s2, s16, 0x21E) = (s16) (FIELD(temp_s2, s16, 0x21E) + FIELD(t, s16, 0x9A));
        FIELD(temp_s2, s16, 0x220) = (s16) (FIELD(temp_s2, s16, 0x220) + FIELD(t, s16, 0x9C));
        return;
    }
    if (temp_s2 != NULL) {
        FIELD(temp_s2, s32, 0x23C) = (s32) (FIELD(temp_s2, s32, 0x23C) | 0x40000000);
    }
block_57:
    t->unk115 |= 1;
    t->unk12 = 1;
}
#endif
#endif

/* Kind 0xF: flies straight on till it hits something; what it was says what comes then. */
void func_00553FD0(Shot *t);
#ifdef NON_MATCHING   /* first draft */
void func_00553FD0(Shot *t) {
    f32 v[3];
    u8 i;

    v[0] = v[1] = v[2] = 0.0f;
    switch (t->act[0]) {
    case 0:
        *(f32 *)&t->unkD8[0xF0 - 0xD8] = 50.0f;
        *(Vec3 *)t->unk44 = *(Vec3 *)t->pos;
        t->act[0]++;
        t->unkC = 0x3C;
        func_005AE5E0(t);
        break;
    case 1:
        *(Vec3 *)t->unk44 = *(Vec3 *)t->pos;
        v[2] = *(f32 *)&t->unkD8[0xF0 - 0xD8];
        func_00191410(v, (f32 *)&t->mtx);
        vec_add(t->pos, v);
        if (--t->unkC <= 0) {
            t->act[0] = 3;
            t->unk115 |= 1;
            break;
        }
        if (t->unk116 == 0) {
            break;
        }
        for (i = 0; i < 6; i++) {
            if (t->weapon == D_006D5610[i][0]) {
                if (HIT_NOBODY(t) && t->unk174[0x14] == 0 && (t->unk116 == 1 || t->unk116 == 2)) {
                    func_001B8C60((u8 *)t, D_006D5610[i][2]);
                }
                i = D_006D5610[i][1];
                break;
            }
        }
        if (i >= 0x64) {
            t->act[0] = 2;
            t->unk115 &= 0xFE;
            func_005A9960(t, i, 0);
            if (i == 0x6B) {
                func_00680260(t->pos);
            }
        } else {
            t->act[0] = 3;
            t->unk115 |= 1;
        }
        break;
    case 2:
        t->act[0] = 3;
        t->unk115 |= 1;
        break;
    case 3:
    default:
        func_00552BA0(t);
        break;
    }
}
#endif

f32 func_005607B0(void *k, s32 frame, s32 n);
extern u8 D_0023A7FB[];         /* per flame (from 1): the frames it starts after */
extern u8 D_0023A800[];         /* curves of the smoke's height and drift */
extern u8 D_006D5A20[];
extern u8 D_006D5A30[];
extern u8 D_006D5A50[];
extern u8 D_006D5A60[];
extern u8 D_006D5A80[];
extern f32 D_00239D44;
extern f32 D_00239D80;
extern f32 D_00239CE4;
extern f32 D_00239DB4;
extern f32 D_00239DB8;
extern f32 D_006D5890[][3];
extern f32 D_006D5638[3];
extern f32 D_006D5648[3];

/* A picture that burns: its texture is a sheet it goes through (0x228, 0x22C: where; 0x220, 0x224: how much). */
typedef struct {
    s16 col;            /* 0x00 */
    s16 row;            /* 0x02 */
    s16 unk4;
    s16 t1;             /* 0x06 */
    s16 t2;             /* 0x08 */
    s16 wait;           /* 0x0A */
    u8 unkC[4];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 first;          /* 0x12 */
    s16 each;           /* 0x14 */
} FlameWork;            /* 0x16 (at the effect's 0xF0) */

#define UV(p, o) (*(f32 *)((u8 *)(p) + (o)))

/* Through the sheet, a picture every `each` frames. */
void func_0055E310(Obj250L *p, FlameWork *w) {
    if (w->first != 0) {
        w->first--;
        return;
    }
    if (w->wait <= 0) {
        w->wait = w->each;
        if (++w->col >= w->cols) {
            UV(p, 0x228) = 0.0f;
            w->col = 0;
            if (++w->row >= w->rows) {
                UV(p, 0x22C) = 0.0f;
                w->row = 0;
            } else {
                UV(p, 0x22C) += 1.0f / (f32)w->rows;
            }
        } else {
            UV(p, 0x228) += 1.0f / (f32)w->cols;
        }
    }
    w->wait--;
}

void func_0055DA30(Obj250L *p, FlameWork *w) {
    p->flags = 0x2C083;
    p->unkB4[2] = 1.0f;
    p->unkB4[1] = 1.0f;
    p->unkB4[0] = 1.0f;
    p->colour[2] = 1.0f;
    p->colour[1] = 1.0f;
    p->colour[0] = 1.0f;
    p->colour[3] = 0.0f;
    p->unkC = 0;
    p->unk1 = 1;
    UV(p, 0x224) = 1.0f;
    UV(p, 0x220) = 1.0f;
    p->unk8[0]++;
    p->mtx = (Mat44 *)D_00306590.unk68 + p->unk30;
    memset(w, 0, 0x16);
}

/* The big flame a shot of kind 0x64 carries along. */
void func_0055D880(Obj250L *p) {
    Shot *from = p->target;

    if (from == NULL) {
        p->unk8[0] = 3;
    }
    switch (p->unk8[0]) {
    case 0:
        p->flags = 0x2C2C3;
        *(Vec3 *)&p->pos = *(Vec3 *)from->pos;
        p->unkB4[2] = 1.0f;
        p->unkB4[1] = 1.0f;
        p->unkB4[0] = 1.0f;
        p->colour[2] = 1.0f;
        p->colour[1] = 1.0f;
        p->colour[0] = 1.0f;
        p->colour[3] = 0.75f;
        p->unk1 = 1;
        p->unk8[0]++;
        p->acc[0] = 0.5f;
        p->acc[1] = 0.25f;
        p->unkE = 0;
        p->unkC = 0;
        p->unk10 = 2;
        p->unk12 = 0x16;
        UV(p, 0x21C) = 0.0f;
        UV(p, 0x218) = 0.0f;
        UV(p, 0x220) = 1.0f;
        UV(p, 0x224) = 1.0f;
    case 1:
        if (p->unk12 != 0) {
            p->unk12--;
            break;
        }
        if (p->unk10 <= 0) {
            p->unk10 = 2;
            if (++p->unkC >= 2) {
                UV(p, 0x228) = 0.0f;
                p->unkC = 0;
                if (++p->unkE >= 4) {
                    UV(p, 0x22C) = 0.0f;
                    p->unkE = 0;
                } else {
                    UV(p, 0x22C) += p->acc[1];
                }
            } else {
                UV(p, 0x228) += p->acc[0];
            }
        }
        p->unk10--;
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

#define FLAME_OVER(p)       \
    case 2:                 \
        (p)->unk8[0]++;     \
        (p)->unk1 = 0;      \
        break;              \
    case 3:                 \
    default:                \
        func_00620530(p);   \
        break;

#define FLAME_CURVES(p, w, k1, n1, end1, k2)                                    \
    UV(p, 0x21C) = func_005607B0(k1, (w)->t1, n1) / 100.0f;                     \
    if (++(w)->t1 >= end1) {                                                    \
        (w)->t1 = 0;                                                            \
    }                                                                           \
    UV(p, 0x230) = D_00239D44 * (func_005607B0(k2, (w)->t2, 5) / 100.0f);       \
    if (++(w)->t2 >= 0xB5) {                                                    \
        (w)->t2 = 0;                                                            \
    }

/* The street's flames (1-4), one after another: 200 frames each till it starts, a second to its full light. */
void func_0055DAB0(Obj250L *p, FlameWork *w);
#ifdef NON_MATCHING   /* first draft */
void func_0055DAB0(Obj250L *p, FlameWork *w) {
    switch (p->unk8[0]) {
    case 0:
        func_0055DA30(p, w);
        p->flags |= 0x240;
        p->unkE = p->unk4 * 200;
        w->cols = 2;
        w->rows = 4;
        w->each = 2;
        w->first = D_0023A7FB[p->unk4];
    case 1:
        if (p->unkC <= p->unkE - 1) {
            p->colour[3] = 0.0f;
        } else if (p->unkC <= p->unkE + 0x3C) {
            p->colour[3] = 256.0f * (f32)(p->unkC - p->unkE) / 60.0f / 256.0f;
        } else {
            p->colour[3] = 1.0f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        func_0055E310(p, w);
        break;
    FLAME_OVER(p)
    }
}
#endif

/* Their glow (5), */
void func_0055DC20(Obj250L *p, FlameWork *w);
#ifdef NON_MATCHING   /* first draft */
void func_0055DC20(Obj250L *p, FlameWork *w) {
    switch (p->unk8[0]) {
    case 0:
        func_0055DA30(p, w);
        p->flags |= 0x240;
        p->unkE = 600;
    case 1:
        if (p->unkC <= p->unkE - 1) {
            p->colour[3] = 75.0f * ((f32)p->unkC / (f32)(p->unkE - 1)) / 256.0f;
        } else if (p->unkC <= p->unkE + 200) {
            p->colour[3] = (75.0f + 53.0f * ((f32)(p->unkC - p->unkE) / 200.0f)) / 256.0f;
        } else {
            p->colour[3] = 0.5f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        FLAME_CURVES(p, w, D_006D5A20, 4, 0x37, D_006D5A30)
        break;
    FLAME_OVER(p)
    }
}
#endif

/* the smoke (6), which rises, */
void func_0055DE30(Obj250L *p, FlameWork *w);
#ifdef NON_MATCHING   /* first draft */
void func_0055DE30(Obj250L *p, FlameWork *w) {
    switch (p->unk8[0]) {
    case 0:
        func_0055DA30(p, w);
        p->flags |= 0x240;
        p->unkE = 300;
    case 1:
        if (p->unkC <= p->unkE - 1) {
            p->colour[3] = (32.0f + 32.0f * ((f32)p->unkC / (f32)(p->unkE - 1))) / 256.0f;
        } else if (p->unkC <= p->unkE * 2) {
            p->colour[3] = (64.0f + 191.0f * ((f32)(p->unkC - p->unkE) / (f32)p->unkE)) / 256.0f;
        } else {
            p->colour[3] = 1.0f;
        }
        if (p->unkC <= p->unkE / 3) {
            p->unkB4[1] = D_00239D80 + D_00239CF0 * ((f32)p->unkC / ((f32)p->unkE / 3.0f));
        } else {
            p->unkB4[1] = 1.0f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        FLAME_CURVES(p, w, D_006D5A50, 4, 0x37, D_006D5A60)
        break;
    FLAME_OVER(p)
    }
}
#endif

/* and more of it behind (7). */
void func_0055E0B0(Obj250L *p, FlameWork *w);
#ifdef NON_MATCHING   /* first draft */
void func_0055E0B0(Obj250L *p, FlameWork *w) {
    switch (p->unk8[0]) {
    case 0:
        func_0055DA30(p, w);
        p->flags |= 0x240;
        p->unkE = 400;
    case 1:
        if (p->unkC <= p->unkE - 1) {
            p->colour[3] = 64.0f * ((f32)p->unkC / (f32)(p->unkE - 1)) / 256.0f;
        } else if (p->unkC <= p->unkE * 2) {
            p->colour[3] = (64.0f + 191.0f * ((f32)(p->unkC - p->unkE) / (f32)p->unkE)) / 256.0f;
        } else {
            p->colour[3] = 1.0f;
        }
        if (p->unkC <= p->unkE) {
            p->unkB4[1] = D_00239CE4 + 1.5f * ((f32)p->unkC / (f32)p->unkE);
        } else {
            p->unkB4[1] = 1.5f;
        }
        if (p->unkC < 0x4B1) {
            p->unkC++;
        }
        FLAME_CURVES(p, w, D_0023A800, 2, 0x28, D_006D5A80)
        break;
    FLAME_OVER(p)
    }
}
#endif

/* The work of one of them, by its number. */
void func_0055D7E0(Obj250L *p);
#ifdef NON_MATCHING   /* first draft */
void func_0055D7E0(Obj250L *p) {
    FlameWork *w = (FlameWork *)&p->unkF0;

    switch (p->unk4) {
    case 0:
        func_0055D880(p);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        func_0055DAB0(p, w);
        break;
    case 5:
        func_0055DC20(p, w);
        break;
    case 6:
        func_0055DE30(p, w);
        break;
    case 7:
        func_0055E0B0(p, w);
        break;
    default:
        func_00620530(p);
        break;
    }
}
#endif

/* A new one, for t. */
Obj250L *func_0055D750(Shot *t, s8 n) {
    Obj250L *p = func_00620280(NULL, 1, 0);

    if (p == NULL) {
        return NULL;
    }
    p->unk0 = 1;
    p->unk4 = n;
    p->unk30 = n;
    p->unk1FC[2] = 1;
    p->target = t;
    p->update = func_0055D7E0;
    p->draw = D_00341EB0;
    p->unk1F4 = D_0036397C;
    return p;
}

/* Kind 0x64: a flame that moves along the ground. */
void func_005544E0(Shot *t);
#ifdef NON_MATCHING   /* first draft */
void func_005544E0(Shot *t) {
    f32 step[3];
    f32 up[3];
    u8 kind;
    Obj250L *p = t->unk24;

    *(Vec3 *)step = *(Vec3 *)D_006D5638;
    *(Vec3 *)up = *(Vec3 *)D_006D5648;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 0;
        p = func_0055D750(t, 0);
        if (p == NULL) {
            func_00552BA0(t);
            break;
        }
        t->unk24 = p;
        t->unkC = 0x4B0;
        break;
    case 1:
        func_003404F0(t->pos, t->pos, step);
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        t->pos[1] = t->floor;
        func_003404F0(&p->pos.x, t->pos, up);
        if (--t->unkC < 0) {
            t->act[0]++;
        }
        break;
    }
}
#endif

extern s16 D_0023BDC0;          /* the free effects */

/* The street after the tanker (scenario 1, room 0x14): flames 1-4, their glow and the smoke. */
void func_0055D6D0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0055D6D0(void) {
    s32 i;

    if (D_00306590.unk1A != 1 || D_00306590.unk1C != 0x14 || D_0023BDC0 < 8) {
        return;
    }
    for (i = 1; i < 8; i++) {
        if (func_0055D750(NULL, i) == NULL) {
            break;
        }
    }
}
#endif

/* Something that passes by, again and again (room 0x17). */
void func_005586E0(Obj250L *p) {
    switch (p->unk8[0]) {
    case 0:
        p->flags = 0x2C003;
        *(Vec3 *)&p->pos = *(Vec3 *)D_006D5890[p->unk4];
        p->vel[2] = D_00239DB4;
        p->unkB4[2] = 1.0f;
        p->unkB4[1] = 1.0f;
        p->unkB4[0] = 1.0f;
        p->unkC = 0x96;
        p->unk1 = 1;
        p->unk8[0]++;
    case 1:
        p->pos.z += p->vel[2];
        if (--p->unkC <= 0) {
            p->unkC = 0x96;
            if (p->pos.z <= 0.0f) {
                p->pos.z = D_00239DB8;
            }
        }
        break;
    case 2:
        p->unk8[0]++;
        p->unk1 = 0;
        break;
    case 3:
    default:
        func_00620530(p);
        break;
    }
}

void func_00558620(void);
#ifdef NON_MATCHING   /* first draft */
void func_00558620(void) {
    s8 i;
    Obj250L *p;

    if (D_00306590.unk1A != 1 || D_00306590.unk1C != 0x17 || D_0023BDC0 < 8) {
        return;
    }
    for (i = 0; i < 8; i++) {
        p = func_00620280(NULL, 1, 0);
        if (p == NULL) {
            break;
        }
        p->unk0 = 1;
        p->unk4 = i;
        p->unk30 = i;
        p->unk1FC[2] = 0;   /* (the original's: the script's number for this) */
        p->update = func_005586E0;
        p->draw = D_00341EB0;
        p->unk1F4 = D_0036397C;
    }
}
#endif

#include "common.h"
#ifdef VERSION_F2
#include "room.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "job.h"
#include "model.h"
#include "motion.h"
#include "vu0.h"
#include "vecinl.h"
#include "actions.h"

/* GAME.BIN: what the characters' actions start or ask besides their motions: doors swinging or
   shaking, items shown in the hand, walls to lean on, the jobs that wait for an action. */

/* (0x23) Its own motions are twice as fast when unkB40 is set. */
f32 func_0064A3C0(DrawObjFull *o) {
    if (o->unkB40 == 0) {
        return 1.0f;
    }
    return 0.5f;
}

f32 func_0064A3F0(DrawObjFull *o) {
    if (o->unkB40 == 0) {
        return 1.0f;
    }
    return 2.0f;
}

/* The screen fades from alpha a, over n frames (unkCE8 its colour, unkCEC its step). */
void func_00633CB0(DrawObjFull *o, u8 a, s32 n) {
    o->unkBA4 |= 0x4000;
    o->unkCE8 = (a << 24) | 0xFFFFFF;
    o->unkCF0 = n;
    o->unkCEC = ((u32)(0xFF - a) / (u32)o->unkCF0) << 24;
}

s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* Starts motion m of set on every layer it has, keeping its id (0x1F2, per layer). */
void func_0055BBD0(DrawObjFull *o, f32 a, void *set, s32 m, f32 b) {
    u32 i;

    for (i = 0; i < ((u8 *)set)[1]; i++) {
        func_0055B6D0(o, set, m, i, a, b);
        FIELD((u8 *)o + i * 0x20, s16, 0x1F2) = m;
    }
}

extern f32 D_0070E4C0[];

/* Keeps player o's height. */
void func_005B93A0(DrawObjFull *o) {
    if (o->kind < 4) {
        D_0070E4C0[o->kind] = o->unk38[1];
    }
}

extern ItemSlot D_003967D0[];
extern DrawObjFull D_00476DD0[];

/* Item i's thing drawn or not (bit 31 of its 0x23C): how 0 not. */
void func_00585300(u8 i, s8 how) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active != 0) {
        if (e->obj != NULL) {
            if (how == 0) {
                FIELD(e->obj, s32, 0x23C) |= 0x80000000;
            } else {
                FIELD(e->obj, s32, 0x23C) &= 0x7FFFFFFF;
            }
        }
    }
}

DrawObjFull *func_00651300(s32 i);
void func_005614B0(ItemSlot *e);

/* Item i shows in its owner's hand: a thing for it, at chest height. */
void func_005837B0(u8 i) {
    ItemSlot *e = &D_003967D0[i];
    DrawObjFull *o;

    if (e->active == 0) {
        return;
    }
    if ((u16)e->owner == 0) {
        return;
    }
    if ((u16)e->owner < 5) {
        o = &D_00476DD0[(u16)e->owner - 1];
    } else {
        o = func_00651300((u16)e->owner - 5);
    }
    if (o != NULL) {
        *(Vec3 *)e->pos = *(Vec3 *)o->unk38;
        e->pos[1] += 90.0f;
    }
    e->unk2C = 9;
    func_005614B0(e);
}

/* A task of the pool (func_00543800) that goes with a character (who). */
typedef struct {
    u8 unk0[4];
    u8 how;             /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: the door's room model */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in its curve */
    s16 sound;          /* 0x10: in its sounds (-1: all played) */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *who;   /* 0x28 */
    u8 unk2C[4];
    Mat44 mat;          /* 0x30: the door's */
    Vec3 pos;           /* 0x70 */
    u8 unk7C[4];
    u8 item;            /* 0x80 */
} ActTask;

void *func_00543800(void *owner, void *fn);
s32 func_005436F0(void *p);
void func_005A79E0(u8 k, Mat44 *m);
void func_00683D90(ActTask *t);
void func_006841A0(ActTask *t);

/* The door o stands at (room model) swings as in how (func_00683D90). */
void func_00540270(DrawObjFull *o, u8 model, u8 how) {
    ActTask *t;

    if (o->type == 0) {
        if ((t = func_00543800(NULL, func_00683D90)) != NULL) {
            func_005A79E0(model, &t->mat);
            t->model = model;
            t->how = how;
            t->who = o;
        }
    }
}

/* ... slides (func_006841A0). */
void func_005402F0(DrawObjFull *o, u8 model, u8 how) {
    ActTask *t;

    if (o->type == 0) {
        if ((t = func_00543800(NULL, func_006841A0)) != NULL) {
            func_005A79E0(model, &t->mat);
            t->model = model;
            t->how = how;
            t->who = o;
        }
    }
}

/* A curve: values by frame (-1 ends it). */
typedef struct {
    f32 v;
    s32 frame;
} CurveKey;

typedef struct {
    s32 sound;
    s32 frame;          /* (-1 ends them) */
} CurveSound;

extern Mat44 D_00474DC0[];      /* the room models' matrices, as the room has them */
extern Mat44 D_00470BB0[];      /* the same, as drawn */
extern Mat44 *D_00472D10[];     /* where a model is drawn from (func_005A79E0) */
extern u8 D_00472F10[];         /* per room model, the kind of door it is */
extern CurveKey *D_006EED60[];  /* by how * 2 + who's unkB99: its angle */
extern CurveSound **D_006EEE98[];   /* per kind of door: the same, its sounds */
extern CurveKey *D_0023AF80[];  /* how far it slides */
extern CurveSound **D_006EF060[];
u32 func_001918C0(f32 rad);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void func_0018F7C0(f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_001B6FD0(f32 *pos, s32 sound);
void func_005A7A60(u8 k);

/* A door swinging: turned about its hinge along a curve, with its sounds; how 1 stays until the one
   who opened it lets it go. */
#ifdef NON_MATCHING   /* registers */
void func_00683D90(ActTask *t) {
    DrawObjFull *o = t->who;
    CurveSound **snds;
    CurveSound *s;
    CurveKey *k;
    Mat44 m;
    s32 n;
    s32 i;

    if (t->how == 1 && (o->unkBA0 & GAME(0x20000, 0x4000000))) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->frame = 0;
        t->key = 0;
        t->sound = 0;
        t->step++;
        t->mat = D_00474DC0[t->model];
    case 1:
        snds = D_006EEE98[D_00472F10[t->model]];
        n = (D_00306590.unkC == 0) ? 1 : 2;
        for (i = 0; i < n; i++) {
            k = &D_006EED60[(u8)o->unkB99 + t->how * 2][t->key];
            func_00340310(0, func_001918C0((k[1].v - k[0].v) * (t->frame - k[0].frame)
                                           / (k[1].frame - k[0].frame) + k[0].v) & 0xFFFF, 0, &m);
            func_0018F7C0(t->mat.m[0]);
            func_00190D50(t->mat.m[0], m.m[0], D_00474DC0[t->model].m[0]);
            t->mat.m[3][0] = D_00474DC0[t->model].m[3][0];
            t->mat.m[3][1] = D_00474DC0[t->model].m[3][1];
            t->mat.m[3][2] = D_00474DC0[t->model].m[3][2];
            t->mat.m[3][3] = D_00474DC0[t->model].m[3][3];
            t->frame++;
            s = snds[(u8)o->unkB99 + t->how * 2];
            if (s != NULL && t->sound != -1) {
                s += t->sound;
                if (s[0].frame < t->frame) {
                    func_001B6FD0(t->mat.m[3], s[0].sound);
                    t->sound = (s[1].frame == -1) ? -1 : t->sound + 1;
                }
            }
            if (k[1].frame < t->frame) {
                t->key++;
                if (k[2].frame == -1) {
                    if (t->how == 1) {
                        t->step = 3;
                        return;
                    }
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->how == 0 || t->how == 6) {
            D_00470BB0[t->model] = t->mat;
        }
        if (D_00472D10[t->model] == &t->mat) {
            func_005A7A60(t->model);
        }
        func_005436F0(t);
        break;
    case 3:
        if (D_00472D10[t->model] != &t->mat) {
            func_005436F0(t);
        }
        break;
    }
}
#endif

/* A door sliding: moved along its own z by a curve, with its sounds. */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_006841A0(ActTask *t) {
    DrawObjFull *o = t->who;
    CurveSound **snds;
    CurveSound *s;
    CurveKey *k;
    Vec3 d;
    Vec3 v;
    s32 n;
    s32 i;

    switch (t->step) {
    case 0:
        t->frame = 0;
        t->key = 0;
        t->sound = 0;
        t->step++;
        t->mat = D_00474DC0[t->model];
    case 1:
        snds = D_006EF060[D_00472F10[t->model]];
        n = (D_00306590.unkC == 0) ? 1 : 2;
        for (i = 0; i < n; i++) {
            k = &D_0023AF80[(u8)o->unkB99 + t->how * 2][t->key];
            t->mat = D_00474DC0[t->model];
            d.x = 0.0f;
            d.y = 0.0f;
            d.z = (k[1].v - k[0].v) * (t->frame - k[0].frame) / (k[1].frame - k[0].frame) + k[0].v;
            func_001913A0((f32 *)&v, (f32 *)&d, t->mat.m[0]);
            t->mat.m[3][0] += v.x;
            t->mat.m[3][2] += v.z;
            s = snds[(u8)o->unkB99 + t->how * 2];
            if (s != NULL && t->sound != -1) {
                s += t->sound;
                if (s[0].frame < t->frame) {
                    func_001B6FD0(t->mat.m[3], s[0].sound);
                    t->sound = (s[1].frame == -1) ? -1 : t->sound + 1;
                }
            }
            t->frame++;
            if (k[1].frame < t->frame) {
                t->key++;
                if (k[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->how == 0) {
            D_00470BB0[t->model] = t->mat;
        }
        func_005A7A60(t->model);
        func_005436F0(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00249F60[];
extern u8 F2_D_00476DD0[];

void func_006841A0(ActTask *t) {
    u8 frame[0xC0];
    Vec3 v;
    CurveKey *temp_s3;
    Mat44 *var_a1_3;
    f32 temp_f2;
    f32 temp_v0_2;
    s16 temp_a0_2;
    s16 var_v1;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_s5;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_s0;
    u8 temp_a0;
    u8 *temp_s2;
    u8 *temp_s6;
    u8 *var_a1_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;

    u8 *var_a3;

    temp_s6 = FIELD(t, u8 *, 0x28);
    temp_a0 = FIELD(t, u8, 8);
    switch (temp_a0) {
    case 0:
        FIELD(t, s16, 0xC) = 0;
        var_a2 = (u8 *)(u8 *)t + 0x30;
        FIELD(t, s16, 0xE) = 0;
        var_a1 = 8;
        FIELD(t, s16, 0x10) = 0;
        FIELD(t, u8, 8) = (u8)(FIELD(t, u8, 8) + 1);
        var_a3 = (u8 *)((FIELD(t, u8, 6) << 6) + (s32)&D_00470090 + 0x5540);
        do {
            var_a1 -= 1;
            temp_v1 = FIELD(var_a3, s32, 4);
            FIELD(var_a2, s32, 0) = (s32)FIELD(var_a3, s32, 0);
            var_a3 = (u8 *)((u8 *)var_a3 + 8);
            FIELD(var_a2, s32, 4) = temp_v1;
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
        } while (var_a1 > 0);
    case 1:
        var_s0 = 0;
        temp_s7 = F2_D_00249F60[(F2_D_00476DD0 + 0x890)[FIELD(t, u8, 6)]];
        temp_s5 = (D_00306590.unkC == 0) ? 1 : 2;
loop_20:
        if (var_s0 >= temp_s5) {
            return;
        }
        var_a1_2 = (u8 *)(u8 *)t + 0x30;
        var_a0 = 8;
        temp_s3 = &D_0023AF80[FIELD(temp_s6, u8, 0xBB1) + (FIELD(t, u8, 4) * 2)][FIELD(t, s16, 0xE)];
        var_a2_2 = (u8 *)&D_00470090 + (FIELD(t, u8, 6) << 6) + 0x5540;
        temp_a3 = temp_s3->frame;
        temp_f2 = temp_s3->v;
        do {
            var_a0 -= 1;
            temp_v0 = FIELD(var_a2_2, s32, 4);
            FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            FIELD(var_a1_2, s32, 4) = temp_v0;
            var_a1_2 = (u8 *)((u8 *)var_a1_2 + 8);
        } while (var_a0 > 0);
        FIELD(frame, s32, 0xA4) = 0;
        FIELD(frame, f32, 0xA0) = 0.0f;
        FIELD(frame, f32, 0xA8) = (((FIELD(temp_s3, f32, 8) - temp_f2) * (f32)(FIELD(t, s16, 0xC) - temp_a3)) / (f32)(FIELD(temp_s3, s32, 0xC) - temp_a3)) + temp_f2;
        func_001913A0(&v.x, (const f32 *)(frame + 0xA0), (const f32 *)((u8 *)(u8 *)t + 0x30));
        FIELD(t, f32, 0x60) += v.x;
        FIELD(t, f32, 0x68) += v.z;
        temp_a1 = FIELD((temp_s7 + ((FIELD(temp_s6, u8, 0xBB1) + (FIELD(t, u8, 4) * 2)) * 4)), s32, 0);
        if (temp_a1 != 0) {
            temp_a0_2 = FIELD(t, s16, 0x10);
            if (temp_a0_2 != -1) {
                temp_s2 = (u8 *)(temp_a1 + (temp_a0_2 * 8));
                if (FIELD(temp_s2, s32, 4) < FIELD(t, s16, 0xC)) {
                    func_001B6FD0((f32 *)((u8 *)(u8 *)t + 0x60), FIELD(temp_s2, s32, 0));
                    var_v1 = -1;
                    if (FIELD(temp_s2, s32, 0xC) == -1) {
                    } else {
                        var_v1 = FIELD(t, s16, 0x10) + 1;
                    }
                    FIELD(t, s16, 0x10) = var_v1;
                }
            }
        }
        FIELD(t, s16, 0xC) += 1;
        if (FIELD(temp_s3, s32, 0xC) < FIELD(t, s16, 0xC)) {
            FIELD(t, s16, 0xE) += 1;
            if (FIELD(temp_s3, s32, 0x14) == -1) {
                FIELD(t, u8, 8) = (u8)(FIELD(t, u8, 8) + 1);
                return;
            }
        }
        var_s0 += 1;
        goto loop_20;
    case 2:
        if (FIELD(t, u8, 4) == 0) {
            var_a2_3 = (u8 *)(u8 *)t + 0x30;
            var_a0_2 = 8;
            var_a1_3 = &D_00470090.partMtx[FIELD(t, u8, 6)];
            do {
                var_a0_2 -= 1;
                temp_v0_2 = FIELD(var_a2_3, f32, 4);
                var_a1_3->m[0][0] = FIELD(var_a2_3, f32, 0);
                var_a2_3 = (u8 *)((u8 *)var_a2_3 + 8);
                var_a1_3->m[0][1] = temp_v0_2;
                var_a1_3 = (Mat44 *)((u8 *)var_a1_3 + 8);
            } while (var_a0_2 > 0);
        }
        func_005A7A60(FIELD(t, u8, 6));
        func_005436F0(t);
        break;
    }
}
#endif
#endif

extern Vec3 D_006D79C0;         /* where it shines, from the hand */
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_005AD2D0(f32 *pos, s16 *wait);

/* (0x24) The item held out glints every now and then, while the motion is at its hold. */
void func_005A8830(ActTask *t) {
    DrawObjFull *o = t->who;
    Vec3 v;
    Mat44 m;
    Mat44 **bones;

    if (o->act[0] != 1 || (o->act[1] != 0x24 && o->act[1] != 0x40) || FIELD(o, u16, 0x212) != 0xD0) {
        t->step = 0xFF;
    }
    switch (t->step) {
    case 0:
        t->step++;
        t->frame = 0;
    case 1:
        if (--t->frame < 0) {
            bones = (Mat44 **)((u8 *)o->model + 0x820);
            v = D_006D79C0;
            m = *bones[0xF];
            func_0018FAB0(&t->pos.x, bones[0xF]);
            func_001913A0((f32 *)&v, (f32 *)&v, m.m[0]);
            func_003404F0(&t->pos, &t->pos, &v);
            t->step++;
            t->frame = 0;
            func_005AD2D0(&t->pos.x, &t->key);
        }
        break;
    case 2:
        t->frame++;
        if (t->frame >= 4) {
            t->frame = t->key & 0xFFF;
            t->step = 1;
        }
        break;
    default:
        func_005436F0(t);
        break;
    }
}

typedef struct {
    s32 n[8];
} EightInts;

extern EightInts D_006D79D0;    /* per character, the line of whoever holds something out */
void func_00540080(s32 n);
void func_001B88D0(DrawObjFull *o, s32 a, s32 id);
void func_00581320(u8 i);
s32 func_001AF4D0(void);

/* (0x24) The item held out: shown while the action lasts, and said (to the others). */
#ifndef VERSION_F2
void func_005A89C0(ActTask *t) {
    DrawObjFull *o = t->who;
    EightInts line = D_006D79D0;

    if (o->act[0] != 1 || o->act[1] != 0x24) {
        t->step = 0xFF;
    }
    switch (t->step) {
    case 0:
        t->step++;
        t->item = o->unkC7F;
        func_005837B0(t->item);
        if (func_001AF4D0() == 1) {
            if (o->kind != 0) {
                func_00540080(0);
                func_001B88D0(o, 0, line.n[o->unkB98]);
            }
        } else if (o->kind != D_0048BF60.unk1D) {
            func_00540080(0);
            func_001B88D0(o, 0, line.n[o->unkB98]);
        }
        break;
    case 1:
        break;
    default:
        if (t->item != 0) {
            func_00581320(t->item);
        }
        func_005436F0(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005A89C0(ActTask *a0) {
    u8 frame[0x50];
    DrawObjFull *temp_s0;
    u8 temp_a0;

    u8 temp_a0_2;

    temp_s0 = FIELD(a0, DrawObjFull *, 0x28);
    FIELD((frame + 0x30), u128, 0) = (u128)FIELD((u8 *)&D_006D79D0, u128, 0);
    FIELD((frame + 0x30), u128, 0x10) = (u128)FIELD((u8 *)&D_006D79D0, u128, 0x10);
    if (temp_s0->act[0] == 1) {
        if (temp_s0->act[1] != 0x24) {
            goto block_3;
        }
    } else {
block_3:
        FIELD(a0, u8, 8) = 0xFF;
    }
    if (temp_s0->unkBA4 & 0x02000000) {
        FIELD(a0, u8, 8) = 0xFF;
    }
    temp_a0 = FIELD(a0, u8, 8);
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            temp_a0_2 = FIELD(a0, u8, 0x80);
            if (temp_a0_2 != 0) {
                func_00581320(temp_a0_2);
            }
            func_005436F0((u8 *) a0);
        } else {
            FIELD(a0, u8, 8) = (u8)(temp_a0 + 1);
            FIELD(a0, u8, 0x80) = (u8)temp_s0->unkC7F;
            func_005837B0(FIELD(a0, u8, 0x80));
            if (func_001AF4D0() == 1) {
                if (temp_s0->kind != 0) {
                    func_00540080(0);
                    if ((temp_s0->unkBB4 == 0) || ((temp_s0->unkBB4 & 0xFFFF) == 0x5B)) {
                        func_001B88D0(temp_s0, 1, FIELD(((temp_s0->unkB98 * 4) + (s32)frame), s32, 0x30));
                        return;
                    }
                    func_001B88D0(temp_s0, 1, 0xBD);
                }
            } else if (temp_s0->kind != D_0048BF60.unk1D) {
                func_00540080(0);
                if ((temp_s0->unkBB4 == 0) || ((temp_s0->unkBB4 & 0xFFFF) == 0x5B)) {
                    func_001B88D0(temp_s0, 1, FIELD(((temp_s0->unkB98 * 4) + (s32)frame), s32, 0x30));
                    return;
                }
                func_001B88D0(temp_s0, 1, 0xBD);
            }
        }
    }
}
#endif

extern f32 D_00239D30;          /* 2 pi */
void func_00191590(f32 *v, f32 angle);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, u32 *kind);

/* (moving along a wall: 0x82, 0x83, 0xD0, 0xD1) What is behind o, 10 to the side turn says (0x4000
   or the other): 0 the wall goes on, 1 / 2 / 3 it ends, by its kind (0x200, 0x400, 0x100). */
u8 func_00558260(DrawObjFull *o, s16 turn);
#ifdef NON_MATCHING   /* registers of the two sums */
#ifndef VERSION_F2
u8 func_00558260(DrawObjFull *o, s16 turn) {
    u32 kind;
    Vec3 hit;
    Vec3 n;
    Vec3 a;
    Vec3 b;
    f32 x = (turn == 0x4000) ? 10.0f : -10.0f;

    a.x = x;
    a.y = 10.0f;
    a.z = 0.0f;
    b.x = x;
    b.y = 10.0f;
    b.z = 100.0f;
    func_00191590((f32 *)&a, D_00239D30 * (o->unk92 & 0xFFFF) / 65536.0f);
    func_00191590((f32 *)&b, D_00239D30 * (o->unk92 & 0xFFFF) / 65536.0f);
    vec_add((f32 *)&a, o->unk38);
    vec_add((f32 *)&b, o->unk38);
    if (func_005494C0((f32 *)&a, (f32 *)&b, (f32 *)&hit, (f32 *)&n, 0x700FFFF, 0, &kind) != 0) {
        if (!(kind & 0x1000)) {
            return 0;
        }
        kind = ((kind & 0xFFFF0000) >> 16) & 0x700;
        switch (kind) {
        case 0x100:
            return 3;
        case 0x200:
            return 1;
        case 0x400:
            return 2;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_00558260(DrawObjFull *o, s16 turn) {
    Vec3 v2;
    Vec3 v;
    s32 sp5C[0x10];         /* (what is known: its address is handed on) */
    f32 sp50[0x10];         /* (what is known: its address is handed on) */
    f32 sp40[0x10];         /* (what is known: its address is handed on) */
    f32 var_f0;

    s64 temp_v1;

    temp_v1 = (s16)((s64)turn);
    if (temp_v1 == 0) {
        var_f0 = 0.0f;
    } else if (temp_v1 == 0x4000) {
        var_f0 = 10.0f;
    } else {
        var_f0 = -10.0f;
    }
    v.z = 200.0f;
    v2.x = var_f0;
    v.x = var_f0;
    v2.y = 10.0f;
    v.y = 10.0f;
    v2.z = 0.0f;
    func_00191590(&v2.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
    func_00191590(&v.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
    v2.x += o->unk38[0];
    v2.y += o->unk38[1];
    v2.z += o->unk38[2];
    v.x += o->unk38[0];
    v.y += o->unk38[1];
    v.z += o->unk38[2];
    if (func_005494C0(&v2.x, &v.x, sp50, sp40, -0x7000, 0, (u32 *)sp5C) != 0) {
        if (!(sp5C[0] & 0x9000)) {
            return 0;
        }
        switch ((((u32)(sp5C[0] & 0xFFFF0000) >> 0x10) & 0xF00)) {
        case 0x200:
            return 1;
        case 0x400:
            return 2;
        case 0x100:
            return 3;
        }
    } else {
        return (!(sp5C[0] & 0x8000) ? 0 : 4) & 0xFF;
    }
}
#endif
#endif

/* o set with its back 41 from the wall in front of it. */
void func_00558440(DrawObjFull *o);
#ifdef NON_MATCHING   /* registers of the two sums */
#ifndef VERSION_F2
void func_00558440(DrawObjFull *o) {
    u32 kind;
    Vec3 hit;
    Vec3 n;
    Vec3 a;
    Vec3 b;
    Vec3 d;

    a.x = 0.0f;
    a.y = 10.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    b.y = 10.0f;
    b.z = 100.0f;
    func_00191590((f32 *)&a, D_00239D30 * (o->unk92 & 0xFFFF) / 65536.0f);
    func_00191590((f32 *)&b, D_00239D30 * (o->unk92 & 0xFFFF) / 65536.0f);
    vec_add((f32 *)&a, o->unk38);
    vec_add((f32 *)&b, o->unk38);
    if (func_005494C0((f32 *)&a, (f32 *)&b, (f32 *)&hit, (f32 *)&n, -1, 0, &kind) != 0) {
        d.x = 0.0f;
        d.y = 0.0f;
        d.z = 41.0f;
        func_00191590((f32 *)&d, D_00239D30 * ((o->unk92 + 0x8000) & 0xFFFF) / 65536.0f);
        hit.y = o->unk38[1];
        o->unk38[0] = hit.x + d.x;
        o->unk38[1] = hit.y + d.y;
        o->unk38[2] = hit.z + d.z;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00558440(DrawObjFull *o) {
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    s32 sp8C[0x10];         /* (what is known: its address is handed on) */
    f32 sp70[0x10];         /* (what is known: its address is handed on) */

    f32 var_f0;

    v3.y = 10.0f;
    v2.y = 10.0f;
    v3.x = 0.0f;
    v3.z = 0.0f;
    v2.x = 0.0f;
    v2.z = 200.0f;
    func_00191590(&v3.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
    func_00191590(&v2.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
    v3.x += o->unk38[0];
    v3.y += o->unk38[1];
    v3.z += o->unk38[2];
    v2.x += o->unk38[0];
    v2.y += o->unk38[1];
    v2.z += o->unk38[2];
    if (func_005494C0(&v3.x, &v2.x, &v4.x, sp70, -1, 0, (u32 *)sp8C) != 0) {
        v.x = 0.0f;
        v.y = 0.0f;
        if (sp8C[0] & 0x8000) {
            var_f0 = 141.0f;
        } else {
            var_f0 = 41.0f;
        }
        v.z = var_f0;
        func_00191590(&v.x, (D_00239D30 * (f32)((o->unk92 + 0x8000) & 0xFFFF)) / 65536.0f);
        v4.y = o->unk38[1];
        o->unk38[0] = v4.x + v.x;
        o->unk38[1] = v4.y + v.y;
        o->unk38[2] = v4.z + v.z;
    }
}
#endif
#endif

f32 func_00191A70(f32 x);

/* (0xD0, 0xD1) What is left to go (unkC40[0]) less this frame's step; at its end, step next. */
void func_005579C0(DrawObjFull *o, u8 next) {
    o->unkC40[0] -= func_00191A70(o->unk4E4[0]);
    if (o->unkC40[0] <= 0.0f) {
        o->act[2] = next;
        NO_STEP(o);
    }
}

extern f32 D_00239DAC;
void func_00540CC0(DrawObjFull *o, u8 how);
void func_00540120(s32 a, s32 b, s32 c);
void func_005405F0(u32 n, s32 on, u8 player);
void func_00588E30(Job *j);
void func_0064E600(s32 a, s32 b, s32 c);

/* Whether anyone else is down and waiting (0xC5, 0xC8), unless it's job kind 0xA's. */
#ifndef VERSION_F2
s32 func_00571BF0(Job *j, DrawObjFull *o) {
    DrawObjFull *p;

    if (j->args[0] != 0xA) {
        for (p = D_00476DD0; p < &D_00476DD0[8]; p++) {
            if (p != o && p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern Slot1468 D_0047F4D0[];

s32 func_00571BF0(Job *j, DrawObjFull *o) {
    DrawObjFull *var_a4;

    u8 temp_v0;

    if (j->args[0] & 1) {
        var_a4 = D_00476DD0;
loop_9:
        if ((u32)var_a4 >= (u32)D_0047F4D0) {
            return 0;
        }
        if ((var_a4 != o) && (var_a4->active != 0) && (var_a4->act[0] == 1) && ((temp_v0 = var_a4->act[1], (temp_v0 == 0xC5)) || (temp_v0 == 0xC8))) {
            return 1;
        }
        var_a4 = (DrawObjFull *)((u8 *)var_a4 + 0x1100);
        goto loop_9;
    }
    return 0;
}
#endif

/* Job j (kind 6) told that o is done waiting. */
#ifndef VERSION_F2
void func_005719B0(Job *j, DrawObjFull *o) {
    if (j->told == 0) {
        func_00540CC0(o, 0);
    }
    if (j->count != 0) {
        if (func_00571BF0(j, o) == 1) {
            o->unkABC[0] = D_00239DAC;
            o->unkABC[1] = 1800.0f;
            o->unkABC[2] = 13540.0f;
            o->unkAC8 = 0xC000;
            func_00540CC0(o, 0x15);
        } else if (o->isNpc == 0) {
            func_00540120(0x7B, 0x3C, 0);
        }
        func_005405F0(j->args[1], 0, j->player);
        func_00588E30(j);
        return;
    }
    if (j->shown != 0) {
        func_0064E600(j->args[2], 0, 0);
        j->shown = 0;
        j->wait = 0x12C;
    }
    j->step = 4;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00751970[];
extern u8 F2_D_0075197C[];

void func_005719B0(Job *j, DrawObjFull *o) {
    u8 *temp_v1;

    if (j->told == 0) {
        func_00540CC0(o, 0);
    }
    if (j->count != 0) {
        if (func_00571BF0(j, o) == 1) {
            temp_v1 = F2_D_00751970 + (((u32)j->args[0] >> 1) * 0x10);
            o->unkABC[0] = FIELD(temp_v1, f32, 0);
            o->unkABC[1] = FIELD(temp_v1, f32, 4);
            o->unkABC[2] = FIELD(temp_v1, f32, 8);
            o->unkAC8 = FIELD((F2_D_0075197C + (((u32)j->args[0] >> 1) * 0x10)), s32, 0);
            func_00540CC0(o, 0x15);
        } else if (o->isNpc == 0) {
            func_00540120(FIELD(j, u16, 0x70), 0x3C, 4);
        }
        func_005405F0((u32)j->args[1], 0, j->player);
        func_00588E30(j);
        return;
    }
    if (j->shown != 0) {
        func_0064E600(j->args[2], 0, 0);
        j->shown = 0;
        j->wait = 0x12C;
    }
    j->step = 4;
}
#endif

/* o's job 2, if it is of kind 6: done. */
void func_00571C80(DrawObjFull *o) {
    Job *j;

    if (func_001AF4D0() == 1) {
        j = &D_00387670[o->kind][2];
    } else {
        j = &D_00387670[0][2];
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 2 && j->kind == 6) {
        j->told = 1;
        func_005719B0(j, o);
    }
}

/* Job j (kind 0xC) is over: its two flags cleared. */
void func_00572230(Job *j, DrawObjFull *o) {
    if (j->count == 0) {
        func_00540CC0(o, 0);
    }
    func_005405F0(j->args[0], 0, j->player);
    func_005405F0(j->args[1], 0, j->player);
    func_00588E30(j);
}

/* o's job 0, if it is of kind 0xC: over. */
void func_00572290(DrawObjFull *o) {
    Job *j;

    if (func_001AF4D0() == 1) {
        j = &D_00387670[o->kind][0];
    } else {
        j = &D_00387670[0][0];
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 0 && j->kind == 0xC) {
        j->told = 1;
        func_00572230(j, o);
    }
}

extern void (*D_006D67A0[])(Job *j);    /* the jobs' functions, by kind */

/* Our own player's job of kind goes to step. */
void func_00589A80(DrawObjFull *o, s32 kind, s32 step) {
    Job *j;
    s32 i;

    if (func_001AF4D0() == 1) {
        j = D_00387670[o->kind];
    } else {
        j = D_00387670[0];
    }
    if (o->kind == D_0048BF60.unk1D) {
        for (i = 0; i < 10; j++, i++) {
            if (j->active == 1 && j->kind == kind && j->fn == D_006D67A0[kind]) {
                j->step = step;
                return;
            }
        }
    }
}

void func_00589A60(DrawObjFull *o) {
    func_00589A80(o, 3, 7);
}

void func_00589A70(DrawObjFull *o) {
    func_00589A80(o, 4, 5);
}

/* The room's objects (0x3C bytes, D_00395720). */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x1F - 0x14];
    s8 w;               /* 0x1F: in steps of 50 */
    u8 unk20;
    s8 d;               /* 0x21 */
    u8 unk22[GAME(0x3C, 0x40) - 0x22];
} RoomThing;

extern RoomThing D_00395720[];

/* Where o has to stand (unkABC, heading unkAC8) to climb room object n from the side it faces. */
void func_0067E850(DrawObjFull *o, u8 n) {
    RoomThing *t = &D_00395720[n & 0x1F];
    f32 w;
    f32 d;

    if (t == NULL || t->active == 0) {
        return;
    }
    w = 0.5f * (50.0f * t->w);
    d = 0.5f * (50.0f * t->d);
    switch ((1 << ((((o->unk92 & 0xFFFF) + 0x2000) / 0x4000) & 3)) & 0xFF) {
    case 2:
        o->unkABC[0] = t->pos[0] - (50.0f + w);
        o->unkAC8 = 0x4000;
        break;
    case 8:
        o->unkABC[0] = t->pos[0] + (50.0f + w);
        o->unkAC8 = 0xC000;
        break;
    case 1:
        o->unkABC[2] = t->pos[2] - (50.0f + d);
        o->unkAC8 = 0;
        break;
    case 4:
        o->unkABC[2] = t->pos[2] + (50.0f + d);
        o->unkAC8 = 0x8000;
        break;
    }
}

/* Whether o has its back to the point at 0x534, within a (0: always). */
s32 func_00635450(DrawObjFull *o, s32 a);
#ifdef NON_MATCHING   /* one instruction at the end */
s32 func_00635450(DrawObjFull *o, s32 a) {
    extern s16 func_00346C50(const f32 *a, const f32 *b);
    extern f32 func_00191A70(f32 x);
    f32 at[3];
    s16 dir;

    at[0] = 0.0f;
    at[1] = 0.0f;
    at[2] = 0.0f;
    dir = func_00346C50(at, o->unk534);
    if ((s16)a != 0) {
        if (func_00191A70((s16)(o->unk92 - (dir + 0x8000))) <= a) {
            return 1;
        } else {
            return 0;
        }
    }
    return 1;
}
#endif

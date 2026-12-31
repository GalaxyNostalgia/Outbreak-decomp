#include "common.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"

/* Character odds and ends run each frame. */

/* The point at 0x1AC: last frame's kept, then moved towards its target over unkCB2 frames. */
void func_0062CD00(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0062CD00(DrawObjFull *o) {
    f32 *t;

    o->unk1BC[0] = o->unk1AC[0];
    o->unk1BC[1] = o->unk1AC[1];
    o->unk1C4[0] = o->unk1B4[0];
    o->unk1C4[1] = o->unk1B4[1];
    if (FIELD(o, u8, 0xCB2) == 0) {
        return;
    }
    if (--FIELD(o, u8, 0xCB2) != 0) {
        o->unk1AC[0] += FIELD(o, f32, 0xCC8);
        o->unk1AC[1] += FIELD(o, f32, 0xCCC);
        o->unk1B4[0] += FIELD(o, f32, 0xCD0);
        return;
    }
    t = (f32 *)o->unkCB8;
    o->unk1AC[0] = t[0];
    o->unk1AC[1] = t[1];
    o->unk1B4[0] = t[2];
    o->unk1B4[1] = t[3];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062CD00(DrawObjFull *o) {
    s32 temp_v1_3;

    o->unk1BC[0] = o->unk1AC[0];
    o->unk1BC[1] = o->unk1AC[1];
    o->unk1C4[0] = o->unk1B4[0];
    o->unk1C4[1] = o->unk1B4[1];
    if (o->unkCB1[1] != 0) {
        o->unkCB1[1]--;
        if (o->unkCB1[1] & 0xFF) {
            o->unk1AC[0] += FIELD(o, f32, 0xCD8);
            o->unk1AC[1] += FIELD(o, f32, 0xCDC);
            o->unk1B4[0] += FIELD(o, f32, 0xCE0);
            return;
        }
        temp_v1_3 = o->unkCB8;
        o->unk1AC[0] = FIELD(temp_v1_3, f32, 0);
        o->unk1AC[1] = FIELD(temp_v1_3, f32, 4);
        o->unk1B4[0] = FIELD(temp_v1_3, f32, 8);
        o->unk1B4[1] = FIELD(temp_v1_3, f32, 0xC);
    }
}
#endif
#endif

s32 func_001AF4D0(void);
void func_005A9CC0(DrawObjFull *o, s32 a, s32 b);

void func_0062CC50(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_0062CC50(DrawObjFull *o) {
    if (D_0048BF60.unk28 == 1 || (o->unk54A & 4)) {
        return;
    }
    if (func_001AF4D0() == 0 && o->type == 0 && o->kind != D_0048BF60.unk1D) {
        func_005A9CC0(o, 1, 0);
        return;
    }
    if (o->type == 1) {
        func_005A9CC0(o, 1, 0);
        return;
    }
    func_005A9CC0(o, 1, 3);
}
#endif

extern f32 D_00239E18;          /* 2 pi */

#include "model.h"
#include "vu0.h"
s32 func_001AF540(DrawObjFull *o);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
f32 func_00191A70(f32 x);

#include "model.h"
#include "thing.h"
#include "relation.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
s32 func_0061E8B0(DrawObjFull *o);
#endif

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

extern Thing D_003FFCA0[50];
f32 func_00191A70(f32 x);
ret_s16 func_00346C50(const f32 *a, const f32 *b);

/* The nth thing (enemy) in o's view: active, posed, not hidden (0xC94 bit 0), within range, at
   most 300 above and 100 below, in sight, and within fov/2 of o's heading (by the heading kept
   in the relation tables, or with mode 1 by the line from o's bone 11 to its watched bone). Goes
   by o's list of things, nearest first. */
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#ifdef NON_MATCHING   /* register allocation; the original places the loop's setup after the loop */
#ifndef VERSION_F2
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    Vec3 eye;
    Vec3 to;
    s32 half;
    u8 n;
    u8 i;
    Relation *rel;
    Thing *t;
    u8 *list;

    i = 0;
    n = 0;
    if (o->type == 0) {
        list = D_003840E0[o->kind];
        rel = D_00385490[o->kind];
    } else {
        list = D_00383D50[o->kind];
        rel = D_003844F0[o->kind];
    }
    for (half = fov / 2; list[i] != 0xFF && i < 50; i++) {
        t = &D_003FFCA0[list[i]];
        if (t == NULL || t->active == 0 || t->model == NULL || (t->unkC94 & 1)) {
            continue;
        }
        if (!(rel[list[i]].dist <= range) || !(t->pos[1] - o->unk38[1] <= 300.0f) ||
            !(o->unk38[1] - t->pos[1] <= 100.0f) || (u8)rel[list[i]].hidden != 0) {
            continue;
        }
        if (mode != 1) {
            if (!(func_00191A70((s16)(rel[list[i]].angle - o->unk92)) <= func_00191A70(half))) {
                continue;
            }
        } else {
            eye = *(Vec3 *)OBJ_BONES(o)[0xB]->world[3];
            if (((FlBone **)t->model->unk820)[0] != NULL) {
                to = *(Vec3 *)((FlBone **)t->model->unk820)[t->unk552]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            if (!(func_00191A70((s16)((s16)func_00346C50(&eye.x, &to.x) - o->unk92)) <=
                  func_00191A70(half))) {
                continue;
            }
        }
        if (n == nth) {
            return t;
        }
        n++;
    }
    return NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range) {
    u8 frame[0xD0];
    Relation *temp_a0_2;
    Relation *var_s3;
    Slot1468 *temp_a0_3;
    Thing *temp_s4;
    f32 temp_f21;
    f32 var_f0;
    s32 temp_a0;
    s32 temp_a1_4;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s64 temp_v0;
    u8 *temp_v0_2;
    u8 *var_s7;
    u8 temp_a1_3;
    u8 *temp_v1;

    u8 *temp_v1_2;

    var_s2 = 0 & 0xFF;
    var_s1 = 0;
    if (o->type == 0) {
        var_s7 = D_003840E0[o->kind];
        var_s3 = D_00385490[o->kind];
    } else {
        var_s7 = D_00383D50[o->kind];
        var_s3 = D_003844F0[o->kind];
    }
    temp_v0 = (s16)(fov);
    var_s0 = temp_v0 >> 1;
    if (temp_v0 < 0) {
        var_s0 = (s32)(temp_v0 + 1) >> 1;
    }
loop_26:
    temp_a0 = var_s2 & 0xFF;
    temp_v0_2 = &var_s7[temp_a0];
    temp_a1_3 = *temp_v0_2;
    if ((temp_a1_3 == 0xFF) || (temp_a0 >= 0x32)) {
        return NULL;
    }
    temp_a1_4 = temp_a1_3 & 0xFF;
    temp_s4 = &D_003FFCA0[temp_a1_4];
    if ((temp_s4 != NULL) && (temp_s4->active != 0) && (temp_s4->model != NULL) && !(temp_s4->unkC94 & 1)) {
        temp_a0_2 = &var_s3[temp_a1_4];
        if (temp_a0_2->dist <= range) {
            if (((temp_s4->pos[1] - o->unk38[1]) <= 300.0f) && ((o->unk38[1] - temp_s4->pos[1]) <= 100.0f) && ((u8)temp_a0_2->hidden == 0)) {
                if (mode != 1) {
                    temp_f21 = func_00191A70((f32)((s16)((var_s3[*temp_v0_2].angle - o->unk92))));
                    var_v0 = var_s1 & 0xFF;
                    if (!(temp_f21 <= func_00191A70((f32)var_s0))) {
                        var_s2 = (var_s2 + 1) & 0xFF;
                        goto loop_26;
                    }
                    if (var_v0 == (nth & 0xFF)) {
                        return temp_s4;
                    }
                    var_s1 = (var_s1 + 1) & 0xFF;
                    var_s2 = (var_s2 + 1) & 0xFF;
                    goto loop_26;
                }
                temp_v1 = FIELD(o->model, u8 *, 0x84C);
                FIELD((frame + 0xB0), f32, 0) = FIELD(temp_v1, f32, 0x30);
                FIELD((frame + 0xB0), f32, 4) = (f32)FIELD(temp_v1, f32, 0x34);
                FIELD((frame + 0xB0), f32, 8) = (f32)FIELD(temp_v1, f32, 0x38);
                temp_a0_3 = temp_s4->model;
                if (temp_a0_3 == NULL) {
                    var_f0 = temp_s4->pos[2];
                    FIELD((frame + 0xC0), f32, 0) = temp_s4->pos[0];
                    FIELD((frame + 0xC0), f32, 4) = (f32)temp_s4->pos[1];
                } else if (FIELD(temp_a0_3, s32, 0x820) != 0) {
                    temp_v1_2 = FIELD(((u8 *)temp_a0_3 + (temp_s4->unk552 * 4)), u8 *, 0x820);
                    var_f0 = FIELD(temp_v1_2, f32, 0x38);
                    FIELD((frame + 0xC0), f32, 0) = FIELD(temp_v1_2, f32, 0x30);
                    FIELD((frame + 0xC0), f32, 4) = (f32)FIELD(temp_v1_2, f32, 0x34);
                } else {
                    var_f0 = temp_s4->pos[2];
                    FIELD((frame + 0xC0), f32, 0) = temp_s4->pos[0];
                    FIELD((frame + 0xC0), f32, 4) = (f32)temp_s4->pos[1];
                }
                FIELD((frame + 0xC0), f32, 8) = var_f0;
                if (func_00191A70((f32)((s16)((((s16)(func_00346C50((const f32 *)(frame + 0xB0), (const f32 *)(frame + 0xC0)))) - o->unk92)))) <= func_00191A70((f32)var_s0)) {
                    var_v0 = var_s1 & 0xFF;
                    if (var_v0 == (nth & 0xFF)) {
                        return temp_s4;
                    }
                    var_s1 = (var_s1 + 1) & 0xFF;
                    var_s2 = (var_s2 + 1) & 0xFF;
                    goto loop_26;
                }
                var_s2 = (var_s2 + 1) & 0xFF;
                goto loop_26;
            }
        }
    }
    var_s2 = (var_s2 + 1) & 0xFF;
    goto loop_26;
}
#endif
#endif


extern u16 D_006E7810[];        /* per character: the aim's width */

/* The thing a character aims at within range (by its list of things, nearest first: not hidden
   (0xC94 bit 0), its bone unk551 at most 300 above and it at most 100 below, in sight, within
   the character's aim width of its heading); the aim's heading kept in unkCD6, the thing's
   D_00476DD0 slot (0xFF none) in unkCDC. Online, a partner keeps the one it aims at. */
Thing *func_0062D3B0(DrawObjFull *o, f32 range);
#ifdef NON_MATCHING   /* the bone's index is loaded before the model; the list walk's registers */
#ifndef VERSION_F2
Thing *func_0062D3B0(DrawObjFull *o, f32 range) {
    Thing *t;
    Relation *rel;
    u8 *list;
    u8 i;

#ifdef PLATFORM_PC   /* nothing is picked for him: he aims at what the camera looks at */
    if (func_001AF540(o) == 1 && pc_third_person()) {
        o->unkCD4 = 0;
        o->unkCDC = 0xFF;
        return NULL;
    }
#endif

    if (func_001AF4D0() == 1 && o->type == 0 && o->isNpc != 0 && o->unk1068 != NULL) {
        t = o->unk1068;
        if ((u8)D_00385490[o->kind][t->index].hidden != 0 ||
            (u8)D_00385490[o->kind][t->index].unk7 != 0) {
            o->unkCDC = 0xFF;
            return NULL;
        }
        o->unkCDC = t->set;
        return o->unk1068;
    }
    i = 0;
    if (o->type == 0) {
        list = D_003840E0[o->kind];
        rel = D_00385490[o->kind];
    } else {
        list = D_00383D50[o->kind];
        rel = D_003844F0[o->kind];
    }
    for (; list[i] != 0xFF && i < 50; i++) {
        t = &D_003FFCA0[list[i]];
        if (t->unkC94 & 1) {
            continue;
        }
        if (!(rel[list[i]].dist <= range)) {
            continue;
        }
        if (!(((FlBone **)t->model->unk820)[t->unk551]->world[3][1] - o->unk38[1] <= 300.0f)) {
            continue;
        }
        if (!(o->unk38[1] - t->pos[1] <= 100.0f)) {
            continue;
        }
        if ((u8)rel[list[i]].hidden != 0) {
            continue;
        }
        if (!(func_00191A70((s16)(rel[list[i]].angle - o->unk92)) <= D_006E7810[o->unkB98])) {
            continue;
        }
        o->unkCD4 = 0;
        o->unkCD6 = rel[list[i]].angle;
        o->unkCD8 = 0;
        o->unkBC8 = 0;
        o->unkCDC = t->set;
        return t;
    }
    o->unkCDC = 0xFF;
    return NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00385496[];
extern u8 D_00385497[];

Thing *func_0062D3B0(DrawObjFull *o, f32 range) {
    Relation *temp_a0_3;
    Relation *var_s3;
    Slot1468 *temp_v1_3;
    Thing *temp_s0;
    Thing *var_v0;
    f32 *var_a1;
    f32 temp_f0;
    f32 var_f1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_s1;
    s32 var_v0_2;
    u16 temp_v0;
    u8 *var_s2;
    u8 temp_v1_2;
    u8 var_v1;

    u8 *temp_a2;

 #ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {          /* nothing is picked for him: he aims at what the camera looks at */
        o->unkCD4 = 0;
        o->unkCDC = 0xFF;
        return NULL;
    }
 #endif
    if ((func_001AF4D0() == 1) && (o->type == 0) && (o->isNpc != 0)) {
        temp_a2 = o->unk1068;
        if (temp_a2 != NULL) {
            temp_a1 = FIELD(temp_a2, u8, 6) * 8;
            temp_v1 = o->kind * 0x190;
            if ((FIELD((temp_a1 + (D_00385496 + temp_v1)), u8, 0) != 0) || (FIELD((temp_a1 + (D_00385497 + temp_v1)), u8, 0) != 0)) {
                var_v1 = 0xFF;
                var_v0 = NULL;
                o->unkCDC = var_v1;
                return var_v0;
            }
            o->unkCDC = FIELD(temp_a2, u8, 0xBB0);
            return (Thing *) o->unk1068;
        }
    }
    var_s1 = 0;
    if (o->type == 0) {
        var_s2 = D_003840E0[o->kind];
        var_s3 = D_00385490[o->kind];
    } else {
        var_s2 = D_00383D50[o->kind];
        var_s3 = D_003844F0[o->kind];
    }
loop_33:
    temp_a0 = var_s1 & 0xFF;
    temp_v1_2 = var_s2[temp_a0];
    if ((temp_v1_2 == 0xFF) || (temp_a0 >= 0x32)) {
        var_v1 = 0xFF;
        var_v0 = NULL;
    } else {
        temp_a0_2 = temp_v1_2 & 0xFF;
        temp_s0 = &D_003FFCA0[temp_a0_2];
        var_v0_2 = var_s1 + 1;
        if (!(temp_s0->unkC94 & 1)) {
            temp_a0_3 = &var_s3[temp_a0_2];
            if (temp_a0_3->dist <= range) {
                temp_v1_3 = temp_s0->model;
                if (temp_v1_3 == NULL) {
                    var_a1 = temp_s0->pos;
                } else {
                    var_a1 = temp_s0->pos;
                    if (FIELD(temp_v1_3, s32, 0x820) != 0) {
                        var_a1 = (f32 *)(FIELD(((u8 *)temp_v1_3 + (temp_s0->unk551 * 4)), s32, 0x820) + 0x30);
                    }
                }
                if (((temp_s0->kind == 0x20) || (temp_s0->kind == 0x2C) || (temp_s0->kind == 0x2A) || (temp_s0->kind == 0x19) || ((FIELD(var_a1, f32, 4) - o->unk38[1]) <= 380.0f)) && ((o->unk38[1] - FIELD(var_a1, f32, 4)) <= 100.0f) && ((u8)temp_a0_3->hidden == 0)) {
                    temp_f0 = func_00191A70((f32)((s16)((temp_a0_3->angle - o->unk92))));
                    temp_v0 = D_006E7810[o->unkB98];
                    if ((s32)temp_v0 >= 0) {
                        var_f1 = (f32)temp_v0;
                    } else {
                        var_f1 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
                    }
                    if (temp_f0 <= var_f1) {
                        var_v1 = temp_s0->set;
                        var_v0 = temp_s0;
                    } else {
                        var_v0_2 = var_s1 + 1;
                        var_s1 = var_v0_2 & 0xFF;
                        goto loop_33;
                    }
                } else {
                    var_v0_2 = var_s1 + 1;
                    var_s1 = var_v0_2 & 0xFF;
                    goto loop_33;
                }
            } else {
                var_v0_2 = var_s1 + 1;
                var_s1 = var_v0_2 & 0xFF;
                goto loop_33;
            }
        } else {
            var_s1 = var_v0_2 & 0xFF;
            goto loop_33;
        }
    }
    o->unkCDC = var_v1;
    return var_v0;
}
#endif
#endif

/* An angle in radians as the game's (0x10000 a turn), rounded. */
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)

/* Where o's bone b is (its position when it has no skeleton). */
#ifndef VERSION_F2
void func_0062F740(DrawObjFull *o, u8 b, f32 *out) {
    FlBone **bones = OBJ_BONES(o);
    Vec3 *p;

    if (bones[0] != NULL) {
        p = (Vec3 *)bones[b]->world[3];
    } else {
        p = (Vec3 *)o->unk38;
    }
    *(Vec3 *)out = *p;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062F740(DrawObjFull *o, u8 b, f32 *out) {
    ObjModel *temp_v1;

    f32 *var_v1;

    temp_v1 = o->model;
    if (temp_v1 == NULL) {
        goto block_4;
    }
    if (FIELD(temp_v1, s32, 0x820) != 0) {
        var_v1 = (f32 *)(FIELD((&temp_v1->unk0[0x820] + ((b & 0xFF) * 4)), s32, 0) + 0x30);
    } else {
block_4:
        var_v1 = o->unk38;
    }
    FIELD(out, f32, 0) = FIELD(var_v1, f32, 0);
    FIELD(out, f32, 4) = (f32)FIELD(var_v1, f32, 4);
    FIELD(out, f32, 8) = (f32)FIELD(var_v1, f32, 8);
}
#endif

void func_00192C00(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Turns the head toward ang (x, y; limited to +-0x17FF and +-0x1FFF) over the frames left in
   unkBD2, a step a call, and poses the head bone (its matrix kept at 0xBF0). */
void func_0062F790(DrawObjFull *o, s16 *ang);
#ifdef NON_MATCHING   /* the head bone is loaded once where the original reloads it */
#ifndef VERSION_F2
void func_0062F790(DrawObjFull *o, s16 *ang) {
    FlBone **bones = OBJ_BONES(o);
    s16 x;
    s16 y = ang[1];

    x = ang[0];

    if (y >= 0x2000) {
        y = 0x1FFF;
    }
    if (y < -0x1FFF) {
        y = -0x1FFF;
    }
    if (x >= 0x1800) {
        x = 0x17FF;
    }
    if (x < -0x17FF) {
        x = -0x17FF;
    }
    if (o->unkBD2 == 0) {
        o->unkBD2 = 1;
    }
    o->unkBD4[0] = (x - o->unkBD8[0]) / o->unkBD2;
    o->unkBD4[1] = (y - o->unkBD8[1]) / o->unkBD2;
    o->unkBD2--;
    o->unkBD8[0] += o->unkBD4[0];
    o->unkBD8[1] += o->unkBD4[1];
    func_00340310(o->unkBDC[0] = o->unkBD8[0], o->unkBDC[1] = o->unkBD8[1],
                  ANG(bones[0x15]->cur[1][2]),
                  (Mat44 *)bones[0x15]->local);
    func_00192C00(bones[0x15], bones[0x14]->world[0], bones[0x14]->cur[0][0],
                  bones[0x14]->cur[0][1], bones[0x14]->cur[0][2]);
    func_00190ED0(o->unkBF0, bones[0x15]->local[0]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062F790(DrawObjFull *o, s16 *ang) {
    ObjModel *temp_v1;
    f32 *temp_a1_2;
    s16 var_a0;
    s16 var_a2;
    s64 temp_v0;
    s64 temp_v1_2;
    s64 var_a1;
    s64 var_a3;

    s64 var_a4;

    var_a4 = -0x1FFF;
    var_a3 = 0x1FFF;
    temp_v1 = o->model;
    if (o->type == 0) {
        if (o->unkB98 == 5) {
            var_a4 = -0xFFF;
            var_a3 = 0x2FFF;
        }
    }
    var_a0 = FIELD(ang, s16, 2);
    temp_v1_2 = (s16)(var_a3);
    var_a2 = FIELD(ang, s16, 0);
    if (temp_v1_2 < var_a0) {
        var_a0 = (s16)temp_v1_2;
    }
    temp_v0 = (s16)(var_a4);
    if (((s16)(var_a0)) < temp_v0) {
        var_a0 = (s16)temp_v0;
    }
    if (((s16)(var_a2)) >= 0x1800) {
        var_a2 = 0x17FF;
    }
    if (((s16)(var_a2)) < -0x23FF) {
        var_a2 = -0x23FF;
    }
    if (o->unkBD2 == 0) {
        o->unkBD2 = 1;
    }
    var_a1 = (s64)(s64)var_a0 << 0x30;
    if (o->unkBD8[0] == 0) {
        if (o->unkBD8[1] == 0) {
            o->unkBD8[0] = (s16)(s32)(0.5f + ((65536.0f * FIELD(temp_v1, FlBone *, 0x874)->cur[1][0]) / D_00239E18));
            o->unkBD8[1] = (s16)(s32)(0.5f + ((65536.0f * FIELD(temp_v1, FlBone *, 0x874)->cur[1][1]) / D_00239E18));
            if (temp_v1_2 < o->unkBD8[1]) {
                o->unkBD8[1] = (s16)var_a3;
            }
            if (o->unkBD8[1] < temp_v0) {
                o->unkBD8[1] = (s16)var_a4;
            }
            if (o->unkBD8[0] >= 0x1800) {
                o->unkBD8[0] = 0x17FF;
            }
            if (o->unkBD8[0] < -0x23FF) {
                o->unkBD8[0] = -0x23FF;
            }
        }
        var_a1 = (s64)(s64)var_a0 << 0x30;
    }
    o->unkBD4[0] = (s16)((s32)(((s16)(var_a2)) - o->unkBD8[0]) / (s16)o->unkBD2);
    o->unkBD4[1] = (s16)((s32)((var_a1 >> 0x30) - o->unkBD8[1]) / (s16)o->unkBD2);
    o->unkBD2 -= 1;
    o->unkBD8[0] += o->unkBD4[0];
    o->unkBD8[1] += o->unkBD4[1];
    if (temp_v1_2 < o->unkBD8[1]) {
        o->unkBD8[1] = (s16)var_a3;
    }
    if (o->unkBD8[1] < temp_v0) {
        o->unkBD8[1] = (s16)var_a4;
    }
    if (o->unkBD8[0] >= 0x1800) {
        o->unkBD8[0] = 0x17FF;
    }
    if (o->unkBD8[0] < -0x23FF) {
        o->unkBD8[0] = -0x23FF;
    }
    o->unkBDC[0] = o->unkBD8[0];
    o->unkBDC[1] = o->unkBD8[1];
    func_00340310(o->unkBD8[0], o->unkBD8[1], (s16)((s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(temp_v1, FlBone *, 0x874)->cur[1][2]) / D_00239E18)))) & 0xFFFF))), (Mat44 *)((f32 *)(FIELD(temp_v1, u8 *, 0x874) + 0x40)));
    temp_a1_2 = FIELD(temp_v1, f32 *, 0x870);
    func_00192C00(FIELD(temp_v1, FlBone *, 0x874), temp_a1_2, FIELD(temp_a1_2, f32, 0x104), FIELD(temp_a1_2, f32, 0x108), FIELD(temp_a1_2, f32, 0x10C));
    func_00190ED0(o->unkBF0, FIELD(temp_v1, FlBone *, 0x874)->local[0]);
}
#endif
#endif

/* The head's turn (from the skeleton's head bone) as angles. */
#ifndef VERSION_F2
void func_0062F930(DrawObjFull *o) {
    u8 *m = (u8 *)o->model;

    FIELD(o, s16, 0xBD8) = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / D_00239E18;
    FIELD(o, s16, 0xBDA) = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / D_00239E18;
    FIELD(o, s16, 0xBD6) = 0;
    FIELD(o, s16, 0xBD4) = 0;
    o->unkBD1 = 0;
    FIELD(o, s16, 0xBD2) = 0;
    FIELD(o, s16, 0xC30) = 0;
    FIELD(o, s32, 0xBE0) = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062F930(DrawObjFull *o) {
    o->unkBD8[1] = 0;
    o->unkBD8[0] = 0;
    o->unkBD4[1] = 0;
    o->unkBD4[0] = 0;
    o->unkBD1 = 0;
    o->unkBD2 = 0;
    o->unkC30 = 0;
    o->unkBE0 = NULL;
}
#endif

extern s16 D_0023BB98;
extern u32 D_0023ACC0;          /* how long it keeps looking at someone: the random part */
extern u32 D_0023ACC4;          /* and the fixed part */
extern f32 D_00477EE8[3];      /* a point in the room (mode 2 looks 170 above it) */
extern s8 D_0048BF88[];
void func_0055C480(DrawObjFull *o, s32 bone, s16 *ang);
ret_s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
u16 func_001ADEF0(s32 n);

/* Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on
   motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn,
   1 at the nearest character in view within 1000 (0xBE0; another one after unkC30 frames), 2
   along the room's point D_00477EE8 (170 up), 4 at 0xB48's target for 0xB60 frames, 5 by the
   left stick, 6 at the room's origin (170 up). */
void func_0062F9B0(DrawObjFull *o, u8 mode);
#ifdef NON_MATCHING   /* register allocation; ang[1] through a pointer in the original */
#ifndef VERSION_F2
void func_0062F9B0(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[4];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s16 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    f32 dist;
    f32 a;
    s16 hx;
    s16 hy;
    u32 div;
    f32 rate = D_00306590.unkC ? 6 : 12;

    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    if (o->unkBA0 & GAME(0x8000, 0x40000000)) {
        mode = 0;
    }
    if (o->unkBA0 & GAME(0x38, 0x48)) {
        mode = 0;
    }
    if ((((s8 *)o->unk204)[0xD] & 0x18) && mode != 0) {
        mode = 0;
        o->unkBD1 = 1;
    }
    t = o->unkBE0;
    hx = ANG(bones[0x15]->cur[1][0]);
    hy = ANG(bones[0x15]->cur[1][1]);
    if (t != NULL && (t->active == 0 || t->model == NULL)) {
        o->unkBE0 = NULL;
    }
    switch (mode) {
    case 0:
        if (o->unkBD1 != 0) {
            o->unkBD1 = 0;
            if (D_0048BF88[0] != 0) {
                if (o->unkB60 > 0) {
                    o->unkBD2 = o->unkB60;
                    o->unkBD2 = (D_00306590.unkC ? o->unkBD2 / 2 : o->unkBD2) + 1;
                } else {
                    o->unkBD2 = 10;
                }
            } else {
                o->unkBD2 = 10;
            }
        }
        if (o->unkBD1 == 0 && o->unkBD2 != 0) {
            ang[0] = 0.5f + 65536.0f * bones[0x15]->cur[1][0] / D_00239E18;
            ang[1] = 0.5f + 65536.0f * bones[0x15]->cur[1][1] / D_00239E18;
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
            func_0062F790(o, ang);
            if (o->unkBD2 == 0) {
                func_0062F930(o);
            }
        }
        break;
    case 1:
        near = (DrawObjFull *)func_0062D700(o, 1, -0x8000, 0, 1000.0f);
        if (o->unkBD1 == 0) {
            if (o->unkBD2 != 0) {
                func_0062F9B0(o, 0);
                break;
            }
            if (o->unkC30 == 0) {
                if (o->unkBE0 == NULL && near == NULL) {
                    break;
                }
                o->unkBE0 = near;
                o->unkBD2 = 1;
                div = D_00306590.unkC ? 2 : 1;
                o->unkC30 = (D_0023ACC4 + (func_001ADEF0(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->unkC30--;
                break;
            }
        }
        t = o->unkBE0;
        if (t != NULL) {
            eye = *(Vec3 *)OBJ_BONES(o)[0x14]->world[3];
            if (OBJ_BONES(t)[0] != NULL) {
                to = *(Vec3 *)OBJ_BONES(t)[t->unk552]->world[3];
            } else {
                to = *(Vec3 *)t->unk38;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = func_00346C50(&eye.x, &to.x);
            dist = func_00191690(&d.x);
            a = func_00191A70((s16)(dir - o->unk92));
            if (a > func_00191A70(16384.0f)) {
                o->unkBD2 = 0;
                o->unkC30 = 0;
            }
            if (dist > 1000.0f) {
                o->unkBD2 = 0;
                o->unkC30 = 0;
            }
        }
        if (o->unkBD2 == 0) {
            if (o->unkC30 == 0) {
                near = (DrawObjFull *)func_0062D700(o, 1, -0x8000, 1, 1000.0f);
                if (near == o->unkBE0) {
                    near = (DrawObjFull *)func_0062D700(o, 1, -0x8000, 0, 1000.0f);
                } else if (near == NULL) {
                    near = (DrawObjFull *)func_0062D700(o, 1, -0x8000, 0, 1000.0f);
                }
                o->unkBD1 = 0;
                o->unkBE0 = near;
                div = D_00306590.unkC ? 2 : 1;
                o->unkC30 = (D_0023ACC4 + (func_001ADEF0(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->unkC30--;
            }
        }
        t = o->unkBE0;
        if (t == NULL) {
            o->unkBD1 = 1;
            func_0062F9B0(o, 0);
            break;
        }
        func_0062F740(t, t->unk552, &tgt.x);
        func_00190E00(m[0], bones[0x14]->world[0]);
        from.x = bones[0x15]->cur[2][0];
        from.y = bones[0x15]->cur[2][1];
        from.z = bones[0x15]->cur[2][2];
        func_00191410(&tgt.x, m[0]);
        tgt.x += m[3][0];
        tgt.y += m[3][1];
        tgt.z += m[3][2];
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= ANG(bones[0x15]->cur[1][1]);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
        if (o->unkBD1 != 1) {
            if (func_00191A70(ang[0] - o->unkBD8[0]) > func_00191A70(ang[1] - o->unkBD8[1])) {
                o->unkBD2 = 1.0f + func_00191A70(ang[0] - o->unkBD8[0]) / (6144.0f / rate);
            } else {
                o->unkBD2 = 1.0f + func_00191A70(ang[1] - o->unkBD8[1]) / (8192.0f / rate);
            }
        }
        o->unkBD1 = 1;
        func_0062F790(o, ang);
        break;
    case 2:
        if (o->unkBD1 == 2 && o->unkBD2 != 0) {
            o->unkBD2--;
            o->unkBD8[0] += o->unkBD4[0];
            o->unkBD8[1] += o->unkBD4[1];
            ang[0] = o->unkBD8[0];
            ang[1] = o->unkBD8[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
            func_0055C480(o, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)D_00477EE8;
        tgt.y += 170.0f;
        func_0062F740(o, 0x15, &from.x);
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
        o->unkBD1 = 2;
        break;
    case 4:
        if (o->unkB60 > 0) {
            o->unkBD2 = o->unkB60;
            o->unkBD2 = (D_00306590.unkC ? o->unkBD2 / 2 : o->unkBD2) + 1;
            o->unkBD1 = 4;
        }
        if (o->unkB60 != 0) {
            switch (o->unkB48) {
            case 0:
                tgt = *(Vec3 *)o->unkB54;
                break;
            case 1:
                func_0062F740(o->unkB4C, 0, &tmp.x);
                func_0062F740(o->unkB4C, 2, &tgt.x);
                tgt.y = tmp.y + o->unkB50;
                break;
            }
            func_0062F740(o, 0x15, &from.x);
            func_00190E00(m[0], bones[0x14]->world[0]);
            func_00191410(&from.x, m[0]);
            from.x += m[3][0];
            from.y += m[3][1];
            from.z += m[3][2];
            func_00191410(&tgt.x, m[0]);
            tgt.x += m[3][0];
            tgt.y += m[3][1];
            tgt.z += m[3][2];
            func_00346CD0(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] -= ANG(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / D_00239E18;
            func_0062F790(o, ang);
            break;
        }
        func_0062F9B0(o, 0);
        break;
    case 5:
        if (o->unkBD1 != 5) {
            o->unkBD1 = 5;
            o->unkBD2 = 1;
            o->unkBD8[0] = hx;
            o->unkBD8[1] = hy;
        }
        ang[0] = hx + (s16)((f32)(o->ctrl.ly * 0x1800) / 127.0f);
        ang[1] = hy - (s16)((f32)(o->ctrl.lx << 13) / 127.0f);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
        func_0062F790(o, ang);
        break;
    case 6:
        if (o->unkBD1 == 6 && o->unkBD2 != 0) {
            o->unkBD2--;
            o->unkBD8[0] += o->unkBD4[0];
            o->unkBD8[1] += o->unkBD4[1];
            ang[0] = o->unkBD8[0];
            ang[1] = o->unkBD8[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / D_00239E18;
            func_0062F790(o, ang);
            break;
        }
        tgt.y = 0.0f;
        tgt.x = 0.0f;
        tgt.z = 0.0f;
        tgt.y += 170.0f;
        func_0062F740(o, 0x15, &from.x);
        func_00346CD0(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
        if (o->unkBD1 != 6) {
            if (func_00191A70(ang[0]) > func_00191A70(ang[1])) {
                o->unkBD2 = 1.0f + func_00191A70(ang[0] - o->unkBD8[0]) / (6144.0f / rate);
            } else {
                o->unkBD2 = 1.0f + func_00191A70(ang[1] - o->unkBD8[1]) / (8192.0f / rate);
            }
        }
        o->unkBD1 = 6;
        func_0062F790(o, ang);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern DrawObjFull D_00476DD0[];

void func_0062F9B0(DrawObjFull *o, u8 mode) {
    u8 frame[0x120];
    Vec3 v6;
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    DrawObjFull *temp_a0_6;
    DrawObjFull *temp_a0_7;
    DrawObjFull *temp_a1_2;
    DrawObjFull *temp_a2_3;
    ObjModel *temp_a0;
    ObjModel *temp_v0_2;
    ObjModel *temp_v1_7;
    Thing *temp_v0;
    Thing *var_v0;
    f32 *temp_v1_3;
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f0;
    f32 var_f0_2;
    s16 temp_v0_3;
    s16 temp_v1_2;
    s16 temp_v1_5;
    s16 var_a0_2;
    s32 temp_v0_5;
    s32 temp_v1_6;
    s32 var_a0_3;
    s32 var_v0_4;
    s32 var_v1;
    s64 temp_s2;
    s64 temp_s3;
    s64 temp_s4_2;
    s64 temp_v1;
    u16 temp_a0_3;
    u32 var_a0;
    u8 temp_a0_2;
    u8 temp_a2_2;
    u8 var_a1;
    u8 *temp_a0_4;
    u8 *temp_v1_4;

    u8 *temp_v1_8;

    var_a1 = mode;
    temp_f20 = (f32)((D_00306590.unkC == 0) ? 0xC : 6);
    if (D_0023BB98 != 1) {
        goto block_2;
    }
    if (D_0048BF60.unk28 == 0) {
        return;
    }
block_2:
    temp_a0 = o->model;
    if (!(o->unkBA0 & 0x40000000)) {
        goto block_4;
    }
    var_a1 = 0;
block_4:
    if (!(o->unkBA0 & 0x48)) {
        temp_a2_2 = o->type;
        if (temp_a2_2 != 0) {
            if (!((s8)o->unk204[0xD] & 0x18)) {
                goto block_25;
            }
            var_v1 = var_a1 & 0xFF;
            if (temp_a2_2 != 0) {
                goto block_23;
            }
            if (o->unkBE0 != NULL) {
                temp_a0_2 = o->unkB98;
                if (temp_a0_2 == 5) {
                    temp_a0_3 = o->unk212;
                    if (temp_a0_3 == 0x6B) {
                        goto block_21;
                    }
                    if (temp_a0_3 == 0x64) {
                        if (o->unkB9B != 0) {
                            goto block_22;
                        }
                        goto block_25;
                    }
                    goto block_22;
                }
                if (temp_a0_2 == 2) {
                    temp_a0_3 = o->unk212;
                    if (temp_a0_3 == 0x6B) {
                        goto block_21;
                    }
                    if (temp_a0_3 == 0x64) {
                        if (o->unkB9B != 0) {
                            goto block_22;
                        }
                        goto block_25;
                    }
                    goto block_22;
                }
                goto block_22;
            }
            func_0062F930(o);
            return;
        }
        if (o->unk212 != 0x6B) {
            if (!((s8)o->unk204[0xD] & 0x18)) {
                goto block_25;
            }
            var_v1 = var_a1 & 0xFF;
            if (temp_a2_2 != 0) {
                goto block_23;
            }
            if (o->unkBE0 != NULL) {
                temp_a0_2 = o->unkB98;
                if (temp_a0_2 == 5) {
                    temp_a0_3 = o->unk212;
                    if (temp_a0_3 == 0x6B) {
                        goto block_21;
                    }
                    if (temp_a0_3 == 0x64) {
                        if (o->unkB9B != 0) {
                            goto block_22;
                        }
                        goto block_25;
                    }
                    goto block_22;
                }
                if (temp_a0_2 == 2) {
                    temp_a0_3 = o->unk212;
                    if (temp_a0_3 == 0x6B) {
                        goto block_21;
                    }
                    if (temp_a0_3 == 0x64) {
                        if (o->unkB9B != 0) {
                            goto block_22;
                        }
                        goto block_25;
                    }
                    goto block_22;
                }
                goto block_22;
            }
            func_0062F930(o);
            return;
        }
        func_0062F930(o);
        return;
    }
    var_a1 = 0;
    temp_a2_2 = o->type;
    if (temp_a2_2 != 0) {
        if (!((s8)o->unk204[0xD] & 0x18)) {
            goto block_25;
        }
        var_v1 = var_a1 & 0xFF;
        if (temp_a2_2 != 0) {
            goto block_23;
        }
        if (o->unkBE0 != NULL) {
            temp_a0_2 = o->unkB98;
            if (temp_a0_2 == 5) {
                temp_a0_3 = o->unk212;
                if (temp_a0_3 == 0x6B) {
                    goto block_21;
                }
                if (temp_a0_3 == 0x64) {
                    if (o->unkB9B != 0) {
                        goto block_22;
                    }
                    goto block_25;
                }
                goto block_22;
            }
            if (temp_a0_2 == 2) {
                temp_a0_3 = o->unk212;
                if (temp_a0_3 == 0x6B) {
                    goto block_21;
                }
                if (temp_a0_3 == 0x64) {
                    if (o->unkB9B != 0) {
                        goto block_22;
                    }
                    goto block_25;
                }
                goto block_22;
            }
            goto block_22;
        }
        func_0062F930(o);
        return;
    }
    if (o->unk212 != 0x6B) {
        if (!((s8)o->unk204[0xD] & 0x18)) {
            goto block_25;
        }
        var_v1 = var_a1 & 0xFF;
        if (temp_a2_2 != 0) {
            goto block_23;
        }
        if (o->unkBE0 != NULL) {
            temp_a0_2 = o->unkB98;
            if (temp_a0_2 == 5) {
                temp_a0_3 = o->unk212;
                if (temp_a0_3 == 0x6B) {
                    goto block_21;
                }
                if (temp_a0_3 == 0x64) {
                    if (o->unkB9B != 0) {
                        goto block_22;
                    }
                    goto block_25;
                }
                goto block_22;
            }
            if (temp_a0_2 == 2) {
                temp_a0_3 = o->unk212;
                if (temp_a0_3 == 0x6B) {
                    goto block_21;
                }
                if (temp_a0_3 == 0x64) {
                    if (o->unkB9B != 0) {
                        goto block_22;
                    }
                    goto block_25;
                }
                goto block_22;
            }
            goto block_22;
        }
        func_0062F930(o);
        return;
    }
    func_0062F930(o);
    return;
    if (!((s8)o->unk204[0xD] & 0x18)) {
        goto block_25;
    }
    var_v1 = var_a1 & 0xFF;
    if (temp_a2_2 != 0) {
        goto block_23;
    }
    if (o->unkBE0 != NULL) {
        temp_a0_2 = o->unkB98;
        if (temp_a0_2 == 5) {
            temp_a0_3 = o->unk212;
            if (temp_a0_3 == 0x6B) {
                goto block_21;
            }
            if (temp_a0_3 == 0x64) {
                if (o->unkB9B != 0) {
                    goto block_22;
                }
                goto block_25;
            }
            goto block_22;
        }
        if (temp_a0_2 == 2) {
            temp_a0_3 = o->unk212;
            if (temp_a0_3 == 0x6B) {
                goto block_21;
            }
            if (temp_a0_3 == 0x64) {
                if (o->unkB9B != 0) {
                    goto block_22;
                }
                goto block_25;
            }
            goto block_22;
        }
        goto block_22;
    }
    func_0062F930(o);
    return;
    temp_a0_2 = o->unkB98;
    if (temp_a0_2 == 5) {
        temp_a0_3 = o->unk212;
        if (temp_a0_3 == 0x6B) {
            goto block_21;
        }
        if (temp_a0_3 == 0x64) {
            if (o->unkB9B != 0) {
                goto block_22;
            }
            goto block_25;
        }
        goto block_22;
    }
    if (temp_a0_2 == 2) {
        temp_a0_3 = o->unk212;
        if (temp_a0_3 == 0x6B) {
            goto block_21;
        }
        if (temp_a0_3 == 0x64) {
            if (o->unkB9B != 0) {
                goto block_22;
            }
            goto block_25;
        }
        goto block_22;
    }
    goto block_22;
    temp_a0_3 = o->unk212;
    if (temp_a0_3 == 0x6B) {
        goto block_21;
    }
    if (temp_a0_3 == 0x64) {
        if (o->unkB9B != 0) {
            goto block_22;
        }
        goto block_25;
    }
    goto block_22;
    if (o->unkB9B != 0) {
        goto block_22;
    }
    goto block_25;
block_21:
    if (o->unkB9B == 0) {
        return;
    }
block_22:
    var_v1 = var_a1 & 0xFF;
block_23:
    if (var_v1 == 0) {
        goto block_25;
    }
    var_a1 = 0;
    o->unkBD1 = 1;
block_25:
    temp_a0_4 = FIELD(temp_a0, u8 *, 0x874);
    temp_a2_3 = o->unkBE0;
    temp_v1 = (s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(temp_a0_4, f32, 0x110)) / D_00239E18)))) & 0xFFFF));
    temp_s3 = (s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(temp_a0_4, f32, 0x114)) / D_00239E18)))) & 0xFFFF));
    temp_s2 = (s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(temp_a0_4, f32, 0x118)) / D_00239E18)))) & 0xFFFF));
    if (temp_a2_3 == NULL) {
        goto block_29;
    }
    if (temp_a2_3->active == 0) {
        goto block_28;
    }
    var_a0 = var_a1 & 0xFF;
    if (temp_a2_3->model != NULL) {
        goto block_30;
    }
block_28:
    o->unkBE0 = NULL;
block_29:
    var_a0 = var_a1 & 0xFF;
block_30:
    if (var_a0 >= 7) {
        return;
    }
    switch (var_a0) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    }
swNone_0:;
    if (o->unkBD1 == 0) {
        if (o->unkBD1 != 0) {
            return;
        }
        if (o->unkBD2 == 0) {
            return;
        }
        FIELD(frame, s16, 0x118) = (s16)temp_v1;
        FIELD(frame, s16, 0x11A) = (s16)temp_s3;
        FIELD(frame, s16, 0x11C) = (s16)temp_s2;
        func_0062F790(o, (s16 *)(frame + 0x118));
        if (o->unkBD2 != 0) {
            return;
        }
        func_0062F930(o);
        return;
    }
    o->unkBD1 = 0;
    var_a0_2 = 0xA;
    if (D_0048BF60.unk28 == 0) {
        goto block_42;
    }
    if (o->unkB60 <= 0) {
        goto block_40;
    }
    o->unkBD2 = (s16)o->unkB60;
    if (D_00306590.unkC == 0) {
        goto block_38;
    }
    var_a0_3 = o->unkBD2 >> 1;
    if (o->unkBD2 >= 0) {
        var_a0_2 = var_a0_3 + 1;
        goto block_42;
    }
    var_a0_3 = (s32)(o->unkBD2 + 1) >> 1;
    var_a0_2 = var_a0_3 + 1;
    goto block_42;
block_38:
    var_a0_3 = (s32)o->unkBD2;
    var_a0_2 = var_a0_3 + 1;
    goto block_42;
block_40:
    var_a0_2 = 0xA;
block_42:
    o->unkBD2 = var_a0_2;
    if (o->unkBD1 != 0) {
        return;
    }
    if (o->unkBD2 == 0) {
        return;
    }
    FIELD(frame, s16, 0x118) = (s16)temp_v1;
    FIELD(frame, s16, 0x11A) = (s16)temp_s3;
    FIELD(frame, s16, 0x11C) = (s16)temp_s2;
    func_0062F790(o, (s16 *)(frame + 0x118));
    if (o->unkBD2 != 0) {
        return;
    }
    func_0062F930(o);
    return;
swNone_1:;
    temp_v0 = func_0062D700(o, 1, -0x8000, 0, 1000.0f);
    if (o->unkBD1 != 0) {
        goto block_55;
    }
    if (o->unkBD2 == 0) {
        goto block_50;
    }
    func_0062F9B0(o, 0);
    return;
block_50:
    temp_v1_2 = o->unkC30;
    if (temp_v1_2 != 0) {
        o->unkC30 = temp_v1_2 - 1;
        return;
    }
    if (o->unkBE0 != NULL) {
        o->unkBE0 = (DrawObjFull *) temp_v0;
        o->unkBD2 = 1;
        o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
        goto block_55;
    }
    if (temp_v0 == NULL) {
        return;
    }
    o->unkBE0 = (DrawObjFull *) temp_v0;
    o->unkBD2 = 1;
    o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
    goto block_55;
    o->unkC30 = temp_v1_2 - 1;
    return;
block_55:
    temp_a1_2 = o->unkBE0;
    if (temp_a1_2 == NULL) {
        if (o->unkBD2 != 0) {
            temp_a0_6 = o->unkBE0;
            if (temp_a0_6 != NULL) {
                goto block_77;
            }
            o->unkBD1 = 1;
            func_0062F9B0(o, 0);
            return;
        }
        temp_v0_3 = o->unkC30;
        if (temp_v0_3 != 0) {
            goto block_73;
        }
        var_v0 = func_0062D700(o, 1, -0x8000, 1, 1000.0f);
        if (var_v0 != (void *)o->unkBE0) {
            goto block_70;
        }
        var_v0 = func_0062D700(o, 1, -0x8000, 0, 1000.0f);
        o->unkBD1 = 0;
        o->unkBE0 = (DrawObjFull *) var_v0;
        o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
        temp_a0_6 = o->unkBE0;
        if (temp_a0_6 != NULL) {
            goto block_77;
        }
        o->unkBD1 = 1;
        func_0062F9B0(o, 0);
        return;
    }
    temp_v1_3 = FIELD(o->model, f32 *, 0x870);
    FIELD(&v2.x, f32, 0) = FIELD(temp_v1_3, f32, 0x30);
    FIELD(&v2.x, f32, 4) = (f32)FIELD(temp_v1_3, f32, 0x34);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(temp_v1_3, f32, 0x38);
    temp_v0_2 = temp_a1_2->model;
    if (temp_v0_2 != NULL) {
        if (FIELD(temp_v0_2, s32, 0x820) == 0) {
            goto block_61;
        }
        temp_v1_4 = FIELD(((u8 *)&temp_v0_2->unk0[0x820] + (temp_a1_2->unk552 * 4)), u8 *, 0);
        var_f0 = FIELD(temp_v1_4, f32, 0x38);
        FIELD(&v.x, f32, 0) = FIELD(temp_v1_4, f32, 0x30);
        FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v1_4, f32, 0x34);
        goto block_62;
    }
    var_f0 = temp_a1_2->unk38[2];
    FIELD(&v.x, f32, 0) = temp_a1_2->unk38[0];
    FIELD(&v.x, f32, 4) = (f32)temp_a1_2->unk38[1];
    goto block_62;
    if (FIELD(temp_v0_2, s32, 0x820) == 0) {
        goto block_61;
    }
    temp_v1_4 = FIELD(((u8 *)&temp_v0_2->unk0[0x820] + (temp_a1_2->unk552 * 4)), u8 *, 0);
    var_f0 = FIELD(temp_v1_4, f32, 0x38);
    FIELD(&v.x, f32, 0) = FIELD(temp_v1_4, f32, 0x30);
    FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v1_4, f32, 0x34);
    goto block_62;
block_61:
    var_f0 = temp_a1_2->unk38[2];
    FIELD(&v.x, f32, 0) = temp_a1_2->unk38[0];
    FIELD(&v.x, f32, 4) = (f32)temp_a1_2->unk38[1];
block_62:
    FIELD(&v.x, f32, 8) = var_f0;
    v3.x = v.x - v2.x;
    v3.y = v.y - v2.y;
    v3.z = v.z - v2.z;
    temp_s4_2 = (s16)(func_00346C50(&v2.x, &v.x));
    temp_f22 = func_00191690(&v3.x);
    if (func_00191A70((f32)((s16)((((s16)(temp_s4_2)) - o->unk92)))) <= func_00191A70(16384.0f)) {
        goto block_64;
    }
    o->unkBD2 = 0;
    o->unkC30 = 0;
block_64:
    if (temp_f22 <= 1000.0f) {
        if (o->unkBD2 != 0) {
            temp_a0_6 = o->unkBE0;
            if (temp_a0_6 != NULL) {
                goto block_77;
            }
            o->unkBD1 = 1;
            func_0062F9B0(o, 0);
            return;
        }
        temp_v0_3 = o->unkC30;
        if (temp_v0_3 != 0) {
            goto block_73;
        }
        var_v0 = func_0062D700(o, 1, -0x8000, 1, 1000.0f);
        if (var_v0 != (void *)o->unkBE0) {
            goto block_70;
        }
        var_v0 = func_0062D700(o, 1, -0x8000, 0, 1000.0f);
        o->unkBD1 = 0;
        o->unkBE0 = (DrawObjFull *) var_v0;
        o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
        temp_a0_6 = o->unkBE0;
        if (temp_a0_6 != NULL) {
            goto block_77;
        }
        o->unkBD1 = 1;
        func_0062F9B0(o, 0);
        return;
    }
    o->unkBD2 = 0;
    o->unkC30 = 0;
    if (o->unkBD2 != 0) {
        temp_a0_6 = o->unkBE0;
        if (temp_a0_6 != NULL) {
            goto block_77;
        }
        o->unkBD1 = 1;
        func_0062F9B0(o, 0);
        return;
    }
    temp_v0_3 = o->unkC30;
    if (temp_v0_3 != 0) {
        goto block_73;
    }
    var_v0 = func_0062D700(o, 1, -0x8000, 1, 1000.0f);
    if (var_v0 != (void *)o->unkBE0) {
        goto block_70;
    }
    var_v0 = func_0062D700(o, 1, -0x8000, 0, 1000.0f);
    o->unkBD1 = 0;
    o->unkBE0 = (DrawObjFull *) var_v0;
    o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
    temp_a0_6 = o->unkBE0;
    if (temp_a0_6 != NULL) {
        goto block_77;
    }
    o->unkBD1 = 1;
    func_0062F9B0(o, 0);
    return;
block_70:
    if (var_v0 != NULL) {
        o->unkBD1 = 0;
        o->unkBE0 = (DrawObjFull *) var_v0;
        o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
        temp_a0_6 = o->unkBE0;
        if (temp_a0_6 != NULL) {
            goto block_77;
        }
        o->unkBD1 = 1;
        func_0062F9B0(o, 0);
        return;
    }
    var_v0 = func_0062D700(o, 1, -0x8000, 0, 1000.0f);
    o->unkBD1 = 0;
    o->unkBE0 = (DrawObjFull *) var_v0;
    o->unkC30 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x1E) / ((D_00306590.unkC == 0) ? 1 : 2));
    temp_a0_6 = o->unkBE0;
    if (temp_a0_6 != NULL) {
        goto block_77;
    }
    o->unkBD1 = 1;
    func_0062F9B0(o, 0);
    return;
block_73:
    o->unkC30 = (s16)(temp_v0_3 - 1);
    temp_a0_6 = o->unkBE0;
    if (temp_a0_6 != NULL) {
        goto block_77;
    }
    o->unkBD1 = 1;
    func_0062F9B0(o, 0);
    return;
block_77:
    func_0062F740(temp_a0_6, temp_a0_6->unk552, &v5.x);
    func_00190E00((f32 *)(frame + 0x70), FIELD(temp_a0, f32 *, 0x870));
    v6.x = FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0x11C);
    v6.y = FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0x120);
    v6.z = FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0x124);
    func_00191410(&v5.x, (const f32 *)(frame + 0x70));
    v5.x += FIELD((frame + 0xA0), f32, 0);
    v5.y += FIELD((frame + 0xA0), f32, 4);
    v5.z += FIELD((frame + 0xA0), f32, 8);
    func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
    FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
    FIELD(frame, s16, 0x11A) -= (s16)(temp_s3);
    FIELD(frame, s16, 0x11C) = (s16)temp_s2;
    if (o->unkBD1 == 1) {
        o->unkBD1 = 1;
        func_0062F790(o, (s16 *)(frame + 0x118));
        return;
    }
    if (func_00191A70((f32)(FIELD(frame, s16, 0x118) - o->unkBD8[0])) <= func_00191A70((f32)(FIELD(frame, s16, 0x11A) - o->unkBD8[1]))) {
        goto block_80;
    }
    o->unkBD2 = (s16)((s32)(1.0f + (func_00191A70((f32)(FIELD(frame, s16, 0x118) - o->unkBD8[0])) / (6144.0f / temp_f20))));
    o->unkBD1 = 1;
    func_0062F790(o, (s16 *)(frame + 0x118));
    return;
block_80:
    o->unkBD2 = (s16)((s32)(1.0f + (func_00191A70((f32)(FIELD(frame, s16, 0x11A) - o->unkBD8[1])) / (8192.0f / temp_f20))));
    o->unkBD1 = 1;
    func_0062F790(o, (s16 *)(frame + 0x118));
    return;
swNone_2:;
    if (o->unkBD1 != 2) {
        FIELD(&v5.x, f32, 0) = FIELD(D_00477EE8, f32, 0);
        FIELD(&v5.x, f32, 4) = (f32)D_00477EE8[1];
        FIELD(&v5.x, f32, 8) = (f32)D_00477EE8[2];
        v5.y += 170.0f;
        func_0062F740(o, 0x15, &v6.x);
        func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
        FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
        FIELD(frame, s16, 0x11A) -= o->unk92;
        o->unkBD1 = 2;
        return;
    }
    if (o->unkBD2 == 0) {
        FIELD(&v5.x, f32, 0) = FIELD(D_00477EE8, f32, 0);
        FIELD(&v5.x, f32, 4) = (f32)D_00477EE8[1];
        FIELD(&v5.x, f32, 8) = (f32)D_00477EE8[2];
        v5.y += 170.0f;
        func_0062F740(o, 0x15, &v6.x);
        func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
        FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
        FIELD(frame, s16, 0x11A) -= o->unk92;
        o->unkBD1 = 2;
        return;
    }
    o->unkBD2--;
    o->unkBD8[0] += o->unkBD4[0];
    o->unkBD8[1] += o->unkBD4[1];
    FIELD(frame, s16, 0x118) = o->unkBD8[0];
    FIELD(frame, s16, 0x11A) = o->unkBD8[1];
    FIELD(frame, s16, 0x11C) = (s16)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0xF0)) / D_00239E18));
    func_0055C480((DrawObjFull *)o, 0x15, (s16 *)(frame + 0x118));
    return;
    FIELD(&v5.x, f32, 0) = FIELD(D_00477EE8, f32, 0);
    FIELD(&v5.x, f32, 4) = (f32)D_00477EE8[1];
    FIELD(&v5.x, f32, 8) = (f32)D_00477EE8[2];
    v5.y += 170.0f;
    func_0062F740(o, 0x15, &v6.x);
    func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
    FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
    FIELD(frame, s16, 0x11A) -= o->unk92;
    o->unkBD1 = 2;
    return;
swNone_4:;
    temp_v0_5 = o->unkB60;
    if (temp_v0_5 <= 0) {
        if (o->unkB60 == 0) {
            func_0062F9B0(o, 0);
            return;
        }
        temp_v1_6 = o->unkB48;
        if (temp_v1_6 == 1) {
            goto block_98;
        }
        if (temp_v1_6 == 0) {
            FIELD(&v5.x, f32, 0) = o->unkB54[0];
            FIELD(&v5.x, f32, 4) = (f32)o->unkB54[1];
            FIELD(&v5.x, f32, 8) = (f32)o->unkB54[2];
            goto block_99;
        }
        goto block_99;
    }
    o->unkBD2 = (s16)temp_v0_5;
    if (D_00306590.unkC == 0) {
        goto block_91;
    }
    temp_v1_5 = o->unkBD2;
    var_v0_4 = temp_v1_5 >> 1;
    if (temp_v1_5 >= 0) {
        o->unkBD2 = var_v0_4 + 1;
        o->unkBD1 = 4;
        if (o->unkB60 == 0) {
            func_0062F9B0(o, 0);
            return;
        }
        temp_v1_6 = o->unkB48;
        if (temp_v1_6 == 1) {
            goto block_98;
        }
        if (temp_v1_6 == 0) {
            FIELD(&v5.x, f32, 0) = o->unkB54[0];
            FIELD(&v5.x, f32, 4) = (f32)o->unkB54[1];
            FIELD(&v5.x, f32, 8) = (f32)o->unkB54[2];
            goto block_99;
        }
        goto block_99;
    }
    var_v0_4 = (s32)(temp_v1_5 + 1) >> 1;
    o->unkBD2 = var_v0_4 + 1;
    o->unkBD1 = 4;
    if (o->unkB60 == 0) {
        func_0062F9B0(o, 0);
        return;
    }
    temp_v1_6 = o->unkB48;
    if (temp_v1_6 == 1) {
        goto block_98;
    }
    if (temp_v1_6 == 0) {
        FIELD(&v5.x, f32, 0) = o->unkB54[0];
        FIELD(&v5.x, f32, 4) = (f32)o->unkB54[1];
        FIELD(&v5.x, f32, 8) = (f32)o->unkB54[2];
        goto block_99;
    }
    goto block_99;
block_91:
    var_v0_4 = (s32)o->unkBD2;
    o->unkBD2 = var_v0_4 + 1;
    o->unkBD1 = 4;
    if (o->unkB60 == 0) {
        func_0062F9B0(o, 0);
        return;
    }
    temp_v1_6 = o->unkB48;
    if (temp_v1_6 == 1) {
        goto block_98;
    }
    if (temp_v1_6 == 0) {
        FIELD(&v5.x, f32, 0) = o->unkB54[0];
        FIELD(&v5.x, f32, 4) = (f32)o->unkB54[1];
        FIELD(&v5.x, f32, 8) = (f32)o->unkB54[2];
        goto block_99;
    }
    goto block_99;
    FIELD(&v5.x, f32, 0) = o->unkB54[0];
    FIELD(&v5.x, f32, 4) = (f32)o->unkB54[1];
    FIELD(&v5.x, f32, 8) = (f32)o->unkB54[2];
    goto block_99;
block_98:
    func_0062F740(o->unkB4C, 0, &v4.x);
    func_0062F740(o->unkB4C, 2, &v5.x);
    v5.y = v4.y + (f32)o->unkB50;
block_99:
    func_0062F740(o, 0x15, &v6.x);
    func_00190E00((f32 *)(frame + 0x70), FIELD(temp_a0, f32 *, 0x870));
    func_00191410(&v6.x, (const f32 *)(frame + 0x70));
    v6.x += FIELD((frame + 0xA0), f32, 0);
    v6.y += FIELD((frame + 0xA0), f32, 4);
    v6.z += FIELD((frame + 0xA0), f32, 8);
    func_00191410(&v5.x, (const f32 *)(frame + 0x70));
    v5.x += FIELD((frame + 0xA0), f32, 0);
    v5.y += FIELD((frame + 0xA0), f32, 4);
    v5.z += FIELD((frame + 0xA0), f32, 8);
    func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
    FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
    FIELD(frame, s16, 0x11A) -= ((s16)((s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0x114)) / D_00239E18)))) & 0xFFFF;
    FIELD(frame, s16, 0x11C) = (s16)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0x118)) / D_00239E18));
    func_0062F790(o, (s16 *)(frame + 0x118));
    return;
    func_0062F9B0(o, 0);
    return;
swNone_5:;
    if (o->unkBD1 == 5) {
        FIELD(frame, s16, 0x118) = ((s16)(temp_v1)) + ((s16)((s32)((f32)(o->ctrl.ly * 0x1800) / 127.0f)));
        FIELD(frame, s16, 0x11A) = ((s16)(temp_s3)) - ((s16)((s32)((f32)(o->ctrl.lx << 0xD) / 127.0f)));
        FIELD(frame, s16, 0x11C) = (s16)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0xF0)) / D_00239E18));
        func_0062F790(o, (s16 *)(frame + 0x118));
        return;
    }
    o->unkBD1 = 5;
    o->unkBD2 = 1;
    o->unkBD8[0] = (s16)temp_v1;
    o->unkBD8[1] = (s16)temp_s3;
    FIELD(frame, s16, 0x118) = ((s16)(temp_v1)) + ((s16)((s32)((f32)(o->ctrl.ly * 0x1800) / 127.0f)));
    FIELD(frame, s16, 0x11A) = ((s16)(temp_s3)) - ((s16)((s32)((f32)(o->ctrl.lx << 0xD) / 127.0f)));
    FIELD(frame, s16, 0x11C) = (s16)(s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x874), f32, 0xF0)) / D_00239E18));
    func_0062F790(o, (s16 *)(frame + 0x118));
    return;
swNone_6:;
    if (o->unkFAB != 0) {
        temp_a0_7 = &D_00476DD0[D_0048BF60.unk1D];
        if (temp_a0_7 != NULL) {
            temp_v1_7 = temp_a0_7->model;
            if (temp_v1_7 != NULL) {
                if (FIELD(temp_v1_7, s32, 0x820) == 0) {
                    goto block_113;
                }
                temp_v1_8 = FIELD(temp_v1_7, u8 *, 0x874);
                var_f0_2 = FIELD(temp_v1_8, f32, 0x38);
                FIELD(&v5.x, f32, 0) = FIELD(temp_v1_8, f32, 0x30);
                FIELD(&v5.x, f32, 4) = (f32)FIELD(temp_v1_8, f32, 0x34);
                goto block_114;
            }
            var_f0_2 = temp_a0_7->unk38[2];
            FIELD(&v5.x, f32, 0) = temp_a0_7->unk38[0];
            FIELD(&v5.x, f32, 4) = (f32)temp_a0_7->unk38[1];
            goto block_114;
        }
        o->unkBD1 = 1;
        func_0062F9B0(o, 0);
        goto block_115;
    }
    func_0062F9B0(o, 0);
    return;
    temp_a0_7 = &D_00476DD0[D_0048BF60.unk1D];
    if (temp_a0_7 != NULL) {
        temp_v1_7 = temp_a0_7->model;
        if (temp_v1_7 != NULL) {
            if (FIELD(temp_v1_7, s32, 0x820) == 0) {
                goto block_113;
            }
            temp_v1_8 = FIELD(temp_v1_7, u8 *, 0x874);
            var_f0_2 = FIELD(temp_v1_8, f32, 0x38);
            FIELD(&v5.x, f32, 0) = FIELD(temp_v1_8, f32, 0x30);
            FIELD(&v5.x, f32, 4) = (f32)FIELD(temp_v1_8, f32, 0x34);
            goto block_114;
        }
        var_f0_2 = temp_a0_7->unk38[2];
        FIELD(&v5.x, f32, 0) = temp_a0_7->unk38[0];
        FIELD(&v5.x, f32, 4) = (f32)temp_a0_7->unk38[1];
        goto block_114;
    }
    o->unkBD1 = 1;
    func_0062F9B0(o, 0);
    goto block_115;
    temp_v1_7 = temp_a0_7->model;
    if (temp_v1_7 != NULL) {
        if (FIELD(temp_v1_7, s32, 0x820) == 0) {
            goto block_113;
        }
        temp_v1_8 = FIELD(temp_v1_7, u8 *, 0x874);
        var_f0_2 = FIELD(temp_v1_8, f32, 0x38);
        FIELD(&v5.x, f32, 0) = FIELD(temp_v1_8, f32, 0x30);
        FIELD(&v5.x, f32, 4) = (f32)FIELD(temp_v1_8, f32, 0x34);
        goto block_114;
    }
    var_f0_2 = temp_a0_7->unk38[2];
    FIELD(&v5.x, f32, 0) = temp_a0_7->unk38[0];
    FIELD(&v5.x, f32, 4) = (f32)temp_a0_7->unk38[1];
    goto block_114;
    if (FIELD(temp_v1_7, s32, 0x820) == 0) {
        goto block_113;
    }
    temp_v1_8 = FIELD(temp_v1_7, u8 *, 0x874);
    var_f0_2 = FIELD(temp_v1_8, f32, 0x38);
    FIELD(&v5.x, f32, 0) = FIELD(temp_v1_8, f32, 0x30);
    FIELD(&v5.x, f32, 4) = (f32)FIELD(temp_v1_8, f32, 0x34);
    goto block_114;
block_113:
    var_f0_2 = temp_a0_7->unk38[2];
    FIELD(&v5.x, f32, 0) = temp_a0_7->unk38[0];
    FIELD(&v5.x, f32, 4) = (f32)temp_a0_7->unk38[1];
block_114:
    FIELD(&v5.x, f32, 8) = var_f0_2;
block_115:
    func_0062F740(o, 0x15, &v6.x);
    func_00346CD0((s16 *)((s16 *) (frame + 0x118)), &v6.x, &v5.x);
    FIELD(frame, s16, 0x118) = -FIELD(frame, s16, 0x118);
    FIELD(frame, s16, 0x11A) -= o->unk92;
    if (o->unkBD1 == 6) {
        o->unkBD1 = 6;
        func_0062F790(o, (s16 *)(frame + 0x118));
        return;
    }
    o->unkBD2 = 0xA;
    o->unkBD1 = 6;
    func_0062F790(o, (s16 *)(frame + 0x118));
    return;
}
#endif
#endif

void func_00633C10(DrawObjFull *o, s32 flags);
void func_00633C60(DrawObjFull *o, s32 flags);

void func_00633BC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00633BC0(DrawObjFull *o) {
    s32 f = o->unkBA4;

    if (f & 0x4000) {
        func_00633C10(o, f);
        return;
    }
    if (f & 0x8000) {
        func_00633C60(o, f);
    }
}
#endif

#include "vu0.h"
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* Moves a character by its velocity (0x4E4, in its own frame: through its rotation and its
   x/z scale, times its speed factor). */
void func_0062CA30(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_0062CA30(DrawObjFull *o) {
    f32 s[16];
    f32 m[16];
    f32 v[4];

    func_0018F7C0(m);
    func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)m);
    if (!(o->unk54A & 8)) {
        func_0018F830(o->unkB4[0], 1.0f, o->unkB4[2], s);
        func_00190CD0(m, s);
    }
    o->unk54A &= ~8;
    func_001913A0(v, (f32 *)o->unk4E4, m);
    v[0] *= o->unkF0;
    v[1] *= o->unkF0;
    v[2] *= o->unkF0;
    o->unk38[0] += v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}
#endif

void func_005C5A90(DrawObjFull *o, s32 a);
void func_00635920(DrawObjFull *o);

#ifndef VERSION_F2
void func_00637C60(DrawObjFull *o) {
    s32 f;

    if ((o->unkBA4 & 0x80) && (o->unkBA0 & GAME(0x1A0, 0x160))) {
        o->unkBA0 |= GAME(0x1160, 0x4001C0);
    }
    if (o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    f = o->unkBA0;
    if (!(f & 0x40)) {
        return;
    }
    if (f & 0x1000) {
        o->visible = 0;
        return;
    }
    o->visible = 1;
    if (o->act[0] != 4 || o->act[1] != 1) {
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00637C60(DrawObjFull *p) {
    s32 temp_a0_2;

    if (p->unkBA4 & 0x80) {
        if (p->unkBA0 & 0x160) {
            p->unkBA0 |= 0x4001C0;
        }
    }
    if ((p->unk1E2 == D_00306590.unk1C) && (temp_a0_2 = p->unkBA0, ((temp_a0_2 & 0x80) != 0))) {
        if (temp_a0_2 & 0x400000) {
            p->visible = 0;
            return;
        }
        p->visible = 1;
        if ((p->act[0] != 4) || (p->act[1] != 1)) {
            func_005C5A90(p, 0);
            p->unk54F = 0xA0;
            p->act[0] = 4;
            p->act[1] = 1;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
        }
    }
}
#endif

/* The character's expression (its face's motion table, by kind or NPC model). */
extern u8 D_0023ABA0[8];        /* per character kind */
extern u8 D_0023ABA8[8];        /* (the zombie forms) */
extern u8 D_006DB4FF[];         /* per NPC model (from 1) */
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_006DB880[];

/* A bone link: bone's link kind (0 0xC8, 1 0xD0, 2 0xCC) to parent (0xFF none). */
typedef struct {
    u8 bone;
    u8 kind;
    u8 parent;
} BoneLink;

/* Links the face's bones (a list ended by 0xFF) to their parents. */
void func_005E9CF0(void *bones, void *face, u8 n) {
    u8 **b = bones;
    BoneLink *l = face;
    u8 *p;

    for (; l->bone != 0xFF; l++) {
        if (l->parent == 0xFF) {
            p = NULL;
        } else {
            p = b[l->parent];
        }
        switch (l->kind) {
        case 0:
            *(u8 **)(b[l->bone] + 0xC8) = p;
            break;
        case 1:
            *(u8 **)(b[l->bone] + 0xD0) = p;
            break;
        case 2:
            *(u8 **)(b[l->bone] + 0xCC) = p;
            break;
        }
    }
}

void func_005E9220(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005E9220(DrawObjFull *o) {
    u8 n;

    if (o->active == 0 || o->visible == 0 || (o->unk54A & 0x40)) {
        return;
    }
    switch (o->type) {
    case 0:
        if (o->unkBB4 == 0) {
            if (o->unk54D == 1) {
                n = D_0023ABA8[o->unkB98];
            } else if (o->costume == 0) {
                n = D_0023ABA0[o->unkB98];
            } else {
                return;
            }
        } else {
            n = D_006DB4FF[o->unkBB4];
        }
        break;
    case 1:
        if (o->unk54D == 1) {
            n = D_006DB5E0[o->unkBB4];
        } else {
            n = D_006DB500[o->unkBB4];
        }
        break;
    default:
        return;
    }
    if (n != 0xFF) {
        func_005E9CF0((u8 *)o->model + 0x820, D_006DB880[n], n);
    }
}
#endif

/* An eye (or a pair of them) of a face: a chain of bones turned to look at a point ahead. */
typedef struct {
    u16 bones;          /* 0x0: D_006DB730's (first bone, end) */
    u16 flags;          /* 0x2: 1: clamp every bone, not just the first */
    s16 aim;            /* 0x4: D_006DB780: how far ahead */
    s16 pos;            /* 0x6: D_006DB790: the point, in the head's frame */
    s16 reach;          /* 0x8: D_006DB850: the head sphere's radius per bone */
    s16 ofs;            /* 0xA: D_006DB740 (-1: none) */
    s16 lim;            /* 0xC: D_006DB7D0: the turn's limits (-1: none) */
    s16 decay;          /* 0xE: D_0023ABB0 */
    s16 pull;           /* 0x10: D_006DB7C0 */
} EyeDef;

extern s16 D_006DB6C0[][4];     /* per face: its eyes, -1 ended */
extern EyeDef D_006DB6E0[];
extern u16 D_006DB730[][2];
extern f32 D_006DB740[][3];
extern f32 D_006DB780[];
extern f32 D_006DB790[][3];
extern f32 D_006DB7C0[];
extern f32 D_006DB7D0[][6];
extern f32 D_006DB850[][2];
void func_001918A0(f32 *dst, const f32 *src);
extern f32 D_0023ABB0[2];
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
void func_0018FAB0(f32 *out, const f32 *m);
f32 func_00191B50(f32 y, f32 x);
f32 func_00341860(f32 x);
void func_00192BE0(FlBone *b, f32 *parent);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* How far p lies inside a sphere of radius r about c along the direction dir: when it is (or
   is behind it), out is the push along dir (dot + r) and 1. */
s32 func_006BDDF0(f32 *p, f32 *c, f32 *dir, f32 *out, f32 r) {
    f32 t[3];
    f32 n[3];
    f32 dot;

    func_00340560(t, c, p);
    func_001918A0(n, dir);
    func_00191750(n);
    dot = func_001917C0(n, t);
    if (dot <= 0.0f && !(-dot <= r)) {
        return 0;
    }
    dot += r;
    func_003405D0(dot, out, n);
    return 1;
}

/* Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its
   motion and drifting (0xE58), within its limits. */
void func_005E9600(DrawObjFull *o, u8 n);
#ifdef NON_MATCHING   /* stack layout and register allocation; logic follows the asm */
void func_005E9600(DrawObjFull *o, u8 n) {
    f32 m[16];
    f32 pm[16];
    f32 hm[16];
    EyeDef *defs[4];
    f32 wpos[3];
    f32 v[3];
    f32 y[3];
    f32 x[3];
    f32 out[3];
    f32 c[3];
    f32 d[3];
    f32 a[3];
    f32 tgt[3];
    f32 pos[3];
    f32 dir[3];
    s16 *l;
    s16 i;
    s16 cnt;
    s16 k;
    s16 j;
    s16 b;
    u16 first;
    s32 end;
    FlBone **bones;
    FlBone **bp;
    EyeDef **dp;
    f32 *e;
    s32 count;
    f32 rx;
    f32 ry;
    u8 *eyes;

    l = D_006DB6C0[n];
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (*l == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[*l++];
        cnt++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    func_00190ED0(hm, bones[0x15]->world[0]);
    for (k = 0; k < count; k++) {
        if (defs[k]->ofs != -1) {
            func_001918A0(c, D_006DB740[defs[k]->ofs]);
            func_00191410(c, OBJ_BONES(o)[0xA]->world[0]);
        }
        dp = &defs[k];
        a[0] = 0.0f;
        a[1] = D_006DB780[(*dp)->aim];
        a[2] = 0.0f;
        v[0] = D_006DB790[(*dp)->pos][0];
        v[1] = D_006DB790[(*dp)->pos][1];
        v[2] = D_006DB790[(*dp)->pos][2];
        func_00191410(v, hm);
        func_003404F0(a, a, v);
        eyes = (u8 *)o + k * 0x48;
        first = D_006DB730[(*dp)->bones][0];
        end = D_006DB730[(*dp)->bones][1];
        for (j = 0, b = first; b < end; b++, j++) {
            bp = &bones[b];
            func_0018FAB0(pos, (*bp)->world[0]);
            func_0018FAB0(v, (*bp)->local[0]);
            if (j == 0) {
                func_00190ED0(pm, hm);
            } else {
                func_00190C50(m, (*bp)->parent->local[0], pm);
                func_00190ED0(pm, m);
            }
            func_00191410(v, pm);
            func_003404F0(wpos, &pm[12], v);
            v[1] = -10.0f;
            v[2] = 0.0f;
            v[0] = 0.0f;
            func_001913A0(dir, v, (*bp)->world[0]);
            func_00340410(d, pos, wpos);
            func_003405D0(D_006DB7C0[(*dp)->pull], d, d);
            func_003404F0(dir, dir, d);
            func_00191820(x, dir, a);
            func_00191820(y, x, dir);
            func_00191750(y);
            func_003405D0(func_001917C0(y, a), y, y);
            e = (f32 *)(eyes + GAME(0xE58, 0xE68) + j * 0x24);
            func_003404F0(e, e, y);
            func_003404F0(dir, dir, e);
            func_003404F0(tgt, wpos, dir);
            func_00190E00(m, pm);
            if ((*dp)->ofs == -1) {
                d[0] = -dir[0];
                d[1] = -dir[1];
                d[2] = -dir[2];
                func_00191410(d, m);
                func_00191750(d);
            } else {
                if (func_006BDDF0(tgt, bones[0x15]->world[3], c, out,
                                  D_006DB850[(*dp)->reach][j])) {
                    func_003404F0(tgt, tgt, out);
                }
                func_00340410(d, wpos, tgt);
                func_00191410(d, m);
                func_00191750(d);
            }
            if ((j == 0 || ((*dp)->flags & 1)) && (*dp)->lim != -1) {
                f32 *lim = D_006DB7D0[(*dp)->lim];

                if (d[0] < lim[0]) {
                    d[0] = lim[0];
                } else if (!(d[0] <= lim[1])) {
                    d[0] = lim[1];
                }
                if (d[1] < lim[2]) {
                    d[1] = lim[2];
                } else if (!(d[1] <= lim[3])) {
                    d[1] = lim[3];
                }
                if (d[2] < lim[4]) {
                    d[2] = lim[4];
                } else if (!(d[2] <= lim[5])) {
                    d[2] = lim[5];
                }
            }
            ry = func_00191B50(d[2], d[1]);
            rx = func_00191B50(-d[0], func_00341860(d[1] * d[1] + d[2] * d[2]));
            func_0018F7C0(m);
            func_0018FC10(rx, m);
            func_0018FAD0(ry, m);
            func_001918A0((*bp)->local[0], &m[0]);
            func_001918A0((*bp)->local[1], &m[4]);
            func_001918A0((*bp)->local[2], &m[8]);
            func_003405D0(D_0023ABB0[(*dp)->decay], e, e);
        }
    }
    func_00192BE0(bones[first], hm);
}
#endif

/* A capsule (a segment and its radius), as func_005E9DA0 builds a matrix for. */
typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

extern s8 D_0023ABE8[8];        /* Cindy's: the four bones the pairs hang from, then the four */
extern s8 D_0023ABF0[8];        /* (her zombie form) */
extern f32 D_006DB8A0[2][3];    /* where the pairs hang, from the bones */
extern f32 D_00239E98;          /* how far the first of a pair hangs */
extern f32 D_00239E9C;          /* and the second */
/* A capsule ready for tests: the segment, its radius, direction and middle, and a sphere about
   the middle that holds it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

extern f32 D_00239E88;          /* how close to the axis counts as on it */
void func_001918A0(f32 *dst, const f32 *src);

void func_005E9DA0(Capsule *c, CapsuleInfo *out) {
    func_001918A0(out->p0, c->p0);
    func_001918A0(out->p1, c->p1);
    out->r = c->r;
    out->dir[0] = c->p1[0] - c->p0[0];
    out->dir[1] = c->p1[1] - c->p0[1];
    out->dir[2] = c->p1[2] - c->p0[2];
    out->mid[0] = 0.5f * (c->p0[0] + c->p1[0]);
    out->mid[1] = 0.5f * (c->p0[1] + c->p1[1]);
    out->mid[2] = 0.5f * (c->p0[2] + c->p1[2]);
    out->bound = func_001916E0(c->p0, out->mid);
    out->bound += c->r;
}

/* Whether spheres (a, ra) and (b, rb) touch. */
u8 func_005E9E80(f32 *a, f32 *b, f32 ra, f32 rb) {
    f32 r = ra + rb;
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    if (dx * dx + dy * dy + dz * dz <= r * r) {
        return 1;
    }
    return 0;
}

/* Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to
   (c's radius from its axis, or from the end it is past). */
s32 func_005E9EE0(f32 *p, CapsuleInfo *c, f32 *out, f32 r);
#ifdef NON_MATCHING   /* register allocation (radius and distance swap f20/f21) */
s32 func_005E9EE0(f32 *p, CapsuleInfo *c, f32 *out, f32 r) {
    f32 dist;
    f32 n[3];
    f32 t[3];
    f32 u[3];
    f32 w[3];
    f32 q[3];
    f32 e[3];
    u8 hit;

    hit = func_005E9E80(p, c->mid, r, c->bound);
    if (!hit) {
        return 0;
    }
    func_001918A0(n, c->dir);
    t[0] = c->p0[0] - p[0];
    t[1] = c->p0[1] - p[1];
    t[2] = c->p0[2] - p[2];
    func_00191820(u, n, t);
    func_00191820(w, n, u);
    func_00191750(w);
    dist = func_001917C0(w, t);
    r += c->r;
    if (!(func_00191A70(dist) <= r)) {
        return 0;
    }
    u[0] = dist * w[0];
    u[1] = dist * w[1];
    u[2] = dist * w[2];
    q[0] = p[0] + u[0];
    q[1] = p[1] + u[1];
    q[2] = p[2] + u[2];
    t[0] = q[0] - c->p0[0];
    t[1] = q[1] - c->p0[1];
    t[2] = q[2] - c->p0[2];
    if (func_001917C0(t, n) < 0.0f) {
        if (!(func_001916E0(c->p0, p) <= r)) {
            return 0;
        }
        t[0] = p[0] - c->p0[0];
        t[1] = p[1] - c->p0[1];
        t[2] = p[2] - c->p0[2];
        func_00191750(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p0[0] + t[0];
        out[1] = c->p0[1] + t[1];
        out[2] = c->p0[2] + t[2];
        return 1;
    }
    t[0] = q[0] - c->p1[0];
    t[1] = q[1] - c->p1[1];
    t[2] = q[2] - c->p1[2];
    n[0] = -n[0];
    n[1] = -n[1];
    n[2] = -n[2];
    if (func_001917C0(t, n) < 0.0f) {
        if (!(func_001916E0(c->p1, p) <= r)) {
            return 0;
        }
        t[0] = p[0] - c->p1[0];
        t[1] = p[1] - c->p1[1];
        t[2] = p[2] - c->p1[2];
        func_00191750(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p1[0] + t[0];
        out[1] = c->p1[1] + t[1];
        out[2] = c->p1[2] + t[2];
        return 1;
    }
    if (func_00191A70(dist) < D_00239E88) {
        /* On the axis: any direction across it will do. */
        func_001918A0(e, q);
        e[0] += 5.0f;
        t[0] = e[0] - c->p1[0];
        t[1] = e[1] - c->p1[1];
        t[2] = e[2] - c->p1[2];
        func_00191820(u, t, n);
        if (func_001917C0(u, u) < D_00239E88) {
            q[1] += 5.0f;
            t[0] = e[0] - c->p1[0];
            t[1] = e[1] - c->p1[1];
            t[2] = e[2] - c->p1[2];
            func_00191820(u, t, n);
        }
        func_00191820(t, u, n);
        func_00191750(t);
    } else {
        t[0] = p[0] - q[0];
        t[1] = p[1] - q[1];
        t[2] = p[2] - q[2];
        func_00191750(t);
    }
    t[0] *= c->r;
    t[1] *= c->r;
    t[2] *= c->r;
    out[0] = q[0] + t[0];
    out[1] = q[1] + t[1];
    out[2] = q[2] + t[2];
    return 1;
}
#endif

/* Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on
   bones 0 and 2 toward the matching points on the other one, and kept out of the capsules
   between bones 0-1 and 2-3. */
void func_005EA470(DrawObjFull *o);
#ifdef NON_MATCHING   /* register allocation (the original spills bone 2 to the stack) */
void func_005EA470(DrawObjFull *o) {
    f32 d[3];
    f32 v[3];
    FlBone *a[4];
    FlBone *b[4];
    f32 p[4][3];
    Capsule cap;
    CapsuleInfo m0;
    CapsuleInfo m1;
    s32 i;
    s8 *ids;
    s32 j;

    if (o->unkB98 == 7 && o->costume == 0 && o->unkBB4 == 0) {
        ids = D_0023ABE8;
        if (o->unk54D == 1) {
            ids = D_0023ABF0;
        }
        for (i = 0; i < 4; i++) {
            a[i] = ((FlBone **)((Slot1468 *)o->model)->unk820)[ids[i]];
            b[i] = ((FlBone **)((Slot1468 *)o->model)->unk820)[ids[i + 4]];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                func_001913A0(p[j + i * 2], D_006DB8A0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.r = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        func_001918A0(cap.p0, a[0]->world[3]);
        func_001918A0(cap.p1, a[1]->world[3]);
        func_005E9DA0(&cap, &m0);
        func_001918A0(cap.p0, a[2]->world[3]);
        func_001918A0(cap.p1, a[3]->world[3]);
        func_005E9DA0(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            func_00191750(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            func_00190ED0(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (func_005E9EE0(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            func_00190ED0(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (func_005E9EE0(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
#endif

extern void *D_006DB890[];      /* the faces' other links (by the same number) */

/* Sets up the character's face for its expression table (as func_005E9220, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */
void func_005E9390(DrawObjFull *o);
#ifdef NON_MATCHING   /* the early returns' branch layout */
#ifndef VERSION_F2
void func_005E9390(DrawObjFull *o) {
    u8 n;
    u8 k;

    if (o->active != 0 && o->visible != 0 && !(o->unk54A & 0x40)) {
        if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
            k = 0;
            switch (o->unkFAC) {
            case 0:
            case 1:
            case 3:
                k = 0;
                break;
            case 4:
                break;
            default:
                k = 0xFF;
                break;
            }
        } else {
            k = o->type;
        }
        switch (k) {
        case 0:
            k = 1;
            if (o->unkBB4 == 0) {
                k = (o->unk54D == 1) ? 3 : 0;
            }
            switch (k) {
            case 0:
                func_005EA470(o);
                n = D_0023ABA0[o->unkB98];
                if (n == 0xFF || o->costume != 0) {
                    return;
                }
                break;
            case 1:
                n = D_006DB500[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            case 3:
                func_005EA470(o);
                n = D_0023ABA8[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            case 4:
                n = D_006DB5E0[o->unkB98];
                if (n == 0xFF) {
                    return;
                }
                break;
            }
            break;
        case 1:
            if (o->unk54D == 1) {
                n = D_006DB5E0[o->unkBB4];
            } else {
                n = D_006DB500[o->unkBB4];
            }
            if (n == 0xFF) {
                return;
            }
            break;
        default:
            return;
        }
        func_005E9600(o, n);
        func_005E9CF0((u8 *)o->model + 0x820, D_006DB890[n], n);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005E9390(DrawObjFull *o) {
    s32 var_v1_2;
    u8 var_s0;

    u8 var_v1;

    if ((o->active != 0) && (o->visible != 0) && !(o->unk54A & 0x40)) {
        if ((D_0023BB98 == 1) && (D_0048BF60.unk28 == 0)) {
            var_v1 = 0;
            switch (o->unkFAC) {
            default:
                var_v1 = 0xFF;
                break;
            case 0:
            case 1:
            case 3:
                var_v1 = 0;
            case 4:
                break;
            }
        } else {
            var_v1 = o->type;
        }
        switch ((var_v1 & 0xFF)) {
        case 0:
            var_v1_2 = 1 & 0xFF;
            if (o->unkBB4 == 0) {
                var_v1_2 = 0;
                if (o->unk54D == 1) {
                    var_v1_2 = 3;
                }
            }
            switch ((var_v1_2 & 0xFF)) {
            case 0:
                if ((o->unkB98 == 7) && (o->costume == 0)) {
                    func_005EA470(o);
                }
                var_s0 = D_0023ABA0[o->unkB98];
                if ((var_s0 != 0xFF) && (o->costume == 0)) {
block_51:
                    func_005E9600(o, var_s0);
                    func_005E9CF0(&o->model->unk0[0x820], D_006DB890[var_s0 & 0xFF], var_s0);
                }
                break;
            case 1:
                if (o->unkB98 == 0xCF) {
                    func_005EA470(o);
                }
                var_s0 = D_006DB500[o->unkB98];
                if (var_s0 != 0xFF) {
                    goto block_51;
                }
                break;
            case 3:
                if ((o->unkB98 == 7) && (o->costume == 0)) {
                    func_005EA470(o);
                }
                var_s0 = D_0023ABA8[o->unkB98];
                if (var_s0 != 0xFF) {
                    goto block_51;
                }
                break;
            case 4:
                if (o->unkB98 == 0xCF) {
                    func_005EA470(o);
                }
                var_s0 = D_006DB5E0[o->unkB98];
                if (var_s0 != 0xFF) {
                    goto block_51;
                }
                break;
            }
            break;
        case 1:
            if (o->unkBB4 == 0xCF) {
                func_005EA470(o);
            }
            if (o->unk54D == 1) {
                var_s0 = D_006DB5E0[o->unkBB4];
                if (var_s0 != 0xFF) {
                    goto block_51;
                }
            } else {
                var_s0 = D_006DB500[o->unkBB4];
                if (var_s0 != 0xFF) {
                    goto block_51;
                }
            }
            break;
        }
    }
}
#endif
#endif

#include "zone.h"

extern u8 D_00470090[0x6D40];
s32 func_00340940(Zone *z, s32 *xz, s32 n);
void func_005910F0(Zone *z);

/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on. */
void func_005516D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005516D0(DrawObjFull *o) {
    s32 xz[2];
    Zone *z;
    f32 top;
    f32 y;
    s32 hit;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    xz[0] = o->unk38[0];
    xz[1] = o->unk38[2];
    for (; z != NULL; z = z->next) {
        if (z->kind != 0x85) {
            continue;
        }
        if (D_00470090[GAME(0x4731, 0x4F41) + z->u.def[0x10] * 0x60] != 2 || func_00340940(z, xz, 4) != 1) {
            continue;
        }
        top = z->top;
        y = o->unk38[1];
        hit = 0;
        if (!(top <= y)) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (!(z->bottom < y)) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            z->who = o;
            func_005910F0(z);
        }
    }
}
#endif

#include "item.h"

s32 func_00340DB0(Zone *z, s32 *xz, s32 n, f32 r);
s32 func_005924E0(Zone *z, DrawObjFull *o);
s32 func_0067E9C0(DrawObjFull *o, u8 item);

/* (Item zones, kind 0x81) whether o sets the zone off: anyone but a player does; a player
   when func_0067E9C0 says so for the zone's item. */
s32 func_005953D0(Zone *z, DrawObjFull *o) {
    if (o->type != 0) {
        return 1;
    }
    return func_0067E9C0(o, ((ItemObj *)z->u.def)->index) != 0;
}

/* Sets off the trigger zone (the lowest unk32 of those it is in, within 200 below to its
   bottom) that who of the given kind (0 player, 2 ...) at pos sets off; r is the reach for
   the round ones (0x80, 0x81). */
void func_005ABBE0(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
#ifdef NON_MATCHING   /* close: s-register choices; one store through a pointer */
#ifndef VERSION_F2
void func_005ABBE0(f32 r, f32 *pos, DrawObjFull *o, s32 kind) {
    u8 k = kind;
    s32 xz[2];
    s32 oxz[2];
    Zone *best = NULL;
    Zone *z = D_0023BD90;
    u8 *slot = &o->unkC82;
    f32 *ox = &o->unk38[0];
    f32 *oz = &o->unk38[2];
    s32 hit;
    f32 top;
    f32 y;

    xz[0] = pos[0];
    xz[1] = pos[2];
    while (z != NULL) {
        if (!z->on) {
            z = z->next;
            continue;
        }
        if (z->unk3D) {
            z = z->next;
            continue;
        }
        switch (z->unk31) {
        case 4:
            if (k == 0 || k == 2 || k == 5 || k == 6 || k == 4) {
                break;
            }
            z = z->next;
            continue;
        case 2:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            if (z->unk48 != D_003967D0[*slot].unk6) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (k == 2 || k == 6) {
                if (D_003967D0[*slot].unk6 >= 0x19E && D_003967D0[*slot].unk6 < 0x1A2) {
                    break;
                }
            }
            z = z->next;
            continue;
        default:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            break;
        }
        switch (z->kind) {
        case 2:
            if (FIELD(z, s32, 0x58) != 2 && D_00470090[0x4731 + z->u.id * 0x60] != 0) {
                z = z->next;
                continue;
            }
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (!func_005924E0(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        case 0x80:
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x81:
            if (!func_005953D0(z, o)) {
                z = z->next;
                continue;
            }
            if (!func_00340DB0(z, xz, 4, r)) {
                z = z->next;
                continue;
            }
            break;
        case 0x85:
            oxz[0] = *ox;
            oxz[1] = *oz;
            if (!func_00340940(z, oxz, 4)) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (!func_00340940(z, xz, 4)) {
                z = z->next;
                continue;
            }
            break;
        }
        top = z->top;
        y = pos[1];
        hit = 0;
        if (!(top <= y)) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (!(z->bottom < y)) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            if (best != NULL) {
                if (z->unk32 < best->unk32) {
                    best = z;
                }
            } else {
                best = z;
            }
        }
        z = z->next;
    }
    if (best != NULL) {
        best->who = o;
        best->unk3E = kind;
        func_005910F0(best);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_005AE690(void *arg0, void *arg1, void *arg2, f32 fparg0);

void func_005ABBE0(f32 r, f32 *pos, DrawObjFull *o, s32 kind) {
    Zone *var_s5;
    Zone *var_s6;
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_s2;
    s32 var_a1;
    s32 temp_a0_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;

    var_s5 = NULL;
    temp_s2 = kind & 0xFF;
    var_s6 = D_0023BD90;
    while (var_s6 != NULL) {
        if (var_s6->on == 0) {

        } else if (var_s6->unk3D != 0) {

        } else {
            temp_a2 = var_s6->unk31;
            if (temp_a2 != 1) {
                if (temp_a2 != 0) {
                    if (temp_a2 != 6) {
                        if (temp_a2 != 2) {
                            if (temp_a2 != 4) {
                                if (temp_a2 != temp_s2) {

                                } else {
                                    goto block_62;
                                }
                            } else {
                                temp_a0 = o->type;
                                if (((temp_a0 == 0) || (temp_a0 == 1)) && (o->unkBA0 & 8)) {

                                } else if (temp_s2 != 0) {
                                    if ((temp_s2 != 2) && (temp_s2 != 5) && (temp_s2 != 6) && (temp_s2 != 4)) {

                                    } else {
                                        goto block_62;
                                    }
                                } else {
                                    goto block_63;
                                }
                            }
                        } else {
                            temp_a0_2 = o->type;
                            if (((temp_a0_2 == 0) || (temp_a0_2 == 1)) && (o->unkBA0 & 8)) {

                            } else if (temp_a2 != temp_s2) {

                            } else if (var_s6->unk48 != D_003967D0[o->unkC82].unk6) {

                            } else {
                                goto block_62;
                            }
                        }
                    } else {
                        temp_a0_3 = o->type;
                        if ((temp_a0_3 == 0) || (temp_a0_3 == 1)) {
                            if (o->unkBA0 & 8) {

                            } else {
                                goto block_34;
                            }
                        } else {
block_34:
                            if ((temp_s2 != 2) && (temp_s2 != 6)) {

                            } else {
                                temp_a0_4 = D_003967D0[o->unkC82].unk6;
                                if (((s32) temp_a0_4 < 0x19E) || ((s32) temp_a0_4 >= 0x1A2)) {

                                } else {
                                    goto block_62;
                                }
                            }
                        }
                    }
                } else {
                    temp_a0_5 = o->type;
                    if (((temp_a0_5 == 0) || (temp_a0_5 == 1)) && (o->unkBA0 & 8) && (var_s6->kind != 0x80)) {

                    } else if (temp_s2 != 0) {

                    } else {
                        goto block_62;
                    }
                }
            } else if (temp_s2 == 8) {
                temp_a1 = var_s6->kind;
                if ((temp_a1 != 0x84) && (temp_a1 != 6) && (temp_a1 != 1)) {

                } else {
                    goto block_62;
                }
            } else {
                temp_a1_2 = var_s6->kind;
                if ((temp_a1_2 != 0x84) && (temp_a1_2 != 6) && (temp_a1_2 != 1)) {
                    if (temp_a2 != temp_s2) {

                    } else {
block_62:
block_63:
                        if (F2_func_005AE690(o, var_s6, pos, r) != 1) {

                        } else {
                            temp_f2 = FIELD(pos, f32, 4);
                            temp_f1 = (f32) var_s6->top;
                            var_a1 = 0;
                            if (!(temp_f1 <= temp_f2)) {
                                if (temp_f1 <= (200.0f + temp_f2)) {
                                    goto block_71;
                                }
                            } else if (temp_f1 < temp_f2) {
                                if (!((f32) var_s6->bottom < temp_f2)) {
                                    goto block_71;
                                }
                            } else {
block_71:
                                var_a1 = 1;
                            }
                            if (var_a1 != 0) {
                                if (var_s5 != NULL) {
                                    if ((s32) var_s6->unk32 < (s32) var_s5->unk32) {
                                        goto block_76;
                                    }
                                } else {
block_76:
                                    var_s5 = var_s6;
                                }
                            }
                        }
                    }
                }
            }
        }
        var_s6 = var_s6->next;
    }
    if (var_s5 != NULL) {
        var_s5->who = o;
        var_s5->unk3E = (u8) kind;
        func_005910F0(var_s5);
    }
}
#endif
#endif

f32 func_00341860(f32 x);
s16 func_00346F20(s32 from, s32 to, s32 n);

/* The step that moves o to to in frames frames (none when it's further than 500: it is put
   there). */
typedef struct {
    f32 v[3];
} MoveVec;

s32 func_005E63E0(f32 r, f32 *from, f32 *to, f32 *n, f32 *push, f32 *q, u32 mask, u32 mask2, s32 thing);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);

/* Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its
   last position plus the offset then, 0x1CC) to where it is, and pushes o out of the walls it
   meets (0x16C bit 0, with what func_005E63E0 found at 0x154 and 0x160). */
void func_005A9AC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* the original keeps &off[2] and &to[2] in s registers */
void func_005A9AC0(DrawObjFull *o) {
    f32 *sph = o->unk1AC;
    f32 from[4];
    f32 to[4];
    f32 n[4];
    f32 push[4];
    f32 q[4];
    f32 off[4];
    s32 thing;

    o->unkF4[0x78] &= ~1;
    from[0] = o->unk44[0] + o->unk1CC[0];
    from[1] = o->unk44[1] + o->unk1CC[1];
    from[2] = o->unk44[2] + o->unk1CC[2];
    func_001913A0(off, sph, (f32 *)((u8 *)o + 0x50));
    to[0] = o->unk38[0] + off[0];
    to[1] = o->unk38[1] + off[1];
    to[2] = o->unk38[2] + off[2];
    *(MoveVec *)o->unk1CC = *(MoveVec *)off;
    if (o->unk54A & 1) {
        return;
    }
    thing = 0;
    if (o->type == 2) {
        thing = 1;
    }
    if (func_005E63E0(sph[3], from, to, n, push, q, o->unk190, FIELD(o, u32, 0x194), thing)) {
        to[0] += push[0];
        to[2] += push[2];
        o->unk38[0] = to[0] - off[0];
        o->unk38[2] = to[2] - off[2];
        FIELD(o, f32, 0x154) = n[0];
        FIELD(o, f32, 0x158) = n[1];
        FIELD(o, f32, 0x15C) = n[2];
        FIELD(o, f32, 0x160) = q[0];
        FIELD(o, f32, 0x164) = q[1];
        FIELD(o, f32, 0x168) = q[2];
        o->unkF4[0x78] |= 1;
    }
}
#endif
u16 func_005445D0(f32 *p);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
void func_0054BF70(f32 *to, f32 *from, f32 *out);

/* A character's move for the frame (ours, or anyone's with D_0048BF88): the step itself
   (func_005A9AC0, noting how far it went in 0xCF4), the floor it ends on (its height, kept
   halfway on stairs unless 0xBA4 has 0x80) and the walls (func_0054BF70). */
#ifndef VERSION_F2
void func_00631CA0(DrawObjFull *o) {
    MoveVec v;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (D_0048BF88[0] == 0 && o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    if (!(o->unk54A & 1)) {
        *(MoveVec *)o->unkCF4 = *(MoveVec *)o->unk38;
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            o->unk190 = 0x41FFFF;
        }
        func_005A9AC0(o);
        o->unkCF4[0] = o->unk38[0] - o->unkCF4[0];
        o->unkCF4[1] = o->unk38[1] - o->unkCF4[1];
        o->unkCF4[2] = o->unk38[2] - o->unkCF4[2];
    } else {
        func_005A9AC0(o);
    }
    if (!(o->unk54A & 2)) {
        if (o->unk54F != 0x14) {
            switch (o->unk174) {
            case 1:
                break;
            case 3:
                y = o->unk38[1];
                d = o->unk184 - 160.0f - y;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y + d;
                } else {
                    o->unk170 = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->unk38[1];
                d2 = o->unk170 - y2;
                if (o->unkBA4 & 0x80) {
                    o->unk170 = y2 + d2;
                } else {
                    o->unk170 = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->unkD90 == 0 || (o->unk54A & 0x4000)) {
                o->unk38[1] = o->unk170;
            }
            o->unk176 = func_005445D0(o->unk38);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->unk820;
            func_005E5B80(b[2]->world[3], &o->unk175, 0xFF);
            o->unk176 = func_005445D0(b[2]->world[3]);
        }
    }
    switch (o->unk174) {
    case 1:
        break;
    case 2:
        o->unk553 = 0;
        break;
    case 3:
        o->unk553 = 0;
        break;
    }
    if (!(o->unk54A & 1) || ((o->unk54A & 1) && (o->unkBA0 & GAME(0x4000, 0x1000000)))) {
        if (!(o->unk54A & 2)) {
            func_0054BF70(o->unk38, o->unk44, v.v);
            *(MoveVec *)o->unk38 = v;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0054B4F0(f32 *arg0, f32 *arg1, u8 *arg2);

void func_00631CA0(DrawObjFull *o) {
    u8 frame[0x50];
    ObjModel *temp_v0;
    f32 temp_f1;
    f32 temp_f2_2;
    f32 var_f0;
    f32 var_f0_2;

    s32 temp_v1_2;

    if ((o->active != 0) && ((D_0048BF60.unk28 != 0) || (o->unk1E2 == D_00306590.unk1C))) {
        if (!(o->unk54A & 1)) {
            o->unkCF4[0] = o->unk38[0];
            o->unkCF4[1] = o->unk38[1];
            o->unkCF4[2] = o->unk38[2];
            if (o->unkBA0 & 0x20) {
                o->unk190 = 0x41FFFF;
            }
            func_005A9AC0(o);
            o->unkCF4[0] = o->unk38[0] - o->unkCF4[0];
            o->unkCF4[1] = o->unk38[1] - o->unkCF4[1];
            o->unkCF4[2] = o->unk38[2] - o->unkCF4[2];
        } else {
            func_005A9AC0(o);
        }
        if (!(o->unk54A & 2)) {
            if (o->unk54F != 0x14) {
                switch (o->unk174) {
                case 1:
                    break;
                case 3:
                    temp_f1 = (o->unk184 - 160.0f) - o->unk38[1];
                    if (o->unkBA4 & 0x80) {
                        var_f0 = o->unk38[1] + temp_f1;
                    } else {
                        var_f0 = o->unk38[1] + (temp_f1 / 2.0f);
                    }
                    o->unk170 = var_f0;
                    break;
                case 2:
                    temp_f2_2 = o->unk170 - o->unk38[1];
                    if (o->unkBA4 & 0x80) {
                        var_f0 = o->unk38[1] + temp_f2_2;
                    } else {
                        var_f0 = o->unk38[1] + (temp_f2_2 / 2.0f);
                    }
                    o->unk170 = var_f0;
                    break;
                }
                if ((o->unkD90 == 0) || (o->unk54A & 0x4000)) {
                    o->unk38[1] = o->unk170;
                }
                o->unk176 = func_005445D0(o->unk38);
            } else {
                temp_v0 = o->model;
                func_005E5B80((const f32 *)(temp_v0->unk828 + 0x30), &o->unk175, 0xFF);
                o->unk176 = func_005445D0((f32 *)(temp_v0->unk828 + 0x30));
            }
        } else {
            if ((o->unkBA0 & 0x01000000) && (o->unkBA0 & 0x400)) {
                if (o->unk38[1] < o->unk170) {
                    o->unk38[1] = o->unk170;
                }
            }
        }
        switch (o->unk174) {
        case 1:
            break;
        case 2:
        case 3:
            o->unk553 = 0;
            break;
        }
        temp_v1_2 = o->unk54A & 1;
        if (((temp_v1_2 == 0) || ((temp_v1_2 != 0) && (o->unkBA0 & 0x01000000))) && !(o->unk54A & 2)) {
            F2_func_0054B4F0(o->unk38, o->unk44, (frame + 0x40));
            var_f0_2 = FIELD((frame + 0x40), f32, 8);
            o->unk38[0] = FIELD((frame + 0x40), f32, 0);
            o->unk38[1] = FIELD((frame + 0x40), f32, 4);
            goto block_44;
        }
        if ((o->unkBA0 & 0x01000000) && (o->unkBA0 & 0x400)) {
            F2_func_0054B4F0(o->unk38, o->unk44, (frame + 0x30));
            var_f0_2 = FIELD((frame + 0x30), f32, 8);
            o->unk38[0] = FIELD((frame + 0x30), f32, 0);
            o->unk38[1] = FIELD((frame + 0x30), f32, 4);
block_44:
            o->unk38[2] = var_f0_2;
        }
    }
}
#endif

void func_00631F60(DrawObjFull *o, f32 *to, f32 *step, u32 frames);
#ifdef NON_MATCHING   /* close: the length's two loads go through the pointers */
void func_00631F60(DrawObjFull *o, f32 *to, f32 *step, u32 frames) {
    f32 d[3];
    f32 *dy;
    f32 *dz;

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    dy = &d[1];
    dz = &d[2];
    d[0] = to[0] - o->unk38[0];
    *dy = to[1] - o->unk38[1];
    *dz = to[2] - o->unk38[2];
    if (!(func_00341860(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) <= 500.0f)) {
        o->unk38[0] = to[0];
        o->unk38[1] = to[1];
        o->unk38[2] = to[2];
        d[0] = 0.0f;
        *dy = 0.0f;
        *dz = 0.0f;
    }
    d[0] /= (f32)frames;
    *dy /= (f32)frames;
    *dz /= (f32)frames;
    *(Vec3 *)step = *(Vec3 *)d;
}
#endif

/* The turn per frame from o's heading to to over frames frames. */
void func_00632140(DrawObjFull *o, s16 *to, s16 *step, u32 frames);
#ifdef NON_MATCHING   /* close: the two argument loads in the other order */
void func_00632140(DrawObjFull *o, s16 *to, s16 *step, u32 frames) {
    s16 t;

    if (frames == 0) {
        *step = 0;
        return;
    }
    t = *to;
    *step = func_00346F20(o->unk92, t, frames);
}
#endif

/* Sets up o's push (0xD74 and 0xD8C over 0xD90 frames). */
void func_00632180(DrawObjFull *o) {
    func_00631F60(o, o->unkD74, o->unkD80, o->unkD90);
    func_00632140(o, &o->unkD8C, &o->unkD8E, o->unkD90);
}

void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
s32 func_00633D80(DrawObjFull *o);

/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied. */
void func_0062CB30(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_0062CB30(DrawObjFull *o) {
    f32 r[16];
    f32 z[4];
    f32 d[4];
    f32 *m = (f32 *)((u8 *)o + 0x50);

    func_0018F7C0(m);
    func_0018F7C0(r);
    func_00340310(0, o->unk92, 0, (Mat44 *)r);
    z[2] = 1.0f;
    z[0] = 0.0f;
    z[1] = 0.0f;
    func_001913A0((f32 *)&o->unkA8, z, r);
    func_00340210(o->unk90, o->unk92, o->unk94, m);
    func_001913A0(d, o->unkD8, m);
    o->unk38[0] += d[0] + o->unkE4[0];
    o->unk38[1] += d[1] + o->unkE4[1];
    o->unk38[2] += d[2] + o->unkE4[2];
    o->unkD8[2] = 0.0f;
    o->unkD8[1] = 0.0f;
    o->unkD8[0] = 0.0f;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    func_00633D80(o);
    m[12] = o->unk38[0];
    m[13] = o->unk38[1];
    m[14] = o->unk38[2];
}
#endif

u16 func_001ADEF0(s32 n);
void func_00634260(DrawObjFull *o, s32 a);
ret_s8 func_0062E5B0(DrawObjFull *o, u16 dmg, s32 a);
extern s8 D_0048BF88[];
s32 func_0062E880(DrawObjFull *o);
void func_0062EBF0(DrawObjFull *o, s32 cond);
extern u8 D_0048BF92[];
extern u8 D_0048BF93[];

/* Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random
   40-150 seconds, then it wears off), while above 1 health; 0x18 cleared while alive. Counts
   are halved at 30 fps (Options.unkC). */
#ifndef VERSION_F2
void func_0062E950(DrawObjFull *o) {
    u16 bleed = D_00306590.unkC ? 10 : 20;
    u16 hurt = D_00306590.unkC ? 30 : 60;
    s32 lo = D_00306590.unkC ? 1200 : 2400;
    s32 hi = D_00306590.unkC ? 4500 : 9000;
    u16 last = (D_00306590.unkC ? 1200 : 2400) + (u16)((func_001ADEF0(1) & 0xFFFF) % (u16)(hi - lo));

    if (D_0048BF88[0] != 0) {
        return;
    }
    if (o->unkBA0 & GAME(0x400000, 0x10000000)) {
        return;
    }
    if ((o->unkBA0 & GAME(0x18, 0x8)) && o->unk544 != 0) {
        o->unkBA0 &= ~GAME(0x18, 0x8);
    }
    if ((o->unkBA0 & 1) && o->unk544 > 1) {
        if (D_0048BF92[0] % 4 == 0 && D_0048BF93[0] == 0) {
            func_00634260(o, 6);
        }
        if (o->unkC60 > bleed) {
            o->unkC60 = bleed;
        }
        if (o->unkC60 != 0) {
            if (--o->unkC60 == 0) {
                func_0062E5B0(o, 1, 0);
            }
        } else {
            o->unkC60 = bleed;
        }
    }
    if (o->unkBA0 & 2) {
        if (o->unkC5A > last) {
            o->unkC5A = last;
        }
        if (o->unkC5A == 0) {
            return;
        }
        if (o->unk544 > 1) {
            if (o->unkC58 > hurt) {
                o->unkC58 = hurt;
            }
            if (o->unkC58 != 0) {
                if (--o->unkC58 == 0 && func_0062E880(o)) {
                    func_0062E5B0(o, 5, 0);
                    if (o->unk544 == 0) {
                        o->unk544 = 1;
                    }
                    func_00634260(o, 6);
                }
            } else {
                o->unkC58 = hurt;
            }
        }
        if (--o->unkC5A == 0 || o->unk544 < 2) {
            o->unkC5A = 0;
            o->unkC58 = 0;
            func_0062EBF0(o, 3);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0048AEB0[];
void func_0062E0F0(DrawObjFull *o);
void func_0062ED10(DrawObjFull *o, s32 a);

void func_0062E950(DrawObjFull *o) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_v1;
    u16 temp_s1;
    u16 temp_s2;

    u16 temp_s3;

    temp_s3 = ((D_00306590.unkC == 0) ? 0x14 : 0xA) & 0xFFFF;
    temp_s2 = ((D_00306590.unkC == 0) ? 0x3C : 0x1E) & 0xFFFF;
    if (D_00306590.unkC != 0) {
        temp_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 6600) + 0x960;
        var_a0 = temp_v1 >> 1;
        if (temp_v1 < 0) {
            var_a0 = (s32)(temp_v1 + 1) >> 1;
        }
    } else {
        var_a0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 6600) + 0x960;
    }
    temp_s1 = var_a0 & 0xFFFF;
    if (D_00306590.unkC != 0) {
        var_a0_2 = (D_00306590.unk1A == 0xF) ? 6 : 0xC;
        var_v1 = var_a0_2 >> 1;
        if (var_a0_2 < 0) {
            var_v1 = (s32)(var_a0_2 + 1) >> 1;
        }
    } else {
        var_v1 = 0xC;
        if (D_00306590.unk1A == 0xF) {
            var_v1 = 6;
        }
    }
    if (D_0048BF60.unk28 == 0) {
        if ((o->unkBA0 & 8) && (o->unk544 != 0)) {
            o->unkBA0 &= ~8;
            func_0062E0F0(o);
        }
        o->unkBA0 &= ~4;
        if (!(o->unkBA0 & 0x10000000)) {
            switch (D_00306590.unk1A) {
            case 0xF:
                temp_a0 = o->unk1E2 + 0x60;
                if (((1 << (temp_a0 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4)), s32, 0)) && !(o->unkBA4 & 0x10000)) {
                    func_0062ED10(o, 4);
                }
                break;
            case 0xA:
                if ((o->unk1E2 == 0x1F) && (D_0048AEB0[o->unk1E2] == 1)) {
                    func_0062ED10(o, 4);
                }
                break;
            }
            if (o->unkBA0 & 4) {
                if (((s32)D_0048BF60.unk18 % (s32)((D_00306590.unkC == 0) ? 0xF0 : 0x78)) == 0) {
                    func_00634260(o, 6);
                }
                if ((o->unk544 >= 2) && (((s32)D_0048BF60.unk18 % (s32)(var_v1 & 0xFFFF & 0xFFFF)) == 0)) {
                    func_0062E5B0(o, 1, 0);
                }
            }
            if ((o->unkBA0 & 1) && (o->unk544 >= 2)) {
                if ((((s32)D_0048BF60.timeS % 4) == 0) && (D_0048BF60.timeF == 0)) {
                    func_00634260(o, 6);
                }
                if ((temp_s3 & 0xFFFF) < (s32)o->unkC60) {
                    o->unkC60 = temp_s3;
                }
                if (o->unkC60 != 0) {
                    o->unkC60--;
                    if (!(o->unkC60 & 0xFFFF)) {
                        func_0062E5B0(o, 1, 0);
                    }
                } else {
                    o->unkC60 = temp_s3;
                }
            }
            if (o->unkBA0 & 2) {
                if ((temp_s1 & 0xFFFF) < (s32)o->unkC5A) {
                    o->unkC5A = temp_s1;
                }
                if (o->unkC5A != 0) {
                    if (o->unk544 >= 2) {
                        if ((temp_s2 & 0xFFFF) < (s32)o->unkC58) {
                            o->unkC58 = temp_s2;
                        }
                        if (o->unkC58 != 0) {
                            o->unkC58--;
                            if (!(o->unkC58 & 0xFFFF) && (func_0062E880(o) != 0)) {
                                func_0062E5B0(o, 5, 0);
                                if (o->unk544 == 0) {
                                    o->unk544 = 1;
                                }
                                func_00634260(o, 6);
                            }
                        } else {
                            o->unkC58 = temp_s2;
                        }
                    }
                    o->unkC5A--;
                    if (!(o->unkC5A & 0xFFFF) || (o->unk544 < 2)) {
                        o->unkC5A = 0;
                        o->unkC58 = 0;
                        func_0062EBF0(o, 3);
                    }
                }
            }
        }
    }
}
#endif
s32 func_001AF540(DrawObjFull *o);
s32 func_006AC4F0(DrawObjFull *o);
void func_005C4260(void);
void func_0062E2D0(DrawObjFull *o);
void func_0062E2F0(DrawObjFull *o, s32 a);
void func_00636440(DrawObjFull *o, u32 from, u32 to);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_006AC7D0(void);
void func_0082C640(DrawObjFull *o);     /* SINGLE.BIN */
extern u32 D_006E6C70[];        /* per character: the virus count that is 100% */
extern u32 D_006E6C90[];        /* per character: its virus per second */
extern f32 D_006E6BF0[];        /* (NPC models, by unkBBE & 7) its rate */
extern f32 D_00239DC8;          /* the % at which the virus is full */
extern s8 D_0048BF88[];
extern u8 D_0048BF7D[];
extern u8 D_0048BF93[];

/* Our player's virus (0xBAC) for this frame: it grows by the character's rate once a second
   (every frame, faster, while 0x10 or the character's grapple holds it), less what the three
   anti-virus timers (0xBB6-0xBBA, set by 0xBA4 8, 0x10, 0x20) hold back. At 100% it turns:
   1 when it did. */
s32 func_006359D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close: the rate's live ranges get other registers; daddiu for the step */
s32 func_006359D0(DrawObjFull *o) {
    f32 cur = (f32)(u32)o->unkBAC;
    f32 hold1 = 100.0f;
    f32 rate = 0.0f;
    u32 step = 60;
    f32 hold2 = hold1;
    u32 add = D_006E6C90[o->unkB98];
    f32 hold3 = hold1;
    f32 t;
    u32 max;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != D_0048BF7D[0]) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x400000, 0x10000000)) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x10, 0x8)) {
        rate = 60.0f;
    }
    if (o->unkB98 == 2 && o->unk54F == 0x41 && o->act[2] >= 3) {
        rate = 10.0f;
    }
    if (o->unkBB4 != 0) {
        rate *= D_006E6BF0[o->unkBBE & 7];
    }
    if (rate != 0.0f) {
        if (func_001AF540(o) == 1) {
            func_006AC7D0();
        }
        add = (f32)add * rate / (f32)(D_00306590.unkC ? 30 : 60);
        step = 2;
    } else if (D_0048BF93[0] != 0) {
        return 0;
    }
    if (o->unkBA0 & 0x1E0) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
        return 0;
    }
    if (o->unkBA0 & GAME(0x400, 0x10)) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        o->unkBBA = 0;
    }
    if (o->unkBA4 & 0x80000) {
        o->unkBA4 &= ~0x80000;
        return 0;
    }
    if (o->unkBA4 & 8) {
        o->unkBA4 &= ~8;
        o->unkBB6 = 5400;
    }
    if (o->unkBB6 != 0) {
        t = (f32)o->unkBB6 - (f32)step;
        hold1 = 0.0f;
        if (t <= hold1) {
            t = hold1;
        }
        o->unkBB6 = t;
    }
    add = (f32)add * (hold1 / 100.0f);
    if (o->unkBA4 & 0x10) {
        o->unkBA4 &= ~0x10;
        o->unkBB8 = 10800;
    }
    if (o->unkBB8 != 0) {
        t = (f32)o->unkBB8 - (f32)step;
        hold2 = 0.0f;
        if (t <= hold2) {
            t = hold2;
        }
        o->unkBB8 = t;
    }
    add = (f32)add * (hold2 / 100.0f);
    if (o->unkBA4 & 0x20) {
        o->unkBA4 &= ~0x20;
        o->unkBBA = 1800;
    }
    if (o->unkBBA != 0) {
        t = (f32)o->unkBBA - (f32)step;
        hold3 = 0.0f;
        if (t <= hold3) {
            t = hold3;
        }
        o->unkBBA = t;
    }
    add = (f32)add * (hold3 / 100.0f);
    cur += (f32)add;
    max = D_006E6C70[o->unkB98];
    if (!(100.0f * (cur / (f32)max) < D_00239DC8)) {
        cur = (f32)max;
    }
    if (!(cur < (f32)max)) {
        if (func_001AF540(o) == 1 && !func_006AC4F0(o)) {
            func_005C4260();
        }
        func_0062E2D0(o);
        o->unkBAC = D_006E6C70[o->unkB98];
        if (!(o->unkBA4 & 0x100)) {
            return 0;
        }
        o->unk544 = 0;
        if (func_001AF540(o) == 1 && !(o->unkBA4 & 0x10000000)) {
            o->unkBA4 |= 0x10000000;
            func_0034B7D0(0x24, 0, 0);
        }
        if (o->unkBA0 & GAME(0x18, 0x8)) {
            o->unkBA0 &= ~GAME(0x18, 0x8);
            switch (o->type) {
            case 0:
                if (o->isNpc && o->unk1E2 != D_00306590.unk1C) {
                    o->unkBA0 |= GAME(0x60, 0xC0);
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    func_0082C640(o);
                } else {
                    o->unkBA0 |= GAME(0x20, 0x40);
                    if (func_001AF4D0() == 1) {
                        o->unkBA0 |= GAME(0x40000000, 0x10000);
                    }
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
                break;
            case 1:
                o->unkBA0 |= GAME(0x40, 0x80);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                break;
            }
        } else {
            func_0062E2F0(o, 2);
            if (o->type == 0 && o->isNpc && o->unk1E2 != D_00306590.unk1C) {
                func_0082C640(o);
            }
        }
        return 1;
    }
    add = cur;
    func_00636440(o, o->unkBAC, add);
    o->unkBAC = add;
    return 0;
}
#endif
s32 func_006AC490(void);
s32 func_00585EF0(DrawObjFull *o);

/* func_00585EF0 for o, unless it's ours and the map's request is on, or in motion 0x15. */
void func_00636CF0(DrawObjFull *o) {
    if ((func_001AF540(o) != 1 || !func_006AC490()) && o->unk54F != 0x15) {
        func_00585EF0(o);
    }
}

/* Infected for good (0xBA4 & 0x1000): no virus gauge, and once dying (0xBA0 & 0x18) it turns
   after 3 (6 at 60 fps) minutes. */
void func_00636D50(DrawObjFull *o) {
    if ((o->unkBA4 & 0x1000) && o->act[0] != 4) {
        o->unkBAC = 0;
        if (o->unkBA0 & GAME(0x18, 0x8)) {
            if (o->unkC62 != 0) {
                if (--o->unkC62 == 0) {
                    o->unkBA0 |= GAME(0x40000000, 0x10000);
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            } else {
                o->unkC62 = D_00306590.unkC ? 10800 : 21600;
            }
        }
    }
}

typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} PickShape;            /* (D_006EF080's) */

extern PickShape D_006EF080[];
extern f32 D_006E76E0[4];       /* the heights of the four ways to pick up */
s32 func_005C0E20(DrawObjFull *o, u8 item);

s32 func_005C0F30(DrawObjFull *o, u8 what);

/* o starts to use item (motion 0x17, action 1/0x2F) unless it's gone or o can't now. */
s32 func_00637510(DrawObjFull *o, u8 item) {
    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (func_005C0F30(o, 1) != 0) {
        return 1;
    }
    o->unkC7F = item;
    o->unk54F = 0x17;
    o->act[0] = 1;
    o->act[1] = 0x2F;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 0;
}

/* o starts to pick up item (motion 9, action 1/0x16) at the height it lies (or 2: carried by
   someone); 1 if it can't. */
s32 func_00637810(DrawObjFull *o, u8 item);
#ifdef NON_MATCHING   /* the slot's offset isn't kept (recomputed for the shape); the raw argument kept for unkC7A */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00637810(DrawObjFull *o, u8 item) {
    u32 i;
    f32 h;

    if (D_003967D0[item].active == 0) {
        return 1;
    }
    if (func_005C0E20(o, item) != 0) {
        return 1;
    }
    o->unk54F = 9;
    o->act[0] = 1;
    o->act[1] = 0x16;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    o->unkC7A = item;
    if ((u16)D_003967D0[item].owner != 0) {
        o->unkC79 = 2;
    } else {
        h = D_003967D0[item].pos[1] +
            (f32)((D_006EF080[(s8)D_003967D0[item].unk2C].bottom + D_006EF080[(s8)D_003967D0[item].unk2C].top) / 2) -
            o->unk38[1];
        for (i = 0; i < 4; i++) {
            if (h < D_006E76E0[i]) {
                break;
            }
        }
        o->unkC79 = i;
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern void *D_003967EC[][15];
extern u8 D_003967F8[][0x3C];
extern u8 D_006EF0A0[];
extern u8 D_006EF0A4[];
extern f32 F2_D_00397B4C[];
extern u8 F2_D_00397B6C[];
extern f32 F2_D_00728E70[4];

s32 func_00637810(DrawObjFull *o, u8 item) {
    f32 temp_f1;
    f32 var_f1;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v1_2;
    u8 temp_a1;
    u8 var_a0;

    u8 *temp_v1;

    temp_a1 = item & 0xFF;
    temp_s0 = temp_a1 * 0x3C;
    if (D_003967D0[temp_a1].active == 0) {
        return 1;
    }
    if (func_005C0E20(o, temp_a1) != 0) {
        return 1;
    }
    o->unk54F = 9;
    o->act[0] = 1;
    o->act[1] = 0x16;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    o->unkC7A = item;
    if (FIELD(D_003967F8[temp_a1], u16, 0) != 0) {
        o->unkC79 = 2;
        return 0;
    }
    temp_v1 = *D_003967EC[temp_a1];
    if ((temp_v1 != NULL) && (FIELD(temp_v1, s16, 0x220) == 0)) {
        var_f1 = FIELD(temp_v1, f32, 0x204);
    } else {
        temp_a0 = FIELD((F2_D_00397B6C + temp_s0), s8, 0) * 0x28;
        temp_v1_2 = FIELD((D_006EF0A4 + temp_a0), s32, 0) + FIELD((D_006EF0A0 + temp_a0), s32, 0);
        var_f1 = FIELD(((u8 *)F2_D_00397B4C + temp_s0), f32, 0) + (f32)((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1);
    }
    temp_f1 = var_f1 - o->unk38[1];
    if ((o->unkBA0 & 8) && !(temp_f1 <= *F2_D_00728E70)) {
        return 1;
    }
    var_a0 = 0;
loop_18:
    if (var_a0 < 4) {
        if (!(temp_f1 < F2_D_00728E70[var_a0])) {
            var_a0 += 1;
            goto loop_18;
        }
    }
    o->unkC79 = var_a0;
    return 0;
}
#endif
#endif

/* (Offline) a player not in our scenario: kept still. */
void func_00637B40(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
    func_0062E950(o);
    func_006359D0(o);
    func_00636CF0(o);
    func_00636D50(o);
    func_00637C60(o);
}

ret_s8 func_0062CDE0(DrawObjFull *o, u8 item);
void func_0062CF10(DrawObjFull *o, u8 item);
s8 func_00582220(u8 item, DrawObjFull *o);
void func_001B7310(DrawObjFull *o, s32 a);

/* The item in hand's per-frame work (bit 31 of unkBA0 asked for it). */
#ifndef VERSION_F2
void func_0062D2C0(DrawObjFull *o) {
    u8 item = o->unkC7C;

    o->unkBA0 &= 0x7FFFFFFF;
    if (item != 0) {
        if (o->type == 0 && o->kind == D_0048BF7D[0]) {
            if (func_0062CDE0(o, item) != 0) {
                func_0062CF10(o, item);
            }
            goto end;
        }
        if (o->type == 1) {
            switch (func_00582220(item, o)) {
            case 0:
                func_001B7310(o, 1);
                goto end;
            case 1:
                if (func_0062CDE0(o, item) == 0) {
                    goto end;
                }
                break;
            }
        }
        func_0062CF10(o, item);
    }
end:;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_003967E8[];

void func_0062D2C0(DrawObjFull *o) {
    u8 temp_a1;

    u8 temp_s0;

    temp_s0 = FIELD(o, u8, 0xC8C);
    FIELD(o, s32, 0xBB8) = (s32)((u64)((s64)FIELD(o, s32, 0xBB8) << 0x21) >> 0x21);
    if (temp_s0 != 0) {
        temp_a1 = FIELD(o, u8, 2);
        if ((temp_a1 == 0) && (FIELD(o, u8, 3) == D_0048BF60.unk1D)) {
            if (func_0062CDE0((DrawObjFull *) o, temp_s0) != 0) {
                func_0062CF10((DrawObjFull *) o, temp_s0);
            }
        } else {
            if (temp_a1 == 0) {
                if (FIELD(((u8 *)D_003967E8 + ((temp_s0 & 0xFF) * 0x3C)), s32, 0) & 0x40) {
                    func_001B7310((DrawObjFull *) o, 1);
                    return;
                }
                goto block_9;
            }
block_9:
            if (temp_a1 == 1) {
                switch (((s8)(func_00582220(temp_s0, (DrawObjFull *) o)))) {
                case 0:
                    func_001B7310((DrawObjFull *) o, 1);
                    return;
                case 1:
                    if (func_0062CDE0((DrawObjFull *) o, temp_s0) != 0) {
                        goto block_16;
                    }
                    break;
                }
            } else {
block_16:
                func_0062CF10((DrawObjFull *) o, temp_s0);
            }
        }
    }
}
#endif

/* Requests for this frame (32 at most): a character and what to do for it. */
typedef struct {
    s16 b;              /* 0x0 */
    s16 a;              /* 0x2 */
    DrawObjFull *o;     /* 0x4 */
} CharRequest;

extern CharRequest D_00386650[32];
extern s16 D_0023BD94;          /* how many */

/* Queues request (a, b) for o. */
void func_005A9CC0(DrawObjFull *o, s32 a, s32 b) {
    if (D_0023BD94 < 32) {
        D_00386650[D_0023BD94].o = o;
        D_00386650[D_0023BD94].b = b;
        D_00386650[D_0023BD94].a = a;
        D_0023BD94++;
    }
}

extern Vec3 D_006DEC28;         /* the ground samples: ahead */
extern Vec3 D_006DEC38;         /* ahead to the left */
extern Vec3 D_006DEC48;         /* ahead to the right */
extern Vec3 D_006DEC58;         /* up */
extern f32 D_00239CD0;          /* 0.1 */
void func_00191590(f32 *v, f32 angle);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
f32 func_00340100(s16 a);

/* Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0
   bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward
   it by unkB90 (which runs 0-1 by unkB94). Gives up on steps over 80 or slopes too steep. */
#ifdef NON_MATCHING   /* first draft: stack layout and the type branch */
#ifndef VERSION_F2
s32 func_00633D80(DrawObjFull *o) {
    f32 m2[16];
    f32 m[16];
    Vec3 up;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 pc;
    Vec3 pb;
    Vec3 pa;
    u8 kind;

    if (o->type == 1 || o->type == 0) {
        if ((o->unkBA0 & 8) && !(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB94 = D_00239CD0;
        }
        if (!(o->unk548 & 1)) {
            return 1;
        }
    } else if (!(o->unk548 & 1)) {
        return 1;
    }
    o->unkB90 += o->unkB94;
    if (o->unkB94 > 0.0f) {
        if (o->unkB90 > 1.0f) {
            o->unkB90 = 1.0f;
        }
    } else if (o->unkB90 < 0.0f) {
        o->unkB90 = 0.0f;
    }
    func_00191590(&a.x, D_00239E18 * (u16)o->unk92 / 65536.0f);
    func_00191590(&b.x, D_00239E18 * (u16)(o->unk92 - 0x71C) / 65536.0f);
    func_00191590(&c.x, D_00239E18 * (u16)(o->unk92 + 0x71C) / 65536.0f);
    pa.x = a.x + o->unk38[0];
    pa.y = a.y + o->unk38[1];
    pa.z = a.z + o->unk38[2];
    pb.x = b.x + o->unk38[0];
    pb.y = b.y + o->unk38[1];
    pb.z = b.z + o->unk38[2];
    pc.x = c.x + o->unk38[0];
    pc.y = c.y + o->unk38[1];
    pc.z = c.z + o->unk38[2];
    pa.y = func_005E5B40(&pa.x, &kind, 0xFF);
    pb.y = func_005E5B40(&pb.x, &kind, 0xFF);
    pc.y = func_005E5B40(&pc.x, &kind, 0xFF);
    b.x = pb.x - pa.x;
    b.y = pb.y - pa.y;
    b.z = pb.z - pa.z;
    c.x = pc.x - pa.x;
    c.y = pc.y - pa.y;
    c.z = pc.z - pa.z;
    func_00191820(&n.x, &b.x, &c.x);
    if (func_00191A70(pa.y - pc.y) <= 80.0f && func_00191A70(pa.y - pb.y) <= 80.0f) {
        up = D_006DEC58;
        if (func_001917C0((f32 *)((u8 *)o + 0x178), &up.x) <= func_00340100(0x100)) {
            func_00191110(m, &n.x, (f32 *)&o->unkA8);
            func_00190ED0(m2, (f32 *)((u8 *)o + 0x50));
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            m2[14] = 0.0f;
            m2[13] = 0.0f;
            m2[12] = 0.0f;
            func_001912D0((f32 *)((u8 *)o + 0x50), m2, m, 1.0f - o->unkB90, o->unkB90);
            return 0;
        }
    }
    o->unk548 &= ~1;
    o->unkB90 = 0.0f;
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 F2_D_002492C0;

s32 func_00633D80(DrawObjFull *o) {
    u8 frame[0x1B0];
    Vec3 v6;
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;


    FIELD(&v3.x, s64, 0) = (s64)FIELD(&D_006DEC28, s64, 0);
    FIELD(&v3.x, f32, 8) = (f32)D_006DEC28.z;
    FIELD(&v2.x, s64, 0) = (s64)FIELD(&D_006DEC38, s64, 0);
    FIELD(&v2.x, f32, 8) = (f32)D_006DEC38.z;
    FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006DEC48, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)D_006DEC48.z;
    if ((o->type != 1) && (o->type != 0)) {
        if (!(o->unk548 & 1)) {
            return 1;
        }
        goto block_10;
    }
    if (o->unkBA0 & 8) {
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB94 = F2_D_002492C0;
        }
    }
    if (!(o->unk548 & 1)) {
        return 1;
    }
block_10:
    o->unkB90 += o->unkB94;
    if (!(o->unkB94 <= 0.0f)) {
        if (!(o->unkB90 <= 1.0f)) {
            o->unkB90 = 1.0f;
        }
    } else if (o->unkB90 < 0.0f) {
        o->unkB90 = 0.0f;
    }
    func_00191590(&v3.x, (D_00239E18 * (o->unk92 & 0xFFFF)) / 65536.0f);
    func_00191590(&v2.x, (D_00239E18 * (f32)((o->unk92 - 0x71C) & 0xFFFF)) / 65536.0f);
    func_00191590(&v.x, (D_00239E18 * (f32)((o->unk92 + 0x71C) & 0xFFFF)) / 65536.0f);
    v6.x = v3.x + o->unk38[0];
    v6.y = v3.y + o->unk38[1];
    v6.z = v3.z + o->unk38[2];
    v5.x = v2.x + o->unk38[0];
    v5.y = v2.y + o->unk38[1];
    v5.z = v2.z + o->unk38[2];
    v4.x = v.x + o->unk38[0];
    v4.y = v.y + o->unk38[1];
    v4.z = v.z + o->unk38[2];
    v6.y = func_005E5B40(&v6.x, (frame + 0x1AF), 0xFF);
    v5.y = func_005E5B40(&v5.x, (frame + 0x1AF), 0xFF);
    v4.y = func_005E5B40(&v4.x, (frame + 0x1AF), 0xFF);
    v2.x = v5.x - v6.x;
    v2.y = v5.y - v6.y;
    v2.z = v5.z - v6.z;
    v.x = v4.x - v6.x;
    v.y = v4.y - v6.y;
    v.z = v4.z - v6.z;
    func_00191820((f32 *)(frame + 0x170), &v2.x, &v.x);
    if (!(func_00191A70(v6.y - v4.y) <= 80.0f) || !(func_00191A70(v6.y - v5.y) <= 80.0f)) {
        o->unk548 &= ~1;
        o->unkB90 = 0.0f;
        return 0;
    }
    FIELD((frame + 0x130), s64, 0) = (s64)FIELD(&D_006DEC58, s64, 0);
    FIELD((frame + 0x130), f32, 8) = (f32)D_006DEC58.z;
    if (!(func_001917C0(o->unk178, (const f32 *)(frame + 0x130)) <= func_00340100(0x100))) {
        o->unk548 &= ~1;
        o->unkB90 = 0.0f;
        return 0;
    }
    func_00191110((f32 *)(frame + 0xF0), (const f32 *)(frame + 0x170), (const f32 *)&o->unkA8);
    func_00190ED0((f32 *)(frame + 0xB0), (f32 *) o->unk50);
    FIELD(frame, s32, 0x128) = 0;
    FIELD(frame, s32, 0x124) = 0;
    FIELD(frame, s32, 0x120) = 0;
    FIELD(frame, s32, 0xE8) = 0;
    FIELD(frame, s32, 0xE4) = 0;
    FIELD(frame, s32, 0xE0) = 0;
    func_001912D0((f32 *) o->unk50, (const f32 *)(frame + 0xB0), (const f32 *)(frame + 0xF0), 1.0f - o->unkB90, o->unkB90);
    return 0;
}
#endif
#endif

/* Action 1's step tables (0x20 bytes per set, by func_0061C490's a). */
typedef struct {
    u16 s[16];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
                           walking: 8 and 4); 6 running; 9 backing away (5: while aiming); 7, 8,
                           10, 11, 13, 14 turning in the other motions */
} StepSet;

typedef struct {
    s16 v[4];
} Rot4;

extern StepSet D_006DD930[];   /* [0] on ordinary floors, [1] on kind 3 */

void func_00635920(DrawObjFull *o);

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead. */
void func_00634670(DrawObjFull *o);
#ifdef NON_MATCHING   /* delay slots and the loops' index masking differ */
#ifndef VERSION_F2
void func_00634670(DrawObjFull *o) {
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    if (!(o->unk54A & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->unk38;
        p.y += 50.0f;
        was = o->unk174;
        func_005E5B40(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (D_006DD930[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    return;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->unkCE2 |= 0x20;
                return;
            case 3:
                if (o->unkBA0 & GAME(0x88, 0x28)) {
                    *(Vec3 *)o->unk38 = *(Vec3 *)o->unk44;
                    *(Rot4 *)&o->unk90 = *(Rot4 *)o->unkA0;
                    return;
                }
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == D_006DD930[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->unkCE2 |= 0x20;
                return;
            }
            return;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (D_006DD930[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->unkCE2 |= 0x20;
                return;
            case 3:
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == D_006DD930[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    return;
                }
                o->act[0] = 1;
                o->act[1] = D_006DD930[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->unkCE2 |= 0x20;
                return;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_006DD950[];

void func_00634670(DrawObjFull *o) {
    u8 frame[0x40];
    Vec3 v;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a3;
    u8 temp_s1;

    u8 var_v1;

    if (!(o->unk54A & 2) && (o->act[0] == 1)) {
        FIELD(&v.x, f32, 0) = o->unk38[0];
        FIELD(&v.x, f32, 4) = (f32)o->unk38[1];
        FIELD(&v.x, f32, 8) = (f32)o->unk38[2];
        v.y += 50.0f;
        temp_s1 = o->unk174;
        func_005E5B40(&v.x, (frame + 0x3F), 0xFF);
        switch ((temp_s1 & 0xFF)) {
        case 1:
        case 0:
        case 2:
            switch (FIELD(frame, u8, 0x3F)) {
            case 1:
            case 0:
            case 2:
                var_a3 = 0;
loop_15:
                temp_a2 = var_a3 & 0xFF;
                if (temp_a2 >= 0xC) {
                } else if (FIELD(((u8 *)D_006DD930 + ((var_a3 & 0xFF) * 2)), u16, 0x18) != o->act[1]) {
                    var_a3 = (var_a3 + 1) & 0xFF;
                    goto loop_15;
                }
                if (temp_a2 != 0xC) {
                    o->act[0] = 1;
                    o->act[1] = (u8)FIELD(((u8 *)D_006DD930 + ((var_a3 & 0xFF) * 2)), u16, 0);
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    var_v1 = o->unkCE2 | 0x20;
block_47:
                    o->unkCE2 = var_v1;
                }
                break;
            case 3:
                var_a1 = 0;
loop_22:
                temp_a2_2 = var_a1 & 0xFF;
                if (temp_a2_2 >= 0xC) {
                } else if (o->act[1] != FIELD(((u8 *)D_006DD930 + ((var_a1 & 0xFF) * 2)), u16, 0)) {
                    var_a1 = (var_a1 + 1) & 0xFF;
                    goto loop_22;
                }
                if (temp_a2_2 == 0xC) {
                    var_a1 = 0;
                }
                o->act[0] = 1;
                o->act[1] = (u8)D_006DD950[var_a1 & 0xFF];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                var_v1 = o->unkCE2 | 0x20;
                goto block_47;
            }
            break;
        case 3:
            switch (FIELD(frame, u8, 0x3F)) {
            case 1:
            case 0:
            case 2:
                var_a1_2 = 0;
loop_35:
                temp_a2_3 = var_a1_2 & 0xFF;
                if (temp_a2_3 >= 0xC) {
                } else if (FIELD(((u8 *)D_006DD930 + ((var_a1_2 & 0xFF) * 2)), u16, 0x18) != o->act[1]) {
                    var_a1_2 = (var_a1_2 + 1) & 0xFF;
                    goto loop_35;
                }
                if (temp_a2_3 == 0xC) {
                    var_a1_2 = 0;
                }
                o->act[0] = 1;
                o->act[1] = (u8)FIELD(((u8 *)D_006DD930 + ((var_a1_2 & 0xFF) * 2)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                var_v1 = o->unkCE2 | 0x20;
                goto block_47;
            case 3:
                var_a2 = 0;
loop_43:
                temp_a3 = var_a2 & 0xFF;
                if (temp_a3 >= 0xC) {
                } else if (o->act[1] != FIELD(((u8 *)D_006DD930 + ((var_a2 & 0xFF) * 2)), u16, 0)) {
                    var_a2 = (var_a2 + 1) & 0xFF;
                    goto loop_43;
                }
                if (temp_a3 != 0xC) {
                    o->act[0] = 1;
                    o->act[1] = (u8)D_006DD950[var_a2 & 0xFF];
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    var_v1 = o->unkCE2 | 0x20;
                    goto block_47;
                }
                break;
            }
            break;
        }
    }
}
#endif
#endif

/* Remembers o's position and heading as where it started. */
/* Whether the character is out of the game (gone, or status 0x5E0); with a != 0 always 0. */
u8 func_00634640(DrawObjFull *p, s32 a) {
    u8 r;

    if (a != 0) {
        return 0;
    }
    r = (p->unkBA0 & GAME(0x5E0, 0x1F0)) != 0;
    if (p->active == 0) {
        r = 1;
    }
    return r;
}

void func_00635920(DrawObjFull *o) {
    *(Vec3 *)o->unkD94 = *(Vec3 *)o->unk38;
    o->unkDA0 = o->unk92;
}

/* Clears o's turn request (0xD94-0xDA0). */
void func_00635950(DrawObjFull *o) {
    FIELD(o, s32, 0xD94) = 0;
    FIELD(o, s32, 0xD98) = 0;
    FIELD(o, s32, 0xD9C) = 0;
    FIELD(o, s16, 0xDA0) = 0;
}

/* Takes o's pending motion change (unkBA4 4): 0 none (or the step is 0xFF), 2 with flag 0x80,
   else 1. */
s32 func_00635970(DrawObjFull *o) {
    if (o->unkBA4 & 4) {
        o->unkBA4 &= ~4;
        o->unk520 = 0;
        if (o->act[2] == 0xFF) {
            return 0;
        }
        return (o->unkBA4 & 0x80) ? 2 : 1;
    }
    return 0;
}

/* The room script's second table (at its 0x8004): an entry per room object model (< 0x20). */
u8 func_00551690(u8 model) {
    if (model >= 0x20) {
        return 0;
    }
    return (*(u8 **)(D_00306590.script + 0x8004))[model];
}

f32 func_005E5C20(const f32 *p, f32 *normal, f32 *m, u8 *kind, s32 want, u8 *sub, u16 *id,
                  u8 doMtx);

/* The floor under p for character o (its height, normal, kind, sub-kind and id). */
void func_005E5AF0(DrawObjFull *o, f32 *p, s32 want) {
    f32 m[16];

    o->unk170 = func_005E5C20(p, o->unk178, m, &o->unk174, want, &o->unk175, &o->unk176, 0);
}

/* The floor under a character (50 above its feet), and its fall: on kind-3 ground the height it
   falls from (0x170) is reset; when it is hit (status 0x88) there, it goes back to where it was
   last frame (0x44, heading 0xA0). */
#ifndef VERSION_F2
void func_00634A10(DrawObjFull *o) {
    Vec3 p;

    p = *(Vec3 *)o->unk38;
    p.y += 50.0f;
    func_005E5AF0(o, &p.x, 0xFF);
    switch (o->unk174) {
    case 3:
        o->unk174 = 3;
        FIELD(o, u8, 0x553) = 0;
        if (o->unk188 != 0) {
            o->unk170 = o->unk184;
        } else {
            o->unk170 = 160.0f + o->unk38[1];
        }
        break;
    default:
        if (o->unk170 == p.y) {
            o->unk170 = o->unk38[1];
        }
        break;
    }
    if ((o->unkBA0 & GAME(0x88, 0x28)) && o->unk174 == 3) {
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unk44;
        *(Rot4 *)&o->unk90 = *(Rot4 *)o->unkA0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00634A10(DrawObjFull *o) {
    Vec3 v;

    f32 var_f0;

    FIELD(&v.x, f32, 0) = o->unk38[0];
    FIELD(&v.x, f32, 4) = (f32)o->unk38[1];
    FIELD(&v.x, f32, 8) = (f32)o->unk38[2];
    v.y += 50.0f;
    func_005E5AF0(o, &v.x, 0xFF);
    switch (o->unk174) {
    case 3:
        o->unk174 = 3;
        o->unk553 = 0;
        if (o->unk188 != 0) {
            var_f0 = o->unk184;
        } else {
            var_f0 = 160.0f + o->unk38[1];
        }
        o->unk170 = var_f0;
        break;
    case 0:
    case 1:
        o->unk188 = 0;
    default:
        if (o->unk170 == v.y) {
            var_f0 = o->unk38[1];
            o->unk170 = var_f0;
            break;
        }
        break;
    }
}
#endif

s32 func_0061E020(DrawObjFull *o);
void func_0058C0C0(DrawObjFull *o);
/* The breathing curve: (value, time) keys, ended by a time of -1. */
typedef struct {
    f32 val;
    f32 t;
} BreathKey;

extern BreathKey D_006D75A0[];  /* the own models' */
extern BreathKey D_006D75D0[];  /* the shared models' */
extern s8 D_0048BF88[];

/* The model's animation and two of its bones (0x60, 0x68). */
typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;

typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;        /* 0x14 */

extern NpcModelScale D_006E2490[];  /* per NPC model (from 1) */
extern f32 D_006E6CB0[][3];         /* per character: its size */
extern f32 D_00239E8C;
extern f32 D_00239E90;

/* Squashes the model when its head is under something low (0x874's height): the root's 0x74
   by how far, scaled to the character. */
void func_005A6720(DrawObjFull *o);
#ifdef NON_MATCHING   /* close: one load hoisted into a delay slot the original leaves empty */
void func_005A6720(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (D_0048BF88[0] && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    s = 0.0f;
    h = FIELD(b->unk54, f32, 0x34) - o->unk38[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case 0:
    case 1:
        s = o->unkAA8 * (o->unkB4[1] / (o->unkBB4 ? D_006E2490[o->unkBB4 - 1].scale : D_006E6CB0[o->unkB98][0]));
        break;
    case 2:
        s = o->unkAA8;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}
#endif

/* Breathing: while alive and not busy, sets two bones' 0x74 from the curve at the timer, then
   advances it by s (looping). */
void func_005A61C0(DrawObjFull *o, f32 s);
#ifdef NON_MATCHING   /* close: the loop-around keeps a different address in a register */
void func_005A61C0(DrawObjFull *o, f32 s) {
    BreathKey *k;
    ModelBones *b;

    if (o->unk54D == 0 && D_0048BF88[0] == 0 && FIELD(o, u16, 0x232) == 0 && o->unk544 > 0) {
        if ((u8)o->unkB99) {
            k = D_006D75D0;
        } else {
            k = D_006D75A0;
        }
        b = (ModelBones *)&o->model->unk0[0x820];
        FIELD(b->unk60, f32, 0x74) = ((f32)o->unkC50 - k[o->unkC52].t) *
                                     (k[o->unkC52 + 1].val - k[o->unkC52].val) /
                                     (k[o->unkC52 + 1].t - k[o->unkC52].t);
        FIELD(b->unk60, f32, 0x74) += k[o->unkC52].val;
        FIELD(b->unk68, f32, 0x74) = FIELD(b->unk60, f32, 0x74);
        s *= D_00306590.unkC ? 2.0f : 1.0f;
        o->unkC50 = (f32)o->unkC50 + s;
        if (!((f32)o->unkC50 < k[o->unkC52 + 1].t)) {
            o->unkC52++;
            if (k[o->unkC52 + 1].t == -1.0f) {
                o->unkC50 = (f32)o->unkC50 - k[o->unkC52].t;
                o->unkC52 = 0;
            }
        }
    }
}
#endif

/* The kind 0x81 surface at o (looked for from 1000 above it): 0x188 whether there is one, 0x184
   its height. */
void func_00634B40(DrawObjFull *o) {
    f32 p[3];
    f32 *y;
    u8 kind;

    y = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->unk38;
    *y += 1000.0f;
    *y = func_005E5B40(p, &kind, 0x81);
    if (kind == 0x81) {
        o->unk184 = *y;
        o->unk188 = 1;
    } else {
        o->unk184 = 0.0f;
        o->unk188 = 0;
    }
}

void func_0064C620(DrawObjFull *o, s32 kind);
void func_0062F130(DrawObjFull *o);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
/* A player's frame counters (0xD2C, 0xD28): counting unless stopped (-1). */
void func_00635310(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD2C != -1) {
        o->unkD2C++;
    }
}

void func_00635360(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}
extern u8 D_0048BF7E[];
s32 func_006AC490(void);
void func_006AE930(void);
extern s16 D_0023BB98;

/* (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once
   func_006AC490 says so. */
void func_005C41A0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close: register pair swapped; the outer default's branch */
void func_005C41A0(DrawObjFull *o) {
    s32 k;
    u8 w;

    if (o->type != 0) {
        return;
    }
    w = D_0048BF7E[0];
    k = o->kind + 1;
    if (k != w) {
        return;
    }
    switch (w) {
    case 1:
    case 2:
    case 3:
    case 4:
        switch (D_0023BB98) {
        default:
            if (k == w && !func_006AC490()) {
                D_0048BF7E[0] = 0;
                return;
            }
            break;
        case 1:
            if (w == 0) {
                func_006AE930();
            }
            break;
        }
        break;
    default:
        break;
    }
}
#endif
void func_0062E1E0(DrawObjFull *o, s32 a);

/* Out of health, standing or walking (action 1, 2): NPCs die at once (action 4/0); players
   die (4/3, 0xBA0 |= 0x120) unless something holds them (0x1F0: 0x80 waits 0xC5E frames for
   0xBA4 & 0x100, 0x10 stops it). */
void func_0062EE10(DrawObjFull *o) {
    s32 f;

    if (D_0048BF88[0] == 0 && D_0023BB98 != 1 && o->unk544 == 0) {
        switch (o->act[0]) {
        case 1:
        case 2:
            f = o->unkBA0;
            if (!(f & GAME(0x1F0, 0x1E8))) {
                if (o->type == 1) {
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else if (o->unkBA4 & 0x100) {
                    func_0062E1E0(o, 0);
                }
            } else if (f & GAME(0x80, 0x20)) {
                if (o->unkC5E != 0) {
                    o->unkC5E--;
                }
                if (o->unkC5E == 0 && (o->unkBA4 & 0x100)) {
                    o->unkBA0 |= GAME(0x120, 0x140);
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            } else if (!(f & GAME(0x10, 0x8))) {
                o->unkBA0 = f | GAME(0x120, 0x140);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 3;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            break;
        }
    }
}
extern u8 D_0048AEA8[];

/* Drops what the player was doing for a reaction: 0x200000 and the motion's hold cleared, and
   (when 0xBD0 held the controls) the buttons let go. */
void func_005F4C20(DrawObjFull *o) {
    D_0048AEA8[0] = 0;
    o->unkBA0 &= ~GAME(0x200000, 0x1000);
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}

extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*D_006DDB30[])(DrawObjFull *o);    /* action 1's steps */

s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061D090(DrawObjFull *o);
s32 func_0061E810(DrawObjFull *o);
s32 func_0061D0F0(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0061E3E0(DrawObjFull *o);
s32 func_0061E3F0(DrawObjFull *o);
s32 func_0061CE50(DrawObjFull *o);
s32 func_0061CF40(DrawObjFull *o);
s32 func_0061D000(DrawObjFull *o);
s32 func_0061C580(DrawObjFull *o, s32 a);

#include "weapon.h"
s32 func_0062D6A0(DrawObjFull *o);
s32 func_005561A0(DrawObjFull *o, u8 item);
s32 func_0061DB40(DrawObjFull *o);

/* The standing step's checks: each starts its action (1 when it did). */

/* Walking forward (up). */
#ifndef VERSION_F2
s32 func_0061C490(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[3];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006DD936[];

s32 func_0061C490(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD936 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* Running (up with run held). */
s32 func_0061C4F0(DrawObjFull *o, u8 set);
#ifdef NON_MATCHING   /* close: which instruction fills one branch's delay slot */
#ifndef VERSION_F2
s32 func_0061C4F0(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->unkBA0 & 8) {
        return 0;
    }
    c = o->ctrl.cur;
    if (c & 0x10) {
        if (c & 1) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[6];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006DD93C[];

s32 func_0061C4F0(DrawObjFull *o, u8 set) {
    if (o->unkBA0 & 0x28) {
        return 0;
    }
    if ((o->ctrl.cur & 0x10) && (o->ctrl.cur & 1)) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD93C + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif
#endif

s32 func_0061C580(DrawObjFull *o, s32 a) {
    return 0;
}

/* Backing away (down). */
#ifndef VERSION_F2
s32 func_0061C590(DrawObjFull *o, u8 set) {
    if (o->unkBA0 & GAME(0x80, 0x20)) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[9];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006DD93A[];
extern u8 D_006DD942[];

s32 func_0061C590(DrawObjFull *o, u8 set) {
    s32 temp_a2;

    temp_a2 = set & 0xFF;
    if ((o->unkBA0 & 0x20) && (temp_a2 == 0)) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD93A + (temp_a2 * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD942 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* Aiming (0x400 at the nearest target, 0x40 at nothing): action 2. */
s32 func_0061CE50(DrawObjFull *o) {
    if (o->unkBA0 & GAME(0x98, 0x28)) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 1)) {
        return 0;
    }
    if (o->ctrl.cur & 0x400) {
        o->unk24 = func_0062D6A0(o);
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.cur & 0x40) {
        o->unkCDC = 0xFF;
        o->unk24 = 0;
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}

/* The quick turn (run pressed while backing away). */
#ifdef NON_MATCHING   /* close: which instruction fills one branch's delay slot */
s32 func_0061CF40(DrawObjFull *o) {
    if (o->unkBA0 & GAME(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB9B == 3) {
        return 0;
    }
    if ((u16)o->unkCA8 != 0 && !(D_006E5940[(u16)o->unkCA8].flags & 4)) {
        return 0;
    }
    if (o->ctrl.pressed & 0x10) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = 0x15;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

/* Using the item in hand (0x800). */
#ifdef NON_MATCHING   /* close: which instruction fills one branch's delay slot */
s32 func_0061D000(DrawObjFull *o) {
    if (o->unkBA0 & GAME(0x98, 0x28)) {
        return 0;
    }
    if (o->unkC7C != 0) {
        if (func_005561A0(o, o->unkC7C) && (o->ctrl.pressed & 0x800)) {
            o->act[0] = 1;
            o->act[1] = 0x38;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

/* (Busy, 0xBA0 & 0x80) 0x20 pressed: step 0xB7. */
s32 func_0061D090(DrawObjFull *o) {
    if (!(o->unkBA0 & GAME(0x80, 0x20))) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    o->act[0] = 1;
    o->act[1] = 0xB7;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
}

/* The right stick flicked (0xF00000): up for step 0x11, down for 0x3C. */
#ifdef NON_MATCHING   /* close: which instruction fills one branch's delay slot */
s32 func_0061D0F0(DrawObjFull *o) {
    s32 q;

    if (o->unkBA0 & GAME(0x98, 0x28)) {
        return 0;
    }
    if (o->ctrl.cur & 0x80) {
        return 0;
    }
    if (!(o->ctrl.pressed & 0xF00000)) {
        return 0;
    }
    q = ((o->ctrl.langle + 0x2000) & 0xC000) >> 14;
    if (q == 0 && o->unk54F != 0x1E) {
        o->act[0] = 1;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (q == 2) {
        if (o->unk54F != 0x42) {
            o->act[0] = 1;
            o->act[1] = 0x3C;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

s32 func_0061D1E0(DrawObjFull *o) {
    return 0;
}

/* 0x20 pressed (or a partner): func_0061DB40's, unless ours with 0x8000 and no map request. */
s32 func_0061DE60(DrawObjFull *o) {
    if (o->type == 0 && !(o->ctrl.pressed & 0x20)) {
        return 0;
    }
    if (func_001AF540(o) == 1 && (o->ctrl.pressed & 0x8000) && D_0048BF7E[0] == 0) {
        return 0;
    }
    return func_0061DB40(o) != 0;
}

s32 func_0061DEF0(DrawObjFull *o) {
    return 0;
}

s32 func_0061E3E0(DrawObjFull *o) {
    return 0;
}

s32 func_0061E3F0(DrawObjFull *o) {
    return 0;
}

/* (Character 1, ours) 0x10 with 0x440 held: action 2/0x15/10. */
#ifdef NON_MATCHING   /* close: which instruction fills one branch's delay slot */
s32 func_0061E810(DrawObjFull *o) {
    u32 c;

    if (o->unkBA0 & GAME(0x98, 0x28)) {
        return 0;
    }
    if (o->unkB98 == 1) {
        if (o->kind == D_0048BF7D[0] && ((c = o->ctrl.cur) & 0x10) && (c & 0x440)) {
            o->act[0] = 2;
            o->act[1] = GAME(0x15, 0x1F);
            o->act[2] = 10;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
u8 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Probes dist ahead of o (10 up) for what is there (mask, 0: all but walls): its kind (0x528 the
   point, 0x534 the surface), 0 for nothing. */
#ifndef VERSION_F2
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
    s32 kind;
    f32 p[3];

    if (mask == 0) {
        mask = 0xFFFF003E;
    }
    p[0] = o->unk38[0] + dist * func_003400C0(o->unk92);
    p[2] = o->unk38[2] + dist * func_00340100(o->unk92);
    p[1] = 10.0f + o->unk38[1];
    o->unk540 = func_005494C0(o->unk38, p, o->unk528, o->unk534, mask, b, &kind);
    if (o->unk540) {
        return kind;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
    Vec3 v;
    s32 sp5C;

    s32 var_s1;

    var_s1 = mask;
    if (var_s1 == 0) {
        var_s1 = -0xFFC2;
    }
    v.x = o->unk38[0] + (dist * func_003400C0(o->unk92));
    v.z = o->unk38[2] + (dist * func_00340100(o->unk92));
    v.y = 10.0f + o->unk38[1];
    o->unk540 = func_005494C0(o->unk38, &v.x, o->unk528, o->unk534, var_s1, b, &sp5C);
    if (o->unk540 != 0) {
        return (u16)sp5C;
    }
    return 0;
}
#endif
s32 func_00635500(DrawObjFull *o, s32 angle, f32 dist);
f32 func_00191A70(f32 x);

/* A place dist off the wall ahead (unk528, facing unk534) for o, looking at it, into unkC34 and unkC4C; 0 when he
   doesn't face it within angle (0: any). */
#ifndef VERSION_F2
s32 func_00635500(DrawObjFull *o, s32 angle, f32 dist) {
    f32 v[3];
    s16 a;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    a = (s16)func_00346C50(v, o->unk534);
    if ((s16)angle != 0 && !(func_00191A70((f32)(s16)(o->unk92 - (a + 0x8000))) <= (f32)angle)) {
        return 0;
    }
    o->unkC34[0] = o->unk528[0] + dist * func_003400C0(a);
    o->unkC34[2] = o->unk528[2] + dist * func_00340100(a);
    o->unkC34[1] = o->unk38[1];
    o->unkC4C = a + 0x8000;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00635500(DrawObjFull *o, s32 angle, f32 dist) {
    u8 frame[0x60];

    s64 temp_s0;

    FIELD(frame, f32, 0x50) = 0.0f;
    FIELD(frame, s32, 0x54) = 0;
    FIELD(frame, s32, 0x58) = 0;
    temp_s0 = (s16)(func_00346C50((const f32 *)(frame + 0x50), o->unk534));
    if (((s16)(angle)) != 0) {
        if (!(func_00191A70((f32)((s16)((o->unk92 - (((s16)(temp_s0)) + 0x8000))))) <= (f32)angle)) {
            return 0;
        }
        o->unkABC[0] = o->unk528[0] + (dist * func_003400C0((s16)temp_s0));
        o->unkABC[2] = o->unk528[2] + (dist * func_00340100((s16)temp_s0));
        o->unkABC[1] = o->unk38[1];
        o->unkAC8 = ((s16)(temp_s0)) + 0x8000;
        return 1;
    }
    o->unkABC[0] = o->unk528[0] + (dist * func_003400C0((s16)temp_s0));
    o->unkABC[2] = o->unk528[2] + (dist * func_00340100((s16)temp_s0));
    o->unkABC[1] = o->unk38[1];
    o->unkAC8 = ((s16)(temp_s0)) + 0x8000;
    return 1;
}
#endif
s32 func_0067D6C0(DrawObjFull *o);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
f32 func_001917C0(const f32 *a, const f32 *b);
f32 func_00340100(s16 a);
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a);

/* Sets off the trigger zones at the player (what 0), just ahead of it (1, 3) or what is in
   front of it (2, func_005AC0F0), for zone kind kind. */
#ifndef VERSION_F2
void func_00631760(DrawObjFull *o, u8 what, s32 kind) {
    f32 p[3];

    switch (what) {
    case 0:
        p[0] = o->unk38[0];
        p[1] = o->unk38[1];
        p[2] = o->unk38[2];
        func_005ABBE0(50.0f, p, o, kind);
        break;
    case 1:
        p[0] = o->unk38[0] + (46.0f + o->unk1B4[0]) * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + (46.0f + o->unk1B4[0]) * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        func_005ABBE0(50.0f, p, o, kind);
        break;
    case 2:
        p[0] = o->unk38[0] + 46.0f * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + 46.0f * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        func_005AC0F0(p, o, o->unkCB0);
        break;
    case 3:
        p[0] = o->unk38[0] + o->unk1B4[0] * func_003400C0(o->unk92);
        p[2] = o->unk38[2] + o->unk1B4[0] * func_00340100(o->unk92);
        p[1] = o->unk38[1];
        func_005ABBE0(60.0f, p, o, kind);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00631760(DrawObjFull *o, u8 what, s32 kind) {
    u8 frame[0x50];
    f32 var_f20;
    s32 temp_a0;

    temp_a0 = what & 0xFF;
    if (temp_a0 != 3) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                FIELD(frame, f32, 0x40) = o->unk38[0];
                FIELD(frame, f32, 0x44) = o->unk38[1];
                FIELD(frame, f32, 0x48) = o->unk38[2];
                func_005ABBE0(50.0f, (f32 *)(frame + 0x40), o, kind);
                return;
            }
            var_f20 = 46.0f;
            if ((kind & 0xFF) == 6) {
                var_f20 = 46.0f + 7.0f;
            }
            FIELD(frame, f32, 0x40) = o->unk38[0] + ((var_f20 + o->unk1B4[0]) * func_003400C0(o->unk92));
            FIELD(frame, f32, 0x48) = o->unk38[2] + ((var_f20 + o->unk1B4[0]) * func_00340100(o->unk92));
            FIELD(frame, f32, 0x44) = o->unk38[1];
            func_005ABBE0(50.0f, (f32 *)(frame + 0x40), o, kind);
            return;
        }
        FIELD(frame, f32, 0x40) = o->unk38[0] + (46.0f * func_003400C0(o->unk92));
        FIELD(frame, f32, 0x48) = o->unk38[2] + (46.0f * func_00340100(o->unk92));
        FIELD(frame, f32, 0x44) = o->unk38[1];
        func_005AC0F0((f32 *)(frame + 0x40), o, o->unkCB0);
        return;
    }
    FIELD(frame, f32, 0x40) = o->unk38[0] + (o->unk1B4[0] * func_003400C0(o->unk92));
    FIELD(frame, f32, 0x48) = o->unk38[2] + (o->unk1B4[0] * func_00340100(o->unk92));
    FIELD(frame, f32, 0x44) = o->unk38[1];
    func_005ABBE0(60.0f, (f32 *)(frame + 0x40), o, kind);
}
#endif

/* What is ahead (func_0062DAE0's kinds, 55 ahead, 75 in danger, behind when backing): 0x20 at
   a step, ledge or the like starts climbing it (1/0x13, 0x47, 0x14, 0x3B, 0x56-0x58); then a
   wall 96 ahead pushed against for a second (ours) func_00631760 and func_0061D7A0. 1 when an
   action started. */
#ifdef NON_MATCHING   /* close: the push-against-a-wall tail's branches and one delay slot */
#ifndef VERSION_F2
s32 func_0061D1F0(DrawObjFull *o) {
    f32 v[3];
    f32 d;
    f32 a;
    s32 k;
    u16 w;

    if (o->unkBA0 & 8) {
        return 0;
    }
    if (o->unk174 == 1) {
        return 0;
    }
    if (o->unkB9B == 2) {
        d = 75.0f;
    } else {
        d = 55.0f;
    }
    if (o->unk54F == 2) {
        d = -d;
    }
    k = func_0062DAE0(o, -1, 0, d);
    switch ((u16)k) {
    case 4:
    case 0x10:
        if ((o->ctrl.pressed & 0x20) && func_00635500(o, 0x2000, 50.0f)) {
            if (k == 4) {
                o->act[0] = 1;
                o->act[1] = 0x13;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 1;
                o->act[1] = 0x47;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            func_0064C620(o, 6);
            return 1;
        }
        break;
    case 8:
    case 0x20:
        if (o->ctrl.pressed & 0x20) {
            if ((o->unkBA0 & GAME(0x4000, 0x1000000)) && !(s8)func_0067D6C0(o)) {
                break;
            }
            if (func_00635500(o, 0x2000, 50.0f)) {
                if (k == 8) {
                    o->act[0] = 1;
                    o->act[1] = 0x14;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x3B;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
                func_0064C620(o, 6);
                return 1;
            }
        }
        break;
    case 0x40:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)func_00635500(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 6);
            return 1;
        }
        break;
    case 0x100:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)func_00635500(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x58;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 6);
            return 1;
        }
        break;
    case 0x80:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)func_00635500(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 6);
            return 1;
        }
        break;
    case 0x800:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)func_00635500(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x56;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 6);
            return 1;
        }
        break;
    case 0x200:
        if (o->ctrl.pressed & 0x20) {
            if (!(u8)func_00635500(o, 0x2000, 50.0f)) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0x57;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 6);
            return 1;
        }
        break;
    }
    w = func_0062DAE0(o, -1, 0, o->unk54F == 2 ? -96.0f : 96.0f);
    if (w != 2) {
        o->unkCDE = 0;
    }
    switch (w) {
    case 2:
        if (func_001AF540(o) == 1 && !(o->unkBA0 & GAME(0x90, 0x28))) {
            if (o->ctrl.cur & 1) {
                v[0] = -1.0f * o->unk534[0];
                v[1] = -1.0f * o->unk534[1];
                v[2] = -1.0f * o->unk534[2];
                a = func_001917C0((f32 *)&o->unkA8, v);
                if (a < func_00340100(0x2000)) {
                    o->unkCDE = 0;
                } else {
                    o->unkCDE++;
                    if (o->unkCDE >= (D_00306590.unkC ? 30 : 60)) {
                        func_00631760(o, 1, 5);
                        o->unkCDE = 0;
                        if (func_0061D7A0(o, 0)) {
                            func_0064C620(o, 3);
                            return 1;
                        }
                    }
                }
            } else {
                o->unkCDE = 0;
            }
        }
        break;
    case 0:
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_0063DF80(void *arg0);
void func_0064E360(DrawObjFull *o, s32 a, u8 b);
s32 func_0067D590(u8 thing, DrawObjFull *o);
s32 func_0067DA50(s8 *item, f32 *p);

s32 func_0061D1F0(DrawObjFull *o) {
    u8 frame[0x50];
    f32 temp_f20;
    f32 var_f12;
    f32 var_f12_2;
    s32 temp_s0;
    s32 temp_v1;

    if (o->unkBA0 & 8) {
        goto block_66;
    }
    if (o->unk174 == 1) {
        return 0;
    }
    if (o->unkB9B == 2) {
        var_f12 = 75.0f;
    } else {
        var_f12 = 55.0f;
    }
    if (o->unk54F == 2) {
        var_f12 = -var_f12;
    }
    temp_s0 = func_0062DAE0(o, -1, 0, var_f12) & 0xFFFF;
    if (o->unk54F == 0x16) {
        goto block_66;
    }
    if (temp_s0 != 0x80) {
        if (temp_s0 != 0x100) {
            if (temp_s0 != 0x40) {
                if ((temp_s0 != 0x20) && (temp_s0 != 8)) {
                    if ((temp_s0 != 0x10) && (temp_s0 != 4)) {
                        goto block_49;
                    }
                    if ((o->ctrl.pressed & 0x20) && (func_00635500(o, 0x2000, 50.0f) != 0)) {
                        if (func_0067DA50((s8 *) &o->unkCB0, o->unk38) != 0) {
                            func_0064E360(o, 6U, o->unkCB0);
                        }
                        if (temp_s0 == 4) {
                            o->act[0] = 1;
                            o->act[1] = 0x13;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        } else {
                            o->act[0] = 1;
                            o->act[1] = 0x47;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                        func_0064C620(o, 3U);
                        return 1;
                    }
                    goto block_49;
                }
                if ((o->ctrl.pressed & 0x20) && (func_00635500(o, 0x2000, 50.0f) != 0)) {
                    if (F2_func_0063DF80(o) != 0) {
                        if ((func_001AF510() != 0) || (((s8)(func_0067D590(o->unkCB0, o))) != 0)) {
                            func_0064E360(o, 5U, o->unkCB0);
                            goto block_33;
                        }
                        goto block_49;
                    }
block_33:
                    if (temp_s0 == 8) {
                        o->act[0] = 1;
                        o->act[1] = 0x14;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    } else {
                        o->act[0] = 1;
                        o->act[1] = 0x3B;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    }
                    func_0064C620(o, 3U);
                    return 1;
                }
                goto block_49;
            }
            if (o->ctrl.pressed & 0x20) {
                if (!(func_00635500(o, 0x2000, 50.0f) & 0xFF)) {
                    goto block_66;
                }
                o->act[0] = 1;
                o->act[1] = 0x56;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 3U);
                return 1;
            }
            goto block_49;
        }
        if (o->ctrl.pressed & 0x20) {
            if (!(func_00635500(o, 0x2000, 50.0f) & 0xFF)) {
                goto block_66;
            }
            o->act[0] = 1;
            o->act[1] = 0x58;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 3U);
            return 1;
        }
        goto block_49;
    }
    if (o->ctrl.pressed & 0x20) {
        if (!(func_00635500(o, 0x2000, 50.0f) & 0xFF)) {
            goto block_66;
        }
        o->act[0] = 1;
        o->act[1] = 0x57;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 3U);
        return 1;
    }
block_49:
    if (o->unk54F == 2) {
        var_f12_2 = -96.0f;
    } else {
        var_f12_2 = 96.0f;
    }
    temp_v1 = func_0062DAE0(o, -1, 0, var_f12_2) & 0xFFFF;
    if (temp_v1 != 2) {
        o->unkCDE = 0;
    }
    if (temp_v1 != 0) {
        if (temp_v1 != 2) {
            goto block_66;
        }
        if ((func_001AF540(o) == 1) && !(o->unkBA0 & 0x28)) {
            if (o->ctrl.cur & 1) {
                FIELD(frame, f32, 0x40) = -1.0f * o->unk534[0];
                FIELD(frame, f32, 0x44) = -1.0f * o->unk534[1];
                FIELD(frame, f32, 0x48) = -1.0f * o->unk534[2];
                temp_f20 = func_001917C0((f32 *) &o->unkA8, (const f32 *)(frame + 0x40));
                if (temp_f20 < func_00340100(0x2000)) {
                    goto block_65;
                }
                o->unkCDE += 1;
                if ((s32) o->unkCDE >= ((D_00306590.unkC == 0) ? 0x3C : 0x1E)) {
                    func_00631760(o, 1U, 5);
                    o->unkCDE = 0;
                    if (func_0061D7A0(o, 0U) != 0) {
                        func_0064C620(o, 3U);
                        return 1;
                    }
                }
                goto block_66;
            }
block_65:
            o->unkCDE = 0;
            goto block_66;
        }
block_66:

        return 0;
    }
    return 0;
}
#endif
#endif

void func_00637B90(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_001AF240(u8 player);
extern u16 D_006DD9B0[][2];     /* per zone action: its step (alone, and from 0x61D9A0's b) */

/* A zone's action for the player (0xAB8 asked, 0xAB9 which): the step D_006DD9B0 gives (while
   busy only some), or with b 0 and not walking, func_00637B90/func_006373F0 and func_001AF240.
   1 when it acted. */
#ifdef NON_MATCHING   /* close: an extra mask of the zone action before the compares; one branch order */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0061D7A0(DrawObjFull *o, u8 b) {
    if (!o->unkAB8) {
        return 0;
    }
    o->unkAB8 = 0;
    if (!o->unkAB9) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x80, 0x20)) {
        if (o->unkAB9 != 0x2F && o->unkAB9 != 0x30 && o->unkAB9 != 0x20 && o->unkAB9 != 0x1F &&
            o->unkAB9 != 7 && o->unkAB9 != 0x29 && o->unkAB9 != 0x1A && o->unkAB9 != 2 &&
            o->unkAB9 != 1) {
            return 0;
        }
    }
    if (b == 0 && o->act[0] != 1 && o->type == 0) {
        if (func_001AF540(o) == 1) {
            func_00637B90(o);
        } else if (func_001AF4D0() == 1) {
            func_006373F0(o);
            o->unkBD0 = 0;
        }
        func_001AF240(o->kind);
        return 1;
    }
    o->act[0] = 1;
    o->act[1] = D_006DD9B0[o->unkAB9][b];
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    switch (o->unkAB9) {
    case 0:
        return 1;
    case 1:
    case 2:
        if (b == 0) {
            o->act[0] = 1;
            o->act[1] = o->unkABA ? 0x17 : 0x18;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    }
    return 1;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061D7A0(DrawObjFull *o, u8 b) {
    s32 var_s0;

    if (o->unkAB8 == 0) {
        return 0;
    }
    o->unkAB8 = 0;
    if (o->unkAB9 == 0) {
        return 0;
    }
    var_s0 = b & 0xFF;
    if (o->unkBA0 & 0x20) {
        if ((o->unkAB9 != 0x2F) && (o->unkAB9 != 0x30) && (o->unkAB9 != 0x20) && (o->unkAB9 != 0x1F) && (o->unkAB9 != 7) && (o->unkAB9 != 0x29) && (o->unkAB9 != 0x1A) && (o->unkAB9 != 2) && (o->unkAB9 != 1)) {
            return 0;
        }
        var_s0 = b & 0xFF;
        goto block_16;
    }
block_16:
    if (var_s0 == 0) {
        switch (o->act[0]) {
        case 2:
            if (o->act[1] != 0x32) {
            default:
                if (o->type == 0) {
                    if (func_001AF540(o) == 1) {
                        func_00637B90(o);
                    } else if (func_001AF4D0() == 1) {
                        func_006373F0(o);
                        o->unkBD0 = 0;
                    }
                    func_001AF240((s32)o->kind);
                } else {
                    goto block_28;
                }
            } else {
            case 1:
                goto block_28;
            }
            break;
        }
    } else {
block_28:
        o->act[0] = 1;
        o->act[1] = (u8)D_006DD9B0[o->unkAB9][b & 0xFF];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        switch (o->unkAB9) {
        case 0:
            break;
        case 1:
        case 2:
            if (var_s0 == 0) {
                o->act[0] = 1;
                o->act[1] = (o->unkABA == 0) ? 0x18 : 0x17;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            break;
        }
    }
    return 1;
}
#endif
#endif

void func_0064E360(DrawObjFull *o, s32 a, u8 b);

/* (Also with the map up) the item and pick-up checks (func_0061D7A0), held 0xAB8 (in motion
   0x16: step 0xDD), and standing idle (0xBBD frames; 20/40 in motions 1, 3 starts step 0xAE
   for 900/1800 frames). 1 when an action started. */
#ifdef NON_MATCHING   /* close: one branch's delay slot (the original leaves a nop before the shared return 0) */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0061D9A0(DrawObjFull *o) {
    u8 old = o->unkBBD;

    func_00631760(o, 3, 7);
    func_00631760(o, 3, 1);
    if (o->unkAD4) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8) {
        switch (o->unk54F) {
        case 0x16:
            o->unkAB8 = 0;
            if (!o->unkAB9) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0xDD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    if (func_0061D7A0(o, 0)) {
        func_0064C620(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & GAME(0x90, 0x28))) {
        if (o->unkBBD >= (D_00306590.unkC ? 20 : 40)) {
            switch (o->unk54F) {
            case 1:
            case 3:
                o->unkC = D_00306590.unkC ? 900 : 1800;
                o->act[0] = 1;
                o->act[1] = 0xAE;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064E360(o, 3, o->unkCB0);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061D9A0(DrawObjFull *o) {
    u8 temp_s0;

    temp_s0 = o->unkBBD;
    func_00631760(o, 3, 7);
    func_00631760(o, 3, 8);
    if (o->unkAD4 != 0) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8 != 0) {
        if ((o->type == 0) && (o->isNpc == 0)) {
            func_005C4260();
        }
        if (o->unk54F != 0x16) {
            goto block_12;
        }
        o->unkAB8 = 0;
        if (o->unkAB9 == 0) {
            
                        return 0;
        }
        o->act[0] = 1;
        o->act[1] = 0xDD;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
block_12:
    if (func_0061D7A0(o, 0) != 0) {
        func_0064C620(o, 3);
        return 1;
    }
    if (o->unkBBD == (temp_s0 & 0xFF)) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & 0x28)) {
        if ((s32)o->unkBBD >= ((D_00306590.unkC == 0) ? 0x28 : 0x14)) {
            switch (o->unk54F) {
            case 3:
            case 1:
                o->unkC = (D_00306590.unkC == 0) ? 0x708 : 0x384;
                o->act[0] = 1;
                o->act[1] = 0xAE;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064E360(o, 3, o->unkCB0);
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
#endif
#endif

/* Turning (left 8, right 4 in 0xF80): standing turns at once; walking and the other motions
   turn their way, pressed (0xF78) for a quick turn, held (act[2] 1) to keep turning. */
#ifndef VERSION_F2
s32 func_0061C650(DrawObjFull *o, u8 set) {
    u32 c;
    u32 p;

    switch (o->unk54F) {
    case 0:
    case 0x21:
    case 0x2D:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        } else if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[4];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    case 2:
    case 0x23:
    case 0x2F:
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            c = o->ctrl.cur;
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[4];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[5];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            break;
        }
        if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[11];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[10];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[11];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[10];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    case 3:
    case 0x24:
        if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[7];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[8];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[7];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[8];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    case 4:
        if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
            p = o->ctrl.pressed;
            if (p & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[13];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (p & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[set].s[14];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
        }
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[13];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[14];
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    default:
        c = o->ctrl.cur;
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006DD932[];
extern u8 D_006DD934[];
extern u8 D_006DD938[];
extern u8 D_006DD93E[];
extern u8 D_006DD940[];
extern u8 D_006DD944[];
extern u8 D_006DD946[];

s32 func_0061C650(DrawObjFull *o, u8 set) {
    s32 temp_a2_3;

    switch (o->unk54F) {
    default:
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD932 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD934 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    case 0:
    case 0x21:
    case 0x2D:
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD932 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD934 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    case 1:
    case 0x22:
    case 0x2E:
        if (!(o->unkBA0 & 0x800000)) {
            if (o->ctrl.pressed & 8) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD938 + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (o->ctrl.pressed & 4) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD93A + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            goto block_21;
        }
block_21:
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD938 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD93A + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    case 2:
    case 0x23:
    case 0x2F:
        if (o->unkBA0 & 0x20) {
            temp_a2_3 = set & 0xFF;
            if (temp_a2_3 == 0) {
                if (o->ctrl.cur & 8) {
                    o->act[0] = 1;
                    o->act[1] = (u8)FIELD((D_006DD938 + (temp_a2_3 * 0x18)), u16, 0);
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return 1;
                }
                if (o->ctrl.cur & 4) {
                    o->act[0] = 1;
                    o->act[1] = (u8)FIELD((D_006DD93A + (temp_a2_3 * 0x18)), u16, 0);
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return 1;
                }
                return 0;
            }
        }
        if (!(o->unkBA0 & 0x800000)) {
            if (o->ctrl.pressed & 8) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD946 + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (o->ctrl.pressed & 4) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD944 + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            goto block_36;
        }
block_36:
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD946 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD944 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    case 3:
    case 0x24:
        if (!(o->unkBA0 & 0x800000)) {
            if (o->ctrl.pressed & 8) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD93E + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (o->ctrl.pressed & 4) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD940 + ((set & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            goto block_45;
        }
block_45:
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD93E + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD940 + ((set & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
}
#endif

s32 func_006332D0(DrawObjFull *o);
void func_006321D0(DrawObjFull *o);

/* (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing
   0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's
   none (out of those steps it is put at the end at once). 0x54A & 0x4000: func_006332D0 says it
   can't be pushed (any push is dropped). */
s32 func_00632DC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* same code; ours merges the two copies of the put-at-the-end tail and fills the case delay slots */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00632DC0(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (!func_001AF510()) {
        return 0;
    }
    if (func_001AF4D0() == 1) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind == D_0048BF7D[0]) {
        return 0;
    }
    if (!(o->unk54A & 0x4000)) {
        if (func_006332D0(o)) {
            o->unk54A &= ~0x4000;
        } else {
            o->unk54A |= 0x4000;
        }
    }
    if (o->unk54A & 0x4000) {
        o->unkD90 = 0;
        o->unkD80[0] = 0.0f;
        o->unkD80[1] = 0.0f;
        o->unkD80[2] = 0.0f;
        o->unkD8E = 0;
        return 0;
    }
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
        case 1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            func_00632180(o);
            vy = &o->unkD80[1];
            vz = &o->unkD80[2];
            o->unk38[0] += o->unkD80[0];
            o->unk38[1] += *vy;
            o->unk38[2] += *vz;
            o->unk92 += o->unkD8E;
            func_006321D0(o);
            if (o->unkD90 == 0) {
                return 0;
            }
            if (--o->unkD90 != 0) {
                o->unk54A |= 1;
                return 2;
            }
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
            o->unk92 = o->unkD8C;
            if (o->unkD90 == 0) {
                o->unkD80[0] = 0.0f;
                *vy = 0.0f;
                *vz = 0.0f;
                o->unkD8E = 0;
            }
            return 1;
        default:
            if (o->unkD90 != 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
                o->unk92 = o->unkD8C;
                o->unkD90 = 0;
                o->unkD80[0] = 0.0f;
                o->unkD80[1] = 0.0f;
                o->unkD80[2] = 0.0f;
                o->unkD8E = 0;
            }
            return 0;
        }
    default:
        if (o->unkD90 != 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)o->unkD74;
            o->unk92 = o->unkD8C;
            o->unkD90 = 0;
            o->unkD80[0] = 0.0f;
            o->unkD80[1] = 0.0f;
            o->unkD80[2] = 0.0f;
            o->unkD8E = 0;
        }
        return 0;
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00632DC0(DrawObjFull *o) {
    s32 var_v0;

    u16 var_v0_2;

    if (func_001AF510() == 0) {
        return 0;
    }
    if (func_001AF4D0() == 1) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind == D_0048BF60.unk1D) {
        return 0;
    }
    if (!(o->unk54A & 0x4000)) {
        if (func_006332D0(o) != 0) {
            var_v0_2 = o->unk54A & 0xBFFF;
        } else {
            var_v0_2 = o->unk54A | 0x4000;
        }
        o->unk54A = var_v0_2;
    }
    if (o->unk54A & 0x4000) {
        o->unkD90 = 0;
        var_v0 = 0;
        o->unkD80[0] = 0.0f;
        o->unkD80[1] = 0.0f;
        o->unkD80[2] = 0.0f;
        goto block_25;
    }
    if (func_006332D0(o) == 0) {
        if (o->unkD90 != 0) {
            o->unk38[0] = o->unkD74[0];
            o->unk38[1] = o->unkD74[1];
            o->unk38[2] = o->unkD74[2];
            o->unk92 = o->unkD8C;
            o->unkD90 = 0;
            o->unkD80[0] = 0.0f;
            o->unkD80[1] = 0.0f;
            o->unkD80[2] = 0.0f;
            o->unkD8E = 0;
        }
        return 0;
    }
    func_00632180(o);
    o->unk38[0] += o->unkD80[0];
    o->unk38[1] += o->unkD80[1];
    o->unk38[2] += o->unkD80[2];
    o->unk92 += o->unkD8E;
    func_006321D0(o);
    if (o->unkD90 == 0) {
        return 0;
    }
    o->unkD90--;
    if (o->unkD90 & 0xFFFF) {
        o->unk54A |= 1;
        return 2;
    }
    o->unk38[0] = o->unkD74[0];
    o->unk38[1] = o->unkD74[1];
    o->unk38[2] = o->unkD74[2];
    o->unk92 = o->unkD8C;
    var_v0 = 1;
    if (o->unkD90 == 0) {
        o->unkD80[0] = 0.0f;
        o->unkD80[1] = 0.0f;
        o->unkD80[2] = 0.0f;
block_25:
        o->unkD8E = 0;
    }
    return var_v0;
}
#endif
#endif

u16 func_005C1210(u8 item);
void func_0018F7C0(f32 *m);
void func_00191750(f32 *v);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_0018FAB0(f32 *out, const f32 *m);
extern f32 D_00239D30;          /* 2 pi */
extern f32 D_00239D84;          /* (two-handed in motion 0x80) its turn */
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;          /* and place */
extern f32 D_00239D94;
extern f32 D_00239D98;

/* Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the
   bone's, turned and moved as the weapon table says for the character. */
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
#ifdef NON_MATCHING   /* close: the item slot's address operand order; the three angles' evaluation order */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_006313A0(DrawObjFull *o, u8 item, s32 bone) {
    f32 m[16];
    f32 p[3];
    ItemObj *it;
    u8 **b;
    WeaponInfo *e;
    u16 *r;
    f32 *py;
    f32 *pz;

    if (item == 0) {
        return;
    }
    it = D_003967D0[item].obj;
    if (it == NULL) {
        return;
    }
    if (o->model == NULL) {
        return;
    }
    b = (u8 **)((u8 *)o->model + bone * 4 + 0x820);
    if (*b == NULL) {
        return;
    }
    func_0018F7C0(m);
    *(Mat44 *)it->mat = *(Mat44 *)*b;
    func_00191750(&it->mat[0]);
    func_00191750(&it->mat[4]);
    func_00191750(&it->mat[8]);
    e = &D_006E5940[func_005C1210(item)];
    if (e == NULL) {
        return;
    }
    py = &p[1];
    pz = &p[2];
    r = e->rot[(u8)o->unkB99];
    *(Vec3 *)p = *(Vec3 *)e->ofs[(u8)o->unkB99];
    p[0] *= o->unkB4[0];
    *py *= o->unkB4[1];
    *pz *= o->unkB4[2];
    if (bone == 15) {
        p[0] *= -1.0f;
    }
    if (o->unk54F == 0x80) {
        switch (o->act[1]) {
        case 0:
        case 7:
            if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
                func_00190C50(it->mat, it->parts[5].m[0], it->mat);
                func_0018FAB0(it->pos, it->mat);
                return;
            }
            break;
        default:
            if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
                func_0018FCA0(D_00239D84, D_00239D88, D_00239D8C, m);
                m[12] = D_00239D90;
                m[13] = D_00239D94;
                m[14] = D_00239D98;
                if (bone == 15) {
                    m[0] *= -1.0f;
                    m[4] *= -1.0f;
                    m[8] *= -1.0f;
                }
                func_00190C50(it->mat, m, it->mat);
                func_0018FAB0(it->pos, it->mat);
                return;
            }
            break;
        }
    }
    func_0018FCA0(D_00239D30 * (s32)r[0] / 65536.0f, D_00239D30 * (s32)r[1] / 65536.0f,
                  D_00239D30 * (s32)r[2] / 65536.0f, m);
    m[12] = p[0];
    m[13] = *py;
    m[14] = *pz;
    if (bone == 15) {
        m[0] *= -1.0f;
        m[4] *= -1.0f;
        m[8] *= -1.0f;
    }
    func_00190C50(it->mat, m, it->mat);
    func_0018FAB0(it->pos, it->mat);
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];
extern f32 F2_D_002491D4;
extern f32 F2_D_002491D8;
extern u8 F2_D_007283A0[];
extern u8 F2_D_007283C8[];

void func_006313A0(DrawObjFull *o, u8 item, s32 bone) {
    u8 frame[0xB0];
    Vec3 v;
    ObjModel *temp_v1;
    WeaponInfo *temp_a0;
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    f32 *var_a0_2;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_a4;
    s32 temp_v0;
    s32 var_a0;
    u8 temp_a2;
    u8 var_s0;
    u8 **temp_s3;
    u8 *temp_s1;
    u8 *temp_v0_2;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    u8 *var_a1;
    u8 *var_a2;

    u8 *var_v0;

    temp_a1 = item & 0xFF;
    var_s0 = bone & 0xFF;
    if ((temp_a1 != 0) && (temp_s1 = *D_003967EC[temp_a1], (temp_s1 != NULL)) && (temp_v1 = o->model, (temp_v1 != NULL))) {
        if (o->unkCAA[3] != 0) {
            var_s0 = FIELD((F2_D_007283C8 + ((o->unkCAA[3] & 0xFF) * 0x2C)), u8, 0);
        }
        temp_s3 = (u8 **)((u8 *)&temp_v1->unk0[0x820] + ((var_s0 & 0xFF) * 4));
        if (*temp_s3 != NULL) {
            func_0018F7C0((f32 *)(frame + 0x60));
            var_a2 = *temp_s3;
            var_a1 = (u8 *)temp_s1 + 0x1C0;
            var_a0 = 8;
            do {
                var_a0 -= 1;
                temp_v0 = FIELD(var_a2, s32, 4);
                FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
                var_a2 = (u8 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, s32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_00191750((f32 *)((u8 *)temp_s1 + 0x1C0));
            func_00191750((f32 *)((u8 *)temp_s1 + 0x1D0));
            func_00191750((f32 *)((u8 *)temp_s1 + 0x1E0));
            temp_a0 = &D_006E5940[func_005C1210(item) & 0xFFFF];
            if (temp_a0 != NULL) {
                temp_a3 = (u8)o->unkB99 * 8;
                temp_a4 = (u8)o->unkB99 * 0xC;
                temp_v1_4 = temp_a4 + (u8 *)temp_a0;
                FIELD(&v.x, f32, 0) = FIELD(temp_v1_4, f32, 0x10);
                FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v1_4, f32, 0x14);
                FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v1_4, f32, 0x18);
                temp_a2 = o->unkCAA[3];
                var_v0 = (u8 *)temp_a0 + temp_a3 + 0x28;
                if (temp_a2 != 0) {
                    temp_v0_2 = F2_D_007283A0 + ((temp_a2 & 0xFF) * 0x2C);
                    temp_v1_5 = (u8 *)temp_v0_2 + temp_a4;
                    var_v0 = (u8 *)temp_v0_2 + temp_a3 + 0x18;
                    FIELD(&v.x, f32, 0) = FIELD(temp_v1_5, f32, 0);
                    FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v1_5, f32, 4);
                    FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v1_5, f32, 8);
                }
                v.x *= o->unkB4[0];
                v.y *= o->unkB4[1];
                v.z *= o->unkB4[2];
                if ((temp_a2 == 0) && ((var_s0 & 0xFF) == 0xF)) {
                    v.x *= -1.0f;
                }
                temp_a0_2 = (f32 *)((u8 *)temp_s1 + 0x1C0);
                if (o->unk548 & 2) {
                    func_00190C50(temp_a0_2, (const f32 *)((u8 *)temp_s1 + 0x180), temp_a0_2);
                    func_0018FAB0((f32 *)((u8 *)temp_s1 + 0x200), (const f32 *)((const Mat44 *)((u8 *)temp_s1 + 0x1C0)));
                    return;
                }
                if ((o->unk54F == 0x80) && (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) == 0xC)) {
                    func_0018FCA0(D_00239D84, D_00239D88, D_00239D8C, (f32 *)((Mat44 *) (frame + 0x60)));
                    FIELD(frame, f32, 0x90) = D_00239D90;
                    FIELD(frame, f32, 0x94) = F2_D_002491D4;
                    FIELD(frame, f32, 0x98) = F2_D_002491D8;
                    if ((var_s0 & 0xFF) == 0xF) {
                        FIELD(frame, f32, 0x60) *= -1.0f;
                        FIELD(frame, f32, 0x70) *= -1.0f;
                        FIELD(frame, f32, 0x80) *= -1.0f;
                    }
                    temp_a0_3 = (f32 *)((u8 *)temp_s1 + 0x1C0);
                    func_00190C50(temp_a0_3, (const f32 *)(frame + 0x60), temp_a0_3);
                    func_0018FAB0((f32 *)((u8 *)temp_s1 + 0x200), (const f32 *)((const Mat44 *)((u8 *)temp_s1 + 0x1C0)));
                    return;
                }
                func_0018FCA0((D_00239D30 * (f32)FIELD(var_v0, u16, 0)) / 65536.0f, (D_00239D30 * (f32)FIELD(var_v0, u16, 2)) / 65536.0f, (D_00239D30 * (f32)FIELD(var_v0, u16, 4)) / 65536.0f, (f32 *)((Mat44 *) (frame + 0x60)));
                FIELD(frame, f32, 0x90) = v.x;
                FIELD(frame, f32, 0x94) = v.y;
                FIELD(frame, f32, 0x98) = v.z;
                var_a0_2 = (f32 *)((u8 *)temp_s1 + 0x1C0);
                if (o->unkCAA[3] == 0) {
                    if ((var_s0 & 0xFF) == 0xF) {
                        FIELD(frame, f32, 0x60) *= -1.0f;
                        FIELD(frame, f32, 0x70) *= -1.0f;
                        FIELD(frame, f32, 0x80) *= -1.0f;
                    }
                    var_a0_2 = (f32 *)((u8 *)temp_s1 + 0x1C0);
                }
                func_00190C50(var_a0_2, (const f32 *)(frame + 0x60), var_a0_2);
                func_0018FAB0((f32 *)((u8 *)temp_s1 + 0x200), (const f32 *)((const Mat44 *)((u8 *)temp_s1 + 0x1C0)));
            }
        }
    }
}
#endif
#endif

/* Action 1's standing step: the first of the player's possible actions that starts (each
   func_0061Cxxx-func_0061Exxx checks its buttons and starts it); 1 when one did. With the map
   screen up only func_0061D9A0's. */
#ifndef VERSION_F2
s32 func_006198F0(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (func_001AF540(o) == 1 && func_006AC490()) {
        if (o->type == 0 && func_0061D9A0(o)) {
            return 1;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061E810(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D0F0(o)) {
        return 1;
    }
    if (func_0061DEF0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061E3E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061E3F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061D000(o)) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006198F0(DrawObjFull *o) {
    if (o->type != 0) {
        
                return 0;
    }
    if ((func_001AF540(o) == 1) && (func_006AC490() != 0)) {
        if (o->type == 0) {
            if (func_0061D9A0(o) != 0) {
                return 1;
            }
            return 0;
        }
        return 0;
    }
    o->unkBBD = 0;
    if (o->type == 0 && func_0061D090(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061E810(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D0F0(o) != 0) {
        return 1;
    }
    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D000(o) != 0) {
        return 1;
    }
    return 0;
}
#endif

/* Action 1 (standing, walking): its step, unless held (0xBA4 & 4). */
#ifndef VERSION_F2
void func_006197E0(DrawObjFull *o) {
    if (!(o->unkBA4 & 4)) {
        D_006DDB30[o->act[1]](o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00631CE0(DrawObjFull *arg0);

void func_006197E0(DrawObjFull *o) {
    if (!(o->unkBA4 & 4)) {
        F2_func_00631CE0(o);
        ((s16 (*)(DrawObjFull *)) D_006DDB30[o->act[1]])(o);
    }
}
#endif

/* A pending reaction (0xAD4, which 0xAD5) starts, unless the player is busy (0xBA0 & 0x80). */
void func_006196E0(DrawObjFull *o) {
    if (o->unkAD4) {
        o->unkAD4 = 0;
        if (!(o->unkBA0 & GAME(0x80, 0x20))) {
            func_005F4C20(o);
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            D_006DDA80[o->unkAD5](o);
        }
    }
}
void *memset(void *p, s32 c, u32 n);
ret_s16 func_00346C50(const f32 *a, const f32 *b);
extern u8 D_0048C01D[];
extern u8 D_003AEF54[];         /* the camera cut this frame */
extern f32 D_00306338[3];       /* the camera */
extern f32 D_00306344[3];       /* what it looks at */
extern u16 D_006DEC10[5][2];    /* (motion 0x16) the stick's sectors against the heading */
extern u16 D_006DEBF0[5][2];    /* (the others) */

/* Turns the player's left stick into direction buttons (0xF80's low 4 bits: 1 forward, 2 back,
   4 and 8 turning; 0x10 running), by the stick's angle against the camera and the heading:
   8 ways for the motions that use them, otherwise by sectors (D_006DEBF0). */
void func_006307E0(DrawObjFull *o);
#ifdef NON_MATCHING   /* same code; the s registers are assigned differently */
#ifndef VERSION_F2
void func_006307E0(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
    if (o->unkBD0 || ((o->unkBA0 & GAME(0x80, 0x20)) && D_0048C01D[0])) {
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (func_001AF540(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
#ifdef PLATFORM_PC
        if (func_001AF540(o) == 1) {
            pc_stick_released();
        }
#endif
        o->unkFAA = 0;
        o->unkBA0 &= ~GAME(0x2000, 0x800000);
        if ((o->unkBA0 & GAME(0x80, 0x20)) && (o->ctrl.cur & 2)) {
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            if (r == 0) {
                r = 4;
            }
            dir |= r;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->unkBA0 |= GAME(0x2000, 0x800000);
    switch (o->unk54F) {
    case 0x1A:
    case 0xB0:
    case 0x80:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->unkB98 == 1 && o->unk54F == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !o->isNpc) {
        o->unkFAA = 1;
        o->unkFA8 = o->ctrl.rangle;
    }
#ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {
        a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0) + (s16)(o->ctrl.rangle & 0xFFF0);
        o->unkFAA = 0;
    } else if (func_001AF540(o) == 1) {
        a = pc_stick_heading((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0, o->ctrl.rangle & 0xFFF0, o->unk92,
                             D_003AEF54[0], D_00306590.unk1C);
        if (pc_improved(PC_DIRECTION)) {
            o->unkFAA = 0;
        } else {
            a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0) + (s16)(o->ctrl.rangle & 0xFFF0);
        }
    } else {
        a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0) + (s16)(o->ctrl.rangle & 0xFFF0);
    }
    D_003AEF54[0] = 0;
#else
    D_003AEF54[0] = 0;
    a = (s16)((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0) + (s16)(o->ctrl.rangle & 0xFFF0);
#endif
    o->unkBCE = a;
    d = a - o->unk92;
    for (i = 0; i < 5; i++) {
        if (o->unk54F == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->unkFAA) {
        if ((u16)(o->unkFA8 - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->unk54F == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        r = 8;
        if (!(d & 0x8000)) {
            r = 4;
        }
        dir |= 1;
        dir |= r;
        break;
    case 2:
        r = 8;
        if (!(d & 0x8000)) {
            r = 4;
        }
        dir |= 1;
        dir |= r;
        break;
    case 3:
    case 4:
        if (o->isNpc) {
            r = 8;
            if (!(d & 0x8000)) {
                r = 4;
            }
            dir |= 1;
            dir |= r;
            break;
        }
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            r = 8;
            if (!(d & 0x8000)) {
                r = 4;
            }
            dir |= 1;
            dir |= r;
            break;
        }
        if (o->unkFAA) {
            hold = 1;
        }
        r = (s32)func_0062D700(o, 0, -0x8000, 0, o->unk54F == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->unk54F == 2 && o->unkFAA && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            r = 8;
            if (!(d & 0x8000)) {
                r = 4;
            }
            dir |= 1;
            dir |= r;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0071FAB0[];
extern u8 F2_D_0071FAD0[];

void func_006307E0(DrawObjFull *o) {
    Thing *temp_v0;
    f32 var_f12;
    s16 temp_a1_2;
    s32 temp_a2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v1_2;
    u32 var_v1;
    u8 *temp_a3;

    u8 *temp_a3_2;

    var_s4 = 0;
    var_s2 = 1;
    var_s1 = 1;
    var_s0 = 0;
    if ((o->unkBD0 != 0) || (D_0048BF60.unkBD != 0)) {
        memset(&o->ctrl, 0, 0x30);
    }
    if ((func_001AF540(o) == 1) && ((D_0048BF60.unk1E[0] != 0) || (func_006AC490() != 0))) {
        var_s1 = 1;
    }
    if (o->ctrl.rmag < 0x10) {
 #ifdef PLATFORM_PC
        if (func_001AF540(o) == 1) {
            pc_stick_released();
        }
 #endif
        o->unkFAA = 0;
        o->unkFA8 = 0;
        o->unkBA0 &= 0xFF7FFFFF;
        if ((o->unk174 != 3) && (o->unkBA0 & 0x20)) {
            if (o->ctrl.cur & 2) {
                var_a0 = o->ctrl.cur & 0xC;
                if (var_a0 == 0) {
                    var_a0 = 4;
                }
                o->ctrl.cur &= ~0xF;
                o->ctrl.cur |= (0 & ~2) | var_a0;
                o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
                o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
            }
        }
    } else {
        o->unkBA0 |= 0x800000;
        switch (o->unk54F) {
        case 0x1A:
        case 0xB0:
        case 0x27:
        case 0x31:
            var_s0 = 1;
            break;
        case 0x80:
            if (o->act[1] != 0x32) {
                var_s0 = 1;
            }
            break;
        case 0x15:
            var_s2 = 1;
        case 0x16:
            var_s1 = 1;
            break;
        }
        if ((o->unkB98 == 1) && (o->unk54F == 0x41)) {
            var_s0 = 1 & 0xFF;
        }
        if (var_s0 != 0) {
            switch (((o->ctrl.rangle + 0x2000) & 0xC000)) {
            case 0:
                var_s4 = 1;
                break;
            case 0x2000:
                var_s4 = 5;
                break;
            case 0x4000:
                var_s4 = 4;
                break;
            case 0x6000:
                var_s4 = 6;
                break;
            case 0x8000:
                var_s4 = 2;
                break;
            case 0xA000:
                var_s4 = 0xA;
                break;
            case 0xC000:
                var_s4 = 8;
                break;
            case 0xE000:
                var_s4 = 9;
                break;
            }
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= var_s4;
            if (o->unkBD0 != 0) {
                o->ctrl.cur = 0;
            }
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            var_v1 = o->ctrl.prev[0] & ~o->ctrl.cur;
        } else {
            if ((*D_003AEF54 != 0) && (o->isNpc == 0)) {
                if (o->unkFAA != 0) {
                    o->unkBCE += (s16)(((o->ctrl.rangle & 0xFFF0) - (o->unkFA8 & 0xFFF0)));
                }
                o->unkFAA = 1;
                o->unkFA8 = o->ctrl.rangle;
            }
 #ifdef PLATFORM_PC
            temp_a1_2 = ((s16)((((s16)(func_00346C50(D_00306338, D_00306344))) & 0xFFF0))) + ((s16)((o->ctrl.rangle & 0xFFF0)));
            if (func_001AF540(o) == 1 && pc_third_person()) {
                o->unkFAA = 0;
            } else if (func_001AF540(o) == 1) {
                s16 kept = pc_stick_heading((s16)func_00346C50(D_00306338, D_00306344) & 0xFFF0, o->ctrl.rangle & 0xFFF0, o->unk92, *D_003AEF54, D_00306590.unk1C);

                if (pc_improved(PC_DIRECTION)) {
                    temp_a1_2 = kept;
                    o->unkFAA = 0;
                }
            }
            *D_003AEF54 = 0;
 #else
            *D_003AEF54 = 0;
            temp_a1_2 = ((s16)((((s16)(func_00346C50(D_00306338, D_00306344))) & 0xFFF0))) + ((s16)((o->ctrl.rangle & 0xFFF0)));
 #endif
            temp_a2 = (temp_a1_2 - o->unk92) & 0xFFFF;
            if ((o->unkFAA == 0) || (o->act[0] != 2) || (var_s0_2 = temp_a2 & 0xFFFF, (o->act[1] != 0x32))) {
                o->unkBCE = temp_a1_2;
                var_s0_2 = temp_a2 & 0xFFFF;
            }
            var_a4 = 0;
loop_72:
            if ((var_a4 & 0xFFFF) < 5) {
                if (o->unk54F == 0x16) {
                    temp_a3 = F2_D_0071FAD0 + ((var_a4 & 0xFFFF) * 4);
                    if ((var_s0_2 >= (s32)FIELD(temp_a3, u16, 0)) || (var_v1_2 = var_a4 + 1, (((s32)FIELD(temp_a3, u16, 2) < var_s0_2) == 0))) {
                        var_s3 = var_a4 & 0xFFFF;
                    } else {
                        var_a4 = var_v1_2 & 0xFFFF;
                        goto loop_72;
                    }
                } else {
                    temp_a3_2 = F2_D_0071FAB0 + ((var_a4 & 0xFFFF) * 4);
                    if ((var_s0_2 >= (s32)FIELD(temp_a3_2, u16, 0)) || ((s32)FIELD(temp_a3_2, u16, 2) >= var_s0_2)) {
                        var_s3 = var_a4 & 0xFFFF;
                    } else {
                        var_v1_2 = var_a4 + 1;
                        var_a4 = var_v1_2 & 0xFFFF;
                        goto loop_72;
                    }
                }
            }
            var_a0_2 = var_s3 & 0xFFFF;
            if (o->unkFAA != 0) {
                if ((((o->unkFA8 - o->ctrl.rangle) + 0x71C) & 0xFFFF) < 0xE39) {
                    var_s3 = 0;
                    if (o->unk54F == 2) {
                        var_s3 = 4;
                    }
                }
                var_a0_2 = var_s3 & 0xFFFF;
            }
            switch (var_a0_2) {
            case 0:
                var_s4 = 1;
                break;
            case 1:
                var_s4 = 1 | (!(var_s0_2 & 0x8000) ? 4 : 8);
                break;
            case 2:
                var_s4 = 1 | (!(var_s0_2 & 0x8000) ? 4 : 8);
                break;
            case 3:
            case 4:
                if (o->isNpc != 0) {
                    var_s4 = 1 | (!(var_s0_2 & 0x8000) ? 4 : 8);
                } else if ((o->unkBA0 & 0x20) && (o->unk174 != 3)) {
                    var_s4 = 1 | (!(var_s0_2 & 0x8000) ? 4 : 8);
                } else {
                    if (o->unkFAA != 0) {
                        var_s2 = 1;
                    }
                    if (o->unk54F == 2) {
                        var_f12 = 320.0f;
                    } else {
                        var_f12 = 300.0f;
                    }
                    temp_v0 = func_0062D700(o, 0, -0x8000, 0, var_f12);
                    if ((temp_v0 != NULL) && !(o->ctrl.cur & 0x10)) {
                        var_s1 = 1;
                        var_s2 = 0;
                    }
                    if ((o->unk54F == 2) && (o->unkFAA != 0) && ((o->ctrl.pressed & 0x10) || (temp_v0 == NULL))) {
                        var_s1 = 0;
                        var_s2 = 1;
                    }
                    if ((var_s2 != 0) && (var_s1 != 0)) {
                        var_s4 = 1 | (!(var_s0_2 & 0x8000) ? 4 : 8);
                    } else {
                        var_s4 = 2;
                    }
                    if (var_s1 == 0) {
                        var_s4 |= 0x10;
                        o->ctrl.prev[0] &= ~0x10;
                    }
                }
                break;
            }
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= var_s4;
            if (o->unkBD0 != 0) {
                o->ctrl.cur = 0;
            }
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            var_v1 = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        o->ctrl.released = var_v1;
    }
}
#endif
#endif
s32 func_0061D9A0(DrawObjFull *o);
s32 func_006337C0(DrawObjFull *o, u8 act, u8 step);
extern s16 D_003967F4[][0x1E];  /* per item: (+0) ... */

/* Whether the player may be interrupted (by act/step) in its current action. */
#ifndef VERSION_F2
s32 func_006337C0(DrawObjFull *o, u8 act, u8 step) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x31:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    case 2:
        if (act == 2) {
            switch (step) {
            case 1:
                switch (o->act[1]) {
                case 2:
                    if (D_003967F4[o->unkC7C][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            case 5:
            case 6:
                switch (o->act[1]) {
                case 9:
                    return 1;
                case 2:
                    if (D_003967F4[o->unkC7C][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            }
        }
        switch (o->act[1]) {
        case 2:
            if (D_003967F4[o->unkC7C][0] == 0) {
                return 1;
            }
            break;
        case 0:
        case 1:
        case 7:
        case 5:
        case 6:
        case 10:
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006337C0(DrawObjFull *o, u8 act, u8 step) {
    s32 temp_v1;

    switch (o->act[0]) {
    case 1:
        if ((o->act[1] != 0x83) && (o->act[1] != 0x82) && (o->act[1] != 0x81) && (o->act[1] != 0xD1) && (o->act[1] != 0xD0) && (o->act[1] != 0xCD) && (o->act[1] != 0x55) && (o->act[1] != 0x54) && (o->act[1] != 0x53) && (o->act[1] != 0x52) && (o->act[1] != 0x51) && (o->act[1] != 0x50) && (o->act[1] != 0x4F) && (o->act[1] != 0x4E) && (o->act[1] != 0x4D) && (o->act[1] != 0x4C) && (o->act[1] != 0x4B) && (o->act[1] != 0x4A) && (o->act[1] != 0x7C) && (o->act[1] != 0x7B) && (o->act[1] != 0x7A) && (o->act[1] != 0x79) && (o->act[1] != 0x78) && (o->act[1] != 0x77) && (o->act[1] != 0x76) && (o->act[1] != 0x75) && (o->act[1] != 0x74) && (o->act[1] != 0xAB) && (o->act[1] != 0xAA) && (o->act[1] != 0xA9) && (o->act[1] != 0xA8) && (o->act[1] != 0xA7) && (o->act[1] != 0xA6) && (o->act[1] != 0xA5) && (o->act[1] != 0xA4) && (o->act[1] != 0xA3) && (o->act[1] != 0xA0) && (o->act[1] != 0x9F) && (o->act[1] != 0x9E) && (o->act[1] != 0x9D) && (o->act[1] != 0x9C) && (o->act[1] != 0x9B) && (o->act[1] != 0x9A) && (o->act[1] != 0x99) && (o->act[1] != 0x98) && (o->act[1] != 0xB) && (o->act[1] != 0xA) && (o->act[1] != 9) && (o->act[1] != 0x31) && (o->act[1] != 8) && (o->act[1] != 7) && (o->act[1] != 6) && (o->act[1] != 5) && (o->act[1] != 4) && (o->act[1] != 3) && (o->act[1] != 2) && (o->act[1] != 1)) {
        default:
            return 0;
        }
        return 1;
    case 2:
        temp_v1 = step & 0xFF;
        if ((act & 0xFF) == 2) {
            switch (temp_v1) {
            case 1:
                if (o->act[1] != 2) {
                    goto block_77;
                }
                if (*D_003967F4[o->unkC7C] == 0) {
                    return 1;
                }
                goto block_77;
            case 5:
            case 6:
                switch (o->act[1]) {
                case 9:
                    return 1;
                case 2:
                    if (*D_003967F4[o->unkC7C] == 0) {
                        return 1;
                    }
                    goto block_77;
                }
                break;
            }
        } else {
block_77:
            switch (o->act[1]) {
            case 2:
                if (*D_003967F4[o->unkC7C] == 0) {
                    return 1;
                }
                return 0;
            case 0:
            case 1:
            case 5:
            case 6:
            case 0xA:
            case 0x32:
                return 1;
            }
        }
        break;
    }
}
#endif
extern u8 D_0048BF93[];

/* Our player, every 30 ticks while standing or walking (action 1 and these steps): the
   func_0064C620 2 message. */
void func_00633530(DrawObjFull *o) {
#ifdef PLATFORM_PC   /* he walks while he aims (third person): told the same way, or the others would see him jump when he fires */
    if (D_0048BF88[0] == 0 && D_0048BF93[0] % 30 == 0 && o->kind == D_0048BF7D[0] && func_001AF510()) {
        static f32 told[3];
        f32 dx = o->unk38[0] - told[0];
        f32 dz = o->unk38[2] - told[2];

        if (o->act[0] == 2 && o->act[1] <= 1 && pc_third_person() && dx * dx + dz * dz > 4.0f) {
            func_0064C620(o, 2);
        }
        told[0] = o->unk38[0];
        told[1] = o->unk38[1];
        told[2] = o->unk38[2];
    }
#endif
    if (D_0048BF88[0] == 0 && D_0048BF93[0] % 30 == 0 && o->kind == D_0048BF7D[0]) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case 0:
            case 1:
            case 0x2:
            case 0x3:
            case 0x4:
            case 0x5:
            case 0x6:
            case 0x7:
            case 0x8:
            case 0x9:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0x99:
            case 0x9A:
            case 0x9B:
            case 0x9C:
            case 0x9D:
            case 0x9E:
            case 0x9F:
            case 0xA0:
            case 0x24:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x78:
            case 0x79:
            case 0x7A:
            case 0x7B:
            case 0x7C:
            case 0x4A:
            case 0x4B:
            case 0x4C:
            case 0x4D:
            case 0x4E:
            case 0x4F:
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0xCD:
            case 0xD0:
            case 0xD1:
            case 0x81:
            case 0x82:
            case 0x83:
                func_0064C620(o, 2);
                break;
            }
            break;
        }
    }
}
void func_005A6630(DrawObjFull *o, s32 a);
extern void (*D_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*D_006DECD0[])(DrawObjFull *o);    /* per action: after the step */
extern u8 D_0023BF14;           /* the action before the step */
extern u8 D_0023BF10;           /* its sub-step */
extern s8 D_0048BF88[];
extern u8 D_0048BF7D[];         /* our player number */
extern u8 D_0048BF7E[];

/* A player's frame: the position and angles before the move kept, controls and the action's
   step (for those we run), then the after-step, breathing and 0xBA0 & 0x80's func_005A6630. */
#ifndef VERSION_F2
void func_006399A0(DrawObjFull *o) {
    func_00634B40(o);
    func_00634A10(o);
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Rot4 *)o->unkA0 = *(Rot4 *)&o->unk90;
    func_00635310(o);
    func_00635360(o);
    if (o->type != 0 || (D_0048BF88[0] == 0 && (func_001AF510() != 1 || o->kind == D_0048BF7D[0]))) {
        D_0023BF14 = o->act[0];
        D_0023BF10 = o->act[1];
        func_005C41A0(o);
        func_0062E950(o);
        func_0062EE10(o);
        func_0062F130(o);
        func_006359D0(o);
        func_00636CF0(o);
        func_00636D50(o);
        if (o->type == 0) {
            func_006196E0(o);
            func_006307E0(o);
            func_0061E020(o);
            if (func_001AF540(o) == 1) {
                if (D_0048BF7E[0] == 0) {
                    D_006DEC90[o->act[0]](o);
                } else {
                    func_0061D9A0(o);
                }
            } else {
                D_006DEC90[o->act[0]](o);
            }
            if (o->act[0] != D_0023BF14 || o->act[1] != D_0023BF10 || o->act[2] == 0xFF) {
                if (o->act[2] == 0xFF) {
                    func_00635920(o);
                }
                switch (o->act[0]) {
                case 3:
                case 4:
                case 5:
                    func_0064C620(o, 5);
                    break;
                default:
                    if (!func_006337C0(o, D_0023BF14, D_0023BF10)) {
                        func_0064C620(o, 1);
                    }
                    break;
                }
            }
            func_00633530(o);
        }
    }
    o->unkBA0 &= ~GAME(0x800000, 0x2000);
    o->unkBA4 &= ~0x10100;
    if (func_001AF510() == 1) {
        if (o->unk1E2 == D_00306590.unk1C || D_0048BF88[0] != 0) {
            D_006DECD0[o->act[0]](o);
        }
    } else {
        D_006DECD0[o->act[0]](o);
    }
    o->unkBA4 &= ~0x400;
    if (o->unkBD0) {
        o->unkBA4 &= ~0x100;
    }
    func_005A61C0(o, 1.0f);
    if (o->unkBA0 & GAME(0x80, 0x20)) {
        func_005A6630(o, 3);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005C8A00(u8 *arg0);
void F2_func_00638EE0(DrawObjFull *arg0);

void func_006399A0(DrawObjFull *obj) {
    func_00634B40(obj);
    func_00634A10(obj);
    obj->unk44[0] = obj->unk38[0];
    obj->unk44[1] = obj->unk38[1];
    obj->unk44[2] = obj->unk38[2];
    obj->unkA0[0] = obj->unk90;
    obj->unkA0[1] = obj->unk92;
    obj->unkA0[2] = obj->unk94;
    obj->unkA0[3] = obj->unk96;
    func_00635310(obj);
    func_00635360(obj);
    if ((obj->type != 0) || ((D_0048BF60.unk28 == 0) && ((func_001AF510() != 1) || (obj->kind == D_0048BF60.unk1D)))) {
        D_0023BF14 = obj->act[0];
        D_0023BF10 = obj->act[1];
        F2_func_005C8A00((u8 *) obj);
        func_0062E950(obj);
        func_0062EE10(obj);
        func_0062F130(obj);
        func_006359D0(obj);
        func_00636CF0(obj);
        func_00636D50(obj);
        if (obj->type == 0) {
            func_006196E0(obj);
            func_006307E0(obj);
            if (func_0061E020(obj) != 0) {
                func_0061D9A0(obj);
            } else if (func_001AF540(obj) == 1) {
                if (D_0048BF60.unk1E[0] == 0) {
                    ((s16 (*)(DrawObjFull *)) D_006DEC90[obj->act[0]])(obj);
                } else {
                    func_0061D9A0(obj);
                }
            } else {
                ((s16 (*)(DrawObjFull *)) D_006DEC90[obj->act[0]])(obj);
            }
            if ((obj->act[0] != D_0023BF14) || (obj->act[1] != D_0023BF10) || (obj->act[2] == 0xFF)) {
                if (obj->act[2] == 0xFF) {
                    func_00635920(obj);
                }
                switch (obj->act[0]) {
                case 3:
                case 4:
                case 5:
                    func_0064C620(obj, 5);
                    break;
                default:
                    if (func_006337C0(obj, D_0023BF14, D_0023BF10) == 0) {
                        func_0064C620(obj, 1);
                    }
                    break;
                }
            }
            F2_func_00638EE0(obj);
        }
    }
    obj->unkBA0 &= ~0x2000;
    obj->unkBA4 &= 0xFFFEFEFF;
    if (func_001AF510() == 1) {
        if ((obj->unk1E2 == D_00306590.unk1C) || (D_0048BF60.unk28 != 0)) {
            ((s16 (*)(DrawObjFull *)) D_006DECD0[obj->act[0]])(obj);
        }
    } else {
        ((s16 (*)(DrawObjFull *)) D_006DECD0[obj->act[0]])(obj);
    }
    obj->unkBA4 &= ~0x400;
    if (obj->unkBD0 != 0) {
        obj->unkBA4 &= ~0x100;
    }
    func_005A61C0(obj, 1.0f);
    if (obj->unkBA0 & 0x20) {
        func_005A6630(obj, 3);
    }
}
#endif

/* A character's per-frame movement, collision and animation steps. */
void func_00639CE0(DrawObjFull *o) {
    func_00634A10(o);
    func_0061E020(o);
    func_0058C0C0(o);
    func_005A61C0(o, 1.0f);
}

void func_0062E0F0(DrawObjFull *o);

/* Whether o's condition changed since its motion started (then action 1/0x62 plays the
   change; not while bleeding). */
#ifdef NON_MATCHING   /* register of the loaded unkB9C */
s32 func_0061DF00(DrawObjFull *o) {
    u8 cond;
    s32 r;

    if (o->unkBA0 & GAME(0x80, 0x20)) {
        return 0;
    }
    func_0062E0F0(o);
    cond = o->unkB9B;
    if (o->unkBA0 & 8) {
        cond = 3;
    }
    r = 0;
    if (o->unkB9C != cond) {
        o->unk54A |= 0x10;
        o->act[0] = 1;
        o->act[1] = 0x62;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        r = 1;
    }
    return r;
}
#endif

DrawObjFull *func_006350A0(DrawObjFull *o);
void func_0061DF90(DrawObjFull *o, s32 k);
s32 func_001AF510(void);
u16 func_00635120(DrawObjFull *p);
void func_0064C620(DrawObjFull *o, s32 kind);
s32 func_001AF540(DrawObjFull *o);
void func_005C4260(void);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_0055C4E0(DrawObjFull *o);

/* A character's pending hit (unkC64 2): what hit it (unkC65) decides the reaction. */
#ifndef VERSION_F2
s32 func_0061E020(DrawObjFull *o) {
    s32 k;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1:
            k = (s32)func_006350A0(o);
            if ((D_0048BF60.unkB9 & 2) || (o->unkB9B != 2 && !(o->unkBA0 & 8))
                || (o->unkBA4 & 0x10000) || o->unkBD0 != 0) {
                func_0061DF90(o, k);
                return 1;
            }
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0x31:
                case 0x32:
                    if (func_001AF510() == 1) {
                        switch (o->type) {
                        case 0:
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = func_00635120((DrawObjFull *)k);
                            func_0064C620(o, 8);
                            break;
                        case 1:
                            break;
                        }
                    }
                    o->unkC64 = 0;
                    o->unkC65 = 0;
                    o->unkC66 = func_00635120((DrawObjFull *)k);
                    o->unkBA0 |= GAME(0x80000, 0x8000000);
                    o->act[0] = 1;
                    o->act[1] = 0xAC;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    break;
                default:
                    func_0061DF90(o, k);
                    return 1;
                }
                break;
            default:
                func_0061DF90(o, k);
                return 1;
            }
            break;
        case 2:
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0(o);
            return 1;
        case 3:
            if (o->unk54F == 0x16) {
                o->act[0] = 1;
                o->act[1] = 0xA1;
                o->act[2] = 2;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
            }
            break;
        case 4:
            if (o->unk54F == 0x16 && o->act[1] != 0xA2) {
                o->act[0] = 1;
                o->act[1] = 0xA2;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
            }
            break;
        default:
            return 0;
        }
        if (func_001AF540(o) == 1) {
            func_005C4260();
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061E020(DrawObjFull *o) {
    DrawObjFull *temp_s0;

    s32 var_v0;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    var_v0 = 0;
    if (o->unkC64 == 2) {
        o->unkC64 = 0;
        switch (o->unkC65) {
        case 1:
            temp_s0 = func_006350A0(o);
            if (!(D_0048BF60.unkB9 & 2)) {
                if (((o->unkB9B != 2) && !(o->unkBA0 & 8)) || (o->unkBA4 & 0x10000) || (o->unkBD0 != 0)) {
                    func_0061DF90(o, (s32)temp_s0);
                    return 0;
                }
                if (o->type == 0) {
                    if (temp_s0->act[0] == 1) {
                        if ((temp_s0->act[1] != 0xA1) || (temp_s0->act[2] >= 2)) {
                            func_0061DF90(o, (s32)temp_s0);
                            return 0;
                        }
                        goto block_21;
                    }
                    func_0061DF90(o, (s32)temp_s0);
                    return 0;
                }
block_21:
                if (o->act[0] != 1) {
                    func_0061DF90(o, (s32)temp_s0);
                    return 0;
                }
                if ((o->act[1] != 0x31) && (o->act[1] != 0xB) && (o->act[1] != 0xA) && (o->act[1] != 9) && (o->act[1] != 8) && (o->act[1] != 7) && (o->act[1] != 6) && (o->act[1] != 5) && (o->act[1] != 4) && (o->act[1] != 3) && (o->act[1] != 2) && (o->act[1] != 1) && (o->act[1] != 0)) {
                    func_0061DF90(o, (s32)temp_s0);
                    return 0;
                }
                if (func_001AF510() == 1) {
                    if (o->type != 1) {
                        if (o->type == 0) {
                            o->unkC64 = 2;
                            o->unkC65 = 3;
                            o->unkC66 = func_00635120(temp_s0);
                            func_0064C620(o, 8);
                        }
                    }
                }
                o->unkC64 = 0;
                o->unkC65 = 0;
                o->unkC66 = func_00635120(temp_s0);
                o->unkBA0 |= 0x08000000;
                o->act[0] = 1;
                o->act[1] = 0xAC;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                if (func_001AF540(o) == 1) {
                    func_005C4260();
                }
                var_v0 = 1;

                return var_v0;
            }
            func_0061DF90(o, (s32)temp_s0);
            return 0;
        case 2:
            o->unkBA0 &= 0xF7FFFFFF;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
            var_v0 = 1;
            
            return var_v0;
        case 3:
            if (o->unk54F == 0x16) {
                o->act[0] = 1;
                o->act[1] = 0xA1;
                o->act[2] = 2;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
            }
            if (func_001AF540(o) == 1) {
                func_005C4260();
            }
            var_v0 = 1;
            
            return var_v0;
        case 4:
            if ((o->unk54F == 0x16) && (o->act[1] != 0xA2)) {
                o->act[0] = 1;
                o->act[1] = 0xA2;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
            }
            if (func_001AF540(o) == 1) {
                func_005C4260();
            }
            var_v0 = 1;
            
            return var_v0;
        default:
            return 0;
        }
    } else {
        return var_v0;
    }
}
#endif

void func_005C5A90(DrawObjFull *o, s32 a);
void func_0062F130(DrawObjFull *o);
void func_00639D50(DrawObjFull *o);
void func_0058C240(DrawObjFull *o);

/* Death (health 0: falls, action 4), then the action's step: actions 3 and up (dying, down)
   on their own, else the usual movement. */
#ifdef NON_MATCHING   /* branch to the epilogue (delay slot) */
#ifndef VERSION_F2
void func_0058C0C0(DrawObjFull *o) {
    if (o->unk544 == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->unkBA4 & 2) {
                o->unkBA0 |= GAME(0x60, 0xC0);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            break;
        }
    }
    func_00637C60(o);
    func_0062F130(o);
    if (o->act[0] >= 3) {
        o->unkBA0 |= GAME(0x100000, 0x10000000);
        func_00639D50(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
    } else {
        o->unkBA0 &= ~GAME(0x100000, 0x10000000);
        if (o->unkBA0 & GAME(0x80000, 0x8000000)) {
            func_00639D50(o);
        } else {
            func_0058C240(o);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_001B6980(s32 a);

void func_0058C0C0(DrawObjFull *o) {
    if (o->unk544 == 0) {
        if ((o->act[0] != 5) && (o->act[0] != 4) && (o->act[0] != 3)) {
            if (o->unkBA4 & 2) {
                o->unkBA0 |= 0xC0;
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
    }
    func_00637C60(o);
    if (func_001B6980(8) != 0) {
        o->unkBA0 |= 0x10000000;
    }
    func_0062F130(o);
    if (o->act[0] >= 3) {
        func_00639D50(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
    } else {
        if (o->unkBA0 & 0x08000000) {
            func_00639D50(o);
            return;
        }
        func_0058C240(o);
    }
}
#endif
#endif

#include "item.h"

s32 func_001AF340(u8 player);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0062ED10(DrawObjFull *o, s32 a);
void func_0064E360(DrawObjFull *o, s32 a, u8 b);
void func_005C4EE0(DrawObjFull *o, s32 a, u8 b);
void func_0062CDA0(DrawObjFull *o);
void func_00634BE0(DrawObjFull *o);
void func_00635340(DrawObjFull *o);
void func_0062E6A0(DrawObjFull *o, u16 a, s32 b);
void func_006AC7D0(void);
void func_00636F90(DrawObjFull *o);
s32 func_0062EFC0(DrawObjFull *o);
void func_00634260(DrawObjFull *o, s32 a);
ret_s8 func_0062E5B0(DrawObjFull *o, u16 dmg, s32 a);
extern s16 D_0023AE70[];
extern s8 D_00389694;
extern DrawObjFull D_00476DD0[];
void *memset(void *p, s32 c, u32 n);

/* A hit taken this frame (0x13F set): falls in a pit (kind-2 floor, 9), bleeds (status 0x80),
   or takes the damage (0x138) and reacts with action 3 (or 5 for strong hits, 0x13D >= 0x80). */
void func_0062F130(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_0062F130(DrawObjFull *o) {
    s16 hp;
    s32 id;

    if (D_0048BF60.unk28 != 0) {
        FIELD(o, u8, 0x13F) = 0;
        return;
    }
    if (FIELD(o, u8, 0x13F) == 0) {
        return;
    }
    FIELD(o, u8, 0x13F) = 0;
    FIELD(o, u8, 0x115) |= 1;
    if (o->type == 0 && FIELD(o, u8, 0x150) == 2 && FIELD(o, u8, 0x13D) == 9) {
        o->unkBA0 |= GAME(0x40000800, 0x210000);
        o->unk544 = 0;
        o->unkBA0 |= GAME(0x20, 0x40);
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        FIELD(o, u8, 0x115) |= 1;
        func_0064C620(o, 5);
        return;
    }
    if (o->unkBA0 & GAME(0x200008, 0x1008)) {
        return;
    }
    if (o->type == 1 && func_001AF340(D_0048BF60.unk1D) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && FIELD(o, u8, 0x148) == 0) {
        return;
    }
    if (o->unkBA0 & GAME(0x80, 0x20)) {
        if ((s16)FIELD(o, u16, 0xC5E) - D_0023AE70[FIELD(o, u8, 0x140)] <= 0) {
            FIELD(o, u16, 0xC5E) = 1;
        } else {
            FIELD(o, u16, 0xC5E) -= D_0023AE70[FIELD(o, u8, 0x140)];
        }
        if (FIELD(o, u8, 0x13D) >= 0x10) {
            FIELD(o, u8, 0x13D) = 1;
        }
        o->act[0] = 3;
        o->act[1] = FIELD(o, u8, 0x13D);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        FIELD(o, u8, 0x115) |= 1;
        return;
    }
    if (FIELD(o, u8, 0x148) == 0 && func_001AF540(o) == 1
        && (D_00476DD0[FIELD(o, u8, 0x149) & 3].unkBA0 & GAME(0x80, 0x20))) {
        func_0034B7D0(0x25, D_00476DD0[FIELD(o, u8, 0x149)].unkB98, 0);
    }
    if ((FIELD(o, u8, 0x143) & 2) && !(o->unkBA0 & GAME(0x400000, 0x10000000))) {
        func_0062ED10(o, 1);
    }
    if ((FIELD(o, u8, 0x143) & 4) && !(o->unkBA0 & GAME(0x400000, 0x10000000))) {
        func_0062ED10(o, 2);
    }
    o->unkC64 = 0;
    o->unkAB8 = 0;
    o->unkAD4 = 0;
    if (func_001AF540(o) == 1) {
        func_005C4260();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->unkBB4 + 5;
        }
        if ((u16)D_003967D0[FIELD(o, u8, 0xC7A)].owner != id) {
            func_0064E360(o, 2, FIELD(o, u8, 0xC7A));
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        func_0064E360(o, 1, FIELD(o, u8, 0xC7F));
        func_005C4EE0(o, 0, FIELD(o, u8, 0xC7F));
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->unkBA0 |= 0x80000000;
        func_0062CDA0(o);
    }
    func_00634BE0(o);
    func_00635340(o);
    if (FIELD(o, u16, 0x14E) != 0) {
        func_0062E6A0(o, FIELD(o, u16, 0x14E), 0);
    }
    if (func_001AF540(o) == 1) {
        func_006AC7D0();
    }
    func_00636F90(o);
    if (func_001AF540(o) == 1 && !(FIELD(o, u8, 0x143) & 1)) {
        D_00389694 = 1;
    }
    if (FIELD(o, u8, 0x13D) >= 0x80) {
        if (o->unkBA0 & GAME(0x800000, 0x2000)) {
            return;
        }
        if (o->unkBA0 & GAME(0xB8, 0x68)) {
            return;
        }
        if (func_0062EFC0(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = FIELD(o, s8, 0x13D) - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        memset(&FIELD(o, u8, 0xB1C), 0, 0x18);
    } else {
        hp = o->unk544;
        if (FIELD(o, s32, 0x138) > 0) {
            func_00634260(o, 3);
        }
        if (func_0062E5B0(o, FIELD(o, s32, 0x138), 0) != 0) {
            o->unk544 = 0;
            if (func_0062EFC0(o) != 0) {
                return;
            }
            if (hp >= 2) {
                o->unk544 = 1;
            }
        } else if (func_0062EFC0(o) != 0) {
            return;
        }
        o->act[0] = 3;
        o->act[1] = FIELD(o, u8, 0x13D);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 5);
    }
    FIELD(o, u8, 0x115) |= 1;
    if (func_001AF510() == 1 && o->type == 1) {
        o->unkBA0 |= GAME(0x10000000, 0x80000);
        func_0064C620(o, 5);
        o->unkBA0 &= ~GAME(0x10000000, 0x80000);
    }
}
#endif

void func_0058C380(DrawObjFull *o);
void func_0058C6B0(DrawObjFull *o);
void func_0058C880(DrawObjFull *o);
void func_0058CA60(DrawObjFull *o);
void func_0058CCB0(DrawObjFull *o);
void func_0058CD90(DrawObjFull *o);
void func_0058CE70(DrawObjFull *o);
void func_0058CF40(DrawObjFull *o);

void func_00635920(DrawObjFull *o);
void func_00639D50(DrawObjFull *o);
void func_00639DF0(DrawObjFull *o);
s32 func_005562F0(DrawObjFull *o);
s32 func_0062D6A0(DrawObjFull *o);
void func_0058C4C0(DrawObjFull *o, s32 a);

/* Way mode 8: plays the motion unkFD4 (once, or over and over). */
#ifndef VERSION_F2
void func_0058D170(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        o->unk522 = FIELD(o, s16, 0xFD4);
        if (FIELD(o, s8, 0x1155) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x48;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0x49;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        /* fall through */
    case 2:
        func_00639D50(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058D170(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep += 1;
        if (FIELD(o, s8, 0x1167) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x48;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0x49;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
    case 2:
        func_00639D50(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#endif

/* From standing into action 2 (aiming). */
#define AIM(o, k)          \
    do {                   \
        (o)->act[0] = 2;   \
        (o)->act[1] = k;   \
        (o)->act[2] = 0;   \
        (o)->act[3] = 0;   \
        func_00635920(o);  \
    } while (0)

/* Mode 9: takes aim. */
void func_0058D250(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        if (o->act[0] != 2) {
            if (o->act[0] == 1) {
                AIM(o, 0);
                break;
            }
            o->wayStep = 3;
        }
        break;
    case 2:
        func_00639D50(o);
        /* fall through */
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Mode 10: takes aim and fires once. */
void func_0058D300(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            func_005562F0(o);
            o->wayStep = 3;
            break;
        }
        if (o->act[0] == 1) {
            AIM(o, 0);
            break;
        }
        o->wayStep = 5;
        break;
    case 2:
        func_00639D50(o);
        if (o->act[1] == 1) {
            func_005562F0(o);
            o->wayStep++;
        }
        break;
    case 3:
        func_00639D50(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        break;
    case 4:
        func_00639D50(o);
        /* fall through */
    case 5:
        o->unkFCC = 0;
        break;
    }
}

/* Mode 11: lowers the gun. */
void func_0058D420(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            AIM(o, 7);
            break;
        }
        o->wayStep = 4;
        break;
    case 2:
        func_00639D50(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 3:
        func_00639D50(o);
        /* fall through */
    case 4:
        o->unkFCC = 0;
        break;
    }
}

/* Modes 12 and 14: takes aim, fires unk113C times (turning to the target before each) and lowers the gun; starts
   over when something (action 0x3F) got in between. */
#ifndef VERSION_F2
void func_0058D500(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->unk24 = func_0062D6A0(o);
            if (o->act[1] == 1) {
                func_005562F0(o);
                o->wayStep = 3;
                break;
            }
            AIM(o, 0);
            break;
        }
        if (o->act[0] == 1) {
            AIM(o, 0);
            break;
        }
        o->wayStep = 7;
        break;
    case 2:
        func_00639D50(o);
        if (o->act[1] == 1) {
            func_005562F0(o);
            o->wayStep++;
        }
        break;
    case 3:
        func_00639D50(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        if (o->act[0] == 1 && o->act[1] == 0x3F) {
            o->wayStep = 8;
        }
        break;
    case 4:
        func_00639D50(o);
        if (--FIELD(o, u8, 0x113C) != 0) {
            func_005562F0(o);
            o->wayStep = 3;
            o->unk24 = func_0062D6A0(o);
            break;
        }
        o->wayStep++;
        AIM(o, 7);
        break;
    case 5:
        func_00639D50(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 6:
        func_00639D50(o);
        /* fall through */
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        func_00639D50(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
Thing *F2_func_0063E0D0(s32 arg0);
void func_00346E40(void *from, s32 bone, void *to, u8 toBone, s16 *ang);

void func_0058D500(DrawObjFull *o) {
    u8 frame[0x40];
    Thing *temp_v0;
    Thing *var_a2;
    Thing *var_v0;
    Thing *var_v0_2;
    u8 temp_v0_2;

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep += 1;
        if (o->act[0] == 2) {
            o->unk24 = func_0062D6A0(o);
            if (o->act[1] == 1) {
                func_005562F0(o);
                o->wayStep = 3;
                return;
            }
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
        if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
        o->wayStep = 7;
        break;
    case 2:
        var_v0 = NULL;
        if (o->unkCDC != 0xFF) {
            if (o->unkCDC != 0xFF) {
                var_v0 = F2_func_0063E0D0((s32)o->unkCDC);
            }
            if (var_v0 != NULL) {
                func_00346E40(o, 0xB, var_v0, (u16)var_v0->unk551, (s16 *)(frame + 0x38));
                o->unkBC8 = FIELD(frame, s16, 0x38);
                if (o->unkBC8 >= 0x2001) {
                    o->unkBC8 = 0x2000;
                }
                if (o->unkBC8 < -0x2000) {
                    o->unkBC8 = -0x2000;
                }
            }
        }
        temp_v0 = F2_func_0063E0D0((s32)o->unkCDC);
        if (temp_v0 != NULL) {
            o->unk92 = func_00346C50(o->unk38, temp_v0->pos);
        }
        func_00639D50(o);
        if (o->act[1] == 1) {
            func_005562F0(o);
            o->wayStep += 1;
            return;
        }
        break;
    case 3:
        var_v0_2 = NULL;
        if (o->unkCDC != 0xFF) {
            if (o->unkCDC != 0xFF) {
                var_v0_2 = F2_func_0063E0D0((s32)o->unkCDC);
            }
            if (var_v0_2 != NULL) {
                func_00346E40(o, 0xB, var_v0_2, (u16)var_v0_2->unk551, (s16 *)(frame + 0x30));
                o->unkBC8 = FIELD(frame, s16, 0x30);
                if (o->unkBC8 >= 0x2001) {
                    o->unkBC8 = 0x2000;
                }
                if (o->unkBC8 < -0x2000) {
                    o->unkBC8 = -0x2000;
                }
            }
        }
        func_00639D50(o);
        if (o->act[1] == 1) {
            o->wayStep += 1;
        }
        if ((o->act[0] == 1) && (o->act[1] == 0x3F)) {
            o->wayStep = 8;
        }
        break;
    case 4:
        func_00639D50(o);
        temp_v0_2 = FIELD(o, u8, 0x1154) - 1;
        FIELD(o, u8, 0x1154) = temp_v0_2;
        if (temp_v0_2 & 0xFF) {
            func_005562F0(o);
            o->wayStep = 3;
            o->unk24 = func_0062D6A0(o);
            var_a2 = NULL;
            if (o->unkCDC != 0xFF) {
                if (o->unkCDC != 0xFF) {
                    var_a2 = F2_func_0063E0D0((s32)o->unkCDC);
                }
                if (var_a2 != NULL) {
                    func_00346E40(o, 0xB, var_a2, (u16)var_a2->unk551, (s16 *)(frame + 0x28));
                    o->unkBC8 = FIELD(frame, s16, 0x28);
                    if (o->unkBC8 >= 0x2001) {
                        o->unkBC8 = 0x2000;
                    }
                    if (o->unkBC8 < -0x2000) {
                        o->unkBC8 = -0x2000;
                        return;
                    }
                }
            }
        } else {
            o->wayStep += 1;
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    case 5:
        func_00639D50(o);
        if (o->act[0] == 1) {
            o->wayStep += 1;
        }
        break;
    case 6:
        func_00639D50(o);
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        func_00639D50(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}
#endif

/* How o turns to face heading to: 3 he does (within near), 1 one way, 2 the other, 0x15 right round. */
s32 func_0058DB50(DrawObjFull *o, s32 to, s32 near);
#ifdef NON_MATCHING   /* registers */
s32 func_0058DB50(DrawObjFull *o, s32 to, s32 near) {
    s32 d = ((s16)to - o->unk92) & 0xFFFF;

    if (d >= (-(s16)near & 0xFFFF) || d < (near & 0xFFFF)) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}
#endif

/* Mode 13: turns to heading unkFF4. */
#ifndef VERSION_F2
void func_0058D740(DrawObjFull *o) {
    u8 was = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x400);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != was) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058D740(DrawObjFull *o) {
    u8 temp_s0;
    u8 var_v1;

    temp_s0 = o->act[1];
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep += 1;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x400);
        var_v1 = 3;
        switch (o->act[1]) {
        default:
            var_v1 = 4;
            if (o->act[1] == 3) {
            case 0x15:
                o->wayStep = var_v1;
            }
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        }
        if (o->act[1] != (temp_s0 & 0xFF)) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
            break;
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}
#endif

/* Mode 15: turns to heading unkFF4, then goes on as in mode 0. */
#ifndef VERSION_F2
void func_0058D8F0(DrawObjFull *o) {
    u8 was = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
        /* fall through */
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != was) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        func_0058C4C0(o, 1);
        func_00639DF0(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058D8F0(DrawObjFull *o) {
    u8 temp_s0;

    temp_s0 = o->act[1];
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep += 1;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != (temp_s0 & 0xFF)) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
            break;
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        func_0058C4C0(o, 1);
        func_00639DF0(o);
        break;
    }
}
#endif


/* The movement step of a character's current way of moving (0xFB7). */
void func_0058C240(DrawObjFull *o) {
    switch (o->way) {
    case 0:
        func_0058C380(o);
        break;
    case 1:
        func_0058C6B0(o);
        break;
    case 2:
        func_0058C880(o);
        break;
    case 3:
        func_0058CA60(o);
        break;
    case 4:
        func_0058CCB0(o);
        break;
    case 5:
        func_0058CD90(o);
        break;
    case 6:
        func_0058CE70(o);
        break;
    case 7:
        func_0058CF40(o);
        break;
    case 8:
        func_0058D170(o);
        break;
    case 9:
        func_0058D250(o);
        break;
    case 10:
        func_0058D300(o);
        break;
    case 11:
        func_0058D420(o);
        break;
    case 12:
        func_0058D500(o);
        break;
    case 13:
        func_0058D740(o);
        break;
    case 14:
        func_0058D500(o);
        break;
    case 15:
        func_0058D8F0(o);
        break;
    case 16:
        break;
    }
}

u8 func_0058DAB0(DrawObjFull *o, f32 *to, s16 tol);
f32 func_006343D0(DrawObjFull *o, f32 *to);
void func_0058C4C0(DrawObjFull *o, s32 a);
void func_00639DF0(DrawObjFull *o);

/* Way 1: walking to 0xFDC (func_0058DAB0 picks the step: 3 there, 1/2 turning, 0x15 ...), then
   standing once within 20. */
void func_0058C6B0(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 3;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (func_006343D0(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        func_0058C4C0(o, 0);
        func_00639DF0(o);
        break;
    }
}

s16 func_346C50(f32 *from, f32 *to);

/* The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning
   left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round. */
u8 func_0058DAB0(DrawObjFull *o, f32 *to, s16 tol) {
    u16 d = func_346C50(o->unk38, to) - o->unk92;

    if (d >= (u16)-tol || d < (u16)tol) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}

f32 func_00191A70(f32 x);
f32 func_001A42E0(f32 t, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3);

/* Turns the character toward 0xFDC (mode 2: away from it), eased, at most 0x400 a frame. */
void func_0058C4C0(DrawObjFull *o, s32 mode) {
    u16 step;
    u16 target;
    s16 ds;
    u16 d;

    switch (mode) {
    case 0:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 1:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC);
        break;
    case 2:
        step = 0x400;
        target = func_346C50(o->unk38, o->unkFDC) + 0x7FFF + 1;
        break;
    }
    d = (u32)((s16)((target - o->unk92) & 0xFFFF) *
              func_001A42E0(func_00191A70((s16)(target - o->unk92)) / 32768.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f));
    ds = d;
    if (func_00191A70(ds) < step) {
        o->unk92 += ds;
    } else if (d < 0x8000) {
        o->unk92 += (s16)step;
    } else {
        o->unk92 -= (s16)step;
    }
}

/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);

extern CharStep D_006DECD0[];
extern CharStep D_006DED10[];
void func_005E91A0(DrawObjFull *o);
void func_001AF1C0(u8 player);
s32 func_00635970(DrawObjFull *o);
s32 func_0061DF00(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_00639DF0(DrawObjFull *o);

void func_00639D50(DrawObjFull *o) {
    D_006DECD0[o->act[0]](o);
}

/* Action 0: the character appears (then the action's kind runs at once). */
void func_00639D70(DrawObjFull *o) {
    o->act[0]++;
    o->visible = 1;
    func_005E91A0(o);
    o->unkBA4 |= 0x8000000;
    if (o->type == 0) {
        o->unkBD0 = 0;
    }
    func_001AF1C0(o->kind);
    func_00639DF0(o);
}

void func_00639DF0(DrawObjFull *o) {
    o->unkBA0 &= ~GAME(0x200, 0x400);
    D_006DED10[o->act[1]](o);
}

/* Kind 0: standing (its motion started, then looped). */
void func_00639E20(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft: delay slots in the case tests */
#ifndef VERSION_F2
void func_00639E20(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
    o->unk548 &= ~1;
    if (func_00635970(o)) {
        o->act[2] = 0;
    }
    if (func_0061DF00(o)) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        func_00635950(o);
        o->unkC0[0] = 0.0f;
        o->unkC0[1] = 0.0f;
        o->unkC0[2] = 0.0f;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0(o);
        break;
    case 1:
        o->act[2] = 10;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        func_00635950(o);
        o->unkBA8 = 1.0f;
    case 10:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
            if (o->unk520 != 0x2001) {
                func_005A4490(o, 0x2051, 0.0f, 8.0f);
                func_0055C4E0(o);
            }
        }
        break;
    case 11:
        func_0055C030(o, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00645A20(DrawObjFull *o);

void func_00639E20(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
    o->unk548 &= ~1;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (func_0061DF00(o) != 0) {
        func_00645A20(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        func_00635950(o);
        o->unkC0[0] = 0.0f;
        o->unkC0[1] = 0.0f;
        o->unkC0[2] = 0.0f;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 1:
        o->act[2] = 0xA;
        o->unk54F = 0;
        o->unkD10[0] = 0;
        func_00635950(o);
        o->unkBA8 = 1.0f;
    case 0xA:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
            if (o->unk520 != 0x2001) {
                func_005A4490(o, 0x2051, 0.0f, 8.0f);
                func_0055C4E0((DrawObjFull *)o);
            }
        }
        break;
    case 0xB:
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    }
}
#endif
#endif

/* Way 0 (standing about): after two frames, a character not busy with something (actions 3-5,
   7) goes back to standing. */
#ifdef NON_MATCHING   /* branch layout of the case-1 test and delay slots */
void func_0058C380(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        switch (o->act[0]) {
        case 1:
            if (o->act[1] == 0) {
                break;
            }
        default:
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0(o);
            func_00639DF0(o);
            break;
        case 3:
        case 4:
        case 5:
        case 7:
            break;
        }
        break;
    case 2:
        func_00639D50(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}
#endif

typedef struct {
    u8 heavy;           /* 0x00 */
    u8 unk1;            /* 0x01: its turn-speed column (action 0x80) */
    u8 unk2[0x42];
} WeaponTurn;

extern WeaponTurn D_006E5944[];
extern s16 D_006E7210[][13];    /* (action 0x80) by condition */
extern s16 *D_006E72E0[];       /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[];       /* (the same while 0xBA0 & 0x2000) */
extern s16 D_006E76C0[];        /* (0xBA0 & 0x80) by the action's kind */
extern s16 D_006E7280[][8];     /* 0x8000 | n: per character */
extern s16 D_006E7630[][8];
f32 func_00191A70(f32 x);

/* How fast the character turns this frame (0x10000 a turn): by its action, condition and
   weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn. */
s16 func_0062DBC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close: delay slots in the action switch and the tail's returns */
#ifndef VERSION_F2
s16 func_0062DBC0(DrawObjFull *o) {
    s16 sp;
    u8 cond;
    s16 t;
    f32 f;
    s16 d;
    s16 r;
    u8 w;

    cond = o->unkB9B;
    if (o->unkD90 != 0) {
        return 0;
    }
    if (o->unkBA0 & GAME(0x18, 0x8)) {
        cond = 3;
    }
    if (o->unkBA0 & GAME(0x20, 0x40)) {
        cond = 0;
    }
    switch (o->unk54F) {
    case 0xA:
    case 0:
        f = o->unkBA8;
        t = 0;
        break;
    case 1:
        f = 1.0f;
        t = 1;
        break;
    case 2:
        f = 1.0f;
        t = 2;
        break;
    case 3:
        f = 1.0f;
        t = 3;
        break;
    case 4:
        f = 1.0f;
        t = 4;
        break;
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        f = 1.0f;
        t = 5;
        break;
    case 0x80:
        f = o->unkBA8;
        t = 0;
        break;
    case 0x21:
        f = o->unkBA8;
        t = 6;
        break;
    case 0x22:
        f = 1.0f;
        t = 7;
        break;
    case 0x23:
        f = 1.0f;
        t = 8;
        break;
    case 0x24:
        f = 1.0f;
        t = 9;
        break;
    default:
        t = 0;
        f = 1.0f;
        break;
    }
    switch (o->unk54F) {
    default:
        w = D_006E5944[(u16)o->unkCA8].heavy;
        if (o->unkBA0 & GAME(0x2000, 0x800000)) {
            sp = D_006E7690[t][cond * 10 + w];
        } else {
            sp = D_006E72E0[t][cond * 10 + w];
        }
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            sp = D_006E76C0[t];
        }
        break;
    case 0x80:
        sp = D_006E7210[cond][D_006E5944[(u16)o->unkCA8].unk1];
        break;
    }
    if (sp & 0x8000) {
        if (o->unkBA0 & GAME(0x2000, 0x800000)) {
            sp = D_006E7630[sp & 0x7FFF][o->unkB98];
        } else {
            sp = D_006E7280[sp & 0x7FFF][o->unkB98];
        }
    }
    sp *= (s16)(D_00306590.unkC ? 2 : 1);
    if (!(f <= 0.0f)) {
        sp = sp * f;
    }
    if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
        return sp;
    }
    if (o->unk54F == 0x80) {
        return sp;
    }
    switch (o->act[1]) {
    case 4:
    case 5:
    case 7:
    case 8:
        if (FIELD(o, f32, 0x1E4) < FIELD(o, f32, 0x1EC)) {
            sp *= 2;
        }
        break;
    }
    switch (o->act[1]) {
    case 9:
    case 10:
    case 11:
        if (func_00191A70(o->unkBCE - 0x8000 - o->unk92) <= sp) {
            sp = func_00191A70(o->unkBCE - 0x8000 - o->unk92);
        }
        return sp;
    }
    d = o->unkBCE - o->unk92;
    if (d == -0x8000) {
        d = 0x7FFF;
    }
    r = func_00191A70(d);
    if (r < sp) {
        sp = r;
    } else if (r > 0x6000) {
        sp *= 4;
    } else if (r > 0x4000) {
        sp *= 2;
    }
    return sp;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];

s16 func_0062DBC0(DrawObjFull *o) {
    f32 var_f1;
    s16 *var_a1_2;
    s16 *var_v0_3;
    s16 *var_v0_4;
    s16 var_s0;
    s32 temp_a0;
    s64 temp_a1;
    s64 temp_v1_3;
    s64 var_a1_3;
    s64 var_a5;
    s64 var_s0_2;
    s64 var_s0_3;
    s64 var_v0;
    s64 var_v0_2;
    s64 var_v1;
    u8 temp_a2;
    u8 temp_v1;
    u8 temp_v1_2;

    u8 var_a1;

    var_a1 = o->unkB9B;
    if (o->unkD90 != 0) {
        return 0;
    }
    temp_a0 = o->unkBA0;
    if (temp_a0 & 8) {
        var_a1 = 3;
    }
    if (temp_a0 & 0x40) {
        var_a1 = 0;
    }
    temp_v1 = o->unk54F;
    switch (temp_v1) {
    case 0xA:
    case 0:
        var_f1 = o->unkBA8;
        var_a5 = 0;
        break;
    case 1:
        var_f1 = 1.0f;
        var_a5 = (s16)(1);
        break;
    case 2:
        var_f1 = 1.0f;
        var_a5 = (s16)(2);
        break;
    case 3:
        var_f1 = 1.0f;
        var_a5 = (s16)(3);
        break;
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        var_f1 = 1.0f;
        var_a5 = 4;
        break;
    case 0x80:
        var_f1 = o->unkBA8;
        var_a5 = 0;
        break;
    case 0x21:
        var_f1 = o->unkBA8;
        var_a5 = 5;
        break;
    case 0x22:
        var_f1 = 1.0f;
        var_a5 = 6;
        break;
    case 0x23:
        var_f1 = 1.0f;
        var_a5 = 7;
        break;
    case 0x24:
        var_f1 = 1.0f;
        var_a5 = 8;
        break;
    default:
        var_a5 = 0;
        var_f1 = 1.0f;
        break;
    }
    if (temp_v1 != 0x80) {
        temp_a2 = FIELD(((u8 *)D_006E5944 + ((u16)o->unkCA8 * 0x44)), u8, 0);
        if (temp_a0 & 0x800000) {
            var_v0_2 = (s16)(var_a5);
            var_a1_2 = &D_006E7690[var_v0_2][(temp_a2 & 0xFF) + ((var_a1 & 0xFF) * 0xA)];
        } else {
            var_v0_2 = (s16)(var_a5);
            var_a1_2 = &D_006E72E0[var_v0_2][(temp_a2 & 0xFF) + ((var_a1 & 0xFF) * 0xA)];
        }
        var_s0 = *var_a1_2;
        var_a1_3 = (s64)(s64)var_s0 << 0x30;
        if (temp_a0 & 0x20) {
            var_v0_3 = &D_006E76C0[var_v0_2];
            goto block_40;
        }
    } else {
        var_v0_3 = &D_006E7210[var_a1 & 0xFF][FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0)];
block_40:
        var_s0 = *var_v0_3;
        var_a1_3 = (s64)(s64)var_s0 << 0x30;
    }
    temp_a1 = var_a1_3 >> 0x30;
    if (temp_a1 & 0x8000) {
        if (temp_a0 & 0x800000) {
            var_v0_4 = &D_006E7630[temp_a1 & 0x7FFF][o->unkB98];
        } else {
            var_v0_4 = &D_006E7280[temp_a1 & 0x7FFF][o->unkB98];
        }
        var_s0 = *var_v0_4;
    }
    var_s0_2 = (s16)((var_s0 * ((s16)(((D_00306590.unkC == 0) ? 1 : 2)))));
    if (!(var_f1 <= 0.0f)) {
        var_s0_2 = (s16)((s32)((f32)var_s0_2 * var_f1));
    }
    if (!(temp_a0 & 0x800000)) {
        goto block_74;
    }
    if (temp_v1 == 0x80) {
        goto block_74;
    }
    temp_v1_2 = o->act[1];
    if ((temp_v1_2 != 8) && (temp_v1_2 != 7) && (temp_v1_2 != 5) && (temp_v1_2 != 4)) {
    } else if (o->unk1E4 < FIELD(o, f32, 0x1EC)) {
        var_s0_2 = (s16)((var_s0_2 * 2));
    }
    if ((temp_v1_2 != 0xB) && (temp_v1_2 != 0xA) && (temp_v1_2 != 9)) {
        var_v1 = (s16)((o->unkBCE - o->unk92));
        if (var_v1 == -0x8000) {
            var_v1 = 0x7FFF;
        }
        temp_v1_3 = (s16)((s32)func_00191A70((f32)((s16)(var_v1))));
        if (temp_v1_3 < ((s16)(var_s0_2))) {
            var_s0_2 = temp_v1_3;
        } else {
            if (temp_v1_3 >= 0x6001) {
                var_s0_3 = (var_s0_2 * 4) << 0x30;
                goto block_73;
            }
            if (temp_v1_3 >= 0x4001) {
                var_s0_3 = (var_s0_2 * 2) << 0x30;
                goto block_73;
            }
        }
        goto block_74;
    }
    var_v0 = var_s0_2;
    if (func_00191A70((f32)((o->unkBCE - 0x8000) - o->unk92)) <= (f32)var_s0_2) {
        var_s0_3 = (s64)(s32)func_00191A70((f32)((o->unkBCE - 0x8000) - o->unk92)) << 0x30;
block_73:
        var_s0_2 = var_s0_3 >> 0x30;
block_74:
        var_v0 = var_s0_2;
    }
    return (s16)var_v0;
}
#endif
#endif
f32 func_005A41B0(DrawObjFull *o, u16 motion, s32 a);
void func_0055C520(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
extern f32 D_00239DFC;

/* Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other). */
void func_00639FA0(DrawObjFull *o) {
    s16 m;

    o->unkBA4 |= 0x100;
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (o->act[1] == 1) {
        o->unk92 -= func_0062DBC0(o);
    } else {
        o->unk92 += func_0062DBC0(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 8) {
            o->unkBA8 = 1.0f;
        }
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            o->unkBA8 = D_00239DFC;
        }
    case 1:
        o->act[2]++;
        if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
            func_0055C520(o);
            switch (o->unk520) {
            case 0x2003:
                m = 0x2003;
                break;
            case 0x2004:
                m = 0x2004;
                break;
            default:
                m = 0x2003;
                break;
            }
            if (o->unk520 != m) {
                func_005A4490(o, m, func_005A41B0(o, m, 0), 14.0f);
                func_0055C4E0(o);
            } else {
                func_0055C030(o, o->unkBA8);
                func_0055C4E0(o);
            }
        } else {
            func_0055C030(o, o->unkBA8);
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 12.0f);
        func_0055C4E0(o);
        break;
    }
}

DrawObjFull *func_00634C00(s32 i);

/* What o holds on to (0xC66: a player, or with 0x8000 a thing; 0xFFFF: nothing). */
f32 func_00191690(const f32 *v);

/* How far pos is from o. */
f32 func_00634380(DrawObjFull *o, f32 *pos) {
    f32 d[3];

    d[0] = pos[0] - o->unk38[0];
    d[1] = pos[1] - o->unk38[1];
    d[2] = pos[2] - o->unk38[2];
    return func_00191690(d);
}

/* How far pos is from o across the floor (the height left out). */
f32 func_006343D0(DrawObjFull *o, f32 *pos) {
    Vec3 d;
    f32 *p = &d.x;

    p[0] = pos[0] - o->unk38[0];
    p[1] = pos[1] - o->unk38[1];
    p[2] = pos[2] - o->unk38[2];
    d.y = 0.0f;
    return func_00191690(p);
}

DrawObjFull *func_006350A0(DrawObjFull *o) {
    DrawObjFull *r = NULL;
    u16 h = o->unkC66;

    if (h == 0xFFFF) {
        return r;
    }
    switch ((s32)(h & 0x8000) >> 15) {
    case 0:
        r = &D_00476DD0[h & 0x7FFF];
        break;
    case 1:
        r = func_00634C00(h & 0x7FFF);
        break;
    }
    return r;
}

/* Whether the floor 30 ahead of o (50 up; behind it when it moves backwards, 0x4EC < 0) is of
   kind 1; out gets the point. */
#ifndef VERSION_F2
u8 func_00635160(DrawObjFull *o, f32 *out) {
    u8 kind;
    u8 r = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        func_00191590(out, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    } else {
        func_00191590(out, D_00239D30 * (s32)((o->unk92 + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->unk38[0];
    out[1] += o->unk38[1];
    out[2] += o->unk38[2];
    func_005E5B40(out, &kind, 1);
    if (kind == 1) {
        r = 1;
    }
    func_005E5B40(out, &kind, 0xFF);
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_00635160(DrawObjFull *o, f32 *out) {
    u8 frame[0x50];
    f32 temp_f0;

    u8 var_s0;

    FIELD(frame, u8, 0x4F) = 0;
    FIELD(out, f32, 0) = 0.0f;
    FIELD(out, f32, 4) = 50.0f;
    FIELD(out, f32, 8) = 30.0f;
    var_s0 = 0xFF;
    if (!(o->unk4E4[2] < 0.0f)) {
        func_00191590(out, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
    } else {
        func_00191590(out, (D_00239D30 * (f32)((o->unk92 + 0x8000) & 0xFFFF)) / 65536.0f);
    }
    FIELD(out, f32, 0) += o->unk38[0];
    FIELD(out, f32, 4) = (f32)(FIELD(out, f32, 4) + o->unk38[1]);
    FIELD(out, f32, 8) = (f32)(FIELD(out, f32, 8) + o->unk38[2]);
    temp_f0 = func_005E5B40(out, (frame + 0x4F), 1);
    if (FIELD(frame, u8, 0x4F) == 1) {
        if (func_00191A70(o->unk38[1] - temp_f0) < 50.0f) {
            var_s0 = 1;
        }
    }
    func_005E5B40(out, (frame + 0x4F), 0xFF);
    return var_s0;
}
#endif

extern u16 D_0023A8E8[2];       /* how steep: slopes from the first on, stairs from the second */
void func_005E5BC0(const f32 *p, f32 *m, s32 want);
s16 func_001918C0(f32 rad);
f32 func_00191B50(f32 y, f32 x);

/* How the floor of kind 1 under o slopes the way he faces: 2 up (below the first angle), 0 level, 1 down;
   0xFF: another floor. */
u8 func_005A6070(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
u8 func_005A6070(DrawObjFull *o) {
    extern f32 D_00239CE4;
    f32 out[3];
    f32 up[3];
    f32 p[4];
    f32 m[16];
    u8 r = 0xFF;
    u16 a;
    u32 i;

    if (func_00635160(o, p) == 1) {
        func_005E5BC0(p, m, 0xFF);
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        func_001913A0(out, up, m);
        if (out[0] == 0.0f) {
            out[0] = D_00239CE4;
        }
        a = (s16)func_00191A70((f32)(s16)(o->unk92 - (s16)func_001918C0(func_00191B50(out[0], out[2]))));
        for (i = 0; i < 2; i++) {
            if (a < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}
#endif

typedef struct { s32 w[8]; } MotLayer32;
extern u16 D_006E7C10[][3];     /* the walk motions (by condition), per kind 0-2 */
u8 func_005A6070(DrawObjFull *o);
f32 func_005A42B0(DrawObjFull *o, u16 id, s32 c);

/* The motion state of o's bones in layer id kept as the one to blend from (the model's second set). */
void func_005A3B60(DrawObjFull *o, s32 id);
#ifdef NON_MATCHING   /* registers */
void func_005A3B60(DrawObjFull *o, s32 id) {
    Slot1468 *m = (Slot1468 *)o->model;
    u8 **from = (u8 **)m->unk0;
    u8 **to = (u8 **)m->unk4;
    u8 i;
    u8 k;

    if (to[0] == NULL) {
        return;
    }
    for (i = 0; i < m->nblocks; i++) {
        if ((u16)id == FIELD(from[i], u16, 0xC6)) {
            FIELD(to[i], s32, 0xD4) = FIELD(from[i], s32, 0xD4);
            FIELD(to[i], s32, 0xD8) = FIELD(from[i], s32, 0xD8);
            for (k = 0; k < 10; k++) {
                ((s16 *)(to[i] + 0x15C))[k] = ((s16 *)(from[i] + 0x15C))[k];
            }
        }
    }
}
#endif
void func_0055C520(DrawObjFull *o);

/* Starts walk motion n (0-2) unless it already plays (act[2] = 1), carrying the frame over when
   the walk kind is the same; on a floor of another kind (or while walk motion 0x2010-0x2015
   plays) it uses the first condition's motion. */
void func_0063A240(DrawObjFull *o, u8 n);
#ifdef NON_MATCHING   /* the original leaves nops in two branch delay slots; the jump table's addi */
void func_0063A240(DrawObjFull *o, u8 n) {
    f32 frame;
    u8 kind;
    u8 r;
    u16 *id;
    f32 tmp[4];

    if (o->act[2] == 0xFF) {
        return;
    }
    r = func_00635160(o, tmp);
    switch (n) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    }
    if (r == 1) {
        id = &D_006E7C10[func_005A6070(o) & 3][n];
        if (o->unk520 == *id) {
            o->act[2] = 1;
            return;
        }
        if (o->unk54F == kind) {
            frame = func_005A42B0(o, *id, 0);
            *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
            func_005A3B60(o, 0);
        } else {
            frame = 0.0f;
            memset((u8 *)o + 0x364, 0, 0x20);
        }
        o->unkBA8 = 1.0f;
        o->unkBA8 *= o->unkBC0;
        func_0055C520(o);
        func_005A4490(o, *id, frame, 30.0f);
        func_0055C4E0(o);
        o->unk54F = kind;
        o->act[2] = 2;
        return;
    }
    switch (o->unk520) {
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        id = &D_006E7C10[0][n];
        frame = func_005A42B0(o, *id, 0);
        *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
        func_005A3B60(o, 0);
        o->unkBA8 = 1.0f;
        o->unkBA8 *= o->unkBC0;
        func_0055C520(o);
        func_005A4490(o, *id, frame, 30.0f);
        func_0055C4E0(o);
        o->unk54F = kind;
        o->act[2] = 2;
        break;
    }
}
#endif
void func_0063A4D0(DrawObjFull *o);
f32 func_005A6FF0(DrawObjFull *o, u16 motion);
void func_005A7320(DrawObjFull *o);

/* Kinds 3-8 of action 1: walking (6), and walking while turning (7, 8). */
/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. */
void func_0063A5F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* the jump table's addi (as func_0063A940) */
void func_0063A5F0(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, start, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[1]) {
    case 3:
    case 4:
    case 5:
        o->unkBA4 |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 3:
        break;
    case 4:
        o->unk92 -= func_0062DBC0(o);
        break;
    case 5:
        o->unk92 += func_0062DBC0(o);
        break;
    }
    r = func_00635160(o, tmp);
    func_0063A240(o, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->unk54F) {
            case 3:
            case 4:
                func_0063A4D0(o);
                start = func_005A6FF0(o, 0x2003);
                break;
            }
        }
        o->unk54F = 1;
        o->unkD10[0] = 1;
        if (o->unk520 != 0x2003) {
            func_005A4490(o, 0x2003, start, 10.0f);
        }
        break;
    case 1:
        if (r != 1 && o->unk520 != 0x2003) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            func_005A4490(o, 0x2003, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 1;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00635950(o);
            break;
        }
        func_0055C4E0(o);
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
    case 2:
        func_0063A4D0(o);
        func_0055C030(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    }
    func_005A7320(o);
}
#endif

/* Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then
   standing. */
void func_0063B2C0(DrawObjFull *o) {
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    o->unkBA4 |= 0x100;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 5;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x200A, 0.0f, 10.0f);
        break;
    case 1:
        if (func_0055C030(o, o->unkBA8) > 0) {
            func_005A4490(o, 0x200B, 0.0f, 0.0f);
            o->unk92 += 0x8000;
            o->act[2]++;
        }
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 12.0f);
            func_0055C4E0(o);
        }
        break;
    }
}

void func_0063A940(DrawObjFull *o);
#ifdef NON_MATCHING   /* only the jump table's addi (ours addiu) */
#ifndef VERSION_F2
void func_0063A940(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    o->unkBA4 |= 0x100;
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, start, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[1]) {
    case 6:
    case 7:
    case 8:
        o->unkBA4 |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 6:
        break;
    case 7:
        o->unk92 -= func_0062DBC0(o);
        break;
    case 8:
        o->unk92 += func_0062DBC0(o);
        break;
    }
    r = func_00635160(o, tmp);
    func_0063A240(o, 2);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->unk54F) {
            case 1:
                func_0063A4D0(o);
                start = func_005A6FF0(o, 0x2005);
                break;
            }
        }
        o->unk54F = 3;
        o->unkD10[0] = 2;
        if (o->unk520 != 0x2005) {
            if (o->unkB98 == 0 && o->unk520 != 0x2003 && start < 1.0f) {
                func_0055C520(o);
                func_005A4490(o, 0x2005, start, -10.0f);
            } else {
                func_005A4490(o, 0x2005, start, 10.0f);
            }
        }
        break;
    case 1:
        if (r != 1 && o->unk520 != 0x2005) {
            func_005A4490(o, 0x2005, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 3;
        o->unkD10[0] = 2;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00635950(o);
            break;
        }
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
        func_0055C4E0(o);
    case 2:
        func_0063A4D0(o);
        func_0055C030(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    }
    func_005A7320(o);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239D80;

void func_0063A940(DrawObjFull *o) {
    u8 frame[0x50];
    f32 var_f20;

    s32 temp_s0;

    var_f20 = 0.0f;
    o->unkBA4 |= 0x100;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[1] == 8 || o->act[1] == 7 || o->act[1] == 6) {
        o->unkBA4 |= 0x100;
    }
    switch (o->act[1]) {
    case 6:
        break;
    case 7:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 8:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    temp_s0 = func_00635160(o, (f32 *)(frame + 0x40)) & 0xFF;
    func_0063A240(o, 2);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if ((temp_s0 & 0xFF) != 1) {
            if (o->unk54F == 1) {
                func_0063A4D0(o);
                var_f20 = func_005A6FF0(o, 0x2005);
            }
        }
        o->unk54F = 3;
        o->unkD10[0] = 2;
        if (o->unk520 != 0x2005) {
            if (o->unkB98 == 0) {
                if ((o->unk520 != 0x2003) && (var_f20 < 1.0f)) {
                    func_0055C520((DrawObjFull *)o);
                    func_005A4490(o, 0x2005, var_f20, -10.0f);
                } else {
                    goto block_30;
                }
            } else {
block_30:
                func_005A4490(o, 0x2005, var_f20, 10.0f);
            }
        }
        break;
    case 1:
        if (((temp_s0 & 0xFF) != 1) && (o->unk520 != 0x2005)) {
            func_005A4490(o, 0x2005, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 3;
        o->unkD10[0] = 2;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00635950(o);
            break;
        }
        func_0055C4E0((DrawObjFull *)o);
    case 2:
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 0x20) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
        if (o->unk188 != 0) {
            if (((temp_s0 & 0xFF) != 1) && ((s32)o->unkB9B < 2) && (o->unk38[1] < o->unk184)) {
                o->unkBA8 *= D_00239D80;
            }
        }
        func_0063A4D0(o);
        func_0055C030((DrawObjFull *)o, o->unkBA8);
        break;
    default:
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
    func_005A7320(o);
}
#endif

/* The motion layers as func_0063A4D0 sees them (cf. objmot.c ObjLayer at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

/* Per character: the frame ranges of one motion and where they carry over to in another. */
typedef struct {
    s16 *ranges;        /* (from, to) frame pairs: a range in the old motion, then its new frames */
    s32 n;
} PhaseMap;

extern PhaseMap *D_006EFA60[4][4];  /* fine and caution, by walking/running motion pair */
extern PhaseMap *D_00719F00[4][4];  /* danger */
f32 func_005A40D0(DrawObjFull *o, u16 id, s32 c);

/* The frame a switch to motion (0x2003, 0x2005, 0x2010, 0x2013) starts on, keeping the stride's
   phase from the current one; else func_005A42B0's. */
#ifdef NON_MATCHING   /* first draft */
f32 func_005A6FF0(DrawObjFull *o, u16 motion) {
    MotLayers *l = (MotLayers *)o;
    f32 f = 0.0f;
    s32 from;
    s32 to;
    PhaseMap *m;
    s16 *r;
    s32 i;

    if (o->unkCA8 != 0 && D_006E5940[(u16)o->unkCA8].unk4 != 0) {
        return func_005A42B0(o, motion, 0);
    }
    switch (o->unk520) {
    case 0x2003:
        from = 0;
        break;
    case 0x2005:
        from = 1;
        break;
    case 0x2010:
        from = 2;
        break;
    case 0x2013:
        from = 3;
        break;
    default:
        return func_005A42B0(o, motion, 0);
    }
    switch (motion) {
    case 0x2003:
        to = 0;
        break;
    case 0x2005:
        to = 1;
        break;
    case 0x2010:
        to = 2;
        break;
    case 0x2013:
        to = 3;
        break;
    default:
        return func_005A42B0(o, motion, 0);
    }
    switch (o->unkB9B) {
    case 0:
    case 1:
        m = D_006EFA60[from][to];
        break;
    case 2:
        m = D_00719F00[from][to];
        break;
    case 3:
    default:
        return func_005A42B0(o, motion, 0);
    }
    if (m == NULL) {
        return func_005A42B0(o, motion, 0);
    }
    m += o->unkB98;
    if (m->ranges == NULL) {
        return func_005A42B0(o, motion, 0);
    }
    for (i = 0; i < m->n; i += 2) {
        r = &m->ranges[i * 2];
        if (!(l->frame0 < r[0]) && l->frame0 < r[1]) {
            f = r[2] + (l->frame0 - r[0]) / (r[1] - r[0]) * (r[3] - r[2]);
        }
    }
    if (f == 0.0f) {
        return func_005A42B0(o, motion, 0);
    }
    if (f <= func_005A40D0(o, motion, 0)) {
        return f;
    }
    return func_005A42B0(o, motion, 0);
}
#endif

extern u8 D_30659C[];
u8 func_00635160(DrawObjFull *o, f32 *out);
s8 func_0055BC80(void *l, f32 speed);
void func_192BD0(f32 frame, s32 a, s32 b);
void func_191F90(f32 from, f32 to, f32 *root, void *b);

/* Steps an extra motion layer along with the main one (twice as fast with D_30659C set). */
#ifdef NON_MATCHING   /* first draft */
void func_0063A4D0(DrawObjFull *o) {
    MotLayers *l = (MotLayers *)o;
    f32 tmp[4];
    f32 len;
    f32 k;
    s32 a;

    if (func_00635160(o, tmp) != 1) {
        return;
    }
    len = l->len;
    if (len == 0.0f || !(l->flags0 & 8)) {
        return;
    }
    k = 1.0f;
    if (D_30659C[0]) {
        k *= 2.0f;
    }
    func_0055BC80(&l->frame, k * (o->unkBA8 * (len / l->len0)));
    a = **(s32 **)((u8 *)o->model + 4);
    if (a == 0) {
        return;
    }
    func_192BD0(l->frame, a, 0);
    func_191F90(l->frame - o->unkBA8 * (k * (l->len / l->len0)), l->frame, l->root, *(void **)((u8 *)o->model + 0xA24));
    (*(s32 **)((u8 *)o->model + 0xA24))[0x70 / 4] = 0;
    (*(s32 **)((u8 *)o->model + 0xA24))[0x74 / 4] = 0;
    (*(s32 **)((u8 *)o->model + 0xA24))[0x78 / 4] = 0;
}
#endif
#endif

/* The actions a character may start this frame, first come first served (players only for
   most). */
s32 func_0061DF00(DrawObjFull *o);
s32 func_0061CCF0(DrawObjFull *o, u8 set);
s32 func_0061EDC0(DrawObjFull *o);

s32 func_00619C00(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o) != 0) {
        return 1;
    }
    if (func_0061DF00(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CCF0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EDC0(o) != 0) {
        return 1;
    }
    return 0;
}

s32 func_0061EA40(DrawObjFull *o);


/* Another chain of the action checks (cf. func_0061A1F0). */
s32 func_00619DF0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (func_0061DF00(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061E8B0(o)) {
        return 1;
    }
    return 0;
}

s32 func_0061EDF0(DrawObjFull *o);
s32 func_0061E8B0(DrawObjFull *o);

/* Another chain of the action checks (cf. func_0061A1F0). */
s32 func_00619FE0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (func_0061DF00(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061E8B0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061EDF0(o)) {
        return 1;
    }
    return 0;
}

/* A shorter chain of the action checks (cf. func_006198F0): 1 once one starts. */
s32 func_0061A1F0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (func_0061DF00(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061EA40(o)) {
        return 1;
    }
    return 0;
}

s32 func_0061EE40(DrawObjFull *o);

/* Another chain of the action checks (cf. func_0061A1F0). */
s32 func_0061A3A0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (func_0061DF00(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061EA40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061EE40(o)) {
        return 1;
    }
    return 0;
}

/* Always 1. */
s32 func_005A5130(DrawObjFull *o) {
    return 1;
}

/* Walking: turning (0x8 left, 0x4 right: action 1's step from the floor's step set) unless
   0xBA0 & 0x2000 (then func_0061C650 for players); else carrying on (func_005A5130). */
#ifdef NON_MATCHING   /* the floor switch's compares (as func_0061EA40), delay slots */
#ifndef VERSION_F2
s32 func_0061E8B0(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (c & 1) {
        return 0;
    }
    switch (o->unk54F) {
    default:
        k = 0;
        break;
    case 3:
    case 1:
    case 2:
    case 4:
        k = 0;
        break;
    case 0x2E:
    case 0x2F:
        k = 2;
        break;
    case 0x22:
    case 0x24:
    case 0x23:
        k = 1;
        break;
    }
    if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    } else if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (!func_005A5130(o)) {
        return 0;
    }
    o->act[2] = 0xFF;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061E8B0(DrawObjFull *o) {
    s32 var_a1;
    s32 var_v0;

    var_v0 = 0;
    if (!(o->ctrl.cur & 1)) {
        var_a1 = 1;
        switch (o->unk54F) {
        case 0x23:
            break;
        default:
            var_a1 = 2;
            if ((o->unk54F != 0x2F) && (o->unk54F != 0x2E)) {
                var_a1 = 0;
                switch (o->unk54F) {
                default:
                    var_a1 = 0;
                    break;
                case 1:
                case 3:
                    var_a1 = 0;
                case 2:
                    break;
                }
            }
            break;
        case 0x22:
        case 0x24:
            var_a1 = 1;
            break;
        }
        if (!(o->unkBA0 & 0x800000)) {
            if (o->ctrl.cur & 8) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD932 + ((var_a1 & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            if (o->ctrl.cur & 4) {
                o->act[0] = 1;
                o->act[1] = (u8)FIELD((D_006DD934 + ((var_a1 & 0xFF) * 0x18)), u16, 0);
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            var_v0 = 1;
            o->act[2] = 0xFF;
            
            return var_v0;
        }
        if (o->type == 0 && func_0061C650(o, 0) != 0) {
            return 1;
        }
        var_v0 = 1;
        o->act[2] = 0xFF;

        return var_v0;
    }
    return var_v0;
}
#endif
#endif

/* With 0x1 held: walking (action 1, step 3). */
s32 func_0061EDF0(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}

/* With 0x1 held: running (action 1, step 6). */
s32 func_0061EE40(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 6;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}

/* Turning on the spot from the controls (0x8 left, 0x4 right: action 1's step from the floor's
   step set); with 0x1 held, backing (step 3) unless 0x10. */
#ifdef NON_MATCHING   /* the floor switch's compares: ours leaves a nop in every beq delay slot, the original fills every other */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0061EA40(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        default:
            k = 0;
            break;
        case 3:
        case 1:
        case 2:
        case 4:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        }
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061EA40(DrawObjFull *o) {
    s32 var_v1;

    if (!(o->ctrl.cur & 1)) {
        switch (o->unk54F) {
        default:
            var_v1 = 0;
            break;
        case 2:
        case 1:
        case 3:
            var_v1 = 0;
            break;
        case 0x2E:
        case 0x2F:
            var_v1 = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            var_v1 = 1;
            break;
        }
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD932 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD934 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    if (!(o->ctrl.cur & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif
#endif


/* Starts action 1 step s[1] / s[2] of set when its button (8 / 4) is pressed. */
#ifndef VERSION_F2
s32 func_0061CCF0(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061CCF0(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD932 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD934 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* With neither button (4, 8) held: the action's sub-step to 0xFF, and 1. */
s32 func_0061EDC0(DrawObjFull *o) {
    if (!(o->ctrl.cur & 0xC)) {
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* Whether a player (not an NPC) is in func_0061D9A0's state. */
s32 func_0061AC60(DrawObjFull *o);
#ifdef NON_MATCHING   /* the type is loaded into v0 (ours v1) and the nop after its branch */
s32 func_0061AC60(DrawObjFull *o) {
    s32 r = 0;

    if (o->type == 0) {
        if (func_0061D9A0(o) != 0) {
            return 1;
        }
        r = 0;
    }
    return r;
}
#endif

s32 func_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
DrawObjFull *func_00651300(s32 i);
void func_005810E0(u8 item, u8 who);
s32 func_005C3C70(DrawObjFull *o, s32 a);
s32 func_008340C0(DrawObjFull *o, u8 item, u8 at, s8 how);
extern f32 D_006E76F0[][4][6];  /* pick-up motions' frame to take the item (shared motions, condition,
                                   height) */
extern s16 D_006E77E0[];        /* the pick-up motions by height (0xC79) */

/* Back to standing after picking up. */
#define PICKUP_DONE(o) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    func_00635920(o); \
    func_005A4490(o, 0x2050, 0.0f, 10.0f); \
    func_0055C4E0(o)

/* Action 1/0x16: picking up item unkC7A (func_00637810): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (func_008340C0), players until func_005C3C70 says,
   (6) the rest of the motion, (7) back to standing. */
void func_0063B470(DrawObjFull *o);
#ifdef NON_MATCHING   /* a first draft (508 vs 526): the finishing block is shared in the original, registers differ */
void func_0063B470(DrawObjFull *o) {
    u8 cond = o->unkB9B;
    u8 own;
    DrawObjFull *q;

    if (o->unkBA0 & 8) {
        cond = 3;
    }
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (o->unkBA4 & 0x400) {
        if (o->kind == D_0048BF60.unk1D) {
            if (o->kind + 1 != (u16)D_003967D0[o->unkC7A].owner) {
                func_0064E360(o, 2, o->unkC7A);
            }
            o->unkC64 = 0;
            if (o->act[2] == 0) {
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
                PICKUP_DONE(o);
                return;
            }
            o->act[2] = 6;
            func_0064C620(o, 1);
        }
    }
    if (func_00635970(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 9;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkE = D_00306590.unkC != 0 ? 900 : 1800;
        if (o->type == 0 && func_001AF4D0() == 1 && o->isNpc != 0) {
            o->unkE = D_00306590.unkC != 0 ? 15 : 30;
        }
        /* fall through */
    case 1:
        o->act[2]++;
        /* fall through */
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        if ((u16)D_003967D0[o->unkC7A].owner != 0) {
            o->unkC79 = 2;
            func_005A4490(o, 0x2036, 0.0f, 10.0f);
            o->act[3] = 5;
        } else {
            func_005A4490(o, D_006E77E0[o->unkC79], 0.0f, 10.0f);
            o->act[3] = o->unkC79;
        }
        if (o->type == 1) {
            o->act[2] = 6;
        }
        break;
    case 3:
        if (func_00543460(o, 0, D_006E76F0[o->unkB99][cond][o->act[3]], o->unkBA8) != 0) {
            o->act[2]++;
            o->unkC = D_00306590.unkC != 0 ? 600 : 1200;
            if (func_001AF510() == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    func_0064E360(o, 1, o->unkC7A);
                } else {
                    o->act[2]++;
                }
            } else {
                o->act[2]++;
            }
        }
        func_0055C030(o, o->unkBA8);
        break;
    case 4:
        if (func_001AF510() != 1) {
            break;
        }
        own = (u8)D_003967D0[o->unkC7A].owner;
        if (own != 0 && own != o->kind + 1) {
            if (own < 5) {
                if (D_00476DD0[own - 1].unk54F != 0x15) {
                    o->act[2] = 6;
                    func_0064C620(o, 1);
                    if (func_001AF4D0() == 1) {
                        o->unkB34 = 0;
                        func_005810E0(o->unkC7A, o->kind);
                    }
                    break;
                }
            } else {
                q = func_00651300(own - 1);
                if (q == NULL || q->unk54F != 0x15) {
                    o->act[2] = 6;
                    func_0064C620(o, 1);
                    if (func_001AF4D0() == 1) {
                        o->unkB34 = 0;
                        func_005810E0(o->unkC7A, o->kind);
                    }
                    break;
                }
            }
        }
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        if (o->unkB34 == 1) {
            o->unkB34 = 0;
            o->act[2] = 5;
            break;
        }
        if (--o->unkC == 0 || o->unkB34 == 2) {
            o->unkB34 = 0;
            o->act[2] = 6;
            if (o->unkC == 0) {
                func_0064E360(o, 2, o->unkC7A);
            }
            func_0064C620(o, 1);
        }
        break;
    case 5:
        o->unk31[1] = 0;
        if (func_001AF4D0() == 1 && o->isNpc != 0) {
            if (o->unkE != 0) {
                o->unkE--;
                break;
            }
            o->act[2]++;
            if ((s8)func_008340C0(o, o->unk1090, o->unk1094, o->unk1095) == 0) {
                func_0064E360(o, 2, o->unk1090);
            }
            break;
        }
        if (o->kind != D_0048BF60.unk1D) {
            break;
        }
        if (o->unkE != 0) {
            o->unkE--;
        }
        if (o->unkE == 0) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        own = (u8)D_003967D0[o->unkC7A].owner;
        if (own != 0 && D_00476DD0[own - 1].unk54F != 0x15) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        if (func_005C3C70(o, 0) != 0) {
            o->act[2]++;
            func_0064C620(o, 1);
        }
        break;
    case 6:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, D_006E77E0[o->act[3]], D_006E76F0[o->unkB99][cond][o->act[3]], 10.0f);
        o->unk31[1] = 0;
        if ((s8)func_0055C030(o, o->unkBA8) <= 0) {
            break;
        }
        /* fall through */
    case 7:
        PICKUP_DONE(o);
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* as func_0061AC60 */
/* The same check as func_0061AC60 (another action's). */
s32 func_00619840(DrawObjFull *o) {
    s32 r = 0;

    if (o->type == 0) {
        if (func_0061D9A0(o) != 0) {
            return 1;
        }
        r = 0;
    }
    return r;
}
#endif

void *func_00543800(void *owner, void *fn);
s32 func_005436F0(void *t);

/* The task that hides the item being taken in hand (func_00641190) for timer frames. */
typedef struct {
    s8 active;          /* 0x00 */
    u8 unk1[7];
    u8 state;           /* 0x08: 0xFF ends it */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
} HandTask;

/* Each frame: the item in the owner's hand stays hidden (unk1 0) until the time's up or it's no
   longer taking it (motion 0x17), then shows again and the task ends. */
void func_005A9680(HandTask *t) {
    DrawObjFull *o = t->owner;
    ItemObj *g;

    if (--t->timer < 0) {
        t->state = 0xFF;
    }
    if (o->unk54F != 0x17) {
        t->state = 0xFF;
    }
    if (o->unkC7C == 0) {
        t->state = 0xFF;
    }
    g = D_003967D0[o->unkC7C].obj;
    if (g == NULL) {
        t->state = 0xFF;
    }
    if (t->state == 0xFF) {
        if (g != NULL) {
            g->unk1 = 1;
        }
        func_005436F0(t);
    } else if (g != NULL) {
        g->unk1 = 0;
    }
}
void *func_005813A0(u8 slot);
s16 func_005C1240(void *o);
void func_00581560(u8 slot);

/* Action 1/0x2F: taking item unkC7F in hand (func_00637510): (0) the motion, the item into the
   hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then
   standing (or action 0x40 if asked). */
void func_00641190(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft (172 vs 182) */
#ifndef VERSION_F2
void func_00641190(DrawObjFull *o) {
    s16 *e;
    s32 n;

    o->unk54A |= 0xC;
    if (func_00635970(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x17;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_005A4490(o, 0x2055, 0.0f, 10.0f);
        if (func_001AF510() == 1 && o->kind != D_0048BF60.unk1D) {
            break;
        }
        if (o->unkC7F == 0) {
            break;
        }
        if (o->unkC7C != 0) {
            if (o->unkC7C == o->unkC7F) {
                func_00581560(o->unkC7C);
                o->unkC7C = 0;
                o->unkCA8 = 0;
                break;
            }
            func_00581560(o->unkC7C);
        }
        o->unkC7C = o->unkC7F;
        if (o->type == 0) {
            n = o->kind + 1;
        } else {
            n = o->unkBB4 + 5;
        }
        D_003967D0[o->unkC7C].owner = n;
        func_005813A0(o->unkC7C);
        o->unkCA8 = func_005C1240(o);
        e = func_00543800(o, func_005A9680);
        if (e != NULL) {
            if (D_00306590.unkC != 0) {
                n = o->unkB9B == 2 ? 0x22 : 0x1A;
                e[6] = n / 2;
            } else {
                e[6] = o->unkB9B == 2 ? 0x22 : 0x1A;
            }
        }
        break;
    case 1:
        func_0055C030(o, o->unkBA8);
        if (*(f32 *)&o->unk204[0] < *(f32 *)&o->unk204[4]) {
            break;
        }
        func_005A4490(o, 0x2051, 0.0f, 20.0f);
        if (o->act[3] == 0x40) {
            o->act[0] = 1;
            o->act[1] = 0x40;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00641190(DrawObjFull *o) {
    s16 var_a1;
    s32 var_a0;
    s32 var_v1;
    u8 temp_a0;
    u8 temp_v1_2;

    u8 *temp_v0;

    o->unk54A |= 0xC;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x17;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_005A4490(o, 0x2055, 0.0f, 10.0f);
        if (((func_001AF510() != 1) || (o->kind == D_0048BF60.unk1D)) && (temp_v1_2 = o->unkC7F, (temp_v1_2 != 0))) {
            temp_a0 = o->unkC7C;
            if (temp_a0 != 0) {
                if (temp_a0 != temp_v1_2) {
                    func_00581560(temp_a0);
                    goto block_11;
                }
                func_00581560(temp_a0);
                o->unkC7C = 0;
                o->unkCA8 = 0;
                return;
            }
block_11:
            o->unkC7C = o->unkC7F;
            if (o->type == 0) {
                var_a1 = o->kind + 1;
            } else {
                var_a1 = o->unkBB4 + 5;
            }
            FIELD(D_003967F8[o->unkC7C], s16, 0) = var_a1;
            func_005813A0(o->unkC7C);
            o->unkCA8 = func_005C1240(o);
            temp_v0 = func_00543800(o, func_005A9680);
            if (temp_v0 != NULL) {
                if (D_00306590.unkC != 0) {
                    var_a0 = (o->unkB9B == 2) ? 0x22 : 0x1A;
                    var_v1 = var_a0 >> 1;
                    if (var_a0 < 0) {
                        var_v1 = (s32)(var_a0 + 1) >> 1;
                    }
                } else {
                    var_v1 = 0x1A;
                    if (o->unkB9B == 2) {
                        var_v1 = 0x22;
                    }
                }
                FIELD(temp_v0, s16, 0xC) = (s16)var_v1;
                return;
            }
        } else {
        }
        break;
    case 1:
        func_0055C030((DrawObjFull *)o, o->unkBA8);
        if (!(FIELD(o, f32, 0x204) < FIELD(o, f32, 0x208))) {
            func_005A4490(o, 0x2051, 0.0f, 20.0f);
            switch (o->act[3]) {
            case 0x3E:
                o->act[0] = 1;
                o->act[1] = 0x3E;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            case 0x40:
                o->act[0] = 1;
                o->act[1] = 0x40;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                return;
            default:
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                break;
            }
        }
        break;
    }
}
#endif
#endif

/* In motion 0x200B from frame 6 on: the action checks (cf. func_0061A1F0). */
#ifndef VERSION_F2
s32 func_0061AA50(DrawObjFull *o) {
    if (o->unk520 != 0x200B) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061E3E0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061E3F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061AA50(DrawObjFull *o) {
    if (o->unk520 != 0x200B) {
        
                return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    return 0;
}
#endif

DrawObjFull *func_0061F060(DrawObjFull *o);
void func_0061EF30(DrawObjFull *o, DrawObjFull *p);
void func_00540080(s32 n);
s32 func_0067D590(u8 thing, DrawObjFull *o);

/* The action button's requests (unkC78, unkC74) when o may act: a reaction pending, online
   func_0061F060's, func_0061D7A0's (3), a pick-up (1: action 1/0x16) or 3, then the things to
   open or push (unkC75 1: action 0x36, 2: 0x37, told to the server). 1 if one was taken. */
#ifdef NON_MATCHING   /* branch layout (a b the original keeps after the 0x1A test, the request switches) */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0061DB40(DrawObjFull *o) {
    s32 a;
    u8 k;

    if (o->unkBA0 & GAME(0x3E8, 0x5E8)) {
        return 0;
    }
    if (o->unk544 == 0) {
        return 0;
    }
    k = 0;
    if (o->unk54F != 0x1A) {
        k = 1;
    }
    func_00631760(o, k, 0);
    if (o->unkBA0 & GAME(0x4000, 0x1000000)) {
        func_00631760(o, 2, 0);
    }
    if (o->unkAD4 != 0) {
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (o->type == 0 && func_001AF540(o) == 1 && (a = (s32)func_0061F060(o)) != 0) {
        func_0061EF30(o, (DrawObjFull *)a);
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (func_0061D7A0(o, 0) != 0) {
        o->unkC78 = 0;
        o->unkC74 = 0;
        func_0064C620(o, 3);
        return 1;
    }
    if (o->type == 0 && !(o->unkBA0 & GAME(0x80, 0x20)) && o->isNpc == 0) {
        switch (o->unkC78) {
        case 1:
            o->unkC78 = 0;
            o->unkC74 = 0;
            if (o->act[1] == 0x1A) {
                o->act[2] = 0x1E;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x16;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            func_0064C620(o, 4);
            return 1;
        case 3:
            o->unkC78 = 0;
            o->unkC74 = 0;
            func_00540080(0xD);
            return 1;
        }
    } else {
        o->unkC78 = 0;
    }
    if (o->unkC74 != 1) {
        return 0;
    }
    o->unkC74 = 0;
    if (o->unkBA0 & GAME(0x88, 0x28)) {
        return 0;
    }
    switch (o->unkC75) {
    case 1:
        if (func_001AF510() == 0 && (s8)func_0067D590(o->unkCB0, o) == 0) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x36;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->act[3] = o->unkC76;
        func_0064E360(o, 5, o->unkCB0);
        func_0064C620(o, 1);
        break;
    case 2:
        if (func_001AF510() == 0 && (s8)func_0067D6C0(o) == 0) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x37;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->act[3] = o->unkAC8 >> 8;
        func_0064E360(o, 6, o->unkCB0);
        func_0064C620(o, 1);
        break;
    }
    return 1;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061DB40(DrawObjFull *o) {
    DrawObjFull *temp_v0;

    s32 var_v0;

    if (o->unkBA0 & 0x5E0) {
        return 0;
    }
    func_00631760(o, ((o->unk54F != 0x1A) ? 1 : 0), 0);
    if (o->unkBA0 & 0x01000000) {
        func_00631760(o, 2, 0);
    }
    if (o->unkAD4 != 0) {
        o->unkAB8 = 0;
        o->unkC78 = 0;
        o->unkC74 = 0;
        return 1;
    }
    if (o->type == 0) {
        if (func_001AF540(o) == 1) {
            temp_v0 = func_0061F060(o);
            if (temp_v0 != NULL) {
                func_0061EF30(o, temp_v0);
                o->unkAB8 = 0;
                o->unkC78 = 0;
                o->unkC74 = 0;
                return 1;
            }
        }
        goto block_13;
    }
block_13:
    if (func_0061D7A0(o, 0) != 0) {
        o->unkC78 = 0;
        o->unkC74 = 0;
        func_0064C620(o, 3);
        var_v0 = 1;
        
        return var_v0;
    }
    if (o->type == 0) {
        if (!(o->unkBA0 & 0x20) && (o->isNpc == 0)) {
            switch (o->unkC78) {
            case 1:
                o->unkC78 = 0;
                o->unkC74 = 0;
                if (o->act[1] == 0x1A) {
                    o->act[2] = 0x1E;
                } else {
                    o->act[0] = 1;
                    o->act[1] = 0x16;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
                func_0064C620(o, 4);
                var_v0 = 1;
                
                return var_v0;
            case 3:
                o->unkC78 = 0;
                o->unkC74 = 0;
                func_00540080(0xD);
                var_v0 = 1;
                
                return var_v0;
            }
        } else {
            goto block_27;
        }
    } else {
block_27:
        o->unkC78 = 0;
        var_v0 = 0;
        if (o->unkC74 == 1) {
            o->unkC74 = 0;
            if (o->unkBA0 & 0x28) {
                return 0;
            }
            switch (o->unkC75) {
            case 1:
                if (func_001AF510() == 0) {
                    if ((s8)func_0067D590(o->unkCB0, o) != 0) {
                        goto block_37;
                    }
                } else {
block_37:
                    o->act[0] = 1;
                    o->act[1] = 0x36;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    o->act[3] = o->unkC76;
                    func_0064E360(o, 5, o->unkCB0);
                    func_0064C620(o, 1);
                }
                break;
            case 2:
                if (func_001AF510() == 0) {
                    if ((s8)func_0067D6C0(o) != 0) {
                        goto block_41;
                    }
                } else {
block_41:
                    o->act[0] = 1;
                    o->act[1] = 0x37;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    o->act[3] = (u8)((s32)o->unkAC8 >> 8);
                    func_0064E360(o, 6, o->unkCB0);
                    func_0064C620(o, 1);
                }
                break;
            }
            var_v0 = 1;

            return var_v0;
        }
        return var_v0;
    }
}
#endif
#endif

typedef struct {
    s16 motion;         /* 0x0 */
    s16 unk2;
    f32 frame[2];       /* 0x4: when it's through (own, shared motions) */
    f32 open;           /* 0xC: the frame the door opens */
} DoorMot;              /* (D_006E78F0, by unkAB9) */

extern DoorMot D_006E78F0[];
s32 func_0063C1B0(DrawObjFull *o, u8 how);
void func_001AF240(u8 player);
void func_00540260(DrawObjFull *o, u8 model);
void func_00637B90(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_00633D00(DrawObjFull *o, s32 a, s32 b);

/* Adds the motion's root moves into unkC40 and moves the model's bones by them (unscaled). */
#define DOOR_ROOT(o) \
    do { \
        f32 d[3]; \
        f32 *r; \
        (o)->unkC40[0] += *(f32 *)&(o)->unk4E4[0]; \
        (o)->unkC40[1] += *(f32 *)&(o)->unk4E4[1]; \
        (o)->unkC40[2] += *(f32 *)&(o)->unk4E4[2]; \
        d[0] = (o)->unkC40[0] * (1.0f / (o)->unkB4[1]); \
        d[1] = (o)->unkC40[1] * (1.0f / (o)->unkB4[1]); \
        d[2] = (o)->unkC40[2] * (1.0f / (o)->unkB4[1]); \
        r = (f32 *)(o)->model->unk828; \
        r[0x11C / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x120 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x124 / 4] += d[2]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x70 / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x74 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x78 / 4] += d[2]; \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

/* Going through a door (func_00591160 set it up): (0) stands where it should,
   (1-3) func_0063C1B0 until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (func_00540260) and the motion's done (then it's moved by the
   root moves, func_00633D00), (7) the room change (online the partner waits, func_006373F0),
   then standing. */
void func_0063CAD0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft (358 vs 376) */
#ifdef PLATFORM_PC   /* in a hurry it takes several steps in one */
static void through_door(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_0063CAD0(DrawObjFull *o) {
    s32 n = o->unkABA != 0 ? pc_door_steps(func_001AF540(o) == 1, o->ctrl.cur & 0x10, o->ctrl.pressed & 0x20, 0) : 1;
    do {
        through_door(o);
    } while (--n > 0 && o->act[0] == 1 && o->act[1] == 0x17);
}
#endif
static void through_door(DrawObjFull *o) {
#else
void func_0063CAD0(DrawObjFull *o) {
#endif
    f32 m[16];
    f32 v[4];

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        func_0063C1B0(o, 1);
        return;
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 4;
            o->unk54F = 10;
        }
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 10;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        if (o->unk520 == 0x201C || o->unk520 == 0x201B) {
            func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, -10.0f);
        } else {
            func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, 2.0f);
        }
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        break;
    case 5:
        o->act[2]++;
        o->unkC40[0] = 0;
        o->unkC40[1] = 0;
        o->unkC40[2] = 0;
        DOOR_ROOT(o);
        break;
    case 6:
        if (func_00543460(o, 0, D_006E78F0[o->unkAB9].frame[o->unkB99], o->unkBA8) != 0) {
            func_00540260(o, o->unkABB);
        }
        if (o->type == 0 && func_00543460(o, 0, D_006E78F0[o->unkAB9].open, o->unkBA8) != 0) {
            func_00637B90(o);
        }
        if ((s8)func_0055C030(o, o->unkBA8) > 0) {
            func_0018F7C0(m);
            func_00340310(0, o->unk92, 0, (Mat44 *)m);
            func_001913A0(v, o->unkC40, m);
            o->unk38[0] += v[0];
            o->unk38[1] += v[1];
            o->unk38[2] += v[2];
            o->act[2]++;
            func_00633D00(o, 0xFF, D_00306590.unkC != 0 ? 15 : 30);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        DOOR_ROOT(o);
        break;
    case 7:
        if (func_001AF4D0() == 1 && o->type == 0) {
            if (o->unkCF0 == 0) {
                func_006373F0(o);
            }
            break;
        }
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    }
}
#endif

typedef struct {
    s16 v[4];
} CmMotRef;
typedef struct {
    u8 unk0[8];
    s16 frame1;         /* 0x8 */
    s16 frame0;         /* 0xA */
} CmMotInfo;

s32 func_0063BCB0(DrawObjFull *o);
s16 func_001918C0(f32 rad);
CmMotRef *func_005A3E60(DrawObjFull *o, u16 motion);
void func_005A3D10(DrawObjFull *o, CmMotInfo *info, CmMotRef *m);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_005A4D20(DrawObjFull *o, u16 a, u16 b, f32 c);
s8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w);
void func_00543410(DrawObjFull *o, f32 speed);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void func_0055CB30(DrawObjFull *o, s32 a, f32 w, f32 inv);
s32 func_0055BE60(DrawObjFull *o, u16 layer, f32 speed);

#ifdef NON_MATCHING   /* first draft */
/* Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking,
   1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else
   turning towards it (0xF0) and walking there (0xF1); 1 once it's there (0xF3). */
#ifdef NON_MATCHING   /* first draft */
s32 func_0063C1B0(DrawObjFull *o, u8 how) {
    f32 d[3];
    f32 a[3];
    f32 b[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 sp;
    f32 t;
    f32 n;
    s16 h;
    s32 sgn;
    s8 r;

    if (D_00306590.unkC != 0) {
        sp = 2.0f;
    } else {
        sp = 1.0f;
    }
    o->unk54A |= 0x4000;
    o->unk54A &= ~2;
    if (how == 1 || (o->unkBA0 & GAME(0x80, 0x20))) {
        return func_0063BCB0(o);
    }
    switch (o->act[2]) {
    case 0:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        FIELD(o, s16, 0xBCE) = o->unkC4C;
        FIELD(o, s16, 0x12) = 0;
        a[0] = o->unkC34[0] - o->unk38[0];
        a[2] = o->unkC34[2] - o->unk38[2];
        if (!(func_00341860(a[0] * a[0] + a[2] * a[2]) < 20.0f) && how != 2 && how != 3) {
            o->act[2] = 0xF0;
            func_005A4490(o, 0x2001, 0.0f, -20.0f);
            break;
        }
        FIELD(o, s16, 0xC4E) = func_0062DBC0(o);
        if (FIELD(o, s16, 0xC4E) == 0) {
            FIELD(o, s16, 0x12) = 0.0f;
        } else {
            FIELD(o, s16, 0x12) = func_00191A70((s16)(o->unkC4C - o->unk92) / FIELD(o, s16, 0xC4E));
        }
        sgn = 1;
        if ((s16)(o->unkC4C - o->unk92) < 0) {
            sgn = -1;
        }
        switch (how) {
        case 0:
        case 1:
            func_005A4490(o, 0x2003, 0.0f, 10.0f);
            break;
        case 2:
            func_005A4490(o, 0x2021, 0.0f, 10.0f);
            break;
        case 3:
            func_005A4490(o, 0x1011, 0.0f, 20.0f);
            break;
        }
        if (sgn == -1) {
            FIELD(o, s16, 0xC4E) = -FIELD(o, s16, 0xC4E);
        }
        func_0055C4E0(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkC40[0] = o->unkC34[0] - o->unk38[0];
        o->unkC40[1] = o->unkC34[1] - o->unk38[1];
        o->unkC40[2] = o->unkC34[2] - o->unk38[2];
        if (FIELD(o, s16, 0x12) < 7) {
            FIELD(o, s16, 0xC4E) = FIELD(o, s16, 0xC4E) * ((1.0f + FIELD(o, s16, 0x12)) / 6.0f);
            FIELD(o, s16, 0x12) = 6;
        }
        o->unkC40[0] /= FIELD(o, s16, 0x12);
        o->unkC40[1] /= FIELD(o, s16, 0x12);
        o->unkC40[2] /= FIELD(o, s16, 0x12);
        o->act[2] = 0xF2;
        break;
    case 0xF0:
        func_0055C030(o, 1.0f);
        if (FIELD(o, s8, 0x1F1) & 0x10) {
            break;
        }
        o->act[2]++;
        b[0] = func_003400C0(o->unkC4C);
        b[2] = func_00340100(o->unkC4C);
        b[1] = 0;
        d[0] = o->unkC34[0] - o->unk38[0];
        d[1] = o->unkC34[1] - o->unk38[1];
        d[2] = o->unkC34[2] - o->unk38[2];
        d[1] = 0;
        func_00191750(d);
        h = func_001918C0(func_00191B50(d[0], d[2]));
        t = func_00191A70(func_001917C0(d, b));
        func_005A4D20(o, (s16)(o->unkC4C - h) > 0 ? 0x201B : 0x201C,
                      (s16)(o->unkC4C - h) > 0 ? 0x201B : 0x201C, t);
        switch (how) {
        case 1:
            ref = *func_005A3E60(o, D_006E78F0[o->unkAB9].motion);
            func_005A3D10(o, &info, &ref);
            func_0055BB70(o, info.frame1, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
            break;
        case 0:
            break;
        }
        FIELD(o, s16, 0x12) = (FIELD(o, f32, 0x1E8) - 12.0f) / sp;
        FIELD(o, s16, 0xC4E) = (s16)(o->unkC4C - o->unk92) / FIELD(o, s16, 0x12);
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        break;
    case 0xF1:
        if (FIELD(o, s16, 0x12) != 0) {
            FIELD(o, s16, 0x12)--;
            o->unk92 += FIELD(o, s16, 0xC4E);
            a[0] = o->unkC34[0] - o->unkC40[0];
            a[1] = o->unkC34[1] - o->unkC40[1];
            a[2] = o->unkC34[2] - o->unkC40[2];
            n = (FIELD(o, f32, 0x1E8) - 12.0f) / sp;
            t = func_001A42E0((n - FIELD(o, s16, 0x12)) / n, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            t *= func_00191690(a);
            func_00191750(a);
            a[0] *= t;
            a[1] *= t;
            a[2] *= t;
            o->unk38[0] = o->unkC40[0] + a[0];
            o->unk38[1] = o->unkC40[1] + a[1];
            o->unk38[2] = o->unkC40[2] + a[2];
        }
        r = 0;
        switch (how) {
        case 0:
            r = func_005A4F70(o, o->unkBA8, FIELD(o, f32, 0x1F8));
            break;
        case 1:
            func_00543410(o, o->unkBA8);
            func_0055CE10(o, 0, o->unkBA8, 1);
            r = func_0055CE10(o, 0, o->unkBA8, 0);
            func_0055CB30(o, 0, FIELD(o, f32, 0x1F8), 1.0f - FIELD(o, f32, 0x1F8));
            func_0055BE60(o, 1, o->unkBA8);
            break;
        }
        if (r > 0) {
            o->act[2] = 0xF3;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xF2:
        if (FIELD(o, s16, 0x12)-- != 0) {
            func_0055C030(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->unk92 += FIELD(o, s16, 0xC4E);
            o->unk38[0] += o->unkC40[0];
            o->unk38[1] += o->unkC40[1];
            o->unk38[2] += o->unkC40[2];
            break;
        }
        /* fall through */
    case 0xF3:
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        return 1;
    }
    return 0;
}
#endif
#endif

void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

#ifdef NON_MATCHING   /* first draft */
/* (func_0063C1B0's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near
   enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's
   frames (0xF1); 1 once there. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0063BCB0(DrawObjFull *o) {
    f32 d[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 n;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        FIELD(o, s16, 0xC4E) = o->unk92;
        if (o->unkBA0 & GAME(0x80, 0x20)) {
            func_005A4490(o, 0x2003, 0.0f, -16.0f);
            FIELD(o, s16, 0x12) = D_00306590.unkC != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->unkAB9) {
        case 0x13:
        case 0x28:
        case 0x22:
        case 0xA:
        case 6:
        case 4:
        case 2:
            m = 0x201C;
            if (!((u16)((s16)func_00346C50(o->unk38, o->unkC34) - o->unkC4C) < 0x8001)) {
                m = 0x201B;
            }
            break;
        default:
            m = 0x201B;
            if ((u16)((s16)func_00346C50(o->unk38, o->unkC34) - o->unkC4C) < 0x8000) {
                m = 0x201C;
            }
            break;
        }
        d[0] = o->unkC34[0] - o->unk38[0];
        d[1] = o->unkC34[1] - o->unk38[1];
        d[2] = o->unkC34[2] - o->unk38[2];
        if (func_00191A70(func_00191690(d)) <= 40.0f) {
            func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, -16.0f);
            FIELD(o, s16, 0x12) = D_00306590.unkC != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        func_005A4490(o, m, 0.0f, 2.0f);
        w = *(u32 *)&D_006E78F0[o->unkAB9];
        if (w & 0xF000) {
            ref = *func_005A3E60(o, w & 0xFFFF);
            func_005A3D10(o, &info, &ref);
            func_0055BB70(o, info.frame1, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
        } else if (w & 0xFFF) {
            func_0055BB70(o, w & 0xFFF, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
            FIELD(o, s32, 0x388) = 0;
        }
        if (D_00306590.unkC != 0) {
            FIELD(o, s16, 0x12) = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            FIELD(o, s16, 0x12) = FIELD(o, f32, 0x1E8);
        }
        o->act[2] = 0xF1;
        break;
    case 0xF0:
    case 0xF1:
        if (FIELD(o, s16, 0x12) != 0) {
            if (o->act[2] == 0xF1) {
                if (D_00306590.unkC != 0) {
                    n = FIELD(o, f32, 0x1E8) / 2.0f;
                } else {
                    n = FIELD(o, f32, 0x1E8);
                }
            } else {
                n = D_00306590.unkC != 0 ? 8 : 16;
            }
            FIELD(o, s16, 0x12)--;
            func_00634420(o->unk38, o->unkC40, o->unkC34, n - FIELD(o, s16, 0x12), n);
            func_00634580(&o->unk92, &FIELD(o, s16, 0xC4E), &o->unkC4C, n - FIELD(o, s16, 0x12), n);
            if (FIELD(o, s16, 0x12) == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
                return 1;
            }
        }
        func_0055C030(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
    return 0;
}
#endif
#endif

/* Never. */
s32 func_00619830(DrawObjFull *o) {
    return 0;
}

/* An object slot (D_00395720) as the pick-up action sees it. */
typedef struct {
    s8 used;            /* 0x00 */
    u8 unk1[7];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x24 - 0x14];
    s32 flags;          /* 0x24: 1 can be taken */
    s32 unk28;          /* 0x28 */
    u8 unk2C[GAME(0x3C, 0x40) - 0x2C];
} TakeSlot;

extern TakeSlot D_00395720[];
extern s16 D_006DC360[];        /* the motions for it */
extern s16 D_006DC368[];        /* (func_005FD210's) */
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *list);

/* A player picking up the object in slot unkCB0: faces it squarely (a quarter turn), runs the
   motions; back to action 1 / 0 when func_00635970 says so or the object is gone. */
void func_005FD010(DrawObjFull *o) {
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (D_00395720[o->unkCB0].used == 0 || !(D_00395720[o->unkCB0].flags & 1) ||
        D_00395720[o->unkCB0].unk28 == 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC360);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

s32 func_0067EC40(u8 slot);
s32 func_00601980(DrawObjFull *o);
s32 func_0067EBF0(u8 slot);
s32 func_0067E360(u8 slot, DrawObjFull *o);

/* Back to action 1 / 0 (standing), motion 0x2050. */
#define TAKE_STOP(o) \
    do { \
        (o)->unk54F = 0; \
        (o)->unk548 &= ~1; \
        (o)->act[0] = 1; \
        (o)->act[1] = 0; \
        (o)->act[2] = 1; \
        (o)->act[3] = 0; \
        func_00635920(o); \
        func_005A4490(o, 0x2050, 0.0f, 10.0f); \
        func_0055C4E0(o); \
    } while (0)

/* (online) A player waiting to pick up object slot unkCB0: the server's answer (unkB34, for
   the current request) 1 takes it when its count fits (action 1 / 0xAF), 2 asks func_0067E360;
   no answer within unkC frames, or no slot, goes back to standing. 1 when the action ended. */
s32 func_005F6FA0(DrawObjFull *o) {
    s32 n;

    if (o->unkCB0 == 0) {
        TAKE_STOP(o);
        return 1;
    }
    if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
        o->unkB34 = 0;
    }
    switch (o->unkB34) {
    case 1:
        o->unkB34 = 0;
        n = (s8)func_0067EC40(o->unkCB0);
        if (n < (u8)func_00601980(o) + 1) {
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        }
        n = (s8)func_0067EBF0(o->unkCB0);
        if ((u8)func_00601980(o) + 1 < n) {
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0xAF;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 2:
        o->unkB34 = 0;
        switch ((s8)func_0067E360(o->unkCB0, o)) {
        case 0:
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        case 1:
            o->act[0] = 1;
            o->act[1] = 0xAF;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 2:
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        case 3:
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        case 4:
            o->unkBBD = 0;
            TAKE_STOP(o);
            return 1;
        }
        break;
    default:
        if (o->unkC != 0) {
            o->unkC--;
            break;
        }
        o->unkBBD = 0;
        TAKE_STOP(o);
        return 1;
    }
    return 0;
}

/* Like func_005FD010 (picking up the object in slot unkCB0) with motions D_006DC368 and one
   more step; the status flag 0x04000000 cleared when it ends early. */
void func_005FD210(DrawObjFull *o) {
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (D_00395720[o->unkCB0].used == 0 || !(D_00395720[o->unkCB0].flags & 1) ||
        D_00395720[o->unkCB0].unk28 == 0) {
        o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC368);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        func_0055C030(o, 1.0f);
        break;
    }
}

extern u32 D_0023BE14;          /* players */

/* (online) A player starting to move object slot unkCB0 with others: when another player
   already holds it (0x04000000), follows that one's action (1 / 0xB2), waits (1 / 0xB1) or, at
   a side it can't take, gives up; at step 3, asks func_0067E360: 0 takes hold (1 / 0xB2), 1 lets
   go (1 / 0xB0), else waits. 1 when the action changed. */
s32 func_005F73F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* the other player's action is read again after the store to act[0] in the original */
s32 func_005F73F0(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;

    if (o->unkCB0 == 0) {
        TAKE_STOP(o);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind == i) {
            continue;
        }
        p = &D_00476DD0[i];
        if (!(p->unkBA0 & GAME(0x04000000, 0x20000000)) || o->unkCB0 != p->unkCB0) {
            continue;
        }
        switch ((s8)func_0067E360(o->unkCB0, o)) {
        case 0:
            break;
        case 1:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 2:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 3:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 4:
            break;
        }
        switch (D_00476DD0[i].act[1]) {
        case 0xB2:
            o->act[0] = 1;
            o->act[1] = D_00476DD0[i].act[1];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (D_00476DD0[i].unk54F != 8) {
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    if (o->act[2] == 3) {
        switch ((s8)func_0067E360(o->unkCB0, o)) {
        case 0:
            o->unkBA0 |= GAME(0x04000000, 0x20000000);
            o->act[0] = 1;
            o->act[1] = 0xB2;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 1:
            o->act[0] = 1;
            o->act[1] = 0xB0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 2:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 3:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        case 4:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    return 0;
}
#endif

s32 func_0067EC90(u8 slot);
void func_001B7060(f32 *pos, s32 se, u8 flag);
extern s16 D_006DC370[];        /* (func_005FD460's) */

/* Like func_005FD210 for another kind of object: a sound (0x1C) at the object when it starts,
   func_0064E360 (4, the slot), motions D_006DC370; standing again after its last step. */
void func_005FD460(DrawObjFull *o) {
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (D_00395720[o->unkCB0].used == 0 || !(D_00395720[o->unkCB0].flags & 1) ||
        D_00395720[o->unkCB0].unk28 == 0) {
        o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        func_001B7060(D_00395720[o->unkCB0].pos, 0x1C, func_0067EC90(o->unkCB0));
    case 1:
        o->act[2]++;
        func_0064E360(o, 4, o->unkCB0);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC370);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    }
}

/* (an action check with nothing to do) */
s32 func_005F7770(DrawObjFull *o) {
    return 0;
}

/* Kind 9-11 of action 1: walking backwards (10 / 11 turning one way or the other as well). */
void func_0063ACD0(DrawObjFull *o);
#ifdef NON_MATCHING   /* the original leaves nops in five branch delay slots */
#ifndef VERSION_F2
void func_0063ACD0(DrawObjFull *o) {
    f32 tmp[4];
    u8 r;

    o->unkBA4 |= 0x100;
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[1]) {
    case 9:
    case 10:
    case 11:
        o->unkBA4 |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 9:
        break;
    case 10:
        o->unk92 += func_0062DBC0(o);
        break;
    case 11:
        o->unk92 -= func_0062DBC0(o);
        break;
    }
    r = func_00635160(o, tmp);
    func_0063A240(o, 1);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        if (o->unk520 != 0x2004) {
            func_005A4490(o, 0x2004, 0.0f, 10.0f);
        }
        o->unk54F = 2;
        o->unkD10[0] = 1;
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 2;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 9:
        case 10:
        case 11:
            func_00635950(o);
            break;
        }
        o->unkBA8 = 1.0f;
        if (r != 1 && o->unk520 != 0x2009 && o->unk520 != 0x2004) {
            func_005A4490(o, 0x2004, 0.0f, 10.0f);
        }
        o->unkBA8 *= o->unkBC0;
        func_0055C4E0(o);
    case 2:
        func_0063A4D0(o);
        func_0055C030(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0063ACD0(DrawObjFull *o) {
    u8 frame[0x40];

    s32 temp_s0;

    o->unkBA4 |= 0x100;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[1] == 0xB || o->act[1] == 0xA || o->act[1] == 9) {
        o->unkBA4 |= 0x100;
    }
    switch (o->act[1]) {
    case 9:
        break;
    case 0xA:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    case 0xB:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    }
    temp_s0 = func_00635160(o, (f32 *)(frame + 0x30)) & 0xFF;
    func_0063A240(o, 1);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        if (o->unk520 != 0x2004) {
            func_005A4490(o, 0x2004, 0.0f, 10.0f);
        }
        o->unk54F = 2;
        o->unkD10[0] = 1;
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 2;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 9:
        case 0xB:
        case 0xA:
            func_00635950(o);
            break;
        }
        if ((temp_s0 & 0xFF) != 1) {
            if (o->unk520 != 0x2004) {
                func_005A4490(o, 0x2004, 0.0f, 10.0f);
            }
        }
        func_0055C4E0((DrawObjFull *)o);
    case 2:
        o->unkBA8 = 1.0f;
        o->unkBA8 = 1.0f * o->unkBC0;
        func_0063A4D0(o);
        func_0055C030((DrawObjFull *)o, o->unkBA8);
        break;
    default:
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif
#endif

s32 func_0061EC50(DrawObjFull *o);

/* Another chain of the action checks (cf. func_0061A3A0). */
s32 func_0061A550(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o)) {
        return 1;
    }
    if (func_0061DF00(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0)) {
        return 1;
    }
    if (o->type == 0 && func_0061EC50(o)) {
        return 1;
    }
    return 0;
}

/* Turning from the controls (cf. func_0061EA40) once func_005A5130 allows it, unless 0x2 is
   held: 0x8 / 0x4 start action 1's step from the floor's step set, else the sub-step to 0xFF. */
#ifdef NON_MATCHING   /* the floor switch's delay slots (as func_0061EA40); the first test's branch */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_0061EC50(DrawObjFull *o) {
    u8 k;

    if (o->ctrl.cur & 2) {
        return 0;
    }
    if (!func_005A5130(o)) {
        return 0;
    }
    switch (o->unk54F) {
    default:
        k = 0;
        break;
    case 3:
    case 1:
    case 2:
    case 4:
        k = 0;
        break;
    case 0x2E:
    case 0x2F:
        k = 2;
        break;
    case 0x22:
    case 0x24:
    case 0x23:
        k = 1;
        break;
    }
    if (o->ctrl.cur & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[k].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[k].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    o->act[2] = 0xFF;
    return 1;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061EC50(DrawObjFull *o) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = 0;
    if (!(o->ctrl.cur & 2)) {
        switch (o->unk54F) {
        default:
            var_v1 = 0;
            break;
        case 2:
        case 1:
        case 3:
            var_v1 = 0;
            break;
        case 0x2E:
        case 0x2F:
            var_v1 = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            var_v1 = 1;
            break;
        }
        if (o->ctrl.cur & 8) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD932 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            o->act[0] = 1;
            o->act[1] = (u8)FIELD((D_006DD934 + ((var_v1 & 0xFF) * 0x18)), u16, 0);
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        var_v0 = 1;
        o->act[2] = 0xFF;

        return var_v0;
    }
    return var_v0;
}
#endif
#endif


/* The target for the weapon in hand: func_0062D3B0 within its range (100 a unit). */
#ifndef VERSION_F2
s32 func_0062D6A0(DrawObjFull *o) {
    return (s32)func_0062D3B0(o, 100.0f * (f32)(u32)D_006E5940[(u16)o->unkCA8].unkA);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_003967D6[][0x1E];
extern u8 F2_D_00726F9A[];
DrawObjFull *func_00634F10(DrawObjFull *o, s32 test, f32 range);

s32 func_0062D6A0(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    f32 var_f1;
    f32 var_f1_2;
    s32 var_a0;
    s32 temp_a2;
    s32 temp_v1;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_v1;

    temp_a2 = o->unkCA8;
    if (temp_a2 != 0) {
        temp_v1 = *D_003967D6[o->unkC7C];
        var_a0 = temp_a2 & 0xFFFF;
        if (temp_v1 != 0x135) {
            if ((temp_v1 != 0x12) && (temp_v1 != 0x11) && (temp_v1 != 0x10) && (temp_v1 != 0xF)) {
                goto block_14;
            }
            var_a0 = temp_a2 & 0xFFFF;
            goto block_8;
        }
block_8:
        temp_v0_2 = FIELD((F2_D_00726F9A + (var_a0 * 0x44)), u8, 0);
        if ((s32) temp_v0_2 >= 0) {
            var_f1_2 = (f32) temp_v0_2;
        } else {
            var_f1_2 = 2.0f * (f32) ((temp_v0_2 >> 1) | (temp_v0_2 & 1));
        }
        temp_v0 = func_00634F10(o, 5, 100.0f * var_f1_2);
        var_v1 = 0xFF;
        if (temp_v0 != NULL) {
            var_v1 = temp_v0->kind | 0x80;
        }
        o->unkCDC = var_v1;
        return (s32) temp_v0;
    }
block_14:
    temp_v0_3 = FIELD((F2_D_00726F9A + ((temp_a2 & 0xFFFF) * 0x44)), u8, 0);
    if ((s32) temp_v0_3 >= 0) {
        var_f1 = (f32) temp_v0_3;
    } else {
        var_f1 = 2.0f * (f32) ((temp_v0_3 >> 1) | (temp_v0_3 & 1));
    }
    return (s32)func_0062D3B0(o, 100.0f * var_f1);
}
#endif

extern void (*D_006DF100[])(DrawObjFull *o);
#ifdef PLATFORM_PC
void pc_walk_aiming(DrawObjFull *o, f32 frame, f32 share, f32 side, f32 ahead, f32 turn);     /* (objmot.c) */
#endif

/* An action's kinds (flag 0x100 set): act[1]'s function. */
#ifndef VERSION_F2
void func_00646570(DrawObjFull *o) {
    o->unkBA4 |= 0x100;
#ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person() && (o->act[1] <= 6 || o->act[1] == 9 || o->act[1] == 0xC)) {
        s16 pitch;

        pc_third_aim(&o->unk92, &pitch);
        o->unkBC8 = pitch - o->unkCD4;
    }
#endif
    D_006DF100[o->act[1]](o);
#ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {
        f32 frame;
        f32 share;
        f32 side;
        f32 ahead;
        f32 turn;
        s32 can = o->act[0] == 2 && (o->act[1] <= 2 || o->act[1] == 9 || o->act[1] == 0xC) && !(o->unkBA0 & GAME(0x1F0, 0x1E8));

        if (pc_third_walk(can ? o->ctrl.rmag : 0, o->ctrl.rangle, o->unkB9B >= 2, &frame, &share, &side, &ahead, &turn) && can) {
            pc_walk_aiming(o, frame, share, side, ahead, turn);
        }
    }
#endif
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_0071FFB0[];

void func_00646570(DrawObjFull *o) {
    s32 temp_a1;

    temp_a1 = o->unkBA0;
    o->unkBA0 = temp_a1 & ~0x400;
    o->unkBA4 |= 0x100;
 #ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person() && (o->act[1] <= 6 || o->act[1] == 9 || o->act[1] == 0xC)) {
        s16 pitch;

        pc_third_aim(&o->unk92, &pitch);
        o->unkBC8 = pitch - o->unkCD4;
    }
 #endif
    ((s16 (*)(DrawObjFull *, s32)) F2_D_0071FFB0[o->act[1]])(o, temp_a1);
 #ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {
        f32 frame;
        f32 share;
        f32 side;
        f32 ahead;
        f32 turn;
        s32 can = o->act[0] == 2 && (o->act[1] <= 2 || o->act[1] == 9 || o->act[1] == 0xC) && !(o->unkBA0 & GAME(0x1F0, 0x1E8));

        if (pc_third_walk(can ? o->ctrl.rmag : 0, o->ctrl.rangle, o->unkB9B >= 2, &frame, &share, &side, &ahead, &turn) && can) {
            pc_walk_aiming(o, frame, share, side, ahead, turn);
        }
    }
 #endif
}
#endif

extern EnemySet D_0071A030[];
extern s16 D_006F17B0[][0x10];  /* by how a weapon is held: the aiming motions ([0] raise, [2] lower) */
extern void *D_006F16F0[][2];   /* by unkB9B, by unkB99 */
extern void *D_003967EC[][15];  /* by item slot */
void func_00346DE0(void *from, void *to, s16 *ang);
void func_0055D070(void *a, void *b, f32 frame);

/* Readying the weapon (action 2 / 0): turns to the target picked for it (over 10 frames, 5 at 30
   fps; NPCs by their way of moving), raises it, and back to standing (2 / 1) once the motion
   leaves its flag 0x10. Two-handed weapons (0xC) move with it. */
void func_006465A0(DrawObjFull *o) {
    u16 ang[4];
    u16 h;

    o->unkCA8 = func_005C1240(o);
    h = D_006E5940[(u16)o->unkCA8].hold;
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 10;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBC8 = 0;
    case 10:
        o->unk54F = 0x80;
        o->act[2]++;
        switch (o->type) {
        case 0:
            if (o->unkCDC != 0xFF) {
                func_00346DE0(o, &D_003FFCA0[D_0071A030[o->unkCDC].obj], (s16 *)ang);
                o->unkC = D_00306590.unkC ? 5 : 10;
                o->unkC4E = (s16)(ang[1] - (u16)o->unk92) / o->unkC;
            } else {
                o->unkC4E = 0;
                o->unkC = 0;
            }
            break;
        case 1:
            switch (FIELD(o, u8, 0xFB7)) {
            case 12:
                if (o->unkCDC != 0xFF) {
                    func_00346DE0(o, &D_003FFCA0[D_0071A030[o->unkCDC].obj], (s16 *)ang);
                    o->unkC = D_00306590.unkC ? 5 : 10;
                    o->unkC4E = (s16)(ang[1] - (u16)o->unk92) / o->unkC;
                } else {
                    o->unkC4E = 0;
                    o->unkC = 0;
                }
                break;
            case 14:
                func_00346CD0((s16 *)ang, o->unk38, (f32 *)((u8 *)o + 0xFDC));
                o->unkC = D_00306590.unkC ? 5 : 10;
                o->unkC4E = (s16)(ang[1] - (u16)o->unk92) / o->unkC;
                break;
            }
            break;
        }
        o->unkBA8 = 1.0f;
        func_005A4490(o, D_006F17B0[h][0], 0.0f, 10.0f);
        if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
            func_0055D070(D_003967EC[o->unkC7C][0], D_006F16F0[o->unkB9B][(u8)o->unkB99], 0.0f);
        }
        break;
    case 11:
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += o->unkC4E;
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            func_001B7310(o, 0x18);
            o->act[2]++;
        }
        if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
            func_0055D070(D_003967EC[o->unkC7C][0], D_006F16F0[o->unkB9B][(u8)o->unkB99],
                          FIELD(o, f32, 0x204));
        }
        break;
    case 12:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, D_006F17B0[D_006E5940[(u16)o->unkCA8].hold][2], 0.0f, -10.0f);
        break;
    case 13:
        func_0055C030(o, o->unkBA8);
        if (!(FIELD(o, s8, 0x211) & 0x10)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    }
}

extern void *D_006F1710[][2];   /* by unkB9B, by unkB99 */

/* Action 0x15 (its own step 0x14): the weapon's motion (by how it's held, [4]), back to standing
   (1 / 0) once it ends, or for a hold 1 weapon past the frame f (50 for conditions 0 and 1). */
#ifndef VERSION_F2
void func_006482D0(DrawObjFull *o) {
    f32 f = FIELD(o, f32, 0x1E8);
    u8 cond = o->unkB9B;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 20;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 20:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, D_006F17B0[D_006E5940[(u16)o->unkCA8].hold][4], 0.0f, 4.0f);
        if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
            func_0055D070(D_003967EC[o->unkC7C][0], D_006F1710[o->unkB9B][(u8)o->unkB99], 0.0f);
        }
        break;
    case 21:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0(o);
        }
        if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
            func_0055D070(D_003967EC[o->unkC7C][0], D_006F1710[o->unkB9B][(u8)o->unkB99],
                          FIELD(o, f32, 0x204));
        }
        switch (D_006E5940[(u16)o->unkCA8].hold) {
        case 1:
            switch (cond) {
            case 0:
            case 1:
                f = 50.0f;
                break;
            }
            if (!(o->unk1E4 < f)) {
                o->unk54F = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                func_005A4490(o, 0x2050, 0.0f, 10.0f);
                func_0055C4E0(o);
            }
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];
extern u16 D_006F17B8[][0x10];
extern u8 F2_D_00732700[];

void func_006482D0(DrawObjFull *o) {
    f32 var_f20;
    s32 temp_v1;

    u8 temp_s0;

    var_f20 = FIELD(o, f32, 0x1E8);
    temp_s0 = o->unkB9B;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 0x14;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 0x14:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, (s32)(s16) *D_006F17B8[FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0)], 0.0f, 4.0f);
        if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) == 0xC) {
            o->unk548 |= 2;
            func_0055D070(*D_003967EC[o->unkC7C], FIELD((((u8)o->unkB99 * 4) + (F2_D_00732700 + (o->unkB9B * 8))), u8 *, 0), 0.0f);
        }
        break;
    case 0x15:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2051, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
            return;
        }
        if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) == 0xC) {
            o->unk548 |= 2;
            func_0055D070(*D_003967EC[o->unkC7C], FIELD((((u8)o->unkB99 * 4) + (F2_D_00732700 + (o->unkB9B * 8))), u8 *, 0), FIELD(o, f32, 0x204));
        }
        temp_v1 = temp_s0 & 0xFF;
        if (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) != 1) {
            return;
        }
        if (temp_v1 == 1 || temp_v1 == 0) {
            var_f20 = 50.0f;
        }
        if (!(o->unk1E4 < var_f20)) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2051, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
        }
        break;
    }
}
#endif

s32 func_00554EE0(DrawObjFull *o);
s32 func_00555120(DrawObjFull *o);
s32 func_00555210(DrawObjFull *o);
s32 func_00555610(DrawObjFull *o);
s32 func_00555770(DrawObjFull *o);
s32 func_005558D0(DrawObjFull *o);
s32 func_00555950(DrawObjFull *o);
s32 func_00555A40(DrawObjFull *o);
s32 func_00555B30(DrawObjFull *o);
s32 func_00555BF0(DrawObjFull *o);
s32 func_00555C30(DrawObjFull *o);
s32 func_00555CC0(DrawObjFull *o);
s32 func_00555D50(DrawObjFull *o);
s32 func_00555D90(DrawObjFull *o);
s32 func_00555F00(DrawObjFull *o);
s32 func_005F7EC0(DrawObjFull *o);
s32 func_005F7F00(DrawObjFull *o);
s32 func_005F7FF0(DrawObjFull *o);
s32 func_005F8110(DrawObjFull *o);
s32 func_005F81F0(DrawObjFull *o);
s32 func_005F8230(DrawObjFull *o);
s32 func_005F8270(DrawObjFull *o);
s32 func_005F82E0(DrawObjFull *o);

/* An action's kinds (by act[1]): its kind's function; when func_00635970 says so, only
   0xBA4 flag 4. */
#ifndef VERSION_F2
void func_00554EF0(DrawObjFull *o) {
    if (func_00635970(o)) {
        o->unkBA4 |= 4;
        return;
    }
    switch (o->act[1]) {
    case 0:
        func_00555120(o);
        break;
    case 1:
        func_00555210(o);
        break;
    case 2:
        func_00555610(o);
        break;
    case 3:
        func_00555770(o);
        break;
    case 4:
        func_005558D0(o);
        break;
    case 5:
        func_00555950(o);
        break;
    case 6:
        func_00555A40(o);
        break;
    case 7:
        func_00555B30(o);
        break;
    case 8:
        func_00555BF0(o);
        break;
    case 9:
        func_00555C30(o);
        break;
    case 10:
        func_00554EE0(o);
        break;
    case 11:
        func_00555CC0(o);
        break;
    case 12:
        func_00555D50(o);
        break;
    case 13:
        func_00555D90(o);
        break;
    case 14:
        func_00555770(o);
        break;
    case 15:
        func_00555F00(o);
        break;
    case 16:
        func_00555F00(o);
        break;
    case 17:
        func_00555770(o);
        break;
    case 18:
        func_00554EE0(o);
        break;
    case 19:
        func_00554EE0(o);
        break;
    case 20:
        func_005F7EC0(o);
        break;
    case 21:
        func_005F7F00(o);
        break;
    case 22:
        func_005F7FF0(o);
        break;
    case 23:
        func_005F8110(o);
        break;
    case 24:
        func_005F81F0(o);
        break;
    case 25:
        func_005F8230(o);
        break;
    case 26:
        func_005F8270(o);
        break;
    case 27:
        func_005F82E0(o);
        break;
    default:
        func_00554EE0(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00556050(DrawObjFull *arg0);
s32 F2_func_005563B0(DrawObjFull *arg0);
s32 F2_func_00556610(DrawObjFull *arg0);
s32 F2_func_00556720(DrawObjFull *arg0);
s32 F2_func_00556BE0(DrawObjFull *arg0);
s32 F2_func_00605260(DrawObjFull *arg0);
void F2_func_00631CE0(DrawObjFull *arg0);

void func_00554EF0(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->unkBA4 |= 4;
        return;
    }
    if (o->unk174 == 3) {
        o->unkF4[0x21] |= 1;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[1]) {
    case 0:
        func_00555120(o);
        break;
    case 1:
        func_00555210(o);
        F2_func_00631CE0(o);
        break;
    case 2:
        func_00555610(o);
        break;
    case 3:
        func_00555770(o);
        break;
    case 4:
        func_005558D0(o);
        break;
    case 5:
        func_00555950(o);
        F2_func_00631CE0(o);
        break;
    case 6:
        func_00555A40(o);
        F2_func_00631CE0(o);
        break;
    case 7:
        func_00555B30(o);
        F2_func_00631CE0(o);
        break;
    case 8:
        func_00555BF0(o);
        F2_func_00631CE0(o);
        break;
    case 9:
        func_00555C30(o);
        F2_func_00631CE0(o);
        break;
    case 0xA:
        func_00554EE0(o);
        break;
    case 0xB:
        F2_func_00556050(o);
        break;
    case 0xC:
        func_00555D50(o);
        break;
    case 0xD:
        F2_func_005563B0(o);
        break;
    case 0xE:
        func_00555770(o);
        break;
    case 0xF:
        func_00555F00(o);
        break;
    case 0x10:
        func_00555F00(o);
        break;
    case 0x11:
        func_00555770(o);
        break;
    case 0x12:
        F2_func_00556050(o);
        break;
    case 0x13:
        F2_func_00556610(o);
        break;
    case 0x14:
        F2_func_00556610(o);
        break;
    case 0x15:
        F2_func_00556BE0(o);
        break;
    case 0x16:
        func_00554EE0(o);
        break;
    case 0x17:
        func_00554EE0(o);
        break;
    case 0x18:
        func_00554EE0(o);
        break;
    case 0x19:
        func_00554EE0(o);
        break;
    case 0x1A:
        func_00554EE0(o);
        break;
    case 0x1B:
        func_00554EE0(o);
        break;
    case 0x1C:
        func_00554EE0(o);
        break;
    case 0x1D:
        func_00554EE0(o);
        break;
    case 0x1E:
        func_005F7EC0(o);
        break;
    case 0x1F:
        func_005F7F00(o);
        break;
    case 0x20:
        func_005F7FF0(o);
        break;
    case 0x21:
        func_005F8110(o);
        break;
    case 0x22:
        func_005F81F0(o);
        break;
    case 0x23:
        func_005F8230(o);
        break;
    case 0x24:
        func_005F8270(o);
        break;
    case 0x25:
        func_005F82E0(o);
        break;
    case 0x26:
        func_00554EE0(o);
        break;
    case 0x27:
        func_00554EE0(o);
        break;
    case 0x28:
        func_005F7EC0(o);
        break;
    case 0x29:
        func_005F7F00(o);
        break;
    case 0x2A:
        func_005F7FF0(o);
        break;
    case 0x2B:
        func_005F8110(o);
        break;
    case 0x2C:
        func_005F81F0(o);
        break;
    case 0x2D:
        func_005F8230(o);
        break;
    case 0x2E:
        F2_func_00605260(o);
        break;
    case 0x2F:
        func_005F82E0(o);
        break;
    case 0x30:
        func_00554EE0(o);
        break;
    case 0x31:
        func_00554EE0(o);
        break;
    case 0x32:
        F2_func_00556720(o);
        break;
    case 0x33:
        func_00554EE0(o);
        break;
    case 0x34:
        func_00554EE0(o);
        break;
    case 0x35:
        func_00554EE0(o);
        break;
    case 0x36:
        func_00554EE0(o);
        break;
    default:
        func_00554EE0(o);
        break;
    }
}
#endif

void func_00556800(DrawObjFull *o, s32 a);
s32 func_00556680(DrawObjFull *o);

ItemInfo *func_00583E30(u8 i);
s32 func_005561A0(DrawObjFull *o, u8 item);

/* Attacks with what is in hand (action 2): 2 / 3 bare-handed or a shot, 2 / 2 a blow, 2 / 4,
   2 / 0xB - 0xE special ones by weapon and character. An empty weapon is used as a club when it
   can be (2 / 2); a partner reloads it (1 / 0x3F). Always 1. */
#ifndef VERSION_F2
s32 func_005562F0(DrawObjFull *o) {
    s32 w = (u16)o->unkCA8;
    u8 slot = o->unkC7C;
    s32 fl;

    if (w == 0) {
        o->act[0] = 2;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (D_003967D0[slot].unk24 == 0) {
        switch (o->type) {
        case 1:
            if (func_005561A0(o, slot)) {
                o->act[0] = 1;
                o->act[1] = 0x3F;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            break;
        }
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            o->act[0] = 2;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 1;
    }
    if (o->unkB98 == 4 && (D_006E5940[(u16)w].flags & 0x400)) {
        o->act[0] = 2;
        o->act[1] = 0xD;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (D_006E5940[(u16)w].hold == 6) {
        o->act[0] = 2;
        o->act[1] = 0xB;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    fl = D_006E5940[(u16)w].flags;
    if (fl & 0x40000) {
        o->act[0] = 2;
        o->act[1] = 0xC;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (fl & 0x10) {
        o->act[0] = 2;
        o->act[1] = 2;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (func_00583E30(slot)->flags & 0x1000000) {
        o->act[0] = 2;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->unkB98 == 1 && (D_006E5940[(u16)o->unkCA8].flags & 0x10000) && (o->unkBA4 & 0x800)) {
        o->act[0] = 2;
        o->act[1] = 0xE;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    o->act[0] = 2;
    o->act[1] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];

s32 func_005562F0(DrawObjFull *o) {
    s32 temp_a1;
    u16 temp_a1_3;
    u32 temp_a2;
    u32 temp_v1_3;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_s0;

    u8 temp_v1_2;

    temp_s0 = o->unkC7C;
    if (D_006E5940[(u16)o->unkCA8].flags & 2) {
        func_00556800(o, 1);
    } else {
        func_00556800(o, 0);
    }
    temp_a1 = (u16)o->unkCA8 & 0xFFFF;
    if (((u16)o->unkCA8 == 0) || (temp_a2 = D_006E5940[temp_a1].flags, ((temp_a2 & 0x80000) != 0))) {
        if (o->unkB98 == 6) {
            if ((o->act[0] != 2) || (o->act[1] != 0x32)) {
                if (!(o->ctrl.cur & 2) || (o->ctrl.cur & 0x800)) {
                    goto block_11;
                }
                goto block_13;
            }
block_11:
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
block_13:
            o->act[0] = 2;
            o->act[1] = 3;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        return 1;
    }
    if ((o->act[1] == 0x32) && (temp_a2 & 0x200000)) {
        o->act[0] = 2;
        o->act[1] = 0x32;
        o->act[2] = 0x14;
        o->act[3] = 0;
        func_00635920(o);
        if (*D_003967F4[o->unkC7C] != 0) {
            func_0064C620(o, 1);
        }
        return 1;
    }
    if (*D_003967F4[o->unkC7C] == 0) {
        if (o->type != 1) {
            if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
                o->act[0] = 2;
                o->act[1] = 2;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            return 1;
        }
        if (func_005561A0(o, (s32)o->unkC7C) != 0) {
            o->act[0] = 1;
            o->act[1] = 0x3F;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            o->act[0] = 2;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 1;
    }
    temp_a0 = o->unkB98;
    if (temp_a0 == 4) {
        if (temp_a2 & 0x400) {
            o->act[0] = 2;
            o->act[1] = 0xD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            goto block_31;
        }
    } else {
block_31:
        if ((temp_a0 == 2) && ((temp_a0_2 = FIELD((D_006E5945 + (temp_a1 * 0x44)), u8, 0), (temp_a0_2 == 4)) || (temp_a0_2 == 5)) && (func_00191A70((f32)o->unkBC8) <= (f32)0x1555)) {
            o->act[0] = 2;
            o->act[1] = 0x15;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        } else {
            temp_a1_3 = (u16)o->unkCA8;
            temp_v1_2 = FIELD((D_006E5945 + (temp_a1_3 * 0x44)), u8, 0);
            if (temp_v1_2 == 6) {
                o->act[0] = 2;
                o->act[1] = 0xB;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else if (temp_v1_2 == 9) {
                o->act[0] = 2;
                o->act[1] = 0x12;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                temp_v1_3 = D_006E5940[temp_a1_3].flags;
                if (temp_v1_3 & 0x40000) {
                    o->act[0] = 2;
                    o->act[1] = 0xC;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else if (temp_v1_3 & 0x10) {
                    o->act[0] = 2;
                    o->act[1] = 2;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else if (func_00583E30(temp_s0)->flags & 0x01000000) {
                    o->act[0] = 2;
                    o->act[1] = 4;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                } else if (o->unkB98 == 1) {
                    if ((D_006E5940[(u16)o->unkCA8].flags & 0x10000) && (o->unkBA4 & 0x800)) {
                        o->act[0] = 2;
                        o->act[1] = 0xE;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    } else {
                        goto block_51;
                    }
                } else {
block_51:
                    o->act[0] = 2;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
            }
        }
    }
    return 1;
}
#endif

/* Kind 0: unless 0x40 / 0x400 are held, done (1); a press of 0x20 (with a weapon without flag
   2) tries func_005562F0, of 0x10 func_00556680. 1 when one of them started. */
s32 func_00555120(DrawObjFull *o) {
    o->unkCA8 = func_005C1240(o);
    o->unkBA4 &= ~0x800;
    if (!(o->ctrl.cur & 0x440)) {
        return 1;
    }
    if ((o->ctrl.pressed & 0x20) && !(D_006E5940[(u16)o->unkCA8].flags & 2)) {
        func_00556800(o, 0);
        if (func_005562F0(o)) {
            return 1;
        }
    }
    if (o->ctrl.pressed & 0x10) {
        if (func_00556680(o)) {
            o->unkBA4 &= ~0x800;
            return 1;
        }
        return 0;
    }
    return 0;
}

extern f32 D_006D5700[];        /* per character: frames to hold the aim */
s32 func_005C13D0(DrawObjFull *o, u8 slot);

/* Kind 1 (holding the aim): let go of 0x40 / 0x400 -> 2 / 7; an item gone from the hand is
   dropped; presses of 0x20 / 0x10 as kind 0, 0x800 picks a target (2 / 10); for characters 0, 1
   and 5 a timer (unk10) for the aim's own motion (step 12); 8 / 4 turn (2 / 5, 2 / 6); else
   func_00556800. 1 when the action changed. */
#ifdef NON_MATCHING   /* the item slot masked again; the timer's and the half-rate test's branch layout */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00555210(DrawObjFull *o) {
#ifdef PLATFORM_PC   /* the camera turns him, not the stick */
    if (func_001AF540(o) == 1 && pc_third_person()) {
        o->ctrl.cur &= ~0xF;
    }
#endif
    if (o->act[1] == 1 && o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->unkC7C != 0 && D_003967D0[o->unkC7C].active == 0) {
        func_005C13D0(o, o->unkC7C);
        o->unkC7C = 0;
    }
    o->unkCA8 = func_005C1240(o);
    if ((o->ctrl.pressed & 0x20) && func_005562F0(o)) {
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && func_00556680(o)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x800) {
        o->unk24 = func_0062D6A0(o);
        if (o->unkCDC != 0xFF) {
            o->act[0] = 2;
            o->act[1] = 10;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    if (o->act[1] == 1) {
        switch (o->unkB98) {
        case 0:
        case 1:
        case 5:
            switch (o->act[2]) {
            case 0:
                if (D_00306590.unkC) {
                    o->unk10 = D_006D5700[o->unkB98] / 2.0f;
                } else {
                    o->unk10 = D_006D5700[o->unkB98];
                }
                break;
            case 11:
                if (o->unkB98 == 1) {
                    if (o->unkBCD != 1) {
                        break;
                    }
                    if (!(D_006E5940[(u16)o->unkCA8].flags & 0x10000)) {
                        break;
                    }
                } else if (o->unkBCD != 1 || o->unkB9B >= 2 ||
                           !(D_006E5940[(u16)o->unkCA8].flags & 0x800) ||
                           D_003967D0[o->unkC7C].unk24 == 0) {
                    break;
                }
                if (o->unk10 > 0) {
                    o->unk10--;
                } else if (!(o->unkBA4 & 0x800)) {
                    o->act[2] = 12;
                }
                break;
            }
            break;
        }
    }
    switch (o->ctrl.cur & 0xC) {
    case 8:
        o->act[0] = 2;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 4:
        o->act[0] = 2;
        o->act[1] = 6;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (D_006E5940[(u16)o->unkCA8].hold == 0xC) {
        return 0;
    }
    if (D_006E5940[(u16)o->unkCA8].flags & 2) {
        func_00556800(o, 1);
    } else {
        func_00556800(o, 0);
    }
    return 0;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5945[];
s32 F2_func_00557EC0(u8 *arg0);
Thing *F2_func_0063E0D0(s32 arg0);

s32 func_00555210(DrawObjFull *o) {
    u8 frame[0x30];
    Slot1468 *temp_v1;
    Thing *temp_v0;
    f32 var_f0;
    s16 *temp_a0_2;
    s32 temp_v0_2;
    s32 var_v0;
    s32 temp_a1_2;
    u32 temp_a2;
    u32 temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_v1_3;
    u8 *temp_v1_2;

 #ifdef PLATFORM_PC   /* the camera turns him, not the stick */
    if (func_001AF540(o) == 1 && pc_third_person()) {
        o->ctrl.cur &= ~0xF;
    }
 #endif
    if ((o->type == 0) && (func_0061D9A0(o) != 0)) {
        return 1;
    }
    if (!(o->ctrl.cur & 0x440)) {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    temp_a1 = o->unkC7C;
    if (temp_a1 != 0) {
        if (D_003967D0[temp_a1 & 0xFF].active == 0) {
            func_005C13D0(o, temp_a1);
            o->unkC7C = 0;
        }
    }
    o->unkCA8 = func_005C1240(o);
    if ((o->ctrl.pressed & 0x20) && (func_005562F0(o) != 0)) {
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && (func_00556680(o) != 0)) {
        return 1;
    }
    if ((o->ctrl.cur & 0x400) && (o->ctrl.pressed & 0x800)) {
        o->unk24 = func_0062D6A0(o);
        if (o->unkCDC != 0xFF) {
            o->act[0] = 2;
            o->act[1] = 0xA;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    }
    temp_a2 = o->ctrl.cur;
    if ((temp_a2 & 0x800) && (FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0) != 0xC)) {
        if (temp_a2 & 0xF) {
            o->act[0] = 2;
            o->act[1] = 0x32;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            F2_func_00556720(o);
            return 1;
        }
        if (!(temp_a2 & 0x400)) {
            return 0;
        }
        if (o->unkCDC == 0xFF) {
            o->unk24 = func_0062D6A0(o);
        }
        if (F2_func_00557EC0((u8 *)o) != 0) {
            o->unkCDC = 0xFF;
        }
        temp_a0 = o->unkCDC;
        if (temp_a0 != 0xFF) {
            temp_v0 = F2_func_0063E0D0((s32) temp_a0);
            temp_v1 = temp_v0->model;
            if ((temp_v1 == NULL) || (FIELD(temp_v1, s32, 0x820) == 0)) {
                FIELD((frame + 0x20), f32, 0) = temp_v0->pos[0];
                FIELD((frame + 0x20), f32, 4) = (f32) temp_v0->pos[1];
                FIELD((frame + 0x20), f32, 8) = (f32) temp_v0->pos[2];
            } else {
                temp_v1_2 = FIELD(((u8 *)temp_v1 + 0x820 + (temp_v0->unk551 * 4)), u8 *, 0);
                FIELD((frame + 0x20), f32, 0) = FIELD(temp_v1_2, f32, 0x30);
                FIELD((frame + 0x20), f32, 4) = (f32) FIELD(temp_v1_2, f32, 0x34);
                FIELD((frame + 0x20), f32, 8) = (f32) FIELD(temp_v1_2, f32, 0x38);
            }
            FIELD(frame, s16, 0x2E) = func_00346C50(o->unk38, (const f32 *)(frame + 0x20));
            temp_a0_2 = &o->unk92;
            func_00634580(temp_a0_2, temp_a0_2, (const s16 *)(frame + 0x2E), 1.0f, 4.0f);
        }
        if (D_006E5940[(u16) o->unkCA8].flags & 2) {
            func_00556800(o, 1);
        } else {
            func_00556800(o, 0);
        }
        return 0;
    }
    if (o->act[1] == 1) {
        temp_a0_3 = o->unkB98;
        if ((temp_a0_3 != 5) && (temp_a0_3 != 1) && (temp_a0_3 != 0)) {

        } else {
            temp_v1_3 = o->act[2];
            if ((temp_v1_3 != 0xD) && (temp_v1_3 != 0xB)) {
                if (temp_v1_3 != 0) {

                } else {
                    if (D_00306590.unkC != 0) {
                        var_f0 = D_006D5700[temp_a0_3 & 0xFF] / 2.0f;
                    } else {
                        var_f0 = D_006D5700[temp_a0_3 & 0xFF];
                    }
                    var_v0 = (s32) var_f0;
                    goto block_62;
                }
            } else if (temp_a0_3 == 1) {
                if (!(D_006E5940[(u16) o->unkCA8].flags & 0x10000)) {

                } else {
                    goto block_58;
                }
            } else if ((o->unkBCD == 1) && (D_006E5940[(u16) o->unkCA8].flags & 0x800) && (*D_003967F4[o->unkC7C] != 0)) {
block_58:
                temp_v0_2 = o->unk10;
                if (temp_v0_2 <= 0) {
                    if (!(o->unkBA4 & 0x800)) {
                        o->act[2] = 0xE;
                    }
                } else {
                    var_v0 = temp_v0_2 - 1;
block_62:
                    o->unk10 = (s16) var_v0;
                }
            }
        }
    }
    temp_v1_4 = o->ctrl.cur;
    if (temp_v1_4 & 8) {
        o->act[0] = 2;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (temp_v1_4 & 4) {
        o->act[0] = 2;
        o->act[1] = 6;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    temp_a1_2 = (u16) o->unkCA8;
    if (FIELD((D_006E5945 + (temp_a1_2 * 0x44)), u8, 0) == 0xC) {

    } else if (D_006E5940[temp_a1_2].flags & 2) {
        func_00556800(o, 1);
    } else {
        func_00556800(o, 0);
    }
    return 0;
}
#endif
#endif

s32 func_008330E0(DrawObjFull *o);       /* SINGLE.BIN */
void func_00346E40(void *from, s32 bone, void *to, u8 toBone, s16 *ang);
void func_00346BB0(s16 *v, s16 to, s16 step);

/* The aim's pitch (unkBC8) for our own player: up / down from the controls (1 / 2: eased by
   func_00346BB0 when smooth, else at once to an eighth of a turn); online, a partner aims at
   the bone unk551 of its target (within an eighth). */
#ifndef VERSION_F2
void func_00556800(DrawObjFull *o, s32 smooth) {
    s16 ang[4];
    Thing *t;

#ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {
        return;
    }
#endif

    if (o->type != 1 && o->kind == D_0048BF60.unk1D) {
        if (func_001AF4D0() == 1 && o->isNpc != 0) {
            if (func_008330E0(o)) {
                o->unkBC8 = 0;
                return;
            }
            if (o->unkCDC != 0xFF &&
                (t = &D_003FFCA0[D_0071A030[o->unkCDC].obj])->active != 0) {
                func_00346E40(o, 0xB, t, D_003FFCA0[D_0071A030[o->unkCDC].obj].unk551, ang);
                o->unkBC8 = ang[0];
                if (o->unkBC8 > 0x2000) {
                    o->unkBC8 = 0x2000;
                }
                if (o->unkBC8 < -0x2000) {
                    o->unkBC8 = -0x2000;
                }
            } else {
                o->unkBC8 = 0;
            }
            return;
        }
        if (smooth) {
            switch (o->ctrl.cur & 3) {
            case 1:
                func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
                break;
            case 2:
                func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
                break;
            default:
                func_00346BB0(&o->unkBC8, 0, 0xAAA);
                break;
            }
        } else {
            switch (o->ctrl.cur & 3) {
            case 1:
                o->unkBC8 = 0x2000;
                break;
            case 2:
                o->unkBC8 = -0x2000;
                break;
            default:
                o->unkBC8 = 0;
                break;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00556800(DrawObjFull *o, s32 a) {
    u8 frame[0x70];
    Vec3 v;
    Slot1468 *temp_v0;
    Thing *var_s0;
    f32 *var_v1;
    f32 var_f0;
    u32 temp_a0_2;

    u8 *temp_v1;

 #ifdef PLATFORM_PC
    if (func_001AF540(o) == 1 && pc_third_person()) {
        return;
    }
 #endif
    var_s0 = NULL;
    if ((o->type != 1) && (o->kind == D_0048BF60.unk1D)) {
        if ((func_001AF4D0() == 1) && (o->isNpc != 0) && (func_008330E0(o) != 0)) {
            o->unkBC8 = 0;
        } else {
            if (o->unkCDC != 0xFF) {
                var_s0 = F2_func_0063E0D0((s32)o->unkCDC);
            }
            if (((func_001AF4D0() == 1) && (o->isNpc != 0)) || (temp_a0_2 = o->ctrl.cur, ((temp_a0_2 & 0x800) != 0))) {
                if ((var_s0 != NULL) && (var_s0->active != 0)) {
                    temp_v1 = FIELD(o->model, u8 *, 0x84C);
                    FIELD((frame + 0x60), f32, 0) = FIELD(temp_v1, f32, 0x30);
                    FIELD((frame + 0x60), f32, 4) = (f32)FIELD(temp_v1, f32, 0x34);
                    FIELD((frame + 0x60), f32, 8) = (f32)FIELD(temp_v1, f32, 0x38);
                    temp_v0 = var_s0->model;
                    if (temp_v0 == NULL) {
                        var_f0 = var_s0->pos[2];
                        FIELD(&v.x, f32, 0) = var_s0->pos[0];
                        FIELD(&v.x, f32, 4) = (f32)var_s0->pos[1];
                    } else {
                        if (FIELD(temp_v0, s32, 0x820) != 0) {
                            var_v1 = (f32 *)(FIELD((temp_v0->unk820 + (var_s0->unk551 * 4)), s32, 0) + 0x30);
                        } else {
                            var_v1 = var_s0->pos;
                        }
                        var_f0 = FIELD(var_v1, f32, 8);
                        FIELD(&v.x, f32, 0) = FIELD(var_v1, f32, 0);
                        FIELD(&v.x, f32, 4) = (f32)FIELD(var_v1, f32, 4);
                    }
                    FIELD(&v.x, f32, 8) = var_f0;
                    if (func_00583E30(o->unkC7C)->flags & 0x01000000) {
                        v.y -= 80.0f;
                    }
                    func_00346CD0((s16 *)(frame + 0x48), (const f32 *)(frame + 0x60), &v.x);
                    func_00634580(&o->unkBC8, &o->unkBC8, (const s16 *)(frame + 0x48), 1.0f, 4.0f);
                    if (o->unkBC8 >= 0x2001) {
                        o->unkBC8 = 0x2000;
                    }
                    if (o->unkBC8 < -0x2000) {
                        o->unkBC8 = -0x2000;
                    }
                }
            } else if (a != 0) {
                switch ((temp_a0_2 & 3)) {
                case 1:
                    func_00346BB0(&o->unkBC8, 0x1FFF, 0x492);
                    return;
                case 2:
                    func_00346BB0(&o->unkBC8, -0x1FFF, 0x492);
                    return;
                default:
                    func_00346BB0(&o->unkBC8, 0, 0xAAA);
                    return;
                }
            } else {
                switch ((temp_a0_2 & 3)) {
                case 1:
                    o->unkBC8 = 0x2000;
                    return;
                case 2:
                    o->unkBC8 = -0x2000;
                    return;
                }
            }
        }
    }
}
#endif

ret_u8 func_005C1570(DrawObjFull *o, u8 slot);
void func_005A69B0(DrawObjFull *o, u8 a);
u8 func_005A6E30(DrawObjFull *o, f32 speed);
extern s16 D_006DC420[];
extern s16 D_006DC468[];
extern s16 D_006DC470[];
extern s16 D_006DC4D8[];

/* Aiming (action 2 / 1): the aim's height (unkBCD: 1 level, 0 up, 2 down, from the target's
   pitch plus the player's) picks the motion; a change starts it again; step 12 on (characters
   0, 1, 5) is its own idle motion, the weapon held ready again (0xBA4 flag 0x800) at its end. */
void func_00646AE0(DrawObjFull *o);
#ifdef NON_MATCHING   /* register allocation; the item slot masked again */
#ifndef VERSION_F2
void func_00646AE0(DrawObjFull *o) {
    u32 two;
    u16 h;
    u8 prev;
    u8 k;

    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    if (o->unkC7C != 0 && D_003967D0[o->unkC7C].active == 0) {
        k = func_005C1570(o, o->unkC7C);
        o->unkC7C = 0;
        if (k != -1) {
            o->unkC84[k] = 0;
        }
    }
    o->unkCA8 = func_005C1240(o);
    two = D_006E5940[(u16)o->unkCA8].flags & 2;
    h = D_006E5940[(u16)o->unkCA8].hold;
    prev = o->unkBCD;
    if (two) {
        if (o->unkCD4 + o->unkBC8 == 0) {
            o->unkBCD = 1;
        } else if (o->unkCD4 + o->unkBC8 > 0) {
            o->unkBCD = 0;
        } else {
            o->unkBCD = 2;
        }
    } else if (func_00191A70(o->unkCD4 + o->unkBC8) <= 0x1555) {
        o->unkBCD = 1;
    } else if (o->unkCD4 + o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
        o->unkBCD = 2;
    }
    if (o->unkBCD != 1) {
        o->unkBA4 &= ~0x800;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 10;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBA4 &= ~0x800;
    case 10:
        func_0055C520(o);
        if (two) {
            func_005A69B0(o, 0);
        } else {
            func_005A4490(o, D_006F17B0[h][1 + o->unkBCD], 0.0f, 10.0f);
        }
        func_0055C4E0(o);
        o->act[2]++;
        break;
    case 11:
        if (o->unkBCD != prev) {
            o->act[2] = 10;
            break;
        }
        if (two) {
            func_005A6E30(o, 1.0f);
        } else {
            func_0055C030(o, 1.0f);
        }
        break;
    case 12:
        o->act[2]++;
        o->unkBC8 = 0;
        func_0055C520(o);
        switch (o->unkB98) {
        case 0:
            o->act[2] = 13;
            func_005A4880(o, 0.0f, 10.0f, D_006DC420);
            break;
        case 1:
            o->act[2] = 14;
            func_005A4880(o, 0.0f, 10.0f, D_006DC470);
            break;
        case 5:
            o->act[2] = 13;
            func_005A4880(o, 0.0f, 10.0f, D_006DC4D8);
            break;
        }
        break;
    case 13:
        if (o->unkBC8 != 0) {
            o->act[2] = 10;
        }
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 10;
            o->unkBA4 |= 0x800;
            func_001B7310(o, 0x18);
        }
        break;
    case 14:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 15;
        }
        break;
    case 15:
        o->act[2] = 16;
        o->unkBA4 |= 0x800;
        func_0055C520(o);
        if (o->unkB98 == 1) {
            func_005A4880(o, 0.0f, 10.0f, D_006DC468);
        }
        func_0055C4E0(o);
        if (o->unkBCD != 1) {
            o->act[2] = 0;
        }
        break;
    case 16:
        func_0055C030(o, 1.0f);
        if (o->unkBCD != 1) {
            o->act[2] = 0;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006F17B2[];
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0);

void func_00646AE0(DrawObjFull *o) {
    s32 temp_s0;
    s32 temp_v1_2;
    u16 temp_a2;
    u8 temp_s1;
    u8 temp_s2;
    u8 var_v1;

    switch ((func_00635970(o) & 0xFF)) {
    case 1:
        o->act[2] = 0;
    default:
        if (o->unkC7C != 0) {
            if (D_003967D0[o->unkC7C & 0xFF].active == 0) {
                temp_v1_2 = func_005C1570(o, o->unkC7C) & 0xFF;
                o->unkC7C = 0;
                if (temp_v1_2 != -1) {
                    o->unkC84[temp_v1_2] = 0;
                }
            }
        }
        o->unkCA8 = func_005C1240(o);
        temp_a2 = (u16)o->unkCA8;
        temp_s1 = FIELD((D_006E5945 + (temp_a2 * 0x44)), u8, 0);
        temp_s0 = D_006E5940[temp_a2].flags & 2;
        temp_s2 = o->unkBCD;
        if (temp_s0 != 0) {
            if (o->unkBC8 == 0) {
                var_v1 = 1;
                goto block_20;
            }
            if (o->unkBC8 > 0) {
                o->unkBCD = 0;
            } else {
                var_v1 = 2;
                goto block_20;
            }
        } else {
            var_v1 = 1;
            if (func_00191A70((f32)o->unkBC8) <= (f32)0x1555) {
                goto block_20;
            }
            var_v1 = 2;
            if (o->unkBC8 > 0) {
                o->unkBCD = 0;
            } else {
block_20:
                o->unkBCD = var_v1;
            }
        }
        if ((o->unkB98 != 1) && (o->unkBCD != 1)) {
            o->unkBA4 &= ~0x800;
        }
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0xA;
            o->unk54F = 0x80;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->unkBA8 = 1.0f;
            o->unkBA4 &= ~0x800;
        case 0xA:
            o->act[2] = 0xC;
            FIELD(o, s16, 0xFC8) = (s16)((D_00306590.unkC == 0) ? 0xA : 5);
        case 0xC:
            func_0055C520((DrawObjFull *)o);
            if (temp_s0 != 0) {
                F2_func_005A7050(o, 0);
            } else {
                func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17B2 + ((temp_s1 & 0xFFFF) << 5))), s16, 0), 0.0f, 10.0f);
            }
            func_0055C4E0((DrawObjFull *)o);
            o->act[2]++;
            break;
        case 0xD:
            if (o->unkBCD != (temp_s2 & 0xFF)) {
                o->act[2] = 0xC;
                return;
            }
            if (temp_s0 != 0) {
                F2_func_005A7530(o, 1.0f);
                return;
            }
            func_0055C030((DrawObjFull *)o, 1.0f);
            break;
        case 0xE:
            o->act[2]++;
            o->unkBC8 = 0;
            func_0055C520((DrawObjFull *)o);
            switch (o->unkB98) {
            case 0:
                o->act[2] = 0xF;
                func_005A4880(o, 0.0f, 10.0f, D_006DC420);
                return;
            case 1:
                o->act[2] = 0x10;
                func_005A4880(o, 0.0f, 20.0f, D_006DC470);
                return;
            case 5:
                o->act[2] = 0xF;
                func_005A4880(o, 0.0f, 10.0f, D_006DC4D8);
                return;
            }
            break;
        case 0xF:
            if (o->unkBC8 != 0) {
                o->act[2] = 0xC;
            }
            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
                o->act[2] = 0xC;
                o->unkBA4 |= 0x800;
                func_001B7310(o, 0x18);
                return;
            }
            break;
        case 0x10:
            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
                o->act[2] = 0x11;
                return;
            }
            break;
        case 0x11:
            o->act[2] = 0x12;
            o->unkBA4 |= 0x800;
            func_0055C520((DrawObjFull *)o);
            if (o->unkB98 == 1) {
                func_005A4880(o, 0.0f, 10.0f, D_006DC468);
            }
            func_0055C4E0((DrawObjFull *)o);
            break;
        case 0x12:
            func_0055C030((DrawObjFull *)o, 1.0f);
            break;
        }
        break;
    case 2:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((DrawObjFull *)o);
        func_0064C620(o, 1);
        break;
    }
}
#endif
#endif

u8 func_005C14C0(DrawObjFull *o, s32 item);
void func_005C15E0(DrawObjFull *o);

/* Whether character o has item 0x198 at hand: 1; when its slot is gone, it is dropped (and 0). */
s32 func_00556610(DrawObjFull *o) {
    u8 k = func_005C14C0(o, 0x198);

    if (k == 0) {
        return 0;
    }
    if (D_003967D0[k].active == 0) {
        func_005C13D0(o, k);
        func_005C15E0(o);
        return 0;
    }
    return 1;
}

/* A press of 0x10 while aiming: each character's own move (action 2 / 0x14 + character; the
   fifth only with item 0x198). */
#ifndef VERSION_F2
s32 func_00556680(DrawObjFull *o) {
    switch (o->unkB98) {
    case 0:
        o->act[0] = 2;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 1:
        o->act[0] = 2;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 2:
        o->act[0] = 2;
        o->act[1] = 0x16;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 3:
        o->act[0] = 2;
        o->act[1] = 0x17;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 4:
        if (func_00556610(o)) {
            o->act[0] = 2;
            o->act[1] = 0x18;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        break;
    case 5:
        o->act[0] = 2;
        o->act[1] = 0x19;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 6:
        o->act[0] = 2;
        o->act[1] = 0x1A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 7:
        o->act[0] = 2;
        o->act[1] = 0x1B;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00556680(DrawObjFull *o) {
    switch (o->unkB98) {
    case 0:
        o->act[0] = 2;
        o->act[1] = 0x1E;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 1:
        o->act[0] = 2;
        o->act[1] = 0x1F;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 2:
        o->act[0] = 2;
        o->act[1] = 0x20;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 3:
        o->act[0] = 2;
        o->act[1] = 0x21;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 4:
        if (func_00556610(o) != 0) {
            o->act[0] = 2;
            o->act[1] = 0x22;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
    default:
        return 0;
    case 5:
        o->act[0] = 2;
        o->act[1] = 0x23;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    case 6:
        o->act[0] = 2;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->act[3] = 0;
        return 1;
    case 7:
        o->act[0] = 2;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
}
#endif

/* The play record as func_005FFD50 sees it. */
typedef struct {
    u8 unk0[0x10];
    s32 unk10;          /* 0x10: (a count kept for the results) */
} PlayRecord10;

extern PlayRecord10 D_00389650;
extern s16 D_006DC428[];
extern s16 D_006DC430[];
s32 func_001AF540(DrawObjFull *o);

/* An action of motions D_006DC428 (state 0x41), counted in the play record when func_001AF540
   says so; part 0x22 of the model shown on the way turns it into motions D_006DC430 (part 0x21
   flag 1). Standing again at the end. */
void func_005FFD50(DrawObjFull *o) {
    if (func_00635970(o)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
        if (func_001AF540(o) == 1) {
            D_00389650.unk10++;
        }
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC428);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0(o);
        }
        if (o->unkF4[0x22] != 0) {
            o->unkF4[0x22] = 0;
            o->unkF4[0x21] |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC430);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 1) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0(o);
        }
        break;
    }
}

/* Nothing to check: 0. */
s32 func_00554EE0(DrawObjFull *o) {
    return 0;
}

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_005F7EC0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_005F81F0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_005F8230(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_005F82E0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_00555BF0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

void func_00639D30(DrawObjFull *o);

/* A player's func_0061D9A0 / func_0061D000 checks; then, with 0xCE2 flag 0x80, any direction or
   action button (0xF3F) ends the action into 1 / 0 (func_00639D30). */
#ifdef NON_MATCHING   /* the inner return 0: the original's nop in the delay slot */
#ifndef VERSION_F2
s32 func_00555B30(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->type == 0 && func_0061D000(o)) {
        return 1;
    }
    if (o->unkCE2 & 0x80) {
        if (o->ctrl.cur & 0xF3F) {
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_00639D30(o);
            return 1;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00555B30(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D000(o) != 0) {
        return 1;
    }
    if ((o->unkCE2 & 0x80) && (o->ctrl.cur & 0xF3F)) {
        o->unkCE2 |= 0x20;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        func_0064C620(o, 1);
        func_00639D30(o);
        return 1;
    }
    return 0;
}
#endif
#endif

/* A player's func_0061D9A0 check (1 when it started an action). */
s32 func_00555D50(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    return 0;
}

/* func_0061D9A0 for a player; else at sub-step 4, letting go of 0x10 ends the action (0xFF). */
s32 func_005F8270(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 4:
        if (!(o->ctrl.cur & 0x10)) {
            o->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* func_0061D9A0 for a player; past the motion's frame (0xCE2 & 0x80), a button (0xB3F) goes on
   as holding the aim (func_00555210). */
s32 func_005558D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if ((o->unkCE2 & 0x80) && (o->ctrl.cur & 0xB3F) && func_00555210(o)) {
        return 1;
    }
    return 0;
}

/* func_0061D9A0 for a player; past the motion's frame (0xCE2 & 0x80), a button (0xB3F) goes on
   as holding the aim (func_00555210). */
s32 func_00555F00(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if ((o->unkCE2 & 0x80) && (o->ctrl.cur & 0xB3F) && func_00555210(o)) {
        return 1;
    }
    return 0;
}

/* func_0061D9A0 for a player; with a weapon in hand, up / down (3) aim (2 / 1); else as holding
   the aim, and 0. */
s32 func_00555C30(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if ((u16)o->unkCA8 != 0 && (o->ctrl.cur & 3)) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    func_00555210(o);
    return 0;
}

/* Like func_005558D0, going on only while 0x40 / 0x400 are held. */
s32 func_00555CC0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o)) {
        return 1;
    }
    if (o->unkCE2 & 0x80) {
        if (!(o->ctrl.cur & 0x440)) {
            return 0;
        }
        if (func_00555210(o)) {
            return 1;
        }
    }
    return 0;
}

void func_001B9060(s32 n);

/* The damage factor of attack h (weapon h->id) by attacker o: 2 for a critical hit (the
   weapon's chance plus o's, or always with 0xBA4 flag 0x800; online, effect 8), else 1. */
f32 func_00636990(DrawObjFull *o, void *h) {
    f32 c;

    if (FIELD(h, u8, 0xD) >= 100) {
        c = 0.0f;
    } else {
        c = D_006E5940[FIELD(h, u8, 0xD)].crit;
    }
    if (c == 0.0f) {
        return 1.0f;
    }
    c += o->unkBB0;
    if (!(c < 100.0f)) {
        c = 100.0f;
    }
    if (c < 0.0f) {
        c = 0.0f;
    }
    if (!(o->unkBA4 & 0x800) && !((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < c)) {
        return 1.0f;
    }
    if (func_001AF540(o) == 1) {
        func_001B9060(8);
    }
    return 2.0f;
}

extern Npc D_003E8230[];

/* A character by type (0 player, 1 NPC, 2 enemy: by its set) and number; NULL for others. */
void *func_00631920(u8 type, u8 n) {
    void *r = NULL;

    switch (type) {
    case 0:
        r = &D_00476DD0[n];
        break;
    case 1:
        r = &D_003E8230[n];
        break;
    case 2:
        r = &D_003FFCA0[D_0071A030[n].obj];
        break;
    }
    return r;
}

/* A player who hit something: their 0xD2C (a timer) cleared. */
void func_006352F0(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD2C = 0;
    }
}

/* A player's kill count. */
void func_006352B0(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD30 < 0xFFFF) {
        o->unkD30++;
    }
}

DrawObjFull *func_00634FC0(DrawObjFull *o, f32 range, s32 a);
extern u16 D_0038968A[];        /* (file notes) times we helped a partner in danger */

/* The player o (one of ours, able to act) could help now: the nearest within 100 in danger (or
   poisoned), standing or crouching; counts the help to a poisoned one. */
#ifdef NON_MATCHING   /* the early NULL returns' branch layout */
#ifndef VERSION_F2
DrawObjFull *func_0061F060(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048BF88[0] != 0) {
        return NULL;
    }
    if (o->type != 0) {
        return NULL;
    }
    if (o->unk54F == 0x16) {
        return NULL;
    }
    if (o->unkBA0 & 0x1E8) {
        return NULL;
    }
    p = func_00634FC0(o, 100.0f, 4);
    if (p == NULL) {
        return NULL;
    }
    if (p->unkBD0 != 0) {
        return NULL;
    }
    if (func_001AF4D0() == 1 && o->isNpc != 0 && p->kind == 0 && !(p->unkBA0 & 8)) {
        return NULL;
    }
    switch (p->unk54F) {
    case 3:
    case 1:
    case 0:
        break;
    default:
        return NULL;
    }
    if (p->unkB9B == 2 || (p->unkBA0 & 8)) {
        if (func_001AF540(o) == 1 && (p->unkBA0 & 8)) {
            D_0038968A[0]++;
            if (p->type == 0) {
                func_0034B7D0(9, p->unkB98, 0);
            }
        }
        return p;
    }
    return NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
DrawObjFull *func_0061F060(DrawObjFull *o) {
    DrawObjFull *temp_v0;

    if (D_0048BF60.unk28 != 0) {
        return NULL;
    }
    if (o->type != 0) {
        return NULL;
    }
    if (o->unk54F == 0x16) {
        return NULL;
    }
    if (o->unkBA0 & 0x1E8) {
        return NULL;
    }
    if ((o->unk54F != 5) && (o->unk54F != 3) && (o->unk54F != 2) && (o->unk54F != 1) && (o->unk54F != 0)) {
        return NULL;
    }
    if (o->unkBA4 & 0x30000) {
        return NULL;
    }
    if (o->unkBA0 & 0x400) {
        return NULL;
    }
    temp_v0 = func_00634FC0(o, 100.0f, 3);
    if (temp_v0 == NULL) {
        return NULL;
    }
    if (temp_v0->unkBD0 != 0) {
        return NULL;
    }
    if ((temp_v0->unk54F != 3) && (temp_v0->unk54F != 1) && (temp_v0->unk54F != 0)) {
        return NULL;
    }
    if (temp_v0->unkB9B != 2) {
        if (temp_v0->unkBA0 & 8) {
            if (func_001AF540(o) == 1) {
                if (temp_v0->unkBA0 & 8) {
                    *D_0038968A += 1;
                    if (temp_v0->type == 0) {
                        func_0034B7D0(9, (((temp_v0->unkB98 & 0xF) << 0xC) | (temp_v0->unkBB4 & 0xFFF)) & 0xFFFF, 0);
                    }
                }
            }
            return temp_v0;
        }
        return NULL;
    }
    if (func_001AF540(o) == 1) {
        if (temp_v0->unkBA0 & 8) {
            *D_0038968A += 1;
            if (temp_v0->type == 0) {
                func_0034B7D0(9, (((temp_v0->unkB98 & 0xF) << 0xC) | (temp_v0->unkBB4 & 0xFFF)) & 0xFFFF, 0);
            }
        }
    }
    return temp_v0;
}
#endif
#endif

/* Whether p is in front of o (mode 1: o faces within a quarter turn of p) or (0) faces the same
   way within a quarter turn. */
s32 func_0062DA50(DrawObjFull *o, DrawObjFull *p, s8 mode);
#ifdef NON_MATCHING   /* the original returns v0 unset for other modes (ours 0), so mode stays in a2 */
s32 func_0062DA50(DrawObjFull *o, DrawObjFull *p, s8 mode) {
    s16 ang[4];

    switch (mode) {
    case 0:
        return ((s16)(p->unk92 - o->unk92 + 0x4000) & 0xFFFF) < 0x8001;
    case 1:
        func_00346DE0(o, p, ang);
        return ((ang[1] - o->unk92 + 0x4000) & 0xFFFF) < 0x8001;
    }
    return 0;
}
#endif

/* Whether p (at o's height) is within *range of o and fits test (0 anyone; 1 in front; 2 also
   able to be acted on; 3 also more than 20 above or below; 4 within 30 of o's height, in front,
   and when o is in danger, p too; 5 crouched or down, act[2] < 40; 6 not busy): p, with *range
   cut to its distance; else NULL. */
#ifndef VERSION_F2
DrawObjFull *func_00634C30(DrawObjFull *o, DrawObjFull *p, f32 *range, s32 test) {
    DrawObjFull *r = NULL;
    f32 v[3];
    f32 d;

    if (p->active == 0 || p->visible == 0) {
        return NULL;
    }
    *(Vec3 *)v = *(Vec3 *)o->unk38;
    v[1] = p->unk38[1];
    d = func_001916E0(v, p->unk38);
    if (!(d <= *range)) {
        return NULL;
    }
    switch ((u8)test) {
    default:
        *range = d;
        r = p;
        break;
    case 4:
        if (!(p->unkBA0 & GAME(0x10000E0, 0x40E0)) &&
            p->unk38[1] <= o->unk38[1] + 30.0f && !(p->unk38[1] < o->unk38[1] - 30.0f)) {
            if (func_0062DA50(o, p, 1)) {
                *range = d;
                r = p;
            }
            if (r != NULL && o->unkB9B == 2 && !(p->unkBA0 & GAME(0x10, 0x8))) {
                r = NULL;
            }
        }
        break;
    case 2:
        if (p->unkBA0 & GAME(0x10001E0, 0x41E0)) {
            break;
        }
    case 1:
        if (func_0062DA50(o, p, 1)) {
            *range = d;
            r = p;
        }
        break;
    case 3:
        if (!(p->unkBA0 & GAME(0x10001E0, 0x41E0)) && func_0062DA50(o, p, 1) &&
            !(func_00191A70(p->unk38[1] - o->unk38[1]) <= 20.0f)) {
            *range = d;
            r = p;
        }
        break;
    case 5:
        if (!(p->unkBA0 & GAME(0x10001E0, 0x41E0)) && (p->unk54F == 0x1B || p->unk54F == 0x3C) && p->act[2] < 0x28 &&
            func_0062DA50(o, p, 1) && !(func_00191A70(p->unk38[1] - o->unk38[1]) <= 20.0f)) {
            *range = d;
            r = p;
        }
        break;
    case 6:
        if (!(p->unkBA0 & GAME(0x28942F8, 0xB00A4E8)) && func_0062DA50(o, p, 1)) {
            *range = d;
            r = p;
        }
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
DrawObjFull *func_00634C30(DrawObjFull *o, DrawObjFull *p, f32 *range, s32 test) {
    Vec3 v;
    DrawObjFull *var_s0;
    DrawObjFull *var_v0;
    f32 temp_f0;

    u32 temp_v0;

    var_s0 = NULL;
    if ((p->active == 0) || (p->visible == 0)) {
        return NULL;
    }
    if (o->unk1E2 != p->unk1E2) {
        return NULL;
    }
    FIELD(&v.x, f32, 0) = o->unk38[0];
    FIELD(&v.x, f32, 4) = (f32)o->unk38[1];
    FIELD(&v.x, f32, 8) = (f32)o->unk38[2];
    v.y = p->unk38[1];
    temp_f0 = func_001916E0(&v.x, p->unk38);
    temp_v0 = test & 0xFF;
    if (!(temp_f0 <= *range)) {
        return NULL;
    }
    switch (temp_v0) {
    default:
        *range = temp_f0;
        var_s0 = p;
        var_v0 = var_s0;
        break;
    case 3:
        var_v0 = NULL;
        if (!(p->unkBA0 & 0x40E0)) {
            if ((p->unk38[1] <= (30.0f + o->unk38[1])) && !(p->unk38[1] < (o->unk38[1] - 30.0f))) {
                if (func_0062DA50(o, p, 1) != 0) {
                    *range = temp_f0;
                    var_s0 = p;
                }
                if ((var_s0 != NULL) && (o->unkB9B == 2) && !(p->unkBA0 & 8)) {
                    var_s0 = NULL;
                }
            }
            var_v0 = var_s0;
            break;
        }
        break;
    case 2:
        if (!(p->unkBA0 & 0x41E0)) {
        case 1:
            if (func_0062DA50(o, p, 1) != 0) {
                *range = temp_f0;
                var_s0 = p;
                var_v0 = var_s0;
                break;
            }
        }
        var_v0 = var_s0;
        break;
    case 4:
        if (!(p->unkBA0 & 0x0B00A4E8) && (func_0062DA50(o, p, 1) != 0)) {
            *range = temp_f0;
            var_s0 = p;
            var_v0 = var_s0;
            break;
        }
        var_v0 = var_s0;
        break;
    case 5:
        if (!(p->unkBA0 & 0x41E0)) {
            if ((p->unk38[1] <= (300.0f + o->unk38[1])) && !(p->unk38[1] < (o->unk38[1] - 300.0f))) {
                *range = temp_f0;
                var_s0 = p;
                var_v0 = var_s0;
                break;
            }
        }
        var_v0 = var_s0;
        break;
    }
    return var_v0;
}
#endif

extern DrawObjFull *D_0023BE04;     /* the NPCs in use */

/* The last player (not o) or NPC that fits test within range, nearer each time (func_00634C30). */
DrawObjFull *func_00634FC0(DrawObjFull *o, f32 range, s32 test) {
    DrawObjFull *best = NULL;
    DrawObjFull *r;
    DrawObjFull *p;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        p = &D_00476DD0[i];
        if (o->kind != p->kind) {
            r = func_00634C30(o, p, &range, test);
            if (r != NULL) {
                best = r;
            }
        }
    }
    for (p = D_0023BE04; p != NULL; p = (DrawObjFull *)p->next) {
        r = func_00634C30(o, p, &range, test);
        if (r != NULL) {
            best = r;
        }
    }
    return best;
}

/* A character's id as hits and helps name it: a player's number, an NPC's model + 1 | 0x8000. */
#ifdef NON_MATCHING   /* first draft */
u16 func_00635120(DrawObjFull *p) {
    switch (p->type) {
    case 0:
        return p->kind;
    case 1:
        return p->unkBB4 | 0x8000;
    }
#ifdef NON_MATCHING   /* the original falls off the end (v0 unset) */
    return 0;
#endif
}
#endif

/* o helps p (func_0061F060): o's helping action (a player, or 2 an NPC), each told who the
   other is (unkC64 2, unkC65 1), and the server told. */
void func_0061EF30(DrawObjFull *o, DrawObjFull *p) {
    switch (p->type) {
    case 0:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = func_00635120(p);
        func_0064C620(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = func_00635120(p);
        break;
    case 1:
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 2;
        o->act[3] = 0;
        func_00635920(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = func_00635120(p);
        func_0064C620(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = func_00635120(p);
        break;
    }
}

/* (whether D_00720BE4 is 4) */
s32 func_006AC4F0(DrawObjFull *o) {
    extern u8 D_00720BE4[];

    return D_00720BE4[0] == 4;
}

/* Bone's own turn. */
#ifdef NON_MATCHING   /* loads of the angles in another order */
void func_0055C480(DrawObjFull *o, s32 bone, s16 *ang) {
    u8 **bones = (u8 **)((u8 *)o->model + 0x820);

    func_00340310(ang[0], ang[1], ang[2], (Mat44 *)(bones[(u8)bone] + 0x40));
}
#endif

s32 func_0055B6D0(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* Layer a's motion: frame of the set at 0x518. */
#ifdef NON_MATCHING   /* order of the moves */
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend) {
    func_0055B6D0(o, FIELD(o, void *, GAME(0x518, 0x51C)), frame, a, start, blend);
    *(s16 *)((u16)a * 0x20 + (s32)o + 0x1F2) = frame;
}
#endif

/* How many other players hold on to the same object slot as o (state 8, unkCB0). */
#ifdef NON_MATCHING   /* registers */
s32 func_00601980(DrawObjFull *o) {
    u8 n = 0;
    u8 i;
    DrawObjFull *p;

    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind == i) {
            continue;
        }
        p = &D_00476DD0[i];
        if (p->unk54F == 8 && p->unkCB0 == o->unkCB0) {
            n++;
        }
    }
    return n;
}
#endif

/* ---- moving an object slot's thing (actions 1 / 0xB1, 0xB2, 0xB4) ---- */

extern s16 D_006DC378[];
extern s16 D_006DC380[];
extern s16 D_006DC388[];
void func_0067E1F0(u8 item, u16 ang);
void func_0067E2D0(u8 item);
void func_0067E460(u8 item);

/* Lets go, standing again. */
#define LET_GO(o, blend) \
    do { \
        (o)->unkBA0 &= ~GAME(0x04000000, 0x20000000); \
        (o)->unk54F = 0; \
        (o)->unk548 &= ~1; \
        (o)->act[0] = 1; \
        (o)->act[1] = 0; \
        (o)->act[2] = 1; \
        (o)->act[3] = 0; \
        func_00635920(o); \
        func_005A4490(o, 0x2050, 0.0f, blend); \
        func_0055C4E0(o); \
    } while (0)

#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

/* 0xB1: taking hold (or being refused): motions D_006DC378, then standing again. */
void func_005FD740(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        LET_GO(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0064E360(o, 4, o->unkCB0);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC378);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        LET_GO(o, 10.0f);
        break;
    }
}

/* The thing in o's slot follows the step o takes (by the quarter o faces). */
#define THING(o) ((f32 *)(D_00395720[(o)->unkCB0].unk28 + 0x200))
#define STEP(o) FIELD(o, f32, 0x4EC)
#define MOVE_THING(o) \
    switch ((u16)(o)->unk92) { \
    case 0: \
        THING(o)[2] += STEP(o); \
        break; \
    case 0x4000: \
        THING(o)[0] += STEP(o); \
        break; \
    case 0x8000: \
        THING(o)[2] -= STEP(o); \
        break; \
    case 0xC000: \
        THING(o)[0] -= STEP(o); \
        break; \
    }
/* o keeps level with p, who leads. */
#define KEEP_LEVEL(o, p) \
    switch ((u16)(o)->unk92) { \
    case 0: \
        (o)->unk38[2] = (p)->unk38[2]; \
        break; \
    case 0x4000: \
        (o)->unk38[0] = (p)->unk38[0]; \
        break; \
    case 0x8000: \
        (o)->unk38[2] = (p)->unk38[2]; \
        break; \
    case 0xC000: \
        (o)->unk38[0] = (p)->unk38[0]; \
        break; \
    }

/* 0xB2: pushing. The one who leads (0x04000000) moves the thing with its steps, 50 units (a cell
   of the room's grid) at most; the others follow it, and all push faster together. */
void func_005FD920(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_005FD920(DrawObjFull *o) {
    u8 i;
    u8 n;
    DrawObjFull *p;

    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        LET_GO(o, 10.0f);
        return;
    }
    if (D_00395720[o->unkCB0].used == 0 || !(D_00395720[o->unkCB0].flags & 1) ||
        D_00395720[o->unkCB0].unk28 == 0) {
        LET_GO(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        if (o->unkBA0 & GAME(0x04000000, 0x20000000)) {
            func_0067E1F0(o->unkCB0, o->unk92);
            func_0055C520(o);
            func_005A4880(o, 0.0f, 10.0f, D_006DC380);
            func_0055C4E0(o);
            FIELD(o, f32, 0xC48) = STEP(o);
            func_0064C620(o, 9);
            func_001B7060(D_00395720[o->unkCB0].pos, 0x1B, (u8)func_0067EC90(o->unkCB0));
            MOVE_THING(o);
        } else {
            for (i = 0; i < D_0023BE14; i++) {
                p = &D_00476DD0[i];
                if ((p->unkBA0 & GAME(0x04000000, 0x20000000)) && o->unkCB0 == p->unkCB0) {
                    func_0055C520(o);
                    func_005A4880(o, p->unk1E4, 10.0f, D_006DC380);
                    func_0055C4E0(o);
                    FIELD(o, f32, 0xC48) = FIELD(p, f32, 0xC48);
                    KEEP_LEVEL(o, p);
                }
            }
            NO_STEP(o);
        }
        break;
    case 2:
        n = 0;
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind == i) {
                continue;
            }
            p = &D_00476DD0[i];
            if (o->unkCB0 == p->unkCB0 && o->act[0] == p->act[0] && o->act[1] == p->act[1]) {
                n++;
            }
        }
        func_0055C030(o, 1.0f + n);
        if (o->unkBA0 & GAME(0x04000000, 0x20000000)) {
            FIELD(o, f32, 0xC48) += STEP(o);
            if (!(FIELD(o, f32, 0xC48) < 50.0f)) {
                STEP(o) = STEP(o) - (FIELD(o, f32, 0xC48) - 50.0f);
                o->act[2]++;
                func_0064C620(o, 9);
            } else {
                MOVE_THING(o);
            }
        } else {
            for (i = 0; i < D_0023BE14; i++) {
                p = &D_00476DD0[i];
                if ((p->unkBA0 & GAME(0x04000000, 0x20000000)) && o->unkCB0 == p->unkCB0) {
                    KEEP_LEVEL(o, p);
                    if (o->act[1] != p->act[1] || o->act[2] != p->act[2]) {
                        o->act[2]++;
                        NO_STEP(o);
                        break;
                    }
                }
            }
            NO_STEP(o);
        }
        break;
    case 3:
        break;
    }
}
#endif

/* 0xB4: the thing is where it goes: squares up and lets go of it. */
void func_005FE0F0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        LET_GO(o, 10.0f);
        return;
    }
    if (D_00395720[o->unkCB0].used == 0 || !(D_00395720[o->unkCB0].flags & 1) ||
        D_00395720[o->unkCB0].unk28 == 0) {
        LET_GO(o, 0.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->act[2]++;
        NO_STEP(o);
        if (o->unkBA0 & GAME(0x04000000, 0x20000000)) {
            func_0067E2D0(o->unkCB0);
            func_0067E460(o->unkCB0);
            func_0064C620(o, 9);
        }
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC388);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        NO_STEP(o);
        break;
    }
}

/* Action 1 / k from its start. */
#define GO_ON(o, k) \
    do { \
        (o)->act[0] = 1; \
        (o)->act[1] = k; \
        (o)->act[2] = 0; \
        (o)->act[3] = 0; \
        func_00635920(o); \
    } while (0)

/* What comes after 0xB1 (nothing by itself). */
s32 func_005F7780(DrawObjFull *o) {
    return 0;
}

/* After 0xB2, pushing: with two leaders the one with the lower number leads on; at its end, 0xB4. */
s32 func_005F7790(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;

    if (o->unkCB0 == 0) {
        TAKE_STOP(o);
        return 1;
    }
    if (o->unkBA0 & GAME(0x04000000, 0x20000000)) {
        for (i = 0; i < D_0023BE14; i++) {
            if (o->kind == i) {
                continue;
            }
            p = &D_00476DD0[i];
            if ((p->unkBA0 & GAME(0x04000000, 0x20000000)) && o->unkCB0 == p->unkCB0 && p->kind < o->kind) {
                o->unkBA0 &= ~GAME(0x04000000, 0x20000000);
            }
        }
    }
    if (o->act[2] == 3) {
        GO_ON(o, 0xB4);
        return 1;
    }
    return 0;
}

/* After 0xB4, a cell further: still pushing (0xF80 bit 0), it goes on (0xB2) with the one who
   leads, or leads itself when the way is free; else lets go (0xB1), or 0xB0. */
s32 func_005F78F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_005F78F0(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;

    if (o->unkCB0 == 0) {
        TAKE_STOP(o);
        return 1;
    }
    if (!(FIELD(o, s32, 0xF80) & 1)) {
        GO_ON(o, 0xB1);
        return 1;
    }
    for (i = 0; i < D_0023BE14; i++) {
        if (o->kind == i) {
            continue;
        }
        p = &D_00476DD0[i];
        if (!(p->unkBA0 & GAME(0x04000000, 0x20000000)) || o->unkCB0 != p->unkCB0) {
            continue;
        }
        if (p->act[1] == 0xB2) {
            GO_ON(o, p->act[1]);
            return 1;
        }
        if (p->unk54F != 8) {
            GO_ON(o, 0xB1);
            return 1;
        }
        return 0;
    }
    switch ((s8)func_0067E360(o->unkCB0, o)) {
    case 0:
        o->unkBA0 |= GAME(0x04000000, 0x20000000);
        GO_ON(o, 0xB2);
        return 1;
    case 1:
        GO_ON(o, 0xB0);
        return 1;
    case 2:
        GO_ON(o, 0xB1);
        return 1;
    case 3:
        GO_ON(o, 0xB1);
        return 1;
    case 4:
        GO_ON(o, 0xB1);
        return 1;
    }
    return 0;
}
#endif

/* What comes after 0x88 (nothing by itself). */
s32 func_005F5FE0(DrawObjFull *o) {
    return 0;
}

extern s16 D_006DC220[][4];
f32 func_001916E0(const f32 *a, const f32 *b);

/* 0x88: walks to the spot it was given (unkABC, heading unkAC8) and squares up there over 10
   frames (20 at half rate), then 0x89. */
void func_005FA230(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005FA230(DrawObjFull *o) {
    u8 k = o->unkAB9 == 0x18 ? 0 : 5;
    f32 n;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x32;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
        } else {
            func_0063C1B0(o, 0);
        }
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC220[k]);
        FIELD(o, Vec3, 0xC40) = *(Vec3 *)o->unk38;
        FIELD(o, s16, 0xC4E) = o->unk92;
        FIELD(o, s16, 0x12) = D_00306590.unkC == 0 ? 20 : 10;
        break;
    case 2:
        if (FIELD(o, s16, 0x12) != 0) {
            n = D_00306590.unkC == 0 ? 20 : 10;
            FIELD(o, s16, 0x12)--;
            func_00634420(o->unk38, &FIELD(o, f32, 0xC40), o->unkC34, n - FIELD(o, s16, 0x12), n);
            func_00634580(&o->unk92, &FIELD(o, s16, 0xC4E), &o->unkC4C, n - FIELD(o, s16, 0x12), n);
            NO_STEP(o);
            if (FIELD(o, s16, 0x12) == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                o->unk92 = o->unkC4C;
            }
        }
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        GO_ON(o, 0x89);
        break;
    case 4:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005FA230(DrawObjFull *o) {
    f32 temp_f20;
    f32 var_f13;
    s32 temp_v0;
    s32 var_v0;
    s32 temp_a0;

    if (o->unkAB9 == 0x18) {
        var_v0 = 0;
    } else {
        var_v0 = 5;
    }
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 4) {
        if (temp_a0 != 3) {
            if (temp_a0 != 2) {
                if (temp_a0 != 1) {
                    if (temp_a0 != 0) {
                        if (func_0063C1B0(o, 0U) != 0) {
                            o->act[2] = 1;
                        }
                    } else {
                        o->unk54F = 0x32;
                        o->unkD10[0] = 1;
                        func_00635920(o);
                        o->unk4E4[0] = 0.0f;
                        o->unk4E4[1] = 0.0f;
                        o->unk4E4[2] = 0.0f;
                        o->unkC34[0] = o->unkABC[0];
                        o->unkC34[2] = o->unkABC[2];
                        o->unkC34[1] = o->unk38[1];
                        o->unkC4C = (s16) o->unkAC8;
                        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
                            o->act[2] = 1;
                            return;
                        }
                        func_0063C1B0(o, 0U);
                    }
                } else {
                    o->act[2] = temp_a0 + 1;
                    func_0055C520((DrawObjFull *)o);
                    if (o->unkB9B == 2) {
                        var_f13 = -16.0f;
                    } else {
                        var_f13 = -8.0f;
                    }
                    func_005A4880(o, 0.0f, var_f13, D_006DC220[var_v0 & 0xFF & 0xFF]);
                    o->unkC40[0] = o->unk38[0];
                    o->unkC40[1] = o->unk38[1];
                    o->unkC40[2] = o->unk38[2];
                    o->unkC4E = o->unk92;
                    o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
                }
            } else {
                temp_v0 = o->unk12;
                if (temp_v0 != 0) {
                    o->unk12 = temp_v0 - 1;
                    temp_f20 = (f32) ((D_00306590.unkC == 0) ? 0x14 : 0xA);
                    func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - (f32) o->unk12, temp_f20);
                    func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - (f32) o->unk12, temp_f20);
                    o->unk4E4[0] = 0.0f;
                    o->unk4E4[1] = 0.0f;
                    o->unk4E4[2] = 0.0f;
                    if (o->unk12 == 0) {
                        o->unk38[0] = o->unkC34[0];
                        o->unk38[1] = o->unkC34[1];
                        o->unk38[2] = o->unkC34[2];
                        o->unk92 = o->unkC4C;
                    }
                }
                if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
                    o->act[2] += 1;
                }
            }
        } else {
            o->act[0] = 1;
            o->act[1] = 0x89;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1U);
        }
    } else {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif
#endif

/* Walking backwards when the pad says so (0xF80 bit 1). */
s32 func_0061EE90(DrawObjFull *o) {
    if (FIELD(o, s32, 0xF80) & 2) {
        o->act[0] = 1;
        o->act[1] = 9;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}

/* What a character walking backwards can start: the first of these that does (a player all of
   them, others only the second). */
s32 func_0061A690(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o) != 0) {
        return 1;
    }
    if (func_0061DF00(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EC50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EE90(o) != 0) {
        return 1;
    }
    return 0;
}

typedef struct {
    s16 v[4];
} Short4;

/* Puts o where unkABC / unkAC8 say, standing upright and still. */
void func_005F5320(DrawObjFull *o) {
    *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk90 = 0;
    o->unk92 = o->unkAC8;
    o->unk94 = 0;
    FIELD(o, Short4, 0xA0) = FIELD(o, Short4, 0x90);
    o->unk548 &= ~1;
    FIELD(o, s32, 0xB90) = 0;
    NO_STEP(o);
}

f32 func_001A42E0(f32 t, f32 v0, f32 t0, f32 out, f32 v1, f32 t1, f32 in);

/* The way from one place to another, step t of n: eased at both ends. */
#ifdef NON_MATCHING   /* saved addresses of the vectors' parts */
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n) {
    f32 v[3];
    f32 s;

    if (0.0f == n) {
        t = 1.0f;
    } else {
        t /= n;
    }
    s = func_001A42E0(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    v[0] = to[0] - from[0];
    v[1] = to[1] - from[1];
    v[2] = to[2] - from[2];
    s *= func_00191A70(func_00191690(v));
    func_00191750(v);
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
    pos[0] = from[0] + v[0];
    pos[1] = from[1] + v[1];
    pos[2] = from[2] + v[2];
}
#endif

/* The same for a heading (the short way round). */
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n) {
    f32 s;
    s16 d;

    if (0.0f == n) {
        t = 1.0f;
    } else {
        t /= n;
    }
    s = func_001A42E0(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    d = *to - *from;
    *h = *from + (s16)(d * s);
}

void func_005408B0(DrawObjFull *o);

/* 0x89: at the spot: its motion, once. */
void func_005FA590(DrawObjFull *o) {
    u8 k = o->unkAB9 == 0x18 ? 0 : 5;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    func_005408B0(o);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x32;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC220[k + 1]);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* After 0x89: 0x8A once the button (0xF80 bit 0) is let go. */
s32 func_005F5FF0(DrawObjFull *o) {
    if (!(FIELD(o, s32, 0xF80) & 1)) {
        GO_ON(o, 0x8A);
        return 1;
    }
    return 0;
}

void func_00540750(DrawObjFull *o);

/* 0x8A: opening it and going through (from the start again when func_00635970 says so). */
void func_005FA710(DrawObjFull *o) {
    u8 k = o->unkAB9 == 0x18 ? 0 : 5;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x32;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_00540750(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC220[k + 2]);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}

/* What comes after 0x8A (nothing by itself). */
s32 func_005F6040(DrawObjFull *o) {
    return 0;
}

/* (nothing) */
void func_00683D40(DrawObjFull *o, u8 id) {
}

/* 0x26-0x29, 0x69, 0x6A: using or examining what's at the spot it was given: walks up to it, plays
   the motion, and at the right moment 0x28 and 0x29 set off what it is (func_00540260). */
void func_0063ECD0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0063ECD0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
        func_0063C1B0(o, 1);
        break;
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x69:
            case 0x6A:
                o->unk54F = 0x39;
                break;
            case 0x28:
            case 0x29:
                o->unk54F = 0x3A;
                break;
            default:
                o->unk54F = 0xA;
                break;
            }
        }
        break;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        if (o->unk520 == 0x201C || o->unk520 == 0x201B) {
            func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, -10.0f);
        } else {
            func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, 2.0f);
        }
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (func_00543460(o, 0, D_006E78F0[o->unkAB9].frame[(u8)o->unkB99], o->unkBA8) != 0) {
                func_00683D40(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (func_00543460(o, 0, D_006E78F0[o->unkAB9].frame[(u8)o->unkB99], o->unkBA8) != 0) {
                func_00540260(o, o->unkABB);
                o->act[2] = 4;
            }
            break;
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            TAKE_STOP(o);
        }
        break;
    case 4:
        o->unk31[1] = 0;
        if (func_0055C030(o, o->unkBA8) > 0) {
            TAKE_STOP(o);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E78F4[];

void func_0063ECD0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
        break;
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 2;
            switch (o->act[1]) {
            case 0x6A:
            case 0x69:
                o->unk54F = 0x39;
                return;
            case 0x28:
            case 0x29:
                o->unk54F = 0x3A;
                return;
            default:
                o->unk54F = 0xA;
                return;
            }
        } else {
        }
        break;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        if ((o->unk520 != 0x201C) && (o->unk520 != 0x201B)) {
            func_005A4490(o, (s32)FIELD(((u8 *)D_006E78F0 + (o->unkAB9 * 0x10)), s16, 0), 0.0f, 2.0f);
            return;
        }
        func_005A4490(o, (s32)FIELD(((u8 *)D_006E78F0 + (o->unkAB9 * 0x10)), s16, 0), 0.0f, -10.0f);
        break;
    case 3:
        switch (o->act[1]) {
        case 0x26:
        case 0x27:
            if (func_00543460(o, 0, FIELD((((u8)o->unkB99 * 4) + (D_006E78F4 + (o->unkAB9 * 0x10))), f32, 0), o->unkBA8) != 0) {
block_33:
                o->act[2] = 4;
            }
            break;
        case 0x28:
        case 0x29:
            if (func_00543460(o, 0, FIELD((((u8)o->unkB99 * 4) + (D_006E78F4 + (o->unkAB9 * 0x10))), f32, 0), o->unkBA8) != 0) {
                func_00540260((DrawObjFull *)o, (u8)o->unkABB);
                goto block_33;
            }
            break;
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
            break;
        }
        break;
    case 4:
        o->unk31[1] = 0;
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
        }
        break;
    }
}
#endif
#endif

/* Way 6: a step first (func_0061D7A0), then as it is until it stands (0 or 0x34). */
void func_0058CE70(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        func_0061D7A0(o, 1);
        func_00639DF0(o);
    case 2:
        func_00639DF0(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 3:
        func_00639DF0(o);
        break;
    }
}

/* Way 2: the same running (action 6). */
void func_0058C880(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (func_006343D0(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        func_0058C4C0(o, 1);
        func_00639DF0(o);
        break;
    }
}

/* Way 7: backwards away from 0xFDC: turns its back's way first (the steps of way 1 the other way round). */
void func_0058CF40(DrawObjFull *o) {
    u8 old = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 3;
            o->act[1] = 0x15;
            break;
        case 1:
            o->wayStep = 2;
            o->act[1] = 2;
            break;
        case 2:
            o->wayStep = 2;
            o->act[1] = 1;
            break;
        case 0x15:
            o->wayStep = 4;
            o->act[1] = 9;
            break;
        }
        if (o->act[1] != old) {
            o->act[3] = 0;
            o->act[2] = 0;
            func_00639DF0(o);
        }
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DAB0(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->act[1] = 0x15;
            break;
        case 1:
            o->act[1] = 2;
            break;
        case 2:
            o->act[1] = 1;
            break;
        case 0x15:
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
            o->wayStep = 4;
            break;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (func_006343D0(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        func_0058C4C0(o, 2);
        func_00639DF0(o);
        break;
    }
}

void func_00823340(DrawObjFull *obj, u16 v);
void func_0082A690(DrawObjFull *obj, u16 v);

/* Puts o at pos, standing. */
void func_00637BD0(DrawObjFull *o, f32 *pos) {
    *(Vec3 *)o->unk38 = *(Vec3 *)pos;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    o->unk4E4[0] = 0;
    o->unk4E4[1] = 0;
    o->unk4E4[2] = 0;
    if (o->type == 0 && FIELD(o, u8, 0xFF0) != 0) {
        func_00823340(o, 0);
        func_0082A690(o, 0);
    }
}

void func_006383C0(DrawObjFull *o) {
    o->unkBA0 &= ~GAME(0x200000, 0x8000000);
}

/* (a step that does nothing) */
void func_00639DE0(DrawObjFull *o) {
}

/* Ways 4, 5: action 0xF, 0x10 until within 50 of 0xFDC (func_00634380). */
f32 func_00634380(DrawObjFull *o, f32 *pos);
#define WAY_ACTION(func, k) \
void func(DrawObjFull *o) { \
    switch (o->wayStep) { \
    case 0: \
        o->wayStep++; \
    case 1: \
        o->wayStep++; \
        if (o->act[1] == k) { \
            break; \
        } \
        o->act[0] = 1; \
        o->act[1] = k; \
        o->act[3] = 0; \
        o->act[2] = 0; \
    case 2: \
        func_00639DF0(o); \
        if (func_00634380(o, o->unkFDC) < 50.0f) { \
            o->unkFCC = 0; \
            o->wayStep++; \
        } \
        break; \
    case 3: \
        func_00639DF0(o); \
        break; \
    } \
}

WAY_ACTION(func_0058CCB0, 0xF)
WAY_ACTION(func_0058CD90, 0x10)

/* Way 3: turns to heading unkFF4, stands, and goes through the door there (func_0061DE60). */
void func_0058CA60(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0058CA60(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x800);
        o->act[3] = 0;
        o->act[2] = 0;
        switch (o->act[1]) {
        case 3:
            switch (o->unk54F) {
            case 0x1A:
                o->act[0] = 1;
                o->act[1] = 0x34;
                o->act[3] = 0;
                o->act[2] = 0;
                o->wayStep = 4;
                break;
            default:
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[3] = 0;
                o->act[2] = 0;
                o->wayStep = 2;
                break;
            }
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        func_00639DF0(o);
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s16)o->unkFF4, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
            o->unk92 = o->unkFF4;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 2;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (func_0061DE60(o)) {
            o->wayStep++;
        }
        func_00639DF0(o);
        break;
    case 5:
        o->wayStep++;
        if (FIELD(o, u8, 0xABA) != 0) {
            FIELD(o, s16, 0x115E) = 1;
        }
    case 6:
        func_00639DF0(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 7:
        func_00639DF0(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0058CA60(DrawObjFull *o) {
    u8 temp_a2;
    u8 temp_a2_2;

    u8 var_v0;

    temp_a2 = o->wayStep;
    switch (temp_a2) {
    case 0:
        o->wayStep = temp_a2 + 1;
    case 1:
        o->wayStep += 1;
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x800);
        o->act[3] = 0;
        o->act[2] = 0;
        temp_a2_2 = 0 & 0xFF;
        switch (o->act[1]) {
        case 3:
            if (o->unk54F != 0x1A) {
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[3] = 0;
                o->act[2] = temp_a2_2;
                o->wayStep = 2;
            } else {
                o->act[0] = 1;
                o->act[1] = 0x34;
                o->act[3] = 0;
                var_v0 = 4;
                o->act[2] = temp_a2_2;
block_15:
                o->wayStep = var_v0;
            }
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            var_v0 = 3;
            goto block_15;
        }
        func_00639DF0(o);
        break;
    case 2:
        func_00639DF0(o);
        o->act[0] = 1;
        o->act[1] = func_0058DB50(o, (s32)(s16)o->unkFF8, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
            o->unk92 = (s16)o->unkFF8;
            break;
        }
        break;
    case 3:
        func_00639DF0(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 2;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
            break;
        }
        break;
    case 4:
        if (func_0061DE60(o) != 0) {
            o->wayStep += 1;
        }
        func_00639DF0(o);
        break;
    case 5:
        o->wayStep = temp_a2 + 1;
        if (o->unkABA != 0) {
            FIELD(o, s16, 0x1172) = 1;
        }
    case 6:
        func_00639DF0(o);
        if ((o->act[1] != 0x34) && (o->act[1] != 0)) {
            return;
        }
        o->wayStep += 1;
        o->unkFCC = 0;
        break;
    case 7:
        func_00639DF0(o);
        break;
    }
}
#endif
#endif

extern s16 D_0023BF0C;
s32 func_001AF510(void);
void *memset(void *p, s32 c, u32 n);

/* An NPC's update in a scene. */
#ifndef VERSION_F2
void func_00638790(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->unk190 = 0x1FFFF;
    FIELD(o, s32, 0x194) = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    FIELD(o, u8, 0xB9E) = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    if (D_0048BF60.unk28 == 0) {
        o->unk553 = 1;
    }
    if (func_001AF510() == 1) {
        if (o->type == 0 && o->kind != D_0048BF60.unk1D) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    func_006399A0(o);
    func_0062CA30(o);
    func_0062CB30(o);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00638790(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->unk190 = 0x1FFFF;
    FIELD(o, s32, 0x194) = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    o->unkB9D[1] = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    if (D_0048BF60.unk28 == 0) {
        o->unk553 = 1;
    }
    o->unkCAA[3] = 0;
    o->unkFAB = 0;
    if (func_001AF510() == 1) {
        if ((o->type == 0) && (o->kind != D_0048BF60.unk1D)) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    func_006399A0(o);
    func_0062CA30((DrawObjFull *)o);
    func_0062CB30(o);
}
#endif

/* Breathing in a scene: in (0), held (1) or out (2), with left of unkC50's frames to go. */
void func_005A6460(DrawObjFull *o, s32 left, u8 phase);
#ifdef NON_MATCHING   /* conversions of the timer */
void func_005A6460(DrawObjFull *o, s32 left, u8 phase) {
    BreathKey *k;
    ModelBones *b;

    if (o->unk54D != 0 || D_0048BF88[0] == 0) {
        return;
    }
    if ((u8)o->unkB99) {
        k = D_006D75D0;
    } else {
        k = D_006D75A0;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    switch (phase) {
    case 0:
        FIELD(b->unk60, f32, 0x74) =
            k[0].val + (k[1].val - k[0].val) / (f32)o->unkC50 * ((f32)o->unkC50 - (f32)left);
        break;
    case 1:
        FIELD(b->unk60, f32, 0x74) = k[1].val;
        break;
    case 2:
        FIELD(b->unk60, f32, 0x74) =
            k[1].val + (k[0].val - k[1].val) / (f32)o->unkC50 * ((f32)o->unkC50 - (f32)left);
        break;
    }
    FIELD(b->unk68, f32, 0x74) = FIELD(b->unk60, f32, 0x74);
}
#endif

void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
f32 func_006826A0(void *keys, s32 frame, s32 n, s32 *end);

/* The matrix of a held weapon's moving part at a frame of its motion: six channels, keys and how many each. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0055D070(void *a, void *b, f32 frame) {
    f32 v[6];
    s32 end = 0;
    s32 at;
    s32 i;
    Mat44 *m = (Mat44 *)((u8 *)a + 0x180);
    s32 *ch = b;

    func_0018F7C0((f32 *)m);
    at = frame;
    for (i = 0; i < 6; i++) {
        v[i] = 0.0f;
        if (ch[i * 2] != 0 && ch[i * 2 + 1] != 0) {
            v[i] = func_006826A0((void *)ch[i * 2], at, ch[i * 2 + 1], &end);
        }
    }
    func_0018FCA0(v[3], v[4], v[5], (f32 *)m);
    func_0018FA30(v[0], v[1], v[2], (f32 *)m);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0055D070(void *a, void *b, f32 frame_) {
    u8 frame[0x90];
    s32 temp_a2;
    s32 var_s1;
    s32 var_v1;
    u8 *temp_a0;
    u8 *temp_v0;

    u8 *temp_v1;

    FIELD(frame, s32, 0x8C) = 0;
    if (a == NULL) {
        return;
    }
    func_0018F7C0((f32 *)((u8 *)(u8 *)a + 0x180));
    var_s1 = 0;
    var_v1 = 0 * 4;
    do {
        temp_v1 = (u8 *)(var_v1 + (s32)frame);
        temp_v0 = (u8 *)(u8 *)b + (var_s1 * 8);
        FIELD(temp_v1, f32, 0x70) = 0.0f;
        temp_a0 = FIELD(temp_v0, u8 *, 0);
        if (temp_a0 != NULL) {
            temp_a2 = FIELD(temp_v0, s32, 4);
            if (temp_a2 != 0) {
                FIELD(temp_v1, f32, 0x70) = func_006826A0(temp_a0, (s32)frame_, temp_a2, (s32 *)(frame + 0x8C));
            }
        }
        var_s1 += 1;
        var_v1 = var_s1 * 4;
    } while (var_s1 < 6);
    func_0018FCA0(FIELD(frame, f32, 0x7C), FIELD(frame, f32, 0x80), FIELD(frame, f32, 0x84), (f32 *)((Mat44 *)((u8 *)(u8 *)a + 0x180)));
    func_0018FA30(FIELD(frame, f32, 0x70), FIELD(frame, f32, 0x74), FIELD(frame, f32, 0x78), (f32 *)((u8 *)(u8 *)a + 0x180));
}
#endif
#endif

/* The pending hit of o is over (online: told to the others). */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0061DF90(DrawObjFull *o, s32 k) {
    if (func_001AF510() == 1 && o->type == 0) {
        o->unkC64 = 2;
        o->unkC65 = 2;
        o->unkC66 = func_00635120((DrawObjFull *)k);
        func_0064C620(o, 8);
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = func_00635120((DrawObjFull *)k);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0061DF90(DrawObjFull *o, s32 k) {
    if (func_001AF510() == 1) {
        if (o->type != 1) {
            if (o->type == 0) {
                o->unkC64 = 2;
                o->unkC65 = 2;
                o->unkC66 = func_00635120((DrawObjFull *) k);
                func_0064C620(o, 8);
            }
        }
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = func_00635120((DrawObjFull *) k);
}
#endif
#endif

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void func_0018F7C0(f32 *m);
s32 func_001AF540(DrawObjFull *o);
#endif

/* GAME.BIN: the per-frame update of one enemy kind: bookkeeping around its state handler
   (D_006E49E0, by action). */

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

extern void (*D_006E49E0[])(Thing *t);
extern u8 D_006E4C78[];
extern EnemySet D_0071A030[];

void func_00579A40(Thing *t, void *target);
s32 func_00678750(Thing *t, s32 n);
void func_006782F0(Thing *t);
void func_00576690(Thing *t, s8 n);
f32 func_005E5B40(f32 *p, u8 *kind, s32 want);
void func_0067A960(Thing *t);
void func_005516D0(Thing *t);
void func_0062CA30(Thing *t);
void func_005A9CC0(Thing *t, s32 a, s32 b);

/* An enemy's request (2, 7) for this frame, unless 0x54A bit 2 says not. */
void func_006031B0(Thing *t);
#ifdef NON_MATCHING   /* an unfilled delay slot */
void func_006031B0(Thing *t) {
    if (!(t->unk54A & 4)) {
        func_005A9CC0(t, 2, 7);
    }
}
#endif
void func_00577870(Thing *t, void *defs, void *ks);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);

/* A push's rotation (its first three s16) into the matrix of block part of t's model. */
void func_0055C450(Thing *t, u8 part, void *p) {
    s16 *r = p;

    func_00340210(r[0], r[1], r[2], (f32 *)(((u8 **)t->model->unk820)[part] + 0x40));
}

/* Applies t's two pushes; they last only one frame unless 0xD45 is set. */
void func_006798F0(Thing *t) {
    if (t->pushA.v != 0) {
        func_0055C450(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        func_0055C450(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD45 == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}
void func_00576A70(Thing *t, s32 mode);
extern s8 *D_0023AD30[2];

/* func_00576A70 with mode 2 for types 0 and 8 with 0xBA7 set, 1 for type 1 where D_0023AD30
   allows its scenario (none otherwise), else 0. */
void func_00664570(Thing *t) {
    if ((t->unk4 == 0 || t->unk4 == 8) && t->unkBA7 != 0) {
        func_00576A70(t, 2);
        return;
    }
    if (t->unk4 == 1) {
        if (D_0023AD30[t->unkBAC[3]][t->scenario] >= 0) {
            func_00576A70(t, 1);
        }
    } else {
        func_00576A70(t, 0);
    }
}

/* Counts unkC2E down on every other frame, to 0. */
void func_0060EB00(Thing *t) {
    if (t->unkC2E != 0 && (D_0048BF60.unk18 & 1)) {
        t->unkC2E--;
        if (t->unkC2E <= 0) {
            t->unkC2E = 0;
        }
    }
}

#ifndef VERSION_F2
void func_00664290(Thing *t) {
    f32 p[3];
    u8 kind;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_00678750(t, 0) != 0) {
        func_006782F0(t);
        if (t->unkB9C == 0) {
            func_00576690(t, t->unk4 == 6 ? 0x2D : 0x2A);
        }
    }
    *(Vec3f *)p = *(Vec3f *)t->pos;
    p[1] += 200.0f;
    func_005E5B40(p, &kind, 0x81);
    if (kind == 0x81) {
        t->unkD7D = 1;
    } else {
        t->unkD7D = 0;
    }
    func_0067A960(t);
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0 || ((t->unkB9B & 1) && t->unkBAC[2] != 0)) {
        t->unkC94 |= 1;
        if (t->hp > 0) {
            t->unkC94 &= ~0x200;
        } else {
            t->unkC94 |= 0x200;
        }
    } else {
        t->unkC94 &= ~1;
        t->unkC94 &= ~0x200;
    }
    t->unkC94 &= ~0x908;
    if (t->unk4 == 6) {
        t->unkC94 |= 0x10;
    }
    D_006E49E0[t->act[0]](t);
    if (t->visible == 1) {
        func_005516D0(t);
    }
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006E4C78, t->unkD1C);
    func_006798F0(t);
    func_00576690(t, t->unkC36);
    func_00664570(t);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 0x11) &&
        D_00306590.unk1C != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A052[];
void F2_func_00674F70(Thing *arg0);
void F2_func_00688440(void *arg0, s32 arg1);

void func_00664290(Thing *t) {
    u8 frame[0x30];
    Vec3 v;

    s32 var_v0_2;

    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if ((t->unk13F != 0) && (func_00678750(t, 0) != 0)) {
        func_006782F0(t);
        if (t->unkB9C == 0) {
            func_00576690(t, (s32)(s8)((t->unk4 == 6) ? 0x2D : 0x2A));
        }
    }
    FIELD(&v.x, f32, 0) = t->pos[0];
    FIELD(&v.x, f32, 4) = (f32)t->pos[1];
    FIELD(&v.x, f32, 8) = (f32)t->pos[2];
    v.y += 200.0f;
    func_005E5B40(&v.x, (frame + 0x2F), 0x81);
    if ((FIELD(frame, u8, 0x2F) == 0x81) && (t->unk174 == 2)) {
        t->unkD7D = 1;
    } else {
        t->unkD7D = 0;
    }
    func_0067A960(t);
    t->unkC29 = t->unkBA3;
    if ((t->hp <= 0) || ((t->unkB9B & 1) && (t->unkBAC[2] != 0))) {
        t->unkC94 |= 1;
        if (t->hp > 0) {
            var_v0_2 = t->unkC94 & ~0x200;
        } else {
            var_v0_2 = t->unkC94 | 0x200;
        }
    } else {
        t->unkC94 &= ~1;
        var_v0_2 = t->unkC94 & ~0x200;
    }
    t->unkC94 = var_v0_2;
    t->unkC94 &= ~0x908;
    if (t->unk4 == 6) {
        t->unkC94 |= 0x10;
    }
    ((s16 (*)(Thing *)) D_006E49E0[t->act[0]])(t);
    if (t->visible == 1) {
        func_005516D0((Thing *)t);
    }
    if (t->act[0] == 1) {
        F2_func_00688440(t, 1);
    } else {
        F2_func_00688440(t, 0);
    }
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006E4C78, t->unkD1C);
    func_006798F0(t);
    func_00576690(t, (s32)t->unkC36);
    F2_func_00674F70(t);
    if ((t->act[0] != 0) && ((t->act[0] != 5) || (t->act[1] != 0x11)) && (D_00306590.unk1C != FIELD((D_0071A052 + (t->set * 0x60)), u8, 0))) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}
#endif

s32 func_0060EF30(Thing *t);
s32 func_0067A830(Thing *t);
void func_00577CA0(Thing *t, u8 motion);
void func_0067A370(Thing *t, s8 n);

/* While its enemy set is flagged (0x8) to wither: a thing standing (action 1, or 2 at step 7)
   loses 5 hp a frame and, when that would kill it (and func_0060EF30 allows), goes down. */
#ifdef NON_MATCHING   /* branch layout around the hp checks */
#ifndef VERSION_F2
void func_0067A960(Thing *t) {
    s32 die = 0;
    u8 m;

    if (D_0071A030[t->set].unk45 & 8) {
        if (t->act[0] == 1 || (t->act[0] == 2 && t->act[1] == 7)) {
            if (t->hp != 0x7FFF) {
                if (t->hp > 0) {
                    t->hp -= 5;
                    if (t->hp <= 0) {
                        if (func_0060EF30(t)) {
                            die = 1;
                        } else {
                            die = 0;
                            t->hp = 1;
                        }
                    }
                    if (die) {
                        if (t->unk4 == 6) {
                            t->act[1] = 6;
                            m = 8;
                            t->unkBA3 = 2;
                        } else if (t->unk4 == 9) {
                            m = 9;
                            t->act[1] = 8;
                            t->unkBA3 = 1;
                        } else {
                            t->act[1] = 2;
                            t->unkBA3 = 1;
                            if (func_0067A830(t)) {
                                m = 0xB;
                            } else {
                                m = 2;
                            }
                        }
                        func_00577CA0(t, m);
                        D_0071A030[t->set].unk45 = 1;
                        t->act[0] = 3;
                        t->act[2] = 0;
                        t->act[3] = 0;
                        func_006782F0(t);
                        func_0067A370(t, 1);
                    }
                }
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

void func_0067A960(Thing *t) {
    s16 temp_a0_2;
    s32 var_a2;

    u8 var_a1;

    var_a2 = 0;
    if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 8) {
        switch (t->act[0]) {
        case 2:
            if (t->act[1] != 7) {
                return;
            }
        case 1:
            temp_a0_2 = t->hp;
            if (temp_a0_2 != 0x7FFF) {
                if (temp_a0_2 <= 0) {
                    return;
                }
                t->hp = temp_a0_2 - 5;
                if ((temp_a0_2 > 0) && (t->hp <= 0)) {
                    if (func_0060EF30(t) != 0) {
                        var_a2 = 1;
                    } else {
                        var_a2 = 0;
                        t->hp = 1;
                    }
                }
                if (var_a2 != 0) {
                    if (t->unk4 == 6) {
                        t->act[1] = 7;
                        var_a1 = 8;
                        t->unkBA3 = 2;
                    } else if (t->unk4 == 9) {
                        t->act[1] = 9;
                        var_a1 = 9 & 0xFF;
                        t->unkBA3 = 1;
                    } else {
                        t->act[1] = 2;
                        t->unkBA3 = 1;
                        var_a1 = 2;
                        if (func_0067A830(t) != 0) {
                            var_a1 = 0xB;
                        }
                    }
                    func_00577CA0(t, var_a1);
                    FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
                    t->act[0] = 3;
                    t->act[2] = 0;
                    t->act[3] = 0;
                    func_006782F0(t);
                    func_0067A370(t, 1);
                }
            }
            break;
        }
    }
}
#endif
#endif

extern f32 D_00239E7C;          /* -9.8 */
extern void *D_006E0450[6];
extern void *D_006DFD48[3];
extern Vec4f **D_006F4C84[];
extern u8 D_006E4CA0[];
extern u8 D_006E4CC0[];

void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

/* Whether t's variant is flagged (unk5) as a second form. */
s32 func_006798B0(Thing *t) {
    return D_00357500[t->kind].defs[t->def].unk5 == 1;
}
s32 func_001AF4D0(void);
void func_005AF010(Thing *t, s32 n);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00554600(Thing *t, s32 n);
void func_00677CA0(Thing *t);
void *memset(void *p, s32 c, u32 n);

/* Action 0: sets the thing up (its gravity, motion set and first action) when it appears. */
void func_00664600(Thing *t);
#ifdef NON_MATCHING   /* the 0xF..0x11 test (a switch range check in the original, uses at) */
#ifndef VERSION_F2
void func_00664600(Thing *t) {
    u8 k;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC37 = 0;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    switch (t->def) {
    case 0x50:
        t->unkAA8 = D_00239E7C;
        break;
    case 0x51:
        t->unkAA8 = -7.5f;
        break;
    case 0x55:
        t->unkAA8 = -2.25f;
        break;
    }
    t->unkC94 |= 0x201;
    t->unkD45 = 0;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    if (func_006798B0(t)) {
        if (t->unk4 == 9) {
            if (func_001AF4D0() == 1) {
                t->unk1A8 = D_006E0450[5];
            } else {
                t->unk1A8 = D_006E0450[3];
            }
            t->unk1D8 = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else {
            t->unk1A8 = D_006E0450[1];
            t->unk1D8 = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 1;
        t->unkD55 = 0xE;
        t->unk552 = 0xE;
        t->unk551 = 8;
        t->pushA.arg = 3;
        t->pushB.arg = 8;
    } else {
        if (t->unk4 == 6) {
            t->unk1A8 = D_006E0450[0];
            t->unk1D8 = D_006DFD48[2];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else if (t->unk4 == 9) {
            if (func_001AF4D0() == 1) {
                t->unk1A8 = D_006E0450[4];
            } else {
                t->unk1A8 = D_006E0450[2];
            }
            t->unk1D8 = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][1];
        } else {
            t->unk1A8 = D_006E0450[0];
            t->unk1D8 = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 0;
        t->unkD55 = 0x15;
        t->unk551 = 0xA;
        t->unk552 = 0x15;
        t->unkBA8 = 0x18;
        t->pushA.arg = 3;
        t->pushB.arg = 0xA;
    }
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    func_005AF010(t, 3);
    if (D_00306590.unk1C != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        func_00679370(t, 0, 0);
        return;
    }
    if (D_0071A030[t->set].unk45 & 3) {
        func_00678E60(t, D_006E4CA0[t->unkB9E], 0);
        if (D_0071A030[t->set].unk45 & 1) {
            t->act[2] = 5;
            t->hp = 0;
        } else {
            t->act[2] = 6;
        }
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[3] = 0;
        goto done;
    }
    if (t->unk4 == 0x63) {
        t->unk4 = 0;
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    } else if ((k = t->unkC2B) != 0) {
        func_00678E60(t, D_006E4CC0[k], 0);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        if ((u32)(t->unkC2B - 0xF) < 2 || t->unkC2B == 0x11) {
            t->visible = 0;
        }
        return;
    } else {
        func_00678E60(t, 0, 0);
        if (D_0071A030[t->set].unk45 & 8) {
            func_00554600(t, 3);
        }
        t->unkBA3 = 0;
        if (t->unk4 == 6) {
            func_00677CA0(t);
            return;
        }
        if (t->unk4 == 9) {
            func_00678E60(t, 0x33, 0);
            t->act[0] = 1;
            t->act[1] = 0x19;
            t->act[2] = 0;
            t->act[3] = 0;
            t->unkBA3 = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
    }
    func_006782F0(t);
done:
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_006DFD4C;
extern s32 D_006DFD50;
extern s32 D_006E0454;
extern s32 D_006E0458;
extern s32 D_006E045C;
extern s32 D_006E0460;
extern s32 D_006E0464;
extern u8 D_0071A075[];
extern u8 F2_D_007267F0[];

void func_00664600(Thing *t) {
    Vec4f *temp_v0;
    Vec4f *temp_v0_2;
    Vec4f *temp_v0_3;
    Vec4f *temp_v0_5;
    f32 var_v0;
    s32 temp_a0;
    s32 var_v0_2;
    s32 var_v0_3;
    u8 temp_v1_2;

    u8 *temp_v0_4;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC37 = 0;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    var_v0 = -2.25f;
    if (t->def != 0x55) {
        var_v0 = -7.5f;
        switch (t->def) {
        case 0x50:
            t->unkAA8 = D_00239E7C;
            break;
        case 0x51:
            goto block_8;
        }
    } else {
block_8:
        t->unkAA8 = var_v0;
    }
    t->unkC94 |= 0x201;
    t->unkD45 = 0;
    t->unkC9A = -1;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    if (func_006798B0(t) != 0) {
        if (t->unk4 == 9) {
            if (func_001AF4D0() == 1) {
                var_v0_2 = D_006E0464;
            } else {
                var_v0_2 = D_006E045C;
            }
            t->unk1A8 = (u8 *) var_v0_2;
            t->unk1D8 = (u8 *) D_006DFD4C;
            temp_v0 = FIELD(*D_006F4C84, Vec4f *, 0);
            t->unkC70.v[0] = temp_v0->v[0];
            t->unkC70.v[1] = temp_v0->v[1];
            t->unkC70.v[2] = temp_v0->v[2];
            t->unkC70.v[3] = temp_v0->v[3];
            t->unk1AC.v[0] = t->unkC70.v[0];
            t->unk1AC.v[1] = t->unkC70.v[1];
            t->unk1AC.v[2] = t->unkC70.v[2];
            t->unk1AC.v[3] = t->unkC70.v[3];
            t->unk1BC.v[0] = t->unk1AC.v[0];
            t->unk1BC.v[1] = t->unk1AC.v[1];
            t->unk1BC.v[2] = t->unk1AC.v[2];
        } else {
            t->unk1A8 = (u8 *) D_006E0454;
            t->unk1D8 = (u8 *) D_006DFD4C;
            temp_v0_2 = FIELD(*D_006F4C84, Vec4f *, 0);
            t->unkC70.v[0] = temp_v0_2->v[0];
            t->unkC70.v[1] = temp_v0_2->v[1];
            t->unkC70.v[2] = temp_v0_2->v[2];
            t->unkC70.v[3] = temp_v0_2->v[3];
            t->unk1AC.v[0] = t->unkC70.v[0];
            t->unk1AC.v[1] = t->unkC70.v[1];
            t->unk1AC.v[2] = t->unkC70.v[2];
            t->unk1AC.v[3] = t->unkC70.v[3];
            t->unk1BC.v[0] = t->unk1AC.v[0];
            t->unk1BC.v[1] = t->unk1AC.v[1];
            t->unk1BC.v[2] = t->unk1AC.v[2];
        }
        t->unk1BC.v[3] = t->unk1AC.v[3];
        t->unkB9B = 1;
        t->unkD55 = 0xE;
        t->unk552 = 0xE;
        t->unk551 = 8;
        t->pushA.arg = 3;
        t->pushB.arg = 8;
    } else {
        temp_v1_2 = t->unk4;
        if (temp_v1_2 == 6) {
            t->unk1A8 = *D_006E0450;
            t->unk1D8 = (u8 *) D_006DFD50;
            temp_v0_3 = FIELD(*D_006F4C84, Vec4f *, 0);
            t->unkC70.v[0] = temp_v0_3->v[0];
            t->unkC70.v[1] = temp_v0_3->v[1];
            t->unkC70.v[2] = temp_v0_3->v[2];
            t->unkC70.v[3] = temp_v0_3->v[3];
            t->unk1AC.v[0] = t->unkC70.v[0];
            t->unk1AC.v[1] = t->unkC70.v[1];
            t->unk1AC.v[2] = t->unkC70.v[2];
            t->unk1AC.v[3] = t->unkC70.v[3];
            t->unk1BC.v[0] = t->unk1AC.v[0];
            t->unk1BC.v[1] = t->unk1AC.v[1];
            t->unk1BC.v[2] = t->unk1AC.v[2];
        } else if (temp_v1_2 == 9) {
            if (func_001AF4D0() == 1) {
                var_v0_3 = D_006E0460;
            } else {
                var_v0_3 = D_006E0458;
            }
            t->unk1A8 = (u8 *) var_v0_3;
            t->unk1D8 = *D_006DFD48;
            temp_v0_4 = FIELD(*D_006F4C84, u8 *, 4);
            t->unkC70.v[0] = FIELD(temp_v0_4, f32, 0);
            t->unkC70.v[1] = FIELD(temp_v0_4, f32, 4);
            t->unkC70.v[2] = FIELD(temp_v0_4, f32, 8);
            t->unkC70.v[3] = FIELD(temp_v0_4, f32, 0xC);
            t->unk1AC.v[0] = t->unkC70.v[0];
            t->unk1AC.v[1] = t->unkC70.v[1];
            t->unk1AC.v[2] = t->unkC70.v[2];
            t->unk1AC.v[3] = t->unkC70.v[3];
            t->unk1BC.v[0] = t->unk1AC.v[0];
            t->unk1BC.v[1] = t->unk1AC.v[1];
            t->unk1BC.v[2] = t->unk1AC.v[2];
        } else {
            t->unk1A8 = *D_006E0450;
            t->unk1D8 = *D_006DFD48;
            temp_v0_5 = FIELD(*D_006F4C84, Vec4f *, 0);
            t->unkC70.v[0] = temp_v0_5->v[0];
            t->unkC70.v[1] = temp_v0_5->v[1];
            t->unkC70.v[2] = temp_v0_5->v[2];
            t->unkC70.v[3] = temp_v0_5->v[3];
            t->unk1AC.v[0] = t->unkC70.v[0];
            t->unk1AC.v[1] = t->unkC70.v[1];
            t->unk1AC.v[2] = t->unkC70.v[2];
            t->unk1AC.v[3] = t->unkC70.v[3];
            t->unk1BC.v[0] = t->unk1AC.v[0];
            t->unk1BC.v[1] = t->unk1AC.v[1];
            t->unk1BC.v[2] = t->unk1AC.v[2];
        }
        t->unk1BC.v[3] = t->unk1AC.v[3];
        t->unkB9B = 0;
        t->unkD55 = 0x15;
        t->unk551 = 0xA;
        t->unk552 = 0x15;
        t->unkBA8 = 0x18;
        t->pushA.arg = 3;
        t->pushB.arg = 0xA;
    }
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    func_005AF010(t, 3);
    temp_a0 = t->set * 0x60;
    if (D_00306590.unk1C != FIELD((D_0071A052 + temp_a0), u8, 0)) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        func_00679370(t, 0, 0);
        return;
    }
    if (FIELD((D_0071A075 + temp_a0), u8, 0) & 3) {
        func_00678E60(t, (s32)D_006E4CA0[t->unkB9E], 0);
        if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 1) {
            t->act[2] = 5;
            t->hp = 0;
        } else {
            t->act[2] = 6;
        }
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[3] = 0;
        goto block_50;
    }
    if (t->unkC2B != 0) {
        t->unk54A = 5;
        func_00678E60(t, (s32)F2_D_007267F0[t->unkC2B], 0);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        if (((u32)(t->unkC2B - 0xF) < 2) || (t->unkC2B == 0x11)) {
            t->visible = 0;
        }
    } else {
        func_00678E60(t, 0, 0);
        if (FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 8) {
            func_00554600(t, 3);
        }
        t->unkBA3 = 0;
        if (t->unk4 == 6) {
            func_00677CA0(t);
            return;
        }
        if (t->unk4 == 9) {
            func_00678E60(t, 0x13, 0);
            t->act[0] = 1;
            t->act[1] = 0x19;
            t->act[2] = 0;
            t->act[3] = 0;
            t->unkBA3 = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        func_006782F0(t);
block_50:
        func_0067A370(t, 0);
    }
}
#endif
#endif

extern void (*D_006E4B60[])(Thing *t);

/* State 5 of D_006E49E0's kind: by its step (D_006E4B60), then flags 0x100. */
void func_0066F600(Thing *t) {
    D_006E4B60[t->act[1]](t);
    t->unkC94 |= 0x100;
}

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

extern u32 D_0048AD90[];        /* the event flags */
extern Vec3f D_006E5670;        /* a step forward */
extern f32 D_00239E18;          /* 2 pi */
u16 func_001ADEF0(s32 n);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_00191590(f32 *v, f32 angle);

/* An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles
   (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or,
   in step 2, walks out of view); with the flag already set it stays hidden. */
void func_00672060(Thing *t);
#ifdef NON_MATCHING   /* the event flag tests (the original masks the flag number first) */
#ifndef VERSION_F2
void func_00672060(Thing *t) {
    Vec3f d;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC82 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        if (t->unkBAC[5] != 0 && BIT(D_0048AD90, t->unkBAC[5])) {
            t->act[2] = 3;
            t->visible = 0;
            break;
        }
        t->act[2]++;
        if ((t->unkCC = (f32)(u32)t->unkBAC[6] / 10.0f) <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        func_00679280(t, 0x58, 0, (func_001ADEF0(1) & 0xFFFF) % 80);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, t->unkD0);
        if (t->unkBAC[5] != 0 && BIT(D_0048AD90, t->unkBAC[5])) {
            t->act[2]++;
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                func_00678E60(t, 0x25, 0);
            } else {
                func_00678E60(t, 0x10, 0);
            }
        }
        break;
    case 2:
        d = D_006E5670;
        func_00191590(&d.x, D_00239E18 * (u16)t->rot[1] / 65536.0f);
        t->pos[0] += d.x;
        t->pos[2] += d.z;
        if (func_0055C030(t, t->unkCC) > 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 3:
        t->visible = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00672060(Thing *t) {
    Vec3 v;
    f32 var_f2;
    s32 temp_v1_2;

    s32 temp_v1_4;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC82 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        if (t->unkBAC[5] != 0) {
            temp_v1_2 = t->unkBAC[5] & 0xFF;
            if (D_0048AD90[temp_v1_2 >> 5] & (1 << (temp_v1_2 & 0x1F))) {
                t->act[2] = 3;
            case 3:
                t->visible = 0;
                return;
            }
        }
        t->act[2] += 1;
        if ((s32)t->unkBAC[7] >= 0) {
            var_f2 = (f32)t->unkBAC[7];
        } else {
            var_f2 = 2.0f * (f32)((t->unkBAC[7] >> 1) | (t->unkBAC[7] & 1));
        }
        t->unkCC = var_f2 / 10.0f;
        if (t->unkCC <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        func_00679280(t, 0x33, 0, (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 80));
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, t->unkD0);
        if (t->unkBAC[5] != 0) {
            temp_v1_4 = t->unkBAC[5] & 0xFF;
            if (D_0048AD90[temp_v1_4 >> 5] & (1 << (temp_v1_4 & 0x1F))) {
                t->act[2] += 1;
                if (func_001ADEF0(1) & 0xFFFF & 1) {
                    func_00678E60(t, 0x3E, 0);
                    return;
                }
                func_00678E60(t, 0x36, 0);
            }
        }
        break;
    case 2:
        FIELD(&v.x, s64, 0) = (s64)FIELD((u8 *)&D_006E5670, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD((u8 *)&D_006E5670, f32, 8);
        func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        t->pos[0] += v.x;
        t->pos[2] += v.z;
        if (((s8)(func_0055C030(t, t->unkCC))) > 0) {
            t->act[2] += 1;
            t->visible = 0;
        }
        break;
    }
}
#endif
#endif

extern u8 D_0023BF7C;           /* frames per game frame */
void func_0067A500(Thing *t, s32 a);
s8 func_006022A0(const f32 *pos, s8 group);
void func_00602250(f32 *out, u8 i);

/* An enemy set going: unkC2B cleared; with a, it heads to the nearest route node (unkC44)
   and plays sound 0x1E, else sound 0x32. */
#ifndef VERSION_F2
void func_0067A500(Thing *t, s32 a) {
    t->unkC2B = 0;
    if (a == 0) {
        func_00576690(t, 0x32);
        return;
    }
    func_00602250(t->unkC44, func_006022A0(t->pos, -1));
    func_00576690(t, 0x1E);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05A[];

void func_0067A500(Thing *t, s32 a) {
    t->unkC2B = 0;
    FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 0;
    if (a == 0) {
        func_00576690(t, 0x32);
        return;
    }
    func_00602250(t->unkC44, func_006022A0(t->pos, -1) & 0xFF);
    func_00576690(t, 0x1E);
}
#endif
void func_00678180(Thing *t, u8 act, u8 step);
void func_0067A370(Thing *t, s8 n);

/* An enemy's action set (the old one kept in unkBE8), then func_0067A370 with 5 (action 2
   steps 0-2 and 8), 4 (coming from action 4 steps 8, 0xA, 0xB), 3 (other steps of 4) or 0. */
#ifdef NON_MATCHING   /* step < 3: the original compares into $at (sltiu at) */
void func_00678180(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006782F0(t);
    if (act == 2 && (step < 3U || step == 8)) {
        func_0067A370(t, 5);
        return;
    }
    if (t->unkBE8[0] == 4) {
        if (t->unkBE8[1] == 8 || t->unkBE8[1] == 0xA || t->unkBE8[1] == 0xB) {
            func_0067A370(t, 4);
        } else {
            func_0067A370(t, 3);
        }
    } else {
        func_0067A370(t, 0);
    }
}
#endif

/* As func_0066FF40 below, held in motion 0x32, then to action 4 step 1. */
void func_0066FDE0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_00678E60(t, GAME(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 4, 1);
        }
        break;
    }
}

void func_00676B70(Thing *t);

/* A hidden enemy that waits for its set's 0x2E, then its 0x41 seconds, then shows itself
   (motion 0x36 in room 1-1-1, else motion 8 for unkBAC[5] seconds) and goes on to 0x68 and
   action 4 step 0xC. */
void func_00673030(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->visible = 1;
            if (D_00306590.unk1A == 1 && D_00306590.unk1C == 1 && D_00306590.unk1E == 1) {
                t->act[2] = 3;
                func_00678E60(t, GAME(0x36, 0x14), 0);
            } else {
                t->act[2]++;
                t->unkE = t->unkBAC[5] * 60 / D_0023BF7C;
                func_00679370(t, GAME(8, 3), 0);
                func_0055C4E0(t);
            }
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, GAME(8, 3), 0);
        }
        break;
    case 4:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, GAME(0x68, 0x37), 0);
        }
        break;
    case 5:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* An enemy held in motion 0x38 until its set's 0x2E: then, after its set's 0x41 seconds, it
   goes to action 4 step 5. */
void func_0066FF40(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        func_00678E60(t, GAME(0x38, 0x16), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 4, 5);
        }
        break;
    }
}

/* Like func_0066FF40, idling in motion 0x61 (from a random frame), then to action 4 step 4. */
#ifndef VERSION_F2
void func_00670410(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
        func_00679280(t, 0x61, 0, (func_001ADEF0(1) & 0xFFFF) % 70);
        func_0055C4E0(t);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 4, 4);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];

void func_00670410(Thing *t) {
    u8 temp_a2;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    temp_a2 = t->act[2];
    switch (temp_a2) {
    case 0:
        t->act[2] = temp_a2 + 1;
        t->unkBA3 = 6;
        t->visible = 0;
        func_00679280(t, 0x2F, 0, (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 70));
        func_0055C4E0(t);
        break;
    case 1:
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] = temp_a2 + 1;
            t->visible = 1;
            func_005AF010(t, 3);
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 0);
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_00678180(t, 4, 4);
        }
        break;
    }
}
#endif

/* A hidden, waiting enemy (state 0x1F). */
void func_00671730(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

extern Thing *D_0023BDF4;       /* the enemies in use */
s32 func_001AF510(void);

/* Leaving a room (not as a guest online): each enemy's place, health and target go back into
   its set entry, for when the room is entered again. */
void func_006880C0(void) {
    Thing *t;
    EnemySet *e;

    if (func_001AF510() == 1) {
        return;
    }
    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if ((u8)t->unkBA6 != 0) {
            continue;
        }
        e = &D_0071A030[D_0071A030[t->set].unk27[0]];
        e->pos[0] = t->pos[0];
        e->pos[1] = t->pos[1];
        e->pos[2] = t->pos[2];
        e->rot[0] = t->rot[0];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        e->unk20 = t->unkBA3;
        e->unk21 = t->unkB9E;
        e->unk7 = t->unkC26;
        if ((u8)t->unkC25 == 1) {
            e->unk7 |= 0x80;
        }
    }
}

extern s16 D_006F78D0[8];
extern u8 D_006F7740[4][8][8];      /* by difficulty, kind: frames (at 60 fps) */
extern u8 D_006F79E0[];             /* percent, by the enemy's 0x142 */

/* A random wait from D_006F78D0, in game frames (at least 1). */
s16 func_00603480(void);
#ifdef NON_MATCHING   /* v0/v1 swapped around the table load */
s16 func_00603480(void) {
    s32 r = func_001ADEF0(1) & 0xFFFF;
    s16 v = D_006F78D0[r & 7] / D_0023BF7C;

    if (v == 0) {
        v = 1;
    }
    return v;
}
#endif

/* A random wait of kind n for the difficulty (D_0048BF60.unkBA), scaled by the enemy's
   percentage, in game frames (at least 1). */
s16 func_00603260(Thing *t, u8 n);
#ifdef NON_MATCHING   /* index arithmetic order and float register allocation */
s16 func_00603260(Thing *t, u8 n) {
    s32 r = func_001ADEF0(1) & 0xFFFF;
    s16 v = (s16)(s32)(D_006F7740[D_0048BF60.unkBA & 3][n][r & 7] * 60.0f *
                       (D_006F79E0[t->unk142] / 100.0f)) / D_0023BF7C;

    if (v == 0) {
        v = 1;
    }
    return v;
}
#endif

/* Action 1 step 0xD, at its start and with a target: a random 0-7 in unkC. */
void func_00678280(Thing *t) {
    if (t->target != NULL && t->act[2] == 0 && t->act[0] == 1) {
        switch (t->act[1]) {
        case 0xD:
            t->unkC = func_001ADEF0(1) & 0xFFFF & 7;
            break;
        }
    }
}

/* An enemy's timers (unkC, unkE) for the action it starts. */
#ifndef VERSION_F2
void func_006782F0(Thing *t) {
    u8 s;

    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
        case 0x19:
            t->unkE = func_00603480();
            break;
        case 1:
        case 0x1A:
            t->unkE = ((func_001ADEF0(1) & 0xFFFF) % 600 + 300) / D_0023BF7C;
            break;
        case 2:
        case 3:
        case 7:
        case 8:
            t->unkE = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            break;
        case 0xD:
            t->unkE = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            t->unkE |= (s16)((func_001ADEF0(1) & 0xFFFF & 7) << 8);
            break;
        case 6:
            t->unkC = 60 / D_0023BF7C;
            t->unkE = (s32)(func_001ADEF0(1) & 0xFFFF) % 4 * 30 + 60;
            break;
        case 0x1C:
            t->unkC = 180 / D_0023BF7C;
            t->unkE = (s32)(func_001ADEF0(1) & 0xFFFF) % 5 * 30 + 120;
            break;
        case 4:
            t->unkC = func_001ADEF0(1) & 0xFFFF & 7;
            t->unkE = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            break;
        case 0xA:
            t->unkC = func_001ADEF0(1) & 0xFFFF & 7;
            t->unkE = (s32)(func_001ADEF0(1) & 0xFFFF) % 4 * 30 + 90;
            break;
        case 0x18:
            t->unkE = 30;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = 120 / D_0023BF7C;
            t->unkE = ((func_001ADEF0(1) & 0xFFFF & 3) * 60 + 60) / D_0023BF7C;
            break;
        case 0x24:
            t->unkE = 120 / D_0023BF7C;
            break;
        }
        break;
    case 2:
        switch (t->act[1]) {
        case 0:
        case 1:
            t->unkC = (func_001ADEF0(1) & 0xFFFF & 3) + 4;
            break;
        }
        break;
    case 3:
        break;
    case 4:
        if (t->unk4 == 6) {
            t->unkE = func_00603260(t, t->unkC2A);
            break;
        }
        if ((t->unkB9B & 1) && t->hp < 0 && (t->act[1] == 0 || t->act[1] == 2)) {
            t->act[2] = t->act[1] / 2;
            t->act[1] = 7;
            break;
        }
        s = t->act[1];
        if ((s < 4 && !(s & 1)) || s == 9) {
            if (t->hp > 0) {
                t->unkE = func_00603260(t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    case 5:
        break;
    }
    func_00678280(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006782F0(Thing *t) {
    s16 temp_a2;
    s16 var_v0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    u8 temp_v1_4;

    u8 temp_v1_6;

    temp_a2 = t->unkE;
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 3:
        break;
    case 1:
        switch (t->act[1]) {
        case 0:
        case 0x19:
            var_v0 = func_00603480();
            t->unkE = var_v0;
            break;
        case 1:
        case 0x1A:
            var_v0 = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 600) + 0x12C) / (s32)D_0023BF7C);
            t->unkE = var_v0;
            break;
        case 0xD:
            t->unkE = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            var_v0 = t->unkE | ((s16)(((func_001ADEF0(1) & 0xFFFF & 7) << 8)));
            t->unkE = var_v0;
            break;
        case 6:
            t->unkC = (s16)(0x3C / (s32)D_0023BF7C);
            temp_v0 = func_001ADEF0(1) & 0xFFFF;
            var_v1 = temp_v0 & 3;
            if (temp_v0 < 0) {
                var_v0_2 = var_v1 * 0x10;
                if (var_v1 != 0) {
                    var_v1 -= 4;
                    goto block_26;
                }
            } else {
block_26:
                var_v0_2 = var_v1 * 0x10;
            }
            var_v0 = ((var_v0_2 - var_v1) * 2) + 0x3C;
            t->unkE = var_v0;
            break;
        case 0x1C:
            t->unkC = (s16)(0xB4 / (s32)D_0023BF7C);
            var_v0 = (((s32)(func_001ADEF0(1) & 0xFFFF) % 5) * 0x1E) + 0x78;
            t->unkE = var_v0;
            break;
        case 4:
            t->unkC = func_001ADEF0(1) & 0xFFFF & 7;
            var_v0 = (func_001ADEF0(1) & 0xFFFF & 1) + 2;
            t->unkE = var_v0;
            break;
        case 0xA:
            t->unkC = func_001ADEF0(1) & 0xFFFF & 7;
            temp_v0_2 = func_001ADEF0(1) & 0xFFFF;
            var_v1_2 = temp_v0_2 & 3;
            if (temp_v0_2 < 0) {
                var_v0_3 = var_v1_2 * 0x10;
                if (var_v1_2 != 0) {
                    var_v1_2 -= 4;
                    goto block_33;
                }
            } else {
block_33:
                var_v0_3 = var_v1_2 * 0x10;
            }
            var_v0 = ((var_v0_3 - var_v1_2) * 2) + 0x5A;
            t->unkE = var_v0;
            break;
        case 0x18:
            var_v0 = 0x1E;
            t->unkE = var_v0;
            break;
        case 0x1D:
            t->unkC = t->unk9A;
            break;
        case 0x1F:
            t->unkC = (s16)(0x78 / (s32)D_0023BF7C);
            var_v0 = (s16)((s32)(((func_001ADEF0(1) & 0xFFFF & 3) * 0x3C) + 0x3C) / (s32)D_0023BF7C);
            t->unkE = var_v0;
            break;
        case 0x24:
            var_v0 = (s16)(0x78 / (s32)D_0023BF7C);
            t->unkE = var_v0;
            break;
        }
    case 5:
        break;
    case 2:
        if (t->act[1] == 1 || t->act[1] == 0) {
            t->unkC = (func_001ADEF0(1) & 0xFFFF & 3) + 4;
        }
        break;
    case 4:
        if (t->unk4 == 6) {
            var_v0 = func_00603260(t, t->unkC2A);
            t->unkE = var_v0;
            break;
        }
        if ((t->unkB9B & 1) && (t->hp < 0) && ((temp_v1_4 = t->act[1], (temp_v1_4 == 0)) || (temp_v1_4 == 2))) {
            t->act[2] = (u8)((u32)(temp_v1_4 & 0xFF) >> 1);
            t->act[1] = 7;
        } else {
            if (t->act[1] < 4) {
                if (t->act[1] & 1) {
                    goto block_53;
                }
                goto block_54;
            }
block_53:
            if (t->act[1] == 9) {
block_54:
                if (((t->unkBE8[0] == 4) && (t->unkBE8[1] == 0)) || (temp_v1_6 = t->unkBE8[1], (temp_v1_6 == 2)) || (temp_v1_6 == 9)) {
                    t->unkE = temp_a2;
                } else {
                    t->unkE = ((t->hp > 0) ? func_00603260(t, t->unkC2A) : -1);
                    break;
                }
            }
        }
        break;
    }
    func_00678280(t);
}
#endif

s32 func_0060EF30(Thing *t);

/* The event (unkC36, sent on by func_00576690) for an enemy's action change n; 0 only when
   func_0060EF30 says the enemy is ours. Kind 6 has its own. */
#ifdef NON_MATCHING   /* each if/else on unk4 == 6 keeps a dead copy of the else assignment after the then-branch's b */
void func_0067A370(Thing *t, s8 n) {
    u8 e;

    switch (n) {
    case 0:
        if (func_0060EF30(t) == 0) {
            return;
        }
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unkBA4 != 0) {
            if (t->unk4 == 6) {
                e = 0x2C;
            } else {
                e = 0x29;
            }
        } else {
            if (t->unk4 == 6) {
                e = 0x2B;
            } else {
                e = 0x28;
            }
        }
        break;
    case 1:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            e = 0x2D;
        } else {
            e = 0x2A;
        }
        break;
    case 3:
        if (t->unkB9C != 0) {
            return;
        }
        e = 0xA;
        break;
    case 4:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            e = 0x21;
        } else {
            e = 0x1F;
        }
        break;
    case 5:
        if (t->unkB9C != 0) {
            return;
        }
        if (t->unk4 == 6) {
            e = 0x2F;
        } else {
            e = 0x2E;
        }
        break;
    default:
        return;
    }
    t->unkC36 = e;
}
#endif

extern void (*D_006E4B20[])(Thing *t);   /* per action-1 step */

/* Action 1: the step's function. */
void func_0066E140(Thing *t) {
    D_006E4B20[t->act[1]](t);
}

/* unkBF8 as the original indexed it here: [player 0 / NPC 1][slot]. */
typedef struct {
    u8 pad[0xBF8];
    s16 notice[2][10];
} ThingNotice;

/* Forgets everyone it noticed. */
#ifndef VERSION_F2
void func_006050D0(Thing *t) {
    s16 i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            ((ThingNotice *)t)->notice[i][j] = 0;
        }
    }
    t->unkC30 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006050D0(Thing *t) {
    s32 temp_a1;
    s64 var_a1;
    s64 var_a3;

    s64 var_a4;

    var_a4 = 0;
    var_a1 = (s64)0 << 0x30;
    do {
        var_a3 = 0;
loop_2:
        temp_a1 = (s16)var_a3 * 2;
        var_a3 = (s16)((var_a3 + 1));
        FIELD(((u8 *)t + ((var_a1 >> 0x30) * 0x14) + temp_a1), s16, 0xC00) = 0;
        if (var_a3 < 0xA) {
            goto loop_2;
        }
        var_a4 = (s16)((var_a4 + 1));
        var_a1 = (s64)var_a4 << 0x30;
    } while (var_a4 < 3);
    t->unkC30 = 0;
}
#endif
extern u8 D_00386310[];

/* Action 1 step 0: a hidden enemy (motion 0x32) waiting; when its unkE runs out and it's ours,
   it attacks (action 4 step 1); step 3 waits until its set may come back, with full hp. */
void func_0066E160(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x32, 0);
        } else {
            func_00679370(t, 0x32, 0);
        }
        func_0055C4E0(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (func_0060EF30(t) != 0 && t->unkE < 0) {
            D_0071A030[t->set].unk45 = 0;
            func_00678180(t, 4, 1);
        } else if (--t->unkC < 0) {
            t->act[2] = 2;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (func_0060EF30(t) != 0 && t->unkE < 0) {
            D_0071A030[t->set].unk45 = 0;
            func_00678180(t, 4, 1);
            break;
        }
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->unkC = ((func_001ADEF0(1) & 0xFFFF) % 120 + 60) / D_0023BF7C;
        }
        break;
    case 3:
        if (func_0060EF30(t) != 0 && D_00386310[t->set] == 0xFF) {
            D_0071A030[t->set].unk45 = 0;
            t->hp = D_0071A030[t->set].maxHp;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[0] = 4;
            t->act[1] = 1;
            t->act[2] = 0;
            func_006782F0(t);
            func_0067A370(t, 3);
        }
        func_0055C030(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x32, 0);
        t->unkBA3 = 2;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = func_00603260(t, t->unkC2A);
        t->unkC = ((func_001ADEF0(1) & 0xFFFF) % 120 + 60) / D_0023BF7C;
        func_00678E60(t, 0x32, 0);
        t->unkBA3 = 2;
        break;
    }
}

/* Action 1 step 4: motion 0x52 played out (the set's slot freed), then step 0. */
void func_0066EA90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, GAME(0x52, 0x2E), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 1, 0);
        }
        break;
    }
}

void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
s32 func_00604000(Thing *t, s32 a);
extern void (*D_006E4CF0[])(Thing *t);   /* by unk4 */

/* An enemy's frame: func_00604750 (unless unkB9C is 1), func_00604000, then its unk4 kind's
   function. */
#ifndef VERSION_F2
void func_00664D00(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, t->unkD55);
    }
    func_00604000(t, 0xFA0);
    D_006E4CF0[t->unk4](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00664D00(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, t->unkD55);
    }
    t->visible = 1;
    func_00604000(t, 0xFA0);
    ((s16 (*)(Thing *)) D_006E4CF0[t->unk4])(t);
}
#endif

ret_u8 func_00688C10(void);
ret_u8 func_00634640(DrawObjFull *p, s32 a);
f32 func_005794A0(Thing *t, s8 i);
f32 func_00579870(Thing *t, s8 i);
extern u32 D_006FB4C0[];

/* Enemy t forgetting player or NPC (npc, i) it doesn't notice: by 2500 / D_006FB4C0[c] + 1 a
   frame (d, the distance, unused). */
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i);
#ifdef NON_MATCHING   /* evaluation order of the divisor; compare into $at */
#ifndef VERSION_F2
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i) {
    s16 *p = &((s16 (*)[10])t->unkBF8)[npc][i];

    *p -= (s16)(2500 / D_006FB4C0[c] + 1);
    if (*p < 0 || *p >= 0x2000) {
        *p = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u32 F2_D_0073C200[];

void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i) {
    s16 temp_v1;

    u8 *temp_a2;

    temp_a2 = ((i & 0xFF) * 2) + (((npc & 0xFF) * 0x14) + (u8 *)t);
    FIELD(temp_a2, s16, 0xC00) -= ((s16)(((0x9C4 / (u32)F2_D_0073C200[c & 0xFF & 7]) + 1)));
    temp_v1 = FIELD(temp_a2, s16, 0xC00);
    if ((temp_v1 < 0) || (temp_v1 >= 0x2000)) {
        FIELD(temp_a2, s16, 0xC00) = 0;
    }
}
#endif
#endif
void func_00604D40(Thing *t, DrawObjFull *o, u32 c, f32 *pos, s32 npc, u8 i, f32 a, f32 b);
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_0070F540[2][10];
extern Npc D_003E8230[10];
extern DrawObjFull D_00476DD0[];

typedef struct {
    f32 m[16];
} EnemyMtx;

/* How much enemy t notices each player and NPC (unkBF8, unkC0C): from its bone d's place
   (func_00604D40 for those in its room, func_006054B0 for the others). While unkC94 & 0x20
   lasts (unkC30 frames) it only notices player unkC26. */
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
#ifdef NON_MATCHING   /* the NPC loop's index and pointer registers swapped (s2/s3); an early-return layout */
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d) {
    EnemyMtx mtx;
    f32 pos[3];
    s8 j;
    s8 i;
    Npc *n;
    DrawObjFull *pl;

    if (t->unkB9C == 1) {
        return;
    }
    if (c == 0) {
        return;
    }
    if (t->unkC94 & 0x20) {
        if (--t->unkC30 >= 0) {
            for (i = 0; i < 4; i++) {
                t->unkBF8[i] = 0;
            }
            for (i = 0; i < 10; i++) {
                t->unkBF8[10 + i] = 0;
            }
            t->unkBF8[t->unkC26 & 3] = 0x1FFF;
            if (--t->unkC32 < 0) {
                t->unkC32 = 0;
            }
            return;
        }
        t->unkC94 &= ~0x20;
        t->unkC30 = 0;
    }
    t->unkC32 = 0;
    mtx = *((EnemyMtx **)t->model->unk820)[d];
    D_0023BF08 = -1;
    D_0023BF04 = 0x7FFF;
    pos[0] = mtx.m[12];
    pos[1] = mtx.m[13];
    pos[2] = mtx.m[14];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            D_0070F540[i][j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        pl = &D_00476DD0[i];
        if (func_00634640(pl, 0) != 0 || pl->unk54F == 10 || (pl->unkBA0 & 8)) {
            t->unkBF8[i] = 0;
        } else if (pl->unk1E2 != t->scenario || pl->visible == 0) {
            if (t->unkB9A != 0) {
                func_006054B0(t, func_005794A0(t, i), t->unkC8A, 0, i);
            } else {
                t->unkBF8[i] = 0;
            }
        } else {
            func_00604D40(t, pl, c, pos, 0, i, a, b);
        }
    }
    if (t->unkBA4 == 0) {
        return;
    }
    for (j = 0; j < 10; j++) {
        n = &D_003E8230[j];
        if (n->active == 0 || (n->unkBA0 & GAME(0x80, 0x20))) {
            t->unkBF8[10 + j] = 0;
        } else if (n->unk1E2 != t->scenario || n->visible == 0) {
            if (t->unkB9A != 0) {
                func_006054B0(t, func_00579870(t, j), t->unkC8A, 1, j);
            } else {
                t->unkBF8[10 + j] = 0;
            }
        } else {
            if (func_00634640((DrawObjFull *)n, 0) != 0) {
                return;
            }
            func_00604D40(t, (DrawObjFull *)n, c, pos, 1, j, a, b);
        }
    }
}
#endif
extern s8 D_0023BF84[4];

/* func_00604870 for an enemy; for kind 1 with func_00688C10, player unkC26 only three times
   (each time its unkBF8 reaches 4000), then it's kept at 0. */
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d) {
    if (func_00688C10() != 0) {
        switch (t->kind) {
        case 1:
            if (D_0023BF84[t->unkC26] >= 3) {
                t->unkBF8[t->unkC26] = 0;
            } else {
                func_00604870(t, a, b, c, d);
                if (t->unkBF8[t->unkC26] >= 0xFA0) {
                    D_0023BF84[t->unkC26]++;
                }
            }
            break;
        default:
            func_00604870(t, a, b, c, d);
            break;
        }
    } else {
        func_00604870(t, a, b, c, d);
    }
}

u8 func_005797A0(Thing *t, s8 i);
s32 func_00636F60(DrawObjFull *o);
s16 func_00602F10(Thing *t, f32 x, f32 z);
extern s32 D_006FB4A0[];        /* how fast its interest falls off with the distance, by unkC89 */
extern u8 D_0023AC78[8];        /* the characters each bit of unkC22 is for */
extern f32 D_00239CD0;

/* Whether character ch is one of those in mask. */
s32 func_00605490(u8 ch, u8 mask) {
    return (D_0023AC78[ch] & mask) != 0;
}

/* The enemy's interest in o (npc 0 a player, 1 an NPC; the i-th), d away: more the nearer it is (up to
   400), by whom it likes (unkC20-22), and half again or the other way for the healthy and the hurt
   (unkC23); added to what it has, 0 to 0x1FFF. */
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
#ifdef NON_MATCHING   /* first draft */
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k) {
    s32 base = 400 - (s32)(d * 2) / D_006FB4A0[c];
    s32 v;
    f32 like, whose;
    u8 f;
    s16 *sum = (s16 *)((u8 *)t + GAME(0xBF8, 0xC00)) + npc * 10 + i;

    if (base < 0) {
        base = 1;
    }
    if (o->type == 0) {
        if (o->unkB98 == 2) {
            whose = D_00239CD0;
        } else if (func_00605490(o->unkB98, FIELD(t, u8, 0xC22))) {
            whose = 1.5f;
        } else {
            whose = 1.0f;
        }
        like = FIELD(t, u8, 0xC20) / 10.0f;
        if (whose == 0.0f || like == 0.0f) {
            return;
        }
        v = base * ((whose + like) / 2.0f);
    } else {
        like = FIELD(t, u8, 0xC21) / 10.0f;
        if (like == 0.0f) {
            return;
        }
        v = base * ((1.0f + like) / 2.0f);
    }
    f = FIELD(t, u8, 0xC23);
    if (f & 1) {
        if (FIELD(o, u8, 0xB99) == 0) {
            v = v * 1.5;
        } else if (f & 4) {
            v = -v;
        }
    }
    if (f & 2) {
        if (FIELD(o, u8, 0xB99) == 1) {
            v = v * 1.5;
        } else if (f & 4) {
            v = -v;
        }
    }
    v = v * k;
    D_0070F540[npc][i] = v;
    *sum += (s16)v;
    if (v >= 0) {
        if (*sum >= 0x2000) {
            *sum = 0x1FFF;
        }
    } else if (*sum < 0) {
        *sum = 0;
    }
}
#endif
extern s16 D_006DC770[];            /* by the character's unkD10[0]: how loud */
extern s8 D_0023BEF4;
extern s8 D_0023BEF8;
extern s8 D_0023BEFC;
extern s8 D_0023BF00;

/* Enemy t noticing player or NPC o (npc, slot i) in its room: heard within 800 (by how loud it
   is), seen when near enough (closer than a, in its view c, and not hidden): func_00605140;
   else func_006054B0. The healthiest and the weakest one it sees are kept (D_0023BEF4..). */
#ifdef NON_MATCHING   /* the loudness sum's scheduling, compares into $at, branch layout */
#ifndef VERSION_F2
void func_00604D40(Thing *t, DrawObjFull *o, u32 c, f32 *pos, s32 npc, u8 i, f32 a, f32 b) {
    f32 d;
    s16 *p;

    d = func_005794A0(t, o->kind);
    if (d <= 800.0f && D_006DC770[o->unkD10[0]] != 0) {
        p = &t->unkBF8[(u8)npc * 10 + i];
        *p += (s16)(D_006DC770[o->unkD10[0]] * D_0071A030[t->set].unk5B[1]);
        if (*p >= 0x2000) {
            *p = 0x1FFF;
        }
    }
    if (func_005797A0(t, o->kind) != 0 || a < d || (u8)func_00636F60(o) != 0 ||
        (o->unkBA0 & GAME(0x20000000, 0x800))) {
        func_006054B0(t, d, t->unkC8A, npc, i);
        return;
    }
    if (c < (u16)((u16)func_00602F10(t, o->unk38[0], o->unk38[2]) + (u16)(c >> 1))) {
        if (b < d) {
            func_006054B0(t, d, t->unkC8A, npc, i);
        } else {
            func_00605140(t, o, d, t->unkC89, npc, i, 2.0f);
        }
        return;
    }
    func_00605140(t, o, d, t->unkC89, npc, i, 1.0f);
    if (t->unkC23 & ((u8)npc + 1)) {
        if (D_0023BF08 < o->unk544) {
            D_0023BF00 = npc;
            D_0023BEFC = i;
            D_0023BF08 = o->unk544;
        }
        if (o->unk544 < D_0023BF04) {
            D_0023BEF8 = npc;
            D_0023BEF4 = i;
            D_0023BF04 = o->unk544;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A08C[];

void func_00604D40(Thing *t, DrawObjFull *o, u32 c, f32 *pos, s32 npc, u8 i, f32 a, f32 b) {
    f32 temp_f0;
    s16 temp_v0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;

    u8 *temp_a3;

    temp_f0 = func_005794A0(t, (s8)o->kind);
    if (temp_f0 <= 800.0f) {
        temp_v0 = D_006DC770[o->unkD10[0]];
        if (temp_v0 != 0) {
            temp_a3 = (u8 *)(((i & 0xFF) * 2) + (((npc & 0xFF) * 0x14) + t));
            FIELD(temp_a3, s16, 0xC00) += (s16)(temp_v0 * FIELD((D_0071A08C + (t->set * 0x60)), u8, 0));
            if (FIELD(temp_a3, s16, 0xC00) >= 0x2000) {
                FIELD(temp_a3, s16, 0xC00) = 0x1FFF;
            }
        }
    }
    if (!(func_005797A0(t, (s8)o->kind) & 0xFF)) {
        if (!(a < temp_f0)) {
            if (!(func_00636F60(o) & 0xFF) && !(o->unkBA0 & 0x800)) {
                if (c >= (u32)((((s16)func_00602F10(t, o->unk38[0], o->unk38[2]) & 0xFFFF) + ((c >> 1) & 0xFFFF)) & 0xFFFF)) {
                    if (!(temp_f0 >= 2.1474836e9f)) {
                        var_a2 = (s32)temp_f0;
                    } else {
                        var_a2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                    }
                    func_00605140(t, o, (u32)var_a2, t->unkC89, (u8)npc, i, 1.0f);
                    if (t->unkC23 & ((npc & 0xFF) + 1)) {
                        if (D_0023BF08 < o->unk544) {
                            D_0023BF00 = (s8)npc;
                            D_0023BEFC = (s8)i;
                            D_0023BF08 = o->unk544;
                        }
                        if (o->unk544 < D_0023BF04) {
                            D_0023BEF8 = (s8)npc;
                            D_0023BEF4 = (s8)i;
                            D_0023BF04 = o->unk544;
                        }
                    }
                } else {
                    if (!(b < temp_f0)) {
                        if (!(temp_f0 >= 2.1474836e9f)) {
                            var_a2_2 = (s32)temp_f0;
                        } else {
                            var_a2_2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                        }
                        func_00605140(t, o, (u32)var_a2_2, t->unkC89, (u8)npc, i, 2.0f);
                        return;
                    }
                    if (!(temp_f0 >= 2.1474836e9f)) {
                        var_a1 = (s32)temp_f0;
                    } else {
                        var_a1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                    }
                    func_006054B0(t, (u32)var_a1, t->unkC8A, (u8)npc, i);
                }
            } else {
                goto block_26;
            }
        } else {
            goto block_27;
        }
    } else {
block_26:
block_27:
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_a1_2 = (s32)temp_f0;
        } else {
            var_a1_2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        func_006054B0(t, (u32)var_a1_2, t->unkC8A, (u8)npc, i);
    }
}
#endif
#endif

extern u8 D_0023BEEC;               /* the target picked: an NPC */
extern u8 D_0023BEF0;               /* its slot (0x7F: none) */
extern f32 D_0023BEE0;              /* its distance */
s32 func_00636F60(DrawObjFull *o);

/* Whether player p can be a target: 1, or -1 when it's in another room or out of play. */
#ifndef VERSION_F2
s8 func_00604690(Thing *t, s16 p) {
    DrawObjFull *pl = &D_00476DD0[p];

    if (pl->unk1E2 != t->scenario) {
        return -1;
    }
    if (func_00634640(pl, 0) != 0) {
        return -1;
    }
    if (pl->unkBA0 & 8) {
        return -1;
    }
    if (func_00636F60(pl) != 0) {
        return -1;
    }
    if (pl->unk54F == 10) {
        return -1;
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00604690(Thing *t, s16 p) {
    DrawObjFull *temp_s0;

    temp_s0 = &D_00476DD0[(s16)((s64)p)];
    if (temp_s0->unk1E2 != t->scenario) {
        return -1;
    }
    if (func_00634640(temp_s0, 0) != 0) {
        return -1;
    }
    if (temp_s0->unkBA0 & 8) {
        return -1;
    }
    if (func_00636F60(temp_s0) != 0) {
        return -1;
    }
    if (temp_s0->unkBA4 & 0x10000) {
        return -1;
    }
    if (temp_s0->unk54F == 0xA) {
        return -1;
    }
    if (temp_s0->unkBD0 != 0) {
        return -1;
    }
    return (temp_s0->unkCE8 & 0xFF000000) ? 1 : -1;
}
#endif
extern u16 D_006FB590[];            /* by kind: its reach */
extern f32 D_0023BEE8;

/* func_00604000 among the players (in unkBB6's order): one within reach (by
   func_00604690 1, while unkC32 is 0) is taken at once; else the first noticed above a (and,
   unless unkC94 & 0x40, within 170 in height). */
void func_00604220(Thing *t, s16 a);
#ifdef NON_MATCHING   /* register allocation of the loop's index/pointers */
#ifndef VERSION_F2
void func_00604220(Thing *t, s16 a) {
    s8 st[4];
    s16 i;
    s16 j;
    u8 p;
    DrawObjFull *pl;

    for (i = 0; i < 4; i++) {
        st[i] = 0;
    }
    if (t->unkC32 == 0) {
        for (i = 0; i < 4; i++) {
            st[i] = func_00604690(t, t->unkBB6[i]);
            p = t->unkBB6[i];
            pl = &D_00476DD0[p];
            if (st[i] != 1) {
                continue;
            }
            if (func_005794A0(t, p) - (f32)D_006FB590[t->kind] > 100.0f) {
                continue;
            }
            if (pl->unkBA0 & GAME(0x20000000, 0x800)) {
                continue;
            }
            D_0023BEEC = 0;
            D_0023BEF0 = t->unkBB6[i];
            for (j = 0; j < 4; j++) {
                t->unkBF8[j] = 0;
            }
            t->unkBF8[D_0023BEF0] = 0x1FFF;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (st[i] == -1) {
            continue;
        }
        if (st[i] == 0) {
            st[i] = func_00604690(t, t->unkBB6[i]);
            if (st[i] == -1) {
                continue;
            }
        }
        p = t->unkBB6[i];
        if (a < t->unkBF8[p]) {
            D_0023BEE8 = D_00476DD0[p].unk38[1] - t->pos[1];
            if (D_0023BEE8 < 0.0f) {
                D_0023BEE8 = D_0023BEE8 * -1.0f;
            }
            if ((t->unkC94 & 0x40) || D_0023BEE8 < 170.0f) {
                D_0023BEEC = 0;
                D_0023BEF0 = t->unkBB6[i];
                return;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00604220(Thing *t, s16 a) {
    u8 frame[0x80];
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f1;
    s32 temp_a0_2;
    s64 temp_a0;
    s64 temp_s1;
    s64 temp_s1_2;
    s64 var_a1;
    s64 var_a1_2;
    s64 var_s0;
    s64 var_s0_2;
    s64 var_v1;
    s64 var_v1_2;
    s8 temp_a0_3;
    u16 temp_v1;
    u8 *temp_s5;
    u8 temp_a2;
    u8 temp_a3;
    u8 *temp_a1;
    u8 *temp_v0;
    u8 *var_v1_3;

    u8 *var_v1_4;

    var_a1 = 0;
    do {
        temp_a0 = (s16)(var_a1);
        var_a1 = (s16)((var_a1 + 1));
        FIELD((temp_a0 + (s32)frame), s8, 0x7C) = 0;
    } while (var_a1 < 4);
    var_s0 = 0;
    if (t->unkC32 == 0) {
loop_15:
        temp_s1 = (s16)(var_s0);
        if (temp_s1 >= 4) {
            goto block_16;
        }
        temp_v0 = (u8 *)(temp_s1 + (s32)frame);
        temp_s5 = &t->unkBB6[temp_s1];
        FIELD(temp_v0, s8, 0x7C) = func_00604690(t, (s16)t->unkBB6[temp_s1]);
        temp_a3 = *temp_s5;
        if (FIELD(temp_v0, s8, 0x7C) == 1) {
            temp_f0 = func_005794A0(t, (s8)((s8)(temp_a3)));
            temp_v1 = D_006FB590[t->kind];
            if ((s32)temp_v1 >= 0) {
                var_f1 = (f32)temp_v1;
            } else {
                var_f1 = 2.0f * (f32)((temp_v1 >> 1) | (temp_v1 & 1));
            }
            var_v1 = var_s0 + 1;
            if (!((temp_f0 - var_f1) > 100.0f)) {
                if (!(D_00476DD0[temp_a3].unkBA0 & 0x800)) {
                    D_0023BEEC = 0;
                    var_a1_2 = 0;
                    D_0023BEF0 = t->unkBB6[temp_s1];
                    do {
                        temp_a0_2 = ((s16)(var_a1_2)) * 2;
                        var_a1_2 = (s16)((var_a1_2 + 1));
                        FIELD(((u8 *)t + temp_a0_2), s16, 0xC00) = 0;
                    } while (var_a1_2 < 4);
                    t->unkBF8[D_0023BEF0] = 0x1FFF;
                    return;
                }
                goto block_13;
            }
            var_s0 = (s16)(var_v1);
            goto loop_15;
        }
block_13:
        var_v1 = var_s0 + 1;
        var_s0 = (s16)(var_v1);
        goto loop_15;
    }
block_16:
    var_s0_2 = 0;
loop_32:
    temp_s1_2 = (s16)(var_s0_2);
    temp_a1 = (u8 *)(temp_s1_2 + (s32)frame);
    if (temp_s1_2 >= 4) {
        return;
    }
    temp_a0_3 = FIELD(temp_a1, s8, 0x7C);
    var_v1_2 = var_s0_2 + 1;
    if (temp_a0_3 != -1) {
        var_v1_3 = (u8 *)t + temp_s1_2;
        switch (temp_a0_3) {
        case 0:
            FIELD(temp_a1, s8, 0x7C) = func_00604690(t, (s16)t->unkBB6[temp_s1_2]);
            if (FIELD(temp_a1, s8, 0x7C) != -1) {
            default:
                var_v1_3 = (u8 *)t + temp_s1_2;
            case 1:
                temp_a2 = FIELD(var_v1_3, u8, 0xBCE);
                if (((s16)(a)) < t->unkBF8[temp_a2]) {
                    temp_f1 = D_00476DD0[temp_a2].unk38[1] - t->pos[1];
                    D_0023BEE8 = temp_f1;
                    if (temp_f1 < 0.0f) {
                        D_0023BEE8 = temp_f1 * -1.0f;
                    }
                    var_v1_4 = temp_s1_2 + (u8 *)t;
                    if (!(t->unkC94 & 0x40)) {
                        if (D_0023BEE8 < 170.0f) {
                            var_v1_4 = temp_s1_2 + (u8 *)t;
                            D_0023BEEC = 0;
                            D_0023BEF0 = FIELD(var_v1_4, u8, 0xBCE);
                            return;
                        }
                        var_v1_2 = var_s0_2 + 1;
                        var_s0_2 = (s16)(var_v1_2);
                        goto loop_32;
                    }
                    D_0023BEEC = 0;
                    D_0023BEF0 = FIELD(var_v1_4, u8, 0xBCE);
                    return;
                }
                var_v1_2 = var_s0_2 + 1;
                var_s0_2 = (s16)(var_v1_2);
                goto loop_32;
            }
            var_v1_2 = var_s0_2 + 1;
            var_s0_2 = (s16)(var_v1_2);
            goto loop_32;
        }
    } else {
        var_s0_2 = (s16)(var_v1_2);
        goto loop_32;
    }
}
#endif
#endif
extern f32 D_0023BEE4;

/* func_00604000 among the NPCs: the nearest one noticed above a (within 170 in height unless
   unkC94 & 0x40). */
void func_00604520(Thing *t, s16 a) {
    Npc *n;
    s16 i;

    for (i = 0; i < 10; i++) {
        n = &D_003E8230[i];
        if (func_00634640((DrawObjFull *)n, 0) != 0) {
            continue;
        }
        if (a >= t->unkBF8[10 + i]) {
            continue;
        }
        D_0023BEE4 = func_00579870(t, i);
        if (D_0023BEF0 == 0x7F) {
            D_0023BEF0 = i;
            D_0023BEEC = 1;
            D_0023BEE0 = D_0023BEE4;
            continue;
        }
        if (D_0023BEE0 <= D_0023BEE4) {
            continue;
        }
        D_0023BEE8 = n->unk38[1] - t->pos[1];
        if (D_0023BEE8 < 0.0f) {
            D_0023BEE8 = D_0023BEE8 * -1.0f;
        }
        if ((t->unkC94 & 0x40) || D_0023BEE8 < 170.0f) {
            D_0023BEF0 = i;
            D_0023BEE0 = D_0023BEE4;
            D_0023BEEC = 1;
        }
    }
}
s16 func_00579660(Thing *t, s8 i);
s16 func_005799C0(Thing *t, s8 i);

/* Enemy t picks its target (unkBA4: 0 players, 1 players then NPCs, 2 NPCs then players):
   kept in unkC25/unkC26 and target, with its direction and distance. 0 when there's none. */
#ifdef NON_MATCHING   /* one instruction left (the kind loads go through D_00476DD3 / D_003E8233 there) */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00604000(Thing *t, s32 a) {
    if (t->unkB9C == 1) {
        return 0;
    }
    D_0023BEEC = 0;
    D_0023BEE0 = 100000000;
    D_0023BEF0 = 0x7F;
    switch (t->unkBA4) {
    case 0:
        func_00604220(t, a);
        break;
    case 1:
        func_00604220(t, a);
        if (D_0023BEF0 == 0x7F) {
            func_00604520(t, a);
        }
        break;
    case 2:
        func_00604520(t, a);
        if (D_0023BEF0 == 0x7F) {
            func_00604220(t, a);
        }
        break;
    }
    if (D_0023BEF0 == 0x7F) {
        return 0;
    }
    t->unkC25 = D_0023BEEC;
    t->unkC26 = D_0023BEF0;
    if (D_0023BEEC == 0) {
        t->target = &D_00476DD0[D_0023BEF0];
        t->unkBD8 = func_00579660(t, D_00476DD0[D_0023BEF0].kind);
        t->unkBD4 = func_005794A0(t, D_00476DD0[D_0023BEF0].kind);
    } else {
        t->target = (DrawObjFull *)&D_003E8230[D_0023BEF0];
        t->unkBD8 = func_005799C0(t, D_003E8230[D_0023BEF0].kind);
        t->unkBD4 = func_00579870(t, D_003E8230[D_0023BEF0].kind);
    }
    t->unkC94 |= 0x800;
    return 1;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003E8233[];
extern Thing D_003FFCA0[];
void F2_func_00612870(u8 *arg0, s32 arg1);

s32 func_00604000(Thing *t, s32 a) {
    s32 temp_a1;

    if (t->unkB9C == 1) {
        return 0;
    }
    D_0023BEEC = 0;
    D_0023BEF0 = 0x7F;
    D_0023BEE0 = (f32)0x05F5E0A0;
    switch (t->unkBA4) {
    case 0:
        func_00604220(t, (s16)a);
        break;
    case 1:
        func_00604220(t, (s16)a);
        if (D_0023BEF0 == 0x7F) {
            func_00604520(t, (s16)a);
        }
        break;
    case 2:
        func_00604520(t, (s16)a);
        if (D_0023BEF0 == 0x7F) {
            func_00604220(t, (s16)a);
        }
        break;
    case 3:
        F2_func_00612870((u8 *) t, (s64)a);
        break;
    case 4:
        func_00604220(t, (s16)a);
        if (D_0023BEF0 == 0x7F) {
            F2_func_00612870((u8 *) t, (s64)a);
        }
        if (D_0023BEF0 == 0x7F) {
            func_00604520(t, (s16)a);
        }
        break;
    case 5:
        F2_func_00612870((u8 *) t, (s64)a);
        if (D_0023BEF0 == 0x7F) {
            func_00604520(t, (s16)a);
        }
        break;
    }
    if (D_0023BEF0 == 0x7F) {
        return 0;
    }
    t->unkC25 = (s8)D_0023BEEC;
    t->unkC26 = D_0023BEF0;
    switch (D_0023BEEC) {
    case 0:
        t->target = &D_00476DD0[D_0023BEF0];
        t->unkBD8 = func_00579660(t, FIELD(((u8 *)&D_00476DD0->kind + (D_0023BEF0 * 0x1100)), s8, 0));
        t->unkBD4 = func_005794A0(t, FIELD(((u8 *)&D_00476DD0->kind + (D_0023BEF0 * 0x1100)), s8, 0));
        break;
    case 1:
        temp_a1 = D_0023BEF0 * 0x1180;
        t->target = (u8 *)D_003E8230 + temp_a1;
        t->unkBD8 = func_005799C0(t, FIELD((D_003E8233 + temp_a1), s8, 0));
        t->unkBD4 = func_00579870(t, FIELD((D_003E8233 + (D_0023BEF0 * 0x1180)), s8, 0));
        break;
    case 2:
        t->target = &D_003FFCA0[D_0023BEF0];
        break;
    }
    t->unkC94 |= 0x800;
    return 1;
}
#endif
#endif

extern void (*D_006E4A10[])(Thing *t);   /* kind 0's action-1... per step */
extern void (*D_0023AD60[2])(Thing *t);  /* by unkD58 */

/* Enemy kind 0 (D_006E4CF0): its action step's function. */
void func_00664D70(Thing *t) {
    D_006E4A10[t->act[1]](t);
}

/* Enemy kind 1: D_0023AD60[unkD58] first, then its action step's function. */
void func_00664D90(Thing *t) {
    D_0023AD60[t->unkD58](t);
    D_006E4A10[t->act[1]](t);
}

extern u8 *D_0023AD58[2];           /* by unkBAF: per room, an index */
extern s16 *D_006E5180[];          /* route scripts (online) */
extern s16 *D_006E5160[];          /* route scripts */
s32 func_001AF4D0(void);
void func_006651B0(Thing *t);

/* The route script's next op into unkD60[0] and its arguments (ops 1: 4, 5: 3, 6: 2, else 1;
   none for 8 and up) after it. */
void func_00665240(Thing *t) {
    t->unkD60[0] = *t->unkD5C++;
    switch (t->unkD60[0]) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        t->unkD60[1] = *t->unkD5C++;
        break;
    case 6:
        t->unkD60[1] = *t->unkD5C++;
        t->unkD60[2] = *t->unkD5C++;
        break;
    case 5:
        t->unkD60[1] = *t->unkD5C++;
        t->unkD60[2] = *t->unkD5C++;
        t->unkD60[3] = *t->unkD5C++;
        break;
    case 1:
        t->unkD60[1] = *t->unkD5C++;
        t->unkD60[2] = *t->unkD5C++;
        t->unkD60[3] = *t->unkD5C++;
        t->unkD60[4] = *t->unkD5C++;
        break;
    }
}

extern s16 *D_006E4E60[];           /* points, by D62: by unkBA7, x y z */
extern s16 *D_0023AD48[2];
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);

/* The op unkD60 run: 0 when the script changes the enemy's kind (op 7), else 1. */
s8 func_00665360(Thing *t);
#ifdef NON_MATCHING   /* one delay slot: the failed-route-point path's return */
s8 func_00665360(Thing *t) {
    s8 r = 1;
    s16 *p;
    f32 x;
    f32 y;
    f32 z;

    switch (t->unkD60[0]) {
    case 0:
        t->unkD6A = t->unkD60[1];
        break;
    case 1:
        t->unkD6A = t->unkD60[1];
        t->unkD79 = t->unkD60[2];
        break;
    case 2:
        p = D_006E4E60[t->unkD60[1]];
        t->unkD6C[0] = p[t->unkBA7 * 3];
        t->unkD6C[1] = p[t->unkBA7 * 3 + 1];
        t->unkD6C[2] = p[t->unkBA7 * 3 + 2];
        break;
    case 3:
        t->unkD7A = 0;
        t->unkAD0 = t->unkD60[1];
        if (func_00551550(t->unkD60[1], t, t->unkD48, &t->unkAC8, 0) == 0) {
            func_006651B0(t);
            break;
        }
        x = t->unkD48[0];
        y = t->unkD48[1];
        z = t->unkD48[2];
        t->unkD6C[0] = x;
        t->unkD6C[1] = y;
        t->unkD6C[2] = z;
        break;
    case 4:
        t->unkD7A = 0;
        t->unkAD0 = t->unkD60[1];
        if (func_00551550(t->unkD60[1] + 0x10, t, t->unkD48, &t->unkAC8, 0) == 0) {
            func_006651B0(t);
            return r;
        }
        x = t->unkD48[0];
        y = t->unkD48[1];
        z = t->unkD48[2];
        t->unkD6C[0] = x;
        t->unkD6C[1] = y;
        t->unkD6C[2] = z;
        break;
    case 5:
        t->unkD6A = t->unkD60[1];
        break;
    case 6:
        p = D_0023AD48[t->unkD60[1]];
        t->unkD6C[0] = p[0];
        t->unkD6C[1] = p[1];
        t->unkD6C[2] = p[2];
        break;
    case 7:
        r = 0;
        t->unk4 = t->unkD60[1];
        break;
    }
    return r;
}
#endif

/* Runs route ops (on past kind changes, op 7); the steps counted into the set's unk39, then
   event 0x34. */
void func_006651B0(Thing *t) {
    s8 done = 0;

    while (!done) {
        func_00665240(t);
        done = func_00665360(t);
        t->unkD7B++;
    }
    t->unkD78 = 0;
    D_0071A030[t->set].unk39 = t->unkD7B;
    t->unkC36 = 0x34;
}

extern u32 D_48AD90[];               /* D_0048AC10.unk180 on: flag bits */
#define FLAG_ON(n) (D_48AD90[(s16)(n) >> 5] & (1 << ((s16)(n) & 0x1F)))
f32 func_00341860(f32 x);

/* Enemy kind 1's route step: runs the next ops (func_006651B0) once the set's step count is
   behind, or when the current op is done: 0 a wait, 1 and 5 a wait cut short by a flag, 2 and 6
   a point reached (within 50), 3 and 4 a route point reached (unkD7A). */
void func_00664EF0(Thing *t);
#ifdef NON_MATCHING   /* register allocation in the set-count test and the flag-bit address order */
void func_00664EF0(Thing *t) {
    f32 dx;
    f32 dz;

    if (t->unkD7B < D_0071A030[t->set].unk39) {
        func_006651B0(t);
        return;
    }
    switch (t->unkD60[0]) {
    case 0:
        if (--t->unkD6A <= 0) {
            func_006651B0(t);
        }
        break;
    case 1:
        if (t->unkD6A >= 0) {
            if (--t->unkD6A <= 0) {
                func_006651B0(t);
                break;
            }
        }
        if (t->unkD60[3] >= 0 && t->unkD78 == 0 && FLAG_ON(t->unkD60[3])) {
            if (t->unkD60[4] >= t->unkD6A) {
                func_006651B0(t);
            } else {
                t->unkD6A = t->unkD60[4];
                t->unkD78 = 1;
            }
        }
        break;
    case 2:
        dx = t->unkD6C[0] - t->pos[0];
        dz = t->unkD6C[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            func_006651B0(t);
        }
        break;
    case 3:
    case 4:
        if (t->unkD7A) {
            func_006651B0(t);
        }
        break;
    case 5:
        if (t->unkD6A >= 0) {
            if (--t->unkD6A <= 0) {
                func_006651B0(t);
                break;
            }
        }
        if (t->unkD60[2] >= 0 && t->unkD78 == 0 && FLAG_ON(t->unkD60[2])) {
            if (t->unkD60[3] >= t->unkD6A) {
                func_006651B0(t);
            } else {
                t->unkD6A = t->unkD60[3];
                t->unkD78 = 1;
            }
        }
        break;
    case 6:
        dx = t->unkD6C[0] - t->pos[0];
        dz = t->unkD6C[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            func_006651B0(t);
        }
        break;
    case 7:
    case 8:
        break;
    }
}
#endif

/* Enemy kind 1's first D_0023AD60 step: unkD5C picked for its room, func_00665240 once for each
   of its set's unk39, then func_006651B0. */
void func_00664DF0(Thing *t) {
    u8 k;
    u8 n;
    s8 i;

    t->unkD58++;
    k = D_0023AD58[t->unkBAC[3]][t->scenario];
    if (func_001AF4D0() == 1) {
        t->unkD5C = D_006E5180[k];
    } else {
        t->unkD5C = D_006E5160[k];
    }
    n = D_0071A030[t->set].unk39;
    for (i = 0; i < n; i++) {
        func_00665240(t);
    }
    t->unkD7B = n - 1;
    func_006651B0(t);
}

extern void (*D_006E51E8[])(Thing *t);   /* by act[2] */
/* Motion m's handle in t's motion set h, 0 when it has none. Motions are numbered n * 100 + v:
   v's per row of block n (for players and NPCs, unk2 0/1); a set with count 0 maps the number
   through the table at 0xFA4 and takes the first variant it has. */
u16 func_0055CEF0(Thing *t, EnemyMotions *h, u16 m);
#ifdef NON_MATCHING   /* the original shares the n*100+v lookup between its two entries */
u16 func_0055CEF0(Thing *t, EnemyMotions *h, u16 m) {
    u8 i;
    u16 v;
    u16 *row;
    s32 base;

    if (t->type == 1 || t->type == 0) {
        if (h->per != 1) {
            if (h->count == 0) {
                row = (u16 *)((u8 *)h + (m & 0x7FFF) * 2 + 0xFA4);
                for (i = 0; i < h->per; i++) {
                    if ((v = h->anims[GAME(*row, *row & 0x7FFF) + i]) != 0) {
                        return v;
                    }
                }
                return 0;
            }
            return h->anims[m / 100 * 200 + m % 100 * h->per - h->count];
        }
        return h->anims[m / 100 * 200 + m % 100 * h->per - h->count];
    }
    base = m / 100 * 200 + m % 100 * h->per;
    for (i = 0; i < h->per; i++) {
        if ((v = h->anims[i - h->count + base]) != 0) {
            return v;
        }
    }
    return 0;
}
#endif

/* Whether thing t has motion m (its handle). */
u16 func_0055D050(Thing *t, u16 m) {
    return func_0055CEF0(t, t->anims, m);
}

/* A random one of the motions in list (ended by 0xFFFF, at most 16) that thing t has; 0 when
   none. */
s32 func_0060E0D0(Thing *t, u16 *list) {
    u16 ok[16];
    s32 n = 0;

    while (*list != 0xFFFF && n < 16) {
        if ((u16)func_0055D050(t, *list) != 0) {
            ok[n++] = *list;
        }
        list++;
    }
    if (n != 0) {
        n = ok[(func_001ADEF0(1) & 0xFFFF) % n];
    }
    return n;
}

typedef struct {
    u16 m[4];
} MotionList;

extern MotionList D_0023AE38;       /* the walk motions (0x65..) */

/* A walk motion for t, as a motion number (the list's ids less 100); 0 when it has none. */
s32 func_00679430(Thing *t) {
    MotionList l = D_0023AE38;
    s32 m = func_0060E0D0(t, l.m);

    if (m != 0) {
        m -= 100;
    }
    return m;
}

/* Kind 0 action step (D_006E4A10[0]): by act[2]. */
void func_00665870(Thing *t) {
    D_006E51E8[t->act[2]](t);
}

/* ... its act[2] 0: motion unkC38 (picked again unless coming from action 1 step 0 or 6). */
#ifndef VERSION_F2
void func_00665890(Thing *t) {
    t->act[2]++;
    if (t->unkBE8[0] != 1 || (t->unkBE8[1] != 0 && t->unkBE8[1] != 6)) {
        t->unkC38 = func_00679430(t);
    }
    func_00678E60(t, t->unkC38, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00665890(Thing *t) {
    u8 temp_v1;

    t->act[2] += 1;
    if ((t->unkBE8[0] != 1) || ((temp_v1 = t->unkBE8[1], (temp_v1 != 0)) && (temp_v1 != 6))) {
        t->unkC38 = func_00679430(t);
    }
    func_00678E60(t, (s32)t->unkC38, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
    t->unk10 = 0;
}
#endif

u16 func_001ADEF0(s32 n);
extern s16 D_006F7840[][8];         /* by kind, 8 frame counts at 60 fps */

/* One of row n's 8 frame counts at random, in game frames (at least 1). */
s16 func_006033A0(u8 n);
#ifdef NON_MATCHING   /* v0/v1 swapped for the row address and the divisor */
s16 func_006033A0(u8 n) {
    u16 i = func_001ADEF0(1);
    s16 r = D_006F7840[n][i & 7] / D_0023BF7C;


    if (r == 0) {
        r = 1;
    }
    return r;
}
#endif

/* A kind-1 enemy's action step: once its motion ends (2), counts unkE down and moves on
   (func_00676B70) past 0; on a motion frame with flag 0x800, a new sub-step and its timer. */
void func_00665910(Thing *t) {
    if (func_0055C030(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            func_00676B70(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    }
}

extern void (*D_006E5740[])(Thing *t);  /* by kind */

/* Like func_00677190 (after func_00665910's count), but the old action is kept first. */
void func_00676B70(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (func_0060EF30(t) == 0) {
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        return;
    }
    D_006E5740[t->unk4](t);
}

extern void (*D_006E5770[])(Thing *t);  /* by kind */

/* After func_006659B0's timer: when the enemy isn't ours, back to action 1 (24 for kind 6,
   25 for kind 9, else 0), the old one kept in unkBE8; else its kind's own function. */
void func_00677190(Thing *t) {
    if (func_0060EF30(t) == 0) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        return;
    }
    D_006E5770[t->unk4](t);
}

/* The sub-step after func_00665910's: when its timer (unkC) runs out, func_00677190 on a motion
   frame with flag 0x800, else back to sub-step 1; then the motion. */
void func_006659B0(Thing *t) {
    if (--t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
        } else {
            t->act[2] = 1;
        }
    }
    func_0055C030(t, 1.0f);
}

/* Whether a kind-1 enemy can go for its target player: one it has noticed (unkBF8 at 4000), not
   too far above it, not in actions 0 / 2, the player not in a state of 0x22000178 nor in action
   5. */
s32 func_00679F30(Thing *t);
#ifdef NON_MATCHING   /* the result shares v0 with the last tests' temps in the original */
#ifndef VERSION_F2
s32 func_00679F30(Thing *t) {
    DrawObjFull *p = t->target;
    s32 r;

    if (p == NULL) {
        return 0;
    }
    if (((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 0xFA0) {
        return 0;
    }
    if (t->act[0] == 0) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if ((s32)(t->pos[1] + 100.0f) < (s32)p->unk38[1]) {
        return 0;
    }
    r = 0;
    if (!(p->unkBA0 & GAME(0x22000178, 0x89C8))) {
        r = 1;
        if (p->act[0] == 5) {
            r = 0;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00679F30(Thing *t) {
    u8 *temp_a2;

    temp_a2 = t->target;
    if (temp_a2 == NULL) {
        return 0;
    }
    if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA0) {
        return 0;
    }
    if (t->act[0] == 0) {
        return 0;
    }
    if (t->act[0] == 2) {
        return 0;
    }
    if ((s32)(100.0f + t->pos[1]) < (s32)FIELD(temp_a2, f32, 0x3C)) {
        return 0;
    }
    return (s32)((s8)(((FIELD(temp_a2, s32, 0xBB8) & 0x8DC8) == 0)));
}
#endif
#endif
s32 func_0067A010(Thing *t);
extern s16 *D_006E5040[];           /* boxes: by unkBA7, x0 z0 x1 z1 */

/* Whether e stands in t's box unkD79 (always when it has none). */
s32 func_00678010(Thing *t, Thing *e);
#ifdef NON_MATCHING   /* the box index is sign-extended again and the ending keeps a b/nop */
s32 func_00678010(Thing *t, Thing *e) {
    s16 *b;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;

    if (t->unkD79 >= 0) {
        b = D_006E5040[t->unkD79] + t->unkBA7 * 4;
        x0 = b[0];
        z0 = b[1];
        x1 = b[2];
        z1 = b[3];
        if (e->pos[0] < x0 || !(e->pos[0] <= x1) || e->pos[2] < z0 || !(e->pos[2] <= z1)) {
            return 0;
        }
        return 1;
    }
    return 1;
}
#endif

#define ACT(a, b) t->act[0] = (a); t->act[1] = (b)

/* A kind-1 enemy's next action by its route op (unkD60[0]): mostly action 1 / 6, 1 / 13 to go
   for its target, 1 / 14 or 1 / 17 to walk on, 7 at a route point; left alone when
   func_00679F30 and func_0067A010 both say so. Then the action-change event. */
void func_00677550(Thing *t) {
    Thing *e = t->target;
    f32 d;
    f32 dx;
    f32 dz;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkD60[0]) {
    case 0:
    case 5:
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        ACT(1, 6);
        break;
    case 1:
        if (e == NULL && ((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 0xFA0) {
            ACT(1, 6);
            break;
        }
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        dx = e->pos[0] - t->pos[0];
        dz = e->pos[2] - t->pos[2];
        d = func_00341860(dx * dx + dz * dz);
        if (t->act[1] != 0xD && func_00678010(t, e) != 0 && !(d <= 50.0f)) {
            ACT(1, 0xD);
            break;
        }
        ACT(1, 6);
        break;
    case 2:
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        ACT(1, 0xE);
        break;
    case 3:
        dx = t->unkD48[0] - t->pos[0];
        dz = t->unkD48[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            ACT(7, 0);
            break;
        }
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        ACT(1, 0xE);
        break;
    case 4:
        dx = t->unkD48[0] - t->pos[0];
        dz = t->unkD48[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            ACT(7, 1);
            break;
        }
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        ACT(1, 0xE);
        break;
    case 6:
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
        ACT(1, 0x11);
        break;
    case 7:
        break;
    case 8:
        ACT(1, 6);
        break;
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}

extern void (*D_0023AD78[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 6: its sub-step's function. */
void func_006666D0(Thing *t) {
    D_0023AD78[t->act[2]](t);
}

/* Its first step: the walk motion (picked again unless coming from 1 / 6), a timer of a second. */
void func_006666F0(Thing *t) {
    t->act[2]++;
    if (t->unkBE8[1] != 6) {
        t->unkC38 = func_00679430(t);
    }
    func_00678E60(t, t->unkC38, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
    t->unkC = 60 / D_0023BF7C;
}

extern void (*D_006E57A0[])(Thing *t);  /* by kind */

/* After func_00666770's timer: like func_00677190, but kind 6 goes to action 2 / 7. */
void func_00677260(Thing *t) {
    if (func_0060EF30(t) == 0) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 2;
            t->act[1] = 7;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        return;
    }
    D_006E57A0[t->unk4](t);
}

/* Its second step: when its timer (unkE) runs out, func_00677260; at a motion's end, once the
   second has passed, func_0067A010 if it can go for its target. */
void func_00666770(Thing *t) {
    if (--t->unkC <= 0) {
        t->unkC = 0;
    }
    if (--t->unkE < 0) {
        func_00677260(t);
        return;
    }
    if (func_0055C030(t, 1.0f) == 2 && t->unkC <= 0 && func_00679F30(t) != 0) {
        func_0067A010(t);
    }
}

ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
extern void (*D_0023AD98[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 14 (walk to its route point): its sub-step's function. */
void func_00667960(Thing *t) {
    D_0023AD98[t->act[2]](t);
}

/* Its first step: heads for the point unkD6C (straight when nothing is in the way, else
   through func_00602A20, which picks the next node into unkC44), with motion 8. */
void func_00667980(Thing *t) {
    f32 from[3];
    f32 to[3];
    s32 hit;

    t->act[2]++;
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)t->unkD6C;
    from[1] += 20.0f;
    to[1] += 20.0f;
    if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
        t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
    } else {
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    }
    func_00678E60(t, 8, 0);
    func_0055C4E0(t);
    t->unkC37 = 1;
}

ret_s16 func_00346C50(const f32 *a, const f32 *b);

/* Turns t by d, at most by turn; 1 when it got all the way. */
u8 func_00679E60(Thing *t, s16 d, s16 turn) {
    u8 r;

    if (d <= turn && d >= -turn) {
        t->rot[1] += d;
        r = 1;
    } else {
        if (d > 0) {
            t->rot[1] += turn;
        } else {
            t->rot[1] -= turn;
        }
        r = 0;
    }
    return r;
}

/* Turns t toward the point to, at most by turn. */
void func_00679ED0(Thing *t, f32 *to, s16 turn) {
    func_00679E60(t, (s16)func_00346C50(t->pos, to) - t->rot[1], turn);
}

/* Its second step: walks (motion at speed 1); unless it goes for its target, turns toward the
   node unkC44 and, within 50 of it, func_00677260; a turn flag (unkD45) changes the action to
   1 / 15 or 1 / 16. */
void func_00667A80(Thing *t) {
    f32 dx;
    f32 dz;

    func_0055C030(t, 1.0f);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
        func_00677260(t);
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 0xF);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 0x10);
    }
}

extern void (*D_006E5340[])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 13 (go for its target): its sub-step's function. */
void func_00667350(Thing *t) {
    D_006E5340[t->act[2]](t);
}

/* Eases both pushes (pushA, pushB) toward 0 by 200, from the side the turn flag unkD45 says. */
void func_00679CE0(Thing *t) {
    if (t->unkD45 == 1) {
        t->pushA.v += 200;
        if (t->pushA.v > 0) {
            t->pushA.v = 0;
        }
        t->pushB.v += 200;
        if (t->pushB.v > 0) {
            t->pushB.v = 0;
        }
    } else {
        t->pushA.v -= 200;
        if (t->pushA.v < 0) {
            t->pushA.v = 0;
        }
        t->pushB.v -= 200;
        if (t->pushB.v < 0) {
            t->pushB.v = 0;
        }
    }
}

/* An enemy action (motion 0x37, then back to 1 / 0 when it ends): sets flag 4 on unk54A every
   frame; a turn flag (unkD45) past motion frame 50 calls func_00679CE0. */
void func_0066E500(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_00679370(t, GAME(0x37, 0x15), 0);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            func_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= GAME(50.0f, 90.0f))) {
            func_00679CE0(t);
        }
        break;
    }
}

f32 func_00191950(u32 a);
void func_0018FB70(f32 a, f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, u32 *kind);
typedef struct {
    u8 pad0[0x898];
    u16 unk898;                     /* 2 bits per wall kind */
} RoomWork898;
extern RoomWork898 D_00470090;
extern s16 D_00472FB0[][0x18];      /* by room variant, by wall kind */

/* A probe from t at ofs (turned by ang, from its height ofs[1]): 0 when it hits nothing, else
   the 2 bits D_00470090.unk898 keeps for the wall's kind (when the room has that kind). */
#ifndef VERSION_F2
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n) {
    f32 to[4];
    f32 m[16];
    f32 from[3];
    u32 kind;

    func_0018F7C0(m);
    func_0018FB70(func_00191950((u16)ang), m);
    func_001913A0(to, ofs, m);
    *(Vec3 *)from = *(Vec3 *)t->pos;
    from[1] += ofs[1];
    to[0] += t->pos[0];
    to[1] += t->pos[1];
    to[2] += t->pos[2];
    if (func_005494C0(from, to, hit, n, -1, 0, &kind) != 0 && (kind & 0x4000)) {
        kind = ((kind >> 16) & 0xF00) >> 8;
        if (D_00472FB0[D_00306590.unk1C][kind] > 0) {
            return (D_00470090.unk898 >> (kind * 2)) & 3;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_00470928[];
extern u8 F2_D_00476DD0[];

s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n) {
    Vec3 v2;
    Vec3 v;
    s32 spBC[0x10];         /* (what is known: its address is handed on) */
    f32 sp60[0x10];         /* (what is known: its address is handed on) */
    s32 temp_v1;

    u32 temp_a0;

    func_0018F7C0(sp60);
    func_0018FB70(func_00191950(ang & 0xFFFF), sp60);
    func_001913A0(&v.x, ofs, sp60);
    FIELD(&v2.x, f32, 0) = t->pos[0];
    FIELD(&v2.x, f32, 4) = (f32)t->pos[1];
    FIELD(&v2.x, f32, 8) = (f32)t->pos[2];
    v2.y += FIELD(ofs, f32, 4);
    v.x += t->pos[0];
    v.y += t->pos[1];
    v.z += t->pos[2];
    if (func_005494C0(&v2.x, &v.x, hit, n, -1, 0, (u32 *)spBC) != 0) {
        if (spBC[0] & 0x4000) {
            temp_a0 = (u32)(((u32)spBC[0] >> 0x10) & 0xF00) >> 8;
            spBC[0] = (s32)temp_a0;
            temp_v1 = temp_a0 * 2;
            if (FIELD((temp_v1 + (F2_D_00476DD0 + 0x930 + (D_00306590.unk1C << 6))), s16, 0) > 0) {
                return ((s32)(u16) *D_00470928 >> temp_v1) & 3;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}
#endif

/* Kind 1 picks its next idle action: 1 / 18 when something is right in front of it (a probe at
   110 up, 120 ahead), else 1 / 0..3 (0 on a coin flip, 2 / 3 by the turn flag, else 1). */
#ifndef VERSION_F2
void func_00676C30(Thing *t) {
    f32 hit[4];
    f32 n[4];
    f32 ofs[4];

    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 120.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if ((func_001ADEF0(1) & 0xFFFF) & 1) {
        t->unkBA0 = 0;
    } else if (t->unkD45 == 1) {
        t->unkBA0 = 2;
    } else if (t->unkD45 == -1) {
        t->unkBA0 = 3;
    } else {
        t->unkBA0 = 1;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676C30(Thing *t) {
    u8 frame[0x50];


    FIELD(frame, s32, 0x24) = 0x42DC0000;
    FIELD(frame, f32, 0x20) = 0.0f;
    FIELD(frame, s32, 0x28) = 0x42F00000;
    if (func_005E6200(t, (f32 *)(frame + 0x20), t->rot[1], (f32 *)(frame + 0x40), (f32 *)(frame + 0x30)) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if (func_001ADEF0(1) & 0xFFFF & 1) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 0xA;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

extern s16 D_006E5330[];            /* heading offsets, by unkC */
extern s8 D_006E5230[][8];          /* by unkBA7, by unkE >> 8 */

/* Its first step: heads for the target (around what's in the way through func_00602A20, else
   its direction plus an offset), motion 5 for a turn past a quarter, else 8; the next timers. */
#ifndef VERSION_F2
void func_00667370(Thing *t) {
    DrawObjFull *e = t->target;
    f32 from[3];
    f32 to[3];
    s32 hit;
    s16 d;

    t->act[2]++;
    t->unkC40 = 1.5f;
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)e->unk38;
    from[1] += 20.0f;
    to[1] += 20.0f;
    if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
        t->unkC39 = 1;
        t->unkC9B = func_00602A20(t->unkC44, e->unk38, t->pos);
        t->unk10 = func_00346C50(t->pos, t->unkC44);
    } else {
        t->unkC39 = 0;
        t->unk10 = t->unkBD8 + t->rot[1] + D_006E5330[t->unkC];
    }
    d = t->unk10 - t->rot[1];
    if (d >= 0x4000 || d < -0x3FFF) {
        func_00678E60(t, 5, 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
    } else {
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        t->unkC37 = 1;
    }
    t->unkC = ((s8 *)D_006E5230 + ((t->unkE >> 8) & 7))[t->unkBA7 * 8];
    t->unkE = (u8)t->unkE;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00667370(Thing *t) {
    Vec3 v2;
    Vec3 v;
    s32 sp4C[0x10];         /* (what is known: its address is handed on) */
    s16 var_v0;
    s64 temp_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    t->act[2] += 1;
    t->unkC40 = 1.5f;
    FIELD(&v2.x, f32, 0) = t->pos[0];
    FIELD(&v2.x, f32, 4) = (f32)t->pos[1];
    FIELD(&v2.x, f32, 8) = (f32)t->pos[2];
    FIELD(&v.x, f32, 0) = FIELD(temp_s0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(temp_s0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(temp_s0, f32, 0x40);
    v2.y += 20.0f;
    v.y += 20.0f;
    if (func_00549860(&v2.x, &v.x, 0x20FFFF, 0, sp4C) == 1) {
        t->unkC39 = 1;
        t->unkC9B = func_00602A20(t->unkC44, (f32 *)((u8 *)temp_s0 + 0x38), t->pos);
        var_v0 = func_00346C50(t->pos, t->unkC44);
    } else {
        t->unkC39 = 0;
        var_v0 = t->unkBD8 + t->rot[1] + D_006E5330[t->unkC];
    }
    t->unk10 = var_v0;
    temp_v0 = (s16)((t->unk10 - t->rot[1]));
    if ((temp_v0 >= 0x4000) || (temp_v0 < -0x3FFF)) {
        func_00678E60(t, 2, 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
    } else {
        func_00678E60(t, 3, 0);
        func_0055C4E0(t);
        t->unkC37 = 1;
    }
    t->unkC = (s16)FIELD(((t->unkBA7 * 8) + &(*D_006E5230)[((s16)t->unkE >> 8) & 7]), s8, 0);
    t->unkE = (s16)(u8)FIELD(t, s8, 0xE);
}
#endif

/* Action dispatchers: a sub-step's function by act[n]. */
extern void (*D_006E5200[])(Thing *t);
extern void (*D_006E5270[])(Thing *t);
extern void (*D_0023AD70[2])(Thing *t);
extern void (*D_0023AD90[2])(Thing *t);
extern void (*D_006E5300[])(Thing *t);
extern void (*D_006E5310[])(Thing *t);
extern void (*D_0023ADB0[2])(Thing *t);
extern void (*D_006E5360[])(Thing *t);
extern void (*D_006E53C0[])(Thing *t);
extern void (*D_0023ADB8[2])(Thing *t);
extern void (*D_0023ADC0[2])(Thing *t);
extern void (*D_0023ADC8[2])(Thing *t);
extern void (*D_006E53E8[])(Thing *t);
extern void (*D_006E53F8[])(Thing *t);
extern void (*D_0023ADD8[2])(Thing *t);
extern void (*D_0023ADE0[2])(Thing *t);
extern void (*D_0023ADF0[2])(Thing *t);
extern void (*D_0023ADF8[2])(Thing *t);
extern void (*D_006E5518[])(Thing *t);
extern void (*D_0023AE00[2])(Thing *t);
extern void (*D_0023AE08[2])(Thing *t);
extern void (*D_006E5530[])(Thing *t);
extern void (*D_006E55B0[])(Thing *t);
extern void (*D_006E55E0[])(Thing *t);
extern void (*D_006E4C40[])(Thing *t);
extern void (*D_0023AE28[2])(Thing *t);
extern void (*D_006E4C60[])(Thing *t);

/* An enemy action: its act[1] step's function. */
void func_006657A0(Thing *t) {
    D_006E4A10[t->act[1]](t);
}

/* An enemy action: its act[1] step's function. */
#ifndef VERSION_F2
void func_00665810(Thing *t) {
    D_006E4A10[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00726850[];

void func_00665810(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_00726850[t->act[2]])(t);
}
#endif

/* An enemy action: its act[2] step's function. */
void func_00665A20(Thing *t) {
    D_006E5200[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00666120(Thing *t) {
    D_006E5270[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_006665B0(Thing *t) {
    D_0023AD70[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00666B00(Thing *t) {
    D_0023AD90[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00666C20(Thing *t) {
    D_006E5300[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00666F90(Thing *t) {
    D_006E5310[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00667F60(Thing *t) {
    D_0023ADB0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_006681E0(Thing *t) {
    D_006E5360[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00668580(Thing *t) {
    D_006E53C0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00668A20(Thing *t) {
    D_0023ADB8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00668BC0(Thing *t) {
    D_0023ADC0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00669150(Thing *t) {
    D_0023ADC8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_006693A0(Thing *t) {
    D_006E53E8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00669510(Thing *t) {
    D_006E53F8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_006696F0(Thing *t) {
    D_0023ADD8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00669820(Thing *t) {
    D_0023ADE0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00669EC0(Thing *t) {
    D_0023ADF0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066A6D0(Thing *t) {
    D_0023ADF8[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066BF00(Thing *t) {
    D_006E5518[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066C050(Thing *t) {
    D_0023AE00[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066C190(Thing *t) {
    D_0023AE08[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066C2A0(Thing *t) {
    D_006E5530[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066D130(Thing *t) {
    D_006E55B0[t->act[2]](t);
}

/* An enemy action: its act[2] step's function. */
void func_0066D5F0(Thing *t) {
    D_006E55E0[t->act[2]](t);
}

/* An enemy action: its act[1] step's function. */
void func_00673C10(Thing *t) {
    D_006E4C40[t->act[1]](t);
}

/* An enemy action: its act[2] step's function. */
void func_00674E30(Thing *t) {
    D_0023AE28[t->act[2]](t);
}

/* An enemy action: its act[1] step's function. */
void func_006761D0(Thing *t) {
    D_006E4C60[t->act[1]](t);
}

u8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);

/* Picks t's next route node into unkC44 (unkC9B; unkC9A the one before): how 0 from the node
   nearest it, else once it is within 50 of the current one; event 0x38 for a new one. In group
   node (-1, any, when unkB9A is set). */
#ifndef VERSION_F2
void func_0060E190(Thing *t, s32 how, s8 node) {
    s32 g;
    f32 dx;
    f32 dz;

    if (t->unkB9A != 0) {
        g = -1;
    } else {
        g = node;
    }
    if (how == 0) {
        t->unkC9B = func_006022A0(t->pos, g);
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
        if (t->unkC9B != 0xFF) {
            func_00576690(t, 0x38);
        }
    } else {
        dx = t->unkC44[0] - t->pos[0];
        dz = t->unkC44[2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            t->unkC9A = t->unkC9B;
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, g, t->rot[1]);
            if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                func_00576690(t, 0x38);
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0060E190(Thing *t, s32 how, s8 node) {
    f32 temp_f0;
    f32 temp_f2;

    s64 var_s1;

    if (t->unkB9A != 0) {
        var_s1 = -1;
    } else {
        var_s1 = (s8)((s64)node);
    }
    if (how == 0) {
        t->unkC9B = func_006022A0(t->pos, (s8)(s8)var_s1);
        t->unkC9A = (s8)t->unkC9B;
        t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, (s8)(s8)var_s1, t->rot[1]);
        if ((t->unkC9B != 0xFF) && (t->unkB9C != 1)) {
            func_00576690(t, 0x38);
        }
    } else {
        temp_f2 = t->unkC44[0] - t->pos[0];
        temp_f0 = t->unkC44[2] - t->pos[2];
        if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 50.0f) {
            t->unkC9A = (s8)t->unkC9B;
            t->unkC9B = func_00602480(t->unkC44, t->pos, t->unkC9A, 0, (s8)(s8)var_s1, t->rot[1]);
            if ((t->unkC9B != 0xFF) && (t->unkB9C != 1)) {
                func_00576690(t, 0x38);
            }
        }
    }
}
#endif

/* A kind-0 enemy action's first step: motion 5, its route (func_0060E190) from node unkB9D, and
   unk10 the frame count left after the motion's length (-1 for 10 seconds or less). */
#ifndef VERSION_F2
void func_00665A40(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
    func_0060E190(t, 0, t->unkB9D);
    if (t->unkE > 600 / D_0023BF7C) {
        t->unk10 = t->unkE - (s16)(t->layers[0].unk4 - t->layers[0].unk0) / D_0023BF7C - 1;
    } else {
        t->unk10 = -1;
    }
    t->unkC37 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00665A40(Thing *t) {
    t->act[2] += 1;
    func_00678E60(t, 2, 0);
    func_0055C4E0(t);
    func_0060E190(t, 0, t->unkB9D);
    t->unk10 = (((0x258 / (s32)D_0023BF7C) < t->unkE) ? (t->unkE - ((s64)((s16)((s32)(t->layers[0].unk4 - t->layers[0].unk0))) / (s32)D_0023BF7C)) - 1 : -1);
    t->unkC37 = 0;
}
#endif

typedef struct {
    u16 m[2];
} MotionList2;

extern MotionList2 D_0023AE40;      /* (0x6F) */
extern f32 D_006F4DC0[][3];         /* by unkBA1: motion speed, ... */

/* A motion of D_0023AE40's list for t, as a number less 110; 0 when it has none. */
s32 func_00679460(Thing *t) {
    MotionList2 l = D_0023AE40;
    s32 m = func_0060E0D0(t, l.m);

    if (m != 0) {
        m -= 0x6E;
    }
    return m;
}

/* A kind-0 enemy action's second step: walks its route (func_0060E190, turning toward unkC44)
   until its timer (unkE) runs out (func_00676B70); a motion frame with flag 0x800 moves on
   with a new timer, a turn flag changes the action to 1 / 2 or 1 / 3, and at unk10 frames left
   one of D_0023AE40's motions (step 3). The motion at the speed for unkBA1. */
#ifndef VERSION_F2
void func_00665B00(Thing *t) {
    s32 m;

    if (--t->unkE < 0) {
        func_00676B70(t);
    } else {
        func_0060E190(t, 1, t->unkB9D);
        func_00679ED0(t, t->unkC44, t->unkBDA);
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            t->unkC = func_006033A0(t->unkC86);
        } else if (t->unkD45 == 1) {
            func_00678180(t, 1, 2);
        } else if (t->unkD45 == -1) {
            func_00678180(t, 1, 3);
        } else if (t->unkE == t->unk10) {
            m = func_00679460(t);
            if (m != 0) {
                t->act[2] = 3;
                func_00678E60(t, m + 5, 0);
            }
        }
    }
    func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00665B00(Thing *t) {
    s32 temp_v0_2;

    t->unkE--;
    if (t->unkE < 0) {
        func_00676B70(t);
    } else {
        func_0060E190(t, 1, t->unkB9D);
        func_00679ED0(t, t->unkC44, t->unkBDA);
        if (t->unkC94 & 0x800) {
            t->act[2] += 1;
            t->unkC = func_006033A0(t->unkC86);
        } else if (t->unkE == t->unk10) {
            temp_v0_2 = func_00679460(t);
            if (temp_v0_2 != 0) {
                t->act[2] = 3;
                func_00678E60(t, temp_v0_2 + 2, 0);
            }
        }
    }
    func_0055C030(t, *D_006F4DC0[t->unkBA1]);
}
#endif

extern f32 D_00239E70;

/* Action 1 / 13's second step: turns toward unk10 (three times as fast while walking, unkC37),
   then a turn flag changes the action to 1 / 7 or 1 / 8, else it walks on (motion 8). */
#ifndef VERSION_F2
void func_00667530(Thing *t) {
    s16 turn;

    t->unkC82 = 1;
    if (t->unkC37) {
        func_0055C030(t, D_00239E70);
        turn = t->unkBDA * 3;
    } else {
        func_0055C030(t, 1.0f);
        turn = t->unkBDA;
    }
    if (func_00679E60(t, t->unk10 - t->rot[1], turn)) {
        t->act[2]++;
        if (t->unkD45 == 1) {
            func_00678180(t, 1, 7);
        } else if (t->unkD45 == -1) {
            func_00678180(t, 1, 8);
        } else if (t->unkC37 == 0) {
            func_00678E60(t, 8, 0);
        }
        t->unkC37 = 1;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00667530(Thing *t) {
    s64 var_a2;

    t->unkC82 = 1;
    if (t->unkC37 != 0) {
        func_0055C030(t, D_00239E70);
        var_a2 = (s64)(t->unkBDA * 0x3000000000000) >> 0x30;
    } else {
        func_0055C030(t, 1.0f);
        var_a2 = (s64)t->unkBDA;
    }
    if (func_00679E60(t, (s16)(s16)(t->unk10 - t->rot[1]), (s16)var_a2) != 0) {
        t->act[2] += 1;
        if (t->unkC37 == 0) {
            func_00678E60(t, 3, 0);
        }
        t->unkC37 = 1;
    }
}
#endif

/* Action 1 / 13's third step: walks at its speed (unkC40) unless it goes for its target; after
   each motion, one timer step (and motion unkC from motion 8); moves on when the target is in
   front within 100 (unkC8C wide), the timer is out or the node is reached; on a motion frame
   with flag 0x800, a turn flag changes the action to 1 / 7 or 1 / 8. */
#ifndef VERSION_F2
void func_00667630(Thing *t) {
    f32 d;
    s16 a;
    f32 dx;
    f32 dz;

    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    if (func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]) == 1) {
        t->unkE--;
        if (t->unk520 == 8) {
            func_00678E60(t, t->unkC, 0);
            func_0055C4E0(t);
        }
    }
    if (t->unkC39) {
        dx = t->unkC44[0] - t->pos[0];
        dz = t->unkC44[2] - t->pos[2];
        d = func_00341860(dx * dx + dz * dz);
    } else {
        d = 51.0f;
    }
    a = (u32)t->unkC8C >> 1;
    if ((t->unkBD8 >= -a && t->unkBD8 <= a && t->unkBD4 < 100.0f) || t->unkE <= 0 || d <= 50.0f) {
        t->act[2]++;
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        t->act[2]++;
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 8);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_006F4DC4[];
s32 F2_func_00687AD0(Thing *arg0);

void func_00667630(Thing *t) {
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f0;
    s64 temp_a1;

    u8 var_v1;

    if (F2_func_00687AD0(t) == 0) {
        if ((s8)func_0055C030(t, t->unkC40 * FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0)) == 1) {
            t->unkE -= 1;
            if (t->unk520 == 3) {
                func_00678E60(t, (s32)t->unkC, 0);
                func_0055C4E0(t);
            }
        }
        if (t->unkC39 != 0) {
            temp_f2 = t->unkC44[0] - t->pos[0];
            temp_f0 = t->unkC44[2] - t->pos[2];
            var_f0 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        } else {
            var_f0 = 51.0f;
        }
        temp_a1 = (s16)(((u32)t->unkC8C >> 1));
        if (((t->unkBD8 >= -temp_a1) && (temp_a1 >= t->unkBD8) && (t->unkBD4 < 100.0f)) || (t->unkE <= 0) || (var_f0 <= 50.0f)) {
            var_v1 = t->act[2] + 1;
            goto block_15;
        }
        if (!(t->unkC94 & 0x800)) {
            var_v1 = t->act[2] + 1;
block_15:
            t->act[2] = var_v1;
        }
    }
}
#endif

/* Action 1 / 13's fourth step: motion 5 at speed 3, three motions long. */
void func_006677F0(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->unkE = 3;
    func_00678E60(t, GAME(5, 2), 0);
    func_0055C4E0(t);
}

extern f32 D_00239E78;

/* Its fifth: slows down (by D_00239E78 a frame, to 1) unless it goes for its target; after the
   motions (or at a turn flag), func_00677260. */
#ifndef VERSION_F2
void func_00667840(Thing *t) {
    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    if (func_0055C030(t, t->unkC40) == 2) {
        if (--t->unkE <= 0) {
            func_00677260(t);
        }
    } else if (t->unkD45 != 0) {
        func_00677260(t);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00667840(Thing *t) {
    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (F2_func_00687AD0(t) == 0) {
        if ((s8)func_0055C030(t, t->unkC40) == 2) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_00677260(t);
            }
        } else if (t->unkD45 != 0) {
            func_00677260(t);
        }
    }
}
#endif

/* Its last: func_00677260 once the motion loops. */
void func_00667910(Thing *t) {
    if (func_0055C030(t, 1.0f) == 1) {
        func_00677260(t);
    }
}

/* A kind-0 enemy action's third step (a pause): when its timer (unkC) runs out, func_00677190
   on a motion frame with flag 0x800, else back to step 1; the motion at the speed for unkBA1. */
void func_00665C30(Thing *t) {
    if (--t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
        } else {
            t->act[2] = 1;
        }
    }
    func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
}

/* Its fourth step (one of D_0023AE40's motions): walks its route on, back to step 1 (motion 5)
   once the motion is through. */
void func_00665CC0(Thing *t) {
    t->unkE--;
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][0]) > 0) {
        t->act[2] = 1;
        func_00678E60(t, GAME(5, 2), 0);
        func_0055C4E0(t);
    }
}

extern Thing D_003FFCA0[];
extern u8 D_003BD5B0[][0x1F0];      /* thrown things */
extern u8 D_003E6A30[][0xC0];

/* Who hit t: the attacker's holder (0x14A / 0x14B: type 0 players, 1 NPCs, 2 enemies by their
   set, 9 and 5 others), else the attacker (0x148 / 0x149); NULL for none or an inactive one. */
u8 *func_00605D80(Thing *t);
#ifdef NON_MATCHING   /* registers; the result is set to NULL up front in the original */
#ifndef VERSION_F2
u8 *func_00605D80(Thing *t) {
    u8 i;

    switch (FIELD(t, u8, 0x14A)) {
    case 0:
        return (u8 *)&D_00476DD0[FIELD(t, u8, 0x14B)];
    case 1:
        return (u8 *)&D_003E8230[FIELD(t, u8, 0x14B)];
    case 2:
        for (i = 0; i < 50; i++) {
            if (D_003FFCA0[i].active != 0 && FIELD(t, u8, 0x14B) == D_003FFCA0[i].set) {
                return (u8 *)&D_003FFCA0[i];
            }
        }
        break;
    case 9:
        if ((s8)D_003BD5B0[FIELD(t, u8, 0x14B)][0] != 0) {
            return D_003BD5B0[FIELD(t, u8, 0x14B)];
        }
        break;
    case 5:
        if ((s8)D_003E6A30[FIELD(t, u8, 0x14B)][0] != 0) {
            return D_003E6A30[FIELD(t, u8, 0x14B)];
        }
        break;
    default:
        switch (FIELD(t, u8, 0x148)) {
        case 0:
            return (u8 *)&D_00476DD0[FIELD(t, u8, 0x149)];
        case 1:
            return (u8 *)&D_003E8230[FIELD(t, u8, 0x149)];
        case 2:
            for (i = 0; i < 50; i++) {
                if (D_003FFCA0[i].active != 0 && FIELD(t, u8, 0x149) == D_003FFCA0[i].set) {
                    return (u8 *)&D_003FFCA0[i];
                }
            }
            break;
        case 9:
            if ((s8)D_003BD5B0[FIELD(t, u8, 0x149)][0] != 0) {
                return D_003BD5B0[FIELD(t, u8, 0x149)];
            }
            break;
        case 5:
            if ((s8)D_003E6A30[FIELD(t, u8, 0x149)][0] != 0) {
                return D_003E6A30[FIELD(t, u8, 0x149)];
            }
            break;
        }
        break;
    }
    return NULL;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 *func_00605D80(Thing *t) {
    Thing *temp_a4;
    Thing *temp_a5;
    s32 var_a4;
    s32 var_a5;
    s32 var_v1;
    s32 var_v1_2;
    u8 *var_a0;
    u8 *var_v0;

    var_v0 = NULL;
    switch (t->pad143[7]) {
    default:
        switch (t->pad143[5]) {
        case 0:
            return (u8 *)(&D_00476DD0[t->pad143[6]]);
        case 1:
            return (u8 *)((DrawObjFull *)((u8 *)D_003E8230 + (t->pad143[6] * 0x1180)));
        case 2:
            var_a4 = 0;
loop_34:
            if ((var_a4 & 0xFF) >= 0x32) {
                return NULL;
            }
            temp_a5 = &D_003FFCA0[var_a4 & 0xFF];
            var_v1 = var_a4 + 1;
            if (temp_a5->active != 0) {
                if (t->pad143[6] == temp_a5->set) {
                    return (u8 *)temp_a5;
                }
                var_v1 = var_a4 + 1;
                var_a4 = var_v1 & 0xFF;
                goto loop_34;
            }
            var_a4 = var_v1 & 0xFF;
            goto loop_34;
        case 9:
            var_a0 = D_003BD5B0[t->pad143[6]];
            if ((s8) *var_a0 != 0) {
block_39:
                var_v0 = var_a0;
            }
            return (u8 *)var_v0;
        case 5:
            var_a0 = D_003E6A30[t->pad143[6]];
            if ((s8) *var_a0 != 0) {
                goto block_39;
            }

            return (u8 *)var_v0;
        default:
            return NULL;
        }
        break;
    case 0:
        return (u8 *)(&D_00476DD0[t->pad143[8]]);
    case 1:
        return (u8 *)((DrawObjFull *)((u8 *)D_003E8230 + (t->pad143[8] * 0x1180)));
    case 2:
        var_a5 = 0;
loop_14:
        if ((var_a5 & 0xFF) >= 0x32) {
            return NULL;
        }
        temp_a4 = &D_003FFCA0[var_a5 & 0xFF];
        var_v1_2 = var_a5 + 1;
        if (temp_a4->active != 0) {
            if (t->pad143[8] == temp_a4->set) {
                return (u8 *)temp_a4;
            }
            var_v1_2 = var_a5 + 1;
            var_a5 = var_v1_2 & 0xFF;
            goto loop_14;
        }
        var_a5 = var_v1_2 & 0xFF;
        goto loop_14;
    case 9:
        var_a0 = D_003BD5B0[t->pad143[8]];
        if ((s8) *var_a0 != 0) {
            goto block_39;
        }

        return (u8 *)var_v0;
    case 5:
        var_a0 = D_003E6A30[t->pad143[8]];
        if ((s8) *var_a0 != 0) {
            goto block_39;
        }

        return (u8 *)var_v0;
    }
}
#endif
#endif
void func_006352F0(u8 *a);
s32 func_0060F0C0(Thing *t, u8 *a, s16 n);
void func_00635610(Thing *t);
void func_00679700(Thing *t);
void func_005777B0(void *a, void *b);
void func_006797D0(Thing *t);
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* by reaction */
extern u8 D_0023AD28[8];

/* Whether an enemy is in action 3 (down) at step 2, 3, 4, 6 or 8. */
#ifndef VERSION_F2
s32 func_0067A5E0(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 8;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067A5E0(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    switch (t->act[1]) {
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 7:
        return 1;
    default:
        return t->act[1] == 9;
    }
}
#endif

/* Whether an enemy in action 3 at step 0 / 1 is hit harder (unk140) than that step. */
s32 func_0067A560(Thing *t);
#ifdef NON_MATCHING   /* the compare's registers */
s32 func_0067A560(Thing *t) {
    u8 n;

    if (t->act[0] != 3) {
        return 0;
    }
    switch (t->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (n < FIELD(t, u8, 0x140)) {
        return 1;
    }
    return 0;
}
#endif

/* Whether an enemy is in action 4 at step 0, 2, 10 or 11. */
s32 func_0067A650(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 10) {
        return 1;
    }
    return t->act[1] == 11;
}

/* Whether an enemy in action 4 has its step's motion (1: 0x37, 3 / 12: 0x36, 4: 0x52, 5: 0x38,
   6: 0x3A / 0x3B) at frame 90 or past. */
s32 func_0067A6B0(Thing *t) {
    u8 s;

    if (t->act[0] != 4) {
        return 0;
    }
    s = t->act[1];
    if (s == 1 && t->unk520 == GAME(0x37, 0x15) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if ((s == 3 || s == 0xC) && t->unk520 == GAME(0x36, 0x14) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (s == 4 && t->unk520 == GAME(0x52, 0x2E) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (s == 5 && t->unk520 == GAME(0x38, 0x16) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (s == 6 && (t->unk520 == GAME(0x3A, 0x17) || t->unk520 == GAME(0x3B, 0x18)) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    return 0;
}

/* Whether an enemy can be knocked down: not down already (func_0067A5E0), nor in action 4
   steps 0, 2, 7-11. */
s32 func_0067A8A0(Thing *t);
#ifdef NON_MATCHING   /* the original keeps a0 across the leaf func_0067A5E0 (static there; func_00678750's asm still calls it) */
s32 func_0067A8A0(Thing *t) {
    if (func_0067A5E0(t)) {
        return 0;
    }
    if (t->act[0] != 4) {
        return 1;
    }
    if (t->act[1] == 0) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 0;
    }
    if (t->act[1] == 7) {
        return 0;
    }
    if (t->act[1] == 8) {
        return 0;
    }
    if (t->act[1] == 9) {
        return 0;
    }
    if (t->act[1] == 10) {
        return 0;
    }
    if (t->act[1] == 11) {
        return 0;
    }
    return 1;
}
#endif

typedef struct {
    u16 m[3];
} MotionList3;

extern MotionList3 D_0023AE48;      /* staggers from the front (0x12C..) */
extern MotionList3 D_0023AE50;      /* from behind */
extern MotionList2 D_0023AE58;      /* knock-downs from the front */
extern MotionList2 D_0023AE5C;      /* from behind */
void func_001B79B0(Thing *t, s32 se, s32 a);

/* A light stagger: one of the motions for a hit from the front or behind (0xB1F), as step 0
   with the motion's number less 300 in act[3]. */
void func_00679490(Thing *t) {
    MotionList3 l;
    MotionList3 l2;
    s32 m;

    if (FIELD(t, u8, 0xB1F) == 0) {
        l = D_0023AE48;
        m = func_0060E0D0(t, l.m);
    } else {
        l2 = D_0023AE50;
        m = func_0060E0D0(t, l2.m);
    }
    if (m != 0) {
        m -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = m;
}

/* A knock-down: motion 0x141 / 0x140 (front or behind) as step 4 (act[3] 1 / 0), else back to
   action 1; the sound 10 for a hit on the first sphere. */
void func_00679510(Thing *t) {
    MotionList2 l;
    MotionList2 l2;
    s32 m;
    s32 a;
    s32 v;

    if (FIELD(t, u8, 0xB1F) == 0) {
        l = D_0023AE58;
        m = func_0060E0D0(t, l.m);
    } else {
        l2 = D_0023AE5C;
        m = func_0060E0D0(t, l2.m);
    }
    switch (m) {
    case 0x140:
        a = 4;
        v = 0;
        break;
    case 0x141:
        a = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        a = 0;
        v = 0;
        break;
    }
    t->act[1] = a;
    t->act[3] = v;
    if (FIELD(t, u8, 0x13E) == 0) {
        func_001B79B0(t, 10, 0);
    }
}

/* An enemy staggers (action 3): kinds 6 / 9 their own step; else by the hit's strength (unk140):
   0 func_00679490 (from a walk often with flag 0x10), 1 step 1, 2 func_00679510 and 1. */
s32 func_006795C0(Thing *t);
#ifdef NON_MATCHING   /* the default's return of r and the motion switch's last compare */
#ifndef VERSION_F2
s32 func_006795C0(Thing *t) {
    s32 r = 0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 5;
    } else if (t->unk4 == 9) {
        t->act[1] = 7;
    } else {
        switch (FIELD(t, u8, 0x140)) {
        case 0:
            func_00679490(t);
            switch (t->unk520) {
            case 0x67:
            case 0x66:
            case 8:
            case 5:
                if ((func_001ADEF0(1) & 0xFFFF) % 100 >= 0x15) {
                    t->act[3] |= 0x10;
                }
                break;
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            func_00679510(t);
            if (t->act[3] != 0) {
                FIELD(t, u8, 0xBA3) = 1;
            } else {
                FIELD(t, u8, 0xBA3) = 2;
            }
            r = 1;
            break;
        default:
            return r;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006795C0(Thing *t) {
    s32 var_s0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    var_s0 = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
    } else {
        switch (t->pad140[0]) {
        case 0:
            func_00679490(t);
            if ((((u32)(t->unk520 - 2) < 3) || (t->unk520 == 5)) && (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) >= 0x15)) {
                t->act[3] |= 0x10;
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            func_00679510(t);
            t->unkBA3 = (t->act[3] != 0) ? 1 : 2;
            var_s0 = 1;
            break;
        }
    }
    return var_s0;
}
#endif
#endif

/* An enemy hit this frame: who hit it (and from behind, 0xB1F), its reaction's function, then
   by its action whether it dies (func_00679700 / func_006797D0), staggers (func_006795C0) or
   shrugs it off (func_005777B0); a death's motion and its set's state, a fall's event 9. */
#ifdef NON_MATCHING   /* first draft (checked with accesscmp): field addressing, the reaction table read once */
s32 func_00678750(Thing *t, s32 n) {
    s8 fall = 0;
    u8 k = 0;
    u8 dead;
    u8 *a;
    u8 m;

    a = func_00605D80(t);
    FIELD(t, u8 *, 0x11C) = a;
    if (FIELD(t, u8, 0xB1E) == 1) {
        FIELD(t, u8, 0xB1E) = 0;
        if (a != NULL && (a[2] == 0 || a[2] == 1)) {
            a[0xB1E] = 6;
        }
    }
    if (a != NULL) {
        FIELD(t, u8, 0xB1F) = (u16)((u16)((s16)func_00346C50(t->pos, (f32 *)(a + 0x38)) - t->rot[1]) + 0x4000) >> 15;
    } else {
        FIELD(t, u8, 0xB1F) = 0;
    }
    if (FIELD(t, u8, 0xB9B) & 1) {
        D_006F74F0[FIELD(t, u8, 0x141)](t, 0x11);
    } else {
        D_006F74F0[FIELD(t, u8, 0x141)](t, 1);
    }
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(a);
    }
    dead = func_0060F0C0(t, a, 1000);
    if ((t->unk4 == 6 || t->unk4 == 9) && dead == 2) {
        dead = 0;
    }
    if (func_0067A8A0(t) && (FIELD(t, u8, 0x143) & 0x10)) {
        if (!(D_0071A030[t->set].unk45 & 8)) {
            func_00554600(t, 3);
        }
        D_0071A030[t->set].unk45 |= 8;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (t->act[0] == 2) {
        FIELD(t, u8, 0x115) |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                if (FIELD(t, u8 *, 0xB24) != NULL) {
                    FIELD(t, u8 *, 0xB24)[0xB1E] = 6;
                    FIELD(t, u8, 0xB1E) = 6;
                }
                func_00635610(t);
                if (dead) {
                    func_00679700(t);
                } else {
                    fall = func_006795C0(t);
                }
            } else if (dead) {
                func_00679700(t);
            } else if ((FIELD(t, u8, 0xCEF) && FIELD(t, u8, 0x140) == 1) || FIELD(t, u8, 0x140) == 2) {
                fall = func_006795C0(t);
            } else {
                FIELD(t, u8, 0xCEF) = 1;
                func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
            }
            break;
        case 2:
            if (t->act[2] < 4) {
                if (FIELD(t, u8 *, 0xB24) != NULL) {
                    FIELD(t, u8 *, 0xB24)[0xB1E] = 6;
                    FIELD(t, u8, 0xB1E) = 6;
                }
                func_00635610(t);
                if (dead) {
                    func_00679700(t);
                } else {
                    fall = func_006795C0(t);
                }
            } else if (dead) {
                func_00679700(t);
            } else {
                func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
            }
            break;
        case 8:
            if (t->act[2] < 5) {
                if (FIELD(t, u8 *, 0xB24) != NULL) {
                    FIELD(t, u8 *, 0xB24)[0xB1E] = 6;
                    FIELD(t, u8, 0xB1E) = 6;
                }
                func_00635610(t);
                FIELD(t, s16, 0x544) = 0;
                func_00679700(t);
                dead = 1;
            } else {
                func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
                return 1;
            }
            break;
        default:
            if (dead) {
                func_00679700(t);
            } else {
                fall = func_006795C0(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (func_0067A5E0(t)) {
            func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
        } else if (dead) {
            func_00679700(t);
        } else if (func_0067A560(t)) {
            fall = func_006795C0(t);
        } else {
            func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
        }
    } else if (t->act[0] == 4) {
        if (func_0067A650(t)) {
            if (dead == 1) {
                func_006797D0(t);
            } else {
                func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
            }
        } else if (func_0067A6B0(t)) {
            if (dead) {
                func_00679700(t);
            } else if (FIELD(t, u8, 0x140) == 1 || FIELD(t, u8, 0x140) == 2) {
                fall = func_006795C0(t);
            } else {
                func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
            }
        } else if (dead) {
            func_006797D0(t);
            k = 1;
        } else if (FIELD(t, u8, 0x140) == 2) {
            func_006797D0(t);
            fall = 1;
            k = 1;
        } else {
            func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
        }
    } else if (dead) {
        func_00679700(t);
    } else {
        fall = func_006795C0(t);
        if (t->unk4 == 6 || t->unk4 == 9) {
            func_005777B0(D_0023AD28, (u8 *)t + 0xD1C);
        }
    }
    if (dead == 1) {
        if (t->unk4 == 6) {
            m = 8;
        } else if (t->unk4 == 9) {
            m = 9;
        } else if (func_0067A830(t)) {
            m = FIELD(t, u8, 0xBA3) == 1 ? 0xB : 0xA;
        } else {
            m = FIELD(t, u8, 0xBA3) == 1 ? 2 : 0;
        }
        func_00577CA0(t, m);
        D_0071A030[t->set].unk45 = 1;
    } else if (dead == 2 || fall != 0) {
        if (t->unk4 == 6) {
            t->act[0] = 3;
            t->act[1] = 6;
        } else {
            D_0071A030[t->set].unk45 = 2;
            if (FIELD(t, u8, 0xBA3) == 1) {
                FIELD(t, u8, 0xB9E) = 2;
            } else {
                FIELD(t, u8, 0xB9E) = 0;
            }
            func_00576690(t, 9);
        }
    }
    if (t->act[0] == 4) {
        t->act[3] = k;
    }
    return 1;
}
#endif

/* Reaction 0: nothing. */
void func_00603FF0(Thing *t, s32 a) {
}


/* A push on a hit (func_006037B0's): a kind and two amounts. */
typedef struct {
    s32 k;              /* 0x0 */
    f32 x;              /* 0x4 */
    f32 y;              /* 0x8 */
} HitPush;

extern u8 D_006F6F20[][3][4][2];    /* by reaction mode, by hit sphere, at random: bone, amount */
extern u8 D_006F75B0[][4][2];       /* (mode 0x13) */
extern u8 D_006F7550[][4][2];       /* (mode 0x1D) */
extern u8 D_006F7580[][4][2];       /* (mode 0x2B, with unkBBA) */
void func_006037B0(Thing *t, HitPush *p, f32 *push);
void func_001911F0(Mat44 *m, Vec3 *dir, Vec3 *up);
void func_00542590(Thing *t, f32 *pos);
void func_005AC3D0(Thing *t, Mat44 *m, f32 *pos, s32 kind);

#define FLINCH_BONE(tbl)                                                              \
    do {                                                                              \
        u8 *e_ = tbl[FIELD(t, u8, 0x13E)][r];                                         \
        m = *bones[e_[0]];                                                            \
        p.y = (s8)tbl[FIELD(t, u8, 0x13E)][r][1];                                     \
    } while (0)

/* Reaction 1-11 (mode: 1, or 0x11 in caution): a bone picked at random for the hit sphere
   (unk13E) pushed by its amount, sideways by 2 for some (0xC29) or the other way from behind
   (0xB1F); turned to face away from the blow (unk12C) and handed to func_005AC3D0 with the
   kind's reaction (9 is 3 except for kind 1, which takes 7; kinds 6, 7, 10, 18, 36 take 8 for
   1 and 3; kind 0x2B with unkBBA 11 / 12). */
void func_006039D0(Thing *t, u8 mode);
#ifdef NON_MATCHING   /* first draft (checked with accesscmp): the table rows are indexed afresh each time in the original */
void func_006039D0(Thing *t, u8 mode) {
    Mat44 m;
    Vec3 up;
    HitPush p;
    f32 push[4];
    Vec3 dir;
    f32 pos[3];
    Mat44 **bones;
    u8 r;
    u8 k;

    r = (func_001ADEF0(1) & 0xFFFF) & 3;
    bones = (Mat44 **)((u8 *)t->model + 0x820);
    p.x = 0.0f;
    switch (mode) {
    case 0x13:
        FLINCH_BONE(D_006F75B0);
        p.x /= 2.0f;
        break;
    case 0x1D:
        FLINCH_BONE(D_006F7550);
        break;
    case 0x2B:
        if (FIELD(t, u16, 0xBBA) != 0) {
            FLINCH_BONE(D_006F7580);
        } else {
            FLINCH_BONE(D_006F6F20[mode]);
        }
        break;
    default:
        FLINCH_BONE(D_006F6F20[mode]);
        break;
    }
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    p.k = 0;
    if (FIELD(t, u8, 0xC29) == 1 || FIELD(t, u8, 0xC29) == 2) {
        p.x = 2.0f * p.y;
        p.y = 0.0f;
    } else if (FIELD(t, u8, 0xB1F) == 2) {
        p.y *= -1.0f;
    }
    func_006037B0(t, &p, push);
    pos[0] += push[0];
    pos[1] += push[1];
    pos[2] += push[2];
    dir.x = -1.0f * FIELD(t, f32, 0x12C);
    dir.y = -1.0f * FIELD(t, f32, 0x130);
    dir.z = -1.0f * FIELD(t, f32, 0x134);
    func_0018F7C0((f32 *)&m);
    up.y = 1.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    dir.y = 0.0f;
    func_001911F0(&m, &dir, &up);
    k = FIELD(t, u8, 0x141);
    if (k == 9 && t->kind != 1) {
        k = 3;
    }
    switch (t->kind) {
    case 0x2B:
        if (FIELD(t, u16, 0xBBA) != 0 && k != 6) {
            k = FIELD(t, u8, 0x13E) == 4 ? 0xC : 0xB;
        }
        break;
    case 0x1B:
        func_00542590(t, pos);
        break;
    case 0x24:
    case 0x12:
    case 0xA:
    case 7:
    case 6:
        if (k == 1 || k == 3) {
            k = 8;
        }
        break;
    case 1:
        if (k == 9) {
            k = 7;
        } else if (k == 3 && FIELD(t, u8, 0x13E) == 0 && FIELD(t, u8, 0x140) == 2) {
            k = 7;
        }
        break;
    }
    func_005AC3D0(t, &m, pos, k);
}
#endif

void func_006352B0(u8 *a);
extern s16 D_006F6EE0[4][8];        /* by difficulty, by unkC28: the stagger build-up per hit */

/* A hit of more than 40: the enemy's stagger build-up (unkC2E) grows (by 200 for kind 0x2B
   with unkBBA); 1 then, else 0. */
#ifndef VERSION_F2
s32 func_0060EA80(Thing *t) {
    if (FIELD(t, s32, 0x138) > 0x28) {
        if (t->kind == 0x2B && FIELD(t, u16, 0xBBA) != 0) {
            t->unkC2E += 200;
        } else {
            t->unkC2E = t->unkC2E + D_006F6EE0[D_0048BF60.unkBA & 3][FIELD(t, u8, 0xC28)];
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_007374B0[];

s32 func_0060EA80(Thing *t) {
    s16 temp_a4;

    if ((t->kind == 0x2B) && (t->def != 0)) {
        t->unkC2E += 0xC8;
    } else {
        temp_a4 = FIELD(t, s16, 0xC52);
        if (temp_a4 > 0) {
            t->unkC2E += (s16)(((s32)(temp_a4 * FIELD(((t->unkC28 * 2) + (F2_D_007374B0 + ((D_0048BF60.unkBA & 3) * 0x10))), u16, 0)) / 100));
            FIELD(t, s16, 0xC52) = 0;
        }
    }
    return 1;
}
#endif

/* An enemy takes this frame's damage (unk138) off its health (0x7FFF: can't be hurt): 1 when
   it dies (only when it is ours, func_0060EF30; else it keeps 1), 2 when it lives on and its
   damage taken lately (unkC2E, func_0060EA80) reaches n; else 0. */
#ifndef VERSION_F2
s32 func_0060F0C0(Thing *t, u8 *a, s16 n) {
    s32 r = 0;
    s32 die = 0;
    s16 hp = t->hp;

    if (hp != 0x7FFF && hp > 0) {
        t->hp = hp - FIELD(t, s16, 0x138);
        if (hp > 0 && t->hp <= 0) {
            die = 1;
        }
    } else if (hp < 0) {
        die = 1;
    }
    if (die) {
        if (func_0060EF30(t)) {
            func_006352B0(a);
            r = 1;
        } else {
            t->hp = 1;
        }
    }
    if (func_0060EF30(t) && t->hp > 0) {
        func_0060EA80(t);
        if (t->unkC2E >= n) {
            r = 2;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00615CB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

s32 func_0060F0C0(Thing *t, u8 *a, s16 n) {
    s16 temp_v1;
    s32 var_s0;
    s32 var_v0;

    u8 var_v1;

    temp_v1 = t->hp;
    var_s0 = 0;
    if ((temp_v1 != 0x7FFF) && (temp_v1 > 0)) {
        t->hp = temp_v1 - FIELD(t, s16, 0x138);
        if ((temp_v1 > 0) && (t->hp <= 0)) {
            if (func_0060EF30(t) != 0) {
                t->unkC94 |= 0x4000;
                F2_func_00615CB0((u8 *)&D_0071A030[t->set], 1, (s32)t->pad143[5], (s32)t->pad143[6], (s32)t->pad143[7], (s32)t->pad143[8]);
                var_v1 = t->pad143[7];
                if (var_v1 == 0xFF) {
                    var_v1 = t->pad143[5];
                }
                if (!(var_v1 & 0xFF)) {
                    func_00576690(t, 4);
                }
                func_006352B0(a);
                var_s0 = 1;
                t->hp = -1;
            } else {
                t->hp = 1;
            }
        }
    } else if (temp_v1 <= 0) {
        var_s0 = 1;
    }
    if (func_0060EF30(t) != 0) {
        var_v0 = var_s0;
        if (t->hp > 0) {
            func_0060EA80(t);
            if (t->unkC2E >= n) {
                var_s0 = 2;
            }
            goto block_19;
        }
    } else {
block_19:
        var_v0 = var_s0;
    }
    return var_v0;
}
#endif

extern void (*D_006E4AF0[])(Thing *t);

void func_0066D840(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_006E4AF0[t->act[1]](t);
}

s32 func_006057B0(Thing *t, u8 n);
void func_00678100(Thing *t);

#ifndef VERSION_F2
void func_0066D890(Thing *t) {
    if (t->act[3] & 0x10) {
        D_0071A030[t->set].unk45 &= ~0x10;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006057B0(t, t->unkC24);
        func_00678E60(t, (t->act[3] & 0xF) + 0x13, (s8)(t->act[3] >> 4));
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678100(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066D890(Thing *t) {
    if (t->act[3] & 0x10) {
        *(D_0071A075 + (t->set * 0x60)) &= 0xEF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006057B0(t, t->unkC24);
        func_00678E60(t, (t->act[3] & 0xF) + 7, (s8)((s8)((t->act[3] >> 4))));
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_00678100(t);
        }
        break;
    }
}
#endif

void func_00679960(Thing *t, s8 n F2_ARG(s32 third));

void func_0066D970(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006057B0(t, t->unkC24);
        if (t->unkB1F == 0) {
            func_00678E60(t, GAME(0x21, 0xB), 0);
        } else {
            func_00678E60(t, GAME(0x22, 0xC), 0);
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678100(t);
        }
        break;
    }
}

#ifndef VERSION_F2
void func_0066DA20(Thing *t) {
    t->unkC94 |= 0x201;
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, 0x29, 0, 16.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            if (func_0067A830(t)) {
                func_00678180(t, 4, 0xB);
            } else {
                func_00678180(t, 4, 2);
            }
        } else if (t->unkD45 != 0 && t->layers[0].unk0 > 100.0f) {
            func_00679960(t, 1 F2_ARG(0));
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066DA20(Thing *t) {
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
        t->unk32 = 0xFF;
    }
    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, 0x11, 0, 16.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            if (func_0067A830(t) != 0) {
                func_00678180(t, 4, 0xB);
                return;
            }
            func_00678180(t, 4, 2);
            return;
        }
        if ((t->unkD45 != 0) && !(t->layers[0].unk0 <= 100.0f)) {
            func_00679960(t, 1, 0);
        }
        break;
    }
}
#endif

void func_0066DB40(Thing *t) {
    t->unkC94 |= 0x201;
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkB1F == 0) {
            func_00678E60(t, 0x21, 0);
        } else {
            func_00678E60(t, 0x22, 0);
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x29, 0);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) > 0) {
            if (func_0067A830(t)) {
                func_00678180(t, 4, 0xB);
            } else {
                func_00678180(t, 4, 2);
            }
        } else if (t->unkD45 != 0 && t->layers[0].unk0 > 100.0f) {
            func_00679960(t, 1 F2_ARG(0));
        }
        break;
    }
}

void func_0066DCD0(Thing *t) {
    t->unkC94 |= 0x201;
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBA3 == 2) {
            func_00678E60(t, 0x25, 0);
        } else {
            func_00678E60(t, 0x26, 0);
        }
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            if (t->unkBA3 == 2) {
                if (func_0067A830(t)) {
                    func_00678180(t, 4, 0xA);
                } else {
                    func_00678180(t, 4, 0);
                }
            } else {
                if (func_0067A830(t)) {
                    func_00678180(t, 4, 0xB);
                } else {
                    func_00678180(t, 4, 2);
                }
            }
        } else if (t->unkD45 != 0 && t->layers[0].unk0 > 100.0f) {
            func_00679960(t, t->act[3] & 1 F2_ARG(0));
        }
        break;
    }
}

#ifndef VERSION_F2
void func_0066DE60(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[0x21] |= 1;
        func_00678E60(t, 0x1B, 0);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00677260(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066DE60(Thing *t) {
    t->unk54A = 0xD;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[0x21] |= 1;
        func_00678E60(t, 0x3F, 0);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_00677260(t);
        }
        break;
    }
}
#endif

void func_0066DEF0(Thing *t) {
    t->unk54A = 0x24;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[0x21] |= 1;
        func_00678E60(t, GAME(0x25, 0x3E), 0);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 8);
        }
        break;
    }
}

void func_0066DFD0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 10;
        func_00678E60(t, GAME(0x33, 0x13), 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00678100(t);
        }
        break;
    }
}

void func_0066E070(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, GAME(0x4B, 0x27), 0, 46.0f);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 9);
        }
        break;
    }
}

extern u8 D_006F7B20[];

/* Whether it grabs its target (chance n/32): marks it and picks the grab's timers. */
s32 func_006057B0(Thing *t, u8 n) {
    DrawObjFull *o;

    if (!(u8)func_0060EF30(t)) {
        return 0;
    }
    if (t->unkC94 & 0x20) {
        return 0;
    }
    if (t->unkB9C == 1) {
        return 0;
    }
    if ((func_001ADEF0(1) & 0xFFFF & 0x1F) >= n) {
        return 0;
    }
    o = t->unk11C;
    if (o->unk1E2 != t->scenario) {
        return 0;
    }
    if (o->type != 0 && o->type != 1) {
        return 0;
    }
    if (o->active == 0) {
        return 0;
    }
    if (func_00634640(o, 0) != 0) {
        return 0;
    }
    if (func_00636F60(o) != 0) {
        return 0;
    }
    if (o->unkBA0 & 8) {
        return 0;
    }
#ifdef VERSION_F2
    if (!(o->unkCE8 & 0xFF000000)) {
        return 0;
    }
#endif
    t->target = o;
    t->unkC94 |= 0x20;
    D_0071A030[t->set].unk45 |= 0x20;
    func_006050D0(t);
    t->unkC26 = o->kind;
    if (o->type == 0) {
        t->target = &D_00476DD0[o->unk6];
        t->unkC25 = 0;
    } else {
        t->target = &D_003E8230[o->unk6];
        t->unkC25 = 1;
    }
    ((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] = 0x1FFF;
    t->unkC30 = (s16)D_006F7B20[t->kind] * (s16)(60 / D_0023BF7C);
    t->unkC32 = 300 / D_0023BF7C;
    return 1;
}

/* A small twitch (0x14 bytes, two at Thing 0xD1C): which bone, on, for how long. */
typedef struct {
    u8 pad0[0x10];
    u8 on;      /* 0x10 */
    u8 id;      /* 0x11: 0xFF none */
    u8 time;    /* 0x12 */
    u8 pad13;
} Twitch;

/* An enemy shrugs a hit off: two twitches from a random pair of tbl. */
void func_005777B0(void *tbl, void *w) {
    s8 i;
    u8 *p = (u8 *)tbl + (func_001ADEF0(1) & 0xFFFF & 3) * 2;
    Twitch *tw = w;

    for (i = 0; i < 2; i++) {
        tw[i].id = p[i];
        tw[i].on = 1;
        tw[i].time = 2 / D_0023BF7C;
        if (tw[i].id == 0xFF) {
            tw[i].on = 0;
        }
    }
}

s32 func_00605BB0(Thing *t, u8 n);

/* Back to its idle action (func_00677260 when func_00605BB0 says so; step 0x19 for kind 9). */
void func_00678100(Thing *t) {
    if (func_00605BB0(t, t->unkD55)) {
        func_00677260(t);
    } else if (t->unk4 == 9) {
        func_00678180(t, 1, 0x19);
    } else {
        func_00678180(t, 1, 0);
    }
}

void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);

/* Whether pos is within the arc a (0x10000 the whole circle) around t's heading. */
s32 func_006055F0(Thing *t, f32 *pos, u32 a);
#ifdef NON_MATCHING   /* the two headings swap registers (a0/v1) */
s32 func_006055F0(Thing *t, f32 *pos, u32 a) {
    s16 ang[4];
    u32 d;
    u32 g, r;

    if (a == 0x10000) {
        return 1;
    }
    func_00346CD0(ang, t->pos, pos);
    r = (u16)t->rot[1];
    g = (u16)ang[1];
    d = r - g;
    if (r < g) {
        d = g - r;
        if (d > 0x8000) {
            d = 0x10000 - g;
        }
    } else if (d > 0x8000) {
        d = 0x10000 - r;
    }
    return d <= a / 2;
}
#endif

/* Whether o is in reach to be grabbed: no further than r, func_006055F0 (a: the angle), and
   either close (300) and flagged 0x20000000 or not func_005797A0. n isn't used. */
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n);
#ifdef NON_MATCHING   /* the 300 compare: ours c.le.s+bc1f, the original c.lt.s+bc1t */
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r, u8 n) {
    f32 d;

    if (func_00634640(o, 0) != 0) {
        return 0;
    }
    if (o->unkBA0 & 8) {
        return 0;
    }
    if (func_00636F60(o) != 0) {
        return 0;
    }
    if (a == 0) {
        return 0;
    }
    switch (o->type) {
    case 0:
        d = func_005794A0(t, o->kind);
        break;
    case 1:
        d = func_00579870(t, o->kind);
        break;
    }
    if (!(r < d)) {
        if (func_006055F0(t, o->unk38, a)) {
            if (!(d > 300.0f) && (o->unkBA0 & GAME(0x20000000, 0x800))) {
                return 1;
            } else if (!(func_005797A0(t, o->kind) & 0xFF)) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
#endif
extern u8 D_0023AFC8[8];

/* Whether it keeps hold of the one it grabbed (by func_00603640): notices it again and picks
   the hold's timers. */
s32 func_00605BB0(Thing *t, u8 n) {
    DrawObjFull *o;
    s16 r;

    if (!(u8)func_0060EF30(t)) {
        return 0;
    }
    if (!(t->unkC94 & 0x20)) {
        return 0;
    }
    if (t->unkB9C == 1) {
        return 0;
    }
    o = t->unk11C;
    if (func_00603640(t, o, 0x10000, t->unkBCC, n)) {
        func_006050D0(t);
        t->unkC26 = o->kind;
        if (o->type == 0) {
            t->target = &D_00476DD0[o->unk6];
            t->unkC25 = 0;
        } else {
            t->target = &D_003E8230[o->unk6];
            t->unkC25 = 1;
        }
        ((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] = 0x1FFF;
        t->unkC94 |= 0x20;
        D_0071A030[t->set].unk45 |= 0x20;
        r = D_0023AFC8[func_001ADEF0(0) & 0xFFFF & 7];
        t->unkC30 = (s16)r * (s16)(60 / D_0023BF7C);
        t->unkC32 = 300 / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Walks toward its target: action kind 7 / 8 by its turn flag (left / right), else 4. */
void func_006780C0(Thing *t) {
    if (t->unkD45 == 1) {
        t->act[1] = 7;
    } else if (t->unkD45 == -1) {
        t->act[1] = 8;
    } else {
        t->act[1] = 4;
    }
}

/* Picks its next action toward its target: 1 / 0 when it hardly noticed it (under 4000); 1 / 0x1D
   facing a wall right in front when the target is flagged 0x20000000 and close (150; turned to the
   wall's normal); else unless func_00679F30 and func_0067A010 both say so: 1 / 0x12 with something
   right in front, 1 / 6 within 150, else func_006780C0's. */
#ifndef VERSION_F2
void func_00677320(Thing *t) {
    DrawObjFull *o = t->target;
    f32 hit[4];
    f32 n[4];
    f32 ofs[4];
    f32 zero[4];
    u8 *p = (u8 *)zero;
    u32 i = 12;
    f32 dx, dz;

    if (p != NULL) {
        do {
            *p = 0;
            i--;
            p++;
        } while (i != 0);
    }
    if (o == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (((s16 (*)[10])t->unkBF8)[(u8)t->unkC25][t->unkC26] < 4000) {
        func_00678180(t, 1, 0);
        return;
    }
    if ((o->unkBA0 & GAME(0x20000000, 0x800)) && t->unkBD4 <= 150.0f) {
        ofs[1] = 110.0f;
        ofs[0] = 0.0f;
        ofs[2] = 120.0f;
        if (func_005E6200(t, ofs, func_00346C50(t->pos, o->unk38), hit, n) == 2) {
            t->unk9A = func_00346C50(n, zero);
            func_00678180(t, 1, 0x1D);
            return;
        }
    }
    if (func_00679F30(t) == 0 || func_0067A010(t) == 0) {
        ofs[0] = 0.0f;
        ofs[1] = 110.0f;
        ofs[2] = 150.0f;
        if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
            func_00678180(t, 1, 0x12);
            return;
        }
        dx = ((f32 *)o->unk38)[0] - t->pos[0];
        dz = ((f32 *)o->unk38)[2] - t->pos[2];
        dx = func_00341860(dx * dx + dz * dz);
        t->act[0] = 1;
        if (!(dx <= 150.0f)) {
            func_006780C0(t);
        } else {
            t->act[1] = 6;
        }
        func_006782F0(t);
        func_0067A370(t, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);

void func_00677320(Thing *t) {
    u8 frame[0x70];
    f32 *var_a0;
    s32 var_v1;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    var_a0 = (f32 *)(frame + 0x30);
    var_v1 = 0xC;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (temp_s0 != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA0) {
            func_00678180(t, 1, 0);
            return;
        }
        if (FIELD(temp_s0, s32, 0xBB8) & 0x800) {
            if (t->unkBD4 <= 150.0f) {
                FIELD(frame, s32, 0x44) = 0x42DC0000;
                FIELD(frame, f32, 0x40) = 0.0f;
                FIELD(frame, s32, 0x48) = 0x42F00000;
                if (func_005E6200(t, (f32 *)(frame + 0x40), (s16)((s16)(func_00346C50(t->pos, (const f32 *)((u8 *)temp_s0 + 0x38)))), (f32 *)(frame + 0x60), (f32 *)(frame + 0x50)) == 2) {
                    t->unk9A = func_00346C50((const f32 *)(frame + 0x50), (const f32 *)(frame + 0x30));
                    func_00678180(t, 1, 0x1D);
                    return;
                }
            }
            goto block_10;
        }
block_10:
        if (F2_func_00687AD0(t) == 0) {
            FIELD(frame, f32, 0x40) = 0.0f;
            FIELD(frame, s32, 0x44) = 0x42DC0000;
            FIELD(frame, s32, 0x48) = 0x43160000;
            if (func_005E6200(t, (f32 *)(frame + 0x40), t->rot[1], (f32 *)(frame + 0x60), (f32 *)(frame + 0x50)) == 1) {
                func_00678180(t, 1, 0x12);
                return;
            }
            t->act[0] = 1;
            if (F2_func_00615C30((u8 *)temp_s0 + 0x38, (u8 *) t->pos, 150.0f) == 0) {
                var_v0 = 4;
            } else {
                var_v0 = 0x1F;
            }
            t->act[1] = var_v0;
            func_006782F0(t);
            func_0067A370(t, 0);
        }
    }
}
#endif

s8 func_00579C60(Thing *t);

/* Whether it lunges for its target (action 2 / the kind of lunge; 1 when it did): by the height
   between them (dy), within reach (100 / 150) by func_00603640. Kind 9 only when func_00579C60
   and further than 30 (2 / 5); on floor 1 a coin flip of 3 (100) and 12 (150). */
s32 func_0067A010(Thing *t) {
    DrawObjFull *o = t->target;
    s32 r = 0;
    s8 a;
    f32 dy;
    f32 reach;

    if (!func_0060EF30(t)) {
        return 0;
    }
    if (o == NULL) {
        return 0;
    }
    dy = ((f32 *)o->unk38)[1] - t->pos[1];
    if (t->unk4 == 9) {
        if (func_00579C60(t)) {
            if (!(t->unkBD4 <= 30.0f) && dy <= 25.0f && !(dy < -25.0f)) {
                if (func_00603640(t, o, 0x2AA8, 100.0f, t->unkD55)) {
                    func_00678180(t, 2, 5);
                    r = 1;
                }
            }
        }
        return r;
    }
    a = -1;
    if (t->unk174 == 1) {
        if ((s8)((func_001ADEF0(1) & 0xFFFF) % 100) >= 50) {
            reach = 150.0f;
            a = 12;
        } else {
            reach = 100.0f;
            a = 3;
        }
    } else if (dy <= 150.0f) {
        if (!(dy <= 25.0f)) {
            reach = 150.0f;
            a = 12;
        } else if (!(dy < -25.0f)) {
            if (!func_00579C60(t)) {
                if (func_001ADEF0(1) & 0xFFFF & 1) {
                    reach = 150.0f;
                    a = 12;
                } else {
                    reach = 150.0f;
                    a = 9;
                }
            } else {
                s8 x = (func_001ADEF0(1) & 0xFFFF) % 100;

                if (x < 20) {
                    reach = 150.0f;
                    a = 12;
                } else if (x < 40) {
                    reach = 150.0f;
                    a = 9;
                } else {
                    reach = 150.0f;
                    a = 6;
                }
            }
        } else {
            reach = 100.0f;
            a = 3;
        }
    }
    if (a >= 0) {
        if (func_00603640(t, o, 0x10000, reach, t->unkD55)) {
            func_00678180(t, 2, a);
            r = 1;
        }
    }
    return r;
}

void func_005ABBE0(f32 r, f32 *pos, Thing *t, s32 n);
/* A wall's 2 bits from D_00470090.unk898, as func_005E6200 gives them, for a hit kind. */
s32 func_005E6370(u32 kind);
#ifdef NON_MATCHING   /* the inner return 0: ours shares the delay slot */
#ifndef VERSION_F2
s32 func_005E6370(u32 kind) {
    if (kind & 0x4000) {
        kind = ((kind >> 16) & 0xF00) >> 8;
        if (D_00472FB0[D_00306590.unk1C][kind] > 0) {
            return (D_00470090.unk898 >> (kind * 2)) & 3;
        }
        return 0;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005E6370(u32 kind) {
    s32 temp_a0;

    if (kind & 0x4000) {
        temp_a0 = ((u32)((kind >> 0x10) & 0xF00) >> 8) * 2;
        if (FIELD((temp_a0 + (F2_D_00476DD0 + 0x930 + (D_00306590.unk1C << 6))), s16, 0) > 0) {
            return ((s32)(u16) *D_00470928 >> temp_a0) & 3;
        }

        return 0;
    }
    return 0;
}
#endif
#endif

/* Heads for its target: a = 0 picks a route node toward it (func_00602A20). Else every fourth
   frame it looks: with the way blocked (a wall between them, or something 55 ahead) back to a
   route node, else straight at the target (unkC39 1, unkC44 its position). Off the straight way,
   a new node once within 50 of the current one. Event 0x38 for a new node. */
void func_0060E2D0(Thing *t, s32 a);
#ifdef NON_MATCHING   /* six branch delay slots the original fills and ours leaves as nop */
#ifndef VERSION_F2
void func_0060E2D0(Thing *t, s32 a) {
    DrawObjFull *o = t->target;
    f32 to[4];
    f32 probe[4];
    f32 out[4];
    f32 from[3];
    s32 hit;
    u8 blocked;
    f32 dx;
    f32 dz;

    if (a == 0) {
        t->unkC9D = 4;
        t->unkC39 = 0;
        t->unkC9B = func_00602A20(t->unkC44, o->unk38, t->pos);
        if (t->unkC9B != 0xFF && t->unkB9C != 1) {
            func_00576690(t, 0x38);
        }
    } else {
        if (--t->unkC9D <= 0) {
            t->unkC9D = 4;
            *(Vec3 *)from = *(Vec3 *)t->pos;
            *(Vec3 *)to = *(Vec3 *)o->unk38;
            from[1] += 20.0f;
            to[1] += 20.0f;
            probe[0] = 0.0f;
            probe[1] = 0.0f;
            probe[2] = 55.0f;
            func_006037B0(t, (HitPush *)probe, out);
            probe[0] = t->pos[0] + out[0];
            probe[1] = t->pos[1] + out[1];
            probe[2] = t->pos[2] + out[2];
            t->unkC9C = 0;
            func_005ABBE0(50.0f, probe, t, 1);
            blocked = 0;
            if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
                switch (func_005E6370(hit)) {
                case 2:
                    break;
                default:
                    blocked = 1;
                    break;
                }
            }
            if (blocked || t->unkC9C != 0) {
                if (t->unkC39 != 0) {
                    t->unkC39 = 0;
                    t->unkC9B = func_00602A20(t->unkC44, o->unk38, t->pos);
                    if (t->unkC9B == 0xFF) {
                        return;
                    }
                    func_00576690(t, 0x38);
                }
            } else if (t->unkC39 == 0) {
                t->unkC39 = 1;
                *(Vec3 *)t->unkC44 = *(Vec3 *)o->unk38;
            } else {
                *(Vec3 *)t->unkC44 = *(Vec3 *)o->unk38;
            }
        }
        if (t->unkC39 == 0) {
            dx = t->unkC44[0] - t->pos[0];
            dz = t->unkC44[2] - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
                t->unkC9B = func_00602A20(t->unkC44, o->unk38, t->pos);
                if (t->unkC9B != 0xFF && t->unkB9C != 1) {
                    func_00576690(t, 0x38);
                }
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0060E2D0(Thing *t, s32 a) {
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    s32 sp8C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f2;

    u8 *temp_s2;

    temp_s2 = t->target;
    if (a == 0) {
        t->unkC9D = 4;
        t->unkC39 = 0;
        t->unkC9B = func_00602A20(t->unkC44, (f32 *)((u8 *)temp_s2 + 0x38), t->pos);
        if (t->unkC9B == 0xFF) {
        }
    } else {
        t->unkC9D--;
        if (((s8)(t->unkC9D)) <= 0) {
            t->unkC9D = 4;
            FIELD(&v4.x, f32, 0) = t->pos[0];
            FIELD(&v4.x, f32, 4) = (f32)t->pos[1];
            FIELD(&v4.x, f32, 8) = (f32)t->pos[2];
            FIELD(&v3.x, f32, 0) = FIELD(temp_s2, f32, 0x38);
            FIELD(&v3.x, f32, 4) = (f32)FIELD(temp_s2, f32, 0x3C);
            FIELD(&v3.x, f32, 8) = (f32)FIELD(temp_s2, f32, 0x40);
            v2.x = 0.0f;
            v4.y += 20.0f;
            v3.y += 20.0f;
            v2.y = 0.0f;
            v2.z = 55.0f;
            func_006037B0(t, (HitPush *)&v2.x, &v.x);
            v2.x = t->pos[0] + v.x;
            v2.y = t->pos[1] + v.y;
            v2.z = t->pos[2] + v.z;
            t->unkC9C = 0;
            func_005ABBE0(50.0f, &v2.x, t, 1);
            if (((((func_00549860(&v4.x, &v3.x, 0x20FFFF, 0, sp8C) == 1) && (func_005E6370((u32)sp8C[0]) != 2) && ((t->kind != 0x2D) || !(((u32)(sp8C[0] & 0xFFFF0000) >> 0x10) & 0x800))) ? 1 : 0) != 0) || (t->unkC9C != 0)) {
                if (t->unkC39 != 0) {
                    t->unkC39 = 0;
                    t->unkC9B = func_00602A20(t->unkC44, (f32 *)((u8 *)temp_s2 + 0x38), t->pos);
                    if (t->unkC9B == 0xFF) {
                        return;
                    }
                }
                goto block_18;
            }
            if (t->unkC39 == 0) {
                t->unkC39 = 1;
                t->unkC44[0] = FIELD(temp_s2, f32, 0x38);
                t->unkC44[1] = FIELD(temp_s2, f32, 0x3C);
            } else {
                t->unkC44[0] = FIELD(temp_s2, f32, 0x38);
                t->unkC44[1] = FIELD(temp_s2, f32, 0x3C);
            }
            t->unkC44[2] = FIELD(temp_s2, f32, 0x40);
            goto block_18;
        }
block_18:
        if (t->unkC39 == 0) {
            temp_f2 = t->unkC44[0] - t->pos[0];
            temp_f0 = t->unkC44[2] - t->pos[2];
            if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 50.0f) {
                t->unkC9B = func_00602A20(t->unkC44, (f32 *)((u8 *)temp_s2 + 0x38), t->pos);
            }
        }
    }
}
#endif
#endif

/* A kind-1 enemy's step after 1 / 4 (walking at it): keeps walking (motion at speed 1.5 x
   unkBA1's [1]) toward unkC44; else the step D_006E5230 picks: 5 that motion (unkD60[1]), else
   motion 8 and the next sub-step. */
#ifndef VERSION_F2
void func_00666140(Thing *t) {
    t->unkC40 = 1.5f;
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
        t->act[2] = 2;
        func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
        t->unkC9D = 0;
        func_0060E2D0(t, 1);
        func_00679ED0(t, t->unkC44, t->unkBDA);
        return;
    }
    if ((t->unkD60[1] = ((s8 *)D_006E5230 + t->unkC)[t->unkBAC[0] * 8]) == 5) {
        t->act[2] = 2;
        func_00678E60(t, t->unkD60[1], 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        t->unkC37 = 1;
    }
    func_0060E2D0(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239DFC;
extern f32 D_006F4DC4[];

void func_00666140(Thing *t) {
    s8 temp_v1;

    t->unkC40 = D_00239DFC;
    if ((t->unkBE8[0] == 1) && (t->unkBE8[1] == 4)) {
        t->act[2] = 2;
        func_0055C030(t, t->unkC40 * FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0));
        t->unkC9D = 0;
        func_0060E2D0(t, 1);
        func_00679ED0(t, t->unkC44, t->unkBDA);
        return;
    }
    temp_v1 = FIELD(((t->unkBAC[0] * 8) + &(*D_006E5230)[t->unkC]), s8, 0);
    t->unkD60[1] = (s16)temp_v1;
    if (temp_v1 == 2) {
        t->act[2] = 2;
        func_00678E60(t, (s32)t->unkD60[1], 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
    } else {
        t->act[2] += 1;
        func_00678E60(t, 3, 0);
        func_0055C4E0(t);
        t->unkC37 = 1;
    }
    func_0060E2D0(t, 0);
}
#endif

/* Its walk toward the target (after func_00666140): on with func_0060E2D0 and turning toward
   unkC44; unless it lunges, func_00677260 when the target is in front (within half its view
   unkC8C) and under 100 away, or without flag 0x800; else 1 / 7 or 1 / 8 by its turn flag, or
   at the motion's end the step's motion (unkD60[1]) again. */
#ifndef VERSION_F2
void func_00666270(Thing *t) {
    s8 done = func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
    s16 h;

    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    h = (u32)t->unkC8C >> 1;
    if (t->unkBD8 >= -h && t->unkBD8 <= h && t->unkBD4 < 100.0f) {
        func_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        func_00677260(t);
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 8);
    } else if (done == 1) {
        t->act[2]++;
        func_00678E60(t, t->unkD60[1], 0);
        func_0055C4E0(t);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00687AD0(Thing *arg0);

void func_00666270(Thing *t) {
    s64 temp_a1;

    s64 temp_s0;

    temp_s0 = (s8)(func_0055C030(t, t->unkC40 * FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0)));
    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (F2_func_00687AD0(t) == 0) {
        temp_a1 = (s16)(((u32)t->unkC8C >> 1));
        if ((t->unkBD8 >= -temp_a1) && (temp_a1 >= t->unkBD8) && (t->unkBD4 < 100.0f)) {
            func_00677260(t);
            return;
        }
        if (!(t->unkC94 & 0x800)) {
            func_00677260(t);
            return;
        }
        if ((s8)temp_s0 == 1) {
            t->act[2] += 1;
            func_00678E60(t, (s32)t->unkD60[1], 0);
            func_0055C4E0(t);
        }
    }
}
#endif

/* As func_00666270 for the other step: without flag 0x800 back to 1 / 5 (1 / 0 when that step's
   motion was 5); at the motion's end, func_00677260 once its count unkE runs out. */
#ifndef VERSION_F2
void func_00666400(Thing *t) {
    s8 done = func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
    s16 h;

    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    h = (u32)t->unkC8C >> 1;
    if (t->unkBD8 >= -h && t->unkBD8 <= h && t->unkBD4 < 100.0f) {
        func_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        if (t->unkD60[1] != 5) {
            func_00678180(t, 1, 5);
        } else {
            func_00678180(t, 1, 0);
        }
    } else if (t->unkD45 == 1) {
        func_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 8);
    } else if (done == 1) {
        if (--t->unkE <= 0) {
            func_00677260(t);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00666400(Thing *t) {
    s64 temp_a1;

    s64 temp_s0;

    temp_s0 = (s8)(func_0055C030(t, t->unkC40 * FIELD(((u8 *)D_006F4DC4 + (t->unkBA1 * 0xC)), f32, 0)));
    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (F2_func_00687AD0(t) == 0) {
        temp_a1 = (s16)(((u32)t->unkC8C >> 1));
        if ((t->unkBD8 >= -temp_a1) && (temp_a1 >= t->unkBD8) && (t->unkBD4 < 100.0f)) {
            func_00677260(t);
            return;
        }
        if (!(t->unkC94 & 0x800)) {
            if (t->unkD60[1] != 2) {
                func_00678180(t, 1, 5);
                return;
            }
            func_00678180(t, 1, 0);
            return;
        }
        if ((s8)temp_s0 == 1) {
            t->unkE--;
            if (t->unkE <= 0) {
                func_00677260(t);
            }
        }
    }
}
#endif

/* The first step of 1 / 5: motion 5 at speed 3, three times (unkE). */
void func_006665D0(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->unkE = 3;
    func_00678E60(t, GAME(5, 2), 0);
    func_0055C4E0(t);
}

/* The second: slows down (by D_00239E78 a frame, to 1); after the motions (or at a turn flag),
   func_00676B70. */
void func_00666620(Thing *t) {
    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (func_0055C030(t, t->unkC40) == 2) {
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
    } else if (t->unkD45 != 0) {
        func_00676B70(t);
    }
}

/* 1 / 6's first step: motion 0xC (or 0xB without unkC37). */
void func_00666850(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    func_0055C4E0(t);
}

s16 func_006034E0(s16 d, s16 max);

/* Its second: turns toward the target (up to unkBDA a frame, half without unkC37) and back to
   func_00677260 when the turn flag isn't 1; after the motions, once unkE runs out. */
void func_006668B0(Thing *t) {
    s32 turn;

    if (func_0055C030(t, D_006F4DC0[t->unkBA1][0]) == 2) {
        if (--t->unkE < 0) {
            func_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            turn = t->unkBDA;
        } else {
            turn = t->unkBDA / 2;
        }
        t->rot[1] += func_006034E0(t->unkBD8, turn);
        if (t->unkD45 != 1) {
            func_00677260(t);
        }
    }
}

/* 1 / 7's first step: motion 0xE (or 0xD without unkC37). */
void func_006669C0(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    func_0055C4E0(t);
}

/* Its second: as func_006668B0, for the turn flag -1. */
void func_00666A20(Thing *t) {
    s32 turn;

    if (func_0055C030(t, D_006F4DC0[t->unkBA1][0]) == 2) {
        if (--t->unkE < 0) {
            func_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            turn = t->unkBDA;
        } else {
            turn = t->unkBDA / 2;
        }
        t->rot[1] += func_006034E0(t->unkBD8, turn);
        if (t->unkD45 != -1) {
            func_00677260(t);
        }
    }
}

/* 1 / 8's first step: motion 0x46, unkBA3 1. */
void func_00666B20(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x46, 0);
    func_0055C4E0(t);
    t->unkBA3 = 1;
}

/* Its second: lunges (2 / 5) at a target closer than 150 that isn't in motion 0x90 (with flag
   0x800), else turns toward it; the motion at unkBA1's speed. */
void func_00666B70(Thing *t) {
    DrawObjFull *o = t->target;

    if (t->unkBD4 < 150.0f && (t->unkC94 & 0x800) && o != NULL && o->unk54F != 0x90) {
        func_00678180(t, 2, 5);
    } else {
        t->rot[1] += func_006034E0(t->unkBD8, t->unkBDA);
    }
    func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
}

/* As func_00667980 for the third step: motion 0xC (0xB without unkC37). */
void func_00667B90(Thing *t) {
    f32 from[3];
    f32 to[3];
    s32 hit;

    t->act[2]++;
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)t->unkD6C;
    from[1] += 20.0f;
    to[1] += 20.0f;
    if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
        t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
    } else {
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    }
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    func_0055C4E0(t);
}

/* Its fourth: turns toward unkC44 unless it lunges; func_00677260 within 50 of it or when the
   turn flag isn't 1. */
void func_00667CA0(Thing *t) {
    f32 dx;
    f32 dz;

    func_0055C030(t, 1.0f);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) <= 50.0f || t->unkD45 != 1) {
        func_00677260(t);
    }
}

/* The same for the other side: motion 0xE (0xD without unkC37). */
void func_00667D90(Thing *t) {
    f32 from[3];
    f32 to[3];
    s32 hit;

    t->act[2]++;
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)t->unkD6C;
    from[1] += 20.0f;
    to[1] += 20.0f;
    if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
        t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
    } else {
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    }
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    func_0055C4E0(t);
}

/* As func_00667CA0, for the turn flag -1. */
void func_00667EA0(Thing *t) {
    f32 dx;
    f32 dz;

    func_0055C030(t, 1.0f);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) <= 50.0f || t->unkD45 != -1) {
        func_00677260(t);
    }
}

/* Heads for the point unkD6C: straight when a probe toward it (20 up, as far as it is) hits a
   wall or nothing is in the way, else through the route nodes (func_00602A20); motion 8. */
void func_00667F80(Thing *t) {
    f32 hit2[3];
    s32 h;
    f32 n[4];
    f32 ofs[4];
    f32 from[4];
    f32 to[4];
    f32 dx;
    f32 dz;

    t->act[2]++;
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)t->unkD6C;
    from[1] += 20.0f;
    to[1] += 20.0f;
    dx = to[0] - from[0];
    dz = to[2] - from[2];
    ofs[2] = func_00341860(dx * dx + dz * dz);
    ofs[1] = 20.0f;
    ofs[0] = 0.0f;
    if (func_005E6200(t, ofs, func_00346C50(from, to), hit2, n) == 1 ||
        func_00549860(from, to, 0x20FFFF, 0, &h) != 1) {
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    } else {
        t->unkC9A = t->unkC9B;
        t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
    }
    func_00678E60(t, 8, 0);
    func_0055C4E0(t);
    t->unkC37 = 1;
}

extern f32 D_00239D80;

/* The next: walks (motion at D_00239D80) toward unkC44 unless it lunges; 1 / 0x12 with something
   right in front (110 up, 100 ahead), func_00677260 within 50. */
void func_006680F0(Thing *t) {
    f32 hit[4];
    f32 n[4];
    f32 ofs[4];
    f32 d;
    f32 dx;
    f32 dz;

    func_0055C030(t, D_00239D80);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    d = func_00341860(dx * dx + dz * dz);
    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 100.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
        func_00678180(t, 1, 0x12);
    } else if (d <= 50.0f) {
        func_00677260(t);
    }
}

extern s16 D_006E5380[][4];         /* by unkBA7: a point to go to */

/* Its first step toward the point of its set (D_006E5380): motion 5. */
void func_00668A40(Thing *t) {
    t->act[2]++;
    t->unkD6C[0] = D_006E5380[t->unkBA7][0];
    t->unkD6C[1] = D_006E5380[t->unkBA7][1];
    t->unkD6C[2] = D_006E5380[t->unkBA7][2];
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
}

/* Its second: straight at it unless it lunges, func_00676B70 within 50. */
#ifndef VERSION_F2
void func_00668B00(Thing *t) {
    f32 dx;
    f32 dz;

    *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    func_0055C030(t, 1.0f);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
        func_00676B70(t);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);

void func_00668B00(Thing *t) {
    t->unkC44[0] = t->unkD6C[0];
    t->unkC44[1] = t->unkD6C[1];
    t->unkC44[2] = t->unkD6C[2];
    func_0055C030(t, 1.0f);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if ((F2_func_00687AD0(t) == 0) && (F2_func_00615C30((u8 *) t->unkC44, (u8 *) t->pos, 50.0f) != 0)) {
        func_00676B70(t);
    }
}
#endif

/* A route step: motion 5 and its route from node unkB9D. */
void func_00669170(Thing *t) {
    t->act[2]++;
    func_0060E190(t, 0, t->unkB9D);
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
}

/* Walking its route, turning toward unkC44. */
void func_006691C0(Thing *t) {
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    func_0055C030(t, 1.0f);
}

extern s16 (*D_0023AD68[2])[5];     /* by unkD58, by unkBAC[3]: a point to go to */

/* Its route step toward the point D_0023AD68 gives (func_00677260 when it has none): as
   func_00667980. */
void func_00668BE0(Thing *t) {
    f32 from[3];
    f32 to[3];
    s32 hit;
    s16 (*p)[5];

    t->act[2]++;
    if (t->unkD58 < 0) {
        func_00677260(t);
        return;
    }
    p = D_0023AD68[t->unkD58];
    t->unkD6C[0] = p[t->unkBAC[3]][0];
    t->unkD6C[1] = p[t->unkBAC[3]][1];
    t->unkD6C[2] = p[t->unkBAC[3]][2];
    *(Vec3 *)from = *(Vec3 *)t->pos;
    *(Vec3 *)to = *(Vec3 *)t->unkD6C;
    from[1] += 20.0f;
    to[1] += 20.0f;
    if (func_00549860(from, to, 0x20FFFF, 0, &hit) == 1) {
        t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
    } else {
        *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
    }
    func_00678E60(t, 8, 0);
    func_0055C4E0(t);
    t->unkC37 = 1;
}

/* Its walk there: turning toward unkC44 (unless at a motion's end it lunges), func_00677260
   within 50. */
void func_00668D70(Thing *t) {
    f32 dx;
    f32 dz;

    if (func_0055C030(t, 1.0f) == 2 && func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = t->unkC44[0] - t->pos[0];
    dz = t->unkC44[2] - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
        func_00677260(t);
    }
}

/* Appears: shown, motion 0, at its set's place. */
#ifndef VERSION_F2
void func_00669250(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    func_00678E60(t, 0, 0);
    func_0055C4E0(t);
    t->pos[0] = D_0071A030[t->set].pos[0];
    t->pos[1] = D_0071A030[t->set].pos[1];
    t->pos[2] = D_0071A030[t->set].pos[2];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00249D98[];

void func_00669250(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    ((s16 (*)(Thing *)) F2_D_00249D98[t->act[2]])(t);
}
#endif

extern void (*D_0023AD80[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 6: motion speed 8 (unk54A), then its sub-step's function. */
void func_00666820(Thing *t) {
    t->unk54A = 8;
    D_0023AD80[t->act[2]](t);
}

extern void (*D_0023AD88[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 7: motion speed 8 (unk54A), then its sub-step's function. */
void func_00666990(Thing *t) {
    t->unk54A = 8;
    D_0023AD88[t->act[2]](t);
}

extern void (*D_0023ADA0[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 15: motion speed 8 (unk54A), then its sub-step's function. */
void func_00667B60(Thing *t) {
    t->unk54A = 8;
    D_0023ADA0[t->act[2]](t);
}

extern void (*D_0023ADA8[2])(Thing *t);  /* by act[2] */

/* A kind-1 enemy's action 1 / 16: motion speed 8 (unk54A), then its sub-step's function. */
void func_00667D60(Thing *t) {
    t->unk54A = 8;
    D_0023ADA8[t->act[2]](t);
}

extern void (*D_006E5210[])(Thing *t);  /* by act[2] */

/* A kind-0 enemy action: unk54A 8, then its sub-step's function. */
void func_00665D60(Thing *t) {
    t->unk54A = 8;
    D_006E5210[t->act[2]](t);
}

extern void (*D_006E5220[])(Thing *t);  /* by act[2] */

/* A kind-0 enemy action: unk54A 8, then its sub-step's function. */
void func_00665F40(Thing *t) {
    t->unk54A = 8;
    D_006E5220[t->act[2]](t);
}

void func_00677190(Thing *t);

/* The first step: motion 0xB, unkC37 0. */
void func_00665D90(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xB, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

/* The second: after the motions, func_00676B70 once unkE runs out; with flag 0x800 on to the
   next step with a wait (func_006033A0); else at no turn flag func_00676B70. */
void func_00665DE0(Thing *t) {
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][0]) == 2) {
        if (--t->unkE < 0) {
            func_00676B70(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    } else if (t->unkD45 == 0) {
        func_00676B70(t);
    }
}

/* The third: once the wait unkC runs out, func_00677190 with flag 0x800, else back to the
   second step; the motion at unkBA1's speed. */
void func_00665EB0(Thing *t) {
    if (--t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
        } else {
            t->act[2] = 1;
        }
    }
    func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
}

/* The other side's first step: motion 0xD, unkC37 0. */
void func_00665F70(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xD, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

/* Its second: as func_00665DE0. */
void func_00665FC0(Thing *t) {
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][0]) == 2) {
        if (--t->unkE < 0) {
            func_00676B70(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    } else if (t->unkD45 == 0) {
        func_00676B70(t);
    }
}

/* Its third: as func_00665EB0. */
void func_00666090(Thing *t) {
    if (--t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
        } else {
            t->act[2] = 1;
        }
    }
    func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
}

/* d, at most max either way. */
#ifdef NON_MATCHING   /* registers */
s16 func_006034E0(s16 d, s16 max) {
    if (d >= 0) {
        return d > max ? max : d;
    }
    return d < (s16)-max ? (s16)-max : d;
}
#endif

/* Is it dead for good (its set's 0x44)? */
s32 func_0067A830(Thing *t) {
    extern u8 D_0071A074[][0x60];

    if (t->hp > 0) {
        return 0;
    }
    return D_0071A074[t->set][0] == 1;
}

/* The one thing t's arms hold (unkB24), if a player or a partner, becomes its target; else nobody (0). */
#ifndef VERSION_F2
s32 func_00579C10(Thing *t) {
    u8 *o = FIELD(t, u8 *, 0xB24);
    s32 r = 0;

    if (o != NULL && (o[2] == 0 || o[2] == 1)) {
        r = 1;
    }
    if (r) {
        t->unkC26 = FIELD(t, u8, 0xB1D);
        t->target = o;
    } else {
        FIELD(t, u8, 0xB1E) = 0;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00579C10(Thing *t) {
    s32 var_v0;
    s32 temp_a1;
    u8 *temp_a2;

    temp_a2 = t->unkB24;
    var_v0 = 0;
    if ((temp_a2 != NULL) && ((temp_a1 = FIELD(temp_a2, u8, 2), (temp_a1 == 0)) || (temp_a1 == 1))) {
        if (temp_a1 == 1) {
            t->unkC25 = 1;
        } else {
            t->unkC25 = 0;
        }
        var_v0 = 1;
    }
    if (var_v0 != 0) {
        t->unkC26 = t->unkB1D;
        t->target = temp_a2;
        return var_v0;
    }
    t->unkB1E = 0;
    return var_v0;
}
#endif

extern u16 D_00389692;          /* enemies we have beaten */
extern u32 D_0023BE14;          /* players */

void func_0034B7D0(s32 kind, s32 a, s32 b);

/* t is beaten: who did it (unk14A/B, or 148/9) counts it, and it is noted for the results when
   that is us or it was one of us who had turned. */
#ifdef NON_MATCHING   /* register swap */
#ifndef VERSION_F2
void func_00635610(Thing *t) {
    DrawObjFull *v = FIELD(t, DrawObjFull *, 0xB24);
    DrawObjFull *o;

    if (FIELD(t, u8, 0x148) != 0) {
        if (FIELD(t, u8, 0x14A) != 0 || FIELD(t, u8, 0x14B) >= D_0023BE14) {
            return;
        }
        o = &D_00476DD0[FIELD(t, u8, 0x14B)];
    } else {
        if (FIELD(t, u8, 0x149) >= D_0023BE14) {
            return;
        }
        o = &D_00476DD0[FIELD(t, u8, 0x149)];
    }
    if (v == NULL || v->active == 0) {
        return;
    }
    if (v->visible == 0) {
        return;
    }
    if (v->type != 0 || o->unkB98 != v->unkB98) {
        if (func_001AF540(o) == 1) {
            D_00389692++;
            if (v->type == 0) {
                func_0034B7D0(7, v->unkB98, 0);
            }
        }
        if (func_001AF540(v) == 1 && v->type == 0) {
            func_0034B7D0(8, o->unkB98, 0);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00635610(Thing *t) {
    DrawObjFull *temp_s1;
    s32 var_a0;

    u8 *temp_s0;

    temp_s0 = t->unkB24;
    if (t->pad143[5] != 0) {
        if (t->pad143[7] == 0) {
            if (t->pad143[8] < (u32)D_0023BE14) {
                var_a0 = t->pad143[8] * 0x1100;
                goto block_6;
            }
        }
    } else {
        if (t->pad143[6] < (u32)D_0023BE14) {
            var_a0 = t->pad143[6] * 0x1100;
block_6:
            temp_s1 = (DrawObjFull *)((u8 *)D_00476DD0 + var_a0);
            if ((temp_s0 != NULL) && (FIELD(temp_s0, s8, 0) != 0)) {
                if (FIELD(temp_s0, s8, 1) == 0) {
                    return;
                }
                if (FIELD(temp_s0, u8, 2) == 0) {
                    if (temp_s1->kind != FIELD(temp_s0, u8, 3)) {
                        goto block_13;
                    }
                } else {
block_13:
                    if (func_001AF540(temp_s1) == 1) {
                        D_00389692 += 1;
                        if (FIELD(temp_s0, u8, 2) == 0) {
                            func_0034B7D0(7, (((FIELD(temp_s0, u8, 0xBB0) & 0xF) << 0xC) | (FIELD(temp_s0, u16, 0xBC8) & 0xFFF)) & 0xFFFF, 0);
                        }
                    }
                    if ((func_001AF540((DrawObjFull *) temp_s0) == 1) && (FIELD(temp_s0, u8, 2) == 0)) {
                        func_0034B7D0(8, (((temp_s1->unkB98 & 0xF) << 0xC) | (temp_s1->unkBB4 & 0xFFF)) & 0xFFFF, 0);
                    }
                    if (temp_s1->type == 0) {
                        temp_s1->unk1078_[2] = 0;
                        temp_s1->unk1078_[1] = 0;
                    }
                    if (FIELD(temp_s0, u8, 2) == 0) {
                        FIELD(temp_s0, s8, 0x1097) = 0;
                        FIELD(temp_s0, s8, 0x1096) = 0;
                    }
                    if (temp_s1->type == 0) {
                        if (FIELD(temp_s0, u8, 2) != 0) {
                            return;
                        }
                        temp_s1->unk1078_[1] = FIELD(temp_s0, u8, 3) + 1;
                        FIELD(temp_s0, s8, 0x1097) = (s8)(temp_s1->kind + 1);
                    }
                }
            }
        }
    }
}
#endif
#endif

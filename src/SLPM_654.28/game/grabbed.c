#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "actions.h"
#include "thing.h"
#include "enemy.h"

/* GAME.BIN: a player or an NPC held by an enemy (action 5, unk54F 0xB0), by the kind of hold (act[1],
   D_006DD850): each frame's step. The enemy's own side is zombieattack.c and the like; the two follow each
   other through unkB1E. 4 of the 22 are the zombies': 0 from the front, 1 from behind ... */

void func_00191410(f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 a);
f32 func_00191690(const f32 *v);
void func_00191750(f32 *v);
f32 func_00191A70(f32 x);
void func_00191C20(f32 *q, f32 *m);
u16 func_001ADEF0(s32 n);
s32 func_001AF340(s32 player);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind F2_ARG(s32 bone));
s16 func_00346C50(const f32 *a, const f32 *b);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void func_005A4E70(DrawObjFull *o, MotRef *a, MotRef *b, f32 f);
u8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w);
void func_005A6630(DrawObjFull *o, s32 a);
void func_005A9960(u8 *o, s32 id, u8 kind);
void func_005ADB20(DrawObjFull *o);
void func_005C5A90(DrawObjFull *o, s32 a);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s32 func_0060D820(Thing *t);
s32 func_0062DA50(DrawObjFull *o, void *t, s32 a);
void func_0062E1E0(DrawObjFull *o, s32 a);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s32 func_0062E6A0(DrawObjFull *o, u16 n, s8 how);
void func_0062ED10(DrawObjFull *o, s32 what);
Thing *func_00631920(u8 a, u8 b);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_006AC7D0(void);
s16 func_005F36F0(Thing *t);
void func_00619630(DrawObjFull *o, f32 *out, const f32 *ofs);
void func_00636770(DrawObjFull *o, u8 n);
void func_00636AD0(DrawObjFull *o F2_ARG(s32 how));

extern f32 D_00239CD0;
extern f32 D_00239D30;
extern f32 D_00239DD0;
extern f32 D_0023AC8C;
extern s32 D_0023AC90;
extern f32 D_0023AC94;
extern Thing D_003FFCA0[];
extern Vec3 D_006DBDA0;
extern MotRef D_006DC460[];
extern u8 D_006DD1A0[];
extern u8 D_006DD1C0[];
extern MotRef D_006DD1E0[];
extern MotRef D_006DD210[];
extern MotRef D_006DD270[];
extern MotRef D_006DD2D0[];
extern MotRef D_006DD340[];
extern MotRef D_006DD390[];
extern MotRef D_006DD3D0[];
extern MotRef D_006DD410[];
extern MotRef D_006DD440[];
extern MotRef D_006DD460[];
extern MotRef D_006DD4A0[];
extern MotRef D_006DD4C0[];
extern MotRef D_006DD4E0[];
extern MotRef D_006DD530[];
extern MotRef D_006DD590[];
extern MotRef D_006DD5E0[];
extern MotRef D_006DD610[];
extern MotRef D_006DD630[];
extern MotRef D_006DD690[];
extern MotRef D_006DD6F0[];
extern MotRef D_006DD710[];
extern MotRef D_006DD760[];
extern MotRef D_006DD7B0[];
extern MotRef D_006DD7D0[];
extern MotRef D_006DD830[];
extern void (*D_006DD850[])(DrawObjFull *o);
extern Vec3 D_006DD8A8;
extern Vec3 D_006DD8B8;
extern Vec3 D_006DD8C8;
extern Vec3 D_006DD8D8;
extern Vec3 D_006DD8E8;
extern Vec3 D_006DD8F8;
extern f32 D_006DD910[2][3];
extern f32 D_006E6C50[];
extern u16 D_006F9BE0[][4][8];
extern u16 D_006FA7E0[][4][8];
extern u8 D_006FB3E0[][4];
extern EnemySet D_0071A030[];

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* The enemy that has hold of o moves along with it. */
#define CARRY(o, t) \
    if (t != NULL) { \
        *(Vec3 *)t->unkB28 = *(Vec3 *)(o)->unkCF4; \
    }

/* x (0) or z (2) of bone n of thing t. */
#define BONE_AT(t, n, i) (FIELD((t)->model, f32 *, 0x820 + (n) * 4)[12 + (i)])

/* It turns to heading a in unkE frames. */
#define TURN_TO(o, a) \
    (o)->unkC4E = (s16)((u16)(a) - (u16)(o)->unk92) / (o)->unkE;

/* Action a, step b. */
#define NEW_ACT(o, a, b, c, d) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = d; \
    func_00635920(o)

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

#ifdef NON_MATCHING   /* first draft */
s16 func_005F36F0(Thing *t) {
    Vec3 v = D_006DBDA0;
    f32 zero[3];
    f32 m[16];

    clear((u8 *)zero, 0xC);
    if (t->unkBA3 != 2) {
        return t->rot[1];
    }
    func_00191590(&v.x, D_00239D30 * (t->rot[1] & 0xFFFF) / 65536.0f);
    func_00191C20((f32 *)((u8 *)t + GAME(0xD18, 0xD30)), m);
    func_00191410(&v.x, m);
    return func_00346C50(zero, &v.x);
}
#endif

/* It is let go: down (without health left it dies there), on the side its bone 21 points. */

s32 func_0060F1C0(DrawObjFull *o) {
    return 0;
}

void func_0060F1D0(DrawObjFull *o) {
}

void func_0060F220(DrawObjFull *o) {
}

s32 func_0060F250(DrawObjFull *o) {
    return 0;
}

void func_0060F280(DrawObjFull *o) {
}

s32 func_0060F2D0(void *unused, Thing *t) {
    DrawObjFull *o = t->target;

    if (o == NULL) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (t->unkBF8[o->kind] < ((t->kind == 1) ? 4000 : 250)) {
        return 0;
    }
    return 1;
}

/* Which way a crawling (unkBA3 2) enemy's body lies; else its heading. */

/* Held: by the kind of hold. */
#ifndef VERSION_F2
void func_0060F340(DrawObjFull *o) {
    o->unkBA0 |= GAME(0x20000, 0x4000000);
    o->unkBA0 |= GAME(0x02000000, 0x8000);
    o->unkBD0 = 0;
    o->unkBA0 |= GAME(0x200, 0x400);
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        o->unkBA4 |= 0x400000;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0060F340(DrawObjFull *o) {
    o->unkBA0 |= 0x04000000;
    o->unkBD0 = 0;
    o->unkBA0 |= 0x400;
    o->unkBA0 |= 0x8000;
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        o->unkBA4 |= 0x400000;
        o->unkF4[0x21] |= 1;
        o->unk548 &= ~1;
        o->unkB90 = 0.0f;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
            o->unkFA8 = 0;
        }
    }
    ((s16 (*)(DrawObjFull *)) D_006DD850[o->act[1]])(o);
}
#endif

void func_0060F3F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0060F3F0(DrawObjFull *o) {
    Thing *temp_v0;
    Thing *t;
    f32 var_f0;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 3;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD1E0[(u8)o->unkB99 * 3]);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unkC34 = *(Vec3 *)o->unk38;
        func_0055C4E0(o);
        break;
    case 3:
        o->act[2]++;
        func_00636770(o, 2);
    case 4:
        if (o->unk10 != 0) {
            func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
            o->unk10 -= 1;
        }
        if (o->unkE != 0) {
            o->unkE--;
            o->unk92 += o->unkC4E;
            if (o->unkE == 0) {
                o->unk92 = func_005F36F0(t);
            }
        } else if (func_00543460(o, 0, 12.0f, 1.0f)) {
            if (D_00306590.unkC != 0) {
                var_f0 = D_0023AC8C / 2.0f;
            } else {
                var_f0 = D_0023AC8C;
            }
            o->unkE = (s32)var_f0;
            TURN_TO(o, func_005F36F0(t))
        }
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 3);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DD1E0[(((u8)o->unkB99 * 3) + 1)]);
        break;
    case 6:
        if (o->unk544 > 1) {
            if (func_00543460(o, 0, 21.0f, 1.0f)) {
                o->act[2]++;
                func_0055C520(o);
                func_005A4880(o, 0.0f, 10.0f, &D_006DD1E0[(((u8)o->unkB99 * 3) + 2)]);
                return;
            }
            if (func_0055C030(o, 1.0f) > 0) {
                o->act[2] = 8;
                return;
            }
            break;
        }
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 8;
        }
        break;
    case 7:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        func_005A6630(o, 0);
        func_0055C520(o);
        func_005A4490(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x40000, 0x100000);
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 0, 0xA, 0);
                func_0064C620(o, 1);
                return;
            }
            func_0062E1E0(o, 0xA);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00760631[];

void func_0060F3F0(DrawObjFull *o) {
    Thing *var_s1;
    u8 temp_s0;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(var_s1) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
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
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 3;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD1E0 + ((u8)o->unkB99 * 0x18))));
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC34[0] = o->unk38[0];
        o->unkC34[1] = o->unk38[1];
        o->unkC34[2] = o->unk38[2];
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 3:
        o->act[2]++;
        func_00636770(o, 2);
    case 4:
        if (o->unk10 != 0) {
            func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - ((s16)(o->unk10))), 8.0f);
            o->unk10 -= 1;
        }
        if (o->unkE != 0) {
            o->unkE--;
            o->unk92 += o->unkC4E;
            if (o->unkE == 0) {
                o->unk92 = func_005F36F0(var_s1);
            }
        } else if (func_00543460(o, 0, 12.0f, 1.0f) != 0) {
            o->unkE = (D_00306590.unkC == 0) ? 0xA : 5;
            o->unkC4E = (s16)((s64)((s16)(((func_005F36F0(var_s1) & 0xFFFF) - (u16)o->unk92))) / (s16)o->unkE);
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 3);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD1E0 + ((((u8)o->unkB99 * 3) + 1) * 8))));
        break;
    case 6:
        if (o->unk544 >= 2) {
            if (func_00543460(o, 0, 21.0f, 1.0f) != 0) {
                o->act[2]++;
                func_0055C520((DrawObjFull *)o);
                func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD1E0 + ((((u8)o->unkB99 * 3) + 2) * 8))));
                return;
            }
            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                o->act[2] = 8;
                return;
            }
            break;
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 8;
        }
        break;
    case 7:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        func_005A6630(o, 0);
        func_0055C520((DrawObjFull *)o);
        func_005A4490(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->unkBA0 &= 0xFFEFFFFF;
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0xA;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
                return;
            }
            func_0062E1E0(o, 0xA);
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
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

void func_0060FBA0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0060FBA0(DrawObjFull *o) {
    Thing *t;
    s32 lost;
    u8 temp_a1;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        temp_a1 = D_0071A030[o->unkB1D].obj;
        t = &D_003FFCA0[temp_a1];
        lost = 0;
        if (t == NULL) {
            goto block_13;
        }
        if (t->active == 0) {
            lost = 1;
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            lost = 1;
        }
        if ((o->type == 0) && (t->unkC26 != o->kind) && (o->act[2] >= 2)) {
block_13:
            lost = 1;
        }
        if (lost != 0) {
            switch (o->act[2]) {
            case 1:
                if (func_001AF4D0() != 1) {
                    break;
                }
            default:
                o->act[2] = 0xFF;
                break;
            case 0xB:
            case 0x15:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x32:
            case 0x33:
            case 0x34:
                break;
            case 0x21:
            case 0x22:
                if (o->unkB1E != 2) {
                    NEW_ACT(o, 3, 0x10, 0, 0);
                    func_0064C620(o, 1);
                    return;
                }
                break;
            }
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) t, 0) != 0;
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        t->unkB1F = o->act[3];
        t->unkB20 = (o->act[3] == 0) ? 0 : 1;
        o->unkC = FRAMES(60);
        NO_STEP(o);
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 1:
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        if (o->unkC == 0) {
            o->act[2] = 0xFF;
        } else {
            o->unkC--;
            if (o->unkB1E == 0x62) {
                o->act[2]++;
                o->unkB1E = 0;
                if (o->act[3] == 0) {
                    func_005A4880(o, 0.0f, 10.0f, &D_006DD210[(u8)o->unkB99 * 6]);
                } else {
                    func_005A4880(o, 0.0f, 10.0f, &D_006DD270[(u8)o->unkB99 * 6]);
                }
                func_0055C4E0(o);
            } else {
                func_0055C030(o, 1.0f);
                NO_STEP(o);
            }
        }
        break;
    case 2:
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkE = D_006DD1A0[0];
            o->unk10 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD210[((D_006DD1A0[o->unk10] == 0) ? 1 : 2) + ((u8)o->unkB99 * 6)]);
        } else {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD270[((D_006DD1A0[o->unk10] == 0) ? 1 : 2) + ((u8)o->unkB99 * 6)]);
        }
        func_0055C4E0(o);
        break;
    case 4:
        o->act[2] = 6;
        func_00636770(o, (o->act[3] == 0) ? 4 : 6);
    case 6:
        if (o->unk544 < 2) {
            o->act[2] = 0x1E;
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = (o->unk544 > 1) ? 0xA : 0x1E;
        }
        if (func_0055C030(o, 1.0f) > 0) {
            o->unk10 += 1;
            o->act[2] = 5;
            func_00636770(o, (o->act[3] == 0) ? 5 : 7);
        }
        if (func_001AF510() == 1) {
            if ((o->act[2] != 0x1E) && (o->act[2] != 0xA)) {
            } else if (o->type == 1) {
                o->unkBA0 |= GAME(0x10000000, 0x80000);
                func_0064C620(o, 1);
                o->unkBA0 &= ~GAME(0x10000000, 0x80000);
            } else {
                func_0064C620(o, 1);
            }
        }
        break;
    case 0xA:
        o->act[2]++;
        t->unkB1E = 4;
        if ((o->unkB98 == 1) && (o->unkF4[0x4F] & 1)) {
            func_005A4880(o, 0.0f, 10.0f, D_006DC460);
        } else if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD210[(((u8)o->unkB99 * 6) + 3)]);
        } else {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD270[(((u8)o->unkB99 * 6) + 3)]);
        }
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x14:
        o->act[2]++;
        t->unkB1E = 5;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD210[(((u8)o->unkB99 * 6) + 4)]);
        } else {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD270[(((u8)o->unkB99 * 6) + 4)]);
        }
        break;
    case 0x15:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x1E:
        o->act[2]++;
        if (t != NULL) {
            t->unkB1E = 3;
        }
        o->unk54A |= 4;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD210[(((u8)o->unkB99 * 6) + 5)]);
        } else {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD270[(((u8)o->unkB99 * 6) + 5)]);
        }
        break;
    case 0x1F:
        o->unk54A |= 4;
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkE = D_006DD1A0[0];
            o->unk10 = 1;
        }
        break;
    case 0x20:
        o->act[2]++;
        if (o->act[3] != 0) {
            o->unk92 += -0x8000;
        }
    case 0x21:
        o->act[2]++;
        func_005A4880(o, 0.0f, 0.0f, &D_006DD2D0[((D_006DD1A0[o->unk10] != 0) + ((u8)o->unkB99 * 7))]);
        func_0055C4E0(o);
        break;
    case 0x22:
        if (o->unkB1E == 2) {
            o->unkB1E = 0;
            o->unk544 = 0;
            o->act[2] = 0x32;
        } else if (func_0055C030(o, 1.0f) > 0) {
            o->unk10 += 1;
            o->unkE--;
            if (o->unkE == 0) {
                o->unkE = D_006DD1A0[0];
                o->unk10 = 1;
            }
            o->act[2] = 0x21;
        }
        break;
    case 0x23:
        o->act[2]++;
        if (t != NULL) {
            t->unkB1E = 4;
        }
        func_005A4880(o, 0.0f, 0.0f, &D_006DD2D0[(((u8)o->unkB99 * 7) + 2)]);
        break;
    case 0x24:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x25:
        o->act[2]++;
        if (t != NULL) {
            t->unkB1E = 5;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006DD2D0[(((u8)o->unkB99 * 7) + 3)]);
        break;
    case 0x26:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x32:
        o->act[2]++;
        func_005A4880(o, 0.0f, 0.0f, &D_006DD2D0[(((u8)o->unkB99 * 7) + 4)]);
        break;
    case 0x33:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 0x34:
        o->unkBA0 &= ~GAME(0x40000, 0x100000);
        if (o->type == 1) {
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 0, 0xA, 0);
            func_0064C620(o, 1);
        } else {
            func_0062E1E0(o, 0xA);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        if ((o->unkB98 == 1) && (o->unkF4[0x4F] & 1) && (o->kind == D_0048BF60.unk1D)) {
            if ((o->ctrl.cur & 0x10) && (o->ctrl.cur & 0x440)) {
                NEW_ACT(o, 2, 0x15, 0xA, 0);
                return;
            }
        }
        TAKE_STOP_IN(o, 15.0f);
        return;
    }
    CARRY(o, t)
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00760631[];

void func_0060FBA0(DrawObjFull *o) {
    Thing *var_s2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 var_s0;
    u32 temp_v1_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s1;
    s32 temp_v1;
    s32 var_v0;

    var_s2 = NULL;
    temp_s1 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s2 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        var_s0 = 0;
        if (var_s2 == NULL) {
            goto block_13;
        }
        if (var_s2->active == 0) {
            var_s0 = 1;
        }
        if ((func_0060D820(var_s2) == 0) || (o->unkB1E == 6)) {
            var_s0 = 1;
        }
        if ((o->type == 0) && (var_s2->unkC26 != o->kind) && ((s32) o->act[2] >= 2)) {
block_13:
            var_s0 = 1;
        }
        if (var_s0 != 0) {
            temp_a0 = o->act[2];
            if ((temp_a0 != 0x22) && (temp_a0 != 0x21)) {
                if ((temp_a0 != 0x34) && (temp_a0 != 0x33) && (temp_a0 != 0x32) && (temp_a0 != 0x26) && (temp_a0 != 0x25) && (temp_a0 != 0x24) && (temp_a0 != 0x23) && (temp_a0 != 0x20) && (temp_a0 != 0x1F) && (temp_a0 != 0x1E) && (temp_a0 != 0x15) && (temp_a0 != 0xB)) {
                    if (temp_a0 != 1) {
                        goto block_35;
                    }
                    if (func_001AF4D0() == 1) {
block_35:
                        o->act[2] = 0xFF;
                    }
                }
                goto block_36;
            }
            if (o->unkB1E != 2) {
                o->act[0] = 3;
                o->act[1] = 0x10;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1U);
                return;
            }
            goto block_36;
        }
        goto block_36;
    }
block_36:
    if (o->act[2] != (temp_s1 & 0xFF)) {
        func_0064C620(o, 1U);
    }
    temp_v1 = o->act[2];
    if (temp_v1 != 0xFF) {
        if (temp_v1 != 0x34) {
            if (temp_v1 != 0x33) {
                if (temp_v1 != 0x32) {
                    if (temp_v1 != 0x26) {
                        if (temp_v1 != 0x25) {
                            if (temp_v1 != 0x24) {
                                if (temp_v1 != 0x23) {
                                    if (temp_v1 != 0x22) {
                                        if (temp_v1 != 0x21) {
                                            if (temp_v1 != 0x20) {
                                                if (temp_v1 != 0x1F) {
                                                    if (temp_v1 != 0x1E) {
                                                        if (temp_v1 != 0x15) {
                                                            if (temp_v1 != 0x14) {
                                                                if (temp_v1 != 0xB) {
                                                                    if (temp_v1 != 0xA) {
                                                                        if (temp_v1 != 6) {
                                                                            if (temp_v1 != 4) {
                                                                                if ((temp_v1 != 5) && (temp_v1 != 3)) {
                                                                                    if (temp_v1 != 2) {
                                                                                        if (temp_v1 != 1) {
                                                                                            if (temp_v1 != 0) {
                                                                                                goto block_148;
                                                                                            }
                                                                                            o->act[2] = temp_v1 + 1;
                                                                                            o->unk54F = 0xB0;
                                                                                            o->unkD10[0] = 1;
                                                                                            func_00635920(o);
                                                                                            o->unkB22 = 0;
                                                                                            o->unkB1E = 0;
                                                                                            o->unkB9D[2] = 0;
                                                                                            var_s2 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
                                                                                            if (var_s2 == NULL) {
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
                                                                                            o->unkB24 = var_s2;
                                                                                            o->unkB1D = var_s2->set;
                                                                                            var_s2->unkB1C = 1;
                                                                                            var_s2->unkB1E = 1;
                                                                                            var_s2->unkB1D = o->kind;
                                                                                            var_s2->unkB24 = o;
                                                                                            var_s2->unkB28[0] = 0.0f;
                                                                                            var_s2->unkB28[1] = 0.0f;
                                                                                            var_s2->unkB28[2] = 0.0f;
                                                                                            o->act[3] = func_0062DA50(o, (DrawObjFull *) var_s2, 0) != 0;
                                                                                            temp_s0 = (o->act[3] == 0) ? 0 : 0x8000;
                                                                                            o->unk92 = temp_s0 + ((s16)(func_00346C50(o->unk38, var_s2->pos)));
                                                                                            var_s2->unkB1F = o->act[3];
                                                                                            var_s2->unkB20 = (o->act[3] == 0) ? 0U : 1U;
                                                                                            o->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
                                                                                            o->unk4E4[0] = 0.0f;
                                                                                            o->unk4E4[1] = 0.0f;
                                                                                            o->unk4E4[2] = 0.0f;
                                                                                            func_0055C520((DrawObjFull *)o);
                                                                                            func_005A4490(o, 0x2051, 0.0f, 10.0f);
                                                                                            func_0055C4E0((DrawObjFull *)o);
                                                                                            goto block_148;
                                                                                        }
                                                                                        temp_s0_2 = (o->act[3] == 0) ? 0 : 0x8000;
                                                                                        o->unk92 = temp_s0_2 + ((s16)(func_00346C50(o->unk38, var_s2->pos)));
                                                                                        temp_v1_2 = o->unkC;
                                                                                        if (temp_v1_2 == 0) {
                                                                                            o->act[2] = 0xFF;
                                                                                        } else {
                                                                                            o->unkC = temp_v1_2 - 1;
                                                                                            if (o->unkB1E == 0x62) {
                                                                                                o->act[2] += 1;
                                                                                                o->unkB1E = 0;
                                                                                                if (o->act[3] == 0) {
                                                                                                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD210 + ((u8) o->unkB99 * 0x30))));
                                                                                                } else {
                                                                                                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD270 + ((u8) o->unkB99 * 0x30))));
                                                                                                }
                                                                                                func_0055C4E0((DrawObjFull *)o);
                                                                                            } else {
                                                                                                func_0055C030((DrawObjFull *)o, 1.0f);
                                                                                                o->unk4E4[0] = 0.0f;
                                                                                                o->unk4E4[1] = 0.0f;
                                                                                                o->unk4E4[2] = 0.0f;
                                                                                            }
                                                                                        }
                                                                                        goto block_148;
                                                                                    }
                                                                                    temp_s0_3 = (o->act[3] == 0) ? 0 : 0x8000;
                                                                                    o->unk92 = temp_s0_3 + ((s16)(func_00346C50(o->unk38, var_s2->pos)));
                                                                                    if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                                                                        o->act[2] += 1;
                                                                                        o->unkE = (s16) *D_006DD1A0;
                                                                                        o->unk10 = 1;
                                                                                    }
                                                                                    goto block_148;
                                                                                }
                                                                                o->act[2] += 1;
                                                                                if (o->act[3] == 0) {
                                                                                    func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD210 + ((((D_006DD1A0[o->unk10] == 0) ? 1 : 2) + ((u8) o->unkB99 * 6)) * 8))));
                                                                                } else {
                                                                                    func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD270 + ((((D_006DD1A0[o->unk10] == 0) ? 1 : 2) + ((u8) o->unkB99 * 6)) * 8))));
                                                                                }
                                                                                func_0055C4E0((DrawObjFull *)o);
                                                                                goto block_148;
                                                                            }
                                                                            o->act[2] = 6;
                                                                            func_00636770(o, (o->act[3] == 0) ? 4U : 6U);
                                                                            goto block_81;
                                                                        }
block_81:
                                                                        if (o->unk544 < 2) {
                                                                            o->act[2] = 0x1E;
                                                                        }
                                                                        if (o->unkB1E == 0x63) {
                                                                            o->unkB1E = 0;
                                                                            var_v0 = 0x1E;
                                                                            if (o->unk544 >= 2) {
                                                                                var_v0 = 0xA;
                                                                            }
                                                                            o->act[2] = var_v0;
                                                                        }
                                                                        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                                                            o->unk10 += 1;
                                                                            o->act[2] = 5;
                                                                            func_00636770(o, (o->act[3] == 0) ? 5U : 7U);
                                                                        }
                                                                        if (func_001AF510() == 1) {
                                                                            temp_a0_2 = o->act[2];
                                                                            if ((temp_a0_2 != 0x1E) && (temp_a0_2 != 0xA)) {

                                                                            } else if (o->type == 1) {
                                                                                o->unkBA0 |= 0x80000;
                                                                                func_0064C620(o, 1U);
                                                                                o->unkBA0 &= 0xFFF7FFFF;
                                                                            } else {
                                                                                func_0064C620(o, 1U);
                                                                            }
                                                                        }
                                                                        goto block_148;
                                                                    }
                                                                    o->act[2] = temp_v1 + 1;
                                                                    var_s2->unkB1E = 4;
                                                                    if ((o->unkB98 == 1) && (o->unkF4[0x4F] & 1)) {
                                                                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC460);
                                                                    } else if (o->act[3] == 0) {
                                                                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD210 + ((((u8) o->unkB99 * 6) + 3) * 8))));
                                                                    } else {
                                                                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD270 + ((((u8) o->unkB99 * 6) + 3) * 8))));
                                                                    }
                                                                    goto block_148;
                                                                }
                                                                if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                                                    o->act[2] = 0xFF;
                                                                }
                                                                goto block_148;
                                                            }
                                                            o->act[2] = temp_v1 + 1;
                                                            var_s2->unkB1E = 5;
                                                            if (o->act[3] == 0) {
                                                                func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD210 + ((((u8) o->unkB99 * 6) + 4) * 8))));
                                                            } else {
                                                                func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD270 + ((((u8) o->unkB99 * 6) + 4) * 8))));
                                                            }
                                                            goto block_148;
                                                        }
                                                        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                                            o->act[2] = 0xFF;
                                                        }
                                                        goto block_148;
                                                    }
                                                    o->act[2] = temp_v1 + 1;
                                                    if (var_s2 != NULL) {
                                                        var_s2->unkB1E = 3;
                                                    }
                                                    if (o->act[3] == 0) {
                                                        func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD210 + ((((u8) o->unkB99 * 6) + 5) * 8))));
                                                    } else {
                                                        func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD270 + ((((u8) o->unkB99 * 6) + 5) * 8))));
                                                    }
                                                    goto block_148;
                                                }
                                                if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                                    o->act[2] += 1;
                                                    o->unkE = (s16) *D_006DD1A0;
                                                    o->unk10 = 1;
                                                }
                                                goto block_148;
                                            }
                                            o->act[2] = temp_v1 + 1;
                                            if (o->act[3] != 0) {
                                                o->unk92 -= 0x8000;
                                            }
                                            goto block_118;
                                        }
block_118:
                                        o->act[2] += 1;
                                        func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD2D0 + (((D_006DD1A0[o->unk10] != 0) + ((u8) o->unkB99 * 5)) * 8))));
                                        func_0055C4E0((DrawObjFull *)o);
                                        goto block_148;
                                    }
                                    if (o->unkB1E == 2) {
                                        o->unkB1E = 0;
                                        o->unk544 = 0;
                                        o->act[2] = 0x32;
                                    } else if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                        o->unk10 += 1;
                                        temp_v1_3 = o->unkE - 1;
                                        o->unkE = temp_v1_3;
                                        if (((s16)(temp_v1_3)) == 0) {
                                            o->unkE = (s16) *D_006DD1A0;
                                            o->unk10 = 1;
                                        }
                                        o->act[2] = 0x21;
                                    }
                                    goto block_148;
                                }
                                o->act[2] = temp_v1 + 1;
                                if (var_s2 != NULL) {
                                    var_s2->unkB1E = 4;
                                }
                                func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD2D0 + ((((u8) o->unkB99 * 5) + 2) * 8))));
                                goto block_148;
                            }
                            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                o->act[2] = 0xFF;
                            }
                            goto block_148;
                        }
                        o->act[2] = temp_v1 + 1;
                        if (var_s2 != NULL) {
                            var_s2->unkB1E = 5;
                        }
                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD2D0 + ((((u8) o->unkB99 * 5) + 3) * 8))));
                        goto block_148;
                    }
                    if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                        o->act[2] = 0xFF;
                    }
                    goto block_148;
                }
                o->act[2] = temp_v1 + 1;
                func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD2D0 + ((((u8) o->unkB99 * 5) + 4) * 8))));
                goto block_148;
            }
            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                o->act[2] += 1;
            }
            goto block_148;
        }
        o->unkBA0 &= 0xFFEFFFFF;
        if (o->type == 1) {
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 0xA;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1U);
        } else {
            func_0062E1E0(o, 0xA);
        }
block_148:
        if (var_s2 != NULL) {
            var_s2->unkB28[0] = o->unkCF4[0];
            var_s2->unkB28[1] = o->unkCF4[1];
            var_s2->unkB28[2] = o->unkCF4[2];
        }
        return;
    }
    o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
    if ((o->unkB98 == 1) && (o->unkF4[0x4F] & 1) && (o->kind == D_0048BF60.unk1D)) {
        temp_v1_4 = o->ctrl.cur;
        if ((temp_v1_4 & 0x10) && (temp_v1_4 & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0x1F;
            o->act[2] = 0xA;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
    }
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    func_00635920(o);
    func_005A4490(o, 0x2050, 0.0f, 15.0f);
    func_0055C4E0((DrawObjFull *)o);
}
#endif
#endif

/* The place ofs from o, the way it faces, into out. */

void func_00610AC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00610AC0(DrawObjFull *o) {
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (((func_0060D820(t) == 0) || (o->unkB1E == 6)) && (o->act[2] != 0xB)) {
            o->act[2] = 0xFF;
        }
        if ((o->type == 0) && (t->unkC26 != o->kind)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) t, 0) != 0;
        o->unk92 = func_00346C50(o->unk38, t->pos);
        t->unkB1F = o->act[3];
        t->unkB20 = 2;
        o->unkC = FRAMES(60);
        NO_STEP(o);
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 1:
        o->unk92 = func_00346C50(o->unk38, t->pos);
        if (o->unkB1E == 0x62) {
            o->act[2]++;
            o->unkB1E = 0;
            func_005A4880(o, 0.0f, 0.0f, &D_006DD340[(u8)o->unkB99 * 5]);
            func_0055C4E0(o);
        } else {
            func_0055C030(o, 1.0f);
            NO_STEP(o);
        }
        break;
    case 2:
        o->unk92 = func_00346C50(o->unk38, t->pos);
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        func_005A4880(o, 0.0f, 0.0f, &D_006DD340[(((u8)o->unkB99 * 5) + 1)]);
        func_0055C4E0(o);
        break;
    case 4:
        o->act[2]++;
        func_00636770(o, 8);
        func_0055C030(o, 1.0f);
        break;
    case 5:
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
        }
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 9);
        }
        break;
    case 0xA:
        o->act[2]++;
        t->unkB1E = 4;
        func_005A4880(o, 0.0f, 0.0f, &D_006DD340[(((u8)o->unkB99 * 5) + 3)]);
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP_IN(o, 15.0f);
        return;
    }
    CARRY(o, t)
}
#endif

void func_006110B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006110B0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    s16 turn;
    Thing *temp_v0;
    Thing *t;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            if ((o->act[2] != 0x32) && (o->act[2] != 0x1F) && (o->act[2] != 0x1E) && (o->act[2] != 0xB) && (o->act[2] != 0xA)) {
                if (o->act[2] != 1) {
                    goto block_17;
                }
                if (func_001AF4D0() == 1) {
block_17:
                    o->act[2] = 0xFF;
                }
            }
        }
        if ((o->type == 0) && (t->unkC26 != o->kind)) {
            if ((o->act[2] != 0x32) && (o->act[2] != 0x1F) && (o->act[2] != 0x1E) && (o->act[2] != 0xB) && (o->act[2] != 0xA) && (o->act[2] != 1) && (o->act[2] != 0)) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB28[0] = 0.0f;
        temp_v0->unkB28[1] = 0.0f;
        temp_v0->unkB28[2] = 0.0f;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) temp_v0, 0) != 0;
        temp_v0->unkB1F = o->act[3];
        temp_v0->unkB20 = 0xD;
        o->unkC = FRAMES(60);
        NO_STEP(o);
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 1:
        if (o->unkC == 0) {
            o->act[2] = 0xFF;
            return;
        }
        o->unkC--;
        if (o->unkB1E == 0x62) {
            o->act[2]++;
            o->unkB1E = 0;
            if (o->act[3] == 0) {
                func_005A4880(o, 0.0f, 0.0f, &D_006DD390[(u8)o->unkB99 * 4]);
            } else {
                func_005A4880(o, 0.0f, 0.0f, &D_006DD3D0[(u8)o->unkB99 * 4]);
            }
            NO_STEP(o);
            v2 = D_006DD8A8;
            func_00191590(&v2.x, (D_00239D30 * (f32)(u16)t->rot[1]) / 65536.0f);
            o->unkC34[0] = t->pos[0] + v2.x;
            o->unkC34[1] = t->pos[1] + v2.y;
            o->unkC34[2] = t->pos[2] + v2.z;
            *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
            o->unk10 = FRAMES(16);
            return;
        }
        func_0055C030(o, 1.0f);
        NO_STEP(o);
        break;
    case 2:
        if (o->unk10 != 0) {
            o->unk10--;
            func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(FRAMES(16) - o->unk10), (f32)FRAMES(16));
        }
        if (o->act[3] != 0) {
            var_v0 = t->rot[1];
        } else {
            var_v0 = t->rot[1] + 0x8000;
        }
        turn = var_v0;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            if (o->act[3] == 0) {
                func_005A4880(o, 0.0f, 0.0f, &D_006DD390[(((u8)o->unkB99 * 4) + 1)]);
            } else {
                func_005A4880(o, 0.0f, 0.0f, &D_006DD3D0[(((u8)o->unkB99 * 4) + 1)]);
            }
            func_0055C4E0(o);
            func_00636770(o, 0xA);
        }
        NO_STEP(o);
        break;
    case 3:
        if (o->act[3] != 0) {
            var_v0_2 = t->rot[1];
        } else {
            var_v0_2 = t->rot[1] + 0x8000;
        }
        turn = var_v0_2;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0xB);
        }
        if (o->unk544 < 2) {
            o->act[2] = 0x1E;
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0x1E;
        }
        break;
    case 0xA:
        o->act[2]++;
        t->unkB1E = 4;
        if (o->act[3] == 0) {
            func_005A4880(o, 36.0f, 10.0f, &D_006DD390[(((u8)o->unkB99 * 4) + 2)]);
        } else {
            func_005A4880(o, 36.0f, 10.0f, &D_006DD3D0[(((u8)o->unkB99 * 4) + 2)]);
        }
        o->unk54A &= 0xFFFE;
        break;
    case 0xB:
        o->unk54A &= 0xFFFE;
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0x1E:
        o->act[2]++;
        o->unkBA0 |= GAME(0x40000, 0x100000);
        t->unkB1E = 3;
        v = D_006DD8B8;
        func_00191590(&v.x, (D_00239D30 * (f32)(u16)t->rot[1]) / 65536.0f);
        o->unkC34[0] = t->pos[0] + v.x;
        o->unkC34[1] = t->pos[1] + v.y;
        o->unkC34[2] = t->pos[2] + v.z;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        if (o->act[3] == 0) {
            var_v0_3 = t->rot[1] + 0x8000;
        } else {
            var_v0_3 = t->rot[1];
        }
        o->unk92 = var_v0_3;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD390[(((u8)o->unkB99 * 4) + 3)]);
            return;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006DD3D0[(((u8)o->unkB99 * 4) + 3)]);
        break;
    case 0x1F:
        if ((func_0055C030(o, 1.0f) > 0) || (o->unkB1E == 2)) {
            o->unkB1E = 0;
            o->unk544 = 0;
            o->act[2] = 0x32;
        }
        break;
    case 0x32:
        o->unkBA0 |= GAME(0x120, 0x140);
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        NEW_ACT(o, 4, 6, 0, 0);
        o->unkBA0 |= GAME(0x1000, 0x400000);
        func_0064C620(o, 1);
        NO_STEP(o);
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP_IN(o, 15.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006110B0(DrawObjFull *o) {
    u8 frame[0x60];
    DrawObjFull *temp_v0;
    Thing *var_s1;
    s16 *temp_a0_3;
    s16 *temp_a0_4;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_s0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 0xB;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if ((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) {
            temp_a0 = o->act[2];
            if ((temp_a0 != 0x32) && (temp_a0 != 0x1F) && (temp_a0 != 0x1E) && (temp_a0 != 0xB) && (temp_a0 != 0xA)) {
                if (temp_a0 != 1) {
                    goto block_17;
                }
                if (func_001AF4D0() == 1) {
block_17:
                    o->act[2] = 0xFF;
                }
            }
        }
        if ((o->type == 0) && (var_s1->unkC26 != o->kind)) {
            temp_a0_2 = o->act[2];
            if ((temp_a0_2 != 0x32) && (temp_a0_2 != 0x1F) && (temp_a0_2 != 0x1E) && (temp_a0_2 != 0xB) && (temp_a0_2 != 0xA) && (temp_a0_2 != 1) && (temp_a0_2 != 0)) {
                o->act[2] = 0xFF;
            }
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1U);
    }
    temp_a2 = o->act[2];
    if (temp_a2 != 0xFF) {
        if (temp_a2 != 0x32) {
            if (temp_a2 != 0x1F) {
                if (temp_a2 != 0x1E) {
                    if (temp_a2 != 0xB) {
                        if (temp_a2 != 0xA) {
                            if (temp_a2 != 3) {
                                if (temp_a2 != 2) {
                                    if (temp_a2 != 1) {
                                        if (temp_a2 != 0) {
                                            return;
                                        }
                                        o->act[2] = temp_a2 + 1;
                                        o->unk54F = 0xB0;
                                        o->unkD10[0] = 1;
                                        func_00635920(o);
                                        o->unkB22 = 0;
                                        o->unkB1E = 0;
                                        o->unkB9D[2] = 0;
                                        temp_v0 = (DrawObjFull *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
                                        if (temp_v0 == NULL) {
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
                                        o->unkB24 = temp_v0;
                                        o->unkB1D = temp_v0->unkB98;
                                        temp_v0->unkB1C = 1;
                                        temp_v0->unkB1E = 1;
                                        temp_v0->unkB1D = o->kind;
                                        temp_v0->unkB24 = o;
                                        temp_v0->unkB28[0] = 0.0f;
                                        temp_v0->unkB28[1] = 0.0f;
                                        temp_v0->unkB28[2] = 0.0f;
                                        o->act[3] = func_0062DA50(o, temp_v0, 0) != 0;
                                        temp_v0->unkB1F = o->act[3];
                                        temp_v0->unkB20[0] = 0xD;
                                        o->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
                                        o->unk4E4[0] = 0.0f;
                                        o->unk4E4[1] = 0.0f;
                                        o->unk4E4[2] = 0.0f;
                                        func_0055C520((DrawObjFull *)o);
                                        func_005A4490(o, 0x2051, 0.0f, 10.0f);
                                        func_0055C4E0((DrawObjFull *)o);
                                        return;
                                    }
                                    temp_v1 = o->unkC;
                                    if (temp_v1 == 0) {
                                        o->act[2] = 0xFF;
                                        return;
                                    }
                                    o->unkC = temp_v1 - 1;
                                    if (o->unkB1E == 0x62) {
                                        o->act[2] += 1;
                                        o->unkB1E = 0;
                                        if (o->act[3] == 0) {
                                            func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD390 + ((u8) o->unkB99 << 5))));
                                        } else {
                                            func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD3D0 + ((u8) o->unkB99 << 5))));
                                        }
                                        o->unk4E4[0] = 0.0f;
                                        o->unk4E4[1] = 0.0f;
                                        o->unk4E4[2] = 0.0f;
                                        FIELD((frame + 0x50), s64, 0) = (s64) FIELD(&D_006DD8A8, s64, 0);
                                        FIELD((frame + 0x50), f32, 8) = (f32) D_006DD8A8.z;
                                        func_00191590((f32 *)(frame + 0x50), (D_00239D30 * (f32) (u16) var_s1->rot[1]) / 65536.0f);
                                        o->unkC34[0] = var_s1->pos[0] + FIELD(frame, f32, 0x50);
                                        o->unkC34[1] = var_s1->pos[1] + FIELD(frame, f32, 0x54);
                                        o->unkC34[2] = var_s1->pos[2] + FIELD(frame, f32, 0x58);
                                        o->unkC40[0] = o->unk38[0];
                                        o->unkC40[1] = o->unk38[1];
                                        o->unkC40[2] = o->unk38[2];
                                        o->unk10 = (D_00306590.unkC == 0) ? 0x10 : 8;
                                        return;
                                    }
                                    func_0055C030((DrawObjFull *)o, 1.0f);
                                    o->unk4E4[0] = 0.0f;
                                    o->unk4E4[1] = 0.0f;
                                    o->unk4E4[2] = 0.0f;
                                    return;
                                }
                                temp_v0_2 = o->unk10;
                                if (temp_v0_2 != 0) {
                                    o->unk10 = temp_v0_2 - 1;
                                    func_00634420(o->unk38, o->unkC40, o->unkC34, (f32) (((D_00306590.unkC == 0) ? 0x10 : 8) - o->unk10), (f32) ((D_00306590.unkC == 0) ? 0x10 : 8));
                                }
                                if (o->act[3] != 0) {
                                    var_v0 = var_s1->rot[1];
                                } else {
                                    var_v0 = var_s1->rot[1] + 0x7FFF + 1;
                                }
                                FIELD(frame, s16, 0x5E) = var_v0;
                                temp_a0_3 = &o->unk92;
                                func_00634580(temp_a0_3, temp_a0_3, (const s16 *)(frame + 0x5E), 1.0f, 2.0f);
                                if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                                    o->act[2] += 1;
                                    if (o->act[3] == 0) {
                                        func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD390 + ((((u8) o->unkB99 * 4) + 1) * 8))));
                                    } else {
                                        func_005A4880(o, 0.0f, 0.0f, (MotRef *)((s16 *)((u8 *)D_006DD3D0 + ((((u8) o->unkB99 * 4) + 1) * 8))));
                                    }
                                    func_0055C4E0((DrawObjFull *)o);
                                    func_00636770(o, 0xAU);
                                }
                                o->unk4E4[0] = 0.0f;
                                o->unk4E4[1] = 0.0f;
                                o->unk4E4[2] = 0.0f;
                                return;
                            }
                            if (o->act[3] != 0) {
                                var_v0_2 = var_s1->rot[1];
                            } else {
                                var_v0_2 = var_s1->rot[1] + 0x7FFF + 1;
                            }
                            FIELD(frame, s16, 0x5E) = var_v0_2;
                            temp_a0_4 = &o->unk92;
                            func_00634580(temp_a0_4, temp_a0_4, (const s16 *)(frame + 0x5E), 1.0f, 2.0f);
                            if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
                                func_00636770(o, 0xBU);
                            }
                            if (o->unk544 < 2) {
                                o->act[2] = 0x1E;
                            }
                            if (o->unkB1E == 0x63) {
                                o->unkB1E = 0;
                                o->act[2] = 0x1E;
                            }
                        } else {
                            o->act[2] = temp_a2 + 1;
                            var_s1->unkB1E = 4;
                            if (o->act[3] == 0) {
                                func_005A4880(o, 36.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD390 + ((((u8) o->unkB99 * 4) + 2) * 8))));
                            } else {
                                func_005A4880(o, 36.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD3D0 + ((((u8) o->unkB99 * 4) + 2) * 8))));
                            }
                            o->unk54A &= 0xFFFE;
                        }
                    } else {
                        o->unk54A &= 0xFFFE;
                        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                            o->act[2] = 0xFF;
                        }
                    }
                } else {
                    o->act[2] = temp_a2 + 1;
                    o->unkBA0 |= 0x100000;
                    var_s1->unkB1E = 3;
                    FIELD((frame + 0x40), s64, 0) = (s64) FIELD(&D_006DD8B8, s64, 0);
                    FIELD((frame + 0x40), f32, 8) = (f32) D_006DD8B8.z;
                    func_00191590((f32 *)(frame + 0x40), (D_00239D30 * (f32) (u16) var_s1->rot[1]) / 65536.0f);
                    o->unkC34[0] = var_s1->pos[0] + FIELD(frame, f32, 0x40);
                    o->unkC34[1] = var_s1->pos[1] + FIELD(frame, f32, 0x44);
                    o->unkC34[2] = var_s1->pos[2] + FIELD(frame, f32, 0x48);
                    o->unk38[0] = o->unkC34[0];
                    o->unk38[1] = o->unkC34[1];
                    o->unk38[2] = o->unkC34[2];
                    if (o->act[3] == 0) {
                        var_v0_3 = var_s1->rot[1] + 0x7FFF + 1;
                    } else {
                        var_v0_3 = var_s1->rot[1];
                    }
                    o->unk92 = var_v0_3;
                    if (o->act[3] == 0) {
                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD390 + ((((u8) o->unkB99 * 4) + 3) * 8))));
                        return;
                    }
                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD3D0 + ((((u8) o->unkB99 * 4) + 3) * 8))));
                }
            } else if ((((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) || (o->unkB1E == 2)) {
                o->unkB1E = 0;
                o->unk544 = 0;
                o->act[2] = 0x32;
            }
        } else {
            o->unkBA0 |= 0x140;
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unkBA0 |= 0x400000;
            func_0064C620(o, 1U);
            o->unk4E4[0] = 0.0f;
            o->unk4E4[1] = 0.0f;
            o->unk4E4[2] = 0.0f;
        }
    } else {
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 15.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif
#endif

void func_00611B80(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00611B80(DrawObjFull *o) {
    Thing *temp_v0;
    Thing *t;
    f32 var_f20;
    s16 var_f0;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(t) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 8;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD410[(u8)o->unkB99 * 3]);
        func_0055C4E0(o);
        *(Vec3 *)o->unkC34 = *(Vec3 *)o->unk38;
        o->unkC4C = t->rot[1] + 0x8000;
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = (s32)((D_00306590.unkC != 0) ? 5.0f : 10.0f);
        break;
    case 3:
        if (o->unk12 != 0) {
            if (D_00306590.unkC != 0) {
                var_f20 = 5.0f;
            } else {
                var_f20 = 10.0f;
            }
            o->unk12 -= 1;
            func_00634420(o->unk38, o->unkC40, o->unkC34, var_f20 - o->unk12, var_f20);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, var_f20 - o->unk12, var_f20);
            NO_STEP(o);
            if (o->unk12 == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                o->unk92 = o->unkC4C;
            }
        }
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0xC);
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0xD);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DD410[(((u8)o->unkB99 * 3) + 1)]);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xA:
        o->act[2]++;
        func_0055C520(o);
        t->unkB1E = 5;
        func_005A4880(o, 0.0f, 10.0f, &D_006DD410[(((u8)o->unkB99 * 3) + 2)]);
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00611B80(DrawObjFull *o) {
    Thing *var_s1;
    f32 var_f0;
    f32 var_f20;
    u8 temp_s0;
    u8 var_v1;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) {
            if (o->act[2] < 3) {
                var_v1 = 0xFF;
                goto block_16;
            }
            if (o->act[2] < 5) {
                var_v1 = 5;
block_16:
                o->act[2] = var_v1;
            }
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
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
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 8;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 24.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD410 + ((u8)o->unkB99 * 0x18))));
        func_0055C4E0((DrawObjFull *)o);
        o->unkC34[0] = o->unk38[0];
        o->unkC34[1] = o->unk38[1];
        o->unkC34[2] = o->unk38[2];
        o->unkC4C = var_s1->rot[1] + 0x8000;
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        if (D_00306590.unkC != 0) {
            var_f0 = 5.0f;
        } else {
            var_f0 = 10.0f;
        }
        o->unk12 = (s16)(s32)var_f0;
        break;
    case 3:
        if (o->unk12 != 0) {
            if (D_00306590.unkC != 0) {
                var_f20 = 5.0f;
            } else {
                var_f20 = 10.0f;
            }
            o->unk12 -= 1;
            func_00634420(o->unk38, o->unkC40, o->unkC34, var_f20 - o->unk12, var_f20);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, var_f20 - o->unk12, var_f20);
            NO_STEP(o);
            if (o->unk12 == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
            }
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0xC);
            o->act[2]++;
        }
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0xD);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD410 + ((((u8)o->unkB99 * 3) + 1) * 8))));
        break;
    case 6:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xA:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        var_s1->unkB1E = 5;
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD410 + ((((u8)o->unkB99 * 3) + 2) * 8))));
        break;
    case 0xB:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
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

void func_00612210(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00612210(DrawObjFull *o) {
    Thing *temp_v0;
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(t) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 7;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD440[(u8)o->unkB99 * 2]);
        func_0055C4E0(o);
        func_00636770(o, 0xE);
        break;
    case 3:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0xE);
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0xF);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 6;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2] = 6;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD440[(((u8)o->unkB99 * 2) + 1)]);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00612210(DrawObjFull *o) {
    Thing *var_s1;
    u8 temp_s0;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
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
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 7;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD440 + ((u8)o->unkB99 * 0x10))));
        func_0055C4E0((DrawObjFull *)o);
        func_00636770(o, 0xE);
        break;
    case 3:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0xE);
            o->act[2]++;
        }
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0xF);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 6;
        }
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        o->act[2] = 6;
    case 6:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD440 + ((((u8)o->unkB99 * 2) + 1) * 8))));
        break;
    case 8:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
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

void func_00612710(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00612710(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    Thing *temp_v0;
    Thing *t;
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    f32 var_f20;
    s32 temp_a3;
    s32 temp_a3_2;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 5;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        v.x = t->pos[0] - o->unk38[0];
        v.y = t->pos[1] - o->unk38[1];
        v.y = 0.0f;
        v.z = t->pos[2] - o->unk38[2];
        var_f20 = func_00191A70(func_00191690(&v.x)) / 150.0f;
        if (!(var_f20 <= 1.0f)) {
            var_f20 = 1.0f;
        }
        func_00191750(&v.x);
        func_005A4E70(o, &D_006DD460[(u8)o->unkB99 * 4], &D_006DD460[(((u8)o->unkB99 * 4) + 1)], 1.0f - var_f20);
        v2.x = BONE_AT(t, D_0023AC90, 0);
        v2.z = BONE_AT(t, D_0023AC90, 2);
        v2.y = o->unk38[1];
        func_00634420(o->unk38, o->unk38, &v2.x, 1.0f, 2.0f);
        func_0055C4E0(o);
        break;
    case 3:
        o->act[2]++;
        func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8));
        v2.x = BONE_AT(t, D_0023AC90, 0);
        v2.z = BONE_AT(t, D_0023AC90, 2);
        v2.y = o->unk38[1];
        func_00634420(o->unk38, o->unk38, &v2.x, 1.0f, 2.0f);
        func_00636770(o, 0x10);
        break;
    case 4:
        if ((func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8)) & 0xFF) == 2) {
            func_00636770(o, 0x11);
        }
        o->unk38[0] = BONE_AT(t, D_0023AC90, 0);
        o->unk38[2] = BONE_AT(t, D_0023AC90, 2);
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DD460[(((u8)o->unkB99 * 4) + 2)]);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 8;
            return;
        }
        if ((o->unk544 > 1) && (func_00543460(o, 0, 21.0f, 1.0f))) {
            o->act[2]++;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 10.0f, &D_006DD460[(((u8)o->unkB99 * 4) + 3)]);
        }
        break;
    case 7:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        func_005A6630(o, 0);
        func_0055C520(o);
        func_005A4490(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x40000, 0x100000);
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 0, 0xA, 0);
                func_0064C620(o, 1);
                return;
            }
            func_0062E1E0(o, 0xA);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_001B7250(DrawObjFull *o, s32 se);

void func_00612710(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    Thing *var_s1;
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    f32 var_f20;
    u8 temp_s0;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(var_s1) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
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
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 5;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520((DrawObjFull *)o);
        v.x = var_s1->pos[0] - o->unk38[0];
        v.y = var_s1->pos[1] - o->unk38[1];
        v.y = 0.0f;
        v.z = var_s1->pos[2] - o->unk38[2];
        var_f20 = func_00191A70(func_00191690(&v.x)) / 150.0f;
        if (!(var_f20 <= 1.0f)) {
            var_f20 = 1.0f;
        }
        func_00191750(&v.x);
        func_005A4E70(o, (u8 *)D_006DD460 + ((u8)o->unkB99 << 5), (u8 *)D_006DD460 + ((((u8)o->unkB99 * 4) + 1) * 8), 1.0f - var_f20);
        temp_a0_2 = o->unk38;
        v2.x = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x30);
        v2.z = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x38);
        v2.y = o->unk38[1];
        func_00634420(temp_a0_2, temp_a0_2, &v2.x, 1.0f, 2.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 3:
        o->act[2]++;
        func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8));
        temp_a0_3 = o->unk38;
        v2.x = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x30);
        v2.z = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x38);
        v2.y = o->unk38[1];
        func_00634420(temp_a0_3, temp_a0_3, &v2.x, 1.0f, 2.0f);
        func_00636770(o, 0x10);
        func_001B7250(o, 0x18);
        break;
    case 4:
        if ((func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8)) & 0xFF) == 2) {
            func_00636770(o, 0x11);
            func_001B7250(o, 0x18);
        }
        o->unk38[0] = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x30);
        o->unk38[2] = FIELD(FIELD(var_s1->model, u8 *, 0x870), f32, 0x38);
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD460 + ((((u8)o->unkB99 * 4) + 2) * 8))));
        break;
    case 6:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 8;
            return;
        }
        if ((o->unk544 >= 2) && !(o->unk1E4 < 21.0f)) {
            o->act[2]++;
            func_0055C520((DrawObjFull *)o);
            func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD460 + ((((u8)o->unkB99 * 4) + 3) * 8))));
        }
        break;
    case 7:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
        o->act[2]++;
        func_005A6630(o, 0);
        func_0055C520((DrawObjFull *)o);
        func_005A4490(o, 0x1043, 0.0f, 10.0f);
        break;
    case 9:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->unkBA0 &= 0xFFEFFFFF;
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0xA;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
                return;
            }
            func_0062E1E0(o, 0xA);
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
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

void func_00612EF0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00612EF0(DrawObjFull *o) {
    f32 v[3];
    f32 y;
    u8 floor;
    Thing *temp_v0;
    Thing *t;
    u8 step;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (func_0060D820(t) == 0 || o->unkB1E == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            GO_ON(o, 0x4A);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x11;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD4A0[(u8)o->unkB99 * 2]);
        o->unk92 = t->rot[1];
        v[0] = -47.0f;
        v[2] = 192.0f;
        v[1] = D_00239DD0;
        func_00619630((DrawObjFull *) t, o->unk38, v);
        func_0055C4E0(o);
        break;
    case 3:
        o->act[2]++;
        func_00636770(o, 0x1E);
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x1F);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 6;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, &D_006DD4A0[(((u8)o->unkB99 * 2) + 1)]);
            o->unk92 = t->rot[1];
            v[0] = -47.0f;
            v[2] = 192.0f;
            v[1] = D_00239DD0;
            func_00619630((DrawObjFull *) t, o->unk38, v);
        }
        break;
    case 5:
        t->unkB1E = 4;
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD4A0[(((u8)o->unkB99 * 2) + 1)]);
        o->unk92 = t->rot[1];
        v[0] = -47.0f;
        v[2] = 192.0f;
        v[1] = D_00239DD0;
        func_00619630((DrawObjFull *) t, o->unk38, v);
        break;
    case 6:
        y = func_005E5B40(o->unk38, &floor, 3);     /* (it says which floor: first) */
        if (floor == 3 && o->unk38[1] <= y) {
            o->act[2]++;
            return;
        }
        func_0055C030(o, 1.0f);
        break;
    case 7:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1048, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 |= GAME(0x120, 0x140);
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 6, 0, 0);
            o->unkBA0 |= GAME(0x1000, 0x400000);
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        GO_ON(o, 0x4A);
        break;
    }
}
#endif

void func_00613480(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00613480(DrawObjFull *o) {
    f32 v[3];
    f32 y;
    u8 floor;
    Thing *temp_v0;
    Thing *t;
    u8 step;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (func_0060D820(t) == 0 || o->unkB1E == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x13;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD4C0[(u8)o->unkB99 * 2]);
        o->unk92 = t->rot[1];
        v[0] = -20.0f;
        v[2] = 209.0f;
        v[1] = D_0023AC94;
        func_00619630((DrawObjFull *) t, o->unk38, v);
        func_0055C4E0(o);
        break;
    case 3:
        o->act[2]++;
        func_00636770(o, 0x20);
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x21);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 6;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, &D_006DD4C0[(((u8)o->unkB99 * 2) + 1)]);
            o->unk92 = t->rot[1];
            v[0] = -35.0f;
            v[1] = 128.0f;
            v[2] = 211.0f;
            func_00619630((DrawObjFull *) t, o->unk38, v);
        }
        break;
    case 5:
        t->unkB1E = 4;
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD4C0[(((u8)o->unkB99 * 2) + 1)]);
        o->unk92 = t->rot[1];
        v[0] = -35.0f;
        v[1] = 128.0f;
        v[2] = 211.0f;
        func_00619630((DrawObjFull *) t, o->unk38, v);
        break;
    case 6:
        y = func_005E5B40(o->unk38, &floor, 3);     /* (it says which floor: first) */
        if (floor == 3 && o->unk38[1] <= y) {
            o->act[2]++;
            return;
        }
        func_0055C030(o, 1.0f);
        break;
    case 7:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1048, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 |= GAME(0x120, 0x140);
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 4, 0, 0);
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_005E5B40(o->unk38, &floor, 3);
        if (floor == 3) {
            GO_ON(o, 0x4A);
            return;
        }
        TAKE_STOP(o);
        break;
    }
}
#endif

void func_00613AD0(DrawObjFull *o) {
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 3:
            case 4:
                if (o->unkB1E != 0x63) {
                    func_00636AD0(o F2_ARG(0));
                    return;
                }
                break;
            }
        }
        }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        o->unkE = FRAMES(10);
        TURN_TO(o, (t->rot[1] + 0x8000))
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB20 = 4;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->unk10 = FRAMES(16);
        NO_STEP(o);
        break;
    case 1:
        if (o->unk10-- == 0) {
            o->act[2]++;
            o->unk92 = t->rot[1] + 0x8000;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 10.0f, &D_006DD4E0[(u8)o->unkB99 * 5]);
        } else {
            if (o->unkE != 0) {
                o->unkE--;
                o->unk92 += o->unkC4E;
                if (o->unkE == 0) {
                    o->unk92 = t->rot[1] + 0x8000;
                }
            }
        }
        break;
    case 2:
        func_0055C030(o, 1.0f);
        if ((o->unkB1E == 0x62) || ((s8)o->unk1E8[9] & 0x40)) {
            o->unkB1E = 0;
            o->act[2]++;
            o->unkC = 0;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 10.0f, &D_006DD4E0[(((u8)o->unkB99 * 5) + 1)]);
            func_0055C4E0(o);
        }
        break;
    case 3:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x12);
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x13);
        }
        if (o->unk544 < 2) {
            o->act[2] = 9;
        } else if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD4E0[(((u8)o->unkB99 * 5) + 3)]);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD4E0[(((u8)o->unkB99 * 5) + 4)]);
        t->unkB1E = 5;
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
        o->act[2]++;
        o->unk544 = 0;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD4E0[(((u8)o->unkB99 * 5) + 2)]);
        break;
    case 0xA:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x40000, 0x100000);
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 0, 0xA, 0);
                func_0064C620(o, 1);
            } else {
                func_0062E1E0(o, 0xA);
            }
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        return;
    }
    CARRY(o, t)
}

void func_006142B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006142B0(DrawObjFull *o) {
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            switch (o->act[2]) {
            case 0:
            case 2:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 3:
                if (o->unkB1E != 0x63) {
                    o->act[2] = 0xFF;
                    break;
                }
                break;
            }
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        o->unkC = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB20 = 0xB;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->unk92 = t->rot[1];
        NO_STEP(o);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD530[(u8)o->unkB99 * 6]);
        return;
    case 1:
        func_0055C030(o, 1.0f);
        if (o->unkB1E == 0x62) {
            o->unkB1E = 0;
            o->act[2]++;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, &D_006DD530[(((u8)o->unkB99 * 6) + 1)]);
            func_0055C4E0(o);
        }
        return;
    case 2:
        func_0055C030(o, 1.0f);
        if (o->unkB1E == 0x62) {
            o->unkB1E = 0;
            o->act[2]++;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, &D_006DD530[(((u8)o->unkB99 * 6) + 2)]);
            func_0055C4E0(o);
            func_00636770(o, 0x14);
        }
        return;
    case 3:
        if (func_0055C030(o, 1.0f) > 0) {
            func_00636770(o, 0x15);
        }
        if (o->unk544 < 2) {
            o->act[2] = 8;
        } else if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        return;
    case 4:
        o->act[2]++;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 8.0f, &D_006DD530[(((u8)o->unkB99 * 6) + 4)]);
        return;
    case 5:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        return;
    case 6:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 8.0f, &D_006DD530[(((u8)o->unkB99 * 6) + 5)]);
        t->unkB1E = 5;
        return;
    case 7:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        return;
    case 8:
        o->act[2]++;
        o->unk544 = 0;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD530[(((u8)o->unkB99 * 6) + 3)]);
        return;
    case 9:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x40000, 0x100000);
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 0, 0xA, 0);
                func_0064C620(o, 1);
            } else {
                func_0062E1E0(o, 0xA);
            }
        }
        return;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        return;
    }
    CARRY(o, t)
    CARRY(o, t)
}
#endif

void func_006149F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006149F0(DrawObjFull *o) {
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            switch (o->act[2]) {
            case 0:
            case 1:
                o->act[2] = 0xFF;
                break;
            case 2:
            case 3:
                if (o->unkB1E != 0x63) {
                    o->act[2] = 0xFF;
                    break;
                }
                break;
            }
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        o->unkC = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB20 = 0xC;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->unk92 = t->rot[1] + 0x8000;
        NO_STEP(o);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD590[(u8)o->unkB99 * 5]);
        return;
    case 1:
        func_0055C030(o, 1.0f);
        if (o->unkB1E == 0x62) {
            o->unkB1E = 0;
            o->act[2]++;
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, &D_006DD590[(((u8)o->unkB99 * 5) + 1)]);
            func_0055C4E0(o);
            func_00636770(o, 0x16);
        }
        return;
    case 2:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x17);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 7;
        }
        return;
    case 3:
        o->act[2]++;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD590[(((u8)o->unkB99 * 5) + 3)]);
        return;
    case 4:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        return;
    case 5:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD590[(((u8)o->unkB99 * 5) + 4)]);
        t->unkB1E = 5;
        return;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        return;
    case 7:
        o->act[2]++;
        o->unk544 = 0;
        t->unkB1E = 4;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD590[(((u8)o->unkB99 * 5) + 2)]);
        return;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x40000, 0x100000);
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 0, 0xA, 0);
                func_0064C620(o, 1);
            } else {
                func_0062E1E0(o, 0xA);
            }
        }
        return;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        return;
    }
    CARRY(o, t)
    CARRY(o, t)
}
#endif

void func_00615080(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00615080(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    s16 turn;
    Thing *temp_v0;
    Thing *t;
    f32 *temp_a0_2;
    f32 *temp_a0_4;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(t) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x12;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        func_0055C520(o);
        v.x = t->pos[0] - o->unk38[0];
        v.y = t->pos[1] - o->unk38[1];
        v.y = 0.0f;
        v.z = t->pos[2] - o->unk38[2];
        var_f20 = func_00191A70(func_00191690(&v.x)) / 150.0f;
        if (!(var_f20 <= 1.0f)) {
            var_f20 = 1.0f;
        }
        func_00191750(&v.x);
        func_005A4E70(o, &D_006DD5E0[(u8)o->unkB99 * 3], &D_006DD5E0[(((u8)o->unkB99 * 3) + 1)], 1.0f - var_f20);
        func_0055C4E0(o);
        v2.x = BONE_AT(t, 29, 0);
        v2.z = BONE_AT(t, 29, 2);
        v2.y = o->unk38[1];
        func_00634420(o->unk38, o->unk38, &v2.x, 1.0f, 2.0f);
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8));
        func_00636770(o, 0x22);
        v2.x = BONE_AT(t, 29, 0);
        v2.z = BONE_AT(t, 29, 2);
        v2.y = o->unk38[1];
        func_00634420(o->unk38, o->unk38, &v2.x, 1.0f, 2.0f);
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 4:
        if ((func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8)) & 0xFF) == 2) {
            func_00636770(o, 0x23);
        }
        o->unk38[0] = BONE_AT(t, 29, 0);
        o->unk38[2] = BONE_AT(t, 29, 2);
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2]++;
        o->unk92 = t->rot[1] + 0x8000;
        func_005A4880(o, 0.0f, 0.0f, &D_006DD5E0[(((u8)o->unkB99 * 3) + 2)]);
        o->unkF4[0x21] &= 0xFE;
        func_005A9960((u8 *) o, 0xCB, 0);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        func_005A4490(o, 0x1042, 0.0f, 10.0f);
        o->unkF4[0x21] |= 1;
        o->unkC = FRAMES(40);
        o->unkC0[2] = -16.0f;
        o->unkCC[2] = o->unkC0[2] / (f32)o->unkC;
        temp_f0 = o->unkC0[2] - o->unkCC[2];
        o->unkC0[2] = temp_f0;
        o->unkD8[2] = temp_f0;
        o->unkC -= 1;
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1;
        func_005ADB20(o);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        if (o->unkC != 0) {
            o->unkC--;
            if (o->unkC != 0) {
                var_f1_2 = o->unkCC[2];
            } else {
                var_f1_2 = o->unkC0[2];
            }
            o->unkC0[2] -= var_f1_2;
            o->unkD8[2] = o->unkC0[2];
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_00636AD0(o F2_ARG(0));
        break;
    }
}
#endif

void func_00615840(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00615840(DrawObjFull *o) {
    u8 floor;
    Thing *t;
    u8 step;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if ((o->type == 0) && (t->unkC26 != o->kind)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB20 = 0x15;
        o->unk92 = t->rot[1];
        NO_STEP(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD610[(u8)o->unkB99 * 2]);
        o->unk92 = t->rot[1];
        func_0055C4E0(o);
        break;
    case 3:
        o->act[2]++;
    case 4:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        o->unk38[1] = o->unk184 - 160.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -32.0f, &D_006DD610[(((u8)o->unkB99 * 2) + 1)]);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            GO_ON(o, 0x4A);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_005E5B40(o->unk38, &floor, 3);
        if (floor == 3) {
            GO_ON(o, 0x4A);
            return;
        }
        TAKE_STOP(o);
        break;
    }
}
#endif

void func_00615CC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00615CC0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    u8 floor;
    s16 turn;
    Thing *temp_v0;
    Thing *t;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    u8 step;
    u8 var_v0;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                var_v0 = 5;
                if (o->act[2] != 4) {
                    var_v0 = 0xFF;
                    switch (o->act[2]) {
                    case 0:
                    case 1:
                    case 2:
                        var_v0 = 0xFF;
                    case 3:
                        goto block_16;
                    }
                } else {
block_16:
                    o->act[2] = var_v0;
                }
            }
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                o->act[2] = 5;
                break;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->unk54A &= 0xFFFE;
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x18;
        turn = temp_v0->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD630[(u8)o->unkB99 * 6]);
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD630[(((u8)o->unkB99 * 6) + 1)]);
        func_0055C4E0(o);
        o->unk92 = t->rot[1] + 0x8000;
        v2 = D_006DD8C8;
        func_00191410(&v2.x, FIELD(t->model, f32 *, 0x86C));
        o->unk38[0] = v2.x + BONE_AT(t, 19, 0);
        o->unk38[1] = v2.y + BONE_AT(t, 19, 1);
        o->unk38[2] = v2.z + BONE_AT(t, 19, 2);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        func_00636770(o, 0x2A);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x2B);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
            return;
        }
        v = D_006DD8D8;
        func_00191410(&v.x, FIELD(t->model, f32 *, 0x86C));
        o->unk38[0] = v.x + BONE_AT(t, 19, 0);
        o->unk38[1] = v.y + BONE_AT(t, 19, 1);
        o->unk38[2] = v.z + BONE_AT(t, 19, 2);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        break;
    case 5:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD630[(((u8)o->unkB99 * 6) + 3)]);
        func_0055C4E0(o);
        if (t != NULL) {
            t->unkB1E = 4;
            o->unk92 = t->rot[1] + 0x8000;
        }
        break;
    case 6:
        func_0055C030(o, 1.0f);
        floor = 0;
        if (o->unk188 != 0) {
            temp_f2 = func_005E5B40(o->unk38, &floor, 0xFF) - D_00239CD0;
            if ((floor == 2) || (floor == 0)) {
                if ((o->unk38[1] + o->unk4E4[1]) < temp_f2) {
                    o->act[2]++;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = temp_f2;
                    return;
                }
            } else {
                if ((o->unk38[1] + o->unk4E4[1]) < (o->unk184 - 220.0f)) {
                    o->act[2] = 0x14;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = o->unk184 - 220.0f;
                }
                if (!(o->unk38[1] <= o->unk184) && ((o->unk38[1] + o->unk4E4[1]) <= o->unk184)) {
                    func_001B7410(o, 2 F2_ARG(0));
                    return;
                }
            }
        } else {
            temp_f3 = func_005E5B40(o->unk38, &floor, 0xFF) - D_00239CD0;
            if ((o->unk38[1] + o->unk4E4[1]) < temp_f3) {
                o->act[2]++;
                o->unk4E4[1] = 0.0f;
                o->unk38[1] = temp_f3;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (o->unk188 == 0) {
            func_005ADB20(o);
        }
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD630[(((u8)o->unkB99 * 6) + 4)]);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            NEW_ACT(o, 3, 0x10, 0, 0);
        }
        break;
    case 0xA:
        o->act[2]++;
        o->unk544 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD630[(((u8)o->unkB99 * 6) + 2)]);
        o->unk92 = t->rot[1] + 0x8000;
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 |= GAME(0x120, 0x140);
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 8, 0, 0);
            o->unkBA0 |= GAME(0x1000, 0x400000);
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        if (!(o->unk1E4 < 124.0f)) {
            o->visible = 0;
        }
        break;
    case 0x14:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -32.0f, &D_006DD630[(((u8)o->unkB99 * 6) + 5)]);
        break;
    case 0x15:
        if ((s8)o->unk1E8[9] & 0x10) {
            NO_STEP(o);
            if (D_00306590.unkC != 0) {
                var_f1 = 16.0f;
            } else {
                var_f1 = 32.0f;
            }
            o->unkD8[1] = 60.0f / var_f1;
        }
        if (func_0055C030(o, 1.0f) > 0) {
            GO_ON(o, 0x4A);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_005E5B40(o->unk38, &floor, 3);
        if (floor == 3) {
            GO_ON(o, 0x4A);
            return;
        }
        TAKE_STOP(o);
        break;
    }
}
#endif

void func_006168B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006168B0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    u8 floor;
    s16 turn;
    Thing *temp_v0;
    Thing *t;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    u8 step;
    u8 var_v1;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            var_v1 = 5;
            if (o->act[2] != 4) {
                var_v1 = 0xFF;
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                    var_v1 = 0xFF;
                case 3:
                    goto block_27;
                }
            } else {
block_27:
                o->act[2] = var_v1;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->unk54A &= 0xFFFE;
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            GO_ON(o, 0x4A);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x19;
        turn = temp_v0->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD690[(u8)o->unkB99 * 6]);
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        turn = t->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &turn, 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -8.0f, &D_006DD690[(((u8)o->unkB99 * 6) + 1)]);
        func_0055C4E0(o);
        o->unk92 = t->rot[1] + 0x8000;
        v2 = D_006DD8E8;
        func_00191410(&v2.x, FIELD(t->model, f32 *, 0x86C));
        o->unk38[0] = v2.x + BONE_AT(t, 19, 0);
        o->unk38[1] = v2.y + BONE_AT(t, 19, 1);
        o->unk38[2] = v2.z + BONE_AT(t, 19, 2);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        func_00636770(o, 0x2C);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x2D);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
            return;
        }
        v = D_006DD8F8;
        func_00191410(&v.x, FIELD(t->model, f32 *, 0x86C));
        o->unk38[0] = v.x + BONE_AT(t, 19, 0);
        o->unk38[1] = v.y + BONE_AT(t, 19, 1);
        o->unk38[2] = v.z + BONE_AT(t, 19, 2);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        break;
    case 5:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD690[(((u8)o->unkB99 * 6) + 3)]);
        func_0055C4E0(o);
        if (t != NULL) {
            t->unkB1E = 4;
            o->unk92 = t->rot[1] + 0x8000;
        }
        break;
    case 6:
        func_0055C030(o, 1.0f);
        floor = 0;
        if (o->unk188 != 0) {
            temp_f2 = func_005E5B40(o->unk38, &floor, 0xFF) - D_00239CD0;
            if ((floor == 2) || (floor == 0)) {
                if ((o->unk38[1] + o->unk4E4[1]) < temp_f2) {
                    o->act[2]++;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = temp_f2;
                    return;
                }
            } else {
                if ((o->unk38[1] + o->unk4E4[1]) < (o->unk184 - 220.0f)) {
                    o->act[2] = 0x14;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = o->unk184 - 220.0f;
                }
                if (!(o->unk38[1] <= o->unk184) && ((o->unk38[1] + o->unk4E4[1]) <= o->unk184)) {
                    func_001B7410(o, 2 F2_ARG(0));
                    return;
                }
            }
        } else {
            temp_f3 = func_005E5B40(o->unk38, &floor, 0xFF) - D_00239CD0;
            if ((o->unk38[1] + o->unk4E4[1]) < temp_f3) {
                o->act[2]++;
                o->unk4E4[1] = 0.0f;
                o->unk38[1] = temp_f3;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (o->unk188 == 0) {
            func_005ADB20(o);
        }
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD690[(((u8)o->unkB99 * 6) + 4)]);
        break;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            NEW_ACT(o, 3, 0x10, 0, 0);
        }
        break;
    case 0xA:
        o->act[2]++;
        o->unk544 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_006DD690[(((u8)o->unkB99 * 6) + 2)]);
        o->unk92 = t->rot[1] + 0x8000;
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 |= GAME(0x120, 0x140);
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 8, 0, 0);
            o->unkBA0 |= GAME(0x1000, 0x400000);
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        if (!(o->unk1E4 < 124.0f)) {
            o->visible = 0;
        }
        break;
    case 0x14:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -32.0f, &D_006DD690[(((u8)o->unkB99 * 6) + 5)]);
        break;
    case 0x15:
        if ((s8)o->unk1E8[9] & 0x10) {
            NO_STEP(o);
            if (D_00306590.unkC != 0) {
                var_f1 = 16.0f;
            } else {
                var_f1 = 32.0f;
            }
            o->unkD8[1] = 60.0f / var_f1;
        }
        if (func_0055C030(o, 1.0f) > 0) {
            GO_ON(o, 0x4A);
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_005E5B40(o->unk38, &floor, 3);
        if (floor == 3) {
            GO_ON(o, 0x4A);
            return;
        }
        TAKE_STOP(o);
        break;
    }
}
#endif

void func_00617440(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00617440(DrawObjFull *o) {
    u8 floor;
    Thing *temp_v0;
    Thing *t;
    f32 var_f1;
    u8 step;
    t = NULL;
    floor = 0;
    step = o->act[2];
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (func_0060D820(t) == 0 || o->unkB1E == 6) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            GO_ON(o, 0x4A);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x1A;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1010, 0.0f, 2.0f);
        break;
    case 2:
        o->visible = 0;
        if (o->unkB1E == 0x62) {
            o->act[2]++;
            o->visible = 1;
            func_0055C520(o);
            if (D_00306590.unkC != 0) {
                var_f1 = 1.0f;
            } else {
                var_f1 = 2.0f;
            }
            func_005A4880(o, 2.0f / var_f1, 0.0f, &D_006DD6F0[(((u8)o->unkB99 * 2) + 1)]);
            *(Vec3 *)o->unk38 = *(Vec3 *)t->pos;
            o->unk92 = t->rot[1];
        }
        break;
    case 3:
        if (func_0055C030(o, 1.0f) > 0) {
            o->visible = 0;
            o->unk544 = 0;
            o->unkBA0 |= GAME(0x120, 0x140);
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 8, 0, 0);
            o->unkBA0 |= GAME(0x1000, 0x400000);
            func_0064C620(o, 1);
            NO_STEP(o);
            return;
        }
        *(Vec3 *)o->unk38 = *(Vec3 *)t->pos;
        o->unk92 = t->rot[1];
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_005E5B40(o->unk38, &floor, 3);
        if (floor == 3) {
            GO_ON(o, 0x4A);
            return;
        }
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00617440(DrawObjFull *o) {
    u8 frame[0x50];
    DrawObjFull *temp_v0;
    Thing *var_s1;

    u8 temp_s0;

    var_s1 = NULL;
    FIELD(frame, u8, 0x4F) = 0;
    temp_s0 = o->act[2];
    o->unk54A |= 0x1B;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (func_0060D820(var_s1) != 0) {
            if (o->unkB1E == 6) {
                goto block_12;
            }
        } else {
block_12:
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (DrawObjFull *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->unkB98;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20[0] = 0x13;
        o->act[3] = func_0062DA50(o, temp_v0, 0) != 0;
        o->unkC = 3;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + ((s16)(func_00346C50(o->unk38, var_s1->pos)));
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD6F0 + ((u8)o->unkB99 * 0x10))));
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 3:
        o->act[2]++;
        func_00636770(o, 0x20);
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0x21);
            if (o->unkC != 0) {
                o->unkC--;
                return;
            }
            o->unkB1E = 0;
            if (o->unk544 >= 2) {
                o->act[2] = 5;
                return;
            }
            o->act[2] = 6;
        }
        break;
    case 5:
        o->act[2] = 0xFF;
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        break;
    case 6:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD6F0 + ((((u8)o->unkB99 * 2) + 1) * 8))));
        break;
    case 7:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->unk544 = 0;
            o->unkBA0 |= 0x140;
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unkBA0 |= 0x400000;
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_005E5B40(o->unk38, (frame + 0x4F), 3);
        if (FIELD(frame, u8, 0x4F) == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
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

void func_006178C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006178C0(DrawObjFull *o) {
    Thing *t;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            if (o->act[2] != 0xB) {
                if (o->act[2] != 1) {
                    goto block_12;
                }
                if (func_001AF4D0() == 1) {
block_12:
                    o->act[2] = 0xFF;
                }
            }
        }
        if ((o->type == 0) && (t->unkC26 != o->kind) && (o->act[2] >= 2)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        t = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (t == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = t;
        o->unkB1D = t->set;
        t->unkB1C = 1;
        t->unkB1E = 1;
        t->unkB1D = o->kind;
        t->unkB24 = o;
        t->unkB28[0] = 0.0f;
        t->unkB28[1] = 0.0f;
        t->unkB28[2] = 0.0f;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) t, 0) != 0;
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        t->unkB1F = o->act[3];
        t->unkB20 = 0x14;
        o->unkC = FRAMES(60);
        NO_STEP(o);
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 1:
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        if (o->unkC == 0) {
            o->act[2] = 0xFF;
        } else {
            o->unkC--;
            if (o->unkB1E == 0x62) {
                o->act[2]++;
                o->unkB1E = 0;
                if (o->act[3] == 0) {
                    func_005A4880(o, 0.0f, 10.0f, &D_006DD710[(u8)o->unkB99 * 5]);
                } else {
                    func_005A4880(o, 0.0f, 10.0f, &D_006DD760[(u8)o->unkB99 * 5]);
                }
                func_0055C4E0(o);
            } else {
                func_0055C030(o, 1.0f);
                NO_STEP(o);
            }
        }
        break;
    case 2:
        o->unk92 = ((o->act[3] == 0) ? 0 : 0x8000) + func_00346C50(o->unk38, t->pos);
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkE = D_006DD1C0[0];
            o->unk10 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD710[((D_006DD1C0[o->unk10] == 0) ? 1 : 2) + ((u8)o->unkB99 * 5)]);
        } else {
            func_005A4880(o, 0.0f, 0.0f, &D_006DD760[((D_006DD1C0[o->unk10] == 0) ? 1 : 2) + ((u8)o->unkB99 * 5)]);
        }
        func_0055C4E0(o);
        break;
    case 4:
        o->act[2] = 6;
        func_00636770(o, (o->act[3] == 0) ? 0x24 : 0x26);
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->unk10 += 1;
            o->act[2] = 5;
            func_00636770(o, (o->act[3] == 0) ? 0x25 : 0x27);
        }
        if (o->unk544 < 2) {
            o->act[2] = 0xA;
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
        }
        if (func_001AF510() == 1) {
            if (o->act[2] != 0xA) {
            } else if (o->type == 1) {
                o->unkBA0 |= GAME(0x10000000, 0x80000);
                func_0064C620(o, 1);
                o->unkBA0 &= ~GAME(0x10000000, 0x80000);
            } else {
                func_0064C620(o, 1);
            }
        }
        break;
    case 0xA:
        o->act[2]++;
        t->unkB1E = 4;
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD710[(((u8)o->unkB99 * 5) + 3)]);
        } else {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD760[(((u8)o->unkB99 * 5) + 3)]);
        }
        break;
    case 0xB:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP_IN(o, 15.0f);
        return;
    }
    CARRY(o, t)
}
#endif

void func_006180F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006180F0(DrawObjFull *o) {
    Vec3 v;
    Thing *temp_v0;
    Thing *t;
    f32 var_f0;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(t) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 6;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD7B0[(u8)o->unkB99 * 2]);
        v.x = 140.0f;
        v.z = 0.0f;
        v.y = 0.0f;
        func_00191410(&v.x, t->mtx);
        v.x += t->mtx[0xC];
        v.y += t->mtx[0xD];
        v.z += t->mtx[0xE];
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC34[0] = FIELD(&v.x, f32, 0);
        o->unkC34[1] = FIELD(&v.x, f32, 4);
        o->unkC34[2] = FIELD(&v.x, f32, 8);
        o->unk10 = 8;
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        func_0055C4E0(o);
        break;
    case 3:
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        if (o->unkE != 0) {
            o->unkE--;
            o->unk92 += o->unkC4E;
        } else if (func_00543460(o, 0, 0.0f, 1.0f)) {
            if (D_00306590.unkC != 0) {
                var_f0 = D_0023AC8C / 2.0f;
            } else {
                var_f0 = D_0023AC8C;
            }
            o->unkE = (s32)var_f0;
            TURN_TO(o, t->rot[1])
        }
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x18);
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x19);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DD7B0[(((u8)o->unkB99 * 2) + 1)]);
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006180F0(DrawObjFull *o) {
    u8 frame[0x50];
    Thing *var_s1;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_a0;
    s32 temp_s0;
    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) && ((s32) o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1U);
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 6) {
            if (temp_a0 != 5) {
                if (temp_a0 != 4) {
                    if (temp_a0 != 3) {
                        if (temp_a0 != 2) {
                            if (temp_a0 != 1) {
                                if (temp_a0 != 0) {
                                    return;
                                }
                                o->act[2] = temp_a0 + 1;
                                o->unk54F = 0xB0;
                                o->unkD10[0] = 1;
                                func_00635920(o);
                                o->unkB22 = 0;
                                o->unkB1E = 0;
                                o->unkB9D[2] = 0;
                                temp_v0 = (u8 *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
                                if (temp_v0 == NULL) {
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
                                o->unkB24 = temp_v0;
                                o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
                                FIELD(temp_v0, s8, 0xB34) = 1;
                                FIELD(temp_v0, s8, 0xB36) = 1;
                                FIELD(temp_v0, u8, 0xB35) = (u8) o->kind;
                                FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
                                FIELD(temp_v0, s8, 0xB38) = 6;
                                o->unk4E4[0] = 0.0f;
                                o->unk4E4[1] = 0.0f;
                                o->unk4E4[2] = 0.0f;
                                return;
                            }
                            o->act[2] = temp_a0 + 1;
                            goto block_29;
                        }
block_29:
                        o->act[2] += 1;
                        o->unkE = 0;
                        o->unk10 = 0;
                        func_0055C520((DrawObjFull *)o);
                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD7B0 + ((u8) o->unkB99 * 0x10))));
                        FIELD(frame, f32, 0x40) = 170.0f;
                        FIELD(frame, f32, 0x44) = 0.0f;
                        FIELD(frame, f32, 0x48) = -20.0f;
                        func_00191410((f32 *)(frame + 0x40), var_s1->mtx);
                        FIELD(frame, f32, 0x40) += var_s1->mtx[0xC];
                        FIELD(frame, f32, 0x44) += var_s1->mtx[0xD];
                        FIELD(frame, f32, 0x48) += var_s1->mtx[0xE];
                        o->unkC40[0] = o->unk38[0];
                        o->unkC40[1] = o->unk38[1];
                        o->unkC40[2] = o->unk38[2];
                        o->unkC34[0] = FIELD((frame + 0x40), f32, 0);
                        o->unkC34[1] = FIELD((frame + 0x40), f32, 4);
                        o->unkC34[2] = FIELD((frame + 0x40), f32, 8);
                        o->unk10 = 8;
                        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32) (8 - o->unk10), 8.0f);
                        temp_v0_2 = o->unk10;
                        if (temp_v0_2 != 0) {
                            o->unk10 = temp_v0_2 - 1;
                        }
                        func_0055C4E0((DrawObjFull *)o);
                        return;
                    }
                    func_00634420(o->unk38, o->unkC40, o->unkC34, (f32) (8 - o->unk10), 8.0f);
                    temp_v0_3 = o->unk10;
                    if (temp_v0_3 != 0) {
                        o->unk10 = temp_v0_3 - 1;
                    }
                    temp_v0_4 = o->unkE;
                    if (temp_v0_4 != 0) {
                        o->unkE = temp_v0_4 - 1;
                        o->unk92 += o->unkC4E;
                    } else if (func_00543460(o, 0U, 0.0f, 1.0f) != 0) {
                        o->unkE = (D_00306590.unkC == 0) ? 0xA : 5;
                        o->unkC4E = (s16) ((s64) ((s16)((((var_s1->rot[1] - 0x4000) & 0xFFFF) - (u16) o->unk92))) / (s16) o->unkE);
                    }
                    if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
                        func_00636770(o, 0x18U);
                        o->act[2] += 1;
                    }
                } else {
                    if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
                        func_00636770(o, 0x19U);
                    }
                    if (o->unkB1E == 0x63) {
                        o->unkB1E = 0;
                        o->act[2] += 1;
                    }
                }
            } else {
                var_s1->unkB1E = 4;
                func_0055C520((DrawObjFull *)o);
                o->act[2] += 1;
                func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD7B0 + ((((u8) o->unkB99 * 2) + 1) * 8))));
            }
        } else if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
    } else {
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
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

void func_00618750(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_00618750(DrawObjFull *o) {
    Thing *temp_v0;
    Thing *t;
    s32 lost;
    u8 temp_a1;
    u8 step;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        lost = 0;
        if (t == NULL) {
            goto block_13;
        }
        if (t->active == 0) {
            lost = 1;
        }
        if ((func_0060D820(t) == 0) || (o->unkB1E == 6)) {
            lost = 1;
        }
        if ((o->type == 0) && (t->unkC26 != o->kind) && (o->act[2] >= 2)) {
block_13:
            lost = 1;
        }
        if (lost != 0) {
            switch (o->act[2]) {
            case 2:
                o->act[2] = 0xFF;
                break;
            case 4:
                temp_a1 = (u8)o->unkB99;
                if (temp_a1 == 0) {
                    if (o->unk1F2 != 1) {
                        goto block_23;
                    }
                    NEW_ACT(o, 3, 0x10, 0, 0);
                    func_0064C620(o, 1);
                    return;
                }
block_23:
                if ((temp_a1 == 1) && (o->unk1F2 == 0x33)) {
                    NEW_ACT(o, 3, 0x10, 0, 0);
                    func_0064C620(o, 1);
                    return;
                }
                break;
            }
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0xA;
        NO_STEP(o);
        return;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        o->act[3] = func_0062DA50(o, (DrawObjFull *) t, 0) != 0;
        o->unk92 = t->rot[1] + ((o->act[3] == 0) ? 0x8000 : 0);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD7D0[(((o->act[3] == 0) ? 0 : 5) & 0xFF) + ((u8)o->unkB99 * 6)]);
        func_0055C4E0(o);
        return;
    case 3:
        if (func_0055C030(o, 1.0f) == 1) {
            if (o->act[3] == 0) {
                func_005A4880(o, 0.0f, 10.0f, &D_006DD7D0[(((u8)o->unkB99 * 6) + 1)]);
            } else {
                o->unk92 += -0x8000;
                func_005A4880(o, 0.0f, 0.0f, &D_006DD7D0[(((u8)o->unkB99 * 6) + 1)]);
            }
            func_0055C4E0(o);
            o->act[2]++;
            func_00636770(o, 0x1A);
            return;
        }
        return;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x1B);
        }
        if (o->unk544 == 1) {
            o->unkB1E = 0;
            o->act[2] = 9;
            func_005A4880(o, 0.0f, 10.0f, &D_006DD7D0[(((u8)o->unkB99 * 6) + 3)]);
            return;
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
            return;
        }
        break;
    case 5:
        if (t != NULL) {
            t->unkB1E = 4;
        }
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DD7D0[(((u8)o->unkB99 * 6) + 2)]);
        o->act[2]++;
        return;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
            return;
        }
        break;
    case 7:
        o->act[2]++;
        if (t != NULL) {
            t->unkB1E = 5;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006DD7D0[(((u8)o->unkB99 * 6) + 4)]);
        return;
    case 8:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
            return;
        }
        break;
    case 9:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            return;
        }
        break;
    case 0xA:
        o->unkBA0 &= ~GAME(0x40000, 0x100000);
        o->unk544 = 0;
        if (o->type == 1) {
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 0, 0xA, 0);
            func_0064C620(o, 1);
            return;
        }
        func_0062E1E0(o, 0xA);
        return;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#endif

void func_00618F60(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00618F60(DrawObjFull *o) {
    Vec3 v;
    Thing *temp_v0;
    Thing *t;
    f32 var_f0;
    s32 var_v0;
    u8 step;
    void *temp_v0_2;
    t = NULL;
    step = o->act[2];
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if (o->act[2] != 0) {
        t = &D_003FFCA0[D_0071A030[o->unkB1D].obj];
        if (t == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (t->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(t) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != step) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->set;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20 = 0x17;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) temp_v0, 0) != 0;
        temp_v0->unkB1F = o->act[3];
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520(o);
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD830[(((u8)o->unkB99 * 2) + 1)]);
        } else {
            func_005A4880(o, 0.0f, 10.0f, &D_006DD830[(u8)o->unkB99 * 2]);
        }
        v = *(Vec3 *)D_006DD910[o->act[3] & 1];
        func_00191410(&v.x, t->mtx);
        v.x += t->mtx[0xC];
        v.y += t->mtx[0xD];
        v.z += t->mtx[0xE];
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC34[0] = FIELD(&v.x, f32, 0);
        o->unkC34[1] = FIELD(&v.x, f32, 4);
        o->unkC34[2] = FIELD(&v.x, f32, 8);
        o->unk10 = 8;
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        func_0055C4E0(o);
        break;
    case 3:
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        if (o->unkE != 0) {
            o->unkE--;
            o->unk92 += o->unkC4E;
        } else if (func_00543460(o, 0, 0.0f, 1.0f)) {
            if (D_00306590.unkC != 0) {
                var_f0 = D_0023AC8C / 2.0f;
            } else {
                var_f0 = D_0023AC8C;
            }
            o->unkE = (s32)var_f0;
            if (o->act[3] == 0) {
                TURN_TO(o, t->rot[1] + 0x8000)
            } else {
                TURN_TO(o, t->rot[1])
            }
        }
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x28);
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 2) {
            func_00636770(o, 0x29);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        t->unkB1E = 4;
        func_0055C520(o);
        o->act[2] = 0xFF;
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00618F60(DrawObjFull *o) {
    Vec3 v;
    DrawObjFull *temp_v0;
    Thing *var_s1;
    f32 *temp_v0_2;
    s32 var_v0;

    u8 temp_s0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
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
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if (((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) && (o->act[2] < 5)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = (DrawObjFull *)func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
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
        o->unkB24 = temp_v0;
        o->unkB1D = temp_v0->unkB98;
        temp_v0->unkB1C = 1;
        temp_v0->unkB1E = 1;
        temp_v0->unkB1D = o->kind;
        temp_v0->unkB24 = o;
        temp_v0->unkB20[0] = 0x17;
        o->act[3] = func_0062DA50(o, temp_v0, 0) != 0;
        temp_v0->unkB1F = o->act[3];
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        o->unk10 = 0;
        func_0055C520((DrawObjFull *)o);
        if (o->act[3] == 0) {
            func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD830 + ((((u8)o->unkB99 * 2) + 1) * 8))));
        } else {
            func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)((u8 *)D_006DD830 + ((u8)o->unkB99 * 0x10))));
        }
        temp_v0_2 = D_006DD910[o->act[3] & 1];
        FIELD(&v.x, f32, 0) = FIELD(temp_v0_2, f32, 0);
        FIELD(&v.x, f32, 4) = (f32)temp_v0_2[1];
        FIELD(&v.x, f32, 8) = (f32)temp_v0_2[2];
        func_00191410(&v.x, var_s1->mtx);
        v.x += var_s1->mtx[0xC];
        v.y += var_s1->mtx[0xD];
        v.z += var_s1->mtx[0xE];
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC34[0] = FIELD(&v.x, f32, 0);
        o->unkC34[1] = FIELD(&v.x, f32, 4);
        o->unkC34[2] = FIELD(&v.x, f32, 8);
        o->unk10 = 8;
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 3:
        func_00634420(o->unk38, o->unkC40, o->unkC34, (f32)(8 - o->unk10), 8.0f);
        if (o->unk10 != 0) {
            o->unk10--;
        }
        if (o->unkE != 0) {
            o->unkE--;
            o->unk92 += o->unkC4E;
        } else if (func_00543460(o, 0, 0.0f, 1.0f) != 0) {
            o->unkE = (D_00306590.unkC == 0) ? 0xA : 5;
            if (o->act[3] == 0) {
                var_v0 = (s64)((s16)((((var_s1->rot[1] + 0x8000) & 0xFFFF) - (u16)o->unk92))) / (s16)o->unkE;
            } else {
                var_v0 = (s64)((s16)(((u16)var_s1->rot[1] - (u16)o->unk92))) / (s16)o->unkE;
            }
            o->unkC4E = (s16)var_v0;
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0x28);
            o->act[2]++;
        }
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 2) {
            func_00636770(o, 0x29);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((DrawObjFull *)o);
        o->act[2] = 0xFF;
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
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

void func_00619630(DrawObjFull *o, f32 *out, const f32 *ofs) {
    f32 v[3];

    *(Vec3 *)v = *(Vec3 *)ofs;
    func_00191590(v, D_00239D30 * (o->unk92 & 0xFFFF) / 65536.0f);
    out[0] = o->unk38[0] + v[0];
    out[1] = o->unk38[1] + v[1];
    out[2] = o->unk38[2] + v[2];
}

/* Whether enemy t notices the one it goes for enough to take hold of them. */

void func_006311C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006311C0(DrawObjFull *o) {
    if (o->type == 0 && func_001AF4D0() == 1 && FIELD(o, u8, GAME(0xFF0, 0xBB4)) != 0) {
        if (rnd() % 100 < D_006E6C50[o->unkB98]) {
            o->unkBA4 |= 0x800000;
        } else {
            o->unkBA4 &= ~0x800000;
        }
    } else {
        o->unkBA4 |= 0x800000;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00636770(DrawObjFull *o, u8 n) {
    s32 hurt;
    s32 virus;
    f32 bleed;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        if (func_001AF540(o) == 1) {
            func_00634260(o, 3);
            func_006AC7D0();
        }
        break;
    case 1:
        if (func_001AF510() == 1 && func_001AF340(D_0048BF60.unk1D) == 0) {
            return;
        }
        break;
    }
    if (o->unkBA0 & GAME(0x400000, 0x10000000)) {
        return;
    }
    hurt = D_006F9BE0[D_006FB3E0[n][0]][D_0048BF60.unkBA & 3][rnd() & 7];
    virus = D_006FA7E0[D_006FB3E0[n][1]][D_0048BF60.unkBA & 3][rnd() & 7];
    bleed = (u32)D_006FB3E0[n][2];
    if (func_0062E5B0(o, hurt, 0) != 0) {
        o->unk544 = 1;
    }
    func_0062E6A0(o, virus, 0);
    if (rnd() % 100 < bleed) {
        func_0062ED10(o, 2);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006FB3E1[];
extern u8 D_006FB3E2[];
s32 func_001B6980(s32 a);
u8 func_005C14C0(DrawObjFull *o, u16 id);

void func_00636770(DrawObjFull *o, u8 n) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f20;
    s32 temp_s1;
    s32 temp_v1;
    s32 var_v1;
    s32 var_v1_2;
    s64 var_a1;
    u16 *temp_s0;
    u16 *temp_s0_2;
    u16 temp_s2;
    u16 var_s0;
    u8 temp_v0;

    switch (o->type) {
    case 0:
        if (o->kind == D_0048BF60.unk1D) {
            if (func_001AF540(o) == 1) {
                func_00634260(o, 3);
                if (func_001B6980(0xAD) == 0) {
                    func_006AC7D0();
                }
            }
        default:
block_9:
            temp_v1 = n & 0xFF;
            if (!(o->unkBA0 & 0x10000000)) {
                temp_s1 = temp_v1 * 4;
                temp_s0 = D_006F9BE0[*D_006FB3E0[temp_v1]][D_0048BF60.unkBA & 3];
                temp_s2 = temp_s0[func_001ADEF0(1) & 0xFFFF & 7];
                temp_s0_2 = D_006FA7E0[FIELD((D_006FB3E1 + temp_s1), u8, 0)][D_0048BF60.unkBA & 3];
                temp_v0 = FIELD((D_006FB3E2 + temp_s1), u8, 0);
                var_s0 = temp_s0_2[func_001ADEF0(1) & 0xFFFF & 7];
                if ((s32)temp_v0 >= 0) {
                    var_f20 = (f32)temp_v0;
                } else {
                    var_f20 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
                }
                var_a1 = (s64)(s64)temp_s2 << 0x30;
                if (D_0048BF60.unkC6 & 8) {
                    if ((s32)temp_s2 >= 0) {
                        var_f0 = (f32)temp_s2;
                    } else {
                        var_f0 = 2.0f * (f32)((temp_s2 >> 1) | (temp_s2 & 1));
                    }
                    temp_f1 = 2.0f * var_f0;
                    if (!(temp_f1 >= 2.1474836e9f)) {
                        var_v1 = (s32)temp_f1;
                    } else {
                        var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
                    }
                    if ((s32)var_s0 >= 0) {
                        var_f0_2 = (f32)var_s0;
                    } else {
                        var_f0_2 = 2.0f * (f32)((var_s0 >> 1) | (var_s0 & 1));
                    }
                    temp_f1_2 = 2.0f * var_f0_2;
                    if (!(temp_f1_2 >= 2.1474836e9f)) {
                        var_v1_2 = (s32)temp_f1_2;
                    } else {
                        var_v1_2 = (s32)(temp_f1_2 - 2.1474836e9f) | 0x80000000;
                    }
                    var_s0 = var_v1_2 & 0xFFFF;
                    var_a1 = (s64)(var_v1 & 0xFFFF) << 0x30;
                }
                if (func_0062E5B0(o, (s32)(var_a1 >> 0x30), 0) != 0) {
                    o->unk544 = 1;
                }
                func_0062E6A0(o, var_s0, 0);
                if ((func_005C14C0(o, 0x1A2) == 0) && ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < var_f20)) {
                    func_0062ED10(o, 2);
                }
            }
        }
        break;
    case 1:
        if ((func_001AF510() != 1) || (func_001AF340((s32)D_0048BF60.unk1D) != 0)) {
            goto block_9;
        }
        break;
    }
}
#endif
#endif

/* Whether our player breaks loose by luck this time (unkBA4 bit 0x800000; by the character). */

void func_00636AD0(DrawObjFull *o F2_ARG(s32 how)) {
    s16 a = func_00346C50(o->unk38, FIELD(o->model, f32 *, 0x874) + 12);
    s32 front = ((a - o->unk92 + 0x4000) & 0xFFFF) < 0x8000;

    if (o->unk544 == 0 && !(o->unkBA0 & GAME(0x80, 0x20))) {
        if (o->type == 1) {
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            NEW_ACT(o, 4, 0, 0xA, 0);
        } else {
            func_0062E1E0(o, 0xA);
        }
        switch (o->unk520) {
        case 0x1043:
            func_0055C030(o, 1.0f);
            break;
        case 0x1044:
            func_0055C030(o, 1.0f);
            break;
        default:
            func_0055C520(o);
            if (front) {
                func_005A4490(o, 0x1043, 0.0f, 10.0f);
            } else {
                func_005A4490(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
    } else {
        NEW_ACT(o, 3, front ? 0x11 : 0x10, 0, 0);
    }
    func_0064C620(o, 1);
}

/* How hard bite n (D_006FB3E0: the damage's row, the virus's, the chance to bleed) hits o. */

/* Whether enemy t still has hold of someone (action 2), by its kind: in the attack that holds, up to the
   step where it lets go. */
#ifdef NON_MATCHING   /* written out by kind */
#ifndef VERSION_F2
s32 func_0060D820(Thing *t) {
    if (t->act[0] != 2) {
        return 0;
    }
    switch (t->kind) {
    case 0:
        return t->act[1] == 3 && t->act[2] < 3;
    case 1:
        return t->act[1] == 0 || t->act[1] == 1 || t->act[1] == 2 || t->act[1] == 8;
    case 2:
        return t->act[1] == 2 && t->act[2] < 4;
    case 0xC:
    case 0x1E:
    case 0x23:
        return t->act[1] == 1 && t->act[2] < 3;
    case 0x10:
        return (t->act[1] == 3 && t->act[2] < 4) || (t->act[1] == 5 && t->act[2] < 4) ||
               (t->act[1] == 7 && t->act[2] < 4);
    case 0x12:
        return (t->act[1] == 3 && t->act[2] < 4) || (t->act[1] == 5 && t->act[2] < 6) ||
               (t->act[1] == 7 && t->act[2] < 5);
    case 0x14:
        return t->act[1] == 2 && t->act[2] < 3;
    case 0x17:
        return (t->act[1] == 2 && t->act[2] < 4) || (t->act[1] == 4 && t->act[2] < 5) ||
               (t->act[1] == 6 && t->act[2] < 5);
    case 0x1B:
        return (t->act[1] == 2 && t->act[2] < 6) || (t->act[1] == 3 && t->act[2] < 6);
    case 0x24:
        return t->act[1] == 3 && t->act[2] < 10;
    case 5:
        return t->act[1] == 2 && t->act[2] < 5;
    case 0x3B:
        return t->act[1] == 1;
    case 0x1A:
        return FIELD(t, u8, 0xCE8);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0060D820(Thing *t) {
    if (t->act[0] != 2) {
        return 0;
    }
    if (t->kind != 0x1A) {
        return (t->unkC94 & 0x2000) != 0;
    }
    return (s32)t->padCD0[0x18];
}
#endif
#endif

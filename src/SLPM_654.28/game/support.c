#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "actions.h"

/* GAME.BIN: helping a hurt partner along: one offers a shoulder, both walk as one, and let go. */

extern MotRef D_006DC2D0[]; /* the supporter's motions: standing, letting go, forwards, back, turns */
extern MotRef D_006DC320[]; /* the supported one's */
extern MotRef D_006DC3B0[];
extern u16 D_006DC4F8[][2];     /* the lifting motion, by the other's unkB99 and whether they are down */
extern u16 D_006DC500[];        /* the lifted one's */
extern Vec3 D_006DC508;         /* where the supporter stands, seen from the other */
extern u16 D_0038968C[];         /* how many times someone was helped up */
extern f32 D_00239DDC;
extern f32 D_00239D30;          /* 2 pi */
extern f32 D_00239DE0;          /* a tall one's height */
extern f32 D_00239DE4, D_00239DE8;  /* the point between the two, from the supporter */
extern f32 D_00239DEC, D_00239DF0;  /* the supported one, from it */
extern f32 D_00239DF4, D_00239DF8;  /* the supporter, from it */

/* Degrees as the game's angle (0x10000 a turn), rounded. */
#define ROT(deg) ((s16)(s32)(0.5f + 65536.0f * (deg) / 360.0f))

DrawObjFull *func_006350A0(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, s32 kind);
void func_0055C450(DrawObjFull *o, u8 bone, s16 *rot);
s32 func_001AF540(DrawObjFull *o);
s32 func_001AF510(void);
s32 func_001AF4D0(void);
u16 func_001ADEF0(s32 a);
ret_s8 func_0062E5B0(DrawObjFull *o, u16 n, s32 how);
void func_0034B7D0(s32 kind, s32 a, s32 b);
ret_s16 func_00346C50(const f32 *a, const f32 *b);
void func_00191590(f32 *v, f32 angle);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00683590(DrawObjFull *o, u8 id);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DB40(DrawObjFull *o);
void func_00540080(s32 n);
u16 func_00635120(DrawObjFull *p);
void func_0018F7C0(f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

void func_006012C0(DrawObjFull *o);
void func_00601530(DrawObjFull *o);

/* After 0x98-0xA2, 0xB5, 0xDD (supporting): lets go (0xA2) when the partner is gone or no longer
   held, on CROSS (0x10), and goes from one way of walking to another by the pad (1 up, 2 down, 4 / 8
   the sides); CIRCLE (0x20) 0xB5. */
s32 func_005F61C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* jump table indexed with addi; masks computed in delay slots */
#ifndef VERSION_F2
s32 func_005F61C0(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    if (p == NULL && o->act[1] != 0xDD && o->act[1] != 0xB5 && o->act[1] != 0xA2) {
        GO_ON_AT(o, 0xA2, 0xFF, 0);
        return 1;
    }
    /* with no partner the PS2 reads one at address 0, which is nobody's */
    if (p == NULL || p->act[0] != 1 || (p->act[0] == 1 && p->act[1] == 0xAD)) {
        if (o->act[1] != 0xDD && o->act[1] != 0xB5 && o->act[1] != 0xA2) {
            GO_ON_AT(o, 0xA2, 0xFF, 0);
            return 1;
        }
    }
    if ((p == NULL || func_006350A0(p) != o) && o->act[1] != 0xA2) {
        GO_ON_AT(o, 0xA2, 0xFF, 0);
        return 1;
    }
    if ((o->act[1] != 0xDD) && (o->type == 0) && (func_0061D9A0(o) != 0)) {
        return 1;
    }
    switch (o->act[1]) {
    case 0xA1:
        if (o->act[2] < 2) {
            return 0;
        }
        if (p->act[0] != 1) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            GO_ON_AT(o, 0xA2, 0xFF, 0);
            return 1;
        }
        switch (p->act[1]) {
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
        case 0xAD:
            return 0;
        default:
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            GO_ON_AT(o, 0xA2, 0xFF, 0);
            return 1;
        }
    case 0x98:
        if (o->unkB9B == 2) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0)) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (o->ctrl.pressed & 0x20) {
            GO_ON(o, 0xB5);
            return 1;
        }
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (o->ctrl.cur & 1) {
            GO_ON(o, 0x9B);
            return 1;
        }
        if (o->ctrl.cur & 2) {
            GO_ON(o, 0x9E);
            return 1;
        }
        if (o->ctrl.cur & 8) {
            GO_ON(o, 0x99);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            GO_ON(o, 0x9A);
            return 1;
        }
        return 0;
    case 0x99:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (o->ctrl.cur & 1) {
            GO_ON(o, 0x9B);
            return 1;
        }
        if (o->ctrl.cur & 2) {
            GO_ON(o, 0x9E);
            return 1;
        }
        if (!(o->ctrl.cur & 8)) {
            GO_ON(o, 0x98);
            return 1;
        }
        return 0;
    case 0x9A:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (o->ctrl.cur & 1) {
            GO_ON(o, 0x9B);
            return 1;
        }
        if (o->ctrl.cur & 2) {
            GO_ON(o, 0x9E);
            return 1;
        }
        if (!(o->ctrl.cur & 4)) {
            GO_ON(o, 0x98);
            return 1;
        }
        return 0;
    case 0x9B:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 1)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 8) {
            GO_ON_AT(o, 0x9C, 2, 0);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            GO_ON_AT(o, 0x9D, 2, 0);
            return 1;
        }
        return 0;
    case 0x9C:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 1)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 2) {
            GO_ON(o, 0x9E);
            return 1;
        }
        if (!(o->ctrl.cur & 8)) {
            GO_ON_AT(o, 0x9B, 2, 0);
            return 1;
        }
        return 0;
    case 0x9D:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 1)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 2) {
            GO_ON(o, 0x9E);
            return 1;
        }
        if (!(o->ctrl.cur & 4)) {
            GO_ON_AT(o, 0x9B, 2, 0);
            return 1;
        }
        return 0;
    case 0x9E:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 2)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 8) {
            GO_ON_AT(o, 0x9F, 2, 0);
            return 1;
        }
        if (o->ctrl.cur & 4) {
            GO_ON_AT(o, 0xA0, 2, 0);
            return 1;
        }
        return 0;
    case 0x9F:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 2)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 1) {
            GO_ON(o, 0x9B);
            return 1;
        }
        if (!(o->ctrl.cur & 8)) {
            GO_ON_AT(o, 0x9E, 2, 0);
            return 1;
        }
        return 0;
    case 0xA0:
        if (o->ctrl.pressed & 0x10) {
            GO_ON(o, 0xA2);
            return 1;
        }
        if (!(o->ctrl.cur & 2)) {
            GO_ON(o, 0x98);
            return 1;
        }
        if (o->ctrl.cur & 1) {
            GO_ON(o, 0x9B);
            return 1;
        }
        if (!(o->ctrl.cur & 4)) {
            GO_ON_AT(o, 0x9E, 2, 0);
            return 1;
        }
        return 0;
    case 0xB5:
        if (o->act[2] != 3) {
            return 0;
        }
        if (func_0061DB40(o) != 0) {
            return 1;
        }
        return 0;
    case 0xDD:
        if (o->act[2] != 3) {
            return 0;
        }
        o->unkAB8 = 1;
        if (func_0061D7A0(o, 0) != 0) {
            func_0064C620(o, 3);
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061D1F0(DrawObjFull *o);

s32 func_005F61C0(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s32 var_v0;
    u32 temp_a0;
    u32 temp_v1_10;
    u32 temp_v1_11;
    u32 temp_v1_12;
    u32 temp_v1_4;
    u32 temp_v1_5;
    u32 temp_v1_6;
    u32 temp_v1_7;
    u32 temp_v1_8;
    u32 temp_v1_9;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    temp_v0 = func_006350A0(o);
    if (temp_v0 != NULL) {
        goto block_7;
    }
    if (o->act[0] == 1) {
        goto block_3;
    }
    goto block_6;
block_3:
    temp_v1 = o->act[1];
    if (temp_v1 == 0xDD) {
        goto block_7;
    }
    if (temp_v1 == 0xB5) {
        goto block_7;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_6:
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_7:
    if (temp_v0->act[0] == 1) {
        goto block_9;
    }
    goto block_10;
block_9:
    if (temp_v0->act[1] != 0xAD) {
        goto block_14;
    }
block_10:
    temp_v1_2 = o->act[1];
    if (temp_v1_2 == 0xDD) {
        goto block_13;
    }
    if (temp_v1_2 == 0xB5) {
        goto block_13;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_13:
block_14:
    if (func_006350A0(temp_v0) == o) {
        goto block_16;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_16:
    if (o->type != 0) {
        goto block_19;
    }
    if (func_0061D1F0(o) == 0) {
        goto block_19;
    }
    return 1;
block_19:
    if (o->act[1] == 0xDD) {
        goto block_23;
    }
    if (o->type != 0) {
        goto block_23;
    }
    if (func_0061D9A0(o) == 0) {
        goto block_23;
    }
    return 1;
block_23:
    temp_v1_3 = o->act[1];
    if (temp_v1_3 == 0xDD) {
        goto block_177;
    }
    if (temp_v1_3 == 0xB5) {
        goto block_172;
    }
    if (temp_v1_3 == 0xA0) {
        goto block_159;
    }
    if (temp_v1_3 == 0x9F) {
        goto block_146;
    }
    if (temp_v1_3 == 0x9E) {
        goto block_133;
    }
    if (temp_v1_3 == 0x9D) {
        goto block_120;
    }
    if (temp_v1_3 == 0x9C) {
        goto block_107;
    }
    if (temp_v1_3 == 0x9B) {
        goto block_94;
    }
    if (temp_v1_3 == 0x9A) {
        goto block_81;
    }
    if (temp_v1_3 == 0x99) {
        goto block_68;
    }
    if (temp_v1_3 == 0x98) {
        goto block_42;
    }
    if (temp_v1_3 == 0xA1) {
        goto block_36;
    }
    goto block_182;
block_36:
    if ((s32) o->act[2] < 2) {
        goto block_182;
    }
    if (temp_v0->act[0] == 1) {
        goto block_39;
    }
    o->unkBA0 &= 0xF7FFFFFF;
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_39:
    temp_v0_2 = temp_v0->act[1];
    if ((u32) (temp_v0_2 - 0xA3) >= 0xBU) {
        goto block_41;
    }
    switch (temp_v0_2) {
    case 0xA3: goto swNone_0xA3;
    case 0xA4: goto swNone_0xA4;
    case 0xA5: goto swNone_0xA5;
    case 0xA6: goto swNone_0xA6;
    case 0xA7: goto swNone_0xA7;
    case 0xA8: goto swNone_0xA8;
    case 0xA9: goto swNone_0xA9;
    case 0xAA: goto swNone_0xAA;
    case 0xAB: goto swNone_0xAB;
    case 0xAC: goto swNone_0xAC;
    case 0xAD: goto swNone_0xAD;
    }
block_41:
    o->unkBA0 &= 0xF7FFFFFF;
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0xFF;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_42:
    if (o->unkB9B != 2) {
        goto block_44;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_44:
    if (o->type != 0) {
        goto block_49;
    }
    if (func_001AF4D0() != 1) {
        goto block_49;
    }
    if (o->isNpc == 0) {
        goto block_49;
    }
    if (FIELD(o, u16, 0x10D6) != 0) {
        goto block_49;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_49:
    temp_a0 = o->ctrl.pressed;
    if (!(temp_a0 & 0x20)) {
        goto block_51;
    }
    o->act[0] = 1;
    o->act[1] = 0xB5;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_51:
    var_v0 = temp_a0 & 0x10;
    if (o->unkB98 != 7) {
        goto block_55;
    }
    if (!(temp_a0 & 0x400)) {
        goto block_54;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_54:
    var_v0 = temp_a0 & 0x10;
block_55:
    if (var_v0 == 0) {
        goto block_57;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_57:
    temp_v1_4 = o->ctrl.cur;
    if (!(temp_v1_4 & 1)) {
        goto block_60;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_60:
    if (!(temp_v1_4 & 2)) {
        goto block_63;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_63:
    if (!(temp_v1_4 & 8)) {
        goto block_66;
    }
    o->act[0] = 1;
    o->act[1] = 0x99;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_66:
    if (!(temp_v1_4 & 4)) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9A;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_68:
    if (o->unkB98 != 7) {
        goto block_71;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_71;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_71:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_73;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_73:
    temp_v1_5 = o->ctrl.cur;
    if (!(temp_v1_5 & 1)) {
        goto block_76;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_76:
    if (!(temp_v1_5 & 2)) {
        goto block_79;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_79:
    if (temp_v1_5 & 8) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_81:
    if (o->unkB98 != 7) {
        goto block_84;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_84;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_84:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_86;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_86:
    temp_v1_6 = o->ctrl.cur;
    if (!(temp_v1_6 & 1)) {
        goto block_89;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_89:
    if (!(temp_v1_6 & 2)) {
        goto block_92;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_92:
    if (temp_v1_6 & 4) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_94:
    if (o->unkB98 != 7) {
        goto block_97;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_97;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_97:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_99;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_99:
    temp_v1_7 = o->ctrl.cur;
    if (temp_v1_7 & 1) {
        goto block_102;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_102:
    if (!(temp_v1_7 & 8)) {
        goto block_105;
    }
    o->act[0] = 1;
    o->act[1] = 0x9C;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_105:
    if (!(temp_v1_7 & 4)) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9D;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_107:
    if (o->unkB98 != 7) {
        goto block_110;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_110;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_110:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_112;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_112:
    temp_v1_8 = o->ctrl.cur;
    if (temp_v1_8 & 1) {
        goto block_115;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_115:
    if (!(temp_v1_8 & 2)) {
        goto block_118;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_118:
    if (temp_v1_8 & 8) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_120:
    if (o->unkB98 != 7) {
        goto block_123;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_123;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_123:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_125;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_125:
    temp_v1_9 = o->ctrl.cur;
    if (temp_v1_9 & 1) {
        goto block_128;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_128:
    if (!(temp_v1_9 & 2)) {
        goto block_131;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_131:
    if (temp_v1_9 & 4) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_133:
    if (o->unkB98 != 7) {
        goto block_136;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_136;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_136:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_138;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_138:
    temp_v1_10 = o->ctrl.cur;
    if (temp_v1_10 & 2) {
        goto block_141;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_141:
    if (!(temp_v1_10 & 8)) {
        goto block_144;
    }
    o->act[0] = 1;
    o->act[1] = 0x9F;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_144:
    if (!(temp_v1_10 & 4)) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0xA0;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_146:
    if (o->unkB98 != 7) {
        goto block_149;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_149;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_149:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_151;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_151:
    temp_v1_11 = o->ctrl.cur;
    if (temp_v1_11 & 2) {
        goto block_154;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_154:
    if (!(temp_v1_11 & 1)) {
        goto block_157;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_157:
    if (temp_v1_11 & 8) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_159:
    if (o->unkB98 != 7) {
        goto block_162;
    }
    if (!(o->ctrl.pressed & 0x400)) {
        goto block_162;
    }
    o->act[0] = 2;
    o->act[1] = 0x25;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_162:
    if (!(o->ctrl.pressed & 0x10)) {
        goto block_164;
    }
    o->act[0] = 1;
    o->act[1] = 0xA2;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_164:
    temp_v1_12 = o->ctrl.cur;
    if (temp_v1_12 & 2) {
        goto block_167;
    }
    o->act[0] = 1;
    o->act[1] = 0x98;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_167:
    if (!(temp_v1_12 & 1)) {
        goto block_170;
    }
    o->act[0] = 1;
    o->act[1] = 0x9B;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_170:
    if (temp_v1_12 & 4) {
        goto block_182;
    }
    o->act[0] = 1;
    o->act[1] = 0x9E;
    o->act[2] = 2;
    o->act[3] = 0;
    func_00635920(o);
    return 1;
block_172:
    if (o->act[2] == 3) {
        goto block_175;
    }
    goto block_182;
block_175:
    if (func_0061DB40(o) == 0) {
        goto block_182;
    }
    return 1;
block_177:
    if (o->act[2] == 3) {
        goto block_180;
    }
    goto block_182;
block_180:
    o->unkAB8 = 1;
    if (func_0061D7A0(o, 0U) == 0) {
        goto block_182;
    }
    func_0064C620(o, 3U);
    return 1;
swNone_0xA3:;
swNone_0xA4:;
swNone_0xA5:;
swNone_0xA6:;
swNone_0xA7:;
swNone_0xA8:;
swNone_0xA9:;
swNone_0xAA:;
swNone_0xAB:;
swNone_0xAC:;
swNone_0xAD:;
block_182:
    return 0;
}
#endif
#endif

/* After 0xA3-0xAD (being supported): any button lets go (online by a message to the other). */
s32 func_005F6DB0(DrawObjFull *o);
#ifdef NON_MATCHING   /* jump table indexed with addi */
#ifndef VERSION_F2
s32 func_005F6DB0(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    if (p == NULL) {
        GO_ON_AT(o, 0xAD, 0xFF, 0);
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->act[1] == 0xAD) {
        return 0;
    }
    if (p->act[0] != 1) {
        GO_ON(o, 0xAD);
        return 1;
    }
    switch (p->act[1]) {
    case 0xA2:
    case 0xB5:
    case 0xDD:
        GO_ON(o, 0xAD);
        return 1;
    }
    switch (o->act[1]) {
    case 0xA3:
    case 0xA4:
    case 0xA5:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        if (o->ctrl.pressed & 0xE3F) {
            if (func_001AF510() == 1) {
                o->unkC64 = 2;
                o->unkC65 = 4;
                o->unkC66 = func_00635120(p);
                func_0064C620(o, 8);
                o->unkC64 = 0;
                GO_ON(o, 0xAD);
            } else {
                p->act[0] = 1;
                p->act[1] = 0xA2;
                p->act[3] = 0;
                p->act[2] = 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005C14C0(DrawObjFull *o, u16 id);
void func_0062EBF0(DrawObjFull *o, u8 what);

s32 func_005F6DB0(DrawObjFull *o) {
    DrawObjFull *temp_v0 = func_006350A0(o);

    if (temp_v0 == NULL) {
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0xFF;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if ((o->unkBA0 & 2) && (func_005C14C0(temp_v0, 0x1A2) != 0)) {
        func_0062EBF0(o, 3);
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    switch (temp_v0->act[0]) {
    case 1:
        if ((temp_v0->act[1] != 0xDD) && (temp_v0->act[1] != 0xB5) && (temp_v0->act[1] != 0xA2)) {
            switch (o->act[1]) {
            case 0xA3:
            case 0xA4:
            case 0xA5:
            case 0xA6:
            case 0xA7:
            case 0xA8:
            case 0xA9:
            case 0xAA:
            case 0xAB:
                if (o->ctrl.pressed & 0xE3F) {
                    if (func_001AF510() == 1) {
                        o->unkC64 = 2;
                        o->unkC65 = 4;
                        o->unkC66 = func_00635120(temp_v0);
                        func_0064C620(o, 8);
                        o->unkC64 = 0;
                        o->act[0] = 1;
                        o->act[1] = 0xAD;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        o->act[3] = 0;
                    } else {
                        temp_v0->act[0] = 1;
                        temp_v0->act[1] = 0xA2;
                        temp_v0->act[3] = 0;
                        temp_v0->act[2] = 0;
                    }
                    return 1;
                }
                return 0;
            default:

                return 0;
            }
        } else {
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = 0;
            return 1;
        }
        break;
    case 2:
        if (temp_v0->act[1] == 0x25) {
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = 1;
            return 1;
        }
    default:
        o->act[0] = 1;
        o->act[1] = 0xAD;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->act[3] = 0;
        return 1;
    }
}
#endif
#endif

/* At the end of 0xB7: half the time unkBB0 goes up by 15 (at most 100), else back to 0; a message
   for each. */
#ifndef VERSION_F2
s32 func_005F7BC0(DrawObjFull *o) {
    u8 won;

    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 3:
        won = !((func_001ADEF0(1) & 0xFFFF) & 1);
        if (won != 0) {
            o->unkBB0 += 15.0f;
            if (!(o->unkBB0 <= 100.0f)) {
                o->unkBB0 = 100.0f;
            }
        } else {
            o->unkBB0 = 0.0f;
        }
        if (won != 0) {
            func_00540080(0x16);
        } else {
            func_00540080(0x17);
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005F7BC0(DrawObjFull *o) {
    s32 temp_v1;

    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->act[2] != 3) {
        return 0;
    }
    temp_v1 = ((func_001ADEF0(1) & 0xFFFF & 1) == 0) & 0xFF;
    if (temp_v1 != 0) {
        o->unkBB0 += 10.0f;
        if (!(o->unkBB0 <= 100.0f)) {
            o->unkBB0 = 100.0f;
        }
    } else {
        o->unkBB0 = 0.0f;
    }
    if (temp_v1 != 0) {
        func_00540080(0x16);
    } else {
        func_00540080(0x17);
    }
    return 1;
}
#endif

/* After 0xB6. */
s32 func_005F7CA0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}

/* Action 0xA1: offering a shoulder. Steps 0 / 1 wait for an answer (unkC frames); 2 places the pair
   (the partner a quarter turn away, unkC34 where o has to stand), 3 brings both there, 4-6 lift, and
   0xFF goes on to 0x98. */
void func_005FB660(DrawObjFull *o);
#ifdef NON_MATCHING   /* order of the motion table's index */
void func_005FB660(DrawObjFull *o) {
    Vec3 d;
    DrawObjFull *p = func_006350A0(o);
    f32 n;
    s32 k;
    u16 pm;

    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    if ((o->act[2] >= 2) && (p == NULL)) {
        TAKE_STOP_IN(o, 0.0f);
        return;
    }
    if ((p != NULL) && (p->type == 1)) {
        if (o->kind == D_0048BF60.unk1D && (s8)p->unkFCD[2] != 1 && (s8)p->unkFCD[2] != 2) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
            GO_ON(o, 0);
            func_0064C620(o, 1);
            TAKE_STOP(o);
            return;
        }
        if (p->unk544 == 0) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
            TAKE_STOP(o);
            return;
        }
    }
    o->unk54A |= 0x4000;
    o->unkBA0 |= GAME(0x80000, 0x8000000);
    if (o->act[2] >= 3) {
        p->unkBA0 |= GAME(0x80000, 0x8000000);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC = FRAMES(300);
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
    case 1:
        func_0055C030(o, 1.0f);
        if (o->unkC != 0) {
            o->unkC--;
            return;
        }
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP(o);
        break;
    case 2:
        p->unkBA0 |= GAME(0x80000, 0x8000000);
        o->unk31[1] = FRAMES(120);
        if ((func_001AF540(o) == 1) && (p->type == 0)) {
            func_0034B7D0(5, (s32)p->unkB98, 0);
        }
        o->act[2]++;
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        o->unkC4C = func_00346C50(o->unk38, p->unk38);
        d = D_006DC508;
        func_00191590(&d.x, D_00239D30 * ((o->unkC4C - 0x4000) & 0xFFFF) / 65536.0f);
        o->unkC34[0] = p->unk38[0] + d.x;
        o->unkC34[1] = p->unk38[1] + d.y;
        o->unkC34[2] = p->unk38[2] + d.z;
        o->unkC34[1] = p->unk38[1];
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        p->unkC4E = p->unk92;
        p->unkC4C = o->unkC4C - 0x4000;
        if (p->unkB9B == 2) {
            p->act[3] = 2;
            o->unk12 = FRAMES(20);
        } else {
            p->act[3] = 3;
            o->unk12 = FRAMES(20);
        }
        func_0055C520(o);
        func_0055C520(p);
        k = (p->unkBA0 & 8) != 0;
        pm = D_006DC500[k];
        func_005A4880(o, 0.0f, 10.0f, &D_006DC2D0[D_006DC4F8[(u8)p->unkB99][k]]);
        func_005A4880(p, 0.0f, 10.0f, &D_006DC320[pm]);
        NO_STEP(o);
        NO_STEP(p);
        break;
    case 3:
        func_0055C030(o, 1.0f);
        func_0055C030(p, 1.0f);
        NO_STEP(o);
        NO_STEP(p);
        if (o->unk12 != 0) {
            if (p->act[3] == 2) {
                n = FRAMES(20);
            } else {
                n = FRAMES(20);
            }
            o->unk12--;
            func_00634420(o->unk38, o->unkC40, o->unkC34, n - o->unk12, n);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, n - o->unk12, n);
            func_00634580(&p->unk92, &p->unkC4E, &p->unkC4C, n - o->unk12, n);
            return;
        }
        o->act[2]++;
        o->unkC = FRAMES(60);
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        p->unk92 = p->unkC4C;
        break;
    case 4:
        o->act[2]++;
        o->unk38[1] = p->unk38[1];
        o->unk90 = p->unk90;
        o->unk94 = p->unk94;
        func_006012C0(o);
        break;
    case 5:
        func_0055C030(o, 1.0f);
        if (func_0055C030(p, 1.0f) > 0) {
            o->act[2]++;
        }
        NO_STEP(o);
        NO_STEP(p);
        func_006012C0(o);
        break;
    case 6:
        func_005A4880(o, 0.0f, 0.0f, D_006DC2D0);
        func_005A4880(p, 0.0f, 0.0f, D_006DC320);
        func_0055C4E0(o);
        func_0055C4E0(p);
        o->unk92 -= 0x4000;
        o->act[2] = 0xFF;
        func_006012C0(o);
        break;
    case 0xFF:
        GO_ON(o, 0x98);
        if (o->kind != D_0048BF60.unk1D) {
            func_005A4880(o, 0.0f, 0.0f, D_006DC2D0);
            func_0055C4E0(o);
            func_006012C0(o);
        }
        break;
    }
}
#endif

/* Actions 0x98-0xA0: walking with the partner on one's shoulder (0x98 standing, 0x99 / 0x9A turning,
   0x9B-0x9D forwards, 0x9E-0xA0 backwards; the odd ones out of three turn as well). Both play the
   same kind of motion, and the pair moves about the point between them (func_00601530). */
void func_005FBF80(DrawObjFull *o);
#ifdef NON_MATCHING   /* jump tables indexed with addi */
void func_005FBF80(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);
    f32 rate;
    u16 pm;
    u16 m;

    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (p == NULL) {
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP_IN(o, 0.0f);
        return;
    }
    if (p->type != 1) {
        if (p->act[0] != 1) {
            TAKE_STOP(o);
            return;
        }
        switch (p->act[1]) {
        case 0xAD:
            GO_ON(o, 0xA2);
            return;
        default:
            TAKE_STOP(o);
            return;
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
            break;
        }
    } else {
        if (o->kind == D_0048BF60.unk1D && (s8)p->unkFCD[2] != 1 && (s8)p->unkFCD[2] != 2) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
            GO_ON(o, 0);
            func_0064C620(o, 1);
            TAKE_STOP(o);
            return;
        }
        if (p->unk544 == 0) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
            TAKE_STOP(o);
            return;
        }
        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0:
            case 0xAD:
                p->act[1] = 0xA3;
                p->act[2] = 0;
                p->act[3] = 0;
                break;
            }
        }
    }
    o->unkBA0 |= GAME(0x80000, 0x8000000);
    p->unkBA0 |= GAME(0x80000, 0x8000000);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        p->unk54F = 0x3B;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->act[2]++;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x98:
            m = 0;
            pm = 0;
            break;
        case 0x99:
            m = 4;
            pm = m;
            break;
        case 0x9A:
            m = 5;
            pm = m;
            break;
        case 0x9B:
            m = 2;
            pm = m;
            break;
        case 0x9C:
            m = 2;
            pm = m;
            break;
        case 0x9D:
            m = 2;
            pm = m;
            break;
        case 0x9E:
            m = 3;
            pm = m;
            break;
        case 0x9F:
            m = 3;
            pm = m;
            break;
        case 0xA0:
            m = 3;
            pm = m;
            break;
        }
        func_0055C030(o, 0.0f);
        func_0055C030(p, 0.0f);
        func_0055C520(o);
        func_0055C520(p);
        func_005A4880(o, 0.0f, 10.0f, &D_006DC2D0[m]);
        func_005A4880(p, 0.0f, 10.0f, &D_006DC320[pm]);
        func_0055C4E0(o);
        func_0055C4E0(p);
        break;
    case 2:
        switch (o->act[1]) {
        case 0x98:
            rate = 1.0f;
            break;
        case 0x99:
            rate = 1.0f;
            break;
        case 0x9A:
            rate = 1.0f;
            break;
        case 0x9B:
            rate = D_00239DDC;
            break;
        case 0x9C:
            rate = D_00239DDC;
            break;
        case 0x9D:
            rate = D_00239DDC;
            break;
        case 0x9E:
            rate = 1.0f;
            break;
        case 0x9F:
            rate = 1.0f;
            break;
        case 0xA0:
            rate = 1.0f;
            break;
        }
        func_0055C030(p, rate);
        func_0055C030(o, rate);
        break;
    }
    switch (o->act[1]) {
    case 0x99:
    case 0x9A:
        NO_STEP(o);
        NO_STEP(p);
        break;
    }
    func_00601530(o);
    func_006012C0(o);
}
#endif

/* Actions 0xA2, 0xB5, 0xDD: letting go of the partner (0xDD to open the door they stand at). */
void func_005FC5B0(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    o->unk54A |= 0x4000;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        if ((p != NULL) && (p->type == 1)) {
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
        }
        if (o->act[1] == 0xDD) {
            switch (o->unkAB9) {
            case 0x1A:
            case 0x1F:
            case 0x20:
            case 0x29:
            case 0x2F:
            case 0x30:
                func_00683590(o, o->unkAD0);
                break;
            }
        }
    case 1:
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DC2D0[1]);
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        break;
    case 2:
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    case 0xFF:
    case 0x46:
        o->act[2] = 0x47;
        func_005A4880(o, 0.0f, 10.0f, &D_006DC2D0[1]);
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        if ((p != NULL) && (p->type == 1)) {
            p->unkBA0 &= ~GAME(0x80000, 0x8000000);
        }
        break;
    case 0x47:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 0x48:
        TAKE_STOP(o);
        break;
    }
}

/* Actions 0xA3-0xAC: being supported (0xAC while being lifted): someone who was down (unkBA0 bit 3)
   gets up in condition 2 with 10-19 health; then it is the other one who moves both. */
void func_005FC940(DrawObjFull *o);
#ifdef NON_MATCHING   /* jump table indexed with addi */
void func_005FC940(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    o->unk54A |= 0x1F;
    o->unk548 &= ~1;
    if (p == NULL) {
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP_IN(o, 0.0f);
        return;
    }
    if (o->act[1] != 0xAC || p->act[1] != 0xA1 || p->act[2] == 0xFF) {
        if (o->unkBA0 & 8) {
            o->unkBA0 &= ~GAME(0x18, 0x8);
            o->unkB9B = 2;
            o->unkB9C = 2;
            if (o->unk544 == 0) {
                func_0062E5B0(o, (func_001ADEF0(1) & 0xFFFF) % 10 + 10, 1);
                if (func_001AF540(o) == 1) {
                    D_0038968C[0]++;
                    if (p->type == 0) {
                        func_0034B7D0(0xE, p->unkB98, 0);
                    }
                }
            }
        }
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (p->act[1]) {
    case 0xA2:
        o->unk54A &= 0xFFFE;
        NO_STEP(o);
        GO_ON(o, 0xAD);
        break;
    default:
        if (o->act[1] != 0xAC) {
            GO_ON(o, 0xAD);
            return;
        }
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP_IN(o, 20.0f);
        break;
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0x3B;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->act[2]++;
            o->unk31[1] = FRAMES(120);
            NO_STEP(o);
            if ((func_001AF540(o) == 1) && (o->act[1] == 0xAC) && (p->type == 0)) {
                func_0034B7D0(6, (s32)p->unkB98, 0);
                return;
            }
            return;
        case 1:
            if (p->act[1] == 0xA1 && p->act[2] < 3) {
                break;
            }
            if (o->act[1] == 0xAC) {
                if (((s8)o->unk1E8[9] & 0x40) || (p->act[1] == 0xA1 && p->act[2] == 0xFF)
                    || p->act[1] != 0xA1) {
                    GO_ON(o, 0xA3);
                }
            }
            break;
        }
        break;
    }
}
#endif

/* Action 0xAD: let go of. */
void func_005FCD50(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    o->unk54A |= 0x1C;
    o->unk548 &= ~1;
    if (o->unkBA0 & 8) {
        o->unkBA0 &= ~GAME(0x18, 0x8);
        o->unkB9B = 2;
        o->unkB9C = 2;
        if (o->unk544 == 0) {
            func_0062E5B0(o, (func_001ADEF0(1) & 0xFFFF) % 10 + 10, 1);
            if (func_001AF540(o) == 1) {
                D_0038968C[0]++;
                if (p != NULL && p->type == 0) {
                    func_0034B7D0(0xE, p->unkB98, 0);
                }
            }
        }
    }
    if (func_00635970(o) != 0) {
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_006DC320[1]);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xB6: two motions one after the other, then standing. */
void func_005FE530(DrawObjFull *o) {
    o->unk54A |= 7;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x36;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC3B0);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
            return;
        }
        break;
    case 3:
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, &D_006DC3B0[1]);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xB7: one motion, a little slower, then standing (its outcome: func_005F7BC0). */
void func_005FE740(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x37;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DC3B0[2]);
        break;
    case 2:
        if (func_0055C030(o, D_00239DDC) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}

/* Someone tall with someone short: the spine (bone 0xD) bent a little more each frame of unkC. */
#ifdef NON_MATCHING   /* the frames' sign extension; cvt.w.s */
void func_006012C0(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);
    s16 rot[3];

    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;
    if (o->unkC != 0) {
        if (FRAMES(120) < o->unkC) {
            o->unkC = FRAMES(120);
        }
        o->unkC--;
    }
    if ((u8)o->unkB99 == 0 && (u8)p->unkB99 == 1) {
        rot[2] = ROT(360.0f - 15.0f / ((o->unkC != 0) ? o->unkC : 1));
        func_0055C450(o, 0xD, rot);
    } else if ((u8)o->unkB99 == 1 && (u8)p->unkB99 == 0) {
        if (p->type != 1 || p->unkBB4 != 0x1D) {
            rot[1] = ROT(31.0f / ((o->unkC != 0) ? o->unkC : 1));
            func_0055C450(o, 0xD, rot);
        }
    } else if (!(o->unkB4[1] < D_00239DE0) && p->unkB4[1] < D_00239DE0) {
        rot[2] = ROT(360.0f - 15.0f / ((o->unkC != 0) ? o->unkC : 1));
        func_0055C450(o, 0xD, rot);
    }
}
#endif

/* The pair turned about the point between them, by action, and both set on their side of it. */
#ifdef NON_MATCHING   /* the vectors' addresses kept in registers */
void func_00601530(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);
    f32 at[4];
    f32 v[4];
    f32 m[16];
    u16 k = (D_00306590.unkC == 0) ? 1 : 2;

    func_0018F7C0(m);
    func_00340310(0, o->unk92, 0, (Mat44 *)m);
    v[0] = D_00239DE4;
    v[1] = 0.0f;
    v[2] = D_00239DE8;
    func_00191410(v, m);
    at[0] = o->unk38[0] + v[0];
    at[1] = o->unk38[1] + v[1];
    at[2] = o->unk38[2] + v[2];
    if (o->unkBA0 & GAME(0x2000, 0x800000)) {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(k * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(k * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(k * 0x180);
            break;
        case 0x9D:
            o->unk92 += (s16)(k * 0x180);
            break;
        case 0x9F:
            o->unk92 -= (s16)(k * 0x120);
            break;
        case 0xA0:
            o->unk92 += (s16)(k * 0x120);
            break;
        }
    } else {
        switch (o->act[1]) {
        case 0x99:
            o->unk92 -= (s16)(k * 0xCC);
            break;
        case 0x9A:
            o->unk92 += (s16)(k * 0xCC);
            break;
        case 0x9C:
            o->unk92 -= (s16)(k * 0x80);
            break;
        case 0x9D:
            o->unk92 += (s16)(k * 0x80);
            break;
        case 0x9F:
            o->unk92 -= (s16)(k * 0x60);
            break;
        case 0xA0:
            o->unk92 += (s16)(k * 0x60);
            break;
        }
    }
    p->unk92 = o->unk92;
    func_0018F7C0(m);
    func_00340310(0, o->unk92, 0, (Mat44 *)m);
    v[0] = D_00239DEC;
    v[1] = 0.0f;
    v[2] = D_00239DF0;
    func_00191410(v, m);
    p->unk38[0] = at[0] + v[0];
    p->unk38[1] = at[1] + v[1];
    p->unk38[2] = at[2] + v[2];
    func_0018F7C0(m);
    func_00340310(0, o->unk92, 0, (Mat44 *)m);
    v[0] = D_00239DF4;
    v[1] = 0.0f;
    v[2] = D_00239DF8;
    func_00191410(v, m);
    o->unk38[0] = at[0] + v[0];
    o->unk38[1] = at[1] + v[1];
    o->unk38[2] = at[2] + v[2];
}
#endif

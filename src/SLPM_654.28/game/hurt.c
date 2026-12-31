#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "actions.h"
#include "thing.h"
#include "enemy.h"
#include "room.h"

/* GAME.BIN: a player or an NPC being hit (action 3, unk54F 0x90). */

/* How a blow moves one: by its strength. */
typedef struct {
    f32 v[5];           /* [1] speed, [2] fall, [3] slowing, [4] frames to get up */
} Shove;

void *memset(void *p, s32 c, u32 n);
void func_0018F7C0(f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_0018FCA0(f32 x, f32 y, f32 z, Mat44 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 a);
void func_00191750(f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
u32 func_001918C0(f32 rad);
f32 func_00191A70(f32 x);
f32 func_00191B50(f32 y, f32 x);
u16 func_001ADEF0(s32 n);
s32 func_001AF540(DrawObjFull *o);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7290(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind F2_ARG(s32 bone));
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00540260(Thing *t, u8 a);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
u16 func_0055D060(DrawObjFull *o, u16 m);
void func_005AC3D0(void *t, f32 *m, f32 *pos, s32 kind);
void func_005ADB20(DrawObjFull *o);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005AF390(u8 door);
void func_005AF890(void *t F2_ARG(s32 third));
void func_005B93A0(DrawObjFull *o);
void func_005B93D0(DrawObjFull *o, s32 b);
s8 func_005C5A90(DrawObjFull *o, u8 how);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s32 func_0062DA50(DrawObjFull *o, void *t, s32 a);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
s32 func_0062E0F0(DrawObjFull *obj);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
void func_0062EBF0(DrawObjFull *o, u8 what);
DrawObjFull *func_00631920(u8 a, u8 b);
void func_00634260(DrawObjFull *o, u8 a);
void func_00636AD0(DrawObjFull *o F2_ARG(s32 how));
s32 func_0063C1B0(DrawObjFull *o, u8 how);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_006801A0(DrawObjFull *o, f32 *pos);u16 func_005A6840(DrawObjFull *o, u8 how);
void func_006319F0(DrawObjFull *o);
void func_005961F0(DrawObjFull *o);
void func_00596850(DrawObjFull *o);
void func_00597310(DrawObjFull *o);
void func_005973C0(DrawObjFull *o);
void func_00597440(DrawObjFull *o);
void func_005976D0(DrawObjFull *o);
void func_00597990(DrawObjFull *o);
void func_00597C60(DrawObjFull *o);
void func_00597DD0(DrawObjFull *o);
void func_005984F0(DrawObjFull *o);
void func_00598730(DrawObjFull *o);
void func_005988E0(DrawObjFull *o);
void func_005988F0(DrawObjFull *o);
void func_00598B30(DrawObjFull *o);
void func_00598B40(DrawObjFull *o);
void func_00598E30(DrawObjFull *o);
void func_005990B0(DrawObjFull *o);
void func_005998D0(DrawObjFull *o);
void func_00599B10(DrawObjFull *o);

extern f32 D_00239CD0;
extern f32 D_00239CDC;
extern f32 D_00239CE4;
extern f32 D_00239D30;
extern f32 D_00239DD4;
extern f32 D_00239DD8;
extern MotRef D_0023A888[1];
extern MotRef D_006D5818[];
extern Shove D_006D6DB0[];
extern MotRef D_006D6E00[];
extern MotRef D_006D6E30[];
extern MotRef D_006D6E40[];
extern MotRef D_006D6E60[];
extern MotRef D_006D6E90[];
extern MotRef D_006D6EB0[];
extern MotRef D_006D6ED0[];
extern Vec3 D_006D6EF0;
extern Vec3 D_006D6F00;
extern Vec3 D_006D6F10;
extern MotRef D_006DC208[];
extern MotRef D_006DC210[];
extern u8 D_006E77F0[][4][2];
extern u16 D_006F1730[][4][4];
extern u16 D_006F1770[][4][4];

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* Action a, step b. */
#define NEW_ACT(o, a, b, c, d) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = d; \
    func_00635920(o)


/* The motion of a hit by how (1: from the front) and how hard: one at random of those for which
   there is room, but not the last one. */
u16 func_005A6840(DrawObjFull *o, u8 how);
#ifdef NON_MATCHING   /* registers */
u16 func_005A6840(DrawObjFull *o, u8 how) {
    u16 mots[4];
    u8 hard;
    u8 i;
    u8 n;
    u16 *want;
    u16 *mot;

    if (o->act[1] == 0x40) {
        hard = 3;
    } else {
        hard = o->unkF4[0x4C];
        if (o->unkF4[0x4F] & 1) {
            return 0x1049;
        }
    }
    memset(mots, 0, 8);
    n = 0;
    want = D_006F1730[how][hard];
    mot = D_006F1770[how][hard];
    for (i = 0; i < 4; i++) {
        if (want[i] != 0 && func_0055D060(o, want[i])) {
            if (o->unkC32 != mot[i]) {
                mots[n++] = mot[i];
            }
        }
    }
    if (n == 0) {
        return o->unkC32;
    }
    return mots[rnd() % n];
}
#endif

/* The wound of o's last hit: at a bone of the place hit (unk13E), towards the one who did it. */
#ifdef NON_MATCHING   /* registers */
void func_006319F0(DrawObjFull *o) {
    s32 r;
    Mat44 m;
    f32 pos[3];
    Vec3 dir;
    Vec3 d;
    f32 ofs[3];
    DrawObjFull *by;

    if (o->unkF4[0x4D] == 0xA) {
        func_005AF890(o F2_ARG(0));
        return;
    }
    r = rnd() & 3;
    m = *(&FIELD(o->model, Mat44 *, 0x820))[D_006E77F0[o->unkF4[0x4A]][r][0]];
    pos[0] = FIELD(&m, f32, 0x30);
    pos[1] = FIELD(&m, f32, 0x34);
    pos[2] = FIELD(&m, f32, 0x38);
    ofs[0] = 0.0f;
    ofs[1] = 0;
    ofs[2] = (s8)D_006E77F0[o->unkF4[0x4A]][r][1];
    if (o->unkF4[0x57] != 0xFF) {
        by = func_00631920(o->unkF4[0x56], o->unkF4[0x57]);
    } else {
        by = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
    }
    if (by == NULL) {
        return;
    }
    dir.x = by->unk38[0] - o->unk38[0];
    dir.y = by->unk38[1] - o->unk38[1];
    dir.z = by->unk38[2] - o->unk38[2];
    func_00191750((f32 *)&dir);
    func_0018F7C0((f32 *)&m);
    func_0018FCA0(dir.x, dir.y, dir.z, &m);
    func_001913A0((f32 *)&d, ofs, (f32 *)&m);
    pos[0] += d.x;
    pos[1] += d.y;
    pos[2] += d.z;
    if (by->type != 0) {
        if (o->unkF4[0x4D] != 0) {
            func_005AC3D0(o, (f32 *)&m, pos, o->unkF4[0x4D]);
            if (o->unkF4[0x4D] == 1) {
                func_005AEF10(o, pos);
            }
        }
    } else {
        switch (o->unkF4[0x4D]) {
        case 3:
        case 9:
            func_005AC3D0(NULL, (f32 *)&m, pos, 3);
            break;
        case 1:
            func_005AC3D0(NULL, (f32 *)&m, pos, 1);
            break;
        case 6:
            func_005AC3D0(o, (f32 *)&m, pos, 6);
            break;
        }
    }
}
#endif

/* Action 3: hit. act[1] is how (the hit's kind); the step flagged func_00635970 starts it over. */
#ifdef NON_MATCHING   /* each case its own call in the original */
#ifndef VERSION_F2
void func_005961F0(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->unkBA0 |= GAME(0x20000, 0x4000000);
    o->unkBA0 |= GAME(0x200, 0x400);
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        o->unkBA4 |= 0x200000;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
        }
    }
    if (o->act[1] == 0) {
        func_00596850(o);
    } else if (o->act[1] == 1) {
        func_00596850(o);
    } else if (o->act[1] == 2) {
        func_00596850(o);
    } else if (o->act[1] == 3) {
        func_00596850(o);
    } else if (o->act[1] == 4) {
        func_00596850(o);
    } else if (o->act[1] == 5) {
        func_00596850(o);
    } else if (o->act[1] == 6) {
        func_00596850(o);
    } else if (o->act[1] == 7) {
        func_00596850(o);
    } else if (o->act[1] == 8) {
        func_00596850(o);
    } else if (o->act[1] == 9) {
        func_00597310(o);
    } else if (o->act[1] == 0xA) {
        func_005973C0(o);
    } else if (o->act[1] == 0xB) {
        func_00596850(o);
    } else if (o->act[1] == 0xC) {
        func_00596850(o);
    } else if (o->act[1] == 0xD) {
        func_00596850(o);
    } else if (o->act[1] == 0xE) {
        func_00596850(o);
    } else if (o->act[1] == 0xF) {
        func_00596850(o);
    } else if (o->act[1] == 0x10) {
        func_00597440(o);
    } else if (o->act[1] == 0x11) {
        func_00597440(o);
    } else if (o->act[1] == 0x12) {
        func_005976D0(o);
    } else if (o->act[1] == 0x13) {
        func_00597990(o);
    } else if (o->act[1] == 0x14) {
        func_00597C60(o);
    } else if (o->act[1] == 0x15) {
        func_00597DD0(o);
    } else if (o->act[1] == 0x40) {
        func_00596850(o);
    } else if (o->act[1] == 0x41) {
        func_00598E30(o);
    } else if (o->act[1] == 0x42) {
        func_005990B0(o);
    } else if (o->act[1] == 0x43) {
        func_00598730(o);
    } else if (o->act[1] == 0x44) {
        func_005984F0(o);
    } else if (o->act[1] == 0x45) {
        func_005988F0(o);
    } else if (o->act[1] == 0x46) {
        func_00598B30(o);
    } else if (o->act[1] == 0x47) {
        func_00598B40(o);
    } else if (o->act[1] == 0x48) {
        func_005998D0(o);
    } else if (o->act[1] == 0x49) {
        func_00599B10(o);
    } else if (o->act[1] == 0x4A) {
        func_005988E0(o);
    } else {
        TAKE_STOP(o);
        }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0059E430(DrawObjFull *arg0);
void F2_func_0059F2C0(DrawObjFull *arg0);
void F2_func_005A00B0(void *);
void F2_func_005A0250(void *);
void F2_func_005A0720(void *);
void F2_func_005A0960(void *);
void F2_func_005A11B0(void *);
void F2_func_005A1530(void *);
void F2_func_005A19E0(void *);
void F2_func_005A1C60(void *);
void F2_func_005A1EA0(void *);
void F2_func_005A2130(void *);

void func_005961F0(DrawObjFull *o) {
    f32 var_f0;

    s32 var_a1;

    var_a1 = o->unkBA0;
    o->unkBA0 = var_a1 | 0x04000000;
    o->unkBD0 = 0;
    o->unkBA0 |= 0x400;
    o->unkBA0 |= 0x8000;
    o->unkBA0 &= 0xF7FFFFFF;
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        var_a1 = o->unkBA4;
        o->unkBA4 = var_a1 | 0x200000;
        o->unkF4[0x21] |= 1;
        o->unk548 &= ~1;
        o->unkB90 = 0.0f;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
            o->unkFA8 = 0;
        }
    }
    switch (o->act[1]) {
    default:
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
    case 0:
        func_00596850(o);
        break;
    case 1:
        func_00596850(o);
        break;
    case 2:
        func_00596850(o);
        break;
    case 3:
        func_00596850(o);
        break;
    case 4:
        func_00596850(o);
        break;
    case 5:
        func_00596850(o);
        break;
    case 6:
        func_00596850(o);
        break;
    case 7:
        func_00596850(o);
        break;
    case 8:
        func_00596850(o);
        break;
    case 9:
        func_00597310(o);
        break;
    case 0xA:
        F2_func_0059E430(o);
        break;
    case 0xB:
        func_00596850(o);
        break;
    case 0xC:
        func_00596850(o);
        break;
    case 0xD:
        func_00596850(o);
        break;
    case 0xE:
        func_00596850(o);
        break;
    case 0xF:
        func_00596850(o);
        break;
    case 0x10:
        func_00597440(o);
        break;
    case 0x11:
        func_00597440(o);
        break;
    case 0x12:
        func_005976D0(o);
        break;
    case 0x13:
        func_00596850(o);
        break;
    case 0x14:
        func_00597C60(o);
        break;
    case 0x15:
        func_00597DD0(o);
        break;
    case 0x16:
        F2_func_0059F2C0(o);
        break;
    case 0x40:
        func_00596850(o);
        break;
    case 0x41:
        func_00598E30(o);
        break;
    case 0x42:
        F2_func_005A0960(o);
        break;
    case 0x43:
        func_00598730(o);
        break;
    case 0x44:
        func_00596850(o);
        break;
    case 0x45:
        func_005988F0(o);
        break;
    case 0x46:
        func_00598B30(o);
        break;
    case 0x47:
        func_00598B40(o);
        break;
    case 0x48:
        F2_func_005A1530(o);
        break;
    case 0x49:
        func_00599B10(o);
        break;
    case 0x4A:
        func_005988E0(o);
        break;
    case 0x4B:
        F2_func_005A0720(o);
        break;
    case 0x4C:
        func_005998D0(o);
        break;
    case 0x4D:
        F2_func_005A00B0(o);
        break;
    case 0x4E:
        F2_func_005A0250(o);
        break;
    case 0x4F:
        func_005984F0(o);
        break;
    case 0x50:
        F2_func_005A19E0(o);
        break;
    case 0x51:
        F2_func_005A11B0(o);
        break;
    case 0x52:
        F2_func_005A1EA0(o);
        break;
    case 0x53:
        F2_func_005A2130(o);
        break;
    case 0x54:
        F2_func_005A1C60(o);
        break;
    case 0x55:
        func_00596850(o);
        break;
    }
    if (o->unkBA0 & 0x01000000) {
        var_f0 = 10.0f;
        if (!(o->unkC0[1] <= 10.0f)) {
            goto block_99;
        }
        var_f0 = -10.0f;
        if (o->unkC0[1] < -10.0f) {
block_99:
            o->unkC0[1] = var_f0;
        }
    }
}
#endif
#endif

/* The usual ones: a stagger on the spot, or (unk140 2) thrown over, forwards or backwards. */
#ifdef NON_MATCHING   /* registers, delay slots */
#ifndef VERSION_F2
void func_00596850(DrawObjFull *o) {
    Vec3 v;
    u8 sp4F;
    u8 sp4E;
    DrawObjFull *var_v0_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f2;
    s16 temp_s0;
    s32 temp_a0_4;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s0;
    s32 var_v0;
    s32 var_v1;
    u8 temp_s2;
    u8 temp_v1_2;
    Shove *temp_a0_3;
    Shove *temp_s0_2;

    Shove *temp_s0_3;

    v = D_006D6EF0;
    o->unk54A |= 8;
    if (o->unkF4[0x4C] != 0) {
        o->unk31[1] = 0xFF;
    }
    if (o->unkF4[0x4F] & 1) {
        o->unk31[1] = 0;
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        if (o->unkF4[0x4C] == 0) {
            o->unk31[1] = FRAMES(10);
        }
        if (o->unkF4[0x4F] & 1) {
            func_001B7250(o, (rnd() % 2) + 8);
        } else {
            func_001B7290(o);
            func_006319F0(o);
        }
        if (o->unkF4[0x54] != 9) {
            var_v0_2 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        } else {
            var_v0_2 = FIELD(o, DrawObjFull *, 0x11C);
        }
        if (var_v0_2 == NULL) {
            v = FIELD(o, Vec3, 0x12C);
            if (!(func_00191A70(v.y) < 1.0f)) {
                v = FIELD(o, Vec3, 0xA8);
            }
        } else {
            temp_v1_2 = o->unkF4[0x58];
            if (temp_v1_2 == 0) {
                v.x = o->unk38[0] - var_v0_2->unk38[0];
                v.y = o->unk38[1] - var_v0_2->unk38[1];
                v.z = o->unk38[2] - var_v0_2->unk38[2];
                func_00191750(&v.x);
            } else {
                func_00191590(&v.x, (D_00239D30 * (f32)((var_v0_2->unk92 + (temp_v1_2 << 8)) & 0xFFFF)) / 65536.0f);
            }
        }
        o->act[3] = (func_001917C0((f32 *) &o->unkA8, &v.x) < 0.0f) ? 0 : 1;
        if (o->act[3] != 0) {
            var_f12 = 60.0f;
        } else {
            var_f12 = -60.0f;
        }
        var_s0 = func_0062DAE0(o, 0x1FFFF, 0, var_f12) != 0;
        if (var_s0 != 0) {
            var_s0 = func_0055D060(o, 0x1FF) != 0;
        }
        if (v.x == 0.0f) {
            v.x = D_00239CE4;
        }
        o->unk92 = func_001918C0(func_00191B50(v.x, v.z));
        if (o->act[3] == 0) {
            o->unk92 += -0x8000;
        }
        if ((o->unk188 != 0) && (sp4E = 0, func_005E5B40(o->unk38, &sp4E, 0xFF), (sp4E == 3))) {
            if (o->act[3] != 0) {
                o->unk92 += -0x8000;
            }
            o->act[3] = 0;
            switch (o->unkF4[0x4C]) {
            case 0:
                func_005A4490(o, 0x1045, 0.0f, 10.0f);
                break;
            case 1:
            default:
            case 2:
                func_005A4490(o, 0x1046, 0.0f, 10.0f);
                break;
            }
        } else if (var_s0 != 0) {
            func_005A4490(o, (o->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
        } else {
            if (o->act[1] == 0x4A) {
                o->act[3] = rnd() & 1;
            }
            o->unkC32 = func_005A6840(o, o->act[3] != 0);
            temp_s0 = (s16)o->unkC32;
            if (o->act[1] != 0x40) {
                if (o->unkF4[0x4C] == 0) {
                    temp_s2 = o->unkB9B;
                    o->unkB9B = 0;
                    func_005A4490(o, 0x2051, 0.0f, 10.0f);
                    o->unkB9B = temp_s2;
                }
            }
            func_005A4490(o, temp_s0, 0.0f, 10.0f);
            if (o->unkF4[0x4C] == 2) {
                o->act[2] = 3;
                func_0055C4E0(o);
            }
        }
        break;
    case 1:
        func_0055C030(o, 1.0f);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2]++;
        }
        break;
    case 2:
        TAKE_STOP_IN(o, 20.0f);
        break;
    case 3:
        o->act[2]++;
        var_f1 = FIELD(o, f32, 0x1EC);
        temp_a0_3 = &D_006D6DB0[o->act[3]];
        if (var_f1 == 0.0f) {
            var_f1 = FIELD(o, f32, 0x1E8);
        }
        if (D_00306590.unkC != 0) {
            var_f1 /= 2.0f;
        }
        o->unkC0[0] = 0.0f;
        o->unkC0[2] = temp_a0_3->v[1] / var_f1;
        o->unkC0[1] = 0.0f;
        o->unkCC[2] = temp_a0_3->v[3] / (f32)FRAMES(2);
    case 4:
        o->unk54A |= 0xA;
        temp_s0_2 = &D_006D6DB0[o->act[3]];
        func_0055C030(o, 1.0f);
        if (!(o->unk1E4 < 4.0f)) {
            *(Vec3 *)o->unkD8 = *(Vec3 *)o->unkC0;
            if (o->act[3] != 0) {
                var_f2 = 1.0f;
            } else {
                var_f2 = -1.0f;
            }
            o->unkD8[2] *= var_f2;
            o->unkC0[1] -= temp_s0_2->v[2] / (f32)FRAMES(2);
            o->unkC0[2] -= o->unkCC[2];
            if (o->unkC0[2] < 0.0f) {
                o->unkC0[2] = 0.0f;
                o->unkCC[2] = 0.0f;
            }
        }
        if (((o->unk38[1] + o->unkC0[1]) < (func_005E5B40(o->unk38, &sp4F, 0xFF) - D_00239CD0)) && (o->unk54A &= 0xFFFD, !(o->unk1E4 < FIELD(o, f32, 0x1EC)))) {
            o->act[2]++;
        } else {
            temp_a0_4 = o->act[3] == 0;
            if (temp_a0_4 != 0) {
                var_f0 = 16.0f;
            } else {
                var_f0 = 14.0f;
            }
            if (o->unk1E4 <= var_f0) {
                if (temp_a0_4 != 0) {
                    var_f12_2 = -60.0f;
                } else {
                    var_f12_2 = 60.0f;
                }
                var_v1 = func_0062DAE0(o, 0x1FFFF, 0, var_f12_2) != 0;
                if (var_v1 != 0) {
                    var_v1 = func_0055D060(o, 0x1FF) != 0;
                }
                if (var_v1 != 0) {
                    o->act[2] = 1;
                    func_005A4490(o, (o->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
                }
            }
        }
        break;
    case 5:
        o->act[2]++;
        temp_s0_3 = &D_006D6DB0[o->act[3]];
        func_005A4490(o, (s16)((o->act[3] == 0) ? 0x1042 : 0x1040), 0.0f, 10.0f);
        if (D_00306590.unkC != 0) {
            var_f0_2 = temp_s0_3->v[4] / 2.0f;
        } else {
            var_f0_2 = temp_s0_3->v[4];
        }
        o->unkC = (s32)var_f0_2;
        o->unkCC[2] = o->unkC0[2] / (f32)o->unkC;
        o->unkC0[2] -= o->unkCC[2];
        if (o->act[3] != 0) {
            var_f1_2 = 1.0f;
        } else {
            var_f1_2 = -1.0f;
        }
        o->unkD8[2] = o->unkC0[2] * var_f1_2;
        o->unkC -= 1;
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1_3 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1_3 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1_3;
        func_005ADB20(o);
        break;
    case 6:
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        if (o->unkC != 0) {
            if (--o->unkC != 0) {
                var_f1_4 = o->unkCC[2];
            } else {
                var_f1_4 = o->unkC0[2];
            }
            o->unkC0[2] -= var_f1_4;
            if (o->act[3] != 0) {
                var_f1_5 = 1.0f;
            } else {
                var_f1_5 = -1.0f;
            }
            o->unkD8[2] = o->unkC0[2] * var_f1_5;
        }
        break;
    case 0xFF:
        func_00636AD0(o F2_ARG(0));
        break;
    }
    if (!(o->unkD8[2] <= 10.0f)) {
        o->unkD8[2] = 10.0f;
    }
    if (o->unkD8[2] < -10.0f) {
        o->unkD8[2] = -10.0f;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00395EA4;
extern u8 D_006D57D0[];
f32 func_003400C0(u16);
f32 func_00340100(u16);
f32 func_0067DAF0(u8 area);

void func_00596850(DrawObjFull *o) {
    u8 frame[0x60];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f2;
    f32 var_f2_2;
    s32 temp_s0;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_a0_6;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    s64 temp_a0_4;
    s64 temp_s0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a3;
    s32 temp_s2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    u8 *temp_a0_5;
    u8 *temp_s0_3;
    u8 *temp_s0_4;
    u8 *var_v0_2;

    FIELD((frame + 0x50), s64, 0) = (s64) FIELD(&D_006D6EF0, s64, 0);
    FIELD((frame + 0x50), f32, 8) = (f32) D_006D6EF0.z;
    o->unk54A |= 8;
    if (o->unkF4[0x4C] != 0) {
        o->unk31[1] = 0xFF;
    }
    if (o->unkF4[0x4F] & 1) {
        o->unk31[1] = 0;
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 0xC) {
            if (temp_a0 != 0xB) {
                if (temp_a0 != 0xA) {
                    if (temp_a0 != 6) {
                        if (temp_a0 != 5) {
                            if (temp_a0 != 4) {
                                if (temp_a0 != 3) {
                                    if (temp_a0 != 2) {
                                        if (temp_a0 != 1) {
                                            if (temp_a0 != 0) {

                                            } else {
                                                o->act[2] = temp_a0 + 1;
                                                o->unk54F = 0x90;
                                                o->unkD10[0] = 1;
                                                func_00635920(o);
                                                if (o->unkF4[0x4C] == 0) {
                                                    o->unk31[1] = (D_00306590.unkC == 0) ? 0xAU : 5U;
                                                }
                                                if (o->unkF4[0x4F] & 1) {
                                                    temp_v1 = func_001ADEF0(1) & 0xFFFF;
                                                    var_v0 = temp_v1 & 1;
                                                    if (temp_v1 < 0) {
                                                        var_a1 = var_v0 + 8;
                                                        if (var_v0 != 0) {
                                                            var_v0 -= 2;
                                                            goto block_25;
                                                        }
                                                    } else {
block_25:
                                                        var_a1 = var_v0 + 8;
                                                    }
                                                    func_001B7250(o, var_a1);
                                                } else {
                                                    func_001B7290(o);
                                                    func_006319F0(o);
                                                }
                                                temp_v1_2 = o->unkF4[0x49];
                                                if (temp_v1_2 == 0xC) {
                                                    var_s0 = 0;
                                                    o->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
                                                } else {
                                                    temp_a0_2 = o->unkF4[0x54];
                                                    if (temp_a0_2 != 9) {
                                                        var_v0_2 = (u8 *)func_00631920(temp_a0_2, o->unkF4[0x55]);
                                                    } else if (temp_v1_2 == 0x55) {
                                                        var_v0_2 = NULL;
                                                    } else {
                                                        temp_a0_3 = o->unkF4[0x56];
                                                        if ((temp_a0_3 != 1) && (temp_a0_3 != 0)) {
                                                            var_v0_2 = (u8 *)func_00631920(temp_a0_3, o->unkF4[0x57]);
                                                        } else {
                                                            var_v0_2 = (u8 *)func_00631920(temp_a0_3, o->unkF4[0x57]);
                                                        }
                                                    }
                                                    if ((var_v0_2 == NULL) || (FIELD(var_v0_2, s8, 0) == 0)) {
                                                        FIELD((frame + 0x50), f32, 0) = FIELD(o, f32, 0x12C);
                                                        FIELD((frame + 0x50), f32, 4) = (f32) FIELD(o, f32, 0x130);
                                                        FIELD((frame + 0x50), f32, 8) = (f32) FIELD(o, f32, 0x134);
                                                        if (!(func_00191A70(FIELD(frame, f32, 0x54)) < 1.0f) || (o->unkF4[0x49] == 0xC)) {
                                                            if (o->unkF4[0x4C] == 0) {
                                                                if (func_001ADEF0(1) != 0) {
                                                                    var_f1 = -1.0f;
                                                                } else {
                                                                    var_f1 = 1.0f;
                                                                }
                                                                FIELD(frame, f32, 0x50) = (*(f32 *)&o->unkA8) * var_f1;
                                                                if (func_001ADEF0(1) != 0) {
                                                                    var_f1_2 = -1.0f;
                                                                } else {
                                                                    var_f1_2 = 1.0f;
                                                                }
                                                                FIELD(frame, f32, 0x54) = (*(f32 *)&o->unkAC) * var_f1_2;
                                                                if (func_001ADEF0(1) != 0) {
                                                                    var_f1_3 = -1.0f;
                                                                } else {
                                                                    var_f1_3 = 1.0f;
                                                                }
                                                                FIELD(frame, f32, 0x58) = (*(f32 *)&o->unkB0) * var_f1_3;
                                                            } else {
                                                                FIELD(frame, f32, 0x50) = -1.0f * (*(f32 *)&o->unkA8);
                                                                FIELD(frame, f32, 0x54) = -1.0f * (*(f32 *)&o->unkAC);
                                                                FIELD(frame, f32, 0x58) = -1.0f * (*(f32 *)&o->unkB0);
                                                            }
                                                        } else {
                                                            FIELD(frame, f32, 0x50) *= -1.0f;
                                                            FIELD(frame, f32, 0x54) *= -1.0f;
                                                            FIELD(frame, f32, 0x58) *= -1.0f;
                                                        }
                                                    } else {
                                                        temp_v1_3 = o->unkF4[0x58];
                                                        if (temp_v1_3 == 0) {
                                                            FIELD(frame, f32, 0x50) = o->unk38[0] - FIELD(var_v0_2, f32, 0x38);
                                                            FIELD(frame, f32, 0x54) = o->unk38[1] - FIELD(var_v0_2, f32, 0x3C);
                                                            FIELD(frame, f32, 0x58) = o->unk38[2] - FIELD(var_v0_2, f32, 0x40);
                                                            func_00191750((f32 *)(frame + 0x50));
                                                        } else {
                                                            func_00191590((f32 *)(frame + 0x50), (D_00239D30 * (f32) ((FIELD(var_v0_2, s16, 0x92) + (((s16)(temp_v1_3)) << 8)) & 0xFFFF)) / 65536.0f);
                                                        }
                                                    }
                                                    var_v0_3 = 1;
                                                    if (!(func_001917C0((f32 *) &o->unkA8, (const f32 *)(frame + 0x50)) < 0.0f)) {
                                                        var_v0_3 = 0;
                                                    }
                                                    o->act[3] = var_v0_3 ^ 1;
                                                    if (FIELD(frame, f32, 0x50) == 0.0f) {
                                                        FIELD(frame, f32, 0x50) = D_00239CE4;
                                                    }
                                                    o->unk92 = func_001918C0(func_00191B50(FIELD(frame, f32, 0x50), FIELD(frame, f32, 0x58)));
                                                    if (o->act[3] == 0) {
                                                        o->unk92 -= 0x8000;
                                                    }
                                                    if (o->act[3] != 0) {
                                                        var_f12 = 60.0f;
                                                    } else {
                                                        var_f12 = -60.0f;
                                                    }
                                                    temp_v0 = func_0062DAE0(o, 0x1FFFF, 0, var_f12);
                                                    var_s0 = temp_v0 != 0;
                                                    if (var_s0 != 0) {
                                                        var_s0 = func_0055D060(o, 0x1FFU) != 0;
                                                    }
                                                    if ((temp_v0 & 0x9000) && (((u32) (temp_v0 & 0xFFFF0000) >> 0x10) & 0x800)) {
                                                        var_s0 = 2;
                                                    }
                                                }
                                                if (o->unk188 != 0) {
                                                    FIELD(frame, u8, 0x5E) = 0;
                                                    func_005E5B40(o->unk38, (frame + 0x5E), 0xFF);
                                                    if (FIELD(frame, u8, 0x5E) == 3) {
                                                        if (o->act[3] != 0) {
                                                            o->unk92 -= 0x8000;
                                                        }
                                                        o->act[3] = 0;
                                                        temp_v1_4 = o->unkF4[0x4C];
                                                        if (temp_v1_4 != 2) {
                                                            if (temp_v1_4 != 1) {
                                                                if (temp_v1_4 != 0) {
                                                                    goto block_87;
                                                                }
                                                                func_005A4490(o, 0x1045, 0.0f, 10.0f);
                                                            } else {
block_87:
                                                                goto block_88;
                                                            }
                                                        } else {
block_88:
                                                            func_005A4490(o, 0x1046, 0.0f, 10.0f);
                                                        }
                                                    } else {
                                                        goto block_90;
                                                    }
                                                } else {
block_90:
                                                    if (var_s0 != 2) {
                                                        if (var_s0 != 0) {
                                                            func_005A4490(o, (o->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
                                                        } else {
                                                            if (o->act[1] == 0x4A) {
                                                                o->act[3] = func_001ADEF0(1) & 0xFFFF & 1;
                                                            }
                                                            o->unkC32 = func_005A6840(o, o->act[3] != 0);
                                                            temp_s0 = (s16) o->unkC32;
                                                            if (o->act[1] != 0x40) {
                                                                if (o->unkF4[0x4C] == 0) {
                                                                    temp_s2 = o->unkB9B;
                                                                    o->unkB9B = 0;
                                                                    func_005A4490(o, 0x2051, 0.0f, 10.0f);
                                                                    o->unkB9B = temp_s2;
                                                                }
                                                            }
                                                            func_005A4490(o, temp_s0, 0.0f, 10.0f);
                                                            if (o->unkF4[0x4C] == 2) {
                                                                o->act[2] = 3;
                                                                func_0055C4E0((DrawObjFull *)o);
                                                            }
                                                        }
                                                    } else {
                                                        o->act[2] = 0xA;
                                                        o->unk54A |= 7;
                                                        FIELD(frame, f32, 0x40) = 0.0f;
                                                        FIELD(frame, s32, 0x44) = 0;
                                                        FIELD(frame, s32, 0x48) = 0;
                                                        temp_s0_2 = (s16)(func_00346C50((const f32 *)(frame + 0x40), o->unk534));
                                                        temp_a0_4 = temp_s0_2;
                                                        o->unk92 = o->unkDA0;
                                                        o->unk38[0] = o->unk528[0] + (50.0f * func_003400C0((s16) temp_a0_4));
                                                        o->unk38[2] = o->unk528[2] + (50.0f * func_00340100((s16) temp_s0_2));
                                                        o->act[3] = (o->unk92 - ((s16)(temp_s0_2))) >= 0x8000;
                                                        o->unk92 = (s16) temp_s0_2;
                                                        func_0064C620(o, 1U);
                                                    }
                                                }
                                            }
                                        } else {
                                            func_0055C030((DrawObjFull *)o, 1.0f);
                                            if ((s8) o->unk204[0xD] & 0x40) {
                                                o->act[2] += 1;
                                            }
                                        }
                                    } else {
                                        o->unk54F = 0;
                                        o->unk548 &= ~1;
                                        o->act[0] = 1;
                                        o->act[1] = 0;
                                        o->act[2] = 1;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                        func_005A4490(o, 0x2050, 0.0f, 20.0f);
                                        func_0055C4E0((DrawObjFull *)o);
                                    }
                                } else {
                                    o->act[2] = temp_a0 + 1;
                                    var_f1_4 = FIELD(o, f32, 0x1EC);
                                    temp_a0_5 = (u8 *)((u8 *)D_006D6DB0 + (o->act[3] * 0x14));
                                    if (var_f1_4 == 0.0f) {
                                        var_f1_4 = FIELD(o, f32, 0x1E8);
                                    }
                                    if (D_00306590.unkC != 0) {
                                        var_f1_4 /= 2.0f;
                                    }
                                    o->unkC0[0] = 0.0f;
                                    o->unkC0[2] = FIELD(temp_a0_5, f32, 4) / var_f1_4;
                                    o->unkC0[1] = 0.0f;
                                    o->unkCC[2] = FIELD(temp_a0_5, f32, 0xC) / (f32) ((D_00306590.unkC == 0) ? 2 : 1);
                                    goto block_112;
                                }
                            } else {
block_112:
                                o->unk54A |= 0xA;
                                temp_s0_3 = (u8 *)((u8 *)D_006D6DB0 + (o->act[3] * 0x14));
                                func_0055C030((DrawObjFull *)o, 1.0f);
                                if (!(o->unk1E4 < 4.0f)) {
                                    o->unkD8[0] = o->unkC0[0];
                                    o->unkD8[1] = o->unkC0[1];
                                    o->unkD8[2] = o->unkC0[2];
                                    if (o->act[3] != 0) {
                                        var_f2 = 1.0f;
                                    } else {
                                        var_f2 = -1.0f;
                                    }
                                    o->unkD8[2] *= var_f2;
                                    o->unkC0[1] -= FIELD(temp_s0_3, f32, 8) / (f32) ((D_00306590.unkC == 0) ? 2 : 1);
                                    temp_f1 = o->unkC0[2] - o->unkCC[2];
                                    o->unkC0[2] = temp_f1;
                                    if (temp_f1 < 0.0f) {
                                        o->unkC0[2] = 0.0f;
                                        o->unkCC[2] = 0.0f;
                                    }
                                }
                                var_f2_2 = func_005E5B40(o->unk38, (frame + 0x5F), 0xFF) - D_00239CD0;
                                if (o->unkBA0 & 0x01000000) {
                                    var_f2_2 = D_00395EA4 + func_0067DAF0(o->unkCB0);
                                }
                                if (((o->unk38[1] + o->unkC0[1]) < var_f2_2) && (o->unk54A &= 0xFFFD, !(o->unk1E4 < FIELD(o, f32, 0x1EC)))) {
                                    o->act[2] += 1;
                                } else {
                                    temp_a0_6 = o->act[3] == 0;
                                    if (temp_a0_6 != 0) {
                                        var_f0 = 16.0f;
                                    } else {
                                        var_f0 = 14.0f;
                                    }
                                    if (o->unk1E4 <= var_f0) {
                                        if (temp_a0_6 != 0) {
                                            var_f12_2 = -60.0f;
                                        } else {
                                            var_f12_2 = 60.0f;
                                        }
                                        temp_v0_2 = func_0062DAE0(o, 0x1FFFF, 0, var_f12_2);
                                        var_a0 = temp_v0_2 != 0;
                                        var_v1 = temp_v0_2 & 0x9000;
                                        if (var_a0 != 0) {
                                            var_a0 = func_0055D060(o, 0x1FFU) != 0;
                                            var_v1 = temp_v0_2 & 0x9000;
                                        }
                                        if (var_v1 != 0) {
                                            if (((u32) (temp_v0_2 & 0xFFFF0000) >> 0x10) & 0x800) {
                                                var_a0 = 2;
                                            }
                                        }
                                        if (var_a0 != 2) {
                                            if (var_a0 != 1) {
                                                if (var_a0 != 0) {

                                                }
                                            } else {
                                                o->act[2] = 1;
                                                func_005A4490(o, (o->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
                                            }
                                        } else {
                                            o->act[2] = 0xA;
                                            o->unk54A |= 7;
                                            func_0055C520((DrawObjFull *)o);
                                            func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)(D_006D57D0 + (((o->act[3] == 0) ? 0xB : 0xC) * 8))));
                                        }
                                    }
                                }
                            }
                        } else {
                            o->act[2] = temp_a0 + 1;
                            temp_a3 = o->act[3];
                            temp_s0_4 = (u8 *)((u8 *)D_006D6DB0 + (temp_a3 * 0x14));
                            func_005A4490(o, (s16) ((s16)(((temp_a3 == 0) ? 0x1042 : 0x1040))), 0.0f, 10.0f);
                            if (D_00306590.unkC != 0) {
                                var_f0_2 = FIELD(temp_s0_4, f32, 0x10) / 2.0f;
                            } else {
                                var_f0_2 = FIELD(temp_s0_4, f32, 0x10);
                            }
                            o->unkC = (s16) (s32) var_f0_2;
                            temp_f1_2 = o->unkC0[2] / (f32) o->unkC;
                            o->unkCC[2] = temp_f1_2;
                            o->unkC0[2] -= temp_f1_2;
                            if (o->act[3] != 0) {
                                var_f1_5 = 1.0f;
                            } else {
                                var_f1_5 = -1.0f;
                            }
                            o->unkD8[2] = o->unkC0[2] * var_f1_5;
                            o->unkC -= 1;
                            o->unk548 |= 1;
                            o->unkB90 = 0.0f;
                            if (D_00306590.unkC != 0) {
                                var_f1_6 = FIELD(o, f32, 0x1E8) / 2.0f;
                            } else {
                                var_f1_6 = FIELD(o, f32, 0x1E8);
                            }
                            o->unkB94 = 1.0f / var_f1_6;
                            func_005ADB20(o);
                        }
                    } else {
                        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
                            o->act[2] = 0xFF;
                        }
                        temp_v1_5 = o->unkC;
                        if (temp_v1_5 != 0) {
                            temp_v1_6 = temp_v1_5 - 1;
                            o->unkC = temp_v1_6;
                            if (((s16)(temp_v1_6)) != 0) {
                                var_f1_7 = o->unkCC[2];
                            } else {
                                var_f1_7 = o->unkC0[2];
                            }
                            o->unkC0[2] -= var_f1_7;
                            if (o->act[3] != 0) {
                                var_f1_8 = 1.0f;
                            } else {
                                var_f1_8 = -1.0f;
                            }
                            o->unkD8[2] = o->unkC0[2] * var_f1_8;
                        }
                    }
                } else {
                    o->act[2] = temp_a0 + 1;
                    o->unk54A |= 7;
                    func_0055C520((DrawObjFull *)o);
                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)((s16 *)(D_006D57D0 + (((o->act[3] != 0) ? 0xC : 0xB) * 8))));
                }
            } else {
                o->unk54A |= 7;
                if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                    o->act[2] += 1;
                }
            }
        } else {
            o->unk54A |= 7;
            o->act[0] = 1;
            o->act[1] = 0x81;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1U);
        }
    } else {
        func_00636AD0(o, 0);
    }
    if (!(o->unkD8[2] <= 10.0f)) {
        o->unkD8[2] = 10.0f;
    }
    if (o->unkD8[2] < -10.0f) {
        o->unkD8[2] = -10.0f;
    }
}
#endif
#endif

/* Killed outright: straight to action 4. */
void func_00597310(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkBA0 |= GAME(0x40000800, 0x210000);
        o->unk544 = 0;
        o->unkBA0 |= GAME(0x20, 0x40);
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        NEW_ACT(o, 4, 0, 0, 0);
        func_0064C620(o, 1);
        break;
    }
}

void func_005973C0(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    func_0062EBF0(o, 3);
    TAKE_STOP(o);
}

/* Sinks down slowly; done once the motion is far enough. */
#ifndef VERSION_F2
void func_00597440(DrawObjFull *o) {
    f32 var_f1;
    f32 var_f1_2;

    f32 var_f2;

    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    o->unkBA0 |= GAME(0x02000000, 0x8000);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1F;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, ((o->act[1] == 0x11) ? 0x103F : 0x1041), 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        if (D_00306590.unkC != 0) {
            var_f2 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f2 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = -1.0f * (1.0f / var_f2);
        func_0062E0F0(o);
        o->unkB9C = o->unkB9B;
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        switch (o->unkB9B) {
        case 2:
            if (o->act[1] == 0x11) {
                if ((u8)o->unkB99 != 0) {
                    var_f1 = 190.0f;
                } else {
                    var_f1 = 170.0f;
                }
                if (!(o->unk1E4 < var_f1)) {
                    o->act[2] = 0xFF;
                }
            } else {
                if ((u8)o->unkB99 != 0) {
                    var_f1_2 = 190.0f;
                } else {
                    var_f1_2 = 170.0f;
                }
                if (!(o->unk1E4 < var_f1_2)) {
                    o->act[2] = 0xFF;
                }
            }
            break;
        }
        break;
    default:
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP_IN(o, 20.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00597440(DrawObjFull *o) {
    f32 var_f13;
    f32 var_f1;
    f32 var_f1_2;

    f32 var_f2;

    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    o->unkBA0 |= 0x8000;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1F;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->act[3] != 0) {
            var_f13 = 0.0f;
        } else {
            var_f13 = 10.0f;
        }
        func_005A4490(o, ((o->act[1] == 0x11) ? 0x103F : 0x1041), 0.0f, var_f13);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        if (D_00306590.unkC != 0) {
            var_f2 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f2 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = -1.0f * (1.0f / var_f2);
        func_0062E0F0(o);
        o->unkB9C = o->unkB9B;
        break;
    case 2:
        if (func_0055C030((DrawObjFull *)o, o->unkBA8) != 0) {
            o->act[2] = 0xFF;
        }
        if (o->unkB9B != 2) {
            return;
        }
        if (o->act[1] == 0x11) {
            if ((u8)o->unkB99 != 0) {
                var_f1 = 190.0f;
            } else {
                var_f1 = 170.0f;
            }
            if (!(o->unk1E4 < var_f1)) {
                o->act[2] = 0xFF;
                return;
            }
        } else {
            if ((u8)o->unkB99 != 0) {
                var_f1_2 = 190.0f;
            } else {
                var_f1_2 = 170.0f;
            }
            if (!(o->unk1E4 < var_f1_2)) {
                o->act[2] = 0xFF;
            }
        }
        break;
    default:
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 20.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif

/* Falls to a lower floor and lands. */
#ifdef NON_MATCHING   /* registers, delay slots */
#ifndef VERSION_F2
void func_005976D0(DrawObjFull *o) {
    u8 sp3F;
    f32 temp_f21 = -8.0f / (f32)FRAMES(2);
    f32 temp_f20 = 3.0f / (f32)FRAMES(2);

    f32 temp_f3;

    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_0023A888);
        func_0055C4E0(o);
        o->unkC0[1] = temp_f21;
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < 32.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        func_0055C030(o, o->unkBA8);
        temp_f3 = 40.0f + (func_005E5B40(o->unk38, &sp3F, 0xFF) - D_00239CD0);
        o->unk38[1] += (o->unkC0[1] -= temp_f20);
        if ((o->unk38[1] + o->unkC0[1]) < temp_f3) {
            o->act[2]++;
            o->unk38[1] = temp_f3;
        }
        break;
    case 4:
        o->act[2]++;
        func_005A4490(o, 0x1042, 2.0f, 0.0f);
        func_005ADB20(o);
        o->unk54A &= 0xFFFD;
        break;
    case 5:
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        o->unk54A &= 0xFFFD;
        break;
    case 6:
    case 0xFF:
        func_00636AD0(o F2_ARG(0));
        o->unk54A &= 0xFFFD;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0055C4B0(Thing *t);

void func_005976D0(DrawObjFull *o) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f3;
    s32 var_v1;
    s32 temp_a0;

    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    temp_f21 = -8.0f / (f32) ((D_00306590.unkC == 0) ? 2 : 1);
    temp_f20 = 3.0f / (f32) ((D_00306590.unkC == 0) ? 2 : 1);
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if ((temp_a0 != 0xFF) && (temp_a0 != 6)) {
        if (temp_a0 != 5) {
            if (temp_a0 != 4) {
                if (temp_a0 != 3) {
                    if (temp_a0 != 2) {
                        if (temp_a0 != 1) {
                            if (temp_a0 != 0) {
                                return;
                            }
                            o->unk54F = 0x1A;
                            o->unkD10[0] = 1;
                            func_00635920(o);
                            o->unkBA8 = 1.0f;
                            o->act[2] += 1;
                            o->unk4E4[0] = 0.0f;
                            o->unk4E4[1] = 0.0f;
                            o->unk4E4[2] = 0.0f;
                            goto block_12;
                        }
block_12:
                        o->act[2] += 1;
                        func_0055C520((DrawObjFull *)o);
                        func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_0023A888);
                        func_0055C4B0((Thing *) o);
                        o->unkC0[1] = temp_f21;
                        return;
                    }
                    if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
                        o->act[2] += 1;
                    }
                    if (!(o->unk1E4 < 32.0f)) {
                        o->act[2] += 1;
                    }
                } else {
                    func_0055C030((DrawObjFull *)o, o->unkBA8);
                    temp_f2 = o->unkC0[1] - temp_f20;
                    temp_f3 = 40.0f + (func_005E5B40(o->unk38, (frame + 0x3F), 0xFF) - D_00239CD0);
                    o->unkC0[1] = temp_f2;
                    temp_f0 = o->unk38[1] + temp_f2;
                    o->unk38[1] = temp_f0;
                    if ((temp_f0 + o->unkC0[1]) < temp_f3) {
                        o->act[2] += 1;
                        o->unk38[1] = temp_f3;
                    }
                }
            } else {
                o->act[2] = temp_a0 + 1;
                func_005A4490(o, 0x1042, 2.0f, 0.0f);
                func_005ADB20(o);
                var_v1 = o->unk54A & 0xFFFD;
                goto block_24;
            }
        } else {
            if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
                o->act[2] = 0xFF;
            }
            var_v1 = o->unk54A & 0xFFFD;
            goto block_24;
        }
    } else {
        func_00636AD0(o, 0);
        var_v1 = o->unk54A & 0xFFFD;
block_24:
        o->unk54A = var_v1;
    }
}
#endif
#endif

/* Against a door that is being broken: walks to its place, and when the door gives is thrown
   back by it (action 3 again). */
#ifdef NON_MATCHING   /* registers, delay slots */
void func_00597990(DrawObjFull *o) {
    s16 temp_s1;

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
            o->act[2] = 1;
            o->unk54F = 0xA;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4490(o, 0x202D, 0.0f, -10.0f);
        NO_STEP(o);
        break;
    case 2:
        if (func_00543460(o, 0, 0.0f, o->unkBA8)) {
            func_00540260((Thing *) o, (u8)o->unkABB);
        }
        if (func_00543460(o, 0, 10.0f, o->unkBA8)) {
            func_005AF390((u8)o->unkABB);
            func_006801A0(o, (f32 *)((u8 *)&D_00470090 + (u8)o->unkABB * 0x40 + 0xB50));
            FIELD(o, s32, 0x11C) = 0;
            o->unkF4[0x54] = 0xFF;
            o->unkF4[0x55] = 0xFF;
            o->unkF4[0x56] = 0xFF;
            o->unkF4[0x57] = 0xFF;
            FIELD(o, s32, 0x138) = (s32)(D_00239DD4 * (f32)o->unk546);
            o->unkF4[0x49] = 0;
            o->unkF4[0x4C] = 2;
            o->unkF4[0x4A] = 0xB;
            FIELD(o, s32, 0x12C) = 0;
            FIELD(o, s32, 0x130) = 0;
            FIELD(o, s32, 0x134) = 0x3F800000;
            func_00191590((f32 *) &o->unkF4[0x38], (D_00239D30 * (f32)((o->unk92 + 0x8000) & 0xFFFF)) / 65536.0f);
            temp_s1 = o->unk544;
            func_00634260(o, 3);
            if (func_0062E5B0(o, (u16)FIELD(o, s32, 0x138), 0) != 0) {
                o->unk544 = 0;
                if (temp_s1 >= 2) {
                    o->unk544 = 1;
                }
            }
            o->act[0] = 3;
            o->act[1] = o->unkF4[0x49];
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        func_0055C030(o, o->unkBA8);
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_00597C60(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_001B7290(o);
    case 1:
        o->act[2]++;
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5818);
        func_0055C4E0(o);
        break;
    case 3:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        GO_ON(o, 0x81);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00597C60(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x2000;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_001B7290(o);
    case 1:
        o->act[2]++;
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
    case 2:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006D5818);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 3:
        if ((s8)func_0055C030((DrawObjFull *)o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        break;
    }
}
#endif

/* Thrown by something on the ground: flies off, or rolls down. */
#ifdef NON_MATCHING   /* registers, delay slots */
void func_00597DD0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    u8 sp3F;
    u32 temp_v1_2;
    u32 temp_v1_4;

    u8 var_v0;

    sp3F = 0;
    o->unk54A |= 0x1E;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        NO_STEP(o);
        if (o->unk188 != 0) {
            v2 = D_006D6F00;
            func_00191590(&v2.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
            v2.x += o->unk38[0];
            v2.y += o->unk38[1];
            v2.z += o->unk38[2];
            func_005E5B40(&v2.x, &sp3F, 0x81);
            var_v0 = 0xA;
            o->act[3] = sp3F != 0x81;
        } else {
            FIELD(&v.x, f32, 0) = o->unk38[0];
            FIELD(&v.x, f32, 4) = (f32)o->unk38[1];
            FIELD(&v.x, f32, 8) = (f32)o->unk38[2];
            v.y -= 200.0f;
            func_005E5B40(&v.x, &sp3F, 0xFF);
            var_v0 = 0x1E;
            if (sp3F != 0xFF) {
                var_v0 = 0x14;
            }
        }
        o->act[2] = var_v0;
        func_001B7290(o);
        func_005B93A0(o);
        func_0055C520(o);
        switch (o->act[2]) {
        case 0xA:
            func_005A4880(o, 0.0f, 0.0f, D_006DC208);
            break;
        case 0x14:
            func_005A4880(o, 0.0f, 0.0f, D_006DC210);
            break;
        case 0x1E:
            func_005A4880(o, 0.0f, 0.0f, D_006DC208);
            func_001B7250(o, 5);
            break;
        }
        func_0055C4E0(o);
        break;
    case 0xA:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        if (o->act[3] != 0) {
            o->unk4E4[0] = 0.0f;
            break;
        }
        break;
    case 0xB:
        o->act[2]++;
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = -18.0f / (f32)FRAMES(2);
        o->unk4E4[2] = 0.0f;
        break;
    case 0xC:
        o->unk4E4[1] += -5.0f / (f32)FRAMES(2);
        if ((o->unk38[1] + o->unk4E4[1]) <= o->unk184) {
            NO_STEP(o);
            o->unk38[1] = o->unk184;
            o->act[2]++;
            func_001B7410(o, 2 F2_ARG(0));
        }
        break;
    case 0xD:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1019, 0.0f, 20.0f);
        func_0055C4E0(o);
        func_005B93D0(o, 1);
        break;
    case 0xE:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 0xF:
        GO_ON(o, 0x4A);
        func_0064C620(o, 1);
        break;
    case 0x14:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 0x15:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1042, 2.0f, 0.0f);
        func_005ADB20(o);
        o->unk54A &= 0xFFFD;
        break;
    case 0x16:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        o->unk54A &= 0xFFFD;
        break;
    case 0x17:
        func_00636AD0(o F2_ARG(0));
        o->unk54A &= 0xFFFD;
        break;
    case 0x1E:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
            o->unkC = FRAMES(120);
            o->unkCC[0] = 0.0f;
            o->unkCC[1] = -8.0f / (f32)FRAMES(2);
            o->unkCC[2] = 0.0f;
            temp_v1_2 = o->model->unk828;
            FIELD(temp_v1_2, f32, 0x70) += o->unkCC[0];
            FIELD(temp_v1_2, f32, 0x74) += o->unkCC[1];
            FIELD(temp_v1_2, f32, 0x78) += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)FRAMES(2);
        }
        break;
    case 0x1F:
        o->unkC--;
        if (o->unkC != 0) {
            temp_v1_4 = o->model->unk828;
            FIELD(temp_v1_4, f32, 0x70) += o->unkCC[0];
            FIELD(temp_v1_4, f32, 0x74) += o->unkCC[1];
            FIELD(temp_v1_4, f32, 0x78) += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)FRAMES(2);
            return;
        }
        NO_STEP(o);
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unk544 = 0;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        NEW_ACT(o, 4, 5, 0, 0);
        o->unkBA0 |= GAME(0x1000, 0x400000);
        func_0064C620(o, 1);
        break;
    }
}
#endif

/* Struck by the one in unk14A / unk14B, from the front or behind. */
void func_005984F0(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s16 temp_s1;

    s16 var_v0;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x56], o->unkF4[0x57]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        temp_s1 = func_00346C50(o->unk38, temp_v0->unk38);
        if (func_00191A70((f32)(s16)(temp_s1 - o->unk92)) < 16384.0f) {
            var_v0 = (((u8)o->unkB99 * 3) + 1);
            o->unk92 = (s16)temp_s1;
        } else {
            var_v0 = (((u8)o->unkB99 * 3) + 2);
            o->unk92 = temp_s1 + 0x8000;
        }
        func_005A4880(o, 0.0f, 20.0f, &D_006D6E00[var_v0]);
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        TAKE_STOP(o);
        break;
    }
}

#ifndef VERSION_F2
void func_00598730(DrawObjFull *o) {
    DrawObjFull *temp_v0;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        o->unk92 = (s16)func_00346C50(o->unk38, temp_v0->unk38) + 0x8000;
        func_005A4880(o, 0.0f, 20.0f, &D_006D6E30[(u8)o->unkB99 * 1]);
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        GO_ON(o, 0x4A);
        func_0055C520(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00718ED0[];

void func_00598730(DrawObjFull *o) {
    u8 frame[0x30];

    FIELD(frame, u8, 0x2F) = 0;
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        if (func_00631920(o->unkF4[0x54], o->unkF4[0x55]) == NULL) {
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
        func_005E5B40(o->unk38, (frame + 0x2F), 2);
        if (o->unk188 != 0) {
            if (FIELD(frame, u8, 0x2F) == 2) {
                o->unkF4[0x4C] = 2;
                o->act[0] = 3;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            func_005A4880(o, 0.0f, 20.0f, (MotRef *)((s16 *)(F2_D_00718ED0 + ((u8)o->unkB99 * 8))));
            func_001B7290(o);
            func_006319F0(o);
            return;
        }
        o->unkF4[0x4C] = 2;
        o->act[0] = 3;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    case 1:
        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_005E5B40(o->unk38, (frame + 0x2F), 3);
        if (FIELD(frame, u8, 0x2F) == 3) {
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

void func_005988E0(DrawObjFull *o) {
    func_00596850(o);
}

void func_005988F0(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s16 temp_s1;

    s16 var_v0;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        temp_s1 = func_00346C50(o->unk38, temp_v0->unk38);
        if (func_00191A70((f32)(s16)(temp_s1 - o->unk92)) < 16384.0f) {
            var_v0 = ((u8)o->unkB99 * 2);
            o->unk92 = (s16)temp_s1;
        } else {
            var_v0 = (((u8)o->unkB99 * 2) + 1);
            o->unk92 = temp_s1 + 0x8000;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006D6E40[var_v0]);
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unk544 = 0;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        NEW_ACT(o, 4, 4, 0, 0);
        func_0064C620(o, 1);
        NO_STEP(o);
        break;
    }
}

void func_00598B30(DrawObjFull *o) {
    func_00596850(o);
}

/* Struck down by it, and up again. */
void func_00598B40(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    f32 var_f1;

    s16 var_v0;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        func_0055C520(o);
        if (func_0062DA50(o, temp_v0, 0) != 0) {
            func_005A4880(o, 0.0f, 20.0f, &D_006D6E60[(u8)o->unkB99 * 3]);
            o->unk92 = temp_v0->unk92;
        } else {
            func_005A4880(o, 0.0f, 20.0f, &D_006D6E60[(((u8)o->unkB99 * 3) + 1)]);
            o->unk92 = temp_v0->unk92 + 0x8000;
        }
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -30.0f, &D_006D6E60[(((u8)o->unkB99 * 3) + 2)]);
        break;
    case 3:
        if ((s8)o->unk1E8[9] & 0x10) {
            NO_STEP(o);
            if (D_00306590.unkC != 0) {
                var_f1 = 15.0f;
            } else {
                var_f1 = 30.0f;
            }
            o->unkD8[1] = -52.0f / var_f1;
        }
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        GO_ON(o, 0x4A);
        break;
    }
}

#ifdef NON_MATCHING   /* registers, delay slots */
void func_00598E30(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s16 temp_s0;
    s16 temp_s1;
    s16 var_s0;

    s16 var_v0;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        temp_s0 = ((o->unkF4[0x58] & 0x80) != 0) ^ 1;
        temp_s1 = func_00346C50(o->unk38, temp_v0->unk38);
        if (func_00191A70((f32)(s16)(temp_s1 - o->unk92)) < 16384.0f) {
            var_s0 = (temp_s0 != 0) ^ 1;
            var_v0 = ((var_s0 & 1) + ((u8)o->unkB99 * 2));
            o->unk92 = (s16)temp_s1;
        } else {
            var_s0 = temp_s0 != 0;
            var_v0 = (var_s0 + ((u8)o->unkB99 * 2));
            o->unk92 = temp_s1 + 0x8000;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006D6E90[var_v0]);
        func_001B7290(o);
        func_006319F0(o);
        o->act[3] = (u8)var_s0;
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)o->model->unk824 + 0x40));
        } else {
            o->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)o->model->unk824 + 0x40));
        }
        func_00636AD0(o F2_ARG(0));
        break;
    }
}
#endif

/* Thrown over, always; as func_00596850 but by what flies past. */
#ifdef NON_MATCHING   /* registers, delay slots */
void func_005990B0(DrawObjFull *o) {
    Vec3 v;
    u8 sp4F;
    DrawObjFull *var_v0;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f3;
    f32 var_f3_2;
    s32 temp_a0_3;
    s32 var_s0;
    s32 var_v1_2;
    Shove *temp_a0_2;
    Shove *temp_s0;

    Shove *temp_s0_2;

    v = D_006D6F10;
    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkF4[0x4C] = 2;
        func_001B7290(o);
        func_006319F0(o);
        if (o->unkF4[0x54] != 9) {
            var_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        } else {
            var_v0 = FIELD(o, DrawObjFull *, 0x11C);
        }
        if (var_v0 == NULL) {
            v = FIELD(o, Vec3, 0x12C);
            if (!(func_00191A70(v.y) < 1.0f)) {
                v = FIELD(o, Vec3, 0xA8);
            }
        } else {
            func_00191590(&v.x, (D_00239D30 * (f32)((var_v0->unk92 + ((s16)o->unkF4[0x58] << 8)) & 0xFFFF)) / 65536.0f);
        }
        temp_f0 = func_001917C0((f32 *) &o->unkA8, &v.x);
        if (temp_f0 < 0.0f) {
            var_f12 = -60.0f;
        } else {
            var_f12 = 60.0f;
        }
        var_s0 = func_0062DAE0(o, 0x1FFFF, 0, var_f12) != 0;
        if (var_s0 != 0) {
            var_s0 = func_0055D060(o, 0x1FF) != 0;
        }
        if (v.x == 0.0f) {
            v.x = D_00239CE4;
        }
        o->unk92 = func_001918C0(func_00191B50(v.x, v.z));
        if (temp_f0 < 0.0f) {
            o->unk92 += -0x8000;
        }
        if (var_s0 != 0) {
            func_005A4490(o, ((temp_f0 < 0.0f) ? 0x1021 : 0x1022), 0.0f, 10.0f);
            return;
        }
        o->unkC32 = func_005A6840(o, ((temp_f0 < 0.0f) ? 0 : 1));
        func_005A4490(o, (s16)o->unkC32, 0.0f, 10.0f);
        func_0055C4E0(o);
        o->act[3] = (temp_f0 < 0.0f) ? 0 : 1;
        break;
    case 1:
        o->act[2]++;
        var_f3 = FIELD(o, f32, 0x1EC);
        temp_a0_2 = &D_006D6DB0[(o->act[3] + 2)];
        if (var_f3 == 0.0f) {
            var_f3 = FIELD(o, f32, 0x1E8);
        }
        var_f3_2 = var_f3 - temp_a0_2->v[0];
        if (D_00306590.unkC != 0) {
            var_f3_2 /= 2.0f;
        }
        o->unkC0[0] = 0.0f;
        o->unkC0[2] = temp_a0_2->v[1] / var_f3_2;
        o->unkC0[1] = (var_f3_2 / 2.0f) * temp_a0_2->v[2];
        o->unkCC[2] = temp_a0_2->v[3] / (f32)FRAMES(2);
    case 2:
        o->unk54A |= 0xA;
        temp_s0 = &D_006D6DB0[(o->act[3] + 2)];
        func_0055C030(o, 1.0f);
        if (!(o->unk1E4 < 4.0f)) {
            *(Vec3 *)o->unkD8 = *(Vec3 *)o->unkC0;
            if (o->act[3] != 0) {
                var_f2 = 1.0f;
            } else {
                var_f2 = -1.0f;
            }
            o->unkD8[2] *= var_f2;
            o->unkC0[1] -= temp_s0->v[2] / (f32)FRAMES(2);
            o->unkC0[2] -= o->unkCC[2];
            if (o->unkC0[2] < 0.0f) {
                o->unkC0[2] = 0.0f;
                o->unkCC[2] = 0.0f;
            }
        }
        if ((o->unk38[1] + o->unkC0[1]) < (func_005E5B40(o->unk38, &sp4F, 0xFF) - D_00239CD0)) {
            o->unk54A &= 0xFFFD;
            if (!(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
                o->act[2]++;
                return;
            }
        }
        temp_a0_3 = o->act[3] == 0;
        if (temp_a0_3 != 0) {
            var_f0 = 16.0f;
        } else {
            var_f0 = 14.0f;
        }
        if (o->unk1E4 <= var_f0) {
            if (temp_a0_3 != 0) {
                var_f12_2 = -60.0f;
            } else {
                var_f12_2 = 60.0f;
            }
            var_v1_2 = func_0062DAE0(o, 0x1FFFF, 0, var_f12_2) != 0;
            if (var_v1_2 != 0) {
                var_v1_2 = func_0055D060(o, 0x1FF) != 0;
            }
            if (var_v1_2 != 0) {
                o->act[2] = 1;
                func_005A4490(o, (o->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
                return;
            }
        }
        break;
    case 3:
        o->act[2]++;
        temp_s0_2 = &D_006D6DB0[(o->act[3] + 2)];
        func_005A4490(o, (s16)((o->act[3] == 0) ? 0x1042 : 0x1040), 0.0f, 10.0f);
        if (D_00306590.unkC != 0) {
            var_f0_2 = temp_s0_2->v[4] / 2.0f;
        } else {
            var_f0_2 = temp_s0_2->v[4];
        }
        o->unkC = (s32)var_f0_2;
        o->unkCC[2] = o->unkC0[2] / (f32)o->unkC;
        o->unkC0[2] -= o->unkCC[2];
        if (o->act[3] != 0) {
            var_f1 = 1.0f;
        } else {
            var_f1 = -1.0f;
        }
        o->unkD8[2] = o->unkC0[2] * var_f1;
        o->unkC -= 1;
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1_2 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1_2 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1_2;
        func_005ADB20(o);
        break;
    case 4:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        if (o->unkC != 0) {
            o->unkC--;
            if (o->unkC != 0) {
                var_f1_3 = o->unkCC[2];
            } else {
                var_f1_3 = o->unkC0[2];
            }
            o->unkC0[2] -= var_f1_3;
            if (o->act[3] != 0) {
                var_f1_4 = 1.0f;
            } else {
                var_f1_4 = -1.0f;
            }
            o->unkD8[2] = o->unkC0[2] * var_f1_4;
        }
        break;
    case 5:
        func_00636AD0(o F2_ARG(0));
        break;
    }
}
#endif

void func_005998D0(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s16 temp_s1;

    s16 var_v0;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        temp_s1 = func_00346C50(o->unk38, temp_v0->unk38);
        if (func_00191A70((f32)(s16)(temp_s1 - o->unk92)) < 16384.0f) {
            var_v0 = ((u8)o->unkB99 * 2);
            o->unk92 = (s16)temp_s1;
        } else {
            var_v0 = (((u8)o->unkB99 * 2) + 1);
            o->unk92 = temp_s1 + 0x8000;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006D6EB0[var_v0]);
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unk544 = 0;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        NEW_ACT(o, 4, 4, 0, 0);
        func_0064C620(o, 1);
        NO_STEP(o);
        break;
    }
}

void func_00599B10(DrawObjFull *o) {
    DrawObjFull *temp_v0;
    s16 temp_s1;

    s16 var_v0;

    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x90;
        o->unkD10[0] = 1;
        func_00635920(o);
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            TAKE_STOP(o);
            return;
        }
        temp_s1 = func_00346C50(o->unk38, temp_v0->unk38);
        if (func_00191A70((f32)(s16)(temp_s1 - o->unk92)) < 16384.0f) {
            var_v0 = ((u8)o->unkB99 * 2);
            o->unk92 = (s16)temp_s1;
            o->act[3] = 0;
        } else {
            var_v0 = (((u8)o->unkB99 * 2) + 1);
            o->unk92 = temp_s1 + 0x8000;
            o->act[3] = 1;
        }
        func_005A4880(o, 0.0f, 10.0f, &D_006D6ED0[var_v0]);
        func_001B7290(o);
        func_006319F0(o);
        break;
    case 1:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 2:
        o->unk31[1] = FRAMES(60);
        if (o->act[3] == 0) {
            o->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)o->model->unk824 + 0x40));
        } else {
            o->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)o->model->unk824 + 0x40));
        }
        func_00636AD0(o F2_ARG(0));
        break;
    }
}

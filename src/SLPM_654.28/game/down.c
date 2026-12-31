#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "actions.h"
#include "thing.h"
#include "enemy.h"

/* GAME.BIN: a player or an NPC down for good (action 4, unk54F 0xA0). */

void *memset(void *p, s32 c, u32 n);
void func_00191590(f32 *v, f32 a);
u16 func_001ADEF0(s32 n);
void func_001AF240(s32 player);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B7250(DrawObjFull *o, s32 se);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_0034B7D0(s32 kind, s32 a, s32 b);
void func_00581560(u8 i);
s8 func_005859B0(s8 who, u8 *list, s32 n);
void func_00596850(DrawObjFull *o);
void func_005A6630(DrawObjFull *o, s32 a);
void func_0062E2F0(DrawObjFull *o, u8 how);
void func_00634260(DrawObjFull *o, u8 a);
f32 func_00636540(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);s8 func_005C5A90(DrawObjFull *o, u8 how);
void func_0055C4B0(DrawObjFull *o);
void func_00596660(DrawObjFull *o);
void func_00599D80(DrawObjFull *o);
void func_0059A300(DrawObjFull *o);
void func_0059A4D0(DrawObjFull *o);
void func_0059A5C0(DrawObjFull *o);
void func_0059A8D0(DrawObjFull *o);
void func_0059A9E0(DrawObjFull *o);
void func_0059AAC0(DrawObjFull *o);
void func_0059ABA0(DrawObjFull *o);
void func_0059AC60(DrawObjFull *o);
void func_0059AD40(DrawObjFull *o);
void func_0059AED0(DrawObjFull *o);
void func_0059AFB0(DrawObjFull *o);

extern f32 D_00239D30;
extern u32 D_006E6C70[];

/* Action a, step b. */
#define NEW_ACT(o, a, b, c, d) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = d; \
    func_00635920(o)


s8 func_005C5A90(DrawObjFull *o, u8 how);
#ifdef NON_MATCHING   /* branch layout */
s8 func_005C5A90(DrawObjFull *o, u8 how) {
    s8 n;

    if (o->type != 0) {
        return -1;
    }
    switch (how) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
    default:
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        break;
    }
    if (o->unkC7C != 0) {
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (o->unkBA4 & 0x02000000) {
        return -1;
    }
    o->unkBA4 |= 0x02000000;
    if (o->unkC84[0] == 0 && o->unkC88[0] == 0) {
        return -1;
    }
    n = func_005859B0(o->kind, o->unkC84, 4);
    if (o->unkB98 == 6) {
        n += func_005859B0(o->kind, o->unkC88, 0x20);
    }
    memset(o->unkC84, 0, 4);
    memset(o->unkC88, 0, 0x20);
    switch (how) {
    default:
        o->unkD92 |= 0x2000;
    case 1:
        return n;
    }
}
#endif

void func_0055C4B0(DrawObjFull *o) {
    u32 i;

    for (i = 0; i < (u8)o->unk524; i++) {
        u8 *l = (u8 *)o + i * 0x20;

        l[0x1F0] = 0;
        l[0x370] = 0;
    }
}

/* A player drops what they hold (how 0: ours, 1: another's); the number of things, -1 if none. */

/* Action 4: down for good, by act[1]. */
#ifndef VERSION_F2
void func_00596660(DrawObjFull *o) {
    o->unkBA0 |= GAME(0x20000, 0x4000000);
    if (o->unkC7C != 0) {
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (!(o->unkBA4 & 0x02000000)) {
        func_005C5A90(o, 0);
    }
    if ((o->act[1] != 7) && (o->act[1] > 0) && (o->act[2] == 0) && (func_001AF540(o) == 1)) {
        func_0034B7D0(0x26, 0, 0);
    }
    switch (o->act[1]) {
    case 0:
        func_00599D80(o);
        break;
    case 1:
        func_0059A300(o);
        break;
    case 2:
        func_0059A4D0(o);
        break;
    case 3:
        func_0059A5C0(o);
        break;
    case 4:
        func_0059A8D0(o);
        break;
    case 5:
        func_0059A9E0(o);
        break;
    case 6:
        func_0059AAC0(o);
        break;
    case 7:
        func_0059ABA0(o);
        break;
    case 8:
        func_0059AC60(o);
        break;
    case 9:
        func_0059AD40(o);
        break;
    case 0xA:
        func_0059AED0(o);
        break;
    case 0xB:
        func_0059AFB0(o);
        break;
    default:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_005A33A0(void *);

void func_00596660(DrawObjFull *o) {
    o->unkBA0 |= 0x04000000;
    o->unkBA0 &= 0xF7FFFFFF;
    if (o->unkC7C != 0) {
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (!(o->unkBA4 & 0x02000000)) {
        func_005C5A90(o, 0);
    }
    if ((o->act[1] > 0) && (o->act[2] == 0)) {
        if (func_001AF540(o) == 1) {
            if (o->act[1] != 7) {
                func_0034B7D0(0x26, 0, 0);
            }
        } else if (o->type == 0) {
            func_0034B7D0(0xC, (((o->unkB98 & 0xF) << 0xC) | (o->unkBB4 & 0xFFF)) & 0xFFFF, 0);
        }
    }
    switch (o->act[1]) {
    case 0:
        func_00599D80(o);
        break;
    case 1:
        func_0059A300(o);
        break;
    case 2:
        func_0059A4D0(o);
        break;
    case 3:
        func_0059A5C0(o);
        break;
    case 4:
        func_0059A8D0(o);
        break;
    case 5:
        func_0059A9E0(o);
        break;
    case 6:
        func_0059AAC0(o);
        break;
    case 7:
        func_0059ABA0(o);
        break;
    case 8:
        func_0059AC60(o);
        break;
    case 9:
        F2_func_005A33A0(o);
        break;
    case 0xA:
        func_0059AED0(o);
        break;
    case 0xB:
        func_0059AFB0(o);
        break;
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
    }
}
#endif

/* Falls and lies, then (0xA on) waits for help or the end: unkC5C frames from one crawl to the next. */
#ifdef NON_MATCHING   /* cvt.w.s */
void func_00599D80(DrawObjFull *o) {
    f32 temp_f1;
    f32 var_a0;
    f32 var_f1;
    s32 temp_a0_3;
    u16 temp_v1;

    u8 var_s0;

    var_s0 = o->unkB9B;
    if (o->unkBA0 & 8) {
        var_s0 = 3;
    }
    o->unk54A |= 0x18;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkD10[0] = 1;
            o->unkBA0 |= GAME(0x20, 0x40);
            func_00635920(o);
            func_005A6630(o, 0);
            func_00634260(o, 4);
            o->unk544 = 0;
        case 1:
            o->act[2]++;
            func_0055C520(o);
            if (o->unkBA0 & GAME(0x18, 0x8)) {
                o->act[3] = 0;
                func_005A4490(o, 0x1026, 0.0f, 10.0f);
            } else {
                switch (o->unk520) {
                case 0x1043:
                    o->act[3] = 0;
                    func_005A4490(o, 0x1026, 0.0f, 10.0f);
                    break;
                case 0x1044:
                    o->act[3] = 1;
                    func_005A4490(o, 0x1026, 0.0f, 10.0f);
                    break;
                default:
                    temp_a0_3 = var_s0 & 0xFF;
                    o->act[3] = 0;
                    switch (temp_a0_3) {
                    case 0:
                    case 1:
                        func_005A4490(o, 0x1024, 0.0f, 10.0f);
                        break;
                    case 2:
                        func_005A4490(o, 0x1025, 0.0f, 10.0f);
                        break;
                    case 3:
                        func_005A4490(o, 0x1026, 0.0f, 10.0f);
                        break;
                    }
                    break;
                }
            }
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            if (D_00306590.unkC != 0) {
                var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
            } else {
                var_f1 = FIELD(o, f32, 0x1E8);
            }
            o->unkB94 = 1.0f / var_f1;
            return;
        case 2:
            if (func_0055C030(o, 1.0f) > 0) {
                o->act[2] = 0xA;
                return;
            }
            break;
        case 0xA:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkD10[0] = 1;
            func_00635920(o);
            func_005A6630(o, 0);
            o->unkBA0 |= GAME(0x20, 0x40);
            o->unk544 = 0;
            func_0055C520(o);
            if (((func_00346C50(o->unk38, FIELD(o->model, f32 *, 0x874) + 12) - o->unk92 + 0x4000) & 0xFFFF) < 0x8000) {
                func_005A4490(o, 0x1043, 0.0f, 10.0f);
                o->act[3] = 0;
            } else {
                func_005A4490(o, 0x1044, 0.0f, 10.0f);
                o->act[3] = 1;
            }
            func_0055C4E0(o);
            o->unkC5C = (u32)(1.0f + (1.0f - func_00636540(o) / 100.0f));
            if (o->type == 1) {
                o->unkBA0 |= GAME(0x60, 0xC0);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 1, 0, 0);
            }
            if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0)) {
                o->unkBA0 |= GAME(0x60, 0xC0);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 1, 0, 0);
                return;
            }
            break;
        case 0xB:
            func_0055C030(o, 1.0f);
            if (o->unkBA0 & GAME(0x40000800, 0x210000)) {
                o->unkBA0 |= GAME(0x120, 0x140);
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                NEW_ACT(o, 4, 4, 0, 0);
                func_0064C620(o, 1);
                return;
            }
            if ((u32)o->unkBAC >= (u32)D_006E6C70[o->unkB98]) {
                o->unkC5C = 0;
            }
            temp_v1 = o->unkC5C;
            if (temp_v1 == 0) {
                func_0062E2F0(o, o->act[3]);
                return;
            }
            o->unkC5C = temp_v1 - 1;
            break;
        }
    }
}
#endif

/* Lies there, face up or face down. */
void func_0059A300(DrawObjFull *o) {
    o->unk54A |= 0x1C;
    o->unk31[1] = 0xFF;
    if (o->unkBA4 & 4) {
        o->unkBA4 &= ~4;
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = 0.0f;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= GAME(0x160, 0x1C0);
            o->unkD10[0] = 1;
            o->unk544 = 0;
            func_00635920(o);
        case 1:
            o->act[2]++;
            func_0055C520(o);
            switch (o->act[3]) {
            case 1:
                func_005A4490(o, 0x1043, 0.0f, 10.0f);
                break;
            case 2:
                func_005A4490(o, 0x1044, 0.0f, 10.0f);
                break;
            default:
                if (((func_00346C50(o->unk38, FIELD(o->model, f32 *, 0x874) + 12) - o->unk92 + 0x4000) & 0xFFFF) < 0x8000) {
                    func_005A4490(o, 0x1043, 0.0f, 10.0f);
                    o->act[3] = 1;
                } else {
                    func_005A4490(o, 0x1044, 0.0f, 10.0f);
                    o->act[3] = 2;
                }
                break;
            }
            func_0055C4E0(o);
            break;
        case 2:
            func_0055C030(o, 1.0f);
            break;
        }
    }
}

/* Dead without a fall. */
void func_0059A4D0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= GAME(0x120, 0x140);
            o->unkD10[0] = 1;
            o->unk544 = 0;
            func_00635920(o);
            NO_STEP(o);
            if (o->type == 0) {
                func_001AF240(o->kind);
            }
            if (func_001AF540(o) == 1) {
                D_0048BF60.unkA7 = 1;
                func_001B7250(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

/* Dies: falls and stays. */
void func_0059A5C0(DrawObjFull *o) {
    f32 var_f1;

    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= GAME(0x120, 0x140);
            o->unkD10[0] = 1;
            o->unk544 = 0;
            func_00635920(o);
            NO_STEP(o);
            if (o->type == 0) {
                func_001AF240((s32)o->kind);
            }
        case 1:
            o->act[2]++;
            func_0055C520(o);
            switch (o->unk520) {
            case 0x1043:
                o->act[3] = 0;
                func_005A4490(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                func_005A4490(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (o->unkB9B) {
                case 0:
                case 1:
                    func_005A4490(o, 0x1024, 0.0f, 10.0f);
                    break;
                case 2:
                    func_005A4490(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3:
                    func_005A4490(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            if (D_00306590.unkC != 0) {
                var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
            } else {
                var_f1 = FIELD(o, f32, 0x1E8);
            }
            o->unkB94 = 1.0f / var_f1;
            return;
        case 2:
            if (func_0055C030(o, 1.0f) > 0) {
                o->act[2]++;
                return;
            }
            break;
        case 3:
            o->act[2]++;
            func_005A6630(o, 0);
            func_0055C520(o);
            func_005A4490(o, (o->act[3] != 0) ? 0x1044 : 0x1043, 0.0f, 10.0f);
            func_0055C4E0(o);
            if (func_001AF540(o) == 1) {
                D_0048BF60.unkA7 = 1;
                func_001B7250(o, 0);
                return;
            }
            break;
        case 4:
            func_0055C030(o, 1.0f);
            break;
        }
    }
}

void func_0059A8D0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
        func_0055C4B0(o);
    case 1:
        func_0055C030(o, 1.0f);
        NO_STEP(o);
        break;
    }
}

void func_0059A9E0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x1120, 0x400140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
    case 1:
        break;
    }
}

void func_0059AAC0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x1120, 0x400140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
    case 1:
        break;
    }
}

void func_0059ABA0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x1120, 0x400140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
    case 1:
        break;
    }
}

void func_0059AC60(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x1120, 0x400140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
    case 1:
        break;
    }
}

void func_0059AD40(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0xA0;
            o->unkBA0 |= GAME(0x120, 0x140);
            o->unkD10[0] = 1;
            func_00635920(o);
            NO_STEP(o);
            if (o->type == 0) {
                func_001AF240((s32)o->kind);
            }
            if (func_001AF540(o) == 1) {
                D_0048BF60.unkA7 = 1;
                func_001B7250(o, 0);
            }
            o->unkF4[0x54] = 0xFF;
            o->unkF4[0x55] = 0xFF;
            o->unkF4[0x56] = 0xFF;
            o->unkF4[0x57] = 0xFF;
            o->unkF4[0x4C] = 2;
            o->unkF4[0x4A] = 0xB;
            FIELD(o, s32, 0x12C) = 0;
            FIELD(o, s32, 0x130) = 0;
            FIELD(o, s32, 0x134) = 0x3F800000;
            func_00191590((f32 *) &o->unkF4[0x38], (D_00239D30 * (f32)((o->unk92 + 0x8000) & 0xFFFF)) / 65536.0f);
            break;
        case 0xFF:
            func_0055C030(o, 1.0f);
            break;
        }
        if (o->act[2] != 0xFF) {
            func_00596850(o);
        }
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x120, 0x140);
    }
}

void func_0059AED0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
    case 1:
        break;
    }
}

void func_0059AFB0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xA0;
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unkD10[0] = 1;
        o->unk544 = 0;
        func_00635920(o);
        NO_STEP(o);
        if (o->type == 0) {
            func_001AF240((s32)o->kind);
        }
        if (func_001AF540(o) == 1) {
            D_0048BF60.unkA7 = 1;
            func_001B7250(o, 0);
        }
    case 1:
        break;
    }
}

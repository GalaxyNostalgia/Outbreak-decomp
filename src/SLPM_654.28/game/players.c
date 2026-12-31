#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "thing.h"

/* The players when a room starts. */

void *memset(void *p, s32 c, u32 n);
extern DrawObjFull D_00476DD0[];
extern u32 D_0023BE14;              /* players */
extern Thing *D_0023BDF4;           /* the room's things */
s32 func_001AF4D0(void);
s32 func_001AF510(void);
void func_001AF1C0(u8 player);
void func_001924A0(void *bones);
void func_00825E30(s32 a);
void func_00822150(DrawObjFull *p, s32 a);
void func_005811A0(void);
void func_006B9BE0(u8 a);
void func_006B9CC0(u16 scenario);
void func_0061D7A0(DrawObjFull *p, s32 a);
void func_0064C620(DrawObjFull *p, s32 a);
void func_00635780(s32 a);
void func_005C5A90(DrawObjFull *p, s32 a);
void func_00635920(DrawObjFull *p);
void func_0062E1E0(DrawObjFull *p, s32 a);
void func_005A4490(DrawObjFull *p, s16 id, f32 a, f32 b);
void func_0055C4E0(DrawObjFull *p);
void func_00556BD0(DrawObjFull *p);
void func_005AEDB0(DrawObjFull *p);

/* Us (or, online, a player of this machine). */
void func_006391E0(DrawObjFull *p);
#ifdef NON_MATCHING   /* first draft */
void func_006391E0(DrawObjFull *p) {
    p->unk1E2 = D_00306590.unk1C;
    p->visible = 1;
    if (func_001AF4D0() == 1) {
        func_005811A0();
    }
    if (p->unkB98 == 2 && p->isNpc == 0) {
        func_006B9BE0(p->unkB98);
        func_006B9CC0(p->unk1E2);
    }
    if (p->unkAB8 != 0) {
        func_0061D7A0(p, 1);
        func_0064C620(p, 3);
        func_0064C620(p, 1);
        return;
    }
    switch (p->act[0]) {
    case 4:
        p->unkBA4 |= 4;
        return;
    default:
        if (p->unk54F == 0x28) {
            p->unkBA4 |= 4;
            return;
        }
        if (p->unkBA0 & GAME(0x40000, 0x100000)) {
            func_00635780(0);
            func_0064C620(p, 1);
            return;
        }
        if (p->unkBA0 & GAME(0x4A0, 0x70)) {
            func_005C5A90(p, 0);
            p->unk54F = 0xA0;
            p->act[0] = 4;
            p->act[1] = 8;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            p->unkBA0 |= GAME(0x1000, 0x400000);
            func_0064C620(p, 1);
            return;
        }
        if (p->unk544 == 0 && !(p->unkBA0 & GAME(0x18, 0x8))) {
            func_0062E1E0(p, 0);
            return;
        }
        if (p->unkBA4 & 1) {
            p->unkBA4 &= ~1;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            func_0064C620(p, 1);
            return;
        }
        p->unkBA4 |= 4;
        return;
    }
}
#endif

/* The others. */
void func_00639400(DrawObjFull *p);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00639400(DrawObjFull *p) {
    if (func_001AF510() == 0) {
        p->unk1E2 = D_00306590.unk1C;
        p->visible = 1;
        p->unk54F = 0;
        p->unk548 &= ~1;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        func_00635920(p);
        func_005A4490(p, 0x2050, 0.0f, 0.0f);
        func_0055C4E0(p);
        return;
    }
    if (func_001AF4D0() == 1 && p->isNpc != 0) {
        if (p->unkBA0 & GAME(0x40, 0x80)) {
            p->unkBA4 |= 4;
            return;
        }
        if (!(p->unkBA4 & 0x80) || (p->unkBA4 & 1)) {
            p->unkBA4 &= ~0x81;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            return;
        }
    }
    if (p->unkBA0 & GAME(0x120, 0x140)) {
        p->unkBA0 |= GAME(0x40, 0x80);
    }
    if (p->unk1E2 == D_00306590.unk1C) {
        if (p->act[0] == 1 && p->act[1] == 0xD7) {
            p->unkBA4 &= ~1;
        }
        if (!(p->unkBA4 & 1)) {
            p->unkBA4 |= 4;
            return;
        }
        p->unkBA4 &= ~1;
        switch (p->act[0]) {
        case 4:
            p->unkBA4 |= 4;
            return;
        case 1:
            if (p->act[1] == 0x60) {
                p->unkBA4 |= 4;
                return;
            }
        default:
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            return;
        case 6:
        case 7:
            return;
        }
    }
    if (p->unkBA0 & GAME(0x40, 0x80)) {
        p->unkBA4 &= ~1;
    } else {
        p->unkBA4 &= ~0x81;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00753370[];
s32 F2_func_007D70C0(void *, s32, s32);
void func_001B2870(s8 *fmt, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, ...);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);

void func_00639400(DrawObjFull *p) {
    s32 var_v1;

    if (func_001AF510() != 0) {
        if (func_001AF4D0() != 1) {
            goto block_15;
        }
        if (p->isNpc == 0) {
            goto block_15;
        }
        if (!(p->unkBA0 & 0x80)) {
            goto block_12;
        }
        var_v1 = p->unkBA4 | 4;
        p->unkBA4 = var_v1;
        return;
    }
    p->unk1E2 = D_00306590.unk1C;
    p->unk38[0] = D_00476DD0->unk38[0];
    p->unk38[1] = D_00476DD0->unk38[1];
    p->unk38[2] = D_00476DD0->unk38[2];
    p->visible = 1;
    if (p->type != 0) {
        p->unk54F = 0;
        p->unk548 &= ~1;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        func_00635920(p);
        func_005A4490(p, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((DrawObjFull *)p);
        return;
    }
    if (p->isNpc == 0) {
        p->unk54F = 0;
        p->unk548 &= ~1;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        func_00635920(p);
        func_005A4490(p, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((DrawObjFull *)p);
        return;
    }
    p->unk100C = F2_func_007D70C0(p->unk38, p->unk1E2, 0);
    if (p->unk100C != -1) {
        goto block_5;
    }
    p->unk100C = 0;
block_5:
    if (func_00826850(p, p->unk38, (s32)p->unk1E2) != -1) {
        p->unk54F = 0;
        p->unk548 &= ~1;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        func_00635920(p);
        func_005A4490(p, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((DrawObjFull *)p);
        return;
    }
    func_001B2870((s8 *) F2_D_00753370, 0, 0, 0, 0, 0, 0, 0);
    p->unk54F = 0;
    p->unk548 &= ~1;
    p->act[0] = 1;
    p->act[1] = 0;
    p->act[2] = 1;
    p->act[3] = 0;
    func_00635920(p);
    func_005A4490(p, 0x2050, 0.0f, 0.0f);
    func_0055C4E0((DrawObjFull *)p);
    return;
    if (func_001AF4D0() != 1) {
        goto block_15;
    }
    if (p->isNpc == 0) {
        goto block_15;
    }
    if (!(p->unkBA0 & 0x80)) {
        goto block_12;
    }
    var_v1 = p->unkBA4 | 4;
    p->unkBA4 = var_v1;
    return;
block_12:
    if (!(p->unkBA4 & 0x80)) {
        p->unkBA4 &= ~0x81;
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 0;
        p->act[3] = 0;
        func_00635920(p);
        return;
    }
    if (!(p->unkBA4 & 1)) {
        goto block_15;
    }
    p->unkBA4 &= ~0x81;
    p->act[0] = 1;
    p->act[1] = 0;
    p->act[2] = 0;
    p->act[3] = 0;
    func_00635920(p);
    return;
block_15:
    if (!(p->unkBA0 & 0x140)) {
        goto block_17;
    }
    p->unkBA0 |= 0x80;
block_17:
    if (p->unk1E2 != D_00306590.unk1C) {
        if (!(p->unkBA0 & 0x80)) {
            var_v1 = p->unkBA4 & ~0x81;
            p->unkBA4 = var_v1;
            return;
        }
        var_v1 = p->unkBA4 & ~1;
        p->unkBA4 = var_v1;
        return;
    }
    if (p->act[0] != 1) {
        goto block_21;
    }
    if (p->act[1] != 0xD7) {
        goto block_21;
    }
    p->unkBA4 &= ~1;
block_21:
    var_v1 = p->unkBA4 | 4;
    if (!(p->unkBA4 & 1)) {
        p->unkBA4 = var_v1;
        return;
    }
    p->unkBA4 &= ~1;
    if (p->act[0] >= 8) {
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 0;
        p->act[3] = 0;
        func_00635920(p);
        return;
    }
    switch (p->act[0]) {
    case 4: goto swNone_4;
    case 1: goto swNone_1;
    case 0: goto swNone_0;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 5: goto swNone_5;
    }
swNone_4:;
    var_v1 = p->unkBA4 | 4;
    p->unkBA4 = var_v1;
    return;
swNone_1:;
    if (p->act[1] != 0x60) {
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 0;
        p->act[3] = 0;
        func_00635920(p);
        return;
    }
    var_v1 = p->unkBA4 | 4;
    p->unkBA4 = var_v1;
    return;
swNone_0:;
swNone_2:;
swNone_3:;
swNone_5:;
    p->act[0] = 1;
    p->act[1] = 0;
    p->act[2] = 0;
    p->act[3] = 0;
    func_00635920(p);
    return;
    p->unkBA4 = var_v1;
    return;
    if (!(p->unkBA0 & 0x80)) {
        var_v1 = p->unkBA4 & ~0x81;
        p->unkBA4 = var_v1;
        return;
    }
    var_v1 = p->unkBA4 & ~1;
    p->unkBA4 = var_v1;
    return;
    var_v1 = p->unkBA4 & ~0x81;
    p->unkBA4 = var_v1;
    return;
}
#endif
#endif

/* A player's state when a room starts. */
void func_00639650(DrawObjFull *p);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00639650(DrawObjFull *p) {
    u8 i;

    if (p->active == 0) {
        return;
    }
    p->unkBA0 &= ~GAME(0x10000, 0x2000000);
    p->unkD32 = 0;
    func_001924A0(*(void **)((u8 *)p->model + 0x820));
    p->unk4E4[0] = 0;
    p->unk4E4[1] = 0;
    p->unk4E4[2] = 0;
    for (i = 0; i < 0xC; i++) {
        memset((u8 *)p + 0x1E4 + i * 0x20, 0, 0x20);
    }
    p->unkBA4 |= 0x08000000;
    p->unkBD0 = 0;
    p->unkCE8 = -1;
    p->unkCEC = 0;
    p->unkCF0 = 0;
    p->unkBA4 &= ~0xC000;
    p->unkBA0 &= GAME(0xDBD7FFFF, 0xD7FFE7FF);
    p->unk548 &= ~1;
    p->unkB90 = 0;
    p->unk520 = 0;
    p->unkF4[0x13F - 0xF4] = 0;
    p->unkC64 = 0;
    if ((p->unkBA4 & 0x80) && p->unkAD4 == 2) {
        p->unkAD4 = 0;
    }
    if (func_001AF4D0() == 1) {
        if (p->kind == 0) {
            func_006391E0(p);
        } else {
            func_00639400(p);
        }
        if (p->isNpc != 0) {
            func_00822150(p, 0);
        }
    } else if (p->kind == D_0048BF60.unk1D) {
        func_006391E0(p);
    } else {
        func_00639400(p);
    }
    func_001AF1C0(p->kind);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_007E94E0(DrawObjFull *o, s32 a);

void func_00639650(DrawObjFull *p) {
    s32 var_v0;

    u32 var_s1;

    if (p->active != 0) {
        p->unkBA0 &= 0xFDFFFFFF;
        p->unkD32 = 0;
        func_001924A0(FIELD(p->model, FlBone *, 0x820));
        p->unk4E4[0] = 0.0f;
        var_s1 = 0;
        p->unk4E4[1] = 0.0f;
        p->unk4E4[2] = 0.0f;
        var_v0 = 0 << 5;
        do {
            memset((u8 *)p + var_v0 + 0x1E4, 0, 0x20);
            var_s1 += 1;
            var_v0 = var_s1 << 5;
        } while (var_s1 < 0xC);
        p->unkBA4 |= 0x08000000;
        p->unkBD0 = 0;
        p->unkCE8 = -1;
        p->unkCEC = 0;
        p->unkCF0 = 0;
        p->unkBA4 &= 0xFFFF3FFF;
        p->unkBA0 &= 0xF7FFE7FF;
        p->unkBA0 &= ~0x400;
        p->unk548 &= ~1;
        p->unkB90 = 0.0f;
        p->unk520 = 0;
        p->unkF4[0x4B] = 0;
        p->unkC64 = 0;
        if (p->unkAD4 == 2) {
            p->unkAD4 = 0;
        }
        if (func_001AF4D0() == 1) {
            if (p->kind == 0) {
                func_006391E0(p);
            } else {
                func_00639400(p);
            }
            if (p->isNpc != 0) {
                F2_func_007E94E0(p, 0);
            }
        } else if (p->kind == D_0048BF60.unk1D) {
            func_006391E0(p);
        } else {
            func_00639400(p);
        }
        func_001AF1C0(p->kind);
    }
}
#endif
#endif

/* The players when a room starts, then what goes with them. */
void func_00639800(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00639800(void) {
    DrawObjFull *p;
    Thing *t;
    u8 i;

    if (func_001AF4D0() == 1) {
        func_00825E30(2);
    }
    for (i = 0; i < D_0023BE14; i++) {
        func_00639650(&D_00476DD0[i]);
    }
    if (func_001AF4D0() == 1) {
        func_00825E30(0);
    }
    for (i = 0; i < D_0023BE14; i++) {
        p = &D_00476DD0[i];
        if (D_00306590.unk1C == p->unk1E2) {
            func_00556BD0(p);
        }
        if (p->unkBA0 & 2) {
            func_005AEDB0(p);
        }
    }
    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if (t->active != 0 && t->visible != 0) {
            u8 *seen = (u8 *)&D_00476DD0[D_0048BF60.unk1D] + 0xFB0;

            if (seen[t->kind] != 0xFF) {
                seen[t->kind]++;
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00639800(void) {
    DrawObjFull *temp_a0;
    DrawObjFull *var_a3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1;
    u8 temp_v1_2;

    u8 *temp_v1;

    var_s0 = 0;
    if (func_001AF4D0() == 1) {
        func_00825E30(2);
        var_s0 = 0;
    }
    while ((u32)(var_s0 & 0xFF) < (u32)D_0023BE14) {
        func_00639650(&D_00476DD0[var_s0 & 0xFF]);
        var_s0 = (var_s0 + 1) & 0xFF;
    }
    var_s0_2 = 0;
    if (func_001AF4D0() == 1) {
        func_00825E30(0);
        var_s0_2 = 0;
    }
    while ((u32)(var_s0_2 & 0xFF) < (u32)D_0023BE14) {
        temp_a0 = &D_00476DD0[var_s0_2 & 0xFF];
        var_v1 = var_s0_2 + 1;
        if (temp_a0->unkBA0 & 2) {
            func_005AEDB0(temp_a0);
            var_v1 = var_s0_2 + 1;
        }
        var_s0_2 = var_v1 & 0xFF;
    }
    var_a3 = (DrawObjFull *)D_0023BDF4;
    while (var_a3 != NULL) {
        if ((var_a3->active != 0) && (var_a3->visible != 0)) {
            temp_v1 = (u8 *)&D_00476DD0[D_0048BF60.unk1D] + var_a3->kind;
            temp_v1_2 = FIELD(temp_v1, u8, 0xFCC);
            if (temp_v1_2 != 0xFF) {
                FIELD(temp_v1, u8, 0xFCC) = (u8)(temp_v1_2 + 1);
            }
        }
        var_a3 = var_a3->next;
    }
}
#endif
#endif

extern s16 D_0023BF0C;
void func_00822290(void);
void func_00822440(DrawObjFull *p);
void func_00637B40(DrawObjFull *p);
void func_005E9220(void *o);
void func_001AFC60(DrawObjFull *p);
void func_00637C60(DrawObjFull *p);
void func_006399A0(void *o);
s32 func_00632DC0(DrawObjFull *p);
void func_0062CB30(void *o);
void func_0062CA30(void *o);
void func_0062CD00(void *o);
void func_0062CC50(void *o);
void func_00346B90(void *o);
s32 func_0067DA50(s8 *area, f32 *pos);
void func_0067D7C0(s8 area, s8 prev F2_ARG(s32 who));
f32 func_0067DAF0(u8 area);
void func_00633BC0(DrawObjFull *p);

/* Once a frame: the players (offline, each one is "us" in turn while it runs). */
void func_006383E0(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_006383E0(void) {
    DrawObjFull *p;
    s8 area;
    u8 i;

    if (func_001AF4D0() == 1) {
        func_00822290();
    }
    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        D_0023BF0C = 0;
        FIELD(p, s32, 0x190) = 0x1FFFF;
        FIELD(p, s32, 0x194) = 0;
        FIELD(p, s8, 0xC82) = 0;
        FIELD(p, u16, 0xD92) = 0;
        FIELD(p, s8, 0xB9E) = 0;
        p->unk54A = 0;
        FIELD(p, s16, 0xBDC) = 0;
        FIELD(p, s16, 0xBDE) = 0;
        p->unkBA0 &= GAME(0xDDFDFFFF, 0xFBFF77FF);
        p->unkBA4 &= ~0x40;
        p->unk553 = 1;
        if (p->unk31[1] == 0xFF) {
            p->unk31[1] = 0;
        }
        if (func_001AF4D0() == 1) {
            D_0048BF60.unk1D = p->kind;
            if (p->isNpc != 0) {
                func_00822440(p);
            }
        }
        if (D_0048BF60.unk28 == 0) {
            if (p->unk1E2 != D_00306590.unk1C) {
                p->visible = 0;
                if (func_001AF4D0() == 1) {
                    func_00637B40(p);
                }
                FIELD(p, s8, 0xC53) = 0;
                p->unkBA0 &= GAME(0xFF7FFFFF, 0xFFFFDFFF);
                p->unkBA0 &= ~GAME(0x4000, 0x1000000);
                p->unkBA4 &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->unkBA0 & 0x100)) {
                p->visible = 1;
            }
        }
        func_005E9220(p);
        func_001AFC60(p);
        p->unkBA4 &= 0xFA9DFFFF;
        if (func_001AF510() == 1 && p->kind != D_0048BF60.unk1D) {
            memset((u8 *)p + 0xF78, 0, 0x30);
        }
        func_00637C60(p);
        func_006399A0(p);
        if (func_00632DC0(p) != 0) {
            func_0062CB30(p);
            p->unk54A |= 4;
        } else {
            func_0062CA30(p);
            func_0062CB30(p);
        }
        func_0062CD00(p);
        func_0062CC50(p);
        if (p->unkBA4 & 0x08000000) {
            p->unkBA4 &= ~0x08000000;
            func_00346B90(p);
        }
        if (func_0067DA50(&area, p->unk38) != 0) {
            p->unkBA0 |= GAME(0x4000, 0x1000000);
            if (FIELD(p, u8, 0xCB0) != area) {
                func_0067D7C0(area, FIELD(p, s8, 0xCB0) F2_ARG(0));
                FIELD(p, u8, 0xCB0) = area;
            }
            FIELD(p, f32, 0x170) += func_0067DAF0(FIELD(p, u8, 0xCB0));
            p->unk54A |= 1;
        } else {
            if ((p->unkBA0 & GAME(0x4000, 0x1000000)) && !(p->unk54A & 2)) {
                func_0067D7C0(-1, FIELD(p, s8, 0xCB0) F2_ARG(0));
                FIELD(p, u8, 0xCB0) = 0;
            }
            p->unkBA0 &= ~GAME(0x4000, 0x1000000);
        }
        func_00633BC0(p);
        if (FIELD(p, u16, 0xD92) != 0) {
            func_0064C620(p, 7);
            FIELD(p, u16, 0xD92) = 0;
        }
        FIELD(p, s8, 0xC53) = 0;
        FIELD(p, s8, 0x10A9) = 0;
        p->unkBA0 &= GAME(0xFFBFFFFF, 0xEFFFFFFF);
        if (p->kind == D_0048BF60.unk1D) {
            FIELD(&D_0048BF60, s8, 0xB9) = 0;
        }
    }
    if (func_001AF4D0() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00395720[][GAME(0x3C, 0x40)];
void F2_func_0063E070(u8 *arg0, s32 arg1);
s32 F2_func_0063E970(u8 *arg0);
void F2_func_0068AA90(s32 arg0, s32 arg1);
void F2_func_007E9620(void);
void F2_func_007E99D0(DrawObjFull *obj);
s32 func_001B6980(s32 a);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);

void func_006383E0(void) {
    u8 frame[0x40];
    DrawObjFull *temp_s0;
    s32 temp_a1;
    s32 var_a0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1_2;

    u8 temp_a1_3;

    var_s1 = 0;
    if (func_001AF4D0() == 1) {
        F2_func_007E9620();
        var_s1 = 0;
    }
    var_a0 = 0 & 0xFF;
    do {
        temp_s0 = &D_00476DD0[var_a0];
        var_v0 = var_s1 + 1;
        if (temp_s0->active != 0) {
            D_0023BF0C = 0;
            temp_s0->unk190 = 0x1FFFF;
            FIELD(temp_s0, s32, 0x194) = 0;
            temp_s0->unkC82 = 0;
            temp_s0->unkD92 = 0;
            temp_s0->unkB9D[1] = 0;
            temp_s0->unk54A = 0;
            temp_s0->unkBDC[0] = 0;
            temp_s0->unkBDC[1] = 0;
            temp_s0->unk548 &= ~2;
            temp_s0->unkBA0 &= 0xFBFF77FF;
            temp_s0->unkBA4 &= ~0x40;
            temp_s0->unk553 = 1;
            temp_s0->unkCAA[3] = 0;
            temp_s0->unkFAB = 0;
            if (temp_s0->unk31[1] == 0xFF) {
                temp_s0->unk31[1] = 0;
            }
            if (func_001AF4D0() == 1) {
                D_0048BF60.unk1D = temp_s0->kind;
                if (temp_s0->isNpc != 0) {
                    F2_func_007E99D0(temp_s0);
                }
            }
            if (D_0048BF60.unk28 == 0) {
                if (temp_s0->unk1E2 != D_00306590.unk1C) {
                    temp_s0->visible = 0;
                    if (func_001AF4D0() == 1) {
                        func_00637B40(temp_s0);
                    }
                    temp_s0->unkC53[0] = 0;
                    temp_s0->unkBA0 &= ~0x2000;
                    temp_s0->unkBA0 &= 0xFEFFFFFF;
                    temp_s0->unkBA4 &= 0xFA9CFEFF;
                } else {
                    if (!(temp_s0->unkBA0 & 0x100)) {
                        temp_s0->visible = 1;
                    }
                    goto block_17;
                }
            } else {
block_17:
                func_005E9220(temp_s0);
                func_001AFC60(temp_s0);
                temp_s0->unkBA4 &= 0xFA9DFFFF;
                if (func_001AF510() == 1) {
                    if (temp_s0->kind != D_0048BF60.unk1D) {
                        memset(&temp_s0->ctrl, 0, 0x30);
                    }
                }
                func_00637C60(temp_s0);
                func_006399A0(temp_s0);
                if (func_00632DC0(temp_s0) != 0) {
                    func_0062CB30(temp_s0);
                    temp_s0->unk54A |= 4;
                } else {
                    func_0062CA30((Thing *) temp_s0);
                    func_0062CB30(temp_s0);
                }
                func_0062CD00(temp_s0);
                func_0062CC50(temp_s0);
                if (temp_s0->unkBA4 & 0x08000000) {
                    temp_s0->unkBA4 &= 0xF7FFFFFF;
                    func_00346B90(temp_s0);
                }
                F2_func_0063E970((u8 *)temp_s0);
                if (func_0067DA50((s8 *)(frame + 0x3F), temp_s0->unk38) != 0) {
                    temp_s0->unk170 += func_0067DAF0(temp_s0->unkCB0);
                    temp_s0->unk54A |= 1;
                    temp_a1 = temp_s0->unkBA0;
                    if (temp_a1 & 0x100) {
                        temp_s0->unkBA0 = temp_a1 & 0xFEFFFFFF;
                        temp_a0 = temp_s0->unkCB0;
                        temp_a1_2 = temp_s0->kind;
                        if ((1 << (temp_a1_2 & 3)) & FIELD(((u8 *)D_00395720 + (temp_a0 << 6)), u8, 0x19)) {
                            F2_func_0068AA90((s32)temp_a0, (s32)temp_a1_2);
                            func_0064E360(temp_s0, 6, temp_s0->unkCB0);
                        }
                    } else {
                        var_v0_2 = temp_a1 | 0x01000000;
                        goto block_36;
                    }
                } else if ((temp_s0->unkBA0 & 0x01000000) && !(temp_s0->unk54A & 2)) {
                    temp_a0_2 = temp_s0->unkCB0;
                    temp_a1_3 = temp_s0->kind;
                    if ((1 << (temp_a1_3 & 3)) & FIELD(((u8 *)D_00395720 + (temp_a0_2 << 6)), u8, 0x19)) {
                        F2_func_0068AA90((s32)temp_a0_2, (s32)temp_a1_3);
                        func_0064E360(temp_s0, 6, temp_s0->unkCB0);
                    }
                    var_v0_2 = temp_s0->unkBA0 & 0xFEFFFFFF;
block_36:
                    temp_s0->unkBA0 = var_v0_2;
                }
                func_00633BC0(temp_s0);
                if (temp_s0->unkD92 != 0) {
                    func_0064C620(temp_s0, 7);
                    temp_s0->unkD92 = 0;
                }
                temp_s0->unkC53[0] = 0;
                temp_s0->unk10A9 = 0;
                if (func_001B6980(8) != 0) {
                    var_v0_3 = temp_s0->unkBA0 | 0x10000000;
                } else {
                    var_v0_3 = temp_s0->unkBA0 & 0xEFFFFFFF;
                }
                temp_s0->unkBA0 = var_v0_3;
                F2_func_0063E070((u8 *)temp_s0, 0);
                if (temp_s0->kind == D_0048BF60.unk1D) {
                    D_0048BF60.unkB9 = 0;
                }
            }
            var_v0 = var_s1 + 1;
        }
        var_s1 = var_v0 & 0xFF;
        var_a0 = var_s1 & 0xFF;
    } while (var_s1 < 8);
    if (func_001AF4D0() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#endif
#endif

/* The play record: distance moved and frames spent in each condition. */
typedef struct {
    s32 dist;           /* 0x00 */
    u8 unk4[0x18 - 4];
    s32 fine;           /* 0x18 */
    s32 caution;        /* 0x1C: (and 0.25-0.5 of health) */
    s32 danger;         /* 0x20 */
    s32 status1;        /* 0x24 */
    s32 status2;        /* 0x28 */
} PlayRecord;

extern PlayRecord D_00389650;
void func_005516D0(void *o);
void func_00634670(void *o);
void func_0062D2C0(void *o);
void func_0062F930(DrawObjFull *p, s32 a);
void func_0062F9B0(DrawObjFull *p, u8 mode);
void func_005E9390(void *o);
s32 func_001AF540(DrawObjFull *p);
f32 func_00191A70(f32 x);

/* Once a frame, after the players' update: their motions, and the play record. */
void func_00638850(void);
#ifdef NON_MATCHING   /* first draft */
void func_00638850(void) {
    DrawObjFull *p;
    f32 h;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active == 0) {
            continue;
        }
        if (func_001AF4D0() == 1) {
            D_0048BF60.unk1D = p->kind;
        }
        p->unkBA4 &= ~0x80;
        if (p->unkBA0 & 0x80000000) {
            func_0062D2C0(p);
        }
        if (p->unk1E2 != D_00306590.unk1C) {
            continue;
        }
        func_005516D0(p);
        func_00634670(p);
        if (p->type == 0) {
            if (p->act[0] == 1 && !(p->unkBA0 & GAME(0x80, 0x20))) {
                switch (p->unk54F) {
                case 0:
                    if (p->act[1] != 0) {
                        func_0062F930(p, 1);
                    } else {
                        func_0062F9B0(p, 1);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    func_0062F9B0(p, 1);
                    break;
                case 2:
                    switch (p->unk520) {
                    case 0x2011:
                    case 0x2014:
                        func_0062F930(p, 1);
                        break;
                    default:
                        func_0062F9B0(p, 1);
                        break;
                    }
                    break;
                default:
                    func_0062F930(p, 1);
                    break;
                }
            } else {
                func_0062F930(p, 1);
            }
        }
        func_005E9390(p);
        if (func_001AF540(p) == 1 && !(p->unkBA0 & GAME(4, 0x200))) {
            D_00389650.dist += func_00191A70(*(f32 *)&p->unk4E4[2]);
            if (p->unkBA0 & 1) {
                D_00389650.status1++;
            } else if (p->unkBA0 & 2) {
                D_00389650.status2++;
            } else {
                h = (f32)p->unk544 / (f32)(p->unk546 < p->unk544 ? p->unk544 : p->unk546);
                if (h >= 0.75f) {
                    D_00389650.fine++;
                } else if (h >= 0.5f) {
                    D_00389650.caution++;
                } else if (h >= 0.25f) {
                    D_00389650.caution++;
                } else {
                    D_00389650.danger++;
                }
            }
        }
    }
    if (func_001AF4D0() == 1) {
        D_0048BF60.unk1D = 0;
    }
}
#endif

/* A start point for the players (room data). */
typedef struct {
    s32 x;              /* 0x00 */
    s32 z;              /* 0x04 */
    s32 angle;          /* 0x08 */
    s32 unkC[2];
    s32 y;              /* 0x14 */
    s32 unk18[2];
} StartPoint;           /* 0x20 */

/* (D_0048AC10 + 0x280: per player, whether it was placed and on which start point) */
typedef struct {
    u8 placed;
    u8 unk1;
    u8 point;
} PlayerPlace;

typedef struct {
    u8 unk0[0x280];
    PlayerPlace place[8];
} ScenePlaces;

extern s32 D_0023BE10;          /* start points */
extern StartPoint D_00489C10[];
void func_0018D630(void *dst, void *src, s32 size);

/* Takes the room's start points from f and puts each player not yet placed (and not in one of
   the 0x5E0 states) on its own. */
void func_00631290(s32 *f);
#ifdef NON_MATCHING   /* two base registers swapped */
void func_00631290(s32 *f) {
    DrawObjFull *p;
    StartPoint *s;
    u8 i;
    u32 n;

    D_0023BE10 = f[0];
    func_0018D630(D_00489C10, f + 1, D_0023BE10 * sizeof(StartPoint));
    n = D_0023BE14;
    for (i = 0; i < n; i++) {
        p = &D_00476DD0[i];
        if (p->active != 0 && ((ScenePlaces *)&D_0048AC10)->place[i].placed == 0 &&
            !(p->unkBA0 & GAME(0x5E0, 0x1F0))) {
            s = &D_00489C10[((ScenePlaces *)&D_0048AC10)->place[i].point];
            p->unk38[0] = s->x;
            p->unk38[1] = s->y;
            p->unk38[2] = s->z;
            p->unk90 = 0;
            p->unk92 = s->angle;
            p->unk94 = 0;
            ((ScenePlaces *)&D_0048AC10)->place[i].placed = 1;
            p->unkBA4 |= 1;
        }
    }
}
#endif

s32 func_00584CF0(u16 room);

void func_006B9CC0(u16 scenario) {
    func_00584CF0(scenario);
}

void func_006B9A20(void *m);

/* Marks on the map each item of a room that lies about with nobody's name on it; how many. */
s32 func_00584CF0(u16 room);
#ifdef NON_MATCHING   /* first draft */
s32 func_00584CF0(u16 room) {
    extern u8 D_003967D0[][0x3C];
    struct {
        s8 kind;
        u8 slot;
        u16 room;
        s16 x;
        s16 z;
    } m;
    s32 i;
    s32 n = 0;
    u8 *it;

    for (i = 0; i < 0x100; i++) {
        it = D_003967D0[i];
        if (it[0] != 0 && FIELD(it, u16, 0x28) == 0 && (FIELD(it, s32, 0x18) & 1) && it[1] == room) {
            m.kind = 5;
            m.slot = it[2];
            m.room = it[1];
            m.x = (s32)FIELD(it, f32, 8);
            m.z = (s32)FIELD(it, f32, 0x10);
            func_006B9A20(&m);
            n = (s8)(n + 1);
        }
    }
    return n;
}
#endif

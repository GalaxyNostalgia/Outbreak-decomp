#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"

/* State 2: playing. */

extern u32 D_003064D0;          /* buttons pressed this frame */
extern u32 D_00306500;          /* buttons held */
extern s16 D_0023BB98;
extern s16 D_0023BB94;
extern DrawObjFull D_00476DD0[];
extern u8 D_002F88D0[];
#ifdef PLATFORM_PC
#include "mapmenu.h"
extern u8 D_00389740[0x10];     /* [5]: a step of an item's action */
void func_001AFC60(DrawObjFull *p);
#endif
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001B6980(s32 flag);

void func_006AE930(void);
void func_006AC8A0(void);
void func_001B3960(void);
void func_001B8F00(void);
void func_0058A910(void);

void func_005CDAD0(void) {
    func_006AE930();
    func_006AC8A0();
    func_001B3960();
    func_001B8F00();
    func_0058A910();
}

/* Whether the map can't be opened now. */
s32 func_005CDB10(s32 unused) {
    if (FIELD(&D_0048BF60, u8, 0xC7) != 0) {
        return 0;
    }
    if (FIELD(&D_0048BF60, s8, 0xA7) != 0) {
        return 1;
    }
    if (FIELD(&D_0048BF60, u8, 0xBD) != 0) {
        return 1;
    }
    if (FIELD(&D_0048BF60, u8, 0xB9) & 1) {
        return 1;
    }
    return D_00476DD0[0].unk54F == 0x43;
}

s32 func_005CDFA0(void) {
    return D_0048BF60.unk28;
}

s32 func_005CDFB0(void) {
    return FIELD(&D_0048BF60, s8, 0xA6);
}

/* The play time (frames at 60 a second, twice as fast with Options.unkC). */
void func_005CDFC0(void) {
    GameState *g = &D_0048BF60;
    u8 n;

    if (D_00306590.unkC != 0) {
        n = 2;
    } else {
        n = 1;
    }
    g->timeF += n;
    if (g->timeF >= 60) {
        g->timeF -= 60;
        g->timeS = (g->timeS + 1) % 60;
        if (g->timeS == 0) {
            g->timeM = (g->timeM + 1) % 60;
            if (g->timeM == 0) {
                g->timeH = (g->timeH + 1) % 100;
            }
        }
    }
}

void func_0064FAD0(void);
void func_00341A70(void);
void func_0065A9E0();      /* (its argument, a hint for func_0065A8C0, is left over here) */
void func_0034B260(void);
void func_006A3B60(void);
void func_006383E0(void);
void func_00651340(void);
void func_006897A0(void);
void func_006BC030(void);
void func_005A9D20(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void func_00638850(void);
void func_00651660(void);
void func_005ABAC0(void);
void func_005ABB40(void);
void func_005ABB80(void);
void func_0058E420(void);
void func_0058E7B0(void);
void func_00588C30(void);
void func_005A78C0(void);
void func_00560AF0(void);
void func_00551FF0(void);
void func_005437C0(void);
void func_006206C0(void);
void func_00543CA0(void);
void func_006AC510(void);
void func_001B7F70(void);
void func_00685AA0(void);
void func_0067C6E0(void);
void func_00602160(void);
void func_005A9DB0(void);
void func_0064F8C0(void);
void func_0064FE20(void);
void func_005D3010(void);

/* A frame of the game. */
void func_005CDE40(void) {
    func_0064FAD0();
    func_00341A70();
#ifdef PLATFORM_PC
    func_0065A9E0(0);
#else
    func_0065A9E0();
#endif
    if (func_005CDFA0() != 0) {
        func_0034B260();
        return;
    }
    func_006A3B60();
    func_006383E0();
    func_00651340();
    func_006897A0();
    func_006BC030();
    func_005A9D20();
    func_00346810();
    func_00346900();
    func_00346990();
    func_00638850();
    func_00651660();
    func_005ABAC0();
    func_005ABB40();
    func_005ABB80();
    func_0058E420();
    func_00588C30();
    func_005A78C0();
    func_00560AF0();
    func_00551FF0();
    func_005437C0();
    func_006206C0();
    func_00543CA0();
    func_006AC510();
    func_001B7F70();
    func_00685AA0();
    if (D_0023BB94 == 0) {
        func_0067C6E0();
        func_00602160();
        func_005A9DB0();
        func_0064F8C0();
        func_0064FE20();
        func_005D3010();
        func_0034B260();
    }
}

void func_006AE420(s32 a, u8 player);
void func_001AEC00(void);
void func_001B9140(s32 a);
void func_005CE710(s8 state);
void func_00650050(void);
void func_001AD470(void);
void func_001AC210(void);
void func_001AEE30(void);

/* State 2: playing (or the map, while unkC4). */
void func_005CDB90(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005CDB90(void) {
#ifdef PLATFORM_PC   /* as after a typewriter */
    if (pc_quick_leave()) {
        func_005CDAD0();
        func_001AD470();
        func_001AC210();
        func_001AEC00();
        func_001B9140(3);
        func_005CE710(0xF);
        return;
    }
#endif
    if (D_0048BF60.unkC4 != 0) {
        func_006AE420(4, D_0048BF60.unk1D);
        func_006AC510();
        if (FIELD(&D_0048BF60, u8, 0xC7) == 2) {
            func_005CDAD0();
            func_001AEC00();
            func_001B9140(3);
            func_005CE710(0xF);
            return;
        }
        goto map;
    }
#ifdef PLATFORM_PC   /* The options window shows the third-person camera while one sets it. */
    if (D_0048BF60.unkC4 == 0 && D_00720BE0.open == 0 && pc_camera_preview()) {
        func_001AFC60(&D_00476DD0[D_0048BF60.unk1D]);
        func_0058E7B0();
        return;
    }
#endif
#ifdef PLATFORM_PC   /* The item page and the map stop the game too, but not what our player does with an item. */
    if (pc_pages_pause() && (D_00720BE0.open == 1 || D_00720BE0.open == 2) && D_00389740[5] == 0
        && D_00476DD0[D_0048BF60.unk1D].act[0] == 1 && D_00476DD0[D_0048BF60.unk1D].act[1] < 12) {
        func_001AFC60(&D_00476DD0[D_0048BF60.unk1D]);   /* (the button that closes a page isn't news to him afterwards) */
        func_006AC510();
        goto map;
    }
#endif
    func_005CDE40();
    if (func_005CDFA0() != 0) {
        func_00650050();
        func_005CDAD0();
        func_005CE710(4);
        return;
    }
    if (func_005CDFB0() != 0) {
        func_005CDAD0();
        func_001AD470();
        func_001AC210();
        func_001AEE30();
        func_005CE710(0xC);
        return;
    }
    func_005CDFC0();
    D_0048BF60.unk18++;
    if (D_00306590.unk18 != 0) {
        func_006AE930();
        func_006AC8A0();
        D_0048BF60.unk2B = 1;
        func_005CE710(3);
        if (func_001AF4D0() == 0) {
            if (FIELD(&D_00306590, u8, 0xB7) != 0) {
                D_0048BF60.unk18 += 150;
            } else {
                D_0048BF60.unk18 += 360;
            }
        }
    }
    if (func_001B6980(0x52) != 0 && (D_00306500 & 0x100)) {
        D_0048BF60.unk29 = 1;
    }
    if (D_0048BF60.unk29 != 0) {
        D_0048BF60.unk2B = 1;
        FIELD(&D_0048BF60, s8, 0xA6) = 1;
        func_005CDAD0();
        func_001AEE30();
        func_005CE710(0xC);
        return;
    }
map:
    if (func_001AF500() != 1 && D_0023BB98 == 0) {
        if (FIELD(&D_0048BF60, u8, 0xC7) == 1) {
            D_0048BF60.unkC4 = 1;
        } else if (func_005CDB10(1) == 0) {
            if (D_003064D0 & 0x4000) {
                if (D_0048BF60.unkC4 != 0) {
                    func_006AE930();
                }
                D_0048BF60.unkC4 ^= 1;
            }
        } else {
            if (D_0048BF60.unkC4 != 0) {
                func_006AE930();
            }
            D_0048BF60.unkC4 = 0;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00306647;
extern u8 F2_D_00491371;
void F2_func_005CED80(void);
void func_001AE8E0(s32 i);

void func_005CDB90(void) {
    DrawObjFull *var_s0;
    s32 var_s1;

    s32 var_v0;

    D_0048BF60.unk2A = 0;
    F2_D_00491371 = D_0048BF60.unkC4;
    if ((D_0048BF60.unkA7 == 1) && (D_0048BF60.unkA6 == 1)) {
        func_001AE8E0(0);
        D_0048BF60.unk2A = 1;
        func_001AE8E0(0);
        func_005CDAD0();
        func_001AD470();
        func_001AC210();
        func_001AEC00();
        func_005CE710(0xC);
        return;
    }
    if (D_0048BF60.unkC4 != 0) {
        var_s1 = 0;
        var_s0 = D_00476DD0;
        do {
            func_001AFC60(var_s0);
            var_s1 += 1;
            var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
        } while (var_s1 < 8);
        func_006AE420(4, D_0048BF60.unk1D);
        func_006AC510();
        if ((func_001AF500() != 1) && (D_0023BB98 == 0) && (F2_D_00491371 != D_0048BF60.unkC4)) {
            return;
        }
        F2_func_005CED80();
        return;
    }
 #ifdef PLATFORM_PC
    if (D_00720BE0.open == 0 && pc_camera_preview()) {         /* the options window shows the third-person camera while one sets it */
        func_001AFC60(&D_00476DD0[D_0048BF60.unk1D]);
        func_0058E7B0();
        return;
    }
    /* the item page and the map stop the game too, but not what our player does with an item */
    if (pc_pages_pause() && (D_00720BE0.open == 1 || D_00720BE0.open == 2) && D_00389740[5] == 0
        && D_00476DD0[D_0048BF60.unk1D].act[0] == 1 && D_00476DD0[D_0048BF60.unk1D].act[1] < 12) {
        func_001AFC60(&D_00476DD0[D_0048BF60.unk1D]);
        func_006AC510();
        F2_func_005CED80();
        return;
    }
 #endif
    func_005CDE40();
    if (func_005CDFA0() == 0) {
        if (func_005CDFB0() == 0) {
            func_005CDFC0();
            D_0048BF60.unk18 += 1;
            FIELD(&D_0048BF60, s32, 0xC8) += 1;
            if (D_00306590.unk18 != 0) {
                func_006AE930();
                func_006AC8A0();
                D_0048BF60.unk2B = 1;
                func_005CE710(3);
                if (func_001AF500() == 1) {
                    if (D_00306647 != 0) {
                        var_v0 = FIELD(&D_0048BF60, s32, 0xC8) + 0x96;
                        D_0048BF60.unk18 += 0x96;
                    } else {
                        var_v0 = FIELD(&D_0048BF60, s32, 0xC8) + 0x168;
                        D_0048BF60.unk18 += 0x168;
                    }
                    FIELD(&D_0048BF60.unkC7[1], s32, 0) = var_v0;
                }
            }
            if (D_0048BF60.unk29 == 0) {
                F2_func_005CED80();
                return;
            }
            func_001AE8E0(0);
            D_0048BF60.unk2B = 1;
            D_0048BF60.unkA6 = 1;
            func_005CDAD0();
            func_001AD470();
            func_001AC210();
            func_001AEC00();
            func_005CE710(0xC);
            return;
        }
        func_001AE8E0(0);
        func_005CDAD0();
        func_001AD470();
        func_001AC210();
        func_001AEC00();
        func_005CE710(0xC);
        return;
    }
    func_001AE8E0(0);
    func_00650050();
    func_005CDAD0();
    func_005CE710(4);
}
#endif
#endif

void func_005BAB70(void);
void func_005BAC20(void);
void func_0034EBC0(void);
void func_00345480(void);
void func_0034F050(void);
s32 func_001B9C30(s16 frames, u32 color);
void func_00341AB0(void);
void func_001B2C90(void);

/* State 8: back in the room (after a movie, say). */
#ifndef VERSION_F2
void func_005CDA50(void) {
    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    func_005BAB70();
    func_0034EBC0();
    D_002F88D0[0] = 0;
    func_005BAC20();
    D_0048BF60.unk64 = 0;
    func_00345480();
    func_0034F050();
    func_001B9C30(0x10, 0xFF000000);
    func_005CE710(2);
    func_00341AB0();
    func_001B2C90();
    D_00306590.unk10[2] = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_002F88B0[0x30];
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_002F88B8;
extern u8 D_002F88BC;
extern u16 D_002F88C0;
extern u8 D_002FAF7D;
extern u8 D_0048AEA5[];
extern u8 F2_D_00308072;
extern u8 F2_D_00308074;
extern u8 F2_D_00308075;
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
s32 func_0034B080(s32 x);

void func_005CDA50(void) {
    DrawObjFull *var_a5;
    s32 var_a4;
    u8 *temp_a3;

    u8 *temp_v1;

    D_00306590.unk10[2] = 1;
    D_0048BF60.unk64 = 1;
    *D_0048AEA5 = D_002FAF7D;
    func_005BAB70();
    func_0034EBC0();
    *D_002F88D0 = 0;
    func_005BAC20();
    D_0048BF60.unk64 = 0;
    func_00345480();
    func_0034F050();
    func_001B9C30(0x10, 0xFF000000);
    func_005CE710(2);
    func_00341AB0();
    func_001B2C90();
    D_00306590.unk10[2] = 0;
    var_a4 = 1;
    F2_D_00308074 = 1;
    var_a5 = (DrawObjFull *)((u8 *)D_00476DD0 + 0x1100);
    F2_D_00308072 = D_0048BF60.unkBA;
    *D_002F88B3 = (u8)D_00306590.unk1A;
    D_002F88B8 = D_00476DD0->unkB98;
    D_002F88BC = D_00476DD0->costume;
    D_002F88C0 = D_00476DD0->unkBB4;
    do {
        temp_a3 = &D_002F88B0[var_a4];
        temp_v1 = D_002F88B0 + (var_a4 * 2);
        var_a4 += 1;
        FIELD(temp_a3, u8, 0x18) = (u8)var_a5->unkB98;
        FIELD(temp_a3, u8, 0x1A) = (u8)var_a5->costume;
        FIELD(temp_v1, u16, 0x1C) = (u16)var_a5->unkBB4;
        var_a5 = (DrawObjFull *)((u8 *)var_a5 + 0x1100);
    } while (var_a4 < 4);
    F2_D_00308075 = (u8)D_0048BF60.unkBF - 1;
    *D_002F88B6 = func_0034B080(D_00306590.unk1A & 0xFFFF);
    D_00306590.unkB = 1;
    F2_func_00351EF0();
    F2_func_001C6940();
}
#endif

void func_00341B20(void);

/* State 5. */
#ifdef VERSION_F2
void F2_func_00344C40(void);
#endif
void func_005CE740(void) {
    GameState *g = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        if (D_0048BF60.unk29 != 0) {
            D_0048BF60.unk29 = 0;
        }
#ifdef VERSION_F2
        F2_func_00344C40();
#else
        func_00341B20();
#endif
        g->step++;
    case 1:
        g->step++;
    case 2:
        func_00341AB0();
        func_005CE710(7);
        break;
    }
}

void func_001BA7A0(s32 a);
void func_001AD680(s32 stream, s32 a, s32 frames);
s32 func_001AF510(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);

/* Once a frame: the game over count-down (state in unkAA, timer unkAB). */
void func_005D3010(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005D3010(void) {
    u8 msg[6];

    if (D_0023BB98 != 0) {
        return;
    }
    switch (FIELD(&D_0048BF60, s8, 0xAA)) {
    case 0:
        if (FIELD(&D_0048BF60, s8, 0xA7) == 0) {
            break;
        }
        FIELD(&D_0048BF60, s8, 0xAA)++;
    case 1:
        func_001BA7A0(5);
        func_001AD680(0, 0, 0xA);
        func_001AD680(1, 0, 0xA);
        FIELD(&D_0048BF60, s8, 0xAA)++;
        FIELD(&D_0048BF60, s8, 0xAB) = 0x50;
        break;
    case 2:
        if (--FIELD(&D_0048BF60, s8, 0xAB) <= 0) {
            FIELD(&D_0048BF60, s8, 0xA6) = 1;
            if (func_001AF510() == 1) {
                msg[0] = 4;
                msg[1] = 6;
                msg[2] = 0;
                msg[3] = 0;
                msg[5] = 0;
                msg[4] = D_0048BF60.unk1D;
                func_001AF000(6, msg, 0, 4);
                return;
            }
            FIELD(&D_0048BF60, u8, 0xB6) |= 1 << D_0048BF60.unk1D;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005D3010(void) {
    u8 frame[0x30];

    u8 temp_v1;

    if (D_0023BB98 == 0) {
        switch ((s8)D_0048BF60.unkA8[2]) {
        case 0:
            if (D_0048BF60.unkA7 != 0) {
                D_0048BF60.unkA8[2] = (s8)D_0048BF60.unkA8[2] + 1;
            case 1:
                func_001BA7A0(5);
                func_001AD680(0, 0, 0xA);
                func_001AD680(0, 0, 0xA);
                D_0048BF60.unkA8[2] = (s8)D_0048BF60.unkA8[2] + 1;
                D_0048BF60.unkA8[3] = 0x50;
                return;
            }
            break;
        case 2:
            temp_v1 = (s8)D_0048BF60.unkA8[3] - 1;
            D_0048BF60.unkA8[3] = temp_v1;
            if ((s8)(s64)temp_v1 <= 0) {
                D_0048BF60.unkA6 = 1;
                if (func_001AF510() == 1) {
                    FIELD(frame, s8, 0x28) = 4;
                    FIELD(frame, s8, 0x29) = 6;
                    FIELD(frame, s8, 0x2A) = 0;
                    FIELD(frame, s8, 0x2B) = 0;
                    FIELD(frame, s8, 0x2D) = 0;
                    FIELD(frame, u8, 0x2C) = D_0048BF60.unk1D;
                    func_001AF000(6, (frame + 0x28), 0, 4);
                    return;
                }
                D_0048BF60.unkB6 |= (1 << D_0048BF60.unk1D) & 0xFF;
            }
            break;
        }
    }
}
#endif
#endif

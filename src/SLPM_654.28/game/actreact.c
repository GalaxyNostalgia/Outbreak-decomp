#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "actions.h"

/* GAME.BIN: what a character does when something in the room (a door, a switch, a script's job) asks
   for it (unkAD5, set by func_00540CC0; D_006DDA80 lists these by that number): mostly an action's
   start, told to the others (func_0064C620). */

extern u8 D_0048AEA8[];
void func_005F4C20(DrawObjFull *o);
void func_0062ED10(DrawObjFull *o, s32 a);
void func_0064C620(DrawObjFull *o, s32 kind);

/* 0x1 */
void func_005F4C70(DrawObjFull *o) {
    o->unkBD0 = 1;
    GO_ON(o, 0);
    func_0064C620(o, 1);
}

/* 0x2 */
void func_005F4CC0(DrawObjFull *o) {
    GO_ON(o, 0x1D);
    func_0064C620(o, 3);
}

/* 0x3 */
void func_005F4D10(DrawObjFull *o) {
    GO_ON(o, 0x1A);
    func_0064C620(o, 3);
}

/* 0x4 */
void func_005F4F90(DrawObjFull *o) {
    GO_ON(o, 0x6B);
    func_0064C620(o, 3);
}

/* 0x5 */
void func_005F4D60(DrawObjFull *o) {
    o->unkBD0 = 1;
    D_0048AEA8[0] = 1;
}

/* 0x6 */
void func_005F4D80(DrawObjFull *o) {
    GO_ON(o, 0x2E);
    o->act[3] = 0;
    o->unkBD0 = 1;
}

/* 0x7 */
void func_005F4DD0(DrawObjFull *o) {
    GO_ON(o, 0x2E);
    o->act[3] = 1;
    o->unkBD0 = 1;
}

/* 0x8 */
void func_005F4E20(DrawObjFull *o) {
    GO_ON(o, 0x2E);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* 0x9 */
void func_005F4E70(DrawObjFull *o) {
    GO_ON(o, 0x2E);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* 0xA */
void func_005F4EC0(DrawObjFull *o) {
    GO_ON(o, 0x2E);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* 0xB */
void func_0054E770(DrawObjFull *o) {
    GO_ON(o, 0xDB);
}

/* 0xC */
void func_0054E6A0(DrawObjFull *o) {
    o->unkCDD = 0x7F;
    func_0062ED10(o, 1);
    o->unkC = 0x3C;
    GO_ON(o, 0xD7);
}

/* 0xD */
void func_005F4F10(DrawObjFull *o) {
    u8 k;

    switch (o->unkAD5) {
    case 0xD:
        k = 0x71;
        break;
    case 0xE:
        k = 0x72;
        break;
    }
    GO_ON(o, k);
    func_0064C620(o, 3);
}

/* 0xF */
void func_005F5050(DrawObjFull *o) {
    GO_ON(o, 0x70);
}

/* 0x10 */
void func_005F5000(DrawObjFull *o) {
    func_005F4C20(o);
    GO_ON(o, 0x6F);
}

/* 0x11 */
void func_005F4FE0(DrawObjFull *o) {
    GO_ON(o, 0x6C);
}

/* 0x12 */
void func_005F5110(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        GO_ON(o, 0x8C);
        break;
    default:
        GO_ON(o, 0x8D);
        break;
    }
}

/* 0x13 */
void func_00558830(DrawObjFull *o) {
    GO_ON(o, 0xBE);
    func_0064C620(o, 3);
}

/* 0x14 */
void func_00558880(DrawObjFull *o) {
    GO_ON(o, 0xC2);
    func_0064C620(o, 3);
}

/* 0x15 */
void func_005588D0(DrawObjFull *o) {
    GO_ON(o, 0xC3);
    func_0064C620(o, 3);
}

/* 0x16 */
void func_0054E790(DrawObjFull *o) {
    GO_ON(o, 0xDC);
    func_0064C620(o, 3);
}

/* 0x17 */
void func_0054E700(DrawObjFull *o) {
    GO_ON(o, 0xD9);
}

/* 0x18 */
void func_0068F5E0(DrawObjFull *o) {
    GO_ON(o, 0x12);
    func_0064C620(o, 3);
}

/* 0x19 */
#ifndef VERSION_F2
void func_0054E7E0(DrawObjFull *o) {
    GO_ON(o, 0xDF);
    func_0064C620(o, 3);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0054E7E0(DrawObjFull *o) {
    o->act[0] = 1;
    o->act[1] = 0xDF;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    o->act[3] = 1;
    func_0064C620(o, 3);
}
#endif

/* 0x1A */
void func_005573E0(DrawObjFull *o) {
    GO_ON(o, 0xCF);
    func_0064C620(o, 3);
}

/* 0x1B */
void func_00557430(DrawObjFull *o) {
    GO_ON(o, 0xCE);
    func_0064C620(o, 3);
}

/* 0x1C */
void func_005F5070(DrawObjFull *o) {
    if ((o->unk54F == 0x2B) && (o->act[1] == 0x6D)) {
        GO_ON(o, 0xE0);
    }
}

/* 0x1D */
void func_005F50C0(DrawObjFull *o) {
    GO_ON(o, 0x61);
    func_0064C620(o, 3);
}

/* 0x1E */
void func_005F51A0(DrawObjFull *o) {
    GO_ON(o, 0x39);
    func_0064C620(o, 3);
}

/* 0x1F */
void func_005F51F0(DrawObjFull *o) {
    GO_ON(o, 0x7F);
    func_0064C620(o, 3);
}

/* 0x20 */
void func_005F5240(DrawObjFull *o) {
    GO_ON(o, 0x80);
}

/* 0x21 */
void func_0068F630(DrawObjFull *o) {
    o->act[0] = 3;
    o->act[1] = 0x13;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
    func_0064C620(o, 3);
}

/* 0x22 */
void func_006D4A80(DrawObjFull *o) {
    GO_ON(o, 0xE1);
    func_0064C620(o, 3);
}

/* 0x23 */
void func_0054E720(DrawObjFull *o) {
    GO_ON(o, 0xDA);
    func_0064C620(o, 3);
}

/* 0x24 */
void func_005F5260(DrawObjFull *o) {
    o->unkBA0 |= GAME(0x200000, 0x1000);
}

/* 0x25 */
void func_005F5280(DrawObjFull *o) {
    o->unkBA0 &= ~GAME(0xA8, 0x68);
    o->unkBA0 |= GAME(0x18, 0x8);
    o->unkB9C = 3;
    o->unkB9B = 3;
    o->unk544 = 0;
    TAKE_STOP_IN(o, 0.0f);
    func_0064C620(o, 1);
}

/* 0x27 */
void func_005F53B0(DrawObjFull *o) {
    GO_ON(o, 0);
    func_0064C620(o, 1);
}

/* 0x28 */
void func_005F5400(DrawObjFull *o) {
    o->unkBA0 |= GAME(0x200000, 0x1000);
    o->unkBD0 = 1;
}

/* 0x29 */
void func_005F5420(DrawObjFull *o) {
    GO_ON(o, 0);
    o->unkBA0 |= GAME(0x200000, 0x1000);
    o->unkBD0 = 1;
    func_0064C620(o, 1);
}

/* 0x2A */
void func_00558800(DrawObjFull *o) {
    o->unkCDD = 0x3C;
    GO_ON(o, 0xB9);
}

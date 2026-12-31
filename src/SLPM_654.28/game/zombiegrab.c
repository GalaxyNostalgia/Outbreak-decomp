#include "zombie.h"

/* GAME.BIN: the zombies' attacks from close by (the rest of D_006E4AB0; see zombieattack.c): 3 to 6
   they reach out while they walk, turn after them or from the floor, 9 and 0xC they look for the next one. */

#ifndef VERSION_F2
void func_0066BF20(Thing *t) {
    t->act[2]++;
    HURT(t) &= 0xFE;
    func_00678E60(t, 0x3C, 0);
    t->unk10 = t->unkBD8 + t->rot[1];
    t->unkC94 &= ~0x20;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066BF20(Thing *t) {
    t->act[2] += 1;
    t->parts[0x21] &= 0xFE;
    func_00678E60(t, 0x19, 0);
    t->unk10 = t->unkBD8 + t->rot[1];
    t->unkC94 &= ~0x20;
}
#endif

void func_0066BF90(Thing *t) {
    t->unkC82 = 1;
    if (func_00679E60(t, t->unk10 - t->rot[1], 0x800)) {
        t->act[2]++;
    }
}

void func_0066BFF0(Thing *t) {
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][2]) > 0) {
        func_0067AB10(t);
    }
}

void func_0066C070(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x3D, 0);
    t->unkB1E = 0;
    HURT(t) &= 0xFE;
    t->unkC94 &= ~0x20;
}

void func_0066C0D0(Thing *t) {
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][2]) > 0) {
        func_0067AB10(t);
        return;
    }
    if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
        func_001B79B0(t, 0xE, 0);
        if (t->unkB1F == 0) {
            func_00678180(t, 2, 0);
            return;
        }
        func_00678180(t, 2, 1);
    }
}

#ifndef VERSION_F2
void func_0066C1B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, 0x47, 0);
    t->unkB1E = 0;
    HURT(t) &= 0xFE;
    t->unkC94 &= ~0x20;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 F2_D_00249DC8[];

void func_0066C1B0(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_00249DC8[t->act[2]])(t);
}
#endif

#ifndef VERSION_F2
void func_0066C210(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        func_00677260(t);
        return;
    }
    if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
        func_00678180(t, 2, 2);
        func_001B79B0(t, 0xE, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066C210(Thing *t) {
    if (((s8)(func_0055C030(t, 1.0f))) > 0) {
        func_00677260(t);
        return;
    }
    if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
        func_00678180(t, 2, 2);
        t->unkC94 |= 0x2000;
        func_001B79B0(t, 0xE, 0);
    }
}
#endif

#ifndef VERSION_F2
void func_0066C2C0(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x3D, 0);
    }
    t->unkB1E = 0;
    HURT(t) &= 0xFE;
    t->unkC37 = 1;
    t->unkC94 &= ~0x20;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066C2C0(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2] += 1;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1C, 0);
    }
    t->unkB1E = 0;
    t->parts[0x21] &= 0xFE;
    t->unkC37 = 1;
    t->unkC94 &= ~0x20;
}
#endif

void func_0066C370(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, GAME(0x72, 0x41), 0);
    }
}

void func_0066C3E0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (!(t->layers[0].unk0 < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, GAME(0x3D, 0x1C), 0);
    }
}

#ifndef VERSION_F2
void func_0066C450(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        func_00678180(t, 1, 6);
        return;
    }
    if (t->unkB1E == 1) {
        if (func_00579C10(t) != 0) {
            func_001B79B0(t, 0xE, 0);
            if (t->unkB1F == 0) {
                func_00678180(t, 2, 0);
            } else {
                func_00678180(t, 2, 1);
            }
        }
    } else if (func_00679E60(t, t->unk10 - t->rot[1], 0x800)) {
        t->act[2]++;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066C450(Thing *t) {
    if (t->unkB1E == 1) {
        if (func_00579C10(t) != 0) {
            func_001B79B0(t, 0xE, 0);
            t->unkC82 = 1;
            t->unkC94 |= 0x2000;
            if (t->unkB1F == 0) {
                func_00678180(t, 2, 0);
            } else {
                func_00678180(t, 2, 1);
            }
        }
        func_0055C030(t, 1.0f);
        return;
    }
    if (((s8)(func_0055C030(t, 1.0f))) > 0) {
        func_00678180(t, 1, 6);
        return;
    }
    if (func_00679E60(t, (s16)((s16)((t->unk10 - t->rot[1]))), 0x800) != 0) {
        t->act[2] += 1;
    }
}
#endif

void func_0066C540(Thing *t) {
    if (func_0055C030(t, D_006F4DC0[t->unkBA1][2]) > 0) {
        func_0067AB10(t);
        return;
    }
    if ((t->unkB1E == 1) && (func_00579C10(t) != 0)) {
        func_001B79B0(t, 0xE, 0);
        if (t->unkB1F == 0) {
            func_00678180(t, 2, 0);
            return;
        }
        func_00678180(t, 2, 1);
    }
}

#ifndef VERSION_F2
void func_0066D150(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x6D, 0);
    }
    HURT(t) &= 0xFE;
    t->unkC94 &= ~0x20;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066D150(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2] += 1;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1A, 0);
    }
    t->parts[0x21] &= 0xFE;
    t->unkC94 &= ~0x20;
}
#endif

void func_0066D1F0(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, GAME(0x72, 0x41), 0);
    }
}

void func_0066D260(Thing *t) {
    func_0055C030(t, 1.0f);
    if (!(t->layers[0].unk0 < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, GAME(0x6D, 0x1A), 0);
    }
}

void func_0066D2D0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (func_00679E60(t, t->unk10 - t->rot[1], 0x800)) {
        t->act[2]++;
    }
}

void func_0066D330(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        HURT(t) |= 1;
        func_0067AB10(t);
    }
}

#ifndef VERSION_F2
void func_0066D610(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x73, 0);
    }
    HURT(t) &= 0xFE;
    t->unkC94 &= ~0x20;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066D610(Thing *t) {
    t->unk10 = t->unkBD8 + t->rot[1];
    if ((t->unkBD8 >= 0x5000) || (t->unkBD8 < -0x4FFF)) {
        t->act[2] += 1;
        func_00678E60(t, 0x40, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x1B, 0);
    }
    t->parts[0x21] &= 0xFE;
    t->unkC94 &= ~0x20;
}
#endif

void func_0066D6B0(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += -0x8000;
        func_00679370(t, GAME(0x72, 0x41), 0);
    }
}

void func_0066D720(Thing *t) {
    func_0055C030(t, 1.0f);
    if (!(t->layers[0].unk0 < 12.0f)) {
        t->act[2]++;
        func_00678E60(t, GAME(0x73, 0x1B), 0);
    }
}

void func_0066D790(Thing *t) {
    func_0055C030(t, 1.5f);
    if (func_00679E60(t, t->unk10 - t->rot[1], 0x800)) {
        t->act[2]++;
    }
}

void func_0066D7F0(Thing *t) {
    if (func_0055C030(t, 1.5f) > 0) {
        HURT(t) |= 1;
        func_0067AB10(t);
    }
}

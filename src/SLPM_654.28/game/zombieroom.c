#include "zombie.h"

/* GAME.BIN: zombies that aren't up yet or are on their way: down and getting up (action 4), waiting
   behind something until the room's script or a door lets them go (5 and 6), and going from room to room through
   the doors (7 and 10). */

#ifndef VERSION_F2
void func_0066E5F0(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A030[t->set].unk45 &= ~8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x33, 0);
        } else {
            func_00679370(t, 0x33, 0);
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
            func_00678180(t, 4, 3);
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
            func_00678180(t, 4, 3);
            func_0055C030(t, 0.0f);
        } else if (func_0055C030(t, 1.0f) == 1) {
            t->act[2] = 1;
            t->unkC = (rnd() % 120 + 60) / D_0023BF7C;
        }
        break;
    case 3:
        if (func_0060EF30(t) != 0 && D_00386310[t->set] == 0xFF) {
            D_0071A030[t->set].unk45 = 0;
            t->hp = D_0071A030[t->set].maxHp;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[0] = 4;
            t->act[1] = 3;
            t->act[2] = 0;
            func_006782F0(t);
            func_0067A370(t, 3);
        }
        func_0055C030(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = func_00603260(t, t->unkC2A);
        t->unkC = (rnd() % 120 + 60) / D_0023BF7C;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A04E[];
extern u8 D_0071A075[];
void func_00679960(Thing *t, s8 n, s32 a2);

void func_0066E5F0(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x13, 0);
        } else {
            func_00679370(t, 0x13, 0);
        }
        func_0055C4E0(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
            return;
        }
        break;
    case 1:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if ((func_0060EF30(t) != 0) && (t->unkE < 0)) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            func_00678180(t, 4, 3);
        } else {
            t->unkC--;
            if (((s16)(t->unkC)) < 0) {
                t->act[2] = 2;
            }
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (((s8)(func_0055C030(t, 1.0f))) == 1) {
            t->act[2] = 1;
            t->unkC = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C);
        }
        if ((func_0060EF30(t) != 0) && (t->unkE < 0)) {
            FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
            func_00678180(t, 4, 3);
            func_0055C030(t, 0.0f);
        }
        break;
    case 3:
        if (func_0060EF30(t) != 0) {
            if (D_00386310[t->set] == 0xFF) {
                FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
                t->hp = FIELD((D_0071A04E + (t->set * 0x60)), s16, 0);
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 3;
                t->act[2] = 0;
                func_006782F0(t);
                func_0067A370(t, 3);
            }
        }
        func_0055C030(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x13, 0);
        t->unkBA3 = 1;
        func_00679960(t, 1, 1);
        t->unkD45 = 2;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = func_00603260(t, t->unkC2A);
        t->unkC = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C);
        func_00678E60(t, 0x13, 0);
        t->unkBA3 = 1;
        func_00679960(t, 1, 1);
        t->unkD45 = 2;
        break;
    }
}
#endif

void func_0066E9A0(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00679370(t, GAME(0x36, 0x14), 0);
        func_0055C030(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            func_00678180(t, 1, 0);
            return;
        }
        if ((t->unkD45 != 0) && !(t->layers[0].unk0 <= GAME(50.0f, 90.0f))) {
            func_00679CE0(t);
        }
        break;
    }
}

void func_0066EB30(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, GAME(0x38, 0x16), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 1, 0);
        }
        break;
    }
}

void func_0066EBE0(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, t->unkBAC[5] + GAME(0x3A, 0x17), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 1, 0);
        }
        break;
    }
}

#ifndef VERSION_F2
void func_0066EC90(Thing *t) {
    f32 s;

    D_0071A030[t->set].unk45 &= ~8;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 5;
        func_00678E60(t, 0x32, 0);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 1:
        t->act[2] = 5;
        func_00678E60(t, 0x33, 0);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 5:
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2]++;
            t->visible = 0;
            t->hp = t->maxHp;
            t->scale[0] = t->scale[1] = t->scale[2] = func_00578820(t);
            *(Vec3 *)t->pos = *(Vec3 *)D_006E3F30[rnd() & 3];
            t->unkC = 2;
        }
        func_0055C030(t, 0.0f);
        break;
    case 6:
        if (--t->unkC < 0) {
            t->visible = 1;
            t->unkBA3 = 0;
            func_00678180(t, 1, 0);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005AF010(Thing *t, s8 n);

void func_0066EC90(Thing *t) {
    f32 *temp_v1;
    f32 temp_f0;

    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 5;
        func_00678E60(t, 0x12, 0);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 1:
        t->act[2] = 5;
        func_00678E60(t, 0x13, 0);
        func_0055C4E0(t);
        func_006050D0(t);
        break;
    case 5:
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2] += 1;
            t->visible = 0;
            t->hp = t->maxHp;
            temp_f0 = func_00578820(t);
            t->scale[2] = temp_f0;
            t->scale[1] = temp_f0;
            t->scale[0] = temp_f0;
            temp_v1 = D_006E3F30[func_001ADEF0(1) & 0xFFFF & 3];
            t->pos[0] = FIELD(temp_v1, f32, 0);
            t->pos[1] = temp_v1[1];
            t->pos[2] = temp_v1[2];
            t->unkC = 2;
        }
        func_0055C030(t, 0.0f);
        break;
    case 6:
        t->unkC--;
        if (((s16)(t->unkC)) < 0) {
            t->visible = 1;
            func_005AF010(t, 3);
            t->unkBA3 = 0;
            func_00678180(t, 1, 0);
        }
        break;
    }
}
#endif

void func_0066EE30(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        func_006050D0(t);
        func_00678E60(t, 0, 0);
        t->pos[0] = D_0071A030[t->set].pos[0];
        t->pos[1] = D_0071A030[t->set].pos[1];
        t->pos[2] = D_0071A030[t->set].pos[2];
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (func_0060EF30(t) != 0) {
            if (D_00386310[t->set] == 0xFF) {
                D_0071A030[t->set].unk45 = 0;
                t->hp = t->maxHp;
                t->visible = 1;
                t->unkC2E = 0;
                func_00678180(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0;
        break;
    }
}

void func_0066EFE0(Thing *t) {
    u8 temp_v0_2;

    u8 temp_v0_3;

    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        func_00678E60(t, GAME(0x33, 0x13), 0);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        temp_v0_2 = t->color[0];
        if ((s32)temp_v0_2 < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            func_0067A880(t);
        } else {
            t->color[0] = temp_v0_2 - 8;
        }
        temp_v0_3 = t->color[0];
        t->color[2] = temp_v0_3;
        t->color[1] = temp_v0_3;
        t->color[3] = temp_v0_3;
        func_0055C030(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        func_00678E60(t, GAME(0x33, 0x13), 0);
        break;
    }
}

void func_0066F1E0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x32, 0);
        return;
    }
    func_00679370(t, 0x32, 0);
}

void func_0066F250(Thing *t) {
    if (--t->unkE <= 0) {
        t->act[2]++;
    }
    func_0055C030(t, 0.0f);
}

void func_0066F290(Thing *t) {
    u8 temp_v0;

    u8 temp_v0_2;

    temp_v0 = t->color[0];
    if ((s32)temp_v0 < 8) {
        t->color[0] = 0;
        t->act[2]++;
        t->visible = 0;
        func_0067A880(t);
    } else {
        t->color[0] = temp_v0 - 8;
    }
    temp_v0_2 = t->color[0];
    t->color[2] = temp_v0_2;
    t->color[1] = temp_v0_2;
    t->color[3] = temp_v0_2;
    func_0055C030(t, 0.0f);
}

void func_0066F300(Thing *t) {
    u8 *p;

    t->unk54A |= 1;
    t->visible = 0;
    if (D_00386310[t->set] == 0xFF) {
        p = func_00602EA0(t->scenario, D_0048AEB0[t->scenario], t->unkBAC[9]);
        if (p != NULL) {
            D_0071A030[t->set].unk45 = 0;
            D_0071A030[t->set].unk43 = p[1];
            t->pos[0] = FIELD(p, s32, 4);
            t->pos[1] = FIELD(p, s32, 8);
            t->pos[2] = FIELD(p, s32, 0xC);
            t->rot[1] = FIELD(p, u16, 2);
            t->hp = t->maxHp;
            t->unkD7B = 0;
            t->unkBA5 = 1;
            func_00678180(t, 0xA, p[0]);
        }
    }
}

void func_0066F410(Thing *t) {
    t->act[2] = 2;
    t->visible = 0;
    func_00678E60(t, GAME(0x32, 0x12), 0);
}

void func_0066F4A0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x33, 0);
        return;
    }
    func_00679370(t, 0x33, 0);
}

void func_0066F510(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, GAME(0x36, 0x14), 0);
        func_0055C030(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            func_00678180(t, 1, 0);
            return;
        }
        if ((t->unkD45 != 0) && !(t->layers[0].unk0 <= GAME(50.0f, 90.0f))) {
            func_00679CE0(t);
        }
        break;
    }
}

void func_0066F650(Thing *t) {
    func_00677260(t);
}

void func_0066F660(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, (s32)(s8)func_00679430(t), 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    }
}

void func_0066F7D0(Thing *t) {
    AWAY(t);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A030[t->set].door = D_0071A030[t->set].unk43;
        D_0071A030[t->set].unk3E = D_0071A030[t->set].unk41 % 8;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        break;
    case 1:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 7, GAME(6, 4));
        }
        break;
    }
}

void func_0066F9B0(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
#ifndef VERSION_F2
void func_0066F9B0(Thing *t) {
    AWAY(t);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00551590(1, D_0071A030[t->set].unk43, t);
        t->rot[1] = t->unkAC8;
        *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
        func_00678E60(t, 0x57, 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkAB8 = 0;
            t->unkAB9 = 0;
            func_00551590(1, D_0071A030[t->set].unk43, t);
            t->rot[1] = t->unkAC8;
            *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
            if (t->unkAB8 != 0) {
                switch (t->unkAB9) {
                case 1:
                case 3:
                case 5:
                    func_00678E60(t, 0x5B, 0);
                    func_0055C4E0(t);
                    break;
                case 2:
                case 4:
                case 6:
                    func_00678E60(t, 0x5C, 0);
                    func_0055C4E0(t);
                    break;
                }
            }
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) == 1) {
            t->unk32 = 0;
            func_00676B70(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];

void func_0066F9B0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00551590(1, FIELD((D_0071A073 + (t->set * 0x60)), u8, 0), t);
        t->rot[1] = (s16)t->unkAC8;
        t->pos[0] = t->unkABC[0];
        t->pos[1] = t->unkABC[1];
        t->pos[2] = t->unkABC[2];
        func_00678E60(t, 0x32, 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
            return;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if ((((s16)(t->unkE)) <= 0) && (t->act[2] += 1, t->unkAB8 = 0, t->unkAB9 = 0, func_00551590(1, FIELD((D_0071A073 + (t->set * 0x60)), u8, 0), t), t->rot[1] = (s16)t->unkAC8, t->pos[0] = t->unkABC[0], t->pos[1] = t->unkABC[1], t->pos[2] = t->unkABC[2], (t->unkAB8 != 0))) {
            switch (t->unkAB9) {
            case 1:
            case 3:
            case 5:
                func_00540260(t, t->unkABB);
                func_00678E60(t, 0, 0);
                func_0055C4E0(t);
                return;
            case 2:
            case 4:
            case 6:
                func_00540260(t, t->unkABB);
                func_00678E60(t, 0, 0);
                func_0055C4E0(t);
            }
        }
        break;
    case 3:
        if (((s8)(func_0055C030(t, 1.0f))) == 1) {
            t->unk32 = 0;
            func_00676B70(t);
        }
        break;
    }
}
#endif
#endif

void func_0066FC80(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, GAME(0x33, 0x13), 0);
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
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}

void func_006700A0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBAC[5] == 0) {
            t->unkBA3 = 3;
            func_00678E60(t, GAME(0x3A, 0x17), 0);
            return;
        }
        t->unkBA3 = 4;
        func_00678E60(t, GAME(0x3B, 0x18), 0);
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
            func_00678180(t, 4, 6);
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00670230(Thing *t) {
    AWAY_1(t, 5);
    t->unkC94 |= 0x209;
    AWAY(t);
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 4;
        func_00678E60(t, 0x3B, 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] += -0x8000;
            func_00679370(t, 0, 0);
            func_00676B70(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00670230(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 4;
        func_00678E60(t, 0x18, 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 0);
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
        }
        break;
    case 3:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            t->rot[1] -= 0x8000;
            func_00679370(t, 0, 0);
            func_00676B70(t);
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_006705B0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        t->unkC94 &= ~8;
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00678E60(t, 0x56, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        t->unkC94 &= ~8;
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, 0x24, 0);
            func_0055C4E0(t);
        }
        break;
    case 4:
        t->unkC94 &= ~8;
        if (func_0055C030(t, 1.0f) == 1) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006705B0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC82 = 1;
        func_00679280(t, 0x42, 0, 0.0f);
        func_0055C4E0(t);
        t->pos[2] = (f32)0x24C2;
        break;
    case 1:
        t->unkC82 = 1;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
        }
        break;
    case 2:
        t->unkC82 = 1;
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
        }
        break;
    case 3:
        t->unkC94 &= ~8;
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_00676B70(t);
        }
        break;
    }
}
#endif

void func_006707D0(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_006707D0(Thing *t) {
    AWAY_1(t, 5);
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, GAME(0x57, 0x32), 0);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, GAME(0x58, 0x33), 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, (u32)t->unkBAC[7] / 10.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 3:
        t->unkC94 &= ~8;
        func_0055C030(t, (u32)t->unkBAC[7] / 10.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            if (t->unkBAC[5] != 0) {
                if (!is_flag8(t->unkBAC[5])) {
                    func_005403E0(t->unkBAC[5], 1);
                }
            }
            func_00678E60(t, GAME(0x68, 0x37), 0);
        }
        break;
    case 4:
        t->act[2]++;
    case 5:
        t->unkC94 &= ~8;
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    case 6:
        t->unkC94 &= ~8;
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#endif

void func_00670B00(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, GAME(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            t->unkC2B = 0xC;
            func_00576690(t, 0x32);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 1, 9);
        }
        break;
    }
}

void func_00670C70(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, GAME(0x33, 0x13), 0);
        t->act[0] = 1;
        t->act[1] = 0x1E;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            t->unkC2B = 0xC;
            func_00576690(t, 0x32);
        }
        func_0055C030(t, 0.0f);
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 2, 5);
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00670DF0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_00678E60(t, 1, 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = t->unkBAC[5] * 0xA;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00677260(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00670DF0(Thing *t) {
    u8 temp_a5;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    temp_a5 = t->act[2];
    switch (temp_a5) {
    case 0:
        t->act[2] = temp_a5 + 1;
        t->visible = 0;
        func_00678E60(t, 1, 0);
        break;
    case 1:
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] = temp_a5 + 1;
            t->visible = 1;
            func_005AF010(t, 3);
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
        }
        break;
    case 2:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            t->unkE = t->unkBAC[5] * 0xA;
            func_00678E60(t, 3, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_00677260(t);
        }
        break;
    }
}
#endif

void func_00670FB0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->unk54A = 0x1F;
        t->unk32 = 0xFF;
        t->act[2]++;
        t->visible = 1;
        t->unkAB8 = 0;
        t->unkAB9 = 0;
        func_00551590(1, D_0071A030[t->set].door, t);
        t->rot[1] = t->unkAC8;
        *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
        if (t->unkAB8 == 0) {
            break;
        }
        switch (t->unkAB9) {
        case 0:
            return;
        case 7:
            t->act[2] = 2;
            t->unkD7A = 1;
            t->unkE = D_006E5650[D_0071A030[t->set].unk3E];
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
            break;
        case 0x1A:
        case 0x29:
            t->act[2] = 3;
            t->unkD7A = 1;
            t->unkE = 30;
            func_00540260(t, t->unkABB);
            func_00678E60(t, 0, 0);
            func_0055C4E0(t);
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 5;
            func_00678E60(t, 0x57, 0);
            func_0055C4E0(t);
            break;
        }
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            if (--t->unkE <= 0) {
                func_00676B70(t);
                return;
            }
            func_00679280(t, 5, 0, 0.0f);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = 60;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    case 4:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    case 5:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x58, 0);
        }
        break;
    case 6:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x59, 0);
        }
        break;
    case 7:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2] = 2;
            t->unkE = D_006E5650[D_0071A030[t->set].unk3E];
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    }
}

void func_00671430(Thing *t) {
    s8 turn;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (++t->unkE >= 300) {
            t->act[2]++;
            t->visible = 0;
            func_00551590(2, D_0071A030[t->set].door - 0x10, t);
            t->rot[1] = t->unkAC8;
            *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        t->unk32 = 0xFF;
        turn = t->unkD45;
        if (turn == 1) {
            t->unkD7C = 1;
            func_00678E60(t, 0xC, 0);
        } else if (turn == -1) {
            t->unkD7C = 2;
            func_00678E60(t, 0xE, 0);
        } else {
            t->unkD7C = 0;
            func_00678E60(t, 8, 0);
        }
        func_0055C4E0(t);
        t->unkE = D_006E5650[D_0071A030[t->set].unk3E];
        break;
    case 2:
        t->unk54A = 0xC;
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->unk32 = 0;
            func_00676B70(t);
            break;
        }
        switch (t->unkD7C) {
        case 0:
            if (t->unkD45 == 1) {
                t->unkD7C = 1;
                func_00678E60(t, 0xc, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == -1) {
                t->unkD7C = 2;
                func_00678E60(t, 0xe, 0);
                func_0055C4E0(t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                t->unkD7C = 0;
                func_00678E60(t, 8, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == -1) {
                t->unkD7C = 2;
                func_00678E60(t, 0xe, 0);
                func_0055C4E0(t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                t->unkD7C = 0;
                func_00678E60(t, 8, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == 1) {
                t->unkD7C = 1;
                func_00678E60(t, 0xc, 0);
                func_0055C4E0(t);
            }
            break;
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00671770(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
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
            t->act[2]++;
            t->unkE = 4;
            t->visible = 1;
            func_00678E60(t, 0xA, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            if (--t->unkE <= 0) {
                func_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00671770(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
        }
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            t->unkE = 4;
            t->visible = 1;
            func_005AF010(t, 3);
            func_00678E60(t, 6, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(t, 1.0f))) == 1) {
            t->unkE--;
            if (((s16)(t->unkE)) <= 0) {
                func_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_00671910(Thing *t) {
    t->visible = 0;
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 0);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->visible = 1;
            func_00676B70(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00671910(Thing *t) {
    u8 temp_a3;

    t->visible = 0;
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    temp_a3 = t->act[2];
    switch (temp_a3) {
    case 0:
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] = temp_a3 + 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 0);
        }
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->visible = 1;
            func_005AF010(t, 3);
            func_00676B70(t);
        }
        break;
    }
}
#endif

void func_00671A30(Thing *t) {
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
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, GAME(0x36, 0x14), 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, GAME(0x68, 0x37), 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) == 1) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}

void func_00671C10(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00671C10(Thing *t) {
    AWAY(t);
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkC37 = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, GAME(0x36, 0x14), 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, GAME(8, 3), 0);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, GAME(0x57, 0x32), 0);
            func_0055C4E0(t);
        }
        break;
    case 4:
        if (func_0055C030(t, 1.0f) == 1) {
            t->act[2]++;
            t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
            func_00678E60(t, GAME(0x58, 0x33), 0);
            func_0055C4E0(t);
        }
        break;
    case 5:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            if (!is_flag(t->unkBAC[5])) {
                func_005403E0(t->unkBAC[5], 1);
            }
            func_00678E60(t, GAME(0x68, 0x37), 0);
            func_0055C4E0(t);
        }
        break;
    case 6:
        t->unkC94 &= ~8;
        if (func_0055C030(t, 1.0f) == 1) {
            func_0067A500(t, 0);
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#endif

void func_00671F50(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    func_0067A500(t, 0);
    t->act[0] = 1;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

void func_00671FC0(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, GAME(8, 3), 0);
        func_0055C4E0(t);
        break;
    case 1:
        t->unkC82 = 1;
        func_0055C030(t, 1.0f);
        break;
    }
}

#ifndef VERSION_F2
void func_00672330(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkBA3 = 0;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 0xA;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00672330(Thing *t) {
    u8 temp_a4;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    temp_a4 = t->act[2];
    switch (temp_a4) {
    case 0:
        t->act[2] = temp_a4 + 1;
        t->visible = 0;
        t->unkBA3 = 0;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        break;
    case 1:
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] = temp_a4 + 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
        }
        break;
    case 2:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            t->visible = 1;
            func_005AF010(t, 3);
            t->unkE = t->unkBAC[5] * 0xA;
            func_00678E60(t, 3, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_00676B70(t);
        }
        break;
    }
}
#endif

void func_00672500(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_00679280(t, GAME(0x61, 0x2F), 0, (f32)((s32)(rnd()) % 70));
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_0067A500(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

#ifdef VERSION_F2
s32 F2_func_00615C30(u8 *a, u8 *b, f32 near);
#endif
void func_006726A0(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_006726A0(Thing *t) {
    Motions4 motions = D_0023AE18;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (t->unkBAC[5] != 0 && is_flag8(t->unkBAC[5])) {
            t->act[2] = 2;
            break;
        }
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            func_00602250(t->unkC44, t->unkBAC[6]);
            func_00678E60(t, motions.m[t->unkBAC[7] & 3], 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_00679ED0(t, t->unkC44, t->unkBDA);
        func_0055C030(t, 1.0f);
        if (GAME(away(t, t->unkC44) <= 50.0f, F2_func_00615C30((u8 *)t->unkC44, (u8 *)t->pos, 50.0f) != 0)) {
            t->act[2]++;
        }
        break;
    case 2:
        t->visible = 0;
        break;
    }
}
#endif

void func_00672850(Thing *t);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00672850(Thing *t) {
    Vec3 v = D_006E5680;
    f32 y;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (is_flag(t->unkBAC[5])) {
            t->act[2] = 4;
            break;
        }
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, 0x58, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (is_flag(t->unkBAC[5])) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
        }
        break;
    case 2:
        func_0055C030(t, 2.5f);
        if (t->layers[0].unk0 >= 54.0f) {
            t->act[2]++;
            t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
            t->unkD0 = -8.0f;
        }
        break;
    case 3:
        y = -10000;
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= y) {
            t->pos[1] = y;
        }
        t->unkD0 -= D_00239E70;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        FACING(t, v);
        t->pos[0] += v.x;
        t->pos[2] += v.z;
        if (t->layers[0].unk0 < 90.0f) {
            func_0055C030(t, D_00239E74);
        }
        if (--t->unkE > 0) {
            break;
        }
        t->act[2]++;
    case 4:
        t->visible = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00672850(Thing *t) {
    Vec3 v;

    f32 temp_f0;

    FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006E5680, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)D_006E5680.z;
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0048AD90[(s32)t->unkBAC[5] >> 5] & (1 << (t->unkBAC[5] & 0x1F))) {
            t->act[2] = 4;
            return;
        }
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->visible = 1;
            func_00678E60(t, 0x33, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0048AD90[(s32)t->unkBAC[5] >> 5] & (1 << (t->unkBAC[5] & 0x1F))) {
            t->act[2] += 1;
            func_00678E60(t, 0x37, 0);
        }
        break;
    case 2:
        func_0055C030(t, 2.5f);
        if (!(t->layers[0].unk0 < 54.0f)) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(t->unkBAC[7] * 0x3C) / (s32)D_0023BF7C);
            t->unkD0 = -8.0f;
        }
        break;
    case 3:
        temp_f0 = (f32) -0x2710;
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= temp_f0) {
            t->pos[1] = temp_f0;
        }
        t->unkD0 -= D_00239E70;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        func_00191590(&v.x, (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f);
        t->pos[0] += v.x;
        t->pos[2] += v.z;
        if (t->layers[0].unk0 < 90.0f) {
            func_0055C030(t, D_00239E74);
        }
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
        case 4:
            t->visible = 0;
        }
        break;
    }
}
#endif
#endif

#ifndef VERSION_F2
void func_00672B60(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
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
            t->act[2]++;
            t->unkE = (s16)((s32)(t->unkBAC[5] * 0x3C) / D_0023BF7C);
            t->visible = 1;
            func_00678E60(t, 0xA, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00672B60(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (t->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            func_0067A500(t, 1);
        }
        break;
    case 1:
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(t->unkBAC[5] * 0x3C) / (s32)D_0023BF7C);
            t->visible = 1;
            func_005AF010(t, 3);
            func_00678E60(t, 6, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_00676B70(t);
        }
        break;
    }
}
#endif

void func_00672D00(Thing *t);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00672D00(Thing *t) {
    u8 kind;
    f32 y;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= GAME(8, 3);
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (is_flag(t->unkBAC[5])) {
            t->act[2] = 7;
            break;
        }
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, 0, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (is_flag(t->unkBAC[5])) {
            t->act[2]++;
            t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00678E60(t, GAME(0x24, 0x35), 0);
        }
        break;
    case 3:
        t->unkBA5 = 1;
        func_0055C030(t, 1.0f);
        if (t->layers[0].unk0 >= 40.0f) {
            t->act[2]++;
            t->unkD0 = -12.0f;
        }
        break;
    case 4:
        t->unkBA5 = 1;
        if (t->layers[0].unk0 < 50.0f) {
            func_0055C030(t, 1.0f);
        }
        y = func_005E5B40(t->pos, &kind, 0xFF);
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= y) {
            t->act[2]++;
            t->pos[1] = y;
        }
        t->unkD0 -= 4.5f;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        break;
    case 5:
        t->unkBA5 = 0;
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, GAME(0x33, 0x13), 0);
            func_0055C4E0(t);
        }
        break;
    case 6:
        func_0055C030(t, 1.0f);
        break;
    case 7:
        t->visible = 0;
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00672D00(Thing *t) {
    u8 frame[0x30];

    f32 temp_f0;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0048AD90[(s32)t->unkBAC[5] >> 5] & (1 << (t->unkBAC[5] & 0x1F))) {
            t->act[2] = 7;
            return;
        }
        if (FIELD((D_0071A05E + (t->set * 0x60)), u8, 0) != 0) {
            t->act[2] += 1;
            t->visible = 1;
            func_00678E60(t, 0, 0);
            func_0055C4E0(t);
            return;
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0048AD90[(s32)t->unkBAC[5] >> 5] & (1 << (t->unkBAC[5] & 0x1F))) {
            t->act[2] += 1;
            t->unkE = (s16)((s32)(t->unkBAC[6] * 0x3C) / (s32)D_0023BF7C);
            func_00678E60(t, 3, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[2] += 1;
            func_00678E60(t, 0x35, 0);
        }
        break;
    case 3:
        t->unkBA5 = 1;
        func_0055C030(t, 1.0f);
        if (!(t->layers[0].unk0 < 40.0f)) {
            t->act[2] += 1;
            t->unkD0 = -12.0f;
        }
        break;
    case 4:
        t->unkBA5 = 1;
        if (t->layers[0].unk0 < 50.0f) {
            func_0055C030(t, 1.0f);
        }
        temp_f0 = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
        t->pos[1] += t->unkD0;
        if (t->pos[1] <= temp_f0) {
            t->act[2] += 1;
            t->pos[1] = temp_f0;
        }
        t->unkD0 -= 4.5f;
        if (t->unkD0 <= -300.0f) {
            t->unkD0 = -300.0f;
        }
        break;
    case 5:
        t->unkBA5 = 0;
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            func_00678E60(t, 0x13, 0);
            func_0055C4E0(t);
        }
        break;
    case 6:
        func_0055C030(t, 1.0f);
        break;
    case 7:
        t->visible = 0;
        break;
    }
}
#endif
#endif

void func_006732E0(Thing *t) {
    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, GAME(0x24, 0x35), 0, 50.0f);
    case 1:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            func_00678180(t, 2, 0xA);
        }
        break;
    }
}

void func_00673430(Thing *t) {
    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
    case 1:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            func_0067A500(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            t->act[0] = 2;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

void func_00673560(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00673560(Thing *t) {
    AWAY_1(t, 0xD);
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        if (t->unkBAC[5] != 0 && is_flag8(t->unkBAC[5])) {
            t->act[2] = 3;
            func_00678E60(t, 0, 0);
            func_0067A500(t, 1);
            break;
        }
        func_00679280(t, GAME(0x58, 0x33), 0, rnd() % 80);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            if (t->unkBAC[5] != 0 && !is_flag8(t->unkBAC[5])) {
                func_005403E0(t->unkBAC[5], 1);
            }
            func_0067A500(t, 1);
            func_00678E60(t, GAME(0x59, 0x34), 0);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 1, 1);
        }
        break;
    }
}
#endif

void func_00673800(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_0067A500(t, 0);
            t->act[0] = 1;
            t->act[1] = 0x21;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

void func_00673970(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, GAME(0x33, 0x13), 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

void func_00673AC0(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, GAME(0x32, 0x12), 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00673C50(Thing *t) {
    t->act[2]++;
    t->unkC82 = 1;
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00673C50(Thing *t) {
    t->act[2] += 1;
    t->unkC82 = 1;
    func_00678E60(t, 2, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}
#endif

void func_00673CA0(Thing *t) {
    t->unk54A = 4;
    t->unkC82 = 1;
    if (func_00679E60(t, t->unkAC8 - t->rot[1], 0x80)) {
        t->act[2]++;
    }
    if (away(t, t->unkD48) > 5.0f) {
        slide(t, t->unkD48);
    }
    func_0055C030(t, 1.0f);
}

void func_00673DB0(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
void func_00673DB0(Thing *t) {
    f32 v[3];
    f32 d[3];

    t->unkC82 = 1;
    t->unk54A = 4;
    AHEAD(t, 70.0f)
    t->unkAB8 = 0;
    t->unkAB9 = 0;
    func_005ABBE0(50.0f, v, t, 4);
    if (t->unkAB8 != 0) {
        switch (t->unkAB9) {
        case 0:
            func_00678180(t, 7, 3);
            return;
        case 7:
            WAIT_DOOR(t);
            break;
        case 0x1A:
        case 0x29:
            switch (func_00551C20(t->unkAD0)) {
            case 1:
            case 6:
                WAIT_DOOR(t);
                break;
            case 5:
                t->act[2] = 4;
                func_00678E60(t, 0, 0);
                func_0055C4E0(t);
                break;
            case 4:
                t->act[2] = 5;
                t->unkD7A = 1;
                t->unkE = 30;
                t->unk32 = 0xFF;
                func_00540260(t, t->unkABB);
                func_00678E60(t, 0, 0);
                func_0055C4E0(t);
                break;
            default:
                t->act[2] = 6;
                func_00678E60(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 6;
            func_00678E60(t, 0x57, 0);
            break;
        }
    } else {
        switch (func_00551C20(t->unkAD0)) {
        case 6:
        case 1:
            WAIT_DOOR(t);
            break;
        }
    }
    if (away(t, t->unkD48) > 5.0f) {
        slide(t, t->unkD48);
    }
}
#endif

void func_006741A0(Thing *t) {
    u8 on;
    u8 room;
    u8 door;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        if (func_005519C0(t->unkAD0, &on, &room, &door) == 0) {
            func_00678180(t, 7, 2);
            return;
        }
        if (on == 0) {
            func_00677260(t);
            return;
        }
        func_00679D70(t, room, t->unkAD0);
    }
}

void func_00674260(Thing *t) {
    t->unk54A = 0xC;
    func_0055C030(t, 1.0f);
    switch (func_00551C20((s32)t->unkAD0)) {
    case 1:
    case 6:
        t->act[2] = 3;
        t->unkD7A = 1;
        t->unkE = 120 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        func_00683590(t, t->unkAD0);
        break;
    case 4:
        t->act[2] = 5;
        t->unkD7A = 1;
        t->unkE = 0x1E;
        t->unk32 = 0xFF;
        func_00540260(t, t->padAAC[0xF]);
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
    case 5:
        break;
    }
}

#ifndef VERSION_F2
void func_00674370(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
        t->unkE = 0x3C;
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        func_00683590(t, t->unkAD0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00674370(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    func_0055C030(t, 1.0f);
    t->unkE--;
    if (((s16)(t->unkE)) <= 0) {
        t->act[2] = 3;
    }
}
#endif

void func_00674410(Thing *t) {
    t->unk54A = 5;
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        HURT(t) &= 0xFE;
        func_00678E60(t, GAME(0x58, 0x33), 0);
        func_0055C4E0(t);
        func_00674810(t);
    }
}

void func_00674490(Thing *t);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00674490(Thing *t) {
    f32 v[3];
    f32 d[3];
    s32 kind;

    t->unk54A = 5;
    t->unkC82 = 1;
    func_0055C030(t, 1.0f);
    kind = func_00551C20(t->unkAD0);
    if (kind == 1 || kind == 6 || kind == 5) {
        t->act[2]++;
        HURT(t) |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    AHEAD(t, 25.0f)
    t->unkAB8 = 0;
    t->unkAB9 = 0;
    func_005ABBE0(50.0f, v, t, 4);
    if (t->unkAB8 != 0) {
        switch (t->unkAB9) {
        case 7:
            t->act[2]++;
            HURT(t) |= 1;
            func_00678E60(t, 0x59, 0);
            break;
        }
    } else {
        func_00677260(t);
    }
    *(Vec3 *)v = *(Vec3 *)t->unkD48;
    v[0] += t->unkCC;
    v[2] += t->unkD4;
    if (away(t, v) > 5.0f) {
        slide(t, v);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_007267C8[];
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);

void func_00674490(Thing *t) {
    u8 frame[0x50];

    s32 temp_v0;

    t->unk54A = 5;
    t->unkC82 = 1;
    func_0055C030(t, 1.0f);
    temp_v0 = func_00551C20((s32)t->unkAD0);
    if ((temp_v0 == 1) || (temp_v0 == 6) || (temp_v0 == 5)) {
        t->act[2] += 1;
        t->parts[0x21] |= 1;
        func_00678E60(t, 0x34, 0);
        return;
    }
    FIELD(frame, f32, 0x40) = 0.0f;
    FIELD(frame, s32, 0x44) = 0;
    FIELD(frame, f32, 0x48) = 25.0f;
    func_006037B0(t, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30));
    func_003404F0((Vec3 *)((f32 *)((Vec3 *) (frame + 0x40))), (Vec3 *)((const f32 *)((Vec3 *) t->pos)), (Vec3 *)((const f32 *)((Vec3 *) (frame + 0x30))));
    t->unkAB8 = 0;
    t->unkAB9 = 0;
    func_005ABBE0(50.0f, (f32 *)(frame + 0x40), t, 4);
    if (t->unkAB8 != 0) {
        if (t->unkAB9 == 7) {
            t->act[2] += 1;
            t->parts[0x21] |= 1;
            func_00678E60(t, 0x34, 0);
        }
    } else {
        func_00677260(t);
    }
    FIELD((frame + 0x40), f32, 0) = t->unkD48[0];
    FIELD((frame + 0x40), f32, 4) = (f32)t->unkD48[1];
    FIELD((frame + 0x40), f32, 8) = (f32)t->unkD48[2];
    FIELD(frame, f32, 0x40) += t->unkCC;
    FIELD(frame, f32, 0x48) += t->unkD4;
    F2_func_00615DB0((u8 *) t, (f32 *)(frame + 0x40), F2_D_007267C8, 5.0f);
}
#endif
#endif

void func_006746D0(Thing *t) {
    t->unk54A = 5;
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

#ifndef VERSION_F2
void func_00674730(Thing *t) {
    t->unk54A = 5;
    func_0055C030(t, 1.0f);
    switch (func_00551C20(t->unkAD0)) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        t->act[2] = 3;
        t->unkD7A = 1;
        t->unkE = 120 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 6;
        func_00678E60(t, 0x57, 0);
        func_0055C4E0(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00674730(Thing *t) {
    t->unk54A = 5;
    func_0055C030(t, 1.0f);
    switch (func_00551C20((s32)t->unkAD0)) {
    case 1:
    case 6:
        t->act[2] = 3;
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 6;
        break;
    }
}
#endif

void func_00674810(Thing *t) {
    Vec3 v = D_006E56B8;

    func_00191590(&v.x, D_00239E18 * (t->unkAC8 & 0xFFFF) / 65536.0f);
    *(Vec3 *)&t->unkCC = v;
}

void func_006748A0(Thing *t) {
    t->unk54A = 8;
    D_006E56D0[t->act[2]](t);
}

#ifndef VERSION_F2
void func_006748D0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 4, 0);
    func_0055C4E0(t);
    t->unkC37 = 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006748D0(Thing *t) {
    t->act[2] += 1;
    func_00678E60(t, 0, 0);
    func_0055C4E0(t);
    t->unkC37 = 1;
}
#endif

void func_00674920(Thing *t) {
    if (func_00679E60(t, t->unkAC8 - t->rot[1], GAME(0x80, 0x800))) {
        t->act[2]++;
        *(Vec3 *)t->pos = *(Vec3 *)t->unkD48;
    }
    func_0055C030(t, 1.0f);
}

#ifndef VERSION_F2
void func_006749A0(Thing *t) {
    f32 v[3];
    f32 d[3];
    s8 turn;

    AHEAD(t, 60.0f)
    func_005ABBE0(50.0f, v, t, 1);
    if (t->unkAB8 != 0) {
        switch (t->unkAB9) {
        case 7:
            t->act[2]++;
            turn = t->unkD45;
            if (turn == 1) {
                t->act[3] = 1;
                func_00678E60(t, 0xC, 0);
            } else if (turn == -1) {
                t->act[3] = 2;
                func_00678E60(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                func_00678E60(t, 8, 0);
            }
            func_0055C4E0(t);
            t->unkE = 120 / D_0023BF7C;
            t->unkD7A = 1;
            t->unk32 = 0xFF;
            break;
        default:
            func_00677260(t);
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006749A0(Thing *t) {
    Vec3 v2;

    Vec3 v;

    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 70.0f;
    func_006037B0(t, &v2.x, &v.x);
    v2.x = t->pos[0] + v.x;
    v2.y = t->pos[1] + v.y;
    v2.z = t->pos[2] + v.z;
    func_005ABBE0(50.0f, &v2.x, t, 8);
    if (t->unkAB8 != 0) {
        if (t->unkAB9 != 7) {
            func_00677260(t);
        } else {
            t->act[2] += 1;
            t->act[3] = 0;
            func_00678E60(t, 3, 0);
            func_0055C4E0(t);
            t->unkE = (s16)(0x78 / (s32)D_0023BF7C);
            t->unkD7A = 1;
            t->unk32 = 0xFF;
        }
    }
}
#endif

void func_00674B20(Thing *t) {
    u8 on;
    u8 room;
    u8 door;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        if (func_005519C0(t->unkAD0 + 0x10, &on, &room, &door) == 0) {
            func_00678180(t, 7, 2);
            return;
        }
        if (on == 0) {
            func_00677260(t);
            return;
        }
        func_00679D70(t, room, t->unkAD0 + 0x10);
        return;
    }
    switch (t->act[3]) {
    case 0:
        if (t->unkD45 == 1) {
            t->act[2] = 1;
            func_00678E60(t, 0xc, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == -1) {
            t->act[2] = 2;
            func_00678E60(t, 0xe, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        if (t->unkD45 == 0) {
            t->act[2] = 0;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == -1) {
            t->act[2] = 2;
            func_00678E60(t, 0xe, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (t->unkD45 == 0) {
            t->act[2] = 0;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == 1) {
            t->act[2] = 1;
            func_00678E60(t, 0xc, 0);
            func_0055C4E0(t);
        }
        break;
    }
}

void func_00674D30(Thing *t) {
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE20[t->act[2]](t);
}

void func_00674D70(Thing *t) {
    t->act[2]++;
    t->unkE = 120 / D_0023BF7C;
    func_00678E60(t, 0, 0);
    func_0055C4E0(t);
}

void func_00674DD0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (t->unkE > 0) {
        if (--t->unkE <= 0) {
            t->visible = 0;
        }
    }
}

void func_00674E50(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

void func_00674EA0(Thing *t) {
    f32 v[3];
    f32 d[3];

    AHEAD(t, 60.0f)
    func_005ABBE0(50.0f, v, t, 4);
    if (t->unkAB8 != 0) {
        switch (t->unkAB9) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            func_00678180(t, 7, 0);
            break;
        }
    } else {
        func_00677260(t);
        return;
    }
    if (func_0055C030(t, 1.0f) == 1 && func_00679F30(t) != 0) {
        func_0067A010(t);
    }
}

void func_00675020(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
void func_00675020(Thing *t) {
    f32 v[3];
    u8 door;

    t->visible = 1;
    t->shadow = 0;
    if (D_0071A030[t->set].unk45 & 8) {
        func_00554600(t, 3);
    }
    t->unkAB8 = 0;
    t->unkAB9 = 0;
    door = D_0071A030[t->set].door;
    func_00551590(1, door, t);
    t->rot[1] = t->unkAC8;
    *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
    v[0] = rnd() % 60 - 30;
    v[2] = 0.0f;
    v[1] = 0;
    func_00191590(v, D_00239E18 * (t->rot[1] & 0xFFFF) / 65536.0f);
    t->pos[0] += v[0];
    t->pos[2] += v[2];
    *(Vec3 *)t->unkD48 = *(Vec3 *)t->pos;
    if (t->unkAB8 != 0) {
        AT_DOOR(t, door)
    }
}
#endif

void func_00675400(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        func_00678180(t, 1, 1);
    }
}

void func_00675460(Thing *t) {
    switch (func_00551C20((s32) D_0071A030[t->set].door)) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        t->unkD7A = 1;
        t->unkE = D_006E56E0[D_0071A030[t->set].unk3E];
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        func_00683590(t, D_0071A030[t->set].door);
        break;
    case 4:
        t->act[2] = 3;
        t->unkD7A = 1;
        t->unkE = 0x1E;
        func_00540260(t, t->padAAC[0xF]);
    case 5:
        break;
    }
}

void func_00675590(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 1;
        t->shadow = 1;
        t->unkE = D_006E56E0[D_0071A030[t->set].unk3E];
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        func_00683590(t, D_0071A030[t->set].door);
    }
}

void func_00675660(Thing *t) {
    t->unkC82 = 1;
    t->act[2]++;
    HURT(t) &= 0xFE;
    func_00678E60(t, GAME(0x58, 0x33), 0);
    func_0055C4E0(t);
    t->unk10 = 0x3C;
}

void func_006756C0(Thing *t) {
    s32 kind;

    t->unkC82 = 1;
    func_0055C030(t, 1.0f);
    t->unkAB8 = 0;
    t->unkAB9 = 0;
    func_00551590(1, D_0071A030[t->set].door, t);
    t->rot[1] = t->unkAC8;
    *(Vec3 *)t->pos = *(Vec3 *)t->unkD48;
    if (t->unk10 >= 61) {
        t->unk10 = 60;
    }
    if (--t->unk10 <= 0) {
        t->unk10 = 60;
        func_00576690(t, 0x22);
    }
    kind = func_00551C20(D_0071A030[t->set].door);
    if (kind == 1 || kind == 6 || kind == 5) {
        t->act[2]++;
        HURT(t) |= 1;
        func_00678E60(t, GAME(0x59, 0x34), 0);
        return;
    }
    if (t->unkAB8 != 0) {
        switch (t->unkAB9) {
        case 7:
            t->act[2]++;
            HURT(t) |= 1;
            func_00678E60(t, GAME(0x59, 0x34), 0);
            break;
        }
    }
}

void func_00675850(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

void func_006758B0(Thing *t) {
    func_0055C030(t, 1.0f);
    switch (func_00551C20(D_0071A030[t->set].door)) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        t->unkD7A = 1;
        t->unkE = D_006E56E0[D_0071A030[t->set].unk3E];
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        func_00678E60(t, 0x57, 0);
        break;
    }
}

void func_006759B0(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE30[t->act[2]](t);
}

void func_006759F0(Thing *t) {
    s8 turn;

    t->act[2]++;
    t->visible = 1;
    if (D_0071A030[t->set].unk45 & 8) {
        func_00554600(t, 3);
    }
    func_00551590(2, D_0071A030[t->set].door - 0x10, t);
    t->rot[1] = t->unkAC8;
    *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
    turn = t->unkD45;
    if (turn == 1) {
        t->unkD7C = 1;
        func_00678E60(t, 0xC, 0);
    } else if (turn == -1) {
        t->unkD7C = 2;
        func_00678E60(t, 0xE, 0);
    } else {
        t->unkD7C = 0;
        func_00678E60(t, 8, 0);
    }
    func_0055C4E0(t);
    t->unkE = D_006E56E0[D_0071A030[t->set].unk3E];
}

void func_00675B60(Thing *t) {
    t->unk54A = 0xC;
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        func_00678180(t, 1, 1);
        return;
    }
    switch (t->unkD7C) {
    case 0:
        if (t->unkD45 == 1) {
            t->unkD7C = 1;
            func_00678E60(t, 0xc, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == -1) {
            t->unkD7C = 2;
            func_00678E60(t, 0xe, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        if (t->unkD45 == 0) {
            t->unkD7C = 0;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == -1) {
            t->unkD7C = 2;
            func_00678E60(t, 0xe, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (t->unkD45 == 0) {
            t->unkD7C = 0;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        } else if (t->unkD45 == 1) {
            t->unkD7C = 1;
            func_00678E60(t, 0xc, 0);
            func_0055C4E0(t);
        }
        break;
    }
}

void func_00675D40(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
void func_00675D40(Thing *t) {
    f32 v[3];
    f32 d[3];
    u8 on;
    u8 room;
    u8 to;
    f32 w[3];
    u8 door;

    t->visible = 1;
    t->shadow = 0;
    door = D_0071A030[t->set].door;
    if (func_005519C0(door, &on, &room, &to) == 0) {
        return;
    }
    if (on != 0) {
        func_00551590(1, door, t);
        t->rot[1] = t->unkAC8;
        *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
    } else {
        if (func_00551550(door, t, t->unkABC, &t->unkAC8, 0) == 0) {
            return;
        }
        t->rot[1] = t->unkAC8;
        *(Vec3 *)t->pos = *(Vec3 *)t->unkABC;
        AHEAD(t, 60.0f)
        t->unkAB8 = 0;
        t->unkAB9 = 0;
        func_005ABBE0(50.0f, v, t, 4);
    }
    w[0] = rnd() % 60 - 30;
    w[2] = 0.0f;
    w[1] = 0;
    func_00191590(w, D_00239E18 * (t->rot[1] & 0xFFFF) / 65536.0f);
    t->pos[0] += w[0];
    t->pos[2] += w[2];
    *(Vec3 *)t->unkD48 = *(Vec3 *)t->pos;
    if (t->unkAB8 != 0) {
        AT_DOOR(t, door)
    }
}
#endif

#ifndef VERSION_F2
void func_006761F0(Thing *t) {
    AWAY_1(t, 5);
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A030[t->set].door = D_0071A030[t->set].unk43;
        D_0071A030[t->set].unk3E = D_0071A030[t->set].unk41 % 8;
        t->unkE = 10;
        func_00679370(t, 0, 0);
        func_0055C4E0(t);
        func_0067A500(t, 1);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        func_0067A880(t);
        break;
    case 1:
        t->visible = 0;
        if (--t->unkE <= 0) {
            t->act[0] = 7;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A054[];
extern u8 D_0071A06E[];

void func_006761F0(Thing *t) {
    s32 temp_a0;

    s32 temp_a1;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        temp_a1 = t->set * 0x60;
        FIELD((D_0071A054 + temp_a1), u8, 0) = FIELD((D_0071A073 + temp_a1), u8, 0);
        temp_a0 = t->set * 0x60;
        FIELD((D_0071A06E + temp_a0), s16, 0) = (s16)((s32)FIELD((D_0071A071 + temp_a0), u8, 0) % 8);
        t->unkE = 0xA;
        func_00679370(t, 0, 0);
        func_0055C4E0(t);
        func_0067A500(t, 1);
        func_0067A880(t);
        break;
    case 1:
        t->visible = 0;
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            t->act[0] = 7;
            t->act[1] = 4;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
#endif

void func_00676380(Thing *t) {
    s8 turn;

    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        turn = t->unkD45;
        if (turn == 1) {
            t->unkD7C = 1;
            func_00679370(t, 0xC, 0);
        } else if (turn == -1) {
            t->unkD7C = 2;
            func_00679370(t, 0xE, 0);
        } else {
            t->unkD7C = 0;
            func_00679370(t, 8, 0);
        }
        func_0055C4E0(t);
        D_0071A030[t->set].unk3E = D_0071A030[t->set].unk41 % 8;
        t->unkE = D_006E5650[D_0071A030[t->set].unk3E];
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        func_0067A880(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
            break;
        }
        switch (t->unkD7C) {
        case 0:
            if (t->unkD45 == 1) {
                t->unkD7C = 1;
                func_00678E60(t, 0xc, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == -1) {
                t->unkD7C = 2;
                func_00678E60(t, 0xe, 0);
                func_0055C4E0(t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                t->unkD7C = 0;
                func_00678E60(t, 8, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == -1) {
                t->unkD7C = 2;
                func_00678E60(t, 0xe, 0);
                func_0055C4E0(t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                t->unkD7C = 0;
                func_00678E60(t, 8, 0);
                func_0055C4E0(t);
            } else if (t->unkD45 == 1) {
                t->unkD7C = 1;
                func_00678E60(t, 0xc, 0);
                func_0055C4E0(t);
            }
            break;
        }
        break;
    }
}

#ifndef VERSION_F2
void func_00676680(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_0067A500(t, 1);
        func_00679370(t, 0x36, 0);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        t->unkC37 = 0;
        func_0067A880(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676680(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005AF010(t, 3);
        func_0067A500(t, 1);
        func_00679370(t, 0x14, 0);
        t->unkC37 = 0;
        func_0067A880(t);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            func_00678E60(t, 3, 0);
            func_0055C4E0(t);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            func_00678E60(t, 0x37, 0);
            func_0055C4E0(t);
        }
        break;
    case 3:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_00676830(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_0067A500(t, 1);
        if ((D_00306590.unk1A == 1) && (D_00306590.unk1C == 1) && (D_00306590.unk1E == 1)) {
            t->act[2] = 2;
            func_00679370(t, 8, 0);
        } else {
            t->unkE = 180 / D_0023BF7C;
            func_00679370(t, 8, 0);
            func_0055C4E0(t);
        }
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        t->unkC37 = 0;
        func_0067A880(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
        break;
    case 2:
        if (func_0055C030(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
        }
        break;
    case 3:
        if (func_0055C030(t, 1.0f) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676830(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005AF010(t, 3);
        func_0067A500(t, 1);
        if ((D_00306590.unk1A == 1) && (D_00306590.unk1C == 1) && (D_00306590.unk1E == 1)) {
            t->act[2] = 2;
            func_00679370(t, 3, 0);
        } else {
            t->unkE = (s16)(0xB4 / (s32)D_0023BF7C);
            func_00679370(t, 3, 0);
            func_0055C4E0(t);
        }
        t->unkC37 = 0;
        func_0067A880(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        t->unkE--;
        if (((s16)(t->unkE)) <= 0) {
            func_00676B70(t);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            t->act[2] += 1;
            func_00678E60(t, 0x37, 0);
        }
        break;
    case 3:
        if (((s8)(func_0055C030(t, 1.0f))) > 0) {
            func_00678180(t, 4, 0xC);
        }
        break;
    }
}
#endif

#ifndef VERSION_F2
void func_00676A40(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_0067A500(t, 1);
        t->unkE = 4;
        func_00679370(t, 0xA, 0);
        func_0055C4E0(t);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        func_0067A880(t);
        break;
    case 1:
        if (func_0055C030(t, 1.0f) == 1) {
            if (--t->unkE <= 0) {
                func_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676A40(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005AF010(t, 3);
        func_0067A500(t, 1);
        t->unkE = 4;
        func_00679370(t, 6, 0);
        func_0055C4E0(t);
        func_0067A880(t);
        break;
    case 1:
        if (((s8)(func_0055C030(t, 1.0f))) == 1) {
            t->unkE--;
            if (((s16)(t->unkE)) <= 0) {
                func_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}
#endif

extern void (*D_006E5620[])(Thing *t);

/* Action 1, 0x..: the steps of D_006E5620. */
#ifndef VERSION_F2
void func_0066F430(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A030[t->set].unk45 &= 0xF7;
    D_006E5620[t->act[2]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0066F430(Thing *t) {
    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    *(D_0071A075 + (t->set * 0x60)) &= 0xF7;
    D_006E5620[t->act[2]]((Thing *)t);
}
#endif

#include "zombie.h"

/* GAME.BIN: what the zombies do in action 1 (D_006E4A10, by act[1]): standing about, walking a route
   or to whom they notice, looking for them, turning, stumbling, and the like. */

void func_00665590(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00665590(Thing *t) {
    s32 *hit;
    s8 i;

    for (i = 0; i < t->unkBAC[4]; i++) {
        if ((hit = func_00551B00(i, t->pos)) != NULL) {
            break;
        }
    }
    if (i >= t->unkBAC[4]) {
        t->unkD5B = 0;
    } else {
        t->unkD58 = i;
        if (t->unkD5B != 0 || is_flag(*hit)) {
            t->unkD5B = 1;
        } else {
            t->unkD5B = 0;
        }
    }
    D_006E4A10[t->act[1]](t);
}
#endif

void func_00665690(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

void func_006656E0(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

void func_00665730(Thing *t) {
    if (func_00551B00((s32)t->unkBAC[3], t->pos) != NULL) {
        t->unkD60[0] = 1;
    } else {
        t->unkD60[0] = 0;
    }
    D_006E4A10[t->act[1]](t);
}

void func_006657C0(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

void func_00665830(Thing *t) {
    D_006E4A10[t->act[1]](t);
}

void func_00665850(Thing *t) {
    D_006E4A10[t->act[1]](t);
}

void func_00666C40(Thing *t) {
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0xA) {
        t->act[2] = 2;
        func_00678E60(t, t->unkD60[1], 0);
        func_0055C4E0(t);
    } else if ((t->unkD60[1] = D_006E5280[t->unkC + t->unkBAC[1] * 8]) == 5) {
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
    func_0060E190(t, 0, t->unkB9D);
}

void func_00666D40(Thing *t) {
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_0055C030(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, t->unkD60[1], 0);
        func_0055C4E0(t);
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 3);
        }
}

void func_00666E00(Thing *t) {
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        func_00676B70(t);
        return;
    }
    if (t->unkC94 & 0x800) {
        t->act[2]++;
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 3);
        }
}

void func_00666ED0(Thing *t) {
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    if (func_0055C030(t, 1.0f) == 1) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
            return;
        }
        t->act[2] = 2;
        return;
    }
    if (t->unkD45 == 1) {
        func_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 3);
        }
}

void func_00666FB0(Thing *t) {
    t->act[2]++;
    t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
    func_00678E60(t, t->act[3], 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

void func_00667040(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        func_00676B70(t);
        return;
    }
    if ((t->unkC94 & 0x800) && (t->target != NULL) && (t->unkBD4 <= 300.0f)) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    }
}

void func_006670F0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkC <= 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
            return;
        }
        t->act[2] = 1;
    }
}

void func_006671B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 6;
    t->unkE = t->unkBAC[5] * 0x1E;
    func_00679280(t, 0x61, 0, (f32)((s32)(rnd()) % 70));
    func_0055C4E0(t);
}

void func_00667240(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        func_00678180(t, 4, 4);
        return;
    }
    if (t->unkC94 & 0x800) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    }
}

void func_006672D0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            func_00678180(t, 4, 4);
            return;
        }
        t->act[2] = 1;
    }
}

void func_00668200(Thing *t) {
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    t->act[2]++;
    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 150.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
        func_003405D0(20.0f, n, n);
        func_003404F0((Vec3 *)t->unkC44, (Vec3 *)hit, (Vec3 *)n);
        t->unk9A = func_00346C50(t->pos, hit);
    } else {
        func_00677260(t);
        return;
    }
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

void func_006682D0(Thing *t) {
    if (func_00679E60(t, t->unk9A - t->rot[1], 0x80)) {
        t->act[2]++;
        func_00678E60(t, GAME(0x57, 0x32), 0);
        func_0055C4E0(t);
    }
    func_0055C030(t, 1.0f);
}

void func_00668350(Thing *t) {
    if (func_0055C030(t, 1.0f) == 1) {
        t->act[2]++;
        HURT(t) &= 0xFE;
        func_00678E60(t, GAME(0x58, 0x33), 0);
        func_0055C4E0(t);
    }
}

void func_006683C0(Thing *t) {
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    if (func_0055C030(t, 1.0f) == 2 && func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 150.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) != 1) {
        t->act[2]++;
        HURT(t) |= 1;
        func_00678E60(t, 0x59, 0);
        func_0055C4E0(t);
        return;
    }
    if (away(t, t->unkC44) >= 40.0f) {
        slide(t, t->unkC44);
    }
}

void func_00668530(Thing *t) {
    if (func_0055C030(t, 1.0f) == 1) {
        func_00677260(t);
    }
}

void func_006685A0(Thing *t) {
    t->unkC40 = 1.5f;
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0x13) {
        t->act[2] = 2;
        func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
        *(Vec3 *)t->unkC44 = *(Vec3 *)TARGET(t)->unk38;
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

void func_006686E0(Thing *t) {
    s8 done = func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
    s16 h;

    *(Vec3 *)t->unkC44 = *(Vec3 *)TARGET(t)->unk38;
    func_00679ED0(t, t->unkC44, t->unkBDA);
    h = (u32)t->unkC8C >> 1;
    if (t->unkBD8 >= -h && t->unkBD8 <= h && t->unkBD4 < 100.0f) {
        func_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        func_00677260(t);
    } else if (done == 1) {
        t->act[2]++;
        func_00678E60(t, t->unkD60[1], 0);
        func_0055C4E0(t);
    }
}

void func_00668820(Thing *t) {
    s8 done = func_0055C030(t, t->unkC40 * D_006F4DC0[t->unkBA1][1]);
    s16 h;
    f32 dx;
    f32 dz;
    f32 r;
    f32 d;

    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA);
    dx = D_006E5380[t->unkBA7][0] - t->pos[0];
    dz = D_006E5380[t->unkBA7][2] - t->pos[2];
    r = D_006E5380[t->unkBA7][3];
    d = func_00341860(dx * dx + dz * dz);
    h = (u32)t->unkC8C >> 1;
    if (t->unkBD8 >= -h && t->unkBD8 <= h && t->unkBD4 < 100.0f) {
        func_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        if (t->unkD60[1] != 5) {
            func_00678180(t, 1, 5);
        } else {
            func_00677260(t);
        }
    } else if (d > r) {
        if (t->unkD60[1] != 5) {
            func_00678180(t, 1, 5);
        } else {
            func_00677260(t);
        }
    } else if (done == 1) {
        if (--t->unkE <= 0) {
            func_00677260(t);
        }
    }
}

void func_00668E60(Thing *t) {
    s16 (*p)[5];

    t->act[2]++;
    if (t->unkD58 < 0) {
        func_00677260(t);
        return;
    }
    p = D_0023AD68[t->unkD58];
    t->unk10 = p[t->unkBAC[3]][3];
    t->unkE = p[t->unkBAC[3]][4];
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
}

void func_00668F00(Thing *t) {
    t->unkC82 = 1;
    if (func_00679E60(t, t->unk10 - t->rot[1], 0x100)) {
        t->act[2]++;
        func_00678E60(t, 0x69, 0);
        func_0055C4E0(t);
    }
    if (away(t, t->unkD6C) > 5.0f) {
        slide(t, t->unkD6C);
    }
}

void func_00669010(Thing *t) {
    if (func_0055C030(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, 0xA, 0);
        func_0055C4E0(t);
    }
}

void func_00669080(Thing *t) {
    if (func_0055C030(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00678E60(t, 0x36, 0);
            func_0055C4E0(t);
        }
    }
}

void func_00669100(Thing *t) {
    if (func_0055C030(t, 1.0f) == 1) {
        func_00677260(t);
    }
}

void func_00669210(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADD0[t->act[2]](t);
}

void func_00669310(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        t->unkE = 0;
        if ((t->unkC94 & 0x800) && (t->target != NULL) && (t->unkBD4 <= 230.0f)) {
            func_00678180(t, 2, 7);
        }
    }
}

void func_006693C0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    func_0055C4E0(t);
}

void func_00669400(Thing *t) {
    if (func_0055C030(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            func_00676B70(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        t->unkC = func_006033A0(t->unkC86);
    }
}

void func_006694A0(Thing *t) {
    if (--t->unkC <= 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
        } else {
            t->act[2] = 1;
        }
    }
    func_0055C030(t, 1.0f);
}

void func_00669530(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xA, 0);
    func_0055C4E0(t);
    func_0060E190(t, 0, t->unkB9D);
}

void func_00669580(Thing *t) {
    if (--t->unkE <= 0) {
        func_00676B70(t);
    } else {
        func_0060E190(t, 1, t->unkB9D);
        func_00679ED0(t, t->unkC44, 0x40);
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            t->unkC = func_006033A0(t->unkC86);
        }
    }
    func_0055C030(t, *D_006F4DC0[t->unkBA1]);
}

void func_00669640(Thing *t) {
    func_0055C030(t, *D_006F4DC0[t->unkBA1]);
    func_0060E190(t, 1, t->unkB9D);
    func_00679ED0(t, t->unkC44, 0x40);
    if (--t->unkC <= 0) {
        if (t->unkC94 & 0x800) {
            func_00677190(t);
            return;
        }
        t->act[2] = 1;
    }
}

void func_00669710(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x46, 0);
    func_0055C4E0(t);
    func_0060E2D0(t, 0);
}

void func_00669760(Thing *t) {
    s16 h;

    func_0055C030(t, 1.0f);
    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, 0x40);
    h = (u32)t->unkC8C >> 1;
    if (t->unkBD8 >= -h && t->unkBD8 <= h && t->unkBD4 < 100.0f) {
        func_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        func_00678180(t, 1, 0x19);
    }
}

void func_00669840(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    func_0055C4E0(t);
}

void func_00669880(Thing *t) {
    if (--t->unkC <= 0) {
        t->unkC = 0;
    }
    if (--t->unkE <= 0) {
        func_00677260(t);
        return;
    }
    if ((func_0055C030(t, 1.0f) == 2) && (t->unkC <= 0) && (func_00679F30(t) != 0)) {
        func_0067A010(t);
    }
}

void func_00669930(Thing *t) {
    t->unk54A |= 5;
    D_006E5410[t->act[2]](t);
}

void func_00669960(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00669960(Thing *t) {
    DrawObjFull *o;

    t->act[2]++;
    if ((o = t->target) == NULL) {
        func_00677260(t);
        return;
    }
    t->unk9A = t->unkC;
    func_00602250(t->unkC44, func_006022A0(o->unk38, 8));
    func_00678E60(t, 0, 0);
    func_0055C4E0(t);
}
#endif

void func_006699E0(Thing *t) {
    DrawObjFull *o = t->target;

    func_0055C030(t, 1.0f);
    if (o == NULL) {
        func_00677260(t);
        return;
    }
    if (!(FIELD(o, s32, 0xBA0) & GAME(0x20000000, 0x800))) {
        func_00677260(t);
        return;
    }
    func_00669CD0(t, 10.0f, t->unkC44);
    if (func_00679E60(t, t->unk9A - t->rot[1], 0x400)) {
        t->act[2]++;
        func_00678E60(t, 0x57, 0);
    }
}

void func_00669AB0(Thing *t) {
    DrawObjFull *o = t->target;

    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        HURT(t) &= 1;
        func_00678E60(t, 0x58, 0);
        func_0055C4E0(t);
    }
    if (o == NULL) {
        func_00677260(t);
        return;
    }
    if (!(FIELD(o, s32, 0xBA0) & GAME(0x20000000, 0x800))) {
        func_00677260(t);
        return;
    }
    func_00669CD0(t, 10.0f, t->unkC44);
}

void func_00669B80(Thing *t) {
    DrawObjFull *o = t->target;
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    t->unkC82 = 1;
    func_0055C030(t, 1.0f);
    if (o == NULL) {
        func_00677260(t);
        return;
    }
    if (!(FIELD(o, s32, 0xBA0) & GAME(0x20000000, 0x800))) {
        func_00677260(t);
        return;
    }
    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 120.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) != 2) {
        t->act[2]++;
        HURT(t) |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    func_00669CD0(t, 10.0f, t->unkC44);
}

void func_00669C80(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        func_00677260(t);
    }
}

void func_00669CD0(Thing *t, f32 near, f32 *to) {
    if (away(t, to) >= near) {
        slide(t, to);
    }
}

void func_00669D90(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADE8[t->act[2]](t);
}

void func_00669DD0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, 0x33, 0);
    func_0055C4E0(t);
}

void func_00669E20(Thing *t) {
    func_0055C030(t, 0.0f);
    if ((t->unkC94 & 0x800) && (t->target != NULL) && (t->unkBD4 <= 150.0f)) {
        if ((t->unkBD8 < 0x1001) && (t->unkBD8 >= -0x1000)) {
            func_00678180(t, 2, 5);
            func_0067A500(t, 0);
        }
    }
}

void func_00669EE0(Thing *t) {
    t->act[2]++;
    func_0060E2D0(t, 0);
    func_00678E60(t, 5, 0);
    func_0055C4E0(t);
    t->unkC37 = 0;
}

void func_00669F30(Thing *t) {
    func_0055C030(t, D_006F4DC0[t->unkBA1][1]);
    func_0060E2D0(t, 1);
    func_00679ED0(t, t->unkC44, t->unkBDA / 4);
    if (t->unkC <= 0) {
        if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
            return;
        }
    } else if (--t->unkC <= 0) {
        t->unkC = 0;
    }
    if (!(t->unkC94 & 0x800)) {
        func_00678180(t, 1, 0);
    } else if (t->unkD45 == 1) {
        func_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        func_00678180(t, 1, 8);
    } else if (--t->unkE <= 0) {
        func_00677260(t);
    }
}

void func_0066A080(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
void func_0066A080(Thing *t) {
    Vec3 a;
    Vec3 b;
    s32 which;
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (func_0060E5B0(t, (s8 *)&t->unkAD0, (s16 *)&t->unkAC8, t->unkD48) == 0) {
            func_00678180(t, 1, 0);
            break;
        }
        *(Vec3 *)t->unkD6C = *(Vec3 *)t->unkD48;
        func_00678E60(t, 8, 0);
        func_0055C4E0(t);
        t->unkC37 = 1;
        break;
    case 1:
        t->act[2]++;
        t->unkE = 60;
        a = *(Vec3 *)t->pos;
        b = *(Vec3 *)t->unkD6C;
        a.y += 20.0f;
        b.y += 20.0f;
        if (func_00549860(&a.x, &b.x, 0x20FFFF, 0, &which) == 1) {
            t->unkC9B = func_00602A20(t->unkC44, t->unkD6C, t->pos);
            t->unk10 = 0;
        } else {
            *(Vec3 *)t->unkC44 = *(Vec3 *)t->unkD6C;
            t->unk10 = 1;
        }
        func_0055C030(t, 1.0f);
        break;
    case 2:
        func_0055C030(t, 1.0f);
        func_00679ED0(t, t->unkC44, t->unkBDA);
        if (away(t, t->unkC44) <= 50.0f) {
            if (t->unk10 != 0) {
                func_00678180(t, 7, 0);
                break;
            }
            t->act[2] = 1;
            break;
        }
        if (t->unkC94 & 0x800) {
            func_00677190(t);
            break;
        }
        if (--t->unkE <= 0) {
            t->unkE = 60;
            ofs[0] = 0.0f;
            ofs[1] = 110.0f;
            ofs[2] = 120.0f;
            if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
                func_00678180(t, 1, 0x12);
            }
        }
        break;
    case 3:
        break;
    }
}
#endif

void func_0066A340(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        func_0055C4E0(t);
        t->unkC37 = 0;
        break;
    case 1:
        func_0055C030(t, 1.0f);
        if (t->unkC94 & 0x800) {
            func_00678180(t, 2, 6);
        }
        break;
    }
}

void func_0066A3D0(Thing *t) {
    f32 r;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, GAME(0x33, 0x13), 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (t->unkC94 & 0x800) {
            r = 100.0f * (u32)t->unkBAC[5];
            if (r < 100.0f) {
                r = 100.0f;
            }
            if (t->unkBD4 <= r) {
                t->act[2]++;
                t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
                func_0067A500(t, 0);
            }
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 4, 3);
        }
        break;
    }
}

void func_0066A550(Thing *t) {
    f32 r;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, GAME(0x32, 0x12), 0);
        break;
    case 1:
        func_0055C030(t, 0.0f);
        if (t->unkC94 & 0x800) {
            r = 100.0f * (u32)t->unkBAC[5];
            if (r < 100.0f) {
                r = 100.0f;
            }
            if (t->unkBD4 <= r) {
                t->act[2]++;
                t->unkE = t->unkBAC[6] * 60 / D_0023BF7C;
                func_0067A500(t, 0);
            }
        }
        break;
    case 2:
        func_0055C030(t, 0.0f);
        if (--t->unkE <= 0) {
            func_00678180(t, 4, 1);
        }
        break;
    }
}

void func_0066A6F0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    func_0055C4E0(t);
}

void func_0066A730(Thing *t) {
    func_0055C030(t, 1.0f);
    if (--t->unkE <= 0) {
        if (t->unkC94 & 0x800) {
            func_00677260(t);
            return;
        }
        func_00676B70(t);
    }
}

void func_0066A7A0(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_0066A7A0(Thing *t) {
    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pull.time = 20;
        t->pull.step[0] /= t->pull.time;
        t->pull.step[1] /= t->pull.time;
        t->pull.step[2] /= t->pull.time;
        t->pull.turn = t->pull.turn / t->pull.time;
        if (t->pull.walk != 0) {
            func_00678E60(t, 8, 0);
            func_0055C4E0(t);
        } else {
            func_00678E60(t, 5, 0);
            func_0055C4E0(t);
        }
        break;
    case 1:
        func_0055C030(t, 1.0f);
        func_003404F0((Vec3 *)t->pos, (Vec3 *)t->pull.step, (Vec3 *)t->pos);
        t->rot[1] += t->pull.turn;
        if (--t->pull.time <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->pull.pos;
            t->rot[1] = t->pull.rot;
            t->act[0] = t->pull.act[0];
            t->act[1] = t->pull.act[1];
            t->act[2] = t->pull.act[2];
            t->act[3] = t->pull.act[3];
            t->unkC = t->pull.unkC;
            t->unkE = t->pull.unkE;
        }
        break;
    }
}
#endif

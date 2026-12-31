#include "zombie.h"

/* GAME.BIN: what a zombie does next: the picks between its actions, by its kind of mind (D_006E5740,
   D_006E5770, D_006E57A0), and where it goes when it leaves the room. */

void func_00676D10(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

#ifndef VERSION_F2
void func_00676D30(Thing *t) {
    if (rnd() & 1) {
        t->unkBA0 = 0;
    } else {
        if (t->unkD45 == 1) {
            t->unkBA0 = 2;
        } else if (t->unkD45 == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676D30(Thing *t) {
    if (func_001ADEF0(1) & 0xFFFF & 1) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 1;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

void func_00676DD0(Thing *t) {
    if (t->unkD60[0] != 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0xA;
    }
    SET_ACT(t, 1, t->unkBA0)
    func_006782F0(t);
    func_0067A370(t, 0);
}

void func_00676E30(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00676E30(Thing *t) {
    f32 dx = D_006E5380[t->unkBA7][0] - t->pos[0];
    f32 dz = D_006E5380[t->unkBA7][2] - t->pos[2];
    f32 r = D_006E5380[t->unkBA7][3];

    if (!(func_00341860(dx * dx + dz * dz) > r)) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 0x14;
    }
    SET_ACT(t, 1, t->unkBA0)
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

#ifndef VERSION_F2
void func_00676F10(Thing *t) {
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 120.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if (rnd() & 1) {
        t->unkBA0 = 0;
    } else if (t->unkD45 == 1) {
        t->unkBA0 = 2;
    } else if (t->unkD45 == -1) {
        t->unkBA0 = 3;
    } else {
        t->unkBA0 = 0xA;
    }
    SET_ACT(t, 1, t->unkBA0)
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00676F10(Thing *t) {
    u8 frame[0x50];


    FIELD(frame, s32, 0x24) = 0x42DC0000;
    FIELD(frame, f32, 0x20) = 0.0f;
    FIELD(frame, s32, 0x28) = 0x42F00000;
    if (func_005E6200(t, (f32 *)(frame + 0x20), t->rot[1], (f32 *)(frame + 0x40), (f32 *)(frame + 0x30)) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if (func_001ADEF0(1) & 0xFFFF & 1) {
        t->unkBA0 = 0;
    } else {
        t->unkBA0 = 0xA;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

void func_00677000(Thing *t) {
    if (rnd() & 1) {
        t->unkBA0 = 0x19;
    } else {
        t->unkBA0 = 0x1A;
    }
    SET_ACT(t, 1, t->unkBA0)
    func_006782F0(t);
    func_0067A370(t, 0);
}

#ifndef VERSION_F2
void func_00677070(Thing *t) {
    f32 hit[3];
    f32 n[3];
    f32 ofs[3];

    ofs[0] = 0.0f;
    ofs[1] = 110.0f;
    ofs[2] = 120.0f;
    if (func_005E6200(t, ofs, t->rot[1], hit, n) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if (t->unkB9A != 0) {
        if (rnd() & 1) {
            t->unkBA0 = 0;
        } else {
            t->unkBA0 = 0x20;
        }
    } else if (rnd() & 1) {
        if (t->unkD45 == 1) {
            t->unkBA0 = 2;
        } else if (t->unkD45 == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    } else {
        t->unkBA0 = 0;
    }
    SET_ACT(t, 1, t->unkBA0)
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00677070(Thing *t) {
    u8 frame[0x50];


    FIELD(frame, s32, 0x24) = 0x42DC0000;
    FIELD(frame, f32, 0x20) = 0.0f;
    FIELD(frame, s32, 0x28) = 0x42F00000;
    if (func_005E6200(t, (f32 *)(frame + 0x20), t->rot[1], (f32 *)(frame + 0x40), (f32 *)(frame + 0x30)) == 1) {
        func_00678180(t, 1, 0x12);
        return;
    }
    if (t->unkB9A != 0) {
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            goto block_8;
        }
        t->unkBA0 = 0x20;
    } else if (func_001ADEF0(1) & 0xFFFF & 1) {
        t->unkBA0 = 1;
    } else {
block_8:
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

void func_00677250(Thing *t) {
    func_00678180(t, 1, 4);
}

void func_00677880(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00677880(Thing *t) {
    DrawObjFull *o = t->target;
    f32 dx;
    f32 dz;
    f32 d;

    LEAVE_ACT(t)
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    if (t->unkD5B != 0) {
        dx = D_0023AD68[t->unkD58][t->unkBAC[3]][0] - t->pos[0];
        dz = D_0023AD68[t->unkD58][t->unkBAC[3]][2] - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            SET_ACT(t, 1, 0x16)
        } else {
            SET_ACT(t, 1, 0x15)
        }
    } else {
        d = away(t, o->unk38);
        if (o != NULL && NOTICED(t) >= 4000) {
            if (d > 150.0f) {
                SET_ACT(t, 1, 4)
            } else {
                SET_ACT(t, 1, 6)
            }
        } else {
            SET_ACT(t, 1, 0xA)
        }
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

void func_00677A40(Thing *t) {
    DrawObjFull *o = t->target;
    f32 d;

    if (o == NULL) {
        return;
    }
    LEAVE_ACT(t)
    if (func_00679F30(t) != 0 && func_00603640(t, o, 0x10000, 150.0f, t->unkD55) != 0) {
        func_00678180(t, 2, 0xC);
        return;
    }
    d = away(t, o->unk38);
    if (o != NULL && NOTICED(t) >= 4000) {
        if (d > 150.0f) {
            SET_ACT(t, 1, 4)
        } else {
            SET_ACT(t, 1, 6)
        }
    } else {
        SET_ACT(t, 1, 0)
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}

void func_00677B80(Thing *t) {
    DrawObjFull *o = t->target;
    f32 d;

    LEAVE_ACT(t)
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    d = away(t, o->unk38);
    if (o != NULL && NOTICED(t) >= 4000) {
        if (d > 150.0f) {
            SET_ACT(t, 1, 4)
        } else {
            SET_ACT(t, 1, 6)
        }
    } else {
        SET_ACT(t, 1, 0)
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}

void func_00677CA0(Thing *t);
#ifdef NON_MATCHING   /* registers */
void func_00677CA0(Thing *t) {
    LEAVE_ACT(t)
    if (!is_flag(t->unkBAC[3])) {
        SET_ACT(t, 1, 0x18)
    } else {
        SET_ACT(t, 2, 7)
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif

void func_00677D40(Thing *t);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00677D40(Thing *t) {
    DrawObjFull *o = t->target;
    f32 dx;
    f32 dz;
    f32 r;

    LEAVE_ACT(t)
    if (func_00679F30(t) != 0 && func_00603640(t, o, 0x10000, 150.0f, t->unkD55) != 0) {
        func_00678180(t, 2, 0xC);
        return;
    }
    dx = D_006E5380[t->unkBA7][0] - t->pos[0];
    dz = D_006E5380[t->unkBA7][2] - t->pos[2];
    r = D_006E5380[t->unkBA7][3];
    if (!(func_00341860(dx * dx + dz * dz) > r)) {
        if (o != NULL && NOTICED(t) >= 4000) {
            if (t->unkBD4 > 150.0f) {
                SET_ACT(t, 1, 0x13)
            } else {
                SET_ACT(t, 1, 6)
            }
        } else {
            SET_ACT(t, 1, 0)
        }
    } else {
        SET_ACT(t, 1, 0x14)
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E5384[];
extern u8 D_006E5386[];

void func_00677D40(Thing *t) {
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_a1_2;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if ((func_00679F30(t) != 0) && (func_00603640(t, temp_s0, 0x10000, 150.0f, t->unkD55) != 0)) {
        func_00678180(t, 2, 0xC);
        return;
    }
    temp_a1_2 = t->unkBA7 * 8;
    temp_f2 = (f32) *D_006E5380[t->unkBA7] - t->pos[0];
    temp_f0 = (f32)FIELD((D_006E5384 + temp_a1_2), s16, 0) - t->pos[2];
    if (!(((f32)FIELD((D_006E5386 + temp_a1_2), s16, 0)) < func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)))) {
        if (temp_s0 != NULL) {
            if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) >= 0xFA0) {
                var_v0 = 0x13;
                t->act[0] = 1;
                goto block_10;
            }
            goto block_8;
        }
block_8:
        t->act[0] = 1;
        t->act[1] = 0;
    } else {
        var_v0 = 0x14;
        t->act[0] = 1;
block_10:
        t->act[1] = var_v0;
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}
#endif
#endif

#ifndef VERSION_F2
void func_00677EF0(Thing *t) {
    DrawObjFull *o = t->target;

    if (o == NULL) {
        return;
    }
    LEAVE_ACT(t)
    if (NOTICED(t) < 4000) {
        func_00678180(t, 1, 0x19);
        return;
    }
    if (func_00679F30(t) != 0 && func_0067A010(t) != 0) {
        return;
    }
    if (away(t, o->unk38) > 150.0f) {
        SET_ACT(t, 1, 0x1B)
    } else {
        SET_ACT(t, 1, 0x1C)
    }
    func_006782F0(t);
    func_0067A370(t, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_00687AD0(Thing *arg0);

void func_00677EF0(Thing *t) {
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    if (temp_s0 != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA0) {
            func_00678180(t, 1, 0x19);
            return;
        }
        if (F2_func_00687AD0(t) == 0) {
            if (F2_func_00615C30((u8 *)temp_s0 + 0x38, (u8 *) t->pos, 150.0f) != 0) {
                var_v0 = 0x1C;
                t->act[0] = 1;
            } else {
                var_v0 = 0x1B;
                t->act[0] = 1;
            }
            t->act[1] = var_v0;
            func_006782F0(t);
            func_0067A370(t, 0);
        }
    }
}
#endif

#ifndef VERSION_F2
void func_00679700(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
        t->unkBA3 = 2;
        return;
    }
    if (t->unk4 == 9) {
        t->act[1] = 8;
        t->unkBA3 = 1;
        return;
    }
    switch (t->pad140[0]) {
    case 0:
        t->act[1] = 2;
        t->unkBA3 = 1;
        break;
    case 1:
        t->act[1] = 3;
        t->unkBA3 = 1;
        break;
    case 2:
        func_00679510(t);
        if (t->unkB1F == 0) {
            t->unkBA3 = 2;
        } else {
            t->unkBA3 = 1;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00679700(Thing *t) {
    u8 var_v1;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        var_v1 = 2;
        t->act[1] = 7;
        t->unkBA3 = var_v1;
        return;
    }
    if (t->unk4 == 9) {
        t->act[1] = 9;
        var_v1 = 1;
        t->unkBA3 = var_v1;
        return;
    }
    var_v1 = 1;
    switch (t->pad140[0]) {
    case 0:
        t->act[1] = 2;
        t->unkBA3 = var_v1;
        break;
    case 1:
        t->act[1] = 3;
        t->unkBA3 = var_v1;
        break;
    case 2:
        func_00679510(t);
        t->unkBA3 = (t->unkB1F == 0) ? 2 : 1;
        break;
    }
}
#endif

void func_006797D0(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 8;
    } else if (t->unk4 == 9) {
        t->act[1] = 9;
    } else if (t->unkBA3 == 1) {
        if (t->hp <= 0 && func_0067A830(t) != 0) {
            t->act[1] = 0xB;
        } else {
            t->act[1] = 2;
        }
    } else if (t->hp <= 0 && D_0071A030[t->set].unk44 == 1) {
        t->act[1] = 0xA;
    } else {
        t->act[1] = 0;
    }
}

#ifndef VERSION_F2
void func_00679960(Thing *t, s8 back F2_ARG(s32 third)) {
    typedef struct {
        f32 y;
        u8 unk4[0x10];
    } Floor;
    Floor keep = *(Floor *)&t->unk170;
    f32 a[3];
    f32 b[3];
    Rot4 ra;
    Rot4 rb;

    if (func_006798B0(t) != 0) {
        FLOOR_UNDER(t, a, 7)
        FLOOR_UNDER(t, b, 14)
    } else {
        FLOOR_UNDER(t, a, 9)
        FLOOR_UNDER(t, b, 20)
    }
    *(Floor *)&t->unk170 = keep;
    if (back == 0) {
        func_00346CD0(&ra, a, t->pos);
        func_00346CD0(&rb, t->pos, b);
    } else {
        func_00346CD0(&ra, t->pos, a);
        func_00346CD0(&rb, b, t->pos);
    }
    if (ra.v[0] < 0) {
        t->pushA.v -= 200;
        if (t->pushA.v < ra.v[0]) {
            t->pushA.v = ra.v[0];
        }
    } else if (ra.v[0] > 0) {
        t->pushA.v += 200;
        if (t->pushA.v > rb.v[0]) {
            t->pushA.v = rb.v[0];
        }
    } else {
        t->pushA.v = 0;
    }
    if (rb.v[0] < 0) {
        t->pushB.v -= 200;
        if (t->pushB.v < rb.v[0]) {
            t->pushB.v = rb.v[0];
        }
    } else if (rb.v[0] > 0) {
        t->pushB.v += 200;
        if (t->pushB.v > rb.v[0]) {
            t->pushB.v = rb.v[0];
        }
    } else {
        t->pushB.v = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00679960(Thing *t, s32 n, s32 a2) {
    u8 frame[0xB0];
    f32 *var_a0;
    f32 *var_a0_2;
    f32 *var_a1;
    f32 *var_a1_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;

    var_v1 = 5;
    var_a1 = &t->unk170;
    var_a0 = (f32 *)(frame + 0x60);
    do {
        var_v1 -= 1;
        *var_a0 = *var_a1;
        var_a1 = (f32 *)((u8 *)var_a1 + 4);
        var_a0 = (f32 *)((u8 *)var_a0 + 4);
    } while (var_v1 > 0);
    if (func_006798B0(t) != 0) {
        temp_v0 = FIELD(t->model, u8 *, 0x83C);
        FIELD((frame + 0xA0), f32, 0) = FIELD(temp_v0, f32, 0x30);
        FIELD((frame + 0xA0), f32, 4) = (f32) FIELD(temp_v0, f32, 0x34);
        FIELD((frame + 0xA0), f32, 8) = (f32) FIELD(temp_v0, f32, 0x38);
        FIELD(frame, f32, 0xA4) += 200.0f;
        func_005E5AF0(t, (f32 *)(frame + 0xA0), 1);
        if (t->unk174 != 1) {
            func_005E5AF0(t, (f32 *)(frame + 0xA0), 0xFF);
        }
        FIELD(frame, f32, 0xA4) = t->unk170;
        temp_v0_2 = FIELD(t->model, u8 *, 0x858);
        FIELD((frame + 0x90), f32, 0) = FIELD(temp_v0_2, f32, 0x30);
        FIELD((frame + 0x90), f32, 4) = (f32) FIELD(temp_v0_2, f32, 0x34);
        FIELD((frame + 0x90), f32, 8) = (f32) FIELD(temp_v0_2, f32, 0x38);
        FIELD(frame, f32, 0x94) += 200.0f;
        func_005E5AF0(t, (f32 *)(frame + 0x90), 1);
        if (t->unk174 != 1) {
            func_005E5AF0(t, (f32 *)(frame + 0x90), 0xFF);
        }
    } else {
        temp_v0_3 = FIELD(t->model, u8 *, 0x844);
        FIELD((frame + 0xA0), f32, 0) = FIELD(temp_v0_3, f32, 0x30);
        FIELD((frame + 0xA0), f32, 4) = (f32) FIELD(temp_v0_3, f32, 0x34);
        FIELD((frame + 0xA0), f32, 8) = (f32) FIELD(temp_v0_3, f32, 0x38);
        FIELD(frame, f32, 0xA4) += 200.0f;
        func_005E5AF0(t, (f32 *)(frame + 0xA0), 1);
        if (t->unk174 != 1) {
            func_005E5AF0(t, (f32 *)(frame + 0xA0), 0xFF);
        }
        FIELD(frame, f32, 0xA4) = t->unk170;
        temp_v0_4 = FIELD(t->model, u8 *, 0x870);
        FIELD((frame + 0x90), f32, 0) = FIELD(temp_v0_4, f32, 0x30);
        FIELD((frame + 0x90), f32, 4) = (f32) FIELD(temp_v0_4, f32, 0x34);
        FIELD((frame + 0x90), f32, 8) = (f32) FIELD(temp_v0_4, f32, 0x38);
        FIELD(frame, f32, 0x94) += 200.0f;
        func_005E5AF0(t, (f32 *)(frame + 0x90), 1);
        if (t->unk174 != 1) {
            func_005E5AF0(t, (f32 *)(frame + 0x90), 0xFF);
        }
    }
    FIELD(frame, f32, 0x94) = t->unk170;
    var_a1_2 = (f32 *)(frame + 0x60);
    var_a0_2 = &t->unk170;
    var_v1_2 = 5;
    do {
        var_v1_2 -= 1;
        *var_a0_2 = *var_a1_2;
        var_a1_2 = (f32 *)((u8 *)var_a1_2 + 4);
        var_a0_2 = (f32 *)((u8 *)var_a0_2 + 4);
    } while (var_v1_2 > 0);
    if (((s8)(n)) == 0) {
        func_00346CD0((Rot4 *)((s16 *)(frame + 0x88)), (f32 *)((const f32 *)(frame + 0xA0)), t->pos);
        func_00346CD0((Rot4 *)((s16 *)(frame + 0x80)), t->pos, (f32 *)((const f32 *)(frame + 0x90)));
    } else {
        func_00346CD0((Rot4 *)((s16 *)(frame + 0x88)), t->pos, (f32 *)((const f32 *)(frame + 0xA0)));
        func_00346CD0((Rot4 *)((s16 *)(frame + 0x80)), (f32 *)((const f32 *)(frame + 0x90)), t->pos);
    }
    if (a2 != 0) {
        t->pushA.v = (s16) FIELD(frame, s16, 0x88);
    } else if ((s16) FIELD(frame, s16, 0x88) < 0) {
        t->pushA.v -= 0xC8;
        if (t->pushA.v < (s16) FIELD(frame, s16, 0x88)) {
            t->pushA.v = (s16) FIELD(frame, s16, 0x88);
        }
    } else if ((s16) FIELD(frame, s16, 0x88) > 0) {
        t->pushA.v += 0xC8;
        if ((s16) FIELD(frame, s16, 0x88) < t->pushA.v) {
            t->pushA.v = (s16) FIELD(frame, s16, 0x88);
        }
    } else {
        t->pushA.v = 0;
    }
    if (a2 != 0) {
        t->pushB.v = (s16) FIELD(frame, s16, 0x80);
        return;
    }
    if ((s16) FIELD(frame, s16, 0x80) < 0) {
        t->pushB.v -= 0xC8;
        if (t->pushB.v < (s16) FIELD(frame, s16, 0x80)) {
            t->pushB.v = (s16) FIELD(frame, s16, 0x80);
        }
    } else if ((s16) FIELD(frame, s16, 0x80) > 0) {
        t->pushB.v += 0xC8;
        if ((s16) FIELD(frame, s16, 0x80) < t->pushB.v) {
            t->pushB.v = (s16) FIELD(frame, s16, 0x80);
        }
    } else {
        t->pushB.v = 0;
    }
}
#endif

#ifndef VERSION_F2
void func_00679D70(Thing *t, u8 room, u8 door) {
    s8 *route;
    f32 pos[3];

    if (t->unk4 == 1) {
        func_0067A2F0(t->set, 1);
    }
    route = func_006A1ED0(&D_0071A030[t->set]);
    if (route != NULL) {
        func_006A1FE0(&D_0071A030[t->set], route);
    }
    func_005CD370(pos, room, FIELD(t, s8, 0x1E2));
    func_00576820(t, door, 0x23, rnd() & 7);
    func_00678180(t, 7, 2);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00679D70(Thing *t, u8 room, u8 door) {
    u8 frame[0x50];

    s8 *temp_v0;

    temp_v0 = func_006A1ED0(&D_0071A030[t->set]);
    if (temp_v0 != NULL) {
        func_006A1FE0(&D_0071A030[t->set], temp_v0);
    }
    func_005CD370((f32 *)(frame + 0x40), (s8)((s8)(room)), FIELD(t, s8, 0x1E2));
    func_00576820(t, door, 0x23, (s16)((s16)((func_001ADEF0(1) & 0xFFFF & 7))));
    func_00678180(t, 7, 2);
}
#endif

void func_0067A880(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}

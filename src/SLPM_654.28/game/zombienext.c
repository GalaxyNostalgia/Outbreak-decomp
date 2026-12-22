#include "zombie.h"

/* GAME.BIN: what a zombie does next: the picks between its actions, by its kind of mind (D_006E5740,
   D_006E5770, D_006E57A0), and where it goes when it leaves the room. */

void func_00676D10(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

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
#endif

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
    } else if (t->hp <= 0 && D_0071A030[t->set].unk43[1] == 1) {
        t->act[1] = 0xA;
    } else {
        t->act[1] = 0;
    }
}

void func_00679960(Thing *t, s8 back) {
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

void func_0067A880(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}

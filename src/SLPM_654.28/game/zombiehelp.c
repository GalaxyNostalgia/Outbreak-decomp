#include "zombie.h"

/* GAME.BIN: helpers of the enemies: which way someone is, the way to the next room, and what they
   do when another console has moved them. */

extern u8 D_0071A000[0x30];         /* the message (enemynet.c) */
extern u8 D_006DC780[];             /* per event: its kind */

#define MSG8(o) (*(u8 *)&D_0071A000[o])
#define MSG16(o) (*(s16 *)&D_0071A000[o])

u32 func_001918C0(f32 rad);
f32 func_00191690(f32 *v);
void func_00191750(f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
f32 func_00191950(u32 a);
f32 func_00191AD0(f32 x);
f32 func_00191B60(f32 x);
f32 func_00191B70(f32 x);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_001AF510(void);
s8 func_005CCE40(s8 room, s8 a, u8 *out);
void func_00603030(f32 *out, s32 a, s32 b, s16 heading);
void func_006094A0(Thing *t);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
void func_006A2D30(EnemySet *e, s8 *route, s8 n, s8 *out);

/* 10 along heading. */
void func_00603030(f32 *out, s32 a, s32 b, s16 heading) {
    out[0] = 10.0f * func_003400C0(heading);
    out[2] = 10.0f * func_00340100(heading);
}

/* Thing t leaves through door id for the next room: told the other consoles (event a), its set
   put there. */
void func_00576820(Thing *t, u8 id, u8 a, s16 b);
#ifdef NON_MATCHING   /* branch layout */
void func_00576820(Thing *t, u8 id, u8 a, s16 b) {
    u8 on;
    u8 room;
    u8 door;
    s8 bit;
    f32 pos[3];
    EnemySet *e;

    if (func_001AF510() != 0 && t->unkB9C != 1 && func_005519C0(id, &on, &room, &door) != 0 && on != 0) {
        MSG8(0) = a;
        MSG8(1) = D_006DC780[(s8)a];
        MSG8(3) = t->set;
        e = &D_0071A030[t->set];
        if (func_005CD370(pos, room, e->room) < 0) {
            pos[0] = e->pos[0];
            pos[1] = e->pos[1];
            pos[2] = e->pos[2];
        }
        if ((s8)a == 0x23) {
            MSG16(6) = b;
            MSG8(4) = room;
            MSG8(5) = door;
            MSG8(0xF) = e->leg;
            bit = 0;
            func_0060E940(pos, &MSG8(8), 0, &bit);
        }
        e->pos[0] = (s32)pos[0];
        e->pos[1] = (s32)pos[1];
        e->pos[2] = (s32)pos[2];
        e->room = room;
        e->door = door;
        e->unk3E = b;
        e->unk39 = 0;
        func_006094A0(t);
    }
}
#endif

/* The turn to (x, z) from the way it faces (0 to 0xFFFF). */
s16 func_00602F10(Thing *t, f32 x, f32 z);
#ifdef NON_MATCHING   /* float registers */
s16 func_00602F10(Thing *t, f32 x, f32 z) {
    f32 d[3];
    f32 f[3];
    f32 v[3];
    f32 dx;
    f32 dz;
    f32 s;
    s16 a;

    d[0] = x - t->pos[0];
    d[1] = 0;
    d[2] = z - t->pos[2];
    dx = d[0];
    dz = d[2];
    func_00603030(v, 5, 0, t->rot[1]);
    f[0] = v[0];
    f[1] = 0;
    f[2] = v[2];
    func_00191750(d);
    func_00191750(f);
    a = func_001918C0(func_00191AD0(func_001917C0(d, f)));
    s = func_00191950((u16)t->rot[1]);
    x = func_00191B70(s);
    z = func_00191B60(s);
    if (x * dx - z * dz < 0.0f) {
        a = 0x10000 - a;
    }
    return a;
}
#endif

/* The door on its way to the next room of its route: its id (*point), the heading and place to
   take there. 0 without one. */
s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos);
#ifdef NON_MATCHING   /* branch layout */
s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos) {
    EnemySet *e = &D_0071A030[t->set];
    s8 *route = func_006A1ED0(e);
    s8 next[4];
    s32 rot;
    f32 at[3];

    if (route == NULL) {
        return 0;
    }
    if ((s8)e->leg == 0xFF) {
        return 0;
    }
    func_006A2D30(e, route, e->leg, next);
    if (next[1] != t->scenario) {
        return 0;
    }
    if (next[1] == next[2]) {
        return 0;
    }
    if (func_005CCE40(next[1], next[2], (u8 *)&next[3]) < 0) {
        return 0;
    }
    if (func_00551550(next[3], t, at, &rot, 0) == 0) {
        return 0;
    }
    *point = next[3];
    *turn = rot;
    *(Vec3 *)pos = *(Vec3 *)at;
    return 1;
}
#endif

/* Another console has it elsewhere: whether it's to be slid there (under 500 away, on its walk). */
s32 func_0067AB60(Thing *t);
#ifdef NON_MATCHING   /* branch layout */
#ifndef VERSION_F2
s32 func_0067AB60(Thing *t) {
    f32 d;

    if (t->pull.act[0] == 1) {
        switch (t->pull.act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            func_00340560((Vec3 *)t->pull.step, (Vec3 *)t->pull.pos, (Vec3 *)t->pos);
            d = func_00191690(t->pull.step);
            t->pull.turn = t->pull.rot - t->rot[1];
            if (d >= 500.0f) {
                return 0;
            }
            if (d <= 200.0f) {
                t->pull.walk = 0;
            } else {
                t->pull.walk = 1;
            }
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0067AB60(Thing *t) {
    f32 temp_f0;
    s32 var_v0;
    s32 temp_v1;

    var_v0 = 0;
    if (t->pull.act[0] != 1) {
        goto block_9;
    }
    temp_v1 = t->pull.act[1];
    if (temp_v1 >= 0x16U) {
        goto block_9;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 10: goto swNone_10;
    case 11: goto swNone_11;
    case 12: goto swNone_12;
    case 13: goto swNone_13;
    case 14: goto swNone_14;
    case 17: goto swNone_17;
    case 18: goto swNone_18;
    case 19: goto swNone_19;
    case 20: goto swNone_20;
    case 21: goto swNone_21;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 7: goto swNone_7;
    case 8: goto swNone_8;
    case 9: goto swNone_9;
    case 15: goto swNone_15;
    case 16: goto swNone_16;
    }
swNone_0:;
swNone_1:;
swNone_4:;
swNone_5:;
swNone_6:;
swNone_10:;
swNone_11:;
swNone_12:;
swNone_13:;
swNone_14:;
swNone_17:;
swNone_18:;
swNone_19:;
swNone_20:;
swNone_21:;
    func_00340560((Vec3 *)t->pull.step, (Vec3 *)t->pull.pos, (Vec3 *)t->pos);
    temp_f0 = func_00191690(t->pull.step);
    t->pull.turn = t->pull.rot - t->rot[1];
    if (temp_f0 < 500.0f) {
        goto block_5;
    }
    return 0;
block_5:
    if (!(temp_f0 <= 200.0f)) {
        goto block_7;
    }
    t->pull.walk = 0;
    goto block_8;
block_7:
    t->pull.walk = 1;
block_8:
    var_v0 = 1;
swNone_2:;
swNone_3:;
swNone_7:;
swNone_8:;
swNone_9:;
swNone_15:;
swNone_16:;
block_9:
    return var_v0;
}
#endif
#endif

/* It is slid there (func_0066A7A0). */
void func_0067AC20(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x25;
    t->act[2] = 0;
}

/* It goes through the door it is at. */
void func_0067AC40(Thing *t) {
    t->act[0] = 7;
    if (t->unkAD0 >= 0x10) {
        t->act[1] = 1;
    } else {
        t->act[1] = 0;
    }
}

/* (Its hit elsewhere) it staggers. */
void func_0067AC70(Thing *t, u8 a);
#ifdef NON_MATCHING   /* branch layout */
void func_0067AC70(Thing *t, u8 a) {
    if (a == 0) {
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006782F0(t);
    }
}
#endif

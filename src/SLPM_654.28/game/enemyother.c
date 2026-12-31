/* (Online) What the consoles need to tell each other about enemies and items: small parts of enemynet.c's and flags.c's receivers. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_003E8230[][0x1170];     /* the NPCs */
extern EnemySet D_0071A030[];
extern Thing D_003FFCA0[];
extern u8 D_0071A000[0x30];         /* the message (enemynet.c) */
extern u8 D_006F7B20[];             /* by kind: seconds until it looks for someone else */
extern u8 D_0023BF7C;               /* frames per game frame */

#define MSG8(o) (*(u8 *)&D_0071A000[o])

s32 func_001AF510(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_006050D0(Thing *t);
void func_005F37D0(Thing *t);
void func_006994D0(Thing *t);
void func_006A1660(Thing *t);
void func_0064B1F0(Thing *t);
void func_0062C1D0(Thing *t);
s8 func_005CD370(f32 *out, s8 a, s8 b);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
void func_00578910(Thing *t, EnemySet *e);
void *func_00651300(s32 id);
void func_00584000(DrawObjFull *o, u16 slot);
s32 func_00584150(DrawObjFull *o, u16 slot);
void func_005843B0(DrawObjFull *o, u16 slot);
s32 func_00584440(DrawObjFull *o, u16 slot);
void func_00585750(DrawObjFull *o, u16 i, f32 *pos);
void func_005858C0(u16 i);

/* Whom it goes for: v & 0x7F, with 0x80 an NPC. */
void func_0060D780(Thing *t, u8 v);
#ifdef NON_MATCHING   /* first draft */
void func_0060D780(Thing *t, u8 v) {
    t->unkC26 = v & 0x7F;
    if (v & 0x80) {
        t->unkC25 = 1;
        t->target = D_003E8230[t->unkC26 % 10];
    } else {
        t->unkC25 = 0;
        t->target = &D_00476DD0[t->unkC26 & 3];
    }
}
#endif

/* It was hit by the one it goes for now (its set's 0x20): it notices him, or who has hold of him, and nobody else. 1 done. */
s32 func_00605A10(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00605A10(Thing *t) {
    EnemySet *e = &D_0071A030[t->set];
    DrawObjFull *p;
    s16 s;

    if (!(e->unk45 & 0x20)) {
        return 0;
    }
    e->unk45 &= ~0x20;
    s = D_006F7B20[t->kind];
    if (s == 0) {
        return 0;
    }
    func_006050D0(t);
    t->unkC30 = s * (s16)(60 / D_0023BF7C);
    t->unkC32 = 300 / D_0023BF7C;
    t->unkC94 |= 0x20;
    p = &D_00476DD0[t->unkC26];
    if (FIELD(p, u8, 2) == 0) {
        t->target = &D_00476DD0[FIELD(p, u8, 6)];
        t->unkC25 = 0;
    } else {
        t->target = D_003E8230[FIELD(p, u8, 6)];
        t->unkC25 = 1;
    }
    FIELD(t, s16, 0xBF8 + (u8)t->unkC25 * 20 + t->unkC26 * 2) = 0x1FFF;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A075[];

s32 func_00605A10(Thing *t) {
    DrawObjFull *temp_v1_2;
    s64 temp_s0;
    u8 *temp_a1;

    u8 temp_v1;

    temp_a1 = D_0071A075 + (t->set * 0x60);
    temp_v1 = *temp_a1;
    if (!(temp_v1 & 0x20)) {
        return 0;
    }
    *temp_a1 = temp_v1 & 0xDF;
    temp_s0 = (s16)(D_006F7B20[t->kind]);
    if (temp_s0 == 0) {
        return 0;
    }
    func_006050D0(t);
    t->unkC30 = temp_s0 * (s16)(s64)(0x3C / (s32)D_0023BF7C);
    t->unkC32 = (s16)(0x12C / (s32)D_0023BF7C);
    t->unkC94 |= 0x20;
    temp_v1_2 = &D_00476DD0[t->unkC26];
    if (temp_v1_2->type == 0) {
        t->target = &D_00476DD0[temp_v1_2->unk6];
        t->unkC25 = 0;
    } else {
        t->target = (u8 *)D_003E8230 + (temp_v1_2->unk6 * 0x1180);
        t->unkC25 = 1;
    }
    FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) = 0x1FFF;
    return 1;
}
#endif
#endif

/* Does what another console says of this enemy still hold? Not for a zombie that is dead or (its set's 1) gone. */
s32 func_0060EF90(EnemySet *e, Thing *t, u8 mode) {
    if (t == NULL) {
        return 1;
    }
    if (mode == 0) {
        return 1;
    }
    if (mode == 1) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (e->unk45 & 1) {
                return 0;
            }
            if (t->act[0] == 5) {
                return 0;
            }
        }
        return 1;
    }
    if (mode == 2) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (e->unk45 & 1) {
                return 0;
            }
        }
        return 1;
    }
    if (mode == 3) {
        if (t->kind == 1) {
            if (t->act[0] == 7) {
                return 0;
            }
            if (e->unk45 & 1) {
                return 0;
            }
        }
    }
    return 1;
}

void func_00577EE0(Thing *t) {
    switch (t->kind) {
    case 0:
        func_005F37D0(t);
        break;
    case 6:
        func_006994D0(t);
        break;
    case 7:
        func_006A1660(t);
        break;
    case 0x12:
        func_0064B1F0(t);
        break;
    case 0x24:
        func_0062C1D0(t);
        break;
    }
}

/* The enemy of the set e has gone through a door into room. */
void func_00576B30(EnemySet *e, u8 room, u8 door) {
    f32 pos[3];
    s8 bit;

    if (func_001AF510() && e->unk2B != 1) {
        if (func_005CD370(pos, room, e->room) < 0) {
            pos[0] = e->pos[0];
            pos[1] = e->pos[1];
            pos[2] = e->pos[2];
        }
        MSG8(0) = 0x33;
        MSG8(1) = 0xE;
        MSG8(3) = e->index;
        bit = 0;
        MSG8(4) = room;
        MSG8(5) = door;
        func_0060E940(pos, &MSG8(6), 0, &bit);
        func_001AF000(8, D_0071A000, 0, 4);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->room = room;
        e->door = door;
        e->unk39 = 0;
        if (e->obj != 0xFF) {
            func_00578910(&D_003FFCA0[e->obj], e);
        }
    }
}

/* Who (a player, or from 4 on an NPC) does what with the item i. */
void func_00585490(u16 i, u8 who, u8 what, u8 *data) {
    DrawObjFull *o;

    if (func_001AF510()) {
        if (who < 4) {
            o = &D_00476DD0[who];
        } else {
            o = func_00651300(who - 4);
        }
        switch (what) {
        case 0:
            func_00584000(o, i);
            break;
        case 1:
            func_00584150(o, i);
            break;
        case 2:
            func_005843B0(o, i);
            break;
        case 3:
            func_00585750(o, i, (f32 *)data);
            break;
        case 4:
            func_005858C0(i);
            break;
        case 5:
            func_00584440(o, i);
            break;
        }
    }
}


f32 func_00191690(const f32 *v);
void func_00340560(void *d, const void *a, const void *b);

/* Another console has it elsewhere: whether it's to be slid there, and what it does then (kind 0, then kind 0x24). */
s32 func_005F3840(Thing *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_005F3840(Thing *t) {
    f32 d;

    if (t->unkBA3 != 0 || FIELD(t, u8, 0xCCB) != 0 || t->pull.act[0] != 1) {
        return 0;
    }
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
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 18:
    case 19:
    case 20:
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        d = func_00191690(t->pull.step);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (d <= 10.0f || !(d < 500.0f)) {
            return 0;
        }
        if (d <= 200.0f) {
            t->pull.walk = 0;
        } else {
            t->pull.walk = 1;
        }
        return 1;
    }
    return 0;
}
#endif

void func_005F3930(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x15;
    t->act[2] = 0;
    t->act[3] = 0;
}

s32 func_0062C240(Thing *t);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_0062C240(Thing *t) {
    f32 d;

    if (t->unkBA3 != 0 || FIELD(t, u8, 0xCCB) != 0 || t->pull.act[0] != 1) {
        return 0;
    }
    if (t->pull.act[1] < 12) {
        func_00340560(t->pull.step, t->pull.pos, t->pos);
        d = func_00191690(t->pull.step);
        t->pull.turn = t->pull.rot - t->rot[1];
        if (!(d < 500.0f)) {
            return 0;
        }
        if (d <= 200.0f) {
            t->pull.walk = 0;
        } else {
            t->pull.walk = 1;
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0062C240(Thing *t) {
    f32 temp_f0;

    s32 var_v0;

    var_v0 = 0;
    if (t->visible != 0) {
        goto block_2;
    }
    return 0;
block_2:
    if (t->unkBA3 != 0) {
        return var_v0;
    }
    if (FIELD(&t->pull, u8, 0x27) != 0) {
        return var_v0;
    }
    if (t->pull.act[0] != 1) {
        return var_v0;
    }
    if (t->pull.act[1] >= 9) {
        return var_v0;
    }
    switch (t->pull.act[1]) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    case 8: goto swNone_8;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_6:;
swNone_7:;
swNone_8:;
    func_00340560(t->pull.step, t->pull.pos, t->pos);
    temp_f0 = func_00191690(t->pull.step);
    t->pull.turn = t->pull.rot - t->rot[1];
    if (temp_f0 <= 10.0f) {
        return 0;
    }
    if (temp_f0 < 500.0f) {
        if (!(temp_f0 <= 200.0f)) {
            goto block_12;
        }
        t->pull.walk = 0;
        var_v0 = 1;
        return var_v0;
    }
    return 0;
    if (!(temp_f0 <= 200.0f)) {
        goto block_12;
    }
    t->pull.walk = 0;
    var_v0 = 1;
    return var_v0;
block_12:
    t->pull.walk = 1;
    var_v0 = 1;
    return var_v0;
}
#endif
#endif

void func_0062C320(Thing *t) {
    t->act[0] = 1;
    t->act[1] = GAME(0x13, 0xC);
    t->act[2] = 0;
    t->act[3] = 0;
}

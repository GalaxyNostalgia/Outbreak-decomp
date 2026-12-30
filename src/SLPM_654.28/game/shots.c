#include "common.h"
#include "vecinl.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "shot.h"
#include "thing.h"
#include "effect.h"

/* The shots and thrown things in flight (gunfire.c makes them), each frame. */

f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s8 func_00584800(u8 i);
void func_005A9960(void *o, s32 id, u8 kind);
void func_001B79B0(void *t, s32 se, s32 a);

void func_0018F7C0(f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00346CD0(s16 *ang, const f32 *from, const f32 *to);
void func_00548520(Thing *o, Shot *t, s32 stage, f32 *pos, s32 delay);
Shot *func_00551E30(s32 where);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void func_00680330(DrawObjFull *o, f32 *pos);

extern u8 D_30659C[];           /* 30 frames a second */
extern u8 D_0023BF7C;           /* frames a step */

/* Shot t goes back to the free ones; 0 if they are all there already. */
s32 func_00551F20(Shot *t) {
    extern Shot *D_00386850[0x40];
    extern s16 D_0023BDA4;          /* free */
    extern Shot *D_0023BDA8;        /* last */
    extern Shot *D_0023BDAC;        /* first */

    if (D_0023BDA4 == 0x40) {
        return 0;
    }
    t->active = 0;
    D_00386850[D_0023BDA4] = t;
    D_0023BDA4++;
    if (D_0023BDAC == t) {
        if (t->next == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BDAC = t->next;
        }
        return 1;
    }
    if (D_0023BDA8 == t) {
        if (t->prev == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BDA8 = t->prev;
        }
        return 1;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    return 1;
}

/* Shot t ends. */
void func_00552BA0(Shot *t) {
    t->active = 0;
    t->visible = 0;
    func_00551F20(t);
}

/* Kinds 0, 3, 4, 5: only shown. */
void func_00552BB0(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        break;
    case 1:
        break;
    }
}

/* Kind 1, a bullet: its second frame ends it when it hit something (0x117-0x11A: who and what),
   else its attack goes on (+ 0x100). */
void func_00552BF0(Shot *t) {
    s8 w = func_00584800(t->item);

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        break;
    case 1:
        t->act[0]++;
        if (t->unk116 != 0) {
            if ((t->unk117[0] != 0xFF && t->unk117[1] != 0xFF) ||
                (t->unk117[2] != 0xFF && t->unk117[3] != 0xFF)) {
                t->unk116 = 0;
                t->unk115 |= 1;
                t->unk12 = 1;
                break;
            }
        }
        func_005A9960(t, D_006E5940[w].unk6[0] + 0x100, 0);
        break;
    }
}

/* Kind 2, a blow with the thing in hand: goes with it until it hits or its owner stops. */
void func_00552CF0(Shot *t) {
    DrawObjFull *o = t->owner;
    ItemObj *it;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 0;
    case 1:
        if (t->unk13F != 0 || (it = D_003967D0[t->item].obj) == NULL || (o->unkF4[0x115 - 0xF4] & 1)) {
            t->act[0]++;
            t->unk115 |= 1;
            t->unk12 = 1;
            o->unkF4[0x115 - 0xF4] &= 0xFE;
            break;
        }
        *(Vec3 *)t->pos = *(Vec3 *)it->pos;
        t->mtx = *(Mat44 *)((ItemObj *)D_003967D0[t->item].obj)->mat;
        break;
    }
}

/* Kind 0xA: until it hits. */
void func_00553E80(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
    case 1:
        if (t->unk13F != 0) {
            t->act[0]++;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Kind 0xB: rises and falls for 3 seconds, or until it hits. */
void func_00553EF0(Shot *t) {
    extern f32 D_00239D50;
    extern f32 D_00239D58;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->vel[1] = D_00239D50;
        t->acc[1] = D_00239D58;
        t->unkC = 60 / D_0023BF7C * 3;
    case 1:
        t->pos[1] += t->vel[1];
        t->vel[1] += t->acc[1];
        if (t->unk13F != 0 || --t->unkC <= 0) {
            t->act[0]++;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Kind 0xE: from its owner, 10 frames. */
void func_00553300(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->unkC = 10;
        *(Vec3 *)t->unk44 = *(Vec3 *)((DrawObjFull *)t->owner)->unk38;
        break;
    case 1:
        if (--t->unkC <= 0) {
            func_00552BA0(t);
        }
        break;
    }
}

void func_00552DF0(Shot *t);
void func_00552FA0(Shot *t);
void func_005531F0(Shot *t);
void func_00553390(Shot *t);
void func_005534E0(Shot *t);
void func_00553990(Shot *t);
void func_005539F0(Shot *t);
void func_00553FD0(Shot *t);
void func_00554280(Shot *t);
void func_00554440(Shot *t);
void func_005544E0(Shot *t);

/* A shot each frame: ends when its time (0x12) is up, else by its kind. */
#ifndef VERSION_F2
void func_00552940(Shot *t) {
    if (--t->unk12 == 0) {
        func_00552BA0(t);
        return;
    }
    switch (t->kind) {
    case 0:
        func_00552BB0(t);
        break;
    case 1:
        func_00552BF0(t);
        break;
    case 2:
        func_00552CF0(t);
        break;
    case 3:
        func_00552BB0(t);
        break;
    case 4:
        func_00552BB0(t);
        break;
    case 5:
        func_00552BB0(t);
        break;
    case 6:
        func_00552DF0(t);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        func_005539F0(t);
        break;
    case 0xA:
        func_00553E80(t);
        break;
    case 0xB:
        func_00553EF0(t);
        break;
    case 0xC:
        func_00552FA0(t);
        break;
    case 0xD:
        func_005531F0(t);
        break;
    case 0xE:
        func_00553300(t);
        break;
    case 0xF:
        func_00553FD0(t);
        break;
    case 0x10:
        func_00553390(t);
        break;
    case 0x11:
        func_005534E0(t);
        break;
    case 0x12:
        func_00554280(t);
        break;
    case 0x13:
        func_00553990(t);
        break;
    case 0x14:
        func_00554440(t);
        break;
    case 0x64:
        func_005544E0(t);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00552730(u8 *arg0);
void F2_func_00553F40(Shot *arg0);
void F2_func_00553FE0(Shot *arg0);
void F2_func_005540D0(Shot *arg0);
void F2_func_005541A0(Shot *arg0);
void F2_func_00554250(Shot *arg0);
void F2_func_005542A0(Shot *arg0);

void func_00552940(Shot *t) {
    t->unk12--;
    if (t->unk12 == 0) {
        func_00552BA0(t);
        return;
    }
    switch (t->kind) {
    case 0:
        func_00552BB0(t);
        break;
    case 1:
        func_00552BF0(t);
        break;
    case 2:
        F2_func_00552730((u8 *)t);
        break;
    case 3:
        func_00552BB0(t);
        break;
    case 4:
        func_00552BB0(t);
        break;
    case 5:
        func_00552BB0(t);
        break;
    case 6:
        func_00552DF0(t);
        break;
    case 9:
        func_005539F0(t);
        break;
    case 0xB:
        func_00553EF0(t);
        break;
    case 0xC:
        func_00552FA0(t);
        break;
    case 0xD:
        func_005531F0(t);
        break;
    case 0xE:
        func_00553300(t);
        break;
    case 0xF:
        func_00553FD0(t);
        break;
    case 0x10:
        func_00553390(t);
        break;
    case 0x11:
        func_005534E0(t);
        break;
    case 0x12:
        func_00554280(t);
        break;
    case 0x13:
        func_00553990(t);
        break;
    case 0x14:
        func_00554440(t);
        break;
    case 0x15:
        F2_func_00553F40(t);
        break;
    case 0x16:
        F2_func_00553FE0(t);
        break;
    case 0x65:
        F2_func_005540D0(t);
        break;
    case 0x66:
        F2_func_005541A0(t);
        break;
    case 0x67:
        F2_func_00554250(t);
        break;
    case 0x68:
        F2_func_005542A0(t);

        break;
    }
}
#endif

/* Moves shot t by its velocity, turned as it is. */
void func_00553170(Shot *t);
void func_00553170(Shot *t) {
    Vec3 v;
    f32 m[16];

    func_0018F7C0(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    func_001913A0(&v.x, t->vel, m);
    vec_add(t->pos, (f32 *)&v);
}

typedef struct {
    s8 kind;            /* the shot's, from 6 */
    s8 unk1;
    s8 attack;
    s8 unk3[2];
} Spit;
typedef struct {
    s16 x, y, z, w;
} Rot4;
typedef struct {
    s32 v[16];
} MtxWords;

/* A blob of thing t's spit at pos (its kinds: D_006D56A0), if the thing is where we are. */
#ifndef VERSION_F2
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which) {
    extern Spit D_006D56A0[];
    extern u16 D_003065AC[];
    extern s16 D_0023BDA4;          /* free */
    extern u8 D_00341EB0[];
    void func_00552940(Shot *t);
    Shot *p;

    if (t->scenario == D_003065AC[0] && (p = func_00551E30(1)) != NULL) {
        p->active = 1;
        p->type = 9;
        p->item = kind;
        p->kind = D_006D56A0[kind].kind;
        p->kind += 6;
        p->weapon = which;
        p->unk30 = D_006D56A0[kind].unk1;
        p->update = func_00552940;
        p->draw = D_00341EB0;
        p->owner = t;
        p->unk24 = t;
        p->unk31 = 0x40 - D_0023BDA4;
        p->unk12 = 0xB4;
        *(Vec3 *)p->pos = *(Vec3 *)pos;
        *(Rot4 *)p->rot = *(Rot4 *)rot;
        *(MtxWords *)&p->mtx = *(MtxWords *)m;
        p->vel[2] = p->vel[0] = p->vel[1] = 0.0f;
        func_005A9960(p, D_006D56A0[kind].attack, 1);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_0023BDA4;
extern u8 D_00341EB0[];
extern u8 D_006D56A2[];
extern u8 F2_D_00717590[];
extern u8 F2_D_00717591[];

void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which) {
    Mat44 *var_a3;
    Shot *temp_v0;
    f32 *var_s4;
    f32 temp_v1;
    s32 temp_v0_2;

    s32 var_a2;

    var_s4 = m;
    if ((t->scenario == D_00306590.unk1C) && ((kind & 0xFF) < 0xB)) {
        temp_v0 = func_00551E30(1);
        if (temp_v0 != NULL) {
            temp_v0->active = 1;
            temp_v0->type = 9;
            temp_v0_2 = (kind & 0xFF) * 4;
            temp_v0->item = kind;
            var_a3 = &temp_v0->mtx;
            var_a2 = 8;
            temp_v0->kind = (u8)FIELD((F2_D_00717590 + temp_v0_2), s8, 0);
            temp_v0->weapon = which;
            temp_v0->unk30 = (u8)FIELD((F2_D_00717591 + temp_v0_2), s8, 0);
            temp_v0->update = func_00552940;
            temp_v0->draw = D_00341EB0;
            temp_v0->owner = t;
            temp_v0->unk24 = t;
            temp_v0->unk31 = 0x40 - D_0023BDA4;
            temp_v0->unk12 = 0xB4;
            temp_v0->pos[0] = FIELD(pos, f32, 0);
            temp_v0->pos[1] = FIELD(pos, f32, 4);
            temp_v0->pos[2] = FIELD(pos, f32, 8);
            temp_v0->rot[0] = FIELD(rot, s16, 0);
            temp_v0->rot[1] = FIELD(rot, s16, 2);
            temp_v0->rot[2] = FIELD(rot, s16, 4);
            temp_v0->rot[3] = FIELD(rot, s16, 6);
            do {
                var_a2 -= 1;
                temp_v1 = FIELD(var_s4, f32, 4);
                var_a3->m[0][0] = FIELD(var_s4, f32, 0);
                var_s4 = (f32 *)((u8 *)var_s4 + 8);
                var_a3->m[0][1] = temp_v1;
                var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
            } while (var_a2 > 0);
            temp_v0->vel[1] = 0.0f;
            temp_v0->vel[0] = 0.0f;
            temp_v0->vel[2] = 0.0f;
            func_005A9960((Thing *) temp_v0, (s32)FIELD((D_006D56A2 + temp_v0_2), u8, 0), 1);
        }
    }
}
#endif

/* The same without its sound. */
#ifndef VERSION_F2
void func_00552680(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which) {
    extern Spit D_006D56A0[];
    extern u16 D_003065AC[];
    extern s16 D_0023BDA4;          /* free */
    extern u8 D_00341EB0[];
    void func_00552940(Shot *t);
    Shot *p;

    if (t->scenario == D_003065AC[0] && (p = func_00551E30(1)) != NULL) {
        p->active = 1;
        p->type = 9;
        p->item = kind;
        p->kind = D_006D56A0[kind].kind;
        p->kind += 6;
        p->weapon = which;
        p->unk30 = D_006D56A0[kind].unk1;
        p->update = func_00552940;
        p->draw = D_00341EB0;
        p->owner = t;
        p->unk24 = t;
        p->unk31 = 0x40 - D_0023BDA4;
        p->unk12 = 0xB4;
        *(Vec3 *)p->pos = *(Vec3 *)pos;
        *(Rot4 *)p->rot = *(Rot4 *)rot;
        *(MtxWords *)&p->mtx = *(MtxWords *)m;
        p->vel[2] = p->vel[0] = p->vel[1] = 0.0f;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00552680(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which) {
    Mat44 *var_a2;
    Shot *temp_v0;
    f32 *var_s4;
    f32 temp_v1;
    s32 temp_a1;

    s32 var_a1;

    var_s4 = m;
    if ((t->scenario == D_00306590.unk1C) && ((kind & 0xFF) < 0xB)) {
        temp_v0 = func_00551E30(1);
        if (temp_v0 != NULL) {
            temp_v0->active = 1;
            temp_v0->type = 9;
            temp_a1 = (kind & 0xFF) * 4;
            temp_v0->item = kind;
            var_a2 = &temp_v0->mtx;
            var_a1 = 8;
            temp_v0->kind = (u8)FIELD((F2_D_00717590 + temp_a1), s8, 0);
            temp_v0->weapon = which;
            temp_v0->unk30 = (u8)FIELD((F2_D_00717591 + temp_a1), s8, 0);
            temp_v0->update = func_00552940;
            temp_v0->draw = D_00341EB0;
            temp_v0->owner = t;
            temp_v0->unk24 = t;
            temp_v0->unk31 = 0x40 - D_0023BDA4;
            temp_v0->unk12 = 0xB4;
            temp_v0->pos[0] = FIELD(pos, f32, 0);
            temp_v0->pos[1] = FIELD(pos, f32, 4);
            temp_v0->pos[2] = FIELD(pos, f32, 8);
            temp_v0->rot[0] = FIELD(rot, s16, 0);
            temp_v0->rot[1] = FIELD(rot, s16, 2);
            temp_v0->rot[2] = FIELD(rot, s16, 4);
            temp_v0->rot[3] = FIELD(rot, s16, 6);
            do {
                var_a1 -= 1;
                temp_v1 = FIELD(var_s4, f32, 4);
                var_a2->m[0][0] = FIELD(var_s4, f32, 0);
                var_s4 = (f32 *)((u8 *)var_s4 + 8);
                var_a2->m[0][1] = temp_v1;
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
            } while (var_a1 > 0);
            temp_v0->vel[1] = 0.0f;
            temp_v0->vel[0] = 0.0f;
            temp_v0->vel[2] = 0.0f;
        }
    }
}
#endif

/* A blob spat at our character: falls faster and faster; where it lands it breaks into four. */
void func_00552FA0(Shot *t) {
    extern DrawObjFull D_00476DD0[8];
    extern f32 D_00239D5C;          /* -1.4 */
    extern f32 D_00239CCC;          /* 0.01 */
    f32 m[16];
    s16 ang[4];
    u8 kind;
    s16 i;

    func_0018F7C0(m);
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->vel[0] = 0.0f;
        t->vel[1] = 15.0f;
        t->vel[2] = -9.0f;
        t->acc[0] = 0.0f;
        t->acc[1] = D_00239D5C;
        t->acc[2] = D_00239CCC;
        func_00346CD0(ang, D_00476DD0[0].unk38, t->pos);
        t->rot[1] = ang[1];
        t->rot[0] = 0;
        t->rot[2] = 0;
        func_005A9960(t, 0x1B, 1);
        func_00548520(t->owner, t, 0, NULL, 0);
        func_00548520(t->owner, t, 1, NULL, 0);
        break;
    case 1:
        func_00553170(t);
        t->vel[1] += t->acc[1];
        t->vel[2] += t->acc[2];
        if (!(t->vel[2] <= 0.0f)) {
            t->vel[2] = 0.0f;
            t->acc[2] = 0.0f;
        }
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        if (t->pos[1] <= t->floor) {
            t->act[0]++;
            t->pos[1] = t->floor;
            func_001B79B0(t->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                func_005524F0(t->unk24, (f32 *)&t->mtx, t->pos, t->rot, GAME(7, 3), i);
            }
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* One of the four (unk5: which way, a quarter turn each): falls back and down to the floor. */
void func_005531F0(Shot *t) {
    extern f32 D_00239D74;          /* -1.4 */
    extern f32 D_00239D78;          /* -0.4 */
    u8 kind;
    f32 m[16];

    func_0018F7C0(m);
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->vel[0] = 0.0f;
        t->vel[1] = 8.0f;
        t->vel[2] = -4.0f;
        t->acc[0] = 0.0f;
        t->acc[1] = D_00239D74;
        t->acc[2] = D_00239D78;
        t->rot[1] += (s16)(t->weapon << 14);
        break;
    case 1:
        func_00553170(t);
        t->vel[1] += t->acc[1];
        t->vel[2] += t->acc[2];
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        if (t->pos[1] <= t->floor) {
            t->act[0]++;
            t->pos[1] = t->floor;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Kind 0xE: 400 back at first, then until it hits. */
void func_00553990(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->pos[2] -= 400.0f;
        break;
    case 1:
        if (t->unk116 == 0) {
            t->unkC--;
        }
        break;
    }
}

/* Another kind of spit, to two or four sides. */
void func_00553390(Shot *t) {
    extern f32 D_00239D74;          /* -1.4 */
    extern f32 D_00239D7C;          /* 0.2 */
    u8 kind;
    f32 m[16];

    func_0018F7C0(m);
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->vel[0] = 0.0f;
        t->vel[1] = 4.0f;
        t->vel[2] = 8.0f;
        t->acc[0] = 0.0f;
        t->acc[1] = D_00239D74;
        t->acc[2] = D_00239D7C;
        t->rot[1] += (s16)(t->weapon << 14);
        func_00548520(t->owner, t, 0, NULL, 0);
        func_00548520(t->owner, t, 1, NULL, 0);
        break;
    case 1:
        func_00553170(t);
        t->vel[1] += t->acc[1];
        t->vel[2] += t->acc[2];
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        if (t->pos[1] <= t->floor) {
            t->act[0]++;
            t->pos[1] = t->floor;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Spit thrown up in an arc (unk5: its number; 0xFF one that starts harmless): what it hits or
   where it falls (act[3]: 1 water, 2 something), it splashes. */
void func_005534E0(Shot *t) {
    extern f32 D_006D5520[4];
    extern f32 D_006D5540[4];
    extern f32 D_006D5560[6];
    extern f32 D_006D5590[5];
    extern f32 D_006D55C0[6];
    extern f32 D_006D5530[4];
    extern f32 D_006D5550[4];
    extern f32 D_006D5578[6];
    extern f32 D_006D55A4[5];
    extern f32 D_006D55D8[6];
    typedef struct {
        f32 x, y, z, w;
    } Vec4;
    u8 kind;
    f32 p[3];
    f32 m[16];
    u8 r;

    func_0018F7C0(m);
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->act[3] = 0;
        if (t->weapon != 0xFF) {
            t->vel[0] = D_006D5520[t->weapon % 4];
            t->vel[1] = D_006D5540[t->weapon % 4];
            t->vel[2] = D_006D5560[t->weapon % 6];
            t->acc[0] = 0.0f;
            t->acc[1] = D_006D5590[t->weapon % 5];
            t->acc[2] = D_006D55C0[t->weapon % 6];
            func_005A9960(t, 0x50, 1);
            t->rot[1] = 0;
        } else {
            r = ((u8 *)t->owner)[GAME(0xCF2, 0xD0A)];
            t->vel[0] = D_006D5530[r % 4];
            t->vel[1] = D_006D5550[r % 4];
            t->vel[2] = D_006D5578[r % 6];
            t->acc[0] = 0.0f;
            t->acc[1] = D_006D55A4[r % 5];
            t->acc[2] = D_006D55D8[r % 6];
            t->unkC = 30 / D_0023BF7C;
            t->rot[1] = 0;
        }
        t->rot[0] = 0;
        t->rot[2] = 0;
        if (t->weapon == 0 || t->weapon == 0xFF) {
            func_00548520(t->owner, t, 0, NULL, 0);
        }
        func_00548520(t->owner, t, 1, NULL, 0);
        t->unk1AC[3] = 50.0f;
        t->unk1AC[0] = 0.0f;
        t->unk1AC[1] = 0.0f;
        t->unk1AC[2] = 0.0f;
        *(Vec4 *)t->unk1BC = *(Vec4 *)t->unk1AC;
        break;
    case 1:
        if (t->unk116 != 0) {
            t->act[0] = 3;
            t->act[3] = 2;
            t->unk115 |= 1;
            break;
        }
        if (t->weapon == 0xFF && --t->unkC <= 0) {
            func_005A9960(t, 0x50, 1);
            t->weapon = 0;
        }
        func_00553170(t);
        t->vel[0] += t->acc[0];
        t->vel[1] += t->acc[1];
        t->vel[2] += t->acc[2];
        if (t->vel[1] <= 0.0f) {
            *(Vec3 *)p = *(Vec3 *)t->pos;
            p[1] += 200.0f;
            t->floor = func_005E5B40(p, &kind, 0x81);
            if (kind != 0x81) {
                t->floor = func_005E5B40(p, &kind, 0xFF);
            }
            if (t->pos[1] < t->floor) {
                t->act[0]++;
                t->pos[1] = t->floor;
                t->unkC = 180 / D_0023BF7C;
                func_00548520(t->owner, t, 2, NULL, 0);
                if (kind == 0x81) {
                    t->act[3] = 1;
                    func_00548520(t->owner, t, 3, NULL, 0);
                }
            }
        }
        break;
    case 2:
        if (--t->unkC < 0) {
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    case 3:
        func_00552BA0(t);
        break;
    }
}

/* Spit that drips from its owner while it does it (its action 2). */
void func_00554280(Shot *t) {
    extern Vec3 D_006D5628;
    DrawObjFull *o = t->owner;
    u8 kind;
    Vec3 v;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        if (o->act[0] == 2 && o->act[1] == 0) {
            v = D_006D5628;
            func_001913A0(t->vel, &v.x, (f32 *)o->unk50);
        } else if (o->act[0] == 2 && o->act[1] == 2) {
            t->vel[2] = 0.0f;
            t->vel[1] = 0.0f;
            t->vel[0] = 0.0f;
        } else {
            t->act[0] = 0xFF;
            t->unk115 |= 1;
            t->unk12 = 1;
            break;
        }
        t->acc[1] = D_30659C[0] ? -1.0f : -0.5f;
        func_00548520((Thing *)o, t, 0, NULL, 0);
        func_00548520((Thing *)o, t, 1, NULL, 0);
    case 1:
        func_003404F0(t->pos, t->pos, t->vel);
        t->vel[1] += t->acc[1];
        t->floor = func_005E5B40(t->pos, &kind, 0xFF);
        if (t->pos[1] < t->floor) {
            func_001B79B0(o, 9, 0);
            t->act[0]++;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* A flash that stays 75 frames (effect 0x55), with its light. */
void func_00554440(Shot *t) {
    extern u8 D_006DE480[];

    if (t->act[0] == 0) {
        t->act[0] = 1;
        t->visible = 0;
        func_00620DA0(NULL, t->pos, D_006DE480[0x55], 0x55, 0, 0x1A193);
        t->unkC = t->unk12 = 75;
        func_00680330(t->owner, t->pos);
    }
    if (t->unkC-- < 0) {
        t->act[0]++;
        t->unk115 |= 1;
        func_00552BA0(t);
    }
}

/* A blast of kind k at pos (its kinds: D_006D56E8). */
void func_00552800(void *owner, f32 *m, f32 *pos, u8 k) {
    extern Spit D_006D56E8[];
    extern s16 D_0023BDA4;          /* free */
    extern u8 D_00341EB0[];
    Shot *p;

    if ((p = func_00551E30(1)) != NULL) {
        p->active = 1;
        p->type = 9;
        p->item = k;
        p->kind = D_006D56E8[k].kind;
        p->unk30 = D_006D56E8[k].unk1;
        p->update = func_00552940;
        p->draw = D_00341EB0;
        p->owner = owner;
        p->unk31 = 0x40 - D_0023BDA4;
        p->unk12 = -1;
        *(Vec3 *)p->pos = *(Vec3 *)pos;
        *(MtxWords *)&p->mtx = *(MtxWords *)m;
        p->vel[2] = p->vel[0] = p->vel[1] = 0.0f;
        func_005A9960(p, D_006D56E8[k].attack, 2);
    }
}

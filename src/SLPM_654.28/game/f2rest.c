#include "common.h"
#ifdef VERSION_F2
/* What only File 2 has and the drafts couldn't do (tools/dev/f2auto.py): written by hand from the asm for the PC. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "message.h"
#include "motion.h"

#define SET(t, type, off) FIELD(&D_0071A030[(t)->set], type, off)

extern void (*D_006E4A10[])(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00683590(void *o, u8 n);
void func_00551590(u8 how, u8 id, void *o);
void func_00554600(Thing *t, s32 n);
void func_00190CD0(f32 *a, const f32 *b);

/* ---- items ---- */
extern void *D_006D5C30[];                 /* an item thing's update, by its kind */
ItemInfo *func_00583E30(u8 i);
s16 F2_func_00345610(u8 *o, s32 id);        /* its model */
void func_00562F10(ItemObj *o);

/* Makes item thing o item id: its update and model; not seen without one. */
void func_00561160(ItemObj *o, u16 id) {
    if (o == NULL) {
        return;
    }
    FIELD(o, u16, 0x36) = id;
    FIELD(o, void *, 0x14) = D_006D5C30[(s8)func_00583E30(FIELD(o, u8, 0x240))->unk14];
    FIELD(o, u8, 1) = F2_func_00345610((u8 *)o, (s16)id) >= 0;
}

/* An item thing's update while it waits: not seen until its time is up, then the usual one. */
void F2_func_005677F0(u8 *o) {
    FIELD(o, u8, 1) = 0;
    if (--FIELD(o, s16, 0x10) == 0) {
        FIELD(o, u8, 1) = 1;
        FIELD(o, void *, 0x14) = (void *)func_00562F10;
    }
}

/* ---- effects ---- */
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00622660(Obj250L *p);
extern u8 F2_D_0071F59F;

/* Effect 0x41 on the ground under t's part, in that size. */
void F2_func_005B0640(u8 *t, s32 part, f32 size) {
    f32 *m = FIELD(FIELD(t, u8 *, 0x34), f32 *, 0x820 + part * 4);
    f32 at[3];
    Obj250L *p;

    at[0] = m[12];
    at[1] = FIELD(t, f32, 0x3C);
    at[2] = m[14];
    p = func_00620DB0(NULL, at, -1, 0x41, 0, 0x1A193, (void *)func_00622660);
    if (p != NULL && size != 1.0f) {
        p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = size;
    }
}

/* Effect 0x5F, 424 below t. */
void F2_func_005B3640(u8 *t) {
    f32 at[3];
    Obj250L *p;

    at[0] = FIELD(t, f32, 0x38);
    at[1] = FIELD(t, f32, 0x3C) - 424.0f;
    at[2] = FIELD(t, f32, 0x40);
    p = func_00620DB0(NULL, at, F2_D_0071F59F, 0x5F, -1, 0x1A193, (void *)func_00622660);
    if (p != NULL && p->parts[0] != NULL) {
        FIELD(p->parts[0], u32, 4) &= ~0x10000;
    }
}

/* ---- a scene's things ---- */
typedef struct {
    u8 unk0;
    u8 what;                /* 0x01: 0 put there, 1 seen or not, 2 a motion, 3 nothing */
    u16 time;               /* 0x02: in frames from the start; 0xFFFF ends the list */
    union {
        s32 i[8];
        f32 f[8];
        s16 h[16];
    } u;                    /* 0x04 */
} ThingCue;                 /* 0x24 bytes */

extern u8 *D_00360AE0[];                    /* [thing][7 lists] */
extern u8 *D_0023BE7C;

/* Each frame of a scene: what its things do now. */
void F2_func_005C2DA0(void) {
    ThingCue *(*lists)[7] = (ThingCue *(*)[7])D_00360AE0;
    s32 i, k;

    for (i = 0; i < D_0035FFD0.unk18; i++) {
        u8 *o = (u8 *)D_0035FFD0.things + i * 0x11A0;

        for (k = 0; k < 7; k++) {
            ThingCue *c = lists[i][k];
            u16 t, now;

            if (c == NULL) {
                continue;
            }
            now = FIELD(D_0023BE7C, u16, 8);
            t = c->time;
            if (D_00306590.unkC != 0) {
                t >>= 1;
                now >>= 1;
            }
            if (t == now) {
                switch (c->what) {
                case 0:
                    FIELD(o, u8, 0) = 1;
                    FIELD(o, u8, 1) = 1;
                    FIELD(o, f32, 0x20) = c->u.f[0];
                    FIELD(o, f32, 0x24) = c->u.f[1];
                    FIELD(o, f32, 0x28) = c->u.f[2];
                    FIELD(o, s16, 0x18) = (s16)(s32)(0.5f + 65536.0f * (f32)c->u.h[6] / 360.0f);
                    FIELD(o, s16, 0x1A) = (s16)(s32)(0.5f + 65536.0f * (f32)c->u.h[7] / 360.0f);
                    FIELD(o, s16, 0x1C) = (s16)(s32)(0.5f + 65536.0f * (f32)c->u.h[8] / 360.0f);
                    FIELD(o, ThingCue *, 0x1178) = c;
                    FIELD(o, u32, 0x118C) |= 2;
                    break;
                case 1:
                    FIELD(o, u8, 1) = c->u.i[0];
                    break;
                case 2:
                    FIELD(o, u32, 0x118C) |= 1;
                    FIELD(o, s32, 0x117C) = c->u.i[0];
                    break;
                }
                c++;
                if (c->time == 0xFFFF) {
                    c = NULL;
                }
            }
            lists[i][k] = c;
        }
    }
}

/* ---- enemies ---- */
void func_005AF010(Thing *t, s8 n);
s32 func_0060E0D0(Thing *t, u16 *motions);
extern void (*F2_D_00249DE0[])(Thing *t);
extern u16 F2_D_00249DF0[];
extern s16 F2_D_00726CF0[];                 /* how long they wait, by the set's 0x3E */

/* By act[2], its motions left alone. */
void F2_func_00683740(Thing *t) {
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    F2_D_00249DE0[t->act[2]](t);
}

void F2_func_00683BF0(Thing *t) {
    t->act[2]++;
    t->shadow = 1;
    t->unkD7A = 1;
    t->unkE = F2_D_00726CF0[SET(t, s16, 0x3E)];
    func_00678E60(t, 3, 0);
    func_0055C4E0(t);
}

void F2_func_00684150(Thing *t) {
    t->act[2]++;
    t->shadow = 1;
    t->unkD7A = 1;
    t->unkE = F2_D_00726CF0[SET(t, s16, 0x3E)];
    func_00679280(t, 0x1B, 0, 22.0f);
    FIELD(t, u8, 0x115) &= 0xFE;
    func_005A9960(t, 0x93, 1);
    func_00683590(t, SET(t, u8, 0x24));
}

void F2_func_00684390(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    func_005AF010(t, 3);
    if (SET(t, u8, 0x45) & 8) {
        func_00554600(t, 3);
    }
    func_00551590(2, (SET(t, u8, 0x24) - 0x10) & 0xFF, t);
    t->rot[1] = (s16)t->unkAC8;
    t->pos[0] = t->unkABC[0];
    t->pos[1] = t->unkABC[1];
    t->pos[2] = t->unkABC[2];
    t->unkD7C = 0;
    func_00678E60(t, 3, 0);
    func_0055C4E0(t);
    t->unkE = F2_D_00726CF0[SET(t, s16, 0x3E)];
}

/* A walk motion for t, as a motion number; 0 when it has none. (Three to choose from in File 2.) */
s32 func_00679430(Thing *t) {
    u16 m[4];
    s32 n;

    m[0] = F2_D_00249DF0[0];
    m[1] = F2_D_00249DF0[1];
    m[2] = F2_D_00249DF0[2];
    m[3] = 0;
    n = func_0060E0D0(t, m);
    return n != 0 ? n - 100 : 0;
}

/* By act[1]; the second kind can't be seen by the partners. */
void F2_func_00675710(Thing *t) {
    D_006E4A10[t->act[1]](t);
}

void F2_func_00675730(Thing *t) {
    D_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

extern void *F2_D_00720238[3];
extern void *F2_D_00720258[3];
void F2_func_00659200(u8 *t);

void F2_func_00658A80(u8 *t) {
    FIELD(t, u8, 0xBFC) = FIELD(t, u8, 8);
    FIELD(t, u8, 0xBFD) = FIELD(t, u8, 9);
    FIELD(t, u8, 0xA) = 0;
    FIELD(t, u8, 0xB) = 0;
    ((void (*)(u8 *))F2_D_00720238[FIELD(t, u8, 5)])(t);
    F2_func_00659200(t);
    FIELD(t, u8, 0xC54) = 1;
}

/* Hurt by who func_00605D80 says: from which side, the wound's look, then what its kind does; 1 it is down. */
s32 F2_func_006594C0(Thing *t) {
    DrawObjFull *who = func_00605D80(t);
    s16 h;

    t->unk11C = who;
    if (FIELD(t, u8, 0xB36) == 1) {
        FIELD(t, u8, 0xB36) = 0;
        FIELD(who, u8, 0xB36) = 6;
    }
    h = func_00346C50(t->pos, who->unk38);
    FIELD(t, u8, 0xB37) = (u32)((((h - t->rot[1]) & 0xFFFF) + 0x4000) & 0xFFFF) >> 15;
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x12);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(who);
    }
    return ((s32 (*)(Thing *, DrawObjFull *))F2_D_00720258[FIELD(t, u8, 5)])(t, who) & 0xFF;
}

/* A leap up to height h with speed v: how many frames until it is down again. */
void F2_func_0065A050(u8 *t, f32 h, f32 v) {
    f32 g = D_0023BF7C;

    FIELD(t, f32, 0xD1C) = v;
    FIELD(t, f32, 0xD0) = g;
    FIELD(t, s16, 0xE) = (s16)(s32)((v + func_00341860(v * v + 2.0f * g * h)) / g);
}

/* Whether pos is within the arc a (0x10000 the whole circle) around t's heading. */
s32 func_006055F0(Thing *t, const f32 *pos, u32 a) {
    s16 ang[4];
    u32 d;

    if (a == 0x10000) {
        return 1;
    }
    func_00346CD0(ang, t->pos, pos);
    d = ((u16)ang[1] + ((0x10000 - (u16)t->rot[1]) & 0xFFFF)) & 0xFFFF;
    return d < (a >> 1) || 0x10000 - (a >> 1) < d;
}

extern s16 D_0070F540[][10];
extern s16 D_0023BF04, D_0023BF08;
void F2_func_00612FE0(Thing *t, u32 far, s32 eye, f32 a, f32 b);       /* what it hears, */
void F2_func_00612E00(Thing *t, u32 far, s32 eye, f32 a, f32 b);       /* sees, */
void F2_func_00613180(Thing *t, f32 a, f32 b);                         /* and smells */

/* How much t notices everyone (unkBF8: players, NPCs, things), from its part d, by its kind of senses. */
void func_00604870(Thing *t, f32 a, f32 b, s32 far, u8 d) {
    s16 *n = (s16 *)t->unkBF8;
    f32 eye[3];
    f32 *m;
    s32 i, k;

    if (t->unkB9C == 1 || far == 0) {
        return;
    }
    if (t->unkC94 & 0x20) {
        if (--t->unkC30 >= 0) {                     /* (it knows whom it wants) */
            for (i = 0; i < 4; i++) {
                n[i] = 0;
            }
            for (i = 0; i < 20; i++) {
                n[10 + i] = 0;
            }
            n[t->unkC26 & 3] = 0x1FFF;
            if (--t->unkC32 < 0) {
                t->unkC32 = 0;
            }
            return;
        }
        t->unkC94 &= ~0x20;
        t->unkC30 = 0;
    }
    t->unkC32 = 0;
    m = FIELD(t->model, f32 *, 0x820 + d * 4);
    eye[0] = m[12];
    eye[1] = m[13];
    eye[2] = m[14];
    D_0023BF08 = -1;
    D_0023BF04 = 0x7FFF;
    for (i = 0; i < 3; i++) {
        for (k = 0; k < 10; k++) {
            D_0070F540[i][k] = 0;
        }
    }
    switch (t->unkBA4) {
    case 0:
        F2_func_00612E00(t, far, (s32)eye, a, b);
        break;
    case 1:
    case 2:
        F2_func_00612FE0(t, far, (s32)eye, a, b);
        F2_func_00612E00(t, far, (s32)eye, a, b);
        break;
    case 3:
        F2_func_00613180(t, a, b);
        break;
    case 4:
        F2_func_00612FE0(t, far, (s32)eye, a, b);
        F2_func_00612E00(t, far, (s32)eye, a, b);
        F2_func_00613180(t, a, b);
        break;
    case 5:
        F2_func_00612FE0(t, far, (s32)eye, a, b);
        F2_func_00613180(t, a, b);
        break;
    }
}

/* ---- motions ---- */
typedef struct {
    s16 unk0;
    u8 unk2;
    s8 again;               /* 0x03: the first two layers start over together */
    s16 motion;             /* 0x04 */
    s16 first;              /* 0x06: for layer 0 */
} KindMotion;

extern KindMotion F2_D_00750970[];
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_0055BE60(DrawObjFull *o, u16 layer, f32 speed);
s32 F2_func_00709D40(u8 *o, s32 how, s32 layer);
void func_0055BB70(DrawObjFull *o, s32 motion, s32 layer, f32 start, f32 blend);

/* Layer's motion n of the table: started, or gone on with when it is on already. */
void F2_func_0070E4B0(DrawObjFull *o, s16 n, u16 layer, f32 start) {
    u8 *l = (u8 *)o + layer * 0x20;
    KindMotion *k = &F2_D_00750970[n];
    s16 m = layer == 0 ? k->first : k->motion;
    f32 blend;

    if (FIELD(l, u16, 0x1F2) == m && n != 0x16 && n != 0x17) {
        func_0055BE60(o, layer, 1.0f);
    } else {
        blend = 16.0f;
        if (layer < 2) {
            switch (o->unk520) {
            case 8:
            case 9:
                blend = 0.0f;
                break;
            case 4:
            case 5:
            case 0x18:
            case 0x19:
                blend = 40.0f;
                break;
            }
        }
        if (o->unk520 == -1) {
            blend = 0.0f;
        }
        if ((func_0055B6D0(o, FIELD(o, MotionSet *, 0x51C), m, layer, start, blend) & 0xFF) == 0) {
            FIELD(l, u16, 0x1F2) = m;
        }
        if (layer < 2 ? k->again != 0 : (n != 0x21 && n != 0x24 && n != 0x28)) {
            FIELD(l, u8, 0x1F0) = 1;
            FIELD(l, u8, 0x370) = 1;
        }
        if (layer == 4) {
            FIELD(o, u8, 0xBC8) = 1;
        } else if (layer == 5) {
            FIELD(o, u8, 0xBC9) = 1;
        }
    }
    switch (layer) {
    case 0:
        o->unk520 = n;
        break;
    case 4:
        FIELD(o, u8, 0xBC6) = n;
        break;
    case 5:
        FIELD(o, u8, 0xBC7) = n;
        break;
    }
}

/* All its layers, by how it is (func_00709D40). */
void F2_func_00709C60(u8 *o, s32 how, f32 start) {
    f32 blend = 8.0f * D_0023BF7C;
    s32 i;

    if (FIELD(o, s16, 0x520) == -1) {
        blend = 0.0f;
    }
    for (i = 0; i < FIELD(o, u8, 0x522); i++) {
        func_0055BB70((DrawObjFull *)o, F2_func_00709D40(o, how, i), i, start, blend);
    }
    FIELD(o, s16, 0x520) = how;
    func_0055C4E0((Thing *)o);
}

/* Moves o by its motion's step (unk4E4), turned and in its size. */
void F2_func_006F76F0(u8 *o) {
    f32 m[16];
    f32 s[16];
    f32 v[3];

    func_0018F7C0(m);
    func_00340310(0, FIELD(o, s16, 0x92), 0, m);
    if (!(FIELD(o, u16, 0x546) & 8)) {
        func_0018F830(FIELD(o, f32, 0xB4), 1.0f, FIELD(o, f32, 0xBC), s);
        func_00190CD0(m, s);
    }
    FIELD(o, u16, 0x546) &= ~8;
    func_001913A0(v, (f32 *)(o + 0x4E4), m);
    FIELD(o, f32, 0x38) += v[0] * FIELD(o, f32, 0xF0);
    FIELD(o, f32, 0x3C) += v[1] * FIELD(o, f32, 0xF0);
    FIELD(o, f32, 0x40) += v[2] * FIELD(o, f32, 0xF0);
}

/* ---- the net ---- */
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
Thing *func_0060D670(EnemySet *e);

/* An enemy as another player's game sent it (m: act, heading, place in 16 bits each). */
Thing *F2_func_006EBE40(EnemySet *e, u8 *m) {
    s32 at[4];
    s8 bit = 0;
    Thing *t;
    s32 i;

    func_0060E9D0(at, m + 6, 0, &bit);
    t = func_0060D670(e);
    if (t == NULL) {
        return NULL;
    }
    for (i = 0; i < 4; i++) {
        t->act[i] = m[i];
    }
    t->rot[1] = FIELD(m, s16, 4);
    t->pos[0] = (f32)at[0];
    t->pos[1] = (f32)at[1];
    t->pos[2] = (f32)at[2];
    if (e->type == 1) {
        t->unkD48[0] = t->pos[0];
        t->unkD48[1] = t->pos[1];
        t->unkD48[2] = t->pos[2];
    }
    return t;
}
#endif

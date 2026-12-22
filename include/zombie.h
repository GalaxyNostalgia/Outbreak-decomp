#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* What the files of the zombies' actions (game/zombie*.c) share. */

typedef struct {
    u8 m[4];
} Motions4;

typedef struct {
    s16 v[4];
} Rot4;

void func_00191590(f32 *v, f32 a);
u16 func_001ADEF0(s32 n);
void func_001B79B0(Thing *t, s32 sound, s32 a);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(Rot4 *out, f32 *from, f32 *to);
void func_00540260(Thing *t, u8 a);
void func_005403E0(s32 id, s32 on);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *which);
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
void func_00551590(u8 how, u8 id, void *o);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
void *func_00551B00(s32 n, f32 *pos);
s32 func_00551C20(s32 id);
void func_00554600(Thing *t, s32 n);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s32 se);
void func_00576820(Thing *t, u8 id, u8 a, s16 b);
f32 func_00578820(Thing *t);
s32 func_00579C10(Thing *t);
void func_005ABBE0(f32 r, f32 *pos, void *o, s32 kind);
s8 func_005CD370(f32 *out, s8 a, s8 b);
void func_005E5AF0(void *o, f32 *p, s32 want);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
void func_00602250(f32 *out, u8 i);
s8 func_006022A0(const f32 *pos, s8 group);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
s16 func_00603260(Thing *t, u8 n);
s16 func_006033A0(u8 n);
s32 func_00603640(Thing *t, void *o, s32 a, f32 r, u8 n);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_006050D0(Thing *t);
void func_0060E190(Thing *t, s32 how, s8 node);
void func_0060E2D0(Thing *t, s32 a);
s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos);
s32 func_0060EF30(Thing *t);
void func_00669CD0(Thing *t, f32 near, f32 *to);
void func_00674810(Thing *t);
void func_00676B70(Thing *t);
void func_00677190(Thing *t);
void func_00677260(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_006782F0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679370(Thing *t, s32 motion, s8 mode);
s32 func_00679430(Thing *t);
void func_00679510(Thing *t);
s32 func_006798B0(Thing *t);
void func_00679CE0(Thing *t);
void func_00679D70(Thing *t, u8 room, u8 door);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
s32 func_00679F30(Thing *t);
s32 func_0067A010(Thing *t);
void func_0067A2F0(u8 i, s32 on);
void func_0067A370(Thing *t, s8 n);
void func_0067A500(Thing *t, s32 a);
s32 func_0067A830(Thing *t);
void func_0067A880(Thing *t);
void func_0067AB10(Thing *t);
void func_00683590(void *o, u8 n);
s8 *func_006A1ED0(EnemySet *e);
void func_006A1FE0(EnemySet *e, s8 *route);
void func_00669CD0(Thing *t, f32 near, f32 *to);
void func_00674810(Thing *t);
void func_00679D70(Thing *t, u8 room, u8 door);
void func_0067A880(Thing *t);

extern f32 D_00239CCC;
extern f32 D_00239E18;
extern f32 D_00239E70;
extern f32 D_00239E74;
extern f32 D_00239E78;
extern s16 (*D_0023AD68[2])[5];
extern void (*D_0023ADD0[2])(Thing *t);
extern void (*D_0023ADE8[2])(Thing *t);
extern Motions4 D_0023AE18;
extern void (*D_0023AE20[2])(Thing *t);
extern void (*D_0023AE30[2])(Thing *t);
extern u8 D_0023BF7C;
extern u8 D_00386310[];
extern u32 D_0048AD90[];
extern u8 D_0048AEB0[];
extern f32 D_006E3F30[][4];
extern void (*D_006E4A10[])(Thing *t);
extern s8 D_006E5230[][8];
extern u16 D_006E5280[];
extern s16 D_006E5380[][4];
extern void (*D_006E5410[])(Thing *t);
extern s16 D_006E5650[];
extern Vec3 D_006E5680;
extern Vec3 D_006E56B8;
extern void (*D_006E56D0[])(Thing *t);
extern s16 D_006E56E0[];
extern f32 D_006F4DC0[][3];
extern EnemySet D_0071A030[];

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* v turned the way it faces. */
#define FACING(t, v)    func_00191590(&(v).x, D_00239E18 * ((t)->rot[1] & 0xFFFF) / 65536.0f)

#define TARGET(t)   ((DrawObjFull *)(t)->target)
/* How much it notices its target. */
#define NOTICED(t)  ((s16 (*)[10])(t)->unkBF8)[(u8)(t)->unkC25][(t)->unkC26]

/* Away or not up yet: it can't be hit, seen or pushed. */
#define AWAY_1(t, how) \
    (t)->unk54A = how; \
    (t)->unkBA5 = 1; \
    (t)->unk32 = 0xFF
#define AWAY(t) \
    AWAY_1(t, 5); \
    (t)->unkC94 |= 0x201; \
    (t)->unkC94 |= 8

/* The last action remembered, a new one to start. */
#define LEAVE_ACT(t) \
    (t)->unkBE8[0] = (t)->act[0]; \
    (t)->unkBE8[1] = (t)->act[1]; \
    (t)->act[2] = 0; \
    (t)->act[3] = 0;

/* v: n in front of it. */
#define AHEAD(t, n) \
    v[0] = 0.0f; \
    v[1] = 0.0f; \
    v[2] = n; \
    func_006037B0(t, v, d); \
    v[0] = (t)->pos[0] + d[0]; \
    v[1] = (t)->pos[1] + d[1]; \
    v[2] = (t)->pos[2] + d[2];

/* Two seconds at the open door unkAD0. */
#define WAIT_DOOR(t) \
    (t)->act[2] = 3; \
    (t)->unkD7A = 1; \
    (t)->unkE = 120 / D_0023BF7C; \
    (t)->unk32 = 0xFF; \
    func_00678E60(t, 8, 0); \
    func_0055C4E0(t); \
    func_00683590(t, (t)->unkAD0)

#define COMES_IN(t, door) \
    (t)->act[2] = 1; \
    (t)->shadow = 1; \
    (t)->unkD7A = 1; \
    (t)->unkE = D_006E56E0[D_0071A030[(t)->set].unk3E]; \
    func_00678E60(t, 8, 0); \
    func_0055C4E0(t); \
    func_00683590(t, door);

/* It has come to a door from outside: straight in when it's open, else by how it's shut. */
#define AT_DOOR(t, door) \
    switch (t->unkAB9) { \
    case 0: \
        break; \
    case 7: \
        COMES_IN(t, door) \
        break; \
    case 0x1A: \
    case 0x29: \
        switch (func_00551C20(door)) { \
        case 1: \
        case 6: \
            COMES_IN(t, door) \
            break; \
        case 5: \
            (t)->act[2] = 2; \
            func_00678E60(t, 0, 0); \
            func_0055C4E0(t); \
            break; \
        case 4: \
            (t)->act[2] = 3; \
            (t)->unkD7A = 1; \
            (t)->unkE = 30; \
            func_00540260(t, t->unkABB); \
            func_00678E60(t, 0, 0); \
            func_0055C4E0(t); \
            break; \
        default: \
            (t)->act[2] = 4; \
            func_00678E60(t, 0x57, 0); \
            break; \
        } \
        break; \
    case 1: \
    case 3: \
    case 2: \
    case 4: \
    case 5: \
    case 6: \
    case 0x27: \
    case 0x28: \
        (t)->act[2] = 4; \
        func_00678E60(t, 0x57, 0); \
        break; \
    }

/* p: the place of bone n, on the floor. */
#define FLOOR_UNDER(t, p, n) \
    *(Vec3 *)p = *(Vec3 *)((u8 *)FIELD((t)->model, void *, 0x820 + (n) * 4) + 0x30); \
    p[1] += 200.0f; \
    func_005E5AF0(t, p, 1); \
    if ((t)->unk174 != 1) { \
        func_005E5AF0(t, p, 0xFF); \
    } \
    p[1] = (t)->unk170;

/* How far it is from to, on the floor. */
static inline f32 away(Thing *t, const f32 *to) {
    f32 dx = to[0] - t->pos[0];
    f32 dz = to[2] - t->pos[2];

    return func_00341860(dx * dx + dz * dz);
}

/* 5 closer to to. */
static inline void slide(Thing *t, const f32 *to) {
    s16 a = func_00346C50(t->pos, to);

    t->pos[0] += 5.0f * func_003400C0(a);
    t->pos[2] += 5.0f * func_00340100(a);
}

/* Its target is in front of it (within half its view) and under 100 away. */
#define IN_REACH(t, h) \
    (h = (u32)(t)->unkC8C >> 1, (t)->unkBD8 >= -h && (t)->unkBD8 <= h && (t)->unkBD4 < 100.0f)

/* Action a, step b. */
#define SET_ACT(t, a, b) \
    (t)->act[0] = a; \
    (t)->act[1] = b;

static inline s32 is_flag(s32 n) {
    u32 *f = D_0048AD90;

    return f[n >> 5] & (1 << (n & 0x1F));
}

static inline s32 is_flag8(u8 n) {
    return is_flag(n);
}

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: it can be hit */

#endif

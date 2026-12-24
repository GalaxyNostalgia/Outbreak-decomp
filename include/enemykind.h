#ifndef ENEMYKIND_H
#define ENEMYKIND_H

/* What the kinds of enemies (spider.c, hunter.c and the like) share: the engine's functions they use, their tables
   and a few macros. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "model.h"
#include "vecinl.h"
#include "leech.h"

extern f32 D_00239CE4;          /* 0.0001 */
extern f32 D_006F4DC0[][3];     /* by unkBA1: motion speed walking, running, attacking */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern f32 D_0047092C[];        /* the ceiling */
extern u8 D_00386310[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E14;          /* 0.001 */
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239E30;          /* 0.99999 */

void *memset(void *p, s32 c, u32 n);
s32 func_001AF440(s32 room);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_0018F980(f32 s, f32 *m);
void func_0018F9B0(Mat44 *m, f32 sx, f32 sy, f32 sz);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191410(f32 *v, const f32 *m);
void func_00191590(f32 *v, f32 angle);
f32 func_00191690(const f32 *v);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191750(f32 *v);
f32 func_001917C0(const f32 *a, const f32 *b);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
f32 func_00191A70(f32 x);
f32 func_00191AD0(f32 x);
f32 func_00191AE0(f32 x);
void func_00191C20(f32 *q, f32 *m);
void func_00191D30(const f32 *a, const f32 *b, f32 *out);
void func_00192C00(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003405D0(f32 s, f32 *out, const f32 *v);
f32 func_00341860(f32 x);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_00346CD0(s16 *out, const f32 *from, const f32 *to);
void func_00543410(DrawObjFull *o, f32 speed);
s32 func_005436F0(void *t);
void *func_00543800(void *owner, void *fn);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 func_0055BE60(DrawObjFull *o, u16 layer, f32 speed);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C3D0(Thing *t, void *bones);
void func_0055C4E0(Thing *t);
void func_0055CB30(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void func_0055CB70(void *t, u32 motion, u16 layer, f32 start, s32 which);
s8 func_0055CE10(DrawObjFull *o, u16 layer, f32 speed, s32 which);
s8 func_00575E40(Thing *t, s32 a, u8 n, f32 r);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577BC0(Thing *t);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
ret_u8 func_00579740(Thing *t, s8 who);
f32 func_00579AD0(Thing *t, DrawObjFull *who);
s32 func_00579C10(Thing *t);
s8 func_00579C60(Thing *t);
void func_005A9960(Thing *t, s32 id, u8 kind);
void func_005AD890(Thing *t, s8 *wait);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s16 func_005F36F0(Thing *t);
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
void func_006031B0(Thing *t);
s16 func_00603260(Thing *t, u8 n);
s16 func_00603480(void);
s16 func_006034E0(s16 d, s16 max);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_006050D0(Thing *t);
DrawObjFull *func_00605D80(Thing *t);
void func_0060E190(Thing *t, s32 how, s8 node);
void func_0060E2D0(Thing *t, s32 a);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, DrawObjFull *a, s16 n);
void func_006352F0(DrawObjFull *o);
void func_00635610(Thing *t);

void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);
ret_u16 func_005795F0(Thing *t, s8 who);

void func_00577D80(const f32 *a, const f32 *b, f32 *q);
void func_00577E00(f32 *q, const f32 *n, s8 on);
void func_00577F80(Thing *t, const f32 *n);

#define SKIP        D_0023BF7C
#define SPEED(t, n) (D_006F4DC0[(t)->unkBA1][n])
#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: its attack is over */
#define FALL(t)     (&FIELD(t, f32, 0xA8))  /* its speed as it falls */
#define ROOT(t)     (&FIELD(t, f32, 0x4E4)) /* how far its motion went */
#define WHO(t)      ((DrawObjFull *)(t)->target)
#define BONE(t, n)  (((FlBone **)((u8 *)(t)->model + 0x820))[n])
#define ENDED(t, speed) (func_0055C030(t, speed) > 0)
#define ANG(r)      ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
#define RAD(a)      (D_00239E18 * (f32)((a) & 0xFFFF) / 65536.0f)
#define ON_WALL(k)  (((k) & 1) && ((k) & 0x100000))    /* something it can go on */

#define ACT12(t, a, b) \
    (t)->act[0] = (a); \
    (t)->act[1] = (b);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

#endif

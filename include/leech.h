#ifndef LEECH_H
#define LEECH_H

#include "thing.h"
#include "enemy.h"
#include "item.h"

/* What the two leech kinds (leech.c, leechman.c) share. */

typedef struct {
    s16 v[4];
} Rot4;

extern EnemySet D_0071A030[];

ret_u16 func_001ADEF0(s32 n);
void func_00576690(Thing *t, s32 n);
f32 func_00578820(Thing *t);
u8 func_00585620(f32 *pos, f32 *out);

#define RANDOM(n) ((s32)(func_001ADEF0(1) & 0xFFFF) % (n))

#define ACT(t, a, b) \
    (t)->act[0] = (a); \
    (t)->act[1] = (b); \
    (t)->act[2] = 0; \
    (t)->act[3] = 0;

#define ACT_WAS(t) \
    (t)->unkBE8[0] = (t)->act[0]; \
    (t)->unkBE8[1] = (t)->act[1];

/* Its colour and size as they were. */
#define WHOLE(t) \
    { \
        (t)->color[2] = 0xFF; \
        (t)->color[1] = 0xFF; \
        (t)->color[0] = 0xFF; \
        (t)->scale[0] = (t)->scale[1] = (t)->scale[2] = func_00578820(t); \
    }

/* What it is kept as when we leave the room: and the others are told. */
#define KEPT_AS(t, n) \
    (t)->unkC2B = (n); \
    D_0071A030[(t)->set].unk2A = (n); \
    func_00576690(t, 0x32);

/* The bag it goes for. */
#define TO_BAG(t, n) \
    (t)->unkC38 = (n); \
    { \
        f32 *p = D_003967D0[(t)->unkC38].pos; \
        *(Vec3 *)(t)->unkC44 = *(Vec3 *)p; \
    }

#endif

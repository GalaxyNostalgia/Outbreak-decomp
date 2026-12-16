#include "common.h"

/* GAME.BIN: the room's route nodes (32 at most, from the room data): each with up to four
   neighbours, and a matrix (n by n bytes) for routing between them. */

typedef struct {
    u8 used;            /* 0x00 */
    u8 nlinks;          /* 0x01 */
    s16 unk2;           /* 0x02 */
    f32 pos[3];         /* 0x04 */
    u8 unk10[4];
    s8 links[4];        /* 0x14: -1: none */
    u8 unk18[0x40 - 0x18];
} NavNode;              /* 0x40 */

typedef struct {
    s32 used;           /* 0x00 */
    f32 pos[3];         /* 0x04 */
    s32 links[4];       /* 0x10: -1: none */
    s32 unk20;
    s32 unk24;          /* 0x24 */
} NavNodeDef;

extern NavNode D_00394F20[32];
extern u8 D_0070F140[32 * 32];
extern s32 D_0023BED8;          /* nodes */
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);

void func_00601F60(void);     /* (pools.c) clears the nodes */

/* Takes the nodes in f into nodes (and the n by n matrix after them into mat); returns how many
   there are. */
s32 func_00602040(s32 *f, s32 unused, NavNode *nodes, s32 n, u8 *mat) {
    s32 cnt;
    s32 *off;
    u8 *base;
    u8 *m;
    u32 i;
    u32 j;
    s32 k;
    NavNodeDef *d;

    m = mat;
    off = f;
    cnt = *off++;
    if (cnt == 0) {
        return 0;
    }
    base = (u8 *)f;
    for (i = 0; i < cnt; i++, nodes++) {
        d = (NavNodeDef *)(base + *off++);
        if (d->used != 0) {
            nodes->used = 1;
            *(Vec3 *)nodes->pos = *(Vec3 *)d->pos;
            nodes->unk2 = d->unk24;
            for (j = 0, k = 0; j < 4; j++) {
                if (d->links[j] >= 0) {
                    nodes->links[k] = d->links[j];
                    k++;
                }
            }
            nodes->nlinks = k;
        }
    }
    memset(m, 0xFF, n * n);
    memcpy(m, base + *off, n * n);
    return cnt;
}

/* Sets the room's nodes up from f. */
void func_00601FE0(s32 *f, s32 x) {
    func_00601F60();
    D_0023BED8 = func_00602040(f, x, D_00394F20, 32, D_0070F140);
}

/* D_0070F140[b][a] (the 32x32 node table func_00602040 fills). */
s8 func_00602230(s32 a, s32 b) {
    return *(s8 *)(a + (s32)&D_0070F140[b * 32]);
}

/* How many route nodes there are. */
s32 func_00602210(void) {
    return D_0023BED8;
}

/* The route nodes. */
NavNode *func_00602220(void) {
    return D_00394F20;
}

/* Node i's position. */
void func_00602250(f32 *out, s32 i);
#ifdef NON_MATCHING   /* the original keeps a0/a1 across func_00602220 (static there?) */
void func_00602250(f32 *out, u8 i) {
    NavNode *n = func_00602220();

    out[0] = n[i].pos[0];
    out[1] = n[i].pos[1];
    out[2] = n[i].pos[2];
}
#endif

s8 func_006022B0(const f32 *pos, s8 group, s16 ang, s32 flags);

/* The node nearest pos. */
s8 func_00602290(const f32 *pos) {
    return func_006022B0(pos, -1, 0, 0);
}

/* The node nearest pos in group. */
s8 func_006022A0(const f32 *pos, s8 group) {
    return func_006022B0(pos, group, 0, 0);
}

f32 func_001916E0(const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *a, const f32 *b);
s32 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* The node nearest pos (in group, unless negative). flags 2: one that can be seen from pos;
   flags 1: rather the nearest within 45 degrees of ang, if there is one. */
#ifdef NON_MATCHING   /* the original keeps a1-a3 across the calls to func_00602220/func_00602210 (static there?) */
s8 func_006022B0(const f32 *pos, s8 group, s16 ang, s32 flags) {
    s32 hit;
    NavNode *n;
    s32 cnt;
    s8 best;
    s8 best2;
    s8 i;
    f32 bestd;
    f32 best2d;
    f32 d;
    s16 a;

    best = -1;
    best2 = -1;
    bestd = 10000;
    best2d = bestd;
    n = func_00602220();
    cnt = func_00602210();
    for (i = 0; i < cnt; i++, n++) {
        if (n->used == 0) {
            continue;
        }
        if ((s8)n->nlinks <= 0) {
            continue;
        }
        if (group >= 0 && (u16)n->unk2 != group) {
            continue;
        }
        d = func_001916E0(n->pos, pos);
        if (d < bestd) {
            if ((flags & 2) && func_00549860(n->pos, pos, -1, 0, &hit) != 0) {
                continue;
            }
            best = i;
            bestd = d;
        }
        if ((flags & 1) && d < best2d) {
            a = (s16)func_00346C50(pos, n->pos) - ang;
            if (a >= -0x1FFF && a < 0x2000) {
                best2d = d;
                best2 = i;
            }
        }
    }
    if (best2 > 0) {
        return best2;
    }
    best2 = best;
    return best2;
}
#endif

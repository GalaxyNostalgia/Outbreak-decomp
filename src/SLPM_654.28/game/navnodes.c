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
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00602040(s32 *f, s32 unused, NavNode *nodes, s32 n, u8 *mat) {
    s32 *temp_a1;
    s32 *var_s1;
    s32 temp_a0;
    s32 temp_s2;
    s32 var_v0;
    s8 var_a4;
    u32 temp_s4;
    u32 var_a5;
    u32 var_a6;

    u8 *var_a2;

    var_a2 = (u8 *)nodes;
    temp_s2 = *f;
    var_s1 = (s32 *)((u8 *)f + 4);
    if (temp_s2 == 0) {
        return 0;
    }
    var_a6 = 0;
loop_11:
    temp_s4 = n * n;
    if (var_a6 < (u32)temp_s2) {
        temp_a1 = (s32 *)((u8 *)f + *var_s1);
        var_s1 = (s32 *)((u8 *)var_s1 + 4);
        if (FIELD(temp_a1, s32, 0) != 0) {
            FIELD(var_a2, s8, 0) = 1;
            var_a5 = 0;
            var_a4 = 0;
            FIELD(var_a2, f32, 4) = (f32)FIELD(temp_a1, f32, 4);
            FIELD(var_a2, f32, 8) = (f32)FIELD(temp_a1, f32, 8);
            FIELD(var_a2, f32, 0xC) = (f32)FIELD(temp_a1, f32, 0xC);
            FIELD(var_a2, s16, 2) = (s16)FIELD(temp_a1, s32, 0x24);
            var_v0 = 0 * 4;
            do {
                temp_a0 = FIELD(((u8 *)temp_a1 + var_v0), s32, 0x10);
                if ((temp_a0 >= 0) && ((u32)temp_a0 < (u32)temp_s2)) {
                    FIELD(((u8 *)var_a2 + var_a4), s8, 0x14) = (s8)temp_a0;
                    var_a4 += 1;
                }
                var_a5 += 1;
                var_v0 = var_a5 * 4;
            } while (var_a5 < 4);
            FIELD(var_a2, s8, 1) = var_a4;
        }
        var_a6 += 1;
        var_a2 = (u8 *)((u8 *)var_a2 + 0x40);
        goto loop_11;
    }
    memset(mat, 0xFF, temp_s4);
    memcpy(mat, (u8 *)f + *var_s1, temp_s4);
    return temp_s2;
}
#endif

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
void func_00602250(f32 *out, u8 i);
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
s16 func_00346C50(const f32 *a, const f32 *b);
s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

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

/* How many different nodes n links to. */
s8 func_00602170(NavNode *n);
#ifdef NON_MATCHING   /* the outer loop's counter is sign-extended once per test in the original */
s8 func_00602170(NavNode *n) {
    s8 cnt = 0;
    s8 i;
    s8 j;
    s8 dup;
    s8 *p;

    for (i = 0; i < (s8)n->nlinks; i++) {
        dup = 0;
        p = &n->links[i];
        for (j = 0; j < i; j++) {
            if (*p == n->links[j]) {
                dup = 1;
                break;
            }
        }
        if (dup == 0) {
            cnt++;
        }
    }
    return cnt;
}
#endif

u16 func_001ADEF0(s32 n);

/* The next route node from the one nearest pos (in group, unless negative), its position into
   out: one of its links, rather one within 90 degrees of heading rot; when it came from cur, a
   different one (but cur again, a times in 4). -1 (out = pos) when there's no node near. */
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot);
#ifdef NON_MATCHING   /* register allocation (the nearest node kept in a temporary, the group re-extended) */
s8 func_00602480(f32 *out, const f32 *pos, s8 cur, s32 a, s8 group, s16 rot) {
    s8 links[4];
    s8 ahead[4];
    NavNode *nodes;
    NavNode *n;
    s8 cnt;
    s8 nahead;
    s8 r;
    s8 i;
    s8 k;
    s16 d;

    nahead = 0;
    cnt = 0;
    k = func_006022A0(pos, group);
    if (k < 0) {
        r = -1;
        *(Vec3 *)out = *(Vec3 *)pos;
        return r;
    }
    nodes = func_00602220();
    n = &nodes[k];
    if (group >= 0) {
        memset(links, 0xFF, 4);
        for (i = 0; i < (s8)n->nlinks; i++) {
            if ((u16)nodes[n->links[i]].unk2 == group) {
                links[cnt++] = n->links[i];
            }
        }
    } else {
        memset(links, 0xFF, 4);
        cnt = n->nlinks;
        memcpy(links, n->links, cnt);
    }
    for (i = 0; i < cnt; i++) {
        if (links[i] >= 0) {
            d = (s16)func_00346C50(n->pos, nodes[links[i]].pos) - rot;
            if (d >= -0x3FFF && d < 0x4000) {
                ahead[nahead++] = links[i];
            }
        }
    }
    if (cur < 0) {
        if (nahead >= 2) {
            r = ahead[(s8)((func_001ADEF0(1) & 0xFFFF) % nahead)];
        } else if (nahead == 1) {
            r = ahead[0];
        } else {
            r = links[(s8)((func_001ADEF0(1) & 0xFFFF) % cnt)];
        }
    } else if (func_00602170(n) == 1) {
        r = n->links[0];
    } else {
        for (;;) {
            if (cnt == 1) {
                r = links[0];
                break;
            }
            if (cnt >= 2) {
                if (nahead >= 2) {
                    r = ahead[(s8)((func_001ADEF0(1) & 0xFFFF) % nahead)];
                } else if (nahead == 1) {
                    r = ahead[0];
                    break;
                } else {
                    r = links[(s8)((func_001ADEF0(1) & 0xFFFF) % cnt)];
                }
            }
            if (r != cur) {
                break;
            }
            if ((s8)((s32)(func_001ADEF0(1) & 0xFFFF) % 4) < a) {
                break;
            }
        }
    }
    *(Vec3 *)out = *(Vec3 *)nodes[r].pos;
    return r;
}
#endif


/* A neighbour of the node nearest pos, at random: the one numbered `not` (negative: none) only when nothing else
   comes, or of4 times out of four. */
s8 func_00602870(f32 *out, const f32 *pos, s8 not, s8 of4);
#ifdef NON_MATCHING   /* first draft */
s8 func_00602870(f32 *out, const f32 *pos, s8 not, s8 of4) {
    NavNode *nodes;
    NavNode *n;
    s8 at = func_00602290(pos);
    s8 r;

    if (at < 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
        return -1;
    }
    nodes = func_00602220();
    n = &nodes[at];
    if (not < 0) {
        r = n->links[(s8)((func_001ADEF0(1) & 0xFFFF) % (s8)n->nlinks)];
    } else if (func_00602170(n) == 1) {
        r = n->links[0];
    } else {
        do {
            r = n->links[(s8)((func_001ADEF0(1) & 0xFFFF) % (s8)n->nlinks)];
        } while (r == not && (s8)((s32)(func_001ADEF0(1) & 0xFFFF) % 4) >= of4);
    }
    *(Vec3 *)out = *(Vec3 *)nodes[r].pos;
    return r;
}
#endif

/* The next point of thing t's way from `from` to `to` (as func_00602A20, but straight to it, or by the node it is
   at, when that can be seen). */
#define NEXT_POINT(t, out, to, from) \
    NavNode *nodes = func_00602220(); \
    s8 a = func_00602290(from); \
    s8 b = func_00602290(to); \
    f32 at[3]; \
    s32 hit; \
    u8 n; \
\
    if (a < 0 || b < 0) { \
        *(Vec3 *)out = *(Vec3 *)to; \
        return -1; \
    } \
    if (a == b) { \
        if (func_00549860((f32 *)((u8 *)t + 0x38), to, 0x20FFFF, 0, &hit) == 0) { \
            *(Vec3 *)out = *(Vec3 *)to; \
        } else { \
            func_00602250(out, b); \
        } \
        return b; \
    } \
    n = func_00602230(a, b); \
    func_00602250(at, n); \
    if (func_00549860((f32 *)((u8 *)t + 0x38), at, 0x20FFFF, 0, &hit) != 0) { \
        n = a; \
    } \
    if (n == 0xFF) { \
        *(Vec3 *)out = *(Vec3 *)to; \
        return -1; \
    } \
    *(Vec3 *)out = *(Vec3 *)nodes[n].pos; \
    return n;

s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
#ifdef NON_MATCHING   /* first draft */
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from) {
    NEXT_POINT(t, out, to, from)
}
#endif

s8 func_00602CF0(void *t, f32 *out, const f32 *to, const f32 *from);
#ifdef NON_MATCHING   /* first draft */
s8 func_00602CF0(void *t, f32 *out, const f32 *to, const f32 *from) {
    NEXT_POINT(t, out, to, from)
}
#endif

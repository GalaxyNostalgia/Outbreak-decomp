#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "sgl.h"

/* SINGLE.BIN: how a partner finds its way through several rooms: from link to link (D_0084E2A0, the
   places that lead to another room), and the longest search of a room's places (partner.c
   func_00827D60 has the others). */

typedef struct {
    f32 v[3];
} F3;

extern u8 D_0048AEB0[];         /* each room's variant */
extern s8 D_008A34C0[0x80];     /* the search's places: 1 on the way, -1 not */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_00827130(f32 *out, s32 id, s32 place);
s8 func_00827D60(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode);
s32 func_00828FC0(DrawObjFull *obj, s32 place, s32 a, s32 id);
s32 func_00829310(DrawObjFull *obj, SglLink *l);
u8 *func_00829480(s32 n);
s32 func_00829600(DrawObjFull *obj);

s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *skip);
s32 func_008279A0(DrawObjFull *obj, s32 room, s32 variant, s32 place, u16 *found, s8 *na, s8 *nb,
                  F3 *pa, F3 *pb, u8 *skip, s32 back, s32 quick);
f32 func_00828DE0(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 len);
u8 func_00829320(s32 from, s32 to);

/* The next two places (and points) from `from` in room id towards place `to` of another room, and
   the link that leaves this one (*link): one that leads straight there, else the nearest from which
   there is a way (func_008277E0). -1: none. */
s8 func_00827430(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link);
#ifdef NON_MATCHING   /* registers */
s8 func_00827430(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link) {
    u16 out[16];
    u16 in[16];
    s8 as[16];
    s8 bs[16];
    F3 pas[16];
    F3 pbs[16];
    u8 used[0x200];
    u8 *skip;
    SglLink *l;
    s32 n;
    s32 m;
    s32 i;
    s32 j;
    s32 k;
    s32 r = -1;

    if (obj->unkBA0 & 8) {
        return -1;
    }
    if (obj->unkBA0 & GAME(0x80, 0x20)) {
        return -1;
    }
    skip = func_00829480(obj->kind);
    n = func_008279A0(obj, id, D_0048AEB0[id], from, out, as, bs, pas, pbs, skip, 0, 0);
    if (n == 0) {
        return -1;
    }
    m = func_008279A0(obj, room, D_0048AEB0[room], to, in, NULL, NULL, NULL, NULL, skip, 1, 1);
    if (m == 0) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        l = &D_0084E2A0.links[out[i]];
        if (l->room2 == room) {
            for (j = 0; j < m; j++) {
                if (l->back == in[j]) {
                    r = i;
                    goto found;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (func_00829320(out[i], in[j]) == 1) {
                l = &D_0084E2A0.links[out[i]];
                memcpy(used, skip, D_0084E2A0.size);
                for (k = 0; k < n; k++) {
                    used[out[k]] = 1;
                }
                r = func_008277E0(obj, l->back, in[j], used);
                if (r != -1) {
                    r = i;
                    goto found;
                }
            }
        }
    }
found:
    *link = -1;
    if (r != -1) {
        *link = out[r];
        l = &D_0084E2A0.links[out[r]];
        *na = as[r];
        *nb = bs[r];
        *(F3 *)pa = pas[r];
        *(F3 *)pb = pbs[r];
        r = as[r];
        if (l->place == r) {
            for (k = 0; k < n; k++) {
                skip[out[k]] = 1;
            }
        }
    }
    return r;
}
#endif

/* Whether link `from` leads on to link `to` through any rooms, but the links of skip (each link seen
   is added to it): -1 or not. */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *skip) {
#ifdef NON_MATCHING
    u16 found[32];              /* (room for more than the original's 8) */
#else
    u16 found[8];
#endif
    u8 *at = (u8 *)found;       /* (the original reads them as bytes) */
    SglLink *l = &D_0084E2A0.links[from];
    s32 n;
    s32 i;
    s32 r = -1;

    n = func_008279A0(obj, l->room, D_0048AEB0[l->room], l->place, found, NULL, NULL, NULL, NULL, skip,
                      0, 1);
    if (n == 0) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (at[i] != from && D_0084E2A0.links[at[i]].back == to) {
            r = i;
            return r;
        }
    }
    for (i = 0; i < n; i++) {
        skip[at[i]] = 1;
    }
    for (i = 0; i < n; i++) {
        if (at[i] != from && func_00829320(at[i], to) == 1) {
            r = func_008277E0(obj, D_0084E2A0.links[at[i]].back, to, skip);
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0084E2A4;

s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *skip) {
    u8 frame[0xF0];         /* (room for more than the original's 16) */
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_s2;
    s8 temp_a1;
    u16 temp_a0;
    u16 temp_v1;
    u8 *temp_a3;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    temp_a3 = (u8 *)(D_0084E2A4 + (from * 0xC));
    temp_a1 = FIELD(temp_a3, s8, 0);
    var_s2 = -1;
    temp_v0 = func_008279A0(obj, (s32)temp_a1, (s32)D_0048AEB0[temp_a1], (s32)FIELD(temp_a3, s8, 2), (u16 *)(frame + 0xB0), NULL, NULL, NULL, NULL, skip, 0, 1);
    if (temp_v0 != 0) {
        var_a1 = 0;
loop_7:
        if (var_a1 >= temp_v0) {
            var_a0 = 0;
            while (var_a0 < temp_v0) {
                temp_v0_2 = (u8 *)((var_a0 * 2) + (s32)frame);
                var_a0 += 1;
                skip[FIELD(temp_v0_2, u16, 0xB0)] = 1;
            }
            var_s0 = 0;
            while (var_s0 < temp_v0) {
                temp_v0_3 = (u8 *)((var_s0 * 2) + (s32)frame);
                temp_a0 = FIELD(temp_v0_3, u16, 0xB0);
                if ((from != temp_a0) && ((func_00829320((s32)temp_a0, to) & 0xFF) == 1)) {
                    var_s2 = func_008277E0(obj, (s32)FIELD((D_0084E2A4 + (FIELD(temp_v0_3, u16, 0xB0) * 0xC)), s16, 0xA), to, skip);
                }
                var_s0 += 1;
            }
        } else {
            temp_v1 = FIELD(((var_a1 * 2) + (s32)frame), u16, 0xB0);
            if ((from != temp_v1) && (FIELD((D_0084E2A4 + (temp_v1 * 0xC)), s16, 0xA) == to)) {
                var_s2 = var_a1;
            } else {
                var_a1 += 1;
                goto loop_7;
            }
        }
    }
    return var_s2;
}
#endif
#endif

/* The links of a room (and variant) that can be reached from place (or, with back, from which it can
   be), but those of skip, the nearest first: into found, with (unless quick) each one's next two
   places and points. How many. */
#ifdef NON_MATCHING   /* the sort's registers */
s32 func_008279A0(DrawObjFull *obj, s32 room, s32 variant, s32 place, u16 *found, s8 *na, s8 *nb,
                  F3 *pa, F3 *pb, u8 *skip, s32 back, s32 quick) {
    s8 a, b;
    s16 link;
    f32 len;
    F3 u;
    F3 v;
    f32 dist[16];
    s32 i;
    s32 n = 0;
    SglLink *l = D_0084E2A0.links;
    s32 j;
    s8 r;
    u8 f;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (skip[i] == 0 && l->room == room && l->variant == variant && func_00829310(obj, l) != 0) {
            if (back == 0) {
                r = func_00827D60(obj, room, place, l->place, &a, &b, u.v, v.v, &len, &link, 1);
            } else {
                r = func_00827D60(obj, room, l->place, place, &a, &b, u.v, v.v, &len, &link, 1);
            }
            if (r != -1) {
                found[n] = i;
                dist[n] = len;
                if (quick == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = u;
                    pb[n] = v;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (!(dist[i] <= dist[j])) {
                f = found[i];
                len = dist[i];
                found[i] = found[j];
                dist[i] = dist[j];
                found[j] = f;
                dist[j] = len;
                if (quick == 0) {
                    a = na[i];
                    b = nb[i];
                    u = pa[i];
                    v = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = u;
                    pb[j] = v;
                }
            }
        }
    }
    return n;
}
#endif

/* The way in room id from place `from` to `to`, trying all: the next two places and their points, and
   how long it is. -1: none. */
s8 func_00828B20(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
#ifdef NON_MATCHING   /* the order of an addition's operands */
s8 func_00828B20(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 hop;
    s32 i;
    s32 k;
    s32 after = -1;
    s32 r = after;
    f32 best = 10000;
    SglPlace *pl = D_0084E2B0[id].places;
    f32 d;

    if (from == to) {
        r = from;
    } else {
        for (i = 0; i < 4; i++) {
            k = pl[from].next[i];
            if (k >= 0 && func_00828FC0(obj, from, k, id) != 0) {
                if (k == to) {
                    r = k;
                    break;
                }
                memset(D_008A34C0, 0xFF, sizeof(D_008A34C0));
                D_008A34C0[from] = 1;
                d = func_00828DE0(obj, id, pl, k, to, 1, &hop, pl[from].cost[i]);
                if (!(best <= d)) {
                    r = k;
                    best = d;
                    after = hop;
                }
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (after != -1) {
            *nb = after;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
        *dist = best;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
    }
    return r;
}
#endif

/* The shortest way from at to `to`, len long so far (10000: none); at depth 1 *next gets its first
   place. */
f32 func_00828DE0(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 len) {
    s32 i;
    s32 k;
    s32 n = 0;
    s32 hop = -1;
    f32 best = 10000;
    f32 d;

    D_008A34C0[at] = 1;
    for (i = 0; i < 4; i++) {
        k = pl[at].next[i];
        if (k >= 0 && D_008A34C0[k] == -1 && func_00828FC0(obj, at, k, id) != 0) {
            n++;
            d = len + pl[at].cost[i];
            if (to == k) {
                best = d;
                hop = k;
                break;
            }
            d = func_00828DE0(obj, id, pl, k, to, depth + 1, next, d);
            if (!(best <= d)) {
                best = d;
                hop = k;
            }
        }
    }
    D_008A34C0[at] = -1;
    if (n == 0) {
        best = 10000;
    }
    if (depth == 1) {
        *next = hop;
    }
    return best;
}

/* Whether there is a way from link `from` to link `to` at all. */
u8 func_00829320(s32 from, s32 to) {
    return D_0084E2A0.unk8[from + to * D_0084E2A0.size];
}

/* The point it leaves this room from. */
void func_00829640(f32 *out, DrawObjFull *obj) {
    func_00827130(out, obj->unk1E2, func_00829600(obj));
}

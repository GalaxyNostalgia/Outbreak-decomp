#include "common.h"
#ifdef VERSION_F2
#include "room.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "thing.h"
#include "enemy.h"

/* The enemies that go from room to room while we aren't there (marks.c's enemy marks): each set
   entry follows a route of rooms, waits in each, breaks down doors, and the online host tells the
   others. */

/* (marks.c) */
typedef struct {
    u8 used;            /* 0x00 */
    u8 type;            /* 0x01 */
    u8 unk2;
    u8 unk3;
    s16 id;             /* 0x04 */
    u8 state;           /* 0x06 */
    u8 unk7;            /* 0x07 */
    s8 unk8;
    u8 unk9[0x10 - 9];
    u16 unk10;          /* 0x10: the point of the way it is at */
    s16 unk12;          /* 0x12: frames left */
    s16 unk14;
    s16 unk16;          /* 0x16: 0 on the way, 1 at its end, -1 there is none */
    u8 unk18[4];        /* 0x18: [0] its step */
} Mark;

typedef EnemySet EnemySetRoom;

extern EnemySet D_0071A030[];
extern Thing D_003FFCA0[];
extern u8 D_0071A000[0x30];         /* the message (enemynet.c) */
extern u8 D_0048AEB0[];             /* by room: its variant */
extern u32 D_0048AD90[];            /* scene flags */
extern u16 D_0048AFB0[][6];         /* by room: its doors' bits: [0] ..., [2] broken, [3] barred */
extern u16 D_003065AA[];
extern u16 D_003065AC[];
extern u8 D_00386310[];

#define MSG8(o) (*(u8 *)&D_0071A000[o])
#define MSG16(o) (*(s16 *)&D_0071A000[o])

s32 func_001AF510(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
ret_u16 func_001ADEF0(s32 a);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
void func_005403E0(s32 id, s32 arg);
void func_00540620(s32 row, s32 bit, s32 col);
void func_00578910(Thing *t, EnemySet *e);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
s8 *func_006A1ED0(EnemySetRoom *e);
s8 func_006A1F80(s8 room, s8 *route);
void func_006A2D30(EnemySetRoom *e, s8 *route, s8 n, s8 *out);
s32 func_006A2080(EnemySetRoom *e);
s32 func_006A20A0(EnemySetRoom *e);
s8 func_005CD370(f32 *out, s8 a, s8 b);

static inline u16 rnd(void) {
    return func_001ADEF0(1);
}

/* The ways out of room a (after its number in lists: room, door, door, ... -1). */
s8 *func_005CD060(s8 a, s8 **lists) {
    s8 *p;

    for (p = *lists++; p != NULL; p = *lists++) {
        if (*p++ == a) {
            return p;
        }
    }
    return NULL;
}

/* The next room on the way from one to the other, looked for depth first; its door + 1 goes to
   found. */
s8 func_005CCF30(s8 from, s8 to, s8 **lists, s32 depth, s32 *found);
#ifdef NON_MATCHING   /* a test the original makes twice */
#ifndef VERSION_F2
s8 func_005CCF30(s8 from, s8 to, s8 **lists, s32 depth, s32 *found) {
    extern s8 D_0070E650[0x80];     /* the rooms on the way so far */
    s8 *p;
    s32 i;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    D_0070E650[depth] = from;
    p = func_005CD060(from, lists);
    if (p != NULL) {
        while (*p != -1 && *found == 0) {
            if (to == *p) {
                *found = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                func_005CCF30(*p, to, lists, depth + 1, found);
            }
            p += 3;
        }
        if (*found != 0) {
            *found = p[-1] + 1;
            return p[-3];
        }
        return -1;
    }
    return -1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s8 D_0070E650[0x80];

s8 func_005CCF30(s8 from, s8 to, s8 **lists, s32 depth, s32 *found) {
    s32 temp_a3;
    s32 var_a2;
    s8 *temp_v0;
    s8 *var_s1;

    s8 temp_a0;

    var_a2 = 0;
loop_4:
    if (var_a2 >= depth) {
        if (depth >= 0x80) {
            return -1;
        }
        D_0070E650[depth] = from;
        temp_v0 = func_005CD060(from, lists);
        var_s1 = temp_v0;
        if (temp_v0 != NULL) {
loop_14:
            temp_a0 = FIELD(var_s1, s8, 0);
            if ((temp_a0 != -1) && (*found == 0)) {
                temp_a3 = depth + 1;
                if ((s8)(s64)to == temp_a0) {
                    *found = FIELD(var_s1, s8, 1) + 1;
                } else if (temp_a3 < 0x80) {
                    func_005CCF30(temp_a0, to, lists, temp_a3, found);
                }
                var_s1 += 3;
                goto loop_14;
            }
            if (*found != 0) {
                *found = FIELD(var_s1, s8, -1) + 1;
                return FIELD(var_s1, s8, -3);
            }

            return -1;
        }
        return -1;
    }
    if (D_0070E650[var_a2] == (s8)(s64)from) {
        return -1;
    }
    var_a2 += 1;
    goto loop_4;
}
#endif
#endif

/* The room to go through from room to a, and its door (-1 none). */
s8 func_005CCE40(s8 room, s8 a, u8 *out) {
    extern s8 **D_006D8EB0[];       /* by scenario */
    s8 **lists = D_006D8EB0[D_003065AA[0]];
    s32 found = 0;
    s8 *p;
    s8 r;

    if (room == a) {
        return -1;
    }
    p = func_005CD060(room, lists);
    if (p != NULL) {
        for (; *p != -1; p += 3) {
            if (a == *p) {
                *out = p[2];
                return a;
            }
        }
    }
    r = func_005CCF30(room, a, lists, 0, &found);
    *out = found - 1;
    return r;
}

/* The scenario's ways (Options 0xA4): how many rooms, a key for each (room << 8 | variant), where
   each one's part is; a part: how many points and ways, the points' and the ways' places. A way:
   from, to, how many points, which. */
typedef struct {
    s32 npoints;        /* 0x0 */
    s32 nways;          /* 0x4 */
    s32 ofs[1];         /* 0x8: the points', then the ways' */
} WayPart;

/* Point d of the way in room a from c to b (any with -1), up to 70 off it at random: 1 when it is
   the last, -1 when there isn't one. */
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d) {
    extern s32 *D_00306634[];
    s32 *w = D_00306634[0];
    s32 n = *w++;
    u16 *keys;
    WayPart *q;
    s8 *p = NULL;
    f32 *pt;
    f32 r;
    s16 ang;
    u16 key;
    s32 i;

    if (n == 0) {
        return -1;
    }
    keys = (u16 *)w;
    key = ((u16)a << 8) | D_0048AEB0[a];
    for (i = 0; i != n; i++) {
        if (keys[i] == key) {
            break;
        }
    }
    if (i == n) {
        return -1;
    }
    q = (WayPart *)((u8 *)w + n * 4 + keys[n + i]);
    if (q->npoints * q->nways == 0) {
        return -1;
    }
    for (i = 0; i < q->nways; i++) {
        p = (s8 *)q + q->ofs[q->npoints + i];
        if (p[0] == c && (p[1] == b || b == -1)) {
            break;
        }
    }
    if (i == q->nways || p[2] == 0) {
        return -1;
    }
    if (p[d + 3] >= q->npoints) {
        return -1;
    }
    pt = (f32 *)((u8 *)q + q->ofs[p[d + 3]]);
    *(Vec3 *)out = *(Vec3 *)pt;
    ang = rnd();
    r = (f32)(rnd() % 71);
    out[0] += r * func_003400C0(ang);
    out[2] += r * func_00340100(ang);
    return d + 1 == p[2];
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d) {
    f32 temp_f20;
    s32 *var_t4;
    s32 temp_a5;
    s32 temp_a6;
    s32 temp_a6_2;
    s32 var_a0;
    s32 var_a1;
    s64 temp_a1;
    s64 temp_a3;
    s64 temp_a7;
    s64 temp_s0;
    s64 temp_s3_2;
    s64 var_a5;
    s64 var_v0;
    s8 temp_a0;
    s8 temp_a2;
    u8 *temp_v1;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *var_s1;

    var_v0 = -1;
    temp_a6 = FIELD(D_00306590.rtp, s32, 0);
    temp_v1 = D_00306590.rtp + 4;
    if (temp_a6 == 0) {
        return (s8) -1;
    }
    temp_a1 = (s8)(a);
    var_a5 = 0;
    var_a0 = 0 * 2;
loop_3:
    if (((((temp_a1 & 0xFFFF) << 8) | D_0048AEB0[temp_a1]) & 0xFFFF) == FIELD(&temp_v1[var_a0], u16, 0)) {
        var_v0 = var_a5;
    } else {
        var_a5 += 1;
        var_a0 = var_a5 * 2;
        if (var_a5 != temp_a6) {
            goto loop_3;
        }
    }
    if (var_a5 == temp_a6) {
        return (s8)((s8)(var_v0));
    }
    temp_v0 = temp_v1 + (temp_a6 * 4) + FIELD((temp_v1 + ((temp_a6 + var_v0) * 2)), u16, 0);
    temp_a6_2 = FIELD(temp_v0, s32, 4);
    temp_a5 = FIELD(temp_v0, s32, 0);
    if ((temp_a5 * temp_a6_2) == 0) {
        return -1;
    }
    temp_a7 = (s8)(c);
    temp_a3 = (s8)(b);
    var_a1 = 0;
    var_t4 = (s32 *)((u8 *)temp_v0 + ((temp_a5 + 2) * 4));
loop_16:
    if (var_a1 < temp_a6_2) {
        var_s1 = (u8 *)temp_v0 + *var_t4;
        temp_a2 = FIELD(var_s1, s8, 0);
        var_t4 = (s32 *)((u8 *)var_t4 + 4);
        if (((temp_a2 != temp_a7) || (FIELD(var_s1, s8, 1) != temp_a3)) && ((temp_a2 != temp_a7) || (temp_a3 != -1))) {
            var_a1 += 1;
            goto loop_16;
        }
    }
    if ((var_a1 == temp_a6_2) || (FIELD(var_s1, s8, 2) == 0)) {
        return -1;
    }
    temp_s0 = (s8)(d);
    temp_a0 = FIELD((temp_s0 + (u8 *)var_s1), s8, 3);
    if (temp_a0 >= temp_a5) {
        return -1;
    }
    temp_v0_2 = (u8 *)temp_v0 + FIELD(((temp_a0 * 4) + (u8 *)temp_v0), s32, 8);
    FIELD(out, f32, 0) = FIELD(temp_v0_2, f32, 0);
    FIELD(out, f32, 4) = (f32)FIELD(temp_v0_2, f32, 4);
    FIELD(out, f32, 8) = (f32)FIELD(temp_v0_2, f32, 8);
    temp_s3_2 = (s16)((func_001ADEF0(1) & 0xFFFF));
    temp_f20 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 71);
    FIELD(out, f32, 0) += temp_f20 * func_003400C0((s16)temp_s3_2);
    FIELD(out, f32, 8) = (f32)(FIELD(out, f32, 8) + (temp_f20 * func_00340100((s16)temp_s3_2)));
    return (temp_s0 + 1) == FIELD(var_s1, s8, 2);
}
#endif
#endif

/* The point nearest to pos of the way in room a from c (or a itself) to b. */
s8 func_005CD380(f32 *pos, s8 a, s8 b, s8 c);
#ifdef NON_MATCHING   /* registers */
s8 func_005CD380(f32 *pos, s8 a, s8 b, s8 c) {
    extern s32 *D_00306634[];
    s32 *w = D_00306634[0];
    s32 n = *w++;
    u16 *keys;
    WayPart *q;
    s8 *p = NULL;
    f32 best = 0.0f;
    f32 dist;
    u16 key;
    s32 at = 0;
    s32 i;

    if (n == 0) {
        return -1;
    }
    keys = (u16 *)w;
    key = ((u16)a << 8) | D_0048AEB0[a];
    for (i = 0; i != n; i++) {
        if (keys[i] == key) {
            break;
        }
    }
    if (i == n) {
        return -1;
    }
    q = (WayPart *)((u8 *)w + n * 4 + keys[n + i]);
    if (q->npoints * q->nways == 0) {
        return -1;
    }
    for (i = 0; i < q->nways; i++) {
        p = (s8 *)q + q->ofs[q->npoints + i];
        if (p[1] == b && (p[0] == c || a == c)) {
            break;
        }
    }
    if (i == q->nways || p[2] == 0) {
        return -1;
    }
    for (i = 0; i < p[2]; i++) {
        if (p[i + 3] >= q->npoints) {
            return -1;
        }
        dist = func_001916E0(pos, (f32 *)((u8 *)q + q->ofs[p[i + 3]]));
        if (i == 0) {
            best = dist;
            at = 0;
        } else if (dist < best) {
            best = dist;
            at = i;
        }
    }
    return at;
}
#endif

/* The host's messages about set e: the event, the length, whose. When the entry isn't ours to
   change (0x2B) nothing is done. */
#define TELL(e, kind, len, fill) \
    if (func_001AF510() == 1) { \
        if ((e)->unk2B == 1) { \
            return; \
        } \
        MSG8(0) = kind; \
        MSG8(1) = len; \
        MSG8(3) = (e)->index; \
        fill; \
        func_001AF000(8, D_0071A000, 0, 4); \
    }

#define TELL_AT(e, kind, len, fill) \
    TELL(e, kind, len, bit = 0; func_0060E940(pos, &MSG8(4), 0, &bit); fill)

#define SET_POS(e, p) \
    (e)->pos[0] = (s32)(p)[0]; \
    (e)->pos[1] = (s32)(p)[1]; \
    (e)->pos[2] = (s32)(p)[2]

#define GET_POS(e, p) \
    (p)[0] = (f32)(e)->pos[0]; \
    (p)[1] = (f32)(e)->pos[1]; \
    (p)[2] = (f32)(e)->pos[2]

/* Its place. */
void func_00576CC0(EnemySetRoom *e, f32 *pos) {
    s8 bit;

    TELL_AT(e, 0x35, 0xC, );
    SET_POS(e, pos);
    e->unk39 = 0;
}

void func_00576E30(EnemySetRoom *e, u8 n) {
    TELL(e, 0x34, 6, MSG8(5) = n);
    e->unk39 = n;
}

/* Its room's number on the route (0x40; 0xFF: off it). */
void func_00576DA0(EnemySetRoom *e, u8 n) {
    TELL(e, 0x39, 6, MSG8(4) = n);
    e->leg = n;
}

void func_005770F0(EnemySetRoom *e, u8 n) {
    TELL(e, 0x32, 6, MSG8(5) = n);
    e->unk2A = n;
}

void func_00577180(EnemySetRoom *e, f32 *pos, u8 n) {
    s8 bit;

    TELL_AT(e, 0x4C, 0xC, MSG8(0xB) = n);
    SET_POS(e, pos);
    e->unk2A = n;
}

/* It comes back to life at pos. */
void func_00577270(EnemySetRoom *e, f32 *pos, s32 hp, u8 flags, u8 n) {
    s8 bit;

    TELL_AT(e, 0x4D, 0x10, MSG16(0xC) = hp; MSG8(0xE) = flags; MSG8(0xB) = n);
    SET_POS(e, pos);
    e->hp = hp;
    e->unk45 = flags;
    e->leg = n;
    if (e->type == 1 && e->unk46 == 1) {
        e->unk39 = 0;
    }
}

void func_005773B0(EnemySetRoom *e, f32 *pos, s32 hp, u8 flags, s8 n) {
    s8 bit;

    TELL_AT(e, 0x4E, 0x10, MSG16(0xC) = hp; MSG8(0xE) = flags; MSG8(0xB) = n);
    SET_POS(e, pos);
    e->hp = hp;
    e->unk45 = flags;
    e->leg = n;
}

void func_005774D0(EnemySetRoom *e, f32 *pos, u8 a, u8 n) {
    s8 bit;

    TELL_AT(e, 0x4F, 0xE, MSG8(0xB) = a; MSG8(0xC) = n);
    SET_POS(e, pos);
    e->unk2A = a;
    e->leg = n;
}

/* It goes into room by its door. */
void func_00576EC0(EnemySetRoom *e, u8 room, u8 door, s16 a) {
    f32 pos[3];
    s8 bit;

    if (func_001AF510() && e->unk2B != 1) {
        if (func_005CD370(pos, room, e->room) < 0) {
            GET_POS(e, pos);
        }
        MSG8(0) = 0x3A;
        MSG8(1) = 0x10;
        MSG8(3) = e->index;
        bit = 0;
        MSG8(4) = room;
        MSG8(5) = door;
        MSG16(6) = a;
        func_0060E940(pos, &MSG8(8), 0, &bit);
        func_001AF000(8, D_0071A000, 0, 4);
        SET_POS(e, pos);
        e->room = room;
        e->door = door;
        e->unk3E = a;
        e->unk39 = 0;
        if (e->obj != 0xFF) {
            func_00578910(&D_003FFCA0[e->obj], e);
        }
    }
}

/* Frames to its next move: 10 for each of its 0x3C, or 150. */
void func_006A2010(EnemySetRoom *e, Mark *m) {
    if ((m->unk12 = e->wait * 10) <= 0) {
        m->unk12 = 0x96;
    }
}

/* By its kind: frames between blows at a door, and what each takes. */
s16 func_006A2040(EnemySetRoom *e) {
    extern s16 D_006FD620[];

    return D_006FD620[e->type];
}

s16 func_006A2060(EnemySetRoom *e) {
    extern s16 D_006FD6A0[];

    return D_006FD6A0[e->type];
}

/* Its next room on the route; after the last the first. */
void func_006A1FE0(EnemySetRoom *e, s8 *route) {
    e->leg++;
    if (route[e->leg] < 0) {
        e->leg = 0;
    }
}

/* Off its route. */
void func_006A2860(EnemySetRoom *e) {
    e->leg = 0xFF;
    func_00576DA0(e, e->leg);
}

/* Set i's room asks for its thing. */
void func_0067A2F0(u8 i, s32 on);
#ifdef NON_MATCHING   /* registers */
void func_0067A2F0(u8 i, s32 on) {
    extern s8 D_006E57D0[];
    extern s8 D_006E57E0[][4];
    EnemySet *e = &D_0071A030[i];
    s32 r = D_006E57D0[e->room];

    if (r >= 0) {
        func_005403E0(D_006E57E0[(s8)r][e->unk29], on);
    }
}
#endif

/* Is the room's door barred? */
s32 func_00551BA0(u16 room, u8 door);
#ifdef NON_MATCHING   /* the and's operands */
s32 func_00551BA0(u16 room, u8 door) {
    return ((1 << door) & D_0048AFB0[room][3]) != 0;
}
#endif

s32 func_00551BE0(u16 room, u8 door);
#ifdef NON_MATCHING   /* the and's operands */
s32 func_00551BE0(u16 room, u8 door) {
    return ((1 << door) & D_0048AFB0[room][0]) != 0;
}
#endif

extern u8 D_004747C0[][0x60];       /* our room's doors ([0xB]: being struck) */
extern s16 D_00472F90[][0x18];      /* what each room's doors can still take */
void func_006838D0(s32 door);

/* n off what a door can take; at 0 it opens. */
void func_00540A30(u8 room, u8 door, s32 n);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_00540A30(u8 room, u8 door, s32 n) {
    s32 bit;

    if (door < 0x10) {
        if (room == D_003065AC[0]) {
            D_004747C0[door][0xB] = 1;
        }
        bit = 1 << door;
        if (D_0048AFB0[room][5] & bit) {
            return;
        }
        if (D_0048AFB0[room][2] & bit) {
            D_00472F90[room][door] = 0;
            D_004747C0[door][0xB] = 0;
            return;
        }
        D_00472F90[room][door] -= n;
        if (D_00472F90[room][door] <= 0) {
            D_00472F90[room][door] = 500;
            if (room == D_003065AC[0]) {
                D_004747C0[door][0xB] = 0;
                func_006838D0(door);
            }
            func_00540620(room, door, 0);
            func_00540620(room, door, 3);
        }
    } else {
        D_00472F90[room][door] -= n;
        if (D_00472F90[room][door] < 0) {
            D_00472F90[room][door] = 0;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_0048AFB4[][6];
extern u8 D_0048AFBA[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047972B[];
extern u8 F2_D_00479736[];
void F2_func_005B3BF0(f32 *arg0);
void *func_00551820(u8 id);

void func_00540A30(u8 room, u8 door, s32 n) {
    s16 *temp_a0_3;
    s16 *temp_a1_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 var_a1;
    s32 var_s1;

    u8 *temp_v0;

    temp_a1 = door & 0xFF;
    if (temp_a1 < 0x10) {
        temp_s0 = room & 0xFF;
        temp_s2 = 1 << temp_a1;
        if (!(FIELD((D_0048AFBA + (temp_s0 * 0xC)), u16, 0) & temp_s2)) {
            if (temp_s0 == D_00306590.unk1C) {
                temp_v0 = func_00551820(door);
                var_a1 = door & 0xFF;
                if (temp_v0 != NULL) {
                    switch (FIELD(temp_v0, u8, 0x30)) {
                    case 0:
                        F2_func_005B3BF0(D_00470090.partMtx[FIELD(temp_v0, s32, 0x4C)].m[0]);
                        break;
                    case 2:
                        F2_func_005B3BF0(D_00470090.partMtx[FIELD(temp_v0, s32, 0x44)].m[0]);
                        break;
                    }
                    var_a1 = door & 0xFF;
                }
                FIELD((F2_D_0047972B + (var_a1 * 0x60)), s8, 0) = 1;
            }
            if (*D_0048AFB4[temp_s0] & temp_s2) {
                temp_a2 = door & 0xFF;
                temp_a1_2 = temp_a2 * 0x60;
                FIELD(((temp_a2 * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (temp_s0 << 6))), s16, 0) = 0;
                FIELD((F2_D_0047972B + temp_a1_2), s8, 0) = 0;
                FIELD((F2_D_00479736 + temp_a1_2), s16, 0) = 0;
                return;
            }
            temp_a2_2 = door & 0xFF;
            temp_a1_3 = (s16 *)((temp_a2_2 * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (temp_s0 << 6)));
            *temp_a1_3 -= n;
            if (*temp_a1_3 <= 0) {
                *temp_a1_3 = 0x1F4;
                var_s1 = door & 0xFF;
                if (temp_s0 == D_00306590.unk1C) {
                    temp_a0_2 = temp_a2_2 * 0x60;
                    FIELD((F2_D_0047972B + temp_a0_2), s8, 0) = 0;
                    FIELD((F2_D_00479736 + temp_a0_2), s16, 0) = 0;
                    func_006838D0(door);
                    var_s1 = door & 0xFF;
                }
                temp_s0_2 = room & 0xFF;
                func_00540620(temp_s0_2, var_s1, 0);
                func_00540620(temp_s0_2, var_s1, 3);
            }
        }
    } else {
        temp_a0_3 = (s16 *)((temp_a1 * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + ((room & 0xFF) << 6)));
        *temp_a0_3 -= n;
        if (*temp_a0_3 < 0) {
            *temp_a0_3 = 0;
        }
    }
}
#endif
#endif

/* A blow of n at a door (a fifth when it is barred), told to the others. */
void func_0064F1D0(u8 room, u8 door, s32 n);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_0064F1D0(u8 room, u8 door, s32 n) {
    struct {
        u8 kind;
        u8 len;
        u8 unk2[2];
        u8 n;           /* 0x4 */
        u8 unk5[3];
        struct {
            u8 room;
            u8 door;
            s16 n;
        } blow[10];     /* 0x8 */
    } msg;
    f32 f;
    s32 bit;

    if (func_001AF510() == 1) {
        bit = 1 << door;
        if (D_0048AFB0[room][2] & bit) {
            D_00472F90[room][door] = 0;
            D_004747C0[door][0xB] = 0;
            return;
        }
        f = (f32)n;
        msg.n = 0;
        if (D_0048AFB0[room][3] & bit) {
            f /= 5.0f;
        }
        if (!(f < 1.0f)) {
            func_00540A30(room, door, (s32)f);
            if (!(D_0048AFB0[D_003065AC[0]][2] & bit)) {
                msg.blow[msg.n].n = (s32)f;
                msg.blow[msg.n].door = door;
                msg.blow[msg.n].room = room;
                msg.n++;
            }
            msg.kind = 4;
            msg.len = 0x30;
            func_001AF000(5, &msg, 0, 2);
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_0048AFB6[][6];

void func_0064F1D0(u8 room, u8 door, s32 n) {
    u8 frame[0x90];
    f32 var_f20;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;

    s32 temp_s1;

    temp_a1 = door & 0xFF;
    if (func_001AF510() == 1) {
        temp_a2 = room & 0xFF;
        temp_s1 = 1 << temp_a1;
        if (*D_0048AFB4[temp_a2] & temp_s1) {
            FIELD(((temp_a1 * 2) + (F2_D_00476DD0 + 0x910 + (temp_a2 << 6))), s16, 0) = 0;
            temp_a1_2 = temp_a1 * 0x60;
            FIELD((F2_D_0047972B + temp_a1_2), s8, 0) = 0;
            FIELD((F2_D_00479736 + temp_a1_2), s16, 0) = 0;
            return;
        }
        FIELD(frame, u8, 0x64) = 0;
        var_f20 = (f32)n;
        if (*D_0048AFB6[temp_a2] & temp_s1) {
            var_f20 /= 5.0f;
        }
        if (!(var_f20 < 1.0f)) {
            func_00540A30(room, door, (s32)var_f20);
            if (!(*D_0048AFB4[D_00306590.unk1C] & temp_s1)) {
                FIELD(((FIELD(frame, u8, 0x64) * 4) + (s32)frame), s16, 0x6A) = (s16)(s32)var_f20;
                FIELD(((FIELD(frame, u8, 0x64) * 4) + (s32)frame), u8, 0x69) = door;
                FIELD(((FIELD(frame, u8, 0x64) * 4) + (s32)frame), u8, 0x68) = room;
                FIELD(frame, u8, 0x64) = 1;
                FIELD(frame, s8, 0x60) = 4;
                FIELD(frame, s8, 0x61) = (FIELD(frame, u8, 0x64) * 4) + 8;
                func_001AF000(5, (frame + 0x60), 0, 2);
            }
        }
    }
}
#endif
#endif

/* Scenario 1's ways (its enemies go from each room to one other). */
extern s8 D_006D71B0[];             /* by room: the next one */
extern s8 D_006D71C0[];             /* the one before (0: itself) */

/* It starts its way in its room, from where it stands (told with its place when a). */
void func_005A0BD0(EnemySetRoom *e, Mark *m, s32 a) {
    f32 pos[3];
    s8 to = D_006D71B0[e->room];
    s8 from;

    if (to > 0) {
        from = D_006D71C0[e->room];
        if (from <= 0) {
            from = e->room;
        }
        GET_POS(e, pos);
        m->unk10 = func_005CD380(pos, e->room, to, from);
        m->unk16 = func_005CD130(pos, e->room, to, from, (s8)m->unk10);
        m->unk12 = e->wait * 30;
        if (a) {
            func_00577180(e, pos, 0);
            m->unk18[0] = 0;
            return;
        }
        func_005770F0(e, 0);
    }
    m->unk18[0] = 0;
}

/* Into room a. */
s32 func_005A0EB0(EnemySetRoom *e, Mark *m, s8 a) {
    f32 pos[3];
    u8 door;
    s8 room;
    s8 to;

    if (func_005CCE40(e->room, a, &door) < 0) {
        return 0;
    }
    m->unk18[0] = 0;
    func_0067A2F0(e->index, 1);
    room = e->room;
    to = D_006D71B0[a];
    m->unk16 = func_005CD370(pos, a, room);
    if (to >= 0 && m->unk16 >= 0) {
        m->unk10 = func_005CD380(pos, a, to, room);
        m->unk16 = func_005CD130(pos, a, to, room, (s8)m->unk10);
    }
    func_00576EC0(e, a, door, rnd() & 7);
    return 1;
}

/* What it does at a point of room a's way (0x39), by the room's list; at room 5's last it sets
   events 4, 0x10 and 0x11 off. */
u8 func_005A0DD0(Mark *m, s8 a);
#ifdef NON_MATCHING   /* a register */
u8 func_005A0DD0(Mark *m, s8 a) {
    extern u8 *D_006D71F0[];
    u8 *t = D_006D71F0[a];
    u16 k;
    u8 r;

    if (t != NULL) {
        k = m->unk10;
        r = 0;
        if (k >= t[0]) {
            return r;
        }
        r = t[k + 1];
        if (a == 5 && k == 3 && (D_0048AD90[0] & 8) && !(D_0048AD90[0] & 0x10)
            && !(D_0048AD90[0] & 0x10000) && !(D_0048AD90[0] & 0x20000)) {
            func_005403E0(4, 1);
            func_005403E0(0x10, 1);
            func_005403E0(0x11, 1);
        }
    } else {
        r = 0;
    }
    return r;
}
#endif

/* Waits, then through the door to room a (1); -1 when it is shut. */
s32 func_005A1000(EnemySetRoom *e, Mark *m, s8 a) {
    u8 door;
    s8 room = e->room;
    s32 r = 0;

    if (func_005CCE40(room, a, &door) < 0) {
        return 0;
    }
    if (--m->unk12 <= 0) {
        if (func_00551BA0(room, door) || func_00551BE0(room, door)) {
            m->unk12 = func_006A2040(e);
            r = -1;
        } else if (func_005A0EB0(e, m, a)) {
            r = 1;
        }
    }
    return r;
}

/* Strikes the shut door until it opens, then through it. */
s32 func_005A1100(EnemySetRoom *e, Mark *m, s8 a) {
    s8 room = e->room;
    s32 r = 0;
    u8 there;
    u8 back;
    s32 n;

    if (func_005CCE40(room, a, &there) < 0) {
        return 0;
    }
    if (func_005CCE40(a, room, &back) < 0) {
        return 0;
    }
    if (--m->unk12 <= 0) {
        n = func_006A2060(e);
        m->unk12 = func_006A2040(e);
        func_0064F1D0(room, there, n);
        func_0064F1D0(a, back, n);
    }
    if (!func_00551BA0(a, there) && !func_00551BE0(a, there) && func_005A0EB0(e, m, a)) {
        r = 1;
    }
    return r;
}

/* The first step (b 0): 8 waits to be let in, 0x14 / 0x15 dead for good or for now, 0x16 gone,
   0xA while a scene plays. */
s32 func_005A0720(EnemySetRoom *e, Mark *m) {
    if (e->unk2E == 0) {
        m->unk18[0] = 8;
    } else if (e->unk45 & 1) {
        if (func_006A2080(e)) {
            m->unk18[0] = 0x14;
        } else {
            m->unk18[0] = 0x15;
        }
    } else if (e->unk45 & 2) {
        m->unk18[0] = 0x16;
    } else {
        func_005A0BD0(e, m, 0);
        if ((s8)D_0048BF60.unk28 != 0) {
            m->unk18[0] = 0xA;
        }
    }
    return 0;
}

/* Kind 2: it shows at a set place (by its 0x34) once it may (0x2E). */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ShowAt;

#define SHOW(e, m) \
    m->unk18[0] = 1; \
    at = &D_006D7270[D_003065AA[0]][e->unk2F[5]]; \
    pos[0] = (f32)at->x; \
    pos[1] = (f32)at->y; \
    pos[2] = (f32)at->z; \
    func_00577180(e, pos, 0)

s32 func_005A12D0(EnemySetRoom *e, Mark *m);
#ifdef NON_MATCHING   /* registers */
s32 func_005A12D0(EnemySetRoom *e, Mark *m) {
    extern ShowAt *D_006D7270[];
    f32 pos[3];
    ShowAt *at;

    if (e->unk2E != 0) {
        SHOW(e, m);
    } else {
        m->unk18[0] = 0;
    }
    return 0;
}
#endif

s32 func_005A1370(EnemySetRoom *e, Mark *m);
#ifdef NON_MATCHING   /* registers */
s32 func_005A1370(EnemySetRoom *e, Mark *m) {
    extern ShowAt *D_006D7270[];
    f32 pos[3];
    ShowAt *at;

    if (m->unk18[0] == 0 && e->unk2E != 0) {
        SHOW(e, m);
    }
    return 0;
}
#endif

/* Back to life at the place its table gives (func_00602EA0). */
void func_006A20F0(EnemySetRoom *e, Mark *m) {
    f32 pos[3];
    s8 leg[4];          /* from, here, to */
    s8 *route;
    s32 *at;
    s8 n;

    if ((route = func_006A1ED0(e)) != NULL) {
        n = func_006A1F80(e->room, route);
        if (n >= 0) {
            func_006A2D30(e, route, n, leg);
            at = (s32 *)func_00602EA0(e->room, D_0048AEB0[e->room], e->unk2F[9]);
            if (at != NULL) {
                pos[0] = (f32)at[1];
                pos[1] = (f32)at[2];
                pos[2] = (f32)at[3];
                m->unk10 = func_005CD380(pos, leg[1], leg[2], leg[0]);
                m->unk16 = func_005CD130(pos, leg[1], leg[2], leg[0], (s8)m->unk10);
                m->unk12 = e->wait * 30;
                e->unk45 &= 0xFC;
                func_00577270(e, pos, e->maxHp, e->unk45, n);
            }
        }
    }
}

/* Back to life where it is. */
void func_006A2240(EnemySetRoom *e, Mark *m, s32 hp, u8 flags, s8 *leg, u8 n) {
    f32 pos[3];

    GET_POS(e, pos);
    m->unk10 = func_005CD380(pos, leg[1], leg[2], leg[0]);
    m->unk16 = func_005CD130(pos, leg[1], leg[2], leg[0], (s8)m->unk10);
    func_006A2010(e, m);
    func_005773B0(e, pos, hp, flags, n);
    m->unk18[0] = 0;
}

/* The other scenarios' enemies follow a route (func_006A1ED0): it starts, from where it stands. */
void func_006A2870(EnemySetRoom *e, Mark *m);
#ifdef NON_MATCHING   /* the original keeps the addresses of two legs */
void func_006A2870(EnemySetRoom *e, Mark *m) {
    f32 pos[3];
    s8 leg[4];
    s8 *route;
    s8 n;

    if ((route = func_006A1ED0(e)) == NULL) {
        func_006A2860(e);
        return;
    }
    n = func_006A1F80(e->room, route);
    if (n < 0) {
        func_006A2860(e);
        return;
    }
    func_006A2D30(e, route, (s8)e->leg, leg);
    if (e->room == leg[1]) {
        n = e->leg;
    }
    func_006A2D30(e, route, n, leg);
    GET_POS(e, pos);
    m->unk10 = func_005CD380(pos, leg[1], leg[2], leg[0]);
    m->unk16 = func_005CD130(pos, leg[1], leg[2], leg[0], (s8)m->unk10);
    func_006A2010(e, m);
    func_005774D0(e, pos, 0, n);
    m->unk18[0] = 0;
}
#endif

/* Waits at the door to room a: 1 through it, -1 it is shut. */
s32 func_006A29D0(EnemySetRoom *e, Mark *m, s8 a);
#ifdef NON_MATCHING   /* a repeated r = 1 */
s32 func_006A29D0(EnemySetRoom *e, Mark *m, s8 a) {
    s32 r = 0;
    u8 door;
    s8 d;

    if (func_005CCE40(e->room, a, &door) < 0) {
        return 0;
    }
    if (--m->unk12 <= 0) {
        d = door;
        if (d < 0x10) {
            r = 1;
            if (func_00551BA0(e->room, d) || func_00551BE0(e->room, door)) {
                m->unk12 = func_006A2040(e);
                r = -1;
            } else {
                r = 1;
            }
        } else {
            r = 1;
        }
    }
    return r;
}
#endif

/* Strikes it: 1 once it is open. */
#ifndef VERSION_F2
s32 func_006A2AB0(EnemySetRoom *e, Mark *m, s8 a) {
    u8 there;
    u8 back;
    s32 n;
    s32 r = 0;

    if (func_005CCE40(e->room, a, &there) < 0) {
        return 0;
    }
    if (func_005CCE40(a, e->room, &back) < 0) {
        return 0;
    }
    if (--m->unk12 <= 0) {
        n = func_006A2060(e);
        m->unk12 = func_006A2040(e);
        func_0064F1D0(e->room, back, n);
        func_0064F1D0(a, there, n);
    }
    if (!func_00551BA0(a, there) && !func_00551BE0(a, there)) {
        r = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_005CDEB0(s32 arg0, s32 arg1, s8 *arg2, s8 *arg3);

s32 func_006A2AB0(EnemySetRoom *e, Mark *m, s8 a) {
    u8 frame[0x70];
    s16 temp_v0;
    s32 var_s0;
    s64 temp_s4;

    u16 temp_s1;

    var_s0 = 0;
    if ((s8)F2_func_005CDEB0((s64)FIELD(e, s8, 0x22), (s64)a, (s8 *)(frame + 0x6F), (s8 *)(frame + 0x6E)) < 0) {
        return 0;
    }
    temp_v0 = FIELD(m, s16, 0x12) - 1;
    FIELD(m, s16, 0x12) = temp_v0;
    if (temp_v0 <= 0) {
        temp_s4 = (s16)(func_006A2060(e));
        FIELD(m, s16, 0x12) = func_006A2040(e);
        func_0064F1D0((u8)FIELD(e, s8, 0x22), (u8)FIELD(frame, s8, 0x6E), (s32)temp_s4);
        func_0064F1D0(a & 0xFF, (u8)FIELD(frame, s8, 0x6F), (s32)temp_s4);
    }
    temp_s1 = (s8)(s64)a & 0xFFFF;
    if ((func_00551BA0(temp_s1, (u8)FIELD(frame, s8, 0x6F)) == 0) && (func_00551BE0(temp_s1, (u8)FIELD(frame, s8, 0x6F)) == 0)) {
        var_s0 = 1;
    }
    return var_s0;
}
#endif

/* Into room a, the next of its route. */
s32 func_006A2BE0(EnemySetRoom *e, Mark *m, s8 a, s8 *route) {
    f32 pos[3];
    u8 door;
    s8 room;
    s8 to;

    if (func_005CCE40(e->room, a, &door) < 0) {
        return 0;
    }
    func_006A1FE0(e, route);
    to = route[e->leg + 1];
    room = e->room;
    if (to < 0) {
        to = route[0];
    }
    m->unk16 = func_005CD370(pos, a, room);
    if (m->unk16 >= 0) {
        m->unk10 = func_005CD380(pos, a, to, room);
        m->unk16 = func_005CD130(pos, a, to, room, (s8)m->unk10);
    }
    func_006A2010(e, m);
    func_00576EC0(e, a, door, rnd() & 7);
    func_00576DA0(e, e->leg);
    return 1;
}

s32 func_006A2330(EnemySetRoom *e, Mark *m) {
    if (e->unk2E == 0) {
        m->unk18[0] = 8;
    } else if (e->unk45 & 1) {
        if (func_006A2080(e)) {
            m->unk18[0] = 0x14;
        } else {
            m->unk18[0] = 0x15;
        }
    } else if (e->unk45 & 2) {
        m->unk18[0] = 0x16;
    } else {
        func_006A2870(e, m);
        if ((s8)D_0048BF60.unk28 != 0) {
            m->unk18[0] = 0xA;
        }
    }
    return 0;
}

/* Its steps (b 1), as scenario 1's (func_005A07C0): 0 along the room's way, 1 at the door, 2
   strikes it; 1 when it went through. */
s32 func_006A23D0(EnemySetRoom *e, Mark *m);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_006A23D0(EnemySetRoom *e, Mark *m) {
    f32 pos[3];
    s8 leg[4];
    s8 *route;
    s8 n;
    s32 r = 0;

    if ((route = func_006A1ED0(e)) == NULL) {
        return 0;
    }
    switch (m->unk18[0]) {
    case 0:
        if (e->unk2E == 0) {
            m->unk18[0] = 8;
            break;
        }
        if (e->unk45 & 1) {
            if (func_006A2080(e)) {
                m->unk18[0] = 0x14;
            } else {
                m->unk18[0] = 0x15;
            }
            break;
        }
        if (e->unk45 & 2) {
            m->unk18[0] = 0x16;
            break;
        }
        if ((s8)D_0048BF60.unk28 != 0) {
            m->unk18[0] = 0xA;
            break;
        }
        if (m->unk16 < 0) {
            return 0;
        }
        if (e->leg == 0xFF) {
            return 0;
        }
        func_006A2D30(e, route, (s8)e->leg, leg);
        if (--m->unk12 <= 0) {
            func_006A2010(e, m);
            if (m->unk16 == 0) {
                m->unk10++;
                m->unk16 = func_005CD130(pos, leg[1], leg[2], leg[0], (s8)m->unk10);
                func_00576CC0(e, pos);
            } else {
                m->unk18[0]++;
                m->unk12 = 0x5A;
            }
        }
        break;
    case 1:
        func_006A2D30(e, route, (s8)e->leg, leg);
        switch ((s8)func_006A29D0(e, m, leg[2])) {
        case 1:
            func_006A2BE0(e, m, leg[2], route);
            m->unk18[0] = 0;
            r = 1;
            break;
        case -1:
            m->unk18[0]++;
            break;
        }
        break;
    case 2:
        func_006A2D30(e, route, (s8)e->leg, leg);
        if (func_006A2AB0(e, m, leg[2])) {
            func_006A2BE0(e, m, leg[2], route);
            m->unk18[0] = 0;
            r = 1;
        }
        break;
    case 8:
        if (e->unk2E != 0) {
            func_006A2870(e, m);
        }
        break;
    case 0xA:
        if ((s8)D_0048BF60.unk28 == 0) {
            func_006A2870(e, m);
        }
        break;
    case 0x14:
        if (func_006A20A0(e)) {
            m->unk18[0] = 0;
            func_006A20F0(e, m);
        }
        break;
    case 0x15:
        if ((route = func_006A1ED0(e)) == NULL) {
            return 0;
        }
        if ((n = func_006A1F80(e->room, route)) < 0) {
            return 0;
        }
        func_006A2D30(e, route, (s8)e->leg, leg);
        if (e->room == leg[1]) {
            n = e->leg;
        }
        func_006A2D30(e, route, n, leg);
        if (D_00386310[e->index] == 0xFF) {
            func_006A2240(e, m, e->maxHp, 0, leg, n);
            m->unk18[0] = 0;
        }
        break;
    case 0x16:
        if ((route = func_006A1ED0(e)) == NULL) {
            return 0;
        }
        if ((n = func_006A1F80(e->room, route)) < 0) {
            return 0;
        }
        func_006A2D30(e, route, (s8)e->leg, leg);
        if (e->room == leg[1]) {
            n = e->leg;
        }
        func_006A2D30(e, route, n, leg);
        func_006A2240(e, m, e->hp, e->unk45 & ~2, leg, n);
        m->unk18[0] = 0;
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006A23D0(EnemySetRoom *e, Mark *m) {
    u8 frame[0x70];
    s16 temp_v0_2;
    s32 var_s0;
    s64 var_s3;
    s64 var_s4;
    s8 *temp_v0;
    s8 *temp_v0_3;
    s8 *temp_v0_4;
    u8 temp_v1;

    u8 temp_v1_2;

    var_s0 = 0;
    temp_v0 = func_006A1ED0((EnemySet *) e);
    if (temp_v0 == NULL) {
        return 0;
    }
    switch (FIELD(m, u8, 0x18)) {
    case 0:
        if (FIELD(e, u8, 0x2E) == 0) {
            FIELD(m, u8, 0x18) = 8;
            return var_s0;
        }
        temp_v1 = FIELD(e, u8, 0x45);
        if (temp_v1 & 1) {
            if (func_006A2080(e) != 0) {
                FIELD(m, u8, 0x18) = 0x14;
            } else {
                FIELD(m, u8, 0x18) = 0x15;
            }
            return var_s0;
        }
        if (temp_v1 & 2) {
            FIELD(m, u8, 0x18) = 0x16;
            return var_s0;
        }
        if (D_0048BF60.unk28 != 0) {
            FIELD(m, u8, 0x18) = 0xA;
            return var_s0;
        }
        if (FIELD(m, s16, 0x16) < 0) {
            return 0;
        }
        temp_v1_2 = FIELD(e, u8, 0x40);
        if (temp_v1_2 == 0xFF) {
            return 0;
        }
        func_006A2D30(e, temp_v0, (s8)((s8)(temp_v1_2)), (s8 *)(frame + 0x6C));
        temp_v0_2 = FIELD(m, s16, 0x12) - 1;
        FIELD(m, s16, 0x12) = temp_v0_2;
        if (((s16)(temp_v0_2)) <= 0) {
            func_006A2010(e, m);
            if (FIELD(m, s16, 0x16) == 0) {
                FIELD(m, u16, 0x10) += 1;
                FIELD(m, s16, 0x16) = (s16)((s8)(func_005CD130((f32 *)(frame + 0x60), FIELD(frame, s8, 0x6D), FIELD(frame, s8, 0x6E), FIELD(frame, s8, 0x6C), (s8)FIELD(m, s8, 0x10))));
                func_00576CC0(e, (f32 *)(frame + 0x60));
            } else {
                FIELD(m, u8, 0x18) += 1;
                FIELD(m, s16, 0x12) = 0x5A;
            }
        }
    default:
        return var_s0;
    case 1:
        func_006A2D30(e, temp_v0, (s8)FIELD(e, u8, 0x40), (s8 *)(frame + 0x6C));
        switch (((s8)(func_006A29D0(e, m, FIELD(frame, s8, 0x6E))))) {
        case 1:
            func_006A2BE0(e, m, FIELD(frame, s8, 0x6E), temp_v0);
            FIELD(m, u8, 0x18) = 0;
            var_s0 = 1;
            break;
        case -1:
            FIELD(m, u8, 0x18) += 1;
            break;
        }
        return var_s0;
    case 2:
        func_006A2D30(e, temp_v0, (s8)FIELD(e, u8, 0x40), (s8 *)(frame + 0x6C));
        if (func_006A2AB0(e, m, FIELD(frame, s8, 0x6E)) != 0) {
            func_006A2BE0(e, m, FIELD(frame, s8, 0x6E), temp_v0);
            FIELD(m, u8, 0x18) = 0;
            var_s0 = 1;
        }
        return var_s0;
    case 8:
        if (FIELD(e, u8, 0x2E) != 0) {
            func_006A2870(e, m);
        }
        return var_s0;
    case 0xA:
        if (D_0048BF60.unk28 == 0) {
            func_006A2870(e, m);
        }
        return var_s0;
    case 0x14:
        if (func_006A20A0(e) != 0) {
            FIELD(m, u8, 0x18) = 0;
            func_006A20F0(e, m);
        }
        return var_s0;
    case 0x15:
        temp_v0_3 = func_006A1ED0((EnemySet *) e);
        if (temp_v0_3 == NULL) {
            return 0;
        }
        var_s4 = (s8)(func_006A1F80(FIELD(e, s8, 0x22), temp_v0_3));
        if (var_s4 < 0) {
            return 0;
        }
        func_006A2D30(e, temp_v0_3, (s8)FIELD(e, u8, 0x40), (s8 *)(frame + 0x6C));
        if ((u8)FIELD(e, s8, 0x22) == FIELD(frame, s8, 0x6D)) {
            var_s4 = (s64)(s8)FIELD(e, u8, 0x40);
        }
        func_006A2D30(e, temp_v0_3, (s8)var_s4, (s8 *)(frame + 0x6C));
        if ((FIELD(e, u8, 0x45) & 1) && (FIELD(e, u8, 0x44) != 2) && (D_00386310[FIELD(e, u8, 0)] == 0xFF)) {
            func_006A2240(e, m, (s32)FIELD(e, s16, 0x1E), 0, (s8 *)(frame + 0x6C), var_s4 & 0xFF);
block_59:
            FIELD(m, u8, 0x18) = 0;
        }
        return var_s0;
    case 0x16:
        temp_v0_4 = func_006A1ED0((EnemySet *) e);
        if (temp_v0_4 == NULL) {
            return 0;
        }
        var_s3 = (s8)(func_006A1F80(FIELD(e, s8, 0x22), temp_v0_4));
        if (var_s3 < 0) {
            return 0;
        }
        func_006A2D30(e, temp_v0_4, (s8)FIELD(e, u8, 0x40), (s8 *)(frame + 0x6C));
        if ((u8)FIELD(e, s8, 0x22) == FIELD(frame, s8, 0x6D)) {
            var_s3 = (s64)(s8)FIELD(e, u8, 0x40);
        }
        func_006A2D30(e, temp_v0_4, (s8)var_s3, (s8 *)(frame + 0x6C));
        func_006A2240(e, m, (s32)FIELD(e, s16, 0x1C), FIELD(e, u8, 0x45) & ~2 & 0xFF, (s8 *)(frame + 0x6C), var_s3 & 0xFF);
        goto block_59;
    }
}
#endif
#endif

s32 func_005A07C0(EnemySetRoom *e, Mark *m);
s32 func_0069C3F0(EnemySetRoom *e, Mark *m);
s32 func_0069C4C0(EnemySetRoom *e, Mark *m);

/* The scenarios' handlers (func_0055D5F0): kind a 0, first b 0, then every frame b 1. */
#define HANDLER(first, step) \
    u8 when = b; \
    s32 r = 0; \
\
    if (when == 0) { \
        switch ((u8)a) { \
        case 0: \
            r = first(e, m); \
            break; \
        } \
    } \
    if (when == 1) { \
        switch ((u8)a) { \
        case 0: \
            r = step(e, m); \
            break; \
        } \
    } \
    return r

s32 func_00543300(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    HANDLER(func_006A2330, func_006A23D0);
}

s32 func_0058A9E0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    HANDLER(func_006A2330, func_006A23D0);
}

#ifndef VERSION_F2
s32 func_0069C9C0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    HANDLER(func_0069C3F0, func_0069C4C0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_006F2270(u8 *arg0, u8 *arg1);
s32 F2_func_006F23F0(EnemySet *arg0, u8 *arg1);

s32 func_0069C9C0(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    s32 temp_s2;
    s32 temp_v1;

    s32 var_v0;

    var_v0 = 0;
    temp_s2 = b & 0xFF;
    if (temp_s2 == 0) {
        switch ((a & 0xFF)) {
        case 0:
            var_v0 = func_006A2330(e, m);
            break;
        case 1:
            var_v0 = F2_func_006F2270((u8 *)e, (u8 *)m);
            break;
        }
    }
    temp_v1 = a & 0xFF;
    if (temp_s2 == 1) {
        switch (temp_v1) {
        case 0:
            return func_006A23D0(e, m);
        case 1:
            var_v0 = F2_func_006F23F0((EnemySet *) e, (u8 *)m);

            return var_v0;
        default:
            return var_v0;
        }
    } else {
        return var_v0;
    }
}
#endif

#ifndef VERSION_F2
s32 func_006A1E40(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    HANDLER(func_005A0720, func_005A07C0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006A1E40(EnemySetRoom *e, Mark *m, s32 a, s32 b) {
    s32 temp_s0;

    s32 var_v0;

    var_v0 = 0;
    temp_s0 = b & 0xFF;
    if (temp_s0 == 0) {
        if (a & 0xFF) {
        } else {
            var_v0 = func_006A2330(e, m);
        }
    }
    if (temp_s0 == 1) {
        if (a & 0xFF) {
            return var_v0;
        }
        var_v0 = func_006A23D0(e, m);

        return var_v0;
    }
    return var_v0;
}
#endif

/* The man of leeches (type 0x1B, scenario 3) goes through the ducts: from any of some rooms to any other. */
typedef struct {
    s8 n;               /* half minutes */
    s8 of;              /* % */
} LeechWait;

typedef struct {
    u8 v[5];
} LeechWants;

#define FRAMES(n) ((D_00306590.unkC != 0) ? (n) / 2 : (n))

extern s8 D_006FD0A0[];             /* the rooms (0 ends) */
extern LeechWait D_0023B0D0[4];
extern LeechWants D_0023B0D8;       /* what to look for in a room, best first: & 1 .., & 2 a player, & 4 a hurt one */
extern u8 D_0023BE14;               /* players */
extern DrawObjFull D_00476DD0[];

void *memset(void *p, s32 c, u32 n);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
u8 func_00585920(u8 room, u16 id);
u8 func_0059FE80(u8 room, s8 how);
s32 func_005A01A0(f32 *out, u8 room, s8 i);
s32 func_005A0220(u8 room);
s8 func_005A0260(u8 a, u16 room);

/* Set e is put in a room at pos, by its door (duct), and the others are told. */
void func_005775E0(EnemySetRoom *e, u8 room, f32 *pos, u8 door) {
    s8 bit;

    if (func_001AF510() != 0 && e->unk2B != 1) {
        MSG8(0) = 0x33;
        MSG8(1) = 0xE;
        MSG8(3) = e->index;
        MSG8(4) = room;
        MSG8(5) = door;
        bit = 0;
        func_0060E940(pos, &MSG8(6), 0, &bit);
        func_001AF000(8, D_0071A000, 0, 4);
        SET_POS(e, pos);
        e->room = room;
        e->door = door;
        e->unk39 = 0;
        if (e->obj != 0xFF) {
            func_00578910(&D_003FFCA0[e->obj], e);
        }
    }
}

/* How long until it goes again. */
#define LEECH_WAIT(m) \
    { \
        s8 left = rnd() % 100; \
        s32 k; \
        for (k = 0; k < 4; k++) { \
            left -= D_0023B0D0[k].of; \
            if (left < 0) { \
                (m)->unk14 = (s16)FRAMES(60) * D_0023B0D0[k].n; \
                break; \
            } \
        } \
    }

#ifdef NON_MATCHING   /* first draft */
s32 func_0069C3F0(EnemySetRoom *e, Mark *m) {
    LEECH_WAIT(m)
    m->unk16 = FRAMES(2400);
    return 0;
}
#endif

#ifdef NON_MATCHING   /* first draft */
s32 func_0069C4C0(EnemySetRoom *e, Mark *m) {
    LeechWants wants = D_0023B0D8;
    f32 pos[4];
    u8 has[0x20];
    s8 to[0x20];
    s8 leeches[0x24];
    s32 i, n;
    s32 look;
    s32 door;
    u8 room;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (e->unk2E == 0) {
        return 0;
    }
    if (m->unk16 > 0) {
        if (--m->unk16 == 0 && func_005A0220(e->room) != 0) {
            m->unk16 = FRAMES(2400);
        }
    }
    if (--m->unk14 > 0) {
        return 0;
    }
    memset(leeches, 0, sizeof(leeches));
    for (i = 0; i < D_0048BF60.unkBE; i++) {
        EnemySet *s = &D_0071A030[i];

        if (s != e && s->type == 0x1B && (D_0048AC10.flags[s->flag >> 5] & (1 << (s->flag & 0x1F)))
            && s->room < 0x24) {
            leeches[s->room]++;
        }
    }
    memset(has, 0, sizeof(has));
    for (i = 0; D_006FD0A0[i] > 0; i++) {
        if (func_005A0260(e->flag, D_006FD0A0[i]) == 0 && leeches[D_006FD0A0[i]] < 2) {
            s8 is = 0;

            if ((s8)func_00585920(D_006FD0A0[i], 0x3200) > 0) {
                is |= 1;
            }
            for (n = 0; n < D_0023BE14; n++) {
                DrawObjFull *o = &D_00476DD0[n];

                if (o->active != 0 && func_00634640(o, 0) == 0 && o->unk1E2 == D_006FD0A0[i]) {
                    is |= 2;
                    if (o->unkBA0 & 2) {
                        is |= 4;
                    }
                }
            }
            has[i] = is;
        }
    }
    for (look = 0; look < 5; look++) {
        n = 0;
        for (i = 0; D_006FD0A0[i] > 0; i++) {
            if (func_005A0260(e->flag, D_006FD0A0[i]) == 0 && leeches[D_006FD0A0[i]] < 2
                && wants.v[look] == (wants.v[look] & has[i])) {
                to[n++] = D_006FD0A0[i];
            }
        }
        if (n > 0) {
            LEECH_WAIT(m)
            room = to[rnd() % n];
            if (e->room == room || func_005A0260(e->flag, room) != 0 || leeches[room] >= 2) {
                return 0;
            }
            door = func_0059FE80(room, look);
            if (door < 0 || (s8)func_005A01A0(pos, room, door) == 0) {
                return 0;
            }
            func_005775E0(e, room, pos, door);
            if (wants.v[look] & 1) {
                m->unk16 = FRAMES(2400);
            }
            if (!(wants.v[look] & 2)) {
                m->unk14 = FRAMES(1800);
            }
            return 1;
        }
    }
    return 0;
}
#endif

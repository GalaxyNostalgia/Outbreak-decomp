#include "common.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "zone.h"
#include "thing.h"

/* The room script's instructions about enemies (scriptops.c explains them). */

#define U8(i) (*(u8 *)&args[i])
#define U16(i) (*(u16 *)&args[i])
#define S16(i) (*(s16 *)&args[i])
#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

extern s32 D_0023BE14;          /* characters in the game */
extern DrawObjFull D_00476DD0[];
extern s16 D_0023BD88;          /* how many zones are free (0x80: none is in use) */
extern Zone *D_0023BD90;        /* the last */
extern EnemySet D_0071A030[0x100];

void func_005403E0(s32 id, u8 arg);
ret_u8 func_00634640(DrawObjFull *o, s32 a);
s32 func_005AC010(void *z, f32 *pos);
void *memset(void *p, s32 c, u32 n);

/* The zone of kind 12 (sub-kind 0) with id n, or NULL. */
static inline Zone *area_zone(s32 n) {
    Zone *z;

    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 12 && z->u.id == 0 && z->unk44 == n) {
            return z;
        }
    }
    return NULL;
}

/* ---- the plants (enemy types 0x33 and 0x35) ---- */

extern Thing D_003FFCA0[0x32];

/* 0x160: group args[0] of 0x33 wakes with args[2] health, reaching args[3] */
s32 func_00661F20(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00661F20(u32 *args) {
    u16 group = U16(0);
    s32 c = args[1];
    u16 hp = U16(2);
    f32 size = args[3];
    s32 b = args[4];
    EnemySet *e;
    Thing *t;
    s32 i;

    if (group <= 0 || hp <= 0) {
        return 0;
    }
    for (i = 0, e = D_0071A030; i < 0x100; i++, e++) {
        if (e->unk2A == group && e->type == 0x33 && e->unk2F[0] == 0) {
            e->hp = hp;
            e->unk2F[0] = (u32)size;
            e->unk2F[1] = b;
            e->unk2F[2] = c;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkC2B == group && t->kind == 0x33 && t->unkBAC[0] == 0) {
            t->hp = hp;
            t->unkBAC[0] = (u32)size;
            t->unkBAC[1] = b;
            t->unkBAC[2] = c;
            FIELD(t->unk1D8, f32, 0xC) = size;
            t->act[0] = 1;
        }
    }
    return 0;
}
#endif

/* 0x161: it dies */
s32 func_006620E0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006620E0(u32 *args) {
    u8 group = U8(0);
    EnemySet *e;
    Thing *t;
    s32 i;

    if (group <= 0) {
        return 0;
    }
    for (i = 0, e = D_0071A030; i < 0x100; i++, e++) {
        if (e->unk2A == group && e->type == 0x33 && e->unk2F[0] != 0) {
            e->hp = 0;
            e->unk2F[0] = 0;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkC2B == group && t->kind == 0x33 && t->unkBAC[0] != 0) {
            t->hp = 0;
            t->unkBAC[0] = 0;
            t->act[0] = 0;
        }
    }
    return 0;
}
#endif

/* 0x162 */
s32 func_006621B0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006621B0(u32 *args) {
    u8 group = U8(0);
    s32 on = U8(1) & 1;
    EnemySet *e;
    Thing *t;
    s32 i;

    for (i = 0, e = D_0071A030; i < 0x100; i++, e++) {
        if (e->unk2A == group && e->type == 0x33 && e->unk2F[0] != 0) {
            if (on != 0) {
                e->unk2F[3] = 1;
            } else {
                e->unk2F[3] = 0;
            }
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkC2B == group && t->kind == 0x33 && t->unkBAC[0] != 0) {
            if (on != 0) {
                t->unkBAC[3] = 1;
            } else {
                t->unkBAC[3] = 0;
            }
        }
    }
    return 0;
}
#endif

/* 0x163: group args[0] of 0x35 */
s32 func_00662290(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00662290(u32 *args) {
    u8 group = U8(0);
    s32 c = args[1];
    s16 hp = S16(2);
    s32 b = args[3];
    EnemySet *e;
    Thing *t;
    s32 i;

    if (group <= 0 || hp <= 0) {
        return 0;
    }
    for (i = 0, e = D_0071A030; i < 0x100; i++, e++) {
        if (e->unk2A == group && e->type == 0x35 && e->unk2F[0] == 0) {
            e->hp = hp;
            e->unk2F[0] = 1;
            e->unk2F[1] = b;
            e->unk2F[2] = c;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkC2B == group && t->kind == 0x35 && t->unkBAC[0] == 0) {
            t->hp = hp;
            t->unkBAC[0] = 1;
            t->unkBAC[1] = b;
            t->unkBAC[2] = c;
        }
    }
    return 0;
}
#endif

extern DrawObjFull *D_0023BDF4; /* the things */

/* 0x167: event flag (args[1] 0) or scene bit args[2] is set when one of the things of group args[3]
   (args[4] 0), or all of them (1), are in area args[0] */
s32 func_00662490(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_00662490(u32 *args) {
    s32 scene = args[1];
    u32 flag = args[2];
    s32 group = args[3];
    s32 all = args[4];
    s32 in = 0;
    Zone *z;
    DrawObjFull *t;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = area_zone(args[0]);
    if (z != NULL) {
        z->on = 1;
        for (t = D_0023BDF4; t != NULL; t = t->next) {
            if (t->active != 0 && FIELD(t, u8, 0xBA9) == group) {
                if (func_005AC010(z, t->unk38) == 1) {
                    in = 1;
                    if (all == 0) {
                        break;
                    }
                } else if (all == 1) {
                    return 0;
                }
            }
        }
    }
    if (in == 1) {
        if (scene == 0) {
            func_005403E0(flag, 1);
        } else {
            ((u32 *)&D_0048AC10)[flag >> 5] |= 1 << (flag & 0x1F);
        }
    }
    return 0;
}
#endif

/* 0x168: enemy (flag args[0], number args[1]) starts elsewhere */
s32 func_00662610(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_00662610(u32 *args) {
    EnemySet *e;
    s16 i;

    for (i = 0, e = D_0071A030; i < D_0048BF60.unkBE; i++, e++) {
        if (e->flag == U8(0) && e->unk2D == U8(1)) {
            e->pos[0] = args[2];
            e->pos[1] = args[3];
            e->pos[2] = args[4];
            e->rot[1] = U16(5);
            break;
        }
    }
    return 0;
}
#endif

extern u16 D_0048B9B0[2];       /* each group's enemy type */

/* 0x169: (scenario 0x1C) enemy args[0] of type 0x1B (once character args[0] - 16) comes to a room
   where one of us is, unless two are there */
s32 func_006626A0(u32 *args);
#ifdef NON_MATCHING   /* first draft */
s32 func_006626A0(u32 *args) {
    s8 count[0x24];
    EnemySet *e;
    DrawObjFull *o;
    u8 room = 0;
    u8 id;
    s32 i;

    if (D_00306590.unk1A != 0x1C) {
        return 0;
    }
    for (i = 0, o = D_00476DD0; i < D_0023BE14; i++, o++) {
        if (o->active != 0 && func_00634640(o, 0) == 0) {
            if (D_0048B9B0[0] == 0x1B) {
                if (D_0048AC10.areaA[o->unk1E2] != 0) {
                    room = o->unk1E2;
                    break;
                }
            } else if (D_0048B9B0[1] == 0x1B && D_0048AC10.areaB[o->unk1E2] != 0) {
                room = o->unk1E2;
                break;
            }
        }
    }
    if (room <= 0) {
        return 0;
    }
    id = U8(0);
    memset(count, 0, sizeof(count));
    for (i = 0, e = D_0071A030; i < D_0048BF60.unkBE; i++, e++) {
        if (e->type == 0x1B && BIT(D_0048AC10.flags, e->flag) && e->room < 0x24 && id != e->flag) {
            count[e->room]++;
        }
    }
    if (count[room] < 2) {
        for (i = 0, e = D_0071A030; i < D_0048BF60.unkBE; i++, e++) {
            if (e->flag == id && e->type == 0x1B) {
                e->room = room;
                e->unk2A = 5;
                break;
            }
        }
        for (i = 0, o = D_00476DD0; i < D_0023BE14; i++, o++) {
            if (o->active != 0 && func_00634640(o, 0) != 0 && o->unkB98 == id - 0x10) {
                o->unkBA0 |= GAME(0x1000, 0x400000);
                break;
            }
        }
    }
    return 0;
}
#endif

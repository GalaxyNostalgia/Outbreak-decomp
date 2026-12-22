#include "common.h"
#include "object.h"
#include "zone.h"

/* GAME.BIN: the room's zones looked up for the enemies. */

extern s16 D_0023BD88;          /* the room (0x80 none) */
extern Zone *D_0023BD90;        /* its zones */

s32 func_00340940(Zone *z, s32 *xz, s32 n);

/* Whether pos is in zone z: inside its four corners, no more than 200 under it nor above it. */
s32 func_005AC010(Zone *z, const f32 *pos);
#ifdef NON_MATCHING   /* branch layout */
s32 func_005AC010(Zone *z, const f32 *pos) {
    s32 xz[2];
    f32 y;

    xz[0] = (s32)pos[0];
    xz[1] = (s32)pos[2];
    if (func_00340940(z, xz, 4) == 0) {
        return 0;
    }
    y = z->top;
    if (y > pos[1]) {
        if (y <= 200.0f + pos[1]) {
            return 1;
        }
        return 0;
    }
    if (y < pos[1]) {
        if (z->bottom < pos[1]) {
            return 0;
        }
        return 1;
    }
    return 1;
}
#endif

/* The first zone of kind 0xC (1) number n: where in it the event flag it stands for is; NULL when
   pos isn't in it. */
s32 *func_00551B00(s32 n, f32 *pos) {
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if (z->kind == 0xC && z->u.id == 1 && z->unk44 == n) {
            if (func_005AC010(z, pos) == 1) {
                return &z->unk48;
            }
            break;
        }
    }
    return NULL;
}

void *func_00551820(u8 id);
void *func_00551950(u8 id);

/* Door id (0x10 up: the inner ones): whether it leads elsewhere, to which room, and the door there. */
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door) {
    Zone *z;

    if (id >= 0x10) {
        if ((z = func_00551950(id - 0x10)) == NULL) {
            return 0;
        }
    } else {
        if ((z = func_00551820(id)) == NULL) {
            return 0;
        }
    }
    switch (z->kind) {
    case 0:
        *on = 1;
        *room = z->unk44;
        *door = z->unk48;
        return 1;
    case 2:
        *on = 0;
        return 1;
    case 1:
        *on = 1;
        *room = z->unk44;
        *door = z->unk48 + 0x10;
        return 1;
    }
    return 0;
}

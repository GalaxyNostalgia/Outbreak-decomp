#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "shot.h"

/* The shots and thrown things in flight (gunfire.c makes them), each frame. */

f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
s8 func_00584800(u8 i);
void func_005A9960(void *o, s32 id, u8 kind);
void func_001B79B0(void *t, s32 se, s32 a);

/* Shot t goes back to the free ones; 0 if they are all there already. */
s32 func_00551F20(Shot *t) {
    extern Shot *D_00386850[0x40];
    extern s16 D_0023BDA4;          /* free */
    extern Shot *D_0023BDA8;        /* last */
    extern Shot *D_0023BDAC;        /* first */

    if (D_0023BDA4 == 0x40) {
        return 0;
    }
    t->active = 0;
    D_00386850[D_0023BDA4] = t;
    D_0023BDA4++;
    if (D_0023BDAC == t) {
        if (t->next == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BDAC = t->next;
        }
        return 1;
    }
    if (D_0023BDA8 == t) {
        if (t->prev == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BDA8 = t->prev;
        }
        return 1;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    return 1;
}

/* Shot t ends. */
void func_00552BA0(Shot *t) {
    t->active = 0;
    t->visible = 0;
    func_00551F20(t);
}

/* Kinds 0, 3, 4, 5: only shown. */
void func_00552BB0(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        break;
    case 1:
        break;
    }
}

/* Kind 1, a bullet: its second frame ends it when it hit something (0x117-0x11A: who and what),
   else its attack goes on (+ 0x100). */
void func_00552BF0(Shot *t) {
    s8 w = func_00584800(t->item);

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        break;
    case 1:
        t->act[0]++;
        if (t->unk116 != 0) {
            if ((t->unk117[0] != 0xFF && t->unk117[1] != 0xFF) ||
                (t->unk117[2] != 0xFF && t->unk117[3] != 0xFF)) {
                t->unk116 = 0;
                t->unk115 |= 1;
                t->unk12 = 1;
                break;
            }
        }
        func_005A9960(t, D_006E5940[w].unk6[0] + 0x100, 0);
        break;
    }
}

/* Kind 2, a blow with the thing in hand: goes with it until it hits or its owner stops. */
void func_00552CF0(Shot *t) {
    DrawObjFull *o = t->owner;
    ItemObj *it;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 0;
    case 1:
        if (t->unk13F != 0 || (it = D_003967D0[t->item].obj) == NULL || (o->unkF4[0x115 - 0xF4] & 1)) {
            t->act[0]++;
            t->unk115 |= 1;
            t->unk12 = 1;
            o->unkF4[0x115 - 0xF4] &= 0xFE;
            break;
        }
        *(Vec3 *)t->pos = *(Vec3 *)it->pos;
        t->mtx = *(Mat44 *)((ItemObj *)D_003967D0[t->item].obj)->mat;
        break;
    }
}

/* Kind 0xA: until it hits. */
void func_00553E80(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
    case 1:
        if (t->unk13F != 0) {
            t->act[0]++;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Kind 0xB: rises and falls for 3 seconds, or until it hits. */
void func_00553EF0(Shot *t) {
    extern f32 D_00239D50;
    extern f32 D_00239D58;
    extern u8 D_0023BF7C;           /* frames a step */

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->vel[1] = D_00239D50;
        t->acc[1] = D_00239D58;
        t->unkC = 60 / D_0023BF7C * 3;
    case 1:
        t->pos[1] += t->vel[1];
        t->vel[1] += t->acc[1];
        if (t->unk13F != 0 || --t->unkC <= 0) {
            t->act[0]++;
            t->unk115 |= 1;
            func_00552BA0(t);
        }
        break;
    }
}

/* Kind 0xE: from its owner, 10 frames. */
void func_00553300(Shot *t) {
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->unkC = 10;
        *(Vec3 *)t->unk44 = *(Vec3 *)((DrawObjFull *)t->owner)->unk38;
        break;
    case 1:
        if (--t->unkC <= 0) {
            func_00552BA0(t);
        }
        break;
    }
}

void func_00552DF0(Shot *t);
void func_00552FA0(Shot *t);
void func_005531F0(Shot *t);
void func_00553390(Shot *t);
void func_005534E0(Shot *t);
void func_00553990(Shot *t);
void func_005539F0(Shot *t);
void func_00553FD0(Shot *t);
void func_00554280(Shot *t);
void func_00554440(Shot *t);
void func_005544E0(Shot *t);

/* A shot each frame: ends when its time (0x12) is up, else by its kind. */
void func_00552940(Shot *t) {
    if (--t->unk12 == 0) {
        func_00552BA0(t);
        return;
    }
    switch (t->kind) {
    case 0:
        func_00552BB0(t);
        break;
    case 1:
        func_00552BF0(t);
        break;
    case 2:
        func_00552CF0(t);
        break;
    case 3:
        func_00552BB0(t);
        break;
    case 4:
        func_00552BB0(t);
        break;
    case 5:
        func_00552BB0(t);
        break;
    case 6:
        func_00552DF0(t);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        func_005539F0(t);
        break;
    case 0xA:
        func_00553E80(t);
        break;
    case 0xB:
        func_00553EF0(t);
        break;
    case 0xC:
        func_00552FA0(t);
        break;
    case 0xD:
        func_005531F0(t);
        break;
    case 0xE:
        func_00553300(t);
        break;
    case 0xF:
        func_00553FD0(t);
        break;
    case 0x10:
        func_00553390(t);
        break;
    case 0x11:
        func_005534E0(t);
        break;
    case 0x12:
        func_00554280(t);
        break;
    case 0x13:
        func_00553990(t);
        break;
    case 0x14:
        func_00554440(t);
        break;
    case 0x64:
        func_005544E0(t);
        break;
    }
}

#include "common.h"
#include "options.h"
#include "object.h"
#include "item.h"

/* GAME.BIN: what someone has in the left hand while reloading (a magazine, a round): started by motion 0x192
   (charmot.c func_00565A50). */

typedef struct {
    s8 active;
    u8 unk1[3];
    u8 how;             /* 0x04: 0 a magazine, 1 a round, turned over */
    u8 unk5[3];
    u8 step;            /* 0x08: 0xFF ends */
    u8 unk9[3];
    s16 time;           /* 0x0C */
    s16 wait;           /* 0x0E */
    s16 id;             /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *who;   /* 0x28 */
    ItemObj *obj;       /* 0x2C */
} HandTask;

extern ItemSlot D_003967D0[];
extern Vec3 D_006D7918;         /* where in the hand */
extern f32 D_00239CA0;          /* pi */

void func_0018F7C0(f32 *m);
void func_0018FAB0(f32 *out, const f32 *m);
void func_001903E0(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191750(f32 *v);
void func_005436F0(void *t);
ItemObj *func_00560E80(s32 id, s32 a);
s32 func_005609F0(ItemObj *o);
s32 func_00583C90(ItemSlot *s, s32 kind, s16 *made);
s8 func_00583D60(s16 id);
void func_005A8260(HandTask *t);
void func_005A83D0(DrawObjFull *o, HandTask *t, s32 bone);

/* Each frame, as long as its owner reloads. */
void func_005A81A0(HandTask *t) {
    DrawObjFull *o = t->who;

    if (--t->time < 0) {
        t->step = 0xFF;
    }
    if (o->act[0] != 1 || (o->act[1] != 0x3E && o->act[1] != 0x3F && o->act[1] != 0x38 && o->act[1] != 0x40)) {
        t->step = 0xFF;
    } else {
        func_005A8260(t);
    }
    if (t->step == 0xFF) {
        if (t->obj != NULL) {
            func_005609F0(t->obj);
        }
        func_005436F0(t);
    }
}

void func_005A8260(HandTask *t) {
    DrawObjFull *o = t->who;
    s16 made;
    s16 id;
    s32 flags;

    switch (t->step) {
    case 0:
        t->step++;
        id = func_00583C90(&D_003967D0[o->unkC7C], 12, &made);
        if (id <= 0) {
            t->step = 0xFF;
            return;
        }
        t->id = id;
        flags = D_00716980[func_00583D60(id)].flags;
        if (flags & 0x400) {
            t->wait = D_00306590.unkC != 0 ? 3 : 6;
            t->how = 0;
        } else if (flags & 0x800) {
            t->wait = D_00306590.unkC != 0 ? 13 : 26;
            t->how = 1;
        } else {
            t->step = 0xFF;
            return;
        }
        /* fall through */
    case 1:
        if (--t->wait >= 0) {
            return;
        }
        t->step++;
        t->obj = func_00560E80((u16)t->id, 0);
        /* fall through */
    case 2:
        func_005A83D0(o, t, 15);
        break;
    }
}

/* Puts it in the hand. */
#ifdef NON_MATCHING   /* stack slots */
void func_005A83D0(DrawObjFull *o, HandTask *t, s32 bone) {
    Vec3 at = D_006D7918;
    f32 rot[3] = { 0.0f, 0.0f, 0.0f };
    f32 v[3];
    f32 m[16];
    ItemObj *obj = t->obj;
    f32 *hand;

    if (obj == NULL) {
        return;
    }
    hand = FIELD(o->model, f32 *, 0x820 + bone * 4);
    *(Mat44 *)obj->mat = *(Mat44 *)hand;
    func_0018FAB0(obj->pos, hand);
    func_00191750(&obj->mat[0]);
    func_00191750(&obj->mat[4]);
    func_00191750(&obj->mat[8]);
    at.x *= o->unkB4[0];
    at.y *= o->unkB4[1];
    at.z *= o->unkB4[2];
    if (bone == 15) {
        at.x *= -1.0f;
    }
    if (t->how != 0) {
        rot[1] = D_00239CA0;
    }
    func_001913A0(v, &at.x, obj->mat);
    obj->pos[0] += v[0];
    obj->pos[1] += v[1];
    obj->pos[2] += v[2];
    func_0018F7C0(m);
    func_001903E0(rot[0], rot[1], rot[2], m);
    func_00190D50(obj->mat, m, obj->mat);
}
#endif

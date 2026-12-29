#include "actor.h"

/* Per-enemy-type update wrappers: refresh the previous position while in one
   particular state, run the shared step, then the type's own update. */

extern void func_00577E00(void *a, void *b, s32 c);
extern void func_005F10B0(Actor *a);
extern void func_00629B30(Actor *a);
extern void func_00698350(Actor *a);

void func_005F37D0(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00(a->unkD18, a->unkD00, a->unkBA3);
    func_005F10B0(a);
}

void func_0062C1D0(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00(a->unkD18, a->unkD00, a->unkBA3);
    func_00629B30(a);
}

void func_006994D0(Actor *a) {
    if (a->state == 1 && a->substate == 7) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00(a->unkD18, a->unkD00, a->unkBA3);
    func_00698350(a);
}

void func_0018F7C0(Mat44 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00191C20(const f32 *q, f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);

/* Its matrix, and a step as its motion makes it (move, in its own directions) and as it is pushed. */
void func_00629B30(Actor *a);
#ifdef NON_MATCHING   /* first draft */
void func_00629B30(Actor *a) {
    u8 *o = (u8 *)a;
    f32 *m = (f32 *)(o + 0x50);
    s16 *rot = (s16 *)(o + 0x90);
    f32 *move = (f32 *)(o + 0xD8);
    f32 *push = (f32 *)(o + 0xE4);
    f32 turn[16];
    f32 d[4];

    func_0018F7C0((Mat44 *)m);
    func_00340310(rot[0], rot[1], rot[2], m);
    if (a->unkBA3 != 0) {
        func_00191C20((f32 *)a->unkD18, turn);
        func_00190DB0(m, turn);
    }
    func_001913A0(d, move, m);
    a->pos.x += d[0] + push[0];
    a->pos.y += d[1] + push[1];
    a->pos.z += d[2] + push[2];
    move[0] = move[1] = move[2] = 0.0f;
    push[0] = push[1] = push[2] = 0.0f;
    m[12] = a->pos.x;
    m[13] = a->pos.y;
    m[14] = a->pos.z;
}
#endif

/* (Thanatos) */
void func_0064B0F0(Actor *a);

void func_0064B1F0(Actor *a) {
    if (a->state == 1 && a->substate == 15) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00(a->unkD18, a->unkD00, a->unkBA3);
    func_0064B0F0(a);
}

#ifdef NON_MATCHING   /* first draft */
void func_0064B0F0(Actor *a) {
    u8 *o = (u8 *)a;
    f32 *m = (f32 *)(o + 0x50);
    s16 *rot = (s16 *)(o + 0x90);
    f32 *move = (f32 *)(o + 0xD8);
    f32 *push = (f32 *)(o + 0xE4);
    f32 turn[16];
    f32 d[4];

    func_0018F7C0((Mat44 *)m);
    func_00340310(rot[0], rot[1], rot[2], m);
    if (a->unkBA3 != 0) {
        func_00191C20((f32 *)a->unkD18, turn);
        func_00190DB0(m, turn);
    }
    func_001913A0(d, move, m);
    a->pos.x += d[0] + push[0];
    a->pos.y += d[1] + push[1];
    a->pos.z += d[2] + push[2];
    move[0] = move[1] = move[2] = 0.0f;
    push[0] = push[1] = push[2] = 0.0f;
    m[12] = a->pos.x;
    m[13] = a->pos.y;
    m[14] = a->pos.z;
}
#endif

/* (Online) How another console's character moves here: which step he takes on his way to where his console says he is. */
#include "common.h"
#include "object.h"

f32 func_00191690(const f32 *v);                        /* its length */
f32 func_00191A70(f32 x);                               /* fabsf */
ret_s16 func_00346C50(const f32 *a, const f32 *b);      /* the heading from a to b */
ret_s16 func_00346EF0(s16 a, s16 b);                   /* 1: b lies to the one side of a, else to the other */
void func_0055C4E0(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_00635920(DrawObjFull *o);

#define STEP(n) { \
    if (o->act[0] == 1 && o->act[1] == (n)) { \
        return; \
    } \
    o->act[0] = 1; \
    o->act[1] = (n); \
    o->act[2] = 0; \
    o->act[3] = 0; \
    func_00635920(o); \
    return; \
}

/* Nothing to do any more: he stands. */
#define STAND { \
    if (o->act[0] == 1 && o->act[1] == 0) { \
        return; \
    } \
    o->unk54F = 0; \
    o->unk548 &= ~1; \
    o->act[0] = 1; \
    o->act[1] = 0; \
    o->act[2] = 1; \
    o->act[3] = 0; \
    func_00635920(o); \
    func_005A4490(o, 0x2050, 0.0f, 10.0f); \
    func_0055C4E0(o); \
    return; \
}

#define BEHIND(a) ((((a) - o->unk92 + 0x4000) & 0xFFFF) >= 0x8000)

/* By how far the push still takes him (0xD80 a frame, for 0xD90 frames): standing, turning on the spot, walking, running or backwards; for each
   way of standing (at a wall, crawling, aiming...) its own steps. */
void func_006321D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_006321D0(DrawObjFull *o) {
    f32 len = func_00191690(o->unkD80);
    s16 a = func_00346C50(o->unk38, o->unkD74);
    s32 lim;

    if (o->unk54F == 0x15 || o->act[0] != 1) {
        return;
    }
    switch (o->act[1]) {
    case 0xCD:
    case 0xD0:
    case 0xD1:
        if (o->unkD90 == 0 || len < 0.5f) {
            STEP(0xCD)
        }
        if ((s16)func_00346EF0(o->unk92, a) == 1) {
            STEP(0xD1)
        }
        STEP(0xD0)
    case 0x81:
    case 0x82:
    case 0x83:
        if (o->unkD90 == 0 || len < 0.5f) {
            STEP(0x81)
        }
        if ((s16)func_00346EF0(o->unk92, a) == 1) {
            STEP(0x83)
        }
        STEP(0x82)
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7C:
        if (o->unkD90 == 0) {
            STEP(0x74)
        }
        if (len < 0.5f) {
            if (func_00191A70(o->unkD8E) < 128.0f) {
                STEP(0x74)
            }
            if (o->unkD8E >= 0) {
                STEP(0x76)
            }
            STEP(0x75)
        }
        a = func_00346C50(o->unk38, o->unkD74);
        if (BEHIND(a) && !BEHIND(o->unkD8C)) {
            STEP(0x7A)
        }
        STEP(0x77)
    }
    if (o->unk54F == 0x16) {
        if (o->unkD90 == 0) {
            STEP(0x98)
        }
        a = func_00346C50(o->unk38, o->unkD74);
        if (((a - o->unk92 + 0x4000) & 0xFFFF) < 0x8001) {
            STEP(0x9B)
        }
        STEP(0x9E)
    }
    if (o->act[1] >= 0x4A && o->act[1] <= 0x55) {
        if (o->unkD90 == 0) {
            STEP(0x4A)
        }
        if (len < 0.5f) {
            if (func_00191A70(o->unkD8E) < 128.0f) {
                STEP(0x4A)
            }
            if (o->unkD8E >= 0) {
                STEP(0x4C)
            }
            STEP(0x4B)
        }
        if (len < 1.2f) {
            a = func_00346C50(o->unk38, o->unkD74);
            if (BEHIND(a) && !BEHIND(o->unkD8C)) {
                STEP(0x53)
            }
            STEP(0x4D)
        }
        STEP(0x50)
    }
    if (o->unkD90 == 0) {
        STAND
    }
    if (len < 0.5f) {
        lim = o->unkBA0 & GAME(0x80, 0x20) ? 0x40 : 0x100;
        if (func_00191A70(o->unkD8E) < lim) {
            STAND
        }
        if (o->unkD8E >= 0) {
            STEP(2)
        }
        STEP(1)
    }
    if (len < 3.5f) {
        a = func_00346C50(o->unk38, o->unkD74);
        if (BEHIND(a) && !BEHIND(o->unkD8C) && !(o->unkBA0 & GAME(0x80, 0x20))) {
            STEP(9)
        }
        STEP(3)
    }
    STEP(6)
}
#endif

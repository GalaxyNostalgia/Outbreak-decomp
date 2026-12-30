#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"

/* GAME.BIN: the sewer's rat (kind 4; its work: small.c func_00691A70): it looks about for a while, runs about for a
   while, and turns off when it meets a wall. Nobody is bitten by it. */

u16 func_001ADEF0(s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_0055C4E0(Thing *t);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055BC70(Thing *t, f32 from, s32 motion, f32 blend);
void func_00578150(Thing *t, s32 motion, f32 from, f32 blend);

extern u8 D_0023BF7C;           /* frames per game frame */
extern Vec4f *D_0023B028;       /* its sphere */
extern void (*D_0023B020[2])(Thing *t);
extern f32 D_006F4DC0[][3];     /* how fast it runs, by unkBA1 */

#define RND(n) ((func_001ADEF0(1) & 0xFFFF) % (n))
#define TOUCH(t) FIELD(t, u8, 0x16C)    /* the wall it met */

void func_00691FB0(Thing *t, s32 motion);

/* Action 0: set up. */
#ifndef VERSION_F2
void func_00691B20(Thing *t) {
    t->act[0]++;
    t->visible = 1;
    t->shadow = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC70 = *D_0023B028;
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_00578150(t, 100, 0.0f, 0.0f);
    func_0055C4E0(t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00691B20(Thing *t) {
    t->act[0] += 1;
    t->visible = 1;
    t->shadow = 0;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC70.v[0] = D_0023B028->v[0];
    t->unkC70.v[1] = D_0023B028->v[1];
    t->unkC70.v[2] = D_0023B028->v[2];
    t->unkC70.v[3] = D_0023B028->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    func_0055BC70(t, 0.0f, 0x64, 0.0f);
    func_0055C4E0(t);
}
#endif

/* Action 1. */
void func_00691C20(Thing *t) {
    D_0023B020[t->act[1]](t);
}

/* (1, 0): looks about, in one of two ways, for 2 to 5 seconds. */
void func_00691C40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->unkC = (RND(180) + 120) / D_0023BF7C;
        /* fall through */
    case 1:
        t->act[2] = 2;
        t->unkE = (RND(60) + 60) / D_0023BF7C;
        func_00691FB0(t, (func_001ADEF0(1) & 0xFFFF & 1) + 100);
        func_0055C4E0(t);
        break;
    case 2:
        if (--t->unkC < 0) {
            t->act[1] = 1;
            t->act[2] = 0;
        }
        if (--t->unkE < 0) {
            t->act[2] = 1;
        }
        func_0055C030(t, 1.0f);
        break;
    }
}

/* (1, 1): runs for 2 to 5 seconds, a little to one side and then to the other; round where a wall is. */
void func_00691D90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkC = (RND(180) + 120) / D_0023BF7C;
        t->unkE = (RND(30) + 30) / D_0023BF7C;
        t->unk10 = 0;
        func_00691FB0(t, 102);
        func_0055C4E0(t);
        t->unk9A = 0;
        if (TOUCH(t) != 0) {
            t->unkE = 0;
        }
        break;
    case 1:
        if (--t->unkC < 0) {
            t->act[1] = 0;
            t->act[2] = 0;
        }
        if (t->unk10 == 0 && TOUCH(t) != 0) {
            t->unkE = 0;
        }
        if (--t->unkE < 0) {
            if (TOUCH(t) != 0) {
                t->unk9A = func_001ADEF0(1) ? 0x800 : -0x800;
                t->unkE = 30 / D_0023BF7C;
                t->unk10 = 1;
            } else {
                t->unk9A = ((func_001ADEF0(1) & 0xFFFF & 0x1FF) - 0xFF) * 4;
                t->unkE = (RND(60) + 60) / D_0023BF7C;
                t->unk10 = 0;
            }
        }
        t->rot[1] += t->unk9A;
        func_0055C030(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* Its motion: goes on with it, or changes over to it. */
void func_00691FB0(Thing *t, s32 motion) {
    u16 now = FIELD(t, u16, 0x1F2);

    if (motion != now) {
        t->unk520 = now;
        func_0055BC70(t, 0.0f, motion, 10.0f);
    } else {
        func_0055C030(t, 1.0f);
    }
}

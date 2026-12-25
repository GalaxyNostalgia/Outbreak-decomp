#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0x15 (D_006D7110): the cocoon in the nest of scenario 0x23 (room 0x14). It holds the player
   that the moth brought (his actions 0xD7 and 0xD8), and tears when he gets out (0xD9) or somebody opens it
   (event flag 0x1B); then what is left of it fades. */

typedef void (*CocoonFn)(DrawObjFull *o);
typedef struct {
    CocoonFn fn[5];
} CocoonSteps;

extern CocoonSteps D_006D57B0;
extern s16 D_0023A7E8;          /* the frame from which it fades */
extern s16 D_0023A7EC;          /* and the one it is gone by */
extern u8 D_0071A050[][0x60];   /* (in its set) 1: over */
extern u32 D_0048AD90[];        /* the event flags */
extern u32 D_0048AC18[];        /* the scene's bits, from 0x40 on */
extern DrawObjFull D_00476DD0[8];

ret_s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_0055C4E0(DrawObjFull *o);
void func_00578150(DrawObjFull *o, s16 motion, f32 blend, f32 start);
void func_005403E0(s32 flag, u8 on);
void func_001B6FD0(f32 *pos, s32 id);

#define OPENED          (D_0048AD90[0] & 0x08000000)
#define SET(o)          D_0071A050[(o)->unkB98][0]

void func_00557390(DrawObjFull *o, s32 motion);
void func_005573B0(DrawObjFull *o);
void func_00557060(DrawObjFull *o);
void func_005570A0(DrawObjFull *o);
void func_005571D0(DrawObjFull *o);
void func_00557230(DrawObjFull *o);

void func_00556E40(DrawObjFull *o) {
    CocoonSteps t = D_006D57B0;

    t.fn[o->act[0]](o);
}

/* 0: made; gone when it was opened before. */
void func_00556E90(DrawObjFull *o) {
    o->act[0] = 1;
    o->visible = 1;
    o->unk54A = 0x13;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, s32, 0xC94) |= 0x1301;
    FIELD(o, s32, 0x1D8) = 0;
    o->unkC = 30;
    o->unkE = D_0023A7E8;
    o->unk12 = 9000;
    if (D_0048AD90[0] & 0x10000000) {
        SET(o) = 1;
    }
    if (SET(o) == 1) {
        o->visible = 0;
        o->act[0] = 4;
    }
}

/* 1: waits for somebody to be put in it. */
void func_00556F50(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048AC18[0] & 0x04000000) {
        o->visible = 0;
    } else {
        o->visible = 1;
    }
    for (p = D_00476DD0; p < &D_00476DD0[4]; p++) {
        if (p->act[0] == 1 && (p->act[1] == 0xD7 || p->act[1] == 0xD8)) {
            o->visible = 1;
            FIELD(o, DrawObjFull *, 0x24) = p;
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            func_00557390(o, 0);
            func_0055C4E0(o);
            func_00557060(o);
            return;
        }
    }
    if (OPENED) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->unkE = 0x88;
        o->unk10 = 0x41;
        func_00557390(o, 2);
    }
}

/* 2: with somebody in it (0), or opened by somebody else (1). */
void func_00557060(DrawObjFull *o) {
    if (o->act[1] == 0) {
        func_005570A0(o);
    } else {
        func_005571D0(o);
    }
}

void func_005570A0(DrawObjFull *o) {
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0x24);

    if (o->act[2] == 0) {
        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xD8:
                func_0055C030(o, 1.0f);
                /* fallthrough */
            case 0xD7:
                if (OPENED) {
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->unkE = 0x88;
                    o->unk10 = 0x41;
                    func_00557390(o, 2);
                }
                break;
            case 0xD9:
                func_00557390(o, 1);
                func_005573B0(o);
                func_005403E0(0x1C, 1);
                func_001B6FD0(o->unk38, 0x67);
                SET(o) = 1;
                o->act[2] = 1;
                break;
            default:
                o->act[0] = 3;
                break;
            }
        } else {
            o->act[0] = 3;
        }
    } else {
        func_00557230(o);
    }
}

void func_005571D0(DrawObjFull *o) {
    func_00557230(o);
    if (o->act[2] == 0) {
        if (--o->unk10 < 0) {
            func_005573B0(o);
            o->act[2] = 1;
        }
    }
}

/* How much it fades a frame. */
#define FADE    (0xFF / ((D_0023A7EC - D_0023A7E8) / 2))

/* Its motion, fading from frame unkE on. */
void func_00557230(DrawObjFull *o) {
    s32 n;

    if ((s8)func_0055C030(o, 1.0f) > 0) {
        o->act[0] = 3;
    }
    if (!(o->unk1E4 <= (f32)o->unkE)) {
        n = FADE;
        if (o->color[3] < n) {
            o->visible = 0;
        } else {
            o->color[3] -= (u8)n;
            o->color[0] = o->color[1] = o->color[2] = o->color[3];
        }
    }
}

/* 3: fades away. */
void func_00557300(DrawObjFull *o) {
    s32 n = FADE;

    if (o->color[3] < n) {
        o->visible = 0;
        o->act[0] = 4;
    } else {
        o->color[3] -= (u8)n;
        o->color[0] = o->color[1] = o->color[2] = o->color[3];
    }
}

/* 4: gone. */
void func_00557380(DrawObjFull *o) {
    o->visible = 0;
}

void func_00557390(DrawObjFull *o, s32 motion) {
    func_00578150(o, (s16)motion, 0.0f, 0.0f);
}

/* Its parts 3 to 5 alone are left. */
void func_005573B0(DrawObjFull *o) {
    s32 i;

    for (i = 0; i < 7; i++) {
        o->unkF4[i] = ((1 << i) & 0x38) != 0;
    }
}

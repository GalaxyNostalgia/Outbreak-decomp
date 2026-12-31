#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "thing.h"
#include "motion.h"
#include "model.h"
#include "item.h"
#include "vu0.h"
#include "vecinl.h"
#include "actions.h"
#ifdef PLATFORM_PC
#include "pcport.h"
static s32 door_steps(DrawObjFull *o, s32 arriving) {
    s32 func_001AF540(DrawObjFull *o);
    return pc_door_steps(func_001AF540(o) == 1, o->ctrl.cur & 0x10, o->ctrl.pressed & 0x20, arriving);
}
/* The time until the next room is over, or our player is in a hurry. */
#define DOOR_TIME(o) (door_steps(o, 0) == 1 && (f32)(o)->unkC++ < D_006E78F0[(o)->unkAB9].unkC)
/* An action of ours that takes several steps in one while we are in a hurry; the original's follows as `step`. */
#define IN_STEPS(name, step, arriving) \
    static void step(DrawObjFull *o); \
    void name(DrawObjFull *o) { \
        s32 n = (arriving) || o->unkABA != 0 ? door_steps(o, arriving) : 1; \
        s32 act = o->act[1], i; \
        f32 way[3] = {0, 0, 0};     /* a step's movement is done after the action, once: all of theirs */ \
        do { \
            step(o); \
            for (i = 0; i < 3; i++) { \
                way[i] += o->unk4E4[i]; \
            } \
        } while (--n > 0 && o->act[0] == 1 && o->act[1] == act); \
        for (i = 0; i < 3; i++) { \
            o->unk4E4[i] = way[i]; \
        } \
    } \
    static void step(DrawObjFull *o)
#else
#define DOOR_TIME(o) ((f32)(o)->unkC++ < D_006E78F0[(o)->unkAB9].unkC)
#endif

/* GAME.BIN: what each of a character's actions (act[1]) does every frame, part 1: going through
   doors, ladders, climbing, crawling, stepping, falling and getting up. act[2] is its step. */

extern MotRef D_006DC1B8[];
extern f32 D_00239D30;
extern u8 D_0048CD00[];
extern u8 D_0048D990[];
extern u8 D_004B9AF0[];
extern f32 D_006E76F0[][4][6];
extern s16 D_006E77E0[];
void func_00191590(f32 *v, f32 angle);
f32 func_00191A70(f32 x);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, void *b);
void func_001AF240(s32 player);
s32 func_001AF340(s32 player);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind F2_ARG(s32 bone));
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_0034B7D0(s32 kind, s32 a, s32 b);
void func_00540260(void *t, u8 a);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void *func_00543800(void *owner, void *fn);
s32 func_00550F10(s32 up, DrawObjFull *o);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
void func_005B93D0(DrawObjFull *o, s32 b);
s32 func_005C3C70(DrawObjFull *o, s32 busy);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
ret_s16 func_0062DBC0(DrawObjFull *o);
s32 func_0062E0F0(DrawObjFull *obj);
void func_00633D00(DrawObjFull *o, u8 a, s32 n);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00634A10(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_0063A5F0(DrawObjFull *o);
void func_0063ACD0(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0067D060(u8 item F2_ARG(s32 who));
void func_0067D0C0(u8 item F2_ARG(s32 who));
f32 func_0067DAF0(u8 i);
/* A door's action (0x10 bytes each, by the message it gave: o->unkAB9). */
typedef struct {
    s16 motion;         /* 0x0 */
    s16 unk2;
    f32 at[2];          /* 0x4: the frame the door gives way, by unkB99 */
    f32 unkC;           /* 0xC: frames until the next room */
} DoorAct;

/* A motion of a sequence (motion 0xFFFF ends it). */
typedef struct {
    s16 motion;
    s16 unk2;
    f32 start;
    f32 blend;
} MotStep;

/* The motion's frame now. */
#define MOTION_AT(o) (((f32 *)(o)->unk204)[0])

extern DoorAct D_006E78F0[];
extern MotStep D_006DF0A0[];
extern MotStep D_006DF0C0[];
extern u16 D_006E77B0[][4];     /* getting out of the hurt motions: by unkB9C and the condition */
extern u8 D_0071A030[][0x60];   /* the room's enemies: [1] which of D_003FFCA0 */
extern MotRef D_006DC220[];
extern u16 D_0023A7F8;          /* how long it waits */
extern f32 D_0023BE50;
extern f32 D_0023BE54;
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_005402F0(DrawObjFull *o, u8 model, u8 how);
void func_005408C0(DrawObjFull *o);
void func_00558440(DrawObjFull *o);
u8 func_00558260(DrawObjFull *o, s16 turn);
void func_005579C0(DrawObjFull *o, u8 next);
void func_0055BBD0(DrawObjFull *o, f32 a, void *set, s32 m, f32 b);
void func_00571C80(DrawObjFull *o);
void func_00572290(DrawObjFull *o);
void func_00585300(u8 item, s8 how);
void func_00589A60(DrawObjFull *o);
void func_00589A70(DrawObjFull *o);
void func_00633CB0(DrawObjFull *o, u8 a, s32 n);
void func_005A8830();
void func_005A89C0();
void func_005B93A0(DrawObjFull *o);
void func_0067E850(DrawObjFull *o, u8 n);
f32 func_0064A3C0(DrawObjFull *o);
f32 func_0064A3F0(DrawObjFull *o);
void func_005A17B0(DrawObjFull *o, s32 m, f32 blend);
void func_005A1AD0(DrawObjFull *o, f32 speed);

/* Actions 0xC, 0xD, 0xE. */
void func_0063AFD0(DrawObjFull *o) {
}

/* Action 0xF: on a ladder, a step up; at the top it holds on (0x34) or gives the last step again. */
void func_0063AFE0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_0063AFE0(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x205D, 0.0f, 6.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(0, o) & 0xFF) {
        default:
            GO_ON(o, 0x34);
            break;
        case 0:
            GO_ON(o, 0x34);
            break;
        case 1:
            func_0055C030(o, o->unkBA8);
            o->act[2] = 2;
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0063AFE0(DrawObjFull *o) {
    f32 var_f13;

    s32 temp_v1;

    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->unk520 == 0x205C) {
            var_f13 = 0.0f;
        } else {
            var_f13 = 6.0f;
        }
        func_005A4490(o, 0x205D, 0.0f, var_f13);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        temp_v1 = func_00550F10(0, o) & 0xFF;
        switch (temp_v1) {
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 1:
            func_0055C030((DrawObjFull *)o, o->unkBA8);
            o->act[2] = 2;
            break;
        }
        break;
    }
}
#endif
#endif

/* Action 0x10: on a ladder, a step down, the same way. */
void func_0063B150(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_0063B150(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x205E, 0.0f, 6.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(1, o) & 0xFF) {
        default:
            GO_ON(o, 0x34);
            break;
        case 0:
            GO_ON(o, 0x34);
            break;
        case 1:
            func_0055C030(o, o->unkBA8);
            o->act[2] = 2;
            break;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0063B150(DrawObjFull *o) {
    f32 var_f13;

    s32 temp_v1;

    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->unk520 == 0x205C) {
            var_f13 = 0.0f;
        } else {
            var_f13 = 6.0f;
        }
        func_005A4490(o, 0x205E, 0.0f, var_f13);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        temp_v1 = func_00550F10(1, o) & 0xFF;
        switch (temp_v1) {
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 1:
            func_0055C030((DrawObjFull *)o, o->unkBA8);
            o->act[2] = 2;
            break;
        }
        break;
    }
}
#endif
#endif

/* Action 0x18. */
void func_0063D0B0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        break;
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 2;
            o->unk54F = 0xA;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (func_00543460(o, 0, D_006E78F0[o->unkAB9].at[(u8)o->unkB99], o->unkBA8) != 0) {
            func_00540260(o, (u8)o->unkABB);
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= GAME(0xFFFEFFFF, 0xFDFFFFFF);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x5F: coming in with a motion of the door's own (D_006E78F0). */
void func_0063D300(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifdef PLATFORM_PC
IN_STEPS(func_0063D300, coming_in_5F, 1) {
#else
void func_0063D300(DrawObjFull *o) {
#endif
    Vec3 v;
    Vec3 d;
    Mat44 m;


    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_0062E0F0(o);
        o->unk54F = 0xA;
        o->unkD10[0] = 1;
        func_00635920(o);
        func_00633CB0(o, 0, FRAMES(30));
        o->unkBA8 = 1.0f;
        func_005A4490(o, D_006E78F0[o->unkAB9].motion, 0.0f, 0.0f);
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        o->unk92 = (s16)o->unkAC8;
        func_00191F90(0.0f, *(f32 *)o->unk1E8, o->unkC40, o->model->unk824);
        func_0018F7C0(m.m[0]);
        func_00340310(0, (s32)o->unk92, 0, &m);
        func_001913A0(&v.x, o->unkC40, m.m[0]);
        vec_add(o->unk38, (f32 *)&v);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        o->unkC40[0] *= -1.0f;
        o->unkC40[1] *= -1.0f;
        o->unkC40[2] *= -1.0f;
        d.x = o->unkC40[0] * (1.0f / o->unkB4[1]);
        d.y = o->unkC40[1] * (1.0f / o->unkB4[1]);
        d.z = o->unkC40[2] * (1.0f / o->unkB4[1]);
        FIELD(o->model->unk828, f32, 0x11C) += d.x;
        FIELD(o->model->unk828, f32, 0x120) += d.y;
        FIELD(o->model->unk828, f32, 0x124) += d.z;
        FIELD(o->model->unk828, f32, 0x70) += d.x;
        FIELD(o->model->unk828, f32, 0x74) += d.y;
        FIELD(o->model->unk828, f32, 0x78) += d.z;
        NO_STEP(o);
        break;
    case 1:
        if (func_00543460(o, 0, D_006E78F0[o->unkAB9].at[(u8)o->unkB99], o->unkBA8) != 0) {
            func_00540260(o, (u8)o->unkABB);
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        o->unkC40[0] += o->unk4E4[0];
        o->unkC40[1] += o->unk4E4[1];
        o->unkC40[2] += o->unk4E4[2];
        d.x = o->unkC40[0] * (1.0f / o->unkB4[1]);
        d.y = o->unkC40[1] * (1.0f / o->unkB4[1]);
        d.z = o->unkC40[2] * (1.0f / o->unkB4[1]);
        FIELD(o->model->unk828, f32, 0x11C) += d.x;
        FIELD(o->model->unk828, f32, 0x120) += d.y;
        FIELD(o->model->unk828, f32, 0x124) += d.z;
        FIELD(o->model->unk828, f32, 0x70) += d.x;
        FIELD(o->model->unk828, f32, 0x74) += d.y;
        FIELD(o->model->unk828, f32, 0x78) += d.z;
        NO_STEP(o);
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x19. */
void func_0063D790(DrawObjFull *o) {
}

/* Action 0x1A. */
void func_0063D7A0(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        if (o->act[2] >= 0x14) {
            o->act[2] = 0x14;
        } else {
            o->act[2] = 0;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xD;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            return;
        }
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->unk54F = 0xD;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4490(o, 0x204A, 0.0f, -10.0f);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0xF, 0, 0);
        }
        break;
    case 0xB:
        if (o->unk12 != 0) {
            n = FRAMES(20);
            o->unk12--;
            func_00634420(o->unk38, o->unkC40, o->unkC34, n - o->unk12, n);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, n - o->unk12, n);
            NO_STEP(o);
            if (o->unk12 == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                o->unk92 = o->unkC4C;
            }
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->unk92 += 0x4000;
        func_0064C620(o, 1);
    case 0x14:
        o->act[2]++;
        o->unk54F = 0xD;
        o->unkBA8 = 1.0f;
        func_00635920(o);
        func_005A4490(o, 0x2025, 0.0f, 0.0f);
        func_0055C4E0(o);
        break;
    case 0x15:
        func_0055C030(o, o->unkBA8);
        break;
    case 0x1E:
        o->act[2]++;
        o->unk54F = 9;
        break;
    case 0x1F:
        if (func_001AF510() == 1 && o->kind != D_0048BF60.unk1D) {
            break;
        }
        if (func_005C3C70(o, 0) != 0) {
            o->act[2]++;
            o->unk54F = 0xD;
            func_0064C620(o, 1);
        }
        break;
    case 0x20:
        o->act[2]++;
        func_005A4490(o, 0x2025, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 0x21:
        func_0055C030(o, o->unkBA8);
        break;
    }
}

/* Action 0x1B. */
void func_0063DC50(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xD;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkBA0 |= GAME(0x20000, 0x4000000);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4490(o, 0x204B, 0.0f, 10.0f);
        func_0055C4E0(o);
        o->unkC40[0] = o->unk4E4[0];
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
        o->unkC40[0] += o->unk4E4[0];
        if (!(func_00191A70(o->unkC40[0]) < 120.0f)) {
            o->act[2]++;
            func_0055C520(o);
            func_005A4490(o, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) == 1) {
            func_00589A70(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
        }
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x1C. */
void func_0063DE70(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xE;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x204C, 0.0f, 3.0f);
        break;
    case 1:
        if (func_0055C030(o, o->unkBA8) > 0) {
            TAKE_STOP(o);
        }
        if (!(o->unk1E4 < 5.0f) && o->unk1E4 < 42.0f) {
            o->unk54A |= 4;
        }
        break;
    }
}

/* Action 0x1D. */
#ifndef VERSION_F2
void func_0063DFB0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        if (o->act[3] != 2) {
            if (o->act[3] != 1) {
                func_005A4490(o, 0x203A, 0.0f, 3.0f);
                return;
            }
            func_005A4490(o, 0x203D, 0.0f, 3.0f);
            return;
        }
        func_005A4490(o, 0x2040, 0.0f, 3.0f);
        break;
    case 0xB:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->unkBA8 = 1.0f;
        switch (o->act[3]) {
        default:
            func_005A4490(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            func_005A4490(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            func_005A4490(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        func_0055C4E0(o);
        o->unk92 += -0x8000;
        break;
    case 0x14:
        func_0055C030(o, o->unkBA8);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0063DFB0(DrawObjFull *o) {
    f32 var_f13;
    f32 var_f13_2;

    f32 var_f13_3;

    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        if (o->act[3] != 2) {
            if (o->act[3] != 1) {
                if (o->unkB9B == 2) {
                    var_f13 = -16.0f;
                } else {
                    var_f13 = -8.0f;
                }
                func_005A4490(o, 0x203A, 0.0f, var_f13);
                return;
            }
            if (o->unkB9B == 2) {
                var_f13_2 = -16.0f;
            } else {
                var_f13_2 = -8.0f;
            }
            func_005A4490(o, 0x203D, 0.0f, var_f13_2);
            return;
        }
        if (o->unkB9B == 2) {
            var_f13_3 = -16.0f;
        } else {
            var_f13_3 = -8.0f;
        }
        func_005A4490(o, 0x2040, 0.0f, var_f13_3);
        break;
    case 0xB:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->unkBA8 = 1.0f;
        switch (o->act[3]) {
        default:
            func_005A4490(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            func_005A4490(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            func_005A4490(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        func_0055C4E0((DrawObjFull *)o);
        o->unk92 += -0x8000;
        break;
    case 0x14:
        func_0055C030((DrawObjFull *)o, o->unkBA8);
        break;
    }
}
#endif

/* Action 0x1E. */
void func_0063E220(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0063E220(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        if (o->act[3] != 2) {
            if (o->act[3] != 1) {
                func_005A4490(o, 0x203C, 0.0f, 3.0f);
                return;
            }
            func_005A4490(o, 0x203F, 0.0f, 3.0f);
            return;
        }
        func_005A4490(o, 0x2042, 0.0f, 3.0f);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        NO_STEP(o);
        func_0055C520(o);
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x39. */
void func_0063E3F0(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[3] = 0;
        o->unk38[0] = o->unkABC[0];
        o->unk38[2] = o->unkABC[2];
        o->unk92 = (s16)o->unkAC8;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        switch (o->act[3]) {
        default:
            func_005A4490(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            func_005A4490(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            func_005A4490(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
        break;
    }
}

/* Action 0x1F. */
void func_0063E540(DrawObjFull *o) {
}

/* Action 0x20. */
void func_0063E550(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x11;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x204D, 0.0f, 3.0f);
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) > 0) {
            TAKE_STOP(o);
        }
        break;
    }
}

/* Actions 0x21, 0x22: a sequence of motions (D_006DF0A0 / D_006DF0C0), one after the other; the
   others' turning in the meantime. */
void func_0063E690(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0063E690(DrawObjFull *o) {
    MotStep *m;

    o->unk54A |= 0xD;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->unk54F = 0x12;
            o->unkB8C = D_006DF0A0;
            break;
        case 0x22:
            o->unk54F = 0x13;
            o->unkB8C = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        m = o->unkB8C;
        func_005A4490(o, m->motion, m->start, m->blend);
        o->unkB8C = (MotStep *)o->unkB8C + 1;
        if (o->kind != D_0048BF60.unk1D) {
            o->unkC4E = 0;
            o->unkC = 0;
        }
        break;
    case 3:
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += o->unkC4E;
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (func_0055C030(o, o->unkBA8) > 0) {
            m = o->unkB8C;
            if ((m->motion & 0xFFFF) == 0xFFFF) {
                o->act[2]++;
                break;
            }
            func_005A4490(o, m->motion, m->start, m->blend);
            o->unkB8C = (MotStep *)o->unkB8C + 1;
        }
        break;
    case 5:
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x24: holding an item out to someone (0x25 when it is taken back): it glints and is
   named. */
void func_0063E8D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0063E8D0(DrawObjFull *o) {
    u8 hurt = o->unkB9B;
    void *t;

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x100;
    if ((o->unkBA4 & 0x400) && o->kind == D_0048BF60.unk1D) {
        func_0064E360(o, 1, o->unkC7F);
        func_005C4EE0(o, 0, o->unkC7F);
        o->unkC64 = 0;
        GO_ON(o, 0x25);
        func_0064C620(o, 1);
        return;
    }
    switch (func_00635970(o) & 0xFF) {
    case 1:
        o->act[2] = 0;
    default:
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
        case 1:
            o->act[2]++;
            o->unk54F = 0x15;
            o->unkD10[0] = 1;
            func_00635920(o);
        case 2:
            o->act[2]++;
            o->unkBA8 = 1.0f;
            o->unkB9B = 0;
            func_005A4490(o, 0x2051, 0.0f, 10.0f);
            o->unkB9B = hurt;
            func_005A4490(o, 0x2056, 0.0f, 10.0f);
            func_0055C4E0(o);
            break;
        case 3:
            func_0055C030(o, o->unkBA8);
            if (!(MOTION_AT(o) < 70.0f)) {
                o->act[2] = 0xA;
                t = func_00543800(o, func_005A89C0);
                if (t != NULL) {
                    FIELD(t, s8, 0x80) = 0;
                }
                func_00543800(o, func_005A8830);
                return;
            }
            break;
        case 0xA:
        case 0x14:
            if (o->kind == D_0048BF60.unk1D && o->unkC78 == 2) {
                o->unkC78 = 0;
                GO_ON(o, 0x25);
                func_0064C620(o, 1);
            }
            func_0055C030(o, o->unkBA8);
            break;
        }
        break;
    case 2:
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x25. */
void func_0063EBA0(DrawObjFull *o) {
    u8 hurt = o->unkB9B;

    o->unk54A |= 0xD;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x15;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2057, 0.0f, 4.0f);
        break;
    case 3:
        func_0055C030(o, o->unkBA8);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->unkB9B = 0;
            func_005A4490(o, 0x2051, 0.0f, 10.0f);
            o->unkB9B = hurt;
            func_0055C4E0(o);
            GO_ON_AT(o, 0, 1, 0);
        }
        break;
    }
}

/* Action 0x2A: through a door to the next room, forwards or backwards by which way it faced; the
   room changes when it is through, or at the door's time (DoorAct.unkC). */
void func_0063F060(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0063F060(DrawObjFull *o) {
    s16 h;

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (o->unkAB9 == 0x31) {
        o->unkBA4 |= 0x04000000;
    }
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->unk54F = 0x44;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        o->unkC = 0;
    case 1:
        o->act[2] = 0;
        o->unkC40[2] = o->unkACC;
        o->act[3] = (((s16)((o->unk92 - o->unkAC8) + 0x4000) & 0xFFFF) <= 0x8000) ? 2 : 4;
        break;
    case 2:
        if (o->type == 0 && o->unkABA != 0) {
            if (!DOOR_TIME(o)) {
                o->act[3]++;
                func_00637B90(o);
            }
        }
    case 3:
        h = (s16)o->unkAC8;
        func_00634580(&o->unk92, &o->unk92, &h, 1.0f, 8.0f);
        o->unk54F = 1;
        func_0063A5F0(o);
        o->unk54F = 0x44;
        o->unkC40[2] -= o->unk4E4[2];
        *(Vec3 *)o->unkE4 = *(Vec3 *)o->unk4E4;
        func_00191590(o->unkE4, (D_00239D30 * (o->unkAC8 & 0xFFFF)) / 65536.0f);
        NO_STEP(o);
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= ~GAME(0x10000, 0x2000000);
                TAKE_STOP(o);
                return;
            }
            o->act[3] = 6;
            func_00633D00(o, 0xFF, FRAMES(30));
            return;
        }
        break;
    case 4:
        if (o->type == 0) {
            if (o->unkABA != 0) {
                if (!DOOR_TIME(o)) {
                    o->act[3]++;
                    func_00637B90(o);
                }
            }
        }
    case 5:
        h = o->unkAC8 + 0x8000;
        func_00634580(&o->unk92, &o->unk92, &h, 1.0f, 8.0f);
        o->unk54F = 2;
        func_0063ACD0(o);
        o->unk54F = 0x44;
        o->unkC40[2] += o->unk4E4[2];
        *(Vec3 *)o->unkE4 = *(Vec3 *)o->unk4E4;
        o->unkE4[2] = o->unk4E4[2] * -1.0f;
        func_00191590(o->unkE4, (D_00239D30 * (o->unkAC8 & 0xFFFF)) / 65536.0f);
        NO_STEP(o);
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= ~GAME(0x10000, 0x2000000);
                TAKE_STOP(o);
                return;
            }
            o->act[3] = 6;
            func_00633D00(o, 0xFF, FRAMES(30));
        }
        break;
    case 6:
        NO_STEP(o);
        if (o->type == 1) {
            TAKE_STOP(o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}
#endif

/* Action 0x2B. */
#ifdef PLATFORM_PC
IN_STEPS(func_0063F5D0, leaving_2B, 0) {
#else
void func_0063F5D0(DrawObjFull *o) {
#endif
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2053, 0.0f, 0.0f);
        break;
    case 3:
        if ((func_00543460(o, 0, 500.0f, o->unkBA8)) && o->type == 0) {
            func_00637B90(o);
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
            func_00633D00(o, 0xFF, FRAMES(30));
        }
        break;
    case 4:
        if (o->type == 1) {
            TAKE_STOP(o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}

/* Actions 0x42, 0x65: stairs or steps to another room: walking there, then up or down them. */
#ifdef PLATFORM_PC
IN_STEPS(func_0063F820, leaving_42, 0) {
#else
void func_0063F820(DrawObjFull *o) {
#endif
    o->unk54A |= 0x1D;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        switch (o->act[1]) {
        case 0x42:
            o->unk54F = 0xA;
            break;
        case 0x65:
            o->unk54F = 7;
            break;
        }
        switch (o->act[1]) {
        case 0x42:
            func_0063C1B0(o, 0);
            break;
        case 0x65:
            func_0063C1B0(o, 2);
            break;
        }
        o->unk54F = 7;
        break;
    default:
        switch (o->act[1]) {
        case 0x42:
            if (func_0063C1B0(o, 0) != 0) {
                o->act[2] = 2;
                return;
            }
            break;
        case 0x65:
            if (func_0063C1B0(o, 2) != 0) {
                o->act[2] = 2;
                return;
            }
            break;
        }
        break;
    case 2:
        o->unk54F = 7;
        o->unkC40[0] = 0.0f;
        o->unkC40[1] = 0.0f;
        o->unkC40[2] = 0.0f;
        o->unkBA8 = 1.0f;
        switch (o->act[1]) {
        case 0x42:
            o->act[2]++;
            func_005A4490(o, 0x2020, 0.0f, 3.0f);
            break;
        case 0x65:
            o->act[2] = 5;
            o->unkC = 0;
            o->unkC40[2] = o->unkACC;
            break;
        }
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        o->unkC = 0;
        o->unkC40[2] = o->unkACC;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2021, 0.0f, 3.0f);
        func_0055C4E0(o);
        break;
    case 5:
        if (o->type == 0 && o->unkABA != 0) {
            if (!DOOR_TIME(o)) {
                o->act[2]++;
                func_00637B90(o);
            }
        }
    case 6:
        func_0055C030(o, o->unkBA8);
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= ~GAME(0x10000, 0x2000000);
                GO_ON(o, 0x7E);
                return;
            }
            o->act[2] = 7;
            func_00633D00(o, 0xFF, FRAMES(30));
        }
        break;
    case 7:
        if (o->type == 1) {
            TAKE_STOP(o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}

/* Actions 0x44, 0x5B: a ladder to another room: climbing until the screen has faded. */
void func_0063FC40(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0063FC40(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
    case 1:
        o->act[2]++;
        o->unkC = D_006E78F0[o->unkAB9].unkC;
        o->unkC = o->unkC / (s16)((D_00306590.unkC == 0) ? 1 : 2);
        func_0055C520(o);
        if (o->act[1] == 0x44) {
            if (o->unk520 != 0x205D) {
                func_005A4490(o, 0x205D, 0.0f, 6.0f);
            }
        } else if (o->unk520 != 0x205E) {
            func_005A4490(o, 0x205E, 0.0f, 6.0f);
        }
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
#ifdef PLATFORM_PC
        if (door_steps(o, 0) != 1 && o->unkC > 1) {
            o->unkC = 1;
        }
#endif
        if (o->unkC != 0) {
            o->unkC--;
            if (o->unkC == 0) {
                if (o->type == 0) {
                    func_00637B90(o);
                }
                o->act[2]++;
                func_00633D00(o, 0xFF, FRAMES(30));
            }
        }
        break;
    case 3:
        if (o->type == 1) {
            GO_ON(o, 0x34);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}
#endif

/* Actions 0x2C, 0x68: coming into a room through a door: the body starts unkACC away from where it
   stands and walks in while the screen fades up. */
void func_0063FED0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifdef PLATFORM_PC
IN_STEPS(func_0063FED0, coming_in_2C, 1) {
#else
void func_0063FED0(DrawObjFull *o) {
#endif
    Vec3 v;
    Vec3 was;


    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if ((o->unkCE8 & 0xFF000000) != 0xFF000000) {
        o->unk553 = 0;
    }
    if (o->unkAB9 == 0x31) {
        o->unkBA4 |= 0x04000000;
    }
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[2] = 0;
        func_0062E0F0(o);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unk520 = 0;
        o->unk92 = (s16)o->unkAC8;
        func_00633CB0(o, 0, FRAMES(30));
        o->unk553 = 0;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->unkACC;
        func_00191590(&v.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
        vec_add(o->unk38, (f32 *)&v);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        o->unkC40[2] = o->unkACC;
        if (o->act[1] != 0x68) {
            o->unk54F = 0x44;
            func_0063A5F0(o);
            o->act[3] = 2;
            o->unkC = 0;
        } else {
            o->unk54F = 0xA;
            func_00540260(o, (u8)o->unkABB);
            func_0055C520(o);
            func_005A4490(o, 0x2051, 0.0f, 0.0f);
            func_0055C4E0(o);
            o->act[3] = 1;
            o->unkC = FRAMES(60);
        }
        was = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        o->unk38[1] = was.y;
        func_00634A10(o);
        *(Vec3 *)o->unk38 = was;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            return;
        }
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        TAKE_STOP(o);
        break;
    case 1:
        if (o->unkC == 0) {
            o->act[3] = 2;
            o->act[2] = 0;
            o->unkBA4 |= 2;
            func_0055C520(o);
            o->unk54F = 1;
            func_0063A5F0(o);
            o->unk54F = 0x44;
        } else {
            o->unkC--;
            func_0055C030(o, 1.0f);
        }
        if (o->act[1] == 0x68) {
            o->unk54F = 0xA;
        }
        was = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unk38 = *(Vec3 *)(o->model->unk828 + 0x30);
        o->unk38[1] = was.y;
        func_00634A10(o);
        *(Vec3 *)o->unk38 = was;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            return;
        }
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        GO_ON(o, 0);
        func_0064C620(o, 1);
        TAKE_STOP(o);
        break;
    case 2:
        o->unk54F = 1;
        func_0063A5F0(o);
        o->unk54F = 0x44;
        if (o->act[1] == 0x68) {
            o->unk54F = 0xA;
        }
        was = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unk38 = *(Vec3 *)(o->model->unk828 + 0x30);
        o->unk38[1] = was.y;
        func_00634A10(o);
        *(Vec3 *)o->unk38 = was;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            return;
        }
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        GO_ON(o, 0);
        func_0064C620(o, 1);
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x2D. */
void func_00640580(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifdef PLATFORM_PC
IN_STEPS(func_00640580, coming_in_2D, 1) {
#else
void func_00640580(DrawObjFull *o) {
#endif
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_0062E0F0(o);
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
        func_00635920(o);
        func_00633CB0(o, 0, FRAMES(30));
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        func_0055C520(o);
        func_005A4490(o, 0x2054, 0.0f, 0.0f);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    case 3:
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        if ((s8)o->unk1E8[9] & 0x40) {
            TAKE_STOP(o);
            return;
        }
        TAKE_STOP_IN(o, 0.0f);
        break;
    }
}
#endif

/* Actions 0x43, 0x66: the same, on stairs. */
void func_006407B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifdef PLATFORM_PC
IN_STEPS(func_006407B0, coming_in_43, 1) {
#else
void func_006407B0(DrawObjFull *o) {
#endif
    Vec3 v;


    o->unk54A |= 0x1D;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        func_0062E0F0(o);
        o->unk54F = 7;
        o->unkD10[0] = 1;
        func_00635920(o);
        func_00633CB0(o, 0, FRAMES(30));
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2021, 0.0f, 3.0f);
        func_0055C4E0(o);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->unkACC;
        o->unkC40[2] = o->unkACC;
        func_00191590(&v.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
        vec_add(o->unk38, (f32 *)&v);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            return;
        }
        switch (o->act[1]) {
        case 0x43:
            o->act[2]++;
            break;
        case 0x66:
            GO_ON(o, 0x74);
            func_0064C620(o, 1);
            break;
        }
        NO_STEP(o);
        break;
    case 1:
        func_0055C030(o, o->unkBA8);
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            break;
        }
        switch (o->act[1]) {
        case 0x43:
            o->act[2]++;
            break;
        case 0x66:
            GO_ON(o, 0x74);
            func_0064C620(o, 1);
            break;
        }
        NO_STEP(o);
        break;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2024, 0.0f, 10.0f);
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
            break;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Actions 0x45, 0x5C: coming in on a ladder. */
#ifdef PLATFORM_PC
IN_STEPS(func_00640BB0, coming_in_45, 1) {
#else
void func_00640BB0(DrawObjFull *o) {
#endif
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        func_0062E0F0(o);
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        func_00633CB0(o, 0, FRAMES(30));
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, ((o->act[1] == 0x45) ? 0x205D : 0x205E), 0.0f, 6.0f);
        func_0055C4E0(o);
        o->unkC40[2] = o->unkACC;
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
        o->unkC40[2] = o->unkC40[2] - func_00191A70(o->unk4E4[1]);
        if (o->unkC40[2] <= 0.0f) {
            o->unk31[1] = FRAMES(60);
            GO_ON(o, 0x34);
            func_0064C620(o, 1);
        }
        break;
    }
}

/* Action 0x46. */
void func_00640D50(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x2018, 0.0f, 6.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    default:
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x2E: an ad-lib with a gesture: the motion holds at a frame while the voice lasts. */
void func_00640E80(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_00640E80(DrawObjFull *o) {
    u8 k;

    k = o->unkB9B;
    if (o->unkBA0 & 8) {
        k = 3;
    }
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xF0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        if (o->act[3] >= 5) {
            o->act[2] = 0xA;
            return;
        }
        func_0055C520(o);
        func_005A4490(o, D_006E77E0[o->act[3]], 0.0f, 10.0f);
        break;
    case 1:
        if (!(o->unk1E4 < D_006E76F0[(u8)o->unkB99][k][o->act[3]])) {
            o->act[2]++;
        }
        func_0055C030(o, o->unkBA8);
        break;
    case 2:
        if (func_001AF510() == 1) {
            if (o->kind == D_0048BF60.unk1D && o->unkBD0 == 0) {
                o->act[2]++;
                func_0064C620(o, 1);
                return;
            }
        } else {
            if (o->unkBD0 == 0) {
                o->act[2]++;
                func_0064C620(o, 1);
            }
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->unkB99][k][o->act[3]], 10.0f);
    case 4:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xA:
        if (o->unkBD0 == 0) {
            o->act[2] = 0xFF;
        }
        func_0055C030(o, o->unkBA8);
        break;
    case 0xFF:
    default:
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x30. */
void func_00641470(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x18;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->visible = 0;
        break;
    }
}

/* Action 0x31. */
void func_00641500(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x19;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4490(o, 0x2017, 0.0f, 10.0f);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        if (!(o->unk1E4 < 18.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    default:
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x32. */
void func_006416A0(DrawObjFull *o) {
}

/* Actions 0x33, 0x5D. */
void func_006416B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_006416B0(DrawObjFull *o) {
    f32 n;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (o->act[1] != 0x33) {
            func_0063C1B0(o, 0);
            return;
        }
        o->act[2] = 1;
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        switch (o->act[1]) {
        case 0x33:
            func_005A4490(o, 0x205B, 0.0f, 6.0f);
            *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
            o->unkC4E = o->unk92;
            o->unk12 = FRAMES(20);
            break;
        case 0x5D:
            o->unk92 += -0x8000;
            func_005A4490(o, 0x205C, 0.0f, 0.0f);
            break;
        case 0x64:
            func_005A4490(o, 0x205C, 0.0f, 0.0f);
            o->unk92 += -0x8000;
            break;
        }
        break;
    case 2:
        if (o->act[1] != 0x33) {
            if (func_0055C030(o, o->unkBA8)) {
                o->act[2]++;
                return;
            }
        } else {
            if (o->unk12 != 0) {
                n = FRAMES(20);
                o->unk12--;
                func_00634420(o->unk38, o->unkC40, o->unkC34, n - o->unk12, n);
                func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, n - o->unk12, n);
                NO_STEP(o);
                if (o->unk12 == 0) {
                    *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                    o->unk92 = o->unkC4C;
                }
            }
            if (func_0055C030(o, 1.0f)) {
                o->act[2]++;
            }
        }
        break;
    case 3:
        GO_ON(o, 0x34);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006416B0(DrawObjFull *o) {
    f32 temp_f20;
    f32 var_f13;

    f32 var_f13_2;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (o->act[1] != 0x33) {
            func_0063C1B0(o, 0);
            return;
        }
        o->act[2] = 1;
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        switch (o->act[1]) {
        case 0x33:
            if (o->unkB9B == 2) {
                var_f13 = -16.0f;
            } else {
                var_f13 = -8.0f;
            }
            func_005A4490(o, 0x205B, 0.0f, var_f13);
            o->unkC40[0] = o->unk38[0];
            o->unkC40[1] = o->unk38[1];
            o->unkC40[2] = o->unk38[2];
            o->unkC4E = o->unk92;
            o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
            break;
        case 0x5D:
            if (o->unkB9B == 2) {
                var_f13_2 = -16.0f;
            } else {
                var_f13_2 = -8.0f;
            }
            func_005A4490(o, 0x205C, 0.0f, var_f13_2);
            break;
        }
        break;
    case 2:
        if (o->act[1] != 0x33) {
            if (func_0055C030((DrawObjFull *)o, o->unkBA8) != 0) {
                o->act[2]++;
                return;
            }
        } else {
            if (o->unk12 != 0) {
                o->unk12--;
                temp_f20 = (f32)((D_00306590.unkC == 0) ? 0x14 : 0xA);
                func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - o->unk12, temp_f20);
                func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - o->unk12, temp_f20);
                NO_STEP(o);
                if (o->unk12 == 0) {
                    o->unk38[0] = o->unkC34[0];
                    o->unk38[1] = o->unkC34[1];
                    o->unk38[2] = o->unkC34[2];
                    o->unk92 = o->unkC4C;
                }
            }
            if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
                o->act[2]++;
            }
        }
        break;
    case 3:
        if (o->act[1] == 0x5D) {
            o->unk92 += -0x8000;
            func_0055C520((DrawObjFull *)o);
            func_005A4490(o, 0x205F, 0.0f, 0.0f);
        }
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}
#endif
#endif

/* Action 0x34. */
#ifndef VERSION_F2
void func_006419C0(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4490(o, 0x205F, 0.0f, 6.0f);
        break;
    case 2:
        func_0055C030(o, o->unkBA8);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006419C0(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        if (o->unk520 == 0x205C) {
            var_f13 = 0.0f;
        } else {
            var_f13 = 6.0f;
        }
        func_005A4490(o, 0x205F, 0.0f, var_f13);
        break;
    case 2:
        func_0055C030((DrawObjFull *)o, o->unkBA8);
        break;
    }
}
#endif

/* Actions 0x35, 0x5E, 0x63: off a ladder at its top (0x63: into a crawl space), first climbing
   what is left of it. */
void func_00641A90(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_00641A90(DrawObjFull *o) {
    f32 up;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
        o->unk520 = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unkABC[1];
        o->unkC4C = (s16)o->unkAC8;
        if (o->unkAB9 == 0xE) {
            up = (50.0f + o->unkC34[1]) - o->unk38[1];
            o->unkC = (u32)((20.0f + func_00191A70(up)) / 50.0f);
            if (o->unkC == 0) {
                o->act[2] = 2;
                return;
            }
            o->act[2] = 1;
            if (up < 0.0f) {
                if (o->unk520 != 0x205E) {
                    func_0055C520(o);
                    func_005A4490(o, 0x205E, 0.0f, 6.0f);
                }
                func_0055C4E0(o);
                return;
            }
            if (o->unk520 != 0x205D) {
                func_0055C520(o);
                func_005A4490(o, 0x205D, 0.0f, 6.0f);
            }
            func_0055C4E0(o);
        }
        break;
    case 1:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->unkC--;
            if (o->unkC == 0) {
                o->act[2]++;
            }
        }
        break;
    case 2:
        o->act[2]++;
        if (o->act[1] == 0x5E) {
            o->unk38[1] = 50.0f + o->unkC34[1];
        }
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        switch (o->act[1]) {
        case 0x35:
            func_005A4490(o, 0x2060, 0.0f, 6.0f);
            break;
        case 0x5E:
            func_005A4490(o, 0x2061, 0.0f, 6.0f);
            break;
        case 0x63:
            func_005A4880(o, 0.0f, 10.0f, D_006DC1B8);
            break;
        }
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = FRAMES(60);
        func_0055C520(o);
        NO_STEP(o);
        switch (o->act[1]) {
        case 0x35:
            TAKE_STOP(o);
            break;
        case 0x5E:
            TAKE_STOP(o);
            break;
        case 0x63:
            GO_ON(o, 0x74);
            break;
        }
        break;
    }
}
#endif

/* Action 0x36: climbing on a room object: to its side first, then (online: when the server lets
   it) up, by its height. */
void func_00641F10(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkABC[0] = o->unk38[0];
        o->unkABC[2] = o->unk38[2];
        o->unkC76 = o->act[3];
        func_0067E850(o, o->unkCB0);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        o->act[3] = 0;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            if (func_001AF510() == 1) {
                o->act[2] = 2;
                o->unkC = 0x12C;
                return;
            }
            o->act[2] = 4;
        }
        break;
    case 2:
        o->act[2]++;
        func_005A4490(o, 0x2001, 0.0f, 6.0f);
        break;
    case 3:
        func_0055C030(o, o->unkBA8);
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA0 |= GAME(0x4000, 0x1000000);
        if ((func_001AF510() == 1) && (func_001AF340(o->kind) == 0)) {
            func_0067D060(o->unkCB0 F2_ARG(FIELD(o, u8, 3)));
        }
        switch ((u32)func_0067DAF0(o->unkCB0)) {
        case 0x64:
            o->unkBA8 = 1.0f;
            func_005A4490(o, 0x202B, 0.0f, 0.0f);
            break;
        case 0xC8:
            o->unkBA8 = 1.0f;
            func_005A4490(o, 0x2053, 0.0f, 0.0f);
            break;
        }
        break;
    case 5:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        NO_STEP(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x37: down from a room object. */
void func_006421F0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_006421F0(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unk92 = o->act[3] << 8;
        o->act[2] = 2;
    case 2:
        o->act[2]++;
        o->unkBA0 &= ~GAME(0x4000, 0x1000000);
        if ((func_001AF510() == 1) && (func_001AF340(o->kind) == 0)) {
            func_0067D0C0(o->unkCB0 F2_ARG(FIELD(o, u8, 3)));
        }
        switch ((u32)func_0067DAF0(o->unkCB0)) {
        case 0x64:
            o->unkBA8 = 1.0f;
            func_005A4490(o, 0x202C, 0.0f, 0.0f);
            break;
        case 0xC8:
            o->unkBA8 = 1.0f;
            func_005A4490(o, 0x2054, 0.0f, 0.0f);
            break;
        }
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
            o->unkCB0 = 0;
        }
        break;
    case 4:
        TAKE_STOP(o);
        NO_STEP(o);
        break;
    }
}
#endif

/* Actions 0x48, 0x49. */
void func_00644AD0(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x20;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x48:
            o->unkCE0 = 0;
            o->unkCE1 = (u8)o->unkB99 != 0;
            func_0055C520(o);
            func_0055BBD0(o, 0.0f, o->motions[1], o->unk522, 0.0f);
            break;
        case 0x49:
            o->unkCE0 = 0;
            o->unkCE1 = 0xA;
            func_0055C520(o);
            func_0055BBD0(o, 0.0f, o->motions[2], o->unk522, 0.0f);
            break;
        }
        break;
    case 2:
        if ((func_0055C030(o, 1.0f) == 1) && ((s8)o->unk1E8[8] == 0)) {
            o->wayStep += 1;
        }
        break;
    }
}

/* Action 0x4A. */
void func_00644C30(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        func_005A4490(o, 0x1010, 0.0f, 30.0f);
        func_0055C4E0(o);
        break;
    case 1:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x4B, 0x4C. */
void func_00644CF0(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[1]) {
    case 0x4B:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 0x4C:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        NO_STEP(o);
        func_005A4490(o, ((o->act[1] == 0x4B) ? 0x1013 : 0x1014), 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    case 1:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x4D, 0x4E, 0x4F. */
void func_00644E40(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[1]) {
    case 0x4D:
        break;
    case 0x4E:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 0x4F:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x22;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1011) {
            func_005A4490(o, 0x1011, 0.0f, 40.0f);
            func_0055C4E0(o);
        }
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x50, 0x51, 0x52. */
void func_00644F90(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[1]) {
    case 0x50:
        break;
    case 0x51:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 0x52:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x24;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1015) {
            func_005A4490(o, 0x1015, 0.0f, 40.0f);
            func_0055C4E0(o);
        }
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x53, 0x54, 0x55. */
void func_006450E0(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[1]) {
    case 0x53:
        break;
    case 0x54:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    case 0x55:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->unk54F = 0x23;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1012) {
            func_005A4490(o, 0x1012, 0.0f, 30.0f);
            func_0055C4E0(o);
        }
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0x56. */
#ifndef VERSION_F2
void func_00645220(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1016, 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        GO_ON(o, 0x4A);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00645220(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x1016, 0.0f, var_f13);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}
#endif

/* Action 0x57. */
#ifndef VERSION_F2
void func_00645370(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        func_0063C1B0(o, 3);
        break;
    default:
        if (func_0063C1B0(o, 3) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1017, 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        TAKE_STOP_IN(o, 16.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00645370(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 3);
        break;
    default:
        if (func_0063C1B0(o, 3) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4490(o, 0x1017, 0.0f, 20.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 2:
        if (func_0055C030((DrawObjFull *)o, o->unkBA8) != 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 16.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif

/* Action 0x58. */
#ifndef VERSION_F2
void func_00645500(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_005B93A0(o);
        func_0055C520(o);
        func_005A4490(o, 0x1018, 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        if ((o->unk38[1] + o->unk4E4[1]) <= o->unk170) {
            NO_STEP(o);
            o->unk38[1] = o->unk170;
            o->act[2]++;
            func_001B7410(o, 2 F2_ARG(0));
        }
        break;
    case 4:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x1019, 0.0f, 20.0f);
        func_0055C4E0(o);
        func_005B93D0(o, 1);
        break;
    case 5:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        GO_ON(o, 0x4A);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00645500(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_005B93A0(o);
        func_0055C520((DrawObjFull *)o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x1018, 0.0f, var_f13);
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        if ((o->unk38[1] + o->unk4E4[1]) <= o->unk170) {
            NO_STEP(o);
            o->unk38[1] = o->unk170;
            o->act[2]++;
            func_001B7410(o, 2, 0);
        }
        break;
    case 4:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4490(o, 0x1019, 0.0f, 20.0f);
        func_0055C4E0((DrawObjFull *)o);
        func_005B93D0(o, 1);
        break;
    case 5:
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}
#endif

/* Action 0x59. */
void func_00645730(DrawObjFull *o) {
    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        NO_STEP(o);
        o->unk31[1] = FRAMES(10);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x101A, 0.0f, 20.0f);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        GO_ON(o, 0x4A);
        break;
    }
}

/* Action 0x5A. */
void func_00645890(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x4A);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, 0x101B, 0.0f, 20.0f);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2]++;
            return;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        func_005A4490(o, 0x101C, 0.0f, 0.0f);
        break;
    case 4:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 5:
        GO_ON(o, 0x4A);
        break;
    }
}

/* Action 0x62: back to standing from a hurt motion, by the condition. */
#ifndef VERSION_F2
void func_00645A20(DrawObjFull *o) {
    u16 m;
    u8 k;

    k = o->unkB9B;
    if (o->unkBA0 & 8) {
        k = 3;
    }
    o->unk54A |= 0x18;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x29;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        m = D_006E77B0[o->unkB9C][k];
        if (m == 0x2050) {
            TAKE_STOP_IN(o, 16.0f);
            return;
        }
        func_005A4490(o, (s16)m, 0.0f, 20.0f);
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP_IN(o, 16.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00645A20(DrawObjFull *o) {
    s32 temp_v1;
    s32 temp_a0;
    s32 var_s0;

    var_s0 = o->unkB9B;
    if (o->unkBA0 & 8) {
        var_s0 = 3;
    }
    o->unk54A |= 0x18;
    o->unkBA0 |= 0x8000;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 3) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                o->unk54F = 0x29;
                o->unkD10[0] = 1;
                func_00635920(o);
                o->act[2] += 1;
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
                goto block_10;
            }
block_10:
            o->act[2] += 1;
            func_0055C520((DrawObjFull *)o);
            temp_v1 = D_006E77B0[o->unkB9C][var_s0 & 0xFF];
            if (temp_v1 == 0x2050) {
                o->unk54F = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                func_005A4490(o, 0x2050, 0.0f, 16.0f);
                func_0055C4E0((DrawObjFull *)o);
                return;
            }
            func_005A4490(o, (s32) ((s16)(temp_v1)), 0.0f, 20.0f);
            return;
        }
        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
            o->act[2] += 1;
        }
    } else {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 16.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif

/* Action 0x67: the same for the ones that turn first. */
void func_00645C10(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_00645C10(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        o->act[2] = 0;
        func_0063C1B0(o, 0);
        if (o->unkABA != 0 && o->type == 0) {
            func_001AF240(o->kind);
        }
        o->unkBA0 |= GAME(0x10000, 0x2000000);
        if (o->act[1] == 0x67) {
            func_00540260(o, (u8)o->unkABB);
        }
        break;
    case 1:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[3] = 2;
            o->unkC = 0;
            o->unk54F = 0xA;
            return;
        }
        break;
    case 2:
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        o->act[2] = 0;
        o->unkC40[2] = o->unkACC;
        func_0055C520(o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        o->act[3]++;
        o->unkC = FRAMES(30);
        break;
    case 3:
        if (o->unkC == 0) {
            o->act[3] = (((o->unk92 - o->unkAC8 + 0x4000) & 0xFFFF) < 0x8000) ? 4 : 6;
            o->act[2] = 0;
            func_0055C520(o);
            return;
        }
        o->unkC--;
        func_0055C030(o, 1.0f);
        break;
    case 4:
        if (o->type == 0) {
            if (o->unkABA != 0) {
                if (!DOOR_TIME(o)) {
                    o->act[3]++;
                    func_00637B90(o);
                }
            }
        }
    case 5:
        func_0063A5F0(o);
        o->unk54F = 0xA;
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= ~GAME(0x10000, 0x2000000);
                TAKE_STOP(o);
                return;
            }
            o->act[3] = 8;
            func_00633D00(o, 0xFF, FRAMES(30));
        }
        break;
    case 6:
        if (o->type == 0) {
            if (o->unkABA != 0) {
                if (!DOOR_TIME(o)) {
                    o->act[3]++;
                    func_00637B90(o);
                }
            }
        }
    case 7:
        func_0063ACD0(o);
        o->unk54F = 0xA;
        o->unkC40[2] += o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= ~GAME(0x10000, 0x2000000);
                TAKE_STOP(o);
                return;
            }
            o->act[3] = 8;
            func_00633D00(o, 0xFF, FRAMES(30));
        }
        break;
    case 8:
        if (o->type == 1) {
            TAKE_STOP(o);
            return;
        }
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}
#endif

/* Action 0x3A: the same, as far as there is room. */
void func_00646150(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_00646150(DrawObjFull *o) {
    Vec3 v;
    Vec3 was;
    f32 left;


    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        func_0062E0F0(o);
        o->unk54F = 0x44;
        o->act[2] = 0;
        o->unkD10[0] = 1;
        func_00635920(o);
        func_00633CB0(o, 0, FRAMES(30));
        o->unkBA8 = 1.0f;
        o->unk520 = 0;
        o->unk92 = (s16)o->unkAC8;
        if (func_0062DAE0(o, -1, 0, o->unkACC) != 0) {
            v = *(Vec3 *)o->unk528;
            v.y = o->unk38[1];
            left = func_001916E0(o->unk38, &v.x) - 55.0f;
        } else {
            left = o->unkACC;
        }
        o->unkC40[2] = left;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->unkC40[2];
        func_00191590(&v.x, (D_00239D30 * (o->unk92 & 0xFFFF)) / 65536.0f);
        vec_add(o->unk38, (f32 *)&v);
        *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        o->unk54F = 1;
        func_0063A5F0(o);
        o->unk54F = 0x44;
        was = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unk38 = *(Vec3 *)(o->model->unk828 + 0x30);
        o->unk38[1] = was.y;
        func_00634A10(o);
        *(Vec3 *)o->unk38 = was;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            o->act[3] = 1;
            return;
        }
        o->act[3] = 2;
        break;
    case 1:
        o->unk54F = 1;
        func_0063A5F0(o);
        o->unk54F = 0x44;
        was = *(Vec3 *)o->unk38;
        *(Vec3 *)o->unk38 = *(Vec3 *)(o->model->unk828 + 0x30);
        o->unk38[1] = was.y;
        func_00634A10(o);
        *(Vec3 *)o->unk38 = was;
        o->unkC40[2] -= func_00191A70(o->unk4E4[2]);
        if (!(o->unkC40[2] <= 0.0f)) {
            FIELD(o->model->unk828, f32, 0x124) -= o->unkC40[2];
            FIELD(o->model->unk828, f32, 0x78) -= o->unkC40[2];
            NO_STEP(o);
            return;
        }
        o->act[3]++;
        break;
    case 2:
        o->unk31[1] = FRAMES(60);
        NO_STEP(o);
        TAKE_STOP(o);
        break;
    }
}
#endif

/* Action 0x23: (someone made of other motions, unkB40) only plays them. */
void func_0064A420(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0064A420(DrawObjFull *o) {
    o->unk54A |= 0x17;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x14;
        o->unkBA8 = 1.0f;
        o->motions[0] = (o->unkB40 == 1) ? D_0048D990 : D_004B9AF0;
        NO_STEP(o);
        func_005A17B0(o, o->unkB43, o->unkB44 * func_0064A3F0(o));
        func_0055C4E0(o);
        break;
    case 1:
        func_005A1AD0(o, func_0064A3C0(o));
        break;
    }
    if (o->unkB7C != 0 && o->unk54D != 1) {
        func_0055B6D0(o, (MotionSet *)D_0048CD00, o->unkB7C, 2, 0.0f, 0.0f);
        o->unkB7C = 0;
    }
}
#endif

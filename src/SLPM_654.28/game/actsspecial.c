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

/* GAME.BIN: characters' actions, part 3: the ones scenes ask for (being held, helped, working
   something). act[2] is the step. */

extern MotRef D_0023A7D0;
extern MotRef D_0023A7D8;
extern MotRef D_006D54B0[];
extern MotRef D_006D54B8[];
extern MotRef D_006D54C0[];
extern MotRef D_006D54C8[];
extern MotRef D_006D54D0[];
extern MotRef D_006D54E0[];
extern MotRef D_006D54F0[];
extern MotRef D_006D57D0[];
extern MotRef D_006D5820[];
extern MotRef D_006D5920[];
extern MotRef D_006D5928[];
extern MotRef D_006D5930[];
extern MotRef D_006D5938[];
extern MotRef D_006D5940[];
extern MotRef D_006D5950[];
extern MotRef D_006D5958[];
extern MotRef D_006D5960[];
extern MotRef D_006D5968[];
extern MotRef D_006D5970[];
extern MotRef D_006D5978[];
extern MotRef D_006D5980[];
extern MotRef D_006D5988[];
extern MotRef D_006D5990[];
extern MotRef D_006D5998[];
extern MotRef D_006D59A0[];
extern MotRef D_006D59A8[];
extern MotRef D_006D59B0[];
extern MotRef D_006D59B8[];
extern MotRef D_006DC2D8[];
extern MotRef D_006DC328[];
extern f32 D_00239D30;
void func_00191590(f32 *v, f32 angle);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, void *b);
s32 func_001AF4D0(void);
void func_005403E0(s32 id, s32 on);
void func_005405F0(u32 n, s32 on, u8 player);
void func_005C5A90(DrawObjFull *o, s32 a);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
DrawObjFull *func_006350A0(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
void func_0064C620(DrawObjFull *o, u8 kind);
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

/* Action 0xD7. */
void func_0054E990(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D54B0);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xD8. */
void func_0054EA80(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D54B8);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xD9. */
void func_0054EB70(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D54C0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xDA. */
#ifndef VERSION_F2
void func_0054ECE0(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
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
        o->act[2]++;
        o->unk54F = 0x10;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D54C8);
        if (((s32)o->unkAD6 < 0x200) && ((o->kind == D_0048BF60.unk1D) || (func_001AF4D0() == 1))) {
            func_005403E0((s32)o->unkAD6, 1);
        }
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 2:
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
    case 3:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0054ECE0(DrawObjFull *o) {
    Vec3 v;
    f32 temp_f20;

    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x25;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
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
        o->act[2]++;
        o->unk54F = 0x10;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(o, 0.0f, var_f13, (MotRef *)D_006D54C8);
        if (((s32)o->unkAD6 < 0x200) && ((o->kind == D_0048BF60.unk1D) || (func_001AF4D0() == 1))) {
            func_005403E0((s32)o->unkAD6, 1);
        }
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        func_00191F90(0.0f, 20.0f, &v.x, (FlBone *) o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 2:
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
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif

/* Action 0xDB. */
void func_0054F060(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x26;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_0023A7D0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xDC. */
void func_0054F1C0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x35;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, &D_0023A7D8);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xDF. */
#ifndef VERSION_F2
void func_0054F340(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1D;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x10;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 2;
            return;
        }
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0x10;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D54D0);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 3:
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
    case 4:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 4.0f, D_006D54E0);
        func_0055C4E0(o);
        if ((s32)o->unkAD6 < 0x200) {
            if (o->kind == D_0048BF60.unk1D) {
                func_005405F0((u32)o->unkAD6, 1, o->kind);
            }
        }
        o->unkC = FRAMES(434);
        break;
    case 5:
        func_0055C030(o, 1.0f);
        if (o->unkC-- == 0) {
            o->act[2]++;
        }
        break;
    case 6:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 4.0f, D_006D54F0);
        break;
    case 8:
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0054F340(DrawObjFull *o) {
    Vec3 v;
    f32 temp_f20;

    f32 var_f13;

    o->unk54A |= 0x1D;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x800;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x10;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 2;
            return;
        }
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x2051, 0.0f, var_f13);
        break;
    case 3:
        if ((s8)o->unk1E8[9] & 0x10) {
            o->act[2]++;
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 0x10;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, -8.0f, (MotRef *)D_006D54D0);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        func_00191F90(0.0f, 20.0f, &v.x, (FlBone *) o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 5:
        if (o->unk12 != 0) {
            o->unk12--;
            temp_f20 = (f32)((D_00306590.unkC == 0) ? 0x14 : 0xA);
            func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - o->unk12, temp_f20);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - o->unk12, temp_f20);
            NO_STEP(o);
            if (o->unk12 == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
                o->unk92 = o->unkC4C;
            }
        }
        if ((s8)func_0055C030((DrawObjFull *)o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 4.0f, (MotRef *)((s16 *)((u8 *)D_006D54D0 + (((o->act[3] == 0) ? 1 : 2) * 8))));
        func_0055C4E0((DrawObjFull *)o);
        if ((s32)o->unkAD6 < 0x200) {
            if (o->kind == D_0048BF60.unk1D) {
                func_005405F0((u32)o->unkAD6, 1, o->kind);
            }
        }
        o->unkC = (D_00306590.unkC == 0) ? 0x1B2 : 0xD9;
        break;
    case 7:
        func_0055C030((DrawObjFull *)o, 1.0f);
        if (o->unkC-- == 0) {
            o->act[2]++;
        }
        break;
    case 8:
        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 9:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 4.0f, (MotRef *)D_006D54F0);
        break;
    case 0xA:
        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xB:
    case 0xFF:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, -8.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif

/* Action 0xCD. */
void func_00557640(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_00558440(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D57D0);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0xCE, 0xCF. */
void func_00557730(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        o->unk54F = 0x27;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006D57D0[(o->act[1] == 0xCE) ? 1 : 2]);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        o->unk92 += (o->act[1] == 0xCE) ? 0x4000 : 0xC000;
        func_005A4880(o, 0.0f, 0.0f, &D_006D57D0[(o->act[1] == 0xCE) ? 3 : 4]);
        func_0055C4E0(o);
        break;
    case 4:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
            func_0055C520(o);
        }
        break;
    case 0xFF:
        GO_ON(o, 0xCD);
        break;
    }
}

/* Actions 0xD0, 0xD1: back to a wall, edging along it to one side; round the corner at its end
   (0xD2-0xD5). */
void func_00557A20(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0xCD);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006D57D0[(o->act[1] == 0xD0) ? 3 : 4]);
        func_0055C4E0(o);
        break;
    case 2:
        switch (func_00558260(o, (o->act[1] == 0xD0) ? 0xC000 : 0x4000)) {
        case 0:
            func_0055C030(o, 1.0f);
            break;
        case 1:
            o->act[2] = 3;
            o->unkC40[0] = D_0023BE50;
            func_0055C030(o, 1.0f);
            func_005579C0(o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->unkC40[0] = D_0023BE54;
            func_0055C030(o, 1.0f);
            func_005579C0(o, 6);
            break;
        case 3:
            func_0055C030(o, 1.0f);
            NO_STEP(o);
            break;
        }
        break;
    case 3:
        func_0055C030(o, 1.0f);
        func_005579C0(o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0xD0) ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        NO_STEP(o);
        break;
    case 5:
        func_0055C030(o, 1.0f);
        func_005579C0(o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0xD0) ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        NO_STEP(o);
        break;
    }
}

/* Actions 0xD2, 0xD3. */
void func_00557D00(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0xCD);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006D57D0[(o->act[1] == 0xD2) ? 5 : 6]);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006D57D0);
        o->unk92 += (o->act[1] == 0xD2) ? 0x4000 : 0xC000;
        GO_ON(o, 0xCD);
        break;
    }
}

/* Actions 0xD4, 0xD5. */
void func_00557EC0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006D57D0[(o->act[1] == 0xD4) ? 3 : 4]);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        if (func_0055C030(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006D57D0[(o->act[1] == 0xD4) ? 7 : 8]);
        break;
    case 5:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_0055C520(o);
        TAKE_STOP_IN(o, 20.0f);
        break;
    }
}

/* Action 0xD6. */
void func_00558120(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5820);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_0055C520(o);
        GO_ON(o, 0xCD);
        break;
    }
}

/* Action 0xB9. */
void func_00559020(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5920);
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            GO_ON(o, 0xBA);
        }
        break;
    }
}

/* Action 0xBA. */
void func_00559130(DrawObjFull *o) {
    o->unk54A |= GAME(0x1F, 0x14);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = GAME(0x2A, 0x2D);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, GAME(10.0f, 20.0f), D_006D5928);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xBB. */
void func_00559220(DrawObjFull *o) {
    o->unk54A |= GAME(0x1F, 0x14);
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = GAME(0x2A, 0x2D);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, GAME(10.0f, 20.0f), D_006D5930);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xBC. */
void func_00559310(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = GAME(0x2A, 0x25);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5938);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xBD. */
void func_00559480(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = GAME(0x2A, 0x25);
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5940);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xBE. */
#ifndef VERSION_F2
void func_005595F0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        v2.x = 10.0f;
        v2.z = 0.0f;
        v2.y = 0.0f;
        func_00191590(&v2.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v2);
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            return;
        }
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
            o->unkC = 0x12C;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5950);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 2:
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
        if (!(o->unk1E4 < 130.0f)) {
            GO_ON(o, 0xC1);
        }
        func_0055C030(o, 1.0f);
        break;
    case 3:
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
        if (!(o->unk1E4 < 130.0f)) {
            GO_ON(o, 0xBF);
            func_0064C620(o, 1);
            return;
        }
        func_0055C030(o, 1.0f);
        break;
    case 4:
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
        if (!(o->unk1E4 < 130.0f)) {
            GO_ON(o, 0xC0);
            func_0064C620(o, 1);
            return;
        }
        func_0055C030(o, 1.0f);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005595F0(DrawObjFull *o) {
    Vec3 v2;
    Vec3 v;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;

    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        v2.x = 10.0f;
        v2.z = 0.0f;
        v2.y = 0.0f;
        func_00191590(&v2.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v2);
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            return;
        }
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
            o->unkC = 0x12C;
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
        func_005A4880(o, 0.0f, var_f13, (MotRef *)D_006D5950);
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        func_00191F90(0.0f, 20.0f, &v.x, (FlBone *) o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 2:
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
        if (!(o->unk1E4 < 130.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xC1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    case 3:
        if (o->unk12 != 0) {
            o->unk12--;
            temp_f20_2 = (f32)((D_00306590.unkC == 0) ? 0x14 : 0xA);
            func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20_2 - o->unk12, temp_f20_2);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20_2 - o->unk12, temp_f20_2);
            NO_STEP(o);
            if (o->unk12 == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
            }
        }
        if (!(o->unk1E4 < 130.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xBF;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            return;
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    case 4:
        if (o->unk12 != 0) {
            o->unk12--;
            temp_f20_3 = (f32)((D_00306590.unkC == 0) ? 0x14 : 0xA);
            func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20_3 - o->unk12, temp_f20_3);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20_3 - o->unk12, temp_f20_3);
            NO_STEP(o);
            if (o->unk12 == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
            }
        }
        if (!(o->unk1E4 < 130.0f)) {
            o->act[0] = 1;
            o->act[1] = 0xC0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            return;
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    }
}
#endif

/* Action 0xBF. */
void func_00559BF0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5958);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00571C80(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xC0. */
void func_00559DB0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5960);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        GO_ON(o, 0xC8);
        break;
    }
}

/* Action 0xC1. */
void func_00559F40(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5968);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00571C80(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xC2. */
void func_0055A100(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5970);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
        break;
    case 2:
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
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00571C80(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xC3. */
void func_0055A440(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_0055A440(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        v.x = 10.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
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
        o->act[2]++;
        o->unkC = FRAMES(300);
        func_0055C520(o);
        func_005A4490(o, 0x2001, 0.0f, 10.0f);
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        break;
    case 2:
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
        o->unkC--;
        if (o->unkC == 0) {
            o->act[2] = 0xFF;
            return;
        }
        func_0055C030(o, 1.0f);
        break;
    case 3:
        o->act[2]++;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5978);
        break;
    case 4:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006D5990);
        o->unk92 -= 0x4000;
        break;
    case 6:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
    case 0xFF:
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0055A440(DrawObjFull *o) {
    Vec3 v;
    f32 temp_f20;

    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA0 |= 0x08000000;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        v.x = 10.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        vec_add(o->unkC34, (f32 *)&v);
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
        o->act[2]++;
        o->unkC = (D_00306590.unkC == 0) ? 0x12C : 0x96;
        func_0055C520((DrawObjFull *)o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x2001, 0.0f, var_f13);
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        break;
    case 2:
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
        o->unkC--;
        if (((s16)(o->unkC)) == 0) {
            o->act[2] = 0xFF;
            return;
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    case 3:
        o->act[2]++;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006D5978);
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006D5990);
        o->unk92 -= 0x4000;
        break;
    case 6:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
    case 0xFF:
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif
#endif

/* Action 0xC4. */
void func_0055A910(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0xC5);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x3D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA0 |= GAME(0x80000, 0x8000000);
        o->unkC = D_0023A7F8;
    case 1:
        if (o->unkC-- == 0) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006D5980);
        break;
    case 3:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~GAME(0x80000, 0x8000000);
        func_00571C80(o);
        NO_STEP(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xC5. */
void func_0055AAF0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x01000000;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D5998);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xC6. */
void func_0055ABF0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D5988);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        func_00571C80(o);
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xC7. */
void func_0055AD80(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x01000000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D59A0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        GO_ON(o, 0xC8);
        break;
    }
}

/* Action 0xC8. */
void func_0055AEF0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x01000000;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D59A8);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xC9. */
void func_0055AFF0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unkBA4 |= 0x40;
    o->unkBA4 |= 0x01000000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D59B0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        GO_ON(o, 0xC5);
        break;
    }
}

/* Action 0xCA. */
void func_0055B160(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_0055B160(DrawObjFull *o) {
    u32 pos;

    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x30;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006D59B8);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
            o->unkC = FRAMES(120);
            o->unkCC[0] = 0.0f;
            o->unkCC[1] = -8.0f / (f32)FRAMES(2);
            o->unkCC[2] = 0.0f;
            pos = o->model->unk828;
            FIELD(pos, f32, 0x70) += o->unkCC[0];
            FIELD(pos, f32, 0x74) += o->unkCC[1];
            FIELD(pos, f32, 0x78) += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)FRAMES(2);
        }
        break;
    case 3:
        o->unkC--;
        if (o->unkC != 0) {
            pos = o->model->unk828;
            FIELD(pos, f32, 0x70) += o->unkCC[0];
            FIELD(pos, f32, 0x74) += o->unkCC[1];
            FIELD(pos, f32, 0x78) += o->unkCC[2];
            o->unkCC[1] += -2.0f / (f32)FRAMES(2);
            return;
        }
        NO_STEP(o);
        func_00571C80(o);
        o->unkBA0 |= GAME(0x120, 0x140);
        o->unk544 = 0;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 5;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->unkBA0 |= GAME(0x1000, 0x400000);
        func_0064C620(o, 1);
        break;
    }
}
#endif

/* Action 0xCB. */
void func_0055B460(DrawObjFull *o) {
    DrawObjFull *p = func_006350A0(o);

    o->unk54A |= 0x18;
    o->unk54A |= 0x4000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    o->unkBA0 |= GAME(0x80000, 0x8000000);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_005A4880(o, 0.0f, 10.0f, D_006DC2D8);
        func_005A4880(p, 0.0f, 10.0f, D_006DC328);
        break;
    case 2:
        func_0055C030(p, 1.0f);
        if (func_0055C030(o, 1.0f) > 0) {
            o->unkBA0 &= ~GAME(0x80000, 0x8000000);
            func_0061D7A0(o, 0);
        }
        break;
    }
}

/* Action 0xCC. */
void func_0055B5C0(DrawObjFull *o) {
    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC328);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
    case 3:
        break;
    }
}

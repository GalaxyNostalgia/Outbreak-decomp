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

/* GAME.BIN: characters' actions, part 2: crouching, hiding, doors that are locked or blocked, and
   a few one-off motions. act[2] is the step. */

extern MotRef D_0023AC48;
extern MotRef D_0023AC58;
extern MotRef D_0023B3E8;
extern MotRef D_006DC110[];
extern MotRef D_006DC118[];
extern MotRef D_006DC120[];
extern MotRef D_006DC128[];
extern MotRef D_006DC130[];
extern MotRef D_006DC138[];
extern MotRef D_006DC140[];
extern MotRef D_006DC148[];
extern MotRef D_006DC150[];
extern MotRef D_006DC170[];
extern MotRef D_006DC188[];
extern MotRef D_006DC190[];
extern MotRef D_006DC198[];
extern MotRef D_006DC1A0[];
extern MotRef D_006DC1C8[];
extern MotRef D_006DC1D0[];
extern MotRef D_006DC1D8[];
extern MotRef D_006DC1F0[];
extern MotRef D_006DC200[];
extern MotRef D_006DC270[];
extern MotRef D_006DC2C0[];
extern MotRef D_006DC2C8[];
extern MotRef D_006DC390[];
extern MotRef D_006DC3A0[];
extern MotRef D_006DC3E0[];
extern MotRef D_006DC3E8[];
extern MotRef D_006DC3F0[];
extern MotRef D_006DC3F8[];
extern MotRef D_006DC400[];
extern MotRef D_006DC408[];
extern MotRef D_006DC410[];
extern MotRef D_006DC418[];
extern MotRef D_006FBAD0[];
extern MotRef D_006FBAD8[];
extern MotRef D_006FBAE0[];
extern f32 D_00239D30;
extern u8 D_003FFCA0[][0xD90];
extern f32 D_006E76F0[][4][6];
extern s16 D_006E77E0[];
void func_00191590(f32 *v, f32 angle);
f32 func_00191A70(f32 x);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, void *b);
s32 func_001AF540(DrawObjFull *o);
void func_001B70B0(f32 *pos, s32 id);
void func_001B7250(DrawObjFull *o, s32 se);
s16 func_00346C50(const f32 *a, const f32 *b);
void func_0034B7D0(s32 kind, s32 a, s32 b);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
u16 func_0055D060(DrawObjFull *o, u16 m);
void func_00565B30(DrawObjFull *o, s32 how);
void func_005A9960(u8 *o, s32 id, u8 kind);
ret_s16 func_0062DBC0(DrawObjFull *o);
s32 func_0062E0F0(DrawObjFull *obj);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_0063A5F0(DrawObjFull *o);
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

/* Action 0x6B. */
#ifndef VERSION_F2
void func_005F8320(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            func_005A4880(o, 0.0f, -10.0f, D_006DC110);
            break;
        default:
            func_005A4880(o, 0.0f, 2.0f, D_006DC110);
            break;
        }
        break;
    case 2:
        if (func_00543460(o, 0, D_006E78F0[o->unkAB9].at[(u8)o->unkB99], 1.0f) != 0) {
            func_00540270(o, (u8)o->unkABB, 1);
        }
        if (func_0055C030(o, 1.0f) == 1) {
            GO_ON(o, 0x70);
            o->unkABC[0] = o->unk38[0];
            o->unkABC[2] = o->unk38[2];
            o->unkAC8 = (s32)o->unk92;
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006E78F4[];

void func_005F8320(DrawObjFull *o) {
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
        func_0064C620(o, 1);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        switch (o->unk520) {
        case 0x201B:
        case 0x201C:
            func_005A4880(o, 0.0f, -10.0f, (MotRef *)D_006DC110);
            break;
        default:
            func_005A4880(o, 0.0f, 2.0f, (MotRef *)D_006DC110);
            break;
        }
        break;
    case 2:
        if (func_00543460(o, 0, FIELD((((u8)o->unkB99 * 4) + (D_006E78F4 + (o->unkAB9 * 0x10))), f32, 0), 1.0f) != 0) {
            func_00540270(o, (u8)o->unkABB, 1);
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x70;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unkABC[0] = o->unk38[0];
            o->unkABC[2] = o->unk38[2];
            o->unkAC8 = (s32)o->unk92;
        }
        break;
    }
}
#endif

/* Action 0x6C. */
#ifndef VERSION_F2
void func_005F8560(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_00585300(o->unkC7C, 0);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0x10, 0, 0);
        }
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC118);
        func_0055C4E0(o);
        func_00540270(o, (u8)o->unkABB, 4);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            GO_ON(o, 0x6D);
            o->unk92 += -0x8000;
            func_0064C620(o, 1);
            NO_STEP(o);
            func_0055C520(o);
            func_005A4880(o, 0.0f, 0.0f, D_006DC138);
        }
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
ret_u16 func_001ADEF0(s32 n);

void func_005F8560(DrawObjFull *o) {
    s32 temp_v0;

    s32 var_v1;

    o->unk54A |= 0x1F;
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
        func_0064C620(o, 1);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_00585300(o->unkC7C, 0);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0x10, 0, 0);
        }
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 20.0f, (MotRef *)D_006DC118);
        func_0055C4E0((DrawObjFull *)o);
        func_00540270(o, (u8)o->unkABB, 4);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            if (D_00306590.unkC != 0) {
                temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 540) + 0x3C;
                var_v1 = temp_v0 >> 1;
                if (temp_v0 < 0) {
                    var_v1 = (s32)(temp_v0 + 1) >> 1;
                }
            } else {
                var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 540) + 0x3C;
            }
            o->unk12 = (s16)var_v1;
            o->act[0] = 1;
            o->act[1] = 0x6D;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unk92 += -0x8000;
            func_0064C620(o, 1);
            NO_STEP(o);
            func_0055C520((DrawObjFull *)o);
            func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006DC138);
        }
        break;
    }
}
#endif

/* Action 0x6D. */
void func_005F8760(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_00585300(o->unkC7C, 0);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC138);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0x6E. */
#ifndef VERSION_F2
void func_005F8870(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 |= GAME(0x20000, 0x4000000);
        func_00585300(o->unkC7C, 1);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC120);
        func_00540270(o, (u8)o->unkABB, 5);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC140);
        o->unk92 += -0x8000;
        break;
    case 4:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00589A60(o);
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
        }
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F8870(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x800;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 |= 0x04000000;
        func_00585300(o->unkC7C, 1);
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006DC120);
        func_00540270(o, (u8)o->unkABB, 5);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006DC140);
        o->unk92 += -0x8000;
        break;
    case 4:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00589A60(o);
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
            o->unkFA8 = 0;
        }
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

/* Action 0x6F. */
void func_005F8AB0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC128);
        func_0055C4E0(o);
        func_00540270(o, (u8)o->unkABB, 3);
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

/* Action 0x70. */
void func_005F8C40(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unk38[0] = o->unkABC[0];
        o->unk38[2] = o->unkABC[2];
        o->unk92 = (s16)o->unkAC8;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC130);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0xE0: getting up from where the scene had it lie. */
#ifndef VERSION_F2
void func_005F8DA0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= GAME(0x20000000, 0x800);
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 |= GAME(0x20000, 0x4000000);
        o->unkC = FRAMES(30);
        func_00585300(o->unkC7C, 1);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0x11, 0, 0);
        }
    case 1:
        if (o->unkC != 0) {
            o->unkC--;
            func_0055C030(o, 1.0f);
            return;
        }
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC148);
        func_001B7250(o, 1);
        break;
    case 2:
        if (!(o->unk1E4 < 40.0f)) {
            o->unk54A &= 0xFFFE;
        }
        if (func_00543460(o, 1, 16.0f, o->unkBA8)) {
            o->unkF4[0x21] &= 0xFE;
            func_005A9960((u8 *)o, 0x7A, 0);
        }
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54A &= 0xFFFE;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
        }
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F8DA0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x800;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBA0 |= 0x04000000;
        o->unkC = (D_00306590.unkC == 0) ? 0x1E : 0xF;
        func_00585300(o->unkC7C, 1);
        if (func_001AF540(o) == 1) {
            func_0034B7D0(0x11, 0, 0);
        }
    case 1:
        if (o->unkC != 0) {
            o->unkC--;
            func_0055C030((DrawObjFull *)o, 1.0f);
            return;
        }
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006DC148);
        func_001B7250(o, 1);
        break;
    case 2:
        if (!(o->unk1E4 < 40.0f)) {
            o->unk54A &= 0xFFFE;
        }
        if (func_00543460(o, 1, 16.0f, o->unkBA8) != 0) {
            o->unkF4[0x21] &= 0xFE;
            func_005A9960((u8 *)o, 0x7A, 0);
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54A &= 0xFFFE;
        if (func_001AF540(o) == 1) {
            o->unkFAA = 0;
            o->unkFA8 = 0;
        }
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

/* Actions 0x71, 0x72, 0x73. */
#ifndef VERSION_F2
void func_005F9020(DrawObjFull *o) {
    u16 k;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2C;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        func_0055C520(o);
        switch (o->act[1]) {
        case 0x71:
            k = 0;
            func_005402F0(o, (u8)o->unkABB, 0);
            break;
        case 0x72:
            k = 1;
            func_00540270(o, (u8)o->unkABB, 0);
            break;
        }
        switch (o->unk520) {
        case 0x201B:
            case 0x201C:
            func_005A4880(o, 0.0f, -10.0f, &D_006DC150[k]);
            break;
        default:
            func_005A4880(o, 0.0f, 20.0f, &D_006DC150[k]);
            break;
        }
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F9020(DrawObjFull *o) {
    f32 var_f13;

    s32 var_s0;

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
        o->unk54F = 0x2C;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        switch (o->act[1]) {
        case 0x71:
            var_s0 = 0;
            func_005402F0(o, (u8)o->unkABB, 0);
            break;
        case 0x72:
            var_s0 = 1;
            func_00540270(o, (u8)o->unkABB, 0);
            break;
        }
        if ((o->unk520 != 0x201C) && (o->unk520 != 0x201B)) {
            func_005A4880(o, 0.0f, 20.0f, (MotRef *)((s16 *)(D_006DC150 + ((var_s0 & 0xFFFF) * 8))));
            break;
        }
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(o, 0.0f, var_f13, (MotRef *)((s16 *)(D_006DC150 + ((var_s0 & 0xFFFF) * 8))));
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2]++;
            break;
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

/* Action 0x74. */
void func_005F92C0(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC170);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x75, 0x76. */
void func_005F93B0(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x74);
        return;
    }
    switch (o->act[1]) {
    case 0x75:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 0x76:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->act[2]++;
        NO_STEP(o);
        if (o->unk520 != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                func_005A4880(o, 0.0f, 20.0f, D_006DC188);
                break;
            case 0x76:
                func_005A4880(o, 0.0f, 20.0f, D_006DC188);
                break;
            }
            func_0055C4E0(o);
        }
        break;
    case 1:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x77, 0x78, 0x79. */
void func_005F9540(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x74);
        return;
    }
    switch (o->act[1]) {
    case 0x77:
        break;
    case 0x78:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 0x79:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2E;
        o->unkD10[0] = 1;
        func_00635950(o);
        if (o->unk520 != 0x2DE) {
            func_005A4880(o, 0.0f, 20.0f, D_006DC188);
            func_0055C4E0(o);
        }
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x7A, 0x7B, 0x7C. */
void func_005F96A0(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        GO_ON(o, 0x74);
        return;
    }
    switch (o->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    case 0x7C:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2F;
        o->unkD10[0] = 1;
        func_00635950(o);
        if (o->unk520 != 0x2DF) {
            func_005A4880(o, 0.0f, 20.0f, D_006DC190);
            func_0055C4E0(o);
        }
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Action 0x7D. */
void func_005F9800(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC198);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            GO_ON(o, 0x74);
        }
        break;
    }
}

/* Action 0x7E. */
void func_005F9920(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC1A0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}

/* Action 0xDE. */
void func_005F9A80(DrawObjFull *o) {
    o->unk54A |= 0x14;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC1C8);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk92 += -0x8000;
        func_005A4880(o, 0.0f, 0.0f, D_006DC170);
        GO_ON(o, 0x74);
        break;
    }
}

/* Action 0x7F. */
#ifndef VERSION_F2
void func_005F9BE0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        o->unk54F = 0x31;
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, -10.0f, D_006DC1D0);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        GO_ON(o, 0x81);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F9BE0(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x2000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        o->unk54F = 0x31;
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(o, 0.0f, var_f13, (MotRef *)D_006DC1D0);
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}
#endif

/* Action 0x80. */
void func_005F9D60(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC1F0);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 5;
        }
        break;
    case 5:
        o->unk54A &= 0xFFFD;
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC200);
        func_0055C4E0(o);
        break;
    case 6:
        o->unk54A &= 0xFFFD;
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk54A &= 0xFFFD;
        TAKE_STOP(o);
        break;
    }
}

/* Action 0x81. */
void func_005F9F80(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC1D8);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}

/* Actions 0x82, 0x83: hiding, edging along the wall to one side; at its end it comes out (0x80). */
void func_005FA070(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_005FA070(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, &D_006DC1D0[(o->act[1] == 0x82) ? 2 : 3]);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        switch (func_00558260(o, (o->act[1] == 0x82) ? 0xC000 : 0x4000)) {
        case 1:
        case 3:
            NO_STEP(o);
            break;
        case 2:
            if (func_0055D060(o, 0x304) != 0) {
                NO_STEP(o);
                return;
            }
            GO_ON(o, 0x80);
            func_0064C620(o, 1);
        case 0:
            break;
        }
        break;
    }
}
#endif

/* Action 0x8B. */
void func_005FA8B0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_005FA8B0(DrawObjFull *o) {
    u8 k = (o->unkAB9 != 0x18) ? 5 : 0;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x32;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_006DC220[k + 3]);
        func_0055C4E0(o);
        break;
    case 2:
        func_0055C030(o, 1.0f);
        break;
    }
}
#endif

/* Action 0x8C. */
void func_005FAA20(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_005FAA20(DrawObjFull *o) {
    u8 k = (o->unkAB9 != 0x18) ? 5 : 0;

    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x32;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_006DC220[k + 4]);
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
#endif

/* Action 0x8D. */
void func_005FABC0(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1D;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_0023AC48);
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

/* Actions 0x8E, 0x8F. */
void func_005FAD10(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
void func_005FAD10(DrawObjFull *o) {
    u16 k;
    u16 hurt;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        k = (o->act[1] == 0x8E) ? 0 : 5;
        hurt = (o->unkB9B == 2) ? 3 : 0;
        func_005A4880(o, 0.0f, 20.0f, &D_006DC270[(u16)(k + hurt)]);
        func_0055C4E0(o);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0x8E) ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}
#endif

/* Actions 0x90, 0x91. */
void func_005FAF20(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    func_005408C0(o);
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkC = FRAMES(3600);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_006DC270[(u16)((o->act[1] == 0x90) ? 1 : 6)]);
        func_0055C4E0(o);
        break;
    case 2:
        if (o->unkC != 0) {
            o->unkC--;
        }
        if ((func_0055C030(o, 1.0f) == 1) && o->unkC == 0) {
            o->act[0] = 1;
            o->act[1] = (o->act[1] == 0x90) ? 0x94 : 0x95;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    }
}

/* Actions 0x92, 0x93, 0x94, 0x95. */
void func_005FB100(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_005FB100(DrawObjFull *o) {
    u16 k;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x92:
            k = 2;
            func_00565B30(o, 0);
            if ((func_001AF540(o) == 1) && o->unkAB9 != 0x2C) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x93:
            k = 7;
            func_00565B30(o, 0);
            if ((func_001AF540(o) == 1) && o->unkAB9 != 0x2C) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x94:
            k = 2;
            break;
        case 0x95:
            k = 7;
            break;
        }
        func_005A4880(o, 0.0f, 20.0f, &D_006DC270[(u16)(k + ((o->unkB9B == 2) ? 2 : 0))]);
        break;
    case 2:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
            break;
        }
        break;
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005FB100(DrawObjFull *o) {
    s32 var_s0;

    o->unk54A |= 0x1F;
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
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x92:
            var_s0 = 2;
            func_00565B30(o, 3);
            if ((func_001AF540(o) == 1) && (o->unkAB9 != 0x2C)) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x93:
            var_s0 = 7;
            func_00565B30(o, 3);
            if ((func_001AF540(o) == 1) && (o->unkAB9 != 0x2C)) {
                func_0034B7D0(0x12, 0, 0);
            }
            break;
        case 0x94:
            var_s0 = 2;
            break;
        case 0x95:
            var_s0 = 7;
            break;
        }
        func_005A4880(o, 0.0f, 20.0f, (MotRef *)((s16 *)(D_006DC270 + (((var_s0 + (u16)((o->unkB9B != 2) ? 0 : 2)) & 0xFFFF) * 8))));
        break;
    case 2:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
            break;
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
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif
#endif

/* Action 0x96. */
void func_005FB3A0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x34;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC2C0);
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

/* Action 0x97. */
void func_005FB500(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x34;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC2C8);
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

/* Action 0x64. */
void func_005FE350(DrawObjFull *o) {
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
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 2);
        break;
    default:
        if (func_0063C1B0(o, 2) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC390);
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
    case 4:
        o->act[2]++;
        NO_STEP(o);
        func_0055C520(o);
        func_005A4880(o, 0.0f, 0.0f, D_006DC3A0);
        break;
    case 5:
        if (func_0055C030(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 6:
        GO_ON(o, 0x34);
        NO_STEP(o);
        break;
    }
}

/* Actions 0x13, 0x47. */
#ifndef VERSION_F2
void func_005FE8F0(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0xF;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    if (o->act[1] != 0x47) {
        o->unk31[1] = 0xFF;
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkCE2 = 0;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            NO_STEP(o);
            func_0055C520(o);
            if (o->unkBA4 & 2) {
                switch (o->act[1]) {
                case 0x13:
                    func_005A4880(o, 0.0f, 10.0f, D_006DC3E0);
                    break;
                case 0x47:
                    func_005A4880(o, 0.0f, 10.0f, D_006DC3E8);
                    break;
                }
            }
        } else {
            func_0063C1B0(o, 0);
        }
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        switch (o->act[1]) {
        case 0x13:
            func_005A4880(o, 0.0f, 10.0f, D_006DC3E0);
            break;
        case 0x47:
            func_005A4880(o, 0.0f, 10.0f, D_006DC3E8);
            break;
        }
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        o->unkABC[0] = o->unkC34[0] + v.x;
        o->unkABC[1] = o->unkC34[1] + v.y;
        o->unkABC[2] = o->unkC34[2] + v.z;
        break;
    case 2:
        if (o->unk12 != 0) {
            n = FRAMES(20);
            o->unk12--;
            func_00634420(o->unk38, o->unkC40, o->unkABC, n - o->unk12, n);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, n - o->unk12, n);
            NO_STEP(o);
            if (o->unk12 == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
                o->unk92 = o->unkC4C;
            }
        }
        if (o->act[1] == 0x47 && (func_00543460(o, 0, 250.0f, 1.0f))) {
            o->act[2]++;
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
            break;
        }
        break;
    case 3:
        o->unk31[1] = 0xFF;
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_0055C520(o);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0068AA40(s32 arg0, s32 arg1);
void F2_func_0068AA90(s32 arg0, s32 arg1);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);
s32 func_001AF510(void);

void func_005FE8F0(DrawObjFull *o) {
    Vec3 v;
    f32 temp_f20;
    f32 var_f13;

    f32 var_f13_2;

    o->unk54A |= 0xF;
    o->unkBA0 |= 0x2000;
    if ((o->act[1] != 0x47) || (o->unkBA0 & 0x01000000)) {
        o->unk31[1] = 0xFF;
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
        if (o->unkBA0 & 0x01000000) {
            F2_func_0068AA40((s32)o->unkCB0, (s32)o->kind);
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkCE2 = 0;
        if (o->unkBA0 & 0x01000000) {
            if (func_001AF510() == 1) {
                if (func_001AF4D0() == 1) {
                    if (o->kind != 0) {
                        F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
                    }
                } else if (func_001AF0A0() == 0) {
                    F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
                }
            } else {
                F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
            }
        }
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            NO_STEP(o);
            func_0055C520((DrawObjFull *)o);
            if (o->unkBA4 & 2) {
                switch (o->act[1]) {
                case 0x13:
                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC3E0);
                    return;
                case 0x47:
                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC3E8);
                    return;
                }
            } else {
                return;
            }
        } else {
            func_0063C1B0(o, 0);
        }
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        func_0055C520((DrawObjFull *)o);
        switch (o->act[1]) {
        case 0x13:
            if (o->unkB9B == 2) {
                var_f13 = -16.0f;
            } else {
                var_f13 = -8.0f;
            }
            func_005A4880(o, 0.0f, var_f13, (MotRef *)D_006DC3E0);
            break;
        case 0x47:
            if (o->unkB9B == 2) {
                var_f13_2 = -16.0f;
            } else {
                var_f13_2 = -8.0f;
            }
            func_005A4880(o, 0.0f, var_f13_2, (MotRef *)D_006DC3E8);
            break;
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
        if ((o->act[1] == 0x47) && (func_00543460(o, 0, 250.0f, 1.0f) != 0)) {
            o->act[2]++;
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2] = 0xFF;
            break;
        }
        break;
    case 3:
        o->unk31[1] = 0xFF;
        if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_0055C520((DrawObjFull *)o);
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

/* Actions 0x14, 0x3B. */
#ifndef VERSION_F2
void func_005FED60(DrawObjFull *o) {
    Vec3 v;

    f32 n;

    o->unk54A |= 0xF;
    o->unkBA0 |= GAME(0x800000, 0x2000);
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unkCE2 = 0;
        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
            o->act[2] = 1;
            NO_STEP(o);
            func_0055C520(o);
            if (o->unkBA4 & 2) {
                switch (o->act[1]) {
                case 0x14:
                    func_005A4880(o, 0.0f, 10.0f, D_006DC3F0);
                    break;
                case 0x3B:
                    func_005A4880(o, 0.0f, 10.0f, D_006DC3F8);
                    break;
                }
            }
        } else {
            func_0063C1B0(o, 0);
        }
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        switch (o->act[1]) {
        case 0x14:
            func_005A4880(o, 0.0f, 10.0f, D_006DC3F0);
            break;
        case 0x3B:
            func_005A4880(o, 0.0f, 10.0f, D_006DC3F8);
            break;
        }
        *(Vec3 *)o->unkC40 = *(Vec3 *)o->unk38;
        o->unkC4E = o->unk92;
        o->unk12 = FRAMES(20);
        func_00191F90(0.0f, 20.0f, &v.x, o->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (o->unkC4C & 0xFFFF)) / 65536.0f);
        o->unkABC[0] = o->unkC34[0] + v.x;
        o->unkABC[1] = o->unkC34[1] + v.y;
        o->unkABC[2] = o->unkC34[2] + v.z;
        break;
    case 2:
        if (o->unk12 != 0) {
            n = FRAMES(20);
            o->unk12--;
            func_00634420(o->unk38, o->unkC40, o->unkABC, n - o->unk12, n);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, n - o->unk12, n);
            NO_STEP(o);
            if (o->unk12 == 0) {
                *(Vec3 *)o->unk38 = *(Vec3 *)o->unkABC;
                o->unk92 = o->unkC4C;
            }
        }
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
            break;
        }
        break;
    case 0xFF:
        func_0055C520(o);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0071DF20[];
s32 F2_func_0063DF80(void *arg0);

void func_005FED60(DrawObjFull *o) {
    u8 frame[0x40];
    f32 temp_f20;
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f13_3;
    s32 temp_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1;

    o->unk54A |= 0xF;
    o->unkBA0 |= 0x2000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
        if (F2_func_0063DF80(o) != 0) {
            F2_func_0068AA90((s32) o->unkCB0, (s32) o->kind);
        }
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    if (func_0063C1B0(o, 0U) != 0) {
                        o->act[2] = 1;
                    }
                } else {
                    o->unk54F = 0xB;
                    o->unkD10[0] = 1;
                    func_00635920(o);
                    o->unkBA8 = 1.0f;
                    o->unkCE2 = 0;
                    if (F2_func_0063DF80(o) != 0) {
                        if (func_001AF510() == 1) {
                            if (func_001AF4D0() == 1) {
                                temp_a1 = o->kind;
                                if (temp_a1 != 0) {
                                    F2_func_0068AA40((s32) o->unkCB0, (s32) temp_a1);
                                }
                            } else if (func_001AF0A0() == 0) {
                                F2_func_0068AA40((s32) o->unkCB0, (s32) o->kind);
                            }
                        } else {
                            F2_func_0068AA40((s32) o->unkCB0, (s32) o->kind);
                        }
                    }
                    o->unkC34[0] = o->unkABC[0];
                    o->unkC34[2] = o->unkABC[2];
                    o->unkC34[1] = o->unk38[1];
                    o->unkC4C = (s16) o->unkAC8;
                    if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
                        o->act[2] = 1;
                        o->unk4E4[0] = 0.0f;
                        o->unk4E4[1] = 0.0f;
                        o->unk4E4[2] = 0.0f;
                        func_0055C520((DrawObjFull *)o);
                        if (o->unkBA4 & 2) {
                            temp_a0_2 = o->act[1];
                            if (temp_a0_2 != 0x41) {
                                if (temp_a0_2 != 0x3B) {
                                    if (temp_a0_2 != 0x14) {
                                        return;
                                    }
                                    func_005A4880(o, 0.0f, 10.0f, (MotRef *)F2_D_0071DF20);
                                    return;
                                }
                                func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC3F0);
                                return;
                            }
                            func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC3F8);
                        }
                    } else {
                        func_0063C1B0(o, 0U);
                    }
                }
            } else {
                o->act[2] = temp_a0 + 1;
                o->unk54F = 0xB;
                o->unkBA8 = 1.0f;
                func_0055C520((DrawObjFull *)o);
                temp_v1 = o->act[1];
                if (temp_v1 != 0x41) {
                    if (temp_v1 != 0x3B) {
                        if (temp_v1 != 0x14) {

                        } else {
                            if (o->unkB9B == 2) {
                                var_f13 = -16.0f;
                            } else {
                                var_f13 = -8.0f;
                            }
                            func_005A4880(o, 0.0f, var_f13, (MotRef *)F2_D_0071DF20);
                        }
                    } else {
                        if (o->unkB9B == 2) {
                            var_f13_2 = -16.0f;
                        } else {
                            var_f13_2 = -8.0f;
                        }
                        func_005A4880(o, 0.0f, var_f13_2, (MotRef *)D_006DC3F0);
                    }
                } else {
                    if (o->unkB9B == 2) {
                        var_f13_3 = -16.0f;
                    } else {
                        var_f13_3 = -8.0f;
                    }
                    func_005A4880(o, 0.0f, var_f13_3, (MotRef *)D_006DC3F8);
                }
                o->unkC40[0] = o->unk38[0];
                o->unkC40[1] = o->unk38[1];
                o->unkC40[2] = o->unk38[2];
                o->unkC4E = o->unk92;
                o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
                func_00191F90(0.0f, 20.0f, (f32 *)(frame + 0x30), (FlBone *) o->model->unk824);
                func_00191590((f32 *)(frame + 0x30), (D_00239D30 * (f32) (u16) o->unkC4C) / 65536.0f);
                o->unkC34[0] += FIELD(frame, f32, 0x30);
                o->unkC34[1] += FIELD(frame, f32, 0x34);
                o->unkC34[2] += FIELD(frame, f32, 0x38);
            }
        } else {
            temp_v0 = o->unk12;
            if (temp_v0 != 0) {
                o->unk12 = temp_v0 - 1;
                temp_f20 = (f32) ((D_00306590.unkC == 0) ? 0x14 : 0xA);
                func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - (f32) o->unk12, temp_f20);
                func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - (f32) o->unk12, temp_f20);
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
                if (o->unk12 == 0) {
                    o->unk38[0] = o->unkC34[0];
                    o->unk38[1] = o->unkC34[1];
                    o->unk38[2] = o->unkC34[2];
                    o->unk92 = o->unkC4C;
                }
            }
            if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
                o->act[2] = 0xFF;
            }
        }
    } else {
        func_0055C520((DrawObjFull *)o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif

/* Action 0x60: falling down and getting up: whoever pushed it over is told (who is near, by
   unkF4), and it turns on its back or its front by where the blow came from. */
void func_005FF150(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_005FF150(DrawObjFull *o) {
    Thing *t;
    f32 n;
    s16 h;

    o->unk54A |= 0x18;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0xA;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x28;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA0 &= ~GAME(0xA8, 0x68);
        o->unkBA0 |= GAME(0x18, 0x8);
        NO_STEP(o);
        func_0062E0F0(o);
    case 1:
        o->act[2]++;
        switch (o->unk520) {
        default:
            switch (o->unkB9C) {
            case 0:
            case 1:
                func_005A4490(o, 0x1024, 0.0f, 10.0f);
                break;
            case 2:
                func_005A4490(o, 0x1025, 0.0f, 10.0f);
                break;
            case 3:
                func_005A4490(o, 0x1026, 0.0f, 10.0f);
                break;
            }
            break;
        case 0x1043:
            o->act[2] = 0xA;
            break;
        case 0x1044:
            o->act[2] = 0xA;
            break;
        }
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            n = *(f32 *)o->unk1E8 / 2.0f;
        } else {
            n = *(f32 *)o->unk1E8;
        }
        o->unkB94 = 1.0f / n;
        break;
    case 2:
        if (func_0055C030(o, 1.0f)) {
            o->act[2] = 0xA;
            func_0055C520(o);
            func_005A4490(o, 0x1043, 0.0f, 10.0f);
            func_0055C4E0(o);
            break;
        }
        break;
    case 0xA:
        o->act[2]++;
        o->unk54F = 0x28;
        o->unkBA0 &= ~GAME(0xA8, 0x68);
        o->unkBA0 |= GAME(0x18, 0x8);
        o->unkC = FRAMES(60);
        if (func_001AF540(o) == 1) {
            t = NULL;
            if (o->unkF4[0x54] == 2) {
                t = (Thing *)D_003FFCA0[D_0071A030[o->unkF4[0x55]][1]];
            }
            if (o->unkF4[0x56] == 2) {
                t = (Thing *)D_003FFCA0[D_0071A030[o->unkF4[0x57]][1]];
            }
            if (t != NULL) {
                func_0034B7D0(0xD, FIELD(t, u8, 3), FIELD(t, u16, 0xBBA));
            }
        }
        switch (o->unk520) {
        case 0x1043:
            func_0055C030(o, 1.0f);
            break;
        case 0x1044:
            func_0055C030(o, 1.0f);
            break;
        default:
            func_0055C520(o);
            if (((((s16)func_00346C50(o->unk38, (f32 *)(FIELD(o->model, u8 *, 0x874) + 0x30)) - o->unk92) + 0x4000) & 0xFFFF) < 0x8000) {
                func_005A4490(o, 0x1043, 0.0f, 10.0f);
            } else {
                func_005A4490(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        func_0055C4E0(o);
        break;
    case 0xB:
        if (o->unkC == 0) {
            o->act[2]++;
        } else {
            o->unkC--;
        }
        func_0055C030(o, 1.0f);
        break;
    case 0xC:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
            break;
        }
        break;
    case 0xD:
        o->act[2]++;
        func_0055C520(o);
        h = o->unk92;
        if (((((s16)func_00346C50(o->unk38, (f32 *)(FIELD(o->model, u8 *, 0x874) + 0x30)) - h) + 0x4000) & 0xFFFF) < 0x8000) {
            func_005A4880(o, 0.0f, 10.0f, D_006DC400);
        } else {
            o->unk92 = h - 0x8000;
            func_005A4880(o, 0.0f, 0.0f, D_006DC408);
        }
        func_0062E0F0(o);
        break;
    case 0xE:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005FF150(DrawObjFull *o) {
    f32 var_f1;

    s16 temp_v1_2;

    o->unk54A |= 0x18;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0xA;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x28;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA0 &= ~0x68;
        o->unkBA0 |= 8;
        NO_STEP(o);
        func_0062E0F0(o);
    case 1:
        o->act[2]++;
        switch (o->unk520) {
        default:
            switch (o->unkB9C) {
            case 0:
            case 1:
                func_005A4490(o, 0x1024, 0.0f, 10.0f);
                break;
            case 2:
                func_005A4490(o, 0x1025, 0.0f, 10.0f);
                break;
            case 3:
                func_005A4490(o, 0x1026, 0.0f, 10.0f);
                break;
            }
            break;
        case 0x1043:
            o->act[2] = 0xA;
            break;
        case 0x1044:
            o->act[2] = 0xA;
            break;
        }
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1;
        break;
    case 2:
        if (func_0055C030((DrawObjFull *)o, 1.0f) != 0) {
            o->act[2] = 0xA;
            func_0055C520((DrawObjFull *)o);
            func_005A4490(o, 0x1043, 0.0f, 10.0f);
            func_0055C4E0((DrawObjFull *)o);
            break;
        }
        break;
    case 0xA:
        o->act[2]++;
        o->unk54F = 0x28;
        o->unkBA0 &= ~0x68;
        o->unkBA0 |= 8;
        o->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        switch (o->unk520) {
        case 0x1043:
            func_0055C030((DrawObjFull *)o, 1.0f);
            break;
        case 0x1044:
            func_0055C030((DrawObjFull *)o, 1.0f);
            break;
        default:
            func_0055C520((DrawObjFull *)o);
            if ((((((s16)(func_00346C50(o->unk38, (const f32 *)(FIELD(o->model, s32, 0x874) + 0x30)))) - o->unk92) + 0x4000) & 0xFFFF) < 0x8000) {
                func_005A4490(o, 0x1043, 0.0f, 10.0f);
            } else {
                func_005A4490(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        func_0055C4E0((DrawObjFull *)o);
        break;
    case 0xB:
        if (o->unkC == 0) {
            o->act[2]++;
        } else {
            o->unkC--;
        }
        func_0055C030((DrawObjFull *)o, 1.0f);
        break;
    case 0xC:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
            o->act[2]++;
            break;
        }
        break;
    case 0xD:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        temp_v1_2 = o->unk92;
        if ((((((s16)(func_00346C50(o->unk38, (const f32 *)(FIELD(o->model, s32, 0x874) + 0x30)))) - temp_v1_2) + 0x4000) & 0xFFFF) < 0x8000) {
            func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006DC400);
        } else {
            o->unk92 = temp_v1_2 - 0x8000;
            func_005A4880(o, 0.0f, 0.0f, (MotRef *)D_006DC408);
        }
        func_0062E0F0(o);
        break;
    case 0xE:
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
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
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
        break;
    }
}
#endif
#endif

/* Action 0xB8. */
void func_005FF730(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_005FF730(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3F;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520(o);
        func_005A4490(o, *D_006E77E0, 0.0f, 10.0f);
        break;
    case 2:
        if (func_00543460(o, 0, *D_006E76F0[(u8)o->unkB99][o->unkB9B], 1.0f) != 0) {
            func_001B70B0(o->unk38, 0x28);
        }
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005FF730(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x3F;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520((DrawObjFull *)o);
        func_005A4490(o, (s32) *D_006E77E0, 0.0f, 10.0f);
        break;
    case 2:
        if (func_00543460(o, 0, *D_006E76F0[(u8)o->unkB99][o->unkB9B], 1.0f) != 0) {
            switch (FIELD(o, u16, 0xCBE)) {
            case 0xA0:
                break;
            case 0x2B02:
            case 0x3201:
                func_001B70B0(o->unk38, 0x28);
                break;
            case 0x2CF4:
                func_001B70B0(o->unk38, 0x38);
                break;
            }
        }
        if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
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
#endif

/* Action 0x61. */
void func_005FF8E0(DrawObjFull *o) {
    o->unk54A |= 0xD;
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
        break;
    case 1:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[3] = 2;
            o->unk54F = 0x40;
        }
        break;
    case 2:
        o->unk54F = 0x40;
        *(Vec3 *)o->unk38 = *(Vec3 *)o->unkC34;
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        o->act[2] = 0;
        o->unkC40[2] = o->unkACC;
        o->unkC = o->unkAEA;
        if (o->unkC == 0) {
            o->act[3] = 4;
            return;
        }
        o->act[3]++;
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0(o);
        break;
    case 3:
        if (o->unkC == 0) {
            o->act[3]++;
        } else {
            o->unkC--;
        }
        func_0055C030(o, o->unkBA8);
        break;
    case 4:
        func_0063A5F0(o);
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            TAKE_STOP(o);
        }
        break;
    }
}

/* Action 0x11. */
void func_005FFB20(DrawObjFull *o) {
    u8 hurt = o->unkB9B;

    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1E;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unkB9B = 0;
        func_005A4490(o, 0x2051, 0.0f, -12.0f);
        o->unkB9B = hurt;
        func_005A4880(o, 0.0f, -12.0f, D_006DC410);
        func_0055C4E0(o);
        break;
    case 2:
    case 3:
        func_0055C030(o, o->unkBA8);
        break;
    case 0xFF:
        o->act[2] = 4;
        o->unkBA8 = 1.0f;
        o->unkB9B = 0;
        func_005A4490(o, 0x2051, 0.0f, 0.0f);
        o->unkB9B = hurt;
        func_005A4880(o, 0.0f, 0.0f, D_006DC418);
        break;
    case 4:
        func_0055C030(o, 1.0f);
        if ((s8)o->unk204[0xD] & 0x40) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        func_005A4490(o, 0x2051, 0.0f, -18.0f);
        func_0055C4E0(o);
        GO_ON_AT(o, 0, 1, 0);
        break;
    }
}

/* Action 0x3C. */
void func_00601130(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x42;
        o->unkD10[0] = 1;
        func_00635920(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_005A4880(o, 0.0f, 10.0f, &D_0023AC58);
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

/* Action 0x12. */
#ifndef VERSION_F2
void func_0068F690(DrawObjFull *o) {
    Vec3 v;
    f32 n;

    o->unk54A |= 0x1D;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 7;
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
        o->unk54F = 7;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006FBAD0);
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
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006FBAD8);
        func_0055C4E0(o);
        o->unkC40[2] = func_00191A70(o->unkACC);
        break;
    case 4:
        func_0055C030(o, 1.0f);
        o->unkC40[2] = o->unkC40[2] - func_00191A70(o->unk4E4[2]);
        if (o->unkC40[2] <= 0.0f) {
            o->act[2]++;
        }
        break;
    case 5:
        if (func_0055C030(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[2]++;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 10.0f, D_006FBAE0);
        break;
    case 7:
        if (func_0055C030(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
    case 0xFF:
        func_00572290(o);
        TAKE_STOP(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00590640(s32 a0);

void func_0068F690(DrawObjFull *o) {
    u8 frame[0x40];
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f13;
    s32 temp_v0;
    s32 temp_v1;

    o->unk54A |= 0x1D;
    o->unk31[1] = 0xFF;
    o->unkBA4 |= 0x10000;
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
    }
    temp_v1 = o->act[2];
    if ((temp_v1 != 0xFF) && (temp_v1 != 8)) {
        if (temp_v1 != 7) {
            if (temp_v1 != 6) {
                if (temp_v1 != 5) {
                    if (temp_v1 != 4) {
                        if (temp_v1 != 3) {
                            if (temp_v1 != 2) {
                                if (temp_v1 != 1) {
                                    if (temp_v1 != 0) {
                                        if (func_0063C1B0(o, 0U) != 0) {
                                            o->act[2] = 1;
                                        }
                                    } else {
                                        o->unk54F = 7;
                                        o->unkD10[0] = 1;
                                        func_00635920(o);
                                        o->unk4E4[0] = 0.0f;
                                        o->unk4E4[1] = 0.0f;
                                        o->unk4E4[2] = 0.0f;
                                        o->unkC34[0] = o->unkABC[0];
                                        o->unkC34[2] = o->unkABC[2];
                                        o->unkC34[1] = o->unk38[1];
                                        o->unkC4C = (s16) o->unkAC8;
                                        if (func_001916E0(o->unkC34, o->unk38) <= 40.0f) {
                                            o->act[2] = 1;
                                            return;
                                        }
                                        func_0063C1B0(o, 0U);
                                    }
                                } else {
                                    o->act[2] = temp_v1 + 1;
                                    o->unk54F = 7;
                                    o->unkBA8 = 1.0f;
                                    func_0055C520((DrawObjFull *)o);
                                    if (o->unkB9B == 2) {
                                        var_f13 = -16.0f;
                                    } else {
                                        var_f13 = -8.0f;
                                    }
                                    func_005A4880(o, 0.0f, var_f13, (MotRef *)D_006FBAD0);
                                    o->unkC40[0] = o->unk38[0];
                                    o->unkC40[1] = o->unk38[1];
                                    o->unkC40[2] = o->unk38[2];
                                    o->unkC4E = o->unk92;
                                    o->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
                                    func_00191F90(0.0f, 20.0f, (f32 *)(frame + 0x30), (FlBone *) o->model->unk824);
                                    func_00191590((f32 *)(frame + 0x30), (D_00239D30 * (f32) (u16) o->unkC4C) / 65536.0f);
                                    o->unkC34[0] += FIELD(frame, f32, 0x30);
                                    o->unkC34[1] += FIELD(frame, f32, 0x34);
                                    o->unkC34[2] += FIELD(frame, f32, 0x38);
                                }
                            } else {
                                temp_v0 = o->unk12;
                                if (temp_v0 != 0) {
                                    o->unk12 = temp_v0 - 1;
                                    temp_f20 = (f32) ((D_00306590.unkC == 0) ? 0x14 : 0xA);
                                    func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - (f32) o->unk12, temp_f20);
                                    func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - (f32) o->unk12, temp_f20);
                                    o->unk4E4[0] = 0.0f;
                                    o->unk4E4[1] = 0.0f;
                                    o->unk4E4[2] = 0.0f;
                                    if (o->unk12 == 0) {
                                        o->unk38[0] = o->unkC34[0];
                                        o->unk38[1] = o->unkC34[1];
                                        o->unk38[2] = o->unkC34[2];
                                        o->unk92 = o->unkC4C;
                                    }
                                }
                                if (((s8)(func_0055C030((DrawObjFull *)o, o->unkBA8))) > 0) {
                                    o->act[2] += 1;
                                }
                            }
                        } else {
                            o->act[2] = temp_v1 + 1;
                            func_0055C520((DrawObjFull *)o);
                            func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006FBAD8);
                            func_0055C4E0((DrawObjFull *)o);
                            o->unkC40[2] = func_00191A70(o->unkACC);
                        }
                    } else {
                        func_0055C030((DrawObjFull *)o, 1.0f);
                        temp_f0 = o->unkC40[2] - func_00191A70(o->unk4E4[2]);
                        o->unkC40[2] = temp_f0;
                        if (temp_f0 <= 0.0f) {
                            o->act[2] += 1;
                        }
                    }
                } else if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) > 0) {
                    o->act[2] += 1;
                }
            } else {
                o->act[2] = temp_v1 + 1;
                func_0055C520((DrawObjFull *)o);
                func_005A4880(o, 0.0f, 10.0f, (MotRef *)D_006FBAE0);
            }
        } else if (((s8)(func_0055C030((DrawObjFull *)o, 1.0f))) == 1) {
            o->act[2] = 0xFF;
        }
    } else {
        F2_func_00590640((s32) o);
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((DrawObjFull *)o);
    }
}
#endif

/* Action 0xE1. */
void func_006D4AE0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        TAKE_STOP(o);
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x43;
        o->unkD10[0] = 1;
        func_00635920(o);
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
        o->unk54F = 0x43;
        o->unkBA8 = 1.0f;
        func_0055C520(o);
        func_005A4880(o, 0.0f, 20.0f, &D_0023B3E8);
        func_00585300(o->unkC7C, 0);
        break;
    case 2:
        if (func_0055C030(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        func_00585300(o->unkC7C, 1);
        TAKE_STOP_IN(o, 20.0f);
        break;
    }
}

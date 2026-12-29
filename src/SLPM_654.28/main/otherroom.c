#include "common.h"
#include "game.h"
#include "object.h"

/* (Online) what is heard of a player in another room: his shot (shot set), a step: muffled. */

extern DrawObjFull D_00476DD0[];
extern s32 *D_00217098[];
extern u8 D_002170A0[];         /* by kind of weapon: its sound */

s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s8 func_00584790(u8 item);
f32 func_00634380(DrawObjFull *o, f32 *pos);

void func_001B7760(DrawObjFull *o, s32 shot);
#ifdef NON_MATCHING   /* first draft */
void func_001B7760(DrawObjFull *o, s32 shot) {
    s32 vol;
    s32 pan;
    s32 k = shot;

    if (shot != 0) {
        if (o->unkC7C == 0xFF) {
            return;
        }
        k = func_00584790(o->unkC7C);
        if (k == -1) {
            return;
        }
        k = D_002170A0[k];
        if (k >= 4) {
            return;
        }
    }
    if (o->unk1E2 == D_00476DD0[D_0048BF60.unk1D].unk1E2) {
        return;
    }
    if (func_00634380(&D_00476DD0[D_0048BF60.unk1D], o->unk38) > 2000.0f) {
        return;
    }
    if (func_001B7B50(o->unk38, D_00217098[0], &vol, &pan) != 0) {
        func_001ABAA0(1, k + 4, 0, vol, pan, -1, 0);
    }
}
#endif

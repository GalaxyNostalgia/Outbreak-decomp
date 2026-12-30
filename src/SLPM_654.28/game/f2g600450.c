#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "jobs.h"
#include "thing.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);

f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_006343D0(DrawObjFull *o, f32 *pos);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_005F4080(Npc *n);
s32 func_005F5540(DrawObjFull *o);
s32 func_005F5D20(DrawObjFull *o);
s32 func_0064FD50(s32 type, s32 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_00601050(Thing *arg0, f32 fparg0);
void F2_func_00601C10(DrawObjFull *arg0);
void F2_func_00601C60(DrawObjFull *arg0);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_00347240(f32 *pos, u16 heading, f32 dist);
void func_00551AB0(u8 id, DrawObjFull *o);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B70(u8 slot, u8 room, u8 door);
void func_005F4BB0(Npc *n, s8 s);
void func_005F4BD0(Npc *n, u8 kind);
void func_00635920(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_00652B50(Npc *o, u8 kind);

void F2_func_00601050(Thing *arg0, f32 fparg0) {
    u16 temp_a0;

    if ((arg0->unkBA3 == 0) && (temp_a0 = (u16)arg0->layers[0].frame, (temp_a0 != 0x12E))) {
        switch (temp_a0) {
        case 0x64:
            func_00578DB0(4, arg0, 0xB, 0, fparg0);
            return;
        case 0x96:
            func_00578DB0(4, arg0, 0, 2, fparg0);
            func_00578DB0(0x2C, arg0, 0, 2, fparg0);
            return;
        case 0x97:
            func_00578DB0(0x1C, arg0, 0, 2, fparg0);
            func_00578DB0(0x3A, arg0, 0, 2, fparg0);
            return;
        case 0x98:
        case 0x99:
            func_00578DB0(2, arg0, 4, 2, fparg0);
            func_00578DB0(0x7E, arg0, 0, 2, fparg0);
            return;
        case 0x9A:
        case 0x9B:
            func_00578DB0(2, arg0, 0, 2, fparg0);
            return;
        case 0x9C:
            func_00578DB0(0x14, arg0, 3, 0, fparg0);
            return;
        case 0x9D:
            func_00578DB0(0x1A, arg0, 3, 0, fparg0);
            return;
        case 0xFA:
            func_00578DB0(2, arg0, 3, 0, fparg0);
            func_00578DB0(8, arg0, 8, 0, fparg0);
            func_00578DB0(0x2E, arg0, 3, 0, fparg0);
            return;
        case 0xFB:
            func_00578DB0(0x5C, arg0, 3, 0, fparg0);
            func_00578DB0(0x90, arg0, 8, 0, fparg0);
            func_00578DB0(0xB4, arg0, 3, 0, fparg0);
            return;
        case 0xFC:
            func_00578DB0(0x1A, arg0, 9, 0, fparg0);
            return;
        case 0xFD:
            func_00578DB0(0x40, arg0, 8, 0, fparg0);
            func_00578DB0(0x8E, arg0, 9, 0, fparg0);
            func_00578DB0(0xD2, arg0, 2, 0, fparg0);
            return;
        case 0x100:
            func_00578DB0(0xE, arg0, 9, 0, fparg0);
            func_00578DB0(0x3C, arg0, 0xC, 0, fparg0);
            func_00578DB0(0x66, arg0, 3, 0, fparg0);
            return;
        case 0x12D:
            func_00578DB0(1, arg0, 7, 0, fparg0);
            func_00578DB0(0x94, arg0, 3, 0, fparg0);
            break;
        }
    }
}


void F2_func_00601C10(DrawObjFull *arg0) {
    arg0->act[0] = 1;
    arg0->act[1] = 0x41;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_00635920(arg0);
    func_0064C620(arg0, 3);
}


void F2_func_00601C60(DrawObjFull *arg0) {
    arg0->act[0] = 1;
    arg0->act[1] = 0xB9;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_00635920(arg0);
    arg0->act[3] = func_001ADEF0(1) & 0xFFFF;
    func_0064C620(arg0, 1);
}


void func_005F46A0(Npc *n) {
    u8 frame[0x40];

    DrawObjFull *temp_v0;

    n->unkBA0 |= 0x4000;
    n->unk54A |= 5;
    n->unk31[1] = 0xFF;
    switch (n->unkFD0[0]) {
    case 0:
        n->unkFDC[0] = n->unk38[0];
        n->unkFDC[1] = n->unk38[1];
        n->unkFDC[2] = n->unk38[2];
        func_00551550(n->unk1156[2], (Thing *) n, n->unkFDC, (s32 *)(frame + 0x38), 0);
        n->unkFF4 = (u16)FIELD(frame, s32, 0x38);
        n->unkFD0[0] += 1;
        if ((s32)n->unk1156[2] >= 0x10) {
            temp_v0 = &D_00476DD0[n->unk1020 - 1];
            n->unkFDC[0] = temp_v0->unk38[0];
            n->unkFDC[1] = temp_v0->unk38[1];
            n->unkFDC[2] = temp_v0->unk38[2];
        }
    case 1:
        if (n->unkBA0 & 0x08000000) {
            n->unk1020 = 0;
            func_005F4BD0(n, 1);
            func_005F4BB0(n, 2);
            return;
        }
        n->unkBA0 &= 0xF7FFFFFF;
        if ((s32)n->unk1156[2] < 0x10) {
            if (!(func_00634380((DrawObjFull *) n, n->unkFDC) >= 20.0f) || (n->unk1E2 != D_00476DD0[n->unk1020 - 1].unk1E2)) {
                if (n->unkFB7 != 1) {
                    if (!(n->unkBA0 & 0x08000000)) {
                        if (n->unkFB7 != 1) {
                            n->act[0] = 0;
                            n->act[1] = 0;
                            n->act[2] = 0;
                            n->act[3] = 0;
                            n->unkFB8[0] = 0;
                        }
                        n->unkFB7 = 1;
                        n->visible = 1;
                    }
                    func_005F4BD0(n, 1);
                }
                func_00347240(n->unkFDC, n->unkFF4, 160.0f);
                n->unkFD0[0] += 1;
                return;
            }
            if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 1) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 1;
                n->visible = 1;
                return;
            }
        } else {
            if (!(func_00634380((DrawObjFull *) n, n->unkFDC) >= 20.0f) || (n->unk1E2 != (&D_00476DD0[n->unk1020 - 1])->unk1E2)) {
                n->unkFD0[0] += 1;
                if (n->unkFB7 != 0) {
                    if (!(n->unkBA0 & 0x08000000)) {
                        if (n->unkFB7 != 0) {
                            n->act[0] = 0;
                            n->act[1] = 0;
                            n->act[2] = 0;
                            n->act[3] = 0;
                            n->unkFB8[0] = 0;
                        }
                        n->unkFB7 = 0;
                        n->visible = 1;
                    }
                    func_005F4BD0(n, 1);
                    return;
                }
            } else {
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 1) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 1;
                    n->visible = 1;
                }
            }
        }
        break;
    case 2:
        if (!(func_00634380((DrawObjFull *) n, n->unkFDC) >= 30.0f) || (n->unk1E2 != D_00476DD0[n->unk1020 - 1].unk1E2)) {
            n->unkFD0[0] = 3;
            if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
                n->visible = 1;
            }
            func_005F4BD0(n, 1);
        }
        break;
    case 3:
        if ((func_001AF510() != 1) || (func_0064FD50(1, (s32)n->slot) != 0)) {
            FIELD(frame, u8, 0x3F) = 0;
            if (func_005519C0(n->unk1156[2], (frame + 0x3F), (frame + 0x3E), (frame + 0x3D)) == 1) {
                if (FIELD(frame, u8, 0x3F) != 0) {
                    n->unkFD0[0] = 3;
                    n->unk1156[2] = FIELD(frame, u8, 0x3D);
                    n->unk1E2 = (u16)FIELD(frame, u8, 0x3E);
                    func_005F4B70(n->slot, FIELD(frame, u8, 0x3E), 4);
                    func_005F4BD0(n, 2);
                } else {
                    func_005F4BD0(n, 1);
                    func_005F4BB0(n, 2);
                }
                n->unkBA0 &= ~0x4000;
                n->unkBA0 &= 0xF7FFFFFF;
                return;
            }
            if (n->unk1E2 != D_00306590.unk1C) {
                n->visible = 0;
                return;
            }
            n->visible = 1;
        }
        break;
    }
}


s32 func_005F5540(DrawObjFull *o) {
    if (o->isNpc != 0) {
        if (o->unk12 != 0) {
            o->unk12--;
        }
        if (o->unk12 == 0) {
            o->act[0] = 1;
            o->act[1] = 0x6E;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.pressed != 0) {
        o->unkD10[0] = 5;
        func_001B7410(o, 0, 0);
    } else {
        o->unkD10[0] = 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->act[0] = 1;
        o->act[1] = 0x6E;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}

#endif

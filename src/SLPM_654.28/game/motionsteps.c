#include "common.h"
#include "options.h"
#include "game.h"
#include "thing.h"

/* GAME.BIN: what the enemies' motions do on their frames (steps, voices, dust), one function for each kind
   of enemy, by motion (thingmot.c func_00578B30 picks them). The first argument is always the frame. */

#define FX_FLAGS 0x1A193
#define MOTION(t) ((u16)(t)->layers[0].frame)   /* the motion it plays */

typedef struct {
    s32 v[2];
} SoundPair;

typedef struct {
    f32 x, y, z;
} StepVec;

extern SoundPair D_0023AB78, D_0023AB80, D_0023AB88, D_0023AB90, D_0023AB98;
extern SoundPair D_0023AC08, D_0023AC10, D_0023AC18;
extern s8 D_0023A828[8];

u16 func_001ADEF0(s32 which);
s32 func_001B7730(Thing *t);
void func_001B79B0(Thing *t, s32 id, s32 a);
s32 func_00543460(Thing *t, s32 layer, f32 frame, f32 speed);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void func_005792F0(s32 frame, Thing *t, f32 speed);
void func_005B95C0(f32 *pos, f32 *size, s32 kind);
void func_005B9670(Thing *t, s32 part, f32 *ofs, f32 *size, s32 kind, s32 dry);
void func_005BA250(void *p);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void func_00622660();
void func_006D4640(Thing *t, f32 speed);

/* The matrix of a part of the thing's model. */
#define PART(t, i) (((u8 **)(t)->model->unk820)[i])

void func_005AEE40(f32 *pos);

/* The sound of a foot: range 1 takes the frame's parity, more one of that many. */
GAME_T(void, s32) func_00578E40(s32 frame, Thing *t, s32 sound, s32 range, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        switch (range) {
        case 1:
            sound += D_0048BF60.unk18 & 1;
            break;
        case 0:
            break;
        default:
            sound += (func_001ADEF0(1) & 0xFFFF) % range;
            break;
        }
        func_001B79B0(t, sound, 0);
        F2_ONLY(return 1;)              /* (File 2 tells whether it sounded) */
    }
    F2_ONLY(return 0;)
}

/* A step: wet's sound in water, dry's elsewhere; two of each with pair. */
void func_00578F00(s32 frame, Thing *t, s32 wet, s32 dry, s32 pair, f32 speed) {
    if (func_00543460(t, 0, frame, speed)) {
        dry = (func_001B7730(t) == 0) ? dry : wet;
        if (pair) {
            if (D_0048BF60.unk18 & 2) {
                dry++;
            }
        }
        func_001B79B0(t, dry, 0);
    }
}

/* Dust or a splash at a part of the thing. */
void func_00578FA0(s32 frame, Thing *t, s32 what, s32 unused, s32 part, f32 speed) {
    StepVec size;
    u8 *p;

    if (func_00543460(t, 0, frame, speed)) {
        switch (what) {
        case 0:
            func_005AEE40((f32 *)(PART(t, part) + 0x30));
            break;
        case 1:
            p = PART(t, part);
            size.x = 3.0f;
            size.y = 3.0f;
            size.z = 3.0f;
            func_005B95C0((f32 *)(p + 0x30), (f32 *)&size, 0);
            break;
        case 2:
            p = PART(t, part);
            size.x = 3.0f;
            size.y = 3.0f;
            size.z = 3.0f;
            func_005B95C0((f32 *)(p + 0x30), (f32 *)&size, 1);
            break;
        case 3:
            size.x = 3.0f;
            size.y = 3.0f;
            size.z = 3.0f;
            func_005B9670(t, part, NULL, (f32 *)&size, 0, 1);
            break;
        case 4:
            p = PART(t, part);
            size.x = 2.0f;
            size.y = 2.0f;
            size.z = 2.0f;
            t->unkC37 &= 7;
            FIELD(p, f32, 0x30) = t->pos[0] + D_0023A828[t->unkC37];
            func_005B95C0((f32 *)(p + 0x30), (f32 *)&size, 1);
            t->unkC37++;
            t->unkC37 &= 7;
            break;
        }
    }
}

/* The mark a wet step leaves on the floor under pos. */
void func_005AEE40(f32 *pos) {
    StepVec v;
    u8 kind;
    void *p;

    v = *(StepVec *)pos;
    v.y += 300.0f;
    v.y = func_005E5B40((f32 *)&v, &kind, 0x81);
    if (kind == 0x81) {
        v.y += 2.0f;
        p = func_00620DB0(NULL, (f32 *)&v, 0xFF, 0x89, 0, FX_FLAGS, func_00622660);
        if (p != NULL) {
            FIELD(p, s16, 0x23E) = 0x80;
            func_005BA250(p);
        }
    }
}

/* Kind 0x16. */
#ifndef VERSION_F2
void func_005DA3C0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x66:
        func_00578DB0(8, t, 0x15, 2, speed);
        func_00578DB0(0x18, t, 0x15, 2, speed);
        func_00578DB0(0x28, t, 0x15, 2, speed);
        func_00578DB0(0x38, t, 0x15, 2, speed);
        func_00578DB0(0x40, t, 0x14, 0, speed);
        func_00578DB0(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        func_00578DB0(0x10, t, 1, 0, speed);
        func_00578DB0(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        func_00578DB0(2, t, 2, 0, speed);
        break;
    case 0x12E:
        func_00578DB0(0x10, t, 8, 0, speed);
        func_00578DB0(0x32, t, 0xA, 0, speed);
        func_00579240(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        func_00578DB0(2, t, 2, 0, speed);
        break;
    case 0x136:
        func_00578DB0(8, t, 0xA, 0, speed);
        if (t->act[0] == 7) {
            func_00579240(0x18, t, 0, 0x86, speed);
            func_00579240(0x1A, t, 2, 0, speed);
            break;
        }
        func_00579240(6, t, 0, 0x63, speed);
        break;
    case 0x137:
        func_00578DB0(0x1C, t, 0xA, 0, speed);
        func_00578DB0(0x20, t, 0x12, 0, speed);
        func_00579240(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        func_00578DB0(0x12, t, 0, 0, speed);
        func_00578DB0(0x9C, t, 0xA, 0, speed);
        func_00578DB0(0xAE, t, 0, 0, speed);
        func_00578DB0(0xC4, t, 0, 0, speed);
        func_00578DB0(0xD6, t, 0, 0, speed);
        func_00578DB0(0x16, t, 0x13, 0, speed);
        func_00579240(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        func_00578DB0(0x14, t, 0xA, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x34, t, 0, 0, speed);
        func_00579240(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        func_00578DB0(0x1C, t, 0xA, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        func_00579240(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        func_00578DB0(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            func_005792F0(0x28, t, speed);
            break;
        }
        break;
    case 0x191:
    case 0x192:
        func_00578DB0(8, t, 6, 0, speed);
        break;
    case 0x193:
        func_00578DB0(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        func_00578DB0(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        func_00578DB0(6, t, 6, 0, speed);
        func_00578DB0(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        func_00578DB0(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        func_00578DB0(8, t, 7, 0, speed);
        func_00578DB0(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        func_00578DB0(8, t, 7, 0, speed);
        func_00578DB0(0x82, t, 4, 0, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005DA3C0(Thing *t, f32 speed) {
    u8 temp_a0;

    switch (((u16)t->layers[0].frame)) {
    case 0x64:
        if ((t->act[0] == 7) && ((temp_a0 = t->act[1], (temp_a0 == 0)) || (temp_a0 == 3)) && (t->act[2] == 8)) {
            func_00579240(0x18, t, 0, 0x86, speed);
            func_00579240(0x44, t, 2, 0, speed);
        }
        break;
    case 0x66:
        func_00578DB0(8, t, 0x15, 2, speed);
        func_00578DB0(0x18, t, 0x15, 2, speed);
        func_00578DB0(0x28, t, 0x15, 2, speed);
        func_00578DB0(0x38, t, 0x15, 2, speed);
        func_00578DB0(0x40, t, 0x14, 0, speed);
        func_00578DB0(0x66, t, 0x17, 0, speed);
        break;
    case 0x67:
        func_00578DB0(0xC, t, 0x12, 0, speed);
        func_00578DB0(0x30, t, 8, 0, speed);
        func_00578DB0(0x4C, t, 2, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        func_00578DB0(0x2E, t, 1, 0, speed);
        func_00578DB0(0x4A, t, 1, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        func_00578DB0(2, t, 2, 0, speed);
        break;
    case 0x12E:
        func_00578DB0(0x10, t, 8, 0, speed);
        func_00578DB0(0x32, t, 0xA, 0, speed);
        if ((u8)t->unkC25 == 2) {
            func_00579240(0x2E, t, 0, 0x9E, speed);
            return;
        }
        func_00579240(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        func_00578DB0(2, t, 2, 0, speed);
        break;
    case 0x136:
        if (t->act[0] == 7) {
            func_00579240(0x18, t, 0, 0x86, speed);
            func_00579240(0x1A, t, 2, 0, speed);
            return;
        }
        func_00578DB0(8, t, 0xA, 0, speed);
        if ((u8)t->unkC25 == 2) {
            func_00579240(6, t, 0, 0x9A, speed);
            return;
        }
        func_00579240(6, t, 0, 0x63, speed);
        break;
    case 0x137:
        func_00578DB0(0x1C, t, 0xA, 0, speed);
        func_00578DB0(0x20, t, 0x12, 0, speed);
        if ((u8)t->unkC25 == 2) {
            func_00579240(0x16, t, 0, 0x9D, speed);
            return;
        }
        func_00579240(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        func_00578DB0(0x12, t, 0, 0, speed);
        func_00578DB0(0x9C, t, 0xA, 0, speed);
        func_00578DB0(0xAE, t, 0, 0, speed);
        func_00578DB0(0xC4, t, 0, 0, speed);
        func_00578DB0(0xD6, t, 0, 0, speed);
        func_00578DB0(0x16, t, 0x13, 0, speed);
        if ((u8)t->unkC25 == 2) {
            func_00579240(0x9C, t, 0, 0x9C, speed);
            return;
        }
        func_00579240(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        func_00578DB0(0x14, t, 0xA, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x34, t, 0, 0, speed);
        if (t->act[0] == 7) {
            func_00579240(0x14, t, 0, 0xB8, speed);
            return;
        }
        if ((u8)t->unkC25 == 2) {
            func_00579240(0x14, t, 0, 0x9B, speed);
            return;
        }
        func_00579240(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        func_00578DB0(0x1C, t, 0xA, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        if ((u8)t->unkC25 == 2) {
            func_00579240(0x1A, t, 0, 0x9F, speed);
            return;
        }
        func_00579240(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        func_00578DB0(0xA, t, 6, 0, speed);
        if (t->act[0] == 7) {
            func_005792F0(0x28, t, speed);
        }
        break;
    case 0x192:
    case 0x191:
        func_00578DB0(8, t, 6, 0, speed);
        break;
    case 0x193:
        func_00578DB0(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        func_00578DB0(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        func_00578DB0(8, t, 6, 0, speed);
        func_00578DB0(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        func_00578DB0(6, t, 6, 0, speed);
        func_00578DB0(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        func_00578DB0(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        func_00578DB0(8, t, 7, 0, speed);
        func_00578DB0(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        func_00578DB0(8, t, 7, 0, speed);
        func_00578DB0(0x82, t, 4, 0, speed);
        break;
    case 0x19E:
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        func_00578DB0(0x2A, t, 0, 0, speed);
        func_00578DB0(0x42, t, 0, 0, speed);
        func_00578DB0(0x5C, t, 0x12, 0, speed);
        func_00578DB0(0x98, t, 4, 0, speed);
        break;
    case 0x19F:
        func_00578DB0(0x16, t, 0, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0x3C, t, 0, 0, speed);
        func_00578DB0(0x54, t, 0, 0, speed);
        func_00578DB0(0x64, t, 0x12, 0, speed);
        func_00578DB0(0xAE, t, 4, 0, speed);
        break;
    }
}
#endif

/* Kind 9. */
void func_005E4850(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x69:
        func_00578DB0(0x24, t, 0, 0, speed);
        break;
    case 0x6A:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 2, 0, speed);
        break;
    case 0x6B:
        func_00578DB0(0x24, t, 0, 0, speed);
        break;
    case 0x6E:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x28, t, 0, 0, speed);
        func_00578DB0(0x34, t, 0, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x28, t, 0, 0, speed);
        func_00578DB0(0x34, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        break;
    case 0xC9:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x28, t, 0, 0, speed);
        func_00578DB0(0x34, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        func_00578DB0(0x4C, t, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
    case 0x132:
        func_00578DB0(4, t, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        func_00578DB0(0x16, t, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        func_00578DB0(4, t, 6, 0, speed);
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x20, t, 0, 0, speed);
        func_00578DB0(0x2C, t, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        func_00578DB0(4, t, 6, 0, speed);
        func_00578DB0(0xA, t, 0, 0, speed);
        func_00578DB0(0x16, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        func_00578DB0(4, t, 6, 0, speed);
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        func_00578DB0(0x24, t, 0, 0, speed);
        func_00578DB0(0x30, t, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        func_00578DB0(4, t, 6, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1C, t, 0, 0, speed);
        break;
    case 0x14A:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0x3C, t, 4, 0, speed);
        break;
    }
}

/* Kind 0x17, the ram's: two sizes of it, each with its own sounds. */
void func_005E8620(Thing *t, f32 speed) {
    SoundPair step = D_0023AB78;
    SoundPair fast = D_0023AB80;
    SoundPair fall = D_0023AB88;
    SoundPair land = D_0023AB90;
    SoundPair hurt = D_0023AB98;
    s32 big = t->unkC38 == 0x81;
    s32 sound;
    u16 n;

    switch (MOTION(t)) {
    case 0x64:
        func_00578DB0(0x20, t, 0x1E, 0, speed);
        func_00578DB0(0x6E, t, 0x1E, 0, speed);
        break;
    case 0x65:
        func_00578DB0(0x30, t, 0x1E, 0, speed);
        break;
    case 0x96:
        sound = step.v[(s8)big];
        func_00578DB0(0x1C, t, sound, 0, speed);
        func_00578DB0(0x54, t, sound, 0, speed);
        break;
    case 0x97:
        sound = fast.v[(s8)big];
        func_00578DB0(0x12, t, sound, 0, speed);
        func_00578DB0(0x2A, t, sound, 0, speed);
        break;
    case 0x98:
        sound = step.v[(s8)big];
        func_00578DB0(0x12, t, sound, 0, speed);
        func_00578DB0(0x48, t, sound, 0, speed);
        break;
    case 0x99:
        sound = step.v[(s8)big];
        func_00578DB0(0x1E, t, sound, 0, speed);
        func_00578DB0(0x3C, t, sound, 0, speed);
        break;
    case 0x9A:
        sound = step.v[(s8)big];
        func_00578DB0(0x18, t, sound, 0, speed);
        func_00578DB0(0x38, t, sound, 0, speed);
        break;
    case 0x9B:
    case 0x9C:
        sound = step.v[(s8)big];
        func_00578DB0(0x16, t, sound, 0, speed);
        func_00578DB0(0x2A, t, sound, 0, speed);
        break;
    case 0x9E:
        func_00578DB0(0, t, hurt.v[(s8)big], 0, speed);
        if (big != 0) {
            func_00578DB0(8, t, 0x11, 0, speed);
        }
        break;
    case 0x9F:
        func_00578DB0(2, t, fall.v[(s8)big], 0, speed);
        break;
    case 0xA2:
        func_00578DB0(0x30, t, 0x19, 0, speed);
        func_00578DB0(0x96, t, 0x19, 0, speed);
        break;
    case 0xA3:
        func_00578DB0(0, t, 0x11, 0, speed);
        break;
    case 0xA4:
        sound = step.v[(s8)big];
        func_00578DB0(0x30, t, sound, 0, speed);
        func_00578DB0(0x7A, t, sound, 0, speed);
        break;
    case 0xA5:
    case 0xA6:
        func_00578DB0(0x14, t, 0x19, 0, speed);
        func_00578DB0(0x28, t, 0x19, 0, speed);
        break;
    case 0xFA:
        if (big != 0) {
            func_00578DB0(0x1E, t, 0x11, 0, speed);
        }
        func_00578DB0(0x32, t, 0xA, 0, speed);
        func_00578DB0(0x36, t, 8, 0, speed);
        func_00578DB0(0x3C, t, 0xA, 0, speed);
        func_00578DB0(0x5E, t, 0x11, 0, speed);
        break;
    case 0xFB:
        func_00578DB0(0xE, t, 0xA, 0, speed);
        break;
    case 0x131:
        sound = land.v[(s8)big];
        func_00578DB0(0x3E, t, sound, 0, speed);
        func_00578DB0(0x54, t, sound, 0, speed);
        break;
    case 0x132:
        sound = land.v[(s8)big];
        func_00578DB0(0x36, t, sound, 0, speed);
        func_00578DB0(0x52, t, sound, 0, speed);
        break;
    case 0x133:
    case 0x134:
        if ((func_001ADEF0(1) & 0xFFFF) % 3 == 0) {
            func_00578DB0(6, t, 0x1D, 0, speed);
        }
        break;
    case 0x138:
    case 0x139:
        func_00578DB0(0x20, t, land.v[(s8)big], 0, speed);
        break;
    case 0x13A:
        n = (func_001ADEF0(1) & 0xFFFF) % 3;
        if (n == 0) {
            func_00578DB0(0x32, t, 0x1D, 0, speed);
        }
        if (n == 1) {
            func_00578DB0(0x64, t, 0x1D, 0, speed);
        }
        if (n == 2) {
            func_00578DB0(0xB4, t, 0x1D, 0, speed);
        }
        break;
    case 0x13B:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0x19, 0, speed);
        func_00578DB0(0x10, t, 0x19, 0, speed);
        func_00578DB0(0x1E, t, 0x19, 0, speed);
        func_00578DB0(0x2E, t, 0x19, 0, speed);
        break;
    case 0x13C:
        func_00578DB0(0x1E, t, 0x11, 0, speed);
        break;
    case 0x13D:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1E, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0xA8, t, 4, 0, speed);
        break;
    case 0x13E:
        sound = step.v[(s8)big];
        func_00578DB0(0x66, t, sound, 0, speed);
        func_00578DB0(0x80, t, sound, 0, speed);
        break;
    case 0x13F:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1E, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0xAA, t, 4, 0, speed);
        break;
    case 0x140:
        sound = step.v[(s8)big];
        func_00578DB0(0x5C, t, sound, 0, speed);
        func_00578DB0(0x7A, t, sound, 0, speed);
        break;
    case 0x143:
        sound = land.v[(s8)big];
        func_00578DB0(4, t, sound, 0, speed);
        func_00578DB0(0x14, t, sound, 0, speed);
        break;
    case 0x15E:
        sound = land.v[(s8)big];
        func_00578DB0(0xA, t, sound, 0, speed);
        func_00578DB0(0x2E, t, sound, 0, speed);
        break;
    case 0x161:
        func_00578DB0(0x34, t, land.v[(s8)big], 0, speed);
        break;
    case 0x162:
    case 0x165:
        func_00578DB0(0x3C, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        func_00578DB0(0x4A, t, 0x1B, 0, speed);
        break;
    case 0x163:
    case 0x166:
        func_00578DB0(0x2E, t, 0x1C, 0, speed);
        func_00578DB0(0x44, t, 0x1C, 0, speed);
        func_00578DB0(0x68, t, 0x1C, 0, speed);
        func_00578DB0(0xC8, t, 0x1C, 0, speed);
        break;
    case 0x164:
        func_00578DB0(0x28, t, land.v[(s8)big], 0, speed);
        break;
    }
}

/* Kind 0x1E. */
void func_005F3950(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x6E:
        func_00578DB0(4, t, 0, 2, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        func_00578DB0(6, t, 0, 2, speed);
        func_00578DB0(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(4, t, 8, 0, speed);
        func_00578DB0(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        func_00578DB0(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        func_00578DB0(6, t, 2, 2, speed);
        break;
    case 0x130:
        func_00578DB0(6, t, 7, 2, speed);
        break;
    case 0x132:
        func_00578DB0(6, t, 7, 2, speed);
        break;
    case 0x133:
        func_00578DB0(0, t, 5, 2, speed);
        break;
    case 0x134:
        func_00578DB0(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        func_00578DB0(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        func_00578DB0(0, t, 5, 2, speed);
        break;
    }
}

/* Kind 5. */
void func_00601A10(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x69:
        func_00578DB0(6, t, 8, 2, speed);
        func_00578DB0(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        func_00578DB0(4, t, 1, 0, speed);
        func_00578DB0(0x21, t, 1, 0, speed);
        func_00578DB0(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        func_00578DB0(4, t, 1, 0, speed);
        func_00578DB0(0xE, t, 1, 0, speed);
        func_00578DB0(0x1C, t, 1, 0, speed);
        func_00578DB0(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        func_00578DB0(0, t, 0, 0, speed);
        break;
    case 0xFC:
        func_00578DB0(4, t, 0, 0, speed);
        break;
    case 0xFD:
        func_00578DB0(0xA, t, 1, 0, speed);
        func_00578DB0(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        func_00578DB0(0, t, 6, 0, speed);
        break;
    case 0x130:
        func_00578DB0(2, t, 4, 0, speed);
        break;
    case 0x132:
        func_00578DB0(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        func_00578DB0(2, t, 0xA, 0, speed);
        func_00578DB0(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        func_00578DB0(4, t, 1, 0, speed);
        func_00578DB0(0x1E, t, 1, 0, speed);
        break;
    }
}

/* Kind 2. */
#ifndef VERSION_F2
void func_0061F210(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x64:
        func_00578DB0(0x16, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        func_00578DB0(0x32, t, 0, 0, speed);
        func_00578DB0(0x7C, t, 0, 0, speed);
        func_00578DB0(0x8E, t, 0, 0, speed);
        func_00578DB0(0xB6, t, 0, 0, speed);
        func_00578DB0(0xD0, t, 0, 0, speed);
        break;
    case 0x69:
        func_00578DB0(0x2E, t, 0xC, 0, speed);
        break;
    case 0x6A:
        func_00578DB0(0x24, t, 9, 2, speed);
        func_00578DB0(0x3E, t, 9, 2, speed);
        func_00578DB0(0x56, t, 9, 2, speed);
        func_00578DB0(0x72, t, 9, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x36, t, 0, 0, speed);
        func_00578DB0(0x5A, t, 0, 0, speed);
        func_00578DB0(0x76, t, 0, 0, speed);
        func_00578DB0(0x96, t, 0, 0, speed);
        func_00578DB0(0x46, t, 2, 2, speed);
        break;
    case 0xC9:
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x32, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        func_00578DB0(0x5A, t, 0, 0, speed);
        func_00578DB0(0x74, t, 0, 0, speed);
        func_00578DB0(0x56, t, 2, 2, speed);
        break;
    case 0xCA:
        func_00578DB0(0x1A, t, 1, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0xA, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        func_00578DB0(0x30, t, 0, 0, speed);
        func_00578DB0(0x5A, t, 0, 0, speed);
        func_00578DB0(0x6E, t, 0, 0, speed);
        break;
    case 0xCC:
        func_00578DB0(0x22, t, 0, 0, speed);
        func_00578DB0(0x24, t, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        break;
    case 0xCF:
        func_00578DB0(0x28, t, 1, 0, speed);
        break;
    case 0xD5:
        func_00578DB0(0xC, t, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        func_00578DB0(0x1E, t, 1, 0, speed);
        break;
    case 0xD9:
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x30, t, 0, 0, speed);
        func_00578DB0(0x54, t, 0, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(0xC, t, 8, 0, speed);
        break;
    case 0x12D:
        func_00578DB0(0xE, t, 0, 0, speed);
        func_00578DB0(0x12, t, 1, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        break;
    case 0x130:
        func_00578DB0(0x30, t, 0x10, 0, speed);
        func_00578DB0(0x48, t, 0x10, 0, speed);
        func_00578DB0(0x66, t, 0x10, 0, speed);
        break;
    case 0x131:
        func_00578DB0(0x5A, t, 0x10, 0, speed);
        break;
    case 0x134:
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        break;
    case 0x135:
        func_00578DB0(0x14, t, 1, 0, speed);
        func_00578DB0(0x20, t, 1, 0, speed);
        break;
    case 0x136:
        func_00578DB0(0x4E, t, 0xF, 0, speed);
        func_00578DB0(0x78, t, 0xF, 0, speed);
        break;
    case 0x193:
        func_00578DB0(0x22, t, 4, 0, speed);
        func_00578DB0(0x30, t, 4, 0, speed);
        break;
    case 0x194:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        break;
    case 0x195:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0xE, t, 0, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        func_00578DB0(0x28, t, 4, 0, speed);
        break;
    case 0x197:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(0x28, t, 4, 0, speed);
        break;
    case 0x19A:
        func_00578DB0(0x48, t, 4, 0, speed);
        break;
    case 0x19D:
        func_00578DB0(0x1E, t, 4, 0, speed);
        func_00578DB0(0x2C, t, 4, 0, speed);
        break;
    case 0x19E:
        func_00578DB0(0x1E, t, 4, 0, speed);
        break;
    case 0x19F:
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0x54, t, 4, 0, speed);
        func_00578DB0(0x68, t, 4, 0, speed);
        func_00578DB0(0x74, t, 4, 0, speed);
        break;
    case 0x1A0:
        func_00578DB0(0x1E, t, 4, 0, speed);
        func_00578DB0(0x36, t, 4, 0, speed);
        func_00578DB0(0x9E, t, 0, 0, speed);
        func_00578DB0(0xA8, t, 0, 0, speed);
        break;
    case 0xD0:
    case 0xD3:
        func_00578DB0(0x32, t, 1, 0, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0061F210(Thing *t, f32 speed) {
    switch (((u16)t->layers[0].frame)) {
    case 0x64:
        func_00578DB0(0x16, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        func_00578DB0(0x32, t, 0, 0, speed);
        func_00578DB0(0x7C, t, 0, 0, speed);
        func_00578DB0(0x8E, t, 0, 0, speed);
        func_00578DB0(0xB6, t, 0, 0, speed);
        func_00578DB0(0xD0, t, 0, 0, speed);
        break;
    case 0x69:
        func_00578DB0(0x2E, t, 0xC, 0, speed);
        break;
    case 0x6A:
        func_00578DB0(0x24, t, 9, 2, speed);
        func_00578DB0(0x3E, t, 9, 2, speed);
        func_00578DB0(0x56, t, 9, 2, speed);
        func_00578DB0(0x72, t, 9, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x36, t, 0, 0, speed);
        func_00578DB0(0x5A, t, 0, 0, speed);
        func_00578DB0(0x76, t, 0, 0, speed);
        func_00578DB0(0x96, t, 0, 0, speed);
        func_00578DB0(0x46, t, 2, 2, speed);
        break;
    case 0xC9:
        func_00578DB0(0x1C, t, 0, 0, speed);
        func_00578DB0(0x32, t, 0, 0, speed);
        func_00578DB0(0x40, t, 0, 0, speed);
        func_00578DB0(0x5A, t, 0, 0, speed);
        func_00578DB0(0x74, t, 0, 0, speed);
        func_00578DB0(0x56, t, 2, 2, speed);
        break;
    case 0xCA:
        func_00578DB0(0x1A, t, 1, 0, speed);
        break;
    case 0xCC:
        func_00578DB0(0x22, t, 0, 0, speed);
        func_00578DB0(0x24, t, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(8, t, 0, 0, speed);
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x1A, t, 0, 0, speed);
        break;
    case 0xD5:
        func_00578DB0(0xC, t, 0, 0, speed);
        break;
    case 0xD7:
    case 0xD6:
        func_00578DB0(0x1E, t, 1, 0, speed);
        break;
    case 0xD9:
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x30, t, 0, 0, speed);
        func_00578DB0(0x54, t, 0, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(0xC, t, 8, 0, speed);
        break;
    case 0x12D:
        func_00578DB0(0xE, t, 0, 0, speed);
        func_00578DB0(0x12, t, 1, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        break;
    case 0x135:
        func_00578DB0(6, t, 8, 0, speed);
        func_00578DB0(0x14, t, 1, 0, speed);
        func_00578DB0(0x20, t, 1, 0, speed);
        break;
    case 0x136:
        func_00578DB0(0x16, t, 0, 0, speed);
        func_00578DB0(0x4E, t, 0xF, 0, speed);
        func_00578DB0(0x78, t, 0xF, 0, speed);
        break;
    case 0x193:
        func_00578DB0(0x22, t, 4, 0, speed);
        func_00578DB0(0x30, t, 4, 0, speed);
        break;
    case 0x194:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x22, t, 0, 0, speed);
        break;
    case 0x195:
        func_00578DB0(4, t, 0, 0, speed);
        func_00578DB0(0xE, t, 0, 0, speed);
        func_00578DB0(0x18, t, 0, 0, speed);
        func_00578DB0(0x28, t, 4, 0, speed);
        break;
    case 0x197:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(0x28, t, 4, 0, speed);
        break;
    case 0x199:
        func_00578DB0(0x2A, t, 0, 0, speed);
        func_00578DB0(0x62, t, 0, 0, speed);
        func_00578DB0(0x68, t, 0, 0, speed);
        func_00578DB0(0x7E, t, 0, 0, speed);
        break;
    case 0x19A:
        func_00578DB0(0x48, t, 4, 0, speed);
        break;
    case 0x19D:
        func_00578DB0(0x1E, t, 4, 0, speed);
        func_00578DB0(0x2C, t, 4, 0, speed);
        break;
    case 0x19F:
        func_00578DB0(0xC, t, 0, 0, speed);
        func_00578DB0(0x14, t, 0, 0, speed);
        func_00578DB0(0x2E, t, 0, 0, speed);
        func_00578DB0(0x54, t, 4, 0, speed);
        func_00578DB0(0x68, t, 4, 0, speed);
        func_00578DB0(0x74, t, 4, 0, speed);
        break;
    case 0x1A1:
        func_00578DB0(0x10, t, 0, 0, speed);
        func_00578DB0(0x36, t, 0, 0, speed);
        func_00578DB0(0x48, t, 0, 0, speed);
        func_00578DB0(0x6C, t, 4, 0, speed);
        func_00578DB0(0x80, t, 4, 0, speed);
        func_00578DB0(0x8E, t, 4, 0, speed);
        break;
    case 0x1A2:
        func_00578DB0(0xA, t, 8, 0, speed);
        func_00578DB0(0x24, t, 0, 0, speed);
        func_00578DB0(0x36, t, 0, 0, speed);
        func_00578DB0(0x3C, t, 0, 0, speed);
        break;
    case 0x1A3:
        func_00578DB0(0x24, t, 1, 0, speed);
        func_00578DB0(0x2A, t, 1, 0, speed);
        func_00578DB0(0x3E, t, 0, 0, speed);
        func_00578DB0(0x4A, t, 0, 0, speed);
        func_00578DB0(0x54, t, 0, 0, speed);
        break;
    }
}
#endif

/* Kind 0. */
#ifndef VERSION_F2
void func_0061FBC0(Thing *t, f32 speed) {
    s16 temp_a0;
    switch (MOTION(t)) {
    case 0x64:
    case 0x65:
        temp_a0 = t->unk520;
        if ((temp_a0 == 0) || (temp_a0 == 1)) {
            func_00578DB0(0x5A, t, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        func_00578DB0(0x70, t, 8, 2, speed);
        break;
    case 0x96:
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x5C, t, 0, 2, speed);
        func_00578DB0(0x74, t, 0, 2, speed);
        break;
    case 0x97:
        func_00578DB0(0xC, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        break;
    case 0x98:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0x99:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        func_00578DB0(0x46, t, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0xE, t, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        func_00578DB0(0x46, t, 0, 2, speed);
        break;
    case 0xCA:
        if (t->unk520 == 0x14) {
            func_00578DB0(2, t, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        func_00578DB0(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        func_00578DB0(0x20, t, 0xC, 0, speed);
        break;
    case 0x134:
        func_00578DB0(6, t, 4, 0, speed);
        break;
    case 0x136:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0xC6, t, 4, 0, speed);
        break;
    case 0x138:
        func_00578DB0(0x14, t, 4, 0, speed);
        break;
    case 0x13A:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0xAE, t, 4, 0, speed);
        break;
    case 0x15E:
        func_00578DB0(0x36, t, 0xD, 0, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0061FBC0(Thing *t, f32 speed) {
    switch (((u16)t->layers[0].frame)) {
    case 0x64:
    case 0x65:
        if ((t->unk520 == 0) || (t->unk520 == 1)) {
            func_00578DB0(0x5A, t, 8, 2, speed);
        }
        break;
    case 0x68:
    case 0x67:
        func_00578DB0(0x70, t, 8, 2, speed);
        break;
    case 0x96:
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x5C, t, 0, 2, speed);
        func_00578DB0(0x74, t, 0, 2, speed);
        break;
    case 0x97:
        func_00578DB0(0xC, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        break;
    case 0x98:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0x99:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        func_00578DB0(0x46, t, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        break;
    case 0x9D:
    case 0x9C:
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0xE, t, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        break;
    case 0xA1:
    case 0xA0:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        func_00578DB0(0x46, t, 0, 2, speed);
        break;
    case 0xCA:
        if (t->unk520 == 0x14) {
            func_00578DB0(2, t, 2, 0, speed);
        }
        break;
    case 0xFB:
    case 0xFA:
        func_00578DB0(6, t, 0xA, 0, speed);
        break;
    case 0xFD:
    case 0xFC:
        func_00578DB0(0x20, t, 0xC, 0, speed);
        break;
    case 0x134:
        func_00578DB0(6, t, 4, 0, speed);
        break;
    case 0x135:
        func_00578DB0(0x3A, t, 2, 0, speed);
        break;
    case 0x136:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0xC6, t, 4, 0, speed);
        break;
    case 0x138:
        func_00578DB0(0x14, t, 4, 0, speed);
        break;
    case 0x13A:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0xAE, t, 4, 0, speed);
        break;
    case 0x15E:
        func_00578DB0(0x36, t, 0xD, 0, speed);
        break;
    }
}
#endif

/* Kind 0x24. */
#ifndef VERSION_F2
void func_0062C340(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x65:
        func_00578DB0(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        func_00578DB0(0x50, t, 0, 2, speed);
        func_00578DB0(0x6A, t, 0, 2, speed);
        func_00578DB0(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x28, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        func_00578DB0(0xE, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        func_00578DB0(0x4A, t, 0, 2, speed);
        func_00578DB0(0x5A, t, 0, 2, speed);
        func_00578DB0(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        func_00578DB0(0x1C, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        func_00578DB0(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        func_00578DB0(0x50, t, 0, 2, speed);
        func_00578DB0(0x6E, t, 0, 2, speed);
        func_00578DB0(0x84, t, 0, 2, speed);
        func_00578DB0(0x98, t, 0, 2, speed);
        func_00578DB0(0xAA, t, 0, 2, speed);
        func_00578DB0(0xBA, t, 0, 2, speed);
        func_00578DB0(0xCE, t, 0, 2, speed);
        func_00578DB0(0xDA, t, 0, 2, speed);
        func_00578DB0(0xE8, t, 0, 2, speed);
        func_00578DB0(0xFC, t, 0, 2, speed);
        func_00578DB0(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        func_00578DB0(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        func_00578DB0(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        func_00578DB0(4, t, 4, 0, speed);
        break;
    case 0x136:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(0x10, t, 8, 2, speed);
        func_00578DB0(0x20, t, 8, 2, speed);
        func_00578DB0(0x2E, t, 8, 2, speed);
        func_00578DB0(0x40, t, 8, 2, speed);
        func_00578DB0(0x62, t, 8, 2, speed);
        func_00578DB0(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        func_00578DB0(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        func_00578DB0(4, t, 2, 0, speed);
        break;
    case 0x163:
        func_00578DB0(0x14, t, 0xC, 0, speed);
        func_00578DB0(0x4A, t, 0xC, 0, speed);
        func_00578DB0(0x64, t, 0xC, 0, speed);
        func_00578DB0(0x78, t, 0xC, 0, speed);
        func_00578DB0(0xA4, t, 0xC, 0, speed);
        func_00578DB0(0xB4, t, 0xC, 0, speed);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062C340(Thing *t, f32 speed) {
    switch (((u16)t->layers[0].frame)) {
    case 0x65:
        func_00578DB0(0x46, t, 8, 2, speed);
        break;
    case 0x96:
    case 0x8C:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        func_00578DB0(0x50, t, 0, 2, speed);
        func_00578DB0(0x6A, t, 0, 2, speed);
        func_00578DB0(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x28, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9D:
    case 0x9C:
        func_00578DB0(0xE, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        func_00578DB0(0x4A, t, 0, 2, speed);
        func_00578DB0(0x5A, t, 0, 2, speed);
        func_00578DB0(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        func_00578DB0(0x1C, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        func_00578DB0(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        func_00578DB0(0x50, t, 0, 2, speed);
        func_00578DB0(0x6E, t, 0, 2, speed);
        func_00578DB0(0x84, t, 0, 2, speed);
        func_00578DB0(0x98, t, 0, 2, speed);
        func_00578DB0(0xAA, t, 0, 2, speed);
        func_00578DB0(0xBA, t, 0, 2, speed);
        func_00578DB0(0xCE, t, 0, 2, speed);
        func_00578DB0(0xDA, t, 0, 2, speed);
        func_00578DB0(0xE8, t, 0, 2, speed);
        func_00578DB0(0xFC, t, 0, 2, speed);
        func_00578DB0(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        func_00578DB0(0x4E, t, 0x10, 0, speed);
        func_00578DB0(0x5E, t, 0x10, 0, speed);
        func_00578DB0(0x70, t, 0x10, 0, speed);
        func_00578DB0(0x86, t, 0x10, 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0x50, t, 0x10, 0, speed);
        func_00578DB0(0x5E, t, 0x10, 0, speed);
        func_00578DB0(0x72, t, 0x10, 0, speed);
        func_00578DB0(0x7C, t, 0x10, 0, speed);
        func_00578DB0(0x86, t, 0x10, 0, speed);
        break;
    case 0xFA:
        func_00578DB0(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        func_00578DB0(4, t, 4, 0, speed);
        func_00578DB0(0x28, t, 8, 2, speed);
        break;
    case 0x136:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(0x96, t, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->hp > 0) {
            func_00578DB0(0x14, t, 8, 2, speed);
            func_00578DB0(0x22, t, 8, 2, speed);
        }
        break;
    case 0x138:
        func_00578DB0(0x32, t, 2, 0, speed);
        break;
    case 0x15E:
        func_00578DB0(0x20, t, 8, 2, speed);
        break;
    case 0x15F:
        func_00578DB0(1, t, 0xE, 0, speed);
        func_00578DB0(0x14, t, 8, 2, speed);
        break;
    case 0x160:
        func_00578DB0(4, t, 2, 0, speed);
        break;
    case 0x161:
    case 0x162:
        func_00578DB0(0xA, t, 8, 2, speed);
        func_00578DB0(0x38, t, 8, 2, speed);
        break;
    case 0x163:
        func_00578DB0(0x14, t, 0xC, 0, speed);
        func_00578DB0(0x32, t, 8, 2, speed);
        func_00578DB0(0x4A, t, 0xC, 0, speed);
        func_00578DB0(0x5A, t, 8, 2, speed);
        func_00578DB0(0x64, t, 0xC, 0, speed);
        func_00578DB0(0x78, t, 0xC, 0, speed);
        func_00578DB0(0x82, t, 8, 2, speed);
        func_00578DB0(0xA4, t, 0xC, 0, speed);
        func_00578DB0(0xAA, t, 8, 2, speed);
        func_00578DB0(0xB4, t, 0xC, 0, speed);
        break;
    case 0x165:
        func_00578DB0(0x18, t, 0xC, 0, speed);
        func_00578DB0(0x42, t, 0xC, 0, speed);
        func_00578DB0(0x9E, t, 0xE, 0, speed);
        break;
    }
}
#endif

/* Kind 0x1D. */
void func_0064B260(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x64:
        if (t->rot[1] & 1) {
            func_00578DB0(0x2C, t, 0x33, 0, speed);
            func_00578DB0(0xC8, t, 0x34, 0, speed);
            break;
        }
        func_00578DB0(0x30, t, 0x33, 0, speed);
        func_00578DB0(0xC8, t, 0x34, 0, speed);
        break;
    case 0x65:
        func_00578E40(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        func_00578DB0(0x32, t, 0x33, 0, speed);
        func_00578DB0(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        func_00578F00(0x18, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x72, t, 0, 0xF, 0x1, speed);
        func_00578F00(0xB8, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x112, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x170, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x1D2, t, 0, 0xF, 0x1, speed);
        break;
    case 0x73:
        func_00578F00(0x5C, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x96, t, 0, 0xF, 0x1, speed);
        break;
    case 0xC8:
        func_00578E40(0xA, t, 0x33, 1, speed);
        func_00578DB0(0x36, t, 0xA, 0, speed);
        func_00579240(0x2C, t, 0, 0x1D, speed);
        func_00579240(0x56, t, 2, 0, speed);
        func_00578DB0(0x64, t, 9, 0, speed);
        func_00579240(0x6A, t, 0, 0x1E, speed);
        func_00579240(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        func_00578E40(0xA, t, 0x33, 0, speed);
        func_00578DB0(0x36, t, 0xA, 0, speed);
        func_00578F00(0x50, t, 0, 0xF, 0x1, speed);
        func_00578DB0(0x64, t, 9, 0, speed);
        func_00578F00(0x94, t, 0, 0xF, 0x1, speed);
        func_00578DB0(0xB4, t, 0xA, 0, speed);
        func_00578F00(0xDA, t, 0, 0xF, 0x1, speed);
        func_00578F00(0x116, t, 0, 0xF, 0x1, speed);
        func_00579240(0x2A, t, 0, 0x1D, speed);
        func_00579240(0x48, t, 2, 0, speed);
        func_00579240(0x68, t, 0, 0x1E, speed);
        func_00579240(0x80, t, 2, 0, speed);
        func_00579240(0xB2, t, 0, 0x1D, speed);
        func_00579240(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (FIELD(t, u8, 0x148) == 2) {
            func_00578E40(4, t, 0x32, 0, speed);
        } else {
            func_00578E40(4, t, 0x30, 1, speed);
        }
        func_00578F00(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (FIELD(t, u8, 0x148) == 2) {
            func_00578E40(4, t, 0x32, 0, speed);
        } else {
            func_00578E40(4, t, 0x30, 1, speed);
        }
        func_00578F00(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
    case 0x13E:
        if (FIELD(t, u8, 0x148) == 2) {
            func_00578E40(4, t, 0x32, 0, speed);
        } else {
            func_00578E40(4, t, 0x30, 1, speed);
        }
        func_00578F00(0x50, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Kind 0x12. */
void func_0064B830(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x68:
        func_00578DB0(0, t, 8, 2, speed);
        func_00578DB0(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        func_00578DB0(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        func_00578DB0(0x50, t, 0, 2, speed);
        func_00578DB0(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        func_00578DB0(6, t, 0, 2, speed);
        func_00578DB0(0xC, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        func_00578DB0(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        func_00578DB0(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
    case 0xA9:
        func_00578DB0(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        func_00578DB0(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
    case 0xAD:
        func_00578DB0(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        func_00578DB0(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x18, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x2E, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x2E, t, 0, 2, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        func_00578DB0(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        func_00578DB0(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        func_00578DB0(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        func_00578DB0(4, t, 4, 0, speed);
        break;
    case 0x137:
        func_00578DB0(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        func_00578DB0(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        func_00578DB0(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        func_00578DB0(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        func_00578DB0(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        func_00578DB0(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        func_00578DB0(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        func_00578DB0(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        func_00578DB0(0, t, 0xA, 0, speed);
        break;
    }
}

/* Kind 0x13. */
void func_0068F0D0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x66:
        if (t->act[1] == 6) {
            func_00578FA0(0x4E, t, 4, 0, 0x10, speed);
        }
        func_00578E40(8, t, 0, 1, speed);
        func_00578DB0(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        func_00578E40(8, t, 0, 1, speed);
        break;
    case 0x6E:
        func_00578E40(0x82, t, 0, 1, speed);
        func_00578E40(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        func_00578E40(0x24, t, 0, 1, speed);
        func_00578E40(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        func_00578E40(4, t, 0, 1, speed);
        func_00578E40(0x30, t, 0, 1, speed);
        func_00578E40(0x40, t, 9, 0, speed);
        func_00578E40(0x4C, t, 0, 1, speed);
        func_00578FA0(0x42, t, 4, 0, 0x10, speed);
        func_00578FA0(0x48, t, 4, 0, 0x10, speed);
        func_00578FA0(0x4E, t, 4, 0, 0x10, speed);
        func_00579240(0x44, t, 0, 0x46, speed);
        func_00578E40(0x72, t, 0, 1, speed);
        func_00578E40(0x86, t, 0, 1, speed);
        func_00578E40(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        func_00579240(0x12, t, 0, 0x8A, speed);
        func_00578E40(0x14, t, 0, 1, speed);
        func_00578FA0(0x14, t, 1, 0, 0x11, speed);
        func_00578DB0(0x1E, t, 2, 0, speed);
        func_00578E40(0x54, t, 0, 1, speed);
        func_00579240(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        func_00578DB0(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->act[0] == 3) {
            func_00578DB0(0xA, t, 6, 0, speed);
        }
        func_00578E40(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        func_00578E40(0xC, t, 0, 1, speed);
        func_00578E40(0x3C, t, 0, 1, speed);
        func_00578DB0(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        func_00578DB0(0xE, t, 0xA, 0, speed);
        func_00578DB0(0x4A, t, 0xA, 0, speed);
        func_00578DB0(0x90, t, 0xA, 0, speed);
        func_00578DB0(0xDE, t, 0xA, 0, speed);
        func_00578DB0(0xA, t, 0x10, 0, speed);
        func_00578E40(0x3E, t, 0, 1, speed);
        func_00578E40(0x78, t, 0, 1, speed);
        func_00578E40(0x9E, t, 0, 1, speed);
        func_00578E40(0xEC, t, 0, 1, speed);
        func_00578E40(0x11C, t, 0, 1, speed);
        func_00578E40(0x152, t, 0, 1, speed);
        func_00578DB0(0x172, t, 0xF, 0, speed);
        func_00578FA0(0x172, t, 0, 0, 0x11, speed);
        break;
    }
}

/* Kind 7. */
void func_006A17B0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x64:
        func_00578DB0(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(2, t, 0, 2, speed);
        func_00578DB0(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x32, t, 0, 2, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x34, t, 0, 2, speed);
        func_00578DB0(0x46, t, 0, 2, speed);
        func_00578DB0(0x52, t, 0, 2, speed);
        func_00578DB0(0x6C, t, 0, 2, speed);
        func_00578DB0(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        func_00578DB0(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        func_00578DB0(0x10, t, 0, 2, speed);
        func_00578DB0(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        func_00578DB0(0x10, t, 5, 0, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x7E, t, 3, 0, speed);
        func_00578DB0(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        func_00578DB0(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        func_00578DB0(0x14, t, 3, 0, speed);
        func_00578DB0(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        func_00578DB0(0x16, t, 0, 2, speed);
        func_00578DB0(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        func_00578DB0(0x16, t, 4, 0, speed);
        func_00578DB0(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        func_00578DB0(0, t, 2, 0, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x32, t, 0, 2, speed);
        func_00578DB0(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        func_00578DB0(0x36, t, 2, 0, speed);
        func_00578DB0(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        func_00578DB0(0x20, t, 0, 2, speed);
        func_00578DB0(0x60, t, 0, 2, speed);
        func_00578DB0(0x76, t, 0, 2, speed);
        func_00578DB0(0xB2, t, 4, 0, speed);
        func_00578DB0(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        func_00578DB0(0, t, 7, 0, speed);
        func_00578DB0(0x16, t, 6, 0, speed);
        func_00578DB0(0x16, t, 0xB, 0, speed);
        func_00578DB0(0x22, t, 6, 0, speed);
        func_00578DB0(0x22, t, 0xB, 0, speed);
        func_00578DB0(0x2C, t, 6, 0, speed);
        func_00578DB0(0x2C, t, 0xB, 0, speed);
        func_00578DB0(0x38, t, 6, 0, speed);
        func_00578DB0(0x38, t, 0xB, 0, speed);
        func_00578DB0(0x4C, t, 6, 0, speed);
        func_00578DB0(0x4C, t, 0xB, 0, speed);
        func_00578DB0(0x5E, t, 6, 0, speed);
        func_00578DB0(0x5E, t, 0xB, 0, speed);
        func_00578DB0(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        func_00578DB0(8, t, 4, 0, speed);
        func_00578DB0(0x20, t, 4, 0, speed);
        break;
    }
}

/* Kind 0x2B. */
void func_006C5480(Thing *t, f32 speed) {
    if (FIELD(t, u16, 0xBBA) != 0) {
        func_006D4640(t, speed);
        return;
    }
    switch (MOTION(t)) {
    case 0x65:
        switch (t->act[0]) {
        case 9:
            func_00579240(0x14, t, 0, 0x87, speed);
            func_00579240(0x16, t, 2, 0, speed);
            func_00578E40(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        func_00578E40(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        func_00578E40(0x2A, t, 0, 1, speed);
        func_00578E40(0x58, t, 0, 1, speed);
        func_00578E40(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        func_00578E40(0x18, t, 0, 1, speed);
        func_00578E40(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->act[0]) {
        case 9:
            func_00579240(0x14, t, 0, 0x87, speed);
            func_00578E40(0x16, t, 7, 0, speed);
            break;
        case 8:
            func_00579240(0x14, t, 0, 0x87, speed);
            /* fallthrough */
        default:
            func_00579240(0x14, t, 0, 0x6E, speed);
            func_00578E40(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0xCD:
        break;
    case 0x12C:
        func_00578E40(4, t, 0x33, 1, speed);
        func_00579240(0x20, t, 0, 0x6C, speed);
        func_00578E40(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        func_00578E40(4, t, 0x33, 1, speed);
        func_00578E40(0x9A, t, 8, 0, speed);
        func_00579240(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        func_00578E40(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        func_00579240(0, t, 2, 0, speed);
        func_00578E40(0, t, 0, 1, speed);
        break;
    case 0x138:
        func_00579240(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        func_00578E40(4, t, 0x33, 1, speed);
        func_00579240(0x18, t, 0, 0x82, speed);
        func_00578E40(0x1E, t, 7, 0, speed);
        break;
    case 0x190:
        func_00578E40(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        func_00578E40(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        func_00578E40(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        func_00578E40(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        func_00578E40(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        func_00578E40(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        func_00578E40(0, t, 0x32, 0, speed);
        func_00578E40(0x4A, t, 5, 0, speed);
        func_00578E40(0xC2, t, 4, 0, speed);
        /* fallthrough */
        break;
    }
}

/* (kind 0x2B with 0xBBA set) */
void func_006D4640(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0xD2:
        func_00578E40(0x38, t, 0, 1, speed);
        func_00578E40(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        func_00578E40(0x18, t, 0, 1, speed);
        func_00578E40(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        func_00579240(0x14, t, 0, 0x6E, speed);
        func_00578E40(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        func_00578E40(0x24, t, 3, 0, speed);
        func_00579240(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        func_00578E40(0, t, 2, 0, speed);
        func_00579240(8, t, 2, 0, speed);
        break;
    case 0x140:
        func_00578E40(0, t, 0x33, 1, speed);
        func_00579240(0x32, t, 0, 0x7A, speed);
        func_00579240(0x32, t, 0, 0x7E, speed);
        func_00578E40(0x38, t, 8, 0, speed);
        func_00578E40(0x46, t, 0, 1, speed);
        func_00579240(0x48, t, 2, 0, speed);
        func_00579240(0x5E, t, 0, 0x7A, speed);
        func_00579240(0x5E, t, 0, 0x7E, speed);
        func_00578E40(0x6C, t, 8, 0, speed);
        func_00578E40(0x70, t, 0, 1, speed);
        func_00579240(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        func_00578E40(0, t, 0x33, 1, speed);
        func_00578E40(0x2E, t, 8, 0, speed);
        func_00579240(0x5E, t, 0, 0x7C, speed);
        func_00578E40(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        func_00578E40(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        func_00578E40(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        func_00578E40(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        func_00578E40(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        func_00578E40(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        func_00578E40(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        func_00578E40(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        func_00578E40(0, t, 0x32, 0, speed);
        func_00578E40(0x4A, t, 5, 0, speed);
        func_00578E40(0xFE, t, 4, 0, speed);
        break;
    }
}

/* (0x37: the leeches, leech.c) In water (0x188) or not. */
void func_005EA8B0(Thing *t, f32 speed);
#ifdef NON_MATCHING   /* first draft */
void func_005EA8B0(Thing *t, f32 speed) {
    SoundPair step = D_0023AC08;
    SoundPair land = D_0023AC10;
    SoundPair fall = D_0023AC18;
    s8 wet = FIELD(t, s8, 0x188);
    s8 range = wet == 1 ? 0 : 2;
    s32 sound;

    switch (MOTION(t)) {
    case 0x96:
        sound = step.v[wet];
        func_00578DB0(0x5A, t, sound, range, speed);
        func_00578DB0(0xAA, t, sound, range, speed);
        break;
    case 0x97:
        sound = step.v[wet];
        func_00578DB0(0x14, t, sound, range, speed);
        func_00578DB0(0x46, t, sound, range, speed);
        break;
    case 0x98:
    case 0x99:
        func_00578DB0(0, t, step.v[wet], range, speed);
        break;
    case 0x9A:
        sound = step.v[wet];
        func_00578DB0(8, t, sound, range, speed);
        func_00578DB0(0x46, t, sound, range, speed);
        func_00578DB0(0x82, t, 4, 0, speed);
        break;
    case 0x9C:
        func_00578DB0(0xC, t, land.v[wet], 0, speed);
        break;
    case 0xC8:
        func_00578DB0(0xC, t, step.v[wet], range, speed);
        break;
    case 0xC9:
        func_00578DB0(0x1E, t, 0xB, 0, speed);
        break;
    case 0xCA:
        func_00578DB0(0xC, t, land.v[wet], 0, speed);
        break;
    case 0xCB:
        func_00578DB0(0x22, t, step.v[wet], range, speed);
        break;
    case 0xCC:
        func_00578DB0(0, t, fall.v[wet], 0, speed);
        func_00578DB0(0x36, t, land.v[wet], 0, speed);
        break;
    case 0xFA:
    case 0xFB:
        func_00578DB0(0x36, t, 7, 0, speed);
        break;
    case 0xFD:
        sound = land.v[wet];
        func_00578DB0(0x10, t, sound, 0, speed);
        func_00578DB0(0x1E, t, sound, 0, speed);
        break;
    }
}
#endif

/* (0x14: enemy kind 1) */
void func_005EAC60(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x64:
        func_00578DB0(0x32, t, 8, 2, speed);
        func_00578DB0(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        func_00578DB0(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        func_00578DB0(0, t, 5, 0, speed);
        break;
    case 0xFD:
        func_00578DB0(0x28, t, 0xA, 0, speed);
        func_00578DB0(0x2E, t, 0xA, 0, speed);
        func_00578DB0(0x38, t, 0xA, 0, speed);
        func_00578DB0(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        func_00578DB0(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        func_00578DB0(2, t, 4, 0, speed);
        func_00578DB0(0x12, t, 4, 0, speed);
        func_00578DB0(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        func_00578DB0(0, t, 7, 0, speed);
        break;
    case 0x135:
        func_00578DB0(8, t, 0, 3, speed);
        func_00578DB0(0x1C, t, 0, 3, speed);
        func_00578DB0(0x32, t, 0, 3, speed);
        func_00578DB0(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        func_00578DB0(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        func_00578DB0(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        func_00578DB0(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* 0x1A: the sharks (shark.c). */
void func_0069BDC0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x64:
        func_00578DB0(4, t, 0, 2, speed);
        func_00578DB0(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        func_00578DB0(8, t, 0, 2, speed);
        break;
    case 0xC8:
        func_00579240(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        func_00578DB0(4, t, 3, 2, speed);
        func_00578DB0(0x54, t, 4, 2, speed);
        func_00578DB0(0x58, t, 0xB, 0, speed);
        func_00578DB0(0x6A, t, 2, 0, speed);
        func_00578DB0(0x78, t, 4, 2, speed);
        func_00578DB0(0xAA, t, 4, 2, speed);
        func_00578DB0(0xD8, t, 0xB, 0, speed);
        func_00579240(0x60, t, 0, 0x55, speed);
        func_00578FA0(0x6E, t, 3, 0, 0x4, speed);
        func_00578FA0(0x8C, t, 3, 0, 0x4, speed);
        func_00578FA0(0xB4, t, 3, 0, 0x4, speed);
        break;
    case 0xD2:
        func_00578DB0(0xA, t, 3, 0, speed);
        func_00578FA0(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        func_00578DB0(0x1A, t, 3, 0, speed);
        func_00578DB0(0x1E, t, 4, 2, speed);
        func_00578DB0(0x36, t, 0xB, 0, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        func_00578DB0(0x4A, t, 0, 2, speed);
        func_00578DB0(0x52, t, 0, 2, speed);
        func_00578DB0(0x5C, t, 0, 2, speed);
        func_00579240(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        func_00578DB0(0x28, t, 3, 0, speed);
        func_00578DB0(0x4C, t, 9, 0, speed);
        func_00578DB0(0x6E, t, 9, 0, speed);
        func_00578DB0(0x90, t, 0xB, 0, speed);
        func_00578FA0(0x1E, t, 2, 0, 0xE, speed);
        func_00578FA0(0x3C, t, 2, 0, 0xE, speed);
        func_00578FA0(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        func_00578DB0(0x1E, t, 3, 0, speed);
        func_00578DB0(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        func_00578FA0(0x1E, t, 2, 0, 0xE, speed);
        func_00578FA0(0x5A, t, 2, 0, 0xE, speed);
        func_00579240(0x58, t, 0, 0x6B, speed);
        func_00578DB0(0x22, t, 3, 0, speed);
        func_00578DB0(0x30, t, 4, 2, speed);
        func_00578DB0(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        func_00578DB0(2, t, 6, 0, speed);
        break;
    case 0x12D:
        func_00578DB0(4, t, 6, 0, speed);
        break;
    case 0x12E:
        func_00578DB0(8, t, 6, 0, speed);
        break;
    case 0x136:
        func_00578DB0(4, t, 7, 0, speed);
        func_00578DB0(0x1E, t, 0xB, 0, speed);
        func_00578FA0(4, t, 2, 0, 0xE, speed);
        func_00578FA0(6, t, 2, 0, 0x4, speed);
        func_00578FA0(0x1E, t, 2, 0, 0x3, speed);
        func_00578FA0(0x1E, t, 2, 0, 0x4, speed);
        func_00578FA0(0x1E, t, 2, 0, 0x1A, speed);
        func_00578FA0(0x3C, t, 1, 0, 0x3, speed);
        func_00578FA0(0x3C, t, 1, 0, 0x4, speed);
        func_00578FA0(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}

/* 0xA */
void func_0057EE30(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x6E:
        if (D_0048BF60.unk18 & 1) {
            func_00578DB0(0xC, t, 0, 0, speed);
        } else {
            func_00578DB0(0xC, t, 1, 0, speed);
        }
        func_00578E40(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        func_00578DB0(0, t, 2, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        func_00578DB0(2, t, 8, 0, speed);
        func_00578DB0(2, t, 7, 0, speed);
        break;
    case 0x132:
        func_00578DB0(2, t, 8, 0, speed);
        func_00578DB0(2, t, 7, 0, speed);
        break;
    }
}

/* 0x29 */
void func_005AFDF0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0xC8:
        func_00579240(0x36, t, 0, 0x2A, speed);
        break;
    case 0x82:
        if (t->act[0] == 7 || t->act[0] == 8) {
            func_00579240(0x44, t, 0, 0x3D, speed);
        } else {
            func_00579240(0x44, t, 0, 0x2B, speed);
        }
        break;
    }
}

/* 4 */
void func_00692000(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0x66:
        if (t->unk520 != MOTION(t)) {
            t->unk520 = MOTION(t);
            func_00578DB0(0, t, 2, 3, speed);
        }
        func_00578DB0(0xC, t, 0, 2, speed);
        break;
    }
}

/* 6 */
void func_006999A0(Thing *t, f32 speed) {
    switch (MOTION(t)) {
    case 0xA0:
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x26, t, 0, 2, speed);
        func_00578DB0(0x30, t, 0, 2, speed);
        func_00578DB0(0x38, t, 0, 2, speed);
        func_00578DB0(0x40, t, 0, 2, speed);
        func_00578DB0(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0x14, t, 0, 2, speed);
        func_00578DB0(0x1C, t, 0, 2, speed);
        func_00578DB0(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        func_00578DB0(2, t, 0, 2, speed);
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        func_00578DB0(0xE, t, 2, 0, speed);
        func_00578DB0(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        func_00578DB0(2, t, 0, 2, speed);
        func_00578DB0(0xE, t, 0, 2, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(0x54, t, 0, 2, speed);
        func_00578DB0(0x5C, t, 0, 2, speed);
        func_00578DB0(0x64, t, 0, 2, speed);
        func_00578DB0(0x6C, t, 0, 2, speed);
        func_00578DB0(0x74, t, 0, 2, speed);
        func_00578DB0(0x7C, t, 0, 2, speed);
        func_00578DB0(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        func_00578DB0(2, t, 0, 2, speed);
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        func_00578DB0(2, t, 0, 2, speed);
        func_00578DB0(0xA, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1A, t, 0, 2, speed);
        func_00578DB0(0x22, t, 0, 2, speed);
        func_00578DB0(0x2A, t, 0, 2, speed);
        func_00578DB0(0x32, t, 0, 2, speed);
        func_00578DB0(0x3A, t, 0, 2, speed);
        func_00578DB0(0x42, t, 0, 2, speed);
        func_00578DB0(0x4A, t, 0, 2, speed);
        func_00578DB0(0x52, t, 0, 2, speed);
        func_00578DB0(0x5A, t, 0, 2, speed);
        func_00578DB0(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        func_00578DB0(4, t, 0, 2, speed);
        func_00578DB0(0xC, t, 0, 2, speed);
        func_00578DB0(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        func_00578DB0(2, t, 6, 0, speed);
        func_00578DB0(6, t, 0, 2, speed);
        func_00578DB0(0xE, t, 0, 2, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        func_00578DB0(0x1E, t, 0, 2, speed);
        func_00578DB0(0x26, t, 0, 2, speed);
        func_00578DB0(0x2E, t, 0, 2, speed);
        func_00578DB0(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 2, speed);
        func_00578DB0(0xE, t, 0, 2, speed);
        func_00578DB0(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        func_00578DB0(2, t, 4, 0, speed);
        break;
    case 0x131:
        func_00578DB0(0x2C, t, 2, 0, speed);
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0x12, t, 0, 2, speed);
        func_00578DB0(0x1C, t, 0, 2, speed);
        func_00578DB0(0x24, t, 0, 2, speed);
        func_00578DB0(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        func_00578DB0(2, t, 9, 0, speed);
        func_00578DB0(2, t, 5, 0, speed);
        break;
    case 0x133:
        func_00578DB0(2, t, 7, 0, speed);
        func_00578DB0(6, t, 0, 2, speed);
        func_00578DB0(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (FIELD(t, s16, 0x544) > 0) {
            func_00578DB0(2, t, 6, 0, speed);
        } else {
            func_00578DB0(2, t, 7, 0, speed);
        }
        func_00578DB0(8, t, 0, 2, speed);
        func_00578DB0(0x10, t, 0, 2, speed);
        break;
    }
}

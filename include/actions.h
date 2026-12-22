#ifndef ACTIONS_H
#define ACTIONS_H

/* What the characters' actions (act[0] 1, act[1] the action, act[2] its step) keep doing. */

#include "object.h"
#include "options.h"

/* So many frames, or half as many when options.unkC is set. */
#define FRAMES(n) ((D_00306590.unkC != 0) ? (n) / 2 : (n))

/* A motion named directly: which set and entry, and two more numbers (as in charmot.c). */
typedef struct {
    s16 v[4];
} MotRef;

void func_00635920(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
void func_0055C4E0(DrawObjFull *o);
void func_0055C520(DrawObjFull *o);
s8 func_0055C030(DrawObjFull *o, f32 speed);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, MotRef *m);

/* Action k from step a (b: act[3]). */
#define GO_ON_AT(o, k, a, b) \
    do { \
        (o)->act[0] = 1; \
        (o)->act[1] = k; \
        (o)->act[2] = a; \
        (o)->act[3] = b; \
        func_00635920(o); \
    } while (0)

/* ... from its start. */
#define GO_ON(o, k) GO_ON_AT(o, k, 0, 0)

/* Back to standing (action 0, motion 0x2050), over blend frames. */
#define TAKE_STOP_IN(o, blend) \
    do { \
        (o)->unk54F = 0; \
        (o)->unk548 &= ~1; \
        GO_ON_AT(o, 0, 1, 0); \
        func_005A4490(o, 0x2050, 0.0f, blend); \
        func_0055C4E0(o); \
    } while (0)
#define TAKE_STOP(o) TAKE_STOP_IN(o, 10.0f)

/* No movement from the motion this frame. */
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

#endif

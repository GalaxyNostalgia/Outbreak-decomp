#ifndef JOBS_H
#define JOBS_H

#include "options.h"
#include "game.h"
#include "object.h"
#include "job.h"

/* What the scenarios' jobs (jobs23.c, jobs1c.c) share. */

extern DrawObjFull D_00476DD0[8];
extern char *D_0070E280[];

void func_00540CC0(DrawObjFull *o, u8 how);
void func_00586E40(Job *j);

#define US (&D_00476DD0[D_0048BF60.unk1D])

/* A dial of four digits. */
typedef struct {
    s16 at;             /* which digit */
    s16 digit[4];
} Dial;
#define DIAL(j) ((Dial *)(j)->unk12)

#define DIAL_TEXT (D_0070E280[9])

#define DIAL_STARTS(j) \
    DIAL(j)->digit[3] = 0; \
    DIAL(j)->digit[2] = 0; \
    DIAL(j)->digit[1] = 0; \
    DIAL(j)->digit[0] = 0; \
    DIAL(j)->at = 0; \
    func_00586E40(j);

static inline s32 BIT(u32 *bits, u32 n) {
    u32 i = n >> 5;
    s32 b = n & 0x1F;

    return bits[i] & (1 << b);
}

typedef struct {
    u8 on;
    u8 unk1[0x198 - 1];
} CamSet;

extern u8 D_003AEF55[];         /* the camera set looked through, */
extern s16 D_003AEF56[];        /* its shot */
extern CamSet D_003AEF84[];

/* Camera set n is let go. */
#define CAMERA_BACK(n) \
    if (D_003AEF55[0] == (n)) { \
        D_003AEF56[0] = 0; \
        D_003AEF84[D_003AEF55[0]].on = 0; \
    }

/* We stand still, doing `how`. */
#define BUSY(o, how) \
    func_00540CC0(o, how); \
    (o)->unkAD4 = 2;

#endif

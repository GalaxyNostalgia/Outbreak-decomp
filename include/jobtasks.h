#ifndef JOBTASKS_H
#define JOBTASKS_H

#include "common.h"
#include "job.h"
#include "room.h"

/* What the scenarios' jobs share (jobs01.c, jobs5.c): the tasks that move a room's models, the lamps' board, the
   dial. The macros want these functions' prototypes: func_005A79E0, func_005A7A60, func_005A7AB0, func_005436F0,
   func_00551690, func_001B6FD0. */

/* A task (func_00543800's) that moves one of the room's models along a curve. */
typedef struct {
    u8 unk0[4];
    u8 how;             /* 0x04: which curve */
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[2];
    u8 busy;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in its curve */
    s16 go;             /* 0x10 */
    s16 wait;           /* 0x12 */
    u8 unk14[0x28 - 0x14];
    Job *job;           /* 0x28 */
    u8 unk2C[4];
    Mat44 mat;          /* 0x30: the model's */
} RoomTask;

/* A curve: values by frame (-1 ends it). */
typedef struct {
    f32 v;
    s32 frame;
} CurveKey;

#define PART (D_00470090.partMtx)

/* Its model where the room has it, and drawn from here on. */
#define TASK_TAKES(t) \
    (t)->mat = PART[(t)->model]; \
    func_005A79E0((t)->model, &(t)->mat);

/* Curve c's value at the task's frame; goes on to the next (k: its key then). */
#define CURVE_STEP(t, c, k, f) \
    k = &(c)[(t)->key]; \
    f = (k[1].v - k[0].v) * ((t)->frame - k[0].frame) / (k[1].frame - k[0].frame) + k[0].v; \
    (t)->frame++; \
    if ((t)->frame >= k[1].frame) { \
        k++; \
        (t)->key++; \
    }

#define TASK_PLACE(t, dx, dy, dz) \
    (t)->mat.m[3][0] = PART[(t)->model].m[3][0] dx; \
    (t)->mat.m[3][1] = PART[(t)->model].m[3][1] dy; \
    (t)->mat.m[3][2] = PART[(t)->model].m[3][2] dz; \
    (t)->mat.m[3][3] = PART[(t)->model].m[3][3];

/* The model stays where the task has it. */
#define TASK_ENDS(t) \
    func_005A7A60((t)->model); \
    PART[(t)->model] = (t)->mat; \
    func_005436F0(t);

/* The sixteen lamps of the switchboard (room models' colours 3 to 18), a bit each: lit all of them opens it.
   Pressing one turns it and its neighbours. */
typedef struct {
    u16 start[8];       /* 0x00: how they are at first, by options.unkBA */
    u16 turns[16];      /* 0x10: which ones a lamp turns */
    u8 at[4][4];        /* 0x30: the lamps' places */
    u16 unk40;
    u16 lit;            /* 0x42 */
    u16 before;         /* 0x44: as they were */
    u16 mask;           /* 0x46: what the chosen one turns */
    u16 mask0;          /* 0x48 */
    u8 unk4A[2];
    s32 model;          /* 0x4C: the cursor */
    s32 part;           /* 0x50 */
    u16 timer;          /* 0x54 */
} Lamps;
#define L ((Lamps *)j->args)
#define LAMP_X (((s8 *)j->unk9)[0])
#define LAMP_Y (((s8 *)j->unk9)[1])
#define LAMPS_MTX ((Mat44 *)j->unk20)
#define OFF 0x88888888
#define ON 0xFFFFFFFF
#define LAMP_CHOSEN L->mask = L->turns[L->at[LAMP_Y][LAMP_X]];

/* The board goes dark: it is over in 60 ticks. */
#define LAMPS_DARK \
    j->step = 8; \
    func_005A7AB0(1, OFF); \
    func_005A7AB0(2, ON); \
    L->timer = 60; \
    func_001B6FD0(NULL, 0x9E);

/* Room model n is the cursor's, drawn from the job's matrix. */
#define CURSOR_TAKES(part_, model_) \
    part_ = func_00551690(model_); \
    *LAMPS_MTX = PART[part_]; \
    func_005A79E0(part_, LAMPS_MTX);

/* A dial of ten places: three numbers in a row. */
typedef struct {
    u8 unk0[0x10];
    s16 codes[8][3];    /* 0x10: two for each of the scene's bits 32 to 35 */
    s16 code[3];        /* 0x40: this game's */
    u16 n;              /* 0x46: numbers dialled */
    u8 at;              /* 0x48: where it points */
    u8 right;           /* 0x49: how many were right */
    u16 timer;          /* 0x4A */
    s32 part;           /* 0x4C: its room model */
} Knob;
#define K ((Knob *)j->args)
#define KNOB_CODE(i, a, b, c) K->codes[i][0] = a; K->codes[i][1] = b; K->codes[i][2] = c;

#endif

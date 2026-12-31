#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "pad.h"
#include "job.h"
#include "actions.h"
#include "room.h"
#include "zone.h"
#include "jobs.h"

/* GAME.BIN: the jobs that ask us something about what we're looking at, with two answers side by side
   (the text of kind 4 and 5 below; D_006D67A0 lists the jobs by kind). */

/* (D_0070E280: the two answers' texts: colour (byte 2), then the words) */
extern Ctrl D_003063E0;         /* player 1's pad with repeat */
extern u8 D_0048AEA9[];         /* how many special items we have */
extern u16 D_0048BE02[];        /* which */
extern char D_00709CB0[];

/* The answers' frame, drawn once a frame while its flag is set (scriptops.c func_0058A880). */
typedef struct {
    s32 unk0;
    Job *j;
    void (*fn)(Job *j);
} JobHook;
extern JobHook D_00387650[];

int sprintf(char *buf, const char *fmt, ...);
void func_001B3720(s32 rank, s32 x, s32 y, s32 timer, s32 size, char *text);
void func_001B6E80(s32 id, s32 bank);
char *func_001C0020(s32 id);
s32 *func_001C0040(s32 id);
void func_00540140(s32 id, s32 kind, s32 wait, s32 timer, s32 rank);
void func_00540970(u32 n);
void func_00540CC0(DrawObjFull *o, u8 how);
void func_00588E30(Job *j);
void func_0058A880(s32 a, Job *j, void (*fn)(Job *j));
void func_0058E7B0(void);
void func_0058EB70(u8 a, u16 b);
char *func_006AB9D0(s32 id);
void func_006AE420(s32 what, u8 player);

/* An outline (corners x0, y0, x1, y1, then the colour) (mapdata.c MapRect2D). */
typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 color;
} Outline;
s32 func_001AAE10(Outline *r);

/* Message id for timer frames. */
void func_005400C0(s32 id, s32 timer, s32 rank) {
    func_00540140(id, 2, 0, timer, rank);
}

/* A frame round w by h letters (24 dots each) at x, y. */
void func_005750B0(s16 x, s16 y, s16 w, s16 h, u32 color) {
    Outline r;

    r.x0 = x - 3;
    r.y0 = y - 1;
    r.x1 = x + w * 24 + 5;
    r.y1 = y + h * 24 + 3;
    r.color = color;
#ifdef PLATFORM_PC
    pc_text_point(&r.x0, &r.y0);
    pc_text_point(&r.x1, &r.y1);
#endif
    func_001AAE10(&r);
}

/* The frame round the answer picked. */
void func_00575030(Job *j) {
    if (D_00387650[0].j != NULL && D_00387650[0].unk0 != 0) {
        if (D_00387650[0].j->wait == 0) {
            func_005750B0(0x188, 0x198, 2, 1, 0xC0C00000);
        } else {
            func_005750B0(0x1D0, 0x198, 3, 1, 0xC0C00000);
        }
        D_00387650[0].unk0 = 0;
    }
}

/* The two answers, for timer frames. */
void func_00574E70(s32 timer) {
    func_001B3720(0, 0x188, 0x198, (u16)timer, 0x18, D_0070E280[0]);
    func_001B3720(0, 0x1D0, 0x198, (u16)timer, 0x18, D_0070E280[1]);
}

/* Starts asking, with answer first picked. */
void func_00574ED0(Job *j, s8 first) {
    j->wait = first;
    j->timer = 0xF;
    D_0070E280[first][2] = 0x37;
    D_0070E280[first ^ 1][2] = 0x37;
    func_0058A880(0, j, func_00575030);
}

/* The pad on the answers: the job goes on at step yes or no once one is confirmed. */
s8 func_00574F30(Job *j, s8 yes, s8 no) {
    u8 was;

    if (j->timer != 0) {
        j->timer--;
        return j->step;
    }
    was = j->wait;
    if (D_0048BF60.unkC0 & 0x20) {
        if (j->wait == 0) {
            j->step = yes;
        } else {
            j->step = no;
        }
        func_001B6E80(0xC, 0);
    } else {
        if (D_0048BF60.unkC0 & 0x10) {
            j->wait = 1;
        } else if (D_003063E0.pressed & 8) {
            j->wait = 1;
        } else if (D_003063E0.pressed & 4) {
            j->wait = 0;
        }
        if (j->wait != was) {
            func_001B6E80(0xB, 0);
        }
    }
    D_00387650[0].unk0 = 1;
    func_0058A880(0, j, func_00575030);
    return j->step;
}

/* Whether we can't be asked: a menu is up, or we're hurt. */
s32 func_00589C90(void) {
    if (D_0048BF60.unk1E[0] != 0 || (D_00476DD0[D_0048BF60.unk1D].unkBA0 & GAME(0x80000, 0x8000000))) {
        return 1;
    }
    return 0;
}

/* Then job j goes to step last (and, with letgo 1, we can move again). */
s32 func_00589B70(Job *j, s8 last, s32 letgo) {
    DrawObjFull *o = &D_00476DD0[D_0048BF60.unk1D];

    if ((o->unkBA0 & GAME(0x20000, 0x4000000)) || func_00589C90()) {
        j->step = last;
        if (letgo == 1) {
            func_00540CC0(o, 0);
        }
        return 1;
    }
    return 0;
}

/* Our item n is used (inventory.c). */
void func_006AE910(u32 n) {
    func_006AE420((n << 16) | 3, D_0048BF60.unk1D);
}

/* (kind 4) Room text args[1] and "...?": yes sets off args[0]. */
void func_0058A430(Job *j) {
    s32 *args = j->args;
    DrawObjFull *o;

    func_00589B70(j, 4, 1);
    if (D_0048BF60.unkBD != 0) {
        j->step = 4;
    }
    j->unk3 = 4;
    o = &D_00476DD0[D_0048BF60.unk1D];
    switch (j->step) {
    case 0:
        j->step = 1;
        func_00574ED0(j, 1);
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574E70(1);
        func_001C0040(args[1]);
        func_001B3720(0, 0x50, 0x198, 1, 0x18, func_001C0020(0x1A));
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        D_00476DD0[D_0048BF60.unk1D].unkAD4 = 2;
        break;
    case 2:
        j->step = 4;
        func_006AE910(args[0]);
        func_00540970(args[0]);
        break;
    case 3:
        j->step = 4;
        func_005400C0(0x18, 0x3C, 2);
        break;
    case 4:
        func_00540CC0(o, 0);
        func_00588E30(j);
        break;
    }
}

/* (kind 5) A special item, args[0], lies at the thing args[1]: take it? */
void func_0058A5E0(Job *j) {
    s32 *args = j->args;
    DrawObjFull *o;
    char buf[0x100];
    char *name;

    func_00589B70(j, 3, 1);
    if (D_0048BF60.unkBD != 0) {
        j->step = 3;
    }
    j->unk3 = 3;
    o = &D_00476DD0[D_0048BF60.unk1D];
    switch (j->step) {
    case 0:
        j->step = 1;
        func_00574ED0(j, 1);
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574E70(1);
        name = func_006AB9D0(args[0]);
        if (name != NULL) {
            sprintf(buf, D_00709CB0, name, func_001C0020(0x1D));
        }
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, buf);
        func_001B3720(0, 0x50, 0x198, 1, 0x18, func_001C0020(0x1E));
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        D_00476DD0[D_0048BF60.unk1D].unkAD4 = 2;
        break;
    case 2:
        D_0048BE02[D_0048AEA9[0]] = args[0];
        D_0048AEA9[0]++;
        ((u8 *)args[1])[0x3C] = 0;
        j->step = 3;
        func_005400C0(0x1F, 0x3C, 2);
        break;
    case 3:
        func_00540CC0(o, 0);
        func_00588E30(j);
        break;
    }
}

/* Back from the camera set func_0058EB70 chose. */
void func_0058EBC0(void) {
    typedef struct {
        u8 unk0;
        u8 unk1[0x198 - 1];
    } CamSet;
    extern s16 D_003AEF56[];
    extern u8 D_003AEF55[];
    extern u8 D_003AEF75[];

    if (D_003AEF55[0] != 0xFF) {
        D_003AEF75[0] = 0;
        D_003AEF84[D_003AEF55[0]].on = 0;
        D_003AEF55[0] = 0xFF;
        D_003AEF56[0] = 0;
        func_0058E7B0();
    }
}

/* (kind 9) A look through the camera set args[0], until its flag goes. */
void func_0058A7F0(Job *j) {
    s32 *args = j->args;

    switch (j->step) {
    case 0:
        func_0058EB70(args[0], 0xFFFF);
        j->step = 1;
        break;
    case 1:
        D_0048BF60.unkC7[0] = 1;
        j->step = 2;
    case 2:
        if (D_0048BF60.unkC7[0] == 0) {
            func_0058EBC0();
            func_00588E30(j);
        }
        break;
    }
}

/* ---- by kind (D_006D67A0) ---- */

extern u32 D_0048AD90[];        /* the event flags */
extern s8 D_0048BF50[];
extern Vec3 D_006D7828;
extern Vec3 D_006D7840;

void func_005403E0(s32 id, u8 arg);
void func_005405F0(u32 id, s32 on, u8 player);
void func_00574C10(s32 id, s32 timer);
void func_00574D20(char **text, s32 timer, s32 n);
void func_005C4260(void);
void func_0064E600(s32 i, s32 take, s16 value);
s32 func_0064EC30(s32 n);
void func_0018FAB0(f32 *out, const f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* (kind 0) Asked (message args[4]) with camera set args[2], free to move: yes: flag args[1]; routine
   args[0] ends. */
void func_00588EA0(Job *j) {
    func_00589B70(j, 3, 1);
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            func_0058EB70(j->args[2], 0xFFFF);
        }
        func_00574ED0(j, 1);
        func_00574C10(j->args[4], 1);
        j->step++;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_005403E0(j->args[1], 1);
    case 3:
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 0, j->player);
        func_00588E30(j);
        break;
    }
}

/* (kind 1) Asked (message args[4]) with camera set args[2]: yes: flag args[1]; routine args[0] ends. */
void func_00588FC0(Job *j) {
    func_00589B70(j, 3, 1);
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            func_0058EB70(j->args[2], 0xFFFF);
        }
        func_00574ED0(j, 1);
        func_00574C10(j->args[4], 1);
        BUSY(US, 5)
        j->step++;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_005403E0(j->args[1], 1);
    case 3:
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 0, j->player);
        func_00588E30(j);
        func_00540CC0(US, 0);
        break;
    }
}

/* (kind 2) The same while we move; when another did it, that counts. No: routine args[0] goes on. */
void func_00589170(Job *j);
#ifdef NON_MATCHING   /* first draft */
void func_00589170(Job *j) {
    func_00589B70(j, 3, 1);
    if (BIT(D_0048AD90, j->args[1])) {
        j->step = 2;
    }
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            func_0058EB70(j->args[2], 0xFFFF);
        }
        func_00574ED0(j, 1);
        func_00574C10(j->args[4], 1);
        j->step++;
        break;
    case 1:
        func_00574F30(j, 2, 3);
        func_00574C10(j->args[4], 1);
        break;
    case 2:
        func_005403E0(j->args[1], 1);
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 0, j->player);
        func_00588E30(j);
        break;
    case 3:
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 1, j->player);
        func_00588E30(j);
        break;
    }
}
#endif

/* o is to stand at zone z's room part, ofs from it as it faces. */
#define STAND_AT(o, z, ofs) \
    { \
        f32 m[16]; \
        f32 at[4]; \
        f32 v[4]; \
\
        func_00340310(0, (z)->unk48, 0, m); \
        func_0018FAB0(at, &D_00470090.partMtx[FIELD(z, s32, 0x78)].m[0][0]); \
        (o)->unkAC8 = (z)->unk48; \
        (o)->unkABB = FIELD(z, s32, 0x78); \
        func_001913A0(v, &(ofs).x, m); \
        func_003404F0((o)->unkABC, at, v); \
    }

#define ZONE_OF(j) ((Zone *)(j)->args[1])
#define TIME(j) (*(s16 *)&(j)->args[2])

/* (kind 3) Pushing the room part of zone args[1] (switch args[0]): one at a time; Mark can't. What it does
   (0x58): 1 flag 0x5C, 2 routine 0x5C as long as he is at it. args[3]: it is through. */
void func_00589320(Job *j);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00589320(Job *j) {
    DrawObjFull *o;
    Zone *z;

    if (func_00589C90() != 0) {
        if (j->step != 6) {
            j->step = 7;
        }
    } else {
        D_0048BF60.unkB9 = j->step == 6 ? 2 : 3;
    }
    o = US;
    z = ZONE_OF(j);
    if ((o->unkBA0 & GAME(0x20000, 0x4000000)) && j->step != 6 && j->step != 7) {
        j->step = 7;
        func_00540CC0(o, 0);
    }
    switch (j->step) {
    case 0:
        func_0064E600(j->args[0], 1, 300);
        j->step++;
        j->unk3 = 9;
        func_00540CC0(o, 5);
        j->args[3] = 0;
        break;
    case 1:
        switch (func_0064EC30(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            func_00540CC0(o, 0);
            j->step = 7;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        TIME(j) = 60;
        o->unkAB9 = 0x13;
        STAND_AT(o, z, D_006D7840)
        func_00540CC0(o, 4);
        j->step = 3;
        break;
    case 3:
        if (--TIME(j) == 0) {
            func_00540CC0(o, 0xF);
            j->step = 4;
        }
        break;
    case 4:
        if (o->unkB98 == 1) {
            func_00574D20(&D_0070E280[8], 60, 1);
            j->step = 8;
            j->wait = 30;
            break;
        }
        j->step = 5;
        /* fallthrough */
    case 5:
        STAND_AT(o, z, D_006D7840)
        func_00540CC0(o, 0x11);
        j->step = 6;
        switch (FIELD(z, s32, 0x58)) {
        case 1:
            func_005403E0(FIELD(z, s32, 0x5C), 1);
            break;
        case 2:
            func_005405F0(FIELD(z, s32, 0x5C), 1, j->player);
            break;
        }
        break;
    case 6:
        if (o->unk54F == 0x2B && o->act[1] == 0x6D && j->args[3] != 0) {
            func_005C4260();
            func_00540CC0(o, 0x1C);
            j->step = 7;
        }
        break;
    case 8:
        if (j->args[3] != 0) {
            func_00540CC0(o, 0x27);
            j->step = 7;
        } else if (--j->wait < 0) {
            func_00540CC0(o, 0x10);
            j->step = 7;
        }
        break;
    case 9:
        if (D_0048BF50[0] == 0 && (o->unkBA4 & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 9;
            break;
        }
        /* fallthrough */
    case 7:
        if (FIELD(z, s32, 0x58) == 2) {
            func_005405F0(FIELD(z, s32, 0x5C), 0, j->player);
        }
        func_0064E600(j->args[0], 0, 0);
        func_00588E30(j);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0070E2A0[];

void func_00589320(Job *j) {
    u8 frame[0xA0];
    DrawObjFull *temp_s1;
    s16 temp_v1_2;
    s32 temp_s0;

    s8 var_v1_2;

    if (func_00589C90() != 0) {
        if (j->step != 6) {
            j->step = 7;
        }
    } else {
        D_0048BF60.unkB9 = (j->step == 6) ? 2 : 3;
    }
    temp_s1 = &D_00476DD0[D_0048BF60.unk1D];
    temp_s0 = j->args[1];
    if (temp_s1->unkBA0 & 0x04000000) {
        if ((j->step != 6) && (j->step != 7)) {
            j->step = 7;
            func_00540CC0(temp_s1, 0);
        }
    }
    switch (j->step) {
    case 0:
        func_0064E600(j->args[0], 1, 0x12C);
        j->step += 1;
        j->unk3 = 9;
        func_00540CC0(temp_s1, 5);
        j->args[3] = 0;
        break;
    case 1:
        switch (func_0064EC30(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            func_00540CC0(temp_s1, 0);
            var_v1_2 = 7;
block_48:
            j->step = var_v1_2;
        default:
        case 2:
            break;
        }
        break;
    case 2:
        FIELD(j, s16, 0x68) = 0x20;
        func_00340310(0, (s16)FIELD(temp_s0, s32, 0x48), 0, (f32 *)(frame + 0x40));
        func_0018FAB0((f32 *)(frame + 0x80), (const f32 *)&D_00470090.partMtx[FIELD(temp_s0, s32, 0x78)]);
        temp_s1->unkAB9 = 0x13;
        temp_s1->unkAC8 = FIELD(temp_s0, s32, 0x48);
        temp_s1->unkABB = (s8)FIELD(temp_s0, s32, 0x78);
        func_001913A0((f32 *)(frame + 0x90), &D_006D7840.x, (const f32 *)(frame + 0x40));
        func_003404F0((f32 *)((Vec3 *) temp_s1->unkABC), (const f32 *)((Vec3 *) (frame + 0x80)), (const f32 *)((Vec3 *) (frame + 0x90)));
        func_00540CC0(temp_s1, 4);
        var_v1_2 = 3;
        goto block_48;
    case 3:
        temp_v1_2 = FIELD(j, s16, 0x68) - 1;
        FIELD(j, s16, 0x68) = temp_v1_2;
        if (((s16)(temp_v1_2)) == 0) {
            func_00540CC0(temp_s1, 0xF);
            var_v1_2 = 4;
            goto block_48;
        }
        break;
    case 4:
        if (temp_s1->unkB98 == 1) {
            if (temp_s1->isNpc == 0) {
                func_00574D20((char **)D_0070E2A0, 0x3C, 1);
            }
            j->step = 8;
            j->wait = 0x1E;
            return;
        }
        j->step = 5;
    case 5:
        func_00340310(0, (s16)FIELD(temp_s0, s32, 0x48), 0, (f32 *)(frame + 0x40));
        func_0018FAB0((f32 *)(frame + 0x80), (const f32 *)&D_00470090.partMtx[FIELD(temp_s0, s32, 0x78)]);
        temp_s1->unkAC8 = FIELD(temp_s0, s32, 0x48);
        temp_s1->unkABB = (s8)FIELD(temp_s0, s32, 0x78);
        func_001913A0((f32 *)(frame + 0x90), &D_006D7840.x, (const f32 *)(frame + 0x40));
        func_003404F0((f32 *)((Vec3 *) temp_s1->unkABC), (const f32 *)((Vec3 *) (frame + 0x80)), (const f32 *)((Vec3 *) (frame + 0x90)));
        func_00540CC0(temp_s1, 0x11);
        j->step = 6;
        switch (FIELD(temp_s0, s32, 0x58)) {
        case 1:
            func_005403E0(FIELD(temp_s0, s32, 0x5C), 1);
            break;
        case 2:
            func_005405F0((u32)FIELD(temp_s0, s32, 0x5C), 1, j->player);
            break;
        }
        break;
    case 6:
        if ((temp_s1->unk54F == 0x2B) && (temp_s1->act[1] == 0x6D) && (j->args[3] != 0)) {
            func_005C4260();
            func_00540CC0(temp_s1, 0x1C);
            var_v1_2 = 7;
            goto block_48;
        }
        break;
    case 9:
        if ((u8) *D_0048BF50 == 0) {
            if (temp_s1->unkBA4 & 0x40) {
                j->step = (s8)j->unk3;
                j->unk3 = 9;
                return;
            }
            goto block_40;
        }
block_40:
        func_00540CC0(temp_s1, 0);
    case 7:
        if (FIELD(temp_s0, s32, 0x58) == 2) {
            func_005405F0((u32)FIELD(temp_s0, s32, 0x5C), 0, j->player);
        }
        func_0064E600(j->args[0], 0, 0);
        func_00588E30(j);
        break;
    case 8:
        if (j->args[3] != 0) {
            func_00540CC0(temp_s1, 0x27);
            var_v1_2 = 7;
            goto block_48;
        }
        j->wait--;
        if (((s16)(j->wait)) < 0) {
            func_00540CC0(temp_s1, 0x10);
            var_v1_2 = 7;
            goto block_48;
        }
        break;
    }
}
#endif
#endif

/* (kind 4) The other end of it: helping (Mark can't). */
void func_00589770(Job *j);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00589770(Job *j) {
    DrawObjFull *o;
    Zone *z;

    if (j->step < 4) {
        if (func_00589C90() != 0) {
            j->step = 5;
        } else {
            D_0048BF60.unkB9 = 3;
        }
    }
    o = US;
    z = ZONE_OF(j);
    switch (j->step) {
    case 0:
        func_0064E600(j->args[0], 1, 300);
        j->step++;
        j->unk3 = 6;
        func_00540CC0(o, 5);
        break;
    case 1:
        if (o->unkBA0 & GAME(0x20000, 0x4000000)) {
            j->step = 5;
            func_00540CC0(o, 0);
            break;
        }
        switch (func_0064EC30(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            func_00540CC0(o, 0);
            j->step = 5;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        if (o->unkBA0 & GAME(0x20000, 0x4000000)) {
            j->step = 5;
            func_00540CC0(o, 0);
            break;
        }
        j->step = 3;
        if (o->unkB98 == 1 && j->step == 3) {
            func_00574D20(&D_0070E280[8], 60, 1);
            j->step = 5;
        }
        if (j->step == 5) {
            func_00540CC0(o, 0);
        }
        break;
    case 3:
        if (o->unkBA0 & GAME(0x20000, 0x4000000)) {
            j->step = 5;
            func_00540CC0(o, 0);
            break;
        }
        STAND_AT(o, z, D_006D7828)
        func_00540CC0(o, 3);
        j->step = 4;
        break;
    case 4:
        break;
    case 6:
        if (D_0048BF50[0] == 0 && (o->unkBA4 & 0x40)) {
            j->step = j->unk3;
            j->unk3 = 6;
            break;
        }
        /* fallthrough */
    case 5:
        func_0064E600(j->args[0], 0, 0);
        j->shown = 0;
        func_00588E30(j);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0070E2A0[];

void func_00589770(Job *j) {
    f32 sp90[0x10];         /* (what is known: its address is handed on) */
    f32 sp80[0x10];         /* (what is known: its address is handed on) */
    f32 sp40[0x10];         /* (what is known: its address is handed on) */
    DrawObjFull *temp_s1;

    s32 temp_s0;

    if (j->step < 4) {
        if (func_00589C90() != 0) {
            j->step = 5;
        } else {
            D_0048BF60.unkB9 = 3;
        }
    }
    temp_s0 = j->args[1];
    temp_s1 = &D_00476DD0[D_0048BF60.unk1D];
    switch (j->step) {
    case 0:
        func_0064E600(j->args[0], 1, 0x12C);
        j->step += 1;
        j->unk3 = 6;
        func_00540CC0(temp_s1, 5);
        break;
    case 1:
        if (temp_s1->unkBA0 & 0x04000000) {
            j->step = 5;
            func_00540CC0(temp_s1, 0);
            return;
        }
        switch (func_0064EC30(j->args[0])) {
        case 0:
            j->step = 2;
            break;
        case 1:
            func_00540CC0(temp_s1, 0);
            j->step = 5;
            break;
        default:
        case 2:
            break;
        }
        break;
    case 2:
        if (temp_s1->unkBA0 & 0x04000000) {
            j->step = 5;
            func_00540CC0(temp_s1, 0);
            return;
        }
        j->step = 3;
        if ((temp_s1->unkB98 == 1) && (j->step == 3)) {
            if (temp_s1->isNpc == 0) {
                func_00574D20((char **)D_0070E2A0, 0x3C, 1);
            }
            j->step = 5;
        }
        if (j->step == 5) {
            func_00540CC0(temp_s1, 0);
        }
        break;
    case 3:
        if (temp_s1->unkBA0 & 0x04000000) {
            j->step = 5;
            func_00540CC0(temp_s1, 0);
            return;
        }
        func_00340310(0, (s16)FIELD(temp_s0, s32, 0x48), 0, sp40);
        func_0018FAB0(sp80, (const f32 *)&D_00470090.partMtx[FIELD(temp_s0, s32, 0x78)]);
        temp_s1->unkAC8 = FIELD(temp_s0, s32, 0x48);
        temp_s1->unkABB = (s8)FIELD(temp_s0, s32, 0x78);
        func_001913A0(sp90, &D_006D7828.x, sp40);
        func_003404F0((f32 *)((Vec3 *) temp_s1->unkABC), (const f32 *)sp80, (const f32 *)sp90);
        func_00540CC0(temp_s1, 3);
        j->step = 4;
        break;
    case 6:
        if ((u8) *D_0048BF50 == 0) {
            if (temp_s1->unkBA4 & 0x40) {
                j->step = (s8)j->unk3;
                j->unk3 = 6;
                return;
            }
            goto block_31;
        }
block_31:
        func_00540CC0(temp_s1, 0);
    case 5:
        func_0064E600(j->args[0], 0, 0);
        j->shown = 0;
        func_00588E30(j);
        break;
    }
}
#endif
#endif

void func_00574C00(s32 id, s32 timer);

/* (kind 5) Message args[3] for a while (a button passes it), then asked (args[4]) with camera set args[2]:
   yes: routine args[1], and args[0] ends; no: args[0] goes on. */
#ifndef VERSION_F2
void func_00589CF0(Job *j) {
    extern u32 D_003064D0[];

    func_00589B70(j, 4, 1);
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            func_0058EB70(j->args[2], 0xFFFF);
        }
        j->unkB = 60;
        j->step++;
        break;
    case 1:
        if (D_003064D0[0] & 0x20) {
            func_00574ED0(j, 1);
            func_00574C10(j->args[4], 1);
            j->step++;
            break;
        }
        if (--j->unkB == 0) {
            func_00574ED0(j, 1);
            func_00574C10(j->args[4], 1);
            j->step++;
            break;
        }
        func_00574C00(j->args[3], 1);
        break;
    case 2:
        func_00574F30(j, 3, 4);
        func_00574C10(j->args[4], 1);
        break;
    case 3:
        func_005405F0(j->args[1], 1, j->player);
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 0, j->player);
        func_00588E30(j);
        break;
    case 4:
        CAMERA_BACK(j->args[2])
        func_005405F0(j->args[0], 1, j->player);
        func_00588E30(j);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00589CF0(Job *j) {
    func_00589B70(j, 4, 1);
    switch (j->step) {
    case 0:
        if (j->args[2] != 0xFF) {
            func_0058EB70(j->args[2] & 0xFF, 0xFFFF);
        }
        j->unkB = 0x3C;
        j->step += 1;
        break;
    case 1:
        if (D_0048BF60.unkC0 & 0x20) {
            func_00574ED0(j, 1);
            func_00574C10(j->args[4], 1);
            j->step += 1;
            return;
        }
        j->unkB--;
        if (((s8)(j->unkB)) == 0) {
            func_00574ED0(j, 1);
            func_00574C10(j->args[4], 1);
            j->step += 1;
            return;
        }
        func_00574C00(j->args[3], 1);
        break;
    case 2:
        func_00574F30(j, 3, 4);
        func_00574C10(j->args[4], 1);
        break;
    case 3:
        func_005405F0((u32)j->args[1], 1, j->player);
        if (*D_003AEF55 == j->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_005405F0((u32)j->args[0], 0, j->player);
        func_00588E30(j);
        break;
    case 4:
        if (*D_003AEF55 == j->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_005405F0((u32)j->args[0], 1, j->player);
        func_00588E30(j);
        break;
    }
}
#endif

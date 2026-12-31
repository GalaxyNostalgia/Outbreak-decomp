#include "common.h"
#include "game.h"
#include "room.h"

/* GAME.BIN: the room's cameras (as script ops 0x11-0x16 treat them), set up from the room data.
   Cameras of type 8 chain (prev/next) into paths. */

/* A camera as the room data gives it. */
typedef struct {
    s32 type;           /* 0x000: 1-9 (0: none) */
    s32 unk4;
    s32 unk8;           /* 0x008 */
    s32 unkC[4];        /* 0x00C */
    f32 unk1C;          /* 0x01C */
    f32 unk20;          /* 0x020 */
    s32 unk24[8][3];    /* 0x024 */
    s32 pts[4][2][3];   /* 0x084: four pairs of points */
    u8 unkE4[0x10];     /* 0x0E4 */
    s32 unkF4;          /* 0x0F4 */
    s32 unkF8;          /* 0x0F8 */
    s32 prev;           /* 0x0FC */
    s32 next;           /* 0x100 */
    f32 unk104[3];      /* 0x104 */
    f32 unk110[3];      /* 0x110 */
    u8 unk11C[8];       /* 0x11C */
    s32 unk124;         /* 0x124 */
    s32 unk128;         /* 0x128 */
    s32 unk12C;         /* 0x12C */
} RoomCamDef;

typedef struct RoomCam {
    u8 off;             /* 0x000 */
    u8 type;            /* 0x001 */
    u8 unk2;
    u8 unk3;            /* 0x003 */
    s32 unk4[4];        /* 0x004 */
    f32 unk14;          /* 0x014 */
    f32 unk18;          /* 0x018 */
    f32 unk1C[3];       /* 0x01C */
    s32 unk28[8][3];    /* 0x028 */
    s32 pts[4][2][3];   /* 0x088 */
    f32 len0;           /* 0x0E8: between the first pair */
    f32 len3;           /* 0x0EC: between the last */
    s32 unkF0;          /* 0x0F0: which corners make the two ends (low and high half) */
    f32 ends[2][2][3];  /* 0x0F4: each end's first and last corner */
    f32 dirs[4][3];     /* 0x124: each end's two edge directions */
    u8 unk154[0x10];    /* 0x154 */
    u8 unk164;          /* 0x164 */
    u8 prev;            /* 0x165: 0xFF: none */
    u8 next;            /* 0x166 */
    u8 unk167;          /* 0x167 */
    f32 unk168[3];      /* 0x168 */
    f32 unk174[3];      /* 0x174 */
    f32 pathPos;        /* 0x180 */
    struct RoomCam *head; /* 0x184: its path's first */
    u8 unk188[8];       /* 0x188 */
    s32 unk190;         /* 0x190 */
    s32 unk194;         /* 0x194 */
} RoomCam;              /* 0x198 */

typedef struct {
    u8 unk0;            /* 0x00 */
    s8 count;           /* 0x01 */
    u8 unk2;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    f32 unk8;           /* 0x08: the camera's place along its path (eased toward unk10) */
    f32 unkC;           /* 0x0C: its target's (toward unk14) */
    f32 unk10;          /* 0x10 */
    f32 unk14;          /* 0x14 */
    struct RoomCam *unk18; /* 0x18: the camera last set */
    u8 unk1C[8];
    u8 unk24;           /* 0x24: our player */
    u8 unk25;           /* 0x25 */
    u8 unk26;           /* 0x26 */
    u8 unk27;
    f32 unk28;          /* 0x28 */
    u8 unk2C[GAME(8, 4)];
    RoomCam cams[32];   /* 0x34 (File 2: 0x30) */
} RoomCams;             /* 0x3334 */

typedef struct {
    u8 unk0[4];
    u16 count;          /* 0x4 */
    u8 unk6[2];
    s32 offs[1];        /* 0x8: each camera's, from here */
} RoomCamFile;

extern RoomCams D_003AEF50;
void func_0058FDB0(RoomCam *c, s32 which);
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
f32 func_001916E0(const f32 *a, const f32 *b);

/* Sets the room's cameras up from f. */
void func_0058DE60(RoomCamFile *f);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0058DE60(RoomCamFile *f) {
    RoomCams *t = &D_003AEF50;
    u16 n;
    u16 i;
    s32 *off;
    RoomCamDef *d;
    RoomCam *c;
    f32 v[2][3];
    s8 j;
    s8 k;
    u8 at;
    RoomCam *head;
    RoomCam *p;

    memset(t, 0, sizeof(RoomCams));
    n = f->count;
    D_003AEF50.unk0 = 1;
    D_003AEF50.unk24 = D_0048BF60.unk1D;
    D_003AEF50.unk3 = 0xFF;
    D_003AEF50.unk28 = 80.0f;
    D_003AEF50.unk2 = 0;
    D_003AEF50.count = n;
    D_003AEF50.unk26 = 0;
    D_003AEF50.unk18 = 0;
    D_003AEF50.unk10 = 0;
    D_003AEF50.unk8 = 0;
    D_003AEF50.unk14 = 0;
    D_003AEF50.unkC = 0;
    D_003AEF50.unk6 = 0;
    D_003AEF50.unk25 = 0;
    for (i = 0, off = f->offs; i < n; i++, off++) {
        d = (RoomCamDef *)((u8 *)f + *off);
        switch (d->type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            c = &t->cams[i];
            c->off = 0;
            c->type = d->type;
            c->unk4[0] = d->unkC[0];
            c->unk4[1] = d->unkC[1];
            c->unk4[2] = d->unkC[2];
            c->unk4[3] = d->unkC[3];
            c->unk14 = d->unk1C;
            c->unk18 = d->unk20;
            c->unkF0 = d->unk8;
            c->unk3 = d->unkF4;
            c->unk167 = d->unk12C;
            memcpy(c->unk154, d->unkE4, 0x10);
            memcpy(c->unk188, d->unk11C, 8);
            c->unk190 = d->unk124;
            c->unk194 = d->unk128;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 3; k++) {
                    c->unk28[j][k] = d->unk24[j][k];
                }
            }
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 3; k++) {
                    c->pts[j][0][k] = d->pts[j][0][k];
                    c->pts[j][1][k] = d->pts[j][1][k];
                }
            }
            c->unk1C[0] = d->pts[1][0][0];
            c->unk1C[1] = d->pts[1][0][1];
            c->unk1C[2] = d->pts[1][0][2];
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[0][j][0];
                v[j][1] = d->pts[0][j][1];
                v[j][2] = d->pts[0][j][2];
            }
            c->len0 = func_001916E0(v[0], v[1]);
            func_0058FDB0(c, 0);
            for (j = 0; j < 2; j++) {
                v[j][0] = d->pts[3][j][0];
                v[j][1] = d->pts[3][j][1];
                v[j][2] = d->pts[3][j][2];
            }
            c->len3 = func_001916E0(v[0], v[1]);
            func_0058FDB0(c, 1);
            c->unk164 = d->unkF8;
            c->prev = d->prev;
            c->next = d->next;
            for (j = 0; j < 3; j++) {
                c->unk168[j] = d->unk104[j];
                c->unk174[j] = d->unk110[j];
            }
            break;
        }
    }
    /* Link the paths: each type 8 camera with no prev starts one. */
    for (i = 0; i < t->count; i++) {
        head = &t->cams[i];
        if (head->type != 8 || head->prev != 0xFF) {
            continue;
        }
        head->pathPos = 0.0f;
        head->head = head;
        at = i;
        p = head;
        while (p->next != 0xFF) {
            c = &t->cams[p->next];
            if (c->type != 8 || c->prev != at) {
                break;
            }
            at = t->cams[c->prev].next;
            c->head = head;
            c->pathPos = c->unk164;
            p = c;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003AEF51;
extern u8 D_003AEF52[];
extern u8 D_003AEF53;
extern u8 D_003AEF55[];
extern s16 D_003AEF56[];
extern s32 D_003AEF58;
extern s32 D_003AEF5C;
extern s32 D_003AEF60;
extern s32 D_003AEF64;
extern s32 D_003AEF68;
extern u8 D_003AEF74;
extern u8 D_003AEF75[];
extern u8 D_003AEF76;
extern s32 D_003AEF78;

void func_0058DE60(RoomCamFile *f) {
    u8 frame[0xC0];
    f32 var_f0;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_8;
    s32 var_a1;
    s32 var_s3;
    s64 temp_v1_3;
    s64 temp_v1_7;
    s64 var_a0;
    s64 var_a0_2;
    s64 var_a0_3;
    s64 var_a1_2;
    s64 var_a1_3;
    s64 var_a1_4;
    s64 var_v0;
    s64 var_v1;
    s64 var_v1_2;
    u16 temp_s6;
    u32 temp_v1;
    u8 temp_a3_3;
    u8 temp_a3_4;
    u8 temp_a4;
    u8 var_a7;
    u8 *temp_a0_2;
    u8 *temp_a0_4;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_a3;
    u8 *temp_a3_2;
    u8 *temp_a5;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_s7;
    u8 *temp_v1_10;
    u8 *temp_v1_5;
    u8 *temp_v1_6;
    u8 *temp_v1_9;

    u8 *var_a6;

    memset((u8 *)&D_003AEF50, 0, 0x3330);
    temp_s6 = FIELD(f, u16, 4);
    var_s5 = (s32 *)((u8 *)(u8 *)f + 8);
    var_s3 = 0;
    FIELD((u8 *)&D_003AEF50, u8, 0) = 1;
    D_003AEF74 = D_0048BF60.unk1D;
    D_003AEF78 = 0x42A00000;
    *D_003AEF52 = 0;
    D_003AEF51 = (u8)temp_s6;
    D_003AEF53 = 0xFF;
    *D_003AEF55 = 0xFF;
    D_003AEF76 = 0;
    D_003AEF68 = 0;
    D_003AEF60 = 0;
    D_003AEF58 = 0;
    D_003AEF64 = 0;
    D_003AEF5C = 0;
    *D_003AEF56 = 0;
    *D_003AEF75 = 0;
loop_18:
    var_a1 = 0;
    if ((var_s3 & 0xFFFF) < (s32)temp_s6) {
        temp_s1 = (u8 *)f + *var_s5;
        temp_v1 = FIELD(temp_s1, u32, 0);
        switch (temp_v1) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            temp_s0 = (u8 *)&D_003AEF50 + ((var_s3 & 0xFFFF) * 0x198);
            FIELD(temp_s0, s8, 0x30) = 0;
            temp_s7 = (u8 *)temp_s0 + 0x30;
            FIELD(temp_s0, s8, 0x31) = (s8)FIELD(temp_s1, u32, 0);
            FIELD(temp_s0, s32, 0x34) = (s32)FIELD(temp_s1, s32, 0xC);
            FIELD(temp_s0, s32, 0x38) = (s32)FIELD(temp_s1, s32, 0x10);
            FIELD(temp_s0, s32, 0x3C) = (s32)FIELD(temp_s1, s32, 0x14);
            FIELD(temp_s0, s32, 0x40) = (s32)FIELD(temp_s1, s32, 0x18);
            FIELD(temp_s0, f32, 0x44) = (f32)FIELD(temp_s1, f32, 0x1C);
            FIELD(temp_s0, f32, 0x48) = (f32)FIELD(temp_s1, f32, 0x20);
            FIELD(temp_s0, s32, 0x120) = (s32)FIELD(temp_s1, s32, 8);
            FIELD(temp_s0, s8, 0x33) = (s8)FIELD(temp_s1, s32, 0xF4);
            FIELD(temp_s0, s8, 0x197) = (s8)FIELD(temp_s1, s32, 0x12C);
            memcpy((u8 *)temp_s0 + 0x184, (u8 *)temp_s1 + 0xE4, 0x10);
            memcpy((u8 *)temp_s0 + 0x1B8, (u8 *)temp_s1 + 0x11C, 8);
            var_v1 = 0;
            FIELD(temp_s0, s32, 0x1C0) = (s32)FIELD(temp_s1, s32, 0x124);
            FIELD(temp_s0, s32, 0x1C4) = (s32)FIELD(temp_s1, s32, 0x128);
            var_a1_2 = (s64)0 << 0x38;
            do {
                var_v0 = 0;
                temp_a0 = (var_a1_2 >> 0x38) * 0xC;
loop_5:
                temp_a1 = (s8)var_v0 * 4;
                temp_a0_2 = (u8 *)temp_s1 + temp_a0 + temp_a1;
                var_v0 = (s8)((var_v0 + 1));
                FIELD(((u8 *)temp_s0 + temp_a0 + temp_a1), s32, 0x58) = (s32)FIELD(temp_a0_2, s32, 0x24);
                if (var_v0 < 3) {
                    goto loop_5;
                }
                var_v1 = (s8)((var_v1 + 1));
                var_a1_2 = (s64)var_v1 << 0x38;
            } while (var_v1 < 8);
            var_a1_3 = 0;
            var_v1_2 = (s64)0 << 0x38;
            do {
                var_a0 = 0;
                temp_v0 = (var_v1_2 >> 0x38) * 0x18;
loop_9:
                temp_v1_2 = (s8)var_a0 * 4;
                var_a0 = (s8)((var_a0 + 1));
                temp_a3 = (u8 *)temp_s1 + temp_v0 + temp_v1_2;
                temp_a2 = (u8 *)temp_s0 + temp_v0 + temp_v1_2;
                FIELD(temp_a2, s32, 0xB8) = (s32)FIELD(temp_a3, s32, 0x84);
                FIELD(temp_a2, s32, 0xC4) = (s32)FIELD(temp_a3, s32, 0x90);
                if (var_a0 < 3) {
                    goto loop_9;
                }
                var_a1_3 = (s8)((var_a1_3 + 1));
                var_v1_2 = (s64)var_a1_3 << 0x38;
            } while (var_a1_3 < 4);
            var_a0_2 = 0;
            FIELD(temp_s0, f32, 0x4C) = (f32)FIELD(temp_s1, s32, 0x9C);
            FIELD(temp_s0, f32, 0x50) = (f32)FIELD(temp_s1, s32, 0xA0);
            FIELD(temp_s0, f32, 0x54) = (f32)FIELD(temp_s1, s32, 0xA4);
            do {
                temp_v1_3 = (s8)(var_a0_2);
                temp_v0_2 = temp_v1_3 * 2;
                var_a0_2 = (s8)((var_a0_2 + 1));
                temp_v1_4 = (temp_v0_2 + temp_v1_3) * 4;
                temp_a1_2 = (u8 *)temp_s1 + temp_v1_4;
                temp_v1_5 = (u8 *)(temp_v1_4 + (s32)frame);
                temp_v1_6 = (u8 *)temp_v1_5 + 0xA0;
                FIELD(temp_v1_5, f32, 0xA0) = (f32)FIELD(temp_a1_2, s32, 0x84);
                FIELD(temp_v1_6, f32, 4) = (f32)FIELD(temp_a1_2, s32, 0x88);
                FIELD(temp_v1_6, f32, 8) = (f32)FIELD(temp_a1_2, s32, 0x8C);
            } while (var_a0_2 < 2);
            FIELD(temp_s0, f32, 0x118) = func_001916E0((const f32 *)(frame + 0xA0), (const f32 *)(frame + 0xAC));
            func_0058FDB0((RoomCam *)temp_s7, 0);
            var_a0_3 = 0;
            do {
                temp_v1_7 = (s8)(var_a0_3);
                temp_v0_3 = temp_v1_7 * 2;
                var_a0_3 = (s8)((var_a0_3 + 1));
                temp_v1_8 = (temp_v0_3 + temp_v1_7) * 4;
                temp_a1_3 = (u8 *)temp_s1 + temp_v1_8;
                temp_v1_9 = (u8 *)(temp_v1_8 + (s32)frame);
                temp_v1_10 = (u8 *)temp_v1_9 + 0xA0;
                FIELD(temp_v1_9, f32, 0xA0) = (f32)FIELD(temp_a1_3, s32, 0xCC);
                FIELD(temp_v1_10, f32, 4) = (f32)FIELD(temp_a1_3, s32, 0xD0);
                FIELD(temp_v1_10, f32, 8) = (f32)FIELD(temp_a1_3, s32, 0xD4);
            } while (var_a0_3 < 2);
            FIELD(temp_s0, f32, 0x11C) = func_001916E0((const f32 *)(frame + 0xA0), (const f32 *)(frame + 0xAC));
            func_0058FDB0((RoomCam *)temp_s7, 1);
            var_a1_4 = 0;
            FIELD(temp_s0, s8, 0x194) = (s8)FIELD(temp_s1, s32, 0xF8);
            FIELD(temp_s0, s8, 0x195) = (s8)FIELD(temp_s1, s32, 0xFC);
            FIELD(temp_s0, s8, 0x196) = (s8)FIELD(temp_s1, s32, 0x100);
            do {
                temp_a0_3 = (s8)var_a1_4 * 4;
                var_a1_4 = (s8)((var_a1_4 + 1));
                temp_a2_2 = (u8 *)temp_s1 + temp_a0_3;
                temp_a0_4 = (u8 *)temp_s0 + temp_a0_3;
                FIELD(temp_a0_4, f32, 0x198) = (f32)FIELD(temp_a2_2, f32, 0x104);
                FIELD(temp_a0_4, f32, 0x1A4) = (f32)FIELD(temp_a2_2, f32, 0x110);
            } while (var_a1_4 < 3);
            break;
        }
        var_s5 = (s32 *)((u8 *)var_s5 + 4);
        var_s3 = (var_s3 + 1) & 0xFFFF;
        goto loop_18;
    }
    while ((var_a1 & 0xFFFF) < FIELD((u8 *)&D_003AEF50, s8, 1)) {
        temp_a3_2 = (u8 *)&D_003AEF50 + ((var_a1 & 0xFFFF) * 0x198);
        if (FIELD(temp_a3_2, u8, 0x31) == 8) {
            var_a6 = (u8 *)temp_a3_2 + 0x30;
            if (FIELD(temp_a3_2, u8, 0x195) == 0xFF) {
                FIELD(temp_a3_2, s32, 0x1B0) = 0;
                FIELD(temp_a3_2, u8 *, 0x1B4) = var_a6;
                var_a7 = var_a1 & 0xFF;
                temp_a2_3 = var_a6;
loop_29:
                temp_a3_3 = FIELD(var_a6, u8, 0x166);
                if (temp_a3_3 != 0xFF) {
                    temp_a5 = (u8 *)&D_003AEF50 + ((temp_a3_3 & 0xFF) * 0x198);
                    if (FIELD(temp_a5, u8, 0x31) == 8) {
                        temp_a4 = FIELD(temp_a5, u8, 0x195);
                        if (temp_a4 == (var_a7 & 0xFF)) {
                            var_a7 = FIELD(((u8 *)&D_003AEF50 + (temp_a4 * 0x198)), u8, 0x196);
                            FIELD(temp_a5, u8 *, 0x1B4) = temp_a2_3;
                            temp_a3_4 = FIELD(temp_a5, u8, 0x194);
                            var_a6 = (u8 *)temp_a5 + 0x30;
                            if ((s32)temp_a3_4 >= 0) {
                                var_f0 = (f32)temp_a3_4;
                            } else {
                                var_f0 = 2.0f * (f32)((temp_a3_4 >> 1) | (temp_a3_4 & 1));
                            }
                            FIELD(var_a6, f32, 0x180) = var_f0;
                            goto loop_29;
                        }
                    }
                }
            }
        }
        var_a1 = (var_a1 + 1) & 0xFFFF;
    }
}
#endif
#endif

extern u8 D_006D6CD0[4][4];     /* the corners of end 0, by unkF0 & 3 */
extern u8 D_006D6CE0[4][4];     /* end 1, by (unkF0 >> 16) & 3 */
void func_00341140(f32 *a, f32 *b, f32 *c, f32 *out);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00191750(f32 *v);

/* Works out end which of c: its four corners (on the ground), and from them the edges. */
void func_0058FDB0(RoomCam *c, s32 which);
#ifdef NON_MATCHING   /* registers and frame size */
void func_0058FDB0(RoomCam *c, s32 which) {
    f32 p[4][3];
    f32 n[4];

    if (which == 0) {
        p[0][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][0]][0];
        p[0][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][0]][2];
        p[1][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][1] - 4][0];
        p[1][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][1] - 4][2];
        p[2][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][2]][0];
        p[2][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][2]][2];
        p[3][0] = c->unk28[D_006D6CD0[c->unkF0 & 3][3] - 4][0];
        p[3][2] = c->unk28[D_006D6CD0[c->unkF0 & 3][3] - 4][2];
    } else {
        p[0][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][0]][0];
        p[0][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][0]][2];
        p[1][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][1] - 4][0];
        p[1][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][1] - 4][2];
        p[2][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][2]][0];
        p[2][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][2]][2];
        p[3][0] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][3] - 4][0];
        p[3][2] = c->unk28[D_006D6CE0[(c->unkF0 >> 16) & 3][3] - 4][2];
    }
    p[0][1] = 0.0f;
    p[1][1] = 0.0f;
    p[2][1] = 0.0f;
    p[3][1] = 0.0f;
    *(Vec3 *)c->ends[which][0] = *(Vec3 *)p[0];
    *(Vec3 *)c->ends[which][1] = *(Vec3 *)p[3];
    func_00341140(p[0], p[1], p[2], n);
    func_00340410(c->dirs[which * 2], p[2], n);
    func_00191750(c->dirs[which * 2]);
    func_00341140(p[2], p[3], p[0], n);
    func_00340410(c->dirs[which * 2 + 1], p[0], n);
    func_00191750(c->dirs[which * 2 + 1]);
}
#endif

extern u8 D_0048AC10[];         /* (0x290-0x293: the camera's four switches) */
f32 func_001917C0(const f32 *a, const f32 *b);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
f32 func_00191690(const f32 *v);

typedef struct {
    f32 v[3];
} CamVec;

typedef struct {
    u8 unk0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x10E0 - 0x44];
} CamPlayer;

extern CamPlayer D_00476DD0[];

/* The unit normal of triangle b a p (as SUBMAIN's func_00340630). */
s32 func_0058F630(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    func_00340410(u, a, b);
    func_00340410(w, p, b);
    func_00191820(out, w, u);
    func_00191750(out);
    return func_00191690(out) != 0.0f;
}

/* Whether p is in front of the plane through q with normal n. */
s32 func_0058F6C0(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    func_00340410(w, p, q);
    return func_001917C0(w, n) > 0.0f;
}

/* One face (corners a, b, c of camera c's zone) of func_0058F720's test. */
#define CAM_FACE(k, a, b, c_)                                                               \
    t[0][0] = box[a][0];                                                                    \
    t[0][1] = box[a][1];                                                                    \
    t[0][2] = box[a][2];                                                                    \
    t[1][0] = box[b][0];                                                                    \
    t[1][1] = box[b][1];                                                                    \
    t[1][2] = box[b][2];                                                                    \
    t[2][0] = box[c_][0];                                                                   \
    t[2][1] = box[c_][1];                                                                   \
    t[2][2] = box[c_][2];                                                                   \
    if (func_0058F630(t[0], t[1], t[2], n[k]) == 0) {                                       \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = *(CamVec *)t[0];                                                                 \
    pt = *(CamVec *)p->pos;                                                                 \
    pt.v[1] += 10.0f

/* Whether our player (10 up) is inside camera c's zone (eight corners). */
s8 func_0058F720(u16 i, RoomCam *c);
#ifdef NON_MATCHING   /* as pools.c func_00543F60 */
s8 func_0058F720(u16 i, RoomCam *c) {
    CamVec pt;
    f32 n[6][3];
    CamVec q[6];
    f32 t[3][3];
    s32 (*box)[3] = c->unk28;
    CamPlayer *p = &D_00476DD0[D_003AEF50.unk24];

    CAM_FACE(0, 0, 3, 1);
    if (func_0058F6C0(pt.v, q[0].v, n[0])) {
        return 0;
    }
    CAM_FACE(1, 0, 1, 4);
    if (func_0058F6C0(pt.v, q[1].v, n[1])) {
        return 0;
    }
    CAM_FACE(2, 0, 4, 3);
    if (func_0058F6C0(pt.v, q[2].v, n[2])) {
        return 0;
    }
    CAM_FACE(3, 6, 7, 5);
    if (func_0058F6C0(pt.v, q[3].v, n[3])) {
        return 0;
    }
    CAM_FACE(4, 6, 2, 7);
    if (func_0058F6C0(pt.v, q[4].v, n[4])) {
        return 0;
    }
    CAM_FACE(5, 6, 5, 2);
    return func_0058F6C0(pt.v, q[5].v, n[5]) == 0;
}
#endif
void func_0067FEB0(u8 n);
void func_0058EC70(RoomCam *c);
#include "camera.h"

f32 func_00590280(f32 *ends, s32 which, f32 x, f32 z);

/* How far our player is from camera c's end which (0 or 1) toward the other side: 0-1. */
f32 func_00590240(RoomCam *c, s32 which) {
    CamPlayer *p = &D_00476DD0[D_003AEF50.unk24];

    return func_00590280(c->ends[0][0], which, p->pos[0], p->pos[2]);
}

/* For point (x, z): its distance in from end which's first edge over the sum of that and its
   distance in from the second (each along its edge direction). */
#ifdef NON_MATCHING   /* the multiply-adds take their operands the other way round */
f32 func_00590280(f32 *ends, s32 which, f32 x, f32 z) {
    f32 *e = ends + which * 6;
    f32 a = e[12] * (x - e[0]) + e[14] * (z - e[2]);
    f32 b = e[15] * (x - e[3]) + e[17] * (z - e[5]);

    return a / (a + b);
}
#endif
/* The point at t:u between camera c's points pair (out). */
void func_0058F5A0(u8 pair, f32 *out, f32 t, RoomCam *c, f32 u) {
    f32 sum = t + u;

    out[0] = (u * c->pts[pair][0][0] + t * c->pts[pair][1][0]) / sum;
    out[1] = (u * c->pts[pair][0][1] + t * c->pts[pair][1][1]) / sum;
    out[2] = (u * c->pts[pair][0][2] + t * c->pts[pair][1][2]) / sum;
}
void func_00345480(void);

/* Sets the camera for room camera c (types 2-9): its eye along its first pair of points (or
   fixed), its roll and field of view blended the same way, and what it looks at by its type. */
void func_0058ED80(RoomCam *c) {
    CamPlayer *p = &D_00476DD0[D_003AEF50.unk24];
    f32 v[3];
    f32 a;
    f32 b;
    f32 a2;
    f32 b2;

    func_00345480();
    D_003AEF50.unk10 = func_00590240(c, 0);
    if (c->type == 6 || c->type == 7) {
        D_003AEF50.unk14 = func_00590240(c, 1);
    }
    if (D_003AEF50.unk18 != c) {
        D_003AEF50.unk18 = c;
        D_003AEF50.unk8 = D_003AEF50.unk10;
        D_003AEF50.unkC = D_003AEF50.unk14;
    } else {
        D_003AEF50.unk8 += (D_003AEF50.unk10 - D_003AEF50.unk8) / 6.0f;
        D_003AEF50.unkC += (D_003AEF50.unk14 - D_003AEF50.unkC) / 6.0f;
    }
    a = (f32)100000 * D_003AEF50.unk8;
    b = (f32)100000 - a;
    if (c->type == 6 || c->type == 7) {
        a2 = (f32)100000 * D_003AEF50.unkC;
        b2 = (f32)100000 - a2;
    }
    switch (c->type) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        func_0058F5A0(1, v, a, c, b);
        D_00306320.pos.x = c->unk1C[0] = v[0];
        D_00306320.pos.y = c->unk1C[1] = v[1];
        D_00306320.pos.z = c->unk1C[2] = v[2];
        if (c->unk4[2] != c->unk4[3]) {
            D_00306320.roll = c->unk4[2] + (s32)(a * (c->unk4[3] - c->unk4[2]) / (f32)100000);
        } else {
            D_00306320.roll = c->unk4[2];
        }
        if (c->unk14 != c->unk18) {
            D_00306320.fov = (b * c->unk14 + a * c->unk18) / (a + b);
        } else {
            D_00306320.fov = c->unk14;
        }
        break;
    case 3:
        D_00306320.pos.x = c->pts[1][0][0];
        D_00306320.pos.y = c->pts[1][0][1];
        D_00306320.pos.z = c->pts[1][0][2];
        D_00306320.roll = c->unk4[2];
        D_00306320.fov = c->unk14;
        break;
    }
    switch (c->type) {
    case 2:
    case 3:
    case 4:
        func_0058F5A0(2, v, a, c, b);
        if (c->type == 4) {
            D_00306320.target.x = p->pos[0];
            D_00306320.target.z = p->pos[2];
        } else {
            D_00306320.target.x = v[0];
            D_00306320.target.z = v[2];
        }
        D_00306320.target.y = v[1];
        break;
    case 9:
        D_00306320.target.x = p->pos[0];
        D_00306320.target.z = p->pos[2];
        D_00306320.target.y = 100.0f + p->pos[1];
        break;
    case 6:
    case 7:
        func_0058F5A0(2, v, a2, c, b2);
        D_00306320.target.x = v[0];
        D_00306320.target.y = v[1];
        D_00306320.target.z = v[2];
        if (c->type == 7) {
            c->unk1C[0] += v[0] - c->pts[2][0][0];
            c->unk1C[1] += v[1] - c->pts[2][0][1];
            c->unk1C[2] += v[2] - c->pts[2][0][2];
            D_00306320.pos.x = c->unk1C[0];
            D_00306320.pos.y = c->unk1C[1];
            D_00306320.pos.z = c->unk1C[2];
        }
        break;
    case 5:
        D_00306320.target.x = c->pts[2][0][0];
        D_00306320.target.y = c->pts[2][0][1];
        D_00306320.target.z = c->pts[2][0][2];
        break;
    }
}
f32 func_00191BD0(f32 x);       /* the fraction */
#include "message.h"
void func_003415E0(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);

/* The camera n further along c's path. */
#ifndef VERSION_F2
RoomCam *func_0058E3B0(RoomCam *c, u8 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        c = &D_003AEF50.cams[c->next];
    }
    return c;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
RoomCam *func_0058E3B0(RoomCam *c, u8 n) {
    s32 var_a2;

    u8 *var_a0;

    var_a0 = (u8 *)c;
    var_a2 = 0;
    while (var_a2 < (n & 0xFF)) {
        var_a2 += 1;
        var_a0 = (u8 *)&D_003AEF50 + (FIELD(var_a0, u8, 0x166) * 0x198) + 0x30;
    }
    return (RoomCam *)var_a0;
}
#endif

/* Sets the camera on a path (cameras of type 8): how far along it (the camera's number and the part of the way to
   the next), eased; the eye and the target go along curves between the points. */
void func_0058F230(RoomCam *c);
#ifdef NON_MATCHING   /* first draft */
void func_0058F230(RoomCam *c) {
    Vec3 p;
    Vec3 tan;
    Vec3 q;
    Vec3 out;
    f32 a;
    f32 b;
    f32 t;

    func_00345480();
    D_003AEF50.unk10 = c->pathPos + func_00590240(c, 0);
    if (D_003AEF50.unk18 == c->head) {
        D_003AEF50.unk8 += (D_003AEF50.unk10 - D_003AEF50.unk8) / 6.0f;
        c = func_0058E3B0(D_003AEF50.unk18, (u32)D_003AEF50.unk8);
    } else {
        D_003AEF50.unk18 = c->head;
        D_003AEF50.unk8 = D_003AEF50.unk10;
    }
    a = (f32)100000 * func_00191BD0(D_003AEF50.unk8);
    b = (f32)100000 - a;
    t = a / (f32)100000;
    p.x = c->pts[1][0][0];
    p.y = c->pts[1][0][1];
    p.z = c->pts[1][0][2];
    tan.x = c->unk168[0];
    tan.y = c->unk168[1];
    tan.z = c->unk168[2];
    q.x = c->pts[1][1][0];
    q.y = c->pts[1][1][1];
    q.z = c->pts[1][1][2];
    func_003415E0(&p, &tan.x, &q, &out, t);
    D_00306320.pos.x = c->unk1C[0] = out.x;
    D_00306320.pos.y = c->unk1C[1] = out.y;
    D_00306320.pos.z = c->unk1C[2] = out.z;
    if (c->unk4[2] != c->unk4[3]) {
        D_00306320.roll = c->unk4[2] + (s32)(a * (c->unk4[3] - c->unk4[2]) / (f32)100000);
    } else {
        D_00306320.roll = c->unk4[2];
    }
    if (c->unk14 != c->unk18) {
        D_00306320.fov = (b * c->unk14 + a * c->unk18) / (a + b);
    } else {
        D_00306320.fov = c->unk14;
    }
    p.x = c->pts[2][0][0];
    p.y = c->pts[2][0][1];
    p.z = c->pts[2][0][2];
    tan.x = c->unk174[0];
    tan.y = c->unk174[1];
    tan.z = c->unk174[2];
    q.x = c->pts[2][1][0];
    q.y = c->pts[2][1][1];
    q.z = c->pts[2][1][2];
    func_003415E0(&p, &tan.x, &q, &out, t);
    D_00306320.target.x = out.x;
    D_00306320.target.z = out.z;
    D_00306320.target.y = out.y;
}
#endif
void func_00345740(void);

#ifdef PLATFORM_PC
#include "model.h"
#include "object.h"
#include "pcport.h"
/* The third-person camera takes the place of a camera that nothing holds; all of the room that any camera shows is shown then. */
#ifdef VERSION_F2
void pc_show_camera(void) {       /* (its func_0058E7B0 is in f2g5841E0.c) */
    RoomCams *t = &D_003AEF50;
#else
static void show_camera(RoomCams *t) {
#endif
    DrawObjFull *p = (DrawObjFull *)D_00476DD0 + t->unk24;
    static u8 was;
    u16 i;
    u16 k;

    if (t->unk6 == 0 && t->unk3 != 0xFF && p->model != NULL
        && pc_camera_step(p->unk38, ((f32 **)((u8 *)p->model + 0x820))[0xB] + 12, &D_00306320.pos.x, &D_00306320.target.x, &D_00306320.fov, &D_00306320.roll)) {
        for (k = 0; k < D_00470090.nParts; k++) {
            for (i = 0; i < t->count; i++) {
                if (((s32 *)t->cams[i].unk154)[k >> 5] & (1 << (k & 0x1F))) {
                    D_00470090.partFlags[k] |= 1;
                }
            }
        }
        memset(&D_0048AC10[0x290], 0, 4);
        t->unk4 = 0;            /* (no cut) */
        was = 1;
    } else if (was) {
        was = 0;
        t->unk3 = 0xFF;         /* (the fixed camera's parts and lights again) */
    }
    func_00345740();
}
#ifdef VERSION_F2
#define SHOW_CAMERA() pc_show_camera()
#else
#define SHOW_CAMERA() show_camera(t)
#endif
#else
#define SHOW_CAMERA() func_00345740()
#endif

/* Once a frame: picks the camera (the one held by unk6, else the highest-priority one whose
   zone our player is in, keeping the current one among equals); a new camera waits up to 8
   frames when it ranks below the old one, then gets its lights, the room parts it shows and its
   switches, and starts by its type. */
void func_0058E7B0(void);
#ifdef NON_MATCHING   /* first draft */
void func_0058E7B0(void) {
    RoomCams *t = &D_003AEF50;
    RoomCam *c;
    u16 i;
    u16 k;
    u8 sel;
    u8 best;

    D_003AEF50.unk4 = 0;
    if (D_003AEF50.unk0 == 0) {
        return;
    }
    sel = 0xFF;
    if (D_003AEF50.unk6 != 0) {
        sel = D_003AEF50.cur;
    } else {
        for (i = 0, best = sel; i < t->count; i++) {
            c = &t->cams[i];
            if (c->off == 0 || func_0058F720(i, c) != 1) {
                continue;
            }
            if (best == 0xFF) {
                best = c->unk167;
                sel = i;
            } else if (best == c->unk167) {
                if (t->unk3 == i) {
                    sel = i;
                }
            } else if (best < c->unk167) {
                best = c->unk167;
                sel = i;
            }
        }
    }
    if (sel == 0xFF) {
        sel = 0;
        if (t->unk3 != 0xFF) {
            SHOW_CAMERA();
            return;
        }
    }
    if (t->unk3 == sel) {
        if (t->unk26 < 0xFF) {
            t->unk26++;
        }
    } else {
        if (t->unk3 != 0xFF) {
            if (t->cams[sel].unk167 < t->cams[t->unk3].unk167 && t->unk26 < 8) {
                t->unk26++;
                SHOW_CAMERA();
                return;
            }
            t->unk4 = 1;
        }
        t->unk3 = sel;
        t->unk26 = 0;
        func_0067FEB0(t->cams[sel].unk3);
        for (k = 0; k < D_00470090.nParts; k++) {
            D_00470090.partFlags[k] &= ~1;
            if (((s32 *)t->cams[sel].unk154)[k >> 5] & (1 << (k & 0x1F))) {
                D_00470090.partFlags[k] |= 1;
            }
        }
        memcpy(t->unk1C, t->cams[sel].unk188, 8);
    }
    c = &t->cams[sel];
    for (k = 0; k < 4; k++) {
        if (c->unk190 & (1 << k)) {
            D_0048AC10[0x290 + k] = 1;
        } else {
            D_0048AC10[0x290 + k] = 0;
        }
    }
    switch (c->type) {
    case 1:
        t->unk18 = c;
        func_0058EC70(c);
        break;
    case 8:
        func_0058F230(c);
        break;
    default:
        func_0058ED80(c);
        break;
    }
    SHOW_CAMERA();
}
#endif

#include "message.h"

/* A message's camera: keys for the eye and for the target (0x38 bytes an entry; the time of the
   one after is 0xFFFF at the end). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    Vec3 pos;           /* 0x04 */
    u8 unk10[4];
    f32 fov;            /* 0x14 */
    s32 roll;           /* 0x18 */
    f32 tan[3];         /* 0x1C: (for the curve to the next key) */
    u8 unk28[8];
    f32 rollEase;       /* 0x30: not 0: the roll eases (func_00341550) */
    f32 fovEase;        /* 0x34: the same for the field of view */
} CamKey;

typedef union {
    struct {
        Mat44 view;
        Camera cam;
    } v;
    u128 q[11];
} ViewCam;              /* D_003062E0 and D_00306320 together (copied by 16 bytes) */

extern CamKey *D_0023BD48;      /* the eye's key now */
extern CamKey *D_0023BD4C;      /* the target's */
void func_003415E0(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);
f32 func_00341550(f32 from, f32 to, f32 t, f32 ease);
s32 func_001B6980(s32 flag);
void func_00345740(void);

/* Each frame of a message: the camera between its keys. */
void func_00590400(void);
#ifdef NON_MATCHING   /* the early return's own branch, a doubled sub.s and a nop after the copy loop (171 vs 176) */
void func_00590400(void) {
    ViewCam c;
    CamKey *e;
    f32 t;
    s32 d;

    if (D_0023BD48 != NULL) {
    if (D_0023BD4C == NULL) {
        return;
    }
    c = *(ViewCam *)&D_003062E0;
    e = D_0023BD48;
    if (e[1].time == 0xFFFF) {
        c.v.cam.pos = e->pos;
        c.v.cam.fov = e->fov;
        c.v.cam.roll = e->roll;
    } else {
        d = e[1].time - e->time;
        if (d == 0) {
            t = 1.0f;
        } else {
            t = (f32)(D_0035FFD0.frames - e->time) / (f32)d;
        }
        func_003415E0(&e->pos, e->tan, &e[1].pos, &c.v.cam.pos, t);
        if (e->roll != e[1].roll) {
            if (e->rollEase != 0.0f) {
                c.v.cam.roll = (s32)func_00341550(e->roll, e[1].roll, t, e->rollEase) & 0xFFFF;
            } else {
                c.v.cam.roll = e->roll + (s32)(t * (e[1].roll - e->roll));
            }
        } else {
            c.v.cam.roll = e->roll;
        }
        if (e->fov != e[1].fov) {
            if (e->fovEase != 0.0f) {
                c.v.cam.fov = func_00341550(e->fov, e[1].fov, t, e->fovEase);
            } else {
                c.v.cam.fov = e->fov + t * (e[1].fov - e->fov);
            }
        } else {
            c.v.cam.fov = e->fov;
        }
    }
    e = D_0023BD4C;
    if (e[1].time == 0xFFFF) {
        c.v.cam.target = e->pos;
    } else {
        d = e[1].time - e->time;
        if (d == 0) {
            t = 1.0f;
        } else {
            t = (f32)(D_0035FFD0.frames - e->time) / (f32)d;
        }
        func_003415E0(&e->pos, e->tan, &e[1].pos, &c.v.cam.target, t);
    }
    if (func_001B6980(0x2B) == 0) {
        *(ViewCam *)&D_003062E0 = c;
        func_00345740();
    }
    }
}
#endif

#include "options.h"

/* A message's cut: 12 channels of keys over time (func_005907C0 starts one). */
typedef struct {
    f32 val;            /* 0x00 */
    f32 time;           /* 0x04 */
    f32 in;             /* 0x08 */
    f32 out;            /* 0x0C */
} CutKey;

typedef struct {
    s8 on;              /* 0x00 */
    u8 unk1[3];
    f32 time;           /* 0x04 */
    f32 end;            /* 0x08 */
    CutKey *keys[12];   /* 0x0C: each channel's key now (NULL: none) */
    f32 val[12];        /* 0x3C: 0 roll (radians), 1-3 the eye, 4 the lens, 5-7 the target;
                                 8 isn't interpolated */
} CutWork;

extern CutWork D_0035FF60;
extern f32 D_00239E18;          /* 2 pi */
extern f32 D_00239EAC;
f32 func_001A42E0(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 func_00590AE0(f32 lens);

/* Each frame of a message: the cut's channels at their time, then the camera from them. */
void func_005908A0(void) {
    CutKey *k;
    f32 step;
    s32 i;

    if (D_0035FF60.on == 0) {
        return;
    }
    if (D_00306590.unkC != 0) {
        step = 1.0f;
    } else {
        step = 0.5f;
    }
    if (D_0035FF60.time <= D_0035FF60.end) {
        for (i = 0; i < 12; i++) {
            k = D_0035FF60.keys[i];
            if (k == NULL) {
                continue;
            }
            if (i == 8) {
                D_0035FF60.val[i] = k->val;
            } else {
                D_0035FF60.val[i] = func_001A42E0(D_0035FF60.time, k[0].val, k[0].time, k[0].out,
                                                  k[1].val, k[1].time, k[1].in);
            }
            if (!(D_0035FF60.time + step < k[1].time)) {
                D_0035FF60.keys[i]++;
            }
        }
        D_0035FF60.time += step;
    }
    if (func_001B6980(0x2B) == 0) {
        D_00306320.pos.x = D_0035FF60.val[1];
        D_00306320.pos.y = D_0035FF60.val[2];
        D_00306320.pos.z = D_0035FF60.val[3];
        D_00306320.target.x = D_0035FF60.val[5];
        D_00306320.target.y = D_0035FF60.val[6];
        D_00306320.target.z = D_0035FF60.val[7];
        D_00306320.roll = (u32)(65536.0f * D_0035FF60.val[0] / D_00239E18 + 0.5f) & 0xFFFF;
        D_00306320.fov = func_00590AE0(D_0035FF60.val[4]) / D_00239EAC;
        func_00345740();
    }
}

f32 func_00191B40(f32 x);

/* A lens as an angle, in degrees. */
f32 func_00590AE0(f32 lens) {
    extern f32 D_00239EA0;
    extern f32 D_00239EA4;
    extern f32 D_00239EA8;
    f32 r;

    if (0.0f == lens) {
        lens = 1.0f;
    }
    r = 2.0f * func_00191B40(D_00239EA4 / (D_00239EA0 * lens));
    r *= D_00239EA8;
    return r;
}

void func_00345480(void);
void func_0018F7C0(f32 *m);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);

/* Fixed camera c: its place, angles and lens; then what it looks at. */
void func_0058EC70(RoomCam *c) {
    f32 m[16];
    f32 v[3];

    func_00345480();
    D_00306320.pos.x = c->pts[1][0][0];
    D_00306320.pos.y = c->pts[1][0][1];
    D_00306320.pos.z = c->pts[1][0][2];
    D_00306320.unk64 = c->unk4[0];
    D_00306320.unk68 = c->unk4[1];
    D_00306320.roll = c->unk4[2];
    D_00306320.fov = c->unk14;
    func_0018F7C0(m);
    func_00340210(D_00306320.unk64, D_00306320.unk68, 0, m);
    v[1] = 0.0f;
    v[0] = 0.0f;
    v[2] = -D_00306320.unk54;
    func_001913A0(&D_00306320.target.x, v, m);
    D_00306320.target.x = c->pts[2][0][0];
    D_00306320.target.y = c->pts[2][0][1];
    D_00306320.target.z = c->pts[2][0][2];
}

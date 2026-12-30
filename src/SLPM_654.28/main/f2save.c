#include "common.h"
#ifdef VERSION_F2
/* File 2's save screens that File 1 doesn't have, and what its save holds: three parts, each scrambled by itself, that are read and written one at a time. hddwork.c and savescreens.c have the rest. */
#include "options.h"
#include "object.h"
#include "mcjob.h"
#include "hddwork.h"

typedef struct {
    u16 magic;              /* 0x9012 */
    u16 key;
    u16 sum;
    u8 unk6[10];            /* (at random) */
} PartHead;

/* Who plays, in words: shown when a game that was left is there. */
typedef struct {
    char scenario[0x80];
    char character[0x80];
    char costume[0x40];
} GameNames;

typedef struct {
    PartHead head;
    u8 options[0x10];
    u8 unk20[0x10];
    u8 system[0x2000];      /* D_00301D60 */
} SystemPart;               /* 0x2030 bytes */

typedef struct {
    PartHead head;
    u8 game[0x8380];        /* D_002FAD60 (0x7800 bytes) */
    GameNames names;
} GamePart;                 /* 0x84D0 */

typedef struct {
    PartHead head;
    u8 net[0x10000];        /* D_00324580 (0x8000) */
    u8 net2[0x40];          /* D_00334580 */
} NetPart;                  /* 0x10050 */

typedef struct {
    SystemPart system;
    GamePart game;
    NetPart net;
} Save;

/* The save as File 1 writes it. */
#define F1_SAVE_SIZE 0x3FCC8

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
char *strcpy(char *d, const char *s);
u32 strlen(const char *s);
s32 sprintf(char *s, const char *f, ...);
s32 func_001A8AD0(s32 ovl, s32 a);
u16 func_001ADEF0(s32 a);
void func_001AEC40(void (*draw)(void));
void func_001AECB0(void (*draw)(void));
s32 func_001AF500(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4380(u32 color);
void func_001B43C0(char *s);
void func_001B9410(void);
void func_001BE7A0(void);
void func_001BE830(s32 port, s32 buf);
void func_001BEA60(s32 port, s32 buf, s32 flags);
void func_001BED20(s32 port, s32 buf);
void func_001BF110(s32 port);
s32 func_001BF5B0(void);
s32 func_001BF5C0(s32 port);
void func_001BF5E0(void);
char **func_001C01E0(s32 id);
s32 func_001C1EB0(HddWork *w);
s32 func_001C37F0(HddWork *w);
void func_001C38E0(void *s);
s32 func_001C39A0(void *s);
void func_001C3BB0(void);
void func_001C3BC0(void);
s32 func_0034B080(s32 n);
s32 func_006AAFC0(s32 n);
void func_001C0940(s32 mode, s32 kind);
void func_001C3510(void *b);
void func_001C3700(void *b);
void func_001C3790(void *b);

void F2_func_001AFF60(void *file1);
void F2_func_001B0150(void *file1);
void F2_func_006BB4C0(char *s);
void F2_func_001BFCB0(s32 which, s32 clear);
void F2_func_001C65F0(void);
s32 F2_func_001C6AF0(HddWork *w);
void F2_func_001C6B00(HddWork *w);
void F2_func_001C6BE0(HddWork *w);
s32 F2_func_001C6DC0(HddWork *w);
s32 F2_func_001C6E20(HddWork *w);
s32 F2_func_001C6EA0(HddWork *w);
void F2_func_001C6EF0(HddWork *w);
void F2_func_001C7050(void *part, s32 size, s32 mode);
s32 F2_func_001C7230(void *part, s32 size, s32 mode);
s32 F2_func_001C7480(void *part);

extern s32 D_0023BA18;
extern u8 D_00306646[];         /* (Options) save by itself */
extern u8 F2_D_00313878[];      /* (Options) a game that was left is there */
extern u8 F2_D_0031387C[];
extern u8 *F2_D_00313890[], *F2_D_00313894[], *F2_D_00313898[];     /* the network's part, where it lies */
extern GameNames F2_D_003164D0;
extern DrawObjFull D_00476DD0[];
extern u8 D_00306390[0x10];
extern u8 D_002FAD60[], D_00301D60[], D_00324580[], D_0032C580[], D_00334580[];

/* The second and third of the save's files instead of the first, for the job that was just started. */
void F2_func_001BFCB0(s32 which, s32 clear) {
    SaveDesc *d = D_00217560[D_00308D80.layout];
    s32 i;

    which += MAIN_FILE;
    sprintf(D_00308D80.path, "%s/%s", D_00308D80.dir, d->files[which].name);
    D_00308D80.size = d->files[which].size;
    D_00308D80.skip = 0;
    for (i = MAIN_FILE; i < 7; i++) {
        if (i != which) {
            D_00308D80.skip |= 1 << i;
        }
    }
    if (clear != 0) {
        memset((void *)D_00308D80.buf, 0, D_00308D80.size);
    }
}

/* The part `which` is written. */
#define WRITE_GAME(w, m) \
    (w)->which = 1; \
    (w)->step = 7; \
    (w)->msg = m; \
    F2_func_001C6B00(w); \
    func_001BED20((w)->unk24, F2_func_001C6AF0(w)); \
    F2_func_001BFCB0(1, 0);

/* In play: the game is saved to go on with later. */
s32 F2_func_001C3D20(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->which = 1;
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->step = 1;
        w->msg = 8;
        func_001BEA60(w->unk24, w->buf2, 1);
        F2_func_001BFCB0(1, 0);
        w->unk10 = 0x3C;
        F2_D_00313878[0] = 0;
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
            w->which = 0;
            ASK_SAVE(w, 0xA, 0, 2)
            break;
        case MC_UNFORMATTED:
            w->which = 0;
            ASK_SAVE(w, 0xE, 1, 2)
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case 0:
            func_001BF5E0();
            if (F2_func_001C6E20(w) == 0 && F2_func_001C7480((void *)w->buf2) != 0) {
                w->which = 1;
                ASK_SAVE(w, 0x3A, 2, 2)
                func_001AEC40(F2_func_001C65F0);
                break;
            }
            /* fallthrough */
        case MC_BAD_SAVE:
            WRITE_GAME(w, 0x3B)
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 2:
        switch (w->sub) {
        case 0:
            func_001BE7A0();
            w->unkE0 = 0;
            w->sub++;
            break;
        case 1:
            if (func_001BF5C0(0) == 0) {
                func_001AECB0(F2_func_001C65F0);
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 0x62;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (func_001C1EB0(w) != 0) {
                func_001C3BB0();
                w->yesNo = 0;
                func_001AECB0(F2_func_001C65F0);
                if (w->cursor != 0) {
                    return 0;
                }
                switch (w->unk3C) {
                case 0:
                    if (func_001BF5B0() == MC_UNFORMATTED) {
                        w->which = 0;
                        ASK_SAVE(w, 0xE, 1, 2)
                    } else {
                        w->step = 5;
                        w->msg = 0x14;
                        F2_func_001C6BE0(w);
                        func_001BED20(w->unk24, w->buf1);
                    }
                    break;
                case 1:
                    w->step = 4;
                    w->msg = 0xF;
                    func_001BF110(w->unk24);
                    break;
                case 2:
                    WRITE_GAME(w, 0x3B)
                    break;
                }
                w->unk14 = D_0023BA18;
                w->unk10 = D_0023BA18;
            } else {
                MOVE_CURSOR(w)
            }
            break;
        }
        break;
    case 4:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->step = 5;
            w->msg = 0x14;
            F2_func_001C6BE0(w);
            func_001BED20(w->unk24, w->buf1);
            break;
        case MC_BROKEN:
            w->msg = 0x10;
            w->step = 0x62;
            w->error = 1;
            break;
        default:
            w->step = 0x63;
            w->error = r & 0xFF;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 5:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->which = 1;
            w->step = 7;
            func_001BED20(w->unk24, F2_func_001C6AF0(w));
            F2_func_001BFCB0(1, 0);
            w->error = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 0x62;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 2;
            w->unk3C = 1;
            ASK(w)
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 7:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x3F;
            w->step = 0x61;
            w->error = 0;
            func_001BF5E0();
            F2_D_0031387C[0] = 0;
            w->unk10 = 0x1E;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 0x62;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 2;
            w->unk3C = 1;
            ASK(w)
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 0x61:
        if (--w->unk10 == 0) {
            return 0;
        }
        break;
    case 0x62:
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
    return 1;
}

/* Going on with the game that was left. */
s32 F2_func_001C44C0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = 8;
        func_001BEA60(w->unk24, w->buf2, 1);
        F2_func_001BFCB0(1, 0);
        w->unk10 = 0x3C;
        F2_D_00313878[0] = 0;
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_UNFORMATTED:
        case MC_NO_SAVE:
            w->msg = 0x40;
            w->error = 1;
            w->step = 0x63;
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case MC_BAD_SAVE:
            w->msg = 0x34;
            w->error = 1;
            w->step = 0x63;
            break;
        case 0:
            func_001BF5E0();
            if (F2_func_001C6E20(w) == 0) {
                if (F2_func_001C7480((void *)w->buf2) == 0) {
                    D_00308D80.result = MC_BROKEN;
                    w->msg = 0x40;
                    w->error = 1;
                    w->step = 0x63;
                } else {
                    w->msg = 0x18;
                    w->step = 10;
                    ASK(w)
                    func_001AEC40(F2_func_001C65F0);
                }
            } else {
                D_00308D80.result = MC_BROKEN;
                w->msg = 0x34;
                w->error = 1;
                w->step = 0x63;
            }
            break;
        default:
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x40;
                break;
            }
            w->error = 1;
            w->step = 0x63;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 10:
        if (w->pressed & 0x20) {
            func_001C3BB0();
            w->yesNo = 0;
            if (w->cursor != 1) {
                func_001C3790((void *)w->buf2);
                F2_D_00313878[0] = 1;
            }
            func_001AECB0(F2_func_001C65F0);
            return 0;
        }
        MOVE_CURSOR(w)
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
    return 1;
}

/* Saving after a scenario or from the title: the system's part, then the emptied game's. */
s32 F2_func_001C4810(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->step = 1;
        w->msg = 8;
        if (w->mode == 2 && func_001AF500() == 0) {
            func_001BEA60(w->unk24, w->buf2, 1);
            F2_func_001BFCB0(1, 0);
            w->step = 10;
        } else {
            func_001BEA60(w->unk24, w->buf1, 0);
            if (w->mode == 3) {
                w->which = 1;
            } else {
                w->which = 0;
            }
            F2_func_001C6B00(w);
        }
        break;
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
            F2_func_001C6BE0(w);
            ASK_SAVE(w, 0xA, 0, 2)
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            F2_func_001C6BE0(w);
            ASK_SAVE(w, 0xE, 1, 2)
            break;
        case 0:
        case MC_BAD_SAVE:
            if (w->mode == 3) {
                WRITE(w, 5)
                break;
            }
            func_001BF5E0();
            w->msg = 0x13;
            if (w->mode == 2 && func_001AF500() == 0 && F2_func_001C7480((void *)w->buf2) != 0) {
                func_001AEC40(F2_func_001C65F0);
                w->msg = 0x3A;
            }
            ASK_SAVE(w, w->msg, 2, 2)
            break;
        default:
            SAY_ERROR(w, r)
            return 1;
        }
        break;
    case 2:
        switch (w->sub) {
        case 0:
            func_001BE7A0();
            w->unkE0 = 0;
            w->sub++;
            break;
        case 1:
            if (func_001BF5C0(0) == 0) {
                func_001AECB0(F2_func_001C65F0);
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (func_001C1EB0(w) != 0) {
                func_001AECB0(F2_func_001C65F0);
                func_001C3BB0();
                w->yesNo = 0;
                if (w->cursor != 0) {
                    return 0;
                }
                switch (w->unk3C) {
                case 0:
                    WRITE(w, 5)
                    break;
                case 1:
                    w->step = 4;
                    w->msg = 0xF;
                    func_001BF110(w->unk24);
                    break;
                case 2:
                    WRITE(w, 5)
                    break;
                }
                w->unk14 = D_0023BA18;
                w->unk10 = D_0023BA18;
            } else {
                MOVE_CURSOR(w)
            }
            break;
        }
        break;
    case 4:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            WRITE(w, 5)
            break;
        case MC_BROKEN:
            w->msg = 0x10;
            w->step = 6;
            w->error = 1;
            break;
        default:
            w->step = 0x63;
            w->error = r & 0xFF;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 5:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            func_001BF5E0();
            F2_D_0031387C[0] = 0;
            if ((w->mode == 3 || w->mode == 2) && func_001AF500() == 0) {
                WRITE(w, 7)
                F2_func_001BFCB0(1, 0);
                w->which = 1;
                F2_func_001C6B00(w);
            }
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 2;
            w->unk3C = 1;
            ASK(w)
            break;
        default:
            SAY_ERROR(w, r)
            return 1;
        }
        w->unk14 = D_0023BA18;
        break;
    case 7:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x15;
            w->step = 6;
            w->error = 0;
            func_001BF5E0();
            F2_D_0031387C[0] = 0;
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 2;
            w->unk3C = 1;
            ASK(w)
            break;
        default:
            SAY_ERROR(w, r)
            return 1;
        }
        w->unk14 = D_0023BA18;
        break;
    case 10:
        switch (func_001BF5B0()) {
        case -1:
            break;
        case 0:
            F2_func_001C6E20(w);
            /* fallthrough */
        default:
            w->step = 1;
            w->msg = 8;
            func_001BEA60(w->unk24, w->buf1, 0);
            w->which = 0;
            F2_func_001C6B00(w);
            w->which = 1;
            F2_func_001C6B00(w);
            w->which = 0;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 6:
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
    return 1;
}

s32 F2_func_001C50A0(HddWork *w) {
    return 0;
}

/* File 1's save: what it unlocks here. */
s32 F2_func_001C5630(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = 0x27;
        func_001BEA60(w->unk24, w->buf2, 1);
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_UNFORMATTED:
        case MC_NO_SAVE:
            w->msg = 0x28;
            w->step = 0x63;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case 0:
            if (F2_func_001C6EA0(w) == 0) {
                F2_func_001C6EF0(w);
                w->msg = 0x42;
            } else {
                w->msg = 0x2A;
                D_00308D80.result = MC_BROKEN;
            }
            w->step = 0x63;
            w->error = 1;
            break;
        default:
            w->step = 0x63;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x29;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x28;
                break;
            }
            break;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            func_001C3BB0();
            return 0;
        }
        break;
    }
    return 1;
}

/* The other way: what File 2 unlocks there, written into File 1's save. */
s32 F2_func_001C5800(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->step = 1;
        w->which = 0;
        w->msg = 8;
        func_001BEA60(w->unk24, w->buf2, 1);
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_UNFORMATTED:
        case MC_NO_SAVE:
            w->msg = 0x28;
            w->step = 0x63;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = 0x63;
            w->error = 1;
            break;
        case 0:
            if (func_001C37F0(w) == 0) {
                w->msg = 0x2C;
                w->step = 2;
                ASK(w)
                func_001BE7A0();
                w->unkE0 = 0;
            } else {
                w->msg = 0x2A;
                w->step = 0x63;
                w->error = 1;
            }
            break;
        default:
            w->step = 0x63;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x29;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x28;
                break;
            }
            return 1;
        }
        break;
    case 2:
        if (func_001BF5C0(0) == 0) {
            w->yesNo = 0;
            w->unkE0 = 1;
            w->msg = 0x44;
            w->step = 0x63;
            w->error = 1;
        } else if (func_001C1EB0(w) != 0) {
            func_001C3BB0();
            w->yesNo = 0;
            if (w->cursor == 0) {
                w->step = 3;
                w->msg = 0x2B;
                func_001BED20(w->unk24, w->buf1);
            } else {
                w->msg = 0x45;
                w->step = 0x63;
                w->error = 1;
            }
        } else {
            MOVE_CURSOR(w)
        }
        break;
    case 3:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x15;
            w->step = 0x63;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 0x63;
            w->error = 1;
            break;
        default:
            w->step = 0x63;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x29;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x28;
                break;
            }
            return 1;
        }
        w->unk14 = D_0023BA18;
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
    return 1;
}

/* "Again?", as savescreens.c TRY_AGAIN. */
#define AGAIN(message, yes, what, first, answer) \
    switch (w->step) { \
    case 0: \
        w->msg = message; \
        ASK(w) \
        first \
        w->step++; \
        /* fallthrough */ \
    case 1: \
        if (w->pressed & 0x20) { \
            answer \
            w->yesNo = 0; \
            if (w->cursor == yes) { \
                func_001C0940(w->mode, what); \
                return 1; \
            } \
            return 0; \
        } \
        MOVE_CURSOR(w) \
        break; \
    } \
    return 1;

s32 F2_func_001C5B90(HddWork *w) {
    AGAIN(D_00306590.unk0 == 0 ? 0x37 : 0x35, 1, 1, , func_001C3BB0();)
}

s32 F2_func_001C5DF0(HddWork *w) {
    AGAIN(0x38, 1, 2, , func_001C3BB0();)
}

/* What saving now means, under the question. */
void F2_func_001C6030(void) {
    HddWork *w = D_0023BBE0;
    char **line;
    s32 x, y;

    func_001B4300(0x14);
    func_001B4380(0x80808080);
    x = w->x;
    y = w->y + 0x50;
    for (line = func_001C01E0(0x48); *line != NULL; line++) {
        func_001B4320(x, y);
        func_001B43C0(*line);
        y += 0x14;
    }
}

/* Save? */
s32 F2_func_001C60C0(HddWork *w) {
    AGAIN(0x47, 0, 1, if (func_001AF500() == 0) func_001AEC40(F2_func_001C6030);,
          w->msg = 0; func_001C3BB0(); if (func_001AF500() == 0) func_001AECB0(F2_func_001C6030);)
}

/* The game that is in the save: difficulty, what it was started with, scenario, character, costume, time played. */
void F2_func_001C65F0(void) {
    HddWork *w = D_0023BBE0;
    GamePart *p = (GamePart *)w->buf2;
    char text[0x80];
    char **t;
    char **more;
    s32 x, y;
    s32 n;
    s32 hours, minutes, seconds;
    s32 frames;

    func_001B4300(0x14);
    func_001B4380(0x80808080);
    y = w->y + 0x78;
    x = w->x + 0x28;
    t = func_001C01E0(0x41);
    more = F2_func_001C1D00();
    func_001B4320(x, y);
    func_001B43C0(t[0]);
    func_001B43C0(more[p->game[5]]);
    t++;
    n = 0;
    more = F2_func_001C1D20();
    if (p->game[10] & 1) {
        y += 0x14;
        func_001B4320(x, y);
        func_001B43C0(t[0]);
        func_001B43C0(more[2]);
        t++;
        n++;
    }
    if (p->game[10] & 8) {
        y += 0x14;
        func_001B4320(x, y);
        func_001B43C0(t[0]);
        func_001B43C0(more[3]);
        t++;
        n++;
    }
    t += 2 - n;
    func_001B4320(x, y + 0x14);
    func_001B43C0(t[0]);
    func_001B43C0(p->names.scenario);
    func_001B4320(x, y + 0x28);
    func_001B43C0(t[1]);
    func_001B43C0(p->names.character);
    func_001B4320(x, y + 0x3C);
    func_001B43C0(t[2]);
    func_001B43C0(p->names.costume);
    frames = *(s32 *)&p->game[0];
    hours = frames / 108000;
    if (hours >= 1000) {
        seconds = minutes = 59;
        hours = 999;
    } else {
        minutes = frames % 108000 / 1800;
        seconds = frames % 108000 % 1800 / 30;
    }
    func_001B4320(x, y + 0x50);
    func_001B43C0(t[3]);
    sprintf(text, "%d:%02d:%02d", hours, minutes, seconds);
    func_001B43C0(text);
}

void F2_func_001C6860(u8 *options) {
    memcpy(options, D_00306390, 0x10);
}

/* Writes the names down, before the game is saved. */
void F2_func_001C6870(void) {
    s32 n;

    if (func_001A8AD0(2, 0) != 0) {
        strcpy(F2_D_003164D0.scenario, F2_func_001C1EC0(func_0034B080(D_00306590.unk1A)));
        F2_func_006BB4C0(F2_D_003164D0.character);
        if (D_00476DD0[0].unkBB4 == 0) {
            strcpy(F2_D_003164D0.costume, F2_func_001C17D0(D_00476DD0[0].unkB98));
        } else if ((n = func_006AAFC0(D_00476DD0[0].unkBB4 - 1)) >= 0) {
            strcpy(F2_D_003164D0.costume, F2_func_001C1800(n));
        } else {
            F2_D_003164D0.costume[0] = 0;
        }
    }
}

void F2_func_001C6940(void) {
    memset(&F2_D_003164D0, 0, sizeof(GameNames));
}

void F2_func_001C6960(GamePart *p) {
    memset(p->game, 0, 0x7800);
    memcpy(p->game, D_002FAD60, 0x7800);
    memset(&p->names, 0, sizeof(GameNames));
    memcpy(&p->names, &F2_D_003164D0, sizeof(GameNames));
}

void F2_func_001C6A10(NetPart *p) {
    if (F2_D_00313890[0] == NULL || F2_D_00313898[0] == NULL) {
        F2_D_00313890[0] = D_00324580;
        F2_D_00313894[0] = D_0032C580;
        F2_D_00313898[0] = D_00334580;
    }
    memcpy(p->net, F2_D_00313890[0], 0x8000);
    memcpy(p->net2, F2_D_00313898[0], 0x40);
}

s32 F2_func_001C6AF0(HddWork *w) {
    return w->buf1;
}

/* One part, made in its place in buf1. */
void F2_func_001C6B00(HddWork *w) {
    Save *s = (Save *)w->buf1;

    switch (w->which) {
    case 0:
        F2_func_001C6860(s->system.options);
        func_001C3510(s->system.system);
        F2_func_001C7050(&s->system, sizeof(SystemPart), w->mode);
        break;
    case 1:
        F2_func_001C6960(&s->game);
        F2_func_001C7050(&s->game, sizeof(GamePart), w->mode);
        break;
    case 2:
        F2_func_001C6A10(&s->net);
        F2_func_001C7050(&s->net, sizeof(NetPart), w->mode);
        break;
    }
}

/* All three. */
void F2_func_001C6BE0(HddWork *w) {
    Save *s = (Save *)w->buf1;

    F2_func_001C6860(s->system.options);
    func_001C3510(s->system.system);
    F2_func_001C7050(&s->system, sizeof(SystemPart), w->mode);
    F2_func_001C6960(&s->game);
    F2_func_001C7050(&s->game, sizeof(GamePart), w->mode);
    F2_func_001C6A10(&s->net);
    F2_func_001C7050(&s->net, sizeof(NetPart), w->mode);
}

void F2_func_001C6C80(u8 *options) {
    memcpy(D_00306390, options, 0x10);
    func_001B9410();
}

/* The network's part isn't copied to where it is kept but beside the room's data. */
void F2_func_001C6D20(NetPart *p) {
    u8 *b = D_00306590.roomBuf;

    memset(b, 0, 0x10040);
    F2_D_00313890[0] = b;
    F2_D_00313898[0] = F2_D_00313890[0] + 0x8000;
    F2_D_00313894[0] = F2_D_00313898[0] + 0x100;
    memcpy(F2_D_00313890[0], p->net, 0x8000);
    memcpy(F2_D_00313898[0], p->net2, 0x40);
}

/* What was read into buf2: 0 fine, -1 it is damaged. */
s32 F2_func_001C6DC0(HddWork *w) {
    SystemPart *p = (SystemPart *)w->buf2;

    if (F2_func_001C7230(p, sizeof(SystemPart), w->mode) < 0) {
        return -1;
    }
    F2_func_001C6C80(p->options);
    func_001C3700(p->system);
    return 0;
}

s32 F2_func_001C6E20(HddWork *w) {
    return F2_func_001C7230((void *)w->buf2, sizeof(GamePart), w->mode) < 0 ? -1 : 0;
}

s32 F2_func_001C6E50(HddWork *w) {
    NetPart *p = (NetPart *)w->buf2;

    if (F2_func_001C7230(p, sizeof(NetPart), w->mode) < 0) {
        return -1;
    }
    F2_func_001C6D20(p);
    return 0;
}

s32 F2_func_001C6EA0(HddWork *w) {
    u8 *p = (u8 *)w->buf2;

    if (F2_func_001C7230(p, F1_SAVE_SIZE, w->mode) < 0) {
        return -1;
    }
    F2_func_001AFF60(p + 0x108);
    return 0;
}

void F2_func_001C6EF0(HddWork *w) {
    F2_func_001AFF60((u8 *)w->buf2 + 0x108);
}

#define NEXT_KEY(k) \
    if ((k) == 0) { \
        (k) = 1; \
    } \
    (k) = (k) * 0xB0 % 0xFF53;

/* Scrambles a part (mode 5: File 1's save, its way) and adds it up. */
void F2_func_001C7050(void *part, s32 size, s32 mode) {
    PartHead *h = part;
    u8 *b = part;
    u16 *p;
    u16 k;
    s32 i, n;

    if (mode == 5) {
        func_001C38E0(part);
        return;
    }
    n = size;
    for (i = 0; i < 16; i++) {
        *b++ = func_001ADEF0(1);
        n--;
    }
    p = (u16 *)b;
    h->magic = 0x9012;
    h->sum = 0;
    k = h->key;
    for (i = 0; i < n / 2; i++) {
        h->sum += *p;
        *p ^= k;
        p++;
        NEXT_KEY(k)
    }
}

/* The other way: -2 its sum is wrong. */
s32 F2_func_001C7230(void *part, s32 size, s32 mode) {
    PartHead *h = part;
    u16 *p;
    u16 k;
    u16 sum;
    s32 i;

    if (mode == 5) {
        return func_001C39A0(part);
    }
    k = h->key;
    p = (u16 *)((u8 *)part + 0x10);
    sum = 0;
    for (i = 0; i < (size - 0x10) / 2; i++) {
        *p ^= k;
        sum += *p;
        p++;
        NEXT_KEY(k)
    }
    return h->sum != sum ? -2 : 0;
}

/* Whether there is a game in it. */
s32 F2_func_001C7480(void *part) {
    return strlen(((GamePart *)part)->names.scenario) != 0;
}
#endif

#include "common.h"
#include "options.h"
#include "game.h"
#include "mcjob.h"
#include "hddwork.h"

/* The screens that save and load once the game runs (hddwork.c has the first ones), and what a save
   holds. */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_001B6E80(s32 id, s32 bank);
void func_001BE7A0(void);
void func_001BE830(s32 port, s32 buf);
void func_001BEA60(s32 port, s32 buf, s32 flags);
void func_001BED20(s32 port, s32 buf);
void func_001BF110(s32 port);
s32 func_001BF5B0(void);
s32 func_001BF5C0(s32 port);
void func_001BF5E0(void);
s32 func_001BF5F0(s32 port);
void func_001C0940(s32 mode, s32 kind);
s32 func_001C1EB0(HddWork *w);
void func_001C3150(GAME_T(HddWork *w, void));
void func_001C33F0(GAME_T(HddWork *w, void));
F2_ONLY(s32 F2_func_001C6DC0(HddWork *w);)
F2_ONLY(s32 F2_func_001C6E50(HddWork *w);)
F2_ONLY(void F2_func_001BFCB0(s32 which, s32 clear);)
void func_001C3630(HddWork *w);
s32 func_001C37F0(HddWork *w);
void func_001C3860(HddWork *w);
void func_001C3BB0(void);
void func_001C3BC0(void);

extern s32 D_0023BA18;
extern u8 D_002F88B0[0x30];     /* how the game was started */
extern u8 D_002F88D2[];
extern u8 D_00306646[];         /* (Options) save by itself */
extern u8 D_00306658[];         /* (Options) there is a game to go on with */
extern u8 D_0030665C[];
extern u8 D_002FAD60[0x7000];

/* The message and the choice; File 2 has them drawn every frame (hddwork.c func_001C0C20). */
#define DRAW(w) F1_ONLY(func_001C3150(w); func_001C33F0(w);)

/* Loading, asked for: look for the save, ask, read it. */
s32 func_001C1400(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C1400(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step = 1;
        w->msg = 8;
        func_001BEA60(w->unk24, GAME(w->buf1, w->buf2), GAME(1, 0));
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
        case MC_UNFORMATTED:
            w->msg = 7;
            w->step = 4;
            w->error = 1;
            break;
        case MC_BROKEN:
        case MC_BAD_SAVE:
            w->msg = 9;
            w->step = 4;
            w->error = 1;
            break;
        case 0:
            w->msg = 0x22;
            ASK(w)
            w->step++;
            w->sub = 0;
            break;
        default:
            w->step = 4;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
                w->msg = 6;
                break;
            case 3:
            case 4:
                w->msg = 7;
                break;
            }
            break;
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
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 4;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & 0x20) {
                func_001C3BB0();
                w->yesNo = 0;
                if (w->cursor != 0) {
                    return 0;
                }
                func_001BE830(w->unk24, w->buf2);
                w->step++;
                w->msg = 3;
            } else {
                MOVE_CURSOR(w)
            }
            break;
        }
        break;
    case 3:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            if (GAME(func_001C37F0(w), F2_func_001C6DC0(w)) == 0) {
#ifdef VERSION_F2
                if (w->mode == 1) {     /* the network's part too */
                    func_001BE830(w->unk24, w->buf2);
                    F2_func_001BFCB0(2, 0);
                    w->step = 6;
                    break;
                }
#endif
                w->msg = 0x20;
                func_001BF5E0();
                w->error = 0;
                w->step = 5;
            } else {
                w->msg = 4;
                w->error = 5;
                w->error = 1;
                w->unkE0 = 1;
                w->step = 4;
            }
            break;
        case MC_BROKEN:
            w->step = 4;
            w->error = 1;
            w->msg = 4;
            break;
        default:
            SAY_ERROR(w, r)
            w->step = 4;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 4:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            func_001C3BB0();
            return 0;
        }
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
#ifdef VERSION_F2
    case 6:
        switch (func_001BF5B0()) {
        case -1:
            break;
        case 0:
            F2_func_001C6E50(w);
            /* fallthrough */
        default:
            w->msg = 0x20;
            func_001BF5E0();
            D_00308D80.result = 0;
            w->error = 0;
            w->step = 5;
            break;
        }
        w->unk14 = D_0023BA18;
        break;
#endif
    }
    DRAW(w)
    return 1;
}
#endif

/* Going on with a game: the save is read, and written again without it. */
s32 func_001C1840(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C1840(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        w->step++;
        w->msg = 8;
        D_002F88D2[0] = 0;
        func_001BEA60(w->unk24, w->buf1, 1);
        w->unk10 = 0x3C;
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_UNFORMATTED:
        case MC_NO_SAVE:
            w->msg = 7;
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
            func_001BE830(w->unk24, w->buf2);
            w->step++;
            w->msg = 0x26;
            func_001BF5E0();
            break;
        default:
            w->error = r & 0xFF;
            w->step = 0x63;
            switch (w->error) {
            case 1:
                w->msg = 5;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 7;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            if (func_001C37F0(w) == 0) {
                if (D_002F88D2[0] == 0) {
                    return 0;
                }
                w->msg = 0x23;
                D_00306658[0] = 0;
                func_001C3630(w);
                func_001BED20(w->unk24, w->buf1);
                w->error = 0;
                w->step++;
            } else {
                D_00306646[0] = 0;
                w->msg = 0x34;
                w->error = 5;
                w->error = 1;
                w->step = 0x63;
            }
            break;
        case MC_BROKEN:
            w->msg = 0x34;
            w->error = 1;
            w->step = 0x63;
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 3:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x24;
            w->error = 0;
            return 0;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 0x63;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 6;
            w->step = 0x63;
            w->error = 1;
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            D_00306646[0] = 0;
            func_001C3BB0();
            return 0;
        }
        break;
    }
    DRAW(w)
    return 1;
}
#endif

/* Whether the choice was confirmed (in play by the game's own reading of the pad). */
#ifdef NON_MATCHING   /* registers */
s32 func_001C1EB0(HddWork *w) {
    if (w->mode != 3) {
        if (w->pressed & 0x20) {
            return 1;
        }
        return 0;
    } else {
        if (D_0048BF60.unkC0 & 0x20) {
            return 1;
        }
        return 0;
    }
}
#endif

/* Writes the save. */
#define SAVE(w, st) \
    (w)->step = st; \
    (w)->msg = 0x14; \
    func_001C3630(w); \
    func_001BED20((w)->unk24, (w)->buf1);

/* Saving, asked for. */
s32 func_001C1F00(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_001C1F00(HddWork *w) {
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
        func_001BEA60(w->unk24, w->buf1, 0);
        /* fallthrough */
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
            ASK_SAVE(w, 0xA, 0, 2)
            break;
        case MC_BROKEN:
            w->msg = 9;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            ASK_SAVE(w, 0xE, 1, 2)
            break;
        case 0:
        case MC_BAD_SAVE:
            if (w->mode == 3) {
                SAVE(w, 5)
            } else {
                ASK_SAVE(w, 0x13, 2, 2)
            }
            break;
        default:
            SAY_ERROR(w, r)
            w->unk14 = D_0023BA18;
            break;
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
                w->unkE0 = 1;
                w->msg = 5;
                w->step = 6;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (func_001C1EB0(w) != 0) {
                func_001C3BB0();
                w->yesNo = 0;
                if (w->cursor != 0) {
                    return 0;
                }
                switch (w->unk3C) {
                case 0:
                    w->step = 5;
                    w->msg = 0x14;
                    func_001C3860(w);
                    func_001C3630(w);
                    func_001BED20(w->unk24, w->buf1);
                    break;
                case 1:
                    w->step = 4;
                    w->msg = 0xF;
                    func_001BF110(w->unk24);
                    break;
                case 2:
                    SAVE(w, 5)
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
    case 3:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
            SAVE(w, 5)
            break;
        case MC_BROKEN:
            w->msg = 0x16;
            w->step = 6;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            ASK_SAVE(w, 0xE, 1, 2)
            break;
        case 0:
            if (w->mode == 3) {
                SAVE(w, 5)
            } else {
                ASK_SAVE(w, 0x13, 2, 2)
            }
            break;
        default:
            SAY_ERROR(w, r)
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 4:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->step = 5;
            w->msg = 0x14;
            func_001C3860(w);
            func_001C3630(w);
            func_001BED20(w->unk24, w->buf1);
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
            w->step++;
            w->error = 0;
            func_001BF5E0();
            D_0030665C[0] = 0;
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
            break;
        }
        w->unk14 = D_0023BA18;
        break;
    case 6:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
    DRAW(w)
    return 1;
}
#else
void func_001AECB0(void (*draw)(void));
void F2_func_001C65F0(void);
void F2_func_001C6B00(HddWork *w);
void F2_func_001C6BE0(HddWork *w);

/* (File 2: the network's part; F2_func_001C4810 and F2_func_001C3D20 are the others) */
s32 func_001C1F00(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->step = 1;
        func_001BEA60(w->unk24, w->buf1, 0);
        w->which = 2;
        F2_func_001C6B00(w);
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
            WRITE(w, 5)
            F2_func_001BFCB0(2, 0);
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
                D_00308D80.result = MC_BROKEN;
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
                    D_00308D80.result = MC_BROKEN;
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
#endif
#endif

/* The option to save by itself turned on (or off again when it can't): a first save. */
s32 func_001C25F0(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C25F0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->unk3C = 0;
        w->msg = 8;
        func_001BEA60(w->unk24, w->buf1, 1);
        w->step = 2;
        break;
    case 1:
        switch (w->sub) {
        case 0:
            func_001BE7A0();
            w->unkE0 = 0;
            w->sub++;
            break;
        case 1:
            if (func_001BF5C0(0) == 0) {
                w->unkE0 = 1;
                D_00306646[0] ^= 1;
                w->msg = 5;
                w->step = 5;
                w->error = 1;
                w->yesNo = 0;
                break;
            }
            if (w->pressed & 0x20) {
                func_001C3BB0();
                w->yesNo = 0;
                if (w->cursor != 0) {
                    D_00306646[0] ^= 1;
                    return 0;
                }
                switch (w->unk3C) {
                case 0:
                    w->step = 4;
                    w->msg = 0x14;
                    func_001C3860(w);
                    func_001C3630(w);
                    func_001BED20(w->unk24, w->buf1);
                    break;
                case 1:
                    w->step = 3;
                    w->msg = 0xF;
                    func_001BF110(w->unk24);
                    break;
                case 2:
                    SAVE(w, 4)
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
    case 2:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case MC_NO_SAVE:
            ASK_SAVE(w, 0xA, 0, 1)
            break;
        case MC_BROKEN:
            D_00306646[0] ^= 1;
            w->msg = 0x16;
            w->step = 5;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            ASK_SAVE(w, 0xE, 1, 1)
            break;
        case 0:
        case MC_BAD_SAVE:
            ASK_SAVE(w, 0x13, 2, 1)
            break;
        default:
            D_00306646[0] ^= 1;
            SAY_ERROR(w, r)
            break;
        }
        break;
    case 3:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->step = 4;
            w->msg = 0x14;
            func_001C3860(w);
            func_001C3630(w);
            func_001BED20(w->unk24, w->buf1);
            break;
        case MC_BROKEN:
            D_00306646[0] ^= 1;
            w->msg = 0x10;
            w->step = 5;
            w->error = 1;
            break;
        default:
            D_00306646[0] ^= 1;
            SAY_ERROR(w, r)
            goto said;
        }
        w->unk14 = D_0023BA18;
        break;
    case 4:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x15;
            w->step++;
            w->error = 0;
            func_001BF5E0();
            D_0030665C[0] = 0;
            break;
        case MC_BROKEN:
            D_00306646[0] ^= 1;
            w->msg = 0x16;
            w->step++;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            w->msg = 0xE;
            w->step = 1;
            w->sub = 0;
            w->unk3C = 1;
            ASK(w)
            break;
        default:
            D_00306646[0] ^= 1;
            SAY_ERROR(w, r)
            goto said;
        }
        w->unk14 = D_0023BA18;
        break;
    case 5:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
said:
    DRAW(w)
    return 1;
}
#endif

/* Saving by itself. */
s32 func_001C2BC0(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C2BC0(HddWork *w) {
    s32 r;

    switch (w->step) {
    case 0:
        if (D_00306646[0] == 0) {
            return 0;
        }
        if (w->loaded == 0) {
            w->step = 0x63;
            w->error = 5;
            break;
        }
        w->unk3C = 0;
        w->msg = 8;
        func_001BEA60(w->unk24, w->buf1, 1);
        w->step++;
        break;
    case 1:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
        case MC_BAD_SAVE:
            if (func_001BF5F0(0) != 0) {        /* another card */
                w->msg = 0x2F;
                w->error = 0;
                w->unkE0 = 1;
                D_00306646[0] = 0;
                w->step = 0x63;
                w->unk10 = 0x3C;
            } else {
                w->msg = 0x23;
                w->error = 0;
                func_001C3630(w);
                func_001BED20(w->unk24, w->buf1);
                w->step++;
            }
            break;
        default:
            switch (r) {
            case MC_NO_SAVE:
            case MC_UNFORMATTED:
                w->msg = 0x2F;
                break;
            case MC_BROKEN:
                w->msg = 0x30;
                break;
            }
            D_00306646[0] = 0;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x2C;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x2F;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (r = func_001BF5B0()) {
        case -1:
            break;
        case 0:
            w->msg = 0x24;
            w->error = 0;
            w->step = 0x62;
            w->unk10 = 0x3C;
            D_0030665C[0] = 0;
            break;
        case MC_BROKEN:
            D_00306646[0] = 0;
            w->msg = 0x25;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = 1;
            break;
        case MC_UNFORMATTED:
            D_00306646[0] = 0;
            w->msg = 0x2E;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = 1;
            break;
        default:
            D_00306646[0] = 0;
            w->step = 0x63;
            w->unk10 = 0x3C;
            w->error = r & 0xFF;
            switch (w->error) {
            case 1:
                w->msg = 0x2C;
                break;
            case 2:
            case 3:
            case 4:
                w->msg = 0x2F;
                break;
            }
            goto said;
        }
        w->unk14 = D_0023BA18;
        break;
    case 0x62:
        if (--w->unk10 == 0) {
            return 0;
        }
        break;
    case 0x63:
        if (w->pressed & 0xFFF0) {
            func_001C3BB0();
            return 0;
        }
        break;
    }
said:
    DRAW(w)
    return 1;
}
#endif

/* After a save that failed: try again? */
#define TRY_AGAIN(message, what) \
    switch (w->step) { \
    case 0: \
        w->msg = message; \
        ASK(w) \
        w->step++; \
        /* fallthrough */ \
    case 1: \
        if (w->pressed & 0x20) { \
            func_001C3BB0(); \
            w->yesNo = 0; \
            if (w->cursor == 1) { \
                func_001C0940(w->mode, what); \
                return 1; \
            } \
            return 0; \
        } \
        MOVE_CURSOR(w) \
        break; \
    } \
    F1_ONLY(func_001C3150(w); func_001C33F0(w);) \
    return 1;

s32 func_001C2EE0(HddWork *w);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C2EE0(HddWork *w) {
    TRY_AGAIN(D_00306590.unk0 == 0 ? 0x37 : 0x35, 1)
}
#endif

/* After a load. */
s32 func_001C3020(HddWork *w) {
    TRY_AGAIN(0x38, 2)
}

/* ---- what a save holds ---- */

typedef struct {
    u8 stat, second, minute, hour, pad, day, month, year;
} CdClock;              /* (each in BCD) */

typedef struct {
    u8 weekday;         /* 0x00: 0 Sunday */
    u8 second;
    u8 minute;
    u8 hour;
    u8 day;             /* 0x04 */
    u8 month;
    u16 year;           /* 0x06 */
    u8 options[0x10];   /* 0x08: D_00306390 */
    s8 autoSave;        /* 0x18 */
    s8 inGame;          /* 0x19: `game` is one to go on with */
    u8 unk1A[0x100 - 0x1A];
} SaveHead;

typedef struct {
    u8 system[0x10000];     /* 0x00000: D_00301D60 (0x4234 bytes) */
    u8 game[0x7000];        /* 0x10000: D_002FAD60 */
    u8 start[0x30];         /* 0x17000: D_002F88B0 */
    u8 unk17030[0x2FBC0 - 0x17030];
    u8 net[0x8000];         /* 0x2FBC0: D_00324580 */
    u8 net2[0x40];          /* 0x37BC0: D_00334580 */
} SaveBody;

typedef struct {
    u16 magic;          /* 0x0: 0x6756 */
    u16 key;            /* 0x2 */
    u16 sum;            /* 0x4 */
    u16 unk6;
    u16 data[0x1FE5C];  /* 0x8: SaveHead, SaveBody, scrambled */
} SaveData;

extern CdClock D_0023BBD0;      /* when the clock can't be read */
extern u8 D_00306390[0x10];
extern u8 D_00301D60[0x4234];
extern u8 D_00324580[0x8000];
extern u8 D_00334580[0x40];
s32 sceCdReadClock(CdClock *c);
void func_001BFF68(CdClock *c);
u16 func_001ADEF0(s32 a);
void func_001B9410(void);

/* The clock from Japan's time to the console's own time zone (libscf). */
void func_001BFF68(CdClock *c);
#ifdef NON_MATCHING   /* the PC's clock is local already */
void func_001BFF68(CdClock *c) {
}
#endif

#define BCD(x) (((x) >> 4 & 0xF) * 10 + ((x) & 0xF))

/* When it was saved. */
void func_001BD9D0(SaveHead *h);
#ifdef NON_MATCHING   /* first draft */
void func_001BD9D0(SaveHead *h) {
    CdClock c;

    if (sceCdReadClock(&c) == 0) {
        memcpy(&c, &D_0023BBD0, 8);
    }
    func_001BFF68(&c);
    h->year = BCD(c.year) + 2000;
    h->month = BCD(c.month);
    h->day = BCD(c.day);
    h->hour = BCD(c.hour);
    h->minute = BCD(c.minute);
    h->second = BCD(c.second);
    h->weekday = (h->day + (h->year + h->year / 4 - h->year / 100 + h->year / 400
                            + (h->month * 13 + 8) / 5)) % 7;
}
#endif

void func_001C34C0(SaveHead *h) {
    memcpy(h->options, D_00306390, 0x10);
    h->autoSave = D_00306646[0];
    h->inGame = 0;
}

void func_001C3510(SaveBody *b) {
    memset(b, 0, GAME(0x10000, 4));
    memcpy(b, D_00301D60, GAME(0x4234, 0x1474));
}

void func_001C3550(SaveHead *h, SaveBody *b);
#ifdef NON_MATCHING   /* registers */
void func_001C3550(SaveHead *h, SaveBody *b) {
    h->inGame = D_00306658[0];
    memset((u8 *)b + 0x10000, 0, 0x1FBC0);
    memcpy((u8 *)b + 0x10000, D_002FAD60, 0x7000);
    memcpy((u8 *)b + 0x17000, D_002F88B0, 0x30);
}
#endif

void func_001C35D0(SaveBody *b) {
    memcpy((u8 *)b + 0x2FBC0, D_00324580, 0x8000);
    memcpy((u8 *)b + 0x37BC0, D_00334580, 0x40);
}

void func_001C38E0(SaveData *s);

/* Everything into buf1. */
void func_001C3630(HddWork *w) {
    u8 *s = (u8 *)w->buf1;
    SaveHead *h = (SaveHead *)(s + 8);
    SaveBody *b = (SaveBody *)(s + 0x108);

    func_001BD9D0(h);
    func_001C34C0(h);
    func_001C3510(b);
    func_001C3550(h, b);
    func_001C35D0(b);
    func_001C38E0((SaveData *)s);
}

/* And back. */
void func_001C36A0(SaveHead *h) {
    memcpy(D_00306390, h->options, 0x10);
    func_001B9410();
    D_00306646[0] = h->autoSave;
    D_00306658[0] = h->inGame;
}

void func_001C3700(SaveBody *b) {
    memcpy(D_00301D60, b, GAME(0x4234, 0x1474));
}

void func_001C3720(SaveBody *b) {
    memcpy(D_002FAD60, (u8 *)b + 0x10000, 0x7000);
    memcpy(D_002F88B0, (u8 *)b + 0x17000, 0x30);
    D_002F88D2[0] = D_00306658[0];
}

#ifndef VERSION_F2
void func_001C3790(SaveBody *b) {
    memcpy(D_00324580, (u8 *)b + 0x2FBC0, 0x8000);
    memcpy(D_00334580, (u8 *)b + 0x37BC0, 0x40);
}
#else
extern u8 F2_D_003164D0[0x140];

/* (File 2: the game that was left, and the names that go with it) */
void func_001C3790(void *part) {
    memcpy(D_002FAD60, (u8 *)part + 0x10, 0x7800);
    memcpy(F2_D_003164D0, (u8 *)part + 0x8390, 0x140);
}
#endif

s32 func_001C39A0(SaveData *s);

/* What was read into buf2: 0 fine, -1 it is damaged. */
#ifdef NON_MATCHING   /* registers */
#ifdef VERSION_F2
s32 F2_func_001C7230(void *part, s32 size, s32 mode);
void F2_func_001C7050(void *part, s32 size, s32 mode);
void F2_func_001B0150(void *file1);

/* (File 1's save: checked, changed and made ready to be written again) */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C37F0(HddWork *w) {
    u8 *to;

    if (F2_func_001C7230((void *)w->buf2, 0x3FCC8, w->mode) < 0) {
        return -1;
    }
    to = (u8 *)w->buf1;
    memcpy(to, (void *)w->buf2, 0x3FCC8);
    F2_func_001B0150(to + 0x108);
    F2_func_001C7050(to, 0x3FCC8, w->mode);
    return 0;
}
#endif
#else
s32 func_001C37F0(HddWork *w) {
    SaveData *s = (SaveData *)w->buf2;
    SaveBody *b = (SaveBody *)((u8 *)s + 0x108);

    if (func_001C39A0(s) < 0) {
        return -1;
    }
    func_001C36A0((SaveHead *)((u8 *)s + 8));
    func_001C3700(b);
    func_001C3720(b);
    func_001C3790(b);
    return 0;
}
#endif
#endif

/* A new save: no game to go on with. */
void func_001C3860(HddWork *w) {
    switch (w->mode) {
    case 0:
    case 1:
        D_00306658[0] = 0;
        memset(D_002FAD60, 0, 0x7000);
        memset(D_002F88B0, 0, 0x30);
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}

#define NEXT_KEY(k) \
    if ((k) == 0) { \
        (k) = 1; \
    } \
    (k) = (k) * 0xB0 % 0xFF53;

/* Scrambles the save (each half-word with the next of a series that starts at random) and adds it up. */
void func_001C38E0(SaveData *s);
#ifdef NON_MATCHING   /* first draft */
void func_001C38E0(SaveData *s) {
    u16 *p = s->data;
    u16 k;
    s32 i;

    k = func_001ADEF0(1);
    s->magic = 0x6756;
    s->key = k;
    s->sum = 0;
    s->unk6 = 0;
    for (i = 0; i < 0x1FE5C; i++) {
        s->sum += *p;
        *p ^= k;
        p++;
        NEXT_KEY(k)
    }
}
#endif

/* The other way: -1 not a save, -2 its sum is wrong. */
s32 func_001C39A0(SaveData *s);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C39A0(SaveData *s) {
    u16 *p;
    u16 k;
    u16 sum;
    u16 want;
    s32 i;

    if (s->magic != 0x6756) {
        return -1;
    }
    k = s->key;
    sum = 0;
    want = s->sum;
    p = s->data;
    for (i = 0; i < 0x1FE5C; i++) {
        *p ^= k;
        sum += *p;
        p++;
        NEXT_KEY(k)
    }
    return want == sum ? 0 : -2;
}
#endif

/* The menu's sounds. */
void func_001C3BB0(void) {
    func_001B6E80(0, 0);
}

void func_001C3BC0(void) {
    func_001B6E80(2, 0);
}

extern s8 D_00306391[], D_00306392[], D_00306393[], D_00306394[], D_00306395[], D_00306396[], D_00306397[];
extern s8 D_00306595[], D_00306599[], D_0030659A[], D_003065BC[], D_003065BD[], D_003065BE[], D_003065BF[],
    D_003065C0[];
void func_001AE9D0(s32 x, s32 y);
void func_001B6D70(s32 sound);
void func_001B6DA0(s32 vol);
void func_001B6E30(s32 vol);

/* The options as they were saved take effect. */
void func_001B9410(void);
#ifdef NON_MATCHING   /* first draft */
void func_001B9410(void) {
    D_00306595[0] = D_00306390[0];
    D_00306599[0] = D_00306391[0];
    D_0030659A[0] = D_00306392[0];
    D_003065BC[0] = D_00306393[0];
    D_003065BF[0] = D_00306394[0];
    D_003065BD[0] = D_00306396[0];
    D_003065BE[0] = D_00306397[0];
    D_003065C0[0] = D_00306395[0];
    func_001AE9D0(D_003065BD[0], D_003065BE[0]);
    func_001B6D70((u8)D_00306595[0]);
    func_001B6DA0((u8)D_0030659A[0]);
    func_001B6E30((u8)D_00306599[0]);
}
#endif

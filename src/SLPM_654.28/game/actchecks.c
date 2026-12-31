#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "motion.h"
#include "model.h"
#include "actions.h"

/* GAME.BIN: what comes after each of a character's actions (act[1]), asked every frame before the
   action itself: 1 when another one was started. Players' only ask the pad when they are not
   puppets (type 0). charmove.c has the common ones. */

/* (as in charmove.c) */
typedef struct {
    u16 s[16];          /* 1, 2 turning (left, right); 3 forward ... */
} StepSet;

typedef struct {
    s32 flags;          /* 0x00 */
    u8 unk4[0x40];
} WeaponFlags;

/* A ladder's zone (an Aot of kind 6). */
typedef struct LadderZone {
    u8 unk0[0x24];
    s32 top;            /* 0x24: its height */
    struct LadderZone *prev;    /* 0x28 */
    struct LadderZone *next;
    u8 type;            /* 0x30: 6 */
    u8 unk31[0x4C - 0x31];
    s32 kind;           /* 0x4C: 3 the ladder; 2 and 6 what is at its top */
    s32 shut;           /* 0x50: bit 0 its top, bit 1 its foot */
    s32 id;             /* 0x54 */
    u8 unk58[8];
    s32 model;          /* 0x60: its room model */
} LadderZone;

extern StepSet D_006DD930[];
extern WeaponFlags D_006E5940[];
extern s16 D_003967F4[][0x1E];  /* per item: (+0) how many are left */
extern s16 D_0023BD88;          /* how many zones are free */
extern LadderZone *D_0023BD90;  /* the zones */
extern u8 D_00470090[];
extern DrawObjFull D_00476DD0[];
extern f32 D_006D58F0[][6];     /* (percent) an NPC's luck, by unkB99 and condition */
extern f32 D_006E6C30[];        /* (percent) an NPC's chance to struggle, by character */
u16 func_001ADEF0(s32 a);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s32 a F2_ARG(s32 bone));
void func_0018FAB0(f32 *out, const void *m);
void func_005405F0(u32 n, s32 on, u8 player);
u16 func_0055CEF0(DrawObjFull *o, void *set, u16 m);
void func_00581560(s32 item);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C6170(s32 i);
s32 func_0061AE30(DrawObjFull *o);
s32 func_0061C490(DrawObjFull *o, u8 set);
s32 func_0061C4F0(DrawObjFull *o, u8 set);
s32 func_0061C580(DrawObjFull *o, s32 a);
s32 func_0061C590(DrawObjFull *o, u8 set);
s32 func_0061C650(DrawObjFull *o, u8 set);
s32 func_0061CCF0(DrawObjFull *o, u8 set);
s32 func_0061CE50(DrawObjFull *o);
s32 func_0061CF40(DrawObjFull *o);
s32 func_0061D090(DrawObjFull *o);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_0061DF00(DrawObjFull *o);
s32 func_0061E3E0(DrawObjFull *o);
s32 func_0061E3F0(DrawObjFull *o);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00634260(DrawObjFull *o, u8 a);
void func_00639D30(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, s32 kind);
void func_0064E360(DrawObjFull *o, s32 a, s32 b);

s32 func_00550E90(u8 id);
u8 func_00631110(DrawObjFull *o);

/* What is at the top of ladder id: 2 or 6; -1 nothing. */
#ifdef NON_MATCHING   /* close */
s32 func_00550E90(u8 id) {
    LadderZone *z;

    if (D_0023BD88 == 0x80) {
        return -1;
    }
    for (z = D_0023BD90; z != NULL; z = z->prev) {
        if (z->type == 6 && z->id == id && (z->kind == 2 || z->kind == 6)) {
            return z->kind;
        }
    }
    return -1;
}
#endif

/* Whether o has reached an end of the ladder it is on (up 0: the top, else the foot): 1 not yet, 0 there
   but it's shut, 2 there, 3 there with a hatch. */
s32 func_00550F10(s32 up, DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_00550F10(s32 up, DrawObjFull *o) {
    LadderZone *z;
    LadderZone *at;
    Vec3 pos;

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    at = NULL;
    for (z = D_0023BD90; z != NULL; z = z->prev) {
        if (z->type == 6 && z->kind == 3 && z->model == (u8)o->unkABB) {
            at = z;
        }
    }
    if (at == NULL) {
        return 0;
    }
    func_0018FAB0(&pos.x, D_00470090 + at->model * 0x40 + 0xB20);
    if (!(up & 0xFF)) {
        if (at->top - o->unk38[1] < 25.0f) {
            if (at->shut & 1) {
                return 0;
            }
            return ((f32)func_00550E90(at->id) == 6.0f) ? 3 : 2;
        }
        return 1;
    }
    if (o->unk38[1] - pos.y < 75.0f) {
        return (at->shut & 2) ? 0 : 2;
    }
    return 1;
}
#endif

u16 func_0055D060(DrawObjFull *o, u16 m) {
    return func_0055CEF0(o, o->motions[1], m);
}

/* How hard an NPC in someone's grip struggles this frame (10 or 0). */
u8 func_00631110(DrawObjFull *o) {
    u8 n = 0;

    if ((s32)D_0048BF60.timeF % FRAMES(10) == 0
        && (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < D_006E6C30[o->unkB98]) {
        n = 10;
    }
    return n;
}

/* How hard o struggles this frame: directions 1, buttons 2 (both 3). */
#ifndef VERSION_F2
u8 func_00630FC0(DrawObjFull *o) {
    u8 n = 0;

    if (o->type == 0 && func_001AF4D0() == GAME(1, 2) && o->isNpc != 0) {
        return func_00631110(o);
    }
    if (o->ctrl.pressed & 0xF) {
        n++;
    }
    if (o->ctrl.pressed & 0x230) {
        n += GAME(2, 1);
    }
    return n;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_00630FC0(DrawObjFull *o) {
    s32 var_v0_2;
    u8 var_s0;

    u8 var_v0;

    var_s0 = 0;
    if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0)) {
        return func_00631110(o);
    }
    var_v0_2 = o->ctrl.pressed & 0x230;
    if (o->ctrl.pressed & 0xF) {
        var_s0 = 2 & 0xFF;
        var_v0_2 = o->ctrl.pressed & 0x230;
    }
    var_v0 = var_s0;
    if (var_v0_2 != 0) {
        var_v0 = (var_s0 + 1) & 0xFF;
    }
    return var_v0;
}
#endif

/* Someone held who has the means to break free at once (weapon flag 0x800, with some left): unkCDD
   bit 7, which counts each struggle twice. */
#ifndef VERSION_F2
s32 func_00630E90(DrawObjFull *o) {
    if (o->act[0] != 5) {
        return 0;
    }
    if (!(o->unkBA4 & 0x800000)) {
        return 0;
    }
    if (o->type == 0 && func_001AF4D0() == 1 && o->isNpc != 0 && (o->unkBA4 & 0x800000)) {
        o->ctrl.cur |= 0x440;
    }
    if ((o->ctrl.cur & 0x440) && o->unkC7C != 0 && (D_006E5940[(u16)o->unkCA8].flags & 0x800)
        && D_003967F4[o->unkC7C & 0xFF][0] != 0) {
        o->unkCDD = (s8)o->unkCDD | ~0x7F;
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00630E90(DrawObjFull *o) {
    u32 temp_v1;

    if (o->act[0] != 5) {
        
                return 0;
    }
    if (!(o->unkBA4 & 0x800000)) {
        return 0;
    }
    if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0) && (o->unkBA4 & 0x800000)) {
        o->ctrl.cur |= 0x440;
    }
    if (o->ctrl.cur & 0x440) {
        if (o->unkC7C != 0) {
            temp_v1 = D_006E5940[(u16)o->unkCA8].flags;
            if (temp_v1 & 0x800) {
                if (temp_v1 & 0x400000) {
                    
                            return 0;
                }
                if (*D_003967F4[o->unkC7C & 0xFF] != 0) {
                    o->unkCDD = (s8)o->unkCDD | ~0x7F;
                    return 1;
                }
                
                        return 0;
            }
        }

        return 0;
    }
    return 0;
}
#endif

/* Struggling: what is left of unkCDD (the low 7 bits), down to 0. */
s8 func_00631060(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s8 func_00631060(DrawObjFull *o) {
    s8 n;
    s32 k;
    s32 c;

    func_00630E90(o);
    c = (s8)o->unkCDD;
    n = c & 0x7F;
    k = (c & 0x80) ? 2 : 1;
    n = n - (s8)(k * (s8)func_00630FC0(o));
    if (n <= 0) {
        n = 0;
    }
    o->unkCDD = ((s8)o->unkCDD & 0x80) | n;
    return (s8)o->unkCDD & 0x7F;
}
#endif

/* From walking to turning on the spot (left / right held). */
#ifndef VERSION_F2
s32 func_0061CD90(DrawObjFull *o, u8 set) {
    if (!(o->unkBA0 & GAME(0x2000, 0x800000))) {
        return 0;
    }
    if (o->ctrl.cur & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006DD932[];
extern u8 D_006DD934[];

s32 func_0061CD90(DrawObjFull *o, u8 set) {
    if (!(o->unkBA0 & 0x800000)) {
        return 0;
    }
    if (o->ctrl.cur & 8) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD932 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        o->act[0] = 1;
        o->act[1] = (u8)FIELD((D_006DD934 + ((set & 0xFF) * 0x18)), u16, 0);
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

/* Dashing ends with the button or the direction let go (step 0xFF when hurt or it can't stop short). */
s32 func_0061EBA0(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        if (o->unkB9B >= 2) {
            o->act[2] = 0xFF;
            return 1;
        }
        if (o->unk174 == 1) {
            o->act[2] = 0xFF;
            return 1;
        }
        GO_ON(o, 0x32);
        return 1;
    }
    if (!(o->ctrl.cur & 0x10)) {
        GO_ON(o, 0x32);
        return 1;
    }
    return 0;
}

s32 func_0061EEE0(DrawObjFull *o) {
    if (o->ctrl.cur & 1) {
        GO_ON_AT(o, 0xC, 1, 0);
        return 1;
    }
    return 0;
}

/* At the foot of a ladder: off it, through the door behind if there is one. */
s32 func_0061E400(DrawObjFull *o) {
    func_00631760(o, 0, 0);
    if (func_0061D7A0(o, 0) != 0) {
        func_0064C620(o, 3);
        return 1;
    }
    return 0;
}

/* On a ladder (0x34 still, 0xF up, 0x10 down): the pad, and its ends (0x35 off at the top, 0x63
   through a hatch). */
s32 func_0061E460(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_0061E460(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x34:
        if (o->ctrl.cur & 1) {
            switch (func_00550F10(0, o) & 0xFF) {
            case 0:
                GO_ON(o, 0x34);
                break;
            case 1:
                GO_ON(o, 0xF);
                break;
            case 2:
                GO_ON(o, 0x35);
                break;
            case 3:
                GO_ON(o, 0x63);
                break;
            }
        }
        if (o->ctrl.cur & 2) {
            switch (func_00550F10(1, o) & 0xFF) {
            case 0:
                GO_ON(o, 0x34);
                break;
            case 1:
                GO_ON(o, 0x10);
                break;
            case 2:
                func_0061E400(o);
                break;
            }
        }
    default:
        return 0;
    case 0xF:
        if (o->act[2] == 3) {
            if (o->ctrl.cur & 2) {
                GO_ON(o, 0x10);
                return 1;
            }
            if (!(o->ctrl.cur & 1)) {
                GO_ON(o, 0x34);
                return 1;
            }
            switch (func_00550F10(0, o) & 0xFF) {
            case 0:
                GO_ON(o, 0x34);
                break;
            case 2:
                GO_ON(o, 0x35);
                break;
            case 3:
                GO_ON(o, 0x63);
                break;
            }
            return 0;
        }
        return 0;
    case 0x10:
        if (o->act[2] == 3) {
            if (o->ctrl.cur & 1) {
                GO_ON(o, 0xF);
                return 1;
            }
            if (!(o->ctrl.cur & 2)) {
                GO_ON(o, 0x34);
                return 1;
            }
            switch (func_00550F10(1, o) & 0xFF) {
            case 0:
                GO_ON(o, 0x34);
                break;
            case 2:
                func_0061E400(o);
                break;
            }
            return 0;
        }
        return 0;
    }
}
#endif

s32 func_0054E830(DrawObjFull *o) {
    u8 was = o->unkCDD;

    if (o->unkC != 0) {
        o->unkC--;
    } else {
        func_00634260(o, 6);
        o->unkC = 0x3C;
    }
    if (was != func_00631060(o)) {
        GO_ON(o, 0xD8);
    }
    return 0;
}

s32 func_0054E8C0(DrawObjFull *o) {
    if (o->unkC != 0) {
        o->unkC--;
    } else {
        func_00634260(o, 6);
        o->unkC = 0x3C;
    }
    if (func_00631060(o) <= 0 && ((s8)o->unk1E8[9] & 0x40)) {
        func_005405F0(0xF, 0, o->kind);
        GO_ON(o, 0xD9);
    }
    return 0;
}

s32 func_00557480(DrawObjFull *o) {
    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 8) {
        GO_ON(o, 0xD0);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        GO_ON(o, 0xD1);
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
    }
    return 0;
}

s32 func_005575A0(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        GO_ON(o, 0xCD);
        return 1;
    }
    return 0;
}

s32 func_005575F0(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        GO_ON(o, 0xCD);
        return 1;
    }
    return 0;
}

s32 func_00558930(DrawObjFull *o) {
    u8 was = o->unkCDD;

    if (o->ctrl.pressed & 0x10) {
        GO_ON(o, 0xBC);
        return 1;
    }
    if (was != func_00631060(o)) {
        GO_ON(o, 0xBB);
    }
    return 0;
}

s32 func_005589D0(DrawObjFull *o) {
    if ((func_00631060(o) <= 0) && ((s8)o->unk1E8[9] & 0x40)) {
        GO_ON(o, 0xBC);
    }
    return 0;
}

/* After 0xBE: CIRCLE at the right moment of the motion (frames 120-130) does it (step 3), else 4. */
s32 func_00558A60(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_00558A60(DrawObjFull *o) {
    s32 k;

    if (o->act[2] != 2) {
        return 0;
    }
    if (o->isNpc != 0) {
        if (o->unkBA0 & 1) {
            k = 4;
        } else if (o->unkBA0 & 2) {
            k = 5;
        } else {
            k = func_005C6170(o->kind);
        }
        if ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < D_006D58F0[(u8)o->unkB99][k]) {
            o->act[2] = 3;
        } else {
            o->act[2] = 4;
        }
        return 0;
    }
    if (o->unk1E4 < 130.0f && (o->ctrl.pressed & 0x20)) {
        if (o->unk1E4 >= 120.0f && o->unk1E4 < 130.0f) {
            o->act[2] = 3;
            func_0064C620(o, 1);
        } else {
            o->act[2] = 4;
            func_0064C620(o, 1);
        }
        return 1;
    }
    return 0;
}
#endif

/* After 0xC3: someone has come to help (action 0xC4), or is about to; nobody: 0xFF. */
s32 func_00558C20(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;

    if (o->act[2] != 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->act[0] == 1) {
            switch (p->act[1]) {
            case 0xC4:
                o->act[2]++;
                func_0064C620(o, 1);
                return 1;
            case 0xC5:
            case 0xC8:
            case 0xC9:
                return 1;
            }
        }
    }
    o->act[2] = 0xFF;
    return 1;
}

/* After 0xC5: helped up by a player in 0xC3, else struggling free. */
s32 func_00558D10(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;
    u8 was;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] == 2) {
            GO_ON(o, 0xC4);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x14;
        break;
    case 1:
    case 2:
        was = o->unkCDD;
        func_00631060(o);
        if ((s8)o->unkCDD <= 0) {
            GO_ON(o, 0xC6);
        } else if ((s8)o->unkCDD != was) {
            o->act[2] = 1;
        }
        break;
    }
    return 0;
}

/* After 0xC8: as func_00558D10, for 20 seconds at most. */
#ifndef VERSION_F2
s32 func_00558E70(DrawObjFull *o) {
    u8 i;
    DrawObjFull *p;
    u8 was;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->act[0] == 1 && p->act[1] == 0xC3 && p->act[2] < 3) {
            GO_ON(o, 0xC4);
            return 1;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->unkCDD = 0x3C;
        o->unk12 = FRAMES(1200);
        break;
    case 1:
    case 2:
        was = o->unkCDD;
        func_00631060(o);
        if ((s8)o->unkCDD <= 0) {
            GO_ON(o, 0xC6);
            break;
        }
        if ((s8)o->unkCDD != was) {
            o->act[2] = 1;
        }
        if (o->unk12-- == 0) {
            GO_ON(o, 0xCA);
            return 1;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00558E70(DrawObjFull *o) {
    DrawObjFull *temp_a2;
    s32 var_a3;
    s32 var_v0;

    u8 temp_s1;

    var_a3 = 0;
loop_8:
    if ((var_a3 & 0xFF) >= 8) {
        switch (o->act[2]) {
        case 0:
            o->unkCDD = 0x3C;
            if (D_00306590.unk1A != 0x28) {
                o->unk12 = (D_00306590.unkC == 0) ? 0x4B0 : 0x258;
            } else {
                o->unk12 = (D_00306590.unkC == 0) ? 0x258 : 0x12C;
            }
        default:
            return 0;
        case 1:
        case 2:
            temp_s1 = o->unkCDD;
            func_00631060(o);
            if ((s8)o->unkCDD <= 0) {
                o->act[0] = 1;
                o->act[1] = 0xC6;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 0;
            }
            if ((s8)o->unkCDD != (temp_s1 & 0xFF)) {
                o->act[2] = 1;
            }
            if (o->unk12-- == 0) {
                if (D_00306590.unk1A != 0x28) {
                    o->act[0] = 1;
                    o->act[1] = 0xCA;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return 1;
                }
                o->act[0] = 1;
                o->act[1] = 0x84;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            return 0;
        }
    } else {
        temp_a2 = &D_00476DD0[var_a3 & 0xFF];
        var_v0 = var_a3 + 1;
        if (temp_a2->act[0] == 1) {
            if ((temp_a2->act[1] == 0xC3) && (temp_a2->act[2] < 3)) {
                o->act[0] = 1;
                o->act[1] = 0xC4;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return 1;
            }
            var_v0 = var_a3 + 1;
            var_a3 = var_v0 & 0xFF;
            goto loop_8;
        }
        var_a3 = var_v0 & 0xFF;
        goto loop_8;
    }
}
#endif

s32 func_005F5540(DrawObjFull *o) {
    if (o->ctrl.pressed != 0) {
        o->unkD10[0] = 5;
        func_001B7410(o, 0 F2_ARG(0));
    } else {
        o->unkD10[0] = 1;
    }
    if (o->ctrl.pressed & 0x20) {
        GO_ON(o, 0x6E);
        return 1;
    }
    return 0;
}

/* After 0x74 (crouching), as 0x4A's. */
s32 func_005F5610(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if ((func_001AF540(o) == 1) && (D_0048BF60.unk1E[0] == o->kind + 1)) {
        return 0;
    }
    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        GO_ON(o, 0xDE);
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 2) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 2) != 0) {
        return 1;
    }
    return 0;
}

s32 func_005F57A0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 2) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CCF0(o, 2) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        GO_ON(o, 0x74);
        return 1;
    }
    return 0;
}

s32 func_005F58D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 2) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 2) != 0) {
            return 1;
        }
        GO_ON(o, 0x74);
        return 1;
    }
    return 0;
}

s32 func_005F59F0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 2) != 0) {
            return 1;
        }
        GO_ON(o, 0x74);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 2) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        GO_ON_AT(o, 0x77, 1, 0);
        return 1;
    }
    return 0;
}

s32 func_005F5B40(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 2) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        GO_ON(o, 0x74);
        return 1;
    }
    return 0;
}

s32 func_005F5C00(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        GO_ON(o, 0x74);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 2) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        GO_ON_AT(o, 0x7A, 1, 0);
        return 1;
    }
    return 0;
}

s32 func_005F5D20(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
s32 func_005F5D20(DrawObjFull *o) {
    if (o->act[2] != 0) {
        return 0;
    }
    o->unkCDD = 0xA;
    o->unk12 = FRAMES(30);
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005F5D20(DrawObjFull *o) {
    if (o->act[2] == 0) {
        o->unkCDD = 0x1E;
        o->unk12 = (D_00306590.unkC == 0) ? 0x1E : 0xF;
    }
    return 0;
}
#endif
#endif

/* After 0x81, hiding: unkCDD counts struggles, half a second for each. */
s32 func_005F5D70(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
s32 func_005F5D70(DrawObjFull *o) {
    u8 was;

    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (func_0055D060(o, 0x304) != 0) {
        if (o->isNpc != 0) {
            o->ctrl.cur &= ~0xF;
            o->ctrl.pressed &= ~0xF;
        }
        switch (o->act[2]) {
        case 0:
            if (o->unk54F != 0x31) {
                o->unkCDD = 0xA;
                o->unk12 = FRAMES(30);
            }
            break;
        case 1:
        case 2:
            was = o->unkCDD;
            if (o->unk12-- <= 0) {
                o->unk12 = FRAMES(30);
                o->unkCDD = 0xA;
            }
            if (func_00631060(o) <= 0) {
                GO_ON(o, 0xD6);
            } else if ((s8)o->unkCDD != was) {
                o->unk12 = FRAMES(30);
            }
            break;
        }
    }
    if (o->ctrl.cur & 8) {
        GO_ON(o, 0x82);
        return 1;
    }
    if (o->ctrl.cur & 4) {
        GO_ON(o, 0x83);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_00558260(DrawObjFull *o, s16 turn);

s32 func_005F5D70(DrawObjFull *o) {
    s32 temp_v1_2;
    u32 temp_v1_3;
    s32 temp_s0;
    s32 temp_v1;

    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if ((func_0055D060(o, 0x304U) != 0) || (func_0055D060(o, 0x311U) != 0)) {
        if (o->isNpc != 0) {
            o->ctrl.cur &= ~0xF;
            o->ctrl.pressed &= ~0xF;
        }
        temp_v1 = o->act[2];
        if ((temp_v1 != 2) && (temp_v1 != 1)) {
            if (temp_v1 != 0) {

            } else if (o->unk54F != 0x31) {
                o->unkCDD = 0x1E;
                o->unk12 = (D_00306590.unkC == 0) ? 0x1E : 0xF;
            }
            goto block_21;
        }
        temp_v1_2 = o->unk12;
        temp_s0 = o->unkCDD;
        o->unk12 = temp_v1_2 - 1;
        if (temp_v1_2 <= 0) {
            o->unk12 = (D_00306590.unkC == 0) ? 0x1E : 0xF;
            o->unkCDD = 0x1E;
        }
        if (((s8)(func_00631060(o))) <= 0) {
            o->act[0] = 1;
            o->act[1] = 0xD6;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            if ((func_00558260(o, 0) & 0xFF) == 4) {
                o->act[3] = 1;
            } else {
                o->act[3] = 0;
            }
            return 1;
        }
        if ((s8) o->unkCDD != (temp_s0 & 0xFF)) {
            o->unk12 = (D_00306590.unkC == 0) ? 0x1E : 0xF;
        }
        goto block_21;
    }
block_21:
    temp_v1_3 = o->ctrl.cur;
    if (temp_v1_3 & 8) {
        o->act[0] = 1;
        o->act[1] = 0x82;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (temp_v1_3 & 4) {
        o->act[0] = 1;
        o->act[1] = 0x83;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif
#endif

s32 func_005F5F40(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        GO_ON(o, 0x81);
        return 1;
    }
    return 0;
}

s32 func_005F5F90(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        GO_ON(o, 0x81);
        return 1;
    }
    return 0;
}

s32 func_005F6050(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        GO_ON(o, 0x8A);
        return 1;
    }
    return 0;
}

/* After 0x90 / 0x91: at a door that needs a key. */
s32 func_005F60D0(DrawObjFull *o) {
    if (func_0061D7A0(o, 0) != 0) {
        func_0064C620(o, 3);
        return 1;
    }
    if (o->ctrl.pressed & 0x10) {
        TAKE_STOP(o);
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->unkC82 = o->unkC7F;
        func_00631760(o, 1, 6);
        o->act[2] = 1;
    }
    return 0;
}

s32 func_005F7CE0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}

s32 func_005F7D20(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}

s32 func_005F7D70(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_005F7D70(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        if ((o->ctrl.cur & 0x80) || o->ctrl.ly >= -0x3F) {
            o->act[2] = 3;
        }
        break;
    case 3:
        if (!(*(f32 *)&o->unk204[0] < 10.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 4:
        if (o->ctrl.cur & 0xF) {
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}
#endif

s32 func_005F7E80(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}

s32 func_00619880(DrawObjFull *o) {
    if ((o->unkCE2 & 0x80) && (o->ctrl.cur & 0xF3F)) {
        o->unkCE2 |= 0x20;
        GO_ON(o, 0);
        func_00639D30(o);
        return 1;
    }
    return 0;
}

s32 func_0061A7F0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o) != 0) {
        return 1;
    }
    if (func_0061DF00(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EBA0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    return 0;
}

s32 func_0061A910(DrawObjFull *o) {
    if (o->type == 0 && func_0061D090(o) != 0) {
        return 1;
    }
    if (func_0061DF00(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EBA0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061EEE0(o) != 0) {
        return 1;
    }
    return 0;
}

#ifndef VERSION_F2
s32 func_0061ACA0(DrawObjFull *o) {
    if (o->type == 0 && func_0061E3E0(o) != 0) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061ACA0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}
#endif

s32 func_0061ACE0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == 0 && func_0061DE60(o) != 0) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (o->ctrl.pressed & 0x20) {
            GO_ON(o, 0x1B);
            return 1;
        }
    default:
        return 0;
    }
}

s32 func_0061AD90(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x14:
        if (o->ctrl.pressed & 0x20) {
            GO_ON(o, 0x1E);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_0061ADF0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    return 0;
}

s32 func_0061AEC0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_0061AEC0(DrawObjFull *o) {
    if (o->act[3] != 1) {
        return 0;
    }
    if (((o->unkC40[2] - o->unk4E4[2]) <= 0.0f) && (o->ctrl.cur & 0xF3F)) {
        o->unkCE2 |= 0x20;
        GO_ON(o, 0);
        func_00639D30(o);
        return 1;
    }
    return 0;
}
#endif

s32 func_0061AF60(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061E3E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061E3F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CE50(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CF40(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C580(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 0) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 0) != 0) {
        return 1;
    }
    return 0;
}

s32 func_0061B140(DrawObjFull *o) {
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061E460(o) != 0) {
        return 1;
    }
    return 0;
}

/* (online) After 0x36, asking for an item: the server's answer (unkB34) for this request. */
s32 func_0061B1D0(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_0061B1D0(DrawObjFull *o) {
    if (func_001AF510() == 0) {
        return 0;
    }
    switch (o->unkB34) {
    case 1:
        o->act[3] = 1;
        break;
    case 2:
        o->act[3] = 2;
        break;
    }
    o->unkB34 = 0;
    if (o->unkB35 != o->unkDA7) {
        o->act[3] = 0;
    }
    if ((o->act[2] != 3) && (o->act[2] != 2)) {
        return 0;
    }
    if (o->act[3] == 1) {
        o->act[2] = 4;
        func_0064C620(o, 1);
        return 1;
    }
    if (--o->unkC == 0 || o->act[3] == 2) {
        TAKE_STOP(o);
        return 1;
    }
    return 0;
}
#endif

s32 func_0061B320(DrawObjFull *o) {
    if (o->ctrl.pressed & 0x10) {
        o->act[3] = 0xFF;
        func_0064C620(o, 1);
        return 1;
    }
    return 0;
}

/* After 0x4A, aiming: moving in the aiming motions, a quick turn (0x59), stepping back (0x5A). */
#ifndef VERSION_F2
s32 func_0061B360(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if ((func_001AF540(o) == 1) && (D_0048BF60.unk1E[0] == o->kind + 1)) {
        return 0;
    }
    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        GO_ON(o, 0x5A);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061B360(DrawObjFull *o) {
    if (o->type != 0) {
        
                return 0;
    }
    if ((func_001AF540(o) == 1) && (D_0048BF60.unk1E[0] == (o->kind + 1))) {
        return 0;
    }
    if (func_0061DEF0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061B580(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CCF0(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        GO_ON(o, 0x4A);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061B580(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C490(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061CCF0(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061B730(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        GO_ON(o, 0x4A);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061B730(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061B8D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        GO_ON(o, 0x4A);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        GO_ON_AT(o, 0x4D, 1, 0);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061B8D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061BAA0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        GO_ON(o, 0x4A);
        return 1;
    }
    if (!(o->ctrl.cur & 0x10)) {
        GO_ON(o, 0x4D);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061BAA0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (!(o->ctrl.cur & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061BC50(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        GO_ON(o, 0x4A);
        return 1;
    }
    if (!(o->ctrl.cur & 0x10)) {
        GO_ON(o, 0x4D);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        GO_ON_AT(o, 0x50, 1, 0);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061BC50(DrawObjFull *o) {
    u32 temp_v1;

    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    temp_v1 = o->ctrl.cur;
    if (!(temp_v1 & 1)) {
        if (func_0061CD90(o, 1) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        return 1;
    }
    if (!(temp_v1 & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = 0x50;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061BE30(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        GO_ON(o, 0x5A);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        GO_ON(o, 0x4A);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061BE30(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if ((o->ctrl.pressed & 0x10) && (o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061BF60(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        GO_ON(o, 0x4A);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        GO_ON_AT(o, 0x53, 1, 0);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061BF60(DrawObjFull *o) {
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (!(o->ctrl.cur & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = 0x53;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_0061C090(DrawObjFull *o) {
    if (o->unk520 != 0x101C) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (o->ctrl.pressed & 0x440) {
        GO_ON(o, 0x59);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) != 0) {
            return 1;
        }
        GO_ON(o, 0x4A);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0061C090(DrawObjFull *o) {
    if (o->unk520 != 0x101C) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
    if (o->type == 0 && func_0061D1E0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D1F0(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061DE60(o) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    if (!(o->unkBA0 & 0x28) && (o->ctrl.pressed & 0x440)) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    if (o->type == 0 && func_0061C4F0(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C590(o, 1) != 0) {
        return 1;
    }
    if (o->type == 0 && func_0061C650(o, 1) != 0) {
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        if (func_0061CD90(o, 1) == 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        return 1;
    }
    return 0;
}
#endif

s32 func_0061C270(DrawObjFull *o);
#ifdef NON_MATCHING   /* close */
s32 func_0061C270(DrawObjFull *o) {
    if (o->act[3] == 2) {
        o->ctrl.pressed |= 0x20;
        if (o->type == 0 && func_0061D1F0(o) != 0) {
            return 1;
        }

        return 0;
    }
    return 0;
}
#endif

/* After 0x24: an item being handed over (online: the answer to func_0064E360). */
#ifndef VERSION_F2
s32 func_0061C2D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    func_0061AE30(o);
    if ((o->unkC7C != 0) && ((o->unkC7C & 0xFF) == o->unkC7F)) {
        o->unkD92 |= 0x40;
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkB34 = 0;
        func_0064E360(o, 2, o->unkC7F);
        break;
    case 0xA:
        if (o->ctrl.pressed & 0x10) {
            o->act[2] = 0x14;
            o->unk12 = 0x4B0;
            func_0064E360(o, 1, o->unkC7F);
        }
    case 0x14:
        if (func_001AF510() == 1) {
            if ((o->unkB34 != 0) && (o->unkB35 != o->unkDA7)) {
                o->unkB34 = 0;
            }
            switch (o->unkB34) {
            case 1:
                func_005C4EE0(o, 0, o->unkC7F);
                GO_ON(o, 0x25);
                func_0064C620(o, 1);
                break;
            case 2:
                o->act[2] = 0xA;
                break;
            default:
                if (o->unk12 != 0) {
                    o->unk12--;
                }
                if (o->unk12 == 0) {
                    o->act[2] = 0xA;
                }
                break;
            }
            o->unkB34 = 0;
        }
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00581320(u8 i);

s32 func_0061C2D0(DrawObjFull *o) {
    if (o->type == 0 && func_0061D9A0(o) != 0) {
        return 1;
    }
    func_0061AE30(o);
    if ((o->unkC7C != 0) && ((o->unkC7C & 0xFF) == o->unkC7F)) {
        o->unkD92 |= 0x40;
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if ((func_001AF4D0() == 1) && (o->isNpc != 0) && (o->unkFF4 == 0)) {
        o->ctrl.pressed |= 0x10;
        o->ctrl.cur |= 0x10;
        o->ctrl.prev[0] &= ~0x10;
    }
    switch (o->act[2]) {
    case 0:
        o->unkB34 = 0;
        func_0064E360(o, 2, o->unkC7F);
        break;
    case 0xA:
        if (o->ctrl.pressed & 0x10) {
            o->act[2] = 0x14;
            o->unk12 = 0x4B0;
            func_0064E360(o, 1, o->unkC7F);
        }
    case 0x14:
        if (func_001AF510() == 0) {
            if (o->act[2] == 0x14) {
                func_00581320(o->unkC7F);
                o->act[0] = 1;
                o->act[1] = 0x25;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        } else {
            if ((o->unkB34 != 0) && (o->unkB35 != o->unkDA7)) {
                o->unkB34 = 0;
            }
            switch (o->unkB34) {
            default:
                if (o->unk12 != 0) {
                    o->unk12--;
                }
                if (o->unk12 == 0) {
                    goto block_32;
                }
                break;
            case 1:
                func_005C4EE0(o, 0, o->unkC7F);
                o->act[0] = 1;
                o->act[1] = 0x25;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
                break;
            case 2:
                block_32:
                                o->act[2] = 0xA;
                break;
            }
            o->unkB34 = 0;
        }
        break;
    }
    return 0;
}
#endif

/* These actions decide for themselves what comes after them. */
s32 func_0054E960(DrawObjFull *o) {    /* 0xD9 */
    return 0;
}

s32 func_0054E970(DrawObjFull *o) {    /* 0xDA */
    return 0;
}

s32 func_0054E980(DrawObjFull *o) {    /* 0xDF */
    return 0;
}

s32 func_00558920(DrawObjFull *o) {    /* 0xB9 */
    return 0;
}

s32 func_00558A40(DrawObjFull *o) {    /* 0xBC */
    return 0;
}

s32 func_00558A50(DrawObjFull *o) {    /* 0xBD */
    return 0;
}

s32 func_00558BE0(DrawObjFull *o) {    /* 0xBF */
    return 0;
}

s32 func_00558BF0(DrawObjFull *o) {    /* 0xC0 */
    return 0;
}

s32 func_00558C00(DrawObjFull *o) {    /* 0xC1 */
    return 0;
}

s32 func_00558C10(DrawObjFull *o) {    /* 0xC2 */
    return 0;
}

s32 func_00558D00(DrawObjFull *o) {    /* 0xC4 */
    return 0;
}

s32 func_00558E50(DrawObjFull *o) {    /* 0xC6 */
    return 0;
}

s32 func_00558E60(DrawObjFull *o) {    /* 0xC7 */
    return 0;
}

s32 func_00559000(DrawObjFull *o) {    /* 0xC9 */
    return 0;
}

s32 func_00559010(DrawObjFull *o) {    /* 0xCA */
    return 0;
}

s32 func_005F5520(DrawObjFull *o) {    /* 0x6B */
    return 0;
}

s32 func_005F5530(DrawObjFull *o) {    /* 0x6C */
    return 0;
}

s32 func_005F55C0(DrawObjFull *o) {    /* 0x6E */
    return 0;
}

s32 func_005F55D0(DrawObjFull *o) {    /* 0x6F */
    return 0;
}

s32 func_005F55E0(DrawObjFull *o) {    /* 0x70 */
    return 0;
}

s32 func_005F55F0(DrawObjFull *o) {    /* 0xE0 */
    return 0;
}

s32 func_005F5600(DrawObjFull *o) {    /* 0x71, 0x72, 0x73 */
    return 0;
}

s32 func_005F5CF0(DrawObjFull *o) {    /* 0x7D */
    return 0;
}

s32 func_005F5D00(DrawObjFull *o) {    /* 0x7E */
    return 0;
}

s32 func_005F5D10(DrawObjFull *o) {    /* 0xDE */
    return 0;
}

s32 func_005F5D60(DrawObjFull *o) {    /* 0x80 */
    return 0;
}

s32 func_005F60A0(DrawObjFull *o) {    /* 0x8C */
    return 0;
}

s32 func_005F60B0(DrawObjFull *o) {    /* 0x8D */
    return 0;
}

s32 func_005F60C0(DrawObjFull *o) {    /* 0x8E, 0x8F */
    return 0;
}

s32 func_005F61B0(DrawObjFull *o) {    /* 0x92, 0x93, 0x94, 0x95 */
    return 0;
}

s32 func_005F7D60(DrawObjFull *o) {    /* 0x61 */
    return 0;
}

s32 func_0068F680(DrawObjFull *o) {    /* 0x12 */
    return 0;
}

s32 func_006D4AD0(DrawObjFull *o) {    /* 0xE1 */
    return 0;
}

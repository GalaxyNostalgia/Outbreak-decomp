#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "thing.h"
#include "relation.h"
#include "sgl.h"
#include "item.h"
#include "enemy.h"
#include "actions.h"

/* SINGLE.BIN: the partners' fighting (thinking step 5, func_0082C8C0). A plan (D_00839BA0, by the
   enemy's class and how brave the partner is) picks one of its moves by chance (unkFFC[1]: 0x32 attacks,
   0x3C attacks from afar, 0x64 helps our player, 0x96 / 0xA0 finish one that is down, 0xC8 / 0xD2
   get away); a move (unkFFC[2] its step) does something (func_00831C80's table, unkFFC[3] its step)
   until it is done or something ends it (func_00831760); what is done has the moving steps press
   the buttons (func_00830B30, unk1008). */

/* A plan's chances in 100 (0x34 bytes). */
typedef struct {
    f32 leave[4];       /* 0x00: to get away, by how near the enemy is */
    f32 leaveBehind[4]; /* 0x10: the same when it looks the other way */
    f32 downLeave;      /* 0x20: from one that is down */
    f32 downA;          /* 0x24: to finish it (0x96) */
    f32 downB;          /* 0x28: (0xA0) */
    f32 help;           /* 0x2C: to help our player */
    f32 afar;           /* 0x30: to attack from afar instead of leaving */
} FightPlan;

/* How brave (func_00831E30) it must be, per character: [0] for plan 3, [1] 0, [2] 1 (else 2). */
typedef struct {
    u32 v[4];
} BraveRow;

/* (weapon flags, D_006E5940: 2 needs no aiming, 8 fires on, 0x10 a gun) */
typedef struct {
    s32 flags;
    u8 unk4[0xB - 4];
    u8 reach;           /* 0xB: (in 100s) */
    u8 unkC[0x44 - 0xC];
} FightWeapon;

typedef s32 (*FightFn)(DrawObjFull *obj);

extern FightPlan D_00839500[];
extern u8 D_00839AB0[];         /* each enemy kind's class */
extern s32 D_00839AF0[];        /* bravery by health */
extern s32 D_00839B00[];        /* ... by the virus */
extern s32 D_00839B10[];        /* ... in danger, poisoned */
extern BraveRow D_00839B20[];
extern void (*D_00839BA0[])(DrawObjFull *obj);
extern FightFn D_00839C10[];    /* what a move does */
extern FightFn D_00839C70[];    /* how it gets away */
extern FightFn D_00839CA0[];    /* pressing: aiming and firing */
extern FightFn D_00839CC0[];    /* ... getting away */
extern FightFn D_00839CF0[];    /* ... going to a place */
extern FightWeapon D_006E5940[];
extern EnemySet D_0071A030[];
extern s8 D_00838D60[][4];      /* danger by enemy class: three distances (in 100s), priority */
extern u8 D_0048AEB0[];
extern f32 D_00239E18;          /* 2 pi */
extern Thing D_003FFCA0[50];
extern DrawObjFull D_00476DD0[];

s32 func_0060F2D0(DrawObjFull *obj, Thing *t);
s32 func_0062DA50(DrawObjFull *a, DrawObjFull *b, s8 how);
u16 func_001ADEF0(s32 n);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00191590(f32 *v, f32 angle);
s16 func_00346C50(const f32 *a, const f32 *b);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 func_005C6170(s32 i);
s32 func_005C6240(s32 i);
void func_00823340(DrawObjFull *obj, u16 v);
s32 func_00823780(DrawObjFull *obj);
s32 func_00823980(DrawObjFull *obj, s32 mask);
s8 func_008264F0(DrawObjFull *obj, s32 not, s32 room, s32 check);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
s32 func_00826BD0(DrawObjFull *obj);
s32 func_008270C0(f32 r, f32 *pos, f32 *to);
void func_00827130(f32 *out, s32 id, s32 place);
s8 func_00827180(f32 *pos, s32 id F2_ARG(s32 third));
s32 func_00829310(DrawObjFull *obj, SglLink *l);
SglLink *func_00829350(s32 room, s32 variant, s32 place);
u8 *func_00829480(s32 n);
void func_0082A690(DrawObjFull *obj, u16 v);
s8 func_00835EF0(u8 item);
u8 func_00836050(u8 item);

s32 func_0082E420(DrawObjFull *obj);
s32 func_0082E530(DrawObjFull *obj);
s32 func_0082E630(DrawObjFull *obj);
s32 func_0082E720(DrawObjFull *obj);
s32 func_0082E850(DrawObjFull *obj);
s32 func_0082E980(DrawObjFull *obj);
s32 func_0082EA90(DrawObjFull *obj);
s32 func_0082EBC0(DrawObjFull *obj);
s32 func_0082ECB0(DrawObjFull *obj);
s32 func_0082EEB0(DrawObjFull *obj);
s32 func_0082F0B0(DrawObjFull *obj);
s32 func_0082F210(DrawObjFull *obj);
s32 func_0082F310(DrawObjFull *obj);
s32 func_0082F410(DrawObjFull *obj);
s32 func_0082F510(DrawObjFull *obj);
s32 func_0082F7E0(DrawObjFull *obj);
s32 func_0082FAB0(DrawObjFull *obj);
s32 func_0082FBC0(DrawObjFull *obj);
s32 func_008316D0(DrawObjFull *obj);
s32 func_00831760(DrawObjFull *obj, u32 what);
s32 func_00831C70(DrawObjFull *obj, s32 n);
s32 func_00831C80(DrawObjFull *obj, s32 n);
s32 func_00831CA0(DrawObjFull *obj, s32 n);
s32 func_00831CE0(DrawObjFull *obj, s32 n);
s32 func_00831D20(DrawObjFull *obj, s32 n);
s32 func_00831D40(DrawObjFull *obj, s32 n);
s32 func_00831D60(DrawObjFull *obj, s32 n);
void func_00831D80(DrawObjFull *obj);
void func_00831DD0(DrawObjFull *obj);
s32 func_00831E30(DrawObjFull *obj);
s32 func_00831EF0(DrawObjFull *obj, u32 brave);
s32 func_00831F70(DrawObjFull *obj, s32 behind);
s32 func_00832130(DrawObjFull *obj);
s32 func_00832280(DrawObjFull *obj, s32 through);
s32 func_00832370(DrawObjFull *obj);
s32 func_00832510(DrawObjFull *obj);
s8 func_00832580(DrawObjFull *obj, f32 *pos, s32 near);
s32 func_008327C0(DrawObjFull *obj, s32 where);
s32 func_00832A30(DrawObjFull *obj);
s32 func_00832A70(DrawObjFull *obj);
s32 func_00832B20(DrawObjFull *obj, s32 a);
s32 func_00832C20(DrawObjFull *obj, s32 room, s32 variant, s32 place, u8 *found, s8 *na, s8 *nb, Vec3 *pa,
                  Vec3 *pb, u8 *skip, s32 back, s32 quick);
s32 func_00832FE0(DrawObjFull *obj);
void func_00833190(DrawObjFull *obj);

#define MOVE    unkFFC[1]
#define STEP    unkFFC[2]
#define SUB     unkFFC[3]
#define FOE(o)      ((Thing *)(o)->unk1068)
#define FOE_SET(o)  D_0071A030[FOE(o)->set]
#define WEAPON(o)   D_006E5940[(u16)(o)->unkCA8].flags
#define SHOTS(o)    D_003967D0[(o)->unkC7C].unk24
#define RND(n)      ((s32)(func_001ADEF0(1) & 0xFFFF) % (n))
#define OUR         D_00476DD0[0]

/* The plan goes on with move m, aiming as a says. */
#define GO(obj, a, m) \
    do { \
        (obj)->aim = a; \
        (obj)->MOVE = m; \
    } while (0)

/* The partner fights the nearest dangerous enemy (1 when it has something better to do). */
#ifndef VERSION_F2
s32 func_0082C8C0(DrawObjFull *obj) {
    f32 to[3];
    s8 place;
    Thing *t;
    s32 brave;

    if (obj->unk1E2 != D_00306590.unk1C) {
        if (obj->unk1044 != 0) {
            obj->unk1044--;
            obj->unkFFC[0] = 0xFF;
            return 0;
        }
        obj->unkFFC[0] = 0;
        obj->aim = 0;
        func_00823340(obj, 0);
        return 0;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->MOVE = 0;
        obj->STEP = 0;
        obj->SUB = 0;
        obj->plan = 0;
        obj->unk103F = 0;
        func_0082A690(obj, 0);
        obj->fight = 0;
        obj->unk104C = 0;
        place = func_008264F0(obj, obj->unk100C, obj->unk1E2, 0);
        if (place == -1) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        if (obj->unk100C == place) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        func_00827130(to, obj->unk1E2, place);
        if (func_00826850(obj, to, obj->unk1E2) == -1) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        if ((u8)obj->unk106E == 0xFF) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        obj->unk1068 = &D_003FFCA0[(u8)obj->unk106E];
        obj->unk1050 = obj->unk106C;
    case 1:
        obj->unkFFC[0]++;
        obj->unk1096 = 0xE;
        if (func_00823780(obj) != 0) {
            obj->fight |= 8;
            break;
        }
    case 2:
        obj->unkFFC[0]++;
        t = FOE(obj);
        func_00831D80(obj);
        brave = func_00831E30(obj);
        obj->foe = D_00839AB0[t->kind];
        obj->arms = func_00831EF0(obj, brave);
        obj->plan = obj->arms + obj->foe * 4;
        break;
    case 3:
        func_00831DD0(obj);
        if (obj->unk1068 == NULL) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        D_00839BA0[obj->plan](obj);
        break;
    default:
        obj->unkFFC[0] = 0xFF;
        break;
    }
    if (obj->fight & 8) {
        obj->fight &= ~8;
        obj->aim = 0;
        return 1;
    }
    if (obj->unkFFC[0] == 0xFF) {
        obj->unkFFC[0] = 0;
        obj->aim = 0;
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_007E3A20(u8 *arg0);

s32 func_0082C8C0(DrawObjFull *obj) {
    u8 frame[0x40];
    s32 temp_a1;
    s32 temp_v0_2;
    s32 var_v1;
    s64 temp_a2;
    u8 var_v0;

    u8 *temp_s1;

    if (obj->unk1E2 != D_00306590.unk1C) {
        if (obj->unk1044 != 0) {
            obj->unk1044--;
            obj->unkFFC[0] = 0xFF;
            return 0;
        }
        obj->unkFFC[0] = 0;
        obj->aim = 0;
        func_00823340(obj, 0);
        goto block_43;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unkFFC[1] = 0;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->plan = 0;
        obj->unk103F = 0;
        func_0082A690(obj, 0);
        obj->fight = 0;
        obj->unk104C = 0;
        temp_a2 = (s8)(func_008264F0(obj, (s32)obj->unk100C, (s32)obj->unk1E2, 0));
        if (temp_a2 == -1) {
            var_v0 = 0xFF;
            goto block_38;
        }
        if (obj->unk100C == temp_a2) {
            var_v0 = 0xFF;
            goto block_38;
        }
        func_00827130((f32 *)(frame + 0x30), (s32)obj->unk1E2, (s32)temp_a2);
        if (func_00826850(obj, (f32 *)(frame + 0x30), (s32)obj->unk1E2) == -1) {
            var_v0 = 0xFF;
            goto block_38;
        }
        var_v0 = 0xFF;
        if ((u8)obj->unk106E == 0xFF) {
            goto block_38;
        }
        obj->unk1068 = &D_003FFCA0[(u8)obj->unk106E];
        obj->unk1050 = obj->unk106C;
    case 1:
        obj->unkFFC[0] += 1;
        obj->unk1096 = 0xE;
        if (func_00823780(obj) != 0) {
            obj->fight |= 8;
        } else {
        case 2:
            obj->unkFFC[0] += 1;
            temp_s1 = obj->unk1068;
            func_00831D80(obj);
            if (F2_func_007E3A20((u8 *) obj) != 0) {
                var_v0 = 4;
block_38:
                obj->unkFFC[0] = var_v0;
            } else {
                temp_a1 = func_00831E30(obj);
                obj->foe = D_00839AB0[FIELD(temp_s1, u8, 3)];
                obj->arms = func_00831EF0(obj, (u32)temp_a1);
                obj->plan = obj->arms + (obj->foe * 4);
            }
        }
        break;
    case 3:
        func_00831DD0(obj);
        if (obj->unk1068 == NULL) {
            var_v0 = 0xFF;
            goto block_38;
        }
        D_00839BA0[obj->plan]((DrawObjFull *)obj);
        break;
    case 4:
        func_00831DD0(obj);
        if (func_00831C80(obj, 0x17) != 0) {
            if (D_00306590.unkC != 0) {
                temp_v0_2 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 420) + 0xB4;
                var_v1 = temp_v0_2 >> 1;
                if (temp_v0_2 < 0) {
                    var_v1 = (s32)(temp_v0_2 + 1) >> 1;
                }
            } else {
                var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 420) + 0xB4;
            }
            FIELD(obj, s16, 0x106E) = (s16)var_v1;
            obj->unkFFC[0] = 0xFF;
            obj->unkFFC[3] = 0;
            obj->unkFFC[2] = 0;
            obj->unkFFC[1] = 0;
        }
        break;
    default:
        var_v0 = 0xFF;
        goto block_38;
    }
    if (obj->fight & 8) {
        obj->fight &= ~8;
        obj->aim = 0;
        return 1;
    }
    if (obj->unkFFC[0] == 0xFF) {
        obj->unkFFC[0] = 0;
        obj->aim = 0;
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
block_43:;
    }
    return 0;
}
#endif

/* The plans' shape: started, then the move picked, until that is over. */
#define PLAN_BEGIN(obj, more) \
    switch ((obj)->MOVE) { \
    case 0: \
        (obj)->MOVE++; \
        (obj)->STEP = 0; \
        (obj)->SUB = 0; \
        more \
    case 1:
#define WAITS(obj) \
        (obj)->unk1070 = FRAMES(180); \
        (obj)->unk1040 = FRAMES(0xFFFF);
#define DOES(obj, f) \
        if (f(obj) != 0) { \
            (obj)->MOVE = 0xFF; \
        } \
        break;
#define PLAN_END(obj) \
    default: \
        (obj)->MOVE = 0xFF; \
        break; \
    } \
    if ((obj)->MOVE == 0xFF) { \
        (obj)->unkFFC[0] = 0xFF; \
        (obj)->MOVE = 0; \
    }
/* Nothing urgent: a hand empty of shots, our player to help, an enemy that is down. */
#define CALM(obj) (func_00832A30(obj) == 0 && func_00832A70(obj) == 0 && func_00832130(obj) == 0)
#define CALM2(obj) (func_00832A30(obj) == 0 && func_00832A70(obj) == 0)

#define PLAN0(name, check) \
void name(DrawObjFull *obj) { \
    PLAN_BEGIN(obj, ) \
        if (CALM(obj) && func_00831F70(obj, 0) == 0) { \
            check \
        } \
        break; \
    case 0x32: \
        DOES(obj, func_0082E420) \
    case 0x3C: \
        DOES(obj, func_0082E630) \
    case 0x64: \
        DOES(obj, func_0082E530) \
    case 0xC8: \
    case 0xD2: \
    case 0x96: \
    case 0xA0: \
        DOES(obj, func_0082FAB0) \
    PLAN_END(obj) \
}

/* Enemies of class 0: attacks only with a loaded gun, or with something in its hand. */
PLAN0(func_0082CB80,
    if (!(WEAPON(obj) & 0x10)) {
        GO(obj, 2, 0xC8);
    } else if (SHOTS(obj) == 0) {
        GO(obj, 2, 0xC8);
    }
)
PLAN0(func_0082CD50,
    if (obj->unkC7C == 0) {
        GO(obj, 2, 0xC8);
    }
)
PLAN0(func_0082CEC0,
    if (obj->unkC7C == 0) {
        GO(obj, 2, 0xC8);
    }
)

/* Class 1. */
void func_0082D030(DrawObjFull *obj) {
    PLAN_BEGIN(obj, )
        if (CALM(obj)) {
            func_00831F70(obj, 1);
        }
        break;
    case 0x32:
        DOES(obj, func_0082E720)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0x96:
        DOES(obj, func_0082E850)
    case 0xA0:
        DOES(obj, func_0082E980)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    PLAN_END(obj)
}

void func_0082D1C0(DrawObjFull *obj) {
    PLAN_BEGIN(obj, )
        if (CALM(obj)) {
            func_00831F70(obj, 1);
        }
        break;
    case 0x32:
        DOES(obj, func_0082EA90)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    case 0x96:
        DOES(obj, func_0082E850)
    case 0xA0:
        DOES(obj, func_0082E980)
    PLAN_END(obj)
}

void func_0082D350(DrawObjFull *obj) {
    PLAN_BEGIN(obj, WAITS(obj))
        if (CALM2(obj)) {
            func_00831F70(obj, 1);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (RND(3) == 0) {
            obj->MOVE = 0x33;
        } else {
            obj->MOVE = 0x34;
        }
        break;
    case 0x33:
        DOES(obj, func_0082EA90)
    case 0x34:
        DOES(obj, func_0082EBC0)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    PLAN_END(obj)
}

/* Every class, with no courage: helps our player or gets away. */
void func_0082D530(DrawObjFull *obj) {
    PLAN_BEGIN(obj, WAITS(obj))
        if (func_00832A70(obj) == 0) {
            GO(obj, 2, 0xC8);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        break;
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    PLAN_END(obj)
}

/* Class 2. */
void func_0082D680(DrawObjFull *obj) {
    func_0082D030(obj);
}

/* It leaves one that is after our player alone when that one is near. */
void func_0082D690(DrawObjFull *obj) {
    PLAN_BEGIN(obj, )
        if (CALM(obj) && func_00831F70(obj, 1) == 0) {
            if (func_0060F2D0(obj, FOE(obj)) != 0 && obj->unk1050 == 0) {
                GO(obj, 2, 0xC8);
            }
        }
        break;
    case 0x32:
        DOES(obj, func_0082EA90)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    case 0x96:
        DOES(obj, func_0082E850)
    case 0xA0:
        DOES(obj, func_0082E980)
    PLAN_END(obj)
}

void func_0082D850(DrawObjFull *obj) {
    func_0082D350(obj);
}

/* Class 3. */
void func_0082D860(DrawObjFull *obj) {
    PLAN_BEGIN(obj, )
        if (CALM(obj)) {
            func_00831F70(obj, 0);
        }
        break;
    case 0x32:
        DOES(obj, func_0082ECB0)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    case 0x96:
        DOES(obj, func_0082E850)
    case 0xA0:
        DOES(obj, func_0082E980)
    PLAN_END(obj)
}

void func_0082D9F0(DrawObjFull *obj) {
    func_0082D860(obj);
}

void func_0082DA00(DrawObjFull *obj) {
    func_0082D860(obj);
}

/* Class 4. */
void func_0082DA10(DrawObjFull *obj) {
    func_0082D030(obj);
}

void func_0082DA20(DrawObjFull *obj) {
    func_0082D690(obj);
}

void func_0082DA30(DrawObjFull *obj) {
    func_0082D850(obj);
}

#define PLAN5(name) \
void name(DrawObjFull *obj) { \
    PLAN_BEGIN(obj, ) \
        if (CALM(obj)) { \
            func_00831F70(obj, 0); \
        } \
        break; \
    case 0x32: \
    case 0x96: \
    case 0xA0: \
        DOES(obj, func_0082EEB0) \
    case 0x3C: \
        DOES(obj, func_0082E630) \
    case 0x64: \
        DOES(obj, func_0082E530) \
    case 0xC8: \
    case 0xD2: \
        DOES(obj, func_0082FBC0) \
    PLAN_END(obj) \
}

/* Class 5. */
PLAN5(func_0082DA40)
PLAN5(func_0082DBA0)

void func_0082DD00(DrawObjFull *obj) {
    PLAN_BEGIN(obj, WAITS(obj))
        if (CALM2(obj) && func_00831F70(obj, 0) == 0) {
            if (obj->unk1050 < 2) {
                if (func_00832370(obj) != 0) {
                    if (RND(2) == 0) {
                        obj->MOVE = 0x32;
                    } else {
                        obj->MOVE = 0x33;
                    }
                } else if (RND(4) == 0) {
                    obj->MOVE = 0x34;
                } else {
                    obj->MOVE = 0x33;
                }
            } else if (func_00832370(obj) != 0) {
                obj->MOVE = 0x34;
            } else {
                obj->MOVE = 0x35;
            }
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        DOES(obj, func_0082F0B0)
    case 0x33:
        DOES(obj, func_0082F210)
    case 0x34:
        DOES(obj, func_0082F310)
    case 0x35:
        DOES(obj, func_0082F410)
    case 0x3C:
        DOES(obj, func_0082E630)
    case 0x64:
        DOES(obj, func_0082E530)
    case 0xC8:
    case 0xD2:
        DOES(obj, func_0082FBC0)
    PLAN_END(obj)
}

#define PLAN6(name, more, calm, f) \
void name(DrawObjFull *obj) { \
    PLAN_BEGIN(obj, more) \
        if (calm(obj) && func_00831F70(obj, 0) == 0) { \
            func_00833190(obj); \
        } \
        break; \
    case 0x32: \
    case 0x96: \
    case 0xA0: \
        DOES(obj, f) \
    case 0x3C: \
        DOES(obj, func_0082E630) \
    case 0x64: \
        DOES(obj, func_0082E530) \
    case 0xC8: \
    case 0xD2: \
        DOES(obj, func_0082FBC0) \
    PLAN_END(obj) \
}

/* Class 6. */
PLAN6(func_0082DFB0, , CALM, func_0082F510)
PLAN6(func_0082E120, , CALM, func_0082F7E0)
PLAN6(func_0082E290, WAITS(obj), CALM2, func_0082F510)

/* The moves. How long at least and at most. */
#define MOVE_BEGIN(obj, least, most) \
        (obj)->STEP++; \
        (obj)->SUB = 0; \
        (obj)->unk1070 = least; \
        (obj)->unk1040 = most; \
        (obj)->unk1044 = 0;
/* Out of reach: it gets away instead. */
#define NEEDS_REACH(obj) \
        if (func_00832370(obj) == 0) { \
            GO(obj, 2, 0xC8); \
            break; \
        }

/* Does n until done, or until it may stop and one of `what` is so. */
#define MOVE1(name, reach, least, most, n, what) \
s32 name(DrawObjFull *obj) { \
    switch (obj->STEP) { \
    case 0: \
        reach \
        MOVE_BEGIN(obj, least, most) \
    case 1: \
        if (func_00831C80(obj, n) != 0) { \
            return 1; \
        } \
        if (func_00832B20(obj, 0) != 0) { \
            if (func_00831C70(obj, 2) != 0) { \
                break; \
            } \
            if (func_00831760(obj, what) != 0) { \
                return 1; \
            } \
        } \
        break; \
    default: \
        return 1; \
    } \
    return 0; \
}

/* The same, but then n's own end (sub-step 0x64) is waited for. */
#define MOVE2(name, reach, least, most, n, what) \
s32 name(DrawObjFull *obj) { \
    switch (obj->STEP) { \
    case 0: \
        reach \
        MOVE_BEGIN(obj, least, most) \
    case 1: \
        if (func_00831C80(obj, n) != 0) { \
            return 1; \
        } \
        if (func_00832B20(obj, 0) != 0) { \
            if (func_00831760(obj, what) != 0) { \
                obj->STEP++; \
                obj->SUB = 0x64; \
            } \
        } \
        break; \
    case 2: \
        if (func_00831C80(obj, n) != 0) { \
            return 1; \
        } \
        break; \
    default: \
        return 1; \
    } \
    return 0; \
}

/* 0x32 for class 0. */
MOVE1(func_0082E420, NEEDS_REACH(obj), FRAMES(120), FRAMES(600), 1, 0x0EF01004)
/* 0x64: at the enemy that holds our player. */
MOVE2(func_0082E530, , 0, FRAMES(600), 0xD, 0x0FEEE004)
/* 0x3C: from afar. */
MOVE1(func_0082E630, , FRAMES(120), FRAMES(900), 0x16, 0x0EFBD004)
/* 0x32, 0x96 and 0xA0 for the others. */
MOVE2(func_0082E720, NEEDS_REACH(obj), FRAMES(180), FRAMES(1800), 6, 0x0EFBD004)
MOVE2(func_0082E850, NEEDS_REACH(obj), FRAMES(180), FRAMES(1800), 6, 0x0EF3D004)
MOVE1(func_0082E980, NEEDS_REACH(obj), FRAMES(180), FRAMES(1800), 2, 0x0EF3D004)
MOVE2(func_0082EA90, NEEDS_REACH(obj), FRAMES(180), FRAMES(1800), 6, 0x0EFFF004)
MOVE1(func_0082EBC0, , FRAMES(180), FRAMES(1800), 0xA, 0x0EF31004)

/* The moves with several ways end alike. */
#define STEP_DOES(obj, n) \
        if (func_00831C80(obj, n) != 0) { \
            return 1; \
        } \
        break;
#define STEPS_END(obj, what) \
    default: \
        return 1; \
    } \
    if ((obj)->STEP > 0) { \
        if (func_00832B20(obj, 0) != 0) { \
            if (func_00831C70(obj, 2) != 0) { \
                return 0; \
            } \
            if (func_00831760(obj, what) != 0) { \
                return 1; \
            } \
        } \
    } \
    return 0;

s32 func_0082ECB0(DrawObjFull *obj) {
    switch (obj->STEP) {
    case 0:
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(1800))
        switch (obj->unkFF6) {
        case 3:
        case 4:
            if (RND(100) < 50) {
                obj->STEP = 1;
            } else if (RND(100) < 80) {
                obj->STEP = 2;
            } else {
                GO(obj, 4, 0xA0);
                obj->STEP = 0;
            }
            break;
        default:
            obj->STEP = 3;
            obj->unk1044 = FRAMES(180);
            break;
        }
        break;
    case 1:
        STEP_DOES(obj, 0x10)
    case 2:
        if (func_00831CA0(obj, 2) != 0) {
            return 1;
        }
        break;
    case 3:
        STEP_DOES(obj, 0xC)
    STEPS_END(obj, 0x0EF31004)
}

/* Class 5: in reach or not, looking our way or not. */
s32 func_0082EEB0(DrawObjFull *obj) {
    switch (obj->STEP) {
    case 0:
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(900))
        if (func_00832370(obj) != 0) {
            if (func_0062DA50(obj->unk1068, obj, 1) == 0) {
                obj->STEP = 1;
            } else if (obj->unk1050 >= 2) {
                obj->STEP = 1;
            } else {
                obj->STEP = 2;
            }
        } else {
            if (func_0062DA50(obj->unk1068, obj, 1) == 0) {
                obj->STEP = 3;
            } else if (obj->unk1050 >= 2) {
                obj->STEP = 3;
            } else {
                obj->STEP = 4;
            }
        }
        break;
    case 1:
        STEP_DOES(obj, 2)
    case 2:
        STEP_DOES(obj, 0xA)
    case 3:
        STEP_DOES(obj, 0x14)
    case 4:
        STEP_DOES(obj, 0xB)
    STEPS_END(obj, 0x0EF3D06C)
}

s32 func_0082F0B0(DrawObjFull *obj) {
    switch (obj->STEP) {
    case 0:
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(1800))
        if (WEAPON(obj) & 0x10) {
            obj->STEP = 1;
        } else {
            obj->STEP = 2;
        }
        break;
    case 1:
        STEP_DOES(obj, 3)
    case 2:
        STEP_DOES(obj, 1)
    STEPS_END(obj, 0x0EF0D004)
}

#define MOVE3(name, n, what) \
s32 name(DrawObjFull *obj) { \
    switch (obj->STEP) { \
    case 0: \
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(1800)) \
        break; \
    case 1: \
        STEP_DOES(obj, n) \
    STEPS_END(obj, what) \
}

MOVE3(func_0082F210, 0xA, 0x0EF31004)
MOVE3(func_0082F310, 0x15, 0x0EF0D004)
MOVE3(func_0082F410, 0xA, 0x0EF31004)

/* Class 6: with a gun and it near, shoots from here (1), else mostly at it (2); with something else,
   the nearer it is the rather at it (4). */
#define MOVE6(name, gun, other, n4) \
s32 name(DrawObjFull *obj) { \
    switch (obj->STEP) { \
    case 0: \
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(1800)) \
        if (WEAPON(obj) & 0x10) { \
            if (obj->unk1050 == 0) { \
                obj->STEP = 1; \
            } else if (RND(100) < gun) { \
                obj->STEP = 2; \
            } else { \
                obj->STEP = 3; \
            } \
        } else { \
            switch (obj->unk1050) { \
            case 0: \
                obj->STEP = 4; \
                break; \
            case 1: \
                if (RND(100) < other) { \
                    obj->STEP = 3; \
                } else { \
                    obj->STEP = 4; \
                } \
                break; \
            case 2: \
            default: \
                if (RND(100) < other) { \
                    obj->STEP = 5; \
                    obj->unk1042 = FRAMES(180); \
                } else { \
                    obj->STEP = 4; \
                } \
                break; \
            } \
        } \
        break; \
    case 1: \
        STEP_DOES(obj, 9) \
    case 2: \
        STEP_DOES(obj, 0x14) \
    case 3: \
        STEP_DOES(obj, 0xA) \
    case 4: \
        if (func_00831C80(obj, n4) != 0) { \
            obj->STEP = 3; \
        } \
        break; \
    case 5: \
        if (obj->unk1042 != 0) { \
            obj->unk1042--; \
        } else { \
            return 1; \
        } \
        break; \
    STEPS_END(obj, 0x0EFFDF04) \
}

MOVE6(func_0082F510, 90, 30, 0x14)
MOVE6(func_0082F7E0, 70, 50, 0xF)

/* 0xC8, 0xD2: gets away (running, 7 times in 10). */
#define LEAVES(name, n) \
s32 name(DrawObjFull *obj) { \
    switch (obj->STEP) { \
    case 0: \
        MOVE_BEGIN(obj, FRAMES(180), FRAMES(600)) \
        obj->fight |= RND(100) < 70 ? 0x10 : 0; \
    case 1: \
        if (func_00831CA0(obj, n) != 0) { \
            return 1; \
        } \
        if (func_00832B20(obj, 0) != 0) { \
            if (func_00831760(obj, 0x0EF01004) != 0) { \
                return 1; \
            } \
        } \
        break; \
    default: \
        return 1; \
    } \
    return 0; \
}

LEAVES(func_0082FAB0, 2)
LEAVES(func_0082FBC0, 1)

/* What a move does (D_00839C10): 1 when done. Those that fire have the moving steps do it (unkFF8, unk103F). */

#define SUB_END(obj) \
    if ((obj)->SUB == 0xFF || (obj)->unkFF8 == 0) { \
        (obj)->SUB = 0; \
        return 1; \
    } \
    return 0;
#define SUB_END2(obj) \
    if ((obj)->SUB == 0xFF) { \
        (obj)->SUB = 0; \
        return 1; \
    } \
    return 0;
/* How often it fires: one, or a burst. */
#define SHOOTS(obj, n) \
        (obj)->unk1042 = n; \
        if (WEAPON(obj) & 8) { \
            (obj)->unk1042 *= 5; \
        }

/* 0, 4, 5, 7 */
s32 func_0082FCD0(DrawObjFull *obj) {
    return 1;
}

/* 1: one shot. */
s32 func_0082FCE0(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        obj->unk1042 = (WEAPON(obj) & 8) ? 5 : 1;
        func_00831CE0(obj, 4);
        break;
    }
    SUB_END(obj)
}

/* 2: one to three. */
s32 func_0082FD90(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        SHOOTS(obj, RND(3) + 1)
        func_00831CE0(obj, 4);
        break;
    }
    SUB_END(obj)
}

/* 3: three. */
s32 func_0082FE70(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        SHOOTS(obj, 3)
        func_00831CE0(obj, 4);
        break;
    }
    SUB_END(obj)
}

/* 6: until told to stop (0x64). */
s32 func_0082FF30(DrawObjFull *obj) {
    Thing *t = FOE(obj);

    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        if (t->kind == 0x2B && t->def == 0) {
            obj->unk1042 = 20;
        } else {
            obj->unk1042 = 0x100;
        }
        func_00831CE0(obj, 4);
        break;
    case 2:
        break;
    case 0x64:
        obj->SUB++;
        func_00831CE0(obj, 3);
        break;
    case 0x65:
        if (obj->fight & 4) {
            obj->SUB = 0xFF;
        }
        break;
    }
    SUB_END(obj)
}

/* Goes to a place by the enemy (func_008327C0's where). */
#define GOES(name, args, where) \
s32 name args { \
    switch (obj->SUB) { \
    case 0: \
        obj->SUB++; \
        obj->aim = 3; \
        if (func_008327C0(obj, where) != 0) { \
            GO(obj, 2, 0xC8); \
            obj->STEP = 0; \
            obj->SUB = 0; \
            return 0; \
        } \
        break; \
    case 1: \
        if (func_00832280(obj, 0) != 0) { \
            obj->SUB = 0xFF; \
        } \
        break; \
    default: \
        obj->SUB = 0xFF; \
        break; \
    } \
    SUB_END2(obj) \
}

GOES(func_00830030, (DrawObjFull *obj), 2)
GOES(func_008300F0, (DrawObjFull *obj, s32 where), where)

s32 func_008301A0(DrawObjFull *obj) {
    return func_008300F0(obj, 0);
}

s32 func_008301B0(DrawObjFull *obj) {
    return func_008300F0(obj, 1);
}

s32 func_008301C0(DrawObjFull *obj) {
    return func_008300F0(obj, 2);
}

/* 0xC: to another room. */
s32 func_008301D0(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
        obj->aim = 3;
        if (func_00832FE0(obj) != 0) {
            obj->SUB = 0xFF;
        }
        break;
    case 1:
        if (func_00832280(obj, 1) != 0) {
            obj->SUB = 0xFF;
        }
        break;
    default:
        obj->SUB = 0xFF;
        break;
    }
    SUB_END2(obj)
}

/* 0xD: at our player's nearest enemy. */
s32 func_00830270(DrawObjFull *obj) {
    u8 k;

    switch (obj->SUB) {
    case 0:
        obj->SUB++;
        k = D_003840E0[OUR.kind][0];
        if (k == 0xFF) {
            obj->SUB = 0xFF;
            break;
        }
        obj->unk1068 = &D_003FFCA0[k];
    case 1:
        obj->SUB++;
        obj->unk1042 = (WEAPON(obj) & 8) ? 5 : 1;
        func_00831CE0(obj, 6);
        break;
    case 2:
        break;
    case 0x64:
        obj->SUB++;
        func_00831CE0(obj, 3);
        break;
    case 0x65:
        if (obj->fight & 4) {
            obj->SUB = 0xFF;
        }
        break;
    }
    SUB_END(obj)
}

/* 0xE */
s32 func_008303D0(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        SHOOTS(obj, 1)
        func_00831CE0(obj, 4);
        break;
    }
    SUB_END(obj)
}

/* 0xF: walks up to it and attacks. */
s32 func_00830490(DrawObjFull *obj) {
    Thing *t = FOE(obj);

    switch (obj->SUB) {
    case 0:
        if (t->active == 0) {
            obj->SUB = 0xFF;
            break;
        }
        obj->SUB++;
    case 1:
        obj->SUB++;
        obj->unk1042 = (WEAPON(obj) & 8) ? 5 : 1;
        func_00831CE0(obj, 6);
        break;
    case 2:
        break;
    case 0x64:
        obj->SUB++;
        func_00831CE0(obj, 3);
        break;
    case 0x65:
        if (obj->fight & 4) {
            obj->SUB = 0xFF;
        }
        break;
    }
    SUB_END(obj)
}

/* 0x10: to our player. */
GOES(func_008305B0, (DrawObjFull *obj), 3)

s32 func_00830660(DrawObjFull *obj) {
    return func_008300F0(obj, 5);
}

s32 func_00830670(DrawObjFull *obj) {
    return func_008300F0(obj, 5);
}

s32 func_00830680(DrawObjFull *obj) {
    return func_008300F0(obj, 6);
}

/* 0x14: walks up to it and attacks one to three times. */
s32 func_00830690(DrawObjFull *obj) {
    Thing *t = FOE(obj);

    switch (obj->SUB) {
    case 0:
        if (t->active == 0) {
            obj->SUB = 0xFF;
            break;
        }
        obj->SUB++;
    case 1:
        obj->SUB++;
        SHOOTS(obj, RND(3) + 1)
        func_00831CE0(obj, 6);
        break;
    }
    SUB_END(obj)
}

/* 0x15: walks up to it. */
s32 func_00830790(DrawObjFull *obj) {
    Thing *t = FOE(obj);

    switch (obj->SUB) {
    case 0:
        if (t->active == 0) {
            obj->SUB = 0xFF;
            break;
        }
        obj->SUB++;
    case 1:
        obj->SUB++;
        func_00831CE0(obj, 5);
        break;
    case 2:
        if (obj->fight & 4) {
            obj->SUB = 0xFF;
        }
        break;
    }
    SUB_END(obj)
}

/* 0x16: aims until it comes in reach, and attacks one to three times. */
s32 func_00830850(DrawObjFull *obj) {
    switch (obj->SUB) {
    case 0:
        obj->SUB++;
    case 1:
        obj->SUB++;
        SHOOTS(obj, RND(3) + 1)
        obj->unk1046 = FRAMES(180);
        func_00831CE0(obj, 7);
        break;
    case 2:
        if (obj->fight & 4) {
            obj->SUB = 0xFF;
        }
        break;
    }
    SUB_END(obj)
}

/* How it gets away (D_00839C70). */
s32 func_00830970(DrawObjFull *obj) {
    return 1;
}

#define FLEES(name) \
s32 name(DrawObjFull *obj) { \
    switch (obj->SUB) { \
    case 0: \
        obj->SUB++; \
        func_0082A690(obj, 2); \
        break; \
    case 1: \
        if (func_00832280(obj, 0) != 0) { \
            obj->SUB = 0xFF; \
        } \
        break; \
    default: \
        obj->SUB = 0xFF; \
        break; \
    } \
    SUB_END2(obj) \
}

FLEES(func_00830980)
FLEES(func_00830A10)
FLEES(func_00830AA0)

/* Moving step 3: presses what the move wants (unk103F), aiming, getting away or going (aim). */
void func_00830B30(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk1008[1] = 0;
        obj->unk1008[2] = 0;
        obj->unk1008[3] = 0;
    case 1:
        switch (obj->aim) {
        case 1:
        case 4:
        case 5:
        case 6:
            if (func_00831D20(obj, obj->unk103F) != 0) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        case 2:
            if (func_00831D40(obj, obj->unk103F) != 0) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        case 3:
            if (func_00831D60(obj, obj->unk103F) != 0) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        case 0:
        default:
            obj->unk1008[0] = 0xFF;
            break;
        }
        break;
    default:
        obj->unk1008[0] = 0xFF;
        break;
    }
    if (obj->unk1008[0] == 0xFF) {
        obj->fight |= 4;
        obj->aim = 0;
        func_0082A690(obj, 0);
        obj->unk1008[0] = 0;
    }
}

/* The pressing (D_00839CA0): R1 0x400 held to aim, 0x20 fires, 0x10 kicks (without shots), 0x800 the
   nearest target, 0x11 forward, 0x12 turns. */
#define PAD_END(obj, k) \
    if ((obj)->unk1008[k] == 0xFF) { \
        (obj)->unk1008[k] = 0; \
        return 1; \
    } \
    return 0;

/* 0 */
s32 func_00830C40(DrawObjFull *obj) {
    return 0;
}

/* 1: raises its weapon. */
s32 func_00830C50(DrawObjFull *obj) {
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            obj->unk1008[2]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->act[1] == 1) {
            obj->unk1008[2] = 0xFF;
        }
        if (!(WEAPON(obj) & 2)) {
            obj->unk1008[2] = 0xFF;
        }
        break;
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->ctrl.cur |= 0x400;
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* 2: attacks once. */
s32 func_00830D30(DrawObjFull *obj) {
    s32 how;

    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80 && (obj->act[1] == 1 || (obj->act[1] == 0 && !(WEAPON(obj) & 2)))) {
            obj->unk1008[2]++;
            obj->ctrl.pressed |= 0x800;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80 && (obj->act[1] == 1 || (obj->act[1] != 0xA && !(WEAPON(obj) & 2)))) {
            obj->unk1008[2]++;
            how = func_00832510(obj);
            if (obj->unkCDC == 0xFF) {
                how = 2;
            }
            switch (how) {
            case 0:
                obj->ctrl.pressed |= 0x20;
                obj->ctrl.prev[0] &= ~0x20;
                break;
            case 1:
                obj->ctrl.pressed |= 0x10;
                obj->ctrl.prev[0] &= ~0x10;
                break;
            case 2:
            default:
                obj->unk1070 = 0;
                obj->unk1042 = 0;
                obj->unk1008[2] = 0xFF;
                break;
            }
        }
        break;
    case 3:
        obj->ctrl.cur |= 0x400;
        if ((WEAPON(obj) & 8) && SHOTS(obj) != 0) {
            if (obj->unk1042 != 0) {
                obj->ctrl.cur |= 0x20;
            }
            if (obj->unkC == 0 && obj->unk1042 != 0) {
                obj->unk1042--;
            }
        }
        if (!(obj->unk54F == 0x80 && obj->act[1] == 1)) {
            break;
        }
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    PAD_END(obj, 2)
}

/* 3: lowers it. */
s32 func_00830FE0(DrawObjFull *obj) {
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        if (obj->unk54F != 0) {
            break;
        }
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    PAD_END(obj, 2)
}

/* Attacks unk1042 times, then goes on. */
#define ATTACKS(obj) \
        if ((obj)->unk1042 == 0) { \
            (obj)->unk1008[1]++; \
        } else if (func_00831D20(obj, 2) != 0) { \
            if ((obj)->unk1042 == 0) { \
                (obj)->unk1008[1]++; \
            } else { \
                (obj)->unk1042--; \
            } \
        } \
        break;
#define PRESSES(obj, n) \
        if (func_00831D20(obj, n) != 0) { \
            (obj)->unk1008[1]++; \
        } \
        break;

/* 4: raises it, attacks unk1042 times, lowers it. */
s32 func_00831040(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        PRESSES(obj, 1)
    case 2:
        ATTACKS(obj)
    case 3:
        PRESSES(obj, 3)
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    PAD_END(obj, 1)
}

/* 5: walks up to it (2: it is right there already, or gone). */
s32 func_00831140(DrawObjFull *obj) {
    Thing *t = FOE(obj);
    s16 a;
    f32 dx, dz;

    if (t == NULL) {
        return 2;
    }
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        if (func_00832370(obj) != 0) {
            obj->unk1008[2] = 0xFF;
            break;
        }
        dx = t->pos[0] - obj->unk38[0];
        dz = t->pos[2] - obj->unk38[2];
        if (dx * dx + dz * dz < 100.0f) {
            return 2;
        }
        if (obj->unk54F != 5) {
            a = func_00346C50(obj->unk38, t->pos);
            if (((a - obj->unk92 + 0x4000) & 0xFFFF) >= 0x8000) {
                obj->ctrl.prev[0] = 0;
                obj->ctrl.cur = 0x12;
                obj->ctrl.pressed = 0x12;
            } else {
                obj->ctrl.cur |= 0x11;
                obj->unk92 = a;
            }
        }
        break;
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    PAD_END(obj, 2)
}

/* 6: the two together. */
s32 func_00831280(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        switch (func_00831D20(obj, 5)) {
        case 0:
            break;
        case 1:
            obj->unk1008[1]++;
            break;
        case 2:
        default:
            obj->unk1008[0] = 0xFF;
            obj->unk1008[1] = 0xFF;
            break;
        }
        break;
    case 2:
        PRESSES(obj, 1)
    case 3:
        ATTACKS(obj)
    case 4:
        if (func_00831D20(obj, 3) != 0) {
            obj->unk1008[1] = 0xFF;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    PAD_END(obj, 1)
}

/* 7: raises it, waits (unk1046) for it to come in reach, attacks. */
s32 func_008313E0(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        PRESSES(obj, 1)
    case 2:
        obj->ctrl.cur |= 0x400;
        obj->ctrl.pressed |= 0x800;
        if (func_00832370(obj) != 0) {
            obj->unk1008[1]++;
        } else if (obj->unk1046 == 0) {
            obj->unk1008[1] = 4;
        } else {
            obj->unk1046--;
        }
        break;
    case 3:
        ATTACKS(obj)
    case 4:
        PRESSES(obj, 3)
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    PAD_END(obj, 1)
}

/* The pressing while it goes somewhere (D_00839CF0). */
s32 func_00831550(DrawObjFull *obj) {
    return 0;
}

/* 1: straight away from it, up to 1000. */
s32 func_00831560(DrawObjFull *obj) {
    Thing *t = FOE(obj);

    if (t == NULL) {
        obj->unk1008[1] = 0xFF;
    }
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
        obj->unk92 = func_00346C50(obj->unk38, t->pos) + 0x8000;
    case 1:
        if (D_00385490[obj->kind][t->index].dist > 1000.0f) {
            obj->unk1008[1] = 0xFF;
        } else {
            obj->ctrl.cur |= 0x11;
            obj->unk92 = func_00346C50(obj->unk38, t->pos) + 0x8000;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    PAD_END(obj, 1)
}

s32 func_00831680(DrawObjFull *obj) {
    return 1;
}

s32 func_00831690(DrawObjFull *obj) {
    return 1;
}

s32 func_008316A0(DrawObjFull *obj) {
    return 1;
}

/* ... while it gets away (D_00839CC0). */
s32 func_008316B0(DrawObjFull *obj) {
    return 0;
}

s32 func_008316C0(DrawObjFull *obj) {
    return func_008316D0(obj);
}

/* 2: until it leaves its next place. */
s32 func_008316D0(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        if (func_008270C0(50.0f, obj->unk38, obj->unk101C) == 0) {
            obj->unk1008[1] = 0xFF;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    PAD_END(obj, 1)
}

/* Whether one of `what` is so (the bits below), and the move should end. */
#ifndef VERSION_F2
s32 func_00831760(DrawObjFull *obj, u32 what) {
    s32 r = 0;
    Thing *t = FOE(obj);

    if (t == NULL) {
        return 1;
    }
    if (what == 0) {
        return 0;
    }
    if (what & 4) {
        if (obj->unkBA0 & GAME(0x200, 0x400)) {
            r = 1;
        }
    }
    if (what & 8) {
        if (obj->unkB9C < 2 && obj->unkB9B == 2) {
            r = 1;
        }
    }
    if (what & 0x10) {
        if (obj->unkB9C == 2 && obj->unkB9B < 2) {
            r = 1;
        }
    }
    if (what & 0x20) {
        if (obj->unkBA0 & 8) {
            r = 1;
        }
    }
    if (what & 0x40) {
        if (obj->unkBA0 & 2) {
            r = 1;
        }
    }
    if (what & 0x80) {
        if (obj->unkC5A == 1) {
            r = 1;
        }
    }
    if (what & 0x100) {
        if (OUR.unkBA0 & GAME(0x200, 0x400)) {
            r = 1;
        }
    }
    if (what & 0x200) {
        if (OUR.unkB9C < 2 && OUR.unkB9B == 2) {
            r = 1;
        }
    }
    if (what & 0x400) {
        if (OUR.unkBA0 & 2) {
            r = 1;
        }
    }
    if (what & 0x800) {
        if (OUR.unkBA0 & 8) {
            r = 1;
        }
    }
    if (what & 0x1000) {
        if (OUR.unkBA0 & GAME(0x200, 0x400)) {
            r = 1;
        }
        if (OUR.unkB9C < 2 && OUR.unkB9B == 2) {
            r = 1;
        }
        if (OUR.unkBA0 & 2) {
            r = 1;
        }
        if (OUR.unkBA0 & 8) {
            r = 1;
        }
    }
    if (what & 0x2000) {            /* another weapon in hand */
        if (obj->unk1051[0] != func_00836050(obj->unkC7C)) {
            r = 1;
        }
    }
    if (what & 0x4000) {            /* it is empty */
        s32 w = obj->unkC7C;
        if (w != 0 && D_003967D0[(u8)w].unk24 == 0) {
            r = 1;
        }
    }
    if (what & 0x8000) {            /* it's gone */
        if ((obj->fight & 1) && obj->unkC7C == 0) {
            r = 1;
        }
    }
    if (what & 0x10000) {
        if (obj->unkBA0 & 2) {
            r = 1;
        }
    }
    if (what & 0x20000) {           /* the enemy is dead, away, down */
        if (D_0071A030[t->set].unk45 & 1) {
            r = 1;
        }
    }
    if (what & 0x40000) {
        if (D_0071A030[t->set].unk45 & 0x10) {
            r = 1;
        }
    }
    if (what & 0x80000) {
        if (obj->aim != 4 && (D_0071A030[t->set].unk45 & 2)) {
            r = 1;
        }
    }
    if (what & 0x100000) {
        if (func_00823980(obj, 1)) {
            r = 1;
        }
    }
    if (what & 0x200000) {          /* the time is up */
        if (obj->unk1040 != 0) {
            obj->unk1040--;
        } else {
            r = 1;
        }
    }
    if (what & 0x400000) {
        if (func_00823980(obj, 0x20)) {
            r = 1;
        }
    }
    if (what & 0x800000) {
        if (func_00823980(obj, 0x40)) {
            r = 1;
        }
    }
    if (what & 0x1000000) {         /* our player isn't held any more */
        if (OUR.act[0] != 5) {
            r = 1;
        }
    }
    if (what & 0x2000000) {
        if (obj->unk1080 == 1) {
            r = 1;
        }
    }
    if (what & 0x4000000) {
        if (obj->unk108A != 0) {
            r = 1;
        }
    }
    if (what & 0x8000000) {
        if (obj->unk54F == 0x3B) {
            r = 1;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003967F4[][0x1E];
extern u8 D_0071A075[];

s32 func_00831760(DrawObjFull *obj, u32 what) {
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_10;
    s32 var_v0_11;
    s32 var_v0_12;
    s32 var_v0_13;
    s32 var_v0_14;
    s32 var_v0_15;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;

    u8 *temp_s0;

    temp_s0 = obj->unk1068;
    var_s1 = 0;
    if (temp_s0 == NULL) {
        return 1;
    }
    if (what == 0) {
        return 0;
    }
    if (what & 4) {
        var_v0_2 = what & 8;
        if (obj->unkBA0 & 0x400) {
            var_s1 = 1;
            goto block_7;
        }
    } else {
block_7:
        var_v0_2 = what & 8;
    }
    var_v0_3 = what & 0x10;
    if (var_v0_2 != 0) {
        if (((s32)obj->unkB9C < 2) && (obj->unkB9B == 2)) {
            var_s1 = 1;
        }
        var_v0_3 = what & 0x10;
    }
    var_v0_4 = what & 0x20;
    if (var_v0_3 != 0) {
        if ((obj->unkB9C == 2) && ((s32)obj->unkB9B < 2)) {
            var_s1 = 1;
        }
        var_v0_4 = what & 0x20;
    }
    var_v0_5 = what & 0x40;
    if (var_v0_4 != 0) {
        if (obj->unkBA0 & 8) {
            var_s1 = 1;
        }
        var_v0_5 = what & 0x40;
    }
    var_v0_6 = what & 0x80;
    if (var_v0_5 != 0) {
        if (obj->unkBA0 & 2) {
            var_s1 = 1;
        }
        var_v0_6 = what & 0x80;
    }
    var_v0_7 = what & 0x100;
    if (var_v0_6 != 0) {
        if (obj->unkC5A == 1) {
            var_s1 = 1;
        }
        var_v0_7 = what & 0x100;
    }
    var_v0_8 = what & 0x200;
    if (var_v0_7 != 0) {
        if (D_00476DD0->unkBA0 & 0x400) {
            var_s1 = 1;
        }
        var_v0_8 = what & 0x200;
    }
    var_v0_9 = what & 0x400;
    if (var_v0_8 != 0) {
        if (((s32)D_00476DD0->unkB9C < 2) && (D_00476DD0->unkB9B == 2)) {
            var_s1 = 1;
        }
        var_v0_9 = what & 0x400;
    }
    var_v0_10 = what & 0x800;
    if (var_v0_9 != 0) {
        if (D_00476DD0->unkBA0 & 2) {
            var_s1 = 1;
        }
        var_v0_10 = what & 0x800;
    }
    var_v0_11 = what & 0x1000;
    if (var_v0_10 != 0) {
        if (D_00476DD0->unkBA0 & 8) {
            var_s1 = 1;
        }
        var_v0_11 = what & 0x1000;
    }
    var_v0_12 = what & 0x2000;
    if (var_v0_11 != 0) {
        if (D_00476DD0->unkBA0 & 0x400) {
            var_s1 = 1;
        }
        var_v0_13 = D_00476DD0->unkBA0 & 2;
        if ((s32)D_00476DD0->unkB9C < 2) {
            if (D_00476DD0->unkB9B == 2) {
                var_s1 = 1;
            }
            var_v0_13 = D_00476DD0->unkBA0 & 2;
        }
        if (var_v0_13 != 0) {
            var_s1 = 1;
        }
        if (D_00476DD0->unkBA0 & 8) {
            var_s1 = 1;
        }
        var_v0_12 = what & 0x2000;
    }
    var_v0_14 = what & 0x4000;
    if (var_v0_12 != 0) {
        if (obj->unk1051[0] != (func_00836050(obj->unkC7C) & 0xFF)) {
            var_s1 = 1;
        }
        var_v0_14 = what & 0x4000;
    }
    var_v0_15 = what & 0x8000;
    if (var_v0_14 != 0) {
        if ((obj->unkC7C != 0) && (*D_003967F4[obj->unkC7C & 0xFF] == 0)) {
            var_s1 = 1;
        }
        var_v0_15 = what & 0x8000;
    }
    if (var_v0_15 != 0) {
        if ((obj->fight & 1) && (obj->unkC7C == 0)) {
            var_s1 = 1;
        }
    }
    if (what & 0x10000) {
        if (obj->unkBA0 & 2) {
            var_s1 = 1;
        }
    }
    if (what & 0x20000) {
        if (FIELD((D_0071A075 + (FIELD(temp_s0, u8, 0xBB0) * 0x60)), u8, 0) & 1) {
            var_s1 = 1;
        }
    }
    if (what & 0x40000) {
        if (FIELD((D_0071A075 + (FIELD(temp_s0, u8, 0xBB0) * 0x60)), u8, 0) & 0x10) {
            var_s1 = 1;
        }
    }
    if (what & 0x80000) {
        if ((obj->aim != 4) && (FIELD((D_0071A075 + (FIELD(temp_s0, u8, 0xBB0) * 0x60)), u8, 0) & 2)) {
            var_s1 = 1;
        }
    }
    if (what & 0x100000) {
        if (func_00823980(obj, 1) != 0) {
            var_s1 = 1;
        }
    }
    if (what & 0x200000) {
        if (obj->unk1040 != 0) {
            obj->unk1040--;
        } else {
            var_s1 = 1;
        }
    }
    if (what & 0x400000) {
        if (func_00823980(obj, 0x20) != 0) {
            var_s1 = 1;
        }
    }
    if (what & 0x800000) {
        if (func_00823980(obj, 0x40) != 0) {
            var_s1 = 1;
        }
    }
    if (what & 0x01000000) {
        if (D_00476DD0->act[0] != 5) {
            var_s1 = 1;
        }
    }
    if (what & 0x02000000) {
        if (FIELD(obj, u8, 0x10A0) == 1) {
            var_s1 = 1;
        }
    }
    if (what & 0x04000000) {
        if (FIELD(obj, u16, 0x10AA) != 0) {
            var_s1 = 1;
        }
        if (obj->unk109A != 0) {
            var_s1 = 1;
        }
    }
    var_v0 = var_s1;
    if (what & 0x08000000) {
        if (obj->unk54F == 0x3B) {
            var_s1 = 1;
        }
        var_v0 = var_s1;
    }
    return var_v0;
}
#endif

s32 func_00831C70(DrawObjFull *obj, s32 n) {
    return 0;
}

s32 func_00831C80(DrawObjFull *obj, s32 n) {
    return D_00839C10[n](obj);
}

s32 func_00831CA0(DrawObjFull *obj, s32 n) {
    if (obj->fight & 0x10) {
        obj->unkBA0 |= GAME(0x2000000, 0x8000);
    }
    return D_00839C70[n](obj);
}

/* Has the moving steps press n (func_00830B30). */
s32 func_00831CE0(DrawObjFull *obj, s32 n) {
    obj->fight &= ~4;
    obj->unk103F = n;
    func_0082A690(obj, 3);
    return 0;
}

s32 func_00831D20(DrawObjFull *obj, s32 n) {
    return D_00839CA0[n](obj);
}

s32 func_00831D40(DrawObjFull *obj, s32 n) {
    return D_00839CC0[n](obj);
}

s32 func_00831D60(DrawObjFull *obj, s32 n) {
    return D_00839CF0[n](obj);
}

/* What it starts with in its hand. */
void func_00831D80(DrawObjFull *obj) {
    obj->fight = 0;
    obj->unk104C = 0;
    if (obj->unkC7C != 0) {
        obj->fight |= 1;
    }
    obj->unk1051[0] = func_00836050(obj->unkC7C);
}

/* 2: the nearest enemy is another one. */
#ifndef VERSION_F2
void func_00831DD0(DrawObjFull *obj) {
    if ((u8)obj->unk106E == 0xFF) {
        obj->fight |= 2;
    }
    if (&D_003FFCA0[(u8)obj->unk106E] != obj->unk1068) {
        obj->fight |= 2;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00831DD0(DrawObjFull *obj) {
    s32 var_v1;

    if ((u8)obj->unk106E == 0xFF) {
        var_v1 = obj->fight | 2;
        goto block_4;
    }
    if (&D_003FFCA0[(u8)obj->unk106E] != obj->unk1068) {
        var_v1 = obj->fight | 2;
block_4:
        obj->fight = var_v1;
    }
}
#endif

/* How brave it is: its health, the virus, danger, poison, the weapon in its hand. */
s32 func_00831E30(DrawObjFull *obj) {
    s32 r = 0;

    r += D_00839AF0[func_005C6170(obj->kind)];
    r += D_00839B00[func_005C6240(obj->kind)];
    if (obj->unkBA0 & 2) {
        r += D_00839B10[0];
    }
    if (obj->unkBA0 & 1) {
        r += D_00839B10[1];
    }
    if (obj->unkC7C != 0) {
        r += func_00835EF0(obj->unkC7C);
    }
    return r;
}

#ifdef NON_MATCHING   /* the last branch */
s32 func_00831EF0(DrawObjFull *obj, u32 brave) {
    if (brave >= D_00839B20[obj->unkB98].v[0]) {
        return 3;
    }
    if (brave >= D_00839B20[obj->unkB98].v[1]) {
        return 0;
    }
    return brave >= D_00839B20[obj->unkB98].v[2] ? 1 : 2;
}
#endif

/* The plan's choice: gets away (1), or attacks, from afar or near (0). behind: an enemy that looks
   the other way has chances of its own. */
#ifdef NON_MATCHING   /* registers */
s32 func_00831F70(DrawObjFull *obj, s32 behind) {
    f32 *p = D_00839500[obj->plan].leave;
    Thing *t;
    s16 a;

    if (behind == 1) {
        t = FOE(obj);
        if (t != NULL) {
            a = func_00346C50(obj->unk38, t->pos);
            if (((s16)(t->rot[1] - a + 0x4000) & 0xFFFF) < 0x8001) {
                p = D_00839500[obj->plan].leaveBehind;
            }
        }
    }
    if (RND(100) < p[obj->unk1050]) {
        if (RND(100) < D_00839500[obj->plan].afar && func_00832510(obj) == 0) {
            GO(obj, 6, 0x3C);
            return 0;
        }
        GO(obj, 2, 0xC8);
        return 1;
    }
    GO(obj, 1, 0x32);
    return 0;
}
#endif

/* An enemy that is down: leaves it or finishes it (1). */
s32 func_00832130(DrawObjFull *obj) {
    FightPlan *p = &D_00839500[obj->plan];
    f32 r;

    if (!(FOE_SET(obj).unk45 & 2)) {
        return 0;
    }
    if (RND(100) < p->downLeave) {
        GO(obj, 2, 0xD2);
    } else {
        r = RND(100);
        if (r < p->downA) {
            GO(obj, 4, 0x96);
        } else if (r < p->downA + p->downB) {
            GO(obj, 4, 0xA0);
        } else {
            GO(obj, 2, 0xD2);
        }
    }
    return 1;
}

/* On its way: 1 there, 3 no way, 4 a way out of the room (unless through). */
s32 func_00832280(DrawObjFull *obj, s32 through) {
    obj->unk105A = func_00826BD0(obj);
    if (obj->unk105A < 0) {
        return 3;
    }
    if (through == 0) {
        switch (obj->unkFF6) {
        case 3:
        case 4:
        case 5:
            if (func_00829350(obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100E) != NULL) {
                return 4;
            }
            break;
        }
    }
    if (obj->unk105A == 1) {
        if (obj->unkFF8 == 0) {
            obj->unk1096 = 0xF;
            if (func_00823780(obj) != 0) {
                obj->fight |= 8;
            }
            return 1;
        }
    }
    return 0;
}

/* Whether the enemy is in reach of what it would attack with. */
#ifdef NON_MATCHING   /* two registers */
s32 func_00832370(DrawObjFull *obj) {
    Thing *t = FOE(obj);
    s32 how = func_00832510(obj);
    f32 reach;
    f32 *at;

    if (obj->unkC53[0] != 0 && FIELD(obj, void *, 0xC54) == obj->unk1068) {
        return 1;
    }
    if (how == 1) {
        reach = 100.0f;
    } else {
        reach = 100.0f * D_006E5940[(u16)obj->unkCA8].reach;
    }
    if (t->kind == 0x13 && reach < 200.0f) {
        reach = 200.0f;
    }
    if (obj->aim == 6 && how == 0 && !(WEAPON(obj) & 0x10)) {
        reach += 100.0f;
    }
    if (F2_ONLY(t->model != NULL &&) ((void **)t->model->unk820)[0] != NULL) {
        at = (f32 *)(((u8 **)t->model->unk820)[t->unk551] + 0x30);
    } else {
        at = t->pos;
    }
    if (reach > func_001916E0((f32 *)(*(u8 **)((u8 *)obj->model + 0x84C) + 0x30), at)) {
        return 1;
    }
    return 0;
}
#endif

/* What it can attack with: 0 its weapon (or fists), 1 a kick (some characters, the weapon empty), 2 nothing. */
#ifndef VERSION_F2
s32 func_00832510(DrawObjFull *obj) {
    s32 w = obj->unkC7C;

    if (w == 0) {
        return 0;
    }
    if (D_003967D0[(u8)w].unk24 != 0) {
        return 0;
    }
    switch (obj->unkB98) {
    case 0:
        return 1;
    case 3:
        return 1;
    default:
        return 2;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003967F4[][0x1E];

s32 func_00832510(DrawObjFull *obj) {
    if (obj->unkC7C == 0) {
        return 0;
    }
    if (*D_003967F4[obj->unkC7C & 0xFF] != 0) {
        return 0;
    }
    switch (obj->unkB98) {
    case 0:
        return 1;
    case 3:
    case 4:
        return 1;
    default:
        return 2;
    }
}
#endif

/* The place of its room nearest to pos that is in sight of it, and at least the enemy's danger
   distance `near` from the partner (-1 none). */
#ifdef NON_MATCHING   /* first draft */
s8 func_00832580(DrawObjFull *obj, f32 *pos, s32 near) {
    f32 dist[0x80];
    s32 idx[0x80];
    s32 hit;
    Thing *t = FOE(obj);
    s32 total = D_0084E2B0[obj->unk1E2].nplaces;
    SglPlace *p = D_0084E2B0[obj->unk1E2].places;
    f32 r = 100.0f * D_00838D60[D_00839AB0[t->kind]][near];
    s32 n = 0;
    s32 i, j, best;

    for (i = 0; i < total; i++, p++) {
        if (p->used != 0 && p->who == 0) {
            if (!(func_001916E0(p->pos, obj->unk38) < r)) {
                f32 d = func_001916E0(p->pos, pos);
                idx[n] = i;
                dist[n] = d;
                n++;
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (dist[i] > dist[j]) {
                s32 k = idx[i];
                f32 d = dist[i];
                dist[i] = dist[j];
                idx[i] = idx[j];
                dist[j] = d;
                idx[j] = k;
            }
        }
    }
    best = -1;
    for (i = 0; i < n; i++) {
        if ((s8)func_00549860(D_0084E2B0[obj->unk1E2].places[idx[i]].pos, pos, -1, 0, &hit) == 0) {
            best = idx[i];
            break;
        }
    }
    return best;
}
#endif

/* Sets out for a place by the enemy: in front of it (4 behind: + 4) at one of its three danger distances (0-2),
   3 by our player. 1 when it can't. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_008327C0(DrawObjFull *obj, s32 where) {
    Thing *t = FOE(obj);
    f32 v[3];
    f32 to[3];
    s32 behind, near = 0;
    s16 a;
    s8 place;

    switch (where) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        behind = 0;
        switch (where) {
        case 0:
        case 3:
            near = 0;
            break;
        case 4:
            behind = 1;
            near = 0;
            break;
        case 1:
            behind = 0;
            near = 1;
            break;
        case 5:
            behind = 1;
            near = 1;
            break;
        case 2:
            behind = 0;
            near = 2;
            break;
        case 6:
            behind = 1;
            near = 2;
            break;
        }
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 100.0f * D_00838D60[D_00839AB0[t->kind]][near];
        a = func_00346C50(t->pos, obj->unk38);
        if (behind != 0) {
            a -= 0x8000;
        }
        func_00191590(v, D_00239E18 * (a & 0xFFFF) / 65536.0f);
        v[0] += t->pos[0];
        v[1] += t->pos[1];
        v[2] += t->pos[2];
        break;
    case 3:
        if (obj->unk1E2 != D_00306590.unk1C) {
            return 1;
        }
        v[0] = OUR.unk38[0];
        v[1] = OUR.unk38[1];
        v[2] = OUR.unk38[2];
        break;
    default:
        return 1;
    }
    place = func_00832580(obj, v, near);
    if (place == -1) {
        return 1;
    }
    if (obj->unk100C == place) {
        return 1;
    }
    func_00827130(to, obj->unk1E2, place);
    if (func_00826850(obj, to, obj->unk1E2) == -1) {
        return 1;
    }
    func_0082A690(obj, 2);
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_008327C0(DrawObjFull *obj, s32 where) {
    u8 frame[0x70];
    Vec3 v;
    s32 var_s0;
    s32 var_s1;
    s64 temp_a2;
    s64 var_v0;

    u8 *temp_s2;

    temp_s2 = obj->unk1068;
    switch (where) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        var_s0 = 0;
        switch (where) {
        default:
            var_s1 = 0;
            break;
        case 4:
            var_s0 = 1;
            var_s1 = 0;
            break;
        case 1:
            var_s0 = 0;
            var_s1 = 1;
            break;
        case 5:
            var_s0 = 1;
            var_s1 = 1;
            break;
        case 2:
            var_s0 = 0;
            var_s1 = 2;
            break;
        case 6:
            var_s0 = 1;
            var_s1 = 2;
            break;
        }
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 100.0f * (f32)FIELD(((D_00839AB0[FIELD(temp_s2, u8, 3)] * 4) + &(*D_00838D60)[var_s1]), s8, 0);
        var_v0 = (s16)(func_00346C50((const f32 *)((u8 *)temp_s2 + 0x38), obj->unk38));
        if (var_s0 != 0) {
            var_v0 = (s16)((var_v0 - 0x8000));
        }
        func_00191590(&v.x, (D_00239E18 * (f32)(((s16)(var_v0)) & 0xFFFF)) / 65536.0f);
        v.x += FIELD(temp_s2, f32, 0x38);
        v.y += FIELD(temp_s2, f32, 0x3C);
        v.z += FIELD(temp_s2, f32, 0x40);
block_23:
        temp_a2 = (s8)(func_00832580(obj, &v.x, var_s1));
        if (temp_a2 == -1) {
            return 1;
        }
        if (obj->unk100C == temp_a2) {
            return 1;
        }
        func_00827130((f32 *)(frame + 0x50), (s32)obj->unk1E2, (s32)temp_a2);
        if (func_00826850(obj, (f32 *)(frame + 0x50), (s32)obj->unk1E2) == -1) {
            return 1;
        }
        func_0082A690(obj, 2);
        return 0;
    case 3:
        if (obj->unk1E2 != D_00306590.unk1C) {
            return 1;
        }
        FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
        FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
        FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
        goto block_23;
    case 7:
        if (obj->unk1E2 != D_00306590.unk1C) {
            return 1;
        }
        FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
        FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
        FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
        if (func_00826850(obj, &v.x, (s32)obj->unk1E2) == -1) {
            return 1;
        }
        func_0082A690(obj, 2);
        return 0;
    default:
        return 1;
    }
}
#endif
#endif

/* With nothing to attack with it gets away. */
#ifdef NON_MATCHING   /* waits on func_00832510 being static */
s32 func_00832A30(DrawObjFull *obj) {
    if (func_00832510(obj) == 2) {
        GO(obj, 2, 0xC8);
        return 1;
    }
    return 0;
}
#endif

/* Our player is held: helps, by the plan's chance. */
#ifndef VERSION_F2
s32 func_00832A70(DrawObjFull *obj) {
    if (OUR.act[0] != 5) {
        return 0;
    }
    if (RND(100) < D_00839500[obj->plan].help) {
        GO(obj, 5, 0x64);
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s8 F2_D_007F1EB9[];

s32 func_00832A70(DrawObjFull *obj) {
    f32 var_f20;

    s32 var_v0;

    if (D_00476DD0->act[0] != 5) {
        return 0;
    }
    var_v0 = D_00476DD0->unk1075 == 5;
    if (var_v0 != 0) {
        var_v0 = obj->unk1084 != 0;
    }
    var_f20 = 0.0f;
    if (((f32)F2_D_007F1EB9[obj->unk1077_] + (f32)var_v0) != 0.0f) {
        var_f20 = 30.0f;
    }
    if ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < var_f20) {
        obj->aim = 5;
        obj->unkFFC[1] = 0x64;
        return 1;
    }
    return 0;
}
#endif

/* Whether the move may end now: not in the middle of some actions, nor (a == 0 only) before its time. */
#ifndef VERSION_F2
s32 func_00832B20(DrawObjFull *obj, s32 a) {
    if (obj->unk54F == 0x1A) {
        return 0;
    }
    if (obj->unk54F == 0xA) {
        return 0;
    }
    if (obj->unk54F == 0x27) {
        return 0;
    }
    if (obj->unk54F == 6) {
        return 0;
    }
    if (obj->unk54F == 0x31) {
        return 0;
    }
    if (obj->unkBA4 & 0x10000) {
        return 0;
    }
    if (obj->unkBA0 & 8) {
        return 1;
    }
    if (obj->unk54F == 0x3B) {
        return 1;
    }
    if (obj->unk1080 == 1) {
        return 1;
    }
    if (obj->unk108A != 0) {
        return 1;
    }
    if (obj->unkBA0 & GAME(0x200, 0x400)) {
        return 1;
    }
    if (obj->unk1070 != 0) {
        return 0;
    }
    return a == 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00832B20(DrawObjFull *obj, s32 a) {
    s32 temp_a3;

    switch (obj->unk54F) {
    case 0x1A:
        return 0;
    case 0xA:
        return 0;
    case 0x27:
        return 0;
    case 6:
        return 0;
    case 0x31:
        return 0;
    default:
        if (obj->unkBA4 & 0x10000) {
            return 0;
        }
        temp_a3 = obj->unkBA0;
        if (temp_a3 & 8) {
            return 1;
        }
        if (obj->unk54F == 0x3B) {
            return 1;
        }
        if (FIELD(obj, u8, 0x10A0) == 1) {
            return 1;
        }
        if (FIELD(obj, u16, 0x10AA) != 0) {
            return 1;
        }
        if (obj->unk109A != 0) {
            return 1;
        }
        if (temp_a3 & 0x400) {
            return 1;
        }
        if (obj->unk1070 != 0) {
            return 0;
        }
        return a == 0;
    }
}
#endif

ret_s8 func_00827D60(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb, f32 *len,
                     u16 *kind, s32 a);

/* The links out of a room (and variant) it can get to from place (back: that lead there), the
   nearest first, into found; without quick also each way's next places and their points. How many. */
#ifdef NON_MATCHING   /* first draft */
s32 func_00832C20(DrawObjFull *obj, s32 room, s32 variant, s32 place, u8 *found, s8 *na, s8 *nb, Vec3 *pa,
                  Vec3 *pb, u8 *skip, s32 back, s32 quick) {
    f32 dist[18];
    s8 a, b;
    u16 kind;
    f32 len;
    Vec3 u, v;
    SglLink *l = D_0084E2A0.links;
    s32 n = 0;
    s32 i, j;
    s8 r;
    u8 f;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (skip[i] != 0 || l->room != room || l->variant != variant || !func_00829310(obj, l)) {
            continue;
        }
        if (back == 0) {
            r = func_00827D60(obj, room, place, l->place, &a, &b, &u.x, &v.x, &len, &kind, 1);
        } else {
            r = func_00827D60(obj, room, l->place, place, &a, &b, &u.x, &v.x, &len, &kind, 1);
        }
        if (r == -1) {
            continue;
        }
        found[n] = i;
        dist[n] = len;
        if (quick == 0) {
            na[n] = a;
            nb[n] = b;
            pa[n] = u;
            pb[n] = v;
        }
        n++;
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (dist[i] > dist[j]) {
                f = found[i];
                len = dist[i];
                found[i] = found[j];
                dist[i] = dist[j];
                found[j] = f;
                dist[j] = len;
                if (quick == 0) {
                    a = na[i];
                    b = nb[i];
                    u = pa[i];
                    v = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = u;
                    pb[j] = v;
                }
            }
        }
    }
    return n;
}
#endif

/* Sets out for the nearest way out of the room (1: none). */
#ifdef NON_MATCHING   /* first draft */
s32 func_00832FE0(DrawObjFull *obj) {
    u8 found[0x10];
    f32 to[3];
    SglLink *l;
    s8 place = func_00827180(obj->unk38, obj->unk1E2 F2_ARG(0));

    if (func_00832C20(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], place, found, NULL, NULL, NULL, NULL,
                      func_00829480(obj->kind), 0, 1) == 0) {
        return 1;
    }
    l = &D_0084E2A0.links[found[0]];
    func_00827130(to, l->room, l->place);
    if (func_00826850(obj, to, l->room) == -1) {
        return 1;
    }
    func_0082A690(obj, 2);
    return 0;
}
#endif

/* An enemy more than 50 below it, and no gun that reaches: gets away. */
void func_00833190(DrawObjFull *obj) {
    s32 w = obj->unkC7C;
    Thing *t = FOE(obj);

    if (w == 0 || !(WEAPON(obj) & 0x10) || D_003967D0[(u8)w].unk24 == 0 ||
        func_00832370(obj) == 0) {
        if (obj->unk38[1] > 50.0f + t->pos[1]) {
            GO(obj, 2, 0xC8);
        }
    }
}

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "relation.h"

/* SINGLE.BIN: more of the partners' moving steps (D_00839460 and, for the ways that need something
   done on the way, D_00839490; partner.c has the rest). */

extern DrawObjFull D_00476DD0[];
extern Zone *D_0084E0A0[];      /* the zones by the partner */
extern s32 D_0023C264;
extern s16 D_0083A1F0[];        /* by character: how near an enemy may come */

s16 func_00340140(const f32 *a, const f32 *b);
s32 func_006375B0(DrawObjFull *o, u8 a, u8 b);
s32 func_00637740(DrawObjFull *o, u8 item);
s32 func_00637810(DrawObjFull *o, u8 item);
s32 func_00637990(DrawObjFull *o, DrawObjFull *to, u8 item);
s32 func_00637AF0(DrawObjFull *o);
void func_00823090(DrawObjFull *obj, s32 say);
Zone *func_0082A030(DrawObjFull *obj, s32 n);
void func_0082A690(DrawObjFull *obj, u16 v);
s32 func_0082B870(DrawObjFull *obj, s32 sw);
void func_0082BB30(DrawObjFull *obj, s32 how);
s8 func_00835B00(DrawObjFull *obj);
u8 func_00836490(DrawObjFull *obj, u8 item);

#define OUR D_00476DD0[0]
/* How far off it looks: a and b within +-lim of each other. */
#define OFF(a, b, lim) ((((((a) - (b)) & 0xFFFF) + (lim)) & 0xFFFF))

/* Turns to our player (unless busy with 0x3B). */
void func_0082A730(DrawObjFull *obj) {
    DrawObjFull *me = &OUR;
    u16 to;

    if (obj->unk1E2 == OUR.unk1E2 && obj->unk54F != 0x3B) {
        switch (obj->unk1008[0]) {
        case 0:
            to = func_00340140(obj->unk38, me->unk38);
            if (OFF((u16)obj->unk92, to, 0x4000) > 0x8000) {
                obj->unk1008[0]++;
                obj->unk1038 = to;
            } else {
                func_0082A690(obj, 0);
            }
            break;
        case 1:
            if (OFF((u16)obj->unk92, obj->unk1038, 0x300) < 0x600) {
                func_0082A690(obj, 0);
            } else {
                func_0082BB30(obj, 2);
            }
            break;
        }
    }
}

/* A ladder: goes to it, then up or down until off it. */
void func_0082A8F0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_0082A8F0(DrawObjFull *obj) {
    Zone *z;
    s32 i;
    s32 r = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->unk54F == 0x1A) {
            obj->unk1008[0]++;
        } else {
            r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
            if (r == -1) {
                obj->unkFF2[1] = 1;
            } else if (obj->unk10A4 >= 30) {
                obj->unk1064 = 1;
            }
            break;
        }
    case 2:
        if (obj->unk54F != 0x1A) {
            obj->unk1008[0]++;
        } else {
            switch ((u8)obj->unk1054) {
            case 1:
            case 2:
                if ((u8)obj->unk1054 != (u8)obj->unk1056 || obj->unk105A == 1) {
                    for (i = 0; i < D_0023C264; i++) {
                        z = D_0084E0A0[i];
                        if (FIELD(z, u8, 0x30) == 6) {
                            switch (FIELD(z, s32, 0x4C)) {
                            case 0:
                            case 1:
                            case 2:
                                obj->unkFF2[1] = 1;
                                break;
                            }
                        }
                    }
                }
                break;
            case 8:
            case 9:
                break;
            }
            obj->unk1038 = 0;
            obj->unk1038 = (obj->unk38[1] < obj->unk101C[1]) ? 1 : 2;
            r = 1;
            break;
        }
    case 3:
        if (obj->unk105A == 1) {
            func_0082A690(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->unk1008[0]++;
        }
        break;
    case 4:
        func_0082A690(obj, 0);
        break;
    }
    func_0082BB30(obj, r);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082A8F0(DrawObjFull *obj) {
    Zone *temp_a3;
    s32 var_a4;
    s32 var_s0;
    u8 temp_v1;

    var_s0 = -1;
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->unk54F == 0x1A) {
            obj->unk1008[0] += 1;
        case 2:
            if (obj->unk54F != 0x1A) {
                obj->unk1008[0] += 1;
            case 3:
                if (obj->unk105A == 1) {
                    func_0082A690(obj, 0);
                } else {
                    obj->unk103A = 0;
                    obj->unk1008[0] += 1;
                }
            } else {
                temp_v1 = (u8)FIELD(obj, s8, 0x1070);
                switch (temp_v1) {
                case 8:
                case 9:
                    break;
                case 1:
                case 2:
                    if ((temp_v1 != FIELD(obj, u8, 0x1072)) || (obj->unk105A == 1)) {
                        var_a4 = 0;
                        while (var_a4 < D_0023C264) {
                            temp_a3 = D_0084E0A0[var_a4];
                            if (temp_a3->kind == 6) {
                                if (temp_a3->unk4C == 2 || temp_a3->unk4C == 1 || temp_a3->unk4C == 0) {
                                    obj->unkFF2[1] = 1;
                                }
                            }
                            var_a4 += 1;
                        }
                    }
                    break;
                }
                obj->unk1038 = 0;
                obj->unk1038 = (obj->unk38[1] < obj->unk101C[1]) ? 1 : 2;
                var_s0 = 1;
            }
        } else {
            var_s0 = func_0082B870(obj, ((s32)obj->unk1054 >> 8) & 0xFF);
            if (var_s0 == -1) {
                obj->unkFF2[1] = 1;
            } else if ((u32)FIELD(obj, u32, 0x10CC) >= 0x1E) {
                obj->unk1064 = 1;
            }
        }
        break;
    case 4:
        func_0082A690(obj, 0);
        break;
    }
    func_0082BB30(obj, var_s0);
}
#endif
#endif

/* To the zone of the way, and acts there. */
void func_0082AD60(DrawObjFull *obj);
#ifdef NON_MATCHING   /* the original leaves nops in delay slots */
void func_0082AD60(DrawObjFull *obj) {
    Zone *z = func_0082A030(obj, (obj->unk1054 >> 8) & 0xFF);
    s32 r;

    if (z == NULL) {
        func_0082A690(obj, 0);
        return;
    }
    if (FIELD(z, u8, 0x31) != 0) {
        r = func_0082B870(obj, -1);
    } else {
        r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
    }
    func_0082BB30(obj, r);
}
#endif

/* Past a narrow place (its action a): along it sideways, to the side the way's point is. */
#define NARROW(name, a) \
void name(DrawObjFull *obj) { \
    s32 r = -1; \
\
    switch (obj->unk1008[0]) { \
    case 0: \
        obj->unk1008[0]++; \
        obj->unk103A = 1; \
    case 1: \
        if (obj->unk54F == a) { \
            obj->unk1008[0]++; \
        } else { \
            r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF); \
            if (r == -1) { \
                obj->unkFF2[1] = 1; \
            } \
            break; \
        } \
    case 2: \
        if (obj->unk54F == a) { \
            if ((((u16)obj->unk92 - (u16)func_00340140(obj->unk38, obj->unk101C)) & 0xFFFF) > 0x8000) { \
                obj->unk1038 = 0; \
            } else { \
                obj->unk1038 = 1; \
            } \
            obj->unkFF2[0] = 0; \
            r = 3; \
        } else if (obj->unk105A == 1) { \
            func_0082A690(obj, 0); \
        } else { \
            obj->unk103A = 0; \
            obj->unk1038 = func_00340140(obj->unk38, obj->unk101C); \
            r = 0; \
        } \
        break; \
    } \
    func_0082BB30(obj, r); \
}

NARROW(func_0082AE00, 0x27)

/* To the way's switch, and acts; done once there is no more way. */
void func_0082AF50(DrawObjFull *obj) {
    s32 r = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
    case 1:
        r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
        if (obj->unk105A == 1) {
            func_0082A690(obj, 0);
        }
        break;
    }
    func_0082BB30(obj, r);
}

void func_0082AFF0(DrawObjFull *obj) {
    s32 r = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
    case 1:
        r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    func_0082BB30(obj, r);
}

NARROW(func_0082B070, 0x31)

/* Reloads or puts together two things it has (unk1090, unk1094); lets go when an enemy comes. */
void func_0082B300(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (func_006375B0(obj, obj->unk1090, obj->unk1094) != 0) {
            func_0082A690(obj, 0);
        } else if (obj->unk54F == 0x1C) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 0x1C) {
            func_0082A690(obj, 0);
        }
        if (func_00835B00(obj)) {
            obj->ctrl.pressed |= 0x10;
            obj->ctrl.prev[0] &= ~0x10;
            func_0082A690(obj, 0);
        }
        break;
    }
}

/* Helps our player: up when down (0), off what holds them (1), or 2; while they need it and are near. */
void func_0082B3D0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* the order of two instructions */
#ifndef VERSION_F2
void func_0082B3D0(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][OUR.kind].dist;
    f32 near;
    s32 no = 0;
    s32 r;
    DrawObjFull *me = &OUR;

    switch (obj->unk1008[3]) {
    case 0:
    default:
        if (!(me->unkBA0 & 8)) {
            no = 1;
        }
        near = 80.0f;
        break;
    case 1:
        if (me->unk54F != 0x30 || !(me->unkBA4 & 0x01000000)) {
            no = 1;
        }
        near = 80.0f;
        break;
    case 2:
        if (me->unk54F != 0x25) {
            no = 1;
        }
        near = 100.0f;
        break;
    }
    if (obj->unk1E2 != me->unk1E2) {
        no = 1;
    }
    if (!(dist <= near)) {
        no = 1;
    }
    if (no) {
        func_0082A690(obj, 0);
        return;
    }
    obj->unk1038 = func_00340140(obj->unk38, me->unk38);
    r = func_0082B870(obj, -2);
    if (OFF((u16)D_00386110[obj->kind][me->kind].angle, obj->unk1038, 0x4000) < 0x8000) {
        switch (obj->unk1008[3]) {
        case 0:
            func_00637AF0(obj);
            break;
        default:
        case 1:
        case 2:
            obj->unkFF2[1] = 1;
            break;
        }
    }
    func_0082BB30(obj, r);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00386114[];
ret_u16 func_001ADEF0(s32 n);

void func_0082B3D0(DrawObjFull *obj) {
    f32 var_f0;
    s32 temp_s1;
    s32 temp_v0;
    s32 var_v0;
    s32 var_v1;

    var_v0 = 0;
    switch (obj->unk1008[3]) {
    default:
        if (!(D_00476DD0->unkBA0 & 8)) {
            var_v0 = 1;
        }
        var_f0 = 80.0f;
        break;
    case 1:
        if ((D_00476DD0->unk54F != 0x30) || !(D_00476DD0->unkBA4 & 0x01000000)) {
            var_v0 = 1;
        }
        var_f0 = 80.0f;
        break;
    case 2:
        if (D_00476DD0->unk54F != 0x25) {
            var_v0 = 1;
        }
        var_f0 = 100.0f;
        break;
    case 3:
        if (D_00476DD0->unkB9B != 2) {
            var_v0 = 1;
        }
        var_f0 = 80.0f;
        break;
    }
    if (obj->unk1E2 != D_00476DD0->unk1E2) {
        var_v0 = 1;
    }
    if (!(D_00386110[obj->kind][D_00476DD0->kind].dist <= var_f0)) {
        var_v0 = 1;
    }
    if (var_v0 != 0) {
        func_0082A690(obj, 0);
        return;
    }
    obj->unk1038 = func_00340140(obj->unk38, D_00476DD0->unk38);
    temp_s1 = func_0082B870(obj, -2);
    if (obj->unk1008[0] != 0) {
        if (FIELD(obj, u16, 0x10D6) == 0) {
            func_0082A690(obj, 0);
        }
    } else if (((((FIELD(((D_00476DD0->kind * 8) + (D_00386114 + (obj->kind << 6))), u16, 0) - obj->unk1038) & 0xFFFF) + 0x4000) & 0xFFFF) < 0x8000) {
        switch (obj->unk1008[3]) {
        case 0:
        case 3:
            if (obj->unk54F == 0x16) {
                obj->unk1008[0] += 1;
                if (D_00306590.unkC != 0) {
                    temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 600) + 0x258;
                    var_v1 = temp_v0 >> 1;
                    if (temp_v0 < 0) {
                        var_v1 = (s32)(temp_v0 + 1) >> 1;
                    }
                } else {
                    var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 600) + 0x258;
                }
                FIELD(obj, u16, 0x10D6) = (u16)var_v1;
            } else {
                func_00637AF0(obj);
            }
            break;
        default:
        case 1:
        case 2:
            obj->unk1008[0] += 1;
            obj->unkFF2[1] = 1;
            break;
        }
    }
    func_0082BB30(obj, temp_s1);
}
#endif
#endif

/* Takes what our player holds out (unk1090): turns to them, asks, and waits. */
void func_0082B5C0(DrawObjFull *obj) {
    DrawObjFull *me = &OUR;
    ItemSlot *e;
    s32 r = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1038 = func_00340140(obj->unk38, me->unk38);
        r = func_0082B870(obj, -2);
        if (OFF((u16)obj->unk92, obj->unk1038, 0x4000) < 0x8000) {
            r = -1;
            if (func_00637810(obj, obj->unk1090) == 0) {
                obj->unk1008[0]++;
            }
        }
        break;
    case 1:
        e = &D_003967D0[obj->unk1090];
        if ((u16)e->owner != me->kind + 1) {
            obj->unk1008[0]++;
            if ((u16)e->unk6 < 10000) {
                func_00823090(obj, 0xB);
            }
        }
        break;
    case 2:
        if (obj->unk54F != 9) {
            func_0082A690(obj, 0);
        }
        break;
    }
    obj->unkFF2[0] = 0;
    func_0082BB30(obj, r);
}

/* Holds something out to our player. */
#ifndef VERSION_F2
void func_0082B710(DrawObjFull *obj) {
    DrawObjFull *me = &OUR;

    obj->unkFF2[0] = 0;
    switch (obj->unk1008[0]) {
    case 0:
        func_00637740(obj, obj->unk108C[0]);
        if (obj->unk54F == 0x15) {
            obj->unk1008[0]++;
        }
        obj->unk1038 = func_00340140(obj->unk38, me->unk38);
        break;
    case 1:
        break;
    case 2:
        obj->unkFF2[0] = 1;
        if (obj->unk54F != 0x15) {
            func_0082A690(obj, 0);
        }
        break;
    }
    func_0082BB30(obj, -1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082B710(DrawObjFull *obj) {
    obj->unkFF2[0] = 0;
    switch (obj->unk1008[0]) {
    case 1:
        break;
    case 0:
        func_00637740(obj, obj->unk1090_);
        if (obj->unk54F == 0x15) {
            obj->unk1008[0] += 1;
        }
        obj->unk1038 = func_00340140(obj->unk38, D_00476DD0->unk38);
        break;
    case 2:
        obj->unkFF2[0] = 1;
        if (obj->unk54F != 0x15) {
            func_0082A690(obj, 0);
        }
        break;
    }
    func_0082BB30(obj, -1);
}
#endif

/* Gives our player something. */
void func_0082B7D0(DrawObjFull *obj) {
    DrawObjFull *me = &OUR;

    obj->unkFF2[0] = 0;
    switch (obj->unk1008[0]) {
    case 0:
        func_00637990(obj, me, obj->unk1090);
        if (obj->unk54F == 0x12) {
            obj->unk1008[0]++;
            func_00823090(obj, 0xC);
        }
        obj->unk1038 = func_00340140(obj->unk38, me->unk38);
        break;
    case 1:
        break;
    }
    func_0082BB30(obj, -1);
}

/* Whether it should stop fiddling with its weapon: nothing in hand, not one it uses, or its enemy is
   too near. */
#ifndef VERSION_F2
s8 func_00835B00(DrawObjFull *obj) {
    if (obj->unkC7C == 0) {
        return 1;
    }
    if (func_00836490(obj, obj->unkC7C) == 0) {
        return 1;
    }
    if ((u8)obj->unk106E == 0xFF) {
        return 0;
    }
    return !(D_00385490[obj->kind][(u8)obj->unk106E].dist > D_0083A1F0[obj->unkB98]);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00835B00(DrawObjFull *obj) {
    if (obj->unkBA4 & 0x02000000) {
        return 1;
    }
    if (obj->unkC7C == 0) {
        return 1;
    }
    if (!(func_00836490(obj, obj->unkC7C) & 0xFF)) {
        return 1;
    }
    if ((u8)obj->unk106E == 0xFF) {
        return 0;
    }
    return (s8)((s8)((((D_00385490[obj->kind][(u8)obj->unk106E].dist <= (f32)D_0083A1F0[obj->unkB98]) ? 0 : 1) ^ 1)));
}
#endif

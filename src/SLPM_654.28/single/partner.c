#include "common.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "object.h"
#include "options.h"
#include "game.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "sgl.h"
#include "item.h"

/* File 2 says how many slots there is room for. */
#ifdef VERSION_F2
#define SLOTS8 , 8
#define F2_SLOTS , s32 room
#else
#define SLOTS8
#define F2_SLOTS
#endif
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
s32 func_00826EB0(DrawObjFull *obj);
s32 func_00828FC0(DrawObjFull *obj, s32 from, s32 to, s32 id);
#endif

typedef struct {
    f32 v[3];
} F3;

extern s32 D_0023C264;
extern Zone *D_0084E0A0[];      /* the zones by the partner (func_00829B70) */
f32 func_001916E0(const f32 *a, const f32 *b);
s8 func_00827180(f32 *pos, s32 id F2_ARG(s32 third));
s8 func_00827190(f32 *pos, s32 id);
s8 func_00827D60(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode);

/* SINGLE.BIN: the computer-controlled partners' AI state. */

typedef struct {
    u8 unk0[8];         /* 0x00: copied to the partner's unk10B0 */
    u8 unk8[0x38 - 8];
} PartnerMode;          /* 0x38 */

extern PartnerMode D_00838860[0x14];
extern u8 D_008534C0[];

void func_0064F690(u8 type, s16 id);
void func_0064FB70(s32 type, s32 id, u8 *b, s32 player);
void func_00107B50(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);
void func_00825DB0(DrawObjFull *obj, s8 v);
void func_00823340(DrawObjFull *obj, u16 v);
void func_0082A690(DrawObjFull *obj, u16 v);
void func_008223C0(DrawObjFull *obj, s32 mode);

extern DrawObjFull D_00476DD0[8];   /* the players */
extern u8 D_00838CD0[][2][9];       /* per character, partner or not: by unk1078 (0-3), unk107A
                                       (4-7), and 8 for 0xBA0 & 3 */
s32 func_005C6170(s32 player);
s32 func_005C6240(s32 player);

/* Every player's per-frame AI inputs: what changed since last frame and whether it is in
   danger (unk1077). */
void func_00822290(void) {
    s32 i;
    DrawObjFull *p;
    u8 *t;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->unk1077 = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = func_005C6170(i);
        p->unk107A = func_005C6240(i);
        t = &D_00838CD0[0][0][p->isNpc * 9 + p->unkB98 * 18];
        if (t[p->unk1078]) {
            p->unk1077 = 1;
        }
        if (t[4 + p->unk107A]) {
            p->unk1077 = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && t[8]) {
            p->unk1077 = 1;
        }
    }
}

/* A stick as Ctrl keeps it. */
typedef struct {
    s16 mag;
    s16 angle;
    s16 x;
    s16 y;
} CtrlStick;

void func_00822520(DrawObjFull *obj);
void func_00823390(DrawObjFull *obj);
void func_0082C150(DrawObjFull *obj);
extern s32 (*D_00839240[])(DrawObjFull *obj);  /* the thinking steps (by unkFF4): 1 to go on */
extern void (*D_008394D0[])(DrawObjFull *obj); /* the moving steps while unk105B (by unkFF8) */
extern void (*D_00839460[])(DrawObjFull *obj); /* the moving steps (by unkFF8) */
extern u8 D_0048C01D[];

s32 func_00827100(s32 id);
s8 func_00835C50(DrawObjFull *obj, DrawObjFull *player, u8 *item, u16 id);
s32 func_00833130(DrawObjFull *obj);

/* The partner picks what to think about (func_00823340's step) when it may: the urgent cases
   first, then its strongest wish (unk10C8). */
#ifndef VERSION_F2
void func_00823390(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    DrawObjFull *other;
    s32 i;
    u8 best;
    u8 sel;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    if (obj->unk1074 == 0) {
        return;
    }
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    if (obj->unkBA4 & 0x4010000) {
        return;
    }
    if (func_00827100(obj->unk1E2) == 0) {
        return;
    }
    obj->unk1083 = 0;
    if (obj->unkBA0 & 8) {
        func_00823340(obj, 13);
        return;
    }
    if (obj->unk54F == 0x3B) {
        func_00823340(obj, 14);
        return;
    }
    if (me->unk1E2 == obj->unk1E2 && obj->unk1081 == 0 && other->unkFF4 != 10) {
        if (me->unkBA0 & 8) {
            func_00823340(obj, 10);
            obj->unkFFC[3] = 0;
            return;
        }
        if (me->unk54F == 0x30 && (me->unkBA4 & 0x1000000)) {
            func_00823340(obj, 10);
            obj->unkFFC[3] = 1;
            return;
        }
        if (me->unk54F == 0x25) {
            func_00823340(obj, 10);
            obj->unkFFC[3] = 2;
            return;
        }
    }
    if (obj->unk1080 == 1) {
        obj->unk1090 = me->unkC7F;
        func_00823340(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->unk1E2 == me->unk1E2) {
        obj->unk108A = 0;
        func_00823340(obj, 12);
        return;
    }
    if (obj->unkB98 == 7 && me->unk1E2 == obj->unk1E2 &&
        func_00835C50(obj, me, (u8 *)&obj->unk1090, me->unk1E2) != 0) {
        func_00823340(obj, 15);
        return;
    }
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->unk10C8[i]) {
            best = obj->unk10C8[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        func_00823340(obj, 3);
        break;
    case 1:
        func_00823340(obj, 4);
        break;
    case 2:
        func_00823340(obj, 2);
        break;
    case 3:
        if (func_00833130(obj) == 0) {
            func_00823340(obj, 5);
        } else {
            func_00823340(obj, 2);
        }
        break;
    case 4:
        func_00823340(obj, 1);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_00477EB0[];
extern u8 D_00478F90[];
extern u8 F2_D_007F1EB0[];
extern s8 F2_D_007F1EB6[];
u8 F2_func_007E6EF0(DrawObjFull *arg0);
u8 F2_func_007EE0E0(DrawObjFull *arg0, u8 *arg1);
u16 func_001ADEF0(s32 n);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
s32 func_00823780(DrawObjFull *obj);

void func_00823390(DrawObjFull *obj) {
    DrawObjFull *var_a0;
    Zone *temp_a1;
    s32 temp_s0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a4;
    s32 var_s1;
    s32 var_v1;
    u8 *var_s0;
    u8 temp_v1;

    u8 var_a3;

    var_s1 = 0;
    if (obj->kind == 1) {
        var_s0 = D_00478F90;
    } else {
        var_s0 = D_00477EB0;
    }
    if (obj->unk1074 != 0) {
        if ((obj->unk54F != 0x3B) && (obj->unk54F != 0x2F) && (obj->unk54F != 0x2E) && (obj->unk54F != 0x2D) && (obj->unk54F != 0x24) && (obj->unk54F != 0x23) && (obj->unk54F != 0x22) && (obj->unk54F != 0x21) && (obj->unk54F != 0x31) && (obj->unk54F != 0x27) && (obj->unk54F != 0x1A) && (obj->unk54F != 5) && (obj->unk54F != 3) && (obj->unk54F != 2) && (obj->unk54F != 1) && (obj->unk54F != 0)) {
            return;
        }
        if (!(obj->unkBA4 & 0x04010000) && (func_00827100((s32)obj->unk1E2) != 0)) {
            if ((obj->unkB98 == 5) && (obj->unk54F != 0x33)) {
                var_a4 = 0;
loop_32:
                if (var_a4 >= D_0023C264) {
                    goto block_33;
                }
                temp_a1 = D_0084E0A0[var_a4];
                if ((temp_a1 != NULL) && (temp_a1->kind == 0xD)) {
                    temp_v1 = F2_func_007EE0E0(obj, (u8 *)temp_a1) & 0xFF;
                    if (temp_v1 != 0) {
                        obj->unkC82 = temp_v1;
                        obj->unkC7F = temp_v1;
                        func_00631760(obj, 1, 2);
                        func_00823340(obj, 0);
                        return;
                    }
                    goto block_33;
                }
                var_a4 += 1;
                goto loop_32;
            }
block_33:
            FIELD(obj, s8, 0x10A3) = 0;
            if (!(FIELD(obj, u16, 0x10BA) & 0x200) && (obj->unkBA0 & 8)) {
                func_00823340(obj, 0xD);
                return;
            }
            if (obj->unk54F == 0x3B) {
                func_00823340(obj, 0xE);
                return;
            }
            if ((D_00476DD0->unk1E2 == obj->unk1E2) && (FIELD(obj, u8, 0x10A1) == 0) && (FIELD(var_s0, u16, 0x1010) != 0xA)) {
                if (D_00476DD0->unkBA0 & 8) {
                    var_s1 = 1;
                }
                var_v1 = D_00476DD0->unkBA0 & 0x1F0;
                if (D_00476DD0->unkB9B == 2) {
                    var_s1 = 4;
                    var_v1 = D_00476DD0->unkBA0 & 0x1F0;
                }
                if (var_v1 != 0) {
                    var_s1 = 0;
                }
                if (var_s1 != 0) {
                    if ((D_00476DD0->unk1075 == 5) && (obj->unk1084 != 0)) {
                        func_00823340(obj, 0xA);
                        obj->unkFFC[3] = (var_s1 & 0xFF) - 1;
                        return;
                    }
                    if (FIELD(obj, u16, 0x10D4) == 0) {
                        temp_s0 = var_s1 & 0xFF;
                        if ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < (f32)FIELD((((((temp_s0 != 1) ? 0 : 1) & 0xFF & 0xFF) * 3) + &F2_D_007F1EB0[obj->unk1077_]), s8, 0)) {
                            func_00823340(obj, 0xA);
                            obj->unkFFC[3] = temp_s0 - 1;
                            return;
                        }
                        goto block_57;
                    }
                    goto block_57;
                }
block_57:
                if (D_00476DD0->unk54F == 0x30) {
                    if (D_00476DD0->unkBA4 & 0x01000000) {
                        func_00823340(obj, 0xA);
                        obj->unkFFC[3] = 1;
                        return;
                    }
                    if (D_00476DD0->unk54F == 0x25) {
                        func_00823340(obj, 0xA);
                        obj->unkFFC[3] = 2;
                        return;
                    }
                    goto block_63;
                }
                if (D_00476DD0->unk54F == 0x25) {
                    func_00823340(obj, 0xA);
                    obj->unkFFC[3] = 2;
                    return;
                }
                goto block_63;
            }
block_63:
            if (FIELD(obj, u8, 0x10A0) == 1) {
                obj->unk1090 = D_00476DD0->unkC7F;
                func_00823340(obj, 0xB);
                return;
            }
            if ((FIELD(obj, u16, 0x10AA) != 0) && (obj->unk1E2 == D_00476DD0->unk1E2)) {
                FIELD(obj, u16, 0x10AA) = 0;
                if (!(FIELD(obj, u16, 0x10BA) & 0x40)) {
                    func_00823340(obj, 0xC);
                    return;
                }
            }
            if ((obj->unk109A == 0) || (obj->unk1E2 != D_00476DD0->unk1E2) || (obj->unk109A = 0, obj->unk1096 = 0x20, (func_00823780(obj) == 0))) {
                if ((FIELD(obj, u16, 0x10B2) == 0) && (obj->unk1E2 == D_00476DD0->unk1E2) && ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < (f32)F2_D_007F1EB6[obj->unk1077_])) {
                    FIELD(obj, u16, 0x10AA) = 0;
                    obj->unk108C = F2_func_007E6EF0(obj);
                    func_00823340(obj, 0xC);
                    return;
                }
                var_a2 = 0xFF;
                if (obj->unkB98 == 7) {
                    if ((D_00476DD0->unk1E2 == obj->unk1E2) && (((s8)(func_00835C50(obj, D_00476DD0, &obj->unk1090, 0))) != 0)) {
                        func_00823340(obj, 0xF);
                        return;
                    }
                    var_a2 = 0xFF;
                    goto block_81;
                }
block_81:
                var_a3 = 0;
                var_a1 = 0;
                var_a0 = obj;
                do {
                    if ((var_a3 & 0xFF) < (s32)var_a0->unk10C8[4]) {
                        var_a3 = var_a0->unk10C8[4];
                        var_a2 = var_a1 & 0xFF;
                    }
                    var_a1 += 1;
                    var_a0 = (DrawObjFull *)((u8 *)obj + var_a1);
                } while (var_a1 < 8);
                switch ((var_a2 & 0xFF)) {
                case 0:
                    func_00823340(obj, 3);
                    return;
                case 1:
                    func_00823340(obj, 4);
                    return;
                case 2:
                    func_00823340(obj, 2);
                    return;
                case 3:
                    if (func_00833130(obj) == 0) {
                        func_00823340(obj, 5);
                        return;
                    }
                    func_00823340(obj, 2);
                    return;
                case 4:
                    func_00823340(obj, 1);
                    break;
                }
            }
        }
    }
}
#endif

s8 func_008264F0(DrawObjFull *obj, s32 not, s32 room, s32 check);
void func_008294A0(s32 n);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
void func_00827130(f32 *out, s32 id, s32 place);
s32 func_00826BD0(DrawObjFull *obj);
SglLink *func_00829350(s32 room, s32 variant, s32 place);
u16 func_001ADEF0(s32 n);

/* A random wait: 1-hi (at least lo) half-seconds, in frames. */
s32 func_00825CA0(s32 lo, s32 hi) {
    s32 n = func_001ADEF0(1) & 0xFFFF;

    if (n != 0) {
        n %= hi;
    }
    n++;
    if (n < lo) {
        n = lo;
    }
    return n * 30;
}
s32 func_00823B90(DrawObjFull *obj);
void func_0082C330(DrawObjFull *obj);
extern u16 D_003065AC[];        /* the room we're in */
s32 func_00562BF0(Zone *z, DrawObjFull *obj);
s32 func_00562C80(u8 who, u8 item);
u8 *func_00583E30(u8 item);
u8 func_008360C0(DrawObjFull *obj, u16 id);
ret_s16 func_00583880(u8 a, u8 b);
s32 func_005C1C50(DrawObjFull *obj);
s32 func_005C1CD0(DrawObjFull *obj, s32 item);
s32 func_00583EA0(u8 item, s32 flag);

/* pickup.c: whether the partner can take an item, and what goes for it. */
ret_s8 func_00833530(DrawObjFull *obj, u8 item, u8 *at);
ret_s8 func_00833740(DrawObjFull *obj, u8 item, u8 *at);

/* An item the partner can take among the zones (kind 0x80 item spots) in our room: found gets
   its zone, the result func_00833530's (2: and then func_00833740's). */
s8 func_00833250(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at);
#ifdef NON_MATCHING   /* first draft: registers, the loop's layout */
#ifndef VERSION_F2
s8 func_00833250(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at) {
    s8 r = 0;
    s32 i;
    Zone *z;
    u8 k;
    ItemSlot *it;

    if (D_003065AC[0] != obj->unk1E2) {
        return 0;
    }
    *at = 0;
    for (i = 0; i < n; i++) {
        z = zones[i];
        if (z == NULL || z->kind != 0x80) {
            continue;
        }
        k = *(u8 *)&z->u;
        it = &D_003967D0[k];
        if (k == 0 || *(s8 *)it == 0 || it->owner != 0) {
            continue;
        }
        if (!func_00562BF0(z, obj)) {
            continue;
        }
        if (it->owner == 0 && func_00583E30(k)[0x16] != 0) {
            continue;
        }
        if (!func_00562C80(obj->kind, k)) {
            continue;
        }
        r = func_00833530(obj, k, at);
        if (r == 0) {
            continue;
        }
        *found = z;
        if (r != 2) {
            return r;
        }
        r = func_00833740(obj, k, at);
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_007E4B20(u8 *arg1, s32 a1);

s8 func_00833250(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at) {
    Zone **spAC;
    ItemSlot *temp_s6;
    Zone *temp_s0;
    s32 var_s1;
    s64 var_s3;
    s64 var_v0;

    u8 temp_s2;

    spAC = found;
    var_s3 = 0;
    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    if (FIELD(obj, u16, 0x10BA) & 1) {
        return 0;
    }
    if (D_00306590.unk1C != obj->unk1E2) {
        return 0;
    }
    *at = 0;
    var_s1 = 0;
loop_19:
    if (var_s1 >= n) {
        goto block_20;
    }
    temp_s0 = zones[var_s1];
    if ((temp_s0 != NULL) && (temp_s0->kind == 0x80) && (temp_s2 = FIELD(temp_s0, u8, 0x40), temp_s6 = &D_003967D0[temp_s2], (temp_s2 != 0)) && (temp_s6->active != 0) && ((u16)temp_s6->owner == 0) && (func_00562BF0(temp_s0, obj) != 0) && (((s8)(F2_func_007E4B20((u8 *) obj, (s32)temp_s6))) != 0) && (func_00562C80((u16)obj->kind, temp_s2) != 0) && (var_s3 = (s8)(func_00833530(obj, temp_s2, at)), (var_s3 != 0))) {
        *spAC = temp_s0;
        var_v0 = var_s3;
        if (var_s3 == 2) {
            var_s3 = (s8)(func_00833740(obj, (s32)temp_s2, at));
block_20:
            var_v0 = var_s3;
        }
    } else {
        var_s1 += 1;
        goto loop_19;
    }
    return (s8)var_v0;
}
#endif
#endif
typedef struct {
    u16 v[5];
} ItemIds5;
extern ItemIds5 D_0083A228;     /* items that refill ... */
extern ItemIds5 D_0083A238;     /* ... these */
ret_u8 func_005C14C0(DrawObjFull *obj, u16 a);

/* The item slot (in the character's four, 0xC84) holding item id; character 6 asks
   func_005C14C0. 0: none. */
u8 func_008360C0(DrawObjFull *obj, u16 id) {
    s32 i;
    u8 k;
    u8 r = 0;

    if (obj->unkB98 == 6) {
        r = func_005C14C0(obj, id);
    } else {
        for (i = 0; i < 4; i++) {
            k = obj->unkC84[i];
            if (k != 0 && id == D_003967D0[k].unk6) {
                r = k;
                break;
            }
        }
    }
    return r;
}
s8 func_005823A0(u8 a, u8 b);
s32 func_005C1430(DrawObjFull *obj, u8 slot);

/* Combines item slots a and b (func_005823A0): 2 used a up, 3 used b up (then dropped from
   the partner, func_005C1430). */
s32 func_00834E60(DrawObjFull *obj, u8 a, u8 b) {
    s32 r;

    if (a == b) {
        return 0;
    }
    r = (s8)func_005823A0(a, b);
    if (r == 2) {
        func_005C1430(obj, a);
    } else if (r == 3) {
        func_005C1430(obj, b);
    }
    return r;
}
/* The partner's item slots in use into slots (character 6's four extra ones, 0xC89, too); how many. */
s32 func_00836BD0(DrawObjFull *obj, u8 *slots F2_SLOTS);
#ifndef VERSION_F2      /* (File 2's is in f2s7D2040.c) */
s32 func_00836BD0(DrawObjFull *obj, u8 *slots) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (obj->unkC84[i] != 0) {
            slots[n++] = obj->unkC84[i];
        }
    }
    if (obj->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->unkC88[i + 1] != 0) {
                slots[n++] = obj->unkC88[i + 1];
            }
        }
    }
    return n;
}
#endif
s16 func_00584910(u8 slot);
ret_s16 func_00583880(u8 a, u8 b);

/* The partner tidies its items: refills each of D_0083A238's from D_0083A228's, then merges
   pairs of part-full stacks that combine (func_00583880 3). */
#ifndef VERSION_F2
void func_00834800(DrawObjFull *obj) {
    ItemIds5 from = D_0083A228;
    ItemIds5 to = D_0083A238;
    u8 slots[8];
    s32 i;
    s32 j;
    s32 n;
    u8 a;
    u8 b;
    s8 r;

    for (i = 0; i < 5; i++) {
        a = func_008360C0(obj, from.v[i]);
        if (a != 0) {
            b = func_008360C0(obj, to.v[i]);
            if (b != 0) {
                func_00834E60(obj, a, b);
            }
        }
    }
    n = func_00836BD0(obj, slots SLOTS8);
    for (i = 0; i < n; i++) {
        if (slots[i] == 0) {
            continue;
        }
        if (!(D_003967D0[slots[i]].unk24 < (s16)func_00584910(slots[i]))) {
            continue;
        }
        for (j = i + 1; j < n; j++) {
            if (slots[j] == 0) {
                continue;
            }
            if (!(D_003967D0[slots[j]].unk24 < (s16)func_00584910(slots[j]))) {
                continue;
            }
            if ((s16)func_00583880(slots[i], slots[j]) != 3) {
                continue;
            }
            r = func_00834E60(obj, slots[i], slots[j]);
            switch (r) {
            case 2:
                slots[i] = 0;
                break;
            case 3:
                slots[j] = 0;
                break;
            }
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */

void func_00834800(DrawObjFull *obj) {
    u8 frame[0xC0];
    s16 temp_s1;
    s16 temp_s7;
    s32 temp_s3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s4;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a2;
    u8 temp_s2;
    u8 *temp_v1;

    u8 *temp_v1_2;

    var_s0 = 0;
    FIELD((frame + 0xB0), s64, 0) = (s64)FIELD((u8 *)&D_0083A228, s64, 0);
    FIELD((frame + 0xB0), s16, 8) = (s16)FIELD((u8 *)&D_0083A228, s16, 8);
    FIELD((frame + 0xA0), s64, 0) = (s64)FIELD((u8 *)&D_0083A238, s64, 0);
    FIELD((frame + 0xA0), s16, 8) = (s16)FIELD((u8 *)&D_0083A238, s16, 8);
    var_s1 = 0 * 2;
    do {
        temp_s2 = func_008360C0(obj, FIELD((var_s1 + (s32)frame), u16, 0xB0)) & 0xFF;
        if (temp_s2 != 0) {
            temp_a2 = func_008360C0(obj, FIELD((var_s1 + (s32)frame), u16, 0xA0)) & 0xFF;
            if (temp_a2 != 0) {
                func_00834E60(obj, temp_s2, temp_a2);
            }
        }
        var_s0 += 1;
        var_s1 = var_s0 * 2;
    } while (var_s0 < 5);
    temp_s3 = func_00836BD0(obj, (frame + 0x98), 8);
    var_s0_2 = 0;
loop_20:
    temp_v1 = (u8 *)(var_s0_2 + (s32)frame);
    if (var_s0_2 < temp_s3) {
        temp_a0 = FIELD(temp_v1, u8, 0x98);
        if (temp_a0 != 0) {
            temp_s1 = D_003967D0[temp_a0].unk24;
            var_s4 = var_s0_2 + 1;
            if (temp_s1 < ((s16)(func_00584910(temp_a0)))) {
loop_18:
                temp_v1_2 = (u8 *)(var_s4 + (s32)frame);
                if (var_s4 < temp_s3) {
                    temp_a0_2 = FIELD(temp_v1_2, u8, 0x98);
                    if ((temp_a0_2 != 0) && (temp_s7 = D_003967D0[temp_a0_2].unk24, ((temp_s7 < ((s16)(func_00584910(temp_a0_2)))) != 0)) && (((s16)(func_00583880(FIELD(temp_v1, u8, 0x98), temp_a0_2))) == 3)) {
                        switch (((s8)(func_00834E60(obj, FIELD(temp_v1, u8, 0x98), FIELD(temp_v1_2, u8, 0x98))))) {
                        case 2:
                            FIELD(temp_v1, u8, 0x98) = 0;
                            break;
                        case 3:
                            FIELD(temp_v1_2, u8, 0x98) = 0;
                            break;
                        }
                    } else {
                        var_s4 += 1;
                        goto loop_18;
                    }
                }
            }
        }
        var_s0_2 += 1;
        goto loop_20;
    }
}
#endif
typedef struct {
    s16 v[6];
} ItemIds6;
extern ItemIds6 D_0083A248;     /* (character 3) what goes with her item 0x195 */
void func_005C15E0(DrawObjFull *obj);

/* The partner combines items its character knows how to: character 3's 0x195 (with
   D_0083A248's, some only hurt or ...), character 4's 0x19A and pairs func_00583880 rates,
   character 7's 0x12C with 0x12E (in her extra slots). */
void func_00834A20(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft: registers and loop layout */
void func_00834A20(DrawObjFull *obj) {
    u8 a = 0;
    u8 b = 0;
    ItemIds6 ids;
    s32 i;
    s32 j;
    u8 x;
    u8 y;
    s32 ok;
    u16 *id;

    if (obj->unkB98 == 3) {
        ids = D_0083A248;
        if (D_003967D0[obj->unkC88[0]].unk6 != 0x195) {
            return;
        }
        for (i = 0; i < 6; i++) {
            if (i == 1 && (obj->unkBA0 & 1)) {
                continue;
            }
            if (i >= 3 && obj->unk544 < obj->unk546 / 2) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                x = obj->unkC84[j];
                if (x != 0 && D_003967D0[x].unk6 == ids.v[i]) {
                    b = x;
                    a = obj->unkC88[0];
                    func_00834E60(obj, a, x);
                }
            }
        }
    } else if (obj->unkB98 == 4) {
        a = func_005C14C0(obj, 0x19A);
        if (a != 0 && D_003967D0[a].unk24 > 0) {
            for (j = 0; j < 4; j++) {
                x = obj->unkC84[j];
                if (x != 0) {
                    b = x;
                    switch (D_003967D0[x].unk6) {
                    case 0x1C5:
                    case 0x1C8:
                    case 0x1C6:
                        func_00834E60(obj, a, x);
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            x = obj->unkC84[i];
            if (x == 0 || x == obj->unkC7C) {
                continue;
            }
            a = x;
            id = &D_003967D0[x].unk6;
            for (j = 0; j < 4; j++) {
                y = obj->unkC84[j];
                if (y == 0 || y == x) {
                    continue;
                }
                b = y;
                ok = 0;
                switch ((s16)func_00583880(a, y)) {
                case 0x11:
                    ok = 1;
                    break;
                case 5:
                case 6:
                    if (*id == 0x27A6 || *id == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    if (*id == 0x1C2 || *id == 0x1C4) {
                        ok = 1;
                    }
                    break;
                }
                if (ok) {
                    func_00834E60(obj, a, y);
                }
            }
        }
    }
    if (obj->unkB98 == 7 && obj->unkC88[0x1C] == 0) {
        for (i = 0; i < 9; i++) {
            x = obj->unkC88[i + 1];
            if (x != 0 && D_003967D0[x].unk6 == 0x12C) {
                a = x;
                break;
            }
        }
        for (i = 0; i < 9; i++) {
            x = obj->unkC88[i + 0x13];
            if (x != 0 && D_003967D0[x].unk6 == 0x12E) {
                b = x;
                break;
            }
        }
        if (a != 0 && b != 0) {
            func_00834E60(obj, a, b);
            func_005C15E0(obj);
        }
    }
}
#endif

#ifndef VERSION_F2
void func_008347C0(DrawObjFull *obj) {
    if (obj != NULL) {
        func_00834800(obj);
        func_00834A20(obj);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_007E55A0(DrawObjFull *arg0);
void F2_func_007E5A60(DrawObjFull *arg0);

void func_008347C0(DrawObjFull *obj) {
    if (obj != NULL) {
        func_00834800(obj);
        F2_func_007E55A0(obj);
        F2_func_007E5A60(obj);
    }
}
#endif
typedef struct {
    s8 hp;              /* when (func_00636540 under) to heal */
    s8 pct;             /* healing below this share of the maximum health */
    u16 flags;          /* 1, 2, 4: try the lists from the end */
} PartnerHeal;
typedef struct {
    u16 v[3];
} ItemIds3;
extern PartnerHeal D_0083A1B0[];
extern ItemIds6 D_0083A258;     /* what cures poison, in order */
extern ItemIds3 D_0023B990;     /* what heals */
s8 func_00581B30(u8 slot, DrawObjFull *obj);
void func_005C13D0(DrawObjFull *obj, u8 slot);
f32 func_00636540(u8 who);

/* Request 2's second pass: the partner uses item 0x137 when bleeding, a cure when poisoned
   (0xBA0 & 1), item 0x138 or (unhurt otherwise and its health low) a healing item. */
void func_00834F00(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft: the loops' index select and the ids' copies */
void func_00834F00(DrawObjFull *obj) {
    u8 k;
    s32 i;
    ItemIds6 cure;
    ItemIds3 heal;

    if (obj->unkBA0 & 2) {
        k = func_008360C0(obj, 0x137);
        if (k != 0 && func_00581B30(k, obj) == 2) {
            func_005C13D0(obj, k);
        }
    }
    if (obj->unkBA0 & 1) {
        cure = D_0083A258;
        for (i = 0; i < 6; i++) {
            k = func_008360C0(obj, cure.v[D_0083A1B0[obj->unkB98].flags & 1 ? 5 - i : i]);
            if (k != 0) {
                if (func_00581B30(k, obj) == 2) {
                    func_005C13D0(obj, k);
                }
                break;
            }
        }
    }
    if (obj->unkBA4 & 0x1000) {
        return;
    }
    k = func_008360C0(obj, 0x138);
    if (k != 0) {
        if (func_00581B30(k, obj) == 2) {
            func_005C13D0(obj, k);
        }
        return;
    }
    if (obj->unkBB6 != 0 || obj->unkBB8 != 0 || obj->unkBBA != 0) {
        return;
    }
    if (func_00636540(obj->unkB98) < D_0083A1B0[obj->unkB98].hp) {
        return;
    }
    heal = D_0023B990;
    for (i = 0; i < 3; i++) {
        k = func_008360C0(obj, heal.v[D_0083A1B0[obj->unkB98].flags & 2 ? 2 - i : i]);
        if (k != 0) {
            if (func_00581B30(k, obj) == 2) {
                func_005C13D0(obj, k);
            }
            return;
        }
    }
}
#endif
typedef struct {
    u16 v[10];
} ItemIds10;
extern ItemIds10 D_0083A270;    /* the healing items, in order */

/* Request 2's third pass: while its health is under its character's share, the partner uses
   healing items (0 from func_00581B30 stops it). */
void func_00835180(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft: the loops' layout */
#ifndef VERSION_F2
void func_00835180(DrawObjFull *obj) {
    ItemIds10 ids = D_0083A270;
    f32 limit = (f32)obj->unk546 * D_0083A1B0[obj->unkB98].pct / 100.0f;
    s32 i;
    u8 k;
    s8 r;

    while (obj->unk544 <= limit) {
        for (i = 0; i < 10; i++) {
            k = func_008360C0(obj, ids.v[D_0083A1B0[obj->unkB98].flags & 4 ? 9 - i : i]);
            if (k != 0) {
                break;
            }
        }
        if (i < 10) {
            r = func_00581B30(k, obj);
            if (r == 0) {
                return;
            }
            if (r == 2) {
                func_005C13D0(obj, k);
            }
        }
        if (!(i < 10)) {
            return;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0083A1B1[];

void func_00835180(DrawObjFull *obj) {
    u8 frame[0x70];
    f32 temp_f20;
    s32 var_s0;
    s64 temp_a0;
    s32 temp_s2;

    FIELD((frame + 0x50), u128, 0) = (u128) FIELD((u8 *)&D_0083A270, u128, 0);
    FIELD((frame + 0x50), f32, 0x10) = (f32) FIELD((u8 *)&D_0083A270, f32, 0x10);
    temp_f20 = ((f32) obj->unk546 * (f32) FIELD((D_0083A1B1 + (obj->unkB98 * 4)), s8, 0)) / 100.0f;
loop_11:
    if ((f32) obj->unk544 <= temp_f20) {
        var_s0 = 0;
loop_9:
        if (var_s0 >= 0xA) {
            goto block_10;
        }
        temp_s2 = func_008360C0(obj, FIELD(((var_s0 * 2) + (s32)frame), u16, 0x50)) & 0xFF;
        if (temp_s2 != 0) {
            temp_a0 = (s8)(func_00581B30(temp_s2, obj));
            if (temp_a0 != 2) {
                if (temp_a0 != 0) {
                    goto block_10;
                }
            } else {
                func_005C13D0(obj, temp_s2);
block_10:
                if (var_s0 < 0xA) {
                    goto loop_11;
                }
            }
        } else {
            var_s0 += 1;
            goto loop_9;
        }
    }
}
#endif
#endif
void func_008360B0(DrawObjFull *obj) {
    func_005C15E0(obj);
}

s8 func_00581230(u8 item, u8 who);
s8 func_005816C0(u8 item, u8 at);
s8 func_005818B0(u8 item, u8 at);
void func_005C1A60(DrawObjFull *obj, u8 slot);
void func_005C1AC0(DrawObjFull *obj, u8 slot);
u8 func_005C1570(DrawObjFull *obj, u8 slot);
void func_00581560(u8 slot);
s32 func_001AF540(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
extern u16 D_0038968E[];        /* (file notes) items taken from others */
extern u16 D_00389690[];        /* items given */

/* The partner takes item (at 0) or combines it with at: from the floor or from the player who
   holds it (unkD92 says which, for the others online). */
s32 func_008341F0(DrawObjFull *obj, u8 item, u8 at);
#ifdef NON_MATCHING   /* registers differ (187 vs 188) */
#ifndef VERSION_F2
s32 func_008341F0(DrawObjFull *obj, u8 item, u8 at) {
    u16 own = D_003967D0[item].owner;
    s32 r = 0;
    DrawObjFull *p;
    u8 k;

    if (at == 0) {
        if ((s8)func_00581230(item, obj->kind) == 1) {
            func_005C1A60(obj, item);
            if (own != 0) {
                p = &D_00476DD0[own - 1];
                func_005C1430(p, item);
                func_005C15E0(p);
                if (func_001AF540(p) == 1) {
                    D_0038968E[0]++;
                    func_0034B7D0(10, D_003967D0[item].unk6, obj->unkB98);
                }
            }
            r = 1;
            obj->unkD92 |= 1;
            obj->unkDA2 = item;
            obj->unkDA3 = own;
        }
    } else {
        if (obj->unkC7C == at) {
            obj->unkC7C = 0;
            obj->unkCA8 = 0;
        }
        func_00581560(at);
        if (own == 0) {
            if ((s8)func_005816C0(item, at) == 1) {
                if (obj->unkB98 == 6) {
                    k = func_005C1570(obj, at);
                    func_005C1430(obj, at);
                    if (k & 0x80) {
                        func_005C1AC0(obj, item);
                    } else {
                        func_005C1A60(obj, item);
                    }
                } else {
                    func_005C1430(obj, at);
                    func_005C1A60(obj, item);
                }
                r = 1;
            }
        } else if ((s8)func_005818B0(item, at) == 1) {
            r = 1;
            obj->unkD92 |= 4;
            obj->unkDA2 = item;
            obj->unkDA3 = at;
            obj->unkDA4 = own;
            if (func_001AF540(&D_00476DD0[own - 1]) == 1) {
                D_0038968E[0]++;
                func_0034B7D0(10, D_003967D0[at].unk6, obj->unkB98);
                D_00389690[0]++;
                func_0034B7D0(11, D_003967D0[item].unk6, obj->unkB98);
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_003967D6[][0x1E];
extern u16 D_003967F8[][0x1E];

s32 func_008341F0(DrawObjFull *obj, u8 item, u8 at) {
    DrawObjFull *temp_s0;
    s32 temp_a0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_v0;
    s32 temp_v1;
    s64 var_s3;

    u16 temp_s2;

    temp_v1 = item & 0xFF;
    temp_a0 = at & 0xFF;
    temp_s2 = FIELD(D_003967F8[temp_v1], u16, 0);
    var_s3 = 0;
    if (temp_a0 == 0) {
        if (((s8)(func_00581230(item, (u16)obj->kind))) == 1) {
            func_005C1A60(obj, item);
            temp_v0 = temp_s2 & 0xFFFF;
            if (temp_v0 != 0) {
                temp_s0 = &D_00476DD0[temp_v0 - 1];
                func_005C1430(temp_s0, item);
                func_005C15E0(temp_s0);
                if (func_001AF540(temp_s0) == 1) {
                    *D_0038968E += 1;
                    func_0034B7D0(0xA, (s32) *D_003967D6[temp_v1], (((obj->unkB98 & 0xF) << 0xC) | (obj->unkBB4 & 0xFFF)) & 0xFFFF);
                }
            }
            var_s3 = 1;
            obj->unkD92 |= 1;
            obj->unkDA2 = item;
            obj->unkDA3 = (u8)temp_s2;
        }
    } else {
        if (obj->unkC7C == temp_a0) {
            obj->unkC7C = 0;
            obj->unkCA8 = 0;
        }
        func_00581560(at);
        temp_s0_2 = temp_s2 & 0xFFFF;
        if (temp_s0_2 == 0) {
            if (((s8)(func_005816C0(item, at))) == 1) {
                if (obj->unkB98 == 6) {
                    temp_s0_3 = func_005C1570(obj, at) & 0xFF;
                    func_005C1430(obj, at);
                    if (temp_s0_3 & 0xFF & 0x80) {
                        func_005C1AC0(obj, item);
                    } else {
                        func_005C1A60(obj, item);
                    }
                } else {
                    func_005C1430(obj, at);
                    func_005C1A60(obj, item);
                }
                var_s3 = 1;
            }
        } else if (((s8)(func_005818B0(item, at))) == 1) {
            var_s3 = (s8)(1);
            obj->unkD92 |= 4;
            obj->unkDA2 = item;
            obj->unkDA3 = at;
            obj->unkDA4 = (u8)temp_s2;
            if (func_001AF540(&D_00476DD0[temp_s0_2 - 1]) == 1) {
                *D_0038968E += 1;
                func_0034B7D0(0xA, (s32) *D_003967D6[at & 0xFF], (((obj->unkB98 & 0xF) << 0xC) | (obj->unkBB4 & 0xFFF)) & 0xFFFF);
                *D_00389690 += 1;
                func_0034B7D0(0xB, (s32) *D_003967D6[temp_v1], (((obj->unkB98 & 0xF) << 0xC) | (obj->unkBB4 & 0xFFF)) & 0xFFFF);
            }
        }
    }
    return (s32)var_s3;
}
#endif
#endif
s32 func_008344E0(DrawObjFull *obj, u8 item, u8 at);
s32 func_00834630(DrawObjFull *obj, u8 item, u8 at);
void func_005810E0(u8 item, u8 who);

/* The partner does what it picked up item for (how: 1 take it, 2 with at, 3, 4 ...), then the
   reservations go; func_008360B0 if it did. */
#ifndef VERSION_F2
s32 func_008340C0(DrawObjFull *obj, u8 item, u8 at, s8 how) {
    s32 r = 0;

    if (item == 0) {
        return 0;
    }
    switch (how) {
    case 1:
        r = (s8)func_008341F0(obj, item, 0);
        break;
    case 2:
        r = (s8)func_008341F0(obj, item, at);
        break;
    case 3:
        r = (s8)func_008344E0(obj, item, at);
        break;
    case 4:
        r = (s8)func_00834630(obj, item, at);
        break;
    }
    if (item != 0) {
        func_005810E0(item, 0xFF);
    }
    if (at != 0) {
        func_005810E0(at, 0xFF);
    }
    if ((s8)r != 0) {
        func_008360B0(obj);
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_008340C0(DrawObjFull *obj, u8 item, u8 at, s8 how) {
    s32 temp_s0;
    s32 var_v0;
    s64 var_s1;

    s64 var_v0_2;

    var_s1 = 0;
    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    temp_s0 = item & 0xFF;
    if (temp_s0 == 0) {
        return 0;
    }
    switch (((s8)(how))) {
    case 1:
        var_s1 = (s8)(func_008341F0(obj, item, 0));
        break;
    case 2:
        var_s1 = (s8)(func_008341F0(obj, item, at));
        break;
    case 3:
        var_s1 = (s8)(func_008344E0(obj, item, at));
        break;
    case 4:
        var_s1 = (s8)(func_00834630(obj, item, at));
        break;
    }
    var_v0 = at & 0xFF;
    if (temp_s0 != 0) {
        func_005810E0(item, 0xFF);
        var_v0 = at & 0xFF;
    }
    var_v0_2 = (s64)var_s1 << 0x38;
    if (var_v0 != 0) {
        func_005810E0(at, 0xFF);
        var_v0_2 = (s64)var_s1 << 0x38;
    }
    if ((var_v0_2 >> 0x38) != 0) {
        func_005C15E0(obj);
    }
    return (s32)var_s1;
}
#endif

/* Request 2: the partner looks over its items (four passes). */
#ifndef VERSION_F2
void func_00834780(DrawObjFull *obj) {
    func_008347C0(obj);
    func_00834F00(obj);
    func_00835180(obj);
    func_008360B0(obj);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00834780(DrawObjFull *obj) {
    if (!(obj->unkBA4 & 0x02000000) && !(FIELD(obj, u16, 0x10BA) & 2)) {
        func_008347C0(obj);
        func_00834F00(obj);
        func_00835180(obj);
        func_005C15E0(obj);
    }
}
#endif
typedef struct {
    u32 flags;          /* 0x00: 0x10 needs to be loaded */
    u8 unk4[0x40];
} PartnerWeapon;        /* (D_006E5940, 0x44 bytes) */

typedef struct {
    s32 v[4];
} RangeBits;

extern PartnerWeapon D_006E5940[];
s8 func_00584800(u8 slot);
extern RangeBits D_0083A290;    /* per rounds left (0-3): bit character * 4 + range */
extern s16 D_0083A1F0[];         /* per character: the range to keep from its enemy */
extern s8 D_0023B980[8];        /* per character: rounds below which to reload with the enemy near */
/* Ammunition for the weapon in slot w when it isn't full: the fullest other weapon of its kind
   (func_00583880 12) with more in it, else the fullest box that loads it (1 or 0x16); 0 none. */
u8 func_00836490(DrawObjFull *obj, u8 w);
#ifdef VERSION_F2
s32 F2_func_007E8AD0(DrawObjFull *obj, s32 w);
#endif
#ifdef NON_MATCHING   /* registers differ (the two best slots, the slot pointer/entry) */
u8 func_00836490(DrawObjFull *obj, u8 w) {
    u8 slots[8];
    s32 n;
    s32 i;
    s16 have;
    s16 boxes = 0;
    s16 most = 0;
    u8 box = 0;
    u8 gun = 0;
    s8 k;

    k = func_00584800(w);
    if (k == 0 || !(D_006E5940[k].flags & 0x10)) {
        return 0;
    }
    have = D_003967D0[w].unk24;
    if (!(have < (s16)func_00584910(w))) {
        return 0;
    }
    n = func_00836BD0(obj, slots SLOTS8);
#ifdef VERSION_F2
    if (D_003967D0[w].unk6 >= 0xF && D_003967D0[w].unk6 < 0x13) {
        return F2_func_007E8AD0(obj, w);
    }
#endif
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != w) {
            ItemSlot *e = &D_003967D0[*p];
            if (e != NULL && e->active != 0) {
                s16 c = func_00583880(w, *p);
                if (c == 12 && have < e->unk24 && most < e->unk24) {
                    gun = *p;
                    most = e->unk24;
                } else if (c == 1 || c == 0x16) {
                    if (boxes < e->unk24) {
                        box = *p;
                        boxes = e->unk24;
                    }
                }
            }
        }
    }
    if (gun == 0) {
        if (box != 0) {
            gun = box;
        }
    }
    return gun;
}
#endif
typedef struct {
    u16 id;             /* 0xFFFF ends */
    u8 min;             /* rounds in it, min-max */
    u8 max;
    u8 rank;            /* lower is better */
    u8 unk5;
} WeaponRank;

extern WeaponRank D_00839D50[];     /* by weapon class (func_00583EA0 0xF000): 0x1000 */
extern WeaponRank D_00839DF0[];     /* 0x2000 */
extern WeaponRank D_00839ED0[];     /* 0x4000 */
extern WeaponRank D_00839FD0[];     /* 0x8000 */
extern WeaponRank D_0083A020[];     /* not a weapon: flag 4 */
extern WeaponRank D_0083A0A0[];     /* flag 0xC02 */
extern WeaponRank D_0083A180[];     /* others */

/* How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable
   ones by what's left of them, others by D_00839D50's tables of id and rounds. */
u8 func_00836150(DrawObjFull *obj, u8 slot) {
    u8 rank;
    ItemSlot *e;
    s32 i;
    WeaponRank *t;

    rank = 0xFF;
    e = &D_003967D0[slot];
    if (e == NULL || e->active == 0) {
        return 0xFF;
    }
    if (e->unk6 >= 10000 || func_00583E30(slot)[0x15] > 0) {
        if ((u16)e->owner > 0) {
            return 3 - func_00583E30(slot)[0x15];
        }
        return 0xFF;
    }
    if (func_00584800(slot) == 0 || e->unk6 == 0x135) {
        if (obj != NULL && obj->unkB98 == 0 && e->unk6 == 0x106) {
            return 0x6B;
        }
        if (func_00583EA0(slot, 4) != 0) {
            t = D_0083A020;
        } else if (func_00583EA0(slot, 0xC02) != 0) {
            t = D_0083A0A0;
        } else {
            t = D_0083A180;
        }
    } else {
        switch (func_00583EA0(slot, 0xF000)) {
        case 0x1000:
            t = D_00839D50;
            break;
        case 0x2000:
            t = D_00839DF0;
            break;
        case 0x4000:
            t = D_00839ED0;
            break;
        case 0x8000:
            t = D_00839FD0;
            break;
        default:
            return 0xFF;
        }
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->unk6 == t[i].id && !(e->unk24 < (s16)t[i].min) && !(e->unk24 > (s16)t[i].max)) {
            rank = t[i].rank;
            break;
        }
    }
    return rank;
}

/* With its enemy out of D_0083A1F0's range: the best (func_00836150) of the partner's other
   weapons that can be loaded (func_00836490) into *item, 1; else 0. */
s32 func_008356E0(DrawObjFull *obj, u8 *item);
#ifdef NON_MATCHING   /* registers differ (rank/best/loop counters) */
#ifndef VERSION_F2
s32 func_008356E0(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    f32 dist = 10000;
    u8 rank = 0xFF;
    s32 n;
    s32 i;
    u8 best = 0;
    u8 c;

    if ((u8)obj->unk106E != 0xFF) {
        dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
    }
    if (dist <= D_0083A1F0[obj->unkB98]) {
        return 0;
    }
    n = func_00836BD0(obj, slots SLOTS8);
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0 && obj->unkC88[0] != obj->unkC7C) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != obj->unkC7C) {
            u8 w = func_00836490(obj, *p);
            if (w != 0) {
                if ((u8)obj->unk106E != 0xFF && D_0023B980[obj->unkB98] < D_003967D0[*p].unk24) {
                    continue;
                }
                {
                    u8 v = func_00836150(obj, w);
                    if (v < rank) {
                        best = *p;
                        rank = v;
                    }
                }
            }
        }
    }
    if (best > 0) {
        *item = best;
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_008356E0(DrawObjFull *obj, u8 *item) {
    u8 frame[0x90];
    f32 var_f1;
    s32 temp_v1_3;
    s32 var_s2;
    s32 var_s3;
    s32 var_s5;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_v1;
    u8 var_s1;

    u8 *temp_v0_2;

    var_f1 = (f32)0x2710;
    var_s5 = 0xFF;
    var_s1 = 0;
    if ((u8)obj->unk106E != 0xFF) {
        var_f1 = D_00385490[obj->kind][(u8)obj->unk106E].dist;
    }
    if (var_f1 <= (f32)D_0083A1F0[obj->unkB98]) {
        return 0;
    }
    temp_v1 = obj->unkB98;
    var_s2 = func_00836BD0(obj, (frame + 0x88), 8);
    if ((temp_v1 == 0) || (var_s3 = 0, (temp_v1 == 1))) {
        if ((obj->unkC88[0] != 0) && (obj->unkC88[0] != obj->unkC7C)) {
            FIELD((var_s2 + (s32)frame), u8, 0x88) = obj->unkC88[0];
            var_s2 += 1;
        }
        var_s3 = 0;
    }
loop_20:
    temp_v0_2 = (u8 *)(var_s3 + (s32)frame);
    if (var_s3 < var_s2) {
        temp_a1 = FIELD(temp_v0_2, u8, 0x88);
        if ((temp_a1 != 0) && (temp_a1 != obj->unkC7C)) {
            temp_a1_2 = func_00836490(obj, temp_a1) & 0xFF;
            if (temp_a1_2 != 0) {
                if ((u8)obj->unk106E != 0xFF) {
                    if (D_0023B980[obj->unkB98] >= D_003967D0[FIELD(temp_v0_2, u8, 0x88)].unk24) {
                        goto block_17;
                    }
                } else {
block_17:
                    temp_v1_3 = func_00836150(obj, temp_a1_2) & 0xFF;
                    if (temp_v1_3 < (var_s5 & 0xFF)) {
                        var_s1 = FIELD(temp_v0_2, u8, 0x88);
                        var_s5 = temp_v1_3;
                    }
                }
            }
        }
        var_s3 += 1;
        goto loop_20;
    }
    if ((var_s1 & 0xFF) > 0) {
        *item = var_s1;
        return 1;
    }
    return 0;
}
#endif
#endif

s16 func_008363A0(DrawObjFull *obj, u8 slot);

/* The weapon the partner should hold (the best func_00836150 ranks of the weapons it has, not
   0x135 or 0x20) into *item: 1 to change to it, 2 an empty one it keeps in hand at the range of its
   enemy (D_0083A290), 0 none. */
s32 func_00835300(DrawObjFull *obj, u8 *item);
#ifdef VERSION_F2
s32 F2_func_007E8930(s32 o, s32 slot);
#endif
#ifdef NON_MATCHING   /* registers and stack slots differ (244 vs 245) */
s32 func_00835300(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    RangeBits bits;
    f32 dist;
    s32 i;
    s32 n;
    s32 rank;
    s8 r;
    u8 best;
    u8 c;
    s8 k;
    s8 bit;

    rank = 0xFF;
    r = 0;
    best = 0;
#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (*(u16 *)((u8 *)obj + 0x10BA) & 4) {
        return 0;
    }
#endif
    *item = obj->unkC7C;
    if ((s8)func_008356E0(obj, item) != 0) {
        return 1;
    }
    n = func_00836BD0(obj, slots SLOTS8);
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    } else if (c == 4) {
        for (i = 0; i < 4; i++) {
            u8 x = obj->unkC88[1 + i];
            if (x != 0 && D_003967D0[x].unk6 == 0x197) {
                slots[n] = x;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && func_00583EA0(*p, 1) != 0) {
            u16 id = D_003967D0[*p].unk6;
            if (id != 0x135 && id != GAME(0x20, 0x13) F2_ONLY(&& id != 0x6C)) {
#ifdef VERSION_F2        /* (the kinds 0xF to 0x12 have a rank of their own) */
                s32 v = (id >= 0xF && id < 0x13 ? F2_func_007E8930((s32)obj, *p) : func_00836150(obj, *p)) & 0xFF;
#else
                s32 v = func_00836150(obj, *p) & 0xFF;
#endif
                if (v < (rank & 0xFF)) {
                    best = *p;
                    rank = v;
                }
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    if (D_003967D0[best].unk24 <= 0) {
        k = func_00584800(best);
        if (k != 0 && (D_006E5940[k].flags & 0x10)) {
            bits = D_0083A290;
            dist = 10000;
            if ((u8)obj->unk106E != 0xFF) {
                dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
            }
            k = func_008363A0(obj, best);
            if (k >= 3) {
                k = 3;
            }
            if (dist == 10000) {
                bit = obj->unkB98 * 4 + 3;
            } else if (!(dist <= 500.0f)) {
                bit = obj->unkB98 * 4 + 2;
            } else if (!(dist <= 200.0f)) {
                bit = obj->unkB98 * 4 + 1;
            } else {
                bit = obj->unkB98 * 4;
            }
            if ((1 << bit) & bits.v[k]) {
                r = 2;
            }
            if (r == 2) {
                return obj->unkC7C == 0 ? 0 : 2;
            }
            if (obj->unkC7C == 0) {
                return 0;
            }
        }
    }
    if (obj->unkC7C != best) {
        *item = best;
        return 1;
    }
    return r;
}
#endif
/* Whether the partner should load the weapon in hand (the ammunition func_00836490 finds into
   *at): with no enemy, or with few rounds left and its enemy out of D_0083A1F0's range. */
s32 func_008359A0(DrawObjFull *obj, u8 *item, u8 *at);
#ifdef NON_MATCHING   /* the rounds compare's registers (the original's goes through $at) */
#ifndef VERSION_F2
s32 func_008359A0(DrawObjFull *obj, u8 *item, u8 *at) {
    s32 r = 0;
    u8 a;

    if ((u8)obj->unk106E == 0xFF) {
        if (obj->unkC7C != 0) {
            a = func_00836490(obj, obj->unkC7C);
            if (a != 0) {
                r = 1;
                *item = obj->unkC7C;
                *at = a;
            }
        }
    } else {
        if (obj->unkC7C == 0) {
            return 0;
        }
        a = func_00836490(obj, obj->unkC7C);
        if (a != 0 && D_0023B980[obj->unkB98] >= D_003967D0[obj->unkC7C].unk24) {
            if (!(D_00385490[obj->kind][(u8)obj->unk106E].dist <= D_0083A1F0[obj->unkB98])) {
                *item = obj->unkC7C;
                r = 1;
                *at = a;
            }
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003967F4[][0x1E];

s32 func_008359A0(DrawObjFull *obj, u8 *item, u8 *at) {
    s32 var_s0;
    s32 var_v0;
    u8 temp_a1;

    u8 var_v1;

    var_s0 = 0;
    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    if (FIELD(obj, u16, 0x10BA) & 8) {
        return 0;
    }
    temp_a1 = *at;
    if ((temp_a1 != 0) && (func_00583880(obj->unkC7C, temp_a1) != 0)) {
        *item = obj->unkC7C;
        return 1;
    }
    if ((u8)obj->unk106E == 0xFF) {
        var_v0 = 0;
        if (obj->unkC7C != 0) {
            var_v1 = func_00836490(obj, obj->unkC7C) & 0xFF;
            if (var_v1 != 0) {
                var_s0 = 1;
                *item = obj->unkC7C;
                goto block_17;
            }
            var_v0 = var_s0;
            return var_v0;
        }

        return var_v0;
    }
    if (obj->unkC7C == 0) {
        return 0;
    }
    var_v1 = func_00836490(obj, obj->unkC7C) & 0xFF;
    if (var_v1 != 0) {
        if ((D_0023B980[obj->unkB98] >= *D_003967F4[obj->unkC7C]) && !(D_00385490[obj->kind][(u8)obj->unk106E].dist <= (f32)D_0083A1F0[obj->unkB98])) {
            *item = obj->unkC7C;
            var_s0 = 1;
block_17:
            *at = var_v1;
        }
    }
    var_v0 = var_s0;
    return var_v0;
}
#endif
#endif

/* The partner's requests (0x1096: 1 pick up an item, 2 ..., 4, 8 items), each taken once: 1 when
   one starts its thinking step (7, 8, 9); none while func_00823B90. */
#ifndef VERSION_F2
s32 func_00823780(DrawObjFull *obj) {
    s32 busy = 0;
    Zone *found;

    if (func_00823B90(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->unk1096 = 0;
        return 0;
    }
    if (obj->unk1096 & 1) {
        obj->unk1096 &= ~1;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->unk1095 = func_00833250(obj, D_0084E0A0, D_0023C264, &found, &obj->unk1094);
                if (obj->unk1095) {
                    obj->unk1090 = found->u.id;
                    func_00823340(obj, 7);
                    return 1;
                }
            } else {
                func_0082C330(obj);
                if (obj->unk1095) {
                    func_00823340(obj, 7);
                    return 1;
                }
            }
        }
    }
    if (obj->unk1096 & 2) {
        obj->unk1096 &= ~2;
        if (obj->act[0] == 1) {
            func_00834780(obj);
        }
    }
    if (obj->unk1096 & 4) {
        obj->unk1096 &= ~4;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1 && (s8)func_00835300(obj, (u8 *)&obj->unk1090)) {
            func_00823340(obj, 8);
            return 1;
        }
    }
    if (obj->unk1096 & 8) {
        obj->unk1096 &= ~8;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1 && (s8)func_008359A0(obj, (u8 *)&obj->unk1090, &obj->unk1094)) {
            func_00823340(obj, 9);
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_007E74C0(DrawObjFull *arg0, u8 arg1, u8 *arg2);
void func_00823090(DrawObjFull *obj, u32 what);

s32 func_00823780(DrawObjFull *obj) {
    u8 frame[0x50];
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_v1;
    u32 var_a1;

    u32 var_s0;

    var_s2 = 0;
    FIELD(frame, u8, 0x4F) = 0;
    if (func_00823B90(obj) != 0) {
        var_s2 = 1;
    }
    if (var_s2 != 0) {
        obj->unk1096 = 0;
        
                return 0;
    }
    if (obj->unk1096 & 0x40) {
        obj->unk1096 &= 0xFFBF;
    } else {
        obj->unk1094 = 0;
    }
    if (obj->unk1096 & 0x20) {
        var_a1 = 0;
        if ((func_005C1570(obj, FIELD(obj, u8, 0x10B6)) & 0xFF) != 0xFF) {
            switch (((s8)(F2_func_007E74C0(obj, FIELD(obj, u8, 0x10B6), (frame + 0x4F))))) {
            default:
                var_s0 = 0xF;
                obj->unk1096 &= 0xFFDF;
                break;
            case 1:
                var_s0 = 0x89;
                obj->unk1096 &= 0xFFDF;
                break;
            case 2:
                var_s0 = 0x89;
                obj->unk1096 |= 4;
                obj->unk1090 = FIELD(obj, u8, 0x10B6);
                break;
            case 3:
                var_s0 = 0x89;
                obj->unk1096 = 8;
                obj->unk1090 = FIELD(frame, u8, 0x4F);
                obj->unk1094 = FIELD(obj, u8, 0x10B6);
                break;
            case 4:
                var_s0 = 0x89;
                obj->unk1096 &= 0xFFDF;
                break;
            case 5:
                var_s0 = 0x89;
                obj->unk1096 = 0x10;
                obj->unk1090 = FIELD(obj, u8, 0x10B6);
                break;
            case 6:
                var_s0 = 0x89;
                obj->unk1096 = 0x6C;
                obj->unk1090 = FIELD(frame, u8, 0x4F);
                obj->unk1094 = FIELD(obj, u8, 0x10B6);
                break;
            }
            var_a1 = var_s0;
        }
        func_00823090(obj, var_a1);
    }
    if (obj->unk1096 & 4) {
        obj->unk1096 &= 0xFFFB;
        if (!(obj->unkBA0 & 8) && (obj->act[0] == 1)) {
            if (obj->unk1096 & 0x20) {
                obj->unk1096 &= 0xFFDF;
                if (D_00306590.unkC != 0) {
                    temp_v0_2 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0x1770;
                    var_v1 = temp_v0_2 >> 1;
                    if (temp_v0_2 < 0) {
                        var_v1 = (s32)(temp_v0_2 + 1) >> 1;
                    }
                } else {
                    var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0x1770;
                }
                FIELD(obj, u16, 0x10B8) = (u16)var_v1;
                func_00823340(obj, 8);
                return 1;
            }
            if ((FIELD(obj, u16, 0x10B8) == 0) && (((s8)(func_00835300(obj, &obj->unk1090))) != 0)) {
                obj->unk1096 &= 0xFFDF;
                func_00823340(obj, 8);
                return 1;
            }
            goto block_33;
        }
    }
block_33:
    if (obj->unk1096 & 8) {
        obj->unk1096 &= 0xFFF7;
        if (!(obj->unkBA0 & 8) && (obj->act[0] == 1) && (((s8)(func_008359A0(obj, &obj->unk1090, &obj->unk1094))) != 0)) {
            func_00823340(obj, 9);
            return 1;
        }
    }
    if (obj->unk1096 & 1) {
        obj->unk1096 &= 0xFFFE;
        if (!(obj->unkBA0 & 8) && (obj->act[0] == 1)) {
            if (obj->unk105B == 0) {
                obj->unk1095 = func_00833250(obj, D_0084E0A0, D_0023C264, (Zone **)(frame + 0x48), &obj->unk1094);
                if (obj->unk1095 != 0) {
                    obj->unk1090 = (u8)FIELD(frame, Zone *, 0x48)->u.def;
                    func_00823340(obj, 7);
                    return 1;
                }
                goto block_47;
            }
            func_0082C330(obj);
            if (obj->unk1095 != 0) {
                func_00823340(obj, 7);
                return 1;
            }
            goto block_47;
        }
    }
block_47:
    if (obj->unk1096 & 2) {
        obj->unk1096 &= 0xFFFD;
        if (obj->act[0] == 1) {
            func_00834780(obj);
        }
    }
    if (obj->unk1096 & 0x10) {
        obj->unk1096 &= 0xFFEF;
        if (!(obj->unkBA0 & 8) && (obj->act[0] == 1)) {
            func_00823340(obj, 0x10);
            return 1;
        }

        return 0;
    }
    return 0;
}
#endif

/* Thinking step 0 (idle): on first entry func_0082A690 4; when it isn't moving, func_00823780
   on unk1096 (1 if that acted), else back to step 0. */
s32 func_00824B10(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        func_0082A690(obj, GAME(4, 5));
    }
    if (obj->unkFF8 == 0) {
        if (obj->unk1096 != 0 && func_00823780(obj) != 0) {
            return 1;
        }
        func_00823340(obj, 0);
    }
    return 0;
}

/* The same with func_0082A690 5. */
s32 func_00824B90(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        func_0082A690(obj, 5);
    }
    if (obj->unkFF8 == 0) {
        if (obj->unk1096 != 0 && func_00823780(obj) != 0) {
            return 1;
        }
        func_00823340(obj, 0);
    }
    return 0;
}

/* The same with func_0082A690 6. */
#ifndef VERSION_F2
s32 func_00824C10(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        func_0082A690(obj, GAME(6, 5));
    }
    if (obj->unkFF8 == 0) {
        if (obj->unk1096 != 0 && func_00823780(obj) != 0) {
            return 1;
        }
        func_00823340(obj, 0);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00824C10(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        func_0082A690(obj, 6);
    }
    if (obj->unkFF8 == 0) {
        func_00823090(obj, 0x11);
        if (obj->unk1096 != 0) {
            if (func_00823780(obj) != 0) {
                return 1;
            }
            func_00823340(obj, 0);
            
            return 0;
        }
        func_00823340(obj, 0);

        return 0;
    }
    return 0;
}
#endif
s32 func_008270C0(f32 r, f32 *pos, f32 *to);
extern u8 D_0048AEB0[];

u16 func_00340140(const f32 *from, const f32 *to);

s8 func_00827430(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link);

/* The partner's next two places (and points) toward unk100D in room `room` (another room:
   func_00827430). */
s8 func_00827390(DrawObjFull *obj, s32 unused, s32 room) {
    s8 r;
    f32 dist;

    if (obj->unk1E2 == room) {
        r = func_00827D60(obj, obj->unk1E2, obj->unk100C, obj->unk100D, &obj->unk100E,
                          &obj->unk100F, obj->unk101C, obj->unk1028, &dist, &obj->unk10AA, 0);
    } else {
        r = func_00827430(obj, obj->unk1E2, obj->unk1058, obj->unk100C, obj->unk100D, &obj->unk100E,
                          &obj->unk100F, obj->unk101C, obj->unk1028, &obj->unk10AA);
    }
    obj->unk1065 = obj->unk100C;
    return r;
}

/* Each step of the partner's walk: on to the next place when it reaches the one it heads for
   (within 50, 100 when running); 1 when it has arrived, -1 when there is no way. */
s32 func_00826BD0(DrawObjFull *obj) {
    s32 res;
    f32 r;
    F3 a;
    F3 b;

    res = 0;
    if (obj->unk105A != 0) {
        return obj->unk105A;
    }
    if (obj->unk1064 != 0) {
        obj->unk1064 = 0;
        return func_00826EB0(obj);
    }
    if (obj->unk54F == 0x1A) {
        r = 100.0f;
    } else if (obj->unkBA4 & 0x10000) {
        r = 100.0f;
    } else {
        r = 50.0f;
    }
    if (func_00828FC0(obj, obj->unk1065, obj->unk100E, obj->unk1E2) == 0) {
        return -1;
    }
    if (obj->unk1E2 == D_00306590.unk1C && obj->unk10A9 != 0) {
        return -1;
    }
    if (obj->unk1E2 != obj->unk1058) {
        if (obj->unk100E != obj->unk100F && obj->unk100C == obj->unk100E) {
            res = func_00826EB0(obj);
        }
    } else if (obj->unk100D != obj->unk100E) {
        if (obj->unk100E == obj->unk100C) {
            a = *(F3 *)obj->unk38;
            b = *(F3 *)obj->unk101C;
            switch (obj->unk54F) {
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
                a.v[1] = 0.0f;
                b.v[1] = 0.0f;
                break;
            }
            if (func_008270C0(r, a.v, b.v) == 0) {
                res = func_00826EB0(obj);
            }
        }
    } else if (obj->unk100D == obj->unk100C) {
        a = *(F3 *)obj->unk38;
        b = *(F3 *)obj->unk1010;
        switch (obj->unk54F) {
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            a.v[1] = 0.0f;
            b.v[1] = 0.0f;
            break;
        }
        if (func_008270C0(r, a.v, b.v) == 0) {
            res = 1;
        }
    }
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
        obj->unk100E = obj->unk100D;
        obj->unk100F = obj->unk100D;
    }
    return res;
}

/* The partner's next steps toward unk100D (func_00827390), its place marked seen, and how it
   moves on the way (unk1056). -1: no way. */
s32 func_00826EB0(DrawObjFull *obj) {
    u16 kind = 0;
    SglLink *l;
    s32 i;
    SglPlace *pl;
    s32 j;
    SglPlace *q;

    if (func_00827390(obj, obj->unk100D, obj->unk1058) == -1) {
        return -1;
    }
    D_0084E2B0[obj->unk1E2].seen[obj->unk100C] |= (u8)(1 << obj->kind);
    pl = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
    for (i = 0; i < pl->n; i++) {
        if (pl->next[i] == obj->unk100E) {
            kind = pl->kind[i];
            break;
        }
    }
    if (obj->unk10AA != -1) {
        l = &D_0084E2A0.links[obj->unk10AA];
        if (l->room == obj->unk1E2 && l->place == obj->unk100C) {
            for (i = 0; i < pl->n; i++) {
                q = &D_0084E2B0[obj->unk1E2].places[pl->next[i]];
                for (j = 0; j < q->n; j++) {
                    if (q->next[j] == obj->unk100C) {
                        kind = q->kind[j];
                    }
                }
            }
        }
    }
    obj->unk1056 = kind;
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
    }
    return 0;
}

/* Sets the partner off to pos in room `room`: its target place and the first steps (-1: no
   way). */
#ifndef VERSION_F2
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room) {
    s32 r;
    s32 turn;
    u16 a;
    u16 b;
    f32 rr;
    f32 v[4];

    obj->unk105A = 0;
    obj->unk1064 = 0;
    obj->unk10AA = -1;
    *(F3 *)obj->unk1010 = *(F3 *)pos;
    obj->unk1058 = room;
    obj->unk100D = func_00827190(pos, room);
    func_008294A0(obj->kind);
    r = func_00826EB0(obj);
    if (r != -1) {
        switch (obj->unk54F) {
        case 0x1A:
            switch ((u8)obj->unk1056) {
            case 1:
            case 2:
            case 8:
            case 9:
                break;
            default:
                obj->unk1056 = 1;
                break;
            }
            break;
        case 0x27:
            switch ((u8)obj->unk1056) {
            case 6:
            case 7:
                break;
            default:
                obj->unk1056 = 6;
                break;
            }
            break;
        case 0x31:
            switch ((u8)obj->unk1056) {
            case 0xD:
                break;
            default:
                obj->unk1056 = 0xD;
                break;
            }
            break;
        }
        obj->unk1054 = obj->unk1056;
        obj->unk105A = 0;
        if (obj->unk1E2 == D_00306590.unk1C) {
            if (func_00829350(obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C) == NULL) {
                func_00827130(v, obj->unk1E2, obj->unk100C);
                turn = 0;
                switch ((u8)obj->unk1054) {
                case 1:
                case 2:
                case 8:
                case 9:
                    if (obj->unk38[1] < v[1]) {
                        if (obj->unk38[1] < obj->unk101C[1]) {
                            turn = 1;
                        }
                    } else if (!(obj->unk38[1] < obj->unk101C[1])) {
                        turn = 1;
                    }
                    break;
                default:
                    a = func_00340140(obj->unk38, v);
                    b = func_00340140(obj->unk38, obj->unk101C);
                    if ((u16)((u16)(a - b) + 0x4000) < 0x8000) {
                        if (obj->unk54F == 0x1A) {
                            rr = 100.0f;
                        } else if (obj->unkBA4 & 0x10000) {
                            rr = 100.0f;
                        } else {
                            rr = 50.0f;
                        }
                        if (func_008270C0(rr, obj->unk38, v) != 0) {
                            turn = 1;
                        }
                    }
                    break;
                }
                if (turn != 0) {
                    obj->unk100F = obj->unk100E;
                    *(F3 *)obj->unk1028 = *(F3 *)obj->unk101C;
                    obj->unk100E = obj->unk100C;
                    *(F3 *)obj->unk101C = *(F3 *)v;
                }
            }
            if (obj->unk10A9 != 0) {
                return -1;
            }
        }
    }
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
        obj->unk100E = obj->unk100D;
        obj->unk100F = obj->unk100D;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_007D70C0(f32 *arg0, s32 arg1, s32 arg2);

s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room) {
    Vec3 v;
    f32 var_f12;
    s32 temp_v0;
    s32 var_s0;
    u16 var_v0;
    u8 temp_v1_2;
    u8 temp_v1_3;

    u8 temp_v1_4;

    obj->unk105A = 0;
    obj->unk1064 = 0;
    obj->unk10AA = -1;
    obj->unk1010[0] = FIELD(pos, f32, 0);
    obj->unk1010[1] = FIELD(pos, f32, 4);
    obj->unk1010[2] = FIELD(pos, f32, 8);
    obj->unk1058 = (u16)room;
    obj->unk100D = F2_func_007D70C0(pos, room, 0);
    func_008294A0((s32)obj->kind);
    temp_v0 = func_00826EB0(obj);
    if (temp_v0 != -1) {
        switch (obj->unk54F) {
        case 0x1A:
            temp_v1_2 = FIELD(obj, u8, 0x1072);
            if ((temp_v1_2 != 9) && (temp_v1_2 != 8) && (temp_v1_2 != 2)) {
                var_v0 = 1;
                if (temp_v1_2 != 1) {
block_14:
                    obj->unk1056 = var_v0;
                }
            }
            break;
        case 0x27:
            temp_v1_3 = FIELD(obj, u8, 0x1072);
            if (temp_v1_3 != 7) {
                var_v0 = 6;
                if (temp_v1_3 != 6) {
                    goto block_14;
                }
            }
            break;
        case 0x31:
            var_v0 = 0xD;
            if (FIELD(obj, u8, 0x1072) != 0xD) {
                goto block_14;
            }
            break;
        }
        obj->unk1054 = obj->unk1056;
        obj->unk105A = 0;
        if (obj->unk1E2 == D_00306590.unk1C) {
            if (func_00829350((s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)obj->unk100C) == NULL) {
                func_00827130(&v.x, (s32)obj->unk1E2, (s32)obj->unk100C);
                temp_v1_4 = (u8)FIELD(obj, s8, 0x1070);
                var_s0 = 0;
                if ((temp_v1_4 != 9) && (temp_v1_4 != 8) && (temp_v1_4 != 2) && (temp_v1_4 != 1)) {
                    if (((((((func_00340140(obj->unk38, &v.x) & 0xFFFF) & 0xFFFF) - (func_00340140(obj->unk38, obj->unk101C) & 0xFFFF)) & 0xFFFF) + 0x4000) & 0xFFFF) < 0x8000) {
                        if (obj->unk54F == 0x1A) {
                            var_f12 = 100.0f;
                        } else if (obj->unkBA4 & 0x10000) {
                            var_f12 = 100.0f;
                        } else {
                            var_f12 = 50.0f;
                        }
                        if (func_008270C0(var_f12, obj->unk38, &v.x) != 0) {
                            goto block_35;
                        }
                    }
                } else {
                    if (obj->unk38[1] < v.y) {
                        if (obj->unk38[1] < obj->unk101C[1]) {
                            goto block_35;
                        }
                    } else if (!(obj->unk38[1] < obj->unk101C[1])) {
block_35:
                        var_s0 = 1;
                    }
                }
                if (var_s0 != 0) {
                    obj->unk100F = obj->unk100E;
                    obj->unk1028[0] = obj->unk101C[0];
                    obj->unk1028[1] = obj->unk101C[1];
                    obj->unk1028[2] = obj->unk101C[2];
                    obj->unk100E = obj->unk100C;
                    obj->unk101C[0] = FIELD(&v.x, f32, 0);
                    obj->unk101C[1] = FIELD(&v.x, f32, 4);
                    obj->unk101C[2] = FIELD(&v.x, f32, 8);
                }
            }
            if (obj->unk10A9 != 0) {
                return -1;
            }
            if (obj->unk1E2 == obj->unk1058) {
                if (obj->unk100D == obj->unk100E) {
                    obj->unk101C[0] = obj->unk1010[0];
                    obj->unk101C[1] = obj->unk1010[1];
                    obj->unk101C[2] = obj->unk1010[2];
                    obj->unk1028[0] = obj->unk1010[0];
                    obj->unk1028[1] = obj->unk1010[1];
                    obj->unk1028[2] = obj->unk1010[2];
                    obj->unk100E = obj->unk100D;
                    obj->unk100F = obj->unk100D;
                }
            }
            return temp_v0;
        }
        if (obj->unk1E2 == obj->unk1058) {
            if (obj->unk100D == obj->unk100E) {
                obj->unk101C[0] = obj->unk1010[0];
                obj->unk101C[1] = obj->unk1010[1];
                obj->unk101C[2] = obj->unk1010[2];
                obj->unk1028[0] = obj->unk1010[0];
                obj->unk1028[1] = obj->unk1010[1];
                obj->unk1028[2] = obj->unk1010[2];
                obj->unk100E = obj->unk100D;
                obj->unk100F = obj->unk100D;
            }
        }
        return temp_v0;
    }
    if (obj->unk1E2 == obj->unk1058) {
        if (obj->unk100D == obj->unk100E) {
            obj->unk101C[0] = obj->unk1010[0];
            obj->unk101C[1] = obj->unk1010[1];
            obj->unk101C[2] = obj->unk1010[2];
            obj->unk1028[0] = obj->unk1010[0];
            obj->unk1028[1] = obj->unk1010[1];
            obj->unk1028[2] = obj->unk1010[2];
            obj->unk100E = obj->unk100D;
            obj->unk100F = obj->unk100D;
        }
    }
    return temp_v0;
}
#endif

/* Whether something in `mask` happened that should stop the partner's thinking step (0: it
   is busy and can't be stopped). */
#ifndef VERSION_F2
s32 func_00823980(DrawObjFull *obj, s32 mask) {
    DrawObjFull *me = &D_00476DD0[0];

    if (func_00823B90(obj) != 0) {
        return 0;
    }
    if ((mask & 0x80) && (obj->unkBA0 & 8)) {
        return 1;
    }
    if ((mask & 0x100) && obj->unk54F == 0x3B) {
        return 1;
    }
    if ((mask & 0x200) && obj->unk1080 == 1) {
        return 1;
    }
    if ((mask & 0x400) && obj->unk108A != 0) {
        return 1;
    }
    if ((mask & 0x800) && (obj->unkBA0 & GAME(0x200, 0x400))) {
        return 1;
    }
    if (obj->unk1070 != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if ((mask & 1) && obj->unk1083 != 0) {
        return 1;
    }
    if (mask & 2) {
        if (me->unk1078 != me->unk1079) {
            return 1;
        }
        if (me->unk107A != me->unk107B) {
            return 1;
        }
    }
    if (mask & 4) {
        if (obj->unk1078 != obj->unk1079) {
            return 1;
        }
        if (obj->unk107A != obj->unk107B) {
            return 1;
        }
    }
    if ((mask & 8) && obj->unk107F == 0 && obj->unk107E != 0) {
        return 1;
    }
    if ((mask & 0x10) && obj->unk106C != obj->unk106D) {
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00823980(DrawObjFull *obj, s32 mask) {
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;

    s32 var_v0_7;

    if ((mask & 0x800) && (obj->unkBA0 & 0x400)) {
        return 1;
    }
    if (func_00823B90(obj) != 0) {
        
                return 0;
    }
    var_v0 = mask & 0x100;
    if (mask & 0x80) {
        if (obj->unkBA0 & 8) {
            return 1;
        }
        var_v0 = mask & 0x100;
        goto block_10;
    }
block_10:
    var_v0_2 = mask & 0x200;
    if (var_v0 != 0) {
        if (obj->unk54F == 0x3B) {
            return 1;
        }
        var_v0_2 = mask & 0x200;
        goto block_14;
    }
block_14:
    var_v0_3 = mask & 0x400;
    if (var_v0_2 != 0) {
        if (FIELD(obj, u8, 0x10A0) == 1) {
            return 1;
        }
        var_v0_3 = mask & 0x400;
        goto block_18;
    }
block_18:
    if (var_v0_3 != 0) {
        if (FIELD(obj, u16, 0x10AA) != 0) {
            return 1;
        }
        if (obj->unk109A != 0) {
            return 1;
        }
        goto block_23;
    }
block_23:
    if (obj->unk1070 != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if (mask & 1) {
        var_v0_4 = mask & 2;
        if (FIELD(obj, u8, 0x10A3) != 0) {
            return 1;
        }
        goto block_31;
    }
    var_v0_4 = mask & 2;
block_31:
    var_v0_5 = mask & 4;
    if (var_v0_4 != 0) {
        if (FIELD(D_00476DD0, u8, 0x1098) != FIELD(D_00476DD0, u8, 0x1099)) {
            return 1;
        }
        if (D_00476DD0->unk107A != D_00476DD0->unk107B) {
            return 1;
        }
        var_v0_5 = mask & 4;
        goto block_37;
    }
block_37:
    var_v0_6 = mask & 8;
    if (var_v0_5 != 0) {
        if (FIELD(obj, u8, 0x1098) != FIELD(obj, u8, 0x1099)) {
            return 1;
        }
        if (obj->unk107A != obj->unk107B) {
            return 1;
        }
        var_v0_6 = mask & 8;
        goto block_43;
    }
block_43:
    var_v0_7 = mask & 0x10;
    if (var_v0_6 != 0) {
        if ((obj->unk107F == 0) && (obj->unk107E != 0)) {
            return 1;
        }
        var_v0_7 = mask & 0x10;
        if (var_v0_7 != 0) {
            if (obj->unk106C != obj->unk106D) {
                return 1;
            }
        
            return 0;
        }
        return 0;
    }
    if ((var_v0_7 != 0) && (obj->unk106C != obj->unk106D)) {
        return 1;
    }
    return 0;
}
#endif

/* Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there). */
#ifndef VERSION_F2
s32 func_00823FF0(DrawObjFull *obj) {
    s32 done = 0;
    s8 place;
    f32 pos[4];

    switch (obj->unkFFC[0]) {
    case 0:
        place = func_008264F0(obj, obj->unk100C, obj->unk1E2, 0);
        if (place == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_00827130(pos, obj->unk1E2, place);
        if (func_00826850(obj, pos, obj->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        obj->unk1070 = 60;
        obj->unkFFC[0]++;
        break;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && func_008270C0(400.0f, obj->unk38, obj->unk1010) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (func_00829350(obj->unk1058, D_0048AEB0[obj->unk1058], obj->unk100D) != 0) {
            if (obj->unk1E2 != obj->unk1058) {
                done = 1;
            }
        } else if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 15;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = func_00825CA0(1, 4);
            } else {
                done = 1;
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            done = 1;
        } else {
            obj->unk1000[0]--;
        }
        break;
    }
    if (func_00823980(obj, 0xFFF) != 0) {
        done = 1;
    }
    if (done != 0) {
        func_0082A690(obj, 0);
        func_00823340(obj, 0);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00823FF0(DrawObjFull *obj) {
    u8 frame[0x40];
    s32 var_s0;
    s64 temp_a2;

    var_s0 = 0;
    switch (obj->unkFFC[0]) {
    case 0:
        temp_a2 = (s8)(func_008264F0(obj, (s32)obj->unk100C, (s32)obj->unk1E2, 0));
        if (temp_a2 == -1) {
            func_00823340(obj, 0);
        } else {
            func_00827130((f32 *)(frame + 0x30), (s32)obj->unk1E2, (s32)temp_a2);
            if (func_00826850(obj, (f32 *)(frame + 0x30), (s32)obj->unk1E2) == -1) {
                func_00823340(obj, 0);
            } else {
                func_0082A690(obj, 2);
                obj->unk1070 = 0x3C;
                obj->unkFFC[0] += 1;
            default:
block_27:
                if (obj->unk54F == 0x16) {
                    if (FIELD(obj, u16, 0x10D6) != 0) {
                        obj->unkFF2[0] = 0;
                    } else {
                        obj->unkFF2[0] = 1;
                    }
                }
                if (func_00823980(obj, 0xFFF) != 0) {
                    var_s0 = 1;
                }
                if (var_s0 != 0) {
                    func_0082A690(obj, 0);
                    func_00823340(obj, 0);
block_36:;
                }
            }
        }
        return 0;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
            goto block_36;
        }
        if (!(obj->unk1034 & 1) && (func_008270C0(400.0f, obj->unk38, obj->unk1010) == 0)) {
            obj->unkFF2[0] = 0;
        }
        if (func_00829350((s32)obj->unk1058, (s32)D_0048AEB0[obj->unk1058], (s32)obj->unk100D) != NULL) {
            if (obj->unk1E2 != obj->unk1058) {
                var_s0 = 1;
            }
            goto block_27;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
                obj->unkFFC[0] += 1;
                obj->unk1000[0] = (u16)func_00825CA0(1, 4);
                goto block_27;
            }
            var_s0 = 1;
            goto block_27;
        }
        goto block_27;
    case 2:
        if (obj->unk1000[0] == 0) {
            var_s0 = 1;
        } else {
            obj->unk1000[0] = (u16)(obj->unk1000[0] - 1);
            goto block_27;
        }
        goto block_27;
    }
}
#endif

/* A partner's thinking: its steps until one says stop. */
void func_008232F0(DrawObjFull *obj) {
    do {
        func_00823390(obj);
    } while (D_00839240[obj->unkFF4](obj));
}

extern void (*D_00839490[])(DrawObjFull *obj); /* the moving steps' movements (by unk1054) */

/* Moving step: unk1054 follows unk1056 (when the step's state allows, clearing it), then the
   movement it says. */
#ifndef VERSION_F2
void func_0082A830(DrawObjFull *obj) {
    s32 i;

    if ((u8)obj->unk1054 != (u8)obj->unk1056) {
        if (obj->unk103A == 0) {
            obj->unk1054 = obj->unk1056;
            for (i = 0; i < 4; i++) {
                obj->unk1008[i] = 0;
            }
        }
    } else {
        obj->unk1054 = obj->unk1056;
    }
    D_00839490[(u8)obj->unk1054](obj);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082A830(DrawObjFull *obj) {
    s32 var_v1;

    u16 temp_a1;

    temp_a1 = obj->unk1056;
    if (FIELD(obj, u8, 0x1070) != (temp_a1 & 0xFF)) {
        if (obj->unk103A == 0) {
            obj->unk1054 = temp_a1;
            var_v1 = 0;
            do {
                obj->unk1008[var_v1] = 0;
                var_v1 += 1;
            } while (var_v1 < 4);
        }
    } else {
        obj->unk1054 = temp_a1;
    }
    ((s16 (*)(DrawObjFull *, u16)) D_00839490[FIELD(obj, u8, 0x1070)])(obj, temp_a1);
}
#endif


Zone *func_0082A030(DrawObjFull *obj, s32 n);
s32 func_00551C20(s32 id);
s32 func_0082B870(DrawObjFull *obj, s32 sw);
void func_0082BB30(DrawObjFull *obj, s32 how);

/* Thinking step: going through the zone obj->unk1054 >> 8 names (a door or the like): (0, 1)
   until func_0082B870 gets it there, (2) by what func_00551C20 says of it (2 done, 3-5 ..., 1 / 6
   turn to it), into motion 10 or the 0x20000 state, (3) until it's through (or back to 2). */
#ifndef VERSION_F2
void func_0082AB20(DrawObjFull *obj) {
    s32 r = -1;
    u16 dir;
    Zone *z;
    s32 k;
    s32 id;

    z = func_0082A030(obj, (obj->unk1054 >> 8) & 0xFF);
    if (z == NULL) {
        return;
    }
    if (z->kind == 2) {
        id = z->u.id;
        dir = z->unk4C;
    } else {
        id = z->u.id;
        dir = *(s32 *)&z->unk56[2] - 0x8000;
    }
    k = func_00551C20(id & 0xFFFF);
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
        /* fall through */
    case 1:
        r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == 0) {
            break;
        }
        obj->unk1066 = obj->unk100C;
        obj->unk1008[0]++;
        /* fall through */
    case 2:
        r = func_0082B870(obj, (obj->unk1054 >> 8) & 0xFF);
        switch (k) {
        case 2:
            func_0082A690(obj, 0);
            return;
        case 3:
        case 4:
        case 5:
            obj->unkFF2[1] = 1;
            break;
        case 1:
        case 6:
            obj->unk1038 = dir;
            r = 0;
            break;
        }
        if ((u8)obj->unk1054 == 3) {
            if (obj->unk1066 == obj->unk100C) {
                break;
            }
            if (obj->unk54F != 10 && !(obj->unkBA4 & 0x20000)) {
                break;
            }
        } else if (obj->unk54F != 10 && !(obj->unkBA4 & 0x20000)) {
            break;
        }
        obj->unk103A = 0;
        obj->unk1008[0]++;
        /* fall through */
    case 3:
        if ((u8)obj->unk1054 == 3) {
            if (obj->unk105A == 1) {
                func_0082A690(obj, 0);
                return;
            }
        } else if (!(obj->unkBA4 & 0x10000)) {
            obj->unk1008[0] = 2;
        }
        break;
    }
    func_0082BB30(obj, r);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082AB20(DrawObjFull *obj) {
    Zone *temp_v0;
    s32 temp_s1;
    s32 var_s3;
    u16 var_s2;

    u8 temp_a0;

    var_s3 = -1;
    temp_v0 = func_0082A030(obj, ((s32)obj->unk1054 >> 8) & 0xFF);
    if (temp_v0 != NULL) {
        if (temp_v0->kind == 2) {
            var_s2 = FIELD(temp_v0, u16, 0x4C);
        } else {
            var_s2 = (FIELD(temp_v0, s32, 0x58) - 0x8000) & 0xFFFF;
        }
        temp_a0 = obj->unk1008[0];
        temp_s1 = func_00551C20((s32)temp_v0->u.id & 0xFFFF);
        if (temp_a0 != 3) {
            if (temp_a0 != 2) {
                if (temp_a0 != 1) {
                    if (temp_a0 != 0) {
                        goto block_33;
                    }
                    obj->unk1008[0] = temp_a0 + 1;
                    obj->unk103A = 1;
                    if ((temp_v0->kind == 2) && (temp_s1 == 6)) {
                        obj->unk103A = 0;
                    }
                    var_s3 = func_0082B870(obj, ((s32)obj->unk1054 >> 8) & 0xFF);
                    if (var_s3 != 0) {
                        obj->unk1066 = obj->unk100C;
                        obj->unk1008[0] += 1;
                        goto block_15;
                    }
                    goto block_33;
                }
                if ((temp_v0->kind == 2) && (temp_s1 == 6)) {
                    obj->unk103A = 0;
                }
                var_s3 = func_0082B870(obj, ((s32)obj->unk1054 >> 8) & 0xFF);
                if (var_s3 != 0) {
                    obj->unk1066 = obj->unk100C;
                    obj->unk1008[0] += 1;
                    goto block_15;
                }
                goto block_33;
            }
block_15:
            var_s3 = func_0082B870(obj, ((s32)obj->unk1054 >> 8) & 0xFF);
            switch (temp_s1) {
            case 2:
                func_0082A690(obj, 0);
                return;
            case 3:
            case 4:
            case 5:
                obj->unkFF2[1] = 1;
            default:
block_20:
                if ((u8)FIELD(obj, s8, 0x1070) == 3) {
                    if (obj->unk1066 != obj->unk100C) {
                        if ((obj->unk54F != 0xA) && !(obj->unkBA4 & 0x20000)) {
                            goto block_33;
                        }
                        obj->unk103A = 0;
                        obj->unk1008[0] += 1;
                        goto block_28;
                    }
                    goto block_33;
                }
                if ((obj->unk54F == 0xA) || (obj->unkBA4 & 0x20000)) {
                    obj->unk103A = 0;
                    obj->unk1008[0] += 1;
                    goto block_28;
                }
                goto block_33;
            case 1:
            case 6:
                obj->unk1038 = var_s2;
                var_s3 = 0;
                goto block_20;
            }
        } else {
block_28:
            if ((u8)FIELD(obj, s8, 0x1070) == 3) {
                if (obj->unk105A == 1) {
                    func_0082A690(obj, 0);
                    return;
                }
                goto block_33;
            }
            if (!(obj->unkBA4 & 0x10000)) {
                obj->unk1008[0] = 2;
            }
block_33:
            func_0082BB30(obj, var_s3);
        }
    }
}
#endif
Zone *func_00829FA0(DrawObjFull *obj, Zone **zones, s32 n, s32 sw);

s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b,
                  s32 *kind);
s32 func_00635450(DrawObjFull *obj, s32 a, f32 r);

/* Whether something (of the kinds that can be opened or pushed) stands in the way to the next
   point, near enough (55) and func_00635450 says so. */
s32 func_0082A1C0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* the original returns r (s0) where ours folds it to 0; the near-test's branches */
s32 func_0082A1C0(DrawObjFull *obj) {
    s32 r = 0;
    s32 kind;
    f32 normal[3];
    f32 v[4];
    f32 hit[4];

    v[0] = obj->unk101C[0];
    v[2] = obj->unk101C[2];
    v[1] = 10.0f + obj->unk38[1];
    if (func_005494C0(obj->unk38, v, hit, normal, -1, 0, &kind) != 0) {
        switch ((u16)kind) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
        case 0x800:
        case 0x200:
            if (func_001916E0(obj->unk38, hit) < 55.0f && func_00635450(obj, 0x2000, 50.0f) != 0) {
                r = 1;
            }
            break;
        default:
            return r;
        }
    }
    return r;
}
#endif

/* The heading the partner should take (unk1038): toward its next point (sw -1), or at the
   zone of switch sw (its own heading for kinds 0/1/2/6, else toward it); 0 when it may walk
   on, 2 when it must turn first, -1 otherwise. sw -2: whether it faces unk1038 already. */
#ifndef VERSION_F2
s32 func_0082B870(DrawObjFull *obj, s32 sw) {
    s32 r = -1;
    Zone *z;
    u16 a;
    u16 d;
    f32 rr;
    f32 c[3];
    f32 p[3];

    if (sw == -1) {
        obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
        r = 0;
    } else if (sw == -2) {
        if ((u16)((u16)((u16)obj->unk92 - obj->unk1038) + 0x800) < 0x1000) {
            r = -1;
        } else {
            r = 2;
        }
    } else {
        z = func_0082A030(obj, sw);
        switch (z->kind) {
        default:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            a = func_00340140(obj->unk38, obj->unk101C);
            break;
        case 1:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 0:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 2:
            a = FIELD(z, u16, 0x4C);
            break;
        case 6:
            a = FIELD(z, u16, 0x48);
            break;
        }
        d = (u16)obj->unk92 - a;
        if (func_00829FA0(obj, D_0084E0A0, D_0023C264, sw) != 0) {
            r = -1;
            obj->unkFF2[1] = 1;
            if ((u16)(d + 0x1000) > 0x2000) {
                obj->unk1038 = a;
                r = 2;
            }
        } else {
            c[0] = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) >> 2;
            c[2] = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) >> 2;
            c[1] = z->top;
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                rr = 30.0f;
                break;
            case 1:
            case 6:
                rr = 0.0f;
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                rr += func_001916E0(c, p);
                break;
            }
            if (func_008270C0(rr, obj->unk38, c) != 0) {
                obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
                r = 0;
            } else {
                obj->unk1038 = func_00340140(obj->unk38, c);
                r = 2;
                obj->unkFF2[1] = 1;
            }
        }
    }
    if (func_0082A1C0(obj) != 0) {
        obj->unkFF2[1] = 1;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0082B870(DrawObjFull *obj, s32 sw) {
    Vec3 v2;
    Vec3 v;
    Zone *temp_v0;
    s32 temp_s3;
    s32 var_s2;

    u16 var_s1;

    var_s2 = -1;
    if (sw == -1) {
        obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
        goto block_21;
    }
    if (sw == -2) {
        if ((((((u16)obj->unk92 - obj->unk1038) & 0xFFFF) + 0x800) & 0xFFFF) >= 0x1000) {
            var_s2 = 2;
        }
    } else {
        temp_v0 = func_0082A030(obj, sw);
        switch (temp_v0->kind) {
        default:
            var_s1 = func_00340140(obj->unk38, obj->unk101C) & 0xFFFF;
            break;
        case 1:
            var_s1 = (FIELD(temp_v0, s32, 0x58) - 0x8000) & 0xFFFF;
            break;
        case 0:
            var_s1 = (FIELD(temp_v0, s32, 0x58) - 0x8000) & 0xFFFF;
            break;
        case 2:
            var_s1 = FIELD(temp_v0, u16, 0x4C);
            break;
        case 6:
            var_s1 = FIELD(temp_v0, u16, 0x48);
            break;
        }
        temp_s3 = ((u16)obj->unk92 - (var_s1 & 0xFFFF)) & 0xFFFF;
        if (func_00829FA0(obj, D_0084E0A0, D_0023C264, sw) != NULL) {
            var_s2 = -1;
            obj->unkFF2[1] = 1;
            if ((((temp_s3 & 0xFFFF) + 0x1000) & 0xFFFF) >= 0x2001) {
                obj->unk1038 = var_s1;
                var_s2 = 2;
            }
        } else {
            v2.x = (f32)((s32)(temp_v0->corner[3][0] + (temp_v0->corner[2][0] + (temp_v0->corner[0][0] + temp_v0->corner[1][0]))) >> 2);
            v2.z = (f32)((s32)(temp_v0->corner[3][1] + (temp_v0->corner[2][1] + (temp_v0->corner[0][1] + temp_v0->corner[1][1]))) >> 2);
            v2.y = (f32)temp_v0->top;
            switch (temp_v0->kind) {
            case 1:
            case 6:
                v.x = (f32)temp_v0->corner[0][0];
                v.z = (f32)temp_v0->corner[0][1];
                v.y = v2.y;
                func_001916E0(&v2.x, &v.x);
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
                break;
            }
            obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
block_21:
            var_s2 = 0;
        }
    }
    if (func_0082A1C0(obj) != 0) {
        obj->unkFF2[1] = 1;
        if (obj->unk54F == 0x16) {
            obj->unkFF2[0] = 1;
        }
    }
    return var_s2;
}
#endif

extern f32 D_00306338[3];       /* the camera */
extern f32 D_00306344[3];       /* and what it looks at */
s16 func_00346C50(const f32 *a, const f32 *b);

/* The partner's controls for this frame by how it should turn (func_0082B870's: 0 walk the
   stick toward unk1038, 1/2 press, 3 turn, 4 turn and step; -1 nothing). */
void func_0082BB30(DrawObjFull *obj, s32 how);
s32 func_00637810(DrawObjFull *obj, u8 item);

/* Thinking step: (0) until func_00637810 says no for item unk1090 (then step 0), and on to 1 at
   motion 9; (1) step 0 once out of motion 9; each frame func_0082BB30. */
void func_0082B1C0(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (func_00637810(obj, obj->unk1090) != 0) {
            func_0082A690(obj, 0);
            return;
        }
        if (obj->unk54F == 9) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 9) {
            func_0082A690(obj, 0);
        }
        break;
    }
    func_0082BB30(obj, -1);
}

s32 func_00637510(DrawObjFull *obj, u8 item);

/* Thinking step: the same with func_00637510 and motion 0x17, without func_0082BB30. */
void func_0082B260(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (func_00637510(obj, obj->unk1090) != 0) {
            func_0082A690(obj, 0);
            return;
        }
        if (obj->unk54F == 0x17) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 0x17) {
            func_0082A690(obj, 0);
        }
        break;
    }
}

#ifdef NON_MATCHING   /* the original's switch uses addi (ours addiu); load order of the heading difference */
void func_0082BB30(DrawObjFull *obj, s32 how) {
    u16 d;
    u16 cam;

    switch (how) {
    case -1:
        break;
    default:
    case 0:
        d = (u16)obj->unk92 - obj->unk1038;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->unk54F != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else if ((u16)(d + 0x3000) > 0x6000) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (!(d < 0x8001)) {
                obj->ctrl.cur |= 4;
            }
        } else {
            cam = func_00346C50(D_00306338, D_00306344);
            obj->ctrl.rangle = obj->unk1038 - cam;
            obj->ctrl.rmag = 0x7F;
        }
        break;
    case 1:
        if (obj->unk1038 == 1) {
            obj->ctrl.cur |= 1;
        } else if (obj->unk1038 == 2) {
            obj->ctrl.cur |= 2;
        }
        break;
    case 2:
        d = (u16)obj->unk92 - obj->unk1038;
        if ((u16)(d + 0x100) > 0x200) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            } else {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    case 3:
        if (obj->unk1038 == 0) {
            obj->ctrl.cur |= 4;
        } else {
            obj->ctrl.cur |= 8;
        }
        break;
    case 4:
        d = (u16)obj->unk92 - obj->unk1038;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->unk54F != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else {
            if ((u16)(d + 0x800) < 0x1000) {
                obj->ctrl.cur |= 1;
            }
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (!(d < 0x8001)) {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    }
    if ((s8)obj->unkFF2[0] == 1) {
        obj->ctrl.cur |= 0x10;
        obj->ctrl.pressed |= 0x10;
    }
    if ((s8)obj->unkFF2[1] == 1) {
        obj->ctrl.cur |= 0x20;
        obj->ctrl.pressed |= 0x20;
    }
    obj->ctrl.released = 0;
}
#endif

/* Movement 0: stop (or wait for the way). */
void func_0082A8A0(DrawObjFull *obj) {
    if (obj->unk105A == 1) {
        func_0082A690(obj, 0);
    } else {
        func_0082BB30(obj, func_0082B870(obj, -1));
    }
}

/* The partner's moves for this frame (unk105B set). */
void func_0082BE60(DrawObjFull *obj) {
    func_0082C150(obj);
    D_008394D0[obj->unkFF8](obj);
}

/* The partner's moves for this frame. */
void func_0082A6D0(DrawObjFull *obj) {
    if (D_00306590.unk10[2] == 0) {
        D_00839460[obj->unkFF8](obj);
    }
}

/* A partner's frame: its controls cleared, then (unless paused or held) its AI drives them. */
void func_00822440(DrawObjFull *obj) {
    s32 i;

    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->y = 0;
    }
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    if (D_00306590.unk10[2] == 0 && !obj->unkFF1 && !obj->unkBD0 && !D_0048C01D[0] &&
        !(obj->unkBA0 & GAME(0x20, 0x40))) {
        func_00822520(obj);
        func_008232F0(obj);
        if (obj->unk105B) {
            func_0082BE60(obj);
        } else {
            func_0082A6D0(obj);
        }
    }
}

extern Thing D_003FFCA0[50];
extern u16 D_00838CC0[];        /* per character: frames a reaction's unk10B8 holds */
extern s8 D_00838D60[][4];      /* danger by enemy class: three distances (in 100s), priority */
extern u8 D_00839AB0[];         /* each enemy kind's class */
extern u8 D_0023B900[4];        /* by unk106C */
s8 func_00825B80(DrawObjFull *obj, f32 *pos, s32 a);
s32 func_00823B90(DrawObjFull *obj);
s32 func_00829B70(DrawObjFull *obj, Zone **out);
f32 func_00191950(u32 a);
void func_00191590(f32 *v, f32 angle);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 func_00822EC0(DrawObjFull *obj, DrawObjFull *player, s32 a);
extern s8 *D_00839200[];        /* per remark: the chance (in 100) per character */
typedef struct {
    s8 delay;           /* frames before it's said */
    s8 say;
    s8 chance;          /* the chance (in 100) to say 0xB instead (5-8: the strongest feeling wanted) */
} Remark;
extern Remark D_008391D0[];     /* per remark */
u16 func_001ADEF0(s32 n);

/* Queues a remark (what, 0-12) for the partner, by chance: 0x109A frames on, it says 0x1099. 5-8
   ask for its strongest feeling (0x10C8): otherwise 0xB (3, fear) or 0xA. */
void func_00823090(DrawObjFull *obj, u32 what);
#ifdef NON_MATCHING   /* registers (obj in s2), and the Remark fields' relocations (the original folds each field into its own hi/lo) */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_00823090(DrawObjFull *obj, u32 what) {
    s8 *t;
    s8 *e;
    u8 max;
    u8 best;
    s32 i;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        t = D_00839200[what];
        if ((func_001ADEF0(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
            break;
        }
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D0[what].say;
        e = &D_008391D0[what].chance;
        if (*e != 0 && (func_001ADEF0(1) & 0xFFFF) % 100 <= *e) {
            obj->unk1099 = 0xB;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        best = 0;
        max = 0;
        for (i = 0; i < 8; i++) {
            if (max < obj->unk10C8[i]) {
                max = obj->unk10C8[i];
                best = i;
            }
        }
        if (best == D_008391D0[what].chance) {
            t = D_00839200[what];
            if ((func_001ADEF0(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
                break;
            }
            obj->unk1099 = D_008391D0[what].say;
            obj->unk109A = D_008391D0[what].delay;
        } else if (best == 3) {
            obj->unk1099 = 0xB;
            obj->unk109A = D_008391D0[what].delay;
        } else {
            obj->unk1099 = 0xA;
            obj->unk109A = D_008391D0[what].delay;
        }
        break;
    case 12:
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D0[what].say;
        break;
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_007F1641[];
void F2_func_007EDED0(u8 *arg0, s32 arg1);

void func_00823090(DrawObjFull *obj, u32 what) {
    DrawObjFull *var_a2;
    s32 temp_a2_2;
    s32 var_a3;
    s32 var_a5;
    s32 var_a6;
    u8 var_a4;

    u8 var_v1;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        F2_func_007EDED0((u8 *)obj, (s32)what);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        var_a3 = 4;
        if (what != 8) {
            var_a3 = 0;
            if (what != 7) {
                var_a3 = 0;
                if (what != 6) {
                    var_a3 = 2;
                }
            }
        }
        var_a5 = 0;
        var_a4 = 0;
        var_a6 = 0;
        var_a2 = obj;
        do {
            if ((var_a4 & 0xFF) < (s32)var_a2->unk10C8[4]) {
                var_a4 = var_a2->unk10C8[4];
                var_a5 = var_a6 & 0xFF;
            }
            var_a6 += 1;
            var_a2 = (DrawObjFull *)((u8 *)obj + var_a6);
        } while (var_a6 < 8);
        temp_a2_2 = var_a5 & 0xFF;
        if (temp_a2_2 == (var_a3 & 0xFF)) {
            F2_func_007EDED0((u8 *)obj, what | 0x80);
            return;
        }
        if (temp_a2_2 == 3) {
            FIELD(obj, s8, 0x10BD) = 0xB;
            var_v1 = FIELD((F2_D_007F1641 + (what * 0x23)), u8, 0);
            FIELD(obj, s16, 0x10C0) = (s16)var_v1;
            return;
        }
        F2_func_007EDED0((u8 *)obj, (s32)what);
        break;
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        var_v1 = 0xA;
        FIELD(obj, s8, 0x10BD) = (s8)(what & 0x7F);
        FIELD(obj, s16, 0x10C0) = (s16)var_v1;
        break;
    }
}
#endif
#endif
ret_u8 func_005C14C0(DrawObjFull *obj, u16 a);

/* A partner's look at the scene each frame: where it waits, whether it is stuck, how it
   stands to us and the other partner, its wishes (unk10C8: mode's + reaction's + danger's),
   the nearest dangerous enemy, and what to say (func_00823090). */
#ifdef PLATFORM_PC
/* The port's improvement: what our player last called to each partner (Player.unk1075, while unk1084 lasts), and the room
   he was in when the partner last looked. */
enum { CALL_GO = 2, CALL_COME = 4, CALL_HELP = 5, CALL_WAIT = 8 };
static u8 pc_call[4];
static u16 pc_room[4];

/* Without a call a partner goes where our player goes instead of anywhere it likes; a call that it took on counts more than its
   mood. Fighting (3) and what the scenario wants of it (unk109C) go on as they are. */
static void pc_wishes(DrawObjFull *obj, DrawObjFull *me) {
    u8 *w = obj->unk10C8;
    u8 top = w[0] >= w[1] ? w[0] : w[1];
    s32 kind = obj->kind & 3;
    s32 call = obj->unk1084 != 0 ? pc_call[kind] : 0;
    s32 hurt = obj->unk544 * 2 < obj->unk546;       /* it looks after itself, as in the original, unless it's called */

    if (w[2] > top) {
        top = w[2];
    }
    if (obj->unk109C == -1 && top != 0) {
        switch (call) {
        case CALL_COME:
        case CALL_HELP:
            w[0] = top + 2;
            break;
        case CALL_WAIT:
            w[4] = top + 2;
            break;
        case CALL_GO:
            w[2] = top + 2;
            break;
        default:
            if (!hurt) {
                w[1] = top + 2;
            }
            break;
        }
    }
    /* he has gone to another room: what it is at (standing, moving about) is thought over again */
    if (pc_room[kind] != me->unk1E2) {
        pc_room[kind] = me->unk1E2;
        if (call != CALL_WAIT && call != CALL_GO && (call != 0 || !hurt) && (obj->unkFF4 == 1 || obj->unkFF4 == 2 || obj->unkFF4 == 4)) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
        }
    }
}

/* It does as it was asked: at once. */
static void pc_called(DrawObjFull *obj, s32 call) {
    pc_call[obj->kind & 3] = call;
    if (obj->unkFF4 == 1 || obj->unkFF4 == 2 || obj->unkFF4 == 3 || obj->unkFF4 == 4) {
        func_0082A690(obj, 0);
        func_00823340(obj, 0);
    }
}
#define NEAREST(o) ((o)->unk1081 == 0 || pc_improved(PC_PARTNERS))
#define CALLED(o, c) pc_called(o, c)
#else
#define NEAREST(o) ((o)->unk1081 == 0)
#define CALLED(o, c)
#endif

void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &D_00476DD0[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    obj->unk100C = func_00825B80(obj, obj->unk38, 0);
    if (obj->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = func_00829B70(obj, D_0084E0A0);
        if (func_00823B90(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            func_00191590(v, func_00191950((u16)obj->unk92));
            v[0] += obj->unk38[0];
            v[1] += 10.0f + obj->unk38[1];
            v[2] += obj->unk38[2];
            if (func_00549860(obj->unk38, v, 0x1FFFF, 0, &hit) != 0) {
                obj->unk10A4++;
                if (obj->unk10A4 >= 150) {
                    obj->unk10A4 = 0;
                    func_0082A690(obj, 0);
                    func_00823340(obj, 0);
                }
            } else {
                obj->unk10A4 = 0;
            }
        } else {
            obj->unk10A4 = 0;
        }
        if (obj->unk54F == 8) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->unk10A4 = 0;
    }
    obj->unk1081 = 0;
    if (obj->unk1E2 == other->unk1E2 && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (me->unk1077 == 0) {
        memset(w[0], 0, 8);
    } else {
        func_00107B50(w[0], (u8 *)obj->modeInfo + 0x28, 8);
    }
    if (obj->unk1077 == 0) {
        memset(w[1], 0, 8);
    } else {
        func_00107B50(w[1], (u8 *)obj->modeInfo + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            obj->unk10C0[i] = w[0][i];
        } else {
            obj->unk10C0[i] = w[1][i];
        }
    }
    if (me->unkBA0 & 8) {
        obj->unk10C0[0] = 0x32;
    }
    if (
#ifdef PLATFORM_PC   /* heard from anywhere */
        (D_00386110[obj->kind][me->kind].dist < 1000.0f ||
         (pc_improved(PC_PARTNERS) && (me->unk1075 == CALL_COME || me->unk1075 == CALL_HELP)))
#else
        D_00386110[obj->kind][me->kind].dist < 1000.0f
#endif
        && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->unkBA0 & 8)) {
                say = 10;
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (NEAREST(obj)) {
                if (!(obj->unkBA0 & 8)) {
                    say = 5;
                }
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    func_00107B50(obj->unk10B8, (u8 *)obj->modeInfo + 0x8, 8);
                    CALLED(obj, CALL_GO);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (NEAREST(obj)) {
                say = 6;
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    func_00107B50(obj->unk10B8, (u8 *)obj->modeInfo + 0x18, 8);
                    CALLED(obj, CALL_COME);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->unkBA0 & 8)) {
                say = 7;
            }
            obj->unk1084 = D_00838CC0[obj->unkB98];
            obj->unk1083 = 1;
            func_00107B50(obj->unk10B8, (u8 *)obj->modeInfo + 0x10, 8);
            CALLED(obj, CALL_HELP);
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (NEAREST(obj)) {
                if (!(obj->unkBA0 & 8)) {
                    say = 8;
                }
                if (func_00822EC0(obj, me, 1) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    func_00107B50(obj->unk10B8, (u8 *)obj->modeInfo + 0x20, 8);
                    CALLED(obj, CALL_WAIT);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 3:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(obj->unk10B8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->unk107F = obj->unk107E;
    obj->unk107E = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = &D_003FFCA0[id];
        r = &D_00385490[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->unkC94 & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->unk106D = obj->unk106C;
    obj->unk106E = near;
    obj->unk106C = best;
    memset(obj->unk10C8, 0, 8);
    for (i = 0; i < 8; i++) {
        obj->unk10C8[i] += obj->unk10B0[i];
        obj->unk10C8[i] += obj->unk10B8[i];
        obj->unk10C8[i] += obj->unk10C0[i];
    }
    obj->unk10C8[3] += D_0023B900[obj->unk106C];
    if (obj->unk109C != -1) {
        if ((u8)func_005C14C0(obj, *(u16 *)&obj->unk10A0) == 0) {
            obj->unk109C = -1;
        } else {
            obj->unk10C8[obj->unk109C] = 0xFF;
        }
    }
#ifdef PLATFORM_PC
    if (pc_improved(PC_PARTNERS)) {
        pc_wishes(obj, me);
    }
#endif
    if (me->unk54F == 0x15 && me->act[2] == 10 && me->unk1E2 == obj->unk1E2) {
        if (obj->unk1081 == 0 && other->unkFF4 != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->unk1072 != 0) {
        obj->unk1072--;
    } else {
        obj->unk1072 = 60;
        say = 9;
    }
    if (obj->unkBA4 & 0x200000) {
        say = 0;
    }
    if (obj->unkBA4 & 0x400000) {
        say = 1;
    }
    if (say != -1) {
        func_00823090(obj, say);
    }
    if (obj->unk109A != 0) {
        obj->unk109A--;
        if (obj->unk109A == 0) {
            obj->unk1098 = obj->unk1099;
            obj->unk1099 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (obj->unk1070 != 0) {
        obj->unk1070--;
    }
    if (obj->unk107C != obj->unk1E2) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}

/* A partner's AI from the start (players that are partners only). */
void func_008220A0(DrawObjFull *obj) {
    D_008534C0[0] = 0;
    if (obj->isNpc != 0) {
        func_0064F690(0, obj->kind);
        func_00825DB0(obj, 0);
        obj->unk105B = 0xFF;
        obj->unk1064 = 0;
        obj->unkFF1 = 0;
        obj->unk1098 = 0;
        obj->unk1099 = 0;
        obj->unk109A = 0;
        obj->unk107C = 0xFFFF;
        obj->unk1083 = 0;
        obj->unk1072 = 0x3C;
        obj->unk1034 = 0;
        obj->unk109C = -1;
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
        func_008223C0(obj, 0);
    }
}

/* Its mode (one of 0x14). */
void func_008223C0(DrawObjFull *obj, s32 mode) {
    PartnerMode *m;

    if (mode < 0x14) {
        obj->mode = mode;
        obj->modeInfo = m = &D_00838860[mode];
        func_00107B50(obj->unk10B0, m, 8);
        memset(obj->unk10B8, 0, 8);
        memset(obj->unk10C0, 0, 8);
    }
}

void func_00823340(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unkFFC[i] = 0;
        obj->unk1000[i] = 0;
    }
    if (v != 0) {
        obj->unk1074 = 0;
    } else {
        obj->unk1074 = 1;
        obj->unkFF6 = obj->unkFF4;
    }
    obj->unkFF4 = v;
}

void func_0082A6A0(DrawObjFull *obj, u16 v);

void func_0082A690(DrawObjFull *obj, u16 v) {
    obj->unkFFA = obj->unkFF8;
    obj->unkFF8 = v;
    func_0082A6A0(obj, v);
}

void func_0082A6A0(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unk1008[i] = 0;
    }
    obj->unk103A = 0;
}

s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit);

/* 0 when pos is within r of to. */
s32 func_008270C0(f32 r, f32 *pos, f32 *to) {
    return !(func_001916E0(pos, to) < r);
}

s32 func_00828FC0(DrawObjFull *obj, s32 place, s32 a, s32 id);
s8 func_00827FC0(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 func_00828570(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 func_00828B20(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s32 func_00829310(DrawObjFull *obj, SglLink *l);

/* The way from place `from` to place `to` of room id (mode 0, 1 or 2 picks the search): the
   next places and their points; *link gets the room link at `to` the partner may take (-1:
   none). -1 when there is none. */
s8 func_00827D60(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode) {
    s32 r;
    s32 i;
    SglLink *l;
    u8 *rv;
    f32 v[4];

    if (from == to) {
        *na = from;
        *nb = from;
        func_00827130(v, id, from);
        *(F3 *)pa = *(F3 *)v;
        *(F3 *)pb = *(F3 *)v;
        r = from;
    } else {
        if (func_00829350(id, D_0048AEB0[id], to) != 0 && func_00828FC0(obj, to, -1, id) == 0) {
            return -1;
        }
        if (mode == 0) {
            r = func_00827FC0(obj, id, from, to, na, nb, pa, pb, e);
        } else if (mode == 1) {
            r = func_00828570(obj, id, from, to, na, nb, pa, pb, e);
        } else {
            r = func_00828B20(obj, id, from, to, na, nb, pa, pb, e);
        }
    }
    *link = -1;
    if (r != -1) {
        l = D_0084E2A0.links;
        rv = &D_0048AC10.roomVariant[id];
        for (i = 0; i < D_0084E2A0.size; i++, l++) {
            if (l->room == id && l->variant == *rv && l->place == to) {
                if (func_00829310(obj, l) == 1) {
                    *link = i;
                    break;
                }
            }
        }
    }
    return r;
}

/* The room link at place `place` of room/variant, or NULL. */
SglLink *func_00829350(s32 room, s32 variant, s32 place) {
    s32 i;
    SglLink *l = D_0084E2A0.links;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            return l;
        }
    }
    return NULL;
}


s32 func_008291D0(DrawObjFull *obj, s32 n, s32 id);

s32 func_00829310(DrawObjFull *obj, SglLink *l) {
    return func_008291D0(obj, l->unk3, l->room);
}

extern s8 D_008A34C0[0x80];     /* the search's places: 1 visited/closed, -1 open */
s32 func_00828340(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist);
s8 func_00827FC0(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
#ifdef NON_MATCHING   /* the order the loop invariants are kept on the stack */
s32 func_00828340(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got = -1;
    s32 found = got;
    u8 c;
    u8 **routes;
    s32 *np;

    D_008A34C0[at] = 1;
    routes = &D_0084E2B0[id].routes;
    np = &D_0084E2B0[id].nplaces;
    for (; k < 1; k++) {
        c = (*routes)[at * 4 + k + to * *np * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (func_00828FC0(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (func_00828340(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}
#endif

#ifdef NON_MATCHING   /* the original's frame is 0x20 bigger (more spill slots); registers */
s8 func_00827FC0(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = D_0084E2B0[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 4; k++) {
            c = D_0084E2B0[id].routes[from * 4 + k + to * D_0084E2B0[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & D_0084E2B0[id].seen[hop]) {
                continue;
            }
            if (func_00828FC0(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 0x80; i++) {
                if ((1 << obj->kind) & D_0084E2B0[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (func_00828340(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
    }
    return r;
}
#endif

s32 func_008288F0(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist);

/* The depth-first part of search 1: from place `at` on to `to`; *next gets the second step
   (at depth 1), *dist adds up. 1 when found, -1 not. */
#ifdef NON_MATCHING   /* the order the loop invariants are kept on the stack */
s32 func_008288F0(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got = -1;
    s32 found = got;
    u8 c;
    u8 **routes;
    s32 *np;

    D_008A34C0[at] = 1;
    routes = &D_0084E2B0[id].routes;
    np = &D_0084E2B0[id].nplaces;
    for (; k < 1; k++) {
        c = (*routes)[at * 4 + k + to * *np * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (func_00828FC0(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (func_008288F0(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}
#endif

/* Search 1 for the way from `from` to `to`: the first route step, then func_008288F0 on. */
#ifdef NON_MATCHING   /* the original's frame is 0x20 bigger (more spill slots); registers */
s8 func_00828570(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = D_0084E2B0[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 1; k++) {
            c = D_0084E2B0[id].routes[from * 4 + k + to * D_0084E2B0[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & D_0084E2B0[id].seen[hop]) {
                continue;
            }
            if (func_00828FC0(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 0x80; i++) {
                if ((1 << obj->kind) & D_0084E2B0[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (func_008288F0(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)pl[*na].pos;
        *(F3 *)pb = *(F3 *)pl[*nb].pos;
    }
    return r;
}
#endif

extern u16 D_0048AFB0[][6];
s32 func_0082A090(DrawObjFull *obj, s32 n, s32 id);

/* Switch n of room id if it concerns the partner (kind 1: by who), else -1. */
s32 func_0082A090(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw;
    SglRoom *rm;
    s32 r = -1;

    rm = &D_0084E2B0[id];
    sw = &rm->sw[n];

    if (sw->on != 0) {
        switch (sw->kind) {
        default:
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            r = n;
            break;
        case 1:
            switch (sw->who) {
            default:
            case 0:
            case 1:
                r = n;
                break;
            case 2:
                if (sw->whoArg == obj->unkB98) {
                    r = n;
                }
                break;
            case 3:
                if (sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 4:
                if (obj->isNpc != 0) {
                    r = n;
                }
                break;
            case 5:
                if (obj->isNpc != 0 && sw->whoArg == obj->unkB98) {
                    r = n;
                }
                break;
            case 6:
                if (obj->isNpc != 0 && sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 7:
            case 8:
                break;
            }
            break;
        }
    }
    return r;
}

/* The room's zone that func_0082A090's choice n names (by unk3F, + 1); NULL if none. */
Zone *func_0082A030(DrawObjFull *obj, s32 n) {
    Zone *found = NULL;
    Zone *z;

    n = func_0082A090(obj, n, obj->unk1E2);
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if ((s8)z->unk3F == n + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* The same among zones[0..n). */
Zone *func_00829FA0(DrawObjFull *obj, Zone **zones, s32 n, s32 sw) {
    Zone *found = NULL;
    s32 i;

    sw = func_0082A090(obj, sw, obj->unk1E2);
    for (i = 0; i < n; i++) {
        Zone *z = zones[i];
        if ((s8)z->unk3F == sw + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* Whether switch n of room id lets the partner through. */
#ifdef NON_MATCHING   /* if (bit) return 0; return 1; folds into sltu/xori */
s32 func_008291D0(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw = D_0084E2B0[id].sw + n;

    switch (sw->kind) {
    case 0:
    case 2:
        if (func_0082A090(obj, n, id) == -1) {
            return 0;
        }
        if (D_0048AFB0[id][0] & (1 << sw->id)) {
            return 0;
        }
        return 1;
    case 1:
    case 6:
    case 13:
        if (func_0082A090(obj, n, id) == -1) {
            return 0;
        }
        break;
    case 7:
        switch (sw->id2) {
        case 19:
        case 20:
            if (func_0082A090(obj, n, id) == -1) {
                return 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case GAME(40, 44):
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}
#endif

/* Whether the partner may go from place `from` to `to` (-1: just whether it may leave `from`)
   in room id: the way's kind, its conditions, and the place's switch. */
#ifdef NON_MATCHING   /* the default case's block sits after the jump table's cases in the original */
s32 func_00828FC0(DrawObjFull *obj, s32 from, s32 to, s32 id) {
    s32 slot = -1;
    s32 sw = 0;
    SglPlace *pl;
    s32 i;
    u32 w;
    u8 c;
    u8 **ids;

    if (from == to) {
        return 1;
    }
    pl = &D_0084E2B0[id].places[from];
    if (to == -1) {
        sw = 1;
    } else {
        for (i = 0; i < 4; i++) {
            if (pl->next[i] == to) {
                slot = i;
                break;
            }
        }
        if (slot == -1) {
            return 0;
        }
        switch ((u8)pl->kind[slot]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            if (obj->unkBA0 & 8) {
                return 0;
            }
            sw = 1;
            if (obj->unkBA0 & GAME(0x80, 0x20)) {
                return 0;
            }
            break;
        case 10:
            if (obj->unkBA0 & 8) {
                return 0;
            }
            sw = 1;
            if (obj->unkBA0 & GAME(0x80, 0x20)) {
                return 0;
            }
            goto check;
        case 0:
        default:
            break;
        }
        w = pl->keys[slot];
        ids = &D_0084E2B0[id].ids;
        for (i = 0; i < 4; i++) {
            c = w >> (i * 8);
            switch (c) {
            case 0:
                break;
            case 1:
            case 3:
                if ((*ids)[i] == 0) {
                    return 0;
                }
                break;
            case 2:
                if ((*ids)[i] != 0) {
                    return 0;
                }
                break;
            }
        }
    }
check:
    if (sw != 0) {
        if (pl->sw != -1 && func_008291D0(obj, pl->sw, id) == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

/* How many places room id has. */
s32 func_00827100(s32 id) {
    return D_0084E2B0[id].nplaces;
}

s32 func_008264C0(s32 room, s32 variant);
u16 func_001ADEF0(s32 n);

/* A place of room `room` to go to (not `not`; with check 1 only ones func_00829350 allows) that
   the partner can reach, picked at random by the places' weights; -1 none. */
#ifdef NON_MATCHING   /* spill slots and the pick loop's slt at; registers in the sort */
s8 func_008264F0(DrawObjFull *obj, s32 not, s32 room, s32 check) {
    s32 i;
    s32 n;
    s32 total;
    SglPlace *p;
    s32 off;
    SglPlace *base;
    u8 *wt;
    u8 *rv;
    s32 *np;
    s32 j;
    s32 a;
    s32 b;
    s32 acc;
    s32 pick;
    s32 r;
    s8 h;
    s8 g;
    s16 f;
    f32 e;
    f32 c[4];
    f32 d[4];
    s32 list[0x80];

    func_008294A0(obj->kind);
    off = func_008264C0(obj->unk1E2, D_0048AEB0[obj->unk1E2]);
    n = 0;
    total = 0;
    i = 0;
    base = D_0084E2B0[room].places;
    rv = &D_0048AC10.roomVariant[room];
    np = &D_0084E2B0[room].nplaces;
    for (p = base; i < *np; i++, p++) {
        if (p->used != 0) {
            wt = (u8 *)p + off + 0x20;
            if (*wt != 0) {
                if (check == 1 && func_00829350(room, *rv, i) != 0) {
                    continue;
                }
                if (func_00827D60(obj, obj->unk1E2, obj->unk100C, i, &h, &g, c, d, &e, &f, 1) != -1 &&
                    not != i) {
                    list[n++] = i;
                    total += *wt;
                }
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    wt = (u8 *)base + off;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            a = list[i];
            b = list[j];
            if (wt[a * 0x40 + 0x20] < wt[b * 0x40 + 0x20]) {
                list[i] = b;
                list[j] = a;
            }
        }
    }
    r = func_001ADEF0(1) & 0xFFFF;
    if (total != 0 && r != 0) {
        total = r % total;
    }
    pick = 0;
    acc = 0;
    for (i = 0; i < n; i++) {
        a = list[i];
        acc += ((u8 *)&base[a] + off)[0x20];
        if (acc >= total) {
            pick = a;
            break;
        }
    }
    return pick;
}
#endif


/* Player n's buffer. */
u8 *func_00829480(s32 n) {
    return D_0084E2A0.buf + n * D_0084E2A0.size;
}

/* Clears player n's buffer and its bit in every room's places. */
#ifdef NON_MATCHING   /* room and its row pointer swap a2/a3 */
void func_008294A0(s32 n) {
    u32 i;
    u8 *p;
    s32 k;
    u8 mask;
    s32 room;

    p = func_00829480(n);
    for (i = 0; i < D_0084E2A0.size; i++) {
        *p++ = 0;
    }
    mask = ~(1 << n);
    for (room = 0; room < 0x80; room++) {
        for (k = 0x7F; k >= 0; k--) {
            D_0084E2B0[room].seen[k] &= mask;
        }
    }
}
#endif

/* Place `place` of room id's: its point. */
void func_00827130(f32 *out, s32 id, s32 place) {
    *(F3 *)out = *(F3 *)D_0084E2B0[id].places[place].pos;
}

/* The nearest place of the room (for who, any when < 0) to pos; with flags & 1 the nearest
   that func_0082A2F0 says is free to reach. */
s8 func_008271A0(f32 *pos, s8 who, s32 room, s32 flags);
#ifdef NON_MATCHING   /* regalloc in the sort; the original addresses d[j] off sp */
#ifndef VERSION_F2
s8 func_008271A0(f32 *pos, s8 who, s32 room, s32 flags) {
    SglPlace *p;
    s32 n;
    s32 i;
    s32 cnt = 0;
    s32 best = -1;
    s32 j;
    s32 idx[0x80];
    f32 d[0x80];
    s32 out;
    f32 t;
    SglPlace **pl;

    p = D_0084E2B0[room].places;
    n = D_0084E2B0[room].nplaces;
    for (i = 0; i < n; i++, p++) {
        if (p->used != 0 && (who < 0 || p->who == who)) {
            t = func_001916E0(p->pos, pos);
            idx[cnt] = i;
            d[cnt] = t;
            cnt++;
        }
    }
    for (i = 0; i < cnt - 1; i++) {
        for (j = i + 1; j < cnt; j++) {
            if (!(d[i] <= d[j])) {
                t = d[i];
                best = idx[i];
                d[i] = d[j];
                idx[i] = idx[j];
                d[j] = t;
                idx[j] = best;
            }
        }
    }
    if (flags & 1) {
        pl = &D_0084E2B0[room].places;
        for (i = 0; i < cnt; i++) {
            if (func_0082A2F0(pos, (*pl)[idx[i]].pos, &out) == 0) {
                best = idx[i];
                break;
            }
        }
    } else {
        best = idx[0];
    }
    return best;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0084E2B8[];
extern s32 D_0084E2BC[];
f32 func_00191A70(f32 x);

s8 func_008271A0(f32 *pos, s8 who, s32 room, s32 flags) {
    u8 frame[0x4D0];
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    s32 temp_fp;
    s32 temp_s0;
    s32 var_a1;
    s32 var_a5;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;
    s64 temp_s6;
    u8 *temp_a0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;

    u8 *var_s4;

    temp_s6 = (s8)(who);
    var_s3 = 0;
    var_s2 = 0;
    FIELD(frame, s32, 0xA0) = flags & 2;
    temp_s0 = room * 0xA4;
    var_s4 = FIELD(((u8 *)D_0084E2BC + temp_s0), u8 *, 0);
    temp_fp = FIELD(((u8 *)D_0084E2B8 + temp_s0), s32, 0);
    var_s1 = -1;
loop_11:
    var_a1 = 0;
    if (var_s3 < temp_fp) {
        if ((FIELD(var_s4, u8, 0) != 0) && ((temp_s6 < 0) || (FIELD(var_s4, u16, 2) == temp_s6))) {
            if (FIELD(frame, s32, 0xA0) != 0) {
                FIELD((frame + 0x4C0), f32, 0) = FIELD(var_s4, f32, 4);
                FIELD((frame + 0x4C0), f32, 4) = (f32)FIELD(var_s4, f32, 8);
                FIELD((frame + 0x4C0), f32, 8) = (f32)FIELD(var_s4, f32, 0xC);
                FIELD((frame + 0x4B0), f32, 0) = FIELD(pos, f32, 0);
                FIELD((frame + 0x4B0), f32, 4) = (f32)FIELD(pos, f32, 4);
                FIELD((frame + 0x4B0), f32, 8) = (f32)FIELD(pos, f32, 8);
                FIELD(frame, s32, 0x4C4) = 0;
                FIELD(frame, s32, 0x4B4) = 0;
                if (!(func_001916E0((const f32 *)(frame + 0x4C0), (const f32 *)(frame + 0x4B0)) <= 50.0f)) {
                    var_f0 = (f32)0x186A0;
                } else {
                    var_f0 = func_00191A70(FIELD(var_s4, f32, 8) - FIELD(pos, f32, 4));
                }
            } else {
                var_f0 = func_001916E0((const f32 *)((u8 *)var_s4 + 4), pos);
            }
            temp_v0 = (u8 *)((var_s2 * 4) + (s32)frame);
            var_s2 += 1;
            FIELD(temp_v0, s32, 0x2B0) = var_s3;
            FIELD(temp_v0, f32, 0xB0) = var_f0;
        }
        var_s3 += 1;
        var_s4 = (u8 *)((u8 *)var_s4 + 0x40);
        goto loop_11;
    }
    while (var_a1 < (var_s2 - 1)) {
        var_a5 = var_a1 + 1;
        temp_v0_2 = (u8 *)((var_a1 * 4) + (s32)frame);
        while (var_a5 < var_s2) {
            temp_a0 = (u8 *)((var_a5 * 4) + (s32)frame);
            temp_f1 = FIELD(temp_v0_2, f32, 0xB0);
            temp_f0 = FIELD(temp_a0, f32, 0xB0);
            if (!(temp_f1 <= temp_f0)) {
                var_s1 = FIELD(temp_v0_2, s32, 0x2B0);
                FIELD(temp_v0_2, f32, 0xB0) = temp_f0;
                FIELD(temp_v0_2, s32, 0x2B0) = (s32)FIELD(temp_a0, s32, 0x2B0);
                FIELD(temp_a0, f32, 0xB0) = temp_f1;
                FIELD(temp_a0, s32, 0x2B0) = var_s1;
            }
            var_a5 += 1;
        }
        var_a1 += 1;
    }
    if (flags & 1) {
        var_s3_2 = 0;
loop_25:
        if (var_s3_2 < var_s2) {
            temp_v1 = (u8 *)((var_s3_2 * 4) + (s32)frame);
            if (func_0082A2F0(pos, D_0084E2B0[room].places[FIELD(temp_v1, s32, 0x2B0)].pos, (s32 *)(frame + 0x4CC)) == 0) {
                var_s1 = FIELD(temp_v1, s32, 0x2B0);
            } else {
                var_s3_2 += 1;
                goto loop_25;
            }
        }
    } else {
        var_s1 = FIELD(frame, s32, 0x2B0);
    }
    return (s8)((s8)(var_s1));
}
#endif
#endif

s8 func_00827180(f32 *pos, s32 id F2_ARG(s32 third)) {
    return func_008271A0(pos, 0, id, 1);
}

s8 func_00827190(f32 *pos, s32 id) {
    return func_008271A0(pos, 0, id, 0);
}

/* Whether the way from `from` to `to` (10 up, `to` 20 up) is blocked by something other than
   the kinds a partner can pass (hit gets what it hit). */
#ifndef VERSION_F2
s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit) {
    f32 a[4];
    f32 b[4];

    *(F3 *)a = *(F3 *)from;
    *(F3 *)b = *(F3 *)to;
    a[1] += 10.0f;
    b[1] = a[1];
    b[1] += 10.0f;
    if (func_00549860(a, b, 0x1FFFF, 0, hit) != 0) {
        switch ((u16)*hit) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
        case 0x800:
        case 0x200:
        case 0x1000:
            break;
        default:
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit) {
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;

    u16 temp_v1;

    FIELD(&v2.x, f32, 0) = FIELD(from, f32, 0);
    FIELD(&v2.x, f32, 4) = (f32)FIELD(from, f32, 4);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(from, f32, 8);
    FIELD(&v.x, f32, 0) = FIELD(to, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(to, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(to, f32, 8);
    temp_f0 = v2.y + 10.0f;
    v2.y = temp_f0;
    v.y = temp_f0;
    v.y = temp_f0 + 10.0f;
    if (func_00549860(&v2.x, &v.x, 0x1FFFF, 0, hit) != 0) {
        temp_v1 = FIELD(hit, u16, 0);
        if (temp_v1 != 0x8000) {
            if ((temp_v1 != 0x1000) && (temp_v1 != 0x80) && (temp_v1 != 0x100) && (temp_v1 != 0x40) && (temp_v1 != 0x20) && (temp_v1 != 8) && (temp_v1 != 0x10) && (temp_v1 != 4)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}
#endif

f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s32 func_00829D50(f32 r, DrawObjFull *obj, f32 *pos, Zone **out);

/* func_00829D50 at a point by the partner (by its action: where it stands, or ahead). */
#ifdef NON_MATCHING   /* the original branches for m (if/return 1 fold), the rest follows */
s32 func_00829B70(DrawObjFull *obj, Zone **a) {
    s32 r;
    f32 v[3];
    u8 m;

    m = obj->unk54F != 0x1A ? 1 : 0;
    switch (m) {
    case 0:
        v[0] = obj->unk38[0];
        v[1] = obj->unk38[1];
        v[2] = obj->unk38[2];
        r = func_00829D50(50.0f, obj, v, a);
        break;
    case 1:
        v[0] = obj->unk38[0] + (46.0f + obj->unk1B4[0]) * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + (46.0f + obj->unk1B4[0]) * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        r = func_00829D50(50.0f, obj, v, a);
        break;
    case 2:
        v[0] = obj->unk38[0] + 46.0f * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + 46.0f * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        break;
    case 3:
        v[0] = obj->unk38[0] + obj->unk1B4[0] * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + obj->unk1B4[0] * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        r = func_00829D50(60.0f, obj, v, a);
        break;
    }
    return r;
}
#endif

s32 func_00340DB0(Zone *z, s32 *p, s32 n, f32 r);
s32 func_00340940(Zone *z, s32 *p, s32 n);

/* The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose
   top is near pos's height, into out by priority (unk32); how many. */
#ifdef NON_MATCHING   /* the original keeps &q[1] in s3 across the loop; registers shift */
s32 func_00829D50(f32 r, DrawObjFull *obj, f32 *pos, Zone **out) {
    s32 ok;
    Zone *z;
    s32 n = 0;
    s32 p[2];
    s32 q[2];
    f32 y;
    f32 top;
    s32 i;
    s32 j;
    Zone *a;
    Zone *b;

    z = D_0023BD90;
    p[0] = pos[0];
    p[1] = pos[2];
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
        } else if (z->unk3D != 0) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0x80:
            case 0x81:
                if (func_00340DB0(z, p, 4, r) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            case 0x85:
                q[0] = obj->unk38[0];
                q[1] = obj->unk38[2];
                if (func_00340940(z, q, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            default:
                if (func_00340940(z, p, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            }
            top = z->top;
            y = pos[1];
            ok = 0;
            if (!(top <= y)) {
                if (top <= 200.0f + y) {
                    ok = 1;
                }
            } else if (top < y) {
                if (!((f32)z->bottom < y)) {
                    ok = 1;
                }
            } else {
                ok = 1;
            }
            if (ok != 0) {
                out[n++] = z;
            }
            z = z->next;
        }
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n - 1; j++) {
            a = out[i];
            b = out[j];
            if (a->unk32 > b->unk32) {
                out[i] = b;
                out[j] = a;
            }
        }
    }
    return n;
}
#endif

/* Whether the partner is busy (in an action outside the free ones, held, or 0xBA0 & 0x200). */
#ifndef VERSION_F2
s32 func_00823B90(DrawObjFull *obj) {
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return 1;
    }
    if (obj->unkBA4 & 0x4030000) {
        return 1;
    }
    return (obj->unkBA0 & GAME(0x200, 0x400)) != 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00823B90(DrawObjFull *obj) {
    if ((obj->unk54F != 0x3B) && (obj->unk54F != 0x2F) && (obj->unk54F != 0x2E) && (obj->unk54F != 0x2D) && (obj->unk54F != 0x24) && (obj->unk54F != 0x23) && (obj->unk54F != 0x22) && (obj->unk54F != 0x21) && (obj->unk54F != 5) && (obj->unk54F != 3) && (obj->unk54F != 2) && (obj->unk54F != 1) && (obj->unk54F != 0)) {
        return 1;
    }
    if (obj->unkBA4 & 0x04030000) {
        return 1;
    }
    return (obj->unkBA0 & 0x400) != 0;
}
#endif



/* The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state
   says. */
#ifdef NON_MATCHING   /* mode 1's m = 1 reuses the compare's register in the original; one delay slot */
s8 func_00825B80(DrawObjFull *obj, f32 *pos, s32 mode) {
    s32 m = 0;
    s8 r;

    if (mode != 2) {
        if (mode != 1) {
            if (obj->unk105B == 0) {
                if (func_00823B90(obj) != 0) {
                    m = 1;
                }
            } else {
                m = 1;
            }
        } else {
            m = 1;
        }
    } else {
        m = 2;
    }
    switch (m) {
    default:
        r = func_00827180(pos, obj->unk1E2 F2_ARG(0));
        if (r < 0) {
            r = func_00827190(pos, obj->unk1E2);
        }
        break;
    case 1:
        r = func_00827190(pos, obj->unk1E2);
        if (r < 0) {
            obj->unk100C = func_00827180(pos, obj->unk1E2 F2_ARG(0));
        }
        break;
    case 2:
        r = func_00827180(pos, obj->unk1E2 F2_ARG(0));
        break;
    }
    return r;
}
#endif

#ifdef NON_MATCHING   /* argument scheduling */
void func_00825DB0(DrawObjFull *obj, s8 v) {
    u8 b[4];

    b[0] = v;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    func_0064FB70(0, obj->kind, b, -1);
}
#endif

void func_0082C640(DrawObjFull *obj);
void func_0082BE00(DrawObjFull *obj);
void func_00637240(DrawObjFull *obj, u8 a);
void func_006CCDA0(DrawObjFull *obj);

/* A partner entering (in our scenario's room) or leaving the room; mode 1 also resets its AI
   (func_006CCDA0). */
void func_00822150(DrawObjFull *obj, s32 mode) {
    u8 old = obj->unk105B;

    if (obj->unk1E2 != D_00306590.unk1C) {
        obj->unk105B = 1;
        if (old == 0) {
            FIELD(obj, s32, 0x1060) = 0x1C2;
            if (!(obj->unkBA0 & GAME(0x20, 0x40))) {
                func_0082C640(obj);
            }
            func_0082BE00(obj);
        }
    } else {
        obj->unk105B = 0;
        if (old == 1) {
            if (mode == 0) {
                if (!(obj->unkBA0 & GAME(0x20, 0x40))) {
                    func_0082C640(obj);
                }
                func_00637240(obj, obj->unk54F);
            } else {
                func_0082A6A0(obj, old);
            }
        }
    }
    if (mode == 1) {
        func_006CCDA0(obj);
        if (FIELD(obj, s8, 0x105A) == 1) {
            func_0082A690(obj, 0);
        }
    }
    obj->unk1064 = 1;
    obj->unk103A = 0;
    obj->unkBD0 = 0;
    obj->unkBA0 &= GAME(0xDBD7FFFF, 0xD7FFE7FF);
    obj->unk548 &= ~1;
    obj->unkB90 = 0.0f;
    obj->unk520 = 0;
}

extern ItemSlot D_003967D0[];
extern f32 D_006E6EE4[];        /* the share of the maximum health below which danger means healing */

/* Which item the partner obj (a medic, 7) would use on player: its own healing item (slot 0x1C,
   item 0x131) when the player is in danger with health under that share; with the player's
   0xBA0 bit 0 set, the first of slots 0xA-0x12 holding item 0x12D. 1 with *item set, or 0. */
#ifndef VERSION_F2
s8 func_00835C50(DrawObjFull *obj, DrawObjFull *player, u8 *item, u16 id) {
    u8 *slots;
    f32 lim;
    u8 k;
    s32 i;
    u8 sel;

    if (obj->unkB98 != 7) {
        return 0;
    }
    slots = obj->unkC88;
    lim = player->unk546 * D_006E6EE4[0] / 100.0f;
    if (!(player->unkBA0 & 8) && player->unkB9B == 2 && player->unk544 > 0 &&
        player->unk544 < lim) {
        k = slots[0x1C];
        if (k != 0 && D_003967D0[k].active != 0 && D_003967D0[k].unk6 == 0x131) {
            *item = k;
            return 1;
        }
    }
    if (player->unkBA0 & 1) {
        sel = 0;
        for (i = 0; i < 9; i++) {
            k = slots[0xA + i];
            if (k != 0 && D_003967D0[k].active != 0 && D_003967D0[k].unk6 == 0x12D) {
                sel = k;
                break;
            }
        }
        if (sel != 0 && D_003967D0[sel].unk6 == 0x12D) {
            *item = sel;
            return 1;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00835C50(DrawObjFull *obj, DrawObjFull *player, u8 *item, u16 id) {
    ItemSlot *temp_a4;
    s32 temp_a0;
    s32 var_a6;
    s32 var_v1;
    u8 temp_a3_2;

    u8 var_a5;

    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    if (FIELD(obj, u16, 0x10BA) & 0x100) {
        return 0;
    }
    if (obj->unkB98 != 7) {
        return 0;
    }
    if (!(player->unkBA0 & 8)) {
        var_v1 = player->unkBA0 & 1;
        if (player->unkB9B == 2) {
            if ((player->unk544 > 0) && ((f32)player->unk544 < (((f32)player->unk546 * *D_006E6EE4) / 100.0f))) {
                if ((obj->unkC88[0x1C] != 0) && (D_003967D0[obj->unkC88[0x1C]].active != 0) && (*D_003967D6[obj->unkC88[0x1C]] == 0x131)) {
                    *item = obj->unkC88[0x1C];
                    return 1;
                }
            }
            goto block_14;
        }
        goto block_15;
    }
block_14:
    var_v1 = player->unkBA0 & 1;
block_15:
    if (var_v1 != 0) {
        var_a5 = 0;
        var_a6 = 0;
loop_22:
        if (var_a6 < 9) {
            temp_a3_2 = FIELD(&obj->unkC88[var_a6], u8, 0xA);
            if ((temp_a3_2 != 0) && (temp_a4 = &D_003967D0[temp_a3_2], (temp_a4->active != 0)) && (temp_a4->unk6 == 0x12D)) {
                var_a5 = temp_a3_2;
            } else {
                var_a6 += 1;
                goto loop_22;
            }
        }
        temp_a0 = var_a5 & 0xFF;
        if (temp_a0 != 0) {
            if (*D_003967D6[temp_a0] == 0x12D) {
                *item = var_a5;
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}
#endif

/* Empty. */
void func_00825DA0(void) {
}

/* An empty thinking step. */
void func_0082A720(DrawObjFull *obj) {
}

extern s8 D_0023B908[8];        /* per character: the chance (in 100) to do as asked */
extern s8 D_0023B910[8];        /* to come along when our player's room is another */

extern f32 D_00239E34;          /* 1.3 */
extern f32 D_00239D80;          /* 0.7 */

/* Whether partner obj agrees to what our player asked (a 0): likelier when the player is in
   danger, less when it is itself. a 1: to a request that would take it from where it is, not
   in the room it last refused in (kept in unk107C) or with enemies in view. */
s32 func_00822EC0(DrawObjFull *obj, DrawObjFull *player, s32 a) {
    f32 c;
    s32 n;
    s32 yes;
    s32 r;
    s32 stay;

#ifdef PLATFORM_PC   /* always, but for standing still among enemies */
    if (pc_improved(PC_PARTNERS)) {
        return a == 0 || obj->unk107E == 0;
    }
#endif
    if (a == 0) {
        c = D_0023B908[obj->unkB98];
        if (player->unk1077) {
            c *= D_00239E34;
        }
        if (obj->unk1077) {
            c *= D_00239D80;
        }
        n = c;
        if (n >= 100) {
            return 1;
        }
        if (c <= 0.0f) {
            return 0;
        }
        r = func_001ADEF0(1) & 0xFFFF;
        if (r == 0) {
            return 0;
        }
        if (n < r % 100) {
            return 0;
        }
        return 1;
    }
    stay = 0;
    if (obj->unk1E2 == obj->unk107C) {
        stay = 1;
    } else if (obj->unk107E) {
        stay = 1;
    }
    if (stay) {
        return 0;
    }
    c = D_0023B910[obj->unkB98];
    n = c;
    yes = 0;
    if (n >= 100) {
        yes = 1;
    } else if (c <= 0.0f) {
        yes = 0;
    } else {
        r = func_001ADEF0(1) & 0xFFFF;
        if (r != 0 && r % 100 <= n) {
            yes = 1;
        }
    }
    if (yes) {
        return 1;
    }
    obj->unk107C = obj->unk1E2;
    return 0;
}

void *func_00826130(s32 a, s32 b);

/* Entry (a, b) is now c (0 to 3); the partners think again. */
void func_00826420(s32 a, s32 b, s32 c);
#ifdef NON_MATCHING   /* ours keeps c in another register */
#ifndef VERSION_F2
void func_00826420(s32 a, s32 b, s32 c) {
    s32 i;
    DrawObjFull *o;

    if (c < 4) {
        *(s32 *)((u8 *)func_00826130(a, b) + 8) = c;
        for (i = 0; i < 8; i++) {
            o = &D_00476DD0[i];
            if (o->active != 0 && FIELD(o, u8, 0xFF0) != 0) {
                func_00823340(o, 0);
                func_0082A690(o, 0);
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00826420(s32 a, s32 b, s32 c) {
    DrawObjFull *temp_s1;
    s32 var_a0;

    s32 var_s0;

    if (c < 4) {
        FIELD(func_00826130(a, b), s32, 8) = c;
        var_s0 = 0;
        var_a0 = 0 * 0x10;
        do {
            temp_s1 = (DrawObjFull *)((u8 *)D_00476DD0 + ((var_a0 + var_s0) << 8));
            if ((temp_s1->active != 0) && (temp_s1->isNpc != 0)) {
                func_00823340(temp_s1, 0);
                func_0082A690(temp_s1, 0);
            }
            var_s0 += 1;
            var_a0 = var_s0 * 0x10;
        } while (var_s0 < 8);
    }
}
#endif
#endif

/* A partner's thinking starts over, at the place it waits at. */
void func_0082BE00(DrawObjFull *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unk1008[i] = 0;
    }
    FIELD(obj, u8, 0x103A) = 0;
    if (!(obj->unkBA0 & GAME(0x20, 0x40))) {
        func_00827130(obj->unk38, obj->unk1E2, obj->unk100C);
    }
}

/* The hand's button action by how the way goes on (climbing, crawling, ...). */
void func_0082C150(DrawObjFull *obj) {
    if (obj->unkFF8 != 2) {
        obj->unk54F = 0;
        return;
    }
    switch (FIELD(obj, u8, 0x1054)) {
    default:
        if (FIELD(obj, s8, 0xFF2) == 0) {
            obj->unk54F = 1;
        } else {
            obj->unk54F = 3;
        }
        break;
    case 1:
    case 2:
    case 8:
    case 9:
        obj->unk54F = 0x1A;
        break;
    case 6:
    case 7:
        obj->unk54F = 0x27;
        break;
    case 0xD:
        obj->unk54F = 0x31;
        break;
    }
}

ret_s8 func_008333F0(DrawObjFull *obj, u8 kind, u8 *out);

/* An item lying within 50 of the place it waits at, no more than 20 above or 180 below: 0x1090
   its kind, 0x1095 what func_008333F0 makes of it. */
#ifdef NON_MATCHING   /* ours keeps an address for 0x1095, the original ones for the parts of the points */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
void func_0082C330(DrawObjFull *obj) {
    Vec3 to;
    Vec3 at;
    f32 p[3];
    ItemSlot *e = D_003967D0;
    f32 d;
    s32 i;

    func_00827130(&to.x, obj->unk1E2, obj->unk100C);
    at = to;
    at.y = 0.0f;
    FIELD(obj, u8, 0x1095) = 0;
    for (i = 0; i < 0x100; i++, e++) {
        if (FIELD(e, s8, 0) != 0 && FIELD(e, u8, 1) == obj->unk1E2 && (FIELD(e, s32, 0x18) & 1)
            && FIELD(e, u16, 0x28) == 0) {
            *(Vec3 *)p = *(Vec3 *)((u8 *)e + 8);
            p[1] = 0.0f;
            if (func_001916E0(p, &at.x) <= 50.0f) {
                d = 20.0f + (to.y - FIELD(e, f32, 0xC));
                if (d <= 200.0f && !(d < 0.0f)) {
                    obj->unk1090 = FIELD(e, u8, 2);
                    FIELD(obj, u8, 0x1095) = func_008333F0(obj, FIELD(obj, u8, 0x1090), (u8 *)obj + 0x1094);
                    break;
                }
            }
        }
    }
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082C330(DrawObjFull *obj) {
    u8 frame[0x90];
    Vec3 v;
    ItemSlot *var_s2;
    f32 temp_f1;

    s32 var_s3;

    var_s2 = D_003967D0;
    func_00827130(&v.x, (s32)obj->unk1E2, (s32)obj->unk100C);
    var_s3 = 0;
    FIELD((frame + 0x70), s64, 0) = (s64)FIELD(&v.x, s64, 0);
    FIELD((frame + 0x70), f32, 8) = (f32)FIELD(&v.x, f32, 8);
    FIELD(frame, s32, 0x74) = 0;
    obj->unk1095 = 0;
loop_10:
    if (var_s3 >= 0x100) {
        return;
    }
    if ((var_s2->active != 0) && ((u8)var_s2->unk1 == obj->unk1E2) && (var_s2->flags & 1) && ((u16)var_s2->owner == 0)) {
        FIELD((frame + 0x60), f32, 0) = var_s2->pos[0];
        FIELD((frame + 0x60), f32, 4) = (f32)var_s2->pos[1];
        FIELD((frame + 0x60), f32, 8) = (f32)var_s2->pos[2];
        FIELD(frame, s32, 0x64) = 0;
        if (func_001916E0((const f32 *)(frame + 0x70), (const f32 *)(frame + 0x60)) <= 50.0f) {
            temp_f1 = 20.0f + (v.y - var_s2->pos[1]);
            if ((temp_f1 <= 200.0f) && !(temp_f1 < 0.0f)) {
                obj->unk1090 = var_s2->index;
                obj->unk1095 = func_008333F0(obj, obj->unk1090, &obj->unk1094);
                return;
            }
        }
    }
    var_s3 += 1;
    var_s2 = (ItemSlot *)((u8 *)var_s2 + 0x3C);
    goto loop_10;
}
#endif
#endif

/* Players: always; a partner: when its hand is empty and 0x103B is 6. */
s32 func_008330E0(DrawObjFull *o) {
    if (o->type != 0) {
        return 1;
    }
    if (o->unkC7C == 0 && FIELD(o, u8, 0x103B) == 6) {
        return 1;
    }
    return 0;
}

/* Is it busy? */
#ifndef VERSION_F2
s32 func_00833130(DrawObjFull *obj) {
    switch (obj->unk54F) {
    default:
        return 1;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (obj->unkBA4 & 0x30000) {
            return 1;
        }
        return (obj->unkBA0 & GAME(0x200, 0x400)) != 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00833130(DrawObjFull *obj) {
    if ((obj->unk54F != 5) && (obj->unk54F != 3) && (obj->unk54F != 2) && (obj->unk54F != 1) && (obj->unk54F != 0)) {
        return 1;
    }
    if (obj->unkBA4 & 0x30000) {
        return 1;
    }
    return (obj->unkBA0 & 0x400) != 0;
}
#endif

s32 func_005C1430(DrawObjFull *obj, u8 slot);
void func_005C15E0(DrawObjFull *p);
void func_0034B7D0(s32 a, s32 b, s32 c);
s8 func_00582F40(u8 ia, u8 ib);
extern u16 D_003967F8[][0x1E];  /* by item slot: whose it is (from 1) */
extern u16 D_003967D6[][0x1E];  /* its thing */

/* The one who keeps nothing back (character 6) takes item from whose it is. */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_008344E0(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    DrawObjFull *p;
    u16 who;

    if (obj->unkB98 != 6) {
        return 0;
    }
    who = D_003967F8[item][0];
    if (func_00581230(item, obj->kind) == 1) {
        r = 1;
        func_005C1AC0(obj, item);
        if (who != 0) {
            p = &D_00476DD0[who - 1];
            func_005C1430(p, item);
            func_005C15E0(p);
            obj->unkD92 |= 1;
            FIELD(obj, u8, 0xDA2) = item;
            FIELD(obj, u8, 0xDA3) = who;
            if (func_001AF540(p) == 1) {
                D_0038968E[0]++;
                func_0034B7D0(0xA, D_003967D6[item][0], obj->unkB98);
            }
            r = 1;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_008344E0(DrawObjFull *obj, u8 item, u8 at) {
    DrawObjFull *temp_s2;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_s2;

    u16 temp_s1;

    var_s2 = 0;
    if (obj->unkB98 != 6) {
        return 0;
    }
    temp_a0 = item & 0xFF;
    temp_s1 = FIELD(D_003967F8[temp_a0], u16, 0);
    if (((s8)(func_00581230(item, (u16)obj->kind))) == 1) {
        func_005C1AC0(obj, item);
        temp_v0 = temp_s1 & 0xFFFF;
        var_s2 = 1;
        if (temp_v0 != 0) {
            temp_s2 = &D_00476DD0[temp_v0 - 1];
            func_005C1430(temp_s2, item);
            func_005C15E0(temp_s2);
            obj->unkD92 |= 1;
            obj->unkDA2 = item;
            obj->unkDA3 = (u8)temp_s1;
            if (func_001AF540(temp_s2) == 1) {
                *D_0038968E += 1;
                func_0034B7D0(0xA, (s32) *D_003967D6[temp_a0], (((obj->unkB98 & 0xF) << 0xC) | (obj->unkBB4 & 0xFFF)) & 0xFFFF);
            }
            var_s2 = 1;
        }
    }
    return var_s2;
}
#endif
#endif

/* Combines item with its own at (4: 0xD92). */
#ifndef VERSION_F2
s32 func_00834630(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    DrawObjFull *p;
    u16 who;
    s8 did;

    if (at == 0) {
        return 0;
    }
    who = D_003967F8[item][0];
    did = func_00582F40(at, item);
    if (did != 0) {
        if (did == 2) {
            if (who > 0) {
                p = &D_00476DD0[who - 1];
                func_005C1430(p, item);
                func_005C15E0(p);
                if (func_001AF540(p) == 1) {
                    D_0038968E[0]++;
                    func_0034B7D0(0xA, D_003967D6[item][0], obj->unkB98);
                }
            }
        }
        obj->unkD92 |= 0x100;
        r = 1;
        FIELD(obj, u8, 0xDA2) = item;
        FIELD(obj, u8, 0xDA3) = at;
        FIELD(obj, u8, 0xDA4) = who;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00834630(DrawObjFull *obj, u8 item, u8 at) {
    DrawObjFull *temp_s2;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s2;
    s64 temp_v1;

    u16 temp_s1;

    var_s2 = 0;
    if (!(at & 0xFF)) {
        return 0;
    }
    temp_a2 = item & 0xFF;
    temp_s1 = FIELD(D_003967F8[temp_a2], u16, 0);
    temp_v1 = (s8)(func_00582F40(at, item));
    if (temp_v1 != 0) {
        temp_v0 = temp_s1 & 0xFFFF;
        if ((temp_v1 == 2) && (temp_v0 > 0)) {
            temp_s2 = &D_00476DD0[temp_v0 - 1];
            func_005C1430(temp_s2, item);
            func_005C15E0(temp_s2);
            if (func_001AF540(temp_s2) == 1) {
                *D_0038968E += 1;
                func_0034B7D0(0xA, (s32) *D_003967D6[temp_a2], (((obj->unkB98 & 0xF) << 0xC) | (obj->unkBB4 & 0xFFF)) & 0xFFFF);
            }
        }
        var_s2 = 1;
        obj->unkD92 |= 0x100;
        obj->unkDA2 = item;
        obj->unkDA3 = at;
        obj->unkDA4 = (u8)temp_s1;
    }
    return var_s2;
}
#endif

s32 func_00836BD0(DrawObjFull *obj, u8 *slots F2_SLOTS);

/* How many of slot's kind (its rounds, or the same) its other slots hold. */
#ifndef VERSION_F2
s16 func_008363A0(DrawObjFull *obj, u8 slot) {
    u8 slots[8];
    s32 i;
    s32 n;
    s16 sum = 0;
    s16 k;

    n = func_00836BD0(obj, slots SLOTS8);
    for (i = 0; i < n; i++) {
        if (slots[i] != 0 && slots[i] != slot) {
            k = func_00583880(slot, slots[i]);
            if (k == 1 || k == 0xC) {
                sum += D_003967D0[slots[i]].unk24;
            }
        }
    }
    return sum;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s16 func_008363A0(DrawObjFull *obj, u8 slot) {
    u8 frame[0x80];
    s32 temp_s3;
    s32 var_s4;
    s64 temp_v1;
    s64 var_s2;
    u8 temp_a1;

    u8 *temp_v0;

    var_s2 = 0;
    temp_s3 = func_00836BD0(obj, (frame + 0x78), 8);
    var_s4 = 0;
loop_7:
    temp_v0 = (u8 *)(var_s4 + (s32)frame);
    if (var_s4 < temp_s3) {
        temp_a1 = FIELD(temp_v0, u8, 0x78);
        if ((temp_a1 != 0) && (temp_a1 != (slot & 0xFF)) && ((temp_v1 = (s16)(func_00583880(slot, temp_a1)), (temp_v1 == 1)) || (temp_v1 == 0xC))) {
            var_s2 = (s16)((var_s2 + D_003967D0[FIELD(temp_v0, u8, 0x78)].unk24));
        }
        var_s4 += 1;
        goto loop_7;
    }
    return (s16)var_s2;
}
#endif

void func_00820940(s16 to, void *msg, s32 kind, s32 a3);

/* Tells player to where we are (message 2, 0x18). */
void func_00821F40(s32 to);
#ifdef NON_MATCHING   /* registers */
void func_00821F40(s32 to) {
    typedef struct {
        u8 head[4];
        Vec3 pos;           /* 0x4 */
        s16 turn;           /* 0x10 */
        s16 to;             /* 0x12 */
        s16 from;           /* 0x14 */
    } PosMsg;
    PosMsg m;
    u8 me = D_0048BF60.unk1D;
    DrawObjFull *o = &D_00476DD0[me];

    m.head[1] = 0x18;
    m.head[2] = 0;
    m.head[0] = 2;
    m.head[3] = 2;
    m.pos = *(Vec3 *)o->unk38;
    m.turn = o->unk92;
    m.to = to;
    m.from = me;
    func_00820940(7, &m, 0, 1);
}
#endif

/* It came: that player's place. */
void func_00821FE0(u8 *m, u8 from);
#ifdef NON_MATCHING   /* who read again each time */
void func_00821FE0(u8 *m, u8 from) {
    extern u8 D_0084E074[];
    s16 who = *(s16 *)(m + 0x14);

    if (*(s16 *)(m + 0x12) == D_0048BF60.unk1D) {
        *(Vec3 *)D_00476DD0[who].unk38 = *(Vec3 *)(m + 4);
        D_00476DD0[who].unk92 = *(s16 *)(m + 0x10);
        D_0084E074[*(s16 *)(m + 0x14)] = 0;
        ((u8 *)&D_00476DD0[*(s16 *)(m + 0x14)])[1] |= 0x80;
    }
}
#endif

/* The partner comes for the item our player holds out (its status 0x15): to within 80, then takes it
   if it wants it and has room (func_008333F0, func_00823B90), or shakes its head. It gives up after
   300 frames, or when the item is put away. */
s32 func_00824FA0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
s32 func_00824FA0(DrawObjFull *obj) {
    s32 done = 0;
    DrawObjFull *p = D_00476DD0;
    f32 dist = D_00386110[obj->kind][p->kind].dist;
    Vec3 pos;

    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 300;
        obj->unk1080 = 2;
        if (dist <= 80.0f) {
            obj->unkFFC[0]++;
            goto there;
        }
        obj->unkFFC[0]++;
        pos = *(Vec3 *)p->unk38;
        if (func_00826850(obj, &pos.x, p->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        break;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
            return 0;
        }
        if (dist <= 80.0f || (obj->unk105A == 1 && obj->unkFF8 == 0)) {
there:
            if (p->unk54F == 0x15) {
                obj->unk1095 = func_008333F0(obj, obj->unk1090, &obj->unk1094);
                if (obj->unk1095 != 0) {
                    if (func_00823B90(obj) == 0) {
                        obj->unkFFC[0]++;
                        func_0082A690(obj, 8);
                    }
                } else {
                    obj->unkFFC[0] = 4;
                    obj->unk1000[0] = 15;
                    func_0082A690(obj, 0);
                }
            }
        }
        if (p->unk54F != 0x15) {
            done = 1;
        }
        break;
    case 2:
        if (obj->unk54F != 9) {
            break;
        }
        obj->unkFFC[0]++;
    case 3:
        if (obj->unk54F != 9 && obj->unkFF8 == 0) {
            obj->unk1096 = 15;
            done = 1;
            if (func_00823780(obj) != 0) {
                return 1;
            }
        }
        break;
    case 4:
        break;
    }
    if (func_00823980(obj, 0x99E) != 0) {
        done = 1;
    }
    if (obj->unk1000[0] == 0) {
        done = 1;
    } else {
        obj->unk1000[0]--;
    }
    if (p->unk1E2 != obj->unk1E2) {
        done = 1;
    }
    if (done != 0) {
        if (obj->unk1080 != 2) {
            obj->unk1080 = 2;
        }
        func_0082A690(obj, 0);
        func_00823340(obj, 0);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00824FA0(DrawObjFull *obj) {
    u8 frame[0x60];
    f32 temp_f20;
    s32 var_s1;
    s8 temp_v1;

    u8 temp_a2;

    var_s1 = 0;
    temp_a2 = obj->unkFFC[0];
    temp_f20 = D_00386110[obj->kind][D_00476DD0->kind].dist;
    switch (temp_a2) {
    case 0:
        obj->unk1000[0] = 0x12C;
        FIELD(obj, u8, 0x10A0) = 2;
        if (temp_f20 <= 80.0f) {
            obj->unkFFC[0] += 1;
block_16:
            if (D_00476DD0->unk54F == 0x15) {
                obj->unk1095 = func_008333F0(obj, obj->unk1090, &obj->unk1094);
                if (obj->unk1095 != 0) {
                    if (func_00823B90(obj) == 0) {
                        obj->unkFFC[0] += 1;
                        func_0082A690(obj, 8);
                    }
                } else {
                    obj->unkFFC[0] = 4;
                    obj->unk1000[0] = 0xF;
                    func_0082A690(obj, 0);
                }
            }
            if (D_00476DD0->unk54F != 0x15) {
                var_s1 = 1;
            }
            goto block_29;
        }
        obj->unkFFC[0] += 1;
        FIELD((frame + 0x50), f32, 0) = D_00476DD0->unk38[0];
        FIELD((frame + 0x50), f32, 4) = (f32)D_00476DD0->unk38[1];
        FIELD((frame + 0x50), f32, 8) = (f32)D_00476DD0->unk38[2];
        if (func_00826850(obj, (f32 *)(frame + 0x50), (s32)D_00476DD0->unk1E2) == -1) {
            func_00823340(obj, 0);
        } else {
            func_0082A690(obj, 2);
        default:
block_29:
            if (func_00823980(obj, 0x99E) != 0) {
                var_s1 = 1;
            }
            if (obj->unk1000[0] == 0) {
                var_s1 = 1;
            } else {
                obj->unk1000[0]--;
            }
            if (D_00476DD0->unk1E2 != obj->unk1E2) {
                var_s1 = 1;
            }
            if (var_s1 != 0) {
                if (FIELD(obj, u8, 0x10A0) != 2) {
                    FIELD(obj, u8, 0x10A0) = 2;
                }
                func_0082A690(obj, 0);
                func_00823340(obj, 0);
            }
        }
        return 0;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        temp_v1 = obj->unk105A;
        if (temp_v1 < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
        } else {
            if ((temp_f20 <= 80.0f) || ((temp_v1 == 1) && (obj->unkFF8 == 0))) {
                goto block_16;
            }
            if (D_00476DD0->unk54F != 0x15) {
                var_s1 = 1;
            }
            goto block_29;
        }

        return 0;
    case 2:
        if (obj->unk54F == 9) {
            obj->unkFFC[0] = temp_a2 + 1;
        case 3:
            if ((obj->unk54F != 9) && (obj->unkFF8 == 0)) {
                obj->unk1096 = 0xF;
                var_s1 = 1;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
            }
            goto block_29;
        }
        goto block_29;
    }
}
#endif
#endif

/* The partner comes to help our player (unkFFC[3]: 0 it is down, 1 it hides or is held, 2 it hands
   something over) for as long as that lasts, and stays by it. */
s32 func_00824C90(DrawObjFull *obj);
#ifdef NON_MATCHING   /* registers */
s32 func_00824C90(DrawObjFull *obj) {
    DrawObjFull *p = D_00476DD0;
    f32 dist = D_00386110[obj->kind][p->kind].dist;
    s32 over = 0;
    f32 near;
    s8 place;
    Vec3 pos;

    switch (obj->unkFFC[3]) {
    default:
        if (!(p->unkBA0 & 8)) {
            over = 1;
        }
        near = 80.0f;
        break;
    case 1:
        if (p->unk54F != 0x30 || !(p->unkBA4 & 0x1000000)) {
            over = 1;
        }
        near = 80.0f;
        break;
    case 2:
        if (p->unk54F != 0x25) {
            over = 1;
        }
        near = 100.0f;
        break;
    }
    if (obj->unk1E2 != p->unk1E2) {
        over = 1;
    }
    if (over != 0) {
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
        return 0;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        if (dist <= near) {
            obj->unkFFC[0] = 3;
            func_0082A690(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
            break;
        }
        obj->unkFFC[0]++;
        pos = *(Vec3 *)p->unk38;
        if (obj->unkFFC[3] != 0) {
            place = func_00825B80(p, &pos.x, 1);
            if (place == -1) {
                func_00823340(obj, 0);
                return 0;
            }
            func_00827130(&pos.x, p->unk1E2, place);
        }
        if (func_00826850(obj, &pos.x, p->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        break;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
            return 0;
        }
        if (dist <= near) {
            obj->unkFFC[0]++;
            func_0082A690(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= near)) {
            obj->unkFFC[0] = 0;
        }
        break;
    }
    if (func_00823980(obj, 0x9BE) != 0) {
        func_0082A690(obj, 0);
        func_00823340(obj, 0);
    }
    return 0;
}
#endif

/* --- A partner in another room (unk105B): it goes from place to place at its usual pace, takes, uses
   and combines things, and is hurt now and then, but nothing of it is seen. --- */

extern u8 D_0048AEB0[];             /* per room: its variant */
extern f32 D_00839280[15][8];       /* by the way it moves and the character: its speed */
extern s8 D_0023B978[];             /* by unk10A8: how much it gets hurt */

/* The rooms' dangers, by scenario (id -1 ends it), then by room and variant (room 0xFF ends it). */
typedef struct {
    u8 room;
    u8 variant;
    u8 level[4];        /* by difficulty (the first is the easiest) */
} RoomDanger;
typedef struct {
    s32 id;
    RoomDanger *rooms;
} ScenarioDanger;
extern ScenarioDanger D_008391A0[];

s16 func_005C1240(DrawObjFull *obj);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00583140(u8 a, u8 b, s16 n);
void *func_005813A0(u8 i);
s8 func_0062E5B0(DrawObjFull *obj, s32 n, s8 how);
void func_006391E0(DrawObjFull *p);
void func_006C6170(DrawObjFull *obj, u16 room, u8 id, u8 how);
s32 func_00829310(DrawObjFull *obj, SglLink *l);
s32 func_00829830(DrawObjFull *obj, s32 go);

/* Nothing to do: thinks again. */
void func_0082BEB0(DrawObjFull *obj) {
    func_0082A690(obj, 0);
}

/* Takes the item it wants (unk1090) to unk1094. */
void func_0082C210(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft */
void func_0082C210(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        func_008340C0(obj, *(u8 *)&obj->unk1090, obj->unk1094, obj->unk1095);
        break;
    case 1:
        func_0082A690(obj, 0);
        break;
    }
}
#endif

void func_008358D0(DrawObjFull *obj, u8 item);
void func_0082C270(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        func_008358D0(obj, *(u8 *)&obj->unk1090);
        break;
    case 1:
        func_0082A690(obj, 0);
        break;
    }
}

s32 func_00835BD0(DrawObjFull *obj, u8 item);
#ifndef VERSION_F2
void func_0082C2D0(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        func_00835BD0(obj, *(u8 *)&obj->unk1090);
        break;
    case 1:
        func_0082A690(obj, 0);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082C2D0(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        func_00835BD0(obj, obj->unk1094);
        break;
    case 1:
        func_0082A690(obj, 0);
        break;
    }
}
#endif

/* How dangerous room (as variant) of the scenario is. */
u8 func_00825D10(s32 scenario, u8 room, u8 variant, u8 level);
#ifdef NON_MATCHING   /* first draft */
u8 func_00825D10(s32 scenario, u8 room, u8 variant, u8 level) {
    RoomDanger *r = NULL;
    ScenarioDanger *s;

    for (s = D_008391A0; s->id != -1; s++) {
        if (s->id == scenario) {
            r = s->rooms;
            break;
        }
    }
    if (r == NULL) {
        return 0;
    }
    for (; r->room != 0xFF; r++) {
        if (r->room == room && r->variant == variant) {
            return ((u8 *)r + level)[2];
        }
    }
    return 0;
}
#endif

/* Fires what it holds n times (or until it can't): 1 if it did. */
#ifndef VERSION_F2
s8 func_00835DE0(DrawObjFull *obj, s32 n) {
    s8 r = 0;
    s32 k;
    s32 i;

    if (obj->unkC7C == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        k = (s8)func_00581A00(obj->unkC7C, obj);
        switch (k) {
        case 0:
            break;
        case 1:
            r = 1;
            break;
        case 2:
            r = 1;
            func_005C13D0(obj, obj->unkC7C);
            obj->unkC7C = 0;
            obj->unkCA8 = func_005C1240(obj);
            func_005C15E0(obj);
            break;
        case 3:
            r = 1;
            break;
        }
        if ((s8)k != 1) {
            break;
        }
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00835DE0(DrawObjFull *obj, s32 n) {
    s32 var_s0;
    s64 temp_s1;
    s64 var_s2;
    s64 var_v0;

    s64 var_v1;

    var_s2 = 0;
    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    var_s0 = 0;
    if (obj->unkC7C == 0) {
        return 0;
    }
loop_17:
    if (var_s0 >= n) {
        var_v0 = var_s2;
    } else {
        temp_s1 = (s8)(func_00581A00(obj->unkC7C, obj));
        switch (temp_s1) {
        default:
            var_v1 = (s64)temp_s1 << 0x38;
            if (temp_s1 != 0) {
block_14:
                var_v1 = (s64)temp_s1 << 0x38;
            }
            break;
        case 1:
            var_s2 = (s8)(1);
            goto block_14;
        case 2:
            var_s2 = 1;
            func_005C13D0(obj, obj->unkC7C);
            obj->unkC7C = 0;
            obj->unkCA8 = func_005C1240(obj);
            func_005C15E0(obj);
            goto block_14;
        case 3:
            var_s2 = 1;
            if (D_003967D0[obj->unkC7C].unk6 == 0x1C2) {
                func_00581560(obj->unkC7C);
                obj->unkC7C = 0;
                obj->unkCA8 = func_005C1240(obj);
                func_005C15E0(obj);
            }
            goto block_14;
        }
        var_v0 = var_s2;
        if ((var_v1 >> 0x38) == 1) {
            var_s0 += 1;
            goto loop_17;
        }
    }
    return (s8)var_v0;
}
#endif

/* Puts away what it holds and takes item (0: nothing) in hand. */
#ifndef VERSION_F2
void func_008358D0(DrawObjFull *obj, u8 item) {
    u8 old = obj->unkC7C;
    s32 who;

    obj->unkC7F = item;
    if (obj->unkC7C != 0) {
        func_00581560(obj->unkC7C);
        obj->unkC7C = 0;
        obj->unkCA8 = 0;
    }
    if (item != 0 && old != item) {
        obj->unkC7C = obj->unkC7F;
        if (obj->type == 0) {
            who = obj->kind + 1;
        } else {
            who = obj->unkBB4 + 5;
        }
        D_003967F8[obj->unkC7C][0] = who;
        func_005813A0(obj->unkC7C);
        obj->unkCA8 = func_005C1240(obj);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_008358D0(DrawObjFull *obj, u8 item) {
    s16 var_a1;
    s32 temp_a0_2;

    u8 temp_s1;

    temp_s1 = obj->unkC7C;
    if (!(obj->unkBA4 & 0x02000000)) {
        obj->unkC7F = item;
        if (obj->unkC7C != 0) {
            func_00581560(obj->unkC7C);
            obj->unkC7C = 0;
            obj->unkCA8 = 0;
        }
        temp_a0_2 = item & 0xFF;
        if ((temp_a0_2 != 0) && ((temp_s1 & 0xFF) != temp_a0_2)) {
            obj->unkC7C = obj->unkC7F;
            if (obj->type == 0) {
                var_a1 = obj->kind + 1;
            } else {
                var_a1 = obj->unkBB4 + 5;
            }
            FIELD(D_003967F8[obj->unkC7C], s16, 0) = var_a1;
            func_005813A0(obj->unkC7C);
            obj->unkCA8 = func_005C1240(obj);
        }
    }
}
#endif

/* Loads what it holds with item: whether it could. */
#ifndef VERSION_F2
s32 func_00835BD0(DrawObjFull *obj, u8 item) {
    s8 r;

    if (obj->unkC7C == 0 || item == 0) {
        return 0;
    }
    r = func_00583140(obj->unkC7C, item, 0xFF);
    if (r == 3) {
        func_005C1430(obj, item);
    }
    return r != 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00835BD0(DrawObjFull *obj, u8 item) {
    s64 temp_s2;

    if (obj->unkBA4 & 0x02000000) {
        return 0;
    }
    if (obj->unkC7C != 0) {
        if (!(item & 0xFF)) {
            return 0;
        }
        temp_s2 = (s8)(func_00583140(obj->unkC7C, item, 0xFF));
        if (temp_s2 == 3) {
            func_005C1430(obj, item);
        }
        return temp_s2 != 0;
    }
    return 0;
}
#endif

/* The link that leads on from place of room (as variant) for this partner. */
SglLink *func_008293C0(DrawObjFull *obj, s32 room, s32 variant, s32 place) {
    s32 i;
    SglLink *l = D_0084E2A0.links;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place && func_00829310(obj, l) == 1) {
            return l;
        }
    }
    return NULL;
}

/* Past the crawl space (kind 12) that place of room leads to: the place at its end (-1: none). */
s32 func_00829550(DrawObjFull *obj, s32 room, s32 place);
#ifdef NON_MATCHING   /* first draft */
s32 func_00829550(DrawObjFull *obj, s32 room, s32 place) {
    SglPlace *base = D_0084E2B0[room].places;
    SglPlace *p = &base[place];
    s32 r = -1;
    s32 i;

    if (p->n <= 0 || p->next[0] == -1) {
        return -1;
    }
    p = &base[p->next[0]];
    if (p->n <= 0) {
        return r;
    }
    for (i = 0; i < p->n; i++) {
        if (*(u8 *)&p->kind[i] == 0xC) {
            r = p->next[i];
        }
    }
    return r;
}
#endif

/* The place it leaves this room from. */
s32 func_00829600(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft */
s32 func_00829600(DrawObjFull *obj) {
    if (obj->unk1E2 == obj->unk1058) {
        return obj->unk100D;
    }
    return D_0084E2A0.links[obj->unk10AA].place;
}
#endif

/* How one leaves room from place: the kind of the way that leads there (4, 5, 8, 9; 0xB for a crawl
   space), else by its switch: 4 a door, 5 a ladder, 8 / 9 a hole's ends. -1: one doesn't. */
s32 func_00829690(s32 room, s32 place);
#ifdef NON_MATCHING   /* first draft */
s32 func_00829690(s32 room, s32 place) {
    SglPlace *p = &D_0084E2B0[room].places[place];
    SglPlace *q;
    SglSwitch *w;
    s32 r = -1;
    s32 i;
    s32 j;

    if (p->n <= 0) {
        return r;
    }
    for (i = 0; i < p->n; i++) {
        if (r != -1) {
            break;
        }
        q = &D_0084E2B0[room].places[p->next[i]];
        for (j = 0; j < q->n; j++) {
            if (q->next[j] == place) {
                switch (*(u8 *)&q->kind[j]) {
                case 4:
                case 5:
                case 8:
                case 9:
                    r = q->kind[j];
                    break;
                case 0xB:
                case 0xC:
                    return 0xB;
                }
            }
        }
    }
    if (r == -1 && p->sw != -1) {
        w = &D_0084E2B0[room].sw[p->sw];
        switch (w->kind) {
        case 0:
            return 4;
        case 1:
            return 5;
        case 6:
            switch (w->id2) {
            case 4:
                return 8;
            case 5:
                return 9;
            }
            break;
        }
    }
    return r;
}
#endif

/* The room the partner's place leads to (-1: none, or it can't now); go 1: and it goes there. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00829830(DrawObjFull *obj, s32 go) {
    SglLink *l;
    s32 room;
    s32 id;
    s32 place;
    s32 how = 1;

    if (obj->unkBA0 & 8) {
        return -1;
    }
    if (obj->unkBA0 & GAME(0x80, 0x20)) {
        return -1;
    }
    switch (func_00829690(obj->unk1E2, func_00827190(obj->unk38, obj->unk1E2)) & 0xFF) {
    case 4:
        l = func_008293C0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->room2;
        id = l->way;
        place = l->place2;
        if (room == D_00306590.unk1C) {
            switch (func_00551C20((u16)id)) {
            case 0:
                break;
            case 2:
            case 3:
            case 5:
                return -1;
            case 1:
            case 4:
                how = 1;
                break;
            case 6:
                how = 5;
                break;
            }
        }
        break;
    case 5:
        l = func_008293C0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->room2;
        id = l->way;
        place = l->place2;
        how = 2;
        break;
    case 8:
        l = func_008293C0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        how = 4;
        room = l->room2;
        place = l->place2;
        id = l->way | 0x80;
        break;
    case 9:
        l = func_008293C0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->room2;
        id = l->way;
        place = l->place2;
        how = 4;
        break;
    case 0xB:
        l = func_008293C0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], func_00829600(obj));
        if (l == NULL) {
            return -1;
        }
        room = l->room2;
        id = l->way;
        place = func_00829550(obj, room, l->place2);
        how = 6;
        break;
    default:
        return -1;
    }
    switch (go) {
    case 0:
        break;
    case 1:
        obj->unk100C = place;
        func_006C6170(obj, room, id, how);
        if (how == 6 && obj->unk1E2 == obj->unk1058) {
            obj->unk105A = 1;
        }
        if (obj->unk1E2 == D_00306590.unk1C) {
            func_006391E0(obj);
        } else {
            func_00827130(obj->unk38, obj->unk1E2, obj->unk100C);
        }
        func_006CCDA0(obj);
        obj->unk1054 = 0;
        break;
    }
    return room;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00829830(DrawObjFull *obj, s32 go) {
    SglLink *temp_v0;
    SglLink *temp_v0_2;
    SglLink *temp_v0_3;
    SglLink *temp_v0_5;
    SglLink *temp_v0_6;
    s32 var_s1;
    s8 var_s0;
    s8 var_s2;
    s8 var_s3;
    u16 temp_a1_2;

    if (obj->unkBA0 & 8) {
        return -1;
    }
    if (obj->unkBA0 & 0x20) {
        return -1;
    }
    switch ((func_00829690((s32)obj->unk1E2, (s32)((s8)(F2_func_007D70C0(obj->unk38, (s32)obj->unk1E2, 0)))) & 0xFF)) {
    case 8:
        temp_v0 = func_008293C0(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)obj->unk100C);
        if (temp_v0 == NULL) {
            return -1;
        }
        var_s1 = 4;
        var_s3 = temp_v0->room2;
        var_s0 = temp_v0->place2;
        var_s2 = temp_v0->way | 0x80;
block_31:
        switch (go) {
        case 0:
            break;
        case 1:
            obj->unk100C = var_s0;
            func_006C6170(obj, var_s3 & 0xFFFF, var_s2 & 0xFF, var_s1 & 0xFF);
            if ((var_s1 == 6) && (obj->unk1E2 == obj->unk1058)) {
                obj->unk105A = 1;
            }
            temp_a1_2 = obj->unk1E2;
            if (temp_a1_2 == D_00306590.unk1C) {
                func_006391E0(obj);
            } else {
                func_00827130(obj->unk38, (s32)temp_a1_2, (s32)obj->unk100C);
            }
            func_006CCDA0(obj);
            obj->unk1054 = 0;
            break;
        }
        return (s32)var_s3;
    case 9:
        temp_v0_2 = func_008293C0(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)obj->unk100C);
        if (temp_v0_2 == NULL) {
            return -1;
        }
        var_s3 = temp_v0_2->room2;
        var_s2 = temp_v0_2->way;
        var_s0 = temp_v0_2->place2;
        var_s1 = 4;
        goto block_31;
    case 4:
        temp_v0_3 = func_008293C0(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)obj->unk100C);
        if (temp_v0_3 == NULL) {
            return -1;
        }
        var_s3 = temp_v0_3->room2;
        var_s2 = temp_v0_3->way;
        var_s0 = temp_v0_3->place2;
        if (var_s3 == D_00306590.unk1C) {
            switch (func_00551C20(var_s2 & 0xFFFF)) {
            default:
            case 0:
            case 2:
            case 3:
            case 5:
                return -1;
            case 1:
            case 4:
                var_s1 = 1;
                goto block_31;
            case 6:
                var_s1 = 5;
                goto block_31;
            }
        } else {
            goto block_31;
        }
        break;
    case 5:
        temp_v0_5 = func_008293C0(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)obj->unk100C);
        if (temp_v0_5 == NULL) {
            return -1;
        }
        var_s3 = temp_v0_5->room2;
        var_s2 = temp_v0_5->way;
        var_s0 = temp_v0_5->place2;
        var_s1 = 2;
        goto block_31;
    case 0xB:
        temp_v0_6 = func_008293C0(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], func_00829600(obj));
        if (temp_v0_6 == NULL) {
            return -1;
        }
        var_s3 = temp_v0_6->room2;
        var_s2 = temp_v0_6->way;
        var_s0 = func_00829550(obj, (s32)var_s3, (s32)temp_v0_6->place2);
        var_s1 = 6;
        goto block_31;
    default:
        return -1;
    }
}
#endif
#endif

/* How many frames obj takes from a to b the way it moves (its action's kind). */
u32 func_0082A420(DrawObjFull *obj, u8 way, const f32 *a, const f32 *b);
#ifdef NON_MATCHING   /* first draft */
u32 func_0082A420(DrawObjFull *obj, u8 way, const f32 *a, const f32 *b) {
    f32 d = func_001916E0(a, b);
    f32 v;
    s32 k;

    switch (way) {
    case 1:
        switch (obj->unkB9B) {
        case 1:
        default:
            k = 0;
            break;
        case 2:
            k = 1;
            break;
        case 3:
            k = 2;
            break;
        }
        break;
    case 2:
        switch (obj->unkB9B) {
        case 1:
        default:
            k = 3;
            break;
        case 2:
            k = 4;
            break;
        case 3:
            k = 5;
            break;
        }
        break;
    case 3:
        switch (obj->unkB9B) {
        case 1:
        default:
            k = 6;
            break;
        case 2:
            k = 1;
            break;
        case 3:
            k = 2;
            break;
        }
        break;
    case 0x1A:
        k = 7;
        break;
    case 0x22:
        k = 8;
        break;
    case 0x23:
        k = 9;
        break;
    case 0x24:
        k = 0xA;
        break;
    case 0x27:
        k = 0xB;
        break;
    case 0x31:
        k = 0xC;
        break;
    case 0x2E:
        k = 0xD;
        break;
    case 0x2F:
        k = 0xE;
        break;
    default:
        k = 0;
        break;
    }
    v = D_00839280[k][obj->unkB98];
    if (D_00306590.unkC != 0) {
        v = d / v / 2.0f;
    } else {
        v = d / v;
    }
    return v;
}
#endif

/* What leaving room for to costs the partner, by how dangerous it is: shots, health; and it looks after
   itself, its weapon and its ammunition. */
void func_0082C4B0(DrawObjFull *obj, u16 room, s32 to);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_0082C4B0(DrawObjFull *obj, u16 room, s32 to) {
    s32 n;
    s32 k;
    s8 hurt;

    if (D_00306590.unk1C == to && obj->unk1060 != 0) {
        return;
    }
    n = func_00825D10(D_00306590.unk1A, room, D_0048AEB0[room], D_0048BF60.unkBA) * 2 + 1;
    k = n;
    if (n != 0) {
        k = func_001ADEF0(1);
        k = k != 0 ? k % n : 0;
    }
    if (k >= 2) {
        func_00835DE0(obj, k - 1);
    }
    hurt = D_0023B978[(u8)obj->unk10A8];
    if (n != 0) {
        k = func_001ADEF0(1);
        n = k != 0 ? k % n : 0;
    }
    if (n >= 2) {
        func_0062E5B0(obj, (u16)((n - 1) * hurt), 0);
    }
    func_00834780(obj);
    if ((s8)func_00835300(obj, (u8 *)&obj->unk1090) != 0) {
        func_008358D0(obj, *(u8 *)&obj->unk1090);
    }
    if ((s8)func_008359A0(obj, &obj->unkC7C, &obj->unk1094) != 0) {
        func_00835BD0(obj, obj->unk1094);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0082C4B0(DrawObjFull *obj, u16 room, s32 to) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_v0;

    s8 temp_s2;

    if ((D_00306590.unk1C != to) || (obj->unk1060 == 0)) {
        var_s1 = (func_00825D10((s32)D_00306590.unk1A, (u8)room, D_0048AEB0[room], D_0048BF60.unkBA) * 2) + 1;
        var_v0 = var_s1;
        if (var_s1 != 0) {
            temp_v0 = func_001ADEF0(1) & 0xFFFF;
            if (temp_v0 != 0) {
                var_v0 = temp_v0 % var_s1;
            } else {
                var_v0 = 0;
            }
        }
        if (var_v0 >= 2) {
            func_00835DE0(obj, var_v0 - 1);
        }
        temp_s2 = D_0023B978[(u8)obj->unk10A8];
        if (var_s1 != 0) {
            temp_v0_2 = func_001ADEF0(1) & 0xFFFF;
            if (temp_v0_2 != 0) {
                var_s1 = temp_v0_2 % var_s1;
            } else {
                var_s1 = 0;
            }
        }
        if (var_s1 >= 2) {
            func_0062E5B0(obj, (s32)((s16)(((var_s1 - 1) * temp_s2))), 0);
        }
        func_00834780(obj);
        if (((s8)(func_00835300(obj, &obj->unk1090))) != 0) {
            func_008358D0(obj, obj->unk1090);
        }
        if (((s8)(func_008359A0(obj, &obj->unkC7C, &obj->unk1094))) != 0) {
            func_00835BD0(obj, obj->unk1094);
        }
    }
}
#endif
#endif

/* It stops at the nearest place of its room it can get to that's no way out (or stays, if its own is
   none). */
#ifdef NON_MATCHING   /* first draft */
void func_0082C640(DrawObjFull *obj) {
    s8 at[0x80];
    f32 far[0x80];
    SglPlace *p = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
    s8 na[0x10];
    s8 nb[0x10];
    f32 pa[4];
    f32 pb[4];
    f32 d;
    s16 link;
    s8 t;
    s32 n;
    s32 i;
    s32 j;

    if (p->sw == -1) {
        switch (*(s32 *)p->unk3C) {
        case 0:
        case 1:
        case 2:
        case 0x80:
            return;
        case 3:
        case 4:
        case 0x81:
            break;
        }
    }
    n = 0;
    for (i = 0; i < D_0084E2B0[obj->unk1E2].nplaces; i++) {
        if (i == obj->unk100C || D_0084E2B0[obj->unk1E2].places[i].sw != -1) {
            continue;
        }
        if (func_00827D60(obj, obj->unk1E2, obj->unk100C, i, na, nb, pa, pb, &d, &link, 1) != -1) {
            at[n] = i;
            far[n] = d;
            n++;
        }
    }
    if (n == 0) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (!(far[i] <= far[j])) {
                t = at[i];
                d = far[i];
                at[i] = at[j];
                far[i] = far[j];
                at[j] = t;
                far[j] = d;
            }
        }
    }
    obj->unk100C = at[0];
    func_00827130(obj->unk38, obj->unk1E2, obj->unk100C);
    func_00823340(obj, 0);
    func_0082A690(obj, 0);
    obj->unk54F = 0;
}
#endif

/* On its way to unk100E: there after unk105C frames; out of the room if that's a way out, and at its
   end (unk105A) it thinks again. */
void func_0082BEC0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft */
void func_0082BEC0(DrawObjFull *obj) {
    s32 stuck = 0;
    s32 to;
    u16 room;
    SglPlace *p;
    s32 i;

    if (obj->unk1008[0] == 0) {
        FIELD(obj, s32, 0x105C) = func_0082A420(obj, obj->unk54F, obj->unk38, obj->unk101C);
        obj->unk1008[0]++;
    }
    if (FIELD(obj, s32, 0x105C) <= 0) {
        obj->unk1008[0] = 0;
        *(F3 *)obj->unk38 = *(F3 *)obj->unk101C;
        obj->unk100C = obj->unk100E;
        if (obj->unk1E2 == obj->unk1058 && obj->unk100C == obj->unk100D) {
            obj->unk105A = 1;
        }
        room = obj->unk1E2;
        switch (*(u8 *)&obj->unk1054) {
        case 4:
        case 5:
        case 8:
        case 9:
        case 0xB:
        case 0xC:
            stuck = 1;
            to = func_00829830(obj, 0);
            if (to != -1) {
                stuck = 0;
                func_0082C4B0(obj, room, to);
                if (obj->unk544 != 0) {
                    func_00829830(obj, 1);
                    if (obj->unk105A == 0 && obj->unk1E2 == obj->unk1058) {
                        obj->unk105A = 1;
                        obj->unk1054 = 0;
                    }
                } else {
                    func_0082C640(obj);
                    obj->unk105A = 1;
                }
            }
            break;
        }
        if (obj->unk105A != 1) {
            p = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
            for (i = 0; i < p->n; i++) {
                if (p->next[i] == obj->unk100F) {
                    obj->unk1054 = p->kind[i];
                    break;
                }
            }
        }
    } else {
        FIELD(obj, s32, 0x105C)--;
    }
    if (obj->unk105A == 1 && stuck == 0) {
        func_0082A690(obj, 0);
    }
}
#endif

/* --- The thinking steps (D_00839240, by unkFF4); 1: think again at once. --- */

extern u16 D_00838D80[8];           /* per character: how long it stays about */
s32 func_00823C70(DrawObjFull *obj, DrawObjFull *player);
s32 func_008267D0(DrawObjFull *obj, s32 room, s32 variant, s32 place);
s32 func_0082C8C0(DrawObjFull *obj);

/* The partner gives up what it's at. */
#define GIVE_UP(obj) \
    do { \
        func_0082A690(obj, 0); \
        func_00823340(obj, 0); \
    } while (0)

/* 0: nothing. */
s32 func_00823DA0(DrawObjFull *obj) {
    return 0;
}

/* 1: stands a while, wanders to a place, and again until its time is up. */
#ifndef VERSION_F2
s32 func_00823DB0(DrawObjFull *obj) {
    f32 pos[4];
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1000[0] = 0x1C2;
        obj->unk1000[1] = D_00838D80[obj->unkB98];
        obj->unk1070 = 0x96;
        func_0082A690(obj, 1);
        break;
    case 1:
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
            break;
        }
        obj->unkFFC[0]++;
        /* fall through */
    case 2:
        place = func_008264F0(obj, obj->unk100C, obj->unk1E2, 1);
        if (place == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_00827130(pos, obj->unk1E2, place);
        if (func_00826850(obj, pos, obj->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        obj->unk1070 = 0x5A;
        obj->unkFFC[0]++;
        break;
    case 3:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            GIVE_UP(obj);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                if (obj->unk1000[1] != 0) {
                    obj->unkFFC[0] = 1;
                    obj->unk1000[0] = func_00825CA0(1, 4);
                    func_0082A690(obj, 1);
                } else {
                    func_00823340(obj, 0);
                }
            } else {
                obj->unk1000[0] = func_00825CA0(1, 4);
                func_0082A690(obj, 1);
            }
        }
        break;
    }
    if (obj->unk1000[1] != 0) {
        obj->unk1000[1]--;
    }
    if (!(obj->unk1034 & 1)) {
        obj->unkFF2[0] = 0;
    }
    if (func_00823980(obj, 0xFFF) != 0) {
        GIVE_UP(obj);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00823DB0(DrawObjFull *obj) {
    u8 frame[0x30];
    s64 temp_a2;
    s8 temp_v1_2;
    u16 temp_v0;

    u8 temp_v1;

    temp_v1 = obj->unkFFC[0];
    switch (temp_v1) {
    case 0:
        obj->unkFFC[0] = temp_v1 + 1;
        obj->unk1000[0] = 0x1C2;
        obj->unk1000[1] = D_00838D80[obj->unkB98];
        obj->unk1070 = 0x96;
        func_0082A690(obj, 1);
    default:
        temp_v0 = obj->unk1000[1];
        if (temp_v0 != 0) {
            obj->unk1000[1] = temp_v0 - 1;
        }
        if (!(obj->unk1034 & 1)) {
            obj->unkFF2[0] = 0;
        }
        if (func_00823980(obj, 0xFFF) != 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
        }
        break;
    case 1:
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
            temp_v0 = obj->unk1000[1];
            if (temp_v0 != 0) {
                obj->unk1000[1] = temp_v0 - 1;
            }
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            if (func_00823980(obj, 0xFFF) != 0) {
                func_0082A690(obj, 0);
                func_00823340(obj, 0);
            }
            break;
        }
        obj->unkFFC[0] = temp_v1 + 1;
        if ((s32)obj->unk10D0[0] >= 0xFA) {
            func_00823340(obj, 0);
        } else {
        case 2:
            temp_a2 = (s8)(func_008264F0(obj, (s32)obj->unk100C, (s32)obj->unk1E2, 1));
            if (temp_a2 == -1) {
                func_00823340(obj, 0);
            } else {
                func_00827130((f32 *)(frame + 0x20), (s32)obj->unk1E2, (s32)temp_a2);
                if (func_00826850(obj, (f32 *)(frame + 0x20), (s32)obj->unk1E2) == -1) {
                    func_00823340(obj, 0);
                } else {
                    func_0082A690(obj, 2);
                    obj->unk1070 = 0x5A;
                    obj->unkFFC[0] += 1;
                    temp_v0 = obj->unk1000[1];
                    if (temp_v0 != 0) {
                        obj->unk1000[1] = temp_v0 - 1;
                    }
                    if (!(obj->unk1034 & 1)) {
                        obj->unkFF2[0] = 0;
                    }
                    if (func_00823980(obj, 0xFFF) != 0) {
                        func_0082A690(obj, 0);
                        func_00823340(obj, 0);
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        obj->unk105A = func_00826BD0(obj);
        temp_v1_2 = obj->unk105A;
        if (temp_v1_2 < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
        } else {
            if (obj->unkFF8 == 0) {
                if (temp_v1_2 == 1) {
                    if (obj->unk1000[1] != 0) {
                        obj->unkFFC[0] = 1;
                        obj->unk1000[0] = func_00825CA0(1, 4);
                        func_0082A690(obj, 1);
                    } else {
                        func_00823340(obj, 0);
                    }
                } else {
                    obj->unk1000[0] = func_00825CA0(1, 4);
                    func_0082A690(obj, 1);
                }
            }
            temp_v0 = obj->unk1000[1];
            if (temp_v0 != 0) {
                obj->unk1000[1] = temp_v0 - 1;
            }
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            if (func_00823980(obj, 0xFFF) != 0) {
                func_0082A690(obj, 0);
                func_00823340(obj, 0);
            }
            break;
        }
        break;
    }
    return 0;
}
#endif

/* Whether one gets on from place through a crawl space (kind 12) only. */
#ifdef NON_MATCHING   /* a few registers */
s32 func_008267D0(DrawObjFull *obj, s32 room, s32 variant, s32 place) {
    SglPlace *p = &D_0084E2B0[room].places[place];
    s32 i;

    if (p->n > 0) {
        for (i = 0; i < p->n; i++) {
            if (*(u8 *)&p->kind[i] == 0xC) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* A point next to our player (z 100 to one side by the partner's number), its own when there's a wall. */
#define BESIDE(obj, me, pos, hit) \
    do { \
        *(Vec3 *)pos = *(Vec3 *)(me)->unk38; \
        if ((obj)->kind & 1) { \
            pos[2] -= 100.0f; \
        } else { \
            pos[2] += 100.0f; \
        } \
        if (func_0082A2F0((me)->unk38, pos, hit) != 0) { \
            *(Vec3 *)pos = *(Vec3 *)(me)->unk38; \
        } \
    } while (0)

/* 3: goes to our player: (unkFFD 0) from afar, for 300 frames at most, until it's near, (1) when it is
   near already, to a place beside it. */
s32 func_00824230(DrawObjFull *obj);
#ifdef NON_MATCHING   /* a few registers */
#ifndef VERSION_F2
s32 func_00824230(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][me->kind].dist;
    f32 pos[3];
    s32 hit;
    s32 mask;
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        if (!(dist <= 300.0f) || obj->unk1E2 != me->unk1E2) {
            obj->unkFFC[1] = 0;
            BESIDE(obj, me, pos, &hit);
            place = func_00825B80(me, pos, 2);
            if (func_008267D0(obj, me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            if (func_00829350(me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            if (obj->unk1E2 == me->unk1E2 && obj->unk100C == place) {
                func_00823340(obj, 0);
                return 0;
            }
            func_00827130(pos, me->unk1E2, place);
            if (func_00826850(obj, pos, me->unk1E2) == -1) {
                func_00823340(obj, 2);
                return 0;
            }
            func_0082A690(obj, 2);
            obj->unk1070 = 0x3C;
            obj->unk1000[0] = 0x12C;
        } else {
            obj->unkFFC[1] = 1;
            BESIDE(obj, me, pos, &hit);
            place = func_00825B80(me, pos, 2);
            if (place == -1) {
                func_00823340(obj, 0);
                return 0;
            }
            if (func_008267D0(obj, me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            if (func_00829350(me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            if (obj->unk100C == place) {
                func_00823340(obj, 0);
                return 0;
            }
            func_00827130(pos, me->unk1E2, place);
            if (func_00826850(obj, pos, me->unk1E2) == -1) {
                func_00823340(obj, 2);
                return 0;
            }
            func_0082A690(obj, 2);
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            obj->unk1070 = 0x3C;
        }
        obj->unkFFC[0]++;
        break;
    case 1:
        if (obj->unkFFC[1] == 0 && obj->unk103A == 0 && dist <= 300.0f && func_00823B90(obj) == 0) {
            GIVE_UP(obj);
            return 1;
        }
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            GIVE_UP(obj);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
                func_00823340(obj, 0);
            } else {
                func_00823340(obj, 0);
            }
        }
        break;
    }
    if (obj->unkFFC[1] == 0) {
        mask = 0xFF9;
        if (obj->unk1000[0] == 0) {
            GIVE_UP(obj);
        } else if (obj->unk1E2 == D_00306590.unk1C) {
            obj->unk1000[0]--;
        }
    } else {
        mask = 0xFFF;
    }
    if (func_00823980(obj, mask) != 0) {
        GIVE_UP(obj);
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00824230(DrawObjFull *obj) {
    Vec3 v;
    s32 sp5C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f1;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_s2;
    s64 temp_s0;
    s64 temp_s0_2;
    u16 temp_a0;

    temp_f1 = D_00386110[obj->kind][D_00476DD0->kind].dist;
    switch (obj->unkFFC[0]) {
    case 0:
        if (!(temp_f1 <= 300.0f) || (obj->unk1E2 != D_00476DD0->unk1E2)) {
            obj->unkFFC[1] = 0;
            FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
            FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
            FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
            if (obj->kind & 1) {
                var_f0 = v.z - 100.0f;
            } else {
                var_f0 = v.z + 100.0f;
            }
            v.z = var_f0;
            if (func_0082A2F0(D_00476DD0->unk38, &v.x, sp5C) != 0) {
                FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
                FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
                FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
            }
            temp_s0 = (s8)(func_00825B80(D_00476DD0, &v.x, 2));
            if (func_008267D0(obj, (s32)D_00476DD0->unk1E2, (s32)D_0048AEB0[D_00476DD0->unk1E2], (s32)temp_s0) != 0) {
                func_00823340(obj, 0);
            } else if (func_00829350((s32)D_00476DD0->unk1E2, (s32)D_0048AEB0[D_00476DD0->unk1E2], (s32)temp_s0) != NULL) {
                func_00823340(obj, 0);
            } else if (obj->unk1E2 == D_00476DD0->unk1E2) {
                if (obj->unk100C == ((s8)(temp_s0))) {
                    func_00823340(obj, 0);
                } else {
                    goto block_18;
                }
            } else {
block_18:
                func_00827130(&v.x, D_00476DD0->unk1E2 & 0xFFFF, (s32)temp_s0);
                if (func_00826850(obj, &v.x, (s32)D_00476DD0->unk1E2) == -1) {
                    func_00823340(obj, 2);
                } else {
                    func_0082A690(obj, 2);
                    obj->unk1070 = 0x3C;
                    obj->unk1000[0] = 0x12C;
                    goto block_39;
                }
            }
        } else {
            obj->unkFFC[1] = 1;
            FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
            FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
            FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
            if (obj->kind & 1) {
                var_f0_2 = v.z - 100.0f;
            } else {
                var_f0_2 = v.z + 100.0f;
            }
            v.z = var_f0_2;
            if (func_0082A2F0(D_00476DD0->unk38, &v.x, sp5C) != 0) {
                FIELD(&v.x, f32, 0) = D_00476DD0->unk38[0];
                FIELD(&v.x, f32, 4) = (f32)D_00476DD0->unk38[1];
                FIELD(&v.x, f32, 8) = (f32)D_00476DD0->unk38[2];
            }
            temp_s0_2 = (s8)(func_00825B80(D_00476DD0, &v.x, 2));
            if (temp_s0_2 == -1) {
                func_00823340(obj, 0);
            } else if (func_008267D0(obj, (s32)D_00476DD0->unk1E2, (s32)D_0048AEB0[D_00476DD0->unk1E2], (s32)temp_s0_2) != 0) {
                func_00823340(obj, 0);
            } else if (func_00829350((s32)D_00476DD0->unk1E2, (s32)D_0048AEB0[D_00476DD0->unk1E2], (s32)temp_s0_2) != NULL) {
                func_00823340(obj, 0);
            } else if (obj->unk100C == temp_s0_2) {
                func_00823340(obj, 0);
            } else {
                func_00827130(&v.x, (s32)D_00476DD0->unk1E2, (s32)temp_s0_2);
                if (func_00826850(obj, &v.x, (s32)D_00476DD0->unk1E2) == -1) {
                    func_00823340(obj, 2);
                } else {
                    func_0082A690(obj, 2);
                    if (!(obj->unk1034 & 1)) {
                        obj->unkFF2[0] = 0;
                    }
                    obj->unk1070 = 0x3C;
block_39:
                    obj->unkFFC[0] += 1;
                default:
block_54:
                    if (obj->unkFFC[1] == 0) {
                        temp_a0 = obj->unk1000[0];
                        if (temp_a0 == 0) {
                            func_0082A690(obj, 0);
                            func_00823340(obj, 0);
                        } else {
                            var_s2 = 0xFF9;
                            if (obj->unk1E2 == D_00306590.unk1C) {
                                obj->unk1000[0] = temp_a0 - 1;
                            }
                        }
                    } else {
                        var_s2 = 0xFFF;
                    }
                    if (func_00823980(obj, var_s2) != 0) {
                        func_0082A690(obj, 0);
                        func_00823340(obj, 0);
                    }
                }
            }
        }
        return 0;
    case 1:
        if ((obj->unkFFC[1] == 0) && (obj->unk103A == 0) && (temp_f1 <= 300.0f)) {
            if (func_00823B90(obj) == 0) {
                func_0082A690(obj, 0);
                func_00823340(obj, 0);
                return 1;
            }
            goto block_46;
        }
block_46:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            func_0082A690(obj, 0);
            func_00823340(obj, 0);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
                func_00823340(obj, 0);
                goto block_54;
            }
            func_00823340(obj, 0);
            goto block_54;
        }
        goto block_54;
    }
}
#endif
#endif

/* 4: moves about in our player's room, or comes to it from another. */
s32 func_008247B0(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    f32 pos[4];
    s8 place;
    s32 changed;
    s32 room;

    switch (obj->unkFFC[0]) {
    case 0:
        if (obj->unk1E2 == me->unk1E2) {
            obj->unkFFC[1] = 0;
            place = func_008264F0(obj, obj->unk100C, obj->unk1E2, 1);
            if (place == -1) {
                func_00823340(obj, 0);
                return 0;
            }
            func_00827130(pos, obj->unk1E2, place);
            room = obj->unk1E2;
        } else {
            obj->unkFFC[1] = 1;
            *(Vec3 *)pos = *(Vec3 *)me->unk38;
            place = func_00825B80(me, pos, 1);
            if (func_008267D0(obj, me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            if (func_00829350(me->unk1E2, D_0048AEB0[me->unk1E2], place) != 0) {
                func_00823340(obj, 0);
                return 0;
            }
            room = me->unk1E2;
        }
        if (func_00826850(obj, pos, room) == -1) {
            func_00823340(obj, 2);
            return 0;
        }
        func_0082A690(obj, 2);
        obj->unk1070 = 0x3C;
        obj->unkFFC[0]++;
        break;
    case 1:
        changed = 0;
        if (obj->unk1E2 == me->unk1E2) {
            if (obj->unkFFC[1] == 1) {
                changed = 1;
            }
        } else if (obj->unkFFC[1] == 0) {
            changed = 1;
        }
        if (changed != 0) {
            GIVE_UP(obj);
            return 1;
        }
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            GIVE_UP(obj);
            return 0;
        }
        if (!(obj->unk1034 & 1) && func_008270C0(400.0f, obj->unk38, obj->unk1010) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (func_00823780(obj) != 0) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = func_00825CA0(1, 4);
                func_0082A690(obj, 1);
            } else {
                func_00823340(obj, 0);
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            func_00823340(obj, 0);
        } else {
            obj->unk1000[0]--;
        }
        break;
    }
    if (func_00823980(obj, 0xFFF) != 0) {
        GIVE_UP(obj);
    }
    return 0;
}

/* 5: fights. */
s32 func_00824AE0(DrawObjFull *obj) {
    return func_0082C8C0(obj);
}

/* 6: ends at once. */
s32 func_00824AF0(DrawObjFull *obj) {
    func_00823340(obj, 0);
    return 0;
}

/* Whether player is at something one doesn't disturb: an action of its own (doors, ladders, holds), or a
   state (unkBA4 0x4030000, unkBA0 0x200). */
#ifndef VERSION_F2
s32 func_00823C70(DrawObjFull *obj, DrawObjFull *player) {
    switch (player->unk54F) {
    case 6:
    case 7:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x10:
    case 0x1A:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x39:
    case 0x3A:
        return 1;
    }
    if (player->unkBA4 & 0x4030000) {
        return 1;
    }
    return (player->unkBA0 & GAME(0x200, 0x400)) != 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00823C70(DrawObjFull *obj, DrawObjFull *player) {
    if ((player->unk54F != 0x46) && (player->unk54F != 0x45) && (player->unk54F != 0x44) && (player->unk54F != 0x40) && (player->unk54F != 0x3A) && (player->unk54F != 0x39) && (player->unk54F != 0x33) && (player->unk54F != 0x32) && (player->unk54F != 0x31) && (player->unk54F != 0x30) && (player->unk54F != 0x2F) && (player->unk54F != 0x2E) && (player->unk54F != 0x2D) && (player->unk54F != 0x2C) && (player->unk54F != 0x2B) && (player->unk54F != 0x29) && (player->unk54F != 0x28) && (player->unk54F != 0x27) && (player->unk54F != 0x26) && (player->unk54F != 0x25) && (player->unk54F != 0x1A) && (player->unk54F != 0x10) && (player->unk54F != 0xD) && (player->unk54F != 0xB) && (player->unk54F != 0xA) && (player->unk54F != 7) && (player->unk54F != 6)) {
        if (player->unkBA4 & 0x04030000) {
            return 1;
        }
        return (player->unkBA0 & 0x400) != 0;
    }
    return 1;
}
#endif

/* 12: brings our player what it asked for (unk108C). */
s32 func_00825290(DrawObjFull *obj) {
    s32 no = 0;
    DrawObjFull *me = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][me->kind].dist;
    f32 pos[4];

    obj->unk108A = 0;
    if (func_00823980(obj, 0x986) != 0) {
        no = 1;
    }
    if (func_00823C70(obj, me) != 0) {
        no = 1;
    }
    if (me->unk1E2 != obj->unk1E2) {
        no = 1;
    }
    if (func_005C1570(obj, *(u8 *)&obj->unk108C) == 0xFF) {
        no = 1;
    }
    if (no != 0) {
        if (obj->unk54F == 0x15) {
            obj->unkFFC[0] = 4;
            if (obj->unkFF8 == 9) {
                obj->unk1008[0] = 2;
            }
        } else {
            GIVE_UP(obj);
            return 0;
        }
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 0x96;
        if (dist <= 80.0f) {
            obj->unkFFC[0] = 2;
            func_0082A690(obj, 9);
            break;
        }
        obj->unkFFC[0]++;
        *(Vec3 *)pos = *(Vec3 *)me->unk38;
        if (func_00826850(obj, pos, me->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        break;
    case 1:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            GIVE_UP(obj);
            return 0;
        }
        if (dist <= 80.0f) {
            if (func_00823B90(obj) == 0) {
                obj->unkFFC[0]++;
                func_0082A690(obj, 9);
            }
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            func_00823340(obj, 0);
        }
        break;
    case 2:
        if (obj->unk54F != 0x15) {
            break;
        }
        obj->unkFFC[0]++;
        /* fall through */
    case 3:
        if (obj->unk1000[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1008[0] = 2;
        } else {
            obj->unk1000[0]--;
        }
        /* fall through */
    case 4:
        if (obj->unk54F != 0x15 && obj->unkFF8 == 0) {
            obj->unk1096 = 0xF;
            if (func_00823780(obj) != 0) {
                return 1;
            }
            func_00823340(obj, 0);
        }
        break;
    }
    return 0;
}

/* 13: down: calls out now and then and drags itself to our player. */
s32 func_008255A0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* a few registers */
s32 func_008255A0(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    f32 pos[4];
    s32 place;

    if (obj->unk54F == 0x3B) {
        func_00823340(obj, 0xE);
        func_0082A690(obj, 0);
        return 0;
    }
    if (!(obj->unkBA0 & 8)) {
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
        return 0;
    }
    if (obj->unk1000[0] != 0) {
        obj->unk1000[0]--;
    } else {
        obj->unk1000[0] = 0x5A;
        if (obj->unkFFC[1] != 0) {
            func_00823090(obj, 4);
        } else {
            obj->unkFFC[1]++;
        }
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1096 = 2;
        if (func_00823780(obj) != 0) {
            return 1;
        }
        /* fall through */
    case 1:
        if (obj->unk1E2 != me->unk1E2) {
            break;
        }
        *(Vec3 *)pos = *(Vec3 *)me->unk38;
        place = func_00825B80(obj, pos, 1);
        if (func_008267D0(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], place) != 0) {
            return 0;
        }
        if (func_00829350(obj->unk1E2, D_0048AEB0[obj->unk1E2], place) != 0) {
            return 0;
        }
        if (obj->unk100C == place) {
            return 0;
        }
        func_00827130(pos, obj->unk1E2, place);
        if (func_00826850(obj, pos, obj->unk1E2) == -1) {
            return 0;
        }
        func_0082A690(obj, 2);
        obj->unkFFC[0]++;
        /* fall through */
    case 2:
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            return 0;
        }
        if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 1;
        }
        break;
    }
    return 0;
}
#endif

/* 14: dying: calls for help every 180 frames. */
#ifndef VERSION_F2
s32 func_008257E0(DrawObjFull *obj) {
    if (obj->unk54F != 0x3B) {
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
        return 0;
    }
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        obj->unk1000[0] = 0xA;
        obj->unk1000[1] = 0xB4;
    }
    if (obj->unk1000[0] != 0) {
        obj->unk1000[0]--;
    } else {
        obj->unk1000[0] = obj->unk1000[1];
        if (obj->unkFFC[1] == 0) {
            obj->unkFFC[1]++;
            func_00823090(obj, 2);
        } else {
            func_00823090(obj, 3);
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_008257E0(DrawObjFull *obj) {
    if (obj->unk54F != 0x3B) {
        func_00823340(obj, 0);
        func_0082A690(obj, 0);
    } else {
        if (FIELD(obj, u16, 0x10BA) & 0x400) {
            obj->ctrl.pressed = 0x10;
            obj->ctrl.cur = 0x10;
        }
        if (obj->unkFFC[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1000[0] = 0xA;
            obj->unk1000[1] = 0xB4;
        }
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
        } else {
            obj->unk1000[0] = obj->unk1000[1];
            if (obj->unkFFC[1] == 0) {
                obj->unkFFC[1]++;
                func_00823090(obj, 2);
            } else {
                func_00823090(obj, 3);
            }
        }
    }
    return 0;
}
#endif

/* 15: the medic comes and heals our player. */
s32 func_008258A0(DrawObjFull *obj);
#ifdef NON_MATCHING   /* a few registers */
s32 func_008258A0(DrawObjFull *obj) {
    s32 no = 0;
    DrawObjFull *me = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][me->kind].dist;
    f32 pos[3];
    u8 item;

    if (func_00823980(obj, 0xF86) != 0) {
        no = 1;
    }
    if (func_00823C70(obj, me) != 0) {
        no = 1;
    }
    if (me->unk1E2 != obj->unk1E2) {
        no = 1;
    }
    if (no != 0) {
        GIVE_UP(obj);
        return 0;
    }
    no = 0;
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 0x12C;
        if (dist <= 80.0f) {
            obj->unkFFC[0] = 2;
            func_0082A690(obj, 0xA);
            break;
        }
        obj->unkFFC[0]++;
        *(Vec3 *)pos = *(Vec3 *)me->unk38;
        if (func_00826850(obj, pos, me->unk1E2) == -1) {
            func_00823340(obj, 0);
            return 0;
        }
        func_0082A690(obj, 2);
        break;
    case 1:
        if (func_00835C50(obj, me, &item, me->unk1E2) == 0) {
            no = 1;
            break;
        }
        obj->unk105A = func_00826BD0(obj);
        if (obj->unk105A < 0) {
            GIVE_UP(obj);
            return 0;
        }
        if (dist <= 80.0f) {
            if (func_00823B90(obj) == 0) {
                obj->unkFFC[0]++;
                func_0082A690(obj, 0xA);
            }
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            func_00823340(obj, 0);
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1008[0]++;
        } else {
            obj->unk1000[0]--;
        }
        /* fall through */
    case 3:
        if (obj->unk54F != 0x12) {
            obj->unk1096 = 0xF;
            if (func_00823780(obj) != 0) {
                return 1;
            }
            no = 1;
        }
        break;
    }
    if (no != 0) {
        GIVE_UP(obj);
    }
    return 0;
}
#endif

void func_00562630(s16 place);
void func_005815C0(u8 slot);

/* The worst thing (func_00836150) among n of o's slots, `found` then `how`. */
#define WORST(o, slots, how) \
    for (i = 0; i < 4; i++) { \
        p = &(slots)[i]; \
        if (*p != 0 && func_00583E30(*p)[0x15] <= 0 && func_00836150(o, *p) > 0) { \
            item = *p; \
            found = how; \
        } \
    }

/* o takes item `slot` (at place, or 0): into its hands, or its bag (unkB98 6); without room, for something it can
   leave there. Whether it did. */
s32 func_00836C40(DrawObjFull *o, u8 slot, s16 place);
#ifdef NON_MATCHING   /* first draft */
s32 func_00836C40(DrawObjFull *o, u8 slot, s16 place) {
    s8 where = 0;
    s16 hands = func_005C1C50(o);
    s16 bag;
    s8 found;
    u8 item;
    u8 *p;
    s32 i;

    if (o->unkB98 == 6) {
        bag = func_005C1CD0(o, slot);
    } else {
        bag = 0;
    }
    if (hands + bag <= 0) {
        found = 0;
        item = 0;
        WORST(o, o->unkC84, 1)
        if (o->unkB98 == 6) {
            WORST(o, &o->unkC88[1], 2)
        }
        if (found != 0) {
            if (func_005C1430(o, item) == 0) {
                func_005815C0(item);
                where = found;
            }
        }
    } else if (hands > 0) {
        where = 1;
    } else if (bag > 0) {
        where = 2;
    }
    switch (where) {
    case 1:
        func_005C1A60(o, slot);
        break;
    case 2:
        func_005C1AC0(o, slot);
        break;
    default:
        return 0;
    }
    if (place > 0) {
        func_00562630(place);
    }
    return 1;
}
#endif

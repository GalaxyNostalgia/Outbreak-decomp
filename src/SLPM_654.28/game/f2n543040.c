#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "job.h"
#include "jobs.h"
#include "mapmenu.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
extern u8 D_0048AEB0[];

Obj250L *func_00620280(Obj250L *at, u8 list, s8 where);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
char *strcpy(char *d, const char *s);
extern DrawObjFull *D_0023BF88;
extern GameState *D_0023BEA0[];
extern char D_0070DD80[];
extern char D_0070DD88[];
extern char D_0070DD90[];
extern char D_0070DDA8[];
extern char D_0070DDB0[];
extern char D_0070DDB8[];
extern s32 D_0023BE9C[];
extern s32 D_003639A0[];
extern s32 D_00387650;
extern s32 D_00720B84;
extern s32 D_00720B88;
extern s32 D_00723EE0;
extern s8 D_0023C290[];
extern u8 D_00341EB0[];
extern u8 D_00363310[];
extern u8 D_00363950[];
extern u8 D_0036397C[];
extern u8 D_00389740[0x10];
extern u8 D_006D7D20[];
extern u8 D_006D7D21[];
extern u8 D_006D7D22[];
extern u8 D_0070DD60[];
extern u8 D_0070DD70[];
extern u8 D_0070DDA0[];
extern u8 D_0071A075[];
extern u8 D_00720BA1;
extern u8 D_00720BA3;
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00723F96;
extern u8 D_00723F97;
extern u8 D_00825400[4][3];
extern u8 F2_D_00389890[];
extern void (*D_006D53B8[])(s32 a0);
extern void (*D_006D53C8[])(s32 a0);
extern void (*D_006D5480[])(s32 a0);
extern void (*D_006D62A0[])(s32 a0);
extern void (*D_006D64A8[])(s32 a0);
extern void (*D_006D64D0[])(s32 a0);
extern void (*D_006DA950[])(s32 a0);
extern void (*D_006DAEB0[])(s32 a0);
extern void (*D_006DAF00[])(s32 a0);
extern void (*D_006DBC20[])(s32 a0);
extern void (*D_006DBC30[])(s32 a0);
extern void (*D_006E0520[])(s32 a0);
extern void (*D_006E5310[])(s32 a0);
extern void (*D_006FB8C0[])(s32 a0);
extern void (*D_006FD120[])(s32 a0);
extern void (*D_006FD130[])(s32 a0);
extern void (*D_006FFFB8[])(s32 a0);
extern void *F2_D_00249CB0[];
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s32 func_001AF4D0(void);
s32 func_00589B70(Job *j, s8 last, s32 letgo);
s32 func_0065B420(u32 *args);
s32 func_0065B460(u32 *args);
s32 func_0065B510(u32 *args);
s32 func_00660B40(u32 *args);
s32 func_006B49A0(void);
s32 func_006B4A00(u32 flags, s32 id);
s32 func_006B4AE0(s32 id);
s32 func_006B4B80(MenuItem *a, MenuItem *b);
s32 func_008219A0(void);
s32 func_00822330(void);
s32 func_00822940(void);
s32 sprintf(char *s, const char *f, ...);
s8 func_00574F30(Job *j, s8 yes, s8 no);
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);
void *func_00590BF0(s32 a);
void *func_00595CD0(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void *func_00595D90(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void *func_00595E60(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s8 arg4);
void *func_00595F30(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void func_001AEE30(void);
void func_001B2C90(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B9140(s32 frames);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00546B70(s32 i);
void func_005470B0(Obj250L *p0);
void func_00547A50(Obj250L *p);
void func_00547F30(Obj250L *p);
void func_005488B0(Obj250L *p);
void func_0055F560(Obj250L *p);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574ED0(Job *j, s8 first);
void func_0057BFF0(Thing *t);
void func_0057F3E0(Thing *t);
void func_005800B0(Thing *t);
void func_00588A80(void);
void func_00588E30(Job *j);
void func_00589CF0(Job *j);
void func_0058A8B0(s32 a);
void func_0058A910(void);
void func_0058EB70(u8 a, u16 b);
void func_00593FA0(void *a);
void func_005A8D50(Zone *z);
void func_005ADE70(f32 *pos, s16 heading, s32 how);
void func_005CE820(void);
void func_005CE890(void);
void func_005CE900(void);
void func_005D7290(Thing *t);
void func_005E0770(Thing *t);
void func_005E1AA0(Thing *t);
void func_005EDB60(Thing *t);
void func_005EE3A0(Thing *t);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00656C80(Thing *t);
void func_00666F90(Thing *t);
void func_0068D7F0(Thing *t);
void func_0069E3E0(Thing *t);
void func_0069EA50(Thing *t);
void func_006B4C70(void);
void func_006BB400(Thing *t);
void func_008219F0(s32 n);
void func_00822300(void);

void func_00546B70(s32 i) {
    Obj250L *temp_v0;
    f32 var_f1;
    f32 var_f1_2;
    s32 var_a0;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 *temp_s0;

    u8 *temp_v1;

    if ((*D_003639A0 != 0) && (*D_003639A0 >= i)) {
        temp_s0 = D_00363310 + (i * 0x30);
        temp_v0 = func_00620280(NULL, 1, 0);
        if (temp_v0 != NULL) {
            temp_v0->unk0 = 1;
            temp_v0->update = func_005470B0;
            temp_v0->unk4 = 0;
            temp_v0->draw = D_00341EB0;
            var_a0 = 0;
            temp_v0->ofs[0] = 0.0f;
            temp_v0->ofs[1] = 0.0f;
            temp_v0->ofs[2] = 0.0f;
            temp_v0->unkC = 0;
            temp_v0->unkE = 0;
            temp_v0->unk10 = 0;
            do {
                temp_v1 = (var_a0 * 2) + (u8 *)temp_v0;
                var_a0 += 1;
                FIELD(temp_v1, s16, 0xF0) = 0;
            } while (var_a0 < 0x20);
            temp_v0->flags = 0xC3D3;
            if (FIELD(temp_s0, u8, 1) & 1) {
                temp_v0->flags |= 0x800;
                if (FIELD(temp_s0, u8, 1) & 2) {
                    temp_v0->flags |= 0x1000;
                }
            }
            temp_v0->unk23A = 0;
            FIELD(temp_v0, s32, 0x228) = 0;
            FIELD(temp_v0, s32, 0x22C) = 0;
            if (FIELD(temp_s0, u8, 1) & 4) {
                temp_v0->unk23A = 1;
            }
            if (FIELD(temp_s0, u8, 1) & 0x10) {
                temp_v0->unk23A = 0x10;
            }
            FIELD(temp_v0, s8, 0x13A) = 0;
            if (FIELD(temp_s0, u8, 1) & 8) {
                temp_v1_2 = FIELD(temp_s0, u8, 5);
                if ((s32)temp_v1_2 >= 0) {
                    var_f1 = (f32)temp_v1_2;
                } else {
                    var_f1 = 2.0f * (f32)((temp_v1_2 >> 1) | (temp_v1_2 & 1));
                }
                FIELD(temp_v0, f32, 0x130) = (f32)(1.0f / var_f1);
                temp_v1_3 = FIELD(temp_s0, u8, 6);
                if ((s32)temp_v1_3 >= 0) {
                    var_f1_2 = (f32)temp_v1_3;
                } else {
                    var_f1_2 = 2.0f * (f32)((temp_v1_3 >> 1) | (temp_v1_3 & 1));
                }
                temp_v0->parts[0] = (void *)float_bits((1.0f / var_f1_2));
                FIELD(temp_v0, u8, 0x138) = (u8)FIELD(temp_s0, u8, 5);
                FIELD(temp_v0, u8, 0x139) = (u8)FIELD(temp_s0, u8, 6);
                FIELD(temp_v0, s8, 0x13A) = 1;
                FIELD(temp_v0, s32, 0x18C) = (s32)FIELD(temp_s0, s32, 0x1C);
                temp_v0->unkC = (s16)FIELD(temp_s0, u8, 7);
                temp_v0->unkE = (s16)FIELD(temp_s0, u8, 7);
            }
            temp_v0->unk10 = 0;
            temp_v0->unk12 = 0;
            temp_v0->unk32 = FIELD(temp_s0, u8, 3) + 1;
            temp_v0->unk30 = FIELD(temp_s0, u8, 2);
            FIELD(temp_v0, s16, 0x238) = (s16)FIELD(temp_s0, u8, 0);
            temp_v0->unk23C = (s16)FIELD(temp_s0, u16, 8);
            temp_v0->unk23E = (s16)FIELD(temp_s0, u16, 0xA);
            temp_v0->unk1F4 = D_0036397C;
            FIELD(temp_v0, f32, 0x198) = (f32)FIELD(temp_s0, f32, 0x20);
            FIELD(temp_v0, f32, 0x19C) = (f32)FIELD(temp_s0, f32, 0x24);
            temp_v0->target = temp_s0;
            if (!(temp_v0->unk23A & 0x10)) {
                temp_v0->mtx = (Mat44 *)(D_00306590.unk68 + (temp_v0->unk30 << 6));
            } else {
                func_0018F7C0(temp_v0->unk50.m[0]);
                temp_v0->mtx = &temp_v0->unk50;
                temp_v0->flags |= 0x10000;
            }
            temp_v0->unk5 = (u8)i;
        }
    }
}




void func_005ADE70(f32 *pos, s16 heading, s32 how) {
    u8 frame[0x100];
    Obj250L *temp_v0;
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_hi;
    s32 temp_s0;
    s32 var_s0;
    s32 var_v0;
    s64 temp_s6;
    s8 *var_v1;
    u8 *temp_s7;
    u8 temp_s1;
    u8 temp_s2;

    u8 temp_v1;

    var_v0 = 0xC;
    var_v1 = (s8 *)(frame + 0xF0);
    if (var_v1 != NULL) {
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 != 0);
    }
    temp_s0 = how * 0xB;
    temp_s7 = D_006D7D20 + temp_s0;
    temp_s2 = *temp_s7;
    temp_s1 = D_00306590.unk1A != 1;
    var_s0 = FIELD((D_006D7D21 + temp_s0), u8, 0) + (func_001ADEF0(1) & 0xFFFF & FIELD((D_006D7D22 + temp_s0), u8, 0));
    func_0018F7C0((f32 *)(frame + 0xB0));
    temp_s6 = (s16)(heading);
    func_00340210(0, (s32)temp_s6, 0, (Mat44 *) (frame + 0xB0));
    do {
        temp_v0 = func_00620B70(temp_s2 & 0xFFFF);
        if (temp_v0 != NULL) {
            func_00621600(temp_v0, (u16)temp_s2, 0);
            temp_v0->unk0 = 1;
            temp_v0->unk1 = 0;
            temp_v0->kind = 0x19;
            temp_v0->update = func_0055F560;
            temp_v0->draw = D_00341EB0;
            temp_v0->kind = 0x19;
            temp_v0->unk5 = temp_s1;
            temp_v0->flags = 0x8193;
            temp_v0->unk1F4 = D_00363950;
            temp_v0->unkD8[0] = FIELD(pos, f32, 0);
            temp_v0->unkD8[1] = FIELD(pos, f32, 4);
            temp_v0->unkD8[2] = FIELD(pos, f32, 8);
            temp_v0->mtx = NULL;
            temp_v0->unk32 = (u8)how;
            temp_v0->unk234 = (s32)temp_s6;
            if (how == 5) {
                var_f0 = 70.0f;
                var_f1 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 201);
            } else {
                var_f0 = 50.0f;
                var_f1 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 101);
            }
            temp_hi = (s32)(func_001ADEF0(1) & 0xFFFF) % 101;
            temp_v0->pos.y = temp_v0->unkD8[1] + (var_f1 - var_f0);
            temp_f20 = (f32)temp_hi - 50.0f;
            temp_v1 = FIELD((temp_s7 + (func_001ADEF0(1) & 0xFFFF & 7)), u8, 3);
            if (temp_s1 == 0) {
                temp_v0->pos.x = temp_v0->unkD8[0];
                temp_v0->pos.z = temp_v0->unkD8[2] + temp_f20;
                temp_v0->unk4 = temp_v1;
                temp_v0->unk30 = temp_v1;
            } else {
                temp_v0->pos.x = temp_v0->unkD8[0] + temp_f20;
                temp_v0->pos.z = temp_v0->unkD8[2];
                temp_v0->unk4 = 0;
                temp_v0->unk30 = 0;
                if ((s32)temp_v1 >= 0) {
                    var_f1_2 = (f32)temp_v1;
                } else {
                    var_f1_2 = 2.0f * (f32)((temp_v1 >> 1) | (temp_v1 & 1));
                }
                temp_f0 = var_f1_2 / 10.0f;
                temp_v0->unkB4[2] = temp_f0;
                temp_v0->unkB4[1] = temp_f0;
                temp_v0->unkB4[0] = temp_f0;
                if (how == 5) {
                    temp_v0->vel[0] = (f32)(func_001ADEF0(1) & 0xFFFF & 7);
                    if (temp_f20 < 0.0f) {
                        temp_v0->vel[0] = -temp_v0->vel[0];
                    }
                    temp_v0->vel[1] = (f32)(func_001ADEF0(1) & 0xFFFF & 3);
                    temp_v0->vel[2] = 1.0f + (f32)(func_001ADEF0(1) & 0xFFFF & 0xF);
                    func_00191410(temp_v0->vel, (const f32 *)(frame + 0xB0));
                }
            }
        }
        var_s0 -= 1;
    } while (var_s0 != 0);
    if (how == 4) {
        func_00620DA0(NULL, pos, 0, 0x2D, 0, 0x1A193);
    }
}



void *func_00595CD0(s32 arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0;

    temp_v0 = func_00590BF0(0);
    if (temp_v0 == NULL) {
        return temp_v0;
    }
    FIELD(temp_v0, s8, 0x30) = 0x80;
    FIELD(temp_v0, s8, 0x31) = 0;
    FIELD(temp_v0, s8, 0x3D) = 0;
    FIELD(temp_v0, s8, 0x32) = 3;
    memcpy(temp_v0, arg1, 0x20);
    FIELD(temp_v0, s32, 0x20) = arg2;
    FIELD(temp_v0, s32, 0x24) = arg3;
    memset((u8 *)temp_v0 + 0x40, 0, 0x80);
    FIELD(temp_v0, s32, 0x40) = arg0;
    FIELD(temp_v0, s8, 0x3C) = 1;
    FIELD(temp_v0, s16, 0x4A) = 0xFFFF;
    return temp_v0;
}


void *func_00595D90(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0;

    temp_v0 = func_00590BF0(0);
    if (temp_v0 == NULL) {
        return temp_v0;
    }
    FIELD(temp_v0, s8, 0x30) = 0x81;
    FIELD(temp_v0, s8, 0x31) = 7;
    FIELD(temp_v0, s8, 0x3D) = 0;
    FIELD(temp_v0, s8, 0x32) = 1;
    memcpy(temp_v0, arg1, 0x20);
    FIELD(temp_v0, s32, 0x20) = arg2;
    FIELD(temp_v0, s32, 0x24) = arg3;
    memset((u8 *)temp_v0 + 0x40, 0, 0x80);
    FIELD(temp_v0, u8, 0x44) = (u8)FIELD(arg0, u8, 0x240);
    FIELD(temp_v0, u8 *, 0x40) = arg0;
    FIELD(temp_v0, s8, 0x3C) = 1;
    return temp_v0;
}


void *func_00595E60(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s8 arg4) {
    u8 *temp_v0;

    temp_v0 = func_00590BF0(0);
    if (temp_v0 == NULL) {
        return temp_v0;
    }
    FIELD(temp_v0, s8, 0x30) = 0x82;
    FIELD(temp_v0, s8, 0x31) = 0;
    FIELD(temp_v0, s8, 0x3D) = 0;
    FIELD(temp_v0, s8, 0x32) = 1;
    memcpy(temp_v0, arg1, 0x20);
    FIELD(temp_v0, s32, 0x20) = arg2;
    FIELD(temp_v0, s32, 0x24) = arg3;
    memset((u8 *)temp_v0 + 0x40, 0, 0x80);
    FIELD(temp_v0, u8, 0x44) = (u8)FIELD(arg0, u8, 0x240);
    FIELD(temp_v0, s8, 0x45) = arg4;
    FIELD(temp_v0, u8 *, 0x40) = arg0;
    FIELD(temp_v0, s8, 0x3C) = 1;
    return temp_v0;
}


void *func_00595F30(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0;

    temp_v0 = func_00590BF0(0);
    if (temp_v0 == NULL) {
        return temp_v0;
    }
    FIELD(temp_v0, s8, 0x30) = 0x83;
    FIELD(temp_v0, s8, 0x31) = 0;
    FIELD(temp_v0, s8, 0x3D) = 1;
    FIELD(temp_v0, s8, 0x32) = 1;
    memcpy(temp_v0, arg1, 0x20);
    FIELD(temp_v0, s32, 0x20) = arg2;
    FIELD(temp_v0, s32, 0x24) = arg3;
    memset((u8 *)temp_v0 + 0x40, 0, 0x80);
    FIELD(temp_v0, u8, 0x44) = (u8)FIELD(arg0, u8, 0x240);
    FIELD(temp_v0, u8 *, 0x40) = arg0;
    FIELD(temp_v0, s8, 0x3C) = 1;
    return temp_v0;
}







s32 func_0065B420(u32 *args) {
    D_003AEF84[*args].on = 1;
    return 0;
}


s32 func_0065B460(u32 *args) {
    D_003AEF84[*args].on = 0;
    return 0;
}


s32 func_0065B510(u32 *args) {
    if (*D_003AEF55 == FIELD(args, u8, 0)) {
        *D_003AEF56 = 0;
        D_003AEF84[*D_003AEF55].on = 0;
    }
    return 0;
}

#endif

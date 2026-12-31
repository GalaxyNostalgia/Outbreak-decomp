#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "item.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "mapmenu.h"
#include "model.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

ItemInfo *func_00583E30(u8 i);
extern Vec3 D_006D6D90;
extern Vec3 D_006D7840;
extern f32 D_00239D30;
extern f32 D_006D7600[][3];
extern f32 D_006D7810[][3];
extern f32 D_006D7860[3];
extern f32 D_006D7880[][3];
extern f32 D_006D78B0[3];
extern f32 D_006D78C0[3];
extern s16 D_006DC4E0[];
extern s16 D_006DC4E8[];
extern s16 D_006DC4F0[];
extern s32 D_00720B84;
extern s32 D_00720B88;
extern s8 D_0023B228[];
extern s8 D_00723F94;
extern u8 *D_006FE520[];
extern u8 D_003876D0[];
extern u8 D_003876D4[];
extern u8 D_00389740[0x10];
extern u8 D_00389741;
extern u8 D_00389742;
extern u8 D_00389744[];
extern u8 D_00389745;
extern u8 D_006D54C8[];
extern u8 D_006D5950[];
extern u8 D_006DC150[];
extern u8 D_0071A075[];
extern u8 D_00720B82;
extern u8 D_00720B8C;
extern u8 D_00720B92;
extern u8 D_00720B98;
extern u8 D_00720B9F;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA2;
extern u8 D_00720BA3;
extern u8 D_00720BD5[];
extern u8 D_00720BE1;
extern u8 D_00720BE5;
extern u8 D_00723F96;
extern u8 D_00723F97;
extern u8 D_00723F98;
extern u8 D_00723F9C;
extern void (*D_006D67AC[])(s32 a0);
extern void (*D_006D67B0[])(s32 a0);
s16 func_00583880(u8 a, u8 b);
s32 F2_func_0059B090(DrawObjFull *arg0, u8 *arg1);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001AF5C0(DrawObjFull *o);
s32 func_005846A0(u8 i, s16 id);
s32 func_005924E0(void *z, DrawObjFull *o);
s32 func_005C0F30(DrawObjFull *o, u8 what);
s32 func_005C2250(DrawObjFull *o);
s32 func_0061B360(DrawObjFull *o);
s32 func_0061C490(DrawObjFull *o, u8 set);
s32 func_0061C4F0(DrawObjFull *o, u8 set);
s32 func_0061C590(DrawObjFull *o, u8 set);
s32 func_0061C650(DrawObjFull *o, u8 set);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_006A2080(void *e);
s32 func_006A20A0(void *e);
s32 func_006A23D0(void *e, void *m);
s32 func_006A29D0(void *e, void *m, s8 a);
s32 func_006A2AB0(void *e, void *m, s8 a);
s32 func_006A2BE0(void *e, void *m, s8 a, s8 *route);
s32 func_006AEE70(s32 i, s32 extra);
s32 func_006AF0C0(MapScreen *m, u8 *sel, s32 max);
s32 func_006AF450(s32 i);
s32 func_006AFBE0(MenuItem *e);
s32 func_006B0990(DrawObjFull *o, s32 k);
s32 func_006B0A40(MenuItem *e);
s32 func_006B1CB0(s32 flags, s32 index, s32 id);
s32 func_006B3200(u16 pad);
s8 *func_006A1ED0(EnemySet *e);
s8 func_00582970(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);
s8 func_006A1F80(s8 room, s8 *list);
u8 func_005B8050(Thing *t);
u8 func_005C6120(u8 kind, u8 act);
u8 func_006B9940(s32 k, DrawObjFull *o, u8 *slot);
void *memset(void *p, s32 c, u32 n);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_001918A0(f32 *dst, const f32 *src);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B6ED0(void);
void func_001B6EE0(void);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_005402F0(DrawObjFull *o, u8 model, u8 how);
void func_0054ECE0(DrawObjFull *o);
void func_005595F0(DrawObjFull *o);
void func_00576CC0(void *e, f32 *pos);
void func_00577EE0(Thing *t);
void func_00588D30(s8 arg0, s8 arg1, s32 arg2, s32 arg3);
void func_005947C0(Zone *z);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005C15E0(DrawObjFull *p);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2DC0(Thing *t, s8 step);
void func_005F37D0(Actor *a);
void func_005F9020(DrawObjFull *o);
void func_00600BA0(DrawObjFull *o);
void func_0062C1D0(Actor *a);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_006994D0(Actor *a);
void func_006A1660(Thing *t);
void func_006A2010(void *e, void *m);
void func_006A20F0(void *e, void *m);
void func_006A2240(void *e, void *m, s32 hp, u8 flags, s8 *leg, u8 n);
void func_006A2870(void *e, void *m);
void func_006A2D30(void *e, s8 *route, s8 n, s8 *out);
void func_006AD910(void);
void func_006ADE30(ItemSlot *s, MenuItem *e);
void func_006AE0F0(s32 player);
void func_006AE930(void);
void func_006AEA40(s32 idx, u8 *out, s32 player, s32 which, s32 second);
void func_006AF180(MapScreen *m, s32 max, u8 *sel);
void func_006AF4A0(void);
void func_006AF4C0(void);
void func_006B1C60(void);
void func_006B1D00(void);
void func_006B3000(DrawObjFull *o, u8 *slot);
void func_006B95C0(void);
void func_006B9910(void);
void func_006B9930(DrawObjFull *o, s32 pad, s32 repeat);

void func_005947C0(Zone *z) {
    u8 frame[0xF0];
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    u8 var_s3;

    u8 *temp_s0;

    FIELD((frame + 0xA0), s64, 0) = (s64)FIELD(&D_006D6D90, s64, 0);
    FIELD((frame + 0xA0), f32, 8) = (f32)D_006D6D90.z;
    temp_s0 = z->who;
    if (FIELD(temp_s0, u8, 2) == 0) {
        var_s3 = 0;
        if (func_001AF4D0() == 1) {
            var_s3 = FIELD(temp_s0, u8, 3);
        }
        func_00340310(0, (s16)z->unk48, 0, (f32 *)(frame + 0x60));
        func_0018FAB0((f32 *)(frame + 0xC0), &D_00470090.partMtx[FIELD(z, s32, 0x78)]);
        switch (z->unk4C) {
        case 2:
            FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
            func_001913A0((f32 *)(frame + 0xE0), D_006D7810[FIELD(temp_s0, u8, 0xBB1)], (const f32 *)(frame + 0x60));
            func_003404F0((f32 *)(frame + 0xB0), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
            func_00191750((f32 *)(frame + 0xE0));
            func_00340310(0, FIELD(temp_s0, s16, 0x92), 0, (f32 *)(frame + 0x60));
            func_001913A0((f32 *)(frame + 0xD0), (const f32 *)(frame + 0xA0), (const f32 *)(frame + 0x60));
            if (func_001917C0((const f32 *)(frame + 0xE0), (const f32 *)(frame + 0xD0)) <= 0.0f) {
                func_001918A0((f32 *)((u8 *)temp_s0 + 0xABC), (f32 *)(frame + 0xB0));
            case 0xC:
            case 0xB:
            case 0xA:
            case 9:
            case 8:
            case 7:
            case 6:
            case 5:
            case 1:
            case 0x10:
            case 0xF:
block_91:
                func_00540CC0((DrawObjFull *) temp_s0, (u8)FIELD(z, s8, 0x4C));
            }
            break;
        case 3:
            temp_s4 = FIELD(z, s32, 0x54);
            temp_s2 = var_s3 * 0xAA0;
            temp_s3 = temp_s4 * 0x110;
            memset(&D_00387670[var_s3][temp_s4], 0, 0x110);
            func_00588D30(temp_s4 & 0xFF, 4, (s32) *D_006D67B0, (s32)FIELD(temp_s0, u8, 3));
            FIELD((temp_s3 + (D_003876D0 + temp_s2)), s32, 0) = FIELD(z, s32, 0x50);
            FIELD((temp_s3 + (D_003876D4 + temp_s2)), Zone *, 0) = z;
            return;
        case 4:
            temp_s2_2 = FIELD(z, s32, 0x54);
            temp_s3_2 = var_s3 * 0xAA0;
            temp_s4_2 = temp_s2_2 * 0x110;
            memset(&D_00387670[var_s3][temp_s2_2], 0, 0x110);
            func_00588D30(temp_s2_2 & 0xFF, 3, (s32) *D_006D67AC, (s32)FIELD(temp_s0, u8, 3));
            FIELD((temp_s4_2 + (D_003876D0 + temp_s3_2)), s32, 0) = FIELD(z, s32, 0x50);
            FIELD((temp_s4_2 + (D_003876D4 + temp_s3_2)), Zone *, 0) = z;
            return;
        case 0xE:
            if (F2_func_0059B090((DrawObjFull *) temp_s0, (u8 *) &z->unk50) != 0) {
                FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
                FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
                FIELD(temp_s0, s8, 0xAB9) = 0x13;
                func_001913A0((f32 *)(frame + 0xE0), &D_006D7840.x, (const f32 *)(frame + 0x60));
                func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
                switch (FIELD(z, s32, 0x50)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x54), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, 0);
                    }
                    break;
                }
                switch (FIELD(z, s32, 0x58)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x5C), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, 0);
                    }
                    break;
                }
                goto block_91;
            }
            break;
        case 0xD:
            if (F2_func_0059B090((DrawObjFull *) temp_s0, (u8 *) &z->unk50) != 0) {
                FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
                FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
                FIELD(temp_s0, s8, 0xAB9) = 0x13;
                func_001913A0((f32 *)(frame + 0xE0), D_006D7860, (const f32 *)(frame + 0x60));
                func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
                switch (FIELD(z, s32, 0x50)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x54), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, 0);
                    }
                    break;
                }
                switch (FIELD(z, s32, 0x58)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x5C), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, 0);
                    }
                    break;
                }
                goto block_91;
            }
            break;
        case 0x1A:
        case 0x1B:
            FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
            func_001913A0((f32 *)(frame + 0xE0), D_006D7880[FIELD(temp_s0, u8, 0xBB1) + ((z->unk4C - 0x1A) * 2)], D_00470090.partMtx[FIELD(z, s32, 0x78)].m[0]);
            func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
            goto block_91;
        case 0x1F:
            FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
            func_001913A0((f32 *)(frame + 0xE0), D_006D78B0, D_00470090.partMtx[FIELD(z, s32, 0x78)].m[0]);
            func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
            goto block_91;
        case 0x21:
            FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
            FIELD(temp_s0, s8, 0xAB9) = 0x2E;
            func_0018FAB0((f32 *)(frame + 0xC0), &D_00470090.partMtx[FIELD(z, s32, 0x78)]);
            func_001913A0((f32 *)(frame + 0xE0), D_006D7600[z->unk44], D_00470090.partMtx[FIELD(z, s32, 0x78)].m[0]);
            func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
            switch (FIELD(z, s32, 0x50)) {
            case 1:
                func_005403E0(FIELD(z, s32, 0x54), 1);
                break;
            case 2:
                if (func_001AF4D0() == 1) {
                    func_005405F0((u32)FIELD(z, s32, 0x54), 1, FIELD(temp_s0, u8, 3));
                } else {
                    func_005405F0((u32)FIELD(z, s32, 0x54), 1, 0);
                }
                break;
            }
            switch (FIELD(z, s32, 0x58)) {
            case 1:
                func_005403E0(FIELD(z, s32, 0x5C), 1);
                break;
            case 2:
                if (func_001AF4D0() == 1) {
                    func_005405F0((u32)FIELD(z, s32, 0x5C), 1, FIELD(temp_s0, u8, 3));
                } else {
                    func_005405F0((u32)FIELD(z, s32, 0x5C), 1, 0);
                }
                break;
            }
            goto block_91;
        case 0x22:
            FIELD(temp_s0, s32, 0xAC8) = (s32)z->unk48;
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(z, s32, 0x78);
            func_001913A0((f32 *)(frame + 0xE0), D_006D78C0, D_00470090.partMtx[FIELD(z, s32, 0x78)].m[0]);
            func_003404F0((f32 *)(frame + 0xB0), (const f32 *)((Vec3 *) (frame + 0xC0)), (const f32 *)((Vec3 *) (frame + 0xE0)));
            func_00191750((f32 *)(frame + 0xE0));
            func_00340310(0, FIELD(temp_s0, s16, 0x92), 0, (f32 *)(frame + 0x60));
            func_001913A0((f32 *)(frame + 0xD0), (const f32 *)(frame + 0xA0), (const f32 *)(frame + 0x60));
            if (func_001917C0((const f32 *)(frame + 0xE0), (const f32 *)(frame + 0xD0)) <= 0.0f) {
                func_001918A0((f32 *)((u8 *)temp_s0 + 0xABC), (f32 *)(frame + 0xB0));
                switch (FIELD(z, s32, 0x50)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x54), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x54), 1, 0);
                    }
                    break;
                }
                switch (FIELD(z, s32, 0x58)) {
                case 1:
                    func_005403E0(FIELD(z, s32, 0x5C), 1);
                    break;
                case 2:
                    if (func_001AF4D0() == 1) {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, FIELD(temp_s0, u8, 3));
                    } else {
                        func_005405F0((u32)FIELD(z, s32, 0x5C), 1, 0);
                    }
                    break;
                }
                goto block_91;
            }
            break;
        }
    }
}



#endif

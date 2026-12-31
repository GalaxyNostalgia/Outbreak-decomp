#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "message.h"
#include "thanatos.h"
#include "thing.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull *D_0023BF28;
extern Vec3 D_006FD178;
extern char D_0070A230[];
extern f32 D_0023BE50;
extern f32 D_0023BE54;
extern f32 D_0023BF20;
extern f32 D_006E2498[];
extern f32 D_006E6CB0[][3];
extern u32 D_0023BE14;
extern u8 D_006D57D0[];
extern u8 D_006DC270[];
extern u8 D_00720990[];
f32 func_00634380(DrawObjFull *o, f32 *pos);
s32 func_001ACDD0(s32 n, const char *name);
s32 func_001AF540(DrawObjFull *o);
s32 func_005F3C30(Npc *n, DrawObjFull *p);
s32 func_0061C090(DrawObjFull *o);
s32 func_0061C4F0(DrawObjFull *o, u8 set);
s32 func_0061C590(DrawObjFull *o, u8 set);
s32 func_0061C650(DrawObjFull *o, u8 set);
s32 func_0061CD90(DrawObjFull *o, u8 set);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_006567C0(Thing *t, s32 motion);
s32 func_0065BEC0(u32 *args);
s32 func_006AB470(s32 part, s32 room);
s32 func_006CF160(u32 *args);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *obj, s32 go);
s32 sprintf(char *s, const char *f, ...);
s8 func_006C4850(u16 room, f32 *pos);
u8 func_00558260(DrawObjFull *o, s16 turn);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_007E94E0(DrawObjFull *arg0, s32 arg1);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_005579C0(DrawObjFull *o, u8 next);
void func_00557A20(DrawObjFull *o);
void func_00565B30(DrawObjFull *o, s32 how);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A5FC0(DrawObjFull *obj);
void func_005A9D20(void);
void func_005BB710(s32 slot, DrawObjFull *obj);
void func_005BDFF0(DrawObjFull *o, void *m);
void func_005C0720(DrawObjFull *o, MsgSet *s, s32 high);
void func_005F3C90(Npc *n);
void func_005FB100(DrawObjFull *o);
void func_00606030(void);
void func_00631CA0(DrawObjFull *o);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00635920(DrawObjFull *o);
void func_0063DFB0(DrawObjFull *o);
void func_0064A980(DrawObjFull *o, u16 chr, u16 text, u16 line);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_00657EE0(Thing *t);
void func_00658520(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00659AE0(Thing *t);
void func_0069F060(Thing *t);
void func_0069F120(Thing *t);
void func_0069F5C0(Thing *t);
void func_00823340(DrawObjFull *obj, u16 v);
void func_00827130(f32 *out, s32 id, s32 place);
void func_0082A690(DrawObjFull *obj, u16 v);

void func_005F3C90(Npc *n) {
    DrawObjFull *var_a1;
    DrawObjFull *var_a1_3;
    DrawObjFull *var_a1_4;
    DrawObjFull *var_a2_2;
    DrawObjFull *var_s0;
    DrawObjFull *var_s2_3;
    DrawObjFull *var_s2_4;
    DrawObjFull *var_s2_5;
    DrawObjFull *var_s2_6;
    DrawObjFull *var_s3;
    DrawObjFull *var_s3_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f20_3;
    f32 var_f20_4;
    f32 var_f20_5;
    f32 var_f20_6;
    s32 temp_v0;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s2;
    s32 var_s2_2;

    var_s0 = NULL;
    switch (n->unkFCD) {
    case 0:
        var_a2 = 0;
        var_a1 = D_00476DD0;
loop_8:
        if (var_a2 >= 8) {
        } else if ((var_a1->active != 0) && (var_a1->unk1E2 == n->unk1E2) && (var_a1->kind == n->unkFF6)) {
            var_s0 = var_a1;
        } else {
            var_a2 += 1;
            var_a1 = (DrawObjFull *)((u8 *)var_a1 + 0x1100);
            goto loop_8;
        }
        break;
    case 1:
        var_a1_2 = 0;
        var_a2_2 = D_00476DD0;
loop_16:
        if (var_a1_2 >= 8) {
        } else if ((var_a2_2->active != 0) && (var_a2_2->unk1E2 == n->unk1E2) && (var_a2_2->unkB98 == n->unkFF6)) {
            var_s0 = var_a2_2;
        } else {
            var_a1_2 += 1;
            var_a2_2 = (DrawObjFull *)((u8 *)var_a2_2 + 0x1100);
            goto loop_16;
        }
        break;
    case 2:
        var_a1_3 = D_0023BE04;
loop_23:
        if (var_a1_3 == NULL) {
        } else if ((var_a1_3->active != 0) && (var_a1_3->unkBB4 == n->unkFF6)) {
            var_s0 = var_a1_3;
        } else {
            var_a1_3 = var_a1_3->next;
            goto loop_23;
        }
        break;
    case 3:
        var_a1_4 = D_0023BDF4;
loop_30:
        if (var_a1_4 == NULL) {
        } else if ((var_a1_4->active != 0) && (var_a1_4->kind == n->unkFF6)) {
            var_s0 = var_a1_4;
        } else {
            var_a1_4 = var_a1_4->next;
            goto loop_30;
        }
        break;
    case 4:
        var_f20 = n->unkFD8;
        var_s3 = D_00476DD0;
        var_s2 = 0;
        do {
            if ((var_s3->active != 0) && (var_s3->unk1E2 == n->unk1E2)) {
                temp_v0 = func_005F3C30(n, var_s3);
                if (temp_v0 == 0) {
                    temp_f0 = func_00634380((DrawObjFull *) n, var_s3->unk38);
                    if (!(var_f20 <= temp_f0)) {
                        var_f20 = temp_f0;
                        var_s0 = var_s3;
                    }
                } else if (temp_v0 == 1) {
                    var_s0 = &D_00476DD0[(u16)n->unkC66];
                }
            }
            var_s2 += 1;
            var_s3 = (DrawObjFull *)((u8 *)var_s3 + 0x1100);
        } while (var_s2 < 8);
        break;
    case 5:
        var_f20_2 = n->unkFD8;
        var_s3_2 = D_00476DD0;
        var_s2_2 = 0;
        do {
            if ((var_s3_2->active != 0) && (var_s3_2->unk1E2 == n->unk1E2)) {
                temp_f0_2 = func_00634380((DrawObjFull *) n, var_s3_2->unk38);
                if (var_f20_2 < temp_f0_2) {
                    var_f20_2 = temp_f0_2;
                    var_s0 = var_s3_2;
                }
            }
            var_s2_2 += 1;
            var_s3_2 = (DrawObjFull *)((u8 *)var_s3_2 + 0x1100);
        } while (var_s2_2 < 8);
        break;
    case 8:
        var_s2_3 = D_0023BDF4;
        var_f20_3 = (f32)0x2710;
        while (var_s2_3 != NULL) {
            if ((var_s2_3->active != 0) && !(D_0071A030[var_s2_3->unkB98].unk45 & 1)) {
                temp_f0_3 = func_00634380((DrawObjFull *) n, var_s2_3->unk38);
                if (!(var_f20_3 <= temp_f0_3)) {
                    var_f20_3 = temp_f0_3;
                    var_s0 = var_s2_3;
                }
            }
            var_s2_3 = var_s2_3->next;
        }
        break;
    case 9:
        var_f20_4 = 0.0f;
        var_s2_4 = D_0023BDF4;
        while (var_s2_4 != NULL) {
            if (var_s2_4->active != 0) {
                temp_f0_4 = func_00634380((DrawObjFull *) n, var_s2_4->unk38);
                if (!(var_f20_4 <= temp_f0_4)) {
                    var_f20_4 = temp_f0_4;
                    var_s0 = var_s2_4;
                }
            }
            var_s2_4 = var_s2_4->next;
        }
        break;
    case 6:
        var_s2_5 = D_0023BE04;
        var_f20_5 = (f32)0x2710;
        while (var_s2_5 != NULL) {
            if (var_s2_5->active != 0) {
                temp_f0_5 = func_00634380((DrawObjFull *) n, var_s2_5->unk38);
                if (!(var_f20_5 <= temp_f0_5)) {
                    var_f20_5 = temp_f0_5;
                    var_s0 = var_s2_5;
                }
            }
            var_s2_5 = var_s2_5->next;
        }
        break;
    case 7:
        var_f20_6 = 0.0f;
        var_s2_6 = D_0023BE04;
        while (var_s2_6 != NULL) {
            if (var_s2_6->active != 0) {
                temp_f0_6 = func_00634380((DrawObjFull *) n, var_s2_6->unk38);
                if (!(var_f20_6 <= temp_f0_6)) {
                    var_f20_6 = temp_f0_6;
                    var_s0 = var_s2_6;
                }
            }
            var_s2_6 = var_s2_6->next;
        }
        break;
    case 0xA:
        var_s0 = (DrawObjFull *) n->unk24;
        break;
    }
    n->unk1024 = var_s0;
}


void func_00557A20(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006D57D0 + (((o->act[1] == 0xD0) ? 3 : 4) * 8)));
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        switch ((func_00558260(o, (s16)((s16)(((o->act[1] == 0xD0) ? 0xC000 : 0x4000)))) & 0xFF)) {
        case 0:
        case 4:
            func_0055C030((Thing *) o, 1.0f);
            break;
        case 1:
            o->act[2] = 3;
            o->unkC40[0] = D_0023BE50;
            func_0055C030((Thing *) o, 1.0f);
            func_005579C0(o, 4);
            break;
        case 2:
            o->act[2] = 5;
            o->unkC40[0] = D_0023BE54;
            func_0055C030((Thing *) o, 1.0f);
            func_005579C0(o, 6);
            break;
        case 3:
            func_0055C030((Thing *) o, 1.0f);
            o->unk4E4[0] = 0.0f;
            o->unk4E4[1] = 0.0f;
block_28:
            o->unk4E4[2] = 0.0f;
        default:
            break;
        }
        break;
    case 3:
        func_0055C030((Thing *) o, 1.0f);
        func_005579C0(o, 4);
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0xD0) ? 0xD2 : 0xD3;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        goto block_28;
    case 5:
        func_0055C030((Thing *) o, 1.0f);
        func_005579C0(o, 6);
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0xD0) ? 0xD4 : 0xD5;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        goto block_28;
        break;
    }
}

#endif

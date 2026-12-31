#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "message.h"
#include "motion.h"
#include "npc.h"
#include "script.h"
#include "task.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
extern u8 D_006E4A10[];
void func_00551590(u8 how, u8 id, void *o);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_00636F60(DrawObjFull *o);

typedef struct {
    u8 m[4];
} Motions4;

ItemInfo *func_00583E30(u8 i);
Npc *func_006510E0(s32 back);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
extern DrawObjFull *D_0023BE04;
extern Motions4 D_0023AE18;
extern MsgWork *D_0023BE7C;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 F2_D_0024928C;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_007195E0[][3];
extern s16 D_0023BDFC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_0070F540[2][10];
extern s16 F2_D_00249DF4;
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0073C530;
extern s32 *D_00217084[];
extern s32 F2_D_0024B1F4;
extern s8 F2_D_0024B1DC;
extern u16 D_0048AFB4[][6];
extern u32 D_0023BE14;
extern u8 D_0023A8F0[];
extern u8 D_003E8230[][0x1170];
extern u8 D_004747C1[];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_006D6D70[];
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006DAE00[];
extern u8 D_006F7B20[];
extern u8 D_0071A054[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A075[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_00308096;
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern u8 F2_D_0071CA50[];
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
extern u8 F2_D_00726CF0[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
extern void (*D_006D5C30[])(s32 a0);
extern void (*F2_D_00720238[])(s32 a0);
extern void (*F2_D_00720258[])(s32 a0, s32 a1);
extern void *D_00360AE0[16][7];
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 func_00191B50(f32 y, f32 x);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001ABE10(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);


s32 func_0060E0D0(Thing *t, u16 *list);





s32 func_00679430(Thing *t);
s32 func_0068A0B0(Npc *n);
s8 func_005B8940(Thing *t);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_00542290(Obj250L *p);
void *memset(void *p, s32 c, u32 n);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_005677F0(u8 *arg0);
void F2_func_005C2DA0(void);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00658A80(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_00675710(Thing *arg0);
void F2_func_00675730(Thing *arg0);
void F2_func_00683BF0(Thing *arg0);
void F2_func_00684150(Thing *arg0);
void F2_func_00684390(Thing *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00542030(Obj250L *p);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_00554600(Thing *t, s32 n);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_00561160(void *obj, u16 id);
void func_00562F10(ItemObj *o);
void func_00590B40(s32 a);
void func_005921B0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00593FA0(void *a);
void func_005A8B10(Task *t);
void func_005A8D50(Zone *z);
void func_005AF010(Thing *t, s8 n);
void func_005DDFB0(Thing *t);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00621540(Obj250L *p);
void func_006726A0(Thing *t);
void func_00674D70(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_00683590(void *o, u8 n);

void func_00550220(u8 how, u8 id, DrawObjFull *o) {
    u8 frame[0x50];
    Zone *var_a1;
    Zone *var_s0;
    f32 *temp_a0_4;
    s32 *temp_a1;
    s32 temp_a0_5;

    u8 var_v0;

    if (D_0023BD88 != 0x80) {
        var_a1 = D_0023BD90;
        var_s0 = NULL;
        while (var_a1 != NULL) {
            if (var_a1->kind != 0) {
            } else if (var_a1->u.id != (id & 0xFF)) {
            } else {
                var_s0 = var_a1;
            }
            var_a1 = var_a1->next;
        }
        if (var_s0 != NULL) {
            func_0018FAB0(o->unk38, &D_00470090.partMtx[var_s0->unk4C]);
            switch (o->type) {
            case 0:
                if (D_0048BF60.unk64 != 0) {
                    func_001913A0((f32 *)(frame + 0x40), D_006D7600[FIELD(var_s0, s32, 0x54)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                } else {
                    o->unkABB = (s8)var_s0->unk4C;
                    if (o->kind == D_0048BF60.unk1D) {
                        *(D_0048AFB2 + (D_00306590.unk1C * 0xC)) |= (1 << (s32)var_s0->u.id) & 0xFFFF;
                    }
                    switch (FIELD(var_s0, s32, 0x60)) {
                    case 2:
                        break;
                    case 0:
                        func_00540700((s32)D_00306590.unk1C, (s32)var_s0->u.id, 3);
                        func_00540700(var_s0->unk44, var_s0->unk48, 3);
                        if (*D_0048AFB4[D_00306590.unk1C] & (1 << (s32)var_s0->u.id)) {
                            o->unkACC = 140.0f;
                            o->unkAB9 = D_0023A8F0[FIELD(var_s0, s32, 0x50)] + 0x1F;
                        } else if (((how & 0xFF) == 5) && (o->kind == D_0048BF60.unk1D)) {
                            o->unkACC = 140.0f;
                            o->unkAB9 = D_0023A8F0[FIELD(var_s0, s32, 0x50)] + 0x1F;
                        } else {
                            o->unkAB9 = D_0023A8F0[FIELD(var_s0, s32, 0x50)] + 1;
                            func_00590B40(2);
                        }
                        break;
                    case 1:
                        if ((how & 0xFF) == 5) {
                            if (o->kind == D_0048BF60.unk1D) {
                                o->unkACC = 140.0f;
                                o->unkAB9 = 0x2F;
                            } else {
                                goto block_33;
                            }
                        } else {
block_33:
                            o->unkACC = 140.0f;
                            o->unkAB9 = 0x1A;
                            func_00590B40(2);
                        }
                        break;
                    case 3:
                        if ((how & 0xFF) == 5) {
                            if (o->kind == D_0048BF60.unk1D) {
                                o->unkACC = 140.0f;
                                o->unkAB9 = 0x30;
                            } else {
                                goto block_38;
                            }
                        } else {
block_38:
                            o->unkACC = 140.0f;
                            o->unkAB9 = 0x29;
                            func_00590B40(2);
                        }
                        break;
                    }
                    if ((o->unkAB9 == 0x1A) || (o->unkAB9 == 0x29)) {
                        func_001913A0((f32 *)(frame + 0x40), D_006D7630[FIELD(var_s0, s32, 0x50)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                    } else {
                        func_001913A0((f32 *)(frame + 0x40), D_006D7600[FIELD(var_s0, s32, 0x50)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                    }
                }
            default:
                temp_a0_4 = o->unk38;
                func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) (frame + 0x40)));
                temp_a0_5 = FIELD(var_s0, s32, 0x58);
                o->unkAC8 = temp_a0_5;
                o->unk92 = (s16)temp_a0_5;
                o->unkABC[0] = o->unk38[0];
                o->unkABC[1] = o->unk38[1];
                o->unkABC[2] = o->unk38[2];
                o->unkAB8 = 1;
                break;
            case 1:
                o->unkABB = (s8)var_s0->unk4C;
                o->unkAB9 = D_0023A8F0[FIELD(var_s0, s32, 0x50)] + 1;
                func_001913A0((f32 *)(frame + 0x40), D_006D7600[FIELD(var_s0, s32, 0x50)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                temp_a0_4 = o->unk38;
                func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) (frame + 0x40)));
                temp_a0_5 = FIELD(var_s0, s32, 0x58);
                o->unkAC8 = temp_a0_5;
                o->unk92 = (s16)temp_a0_5;
                o->unkABC[0] = o->unk38[0];
                o->unkABC[1] = o->unk38[1];
                o->unkABC[2] = o->unk38[2];
                o->unkAB8 = 1;
                break;
            case 2:
                if ((o->kind == 1) || (o->kind == 0x29) || (o->kind == 0x16) || (o->kind == 0x2B) || (o->kind == 0x2D)) {
                    o->unkABB = (s8)var_s0->unk4C;
                    switch (FIELD(var_s0, s32, 0x60)) {
                    case 2:
                        break;
                    case 0:
                        temp_a1 = (s32 *)var_s0->u.id;
                        if (FIELD((D_004747C1 + ((s32)(((s32)temp_a1 * 2) + (u8 *)temp_a1) << 5)), u8, 0) == 0) {
                            if (((how & 0xFF) == 5) || (*D_0048AFB4[D_00306590.unk1C] & (1 << (s32)temp_a1))) {
                                goto block_58;
                            }
                            var_v0 = D_0023A8F0[FIELD(var_s0, s32, 0x50)] + 1;
block_62:
                            o->unkAB9 = var_v0;
                        } else {
block_58:
                            o->unkAB9 = 7;
                            o->unkACC = 168.0f;
                        }
                        break;
                    case 1:
                        var_v0 = 0x1A;
                        o->unkACC = 168.0f;
                        goto block_62;
                    case 3:
                        var_v0 = 0x29;
                        o->unkACC = 168.0f;
                        goto block_62;
                    }
                    switch (o->kind) {
                    case 0x2B:
                        if ((o->unkAB9 == 0x1A) || (o->unkAB9 == 0x29)) {
                            func_001913A0((f32 *)(frame + 0x40), D_006D7630[FIELD(var_s0, s32, 0x50)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                        } else {
                            func_001913A0((f32 *)(frame + 0x40), F2_D_007195E0[FIELD(var_s0, s32, 0x50)], D_00470090.partMtx[var_s0->unk4C].m[0]);
                        }
                        break;
                    case 0x29:
                        func_001913A0((f32 *)(frame + 0x40), (const f32 *)(F2_D_00719580 + (FIELD(var_s0, s32, 0x50) * 0xC)), D_00470090.partMtx[var_s0->unk4C].m[0]);
                        break;
                    default:
                        func_001913A0((f32 *)(frame + 0x40), (const f32 *)(F2_D_00719550 + (FIELD(var_s0, s32, 0x50) * 0xC)), D_00470090.partMtx[var_s0->unk4C].m[0]);
                        break;
                    }
                    temp_a0_4 = o->unk38;
                    func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) (frame + 0x40)));
                    temp_a0_5 = FIELD(var_s0, s32, 0x58);
                    o->unkAC8 = temp_a0_5;
                    o->unk92 = (s16)temp_a0_5;
                    o->unkABC[0] = o->unk38[0];
                    o->unkABC[1] = o->unk38[1];
                    o->unkABC[2] = o->unk38[2];
                    o->unkAB8 = 1;
                    break;
                }
                break;
            }
        }
    }
}


void func_005921B0(Zone *z) {
    u8 frame[0x80];
    u16 temp_v1_2;
    u8 temp_a0;

    u8 *temp_s0;

    temp_s0 = z->who;
    temp_a0 = FIELD(temp_s0, u8, 2);
    switch (temp_a0) {
    case 0:
        FIELD(temp_s0, s8, 0xAD0) = (s8)(z->u.id + 0x10);
        FIELD(temp_s0, s8, 0xAD1) = 0xFF;
        FIELD(temp_s0, s8, 0xAB8) = 1;
        FIELD(temp_s0, u8, 0xAB9) = (u8)D_006D6D70[z->unk6C];
        FIELD(temp_s0, s8, 0xABA) = 1;
        if (func_001AF540((DrawObjFull *) temp_s0) != 0) {
            D_0048BF60.unk35 = (u8)z->unk48;
            D_0048BF60.unk37 = 2;
            D_00306590.unk20 = D_00306590.unk1A;
            D_00306590.unk22 = (u16)z->unk44;
        }
        break;
    case 1:
        FIELD(temp_s0, s8, 0xAD0) = (s8)(z->u.id + 0x10);
        FIELD(temp_s0, s8, 0xAD1) = 0xFF;
        FIELD(temp_s0, s8, 0xAB8) = 1;
        FIELD(temp_s0, u8, 0xAB9) = (u8)D_006D6D70[z->unk6C];
        FIELD(temp_s0, s8, 0xABA) = 1;
        FIELD(temp_s0, s8, 0x1049) = (s8)z->unk48;
        FIELD(temp_s0, s8, 0x1171) = (s8)z->unk44;
        break;
    case 2:
        FIELD(temp_s0, s8, 0xAD0) = (s8)z->u.id;
        FIELD(temp_s0, s8, 0xAD1) = 0xFF;
        FIELD(temp_s0, s8, 0xAB8) = 1;
        FIELD(temp_s0, u8, 0xAB9) = (u8)D_006D6D70[z->unk6C];
        FIELD(temp_s0, s8, 0xABA) = 1;
        break;
    }
    switch (z->unk6C) {
    case 0:
        FIELD(temp_s0, s16, 0xAEA) = 0;
    case 7:
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x68);
        FIELD(temp_s0, f32, 0xABC) = (f32)FIELD(z, f32, 0x5C);
        FIELD(temp_s0, f32, 0xAC0) = (f32)FIELD(z, f32, 0x60);
        FIELD(temp_s0, f32, 0xAC4) = (f32)FIELD(z, f32, 0x64);
        FIELD(temp_s0, s32, 0xACC) = 0x43280000;
        break;
    case 8:
        FIELD(temp_s0, s16, 0xAEA) = 0;
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x68);
        FIELD(temp_s0, f32, 0xABC) = (f32)FIELD(z, f32, 0x5C);
        FIELD(temp_s0, f32, 0xAC0) = (f32)FIELD(z, f32, 0x60);
        FIELD(temp_s0, f32, 0xAC4) = (f32)FIELD(z, f32, 0x64);
        FIELD(temp_s0, s32, 0xACC) = 0;
        break;
    case 1:
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x68);
        func_00340310(0, (s16)FIELD(z, s32, 0x68), 0, (f32 *)(frame + 0x30));
        func_001913A0((f32 *)(frame + 0x70), D_006D7740[FIELD(temp_s0, u8, 0xBB1)], (const f32 *)(frame + 0x30));
        func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) &z->unk5A[1]), (const f32 *)((Vec3 *) (frame + 0x70)));
        break;
    case 2:
    case 4:
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x68);
        func_00340310(0, (s16)FIELD(z, s32, 0x68), 0, (f32 *)(frame + 0x30));
        func_001913A0((f32 *)(frame + 0x70), D_006D7760[FIELD(temp_s0, u8, 0xBB1)], (const f32 *)(frame + 0x30));
        func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) &z->unk5A[1]), (const f32 *)((Vec3 *) (frame + 0x70)));
        FIELD(temp_s0, s32, 0xACC) = 0x43280000;
        break;
    case 3:
    case 5:
        FIELD(temp_s0, s32, 0xAC8) = (s32)FIELD(z, s32, 0x68);
        func_00340310(0, (s16)FIELD(z, s32, 0x68), 0, (f32 *)(frame + 0x30));
        func_001913A0((f32 *)(frame + 0x70), D_006D7760[FIELD(temp_s0, u8, 0xBB1)], (const f32 *)(frame + 0x30));
        func_003404F0((f32 *)((u8 *)temp_s0 + 0xABC), (const f32 *)((Vec3 *) &z->unk5A[1]), (const f32 *)((Vec3 *) (frame + 0x70)));
        FIELD(temp_s0, s32, 0xACC) = 0x43280000;
        break;
    case 9:
        FIELD(temp_s0, s16, 0xAEA) = 0;
        F2_func_005440F0((u8 *) z, (u8 *) (frame + 0x70));
        FIELD(temp_s0, s32, 0xAC8) = (s32)((s16)(func_00346C50((const f32 *)((u8 *)temp_s0 + 0x38), (const f32 *)(frame + 0x70))));
        FIELD(temp_s0, f32, 0xABC) = (f32)FIELD(z, f32, 0x5C);
        FIELD(temp_s0, f32, 0xAC0) = (f32)FIELD(z, f32, 0x60);
        FIELD(temp_s0, f32, 0xAC4) = (f32)FIELD(z, f32, 0x64);
        FIELD(temp_s0, s32, 0xACC) = 0;
        break;
    }
    if ((FIELD(temp_s0, u8, 2) == 0) && (FIELD(temp_s0, u8, 3) == D_0048BF60.unk1D) && (FIELD(z, s8, 0x88) == 1)) {
        FIELD(z, s8, 0x88) = -1;
        temp_v1_2 = FIELD(z, u16, 0x84);
        func_00593920((s32)(temp_v1_2 & 0xF000) >> 0xC, temp_v1_2 & 0x1FF);
    }
}

#endif

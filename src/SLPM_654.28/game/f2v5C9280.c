#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "mapmenu.h"
#include "model.h"
#include "motion.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
void func_005ABBE0(f32 r, f32 *pos, void *o, s32 kind);
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

DrawObjFull *func_006350A0(DrawObjFull *o);
extern DrawObjFull *D_0023BE04;
extern Vec3 D_006D64F0;
extern Vec3 D_006D7840;
extern Vec3 D_006DC508;
extern f32 D_00239D30;
extern f32 D_00239DC8;
extern f32 D_006F4DC8[];
extern s16 D_0023BF0C;
extern s32 D_0048BEE8[];
extern s8 D_0048BF50[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_003967D6[][0x1E];
extern u16 F2_D_00249C60[];
extern u16 F2_D_00249C64[];
extern u32 D_0023BE14;
extern u32 D_006E6C70[];
extern u8 D_00476890[];
extern u8 D_0048BBE0[];
extern u8 D_0048BF51;
extern u8 D_006D57D0[];
extern u8 D_006D5978[];
extern u8 D_006D5990[];
extern u8 D_006DC120[];
extern u8 D_006DC140[];
extern u8 D_006DC148[];
extern u8 D_006DC1D0[];
extern u8 D_006DC2D0[];
extern u8 D_006DC320[];
extern u8 D_0070E2A0[];
f32 func_00192740(s32 motion);
f32 func_00636540(void);
f32 func_0067DAF0(u8 area);
s32 func_00192500(FlBone *root, u16 id);
s32 func_001925C0(FlBone *root, s32 motion, u16 id);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
s32 func_001AF0A0(void);
s32 func_001AF3C0(s32 i);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_00589C90(void);
s32 func_0058DC10(Npc *n);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s32 func_0062E6A0(DrawObjFull *o, u16 n, s8 how);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0064EC30(s32 n);
s32 func_00661930(u32 *args);
s32 func_0067DA50(s8 *item, f32 *p);
s8 func_00192760(s32 motion, f32 *out);
s8 func_00581230(u8 i, u16 who);
s8 func_005818B0(u8 ia, u8 ib);
s8 func_00585C20(s8 who, u8 item);
s8 func_00585DA0(s8 who);
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
u32 func_006366C0(DrawObjFull *o, f32 a);
u8 func_00634640(DrawObjFull *p, s32 a);
void *memset(void *p, s32 c, u32 n);
void F2_func_00585B80(s32 arg0, s32 arg1);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_001B7250(DrawObjFull *o, s32 se);
void func_00346B90(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_00557730(DrawObjFull *o);
void func_0055A440(DrawObjFull *o);
void func_0055CB90(DrawObjFull *o, MotionSet *ms, u32 motion, u16 layer, f32 start, s32 which);
void func_00574D20(char **text, s32 timer, s32 n);
void func_0057F7E0(Thing *t);
void func_005805D0(Thing *t);
void func_005807A0(Thing *t, u8 act, u8 step);
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_00585300(u8 i, s8 how);
void func_00588E30(Job *j);
void func_00589320(Job *j);
void func_00589A60(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005C15E0(DrawObjFull *p);
void func_005C4260(void);
void func_005C5E20(DrawObjFull *o, u8 from, u8 slot);
void func_005E9220(DrawObjFull *o);
void func_005F8870(DrawObjFull *o);
void func_005F8DA0(DrawObjFull *o);
void func_005F9BE0(DrawObjFull *o);
void func_005FB660(DrawObjFull *o);
void func_006012C0(DrawObjFull *o);
void func_0062CB30(DrawObjFull *o);
void func_0062CC50(DrawObjFull *o);
void func_0062CD00(DrawObjFull *o);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00636440(DrawObjFull *o, u32 from, u32 to);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0064E600(s32 i, s32 take, s16 value);
void func_00651340(void);
void func_00652910(Npc *n);
void func_0065AAF0(void);
void func_0067D7C0(s8 now, s8 prev, s32 a2);
void func_006ACD70(u16 id, u8 player);
void func_006AD690(s32 i);
void func_006AD7A0(void);

s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop) {
    u8 spB0;
    s32 *spA0;
    DrawObjFull *var_s1;
    DrawObjFull *var_s7;
    s32 *temp_v0;
    s32 temp_a0;
    s32 temp_s6;
    s32 var_a0;
    s32 var_fp;

    s64 temp_s0;

    if (o->type != 0) {
        return -1;
    }
    temp_s6 = mode & 0xFF;
    switch (temp_s6) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return -1;
        }
        var_s7 = o;
        var_fp = slot & 0xFF;
        spB0 = drop & 0xFF;
        var_s1 = &D_00476DD0[(from & 0xFF) - 1];
    default:
block_11:
        if (o->unkC7C == (drop & 0xFF)) {
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        func_00581560(drop);
        temp_s0 = (s8)(func_005818B0(slot, drop));
        switch (temp_s0) {
        case 1:
            if (from != 0) {
                var_a0 = from & 0xFF;
                if (func_001AF0A0() != 0) {
                    temp_a0 = from & 0xFF;
                    if (FIELD((D_00476890 + (temp_a0 * 0x1100)), s32, 0) & 0x3F0) {
                        func_005810E0(slot, 0xFF);
                    } else {
                        F2_func_00585B80((s32)slot, (temp_a0 - 1) & 0xFF);
                    }
                    F2_func_00585B80((s32)drop, (s32)o->kind);
                    if (func_001AF4D0() == 1) {
                        func_005810E0(slot, 0xFF);
                        func_005810E0(drop, 0xFF);
                    }
                    var_a0 = from & 0xFF;
                }
                temp_v0 = (s32 *)(D_00476890 + (var_a0 * 0x1100));
                spA0 = temp_v0;
                if (*temp_v0 & 0x3F0) {
                    func_00585DA0((s8)((s8)((var_a0 - 1))));
                } else {
                    o->unk54F = 0x3E;
                    func_005C15E0(&D_00476DD0[var_a0 - 1]);
                }
                func_005C15E0(o);
                func_006ACD70(*D_003967D6[drop & 0xFF], o->kind);
                if ((func_001AF540(var_s7) == 1) && !(*spA0 & 0x3F0)) {
                    *D_0038968E += 1;
                    func_0034B7D0(0xA, (s32) *D_003967D6[var_fp & 0xFF], (((var_s1->unkB98 & 0xF) << 0xC) | (var_s1->unkBB4 & 0xFFF)) & 0xFFFF);
                    *D_00389690 += 1;
                    func_0034B7D0(0xB, (s32) *D_003967D6[spB0], (((var_s1->unkB98 & 0xF) << 0xC) | (var_s1->unkBB4 & 0xFFF)) & 0xFFFF);
                }
            }
        default:
            if (temp_s6 == 1) {
                return (s8)temp_s0;
            }
            o->unkD92 |= 4;
            o->unkDA2 = slot;
            o->unkDA3 = drop;
            o->unkDA4 = from;
            return (s8)temp_s0;
        case 2:
        case 0:
            func_0064E360(o, 2, slot);
            return 0;
        }
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        spB0 = slot & 0xFF;
        var_s1 = o;
        var_fp = drop & 0xFF;
        var_s7 = &D_00476DD0[(from & 0xFF) - 1];
        goto block_11;
    }
}


void func_00651340(void) {
    u8 frame[0x30];
    DrawObjFull *var_s0;

    NpcRecord *temp_a0;

    var_s0 = D_0023BE04;
    while (var_s0 != NULL) {
        if (var_s0->active != 0) {
            if (var_s0->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
                var_s0->visible = 0;
            } else {
                func_005E9220(var_s0);
                D_0023BF0C = 0;
                var_s0->unk190 = 0x1FFFF;
                FIELD(var_s0, s32, 0x194) = 0;
                var_s0->unkC82 = 0;
                var_s0->unkD92 = 0;
                var_s0->unkB9D[1] = 0;
                var_s0->unk54A = 0;
                var_s0->unkBDC[0] = 0;
                var_s0->unkBDC[1] = 0;
                var_s0->unk548 &= ~2;
                var_s0->unkBA0 &= 0xEBFF77FF;
                var_s0->unkBA4 &= ~0x40;
                var_s0->unk553 = 1;
                var_s0->unkCAA[3] = 0;
                if (var_s0->unk31[1] == 0xFF) {
                    var_s0->unk31[1] = 0;
                }
                temp_a0 = &D_003614F0[var_s0->unkFB5[0]];
                if (!(temp_a0->flags2 & 1)) {
                    var_s0->unk54A |= 1;
                }
                if (!(temp_a0->flags2 & 2)) {
                    var_s0->unk54A |= 4;
                }
                if (temp_a0->flags2 & 8) {
                    var_s0->unkBA0 |= 0x10000000;
                }
                if (temp_a0->flags2 & 0x10) {
                    var_s0->unk31[1] = 0xFF;
                }
                var_s0->unk44[0] = var_s0->unk38[0];
                var_s0->unk44[1] = var_s0->unk38[1];
                var_s0->unk44[2] = var_s0->unk38[2];
                var_s0->unkA0[0] = var_s0->unk90;
                var_s0->unkA0[1] = var_s0->unk92;
                var_s0->unkA0[2] = var_s0->unk94;
                var_s0->unkA0[3] = var_s0->unk96;
                func_00346B90(var_s0);
                if (var_s0->update != NULL) {
                    ((s16 (*)(DrawObjFull *)) var_s0->update)(var_s0);
                } else {
                    func_00652910((Npc *) var_s0);
                }
                func_005ABBE0(50.0f, var_s0->unk38, var_s0, 1);
                func_005ABBE0(50.0f, var_s0->unk38, var_s0, 8);
                if (func_0058DC10((Npc *) var_s0) != 0) {
                    func_0062CB30(var_s0);
                    var_s0->unk54A |= 4;
                } else {
                    func_0062CA30((Thing *) var_s0);
                    func_0062CB30(var_s0);
                }
                func_0062CD00(var_s0);
                func_0062CC50(var_s0);
                if (var_s0->unkBA4 & 0x08000000) {
                    var_s0->unkBA4 &= 0xF7FFFFFF;
                    func_00346B90(var_s0);
                }
                if (func_0067DA50((s8 *)(frame + 0x2F), var_s0->unk38) != 0) {
                    var_s0->unkBA0 |= 0x01000000;
                    if (var_s0->unkCB0 != FIELD(frame, s8, 0x2F)) {
                        func_0067D7C0(FIELD(frame, s8, 0x2F), (s8)((s8)(var_s0->unkCB0)), (s32)var_s0->kind);
                        var_s0->unkCB0 = (u8)FIELD(frame, s8, 0x2F);
                    }
                    var_s0->unk170 += func_0067DAF0(var_s0->unkCB0);
                    var_s0->unk54A |= 1;
                } else {
                    if ((var_s0->unkBA0 & 0x01000000) && !(var_s0->unk54A & 2)) {
                        func_0067D7C0(-1, (s8)var_s0->unkCB0, (s32)var_s0->kind);
                        var_s0->unkCB0 = 0;
                    }
                    var_s0->unkBA0 &= 0xFEFFFFFF;
                }
                FIELD(var_s0, s8, 0x1046) = 0;
                FIELD(var_s0, s8, 0x112E) = 0;
                FIELD(var_s0, s8, 0x112F) = 0;
                var_s0->unkC53[0] = 0;
            }
            var_s0 = var_s0->next;
        }
    }
}


void func_005FB660(DrawObjFull *o) {
    Vec3 v;

    DrawObjFull *temp_s0 = func_006350A0(o);
    f32 temp_f20;
    s16 var_v1;
    s32 temp_a2;
    s32 var_f0;
    u16 temp_s2;

    o->unk54A |= 0x1C;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return;
    }
    if ((o->act[2] >= 2) && (temp_s0 == NULL)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *) o);
        return;
    }
    if ((temp_s0 != NULL) && (temp_s0->type == 1)) {
        if ((o->kind == D_0048BF60.unk1D) && ((u32)((s8)temp_s0->unkFCD[2] - 1) >= 2)) {
            o->unkBA0 &= 0xF7FFFFFF;
            temp_s0->unkBA0 &= 0xF7FFFFFF;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        if (temp_s0->unk544 == 0) {
            o->unkBA0 &= 0xF7FFFFFF;
            temp_s0->unkBA0 &= 0xF7FFFFFF;
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        goto block_12;
    }
block_12:
    o->unk54A |= 0x4000;
    o->unkBA0 |= 0x08000000;
    if (o->act[2] >= 3) {
        temp_s0->unkBA0 |= 0x08000000;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC = (D_00306590.unkC == 0) ? 0x12C : 0x96;
        func_0055C520((Thing *) o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
    case 1:
        func_0055C030((Thing *) o, 1.0f);
        if (o->unkC != 0) {
            o->unkC--;
            return;
        }
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        temp_s0->unkBA0 |= 0x08000000;
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
        if ((func_001AF540(o) == 1) && (temp_s0->type == 0)) {
            func_0034B7D0(5, (((temp_s0->unkB98 & 0xF) << 0xC) | (temp_s0->unkBB4 & 0xFFF)) & 0xFFFF, 0);
        }
        o->act[2]++;
        o->unk54F = 0x16;
        o->unkD10[0] = 1;
        o->unkC4C = func_00346C50(o->unk38, temp_s0->unk38);
        FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006DC508, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)D_006DC508.z;
        func_00191590(&v.x, (D_00239D30 * (f32)((o->unkC4C - 0x4000) & 0xFFFF)) / 65536.0f);
        o->unkC34[0] = temp_s0->unk38[0] + v.x;
        o->unkC34[1] = temp_s0->unk38[1] + v.y;
        o->unkC34[2] = temp_s0->unk38[2] + v.z;
        o->unkC34[1] = temp_s0->unk38[1];
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        temp_s0->unkC4E = temp_s0->unk92;
        temp_s0->unkC4C = o->unkC4C - 0x4000;
        if (temp_s0->unkB9B == 2) {
            o->unk10 = 2;
            var_v1 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        } else {
            o->unk10 = 3;
            var_v1 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        }
        o->unk12 = var_v1;
        func_0055C520((Thing *) o);
        func_0055C520((Thing *) temp_s0);
        temp_a2 = (temp_s0->unkBA0 & 8) != 0;
        temp_s2 = F2_D_00249C64[temp_a2];
        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DC2D0 + (F2_D_00249C60[temp_a2] * 8)));
        func_005A4880(temp_s0, 0.0f, 10.0f, (s16 *)(D_006DC320 + ((temp_s2 & 0xFFFF) * 8)));
        NO_STEP(o);
        NO_STEP(temp_s0);
        break;
    case 3:
        func_0055C030((Thing *) o, 1.0f);
        func_0055C030((Thing *) temp_s0, 1.0f);
        NO_STEP(o);
        NO_STEP(temp_s0);
        if (o->unk12 != 0) {
            if (o->unk10 == 2) {
                var_f0 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
            } else {
                var_f0 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
            }
            temp_f20 = (f32)var_f0;
            o->unk12 -= 1;
            func_00634420(o->unk38, o->unkC40, o->unkC34, temp_f20 - o->unk12, temp_f20);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, temp_f20 - o->unk12, temp_f20);
            func_00634580(&temp_s0->unk92, &temp_s0->unkC4E, &temp_s0->unkC4C, temp_f20 - o->unk12, temp_f20);
            return;
        }
        o->act[2]++;
        o->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        temp_s0->unk92 = temp_s0->unkC4C;
        break;
    case 4:
        o->act[2]++;
        o->unk38[1] = temp_s0->unk38[1];
        o->unk90 = temp_s0->unk90;
        o->unk94 = temp_s0->unk94;
        func_006012C0(o);
        break;
    case 5:
        func_0055C030((Thing *) o, 1.0f);
        if (((s8)(func_0055C030((Thing *) temp_s0, 1.0f))) > 0) {
            o->act[2]++;
        }
        NO_STEP(o);
        NO_STEP(temp_s0);
        func_006012C0(o);
        break;
    case 6:
        func_005A4880(o, 0.0f, 0.0f, (s16 *) D_006DC2D0);
        func_005A4880(temp_s0, 0.0f, 0.0f, (s16 *) D_006DC320);
        func_0055C4E0((Thing *) o);
        func_0055C4E0((Thing *) temp_s0);
        o->unk92 -= 0x4000;
        o->act[2] = 0xFF;
        func_006012C0(o);
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x98;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        if (o->kind != D_0048BF60.unk1D) {
            func_005A4880(o, 0.0f, 0.0f, (s16 *) D_006DC2D0);
            func_0055C4E0((Thing *) o);
            func_006012C0(o);
        }
        break;
    }
}


void func_00557730(DrawObjFull *o) {
    f32 var_f13;
    s32 var_a0;

    s32 var_v0_2;

    o->unk54A |= 0x1F;
    o->unkBA0 |= 0x2000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x27;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 0);
        break;
    default:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->unk54F = 0x27;
        o->unkBA8 = 1.0f;
        func_0055C520((Thing *) o);
        var_a0 = 2;
        if (o->act[1] == 0xCE) {
            var_a0 = 1;
        }
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4880(o, 0.0f, var_f13, (s16 *)(D_006D57D0 + (var_a0 * 8)));
        break;
    case 2:
        if (func_0055C030((Thing *) o, o->unkBA8) != 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520((Thing *) o);
        o->unk92 += (s16)(((o->act[1] == 0xCE) ? 0x4000 : 0xC000));
        if (o->act[1] == 0xCE) {
            var_v0_2 = 3;
        } else {
            var_v0_2 = 4;
        }
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006D57D0 + (var_v0_2 * 8)));
        func_0055C4E0((Thing *) o);
        break;
    case 4:
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) == 1) {
            o->act[2] = 0xFF;
            func_0055C520((Thing *) o);
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}


s32 func_0062E6A0(DrawObjFull *o, u16 n, s8 how) {
    s32 temp_v0;
    u32 temp_v1_3;

    switch (o->type) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return 0;
        }
    default:
        switch (((s8)(how))) {
        case 0:
            if (o->unkBB6 == 0) {
                if ((o->unkBB8 != 0) || (FIELD(o, u16, 0xBCE) != 0)) {
                    return 0;
                }
                if (o->unkBA4 & 0x1000) {
                    return 0;
                }
                if (o->unkBA0 & 0x10000000) {
                    return 0;
                }
                func_00636440(o, (u32)o->unkBAC, o->unkBAC + (n & 0xFFFF));
                o->unkBAC += n & 0xFFFF;
                if (!(func_00636540() < D_00239DC8)) {
                    o->unkBAC = func_006366C0(o, 100.0f);
                }
                temp_v1_3 = D_006E6C70[o->unkB98];
                if ((u32)o->unkBAC >= temp_v1_3) {
                    o->unkBAC = (s32)temp_v1_3;
                    if (func_001AF540(o) == 1) {
                        if (!(o->unkBA4 & 0x10000000)) {
                            o->unkBA4 |= 0x10000000;
                            func_0034B7D0(0x24, 0, 0);
                        }
                    }
                    return 1;
                }
                return 0;
            }
            return 0;
        case 1:
            temp_v0 = o->unkBAC - (n & 0xFFFF);
            if (temp_v0 <= 0) {
                o->unkBAC = 0;
            } else {
                o->unkBAC = temp_v0;
            }
            return 0;
        }
        break;
    case 1:
        return 0;
    }
}


void func_0055CB90(DrawObjFull *o, MotionSet *ms, u32 motion, u16 layer, f32 start, s32 which) {
    FlBone **var_v1;
    FlBone *temp_s2;
    ObjModel *temp_a3;
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_s0;
    u16 var_s0;

    u8 *var_s1;

    temp_a2 = which == 0;
    temp_a3 = o->model;
    if (temp_a2 != 0) {
        var_v1 = FIELD(temp_a3, FlBone **, 0);
    } else {
        var_v1 = FIELD(temp_a3, FlBone **, 4);
    }
    temp_s2 = *var_v1;
    if (temp_a2 != 0) {
        var_s1 = (u8 *)o + ((layer & 0xFFFF) << 5) + 0x1E4;
    } else {
        var_s1 = (u8 *)o + ((layer & 0xFFFF) << 5) + 0x364;
    }
    switch (((u8)ms->loaded)) {
    case 0:
    case 2:
        var_s0 = ms->anims[((layer & 0xFFFF) - ms->count) + (((motion / 100) * 0xC8) + ((motion % 100) * ms->per))];
    default:
block_14:
        if ((temp_s2 != NULL) && (var_s0 != 0)) {
            memset(var_s1, 0, 0x20);
            temp_s0 = var_s0 & 0xFFFF;
            FIELD(var_s1, s16, 0xE) = (s16)motion;
            FIELD(var_s1, f32, 0) = start;
            FIELD(var_s1, f32, 4) = func_00192740(temp_s0);
            FIELD(var_s1, s8, 0xC) = func_00192760(temp_s0, (f32 *)((u8 *)var_s1 + 8));
            if (FIELD(var_s1, f32, 8) < 0.0f) {
                FIELD(var_s1, f32, 8) = 0.0f;
            }
            if (((s32)FIELD(var_s1, f32, 4) % 2) != 0) {
                FIELD(var_s1, f32, 4) = (f32)(FIELD(var_s1, f32, 4) - 1.0f);
            }
            if (((s8)FIELD(var_s1, s8, 0xC) % 2) != 0) {
                FIELD(var_s1, s8, 0xC) = (s8)(s32)((f32)FIELD(var_s1, s8, 0xC) - 1.0f);
            }
            func_001925C0(temp_s2, temp_s0, layer);
            func_00192BD0(start, temp_s2, layer);
        }
        break;
    case 1:
        temp_a0_2 = layer & 0xFFFF;
        var_s0 = ms->anims[(ms->index[motion & 0x7FFF] & 0x7FFF) + temp_a0_2];
        if ((var_s0 == 0) && (temp_a0_2 == 2)) {
            func_00192500(*FIELD(temp_a3, FlBone **, 0), layer);
            memset(var_s1, 0, 0x20);
            return;
        }
        goto block_14;
        break;
    }
}

#endif

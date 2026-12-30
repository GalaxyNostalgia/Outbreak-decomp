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
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "npc.h"
#include "thanatos.h"

Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
extern f32 F2_D_00249244;
extern s32 F2_D_0024A624;
extern s32 F2_D_00750F80[];
extern s32 F2_D_00750FA0[];
extern s32 F2_D_00751040[];
extern s32 F2_D_00751070[];
extern s32 F2_D_00751088;
extern s32 F2_D_00751090[];
extern s32 F2_D_007510B0[];
extern s8 D_0048BF50[];
extern u16 F2_D_0047DEEA;
extern u16 F2_D_0047EFEA;
extern u32 D_006E6C70[];
extern u32 F2_D_0048FE78[];
extern u8 D_0048BF00[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047CE30[];
extern u8 F2_D_0047D37B;
extern u8 F2_D_0047D9E2;
extern u8 F2_D_0047DF30[];
extern u8 F2_D_0049010C[];
extern u8 F2_D_00491156;
extern u8 F2_D_00491234[];
extern u8 F2_D_00750FB0[];
extern u8 F2_D_00750FB6[];
extern u8 F2_D_00750FB8[];
extern u8 F2_D_00750FC4[];
extern u8 F2_D_00750FE0[];
extern u8 F2_D_00751010[];
extern u8 F2_D_007510D0[];
extern u8 F2_D_00760632[];
s32 F2_func_006333B0(void *arg0);
s32 F2_func_00713FD0(s32 *arg0, s32 *arg1);
s32 F2_func_007140B0(s32 arg0);
s32 func_001AF4D0(void);
s32 func_00589C90(void);
s32 func_005F4080(Npc *n);
s32 func_006AC490(void);
u32 F2_func_00715040(u8 *arg0, u32 arg1);
u8 func_00551690(u8 model);
u8 func_005C14C0(DrawObjFull *o, u16 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_00713C90(Npc *arg0);
void F2_func_00713CB0(Npc *arg0);
void F2_func_00713CC0(Npc *arg0);
void F2_func_00713CD0(Npc *arg0);
void F2_func_00713CE0(Npc *arg0);
void F2_func_00713CF0(void);
void F2_func_00713D00(Npc *arg0);
void F2_func_00713D80(Npc *arg0);
void F2_func_00713EA0(u8 *arg0);
void F2_func_00713EC0(u8 *arg0);
void F2_func_00713EE0(Job *arg0);
void F2_func_00714160(u8 *arg0);
void F2_func_00714200(u8 *arg0, DrawObjFull *arg1);
void F2_func_00714230(u8 *arg0, DrawObjFull *arg1);
void F2_func_00714310(Job *arg0, DrawObjFull *arg1);
void F2_func_00714370(Job *arg0, u8 *arg1);
void F2_func_00714410(u8 *arg0);
void F2_func_007144D0(s32 arg0);
void F2_func_00714650(Job *arg0);
void F2_func_00714760(u8 *arg0);
void F2_func_007147F0(void);
void F2_func_00714800(Job *arg0);
void F2_func_00714B80(s32 a0);
void F2_func_00714C40(Job *arg0);
void F2_func_00714DE0(Job *arg0);
void F2_func_00714FC0(Job *arg0);
void F2_func_00715760(u8 *arg0);
void F2_func_007159C0(u8 *arg0);
void func_00190040(f32 rx, f32 ry, f32 rz, f32 *m);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B70B0(f32 *pos, s32 id);
void func_00574C00(s32 id, s32 timer);
void func_00588E30(Job *j);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005D3C10(RoomTask *t);
void func_005F40C0(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_00652B50(Npc *o, u8 kind);

void F2_func_00713C90(Npc *arg0) {
    arg0->unkFCF = 2;
    arg0->visible = 1;
    func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
}


void F2_func_00713CB0(Npc *arg0) {
    func_005F4380(arg0);
}


void F2_func_00713CC0(Npc *arg0) {
    func_005F46A0(arg0);
}


void F2_func_00713CD0(Npc *arg0) {
    func_005F40C0(arg0);
}


void F2_func_00713CE0(Npc *arg0) {
    func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
}


void F2_func_00713CF0(void) {
}


void F2_func_00713D00(Npc *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080(arg0);
    if (temp_v0 == 0) {
        F2_func_00713D80(arg0);
        func_005F41F0(arg0, (NpcCycle *) arg0->unk10A4);
        return;
    }
    if (temp_v0 == 1) {
        arg0->unkFCF = 3;
    } else {
        arg0->unkFCF = 4;
        arg0->unk544 = 0;
        func_005F4B30(arg0->slot);
    }
    func_00652B50(arg0, 0);
}


void F2_func_00713D80(Npc *arg0) {
    arg0->unkBA0 |= 0x4000;
    arg0->unkBA0 |= 0x10000000;
    arg0->unk54A |= 2;
    switch (arg0->unk1150) {
    case 0:
        if (*F2_D_0048FE78 & 0x10) {
block_12:
            arg0->visible = 0;
        } else {
            if (*F2_D_0048FE78 & 0x40) {
                *F2_D_0048FE78 |= 0x10;
                FIELD(arg0, s32, 0x1178) = 0;
                arg0->unkFD4 = 0x65E;
                FIELD(arg0, s16, 0xFF2) = 0;
                arg0->unk113D[0x12] = 1;
                arg0->unkFCC = 1;
                if (!(arg0->unkBA0 & 0x08000000)) {
                    if (arg0->unkFB7 != 8) {
                        arg0->act[0] = 0;
                        arg0->act[1] = 0;
                        arg0->act[2] = 0;
                        arg0->act[3] = 0;
                        arg0->unkFB8[0] = 0;
                    }
                    arg0->unkFB7 = 8;
                    arg0->visible = 1;
                }
                F2_func_00713EA0((u8 *)arg0);
                func_00652B50(arg0, 1);
            }
        }
        break;
    case 1:
        if ((s8)arg0->unkFCC == 0) {
            goto block_12;
        }
        break;
    }
}


void F2_func_00713EA0(u8 *arg0) {
    FIELD(arg0, s8, 0xFEC) = 0;
    FIELD(arg0, s32, 0x1168) += 1;
    FIELD(arg0, s8, 0xFEE) = 0;
    FIELD(arg0, s8, 0xFEF) = 0;
}


void F2_func_00713EC0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00750F80[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_00713EE0(Job *arg0) {
    u8 frame[0x60];
    s32 temp_s1;
    s32 var_s2;
    u32 temp_v1;

    u8 temp_s0;

    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    temp_s1 = F2_func_00713FD0((s32 *)(frame + 0x5C), (s32 *)(frame + 0x58)) & 0xFF;
    temp_s0 = F2_D_0049010C[D_0048BF60.unk1D];
    var_s2 = 0;
loop_4:
    temp_v1 = var_s2 & 0xFFFF;
    if (temp_v1 < temp_s0) {
        func_005405F0(arg0->args[1] + temp_v1, 1, arg0->player);
        var_s2 = (var_s2 + 1) & 0xFFFF;
        goto loop_4;
    }
    if (temp_s1 == 0) {
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
    }
    func_00588E30(arg0);
}


s32 F2_func_00713FD0(s32 *arg0, s32 *arg1) {
    EnemySet *temp_v1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;

    s32 var_s3;

    var_s3 = 0;
    var_s2 = 0;
    var_s1 = 0;
    var_s0 = 0;
    while ((var_s3 & 0xFFFF) < (s32)D_0048BF60.unkBE) {
        if (F2_func_007140B0(var_s3) == 0) {
            temp_v1 = &D_0071A030[var_s3 & 0xFFFF];
            if ((temp_v1->hp > 0) && !(temp_v1->unk45 & 1)) {
                var_s2 = 1;
            } else {
                var_s0 += 1;
            }
            var_s1 += 1;
        }
        var_s3 = (var_s3 + 1) & 0xFFFF;
    }
    *arg0 = var_s1;
    *arg1 = var_s0;
    return var_s2 != 0;
}


s32 F2_func_007140B0(s32 arg0) {
    u8 temp_a0;

    temp_a0 = FIELD((F2_D_00760632 + ((arg0 & 0xFFFF) * 0x60)), u8, 0);
    if ((temp_a0 != 0x3D) && (temp_a0 != 0x3C) && (temp_a0 != 0x3A) && (temp_a0 != 0x39) && (temp_a0 != 0x36) && (temp_a0 != 0x35) && (temp_a0 != 0x2E) && (temp_a0 != 0x25) && (temp_a0 != 0x22) && (temp_a0 != 0x11) && (temp_a0 != 4)) {
        return 0;
    }
    return 1;
}


void F2_func_00714160(u8 *arg0) {
    DrawObjFull *temp_s1;

    temp_s1 = &D_00476DD0[FIELD(arg0, u8, 0x100)];
    if (func_00589C90() != 0) {
        FIELD(arg0, s8, 4) = 2;
        FIELD(arg0, s16, 0xC) = 0;
    }
    if (temp_s1->isNpc == 0) {
        D_0048BF60.unkB9 = 3;
    }
    ((s16 (*)(void *, DrawObjFull *)) F2_D_00750FA0[FIELD(arg0, s8, 4)])(arg0, temp_s1);
}


void F2_func_00714200(u8 *arg0, DrawObjFull *arg1) {
    FIELD(arg0, s8, 4) = 1;
    FIELD(arg0, s8, 5) = 0;
    FIELD(arg0, s8, 6) = 0;
    FIELD(arg0, s8, 3) = 3;
    func_00540CC0(arg1, 5);
}


void F2_func_00714230(u8 *arg0, DrawObjFull *arg1) {
    s32 temp_a2;
    s32 temp_a4;
    s32 var_a2;
    s32 var_a6;
    u8 *temp_a0;

    u8 *temp_a3;

    if (FIELD(arg0, s8, 5) == 0) {
        FIELD(arg0, s8, 5) = 1;
        var_a6 = 0;
loop_7:
        temp_a4 = (var_a6 & 0xFFFF) * 0x18;
        temp_a3 = F2_D_00750FB0 + temp_a4;
        temp_a2 = FIELD(temp_a3, s32, 0);
        if (temp_a2 >= 0) {
            if (D_00306590.unk1A == temp_a2) {
                var_a2 = var_a6 + 1;
                if (FIELD(arg0, s32, 0x60) == FIELD(temp_a3, s16, 4)) {
                    temp_a0 = F2_D_00750FB8 + temp_a4;
                    arg1->unkABC[0] = FIELD(temp_a0, f32, 0);
                    arg1->unkABC[1] = FIELD(temp_a0, f32, 4);
                    arg1->unkABC[2] = FIELD(temp_a0, f32, 8);
                    arg1->unkAC8 = (s32)FIELD((F2_D_00750FB6 + temp_a4), s16, 0);
                    arg1->unkACC = FIELD((F2_D_00750FC4 + temp_a4), f32, 0);
                    func_00540CC0(arg1, 0x18);
                    return;
                }
                var_a6 = var_a2 & 0xFFFF;
                goto loop_7;
            }
            var_a2 = var_a6 + 1;
            var_a6 = var_a2 & 0xFFFF;
            goto loop_7;
        }
    }
}


void F2_func_00714310(Job *arg0, DrawObjFull *arg1) {
    if (arg0->count == 0) {
        func_00540CC0(arg1, 0);
    }
    func_005405F0((u32)arg0->args[0], 0, arg0->player);
    func_005405F0((u32)arg0->args[1], 0, arg0->player);
    func_00588E30(arg0);
}


void F2_func_00714370(Job *arg0, u8 *arg1) {
    if (((FIELD(arg1, u8, 0xBB4) == 0) || (FIELD(arg1, u16, 0x1E2) == D_00306590.unk22)) && ((u8) *D_0048BF50 == 0) && (FIELD(arg1, s32, 0xBBC) & 0x40)) {
        arg0->step = (s8)arg0->unk3;
        arg0->unk3 = 3;
        return;
    }
    func_005405F0((u32)arg0->args[0], 0, arg0->player);
    func_005405F0((u32)arg0->args[1], 0, arg0->player);
    func_00588E30(arg0);
}


void F2_func_00714410(u8 *arg0) {
    u8 frame[0x30];
    u128 *var_a3;
    s32 var_a1;
    s32 var_v1;
    s64 var_a1_3;
    s8 *var_a1_2;

    u8 *var_a2;

    var_a2 = F2_D_00750FE0;
    var_a3 = (u128 *)frame;
    var_a1 = 2;
    do {
        var_a1 -= 1;
        *var_a3 = FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a3 = (u128 *)((u8 *)var_a3 + 0x10);
    } while (var_a1 > 0);
    var_a1_2 = (s8 *)(frame + 0x2C);
    var_v1 = 4;
    FIELD(var_a3, s64, 0) = (s64)FIELD(var_a2, s64, 0);
    if (var_a1_2 != NULL) {
        do {
            *var_a1_2 = 0;
            var_v1 -= 1;
            var_a1_2 += 1;
        } while (var_v1 != 0);
    }
    var_a1_3 = 0;
    while (FIELD((FIELD(((FIELD(arg0, s32, 0x60) * 4) + (s32)frame), s32, 0x2C) + (((s16)(var_a1_3)) * 0x14)), s16, 0) >= 0) {
        var_a1_3 = (s16)((var_a1_3 + 1));
    }
}


void F2_func_007144D0(s32 arg0) {
    Vec3 v;
    Obj250L *temp_v0;
    f32 *temp_s5;
    s16 temp_a0_2;
    s16 temp_v1;
    s32 temp_a1;
    s32 var_s4;
    s32 var_v1;
    u8 *temp_a0;

    u8 *temp_s0;

    var_s4 = 0;
    var_v1 = 0 * 0x10;
    do {
        temp_s0 = (u8 *)D_00476DD0 + ((var_v1 + var_s4) << 8);
        if ((FIELD(temp_s0, u16, 0x1E2) == D_00306590.unk1C) && !(FIELD(temp_s0, s32, 0xBB8) & 0x1C0)) {
            temp_a0 = (u8 *)(arg0 + (var_s4 * 2));
            temp_v1 = FIELD(temp_a0, s16, 0xC) - 1;
            FIELD(temp_a0, s16, 0xC) = temp_v1;
            if (((s16)(temp_v1)) < 0) {
                temp_s5 = FIELD(FIELD(temp_s0, u8 *, 0x34), f32 *, 0x874);
                v.x = 0.0f;
                v.y = -10.0f;
                v.z = 20.0f;
                func_00191410(&v.x, temp_s5);
                v.x += FIELD(temp_s5, f32, 0x30);
                v.y += FIELD(temp_s5, f32, 0x34);
                v.z += FIELD(temp_s5, f32, 0x38);
                temp_v0 = func_00620DA0(NULL, &v.x, 0, 0x1F, 0, 0x1A193);
                if (temp_v0 != NULL) {
                    temp_v0->target = temp_s0;
                    temp_v0->kind = 0x16;
                    temp_a0_2 = temp_v0->unk240;
                    temp_a1 = func_001ADEF0(1) & 0xFFFF & 0xF;
                    FIELD(temp_a0, s16, 0xC) = (s16)(((temp_a0_2 < 0) ? (s32)(temp_a0_2 + 1) >> 1 : temp_a0_2 >> 1) + temp_a1);
                }
            }
        }
        var_s4 += 1;
        var_v1 = var_s4 * 0x10;
    } while (var_s4 < 4);
}


void F2_func_00714650(Job *arg0) {
    s32 var_s1;
    s32 var_s1_2;
    u8 var_v0;

    u8 var_v0_2;

    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    var_s1 = 0xD2F0 - D_0048BF60.unk18;
    if (D_0048BF60.unk18 >= 0xD2F0) {
        var_s1 = 0;
    }
    if (func_001AF4D0() == 1) {
        var_v0 = D_0048BF60.unk1D;
    } else {
        var_v0 = 0;
    }
    FIELD((D_0048BF00 + (var_v0 * 8)), s32, 0) = var_s1;
    if (var_s1 < 0x1519) {
        var_s1_2 = 0;
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
    } else {
        var_s1_2 = var_s1 - 0x1518;
    }
    if (func_001AF4D0() == 1) {
        var_v0_2 = D_0048BF60.unk1D;
    } else {
        var_v0_2 = 0;
    }
    FIELD((F2_D_00491234 + (var_v0_2 * 8)), s32, 0) = var_s1_2;
    func_00588E30(arg0);
}


void F2_func_00714760(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_007510B0[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_00751090[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_007147F0(void) {
}


void F2_func_00714800(Job *arg0) {
    s32 temp_v0;

    s32 temp_v0_2;

    if ((FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) || (func_00589C90() != 0)) {
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        return;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
    case 1:
        arg0->args[4]--;
        if (arg0->args[4] == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x78) = 0x3C;
            FIELD(arg0, s32, 0x7C) = 0x14;
            FIELD(arg0, u16, 0x82) = 0;
            FIELD(arg0, s32, 0x84) = 0;
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
            FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        }
        break;
    case 2:
        FIELD(arg0, u16, 0x80) = (u16)FIELD(((arg0->args[1] * 2) + (F2_D_007510D0 + (arg0->args[2] * 8))), u16, 0);
        if (FIELD(arg0, u16, 0x82) == 0) {
            if (FIELD(arg0, u16, 0x80) == 1) {
                func_001B70B0(NULL, 0x18);
                FIELD(arg0, u16, 0x82) = 1;
            }
            if (FIELD(arg0, u16, 0x80) == 2) {
                func_001B70B0(NULL, 0x19);
                FIELD(arg0, u16, 0x82) = 1;
            }
        }
        temp_v0 = FIELD(arg0, s32, 0x7C) - 1;
        FIELD(arg0, s32, 0x7C) = temp_v0;
        if (temp_v0 == 0) {
            FIELD(arg0, s32, 0x84) = (s32)(FIELD(arg0, s32, 0x84) ^ 1);
            FIELD(arg0, s32, 0x7C) = 0x14;
        }
        temp_v0_2 = FIELD(arg0, s32, 0x78);
        if (temp_v0_2 != 0) {
            FIELD(arg0, s32, 0x78) = (s32)(temp_v0_2 - 1);
            func_00574C00(arg0->args[3], 1);
            return;
        }
        func_00574C00(arg0->args[3] + FIELD(arg0, s32, 0x84), 1);
        if (D_0048BF60.unkC0 & 0x20) {
            arg0->args[1] -= 1;
            FIELD(arg0, u16, 0x80) = (u16)FIELD(((arg0->args[1] * 2) + (F2_D_007510D0 + (arg0->args[2] * 8))), u16, 0);
            if (FIELD(arg0, u16, 0x80) == 0) {
                func_001B70B0(NULL, 0x1A);
            }
            FIELD(arg0, u16, 0x82) = 0;
            arg0->args[3] += 2;
            FIELD(arg0, s32, 0x78) = 0x3C;
            if (arg0->args[1] == 0) {
                arg0->step += 1;
                FIELD(arg0, s32, 0x78) = 0;
            }
        }
        break;
    case 3:
        if (arg0->args[0] != 0) {
            func_005405F0((u32)arg0->args[0], 1, arg0->player);
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_00714B80(s32 a0) {
    s32 temp_v1;
    u32 *temp_s0;
    u32 temp_a1;

    u32 var_t4;

    var_t4 = 1;
    while (var_t4 < 0xB) {
        temp_s0 = (u32 *)(F2_D_00751010 + (var_t4 * 4));
        temp_a1 = *temp_s0;
        temp_v1 = F2_D_00751040[temp_a1];
        if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)temp_v1 >> 5) * 4)), s32, 0x180) & (1 << (temp_v1 & 0x1F)))) {
            if (F2_func_00715040((u8 *) a0, temp_a1) != 0) {
                func_005403E0(F2_D_00751040[*temp_s0], 1);
                return;
            }
            return;
        }
        var_t4 += 1;
    }
}


void F2_func_00714C40(Job *arg0) {
    s32 temp_a0;

    temp_a0 = F2_D_00751070[arg0->args[0]];
    if (!(D_0048AD90[(u32)temp_a0 >> 5] & (1 << (temp_a0 & 0x1F)))) {
        switch (arg0->args[0]) {
        case 1:
            FIELD(F2_D_0047CE30, s16, 0x540) = 0;
            F2_func_006333B0(F2_D_0047CE30);
            FIELD(F2_D_0047CE30, u16, 0x10BA) = (u16)(FIELD(F2_D_0047CE30, u16, 0x10BA) | 0x200);
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 2:
            F2_D_0047DEEA &= 0xFF7F;
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 3:
            F2_D_0047DEEA &= 0xFFBF;
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 4:
            F2_D_0047DEEA &= 0xFFEE;
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 5:
            FIELD(F2_D_0047DF30, s16, 0x540) = 0;
            FIELD(F2_D_0047DF30, s32, 0xBB8) = (s32)(FIELD(F2_D_0047DF30, s32, 0xBB8) & 0xEFFFFFFF);
            FIELD(F2_D_0047DF30, u32, 0xBC4) = (u32)D_006E6C70[FIELD(F2_D_0047DF30, u8, 0xBB0)];
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 6:
            D_00476DD0->unk544 = 0;
            F2_func_006333B0(D_00476DD0);
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        case 7:
            F2_D_0047EFEA = 0x1FF;
            func_005403E0(F2_D_00751070[arg0->args[0]], 1);
            func_00588E30(arg0);
            break;
        default:
            func_00588E30(arg0);
            return;
        }
    }
}


void F2_func_00714DE0(Job *arg0) {
    s16 temp_a1_2;
    u8 *temp_a3;
    u8 *temp_v0;
    u8 *temp_v1;

    switch (arg0->step) {
    case 0:
        temp_a3 = F2_D_00476DD0 + 0x910;
        arg0->step++;
        arg0->unk74[0x14] = 0;
        arg0->unk74[0x15] = 0;
        arg0->args[1] = (s32)FIELD(((arg0->args[4] * 2) + (temp_a3 + (arg0->args[3] << 6))), s16, 0);
        FIELD(((arg0->args[4] * 2) + (temp_a3 + (arg0->args[3] << 6))), s16, 0) = 0x3E8;
        arg0->args[1] = 0x3E8;
        temp_v0 = func_00543800(arg0, func_005D3C10);
        if (temp_v0 != NULL) {
            FIELD(temp_v0, u8, 6) = func_00551690(FIELD(arg0, u8, 0x68));
            FIELD(temp_v0, s8, 4) = 0;
            FIELD(arg0, u8 *, 0x78) = temp_v0;
            arg0->unk74[0x14] += 1;
        }
        break;
    case 1:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x200000) {
            FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0) = 0;
        }
        temp_a1_2 = FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        if (temp_a1_2 <= 0) {
            arg0->step += 1;
            return;
        }
        if (arg0->args[1] != temp_a1_2) {
            temp_v1 = FIELD(arg0, u8 *, 0x78);
            FIELD(temp_v1, s16, 0x10) = 1;
            FIELD(temp_v1, s16, 0x12) = 1;
            func_001B6FD0(NULL, 0x13);
        }
        FIELD(((arg0->args[4] * 2) + (F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0) = 0x3E8;
        arg0->args[1] = 0x3E8;
        break;
    case 2:
        if ((FIELD(FIELD(arg0, u8 *, 0x78), s16, 0x12) == 0) && (arg0->count == 0)) {
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_00714FC0(Job *arg0) {
    u8 *temp_v0;

    switch (arg0->step) {
    case 0:
        arg0->step++;
        temp_v0 = func_00543800(arg0, F2_func_00715760);
        if (temp_v0 != NULL) {
            FIELD(temp_v0, u8, 6) = func_00551690(FIELD(arg0, u8, 0x68));
        }
        break;
    case 1:
        func_00588E30(arg0);
        break;
    }
}


u32 F2_func_00715040(u8 *arg0, u32 arg1) {
    EnemySet *temp_a3;
    s16 *temp_v0_2;
    s16 temp_v0;
    s32 var_a1;
    s32 var_a5;
    s32 var_at;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_v1;
    u16 *temp_a4;
    u32 var_a2;
    u32 var_a3;
    u32 var_a3_2;
    u32 var_a6;
    u32 var_s0;
    u32 var_v0;
    u8 temp_a1;
    u8 temp_a1_2;

    u8 *temp_s2;

    temp_s2 = (u8 *)(u8 *)arg0 + 0x60;
    var_s0 = 0;
    if (arg1 != 9) {
        var_at = arg1 < 0xB;
        if (func_006AC490() != 0) {
            return 0;
        }
        goto block_4;
    }
    var_at = arg1 < 0xB;
block_4:
    var_v0 = 0;
    if (var_at != 0) {
        switch (arg1) {
        case 1:
            temp_a0 = FIELD(arg0, s8, 4);
            switch (temp_a0) {
            case 0:
                if (F2_D_0047D9E2 == 2) {
                    FIELD(arg0, s8, 4) = (s8)(temp_a0 + 1);
                    FIELD(arg0, s16, 0xC) = (s16)((D_00306590.unkC == 0) ? 0xB4 : 0x5A);
                }
                break;
            case 1:
                temp_v0 = FIELD(arg0, s16, 0xC);
                if (temp_v0 != 0) {
                    FIELD(arg0, s16, 0xC) = (s16)(temp_v0 - 1);
                }
                if ((FIELD(arg0, s16, 0xC) == 0) || (F2_D_0047D37B != 0x3B)) {
                    FIELD(arg0, s8, 4) = (s8)(FIELD(arg0, s8, 4) + 1);
                    F2_D_0047DEEA |= 0x400;
                }
                break;
            case 2:
                if (F2_D_0047D37B != 0x3B) {
                    FIELD(arg0, s8, 4) = 0;
block_73:
                    var_s0 = arg1;
                }
                break;
            }
            break;
        case 2:
            if (!(func_005C14C0((DrawObjFull *) F2_D_0047CE30, 0x135) & 0xFF)) {
                goto block_73;
            }
            break;
        case 3:
            if (func_005C14C0(D_00476DD0, 0x67) & 0xFF) {
                goto block_73;
            }
            break;
        case 4:
            if (func_005C14C0((DrawObjFull *) F2_D_0047CE30, 0x67) & 0xFF) {
                goto block_73;
            }
            break;
        case 5:
            temp_v1 = FIELD(arg0, s8, 4);
            switch (temp_v1) {
            case 0:
                if (F2_D_00491156 != 0) {
                    FIELD(arg0, s8, 4) = (s8)(temp_v1 + 1);
                    memset(temp_s2, 0, 0x10);
                    var_a3 = 0;
loop_32:
                    if (var_a3 < 8) {
                        temp_a1 = FIELD(&D_0048AC10.unk0[var_a3], u8, 0x12E6);
                        if (temp_a1 != 0) {
                            temp_v0_2 = (s16 *)((u8 *)temp_s2 + (var_a3 * 2));
                            var_a3 += 1;
                            *temp_v0_2 = D_003967D0[temp_a1].unk6 + 1;
                            goto loop_32;
                        }
                    }
                }
                break;
            case 1:
                if (F2_D_00491156 == 0) {
                    FIELD(arg0, s8, 4) = 0;
                    goto block_73;
                }
                var_a3_2 = 0;
loop_47:
                if (var_a3_2 < 8) {
                    temp_a4 = (u16 *)((u8 *)temp_s2 + (var_a3_2 * 2));
                    var_a5 = 0;
                    if (*temp_a4 != 0) {
                        var_a6 = 0;
loop_43:
                        if (var_a6 < 8) {
                            temp_a1_2 = FIELD(&D_0048AC10.unk0[var_a6], u8, 0x12E6);
                            if (temp_a1_2 != 0) {
                                if ((*temp_a4 - 1) == D_003967D0[temp_a1_2].unk6) {
                                    var_a5 = 1;
                                } else {
                                    var_a6 += 1;
                                    goto loop_43;
                                }
                            }
                        }
                        if (var_a5 == 0) {
                            FIELD(arg0, s8, 4) = 0;
                            goto block_73;
                        }
                        var_a3_2 += 1;
                        goto loop_47;
                    }
                }
                break;
            }
            break;
        case 6:
            if (func_005C14C0(D_00476DD0, 0x135) & 0xFF) {
                goto block_73;
            }
            break;
        case 7:
            if ((D_0048AD90[(u32)F2_D_00751088 >> 5] & (1 << (F2_D_00751088 & 0x1F))) && ((s32)D_00476DD0->unkB9B < 3)) {
                goto block_73;
            }
            break;
        case 8:
            var_a1 = 0;
            var_a2 = 0;
            while (var_a2 < (u8)D_0048BF60.unkBE) {
                temp_a3 = &D_0071A030[var_a2];
                if ((temp_a3->type == 1) && (temp_a3->hp > 0) && !(temp_a3->unk45 & 1)) {
                    var_a1 = 1;
                }
                var_a2 += 1;
            }
            if (var_a1 == 0) {
                goto block_73;
            }
            break;
        case 9:
            temp_a0_2 = FIELD(arg0, s8, 4);
            switch (temp_a0_2) {
            case 0:
                if (D_00476DD0->unk54F == 0x1C) {
                    FIELD(arg0, s8, 4) = (s8)(temp_a0_2 + 1);
                }
                break;
            case 1:
                if ((func_006AC490() == 0) && (D_00476DD0->unk54F != 0x1C)) {
                    FIELD(arg0, s8, 4) = 0;
                    goto block_73;
                }
                break;
            }
            break;
        case 0xA:
            if ((FIELD((u8 *)&D_0048AC10, s32, 0) & 0x40) && (D_00476DD0->unkBD0 == 0)) {
                goto block_73;
            }
            break;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}


void F2_func_00715760(u8 *arg0) {
    Mat44 *var_a1_2;
    Mat44 *var_a2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_v0;
    f32 temp_v0_2;
    s16 temp_a1;
    s32 temp_a2;
    s32 var_a0;
    s32 var_a0_2;
    s64 var_s1;
    u8 temp_a0;
    u8 *var_a1;
    u8 *var_a2_2;

    u8 *var_a3;

    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 2) {
        var_s1 = 0;
        switch (temp_a0) {
        case 0:
            var_a1 = (u8 *)(u8 *)arg0 + 0x30;
            FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
            var_a0 = 8;
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, s16, 0xE) = 0;
            var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
            do {
                var_a0 -= 1;
                temp_v0 = var_a2->m[0][1];
                FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
                var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
                FIELD(var_a1, f32, 4) = temp_v0;
                var_a1 = (u8 *)((u8 *)var_a1 + 8);
            } while (var_a0 > 0);
            func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
            func_001B6FD0(NULL, 0x14);
            return;
        case 1:
            while (((s8)(var_s1)) < (D_00306590.unkC + 1)) {
                temp_a1 = FIELD(arg0, s16, 0xC);
                var_a3 = (u8 *)(F2_D_0024A624 + (FIELD(arg0, s16, 0xE) * 8));
                temp_a2 = FIELD(var_a3, s32, 4);
                temp_f2 = FIELD(var_a3, f32, 0);
                FIELD(arg0, s16, 0xC) = (s16)(temp_a1 + 1);
                temp_f20 = (((FIELD(var_a3, f32, 8) - temp_f2) * (f32)(temp_a1 - temp_a2)) / (f32)(FIELD(var_a3, s32, 0xC) - temp_a2)) + temp_f2;
                if (FIELD(arg0, s16, 0xC) >= FIELD(var_a3, s32, 0xC)) {
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(arg0, s16, 0xE) += 1;
                }
                if (FIELD(var_a3, s32, 0xC) < 0) {
                    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
                    func_005405F0(0x17, 1, 0);
                    func_001B6FD0(NULL, 0x15);
                }
                var_s1 = (s8)((var_s1 + 1));
                FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + temp_f20);
                FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
            }
            return;
        }
    } else {
        func_005A7A60(FIELD(arg0, u8, 6));
        var_a2_2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0_2 = 8;
        var_a1_2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, f32, 4);
            var_a1_2->m[0][0] = FIELD(var_a2_2, f32, 0);
            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
            var_a1_2->m[0][1] = temp_v0_2;
            var_a1_2 = (Mat44 *)((u8 *)var_a1_2 + 8);
        } while (var_a0_2 > 0);
        func_005436F0(arg0);
    }
}


void F2_func_007159C0(u8 *arg0) {
    Mat44 *var_a2;
    f32 temp_v0;
    f32 var_f20;
    s32 var_a0;
    u8 temp_a0;

    u8 *var_a1;

    temp_a0 = FIELD(arg0, u8, 8);
    var_f20 = F2_D_00249244;
    switch (temp_a0) {
    case 0:
        FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
        FIELD(arg0, u8, 6) = func_00551690(FIELD(arg0, u8, 4));
        var_a1 = (u8 *)(u8 *)arg0 + 0x30;
        var_a0 = 8;
        var_a2 = &D_00470090.partMtx[FIELD(arg0, u8, 6)];
        do {
            var_a0 -= 1;
            temp_v0 = var_a2->m[0][1];
            FIELD(var_a1, f32, 0) = (f32)var_a2->m[0][0];
            var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
            FIELD(var_a1, f32, 4) = temp_v0;
            var_a1 = (u8 *)((u8 *)var_a1 + 8);
        } while (var_a0 > 0);
        func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
        break;
    case 1:
        func_0018F7C0((f32 *)((u8 *)(u8 *)arg0 + 0x30));
        if (FIELD(arg0, u8, 5) != 0) {
            var_f20 = -F2_D_00249244;
        }
        func_00190040(0.0f, var_f20, 0.0f, (f32 *)((u8 *)(u8 *)arg0 + 0x30));
        func_00190DB0((f32 *)((u8 *)(u8 *)arg0 + 0x30), D_00470090.partMtx[FIELD(arg0, u8, 6)].m[0]);
        FIELD(arg0, f32, 0x60) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0];
        FIELD(arg0, f32, 0x64) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1];
        FIELD(arg0, f32, 0x68) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2];
        FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
        break;
    }
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* File 2's func_0034E1C0 (midsave.c): everything a save in the middle of a scenario holds, copied into it.
   A first draft by tools/dev/f2auto.py, run beside the original. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "npc.h"

extern u8 D_002FAD60[];
extern u8 D_0023BB28;
extern u16 D_0023BBA0;
extern u8 D_00389650[];
extern u8 D_00395720[][0x40];
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];
extern u32 D_0048ADD0[];
extern u8 D_0048AE10[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u16 D_0048AEAA[];
extern u8 D_0048AEB0[];
extern u8 D_0048AF30[];
extern u16 D_0048B5B0[];
extern u8 D_0048B9C0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BDE2[];
extern u16 D_0048BE02[];
extern s16 D_0048BF18[8];
extern u8 D_0048BF28[];
extern EnemySet D_0071A030[];
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
s32 func_008264C0(s32 a, s32 b);
void func_00650000(void *buf, s8 load);
void func_006AB010(void *s);
void func_0034E1C0(void);
extern u8 D_002FAD64;
extern u8 D_002FAD65;
extern u16 D_002FAD66;
extern u16 D_002FAD68;
extern u8 D_002FAD6A;
extern u8 D_002FAD6B;
extern u8 D_002FAD6C[];
extern u8 D_002FAE2C[];
extern u8 D_002FAEEC[];
extern u8 D_002FAF2C[];
extern u8 D_002FAF6C[];
extern u8 D_002FAF7C;
extern u8 D_002FAF7D;
extern u8 D_002FAF7E;
extern u16 D_002FAF80;
extern u8 D_002FAF85[];
extern u8 D_002FB005[];
extern u16 D_002FBCA8;
extern u8 D_002FBCAA[];
extern u8 D_002FBCCA[];
extern u8 D_002FC3DC[];
extern u8 D_002FC4C4[];
extern u8 D_002FD060[];
extern u8 D_002FE860[];
extern u8 D_002FF160[];
extern u8 D_00301160[];
extern u8 D_00301260[];
extern u8 D_003012A8[];
extern u8 D_0035D3F0[0x40];
extern u8 D_0035D430[];
extern u8 D_0048BBE0[];
extern u8 D_0048BF00[];
extern u8 D_0048BF38[];
extern u8 F2_D_0030A854[];
extern u8 F2_D_0030AE54[];
extern u8 F2_D_0030B254[];
extern u8 F2_D_0030B554[];
extern u8 F2_D_0030B7A8[];
extern u8 F2_D_0030C2A8[];
extern u8 F2_D_0030C2AC[];
extern u16 F2_D_0030C2B4;
extern u8 F2_D_0030C638[];
extern u8 F2_D_00311B10[];
extern u8 F2_D_0049010C[];
extern u16 F2_D_00490210[][6];
extern u32 F2_D_00490F24[];
extern u8 F2_D_00491188[];
extern u16 F2_D_00491190[][8];

void func_0034E1C0(void) {
    DrawObjFull *var_s2_2;
    EnemySet *var_a1_5;
    ItemSlot *var_a3;
    NpcRecord *var_a1_4;
    s16 temp_a1_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_6;
    s32 var_a5;
    s32 var_a5_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s8 temp_v0_2;

    u8 (*var_a2_2)[0x40];
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *var_a0;
    u8 *var_a0_2;
    u8 *var_a1_7;
    u8 *var_a2;
    u8 *var_s1;
    u8 *temp_a0;
    u8 *temp_a6;

    memset((u8 *)&D_002FAD60, 0, 0x7800);
    D_002FAD64 = (u8)D_00306590.unk1A;
    D_002FAD65 = D_0048BF60.unkBA;
    D_002FAD66 = D_0023BBA0;
    D_002FAD68 = (u16)D_0023BB28;
    FIELD((u8 *)&D_002FAD60, s32, 0) = D_0048BF60.unk18;
    D_002FAD6A = D_0048BF60.unkC6;
    D_002FAD6B = (u8)D_0048BF60.unkBF;
    memcpy(D_002FAD6C, (u8 *)&D_0048AC10, 0xC0);
    memcpy(D_002FAE2C, D_0048ACD0, 0xC0);
    memcpy(D_002FAEEC, D_0048AD90, 0x40);
    memcpy(D_002FAF2C, D_0048ADD0, 0x40);
    memcpy(D_002FAF6C, D_0048AE10, 0x10);
    D_002FAF7C = *D_0048AEA4;
    D_002FAF7D = *D_0048AEA5;
    D_002FAF7E = *D_0048AEA9;
    D_002FAF80 = *D_0048AEAA;
    memcpy(D_002FAF85, D_0048AEB0, 0x80);
    memcpy(D_002FB005, D_0048AF30, 0x80);
    memcpy(F2_D_0030A854, F2_D_00490210, 0x600);
    memcpy(F2_D_0030AE54, D_0048B5B0, 0x400);
    memcpy(F2_D_0030B254, D_0048B9C0, 0x200);
    memcpy(F2_D_0030B554, F2_D_00490F24, 0x20);
    memcpy(F2_D_0030B7A8, D_0048BBE0, 0x200);
    D_002FBCA8 = *D_0048BDE0;
    memcpy(D_002FBCAA, D_0048BDE2, 0x20);
    memcpy(D_002FBCCA, D_0048BE02, 0x10);
    memcpy(F2_D_0030C2A8, F2_D_0049010C, 4);
    memcpy(F2_D_0030C2AC, F2_D_00491188, 8);
    var_s3 = 0;
    F2_D_0030C2B4 = F2_D_00491190[0][0];
    var_v0 = 0 * 4;
    do {
        var_s2 = 0;
        temp_s0 = D_002FAD60 + var_v0;
loop_2:
        temp_v0 = func_008264C0(var_s3, var_s2);
        if (temp_v0 == -1) {
            FIELD(&temp_s0[var_s2], s8, 0x1078) = -1;
        } else {
            FIELD(&temp_s0[var_s2], s8, 0x1078) = (s8)temp_v0;
        }
        var_s2 += 1;
        if (var_s2 < 4) {
            goto loop_2;
        }
        var_s3 += 1;
        var_v0 = var_s3 * 4;
    } while (var_s3 < 0x80);
    var_v1 = 0;
    var_a1 = 0 * 2;
    do {
        temp_a1 = (u8 *)&D_002FAD60 + var_a1;
        var_a5 = 0;
        temp_a0 = (u8 *)&D_00470090 + (var_v1 << 6);
        var_a1_2 = 0 * 2;
loop_9:
        if (FIELD(((u8 *)temp_a0 + var_a1_2), s16, 0x2F00) < 0x1F5) {
            FIELD(temp_a1, u16, 0x1478) = (u16)(FIELD(temp_a1, u16, 0x1478) | ((1 << var_a5) & 0xFFFF));
        }
        var_a5 += 1;
        var_a1_2 = var_a5 * 2;
        if (var_a5 < 0x10) {
            goto loop_9;
        }
        var_a5_2 = 0;
        temp_a6 = (u8 *)&D_002FAD60 + (var_v1 * 0x10);
        var_a1_3 = 0 * 2;
loop_13:
        temp_a1_2 = FIELD(((u8 *)temp_a0 + var_a1_3), s16, 0x2F20);
        if (temp_a1_2 == 0) {
            FIELD(((u8 *)temp_a6 + var_a5_2), s8, 0x1578) = -1;
        } else {
            FIELD(((u8 *)temp_a6 + var_a5_2), s8, 0x1578) = (s8)(temp_a1_2 >> 8);
        }
        var_a5_2 += 1;
        var_a1_3 = var_a5_2 * 2;
        if (var_a5_2 < 0x10) {
            goto loop_13;
        }
        var_v1 += 1;
        var_a1 = var_v1 * 2;
    } while (var_v1 < 0x80);
    memcpy(D_002FC3DC, D_00389650, 0x5C);
    var_s2_2 = D_00476DD0;
    var_s1 = D_002FC4C4;
    var_s0 = 0;
    while (var_s0 < 3) {
        FIELD(var_s1, f32, 0) = (f32)var_s2_2->unk38[0];
        FIELD(var_s1, f32, 4) = (f32)var_s2_2->unk38[1];
        FIELD(var_s1, f32, 8) = (f32)var_s2_2->unk38[2];
        FIELD(var_s1, s16, 0xC) = (s16)var_s2_2->unk90;
        FIELD(var_s1, s16, 0xE) = (s16)var_s2_2->unk92;
        FIELD(var_s1, s16, 0x10) = (s16)var_s2_2->unk94;
        FIELD(var_s1, s16, 0x12) = (s16)var_s2_2->unk96;
        FIELD(var_s1, u16, 0x14) = (u16)var_s2_2->unk1E2;
        FIELD(var_s1, s16, 0x16) = (s16)var_s2_2->unk544;
        FIELD(var_s1, u8, 0x18) = (u8)var_s2_2->unkB98;
        FIELD(var_s1, u8, 0x19) = (u8)var_s2_2->unkB9B;
        FIELD(var_s1, u8, 0x1C) = (u8)var_s2_2->costume;
        FIELD(var_s1, u16, 0x1A) = (u16)var_s2_2->unkBB4;
        if (var_s0 == 0) {
            var_v0_2 = var_s2_2->unkBA0 & 0x400003;
        } else {
            var_v0_2 = var_s2_2->unkBA0 & 0x01400DFB;
        }
        FIELD(var_s1, s32, 0x20) = var_v0_2;
        FIELD(var_s1, s32, 0x24) = (s32)(var_s2_2->unkBA4 & 0x1038);
        FIELD(var_s1, s32, 0x28) = (s32)var_s2_2->unkBAC;
        FIELD(var_s1, f32, 0x2C) = (f32)var_s2_2->unkBB0;
        FIELD(var_s1, u16, 0x30) = (u16)var_s2_2->unkBB6;
        FIELD(var_s1, u16, 0x32) = (u16)var_s2_2->unkBB8;
        FIELD(var_s1, u16, 0x34) = (u16)FIELD(var_s2_2, u16, 0xBCE);
        FIELD(var_s1, u16, 0x36) = (u16)var_s2_2->unkC5A;
        FIELD(var_s1, u8, 0x3A) = (u8)var_s2_2->unkC7C;
        memcpy(var_s1 + 0x3C, var_s2_2->unkC84, 4);
        memcpy(var_s1 + 0x40, var_s2_2->unkC88, 0x20);
        FIELD(var_s1, u16, 0x60) = (u16)FIELD(var_s2_2, u16, 0xD18);
        FIELD(var_s1, u16, 0x62) = (u16)FIELD(var_s2_2, u16, 0xD1A);
        memcpy(var_s1 + 0x64, &var_s2_2->unkD10[8], 0x10);
        FIELD(var_s1, s32, 0x74) = (s32)var_s2_2->unkD28;
        FIELD(var_s1, s32, 0x78) = (s32)var_s2_2->unkD2C;
        FIELD(var_s1, u16, 0x7C) = (u16)var_s2_2->unkD30;
        FIELD(var_s1, u8, 0x7E) = (u8)var_s2_2->unkD32;
        FIELD(var_s1, u8, 0x7F) = (u8)var_s2_2->unkD33[0];
        memcpy(var_s1 + 0x80, &var_s2_2->unkD33[1], 0x20);
        memcpy(var_s1 + 0xA0, &var_s2_2->unkD33[0x21], 0x20);
        memcpy(var_s1 + 0xC0, &var_s2_2->unkFB0[0xC], 0x40);
        var_s0 += 1;
        FIELD(var_s1, s8, 0x3B) = (s8)var_s2_2->unk100C;
        FIELD(var_s1, u8, 0x1D) = (u8)var_s2_2->unk10A8;
        FIELD(var_s1, u8, 0x1E) = (u8)var_s2_2->mode;
        FIELD(var_s1, u8, 0x1F) = (u8)var_s2_2->unkFF1;
        FIELD(var_s1, s32, 0x100) = (s32)FIELD(var_s2_2, s32, 0x10C4);
        FIELD(var_s1, s32, 0x104) = (s32)FIELD(var_s2_2, s32, 0x10C8);
        FIELD(var_s1, s32, 0x108) = (s32)var_s2_2->unk1034;
        var_s2_2 = (DrawObjFull *)((u8 *)var_s2_2 + 0x1100);
        var_s1 += 0x10C;
    }
    var_a1_4 = (void *)D_003614F0;
    var_a0 = F2_D_0030C638;
    var_v1_2 = 0;
    do {
        if (var_a1_4->active != 0) {
            FIELD(var_a0, u16, 0) = (u16)var_a1_4->model;
            FIELD(var_a0, u8, 2) = (u8)var_a1_4->flags;
            FIELD(var_a0, u8, 3) = (u8)var_a1_4->scenario;
            FIELD(var_a0, f32, 4) = (f32)var_a1_4->pos[0];
            FIELD(var_a0, f32, 8) = (f32)var_a1_4->pos[1];
            FIELD(var_a0, f32, 0xC) = (f32)var_a1_4->pos[2];
            FIELD(var_a0, u16, 0x10) = (u16)var_a1_4->heading;
            FIELD(var_a0, u16, 0x12) = (u16)var_a1_4->flags2;
            FIELD(var_a0, s32, 0x14) = (s32)var_a1_4->unk38[0];
            FIELD(var_a0, s32, 0x18) = (s32)var_a1_4->unk38[1];
            FIELD(var_a0, s32, 0x1C) = (s32)var_a1_4->unk38[2];
            FIELD(var_a0, u8, 0x20) = (u8)var_a1_4->active;
            FIELD(var_a0, u8, 0x21) = (u8)var_a1_4->unk2[1];
            FIELD(var_a0, u8, 0x22) = (u8)var_a1_4->unk20;
            FIELD(var_a0, u8, 0x23) = (u8)var_a1_4->mark;
            FIELD(var_a0, u16, 0x24) = (u16)var_a1_4->hp;
            FIELD(var_a0, s32, 0x28) = (s32)var_a1_4->unk28;
        }
        var_v1_2 += 1;
        var_a1_4 = (NpcRecord *)((u8 *)var_a1_4 + 0x78);
        var_a0 += 0x2C;
    } while (var_v1_2 < 0x40);
    var_a1_5 = (void *)D_0071A030;
    var_a0_2 = D_002FD060;
    var_v1_3 = 0;
    while (var_v1_3 < (s32)D_0048BF60.unkBE) {
        var_v1_3 += 1;
        FIELD(var_a0_2, s32, 0) = (s32)var_a1_5->pos[0];
        FIELD(var_a0_2, s32, 4) = (s32)var_a1_5->pos[1];
        FIELD(var_a0_2, s32, 8) = (s32)var_a1_5->pos[2];
        FIELD(var_a0_2, s16, 0xC) = (s16)var_a1_5->hp;
        FIELD(var_a0_2, u8, 0xE) = (u8)var_a1_5->unk20;
        FIELD(var_a0_2, s8, 0xF) = (s8)var_a1_5->unk21;
        FIELD(var_a0_2, u8, 0x10) = (u8)var_a1_5->room;
        FIELD(var_a0_2, u8, 0x11) = (u8)var_a1_5->unk2A;
        FIELD(var_a0_2, u8, 0x12) = (u8)var_a1_5->unk2E;
        FIELD(var_a0_2, u8, 0x13) = (u8)var_a1_5->leg;
        temp_v0_2 = var_a1_5->unk45 & 7;
        var_a1_5 = (EnemySet *)((u8 *)var_a1_5 + 0x60);
        FIELD(var_a0_2, s8, 0x14) = temp_v0_2;
        var_a0_2 += 0x18;
    }
    func_00650000(D_002FE860, 0);
    var_a3 = (void *)D_003967D0;
    var_a2 = D_002FF160;
    var_a1_6 = 0;
    do {
        var_a1_6 += 1;
        FIELD(var_a2, u8, 0) = (u8)var_a3->active;
        FIELD(var_a2, u8, 1) = (u8)var_a3->unk1;
        FIELD(var_a2, u8, 2) = (u8)var_a3->index;
        FIELD(var_a2, s8, 3) = (s8)var_a3->unk3;
        FIELD(var_a2, f32, 4) = (f32)var_a3->pos[0];
        FIELD(var_a2, f32, 8) = (f32)var_a3->pos[1];
        FIELD(var_a2, f32, 0xC) = (f32)var_a3->pos[2];
        FIELD(var_a2, u16, 0x10) = (u16)var_a3->place;
        FIELD(var_a2, u16, 0x12) = (u16)var_a3->unk6;
        FIELD(var_a2, s32, 0x14) = (s32)(var_a3->flags & 0x202A0C01);
        FIELD(var_a2, s16, 0x18) = (s16)var_a3->unk24;
        FIELD(var_a2, u16, 0x1A) = (u16)var_a3->owner;
        FIELD(var_a2, s8, 0x1C) = (s8)var_a3->unk2C;
        FIELD(var_a2, s8, 0x1D) = (s8)var_a3->unk2D;
        FIELD(var_a2, u16, 0x1E) = (u16)var_a3->unk16;
        var_a3 = (ItemSlot *)((u8 *)var_a3 + 0x3C);
        var_a2 += 0x20;
    } while (var_a1_6 < 0x100);
    var_a2_2 = D_00395720;
    var_a1_7 = D_00301160;
    var_a0_3 = 0;
    do {
        var_a0_3 += 1;
        FIELD(var_a1_7, u8, 0) = (u8)(s8)var_a2_2[0][0];
        FIELD(var_a1_7, u8, 1) = (u8)var_a2_2[0][3];
        FIELD(var_a1_7, s8, 2) = (s8)var_a2_2[0][0x16];
        FIELD(var_a1_7, s8, 3) = (s8)var_a2_2[0][0x17];
        temp_v1 = FIELD(var_a2_2, s32, 0x20) & 0x407D;
        var_a2_2 += 1;
        FIELD(var_a1_7, s32, 4) = temp_v1;
        var_a1_7 += 8;
    } while (var_a0_3 < 0x10);
    memcpy(D_00301260, D_0048BF00, 0x18);
    memcpy(D_00301260 + 0x18, D_0048BF18, 0x10);
    memcpy(D_00301260 + 0x28, D_0048BF28, 0x10);
    memcpy(D_00301260 + 0x38, D_0048BF38, 0x20);
    func_006AB010(D_003012A8);
    memcpy(F2_D_00311B10, D_0035D430, 0x40);
    memcpy(F2_D_00311B10 + 0x40, D_0035D3F0, 0x40);
}
#endif

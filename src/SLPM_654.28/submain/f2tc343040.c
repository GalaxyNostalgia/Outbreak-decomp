#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "cri.h"
#include "enemy.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "npc.h"
extern u8 D_0048AEB0[];
extern EnemySet D_0071A030[];

extern s16 D_0048BF18[8];
extern s32 F2_D_0035DA40[];
extern u16 D_0023BBA0;
extern u16 D_002FAD66;
extern u16 D_002FAD68;
extern u16 D_002FAF80;
extern u16 D_002FBCA8;
extern u16 D_0048AEAA[];
extern u16 D_0048B5B0[];
extern u16 D_0048BDE0[];
extern u16 D_0048BE02[];
extern u16 F2_D_0030C2B4;
extern u16 F2_D_0038AE28;
extern u16 F2_D_00490210[][6];
extern u16 F2_D_00491190[][8];
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];
extern u32 D_0048ADD0[];
extern u32 F2_D_00490F24[];
extern u8 *D_0023BC70;
extern u8 D_0023BB28;
extern u8 D_002F88B6[];
extern u8 D_002FAD60[0x7000];
extern u8 D_002FAD64;
extern u8 D_002FAD65;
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
extern u8 D_002FAF85[];
extern u8 D_002FB005[];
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
extern u8 D_003209B0[];
extern u8 D_0035D3F0[0x40];
extern u8 D_0035D430[];
extern u8 D_00389650[];
extern u8 D_00389696[];
extern u8 D_00395720[][0x40];
extern u8 D_0048AE10[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u8 D_0048AF30[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BF00[];
extern u8 D_0048BF28[];
extern u8 D_0048BF38[];
extern u8 F2_D_0030A854[];
extern u8 F2_D_0030AE54[];
extern u8 F2_D_0030B254[];
extern u8 F2_D_0030B554[];
extern u8 F2_D_0030B7A8[];
extern u8 F2_D_0030C2A8[];
extern u8 F2_D_0030C2AC[];
extern u8 F2_D_0030C638[];
extern u8 F2_D_00311B10[];
extern u8 F2_D_0035DAE0[];
extern u8 F2_D_0035F8C8[];
extern u8 F2_D_0035F8E0[];
extern u8 F2_D_0049010C[];
extern u8 F2_D_00491188[];
s32 func_001AA5C0(const char *name);
s32 func_001ACDD0(s32 n, const char *name);
s32 func_001AD190(s32 n);
s32 func_001B6980(s32 a);
s32 func_008264C0(s32 a, s32 b);
s8 func_00583D60(s16 id);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_003512D0(s32 arg0);
void func_001AE8E0(s32 i);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001B3920(void);
void func_00340040(void);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 s, f32 *out, f32 *v);
void func_00341AF0(void);
void func_00341B20(void);
void func_003498B0(s16 w, s16 h);
void func_00349E20(void);
void func_0034A970(void);
void func_0034E1C0(void);
void func_0034EBC0(void);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00650000(void *buf, s8 load);
void func_006AB010(void *s);

void func_0034EBC0(void) {
    EnemySet *var_a1_2;
    ItemSlot *var_s2;
    NpcRecord *var_a0;
    s32 temp_a0;
    s32 var_a1;
    s32 var_a3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1_2;

    u8 (*var_a5)[0x40];
    u8 *var_a0_2;
    u8 *var_a4;
    u8 *var_s1;
    u8 *var_v1;

    memcpy((u8 *)&D_0048AC10, D_002FAD6C, 0xC0);
    memcpy(D_0048ACD0, D_002FAE2C, 0xC0);
    memcpy(D_0048AD90, D_002FAEEC, 0x40);
    memcpy(D_0048ADD0, D_002FAF2C, 0x40);
    memcpy(D_0048AE10, D_002FAF6C, 0x10);
    D_0048AEA9[0] = D_002FAF7E;
    D_0048AEAA[0] = D_002FAF80;
    memcpy(D_0048AF30, D_002FB005, 0x80);
    memcpy(F2_D_00490210, F2_D_0030A854, 0x600);
    memcpy(D_0048B5B0, F2_D_0030AE54, 0x400);
    memcpy(D_0048B9C0, F2_D_0030B254, 0x200);
    memcpy(F2_D_00490F24, F2_D_0030B554, 0x20);
    memcpy(D_0048BBE0, F2_D_0030B7A8, 0x200);
    D_0048BDE0[0] = D_002FBCA8;
    memcpy(D_0048BDE2, D_002FBCAA, 0x20);
    memcpy(D_0048BE02, D_002FBCCA, 0x10);
    memcpy(F2_D_0049010C, F2_D_0030C2A8, 4);
    memcpy(F2_D_00491188, F2_D_0030C2AC, 8);
    var_a0 = D_003614F0;
    var_v1 = F2_D_0030C638;
    var_a1 = 0;
    F2_D_00491190[0][0] = F2_D_0030C2B4;
    do {
        if (var_a0->active != 0) {
            var_a0->model = FIELD(var_v1, u16, 0);
            var_a0->flags = FIELD(var_v1, u8, 2);
            var_a0->scenario = FIELD(var_v1, u8, 3);
            var_a0->pos[0] = FIELD(var_v1, f32, 4);
            var_a0->pos[1] = FIELD(var_v1, f32, 8);
            var_a0->pos[2] = FIELD(var_v1, f32, 0xC);
            var_a0->heading = FIELD(var_v1, u16, 0x10);
            var_a0->flags2 = FIELD(var_v1, u16, 0x12);
            var_a0->unk38[0] = FIELD(var_v1, s32, 0x14);
            var_a0->unk38[1] = FIELD(var_v1, s32, 0x18);
            var_a0->unk38[2] = FIELD(var_v1, s32, 0x1C);
            var_a0->active = FIELD(var_v1, u8, 0x20);
            var_a0->unk2[1] = FIELD(var_v1, u8, 0x21);
            var_a0->unk20 = FIELD(var_v1, u8, 0x22);
            var_a0->mark = FIELD(var_v1, u8, 0x23);
            var_a0->hp = (s16)FIELD(var_v1, u16, 0x24);
            var_a0->unk28 = FIELD(var_v1, s32, 0x28);
        }
        var_a1 += 1;
        var_a0 = (NpcRecord *)((u8 *)var_a0 + 0x78);
        var_v1 += 0x2C;
    } while (var_a1 < 0x40);
    var_a1_2 = D_0071A030;
    var_a0_2 = D_002FD060;
    var_v1_2 = 0;
    while (var_v1_2 < (s32)D_0048BF60.unkBE) {
        var_v1_2 += 1;
        var_a1_2->pos[0] = FIELD(var_a0_2, s32, 0);
        var_a1_2->pos[1] = FIELD(var_a0_2, s32, 4);
        var_a1_2->pos[2] = FIELD(var_a0_2, s32, 8);
        var_a1_2->hp = FIELD(var_a0_2, s16, 0xC);
        var_a1_2->unk20 = FIELD(var_a0_2, u8, 0xE);
        var_a1_2->unk21 = FIELD(var_a0_2, s8, 0xF);
        var_a1_2->room = FIELD(var_a0_2, u8, 0x10);
        var_a1_2->unk2A = FIELD(var_a0_2, u8, 0x11);
        var_a1_2->unk2E = FIELD(var_a0_2, u8, 0x12);
        var_a1_2->leg = FIELD(var_a0_2, u8, 0x13);
        var_a1_2->unk45 = FIELD(var_a0_2, u8, 0x14);
        var_a0_2 += 0x18;
        var_a1_2 = (EnemySet *)((u8 *)var_a1_2 + 0x60);
    }
    var_s2 = D_003967D0;
    var_s1 = D_002FF160;
    var_s0 = 0;
    do {
        var_s2->active = (s8)FIELD(var_s1, u8, 0);
        var_s2->unk1 = (s8)FIELD(var_s1, u8, 1);
        var_s2->index = FIELD(var_s1, u8, 2);
        var_s2->unk3 = FIELD(var_s1, s8, 3);
        var_s2->pos[0] = FIELD(var_s1, f32, 4);
        var_s2->pos[1] = FIELD(var_s1, f32, 8);
        var_s2->pos[2] = FIELD(var_s1, f32, 0xC);
        var_s2->place = FIELD(var_s1, u16, 0x10);
        var_s2->unk6 = FIELD(var_s1, u16, 0x12);
        var_s2->type = func_00583D60((s16)var_s2->unk6);
        var_s2->flags = (var_s2->flags & 0xDFD5F3FE) | (FIELD(var_s1, s32, 0x14) & 0x202A0C01);
        var_s2->unk24 = FIELD(var_s1, s16, 0x18);
        var_s2->owner = (s16)FIELD(var_s1, u16, 0x1A);
        var_s2->unk2C = (u8)FIELD(var_s1, s8, 0x1C);
        var_s2->unk2D = (u8)FIELD(var_s1, s8, 0x1D);
        if (var_s2->unk3 == 0) {
            var_s2->unk14 = 0;
            var_s2->unk16 = FIELD(var_s1, u16, 0x1E);
        }
        var_s0 += 1;
        var_s2 = (ItemSlot *)((u8 *)var_s2 + 0x3C);
        var_s1 += 0x20;
    } while (var_s0 < 0x100);
    var_s0_2 = 0;
    do {
        func_00635390(&D_00476DD0[var_s0_2], FIELD((D_002FAD60 + (var_s0_2 * 0x10C)), u8, 0x1E1E));
        var_s0_2 += 1;
    } while (var_s0_2 < 3);
    var_a5 = D_00395720;
    var_a4 = D_00301160;
    var_a3 = 0;
    do {
        var_a3 += 1;
        var_a5[0][0] = (u8)(s8)FIELD(var_a4, u8, 0);
        var_a5[0][3] = FIELD(var_a4, u8, 1);
        var_a5[0][0x16] = (u8)FIELD(var_a4, s8, 2);
        var_a5[0][0x17] = (u8)FIELD(var_a4, s8, 3);
        temp_a0 = FIELD(var_a4, s32, 4) & 0x407D;
        var_a4 += 8;
        FIELD(var_a5, s32, 0x20) = (s32)((FIELD(var_a5, s32, 0x20) & ~0x407D) | temp_a0);
        var_a5 += 1;
    } while (var_a3 < 0x10);
}

#endif

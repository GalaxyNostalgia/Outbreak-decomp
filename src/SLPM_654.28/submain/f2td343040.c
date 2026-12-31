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
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_00344C40(void);
void F2_func_003512D0(s32 arg0);
void func_001AE8E0(s32 i);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001B3920(void);
void func_00340040(void);
void func_00340410(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 s, f32 *out, f32 *v);
void func_00341AF0(void);
void func_003478E0(void);
void func_003478F0(void);
void func_003498B0(s16 w, s16 h);
void func_00349E20(void);
void func_0034A970(void);
void func_0034E1C0(void);
void func_00650000(void *buf, s8 load);
void func_006AB010(void *s);

void F2_func_00344C40(void) {
    func_001AEC00();
    func_003478E0();
    func_003478F0();
    func_001AEC40((s32)func_00341AF0);
    func_001B3920();
}

#endif

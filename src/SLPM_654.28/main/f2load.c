#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "cri.h"
#include "drawlist.h"
#include "enemy.h"
#include "fs.h"
#include "jobs.h"
#include "model.h"
#include "motion.h"
#include "netsess.h"
#include "system.h"

char *func_001C05A0(char *s, char *tag);
char *func_001C0600(char *s, char *out);
char *strcpy(char *d, const char *s);
extern NetBufX D_00316930;
extern NetBufX D_00317990;
extern RoomObjModel D_0039A3D0;
extern Slot1468 D_0047F4D0[];
extern char D_0022ED60[];
extern char D_0022ED70[];
extern char D_0022ED80[];
extern char D_0022ED90[];
extern char D_0022EDA0[];
extern char D_0022EDC0[];
extern char D_00231CB8[];
extern char D_00231CC0[];
extern char F2_D_0023DA28[];
extern char F2_D_00247988[];
extern char F2_D_00247998[];
extern char F2_D_00247B10[];
extern char F2_D_00247B40[];
extern char F2_D_00247B60[];
extern char F2_D_00247B90[];
extern char F2_D_00247BB0[];
extern char F2_D_00247BE0[];
extern char F2_D_00247C00[];
extern char F2_D_00247C30[];
extern s16 D_003ACBF0;
extern s32 D_0029CD88;
extern s32 F2_D_0021C0E0[];
extern s32 F2_D_0021C0F0[];
extern s32 F2_D_0021C4FC;
extern s32 F2_D_0021E9F0[];
extern s32 F2_D_00249564;
extern s32 F2_D_0024AD48;
extern s32 F2_D_0024AE18;
extern s32 F2_D_0031386C;
extern s32 F2_D_003160B8;
extern s32 F2_D_003160BC;
extern s32 F2_D_00396604[];
extern s8 F2_D_0024AF3C;
extern u16 D_0048B5B0[];
extern u16 D_0048B9B8[];
extern u16 F2_D_004BEE84;
extern u16 F2_D_004BEE86;
extern u16 F2_D_004C0DD4;
extern u16 F2_D_004C0DD6;
extern u32 D_0023BE14;
extern u32 F2_D_00313868[];
extern u8 D_002384C0[];
extern u8 D_0029B060[];
extern u8 D_0029B063[];
extern u8 D_002F7450[];
extern u8 D_00301D60[];
extern u8 D_003181D6;
extern u8 D_00318321;
extern u8 D_003938F0[];
extern u8 D_0048AEA4[];
extern u8 D_004948D0[10][0x1F44];
extern u8 D_004A8180[][0x1F44];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BEEF0[][0x4C];
extern u8 D_007194C0[];
extern u8 F2_D_0021EA20[];
extern u8 F2_D_002474D0[];
extern u8 F2_D_00247500[];
extern u8 F2_D_002476E0[];
extern u8 F2_D_00247710[];
extern u8 F2_D_00247720[];
extern u8 F2_D_002479A8[];
extern u8 F2_D_002479B8[];
extern u8 F2_D_002493F0[];
extern u8 F2_D_002493F8[];
extern u8 F2_D_00307FD0;
extern u8 F2_D_00311D53;
extern u8 F2_D_003160B0[];
extern u8 F2_D_00395890[];
extern u8 F2_D_00396603[];
extern u8 F2_D_00396608[];
extern u8 F2_D_004AD501[];
extern u8 F2_D_004BCF41;
extern u8 F2_D_004BEE91;
extern u8 F2_D_00541120[];
extern void *D_0029B0B8[3];
extern void *F2_D_0021C9A0[];
s32 F2_func_001A9770(s8 *arg0, s32 arg1);
s32 F2_func_001AC0A0(void);
s32 F2_func_001ADB80(s32 arg0);
s32 F2_func_001B3820(void);
s32 F2_func_001B6220(u8 *arg0);
s32 F2_func_001B6350(u8 *arg0);
s32 F2_func_001B8E30(void);
s32 F2_func_001C2250(s32 arg0, s32 arg1, s8 *arg2, s32 arg3);
s32 F2_func_001CE640(void);
s32 F2_func_0057E6D0(s32 arg0);
s32 func_00128400(s32 a0, s32 a1, s32 a2, s32 a3);
s32 func_0018D710(s32 handle);
s32 func_001A90C0(RoomPart *pt, const char *name);
s32 func_001A9780(const char *name, void *buf);
s32 func_001AC220(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback);
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid);
s32 func_001AD570(s32 n, s32 what);
s32 func_001B53D0(DrawList *dl, u32 c);
s32 func_001B5440(DrawList *dl, u32 glyph);
s32 func_001B5450(u8 *s);
s32 func_001CAB70(NetBufX *q);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001D0250(u32 tim, s32 id);
s32 func_001D0450(void);
s32 func_001D04D0(s32 id);
s32 func_001D2720(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
s32 func_0034B080(s32 x);
s32 func_00685060(void);
s32 sprintf(char *s, const char *f, ...);
s32 strcmp(const char *a, const char *b);
u16 func_001B0400(void);
u32 F2_func_001D6FE0(s32 arg0);
u32 func_001B52A0(u8 **s);
u8 F2_func_001B0420(void);
u8 F2_func_001BBD90(void);
void *func_001CFE20(s32 id, u32 addr);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001AA1F0(DrawObjFull *arg1, s32 a1);
void F2_func_001AAD20(void);
void F2_func_001AC090(void);
void F2_func_001AC0B0(void);
void F2_func_001AC0D0(void);
void F2_func_001AFED0(u32 *bits, s32 n);
void F2_func_001B0290(void);
void F2_func_001B0300(void);
void F2_func_001B1960(u8 *arg0, s32 arg1);
void F2_func_001B1B20(s32 arg0);
void F2_func_001B1B40(void);
void F2_func_001B1E30(u8 *arg0);
void F2_func_001B2B20(void);
void F2_func_001B2B50(s32 arg0);
void F2_func_001B4500(s32 arg0);
void F2_func_001B4710(void);
void F2_func_001B4750(void);
void F2_func_001B82A0(s32 arg0);
void F2_func_001B98E0(s32 arg0, s32 arg1, s32 arg2);
void F2_func_001B9A70(s32 arg0, s32 arg1);
void F2_func_001C27A0(u8 *arg0);
void F2_func_001C28B0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001CCAF0(void);
void F2_func_001D89C0(s32 arg0);
void F2_func_001D8A50(s32 arg0);
void F2_func_001D9130(void);
void F2_func_001D9170(s32 *arg0);
void F2_func_001DA1F0(s32 *arg0);
void F2_func_001DAD60(u8 *arg0, u8 *arg2);
void F2_func_001DADF0(void);
void F2_func_001DB2E0(void);
void func_0018D730(void);
void func_001AE810(u16 *src, u16 *dst);
void func_001B0BE0(u16 *anims, s32 first, s32 n);
void func_001B0C60(u8 *set);
void func_001B0E90(void);
void func_001B0EC0(void);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B3DB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_001B4320(s32 x, s32 y);
void func_001B5FB0(char *s);
void func_001B70B0(f32 *pos, s32 id);
void func_001B8AC0(s32 player, s32 kind);
void func_001BFFB0(char *src, char *dst);
void func_001C06A0(u8 *tag);
void func_001CA4B0(u8 state);
void func_001D0300(s32 first, s32 n);
void func_001D35E0(DrawObjFull *obj, u8 kind, u8 costume);
void func_001D4B00(u16 *file, MotionSet *set, s32 size, u8 mode);
void func_001D6EF0(const char *name, u32 slot);
void func_00684FC0(u8 *data, s32 kind, s32 slot);
void func_00685380(void);

void F2_func_001AAD20(void) {
    u8 frame[0x20];

    s32 temp_v0;

    temp_v0 = func_0034B080((s32)D_00306590.unk1A);
    if (temp_v0 > 0) {
        if (temp_v0 >= 6) {
            return;
        }
        sprintf((char *)(frame + 0x10), F2_D_0023DA28, (u8 *) temp_v0);
        func_00128400(2, (s32) (frame + 0x10), 0, (s32)F2_D_00541120);
        do {
        } while (ADXF_GetPtStat(2) != 3);
    }
}


void F2_func_001AC090(void) {
}


s32 F2_func_001AC0A0(void) {
    return 0;
}


void F2_func_001AC0B0(void) {
}


void F2_func_001AC0D0(void) {
}


u8 F2_func_001B0420(void) {
    return D_00306590.unkB;
}


void F2_func_001B1960(u8 *arg0, s32 arg1) {
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_a2;
    u32 var_a1;
    u32 var_v1;
    u8 *temp_v0;

    u8 *temp_v0_2;

    if ((arg1 & 0xFF) != 1) {
        var_a1 = 0;
        var_v0 = 0 * 2;
        do {
            temp_v0 = (u8 *)arg0 + var_v0;
            if (FIELD(temp_v0, u16, 0xFA4) & 0x8000) {
                FIELD(temp_v0, u16, 0xFA4) = 0;
            }
            var_a1 += 1;
            var_v0 = var_a1 * 2;
        } while (var_a1 < 0x7D0);
        func_001B0BE0((u16 *)((u8 *)arg0 + 4), 5, (s32)FIELD(arg0, u16, 0x1F44));
        return;
    }
    var_v1 = 0;
    var_v0_2 = 0 * 2;
    do {
        temp_v0_2 = (u8 *)arg0 + var_v0_2;
        if (!(FIELD(temp_v0_2, u16, 0xFA4) & 0x8000)) {
            FIELD(temp_v0_2, u16, 0xFA4) = 0;
        }
        var_v1 += 1;
        var_v0_2 = var_v1 * 2;
    } while (var_v1 < 0x7D0);
    temp_a2 = FIELD(arg0, u16, 0x1F46);
    func_001B0BE0((u16 *)((u8 *)arg0 + 4), 0x7D0 - temp_a2, (s32)temp_a2);
}


void F2_func_001B1B20(s32 arg0) {
    func_001B0C60((u8 *)D_004A8180 + (arg0 * 0x1F48));
}


void F2_func_001B1B40(void) {
    s32 var_s0;
    u16 temp_v0;

    u8 temp_v1;

    func_001B0E90();
    func_001B0EC0();
    temp_v1 = 0 & 0xFFFF;
    F2_D_004BEE86 = 0;
    temp_v0 = 0 & 0xFF;
    var_s0 = 0;
    F2_D_004BEE84 = 0;
    F2_D_004BCF41 = temp_v1;
    *D_004B7BA0 = temp_v1;
    F2_D_004C0DD6 = temp_v0;
    F2_D_004C0DD4 = temp_v0;
    F2_D_004BEE91 = 0;
    *D_004B9AF0 = 0;
    do {
        F2_func_001B1B20(var_s0);
        var_s0 += 1;
    } while ((u32)var_s0 < 8);
}


void F2_func_001B1E30(u8 *arg0) {
    memset(arg0, 0, 0x820);
    FIELD(arg0, s16, 0x810) = 0xFFFF;
}


void F2_func_001B2B20(void) {
    F2_func_001B2B50(1);
    F2_func_001B2B50(2);
    F2_func_001B2B50(3);
}


s32 F2_func_001B3820(void) {
    return 0;
}


void F2_func_001B4500(s32 arg0) {
    s32 var_a1;

    u8 *var_a2;

    var_a1 = 0;
    var_a2 = D_002F7450;
    do {
        if ((FIELD(var_a2, s16, 0) != 0) && (arg0 < (s32)FIELD(var_a2, u8, 0xB))) {
            FIELD(var_a2, s16, 0) = 0;
        }
        var_a1 += 1;
        var_a2 += 0x8C;
    } while (var_a1 < 0x20);
}


void F2_func_001B4710(void) {
    if (F2_D_0024AD48 != 0) {
        func_0018D710(F2_D_0024AD48);
        F2_D_0024AD48 = 0;
        D_00306590.unk2B = 0;
    }
}


s32 F2_func_001B8E30(void) {
    s32 var_a2;
    s32 var_v1;
    u8 *temp_a0;
    u8 *temp_a4;

    u8 *temp_a5;

    var_v1 = 0;
loop_6:
    if (var_v1 >= 4) {
        var_a2 = *F2_D_00396604;
        if (var_a2 == 0) {
            var_a2 = 0x300;
        }
        func_001AC220(1, 4, var_a2, (s32) *F2_D_00396603, (s32) *F2_D_00396608);
        return 0;
    }
    temp_a5 = D_003938F0 + (var_v1 * 0x3C);
    temp_a0 = F2_D_00395890 + (var_v1 * 0x1C);
    FIELD(temp_a5, s8, 0) = 0;
    temp_a4 = (u8 *)temp_a0 + 0xD00;
    FIELD(temp_a5, s8, 7) = 0;
    FIELD(temp_a5, s8, 6) = 0;
    FIELD(temp_a5, s8, 5) = 0;
    FIELD(temp_a5, s8, 4) = 0;
    if (!(FIELD(temp_a0, u16, 0xD02) & 0x8000) && (FIELD(temp_a0, u8, 0xD00) != 0)) {
        FIELD(temp_a5, s8, 0) = 1;
        FIELD(temp_a5, s8, 1) = (s8)((FIELD(temp_a4, u16, 2) & 0x8000) != 0);
        FIELD(temp_a5, s8, 2) = (s8)FIELD(temp_a4, u16, 2);
        FIELD(temp_a5, s8, 3) = (s8)(FIELD(temp_a4, u16, 4) & 0xF);
        FIELD(temp_a5, u8 *, 0x24) = temp_a4;
        FIELD(temp_a5, u8 *, 0x28) = (u8 *) F2_D_0021C9A0[FIELD(temp_a5, s8, 3)];
        FIELD(temp_a5, s16, 0x38) = (s16)FIELD(temp_a4, u8, 1);
        FIELD(temp_a5, f32, 0x2C) = (f32)FIELD(temp_a4, f32, 8);
        FIELD(temp_a5, f32, 0x30) = (f32)FIELD(temp_a4, f32, 0xC);
        FIELD(temp_a5, f32, 0x34) = (f32)FIELD(temp_a4, f32, 0x10);
        if (FIELD(temp_a5, u8 *, 0x28) == NULL) {
loop_4:
            goto loop_4;
        }
    }
    var_v1 += 1;
    goto loop_6;
}


void F2_func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    func_001ACCC0(arg0, arg1, arg2);
}


void F2_func_001B9A70(s32 arg0, s32 arg1) {
    s32 temp_v0;

    if (arg0 == 0) {
        switch (D_0048BF60.unkA1[0]) {
        case 5:
            break;
        default:
        case 0:
            func_001B8AC0(0, 5);
            break;
        }
    }
    temp_v0 = func_001AD570(1, 0);
    if (temp_v0 != 1) {
        if (temp_v0 == 2) {
            return;
        }
        func_001ACCC0(1, arg1, 5);
    }
}


u8 F2_func_001BBD90(void) {
    return F2_D_00307FD0;
}


s32 F2_func_001C2250(s32 arg0, s32 arg1, s8 *arg2, s32 arg3) {
    u8 frame[0xF0];
    s32 temp_v1;
    s32 var_a0;
    s32 var_s2;
    s8 *temp_v0;
    s8 *var_s0;
    s8 *var_s1;

    s8 *var_s4;

    var_s4 = arg2;
    var_s2 = 0;
    func_001B4320(arg0, arg1);
loop_13:
    if (*var_s4 == 0) {
        return 0;
    }
    temp_v0 = (s8 *)(func_001C05A0((char *)var_s4, (char *)(frame + 0x60)));
    if (temp_v0 == NULL) {
        var_s4 = (s8 *)(func_001C0600((char *)var_s4, (char *)(frame + 0x60)));
        if (arg3 == 0) {
            func_001B5FB0((char *)(frame + 0x60));
            goto loop_13;
        }
        var_s0 = (s8 *)(frame + 0x60);
        var_s1 = (s8 *)(frame + 0xEC);
loop_10:
        if ((u8) *var_s0 == 0) {
            goto loop_13;
        }
        temp_v1 = func_001B5450((u8 *) var_s0) & 3;
        var_a0 = 0;
        while (var_a0 < temp_v1) {
            var_a0 += 1;
            *var_s1 = *var_s0;
            var_s0 += 1;
            var_s1 += 1;
        }
        *var_s1 = 0;
        func_001B5FB0((char *)(frame + 0xEC));
        var_s2 += 1;
        var_s1 = (s8 *)(frame + 0xEC);
        if (var_s2 >= arg3) {
            return var_s2;
        }
        goto loop_10;
    }
    func_001C06A0((u8 *) (frame + 0x60));
    var_s4 = temp_v0;
    goto loop_13;
}


void F2_func_001C27A0(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    s32 var_s0;

    FIELD(arg0, s32, 0x10) = (s32)FIELD(FIELD(arg0, u8 *, 0xC), s32, 0);
    FIELD(arg0, s32, 0x14) = (s32)FIELD(FIELD(arg0, u8 *, 0xC), s32, 4);
    FIELD(arg0, s8, 0x18) = 0;
    FIELD(arg0, s8, 0x118) = 0;
    temp_a0 = FIELD(FIELD(arg0, u8 *, 0xC), s32, 8);
    var_s0 = 0;
    if (temp_a0 != -1) {
        func_001BFFB0((char *)FIELD((FIELD(arg0, s32, 8) + (temp_a0 * 4)), s8 *, 0), (char *)((u8 *)arg0 + 0x18));
        var_s0 = 1;
    }
    temp_a0_2 = FIELD(FIELD(arg0, u8 *, 0xC), s32, 0xC);
    if (temp_a0_2 != -1) {
        func_001BFFB0((char *)FIELD((FIELD(arg0, s32, 8) + (temp_a0_2 * 4)), s8 *, 0), (char *)((u8 *)arg0 + 0x118));
        var_s0 += 1;
    }
    FIELD(arg0, u8 *, 0xC) = (u8 *) (FIELD(arg0, u8 *, 0xC) + 0x10);
    switch (var_s0) {
    case 0:
        FIELD(arg0, s32, 0x21C) = 0;
        FIELD(arg0, s32, 0x218) = 0;
        break;
    case 1:
        FIELD(arg0, s32, 0x218) = 0x176;
        FIELD(arg0, s32, 0x21C) = 0;
        break;
    case 2:
        FIELD(arg0, s32, 0x218) = 0x176;
        FIELD(arg0, s32, 0x21C) = (s32)(FIELD(arg0, s32, 0x218) + 0x18);
        break;
    }
}


void F2_func_001C28B0(s32 arg0) {
    memset(F2_D_003160B0, 0, 0x220);
    F2_D_003160B8 = (s32)F2_D_0021EA20;
    F2_D_003160BC = F2_D_0021E9F0[arg0];
    F2_func_001C27A0(F2_D_003160B0);
}


void F2_func_001C2920(void) {
    FIELD(F2_D_003160B0, s32, 0) = 1;
}


void F2_func_001C2930(void) {

    if (FIELD(F2_D_003160B0, s32, 0) == 2) {
        goto block_6;
    }
    if (FIELD(F2_D_003160B0, s32, 0) == 1) {
        goto block_4;
    }
    if (FIELD(F2_D_003160B0, s32, 0) == 0) {
        goto block_16;
    }
    goto block_16;
block_4:
    if (FIELD(F2_D_003160B0, s32, 4) < FIELD(F2_D_003160B0, s32, 0x10)) {
        goto block_16;
    }
    FIELD(F2_D_003160B0, s32, 0) = (s32) (FIELD(F2_D_003160B0, s32, 0) + 1);
block_6:
    if (FIELD(F2_D_003160B0, s32, 4) < FIELD(F2_D_003160B0, s32, 0x14)) {
        goto block_10;
    }
    if (*FIELD(F2_D_003160B0, s32 *, 0xC) >= 0) {
        goto block_9;
    }
    FIELD(F2_D_003160B0, s32, 0) = 0;
    goto block_16;
block_9:
    F2_func_001C27A0(F2_D_003160B0);
    FIELD(F2_D_003160B0, s32, 0) = 1;
    goto block_4;
block_10:
    if (FIELD(F2_D_003160B0, s8, 0x18) == 0) {
        goto block_13;
    }
    if (FIELD(F2_D_003160B0, s32, 0x218) == 0) {
        goto block_13;
    }
    func_001B3720(1, 0, FIELD(F2_D_003160B0, s32, 0x218), 1, 0x18, F2_D_003160B0 + 0x18);
block_13:
    if (FIELD(F2_D_003160B0, s8, 0x118) == 0) {
        goto block_16;
    }
    if (FIELD(F2_D_003160B0, s32, 0x21C) == 0) {
        goto block_16;
    }
    func_001B3720(1, 0, FIELD(F2_D_003160B0, s32, 0x21C), 1, 0x18, F2_D_003160B0 + 0x118);
block_16:
    if (FIELD(F2_D_003160B0, s32, 0) == 0) {
        goto block_18;
    }
    FIELD(F2_D_003160B0, s32, 4) = (s32) (FIELD(F2_D_003160B0, s32, 4) + 1);
block_18:
    return;
}


void F2_func_001CCAF0(void) {
    D_00318321 = 0;
    F2_D_0024AE18 = F2_D_00249564;
    func_001CA4B0(5);
}


s32 F2_func_001CE640(void) {
    if (D_003181D6 == 7) {
        return 0;
    }
    return func_001CAB70(&D_00316930) + func_001CAB70(&D_00317990);
}


void F2_func_001D89C0(s32 arg0) {
    u8 frame[0xB0];
    s32 temp_a2;
    s32 temp_s0;

    s32 temp_s1;

    temp_a2 = arg0 & 0xFF;
    temp_s0 = temp_a2 * 0x1F48;
    if (FIELD((F2_D_004AD501 + temp_s0), u8, 0) == 0) {
        temp_s1 = D_00306590.unk4C;
        sprintf((char *)(frame + 0x30), (const char *)F2_D_002476E0, (u8 *) temp_a2);
        func_001D4B00((u16 *) temp_s1, (MotionSet *)((u8 *)D_004A8180 + temp_s0), func_001CFBB0((const char *)(frame + 0x30), (u8 *) temp_s1, 0x20001, 0), 0);
    }
}


void F2_func_001D9130(void) {
    func_001D0300(1, 4);
    func_001D0300(0xA, 1);
    func_0018D730();
}


void F2_func_001D9170(s32 *arg0) {
    u8 frame[0x180];
    s32 *var_s2;
    s32 *var_s5;
    s32 temp_s1;
    s32 temp_s6;
    s32 var_s3;
    s32 var_s4;
    u16 *temp_a0;

    u16 *temp_s0;

    var_s2 = arg0;
    temp_s1 = D_00306590.unk4C;
    temp_s0 = (u16 *)(temp_s1 + 0x100000);
    strcpy((char *)(frame + 0x80), (const char *)D_002384C0);
    if (func_001CFBB0((const char *)(frame + 0x80), (u8 *) temp_s1, 1, 0) != 0) {
        temp_s6 = FIELD(temp_s1, s32, 4);
        var_s5 = (s32 *)(temp_s1 + 8);
        var_s4 = 1;
        var_s3 = 0;
        while (var_s3 < (temp_s6 - 1)) {
            temp_a0 = (u16 *)(temp_s1 + *var_s5);
            var_s5 = (s32 *)((u8 *)var_s5 + 8);
            func_001AE810(temp_a0, temp_s0);
            func_001CFE20(var_s4, (u32)temp_s0);
            *var_s2 = func_001D04D0(var_s4);
            var_s4 += 1;
            var_s2 = (s32 *)((u8 *)var_s2 + 4);
            var_s3 += 1;
        }
    }
}


void F2_func_001DA1F0(s32 *arg0) {
    s32 *spBC;
    u8 *spA0;
    s32 *temp_fp;
    s32 *var_s4;
    s32 temp_s7;
    s32 var_a1;
    s32 var_s2;
    s32 var_s3;
    u8 *temp_a0_2;
    u8 *var_a2;
    u8 *var_a3;
    u8 *temp_a0;

    u8 *var_s1;

    var_s4 = (s32 *)((u8 *)arg0 + 0x10);
    var_s3 = 0;
    spBC = arg0;
    D_003ACBF0 = (s16) *arg0;
    while (var_s3 < D_003ACBF0) {
        temp_a0 = (u8 *)&D_0039A3D0 + (var_s3 * 4);
        FIELD(temp_a0, s16, 0x128E4) = (s16)FIELD(var_s4, s16, 0);
        FIELD(temp_a0, u8, 0x128E6) = (u8)FIELD(var_s4, u8, 2);
        FIELD(temp_a0, u8, 0x128E7) = (u8)FIELD(var_s4, u8, 3);
        if ((s8)FIELD(temp_a0, u8, 0x128E7) != 0) {
            var_s2 = 0;
            spA0 = (u8 *)&D_0039A3D0 + (var_s3 << 7) + 0x12A64;
            var_s1 = (u8 *)spBC + FIELD(var_s4, s32, 4);
            while (var_s2 < (s8)FIELD(temp_a0, u8, 0x128E7)) {
                temp_s7 = var_s2 * 4;
                temp_fp = (s32 *)((u8 *)spA0 + temp_s7);
                *temp_fp = func_001B0400() & 0xFFFF;
                var_a1 = 0x13;
                temp_a0_2 = D_004BEEF0[*temp_fp];
                var_a2 = temp_a0_2;
                var_a3 = D_004BEEF0[FIELD(((u8 *)&D_0039A3D0 + (FIELD((FIELD(&D_0039A3D0, s32, 0x808) + ((s8)FIELD(temp_a0, u8, 0x128E6) * 0x98) + temp_s7), s32, 8) * 2)), u16, 8)];
                do {
                    var_a1 -= 1;
                    FIELD(var_a2, s32, 0) = (s32)FIELD(var_a3, s32, 0);
                    var_a3 += 4;
                    var_a2 += 4;
                } while (var_a1 > 0);
                var_s2 += 1;
                FIELD(temp_a0_2, f32, 0x24) = (f32)FIELD(var_s1, f32, 0);
                FIELD(temp_a0_2, f32, 0x28) = (f32)FIELD(var_s1, f32, 4);
                FIELD(temp_a0_2, f32, 0x2C) = (f32)FIELD(var_s1, f32, 8);
                FIELD(temp_a0_2, f32, 0x30) = (f32)FIELD(var_s1, f32, 0xC);
                FIELD(temp_a0_2, f32, 4) = (f32)FIELD(var_s1, f32, 0x10);
                FIELD(temp_a0_2, f32, 8) = (f32)FIELD(var_s1, f32, 0x14);
                FIELD(temp_a0_2, f32, 0xC) = (f32)FIELD(var_s1, f32, 0x18);
                FIELD(temp_a0_2, f32, 0x10) = (f32)FIELD(var_s1, f32, 0x1C);
                var_s1 = (u8 *)((u8 *)var_s1 + 0x20);
            }
        }
        var_s4 = (s32 *)((u8 *)var_s4 + 8);
        var_s3 += 1;
    }
}


void F2_func_001DAD60(u8 *arg0, u8 *arg2) {
    u8 frame[0xA0];

    u16 temp_v0;

    temp_v0 = FIELD(arg0, u16, 0xBC8);
    if (temp_v0 == 0) {
        sprintf((char *)(frame + 0x20), F2_D_00247988, (u8 *) FIELD(arg0, u8, 0xBB0));
    } else if ((temp_v0 & 0xFFFF) == 0x5B) {
        sprintf((char *)(frame + 0x20), (const char *)F2_D_00247998);
    } else {
        sprintf((char *)(frame + 0x20), (const char *)F2_D_002479A8, (u8 *) FIELD(arg0, u8, 0xBB0));
    }
    func_001D6EF0((const char *)(frame + 0x20), FIELD(arg0, u8, 3) + 4);
}


void F2_func_001DADF0(void) {
    u8 frame[0x90];

    sprintf((char *)(frame + 0x10), (const char *)F2_D_002479B8, (u8 *) D_00306590.unk1A);
    func_001D6EF0((const char *)(frame + 0x10), 0xD);
}

#endif

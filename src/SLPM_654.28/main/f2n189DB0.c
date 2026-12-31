#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "camera.h"
#include "drawlist.h"
#include "enemykind.h"
#include "kernel.h"
#include "sce.h"

char *strcpy(char *d, const char *s);
extern char D_002241D0[];
extern char D_00224200[];
extern char D_00224218[];
extern char D_00232180[];
extern char D_00293200[0x100];
extern char D_00293300[0x10];
extern char D_00293310[0x10];
extern char D_00293390[2][0x100];
extern s16 D_00309040[];
extern s16 D_0031E7FC;
extern s16 D_0031E800;
extern s32 *D_0023BC54;
extern s32 D_002173E0[];
extern s32 D_00239F04;
extern s32 D_00239FE4;
extern s32 D_00239FE8;
extern s32 D_0023BAF8;
extern s32 D_0023BBB4;
extern s32 D_0023BBBC;
extern s32 D_0023BBC4;
extern s32 D_0023BBC8;
extern s32 D_0023BBCC;
extern s32 D_0023BC0C;
extern s32 D_0023BC18;
extern s32 D_0023BC20;
extern s32 D_0023BC2C;
extern s32 D_0023BC30;
extern s32 D_0023BC64;
extern s32 D_0029CC80;
extern s32 D_0029CC84;
extern s32 D_0029CC88;
extern s32 D_0029CC8C;
extern s32 D_0029CC94;
extern s32 D_0029CDD0;
extern s32 D_00309030[];
extern s32 D_00309074;
extern s32 D_0031E814[];
extern s32 D_00320980;
extern s32 D_00320984;
extern s32 D_00320988;
extern s32 D_0032098C;
extern s32 D_00320990;
extern s32 D_00320994;
extern s32 D_00320998;
extern s32 D_0032099C;
extern s32 F2_D_0024ADD4;
extern s8 D_0023BC38;
extern s8 D_00293490;
extern s8 D_0031FB70;
extern u16 D_0023BC60;
extern u16 D_0023BC62;
extern u16 D_0023BC6C;
extern u16 D_00309038;
extern u16 D_00320970;
extern u16 D_00320972;
extern u16 D_00320974;
extern u16 D_00320976;
extern u16 D_00320978;
extern u8 D_001BB6E0[];
extern u8 D_00216930[];
extern u8 D_00217390[];
extern u8 D_00223AC0[];
extern u8 D_00223AD0[];
extern u8 D_00232188[];
extern u8 D_00232190[];
extern u8 D_00232198[];
extern u8 D_002321A0[];
extern u8 D_002321A8[];
extern u8 D_002321B0[];
extern u8 D_002321C8[];
extern u8 D_00232208[];
extern u8 D_00232228[];
extern u8 D_00234E08[];
extern u8 D_00234E40[];
extern u8 D_00239F68[];
extern u8 D_00239F69[];
extern u8 D_0023BC08[];
extern u8 D_0023BC24;
extern u8 D_0023BC28;
extern u8 D_0023BC34;
extern u8 D_0023BC68[];
extern u8 D_0023BC6E;
extern u8 D_0023BC6F;
extern u8 D_00241C70[];
extern u8 D_0029B480[];
extern u8 D_0029BC80[];
extern u8 D_0029C480[];
extern u8 D_00306690[];
extern u8 D_003069D0[];
extern u8 D_00309050[];
extern u8 D_0031E7F0[];
extern u8 D_0031E810[];
extern u8 D_0031F86C;
extern u8 D_0031F86D;
extern u8 D_0031F870[];
extern u8 D_0031F970[];
extern u8 D_0031FA70[];
extern u8 D_0031FB80[];
extern u8 D_003209A0[];
extern u8 F2_D_0023DF98[];
extern u8 F2_D_0023DFA0[];
extern void *D_00293330[4];
extern void *D_00293350[5];
f32 func_001BBB60(u8 *arg0);
s32 func_001006E8(s32 arg0, s32 arg1);
s32 func_00119688(s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5, s32 a5);
s32 func_00119FB0(s32 arg0);
s32 func_0011A078(s32 a0);
s32 func_0011A1E0(s32 arg1, s32 a1);
s32 func_0011AAC0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_0011AD30(s32 a0);
s32 func_0018D380(s8 *arg0, s32 arg1, s32 arg2);
s32 func_0018D450(s8 *arg0, s32 arg1, s32 arg2);
s32 func_00194960(void *l);
s32 func_001A0080(s8 *fmt, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
s32 func_001A8580(s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7);
s32 func_001B5160(u32 c, s32 encoding);
s32 func_001BB800(void);
s32 func_001BC5A0(void);
s32 func_001BC6F0(void);
s32 func_001BC720(s32 arg0);
s32 func_001BC770(void);
s32 func_001BC7D0(s8 *arg0, s32 arg1, s32 arg2);
s32 func_001C3BD0(void);
s32 func_001C53E0(void);
s32 func_001C5580(s32 kind, s32 make);
s32 func_001C59A0(s32 *sock);
s32 func_001C5A90(void);
s32 func_001C5AD0(char *name, s32 a, s32 b);
s32 func_001C5B30(void);
s32 func_001C5CB0(void);
s32 func_001C5CE0(void *p);
s32 func_001C5D10(void *p);
s32 func_001C5D90(s32 kind, s32 make, s32 a, s32 b, char **p);
s32 func_001C5EC0(void);
s32 func_001C5F00(void *u);
s32 func_001C61D0(void);
s32 func_001C6200(void);
s32 func_001C6220(void *p);
s32 func_001C6430(void);
s32 func_001C6460(void);
s32 func_001C65A0(void);
s32 func_001C6620(void);
s32 func_001C6650(void);
s32 func_001C66D0(s32 a, s32 b);
s32 func_001C6740(void);
s32 func_001C67A0(void);
s32 func_001C6800(char *name, s32 *a);
s32 func_001C6860(s32 *a, s32 b);
s32 func_001C6890(s32 *a);
s32 func_001C6900(s32 a, s32 *b);
s32 func_001C6940(s32 a);
s32 func_001CD0A0(void);
s32 func_001CD440(void);
s32 func_001CD4F0(void);
s32 func_001CD540(void);
s32 func_001CD550(void);
s32 func_001CD6B0(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s8 *arg7);
s32 func_001CEE40(s8 *arg0, s16 *arg1);
s32 printf(const char *f, ...);
s32 sprintf(char *s, const char *f, ...);
s8 func_001B75E0(DrawObjFull *o);
u16 func_005445D0(f32 *p);
u32 *func_001B55A0(u32 *p, s32 size);
u32 *func_001B5860(DrawList *dl, u32 *p);
u32 *func_001B58E0(DrawList *dl, u32 *p, u8 *glyph, s32 half);
u32 func_001B50D0(u32 c, s32 encoding);

u8 *func_001B4960(DrawList *dl, s32 glyph);
void *func_001B5BE0(void *arg0, s64 arg1);
void *memset(void *p, s32 c, u32 n);
void func_00119A10(s32 a0);
void func_00190E00(f32 *out, const f32 *m);
void func_001919D0(void *arg0, s32 arg1);
void func_001A5370(void);
void func_001A54F0(void);
void func_001A5BE0(void);
void func_001A7F90(s8 *arg0, s8 *arg1);
void func_001A96D0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001B2400(u32 arg0, f32 fparg0);
void func_001B2600(s32 a, s32 line, s32 color, s8 *s, s16 arg_sp0);
void func_001B26D0(s32 x, s32 y, s32 color, s32 a, s8 *fmt, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
void func_001B27B0(s32 x, s32 line, s8 *fmt, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
void func_001B28D0(s32 arg0, s32 arg1);
void func_001B2900(u32 arg0);
void func_001B2960(s32 arg0, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s32 arg_sp0);
void func_001B29F0(s8 *arg0);
void func_001B2B50(s32 arg0, s32 arg1);
void func_001B47A0(u8 *arg0);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_001BB570(void);
void func_001BB610(void);
void func_001BBAD0(void);
void func_001BBD30(u8 *arg0, s32 arg1);
void func_001BBFC0(u8 *arg0);
void func_001BC530(void);
void func_001C7870(void);
void func_001CCE70(s64 arg4, s64 arg5, s64 arg6, s64 arg7);
void func_001CD2E0(void);
void func_0034A320(void);

void func_001A5370(void) {
    func_001A54F0();
    func_001A5BE0();
}


void func_001A96D0(void) {
}


void func_001B2400(u32 arg0, f32 fparg0) {
    u8 frame[0xE0];
    s32 var_v0;
    s32 var_v0_2;
    u32 var_s5;

    u8 *temp_a0;

    func_001AE9C0(0x6C, 1);
    func_001919D0((frame + 0x80), 0);
    func_001AE9C0(0x1A, arg0);
    var_s5 = 0;
    var_v0 = 0 * 2;
    do {
        temp_a0 = D_00216930 + ((var_v0 + var_s5) * 8);
        FIELD((f32 *)(frame + 0xC0), f32, 0) = FIELD(temp_a0, f32, 0);
        FIELD((f32 *)(frame + 0xC0), f32, 4) = (f32)FIELD(temp_a0, f32, 4);
        FIELD((f32 *)(frame + 0xC0), f32, 8) = (f32)FIELD(temp_a0, f32, 8);
        FIELD(frame, f32, 0xC0) *= fparg0;
        FIELD(frame, f32, 0xC4) *= fparg0;
        FIELD(frame, f32, 0xC8) *= fparg0;
        FIELD((frame + 0xCC), f32, 0) = (f32)FIELD(temp_a0, f32, 0xC);
        FIELD((frame + 0xCC), f32, 4) = (f32)FIELD(temp_a0, f32, 0x10);
        FIELD((frame + 0xCC), f32, 8) = (f32)FIELD(temp_a0, f32, 0x14);
        switch (var_s5) {
        default:
            var_v0_2 = 0x80FF0000;
            if (var_s5 == 0) {
                FIELD(frame, s32, 0xDC) = 0x80FF0000;
                goto block_8;
            }
            break;
        case 1:
            var_v0_2 = 0x8000FF00;
            FIELD(frame, s32, 0xDC) = 0x8000FF00;
            goto block_8;
            break;
        case 2:
                        var_v0_2 = 0x800000FF;
                        FIELD(frame, s32, 0xDC) = 0x800000FF;
            block_8:
                        FIELD(frame, s32, 0xD8) = var_v0_2;
            break;
        }
        FIELD(frame, s32, 0xDC) |= 0x7F7F7F;
        func_00194960((f32 *)(frame + 0xC0));
        var_s5 += 1;
        var_v0 = var_s5 * 2;
    } while (var_s5 < 3);
    func_001AE9C0(0x1A, (u32) (frame + 0x80));
}


void func_001B28D0(s32 arg0, s32 arg1) {
    if (D_00306590.fontTbp != 0) {
        D_0029CC88 = arg0;
        D_0029CC8C = arg1;
    }
}


void func_001B2900(u32 arg0) {
    if (D_00306590.fontTbp != 0) {
        D_0029CC94 = ((u32)((arg0 >> 0x10) & 0xFF) >> 1) | ((((u32)((arg0 >> 8) & 0xFF) >> 1) << 8) | ((((arg0 >> 0x18) & 0x80) << 0x18) | (((u32)(arg0 & 0xFF) >> 1) << 0x10)));
    }
}


void func_001B2B50(s32 arg0, s32 arg1) {
    if (D_00306590.fontTbp != 0) {
        D_0029CC80 = arg0;
        D_0029CC84 = arg1;
    }
}


void func_001B47A0(u8 *arg0) {
    s32 temp_s4;
    s32 var_s3;
    s32 var_v0;
    u32 *temp_s0;
    u32 *temp_s1;
    u32 *temp_v0_2;
    u32 *var_s0;
    u32 temp_v0;
    u8 *var_s5;
    u8 temp_a0;

    u8 temp_v1;

    var_s5 = arg0;
    if ((u32)D_0029CDD0 >= 0x170) {
        temp_s0 = D_0029CD80.ptr;
        var_s0 = func_001B5BE0(func_001B5860((DrawList *)&D_0029CD80, func_001B55A0(temp_s0, D_0029CD80.glyphSize)), (s64)temp_s0);
        temp_s1 = var_s0;
        D_0029CD80.unk50 -= 0x170;
        temp_s4 = D_0029CD80.x;
loop_2:
        if ((u32)D_0029CD80.unk50 >= 0x130) {
            temp_a0 = *var_s5;
            var_s5 += 1;
            if (temp_a0 != 0) {
                if (temp_a0 == 0xA) {
                    D_0029CD80.x = temp_s4;
                    D_0029CD80.y += D_0029CD80.size;
                    goto loop_2;
                }
                if (((temp_a0 >= 0x80) && (temp_a0 < 0xA0)) || ((temp_a0 >= 0xE0) && (temp_a0 < 0x100))) {
                    temp_v1 = *var_s5;
                    var_s5 += 1;
                    if (temp_v1 != 0) {
                        var_s3 = 0;
                        var_v0 = (temp_a0 << 8) | temp_v1;
                        temp_v0 = func_001B50D0((u32)var_v0, D_0029CD80.encoding);
                        if (temp_v0 < (u32)D_0029CD80.glyphs) {
                            var_s0 = func_001B58E0((DrawList *)&D_0029CD80, var_s0, func_001B4960((DrawList *)&D_0029CD80, (s32)temp_v0), var_s3);
                            D_0029CD80.unk50 -= 0x120;
                            D_0029CD80.count += 1;
                        }
                        D_0029CD80.x += (u32)D_0029CD80.size >> var_s3;
                        goto loop_2;
                    }
                    goto block_16;
                }
                var_v0 = func_001B5160(temp_a0 & 0xFF, D_0029CD80.encoding);
                var_s3 = 1;
                temp_v0 = func_001B50D0((u32)var_v0, D_0029CD80.encoding);
                if (temp_v0 < (u32)D_0029CD80.glyphs) {
                    var_s0 = func_001B58E0((DrawList *)&D_0029CD80, var_s0, func_001B4960((DrawList *)&D_0029CD80, (s32)temp_v0), var_s3);
                    D_0029CD80.unk50 -= 0x120;
                    D_0029CD80.count += 1;
                }
                D_0029CD80.x += (u32)D_0029CD80.size >> var_s3;
                goto loop_2;
            }
block_16:
            temp_v0_2 = func_001B5BE0(var_s0, (s64)temp_s1);
            D_0029CD80.unk50 -= 0x10;
            D_0029CD80.ptr = temp_v0_2;
        }
    }
}


s32 func_001BB800(void) {
    u8 frame[0x1B0];
    s32 temp_a2_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a1_2;
    u32 var_a1;
    u32 var_s0;
    u32 var_s1;
    u8 *temp_a1;
    u8 *temp_a2;

    u8 *temp_v1;

    D_0023BBCC = 0;
    memset(D_00306690, 0, 0x340);
    temp_v0_3 = sceDevctl(D_00232180, 0x4802, 0, 0, 0, 0);
    if (temp_v0_3 < 0) {
        return temp_v0_3;
    }
    temp_v0_2 = sceDevctl(D_00232180, 0x4801, 0, 0, 0, 0);
    if (temp_v0_2 < 0) {
        return temp_v0_2;
    }
    var_s0 = 0x40000;
    while ((u32)temp_v0_2 >= var_s0) {
        temp_v1 = D_00306690 + (D_0023BBCC << 5);
        FIELD(temp_v1, u32, 0xC) = var_s0;
        if (var_s0 >= 0x200000) {
            sprintf((char *)((u8 *)temp_v1 + 0x10), (const char *)D_002321A0, var_s0 >> 0x15);
        } else {
            sprintf((char *)((u8 *)temp_v1 + 0x10), (const char *)D_002321A8, var_s0 >> 0xB);
        }
        var_s0 *= 2;
        D_0023BBCC += 1;
    }
    temp_v0 = func_00119FB0((s32)D_00232180);
    if (temp_v0 < 0) {
        return temp_v0;
    }
    var_s1 = 0;
    while (func_0011A1E0(temp_v0, (s32) (frame + 0x60)) > 0) {
        var_s1 += FIELD(frame, s32, 0x68);
        if (FIELD(frame, s32, 0x60) == 0) {
            var_a1 = 0;
            while (var_a1 < (u32)D_0023BBCC) {
                temp_a2 = D_00306690 + (var_a1 << 5);
                if (FIELD(frame, s32, 0x68) == FIELD(temp_a2, s32, 0xC)) {
                    FIELD(temp_a2, s32, 0) = (s32)(FIELD(temp_a2, s32, 0) + 1);
                    FIELD(temp_a2, s32, 8) = (s32)(FIELD(temp_a2, s32, 8) + 1);
                }
                var_a1 += 1;
            }
        }
    }
    func_0011A078(temp_v0);
    temp_a2_2 = D_0023BBCC - 1;
    var_a1_2 = temp_a2_2;
    do {
        var_a0 = temp_v0_2;
loop_26:
        if ((u32)var_a0 >= 0x40000) {
            if (((var_s1 % (u32)var_a0) == 0) && ((u32)(var_s1 + var_a0) < (u32)temp_v0_3)) {
                var_s1 += var_a0;
                temp_a1 = D_00306690 + (var_a1_2 << 5);
                FIELD(temp_a1, s32, 4) = (s32)(FIELD(temp_a1, s32, 4) + 1);
                FIELD(temp_a1, s32, 8) = (s32)(FIELD(temp_a1, s32, 8) + 1);
            } else {
                var_a1_2 -= 1;
                var_a0 = (s32)((u32)var_a0 >> 1);
                goto loop_26;
            }
        }
        var_a1_2 = temp_a2_2;
    } while ((u32)var_a0 >= 0x40000);
    return 0;
}


f32 func_001BBB60(u8 *arg0) {
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_a0_2;
    u8 *var_a1;

    u8 *temp_v0;

    D_0023BBBC = (s32)arg0;
    temp_v0 = memset(arg0, 0, 0x44);
    FIELD(arg0, s32, 8) = 1;
    FIELD(arg0, u8 *, 0xC) = (u8 *) ((u8 *)(u8 *)arg0 + 0x100);
    FIELD(arg0, u8 *, 0x18) = D_00217390;
    FIELD(arg0, s32, 0x10) = 0x20000;
    FIELD(arg0, s32, 0x14) = 0x20000;
    var_a1 = FIELD(arg0, u8 *, 0x18);
    while (FIELD(var_a1, s32, 0) != 0) {
        FIELD(arg0, s32, 0x1C) += 1;
        temp_v1 = FIELD(arg0, s32, 0x10);
        FIELD(arg0, s32, 0x20) += ((temp_v1 < 0) ? (s32)(temp_v1 + 0x1FF) >> 9 : temp_v1 >> 9);
        temp_a0 = FIELD(arg0, s32, 0x10);
        temp_v1_2 = temp_a0 * ((s32)((FIELD(var_a1, s32, 4) + temp_a0) - 1) / temp_a0);
        var_a0_2 = temp_v1_2 >> 9;
        if (temp_v1_2 < 0) {
            var_a0_2 = (s32)(temp_v1_2 + 0x1FF) >> 9;
        }
        var_a1 += 0xC;
        FIELD(arg0, s32, 0x20) += var_a0_2;
    }
    temp_v1_3 = FIELD(arg0, s32, 0x10);
    FIELD(arg0, s32, 0x20) += ((temp_v1_3 < 0) ? (s32)(temp_v1_3 + 0x1FF) >> 9 : temp_v1_3 >> 9);
    temp_v1_4 = FIELD(arg0, s32, 0x10);
    FIELD(arg0, s32, 0x20) += ((temp_v1_4 < 0) ? (s32)(temp_v1_4 + 0x1FF) >> 9 : temp_v1_4 >> 9);
    temp_v1_5 = FIELD(arg0, s32, 0x10);
    FIELD(arg0, s32, 0x20) += ((temp_v1_5 < 0) ? (s32)(temp_v1_5 + 0x1FF) >> 9 : temp_v1_5 >> 9);
    temp_v1_6 = FIELD(arg0, s32, 0x10);
    FIELD(arg0, s32, 0x20) += ((temp_v1_6 < 0) ? (s32)(temp_v1_6 + 0x1FF) >> 9 : temp_v1_6 >> 9);
    return (*(f32 *)&temp_v0);
}


void func_001BBD30(u8 *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = -5;
    if (arg1 == -5) {
    } else {
        var_v0 = -0x63;
    }
    FIELD(arg0, s32, 8) = var_v0;
    func_001BC530();
}


void func_001BBFC0(u8 *arg0) {
    u8 frame[0x180];
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s2;
    s32 var_s5;
    s8 *temp_s6;

    s8 var_s0;

    var_s2 = D_0023BBC4;
    temp_s3 = D_002173E0[D_0023BBC8];
    func_001BC7D0((s8 *)(frame + 0x80), (s32)D_002321B0, 0x1234);
    sprintf((char *)(frame + 0x100), (const char *)D_002321C8, (frame + 0x80), D_00306690 + (var_s2 << 5) + 0x10);
    temp_v0 = sceOpen((const char *)(frame + 0x100), 0x203);
    var_s5 = temp_v0;
    if (temp_v0 < 0) {
        func_001BBD30(arg0, var_s5);
        return;
    }
    temp_s1 = var_s5;
loop_8:
    var_s2 -= 1;
    if (var_s2 < 0) {
        sceWrite(temp_s1, (const void *)FIELD(arg0, s32, 0xC), FIELD(arg0, s32, 0x30));
        sceClose(temp_s1);
        FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
        return;
    }
    var_s0 = FIELD((temp_s3 + var_s2), s8, 0);
    temp_s6 = (s8 *)(D_00306690 + (var_s2 << 5) + 0x10);
loop_7:
    if (var_s0 <= 0) {
        goto loop_8;
    }
    temp_v0_2 = func_00119688(temp_s1, (u8 *)0x6801, (u32)temp_s6, strlen((const char *)temp_s6) + 1, 0, 0);
    var_s5 = temp_v0_2;
    if (temp_v0_2 < 0) {
        sceClose(temp_s1);
        func_001BBD30(arg0, var_s5);
        return;
    }
    var_s0 -= 1;
    goto loop_7;
}


s32 func_001BC5A0(void) {
    D_0023BBB4 = 0;
    switch (func_001BC6F0()) {
    case -2:
        return -4;
    case -19:
        return -1;
    case 0:
        return 0;
    default:
        return -0x63;
    }
}


s32 func_001BC720(s32 arg0) {
    u8 frame[0x120];

    func_001BC7D0((s8 *)(frame + 0x20), (s32)D_002321B0, 0x1234);
    return func_0011AAC0(D_00232208, (u8 *) (frame + 0x20), arg0 | 4, 0, 0);
}


s32 func_001BC770(void) {
    return func_0011AD30((s32)D_00232208);
}


s32 func_001BC7D0(s8 *arg0, s32 arg1, s32 arg2) {
    s32 var_a2;
    s32 var_a4;
    s32 var_v1;
    s8 *var_a3;
    s8 temp_a1;

    u32 temp_v0;

    sprintf((char *)arg0, (const char *)D_00232228, arg1);
    temp_v0 = strlen((const char *)arg0);
    var_a3 = &arg0[temp_v0];
    var_a2 = arg2 & 0xFFFF;
    var_a4 = 0;
loop_10:
    var_v1 = var_a4 < 8;
    while (var_v1 != 0) {
        var_a2 = ((s32)(((!(var_a2 & 0xFFFF)) ? 1 & 0xFFFF : var_a2 & 0xFFFF) * 0xB0) % 65363) & 0xFFFF;
        temp_a1 = var_a2 & 0x7F;
        if (((temp_a1 < 0x30) || (temp_a1 >= 0x3A)) && ((temp_a1 < 0x41) || (temp_a1 >= 0x5B))) {
            var_v1 = var_a4 < 8;
            if (temp_a1 >= 0x61) {
                if (temp_a1 < 0x7B) {
                    *var_a3 = temp_a1;
                    var_a4 += 1;
                    var_a3 += 1;
                    goto loop_10;
                }
                goto loop_10;
            }
        } else {
            *var_a3 = temp_a1;
            var_a4 += 1;
            var_a3 += 1;
            goto loop_10;
        }
    }
    *var_a3 = 0;
    return (s32)temp_v0;
}


void func_001CD2E0(void) {
    u8 frame[0x30];
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;

    s32 var_a2_2;

    var_a2 = 0;
    var_a0 = 0;
    if (D_0023BC54 != NULL) {
        if ((D_0023BC30 == 0) || (D_0023BC2C == 0)) {
            switch ((*D_0023BC54)) {
            case 2:
                func_001C5D10((frame + 0x10));
                var_a0 = FIELD(frame, s32, 0x1C);
                var_a2 = FIELD(frame, s32, 0x18);
                break;
            case 1:
                switch (D_0023BC38) {
                case 0:
                    break;
                case 2:
                    func_001C5D10((frame + 0x10));
                    var_a0 = FIELD(frame, s32, 0x1C);
                    var_a2 = FIELD(frame, s32, 0x18);
                    break;
                case 1:
                    func_001C6800((char *)D_0031FA70, (s32 *) D_0023BC08);
                    var_a2 = FIELD(D_0023BC08, s32, 0);
                    var_a0 = D_0023BC0C;
                    break;
                }
                break;
            }
        }
        var_a1 = D_0023BC30;
        if (var_a1 == 0) {
            var_a1 = var_a2;
        }
        var_a2_2 = D_0023BC2C;
        if (var_a2_2 == 0) {
            var_a2_2 = var_a0;
        }
        func_001C5AD0((char *)D_0031FA70, var_a1, var_a2_2);
        func_001CD0A0();
        func_001C7870();
    }
}


s32 func_001CD440(void) {
    u8 frame[0x20];


    if (FIELD(D_0023BC54, s32, 0) != 1) {
        return 0;
    }
    switch (func_001C6890((s32 *)(frame + 0x1C))) {
    case 0:
        return 0;
    case 1:
        if ((func_001C6900(0, (s32 *)(frame + 0x18)) > 0) && (func_001C53E0() == 0) && (func_001C6940(FIELD(frame, s32, 0x18)) == 0)) {
            FIELD(D_0023BC54, s32, 0x10) = FIELD(frame, s32, 0x18);
            return 0;
        }
        FIELD(D_0023BC54, s32, 0x10) = -1;
    default:
        return -1;
    }
}


s32 func_001CD4F0(void) {
    if (D_0023BC34 == 1) {
        if ((s16)D_0023BC60 == 1) {
            D_0023BC60 = 0;
            return 0;
        }

        return -1;
    }
    if ((s16)D_0023BC60 == 0) {
        D_0023BC60 = 1;
        return 0;
    }
    return -1;
}


s32 func_001CD540(void) {
    D_0023BC34 = (u8)(s16)D_0023BC60;
    return 0;
}


s32 func_001CD550(void) {
    s16 var_v0;

    var_v0 = 1;
    if (FIELD(D_003209A0, s16, 0) != 0) {
        var_v0 = 2;
        switch (FIELD(D_003209A0, s16, 0)) {
        case 1:
            FIELD(D_003209A0, s16, 0) = 3;
            break;
        case 3:
            goto block_9;
        case 2:
            FIELD(D_003209A0, s16, 0) = 0;
            break;
        }
    } else {
block_9:
        FIELD(D_003209A0, s16, 0) = var_v0;
    }
    return -(D_0023BC24 == FIELD(D_003209A0, s16, 0));
}


s32 func_001CD6B0(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s8 *arg7) {
    u8 frame[0xA0];
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_v1_2;
    s8 temp_a4;
    u8 *var_v0;
    u8 var_v1;

    u8 var_v1_2;

    if (func_001CD440() < 0) {
        *arg7 = -0x51;
        *arg0 = 2;
        *arg1 = 0;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
        return 0;
    }
    var_v1 = D_0031F86C;
    if ((s32)FIELD(&D_0031F86D, u8, 0) < (s32)var_v1) {
        var_v1 = FIELD(&D_0031F86D, u8, 0) + 1;
    }
    FIELD(&D_0031F86D, u8, 0) = var_v1;
    temp_a4 = *arg1;
    switch (temp_a4) {
    case 0:
        if (D_0023BC54 == NULL) {
            *arg7 = -0x51;
            return 4;
        }
        FIELD(&D_0031F86D, u8, 1) = 0xA;
        D_0031F86C = 0;
        FIELD(&D_0031F86D, u8, 0) = 0;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 3;
        *arg6 = 2;
        if (FIELD(D_0023BC54, s32, 0) == 1) {
            switch (D_0023BC38) {
            case 2:
                goto block_25;
            case 0:
            case 1:
                *arg0 = 1;
                break;
            }
        } else {
block_25:
            *arg1 = 0xA;
        }
        return 0;
    case 0xA:
        func_001C5D90(FIELD(D_0023BC54, s32, 0), FIELD(D_0023BC54, s32, 4), 0, 2, (char **)(frame + 0x90));
        *arg1 = 1;
        FIELD(D_0023BC68, s32 *, 0) = &D_00320980;
        D_00320980 = (s32) &D_00320970;
        D_00320984 = (s32) &D_0023BC60;
        D_00320988 = (s32)D_003209A0;
        D_00320994 = (s32)D_0031FB80;
        D_00320998 = (s32)D_0031F970;
        D_0032099C = (s32)D_0031F870;
        D_00320970 = 4;
        D_00320972 = 0;
        D_00320974 = 0;
        D_00320976 = 1;
        D_0023BC6F = D_0023BC28;
        D_00320978 = 1;
        D_0023BC6C = 0;
        D_0023BC6E = D_0023BC38 == 2;
        D_0023BC60 = (u16)D_0023BC34;
        D_0032098C = (s32)FIELD(frame, s8 *, 0x90);
        D_00320990 = FIELD(frame, s32, 0x94);
        if (D_0031FB70 == 0) {
            D_0023BC62 = 0;
            var_v0 = D_00234E08;
        } else {
            D_0023BC62 = 1;
            var_v0 = (u8 *) &D_0031FB70;
        }
        D_0023BC64 = (s32)var_v0;
        memset(D_003209A0, 0, 0x10);
        FIELD(D_003209A0, s16, 0) = (s16)D_0023BC24;
        return 0;
    case 1:
        temp_v1 = *arg3;
        *arg3 = temp_v1 - 1;
        if (temp_v1 > 0) {
        default:
            return 0;
        }
        *arg3 = 0;
        D_0031F86C = 2;
        if (func_001C5580(FIELD(D_0023BC54, s32, 0), FIELD(D_0023BC54, s32, 4)) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        return 0;
    case 2:
        D_0031F86C = 4;
        if (func_001C5CB0() < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        FIELD(frame, s32, 0x9C) = 0xA;
        func_001C5CE0((frame + 0x9C));
        *arg1 += 1;
        *arg3 = 0;
        return 0;
    case 3:
        D_0031F86C = 6;
        temp_v1_2 = FIELD(D_0023BC54, s32, 0);
        if ((temp_v1_2 == 2) || (temp_v1_2 == 3)) {
            FIELD(D_0023BC54, s32, 0x10) = func_001C5EC0();
            if (FIELD(D_0023BC54, s32, 0x10) < 0) {
                *arg7 = -0x51;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                *arg6 = 0;
                return 0;
            }
            if (func_001C5F00(D_0023BC68) < 0) {
                *arg7 = -0x52;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                *arg6 = 0;
                return 0;
            }
            memset(D_0031E7F0, 0, 0x14);
            *arg1 += 2;
            *arg3 = 0x3B;
            return 0;
        }
        if (func_001C5F00(D_0023BC68) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        memset(D_0031E7F0, 0, 0x14);
        *arg1 += 2;
        *arg3 = 0x3B;
        return 0;
    case 4:
        if (*arg4 >= 0x1F) {
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 = temp_a4 + 1;
        *arg3 = 0x1D;
        return 0;
    case 5:
        if (*arg4 >= 0x1F) {
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (((s16) *arg3 % 30) == 0) {
            var_v1_2 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_2) {
                var_v1_2 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_2;
        }
        temp_v1_3 = *arg3;
        *arg3 = temp_v1_3 - 1;
        if (temp_v1_3 > 0) {
            return 0;
        }
        *arg3 = 0;
        if (func_001C6220(D_0031E7F0) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        switch (D_0031E7FC) {
        case 1:
            FIELD(&D_0031F86D, u8, 1) = 0xC;
            if ((s32)D_0031F86C < 0xB) {
                D_0031F86C = 0xB;
block_99:;
            }
            *arg3 = 0x1D;
            return 0;
        case 2:
            FIELD(&D_0031F86D, u8, 1) = 0x3C;
            if ((s32)D_0031F86C < 0xC) {
                D_0031F86C = 0xC;
            }
            goto block_99;
        case 3:
            FIELD(&D_0031F86D, u8, 1) = 0x46;
            if ((s32)D_0031F86C < 0x3C) {
                D_0031F86C = 0x3C;
            }
            goto block_99;
        case 4:
            FIELD(&D_0031F86D, u8, 1) = 0x50;
            if ((s32)D_0031F86C < 0x46) {
                D_0031F86C = 0x46;
            }
            *arg1 += 1;
            goto block_99;
        case 0:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            switch (D_0031E800) {
            case 2:
                if (func_001CD4F0() == 0) {
                    *arg1 = 0x63;
                } else {
                    *arg7 = -3;
                    *arg0 = 2;
                    *arg1 = 0;
                    *arg2 = 0;
                    *arg3 = 0;
                    *arg4 = 0;
                    *arg5 = 0;
block_95:
                    *arg6 = 0;
                }
                break;
            case 0xC:
                temp_v0 = *arg6 - 1;
                *arg6 = temp_v0;
                if (((s16)(temp_v0)) == 0) {
                    *arg7 = -2;
                    *arg0 = 2;
                    *arg1 = 0;
                    *arg2 = 0;
                    *arg3 = 0;
                    *arg4 = 0;
                    *arg5 = 0;
                    goto block_95;
                }
                *arg1 = 0x63;
                break;
            case 1:
                temp_v0_2 = *arg5 - 1;
                *arg5 = temp_v0_2;
                if (((s16)(temp_v0_2)) == 0) {
                    *arg7 = -0x52;
                    *arg0 = 2;
                    *arg1 = 0;
                    *arg2 = 0;
                    *arg3 = 0;
                    *arg4 = 0;
                    *arg5 = 0;
                    goto block_95;
                }
                *arg1 = 0x63;
                break;
            case 5:
                if (func_001CD550() == 0) {
                    *arg1 = 0x63;
                } else {
                    *arg7 = -0x52;
                    *arg0 = 2;
                    *arg1 = 0;
                    *arg2 = 0;
                    *arg3 = 0;
                    *arg4 = 0;
                    *arg5 = 0;
                    goto block_95;
                }
                break;
            case 3:
                *arg7 = -5;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                goto block_95;
            case 6:
                *arg7 = -0x55;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                goto block_95;
            case 0xD:
                *arg7 = -2;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                goto block_95;
            default:
                *arg7 = -0x52;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                goto block_95;
            }
            return 0;
        default:
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            goto block_99;
        }
        break;
    case 6:
        FIELD(&D_0031F86D, u8, 1) = 0x64;
        D_0031F86C = 0x64;
        *arg1 += 1;
        func_001CD540();
        func_001CD2E0();
        func_001C61D0();
        D_0023BC20 = FIELD(D_0031E7F0, s32, 0);
        return 0;
    case 7:
        if (FIELD(&D_0031F86D, u8, 0) == 0x64) {
            *arg0 = 0;
            *arg1 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 2;
        }
        return 0;
    case 0x63:
        *arg1 = temp_a4 + 1;
        *arg2 = 0;
        *arg3 = 0;
        return 0;
    case 0x64:
        if (func_001CEE40(arg2, arg3) != 0) {
            D_0031F86C = 0;
            FIELD(&D_0031F86D, u8, 1) = 0xA;
            *arg1 = 1;
            *arg2 = 0;
            *arg3 = 0x5A;
            *arg4 = 0;
            return 5;
        }
        return 0;
    }
}


s32 func_001CEE40(s8 *arg0, s16 *arg1) {
    s16 temp_v0_2;
    s16 temp_v1_2;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s32 temp_v0;
    s8 var_v0;

    s8 var_v0_2;

    func_001CCE70(1, 0x1A, 1, (s64)D_00234E40);
    switch ((*arg0)) {
    case 0:
        if (func_001C53E0() == 0) {
            *arg0 = 0x14;
            goto block_18;
        }
        if (func_001C53E0() == 3) {
            *arg0 += 1;
            *arg1 = 0;
            return 0;
        }
        *arg0 = 2;
block_18:
        *arg1 = 0;
    default:
        return 0;
    case 1:
        func_001C59A0(D_0031E814);
        memset(D_0031E810, 0, 0x2C);
        D_0031E814[0] = -1;
        *arg0 += 1;
        *arg1 = 0;
        return 0;
    case 2:
        temp_v1_2 = *arg1;
        *arg1 = temp_v1_2 - 1;
        if (temp_v1_2 <= 0) {
            *arg1 = 0;
            if (func_001C53E0() == 2) {
                var_v0 = 6;
            } else {
                var_v0 = *arg0 + 1;
            }
            *arg0 = var_v0;
        }
        return 0;
    case 3:
        func_001C5B30();
        if (*D_0023BC54 == 1) {
            switch (D_0023BC38) {
            case 0:
                func_001C66D0(0, D_0023BC18);
                func_001C65A0();
                var_v0_2 = 6;
                goto block_35;
            case 1:
                func_001C66D0(0, D_0023BC18);
                func_001C65A0();
                var_v0_2 = *arg0 + 1;
                goto block_35;
            case 2:
                func_001C6200();
                var_v0_2 = 6;
                goto block_35;
            }
        } else {
            func_001C6200();
            var_v0_2 = 6;
block_35:
            *arg0 = var_v0_2;
        }
        return 0;
    case 4:
        D_0023BC0C = 0;
        FIELD(D_0023BC08, s32, 0) = D_0023BC20;
        if (func_001C6860((s32 *) D_0023BC08, 5) != 0) {
            func_001C6740();
            *arg0 += 2;
        } else {
            *arg0 += 1;
            *arg1 = 0x12C;
        }
        return 0;
    case 5:
        temp_v0 = func_001C67A0();
        if ((temp_v0 != -1) && (temp_v0 != -2) && (temp_v0 != 0)) {
            temp_v0_2 = *arg1;
            *arg1 = temp_v0_2 - 1;
            if (temp_v0_2 <= 0) {
                *arg1 = 0;
                goto block_46;
            }
        } else {
block_46:
            func_001C6740();
            *arg0 += 1;
            *arg1 = 0;
        }
        return 0;
    case 6:
        switch ((*D_0023BC54)) {
        case 2:
        case 3:
            func_001C6430();
            *arg1 = 0x12C;
            *arg0 = *arg0 + 1;
            break;
        case 1:
            switch (D_0023BC38) {
            case 2:
                func_001C6430();
                *arg1 = 0x12C;
                *arg0 = *arg0 + 1;
                break;
            case 0:
            case 1:
                func_001C6620();
                *arg1 = 0x1E;
                *arg0 = *arg0 + 2;
                break;
            }
            break;
        }
        return 0;
    case 7:
        *arg1 -= 1;
        temp_v1_4 = *arg1;
        if (temp_v1_4 < 0) {
            *arg0 += 1;
            goto block_70;
        }
        if ((temp_v1_4 % 30) == 0) {
            if ((D_0031E7FC == 0) || (func_001C6220(D_0031E7F0) < 0)) {
                *arg0 += 1;
block_70:
                *arg1 = 0;
            }
        }
        return 0;
    case 8:
        temp_v1_5 = *arg1;
        *arg1 = temp_v1_5 - 1;
        if (temp_v1_5 > 0) {
            return 0;
        }
        *arg1 = 0;
        switch ((*D_0023BC54)) {
        case 2:
        case 3:
            func_001C6460();
            break;
        case 1:
            switch (D_0023BC38) {
            case 2:
                func_001C6460();
                break;
            case 0:
            case 1:
                func_001C6650();
                break;
            }
            break;
        }
        *arg0 += 1;
        *arg1 = 0x14;
        return 0;
    case 9:
        temp_v1_7 = *arg1;
        *arg1 = temp_v1_7 - 1;
        if (temp_v1_7 > 0) {
            return 0;
        }
        *arg1 = 0;
        func_001C5A90();
        *arg0 += 1;
        *arg1 = 0x14;
        return 0;
    case 0xA:
        temp_v1_8 = *arg1;
        *arg1 = temp_v1_8 - 1;
        if (temp_v1_8 > 0) {
            return 0;
        }
        *arg1 = 0;
        *arg0 = 0x14;
        *arg1 = 0;
        return 0;
    case 0x14:
        temp_v1_9 = *arg1;
        *arg1 = temp_v1_9 - 1;
        if (temp_v1_9 > 0) {
            return 0;
        }
        *arg1 = 0;
        *arg0 = 0;
        *arg1 = 0;
        return 1;
    }
}


#endif

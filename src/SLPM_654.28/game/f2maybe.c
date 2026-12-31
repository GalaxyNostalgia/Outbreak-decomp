#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "effect.h"
#include "enemykind.h"
#include "f2names.h"
#include "item.h"
#include "jobs.h"
#include "leech.h"
#include "mapmenu.h"
#include "motion.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

DrawObjFull *func_00634C00(s32 id);
ItemObj *func_005813A0(u8 i);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern MapSprite D_006FEE10[];
extern MapSprite D_006FEFF0[];
extern MapSprite D_006FF1F0[];
extern MapSprite D_006FF350[];
extern MapTile D_006FE570[];
extern MapTile D_006FE758;
extern MapTile D_006FE780;
extern char D_0070DDB0[];
extern f32 D_00239CA0;
extern f32 D_00239CF0;
extern f32 D_00239D30;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern f32 D_00477EE8[3];
extern f32 D_006F4DC4[];
extern f32 F2_D_0024928C;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_0073C938;
extern f32 F2_D_0073C93C;
extern f32 F2_D_0073C940;
extern f32 F2_D_00766760;
extern f32 F2_D_0076676C;
extern f32 F2_D_0076677C;
extern f32 F2_D_00766780;
extern f32 F2_D_0076678C;
extern f32 F2_D_00766790;
extern f32 F2_D_0076AEC0;
extern f32 F2_D_0076AEDC;
extern f32 F2_D_0076AEE0;
extern f32 F2_D_0076AEEC;
extern f32 F2_D_0076AEF0;
extern s16 D_0023BB98;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006DC4E0[];
extern s16 D_006FF4B0[7][2];
extern s16 D_006FF4F0[16][2];
extern s16 D_006FF4F2;
extern s16 D_006FF512;
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];
extern s16 F2_D_00249FC8[];
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0071E028[];
extern s16 F2_D_0073C530;
extern s16 F2_D_0073C57E;
extern s16 F2_D_0073C58A;
extern s16 F2_D_0073C59C;
extern s16 F2_D_0073C5A2;
extern s32 *D_0023BFC8;
extern s32 D_0023BED8;
extern s32 D_0023BFB4;
extern s32 D_00281DBC[];
extern s32 D_0030664C[];
extern s32 D_00389658;
extern s32 D_003967E8[];
extern s32 D_0048AD94;
extern s32 D_007195A4;
extern s32 D_007209B8;
extern s32 D_007209D0;
extern s32 D_00720B18;
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_0024B240;
extern s32 F2_D_0031388C;
extern s32 F2_D_007293F8[];
extern s32 F2_D_007350C4;
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
extern s8 F2_D_0024B1DC;
extern u16 *D_006F4B70[];
extern u16 D_003967D6[][0x1E];
extern u32 D_0023BE14;
extern u32 D_00710C00[96][3];
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFCC;
extern u8 D_0023B230[];
extern u8 D_0023BFE0;
extern u8 D_00306646[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x40];
extern u8 D_003967F8[][0x3C];
extern u8 D_00476968[];
extern u8 D_006D5C40[];
extern u8 D_006D5C44[];
extern u8 D_006D5C48[];
extern u8 D_006D5C4C[];
extern u8 D_006D5C50[];
extern u8 D_006D5C54[];
extern u8 D_006DE700[];
extern u8 D_006E5945[];
extern u8 D_006FF510[];
extern u8 D_006FF540[][3];
extern u8 D_006FFE60[];
extern u8 D_0070DEF0[];
extern u8 D_0070DF08[];
extern u8 D_0070DF10[];
extern u8 D_0070DF18[];
extern u8 D_0070DF20[];
extern u8 D_0070DF28[];
extern u8 D_0070DF30[];
extern u8 D_0070DF38[];
extern u8 D_0070DF40[];
extern u8 D_007194C0[];
extern u8 D_0071A075[];
extern u8 D_007209B0[];
extern u8 D_00720AA0[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;
extern u8 D_00724030[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_0071E030[];
extern u8 F2_D_0071E038[];
extern u8 F2_D_0071E040[];
extern u8 F2_D_0071E048[];
extern u8 F2_D_0071E050[];
extern u8 F2_D_0071E058[];
extern u8 F2_D_007327A0[];
extern u8 F2_D_0073285E[];
extern u8 F2_D_00750880[];
extern u8 F2_D_00753730[];
extern u8 F2_D_00753760[];
extern u8 F2_D_00753770[];
extern u8 F2_D_00755000[];
extern u8 F2_D_00755030[];
extern u8 F2_D_00766758[];
extern u8 F2_D_00766768[];
extern u8 F2_D_00766778[];
extern u8 F2_D_00766788[];
extern u8 F2_D_0076A6A0[];
extern u8 F2_D_0076A6E0[];
extern u8 F2_D_0076AEB8[];
extern u8 F2_D_0076AEC8[];
extern u8 F2_D_0076AED8[];
extern u8 F2_D_0076AEE8[];
extern void (*F2_D_00720248[])(s32 a0, s32 a1);
extern void *D_0023BFB8;
extern void *D_003967EC[][15];
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 F2_func_0070F800(u8 *arg0);
f32 F2_func_0070FAC0(u8 *arg0, s32 arg1);
f32 func_00192740(s32 motion);
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which);
f32 func_006A89C0(s32 n);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_001C2E20(void);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_0069E4E0(Npc *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069F590(Npc *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 F2_func_006B3710(u8 *arg0, s32 arg1);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B80C0(void);
s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0);
s32 func_00193920(void *l);
s32 func_001940B0(void *t);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(void *s);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
void func_001AECB0(void *);
s32 func_001AF0A0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item);
s32 func_00635970(DrawObjFull *o);
s32 func_006371D0(DrawObjFull *o, u8 level);
s32 func_00650150(DrawObjFull *o, u8 *m);
s32 func_0067DEE0(void *s);
s32 func_006A6F60(void *v, s32 i, f32 *pos);
s32 func_006A7080(void *v, s32 x, s32 y, f32 *pos);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006B5B30(MapSprite *s);
s32 func_006C3270(Thing *t, f32 *to, u16 heading, u16 frames);
s32 printf(const char *f, ...);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_00584870(u8 i);
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n);
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot);
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop);
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
u16 *func_001B4600(u8 *s, u16 *dst);
u16 func_00631F50(DrawObjFull *o);
u32 strlen(const char *s);
u8 *func_001B4290(s32 mode, u8 *font);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_005A3FB0(DrawObjFull *o, s8 set);
void *func_00685190(s32 who, s32 i, s32 alt);
void *memset(void *p, s32 c, u32 n);
void F2_func_001A09A0(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_0058FD10(s32 arg0);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
void F2_func_00650B80(DrawObjFull *arg0);
void F2_func_00658A80(u8 *arg0);
void F2_func_00658C20(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069EDF0(u8 *arg0, s32 arg1);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_0069FA90(s32 arg0, u8 *arg1);
void F2_func_0069FE70(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
s32 F2_func_006B53D0(void);
void F2_func_006BB200(s32 arg0);
void F2_func_006CA1C0(void);
void F2_func_006F8410(Npc *arg0);
void F2_func_006F8750(Npc *arg0);
void F2_func_006F89F0(Npc *arg0);
void F2_func_006F8AF0(Npc *arg0);
void F2_func_006F8C00(Npc *arg0);
void F2_func_006F8C80(Npc *arg0);
void F2_func_006F8D40(u8 *arg0);
void F2_func_006F8DE0(u8 *arg0);
void F2_func_006F8DF0(DrawObjFull *arg0);
void F2_func_006F91F0(Npc *arg0);
void F2_func_006F92F0(u8 *arg0);
void F2_func_006F93C0(DrawObjFull *arg0);
void F2_func_00702C10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_0070D2D0(u8 *arg0);
void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190E00(f32 *out, const f32 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_00191510(f32 *v, f32 angle);
void func_00191610(f32 *v, f32 angle);
void func_001AE430(s32 a, s32 b);
void func_001AE9B0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC40(s32 arg0);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_001B38B0(u8 *t);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B9140(s32 frames);
void func_001BFFB0(char *src, char *dst);
void func_001C0940(s32 mode, s32 kind);
void func_0034E1C0(void);
void func_00540040(void);
void func_00540970(u32 n);
void func_00556A00(DrawObjFull *o);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC6E0(DrawObjFull *o);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_005C15E0(DrawObjFull *p);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005D4F00(Thing *t);
void func_005D8060(Thing *t);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D98E0(Thing *t, s8 how);
void func_005DA220(Thing *t);
void func_005DA290(Thing *t);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622590(Obj250L *p);
void func_00626880(Thing *arg0);
void func_006289C0(u8 *arg0);
void func_006290E0(u8 *arg0, u8 arg1, u8 arg2);
void func_0062BAA0(Thing *arg0, s32 arg1);
void func_0062CDA0(DrawObjFull *o);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_0062F790(DrawObjFull *o, s16 *ang);
void func_0062F930(DrawObjFull *o);
void func_0062F9B0(DrawObjFull *o, u8 mode);
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
void func_00634260(DrawObjFull *o, u8 a);
void func_00635920(DrawObjFull *o);
void func_00636C70(DrawObjFull *o, u8 how);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064D140(s32 to, u8 *m, s32 own);
void func_0064F5C0(s32 to, u8 *m);
void func_00652B50(Npc *o, u8 kind);
void func_0067E290(u8 slot);
void func_00686CF0(void);
void func_00686DF0(s32 a);
void func_00686F80(DrawObjFull *p, void *e);
void func_00687BD0(s32 kind, s32 id);
void func_0068A0B0(Npc *n);
void func_0068A6E0(Npc *n);
void func_0068A780(Npc *n);
void func_006A6D60(void *v);
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A8C90(void);
void func_006AB120(void);
void func_006AB4E0(s32 which);
void func_006ABBF0(void *w, char *s);
void func_006ABCB0(void *w, char *s);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC8A0(void);
void func_006AD4C0(s32 who);
void func_006AE930(void);
void func_006B5A20(void);
void func_006B72D0(void);
void func_006B89A0(void);
void func_006B95C0(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);
void func_006BA610(void);

void func_00540040(void) {
}


void F2_func_0058CCC0(Thing *arg0) {
    u8 temp_a2;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if ((temp_s0 != NULL) && (arg0->unk54A |= 0xD, arg0->unkC94 |= 0x2000, temp_a2 = arg0->act[2], ((temp_a2 < 7) != 0))) {
        switch (temp_a2) {
        case 0:
            if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                F2_func_0058D2D0(arg0);
                return;
            }
            arg0->act[2] = temp_a2 + 1;
            F2_func_0058D9D0(arg0, 0xB, 0.0f);
            func_0055C4E0(arg0);
            arg0->unkE = 4;
            arg0->unkC = (s16)(0x3E / (s32)D_0023BF7C);
            arg0->unkBA3 = 0;
            return;
        case 1:
            arg0->unk54A |= 1;
            if (((s8)(func_00579C60(arg0))) == 0) {
                arg0->act[2] = 3;
                FIELD(temp_s0, s8, 0xB36) = 0x63;
                F2_func_0058D9D0(arg0, 0xD, 0.0f);
                return;
            }
            if (arg0->unkB1E != 4) {
                if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
                    arg0->act[2] = 3;
                    F2_func_0058D9D0(arg0, 0xD, 0.0f);
                    return;
                }
                if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
                    arg0->unkE--;
                    if (((s16)(arg0->unkE)) <= 0) {
                        arg0->act[2] = 2;
                        FIELD(temp_s0, s8, 0xB36) = 0x63;
                        return;
                    }
                }
            } else {
                arg0->act[2] = 3;
                F2_func_0058D9D0(arg0, 0xD, 0.0f);
                return;
            }
            break;
        case 2:
            if (FIELD(temp_s0, s16, 0x540) < 2) {
                arg0->act[2] = 5;
                arg0->unkC82 = 1;
                F2_func_0058D9D0(arg0, 0xC, 0.0f);
                return;
            }
            arg0->act[2] = 3;
            F2_func_0058D9D0(arg0, 0xD, 0.0f);
            return;
        case 3:
            if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
                if (arg0->hp > 0) {
                    F2_func_0058D5F0((u8 *) arg0, 1, 2);
                    return;
                }
                F2_func_0058D5F0((u8 *) arg0, 3, 1);
            }
            break;
        }
    }
}



void func_00626880(Thing *arg0) {
    u8 frame[0x40];
    s16 temp_v1;
    u8 temp_a0;
    u8 temp_a1;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 == NULL) {
        return;
    }
    arg0->unk54A |= 0xC;
    if (arg0->act[2] >= 0xA) {
        goto block_3;
    }
    arg0->unkC94 |= 0x2000;
block_3:
    temp_a1 = arg0->act[2];
    if (temp_a1 >= 0xC) {
        return;
    }
    switch (temp_a1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 0xA: goto swNone_10;
    case 0xB: goto swNone_11;
    }
swNone_0:;
    arg0->unkBA5 = 1;
    arg0->act[2] += 1;
    arg0->unkBA3 = 0;
    if (arg0->unkB1F != 0) {
        goto block_7;
    }
    func_0062BAA0(arg0, 0x16);
    arg0->unkC82 = 1;
    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(D_006DE700, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(D_006DE700, f32, 8);
    func_00191590((f32 *)(frame + 0x30), (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((u8 *)temp_s0 + 0x38), (const f32 *)((Vec3 *) (frame + 0x30)));
    return;
block_7:
    func_0062BAA0(arg0, 0x17);
    arg0->unkC82 = 1;
    FIELD((frame + 0x30), s64, 0) = (s64)FIELD(D_006DE700, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32)FIELD(D_006DE700, f32, 8);
    func_00191590((f32 *)(frame + 0x30), (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((u8 *)temp_s0 + 0x38), (const f32 *)((Vec3 *) (frame + 0x30)));
    return;
swNone_1:;
    arg0->unkBA5 = 1;
    if (((s8)(func_0055C030(arg0, 1.0f))) <= 0) {
        return;
    }
    arg0->act[2] += 1;
    arg0->pos[0] = FIELD(temp_s0, f32, 0x38);
    arg0->pos[1] = FIELD(temp_s0, f32, 0x3C);
    arg0->pos[2] = FIELD(temp_s0, f32, 0x40);
    func_0062BAA0(arg0, 0x18);
    func_0055C4E0(arg0);
    arg0->unkE = 1;
    FIELD(temp_s0, s8, 0xB36) = 0x62;
    return;
swNone_2:;
    if (((s8)(func_00579C60(arg0))) != 0) {
        if (FIELD(temp_s0, s16, 0x540) != 1) {
            temp_a0 = arg0->unkB1E;
            if (temp_a0 != 5) {
                goto block_17;
            }
            arg0->act[2] = 4;
            arg0->unkC = (s16)(0x64 / (s32)D_0023BF7C);
            return;
        }
        arg0->act[2] = 5;
        arg0->unkC40 = 0.0f;
        func_0062BAA0(arg0, 0x1A);
        return;
    }
    arg0->act[2] += 1;
    FIELD(temp_s0, s8, 0xB36) = 0x63;
    arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
    return;
    if (FIELD(temp_s0, s16, 0x540) != 1) {
        temp_a0 = arg0->unkB1E;
        if (temp_a0 != 5) {
            goto block_17;
        }
        arg0->act[2] = 4;
        arg0->unkC = (s16)(0x64 / (s32)D_0023BF7C);
        return;
    }
    arg0->act[2] = 5;
    arg0->unkC40 = 0.0f;
    func_0062BAA0(arg0, 0x1A);
    return;
    temp_a0 = arg0->unkB1E;
    if (temp_a0 != 5) {
        goto block_17;
    }
    arg0->act[2] = 4;
    arg0->unkC = (s16)(0x64 / (s32)D_0023BF7C);
    return;
block_17:
    if (temp_a0 == 4) {
        arg0->act[2] = 3;
        arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        return;
    }
    if (FIELD(temp_s0, u8, 0x54B) == 0xB0) {
        if (((s8)(func_0055C030(arg0, 1.0f))) != 2) {
            return;
        }
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) > 0) {
            return;
        }
        arg0->act[2] += 1;
        FIELD(temp_s0, s8, 0xB36) = 0x63;
        arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        return;
    }
    arg0->act[2] = 3;
    arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
    return;
    if (((s8)(func_0055C030(arg0, 1.0f))) != 2) {
        return;
    }
    temp_v1 = arg0->unkE - 1;
    arg0->unkE = temp_v1;
    if (((s16)(temp_v1)) > 0) {
        return;
    }
    arg0->act[2] += 1;
    FIELD(temp_s0, s8, 0xB36) = 0x63;
    arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
    return;
swNone_3:;
    arg0->unkC--;
    if (((s16)(arg0->unkC)) >= 0) {
        func_0055C030(arg0, 1.0f);
        return;
    }
    arg0->act[2] = 5;
    arg0->unkC40 = 156.0f;
    func_0062BAA0(arg0, 0x1A);
    func_0055C030(arg0, 1.0f);
    return;
swNone_4:;
    arg0->unkC--;
    if (((s16)(arg0->unkC)) >= 0) {
        func_0055C030(arg0, 1.0f);
        return;
    }
    arg0->act[2] = 5;
    func_0062BAA0(arg0, 0x1B);
    func_0055C030(arg0, 1.0f);
    return;
swNone_5:;
    if (((s8)(func_0055C030(arg0, 1.0f))) <= 0) {
        return;
    }
    arg0->act[2] = 0xA;
    return;
swNone_10:;
    arg0->act[2] = temp_a1 + 1;
    func_0062BAA0(arg0, 0x15);
    return;
swNone_11:;
    if (((s8)(func_0055C030(arg0, 1.0f))) <= 0) {
        return;
    }
    if (arg0->hp <= 0) {
        func_006290E0((u8 *) arg0, 4, 0);
        return;
    }
    func_006289C0((u8 *) arg0);
    return;
    func_006290E0((u8 *) arg0, 4, 0);
    return;
}


void F2_func_00650B80(DrawObjFull *arg0) {
    s32 temp_a0_2;
    s32 temp_s0;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_s1;

    u8 var_v1;

    temp_s1 = FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0);
    if (func_00635970(arg0) == 0) {
        if (arg0->unkBA0 & 0x80000000) {
            return;
        }
        var_v1 = 1;
        if (!(func_00191A70((f32)arg0->unkBC8) <= (f32)0x1555)) {
            var_v1 = 2;
            if (arg0->unkBC8 <= 0) {
                goto block_7;
            }
            arg0->unkBCD = 0;
            goto block_8;
        }
        goto block_7;
    }
    arg0->unk54F = 0;
    arg0->unk548 &= ~1;
    arg0->act[0] = 1;
    arg0->act[1] = 0;
    arg0->act[2] = 1;
    arg0->act[3] = 0;
    func_00635920(arg0);
    func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
    func_0055C4E0((Thing *) arg0);
    return;
    if (arg0->unkBA0 & 0x80000000) {
        return;
    }
    var_v1 = 1;
    if (!(func_00191A70((f32)arg0->unkBC8) <= (f32)0x1555)) {
        var_v1 = 2;
        if (arg0->unkBC8 <= 0) {
            goto block_7;
        }
        arg0->unkBCD = 0;
        goto block_8;
    }
    goto block_7;
    var_v1 = 2;
    if (arg0->unkBC8 <= 0) {
        goto block_7;
    }
    arg0->unkBCD = 0;
    goto block_8;
block_7:
    arg0->unkBCD = var_v1;
block_8:
    temp_s0 = F2_D_007293F8[arg0->unkBCD];
    if (arg0->act[2] < 2) {
        goto block_19;
    }
    if (arg0->act[2] >= 0x14) {
        goto block_19;
    }
    temp_a1 = arg0->unkF4[0x22];
    if (temp_a1 == 0) {
        goto block_19;
    }
    arg0->unkF4[0x22] = 0;
    if (arg0->unkF4[0x23] != 0xFF) {
        goto block_19;
    }
    if (arg0->unkF4[0x24] != 0xFF) {
        goto block_19;
    }
    if (arg0->unkF4[0x25] != 0xFF) {
        goto block_19;
    }
    if (arg0->unkF4[0x26] != 0xFF) {
        goto block_19;
    }
    temp_a0_2 = temp_a1 & 0xFF;
    if (temp_a0_2 == 2) {
        goto block_19;
    }
    if (temp_a0_2 == 1) {
        goto block_18;
    }
    goto block_19;
block_18:
    arg0->act[2] = 0x14;
    arg0->unkF4[0x21] |= 1;
    func_00634260(arg0, 5);
block_19:
    temp_a1_2 = arg0->act[2];
    if (temp_a1_2 >= 0x16) {
        return;
    }
    switch (temp_a1_2) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 0xC: goto swNone_12;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 0xD: goto swNone_13;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    case 8: goto swNone_8;
    case 0xE: goto swNone_14;
    case 9: goto swNone_9;
    case 0xA: goto swNone_10;
    case 0xB: goto swNone_11;
    case 0x14: goto swNone_20;
    case 0x15: goto swNone_21;
    }
swNone_0:;
    arg0->act[2] = 1;
    arg0->unk54F = 0x80;
    arg0->unkD10[0] = 1;
    func_00635920(arg0);
    arg0->unkBA8 = 1.0f;
    arg0->unkD32 = 1;
swNone_1:;
    arg0->act[2] += 1;
    if (arg0->unkBCD == 2) {
        goto block_28;
    }
    if (arg0->unkBCD == 0) {
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E048);
        arg0->act[3] = 0;
        arg0->unkC = 0;
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    if (arg0->unkBCD == 1) {
        func_005A4880(arg0, 0.0f, 10.0f, F2_D_0071E028);
        arg0->act[3] = 0;
        arg0->unkC = 0;
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    arg0->act[3] = 0;
    arg0->unkC = 0;
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, F2_D_0071E028);
    arg0->act[3] = 0;
    arg0->unkC = 0;
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E048);
    arg0->act[3] = 0;
    arg0->unkC = 0;
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
block_28:
    func_005A4490(arg0, (s32)FIELD((F2_D_0073285E + ((temp_s1 & 0xFFFF) << 5)), s16, 0), 0.0f, 10.0f);
    arg0->act[3] = 0;
    arg0->unkC = 0;
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
swNone_2:;
swNone_12:;
    if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) != 1) {
        return;
    }
    func_00556A00(arg0);
    return;
swNone_3:;
    func_0055C030((Thing *) arg0, arg0->unkBA8);
    if (arg0->unk1E4 < FIELD(temp_s0, f32, 4)) {
        return;
    }
    arg0->act[2] = 4;
    func_0064C620(arg0, 1);
    return;
swNone_4:;
    arg0->act[2] = temp_a1_2 + 1;
    arg0->unkF4[0x21] |= 1;
    if (arg0->unkBCD == 2) {
        goto block_41;
    }
    if (arg0->unkBCD == 0) {
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E050);
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    if (arg0->unkBCD == 1) {
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E030);
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E030);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E050);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
block_41:
    func_005A4880(arg0, 0.0f, 16.0f, (s16 *) F2_D_0071E058);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
swNone_5:;
swNone_13:;
    if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) != 1) {
        if (arg0->unkBCD != 2) {
            return;
        }
        arg0->unk548 |= 2;
        func_0055D070(*D_003967EC[arg0->unkC7C], F2_D_007327A0, FIELD(arg0, f32, 0x204));
        return;
    }
    func_00556A00(arg0);
    if (arg0->unkBCD != 2) {
        return;
    }
    arg0->unk548 |= 2;
    func_0055D070(*D_003967EC[arg0->unkC7C], F2_D_007327A0, FIELD(arg0, f32, 0x204));
    return;
swNone_6:;
    func_0055C030((Thing *) arg0, arg0->unkBA8);
    if (arg0->unk1E4 < FIELD(temp_s0, f32, 0xC)) {
        return;
    }
    arg0->act[2] = 7;
    func_0064C620(arg0, 1);
    return;
swNone_7:;
    arg0->act[2] = temp_a1_2 + 1;
    arg0->unkF4[0x21] |= 1;
    if (arg0->unkBCD == 2) {
        goto block_56;
    }
    if (arg0->unkBCD == 0) {
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E058);
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    if (arg0->unkBCD == 1) {
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E038);
        if (func_001AF540(arg0) != 1) {
            return;
        }
        D_00389695[0] = 1;
        D_00389658 += 1;
        return;
    }
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E038);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E058);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
block_56:
    func_005A4880(arg0, 0.0f, 10.0f, D_006DC4E0);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
swNone_8:;
swNone_14:;
    if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) != 1) {
        return;
    }
    func_00556A00(arg0);
    return;
swNone_9:;
    func_0055C030((Thing *) arg0, arg0->unkBA8);
    if (arg0->unk1E4 < FIELD(temp_s0, f32, 0x10)) {
        return;
    }
    arg0->act[2] = 0xA;
    func_0064C620(arg0, 1);
    return;
swNone_10:;
    arg0->act[2] = temp_a1_2 + 1;
    arg0->unkF4[0x21] |= 1;
    func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E040);
    if (func_001AF540(arg0) != 1) {
        return;
    }
    D_00389695[0] = 1;
    D_00389658 += 1;
    return;
swNone_11:;
    if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) != 1) {
        return;
    }
    func_00556A00(arg0);
    return;
swNone_20:;
    arg0->act[2] = temp_a1_2 + 1;
    func_005A4490(arg0, (s32)((s16)((arg0->unkBCD + 0x300B))), 0.0f, 6.0f);
    return;
swNone_21:;
    if (((s8)(func_0055C030((Thing *) arg0, 1.0f))) <= 0) {
        return;
    }
    func_00556A00(arg0);
    return;
}


void F2_func_00658C20(u8 *arg0) {
    u8 frame[0x30];
    s32 temp_a1;

    u8 temp_a2;

    FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_00720248, s64, 0);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_00720248, f32, 8);
    temp_a1 = FIELD(arg0, s32, 0x24);
    if (temp_a1 != 0) {
        FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
        FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        temp_a2 = FIELD(arg0, u8, 0xC42);
        if (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + ((temp_a2 * 0x14) + arg0)), s16, 0xC00) < 0xFA) {
            F2_func_00658A80(arg0);
            return;
        }
        ((s32 (*)())FIELD(((FIELD(arg0, u8, 5) * 4) + (s32)frame), s32, 0x20))(temp_a1, temp_a2);
        F2_func_00659200(arg0);
        FIELD(arg0, s8, 0xC54) = 1;
    }
}







void F2_func_0069FE70(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    u8 frame[0xD0];
    f32 var_f12;
    f32 var_f20;
    f32 var_f3;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s16 temp_a2_4;
    s16 temp_a2_5;
    s16 temp_a2_6;
    s16 temp_a2_7;
    s16 temp_a2_8;
    s64 temp_a1;
    s64 temp_s6;
    s64 var_a1;
    s8 temp_a0_3;
    s8 temp_a0_4;
    s8 temp_a0_5;
    u16 temp_a0;
    u8 temp_s0;
    u8 temp_s1;

    u8 temp_s5;

    var_f20 = fparg1;
    temp_s6 = (s16)((s32)arg0->unk170);
    if (arg1 != 0) {
        var_f20 = fparg0;
    }
    FIELD(F2_D_00766768, f32, 0) = (f32)arg0->pos[0];
    FIELD(F2_D_00766768, f32, 4) = (f32)arg0->pos[1];
    FIELD(F2_D_00766768, f32, 8) = (f32)arg0->pos[2];
    F2_D_0076676C += 100.0f;
    func_005E5AF0(arg0, (f32 *) F2_D_00766768, 1);
    temp_a0 = (u16)arg0->layers[0].frame;
    temp_s1 = arg0->unk174;
    if ((temp_a0 == F2_D_0073C59C) || (temp_a0 == F2_D_0073C5A2)) {
        FIELD(arg0, s16, 0xD44) = 0;
        FIELD(arg0, s16, 0xD46) = 0;
        FIELD(arg0, s16, 0xD48) = 0;
        FIELD(arg0, s8, 0xD69) = 0;
        return;
    }
    if (FIELD(arg0, s8, 0xD69) != -1) {
        var_f12 = F2_D_0073C940;
    } else if ((temp_s1 & 0xFF) == 1) {
        var_f12 = F2_D_0073C938;
    } else {
        var_f12 = F2_D_0073C93C;
    }
    FIELD(frame, f32, 0xA8) = 0.0f;
    FIELD(frame, s32, 0xAC) = 0;
    FIELD(frame, f32, 0xB0) = var_f12;
    func_006037B0(arg0, (f32 *)(frame + 0xA8), (f32 *) F2_D_00766758);
    FIELD(F2_D_00766788, f32, 0) = (f32)(arg0->pos[0] + FIELD(F2_D_00766758, f32, 0));
    F2_D_0076678C = 100.0f + arg0->pos[1];
    F2_D_00766790 = arg0->pos[2] + F2_D_00766760;
    func_005E5AF0(arg0, (f32 *) F2_D_00766788, 1);
    temp_s0 = arg0->unk174;
    if (temp_s0 != 1) {
        func_005E5AF0(arg0, (f32 *) F2_D_00766788, 0xFF);
    }
    F2_D_0076678C = arg0->unk170;
    FIELD(frame, f32, 0xA8) = 0.0f;
    FIELD(frame, s32, 0xAC) = 0;
    FIELD(frame, f32, 0xB0) = var_f20;
    func_006037B0(arg0, (f32 *)(frame + 0xA8), (f32 *) F2_D_00766758);
    FIELD(F2_D_00766778, f32, 0) = arg0->pos[0] + FIELD(F2_D_00766758, f32, 0);
    F2_D_0076677C = 100.0f + arg0->pos[1];
    F2_D_00766780 = arg0->pos[2] + F2_D_00766760;
    func_005E5AF0(arg0, (f32 *) F2_D_00766778, 1);
    temp_s5 = arg0->unk174;
    if (temp_s5 != 1) {
        func_005E5AF0(arg0, (f32 *) F2_D_00766778, 0xFF);
    }
    F2_D_0076677C = arg0->unk170;
    if ((temp_s0 != 1) && (temp_s5 != 1) && ((temp_s1 & 0xFF) != 1)) {
        FIELD(arg0, s8, 0xD69) = 0;
    } else {
        FIELD(arg0, s8, 0xD69) = (F2_D_0076678C < F2_D_0076677C) ? -1 : 1;
        if (arg1 != 0) {
            FIELD(arg0, s8, 0xD69) = (FIELD(arg0, s8, 0xD69) == -1) ? 1 : -1;
        }
    }
    var_f3 = F2_D_0076678C - F2_D_0076676C;
    if (var_f3 < 0.0f) {
        var_f3 *= -1.0f;
    }
    FIELD(frame, s16, 0xB8) = 0;
    if (FIELD(arg0, s8, 0xD69) == -1) {
        FIELD(F2_D_00766768, f32, 0) = (f32)arg0->pos[0];
        FIELD(F2_D_00766768, f32, 4) = (f32)arg0->pos[1];
        FIELD(F2_D_00766768, f32, 8) = (f32)arg0->pos[2];
        FIELD((frame + 0xC0), s64, 0) = FIELD(F2_D_00766788, s64, 0);
        FIELD((frame + 0xC0), f32, 8) = (f32)FIELD(F2_D_00766788, f32, 8);
        if ((temp_s0 == 1) || ((temp_s1 & 0xFF) == 1) || (var_a1 = (s64)arg2 << 0x30, !(var_f3 < 5.0f))) {
            func_00346CD0((s16 *)((Rot4 *) (frame + 0xB8)), (const f32 *)(frame + 0xC0), (f32 *) F2_D_00766768);
            goto block_36;
        }
    } else {
        FIELD(F2_D_00766768, f32, 0) = (f32)arg0->pos[0];
        FIELD(F2_D_00766768, f32, 4) = (f32)arg0->pos[1];
        FIELD(F2_D_00766768, f32, 8) = (f32)arg0->pos[2];
        FIELD((frame + 0xC0), s64, 0) = FIELD(F2_D_00766788, s64, 0);
        FIELD((frame + 0xC0), f32, 8) = (f32)FIELD(F2_D_00766788, f32, 8);
        if ((temp_s0 == 1) || ((temp_s1 & 0xFF) == 1) || !(var_f3 < 5.0f)) {
            func_00346CD0((s16 *)((Rot4 *) (frame + 0xB8)), (const f32 *)(frame + 0xC0), (f32 *) F2_D_00766768);
        }
block_36:
        var_a1 = (s64)arg2 << 0x30;
    }
    temp_a1 = var_a1 >> 0x30;
    FIELD(arg0, s16, 0xD4C) += ((s16)((temp_a1 / 15)));
    if (temp_a1 < FIELD(arg0, s16, 0xD4C)) {
        FIELD(arg0, s16, 0xD4C) = (s16)arg2;
    }
    if (FIELD(frame, s16, 0xB8) < 0) {
        FIELD(arg0, s16, 0xD44) -= FIELD(arg0, s16, 0xD4C);
        if (FIELD(arg0, s16, 0xD44) < FIELD(frame, s16, 0xB8)) {
            FIELD(arg0, s16, 0xD44) = FIELD(frame, s16, 0xB8);
        }
    } else if (FIELD(frame, s16, 0xB8) > 0) {
        FIELD(arg0, s16, 0xD44) += FIELD(arg0, s16, 0xD4C);
        if (FIELD(frame, s16, 0xB8) < FIELD(arg0, s16, 0xD44)) {
            FIELD(arg0, s16, 0xD44) = FIELD(frame, s16, 0xB8);
        }
    } else {
        FIELD(arg0, s16, 0xD44) = 0;
    }
    FIELD(arg0, s16, 0xD56) = 0;
    switch (((u16)arg0->layers[0].frame)) {
    default:
        FIELD(arg0, s16, 0xD46) = 0;
        FIELD(arg0, s16, 0xD48) = 0;
        break;
    case 0x131:
        temp_a0_3 = FIELD(arg0, s8, 0xD69);
        if (temp_a0_3 != -1) {
            if (temp_a0_3 != 1) {
                FIELD(arg0, s16, 0xD46) = 0;
                FIELD(arg0, s16, 0xD48) = 0;
                break;
            }
            if (!(arg0->layers[0].unk0 < 130.0f)) {
                temp_a2 = FIELD(arg0, s16, 0xD46);
                if (temp_a2 < 0x1000) {
                    FIELD(arg0, s16, 0xD46) = (s16)(temp_a2 + ((s16)((0x1000 / (s32)(0x1E / (s32)D_0023BF7C)))));
                }
                if (FIELD(arg0, s16, 0xD46) >= 0x1001) {
                    FIELD(arg0, s16, 0xD46) = 0x1000;
                }
                temp_a2_2 = FIELD(arg0, s16, 0xD48);
                if (temp_a2_2 < 0x2000) {
                    FIELD(arg0, s16, 0xD48) = (s16)(temp_a2_2 + ((s16)((0x2000 / (s32)(0x1E / (s32)D_0023BF7C)))));
                }
                if (FIELD(arg0, s16, 0xD48) >= 0x2001) {
                    FIELD(arg0, s16, 0xD48) = 0x2000;
                }
            }
        } else if (!(arg0->layers[0].unk0 < 130.0f)) {
            temp_a2_3 = FIELD(arg0, s16, 0xD46);
            if (temp_a2_3 >= 0xFC01) {
                FIELD(arg0, s16, 0xD46) = (s16)(temp_a2_3 - ((s16)((0xFC00 / (s32)(0x1E / (s32)D_0023BF7C)))));
            }
            if (FIELD(arg0, s16, 0xD46) < 0xFC00) {
                FIELD(arg0, s16, 0xD46) = -0x400;
            }
            temp_a2_4 = FIELD(arg0, s16, 0xD48);
            if (temp_a2_4 < 0x3000) {
                FIELD(arg0, s16, 0xD48) = (s16)(temp_a2_4 + ((s16)((0x3000 / (s32)(0x1E / (s32)D_0023BF7C)))));
            }
            if (FIELD(arg0, s16, 0xD48) >= 0x3001) {
                FIELD(arg0, s16, 0xD48) = 0x3000;
            }
        }
        break;
    case 0x12D:
        temp_a0_4 = FIELD(arg0, s8, 0xD69);
        if (temp_a0_4 != -1) {
            if (temp_a0_4 != 1) {
                FIELD(arg0, s16, 0xD46) = 0;
                FIELD(arg0, s16, 0xD48) = 0;
                break;
            }
            FIELD(arg0, s16, 0xD46) = 0x1000;
            FIELD(arg0, s16, 0xD48) = 0x2000;
        } else {
            FIELD(arg0, s16, 0xD46) = -0x400;
            FIELD(arg0, s16, 0xD48) = 0x3000;
        }
        break;
    case 0x12E:
        temp_a0_5 = FIELD(arg0, s8, 0xD69);
        if (temp_a0_5 != -1) {
            if (temp_a0_5 != 1) {
                FIELD(arg0, s16, 0xD46) = 0;
                FIELD(arg0, s16, 0xD48) = 0;
                break;
            }
            if (!(arg0->layers[0].unk0 < 46.0f)) {
                temp_a2_5 = FIELD(arg0, s16, 0xD46);
                if (temp_a2_5 > 0) {
                    FIELD(arg0, s16, 0xD46) = (s16)(temp_a2_5 - ((s16)((0x1000 / (s32)(0x50 / (s32)D_0023BF7C)))));
                }
                if (FIELD(arg0, s16, 0xD46) < 0) {
                    FIELD(arg0, s16, 0xD46) = 0;
                }
                temp_a2_6 = FIELD(arg0, s16, 0xD48);
                if (temp_a2_6 > 0) {
                    FIELD(arg0, s16, 0xD48) = (s16)(temp_a2_6 - ((s16)((0x2000 / (s32)(0x50 / (s32)D_0023BF7C)))));
                }
                if (FIELD(arg0, s16, 0xD48) < 0) {
                    FIELD(arg0, s16, 0xD48) = 0;
                    break;
                }
            }
        } else if (!(arg0->layers[0].unk0 < 46.0f)) {
            temp_a2_7 = FIELD(arg0, s16, 0xD46);
            if (temp_a2_7 < 0) {
                FIELD(arg0, s16, 0xD46) = (s16)(temp_a2_7 + ((s16)((0xFC00 / (s32)(0x50 / (s32)D_0023BF7C)))));
            }
            if (FIELD(arg0, s16, 0xD46) > 0) {
                FIELD(arg0, s16, 0xD46) = 0;
            }
            temp_a2_8 = FIELD(arg0, s16, 0xD48);
            if (temp_a2_8 > 0) {
                FIELD(arg0, s16, 0xD48) = (s16)(temp_a2_8 - ((s16)((0x3000 / (s32)(0x50 / (s32)D_0023BF7C)))));
            }
            if (FIELD(arg0, s16, 0xD48) < 0) {
                FIELD(arg0, s16, 0xD48) = 0;
                break;
            }
        }
        break;
    }
    arg0->unk170 = (f32)temp_s6;
}


s32 F2_func_006B3710(u8 *arg0, s32 arg1) {
    u8 frame[0x30];
    Vec3 v;
    s32 temp_a2;
    s32 temp_v1;

    u8 *temp_v1_2;

    temp_v1 = arg1 & 0xFF;
    temp_a2 = temp_v1 * 0x1100;
    FIELD((frame + 0x20), f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD((frame + 0x20), f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    if (D_00306590.unk1C != FIELD(((u8 *)&D_00476DD0->unk1E2 + temp_a2), u16, 0)) {
        return 0;
    }
    if (D_00476DD0[temp_v1].active != 0) {
        temp_v1_2 = (u8 *)((u8 *)D_00476DD0->unk38 + temp_a2);
        FIELD(&v.x, f32, 0) = FIELD(temp_v1_2, f32, 0);
        FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v1_2, f32, 4);
        FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v1_2, f32, 8);
        v.y += 10.0f;
        if (func_00549860((const f32 *)(frame + 0x20), &v.x, -1, 0, (s32 *)(frame + 0x2C)) == 0) {
            return 1;
        }
    }
    return 0;
}


void F2_func_006F8410(Npc *arg0) {
    u8 temp_a1;

    temp_a1 = D_003614F0[arg0->slot].unk2[1];
    if (temp_a1 != 0) {
        goto block_21;
    }
    if ((u32)arg0->unk1150 >= 0xD) {
        return;
    }
    switch (arg0->unk1150) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 0xA: goto swNone_10;
    case 0xB: goto swNone_11;
    case 0xC: goto swNone_12;
    }
swNone_0:;
    func_0068A780(arg0);
    F2_func_006F8750(arg0);
    return;
swNone_1:;
    F2_func_006F89F0(arg0);
    F2_func_006F8AF0(arg0);
    return;
swNone_2:;
    if (arg0->unk1E2 != 0x3F) {
        func_0068A6E0(arg0);
        arg0->unk1150 = 0;
        func_00652B50(arg0, 1);
        return;
    }
    if (arg0->unkBA0 & 0x08000000) {
        if (!(D_0048AD94 & 0x400)) {
            F2_func_006F93C0((DrawObjFull *) arg0);
            return;
        }
        func_0068A6E0(arg0);
        arg0->unk1150 = 0xA;
        arg0->unk1020 = 0;
        func_00652B50(arg0, 1);
        return;
    }
    if (arg0->unkFB7 == 0) {
        arg0->unkFB7 = 0;
        arg0->visible = 1;
        if (!(D_0048AD94 & 0x400)) {
            F2_func_006F93C0((DrawObjFull *) arg0);
            return;
        }
        func_0068A6E0(arg0);
        arg0->unk1150 = 0xA;
        arg0->unk1020 = 0;
        func_00652B50(arg0, 1);
        return;
    }
    arg0->act[0] = 0;
    arg0->act[1] = 0;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    arg0->unkFB8[0] = 0;
    arg0->unkFB7 = 0;
    arg0->visible = 1;
    if (!(D_0048AD94 & 0x400)) {
        F2_func_006F93C0((DrawObjFull *) arg0);
        return;
    }
    func_0068A6E0(arg0);
    arg0->unk1150 = 0xA;
    arg0->unk1020 = 0;
    func_00652B50(arg0, 1);
    return;
    F2_func_006F93C0((DrawObjFull *) arg0);
    return;
    func_0068A6E0(arg0);
    arg0->unk1150 = 0;
    func_00652B50(arg0, 1);
    return;
swNone_3:;
    F2_func_006F8C00(arg0);
    return;
swNone_4:;
    F2_func_006F8C80(arg0);
    return;
swNone_5:;
    F2_func_006F8D40((u8 *) arg0);
    return;
swNone_6:;
    F2_func_006F8DE0((u8 *) arg0);
    return;
swNone_10:;
    F2_func_006F8DF0((DrawObjFull *) arg0);
    return;
swNone_11:;
    F2_func_006F91F0(arg0);
    return;
swNone_12:;
    F2_func_006F92F0((u8 *) arg0);
    return;
block_21:
    if (temp_a1 != 4) {
        return;
    }
    if (arg0->unk1150 == 3) {
        return;
    }
    if (arg0->unk1150 == 2) {
        goto block_38;
    }
    if (arg0->unk1150 == 1) {
        goto block_33;
    }
    if (arg0->unk1150 == 0) {
        goto block_27;
    }
    return;
block_27:
    if (arg0->unkBA0 & 0x08000000) {
        if (!(D_0048AD94 & 0x800)) {
            return;
        }
        arg0->unk1150++;
        return;
    }
    if (arg0->unkFB7 == 0) {
        arg0->unkFB7 = 0;
        arg0->visible = 1;
        if (!(D_0048AD94 & 0x800)) {
            return;
        }
        arg0->unk1150++;
        return;
    }
    arg0->act[0] = 0;
    arg0->act[1] = 0;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    arg0->unkFB8[0] = 0;
    arg0->unkFB7 = 0;
    arg0->visible = 1;
    if (!(D_0048AD94 & 0x800)) {
        return;
    }
    arg0->unk1150++;
    return;
block_33:
    if (arg0->unkBA0 & 0x08000000) {
        goto block_37;
    }
    if (arg0->unkFB7 == 3) {
        goto block_36;
    }
    arg0->act[0] = 0;
    arg0->act[1] = 0;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    arg0->unkFB8[0] = 0;
block_36:
    arg0->unkFB7 = 3;
    arg0->visible = 1;
block_37:
    arg0->unkFCC = 1;
    arg0->unk1150 += 1;
block_38:
    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x02000000) {
        arg0->visible = 0;
        func_005403E0(0x2C, 1);
        arg0->unk1150++;
        return;
    }
    if ((s8)arg0->unkFCC != 0) {
        return;
    }
    arg0->visible = 0;
    func_005403E0(0x2C, 1);
    arg0->unk1150++;
    return;
}


void F2_func_00702C10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    u8 frame[0xE0];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f20;
    f32 var_f21;
    s16 var_v1_3;
    s64 temp_s6;
    u8 temp_s0;
    u8 temp_s1;

    u8 temp_s2;

    var_f21 = fparg0;
    var_f20 = fparg1;
    temp_s6 = (s16)((s32)arg0->unk170);
    if (arg1 != 0) {
        temp_f0 = var_f21;
        var_f21 = var_f20;
        var_f20 = temp_f0;
    }
    func_005E5AF0(arg0, arg0->pos, 1);
    temp_s2 = arg0->unk174;
    FIELD(frame, f32, 0xA0) = 0.0f;
    FIELD(frame, s32, 0xA4) = 0;
    FIELD(frame, f32, 0xA8) = var_f21;
    func_006037B0(arg0, (f32 *)(frame + 0xA0), (f32 *) F2_D_0076AEB8);
    FIELD(F2_D_0076AEE8, f32, 0) = (f32)(arg0->pos[0] + FIELD(F2_D_0076AEB8, f32, 0));
    F2_D_0076AEEC = arg0->pos[1];
    F2_D_0076AEF0 = arg0->pos[2] + F2_D_0076AEC0;
    func_005E5AF0(arg0, (f32 *) F2_D_0076AEE8, 1);
    temp_s1 = arg0->unk174;
    if (temp_s1 != 1) {
        func_005E5AF0(arg0, (f32 *) F2_D_0076AEE8, 0xFF);
    }
    F2_D_0076AEEC = arg0->unk170;
    FIELD(frame, f32, 0xA0) = 0.0f;
    FIELD(frame, s32, 0xA4) = 0;
    FIELD(frame, f32, 0xA8) = var_f20;
    func_006037B0(arg0, (f32 *)(frame + 0xA0), (f32 *) F2_D_0076AEB8);
    FIELD(F2_D_0076AED8, f32, 0) = (f32)(arg0->pos[0] + FIELD(F2_D_0076AEB8, f32, 0));
    F2_D_0076AEDC = arg0->pos[1];
    F2_D_0076AEE0 = arg0->pos[2] + F2_D_0076AEC0;
    func_005E5AF0(arg0, (f32 *) F2_D_0076AED8, 1);
    temp_s0 = arg0->unk174;
    if (temp_s0 != 1) {
        func_005E5AF0(arg0, (f32 *) F2_D_0076AED8, 0xFF);
    }
    F2_D_0076AEDC = arg0->unk170;
    if ((temp_s1 != 1) && (temp_s0 != 1)) {
        arg0->padD2D[0xC] = 0;
    } else {
        arg0->padD2D[0xC] = (F2_D_0076AEEC < F2_D_0076AEDC) ? -1 : 1;
        if (arg1 != 0) {
            arg0->padD2D[0xC] = ((s8)arg0->padD2D[0xC] == -1) ? 1 : -1;
        }
    }
    if ((s8)arg0->padD2D[0xC] == -1) {
        FIELD(F2_D_0076AEC8, f32, 0) = (f32)arg0->pos[0];
        FIELD(F2_D_0076AEC8, f32, 4) = (f32)arg0->pos[1];
        FIELD(F2_D_0076AEC8, f32, 8) = (f32)arg0->pos[2];
        FIELD(&v2.x, s64, 0) = FIELD(F2_D_0076AEE8, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_0076AEE8, f32, 8);
        if ((temp_s1 == 1) || ((temp_s2 & 0xFF) == 1)) {
            v2.y += 30.0f;
            func_00346CD0((s16 *)((Rot4 *) (frame + 0xB8)), &v2.x, (f32 *) F2_D_0076AEC8);
        } else {
            FIELD(frame, s16, 0xB8) = 0;
        }
        FIELD(&v.x, s64, 0) = FIELD(F2_D_0076AED8, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0076AED8, f32, 8);
        if ((temp_s0 == 1) || ((temp_s2 & 0xFF) == 1)) {
            v.y += 50.0f;
        }
        func_00346CD0((s16 *)(frame + 0xB0), &v.x, (f32 *) F2_D_0076AEC8);
        if (arg1 != 0) {
            var_v1_3 = (s16)FIELD(frame, s16, 0xB0) + 0x5000;
            FIELD(frame, s16, 0xB8) += 0x3000;
            goto block_41;
        }
    } else {
        FIELD(F2_D_0076AEC8, f32, 0) = (f32)arg0->pos[0];
        FIELD(F2_D_0076AEC8, f32, 4) = (f32)arg0->pos[1];
        FIELD(F2_D_0076AEC8, f32, 8) = (f32)arg0->pos[2];
        FIELD(&v2.x, s64, 0) = FIELD(F2_D_0076AEE8, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_0076AEE8, f32, 8);
        if ((temp_s1 != 1) && ((temp_s2 & 0xFF) != 1)) {
            FIELD(frame, s16, 0xB8) = 0;
        } else {
            if (((s8)(arg1)) == 0) {
                var_f0 = v2.y + 80.0f;
            } else {
                var_f0 = v2.y + 120.0f;
            }
            v2.y = var_f0;
            func_00346CD0((s16 *)((Rot4 *) (frame + 0xB8)), &v2.x, (f32 *) F2_D_0076AEC8);
        }
        FIELD(&v.x, s64, 0) = FIELD(F2_D_0076AED8, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0076AED8, f32, 8);
        if ((temp_s0 != 1) || ((temp_s2 & 0xFF) != 1)) {
            FIELD(frame, s16, 0xB0) = 0;
        } else {
            if (((s8)(arg1)) == 0) {
                var_f0_2 = v.y - 70.0f;
            } else {
                var_f0_2 = v.y - 100.0f;
            }
            v.y = var_f0_2;
            func_00346CD0((s16 *)(frame + 0xB0), &v.x, (f32 *) F2_D_0076AEC8);
            if (arg1 != 0) {
                var_v1_3 = (s16)FIELD(frame, s16, 0xB0) + 0x1000;
                FIELD(frame, s16, 0xB8) -= 0x1000;
            } else {
                var_v1_3 = (s16)FIELD(frame, s16, 0xB0) - 0x8000;
            }
block_41:
            FIELD(frame, s16, 0xB0) = var_v1_3;
        }
    }
    if (FIELD(frame, s16, 0xB8) < 0) {
        FIELD(arg0, s16, 0xD2C) -= arg2;
        if (FIELD(arg0, s16, 0xD2C) < FIELD(frame, s16, 0xB8)) {
            FIELD(arg0, s16, 0xD2C) = FIELD(frame, s16, 0xB8);
        }
    } else if (FIELD(frame, s16, 0xB8) > 0) {
        FIELD(arg0, s16, 0xD2C) += arg2;
        if (FIELD(frame, s16, 0xB8) < FIELD(arg0, s16, 0xD2C)) {
            FIELD(arg0, s16, 0xD2C) = FIELD(frame, s16, 0xB8);
        }
    } else {
        FIELD(arg0, s16, 0xD2C) = 0;
    }
    if (FIELD(frame, s16, 0xB0) < 0) {
        FIELD(arg0, s16, 0xD3E) -= arg2;
        if (FIELD(arg0, s16, 0xD3E) < FIELD(frame, s16, 0xB0)) {
            FIELD(arg0, s16, 0xD3E) = FIELD(frame, s16, 0xB0);
        }
    } else if (FIELD(frame, s16, 0xB0) > 0) {
        FIELD(arg0, s16, 0xD3E) += arg2;
        if (FIELD(frame, s16, 0xB0) < FIELD(arg0, s16, 0xD3E)) {
            FIELD(arg0, s16, 0xD3E) = FIELD(frame, s16, 0xB0);
        }
    } else {
        FIELD(arg0, s16, 0xD3E) = 0;
    }
    FIELD(arg0, s16, 0xD2C) = FIELD(frame, s16, 0xB8);
    FIELD(arg0, s16, 0xD3E) = FIELD(frame, s16, 0xB0);
    arg0->unk170 = (f32)temp_s6;
}


s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0) {
    f32 temp_f2;
    f32 var_f21;

    s64 temp_v0;

    if (D_00306590.unkC != 0) {
        var_f21 = 2.0f;
    } else {
        var_f21 = 1.0f;
    }
    FIELD(arg0, f32, 0xD0) = (f32) -var_f21;
    temp_v0 = (s16)((s32)(func_00341860(2.0f * var_f21 * fparg0) / var_f21));
    temp_f2 = (f32)temp_v0;
    *arg1 = (fparg0 + (0.5f * var_f21 * (temp_f2 * temp_f2))) / temp_f2;
    return (s32)temp_v0;
}


void F2_func_0070D2D0(u8 *arg0) {
    u8 frame[0x30];
    s16 temp_v0;
    u16 temp_v1;

    u8 temp_a1;

    temp_a1 = FIELD(arg0, u8, 0xA);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a1 + 1);
        F2_func_0070E6D0(arg0, 0, 0x18);
        FIELD((D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)), s8, 0) = 2;
        func_001B79B0((Thing *) arg0, 0x32, 0);
        FIELD(arg0, s16, 0xE) += ((s16)(((s64)((s16)((s32)FIELD(arg0, f32, 0x1EC))) / (s32)D_0023BF7C)));
        FIELD(arg0, u8, 0xC48) += 1;
        if ((s32)FIELD(arg0, u8, 0xC48) >= 0xB) {
            FIELD(arg0, u8, 0xC48) = 0xA;
        }
        func_00576690((Thing *) arg0, 0x32);
        if (FIELD(arg0, u8, 0xB) != 0) {
            FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_00750880, s64, 0);
            FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_00750880, f32, 8);
            func_00191410((f32 *)(frame + 0x20), FIELD(FIELD(arg0, u8 *, 0x34), f32 *, 0x8D4));
            func_003404F0((f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) (frame + 0x20)), (const f32 *)((Vec3 *) (FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x8D4) + 0x30)));
            func_005ADA40((f32 *)(frame + 0x20), 2, D_00239CF0);
            FIELD(arg0, f32, 0xD30) = F2_func_0070FAC0(arg0, 0);
            F2_func_0070F800(arg0);
            FIELD(arg0, s16, 0xC) = (s16)(0x78 / (s32)D_0023BF7C);
            F2_func_0070E4B0((DrawObjFull *) arg0, 0x1F, 2, 0.0f);
            func_001B79B0((Thing *) arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x30, 0);
        }
        break;
    case 1:
        temp_v0 = FIELD(arg0, s16, 0xE) - 1;
        FIELD(arg0, s16, 0xE) = temp_v0;
        if (((s16)(temp_v0)) < 0) {
            F2_func_0070DE40(arg0, 4, 1);
            return;
        }
        temp_v1 = FIELD(arg0, u16, 0x1F2);
        if (temp_v1 != 0x6C) {
            if (temp_v1 != 0x6D) {
                F2_func_0070E6D0(arg0, 0, 0x18);
                return;
            }
            F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
            return;
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        break;
    case 5:
        FIELD(arg0, u8, 0xA) = 1;
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x18, 1, 136.0f);
        F2_func_0070E4B0((DrawObjFull *) arg0, 0x18, 0, 136.0f);
        break;
    }
}


f32 F2_func_0070FAC0(u8 *arg0, s32 arg1) {
    Thing *temp_s1;
    f32 var_f0;
    s16 temp_s0;
    s64 temp_a0;
    s64 var_a1;

    s64 var_v0;

    var_a1 = arg1;
    temp_s1 = FIELD(arg0, Thing *, 0xD38);
    if (temp_s1 == NULL) {
        return 0.0f;
    }
    temp_a0 = (s16)(var_a1);
    if (temp_a0 != 0) {
        if (temp_a0 < 0) {
            var_a1 = (s16)(((s32)(temp_s1->maxHp * temp_a0) / 100));
        }
        temp_s0 = temp_s1->hp;
        if (temp_s0 != 0x7FFF) {
            FIELD(temp_s1, s32, 0x138) = (s32)((s16)(var_a1));
            temp_s1->hp -= var_a1;
            if (temp_s1->hp < 0) {
                var_v0 = 0;
            } else {
                var_v0 = (s16)(((temp_s1->maxHp >= temp_s1->hp) ? temp_s1->hp : temp_s1->maxHp));
            }
            temp_s1->hp = (s16)var_v0;
            if ((D_0048BF60.unk1D != func_001AF440((s32)temp_s1->scenario)) && (temp_s1->hp <= 0)) {
                temp_s1->hp = 1;
            }
            if (temp_s0 != temp_s1->hp) {
                func_00576690(temp_s1, 8);
            }
        }
    }
    var_f0 = (f32)(temp_s1->maxHp - temp_s1->hp) / (f32)temp_s1->maxHp;
    if (var_f0 < 0.0f) {
        return 0.0f;
    }
    if (!(var_f0 <= 1.0f)) {
        var_f0 = 1.0f;
    }
    return var_f0;
}

#endif

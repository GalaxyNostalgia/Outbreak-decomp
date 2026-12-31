#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "leech.h"
#include "model.h"
#include "relation.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

DrawObjFull *func_00634C00(s32 id);
DrawObjFull *func_00634C30(DrawObjFull *o, DrawObjFull *p, f32 *range, s32 test);
DrawObjFull *func_00634F10(DrawObjFull *o, s32 test, f32 range);
ItemObj *func_005813A0(u8 i);
Npc *func_00651300(s32 id);
Thing *F2_func_0063E0D0(s32 arg0);
Thing *func_0062D3B0(DrawObjFull *o, f32 range);
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
extern DrawObjFull *D_0023BDF4;
extern Slot1468 D_0047F4D0[];
extern Thing D_003FFCA0[50];
extern Vec3 D_006DEC28;
extern Vec3 D_006DEC38;
extern Vec3 D_006DEC48;
extern Vec3 D_006DEC58;
extern f32 **D_006E7C50[];
extern f32 D_00239CDC;
extern f32 D_00239D30;
extern f32 D_00239D80;
extern f32 D_00239D84;
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;
extern f32 D_00239DC8;
extern f32 D_00239DD8;
extern f32 D_00239DFC;
extern f32 D_00239E24;
extern f32 D_00239E28;
extern f32 D_00239E2C;
extern f32 D_00239E88;
extern f32 D_00306338[3];
extern f32 D_00306344[3];
extern f32 D_00477EE8[3];
extern f32 D_006E2498[];
extern f32 D_006E6CB0[][3];
extern f32 D_006E6D30[][8];
extern f32 D_006E76F0[][4][6];
extern f32 D_00712280[];
extern f32 F2_D_002491D4;
extern f32 F2_D_002491D8;
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern f32 F2_D_002492C0;
extern f32 F2_D_00249E20[];
extern f32 F2_D_00397B4C[];
extern f32 F2_D_0072414C[];
extern f32 F2_D_00726F9C[];
extern f32 F2_D_00728430[];
extern f32 F2_D_00728440[];
extern f32 F2_D_00728450[];
extern f32 F2_D_00728460[];
extern f32 F2_D_00728480[];
extern f32 F2_D_007285A0[];
extern f32 F2_D_00728E70[4];
extern s16 *D_006E72E0[];
extern s16 *D_006E7690[];
extern s16 D_0023AE70[];
extern s16 D_0023BB98;
extern s16 D_0023BF0C;
extern s16 D_003967F4[][0x1E];
extern s16 D_006DC420[];
extern s16 D_006DC440[];
extern s16 D_006DC468[];
extern s16 D_006DC470[];
extern s16 D_006DC4D8[];
extern s16 D_006DC4E0[];
extern s16 D_006E6C10[][2];
extern s16 D_006E7210[][13];
extern s16 D_006E7280[][8];
extern s16 D_006E7630[][8];
extern s16 D_006E76C0[];
extern s16 D_006E77E0[];
extern s16 D_006F17B0[][0x10];
extern s16 F2_D_0071E028[];
extern s16 F2_D_00728760[];
extern s32 *D_006E7C30[];
extern s32 *D_006E7C70[];
extern s32 D_0023AE88;
extern s32 D_00389658;
extern s32 D_00389660;
extern s32 D_00389668;
extern s32 D_0038966C;
extern s32 D_00389670;
extern s32 D_00389674;
extern s32 D_00389678;
extern s32 D_003967E8[];
extern s32 D_006DEC90[];
extern s32 D_006DECD0[];
extern s32 F2_D_0024AFC8;
extern s32 F2_D_0071FFB0[];
extern s32 F2_D_00720238[];
extern s32 F2_D_00728520[];
extern s32 F2_D_007293F8[];
extern s8 F2_D_00249E30[];
extern u16 D_00358F00[][6];
extern u16 D_00389692;
extern u16 D_003967D6[][0x1E];
extern u16 D_006DD950[];
extern u16 D_006E77B0[][4];
extern u16 D_006E7810[];
extern u16 D_006F17B8[][0x10];
extern u16 D_006F9BE0[][4][8];
extern u16 D_006FA7E0[][4][8];
extern u32 D_0023BE14;
extern u32 D_006E6C70[];
extern u8 D_0023BF10;
extern u8 D_0023BF14;
extern u8 D_002F88D0[];
extern u8 D_002FC4DA[];
extern u8 D_002FC4DD[];
extern u8 D_002FC4FE[];
extern u8 D_00341EB0[];
extern u8 D_00385496[];
extern u8 D_00385497[];
extern u8 D_00389650[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x3C];
extern u8 D_00395EA0[0x930];
extern u8 D_003967F8[][0x3C];
extern u8 D_003AEF54[];
extern u8 D_0047623F[];
extern u8 D_00489C10[];
extern u8 D_004A8180[][0x1F44];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 D_006DC3E0[];
extern u8 D_006DC3E8[];
extern u8 D_006DC3F0[];
extern u8 D_006DD930[];
extern u8 D_006DE730[];
extern u8 D_006DE760[];
extern u8 D_006DE7B0[];
extern u8 D_006DE7C0[];
extern u8 D_006DE7E0[];
extern u8 D_006E2490[];
extern u8 D_006E5944[];
extern u8 D_006E5945[];
extern u8 D_006E5947[];
extern u8 D_006E77F0[][4][2];
extern u8 D_006E77F1[];
extern u8 D_006E78F0[];
extern u8 D_006E78F4[];
extern u8 D_006E78FC[];
extern u8 D_006EF0A0[];
extern u8 D_006EF0A4[];
extern u8 D_006F17B2[];
extern u8 D_006F17B4[];
extern u8 D_006F17BA[];
extern u8 D_006F17C0[];
extern u8 D_006F17CE[];
extern u8 D_006FB3E0[][4];
extern u8 D_006FB3E1[];
extern u8 D_006FB3E2[];
extern u8 F2_D_00308093;
extern u8 F2_D_00308094;
extern u8 F2_D_00397B6C[];
extern u8 F2_D_0071DCF8[];
extern u8 F2_D_0071DF20[];
extern u8 F2_D_0071DF78[];
extern u8 F2_D_0071E030[];
extern u8 F2_D_0071E038[];
extern u8 F2_D_0071E040[];
extern u8 F2_D_0071E048[];
extern u8 F2_D_0071E050[];
extern u8 F2_D_0071E058[];
extern u8 F2_D_0071F7F0[];
extern u8 F2_D_0071FAB0[];
extern u8 F2_D_0071FAD0[];
extern u8 F2_D_00724142[];
extern u8 F2_D_00726F9A[];
extern u8 F2_D_007283A0[];
extern u8 F2_D_007283C8[];
extern u8 F2_D_007284A2[];
extern u8 F2_D_007326E0[];
extern u8 F2_D_00732700[];
extern u8 F2_D_007327A0[];
extern u8 F2_D_0073285E[];
extern u8 F2_D_00753370[];
extern u8 F2_D_00760631[];
extern u8 F2_D_00760669[];
extern void *D_003967EC[][15];
f32 F2_func_0063BCD0(u8 *arg0);
f32 F2_func_0063C390(DrawObjFull *arg0, u8 *arg1);
f32 func_00191B50(f32 y, f32 x);
f32 func_001A42E0(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which);
f32 func_005A6FF0(DrawObjFull *o, u16 motion);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
f32 func_00636540(void);
f32 func_0067DAF0(u8 area);
s16 func_00346EF0(s16 a, s16 b);
s16 func_005C1210(u8 i);
s16 func_005C1240(DrawObjFull *o);
s16 func_0062DBC0(DrawObjFull *o);
s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_00630940(Thing *arg0);
s32 F2_func_006333B0(DrawObjFull *arg0);
s32 F2_func_00638E50(u8 *arg0);
s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_0063D680(DrawObjFull *arg0);
s32 F2_func_0063DF50(u8 *arg0);
s32 F2_func_0063DF80(u8 *arg0);
s32 F2_func_0063E440(u8 *arg0, u8 *arg1);
s32 F2_func_0063E590(u8 *arg0);
s32 F2_func_0063E600(u8 *arg0, u8 *arg1);
s32 F2_func_0063E650(u8 *arg0, u8 *arg1, f32 *arg2);
s32 F2_func_0063E970(u8 *arg0);
s32 F2_func_0068B8E0(void);
s32 F2_func_007D70C0(void *, s32, s32);
void F2_func_007E9290(void *);
void F2_func_007E98E0(void);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_001924A0(FlBone *n);
s32 func_001AF0A0(void);
s32 func_001AF340(s32 player);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_00550F10(s32 up, DrawObjFull *o);
s32 func_00582220(u8 i, DrawObjFull *o);
s32 func_005C0E20(DrawObjFull *o, u8 item);
s32 func_005C0F30(DrawObjFull *o, u8 what);
s32 func_005C3C70(DrawObjFull *o);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_0061D7A0(DrawObjFull *o, u8 b);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DF00(DrawObjFull *o);
s32 func_0061E020(DrawObjFull *o);
s32 func_0062B380(u8 *arg0, s32 arg1, s32 arg2);
s32 func_0062B4F0(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 func_0062C0E0(u8 *arg0, f32 *arg1);
s32 func_0062D6A0(DrawObjFull *o);
s32 func_0062DA50(DrawObjFull *o, DrawObjFull *p, s8 mode);
s32 func_0062E0F0(DrawObjFull *obj);
s32 func_0062E6A0(DrawObjFull *o, u16 n, s8 how);
s32 func_0062E880(DrawObjFull *o);
s32 func_0062EFC0(DrawObjFull *o);
s32 func_00632DC0(DrawObjFull *o);
s32 func_006332D0(DrawObjFull *o);
s32 func_006337C0(DrawObjFull *o, u8 act, u8 step);
s32 func_00633D80(DrawObjFull *o);
s32 func_00635500(DrawObjFull *o, s32 angle, f32 dist);
s32 func_00635970(DrawObjFull *o);
s32 func_006359D0(DrawObjFull *o);
s32 func_00637810(DrawObjFull *o, u8 item);
s32 func_0063BCB0(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_0067E490(s32 *cell, const f32 *p);
s32 func_006AC490(void);
s32 func_006AC4F0(DrawObjFull *o);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
s32 func_008340C0(DrawObjFull *obj, u8 item, u8 at, s8 how);
s32 func_0062ABA0(u8 *arg0, u8 *arg1, u8 *arg2);
s8 func_0062CDE0(DrawObjFull *o, u8 item);
s8 func_0062E4F0(DrawObjFull *o, s32 n, s8 how);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s8 func_0067D8B0(s8 x, s8 y);
u16 func_005445D0(f32 *p);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u32 func_001918C0(f32 rad);
u8 func_005C14C0(DrawObjFull *o, u16 id);
u8 func_005C1570(DrawObjFull *obj, u8 slot);
u8 func_00630FC0(DrawObjFull *o);
u8 func_00631110(DrawObjFull *o);
u8 func_00635160(DrawObjFull *o, f32 *out);
u8 func_006BC9D0(DrawObjFull *obj);
void *F2_func_0063E290(u8 *arg0);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_00631920(u8 type, u8 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_0054B4F0(f32 *arg0, f32 *arg1, u8 *arg2);
void F2_func_0055E5E0(DrawObjFull *arg0, s32 arg1, u16 arg2, f32 fparg0, f32 fparg1);
void F2_func_005A3A60(DrawObjFull *arg0);
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_005C8A00(u8 *arg0);
void F2_func_00631CE0(DrawObjFull *arg0);
void F2_func_00636B90(s32 *arg0);
void F2_func_00638EE0(DrawObjFull *arg0);
void F2_func_00639CF0(u8 *arg0, u8 *arg1, u8 *arg2, f32 fparg0, f32 fparg1);
void F2_func_0063E070(u8 *arg0, s32 arg1);
void F2_func_0063E180(u8 *arg0);
void F2_func_0063E350(u8 *arg0, u8 *arg1);
void F2_func_006441B0(DrawObjFull *arg0);
void F2_func_00644680(DrawObjFull *arg0);
void F2_func_00646710(DrawObjFull *arg0);
void F2_func_006487D0(DrawObjFull *arg0);
void F2_func_0064B9D0(DrawObjFull *arg0);
void F2_func_0064E090(DrawObjFull *arg0);
void F2_func_00650B80(DrawObjFull *arg0);
void F2_func_00658A80(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_0068AA40(u8 arg0, s32 arg1);
void F2_func_0068AA90(u8 arg0, s32 arg1);
void F2_func_0068BF70(u8 *arg0, s32 arg1);
void F2_func_0068FCB0(u8 *arg0, s32 arg1);
void F2_func_007E94E0(DrawObjFull *o, s32 a);
void F2_func_007E9620(void);
void F2_func_007E99D0(DrawObjFull *obj);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00191110(void *arg0, void *arg1, void *arg2);
void func_001912D0(f32 *out, const f32 *a, const f32 *b, f32 s, f32 u);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_001AFC60(DrawObjFull *p);
void func_001B2870(s8 *fmt, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, ...);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B9060(s32 n);
void func_00346B90(DrawObjFull *o);
void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00540260(Thing *t, u8 a);
void func_005516D0(DrawObjFull *o);
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item);
void func_00556A00(DrawObjFull *o);
void func_0055BBD0(DrawObjFull *o, f32 a, void *set, s32 m, f32 b);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_005810E0(u8 i, u8 who);
void func_005811A0(void);
void func_00581560(u8 i);
void func_00589A70(DrawObjFull *o);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A5FC0(DrawObjFull *obj);
void func_005A61C0(DrawObjFull *o, f32 s);
void func_005A6630(DrawObjFull *o, u8 a);
void func_005A7320(DrawObjFull *o);
void func_005A9680(void *t);
void func_005A9AC0(DrawObjFull *o);
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AEDB0(DrawObjFull *player);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005AF890(Thing *t, s32 a1);
void func_005B93A0(DrawObjFull *o);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_005C4260(void);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_005E9220(DrawObjFull *o);
void func_005E9390(DrawObjFull *o);
void func_006196E0(DrawObjFull *o);
void func_006290E0(u8 *arg0, u8 arg1, u8 arg2);
void func_00629920(u8 *arg0);
void func_00629B30(Actor *a);
void func_00629C30(Actor *arg0);
void func_00629F70(Actor *arg0);
void func_0062A8A0(u8 *arg0);
void func_0062AE20(u8 *arg0);
void func_0062B090(Thing *arg0);
void func_0062B880(u8 *arg0);
void func_0062B9F0(u8 *arg0, f32 fparg0, f32 fparg1);
void func_0062BAA0(Thing *arg0, s32 arg1);
void func_0062BC30(Thing *arg0);
void func_0062BD10(Thing *arg0, s32 arg1);
void func_0062BDC0(Thing *arg0);
void func_0062C1D0(Actor *a);
void func_0062CB30(DrawObjFull *o);
void func_0062CC50(DrawObjFull *o);
void func_0062CD00(DrawObjFull *o);
void func_0062CDA0(DrawObjFull *o);
void func_0062CF10(DrawObjFull *o, u8 item);
void func_0062D2C0(void *o);
void func_0062E1E0(DrawObjFull *o, s32 a);
void func_0062E2D0(DrawObjFull *o);
void func_0062E2F0(DrawObjFull *o, u8 how);
void func_0062E950(DrawObjFull *o);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_0062ED10(DrawObjFull *o, s32 what);
void func_0062EE10(DrawObjFull *o);
void func_0062F130(DrawObjFull *o);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_0062F790(DrawObjFull *o, s16 *ang);
void func_0062F930(DrawObjFull *o);
void func_0062F9B0(DrawObjFull *o, u8 mode);
void func_006307E0(DrawObjFull *o);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_006319F0(DrawObjFull *o);
void func_00631CA0(DrawObjFull *o);
void func_00632180(DrawObjFull *o);
void func_006321D0(DrawObjFull *o);
void func_00633BC0(DrawObjFull *o);
void func_00633CB0(DrawObjFull *o, u8 a, s32 n);
void func_00633D00(DrawObjFull *o, u8 a, s32 n);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00634670(DrawObjFull *o);
void func_00634A10(DrawObjFull *o);
void func_00634B40(DrawObjFull *o);
void func_00634BE0(DrawObjFull *o);
void func_00635310(DrawObjFull *o);
void func_00635340(DrawObjFull *o);
void func_00635360(DrawObjFull *o);
void func_00635610(Thing *t);
void func_00635780(s32 a);
void func_00635920(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
void func_00636440(DrawObjFull *o, u32 from, u32 to);
void func_00636770(DrawObjFull *o, u8 n);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_00636CF0(DrawObjFull *o);
void func_00636D50(DrawObjFull *o);
void func_00636F90(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_00637B40(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_00637C60(DrawObjFull *p);
void func_00637D30(DrawObjFull *obj);
void func_006383E0(void);
void func_00638790(DrawObjFull *o);
void func_00638850(void);
void func_00638BE0(void);
void func_00638C00(DrawObjFull *obj, s32 kind);
void func_00639100(DrawObjFull *obj);
void func_006391E0(DrawObjFull *p);
void func_00639400(DrawObjFull *p);
void func_00639650(DrawObjFull *p);
void func_00639800(void);
void func_006399A0(DrawObjFull *obj);
void func_00639E20(DrawObjFull *o);
void func_0063A240(DrawObjFull *o, u8 n);
void func_0063A4D0(DrawObjFull *o);
void func_0063A5F0(DrawObjFull *o);
void func_0063A940(DrawObjFull *o);
void func_0063ACD0(DrawObjFull *o);
void func_0063AFE0(DrawObjFull *o);
void func_0063B150(DrawObjFull *o);
void func_0063B470(DrawObjFull *o);
void func_0063ECD0(DrawObjFull *o);
void func_00640BB0(DrawObjFull *o);
void func_00641190(DrawObjFull *o);
void func_006419C0(DrawObjFull *o);
void func_00641A90(DrawObjFull *o);
void func_006421F0(DrawObjFull *o);
void func_00645220(DrawObjFull *o);
void func_00645370(DrawObjFull *o);
void func_00645500(DrawObjFull *o);
void func_00645A20(DrawObjFull *o);
void func_00645C10(DrawObjFull *o);
void func_00646570(DrawObjFull *o);
void func_006465A0(DrawObjFull *o);
void func_00646AE0(DrawObjFull *o);
void func_006474A0(DrawObjFull *o);
void func_00647C10(DrawObjFull *o);
void func_00647EB0(DrawObjFull *o);
void func_006480C0(DrawObjFull *o);
void func_006482D0(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_006801A0(DrawObjFull *o, f32 *pos);
void func_00682090(DrawObjFull *o, s32 a);
void func_006AC7D0(void);
void func_006B9BE0(void);
void func_006B9CC0(u16 scenario);
void func_00825E30(s32 mode);
void func_0082C640(DrawObjFull *obj);

void func_00629920(u8 *arg0) {
    u8 frame[0xE0];
    u8 temp_a0;

    u8 temp_v1;

    temp_a0 = FIELD(arg0, u8, 0xBBB);
    if (temp_a0 == 0) {
        func_0018F7C0((f32 *)(frame + 0xA0));
        func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)(frame + 0xA0));
    } else if (FIELD(arg0, u8, 8) == 1) {
        if (FIELD(arg0, u8, 9) == 0xB) {
            func_00190ED0((f32 *)(frame + 0xA0), (const f32 *)((u8 *)(u8 *)arg0 + 0x50));
        } else {
            goto block_6;
        }
    } else {
block_6:
        if (temp_a0 == 1) {
            func_0018F7C0((f32 *)(frame + 0xA0));
            func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)(frame + 0xA0));
            func_00191C20((f32 *)((u8 *)(u8 *)arg0 + 0xD30), (f32 *)(frame + 0x60));
            func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x60));
        } else if (temp_a0 == 2) {
            func_0018F7C0((f32 *)(frame + 0xA0));
            func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)(frame + 0xA0));
            func_00191C20((f32 *)((u8 *)(u8 *)arg0 + 0xD30), (f32 *)(frame + 0x60));
            func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x60));
        }
    }
    if ((FIELD(arg0, u8, 8) == 2) && ((temp_v1 = FIELD(arg0, u8, 9), (temp_v1 == 1)) || (temp_v1 == 2))) {
        func_0018F830(0.0f, FIELD(arg0, f32, 0xC5C), 0.0f, (f32 *)(frame + 0x20));
        func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x20));
    } else {
        if (!(FIELD(arg0, u16, 0x546) & 8)) {
            func_0018F830(FIELD(arg0, f32, 0xB4), FIELD(arg0, f32, 0xB8), FIELD(arg0, f32, 0xBC), (f32 *)(frame + 0x20));
            func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x20));
        }
        FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) & 0xFFF7);
    }
    func_001913A0((f32 *)((u8 *)(u8 *)arg0 + 0xC0), (const f32 *)((u8 *)(u8 *)arg0 + 0x4E4), (const f32 *)(frame + 0xA0));
    FIELD(arg0, f32, 0xC0) = (f32)(FIELD(arg0, f32, 0xC0) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0xC4) = (f32)(FIELD(arg0, f32, 0xC4) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0xC8) = (f32)(FIELD(arg0, f32, 0xC8) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0x38) += FIELD(arg0, f32, 0xC0);
    FIELD(arg0, f32, 0x3C) += FIELD(arg0, f32, 0xC4);
    FIELD(arg0, f32, 0x40) += FIELD(arg0, f32, 0xC8);
}


void func_00629C30(Actor *arg0) {
    u8 frame[0xA0];
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f0;
    s32 var_at;
    s32 var_at_2;
    s32 var_v1;
    s64 temp_a1;
    s64 temp_a3;
    s64 temp_s0;
    s64 temp_v1;

    s64 var_v0;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x50);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (!(arg0->unkC40[0x16] & 2) && (FIELD((F2_D_00760669 + (arg0->unkBA4[0xC] * 0x60)), u8, 0) == 0)) {
        temp_f0 = func_00191690((f32 *) &arg0->unk8C[0x34]);
        if (!(temp_f0 <= 0.0f)) {
            temp_f20 = 101.0f * FIELD(arg0, f32, 0xBC);
            func_003405D0(temp_f20 / temp_f0, (f32 *)(frame + 0x60), (f32 *) &arg0->unk8C[0x34]);
            func_003404F0((f32 *)(frame + 0x70), (const f32 *)((Vec3 *) (frame + 0x60)), (const f32 *)&arg0->pos);
            if ((func_005494C0(&arg0->pos.x, (f32 *)(frame + 0x70), &v2.x, (f32 *)(frame + 0x80), -1, 0, (s32 *)(frame + 0x9C)) != 0) && (FIELD(frame, s32, 0x9C) & 1) && (FIELD(frame, s32, 0x9C) & 0x100000)) {
                temp_a1 = (s16)(func_00346C50((const f32 *)(frame + 0x80), (const f32 *)(frame + 0x50)));
                temp_s0 = temp_a1;
                temp_v1 = temp_s0 - FIELD(arg0, s16, 0x92);
                FIELD(&v.x, s64, 0) = (s64)FIELD((frame + 0x80), s64, 0);
                temp_a3 = (s16)(temp_v1);
                FIELD(&v.x, f32, 8) = (f32)FIELD((frame + 0x80), f32, 8);
                if (temp_a3 >= -0x1000) {
                    var_at = temp_a3 < -0x2FFF;
                    if (temp_a3 < 0x1001) {
                        FIELD(arg0, s16, 0x92) = (s16)temp_a1;
                        var_v0 = 0;
                        arg0->pos.x = v2.x + (v.x * temp_f20);
                        arg0->pos.y = v2.y + (v.y * temp_f20);
                        var_f0 = v2.z + (v.z * temp_f20);
                        goto block_21;
                    }
                    goto block_12;
                }
                var_at = temp_a3 < -0x2FFF;
block_12:
                var_at_2 = temp_a3 < 0x1001;
                if (var_at == 0) {
                    if (temp_a3 < -0x1000) {
                        if (func_0062B380(arg0->unk0, temp_a1, 0) == 0) {
                            FIELD(arg0, s16, 0x92) = (s16)(temp_s0 + 0x2000);
                            func_00191590(&v.x, D_00239E24);
                            var_v0 = 0xA;
                            arg0->pos.x = v2.x + (v.x * temp_f20);
                            arg0->pos.y = v2.y + (v.y * temp_f20);
                            var_f0 = v2.z + (v.z * temp_f20);
                            goto block_21;
                        }
                    } else {
                        var_at_2 = temp_a3 < 0x1001;
                        goto block_17;
                    }
                } else {
block_17:
                    if ((var_at_2 == 0) && (temp_a3 < 0x3000) && (func_0062B380(arg0->unk0, temp_a1, 1) == 0)) {
                        FIELD(arg0, s16, 0x92) = (s16)(temp_s0 - 0x2000);
                        func_00191590(&v.x, D_00239E28);
                        var_v0 = 0x14;
                        arg0->pos.x = v2.x + (v.x * temp_f20);
                        arg0->pos.y = v2.y + (v.y * temp_f20);
                        var_f0 = v2.z + (v.z * temp_f20);
block_21:
                        arg0->pos.z = var_f0;
                        arg0->unkBD8[0x24] = arg0->state;
                        arg0->unkBD8[0x25] = arg0->substate;
                        FIELD(arg0, s16, 0xD44) = (s16)FIELD(arg0, s16, 0x520);
                        arg0->unkA[1] = arg0->substate;
                        arg0->substate = 0xB;
                        arg0->unkA[0] = ((s8)(var_v0)) + 2;
                        FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) | 1);
                        func_00629B30(arg0);
                        arg0->unkC40[0x14] = 7;
                        FIELD(arg0, f32, 0xD24) = (f32)FIELD(&v2.x, f32, 0);
                        FIELD(arg0, f32, 0xD28) = (f32)FIELD(&v2.x, f32, 4);
                        FIELD(arg0, f32, 0xD2C) = (f32)FIELD(&v2.x, f32, 8);
                        FIELD(arg0, f32, 0xD18) = (f32)FIELD((frame + 0x80), f32, 0);
                        FIELD(arg0, f32, 0xD1C) = (f32)FIELD((frame + 0x80), f32, 4);
                        FIELD(arg0, f32, 0xD20) = (f32)FIELD((frame + 0x80), f32, 8);
                    }
                }
            }
        }
    }
}


void func_00629F70(Actor *arg0) {
    u8 frame[0x150];
    Vec3 v7;
    Vec3 v6;
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    s32 var_a1;
    s32 var_at;
    s32 var_at_2;
    s32 var_at_3;
    s32 var_at_4;
    s32 var_at_5;
    s32 var_at_6;
    s32 var_v1;
    s64 temp_a1;
    s64 temp_a1_2;
    s64 temp_a1_3;
    s64 temp_s1;
    s64 temp_v1;
    s64 temp_v1_3;

    s64 temp_v1_4;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0xC0);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (!(arg0->unkC40[0x16] & 2) && (temp_f0 = func_00191690((f32 *) &arg0->unk8C[0x34]), !(temp_f0 <= 0.0f))) {
        temp_f20 = 101.0f * FIELD(arg0, f32, 0xBC);
        FIELD(&v4.x, f32, 0) = FIELD(arg0, f32, 0xC0);
        FIELD(&v4.x, f32, 4) = (f32)FIELD(arg0, f32, 0xC4);
        FIELD(&v4.x, f32, 8) = (f32)FIELD(arg0, f32, 0xC8);
        func_003405D0(temp_f20 / temp_f0, &v.x, &v4.x);
        v4.x += v.x + (arg0->pos.x + FIELD(arg0, f32, 0xD18));
        v4.y += v.y + (arg0->pos.y + FIELD(arg0, f32, 0xD1C));
        v4.z += v.z + (arg0->pos.z + FIELD(arg0, f32, 0xD20));
        if (v4.y < FIELD(arg0, f32, 0xD40)) {
            arg0->unkBD8[0x24] = arg0->state;
            arg0->unkBD8[0x25] = arg0->substate;
            FIELD(arg0, s16, 0xD44) = (s16)FIELD(arg0, s16, 0x520);
            arg0->unkA[1] = arg0->substate;
            arg0->substate = 0xB;
            arg0->unkA[0] = 2;
            temp_a1 = (s16)(func_00346C50((const f32 *)(frame + 0xC0), (f32 *) arg0->unkD18));
            temp_v1 = (s16)((temp_a1 - FIELD(arg0, s16, 0x92)));
            var_at = temp_v1 < -0x2FFF;
            if (temp_v1 >= -0x1000) {
                if (temp_v1 < 0x1001) {
                    FIELD(arg0, s16, 0x92) = (s16)temp_a1;
                    arg0->pos.y = FIELD(arg0, f32, 0xD40) + temp_f20;
                    func_00629B30(arg0);
                    goto block_68;
                }
                var_at = temp_v1 < -0x2FFF;
                goto block_9;
            }
block_9:
            var_at_2 = temp_v1 < 0x1001;
            if (var_at == 0) {
                if (temp_v1 < -0x1000) {
                    if (func_0062B380(arg0->unk0, temp_a1, 0) == 0) {
                        arg0->unkA[0] += 0xA;
                        FIELD(arg0, s16, 0x92) = (s16)(temp_a1 + 0x2000);
                        arg0->pos.y = FIELD(arg0, f32, 0xD40) + (temp_f20 / D_00239E2C);
                        func_00629B30(arg0);
                        goto block_68;
                    }
                } else {
                    var_at_2 = temp_v1 < 0x1001;
                    goto block_14;
                }
            } else {
block_14:
                if ((var_at_2 == 0) && (temp_v1 < 0x3000)) {
                    if (func_0062B380(arg0->unk0, temp_a1, 1) == 0) {
                        arg0->unkA[0] += 0x14;
                        FIELD(arg0, s16, 0x92) = (s16)(temp_a1 - 0x2000);
                        arg0->pos.y = FIELD(arg0, f32, 0xD40) + (temp_f20 / D_00239E2C);
                        func_00629B30(arg0);
                        goto block_68;
                    }
                } else {
                    goto block_18;
                }
            }
        } else {
block_18:
            v3.x = v4.x - (FIELD(arg0, f32, 0xD18) * 20.0f);
            v3.y = v4.y - (FIELD(arg0, f32, 0xD1C) * 20.0f);
            v3.z = v4.z - (FIELD(arg0, f32, 0xD20) * 20.0f);
            func_003404F0((f32 *)(frame + 0xF0), (const f32 *)((Vec3 *) arg0->unk44), (const f32 *)((Vec3 *) arg0->unkD18));
            v2.x = FIELD(frame, f32, 0xF0) - (FIELD(arg0, f32, 0xD18) * 20.0f);
            v2.y = FIELD(frame, Vec3, 0xF0).y - (FIELD(arg0, f32, 0xD1C) * 20.0f);
            v2.z = FIELD(frame, Vec3, 0xF0).z - (FIELD(arg0, f32, 0xD20) * 20.0f);
            if (func_005494C0((f32 *)(frame + 0xF0), &v4.x, &v7.x, &v6.x, -1, 0, (s32 *)(frame + 0x14C)) != 0) {
                if ((FIELD(frame, s32, 0x14C) & 1) && (FIELD(frame, s32, 0x14C) & 0x100000)) {
                    var_a1 = 2;
                    arg0->unkBD8[0x24] = arg0->state;
                    arg0->unkBD8[0x25] = arg0->substate;
                    FIELD(arg0, s16, 0xD44) = (s16)FIELD(arg0, s16, 0x520);
                    arg0->unkA[1] = arg0->substate;
                    arg0->substate = 0xB;
                    arg0->unkA[0] = 0;
                    goto block_33;
                }
                goto block_23;
            }
block_23:
            if (func_005494C0(&v4.x, &v3.x, &v7.x, &v6.x, -1, 0, (s32 *)(frame + 0x14C)) != 0) {
                if (FIELD(frame, s32, 0x14C) & 1) {
                    var_a1 = 1;
                    if (FIELD(frame, s32, 0x14C) & 0x100000) {
                        goto block_33;
                    }
                }
                goto block_28;
            }
block_28:
            if ((func_005494C0(&v3.x, &v2.x, &v7.x, &v6.x, -1, 0, (s32 *)(frame + 0x14C)) != 0) && (FIELD(frame, s32, 0x14C) & 1) && (FIELD(frame, s32, 0x14C) & 0x100000)) {
                var_a1 = 3;
                arg0->unkBD8[0x24] = arg0->state;
                arg0->unkBD8[0x25] = arg0->substate;
                FIELD(arg0, s16, 0xD44) = (s16)FIELD(arg0, s16, 0x520);
                arg0->unkA[1] = arg0->substate;
                arg0->substate = 0xB;
                arg0->unkA[0] = 1;
block_33:
                switch ((var_a1 & 0xFF)) {
                case 1:
                    func_00340560((f32 *) &arg0->unkD18[0xC], &v7.x, &v.x);
                    FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v6.x, f32, 0);
                    FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v6.x, f32, 4);
                    FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v6.x, f32, 8);
                    func_00577E00((f32 *)((u8 *)arg0 + 0xD30), (f32 *) arg0->unkD18, (s8)arg0->unkBA4[0x17]);
                    return;
                case 2:
                    temp_a1_2 = (s16)(func_00346C50(&v6.x, (const f32 *)(frame + 0xC0)));
                    temp_s1 = temp_a1_2;
                    FIELD(&v5.x, s64, 0) = FIELD(&v6.x, s64, 0);
                    FIELD(&v5.x, f32, 8) = (f32)FIELD(&v6.x, f32, 8);
                    temp_v1_3 = (s16)((temp_s1 - FIELD(arg0, s16, 0x92)));
                    var_at_3 = temp_v1_3 < -0x3FFF;
                    if (temp_v1_3 >= -0x1000) {
                        if (temp_v1_3 < 0x1001) {
                            FIELD(arg0, s16, 0x92) = (s16)temp_a1_2;
                            arg0->pos.x = v7.x + (v5.x * temp_f20);
                            arg0->pos.z = v7.z + (v5.z * temp_f20);
                            goto block_65;
                        }
                        var_at_3 = temp_v1_3 < -0x3FFF;
                        goto block_40;
                    }
block_40:
                    var_at_4 = temp_v1_3 < 0x1001;
                    if (var_at_3 == 0) {
                        if (temp_v1_3 < -0x1000) {
                            if (func_0062B4F0(arg0->unk0, temp_a1_2, 0, (u8 *)&v6.x) == 0) {
                                arg0->unkA[0] += 0xA;
                                FIELD(arg0, s16, 0x92) = (s16)(temp_s1 + 0x2000);
                                temp_f20_2 = temp_f20 / D_00239E2C;
                                arg0->pos.x = v7.x + (v5.x * temp_f20_2);
                                arg0->pos.z = v7.z + (v5.z * temp_f20_2);
                                goto block_65;
                            }
                        } else {
                            var_at_4 = temp_v1_3 < 0x1001;
                            goto block_45;
                        }
                    } else {
block_45:
                        if (var_at_4 == 0) {
                            if (temp_v1_3 < 0x4000) {
                                if (func_0062B4F0(arg0->unk0, temp_a1_2, 1, (u8 *)&v6.x) == 0) {
                                    arg0->unkA[0] += 0x14;
                                    FIELD(arg0, s16, 0x92) = (s16)(temp_s1 - 0x2000);
                                    temp_f20_3 = temp_f20 / D_00239E2C;
                                    arg0->pos.x = v7.x + (v5.x * temp_f20_3);
                                    arg0->pos.z = v7.z + (v5.z * temp_f20_3);
                                    goto block_65;
                                }
                            } else {
                                goto block_65;
                            }
                        } else {
                        default:
block_65:
                            func_00629B30(arg0);
                            func_00577D80((f32 *) arg0->unkD18, &v6.x, (f32 *)(frame + 0x70));
                            func_00191C20((f32 *)(frame + 0x70), (f32 *)(frame + 0x80));
                            if (FIELD(frame, f32, 0xA0) == 1.0f) {
                                FIELD(frame, f32, 0xA0) = D_00239E30;
                            }
                            FIELD(arg0, s16, 0x92) += ((s16)((((s16)((s32)(0.5f + ((65536.0f * func_00191AE0(FIELD(frame, f32, 0xA0))) / F2_D_0024928C)))) & 0xFFFF)));
                            FIELD(arg0, f32, 0xD24) = (f32)FIELD(&v7.x, f32, 0);
                            FIELD(arg0, f32, 0xD28) = (f32)FIELD(&v7.x, f32, 4);
                            FIELD(arg0, f32, 0xD2C) = (f32)FIELD(&v7.x, f32, 8);
                            FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v6.x, f32, 0);
                            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v6.x, f32, 4);
                            FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v6.x, f32, 8);
block_68:
                            arg0->unkC40[0x14] = 7;
                        }
                    }
                    break;
                case 3:
                    temp_a1_3 = (s16)(func_00346C50((const f32 *)(frame + 0xC0), &v6.x));
                    temp_v1_4 = (s16)((temp_a1_3 - FIELD(arg0, s16, 0x92)));
                    temp_f20_4 = 96.0f * FIELD(arg0, f32, 0xBC);
                    if (temp_v1_4 >= -0x1000) {
                        var_at_5 = temp_v1_4 < -0x3FFF;
                        if (temp_v1_4 < 0x1001) {
                            FIELD(arg0, s16, 0x92) = (s16)temp_a1_3;
                            arg0->pos.x = (v7.x - (v3.x - v4.x)) - (v6.x * temp_f20_4);
                            arg0->pos.z = (v7.z - (v3.z - v4.z)) - (v6.z * temp_f20_4);
                            goto block_65;
                        }
                        goto block_54;
                    }
                    var_at_5 = temp_v1_4 < -0x3FFF;
block_54:
                    var_at_6 = temp_v1_4 < 0x1001;
                    if (var_at_5 == 0) {
                        if (temp_v1_4 < -0x1000) {
                            if (func_0062B4F0(arg0->unk0, temp_a1_3, 2, (u8 *)&v6.x) == 0) {
                                arg0->unkA[0] += 0xA;
                                FIELD(arg0, s16, 0x92) = (s16)(temp_a1_3 + 0x2000);
                                temp_f20_5 = temp_f20_4 / D_00239E2C;
                                arg0->pos.x = (v7.x - (v3.x - v4.x)) - (v6.x * temp_f20_5);
                                arg0->pos.z = (v7.z - (v3.z - v4.z)) - (v6.z * temp_f20_5);
                                goto block_65;
                            }
                        } else {
                            var_at_6 = temp_v1_4 < 0x1001;
                            goto block_59;
                        }
                    } else {
block_59:
                        if ((var_at_6 == 0) && (temp_v1_4 < 0x4000)) {
                            if (func_0062B4F0(arg0->unk0, temp_a1_3, 3, (u8 *)&v6.x) == 0) {
                                arg0->unkA[0] += 0x14;
                                FIELD(arg0, s16, 0x92) = (s16)(temp_a1_3 - 0x2000);
                                temp_f20_6 = temp_f20_4 / D_00239E2C;
                                arg0->pos.x = (v7.x - (v3.x - v4.x)) - (v6.x * temp_f20_6);
                                arg0->pos.z = (v7.z - (v3.z - v4.z)) - (v6.z * temp_f20_6);
                                goto block_65;
                            }
                        } else {
                            goto block_65;
                        }
                    }
                    break;
                }
            } else {
                arg0->pos.x = FIELD(arg0, f32, 0x44);
                arg0->pos.y = FIELD(arg0, f32, 0x48);
                arg0->pos.z = FIELD(arg0, f32, 0x4C);
                func_006050D0((Thing *) arg0);
                func_0062B880((u8 *)arg0);
                func_006290E0(arg0->unk0, 1, 4);
            }
        }
    }
}


void func_0062A8A0(u8 *arg0) {
    u8 frame[0x90];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    s16 var_v1;
    s32 var_at;
    s32 var_at_2;
    s64 temp_a0;

    s64 var_s0;

    var_s0 = 0;
    if (!(FIELD(arg0, u8, 0xC56) & 2) && (FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) == 0)) {
        temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xC0));
        if (!(temp_f0 <= 0.0f)) {
            temp_f20 = 2.0f * (101.0f * FIELD(arg0, f32, 0xBC));
            func_003405D0(temp_f20 / temp_f0, &v3.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xC0));
            func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
            v2.x = FIELD(arg0, f32, 0x38) - (FIELD(arg0, f32, 0xD18) * 20.0f);
            v2.y = FIELD(arg0, f32, 0x3C);
            v2.z = FIELD(arg0, f32, 0x40) - (FIELD(arg0, f32, 0xD20) * 20.0f);
            v.x = v3.x - (FIELD(arg0, f32, 0xD18) * 20.0f);
            temp_f2 = v3.y;
            v.y = temp_f2;
            v.z = v3.z - (FIELD(arg0, f32, 0xD20) * 20.0f);
            if ((FIELD(arg0, u8, 0xBBB) == 1) && (temp_f2 < FIELD(arg0, f32, 0xD40))) {
                var_s0 = (s16)(1);
                FIELD(&v3.x, f32, 0) = FIELD(arg0, f32, 0x38);
                FIELD(&v3.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
                FIELD(&v3.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
                v3.y -= temp_f20;
            } else {
                if (func_005494C0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v3.x, (f32 *)(frame + 0x70), (f32 *)(frame + 0x60), -1, 0, (s32 *)(frame + 0x8C)) != 0) {
                    if ((FIELD(frame, s32, 0x8C) & 1) && (FIELD(frame, s32, 0x8C) & 0x100000)) {
                        func_003405D0(-temp_f20, &v3.x, (const f32 *)(frame + 0x60));
                        func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
                        goto block_15;
                    }
                    goto block_11;
                }
block_11:
                if ((func_005494C0(&v.x, &v2.x, (f32 *)(frame + 0x70), (f32 *)(frame + 0x60), -1, 0, (s32 *)(frame + 0x8C)) != 0) && (FIELD(frame, s32, 0x8C) & 1) && (FIELD(frame, s32, 0x8C) & 0x100000)) {
                    func_003405D0(temp_f20, &v3.x, (const f32 *)(frame + 0x60));
                    func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
block_15:
                    var_s0 = 1;
                }
            }
            if (var_s0 != 0) {
                temp_a0 = (s16)((((s16)(func_0062C0E0(arg0, &v3.x))) - FIELD(arg0, s16, 0x92)));
                var_at = temp_a0 < -0x3FFF;
                if (temp_a0 >= -0x1000) {
                    if (temp_a0 < 0x1001) {
                        var_v1 = FIELD(arg0, s16, 0x92) + func_006034E0((s16)temp_a0, FIELD(arg0, s16, 0xBF6));
                        goto block_28;
                    }
                    var_at = temp_a0 < -0x3FFF;
                    goto block_21;
                }
block_21:
                var_at_2 = temp_a0 < 0x1001;
                if (var_at == 0) {
                    if (temp_a0 < -0x1000) {
                        var_v1 = FIELD(arg0, s16, 0x92) + func_006034E0((s16)((s16)((temp_a0 + 0x2000))), FIELD(arg0, s16, 0xBF6));
                        goto block_28;
                    }
                    var_at_2 = temp_a0 < 0x1001;
                    goto block_25;
                }
block_25:
                if ((var_at_2 == 0) && (temp_a0 < 0x4000)) {
                    var_v1 = FIELD(arg0, s16, 0x92) + func_006034E0((s16)((s16)((temp_a0 - 0x2000))), FIELD(arg0, s16, 0xBF6));
block_28:
                    FIELD(arg0, s16, 0x92) = var_v1;
                }
            }
        }
    }
}


s32 func_0062ABA0(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 frame[0x170];
    Vec3 *temp_s0;
    Vec3 *temp_s6;
    f32 *temp_s0_2;
    f32 *temp_s1_2;
    f32 temp_f0;
    f32 var_f20;
    u128 *var_a0;
    u128 *var_a0_2;
    s32 temp_s1;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_fp;
    s64 temp_v1;
    s64 var_s2;
    s64 var_s7;
    s64 var_v0;
    s64 var_v0_3;
    s64 var_v1_4;
    s8 *var_v1_3;
    u8 *var_a1;
    u8 *var_a1_2;

    u8 *temp_v0;

    var_v1 = 3;
    var_a1 = D_006DE730;
    var_a0 = (u128 *)(frame + 0x110);
    do {
        var_v1 -= 1;
        *var_a0 = FIELD(var_a1, u128, 0);
        var_a1 += 0x10;
        var_a0 = (u128 *)((u8 *)var_a0 + 0x10);
    } while (var_v1 > 0);
    var_a0_2 = (u128 *)(frame + 0xE0);
    var_a1_2 = D_006DE760;
    var_v1_2 = 3;
    do {
        var_v1_2 -= 1;
        *var_a0_2 = FIELD(var_a1_2, u128, 0);
        var_a1_2 += 0x10;
        var_a0_2 = (u128 *)((u8 *)var_a0_2 + 0x10);
    } while (var_v1_2 > 0);
    var_v1_3 = (s8 *)(frame + 0x140);
    var_v0_2 = 0xC;
    if (var_v1_3 != NULL) {
        do {
            *var_v1_3 = 0;
            var_v0_2 -= 1;
            var_v1_3 += 1;
        } while (var_v0_2 != 0);
    }
    var_s7 = -1;
    var_s2 = 0;
    var_f20 = (f32)0x2710;
    var_v1_4 = (s64)0 << 0x38;
    do {
        temp_s1 = (var_v1_4 >> 0x38) * 0xC;
        temp_s0 = (Vec3 *)(temp_s1 + (s32)frame + 0x110);
        func_003404F0((f32 *)temp_s0, (const f32 *)temp_s0, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        temp_s6 = (Vec3 *)(temp_s1 + (s32)frame + 0xE0);
        func_003404F0((f32 *)temp_s6, (const f32 *)temp_s6, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        temp_s1_2 = (f32 *)(temp_s1 + (s32)frame + 0xB0);
        if (func_005494C0(&temp_s6->x, &temp_s0->x, temp_s1_2, (f32 *)(frame + 0x160), -1, 0, (s32 *)(frame + 0x16C)) != 0) {
            var_v0_3 = var_s2 + 1;
            if (FIELD(frame, s32, 0x16C) & 1) {
                if (FIELD(frame, s32, 0x16C) & 0x100000) {
                    temp_f0 = func_001916E0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), temp_s1_2);
                    if (temp_f0 < var_f20) {
                        var_f20 = temp_f0;
                        var_s7 = (s8)(var_s2);
                        FIELD((frame + 0x150), s64, 0) = (s64)FIELD((frame + 0x160), s64, 0);
                        FIELD((frame + 0x150), f32, 8) = (f32)FIELD((frame + 0x160), f32, 8);
                    }
                }
                goto block_12;
            }
        } else {
block_12:
            var_v0_3 = var_s2 + 1;
        }
        var_s2 = (s8)(var_v0_3);
        var_v1_4 = (s64)var_s2 << 0x38;
    } while (var_s2 < 4);
    temp_v1 = (s8)(var_s7);
    var_v0 = 0;
    if (temp_v1 >= 0) {
        temp_v0 = (u8 *)((temp_v1 * 0xC) + (s32)frame);
        temp_s0_2 = (f32 *)((u8 *)temp_v0 + 0xB0);
        temp_fp = (s16)((((s16)(func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), temp_s0_2))) - FIELD(arg0, s16, 0x92)));
        if (arg1 != NULL) {
            FIELD(arg1, f32, 0) = (f32)FIELD((frame + 0x150), s32, 0);
            FIELD(arg1, f32, 4) = (f32)FIELD((frame + 0x150), f32, 4);
            FIELD(arg1, f32, 8) = (f32)FIELD((frame + 0x150), f32, 8);
        }
        if (arg2 != NULL) {
            FIELD(arg2, f32, 0) = (f32)FIELD(temp_v0, f32, 0xB0);
            FIELD(arg2, f32, 4) = (f32)FIELD(temp_s0_2, f32, 4);
            FIELD(arg2, f32, 8) = (f32)FIELD(temp_s0_2, f32, 8);
        }
        var_v0 = temp_fp;
    }
    return var_v0;
}


void func_0062AE20(u8 *arg0) {
    u8 frame[0x90];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 var_f0;

    s64 var_v1;

    FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0071F7F0, s64, 0);
    FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0071F7F0, f32, 8);
    if ((D_00306590.unk1A == 0x1E) && (FIELD((F2_D_00760669 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) != 1) && (FIELD(arg0, u8, 0xBBD) != 1)) {
        if (FIELD(arg0, u8, 0xBBB) != 0) {
            FIELD(arg0, s16, 0x90) = 0;
            return;
        }
        func_00191590((f32 *)(frame + 0x40), (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
        func_003404F0((f32 *)(frame + 0x50), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        FIELD(frame, Vec3, 0x50).y = func_005E5B40((f32 *)(frame + 0x50), (frame + 0x8F), 0xFF);
        if (FIELD(frame, u8, 0x8F) != 0xFF) {
            temp_f0 = func_00191A70(FIELD(frame, Vec3, 0x50).y - FIELD(arg0, f32, 0x3C));
            if (!(temp_f0 <= 2.0f) && (temp_f0 < 99.0f)) {
                FIELD(&v2.x, s64, 0) = (s64)FIELD((frame + 0x50), s64, 0);
                FIELD(&v2.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x50).z;
                v3.x = FIELD(arg0, f32, 0x38);
                v3.y = FIELD(arg0, f32, 0x170);
                v3.z = FIELD(arg0, f32, 0x40);
                v.x = v2.x;
                v.y = v3.y;
                v.z = v2.z;
                temp_f20 = func_001916E0(&v3.x, &v.x);
                var_f0 = func_001916E0(&v3.x, &v2.x);
                if (var_f0 == 0.0f) {
                    var_f0 = D_00239CE4;
                }
                temp_f0_2 = func_00191AD0(temp_f20 / var_f0);
                if (v3.y <= v2.y) {
                    var_v1 = -((s16)((((s16)((s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C)))) & 0xFFFF)));
                } else {
                    var_v1 = (s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C));
                }
                FIELD(arg0, s16, 0x90) = (s16)var_v1;
            } else {
                FIELD(arg0, s16, 0x90) = 0;
            }
        }
    }
}


void func_0062B090(Thing *arg0) {
    s16 temp_v1;

    if (FIELD((F2_D_00760669 + (arg0->set * 0x60)), u8, 0) != 0) {
        if (arg0->act[0] == 1) {
            if (arg0->act[1] != 9) {
                if (arg0->act[1] == 0xA) {
                    return;
                }
                goto block_5;
            }
        } else {
block_5:
            arg0->visible = 0;
            arg0->unk32 = 0xFF;
            if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (temp_v1 = arg0->unk12 - 1, arg0->unk12 = temp_v1, (((s16)(temp_v1)) < 0))) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    func_006290E0((u8 *) arg0, 1, 0xA);
                    return;
                }
                arg0->unk12 = (s16)(0xB4 / (s32)D_0023BF7C);
            }
        }
    }
}


s32 func_0062B380(u8 *arg0, s32 arg1, s32 arg2) {
    u8 frame[0x70];
    s64 temp_s0;
    s64 var_v0;

    u8 temp_v1;

    FIELD((frame + 0x60), s64, 0) = (s64)FIELD(D_006DE7B0, s64, 0);
    FIELD((frame + 0x60), f32, 8) = (f32)FIELD(D_006DE7B0, f32, 8);
    func_003405D0(FIELD(arg0, f32, 0xBC), (f32 *)(frame + 0x60), (const f32 *)(frame + 0x60));
    temp_s0 = (s8)(arg2);
    if (temp_s0 == 0) {
        var_v0 = (s64)(((s16)(arg1)) + 0x4000) << 0x30;
    } else {
        var_v0 = (s64)(((s16)(arg1)) - 0x4000) << 0x30;
    }
    func_00191590((f32 *)(frame + 0x60), (F2_D_0024928C * (f32)(((s16)((var_v0 >> 0x30))) & 0xFFFF)) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) (frame + 0x60)), (const f32 *)((Vec3 *) (frame + 0x60)), (const f32 *)((Vec3 *) (arg0 + 0x38)));
    if (func_005494C0((f32 *) (arg0 + 0x38), (const f32 *)(frame + 0x60), (f32 *)(frame + 0x50), (f32 *)(frame + 0x40), 0x20FFFF, 0, (s32 *)(frame + 0x6C)) != 0) {
        temp_v1 = FIELD(arg0, u8, 9);
        if ((s32)temp_v1 >= 4) {
            if ((s32)temp_v1 < 9) {
                func_006290E0(arg0, 1, 8);
            } else {
                goto block_8;
            }
        } else {
block_8:
            func_006290E0(arg0, 1, 3);
            FIELD(arg0, s8, 0xB) = (s8)(temp_s0 ^ 1);
        }
        return 1;
    }
    return 0;
}


s32 func_0062B4F0(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3) {
    u8 frame[0xE0];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    s64 temp_s2;
    s64 var_s3;
    u8 temp_v1;

    u8 temp_v1_2;

    FIELD(&v2.x, s64, 0) = (s64)FIELD(D_006DE7C0, s64, 0);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(D_006DE7C0, f32, 8);
    func_003405D0(FIELD(arg0, f32, 0xBC), &v2.x, &v2.x);
    temp_s2 = (s8)(arg2);
    switch (temp_s2) {
    case 0:
        var_s3 = (s16)((((s16)(arg1)) + 0x4000));
        break;
    case 1:
        var_s3 = (s16)((((s16)(arg1)) - 0x4000));
        break;
    case 2:
        var_s3 = (s16)((((s16)(arg1)) + 0x4000));
        break;
    case 3:
        var_s3 = (s16)((((s16)(arg1)) - 0x4000));
        break;
    }
    func_00191590(&v2.x, (F2_D_0024928C * (f32)(((s16)(var_s3)) & 0xFFFF)) / 65536.0f);
    func_00191C20((f32 *) (arg0 + 0xD30), (f32 *)(frame + 0x60));
    func_00191410(&v2.x, (const f32 *)(frame + 0x60));
    func_003404F0((f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((Vec3 *) (arg0 + 0x38)));
    if (v2.y < FIELD(arg0, f32, 0xD40)) {
        temp_v1 = FIELD(arg0, u8, 9);
        if ((s32)temp_v1 >= 4) {
            if ((s32)temp_v1 < 8) {
                func_006290E0(arg0, 1, 8);
            } else {
                goto block_15;
            }
        } else {
block_15:
            func_006290E0(arg0, 1, 3);
            FIELD(arg0, s8, 0xB) = (s8)((temp_s2 & 1) ^ 1);
        }
        return 1;
    }
    if (temp_s2 < 2) {
        v2.x += FIELD(arg0, f32, 0xD18) * (150.0f * FIELD(arg0, f32, 0xB4));
        v2.z += FIELD(arg0, f32, 0xD20) * (150.0f * FIELD(arg0, f32, 0xBC));
        FIELD(&v.x, s64, 0) = (s64)FIELD(&v2.x, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(&v2.x, f32, 8);
        v.x -= FIELD(arg3, f32, 0) * (150.0f * FIELD(arg0, f32, 0xB4));
        v.z -= FIELD(arg3, f32, 8) * (150.0f * FIELD(arg0, f32, 0xBC));
    } else {
        temp_f0 = v2.x - (FIELD(arg0, f32, 0xD18) * (150.0f * FIELD(arg0, f32, 0xB4)));
        v2.x = temp_f0;
        v2.z -= FIELD(arg0, f32, 0xD20) * (150.0f * FIELD(arg0, f32, 0xBC));
        FIELD(&v.x, s64, 0) = (s64)FIELD(&v2.x, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(&v2.x, f32, 8);
        v2.x = temp_f0 + (FIELD(arg3, f32, 0) * (150.0f * FIELD(arg0, f32, 0xB4)));
        v2.z += FIELD(arg3, f32, 8) * (150.0f * FIELD(arg0, f32, 0xBC));
    }
    if (func_005494C0(&v2.x, &v.x, (f32 *)(frame + 0xB0), (f32 *)(frame + 0xA0), -1, 0, (s32 *)(frame + 0xDC)) != 1) {
        temp_v1_2 = FIELD(arg0, u8, 9);
        if (((s32)temp_v1_2 >= 4) && ((s32)temp_v1_2 < 8)) {
            func_006290E0(arg0, 1, 8);
        } else {
            func_006290E0(arg0, 1, 3);
            FIELD(arg0, s8, 0xB) = (s8)((temp_s2 & 1) ^ 1);
        }
        return 1;
    }
    return 0;
}


void func_0062B880(u8 *arg0) {
    u8 frame[0x50];
    Vec3 v;


    v.x = FIELD(arg0, f32, 0x38) - (100.0f * FIELD(arg0, f32, 0xD18));
    v.y = FIELD(arg0, f32, 0x3C) - FIELD(arg0, f32, 0xD1C);
    v.z = FIELD(arg0, f32, 0x40) - (100.0f * FIELD(arg0, f32, 0xD20));
    if ((func_005494C0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v.x, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30), -1, 0, (s32 *)(frame + 0x4C)) != 0) && (FIELD(frame, s32, 0x4C) & 1) && (FIELD(frame, s32, 0x4C) & 0x100000)) {
        func_003404F0((f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((u8 *)(u8 *)arg0 + 0xD18));
        FIELD(arg0, f32, 0x44) = (f32)FIELD(arg0, f32, 0x38);
        FIELD(arg0, f32, 0x48) = (f32)FIELD(arg0, f32, 0x3C);
        FIELD(arg0, f32, 0x4C) = (f32)FIELD(arg0, f32, 0x40);
    }
}


s32 F2_func_00630940(Thing *arg0) {
    if (FIELD((F2_D_00760669 + (arg0->set * 0x60)), u8, 0) != 0) {
        return 0;
    }
    return func_00604000(arg0, 0xFA);
}


void func_0062B9F0(u8 *arg0, f32 fparg0, f32 fparg1) {
    f32 var_f20;

    if ((s32)D_0023BF7C >= 0) {
        var_f20 = (f32)D_0023BF7C;
    } else {
        var_f20 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    FIELD(arg0, f32, 0xAC) = fparg1;
    FIELD(arg0, f32, 0xD0) = var_f20;
    FIELD(arg0, s16, 0xE) = (s16)(s32)((fparg1 + func_00341860((fparg1 * fparg1) + (2.0f * var_f20 * fparg0))) / var_f20);
}


void func_0062BAA0(Thing *arg0, s32 arg1) {
    f32 var_f12;

    f32 var_f13;

    var_f12 = 0.0f;
    var_f13 = 0.0f;
    if (arg0->unk520 != arg1) {
        if (arg0->unkBE8[0] != 0) {
            if (arg0->act[0] == 1) {
                switch (arg0->unk520) {
                case 0x10:
                case 0x11:
                case 0x15:
                    var_f13 = 20.0f;
                    break;
                default:
                    if (((u32)(arg0->unk520 - 0xA) < 5) || (arg0->unk520 == 0xF)) {
                        var_f13 = 0.0f;
                    } else if ((arg0->unk520 != 0x29) && (arg1 != 0x29) && (arg0->unk520 != 0x2A) && (arg1 != 0x2A) && (arg1 != 0x2C) && (arg1 != 0x2D) && (arg1 != 0x2E)) {
                        var_f13 = 10.0f;
                    }
                    break;
                }
            } else if ((arg0->act[0] == 2) && (arg1 == 0x13)) {
                var_f13 = 20.0f;
            }
        }
        if ((arg1 == 3) && (((arg0->unk520 >= 3) && (arg0->unk520 < 6)) || ((u32)(arg0->unk520 - 0x1E) < 2) || (arg0->unk520 == 0x12))) {
            var_f12 = 68.0f;
        } else if (arg1 == 0x1A) {
            var_f12 = arg0->unkC40;
            arg0->unkC40 = 0.0f;
        }
        func_00578150(arg0, (s16)((s16)(arg1)), var_f12, var_f13);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void func_0062BC30(Thing *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->act[0];
    if (temp_v1 == 4) {
        func_00578150(arg0, 0x27, 0.0f, 0.0f);
    } else if (temp_v1 == 5) {
        func_00578150(arg0, 0, 0.0f, 0.0f);
    } else {
        func_00578150(arg0, (s16)((s16)(arg0->act[3])), 0.0f, 0.0f);
    }
    func_0055C4E0(arg0);
}


void func_0062BD10(Thing *arg0, s32 arg1) {
    switch (((s8)(arg1))) {
    case 2:
    case 6:
        func_0062BAA0(arg0, 8);
        break;
    case 7:
        func_0062BAA0(arg0, 9);
        break;
    default:
        func_0062BAA0(arg0, 0);
        break;
    }
    func_0055C4E0(arg0);
}


void func_0062BDC0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xA:
        arg0->act[2]++;
        func_0062BAA0(arg0, 6);
        break;
    case 0xB:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] = 0;
        }
        break;
    }
}


s32 func_0062C0E0(u8 *arg0, f32 *arg1) {
    u8 frame[0xB0];
    f32 *var_a0;

    s32 var_v1;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x90);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    FIELD((frame + 0x80), s64, 0) = (s64)FIELD(D_006DE7E0, s64, 0);
    FIELD((frame + 0x80), s32, 8) = (s32)FIELD(D_006DE7E0, s32, 8);
    switch (FIELD(arg0, u8, 0xBBB)) {
    case 0:
        return (s32)float_bits(bits_float(func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), arg1)));
    case 1:
        func_00577D80((const f32 *)((u8 *)(u8 *)arg0 + 0xD18), (const f32 *)(frame + 0x80), (f32 *)(frame + 0x30));
        func_00191C20((f32 *)(frame + 0x30), (f32 *)(frame + 0x40));
        func_00340410((f32 *)(frame + 0xA0), arg1, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        func_00191410((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x40));
        return (s32)float_bits(bits_float(func_00346C50((const f32 *)(frame + 0x90), (const f32 *)(frame + 0xA0))));
    default:
        return FIELD(D_006DE7E0, s32, 8);
    }
}


void F2_func_00631CE0(DrawObjFull *arg0) {
    if ((arg0->type == 0) && (arg0->kind == D_0048BF60.unk1D) && (D_006E5940[(u16)arg0->unkCA8].flags & 8) && (arg0->unkFB0[0xA] != 0)) {
        func_0064C620(arg0, 6);
        arg0->unkFB0[0xA] = 0;
    }
}


s32 F2_func_006333B0(DrawObjFull *arg0) {
    arg0->unkBA0 &= ~0x68;
    arg0->unkBA0 |= 8;
    arg0->act[0] = 1;
    arg0->act[1] = 0x60;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_00635920(arg0);
    func_0064C620(arg0, 1);
    return 0;
}


void F2_func_00636B90(s32 *arg0) {
    DrawObjFull *temp_a0;
    s32 temp_a2;
    s32 var_s0;
    s32 var_v1;
    u8 *temp_a1;

    u8 *temp_v1;

    F2_D_0024AFC8 = *arg0;
    func_0018D630((s8 *) D_00489C10, (s8 *) ((u8 *)arg0 + 4), F2_D_0024AFC8 << 5);
    var_s0 = 0;
loop_7:
    temp_a2 = var_s0 & 0xFF;
    if ((u32)(var_s0 & 0xFF) < (u32)D_0023BE14) {
        temp_a0 = &D_00476DD0[temp_a2];
        var_v1 = var_s0 + 1;
        if (temp_a0->active != 0) {
            temp_a1 = (u8 *)(u8 *)&D_0048AC10 + (temp_a2 * 3);
            if ((FIELD(temp_a1, u8, 0x280) == 0) && !(temp_a0->unkBA0 & 0x1F0)) {
                temp_v1 = D_00489C10 + (FIELD(temp_a1, u8, 0x282) << 5);
                temp_a0->unk38[0] = (f32)FIELD(temp_v1, s32, 0);
                temp_a0->unk38[1] = (f32)FIELD(temp_v1, s32, 0x14);
                temp_a0->unk38[2] = (f32)FIELD(temp_v1, s32, 4);
                temp_a0->unk90 = 0;
                temp_a0->unk92 = (s16)FIELD(temp_v1, s32, 8);
                temp_a0->unk94 = 0;
                FIELD(temp_a1, u8, 0x280) = 1;
                temp_a0->unkBA4 |= 1;
                func_00635950(temp_a0);
            }
            var_v1 = var_s0 + 1;
        }
        var_s0 = var_v1 & 0xFF;
        goto loop_7;
    }
}


s32 F2_func_00638E50(u8 *arg0) {
    if (FIELD(arg0, u8, 8) != 2) {
        return 0;
    }
    switch (FIELD(arg0, u8, 9)) {
    case 1:
    case 0x32:
        return 1;
    case 2:
        if (D_006E5940[FIELD(arg0, u16, 0xCB8)].flags & 8) {
            return 1;
        }
        return 0;
    }
}


void F2_func_00638EE0(DrawObjFull *arg0) {
    if ((D_0048BF60.unk28 == 0) && (((s32)D_0048BF60.timeF % 30) == 0) && (arg0->kind == D_0048BF60.unk1D) && (func_006332D0(arg0) != 0)) {
        func_0064C620(arg0, 2);
    }
}


void F2_func_00639CF0(u8 *arg0, u8 *arg1, u8 *arg2, f32 fparg0, f32 fparg1) {
    Vec3 v;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;

    f32 var_f12;

    if (fparg1 == 0.0f) {
        var_f12 = 1.0f;
    } else {
        var_f12 = fparg0 / fparg1;
    }
    temp_f20 = func_001A42E0(var_f12, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    v.x = FIELD(arg2, f32, 0) - FIELD(arg1, f32, 0);
    v.y = FIELD(arg2, f32, 4) - FIELD(arg1, f32, 4);
    v.z = FIELD(arg2, f32, 8) - FIELD(arg1, f32, 8);
    temp_f20_2 = temp_f20 * func_00191A70(func_00191690(&v.x));
    func_00191750(&v.x);
    temp_f0 = v.x * temp_f20_2;
    v.x = temp_f0;
    v.y *= temp_f20_2;
    v.z *= temp_f20_2;
    FIELD(arg0, f32, 0) = (f32)(FIELD(arg1, f32, 0) + temp_f0);
    FIELD(arg0, f32, 4) = (f32)(FIELD(arg1, f32, 4) + v.y);
    FIELD(arg0, f32, 8) = (f32)(FIELD(arg1, f32, 8) + v.z);
}


f32 F2_func_0063BCD0(u8 *arg0) {
    f32 var_f0;
    f32 var_f1;
    s32 temp_v0_2;

    u32 temp_v0;

    temp_v0 = D_006E6C70[FIELD(arg0, u8, 0xBB0)];
    if ((s32)temp_v0 >= 0) {
        var_f1 = (f32)temp_v0;
    } else {
        var_f1 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
    }
    temp_v0_2 = FIELD(arg0, s32, 0xBC4);
    if (temp_v0_2 >= 0) {
        var_f0 = (f32)temp_v0_2;
    } else {
        var_f0 = 2.0f * (f32)(((u32)temp_v0_2 >> 1) | (temp_v0_2 & 1));
    }
    return 100.0f * (var_f0 / var_f1);
}


s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0) {
    f32 temp_f20;
    f32 var_f0;
    f32 var_f20;
    s32 temp_v1;
    s32 var_s0;

    u32 var_s1;

    var_s0 = 0;
    if (fparg0 == 0.0f) {
        return 0;
    }
    temp_f20 = fparg0 + arg0->unkBB0;
    if (func_005C14C0(arg0, 0x1A3) != 0) {
        var_f0 = 5.0f;
    } else {
        var_f0 = 0.0f;
    }
    var_f20 = temp_f20 + var_f0;
    if (!(var_f20 < 100.0f)) {
        var_f20 = 100.0f;
    }
    var_s1 = 0;
    if (var_f20 < 0.0f) {
        var_f20 = 0.0f;
    }
    do {
        temp_v1 = arg0->unkBA4;
        if (!(temp_v1 & 0x800)) {
            if (!((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < var_f20)) {
            } else {
                goto block_13;
            }
        } else {
            arg0->unkBA4 = temp_v1 & ~0x800;
block_13:
            var_s0 = (var_s0 | ((1 << var_s1) & 0xFF)) & 0xFF;
        }
        var_s1 += 1;
    } while (var_s1 < 8);
    return var_s0;
}


f32 F2_func_0063C390(DrawObjFull *arg0, u8 *arg1) {
    f32 var_f12;
    f32 var_f20;
    s32 temp_a0;
    u8 temp_a0_2;

    u8 temp_v1;

    if (func_001AF500() == 1) {
        temp_v1 = FIELD(arg0, u8, 0xBD3);
        temp_a0 = temp_v1 & 1;
        if (temp_a0 != 0) {
            var_f20 = 2.0f;
        } else {
            var_f20 = 1.0f;
        }
        FIELD(arg0, u8, 0xBD3) = (u8)((s32)temp_v1 >> 1);
        FIELD(arg0, u8, 0xBD3) = (u8)(FIELD(arg0, u8, 0xBD3) | (((temp_a0 & 0xFF) << 7) & 0xFF));
        if (FIELD(((u8 *)F2_D_00726F9C + (FIELD(arg1, u8, 0xD) * 0x44)), f32, 0) < 1.0f) {
            var_f20 = 1.0f;
        }
    } else {
        temp_a0_2 = FIELD(arg1, u8, 0xD);
        if ((s32)temp_a0_2 >= 0x64) {
            var_f12 = 0.0f;
        } else {
            var_f12 = FIELD(((u8 *)F2_D_00726F9C + (temp_a0_2 * 0x44)), f32, 0);
        }
        if (F2_func_0063C250(arg0, var_f12) & 0xFF & 1) {
            var_f20 = 2.0f;
        } else {
            var_f20 = 1.0f;
        }
    }
    if (func_001AF540(arg0) == 1) {
        if (!(var_f20 <= 1.0f)) {
            func_001B9060(8);
        }
    }
    return var_f20;
}


s32 F2_func_0063D680(DrawObjFull *arg0) {
    if (func_005C0F30(arg0, 7) != 0) {
        return 1;
    }
    arg0->unk54F = 0x3F;
    arg0->act[0] = 1;
    arg0->act[1] = 0xB8;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_00635920(arg0);
    return 0;
}


s32 F2_func_0063DF50(u8 *arg0) {
    return *D_003967D6[FIELD(arg0, u8, 0xC8C)] == 0x13;
}


s32 F2_func_0063DF80(u8 *arg0) {
    Vec3 v;

    v.x = FIELD(arg0, f32, 0xABC);
    v.y = FIELD(arg0, f32, 0x3C);
    v.z = FIELD(arg0, f32, 0xAC4);
    switch (((s32)((FIELD(arg0, s16, 0x92) + 0x2000) & 0xC000) >> 0xE)) {
    case 0:
        v.z += 100.0f;
        break;
    case 1:
        v.x += 100.0f;
        break;
    case 2:
        v.z -= 100.0f;
        break;
    case 3:
        v.x -= 100.0f;
        break;
    }
    return func_0067DA50((s8 *)((u8 *)(u8 *)arg0 + 0xCC0), &v.x) != 0;
}


void F2_func_0063E070(u8 *arg0, s32 arg1) {
    if (D_00306590.unk1A == 0x14) {
        if (arg1 != 0) {
            return;
        }
        FIELD(arg0, s32, 0xBB8) = (s32)(FIELD(arg0, s32, 0xBB8) | 0x10000000);
        FIELD(arg0, s16, 0xC72) = (s16)((D_00306590.unkC == 0) ? 0x5460 : 0x2A30);
    }
}


Thing *F2_func_0063E0D0(s32 arg0) {
    DrawObjFull *var_v0;
    s32 temp_v0;
    u32 temp_a0_2;

    u8 temp_a0;

    temp_v0 = arg0 & 0xFF;
    if (temp_v0 == 0xFF) {
        return NULL;
    }
    temp_a0_2 = temp_v0 & 0x7F;
    if (temp_v0 & 0x80) {
        if (temp_a0_2 < 8) {
            var_v0 = &D_00476DD0[temp_a0_2];
        } else {
            var_v0 = func_00634C00(temp_a0_2 - 8);
        }
        return (Thing *) var_v0;
    }
    temp_a0 = FIELD((F2_D_00760631 + (temp_a0_2 * 0x60)), u8, 0);
    if (temp_a0 == 0xFF) {
        return NULL;
    }
    return &D_003FFCA0[temp_a0];
}


void F2_func_0063E180(u8 *arg0) {
    f32 temp_f1;
    f32 var_f2;
    s32 var_a0;

    u16 temp_v1;

    if ((func_001AF4D0() != 0) && (FIELD(arg0, u8, 2) == 0) && (FIELD(arg0, u8, 0xBB4) != 0)) {
        FIELD(arg0, s32, 0x138) = (s32)((f32)FIELD(arg0, s32, 0x138) * F2_D_00728430[D_0048BF60.unkBA & 3]);
        temp_v1 = FIELD(arg0, u16, 0x14E);
        if ((s32)temp_v1 >= 0) {
            var_f2 = (f32)temp_v1;
        } else {
            var_f2 = 2.0f * (f32)((temp_v1 >> 1) | (temp_v1 & 1));
        }
        temp_f1 = var_f2 * F2_D_00728430[D_0048BF60.unkBA & 3];
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_a0 = (s32)temp_f1;
        } else {
            var_a0 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        FIELD(arg0, u16, 0x14E) = (u16)var_a0;
    }
}


void F2_func_0063E350(u8 *arg0, u8 *arg1) {
    if (arg1 != NULL) {
        if (FIELD(arg1, s8, 0) == 0) {
            return;
        }
        if (arg0 != NULL) {
            FIELD(arg0, f32, 0) = (f32)FIELD(D_00395EA0, f32, 0);
            FIELD(arg0, f32, 4) = (f32)FIELD(D_00395EA0, f32, 4);
            FIELD(arg0, f32, 8) = (f32)FIELD(D_00395EA0, f32, 8);
            FIELD(arg0, f32, 0) = (f32)(FIELD(arg0, f32, 0) + (50.0f * (f32)FIELD(arg1, s8, 0x16)));
            FIELD(arg0, f32, 8) = (f32)(FIELD(arg0, f32, 8) + (50.0f * (f32)FIELD(arg1, s8, 0x17)));
            FIELD(arg0, f32, 0) = (f32)(FIELD(arg0, f32, 0) + (0.5f * (50.0f * (f32)FIELD(arg1, s8, 0x1D))));
            FIELD(arg0, f32, 8) = (f32)(FIELD(arg0, f32, 8) + (0.5f * (50.0f * (f32)FIELD(arg1, s8, 0x1F))));
        }
    }
}


s32 F2_func_0063E440(u8 *arg0, u8 *arg1) {
    Vec3 v3;
    Vec3 v2;

    Vec3 v;

    F2_func_0063E350((u8 *)&v3.x, arg0);
    v2.x = v3.x - FIELD(FIELD(arg0, u8 *, 0x2C), f32, 0x200);
    v2.y = v3.y - FIELD(FIELD(arg0, u8 *, 0x2C), f32, 0x204);
    v2.z = v3.z - FIELD(FIELD(arg0, u8 *, 0x2C), f32, 0x208);
    v2.y = 0.0f;
    if (func_00191690(&v2.x) < 1.0f) {
        return 1;
    }
    FIELD(&v.x, s64, 0) = (s64)FIELD(&v2.x, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(&v2.x, f32, 8);
    func_00191750(&v.x);
    v.x *= 51.0f;
    v.y *= 51.0f;
    v.z *= 51.0f;
    v.x -= v2.x;
    v.y -= v2.y;
    v.z -= v2.z;
    FIELD(arg1, f32, 0) = (f32)FIELD(&v.x, f32, 0);
    FIELD(arg1, f32, 4) = (f32)FIELD(&v.x, f32, 4);
    FIELD(arg1, f32, 8) = (f32)FIELD(&v.x, f32, 8);
    return 0;
}


s32 F2_func_0063E590(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    s32 var_v0;

    temp_f1 = FIELD(arg0, f32, 0);
    var_v0 = 0;
    if (!(temp_f1 <= 0.0f)) {
        var_v0 = 2;
    } else if (temp_f1 < 0.0f) {
        var_v0 = 8;
    }
    temp_f1_2 = FIELD(arg0, f32, 8);
    if (!(temp_f1_2 <= 0.0f)) {
        return var_v0 | 1;
    }
    if (temp_f1_2 < 0.0f) {
        var_v0 |= 4;
    }
    return var_v0;
}


s32 F2_func_0063E600(u8 *arg0, u8 *arg1) {
    u8 frame[0x30];

    FIELD((frame + 0x20), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x20), f32, 4) = (f32)FIELD(arg1, f32, 4);
    FIELD((frame + 0x20), f32, 8) = (f32)FIELD(arg1, f32, 8);
    func_00191750((f32 *)(frame + 0x20));
    return FIELD(arg0, u8, 0x2B) & F2_func_0063E590((frame + 0x20));
}


s32 F2_func_0063E650(u8 *arg0, u8 *arg1, f32 *arg2) {
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;

    f32 var_f22;

    F2_func_0063E350((u8 *)&v2.x, arg0);
    v3.x = FIELD(arg1, f32, 0) - v2.x;
    v3.y = FIELD(arg1, f32, 4) - v2.y;
    v3.y = 0.0f;
    v3.z = FIELD(arg1, f32, 8) - v2.z;
    if (func_00191A70(v3.x) < D_00239E88) {
        v3.x = F2_D_002492C0;
    }
    if (func_00191A70(v3.z) < D_00239E88) {
        v3.z = F2_D_002492C0;
    }
    FIELD(&v.x, s64, 0) = (s64)FIELD(&v3.x, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(&v3.x, f32, 8);
    temp_f21 = (50.0f * (f32)FIELD(arg0, s8, 0x1D)) / 2.0f;
    temp_f20 = (50.0f * (f32)FIELD(arg0, s8, 0x1F)) / 2.0f;
    if ((temp_f21 - func_00191A70(v.x)) < (temp_f20 - func_00191A70(v.z))) {
        v.z = 0.0f;
        var_f22 = temp_f21;
    } else {
        v.x = 0.0f;
        var_f22 = temp_f20;
    }
    if (FIELD(arg0, u8, 0x2B) & F2_func_0063E590((u8 *)&v.x)) {
        v.x *= -1.0f;
        v.y *= -1.0f;
        v.z *= -1.0f;
        if (FIELD(arg0, u8, 0x2B) & F2_func_0063E590((u8 *)&v.x)) {
            if (!(func_00191A70(v.x) <= func_00191A70(v.z))) {
                v.x = 0.0f;
                var_f22 = temp_f20;
                v.z = v3.z;
            } else {
                var_f22 = temp_f21;
                v.x = v3.x;
                v.z = 0.0f;
            }
            if (FIELD(arg0, u8, 0x2B) & F2_func_0063E590((u8 *)&v.x)) {
                v.x *= -1.0f;
                v.y *= -1.0f;
                v.z *= -1.0f;
                if (FIELD(arg0, u8, 0x2B) & F2_func_0063E590((u8 *)&v.x)) {
                    return 1;
                }
            }
            FIELD(arg2, f32, 0) = FIELD(&v.x, f32, 0);
            FIELD(arg2, f32, 4) = (f32)FIELD(&v.x, f32, 4);
            FIELD(arg2, f32, 8) = (f32)FIELD(&v.x, f32, 8);
            func_00191750(arg2);
            temp_f1 = 10.0f + (1.0f + var_f22);
            FIELD(arg2, f32, 0) *= temp_f1;
            FIELD(arg2, f32, 4) = (f32)(FIELD(arg2, f32, 4) * temp_f1);
            FIELD(arg2, f32, 8) = (f32)(FIELD(arg2, f32, 8) * temp_f1);
            FIELD(arg2, f32, 0) -= v.x;
            FIELD(arg2, f32, 4) = (f32)(FIELD(arg2, f32, 4) - v.y);
            FIELD(arg2, f32, 8) = (f32)(FIELD(arg2, f32, 8) - v.z);
            return 0;
        }
    }
    FIELD(arg2, f32, 0) = FIELD(&v.x, f32, 0);
    FIELD(arg2, f32, 4) = (f32)FIELD(&v.x, f32, 4);
    FIELD(arg2, f32, 8) = (f32)FIELD(&v.x, f32, 8);
    func_00191750(arg2);
    temp_f1 = 10.0f + (1.0f + var_f22);
    FIELD(arg2, f32, 0) *= temp_f1;
    FIELD(arg2, f32, 4) = (f32)(FIELD(arg2, f32, 4) * temp_f1);
    FIELD(arg2, f32, 8) = (f32)(FIELD(arg2, f32, 8) * temp_f1);
    FIELD(arg2, f32, 0) -= v.x;
    FIELD(arg2, f32, 4) = (f32)(FIELD(arg2, f32, 4) - v.y);
    FIELD(arg2, f32, 8) = (f32)(FIELD(arg2, f32, 8) - v.z);
    return 0;
}


s32 F2_func_0063E970(u8 *arg0) {
    Vec3 v;

    u8 *temp_v0;

    if (FIELD(arg0, s32, 0xBB8) & 0x01000000) {
        return 0;
    }
    if (FIELD(arg0, u16, 0x546) & 1) {
        return 0;
    }
    temp_v0 = F2_func_0063E290(arg0);
    if (temp_v0 == NULL) {
        return 0;
    }
    if (FIELD(temp_v0, s8, 0) == 0) {
        return 0;
    }
    if (FIELD(temp_v0, s32, 0x2C) == 0) {
        return 0;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (F2_func_0063E440(temp_v0, (u8 *)&v.x) == 0) {
        if (F2_func_0063E600(temp_v0, (u8 *)&v.x) == 0) {
            FIELD(arg0, f32, 0x38) += v.x;
            FIELD(arg0, f32, 0x3C) += v.y;
            FIELD(arg0, f32, 0x40) += v.z;
            return 1;
        }
        if (F2_func_0063E650(temp_v0, (u8 *)(u8 *)arg0 + 0x38, &v.x) == 0) {
            FIELD(arg0, f32, 0x38) += v.x;
            FIELD(arg0, f32, 0x3C) += v.y;
            FIELD(arg0, f32, 0x40) += v.z;
            return 1;
        }
        return 0;
    }
    if (F2_func_0063E650(temp_v0, (u8 *)(u8 *)arg0 + 0x38, &v.x) == 0) {
        FIELD(arg0, f32, 0x38) += v.x;
        FIELD(arg0, f32, 0x3C) += v.y;
        FIELD(arg0, f32, 0x40) += v.z;
        return 1;
    }
    return 0;
}


void F2_func_006441B0(DrawObjFull *arg0) {
    Vec3 v;
    f32 temp_f20;
    f32 var_f13;

    u8 temp_a0;

    arg0->unk54A |= 0xD;
    arg0->unkBA4 |= 0x40;
    arg0->unk31[1] = 0xFF;
    arg0->unkBA0 |= 0x800;
    if (func_00635970(arg0) != 0) {
        if (arg0->act[2] >= 0x14) {
            arg0->act[2] = 0x14;
        } else {
            arg0->act[2] = 0;
        }
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->unk54F = 0xD;
        arg0->unkD10[0] = 0;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->unkC34[0] = arg0->unkABC[0];
        arg0->unkC34[2] = arg0->unkABC[2];
        arg0->unkC34[1] = arg0->unk38[1];
        arg0->unkC4C = (s16)arg0->unkAC8;
        if (func_001916E0(arg0->unkC34, arg0->unk38) <= 40.0f) {
            arg0->act[2] = 1;
            return;
        }
        func_0063C1B0(arg0, 0);
        break;
    default:
        if (func_0063C1B0(arg0, 0) != 0) {
            arg0->act[2] = 1;
        }
        break;
    case 1:
        arg0->act[2] = 0xA;
    case 0xA:
        arg0->act[2] += 1;
        arg0->unk54F = 0xD;
        arg0->unkBA8 = 1.0f;
        func_0055C520((Thing *) arg0);
        if (arg0->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(arg0, 0x204A, 0.0f, var_f13);
        arg0->unkC40[0] = arg0->unk38[0];
        arg0->unkC40[1] = arg0->unk38[1];
        arg0->unkC40[2] = arg0->unk38[2];
        arg0->unkC4E = arg0->unk92;
        arg0->unk12 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
        func_00191F90(0.0f, 20.0f, &v.x, (FlBone *) arg0->model->unk824);
        func_00191590(&v.x, (D_00239D30 * (f32)(u16)arg0->unkC4C) / 65536.0f);
        vec_add(arg0->unkC34, (f32 *)&v);
        if (func_001AF540(arg0) == 1) {
            func_0034B7D0(0xF, 0, 0);
        }
        break;
    case 0xB:
        if (arg0->unk12 != 0) {
            arg0->unk12--;
            temp_f20 = (f32)((D_00306590.unkC == 0) ? 0x14 : 0xA);
            func_00634420(arg0->unk38, arg0->unkC40, arg0->unkC34, temp_f20 - (f32)arg0->unk12, temp_f20);
            func_00634580(&arg0->unk92, &arg0->unkC4E, &arg0->unkC4C, temp_f20 - (f32)arg0->unk12, temp_f20);
            NO_STEP(arg0);
            if (arg0->unk12 == 0) {
                arg0->unk38[0] = arg0->unkC34[0];
                arg0->unk38[1] = arg0->unkC34[1];
                arg0->unk38[2] = arg0->unkC34[2];
                arg0->unk92 = arg0->unkC4C;
            }
        }
        if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 0xC:
        arg0->act[2] = 0x14;
        arg0->unk92 += 0x4000;
        func_0064C620(arg0, 1);
    case 0x14:
        arg0->act[2] += 1;
        arg0->unk54F = 0xD;
        arg0->unkBA8 = 1.0f;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2025, 0.0f, 0.0f);
        func_0055C4E0((Thing *) arg0);
        break;
    case 0x15:
        func_0055C030((Thing *) arg0, arg0->unkBA8);
        break;
    case 0x1E:
        arg0->act[2] = temp_a0 + 1;
        arg0->unk54F = 9;
        break;
    case 0x1F:
        if (func_001AF510() == 1) {
            if (arg0->kind == D_0048BF60.unk1D) {
                goto block_39;
            }
        } else {
block_39:
            if (func_005C3C70(arg0) != 0) {
                arg0->act[2] += 1;
                arg0->unk54F = 0xD;
                func_0064C620(arg0, 1);
            }
        }
        break;
    case 0x20:
        arg0->act[2] = temp_a0 + 1;
        func_005A4490(arg0, 0x2025, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
        break;
    case 0x21:
        func_0055C030((Thing *) arg0, arg0->unkBA8);
        break;
    }
}


void F2_func_00644680(DrawObjFull *arg0) {
    arg0->unk54A |= 0xD;
    arg0->unkBA4 |= 0x40;
    arg0->unk31[1] = 0xFF;
    arg0->unkBA0 |= 0x800;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk54F = 0xD;
        arg0->unkD10[0] = 0;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->unkBA0 |= 0x04000000;
    case 1:
        arg0->act[2] += 1;
        arg0->unkBA8 = 1.0f;
        func_0055C520((Thing *) arg0);
        func_005A4490(arg0, 0x204B, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
        arg0->unkC40[0] = arg0->unk4E4[0];
        break;
    case 2:
        func_0055C030((Thing *) arg0, arg0->unkBA8);
        arg0->unkC40[0] += arg0->unk4E4[0];
        if (!(func_00191A70(arg0->unkC40[0]) < 120.0f)) {
            arg0->act[2] += 1;
            func_0055C520((Thing *) arg0);
            func_005A4490(arg0, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) == 1) {
            func_00589A70(arg0);
            arg0->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (func_001AF540(arg0) == 1) {
            arg0->unkFAA = 0;
            arg0->unkFA8 = 0;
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
        break;
    }
}


void F2_func_00646710(DrawObjFull *arg0) {
    u8 frame[0x70];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_v0;
    u32 temp_v0_2;
    u32 temp_v0_3;
    u8 *temp_s0;
    s32 temp_a1;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    u8 *temp_v1_6;

    arg0->unk54A |= 0xD;
    arg0->unkBA4 |= 0x10000;
    arg0->unk31[1] = 0xFF;
    arg0->unk54A |= 0x4000;
    temp_s0 = &arg0->model->unk0[0x820];
    if (arg0->unkAB9 == 0x31) {
        arg0->unkBA4 |= 0x04000000;
    }
    if (func_00635970(arg0) != 0) {
        arg0->act[3] = 0;
    }
    temp_a1 = arg0->act[3];
    if (temp_a1 != 2) {
        if (temp_a1 != 1) {
            if (temp_a1 != 0) {
                return;
            }
            arg0->act[2] = 0;
            func_0062E0F0(arg0);
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            arg0->unkBA8 = 1.0f;
            arg0->unk520 = 0;
            arg0->unk92 = (s16) arg0->unkAC8;
            func_00633CB0(arg0, 0U, (D_00306590.unkC == 0) ? 0x1E : 0xF);
            if (arg0->kind == D_0048BF60.unk1D) {
                FIELD(frame, f32, 0x60) = 0.0f;
                FIELD(frame, f32, 0x64) = 0.0f;
                FIELD(frame, f32, 0x68) = arg0->unkACC;
                func_00191590((f32 *)(frame + 0x60), (D_00239D30 * (f32) (u16) arg0->unk92) / 65536.0f);
                arg0->unk38[0] += FIELD(frame, f32, 0x60);
                arg0->unk38[1] += FIELD(frame, f32, 0x64);
                arg0->unk38[2] += FIELD(frame, f32, 0x68);
                arg0->unk44[0] = arg0->unk38[0];
                arg0->unk44[1] = arg0->unk38[1];
                arg0->unk44[2] = arg0->unk38[2];
            }
            arg0->unkC40[2] = arg0->unkACC;
            if (arg0->act[1] != 0x68) {
                arg0->unk54F = 0x44;
                func_0063A5F0(arg0);
                arg0->act[3] = 2;
                arg0->unkC = 0;
            } else {
                arg0->unk54F = 0xA;
                func_00540260((Thing *) arg0, (u8) arg0->unkABB);
                func_0055C520((Thing *) arg0);
                func_005A4490(arg0, 0x2051, 0.0f, 0.0f);
                func_0055C4E0((Thing *) arg0);
                arg0->act[3] = 1;
                arg0->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
            }
            if (arg0->kind == D_0048BF60.unk1D) {
                FIELD((frame + 0x50), f32, 0) = (f32) arg0->unk38[0];
                FIELD((frame + 0x50), f32, 4) = (f32) arg0->unk38[1];
                FIELD((frame + 0x50), f32, 8) = (f32) arg0->unk38[2];
                arg0->unk38[0] = arg0->unkABC[0];
                arg0->unk38[1] = arg0->unkABC[1];
                arg0->unk38[2] = arg0->unkABC[2];
                arg0->unk38[1] = FIELD(frame, f32, 0x54);
                func_00634A10(arg0);
                arg0->unk38[0] = FIELD((frame + 0x50), f32, 0);
                arg0->unk38[1] = FIELD((frame + 0x50), f32, 4);
                arg0->unk38[2] = FIELD((frame + 0x50), f32, 8);
            }
            temp_f1 = arg0->unkC40[2] - func_00191A70(arg0->unk4E4[2]);
            arg0->unkC40[2] = temp_f1;
            if (!(temp_f1 <= 0.0f)) {
                if (arg0->kind == D_0048BF60.unk1D) {
                    temp_v1 = FIELD(temp_s0, u8 *, 8);
                    FIELD(temp_v1, f32, 0x124) = (f32) (FIELD(temp_v1, f32, 0x124) - temp_f1);
                    temp_v1_2 = FIELD(temp_s0, u8 *, 8);
                    FIELD(temp_v1_2, f32, 0x78) = (f32) (FIELD(temp_v1_2, f32, 0x78) - arg0->unkC40[2]);
                    arg0->unk4E4[0] = 0.0f;
                    arg0->unk4E4[1] = 0.0f;
                    arg0->unk4E4[2] = 0.0f;
                }
            } else {
                arg0->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
                arg0->unk4E4[0] = 0.0f;
                arg0->unk4E4[1] = 0.0f;
                arg0->unk4E4[2] = 0.0f;
                arg0->unk54F = 0;
                arg0->unk548 &= ~1;
                arg0->act[0] = 1;
                arg0->act[1] = 0;
                arg0->act[2] = 1;
                arg0->act[3] = 0;
                func_00635920(arg0);
                func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
                func_0055C4E0((Thing *) arg0);
            }
        } else {
            temp_v0 = arg0->unkC;
            if (temp_v0 == 0) {
                arg0->act[3] = 2;
                arg0->act[2] = 0;
                func_0055C520((Thing *) arg0);
                if (arg0->kind == D_0048BF60.unk1D) {
                    FIELD(FIELD(temp_s0, u8 *, 8), f32, 0x124) = 0.0f;
                    FIELD(FIELD(temp_s0, u8 *, 8), f32, 0x78) = 0.0f;
                }
                arg0->unk54F = 1;
                func_0063A5F0(arg0);
                arg0->unk54F = 0x44;
            } else {
                arg0->unkC = temp_v0 - 1;
                func_0055C030((Thing *) arg0, 1.0f);
            }
            if (arg0->act[1] == 0x68) {
                arg0->unk54F = 0xA;
            }
            if (arg0->kind == D_0048BF60.unk1D) {
                FIELD((frame + 0x40), f32, 0) = (f32) arg0->unk38[0];
                FIELD((frame + 0x40), f32, 4) = (f32) arg0->unk38[1];
                FIELD((frame + 0x40), f32, 8) = (f32) arg0->unk38[2];
                temp_v0_2 = arg0->model->unk828;
                arg0->unk38[0] = FIELD(temp_v0_2, f32, 0x30);
                arg0->unk38[1] = FIELD(temp_v0_2, f32, 0x34);
                arg0->unk38[2] = FIELD(temp_v0_2, f32, 0x38);
                arg0->unk38[1] = FIELD(frame, f32, 0x44);
                func_00634A10(arg0);
                arg0->unk38[0] = FIELD((frame + 0x40), f32, 0);
                arg0->unk38[1] = FIELD((frame + 0x40), f32, 4);
                arg0->unk38[2] = FIELD((frame + 0x40), f32, 8);
            }
            temp_f1_2 = arg0->unkC40[2] - func_00191A70(arg0->unk4E4[2]);
            arg0->unkC40[2] = temp_f1_2;
            if (!(temp_f1_2 <= 0.0f)) {
                if (arg0->kind == D_0048BF60.unk1D) {
                    temp_v1_3 = FIELD(temp_s0, u8 *, 8);
                    FIELD(temp_v1_3, f32, 0x124) = (f32) (FIELD(temp_v1_3, f32, 0x124) - temp_f1_2);
                    temp_v1_4 = FIELD(temp_s0, u8 *, 8);
                    FIELD(temp_v1_4, f32, 0x78) = (f32) (FIELD(temp_v1_4, f32, 0x78) - arg0->unkC40[2]);
                    arg0->unk4E4[0] = 0.0f;
                    arg0->unk4E4[1] = 0.0f;
                    arg0->unk4E4[2] = 0.0f;
                }
            } else {
                arg0->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
                arg0->unk4E4[0] = 0.0f;
                arg0->unk4E4[1] = 0.0f;
                arg0->unk4E4[2] = 0.0f;
                arg0->act[0] = 1;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                func_0064C620(arg0, 1U);
                arg0->unk54F = 0;
                arg0->unk548 &= ~1;
                arg0->act[0] = 1;
                arg0->act[1] = 0;
                arg0->act[2] = 1;
                arg0->act[3] = 0;
                func_00635920(arg0);
                func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
                func_0055C4E0((Thing *) arg0);
            }
        }
    } else {
        arg0->unk54F = 1;
        func_0063A5F0(arg0);
        arg0->unk54F = 0x44;
        if (arg0->act[1] == 0x68) {
            arg0->unk54F = 0xA;
        }
        if (arg0->kind == D_0048BF60.unk1D) {
            FIELD((frame + 0x30), f32, 0) = (f32) arg0->unk38[0];
            FIELD((frame + 0x30), f32, 4) = (f32) arg0->unk38[1];
            FIELD((frame + 0x30), f32, 8) = (f32) arg0->unk38[2];
            temp_v0_3 = arg0->model->unk828;
            arg0->unk38[0] = FIELD(temp_v0_3, f32, 0x30);
            arg0->unk38[1] = FIELD(temp_v0_3, f32, 0x34);
            arg0->unk38[2] = FIELD(temp_v0_3, f32, 0x38);
            arg0->unk38[1] = FIELD(frame, f32, 0x34);
            func_00634A10(arg0);
            arg0->unk38[0] = FIELD((frame + 0x30), f32, 0);
            arg0->unk38[1] = FIELD((frame + 0x30), f32, 4);
            arg0->unk38[2] = FIELD((frame + 0x30), f32, 8);
        }
        temp_f1_3 = arg0->unkC40[2] - func_00191A70(arg0->unk4E4[2]);
        arg0->unkC40[2] = temp_f1_3;
        if (!(temp_f1_3 <= 0.0f)) {
            if (arg0->kind == D_0048BF60.unk1D) {
                temp_v1_5 = FIELD(temp_s0, u8 *, 8);
                FIELD(temp_v1_5, f32, 0x124) = (f32) (FIELD(temp_v1_5, f32, 0x124) - temp_f1_3);
                temp_v1_6 = FIELD(temp_s0, u8 *, 8);
                FIELD(temp_v1_6, f32, 0x78) = (f32) (FIELD(temp_v1_6, f32, 0x78) - arg0->unkC40[2]);
                arg0->unk4E4[0] = 0.0f;
                arg0->unk4E4[1] = 0.0f;
                arg0->unk4E4[2] = 0.0f;
            }
        } else {
            arg0->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
            arg0->unk4E4[0] = 0.0f;
            arg0->unk4E4[1] = 0.0f;
            arg0->unk4E4[2] = 0.0f;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_0064C620(arg0, 1U);
            arg0->unk54F = 0;
            arg0->unk548 &= ~1;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) arg0);
        }
    }
}


void F2_func_006487D0(DrawObjFull *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f13;
    s32 temp_v1;
    s32 var_v1;
    s32 var_v1_2;
    s32 temp_a0;
    s32 temp_a1;

    arg0->unk54A |= 0x1F;
    arg0->unk31[1] = 0xFF;
    temp_v1 = func_00635970(arg0) & 0xFF;
    if (temp_v1 != 2) {
        if (temp_v1 != 1) {

        } else {
            arg0->unkBA0 &= 0xFEFFFFFF;
            if ((s32) arg0->act[2] < 3) {
                arg0->act[2] = 0;
            } else {
                arg0->act[2] = 3;
            }
        }
        temp_a0 = arg0->act[2];
        if (temp_a0 != 0xFF) {
            if (temp_a0 != 4) {
                if (temp_a0 != 3) {
                    if (temp_a0 != 2) {
                        if (temp_a0 != 1) {
                            if (temp_a0 != 0) {
                                if (func_0063C1B0(arg0, 0U) != 0) {
                                    if (func_001AF510() == 1) {
                                        arg0->act[2] = 1;
                                        arg0->unkC = (D_00306590.unkC == 0) ? 0x4B0 : 0x258;
                                        return;
                                    }
                                    arg0->act[2] = 3;
                                }
                            } else {
                                arg0->unk54F = 0xB;
                                arg0->unkD10[0] = 1;
                                func_00635920(arg0);
                                arg0->unkBA8 = 1.0f;
                                arg0->unkCE2 = 0;
                                arg0->unkABC[0] = arg0->unk38[0];
                                arg0->unkABC[2] = arg0->unk38[2];
                                arg0->unkC76 = arg0->act[3];
                                F2_func_0068BF70((u8 *) arg0, (s32) arg0->unkCB0);
                                arg0->unkC34[0] = arg0->unkABC[0];
                                arg0->unkC34[2] = arg0->unkABC[2];
                                arg0->unkC34[1] = arg0->unk38[1];
                                arg0->unkC4C = (s16) arg0->unkAC8;
                                if (func_001916E0(arg0->unkC34, arg0->unk38) <= 40.0f) {
                                    arg0->act[2] = 1;
                                    arg0->unkC = (D_00306590.unkC == 0) ? 0x4B0 : 0x258;
                                    arg0->unk4E4[0] = 0.0f;
                                    arg0->unk4E4[1] = 0.0f;
                                    arg0->unk4E4[2] = 0.0f;
                                    func_0055C520((Thing *) arg0);
                                    if (arg0->unkBA4 & 2) {
                                        temp_f0 = func_0067DAF0(arg0->unkCB0);
                                        if (!(temp_f0 >= 2.1474836e9f)) {
                                            var_v1 = (s32) temp_f0;
                                        } else {
                                            var_v1 = (s32) (temp_f0 - 2.1474836e9f) | 0x80000000;
                                        }
                                        if (var_v1 != 0xC8) {
                                            func_005A4880(arg0, 0.0f, 10.0f, (s16 *) D_006DC3E0);
                                            return;
                                        }
                                        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) D_006DC3E8);
                                    }
                                } else {
                                    func_0063C1B0(arg0, 0U);
                                }
                            }
                        } else {
                            arg0->act[2] = temp_a0 + 1;
                            func_0055C520((Thing *) arg0);
                            if (arg0->unkB9B == 2) {
                                var_f13 = -16.0f;
                            } else {
                                var_f13 = -8.0f;
                            }
                            func_005A4490(arg0, 0x2051, 0.0f, var_f13);
                            func_0055C4E0((Thing *) arg0);
                        }
                    } else {
                        func_0055C030((Thing *) arg0, arg0->unkBA8);
                    }
                } else {
                    arg0->act[2] = temp_a0 + 1;
                    arg0->unk54F = 0xB;
                    arg0->unkD10[0] = 1;
                    func_00635920(arg0);
                    arg0->unkBA8 = 1.0f;
                    arg0->unkCE2 = 0;
                    arg0->unkBA0 |= 0x01000000;
                    if (func_001AF510() == 1) {
                        if (func_001AF4D0() == 1) {
                            temp_a1 = arg0->kind;
                            if (temp_a1 != 0) {
                                F2_func_0068AA40((s32) arg0->unkCB0, (s32) temp_a1);
                            }
                        } else if (func_001AF0A0() == 0) {
                            F2_func_0068AA40((s32) arg0->unkCB0, (s32) arg0->kind);
                        }
                    } else {
                        F2_func_0068AA40((s32) arg0->unkCB0, (s32) arg0->kind);
                    }
                    func_0055C520((Thing *) arg0);
                    temp_f0_2 = func_0067DAF0(arg0->unkCB0);
                    if (!(temp_f0_2 >= 2.1474836e9f)) {
                        var_v1_2 = (s32) temp_f0_2;
                    } else {
                        var_v1_2 = (s32) (temp_f0_2 - 2.1474836e9f) | 0x80000000;
                    }
                    if (var_v1_2 != 0xC8) {
                        func_005A4490(arg0, 0x202B, 0.0f, 10.0f);
                        return;
                    }
                    func_005A4490(arg0, 0x2053, 0.0f, 10.0f);
                }
            } else if (((s8)(func_0055C030((Thing *) arg0, arg0->unkBA8))) > 0) {
                arg0->act[2] = 0xFF;
            }
        } else {
            arg0->unk4E4[0] = 0.0f;
            arg0->unk4E4[1] = 0.0f;
            arg0->unk4E4[2] = 0.0f;
            arg0->unk54F = 0;
            arg0->unk548 &= ~1;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) arg0);
        }
    } else {
        arg0->unkBA0 &= 0xFEFFFFFF;
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *) arg0);
    }
}


void F2_func_0064B9D0(DrawObjFull *arg0) {
    s16 var_s0;
    s16 var_v1;

    u8 temp_a0_2;

    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->unk54F = 0x20;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->act[2] += 1;
    case 1:
        arg0->act[2] += 1;
        temp_a0_2 = arg0->act[1];
        var_s0 = FIELD(arg0, s16, 0xFF0);
        switch (temp_a0_2) {
        case 0x48:
            arg0->unkCE0 = 0;
            arg0->unkCE1 = (u8)arg0->unkB99 != 0;
            func_0055C520((Thing *) arg0);
            func_0055BBD0(arg0, 0.0f, arg0->motions[1], (s32)var_s0, 0.0f);
            break;
        case 0x49:
            var_v1 = FIELD(arg0, s16, 0xFF2);
            if (var_v1 != 0) {
                if (arg0->unk1F2 != var_s0) {
                    var_v1 = var_s0;
                }
                var_s0 = (s16)((s16)(var_v1));
                arg0->unk12 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 10) + 5;
            }
            arg0->unkCE0 = 0;
            arg0->unkCE1 = 0xA;
            func_0055C520((Thing *) arg0);
            func_0055BBD0(arg0, 0.0f, arg0->motions[2], (s32)var_s0, 0.0f);
            break;
        }
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *) arg0, 1.0f))) == 1) {
            if ((s8)arg0->unk1E8[8] == 0) {
                arg0->wayStep += 1;
                return;
            }
            if ((arg0->act[1] == 0x49) && (FIELD(arg0, s16, 0xFF2) != 0)) {
                if (arg0->unk12 != 0) {
                    arg0->unk12--;
                    return;
                }
                arg0->act[2] = 1;
            }
        } else {
        }
        break;
    }
}


void F2_func_0064E090(DrawObjFull *arg0) {
    s32 temp_a0_2;
    u32 temp_s0;

    u8 var_v1;

    temp_s0 = D_006E5940[(u16)arg0->unkCA8].flags;
    if (func_00635970(arg0) != 0) {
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
    }
    if (!(arg0->unkBA0 & 0x80000000)) {
        if (arg0->unkBC8 == 0) {
            var_v1 = 1;
            goto block_8;
        }
        if (arg0->unkBC8 > 0) {
            arg0->unkBCD = 0;
        } else {
            var_v1 = 2;
block_8:
            arg0->unkBCD = var_v1;
        }
        switch (arg0->act[2]) {
        case 0:
            arg0->act[2] = 0x14;
            arg0->unk54F = 0x80;
            func_00635920(arg0);
            arg0->unkBA8 = 1.0f;
            if (*D_003967F4[arg0->unkC7C] == 0) {
                if ((arg0->kind == D_0048BF60.unk1D) || (arg0->type == 1)) {
                    func_001B7310(arg0, 1);
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    return;
                }
                goto block_21;
            }
block_21:
            arg0->unkD10[0] = 4;
        case 0x14:
            arg0->unkBA8 = 1.0f;
            F2_func_005A7050(arg0, 1);
            if (temp_s0 & 8) {
                func_0055C4E0((Thing *) arg0);
            }
            arg0->unkBA0 |= 0x80000000;
            func_0062CDA0(arg0);
            arg0->act[3] = 0;
            arg0->unkC = 0;
            arg0->act[2] += 1;
            return;
        case 0x15:
            temp_a0_2 = F2_func_005A7530(arg0, arg0->unkBA8) & 0xFF;
            if (!(temp_s0 & 8)) {
                if ((temp_a0_2 & 0xFF) == 1) {
                    arg0->unkBA8 = 1.0f;
                    if ((D_006E5940[(u16)arg0->unkCA8].flags & 0x2000) && (*D_003967F4[arg0->unkC7C] != 0)) {
                        arg0->act[2] += 1;
                        return;
                    }
                    if (arg0->kind == D_0048BF60.unk1D) {
                        arg0->act[0] = 2;
                        arg0->act[1] = 1;
                        arg0->act[2] = 0;
                        arg0->act[3] = 0;
                        func_00635920(arg0);
                        return;
                    }
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    return;
                }
            } else {
                if ((temp_a0_2 & 0xFF) == 1) {
                    if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 8) {
                        F2_func_005A7050(arg0, 1);
                    }
                }
                if (arg0->unkC++ >= 3) {
                    arg0->unkBA0 |= 0x80000000;
                    func_0062CDA0(arg0);
                    if (arg0->act[3] < 0xFF) {
                        arg0->act[3]++;
                    }
block_51:
                    arg0->unkC = 0;
                }
            }
            break;
        case 0x16:
            arg0->unkBA8 = 1.0f;
            arg0->act[2] += 1;
            func_0055C520((Thing *) arg0);
            func_005A4490(arg0, 0x3070, 0.0f, 10.0f);
            func_005A4490(arg0, 0x206C, 0.0f, 10.0f);
            arg0->unk1E8[8] = 1;
            return;
        case 0x17:
            func_0055C030((Thing *) arg0, arg0->unkBA8);
            if ((s8)arg0->unk204[0xD] == 0x40) {
                arg0->unkBC8 = 0;
                arg0->unkBCD = 1;
                func_00556A00(arg0);
                return;
            }
            break;
        case 0x1E:
            arg0->act[2] = 0x15;
            arg0->unk54F = 0x80;
            func_00635920(arg0);
            arg0->unkBA8 = 1.0f;
            if (*D_003967F4[arg0->unkC7C] == 0) {
                if ((arg0->kind == D_0048BF60.unk1D) || (arg0->type == 1)) {
                    func_001B7310(arg0, 1);
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    return;
                }
                arg0->unkD10[0] = 4;
                arg0->unkBA8 = 1.0f;
                F2_func_005A7050(arg0, 1);
                if (temp_s0 & 8) {
                    func_0055C4E0((Thing *) arg0);
                }
                goto block_51;
            }
            arg0->unkD10[0] = 4;
            arg0->unkBA8 = 1.0f;
            F2_func_005A7050(arg0, 1);
            if (temp_s0 & 8) {
                func_0055C4E0((Thing *) arg0);
            }
            goto block_51;
        }
    }
}


void func_0062F130(DrawObjFull *o) {
    s16 temp_a0;
    s16 temp_s1;
    s32 temp_a1_2;
    s32 var_a0;
    u16 temp_a1_3;
    u16 var_v0;
    u8 temp_a1;
    u8 temp_a2_2;
    u8 temp_v1;
    u8 temp_v1_2;

    u8 temp_v1_5;

    if ((D_0048BF60.unk28 != 0) || (D_0048BF60.unkBD != 0)) {
        o->unkF4[0x4B] = 0;
        return;
    }
    if (o->unkF4[0x4B] != 0) {
        o->unkF4[0x4B] = 0;
        o->unkF4[0x21] |= 1;
        if ((o->type == 0) && (o->unkF4[0x5C] == 2) && (o->unkF4[0x49] == 9)) {
            o->unkBA0 |= 0x210000;
            o->unk544 = 0;
            o->unkBA0 |= 0x40;
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unkF4[0x21] |= 1;
            func_0064C620(o, 5);
            return;
        }
        if (!(o->unkBA0 & 0x1008) && ((o->type != 1) || (func_001AF340((s32)D_0048BF60.unk1D) != 0)) && ((o->unkBD0 == 0) || (o->unkF4[0x54] != 0)) && (!(D_0048BF60.unkC6 & 2) || (o->act[0] < 3) || ((temp_v1 = o->unkF4[0x54], (temp_v1 != 1)) && (temp_v1 != 0) && (temp_v1_2 = o->unkF4[0x56], (temp_v1_2 != 1)) && (temp_v1_2 != 0)))) {
            if (((s32)o->unkF4[0x49] >= 0x10) && ((s32)o->unkF4[0x49] < 0x40)) {
                o->unkF4[0x49] = 0;
            }
            if (o->unkBA0 & 0x20) {
                temp_a0 = D_0023AE70[o->unkF4[0x4C]];
                if ((((s16)(o->unkC5E)) - temp_a0) <= 0) {
                    var_v0 = 1;
                } else {
                    var_v0 = o->unkC5E - (temp_a0 & 0xFFFF);
                }
                o->unkC5E = var_v0;
                if ((s32)o->unkF4[0x49] >= 0x10) {
                    o->unkF4[0x49] = 1;
                }
                o->act[0] = 3;
                o->act[1] = o->unkF4[0x49];
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->unkF4[0x21] |= 1;
                return;
            }
            if ((o->unkF4[0x54] == 0) && (func_001AF540(o) == 1)) {
                temp_a1 = o->unkF4[0x55];
                if (FIELD(((u8 *)&D_00476DD0->unkBA0 + ((temp_a1 & 3) * 0x1100)), s32, 0) & 0x20) {
                    temp_a1_2 = temp_a1 * 0x1100;
                    func_0034B7D0(0x25, (((FIELD(((u8 *)&D_00476DD0->unkB98 + temp_a1_2), u8, 0) & 0xF) << 0xC) | (FIELD(((u8 *)&D_00476DD0->unkBB4 + temp_a1_2), u16, 0) & 0xFFF)) & 0xFFFF, 0);
                }
            }
            if ((o->unkF4[0x4F] & 2) && !(o->unkBA0 & 0x10000000)) {
                func_0062ED10(o, 1);
            }
            if ((o->unkF4[0x4F] & 4) && !(o->unkBA0 & 0x10000000) && (func_005C14C0(o, 0x1A2) == 0)) {
                func_0062ED10(o, 2);
            }
            if (o->unkF4[0x5D] & 1) {
                func_0062EBF0(o, 3);
                F2_func_0068FCB0((u8 *) o, 1);
            }
            if (o->unkF4[0x5D] & 2) {
                func_0062EBF0(o, 2);
                F2_func_0068FCB0((u8 *) o, 2);
            }
            if (o->unkF4[0x5D] & 4) {
                o->unkBA4 |= 8;
                F2_func_0068FCB0((u8 *) o, 0);
            }
            if (FIELD(o, s32, 0x138) < 0) {
                F2_func_0068FCB0((u8 *) o, 3);
            }
            o->unkC64 = 0;
            o->unkAB8 = 0;
            o->unkAD4 = 0;
            if (func_001AF540(o) == 1) {
                func_005C4260();
            }
            if ((o->type == 0) && (o->act[0] == 1) && (o->act[1] == 0x16)) {
                if (o->type == 0) {
                    var_a0 = o->kind + 1;
                } else {
                    var_a0 = o->unkBB4 + 5;
                }
                temp_a2_2 = o->unkC7A;
                if (FIELD(D_003967F8[temp_a2_2], u16, 0) != var_a0) {
                    func_0064E360(o, 2, temp_a2_2);
                }
            }
            if ((o->type == 0) && (o->act[0] == 1) && (o->act[1] == 0x24)) {
                func_0064E360(o, 1, o->unkC7F);
                func_005C4EE0(o, 0, o->unkC7F);
            }
            if (o->type == 0) {
                if ((o->act[0] == 2) && (o->act[1] == 0xB)) {
                    o->unkBA0 |= 0x80000000;
                    func_0062CDA0(o);
                }
            }
            func_00634BE0(o);
            func_00635340(o);
            F2_func_0063E180((u8 *)o);
            temp_a1_3 = FIELD(o, u16, 0x14E);
            if (temp_a1_3 != 0) {
                func_0062E6A0(o, temp_a1_3, 0);
            }
            if (func_001B6980(0xAD) == 0) {
                if (func_001AF540(o) == 1) {
                    func_006AC7D0();
                }
            }
            func_00636F90(o);
            temp_v1_5 = o->unkF4[0x49];
            if ((s32)temp_v1_5 >= 0x80) {
                if ((func_001AF540(o) == 1) && !(o->unkF4[0x4F] & 1)) {
                    D_00389694[0] = 1;
                }
                if (!(o->unkBA0 & 0x2000) && !(o->unkBA0 & 0x68) && (func_0062EFC0(o) == 0)) {
                    o->act[0] = 5;
                    o->act[1] = (s8)o->unkF4[0x49] - 0x80;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    memset(&o->unkB1C, 0, 0x18);
                    goto block_96;
                }
            } else {
                temp_s1 = o->unk544;
                if (FIELD(o, s32, 0x138) > 0) {
                    if (func_001AF540(o) == 1) {
                        D_00389694[0] = 1;
                    }
                    func_00634260(o, 3);
                } else if (temp_v1_5 != 0xA) {
                    func_00634260(o, 3);
                }
                if (func_0062E5B0(o, (s32)(s16)FIELD(o, s16, 0x138), 0) != 0) {
                    o->unk544 = 0;
                    if (func_0062EFC0(o) == 0) {
                        F2_func_005A3A60(o);
                        if (((s16)(temp_s1)) >= 2) {
                            o->unk544 = 1;
                        }
                        o->act[0] = 3;
                        o->act[1] = o->unkF4[0x49];
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        func_0064C620(o, 5);
                        goto block_96;
                    }
                } else if (func_0062EFC0(o) == 0) {
                    F2_func_005A3A60(o);
                    o->act[0] = 3;
                    o->act[1] = o->unkF4[0x49];
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    func_0064C620(o, 5);
block_96:
                    o->unkF4[0x21] |= 1;
                    if ((func_001AF510() == 1) && (o->type == 1)) {
                        o->unkBA0 |= 0x80000;
                        func_0064C620(o, 5);
                        o->unkBA0 &= ~0x80000;
                    }
                }
            }
        }
    }
}


void func_0063A5F0(DrawObjFull *o) {
    u8 frame[0x50];
    f32 var_f20;

    s32 temp_s0;

    var_f20 = 0.0f;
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
    if (o->act[1] == 5 || o->act[1] == 4 || o->act[1] == 3) {
        o->unkBA4 |= 0x100;
    }
    switch (o->act[1]) {
    case 3:
        break;
    case 4:
        o->unk92 = o->unk92 - func_0062DBC0(o);
        break;
    case 5:
        o->unk92 = o->unk92 + func_0062DBC0(o);
        break;
    }
    temp_s0 = func_00635160(o, (f32 *)(frame + 0x40)) & 0xFF;
    func_0063A240(o, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if ((temp_s0 & 0xFF) != 1) {
            if (o->unk54F == 3) {
                func_0063A4D0(o);
                var_f20 = func_005A6FF0(o, 0x2003);
            }
        }
        o->unk54F = 1;
        o->unkD10[0] = 1;
        if (o->unk520 != 0x2003) {
            func_005A4490(o, 0x2003, var_f20, 10.0f);
        }
        break;
    case 1:
        if (((temp_s0 & 0xFF) != 1) && (o->unk520 != 0x2003)) {
            NO_STEP(o);
            func_005A4490(o, 0x2003, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->unk54F = 1;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00635950(o);
            break;
        }
        func_0055C4E0((Thing *) o);
    case 2:
        o->unkBA8 = 1.0f;
        if (o->unkBA0 & 0x20) {
            o->unkBA8 *= D_00239DFC;
        }
        o->unkBA8 *= o->unkBC0;
        func_0063A4D0(o);
        func_0055C030((Thing *) o, o->unkBA8);
        break;
    default:
    case 0xFF:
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
    }
    func_005A7320(o);
}


void func_0063B470(DrawObjFull *o) {
    Npc *temp_v0;
    s32 temp_a2_2;
    u8 temp_a2;
    u8 temp_v0_3;
    u8 temp_v1_2;
    u8 var_s0;
    u8 var_v0;

    u8 var_v1;

    var_s0 = o->unkB9B;
    if (o->unkBA0 & 8) {
        var_s0 = 3;
    }
    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (o->unkBA4 & 0x400) {
        if (o->kind == D_0048BF60.unk1D) {
            temp_a2 = o->unkC7A;
            if ((o->kind + 1) != FIELD(D_003967F8[temp_a2], u16, 0)) {
                func_0064E360(o, 2, temp_a2);
            }
            o->unkC64 = 0;
            if (o->act[2] == 0) {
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
            o->act[2] = 6;
            func_0064C620(o, 1);
            goto block_10;
        }
        goto block_10;
    }
block_10:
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
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 9;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkE = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        if ((o->type == 0) && (func_001AF4D0() == 1) && (o->isNpc != 0)) {
            o->unkE = (D_00306590.unkC == 0) ? 0x1E : 0xF;
        }
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        func_0055C520((Thing *) o);
        if (FIELD(D_003967F8[o->unkC7A], u16, 0) != 0) {
            o->unkC79 = 2;
            func_005A4490(o, 0x2036, 0.0f, 10.0f);
            var_v1 = 5;
        } else {
            func_005A4490(o, (s32)D_006E77E0[o->unkC79], 0.0f, 10.0f);
            var_v1 = o->unkC79;
        }
        o->act[3] = var_v1;
        if (o->type == 1) {
            o->act[2] = 6;
            return;
        }
        break;
    case 3:
        if (func_00543460(o, 0, D_006E76F0[(u8)o->unkB99][var_s0 & 0xFF][o->act[3]], o->unkBA8) != 0) {
            o->act[2]++;
            o->unkC = (D_00306590.unkC == 0) ? 0x4B0 : 0x258;
            if (func_001AF510() == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    func_0064E360(o, 1, o->unkC7A);
                } else {
                    var_v0 = o->act[2] + 1;
                    goto block_30;
                }
            } else {
                var_v0 = o->act[2] + 1;
block_30:
                o->act[2] = var_v0;
            }
        }
        func_0055C030((Thing *) o, o->unkBA8);
        break;
    case 4:
        if (func_001AF510() == 1) {
            temp_v1_2 = *D_003967F8[o->unkC7A];
            temp_a2_2 = temp_v1_2 & 0xFF;
            if ((temp_v1_2 != 0) && (temp_a2_2 != (o->kind + 1))) {
                if (temp_a2_2 < 5) {
                    if (FIELD((D_0047623F + (temp_a2_2 * 0x1100)), u8, 0) != 0x15) {
                        o->act[2] = 6;
                        func_0064C620(o, 1);
                        if (func_001AF4D0() == 1) {
                            o->unkB34 = 0;
                            func_005810E0(o->unkC7A, o->kind);
                            return;
                        }
                    } else {
                        goto block_45;
                    }
                } else {
                    temp_v0 = func_00651300(temp_a2_2 - 1);
                    if (temp_v0 == NULL) {
                        o->act[2] = 6;
                        func_0064C620(o, 1);
                        if (func_001AF4D0() == 1) {
                            o->unkB34 = 0;
                            func_005810E0(o->unkC7A, o->kind);
                            return;
                        }
                    } else if (temp_v0->unk54F != 0x15) {
                        o->act[2] = 6;
                        func_0064C620(o, 1);
                        if (func_001AF4D0() == 1) {
                            o->unkB34 = 0;
                            func_005810E0(o->unkC7A, o->kind);
                            return;
                        }
                    } else {
                        goto block_45;
                    }
                }
            } else {
block_45:
                if ((o->unkB34 != 0) && (o->unkB35 != o->unkDA7)) {
                    o->unkB34 = 0;
                }
                if (o->unkB34 == 1) {
                    o->unkB34 = 0;
                    o->act[2] = 5;
                    return;
                }
                o->unkC--;
                if ((((s16)(o->unkC)) == 0) || (o->unkB34 == 2)) {
                    o->unkB34 = 0;
                    o->act[2] = 6;
                    if (o->unkC == 0) {
                        func_0064E360(o, 2, o->unkC7A);
                    }
                    func_0064C620(o, 1);
                }
            }
        }
        break;
    case 5:
        o->unk31[1] = 0;
        if ((func_001AF4D0() == 1) && (o->isNpc != 0)) {
            if (o->unkE != 0) {
                o->unkE--;
                return;
            }
            o->act[2]++;
            if (((s8)(func_008340C0(o, o->unk1090, o->unk1094, (s8)o->unk1095))) == 0) {
                func_0064E360(o, 2, o->unk1090);
                return;
            }
        } else if (o->kind == D_0048BF60.unk1D) {
            if (o->unkE != 0) {
                o->unkE--;
            }
            if (o->unkE != 0) {
                if ((u32)o->unkBAC >= (u32)D_006E6C70[o->unkB98]) {
                    goto block_67;
                }
            } else {
block_67:
                o->ctrl.pressed = 0x10;
                o->ctrl.prev[0] = 0;
            }
            temp_v0_3 = *D_003967F8[o->unkC7A];
            if (temp_v0_3 != 0) {
                if (FIELD((D_0047623F + ((temp_v0_3 & 0xFF) * 0x1100)), u8, 0) != 0x15) {
                    o->ctrl.pressed = 0x10;
                    o->ctrl.prev[0] = 0;
                }
            }
            if (func_005C3C70(o) != 0) {
                o->act[2]++;
                func_0064C620(o, 1);
            }
        }
        break;
    case 6:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4490(o, (s32)D_006E77E0[o->act[3]], D_006E76F0[(u8)o->unkB99][var_s0 & 0xFF][o->act[3]], 10.0f);
    case 7:
        o->unk31[1] = 0;
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) o);
        }
        break;
    }
}


s32 func_0063C1B0(DrawObjFull *o, u8 how) {
    u8 frame[0xA0];
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f13;
    f32 var_f20;
    s16 temp_v0;
    s32 temp_s3;
    s32 temp_s4;
    s64 temp_s1;

    s64 var_v0;

    if (D_00306590.unkC != 0) {
        var_f20 = 2.0f;
    } else {
        var_f20 = 1.0f;
    }
    temp_s3 = how & 0xFF;
    o->unk54A |= 0x4000;
    o->unk54A &= 0xFFFD;
    if ((temp_s3 == 1) || (o->unkBA0 & 0x20)) {
        return func_0063BCB0(o);
    }
    switch (o->act[2]) {
    case 0:
        NO_STEP(o);
        o->unk12 = 0;
        FIELD(frame, f32, 0x80) = o->unkC34[0] - o->unk38[0];
        temp_f0 = o->unkC34[2] - o->unk38[2];
        FIELD(frame, f32, 0x88) = temp_f0;
        if ((func_00341860((FIELD(frame, f32, 0x80) * FIELD(frame, f32, 0x80)) + (temp_f0 * temp_f0)) < 20.0f) || (temp_s3 == 2) || (temp_s3 == 3)) {
            temp_s4 = o->unkBA0;
            o->unkBA0 = temp_s4 & 0xFF7FFFFF;
            o->unkC4E = func_0062DBC0(o);
            o->unkBA0 = temp_s4;
            if (o->unkC4E == 0) {
                var_f0 = 0.0f;
            } else {
                var_f0 = func_00191A70((f32)((s64)((s16)(((u16)o->unkC4C - (u16)o->unk92))) / o->unkC4E));
            }
            o->unk12 = (s16)(s32)var_f0;
            if (((((s16)((o->unkC4C - o->unk92))) < 0) ? -1 : 1) == -1) {
                switch (temp_s3) {
                case 0:
                    func_005A4490(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    func_005A4490(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    func_005A4490(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
                o->unkC4E = -o->unkC4E;
            } else {
                switch (temp_s3) {
                case 0:
                    func_005A4490(o, 0x2003, 0.0f, 10.0f);
                    break;
                case 2:
                    func_005A4490(o, 0x2021, 0.0f, 10.0f);
                    break;
                case 3:
                    func_005A4490(o, 0x1011, 0.0f, 20.0f);
                    break;
                }
            }
            func_0055C4E0((Thing *) o);
            NO_STEP(o);
            o->unkC40[0] = o->unkC34[0] - o->unk38[0];
            o->unkC40[1] = o->unkC34[1] - o->unk38[1];
            o->unkC40[2] = o->unkC34[2] - o->unk38[2];
            temp_v0 = o->unk12;
            if (temp_v0 < 7) {
                o->unkC4E = (s16)(s32)((f32)o->unkC4E * ((1.0f + (f32)temp_v0) / 6.0f));
                o->unk12 = 6;
                o->unkC40[0] /= (f32)o->unk12;
                o->unkC40[1] /= (f32)o->unk12;
                var_f0_2 = o->unkC40[2] / (f32)o->unk12;
            } else {
                o->unkC40[0] /= (f32)temp_v0;
                o->unkC40[1] /= (f32)o->unk12;
                var_f0_2 = o->unkC40[2] / (f32)o->unk12;
            }
            o->unkC40[2] = var_f0_2;
            o->act[2] = 0xF2;
        } else {
            o->act[2] = 0xF0;
            func_005A4490(o, 0x2001, 0.0f, -20.0f);
        }
    default:
        return 0;
    case 0xF0:
        func_0055C030((Thing *) o, 1.0f);
        if (!((s8)o->unk1E8[9] & 0x10)) {
            o->act[2]++;
            FIELD(frame, f32, 0x80) = func_003400C0(o->unkC4C);
            FIELD(frame, f32, 0x88) = func_00340100(o->unkC4C);
            FIELD(frame, s32, 0x84) = 0;
            v2.x = o->unkC34[0] - o->unk38[0];
            v2.y = o->unkC34[1] - o->unk38[1];
            v2.y = 0.0f;
            v2.z = o->unkC34[2] - o->unk38[2];
            func_00191750(&v2.x);
            temp_s1 = (s16)(func_001918C0(func_00191B50(v2.x, v2.z)));
            func_00191A70(func_001917C0(&v2.x, (const f32 *)(frame + 0x80)));
            var_v0 = 0x201C;
            if (((s16)((o->unkC4C - ((s16)(temp_s1))))) > 0) {
                var_v0 = 0x201B;
            }
            if (o->unkB9B == 2) {
                var_f13 = -16.0f;
            } else {
                var_f13 = -8.0f;
            }
            func_005A4490(o, (s32)((s16)(var_v0)), 0.0f, var_f13);
            o->unk12 = (s16)(s32)((8.0f + FIELD(o, f32, 0x1E8)) / var_f20);
            o->unkC4E = (s16)((s64)((s16)(((u16)o->unkC4C - (u16)o->unk92))) / (s16)o->unk12);
            o->unkC40[0] = o->unk38[0];
            o->unkC40[1] = o->unk38[1];
            o->unkC40[2] = o->unk38[2];
        }
        return 0;
    case 0xF1:
        if (o->unk12 != 0) {
            o->unk12--;
            o->unk92 += o->unkC4E;
            v.x = o->unkC34[0] - o->unkC40[0];
            v.y = o->unkC34[1] - o->unkC40[1];
            v.z = o->unkC34[2] - o->unkC40[2];
            temp_f1 = FIELD(o, f32, 0x1E8) / var_f20;
            temp_f20 = func_001A42E0((temp_f1 - o->unk12) / temp_f1, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            temp_f20_2 = temp_f20 * func_00191690(&v.x);
            func_00191750(&v.x);
            temp_f0_2 = v.x * temp_f20_2;
            v.x = temp_f0_2;
            v.y *= temp_f20_2;
            v.z *= temp_f20_2;
            o->unk38[0] = o->unkC40[0] + temp_f0_2;
            o->unk38[1] = o->unkC40[1] + v.y;
            o->unk38[2] = o->unkC40[2] + v.z;
        }
        if (((s8)(func_0055C030((Thing *) o, 1.0f))) > 0) {
            o->act[2] = 0xF3;
        }
        NO_STEP(o);
        return 0;
    case 0xF2:
        if (o->unk12-- != 0) {
            func_0055C030((Thing *) o, 1.0f);
            NO_STEP(o);
            o->unk92 += o->unkC4E;
            o->unk38[0] += o->unkC40[0];
            o->unk38[1] += o->unkC40[1];
            o->unk38[2] += o->unkC40[2];
            return 0;
        }
    case 0xF3:
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        return 1;
    }
}


s32 func_0063BCB0(DrawObjFull *o) {
    u8 frame[0x70];
    Vec3 v;
    f32 var_f0;
    f32 var_f13;
    f32 var_f20;
    f32 var_f20_2;
    s32 temp_a1;
    s32 temp_v1_3;
    s32 var_s0;
    u8 temp_v1;

    u8 *temp_v0;

    temp_v1 = o->act[2];
    switch (temp_v1) {
    case 0:
        o->unkC40[0] = o->unk38[0];
        o->unkC40[1] = o->unk38[1];
        o->unkC40[2] = o->unk38[2];
        o->unkC4E = o->unk92;
        if (o->unkBA0 & 0x20) {
            func_005A4490(o, 0x2003, 0.0f, -16.0f);
            o->unk12 = (D_00306590.unkC == 0) ? 0x10 : 8;
            o->act[2] = 0xF0;
        } else {
            switch (o->unkAB9) {
            default:
                var_f20_2 = 40.0f;
                var_s0 = 0x201B;
                if (((((s16)(func_00346C50(o->unk38, o->unkC34))) - o->unkC4C) & 0xFFFF) < 0x8000) {
                    var_f20_2 = 40.0f;
                    var_s0 = 0x201C;
                }
                break;
            case 2:
            case 4:
            case 6:
            case 0xA:
            case 0x22:
            case 0x28:
            case 0x13:
            case 0x34:
                var_f20_2 = 40.0f;
                var_s0 = 0x201C;
                if (((((s16)(func_00346C50(o->unk38, o->unkC34))) - o->unkC4C) & 0xFFFF) >= 0x8001) {
                    var_s0 = 0x201B;
                    var_f20_2 = 40.0f;
                }
                break;
            }
            v.x = o->unkC34[0] - o->unk38[0];
            v.y = o->unkC34[1] - o->unk38[1];
            v.z = o->unkC34[2] - o->unk38[2];
            if (!(func_00191A70(func_00191690(&v.x)) <= var_f20_2)) {
                if (o->unkB9B == 2) {
                    var_f13 = -16.0f;
                } else {
                    var_f13 = -8.0f;
                }
                func_005A4490(o, var_s0, 0.0f, var_f13);
                temp_v1_3 = FIELD((D_006E78F0 + (o->unkAB9 * 0x10)), s32, 0);
                temp_a1 = temp_v1_3 & 0xFFF;
                if (temp_v1_3 & 0xF000) {
                    temp_v0 = func_005A3E60(o, temp_v1_3 & 0xFFFF);
                    FIELD((frame + 0x48), s16, 0) = (s16)FIELD(temp_v0, s16, 0);
                    FIELD((frame + 0x48), s16, 2) = (s16)FIELD(temp_v0, s16, 2);
                    FIELD((frame + 0x48), s16, 4) = (s16)FIELD(temp_v0, s16, 4);
                    FIELD((frame + 0x48), s16, 6) = (s16)FIELD(temp_v0, s16, 6);
                    func_005A3D10(o, (frame + 0x50), (frame + 0x48));
                    F2_func_0055E5E0(o, (s32)FIELD(frame, s16, 0x58), 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
                    goto block_39;
                }
                if (temp_a1 != 0) {
                    F2_func_0055E5E0(o, temp_a1, 1, 0.0f, -1.0f * FIELD(o, f32, 0x1E8));
block_39:
                    FIELD(o, s32, 0x388) = 0;
                }
                if (D_00306590.unkC != 0) {
                    var_f0 = FIELD(o, f32, 0x1E8) / 2.0f;
                } else {
                    var_f0 = FIELD(o, f32, 0x1E8);
                }
                o->unk12 = (s16)(s32)var_f0;
                o->act[2] = 0xF1;
            } else {
                func_005A4490(o, (s32)FIELD((D_006E78F0 + (o->unkAB9 * 0x10)), s16, 0), 0.0f, -16.0f);
                o->unk12 = (D_00306590.unkC == 0) ? 0x10 : 8;
                o->act[2] = 0xF0;
            }
        }
    default:
        return 0;
    case 0xF0:
    case 0xF1:
        if (o->unk12 != 0) {
            switch (temp_v1) {
            case 0xF0:
                var_f20 = (f32)((D_00306590.unkC == 0) ? 0x10 : 8);
                break;
            case 0xF1:
                if (D_00306590.unkC != 0) {
                    var_f20 = FIELD(o, f32, 0x1E8) / 2.0f;
                } else {
                    var_f20 = FIELD(o, f32, 0x1E8);
                }
                break;
            }
            o->unk12 -= 1;
            func_00634420(o->unk38, o->unkC40, o->unkC34, var_f20 - o->unk12, var_f20);
            func_00634580(&o->unk92, &o->unkC4E, &o->unkC4C, var_f20 - o->unk12, var_f20);
            if (o->unk12 == 0) {
                o->unk38[0] = o->unkC34[0];
                o->unk38[1] = o->unkC34[1];
                o->unk38[2] = o->unkC34[2];
                o->unk92 = o->unkC4C;
                return 1;
            }
            func_0055C030((Thing *) o, 1.0f);
            NO_STEP(o);
            return 0;
        }
        func_0055C030((Thing *) o, 1.0f);
        NO_STEP(o);
        return 0;
    }
}


s32 func_006359D0(DrawObjFull *o) {
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f24_2;
    f32 var_f25;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 temp_v0_5;
    u32 temp_a0_5;

    if (o->unkBAC >= 0) {
        var_f24 = (f32)o->unkBAC;
    } else {
        var_f24 = 2.0f * (f32)(((u32)o->unkBAC >> 1) | (o->unkBAC & 1));
    }
    var_f23 = 1.0f;
    var_f22 = 1.0f;
    temp_v0_2 = F2_D_00728520[o->unkB98];
    var_f21 = 1.0f;
    if (temp_v0_2 >= 0) {
        var_f20 = (f32)temp_v0_2;
    } else {
        var_f20 = 2.0f * (f32)(((u32)temp_v0_2 >> 1) | (temp_v0_2 & 1));
    }
    var_f25 = 0.0f;
    var_s0 = 0x3C;
    if (func_001B6980(8) != 0) {
        return 0;
    }
    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != D_0048BF60.unk1D) {
        return 0;
    }
    if (o->unkBA0 & 0x10000000) {
        return 0;
    }
    if (o->unkBA0 & 4) {
        if (D_00306590.unk1A == 0xA) {
            if (o->unkBA0 & 8) {
                var_f25 = 90.0f;
            } else if (o->unkB98 == 2) {
                if ((o->unk54F == 0x41) && (o->act[2] >= 3)) {
                    var_f25 = 12.0f;
                } else {
                    goto block_25;
                }
            } else {
block_25:
                var_f25 = 2.0f;
            }
        } else if (o->unkBA0 & 8) {
            var_f25 = 120.0f;
        } else if (o->unkB98 == 2) {
            if ((o->unk54F == 0x41) && (o->act[2] >= 3)) {
                var_f25 = 20.0f;
            } else {
                goto block_33;
            }
        } else {
block_33:
            var_f25 = 60.0f;
        }
    } else {
        if (o->unkBA0 & 8) {
            var_f25 = 60.0f;
        }
        if ((o->unkB98 == 2) && (o->unk54F == 0x41) && (o->act[2] >= 3)) {
            var_f25 = 10.0f;
        }
    }
    if (o->unk54F == 0x46) {
        var_f25 = 30.0f;
    }
    if (o->unkBB4 != 0) {
        var_f20 *= F2_D_00728480[FIELD(o, u8, 0xBD2) & 7];
    }
    if (func_005C14C0(o, 0x1A4) != 0) {
        var_f20 *= 0.75f;
    }
    if (var_f25 != 0.0f) {
        if ((func_001B6980(0xAD) == 0) && (func_001AF540(o) == 1)) {
            func_006AC7D0();
        }
        var_s0 = 2;
        var_f20 = (var_f20 * var_f25) / (f32)((D_00306590.unkC == 0) ? 0x3C : 0x1E);
        goto block_53;
    }
    if (D_0048BF60.timeF != 0) {
        return 0;
    }
block_53:
    if (o->unkBA0 & 0x1E0) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        FIELD(o, u16, 0xBCE) = 0;
        return 0;
    }
    if (o->unkBA0 & 0x10) {
        o->unkBB6 = 0;
        o->unkBB8 = 0;
        FIELD(o, u16, 0xBCE) = 0;
    }
    temp_a0_2 = o->unkBA4;
    if (temp_a0_2 & 0x80000) {
        o->unkBA4 = temp_a0_2 & ~0x80000;
        return 0;
    }
    if (temp_a0_2 & 8) {
        o->unkBA4 = temp_a0_2 & ~8;
        o->unkBB6 = 0x1518;
    }
    if (o->unkBB6 != 0) {
        if ((s32)o->unkBB6 >= 0) {
            var_f1 = (f32)o->unkBB6;
        } else {
            var_f1 = 2.0f * (f32)((o->unkBB6 >> 1) | (o->unkBB6 & 1));
        }
        if (var_s0 >= 0) {
            var_f0 = (f32)var_s0;
        } else {
            var_f0 = 2.0f * (f32)(((u32)var_s0 >> 1) | (var_s0 & 1));
        }
        var_f1_2 = var_f1 - var_f0;
        var_f23 = 0.0f;
        if (var_f1_2 <= 0.0f) {
            var_f1_2 = 0.0f;
        }
        if (!(var_f1_2 >= 2.1474836e9f)) {
            var_v1 = (s32)var_f1_2;
        } else {
            var_v1 = (s32)(var_f1_2 - 2.1474836e9f) | 0x80000000;
        }
        o->unkBB6 = (u16)var_v1;
    }
    if (o->unkBA4 & 0x10) {
        o->unkBA4 &= ~0x10;
        o->unkBB8 = 0x2A30;
    }
    if (o->unkBB8 != 0) {
        if ((s32)o->unkBB8 >= 0) {
            var_f1_3 = (f32)o->unkBB8;
        } else {
            var_f1_3 = 2.0f * (f32)((o->unkBB8 >> 1) | (o->unkBB8 & 1));
        }
        if (var_s0 >= 0) {
            var_f0_2 = (f32)var_s0;
        } else {
            var_f0_2 = 2.0f * (f32)(((u32)var_s0 >> 1) | (var_s0 & 1));
        }
        var_f1_4 = var_f1_3 - var_f0_2;
        var_f22 = 0.0f;
        if (var_f1_4 <= 0.0f) {
            var_f1_4 = 0.0f;
        }
        if (!(var_f1_4 >= 2.1474836e9f)) {
            var_v1_2 = (s32)var_f1_4;
        } else {
            var_v1_2 = (s32)(var_f1_4 - 2.1474836e9f) | 0x80000000;
        }
        o->unkBB8 = (u16)var_v1_2;
    }
    if (o->unkBA4 & 0x20) {
        o->unkBA4 &= ~0x20;
        FIELD(o, u16, 0xBCE) = 0x708;
    }
    temp_v0_5 = FIELD(o, u16, 0xBCE);
    if (temp_v0_5 != 0) {
        if ((s32)temp_v0_5 >= 0) {
            var_f1_5 = (f32)temp_v0_5;
        } else {
            var_f1_5 = 2.0f * (f32)((temp_v0_5 >> 1) | (temp_v0_5 & 1));
        }
        if (var_s0 >= 0) {
            var_f0_3 = (f32)var_s0;
        } else {
            var_f0_3 = 2.0f * (f32)(((u32)var_s0 >> 1) | (var_s0 & 1));
        }
        var_f1_6 = var_f1_5 - var_f0_3;
        var_f21 = 0.0f;
        if (var_f1_6 <= 0.0f) {
            var_f1_6 = 0.0f;
        }
        if (!(var_f1_6 >= 2.1474836e9f)) {
            var_v1_3 = (s32)var_f1_6;
        } else {
            var_v1_3 = (s32)(var_f1_6 - 2.1474836e9f) | 0x80000000;
        }
        FIELD(o, u16, 0xBCE) = (u16)var_v1_3;
    }
    temp_a0_5 = D_006E6C70[o->unkB98];
    var_f24_2 = var_f24 + (var_f20 * var_f23 * var_f22 * var_f21);
    if ((s32)temp_a0_5 >= 0) {
        var_f0_4 = (f32)temp_a0_5;
    } else {
        var_f0_4 = 2.0f * (f32)((temp_a0_5 >> 1) | (temp_a0_5 & 1));
    }
    if (!((100.0f * (var_f24_2 / var_f0_4)) < D_00239DC8)) {
        if ((s32)temp_a0_5 >= 0) {
            var_f24_2 = (f32)temp_a0_5;
        } else {
            var_f24_2 = 2.0f * (f32)((temp_a0_5 >> 1) | (temp_a0_5 & 1));
        }
    }
    if ((s32)temp_a0_5 >= 0) {
        var_f0_5 = (f32)temp_a0_5;
    } else {
        var_f0_5 = 2.0f * (f32)((temp_a0_5 >> 1) | (temp_a0_5 & 1));
    }
    if (!(var_f24_2 < var_f0_5)) {
        if (func_001AF540(o) == 1) {
            if (func_006AC4F0(o) == 0) {
                func_005C4260();
            }
        }
        func_0062E2D0(o);
        o->unkBAC = (s32)D_006E6C70[o->unkB98];
        if (!(o->unkBA4 & 0x100)) {
            return 0;
        }
        o->unk544 = 0;
        if (func_001AF540(o) == 1) {
            if (!(o->unkBA4 & 0x10000000)) {
                o->unkBA4 |= 0x10000000;
                func_0034B7D0(0x24, 0, 0);
            }
        }
        if (o->unkBA0 & 8) {
            o->unkBA0 &= ~8;
            switch (o->type) {
            case 0:
                if ((o->isNpc != 0) && (o->unk1E2 != D_00306590.unk1C)) {
                    o->unkBA0 |= 0xC0;
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    func_0082C640(o);
                } else {
                    o->unkBA0 |= 0x40;
                    if (func_001AF4D0() == 1) {
                        o->unkBA0 |= 0x10000;
                    }
                    func_005C5A90(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                }
                break;
            case 1:
                o->unkBA0 |= 0x80;
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                break;
            }
        } else {
            func_0062E2F0(o, 2);
            if ((o->type == 0) && (o->isNpc != 0) && (o->unk1E2 != D_00306590.unk1C)) {
                func_0082C640(o);
            }
        }
        return 1;
    }
    if (!(var_f24_2 >= 2.1474836e9f)) {
        var_s0_2 = (s32)var_f24_2;
    } else {
        var_s0_2 = (s32)(var_f24_2 - 2.1474836e9f) | 0x80000000;
    }
    func_00636440(o, (u32)o->unkBAC, (u32)var_s0_2);
    o->unkBAC = var_s0_2;
    return 0;
}


void func_006465A0(DrawObjFull *o) {
    u8 frame[0x40];
    Thing *temp_v0;
    Thing *temp_v0_2;
    s32 temp_v0_3;
    s32 var_v0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;

    o->unkCA8 = func_005C1240(o);
    temp_s0 = FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0);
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
    temp_a0 = o->act[2];
    if (temp_a0 != 0xD) {
        if (temp_a0 != 0xC) {
            if (temp_a0 != 0xB) {
                if (temp_a0 != 0xA) {
                    if (temp_a0 != 0) {
                        return;
                    }
                    o->act[2] = 0xA;
                    o->unk54F = 0x80;
                    o->unkD10[0] = 1;
                    func_00635920(o);
                    o->unkBA8 = 1.0f;
                    o->unkBC8 = 0;
                    goto block_9;
                }
block_9:
                o->unk54F = 0x80;
                o->act[2] += 1;
                temp_v1 = o->type;
                if (temp_v1 != 1) {
                    if (temp_v1 != 0) {

                    } else {
                        temp_a0_2 = o->unkCDC;
                        if (temp_a0_2 != 0xFF) {
                            temp_v0 = F2_func_0063E0D0((s32) temp_a0_2);
                            if (temp_v0 == NULL) {
                                o->unkCDC = 0xFF;
                                o->unkC4E = 0;
                                o->unkC = 0;
                            } else {
                                func_00346E40(o, 0U, temp_v0, (u16) temp_v0->unk551, (s16 *)(frame + 0x38));
                                o->unkC = (D_00306590.unkC == 0) ? 0xA : 5;
                                var_v0 = (s64) ((s16)((FIELD(frame, u16, 0x3A) - (u16) o->unk92))) / (s16) o->unkC;
                                goto block_26;
                            }
                        } else {
                            o->unkC4E = 0;
                            o->unkC = 0;
                        }
                    }
                } else {
                    temp_v1_2 = o->way;
                    if (temp_v1_2 != 0xE) {
                        if (temp_v1_2 != 0xC) {

                        } else {
                            temp_a0_3 = o->unkCDC;
                            if (temp_a0_3 != 0xFF) {
                                temp_v0_2 = F2_func_0063E0D0((s32) temp_a0_3);
                                if (temp_v0_2 == NULL) {
                                    o->unkCDC = 0xFF;
                                    o->unkC4E = 0;
                                    o->unkC = 0;
                                } else {
                                    func_00346E40(o, 0U, temp_v0_2, (u16) temp_v0_2->unk551, (s16 *)(frame + 0x38));
                                    o->unkC = (D_00306590.unkC == 0) ? 0xA : 5;
                                    var_v0 = (s64) ((s16)((FIELD(frame, u16, 0x3A) - (u16) o->unk92))) / (s16) o->unkC;
                                    goto block_26;
                                }
                            } else {
                                o->unkC4E = 0;
                                o->unkC = 0;
                            }
                        }
                    } else {
                        func_00346CD0((s16 *)((Rot4 *) (frame + 0x38)), o->unk38, o->unkFDC);
                        o->unkC = (D_00306590.unkC == 0) ? 0xA : 5;
                        var_v0 = (s64) ((s16)((FIELD(frame, u16, 0x3A) - (u16) o->unk92))) / (s16) o->unkC;
block_26:
                        o->unkC4E = (s16) var_v0;
                    }
                }
                o->unkBA8 = 1.0f;
                func_005A4490(o, (s32) *D_006F17B0[temp_s0 & 0xFFFF], 0.0f, 10.0f);
                if (FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0) == 0xC) {
                    o->unk548 |= 2;
                    func_0055D070(*D_003967EC[o->unkC7C], FIELD((((u8) o->unkB99 * 4) + (F2_D_007326E0 + (o->unkB9B * 8))), u8 *, 0), 0.0f);
                }
            } else {
                temp_v0_3 = o->unkC;
                if (temp_v0_3 != 0) {
                    o->unkC = temp_v0_3 - 1;
                    o->unk92 += o->unkC4E;
                }
                if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
                    func_001B7310(o, 0x18);
                    o->act[2] += 1;
                }
                if (FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0) == 0xC) {
                    o->unk548 |= 2;
                    func_0055D070(*D_003967EC[o->unkC7C], FIELD((((u8) o->unkB99 * 4) + (F2_D_007326E0 + (o->unkB9B * 8))), u8 *, 0), FIELD(o, f32, 0x204));
                }
            }
        } else {
            o->act[2] = temp_a0 + 1;
            func_0055C520((Thing *) o);
            func_005A4490(o, (s32) FIELD((D_006F17B4 + (FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0) << 5)), s16, 0), 0.0f, -10.0f);
        }
    } else {
        func_0055C030((Thing *) o, o->unkBA8);
        if (!((s8) o->unk204[0xD] & 0x10)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
    }
}


void func_0062E2F0(DrawObjFull *o, u8 how) {
    s32 temp_v1;

    o->unkBA0 &= ~0x48;
    o->unkBA0 |= 0x20;
    o->unkC5E = (D_00306590.unkC == 0) ? 0x8CA0 : 0x4650;
    func_0062EBF0(o, 5);
    if (func_001AF540(o) == 1) {
        func_005C4260();
    }
    if (func_001AF4D0() == 1) {
        o->unkBA0 &= ~0x20;
        o->unkBA0 |= 0x10000;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        func_0064C620(o, 1);
        func_005C5A90(o, 0);
        return;
    }
    func_0062E0F0(o);
    temp_v1 = how & 0xFF;
    o->unkB9C = 2;
    switch (temp_v1) {
    case 0:
        o->act[0] = 3;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    case 1:
        o->act[0] = 3;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    default:
    case 2:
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
    }
    func_0064C620(o, 1);
    func_0062E2D0(o);
}


void func_006319F0(DrawObjFull *o) {
    u8 frame[0xD0];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a3;
    u8 temp_a0;
    u8 *var_a2;

    u8 *var_v0;

    if (o->unkF4[0x4D] == 0xA) {
        func_005AF890((Thing *) o, 0);
        return;
    }
    temp_v0 = func_001ADEF0(1) & 0xFFFF & 3;
    var_a1 = (f32 *)(frame + 0x50);
    var_a0 = 8;
    var_a2 = FIELD(((*D_006E77F0[o->unkF4[0x4A]][temp_v0] * 4) + (u8 *)o->model), u8 *, 0x820);
    do {
        var_a0 -= 1;
        temp_v0_2 = FIELD(var_a2, s32, 4);
        FIELD(var_a1, f32, 0) = FIELD(var_a2, f32, 0);
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
        FIELD(var_a1, s32, 4) = temp_v0_2;
        var_a1 = (f32 *)((u8 *)var_a1 + 8);
    } while (var_a0 > 0);
    v3.x = FIELD(frame, f32, 0x80);
    v3.y = FIELD(frame, f32, 0x84);
    v3.z = FIELD(frame, f32, 0x88);
    FIELD(frame, f32, 0x90) = 0.0f;
    FIELD(frame, s32, 0x94) = 0;
    FIELD(frame, f32, 0x98) = (f32)FIELD(((temp_v0 * 2) + (D_006E77F1 + (o->unkF4[0x4A] * 8))), s8, 0);
    if (o->unkF4[0x57] != 0xFF) {
        var_v0 = func_00631920(o->unkF4[0x56], o->unkF4[0x57]);
    } else {
        var_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
    }
    if (var_v0 != NULL) {
        v2.x = FIELD(var_v0, f32, 0x38) - o->unk38[0];
        v2.y = FIELD(var_v0, f32, 0x3C) - o->unk38[1];
        v2.z = FIELD(var_v0, f32, 0x40) - o->unk38[2];
        func_00191750(&v2.x);
        func_0018F7C0((f32 *)(frame + 0x50));
        func_0018FCA0(v2.x, v2.y, v2.z, (Mat44 *) (frame + 0x50));
        func_001913A0(&v.x, (const f32 *)(frame + 0x90), (const f32 *)(frame + 0x50));
        v3.x += v.x;
        v3.y += v.y;
        v3.z += v.z;
        if (FIELD(var_v0, u8, 2) != 0) {
            if (o->unkF4[0x4D] != 0) {
                func_005AC3D0((Thing *) o, (f32 *)(frame + 0x50), &v3.x, (s32)o->unkF4[0x4D]);
                if (o->unkF4[0x4D] == 1) {
                    func_005AEF10(o, &v3.x);
                }
            }
        } else {
            temp_a0 = o->unkF4[0x4D];
            var_a3 = temp_a0 & 0xFF;
            switch (temp_a0) {
            case 3:
            case 9:
                func_005AC3D0(NULL, (f32 *)(frame + 0x50), &v3.x, 3);
                return;
            case 1:
            case 6:
            case 0xC:
                var_a3 = temp_a0 & 0xFF;
            case 0xD:
                func_005AC3D0((Thing *) o, (f32 *)(frame + 0x50), &v3.x, var_a3);
                return;
            }
        }
    }
}


void func_006321D0(DrawObjFull *o) {
    f32 temp_f20;
    s32 temp_v1;
    s64 temp_a1;
    u8 temp_a0;
    u8 temp_a2_2;
    u8 temp_a5;
    u8 temp_s1;

    u8 temp_s1_2;

    temp_f20 = func_00191690(o->unkD80);
    temp_a5 = o->unk54F;
    temp_a1 = (s16)(func_00346C50(o->unk38, o->unkD74));
    if (temp_a5 != 0x15) {
        temp_v1 = o->unkBA0;
        if (temp_v1 & 0x40000) {
            if (o->act[0] == 2) {
                switch (o->act[1]) {
                case 0x32:
                    if (temp_f20 <= F2_D_002492A4) {
                        if (o->act[2] < 0x14) {
                            o->act[0] = 2;
                            o->act[1] = 1;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        } else if (D_006E5940[(u16)o->unkCA8].flags & 8) {
                            temp_s1 = o->act[3];
                            o->act[0] = 2;
                            o->act[1] = 2;
                            o->act[2] = 0x1E;
                            o->act[3] = 0;
                            func_00635920(o);
                            o->act[3] = temp_s1;
                        }
                    }
                    break;
                case 1:
                    if (!(temp_f20 < F2_D_002492A4)) {
                        o->act[0] = 2;
                        o->act[1] = 0x32;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                    }
                    break;
                case 2:
                    if ((D_006E5940[(u16)o->unkCA8].flags & 8) && (o->unkD90 != 0) && !(temp_f20 < F2_D_002492A4)) {
                        temp_s1_2 = o->act[3];
                        o->act[0] = 2;
                        o->act[1] = 0x32;
                        o->act[2] = 0x14;
                        o->act[3] = 0;
                        func_00635920(o);
                        o->act[3] = temp_s1_2;
                    }
                    break;
                }
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        } else {
            temp_a0 = o->act[0];
            if (temp_a0 == 1) {
                temp_a2_2 = o->act[1];
                switch (temp_a2_2) {
                case 0xCD:
                case 0xD0:
                case 0xD1:
                    if (o->unkD90 == 0) {
                        if (temp_a2_2 != 0xCD) {
                            o->act[0] = 1;
                            o->act[1] = 0xCD;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (temp_f20 < 0.5f) {
                        if (temp_a2_2 != 0xCD) {
                            o->act[0] = 1;
                            o->act[1] = 0xCD;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (((s16)(func_00346EF0(o->unk92, (s16)temp_a1))) == 1) {
                        if (o->act[0] == 1) {
                            if (o->act[1] != 0xD1) {
                                goto block_36;
                            }
                        } else {
block_36:
                            o->act[0] = 1;
                            o->act[1] = 0xD1;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (o->act[0] == 1) {
                        if (o->act[1] != 0xD0) {
                            o->act[0] = 1;
                            o->act[1] = 0xD0;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            return;
                        }
                    } else {
                        o->act[0] = 1;
                        o->act[1] = 0xD0;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        return;
                    }
                    break;
                case 0x81:
                case 0x82:
                case 0x83:
                    if (o->unkD90 == 0) {
                        if (temp_a2_2 != 0x81) {
                            o->act[0] = 1;
                            o->act[1] = 0x81;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (temp_f20 < 0.5f) {
                        if (temp_a2_2 != 0x81) {
                            o->act[0] = 1;
                            o->act[1] = 0x81;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (((s16)(func_00346EF0(o->unk92, (s16)temp_a1))) == 1) {
                        if (o->act[0] == 1) {
                            if (o->act[1] != 0x83) {
                                goto block_57;
                            }
                        } else {
block_57:
                            o->act[0] = 1;
                            o->act[1] = 0x83;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (o->act[0] == 1) {
                        if (o->act[1] != 0x82) {
                            o->act[0] = 1;
                            o->act[1] = 0x82;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            return;
                        }
                    } else {
                        o->act[0] = 1;
                        o->act[1] = 0x82;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        return;
                    }
                    break;
                case 0x74:
                case 0x75:
                case 0x76:
                case 0x77:
                case 0x78:
                case 0x79:
                case 0x7A:
                case 0x7B:
                case 0x7C:
                    if (o->unkD90 == 0) {
                        if (temp_a2_2 != 0x74) {
                            o->act[0] = 1;
                            o->act[1] = 0x74;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else if (temp_f20 < 0.5f) {
                        if (func_00191A70((f32)o->unkD8E) < 128.0f) {
                            if (o->act[0] == 1) {
                                if (o->act[1] != 0x74) {
                                    goto block_73;
                                }
                            } else {
block_73:
                                o->act[0] = 1;
                                o->act[1] = 0x74;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                            }
                        } else if (o->unkD8E >= 0) {
                            if (o->act[0] == 1) {
                                if (o->act[1] != 0x76) {
                                    goto block_78;
                                }
                            } else {
block_78:
                                o->act[0] = 1;
                                o->act[1] = 0x76;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                            }
                        } else if (o->act[0] == 1) {
                            if (o->act[1] != 0x75) {
                                goto block_82;
                            }
                        } else {
block_82:
                            o->act[0] = 1;
                            o->act[1] = 0x75;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else {
                        if (((((((s16)(func_00346C50(o->unk38, o->unkD74))) - o->unk92) + 0x4000) & 0xFFFF) >= 0x8000) && ((((o->unkD8C - o->unk92) + 0x4000) & 0xFFFF) < 0x8000)) {
                            if (o->act[1] != 0x7A) {
                                o->act[0] = 1;
                                o->act[1] = 0x7A;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                            }
                        } else if (o->act[1] != 0x77) {
                            o->act[0] = 1;
                            o->act[1] = 0x77;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            return;
                        }
                    }
                    break;
                default:
                    if (temp_a5 == 0x16) {
                        if (o->unkD90 != 0) {
                            if (temp_f20 < 0.5f) {
                                goto block_95;
                            }
                            if ((((((s16)(func_00346C50(o->unk38, o->unkD74))) - o->unk92) + 0x4000) & 0xFFFF) <= 0x8000) {
                                if (o->act[1] != 0x9B) {
                                    o->act[0] = 1;
                                    o->act[1] = 0x9B;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                }
                            } else if (o->act[1] != 0x9E) {
                                o->act[0] = 1;
                                o->act[1] = 0x9E;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                            }
                        } else {
block_95:
                            if (temp_a2_2 != 0x98) {
                                o->act[0] = 1;
                                o->act[1] = 0x98;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                                return;
                            }
                        }
                    } else {
                        switch (temp_a2_2) {
                        case 0x4A:
                        case 0x4B:
                        case 0x4C:
                        case 0x4D:
                        case 0x4E:
                        case 0x4F:
                        case 0x50:
                        case 0x51:
                        case 0x52:
                        case 0x53:
                        case 0x54:
                        case 0x55:
                            if (o->unkD90 == 0) {
                                if (temp_a2_2 != 0x4A) {
                                    o->act[0] = 1;
                                    o->act[1] = 0x4A;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                }
                            } else if (temp_f20 < 0.5f) {
                                if (func_00191A70((f32)o->unkD8E) < 128.0f) {
                                    if (o->act[0] == 1) {
                                        if (o->act[1] != 0x4A) {
                                            goto block_116;
                                        }
                                    } else {
block_116:
                                        o->act[0] = 1;
                                        o->act[1] = 0x4A;
                                        o->act[2] = 0;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                    }
                                } else if (o->unkD8E >= 0) {
                                    if (o->act[0] == 1) {
                                        if (o->act[1] != 0x4C) {
                                            goto block_121;
                                        }
                                    } else {
block_121:
                                        o->act[0] = 1;
                                        o->act[1] = 0x4C;
                                        o->act[2] = 0;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                    }
                                } else if (o->act[0] == 1) {
                                    if (o->act[1] != 0x4B) {
                                        goto block_125;
                                    }
                                } else {
block_125:
                                    o->act[0] = 1;
                                    o->act[1] = 0x4B;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                }
                            } else if (temp_f20 < D_00239DFC) {
                                if (((((((s16)(func_00346C50(o->unk38, o->unkD74))) - o->unk92) + 0x4000) & 0xFFFF) >= 0x8000) && ((((o->unkD8C - o->unk92) + 0x4000) & 0xFFFF) < 0x8000)) {
                                    if (o->act[1] != 0x53) {
                                        o->act[0] = 1;
                                        o->act[1] = 0x53;
                                        o->act[2] = 0;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                    }
                                } else if (o->act[1] != 0x4D) {
                                    o->act[0] = 1;
                                    o->act[1] = 0x4D;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                }
                            } else if (temp_a2_2 != 0x50) {
                                o->act[0] = 1;
                                o->act[1] = 0x50;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                                return;
                            }
                            break;
                        default:
                            if (o->unkD90 == 0) {
                                if ((temp_a0 != 1) || (temp_a2_2 != 0)) {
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
                            } else if (temp_f20 < 0.5f) {
                                if (func_00191A70((f32)o->unkD8E) < (f32)(!(temp_v1 & 0x20) ? 0x100 : 0x40)) {
                                    if ((o->act[0] != 1) || (o->act[1] != 0)) {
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
                                } else if (o->unkD8E >= 0) {
                                    if (o->act[0] == 1) {
                                        if (o->act[1] != 2) {
                                            o->act[0] = 1;
                                            o->act[1] = 2;
                                            o->act[2] = 0;
                                            o->act[3] = 0;
                                            func_00635920(o);
                                            return;
                                        }
                                    } else {
                                        o->act[0] = 1;
                                        o->act[1] = 2;
                                        o->act[2] = 0;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                        return;
                                    }
                                } else if ((o->act[0] != 1) || (o->act[1] != 1)) {
                                    o->act[0] = 1;
                                    o->act[1] = 1;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                    return;
                                }
                            } else if (temp_f20 < 3.5f) {
                                if (((((((s16)(func_00346C50(o->unk38, o->unkD74))) - o->unk92) + 0x4000) & 0xFFFF) >= 0x8000) && ((((o->unkD8C - o->unk92) + 0x4000) & 0xFFFF) < 0x8000) && !(o->unkBA0 & 0x20)) {
                                    if (o->act[1] != 9) {
                                        o->act[0] = 1;
                                        o->act[1] = 9;
                                        o->act[2] = 0;
                                        o->act[3] = 0;
                                        func_00635920(o);
                                        return;
                                    }
                                } else if (o->act[1] != 3) {
                                    o->act[0] = 1;
                                    o->act[1] = 3;
                                    o->act[2] = 0;
                                    o->act[3] = 0;
                                    func_00635920(o);
                                    return;
                                }
                            } else if (temp_a2_2 != 6) {
                                o->act[0] = 1;
                                o->act[1] = 6;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
}


f32 func_00636540(void) {
    return bits_float((s32)float_bits(F2_func_0063BCD0((u8 *)&D_00476DD0[D_0048BF60.unk1D])));
}


void func_00636AD0(DrawObjFull *o, s32 a1) {
    f32 var_f13;
    f32 var_f13_2;

    s32 temp_s0;

    temp_s0 = (((((s16)(func_00346C50(o->unk38, (const f32 *)(FIELD(o->model, s32, 0x874) + 0x30)))) - o->unk92) + 0x4000) & 0xFFFF) < 0x8000;
    if (o->unk544 == 0) {
        if (!(o->unkBA0 & 0x20)) {
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0xA;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                func_0062E1E0(o, 0xA);
            }
            switch (o->unk520) {
            case 0x1043:
                func_0055C030((Thing *) o, 1.0f);
                break;
            case 0x1044:
                func_0055C030((Thing *) o, 1.0f);
                break;
            default:
                func_0055C520((Thing *) o);
                if (temp_s0 != 0) {
                    if (a1 != 0) {
                        var_f13 = 0.0f;
                    } else {
                        var_f13 = 10.0f;
                    }
                    func_005A4490(o, 0x1043, 0.0f, var_f13);
                } else {
                    if (a1 != 0) {
                        var_f13_2 = 0.0f;
                    } else {
                        var_f13_2 = 10.0f;
                    }
                    func_005A4490(o, 0x1044, 0.0f, var_f13_2);
                }
                break;
            }
        } else {
            goto block_20;
        }
    } else {
block_20:
        o->act[0] = 3;
        o->act[1] = (temp_s0 == 0) ? 0x10 : 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
    }
    o->act[3] = a1 != 0;
    func_0064C620(o, 1);
}


void func_00638C00(DrawObjFull *obj, s32 kind) {
    f32 *temp_a0;
    f32 *temp_a1;
    s32 var_a1;
    u32 var_a3;
    u8 *var_v0;
    u8 *var_v0_2;
    s32 temp_a4;

    temp_a4 = obj->kind;
    if ((D_0048BF60.unk2B == 0) || (D_0048BF60.unk28 != 0)) {
        obj->active = 1;
        obj->kind = temp_a4;
        obj->unk6 = temp_a4;
        obj->unkB98 = kind;
        obj->type = 0;
        obj->update = func_006399A0;
        obj->draw = (void (*)(DrawObjFull *)) D_00341EB0;
        var_a1 = 0;
        obj->model = (ObjModel *) &D_0047F4D0[obj->kind];
        obj->unk30 = obj->unkB98;
        while (var_a1 < (u16) FIELD(obj->model, u16, 0x812)) {
            obj->unkF4[var_a1] = 1;
            var_a1 += 1;
        }
        if (obj->unk54D != 1) {
            obj->unkF4[1] = 0;
            var_a3 = 0;
            if (obj->unkBB4 != 0) {
                do {
                    var_a1 = obj->unkBB4;
                    if ((1 << var_a3) & FIELD((D_006E2490 + (var_a1 * 0x14)), s32, -4)) {
                        obj->unkF4[var_a3] = 0;
                    }
                    var_a3 += 1;
                } while (var_a3 < 0x20U);
            }
        }
        if (obj->unkBB4 != 0) {
            func_00637D30(obj);
        } else {
            obj->unkB99 = F2_D_00249E30[obj->unkB98];
            obj->unk546 = F2_D_00728760[obj->unkB98];
            if (func_001AF500() == 1) {
                obj->unk546 = (s16) (s32) ((f32) obj->unk546 * F2_D_00728450[F2_D_00308093 & 3]);
            }
            obj->unk544 = obj->unk546;
            temp_a0 = D_006E6CB0[obj->unkB98];
            obj->unkB4[0] = FIELD(temp_a0, f32, 0);
            obj->unkB4[1] = temp_a0[1];
            obj->unkB4[2] = temp_a0[2];
            obj->unkAA8 = F2_D_007285A0[obj->unkB98];
            obj->unkBC4 = 1.0f;
            obj->unkBC0 = 1.0f;
        }
        if (*D_002F88D0 != 0) {
            obj->unk544 = FIELD((D_002FC4DA + (obj->kind * 0x10C)), s16, 0);
            obj->unkB9B = FIELD((D_002FC4DD + (obj->kind * 0x10C)), u8, 0);
            obj->unkC7C = FIELD((D_002FC4FE + (obj->kind * 0x10C)), u8, 0);
            obj->unkCA8 = func_005C1240(obj);
        }
        obj->unk550[1] = 0xB;
        obj->unk552 = 0x15;
        func_0062E0F0(obj);
        obj->unkB9C = obj->unkB9B;
        obj->unkA8 = 0;
        obj->unkAC = 0;
        obj->unkB0 = 0;
        obj->motions[0] = D_004BBA40;
        if ((u8) obj->unkB99 != 0) {
            var_v0 = D_004B7BA0;
        } else {
            var_v0 = D_004B9AF0;
        }
        obj->motions[1] = var_v0;
        obj->motions[2] = (u8 *)D_004A8180 + (obj->unkB98 * 0x1F48);
        obj->motions2[0] = D_004BBA40;
        if ((u8) obj->unkB99 != 0) {
            var_v0_2 = D_004B7BA0;
        } else {
            var_v0_2 = D_004B9AF0;
        }
        obj->motions2[1] = var_v0_2;
        obj->motions2[2] = (u8 *)D_004A8180 + (obj->unkB98 * 0x1F48);
        obj->unk524 = 5;
        obj->unkD8[2] = 0.0f;
        obj->unkD8[1] = 0.0f;
        obj->unkD8[0] = 0.0f;
        obj->unkE4[2] = 0.0f;
        obj->unkE4[1] = 0.0f;
        obj->unkE4[0] = 0.0f;
        obj->unkF0 = 1.0f;
        obj->unk1A8 = (s32) D_006E7C30[obj->unkB98];
        temp_a1 = *D_006E7C50[obj->unkB98];
        obj->unk1AC[0] = FIELD(temp_a1, f32, 0);
        obj->unk1AC[1] = FIELD(temp_a1, f32, 4);
        obj->unk1B4[0] = FIELD(temp_a1, f32, 8);
        obj->unk1B4[1] = FIELD(temp_a1, f32, 0xC);
        obj->unk1BC[0] = obj->unk1AC[0];
        obj->unk1BC[1] = obj->unk1AC[1];
        obj->unk1C4[0] = obj->unk1B4[0];
        obj->unk1C4[1] = obj->unk1B4[1];
        obj->unkCB8 = (s32) *D_006E7C50[obj->unkB98];
        obj->unkAB0 = D_0023AE88;
        obj->unk1D8 = *D_006E7C70[obj->unkB98];
        obj->unk1DC = obj->unkAEC;
        obj->unkD90 = 0;
        obj->unkD80[0] = 0.0f;
        obj->unkD80[1] = 0.0f;
        obj->unkD80[2] = 0.0f;
        obj->unkD8E = 0;
        func_005A5FC0(obj);
        obj->unk199 = func_006BC9D0(obj);
    } else if (D_00306590.unk18 == 0) {
        func_005A5FC0(obj);
        if ((obj->unkD94[0] != 0.0f) || (obj->unkD94[1] != 0.0f) || (obj->unkD94[2] != 0.0f) || (obj->unkDA0 != 0)) {
            obj->unk38[0] = obj->unkD94[0];
            obj->unk38[1] = obj->unkD94[1];
            obj->unk38[2] = obj->unkD94[2];
            obj->unk92 = obj->unkDA0;
        }
        obj->unkD90 = 0;
        obj->unkD80[0] = 0.0f;
        obj->unkD80[1] = 0.0f;
        obj->unkD80[2] = 0.0f;
        obj->unkD8E = 0;
    }
    obj->unkBA4 |= 2;
    obj->unkBA4 &= 0xFFFF3FFF;
    obj->unkCEC = 0;
    obj->unkCF0 = 0;
    obj->unkCE8 = -1U;
}


void func_00637D30(DrawObjFull *obj) {
    f32 temp_f0;
    s16 temp_s0;
    s32 temp_a6;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v1_3;

    u16 (*var_s3)[6];
    u16 temp_v1_2;
    var_s3 = D_00358F00;
    if (obj->unkBB4 != 0) {
        temp_s2 = (obj->unkBB4 & 0xFFFF) - 1;
loop_4:
        temp_v1_2 = var_s3[0][0];
        if (temp_v1_2 != 0x3E7) {
            if (temp_v1_2 != temp_s2) {
                var_s3 += 1;
                goto loop_4;
            }
        }
        temp_v1_3 = FIELD(var_s3, u8, 3) & 7;
        temp_s1 = temp_v1_3 * 4;
        temp_s0 = *D_006E6C10[temp_v1_3];
        obj->unk546 = temp_s0 + ((s32)(func_001ADEF0(0) & 0xFFFF) % (s32)((FIELD(&F2_D_007284A2[temp_s1], s16, 0) - temp_s0) + 1));
        if (func_001AF500() == 1) {
            obj->unk546 = (s16)(s32)((f32)obj->unk546 * F2_D_00728450[F2_D_00308093 & 3]);
        }
        temp_a6 = temp_s2 * 0x14;
        obj->unk544 = (s16)(s32)((f32)obj->unk546 * F2_D_00249E20[FIELD(var_s3, u8, 4) & 7]);
        FIELD(obj, u8, 0xBD2) = (u8)FIELD(var_s3, u8, 5);
        obj->unkBC0 = F2_D_00728460[FIELD(var_s3, u8, 6) & 7];
        obj->unkBC4 = FIELD(var_s3, f32, 8);
        obj->unkB99 = (s8)FIELD((F2_D_00724142 + temp_a6), u8, 0);
        obj->unkAA8 = FIELD(((u8 *)F2_D_0072414C + temp_a6), f32, 0);
        temp_f0 = FIELD(((u8 *)D_006E2498 + temp_a6), f32, 0);
        obj->unkB4[2] = temp_f0;
        obj->unkB4[1] = temp_f0;
        obj->unkB4[0] = temp_f0;
    }
}


void func_006391E0(DrawObjFull *p) {
    s32 var_v1;

    p->unk1E2 = D_00306590.unk1C;
    p->visible = 1;
    if (func_001AF4D0() == 1) {
        if (p->isNpc == 0) {
            func_005811A0();
            F2_func_0068B8E0();
        }
        F2_func_007E98E0();
    }
    if ((p->unkB98 == 2) && (p->isNpc == 0)) {
        func_006B9BE0();
        func_006B9CC0(p->unk1E2);
    }
    if (p->unkAB8 != 0) {
        func_0061D7A0(p, 1);
        func_0064C620(p, 3);
        func_0064C620(p, 1);
        return;
    }
    switch (p->act[0]) {
    case 4:
        var_v1 = p->unkBA4 | 4;
        p->unkBA4 = var_v1;
        break;
    default:
    case 1:
    case 2:
    case 3:
    case 5:
        if (p->unk54F == 0x28) {
            var_v1 = p->unkBA4 | 4;
            p->unkBA4 = var_v1;
            return;
        }
        if (p->unkBA0 & 0x100000) {
            func_00635780(0);
            func_0064C620(p, 1);
            return;
        }
        if (p->unkBA0 & 0x70) {
            func_005C5A90(p, 0);
            p->unk54F = 0xA0;
            p->act[0] = 4;
            p->act[1] = 8;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            p->unkBA0 |= 0x400000;
            func_0064C620(p, 1);
            return;
        }
        if ((p->unk544 == 0) && !(p->unkBA0 & 8)) {
            func_0062E1E0(p, 0);
            return;
        }
        var_v1 = p->unkBA4 | 4;
        if (p->unkBA4 & 1) {
            p->unkBA4 &= ~1;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            func_00635920(p);
            func_0064C620(p, 1);
            return;
        }
        p->unkBA4 = var_v1;
        break;
    }
}


void func_00640BB0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        func_0062E0F0(o);
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        o->unk38[0] = o->unkABC[0];
        o->unk38[1] = o->unkABC[1];
        o->unk38[2] = o->unkABC[2];
        func_00635920(o);
        func_00633CB0(o, 0, (D_00306590.unkC == 0) ? 0x1E : 0xF);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4490(o, (s32)((s16)(((o->act[1] == 0x45) ? 0x205D : 0x205E))), 0.0f, 6.0f);
        func_0055C4E0((Thing *) o);
        o->unkC40[2] = o->unkACC;
        break;
    case 2:
        func_0055C030((Thing *) o, o->unkBA8);
        o->unkC40[2] = o->unkC40[2] - func_00191A70(o->unk4E4[1]);
        if (o->unkC40[2] <= 0.0f) {
            o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
        }
        break;
    }
}


void func_00641A90(DrawObjFull *o) {
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f13_3;
    f32 var_f13_4;
    s16 temp_v1;

    s32 var_v1;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
        o->unk520 = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unkABC[1];
        o->unkC4C = (s16)o->unkAC8;
        if (o->unkAB9 == 0xE) {
            temp_f20 = (50.0f + o->unkC34[1]) - o->unk38[1];
            temp_f1 = (20.0f + func_00191A70(temp_f20)) / 50.0f;
            if (!(temp_f1 >= 2.1474836e9f)) {
                var_v1 = (s32)temp_f1;
            } else {
                var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
            }
            o->unkC = (s16)var_v1;
            if (o->unkC == 0) {
                o->act[2] = 3;
                goto block_44;
            }
            o->act[2] = 1;
            if (temp_f20 < 0.0f) {
                if (o->unk520 != 0x205E) {
                    func_0055C520((Thing *) o);
                    if (o->unk520 == 0x205C) {
                        var_f13 = 0.0f;
                    } else {
                        var_f13 = 6.0f;
                    }
                    func_005A4490(o, 0x205E, 0.0f, var_f13);
                }
                func_0055C4E0((Thing *) o);
            } else {
                if (o->unk520 != 0x205D) {
                    func_0055C520((Thing *) o);
                    if (o->unk520 == 0x205C) {
                        var_f13_2 = 0.0f;
                    } else {
                        var_f13_2 = 6.0f;
                    }
                    func_005A4490(o, 0x205D, 0.0f, var_f13_2);
                }
                func_0055C4E0((Thing *) o);
            }
            return;
        }
block_44:
        if (o->act[1] == 0x5E) {
            o->unk38[1] = 50.0f + o->unkC34[1];
        }
        o->unkBA8 = 1.0f;
        func_0055C520((Thing *) o);
        switch (o->act[1]) {
        case 0x35:
            if (o->unk520 == 0x205C) {
                var_f13_3 = 0.0f;
            } else {
                var_f13_3 = 6.0f;
            }
            func_005A4490(o, 0x2060, 0.0f, var_f13_3);
            break;
        case 0x5E:
            func_005A4490(o, 0x2061, 0.0f, 6.0f);
            break;
        case 0x63:
            if (o->unk520 == 0x205C) {
                var_f13_4 = 0.0f;
            } else {
                var_f13_4 = 10.0f;
            }
            func_005A4880(o, 0.0f, var_f13_4, (s16 *) F2_D_0071DCF8);
            break;
        }
        break;
    case 1:
        if ((((s8)(func_0055C030((Thing *) o, o->unkBA8))) == 1) && (temp_v1 = o->unkC - 1, o->unkC = temp_v1, (((s16)(temp_v1)) == 0))) {
            o->act[2]++;
        }
        break;
    case 2:
        o->act[2]++;
        goto block_44;
    case 3:
        if (func_0055C030((Thing *) o, o->unkBA8) != 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_0055C520((Thing *) o);
        NO_STEP(o);
        switch (o->act[1]) {
        case 0x35:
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
        case 0x5E:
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
        case 0x63:
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        }
        break;
    }
}


void func_006421F0(DrawObjFull *o) {
    f32 temp_f0;

    s32 var_v1;

    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 |= 0x01000000;
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
        o->unk92 = ((s16)(o->act[3])) << 8;
        o->act[2] = 1;
    case 1:
        o->act[2]++;
        if (o->unkBA0 & 0x01000000) {
            o->unkBA0 &= 0xFEFFFFFF;
            if (func_001AF510() == 1) {
                if (func_001AF0A0() == 0) {
                    F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
                }
            } else {
                F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
            }
        }
        func_0055C520((Thing *) o);
        temp_f0 = func_0067DAF0(o->unkCB0);
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f0;
        } else {
            var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        if (var_v1 != 0xC8) {
            func_005A4880(o, 0.0f, 10.0f, (s16 *) F2_D_0071DF20);
            return;
        }
        func_005A4880(o, 0.0f, 10.0f, (s16 *) D_006DC3F0);
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
            o->act[2]++;
            F2_func_0068AA90((s32)o->unkCB0, (s32)o->kind);
            o->unkCB0 = 0;
        }
        break;
    case 3:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        NO_STEP(o);
        break;
    }
}


void func_00645C10(DrawObjFull *o) {
    f32 var_f13;

    s16 temp_v0;

    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        o->act[2] = 0;
        func_0063C1B0(o, 0);
        if ((o->unkABA != 0) && (o->type == 0)) {
            func_001AF240((s32)o->kind);
        }
        o->unkBA0 |= 0x02000000;
        if (o->act[1] != 0x67) {
            return;
        }
        func_00540260((Thing *) o, (u8)o->unkABB);
        break;
    case 1:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[3] = 2;
            o->unkC = 0;
            o->unk54F = 0xA;
            return;
        }
        break;
    case 2:
        o->unk54F = 0xA;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520((Thing *) o);
        o->act[2] = 0;
        o->unkC40[2] = o->unkACC;
        func_0055C520((Thing *) o);
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x2051, 0.0f, var_f13);
        func_0055C4E0((Thing *) o);
        o->act[3]++;
        o->unkC = (D_00306590.unkC == 0) ? 0x1E : 0xF;
        break;
    case 3:
        temp_v0 = o->unkC;
        if (temp_v0 == 0) {
            o->act[3] = (((((u16)o->unk92 - (u16)FIELD(o, s16, 0xAC8)) + 0x4000) & 0xFFFF) < 0x8000) ? 4 : 6;
            o->act[2] = 0;
            func_0055C520((Thing *) o);
            return;
        }
        o->unkC = temp_v0 - 1;
        func_0055C030((Thing *) o, 1.0f);
        break;
    case 4:
        if (o->type == 0) {
            if (o->unkABA != 0) {
                if (!((f32)o->unkC++ < FIELD((D_006E78FC + (o->unkAB9 * 0x10)), f32, 0))) {
                    o->act[3]++;
                    func_00637B90(o);
                }
            }
        }
    case 5:
        func_0063A5F0(o);
        o->unk54F = 0xA;
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= 0xFDFFFFFF;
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
            o->act[3] = 8;
            func_00633D00(o, 0xFF, (D_00306590.unkC == 0) ? 0x1E : 0xF);
        }
        break;
    case 6:
        if (o->type == 0) {
            if (o->unkABA != 0) {
                if (!((f32)o->unkC++ < FIELD((D_006E78FC + (o->unkAB9 * 0x10)), f32, 0))) {
                    o->act[3]++;
                    func_00637B90(o);
                }
            }
        }
    case 7:
        func_0063ACD0(o);
        o->unk54F = 0xA;
        o->unkC40[2] += o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
            if (o->unkABA == 0) {
                o->unkBA0 &= 0xFDFFFFFF;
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
            o->act[3] = 8;
            func_00633D00(o, 0xFF, (D_00306590.unkC == 0) ? 0x1E : 0xF);
        }
        break;
    case 8:
        if (o->type == 1) {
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
        if (o->unkCF0 == 0) {
            func_006373F0(o);
        }
        break;
    }
}


void func_006474A0(DrawObjFull *o) {
    f32 var_f13;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 var_a3;
    u8 temp_a0_5;
    u8 temp_s0;
    u8 temp_v1;

    u8 var_v1;

    temp_s0 = FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0);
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
    if (!(o->unkBA0 & 0x80000000)) {
        var_v1 = 1;
        if (func_00191A70((f32)o->unkBC8) <= (f32)0x1555) {
            goto block_7;
        }
        var_v1 = 2;
        if (o->unkBC8 > 0) {
            o->unkBCD = 0;
        } else {
block_7:
            o->unkBCD = var_v1;
        }
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->unk54F = 0x80;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->unkBA8 = 1.0f;
            if (func_001AF540(o) == 1) {
                if ((u16)o->unkCA8 != 0) {
                    D_00389695[0] = 1;
                    D_00389658 += 1;
                } else {
                    D_00389660 += 1;
                }
            }
        case 0x14:
            o->unkD32 = 1;
            o->unkBA8 = 1.0f;
            if (o->act[1] != 0xE) {
                func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17BA + ((temp_s0 & 0xFFFF) << 5))), s16, 0), 0.0f, 4.0f);
            } else {
                func_005A4880(o, 0.0f, 10.0f, (s16 *)((u8 *)D_006DC440 + ((o->unkBCD + 7) * 8)));
            }
            o->act[3] = 0;
            o->unkC = 0;
            o->act[2]++;
            if (o->unkB98 == 0) {
                o->unk31[1] = (D_00306590.unkC == 0) ? 0xA : 5;
                return;
            }
            break;
        case 0x15:
            temp_v1 = o->unkF4[0x22];
            temp_s1 = func_0055C030((Thing *) o, o->unkBA8) & 0xFF;
            var_a3 = 0;
            if (temp_v1 != 0) {
                o->unkF4[0x22] = 0;
                if ((o->unkF4[0x23] == 0xFF) && (o->unkF4[0x24] == 0xFF) && (o->unkF4[0x25] == 0xFF) && (o->unkF4[0x26] == 0xFF)) {
                    var_a3 = ((temp_v1 & 0xFF) + 1) & 0xFF;
                } else {
                    var_a3 = 1;
                }
            }
            temp_s0_2 = temp_s0 & 0xFFFF;
            temp_a0_2 = var_a3 & 0xFF;
            if (temp_s0_2 != 5) {
                temp_a0_3 = var_a3 & 0xFF;
                if (temp_s0_2 != 4) {
                    temp_a0_4 = var_a3 & 0xFF;
                    switch (temp_s0_2) {
                    case 0:
                        if ((var_a3 != 0) && (o->unkBCD != 2) && ((temp_a0_5 = o->unkB98, (temp_a0_5 != 0)) || (o->unk1E4 < 40.0f))) {
                            if (temp_a0_5 == 0) {
                                if (o->unk1E4 < 32.0f) {
                                    func_001B7250(o, (func_001ADEF0(1) & 0xFFFF & 1) + 3);
                                }
                            }
                            func_0055C520((Thing *) o);
                            if (o->unkB98 == 0) {
                                var_f13 = 20.0f;
                            } else {
                                var_f13 = 10.0f;
                            }
                            func_005A4490(o, 0x307B, 0.0f, var_f13);
                            o->act[2] = 0x19;
                        }
                        break;
                    case 1:
                        switch (temp_a0_4) {
                        case 1:
                        case 3:
                            break;
                        case 2:
                            o->act[2] = 0x16;
                            o->unkF4[0x21] |= 1;
                            func_00634260(o, 5);
                            break;
                        }
                        break;
                    }
                } else {
                    switch (temp_a0_3) {
                    case 3:
                        break;
                    case 1:
                        o->unkF4[0x21] &= 0xFE;
                        func_005A9960((Thing *) o, 0x7A, 0);
                        o->act[2] = 0x18;
                        if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
                            o->unkBA0 |= 0x80000000;
                            func_0062CDA0(o);
                        }
                        break;
                    case 2:
                        o->act[2] = 0x16;
                        o->unkF4[0x21] |= 1;
                        if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
                            o->unkBA0 |= 0x80000000;
                            func_0062CDA0(o);
                        }
                        break;
                    }
                }
            } else {
                switch (temp_a0_2) {
                case 3:
                    break;
                case 1:
                    if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
                        o->unkBA0 |= 0x80000000;
                        func_0062CDA0(o);
                    }
                    break;
                case 2:
                    o->act[2] = 0x16;
                    o->unkF4[0x21] |= 1;
                    if ((o->type == 0) && (o->kind == D_0048BF60.unk1D)) {
                        o->unkBA0 |= 0x80000000;
                        func_0062CDA0(o);
                    }
                    break;
                }
            }
            if ((temp_s1 & 0xFF) == 1) {
                switch (temp_s0_2) {
                case 0:
                    if (o->type == 0) {
                        if ((o->unkB98 == 0) && (o->unkBCD != 2)) {
                            func_005A4880(o, 0.0f, 0.0f, (s16 *) F2_D_0071DF78);
                            o->act[2] = 0x19;
                            return;
                        }
                        if (o->kind == D_0048BF60.unk1D) {
                            if (o->ctrl.cur & 0x440) {
                                o->act[0] = 2;
                                o->act[1] = 1;
                                o->act[2] = 0;
                                o->act[3] = 0;
                                func_00635920(o);
                                return;
                            }
                            o->unk54F = 0;
                            o->unk548 &= ~1;
                            o->act[0] = 1;
                            o->act[1] = 0;
                            o->act[2] = 1;
                            o->act[3] = 0;
                            func_00635920(o);
                            func_005A4490(o, 0x2051, 0.0f, 10.0f);
                            func_0055C4E0((Thing *) o);
                            func_0064C620(o, 1);
                            return;
                        }
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        return;
                    }
                    o->unk54F = 0;
                    o->unk548 &= ~1;
                    o->act[0] = 1;
                    o->act[1] = 0;
                    o->act[2] = 1;
                    o->act[3] = 0;
                    func_00635920(o);
                    func_005A4490(o, 0x2051, 0.0f, 10.0f);
                    func_0055C4E0((Thing *) o);
                    func_0064C620(o, 1);
                    return;
                case 4:
                default:
                case 5:
                    func_00556A00(o);
                    return;
                }
            }
            break;
        case 0x16:
            o->act[2]++;
            switch ((temp_s0 & 0xFFFF)) {
            case 1:
                func_005A4490(o, (s32)((s16)((o->unkBCD + 0x300B))), 0.0f, 6.0f);
                return;
            case 4:
                func_005A4490(o, (s32)((s16)((o->unkBCD + 0x302E))), 0.0f, 6.0f);
                return;
            case 5:
                func_005A4490(o, (s32)((s16)((o->unkBCD + 0x303C))), 0.0f, 6.0f);
                return;
            }
            break;
        case 0x17:
            if (((s8)(func_0055C030((Thing *) o, 1.0f))) > 0) {
                func_00556A00(o);
                return;
            }
            break;
        case 0x18:
            if ((func_0055C030((Thing *) o, o->unkBA8) & 0xFF) == 1) {
                if (o->kind == D_0048BF60.unk1D) {
                    o->act[0] = 2;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return;
                }
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            break;
        case 0x19:
            if (((s8)(func_0055C030((Thing *) o, 1.0f))) > 0) {
                if (o->kind == D_0048BF60.unk1D) {
                    if (o->ctrl.cur & 0x440) {
                        o->act[0] = 2;
                        o->act[1] = 1;
                        o->act[2] = 0;
                        o->act[3] = 0;
                        func_00635920(o);
                        return;
                    }
                    goto block_109;
                }
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
block_109:
                o->unk54F = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                func_005A4490(o, 0x2051, 0.0f, 10.0f);
                func_0055C4E0((Thing *) o);
                func_0064C620(o, 1);
            }
            break;
        }
    }
}


void func_00647C10(DrawObjFull *o) {
    f32 var_f12;

    u8 temp_v1;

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
    if (!(o->unkBA0 & 0x80000000)) {
        switch (o->act[2]) {
        case 0:
            o->act[2] = 0x14;
            o->unk54F = 0x80;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->unkBA8 = 1.0f;
            o->unkBCD = 1;
            o->unkC7F = 0;
        case 0x14:
            o->unkBA8 = 1.0f;
            func_005A4490(o, (s32)FIELD((D_006F17CE + (FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0) << 5)), s16, 0), 0.0f, 6.0f);
            o->act[3] = 0;
            o->unkC = 0;
            o->act[2]++;
            return;
        case 0x15:
            temp_v1 = FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0);
            if (temp_v1 == 0 || temp_v1 == 5 || temp_v1 == 4 || temp_v1 == 1) {
                if ((u8)o->unkB99 == 0) {
                    var_f12 = 32.0f;
                } else {
                    var_f12 = 36.0f;
                }
                if (func_00543460(o, 0, var_f12, o->unkBA8) != 0) {
                    func_005C4FB0(o, 0);
                }
            }
            if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
                o->act[2] = 0x17;
                return;
            }
            break;
        case 0x16:
            if (((s8)(func_0055C030((Thing *) o, o->unkBA8))) > 0) {
                o->act[2]++;
                return;
            }
            break;
        case 0x17:
            if ((func_001AF540(o) == 1) && (*D_003967F4[o->unkC7F] > 0)) {
                o->unkD92 |= 0x40;
                o->act[0] = 1;
                o->act[1] = 0x2F;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                return;
            }
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 16.0f);
            func_0055C4E0((Thing *) o);
            break;
        }
    }
}


void func_00647EB0(DrawObjFull *o) {
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_v1;
    u16 *temp_s0_2;
    s32 temp_a0_2;
    s32 temp_s0;

    temp_s0 = FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0);
    temp_a0 = func_00635970(o) & 0xFF;
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {

        } else {
            o->act[2] = 0;
        }
        temp_a0_2 = o->act[2];
        if (temp_a0_2 != 0x33) {
            if (temp_a0_2 != 0x32) {
                if (temp_a0_2 != 0) {
                    return;
                }
                o->act[2] = 0x32;
                o->unk54F = 0x80;
                o->unkD10[0] = 1;
                func_00635920(o);
                o->unkBA8 = 1.0f;
                o->unkBC8 = 0;
                o->unkBCD = 1;
                goto block_10;
            }
block_10:
            temp_v1 = temp_s0 & 0xFFFF;
            o->act[2] += 1;
            o->unkBA8 = 1.0f;
            if ((temp_v1 != 9) && (temp_v1 != 6) && (temp_v1 != 0) && (temp_v1 != 1)) {
                func_005A4490(o, (s32) FIELD((D_006F17C0 + (temp_v1 << 5)), s16, 0), 0.0f, 10.0f);
            } else {
                temp_s0_2 = (u16 *)(D_006F17C0 + ((temp_s0 & 0xFFFF) << 5));
                func_005A4490(o, (s32) (s16) *temp_s0_2, func_005A41B0(o, (s32) *temp_s0_2, 0U), 10.0f);
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
            }
            func_0055C4E0((Thing *) o);
            return;
        }
        o->unk92 -= func_0062DBC0(o);
        func_0055C030((Thing *) o, o->unkBA8);
        temp_a0_3 = temp_s0 & 0xFFFF;
        if ((temp_a0_3 != 9) && (temp_a0_3 != 6) && (temp_a0_3 != 0) && (temp_a0_3 != 1)) {
            return;
        }
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0.0f;
        return;
    }
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    func_00635920(o);
    func_005A4490(o, 0x2050, 0.0f, 0.0f);
    func_0055C4E0((Thing *) o);
    func_0064C620(o, 1U);
}


void func_006480C0(DrawObjFull *o) {
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_v1;
    u16 *temp_s0_2;
    s32 temp_a0_2;
    s32 temp_s0;

    temp_s0 = FIELD((D_006E5945 + ((u16) o->unkCA8 * 0x44)), u8, 0);
    temp_a0 = func_00635970(o) & 0xFF;
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {

        } else {
            o->act[2] = 0;
        }
        temp_a0_2 = o->act[2];
        if (temp_a0_2 != 0x3D) {
            if (temp_a0_2 != 0x3C) {
                if (temp_a0_2 != 0) {
                    return;
                }
                o->act[2] = 0x3C;
                o->unk54F = 0x80;
                o->unkD10[0] = 1;
                func_00635920(o);
                o->unkBA8 = 1.0f;
                o->unkBC8 = 0;
                o->unkBCD = 1;
                goto block_10;
            }
block_10:
            temp_v1 = temp_s0 & 0xFFFF;
            o->act[2] += 1;
            o->unkBA8 = 1.0f;
            if ((temp_v1 != 9) && (temp_v1 != 6) && (temp_v1 != 0) && (temp_v1 != 1)) {
                func_005A4490(o, (s32) FIELD((D_006F17C0 + 2 + (temp_v1 << 5)), s16, 0), 0.0f, 10.0f);
            } else {
                temp_s0_2 = (u16 *)(D_006F17C0 + 2 + ((temp_s0 & 0xFFFF) << 5));
                func_005A4490(o, (s32) (s16) *temp_s0_2, func_005A41B0(o, (s32) *temp_s0_2, 0U), 10.0f);
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
            }
            func_0055C4E0((Thing *) o);
            return;
        }
        o->unk92 += func_0062DBC0(o);
        func_0055C030((Thing *) o, o->unkBA8);
        temp_a0_3 = temp_s0 & 0xFFFF;
        if ((temp_a0_3 != 9) && (temp_a0_3 != 6) && (temp_a0_3 != 0) && (temp_a0_3 != 1)) {
            return;
        }
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0.0f;
        return;
    }
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    func_00635920(o);
    func_005A4490(o, 0x2050, 0.0f, 0.0f);
    func_0055C4E0((Thing *) o);
    func_0064C620(o, 1U);
}

#endif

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
#include "model.h"
#include "motion.h"
#include "task.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"

ItemInfo *func_00583E30(u8 i);
ItemObj *F2_func_00565220(s32 arg0, s32 arg1, s32 arg2);
ItemObj *func_00560900(s32 at);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Task *func_00543600(s32 last);
Thing *F2_func_0063E0D0(s32 arg0);
extern Thing D_003FFCA0[50];
extern Vec3 D_006D6320;
extern Vec3 D_006D6330;
extern Vec3 D_006D6340;
extern Vec3 D_006D6DA0;
extern Vec3 F2_D_00718590;
extern Vec3 F2_D_007185A0;
extern f32 **D_006E7C50[];
extern f32 D_00239CD0;
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern f32 D_00239CF4;
extern f32 D_00239D14;
extern f32 D_00239D20;
extern f32 D_00239D30;
extern f32 D_00239D64;
extern f32 D_00239DD8;
extern f32 D_0023A8E0;
extern f32 D_0030633C;
extern f32 D_00306348;
extern f32 D_0048BE14[4];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 F2_D_002491C0;
extern f32 F2_D_002492A4;
extern f32 F2_D_00717AD0[][3];
extern f32 F2_D_00717BC0[];
extern f32 F2_D_007195E0[][3];
extern s16 *D_00707390[];
extern s16 D_0023BDC0;
extern s16 D_0023BE08;
extern s16 D_006F17B0[][0x10];
extern s16 D_006F1962[9];
extern s16 D_00700090[];
extern s16 D_007074B0[][3][2];
extern s16 F2_D_0074C710[];
extern s32 *D_00217084[];
extern s32 *D_006E7C30[];
extern s32 D_0023A91C[];
extern s32 D_003060F0;
extern s32 D_003060F4;
extern s32 D_0030624C[];
extern s32 D_00306250[];
extern s32 D_00387650;
extern s32 D_00470924[];
extern s32 D_0048BE18;
extern s32 D_0048BE1C;
extern s32 D_0048BE20;
extern s32 D_006D62A0[];
extern s32 D_006D62B0[];
extern s32 F2_D_00249720[];
extern s32 F2_D_00249724[];
extern s32 F2_D_00249740[];
extern s32 F2_D_00249788[];
extern s32 F2_D_00249798[];
extern s32 F2_D_002497A0[];
extern s32 F2_D_007179C8[];
extern s32 F2_D_00717C38[];
extern s32 F2_D_00717C48[];
extern s32 F2_D_00718320[];
extern s32 F2_D_00718700[];
extern s64 F2_D_002497B0;
extern s64 F2_D_002497E0;
extern s64 F2_D_002497E8;
extern s8 D_003062BD[];
extern s8 D_00470091;
extern s8 F2_D_003134E4[];
extern u16 *D_006F4B70[];
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AEAA[];
extern u16 D_0048AFB0[][6];
extern u16 D_0048AFB4[][6];
extern u16 D_0048AFB6[][6];
extern u16 D_006F2250[][4];
extern u16 D_0071A006;
extern u16 F2_D_0024B0C4;
extern u32 D_0023BE14;
extern u8 *D_0023BDDC;
extern u8 *D_003937A0[0x40];
extern u8 *D_006ED840[];
extern u8 D_0023A8F0[];
extern u8 D_003060DC[];
extern u8 D_003060EC[];
extern u8 D_003060FC[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern u8 D_003AEF53;
extern u8 D_003AEF74;
extern u8 D_003AEF75[];
extern u8 D_00470092;
extern u8 D_004700AC;
extern u8 D_004747C1[];
extern u8 D_00476DC5[];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_0048AFBA[];
extern u8 D_006D5C40[];
extern u8 D_006D5C44[];
extern u8 D_006D5C48[];
extern u8 D_006D5C4C[];
extern u8 D_006D5C50[];
extern u8 D_006D5C54[];
extern u8 D_006D6D70[];
extern u8 D_006D6DB0[];
extern u8 D_006D6E00[];
extern u8 D_006D6E90[];
extern u8 D_006D6ED0[];
extern u8 D_006DC780[];
extern u8 D_006E36D0[];
extern u8 D_006E5944[];
extern u8 D_006E5945[];
extern u8 D_006ED780[][2];
extern u8 D_006F17B2[];
extern u8 D_006F17B4[];
extern u8 D_006F17BA[];
extern u8 D_006F17BC[];
extern u8 D_006F1952[];
extern u8 D_006F2780[];
extern u8 D_0071A000[0x30];
extern u8 D_0071A001;
extern u8 D_0071A003;
extern u8 D_0071A004;
extern u8 D_0071A005;
extern u8 D_0071A008[];
extern u8 D_0071A00F;
extern u8 D_0071A075[];
extern u8 F2_D_00389890[];
extern u8 F2_D_003B31F7[];
extern u8 F2_D_003B3203[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_00717378[];
extern u8 F2_D_00717AB8[];
extern u8 F2_D_00717B70[];
extern u8 F2_D_00717D90[];
extern u8 F2_D_007186B0[];
extern u8 F2_D_00718728[];
extern u8 F2_D_00718738[];
extern u8 F2_D_00718F70[];
extern u8 F2_D_00718F90[];
extern u8 F2_D_00718FD0[];
extern u8 F2_D_00718FF0[];
extern u8 F2_D_00719020[];
extern u8 F2_D_00719060[];
extern u8 F2_D_007190A0[];
extern u8 F2_D_007190C0[];
extern u8 F2_D_007190E0[];
extern u8 F2_D_00719100[];
extern u8 F2_D_00719140[];
extern u8 F2_D_007194D0[];
extern u8 F2_D_007194D2[];
extern u8 F2_D_007194D4[];
extern u8 F2_D_007194D6[];
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern u8 F2_D_00719910[];
extern u8 F2_D_00719920[];
extern u8 F2_D_00719930[];
extern u8 F2_D_00760631[];
extern void *D_003967EC[][15];
extern void *D_006D5C30[];
f32 func_00191950(u32 a);
f32 func_00191B50(f32 y, f32 x);
f32 func_00192740(s32 motion);
f32 func_00340080(u8 a);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which);
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which);
f32 func_006826A0(void *k, s32 frame, s32 n, s32 *end);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_003426E0(s16 id);
s32 F2_func_00192FC0(s32 arg1, s32 a1);
s32 F2_func_00193210(s32 arg1, f32 fparg0, s32 a1);
s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4);
s32 F2_func_00543FD0(s32 arg0, s32 arg1);
s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_005A8320(DrawObjFull *arg0);
s32 F2_func_005AE690(void *arg0, void *arg1, void *arg2, f32 fparg0);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_00192500(FlBone *root, u16 id);
s32 func_001925C0(FlBone *root, s32 motion, u16 id);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
s32 func_00194960(void *l);
s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001ABE10(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s32 func_005409B0(u32 n);
s32 func_00540A10(s32 n);
s32 func_00540F40(s16 weapon, u8 item);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_00549EA0(f32 r, void *h, f32 *from, f32 *to, f32 *out);
s32 func_0054AB30(f32 r, void *h, f32 *from, f32 *to);
s32 func_0054B5C0(f32 wide, f32 len, void *h, f32 *from, f32 *dir);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);
s32 func_0054DB30(f32 r, f32 *from, f32 *to, f32 *pos, f32 *at, s32 mask, s32 b, u32 *kind);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_0055EA60(f32 *m);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_00578300(f32 f, u8 *t, u8 *a, void *d, u8 *k);
s32 func_005785B0(f32 f, u8 *t, u8 *a, void *d, u8 *k);
s32 func_005A4390(DrawObjFull *o, s16 m, f32 a, f32 b);
s32 func_005AA410(void *h, u8 *o, void *d, s32 *k, s32 *done);
s32 func_005AA9B0(void *h, u8 *o, void *d, s32 *k, s32 *done);
s32 func_005AAE60(void *h, u8 *o, void *d, s32 *k, s32 *done);
s32 func_005AB3C0(void *h, u8 *o, void *d, s32 *k, s32 *done);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_00635970(DrawObjFull *o);
s32 func_0067E9C0(DrawObjFull *o, u8 item);
s32 func_006808F0(u8 *l);
s32 func_00680CA0(void *l);
s8 func_00192760(s32 motion, f32 *out);
s8 func_005CD370(f32 *out, s8 a, s8 b);
u16 func_00340140(const f32 *a, const f32 *b);
u16 func_0055D060(DrawObjFull *o, u16 m);
u16 func_005A6840(DrawObjFull *o, u8 how);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u32 func_001918C0(f32 rad);
u8 *F2_func_005ABAA0(s32 arg0);
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out);
u8 func_0055C190(DrawObjFull *o, u16 layer);
u8 func_005A6E30(DrawObjFull *o, f32 speed);
u8 func_005AC220(f32 *from, f32 *to, f32 *hit, f32 *m);
u8 func_005C14C0(DrawObjFull *o, u16 id);
void *func_00561050(s32 id, s32 wait, s32 a2);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_005A3FB0(DrawObjFull *o, s8 set);
void *func_00631920(u8 type, u8 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_00548E30(Thing *arg0, s32 arg1);
void F2_func_00548E80(Thing *arg0, f32 fparg0);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_00552730(u8 *arg0);
void F2_func_00557760(u8 *arg0);
void F2_func_00557F30(Thing *arg0, f32 fparg0);
void F2_func_0055FC40(u8 *arg0);
void F2_func_00561C30(u8 *arg0);
void F2_func_00561C70(Thing *arg0);
void F2_func_00561D50(u8 *arg0);
void F2_func_00561D90(Thing *arg0);
void F2_func_00561E90(u8 *arg0);
void F2_func_00561EE0(Thing *arg0);
void F2_func_00561F90(Thing *arg0);
void F2_func_00562040(Thing *arg0);
void F2_func_005620F0(u8 *arg0);
void F2_func_00562110(Thing *arg0);
void F2_func_00562250(Thing *arg0);
void F2_func_005622F0(Thing *arg0);
void F2_func_005625B0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005628D0(Thing *arg0, s32 arg1);
void F2_func_005677F0(u8 *arg0);
void F2_func_00569C70(u8 *arg0);
void F2_func_00569C90(Thing *arg0);
void F2_func_0056A330(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0056A380(u8 *arg0);
void F2_func_0056A560(Thing *arg0, s32 arg1);
void F2_func_0056A5D0(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_0057A000(Thing *arg0);
void F2_func_0057A1E0(Thing *arg0);
void F2_func_0057A480(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0057A6E0(Thing *arg0, s32 arg1);
void F2_func_0057A850(Thing *arg0, f32 fparg0);
void F2_func_0057B590(Thing *arg0, s32 arg1, s32 arg2, s32 arg3);
void F2_func_00584E50(Thing *arg0);
void F2_func_0058A9A0(s32 arg0);
void F2_func_0058C570(u8 *arg0);
void F2_func_0058C9F0(Thing *arg0);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058CFA0(u8 *arg0);
void F2_func_0058D000(Thing *arg0);
void F2_func_0058D130(u8 *arg0);
void F2_func_0058D150(Thing *arg0);
void F2_func_0058D260(u8 *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D640(u8 *arg0);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_0058DBF0(u8 *arg0);
void F2_func_005A00B0(DrawObjFull *arg0);
void F2_func_005A0250(DrawObjFull *arg0);
void F2_func_005A0720(DrawObjFull *arg0);
void F2_func_005A0960(DrawObjFull *arg0);
void F2_func_005A11B0(DrawObjFull *arg0);
void F2_func_005A1530(DrawObjFull *arg0);
void F2_func_005A19E0(DrawObjFull *arg0);
void F2_func_005A1C60(DrawObjFull *arg0);
void F2_func_005A1EA0(DrawObjFull *arg0);
void F2_func_005A2130(DrawObjFull *arg0);
void F2_func_005A33A0(DrawObjFull *arg0);
void F2_func_005A36D0(u8 *arg0);
void F2_func_005A39E0(u8 *arg0);
void F2_func_005A3A60(DrawObjFull *arg0);
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
void F2_func_005A7CF0(DrawObjFull *arg0, s32 arg1);
void F2_func_005A8840(void);
void F2_func_005A8F20(u8 *arg0);
void F2_func_005A92B0(u8 *arg0);
void F2_func_005AAE20(u8 *arg0);
void F2_func_005AB090(u8 *arg0);
void F2_func_005AB190(u8 *arg0);
void F2_func_005AB380(u8 *arg0);
void F2_func_005AB650(u8 *arg0);
void F2_func_005AB730(u8 *arg0);
void F2_func_005ABAE0(u8 *arg0);
void F2_func_005AFE00(f32 *arg0, s16 *arg1, void *arg2);
void F2_func_005B0270(void *arg0);
void F2_func_005B3D10(void *arg0, void *arg1);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FB70(f32 a, f32 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AF240(s32 player);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B70B0(f32 *pos, s32 id);
void func_001B71C0(DrawObjFull *o, s32 se);
void func_001B7290(DrawObjFull *o);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00341250(f32 *from, f32 *to);
void func_00540040(void);
void func_005400A0(s32 a, s32 b, s32 c);
void func_00540100(s32 id, s32 a, s32 b, s32 c);
void func_005406B0(s32 row, s32 bit, s32 col);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540750(DrawObjFull *o);
void func_00540E10(u8 room, u8 id, s32 v);
void func_005419D0(f32 *pos, f32 *dir);
void func_00541DD0(Obj250L *p);
void func_00542030(Obj250L *p);
void *func_00542290(Obj250L *p);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_0055CB90(DrawObjFull *o, MotionSet *ms, u32 motion, u16 layer, f32 start, s32 which);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_0055E580(Obj250L *p);
void func_0055F890(Obj250L *p);
void func_00561160(void *obj, u16 id);
void func_00562F10(ItemObj *o);
void func_00563170(ItemObj *o);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);

void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_00578B30(DrawObjFull *o, f32 speed);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_0057B4E0(Thing *t);
void func_0057B950(Thing *t);
void func_0057BCE0(Thing *t);
void func_0057BFF0(Thing *t);
void func_0057C820(Thing *t);
void func_0057D650(Thing *t, u8 act, u8 step);
void func_0057DE60(Thing *t, s32 motion, f32 start);
void func_0057E760(Thing *t, s8 how);
void func_005802C0(Thing *t);
void func_00580560(Thing *t);
void func_005805D0(Thing *t);
void func_005807A0(Thing *t, u8 act, u8 step);
void func_005807F0(Thing *t);
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_00583F10(DrawObjFull *o, u16 item);
void func_00588A80(void);
void func_0058A8B0(s32 a);
void func_0058A910(void);
void func_0058E400(void);
void func_00590B40(s32 a);
void func_005910F0(void *a);
void func_005921B0(Zone *z);
void func_005929E0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00595410(void *z);
void func_005984F0(DrawObjFull *o);
void func_00598E30(DrawObjFull *o);
void func_00599B10(DrawObjFull *o);
void func_005A3A70(DrawObjFull *o, u16 layer);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A4890(DrawObjFull *o, void *m, f32 a, f32 b, s32 a2);
void func_005A4E70(DrawObjFull *o, void *a, void *b, f32 w);
void func_005A50F0(DrawObjFull *o, s32 a);
void func_005A6630(DrawObjFull *o, u8 a);
void func_005A69B0(DrawObjFull *o, u8 a);
void func_005A7450(void);
void func_005A74C0(void);
void func_005A7630(void);
void func_005A7660(void);
void func_005A78C0(void);
void func_005A8B10(Task *t);
void func_005A8DA0(void *t);
void func_005A8EB0(s32 a0);
void func_005A94E0(Obj250L *t);
void func_005AB840(u8 *o);
void func_005AB930(u8 *o);
void func_005ABA30(u8 *o);
void func_005ABBE0(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC6E0(DrawObjFull *o);
void func_005ACBE0(void *h, f32 *wall, f32 *normal, f32 *wallNormal, u8 what);
void func_005AD2D0(f32 *pos, s16 *wait);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005ADB20(DrawObjFull *o);
void func_005AEA90(ItemObj *o, s32 a);
void func_005AEE40(f32 *pos);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_005C4260(void);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005E5BC0(const f32 *p, f32 *m, s32 want);
void func_006094A0(Thing *t);
void func_00621540(Obj250L *p);
void func_00622590(Obj250L *p);
void func_0062CDA0(DrawObjFull *o);
void func_0062F930(DrawObjFull *o);
void func_006319F0(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064F3F0(u8 room, u8 id, s32 v);
void func_00663560(void);
void func_0067FEB0(u8 n);
void func_00680260(f32 *pos);
void func_00682810(u8 i);
void func_006833D0(u8 n);
void func_00683C90(u8 i);
void func_00683CF0(u8 v, u8 i);

void F2_func_00548E30(Thing *arg0, s32 arg1) {
    if ((u16) arg0->layers[0].frame != arg1) {
        func_0055BC70(arg0, 0.0f, arg1, 10.0f);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_00548E80(Thing *arg0, f32 fparg0) {
    s32 temp_a0;

    temp_a0 = (u16) arg0->layers[0].frame;
    if (temp_a0 != 0x65) {
        if (temp_a0 != 0x64) {
            return;
        }
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        func_00578DB0(0x64, arg0, 0, 2, fparg0);
        return;
    }
    func_00578DB0(0x28, arg0, 0, 2, fparg0);
}


void F2_func_00552730(u8 *arg0) {
    s32 temp_v1_2;
    s32 var_a1;
    s32 temp_a2;
    u8 *temp_a4;
    u8 *temp_v1;
    u8 *var_a2;
    u8 *var_a3;

    temp_a2 = FIELD(arg0, u8, 8);
    temp_v1 = FIELD(arg0, u8 *, 0x28);
    if (temp_a2 != 1) {
        if (temp_a2 != 0) {
            return;
        }
        FIELD(arg0, u8, 8) = (u8) (temp_a2 + 1);
        FIELD(arg0, s8, 1) = 0;
        FIELD(arg0, u8, 0xB) = (u8) FIELD(temp_v1, u8, 9);
        goto block_4;
    }
block_4:
    if ((FIELD(arg0, u8, 0x13F) != 0) || (temp_a4 = *D_003967EC[FIELD(arg0, u8, 3)], (temp_a4 == NULL)) || (FIELD(temp_v1, u8, 0x115) & 1) || (FIELD(temp_v1, u8, 8) != 2) || (FIELD(temp_v1, u8, 9) != FIELD(arg0, u8, 0xB))) {
        FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
        FIELD(arg0, u8, 0x115) = (u8) (FIELD(arg0, u8, 0x115) | 1);
        FIELD(arg0, s16, 0x12) = 1;
        FIELD(temp_v1, u8, 0x115) = (u8) (FIELD(temp_v1, u8, 0x115) & 0xFE);
        return;
    }
    var_a2 = (u8 *)(u8 *)arg0 + 0x50;
    var_a1 = 8;
    FIELD(arg0, f32, 0x38) = (f32) FIELD(temp_a4, f32, 0x200);
    FIELD(arg0, f32, 0x3C) = (f32) FIELD(temp_a4, f32, 0x204);
    FIELD(arg0, f32, 0x40) = (f32) FIELD(temp_a4, f32, 0x208);
    var_a3 = (u8 *)(*(u8 **)D_003967EC[FIELD(arg0, u8, 3)] + 0x1C0);
    do {
        var_a1 -= 1;
        temp_v1_2 = FIELD(var_a3, s32, 4);
        FIELD(var_a2, s32, 0) = (s32) FIELD(var_a3, s32, 0);
        var_a3 = (u8 *)((u8 *)var_a3 + 8);
        FIELD(var_a2, s32, 4) = temp_v1_2;
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
    } while (var_a1 > 0);
}


void F2_func_00557760(u8 *arg0) {
    Thing *temp_v0;
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_a0;

    if ((FIELD(arg0, u8, 3) == D_0048BF60.unk1D) && !(FIELD(arg0, s32, 0xBB8) & 0x800000) && (FIELD(arg0, s32, 0xF90) & 1)) {
        temp_a0 = FIELD(arg0, u8, 0xCE4);
        if (temp_a0 != 0xFF) {
            temp_v0 = F2_func_0063E0D0((s32) temp_a0);
            if (temp_v0 != NULL) {
                temp_f2 = temp_v0->pos[0] - FIELD(arg0, f32, 0x38);
                temp_f0 = temp_v0->pos[2] - FIELD(arg0, f32, 0x40);
                if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) < 20.0f) {
                    FIELD(arg0, s32, 0x4EC) = 0;
                }
            }
        }
    }
}


void F2_func_00557F30(Thing *arg0, f32 fparg0) {
    s32 temp_a0;

    temp_a0 = (u16) arg0->layers[0].frame;
    if (temp_a0 != 0x160) {
        if (temp_a0 != 0x15F) {
            if (temp_a0 != 0x15E) {
                if ((temp_a0 != 0x97) && (temp_a0 != 0x96)) {
                    if (temp_a0 != 0x68) {
                        if (temp_a0 != 0x67) {
                            if (temp_a0 != 0x66) {
                                if (temp_a0 != 0x65) {
                                    if (temp_a0 != 0x64) {
                                        return;
                                    }
                                    func_00578DB0(0x78, arg0, 0, 2, fparg0);
                                    func_00578DB0(0xE6, arg0, 0, 2, fparg0);
                                    return;
                                }
                                func_00578DB0(0x14, arg0, 0, 2, fparg0);
                                return;
                            }
                            func_00578DB0(0x1E, arg0, 0, 2, fparg0);
                            return;
                        }
                        func_00578DB0(0x32, arg0, 0, 2, fparg0);
                        return;
                    }
                    func_00578DB0(0x50, arg0, 0, 2, fparg0);
                    return;
                }
                func_00578DB0(1, arg0, 2, 0, fparg0);
                return;
            }
            func_00578DB0(0xA, arg0, 2, 0, fparg0);
            func_00578DB0(0xB4, arg0, 0, 2, fparg0);
            return;
        }
        func_00578DB0(0x20, arg0, 3, 2, fparg0);
        return;
    }
    func_00578DB0(1, arg0, 8, 0, fparg0);
}


void F2_func_0055FC40(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_007179C8[FIELD(arg0, u8, 8)])(arg0);
}


void F2_func_00561C30(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) F2_D_00249720[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00561C70(Thing *arg0) {
    s32 temp_v1;
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, arg0->act[3] + 0x64);
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
        F2_func_005628D0(arg0, ((s32) (func_001ADEF0(1) & 0xFFFF) % 3) + 0x64);
        return;
    }
    temp_v1 = arg0->unkE - 1;
    arg0->unkE = temp_v1;
    if (((s16)(temp_v1)) < 0) {
        F2_func_005625B0((u8 *) arg0, 2, 0);
    }
}


void F2_func_00561D50(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) F2_D_00249724[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00561D90(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, 0xF0);
        arg0->unkC39 = 0;
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        if (arg0->hp > 0) {
            F2_func_005625B0((u8 *) arg0, 1, 0);
            return;
        }
        F2_func_005625B0((u8 *) arg0, 4, 2);
        return;
    }
    if (!(arg0->layers[0].unk0 < 100.0f) && (arg0->unkC39 == 0)) {
        arg0->unkC39 = 1;
        F2_func_005B0270(arg0);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0xD, 1U);
    }
}


void F2_func_00561E90(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) F2_D_00717C38[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00561EE0(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, arg0->act[3] + 0x12C);
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        if (arg0->hp > 0) {
            F2_func_005625B0((u8 *) arg0, 1, 0);
            return;
        }
        F2_func_005625B0((u8 *) arg0, 4, 2);
    }
}


void F2_func_00561F90(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, 0x12F);
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        if (arg0->hp > 0) {
            F2_func_005625B0((u8 *) arg0, 1, 0);
            return;
        }
        F2_func_005625B0((u8 *) arg0, 4, 2);
    }
}


void F2_func_00562040(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, 0x130);
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        if (arg0->hp > 0) {
            F2_func_005625B0((u8 *) arg0, 1, 0);
            return;
        }
        F2_func_005625B0((u8 *) arg0, 4, 2);
    }
}


void F2_func_005620F0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00717C48[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00562250(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_005628D0(arg0, 0x132);
        arg0->unkC2E = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        F2_func_005625B0((u8 *) arg0, 1, 0);
    }
}


void F2_func_005622F0(Thing *arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 var_v1;
    s32 temp_a3;

    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 4;
    temp_a3 = arg0->act[2];
    if (temp_a3 != 5) {
        if (temp_a3 != 3) {
            if (temp_a3 != 2) {
                if (temp_a3 != 1) {
                    if (temp_a3 != 0) {
                        return;
                    }
                    arg0->hp = 0;
                    if (((u16) arg0->layers[0].frame == 0x131) && !(arg0->layers[0].unk0 < arg0->layers[0].unk4)) {
                        arg0->act[2] = 3;
                        var_v1 = 0x3C / (s32) D_0023BF7C;
                        arg0->unk12 = (s16) var_v1;
                    } else {
                        arg0->act[2] += 1;
                        F2_func_005628D0(arg0, 0x131);
                        func_001B79B0(arg0, 3, 0);
                        var_v1 = (s64) ((s16)((s32) (arg0->layers[0].unk4 - arg0->layers[0].unk0))) / (s32) D_0023BF7C;
                        arg0->unk12 = (s16) var_v1;
                    }
                    arg0->unkE = (s16) var_v1;
                    arg0->color[2] = 0xFF;
                    arg0->color[1] = 0xFF;
                    arg0->color[0] = 0xFF;
                    arg0->color[3] = 0xFF;
                    return;
                }
                if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
                    arg0->act[2] += 1;
                    arg0->color[2] = 0;
                    arg0->color[1] = 0;
                    arg0->color[0] = 0;
                    temp_lo = 0x3C / (s32) D_0023BF7C;
                    arg0->unk12 = (s16) temp_lo;
                    arg0->unkE = (s16) temp_lo;
                    return;
                }
                temp_v1 = arg0->unkE - 1;
                arg0->unkE = temp_v1;
                if (((s16)(temp_v1)) >= 0) {
                    temp_lo_2 = (s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12;
                    arg0->color[2] = (u8) temp_lo_2;
                    arg0->color[1] = (u8) temp_lo_2;
                    arg0->color[0] = (u8) temp_lo_2;
                }
            } else {
                temp_v0 = arg0->unkE - 1;
                arg0->unkE = temp_v0;
                if (((s16)(temp_v0)) <= 0) {
                    arg0->act[2] = 5;
                    arg0->color[3] = 0;
                } else {
                    arg0->color[3] = (u8) ((s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12);
                }
                func_0055C030(arg0, 0.0f);
            }
        } else {
            temp_v1_2 = arg0->unkE - 1;
            arg0->unkE = temp_v1_2;
            if (((s16)(temp_v1_2)) <= 0) {
                arg0->act[2] = 5;
                arg0->color[2] = 0;
                arg0->color[1] = 0;
                arg0->color[0] = 0;
                arg0->color[3] = 0;
                return;
            }
            temp_lo_3 = (s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12;
            arg0->color[2] = (u8) temp_lo_3;
            arg0->color[1] = (u8) temp_lo_3;
            arg0->color[0] = (u8) temp_lo_3;
            arg0->color[3] = (u8) temp_lo_3;
        }
    } else {
        arg0->visible = 0;
    }
}


void F2_func_005628D0(Thing *arg0, s32 arg1) {
    if ((u16) arg0->layers[0].frame != arg1) {
        func_0055BC70(arg0, 0.0f, arg1, 10.0f);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


ItemObj *F2_func_00565220(s32 arg0, s32 arg1, s32 arg2) {
    ItemObj *temp_v0;
    s32 var_v0;
    s64 temp_v1;

    temp_v0 = func_00560900(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->active = 1;
    temp_v0->unk2 = 8;
    temp_v0->id = (u16) arg0;
    temp_v0->unk4 = 0;
    temp_v0->draw = D_00341EB0;
    temp_v0->unk238 = 0xFF;
    temp_v0->update = F2_func_005677F0;
    temp_v0->unk218 = 0.0f;
    F2_func_00345610((u8 *) temp_v0, (s16)(arg0));
    temp_v0->unk1 = 0;
    if (D_00306590.unkC != 0) {
        temp_v1 = (s16)(arg1);
        var_v0 = temp_v1 >> 1;
        if (temp_v1 < 0) {
            var_v0 = (s32) (temp_v1 + 1) >> 1;
        }
    } else {
        var_v0 = (s32) ((s16)(arg1));
    }
    temp_v0->frame = (s16) var_v0;
    temp_v0->pos[2] = 0.0f;
    temp_v0->pos[1] = 0.0f;
    temp_v0->pos[0] = 0.0f;
    temp_v0->rot[2] = 0;
    temp_v0->rot[1] = 0;
    temp_v0->rot[0] = 0;
    temp_v0->scale[2] = 1.0f;
    temp_v0->scale[1] = 1.0f;
    temp_v0->scale[0] = 1.0f;
    func_0018F7C0(temp_v0->mat);
    func_005AEA90(temp_v0, arg2);
    return temp_v0;
}


void F2_func_00569C70(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249740[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00569C90(Thing *arg0) {
    f32 temp_f1;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f20;
    s32 var_v1;
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_0056A560(arg0, 0x15E);
        arg0->unkB1E = 0;
        F2_func_0056A5D0((u8 *)arg0, 0, 154.0f, 194.0f);
        var_f0 = func_001916E0(arg0->pos, arg0->unkC44);
        if (!(var_f0 <= 350.0f)) {
            var_f0 = 350.0f;
        }
        arg0->unkC40 = var_f0 / 200.0f;
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0xC, 1U);
        var_v1 = 0x64;
        goto block_17;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        F2_func_0056A330((u8 *) arg0, 1U, 0U);
    } else if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
        arg0->unkC94 |= 0x2000;
        F2_func_0056A330((u8 *) arg0, 2U, 1U);
    }
    F2_func_0056A5D0((u8 *)arg0, 1, 154.0f, 194.0f);
    temp_f3 = arg0->unkC40;
    var_f20 = 1.0f;
    if (temp_f3 != 1.0f) {
        temp_f1 = arg0->layers[0].unk0;
        if (temp_f1 <= 72.0f) {
            var_f20 = 1.0f + (temp_f1 * ((temp_f3 - 1.0f) / 72.0f));
        } else if (temp_f1 < 144.0f) {
            var_f20 = temp_f3 - (((temp_f3 - 1.0f) / 72.0f) * (temp_f1 - 72.0f));
        }
        func_0018F9B0((Mat44 *)(FIELD(arg0->model, s32, 0x830) + 0x40), 1.0f, var_f20, 1.0f);
        var_v1 = (s32) (100.0f * var_f20);
block_17:
        arg0->unkC = (s16) var_v1;
    }
}


void F2_func_0056A330(u8 *arg0, s32 arg1, s32 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8) FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8) FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_0056A380(arg0);
    FIELD(arg0, s8, 0xC54) = 0x18;
}


void F2_func_0056A560(Thing *arg0, s32 arg1) {
    f32 var_f13;

    var_f13 = 20.0f;
    if (arg0->act[0] == 1) {
        if ((u16) arg0->layers[0].frame != arg1) {
            goto block_3;
        }
        func_0055C030(arg0, 1.0f);
        return;
    }
block_3:
    if (arg1 == 0x15F) {
        var_f13 = -26.0f;
    }
    func_0055BC70(arg0, 0.0f, arg1, var_f13);
}


void F2_func_0056A5D0(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    u8 frame[0xA0];
    Vec3 *temp_a0;
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    u8 *temp_v1;
    u8 *temp_v1_2;

    temp_v1 = FIELD(arg0, u8 *, 0x24);
    if (temp_v1 != NULL) {
        if (arg1 == 0) {
            temp_f3 = fparg1 - fparg0;
            temp_v1_2 = FIELD(FIELD(temp_v1, u8 *, 0x34), u8 *, 0x874);
            FIELD(arg0, f32, 0xC60) = (f32) FIELD(temp_v1_2, f32, 0x30);
            FIELD(arg0, f32, 0xC64) = (f32) FIELD(temp_v1_2, f32, 0x34);
            FIELD(arg0, f32, 0xC68) = (f32) FIELD(temp_v1_2, f32, 0x38);
            if ((s32) D_0023BF7C >= 0) {
                var_f0 = (f32) D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            FIELD(arg0, f32, 0xC0) = (f32) (var_f0 * ((FIELD(arg0, f32, 0x38) - FIELD(arg0, f32, 0xC60)) / temp_f3));
            FIELD(arg0, s32, 0xC4) = 0;
            if ((s32) D_0023BF7C >= 0) {
                var_f0_2 = (f32) D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32) (((u8) D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            FIELD(arg0, f32, 0xC8) = (f32) (var_f0_2 * ((FIELD(arg0, f32, 0x40) - FIELD(arg0, f32, 0xC68)) / temp_f3));
            return;
        }
        FIELD((frame + 0x90), s64, 0) = (s64) FIELD(F2_D_00717D90, s64, 0);
        FIELD((frame + 0x90), f32, 8) = (f32) FIELD(F2_D_00717D90, f32, 8);
        func_00340410((f32 *)(frame + 0x80), (const f32 *)((u8 *)(u8 *)arg0 + 0xC60), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        if ((FIELD(frame, f32, 0x80) != 0.0f) || (FIELD(frame, s32, 0x84) != 0.0f) || (FIELD(frame, s32, 0x88) != 0.0f)) {
            func_00191590((f32 *)(frame + 0x80), (D_00239E18 * (f32) (-FIELD(arg0, s16, 0x92) & 0xFFFF)) / 65536.0f);
            func_00191750((f32 *)(frame + 0x80));
            func_00577D80((const f32 *)(frame + 0x90), (const f32 *)(frame + 0x80), (f32 *)(frame + 0x30));
            func_00191C20((f32 *)(frame + 0x30), (f32 *)(frame + 0x40));
            func_00190DB0((f32 *)(FIELD(FIELD(arg0, u8 *, 0x34), s32, 0x82C) + 0x40), (const f32 *)(frame + 0x40));
        }
        temp_f0 = FIELD(arg0, f32, 0x1E4);
        if (!(temp_f0 < fparg0)) {
            temp_a0 = (Vec3 *)((u8 *)(u8 *)arg0 + 0xC60);
            if (temp_f0 < fparg1) {
                func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((u8 *)(u8 *)arg0 + 0xC0));
            }
        }
    }
}


void F2_func_0057A1E0(Thing *arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 var_v1;
    s32 temp_a3;

    temp_a3 = arg0->act[2];
    if (temp_a3 != 5) {
        if (temp_a3 != 3) {
            if (temp_a3 != 2) {
                if (temp_a3 != 1) {
                    if (temp_a3 != 0) {
                        return;
                    }
                    arg0->hp = 0;
                    if (((u16) arg0->layers[0].frame == 0x12C) && !(arg0->layers[0].unk0 < arg0->layers[0].unk4)) {
                        arg0->act[2] = 3;
                        var_v1 = 0x3C / (s32) D_0023BF7C;
                        arg0->unk12 = (s16) var_v1;
                    } else {
                        arg0->act[2] += 1;
                        F2_func_0057A6E0(arg0, 0x12C);
                        func_001B79B0(arg0, 7, 0);
                        var_v1 = (s64) ((s16)((s32) (arg0->layers[0].unk4 - arg0->layers[0].unk0))) / (s32) D_0023BF7C;
                        arg0->unk12 = (s16) var_v1;
                    }
                    arg0->unkE = (s16) var_v1;
                    arg0->color[2] = 0xFF;
                    arg0->color[1] = 0xFF;
                    arg0->color[0] = 0xFF;
                    arg0->color[3] = 0xFF;
                    return;
                }
                if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
                    arg0->act[2] += 1;
                    arg0->color[2] = 0;
                    arg0->color[1] = 0;
                    arg0->color[0] = 0;
                    temp_lo = 0x3C / (s32) D_0023BF7C;
                    arg0->unk12 = (s16) temp_lo;
                    arg0->unkE = (s16) temp_lo;
                    return;
                }
                temp_v1 = arg0->unkE - 1;
                arg0->unkE = temp_v1;
                if (((s16)(temp_v1)) >= 0) {
                    temp_lo_2 = (s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12;
                    arg0->color[2] = (u8) temp_lo_2;
                    arg0->color[1] = (u8) temp_lo_2;
                    arg0->color[0] = (u8) temp_lo_2;
                }
            } else {
                temp_v0 = arg0->unkE - 1;
                arg0->unkE = temp_v0;
                if (((s16)(temp_v0)) <= 0) {
                    arg0->act[2] = 5;
                    arg0->color[3] = 0;
                } else {
                    arg0->color[3] = (u8) ((s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12);
                }
                func_0055C030(arg0, 0.0f);
            }
        } else {
            temp_v1_2 = arg0->unkE - 1;
            arg0->unkE = temp_v1_2;
            if (((s16)(temp_v1_2)) <= 0) {
                arg0->act[2] = 5;
                arg0->color[2] = 0;
                arg0->color[1] = 0;
                arg0->color[0] = 0;
                arg0->color[3] = 0;
                return;
            }
            temp_lo_3 = (s32) (arg0->unkE * 0xFF) / (s16) arg0->unk12;
            arg0->color[2] = (u8) temp_lo_3;
            arg0->color[1] = (u8) temp_lo_3;
            arg0->color[0] = (u8) temp_lo_3;
            arg0->color[3] = (u8) temp_lo_3;
        }
    } else {
        arg0->visible = 0;
    }
}


void F2_func_0057A6E0(Thing *arg0, s32 arg1) {
    if ((u16) arg0->layers[0].frame != arg1) {
        func_0055BC70(arg0, 0.0f, arg1, 10.0f);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_0057A850(Thing *arg0, f32 fparg0) {
    s32 temp_a0;

    temp_a0 = (u16) arg0->layers[0].frame;
    if (temp_a0 != 0x161) {
        if (temp_a0 != 0x160) {
            if (temp_a0 != 0x15F) {
                if (temp_a0 != 0x15E) {
                    return;
                }
                func_00578DB0(0x10, arg0, 8, 0, fparg0);
                return;
            }
            func_00578DB0(0x24, arg0, 3, 2, fparg0);
        }
    } else {
        func_00578DB0(4, arg0, 5, 0, fparg0);
    }
}


void F2_func_0057B590(Thing *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 frame[0x70];
    EnemySet *temp_s1;
    s64 temp_s0;

    if ((func_001AF510() != 0) && (arg0->unkB9C != 1)) {
        D_0071A000[0] = arg3;
        temp_s0 = (s8)(arg3);
        D_0071A001 = D_006DC780[temp_s0];
        D_0071A003 = arg0->set;
        temp_s1 = &D_0071A030[arg0->set];
        if (((s8)(func_005CD370((f32 *)(frame + 0x60), (s8) ((s8)(arg1)), (s8) temp_s1->room))) < 0) {
            FIELD(frame, f32, 0x60) = (f32) temp_s1->pos[0];
            FIELD(frame, f32, 0x64) = (f32) temp_s1->pos[1];
            FIELD(frame, f32, 0x68) = (f32) temp_s1->pos[2];
        }
        if (temp_s0 != 0x23) {

        } else {
            D_0071A004 = (u8) arg1;
            D_0071A005 = arg2;
            D_0071A006 = 0;
            D_0071A00F = temp_s1->leg;
            FIELD(frame, s8, 0x6F) = 0;
            func_0060E940((f32 *)(frame + 0x60), D_0071A008, 0, (s8 *)(frame + 0x6F));
        }
        temp_s1->pos[0] = (s32) FIELD(frame, f32, 0x60);
        temp_s1->pos[1] = (s32) FIELD(frame, f32, 0x64);
        temp_s1->pos[2] = (s32) FIELD(frame, f32, 0x68);
        temp_s1->room = (u8) arg1;
        temp_s1->door = arg2;
        temp_s1->unk3E = 0;
        temp_s1->unk39 = 0;
        func_006094A0(arg0);
    }
}


void F2_func_00584E50(Thing *arg0) {
    s32 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        func_00580B00(arg0, 0x12, 0.0f);
        return;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            return;
        }
    default:
        return;
    case 2:
        arg0->act[2] = temp_a2 + 1;
        func_00580B00(arg0, 0x13, 0.0f);
        return;
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            return;
        }
        break;
    case 4:
        arg0->act[2] = temp_a2 + 1;
        arg0->pos[1] = arg0->unk170;
        func_00580B00(arg0, 0x10, 0.0f);
        return;
    case 5:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            func_005807A0(arg0, 4U, 1U);
        }
        break;
    }
}


void F2_func_0058A9A0(s32 arg0) {
    u8 frame[0x40];
    ItemSlot *temp_s0;
    u8 *temp_s1;

    temp_s0 = &D_003967D0[arg0 & 0xFF];
    if ((temp_s0->active != 0) && (temp_s0->unk6 == 0xA1)) {
        temp_s1 = temp_s0->obj;
        if (temp_s1 != NULL) {
            FIELD((frame + 0x30), s64, 0) = (s64) FIELD(F2_D_007186B0, s64, 0);
            FIELD(frame, Vec3, 0x30).z = FIELD(F2_D_007186B0, f32, 8);
            func_001B70B0((f32 *)((u8 *)temp_s1 + 0x200), 0x41);
            func_003404F0((f32 *)(frame + 0x30), (const f32 *)(frame + 0x30), (const f32 *)((u8 *)temp_s1 + 0x200));
            func_005ADA40((f32 *)(frame + 0x30), 3, 2.0f);
            func_00680260((f32 *)(frame + 0x30));
            temp_s0->flags |= 0x10000000;
        }
    }
}


void F2_func_0058C570(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00718700[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0058C9F0(Thing *arg0) {
    u8 frame[0x40];
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f2;
    f32 temp_f3;
    s32 var_v0;
    s64 var_a0;
    s32 temp_a0;
    u8 *temp_v0;
    u8 *temp_v1;

    temp_a0 = arg0->act[2];
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            return;
        }
        arg0->act[2] = temp_a0 + 1;
        temp_f3 = arg0->pos[0];
        temp_f20 = (f32) 0x14DE - temp_f3;
        temp_f23 = (f32) 0x193C - temp_f3;
        temp_f2 = arg0->pos[2];
        temp_f22 = (f32) 0x108E - temp_f2;
        temp_f21 = (f32) 0xE8E - temp_f2;
        if (func_00341860((temp_f20 * temp_f20) + (temp_f22 * temp_f22)) < 400.0f) {
            FIELD(arg0, f32, 0xD18) = temp_f20;
            FIELD(arg0, f32, 0xD20) = temp_f22;
            arg0->act[3] = 0;
            goto block_8;
        }
        if (func_00341860((temp_f23 * temp_f23) + (temp_f21 * temp_f21)) < 400.0f) {
            FIELD(arg0, f32, 0xD18) = temp_f23;
            FIELD(arg0, f32, 0xD20) = temp_f21;
            arg0->act[3] = 1;
block_8:
            F2_func_0058D9D0(arg0, 0xA, 0.0f);
            arg0->unkB1E = 0;
            arg0->parts[0x21] &= 0xFE;
            func_005A9960(arg0, 0x3C, 1U);
            arg0->unkBA3 = 0;
            return;
        }
        F2_func_0058D2D0(arg0);
        return;
    }
    if (arg0->layers[0].unk0 == 50.0f) {
        FIELD(frame, s64, 0x38) = F2_D_002497B0;
        temp_v0 = arg0->target;
        arg0->pos[0] += FIELD(arg0, f32, 0xD18);
        arg0->pos[2] += FIELD(arg0, f32, 0xD20);
        if (temp_v0 != NULL) {
            var_a0 = (s16)((((s16)(func_00346C50(arg0->pos, (const f32 *)((u8 *)temp_v0 + 0x38)))) - 0x400));
            temp_v1 = (u8 *)((arg0->act[3] * 4) + (s32)frame);
            var_v0 = FIELD(temp_v1, s16, 0x38);
            if (var_a0 < var_v0) {
                goto block_14;
            }
            var_v0 = FIELD(temp_v1, s16, 0x3A);
            if (var_v0 < var_a0) {
block_14:
                var_a0 = (s64) var_v0;
            }
            arg0->rot[1] = (s16) var_a0;
        } else {
            arg0->rot[1] = (arg0->act[3] != 0) ? 0x6B61 : -0x31C6;
        }
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        arg0->parts[0x21] |= 1;
        if (arg0->hp > 0) {
            F2_func_0058D5F0((u8 *) arg0, 1U, 2U);
            return;
        }
        F2_func_0058D5F0((u8 *) arg0, 3U, 1U);
        return;
    }
    if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
        arg0->unkC94 |= 0x2000;
        F2_func_0058D5F0((u8 *) arg0, 2U, 4U);
    }
}


void F2_func_0058CFA0(u8 *arg0) {
    u8 *temp_a1;
    s32 temp_a2;

    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 0x32) = 0xFF;
    }
    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_00249798[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_0058D000(Thing *arg0) {
    s32 temp_a1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_0058D9D0(arg0, 0xE, 0.0f);
        arg0->unkBA3 = 0;
        return;
    }
    if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
        F2_func_0058D2D0(arg0);
    }
}


void F2_func_0058D130(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_002497A0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0058D150(Thing *arg0) {
    s32 temp_a1;

    arg0->unk32 = 0xFF;
    arg0->unk54A |= 4;
    arg0->unkC94 |= 0x301;
    temp_a1 = arg0->act[2];
    if (temp_a1 != 5) {
        if (temp_a1 != 1) {
            if (temp_a1 != 0) {
                return;
            }
            arg0->act[2] = temp_a1 + 1;
            arg0->hp = 0;
            if (arg0->unk520 == 0xF) {
                arg0->rot[1] -= 0x416B;
            }
            F2_func_0058D9D0(arg0, 0x10, 0.0f);
            func_0055C4E0(arg0);
            FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
            arg0->unkBA3 = 0;
            return;
        }
        func_0055C030(arg0, 1.0f);
        return;
    }
    arg0->act[2] = 1;
    F2_func_0058D9D0(arg0, 0x10, 0.0f);
    func_0055C4E0(arg0);
}


void F2_func_0058DBF0(u8 *arg0) {
    u8 frame[0x40];

    FIELD((frame + 0x30), s64, 0) = (s64) FIELD(F2_D_00718728, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32) FIELD(F2_D_00718728, f32, 8);
    FIELD((frame + 0x20), s64, 0) = (s64) FIELD(F2_D_00718738, s64, 0);
    FIELD(frame, Vec3, 0x20).z = FIELD(F2_D_00718738, f32, 8);
    func_00191410((f32 *)(frame + 0x30), FIELD(FIELD(arg0, u8 *, 0x34), f32 *, 0x850));
    func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)(FIELD(FIELD(arg0, u8 *, 0x34), s32, 0x850) + 0x30));
    func_003404F0((f32 *)(frame + 0x20), (const f32 *)(frame + 0x20), (const f32 *)((Vec3 *) (frame + 0x30)));
    if (!(FIELD(arg0, f32, 0x184) < func_005E5B40((f32 *)(frame + 0x20), (frame + 0x3F), 0xFF))) {
        func_005AEE40((f32 *)(frame + 0x30));
    }
}


void F2_func_005A00B0(DrawObjFull *arg0) {
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 8;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            arg0->unk92 = ((s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)))) + 0x7FFF + 1;
            func_0055C520((Thing *) arg0);
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00718F70 + ((u8) arg0->unkB99 * 0x10)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        func_00636AD0(arg0, 0);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
    }
}


void F2_func_005A0250(DrawObjFull *arg0) {
    s64 temp_s0;
    s64 temp_s1;
    s64 var_s0;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 0x18;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s0 = (s16)(((arg0->unkF4[0x58] & 0x80) == 0));
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                var_s0 = (s16)((temp_s0 == 0));
                arg0->unk92 = (s16) temp_s1;
                var_v0 = ((var_s0 & 1) + ((u8) arg0->unkB99 * 2)) << 0x30;
            } else {
                var_s0 = temp_s0 != 0;
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (var_s0 + ((u8) arg0->unkB99 * 2)) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00718F90 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            arg0->act[3] = (u8) var_s0;
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        if (arg0->act[3] == 0) {
            arg0->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        } else {
            arg0->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        }
        func_00636AD0(arg0, 1);
    }
}


void F2_func_005A0720(DrawObjFull *arg0) {
    s64 temp_s1;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 8;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                arg0->unk92 = (s16) temp_s1;
                var_v0 = (s64)((u8) arg0->unkB99 * 2) << 0x30;
            } else {
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (s64)(((u8) arg0->unkB99 * 2) + 1) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00718FD0 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        arg0->unkBA0 |= 0x140;
        arg0->unk544 = 0;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 4;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_0064C620(arg0, 1U);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
    }
}


void F2_func_005A11B0(DrawObjFull *arg0) {
    s64 temp_s0;
    s64 temp_s2;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 8;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 3) {
            if (temp_a0 != 2) {
                if (temp_a0 != 1) {
                    if (temp_a0 != 0) {
                        return;
                    }
                    arg0->act[2] = temp_a0 + 1;
                    arg0->unk54F = 0x90;
                    arg0->unkD10[0] = 1;
                    func_00635920(arg0);
                    temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
                    if (temp_v0 == NULL) {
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
                    temp_s2 = (s16)(((arg0->unkF4[0x58] & 0x80) == 0));
                    temp_s0 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
                    if (func_00191A70((f32) ((s16)((temp_s0 - arg0->unk92)))) < 16384.0f) {
                        arg0->unk92 = (s16) temp_s0;
                        func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00718FF0 + (((s16)(((s16)((((s16)((temp_s2 == 0))) + 1 + ((u8) arg0->unkB99 * 3)))))) * 8)));
                        func_001B7290(arg0);
                        func_006319F0(arg0);
                        return;
                    }
                    arg0->unkF4[0x4C] = 2;
                    arg0->unkF4[0x58] = 0;
                    arg0->act[0] = 3;
                    arg0->act[1] = 0;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    func_0064C620(arg0, 1U);
                    goto block_20;
                }
                if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
                    arg0->act[2] += 1;
                }
            } else {
                arg0->act[2] = temp_a0 + 1;
                arg0->unk54A |= 0x10;
                arg0->unk31[1] = 0xFF;
                func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00718FF0 + ((u8) arg0->unkB99 * 0x18)));
                func_001B7290(arg0);
                func_006319F0(arg0);
            }
        } else {
            arg0->unk54A |= 0x10;
            arg0->unk31[1] = 0xFF;
            if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
                arg0->act[2] = 0xFF;
            }
        }
    } else {
        func_005A4880(arg0, FIELD(arg0, f32, 0x1E8), 10.0f, (s16 *)(F2_D_00718FF0 + ((u8) arg0->unkB99 * 0x18)));
        arg0->unk54A |= 0x10;
        arg0->unkBA0 |= 0x140;
        arg0->unk544 = 0;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 4;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_0064C620(arg0, 1U);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
block_20:
        arg0->unk31[1] = 0xFF;
    }
}


void F2_func_005A1530(DrawObjFull *arg0) {
    s64 temp_s1;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 8;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                arg0->unk92 = (s16) temp_s1;
                var_v0 = (s64)((u8) arg0->unkB99 * 2) << 0x30;
            } else {
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (s64)(((u8) arg0->unkB99 * 2) + 1) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00719020 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        arg0->unkBA0 |= 0x140;
        arg0->unk544 = 0;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 4;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_0064C620(arg0, 1U);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
    }
}


void F2_func_005A19E0(DrawObjFull *arg0) {
    s64 temp_s0;
    s64 temp_s1;
    s64 var_s0;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 0x18;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s0 = (s16)(((arg0->unkF4[0x58] & 0x80) == 0));
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                var_s0 = (s16)((temp_s0 == 0));
                arg0->unk92 = (s16) temp_s1;
                var_v0 = ((var_s0 & 1) + ((u8) arg0->unkB99 * 2)) << 0x30;
            } else {
                var_s0 = temp_s0 != 0;
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (var_s0 + ((u8) arg0->unkB99 * 2)) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_007190A0 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            arg0->act[3] = (u8) var_s0;
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        if (arg0->act[3] == 0) {
            arg0->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        } else {
            arg0->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        }
        func_00636AD0(arg0, 1);
    }
}


void F2_func_005A1C60(DrawObjFull *arg0) {
    s64 temp_s1;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 8;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                arg0->unk92 = (s16) temp_s1;
                var_v0 = (s64)((u8) arg0->unkB99 * 2) << 0x30;
            } else {
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (s64)(((u8) arg0->unkB99 * 2) + 1) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_007190C0 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        arg0->unkBA0 |= 0x140;
        arg0->unk544 = 0;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 4;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_0064C620(arg0, 1U);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
    }
}


void F2_func_005A1EA0(DrawObjFull *arg0) {
    s64 temp_s0;
    s64 temp_s1;
    s64 var_s0;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 0x18;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s0 = (s16)((func_001ADEF0(1) & 0xFFFF & 1));
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                var_s0 = (s16)((temp_s0 == 0));
                arg0->unk92 = (s16) temp_s1;
                var_v0 = ((var_s0 & 1) + ((u8) arg0->unkB99 * 2)) << 0x30;
            } else {
                var_s0 = temp_s0 != 0;
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (var_s0 + ((u8) arg0->unkB99 * 2)) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_007190E0 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            arg0->act[3] = (u8) var_s0;
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        if (arg0->act[3] == 0) {
            arg0->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        } else {
            arg0->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        }
        func_00636AD0(arg0, 1);
    }
}


void F2_func_005A2130(DrawObjFull *arg0) {
    s64 temp_s0;
    s64 temp_s1;
    s64 var_s0;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    arg0->unk54A |= 0x18;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            arg0->unk54F = 0x90;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            temp_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s0 = (s16)(((arg0->unkF4[0x58] & 0x80) == 0));
            temp_s1 = (s16)(func_00346C50(arg0->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - arg0->unk92)))) < 16384.0f) {
                var_s0 = (s16)((temp_s0 == 0));
                arg0->unk92 = (s16) temp_s1;
                var_v0 = ((var_s0 & 1) + ((u8) arg0->unkB99 * 2)) << 0x30;
            } else {
                var_s0 = temp_s0 != 0;
                arg0->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (var_s0 + ((u8) arg0->unkB99 * 2)) << 0x30;
            }
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_00719100 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(arg0);
            func_006319F0(arg0);
            arg0->act[3] = (u8) var_s0;
            return;
        }
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
    } else {
        if (arg0->act[3] == 0) {
            arg0->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        } else {
            arg0->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)arg0->model->unk824 + 0x40));
        }
        func_00636AD0(arg0, 1);
    }
}


void F2_func_005A33A0(DrawObjFull *arg0) {
    s32 temp_v1;

    arg0->unk54A |= 0x1F;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_v1 = arg0->act[2];
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            return;
        }
        arg0->act[2] = temp_v1 + 1;
        arg0->unk54F = 0xA0;
        arg0->unkBA0 |= 0x140;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
        if (arg0->type == 0) {
            func_001AF240((s32) arg0->kind);
        }
        if (func_001AF540(arg0) == 1) {
            D_0048BF60.unkA7 = 1;
        }
        arg0->visible = 1;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 0.0f, (s16 *)(F2_D_00719060 + ((arg0->kind + ((u8) arg0->unkB99 * 4)) * 8)));
        func_005A4880(arg0, FIELD(arg0, f32, 0x1EC), 0.0f, (s16 *)(F2_D_00719060 + ((arg0->kind + ((u8) arg0->unkB99 * 4)) * 8)));
        func_0055C4E0((Thing *) arg0);
        func_005A6630(arg0, 3U);
        return;
    }
    func_0055C030((Thing *) arg0, 1.0f);
    func_005A6630(arg0, 3U);
}


void F2_func_005A36D0(u8 *arg0) {
    u8 frame[0x80];
    Thing *temp_s3;
    f32 *var_a0;
    f32 temp_f0;
    s32 temp_s0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_v1;
    s32 temp_a0;
    s32 temp_a1;
    u8 *temp_v0;
    u8 *var_a2;
    u8 *var_a3;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x70);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    temp_a1 = FIELD((F2_D_00760631 + (FIELD(arg0, u8, 0xB35) * 0x60)), u8, 0);
    if (((s32) temp_a1 < 0x32) && (temp_s3 = &D_003FFCA0[temp_a1], (temp_s3 != NULL)) && (temp_s3->active != 0)) {
        if (temp_s3->visible == 0) {
            return;
        }
        if (temp_s3->model != NULL) {
            temp_a0 = FIELD(arg0, u8, 3);
            if (temp_a0 != 3) {
                if (temp_a0 != 2) {
                    if (temp_a0 != 1) {
                        var_a1 = 0x24;
                        FIELD(frame, f32, 0x70) = -17.0f;
                        FIELD(frame, f32, 0x74) = -10.0f;
                        FIELD(frame, f32, 0x78) = 33.0f;
                    } else {
                        FIELD(frame, f32, 0x74) = 0.0f;
                        var_a1 = 0x25;
                        FIELD(frame, f32, 0x70) = 9.0f;
                        FIELD(frame, f32, 0x78) = 10.0f;
                    }
                } else {
                    var_a1 = 0x24;
                    FIELD(frame, f32, 0x70) = -6.0f;
                    FIELD(frame, f32, 0x74) = 20.0f;
                    FIELD(frame, f32, 0x78) = -25.0f;
                }
            } else {
                FIELD(frame, f32, 0x70) = 0.0f;
                var_a1 = 0x26;
                FIELD(frame, f32, 0x78) = 0.0f;
                FIELD(frame, f32, 0x74) = 18.0f;
            }
            temp_s0 = var_a1 * 4;
            if (FIELD((temp_s0 + (u8 *)temp_s3->model), s32, 0x820) != 0) {
                temp_v0 = FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x828);
                FIELD((frame + 0x60), f32, 0) = FIELD(temp_v0, f32, 0x70);
                FIELD((frame + 0x60), f32, 4) = (f32) FIELD(temp_v0, f32, 0x74);
                FIELD((frame + 0x60), f32, 8) = (f32) FIELD(temp_v0, f32, 0x78);
                FIELD(frame, f32, 0x60) *= -1.0f;
                FIELD(frame, f32, 0x64) *= -1.0f;
                FIELD(frame, f32, 0x68) *= -1.0f;
                temp_f0 = FIELD(frame, f32, 0x60) * FIELD(arg0, f32, 0xB4);
                FIELD(frame, f32, 0x60) = temp_f0;
                FIELD(frame, f32, 0x64) *= FIELD(arg0, f32, 0xB8);
                FIELD(frame, f32, 0x68) *= FIELD(arg0, f32, 0xBC);
                FIELD(frame, f32, 0x70) += temp_f0;
                FIELD(frame, f32, 0x74) += FIELD(frame, f32, 0x64);
                FIELD(frame, f32, 0x78) += FIELD(frame, f32, 0x68);
                func_00191410((f32 *)(frame + 0x70), FIELD((temp_s0 + (u8 *)temp_s3->model), f32 *, 0x820));
                var_a2 = (u8 *)(u8 *)arg0 + 0x50;
                var_a1_2 = 8;
                FIELD(frame, f32, 0x70) += FIELD(FIELD((temp_s0 + (u8 *)temp_s3->model), u8 *, 0x820), f32, 0x30);
                FIELD(frame, f32, 0x74) += FIELD(FIELD((temp_s0 + (u8 *)temp_s3->model), u8 *, 0x820), f32, 0x34);
                FIELD(frame, f32, 0x78) += FIELD(FIELD((temp_s0 + (u8 *)temp_s3->model), u8 *, 0x820), f32, 0x38);
                FIELD(arg0, f32, 0x38) = (f32) FIELD((frame + 0x70), f32, 0);
                FIELD(arg0, f32, 0x3C) = (f32) FIELD((frame + 0x70), f32, 4);
                FIELD(arg0, f32, 0x40) = (f32) FIELD((frame + 0x70), f32, 8);
                var_a3 = FIELD((temp_s0 + (u8 *)temp_s3->model), u8 *, 0x820);
                do {
                    var_a1_2 -= 1;
                    temp_v1 = FIELD(var_a3, s32, 4);
                    FIELD(var_a2, s32, 0) = (s32) FIELD(var_a3, s32, 0);
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(var_a2, s32, 4) = temp_v1;
                    var_a2 = (u8 *)((u8 *)var_a2 + 8);
                } while (var_a1_2 > 0);
            }
        }
    }
}


void F2_func_005A39E0(u8 *arg0) {
    s32 temp_a1;

    temp_a1 = FIELD(arg0, u8, 8);
    if (temp_a1 != 4) {
        if (temp_a1 != 1) {
            return;
        }
        if (FIELD(arg0, u8, 9) != 0xBA) {
            return;
        }
        F2_func_005A36D0(arg0);
        return;
    }
    if (FIELD(arg0, u8, 9) != 9) {
        return;
    }
    F2_func_005A36D0(arg0);
}


void F2_func_005A3A60(DrawObjFull *arg0) {
    s32 temp_a0;

    if ((func_005C14C0(arg0, 0x1A4U) != 0) || (!(D_0048BF60.unkC6 & 8) && (D_0048BF60.unkBA == 0))) {
        temp_a0 = arg0->unkF4[0x49];
        if ((temp_a0 != 0x54) && (temp_a0 != 0x51) && (temp_a0 != 0x4C) && (temp_a0 != 0x4B) && (temp_a0 != 0x48) && (temp_a0 != 0x45)) {
            return;
        }
        arg0->unkF4[0x49] = 0;
        arg0->unkF4[0x4C] = 2;
        arg0->unkF4[0x4F] &= 0xF7;
    }
}


s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0) {
    ObjModel *temp_s2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 var_f0;
    s32 temp_s0;
    s32 temp_v0_2;
    u32 var_s1;
    u32 var_v1;
    u8 *temp_a0;
    u8 *temp_v0;

    temp_s2 = arg0->model;
    func_00543410(arg0, fparg0);
    var_s1 = 0;
    while (var_s1 < (u8) arg0->unk524) {
        temp_a0 = (u8 *)arg0 + (var_s1 << 5);
        FIELD(arg0, f32, 0x4FC) = (f32) arg0->unk4E4[0];
        FIELD(arg0, f32, 0x500) = (f32) arg0->unk4E4[1];
        FIELD(arg0, f32, 0x504) = (f32) arg0->unk4E4[2];
        FIELD(temp_a0, s16, 0x1FC) = 2;
        FIELD(temp_a0, s32, 0x1F4) = 0;
        var_f0 = func_00191A70((f32) arg0->unkBC8 / 8192.0f);
        FIELD(temp_a0, f32, 0x1F8) = var_f0;
        if (!(var_f0 <= 1.0f)) {
            var_f0 = 1.0f;
        }
        var_s1 += 1;
        FIELD(temp_a0, f32, 0x1F8) = (f32) (1.0f - var_f0);
    }
    func_0055CE10(arg0, 1U, fparg0, 1);
    func_0055CE10(arg0, 0U, fparg0, 1);
    func_0055CE10(arg0, 1U, fparg0, 0);
    temp_f12 = FIELD(arg0, f32, 0x218);
    temp_s0 = func_0055CE10(arg0, 0U, fparg0, 0) & 0xFF;
    func_0055CB30(arg0, 1U, temp_f12, 1.0f - temp_f12);
    temp_f12_2 = FIELD(arg0, f32, 0x1F8);
    func_0055CB30(arg0, 0U, temp_f12_2, 1.0f - temp_f12_2);
    func_0055C3D0((Thing *) arg0, FIELD(arg0->model, u8 *, 0));
    var_v1 = 0;
    while (var_v1 < (u8) arg0->unk524) {
        temp_v0 = (u8 *)arg0 + (var_v1 << 5);
        var_v1 += 1;
        FIELD(temp_v0, s16, 0x1FC) = 0;
    }
    temp_v0_2 = FIELD(arg0, u16, 0xFC8);
    if (temp_v0_2 != 0) {
        FIELD(arg0, u16, 0xFC8) = (u16) (temp_v0_2 - 1);
        FIELD(arg0, f32, 0xFC4) = (f32) (FIELD(arg0, f32, 0xFC4) + FIELD(arg0, f32, 0xFC0));
        F2_func_00193210(*FIELD(temp_s2, s32 *, 0), FIELD(arg0, f32, 0xFC4), 0);
        F2_func_00193210(*FIELD(temp_s2, s32 *, 0), FIELD(arg0, f32, 0xFC4), 1);
        if (FIELD(arg0, u16, 0xFC8) == 0) {
            FIELD(arg0, f32, 0xFC4) = 0.0f;
            FIELD(arg0, f32, 0xFC0) = 0.0f;
        }
    }
    return temp_s0;
}


s32 F2_func_005A8320(DrawObjFull *arg0) {
    u8 frame[0x60];
    f32 var_f20;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 var_v0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s2_2;
    s32 temp_s2_4;
    s32 temp_s2_6;
    s32 var_s2;
    s64 var_v0_2;
    u16 *temp_a1_2;
    u16 *temp_a1_3;
    u16 *temp_s2;
    u16 *temp_s2_3;
    u16 *temp_s2_5;
    u16 *temp_s2_7;
    s32 var_v0_3;
    u32 temp_v0;
    s32 temp_a0;
    s32 temp_s0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;

    var_v0 = arg0->unkBCE;
    temp_s0 = arg0->unkB9B;
    temp_a0 = FIELD((D_006E5945 + ((u16) arg0->unkCA8 * 0x44)), u8, 0);
    if (temp_a0 != 4) {
        var_s2 = 1;
        if (temp_a0 != 5) {
            var_s2 = 0;
            if (temp_a0 != 7) {
                var_s2 = 2;
                if (temp_a0 != 2) {

                } else {
                    var_s2 = 0;
                }
            }
        }
    } else {
        var_s2 = 1;
    }
    if (arg0->kind == D_0048BF60.unk1D) {
        if (arg0->unkFAA != 0) {
            var_v0_2 = (s64)(var_v0 + ((s16)(((arg0->ctrl.rangle & 0xFFF0) - (arg0->unkFA8 & 0xFFF0))))) << 0x30;
            goto block_12;
        }
    } else {
        var_v0_2 = (s64)func_00346C50(arg0->unk38, arg0->unkD74) << 0x30;
block_12:
        var_v0 = (s16) (var_v0_2 >> 0x30);
    }
    temp_v0 = (((s16)(var_v0)) - arg0->unk92) & 0xFFFF;
    temp_a0_2 = temp_v0 < 0x2000U;
    if ((temp_a0_2 != 0) || (temp_v0 >= 0xE000U)) {
        temp_a0_3 = var_s2 * 8;
        temp_a1 = arg0->unk520;
        if (temp_a1 == FIELD((F2_D_007194D0 + temp_a0_3), u16, 0)) {
            return 1;
        }
        if ((temp_a1 == FIELD((F2_D_007194D6 + temp_a0_3), u16, 0)) && (temp_v0 < 0x2000U) && (temp_v0 >= 0x18E4U)) {
            return 1;
        }
        if ((temp_a1 == FIELD((F2_D_007194D4 + temp_a0_3), u16, 0)) && (temp_v0 >= 0xE001U) && (temp_v0 < 0xE71CU)) {
            return 1;
        }
        arg0->unkB9B = 0;
        temp_s2 = (u16 *)(F2_D_007194D0 + temp_a0_3);
        var_f20 = func_005A41B0(arg0, (s32) *temp_s2, 0U);
        temp_v0_2 = func_005A3E60(arg0, (s32) *temp_s2);
        FIELD((frame + 0x58), s16, 0) = (s16) FIELD(temp_v0_2, s16, 0);
        FIELD((frame + 0x58), s16, 2) = (s16) FIELD(temp_v0_2, s16, 2);
        FIELD((frame + 0x58), s16, 4) = (s16) FIELD(temp_v0_2, s16, 4);
        FIELD((frame + 0x58), s16, 6) = (s16) FIELD(temp_v0_2, s16, 6);
        arg0->unkB9B = temp_s0;
        var_v0_3 = *temp_s2;
        goto block_57;
    }
    if ((temp_a0_2 == 0) && (temp_v0 < 0x6000U)) {
        temp_s2_2 = var_s2 * 8;
        temp_a0_4 = arg0->unk520;
        if (temp_a0_4 == FIELD((F2_D_007194D6 + temp_s2_2), u16, 0)) {
            return 1;
        }
        temp_a1_2 = (u16 *)(F2_D_007194D0 + temp_s2_2);
        if ((temp_a0_4 == *temp_a1_2) && (temp_v0 < 0x271CU)) {
            return 1;
        }
        if ((temp_a0_4 == FIELD((F2_D_007194D2 + temp_s2_2), u16, 0)) && (temp_v0 >= 0x58E4U)) {
            return 1;
        }
        arg0->unkB9B = 0;
        temp_s2_3 = (u16 *)(F2_D_007194D6 + temp_s2_2);
        var_f20 = func_005A41B0(arg0, (s32) *temp_a1_2, 0U);
        temp_v0_3 = func_005A3E60(arg0, (s32) *temp_s2_3);
        FIELD((frame + 0x58), s16, 0) = (s16) FIELD(temp_v0_3, s16, 0);
        FIELD((frame + 0x58), s16, 2) = (s16) FIELD(temp_v0_3, s16, 2);
        FIELD((frame + 0x58), s16, 4) = (s16) FIELD(temp_v0_3, s16, 4);
        FIELD((frame + 0x58), s16, 6) = (s16) FIELD(temp_v0_3, s16, 6);
        arg0->unkB9B = temp_s0;
        var_v0_3 = *temp_s2_3;
        goto block_57;
    }
    if ((temp_v0 >= 0x6000U) && (temp_v0 < 0xA000U)) {
        temp_s2_4 = var_s2 * 8;
        temp_a0_5 = arg0->unk520;
        if (temp_a0_5 == FIELD((F2_D_007194D2 + temp_s2_4), u16, 0)) {
            return 1;
        }
        if ((temp_a0_5 == FIELD((F2_D_007194D6 + temp_s2_4), u16, 0)) && (temp_v0 < 0x671CU)) {
            return 1;
        }
        if ((temp_a0_5 == FIELD((F2_D_007194D4 + temp_s2_4), u16, 0)) && (temp_v0 >= 0x98E4U)) {
            return 1;
        }
        arg0->unkB9B = 0;
        temp_s2_5 = (u16 *)(F2_D_007194D2 + temp_s2_4);
        var_f20 = func_005A41B0(arg0, (s32) FIELD((F2_D_007194D0 + temp_s2_4), u16, 0), 0U);
        temp_v0_4 = func_005A3E60(arg0, (s32) *temp_s2_5);
        FIELD((frame + 0x58), s16, 0) = (s16) FIELD(temp_v0_4, s16, 0);
        FIELD((frame + 0x58), s16, 2) = (s16) FIELD(temp_v0_4, s16, 2);
        FIELD((frame + 0x58), s16, 4) = (s16) FIELD(temp_v0_4, s16, 4);
        FIELD((frame + 0x58), s16, 6) = (s16) FIELD(temp_v0_4, s16, 6);
        arg0->unkB9B = temp_s0;
        var_v0_3 = *temp_s2_5;
        goto block_57;
    }
    temp_s2_6 = var_s2 * 8;
    temp_a0_6 = arg0->unk520;
    if (temp_a0_6 == FIELD((F2_D_007194D4 + temp_s2_6), u16, 0)) {
        return 1;
    }
    if ((temp_a0_6 == FIELD((F2_D_007194D2 + temp_s2_6), u16, 0)) && (temp_v0 < 0xA71CU)) {
        return 1;
    }
    temp_a1_3 = (u16 *)(F2_D_007194D0 + temp_s2_6);
    if ((temp_a0_6 == *temp_a1_3) && (temp_v0 >= 0xD8E4U)) {
        return 1;
    }
    arg0->unkB9B = 0;
    temp_s2_7 = (u16 *)(F2_D_007194D4 + temp_s2_6);
    var_f20 = func_005A41B0(arg0, (s32) *temp_a1_3, 0U);
    temp_v0_5 = func_005A3E60(arg0, (s32) *temp_s2_7);
    FIELD((frame + 0x58), s16, 0) = (s16) FIELD(temp_v0_5, s16, 0);
    FIELD((frame + 0x58), s16, 2) = (s16) FIELD(temp_v0_5, s16, 2);
    FIELD((frame + 0x58), s16, 4) = (s16) FIELD(temp_v0_5, s16, 4);
    FIELD((frame + 0x58), s16, 6) = (s16) FIELD(temp_v0_5, s16, 6);
    arg0->unkB9B = temp_s0;
    var_v0_3 = *temp_s2_7;
block_57:
    arg0->unk520 = (s16) var_v0_3;
    func_005A4890(arg0, (frame + 0x58), var_f20, 20.0f, 0);
    func_0055C4E0((Thing *) arg0);
    return 0;
}


void F2_func_005A8840(void) {
    u8 frame[0x10];
    s32 var_v1;
    s8 *var_a0;

    var_a0 = (s8 *)frame;
    var_v1 = 0xC;
    if ((s32)frame != NULL) {
        do {
            *var_a0 = 0;
            var_v1 -= 1;
            var_a0 += 1;
        } while (var_v1 != 0);
    }
}


void F2_func_005A8F20(u8 *arg0) {
    u8 frame[0x50];
    s32 temp_v1;
    u8 *var_s0;
    s32 temp_a2;
    u8 *var_s1;

    var_s1 = FIELD(arg0, u8 *, 0x28);
    var_s0 = FIELD(arg0, u8 *, 0x24);
    FIELD(frame, s64, 0x48) = F2_D_002497E0;
    FIELD(frame, s64, 0x40) = F2_D_002497E8;
    temp_a2 = FIELD(arg0, u8, 8);
    if (temp_a2 != 2) {
        if (temp_a2 != 1) {
            if (temp_a2 != 0) {
                return;
            }
            FIELD(arg0, s16, 0xC) = 2;
            FIELD(arg0, s16, 0xE) = 0;
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
            return;
        }
        temp_v1 = FIELD(arg0, s16, 0xC) - 1;
        FIELD(arg0, s16, 0xC) = temp_v1;
        if (((s16)(temp_v1)) > 0) {
            if (var_s1 != NULL) {
                FIELD(var_s1, f32, 0x30) = (f32) FIELD(((FIELD(arg0, s16, 0xE) * 4) + (s32)frame), f32, 0x48);
                FIELD(var_s1, f32, 0x34) = (f32) FIELD(((FIELD(arg0, s16, 0xE) * 4) + (s32)frame), f32, 0x40);
            }
            if (var_s0 != NULL) {
                FIELD(var_s0, f32, 0x30) = (f32) FIELD(((FIELD(arg0, s16, 0xE) * 4) + (s32)frame), f32, 0x48);
            }
        } else {
            func_00680CA0(var_s1);
            FIELD(arg0, u8 *, 0x28) = NULL;
            var_s1 = NULL;
            func_006808F0(var_s0);
            FIELD(arg0, u8 *, 0x24) = NULL;
            var_s0 = NULL;
        }
        FIELD(arg0, s16, 0xE) = (s16) (FIELD(arg0, s16, 0xE) + 1);
        if ((var_s1 == NULL) && (var_s0 == NULL)) {
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
        }
    } else {
        func_005436F0(arg0);
    }
}


void F2_func_005A92B0(u8 *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_a0_2;
    s32 temp_a0;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_s2;

    temp_s0 = FIELD(arg0, u8 *, 0x24);
    temp_s2 = FIELD(arg0, u8 *, 0x28);
    temp_s1 = (u8 *)(u8 *)arg0 + 0x80;
    if (temp_s0 != NULL) {
        if (FIELD(temp_s0, u8, 8) == 2) {
            if (FIELD(temp_s0, u8, 9) != 0x12) {
                goto block_4;
            }
        } else {
block_4:
            FIELD(arg0, u8, 8) = 3U;
        }
    }
    temp_a0 = FIELD(arg0, u8, 8);
    if (temp_a0 != 3) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                FIELD(arg0, u8, 8) = (u8) (temp_a0 + 1);
                FIELD(arg0, s16, 0xE) = 0;
                temp_v1 = (D_00306590.unkC == 0) ? 0x14 : 0xA;
                FIELD(arg0, s16, 0x12) = temp_v1;
                FIELD(arg0, s16, 0x10) = temp_v1;
                goto block_11;
            }
block_11:
            temp_v0 = FIELD(arg0, s16, 0xE) - 1;
            FIELD(arg0, s16, 0xE) = temp_v0;
            if (((s16)(temp_v0)) < 0) {
                FIELD(arg0, s16, 0xE) = (s16) ((D_00306590.unkC == 0) ? 6 : 3);
            }
            temp_f2 = D_00239CF0 * func_00340080((u8) ((s8)(((FIELD(arg0, s16, 0xE) & 3) * 2))));
            temp_f0 = D_00239D64 + temp_f2;
            FIELD(temp_s2, f32, 4) = temp_f0;
            FIELD(temp_s2, f32, 8) = temp_f0;
            FIELD(temp_s2, f32, 0xC) = (f32) (D_00239CF4 + temp_f2);
            temp_a0_2 = FIELD(temp_s0, u16, 0x1F2);
            if ((temp_a0_2 == 0x114) || (temp_a0_2 == 0x116) || (temp_a0_2 == 0x118)) {
                FIELD(arg0, f32, 0x80) = (f32) FIELD(temp_s2, f32, 4);
                FIELD(temp_s1, f32, 4) = (f32) FIELD(temp_s2, f32, 8);
                FIELD(temp_s1, f32, 8) = (f32) FIELD(temp_s2, f32, 0xC);
                FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
            }
        } else {
            temp_v1_2 = FIELD(arg0, s16, 0x10) - 1;
            FIELD(arg0, s16, 0x10) = temp_v1_2;
            if (((s16)(temp_v1_2)) < 0) {
                FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
                return;
            }
            temp_f1 = (f32) FIELD(arg0, s16, 0x10) / (f32) FIELD(arg0, s16, 0x12);
            FIELD(temp_s2, f32, 4) = (f32) (FIELD(arg0, f32, 0x80) * temp_f1);
            FIELD(temp_s2, f32, 8) = (f32) (FIELD(temp_s1, f32, 4) * temp_f1);
            FIELD(temp_s2, f32, 0xC) = (f32) (FIELD(temp_s1, f32, 8) * temp_f1);
        }
    } else {
        func_00680CA0(temp_s2);
        func_005436F0(arg0);
    }
}


void F2_func_005AAE20(u8 *arg0) {
    Task *temp_v0;
    Task *temp_v0_2;
    Task *temp_v0_3;
    Task *temp_v0_4;
    Task *temp_v0_5;
    f32 var_f0;
    s32 temp_v1;
    s32 temp_a1;
    u8 *var_s0;

    var_s0 = arg0;
loop_25:
    temp_a1 = FIELD(var_s0, u8, 0);
    if (temp_a1 != 0xFF) {
        if (temp_a1 != 4) {
            if (temp_a1 != 3) {
                if (temp_a1 != 2) {
                    if (temp_a1 != 1) {
                        if (temp_a1 != 0) {

                        } else {
                            temp_v0 = func_00543600(1);
                            if (temp_v0 != NULL) {
                                FIELD(temp_v0, s8, 0) = 1;
                                FIELD(temp_v0, s8, 2) = 5;
                                FIELD(temp_v0, s32, 0x18) = 0;
                                FIELD(temp_v0, s32, 0x28) = 0;
                                FIELD(temp_v0, u8, 3) = (u8) FIELD(var_s0, u8, 0);
                                FIELD(temp_v0, u8, 4) = (u8) FIELD(var_s0, u8, 1);
                                FIELD(temp_v0, u8, 5) = (u8) FIELD(var_s0, u8, 2);
                                FIELD(temp_v0, s32, 0x70) = (s32) FIELD(var_s0, s32, 4);
                                temp_v0->onKill = (void (*)()) F2_func_005AB090;
                            }
                            goto block_24;
                        }
                    } else {
                        temp_v0_2 = func_00543600(1);
                        if (temp_v0_2 != NULL) {
                            FIELD(temp_v0_2, s8, 0) = 1;
                            FIELD(temp_v0_2, s8, 2) = 5;
                            FIELD(temp_v0_2, s32, 0x18) = 0;
                            FIELD(temp_v0_2, s32, 0x28) = 0;
                            FIELD(temp_v0_2, u8, 3) = (u8) FIELD(var_s0, u8, 0);
                            FIELD(temp_v0_2, u8, 4) = (u8) FIELD(var_s0, u8, 1);
                            FIELD(temp_v0_2, u8, 5) = (u8) FIELD(var_s0, u8, 2);
                            temp_v0_2->unkB[0] = FIELD(var_s0, u8, 3);
                            FIELD(temp_v0_2, s32, 0x70) = (s32) FIELD(var_s0, s32, 4);
                            temp_v0_2->onKill = (void (*)()) F2_func_005AB190;
                        }
                        goto block_24;
                    }
                } else {
                    temp_v0_3 = func_00543600(1);
                    if (temp_v0_3 != NULL) {
                        FIELD(temp_v0_3, s8, 0) = 1;
                        FIELD(temp_v0_3, s8, 2) = 5;
                        FIELD(temp_v0_3, s32, 0x18) = 0;
                        FIELD(temp_v0_3, s32, 0x28) = 0;
                        FIELD(temp_v0_3, u8, 3) = (u8) FIELD(var_s0, u8, 0);
                        FIELD(temp_v0_3, u8, 4) = (u8) FIELD(var_s0, u8, 1);
                        FIELD(temp_v0_3, u8, 5) = (u8) FIELD(var_s0, u8, 2);
                        temp_v0_3->unkB[0] = FIELD(var_s0, u8, 3);
                        FIELD(temp_v0_3, s32, 0x70) = (s32) FIELD(var_s0, s32, 4);
                        temp_v0_3->onKill = (void (*)()) F2_func_005AB380;
                    }
                    goto block_24;
                }
            } else {
                temp_v0_4 = func_00543600(1);
                if (temp_v0_4 != NULL) {
                    FIELD(temp_v0_4, s8, 0) = 1;
                    FIELD(temp_v0_4, s8, 2) = 5;
                    FIELD(temp_v0_4, s32, 0x18) = 0;
                    FIELD(temp_v0_4, s32, 0x28) = 0;
                    FIELD(temp_v0_4, u8, 3) = (u8) FIELD(var_s0, u8, 0);
                    FIELD(temp_v0_4, u8, 4) = (u8) FIELD(var_s0, u8, 1);
                    FIELD(temp_v0_4, u8, 5) = (u8) FIELD(var_s0, u8, 2);
                    temp_v1 = FIELD(var_s0, s32, 4);
                    if (temp_v1 >= 0) {
                        var_f0 = (f32) temp_v1;
                    } else {
                        var_f0 = 2.0f * (f32) (((u32) temp_v1 >> 1) | (temp_v1 & 1));
                    }
                    FIELD(temp_v0_4, f32, 0x70) = var_f0;
                    temp_v0_4->onKill = (void (*)()) F2_func_005AB650;
                }
                goto block_24;
            }
        } else {
            temp_v0_5 = func_00543600(1);
            if (temp_v0_5 != NULL) {
                FIELD(temp_v0_5, s8, 0) = 1;
                FIELD(temp_v0_5, s8, 2) = 5;
                FIELD(temp_v0_5, s32, 0x18) = 0;
                FIELD(temp_v0_5, s32, 0x28) = 0;
                FIELD(temp_v0_5, u8, 3) = (u8) FIELD(var_s0, u8, 0);
                FIELD(temp_v0_5, u8, 4) = (u8) FIELD(var_s0, u8, 1);
                FIELD(temp_v0_5, u8, 5) = (u8) FIELD(var_s0, u8, 2);
                temp_v0_5->unkB[0] = FIELD(var_s0, u8, 3);
                FIELD(temp_v0_5, s32, 0x70) = (s32) FIELD(var_s0, s32, 4);
                temp_v0_5->onKill = (void (*)()) F2_func_005AB730;
            }
block_24:
            var_s0 = (u8 *)((u8 *)var_s0 + 8);
        }
        goto loop_25;
    }
}


void F2_func_005AB090(u8 *arg0) {
    u8 frame[0x40];
    f32 temp_f1;
    u8 *temp_s1;
    u8 *temp_v0;
    s32 temp_v1;

    temp_v1 = FIELD(arg0, u8, 8);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            func_005436F0(arg0);
            return;
        }
        temp_v0 = F2_func_005ABAA0((s32) FIELD(arg0, u8, 4));
        FIELD(arg0, u8 *, 0x24) = temp_v0;
        FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_v0, f32, 0x3C);
        FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
        goto block_4;
    }
block_4:
    temp_s1 = FIELD(arg0, u8 *, 0x24);
    func_0018FAB0((f32 *)(frame + 0x30), FIELD(temp_s1, Mat44 *, 0x1F0));
    FIELD(frame, f32, 0x30) += FIELD(temp_s1, f32, 0x38);
    FIELD(frame, f32, 0x34) += FIELD(temp_s1, f32, 0x3C);
    FIELD(frame, f32, 0x38) += FIELD(temp_s1, f32, 0x40);
    temp_f1 = FIELD(arg0, f32, 0x70);
    if ((FIELD(temp_s1, f32, 0x3C) <= temp_f1) && !(FIELD(arg0, f32, 0x74) <= temp_f1)) {
        func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
    }
    FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s1, f32, 0x3C);
}


void F2_func_005AB190(u8 *arg0) {
    u8 frame[0x40];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    u8 *temp_s0;
    u8 *temp_v0;
    s32 temp_a1;
    s32 temp_v1;

    temp_v1 = FIELD(arg0, u8, 8);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            func_005436F0(arg0);
            return;
        }
        temp_v0 = F2_func_005ABAA0((s32) FIELD(arg0, u8, 4));
        FIELD(arg0, u8 *, 0x24) = temp_v0;
        FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_v0, f32, 0x218);
        FIELD(arg0, f32, 0x78) = (f32) FIELD(temp_v0, f32, 0x21C);
        FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
        goto block_4;
    }
block_4:
    temp_s0 = FIELD(arg0, u8 *, 0x24);
    func_0018FAB0((f32 *)(frame + 0x30), FIELD(temp_s0, Mat44 *, 0x1F0));
    temp_a1 = FIELD(arg0, u8, 0xB);
    if (temp_a1 != 3) {
        if (temp_a1 != 2) {
            if (temp_a1 != 1) {
                if (temp_a1 != 0) {

                } else {
                    temp_f1 = FIELD(arg0, f32, 0x70);
                    if ((FIELD(temp_s0, f32, 0x218) <= temp_f1) && !(FIELD(arg0, f32, 0x74) <= temp_f1)) {
                        func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
                    }
                }
            } else {
                temp_f1_2 = FIELD(arg0, f32, 0x70);
                if (!(FIELD(temp_s0, f32, 0x218) < temp_f1_2) && (FIELD(arg0, f32, 0x74) < temp_f1_2)) {
                    func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
                }
            }
        } else {
            temp_f1_3 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0x21C) <= temp_f1_3) && !(FIELD(arg0, f32, 0x78) <= temp_f1_3)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
        }
    } else {
        temp_f1_4 = FIELD(arg0, f32, 0x70);
        if (!(FIELD(temp_s0, f32, 0x21C) < temp_f1_4) && (FIELD(arg0, f32, 0x78) < temp_f1_4)) {
            func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
        }
    }
    FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x218);
    FIELD(arg0, f32, 0x78) = (f32) FIELD(temp_s0, f32, 0x21C);
}


void F2_func_005AB380(u8 *arg0) {
    u8 frame[0x40];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 var_f0;
    u8 *temp_s0;
    u8 *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    temp_v1 = FIELD(arg0, u8, 8);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            func_005436F0(arg0);
        } else {
            temp_v0 = F2_func_005ABAA0((s32) FIELD(arg0, u8, 4));
            FIELD(arg0, u8 *, 0x24) = temp_v0;
            temp_v1_2 = FIELD(arg0, u8, 0xB);
            switch (temp_v1_2) {
            case 0:
            case 1:
                var_f0 = FIELD(temp_v0, f32, 0xB4);
block_8:
                FIELD(arg0, f32, 0x74) = var_f0;
                break;
            case 2:
            case 3:
                var_f0 = FIELD(temp_v0, f32, 0xB8);
                goto block_8;
            case 4:
            case 5:
                var_f0 = FIELD(temp_v0, f32, 0xBC);
                goto block_8;
            }
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
            goto block_10;
        }
    } else {
block_10:
        temp_s0 = FIELD(arg0, u8 *, 0x24);
        func_0018FAB0((f32 *)(frame + 0x30), FIELD(temp_s0, Mat44 *, 0x1F0));
        temp_v1_3 = FIELD(arg0, u8, 0xB);
        switch (temp_v1_3) {
        case 0:
            temp_f1 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0xB4) <= temp_f1) && !(FIELD(arg0, f32, 0x74) <= temp_f1)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xB4);
            return;
        case 1:
            temp_f1_2 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0xB4) < temp_f1_2) && (FIELD(arg0, f32, 0x74) < temp_f1_2)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xB4);
            return;
        case 2:
            temp_f1_3 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0xB8) <= temp_f1_3) && !(FIELD(arg0, f32, 0x74) <= temp_f1_3)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xB8);
            return;
        case 3:
            temp_f1_4 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0xB8) < temp_f1_4) && (FIELD(arg0, f32, 0x74) < temp_f1_4)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xB8);
            return;
        case 4:
            temp_f1_5 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0xBC) <= temp_f1_5) && !(FIELD(arg0, f32, 0x74) <= temp_f1_5)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xBC);
            return;
        case 5:
            temp_f1_6 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0xBC) < temp_f1_6) && (FIELD(arg0, f32, 0x74) < temp_f1_6)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0xBC);
            return;
        default:
            return;
        }
    }
}


void F2_func_005AB650(u8 *arg0) {
    u8 frame[0x30];
    f32 temp_f1;
    s32 var_a0;
    s32 temp_a1;

    temp_a1 = FIELD(arg0, u8, 8);
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            func_005436F0(arg0);
        } else {
            FIELD(arg0, u8 *, 0x24) = F2_func_005ABAA0((s32) FIELD(arg0, u8, 4));
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
            goto block_4;
        }
    } else {
block_4:
        temp_f1 = FIELD(arg0, f32, 0x70);
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_a0 = (s32) temp_f1;
        } else {
            var_a0 = (s32) (temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        if (FIELD(FIELD(arg0, u8 *, 0x24), s16, 0xF6) == var_a0) {
            func_001B6FD0((f32 *)(frame + 0x20), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
        }
    }
}


void F2_func_005AB730(u8 *arg0) {
    u8 frame[0x40];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 var_f0;
    u8 *temp_s0;
    u8 *temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    temp_v1 = FIELD(arg0, u8, 8);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            func_005436F0(arg0);
        } else {
            temp_v0 = F2_func_005ABAA0((s32) FIELD(arg0, u8, 4));
            FIELD(arg0, u8 *, 0x24) = temp_v0;
            temp_v1_2 = FIELD(arg0, u8, 0xB);
            switch (temp_v1_2) {
            case 0:
            case 1:
                var_f0 = FIELD(temp_v0, f32, 0x214);
block_9:
                FIELD(arg0, f32, 0x74) = var_f0;
                break;
            case 2:
            case 3:
                var_f0 = FIELD(temp_v0, f32, 0x208);
                goto block_9;
            case 4:
            case 5:
                var_f0 = FIELD(temp_v0, f32, 0x20C);
                goto block_9;
            case 6:
            case 7:
                var_f0 = FIELD(temp_v0, f32, 0x210);
                goto block_9;
            }
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
            goto block_11;
        }
    } else {
block_11:
        temp_s0 = FIELD(arg0, u8 *, 0x24);
        func_0018FAB0((f32 *)(frame + 0x30), FIELD(temp_s0, Mat44 *, 0x1F0));
        temp_v1_3 = FIELD(arg0, u8, 0xB);
        switch (temp_v1_3) {
        case 0:
            temp_f1 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0x214) <= temp_f1) && !(FIELD(arg0, f32, 0x74) <= temp_f1)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x214);
            return;
        case 1:
            temp_f1_2 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0x214) < temp_f1_2) && (FIELD(arg0, f32, 0x74) < temp_f1_2)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x214);
            return;
        case 2:
            temp_f1_3 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0x208) <= temp_f1_3) && !(FIELD(arg0, f32, 0x74) <= temp_f1_3)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x208);
            return;
        case 3:
            temp_f1_4 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0x208) < temp_f1_4) && (FIELD(arg0, f32, 0x74) < temp_f1_4)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x208);
            return;
        case 4:
            temp_f1_5 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0x20C) <= temp_f1_5) && !(FIELD(arg0, f32, 0x74) <= temp_f1_5)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x20C);
            return;
        case 5:
            temp_f1_6 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0x20C) < temp_f1_6) && (FIELD(arg0, f32, 0x74) < temp_f1_6)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x20C);
            return;
        case 6:
            temp_f1_7 = FIELD(arg0, f32, 0x70);
            if ((FIELD(temp_s0, f32, 0x210) <= temp_f1_7) && !(FIELD(arg0, f32, 0x74) <= temp_f1_7)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x210);
            return;
        case 7:
            temp_f1_8 = FIELD(arg0, f32, 0x70);
            if (!(FIELD(temp_s0, f32, 0x210) < temp_f1_8) && (FIELD(arg0, f32, 0x74) < temp_f1_8)) {
                func_001B6FD0((f32 *)(frame + 0x30), FIELD(arg0, u8, 5) + (func_001ADEF0(1) & 0xFFFF & 1));
            }
            FIELD(arg0, f32, 0x74) = (f32) FIELD(temp_s0, f32, 0x210);
            return;
        default:
            return;
        }
    }
}


u8 *F2_func_005ABAA0(s32 arg0) {
    u8 *var_v0;

    var_v0 = D_0023BDDC;
loop_4:
    if (var_v0 == NULL) {
        return NULL;
    }
    if (FIELD(var_v0, u8, 0x30) == (arg0 & 0xFF)) {
        return var_v0;
    }
    var_v0 = FIELD(var_v0, u8 *, 0x1C);
    goto loop_4;
}


void F2_func_005ABAE0(u8 *arg0) {
    s8 *temp_a1_2;
    s32 temp_v1;
    u8 *temp_a1;

    temp_a1 = FIELD(arg0, u8 *, 0x28);
    if (temp_a1 != NULL) {
        if ((FIELD(temp_a1, s16, 0x540) <= 0) || (*D_003AEF75 != 0)) {
            goto block_4;
        }
    } else {
block_4:
        FIELD(arg0, u8, 8) = 0xFFU;
    }
    if (FIELD(arg0, u8, 8) != 0) {
        func_005436F0(arg0);
    } else {
        temp_a1_2 = &F2_D_003134E4[FIELD(temp_a1, u8, 3)];
        temp_v1 = *temp_a1_2 - 1;
        *temp_a1_2 = temp_v1;
        if (((s8)(temp_v1)) < 0) {
            FIELD(arg0, u8, 8) = (u8) (FIELD(arg0, u8, 8) + 1);
        }
    }
}


void *func_00561050(s32 id, s32 wait, s32 a2) {
    ItemObj *temp_v0;
    s32 var_v0;
    s64 temp_v1;

    temp_v0 = func_00560900(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->active = 1;
    temp_v0->unk2 = 8;
    temp_v0->id = id;
    temp_v0->unk4 = 0;
    temp_v0->draw = D_00341EB0;
    temp_v0->unk238 = 0xFF;
    temp_v0->update = func_00563170;
    temp_v0->unk218 = 0.0f;
    F2_func_00345610((u8 *) temp_v0, (s16)(id));
    temp_v0->unk1 = 0;
    if (D_00306590.unkC != 0) {
        temp_v1 = (s16)(wait);
        var_v0 = temp_v1 >> 1;
        if (temp_v1 < 0) {
            var_v0 = (s32) (temp_v1 + 1) >> 1;
        }
    } else {
        var_v0 = (s32) ((s16)(wait));
    }
    temp_v0->frame = (s16) var_v0;
    temp_v0->pos[2] = 0.0f;
    temp_v0->pos[1] = 0.0f;
    temp_v0->pos[0] = 0.0f;
    temp_v0->rot[2] = 0;
    temp_v0->rot[1] = 0;
    temp_v0->rot[0] = 0;
    temp_v0->scale[2] = 1.0f;
    temp_v0->scale[1] = 1.0f;
    temp_v0->scale[0] = 1.0f;
    func_0018F7C0(temp_v0->mat);
    func_005AEA90(temp_v0, a2);
    return temp_v0;
}


s32 func_00578300(f32 f, u8 *t, u8 *a, void *d, u8 *k) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 var_f1;
    s16 *temp_a1;
    s32 temp_a0;
    s32 var_v1;
    s64 var_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    u8 *temp_v0;

    temp_v1 = FIELD(d, u8, 0x13);
    if ((s32) temp_v1 >= 0xC8) {
        *k = FIELD(d, u8, 0x11);
        return (s32) ((f32) FIELD(d, s16, 2) * FIELD(a, f32, 0xBDC));
    }
    if ((s32) temp_v1 >= 0x90) {
        *k = 0;
        return 0;
    }
    temp_f0 = func_001916E0((f32 *) (t + 0x38), (f32 *) (a + 0x38));
    if (temp_f0 < 140.0f) {
        var_a0 = 0;
    } else {
        var_a0 = 2;
        if (temp_f0 < 600.0f) {
            var_a0 = 1;
        }
    }
    temp_a1 = D_00707390[FIELD(t, u8, 3)];
    if (temp_a1 != NULL) {
        temp_v0 = (u8 *)temp_a1 + ((((s16)(var_a0)) + (FIELD(d, u8, 0x13) * 3)) * 4);
        var_v1 = FIELD(temp_v0, s16, 0);
        *k = (u8) FIELD(temp_v0, s16, 2);
    } else {
        *k = 0;
        var_v1 = 0x64;
    }
    temp_f0_2 = (f32) -0x7FFF;
    var_f1 = (f32) ((s16)(((s32) (D_00700090[FIELD(d, u8, 0x13)] * ((s16)(var_v1))) / 100))) * FIELD(a, f32, 0xBDC) * f;
    if (var_f1 < temp_f0_2) {
        var_f1 = temp_f0_2;
    } else {
        temp_f0_3 = (f32) 0x7FFF;
        if (!(var_f1 <= temp_f0_3)) {
            var_f1 = temp_f0_3;
        }
    }
    if (!(f <= 1.0f)) {
        temp_v1_2 = *k;
        if ((s32) temp_v1_2 < 2) {
            *k = temp_v1_2 + 1;
        }
    }
    temp_a0 = F2_D_0074C710[FIELD(d, u8, 0x13)];
    if (FIELD(t, s16, 0xC52) < temp_a0) {
        FIELD(t, s16, 0xC52) = temp_a0;
    }
    return (s32) ((s16)((s32) (s64)var_f1));
}


void func_00578B30(DrawObjFull *o, f32 speed) {
    s32 temp_v1;
    s32 temp_a1;

    if (o->visible != 0) {
        temp_a1 = o->kind;
        temp_v1 = F2_D_00718320[temp_a1];
        if (temp_v1 != 0) {
            ((s16 (*)(DrawObjFull *, s32, f32)) temp_v1)(o, temp_a1 * 4, speed);
        }
    }
}


void func_005929E0(Zone *z) {
    u8 frame[0x60];
    s32 *temp_a0_2;
    s32 *temp_a0_3;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 *temp_a1_4;
    s32 *temp_v1_2;
    s32 temp_a0_5;
    s32 temp_a1_3;
    s32 temp_a3;
    s32 temp_a4;
    s32 var_s0;
    u16 *temp_v1;
    u16 *temp_v1_10;
    u16 *temp_v1_3;
    u16 *temp_v1_4;
    u16 *temp_v1_6;
    u16 *temp_v1_7;
    u16 *temp_v1_8;
    u16 *temp_v1_9;
    s32 temp_a0_4;
    s32 temp_v1_12;
    s32 temp_v1_5;
    s32 temp_a0;
    s32 temp_a5;
    s32 temp_v1_11;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 var_v0;
    u8 *temp_s1;

    temp_s1 = z->who;
    temp_a0 = FIELD(temp_s1, u8, 2);
    var_s0 = 0;
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                goto block_139;
            }
            if (FIELD(z, s32, 0x58) == 2) {
                temp_a0_2 = z->u.def;
                if (FIELD((D_004747C1 + ((s32) (((s32) temp_a0_2 * 2) + (u8 *)temp_a0_2) << 5)), u8, 0) == 1) {
                    return;
                }
                goto block_9;
            }
            temp_a0_3 = z->u.def;
            if ((FIELD((D_004747C1 + ((s32) (((s32) temp_a0_3 * 2) + (u8 *)temp_a0_3) << 5)), u8, 0) == 0) && !(*D_0048AFB4[D_00306590.unk1C] & (1 << (s32) temp_a0_3))) {
block_9:
                FIELD(temp_s1, s8, 0xAD0) = (s8) z->u.def;
                temp_a5 = z->unk3E;
                if (temp_a5 == 5) {
                    if ((FIELD(temp_s1, u8, 3) == D_0048BF60.unk1D) && (FIELD(z, s32, 0x58) == 0)) {
                        temp_a1 = z->u.def;
                        if ((FIELD((D_004747C1 + ((s32) (((s32) temp_a1 * 2) + (u8 *)temp_a1) << 5)), u8, 0) == 0) && !(*D_0048AFB6[D_00306590.unk1C] & (1 << (s32) temp_a1))) {
                            FIELD(temp_s1, s8, 0xAB8) = 1;
                            FIELD(temp_s1, s8, 0xAD0) = (s8) z->u.def;
                            FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
                            FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x18);
                            temp_a1_2 = z->u.def;
                            if (!(FIELD((D_0048AFBA + (D_00306590.unk1C * 0xC)), u16, 0) & (1 << (s32) temp_a1_2))) {
                                func_005406B0((s32) D_00306590.unk1C, (s32) temp_a1_2, 3);
                            }
                            D_00476DC5[D_0048BF60.unk1D] = 1;
                            if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                temp_v1 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                *temp_v1 |= (1 << (s32) z->u.def) & 0xFFFF;
                            }
                            goto block_88;
                        }
                    }
                } else {
                    temp_v1_2 = z->u.def;
                    temp_a3 = 1 << (s32) temp_v1_2;
                    if (*D_0048AFB0[D_00306590.unk1C] & temp_a3) {
                        if (FIELD(z, s32, 0x58) != 0) {
                            FIELD(temp_s1, u8, 0xAB9) = 0U;
                        } else if (temp_a5 != 6) {
                            if (temp_a5 != 2) {
                                if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                    func_00590B40(1);
                                    temp_v1_3 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_3 |= (1 << (s32) z->u.def) & 0xFFFF;
                                }
                                if (z->unk6C == -2) {
                                    if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                        func_005400A0(2, 0x28, 0x3C);
                                    }
                                    FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 9);
                                    func_00540700((s32) D_00306590.unk1C, (s32) z->u.def, 0);
                                } else {
                                    FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 5);
                                    if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                        temp_a0_4 = z->unk5A[7];
                                        if (temp_a0_4 != 0xFFFF) {
                                            func_00540100((s32) temp_a0_4, 0x14, 0x28, 3);
                                        }
                                        func_00590B40(1);
                                        temp_v1_4 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                        *temp_v1_4 |= (1 << (s32) z->u.def) & 0xFFFF;
                                    }
                                }
                                FIELD(temp_s1, s8, 0xAB8) = 1;
                                goto block_54;
                            }
                            temp_v1_5 = *D_003967D6[FIELD(temp_s1, u8, 0xC92)];
                            if (((s32) temp_v1_5 >= 0x19E) && ((s32) temp_v1_5 < 0x1A2)) {
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x21);
                                FIELD(temp_s1, s8, 0xAB8) = 1;
                                z->unk5A[5] = 0xC8;
                                FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
                                if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                    temp_v1_6 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_6 |= (1 << (s32) z->u.def) & 0xFFFF;
                                }
                                func_005C4260();
                            } else if (z->unk6C == temp_v1_5) {
                                if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                    func_00590B40(1);
                                    func_005400A0(2, 0x28, 0x3C);
                                    temp_v1_7 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_7 |= (1 << (s32) z->u.def) & 0xFFFF;
                                }
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 3);
                                FIELD(temp_s1, s8, 0xAB8) = 1;
                                FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
                                func_00540700((s32) D_00306590.unk1C, (s32) z->u.def, 0);
                                func_00583F10((DrawObjFull *) temp_s1, (u16) FIELD(z, s16, 0x6C));
                                func_005C4260();
                            } else {
                                FIELD(temp_s1, u8, 0xAB9) = 0U;
                                FIELD(temp_s1, s8, 0xAB8) = 0;
                            }
                        } else if ((s16) z->unk5A[5] != 0) {
                            if (!(FIELD((D_0048AFBA + (D_00306590.unk1C * 0xC)), u16, 0) & temp_a3)) {
                                z->unk5A[5] = (s16) z->unk5A[5] - ((s16)(func_00540F40((s16) z->unk5A[6], FIELD(temp_s1, u8, 0xC92))));
                            }
                            if ((s16) z->unk5A[5] <= 0) {
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x25);
                                if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                    func_005400A0(2, 0x1E, 0x28);
                                }
                                func_00540700((s32) D_00306590.unk1C, (s32) z->u.def, 0);
                                FIELD(temp_s1, s8, 0xAB8) = 1;
block_54:
                                FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
                            } else {
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x23);
                                FIELD(temp_s1, s8, 0xAB8) = 0;
                                FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
                                func_001B70B0((f32 *)(FIELD(FIELD(temp_s1, u8 *, 0x34), s32, 0x85C) + 0x30), F2_func_00543FD0((s32) FIELD(z, u8, 0x44), 5));
                            }
                        }
                        FIELD(temp_s1, s8, 0xABA) = 0;
                        goto block_88;
                    }
                    if (temp_a5 != 2) {
                        if (temp_a5 == 6) {
                            return;
                        }
                        temp_a1_3 = FIELD(z, s32, 0x58);
                        if (temp_a1_3 != 3) {
                            if (temp_a1_3 != 2) {
                                if (temp_a1_3 != 1) {
                                    if (temp_a1_3 != 0) {
                                        return;
                                    }
                                    if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                        func_00590B40(1);
                                        temp_v1_8 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                        *temp_v1_8 |= (1 << (s32) z->u.def) & 0xFFFF;
                                    }
                                    if (*D_0048AFB6[D_00306590.unk1C] & (1 << (s32) z->u.def)) {
                                        FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x27);
                                        var_s0 = 1;
                                        if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                            func_005400A0(1, 0x28, 0x3C);
                                            goto block_71;
                                        }
                                    } else {
                                        FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 1);
                                        func_00540700((s32) D_00306590.unk1C, (s32) z->u.def, 3);
block_71:
                                        var_s0 = 1;
                                    }
                                    goto block_87;
                                }
                                if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                                    func_00590B40(1);
                                    temp_v1_9 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_9 |= (1 << (s32) z->u.def) & 0xFFFF;
                                }
                                FIELD(temp_s1, s32, 0xACC) = 0x430C0000;
                                var_s0 = 1;
                                FIELD(temp_s1, u8, 0xAB9) = 0x1AU;
                                goto block_87;
                            }
                            if (FIELD((D_004747C1 + ((s32) (((s32) temp_v1_2 * 2) + (u8 *)temp_v1_2) << 5)), u8, 0) == 0) {
                                func_0064F3F0(D_00306590.unk1C & 0xFF, (s32) temp_v1_2 & 0xFF, 1);
                                func_00540E10((u8) FIELD(&D_00306590, s8, 0x1C), (u8) FIELD(z, s8, 0x40), 1);
                                FIELD(temp_s1, u8, 0xAB9) = 0x1DU;
                            } else {
                                func_0064F3F0(D_00306590.unk1C & 0xFF, (s32) temp_v1_2 & 0xFF, 0);
                                func_00540E10((u8) FIELD(&D_00306590, s8, 0x1C), (u8) FIELD(z, s8, 0x40), 0);
                                FIELD(temp_s1, u8, 0xAB9) = 0x1EU;
                            }
                            goto block_87;
                        }
                        if (func_001AF540((DrawObjFull *) temp_s1) != 0) {
                            func_00590B40(1);
                            temp_v1_10 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                            *temp_v1_10 |= (1 << (s32) z->u.def) & 0xFFFF;
                        }
                        FIELD(temp_s1, s32, 0xACC) = 0x430C0000;
                        var_s0 = 1;
                        FIELD(temp_s1, u8, 0xAB9) = 0x29U;
block_87:
                        FIELD(temp_s1, s8, 0xAB8) = 1;
                        FIELD(temp_s1, s8, 0xABA) = 0;
                        FIELD(temp_s1, s8, 0xAD0) = (s8) z->u.def;
                        FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
block_88:
                        func_0018FAB0((f32 *)(frame + 0x50), &D_00470090.partMtx[z->unk44]);
                        temp_v1_11 = FIELD(temp_s1, u8, 0xAB9);
                        if ((temp_v1_11 == 0x1A) || (temp_v1_11 == 0x29)) {
                            func_001913A0((f32 *)(frame + 0x40), D_006D7630[z->unk48], D_00470090.partMtx[z->unk44].m[0]);
                        } else {
                            func_001913A0((f32 *)(frame + 0x40), D_006D7600[z->unk48], D_00470090.partMtx[z->unk44].m[0]);
                        }
                        if ((var_s0 != 0) && ((s8) z->unk72 == 1)) {
                            z->unk72 = -1U;
                            temp_v1_12 = (u16) z->unk6A;
                            func_00593920((s32) (temp_v1_12 & 0xF000) >> 0xC, temp_v1_12 & 0x1FF);
                        }
                        goto block_139;
                    }
                }
            }
        } else {
            FIELD(temp_s1, s8, 0xABA) = 0;
            FIELD(temp_s1, s8, 0xAD0) = (s8) z->u.def;
            FIELD(temp_s1, s8, 0xAD1) = (s8) FIELD(z, s32, 0x50);
            FIELD(temp_s1, s8, 0xAB8) = 1;
            if (*D_0048AFB0[D_00306590.unk1C] & (1 << (s32) z->u.def)) {
                var_v0 = D_0023A8F0[z->unk48] + 5;
            } else {
                var_v0 = D_0023A8F0[z->unk48] + 1;
            }
            FIELD(temp_s1, u8, 0xAB9) = var_v0;
            func_0018FAB0((f32 *)(frame + 0x50), &D_00470090.partMtx[z->unk44]);
            temp_v1_13 = FIELD(temp_s1, u8, 0xAB9);
            if ((temp_v1_13 == 0x1A) || (temp_v1_13 == 0x29)) {
                func_001913A0((f32 *)(frame + 0x40), D_006D7630[z->unk48], D_00470090.partMtx[z->unk44].m[0]);
            } else {
                func_001913A0((f32 *)(frame + 0x40), D_006D7600[z->unk48], D_00470090.partMtx[z->unk44].m[0]);
            }
            goto block_139;
        }
    } else {
        temp_a1_4 = z->u.def;
        temp_v1_14 = FIELD((D_004747C1 + ((s32) (((s32) temp_a1_4 * 2) + (u8 *)temp_a1_4) << 5)), u8, 0);
        if (temp_v1_14 != 2) {
            if (temp_v1_14 != 1) {
                temp_a4 = 1 << (s32) temp_a1_4;
                if (temp_v1_14 != 0) {
                    goto block_139;
                }
                if (*D_0048AFB0[D_00306590.unk1C] & temp_a4) {
                    FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x27);
                    goto block_124;
                }
                temp_a0_5 = FIELD(z, s32, 0x58);
                if (temp_a0_5 != 3) {
                    if (temp_a0_5 != 2) {
                        if (temp_a0_5 != 1) {
                            if (temp_a0_5 != 0) {
                                return;
                            }
                            if (*D_0048AFB4[D_00306590.unk1C] & temp_a4) {
                                FIELD(temp_s1, u8, 0xAB9) = 7U;
                            } else if (*D_0048AFB6[D_00306590.unk1C] & temp_a4) {
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 0x27);
                            } else {
                                FIELD(temp_s1, u8, 0xAB9) = (u8) (D_0023A8F0[z->unk48] + 1);
                            }
                            goto block_124;
                        }
                        FIELD(temp_s1, s32, 0xACC) = 0x43280000;
                        FIELD(temp_s1, u8, 0xAB9) = 0x1AU;
                        goto block_124;
                    }
                    goto block_124;
                }
                FIELD(temp_s1, s32, 0xACC) = 0x43280000;
                FIELD(temp_s1, u8, 0xAB9) = 0x29U;
block_124:
                func_0018FAB0((f32 *)(frame + 0x50), &D_00470090.partMtx[z->unk44]);
                temp_v1_15 = FIELD(temp_s1, u8, 3);
                if ((temp_v1_15 != 0x2D) && (temp_v1_15 != 0x29) && (temp_v1_15 != 0x1B) && (temp_v1_15 != 0x16) && (temp_v1_15 != 1)) {

                } else {
                    func_001913A0((f32 *)(frame + 0x40), (const f32 *)(F2_D_00719550 + (z->unk48 * 0xC)), D_00470090.partMtx[z->unk44].m[0]);
                }
                FIELD(temp_s1, s8, 0xAB8) = 1;
                goto block_139;
            }
        } else {
            FIELD(temp_s1, u8, 0xAB9) = 7U;
            FIELD(temp_s1, s8, 0xAB8) = 1;
            func_0018FAB0((f32 *)(frame + 0x50), &D_00470090.partMtx[z->unk44]);
            temp_v1_16 = FIELD(temp_s1, u8, 3);
            if ((temp_v1_16 != 0x2D) && (temp_v1_16 != 0x29) && (temp_v1_16 != 0x1B) && (temp_v1_16 != 0x16) && (temp_v1_16 != 1)) {

            } else {
                func_001913A0((f32 *)(frame + 0x40), (const f32 *)(F2_D_00719550 + (z->unk48 * 0xC)), D_00470090.partMtx[z->unk44].m[0]);
            }
block_139:
            func_003404F0((f32 *)((u8 *)temp_s1 + 0xABC), (const f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) (frame + 0x40)));
            FIELD(temp_s1, s32, 0xAC8) = (s32) z->unk4C;
            FIELD(temp_s1, s8, 0xABB) = (s8) z->unk44;
        }
    }
}


void func_00598E30(DrawObjFull *o) {
    f32 var_f0;
    s64 temp_s0;
    s64 temp_s1;
    s64 var_s0;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;
    u8 *var_v0_2;

    o->unk54A |= 0x18;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            o->act[2] = temp_a0 + 1;
            o->unk54F = 0x90;
            o->unkD10[0] = 1;
            func_00635920(o);
            temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s0 = (s16)(((o->unkF4[0x58] & 0x80) == 0));
            temp_s1 = (s16)(func_00346C50(o->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - o->unk92)))) < 16384.0f) {
                var_s0 = (s16)((temp_s0 == 0));
                o->unk92 = (s16) temp_s1;
                var_v0 = ((var_s0 & 1) + ((u8) o->unkB99 * 2)) << 0x30;
            } else {
                var_s0 = temp_s0 != 0;
                o->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (var_s0 + ((u8) o->unkB99 * 2)) << 0x30;
            }
            func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006D6E90 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(o);
            func_006319F0(o);
            o->act[3] = (u8) var_s0;
            return;
        }
        if (func_0055C030((Thing *) o, 1.0f) != 0) {
            o->act[2] += 1;
        }
    } else {
        if (o->act[3] == 0) {
            o->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)o->model->unk824 + 0x40));
            var_f0 = D_00239DD8;
            var_v0_2 = o->model->unk824;
        } else {
            o->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)o->model->unk824 + 0x40));
            var_f0 = D_00239CDC;
            var_v0_2 = o->model->unk824;
        }
        FIELD(var_v0_2, f32, 0x114) = var_f0;
        func_00636AD0(o, 1);
    }
}


void func_005984F0(DrawObjFull *o) {
    s64 temp_s1;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            o->act[2] = temp_a0 + 1;
            o->unk54F = 0x90;
            o->unkD10[0] = 1;
            func_00635920(o);
            temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s1 = (s16)(func_00346C50(o->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - o->unk92)))) < 16384.0f) {
                o->unk92 = (s16) temp_s1;
                var_v0 = (s64)((u8) o->unkB99 * 2) << 0x30;
            } else {
                o->unk92 = temp_s1 + 0x7FFF + 1;
                var_v0 = (s64)(((u8) o->unkB99 * 2) + 1) << 0x30;
            }
            func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006D6E00 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(o);
            func_006319F0(o);
            return;
        }
        if (func_0055C030((Thing *) o, 1.0f) != 0) {
            o->act[2] += 1;
        }
    } else {
        o->unkBA0 |= 0x140;
        o->unk544 = 0;
        func_005C5A90(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 8;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        o->unkBA0 |= 0x400000;
        func_0064C620(o, 1U);
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0.0f;
    }
}


void func_00599B10(DrawObjFull *o) {
    s64 temp_s1;
    s64 var_v0;
    s32 temp_a0;
    u8 *temp_v0;

    o->unk54A |= 0x18;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 2) {
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {
                return;
            }
            o->act[2] = temp_a0 + 1;
            o->unk54F = 0x90;
            o->unkD10[0] = 1;
            func_00635920(o);
            temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
            if (temp_v0 == NULL) {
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
            temp_s1 = (s16)(func_00346C50(o->unk38, (const f32 *)((u8 *)temp_v0 + 0x38)));
            if (func_00191A70((f32) ((s16)((temp_s1 - o->unk92)))) < 16384.0f) {
                o->unk92 = (s16) temp_s1;
                var_v0 = (s64)((u8) o->unkB99 * 2) << 0x30;
                o->act[3] = 0;
            } else {
                o->unk92 = temp_s1 + 0x7FFF + 1;
                o->act[3] = 1;
                var_v0 = (s64)(((u8) o->unkB99 * 2) + 1) << 0x30;
            }
            func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006D6ED0 + (((s16)((var_v0 >> 0x30))) * 8)));
            func_001B7290(o);
            func_006319F0(o);
            return;
        }
        if (func_0055C030((Thing *) o, 1.0f) != 0) {
            o->act[2] += 1;
        }
    } else {
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
        if (o->act[3] == 0) {
            o->unk92 -= 0x4000;
            func_0018FB70(D_00239CDC, (f32 *)((u8 *)o->model->unk824 + 0x40));
        } else {
            o->unk92 += 0x4000;
            func_0018FB70(D_00239DD8, (f32 *)((u8 *)o->model->unk824 + 0x40));
        }
        func_00636AD0(o, 1);
    }
}


void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b) {
    u8 frame[0x80];
    s16 *var_a2;
    s16 *var_a3_2;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a1_2;
    s64 temp_v0;
    s64 var_v0;
    s64 var_v0_2;
    u8 *var_a2_2;
    u8 *var_a3;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;

    temp_s0 = o->unkBA4;
    if (!(o->unkBA0 & 0x20) || (func_005A4390(o, id, a, b) == 0)) {
        o->unkB9C = o->unkB9B;
        var_v0 = (s64) id << 0x30;
        if (o->unkBA0 & 8) {
            o->unkB9C = 3;
            var_v0 = (s64) id << 0x30;
        }
        temp_v0 = var_v0 >> 0x30;
        o->unk520 = id;
        if (temp_v0 != 0x2003) {
            if ((temp_v0 != 0x2051) && (temp_v0 != 0x2050)) {
                goto block_32;
            }
            if ((FIELD((D_006E5944 + ((u16) o->unkCA8 * 0x44)), u8, 0) == 1) && ((s32) o->unkB9B < 2)) {
                temp_v0_2 = func_005A3E60(o, id & 0xFFFF);
                FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_2, s16, 0);
                FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_2, s16, 2);
                FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_2, s16, 4);
                FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_2, s16, 6);
                func_005A4890(o, (frame + 0x78), a, b, 0xFF);
                if (temp_s0 & 2) {
                    o->unkBA4 |= 2;
                }
                func_005A4490(o, 0x2002, 0.0f, 10.0f);
                o->unk204[0xC] = 1;
                o->unk520 = id;
                return;
            }
            if (o->unkB9B == 1) {
                var_a3 = o->unk204;
                var_a2 = (s16 *)(frame + 0x50);
                var_a1 = 4;
                do {
                    var_a1 -= 1;
                    temp_v1 = FIELD(var_a3, s32, 4);
                    FIELD(var_a2, s32, 0) = (s32) FIELD(var_a3, s32, 0);
                    var_a3 += 8;
                    FIELD(var_a2, s32, 4) = temp_v1;
                    var_a2 = (s16 *)((u8 *)var_a2 + 8);
                } while (var_a1 > 0);
                o->unkB9B = 0;
                if (temp_v0 == 0x2050) {
                    var_v0_2 = 0x200C;
                } else {
                    var_v0_2 = 0x200D;
                }
                temp_v0_3 = func_005A3E60(o, ((s16)(var_v0_2)) & 0xFFFF);
                FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_3, s16, 0);
                FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_3, s16, 2);
                FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_3, s16, 4);
                FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_3, s16, 6);
                func_005A4890(o, (frame + 0x78), a, b, 0xFF);
                o->unkB9B = 1;
                if (FIELD(frame, u16, 0x5E) == 0x82) {
                    var_a2_2 = o->unk204;
                    var_a3_2 = (s16 *)(frame + 0x50);
                    var_a1_2 = 4;
                    do {
                        var_a1_2 -= 1;
                        temp_v1_2 = FIELD(var_a3_2, s32, 4);
                        FIELD(var_a2_2, s32, 0) = (s32) FIELD(var_a3_2, s32, 0);
                        var_a3_2 = (s16 *)((u8 *)var_a3_2 + 8);
                        FIELD(var_a2_2, s32, 4) = temp_v1_2;
                        var_a2_2 += 8;
                    } while (var_a1_2 > 0);
                    return;
                }
                temp_v0_4 = func_005A3E60(o, id & 0xFFFF);
                FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_4, s16, 0);
                FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_4, s16, 2);
                FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_4, s16, 4);
                FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_4, s16, 6);
                if (temp_s0 & 2) {
                    o->unkBA4 |= 2;
                }
                func_005A4890(o, (frame + 0x78), a, b, 0xFF);
                return;
            }
            temp_v0_5 = func_005A3E60(o, id & 0xFFFF);
            FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_5, s16, 0);
            FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_5, s16, 2);
            FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_5, s16, 4);
            FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_5, s16, 6);
            func_005A4890(o, (frame + 0x78), a, b, 0xFF);
            return;
        }
        if ((o->unkB98 == 5) && (a < 1.0f) && (FIELD((D_006E5944 + ((u16) o->unkCA8 * 0x44)), u8, 0) == 1) && ((s32) o->unkB9B < 2)) {
            temp_v0_6 = func_005A3E60(o, id & 0xFFFF);
            FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_6, s16, 0);
            FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_6, s16, 2);
            FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_6, s16, 4);
            FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_6, s16, 6);
            func_005A4890(o, (frame + 0x78), 62.0f, b, 0xFF);
            return;
        }
block_32:
        temp_v0_7 = func_005A3E60(o, id & 0xFFFF);
        FIELD((frame + 0x78), s16, 0) = (s16) FIELD(temp_v0_7, s16, 0);
        FIELD((frame + 0x78), s16, 2) = (s16) FIELD(temp_v0_7, s16, 2);
        FIELD((frame + 0x78), s16, 4) = (s16) FIELD(temp_v0_7, s16, 4);
        FIELD((frame + 0x78), s16, 6) = (s16) FIELD(temp_v0_7, s16, 6);
        func_005A4890(o, (frame + 0x78), a, b, 0xFF);
    }
}


void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m) {
    o->unk520 = (s16) FIELD(m, u16, 6);
    func_005A4890(o, m, a, b, 0xFF);
}


void func_005A4E70(DrawObjFull *o, void *a, void *b, f32 w) {
    u8 frame[0x50];
    MotionSet *temp_v0;
    f32 temp_f20;

    func_005A4890(o, a, 0.0f, 0.0f, 0xFF);
    o->unk4E4[0] = 0.0f;
    o->unk4E4[1] = 0.0f;
    o->unk4E4[2] = 0.0f;
    func_005A3D10(o, (frame + 0x40), b);
    temp_v0 = func_005A3FB0(o, FIELD(frame, s8, 0x40));
    if (temp_v0 != NULL) {
        func_0055CB90(o, temp_v0, (u32) FIELD(frame, s16, 0x48), 1U, 0.0f, 1);
        func_0055CB90(o, temp_v0, (u32) FIELD(frame, s16, 0x4A), 0U, 0.0f, 1);
        FIELD(o, f32, 0x1F8) = w;
        temp_f20 = 1.0f - w;
        FIELD(o, f32, 0x218) = w;
        func_0055CB30(o, 1U, w, temp_f20);
        func_0055CB30(o, 0U, w, temp_f20);
    }
}


void func_005A7450(void) {
    s32 var_a4;
    s32 var_a5;
    s32 var_v1;
    u8 *temp_v1;

    var_a5 = 0;
    var_v1 = 0 << 6;
    do {
        var_a4 = 0x1F;
loop_2:
        temp_v1 = (u8 *)&D_00470090 + var_v1 + (var_a4 * 2);
        var_a4 -= 1;
        FIELD(temp_v1, u16, 0x2F00) = (u16) FIELD((D_006E36D0 + (D_0048BF60.unkBA << 5)), u16, 8);
        if (var_a4 >= 0) {
            goto loop_2;
        }
        var_a5 += 1;
        var_v1 = var_a5 << 6;
    } while (var_a5 < 0x80);
}


void func_005A74C0(void) {
    Mat44 *var_a2;
    f32 temp_v0_2;
    s32 var_a1;
    s32 var_a4;
    s32 var_s0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u8 *temp_a5;
    u8 *temp_v0;
    u8 *var_a3;

    D_004700AC = 0;
    D_00470090.active = 1;
    D_00470091 = 1;
    var_v1 = 0;
    D_00470092 = 4;
    do {
        FIELD(((u8 *)&D_00470090 + var_v1), s8, 0x7545) = 0;
        var_v1 += 1;
    } while (var_v1 < 8);
    var_v1_2 = 0;
    FIELD((u8 *)&D_00470090, s32, 0x894) = -1;
    D_00470090.offset[2] = 0.0f;
    D_00470090.offset[1] = 0.0f;
    D_00470090.offset[0] = 0.0f;
    do {
        temp_v0 = (u8 *)&D_00470090 + (var_v1_2 * 4);
        var_v1_2 += 1;
        FIELD(temp_v0, s32, 0x2C70) = 0;
    } while (var_v1_2 < 4);
    var_a4 = 0;
    do {
        temp_a5 = (u8 *)&D_00470090 + (var_a4 * 4);
        D_00470090.partMtxPtr[var_a4] = NULL;
        var_a3 = (u8 *)&D_00470090 + (var_a4 << 6) + 0x5540;
        var_a2 = &D_00470090.partMtx[var_a4];
        var_a1 = 8;
loop_6:
        var_a1 -= 1;
        temp_v0_2 = FIELD(var_a3, f32, 4);
        var_a2->m[0][0] = FIELD(var_a3, f32, 0);
        var_a3 = (u8 *)((u8 *)var_a3 + 8);
        var_a2->m[0][1] = temp_v0_2;
        var_a2 = (Mat44 *)((u8 *)var_a2 + 8);
        if (var_a1 > 0) {
            goto loop_6;
        }
        var_a4 += 1;
        FIELD(temp_a5, s32, 0x920) = -1;
    } while (var_a4 < 0x80);
    var_s0 = 0;
    var_v1_3 = 0 * 2;
    do {
        memset((u8 *)&D_00470090 + ((var_v1_3 + var_s0) << 5) + 0x4F40, 0, 0x60U);
        var_s0 += 1;
        var_v1_3 = var_s0 * 2;
    } while (var_s0 < 0x10);
    D_0048BE14[0] = 0.0f;
    D_0048BE18 = 0;
    D_0048BE1C = 0;
    D_0048BE20 = 0;
    D_0048AEAA[0] = 0;
    D_0048BF60.unk3A = 0;
    func_0058E400();
}


void func_005A94E0(Obj250L *t) {
    f32 temp_f3;
    f32 temp_f5;
    s32 temp_v1;
    s32 temp_a3;
    s32 temp_a1;
    u8 *temp_a4;

    if (*F2_D_003B31F7 == 0) {
        func_005436F0(t);
        return;
    }
    if ((u32) (*D_003AEF75 - 1) >= 2U) {
        if (*D_003AEF75 == 3) {
            return;
        }
        temp_a1 = t->unk8[0];
        if (temp_a1 != 1) {
            if (temp_a1 != 0) {
                return;
            }
            temp_v1 = t->unk10 - 1;
            t->unk10 = temp_v1;
            if (((s16)(temp_v1)) < 0) {
                t->unkC = 0;
                t->unkE = 0;
                t->unk10 = 0;
                t->unk8[0] += 1;
                goto block_10;
            }
        } else {
block_10:
            temp_a4 = (u8 *)(D_0023A91C[t->unk4] + (t->unkE * 8));
            temp_a3 = FIELD(temp_a4, s32, 4);
            temp_f5 = FIELD(temp_a4, f32, 0);
            temp_f3 = ((((FIELD(temp_a4, f32, 8) - temp_f5) * (f32) (t->unkC - temp_a3)) / (f32) (FIELD(temp_a4, s32, 0xC) - temp_a3)) + temp_f5) * t->unk50.m[2][0];
            D_0030633C += temp_f3;
            D_00306348 += temp_f3;
            t->unkC += 1;
            if (t->unk12 != -1) {
                t->unk10 += 1;
                if (t->unk10 >= t->unk12) {
                    func_005436F0(t);
                    return;
                }
            }
            if (FIELD(temp_a4, s32, 0xC) < t->unkC) {
                t->unkE += 1;
                if (FIELD(temp_a4, s32, 0x14) == -1) {
                    t->unkC = 0;
                    t->unkE = 0;
                }
            }
        }
    }
}

#endif

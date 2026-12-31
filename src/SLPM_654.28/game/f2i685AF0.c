#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "item.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "mapmenu.h"
#include "model.h"
#include "motion.h"
#include "npc.h"
#include "relation.h"
#include "thanatos.h"
#include "thing.h"

ItemObj *func_0067B7A0(void *o);
Thing *F2_func_006E8B00(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E8E90(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006E9CB0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EA0A0(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC070(EnemySet *arg0, u8 *arg1);
Thing *F2_func_006EC2A0(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
char *func_0010AA28(const char *s, s32 c);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern CurveKey *D_0023AF80[];
extern DrawObjFull *D_0023BF8C;
extern MapSprite D_006FEE10[];
extern MapSprite D_006FEFF0[];
extern MapSprite D_006FF1F0[];
extern MapSprite D_006FF350[];
extern MapTile D_006FE570[];
extern MapTile D_006FE758;
extern MapTile D_006FE780;
extern Thing *D_0023BF98;
extern Thing D_003FFCA0[50];
extern Vec3 D_006FD158;
extern Vec4f **D_006F4C98[];
extern Vec4f **D_006F4CCC[];
extern char D_0070BF08[];
extern char D_0070BF10[];
extern char D_0070DDB0[];
extern f32 D_00239CA0;
extern f32 D_00239CF0;
extern f32 D_00239D30;
extern f32 D_0023AE48;
extern f32 D_0023AE50;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern f32 D_00395EA4;
extern f32 D_006F4DC8[];
extern f32 D_006FC1EC[];
extern f32 F2_D_0024928C;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_0024B2B4;
extern f32 F2_D_0024B2B8;
extern f32 F2_D_0024B2BC;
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
extern s16 D_0023AE4C;
extern s16 D_0023AE54;
extern s16 D_0023BB98;
extern s16 D_0023BF94;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006FF4B0[7][2];
extern s16 D_006FF4F0[16][2];
extern s16 D_006FF4F2;
extern s16 D_006FF512;
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];
extern s16 F2_D_00249DF4;
extern s16 F2_D_00249FC8[];
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0024B200;
extern s16 F2_D_0073C530;
extern s16 F2_D_0073C536;
extern s16 F2_D_0073C57E;
extern s16 F2_D_0073C58A;
extern s16 F2_D_0073C59C;
extern s16 F2_D_0073C5A2;
extern s32 *D_0023BFC8;
extern s32 D_0023BFB4;
extern s32 D_0023BFD4;
extern s32 D_00281DBC[];
extern s32 D_00306620;
extern s32 D_0030664C[];
extern s32 D_0048AD94;
extern s32 D_006D67AC[];
extern s32 D_006FC210[];
extern s32 D_007195A4;
extern s32 D_007209B8;
extern s32 D_007209D0;
extern s32 D_00720B18;
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 F2_D_00249F60[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_00249FB4[];
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_0024B240;
extern s32 F2_D_0031388C;
extern s32 F2_D_0048FE74;
extern s32 F2_D_0048FE7C;
extern s32 F2_D_0048FEB4;
extern s32 F2_D_0048FEF4;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_007350C4;
extern s32 F2_D_0073C660[];
extern s32 F2_D_00750340[];
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern s32 F2_D_0076A6C0;
extern s32 F2_D_0076A6E4;
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
extern s64 F2_D_00249108;
extern s8 D_0023BF44;
extern s8 D_0023BF4C;
extern s8 D_0023BF50;
extern s8 D_0023BF54;
extern s8 F2_D_0024B19C;
extern s8 F2_D_0024B1DC;
extern u32 D_0023BE14;
extern u32 D_0048AD9C[];
extern u32 D_006FF680[];
extern u32 D_00710C00[96][3];
extern u32 F2_D_0048FE78[];
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFCC;
extern u8 D_0023AD28[8];
extern u8 D_0023B230[];
extern u8 D_0023BFA0[];
extern u8 D_0023BFE0;
extern u8 D_00306646[];
extern u8 D_00395720[][0x3C];
extern u8 D_00395EA0[0x930];
extern u8 D_00395EB0[];
extern u8 D_00396330[];
extern u8 D_003E8230[][0x1170];
extern u8 D_006FBAD0[];
extern u8 D_006FBAD8[];
extern u8 D_006FBAE0[];
extern u8 D_006FC1D8[];
extern u8 D_006FF510[];
extern u8 D_006FF540[][3];
extern u8 D_006FF790[32];
extern u8 D_006FF7C0[];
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
extern u8 D_0071A04C[];
extern u8 D_0071A050[][0x60];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 D_007209B0[];
extern u8 D_00720AA0[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;
extern u8 D_00724030[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0024B220[];
extern u8 F2_D_0024B2B0;
extern u8 F2_D_00476DD0[];
extern u8 F2_D_00730710[];
extern u8 F2_D_0073E790[];
extern u8 F2_D_0074E948[];
extern u8 F2_D_0074E958[];
extern u8 F2_D_00750860[];
extern u8 F2_D_00750870[];
extern u8 F2_D_00750880[];
extern u8 F2_D_00750973[];
extern u8 F2_D_00750974[];
extern u8 F2_D_00750976[];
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
extern void *D_0023AFF8[];
extern void *D_0023B000[];
extern void *D_0023B094[];
extern void *D_0023BFB8;
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 F2_func_0070F800(u8 *arg0);
f32 F2_func_0070FAC0(u8 *arg0, s32 arg1);
f32 func_00191B60(f32 x);
f32 func_00191B70(f32 x);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_0067DAF0(u8 area);
f32 func_006A89C0(s32 n);
s16 func_00699120(Thing *t, f32 *normal, f32 *at);
s16 func_006A1420(Thing *t, const f32 *at);
s32 F2_func_001C2E20(void);
s32 F2_func_0058B600(void);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_00687AD0(Thing *arg0);
s32 F2_func_0068ABA0(s32 arg0, f32 *arg1, s32 arg2);
s32 F2_func_0068ACB0(f32 *arg0, s32 arg1);
s32 F2_func_0069AE70(u8 *arg0);
s32 F2_func_0069C390(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 F2_func_0069C5C0(u8 *arg0);
s32 F2_func_0069C620(u8 *arg0);
s32 F2_func_0069E4E0(Npc *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069E920(Thing *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069F0D0(s32 arg0);
s32 F2_func_0069F590(Npc *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F7A0(Thing *arg0, f32 fparg0);
s32 F2_func_0069F850(u8 *arg0);
s32 F2_func_0069F940(u8 *arg0, s32 arg1);
s32 F2_func_006B3500(DrawObjFull *arg0);
s32 F2_func_006B3710(u8 *arg0, s32 arg1);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B6A80(void);
s32 F2_func_006B8070(s32 arg0);
s32 F2_func_006B80C0(void);
s32 F2_func_006F0480(u8 *arg0);
s32 F2_func_007017F0(Thing *arg0);
s32 F2_func_00702570(u8 *arg0);
s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0);
s32 func_00111D78(s32 arg0, s32 arg1);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_00193920(void *l);
s32 func_001940B0(void *t);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(void *s);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
void func_001AECB0(void *);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_00540A10(s32 n);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 kind, s32 skip);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00605A10(Thing *t);
s32 func_0060E0D0(Thing *t, u16 *list);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_00678750(Thing *t);
s32 func_00679430(Thing *t);
s32 func_006795C0(Thing *t);
s32 func_006798B0(Thing *t);
s32 func_00679F30(Thing *t);
s32 func_0067A010(Thing *t);
s32 func_0067A560(Thing *t);
s32 func_0067A5E0(Thing *t);
s32 func_0067A650(Thing *t);
s32 func_0067A6B0(Thing *t);
s32 func_0067A830(Thing *t);
s32 func_0067A8A0(Thing *t);
s32 func_0067AB60(Thing *t);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_0067DEE0(void *s);
s32 func_0067E490(s32 *cell, const f32 *p);
s32 func_00685590(DrawObjFull *p);
s32 func_00697C90(Thing *t);
s32 func_006A6F60(void *v, s32 i, f32 *pos);
s32 func_006A7080(void *v, s32 x, s32 y, f32 *pos);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006A87D0(DrawObjFull *o);
s32 func_006A87F0(void);
s32 func_006A8860(u8 room, s16 y);
s32 func_006AB470(s32 part, s32 room);
s32 func_006B5B30(MapSprite *s);
s32 func_006C3270(Thing *t, f32 *to, u16 heading, u16 frames);
s32 func_006CD740(u32 *args);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_00613F90(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_0068BDF0(u8 *arg0, s32 arg1);
s32 F2_func_00709E40(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0);
s8 F2_func_00692D90(u8 *arg0, s32 arg1, s32 arg2);
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
s8 func_0067D8B0(s8 x, s8 y);
u16 *func_001B4600(u8 *s, u16 *dst);
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 strlen(const char *s);
u8 *F2_func_006F03B0(s32 arg0, u8 *arg1, s8 arg2, s8 *arg3, s32 arg4, s32 arg5);
u8 *func_001B4290(s32 mode, u8 *font);
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 *func_006A9550(void *st, u8 *p);
u8 *func_006A9620(void *st, u8 *p);
u8 F2_func_0069AF10(u8 *arg0);
u8 func_00551690(u8 model);
void *func_0067BFA0(s8 n);
void *func_00685190(s32 who, s32 i, s32 alt);
void *func_006854F0(void);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001A09A0(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_0058FD10(s32 arg0);
void F2_func_00590640(s32 a0);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_005B36D0(u8 *arg0, f32 *arg1, s32 arg2);
void F2_func_005B3F50(s32 arg0, Vec3 *arg1);
void F2_func_00688410(u8 *arg0);
void F2_func_00688440(u8 *arg0, s32 arg1);
void F2_func_00688580(u8 *arg0, u8 *arg1);
void F2_func_00688AE0(void);
void F2_func_006899A0(void);
void F2_func_0068B8E0(void);
void F2_func_0068C5B0(void);
void F2_func_00699010(Npc *arg0);
void F2_func_006994C0(Npc *arg0);
void F2_func_00699BD0(Thing *arg0);
void F2_func_0069B530(Thing *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069C590(u8 *arg0);
void F2_func_0069C690(Thing *arg0);
void F2_func_0069D9D0(u8 *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069EDF0(u8 *arg0, s32 arg1);
void F2_func_0069EEE0(u8 *arg0);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_0069FA90(s32 arg0, u8 *arg1);
void F2_func_0069FE70(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_006A0AB0(Npc *arg0);
void F2_func_006B3030(u8 *arg0);
s32 F2_func_006B53D0(void);
void F2_func_006BB200(s32 arg0);
void F2_func_006CA1C0(void);
void F2_func_006E1880(Job *arg0);
void F2_func_006EFF00(u8 *arg0, s32 arg1);
void F2_func_006F04A0(u8 *arg0);
void F2_func_006F1020(DrawObjFull *arg0);
void F2_func_006F1500(DrawObjFull *arg0);
void F2_func_006F1C10(u8 *arg0);
void F2_func_006F1CB0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F1F50(DrawObjFull *arg0, s32 arg1);
void F2_func_006F65F0(Thing *arg0);
void F2_func_006F7030(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F7500(DrawObjFull *arg0, s32 arg1, f32 fparg0);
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
void F2_func_00700430(Thing *arg0);
void F2_func_00701F10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00702C10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0070A0A0(u8 *arg0);
void F2_func_0070AB80(u8 *arg0);
void F2_func_0070CD70(u8 *arg0);
void F2_func_0070D2D0(u8 *arg0);
void F2_func_0070DA60(Thing *arg0);
void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2);
void F2_func_0070FDC0(Thing *arg0, s32 arg1);
void F2_func_0070FE80(Thing *arg0, s32 arg1);
void func_00191510(f32 *v, f32 angle);
void func_00191610(f32 *v, f32 angle);
void func_001AE430(s32 a, s32 b);
void func_001AE9B0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC40(s32 arg0);
void func_001B38B0(u8 *t);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B9140(s32 frames);
void func_001BFFB0(char *src, char *dst);
void func_001C0940(s32 mode, s32 kind);
void func_0034E1C0(void);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_00554600(Thing *t, s32 n);
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
void func_00574C00(s32 id, s32 timer);
void func_00577CA0(Thing *t, u8 motion);
void func_00577EE0(Thing *t);
void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
void func_00588E30(Job *j);
void func_0058DD50(Npc *n);
void func_0058EB70(u8 a, u16 b);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A7A60(u8 k);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005AF010(Thing *t, s8 n);
void func_005C4260(void);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_005E8600(void);
void func_005F3C90(Npc *n);
void func_005F40C0(Npc *n);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00603830(Rot4 rot, const f32 *v, f32 *out);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00639CE0(DrawObjFull *o);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
void func_00652B50(Npc *o, u8 kind);
void func_00678180(Thing *t, u8 act, u8 step);
void func_00678280(Thing *t);
void func_006782F0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00679490(Thing *t);
void func_00679510(Thing *t);
void func_00679700(Thing *t);
void func_006797D0(Thing *t);
void func_00679960(Thing *t, s8 n, s32 a2);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0067A370(Thing *t, s8 n);
void func_0067A500(Thing *t, s32 a);
void func_0067A960(Thing *t);
void func_0067AB10(Thing *t);
void func_0067ACB0(void);
void *func_0067AD30(s8 a, s8 b, s16 type);
void func_0067AF70(void *s);
void func_0067B070(f32 *out, void *s);
void func_0067B550(void *d);
void func_0067BDD0(void *o);
void func_0067C6E0(void);
void func_0067CA80(void);
void func_0067CB00(void *s);
void func_006841A0(void *t);
void func_00686CF0(void);
void func_00686DF0(s32 a);
void func_00686F80(DrawObjFull *p, void *e);
void func_00687BD0(s32 kind, s32 id);
void func_00687E60(s32 n, s32 on);
s32 func_0068A0B0(Npc *n);
void func_0068A6E0(Npc *n);
void func_0068A780(Npc *n);
void func_0068B630(Npc *n);
void func_0068B720(Npc *n);
void func_0068B800(Npc *n);
void func_0068B820(Npc *n);
void func_0068B830(Npc *n);
void func_0068B840(Npc *n);
void func_0068B850(Npc *n);
void func_0068B860(void);
void func_0068B870(Npc *n);
void func_0068C5D0(Thing *t);
void func_0068DF20(Thing *t, f32 start, s32 n, u32 blend);
void func_0068E200(Thing *t);
void func_0068EAF0(Thing *t);
void func_0068F690(DrawObjFull *o);
void func_00693170(Thing *t);
void func_00693460(Thing *t);
void func_006979D0(Thing *t);
void func_00698060(Thing *t, s32 motion, f32 start);
void func_00698160(Thing *t);
void func_00698350(Thing *t);
void func_006985C0(Thing *t);
void func_00698800(Thing *t);
void func_0069DEA0(Thing *t);
void func_0069F120(Thing *t);
void func_0069F510(Thing *t, u8 act, u8 step);
void func_0069FC90(Thing *t);
void func_006A0010(Thing *t);
void func_006A0CC0(Thing *t);
void func_006A11E0(Thing *t, s32 motion, f32 start);
void func_006A3B60(void *arg_spA0, void *arg_spB0, Relation *arg_spC0, f32 *arg_spD0, u8 *arg_spE0, void *arg_spF0, void *arg_sp100, Relation *arg_sp110, f32 *arg_sp120, s16 *arg_sp130, void *arg_sp140, void *arg_sp150, void *arg_sp160, f32 *arg_sp170, s32 arg_sp18C, f32 arg_sp190, f32 arg_sp194, f32 arg_sp1A0, f32 arg_sp1A4);
void func_006A4680(f32 *dist, s32 n, u8 *ids);
u8 *func_006A6140(s32 a, u8 *img, s32 count, s32 tbp);
u8 *func_006A69F0(s32 a, u8 *p, u16 tbp, void *m);
void func_006A6D60(void *v);
void func_006A7170(s32 x, s32 y);
void func_006A7190(s32 clut);
void func_006A71A0(u32 rgba);
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A8970(u8 *out);
void func_006A8C90(void);
void func_006AA0E0(void);
void func_006AB120(void);
void func_006AB4E0(s32 which);
void func_006ABBF0(void *w, char *s);
void func_006ABCB0(void *w, char *s);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC8A0(void);
void func_006AE930(void);
void func_006B38E0(void);
void func_006B5A20(void);
void func_006B72D0(void);
void func_006B89A0(void);
void func_006B95C0(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);
void func_006BA610(void);
void func_006BE520(s8 n, DrawObjFull **o);

s32 F2_func_00687AD0(Thing *arg0) {
    if ((func_00679F30(arg0) != 0) && (func_0067A010(arg0) != 0)) {
        return 1;
    }
    return 0;
}


void F2_func_00688410(u8 *arg0) {
    s16 temp_v1;

    FIELD(arg0, s8, 0xD04) = 0;
    temp_v1 = 0 & 0xFF;
    FIELD(arg0, s16, 0xCF6) = temp_v1;
    FIELD(arg0, s16, 0xCF4) = temp_v1;
    FIELD(arg0, s16, 0xCF2) = temp_v1;
    FIELD(arg0, s16, 0xD02) = temp_v1;
    FIELD(arg0, s16, 0xD00) = temp_v1;
    FIELD(arg0, s16, 0xCFE) = temp_v1;
    FIELD(arg0, s16, 0xCFC) = temp_v1;
    FIELD(arg0, s16, 0xCFA) = temp_v1;
    FIELD(arg0, s16, 0xCF8) = temp_v1;
}


void F2_func_00688440(u8 *arg0, s32 arg1) {
    u8 frame[0x20];
    s16 temp_v0;
    s32 var_v0;

    u8 temp_a2;

    if (FIELD(arg0, u8, 5) == 0) {
        if (FIELD(arg0, u8, 0xBB3) & 1) {
            return;
        }
        temp_a2 = FIELD(arg0, u8, 4);
        if (temp_a2 != 6) {
            if (temp_a2 == 9) {
                return;
            }
            var_v0 = 0;
            if (arg1 != 0) {
                if ((FIELD(arg0, s32, 0x24) == 0) || !(FIELD(arg0, s32, 0xCB0) & 0x800) || !(FIELD(arg0, f32, 0xBEC) < 2000.0f) || (temp_v0 = FIELD(arg0, s16, 0xBF4), ((temp_v0 < 0x6000) == 0)) || (temp_v0 < -0x5FFF)) {
                    FIELD(arg0, u8, 0xD04) = 0;
                    var_v0 = 0;
                } else {
                    var_v0 = 1;
                }
            }
            if (var_v0 != 0) {
                FIELD(arg0, s16, 0xCFE) = 0;
                FIELD(arg0, s16, 0xD00) = (s16)FIELD(arg0, s16, 0xBF4);
                FIELD(arg0, s16, 0xD02) = 0;
            } else {
                FIELD(arg0, s16, 0xCFE) = 0;
                FIELD(arg0, s16, 0xD00) = 0;
                FIELD(arg0, s16, 0xD02) = 0;
                FIELD(arg0, u8, 0xD04) = 0;
            }
            if (FIELD(arg0, u8, 0xD04) == 0) {
                FIELD(arg0, s16, 0xCF0) = 8;
                FIELD(arg0, u8, 0xD04) = 1;
            }
            FIELD(frame, s16, 0x18) = FIELD(arg0, s16, 0xCFE);
            FIELD(frame, s16, 0x1A) = FIELD(arg0, s16, 0xD00);
            FIELD(frame, s16, 0x1C) = FIELD(arg0, s16, 0xD02);
            F2_func_00688580(arg0, (frame + 0x18));
        }
    }
}


void F2_func_00688580(u8 *arg0, u8 *arg1) {
    f32 *temp_a1;
    s16 temp_v1;
    s16 var_v0;
    s64 temp_a2_3;
    s8 temp_a2_2;
    s8 temp_a3;
    u8 temp_a2;
    u8 *temp_a0;

    u8 *temp_s0;

    if (FIELD(arg0, u8, 5) == 0) {
        if (FIELD(arg0, u8, 0xBB3) & 1) {
            return;
        }
        temp_a2 = FIELD(arg0, u8, 4);
        if (temp_a2 != 6) {
            if (temp_a2 == 9) {
                return;
            }
            temp_a3 = FIELD(arg0, s8, 0x211);
            if (!(temp_a3 & 8)) {
                temp_a2_2 = FIELD(arg0, s8, 0x1F1);
                if (!(temp_a2_2 & 8) && !(temp_a3 & 0x10) && !(temp_a2_2 & 0x10)) {
                    if (FIELD(arg1, s16, 0) >= 0x3000) {
                        FIELD(arg1, s16, 0) = 0x2FFF;
                    }
                    if (FIELD(arg1, s16, 0) < -0x2FFF) {
                        FIELD(arg1, s16, 0) = -0x2FFF;
                    }
                    if (FIELD(arg1, s16, 2) >= 0x3000) {
                        FIELD(arg1, s16, 2) = 0x2FFF;
                    }
                    if (FIELD(arg1, s16, 2) < -0x2FFF) {
                        FIELD(arg1, s16, 2) = -0x2FFF;
                    }
                    if (FIELD(arg1, s16, 4) >= 0x3000) {
                        FIELD(arg1, s16, 4) = 0x2FFF;
                    }
                    if (FIELD(arg1, s16, 4) < -0x2FFF) {
                        FIELD(arg1, s16, 4) = -0x2FFF;
                    }
                    temp_v1 = FIELD(arg1, s16, 2);
                    temp_a2_3 = (s16)((temp_v1 - FIELD(arg0, s16, 0xCFA)));
                    if ((temp_a2_3 < 0x401) && (temp_a2_3 >= -0x400)) {
                        FIELD(arg0, s16, 0xCFA) = temp_v1;
                    } else {
                        if (temp_a2_3 > 0) {
                            var_v0 = FIELD(arg0, s16, 0xCFA) + 0x400;
                        } else {
                            var_v0 = FIELD(arg0, s16, 0xCFA) - 0x400;
                        }
                        FIELD(arg0, s16, 0xCFA) = var_v0;
                    }
                    FIELD(arg1, s16, 0) = (s16)FIELD(arg0, s16, 0xCF8);
                    FIELD(arg1, s16, 2) = (s16)FIELD(arg0, s16, 0xCFA);
                    FIELD(arg1, s16, 4) = (s16)FIELD(arg0, s16, 0xCFC);
                    temp_a0 = FIELD(arg0, u8 *, 0x34);
                    temp_s0 = (u8 *)temp_a0 + 0x820;
                    FIELD(arg1, s16, 0) = (s16)(FIELD(arg1, s16, 0) + ((s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x870), f32, 0x110)) / D_00239E18)))) & 0xFFFF))));
                    FIELD(arg1, s16, 2) = (s16)(FIELD(arg1, s16, 2) + ((s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x870), f32, 0x114)) / D_00239E18)))) & 0xFFFF))));
                    FIELD(arg1, s16, 4) = (s16)(FIELD(arg1, s16, 4) + ((s16)((((s16)((s32)(0.5f + ((65536.0f * FIELD(FIELD(temp_a0, u8 *, 0x870), f32, 0x118)) / D_00239E18)))) & 0xFFFF))));
                    func_00340310(FIELD(arg1, s16, 0), FIELD(arg1, s16, 2), FIELD(arg1, s16, 4), (f32 *)(FIELD(temp_a0, u8 *, 0x870) + 0x40));
                    temp_a1 = FIELD(temp_s0, f32 *, 0x2C);
                    func_00192C00(FIELD(temp_s0, FlBone *, 0x50), temp_a1, FIELD(temp_a1, f32, 0x104), FIELD(temp_a1, f32, 0x108), FIELD(temp_a1, f32, 0x10C));
                }
            }
        }
    }
}




void F2_func_006A0AB0(Npc *arg0) {
    DrawObjFull *temp_s0;

    switch (arg0->unkFD0[2]) {
    case 0:
        if (arg0->unkFB7 != 9) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->unkFB8[0] = 0;
        }
        arg0->visible = 1;
        arg0->unkFB7 = 9;
        arg0->unkFCD = 8;
        func_005F3C90(arg0);
        temp_s0 = arg0->unk1024;
        if ((temp_s0 != NULL) && !(func_00634380((DrawObjFull *) arg0, temp_s0->unk38) >= 300.0f) && !(FIELD((D_0071A075 + (temp_s0->unkB98 * 0x60)), u8, 0) & 1)) {
            arg0->unkFDC[0] = temp_s0->unk38[0];
            arg0->unkFDC[1] = temp_s0->unk38[1];
            arg0->unkFDC[2] = temp_s0->unk38[2];
            arg0->unk113C = 1;
            if (arg0->unkFB7 != 0xC) {
                arg0->act[0] = 2;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->unkFB8[0] = 0;
            }
            arg0->visible = 1;
            arg0->unkFB7 = 0xC;
            arg0->unkFD0[2] = 1;
            arg0->unkFCC = 1;
        }
        break;
    case 1:
        if ((s8)arg0->unkFCC == 0) {
            func_00652B50(arg0, 1);
            arg0->unkFD0[2] = 0;
        }
        break;
    }
}


s32 F2_func_00709E40(DrawObjFull *arg0, f32 fparg0) {
    f32 temp_f20;
    f32 var_f0;
    s32 var_s0;
    s64 temp_s1;
    s64 var_s2;
    s64 var_v0;

    u8 *var_v1;

    var_s0 = 0;
    while (var_s0 < (s32)(u8)arg0->unk524) {
        if (arg0->unk1F4[0xA] & 1) {
            var_v0 = -1;
        } else {
            var_v0 = (s8)(func_0055BE60(arg0, var_s0 & 0xFFFF, fparg0));
        }
        temp_s1 = (s8)(var_v0);
        if (temp_s1 == 1) {
            if ((s32)arg0->unk4[0] < 2) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                temp_f20 = 8.0f * var_f0;
                switch (arg0->unk520) {
                case 1:
                case 2:
                    F2_func_00709D40((u8 *) arg0, 2, var_s0);
                    func_0055BB70(arg0, 0, var_s0 & 0xFFFF, 0.0f, temp_f20);
                    var_v1 = (u8 *)arg0 + (var_s0 << 5);
                    FIELD(var_v1, s8, 0x1F0) = 1;
                    FIELD(var_v1, s8, 0x370) = 1;
                    break;
                case 3:
                    F2_func_00709D40((u8 *) arg0, 0, var_s0);
                    func_0055BB70(arg0, 0, var_s0 & 0xFFFF, 0.0f, temp_f20);
                    var_v1 = (u8 *)arg0 + (var_s0 << 5);
                    FIELD(var_v1, s8, 0x1F0) = 1;
                    FIELD(var_v1, s8, 0x370) = 1;
                    break;
                }
            }
        }
        if (var_s0 == 1) {
            var_s2 = (s8)(temp_s1);
        }
        var_s0 += 1;
    }
    return var_s2;
}


void F2_func_0070CD70(u8 *arg0) {
    u8 frame[0x50];
    f32 var_f0;
    s16 temp_v0_2;
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_v1;

    u8 *temp_v0;

    temp_a1 = FIELD(arg0, u8, 0xA);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a1 + 1);
        F2_func_0070E6D0(arg0, 0, 0x14);
        FIELD(arg0, u8, 0xC56) = (u8)FIELD(arg0, u8, 0xB);
        temp_a0 = FIELD(arg0, u8, 0xC56);
        if (temp_a0 < (u32)D_0023BE14) {
            temp_v0 = (u8 *)((u8 *)D_00476DD0->unk38 + (temp_a0 * 0x1100));
            var_f0 = FIELD(temp_v0, f32, 8);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD(temp_v0, f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(temp_v0, f32, 4);
        } else {
            FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_00750860, s64, 0);
            FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_00750860, f32, 8);
            func_00191590((f32 *)(frame + 0x40), (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) (arg0 + 0x38)));
            var_f0 = FIELD((frame + 0x40), f32, 8);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD((frame + 0x40), f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD((frame + 0x40), f32, 4);
        }
        FIELD(arg0, f32, 0xD20) = var_f0;
        FIELD(arg0, s16, 0xE) += ((s16)(((s64)((s16)((s32)FIELD(arg0, f32, 0x1EC))) / (s32)D_0023BF7C)));
        if (D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) {
            temp_v1 = FIELD(arg0, u8, 0xBCA);
            if ((s32)temp_v1 > 0) {
                FIELD(arg0, u8, 0xBCA) = (u8)(temp_v1 - 1);
            }
            if ((s32)FIELD(arg0, u8, 0xBCA) <= 0) {
                FIELD(arg0, s16, 0xD24) = (s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78);
                return;
            }
        } else {
        }
        break;
    case 1:
        temp_v0_2 = FIELD(arg0, s16, 0xE) - 1;
        FIELD(arg0, s16, 0xE) = temp_v0_2;
        if (((s16)(temp_v0_2)) < 0) {
            FIELD(arg0, u8, 0xA) += 1;
        }
        F2_func_0070E890((DrawObjFull *) arg0, 1.0f);
        if (func_00543460((DrawObjFull *) arg0, 0, 40.0f, 1.0f) != 0) {
            F2_func_0070FDC0((Thing *) arg0, 0);
            return;
        }
        if (func_00543460((DrawObjFull *) arg0, 0, 50.0f, 1.0f) != 0) {
            F2_func_0070FDC0((Thing *) arg0, 1);
            return;
        }
        if (func_00543460((DrawObjFull *) arg0, 0, 60.0f, 1.0f) != 0) {
            F2_func_0070FDC0((Thing *) arg0, 2);
        }
        break;
    case 2:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a1 + 1);
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) & 0xFE);
        F2_func_0070E6D0(arg0, 0, 0x16);
        FIELD(arg0, u8, 0xBC5) = 0;
        break;
    case 3:
        if (func_00543460((DrawObjFull *) arg0, 0, 12.0f, 1.0f) != 0) {
            FIELD((frame + 0x30), s64, 0) = (s64)FIELD(F2_D_00750870, s64, 0);
            FIELD((frame + 0x30), f32, 8) = (f32)FIELD(F2_D_00750870, f32, 8);
            func_001913A0((f32 *)(frame + 0x30), (const f32 *)(frame + 0x30), FIELD(FIELD(arg0, u8 *, 0x34), f32 *, 0x874));
            func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x874) + 0x30)));
            F2_func_005B36D0(arg0, (f32 *)(frame + 0x30), 0);
            F2_func_0070FE80((Thing *) arg0, (s32)FIELD(arg0, u8, 0xBC5));
            FIELD(arg0, u8, 0xBC5) += 1;
            if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
                F2_func_0070DA60((Thing *) arg0);
                return;
            }
            break;
        }
        if (func_00543460((DrawObjFull *) arg0, 0, 16.0f, 1.0f) != 0) {
            F2_func_0070FE80((Thing *) arg0, (s32)FIELD(arg0, u8, 0xBC5));
            FIELD(arg0, u8, 0xBC5) += 1;
            if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
                F2_func_0070DA60((Thing *) arg0);
                return;
            }
            break;
        }
        if (func_00543460((DrawObjFull *) arg0, 0, 20.0f, 1.0f) != 0) {
            F2_func_0070FE80((Thing *) arg0, (s32)FIELD(arg0, u8, 0xBC5));
            FIELD(arg0, u8, 0xBC5) += 1;
            if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
                F2_func_0070DA60((Thing *) arg0);
                return;
            }
            break;
        }
        if (func_00543460((DrawObjFull *) arg0, 0, 38.0f, 1.0f) != 0) {
            if ((s32)FIELD(arg0, u8, 0xBC5) < 6) {
                F2_func_0070E6D0(arg0, 3, 0x16);
                return;
            }
            FIELD(arg0, u8, 0xA) += 1;
            if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
                F2_func_0070DA60((Thing *) arg0);
                return;
            }
            break;
        }
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            F2_func_0070DA60((Thing *) arg0);
        }
        break;
    case 4:
        if (((s8)(F2_func_0070E890((DrawObjFull *) arg0, 1.0f))) > 0) {
            F2_func_0070DA60((Thing *) arg0);
        }
        break;
    }
}


void func_00679490(Thing *t) {
    u8 frame[0x30];
    s32 var_a0;

    s32 var_v0;

    if (t->unkB1F == 0) {
        FIELD((frame + 0x28), f32, 0) = (f32)D_0023AE48;
        FIELD((frame + 0x28), s16, 4) = (s16)D_0023AE4C;
        var_v0 = func_0060E0D0(t, (u16 *)(frame + 0x28));
    } else {
        FIELD((frame + 0x20), f32, 0) = (f32)D_0023AE50;
        FIELD((frame + 0x20), s16, 4) = (s16)D_0023AE54;
        var_v0 = func_0060E0D0(t, (u16 *)(frame + 0x20));
    }
    var_a0 = var_v0;
    switch (var_a0) {
    case 0x12D:
        var_a0 = 0;
        break;
    case 0x137:
        var_a0 = 3;
        break;
    case 0x12E:
        var_a0 = 1;
        break;
    case 0x136:
        var_a0 = 2;
        break;
    }
    t->act[1] = 0;
    t->act[3] = (u8)var_a0;
}


s32 func_00678750(Thing *t) {
    DrawObjFull *temp_v0;
    s32 temp_v1_7;
    s32 var_s2;
    s64 var_s0;
    s64 var_s1;
    u8 temp_v0_2;
    u8 temp_v1_12;
    u8 temp_v1_2;
    u8 var_a1;
    u8 var_a2;

    void (*temp_v1)(Thing *, s32);

    var_s1 = 0;
    var_s0 = 0;
    temp_v0 = func_00605D80(t);
    t->unk11C = temp_v0;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    if (temp_v0 != NULL) {
        t->unkB1F = (u8)((u32)((((((s16)(func_00346C50(t->pos, temp_v0->unk38))) - t->rot[1]) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
    } else {
        t->unkB1F = 0;
    }
    temp_v1 = D_006F74F0[t->pad140[1]];
    if (t->unkB9B & 1) {
        temp_v1(t, 0x11);
    } else {
        temp_v1(t, 1);
    }
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    temp_v1_2 = t->unk4;
    var_s2 = func_0060F0C0(t, temp_v0, 0x3E8) & 0xFF;
    if ((temp_v1_2 == 6) || (temp_v1_2 == 9)) {
        if ((var_s2 & 0xFF) == 2) {
            var_s2 = 0;
        }
    }
    if ((func_0067A8A0(t) != 0) && (t->pad143[0] & 0x10)) {
        if (!(FIELD((D_0071A075 + (t->set * 0x60)), u8, 0) & 8)) {
            func_00554600(t, 3);
        }
        *(D_0071A075 + (t->set * 0x60)) |= 8;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    switch (t->act[0]) {
    case 2:
        t->parts[0x21] |= 1;
        switch (t->act[1]) {
        case 0:
        case 1:
            if (t->act[2] < 6) {
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, s8, 0xB36) = 6;
                    t->unkB1E = 6;
                }
                func_00635610(t);
                if (var_s2 != 0) {
                    func_00679700(t);
                } else {
                    var_s1 = (s8)(func_006795C0(t));
                }
            } else if (var_s2 != 0) {
                func_00679700(t);
            } else if ((t->padCD0[0x1D] == 0) || (t->pad140[0] != 1)) {
                if (t->pad140[0] == 2) {
                    goto block_41;
                }
                t->padCD0[0x1D] = 1;
                func_005777B0(D_0023AD28, t->unkD1C);
            } else {
block_41:
                var_s1 = (s8)(func_006795C0(t));
            }
block_90:
            temp_v1_7 = var_s2 & 0xFF;
            if (temp_v1_7 == 1) {
                if (t->unk4 == 6) {
                    var_a1 = 8;
                } else if (t->unk4 == 9) {
                    var_a1 = 9 & 0xFF;
                } else if (func_0067A830(t) != 0) {
                    var_a1 = 0xA;
                    if (t->unkBA3 == 1) {
                        var_a1 = 0xB;
                    }
                } else {
                    var_a1 = 0;
                    if (t->unkBA3 == 1) {
                        var_a1 = 2;
                    }
                }
                func_00577CA0(t, var_a1);
                FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 1;
            } else if ((temp_v1_7 == 2) || (var_s1 != 0)) {
                if (t->unk4 == 6) {
                    t->act[0] = 3;
                    t->act[1] = 7;
                } else {
                    var_a2 = 2;
                    FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 2;
                    if (t->unkBA3 != 1) {
                        var_a2 = 0;
                    }
                    t->unkB9E = var_a2;
                    func_00576690(t, 9);
                }
            }
            if (t->act[0] == 4) {
                t->act[3] = (u8)var_s0;
            }
            return 1;
        case 2:
            if (t->act[2] < 4) {
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, s8, 0xB36) = 6;
                    t->unkB1E = 6;
                }
                func_00635610(t);
                if (var_s2 != 0) {
                    func_00679700(t);
                } else {
                    var_s1 = (s8)(func_006795C0(t));
                }
            } else if (var_s2 != 0) {
                func_00679700(t);
            } else {
                func_005777B0(D_0023AD28, t->unkD1C);
            }
            goto block_90;
        case 8:
            if (t->act[2] < 5) {
                if (t->unkB24 != NULL) {
                    FIELD(t->unkB24, s8, 0xB36) = 6;
                    t->unkB1E = 6;
                }
                func_00635610(t);
                t->hp = 0;
                var_s2 = 1;
                func_00679700(t);
                goto block_90;
            }
            func_005777B0(D_0023AD28, t->unkD1C);
            return 1;
        default:
            if (var_s2 != 0) {
                func_00679700(t);
            } else {
                var_s1 = (s8)(func_006795C0(t));
            }
            goto block_90;
        }
        break;
    case 3:
        if (func_0067A5E0(t) != 0) {
            func_005777B0(D_0023AD28, t->unkD1C);
        } else if (var_s2 != 0) {
            func_00679700(t);
        } else if (func_0067A560(t) != 0) {
            var_s1 = (s8)(func_006795C0(t));
        } else {
            func_005777B0(D_0023AD28, t->unkD1C);
        }
        goto block_90;
    case 4:
        if (func_0067A650(t) != 0) {
            if ((var_s2 & 0xFF) == 1) {
                func_006797D0(t);
            } else {
                func_005777B0(D_0023AD28, t->unkD1C);
            }
        } else if (func_0067A6B0(t) != 0) {
            if (var_s2 != 0) {
                func_00679700(t);
            } else {
                if ((t->pad140[0] == 1) || (t->pad140[0] == 2)) {
                    var_s1 = (s8)(func_006795C0(t));
                } else {
                    func_005777B0(D_0023AD28, t->unkD1C);
                }
            }
        } else if (var_s2 != 0) {
            func_006797D0(t);
            var_s0 = 1;
        } else if (t->pad140[0] == 2) {
            func_006797D0(t);
            var_s1 = 1;
            var_s0 = 1;
        } else {
            func_005777B0(D_0023AD28, t->unkD1C);
        }
        goto block_90;
    default:
        if (var_s2 != 0) {
            func_00679700(t);
        } else {
            temp_v1_12 = t->unk4;
            var_s1 = (s8)(func_006795C0(t));
            if ((temp_v1_12 == 6) || (temp_v1_12 == 9)) {
                func_005777B0(D_0023AD28, t->unkD1C);
            }
        }
        goto block_90;
    }
}


void func_00678E60(Thing *t, s32 motion, s8 mode) {
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f20;
    f32 var_f21;

    s64 var_v0;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f20 = 0.0f;
    var_f21 = 10.0f * var_f0;
    if (t->unk520 != motion) {
        switch (t->act[0]) {
        case 0:
            var_f21 = 0.0f;
            break;
        case 1:
            if ((motion == 1) || (t->unk520 == 1)) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_2 = (f32)D_0023BF7C;
                } else {
                    var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f21 = 20.0f * var_f0_2;
            } else if (motion == 3) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_3 = (f32)D_0023BF7C;
                } else {
                    var_f0_3 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f21 = 5.0f * var_f0_3;
            } else if ((t->act[1] == 6) && (t->unk520 == 3)) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_4 = (f32)D_0023BF7C;
                } else {
                    var_f0_4 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f21 = 20.0f * var_f0_4;
            } else {
                switch (t->unk520) {
                case 3:
                    if ((motion == 4) || (motion == 5)) {
                        if ((s32)D_0023BF7C >= 0) {
                            var_f0_5 = (f32)D_0023BF7C;
                        } else {
                            var_f0_5 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                        }
                        var_f21 = 15.0f * var_f0_5;
                    } else if (((t->unk520 == 4) || (t->unk520 == 5)) && (motion == 2)) {
                        if ((s32)D_0023BF7C >= 0) {
                            var_f0_6 = (f32)D_0023BF7C;
                        } else {
                            var_f0_6 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                        }
                        var_f21 = 15.0f * var_f0_6;
                    }
                    break;
                }
            }
            break;
        case 4:
            if (t->unk520 == 0x14) {
                if (motion != 0x13) {
                    goto block_42;
                }
                goto block_45;
            }
block_42:
            if (t->unk520 == 0x15) {
                if (motion == 0x12) {
block_45:
                    var_f21 = 20.0f;
                } else {
                    goto block_47;
                }
            } else {
block_47:
                var_f21 = 10.0f;
            }
            break;
        case 5:
            if (t->unkBE8[0] == 4) {
                switch (t->unkBE8[1]) {
                case 0xB:
                case 0xA:
                    if ((t->unk520 == 0x12) || (t->unk520 == 0x13)) {
                        var_f21 = 0.0f;
                    } else {
                        goto block_57;
                    }
                    break;
                }
            } else {
block_57:
                if (t->unk520 == 0x32) {
                    if (motion != 0x33) {
                        goto block_60;
                    }
                    goto block_63;
                }
block_60:
                if ((t->unk520 == 0x33) && (motion == 0x37)) {
block_63:
                    var_f21 = 10.0f;
                }
            }
            break;
        case 2:
            if (t->unk520 == 0x3A) {
                if (motion == 0x3B) {
                    var_f21 = 0.0f;
                }
            }
            if (t->unk520 == 0x3B) {
                if (motion == 0x3C) {
                    var_f21 = 0.0f;
                }
            }
            if ((t->unk520 == 0x3C) && (motion == 0x3D)) {
                var_f21 = 0.0f;
            }
            break;
        }
        if ((motion == 3) && (t->unkC37 != 0)) {
            var_f20 = 56.0f;
        }
        var_v0 = (s64)(s64)mode << 0x38;
        if (var_f21 != 0.0f) {
            F2_func_00688410((u8 *)t);
            var_v0 = (s64)(s64)mode << 0x38;
        }
        if ((var_v0 >> 0x38) != 1) {
            F2_func_0057CB50((DrawObjFull *) t, (s16)(motion), var_f20, var_f21);
            return;
        }
        func_00578250(t, (s16)((s16)(motion)), 1, var_f20, var_f21);
        return;
    }
    func_0055C030(t, 1.0f);
}


void func_00679280(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 var_f0;
    f32 var_f20;

    s64 var_v0;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f20 = 10.0f * var_f0;
    if (t->unk520 != motion) {
        if (t->act[0] == 2) {
            if (t->act[1] == 0xA) {
                var_f20 = 0.0f;
            }
        } else if (t->act[0] == 5) {
            if (t->act[1] == 0xA) {
                var_f20 = 0.0f;
            }
        } else if (motion == 0x1B) {
            var_f20 = 6.0f;
        }
        var_v0 = (s64)(s64)mode << 0x38;
        if (var_f20 != 0.0f) {
            F2_func_00688410((u8 *)t);
            var_v0 = (s64)(s64)mode << 0x38;
        }
        if ((var_v0 >> 0x38) != 1) {
            F2_func_0057CB50((DrawObjFull *) t, (s16)(motion), start, var_f20);
            return;
        }
        func_00578250(t, (s16)((s16)(motion)), 1, start, var_f20);
        return;
    }
    func_0055C030(t, 1.0f);
}


void func_00679370(Thing *t, s32 motion, s8 mode) {
    f32 var_f12;

    s64 var_v0;

    var_f12 = 0.0f;
    if (t->unk520 != motion) {
        var_v0 = (s64)(s64)mode << 0x38;
        if (motion == 3) {
            if (t->unkC37 != 0) {
                var_f12 = 56.0f;
            }
            var_v0 = (s64)(s64)mode << 0x38;
        }
        if ((var_v0 >> 0x38) != 1) {
            F2_func_0057CB50((DrawObjFull *) t, (s16)(motion), var_f12, 0.0f);
            return;
        }
        func_00578250(t, (s16)((s16)(motion)), 1, var_f12, 0.0f);
        return;
    }
    func_0055C030(t, 1.0f);
}


void *func_0067AD30(s8 a, s8 b, s16 type) {
    s8 var_s1;

    u8 *temp_s0;

    if (D_0023BF54 >= 0xF) {
        return NULL;
    }
    var_s1 = 1;
loop_6:
    if (var_s1 >= 0x10) {
        return NULL;
    }
    temp_s0 = (u8 *)D_00395720 + (var_s1 << 6);
    if (FIELD(temp_s0, s8, 0) == 0) {
        memset(temp_s0, 0, 0x40);
        FIELD(temp_s0, s8, 0) = 1;
        FIELD(temp_s0, s8, 1) = a;
        FIELD(temp_s0, s8, 2) = b;
        FIELD(temp_s0, s8, 3) = var_s1;
        D_0023BF54 += 1;
        return temp_s0;
    }
    var_s1 += 1;
    goto loop_6;
}


s32 func_0068A0B0(Npc *n) {
    return func_0060EF30((Thing *) n);
}


void func_0068C5D0(Thing *t) {
    u8 frame[0x30];
    DrawObjFull *temp_v1;
    Vec4f *temp_a1;

    f32 temp_f0;

    if (t->hp <= 0) {
        t->visible = 0;
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0x63;
        t->act[2] = 0x63;
        return;
    }
    FIELD(frame, Thing *, 0x28) = t;
    func_006BE520(0, (DrawObjFull **) (frame + 0x28));
    temp_v1 = &D_00476DD0[func_0060DFA0(t) & 0xFF];
    D_0023BF8C = temp_v1;
    t->target = temp_v1;
    t->unkC26 = D_0023BF8C->kind;
    t->unkBD4 = (f32)0x05F5E0FF;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0068E200(t);
    t->visible = 1;
    t->shadow = 0;
    t->unkC94 |= 0x201;
    func_0068DF20(t, 0.0f, 0, 0);
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unkC82 = 0;
    t->padCD0[0x25] = 0;
    t->unkC2E = 0;
    t->unkC94 = 0;
    FIELD(t, s16, 0xD06) = 0;
    FIELD(t, s16, 0xD08) = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->maxHp = t->hp;
    temp_f0 = func_005E5B40(t->pos, (frame + 0x2F), 0xFF);
    FIELD(t, f32, 0xCF0) = temp_f0;
    t->pos[1] = 20.0f + temp_f0;
    D_0023BF94 = 0;
    while (D_0023BF94 < (s32)t->anims->per) {
        t->layers[D_0023BF94].unk10[0xB] = 0;
        D_0023BF94 += 1;
    }
    t->unk1A8 = *D_0023AFF8;
    t->unk1D8 = *D_0023B000;
    temp_a1 = **D_006F4CCC;
    t->unkC70.v[0] = temp_a1->v[0];
    t->unkC70.v[1] = temp_a1->v[1];
    t->unkC70.v[2] = temp_a1->v[2];
    t->unkC70.v[3] = temp_a1->v[3];
    t->unk1AC.v[0] = t->unkC70.v[0];
    t->unk1AC.v[1] = t->unkC70.v[1];
    t->unk1AC.v[2] = t->unkC70.v[2];
    t->unk1AC.v[3] = t->unkC70.v[3];
    t->unk1BC.v[0] = t->unk1AC.v[0];
    t->unk1BC.v[1] = t->unk1AC.v[1];
    t->unk1BC.v[2] = t->unk1AC.v[2];
    t->unk1BC.v[3] = t->unk1AC.v[3];
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0xC;
    t->unk552 = 0;
    D_0023BF98 = t;
    t->padCD0[0x22] = func_001ADEF0(0) & 0xFFFF & 0x7F;
    func_0068EAF0(t);
    func_005AF010(t, 0);
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
}

#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "item.h"
#include "jobs.h"
#include "leech.h"
#include "message.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"

Npc *func_00651300(s32 id);
Obj250L *F2_func_005B3430(u8 *arg0, s32 arg1);
Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
char *strcat(char *d, const char *s);
extern DrawObjFull *D_0023BDF4;
extern MsgWork *D_0023BE7C;
extern Vec4f **D_006F4C94[];
extern Vec4f F2_D_0071C660;
extern char D_0070A7D0[];
extern f32 D_00239CCC;
extern f32 D_00239CE8;
extern f32 D_00239CF0;
extern f32 D_00239D00;
extern f32 D_00239D04;
extern f32 D_00239D08;
extern f32 D_00239D0C;
extern f32 D_00239D10;
extern f32 D_00239D14;
extern f32 D_00239D4C;
extern f32 D_00239D7C;
extern f32 D_00239DDC;
extern f32 D_00239E48;
extern f32 D_00306338[3];
extern f32 D_006D8580[][3];
extern f32 D_006F4DC4[];
extern f32 F2_D_0024924C;
extern f32 F2_D_0024928C;
extern s16 D_0023BB98;
extern s16 F2_D_00719C60[];
extern s32 D_0023BEA4;
extern s32 D_0023BED8;
extern s32 D_003AEF6C[];
extern s32 D_003AEF70[];
extern s32 D_0048AD94;
extern s32 D_006D7F90[];
extern s32 D_006DA900[];
extern s32 D_006DA910[];
extern s32 D_006DA930[];
extern s32 D_006DA950[];
extern s32 F2_D_00249818[];
extern s32 F2_D_00249820[];
extern s32 F2_D_00249C68;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_0071A1C8[];
extern s32 F2_D_0071C470[];
extern s8 D_0048BF50[];
extern s8 D_0048C02A[];
extern s8 F2_D_00719D70[];
extern u16 D_00389688[];
extern u16 D_0038968A[];
extern u16 D_0038968C[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_00389692;
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AEAA[];
extern u32 D_0023BE14;
extern u32 D_003064D0[];
extern u32 D_0048AD9C[];
extern u32 D_006D9520[];
extern u32 D_006D9530[];
extern u8 D_0023A928[8];
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_002F88D1[];
extern u8 D_00306647;
extern u8 D_00306659[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_003967F8[][0x3C];
extern u8 D_004747C1[];
extern u8 D_00476888[];
extern u8 D_00476890[];
extern u8 D_0048AEA9[];
extern u8 D_0048BBE0[];
extern u8 D_006D7E60[];
extern u8 D_006D7F78[];
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006D9C50[];
extern u8 D_006D9C80[];
extern u8 D_006D9CE0[];
extern u8 D_006D9D58[];
extern u8 D_006DE480[];
extern u8 D_006DE4B3[];
extern u8 D_006DE4B6[];
extern u8 D_0070AB88[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_0024B0F8[];
extern u8 F2_D_0024B0F9;
extern u8 F2_D_0024B0FA;
extern u8 F2_D_0024B0FB;
extern u8 F2_D_0024B0FC[8];
extern u8 F2_D_0047B7F8[];
extern u8 F2_D_00491371;
extern u8 F2_D_00719A28[];
extern u8 F2_D_00719A40[];
extern u8 F2_D_00719BA0[];
extern u8 F2_D_00719C80[];
extern u8 F2_D_00719C81[];
extern u8 F2_D_00719C82[];
extern u8 F2_D_00719C83[];
extern u8 F2_D_00719CF0[];
extern u8 F2_D_00719CF1[];
extern u8 F2_D_00719CF2[];
extern u8 F2_D_00719D20[];
extern u8 F2_D_00719D30[];
extern u8 F2_D_00719DC0[];
extern u8 F2_D_00719DC4[];
extern u8 F2_D_00719E50[];
extern u8 F2_D_00719ED0[];
extern u8 F2_D_00719F10[];
extern u8 F2_D_00719F11[];
extern u8 F2_D_00719F20[];
extern u8 F2_D_0071A370[];
extern u8 F2_D_0071A7F0[];
extern u8 F2_D_0071A7F1[];
extern u8 F2_D_0071BFB0[];
extern u8 F2_D_0071BFF0[];
extern u8 F2_D_0071C020[];
extern u8 F2_D_0071C490[];
extern u8 F2_D_0071C4B0[];
extern u8 F2_D_0071C4BC[];
extern u8 F2_D_0071F581;
extern u8 F2_D_0071F585;
extern u8 F2_D_0071F599;
extern u8 F2_D_0071F59F;
extern u8 F2_D_0071F5A0;
extern u8 F2_D_0071F5A2;
extern u8 F2_D_0071F5AD;
extern u8 F2_D_0071F5C1;
extern u8 F2_D_0071F5C7;
extern u8 F2_D_0071F5CB;
extern u8 F2_D_0071F5D2;
extern u8 F2_D_0071F5D3;
extern u8 F2_D_0071F5D4;
extern u8 F2_D_0071F5D5;
extern u8 F2_D_0071F602;
extern u8 F2_D_007530B2[];
extern u8 F2_D_00760669[];
extern void *D_0023AC6C[];
extern void *D_00360AE0[16][7];
extern void *F2_D_00249CB0[];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
f32 F2_func_005DA470(Thing *arg0, f32 *arg1, s32 arg2);
f32 func_00191950(u32 a);
f32 func_00191B50(f32 y, f32 x);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_00636540(DrawObjFull *o);
s16 func_00579590(Thing *t, s8 who);
s16 func_005C6480(u8 *c, DrawObjFull *p);
s16 func_005C6CF0(u8 *c, DrawObjFull *p);
s16 func_005C6DA0(u8 *c, DrawObjFull *p);
s16 func_005C6E50(u8 *c, DrawObjFull *p);
s16 func_005C7090(u8 *c, DrawObjFull *p);
s16 func_005C71A0(u8 *c, DrawObjFull *p);
s16 func_005C7210(u8 *c, DrawObjFull *p);
s16 func_005C7300(u8 *c, DrawObjFull *p);
s16 func_005C7420(u8 *c, DrawObjFull *p);
s16 func_005C75B0(u8 *c, DrawObjFull *p);
s16 func_005C8040(u8 *c, DrawObjFull *p);
s16 func_005C80F0(u8 *c, DrawObjFull *p);
s16 func_005C8130(u8 *c, DrawObjFull *p);
s16 func_005C81E0(u8 *c, DrawObjFull *p);
s16 func_005C8390(u8 *c, DrawObjFull *p);
s16 func_005C8540(u8 *c);
s16 func_005C8650(u8 *c, DrawObjFull *p);
s16 func_005C8730(u8 *c, DrawObjFull *p);
s16 func_005C8820(u8 *c, DrawObjFull *p);
s16 func_005C8910(u8 *c, DrawObjFull *p);
s16 func_005C89B0(u8 *c, DrawObjFull *p);
s16 func_005C8CF0(u8 *c, DrawObjFull *p);
s16 func_005C8DA0(u8 *c, DrawObjFull *p);
s16 func_005C8E50(u8 *c, DrawObjFull *p);
s16 func_005C8F00(u8 *c, DrawObjFull *p);
s16 func_005C8FB0(u8 *c, DrawObjFull *p);
s16 func_005C9210(void *c, DrawObjFull *p);
s16 func_005C9270(u8 *c, DrawObjFull *p);
s16 func_006033A0(u8 n);
s16 func_00603990(Thing *t, u8 *o);
s32 F2_func_001AC0A0(void);
s32 F2_func_001ADB80(s32 arg0);
s32 F2_func_001CE640(void);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_005AE690(DrawObjFull *arg0, Zone *arg1, u8 *arg2, f32 fparg0);
s32 F2_func_005CB690(u8 *arg0);
s32 F2_func_005CC800(u8 *arg0, u8 *arg1);
s32 F2_func_005CDB80(void);
s32 F2_func_005CDB90(u8 *arg0);
s32 F2_func_005CDC10(u8 *arg0);
s32 F2_func_005CDC80(u8 *arg0);
s32 F2_func_005CDCE0(u8 *arg0, u8 *arg1);
s32 F2_func_005CDD50(u8 *arg0);
s32 F2_func_005D8FC0(Thing *arg0);
s32 F2_func_005D9EA0(u8 *arg0, f32 fparg0);
s32 F2_func_005DA710(u8 *arg0, s32 arg1);
s32 F2_func_0068B8E0(void);
s32 F2_func_006BAD50(void);
s32 func_00193920(void *l);
s32 func_001AB8E0(void);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
s32 func_001ADBA0(s32 n);
void func_001AECB0(void *);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B9BA0(s16 frames, u32 color);
s32 func_001B9C30(s16 frames, u32 color);
s32 func_001B9EB0(void);
s32 func_00340940(Zone *z, s32 *xz, s32 n);
s32 func_00340DB0(Zone *z, s32 *p, s32 n, f32 r);
s32 func_0034A2F0(void);
s32 func_0034B080(s32 x);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_005780F0(Thing *t);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_005924E0(void *z, DrawObjFull *o);
s32 func_005953D0(Zone *z, DrawObjFull *o);
s32 func_005B42A0(Thing *t);
s32 func_005B4A70(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
s32 func_005B4B90(Thing *t);
s32 func_005BC430(void);
s32 func_005BDA70(void);
s32 func_005C6A40(void *c, DrawObjFull *p);
s32 func_005C6AD0(void *c, DrawObjFull *p);
s32 func_005C6CA0(void *c, DrawObjFull *p);
s32 func_005C7290(void *c, DrawObjFull *p);
s32 func_005C7370(void *c, DrawObjFull *p);
s32 func_005C74D0(void *c, DrawObjFull *p);
s32 func_005C7600(void *c, DrawObjFull *p);
s32 func_005C7650(void *c, DrawObjFull *p);
s32 func_005C77F0(void *c, DrawObjFull *p);
s32 func_005C7980(void *c, DrawObjFull *p);
s32 func_005C7A30(void *c, DrawObjFull *p);
s32 func_005C7B50(void *c, DrawObjFull *p);
s32 func_005C7CC0(void *c, DrawObjFull *p);
s32 func_005C7E50(void *c, DrawObjFull *p);
s32 func_005C7EF0(void *c, DrawObjFull *p);
s32 func_005C7FB0(void *c, DrawObjFull *p);
s32 func_005C9060(void *c, DrawObjFull *p);
s32 func_005CDFA0(void);
s32 func_005CDFB0(void);
s32 func_005E6370(u32 kind);
s32 func_00603640(Thing *t, void *o, s32 a, f32 r, u8 n);
s32 func_00620530(Obj250L *p);
s32 func_00636E80(DrawObjFull *o);
s32 sprintf(char *s, const char *f, ...);
s8 *func_001C02F0(s32 arg0);
s8 func_00583720(u8 slot);
s8 func_005859B0(s8 who, u8 *list, s32 n);
s8 func_005B86A0(Thing *t);
s8 func_005B8940(Thing *t);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
s8 func_0060EF10(void *t);
u8 func_0034A290(void);
u8 func_005C14C0(DrawObjFull *o, u16 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_001B82A0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001DAD60(u8 *arg0, u8 *arg2);
void F2_func_00344C40(void);
void F2_func_0034C200(void);
void F2_func_0034DBC0(s32 arg0);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_0055FC40(u8 *arg0);
void F2_func_00561750(Obj250L *arg0);
void F2_func_00563A60(Obj250L *arg0);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_005AFE00(f32 *arg0, s16 *arg1, u8 *arg2);
void F2_func_005B0270(u8 *arg0);
void F2_func_005B0DC0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005B10D0(f32 *arg0, s16 arg1, f32 fparg0);
void F2_func_005B1210(f32 *arg0, s32 arg1, s32 arg2, f32 fparg0);
void F2_func_005B14E0(s32 a0, s32 a1, s32 a2);
void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B29C0(u8 *arg0);
void F2_func_005B2BF0(f32 *arg0);
void F2_func_005B2C80(f32 *arg0, s32 arg1, u32 arg2, s32 arg3);
void F2_func_005B36D0(u8 *arg0, f32 *arg1, s32 arg2);
void F2_func_005B3980(f32 *arg0);
void F2_func_005B3A50(u8 *arg0);
void F2_func_005B3B70(u8 *arg0, u8 *arg1);
void F2_func_005B3BF0(f32 *arg0);
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
void F2_func_005B3E00(u8 *arg0, u8 *arg1);
void F2_func_005B3E80(f32 *arg0);
void F2_func_005B3F50(s32 arg0, Vec3 *arg1);
void F2_func_005B4070(Thing *arg0, f32 fparg0);
void F2_func_005B78E0(u8 *arg0);
void F2_func_005B7920(u8 *arg0);
void F2_func_005B79C0(Thing *arg0);
void F2_func_005B7A30(Thing *arg0);
void F2_func_005B7B10(Thing *arg0);
void F2_func_005B7C80(Thing *arg0);
void F2_func_005B7DE0(u8 *arg0);
void F2_func_005B7EA0(Thing *arg0);
void F2_func_005B7F70(Thing *arg0);
void F2_func_005B8020(u8 *arg0);
void F2_func_005B80E0(u8 *arg0);
void F2_func_005B8F80(u8 *arg0);
void F2_func_005B9010(Thing *arg0);
void F2_func_005B90B0(Thing *arg0);
void F2_func_005B96A0(u8 *arg0);
void F2_func_005B96C0(Thing *arg0);
void F2_func_005C2DA0(void);
void F2_func_005CED80(void);
void F2_func_005D4F40(Thing *arg0);
void F2_func_005D50A0(Thing *arg0);
void F2_func_005D5220(Thing *arg0);
void F2_func_005D52A0(Thing *arg0);
void F2_func_005D5340(Thing *arg0);
void F2_func_005D5510(Thing *arg0);
void F2_func_005D5590(Thing *arg0);
void F2_func_005D5770(Thing *arg0);
void F2_func_005D5920(Thing *arg0);
void F2_func_005D6060(Thing *arg0);
void F2_func_005D6450(Thing *arg0);
void F2_func_005D6720(Thing *arg0);
void F2_func_005D67B0(Thing *arg0);
void F2_func_005D6840(Thing *arg0);
void F2_func_005D6BB0(Thing *arg0);
void F2_func_005D6F60(Thing *arg0);
void F2_func_005D7060(Thing *arg0);
void F2_func_005D7170(Thing *arg0);
void F2_func_005D7410(Thing *arg0);
void F2_func_005D77E0(Thing *arg0);
void F2_func_005D7DE0(u8 *arg0);
void F2_func_005D8C20(u8 *arg0);
void F2_func_005D8CF0(u8 *arg0);
void F2_func_005D93C0(u8 *arg0);
void F2_func_005D9440(u8 *arg0);
void F2_func_005D9490(u8 *arg0);
void F2_func_005D95D0(u8 *arg0);
void F2_func_005D97B0(u8 *arg0);
void F2_func_005D9860(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005D98B0(u8 *arg0);
void F2_func_005D9DB0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_005DA220(Thing *arg0, s32 arg1);
void F2_func_005DAAA0(Thing *arg0, f32 fparg0);
void F2_func_00615C90(s32 a0);
void F2_func_00629910(Obj250L *arg0);
void F2_func_00631CE0(DrawObjFull *arg0);
void F2_func_006F9E30(Obj250L *arg0);
void F2_func_006FA100(Obj250L *arg0);
void func_0018D730(void);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001AB970(u16 scenario);
void func_001AC210(void);
void func_001AC9F0(void);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC30(s32 n);
void func_001AE8E0(s32 i);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001AEE30(void);
void func_001AEEA0(void);
void func_001AEF80(void);
void func_001AF240(s32 player);
void func_001AF620(void);
void func_001AFBB0(void);
void func_001AFC60(DrawObjFull *p);
void func_001B0E90(void);
void func_001B2C90(void);
void func_001B2D00(void);
void func_001B3960(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B80D0(void);
void func_001B8AC0(s32 player, s32 kind);
void func_001B8F00(void);
void func_001B9E90(void);
void func_001BA0B0(s32 frames, s32 out);
void func_001BA0F0(u32 color);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001CFC50(void);
void func_001D0300(s32 first, s32 n);
void func_001D5200(void);
void func_001D6BA0(DrawObjFull *obj);
void func_001D6FC0(void);
void func_001D7090(void);
void func_001D7150(void);
void func_001D76A0(void);
void func_001D7720(void);
void func_001D7B10(void);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
void func_003419C0(void);
void func_00341AB0(void);
void func_00341B20(void);
void func_00345480(void);
void func_00346900(void);
void func_00346990(void);
void func_00349E20(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034A970(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0034CE90(u8 *p);
void func_00541080(void);
void func_005437C0(void);
void func_00543CA0(void);
void func_00547A50(Obj250L *p);
void func_00547F30(Obj250L *p);
void func_0055F560(Obj250L *p);
void func_0055F870(Obj250L *p);
void func_00561870(void);
void func_00574B40(void);
void func_00577CA0(Thing *t, u8 motion);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_005810E0(u8 i, u8 who);
void func_005811A0(void);
void func_00581560(u8 i);
void func_005A74C0(void);
void func_005A78C0(void);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC7D0(f32 *m, f32 *pos, u8 a);
void func_005ACD50(u8 *t, f32 *m, f32 *pos, s32 id);
void func_005AD5B0(Thing *t, s32 how);
void func_005AD890(Thing *t, s8 *wait);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005ADB20(DrawObjFull *o);
void func_005ADBA0(Thing *t);
void func_005AE980(ItemObj *o, s32 k, s32 id);
void func_005AEA90(ItemObj *o, s32 a);
void func_005AF890(Thing *t, s32 a1);

void func_005AFE80(Thing *t);
void func_005B0060(Thing *t);
void func_005B0470(Thing *arg0);
void func_005B05F0(Thing *arg0);
void func_005B0740(Thing *arg0);
void func_005B0890(Thing *arg0);
void func_005B09F0(Thing *arg0);
void func_005B0B50(Thing *arg0);
void func_005B0CE0(Thing *arg0);
void func_005B0F00(Thing *t);
void func_005B1900(Thing *t);
void func_005B1E70(Thing *t);
void func_005B2BD0(Thing *t);
void func_005B31D0(Thing *t);
void func_005B3360(Thing *t);
void func_005B35E0(Thing *t);
void func_005B3700(Thing *t);
void func_005B39C0(Thing *t);
void func_005B3B70(Thing *t);
void func_005B3E00(Thing *t);
void func_005B3F70(Thing *t);
void func_005B4030(Thing *t);
void func_005B4140(Thing *t, u8 act, u8 step);
void func_005B41C0(Thing *t);
void func_005B4530(Thing *t, u8 how);
void func_005B45C0(Thing *t);
void func_005B4600(Thing *t, s32 motion, f32 start);
void func_005B46E0(Thing *t);
void func_005B47E0(Vec3 *v, f32 x, f32 y, f32 z);
void func_005B47F0(Thing *t);
void func_005B4970(Thing *t);
void func_005B99B0(Obj250L *e);
void func_005BA250(Obj250L *p);
void func_005BA7D0(void);
void func_005BA810(void);
void func_005BA9D0(void);
void func_005BAB70(void);
void func_005BAC20(void);
void func_005BAD50(void);
void func_005BB710(s32 slot, DrawObjFull *obj);
void func_005BB840(void);
void func_005BBF80(void);
void func_005BC020(void);
void func_005BC080(void);
void func_005BC140(void);
void func_005BC690(void);
void func_005BC7D0(void);
void func_005BCBF0(void);
void func_005BD690(void);
void func_005BF6E0(s16 unused);
void func_005C05B0(void);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005C5E20(DrawObjFull *o, u8 from, u8 slot);
void func_005CD660(void);
void func_005CD7F0(void);
void func_005CD890(void);
void func_005CD9E0(void);
void func_005CDA50(void);
void func_005CDAD0(void);
void func_005CDB90(void);
void func_005CDE40(void);
void func_005CDFC0(void);
void func_005CE080(void);
void func_005CE280(void);
void func_005CE2F0(void);
void func_005CE740(void);
void func_005CE7E0(void);
void func_005CE900(void);
void func_005CEB60(void);
void func_005CEBC0(void);
void func_005CEBF0(void);
void func_005CECA0(void);
void func_005CF250(void);
void func_005D0370(void);
void func_005D15C0(void);
void func_005D1B20(void *p, s32 n, u32 color, s32 add);
void func_005D2050(void);
void func_005D25D0(void);
void func_005D2A90(void);
void func_005D2F00(void);
void func_005D4F00(Thing *t);
void func_005D5BD0(Thing *t);
void func_005D6470(Thing *t);
void func_005D6770(Thing *t);
void func_005D6B30(Thing *t);
void func_005D7290(Thing *t);
void func_005D7640(Thing *t);
void func_005D8060(Thing *t);
void func_005D85E0(Thing *t);
void func_005D8650(Thing *t, u8 act, u8 kind);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D98E0(Thing *t, s8 how);
void func_005DA160(Thing *t, f32 drop, f32 up);
void func_005DA220(Thing *t);
void func_005DA290(Thing *t);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_006206C0(void);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_006217F0(Obj250L *p);
void func_006219B0(Obj250L *p);
void func_00621DA0(Obj250L *p);
void func_00622660(Obj250L *p);
void func_00622780(Obj250L *p);
void func_00622D80(Obj250L *p);
void func_00622F00(Obj250L *p);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_006383E0(void);
void func_00639180(void);
void func_0064A6E0(void);
void func_0064F8C0(void);
void func_0064FAD0(void);
void func_00650050(void);
void func_0065A9A0(void);
void func_0067B2C0(void);
void func_006804C0(f32 *pos);
void func_00685470(void);
void func_00688640(void);
void func_006897A0(void);
void func_006AB120(void);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC510(void);
void func_006AC8A0(void);
void func_006AE420(s32 mode, u8 player);
void func_006AE930(void);
void func_006B9A00(void);
void func_008244F0(s32 a);

s32 F2_func_005AE690(DrawObjFull *arg0, Zone *arg1, u8 *arg2, f32 fparg0) {
    u8 frame[0x40];


    FIELD(frame, s32, 0x38) = (s32)FIELD(arg2, f32, 0);
    FIELD(frame, s32, 0x3C) = (s32)FIELD(arg2, f32, 8);
    switch (arg1->kind) {
    case 1:
        if (func_005924E0(arg1, arg0) == 0) {
            return 0;
        }
        if (func_00340940(arg1, (s32 *)(frame + 0x38), 4) == 0) {
            return 0;
        }
        return 1;
    case 2:
        if (FIELD(arg1, s32, 0x58) != 2) {
            if (FIELD((D_004747C1 + ((s32)(((s32)arg1->u.def * 2) + (u8 *)arg1->u.def) << 5)), u8, 0) != 0) {
                return 0;
            }
            if (func_00340940(arg1, (s32 *)(frame + 0x38), 4) == 0) {
                return 0;
            }
            return 1;
        }
        if (func_00340940(arg1, (s32 *)(frame + 0x38), 4) == 0) {
            return 0;
        }
        return 1;
    case 0x80:
        if (func_00340DB0(arg1, (s32 *)(frame + 0x38), 4, fparg0) == 0) {
            return 0;
        }
        return 1;
    case 0x81:
        if (func_005953D0(arg1, arg0) == 0) {
            return 0;
        }
        if (func_00340DB0(arg1, (s32 *)(frame + 0x38), 4, fparg0) == 0) {
            return 0;
        }
        return 1;
    case 0x85:
        FIELD(frame, s32, 0x30) = (s32)arg0->unk38[0];
        FIELD(frame, s32, 0x34) = (s32)arg0->unk38[2];
        if (func_00340940(arg1, (s32 *)(frame + 0x30), 4) == 0) {
            return 0;
        }
        return 1;
    default:
        if (func_00340940(arg1, (s32 *)(frame + 0x38), 4) == 0) {
            return 0;
        }
        return 1;
    }
}


void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3) {
    u8 frame[0xC0];
    Vec3 v;
    Obj250L *temp_v0;
    u128 *var_a2;
    s16 var_a3_2;
    s32 var_a1;
    u8 *var_a3;

    u8 *temp_v0_2;

    var_a3 = F2_D_00719A40;
    var_a2 = (u128 *)(frame + 0x80);
    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00719A28, s64, 0);
    var_a1 = 2;
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_00719A28, f32, 8);
    do {
        var_a1 -= 1;
        *var_a2 = FIELD(var_a3, u128, 0);
        var_a3 += 0x10;
        var_a2 = (u128 *)((u8 *)var_a2 + 0x10);
    } while (var_a1 > 0);
    FIELD(var_a2, f32, 0) = (f32)FIELD(var_a3, f32, 0);
    switch (arg3) {
    case 5:
        var_a3_2 = 0xA;
        if (FIELD(arg0, s16, 0xC) != 0) {
            var_a3_2 = 0x13;
        } else {
block_7:;
        }
block_18:
        func_00620DA0(arg1, (f32 *) arg2, 1, var_a3_2, -1, 0x1A193);
        break;
    case 0:
        var_a3_2 = 0xA;
        goto block_7;
    case 1:
        var_a3_2 = 0xC;
        goto block_18;
    case 2:
        var_a3_2 = 0xB;
        goto block_18;
    case 3:
        F2_func_00544E90(arg0, arg1, arg2, 0, 0);
        break;
    case 7:
        F2_func_00544E90(arg0, arg1, arg2, 4, 0);
        break;
    case 6:
        func_0018F7C0((f32 *)(frame + 0x40));
        func_00340310(0, 0x8000, 0, (f32 *)(frame + 0x40));
        func_00190DB0((f32 *)(frame + 0x40), arg1);
        func_00191410(&v.x, arg1);
        v.x += FIELD(arg2, f32, 0);
        v.y += FIELD(arg2, f32, 4);
        v.z += FIELD(arg2, f32, 8);
        func_00620DA0((f32 *)(frame + 0x40), &v.x, 1, 0xE, -1, 0x1A193);
    case 4:
        var_a3_2 = 0xE;
        goto block_18;
    case 0xC:
        var_a3_2 = 0xF;
        goto block_18;
    case 8:
    case 9:
    case 0xA:
    case 0xB:
        temp_v0 = func_00620DA0(arg1, (f32 *) arg2, 0, 0x11, 0, 0x1A193);
        if ((temp_v0 != NULL) && (arg3 != 8)) {
            temp_v0_2 = (u8 *)(((arg3 - 9) * 0xC) + (s32)frame);
            func_00621770(temp_v0, FIELD(temp_v0_2, f32, 0x80), FIELD(temp_v0_2, f32, 0x84), FIELD(temp_v0_2, f32, 0x88));
        }
        break;
    }
}


void F2_func_005AFE00(f32 *arg0, s16 *arg1, u8 *arg2) {
    Obj250L *temp_v0;
    s64 temp_a0;
    s64 temp_a2;
    s64 var_a0_2;

    s64 var_a0_3;

    temp_v0 = func_00620DB0(NULL, arg0, 0, (s16)(s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 3) + 0x24), 0, 0x1A193, func_00621DA0);
    if (temp_v0 != NULL) {
        func_00621770(temp_v0, FIELD(arg2, f32, 0), FIELD(arg2, f32, 4), FIELD(arg2, f32, 8));
        temp_v0->pos.x = FIELD(arg0, f32, 0);
        temp_v0->pos.y = FIELD(arg0, f32, 4);
        temp_v0->pos.z = FIELD(arg0, f32, 8);
        temp_v0->unkC = 0;
        temp_v0->unkF0 = 30.0f;
        temp_a0 = (s16)(((s16) *arg1 >> 0xC));
        temp_a2 = (temp_a0 == 2) ? 0 : temp_a0 + 1;
        *arg1 = temp_a2 << 0xC;
        if (temp_a2 == 0) {
            var_a0_2 = ((((temp_v0->unkE < 0) ? (s32)(temp_v0->unkE + 1) >> 1 : temp_v0->unkE >> 1) + (temp_a2 * 0x1E)) - 4) << 0x30;
        } else {
            var_a0_2 = ((((temp_v0->unkE < 0) ? (s32)(temp_v0->unkE + 1) >> 1 : temp_v0->unkE >> 1) + ((temp_a2 + 1) * 0x1E)) - 4) << 0x30;
        }
        var_a0_3 = var_a0_2 >> 0x30;
        if ((s16)var_a0_3 < 0) {
            var_a0_3 = 0;
        }
        *arg1 |= var_a0_3;
    }
}


void F2_func_005B0270(u8 *arg0) {
    Vec3 v;
    Obj250L *temp_v0;
    f32 *var_v1;

    s32 var_v0;

    var_v0 = 0xC;
    var_v1 = &v.x;
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (f32 *)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    temp_v0 = func_00620DB0((f32 *)((u8 *)(u8 *)arg0 + 0x50), &v.x, 0, 0x83, 0, 0x1A193, func_00622660);
    if (temp_v0 != NULL) {
        func_0018F7C0((f32 *)((u8 *)temp_v0 + 0x50));
        func_00340210(0xC000, 0, 0, &temp_v0->unk50);
        func_00190DB0(temp_v0->unk50.m[0], (const f32 *)((u8 *)(u8 *)arg0 + 0x50));
        v.y = 150.0f;
        func_00191410(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0x50));
        temp_v0->unk50.m[3][0] = FIELD(arg0, f32, 0x80) + v.x;
        temp_v0->unk50.m[3][1] = FIELD(arg0, f32, 0x84) + v.y;
        temp_v0->unk50.m[3][2] = FIELD(arg0, f32, 0x88) + v.z;
    }
}


void F2_func_005B0DC0(u8 *arg0, s32 arg1, s32 arg2) {
    Obj250L *temp_v0;
    f32 var_f0;
    f32 var_f20;
    f32 var_f21;
    s32 temp_s0;
    s32 var_s0;
    u8 *temp_s1;

    u8 temp_s3;

    temp_s0 = arg2 * 0xB;
    temp_s1 = F2_D_00719CF0 + temp_s0;
    temp_s3 = *temp_s1;
    var_s0 = FIELD((F2_D_00719CF1 + temp_s0), u8, 0) + (func_001ADEF0(1) & 0xFFFF & FIELD((F2_D_00719CF2 + temp_s0), u8, 0));
    do {
        temp_v0 = func_00620B70(temp_s3 & 0xFFFF);
        if (temp_v0 != NULL) {
            func_00621600(temp_v0, (u16)temp_s3, 0);
            temp_v0->unk0 = 1;
            temp_v0->unk1 = 0;
            temp_v0->kind = 0x19;
            temp_v0->update = func_0055F560;
            temp_v0->draw = D_00341EB0;
            temp_v0->kind = 0x19;
            temp_v0->unk5 = 2;
            temp_v0->flags = 0x8193;
            temp_v0->unk1F4 = D_00363950;
            temp_v0->unkD8[0] = FIELD(arg0, f32, 0);
            temp_v0->unkD8[1] = FIELD(arg0, f32, 4);
            temp_v0->unkD8[2] = FIELD(arg0, f32, 8);
            temp_v0->mtx = NULL;
            temp_v0->unk32 = 0xFF;
            temp_v0->unk234 = (s32)(s16)arg1;
            temp_v0->vel[0] = 0.0f;
            temp_v0->vel[2] = -5.0f;
            switch (arg2) {
            case 0:
                var_f20 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 21) - 10.0f;
                var_f0 = 100.0f;
                var_f21 = ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 201)) - var_f0;
                break;
            case 1:
                var_f20 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 21) - 10.0f;
                var_f0 = 50.0f;
                var_f21 = ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 101)) - var_f0;
                break;
            case 2:
            case 3:
                var_f20 = (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 161) - 80.0f;
                var_f0 = 50.0f;
                var_f21 = ((f32)((s32)(func_001ADEF0(1) & 0xFFFF) % 101)) - var_f0;
                break;
            }
            temp_v0->pos.x = temp_v0->unkD8[0] + var_f21;
            temp_v0->pos.y = temp_v0->unkD8[1] + var_f20;
            temp_v0->pos.z = temp_v0->unkD8[2];
            temp_v0->unk4 = FIELD((temp_s1 + (func_001ADEF0(1) & 0xFFFF & 7)), u8, 3);
            temp_v0->unk30 = temp_v0->unk4;
        }
        var_s0 -= 1;
    } while (var_s0 != 0);
}


void F2_func_005B10D0(f32 *arg0, s16 arg1, f32 fparg0) {
    u8 frame[0x80];

    Obj250L *temp_v0;

    func_0018F7C0((f32 *)(frame + 0x40));
    func_0018FB70(func_00191950(func_001ADEF0(1)), (f32 *)(frame + 0x40));
    temp_v0 = func_00620DB0((f32 *)(frame + 0x40), arg0, (s32)F2_D_0071F5A2, 0x62, 0, 0x1A193, func_00622D80);
    if (temp_v0 != NULL) {
        temp_v0->unkC = arg1;
        if (fparg0 != 1.0f) {
            temp_v0->unkB4[2] = fparg0;
            temp_v0->unkB4[1] = fparg0;
            temp_v0->unkB4[0] = fparg0;
            temp_v0->unk23E = 4;
        }
    }
}


void F2_func_005B14E0(s32 a0, s32 a1, s32 a2) {
    F2_func_005B1210((f32 *) a0, (s64)a1, a2, 1.0f);
}


void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3) {
    func_005AFD60(arg0, arg1, arg2, arg3);
}


void F2_func_005B29C0(u8 *arg0) {
    u8 frame[0x40];
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    Obj250L *temp_v0_3;

    switch (FIELD(arg0, u8, 3)) {
    case 0x20:
        if (FIELD(arg0, u8, 0xD30) == 0) {
            temp_v0 = func_00620DB0(NULL, (f32 *)(frame + 0x30), (s32)F2_D_0071F5D2, 0x92, 0, 0x1A193, F2_func_006F9E30);
            if (temp_v0 != NULL) {
                FIELD(arg0, u8, 0xD30) += 1;
                temp_v0->target = arg0;
            }
        }
        break;
    case 0x2E:
        temp_v0_2 = func_00620DB0(NULL, (f32 *)((u8 *)(u8 *)arg0 + 0x38), (s32)F2_D_0071F5D2, 0x92, 0, 0x1A193, func_00622660);
        if (temp_v0_2 != NULL) {
            temp_v0_2->unkB4[2] = 2.0f;
            temp_v0_2->unkB4[1] = 2.0f;
            temp_v0_2->unkB4[0] = 2.0f;
            temp_v0_2->unk23E = 4;
        }
        FIELD(frame, u8, 0x3F) = 0;
        while ((s32)FIELD(frame, u8, 0x3F) < 2) {
            temp_v0_3 = func_00620DB0(NULL, (f32 *)((u8 *)(u8 *)arg0 + 0x38), 0, FIELD(frame, u8, 0x3F) + 0x72, 0, 0x1A193, func_00622660);
            if (temp_v0_3 != NULL) {
                temp_v0_3->unkB4[2] = 2.5f;
                temp_v0_3->unkB4[1] = 2.5f;
                temp_v0_3->unkB4[0] = 2.5f;
                temp_v0_3->unk23E = 4;
            }
            FIELD(frame, u8, 0x3F) += 1;
        }
        break;
    case 0x31:
        FIELD((frame + 0x30), f32, 0) = FIELD(arg0, f32, 0x38);
        FIELD((frame + 0x30), f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
        FIELD((frame + 0x30), f32, 8) = (f32)FIELD(arg0, f32, 0x40);
        FIELD(frame, f32, 0x34) += 200.0f;
        FIELD(frame, f32, 0x34) = func_005E5B40((const f32 *)(frame + 0x30), (frame + 0x3F), 0x81);
        if (FIELD(frame, u8, 0x3F) == 0x81) {
            func_005B97D0(NULL, 1, (f32 *)(frame + 0x30));
            func_005B97D0(NULL, 4, (f32 *)(frame + 0x30));
        }
        break;
    case 0x36:
        FIELD(frame, f32, 0x34) = 25.0f;
        FIELD(frame, s32, 0x38) = 0;
        FIELD(frame, f32, 0x30) = 0.0f;
        func_00620DA0((f32 *)((u8 *)(u8 *)arg0 + 0x50), (f32 *)(frame + 0x30), 1, 0xC, -1, 0x1A193);
        func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        func_005ADA40((f32 *)(frame + 0x30), 2, 1.0f);
        break;
    }
}


void F2_func_005B2C80(f32 *arg0, s32 arg1, u32 arg2, s32 arg3) {
    u8 frame[0x1B0];
    Vec3 v;
    u128 *var_a0;
    s32 *var_a1_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s3;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s5;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u8 *var_a1;

    u8 *var_a2;

    var_v1 = 7;
    var_a1 = F2_D_00719E50;
    var_a0 = (u128 *)(frame + 0x120);
    do {
        var_v1 -= 1;
        *var_a0 = FIELD(var_a1, u128, 0);
        var_a1 += 0x10;
        var_a0 = (u128 *)((u8 *)var_a0 + 0x10);
    } while (var_v1 > 0);
    var_a2 = F2_D_00719ED0;
    var_v1_2 = 3;
    var_a1_2 = (s32 *)(frame + 0xE0);
    FIELD(var_a0, s64, 0) = (s64)FIELD(var_a1, s64, 0);
    do {
        var_v1_2 -= 1;
        FIELD(var_a1_2, u128, 0) = (u128)FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a1_2 = (s32 *)((u8 *)var_a1_2 + 0x10);
    } while (var_v1_2 > 0);
    FIELD(var_a1_2, s64, 0) = (s64)FIELD(var_a2, s64, 0);
    FIELD(var_a1_2, f32, 8) = (f32)FIELD(var_a2, f32, 8);
    func_0018F7C0((f32 *)(frame + 0xA0));
    func_0018FB70(func_00191950(arg1 & 0xFFFF), (f32 *)(frame + 0xA0));
    switch (arg2) {
    case 0:
        if (arg3 == 0) {
            var_s3 = 0;
            do {
                func_001913A0(&v.x, (const f32 *)((var_s3 * 0xC) + (s32)frame + 0x120), (const f32 *)(frame + 0xA0));
                v.x += FIELD(arg0, f32, 0);
                v.y += FIELD(arg0, f32, 4);
                v.z += FIELD(arg0, f32, 8);
                F2_func_005B10D0(&v.x, func_001ADEF0(1) & 0xFFFF & 7, 1.0f);
                var_s3 += 1;
            } while (var_s3 < 2);
            return;
        }
        func_00620DA0((f32 *)(frame + 0xA0), arg0, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
        var_s1 = 0;
        var_s5 = FIELD(frame, s32, 0xE0) >> 1;
        if (FIELD(frame, s32, 0xE0) < 0) {
            var_s5 = (s32)(FIELD(frame, s32, 0xE0) + 1) >> 1;
        }
        var_s2 = FIELD(frame, s32, 0xE8) >> 1;
        if (FIELD(frame, s32, 0xE8) < 0) {
            var_s2 = (s32)(FIELD(frame, s32, 0xE8) + 1) >> 1;
        }
        do {
            v.x = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xE0)) - var_s5);
            v.y = 15.0f + (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xE4));
            v.z = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xE8)) - var_s2);
            func_00191410(&v.x, (const f32 *)(frame + 0xA0));
            func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)arg0, (const f32 *)((Vec3 *) &v.x));
            F2_func_005B3430((u8 *)&v.x, 0);
            var_s1 += 1;
        } while (var_s1 < 7);
        break;
    case 1:
        if (arg3 == 0) {
            var_s1_2 = 0;
            var_v1_3 = 3;
            do {
                func_001913A0(&v.x, (const f32 *)((var_v1_3 * 0xC) + (s32)frame + 0x120), (const f32 *)(frame + 0xA0));
                v.x += FIELD(arg0, f32, 0);
                v.y += FIELD(arg0, f32, 4);
                v.z += FIELD(arg0, f32, 8);
                F2_func_005B10D0(&v.x, func_001ADEF0(1) & 0xFFFF & 7, D_00239DDC);
                var_s1_2 += 1;
                var_v1_3 = var_s1_2 + 3;
            } while (var_s1_2 < 3);
            return;
        }
        func_00620DA0((f32 *)(frame + 0xA0), arg0, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
        var_s1_3 = 0;
        var_s4 = FIELD(frame, s32, 0xEC) >> 1;
        if (FIELD(frame, s32, 0xEC) < 0) {
            var_s4 = (s32)(FIELD(frame, s32, 0xEC) + 1) >> 1;
        }
        var_s2_2 = FIELD(frame, s32, 0xF4) >> 1;
        if (FIELD(frame, s32, 0xF4) < 0) {
            var_s2_2 = (s32)(FIELD(frame, s32, 0xF4) + 1) >> 1;
        }
        do {
            v.x = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xEC)) - var_s4);
            v.y = 50.0f + (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xF0));
            v.z = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0xF4)) - var_s2_2);
            func_00191410(&v.x, (const f32 *)(frame + 0xA0));
            func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)arg0, (const f32 *)((Vec3 *) &v.x));
            F2_func_005B3430((u8 *)&v.x, 1);
            var_s1_3 += 1;
        } while (var_s1_3 < 0xA);
        break;
    case 2:
        if (arg3 == 1) {
            func_00620DA0(NULL, arg0, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
            return;
        }
        F2_func_005B10D0(arg0, 0, 1.0f);
        break;
    case 3:
        if (arg3 == 0) {
            var_s0 = 0;
            do {
                F2_func_005B10D0((f32 *)(((var_s0 + 6) * 0xC) + (s32)frame + 0x120), func_001ADEF0(1) & 0xFFFF & 7, 1.0f);
                var_s0 += 1;
            } while (var_s0 < 3);
            return;
        }
        func_00620DA0((f32 *)(frame + 0xA0), arg0, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
        var_s1_4 = 0;
        var_s4_2 = FIELD(frame, s32, 0x104) >> 1;
        if (FIELD(frame, s32, 0x104) < 0) {
            var_s4_2 = (s32)(FIELD(frame, s32, 0x104) + 1) >> 1;
        }
        var_s2_3 = FIELD(frame, s32, 0x10C) >> 1;
        if (FIELD(frame, s32, 0x10C) < 0) {
            var_s2_3 = (s32)(FIELD(frame, s32, 0x10C) + 1) >> 1;
        }
        do {
            v.x = FIELD(arg0, f32, 0) + (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x104)) - var_s4_2);
            v.y = FIELD(arg0, f32, 4) + (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x108));
            v.z = FIELD(arg0, f32, 8) + (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x10C)) - var_s2_3);
            F2_func_005B3430((u8 *)&v.x, 1);
            var_s1_4 += 1;
        } while (var_s1_4 < 0xA);
        break;
    case 4:
    case 6:
        if (arg3 == 0) {
            func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)arg0, (const f32 *)(frame + 0x18C));
            F2_func_005B10D0(&v.x, 0, 1.0f);
            return;
        }
        func_00620DA0((f32 *)(frame + 0xA0), arg0, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
        var_s1_5 = 0;
        var_s4_3 = FIELD(frame, s32, 0x104) >> 1;
        if (FIELD(frame, s32, 0x104) < 0) {
            var_s4_3 = (s32)(FIELD(frame, s32, 0x104) + 1) >> 1;
        }
        var_s2_4 = FIELD(frame, s32, 0x10C) >> 1;
        if (FIELD(frame, s32, 0x10C) < 0) {
            var_s2_4 = (s32)(FIELD(frame, s32, 0x10C) + 1) >> 1;
        }
        do {
            v.x = FIELD(arg0, f32, 0) + (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x104)) - var_s4_3);
            v.y = FIELD(arg0, f32, 4) + (f32)((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x108));
            v.z = FIELD(arg0, f32, 8) + (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % FIELD(frame, s32, 0x10C)) - var_s2_4);
            F2_func_005B3430((u8 *)&v.x, 1);
            var_s1_5 += 1;
        } while (var_s1_5 < 7);
        break;
    case 5:
        F2_func_005B0DC0((u8 *)arg0, 0, arg3 + 2);
        break;
    }
}


Obj250L *F2_func_005B3430(u8 *arg0, s32 arg1) {
    u8 frame[0xA0];
    Obj250L *temp_v0;
    s32 temp_a0;
    u8 temp_s0;
    u8 temp_s1;

    u8 temp_s2;

    temp_s0 = FIELD(((func_001ADEF0(1) & 0xFFFF & 7) + (F2_D_00719F20 + (arg1 * 8))), u8, 0);
    temp_a0 = temp_s0 * 2;
    temp_s2 = FIELD((F2_D_00719F10 + temp_a0), u8, 0);
    temp_s1 = FIELD((F2_D_00719F11 + temp_a0), u8, 0);
    temp_v0 = func_00620B70((s16)temp_s2);
    if (temp_v0 != NULL) {
        temp_v0->unk0 = 1;
        temp_v0->unk2 = 6;
        temp_v0->unk1 = 0;
        temp_v0->unk30 = temp_s1;
        temp_v0->id = (s16)temp_s2;
        temp_v0->unk1F4 = D_00363950;
        temp_v0->kind = 0x1F;
        temp_v0->update = F2_func_006FA100;
        temp_v0->unk4 = temp_s0;
        temp_v0->draw = D_00341EB0;
        func_0018F7C0(temp_v0->unk50.m[0]);
        temp_v0->mtx = &temp_v0->unk50;
        temp_v0->flags = 0x8193;
        temp_v0->unk5 = 0;
        temp_v0->ofs[0] = FIELD(arg0, f32, 0);
        temp_v0->ofs[1] = FIELD(arg0, f32, 4);
        temp_v0->ofs[2] = FIELD(arg0, f32, 8);
        temp_v0->pos.x = temp_v0->ofs[0];
        temp_v0->pos.y = temp_v0->ofs[1];
        temp_v0->pos.z = temp_v0->ofs[2];
        temp_v0->vel[0] = 0.0f;
        temp_v0->vel[1] = 3.0f + (f32)(func_001ADEF0(1) & 0xFFFF & 0xF);
        temp_v0->vel[2] = 2.5f + ((f32)(func_001ADEF0(1) & 0xFFFF & 0x3F) / 10.0f);
        temp_v0->unk234 = func_001ADEF0(1) & 0xFFFF;
        FIELD(temp_v0, u16, 0x98) = func_001ADEF0(1);
        FIELD(temp_v0, u16, 0x9A) = func_001ADEF0(1);
        FIELD(temp_v0, u16, 0x9C) = func_001ADEF0(1);
        func_0018F7C0((f32 *)(frame + 0x60));
        func_00340310(0, (s16)temp_v0->unk234, 0, (f32 *)(frame + 0x60));
        func_00191410(temp_v0->vel, (const f32 *)(frame + 0x60));
    }
    return temp_v0;
}


void F2_func_005B36D0(u8 *arg0, f32 *arg1, s32 arg2) {
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f12_4;
    f32 temp_f12_5;
    f32 temp_f12_6;

    u8 var_s0;

    if (arg0 != NULL) {
        if (arg2 != 2) {
            var_s0 = 0;
            switch (arg2) {
            case 0:
                func_00620DB0(NULL, arg1, (s32)F2_D_0071F5D3, 0x93, 0, 0x1A193, func_006217F0);
                return;
                do {
                case 1:
                    temp_v0 = func_00620DB0(NULL, arg1, (s32)F2_D_0071F5D4, 0x94, 0, 0x1A193, F2_func_0055FC40);
                    if (temp_v0 != NULL) {
                        temp_v0->unk5 = var_s0;
                        temp_v0->target = arg0;
                        temp_v0->pos.x = FIELD(arg1, f32, 0);
                        temp_v0->pos.y = FIELD(arg1, f32, 4);
                        temp_v0->pos.z = FIELD(arg1, f32, 8);
                        temp_v0->vel[0] = FIELD(arg0, f32, 0xC0);
                        temp_v0->vel[1] = FIELD(arg0, f32, 0xC4);
                        temp_v0->vel[2] = FIELD(arg0, f32, 0xC8);
                        temp_v0->acc[0] = FIELD(arg0, f32, 0xCC);
                        temp_v0->acc[1] = FIELD(arg0, f32, 0xD0);
                        temp_v0->acc[2] = FIELD(arg0, f32, 0xD4);
                        temp_v0->unkC = var_s0 * 3;
                        if ((temp_v0 != NULL) && ((temp_f12 = FIELD(arg0, f32, 0xB4), (1.0f != temp_f12 /* (as doubles) */)) || (temp_f12_2 = FIELD(arg0, f32, 0xB8), (1.0f != temp_f12_2 /* (as doubles) */)) || (temp_f12_3 = FIELD(arg0, f32, 0xBC), (1.0f != temp_f12_3 /* (as doubles) */)))) {
                            temp_v0->unkB4[0] = FIELD(arg0, f32, 0xB4);
                            temp_v0->unkB4[1] = FIELD(arg0, f32, 0xB8);
                            temp_v0->unkB4[2] = FIELD(arg0, f32, 0xBC);
                            temp_v0->unk23E = 4;
                        }
                    }
                    var_s0 += 1;
                } while ((s32)var_s0 < 3);
                return;
            }
        } else {
            FIELD(&v.x, f32, 0) = FIELD(arg1, f32, 0);
            FIELD(&v.x, f32, 4) = (f32)FIELD(arg1, f32, 4);
            FIELD(&v.x, f32, 8) = (f32)FIELD(arg1, f32, 8);
            v.y = FIELD(arg0, f32, 0x170);
            temp_v0_2 = func_00620DB0(NULL, &v.x, (s32)F2_D_0071F5D5, 0x95, 0, 0x1A193, func_00622660);
            if ((temp_v0_2 != NULL) && ((temp_v0_2->unk23E = 0x20, temp_v0_2->unkEC = 20.0f, temp_f12_4 = FIELD(arg0, f32, 0xB4), (1.0f != temp_f12_4 /* (as doubles) */)) || (temp_f12_5 = FIELD(arg0, f32, 0xB8), (1.0f != temp_f12_5 /* (as doubles) */)) || (temp_f12_6 = FIELD(arg0, f32, 0xBC), (1.0f != temp_f12_6 /* (as doubles) */)))) {
                temp_v0_2->unkB4[0] = FIELD(arg0, f32, 0xB4);
                temp_v0_2->unkB4[1] = FIELD(arg0, f32, 0xB8);
                temp_v0_2->unkB4[2] = FIELD(arg0, f32, 0xBC);
                temp_v0_2->unk23E |= 4;
            }
        }
    }
}


void F2_func_005B3980(f32 *arg0) {
    Obj250L *temp_v0;

    s32 temp_hi;

    func_00620DB0(NULL, arg0, (s32)F2_D_0071F5AD, 0x6D, 0, 0x1A193, func_006217F0);
    temp_v0 = func_00620B70(0x75);
    if (temp_v0 != NULL) {
        temp_v0->unk0 = 1;
        temp_v0->unk1 = 0;
        temp_v0->update = F2_func_00563A60;
        temp_v0->draw = D_00341EB0;
        temp_v0->kind = 0x35;
        temp_v0->pos.x = FIELD(arg0, f32, 0);
        temp_v0->pos.y = FIELD(arg0, f32, 4);
        temp_v0->pos.z = FIELD(arg0, f32, 8);
        temp_hi = (s32)(func_001ADEF0(1) & 0xFFFF) % 10;
        temp_v0->unkE = (s16)temp_hi;
        temp_v0->unkC = (s16)temp_hi;
    }
}


void F2_func_005B3A50(u8 *arg0) {
    Vec3 v;
    Obj250L *var_v0;
    s16 var_v1;

    s32 temp_a3;

    temp_a3 = FIELD(arg0, s32, 0);
    v.x = (f32)FIELD(arg0, s32, 4);
    v.y = (f32)FIELD(arg0, s32, 8);
    v.z = (f32)FIELD(arg0, s32, 0xC);
    switch (temp_a3) {
    case 0:
        F2_func_005B2C80(&v.x, (s32)FIELD(arg0, s16, 0x10), 1, 1);
        break;
    case 1:
        func_00620DB0(NULL, &v.x, (s32)F2_D_0071F5C1, 0x81, 0, 0x1A193, func_00622660);
        var_v0 = func_00620DA0(NULL, &v.x, (s32)F2_D_0071F602, 0xC2, 0, 0x1A193);
        var_v1 = 3;
        if (var_v0 != NULL) {
block_8:
            var_v0->unkC = var_v1;
        }
        break;
    case 2:
        var_v0 = func_00620DB0(NULL, &v.x, (s32)F2_D_0071F581, 0x41, 0, 0x1A193, func_00622D80);
        var_v1 = 0x1A;
        if (var_v0 != NULL) {
            goto block_8;
        }
        break;
    }
}


void F2_func_005B3B70(u8 *arg0, u8 *arg1) {
    Obj250L *temp_v0;

    if ((arg1 != NULL) && (arg0 != NULL)) {
        temp_v0 = func_00620DB0(NULL, (f32 *)((u8 *)(u8 *)arg1 + 0x200), 0, (func_001ADEF0(1) & 0xFFFF & 1) + 0x24, 0, 0x1A193, F2_func_00629910);
        if (temp_v0 != NULL) {
            temp_v0->from = arg0;
            temp_v0->target = arg1;
        }
    }
}


void F2_func_005B3BF0(f32 *arg0) {
    u8 frame[0x60];
    Vec3 v;

    s32 temp_v1;

    temp_v1 = func_001ADEF0(1) & 0xFFFF;
    v.x = 42.0f + (f32)(temp_v1 & 0xF);
    v.y = 109.0f + (f32)((temp_v1 >> 8) & 0x1F);
    v.z = 0.0f;
    func_00191410(&v.x, arg0);
    v.x += FIELD(arg0, f32, 0x30);
    v.y += FIELD(arg0, f32, 0x34);
    v.z += FIELD(arg0, f32, 0x38);
    func_00340410((f32 *)(frame + 0x40), D_00306338, &v.x);
    func_00340FC0(30.0f, (const f32 *)(frame + 0x40), &v.x, &v.x);
    func_00620DA0(NULL, &v.x, (s32)F2_D_0071F5A2, 0x62, 0, 0x1A193);
}


void F2_func_005B3D10(u8 *arg0, u8 *arg1) {
    Obj250L *temp_v0;
    s16 temp_s0;

    u8 var_s1;

    if (arg1 != NULL) {
        temp_s0 = ((FIELD(arg1, u16, 0x36) == 4) ? 0x15 : 0x14) & 0xFFFF;
        var_s1 = 0;
        do {
            temp_v0 = func_00620B70(temp_s0);
            if (temp_v0 != NULL) {
                temp_v0->unk0 = 1;
                temp_v0->unk2 = 6;
                temp_v0->id = temp_s0;
                temp_v0->unk1F4 = D_00363950;
                temp_v0->kind = 0x37;
                temp_v0->unk4 = var_s1;
                temp_v0->update = F2_func_00561750;
                temp_v0->draw = D_00341EB0;
                temp_v0->from = arg0;
                temp_v0->target = arg1;
                temp_v0->mtx = &temp_v0->unk50;
                temp_v0->flags = 0x8193;
                temp_v0->unkE = 0xF;
                temp_v0->unk10 = 0x3C;
            }
            var_s1 += 1;
        } while ((s32)var_s1 < 5);
    }
}


void F2_func_005B3E00(u8 *arg0, u8 *arg1) {
    u8 frame[0x70];

    Obj250L *temp_v0;

    func_0018F7C0((f32 *)(frame + 0x30));
    func_0018FB70(func_00191950((u32)FIELD(arg1, u16, 0x92)), (f32 *)(frame + 0x30));
    temp_v0 = func_00620DA0((f32 *)(frame + 0x30), (f32 *)((u8 *)(u8 *)arg0 + 0x38), (s32)F2_D_0071F5CB, 0x8B, 0, 0x1A193);
    if (temp_v0 != NULL) {
        temp_v0->target = arg0;
        temp_v0->from = arg1;
    }
}


void F2_func_005B3E80(f32 *arg0) {
    Vec3 v;

    Obj250L *temp_v0;

    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 8);
    v.y += 30.0f;
    func_00620DA0(NULL, &v.x, (s32)F2_D_0071F5C7, 0x87, 0, 0x1A193);
    func_00620DA0(NULL, arg0, (s32)F2_D_0071F5D2, 0x92, 0, 0x1A193);
    temp_v0 = func_00620DA0(NULL, arg0, (s32)F2_D_0071F5D2, 0x92, 0, 0x1A193);
    if (temp_v0 != NULL) {
        temp_v0->unkC = 3;
    }
}


void F2_func_005B3F50(s32 arg0, Vec3 *arg1) {
    u8 frame[0x80];

    Obj250L *temp_v0;

    func_0018F7C0((f32 *)(frame + 0x30));
    func_00340210(0x4000, 0x4000, 0, (Mat44 *) (frame + 0x30));
    func_003404F0((f32 *)(frame + 0x70), (const f32 *)(arg0 + 0x38), (const f32 *)arg1);
    FIELD(frame, Vec3, 0x70).y += 100.0f;
    FIELD(frame, Vec3, 0x70).y = 1.0f + func_005E5B40((f32 *)(frame + 0x70), (frame + 0x7F), 0xFF);
    temp_v0 = func_00620DB0((f32 *)(frame + 0x30), (f32 *)(frame + 0x70), -1, 0x28, 0, 0x1A193, func_00622660);
    if (temp_v0 != NULL) {
        temp_v0->rot[2] = func_001ADEF0(1);
        temp_v0->unk23E = 2;
    }
    func_00620DA0((f32 *)(frame + 0x30), (f32 *)(frame + 0x70), -1, 0x29, 0, 0x1A193);
    func_00620DA0((f32 *)(frame + 0x30), (f32 *)(frame + 0x70), 0, 0x2A, 0, 0x1A193);
}









void F2_func_005B78E0(u8 *arg0) {
    if (FIELD(arg0, s32, 0x24) != 0) {
        ((s16 (*)(u8 *)) F2_D_0071A1C8[FIELD(arg0, u8, 9)])(arg0);
    }
}


void F2_func_005B7920(u8 *arg0) {
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        F2_func_005B79C0((Thing *) arg0);
        break;
    case 1:
        F2_func_005B7A30((Thing *) arg0);
        break;
    case 2:
        F2_func_005B7B10((Thing *) arg0);
        break;
    case 3:
        F2_func_005B7C80((Thing *) arg0);
        break;
    case 4:
        F2_func_005B7EA0((Thing *) arg0);
        break;
    case 5:
        F2_func_005B7F70((Thing *) arg0);
        break;
    }
}


void F2_func_005B79C0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->rot[2] = 0;
    arg0->rot[0] = 0;
    arg0->unkE = (s16)(0x1E / (s32)D_0023BF7C);
    arg0->unkD0 = 4.0f;
    func_005B4600(arg0, 9, 0.0f);
    func_0055C4E0(arg0);
}


void F2_func_005B7A30(Thing *arg0) {
    f32 temp_f1;

    arg0->unkC82 = 1;
    arg0->pos[1] += arg0->unkD0;
    if (arg0->unk4 != 0) {
        temp_f1 = *D_0047092C - 20.0f;
        if (temp_f1 <= arg0->pos[1]) {
            arg0->pos[1] = temp_f1;
        }
    }
    arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDC);
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (arg0->unkE < 0) {
        arg0->act[2] += 1;
        func_005B4600(arg0, 0xA, 0.0f);
        func_0055C4E0(arg0);
        func_001B79B0(arg0, 8, 0);
    }
}


void F2_func_005B7C80(Thing *arg0) {
    u8 frame[0x50];

    u8 *temp_s1;

    temp_s1 = arg0->target;
    func_0055C030(arg0, 1.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    F2_func_005B8020((u8 *)arg0);
    switch (arg0->act[1]) {
    case 0:
        if (func_005780F0(arg0) != 0) {
            F2_func_005B7DE0((u8 *)arg0);
            return;
        }
    default:
block_8:
        if (!(arg0->pos[1] <= FIELD(FIELD(FIELD(temp_s1, u8 *, 0x34), u8 *, 0x874), f32, 0x34))) {
            if ((func_005B4A70(arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30), 0, 70.0f) != 0) || ((arg0->unk174 != 0xFF) && !((25.0f + arg0->unk170) < arg0->pos[1]))) {
                goto block_13;
            }
        } else {
block_13:
            F2_func_005B7DE0((u8 *)arg0);
            func_005B4600(arg0, 0xD, 0.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 1:
        if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
            func_005B4140(arg0, 2, 2);
            arg0->unkC94 |= 0x2000;
            return;
        }
        goto block_8;
        break;
    }
}


void F2_func_005B7DE0(u8 *arg0) {
    FIELD(arg0, u8, 0xA) += 1;
    FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    FIELD(arg0, s16, 0xE) = (s16)(0xA / (s32)D_0023BF7C);
    func_003405D0(1.0f / (f32)(FIELD(arg0, s16, 0xE) + 1), (f32 *)((u8 *)(u8 *)arg0 + 0xCC), (const f32 *)((u8 *)(u8 *)arg0 + 0xD18));
    FIELD(arg0, s16, 0x98) = (s16)(s32)((f32) -FIELD(arg0, s16, 0x90) / (f32)FIELD(arg0, s16, 0xE));
}


void F2_func_005B7EA0(Thing *arg0) {
    u8 *temp_a0_2;

    func_0055C030(arg0, 1.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    temp_a0_2 = &arg0->pushA.unk2[6];
    func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
    F2_func_005B8020((u8 *)arg0);
    arg0->rot[0] += FIELD(arg0, s16, 0x98);
    arg0->unkE--;
    if (arg0->unkE <= 0) {
        arg0->act[2] += 1;
        arg0->rot[0] = 0;
        func_005B47E0((Vec3 *) &arg0->unkCC, 0.0f, D_00239D7C, 0.0f);
        func_005B47E0((Vec3 *) &arg0->pushA.unk2[6], 0.0f, 0.0f, 0.0f);
        func_005B4600(arg0, 0xC, 0.0f);
        func_0055C4E0(arg0);
    }
}


void F2_func_005B7F70(Thing *arg0) {
    u8 *temp_a0_2;

    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    temp_a0_2 = &arg0->pushA.unk2[6];
    func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
    F2_func_005B8020((u8 *)arg0);
    if ((s8)func_0055C030(arg0, 1.0f) == 1) {
        arg0->rot[1] = arg0->rot[1] + 0x8000;
        func_005B4600(arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        func_005B4140(arg0, 1, 8);
    }
}


void F2_func_005B80E0(u8 *arg0) {
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        F2_func_005B79C0((Thing *) arg0);
        break;
    case 1:
        F2_func_005B7A30((Thing *) arg0);
        break;
    case 2:
        F2_func_005B7B10((Thing *) arg0);
        break;
    case 3:
        F2_func_005B7C80((Thing *) arg0);
        break;
    case 4:
        F2_func_005B7EA0((Thing *) arg0);
        break;
    case 5:
        F2_func_005B7F70((Thing *) arg0);
        break;
    }
}


void F2_func_005B8F80(u8 *arg0) {
    if ((FIELD(arg0, s16, 0xC) != 0) && (FIELD(arg0, f32, 0x3C) <= FIELD(arg0, f32, 0xD40))) {
        F2_func_005B29C0(arg0);
        FIELD(arg0, s16, 0xC) = 0;
    }
}


void F2_func_005B9010(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_005B4600(arg0, 0x15, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 1;
        func_005B4600(arg0, 0x15, 0.0f);
        func_0055C4E0(arg0);
        break;
    }
}


void F2_func_005B96A0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249820[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005B96C0(Thing *arg0) {
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->unkE = arg0->unkBAC[8] * 0xA;
        arg0->unkD1C[0xB] = 0;
        func_005B4600(arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        F2_func_00615C90((s32)arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            func_005B4140(arg0, 1, 8);
        }
        break;
    }
}


void F2_func_005D4F40(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        if (arg0->unk4 == 4) {
            arg0->act[2] = 2;
        }
        if (arg0->unkBE8[0] == 0) {
            arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
            return;
        }
        arg0->unkC = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                F2_func_005D8C20((u8 *) arg0);
                return;
            }
        } else {
            if (arg0->unkC > 0) {
                arg0->unkC--;
                return;
            }
            if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_005D8CF0((u8 *) arg0);
            }
        }
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860((u8 *) arg0, 2, 4);
        }
        break;
    }
}


void F2_func_005D50A0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 1)) {
                func_0060E190(arg0, 0, arg0->unkB9D);
                return;
            }
            func_0060E190(arg0, 1, arg0->unkB9D);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_005D8C20((u8 *) arg0);
        } else if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_005D8CF0((u8 *) arg0);
        } else if (D_0023BED8 > 0) {
            func_0060E190(arg0, 1, arg0->unkB9D);
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDA);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_005D5220(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 1, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860((u8 *) arg0, 1, 9);
        }
        break;
    }
}


void F2_func_005D52A0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_005D8CF0((u8 *) arg0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005D5340(Thing *arg0) {
    s32 temp_a0;
    s32 temp_lo;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        temp_a0 = D_0023BF7C << 0xE;
        temp_lo = temp_a0 / 154;
        arg0->unk9A = (s16)((temp_lo < 0) ? (s32)(temp_lo + 1) >> 1 : temp_a0 / 308);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 4)) {
                F2_func_005DA220(arg0, 0);
                return;
            }
            F2_func_005DA220(arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if ((arg0->unkE < 0) || (arg0->unkBD4 < 600.0f)) {
            F2_func_005D8CF0((u8 *) arg0);
        } else if (!(arg0->layers[0].unk0 <= FIELD(arg0, f32, 0x1EC))) {
            if (D_0023BED8 > 0) {
                arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDC);
                F2_func_005DA220(arg0, 1);
            } else {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDC);
            }
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_005D5510(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 2, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D8CF0((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D5590(Thing *arg0) {
    u8 frame[0x30];
    s16 var_v1;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 4, 0.0f);
        if (arg0->unk4 != 3) {
            if (arg0->unk4 == 5) {
                arg0->act[2] = 2;
                return;
            }
            arg0->unk9A = (s16)(0x2000 / (s32)(0x9A / (s32)D_0023BF7C));
            arg0->unkBA3 = 1;
            F2_func_005DA710((u8 *) arg0, (s32) (frame + 0x20));
            func_00602A20(arg0->unkC44, (f32 *)(frame + 0x20), arg0->pos);
            return;
        }
        arg0->act[2] = 2;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]) > 0) {
            F2_func_005D8CF0((u8 *) arg0);
            return;
        }
        if (arg0->layers[0].unk0 < 156.0f) {
            var_v1 = arg0->rot[1] + func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unk9A);
block_16:
            arg0->rot[1] = var_v1;
        }
        break;
    case 2:
        if ((s8)func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]) > 0) {
            F2_func_005D8CF0((u8 *) arg0);
            return;
        }
        var_v1 = arg0->rot[1] + func_006034E0(arg0->unkBD8, arg0->unkBDA);
        goto block_16;
        break;
    }
}


void F2_func_005D5770(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unkBD8 > 0) {
            arg0->unk9A = (s16)((s32)(D_0023BF7C << 0xE) / 154);
            F2_func_005D9DB0(arg0, 8, 0.0f);
        } else {
            arg0->unk9A = (s16)((s32) -(D_0023BF7C << 0xE) / 154);
            F2_func_005D9DB0(arg0, 7, 0.0f);
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->rot[1] += arg0->unk9A;
        if ((s8)func_0055C030(arg0, 1.0f) <= 0) {
            if ((arg0->unkBD8 < 0x800) && (arg0->unkBD8 >= -0x7FF)) {
                goto block_11;
            }
        } else {
block_11:
            F2_func_005D8CF0((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D5920(Thing *arg0) {
    u8 frame[0x50];
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s16 temp_s0;
    s64 temp_a0;
    s64 temp_s0_2;
    s64 temp_v1;
    s64 temp_v1_4;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        if (D_00306590.unk1A == 0x28) {
            if (arg0->scenario != 4) {
                arg0->unkBA3 = 1;
            }
        }
        arg0->act[3] = F2_func_005DA710((u8 *) arg0, (s32) &arg0->pushA.unk2[6]);
        arg0->unkE = (s16)(0x12C / (s32)D_0023BF7C);
        arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        temp_f20 = F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 0);
        if (D_00306590.unk1C == 0xC) {
            FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x34);
        }
        if ((temp_f20 < 500.0f) && ((temp_s0 = arg0->rot[1], temp_a0 = (s16)(((s16)func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[6]) - temp_s0)), ((temp_a0 < -0x4000) != 0)) || (temp_a0 >= 0x4001))) {
            temp_v1 = (s16)((FIELD((F2_D_007530B2 + (arg0->act[3] * 0x10)), s16, 0) - temp_s0));
            if ((temp_v1 >= -0x3FFF) && (temp_v1 < 0x4000)) {
                arg0->act[2] = 5;
                F2_func_005D9DB0(arg0, 4, 0.0f);
            }
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        if (F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 1) < 200.0f) {
            arg0->act[2] += 1;
            return;
        }
        arg0->unkC--;
        if ((arg0->unkC < 0) && (func_00604000(arg0, 0xFA) != 0)) {
            F2_func_005D8FC0(arg0);
            return;
        }
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_005D8C20((u8 *) arg0);
        }
        break;
    case 2:
        arg0->unkC82 = 1;
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        temp_f22 = FIELD(arg0, f32, 0xD18) - arg0->pos[0];
        temp_f21 = FIELD(arg0, f32, 0xD20) - arg0->pos[2];
        temp_f0 = func_00341860((temp_f22 * temp_f22) + (temp_f21 * temp_f21));
        if (!(temp_f0 <= 10.0f)) {
            FIELD(frame, f32, 0x40) = temp_f22;
            FIELD(frame, s32, 0x44) = 0;
            FIELD(frame, f32, 0x48) = temp_f21;
            func_003405D0(10.0f / temp_f0, (f32 *)(frame + 0x40), (const f32 *)(frame + 0x40));
            arg0->pos[0] += FIELD(frame, f32, 0x40);
            arg0->pos[2] += FIELD(frame, f32, 0x48);
        }
        temp_s0_2 = (s16)((FIELD((F2_D_007530B2 + (arg0->act[3] * 0x10)), s16, 0) - arg0->rot[1]));
        arg0->rot[1] += func_006034E0((s16)temp_s0_2, arg0->unkBDA);
        if (temp_f0 <= 10.0f) {
            temp_v1_4 = (s16)(temp_s0_2);
            if ((temp_v1_4 < 0x100) && (temp_v1_4 >= -0xFF)) {
                arg0->unk54A |= 1;
                arg0->unk32 = 0xFF;
                F2_func_005D9860((u8 *) arg0, 1, 0xA);
            }
        }
        break;
    case 5:
        if ((s8)func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]) > 0) {
            arg0->act[2] = 2;
            F2_func_005D9DB0(arg0, 3, 0.0f);
            func_0055C4E0(arg0);
            return;
        }
        arg0->rot[1] += func_006034E0((s16)(s16)((s16)((((s16)((func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[6]) - arg0->rot[1]))) + 0x8000))), arg0->unkBDA);
        break;
    }
}


void F2_func_005D6060(Thing *arg0) {
    f32 temp_f0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        F2_func_005DA470(arg0, (f32 *) F2_D_0071C490, 0);
        arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
        arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        FIELD((F2_D_00760669 + (arg0->set * 0x60)), s8, 0) = 1;
        func_00576690(arg0, 0x34);
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        temp_f0 = F2_func_005DA470(arg0, (f32 *) F2_D_0071C490, 1);
        if (temp_f0 < 200.0f) {
            if (F2_D_0048FFF8 & 0x40000000) {
                F2_func_005D9860((u8 *) arg0, 1, 0xC);
                return;
            }
            F2_func_005D9860((u8 *) arg0, 1, 9);
            return;
        }
        if (!(temp_f0 <= 500.0f)) {
            arg0->unkC--;
            if ((arg0->unkC < 0) && (func_00604000(arg0, 0xFA) != 0)) {
                F2_func_005D8FC0(arg0);
                return;
            }
        }
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_005D8C20((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D6450(Thing *arg0) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f20_2;
    s32 var_a1;
    s64 temp_v1;
    s64 temp_v1_2;
    u8 *temp_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        var_a1 = 0;
        if (D_0048AD94 & 0x40000000) {
            if (!(*D_0048AD9C & 0x08000000)) {
                var_a1 = 1;
            }
        }
        if (D_0048AD94 & 0x80000000) {
            if (!(*D_0048AD9C & 0x10000000)) {
                var_a1 |= 2;
            }
        }
        switch (var_a1) {
        case 1:
            arg0->unkC37 = 0;
            temp_v0 = F2_D_0071C4B0 + (arg0->unkC37 * 0xC);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD(temp_v0, f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(temp_v0, f32, 4);
            FIELD(arg0, f32, 0xD20) = (f32)FIELD(temp_v0, f32, 8);
            arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 0);
            break;
        case 2:
            arg0->unkC37 = 1;
            temp_v0 = F2_D_0071C4B0 + (arg0->unkC37 * 0xC);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD(temp_v0, f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(temp_v0, f32, 4);
            FIELD(arg0, f32, 0xD20) = (f32)FIELD(temp_v0, f32, 8);
            arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 0);
            break;
        case 3:
            if (func_001916E0(arg0->pos, (f32 *) F2_D_0071C4B0) <= func_001916E0(arg0->pos, (f32 *) F2_D_0071C4BC)) {
                arg0->unkC37 = 0;
            } else {
                arg0->unkC37 = 1;
            }
            temp_v0 = F2_D_0071C4B0 + (arg0->unkC37 * 0xC);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD(temp_v0, f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(temp_v0, f32, 4);
            FIELD(arg0, f32, 0xD20) = (f32)FIELD(temp_v0, f32, 8);
            arg0->unkE = (s16)(0x258 / (s32)D_0023BF7C);
            F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 0);
            break;
        default:
            F2_func_005D8CF0((u8 *) arg0);
            break;
        }
        break;
    case 1:
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_005D8CF0((u8 *) arg0);
            return;
        }
        if (!(D_0048AD94 & 0x40000000)) {
            if (!(D_0048AD94 & 0x80000000)) {
                F2_func_005D8CF0((u8 *) arg0);
                return;
            }
            temp_f20_2 = F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 1);
            temp_v1 = (s16)(((s16)func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[6]) - arg0->rot[1]));
            if (temp_f20_2 < FIELD(arg0, f32, 0xBD8)) {
                temp_v1_2 = (s16)(temp_v1);
                if ((temp_v1_2 < 0x2000) && (temp_v1_2 >= -0x1FFF) && (func_00549860(arg0->pos, (f32 *) &arg0->pushA.unk2[6], 0x20FFFF, 0, sp3C) == 0)) {
                    F2_func_005D9860((u8 *) arg0, 2, 5);
                    arg0->act[3] = arg0->unkC37 & 1;
                }
            }
            return;
        }
        temp_f20_2 = F2_func_005DA470(arg0, (f32 *) &arg0->pushA.unk2[6], 1);
        temp_v1 = (s16)(((s16)func_00346C50(arg0->pos, (f32 *) &arg0->pushA.unk2[6]) - arg0->rot[1]));
        if (temp_f20_2 < FIELD(arg0, f32, 0xBD8)) {
            temp_v1_2 = (s16)(temp_v1);
            if ((temp_v1_2 < 0x2000) && (temp_v1_2 >= -0x1FFF) && (func_00549860(arg0->pos, (f32 *) &arg0->pushA.unk2[6], 0x20FFFF, 0, sp3C) == 0)) {
                F2_func_005D9860((u8 *) arg0, 2, 5);
                arg0->act[3] = arg0->unkC37 & 1;
            }
        }
        break;
    }
}


void F2_func_005D6720(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0xF, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860((u8 *) arg0, 1, 5);
        }
        break;
    }
}


void F2_func_005D67B0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0x10, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860((u8 *) arg0, 1, 5);
        }
        break;
    }
}


void F2_func_005D6840(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f2;
    f32 var_f0;
    u8 temp_a1;

    u8 *temp_s0;

    temp_a1 = arg0->act[2];
    temp_s0 = arg0->target;
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        if (arg0->unkBD8 > 0) {
            F2_func_005D9DB0(arg0, 6, 0.0f);
        } else {
            F2_func_005D9DB0(arg0, 5, 0.0f);
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->rot[1] += func_006034E0((s16)(s16)(0x8000 - arg0->rot[1]), arg0->unkBDA);
        temp_f2 = arg0->pos[2];
        if (temp_f2 < (f32)0x672) {
            if (FIELD(arg0, f32, 0x4E4) != 0.0f) {
                var_f0 = temp_f2 + 1.0f;
                goto block_16;
            }
            goto block_13;
        }
block_13:
        if (!(temp_f2 <= (f32)0x6A4) && (FIELD(arg0, f32, 0x4E4) != 0.0f)) {
            var_f0 = arg0->pos[2] - 1.0f;
block_16:
            arg0->pos[2] = var_f0;
        }
        temp_f0 = func_00191A70(arg0->pos[0] - FIELD(temp_s0, f32, 0x38));
        arg0->unkE--;
        if ((arg0->unkE < 0) || (temp_f0 < 100.0f)) {
            F2_func_005D8CF0((u8 *) arg0);
        } else if ((temp_s0 != NULL) && ((FIELD(temp_s0, f32, 0x3C) < 30.0f) || !(FIELD(temp_s0, f32, 0x40) <= 1200.0f))) {
            F2_func_005D8CF0((u8 *) arg0);
        } else {
            if (arg0->unk520 == 6) {
                if (!(arg0->pos[0] < 1800.0f)) {
                    goto block_27;
                }
                goto block_30;
            }
block_27:
            if ((arg0->unk520 == 5) && !(arg0->pos[0] <= (f32)0xF3C)) {
block_30:
                F2_func_005D8CF0((u8 *) arg0);
            }
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    case 0xA:
        arg0->act[2] = temp_a1 + 1;
        if ((arg0->rot[1] >= 0) && (arg0->rot[1] < 0x8000)) {
            arg0->unk9A = (s16)((s32)(D_0023BF7C << 0xE) / 154);
            F2_func_005D9DB0(arg0, 8, 0.0f);
        } else {
            arg0->unk9A = (s16)((s32) -(D_0023BF7C << 0xE) / 154);
            F2_func_005D9DB0(arg0, 7, 0.0f);
        }
        func_0055C4E0(arg0);
        break;
    case 0xB:
        arg0->rot[1] += arg0->unk9A;
        if ((arg0->rot[1] < -0x7800) || (arg0->rot[1] >= 0x7801)) {
            arg0->act[2] = 0;
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005D6BB0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pull.time = 0x14;
        arg0->pull.step[0] /= (f32)arg0->pull.time;
        arg0->pull.step[1] /= (f32)arg0->pull.time;
        arg0->pull.step[2] /= (f32)arg0->pull.time;
        arg0->pull.turn = (s16)((s16)arg0->pull.turn / (s16)arg0->pull.time);
        F2_func_005D9DB0(arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pull.step), (const f32 *)((Vec3 *) arg0->pos));
        arg0->rot[1] += arg0->pull.turn;
        arg0->pull.time--;
        if (arg0->pull.time <= 0) {
            arg0->pos[0] = arg0->pull.pos[0];
            arg0->pos[1] = arg0->pull.pos[1];
            arg0->pos[2] = arg0->pull.pos[2];
            arg0->rot[1] = arg0->pull.rot;
            arg0->act[0] = arg0->pull.act[0];
            arg0->act[1] = arg0->pull.act[1];
            arg0->act[2] = arg0->pull.act[2];
            arg0->act[3] = arg0->pull.act[3];
            arg0->unkC = arg0->pull.unkC;
            arg0->unkE = arg0->pull.unkE;
        }
        break;
    }
}


void F2_func_005D6F60(Thing *arg0) {
    s32 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        F2_func_005D9DB0(arg0, 0x11, 0.0f);
        var_v0 = (s32)D_00306590.unk1A < 0x15;
        if (D_00306590.unk1A == 0x28) {
            if (D_00306590.unk1C != 0xC) {
                var_v0 = (s32)D_00306590.unk1A < 0x15;
                goto block_6;
            }
            func_005A9960(arg0, 0xCD, 1);
            return;
        }
block_6:
        if (var_v0 == 0) {
            if ((s32)D_00306590.unk1A < 0x18) {
                func_005A9960(arg0, 0xCD, 1);
                return;
            }
            func_005A9960(arg0, 0x2E, 1);
            return;
        }
        func_005A9960(arg0, 0x2E, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D8CF0((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D7060(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        if ((arg0->unk4 == 3) || (arg0->unk4 == 5)) {
            F2_func_005D9DB0(arg0, 0x13, 0.0f);
            func_005A9960(arg0, 0x31, 1);
            func_005A9960(arg0, 0x32, 1);
            return;
        }
        F2_func_005D9DB0(arg0, 0x12, 0.0f);
        func_005A9960(arg0, 0x2F, 1);
        func_005A9960(arg0, 0x30, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D8CF0((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D7170(Thing *arg0) {
    u8 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        F2_func_005D9DB0(arg0, 0xA, 0.0f);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x33, 1);
        func_005A9960(arg0, 0x34, 1);
        arg0->parts[0x27] = 0;
        func_001B79B0(arg0, 0x33, 0);
        arg0->unkE = (s16)(0x1E0 / (s32)D_0023BF7C);
        if ((arg0->unkB9A != 0) && (arg0->unk4 == 0)) {
            arg0->unkC = 0x28;
            arg0->unk9A = 0xB6;
            arg0->unkBA3 = 1;
            F2_func_005DA710((u8 *) arg0, (s32) &arg0->pushA.unk2[6]);
            func_00602A20(arg0->unkC44, (f32 *) &arg0->pushA.unk2[6], arg0->pos);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->act[2] += 1;
        } else if (arg0->parts[0x27] & 1) {
            arg0->parts[0x21] |= 1;
            F2_func_005D9860((u8 *) arg0, 1, 8);
        } else if ((s8)F2_func_005D9EA0((u8 *) arg0, 450.0f) != 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D9860((u8 *) arg0, 1, 8);
        }
        arg0->unkC--;
        if (arg0->unkC >= 0) {
            func_00602A20(arg0->unkC44, (f32 *) &arg0->pushA.unk2[6], arg0->pos);
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unk9A);
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    case 2:
        arg0->act[2] = temp_a2 + 1;
        arg0->parts[0x21] |= 1;
        F2_func_005D9DB0(arg0, 0xB, 0.0f);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0)) > 0) {
            F2_func_005D8CF0((u8 *) arg0);
        }
        break;
    }
}


void F2_func_005D7410(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0xA, 0.0f);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x33, 1);
        func_005A9960(arg0, 0x34, 1);
        func_001B79B0(arg0, 0x33, 0);
        break;
    case 1:
        if (((s8)F2_func_005D9EA0((u8 *) arg0, 450.0f) != 0) || !(arg0->pos[2] <= 4000.0f)) {
            arg0->parts[0x21] |= 1;
            func_005405F0(0x2C, 1, 0);
            F2_func_005D9860((u8 *) arg0, 1, 0xD);
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    }
}


void F2_func_005D77E0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        F2_func_005D9DB0(arg0, 0xE, 0.0f);
        func_005A9960(arg0, 0x35, 1);
        func_005A9960(arg0, 0x49, 1);
        arg0->parts[0x27] = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D8CF0((u8 *) arg0);
            return;
        }
        if (arg0->parts[0x27] & 1) {
            arg0->parts[0x21] |= 1;
            if (arg0->layers[0].unk0 < 60.0f) {
                F2_func_005D9860((u8 *) arg0, 1, 0xF);
                return;
            }
            F2_func_005D9860((u8 *) arg0, 1, 0x10);
        } else {
        }
        break;
    }
}


void F2_func_005D7DE0(u8 *arg0) {
    FIELD(arg0, s8, 0x32) = 0xFF;
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 0xCE7) = 0xFF;
        FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    }
    ((s16 (*)(u8 *)) F2_D_0071C470[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005D8CF0(u8 *arg0) {
    DrawObjFull *temp_a1;
    f32 temp_f1;
    s16 temp_v0;

    u8 temp_a0;

    temp_a1 = FIELD(arg0, DrawObjFull *, 0x24);
    if ((temp_a1 == NULL) || (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + ((FIELD(arg0, u8, 0xC42) * 0x14) + arg0)), s16, 0xC00) < 0xFA)) {
        F2_func_005D8C20(arg0);
        return;
    }
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    if ((FIELD(arg0, u8, 0xBFC) == 2) && (FIELD(arg0, f32, 0xBEC) < 600.0f)) {
        FIELD(arg0, u8, 8) = 1;
        FIELD(arg0, u8, 9) = 3;
        F2_func_005D98B0(arg0);
        FIELD(arg0, s8, 0xC54) = 1;
    } else {
        temp_a0 = FIELD(arg0, u8, 4);
        if (temp_a0 == 3) {
            if (D_0048AD94 & 0x40000000) {
                if (*D_0048AD9C & 0x08000000) {
                    goto block_10;
                }
                F2_func_005D9860(arg0, 1, 0xE);
                return;
            }
block_10:
            if ((D_0048AD94 & 0x80000000) && !(*D_0048AD9C & 0x10000000)) {
                F2_func_005D9860(arg0, 1, 0xE);
                return;
            }
            goto block_14;
        }
block_14:
        if (temp_a0 == 3) {
            if (!(temp_a1->unk38[1] < 30.0f)) {
                if (temp_a1->unk38[2] <= 1200.0f) {
                    if (func_005765B0((Thing *) arg0, temp_a1, 0x2AA8, FIELD(arg0, f32, 0xBD4)) != 0) {
                        temp_f1 = FIELD(arg0, f32, 0x38);
                        if (!(temp_f1 <= 1800.0f) && (temp_f1 < (f32)0xF3C) && ((temp_v0 = FIELD(arg0, s16, 0x92), ((temp_v0 < 0x7800) == 0)) || (temp_v0 < -0x77FF))) {
                            F2_func_005D9860(arg0, 2, 6);
                        } else {
                            goto block_24;
                        }
                    } else {
block_24:
                        F2_func_005D95D0(arg0);
                    }
                    return;
                }
                goto block_26;
            }
            goto block_27;
        }
block_26:
block_27:
        if ((s8)F2_func_005D8FC0((Thing *) arg0) == 0) {
            switch (FIELD(arg0, u8, 4)) {
            case 0:
                F2_func_005D93C0(arg0);
                break;
            case 4:
                F2_func_005D9440(arg0);
                break;
            case 2:
                F2_func_005D9490(arg0);
                break;
            case 3:
                F2_func_005D95D0(arg0);
                break;
            default:
                F2_func_005D97B0(arg0);
                break;
            }
        }
    }
}


void F2_func_005DA220(Thing *arg0, s32 arg1) {
    Vec3 v2;
    Vec3 v;
    s32 sp5C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f2;
    s32 var_s2;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (arg1 == 0) {
        arg0->unkC9D = 4;
        arg0->unkC39 = 0;
        arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)((u8 *)temp_s0 + 0x38), arg0->pos);
        if ((arg0->unkC9B != 0xFF) && (arg0->unkB9C != 1)) {
            func_00576690(arg0, 0x38);
        }
    } else {
        arg0->unkC9D--;
        if ((s8)(s64)arg0->unkC9D <= 0) {
            arg0->unkC9D = 4;
            var_s2 = 0;
            FIELD(&v2.x, f32, 0) = arg0->pos[0];
            FIELD(&v2.x, f32, 4) = (f32)arg0->pos[1];
            FIELD(&v2.x, f32, 8) = (f32)arg0->pos[2];
            FIELD(&v.x, f32, 0) = FIELD(temp_s0, f32, 0x38);
            FIELD(&v.x, f32, 4) = (f32)FIELD(temp_s0, f32, 0x3C);
            FIELD(&v.x, f32, 8) = (f32)FIELD(temp_s0, f32, 0x40);
            v2.y += 20.0f;
            v.y += 20.0f;
            if ((func_00549860(&v2.x, &v.x, 0x20FFFF, 0, sp5C) == 1) && (func_005E6370((u32)sp5C[0]) != 2)) {
                var_s2 = 1;
            }
            if (var_s2 != 0) {
                if (arg0->unkC39 != 0) {
                    arg0->unkC39 = 0;
                    arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)((u8 *)temp_s0 + 0x38), arg0->pos);
                    if (arg0->unkC9B != 0xFF) {
                        func_00576690(arg0, 0x38);
                        goto block_16;
                    }
                } else {
                    goto block_16;
                }
            } else {
                if (arg0->unkC39 == 0) {
                    arg0->unkC39 = 1;
                    arg0->unkC44[0] = FIELD(temp_s0, f32, 0x38);
                    arg0->unkC44[1] = FIELD(temp_s0, f32, 0x3C);
                } else {
                    arg0->unkC44[0] = FIELD(temp_s0, f32, 0x38);
                    arg0->unkC44[1] = FIELD(temp_s0, f32, 0x3C);
                }
                arg0->unkC44[2] = FIELD(temp_s0, f32, 0x40);
                goto block_16;
            }
        } else {
block_16:
            if (arg0->unkC39 == 0) {
                temp_f2 = arg0->unkC44[0] - arg0->pos[0];
                temp_f0 = arg0->unkC44[2] - arg0->pos[2];
                if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 200.0f) {
                    arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *)((u8 *)temp_s0 + 0x38), arg0->pos);
                    if ((arg0->unkC9B != 0xFF) && (arg0->unkB9C != 1)) {
                        func_00576690(arg0, 0x38);
                    }
                }
            }
        }
    }
}


f32 F2_func_005DA470(Thing *arg0, f32 *arg1, s32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f20;
    f32 temp_f2;

    f32 temp_f2_2;

    temp_f2 = FIELD(arg1, f32, 0) - arg0->pos[0];
    temp_f0_2 = FIELD(arg1, f32, 8) - arg0->pos[2];
    temp_f0 = func_00341860((temp_f2 * temp_f2) + (temp_f0_2 * temp_f0_2));
    temp_f20 = temp_f0;
    if (D_0023BED8 <= 0) {
        return temp_f0;
    }
    if (arg2 == 0) {
        arg0->unkC9A = -1;
        arg0->unkC9B = func_00602A20(arg0->unkC44, arg1, arg0->pos);
        if (arg0->unkC9B != 0xFF) {
            func_00576690(arg0, 0x38);
        }
    } else {
        if ((arg0->unkC9B != 0xFF) && ((u8)arg0->unkC9A != arg0->unkC9B)) {
            temp_f2_2 = arg0->unkC44[0] - arg0->pos[0];
            temp_f0_3 = arg0->unkC44[2] - arg0->pos[2];
            if (func_00341860((temp_f2_2 * temp_f2_2) + (temp_f0_3 * temp_f0_3)) < 100.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, arg1, arg0->pos);
                if (arg0->unkC9B != 0xFF) {
                    func_00576690(arg0, 0x38);
                }
            }
        } else {
            arg0->unkC44[0] = FIELD(arg1, f32, 0);
            arg0->unkC44[1] = FIELD(arg1, f32, 4);
            arg0->unkC44[2] = FIELD(arg1, f32, 8);
        }
        arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDA);
    }
    return temp_f20;
}


void F2_func_005DAAA0(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x65:
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        break;
    case 0xF0:
        func_00578DB0(0x1E, arg0, 2, 0, fparg0);
        func_00578DB0(0x60, arg0, 4, 0, fparg0);
        func_00578DB0(0x96, arg0, 0, 2, fparg0);
        break;
    case 0x132:
        func_00578DB0(8, arg0, 2, 0, fparg0);
        func_00578DB0(0x5E, arg0, 2, 0, fparg0);
        func_00578DB0(0xA8, arg0, 0, 2, fparg0);
        break;
    }
}


void func_005AF890(Thing *t, s32 a1) {
    u8 frame[0xE0];
    Vec3 v2;
    Vec3 v;
    Obj250L *temp_s1;
    Obj250L *temp_v0;
    f32 var_f0;
    f32 var_f20;
    f32 var_f21;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    u128 *var_a3;
    s32 temp_a3;
    s32 var_a2;
    s32 var_at;
    s32 var_s0;
    s32 var_s1;
    s8 var_a5;
    u32 temp_hi;
    u32 temp_hi_2;
    u32 temp_hi_3;
    u32 var_a0;
    u32 var_a1;
    u32 var_s5;
    u8 *var_a4;

    u8 *temp_a1;

    var_a4 = D_006D7E60;
    var_a3 = (u128 *)(frame + 0x90);
    var_a2 = 2;
    do {
        var_a2 -= 1;
        *var_a3 = FIELD(var_a4, u128, 0);
        var_a4 += 0x10;
        var_a3 = (u128 *)((u8 *)var_a3 + 0x10);
    } while (var_a2 > 0);
    var_a5 = -2;
    FIELD(var_a3, s64, 0) = (s64)FIELD(var_a4, s64, 0);
    FIELD(var_a3, f32, 8) = (f32)FIELD(var_a4, f32, 8);
    if (t != NULL) {
        if (t->type == 0) {
            var_a5 = 0xA;
            var_f21 = 1.0f;
            var_s0 = 8;
            goto block_8;
        }
        var_at = -2 < -1;
        if (t->type == 2) {
            var_a5 = F2_D_00719D70[t->kind];
            if (var_a5 >= 0) {
                temp_a3 = var_a5 * 8;
                var_f21 = FIELD(((var_a5 * 4) + (s32)frame), f32, 0x90);
                var_a5 = (s8)FIELD((F2_D_00719DC0 + temp_a3), s32, 0);
                var_s0 = FIELD(&F2_D_00719DC4[temp_a3], s32, 0);
            }
            goto block_8;
        }
    } else {
block_8:
        var_at = var_a5 < -1;
    }
    if (var_at == 0) {
        if (var_a5 == -1) {
            var_s0 = 3;
            var_f21 = 0.5f;
            var_f20 = 12.5f;
            FIELD(&v.x, f32, 0) = FIELD(a1, f32, 0);
            FIELD(&v.x, f32, 4) = (f32)FIELD(a1, f32, 4);
            FIELD(&v.x, f32, 8) = (f32)FIELD(a1, f32, 8);
        } else {
            var_f20 = 50.0f * var_f21;
            temp_a1 = FIELD(((var_a5 * 4) + (u8 *)t->model), u8 *, 0x820);
            FIELD(&v.x, f32, 0) = FIELD(temp_a1, f32, 0x30);
            FIELD(&v.x, f32, 4) = (f32)FIELD(temp_a1, f32, 0x34);
            FIELD(&v.x, f32, 8) = (f32)FIELD(temp_a1, f32, 0x38);
            if (t->unk142 == 0x40) {
                var_f0 = F2_D_0024924C;
                goto block_16;
            }
            if (t->unk142 != 0x37) {
                var_f0 = D_00239D14;
block_16:
                var_f21 *= var_f0;
            }
        }
        temp_s1 = func_00620DB0(NULL, &v.x, 0, 0x8F, 0, 0x1A193, func_00622660);
        func_006804C0(&v.x);
        if (temp_s1 != NULL) {
            temp_s1->unk23E = 0x24;
            temp_s1->unkEC = var_f20;
            temp_s1->unkB4[2] = var_f21;
            temp_s1->unkB4[1] = var_f21;
            temp_s1->unkB4[0] = var_f21;
            var_a1 = func_001ADEF0(1) & 0xFFFF;
            var_s1 = 0;
loop_39:
            if (var_s1 < var_s0) {
                temp_hi = var_a1 % 140;
                if ((s32)temp_hi >= 0) {
                    var_f2 = (f32)temp_hi;
                } else {
                    var_f2 = 2.0f * (f32)((temp_hi >> 1) | (temp_hi & 1));
                }
                v2.x = v.x + ((var_f2 - 70.0f) * var_f21);
                if (var_a1 == 0) {
                    var_a0 = 0xB0;
                } else {
                    var_a0 = (u32)(var_a1 * 0xB0) % 65363;
                }
                temp_hi_2 = var_a0 % 140;
                if ((s32)temp_hi_2 >= 0) {
                    var_f2_2 = (f32)temp_hi_2;
                } else {
                    var_f2_2 = 2.0f * (f32)((temp_hi_2 >> 1) | (temp_hi_2 & 1));
                }
                v2.y = v.y + ((var_f2_2 - 70.0f) * var_f21);
                if (var_a0 == 0) {
                    var_s5 = 0xB0;
                } else {
                    var_s5 = (u32)(var_a0 * 0xB0) % 65363;
                }
                temp_hi_3 = var_s5 % 140;
                if ((s32)temp_hi_3 >= 0) {
                    var_f2_3 = (f32)temp_hi_3;
                } else {
                    var_f2_3 = 2.0f * (f32)((temp_hi_3 >> 1) | (temp_hi_3 & 1));
                }
                v2.z = v.z + ((var_f2_3 - 70.0f) * var_f21);
                temp_v0 = func_00620DB0(NULL, &v2.x, 0, 0x90, -1, 0x1A193, func_00622D80);
                if (temp_v0 != NULL) {
                    if (var_s5 == 0) {
                        var_a1 = 0xB0;
                    } else {
                        var_a1 = (u32)(var_s5 * 0xB0) % 65363;
                    }
                    temp_v0->unkC = var_a1 & 0xF;
                    var_s1 += 1;
                    temp_v0->unk23E = 0x26;
                    temp_v0->rot[2] = (s16)var_a1;
                    temp_v0->unkEC = var_f20;
                    temp_v0->unkB4[2] = var_f21;
                    temp_v0->unkB4[1] = var_f21;
                    temp_v0->unkB4[0] = var_f21;
                    goto loop_39;
                }
            }
        }
    }
}


void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind) {
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    Obj250L *temp_v0_3;
    f32 temp_f0;
    f32 temp_f0_2;
    s32 var_at;

    s32 var_s4;

    if (t != NULL) {
        var_at = (u32)kind < 0xF;
        if (D_0048BF60.unkC6 & 1) {
            if (func_001AF500() == 1) {
                if (t->unk142 != 0xB) {
                    if (t->unk142 == 0xF) {
                        return;
                    }
                    goto block_6;
                }
            } else {
                goto block_6;
            }
        } else {
            goto block_7;
        }
    } else {
block_6:
        var_at = (u32)kind < 0xF;
block_7:
        if (var_at != 0) {
            switch (kind) {
            case 1:
                func_00620DA0(m, pos, 0, 0, -1, 0x1A193);
                return;
            case 2:
                temp_v0 = func_00620DB0(m, pos, 0, 0x66, 0, 0x1A193, func_00622660);
                if (temp_v0 != NULL) {
                    temp_v0->unk23E = 0x20;
                    temp_v0->unkEC = 15.0f;
                    return;
                }
                break;
            case 3:
                func_005AC7D0(m, pos, 0);
                return;
            case 4:
                func_00620DA0(m, pos, 0, 0x84, 0, 0x1A193);
                return;
            case 5:
            case 0xE:
                temp_v0_2 = func_00620DB0(m, pos, 0, ((kind == 5) ? 0x78 : 0x79) & 0xFFFF, 0, 0x1A193, func_00622660);
                if (temp_v0_2 != NULL) {
                    temp_f0 = D_00239D4C + ((f32)(func_001ADEF0(1) & 0xFFFF & 3) / 10.0f);
                    temp_v0_2->unkB4[2] = temp_f0;
                    temp_v0_2->unkB4[1] = temp_f0;
                    temp_v0_2->unkB4[0] = temp_f0;
                    temp_v0_2->unk23E = 4;
                    return;
                }
                break;
            case 6:
                if (t != NULL) {
                    func_005ACD50((u8 *) t, m, pos, (s32)t->unk142);
                    return;
                }
                break;
            case 7:
                func_005ADBA0(t);
                return;
            case 8:
                temp_v0_3 = func_00620DB0(m, pos, 0, 0x73, 0, 0x1A193, func_00622660);
                if (temp_v0_3 != NULL) {
                    temp_f0_2 = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 6) + 0xA) / 10.0f;
                    temp_v0_3->unkB4[2] = temp_f0_2;
                    temp_v0_3->unkB4[1] = temp_f0_2;
                    temp_v0_3->unkB4[0] = temp_f0_2;
                    temp_v0_3->unk23E = 0x24;
                    temp_v0_3->unkEC = 15.0f;
                    return;
                }
                break;
            case 0xD:
                func_00620DB0(m, pos, (s32)F2_D_0071F585, 0x45, 0, 0x1A193, func_006219B0);
                return;
            case 0xA:
                func_005AF890(t, (s32)pos);
                return;
            case 0xC:
                var_s4 = 3;
                if ((t->kind == 0x21) && (t->type == 2)) {
                    var_s4 = 2;
                }
                do {
                    v.x = (FIELD(pos, f32, 0) + (f32)(func_001ADEF0(1) & 0xFFFF & 0x1F)) - 16.0f;
                    v.y = (FIELD(pos, f32, 4) + (f32)(func_001ADEF0(1) & 0xFFFF & 0x1F)) - 16.0f;
                    v.z = (FIELD(pos, f32, 8) + (f32)(func_001ADEF0(1) & 0xFFFF & 0x1F)) - 16.0f;
                    func_00620DA0(m, &v.x, 0, 0, -1, 0x1A193);
                    var_s4 -= 1;
                } while (var_s4 != 0);
                return;
            case 0xB:
                func_00620DA0(m, pos, 0, 0x2A, -1, 0x1A193);
                break;
            }
        }
    }
}


void func_005AD890(Thing *t, s8 *wait) {
    Obj250L *temp_v0;
    s32 temp_s0;
    s32 var_v0;
    s8 temp_v1;
    s8 var_v1;
    u8 temp_s1;

    u8 temp_s2;

    temp_v1 = *wait;
    if (temp_v1 < 0) {
        switch (t->kind) {
        case 0:
            var_v0 = 0;
block_11:
            temp_s0 = var_v0 * 4;
            temp_s2 = FIELD((F2_D_00719C80 + temp_s0), u8, 0);
            temp_s1 = (FIELD((F2_D_00719C81 + temp_s0), u8, 0) + (func_001ADEF0(1) & 0xFFFF & 3)) & 0xFFFF;
            temp_v0 = func_00620DB0(NULL, (f32 *)(F2_D_00719BA0 + (temp_s1 * 0xC)), 0xFFFE, 0x69, 0, 0x1A593, func_00547A50);
            if (temp_v0 != NULL) {
                temp_v0->unk1 = 0;
                temp_v0->unk4 = temp_s1;
                temp_v0->unk12 = (s16)FIELD((F2_D_00719C82 + temp_s0), u8, 0);
                temp_v0->target = FIELD((t->model->unk820 + (temp_s2 * 4)), u8 *, 0);
                temp_v0->from = t;
                temp_v0->unk5 = temp_s2;
                temp_v0->rot[1] = F2_D_00719C60[temp_v0->unk4];
                temp_v0->owner = (DrawObjFull *) t;
            }
            var_v1 = FIELD((F2_D_00719C83 + temp_s0), u8, 0) + ((s32)(func_001ADEF0(1) & 0xFFFF) % 85);
            goto block_15;
        case 2:
            var_v0 = 1;
            goto block_11;
        case 0x16:
            var_v0 = 2;
            goto block_11;
        case 0x21:
            var_v0 = 3;
            goto block_11;
        }
    } else {
        var_v1 = temp_v1 - 1;
block_15:
        *wait = var_v1;
    }
}


void func_005D5BD0(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *F2_D_00249CB0;
    }
    ((s16 (*)(Thing *)) D_006DA900[t->act[1]])(t);
}


void func_005D6470(Thing *t) {
    u8 *temp_v1;

    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    temp_v1 = D_0071A075 + (t->set * 0x60);
    *temp_v1 |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *F2_D_00249CB0;
    }
    ((s16 (*)(Thing *, u8)) D_006DA910[t->act[1]])(t, t->set);
}


void func_005D6770(Thing *t) {
    u8 frame[0x40];
    DrawObjFull *temp_s0;
    f32 *temp_a0;
    f32 temp_f0;

    f32 var_f12;

    temp_s0 = t->unk11C;
    if (temp_s0 != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->unkBA5 = 1;
            t->rot[1] = func_00579590(t, (s8)temp_s0->kind);
            t->pos[1] = FIELD(FIELD(t->model, u8 *, 0x828), f32, 0x34);
            func_005D8D50(t, 0x1D, 0.0f);
            func_00340410((f32 *)(frame + 0x30), t->pos, temp_s0->unk38);
            FIELD(frame, s32, 0x34) = 0;
            temp_f0 = func_00191690((const f32 *)(frame + 0x30));
            if (temp_f0 != 0.0f) {
                func_003405D0(10.0f / temp_f0, (f32 *)(frame + 0x30), (const f32 *)(frame + 0x30));
            } else {
                FIELD(frame, f32, 0x38) = 0.0f;
                FIELD(frame, f32, 0x30) = 0.0f;
            }
            FIELD(t, f32, 0xD24) = (f32)FIELD((frame + 0x30), f32, 0);
            FIELD(t, f32, 0xD28) = (f32)FIELD((frame + 0x30), f32, 4);
            FIELD(t, f32, 0xD2C) = (f32)FIELD((frame + 0x30), f32, 8);
            var_f12 = t->pos[1] - t->unk170;
            if (var_f12 == 0.0f) {
                var_f12 = D_00239E14;
            }
            func_005DA160(t, var_f12, 0.0f);
            if (t->unkE <= 0) {
                t->act[2] += 1;
                func_005D8D50(t, 0x1E, 0.0f);
                return;
            }
            break;
        case 1:
            t->unkBA5 = 1;
            temp_a0 = t->pos;
            FIELD(t, f32, 0xD28) -= t->unkD0;
            func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) t->pushB.unk2));
            if ((s8)func_0055C030(t, 18.0f / (f32)t->unkE) > 0) {
                t->act[2] += 1;
                func_005D8D50(t, 0x1E, 0.0f);
                return;
            }
            break;
        case 2:
            if ((s8)func_0055C030(t, 1.0f) > 0) {
                t->pos[1] = t->unk170;
                func_005D85E0(t);
            }
            break;
        }
    }
}


void func_005D6B30(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *F2_D_00249CB0;
    }
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    ((s16 (*)(Thing *)) D_006DA930[t->act[1]])(t);
}


void func_005D7290(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->unk1A8 = *F2_D_00249CB0;
    }
    ((s16 (*)(Thing *)) D_006DA950[t->act[1]])(t);
}


void func_005D7640(Thing *t) {
    u8 frame[0x40];
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f12;

    u8 temp_a1;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    temp_a1 = t->act[2];
    switch (temp_a1) {
    case 0:
        t->act[2] = temp_a1 + 1;
        t->visible = 1;
        t->unk520 = -1;
        func_005D8D50(t, 0x10, 18.0f);
        t->hp = t->maxHp;
        func_00576690(t, 8);
        t->unkC2E = 0;
        FIELD((D_0071A075 + (t->set * 0x60)), s8, 0) = 0;
        FIELD(frame, u128, 0x30) = FIELD((u8 *)&F2_D_0071C660, u128, 0);
        t->unkC40 = FIELD((((t->unkBAC[6] & 3) * 4) + (s32)frame), f32, 0x30) / 400.0f;
        break;
    case 1:
        if ((s8)func_0055C030(t, 1.0f) > 0) {
            t->act[2] += 1;
        }
        break;
    case 2:
        t->act[2] = temp_a1 + 1;
        func_005D8D50(t, 0x11, 0.0f);
        if (t->unk174 != 0xFF) {
            var_f12 = t->pos[1] - t->unk170;
            if (var_f12 <= 0.0f) {
                var_f12 = D_00239E14;
            }
            func_005DA160(t, var_f12, 0.0f);
        } else {
            FIELD(t, f32, 0xD28) = 0.0f;
            t->unkD0 = 0.0f;
            t->unkE = 0xE;
        }
        if (t->unkE < 0xE) {
            t->unkE = 0xE;
        }
        break;
    case 3:
        temp_f20 = t->unk170;
        temp_f1 = FIELD(t, f32, 0xD28) - t->unkD0;
        FIELD(t, f32, 0xD28) = temp_f1;
        t->pos[1] += temp_f1;
        if ((s8)func_0055C030(t, 14.0f / (f32)t->unkE) > 0) {
            t->pos[1] = temp_f20;
            func_005D8650(t, 1, 4);
            t->unkC2B = 0;
            FIELD((D_0071A05A + (t->set * 0x60)), s8, 0) = 0;
            func_00576690(t, 0x32);
        }
        break;
    }
    if (t->unk174 != 0xFF) {
        if (t->pos[1] < t->unk170) {
            t->pos[1] = t->unk170;
            t->unkD0 = 0.0f;
            FIELD(t, s32, 0x4E8) = 0;
            FIELD(t, f32, 0xD28) = 0.0f;
            t->unkBA5 = 0;
        }
    }
}


void func_005ADB20(DrawObjFull *o) {
    F2_func_005B0640((u8 *)o, 0xA, 1.0f);
}


void func_005AE980(ItemObj *o, s32 k, s32 id) {
    u8 frame[0x60];

    Obj250L *temp_v0;

    temp_v0 = func_00620B70((s16)id);
    if (temp_v0 != NULL) {
        func_00621600(temp_v0, id & 0xFFFF, 0);
        temp_v0->unk0 = 1;
        temp_v0->unk1 = 0;
        temp_v0->update = func_0055F870;
        temp_v0->draw = D_00341EB0;
        temp_v0->kind = 0x1B;
        temp_v0->unk4 = (u8)k;
        temp_v0->unk30 = 0;
        func_0018F7C0(temp_v0->unk50.m[0]);
        func_00190F00(&temp_v0->unk50, (Mat44 *) o->mat);
        func_0018FAB0(temp_v0->unkD8, (Mat44 *) o->mat);
        func_001913A0((f32 *)(frame + 0x50), (const f32 *)(F2_D_00719D30 + (k * 0xC)), o->mat);
        func_003404F0((f32 *)((Vec3 *) temp_v0->unkD8), (const f32 *)((Vec3 *) temp_v0->unkD8), (const f32 *)((Vec3 *) (frame + 0x50)));
        temp_v0->mtx = &temp_v0->unk50;
        temp_v0->flags = 0x8193;
        temp_v0->unk1F4 = D_00363950;
        temp_v0->unk5 = (u8)FIELD(D_003967F8[o->index], u16, 0);
        if (((s32)temp_v0->unk5 > 0) && ((s32)temp_v0->unk5 < 5)) {
            temp_v0->from = &D_00476DD0[temp_v0->unk5 - 1];
            return;
        }
        temp_v0->from = NULL;
    }
}


void func_005AEA90(ItemObj *o, s32 a) {
    u8 frame[0xB0];
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *var_s1;
    f32 *var_a0;
    s16 var_s2;
    s32 var_v1;

    s8 var_s3;

    var_v1 = 0xC;
    var_a0 = &v.x;
    var_s1 = NULL;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    var_s2 = 0;
    if (o != NULL) {
        func_0018F7C0((f32 *)(frame + 0x60));
        switch (o->id) {
        case 0x72:
            v.y = D_00239CE8;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x27, 0, 0x1A193, func_00622F00);
            var_s3 = 0;
            var_s2 = 1;
            break;
        case 0x2B01:
            v.y = -1.0f;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0xFFFF, 0x7F, 0, 0x1A193, func_00622F00);
            var_s3 = 6;
            var_s2 = 1;
            if ((s8)(s64)a == 0) {
                var_s1->unk10 = var_s1->unkE;
                var_s1->unkE = 2;
            }
            break;
        case 0x1C:
            v.y = D_00239D00;
            v.z = D_00239D04;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x44, 0, 0x1A193, func_00622F00);
            var_s3 = 3;
            var_s2 = 0xE;
            break;
        case 0x1D:
            v.y = D_00239D08;
            v.z = 3.5f;
            temp_v0 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x40, 0, 0x1A193, func_00622F00);
            if (temp_v0 != NULL) {
                temp_v0->target = o;
                temp_v0->unk1FF = 4;
                temp_v0->unk234 = (s32)o->id;
                temp_v0->unk23C = 0x15;
            }
            v.y = D_00239D00;
            v.z = D_00239D04;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0x20, 0x3F, 0, 0x1A193, func_00622F00);
            var_s3 = 3;
            var_s2 = 0x4E;
            break;
        case 0x135:
            v.y = D_00239D00;
            v.z = D_00239D04;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x43, 0, 0x1A193, func_00622F00);
            var_s3 = 3;
            var_s2 = 0xE;
            break;
        case 0x75:
            v.x = D_00239D0C;
            v.y = D_00239D10;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x91, 0, 0x1A193, func_00622F00);
            var_s3 = 5;
            if (var_s1 != NULL) {
                var_s1->unkEC = 10.0f;
            }
            var_s2 = 0xA5;
            break;
        case 0x1E:
            v.x = -8.0f;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, 0, 0x91, 0, 0x1A193, func_00622F00);
            var_s3 = 7;
            if (var_s1 != NULL) {
                var_s1->unkEC = 10.0f;
            }
            var_s2 = 0xED;
            break;
        case 0xA1:
            var_s3 = 1;
            var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, (s32)F2_D_0071F599, 0x59, 0, 0x1A193, func_00622F00);
            var_s2 = 1;
            break;
        case 0x2CF7:
            if ((s8)(s64)a == 1) {
                var_s1 = func_00620DB0((f32 *)(frame + 0x60), &v.x, (s32)F2_D_0071F5A0, 0x60, 0, 0x1A193, func_00622F00);
                var_s3 = 1;
                if (var_s1 != NULL) {
                    var_s1->pos.y = 5.0f;
                }
                var_s2 = 1;
                break;
            }
            break;
        }
        if (var_s1 != NULL) {
            var_s1->kind = 0x1C;
            var_s1->target = o;
            var_s1->unk1FF = var_s3;
            var_s1->unk234 = (s32)o->id;
            var_s1->unk23C = var_s2;
        }
    }
}


void func_005B99B0(Obj250L *e) {
    u8 frame[0xF0];
    Vec3 v2;
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;
    f32 *temp_s6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 *temp_s2;
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v1_2;
    s32 var_v1_3;
    s64 temp_s6_2;
    s8 *var_v1;
    s8 temp_v1;
    s8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *temp_s4;

    u8 *var_s3;

    temp_s4 = e->target;
    temp_s2 = e->partIds;
    if ((FIELD(temp_s4, s8, 0) == 0) || (FIELD(temp_s4, s8, 1) == 0)) {
        func_00620530(e);
        return;
    }
    FIELD(frame, s32, 0xC0) = (s32)FIELD((F2_D_0071A7F1 + (e->unk4 * 2)), s8, 0);
    if (e->unk8[0] == 0) {
        if (!(*D_0048AEAA & 1)) {
            func_00620530(e);
            return;
        }
        var_a0 = 0;
        while (var_a0 < FIELD(frame, s32, 0xC0)) {
            FIELD(((u8 *)temp_s2 + var_a0), s8, 0x8F) = 1;
            var_a0 += 1;
        }
        e->unk8[0] = 1;
        goto block_10;
    }
block_10:
    FIELD(&v2.x, f32, 0) = FIELD(temp_s4, f32, 0x38);
    FIELD(&v2.x, f32, 4) = (f32)FIELD(temp_s4, f32, 0x3C);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(temp_s4, f32, 0x40);
    v2.y += 200.0f;
    temp_f21 = func_005E5B40(&v2.x, (frame + 0xEF), 0x81);
    if (FIELD(frame, u8, 0xEF) == 0x81) {
        var_s0 = 0;
        var_s3 = F2_D_0071A370 + (FIELD((F2_D_0071A7F0 + (e->unk4 * 2)), s8, 0) * 0x18);
        while (var_s0 < FIELD(frame, s32, 0xC0)) {
            temp_a2 = (u8 *)temp_s2 + var_s0;
            var_s1 = 0;
            temp_s6 = FIELD((FIELD(temp_s4, s32, 0x34) + (FIELD(var_s3, s32, 0) * 4)), f32 *, 0x820);
            FIELD(&v2.x, f32, 0) = FIELD(temp_s6, f32, 0x30);
            FIELD(&v2.x, f32, 4) = (f32)FIELD(temp_s6, f32, 0x34);
            FIELD(&v2.x, f32, 8) = (f32)FIELD(temp_s6, f32, 0x38);
            temp_v1 = FIELD(temp_a2, s8, 0x84);
            temp_f2 = temp_f21 + FIELD(var_s3, f32, 8);
            if (temp_v1 >= 0) {
                FIELD(temp_a2, s8, 0x84) = (s8)(temp_v1 - 1);
            }
            temp_f0 = v2.y;
            var_v1 = (s8 *)((u8 *)temp_a2 + 0x8F);
            if (!(temp_f0 < (temp_f21 + FIELD(var_s3, f32, 4)))) {
                if (temp_f0 <= temp_f2) {
                    var_s1 = 4;
                    if (FIELD(temp_a2, s8, 0x84) < 0) {
                        var_s1 = 4 | 1;
                    }
                }
                var_v1 = (s8 *)((u8 *)temp_a2 + 0x8F);
            }
            FIELD(frame, s8 *, 0xB0) = var_v1;
            temp_v1_2 = FIELD(temp_a2, s8, 0x8F);
            if (temp_v1_2 >= 0) {
                *FIELD(frame, s8 *, 0xB0) = temp_v1_2 - 1;
            }
            if (*FIELD(frame, s8 *, 0xB0) < 0) {
                temp_a0 = (u8 *)temp_s2 + (var_s0 * 0xC);
                temp_f1 = FIELD(temp_a0, f32, 4);
                if (!(temp_f1 <= temp_f2) || (v2.y <= temp_f2)) {
                    var_v1_2 = var_s1 & 4;
                    if (!(temp_f1 < temp_f2)) {
                        if (v2.y < temp_f2) {
                            goto block_26;
                        }
                        var_v1_2 = var_s1 & 4;
                        goto block_28;
                    }
block_28:
                    if (var_v1_2 != 0) {
                        temp_f2_2 = v2.x - FIELD(temp_a0, f32, 0);
                        temp_f0_2 = v2.z - FIELD(temp_a0, f32, 8);
                        if (!(func_00341860((temp_f2_2 * temp_f2_2) + (temp_f0_2 * temp_f0_2)) < 8.0f)) {
                            goto block_30;
                        }
                    }
                } else {
block_26:
block_30:
                    var_s1 |= 2;
                }
            }
            temp_a1 = (u8 *)temp_s2 + (var_s0 * 0xC);
            FIELD(temp_a1, f32, 0) = (f32)FIELD(&v2.x, f32, 0);
            FIELD(temp_a1, f32, 4) = (f32)FIELD(&v2.x, f32, 4);
            FIELD(temp_a1, f32, 8) = (f32)FIELD(&v2.x, f32, 8);
            if (var_s1 & 3) {
                v.x = v2.x;
                v.y = 3.0f + temp_f21;
                v.z = v2.z;
                if (e->unk4 == 1) {
                    func_001913A0(&v2.x, D_006D8580[var_s0], temp_s6);
                    v.x += v2.x;
                    v.z += v2.z;
                }
                temp_s6_2 = (s16)(func_001ADEF0(1));
                if (var_s1 & 1) {
                    temp_v0 = func_00620DB0(NULL, &v.x, (s32) *D_006DE4B6, 0x36, 0, 0x1A193, func_00622660);
                    var_v1_3 = var_s1 & 2;
                    if (temp_v0 != NULL) {
                        temp_v0->unkB4[0] = FIELD(var_s3, f32, 0xC);
                        temp_v0->unkB4[1] = FIELD(var_s3, f32, 0x10);
                        temp_v0->unkB4[2] = FIELD(var_s3, f32, 0x14);
                        temp_v0->rot[1] = (s16)temp_s6_2;
                        temp_v0->unk23E = 6;
                        func_005BA250(temp_v0);
                        FIELD(temp_a2, s8, 0x84) = 0xA;
                        goto block_38;
                    }
                } else {
block_38:
                    var_v1_3 = var_s1 & 2;
                }
                if (var_v1_3 != 0) {
                    temp_v0_2 = func_00620DB0(NULL, &v.x, (s32) *D_006DE4B3, 0x33, 0, 0x1A193, func_00622660);
                    if (temp_v0_2 != NULL) {
                        temp_v0_2->unkB4[0] = FIELD(var_s3, f32, 0xC);
                        temp_v0_2->unkB4[1] = FIELD(var_s3, f32, 0x10);
                        temp_v0_2->unkB4[2] = FIELD(var_s3, f32, 0x14);
                        temp_v0_2->unk23E = 4;
                        func_005BA250(temp_v0_2);
                        *FIELD(frame, s8 *, 0xB0) = 0xF;
                    }
                }
            }
            var_s3 = (u8 *)((u8 *)var_s3 + 0x18);
            var_s0 += 1;
        }
    }
}


static Obj250L *wound(s32 id, f32 *m, f32 *ofs, s16 ang) {
    u8 frame[0x30];
    Obj250L *temp_v0;
    f32 *var_a2;
    f32 *var_v1;
    s32 var_v0;

    void (*var_a6)(Obj250L *);

    var_a2 = ofs;
    var_v0 = 0xC;
    var_v1 = (f32 *)(frame + 0x20);
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s8, 0) = 0;
            var_v0 -= 1;
            var_v1 = (f32 *)((u8 *)var_v1 + 1);
        } while (var_v0 != 0);
    }
    if (var_a2 == NULL) {
        var_a2 = (f32 *)(frame + 0x20);
    }
    if (ang != 0) {
        var_a6 = func_00622D80;
    } else {
        var_a6 = func_00622660;
    }
    temp_v0 = func_00620DB0(m, var_a2, (s32)D_006DE480[id], (s16)id, 0, 0x1A193, var_a6);
    if (temp_v0 != NULL) {
        temp_v0->unkC = ang;
    }
    return temp_v0;
}

void func_005AFD60(s32 id, f32 *m, f32 *ofs, s16 ang) {
    wound(id, m, ofs, ang);
}

/* The same in a size. */
void F2_func_005B27F0(s32 id, f32 *m, f32 *ofs, s16 ang, f32 size) {
    Obj250L *p = wound(id, m, ofs, ang);

    if (p != NULL && size != 1.0f) {
        p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = size;
        p->unk23E = 4;
    }
}

/* The same in a size and a colour (rgb and how much of it). */
void F2_func_005B2850(s32 id, f32 *m, f32 *ofs, s16 ang, u8 *colour, f32 size) {
    Obj250L *p = wound(id, m, ofs, ang);
    f32 *c = (f32 *)colour;

    if (p == NULL) {
        return;
    }
    if (size != 1.0f) {
        p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = size;
        p->unk23E = 4;
    }
    if (c != NULL) {
        func_00621770(p, c[0], c[1], c[2]);
        if (c[3] != 1.0f) {
            p->unk23E |= 0x100;
            p->unkA8 = c[3];
        }
    }
}


void func_005B39C0(Thing *t) {
    u16 temp_a1;

    temp_a1 = t->unk54A | 4;
    t->unk54A = temp_a1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    ((s16 (*)(Thing *, u16)) F2_D_00249818[t->act[1]])(t, temp_a1);
}


s8 func_005B86A0(Thing *t) {
    u8 frame[0xB0];
    DrawObjFull *var_a3;
    f32 temp_f0;
    f32 var_f20;
    s32 var_s3;
    s64 temp_v1;
    s64 temp_v1_2;
    s64 var_s0;
    s64 var_s1;
    s64 var_v0_2;
    s64 var_v0_3;
    s64 var_v1;
    u8 *temp_s3;

    u8 *temp_s4;

    var_s3 = 0;
    var_s0 = -1;
    temp_s4 = t->target;
    var_f20 = (f32)0x2710;
    if (temp_s4 == NULL) {
        return 0;
    }
    if (FIELD(temp_s4, u8, 2) != 0) {
        return 0;
    }
    if ((s8)func_00579C60(t) == 0) {
        return 0;
    }
    if (func_00636E80((DrawObjFull *) temp_s4) & 0xFF) {
        return 0;
    }
    var_a3 = D_0023BDF4;
    while (var_a3 != NULL) {
        if ((var_a3 != (void *)t) && (var_a3->active != 0) && (var_a3->visible != 0) && (var_a3->kind == 0x37) && (var_a3->act[0] == 2) && (t->act[1] == 1) && ((var_a3->unkD10[0x10] - 1) == FIELD(temp_s4, u8, 3))) {
            var_s3 = (var_s3 | ((1 << var_a3->unkD10[0x11]) & 0xFF)) & 0xFF;
        }
        var_a3 = var_a3->next;
    }
    temp_v1 = (s16)((FIELD(temp_s4, s16, 0x92) - t->rot[1]));
    if (temp_v1 >= -0x4000) {
        var_v1 = 0;
        if (temp_v1 < 0x4001) {
            var_v1 = 3;
            if (FIELD(temp_s4, u8, 0x188) != 0) {
                var_v0_2 = 5;
            } else {
                var_v0_2 = 9;
            }
        } else {
            goto block_25;
        }
    } else {
        var_v1 = 0;
block_25:
        var_v0_2 = 2;
    }
    var_s1 = (s8)(var_v1);
loop_32:
    temp_v1_2 = (s8)(var_s1);
    if ((s8)var_v0_2 >= temp_v1_2) {
        var_v0_3 = var_s1 + 1;
        if (!(var_s3 & 0xFF & (1 << temp_v1_2))) {
            temp_s3 = D_006D8040 + (temp_v1_2 * 0x10);
            FIELD((frame + 0xA0), f32, 0) = FIELD(temp_s3, f32, 4);
            FIELD((frame + 0xA0), f32, 4) = (f32)FIELD(temp_s3, f32, 8);
            FIELD((frame + 0xA0), f32, 8) = (f32)FIELD(temp_s3, f32, 0xC);
            func_00191590((f32 *)(frame + 0xA0), (F2_D_0024928C * (f32)(u16)FIELD(temp_s4, s16, 0x92)) / 65536.0f);
            func_003404F0((f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)(FIELD((FIELD(temp_s4, s32, 0x34) + (FIELD(temp_s3, s32, 0) * 4)), s32, 0x820) + 0x30));
            temp_f0 = func_001916E0(t->pos, (const f32 *)(frame + 0xA0));
            if (!(var_f20 <= temp_f0)) {
                var_f20 = temp_f0;
                var_s0 = (s8)(var_s1);
            }
            var_v0_3 = var_s1 + 1;
        }
        var_s1 = (s8)(var_v0_3);
        goto loop_32;
    }
    if ((s8)var_s0 >= 0) {
        t->pushB.unk2[0] = FIELD(temp_s4, u8, 3) + 1;
        t->pushB.unk2[1] = (u8)var_s0;
        return 1;
    }
    return 0;
}


void func_005C5A90(DrawObjFull *o, s32 a) {
    s32 temp_s0;

    s64 temp_s2;

    if (o->type != 0) {
        return;
    }
    temp_s0 = a & 0xFF;
    switch (temp_s0) {
    case 0:
        if (o->kind != D_0048BF60.unk1D) {
            return;
        }
        F2_func_00631CE0(o);
    default:
block_10:
        if (o->unkC7C != 0) {
            func_00581560(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        if (o->unkBA4 & 0x02000000) {
            return;
        }
        o->unkBA4 |= 0x02000000;
        if ((o->unkC84[0] == 0) && (o->unkC88[0] == 0)) {
            return;
        }
        temp_s2 = (s8)(func_005859B0((s8)o->kind, o->unkC84, 4));
        if (o->unkB98 == 6) {
            func_005859B0((s8)o->kind, o->unkC88, 0x20);
        }
        if (o->isNpc != 0) {
            func_005810E0(o->unk108C, o->kind);
            func_005810E0(o->unk1090, o->kind);
            func_005810E0(o->unk1094, o->kind);
            func_005810E0(FIELD(o, u8, 0x10B6), o->kind);
            o->unk108C = 0;
            o->unk1090 = 0;
            o->unk1094 = 0;
            FIELD(o, u8, 0x10B6) = 0;
        }
        memset(o->unkC84, 0, 4);
        memset(o->unkC88, 0, 0x20);
        if (temp_s0 == 1) {
            return;
        }
        o->unkD92 |= 0x2000;
        break;
    case 1:
        if (o->kind == D_0048BF60.unk1D) {
            return;
        }
        goto block_10;
        break;
    }
}


s16 func_005C6480(u8 *c, DrawObjFull *p) {
    s64 var_v0;

    switch ((*c)) {
    default:
        var_v0 = 0;
        break;
    case 0:
        var_v0 = (s16)(func_005C6A40(c, p));
        break;
    case 1:
        var_v0 = (s16)(func_005C6AD0(c, p));
        break;
    case 2:
        var_v0 = (s16)(func_005C6CA0(c, p));
        break;
    case 3:
        var_v0 = (s16)(func_005C6CF0(c, p));
        break;
    case 4:
        var_v0 = (s16)(func_005C6DA0(c, p));
        break;
    case 5:
        var_v0 = (s16)(func_005C6E50(c, p));
        break;
    case 6:
        var_v0 = (s16)(F2_func_005CB690(c));
        break;
    case 7:
        var_v0 = (s16)(func_005C7090(c, p));
        break;
    case 8:
        var_v0 = (s16)(func_005C71A0(c, p));
        break;
    case 9:
        var_v0 = (s16)(func_005C7210(c, p));
        break;
    case 0xA:
        var_v0 = (s16)(func_005C7290(c, p));
        break;
    case 0xB:
        var_v0 = (s16)(func_005C7300(c, p));
        break;
    case 0xC:
        var_v0 = (s16)(func_005C7370(c, p));
        break;
    case 0xD:
        var_v0 = (s16)(func_005C7420(c, p));
        break;
    case 0xE:
        var_v0 = (s16)(func_005C74D0(c, p));
        break;
    case 0xF:
        var_v0 = (s16)(func_005C75B0(c, p));
        break;
    case 0x10:
        var_v0 = (s16)(func_005C7600(c, p));
        break;
    case 0x11:
        var_v0 = (s16)(func_005C7650(c, p));
        break;
    case 0x12:
        var_v0 = (s16)(func_005C77F0(c, p));
        break;
    case 0x13:
        var_v0 = (s16)(func_005C7980(c, p));
        break;
    case 0x14:
        var_v0 = (s16)(func_005C7A30(c, p));
        break;
    case 0x15:
        var_v0 = (s16)(func_005C7B50(c, p));
        break;
    case 0x16:
        var_v0 = (s16)(func_005C7CC0(c, p));
        break;
    case 0x17:
        var_v0 = (s16)(func_005C7E50(c, p));
        break;
    case 0x18:
        var_v0 = (s16)(func_005C7EF0(c, p));
        break;
    case 0x19:
        var_v0 = (s16)(F2_func_005CC800(c, (u8 *) p));
        break;
    case 0x1A:
        var_v0 = (s16)(func_005C7FB0(c, p));
        break;
    case 0x1B:
        var_v0 = (s16)(func_005C8040(c, p));
        break;
    case 0x1D:
        var_v0 = (s16)(func_005C80F0(c, p));
        break;
    case 0x1E:
        var_v0 = (s16)(func_005C8130(c, p));
        break;
    case 0x1F:
        var_v0 = (s16)(func_005C81E0(c, p));
        break;
    case 0x20:
        var_v0 = (s16)(func_005C8390(c, p));
        break;
    case 0x21:
        var_v0 = (s16)(func_005C8540(c));
        break;
    case 0x22:
        var_v0 = (s16)(func_005C8650(c, p));
        break;
    case 0x23:
        var_v0 = (s16)(func_005C8910(c, p));
        break;
    case 0x24:
        var_v0 = (s16)(func_005C8730(c, p));
        break;
    case 0x25:
        var_v0 = (s16)(func_005C89B0(c, p));
        break;
    case 0x26:
        var_v0 = (s16)(func_005C8820(c, p));
        break;
    case 0x27:
        var_v0 = (s16)(func_005C8CF0(c, p));
        break;
    case 0x28:
        var_v0 = (s16)(func_005C8DA0(c, p));
        break;
    case 0x29:
        var_v0 = (s16)(func_005C8E50(c, p));
        break;
    case 0x2A:
        var_v0 = (s16)(func_005C8F00(c, p));
        break;
    case 0x2B:
        var_v0 = (s16)(func_005C8FB0(c, p));
        break;
    case 0x2C:
        var_v0 = (s16)(func_005C9060(c, p));
        break;
    case 0x2E:
        var_v0 = (s16)(func_005C9210(c, p));
        break;
    case 0x2F:
        var_v0 = (s16)(func_005C9270(c, p));
        break;
    case 0x30:
        var_v0 = (s16)(F2_func_005CDB80());
        break;
    case 0x31:
        var_v0 = (s16)(F2_func_005CDB90(c));
        break;
    case 0x32:
        var_v0 = (s16)(F2_func_005CDC10(c));
        break;
    case 0x33:
        var_v0 = (s16)(F2_func_005CDC80(c));
        break;
    case 0x34:
        var_v0 = (s16)(F2_func_005CDCE0(c, (u8 *) p));
        break;
    case 0x35:
        var_v0 = (s16)(F2_func_005CDD50(c));
        break;
    case 0xFF:
        var_v0 = 1;
        break;
    }
    return (s16)(s16)var_v0;
}


void func_005CE2F0(void) {
    DrawObjFull *var_s1_2;
    DrawObjFull *var_s2;
    s32 var_s0;

    s32 var_s1;

    switch (D_0048BF60.step) {
    case 0:
        D_0048BF60.timer = 0;
        func_001AF240((s32)D_0048BF60.unk1D);
        func_001AC9F0();
        if ((s8)D_0048BF60.unk65 != 0) {
            D_0048BF60.step = 2;
            return;
        }
        func_001B80D0();
        func_001AD680(0, 0, 0xA);
        func_001AD680(0, 0, 0xA);
        func_001B9BA0(0x10, 0xFF000000);
        func_001AF620();
        D_0048BF60.step += 1;
        break;
    case 1:
        func_001AE8E0(0);
        if (func_001B9EB0() != 0) {
            func_001AE8E0(0);
            F2_func_00344C40();
            func_001AD190(0);
            F2_func_001ADB80(0);
            F2_func_001ADB80(1);
            func_001AC210();
            D_0048BF60.step += 1;
            return;
        }
        func_005CDE40();
        break;
    case 2:
        func_001AD190(0);
        F2_func_001ADB80(0);
        F2_func_001ADB80(1);
        func_001AC210();
        func_001B80D0();
        F2_func_0034C200();
        func_005BC140();
        if (D_0048BF60.unk28 == 0) {
            func_001B9BA0(0x10, 0xFF000000);
            D_0048BF60.step = 4;
            return;
        }
        func_001B2C90();
        D_0048BF60.step += 1;
        break;
    case 3:
        if (func_005BDA70() != 0) {
            func_001B9BA0(1, 0xFF000000);
            D_0048BF60.step += 1;
        }
        if (D_0035FFD0.kind != 1) {
            func_005BBF80();
            func_006897A0();
            func_0064A6E0();
            func_005BC020();
            func_00346900();
            func_00346990();
            func_005BC080();
            func_005A78C0();
            func_00541080();
            func_005437C0();
            func_006206C0();
            func_00543CA0();
            return;
        }
        break;
    case 4:
        if (D_0048BF60.unk29 != 0) {
            func_005BCBF0();
            D_0048BF60.unkA6 = 1;
            D_0048BF60.unkA7 = 0;
            D_00306590.unk1A = (u16)D_0035FFD0.room[0];
            func_005CE710(0xC);
            func_001B8F00();
            return;
        }
        if (D_0048BF60.unkA7 != 0) {
            func_005BCBF0();
            D_0048BF60.unkA6 = 1;
            D_0048BF60.unk29 = 1;
            D_00306590.unk1A = (u16)D_0035FFD0.room[0];
            func_005CE710(0xC);
            func_001B8F00();
            return;
        }
        F2_func_00344C40();
        func_001AE8E0(0);
        D_0048BF60.step += 1;
        break;
    case 5:
        func_0064FAD0();
        var_s1 = 0;
        var_s2 = D_00476DD0;
        do {
            func_005BB710(var_s1, var_s2);
            var_s1 += 1;
            var_s2 = (DrawObjFull *)((u8 *)var_s2 + 0x1100);
        } while (var_s1 < 8);
        func_001B0E90();
        func_005BAD50();
        func_005BCBF0();
        D_0048BF50[0] = 0;
        if ((s8)D_0048BF60.unk65 != 0) {
            D_0048BF60.unk65 = 0;
            func_005D2F00();
        } else {
            D_0048BF60.unk2B = 1;
        }
        if (D_0048BF60.unk37 == 0) {
            D_0048BF60.unk37 = 3;
        }
        func_005CE280();
        D_00306590.unk18 = 0;
        var_s1_2 = D_00476DD0;
        var_s0 = 0;
        do {
            func_001D6BA0(var_s1_2);
            var_s0 += 1;
            var_s1_2 = (DrawObjFull *)((u8 *)var_s1_2 + 0x1100);
        } while (var_s0 < 8);
        func_006383E0();
        func_006897A0();
        func_00346900();
        func_00346990();
        func_001B9C30(0x10, 0xFF000000);
        func_005CE710(2);
        func_00341AB0();
        func_001B2C90();
        func_005811A0();
        F2_func_0068B8E0();
        func_0064F8C0();
        break;
    }
}

#endif

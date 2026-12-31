#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "ctrl.h"
#include "effect.h"
#include "enemy.h"
#include "enemykind.h"
#include "f2names.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "message.h"
#include "model.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"

ItemInfo *func_00583E30(u8 i);
Npc *func_00651300(s32 id);
Obj250L *func_005B97D0(DrawObjFull *o, s32 kind, f32 *at);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
char *func_0010AA28(const char *s, s32 c);
char *func_005D1F70(s32 scen, s32 n);
char *strcat(char *d, const char *s);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern DrawObjFull *D_0023BDF4;
extern GameState *D_0023AAD0;
extern GameState *D_0023AAD4;
extern MsgWork *D_0023BE7C;
extern RoomObjModel D_0039A3D0;
extern Slot1468 D_0042A2C0[];
extern Slot1468 D_0047F4D0[];
extern Vec3 F2_D_0071A340;
extern Vec4f *D_0023AC00;
extern char *F2_D_00249AA8;
extern char *F2_D_00249AAC;
extern char D_0070A1E0[];
extern char D_0070A210[];
extern char D_0070A7D0[];
extern char D_0070E550[0x100];
extern f32 D_00239D30;
extern f32 D_00239E10;
extern f32 D_0023AAC0;
extern f32 D_006D8580[][3];
extern f32 D_006F4DC4[];
extern f32 F2_D_0024928C;
extern f32 F2_D_00249CA4;
extern s16 D_0023AAA0;
extern s16 D_0023AAA2;
extern s16 D_0023AAA4;
extern s16 D_0023AAA6;
extern s16 D_0023AAC4;
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 D_0023BDBC;
extern s16 D_003967F4[][0x1E];
extern s16 D_006D9C22;
extern s16 D_006D9C24;
extern s16 D_006D9C26;
extern s16 D_006D9C28;
extern s16 D_006D9C2A;
extern s16 D_006D9C2C;
extern s16 D_006D9C2E;
extern s16 F2_D_00249AAA;
extern s16 F2_D_003B31FC[];
extern s16 F2_D_0071BC00;
extern s16 F2_D_0071BC02;
extern s32 D_0023BD40;
extern s32 D_0023BD54;
extern s32 D_0023BD5C;
extern s32 D_0023BD60;
extern s32 D_0023BD64;
extern s32 D_0023BE98;
extern s32 D_0023BEA4;
extern s32 D_0023BED8;
extern s32 D_00389664;
extern s32 D_003AEF6C[];
extern s32 D_003AEF70[];
extern s32 D_0048AD94;
extern s32 D_006D80E0[];
extern s32 D_006D8100[];
extern s32 D_006D8A70[];
extern s32 F2_D_00249AB0;
extern s32 F2_D_00249CA0;
extern s32 F2_D_00249CA8;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_0071A350[];
extern s32 F2_D_0071C3E0[];
extern s32 F2_D_0071C400[];
extern s32 F2_D_0071C450[];
extern s32 F2_D_0071E3C8;
extern s32 F2_D_0071E3CC;
extern s8 **D_006D8EB0[];
extern s8 D_0048BF50[];
extern s8 D_0048C02A[];
extern s8 D_0070E650[0x80];
extern s8 F2_D_0024AF3C;
extern u16 D_002F88C0;
extern u16 D_00389688[];
extern u16 D_0038968A[];
extern u16 D_0038968C[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_00389692;
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AEAA[];
extern u16 D_0048C074[];
extern u16 F2_D_0038AE28;
extern u32 D_0023BE14;
extern u32 D_003064D0[];
extern u32 D_0048AD9C[];
extern u32 D_006D9520[];
extern u32 D_006D9524[];
extern u32 D_006D9528[];
extern u32 D_006D9530[];
extern u32 F2_D_0038ADD4[];
extern u8 *D_0023BD50;
extern u8 D_0023AAC6;
extern u8 D_0023BB28;
extern u8 D_0023BE28;
extern u8 D_0023BE29;
extern u8 D_0023BE30;
extern u8 D_0023BE31;
extern u8 D_002F88B0[0x30];
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_002F88B8;
extern u8 D_002F88BC;
extern u8 D_002F88D0[];
extern u8 D_002F88D1[];
extern u8 D_002FAF7D;
extern u8 D_00306647;
extern u8 D_00306659[];
extern u8 D_00389650[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_003896A5[];
extern u8 D_003896A6[];
extern u8 D_003896A7[];
extern u8 D_00389740[0x10];
extern u8 D_00389742;
extern u8 D_00389745;
extern u8 D_00389750[];
extern u8 D_003967D2[][0x3C];
extern u8 D_003967F8[][0x3C];
extern u8 D_003B9490[0x2090];
extern u8 D_003BB520[][0x824];
extern u8 D_003F3090[0xCC10];
extern u8 D_00469F10[0x6180];
extern u8 D_00475CF8[];
extern u8 D_00475CF9[];
extern u8 D_00476888[];
extern u8 D_00476890[];
extern u8 D_0048AE90[][3];
extern u8 D_0048AE91[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u8 D_0048BBE0[];
extern u8 D_0048C070[];
extern u8 D_0048C071;
extern u8 D_0048CD00[];
extern u8 D_0048CD01;
extern u8 D_0048CD04[];
extern u8 D_0048D990[];
extern u8 D_0048D991;
extern u8 D_0048D994[];
extern u8 D_004A8180[][0x1F44];
extern u8 D_004B9AF0[];
extern u8 D_004B9AF1;
extern u8 D_004B9AF4[];
extern u8 D_004BD990[0xA0];
extern u8 D_004BDA30[0x60];
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006D9580[];
extern u8 D_006D9688[];
extern u8 D_006D96A0[];
extern u8 D_006D9830[];
extern u8 D_006D983C[];
extern u8 D_006D9848[];
extern u8 D_006D9890[];
extern u8 D_006D989C[];
extern u8 D_006D98A8[];
extern u8 D_006D98F0[];
extern u8 D_006D98FC[];
extern u8 D_006D9950[];
extern u8 D_006D9A40[];
extern u8 D_006D9A90[];
extern u8 D_006D9AE0[];
extern u8 D_006D9B28[];
extern u8 D_006D9C20[];
extern u8 D_006D9C50[];
extern u8 D_006D9C80[];
extern u8 D_006D9CE0[];
extern u8 D_006D9D58[];
extern u8 D_006DA0B0[];
extern u8 D_006DA0BC[];
extern u8 D_006DA11C[];
extern u8 D_006DA29C[];
extern u8 D_006DA2A8[];
extern u8 D_006DA330[];
extern u8 D_006DE480[];
extern u8 D_006DE4B3[];
extern u8 D_006DE4B6[];
extern u8 D_006E5949[];
extern u8 D_006E6A90[];
extern u8 D_006E6A94[];
extern u8 D_006E6AA0[];
extern u8 D_0070AA30[];
extern u8 D_0070AA60[];
extern u8 D_0070AAC8[];
extern u8 D_0070AAD0[];
extern u8 D_0070AAE8[];
extern u8 D_0070AB88[];
extern u8 D_0070E4D0[0x14];
extern u8 D_0071A052[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_0024B0F8[];
extern u8 F2_D_0024B0F9;
extern u8 F2_D_0024B0FA;
extern u8 F2_D_0024B0FB;
extern u8 F2_D_0024B0FC[8];
extern u8 F2_D_00308072;
extern u8 F2_D_00308074;
extern u8 F2_D_00308075;
extern u8 F2_D_003463B0[];
extern u8 F2_D_0047B7F8[];
extern u8 F2_D_00491371;
extern u8 F2_D_0071A370[];
extern u8 F2_D_0071A7F0[];
extern u8 F2_D_0071A7F1[];
extern u8 F2_D_0071BFB0[];
extern u8 F2_D_0071BFF0[];
extern u8 F2_D_0071C020[];
extern u8 F2_D_0071C250[];
extern u8 F2_D_0071C280[];
extern u8 F2_D_0071C28C[];
extern u8 F2_D_0071C490[];
extern u8 F2_D_0071C4A0[];
extern u8 F2_D_0071C4B0[];
extern u8 F2_D_0071C4BC[];
extern u8 F2_D_00751F90[];
extern u8 F2_D_00752520[];
extern u8 F2_D_007525A8[];
extern u8 F2_D_007525B0[];
extern u8 F2_D_007525E0[];
extern u8 F2_D_007525E8[];
extern u8 F2_D_00752640[];
extern u8 F2_D_00752650[];
extern u8 F2_D_007526E0[];
extern u8 F2_D_00752700[];
extern u8 F2_D_00752720[];
extern u8 F2_D_007530B2[];
extern u8 F2_D_00755BA0[];
extern u8 F2_D_00760669[];
extern void *D_0023ABF8;
extern void *D_0023ABFC;
extern void *D_0023BD58;
extern void *D_0023BD70;
extern void *D_00360AE0[16][7];
extern void *D_003967EC[][15];
f32 func_00191B50(f32 y, f32 x);
f32 func_00636540(DrawObjFull *o);
s16 func_00579590(Thing *t, s8 who);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1240(DrawObjFull *o);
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
s32 F2_func_001AC0A0(void);
s32 F2_func_001ADB80(s32 arg0);
s32 F2_func_001B0CE0(void);
s32 F2_func_001B6150(char *s);
s32 F2_func_001B8E30(void);
s32 F2_func_001C2E20(void);
s32 F2_func_001CE640(void);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_005C8220(DrawObjFull *arg0, u8 *arg1);
s32 F2_func_005CB690(u8 *arg0);
s32 F2_func_005CC800(u8 *arg0, u8 *arg1);
s32 F2_func_005CDB80(void);
s32 F2_func_005CDB90(u8 *arg0);
s32 F2_func_005CDC10(u8 *arg0);
s32 F2_func_005CDC80(u8 *arg0);
s32 F2_func_005CDCE0(u8 *arg0, u8 *arg1);
s32 F2_func_005CDD50(u8 *arg0);
s32 F2_func_005D35A0(s32 arg0);
void F2_func_005D8C20(void *);
void F2_func_005D8CF0(void *);
s32 F2_func_005D8FC0(void *);
void F2_func_005D9860(void *, u8, u8);
void F2_func_005D98B0(void *);
s32 F2_func_005D99E0(void *);
void F2_func_005D9DB0(void *, s32, f32);
void F2_func_005D9E40(void *);
s32 F2_func_005D9EA0(void *arg0, f32 fparg0);
void F2_func_005DA220(void *, s32);
f32 F2_func_005DA470(void *, void *, s32);
void F2_func_005DA620(void *);
s32 F2_func_005DA710(void *, s32);
void F2_func_00688AE0(void);
void F2_func_0068B8E0(void);
void F2_func_006965E0(void);
s32 F2_func_006B4BC0(s32, void *);
s32 F2_func_006BA8B0(void);
void F2_func_006BAD50(void);
s16 F2_func_006BBCB0(void);
s32 F2_func_006BBD10(void);
s32 F2_func_007D4240(void);
s32 F2_func_007D6A40();
s32 func_00191F70(s32 handle);
s32 func_00193920(void *l);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001A96E0(const char *name, void *buf);
s32 func_001AAB10(void *s);
s32 func_001AB8E0(void);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
s32 func_001ADBA0(s32 n);
void func_001AECB0(void *);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B67A0(s16, void *);
s32 func_001B87F0(s32 n, s32 bgm, s32 c);
s32 func_001B9BA0(s16 frames, u32 color);
s32 func_001B9C30(s16 frames, u32 color);
s32 func_001B9EB0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001D04D0(s32 id);
s32 func_001D3500(u32 addr);
s32 func_00347340(DrawObjFull *o, s8 table, s32 index);
s32 func_0034A2F0(void);
void func_0034A970(void);
s32 func_0034B080(s32 x);
s32 func_0034CA70(void);
s32 func_005561A0(DrawObjFull *o, s32 slot);
s32 func_00579B30(Thing *t, DrawObjFull *o);
s32 func_00583550(u8 slot, f32 *pos, s16 *turn);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005B8ED0(Thing *t);
s32 func_005BC430(void);
s32 func_005BCEA0(s32 mode);
s32 func_005BD280(void *src, void *acc);
s32 func_005BD4C0(u8 *file, void *f);
s32 func_005BDA70(void);
s32 func_005C0C60(void);
s32 func_005C0F30(DrawObjFull *o, u8 what);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C1E20(DrawObjFull *o, u8 drop);
s32 func_005C2470(DrawObjFull *o, u8 *slot);
s32 func_005C2780(DrawObjFull *o, u8 *slot);
s32 func_005C3150(DrawObjFull *o, u8 *slot);
s32 func_005C3C70(DrawObjFull *o);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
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
s32 func_005CDB10(s32 unused);
s32 func_005CDFA0(void);
s32 func_005CDFB0(void);
s32 func_005CFB00(void);
s32 func_00620530(Obj250L *p);
s32 func_00636E80(DrawObjFull *o);
s32 func_0064FD50(s32 type, s32 id);
s32 func_00651EF0(void);
s32 func_006AC490(void);
s32 func_008243B0(void);
s32 func_008243F0(char *id, char *name);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_005CDEB0(s32 arg0, s32 arg1, s8 *arg2, s8 *arg3);
s8 *func_001C02F0(s32 arg0);
s8 *func_005C1150(u8 i);
s8 *func_005CD060(s8 a, s8 **lists);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_00583720(u8 slot);
s8 func_00584800(u8 i);
s8 func_005859B0(s8 who, u8 *list, s32 n);
s8 func_005B86A0(Thing *t);
s8 func_005B8940(Thing *t);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
s8 func_005CCF30(s8 from, s8 to, s8 **lists, s32 depth, s32 *found);
s8 func_0060EF10(void *t);
u16 func_005D1FF0(u16 id);
u32 F2_func_001D6FE0(s32 arg0);
u32 strlen(const char *s);
u8 func_0034A290(void);
u8 func_0034D0C0(DrawObjFull *o);
u8 func_0034D570(void);
u8 func_005B8050(Thing *t);
u8 func_005B8450(Thing *t);
u8 func_005C14C0(DrawObjFull *o, u16 id);
u8 func_005C1570(DrawObjFull *obj, u8 slot);
u8 func_005C2940(DrawObjFull *o, u8 *a, u8 *b);
void *func_001CFE20(s32 id, u32 addr);
void *func_005814A0(u8 slot);
void *memset(void *p, s32 c, u32 n);
void F2_func_001AC0D0(void);
void F2_func_001B1B40(void);
void F2_func_001B2B20(void);
void F2_func_001B82A0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001C6940(void);
void F2_func_001D8A50(s32 arg0);
void F2_func_001DAD60(u8 *arg0, u8 *arg2);
void F2_func_00344C40(void);
void F2_func_0034C200(void);
void F2_func_0034DBC0(s32 arg0);
void F2_func_0034F0B0(s32 arg0);
void F2_func_00351EF0(void);
void F2_func_005B29C0(void *arg0);
void F2_func_005C0800(void);
void F2_func_005C0810(void);
void F2_func_005C2DA0(void);
void F2_func_005C5600(void);
void F2_func_005C8A00(u8 *arg0);
void F2_func_005CED20(void);
void F2_func_005CED80(void);
void F2_func_005D0E40(void);
void F2_func_005D1AF0(void);
void F2_func_005D3440(void);
void F2_func_005D3CE0(void);
void F2_func_005D4540(Thing *arg0);
void F2_func_005D4860(Thing *arg0);
void F2_func_005D4E30(Thing *arg0);
void F2_func_005D4F40(Thing *arg0);
void F2_func_005D50A0(Thing *arg0);
void F2_func_005D5220(Thing *arg0);
void F2_func_005D52A0(Thing *arg0);
void F2_func_005D5340(Thing *arg0);
void F2_func_005D5510(Thing *arg0);
void F2_func_005D5590(Thing *arg0);
void F2_func_005D5770(Thing *arg0);
void F2_func_005D5890(Thing *arg0);
void F2_func_005D5920(Thing *arg0);
void F2_func_005D5DC0(Thing *arg0);
void F2_func_005D6060(Thing *arg0);
void F2_func_005D6240(Thing *arg0);
void F2_func_005D6320(Thing *arg0);
void F2_func_005D6450(Thing *arg0);
void F2_func_005D6720(Thing *arg0);
void F2_func_005D67B0(Thing *arg0);
void F2_func_005D6840(Thing *arg0);
void F2_func_005D6BB0(Thing *arg0);
void F2_func_005D6D30(u8 *arg0);
void F2_func_005D6DD0(Thing *arg0);
void F2_func_005D6F60(Thing *arg0);
void F2_func_005D7060(Thing *arg0);
void F2_func_005D7170(Thing *arg0);
void F2_func_005D7410(Thing *arg0);
void F2_func_005D7540(Thing *arg0);
void F2_func_005D77E0(Thing *arg0);
void F2_func_00631CE0(DrawObjFull *arg0);
void F2_func_007D4190(void);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018D730(void);
void func_0019ED40(void);
void func_001AB970(u16 scenario);
void func_001AC210(void);
void func_001AC9F0(void);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC30(s32 n);
void func_001ADD90(s32 n);
void func_001AE290(void);
void func_001AE310(s32 keep);
void func_001AE430(s32 a, s32 b);
void func_001AE4C0(void);
void func_001AE600(void);
void func_001AE6D0(void);
void func_001AE7E0(void);
void func_001AE7F0(void);
void func_001AE810(u16 *src, u16 *dst);
void func_001AE8E0(s32 i);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001AEDC0(s32 a);
void func_001AEE30(void);
void func_001AEEA0(void);
void func_001AEF80(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001AF190(void);
void func_001AF240(s32 player);
void func_001AF620(void);
void func_001AFBB0(void);
void func_001AFC60(DrawObjFull *p);
void func_001B0090(void);
void func_001B0160(void);
void func_001B0230(void);
void func_001B02B0(void);
void func_001B0450(Slot1468 *m);
void func_001B0540(Slot1468 *m);
void func_001B0730(Slot1468 *m);
void func_001B0C50(u16 *anims);
void func_001B0C60(u8 *set);
void func_001B0E90(void);
void func_001B11F0(void);
void func_001B1360(void);
void func_001B13D0(void);
void func_001B1910(s32 count);
void func_001B1BF0(u8 *buf);
void func_001B1C90(void);
void func_001B1D60(void);
void func_001B2C90(void);
void func_001B2CC0(void);
void func_001B2D00(void);
void func_001B3960(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6820(void);
void func_001B6920(void);
void func_001B69A0(void);
void func_001B6E80(s32 id, s32 bank);
void func_001B6EA0(void);
void func_001B6ED0(void);
void func_001B6EF0(s32 id);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001B7FE0(void);
void func_001B80D0(void);
void func_001B8AC0(s32 player, s32 kind);
void func_001B8F00(void);
void func_001B9E90(void);
void func_001BA0B0(s32 frames, s32 out);
void func_001BA0F0(u32 color);
void func_001BA180(void);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001C0940(s32 mode, s32 kind);
void func_001CFC50(void);
void func_001D0300(s32 first, s32 n);
void func_001D03A0(s32 i);
void func_001D0440(s32 base);
void func_001D2DC0(void);
void func_001D33D0(void);
void func_001D3D30(u8 room);
void func_001D41F0(void);
void func_001D4C40(void);
void func_001D5200(void);
void func_001D5600(u16 room);
void func_001D6960(void);
void func_001D6BA0(DrawObjFull *obj);
void func_001D6C30(DrawObjFull *obj);
void func_001D6CF0(void);
void func_001D6FC0(void);
void func_001D7090(void);
void func_001D7150(void);
void func_001D7260(s32 mode);
void func_001D76A0(void);
void func_001D7720(void);
void func_001D7B10(void);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003419C0(void);
void func_00341AB0(void);
void func_00341B20(void);
void func_00345480(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void func_00347580(void);
void func_003478F0(void);
void func_00349B40(void);
void func_00349D00(s32 arg0);
void func_00349DE0(void);
void func_00349E20(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0034CE90(u8 *p);
void func_0034E9E0(void);
void func_0034EBC0(void);
void func_0034F050(void);
void func_00541080(void);
void func_00543580(void);
void func_005437C0(void);
void func_00543C80(void);
void func_00543CA0(void);
void func_00543D00(void);
void func_00546E30(void);
void func_00551DB0(void);
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item);
void func_00560400(s32 unused, void **out, s32 n);
void func_00560880(void);
void func_00561570(void);
void func_00561870(void);
void func_00565790(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_00565820(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00574B40(void);
void func_00579A40(Thing *t, void *target);
void func_005810E0(u8 i, u8 who);
void func_005811A0(void);
void func_00581560(u8 i);
void func_00588A80(void);
void func_00590400(void);
void func_005908A0(void);
void func_00590B60(void);
void func_005A74C0(void);
void func_005A78C0(void);
void func_005A9740(void);
void func_005A9C70(void);
void func_005AE7A0(Thing *t);
void func_005B4C60(Thing *t);
void func_005B4DD0(Thing *t);
void func_005B5010(Thing *t);
void func_005B5420(Thing *arg0);
void func_005B5520(Thing *arg0);
void func_005B6430(Thing *arg0);
void func_005B64E0(Thing *arg0);
void func_005B6820(Thing *t);
void func_005B7730(Thing *t);
void func_005B7940(Thing *t);
void func_005B7AF0(Thing *t);
void func_005B7B70(Thing *t);
void func_005B7D60(Thing *t, u8 act, u8 kind);
void func_005B7DB0(Thing *t);
void func_005B7E40(Thing *t);
void func_005B81D0(Thing *t);
void func_005B8390(Thing *t, s32 motion, f32 start);
void func_005B83F0(Thing *t);
void func_005B85F0(Thing *t, f32 drop, f32 up);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B9110(Obj250L *p);
void func_005B9130(Obj250L *p);
void func_005B9250(Obj250L *p);
void func_005B99B0(Obj250L *e);
void func_005BA250(Obj250L *p);
void func_005BA2B0(void);
void func_005BA390(void);
void func_005BA5A0(void);
void func_005BA6D0(void);
void func_005BA730(GameState *g);
void func_005BA750(void);
void func_005BA7D0(void);
void func_005BA810(void);
void func_005BA9D0(void);
void func_005BAB70(void);
void func_005BAC20(void);
void func_005BAD50(void);
void func_005BAED0(void);
void func_005BAFB0(s32 keep);
void func_005BB0C0(s32 keep);
void func_005BB580(s32 kind);
void func_005BB5A0(s32 slot, DrawObjFull *obj);
void func_005BB710(s32 slot, DrawObjFull *obj);
void func_005BB840(void);
void func_005BB880(DrawObjFull *o, f32 speed);
void func_005BBF30(void);
void func_005BBF80(void);
void func_005BC020(void);
void func_005BC080(void);
void func_005BC140(void);
void func_005BC690(void);
void func_005BC7D0(void);
void func_005BCBF0(void);
void func_005BD690(void);
void func_005BDC20(void);
void func_005BDC80(void);
void func_005BF480(void);
void func_005BF6E0(s16 unused);
void func_005C05B0(void);
void func_005C0CF0(u8 player, u16 *m);
void func_005C0E10(void);
void func_005C15E0(DrawObjFull *p);
void func_005C3950(DrawObjFull *o, s32 a);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005C5E20(DrawObjFull *o, u8 from, u8 slot);
void func_005C5FB0(DrawObjFull *o, u8 slot);
void func_005CD5E0(void);
void func_005CD660(void);
void func_005CD790(void);
void func_005CD7F0(void);
void func_005CD880(void);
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
void func_005CFA30(void);
void func_005D0370(void);
void func_005D0D10(void);
void func_005D15C0(void);
void func_005D1940(void);
void func_005D1B20(void *p, s32 n, u32 color, s32 add);
void func_005D2050(void);
void func_005D20E0(u16 n);
void func_005D2170(void);
void func_005D21E0(void);
void func_005D2240(void);
void func_005D2270(void);
void func_005D2390(void);
void func_005D25D0(void);
void func_005D2A90(void);
void func_005D2F00(void);
void func_005D3010(void);
void func_00601F60(void);
void func_006200C0(void);
void func_006201F0(u8 list);
void func_006206C0(void);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_006215A0(f32 *v, s32 a);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00622660(Obj250L *p);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_00635920(DrawObjFull *o);
void func_006383E0(void);
void func_00638850(void);
void func_00638BE0(void);
void func_00639180(void);
void func_00639800(void);
void func_0064A670(void);
void func_0064A6E0(void);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0064EE90(void);
void func_0064F600(void);
void func_0064F8C0(void);
void func_0064FAD0(void);
void func_00650050(void);
void func_006500B0(s32 a);
void func_00651040(void);
void func_00651340(void);
void func_00651660(void);
void func_00651DF0(void);
void func_00651E10(u8 i);
void func_0065A960(void);
void func_0065A9A0(void);
void func_006631B0(void);
void func_0067B2C0(void);
void func_0067B520(void);
void func_0067ED70(void);
void func_00681820(s8 i);
void func_00685280(void);
void func_00685470(void);
void func_00687E90(void);
void func_00688640(void);
void func_006897A0(void);
void func_006A3B60(void);
void func_006A4D10(void);
void func_006A4D90(void);
void func_006AB120(void);
void func_006AB300(s32 room);
void func_006AB4E0(s32 which);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC300(void);
void func_006AC510(void);
void func_006AC8A0(void);
void func_006AE420(s32 mode, u8 player);
void func_006AE930(void);
void func_006B9420(void);
void func_006B99B0(DrawObjFull *o);
void func_006B9A00(void);
void func_00824490(s32 num);
void func_008244F0(s32 a);
void func_00825DF0(void);





void F2_func_005C0800(void) {
    func_001AD1E0(0);
}


void F2_func_005C0810(void) {
    func_001ADD90(0);
}


void F2_func_005C5600(void) {
    u8 frame[0x90];

    s32 temp_v0;

    if (func_001AF4D0() == 0) {
        sprintf((char *)(frame + 0x10), (const char *)F2_D_00751F90, D_0035FFD0.a, D_0035FFD0.b);
        temp_v0 = F2_func_006B4BC0(D_0035FFD0.kind, (frame + 0x10));
        if (temp_v0 >= 0) {
            D_0048BF60.skip = (u8)(s8)F2_D_00755BA0[temp_v0];
        }
    }
}


s32 F2_func_005C8220(DrawObjFull *arg0, u8 *arg1) {
    s32 temp_a0;

    if (func_005C0F30(arg0, 7) != 0) {
        return 1;
    }
    if (*D_003967D6[*arg1] == 0x2CF4) {
        temp_a0 = arg0->unk1E2 + 0x40;
        if (!((1 << (temp_a0 & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4)), s32, 0))) {
            return 1;
        }
        return func_005C2470(arg0, arg1);
    }
    return func_005C2470(arg0, arg1);
}


void F2_func_005C8A00(u8 *arg0) {
}


s32 F2_func_005CB690(u8 *arg0) {
    DrawObjFull *temp_a1;
    s32 var_a1;
    s32 var_a5;
    s32 var_v0;

    s32 var_v1;

    var_v0 = 0;
    var_a5 = 0;
    var_a1 = 0 & 0xFF;
    do {
        temp_a1 = (DrawObjFull *)&D_00476DD0[var_a1];
        var_v1 = var_a5 + 1;
        if (temp_a1->active != 0) {
            if ((temp_a1->visible != 0) && (D_0048BF60.unk1D != temp_a1->kind) && (temp_a1->unk1E2 == D_00476DD0[D_0048BF60.unk1D].unk1E2)) {
                var_v0 = (var_v0 + 1) & 0xFF;
            }
            var_v1 = var_a5 + 1;
        }
        var_a5 = var_v1 & 0xFF;
        var_a1 = var_a5 & 0xFF;
    } while (var_a5 < 8);
    switch (FIELD(arg0, u8, 1)) {
    case 0:
        return (var_v0 & 0xFF) == FIELD(arg0, s32, 4);
    case 1:
        return (var_v0 & 0xFF) != FIELD(arg0, s32, 4);
    case 2:
        return (var_v0 & 0xFF) < FIELD(arg0, s32, 4);
    case 3:
        return FIELD(arg0, s32, 4) < (var_v0 & 0xFF);
    case 4:
        return FIELD(arg0, s32, 4) >= (var_v0 & 0xFF);
    case 5:
        return (var_v0 & 0xFF) >= FIELD(arg0, s32, 4);
    default:
        return 0;
    }
}


s32 F2_func_005CC800(u8 *arg0, u8 *arg1) {
    if (FIELD(arg0, s32, 4) != 0) {
        return FIELD(arg0, u16, 2) == FIELD(arg1, u8, 0x54B);
    }
    return FIELD(arg0, u16, 2) != FIELD(arg1, u8, 0x54B);
}


s32 F2_func_005CDB80(void) {
    return 0;
}


s32 F2_func_005CDB90(u8 *arg0) {
    DrawObjFull *var_a2;

    s32 var_a1;

    var_a2 = (DrawObjFull *)D_0023BDF4;
    var_a1 = 0;
    while (var_a2 != NULL) {
        if ((var_a2->active != 0) && (var_a2->visible != 0) && !(FIELD(var_a2, s32, 0xCB0) & 1) && (var_a2->kind == FIELD(arg0, s32, 4))) {
            var_a1 = 1;
        }
        var_a2 = (DrawObjFull *)var_a2->next;
    }
    if (FIELD(arg0, u8, 1) == 0) {
        return var_a1 != 0;
    }
    return var_a1 == 0;
}


s32 F2_func_005CDC10(u8 *arg0) {
    u32 temp_v0;

    temp_v0 = F2_func_006BBD10();
    if (temp_v0 != -1) {
        if (FIELD(arg0, u8, 1) == 0) {
            return ((temp_v0 >> 0x10) & 0xFFFF) == FIELD(arg0, s32, 4);
        }
        return ((temp_v0 >> 0x10) & 0xFFFF) != FIELD(arg0, s32, 4);
    }
    return 0;
}


s32 F2_func_005CDC80(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = F2_func_006BBCB0();
    if (temp_v0 >= 0) {
        if (FIELD(arg0, u8, 1) == 0) {
            return temp_v0 == FIELD(arg0, s32, 4);
        }
        return temp_v0 != FIELD(arg0, s32, 4);
    }
    return 0;
}


s32 F2_func_005CDCE0(u8 *arg0, u8 *arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((u16) *F2_D_003B31FC != 0) {
        if ((FIELD(arg1, u8, 2) == 0) && (FIELD(arg1, u8, 0xBB4) != 0)) {
            return 0;
        }
        if (FIELD(arg0, u8, 1) == 0) {
            return ((u16) *F2_D_003B31FC & 0xFFFF) == FIELD(arg0, s32, 4);
        }
        var_v0 = ((u16) *F2_D_003B31FC & 0xFFFF) != FIELD(arg0, s32, 4);

        return var_v0;
    }
    return var_v0;
}


s32 F2_func_005CDD50(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = F2_func_006BBD10();
    if (temp_v0 != -1) {
        if (FIELD(arg0, u8, 1) == 0) {
            return (temp_v0 & 0xFFFF) == FIELD(arg0, s32, 4);
        }
        return (temp_v0 & 0xFFFF) != FIELD(arg0, s32, 4);
    }
    return 0;
}


s32 F2_func_005CDEB0(s32 arg0, s32 arg1, s8 *arg2, s8 *arg3) {
    s32 sp8C[0x10];         /* (what is known: its address is handed on) */
    s64 temp_s0;
    s64 temp_s0_2;
    s64 temp_s1;
    s8 **temp_s2;
    s8 *var_v0;
    s8 *var_v0_2;
    s8 temp_a0;

    s8 temp_a0_2;

    temp_s0_2 = (s8)(arg1);
    temp_s1 = (s8)(arg0);
    temp_s2 = D_006D8EB0[D_00306590.unk1A];
    sp8C[0] = 0;
    if (temp_s1 == temp_s0_2) {
        return -1;
    }
    var_v0 = func_005CD060((s8)arg0, temp_s2);
    if (var_v0 != NULL) {
loop_7:
        temp_a0 = FIELD(var_v0, s8, 0);
        if (temp_a0 == -1) {
            goto block_9;
        }
        if (temp_s0_2 == temp_a0) {
            *arg2 = FIELD(var_v0, s8, 2);
            *arg3 = FIELD(var_v0, s8, 1);
            return arg1;
        }
        var_v0 += 3;
        goto loop_7;
    }
block_9:
    temp_s0 = (s8)(func_005CCF30((s8)arg0, (s8)arg1, temp_s2, 0, sp8C));
    *arg2 = sp8C[0] - 1;
    var_v0_2 = func_005CD060((s8)temp_s0, D_006D8EB0[D_00306590.unk1A]);
    if (var_v0_2 != NULL) {
loop_15:
        temp_a0_2 = FIELD(var_v0_2, s8, 0);
        if (temp_a0_2 == -1) {
            return -1;
        }
        if ((temp_a0_2 == temp_s1) && (FIELD(var_v0_2, s8, 2) == *arg2)) {
            *arg3 = FIELD(var_v0_2, s8, 1);
            return temp_s0;
        }
        var_v0_2 += 3;
        goto loop_15;
    }
    return -1;
}


void F2_func_005CED20(void) {
    if ((func_001AF500() != 1) && (D_0048BF60.unkC4 == 0) && (F2_func_001B0CE0() == 0)) {
        D_0048BF60.unkC4 ^= 1;
    }
}


void F2_func_005CED80(void) {
    if ((func_001AF500() != 1) && (D_0023BB98 == 0)) {
        if (D_0048BF60.unkC7[0] == 1) {
            D_0048BF60.unkC4 = 1;
            return;
        }
        if (func_005CDB10(1) == 0) {
            if (*D_003064D0 & 0x4000) {
                if (D_0048BF60.unkC4 != 0) {
                    func_006AE930();
                }
                D_0048BF60.unkC4 ^= 1;
                return;
            }
            F2_func_005CED20();
            return;
        }
        if (D_0048BF60.unkC4 != 0) {
            func_006AE930();
        }
        D_0048BF60.unkC4 = 0;
    }
}


void F2_func_005D0E40(void) {
    u8 frame[0x170];
    s32 *var_s1;
    s32 *var_s5;
    s32 temp_s0;
    s32 temp_s3;
    s32 var_s4;
    u16 *temp_a0;
    u16 *temp_s2;

    func_001D0440(0x2600);
    temp_s3 = D_00306590.unk4C;
    temp_s2 = (u16 *)(temp_s3 + 0x100000);
    strcpy((char *)(frame + 0x70), (const char *)F2_D_00752520);
    if (func_001CFBB0((const char *)(frame + 0x70), (u8 *) temp_s3, 1, 0) != 0) {
        var_s1 = (s32 *)(temp_s3 + 8);
        temp_s0 = FIELD(temp_s3, s32, 4);
        var_s4 = 0;
        var_s5 = (s32 *)(D_0023BEA4 + 0xC);
        while (var_s4 < temp_s0) {
            temp_a0 = (u16 *)(temp_s3 + *var_s1);
            var_s1 = (s32 *)((u8 *)var_s1 + 8);
            func_001AE810(temp_a0, temp_s2);
            func_001CFE20(var_s4 + 0x2600, (u32) temp_s2);
            *var_s5 = func_001D04D0(var_s4 + 0x2600);
            var_s4 += 1;
            var_s5 = (s32 *)((u8 *)var_s5 + 4);
        }
        func_006AB120();
        func_006AB4E0(-1);
    }
}


void F2_func_005D1AF0(void) {
    if (D_0023BEA4 != 0) {
        switch (FIELD(D_0023BEA4, u8, 0)) {
        case 1:
            switch (FIELD(D_0023BEA4, u8, 1)) {
            case 0:
                func_005D0D10();
                return;
            case 1:
                func_005D15C0();
                return;
            case 2:
                func_005D1940();
                return;
            }
            break;
        case 2:
            F2_func_005D3440();
            break;
        }
    }
}


void F2_func_005D3440(void) {
    u8 frame[0x130];
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 temp_a0;

    func_001AE9C0(0x6C, 0U);
    func_005D1B20(D_006D98A8, 1, 0x30000060U, 0);
    func_005D1B20(F2_D_0071C280, 1, -1U, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0U);
    func_005D1B20(D_006D98A8, 1, 0U, 0);
    func_005D1B20(F2_D_0071C28C, 0x15, -1U, 0);
    func_001B4340(-2);
    func_001B4380(0x80808080U);
    func_001B4300(0x14);
    func_001B4370(0);
    var_s1 = 0x90;
    var_s0 = F2_func_005D35A0(FIELD(D_0023BEA4, s32, 0x214));
    var_a1 = 0;
loop_7:
    temp_a0 = FIELD(var_s0, s8, 0);
    if (temp_a0 != 0) {
        if (temp_a0 == 0xA) {
            FIELD((var_a1 + (s32)frame), s8, 0x30) = 0;
            temp_v0 = 0x280 - (strlen((const char *)(frame + 0x30)) * 0xA);
            var_a0 = temp_v0 >> 1;
            if (temp_v0 < 0) {
                var_a0 = (s32) (temp_v0 + 1) >> 1;
            }
            func_001B4320(var_a0, var_s1);
            func_001B43C0((u8 *) (frame + 0x30));
            var_s1 += 0x18;
            var_a1 = 0;
        } else {
            FIELD((var_a1 + (s32)frame), s8, 0x30) = temp_a0;
            var_a1 += 1;
        }
        var_s0 += 1;
        goto loop_7;
    }
}


s32 F2_func_005D35A0(s32 arg0) {
    s32 var_a0;
    s8 *var_s0;
    s8 *var_s1;
    s32 temp_v1;
    u32 temp_v0;

    if ((arg0 < 0) || (arg0 >= 0x11)) {
        return 0;
    }
    var_s0 = (s8 *)(D_0023BEA4 + 0x218);
    var_s1 = (s8 *)(FIELD(D_0023BEA4, s32, 0xB4) + (arg0 << 8));
    temp_v0 = strlen((const char *)var_s1);
    var_a0 = 0;
    while (var_a0 < (s32) temp_v0) {
        var_a0 += 1;
        temp_v1 = *var_s1 ^ 0xFF;
        var_s1 += 1;
        *var_s0 = temp_v1;
        var_s0 += 1;
    }
    *var_s0 = 0;
    return D_0023BEA4 + 0x218;
}


void F2_func_005D3CE0(void) {
    u8 frame[0x110];

    if ((D_00306590.unk1A != 0x1A) && (D_00306590.unk1A != 0xF) && (D_00306590.unk1A != 0xA)) {
        if (D_00306590.unk1A != 0x28) {
            if (D_00306590.unk1A != 6) {
                return;
            }
            goto block_7;
        }
block_7:
        sprintf((char *)(frame + 0x10), (const char *)F2_D_007526E0, D_00306590.unk1A);
        goto block_9;
    }
    sprintf((char *)(frame + 0x10), (const char *)F2_D_00752700, D_00306590.unk1A);
block_9:
    func_001ADA60(0, 0, (s32) (frame + 0x10), 0);
}


void F2_func_005D4540(Thing *arg0) {
    f32 temp_f1;
    s32 temp_v1;
    s32 var_v0;
    s32 temp_v0;
    s32 temp_v1_2;

    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unkBA5 = 0;
    arg0->unkC82 = 0;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    arg0->unkC94 &= ~0x2100;
    if (arg0->unkB9A != 0) {
        if (arg0->hp <= 0) {
            goto block_5;
        }
        if (arg0->visible != 0) {
            arg0->unkBAC[0] = 1;
        } else {
block_5:
            arg0->unkBAC[0] = 0;
        }
    }
    if ((D_00306590.unk1C == 0x1B) && (arg0->act[2] == 0)) {
        func_005405F0(0x3DU, 0, 0U);
    }
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_005D99E0(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                F2_func_005D98B0(arg0);
            }
            func_00576690(arg0, 2);
        }
    }
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    ((s16 (*)(Thing *)) F2_D_0071C3E0[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    if (D_00306590.unk1C == 7) {
        arg0->unkBA5 = 1;
    } else if (arg0->unkB9A != 0) {
        if (arg0->hp <= 0) {
            func_005405F0(0x2BU, 1, 0U);
        } else {
            goto block_25;
        }
    } else {
block_25:
        if (D_00306590.unk1C == 0xC) {
            if (arg0->pos[2] < (f32) 0x1194) {
                func_005405F0(0x2BU, 1, 0U);
            } else {
                func_005405F0(0x2BU, 0, 0U);
            }
        }
    }
    if ((arg0->unkB9A != 0) && ((temp_v1_2 = arg0->unk4, (temp_v1_2 == 0)) || (temp_v1_2 == 2))) {
        temp_v0 = arg0->unkBAC[2];
        if ((s32) temp_v0 > 0) {
            arg0->unkBAC[2] = temp_v0 - 1;
        }
        if ((s32) arg0->unkBAC[2] <= 0) {
            if (arg0->unkBAC[0] != 0) {
                func_005405F0(0x5FU, 1, 0U);
            } else {
                func_005405F0(0x60U, 1, 0U);
            }
        }
    }
    if (!(arg0->unk54A & 4)) {
        temp_f1 = FIELD(arg0, f32, 0x4EC);
        if (!(temp_f1 <= 1.0f)) {
            arg0->unk1AC.v[2] = 100.0f;
        } else if (temp_f1 < -1.0f) {
            arg0->unk1AC.v[2] = -100.0f;
        } else {
            arg0->unk1AC.v[2] = 0.0f;
        }
    }
    func_006031B0(arg0);
    func_00576690(arg0, (s32) arg0->unkC36);
    func_00576A70(arg0, 3);
}


void F2_func_005D4860(Thing *arg0) {
    f32 temp_f1;
    s32 temp_a0;
    u8 temp_a1;
    u8 temp_v1;

    u8 var_v0;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->shadow = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    var_v0 = 5;
    if (D_00306590.unk1A == 0x28) {
        var_v0 = 3;
        switch (D_00306590.unk1C) {
        default:
            arg0->unk4 = 5;
            break;
        case 4:
        case 5:
        case 6:
            arg0->unk4 = 0;
            break;
        case 7:
            arg0->unk4 = 1;
            arg0->scale[2] = 1.0f;
            arg0->scale[1] = 1.0f;
            arg0->scale[0] = 1.0f;
            break;
        case 0xC:
            var_v0 = 2;
            if (arg0->unkB9A == 0) {
                arg0->unk4 = 4;
                if (!(*D_0048AD9C & 0x10000)) {
                    func_005403E0(0x70, 1);
                }
            } else {
                goto block_16;
            }
            break;
        case 0x1B:
            goto block_16;
        }
    } else {
block_16:
        arg0->unk4 = var_v0;
    }
    if (arg0->unk4 == 1) {
        arg0->unkC94 |= 0x50;
        arg0->unk1A8 = (u8 *) F2_D_0071E3CC;
        arg0->unk1D8 = (*(void * *)&F2_D_00249CA4);
        if ((arg0->unkC2B == 0) || ((s32)arg0->unkC2B >= 6)) {
            arg0->unkC2B = 3;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
        }
    } else {
        arg0->unk1A8 = (u8 *) F2_D_0071E3C8;
        arg0->unk1D8 = (u8 *) F2_D_00249CA0;
    }
    arg0->unk1AC.v[0] = FIELD(F2_D_00249CA8, f32, 0);
    arg0->unk1AC.v[1] = FIELD(F2_D_00249CA8, f32, 4);
    arg0->unk1AC.v[2] = FIELD(F2_D_00249CA8, f32, 8);
    arg0->unk1AC.v[3] = FIELD(F2_D_00249CA8, f32, 0xC);
    *(Vec3 *)arg0->unkC70.v = *(Vec3 *)arg0->unk1AC.v;
    arg0->unkC70.v[3] = arg0->unk1AC.v[3];
    *(Vec3 *)arg0->unk1BC.v = *(Vec3 *)arg0->unkC70.v;
    arg0->unk1BC.v[3] = arg0->unkC70.v[3];
    arg0->unkC94 |= 0x201;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 0xE;
    arg0->unk552 = 0xE;
    FIELD(arg0, f32, 0xBD4) = (f32)0x1388;
    FIELD(arg0, s32, 0xBD8) = 0x44FA0000;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->unkBDA = 0xB6;
    arg0->unkBDC = 0x16C;
    temp_a1 = arg0->set;
    temp_a0 = temp_a1 * 0x60;
    if (D_00306590.unk1C != FIELD((D_0071A052 + temp_a0), u8, 0)) {
        arg0->act[0] = 5;
        arg0->act[1] = 6;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 0;
    } else {
        temp_v1 = arg0->unkB9A;
        if ((temp_v1 != 0) && (FIELD((D_0071A05E + temp_a0), u8, 0) == 0)) {
            arg0->act[0] = 5;
            arg0->act[1] = 6;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->visible = 0;
        } else if (arg0->unkC2B != 0) {
            arg0->act[0] = 5;
            arg0->act[1] = arg0->unkC2B - 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->visible = 0;
            if ((arg0->act[1] == 3) || (arg0->act[1] == 4)) {
                if ((D_0048AD94 & 0x100000) || (D_0048AD94 & 0x10000000)) {
                    arg0->unkC2B = 3;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
                    func_00576690(arg0, 0x32);
                    arg0->act[1] = 2;
                } else if ((D_0048AD94 & 0x400000) && !(D_0048AD94 & 0x800000)) {
                    arg0->unkC2B = 3;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
                    func_00576690(arg0, 0x32);
                    arg0->act[1] = 2;
                }
            }
        } else {
            if (FIELD((D_0071A075 + temp_a0), u8, 0) & 1) {
                arg0->act[0] = 4;
                arg0->act[1] = 0;
                arg0->act[2] = 5;
                arg0->act[3] = 0;
                if ((D_0048AD94 & 0x400000) && !(D_0048AD94 & 0x800000) && (arg0->unk4 == 2)) {
                    temp_f1 = (f32)0xED8;
                    if (!(arg0->pos[2] <= temp_f1)) {
                        arg0->pos[0] = (f32)0x29FE;
                        arg0->pos[2] = temp_f1;
                    }
                }
                if (arg0->scenario == 0x1B) {
                    if (!(D_0048AD94 & 0x10000000)) {
                        func_005403E0(0x3C, 1);
                    }
                } else if (!(D_0048AD94 & 0x100000)) {
                    func_005403E0(0x34, 1);
                }
                goto block_55;
            }
            if (temp_v1 != 0) {
                if ((D_0048AD94 & 0x400000) && !(D_0048AD94 & 0x800000)) {
                    arg0->act[0] = 5;
                    arg0->act[1] = 6;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    arg0->visible = 0;
                } else {
                    goto block_54;
                }
            } else {
block_54:
                arg0->act[0] = 1;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                F2_func_005D98B0(arg0);
block_55:
                arg0->unkC36 = 1;
            }
        }
    }
    F2_func_005D9E40(arg0);
    if (arg0->unk4 != 1) {
        if (arg0->pushB.unk2[0xC] == 0) {
            F2_func_005B29C0(arg0);
        }
    }
    arg0->unkBAC[2] = 0xA;
    if (arg0->visible != 0) {
        arg0->unkBAC[0] = 1;
        return;
    }
    arg0->unkBAC[0] = 0;
}


void F2_func_005D4E30(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0xE);
    if ((arg0->act[1] < 3) || (arg0->act[1] >= 8)) {
        if ((arg0->act[1] == 9) || (arg0->act[1] == 0xB)) {
            goto block_5;
        }
    } else {
block_5:
        func_00604000(arg0, 0xFA);
    }
    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->color[3] = 0xFF;
        arg0->parts[0x21] |= 1;
    }
    ((s16 (*)(Thing *)) F2_D_0071C400[arg0->act[1]])(arg0);
    if ((arg0->act[1] != 0xA) && (arg0->scenario != FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0))) {
        arg0->visible = 0;
        arg0->act[0] = 5;
        arg0->act[1] = 6;
        arg0->act[3] = 0;
        arg0->act[2] = 0;
    }
}


void F2_func_005D5890(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0055C520(arg0);
        F2_func_005D9DB0(arg0, 0xC, 0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860(arg0, 1, 6);
        }
        break;
    }
}


void F2_func_005D5DC0(Thing *arg0) {
    s32 temp_lo;
    u16 temp_a2;
    u8 temp_a0;

    u8 temp_a1;

    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unk54A |= 1;
    if ((arg0->act[2] >= 2) && (arg0->unkBAC[3] != 0) && (func_0064FD50(2, (s32)arg0->set) != 0)) {
        temp_a1 = arg0->set;
        temp_a2 = arg0->scenario;
        if (temp_a2 == FIELD((D_0071A052 + (temp_a1 * 0x60)), u8, 0)) {
            F2_func_005DA620(arg0);
        }
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->act[2] = temp_a0 + 1;
        arg0->unkBAC[1] = F2_func_005DA710(arg0, (s32)arg0->pos);
        arg0->rot[1] = FIELD((F2_D_007530B2 + (arg0->unkBAC[1] * 0x10)), s16, 0);
        F2_func_005D9DB0(arg0, 9, 0);
        func_006050D0(arg0);
        arg0->unkBAC[3] = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            F2_func_005DA620(arg0);
            return;
        }
        if (arg0->layers[0].unk0 < 180.0f) {
            arg0->rot[1] += func_006034E0((s16)(s16)(FIELD((F2_D_007530B2 + (arg0->unkBAC[1] * 0x10)), s16, 0) - arg0->rot[1]), arg0->unkBDA);
        }
        break;
    case 2:
        arg0->act[2] = temp_a0 + 1;
        F2_func_005D9DB0(arg0, 3, 0);
        func_0055C4E0(arg0);
        temp_lo = 0x78 / (s32)D_0023BF7C;
        arg0->unkC = (s16)temp_lo;
        arg0->unkE = (s16)temp_lo;
        break;
    case 3:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkBE8[0] = arg0->act[0];
            arg0->unkBE8[1] = arg0->act[1];
            arg0->act[0] = 5;
            arg0->act[1] = 6;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        } else {
            arg0->color[3] = (u8)((s32)(arg0->unkE * 0xFF) / (s16)arg0->unkC);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_005D6240(Thing *arg0) {
    if (arg0->pos[2] < (f32)0x1194) {
        func_005405F0(0x2B, 1, 0);
    } else {
        func_005405F0(0x2B, 0, 0);
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005D9DB0(arg0, 0, 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (!(F2_D_0048FFF8 & 0x40000000)) {
            F2_func_005D9860(arg0, 1, 0xB);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_005D6320(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_0055C520(arg0);
        F2_func_005D9DB0(arg0, 0xC, 0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            F2_func_005D9DB0(arg0, 4, 0);
            func_0055C4E0(arg0);
            arg0->unk9A = 0x24;
        }
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_005D9860(arg0, 2, 4);
            return;
        }
        arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, (f32 *) F2_D_0071C4A0) - arg0->rot[1]))), arg0->unkBDA);
        break;
    }
}


void F2_func_005D6D30(u8 *arg0) {
    if (FIELD(arg0, u8, 0xA) == 0) {
        FIELD(arg0, s8, 1) = 1;
        FIELD(arg0, s8, 0xCE7) = 0xFF;
    }
    ((s16 (*)(u8 *)) F2_D_0071C450[FIELD(arg0, u8, 9)])(arg0);
    if (FIELD(arg0, u16, 0x1E2) != FIELD((D_0071A052 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0)) {
        FIELD(arg0, s8, 1) = 0;
        FIELD(arg0, s8, 8) = 5;
        FIELD(arg0, u8, 9) = 6U;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, u8, 0xA) = 0U;
    }
}


void F2_func_005D6DD0(Thing *arg0) {
    s32 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 2:
        arg0->unk520 = -1;

    case 0:
        arg0->act[2] += 1;
        F2_func_005D9DB0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        return;
    case 1:
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            return;
        }
    default:
        return;
    case 4:
        arg0->act[2] = temp_a2 + 1;
        if (arg0->unk520 != 2) {
            func_001B79B0(arg0, 0x33, 0);
        }
        arg0->parts[0x21] &= 0xFE;
        F2_func_005D9DB0(arg0, 0xD, 0U);
        func_005A9960(arg0, 0x2C, 1U);
        func_005A9960(arg0, 0x2D, 1U);
        func_005A9960(arg0, 0x42, 1U);
        func_005A9960(arg0, 0x43, 1U);
        func_005A9960(arg0, 0x44, 1U);
        func_005A9960(arg0, 0x45, 1U);
        return;
    case 5:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_005D8CF0(arg0);
        }
        break;
    }
}


void F2_func_005D7540(Thing *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_a0;

    func_005405F0(0x3DU, 1, 0U);
    temp_a0 = arg0->act[2];
    if (temp_a0 != 3) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                arg0->act[2] = temp_a0 + 1;
                F2_func_005D9DB0(arg0, 0xA, 0);
                func_0055C4E0(arg0);
                arg0->parts[0x21] &= 0xFE;
                func_005A9960(arg0, 0x33, 1U);
                func_005A9960(arg0, 0x34, 1U);
                arg0->unkE = (s16) (0x384 / (s32) D_0023BF7C);
                arg0->unkC37 = arg0->act[3] & 1;
                arg0->unk9A = 0x24;
                func_001B79B0(arg0, 0x33, 0);
                return;
            }
            temp_v0 = arg0->unkE - 1;
            arg0->unkE = temp_v0;
            if (((s16)(temp_v0)) < 0) {
                arg0->act[2] += 1;
            } else {
                temp_v0_2 = arg0->unkC37 + 0x7B;
                if (D_0048AD90[temp_v0_2 >> 5] & (1 << (temp_v0_2 & 0x1F))) {
                    arg0->parts[0x21] |= 1;
                    F2_func_005D9860(arg0, 1, 8);
                } else if (((s8)(F2_func_005D9EA0(arg0, 350.0f))) != 0) {
                    arg0->parts[0x21] |= 1;
                    F2_func_005D9860(arg0, 1, 8);
                } else {
                    arg0->rot[1] += func_006034E0((s16) ((s16)((((s16)(func_00346C50(arg0->pos, (const f32 *)(F2_D_0071C4B0 + (arg0->unkC37 * 0xC))))) - arg0->rot[1]))), arg0->unkBDA);
                }
            }
            func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
            return;
        }
        arg0->act[2] = temp_a0 + 1;
        arg0->parts[0x21] |= 1;
        F2_func_005D9DB0(arg0, 0xB, 0);
        return;
    }
    if (((s8)(func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0)))) > 0) {
        F2_func_005D8CF0(arg0);
    }
}


void func_005BA810(void) {
    DrawObjFull *var_s1;

    s32 var_s0;

    var_s1 = D_00476DD0;
    var_s0 = 0;
    while (var_s0 < (s32)D_0023BE14) {
        func_005BB5A0(var_s0, var_s1);
        if ((D_00306590.unk17 == 0) && (func_00347340(var_s1, 0, (s32)var_s1->unkB98) != 0)) {
            func_00347580();
        }
        var_s0 += 1;
        var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
    }
    func_0018D730();
    func_001D4C40();
    F2_func_001D8A50((s32)FIELD(&D_00306590, u8, 0x1A));
    func_0018D730();
    func_001D41F0();
    func_0018D730();
    func_001D5600(D_00306590.unk1A);
    func_001D3D30(FIELD(&D_00306590, u8, 0x1A));
    func_0018D730();
}


void func_005BD690(void) {
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1;
    s64 var_s0_3;

    switch (D_0023BE7C->sub) {
    case 0:
        if (D_0023BE7C->kind == 1) {
            if (D_0048BF60.unk3B == 1) {
                func_006A4D10();
            } else {
                func_006A4D90();
            }
        } else {
            func_006A4D10();
        }
        D_0023BE7C->sub += 1;
        break;
    case 1:
        if (D_0023BE7C->kind == 1) {
            if ((D_0048BF60.unk3B == 1) && (func_001ADBA0(0) == 0)) {
                return;
            }
            if (D_0023BE7C->kind == 0) {
                D_0023BE7C->sub = 3;
                func_001ADC30(0);
                func_001B9C30(1, 0xFF000000);
                func_001BA0F0(0xFF000000);
            } else {
                func_00349B40();
                D_0023BE7C->sub += 1;
            }
            D_0023BE7C->frames = 0;
            D_0023BE7C->done = 0;
            D_0023BE7C->scene = 0;
            D_0023BE7C->ended = 0;
            return;
        }
        if (func_001ADBA0(0) != 0) {
            if (D_0023BE7C->kind == 0) {
                D_0023BE7C->sub = 3;
                func_001ADC30(0);
                func_001B9C30(1, 0xFF000000);
                func_001BA0F0(0xFF000000);
            } else {
                func_00349B40();
                D_0023BE7C->sub += 1;
            }
            D_0023BE7C->frames = 0;
            D_0023BE7C->done = 0;
            D_0023BE7C->scene = 0;
            D_0023BE7C->ended = 0;
        }
        break;
    case 2:
        if (func_0034A290() == 2) {
            D_0023BE7C->sub += 1;
            if (D_0048BF60.unk3B == 1) {
                func_001ADC30(0);
            }
            if ((s32)D_0048BF60.unk3B >= 2) {
                F2_func_005C0800();
            }
            func_001BA0F0(0xFF000000);
            func_001B9C30(1, 0xFF000000);
        }
        break;
    case 3:
        var_s0 = 0;
        if (D_0023BE7C->kind != 0) {
            if (func_0034A2F0() == 0) {
                var_s0 = 1;
            }
        } else {
            var_s0 = 0 | D_0023BE7C->done;
        }
        F2_func_005C5600();
        if (func_005C0C60() != 0) {
            D_0023BE7C->step += 1;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0048BF60.skip = 0;
            func_001B3960();
            F2_func_001ADB80(0);
            F2_func_001ADB80(1);
            func_001AC210();
            if (D_0023BE7C->kind != 0) {
                func_00349DE0();
                func_00349E20();
                F2_func_005C0810();
            }
            if (func_001AF510() == 1) {
                func_005C0E10();
                return;
            }
        } else {
            if (var_s0 != 0) {
                if (D_0023BE7C->kind != 0) {
                    func_00349DE0();
                    F2_func_005C0810();
                }
                D_0023BE7C->step += 1;
                D_0023BE7C->sub = 0;
                D_0023BE7C->sub2 = 0;
                D_0048BF60.skip = 0;
                F2_func_001ADB80(0);
                F2_func_001ADB80(1);
                func_001AC210();
                func_001B3960();
                return;
            }
            var_s0_2 = 0;
            do {
                ((s16 (*)()) D_006D8A70[var_s0_2])();
                var_s0_2 += 1;
            } while (var_s0_2 < 0x10);
            func_00590400();
            var_s0_3 = 0;
            while (var_s0_3 < D_0035FFD0.unk1C) {
                func_00681820((s8)(s8)var_s0_3);
                var_s0_3 += 1;
            }
            func_005908A0();
            func_001BA180();
            func_005BF480();
            if (D_00306590.unkC != 0) {
                var_v1 = D_0023BE7C->frames + 2;
            } else {
                var_v1 = D_0023BE7C->frames + 1;
            }
            D_0023BE7C->frames = var_v1;
            if (D_0023BE7C->frames >= D_0023BE7C->count) {
                D_0023BE7C->done = 1;
            }
        }
        break;
    }
}


void func_005BB880(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x1E, o, 0, speed, 0);
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x7C, o, 0, speed, 0);
        func_00565DA0(0x1E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x48, o, 6, 0x82, 0, speed);
        func_00565DA0(0x7C, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1A, o, 0, speed, 0);
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x76, o, 0, speed, 0);
        func_00565790(0xA2, o, 0, speed, 0);
        func_00565DA0(0x1A, o, 6, 0x41, 0, speed);
        func_00565DA0(0x48, o, 6, 0x42, 0, speed);
        func_00565DA0(0x76, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA2, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1C, o, 1, speed, 0);
        func_00565790(0x32, o, 1, speed, 0);
        func_005658B0(0x3A, o, 2, 8, speed);
        func_00565DA0(0x1C, o, 6, 0x81, 0, speed);
        func_00565DA0(0x32, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x12, o, 0, speed, 0);
        break;
    case 0x12D:
        func_00565790(0x34, o, 0, speed, 0);
        func_005658B0(0x10, o, 2, 3, speed);
        func_00565C80(0xE, o, 0, 0x78, speed);
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    case 0x12F:
        func_005658B0(0x1E, o, 2, 3, speed);
        func_00565790(0x2E, o, 0, speed, 0);
        func_00565C80(0xA, o, 0, 0x83, speed);
        func_00565C80(0x26, o, 3, 0, speed);
        func_00565C80(0x28, o, 0, 0x84, speed);
        func_00565C80(0x32, o, 3, 0, speed);
        break;
    case 0x130:
        func_00565790(0x20, o, 0, speed, 0);
        break;
    case 0x172:
        func_00565790(0x10, o, 0, speed, 0);
        break;
    case 0x174:
        func_00565790(0x10, o, 0, speed, 0);
        break;
    }
    switch (o->unk1F2) {
    case 0x11F:
        func_00565820(0x1C, o, 0, speed, 0);
        func_00565820(0x4E, o, 0, speed, 0);
        break;
    case 0x120:
        func_00565820(0x1C, o, 0, speed, 0);
        func_00565820(0x4E, o, 0, speed, 0);
        break;
    case 0x121:
        func_00565820(0x24, o, 0, speed, 0);
        func_00565820(0x54, o, 0, speed, 0);
        break;
    case 0x122:
        func_00565820(0x38, o, 0, speed, 0);
        func_00565820(0x70, o, 0, speed, 0);
        break;
    case 0x17A:
        func_00565820(0xA, o, 0, speed, 0);
        break;
    case 0x17B:
        func_00565820(8, o, 0, speed, 0);
        break;
    }
}


s16 func_005C8540(u8 *c) {
    DrawObjFull *var_v1;

    s32 var_a1;

    var_v1 = (DrawObjFull *)D_0023BDF4;
    var_a1 = 0;
    while (var_v1 != NULL) {
        if ((var_v1->active != 0) && (var_v1->visible != 0) && !(FIELD(var_v1, s32, 0xCB0) & 1)) {
            var_a1 += 1;
        }
        var_v1 = (DrawObjFull *)var_v1->next;
    }
    switch (FIELD(c, u8, 1)) {
    case 0:
        if (var_a1 == FIELD(c, s32, 4)) {
            return 1;
        }
        return 0;
    case 1:
        if (FIELD(c, s32, 4) < var_a1) {
            return 1;
        }
    default:

        return 0;
    case 2:
        if (var_a1 < FIELD(c, s32, 4)) {
            return 1;
        }
        
                return 0;
    case 3:
        if (FIELD(c, s32, 4) < var_a1) {
            return 1;
        }
        
                return 0;
    case 4:
        if (FIELD(c, s32, 4) >= var_a1) {
            return 1;
        }
        
                return 0;
    case 5:
        if (var_a1 >= FIELD(c, s32, 4)) {
            return 1;
        }
        
                return 0;
    }
}


s32 func_005C3C70(DrawObjFull *o) {
    Npc *temp_v0_2;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    u16 temp_v1_2;
    u32 temp_v1;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;
    u8 temp_a2;

    u8 temp_v0;

    func_006AE420(0, o->kind);
    if (func_006AC490() != 0) {
        func_005C5FB0(o, o->unkC7A);
        func_005C3950(o, 0);
        if ((s32)D_0048BF60.unkB4[0] < 2) {
            if (!(o->ctrl.pressed & 0x20)) {
                if (!(o->ctrl.pressed & 0x10)) {
                    return 0;
                }
                goto block_63;
            }
        }
        if (D_0048BF60.unkB4[0] != 0) {
            if ((s32)D_0048BF60.unkB4[0] < 2) {
                D_0048BF60.unkB4[0] += 1;
                return 0;
            }
            temp_v0 = *D_003967F8[o->unkC7A];
            temp_a0_2 = temp_v0 & 0xFF;
            if (temp_v0 != 0) {
                if (temp_a0_2 < 5) {
                    temp_a0_3 = temp_a0_2 * 0x1100;
                    if (FIELD((D_00475CF8 + temp_a0_3), u8, 0) == 1) {
                        if (FIELD((D_00475CF9 + temp_a0_3), u8, 0) != 0x24) {
                            goto block_63;
                        }
                        temp_v1 = o->ctrl.pressed;
                        if (!(temp_v1 & 0x10)) {
                            if (!(temp_v1 & 0x20)) {
                                return 0;
                            }
                            if (D_0048BF60.unkB4[1] == 1) {
                                func_001B6E80(5, 0);
                            } else {
                                func_001B6E80(8, 0);
                            }
                            goto block_22;
                        }
                        goto block_63;
                    }
                    goto block_63;
                }
                temp_v0_2 = func_00651300(temp_a0_2 - 5);
                if ((temp_v0_2 != NULL) && (temp_v0_2->act[0] == 1) && (temp_v0_2->act[1] == 0x24)) {
                    temp_v1 = o->ctrl.pressed;
                    if (!(temp_v1 & 0x10)) {
                        if (!(temp_v1 & 0x20)) {
                            return 0;
                        }
                        if (D_0048BF60.unkB4[1] == 1) {
                            func_001B6E80(5, 0);
                        } else {
                            func_001B6E80(8, 0);
                        }
                        goto block_22;
                    }
                    goto block_63;
                }
                goto block_63;
            }
            temp_v1 = o->ctrl.pressed;
            if (!(temp_v1 & 0x10)) {
                if (!(temp_v1 & 0x20)) {
                    return 0;
                }
                if (D_0048BF60.unkB4[1] == 1) {
                    func_001B6E80(5, 0);
                } else {
                    func_001B6E80(8, 0);
                }
                goto block_22;
            }
            goto block_63;
        }
block_22:
        if ((s32) *D_00389740 < 4) {
            func_005C1E20(o, o->unkC84[*D_00389740]);
        } else {
            var_s1 = 0;
            if (o->unkB98 == 6) {
loop_29:
                if (var_s1 < 4) {
                    temp_a1 = FIELD(((u8 *)o + var_s1), u8, 0xC99);
                    if (temp_a1 == 0) {
                        func_005C1E20(o, temp_a1);
                    } else {
                        var_s1 += 1;
                        goto loop_29;
                    }
                }
                if (var_s1 == 4) {
                    func_0064E360(o, 2, o->unkC7A);
                }
            }
            if (o->unkB98 == 7) {
                temp_a2 = o->unkC7A;
                temp_v1_2 = *D_003967D6[temp_a2];
                if ((s32)temp_v1_2 >= 0x12C) {
                    if ((s32)temp_v1_2 < 0x12F) {
                        var_s1_2 = 0;
                        if (temp_v1_2 != 0x12E) {
                            var_s1_3 = 0;
                            if (temp_v1_2 != 0x12D) {
                                var_s1_4 = 0;
                                if (temp_v1_2 == 0x12C) {
loop_43:
                                    if (var_s1_4 < 3) {
                                        temp_a1_2 = FIELD(((u8 *)o + var_s1_4), u8, 0xC99);
                                        if (temp_a1_2 == 0) {
                                            func_005C1E20(o, temp_a1_2);
                                        } else {
                                            var_s1_4 += 1;
                                            goto loop_43;
                                        }
                                    }
                                    if (var_s1_4 == 3) {
                                        func_0064E360(o, 2, o->unkC7A);
                                    }
                                }
                            } else {
loop_50:
                                if (var_s1_3 < 3) {
                                    temp_a1_3 = FIELD(((u8 *)o + var_s1_3), u8, 0xCA2);
                                    if (temp_a1_3 == 0) {
                                        func_005C1E20(o, temp_a1_3);
                                    } else {
                                        var_s1_3 += 1;
                                        goto loop_50;
                                    }
                                }
                                if (var_s1_3 == 3) {
                                    func_0064E360(o, 2, o->unkC7A);
                                }
                            }
                        } else {
loop_57:
                            if (var_s1_2 < 3) {
                                temp_a1_4 = FIELD(((u8 *)o + var_s1_2), u8, 0xCAB);
                                if (temp_a1_4 == 0) {
                                    func_005C1E20(o, temp_a1_4);
                                } else {
                                    var_s1_2 += 1;
                                    goto loop_57;
                                }
                            }
                            if (var_s1_2 == 3) {
                                func_0064E360(o, 2, o->unkC7A);
                            }
                        }
                    } else {
                        goto block_61;
                    }
                } else {
block_61:
                    func_0064E360(o, 2, temp_a2);
                }
            }
        }
        D_0048BF60.unkB4[0] = 0;
        func_006AE930();
        return 1;
    }
block_63:
    func_0064E360(o, 2, o->unkC7A);
    func_006AE930();
    return 1;
}


s32 func_005C4FB0(DrawObjFull *o, s32 who) {
    u8 frame[0x70];
    f32 *var_v1;
    f32 var_v0_3;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0_2;
    s64 temp_v1;
    s64 temp_v1_2;
    s32 temp_a0;
    s32 var_v0;
    u8 *temp_a2;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;

    FIELD((frame + 0x58), f32, 0) = (*(f32 *)&o->unkA8);
    FIELD((frame + 0x58), s32, 4) = (s32) o->unkAC;
    FIELD((frame + 0x58), s32, 8) = (s32) o->unkB0;
    if (o->type != 1) {
        temp_v0 = who & 0xFF;
        if (temp_v0 != 1) {
            if (temp_v0 != 0) {
                goto block_8;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            goto block_8;
        }
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        goto block_8;
    }
block_8:
    temp_a0 = o->unkC7C;
    if ((D_003967D0[temp_a0].active == 0) || (temp_s0 = who & 0xFF, (*D_003967F4[temp_a0] <= 0))) {
        func_005C13D0(o, temp_a0);
        o->unkC7C = 0;
        o->unkCA8 = func_005C1240(o);
        func_005C15E0(o);
        return 0;
    }
    if ((temp_s0 == 1) && (o->unk1E2 != FIELD(((u8 *)&D_00476DD0->unk1E2 + (D_0048BF60.unk1D * 0x1100)), u16, 0))) {
        temp_v1 = (s8)(func_00581A00(temp_a0, o));
        if (temp_v1 != 2) {
            if ((temp_v1 != 3) && (temp_v1 != 1)) {
                if (temp_v1 != 0) {

                }
            } else {
                o->unkC7C = 0;
                o->unkCA8 = func_005C1240(o);
            }
        } else {
            func_005C13D0(o, o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = func_005C1240(o);
            func_005C15E0(o);
        }
        return 1;
    }
    var_v0 = 1;
    if (func_00191A70((f32) o->unkBC8) <= (f32) 0xAAB) {
        goto block_26;
    }
    var_v0 = 2;
    if (o->unkBC8 > 0) {
        o->unkBCD = 0;
    } else {
block_26:
        o->unkBCD = var_v0;
    }
    temp_a2 = D_006E6AA0 + (FIELD((D_006E5949 + ((u16) o->unkCA8 * 0x44)), u8, 0) * 0x18);
    FIELD((frame + 0x68), s16, 0) = FIELD(temp_a2, s16, 0);
    FIELD((frame + 0x68), s16, 2) = (s16) FIELD(temp_a2, s16, 2);
    FIELD((frame + 0x68), s16, 4) = (s16) FIELD(temp_a2, s16, 4);
    FIELD((frame + 0x68), s16, 6) = (s16) FIELD(temp_a2, s16, 6);
    FIELD(frame, f32, 0x58) *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((u16) o->unkCA8 * 0x44)), u8, 0) * 0x18)), f32, 0);
    FIELD(frame, f32, 0x5C) *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((u16) o->unkCA8 * 0x44)), u8, 0) * 0x18)), f32, 0);
    FIELD(frame, f32, 0x60) *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((u16) o->unkCA8 * 0x44)), u8, 0) * 0x18)), f32, 0);
    FIELD(frame, f32, 0x5C) = FIELD(((o->unkBCD * 4) + (D_006E6A94 + (FIELD((D_006E5949 + ((u16) o->unkCA8 * 0x44)), u8, 0) * 0x18))), f32, 0);
    var_v1 = (f32 *)(frame + 0x48);
    if (*D_003967EC[o->unkC7C] != NULL) {
        var_v0_2 = 0xC;
        if (var_v1 != NULL) {
            do {
                FIELD(var_v1, s8, 0) = 0;
                var_v0_2 -= 1;
                var_v1 = (f32 *)((u8 *)var_v1 + 1);
            } while (var_v0_2 != 0);
        }
        var_v0_3 = 10.0f;
        if ((u8) o->unkB99 == 0) {
            var_v0_3 = 20.0f;
        }
        FIELD(frame, f32, 0x48) = var_v0_3;
        func_00191590((f32 *)(frame + 0x48), (D_00239D30 * (f32) (u16) o->unk92) / 65536.0f);
        temp_v0_2 = *D_003967EC[o->unkC7C];
        FIELD(temp_v0_2, f32, 0x200) = (f32) (FIELD(temp_v0_2, f32, 0x200) + FIELD(frame, f32, 0x48));
        temp_v0_3 = *D_003967EC[o->unkC7C];
        FIELD(temp_v0_3, f32, 0x204) = (f32) (FIELD(temp_v0_3, f32, 0x204) + FIELD(frame, s32, 0x4C));
        temp_v0_4 = *D_003967EC[o->unkC7C];
        FIELD(temp_v0_4, f32, 0x208) = (f32) (FIELD(temp_v0_4, f32, 0x208) + FIELD(frame, s32, 0x50));
    }
    temp_v1_2 = (s8)(func_00583550(o->unkC7C, (f32 *)(frame + 0x58), (s16 *)(frame + 0x68)));
    if (temp_v1_2 != 2) {
        if (temp_v1_2 != 1) {
            if (temp_v1_2 != 0) {

            }
        } else {
            func_005521B0(o, (f32 *) o->unk50, (f32 *)(frame + 0x58), o->unkC7C);
            func_001B7310(o, 0);
            func_005C13D0(o, o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = func_005C1240(o);
            func_005C15E0(o);
        }
    } else {
        func_005521B0(o, (f32 *) o->unk50, (f32 *)(frame + 0x58), o->unkC7C);
        func_001B7310(o, 0);
        o->unkC7F = o->unkC7C;
        o->unkC7C = 0;
        o->unkCA8 = func_005C1240(o);
    }
    if (temp_s0 == 1) {
        return 0;
    }
    if (func_001AF540(o) == 1) {
        D_00389695[0] = 1;
        D_00389664 += 1;
    }
    o->unkD92 |= 0x200;
    return 0;
}


s32 func_005C5560(DrawObjFull *o, u8 who) {
    u8 frame[0x70];
    Vec3 v;
    s32 temp_s0;
    s32 var_a0;
    u8 temp_s2;
    u8 var_v0;
    u8 *temp_v0_2;

    u8 *temp_v1_2;

    FIELD(&v.x, f32, 0) = (*(f32 *)&o->unkA8);
    FIELD(&v.x, s32, 4) = (s32)o->unkAC;
    FIELD(&v.x, s32, 8) = (s32)o->unkB0;
    temp_s2 = func_005C14C0(o, 0x198) & 0xFF;
    if (temp_s2 == 0) {
        return 0;
    }
    var_a0 = temp_s2 & 0xFF;
    if (o->type != 1) {
        switch ((who & 0xFF)) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
        default:
            var_a0 = temp_s2 & 0xFF;
            goto block_11;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            var_a0 = temp_s2 & 0xFF;
            goto block_11;
        }
    } else {
block_11:
        if ((D_003967D0[var_a0].active == 0) || (*D_003967F4[var_a0] <= 0)) {
            func_005C13D0(o, temp_s2);
            func_005C15E0(o);
            return 0;
        }
        temp_s0 = who & 0xFF;
        if (temp_s0 == 1) {
            if (o->unk1E2 != FIELD(((u8 *)&D_00476DD0->unk1E2 + (D_0048BF60.unk1D * 0x1100)), u16, 0)) {
                switch (((s8)(func_00581A00(temp_s2, o)))) {
                case 3:
                    break;
                case 2:
                    func_005C13D0(o, temp_s2);
                    func_005C15E0(o);
                case 0:
                case 1:
                    break;
                }
                return 1;
            }
            goto block_25;
        }
block_25:
        func_005814A0(temp_s2);
        if (o->visible != 0) {
            func_006313A0(o, temp_s2, 0xF);
        }
        temp_v1_2 = *D_003967EC[var_a0];
        if (temp_v1_2 != NULL) {
            FIELD(temp_v1_2, f32, 0x204) += 10.0f;
        }
        var_v0 = 1;
        if (func_00191A70((f32)o->unkBC8) <= (f32)0xAAB) {
            goto block_33;
        }
        var_v0 = 2;
        if (o->unkBC8 > 0) {
            o->unkBCD = 0;
        } else {
block_33:
            o->unkBCD = var_v0;
        }
        temp_v0_2 = D_006E6AA0 + (FIELD((D_006E5949 + ((s8)func_00584800(temp_s2) * 0x44)), u8, 0) * 0x18);
        FIELD((frame + 0x68), s16, 0) = FIELD(temp_v0_2, s16, 0);
        FIELD((frame + 0x68), s16, 2) = (s16)FIELD(temp_v0_2, s16, 2);
        FIELD((frame + 0x68), s16, 4) = (s16)FIELD(temp_v0_2, s16, 4);
        FIELD((frame + 0x68), s16, 6) = (s16)FIELD(temp_v0_2, s16, 6);
        v.x *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((s8)func_00584800(temp_s2) * 0x44)), u8, 0) * 0x18)), f32, 0);
        v.y *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((s8)func_00584800(temp_s2) * 0x44)), u8, 0) * 0x18)), f32, 0);
        v.z *= FIELD((D_006E6A90 + (FIELD((D_006E5949 + ((s8)func_00584800(temp_s2) * 0x44)), u8, 0) * 0x18)), f32, 0);
        v.y = FIELD(((o->unkBCD * 4) + (D_006E6A94 + (FIELD((D_006E5949 + ((s8)func_00584800(temp_s2) * 0x44)), u8, 0) * 0x18))), f32, 0);
        switch (((s8)(func_00583550(temp_s2, &v.x, (s16 *)(frame + 0x68))))) {
        case 0:
            break;
        case 1:
            func_005521B0(o, (f32 *) o->unk50, &v.x, temp_s2);
            func_001B7250(o, 0x10);
            func_005C13D0(o, temp_s2);
            func_005C15E0(o);
            break;
        case 2:
            func_005521B0(o, (f32 *) o->unk50, &v.x, temp_s2);
            func_001B7250(o, 0x10);
            break;
        }
        if (temp_s0 == 1) {
            return 0;
        }
        if (func_001AF540(o) == 1) {
            D_00389695[0] = 1;
            D_00389664 += 1;
        }
        o->unkD92 |= 0x400;
        return 0;
    }
}


s32 func_005CFB00(void) {
    s32 temp_v0_4;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a4;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_v0_6;
    s32 temp_a1_4;
    s32 temp_v0_7;
    s32 var_s0;
    s32 var_s3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_a0_3;
    s32 temp_a1_5;
    s32 temp_v1;
    u8 *temp_a1_3;

    FIELD(D_0023BEA4, u16, 8) = (u16) D_003063E0.pressed;
    FIELD(D_0023BEA4, u16, 0xA) = (u16) D_003063F8.pressed;
    temp_v1 = FIELD(D_0023BEA4, u8, 0);
    if (temp_v1 != 4) {
        if (temp_v1 != 3) {
            if (temp_v1 != 2) {
                if (temp_v1 != 1) {
                    if (temp_v1 != 0) {

                    } else {
                        var_v0 = func_0034B080((s32) D_00306590.unk1A);
                        if (var_v0 == -1) {
                            var_v0 = 0;
                        }
                        FIELD(D_0023BEA4, s32, 0x1CC) = var_v0;
                        FIELD(D_0023BEA4, s32, 0x1C0) = (s32) ((s32) D_0048BF60.unk18 / 108000);
                        temp_a1 = FIELD(D_0023BEA4, s32, 0x1C0);
                        if (temp_a1 >= 0x3E8) {
                            FIELD(D_0023BEA4, s32, 0x1C0) = 0x3E7;
                            FIELD(D_0023BEA4, s32, 0x1C4) = 0x3B;
                            FIELD(D_0023BEA4, s32, 0x1C8) = 0x3B;
                        } else {
                            temp_v0 = D_0048BF60.unk18 - (temp_a1 * 0x1A5E0);
                            FIELD(D_0023BEA4, s32, 0x1C4) = (s32) (temp_v0 / 1800);
                            FIELD(D_0023BEA4, s32, 0x1C8) = (s32) ((s32) (temp_v0 - (FIELD(D_0023BEA4, s32, 0x1C4) * 0x708)) / 30);
                        }
                        var_a4 = 0;
                        var_a2 = 0;
                        do {
                            temp_a0 = var_a2 * 4;
                            var_a2 += 1;
                            FIELD((D_0023BEA4 + temp_a0), s32, 0xC0) = -1;
                        } while (var_a2 < 0x40);
                        var_a3 = 0;
                        var_v1 = 0 >> 5;
                        do {
                            if (FIELD((D_00389650 + (var_v1 * 4)), s32, 0x48) & (1 << (var_a3 & 0x1F))) {
                                temp_v1_2 = var_a4 * 4;
                                var_a4 += 1;
                                FIELD((D_0023BEA4 + temp_v1_2), s32, 0xC0) = var_a3;
                            }
                            var_a3 += 1;
                            var_v1 = var_a3 >> 5;
                        } while (var_a3 < 0x40);
                        var_a0 = 0;
                        FIELD(D_0023BEA4, s32, 0xB8) = var_a4;
                        FIELD(D_0023BEA4, s32, 0xBC) = 0;
                        FIELD(D_0023BEA4, s8, 0x520) = 0;
                        FIELD(D_0023BEA4, u8, 0x525) = 0U;
                        FIELD(D_0023BEA4, s8, 0x526) = 0;
                        FIELD(D_0023BEA4, s8, 0x320) = 0;
                        FIELD(D_0023BEA4, s8, 0x360) = 0;
                        do {
                            temp_a1_2 = var_a0 << 6;
                            var_a0 += 1;
                            FIELD((D_0023BEA4 + temp_a1_2), s8, 0x3A0) = 0;
                            FIELD((D_0023BEA4 + temp_a1_2), s8, 0x460) = 0;
                        } while (var_a0 < 3);
                        var_s3 = 0;
                        var_s0 = 0;
                        FIELD(D_0023BEA4, s32, 0x52C) = func_008243B0();
                        var_v1_2 = 0 * 0x10;
                        do {
                            temp_a1_3 = (u8 *)D_00476DD0 + ((var_v1_2 + var_s0) << 8);
                            if (FIELD(temp_a1_3, s8, 0) != 0) {
                                if (D_0048BF60.unk1D == FIELD(temp_a1_3, u8, 3)) {
                                    F2_func_007D6A40(FIELD(temp_a1_3, s8, 0xBB0), FIELD(temp_a1_3, u16, 0xBC8), D_0023BEA4 + 0x360, D_0023BEA4 + 0x320);
                                } else {
                                    temp_s2 = var_s3 & 0xFFFF;
                                    temp_s1 = temp_s2 << 6;
                                    temp_v0_2 = D_0023BEA4 + temp_s1;
                                    F2_func_007D6A40(FIELD(temp_a1_3, s8, 0xBB0), FIELD(temp_a1_3, u16, 0xBC8), temp_v0_2 + 0x460, temp_v0_2 + 0x3A0);
                                    FIELD((D_0023BEA4 + temp_s2), s8, 0x521) = var_s0;
                                    temp_v0_3 = D_0023BEA4 + temp_s1;
                                    var_s3 = (var_s3 + 1) & 0xFFFF;
                                    FIELD((D_0023BEA4 + (temp_s2 * 4)), s32, 0x530) = func_008243F0((char *)(temp_v0_3 + 0x460), (char *)(temp_v0_3 + 0x3A0));
                                }
                            }
                            var_s0 += 1;
                            var_v1_2 = var_s0 * 0x10;
                        } while (var_s0 < 4);
                        var_a2_2 = 0;
                        FIELD(D_0023BEA4, s32, 0x210) = 0;
                        FIELD(D_0023BEA4, s32, 0x214) = 0;
                        do {
                            temp_a0_2 = var_a2_2 * 4;
                            var_a2_2 += 1;
                            FIELD((D_0023BEA4 + temp_a0_2), s32, 0x1D0) = -1;
                        } while (var_a2_2 < 0x10);
                        var_a1 = 0;
                        do {
                            if (F2_D_0038AE28 & (1 << var_a1)) {
                                FIELD((D_0023BEA4 + (var_a1 * 4)), s32, 0x1D0) = 1;
                                FIELD(D_0023BEA4, s32, 0x210) = (s32) (FIELD(D_0023BEA4, s32, 0x210) + 1);
                            }
                            var_a1 += 1;
                        } while (var_a1 < 0x10);
                        FIELD(D_0023BEA4, s8, 0x520) = var_s3;
                        if (D_00306590.unk1A == 6) {
                            func_001B87F0(0, 0xA, 0);
                        } else {
                            func_001B87F0(0, 9, 0);
                        }
                        FIELD(D_0023BEA4, u8, 0) = (u8) (FIELD(D_0023BEA4, u8, 0) + 1);
                        FIELD(D_0023BEA4, s8, 0x524) = 3;
                        FIELD(D_0023BEA4, s16, 0x31E) = 0x1E;
                        FIELD(D_0023BEA4, s32, 0x528) = 0;
                        func_001AEC40((s32) F2_func_005D1AF0);
                    }
                } else {
                    temp_v0_4 = FIELD(D_0023BEA4, s16, 0x31E);
                    if (temp_v0_4 > 0) {
                        FIELD(D_0023BEA4, s16, 0x31E) = (s16) (temp_v0_4 - 1);
                    }
                    if ((FIELD(D_0023BEA4, u16, 8) != 0) || (FIELD(D_0023BEA4, u16, 0xA) != 0)) {
                        FIELD(D_0023BEA4, s32, 0x528) = 0;
                        if (FIELD(D_0023BEA4, u16, 8) == 0x20) {
                            if ((FIELD(D_0023BEA4, u8, 1) != 0) || (temp_a1_4 = FIELD(D_0023BEA4, s8, 0x524), (temp_a1_4 == 3))) {
                                if (FIELD(D_0023BEA4, s16, 0x31E) <= 0) {
                                    func_001B6EF0(3);
                                    if (FIELD(D_0023BEA4, s32, 0x210) == 0) {
                                        FIELD(D_0023BEA4, u8, 0) = 3U;
                                    } else {
                                        var_a0_2 = 0;
                                        FIELD(D_0023BEA4, u8, 0) = (u8) (FIELD(D_0023BEA4, u8, 0) + 1);
                                        FIELD(D_0023BEA4, u8, 1) = 0U;
loop_49:
                                        if (var_a0_2 < 0x10) {
                                            if (FIELD((D_0023BEA4 + (var_a0_2 * 4)), s32, 0x1D0) != -1) {
                                                FIELD(D_0023BEA4, s32, 0x214) = var_a0_2;
                                            } else {
                                                var_a0_2 += 1;
                                                goto loop_49;
                                            }
                                        }
                                    }
                                    FIELD(D_0023BEA4, s32, 0x318) = 0xA;
                                    func_001AD680(0, 0, 0xA);
                                    var_s0_2 = 0;
                                    do {
                                        if (FIELD(D_0023BEA4, u8, 0x525) & (1 << var_s0_2)) {
                                            func_00824490((s32) D_00476DD0[FIELD((D_0023BEA4 + var_s0_2), s8, 0x521)].unkB98);
                                        }
                                        var_s0_2 += 1;
                                    } while (var_s0_2 < 3);
                                } else {
                                    goto block_74;
                                }
                            } else {
                                if (FIELD(D_0023BEA4, u8, 0x525) & (1 << temp_a1_4)) {
                                    func_001B6EF0(6);
                                    FIELD(D_0023BEA4, u8, 0x525) = (u8) (FIELD(D_0023BEA4, u8, 0x525) & (~(1 << FIELD(D_0023BEA4, s8, 0x524)) & 0xFF));
                                    func_005D2170();
                                } else if (FIELD(((temp_a1_4 * 4) + D_0023BEA4), s32, 0x530) == 0) {
                                    temp_v1_3 = FIELD(D_0023BEA4, s32, 0x52C);
                                    if ((temp_v1_3 > 0) && (FIELD(D_0023BEA4, s8, 0x526) < temp_v1_3)) {
                                        func_001B6EF0(3);
                                        FIELD(D_0023BEA4, u8, 0x525) = (u8) (FIELD(D_0023BEA4, u8, 0x525) | ((1 << FIELD(D_0023BEA4, s8, 0x524)) & 0xFF));
                                        func_005D2170();
                                    }
                                }
                                goto block_74;
                            }
                        } else {
                            goto block_74;
                        }
                    } else {
                        temp_v0_5 = FIELD(D_0023BEA4, s32, 0x528) + 1;
                        FIELD(D_0023BEA4, s32, 0x528) = temp_v0_5;
                        if (temp_v0_5 >= 0x4650) {
                            func_001B6EF0(3);
                            if (FIELD(D_0023BEA4, s32, 0x210) == 0) {
                                FIELD(D_0023BEA4, u8, 0) = 3U;
                            } else {
                                var_a0_3 = 0;
                                FIELD(D_0023BEA4, u8, 0) = (u8) (FIELD(D_0023BEA4, u8, 0) + 1);
                                FIELD(D_0023BEA4, u8, 1) = 0U;
loop_68:
                                if (var_a0_3 < 0x10) {
                                    if (FIELD((D_0023BEA4 + (var_a0_3 * 4)), s32, 0x1D0) != -1) {
                                        FIELD(D_0023BEA4, s32, 0x214) = var_a0_3;
                                    } else {
                                        var_a0_3 += 1;
                                        goto loop_68;
                                    }
                                }
                            }
                            FIELD(D_0023BEA4, s32, 0x318) = 0xA;
                            func_001AD680(0, 0, 0xA);
                            var_s0_3 = 0;
                            do {
                                if (FIELD(D_0023BEA4, u8, 0x525) & (1 << var_s0_3)) {
                                    func_00824490((s32) D_00476DD0[FIELD((D_0023BEA4 + var_s0_3), s8, 0x521)].unkB98);
                                }
                                var_s0_3 += 1;
                            } while (var_s0_3 < 3);
                        } else {
block_74:
                            temp_a0_3 = FIELD(D_0023BEA4, u8, 1);
                            if (temp_a0_3 != 2) {
                                if (temp_a0_3 != 1) {
                                    if (temp_a0_3 != 0) {

                                    } else {
                                        if (FIELD(D_0023BEA4, u16, 8) == 0x200) {
                                            FIELD(D_0023BEA4, u8, 1) = (u8) (temp_a0_3 + 1);
                                            func_001B6EF0(4);
                                        }
                                        temp_v1_4 = FIELD(D_0023BEA4, u16, 0xA);
                                        if (temp_v1_4 & 2) {
                                            if (FIELD(D_0023BEA4, s8, 0x524) == 3) {
                                                if (FIELD(D_0023BEA4, s8, 0x520) > 0) {
                                                    func_001B6EF0(2);
                                                    FIELD(D_0023BEA4, s8, 0x524) = 0;
                                                }
                                            } else {
                                                func_001B6EF0(2);
                                                temp_v0_6 = FIELD(D_0023BEA4, s8, 0x524) + 1;
                                                FIELD(D_0023BEA4, s8, 0x524) = (s8) temp_v0_6;
                                                if (((s8)(temp_v0_6)) >= FIELD(D_0023BEA4, s8, 0x520)) {
                                                    FIELD(D_0023BEA4, s8, 0x524) = 3;
                                                }
                                            }
                                        } else if (temp_v1_4 & 1) {
                                            if (FIELD(D_0023BEA4, s8, 0x524) == 3) {
                                                if (FIELD(D_0023BEA4, s8, 0x520) > 0) {
                                                    func_001B6EF0(2);
                                                    FIELD(D_0023BEA4, s8, 0x524) = (s8) (FIELD(D_0023BEA4, s8, 0x520) - 1);
                                                }
                                            } else {
                                                func_001B6EF0(2);
                                                temp_v0_7 = FIELD(D_0023BEA4, s8, 0x524) - 1;
                                                FIELD(D_0023BEA4, s8, 0x524) = temp_v0_7;
                                                if (((s8)(temp_v0_7)) < 0) {
                                                    FIELD(D_0023BEA4, s8, 0x524) = 3;
                                                }
                                            }
                                        }
                                    }
                                } else if (FIELD(D_0023BEA4, u16, 8) == 0x200) {
                                    FIELD(D_0023BEA4, u8, 1) = (u8) (temp_a0_3 + 1);
                                    func_001B6EF0(4);
                                }
                            } else {
                                if (FIELD(D_0023BEA4, u16, 8) == 0x200) {
                                    FIELD(D_0023BEA4, u8, 1) = 0U;
                                    FIELD(D_0023BEA4, s8, 0x524) = 3;
                                    func_001B6EF0(4);
                                }
                                temp_v1_5 = FIELD(D_0023BEA4, u16, 0xA);
                                if (temp_v1_5 & 2) {
                                    temp_a0_4 = FIELD(D_0023BEA4, s32, 0xBC);
                                    if ((temp_a0_4 + 8) < FIELD(D_0023BEA4, s32, 0xB8)) {
                                        FIELD(D_0023BEA4, s32, 0xBC) = (s32) (temp_a0_4 + 1);
                                        func_001B6EF0(2);
                                    }
                                } else if (temp_v1_5 & 1) {
                                    temp_v0_8 = FIELD(D_0023BEA4, s32, 0xBC);
                                    if (temp_v0_8 > 0) {
                                        FIELD(D_0023BEA4, s32, 0xBC) = (s32) (temp_v0_8 - 1);
                                        func_001B6EF0(2);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                temp_a1_5 = FIELD(D_0023BEA4, u8, 1);
                if (temp_a1_5 != 2) {
                    if (temp_a1_5 != 1) {
                        if (temp_a1_5 != 0) {

                        } else {
                            temp_v0_9 = FIELD(D_0023BEA4, s32, 0x318) - 1;
                            FIELD(D_0023BEA4, s32, 0x318) = temp_v0_9;
                            if (temp_v0_9 <= 0) {
                                FIELD(D_0023BEA4, u8, 1) = (u8) (FIELD(D_0023BEA4, u8, 1) + 1);
                                if (FIELD(D_0023BEA4, s32, 0x210) >= 2) {
                                    func_001B6EF0(1);
                                } else {
                                    func_001B6EF0(0);
                                }
                            }
                        }
                    } else if (FIELD(D_0023BEA4, u16, 8) == 0x20) {
                        FIELD(D_0023BEA4, u8, 1) = (u8) (temp_a1_5 + 1);
                        FIELD(D_0023BEA4, s32, 0x318) = 0xA;
                        func_001B6EF0(3);
                    }
                } else {
                    temp_v0_10 = FIELD(D_0023BEA4, s32, 0x318) - 1;
                    FIELD(D_0023BEA4, s32, 0x318) = temp_v0_10;
                    if (temp_v0_10 <= 0) {
                        FIELD(((FIELD(D_0023BEA4, s32, 0x214) * 4) + D_0023BEA4), s32, 0x1D0) = -1;
                        var_a0_4 = 0;
loop_117:
                        if (var_a0_4 < 0x10) {
                            if (FIELD((D_0023BEA4 + (var_a0_4 * 4)), s32, 0x1D0) != -1) {
                                FIELD(D_0023BEA4, s32, 0x214) = var_a0_4;
                            } else {
                                var_a0_4 += 1;
                                goto loop_117;
                            }
                        }
                        FIELD(D_0023BEA4, s32, 0x210) = (s32) (FIELD(D_0023BEA4, s32, 0x210) - 1);
                        if (FIELD(D_0023BEA4, s32, 0x210) == 0) {
                            FIELD(D_0023BEA4, u8, 0) = 3U;
                            FIELD(D_0023BEA4, s32, 0x318) = 0xA;
                            func_001AD470();
                        } else {
                            FIELD(D_0023BEA4, u8, 1) = 0U;
                            FIELD(D_0023BEA4, s32, 0x318) = 0;
                        }
                    }
                }
            }
        } else {
            temp_v0_11 = FIELD(D_0023BEA4, s32, 0x318) - 1;
            FIELD(D_0023BEA4, s32, 0x318) = temp_v0_11;
            if (temp_v0_11 == 0) {
                func_001AECB0(F2_func_005D1AF0);
                FIELD(D_0023BEA4, s32, 0x318) = 0xA;
                FIELD(D_0023BEA4, u8, 0) = (u8) (FIELD(D_0023BEA4, u8, 0) + 1);
                func_001AD470();
            }
        }
        goto block_125;
    }
    temp_v0_12 = FIELD(D_0023BEA4, s32, 0x318) - 1;
    FIELD(D_0023BEA4, s32, 0x318) = temp_v0_12;
    if (temp_v0_12 == 0) {
        func_001D0300(0x2600, 5);
        D_0023BEA4 = 0;
        return 1;
    }
block_125:
    return 0;
}


void func_005D0D10(void) {
    u8 frame[0x100];
    DrawObjFull *temp_v1_2;
    DrawObjFull *temp_v1_4;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_4;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s5;
    s32 var_a0;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_s2_3;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 var_at;
    s32 var_at_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_v1;
    s8 *temp_s0;
    s8 *temp_s0_2;
    s8 *temp_s1;
    s8 *temp_s4;
    s8 *temp_v0_2;
    s8 *temp_v0_3;
    s8 *temp_v0_4;
    s8 *temp_v0_6;
    s8 *var_a1;
    s32 temp_v0;
    s32 temp_v0_5;
    u32 var_s2;
    u8 *var_s0_2;
    u8 *var_s3;

    FIELD((frame + 0xF8), f32, 0) = (f32) D_0023AAC0;
    FIELD((frame + 0xF8), s16, 4) = (s16) D_0023AAC4;
    FIELD((frame + 0xF8), u8, 6) = (u8) D_0023AAC6;
    func_005D0370();
    func_005D1B20(D_006D9AE0, 6, 0xFF2006C0U, 0);
    func_005D1B20(D_006D9B28, 0x14, -1U, 0);
    if (D_0048BF60.unkA7 != 0) {
        func_005D1B20(D_006D9830, 1, -1U, 0);
    } else {
        func_005D1B20(D_006D983C, 1, -1U, 0);
    }
    func_005D1B20(D_006D9848, 2, -1U, 0);
    func_005D1B20(D_006D98F0, 1, 0xFFB712FFU, 0);
    func_005D1B20(D_006D98FC, 1, 0xFF2006C0U, 0);
    func_005D1B20(D_006D9950, 1, 0xFF2006C0U, 0);
    var_s0 = 0;
    do {
        if (FIELD(D_0023BEA4, s8, 0x524) == var_s0) {
            func_005D20E0(var_s0 & 0xFFFF);
        } else {
            func_005D1B20(D_006D98F0 + ((var_s0 + 2) * 0xC), 1, 0xFF2006C0U, 0);
        }
        var_s0 += 1;
    } while (var_s0 < 3);
    func_005D1B20(D_006D9950, 0x13, -1U, 0);
    if (FIELD(D_0023BEA4, s8, 0x524) == 3) {
        func_005D2050();
    } else {
        func_005D1B20(D_006D9A40, 2, -1U, 0);
    }
    if (*D_003896A6 != 0) {
        func_005D1B20(D_006D9890, 1, -1U, 0);
    }
    if (*D_003896A5 != 0) {
        func_005D1B20(D_006D989C, 1, -1U, 0);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(*D_006D9524);
    temp_s0 = (s8 *)F2_func_001C1A70(0);
    func_001B4320((s32) FIELD(D_006D9C20, s16, 0), (s32) D_006D9C22);
    func_001B43C0(FIELD(temp_s0, u8 *, 0));
    func_001B4320((s32) D_006D9C24, (s32) D_006D9C26);
    func_001B43C0(FIELD(temp_s0, u8 *, 4));
    func_001B4320((s32) D_006D9C28, (s32) D_006D9C2A);
    func_001B43C0(FIELD(temp_s0, u8 *, 8));
    func_001B4320((s32) D_006D9C2C, (s32) D_006D9C2E);
    func_001B43C0(FIELD(temp_s0, u8 *, 0xC));
    temp_s0_2 = (s8 *)F2_func_001C1A70(0);
    func_001B4320((s32) F2_D_0071BC00, (s32) F2_D_0071BC02);
    temp_v1 = FIELD(D_0023BEA4, s32, 0x1CC);
    var_at = temp_v1 < 6;
    if (temp_v1 >= 6) {
        if (temp_v1 < 9) {
            func_001B43C0(FIELD(temp_s0_2, u8 *, 0x34));
        } else {
            var_at = temp_v1 < 6;
            goto block_19;
        }
    } else {
block_19:
        if (var_at != 0) {
            func_001B43C0(FIELD(temp_s0_2, u8 *, 0x14));
        }
    }
    temp_s1 = (s8 *)F2_func_001C1A70(0);
    temp_s2 = FIELD(D_006D9C20, s16, 0x14);
    temp_s4 = (s8 *)F2_func_001C1AA0(0);
    temp_s0_3 = FIELD(D_006D9C20, s16, 0x16);
    var_s3 = D_006D9C20 + 0x18;
    func_001B4300(0x18);
    func_001B4320((s32) temp_s2, (s32) temp_s0_3);
    func_001B43C0(FIELD(temp_s4, u8 *, 0x4C));
    var_s2 = 0;
    do {
        temp_s0_4 = FIELD(var_s3, s16, 0);
        temp_s5 = FIELD(var_s3, s16, 2);
        var_s3 += 4;
        func_001B4300(0x14);
        func_001B4380(*D_006D9520);
        switch (var_s2) {
        case 0:
            temp_v1_2 = (DrawObjFull *)&D_00476DD0[D_0048BF60.unk1D];
            temp_v0 = temp_v1_2->unkBB4;
            if (temp_v0 != 0) {
                temp_a0 = func_005D1FF0(((temp_v0 & 0xFFFF) - 1) & 0xFFFF) & 0xFFFF;
                if (temp_a0 != 0x3E7) {
                    temp_v0_2 = (s8 *)F2_func_001C1800(temp_a0);
                    if (temp_v0_2 == NULL) {
                        FIELD(frame, s8, 0xB0) = 0;
                    } else {
                        strcpy((char *)(frame + 0xB0), (const char *)temp_v0_2);
                    }
                } else {
                    FIELD(frame, s8, 0xB0) = 0;
                }
            } else {
                strcpy((char *)(frame + 0xB0), F2_func_001C18A0((s32) temp_v1_2->unkB98));
            }
            break;
        case 1:
            strcpy((char *)(frame + 0xB0), F2_func_001C1A10(D_0048BF60.unkBA + 0xA));
            break;
        case 2:
            if (D_00306590.unk3D == 0) {
                sprintf((char *)(frame + 0xB0), (const char *)F2_D_007525B0, func_0034D570() & 0xFF);
            } else {
                sprintf((char *)(frame + 0xB0), (const char *)D_0070AAC8, func_0034D570() & 0xFF);
            }
            break;
        case 3:
            sprintf((char *)(frame + 0xB0), (const char *)D_0070AAD0, FIELD(temp_s4, s32, 0x54), FIELD((*D_003896A7 + (s32)frame), s8, 0xF8), FIELD(D_0023BEA4, s32, 0x1C0), FIELD(D_0023BEA4, s32, 0x1C4), FIELD(D_0023BEA4, s32, 0x1C8));
            if (*D_003896A6 != 0) {
                func_001B4380(*D_006D9528);
            }
            break;
        case 4:
            temp_v1_3 = FIELD(D_0023BEA4, s32, 0x1CC);
            var_at_2 = temp_v1_3 < 6;
            if (temp_v1_3 >= 6) {
                if (temp_v1_3 < 9) {
                    sprintf((char *)(frame + 0xB0), (const char *)D_0070AAE8, FIELD(&D_0048AC10.unk0[D_0048BF60.unk1D], u8, 0x29C));
                } else {
                    var_at_2 = temp_v1_3 < 6;
                    goto block_41;
                }
            } else {
block_41:
                if (var_at_2 != 0) {
                    sprintf((char *)(frame + 0xB0), (const char *)D_0070AAE8, *D_0048AEA9);
                } else {
                    FIELD(frame, s8, 0xB0) = 0;
                }
            }
            break;
        case 5:
            func_001B4300(0x18);
            sprintf((char *)(frame + 0xB0), (const char *)F2_D_007525E8, *F2_D_0038ADD4, FIELD(temp_s1, s32, 0x2C));
            if (*D_003896A5 != 0) {
                func_001B4380(*D_006D9528);
            }
            break;
        }
        var_a0 = temp_s0_4;
        if (var_s2 != 6) {
            var_a0 = temp_s0_4 - (F2_func_001B6150((char *)(frame + 0xB0)) * 0xA);
        }
        func_001B4320((s32) var_a0, (s32) temp_s5);
        func_001B43C0((u8 *) (frame + 0xB0));
        var_s2 += 1;
    } while ((s32) var_s2 < 6);
    func_001B4380(*D_006D9520);
    func_001B4300(0x12);
    temp_s0_5 = F2_D_00249AAA;
    temp_s1_2 = FIELD(&F2_D_00249AA8, s16, 0);
    if ((FIELD(D_0023BEA4, s32, 0x52C) - FIELD(D_0023BEA4, s8, 0x526)) <= 0) {
        strcpy((char *)(frame + 0xB0), (const char *)FIELD(temp_s4, s8 *, 0x38));
    } else {
        strcpy((char *)(frame + 0x70), (const char *)FIELD(temp_s4, s8 *, 0x3C));
        temp_v0_3 = (s8 *)(func_0010AA28((const char *)(frame + 0x70), 0x3C));
        if (temp_v0_3 != NULL) {
            *temp_v0_3 = 0;
        }
        sprintf((char *)(frame + 0xB0), (const char *)F2_D_007525E0, (frame + 0x70), FIELD(D_0023BEA4, s32, 0x52C) - FIELD(D_0023BEA4, s8, 0x526));
        strcpy((char *)(frame + 0x70), (const char *)FIELD(temp_s4, s8 *, 0x3C));
        temp_v0_4 = (s8 *)(func_0010AA28((const char *)(frame + 0x70), 0x3C));
        var_a1 = temp_v0_4;
        if (temp_v0_4 != NULL) {
            var_a1 = temp_v0_4 + 3;
        }
        strcat((char *)(frame + 0xB0), (const char *)var_a1);
    }
    func_001B4320(temp_s1_2 - (F2_func_001B6150((char *)(frame + 0xB0)) * 9), (s32) temp_s0_5);
    func_001B43C0((u8 *) (frame + 0xB0));
    var_s0_2 = D_006D9A90;
    func_001B4380(*D_006D9520);
    var_s1 = 0;
    do {
        func_001B4300(0x12);
        if (var_s1 >= FIELD(D_0023BEA4, s8, 0x520)) {
            temp_a0_2 = FIELD(var_s0_2, s16, 0);
            temp_a1 = FIELD(var_s0_2, s16, 2);
            var_s0_2 += 4;
            func_001B4320((s32) temp_a0_2, (s32) temp_a1);
            func_001B43C0(FIELD(temp_s4, u8 *, 0x50));
            var_v1 = 0;
            do {
                var_v1 += 1;
                var_s0_2 += 4;
            } while (var_v1 < 5);
        } else {
            temp_s2_2 = FIELD(var_s0_2, s16, 2);
            temp_v1_4 = (DrawObjFull *)&D_00476DD0[FIELD((D_0023BEA4 + var_s1), s8, 0x521)];
            temp_v0_5 = temp_v1_4->unkBB4;
            temp_s3 = FIELD(var_s0_2, s16, 0);
            if (temp_v0_5 != 0) {
                temp_a0_3 = func_005D1FF0(((temp_v0_5 & 0xFFFF) - 1) & 0xFFFF) & 0xFFFF;
                if (temp_a0_3 != 0x3E7) {
                    temp_v0_6 = (s8 *)F2_func_001C1800(temp_a0_3);
                    if (temp_v0_6 == NULL) {
                        FIELD(frame, s8, 0xB0) = 0;
                    } else {
                        strcpy((char *)(frame + 0xB0), (const char *)temp_v0_6);
                    }
                } else {
                    FIELD(frame, s8, 0xB0) = 0;
                }
            } else {
                strcpy((char *)(frame + 0xB0), F2_func_001C18A0((s32) temp_v1_4->unkB98));
            }
            func_001B4320((s32) temp_s3, (s32) temp_s2_2);
            func_001B43C0((u8 *) (frame + 0xB0));
            func_001B4320((s32) FIELD(var_s0_2, s16, 4), (s32) FIELD(var_s0_2, s16, 6));
            temp_s2_3 = var_s1 << 6;
            func_001B43C0((u8 *)(D_0023BEA4 + temp_s2_3 + 0x3A0));
            func_001B4320((s32) FIELD(var_s0_2, s16, 8), (s32) FIELD(var_s0_2, s16, 0xA));
            func_001B43C0((u8 *)(D_0023BEA4 + temp_s2_3 + 0x460));
            func_001B4320((s32) FIELD(var_s0_2, s16, 0xC), (s32) FIELD(var_s0_2, s16, 0xE));
            if (func_0034D0C0(&D_00476DD0[FIELD((D_0023BEA4 + var_s1), s8, 0x521)]) != 0) {
                func_001B43C0(FIELD(temp_s4, u8 *, 0x58));
            } else {
                func_001B43C0(FIELD(temp_s4, u8 *, 0x5C));
            }
            if (FIELD(D_0023BEA4, u8, 0x525) & (1 << var_s1)) {
                func_001B4320((s32) FIELD(var_s0_2, s16, 0x10), (s32) FIELD(var_s0_2, s16, 0x12));
                func_001B43C0(FIELD(temp_s4, u8 *, 0x60));
            }
            func_001B4300(0x10);
            temp_s3_2 = FIELD(var_s0_2, s16, 0x14);
            temp_s2_4 = FIELD(var_s0_2, s16, 0x16);
            temp_v1_5 = FIELD((D_0023BEA4 + (var_s1 * 4)), s32, 0x530);
            var_s0_2 += 0x18;
            if (temp_v1_5 != 2) {
                if (temp_v1_5 != 1) {
                    if (temp_v1_5 != 0) {
                        FIELD(frame, s8, 0xB0) = 0;
                    } else {
                        strcpy((char *)(frame + 0xB0), (const char *)FIELD(temp_s4, s8 *, 0x40));
                    }
                } else {
                    strcpy((char *)(frame + 0xB0), (const char *)FIELD(temp_s4, s8 *, 0x44));
                }
            } else {
                strcpy((char *)(frame + 0xB0), (const char *)FIELD(temp_s4, s8 *, 0x48));
            }
            func_001B4320((s32) temp_s3_2, (s32) temp_s2_4);
            func_001B43C0((u8 *) (frame + 0xB0));
        }
        var_s1 += 1;
    } while (var_s1 < 3);
    func_001AE9C0(0x6C, 1U);
}


void func_005D0370(void) {
    s32 temp_v1;

    func_001AE9C0(0x6C, 0U);
    func_005D1B20(D_006D98A8, 1, 0x30000060U, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0U);
    func_005D1B20(D_006D98A8, 1, 0U, 0);
    func_005D1B20(D_006D9580, 0x16, -1U, 0);
    func_005D1B20(D_006D9688, 2, 0xFFB712FFU, 0);
    func_005D1B20(D_006D96A0, 0xA, -1U, 0);
    func_001B4340(-2);
    func_001B4300(0x12);
    func_001B4370(0);
    func_001B4380(*D_006D9524);
    func_001B4320((s32) D_0023AAA0, (s32) D_0023AAA2);
    func_001B43C0((u8 *)(D_0023BEA4 + 0x320));
    func_001B4320((s32) D_0023AAA4, (s32) D_0023AAA6);
    func_001B43C0((u8 *)(D_0023BEA4 + 0x360));
    temp_v1 = FIELD(D_0023BEA4, s32, 0x1CC);
    if ((temp_v1 >= 0) && (temp_v1 < 0xC)) {
        func_001B4300(0x20);
        func_001B4380((u32) F2_D_00249AB0);
        func_001B4320((s32) FIELD(&F2_D_00249AAC, s16, 0), (s32) FIELD(&F2_D_00249AAC, s16, 2));
        func_001B43C0((u8 *)(F2_func_001C1EC0(FIELD(D_0023BEA4, s32, 0x1CC))));
        func_001B43C0(F2_D_007525A8);
        func_001B4300(0x14);
        func_001B4320(FIELD(&F2_D_00249AAC, s16, 0) + (F2_func_001B6150(F2_func_001C1EC0(FIELD(D_0023BEA4, s32, 0x1CC))) * 0x10) + 0xA, FIELD(&F2_D_00249AAC, s16, 2) + 8);
        func_001B43C0((u8 *)(F2_func_001C1EF0(FIELD(D_0023BEA4, s32, 0x1CC))));
    }
}


void func_005D1940(void) {
    u8 frame[0xC0];
    s32 temp_s1_2;
    s32 temp_s6;
    s32 temp_a1;
    s32 temp_s2;
    s32 temp_s4;
    s32 var_s5;
    s8 *temp_s1;
    s8 *temp_s3;
    u8 *var_s0;

    func_005D0370();
    func_005D1B20(D_006DA0B0, 1, 0xFFB712FFU, 0);
    func_005D1B20(D_006DA0BC, 8, 0xFF2006C0U, 0);
    func_005D1B20(D_006DA11C, 0x20, -1U, 0);
    if (FIELD(D_0023BEA4, s32, 0xBC) > 0) {
        func_005D1B20(D_006DA29C, 1, -1U, 0);
    }
    if ((FIELD(D_0023BEA4, s32, 0xBC) + 8) < FIELD(D_0023BEA4, s32, 0xB8)) {
        func_005D1B20(D_006DA2A8, 1, -1U, 0);
    }
    func_005D2050();
    func_001B4340(-2);
    func_001B4370(0);
    temp_s1 = (s8 *)F2_func_001C1A70(0);
    func_001B4300(0x14);
    func_001B4380(*D_006D9520);
    if (D_00306590.unk3D == 0) {
        sprintf((char *)(frame + 0x80), (const char *)F2_D_00752640, FIELD(temp_s1, s32, 0x30), func_0034D570() & 0xFF);
    } else {
        sprintf((char *)(frame + 0x80), (const char *)F2_D_00752650, FIELD(temp_s1, s32, 0x30), func_0034D570() & 0xFF);
    }
    var_s0 = F2_D_0071C250 + 4;
    func_001B4320((s32) FIELD(F2_D_0071C250, s16, 0), (s32) FIELD(F2_D_0071C250, s16, 2));
    func_001B43C0((u8 *) (frame + 0x80));
    func_001B4300(0x12);
    var_s5 = FIELD(D_0023BEA4, s32, 0xBC);
    temp_s2 = FIELD(D_0023BEA4, s32, 0x1CC);
    temp_s4 = var_s5 + 8;
loop_10:
    if (var_s5 >= temp_s4) {

    } else {
        temp_a1 = FIELD((D_0023BEA4 + (var_s5 * 4)), s32, 0xC0);
        if (temp_a1 != -1) {
            temp_s1_2 = FIELD(var_s0, s16, 0);
            temp_s6 = FIELD(var_s0, s16, 2);
            var_s0 += 4;
            temp_s3 = (s8 *)func_005D1F70(temp_s2, temp_a1);
            func_001B4320((s32) temp_s1_2, (s32) temp_s6);
            func_001B43C0((u8 *) temp_s3);
            var_s5 += 1;
            goto loop_10;
        }
    }
    func_001AE9C0(0x6C, 1U);
}

#endif

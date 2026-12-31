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
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "motion.h"
#include "npc.h"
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
EffectPart *func_00620610(void);
ItemObj *func_005813A0(u8 i);
Npc *func_006510E0(s32 back);
Npc *func_00651810(u16 model);
Npc *func_00651B20(u16 model, u8 high);
Obj250L *func_006508F0(s32 id);
Thing *F2_func_0063E0D0(s32 arg0);
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull *D_0023BF24;
extern DrawObjFull *D_0023BF28;
extern MotionSet D_004948D0;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern f32 **D_006E7C50[];
extern f32 D_00239CD0;
extern f32 D_00239CDC;
extern f32 D_00239D14;
extern f32 D_00239D30;
extern f32 D_00239D50;
extern f32 D_00239DFC;
extern f32 D_00239E2C;
extern f32 D_00239E94;
extern f32 D_0023BF20;
extern f32 F2_D_00249148;
extern f32 F2_D_0024928C;
extern f32 F2_D_0024929C;
extern f32 F2_D_002492A0;
extern f32 F2_D_002492A4;
extern f32 F2_D_00249CF8;
extern f32 F2_D_007201F8[];
extern f32 F2_D_00720200;
extern f32 F2_D_00726F9C[];
extern s16 D_0023BDFC;
extern s16 D_0023BF30;
extern s16 D_003967F4[][0x1E];
extern s16 D_0048AE30[];
extern s16 D_0048AE70[8];
extern s16 D_006DC4A8[];
extern s16 D_006DC4E0[];
extern s16 F2_D_00249CFC;
extern s32 *D_006E7C30[];
extern s32 D_0023AE88;
extern s32 D_0023BED8;
extern s32 D_00389658;
extern s32 D_00389664;
extern s32 D_003967E8[];
extern s32 D_0048AD94;
extern s32 D_006E04E0[];
extern s32 D_006E2480[];
extern s32 F2_D_00720090[];
extern s32 F2_D_00720110[];
extern s32 F2_D_00720130[];
extern s32 F2_D_00720170[];
extern s32 F2_D_00720190[];
extern s32 F2_D_007201B0[];
extern s32 F2_D_007201D0[];
extern s32 F2_D_00720238[];
extern s32 F2_D_00720248[];
extern s32 F2_D_00720258[];
extern s32 F2_D_00720940[];
extern s32 F2_D_0072094C;
extern s32 F2_D_007209F0[];
extern s32 F2_D_00720A40[];
extern s32 F2_D_00720A44;
extern s32 F2_D_00720A4C;
extern s32 F2_D_00721290[];
extern s32 F2_D_007293F8[];
extern s8 D_0023BF2C;
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AFB4[][6];
extern u16 D_0048AFB6[][6];
extern u16 D_006E0650[];
extern u16 D_006E065E[];
extern u16 D_006F17B8[][0x10];
extern u32 D_0023BE14;
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern u8 D_0023AD08[8];
extern u8 D_0023BDF8[4];
extern u8 D_00341EB0[];
extern u8 D_003614F4[];
extern u8 D_003614F6[];
extern u8 D_003614F7[];
extern u8 D_0036150E[];
extern u8 D_00361518[];
extern u8 D_00361528[];
extern u8 D_0036152C[];
extern u8 D_00361530[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x3C];
extern u8 D_003967D8[];
extern u8 D_003967F8[][0x3C];
extern u8 D_003E8230[][0x1170];
extern u8 D_003F3090[0xCC10];
extern u8 D_00476968[];
extern u8 D_0048AE20[0x10];
extern u8 D_0048AE50[0x10];
extern u8 D_0048D990[];
extern u8 D_004A8180[][0x1F44];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 D_004BEEF0[][0x4C];
extern u8 D_006DFAB0[];
extern u8 D_006E06A1[];
extern u8 D_006E2490[];
extern u8 D_006E5945[];
extern u8 D_006F17B2[];
extern u8 D_006F17BA[];
extern u8 D_006F17C4[];
extern u8 D_00710106[];
extern u8 D_00710107[];
extern u8 D_0071A04C[];
extern u8 D_0071A05A[];
extern u8 D_0071A071[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_00249CF0[];
extern u8 F2_D_003463B0[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047972B[];
extern u8 F2_D_00479736[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_0071DFE8[];
extern u8 F2_D_0071DFF0[];
extern u8 F2_D_0071DFF8[];
extern u8 F2_D_0071E008[];
extern u8 F2_D_0071E028[];
extern u8 F2_D_0071E030[];
extern u8 F2_D_0071E038[];
extern u8 F2_D_0071E040[];
extern u8 F2_D_0071E048[];
extern u8 F2_D_0071E050[];
extern u8 F2_D_0071E058[];
extern u8 F2_D_0071E088[];
extern u8 F2_D_0071E090[];
extern u8 F2_D_0071E098[];
extern u8 F2_D_007200A0[];
extern u8 F2_D_007200E0[];
extern u8 F2_D_007200F0[];
extern u8 F2_D_00720100[];
extern u8 F2_D_007201E8[];
extern u8 F2_D_00720210[];
extern u8 F2_D_00720214[];
extern u8 F2_D_00720228[];
extern u8 F2_D_00720268[];
extern u8 F2_D_00720280[];
extern u8 F2_D_00720298[];
extern u8 F2_D_007202A8[];
extern u8 F2_D_007202B8[];
extern u8 F2_D_007202C8[];
extern u8 F2_D_007202E0[];
extern u8 F2_D_007202F0[];
extern u8 F2_D_00720B50[];
extern u8 F2_D_00720B60[];
extern u8 F2_D_007327A0[];
extern u8 F2_D_0073285E[];
extern u8 F2_D_00753730[];
extern u8 F2_D_00753760[];
extern u8 F2_D_00753770[];
extern u8 F2_D_00760633[];
extern void *D_003967EC[][15];
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
f32 func_00191B50(f32 y, f32 x);
s16 func_00579590(Thing *t, s8 who);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1240(DrawObjFull *o);
s16 func_00650890(s16 id);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_005A7530(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_005A8320(DrawObjFull *arg0);
s32 F2_func_0063C250(void *arg0, f32 fparg0);
s32 F2_func_00654140(u8 *arg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_006595B0(Thing *arg0, DrawObjFull *arg1);
s32 F2_func_006597A0(Thing *arg0, DrawObjFull *arg1);
s32 F2_func_00659990(Thing *arg0, DrawObjFull *arg1);
s32 F2_func_0065A100(Thing *arg0);
s32 F2_func_0065A2B0(u8 *arg0);
s32 F2_func_0065A490(Thing *arg0, DrawObjFull *arg1);
s32 F2_func_0065A590(u8 *arg0);
s32 F2_func_0065A7E0(u8 *arg0);
s32 F2_func_0065AC00(u8 *arg0);
s32 F2_func_0065B0A0(u8 *arg0);
s32 F2_func_0065B2C0(u8 *arg0);
s32 F2_func_0065B580(u8 *arg0);
s32 F2_func_006634C0(s32 arg0, s32 arg1);
s32 F2_func_00663960(s32 arg0, s32 arg1);
s32 func_001AF0A0(void);
s32 func_001AF110(s32 i);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00347340(DrawObjFull *o, s8 table, s32 index);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_005780F0(Thing *t);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item);
s32 func_005DE250(void);
s32 func_00620530(Obj250L *p);
s32 func_0062E0F0(DrawObjFull *obj);
s32 func_00635970(DrawObjFull *o);
s32 func_00636E80(DrawObjFull *o);
s32 func_006371D0(DrawObjFull *o, u8 level);
s32 func_00650150(DrawObjFull *o, u8 *m);
s32 func_00650200(s16 id, f32 *m, f32 *pos, s16 *rot);
s32 func_006511E0(Npc *n);
s32 func_00651EF0(void);
s32 func_00652AC0(s32 i, s32 scenario);
s32 func_00655FD0(Thing *t);
s32 F2_func_0065AB10(u8 *arg0, u8 *arg1);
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
s8 func_00650AE0(Obj250L *p, EffectPart *e, s16 n, s16 flags);
s8 func_00659E20(Thing *t);
u16 func_00631F50(DrawObjFull *o);
u8 func_005A6E30(DrawObjFull *o, f32 speed);
u8 func_00630FC0(DrawObjFull *o);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00637150(DrawObjFull *o);
u8 func_00651E70(void);
u8 func_006BC9D0(DrawObjFull *obj);
void *func_00551820(u8 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_001DADF0(void);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_00557760(u8 *arg0);
void F2_func_00557820(u8 *arg0);
void F2_func_0058A460(s32 arg0);
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
void F2_func_005A7CF0(DrawObjFull *arg0, s32 arg1);
void F2_func_005A8840(void);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_0064FEE0(DrawObjFull *arg0);
void F2_func_00650B80(DrawObjFull *arg0);
void F2_func_006516C0(DrawObjFull *arg0);
void F2_func_00651A50(DrawObjFull *arg0);
void F2_func_00652080(DrawObjFull *arg0);
void F2_func_00653730(u8 *arg0);
void F2_func_006537A0(u8 *arg0);
void F2_func_006538F0(u8 *arg0);
void F2_func_00653900(Thing *arg0);
void F2_func_00653E60(u8 *arg0);
void F2_func_00653E70(u8 *arg0);
void F2_func_00653F50(u8 *arg0);
void F2_func_00654000(u8 *arg0);
void F2_func_006541C0(Thing *arg0);
void F2_func_006544C0(u8 *arg0);
void F2_func_00654900(Thing *arg0);
void F2_func_00654A80(Thing *arg0);
void F2_func_00654B50(Thing *arg0);
void F2_func_00654D70(Thing *arg0);
void F2_func_00654FD0(Thing *arg0);
void F2_func_00655070(Thing *arg0);
void F2_func_00655440(Thing *arg0);
void F2_func_006555E0(Thing *arg0);
void F2_func_00655A30(Thing *arg0);
void F2_func_00655D20(Thing *arg0);
void F2_func_00655F50(Thing *arg0);
void F2_func_00656080(Thing *arg0);
void F2_func_006561C0(Thing *arg0);
void F2_func_006562A0(Thing *arg0);
void F2_func_00656420(Thing *arg0);
void F2_func_00656530(Thing *arg0);
void F2_func_006567C0(Thing *arg0);
void F2_func_00656BF0(Thing *arg0);
void F2_func_00656CA0(Thing *arg0);
void F2_func_00656E00(Thing *arg0);
void F2_func_00656EC0(Thing *arg0);
void F2_func_00656FE0(Thing *arg0);
void F2_func_00657120(Thing *arg0);
void F2_func_006571B0(Thing *arg0);
void F2_func_00657410(Thing *arg0);
void F2_func_006574B0(Thing *arg0);
void F2_func_00657550(Thing *arg0);
void F2_func_006575E0(Thing *arg0);
void F2_func_00657680(Thing *arg0);
void F2_func_006577B0(Thing *arg0);
void F2_func_006578A0(Thing *arg0);
void F2_func_00657A80(Thing *arg0);
void F2_func_00657BE0(Thing *arg0);
void F2_func_00657D70(Thing *arg0);
void F2_func_00658000(Thing *arg0);
void F2_func_006580D0(Thing *arg0);
void F2_func_006582F0(Thing *arg0);
void F2_func_00658550(Thing *arg0);
void F2_func_00658700(Thing *arg0);
void F2_func_00658A80(u8 *arg0);
void F2_func_00658B00(u8 *arg0);
void F2_func_00658B50(u8 *arg0);
void F2_func_00658BA0(u8 *arg0);
void F2_func_00658C20(u8 *arg0);
void F2_func_00658CF0(Thing *arg0, DrawObjFull *arg1);
void F2_func_00658DD0(Thing *arg0, DrawObjFull *arg1);
void F2_func_00658F80(Thing *arg0, DrawObjFull *arg1);
void F2_func_006590A0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006590F0(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_00659C90(u8 *arg0);
void F2_func_00659EA0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_00659FD0(Thing *arg0);
void F2_func_0065A670(u8 *arg0, s32 arg1);
void F2_func_0065AA20(u8 *arg0);
void F2_func_0065ACF0(u8 *arg0);
void F2_func_0065B4E0(u8 *arg0);
void F2_func_0065B640(u8 *arg0);
void F2_func_0065B660(u8 *arg0);
void F2_func_0065B730(Thing *arg0, f32 fparg0);
void F2_func_0065BE00(Thing *arg0, f32 fparg0);
void F2_func_0065C450(DrawObjFull *arg0, f32 fparg0);
void F2_func_0065C9F0(s32 arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0);
void F2_func_0065CA90(s32 arg0, DrawObjFull *arg1, f32 fparg0, f32 fparg1);
void F2_func_00661020(u8 *arg0);
void F2_func_00666F60(s32 arg0, DrawObjFull *arg1, f32 fparg0);
void F2_func_00668430(Thing *arg0);
void F2_func_00668F80(Thing *arg0);
void F2_func_006F80B0(s32 a0);
void F2_func_00713AC0(s32 a0);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_001B7310(DrawObjFull *o, s32 se);
void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out);
void func_005406B0(s32 row, s32 bit, s32 col);
void func_00540970(u32 n);
void func_00540A30(u8 room, u8 door, s32 n);
void func_00548470(Thing *t, f32 *pos, s16 wait);
void func_005516D0(DrawObjFull *o);
void func_00556A00(DrawObjFull *o);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_0055D070(void *a, void *b, f32 frame_);
void func_00577CA0(Thing *t, u8 motion);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00578F00(s32 frame, Thing *t, s32 wet, s32 dry, s32 pair, f32 speed);
void func_00579170(s32 frame, Thing *t, f32 speed);
void func_005792F0(s32 frame, Thing *t, f32 speed);
void func_00579340(s32 frame, Thing *t, s32 sound, f32 speed);
void func_005793B0(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_0058DBD0(Npc *n, Vec3 *to, s32 a);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A69B0(DrawObjFull *o, u8 a);
void func_005BB7C0(u8 slot, u8 model, u8 a, u8 b);
void func_005C15E0(DrawObjFull *p);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005DE2C0(f32 *pos, s16 rot, s16 wait);
void func_005E91A0(Npc *n);
void func_005E9390(DrawObjFull *o);
void func_005F4B30(u8 slot);
void func_00621540(Obj250L *p);
void func_0062CDA0(DrawObjFull *o);
void func_0062D2C0(void *o);
void func_0062F9B0(DrawObjFull *o, u8 mode);
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00634670(DrawObjFull *o);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00635920(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
void func_00636C70(DrawObjFull *o, u8 how);
void func_00638790(DrawObjFull *o);
void func_006399A0(DrawObjFull *obj);
void func_00648630(DrawObjFull *o);
void func_006488C0(DrawObjFull *o);
void func_00648FE0(DrawObjFull *o);
void func_006493D0(DrawObjFull *o);
void func_00649C90(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064D140(s32 to, u8 *m, s32 own);
void func_0064E600(s32 i, s32 take, s16 value);
void func_0064E940(s8 a, s8 b, s8 c, s16 d);
void func_0064E9F0(void);
void func_0064EE90(void);
void func_0064EF20(void);
void func_0064F1D0(u8 room, u8 door, s32 n);
void func_0064F5C0(s32 to, u8 *m);
void func_0064F690(u8 type, s16 id);
void func_00650800(Obj250L *p, u16 id, s16 variant);
void func_00650960(Obj250L *p);
void func_00650DE0(Obj250L *p);
void func_00651040(void);
void func_00651660(void);
void func_006530F0(void *t, u8 a, u8 b);
void func_006531C0(u8 *m);
void func_00653870(Thing *t, f32 speed);
void func_00655B10(Thing *t);
void func_00656F60(Thing *t);
void func_00657070(Thing *t);
void func_006571A0(Thing *t);
void func_00657CD0(Thing *t);
void func_00658520(Thing *t);
void func_00658630(Thing *t);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00658830(Thing *t, u8 i);
void func_00659040(Thing *t);
void func_00659410(Thing *t);
void func_006594D0(Thing *t);
void func_00659BF0(Thing *t);
void func_00659C50(Thing *t);
void func_00659FE0(Thing *t);
void func_0067E290(u8 slot);
void func_00689E50(Npc *n);
void func_0068B630(Npc *n);
void func_0068FB70(Npc *n);
void func_00690670(Npc *n);
void func_00692080(Npc *n);
void func_00692D80(Npc *n);
void func_006A4700(Npc *n);
void func_006AD4C0(s32 who);
void func_006BA8D0(Npc *n);

void F2_func_0064FEE0(DrawObjFull *arg0) {
    u8 frame[0x30];

    Thing *temp_v0;

    FIELD((frame + 0x28), s16, 0) = arg0->unk90;
    FIELD((frame + 0x28), s16, 2) = (s16)arg0->unk92;
    FIELD((frame + 0x28), s16, 4) = (s16)arg0->unk94;
    FIELD((frame + 0x28), s16, 6) = (s16)arg0->unk96;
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
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk54F = 0x80;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        if (arg0->unkCDC != 0xFF) {
            temp_v0 = F2_func_0063E0D0((s32)arg0->unkCDC);
            if (temp_v0 == NULL) {
                arg0->unkCDC = 0xFF;
                arg0->unkC4E = 0;
                arg0->unkC = 0;
                if (arg0->kind == D_0048BF60.unk1D) {
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                } else {
                    arg0->act[0] = 2;
                    arg0->act[1] = 1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                }
                return;
            }
            func_00346E40(arg0, 0xB, temp_v0, (u16)temp_v0->unk551, (s16 *)(frame + 0x28));
            switch (arg0->type) {
            case 0:
                if ((func_001AF4D0() != 0) && (arg0->isNpc == 0)) {
                case 1:
                    func_00634580(&arg0->unkBC8, &arg0->unkBC8, (const s16 *)(frame + 0x28), 1.0f, 4.0f);
                    if (arg0->unkBC8 >= 0x2001) {
                        arg0->unkBC8 = 0x2000;
                    }
                    if (arg0->unkBC8 < -0x2000) {
                        arg0->unkBC8 = -0x2000;
                    }
                }
                break;
            }
            arg0->unkC = (D_00306590.unkC == 0) ? 0xA : 5;
            arg0->unkC4E = (s16)(s16)(s64)((FIELD(frame, u16, 0x2A) - (u16)arg0->unk92) / (s16)arg0->unkC);
        case 1:
            arg0->act[2] += 1;
            if (arg0->unkC != 0) {
                arg0->unkC--;
                arg0->unk92 += arg0->unkC4E;
                if (arg0->unkC == 0) {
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
            }
            return;
        }
        arg0->unkC4E = 0;
        arg0->unkC = 0;
        if (arg0->kind == D_0048BF60.unk1D) {
            arg0->act[0] = 2;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
        } else {
            arg0->act[0] = 2;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
        }
        break;
    case 2:
        if ((arg0->unkC != 0) && (arg0->unkC = arg0->unkC - 1, arg0->unk92 += arg0->unkC4E, (arg0->unkC == 0))) {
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
        }
        break;
    }
}


void F2_func_006516C0(DrawObjFull *arg0) {
    s32 temp_a1_3;
    u8 temp_a1;

    u8 temp_a1_2;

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
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->unk54F = 0x80;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->unkD32 = 1;
        func_00635920(arg0);
        NO_STEP(arg0);
        arg0->unkBC8 = 0;
        arg0->act[2] = 1;
    case 1:
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, -10.0f, (s16 *) F2_D_0071E090);
        if (arg0->kind == D_0048BF60.unk1D) {
            arg0->act[2] += 1;
            return;
        }
        break;
    case 2:
    case 3:
    case 5:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) == 1) {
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
        temp_a1_2 = arg0->unkF4[0x22];
        if (temp_a1_2 != 0) {
            arg0->unkF4[0x22] = 0;
            if ((arg0->unkF4[0x23] == 0xFF) && (arg0->unkF4[0x24] == 0xFF) && (arg0->unkF4[0x25] == 0xFF) && (arg0->unkF4[0x26] == 0xFF)) {
                temp_a1_3 = temp_a1_2 & 0xFF;
                if (temp_a1_3 != 2) {
                    if (temp_a1_3 != 1) {
                        return;
                    }
                    arg0->unkF4[0x21] |= 1;
                    if (arg0->act[2] < 4) {
                        arg0->act[2] = 0xA;
                        return;
                    }
                    arg0->act[0] = 2;
                    arg0->act[1] = 0x24;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    arg0->act[3] = 1;
                    func_0064C620(arg0, 1);
                    return;
                }
            } else {
                if (arg0->act[2] < 4) {
                    arg0->act[2] = 0xA;
                    return;
                }
                arg0->act[0] = 2;
                arg0->act[1] = 0x24;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                arg0->act[3] = 1;
                func_0064C620(arg0, 1);
            }
        }
        break;
    case 4:
        arg0->act[2] = 5;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 4.0f, (s16 *) F2_D_0071E088);
        break;
    case 0xA:
        arg0->act[2] = temp_a1 + 1;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E098);
        break;
    case 0xB:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) == 1) {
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
        break;
    }
}


void F2_func_00651A50(DrawObjFull *arg0) {
    s32 temp_s0;
    s32 var_s0;
    u32 temp_s3;
    u8 temp_a0;
    u8 temp_s1;
    u8 temp_s2;
    u8 var_v1;

    switch ((func_00635970(arg0) & 0xFF)) {
    case 1:
        arg0->act[2] = 0;
    default:
        arg0->unkCA8 = func_005C1240(arg0);
        temp_s3 = D_006E5940[(u16)arg0->unkCA8].flags;
        temp_s2 = FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0);
        temp_s0 = temp_s3 & 2;
        temp_s1 = arg0->unkBCD;
        if (temp_s0 != 0) {
            if (arg0->unkBC8 == 0) {
                var_v1 = 1;
                goto block_16;
            }
            if (arg0->unkBC8 > 0) {
                arg0->unkBCD = 0;
            } else {
                var_v1 = 2;
                goto block_16;
            }
        } else {
            if (func_00191A70((f32)arg0->unkBC8) <= (f32)0x1555) {
                var_v1 = 1;
                goto block_16;
            }
            var_v1 = 2;
            if (arg0->unkBC8 > 0) {
                arg0->unkBCD = 0;
            } else {
block_16:
                arg0->unkBCD = var_v1;
            }
        }
        temp_a0 = arg0->act[2];
        switch (temp_a0) {
        case 0:
            arg0->act[2] = 0xA;
            arg0->unk54F = 0x80;
            arg0->unkD10[0] = 1;
            func_00635950(arg0);
            arg0->unkBA8 = 1.0f;
            arg0->unkBA4 &= ~0x800;
            arg0->unk520 = 0;
        case 0xA:
            func_0055C520((Thing *) arg0);
            if (temp_s0 != 0) {
                func_005A69B0(arg0, 2);
                if (F2_func_005A8320(arg0) != 0) {
                    func_0055BE60(arg0, 0, 1.0f);
                }
            } else {
                func_005A4490(arg0, (s32)FIELD(((arg0->unkBCD * 2) + (D_006F17B2 + ((temp_s2 & 0xFFFF) << 5))), s16, 0), 0.0f, 10.0f);
            }
            func_0055C4E0((Thing *) arg0);
            arg0->act[2] += 1;
            arg0->act[3] = 0;
            break;
        case 0xB:
            if (temp_s0 != 0) {
                func_005A6E30(arg0, 1.0f);
                func_0055BE60(arg0, 0, 1.0f);
            } else {
                func_0055C030((Thing *) arg0, 1.0f);
            }
            F2_func_00557820((u8 *) arg0);
            F2_func_005A8320(arg0);
            F2_func_00557760((u8 *) arg0);
            F2_func_005A8840();
            if (arg0->unkBCD != (temp_s1 & 0xFF)) {
                arg0->act[2] = 0xA;
            } else {
                return;
            }
            break;
        case 0x14:
            if (*D_003967F4[arg0->unkC7C] == 0) {
                if (arg0->kind != D_0048BF60.unk1D) {
                    if (arg0->type == 1) {
                        func_001B7310(arg0, 1);
                        arg0->act[2] = 0xA;
                        return;
                    }
                    arg0->unkD10[0] = 4;
                    if (temp_s0 != 0) {
                        func_005A69B0(arg0, 1);
                        if (temp_s3 & 8) {
                            func_0055C4E0((Thing *) arg0);
                        }
                        func_0055BE60(arg0, 0, 1.0f);
                    } else {
                        func_005A4490(arg0, (s32)FIELD(((arg0->unkBCD * 2) + (D_006F17B2 + ((temp_s2 & 0xFFFF) << 5))), s16, 0), 0.0f, 10.0f);
                    }
                    arg0->unkBA0 |= 0x80000000;
                    func_0062CDA0(arg0);
                    arg0->unkC = 0;
                    arg0->act[2] += 1;
                    break;
                }
                func_001B7310(arg0, 1);
                arg0->act[2] = 0xA;
                return;
            }
            arg0->unkD10[0] = 4;
            if (temp_s0 != 0) {
                func_005A69B0(arg0, 1);
                if (temp_s3 & 8) {
                    func_0055C4E0((Thing *) arg0);
                }
                func_0055BE60(arg0, 0, 1.0f);
            } else {
                func_005A4490(arg0, (s32)FIELD(((arg0->unkBCD * 2) + (D_006F17B2 + ((temp_s2 & 0xFFFF) << 5))), s16, 0), 0.0f, 10.0f);
            }
            arg0->unkBA0 |= 0x80000000;
            func_0062CDA0(arg0);
            arg0->unkC = 0;
            arg0->act[2] += 1;
            break;
        case 0x15:
            if (temp_s0 != 0) {
                var_s0 = func_005A6E30(arg0, 1.0f) & 0xFF;
                func_0055BE60(arg0, 0, 1.0f);
            } else {
                var_s0 = func_0055C030((Thing *) arg0, 1.0f) & 0xFF;
            }
            F2_func_00557820((u8 *) arg0);
            F2_func_005A8320(arg0);
            F2_func_00557760((u8 *) arg0);
            F2_func_005A8840();
block_59:
            if (!(temp_s3 & 8)) {
                if ((var_s0 & 0xFF) == 1) {
                    arg0->unkBA8 = 1.0f;
                    arg0->act[2] = 0xA;
                    return;
                }
            } else {
                if ((var_s0 & 0xFF) == 1) {
                    if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 8) {
                        func_005A69B0(arg0, 1);
                    }
                    arg0->act[2] = 0x15;
                }
                if (arg0->unkC++ >= 3) {
                    arg0->unkBA0 |= 0x80000000;
                    func_0062CDA0(arg0);
                    if (arg0->act[3] < 0xFF) {
                        arg0->act[3]++;
                    }
                    arg0->unkC = 0;
                }
            }
            break;
        case 0x16:
            arg0->act[2] = temp_a0 + 1;
            F2_func_005A7CF0(arg0, 1);
            var_s0 = func_005A6E30(arg0, 1.0f) & 0xFF;
            goto block_59;
        case 0x17:
            var_s0 = func_005A6E30(arg0, 1.0f) & 0xFF;
            func_0055BE60(arg0, 0, 1.0f);
            goto block_59;
        }
        break;
    case 2:
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *) arg0);
        func_0064C620(arg0, 1);
        break;
    }
}


void F2_func_00652080(DrawObjFull *arg0) {
    f32 var_f20;
    u8 temp_a0_2;
    u8 temp_a1;

    u8 var_v1;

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
        var_v1 = 1;
        if (func_00191A70((f32)arg0->unkBC8) <= (f32)0x1555) {
            goto block_7;
        }
        var_v1 = 2;
        if (arg0->unkBC8 > 0) {
            arg0->unkBCD = 0;
        } else {
block_7:
            arg0->unkBCD = var_v1;
        }
        if ((arg0->act[2] > 0) && (arg0->act[2] < 0xD)) {
            temp_a1 = arg0->unkF4[0x22];
            if (temp_a1 != 0) {
                arg0->unkF4[0x22] = 0;
                if ((arg0->unkF4[0x23] == 0xFF) && (arg0->unkF4[0x24] == 0xFF) && (arg0->unkF4[0x25] == 0xFF) && (arg0->unkF4[0x26] == 0xFF)) {
                    switch ((temp_a1 & 0xFF)) {
                    case 2:
                        break;
                    case 1:
                        arg0->act[2] = 0x14;
                        arg0->unkF4[0x21] |= 1;
                        if ((arg0->type == 0) && (arg0->kind == D_0048BF60.unk1D)) {
                            arg0->unkBA0 |= 0x80000000;
                            func_0062CDA0(arg0);
                        }
                        break;
                    }
                } else if ((arg0->type == 0) && (arg0->kind == D_0048BF60.unk1D)) {
                    arg0->unkBA0 |= 0x80000000;
                    func_0062CDA0(arg0);
                }
            }
        }
        temp_a0_2 = arg0->act[2];
        switch (temp_a0_2) {
        case 0:
            arg0->act[2] = 1;
            arg0->unk54F = 0x80;
            arg0->unkD10[0] = 1;
            func_00635920(arg0);
            arg0->unkBA8 = 1.0f;
            arg0->unkD32 = 1;
            arg0->act[3] = 6;
            arg0->unkC = 0;
        case 1:
            arg0->act[2] += 1;
            arg0->unkF4[0x21] |= 1;
            if ((arg0->unkBCD != 2) && (arg0->unkBCD != 1) && (arg0->unkBCD != 0)) {
            } else if (arg0->act[3] != 6) {
                func_005A4880(arg0, 14.0f, 10.0f, (s16 *) F2_D_0071DFE8);
            } else if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 4) {
                func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071DFE8);
            } else {
                func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E008);
            }
            if (func_001AF540(arg0) == 1) {
                D_00389695[0] = 1;
                D_00389658 += 1;
                return;
            }
            break;
        case 2:
        case 5:
        case 0xC:
            if ((s8)func_0055C030((Thing *) arg0, arg0->unkBA8) == 1) {
                arg0->unkF4[0x21] |= 1;
                func_00556A00(arg0);
                return;
            }
            break;
        case 3:
            func_0055C030((Thing *) arg0, arg0->unkBA8);
            if (!(arg0->unk1E4 < 40.0f)) {
                arg0->act[2] = 4;
                if (arg0->act[3] != 0) {
                    arg0->act[3]--;
                }
                func_0064C620(arg0, 1);
                return;
            }
            break;
        case 4:
            arg0->act[2] = temp_a0_2 + 1;
            arg0->unkF4[0x21] |= 1;
            switch (arg0->unkBCD) {
            case 0:
            case 1:
            case 2:
                func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071DFF0);
                break;
            }
            if (func_001AF540(arg0) == 1) {
                D_00389695[0] = 1;
                D_00389658 += 1;
                return;
            }
            break;
        case 6:
            func_0055C030((Thing *) arg0, arg0->unkBA8);
            if (!(arg0->unk1E4 < 28.0f)) {
                arg0->act[2] = 1;
                if (arg0->act[3] != 0) {
                    arg0->act[3]--;
                }
                func_0064C620(arg0, 1);
                return;
            }
            break;
        case 0xA:
        case 0xB:
            switch (temp_a0_2) {
            case 0xA:
                if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 5) {
                    if (arg0->act[3] != 6) {
                        goto block_75;
                    }
                    var_f20 = 66.0f;
                } else {
block_75:
                    var_f20 = 40.0f;
                }
                break;
            default:
            case 0xB:
                var_f20 = 28.0f;
                break;
            }
            func_0055C030((Thing *) arg0, arg0->unkBA8);
            if (!(arg0->unk1E4 < var_f20)) {
                arg0->act[2] = 0xC;
                arg0->unkF4[0x21] |= 1;
                if ((arg0->unkBCD != 2) && (arg0->unkBCD != 1) && (arg0->unkBCD != 0)) {
                    return;
                }
                func_005A4880(arg0, 0.0f, -20.0f, (s16 *) F2_D_0071DFF8);
                return;
            }
            break;
        case 0x14:
            arg0->act[2] = temp_a0_2 + 1;
            arg0->unkF4[0x21] |= 1;
            func_005A4490(arg0, 0x302F, 0.0f, 6.0f);
            return;
        case 0x15:
            if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
                func_00556A00(arg0);
            }
            break;
        }
    }
}


void F2_func_00653730(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 0x17;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, u8, 0xC9E) = 0;
    ((s16 (*)(u8 *)) F2_D_00720090[FIELD(arg0, u8, 8)])(arg0);
    if (FIELD(arg0, u8, 0xC9E) == 0) {
        F2_func_00653E70(arg0);
    }
}


void F2_func_006537A0(u8 *arg0) {
    DrawObjFull *var_s0;

    DrawObjFull *var_s1;

    var_s1 = D_0023BDF4;
    FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
    var_s0 = NULL;
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x309);
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0x54F) = 1;
    FIELD(arg0, u8 *, 0x1A8) = F2_D_007200A0;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    FIELD(arg0, s8, 0xCE4) = 0xFF;
    FIELD(arg0, s8, 0xCE7) = 0xFF;
    FIELD(arg0, s8, 0xCE6) = 0xC0;
    FIELD(arg0, s8, 0xCE5) = 0xC0;
loop_5:
    if (var_s1 != NULL) {
        if ((var_s1->active != 0) && (var_s1->kind == 0x40)) {
            var_s0 = var_s1;
        } else {
            var_s1 = var_s1->next;
            goto loop_5;
        }
    }
    FIELD(arg0, DrawObjFull *, 0x24) = var_s0;
    if (var_s0 == NULL) {
        FIELD(arg0, u8, 8) = 3;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        goto block_10;
    }
    FIELD(arg0, u8, 0x550) = (u8)var_s0->unk554[0];
    FIELD(arg0, u8, 0x33) = (u8)var_s0->unk31[2];
    if (FIELD((D_0071A075 + (var_s0->unkB98 * 0x60)), u8, 0) & 1) {
        FIELD(arg0, u8, 8) = 3;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
block_10:
        FIELD(arg0, s8, 9) = 0;
    }
}


void F2_func_006538F0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0xC9E) = 1;
}


void F2_func_00653900(Thing *arg0) {
    u8 frame[0x40];
    f32 *temp_a0;
    f32 *temp_a0_2;
    f32 var_f0;
    f32 var_f2;
    u8 temp_v1;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 == NULL) {
        arg0->act[1] = 0xFF;
    }
    temp_v1 = arg0->act[1];
    temp_a0 = arg0->pos;
    if (temp_v1 != 4) {
        temp_a0_2 = arg0->pos;
        switch (temp_v1) {
        default:
            arg0->visible = 0;
            arg0->parts[0x21] |= 1;
            arg0->act[0] = 1;
            arg0->act[3] = 0;
            arg0->act[2] = 0;
            arg0->act[1] = 0;
            break;
        case 0:
            arg0->act[1] = temp_v1 + 1;
            arg0->visible = 0;
            arg0->unkC82 = 1;
            arg0->unkC3C = 1.0f;
            if (FIELD(temp_s0, u8, 8) == 2) {
                if (FIELD(temp_s0, u8, 9) == 6) {
                    arg0->unkC37 &= 1;
                    arg0->unkC36 = (s8)(arg0->act[3] % 6);
                    arg0->pos[0] = (f32)0x3AFC;
                    arg0->pos[1] = (f32) -0xA8C;
                    if ((s32)(u8)arg0->unkC36 >= 0) {
                        var_f2 = (f32)(u8)arg0->unkC36;
                    } else {
                        var_f2 = 2.0f * (f32)(((u8)arg0->unkC36 >> 1) | ((u8)arg0->unkC36 & 1));
                    }
                    arg0->pos[2] = (f32)0x73A + (150.0f * var_f2);
                    arg0->rot[1] = -0x4000;
                    arg0->unkC = FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0) * 0xA;
                } else {
                    goto block_15;
                }
            } else {
block_15:
                arg0->act[1] = 0xFF;
            }
            break;
        case 1:
            arg0->unkC82 = 1;
            arg0->unkC--;
            if (arg0->unkC < 0) {
                arg0->act[1] += 1;
                arg0->visible = 1;
                func_0055C520(arg0);
                func_0055BC70(arg0, 0.0f, 0x64, 0.0f);
                func_0055C4E0(arg0);
                arg0->parts[0x21] &= 0xFE;
                func_005A9960(arg0, 0x23, 1);
                arg0->unkE = 5;
                arg0->unkCC = 0.0f;
                arg0->unkD0 = 0.0f;
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                arg0->unkD4 = ((f32)0x2EE / arg0->layers[0].unk4) * var_f0;
                arg0->unkC0[0] = arg0->unkCC;
                arg0->unkC0[1] = arg0->unkD0;
                arg0->unkC0[2] = arg0->unkD4;
                func_00191590(arg0->unkC0, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            }
            break;
        case 2:
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->unkC0));
            if ((s8)func_0055C030(arg0, 1.0f) == 2) {
                arg0->unkE--;
                if (arg0->unkE <= 0) {
                    arg0->act[1] += 1;
                    arg0->unkE = 1;
                    arg0->rot[1] = (arg0->unkC37 == 0) ? -0x4800 : -0x3800;
                    arg0->unkC0[0] = arg0->unkCC;
                    arg0->unkC0[1] = arg0->unkD0;
                    arg0->unkC0[2] = arg0->unkD4;
                    func_00191590(arg0->unkC0, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
                }
            }
            break;
        case 3:
            func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) arg0->unkC0));
            if ((s8)func_0055C030(arg0, 1.0f) == 2) {
                arg0->unkE--;
                if (arg0->unkE <= 0) {
                    arg0->act[1] += 1;
                    arg0->rot[1] = -0x4000;
                    arg0->unkC0[0] = arg0->unkCC;
                    arg0->unkC0[1] = arg0->unkD0;
                    arg0->unkC0[2] = arg0->unkD4;
                    func_00191590(arg0->unkC0, (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
                }
            }
            break;
        }
    } else {
        func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) arg0->unkC0));
        if (arg0->pos[0] < (f32)0x1996) {
            arg0->act[1] = 0xFF;
        }
        func_0055C030(arg0, 1.0f);
    }
    if (arg0->visible != 0) {
        if (temp_s0 != NULL) {
            if (func_00543460((DrawObjFull *) arg0, 0, 2.0f, 1.0f) != 0) {
                FIELD((frame + 0x30), u128, 0) = (u128)FIELD(F2_D_007200E0, u128, 0);
                func_001B79B0(arg0, 0x1E, 0);
                F2_func_005B2850(0x92, arg0->mtx, NULL, 0, (frame + 0x30), D_00239E2C * arg0->scale[1]);
            }
            if (func_005780F0(arg0) != 0) {
                func_001B79B0(arg0, 0x1D, 0);
            }
        }
    }
    F2_func_00653F50((u8 *)arg0);
}


void F2_func_00653E60(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0xC9E) = 1;
}


void F2_func_00653E70(u8 *arg0) {
    u8 frame[0xB0];
    Vec3 v;

    f32 temp_f0;

    func_0018F7C0((f32 *)(frame + 0x60));
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)(frame + 0x60));
    func_0018F830(0.0f, FIELD(arg0, f32, 0xC58), 0.0f, (f32 *)(frame + 0x20));
    func_00190DB0((f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
    func_001913A0(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0x4E4), (const f32 *)(frame + 0x60));
    temp_f0 = v.x * FIELD(arg0, f32, 0xF0);
    v.x = temp_f0;
    v.y *= FIELD(arg0, f32, 0xF0);
    v.z *= FIELD(arg0, f32, 0xF0);
    FIELD(arg0, f32, 0x38) += temp_f0;
    FIELD(arg0, f32, 0x3C) += v.y;
    FIELD(arg0, f32, 0x40) += v.z;
}


void F2_func_00653F50(u8 *arg0) {
    if (((s32)D_00306590.unk1A >= 0x15) && ((s32)D_00306590.unk1A < 0x18)) {
        if (D_0048AD90[(s32)D_00306590.unk1C >> 5] & (1 << (D_00306590.unk1C & 0x1F))) {
            FIELD(arg0, s8, 1) = 0;
            FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
            FIELD(arg0, s8, 8) = 1;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 9) = 0;
        }
    } else if ((D_00306590.unk1A == 0xA) && (D_00306590.unk1C == 0x20) && (*D_003AEF55 == 3)) {
        FIELD(arg0, s8, 1) = 0;
    }
}


void F2_func_00654000(u8 *arg0) {
    u8 frame[0x20];
    DrawObjFull *var_v1;
    s32 var_a1;
    s32 var_at;
    s8 *temp_a6;
    s8 temp_a6_2;

    s8 temp_a7;

    FIELD((frame + 0x10), s64, 0) = (s64)FIELD(F2_D_007200F0, s64, 0);
    FIELD((frame + 0x10), f32, 8) = (f32)FIELD(F2_D_007200F0, f32, 8);
    FIELD((s32)frame, s64, 0) = (s64)FIELD(F2_D_00720100, s64, 0);
    FIELD((s32)frame, f32, 8) = (f32)FIELD(F2_D_00720100, f32, 8);
    var_v1 = D_0023BDF4;
    var_a1 = 0;
    if (FIELD(arg0, u8, 5) != 2) {
        return;
    }
loop_10:
    if (var_v1 != NULL) {
        var_at = var_a1 < 4;
        if (var_v1->active != 0) {
            if ((var_v1->kind == 0x3F) && (var_v1->visible == 0) && (var_v1->act[0] == 1)) {
                temp_a6 = (s8 *)(var_a1 + ((FIELD(arg0, u8, 0xBBB) * 4) + (s32)frame));
                temp_a7 = FIELD(temp_a6, s8, 0x10);
                var_a1 += 1;
                temp_a6_2 = FIELD(temp_a6, s8, 0);
                var_v1->unk38[0] = (f32)0x3AFC;
                var_v1->unk38[1] = (f32) -0xA8C;
                var_v1->unk38[2] = (f32)0x73A + (150.0f * (f32)temp_a6_2);
                var_v1->unk92 = -0x4000;
                var_v1->act[0] = 2;
                var_v1->act[1] = 0;
                var_v1->act[2] = (u8)temp_a7;
                var_v1->act[3] = (u8)temp_a6_2;
            }
            var_at = var_a1 < 4;
        }
        if (var_at != 0) {
            var_v1 = var_v1->next;
            goto loop_10;
        }
    }
}


s32 F2_func_00654140(u8 *arg0) {
    DrawObjFull *var_a1;

    s64 var_v0;

    var_a1 = D_0023BDF4;
    var_v0 = 0;
    if (FIELD(arg0, u8, 5) != 2) {
        return (s32)0;
    }
    while (var_a1 != NULL) {
        if ((var_a1->active != 0) && (var_a1->kind == 0x3F) && (var_a1->visible == 1) && (var_a1->act[0] == 2)) {
            var_v0 = (s8)((var_v0 + 1));
        }
        var_a1 = var_a1->next;
    }
    return (s32)var_v0;
}


void F2_func_006541C0(Thing *arg0) {
    f32 var_f0;
    s16 temp_v0;
    s16 temp_v0_2;
    s32 temp_v1;

    s32 var_v0;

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
    arg0->unkC94 &= ~0x104;
    func_00579A40(arg0, arg0->target);
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_006594C0(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                F2_func_00659200((u8 *)arg0);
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
    arg0->unkC29 = arg0->unkBA3;
    if (arg0->act[0] != 0) {
        if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (arg0->unk5 == 2)) {
            temp_v0 = FIELD(arg0, s16, 0xD26);
            if (temp_v0 > 0) {
                FIELD(arg0, s16, 0xD26) = (s16)(temp_v0 - 1);
            }
            temp_v0_2 = FIELD(arg0, s16, 0xD28);
            if (temp_v0_2 > 0) {
                FIELD(arg0, s16, 0xD28) = (s16)(temp_v0_2 - 1);
            }
        }
    }
    if ((arg0->unk5 == 0) && (arg0->unk4 == 1)) {
        arg0->unkBA3 = 0;
        arg0->color[2] = 0xFF;
        arg0->color[1] = 0xFF;
        arg0->color[0] = 0xFF;
    }
    ((s16 (*)(Thing *)) F2_D_00720110[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        F2_func_00659C90((u8 *)arg0);
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    if (arg0->unk5 == 1) {
        if (D_00306590.unk1A == 0xA) {
            if (arg0->unkBA5 != 0) {
                var_f0 = FIELD(F2_D_00720A4C, f32, 0xC);
                arg0->unkC70.v[0] = FIELD(F2_D_00720A4C, f32, 0);
                arg0->unkC70.v[1] = FIELD(F2_D_00720A4C, f32, 4);
                arg0->unkC70.v[2] = FIELD(F2_D_00720A4C, f32, 8);
            } else {
                var_f0 = FIELD(F2_D_00720A44, f32, 0xC);
                arg0->unkC70.v[0] = FIELD(F2_D_00720A44, f32, 0);
                arg0->unkC70.v[1] = FIELD(F2_D_00720A44, f32, 4);
                arg0->unkC70.v[2] = FIELD(F2_D_00720A44, f32, 8);
            }
            arg0->unkC70.v[3] = var_f0;
            if ((D_00306590.unk1C == 0x1D) && (arg0->unkBA5 != 0)) {
                arg0->unkC70.v[3] = 50.0f;
            }
        }
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
        arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
        arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
        arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
        arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    }
    F2_func_0065ACF0((u8 *)arg0);
    F2_func_0065B4E0((u8 *)arg0);
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_007201E8, &arg0->padCD0[8]);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006544C0(u8 *arg0) {
    s32 temp_a5;

    s32 var_v1;

    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0x54F) = 1;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    var_v1 = (s32)D_00306590.unk1A < 0x15;
    if (D_00306590.unk1A == 0xA) {
        if (D_00306590.unk1C != 0x20) {
            var_v1 = (s32)D_00306590.unk1A < 0x15;
            goto block_3;
        }
        goto block_6;
    }
block_3:
    if ((var_v1 == 0) && ((s32)D_00306590.unk1A < 0x18)) {
block_6:
        FIELD(arg0, s8, 0xC55) = 1;
    } else {
        FIELD(arg0, s8, 0xC55) = 0;
    }
    FIELD(arg0, u8, 5) = (u8)((FIELD(arg0, u8, 3) != 0x40) ? FIELD(arg0, u16, 0xBD2) : 2);
    if ((FIELD(arg0, u8, 5) != 2) && (FIELD(arg0, u8, 4) == 0)) {
        if ((s32)FIELD(arg0, u8, 0xBBB) >= (FIELD(arg0, u8, 0xBC4) + 1)) {
            F2_func_0065A670(arg0, 1);
        } else {
            F2_func_0065A670(arg0, 0);
        }
    }
    switch (FIELD(arg0, u8, 5)) {
    case 2:
        FIELD(arg0, s16, 0xD26) = 0;
        FIELD(arg0, s16, 0xD28) = (s16)(0xB4 / (s32)D_0023BF7C);
        FIELD(arg0, u8, 0xBBB) = F2_func_0065AB10(arg0, (u8 *)(u8 *)arg0 + 0xD54);
        FIELD(arg0, s8, 0x199) = 0x64;
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
block_24:
        FIELD(arg0, s32, 0x1A8) = (s32)F2_D_00720940[FIELD(arg0, u8, 5)];
        FIELD(arg0, s32, 0x1D8) = (s32)F2_D_007209F0[FIELD(arg0, u8, 5)];
        temp_a5 = F2_D_00720A40[FIELD(arg0, u8, 5)];
        FIELD(arg0, f32, 0xC8C) = (f32)FIELD(temp_a5, f32, 0);
        FIELD(arg0, f32, 0xC90) = (f32)FIELD(temp_a5, f32, 4);
        FIELD(arg0, f32, 0xC94) = (f32)FIELD(temp_a5, f32, 8);
        FIELD(arg0, f32, 0xC98) = (f32)FIELD(temp_a5, f32, 0xC);
        FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
        FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
        FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
        FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
        FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
        FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
        FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
        FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
        FIELD(arg0, f32, 0xBD4) = (f32)FIELD((F2_D_00720210 + (FIELD(arg0, u8, 5) * 8)), f32, 0);
        FIELD(arg0, f32, 0xBD8) = (f32)FIELD((F2_D_00720214 + (FIELD(arg0, u8, 5) * 8)), f32, 0);
        FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
        FIELD(arg0, s32, 0x190) = 0x20FFFF;
        FIELD(arg0, s32, 0x194) = 0;
        FIELD(arg0, s8, 0x54D) = 0x10;
        FIELD(arg0, s8, 0x54E) = 0x10;
        FIELD(arg0, s8, 0xD00) = 0;
        FIELD(arg0, s8, 0xD14) = 0;
        memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4);
        memset((u8 *)(u8 *)arg0 + 0xC, 0, 8);
        FIELD(arg0, s8, 0xBC5) = 0;
        FIELD(arg0, s16, 0xBF8) = 0x16C;
        FIELD(arg0, s16, 0xBF6) = 0x16C;
        FIELD(arg0, s32, 0xD2C) = 0;
        FIELD(arg0, s32, 0xD30) = 0x3F800000;
        FIELD(arg0, s32, 0xD34) = 0;
        if (FIELD(arg0, u8, 0xC48) != 0) {
            FIELD(arg0, s8, 8) = 5;
            FIELD(arg0, u8, 9) = (u8)(FIELD(arg0, u8, 0xC48) - 1);
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            if ((s32)FIELD(arg0, u8, 9) >= 5) {
                FIELD(arg0, u8, 9) = 0;
            }
            FIELD(arg0, s8, 1) = 0;
            F2_func_00659200(arg0);
        } else if (FIELD((D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) & 1) {
            if (FIELD(arg0, u8, 5) == 2) {
                FIELD(arg0, s8, 8) = 4;
                FIELD(arg0, u8, 9) = 4;
                FIELD(arg0, s8, 0xA) = 5;
                FIELD(arg0, s8, 0xB) = 0;
                if (!(D_0048AD94 & 0x8000)) {
                    func_005403E0(0x2F, 1);
                }
            } else {
                FIELD(arg0, s8, 8) = 5;
                FIELD(arg0, u8, 9) = 0;
                FIELD(arg0, s8, 0xA) = 0;
                FIELD(arg0, s8, 0xB) = 0;
                FIELD(arg0, s8, 1) = 0;
                F2_func_0065A670(arg0, 0);
                FIELD(arg0, u8, 0xBBB) = 0;
                F2_func_00659200(arg0);
            }
        } else {
            FIELD(arg0, s8, 8) = 1;
            FIELD(arg0, u8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            if (FIELD(arg0, s16, 0x540) <= 0) {
                FIELD(arg0, s16, 0x540) = (s16)FIELD(arg0, s16, 0x542);
            }
            F2_func_00659200(arg0);
        }
        FIELD(arg0, s8, 0xC54) = 1;
        F2_func_00659FD0((Thing *) arg0);
        break;
    case 1:
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        FIELD(arg0, s8, 0xCE6) = 0xC0;
        FIELD(arg0, s8, 0xCE5) = 0xC0;
        goto block_24;
    case 0:
        FIELD(arg0, s8, 0xCE6) = 0xFF;
        FIELD(arg0, s8, 0xCE5) = 0xFF;
        FIELD(arg0, s8, 0xCE4) = 0xFF;
        goto block_24;
        break;
    }
}


void F2_func_00654900(Thing *arg0) {
    f32 temp_f0;

    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x11);
    if ((arg0->act[1] < 3) || (arg0->act[1] >= 7)) {
        if ((arg0->act[1] == 0xB) || (arg0->act[1] == 0xC)) {
            goto block_5;
        }
    } else {
block_5:
        func_00604000(arg0, 0xFA);
    }
    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->color[3] = 0xFF;
        if ((arg0->unk5 != 2) && (arg0->act[1] < 0xA)) {
            if ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1)) {
                F2_func_0065A670((u8 *)arg0, 1);
            } else {
                F2_func_0065A670((u8 *)arg0, 0);
            }
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
        }
        if ((func_001AF4D0() == 1) && (arg0->unk5 != 2)) {
            arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
        }
        if (arg0->unk5 == 0) {
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
    }
    ((s16 (*)(Thing *)) F2_D_00720130[arg0->act[1]])(arg0);
    if (arg0->act[1] < 7) {
        F2_func_0065A590((u8 *)arg0);
    }
}


void F2_func_00654A80(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE <= 0) {
                F2_func_00658A80((u8 *)arg0);
                return;
            }
        } else {
            if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_00658C20((u8 *)arg0);
            }
        }
        break;
    }
}


void F2_func_00654B50(Thing *arg0) {
    f32 temp_f0;
    s64 temp_v0_2;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 2, 0.0f);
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
            F2_func_00658A80((u8 *)arg0);
        } else if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_00658C20((u8 *)arg0);
        } else if (D_0023BED8 > 0) {
            func_0060E190(arg0, 1, arg0->unkB9D);
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDA);
            temp_f0 = func_00191A70(arg0->unkC44[1] - arg0->pos[1]);
            if ((D_00306590.unk1A == 0xA) && (temp_f0 < 200.0f) && !(temp_f0 <= 99.0f) && (arg0->pad143[0x29] & 1)) {
                temp_v0_2 = (s16)(((s16)func_00346C50(arg0->pos, (f32 *) &arg0->pad143[0x11]) - arg0->rot[1]));
                if ((temp_v0_2 >= -0x3FFF) && (temp_v0_2 < 0x4000)) {
                    F2_func_006590A0((u8 *)arg0, 1, 2);
                }
            }
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_00654D70(Thing *arg0) {
    Vec3 v;
    f32 *var_a0;
    f32 var_f0;
    f32 var_f1;
    s32 var_v1;

    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_00659EA0(arg0, 6, 0.0f);
        func_0055C4E0(arg0);
        var_a0 = &v.x;
        var_v1 = 0xC;
        if (var_a0 != NULL) {
            do {
                FIELD(var_a0, s8, 0) = 0;
                var_v1 -= 1;
                var_a0 = (f32 *)((u8 *)var_a0 + 1);
            } while (var_v1 != 0);
        }
        if (arg0->unk5 == 0) {
            arg0->unkC40 = 1.0f;
            var_f1 = FIELD(arg0, f32, 0x1EC);
        } else {
            arg0->unkC40 = F2_D_0024929C;
            var_f1 = FIELD(arg0, f32, 0x1EC) / F2_D_0024929C;
        }
        if (!(var_f1 <= 0.0f)) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            v.z = var_f0 * ((f32)arg0->unkE / var_f1);
            func_00191590(&v.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
        }
        FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
        FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
        FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
        break;
    case 1:
        arg0->unkBA5 = 1;
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        func_0055C030(arg0, arg0->unkC40);
        if (((s8)F2_func_0065B0A0((u8 *)arg0) != 0) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = arg0->unk170;
        arg0->prevPos[1] = arg0->unk170;
        if (arg0->unk5 == 0) {
            F2_func_00659EA0(arg0, 8, 0.0f);
            return;
        }
        F2_func_00659EA0(arg0, 9, 0.0f);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_00658A80((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00654FD0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_00658C20((u8 *)arg0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_00655070(Thing *arg0) {
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 *var_v1_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    s16 temp_v1;
    s32 var_v0;
    s32 var_v1;

    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_00659EA0(arg0, arg0->act[3] + 6, 0.0f);
        func_0055C4E0(arg0);
        var_a0 = &v2.x;
        var_v1 = 0xC;
        if (var_a0 != NULL) {
            do {
                FIELD(var_a0, s8, 0) = 0;
                var_v1 -= 1;
                var_a0 = (f32 *)((u8 *)var_a0 + 1);
            } while (var_v1 != 0);
        }
        if (arg0->unk5 == 0) {
            arg0->unkC40 = 1.0f;
            var_f1 = FIELD(arg0, f32, 0x1EC);
        } else {
            arg0->unkC40 = F2_D_0024929C;
            var_f1 = FIELD(arg0, f32, 0x1EC) / F2_D_0024929C;
        }
        if (!(var_f1 <= 0.0f)) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0 = (f32)D_0023BF7C;
            } else {
                var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            v2.z = var_f0 * ((f32)arg0->unkE / var_f1);
            func_00191590(&v2.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
        }
        FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v2.x, f32, 0);
        FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v2.x, f32, 4);
        FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v2.x, f32, 8);
        arg0->unkC = (s16)(0x14 / (s32)D_0023BF7C);
        break;
    case 1:
        arg0->unkBA5 = 1;
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        func_0055C030(arg0, arg0->unkC40);
        if (((s8)F2_func_0065B0A0((u8 *)arg0) != 0) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
            return;
        }
        temp_v1 = arg0->unkC - 1;
        arg0->unkC = temp_v1;
        var_v1_2 = &v.x;
        if (temp_v1 >= 0) {
            var_v0 = 0xC;
            if (var_v1_2 != NULL) {
                do {
                    FIELD(var_v1_2, s8, 0) = 0;
                    var_v0 -= 1;
                    var_v1_2 = (f32 *)((u8 *)var_v1_2 + 1);
                } while (var_v0 != 0);
            }
            arg0->rot[1] += func_006034E0(arg0->unkBD8, 0x889);
            if (arg0->unk5 == 0) {
                var_f1_2 = FIELD(arg0, f32, 0x1EC);
            } else {
                var_f1_2 = FIELD(arg0, f32, 0x1EC) / F2_D_0024929C;
            }
            if (!(var_f1_2 <= 0.0f)) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_2 = (f32)D_0023BF7C;
                } else {
                    var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                v.z = var_f0_2 * ((f32)arg0->unkE / var_f1_2);
                func_00191590(&v.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
                FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
                FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
                FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
                return;
            }
        } else {
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = arg0->unk170;
        arg0->prevPos[1] = arg0->unk170;
        if (arg0->unk5 == 0) {
            F2_func_00659EA0(arg0, 8, 0.0f);
            return;
        }
        F2_func_00659EA0(arg0, 9, 0.0f);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_00658C20((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00655440(Thing *arg0) {
    s32 temp_v0;
    s32 temp_a1;
    s32 temp_v1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            return;
        }
        arg0->act[2] = temp_a1 + 1;
        F2_func_00659EA0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if (arg0->unkBE8[0] == 1) {
                temp_v1 = arg0->unkBE8[1];
                if (temp_v1 != 5) {
                    if (temp_v1 != 6) {
                        goto block_8;
                    }
                    goto block_10;
                }
block_10:
                func_0060E2D0(arg0, 1);
                return;
            }
block_8:
            func_0060E2D0(arg0, 0);
        }
    } else {
        temp_v0 = arg0->unkE - 1;
        arg0->unkE = temp_v0;
        if ((((s16)(temp_v0)) < 0) || (arg0->unkBD4 < (200.0f * arg0->scale[2]))) {
            F2_func_00658C20((u8 *)arg0);
        } else if (D_0023BED8 > 0) {
            arg0->rot[1] += func_006034E0((s16) ((s16)((((s16)(func_00346C50(arg0->pos, arg0->unkC44))) - arg0->rot[1]))), arg0->unkBDA);
            func_0060E2D0(arg0, 1);
        } else {
            arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDA);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
    }
}


void F2_func_006555E0(Thing *arg0) {
    Vec3 v2;
    Vec3 v;
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    f32 *temp_a0;
    f32 *var_v1;
    f32 *var_v1_2;
    f32 var_f0;
    f32 var_f0_2;
    s16 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    u8 temp_a1;

    u8 *temp_v1;

    temp_a1 = arg0->act[2];
    if (temp_a1 != 3) {
        if (temp_a1 != 2) {
            temp_a0 = arg0->pos;
            switch (temp_a1) {
            case 0:
                arg0->unkC38 = func_00585620(arg0->pos, (f32 *) &arg0->padD2D[0xF]);
                var_v1 = &v2.x;
                if (arg0->unkC38 == 0) {
                    F2_func_00658C20((u8 *)arg0);
                    return;
                }
                var_v0 = 0xC;
                if (var_v1 != NULL) {
                    do {
                        FIELD(var_v1, s8, 0) = 0;
                        var_v0 -= 1;
                        var_v1 = (f32 *)((u8 *)var_v1 + 1);
                    } while (var_v0 != 0);
                }
                arg0->act[2] += 1;
                F2_func_00659EA0(arg0, arg0->act[3] + 6, 0.0f);
                func_0055C4E0(arg0);
                if (func_00549860(arg0->pos, (f32 *) &arg0->padD2D[0xF], 0x20FFFF, 0, sp3C) != 0) {
                    func_00602A20(arg0->unkC44, (f32 *) &arg0->padD2D[0xF], arg0->pos);
                } else {
                    arg0->unkC44[0] = FIELD(arg0, f32, 0xD54);
                    arg0->unkC44[1] = FIELD(arg0, f32, 0xD58);
                    arg0->unkC44[2] = FIELD(arg0, f32, 0xD5C);
                }
                arg0->unkC40 = 1.0f;
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                v2.z = var_f0 * ((f32)arg0->unkE / FIELD(arg0, f32, 0x1EC));
                func_00191590(&v2.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
                FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v2.x, f32, 0);
                FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v2.x, f32, 4);
                FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v2.x, f32, 8);
                temp_v1 = D_003967D8 + (arg0->unkC38 * 0x3C);
                FIELD(arg0, f32, 0xD54) = (f32)FIELD(temp_v1, f32, 0);
                FIELD(arg0, f32, 0xD58) = (f32)FIELD(temp_v1, f32, 4);
                FIELD(arg0, f32, 0xD5C) = (f32)FIELD(temp_v1, f32, 8);
                arg0->unkC = (s16)(0x14 / (s32)D_0023BF7C);
                return;
            case 1:
                arg0->unkBA5 = 1;
                func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
                func_0055C030(arg0, arg0->unkC40);
                if (((s8)F2_func_0065B0A0((u8 *)arg0) != 0) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
                    arg0->act[2] += 1;
                    return;
                }
                temp_v1_2 = arg0->unkC - 1;
                arg0->unkC = temp_v1_2;
                var_v1_2 = &v.x;
                if (temp_v1_2 >= 0) {
                    var_v0_2 = 0xC;
                    if (var_v1_2 != NULL) {
                        do {
                            FIELD(var_v1_2, s8, 0) = 0;
                            var_v0_2 -= 1;
                            var_v1_2 = (f32 *)((u8 *)var_v1_2 + 1);
                        } while (var_v0_2 != 0);
                    }
                    arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), 0x889);
                    if ((s32)D_0023BF7C >= 0) {
                        var_f0_2 = (f32)D_0023BF7C;
                    } else {
                        var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                    }
                    v.z = var_f0_2 * ((f32)arg0->unkE / FIELD(arg0, f32, 0x1EC));
                    func_00191590(&v.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
                    FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
                    FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
                    FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
                    return;
                }
                break;
            }
        } else {
            arg0->act[2] = temp_a1 + 1;
            arg0->pos[1] = arg0->unk170;
            arg0->prevPos[1] = arg0->unk170;
            if (arg0->unk5 == 0) {
                F2_func_00659EA0(arg0, 8, 0.0f);
                return;
            }
            F2_func_00659EA0(arg0, 9, 0.0f);
        }
    } else if (((s8)func_0055C030(arg0, 1.0f) > 0) && ((s8)F2_func_0065A590((u8 *)arg0) == 0)) {
        F2_func_00658C20((u8 *)arg0);
    }
}


void F2_func_00655A30(Thing *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f2_2;
    u8 temp_v1_2;
    u8 *temp_v1;

    switch (arg0->act[2]) {
    case 0:
        arg0->unkC38 = func_00585620(arg0->pos, (f32 *) &arg0->padD2D[0xF]);
        if (arg0->unkC38 == 0) {
            F2_func_00658C20((u8 *)arg0);
            return;
        }
        arg0->act[2] += 1;
        F2_func_00659EA0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        temp_v1 = D_003967D8 + (arg0->unkC38 * 0x3C);
        FIELD(arg0, f32, 0xD54) = (f32)FIELD(temp_v1, f32, 0);
        FIELD(arg0, f32, 0xD58) = (f32)FIELD(temp_v1, f32, 4);
        FIELD(arg0, f32, 0xD5C) = (f32)FIELD(temp_v1, f32, 8);
        arg0->unkC9A = -1;
        arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *) &arg0->padD2D[0xF], arg0->pos);
        if (arg0->unkC9B != 0xFF) {
            func_00576690(arg0, 0x38);
        }
        break;
    case 1:
        temp_v1_2 = func_00585620(arg0->pos, (f32 *) &arg0->padD2D[0xF]) & 0xFF;
        if (temp_v1_2 == 0) {
            arg0->act[2] += 1;
            return;
        }
        if (arg0->unkC38 != temp_v1_2) {
            arg0->unkC38 = temp_v1_2;
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        temp_f2 = FIELD(arg0, f32, 0xD54) - arg0->pos[0];
        temp_f0 = FIELD(arg0, f32, 0xD5C) - arg0->pos[2];
        if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) < 50.0f) {
            F2_func_006590A0((u8 *)arg0, 1, 9);
            arg0->act[3] = arg0->unkC38;
            return;
        }
        if ((arg0->unkC9B != 0xFF) && ((u8)arg0->unkC9A != arg0->unkC9B)) {
            temp_f2_2 = arg0->unkC44[0] - arg0->pos[0];
            temp_f0_2 = arg0->unkC44[2] - arg0->pos[2];
            if (func_00341860((temp_f2_2 * temp_f2_2) + (temp_f0_2 * temp_f0_2)) < 50.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602A20(arg0->unkC44, (f32 *) &arg0->padD2D[0xF], arg0->pos);
                if (arg0->unkC9B != 0xFF) {
                    func_00576690(arg0, 0x38);
                }
            }
        } else {
            arg0->unkC44[0] = FIELD(arg0, f32, 0xD54);
            arg0->unkC44[1] = FIELD(arg0, f32, 0xD58);
            arg0->unkC44[2] = FIELD(arg0, f32, 0xD5C);
        }
        arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDC);
        break;
    case 2:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_00658C20((u8 *)arg0);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_00655D20(Thing *arg0) {
    u8 temp_a0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC38 = func_00585620(arg0->pos, (f32 *) &arg0->padD2D[0xF]);
        F2_func_00659EA0(arg0, 0x19, 0.0f);
        func_0055C4E0(arg0);
        arg0->unkC = (s16)((s32)((s16)(s64)(s32)FIELD(arg0, f32, 0x1EC) + 0x12C) / (s32)D_0023BF7C);
        if (func_001AF4D0() == 1) {
            arg0->unk199 = 0x64;
        }
        arg0->unk1A8 = (u8 *) F2_D_0072094C;
        break;
    case 1:
        temp_a0 = func_00585620(arg0->pos, (f32 *) &arg0->padD2D[0xF]) & 0xFF;
        if (arg0->unkC38 != temp_a0) {
            arg0->act[2] += 1;
            arg0->unkC38 = temp_a0;
        } else {
            arg0->unkC--;
            if (arg0->unkC < 0) {
                F2_func_0058A460((s32)temp_a0);
                arg0->unkBA3 += 1;
                if ((arg0->unk4 == 0) && ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1))) {
                    F2_func_006590A0((u8 *)arg0, 1, 0xA);
                } else {
                    arg0->unkC = (s16)(0x12C / (s32)D_0023BF7C);
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            if (arg0->unkC38 == 0) {
                F2_func_00658C20((u8 *)arg0);
            } else {
                F2_func_006590A0((u8 *)arg0, 1, 8);
                arg0->act[3] = arg0->unkC38;
            }
            if (func_001AF4D0() == 1) {
                arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
            }
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_00655F50(Thing *arg0) {
    f32 temp_f0;

    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->shadow = 0;
        F2_func_00659EA0(arg0, 0x1A, 0.0f);
        if (arg0->layers[0].unk0 == 0.0f) {
            arg0->color[2] = 0xFF;
            arg0->color[1] = 0xFF;
            arg0->color[0] = 0xFF;
            arg0->scale[2] = D_00239D14;
            arg0->scale[1] = D_00239D14;
            arg0->scale[0] = D_00239D14;
        }
        if (arg0->unkBAC[1] == 0) {
            func_001B79B0(arg0, 5, 0);
            if (func_00543800(arg0, F2_func_0054D2E0) != NULL) {
                arg0->unkBAC[1] = 1;
            }
        }
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_0065A670((u8 *)arg0, 1);
            arg0->unkBA3 = arg0->unkBAC[0] + 1;
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
            arg0->shadow = 1;
            arg0->unkBAC[1] = 0;
            F2_func_00658C20((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00656080(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        if (arg0->act[1] == 0xB) {
            F2_func_00659EA0(arg0, 3, 0.0f);
            func_005A9960(arg0, 0xBF, 1);
        } else {
            F2_func_00659EA0(arg0, 4, 0.0f);
            func_005A9960(arg0, 0xC0, 1);
        }
        arg0->unkBA3 = arg0->act[3];
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkBA3 = F2_func_0065AB10((u8 *)arg0, NULL);
            FIELD(arg0, s16, 0xD28) = (s16)(0xB4 / (s32)D_0023BF7C);
            F2_func_00658C20((u8 *)arg0);
            return;
        }
        if (arg0->pos[2] < *F2_D_007201F8) {
            arg0->pos[2] = *F2_D_007201F8;
        }
        if (!(arg0->pos[2] <= F2_D_00720200)) {
            arg0->pos[2] = F2_D_00720200;
        }
        break;
    }
}


void F2_func_006561C0(Thing *arg0) {
    f32 temp_f2;
    f32 temp_f3;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 5, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        temp_f3 = arg0->pos[0];
        temp_f2 = (f32)0x2CE0;
        if ((temp_f2 - temp_f3) < 50.0f) {
            F2_func_00658C20((u8 *)arg0);
        } else if (!(temp_f3 <= temp_f2)) {
            arg0->pos[0] = temp_f2;
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_006562A0(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pull.time = 0xA;
        arg0->pull.step[0] /= (f32)arg0->pull.time;
        arg0->pull.step[1] /= (f32)arg0->pull.time;
        arg0->pull.step[2] /= (f32)arg0->pull.time;
        arg0->pull.turn = (s16)((s16)arg0->pull.turn / (s16)arg0->pull.time);
        F2_func_00659EA0(arg0, 2, 0.0f);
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


void F2_func_00656420(Thing *arg0) {
    f32 temp_f0;

    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->color[3] = 0xFF;
        if (arg0->unk5 != 2) {
            if ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1)) {
                F2_func_0065A670((u8 *)arg0, 1);
            } else {
                F2_func_0065A670((u8 *)arg0, 0);
            }
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
        }
        if ((func_001AF4D0() == 1) && (arg0->unk5 != 2)) {
            arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
        }
        if (arg0->unk5 == 0) {
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
    }
    ((s16 (*)(Thing *)) F2_D_00720170[arg0->act[1]])(arg0);
}


void F2_func_00656530(Thing *arg0) {
    Vec3 v;
    f32 *var_v1;
    f32 var_f0;
    s32 var_v0;

    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_00659EA0(arg0, 6, 0.0f);
        func_0055C4E0(arg0);
        var_v1 = &v.x;
        var_v0 = 0xC;
        if (var_v1 != NULL) {
            do {
                FIELD(var_v1, s8, 0) = 0;
                var_v0 -= 1;
                var_v1 = (f32 *)((u8 *)var_v1 + 1);
            } while (var_v0 != 0);
        }
        arg0->unkC40 = 1.0f;
        if ((s32)D_0023BF7C >= 0) {
            var_f0 = (f32)D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        v.z = var_f0 * ((f32)arg0->unkE / FIELD(arg0, f32, 0x1EC));
        func_00191590(&v.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
        FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
        FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
        FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0xA, 1);
        break;
    case 1:
        arg0->unkBA5 = 1;
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        func_0055C030(arg0, arg0->unkC40);
        if (((s8)F2_func_0065B0A0((u8 *)arg0) != 0) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
            return;
        }
        if (((s8)func_005780F0(arg0) != 0) && ((s8)F2_func_0065A100(arg0) != 0)) {
            arg0->parts[0x21] |= 1;
            F2_func_006590A0((u8 *)arg0, 2, 1);
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = arg0->unk170;
        arg0->prevPos[1] = arg0->unk170;
        F2_func_00659EA0(arg0, 8, 0.0f);
        arg0->parts[0x21] |= 1;
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_00658C20((u8 *)arg0);
        }
        break;
    }
}


void F2_func_006567C0(Thing *arg0) {
    u8 frame[0x40];
    f32 *temp_a0_2;
    f32 var_f0;
    f32 var_f12;
    u8 temp_a0;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    if (temp_s0 != NULL) {
        if (arg0->act[2] < 2) {
            arg0->unk54A |= 5;
            arg0->unkC94 |= 0x201;
            arg0->unk32 = 0xFF;
        }
        arg0->unkBA5 = 1;
        temp_a0 = arg0->act[2];
        switch (temp_a0) {
        case 0:
            arg0->act[2] = temp_a0 + 1;
            F2_func_00659EA0(arg0, 0x17, 0.0f);
            func_0055C4E0(arg0);
            arg0->unkE = 8;
            arg0->unkC = 0x3C;
            arg0->pushB.unk2[0] = (arg0->act[3] >> 4) & 0xF;
            arg0->pushB.unk2[1] = arg0->act[3] & 0xF;
            if ((s8)F2_func_0065A2B0((u8 *)arg0) == 0) {
                arg0->act[2] = 2;
                return;
            }
            break;
        case 1:
            if (((s8)F2_func_0065A490(arg0, (DrawObjFull *) temp_s0) != 0) || (arg0->unkC < 0)) {
                var_v0 = arg0->act[2] + 1;
                goto block_23;
            }
            if ((s8)func_0055C030(arg0, 1.0f) == 2) {
                arg0->unkE--;
                if (arg0->unkE < 0) {
                    var_v0 = arg0->act[2] + 1;
                    goto block_23;
                }
                if (!(arg0->unkE & 1)) {
                    arg0->parts[0x21] &= 0xFE;
                    if (arg0->unk4 == 1) {
                        func_005A9960(arg0, 0x37, 1);
                    } else {
                        func_005A9960(arg0, 9, 1);
                    }
                    arg0->unkBA3 += 1;
                    if ((arg0->unk4 == 0) && ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1))) {
                        var_v0 = arg0->act[2] + 1;
block_23:
                        arg0->act[2] = var_v0;
                    }
                }
            }
            arg0->unkC -= func_00630FC0((DrawObjFull *) temp_s0) & 0xFF;
            F2_func_0065A2B0((u8 *)arg0);
            return;
        case 2:
            arg0->act[2] = temp_a0 + 1;
            arg0->rot[0] = 0;
            F2_func_00659EA0(arg0, 0x18, 0.0f);
            arg0->parts[0x21] |= 1;
            FIELD((frame + 0x30), s64, 0) = (s64)FIELD(F2_D_00720228, s64, 0);
            FIELD((frame + 0x30), f32, 8) = (f32)FIELD(F2_D_00720228, f32, 8);
            func_00191590((f32 *)(frame + 0x30), (F2_D_0024928C * (f32)(u16)arg0->rot[1]) / 65536.0f);
            FIELD(arg0, f32, 0xD18) = (f32)FIELD((frame + 0x30), f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD((frame + 0x30), f32, 4);
            FIELD(arg0, f32, 0xD20) = (f32)FIELD((frame + 0x30), f32, 8);
            var_f12 = arg0->pos[1] - arg0->unk170;
            if (var_f12 <= D_00239E14) {
                var_f12 = D_00239E14;
            }
            F2_func_0065A050((u8 *)arg0, var_f12, 0.0f);
            if (arg0->unkE > 0) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                arg0->unkC40 = (14.0f / var_f0) / (f32)arg0->unkE;
            } else {
                arg0->unkC40 = 1.0f;
            }
            arg0->pushB.unk2[0] = 0;
            arg0->pushB.unk2[1] = 0;
            return;
        case 3:
            if (!(arg0->layers[0].unk0 <= 14.0f)) {
                arg0->unkC40 = 1.0f;
                arg0->pos[1] = arg0->unk170;
                arg0->prevPos[1] = arg0->unk170;
            } else if (!(arg0->pos[1] <= arg0->unk170)) {
                temp_a0_2 = arg0->pos;
                FIELD(arg0, f32, 0xD1C) -= arg0->unkD0;
                func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
            }
            if ((s8)func_0055C030(arg0, arg0->unkC40) > 0) {
                if (arg0->hp > 0) {
                    F2_func_006590A0((u8 *)arg0, 4, 1);
                    arg0->act[2] = 0xA;
                    return;
                }
                F2_func_006590A0((u8 *)arg0, 4, 2);
            }
            break;
        }
    }
}


void F2_func_00656BF0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        F2_func_00659EA0(arg0, 0x1B, 0.0f);
        func_005A9960(arg0, 0xB, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_00658C20((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00656CA0(Thing *arg0) {
    u8 temp_a1;

    arg0->unk32 = 0xFF;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unkC82 = 1;
        F2_func_00659EA0(arg0, 0x1C, 0.0f);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 1:
        arg0->unkBA5 = 1;
        if (!(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        }
        func_0055C030(arg0, 1.0f);
        if (((s8)F2_func_0065B2C0((u8 *)arg0) != 0) && !(arg0->layers[0].unk0 < FIELD(arg0, f32, 0x1EC))) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a1 + 1;
        arg0->pos[1] = arg0->unk170;
        arg0->prevPos[1] = arg0->unk170;
        F2_func_00659EA0(arg0, 0x1D, 0.0f);
        arg0->parts[0x21] |= 1;
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_00658C20((u8 *)arg0);
        }
        break;
    }
}


void F2_func_00656E00(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] &= 0xFE;
        F2_func_00659EA0(arg0, 0x1E, 0.0f);
        func_005A9960(arg0, 0xCA, 1);
        func_005A9960(arg0, 0xCB, 1);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->parts[0x21] |= 1;
            F2_func_006590A0((u8 *)arg0, 1, 0xD);
        }
        break;
    }
}


void F2_func_00656EC0(Thing *arg0) {
    u8 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        F2_func_00659EA0(arg0, 0x1F, 0.0f);
        F2_func_00654000((u8 *)arg0);
        F2_func_0065AA20((u8 *)arg0);
        break;
    case 1:
        if (!(arg0->layers[0].unk0 < 100.0f)) {
            arg0->act[2] = temp_a2 + 1;
            F2_func_00659EA0(arg0, 1, 30.0f);
            func_0055C4E0(arg0);
            return;
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if ((s8)F2_func_00654140((u8 *)arg0) == 0) {
            FIELD(arg0, s16, 0xD26) = (s16)(0x168 / (s32)D_0023BF7C);
            F2_func_00658C20((u8 *)arg0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_00656FE0(Thing *arg0) {
    f32 temp_f0;

    if (arg0->hp <= 0) {
        arg0->unk32 = 0xFF;
    }
    *(D_0071A075 + (arg0->set * 0x60)) |= 0x10;
    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->color[3] = 0xFF;
        if (arg0->unk5 != 2) {
            if ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1)) {
                F2_func_0065A670((u8 *)arg0, 1);
            } else {
                F2_func_0065A670((u8 *)arg0, 0);
            }
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
        }
        if ((func_001AF4D0() == 1) && (arg0->unk5 != 2)) {
            arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
        }
        if (arg0->unk5 == 0) {
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
    }
    ((s16 (*)(Thing *)) F2_D_00720190[arg0->act[1]])(arg0);
}


void F2_func_00657120(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0xE, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_006590A0((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void F2_func_006571B0(Thing *arg0) {
    u8 frame[0x40];
    DrawObjFull *temp_s0;
    f32 *temp_a0;
    f32 temp_f0;
    f32 var_f12;
    f32 var_f1;

    f32 var_f2;

    temp_s0 = arg0->unk11C;
    arg0->unkBA5 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        var_f12 = arg0->pos[1] - (arg0->unk170 + (70.0f * arg0->scale[1]));
        if (var_f12 <= D_00239E14) {
            var_f12 = D_00239E14;
        }
        F2_func_0065A050((u8 *)arg0, var_f12, 10.0f);
        FIELD(arg0, s32, 0xD20) = 0;
        FIELD(arg0, f32, 0xD1C) = 0.0f;
        FIELD(arg0, s32, 0xD18) = 0;
        if ((temp_s0 != NULL) && (arg0->unk5 == 0)) {
            arg0->rot[1] = func_00579590(arg0, (s8)temp_s0->kind);
            func_00340410((f32 *)(frame + 0x30), arg0->pos, temp_s0->unk38);
            temp_f0 = func_00191690((const f32 *)(frame + 0x30));
            if (!(temp_f0 <= 0.0f)) {
                func_003405D0(10.0f / temp_f0, (f32 *) &arg0->pushA.unk2[6], (const f32 *)(frame + 0x30));
            }
        }
        F2_func_00659EA0(arg0, 0xF, 0.0f);
        if (arg0->unkE > 0) {
            if ((s32)D_0023BF7C >= 0) {
                var_f2 = (f32)D_0023BF7C;
            } else {
                var_f2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            arg0->unkC40 = (arg0->layers[0].unk4 / var_f2) / (f32)arg0->unkE;
            return;
        }
        arg0->unkC40 = 1.0f;
        if ((s32)D_0023BF7C >= 0) {
            var_f1 = (f32)D_0023BF7C;
        } else {
            var_f1 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        arg0->unkE = (s16)(s32)(arg0->layers[0].unk4 / var_f1);
        break;
    case 1:
        if (arg0->pos[1] <= arg0->unk170) {
            arg0->pos[1] = arg0->unk170;
            arg0->prevPos[1] = arg0->unk170;
        } else {
            temp_a0 = arg0->pos;
            FIELD(arg0, f32, 0xD1C) -= arg0->unkD0;
            func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        }
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->pos[1] = arg0->unk170;
            arg0->prevPos[1] = arg0->unk170;
            F2_func_006590A0((u8 *)arg0, 4, 0);
        }
        func_0055C030(arg0, arg0->unkC40);
        break;
    }
}


void F2_func_00657410(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0xC, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                F2_func_00658C20((u8 *)arg0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 3, 4);
        } else {
        }
        break;
    }
}


void F2_func_006574B0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0xD, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                F2_func_00658C20((u8 *)arg0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 3, 4);
        } else {
        }
        break;
    }
}


void F2_func_00657550(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0xE, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_006590A0((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void F2_func_006575E0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00659EA0(arg0, 0x10, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                F2_func_00658C20((u8 *)arg0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 4, 4);
        } else {
        }
        break;
    }
}


void F2_func_00657680(Thing *arg0) {
    f32 temp_f0;

    if (arg0->hp <= 0) {
        arg0->unk32 = 0xFF;
    }
    if (arg0->act[2] == 0) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->color[3] = 0xFF;
        if ((arg0->unk5 != 2) && (arg0->act[1] < 4)) {
            if ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1)) {
                F2_func_0065A670((u8 *)arg0, 1);
            } else {
                F2_func_0065A670((u8 *)arg0, 0);
            }
            temp_f0 = func_00578820(arg0);
            arg0->scale[2] = temp_f0;
            arg0->scale[1] = temp_f0;
            arg0->scale[0] = temp_f0;
        }
        if ((func_001AF4D0() == 1) && (arg0->unk5 != 2)) {
            arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
        }
        if (arg0->unk5 == 0) {
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
    }
    ((s16 (*)(Thing *)) F2_D_007201B0[arg0->act[1]])(arg0);
}


void F2_func_006577B0(Thing *arg0) {
    s16 var_v0;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unk520 == 0xE) {
            var_v0 = arg0->rot[1] + 0x71C7;
            goto block_7;
        }
        if (arg0->unk520 == 0xF) {
            var_v0 = arg0->rot[1] - 0x8000;
block_7:
            arg0->rot[1] = var_v0;
        }
        F2_func_00659EA0(arg0, 0x11, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                F2_func_006590A0((u8 *)arg0, 4, 1);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 4, 2);
        } else {
        }
        break;
    }
}


void F2_func_006578A0(Thing *arg0) {
    u8 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        if (arg0->unk520 == 0x18) {
            arg0->rot[1] -= 0x8000;
            arg0->act[2] = 0xB;
        }
        F2_func_00659EA0(arg0, 0x12, 0.0f);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                F2_func_00658C20((u8 *)arg0);
                return;
            }
            if (arg0->unk5 == 0) {
                F2_func_006590A0((u8 *)arg0, 3, 0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 3, 4);
        }
        break;
    case 0xA:
        arg0->act[2] = temp_a2 + 1;
        arg0->rot[1] -= 0x8000;
        F2_func_00659EA0(arg0, 0x12, 0.0f);
        break;
    case 0xB:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->hp > 0) {
                if (arg0->unk5 == 0) {
                    if ((arg0->unk4 == 0) && ((s32)arg0->unkBA3 >= (arg0->unkBAC[0] + 1))) {
                        F2_func_006590A0((u8 *)arg0, 1, 0xA);
                        return;
                    }
                    F2_func_006590A0((u8 *)arg0, 1, 3);
                    return;
                }
                F2_func_006590A0((u8 *)arg0, 1, 3);
                return;
            }
            if (arg0->unk5 == 0) {
                F2_func_006590A0((u8 *)arg0, 3, 0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 3, 4);
        }
        break;
    }
}


void F2_func_00657A80(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x301;
    arg0->unk54A |= 4;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        if (arg0->unk520 == 0x18) {
            arg0->rot[1] -= 0x8000;
        }
        F2_func_00659EA0(arg0, 0x13, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkE--;
            if (arg0->unkE < 0) {
                arg0->act[2] += 1;
                if (arg0->unk5 == 0) {
                    F2_func_00659EA0(arg0, 0x14, 0.0f);
                    return;
                }
                F2_func_00659EA0(arg0, 0x15, 0.0f);
            }
        }
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_006590A0((u8 *)arg0, 4, 3);
        }
        break;
    }
}


void F2_func_00657BE0(Thing *arg0) {
    s32 temp_lo;

    arg0->unk32 = 0xFF;
    arg0->unk54A |= 4;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        temp_lo = 0x3C / (s32)D_0023BF7C;
        arg0->unk12 = (s16)temp_lo;
        arg0->unkE = (s16)temp_lo;
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            if ((arg0->unkC37 != 0) && (arg0->unk5 == 1)) {
                arg0->unkC2B = 4;
                FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 4;
                func_00576690(arg0, 0x32);
                F2_func_006590A0((u8 *)arg0, 5, 3);
            } else {
                arg0->unkBA3 = 0;
                arg0->unkC2B = 1;
                FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 1;
                func_00576690(arg0, 0x32);
                F2_func_006590A0((u8 *)arg0, 5, 0);
            }
        } else {
            arg0->color[3] = (u8)((s32)(arg0->unkE * 0xFF) / (s16)arg0->unk12);
        }
        break;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_00657D70(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->hp = 0;
        arg0->shadow = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
        if ((D_00306590.unk1A == 0xA) && (D_00306590.unk1C == 0x20)) {
            if (D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) {
                if (!(D_0048AD94 & 0x4000)) {
                    func_005403E0(0x2E, 1);
                }
            }
            arg0->pos[0] = (f32)0x2D82;
            arg0->pos[1] = (f32) -0xA8C;
            arg0->pos[2] = (f32)0x866;
            arg0->prevPos[0] = arg0->pos[0];
            arg0->prevPos[1] = arg0->pos[1];
            arg0->prevPos[2] = arg0->pos[2];
            arg0->rot[1] = -0x4000;
        }
        F2_func_00659EA0(arg0, 0x16, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && !(D_0048AD94 & 0x8000)) {
                func_005403E0(0x2F, 1);
            }
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 1;
        if (D_00306590.unk1A == 0xA) {
            if (D_00306590.unk1C == 0x20) {
                arg0->pos[0] = (f32)0x2D82;
                arg0->pos[1] = (f32) -0xA8C;
                arg0->pos[2] = (f32)0x866;
                arg0->prevPos[0] = arg0->pos[0];
                arg0->prevPos[1] = arg0->pos[1];
                arg0->prevPos[2] = arg0->pos[2];
                arg0->rot[1] = -0x4000;
            }
        }
        F2_func_00659EA0(arg0, 0x16, 350.0f);
        func_0055C4E0(arg0);
        break;
    }
}


void F2_func_00658000(Thing *arg0) {
    f32 temp_f0;

    arg0->unk32 = 0xFF;
    arg0->unkBA5 = 1;
    arg0->unkC94 |= 0x301;
    if (arg0->act[2] == 0) {
        arg0->shadow = 1;
        arg0->unk520 = -1;
        arg0->color[3] = 0xFF;
        temp_f0 = func_00578820(arg0);
        arg0->scale[2] = temp_f0;
        arg0->scale[1] = temp_f0;
        arg0->scale[0] = temp_f0;
        if ((func_001AF4D0() == 1) && (arg0->unk5 != 2)) {
            arg0->unk199 = func_006BC9D0((DrawObjFull *) arg0);
        }
        if (arg0->unk5 == 0) {
            arg0->unk1A8 = (u8 *) F2_D_00720940[arg0->unk5];
        }
    }
    ((s16 (*)(Thing *)) F2_D_007201D0[arg0->act[1]])(arg0);
}


void F2_func_006580D0(Thing *arg0) {
    f32 temp_f0;

    u8 *temp_v0;

    arg0->unk54A |= 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        F2_func_0065A670((u8 *)arg0, 0);
        arg0->unkBA3 = 0;
        temp_f0 = func_00578820(arg0);
        arg0->scale[2] = temp_f0;
        arg0->scale[1] = temp_f0;
        arg0->scale[0] = temp_f0;
        if (*D_0071A074[arg0->set] == 2) {
            arg0->act[2] = 0xFF;
        }
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
        break;
    case 1:
        if ((D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) && (D_00386310[arg0->set] == 0xFF)) {
            temp_v0 = func_00602EA0(D_00306590.unk1C, D_00306590.unk1E, (u16)arg0->unkBAC[9]);
            if (temp_v0 != NULL) {
                arg0->pos[0] = (f32)FIELD(temp_v0, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0, u16, 2);
                switch (FIELD(temp_v0, u8, 0)) {
                case 1:
                    arg0->unkC2B = 2;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 2;
                    func_00576690(arg0, 0x32);
                    F2_func_006590A0((u8 *)arg0, 5, 1);
                    return;
                case 4:
                    arg0->unkC2B = 3;
                    FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 3;
                    func_00576690(arg0, 0x32);
                    F2_func_006590A0((u8 *)arg0, 5, 2);
                    return;
                }
            } else {
                arg0->act[2] = 0xFF;
            }
        } else {
        }
        break;
    }
}


void F2_func_006582F0(Thing *arg0) {
    u8 temp_a1;

    arg0->unk54A |= 5;
    arg0->unkC94 |= 4;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->visible = 1;
        arg0->hp = arg0->maxHp;
        func_00576690(arg0, 8);
        F2_func_0065A670((u8 *)arg0, 0);
        arg0->unkBA3 = 0;
        if ((s8)F2_func_0065A7E0((u8 *)arg0) != 0) {
            F2_func_00659EA0(arg0, 0xA, 0.0f);
            arg0->unkC2B = 0;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x32);
        } else {
            arg0->act[2] = 0xFF;
        }
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        func_006050D0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->pos[1] += -150.0f * arg0->scale[2];
            F2_func_00659EA0(arg0, 2, 10.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 2:
        if (arg0->pos[1] < (arg0->unk170 + (116.0f * arg0->scale[2]))) {
            arg0->act[2] = temp_a1 + 1;
            F2_func_00659EA0(arg0, 0xB, 0.0f);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 3:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->unkC2B = 0;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x32);
            F2_func_00658A80((u8 *)arg0);
        }
        break;
    }
    arg0->mtx[0xC] = arg0->pos[0];
    arg0->mtx[0xD] = arg0->pos[1];
    arg0->mtx[0xE] = arg0->pos[2];
}


void F2_func_00658550(Thing *arg0) {
    f32 temp_f0;

    f32 temp_f2;

    arg0->unk54A |= 5;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->hp = arg0->maxHp;
        func_00576690(arg0, 8);
        F2_func_0065A670((u8 *)arg0, 0);
        arg0->unkBA3 = 0;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        func_006050D0(arg0);
        F2_func_00659EA0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        FIELD(arg0, f32, 0xD54) = (f32)arg0->pos[0];
        FIELD(arg0, f32, 0xD58) = (f32)arg0->pos[1];
        FIELD(arg0, f32, 0xD5C) = (f32)arg0->pos[2];
        break;
    case 1:
        temp_f2 = FIELD(arg0, f32, 0xD54) - arg0->pos[0];
        temp_f0 = FIELD(arg0, f32, 0xD5C) - arg0->pos[2];
        if (!(func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 200.0f)) {
            arg0->unkC2B = 0;
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            func_00576690(arg0, 0x32);
            F2_func_00658A80((u8 *)arg0);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_00658700(Thing *arg0) {
    Vec3 v;
    f32 *var_a0;
    f32 temp_f1;
    f32 var_f0;
    s32 var_v1_2;
    u8 *temp_v0;
    u8 temp_a0;

    u8 var_v1;

    arg0->unk54A |= 5;
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x11);
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    default:
        arg0->visible = 0;
        break;
    case 0:
        arg0->hp = arg0->maxHp;
        func_00576690(arg0, 8);
        F2_func_0065A670((u8 *)arg0, 1);
        arg0->unkBA3 = arg0->unkBAC[0] + 1;
        temp_v0 = func_00602EA0(D_00306590.unk1C, D_00306590.unk1E, (u16)arg0->unkBAC[9]);
        var_v1 = 0xFF;
        if (temp_v0 != NULL) {
            arg0->pos[0] = (f32)FIELD(temp_v0, s32, 4);
            arg0->pos[1] = (f32)FIELD(temp_v0, s32, 8);
            arg0->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
            arg0->rot[1] = (s16)FIELD(temp_v0, u16, 2);
            func_006050D0(arg0);
        case 0xA:
            arg0->act[2] = 1;
            arg0->visible = 1;
            F2_func_00659EA0(arg0, 6, 0.0f);
            var_a0 = &v.x;
            var_v1_2 = 0xC;
            if (var_a0 != NULL) {
                do {
                    FIELD(var_a0, s8, 0) = 0;
                    var_v1_2 -= 1;
                    var_a0 = (f32 *)((u8 *)var_a0 + 1);
                } while (var_v1_2 != 0);
            }
            arg0->unkC40 = F2_D_0024929C;
            temp_f1 = FIELD(arg0, f32, 0x1EC) / F2_D_0024929C;
            if (!(temp_f1 <= 0.0f)) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                v.z = var_f0 * ((f32)arg0->unkE / temp_f1);
                func_00191590(&v.x, (F2_D_0024928C * (f32)((arg0->rot[1] + (arg0->act[3] << 0xE)) & 0xFFFF)) / 65536.0f);
            }
            FIELD(arg0, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
            FIELD(arg0, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
            FIELD(arg0, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
            FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
            return;
        }
        arg0->act[2] = var_v1;
        break;
    case 1:
        arg0->unkBA5 = 1;
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        func_0055C030(arg0, arg0->unkC40);
        F2_func_0065B0A0((u8 *)arg0);
        if (!(arg0->layers[0].unk0 < (4.0f + FIELD(arg0, f32, 0x1EC)))) {
            var_v1 = arg0->act[2] + 1;
            arg0->act[2] = var_v1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a0 + 1;
        arg0->pos[1] = arg0->unk170;
        arg0->prevPos[1] = arg0->unk170;
        F2_func_00659EA0(arg0, 9, 0.0f);
        break;
    case 3:
        arg0->unkBA5 = 0;
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (arg0->pos[0] < (f32)0x2C24) {
                arg0->unkC2B = 0;
                FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
                func_00576690(arg0, 0x32);
                F2_func_00658C20((u8 *)arg0);
                return;
            }
            F2_func_006590A0((u8 *)arg0, 5, 4);
            var_v1 = 0xA;
            arg0->act[2] = var_v1;
        }
        break;
    }
}


void F2_func_00658B00(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    if (!(func_001ADEF0(1) & 0xFFFF & 3)) {
        FIELD(arg0, s8, 9) = 0;
        return;
    }
    FIELD(arg0, s8, 9) = 1;
}


void F2_func_00658B50(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    if (!(func_001ADEF0(1) & 0xFFFF & 3)) {
        FIELD(arg0, s8, 9) = 0;
        return;
    }
    FIELD(arg0, s8, 9) = 1;
}


void F2_func_00658BA0(u8 *arg0) {
    if (!(((f32)0x2CE0 - FIELD(arg0, f32, 0x38)) <= 50.0f)) {
        FIELD(arg0, s8, 8) = 1;
        FIELD(arg0, s8, 9) = 0xD;
        return;
    }
    if ((s8)F2_func_0065AC00(arg0) == 0) {
        FIELD(arg0, s8, 8) = 1;
        FIELD(arg0, s8, 9) = 0;
    }
}


void F2_func_00658CF0(Thing *arg0, DrawObjFull *arg1) {
    u8 var_v1;

    if (func_005765B0(arg0, arg1, 0x8000, FIELD(arg0, f32, 0xBD4)) != 0) {
        arg0->act[0] = 2;
        arg0->act[1] = 0;
        return;
    }
    if ((arg0->unkBD8 < -0x4000) || (arg0->unkBD8 >= 0x4001)) {
        var_v1 = 4;
        arg0->act[0] = 1;
    } else if (arg0->unkBD4 < FIELD(arg0, f32, 0xBD4)) {
        var_v1 = 3;
        arg0->act[0] = 1;
    } else if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
        var_v1 = 6;
        arg0->act[0] = 1;
    } else {
        var_v1 = 4;
        arg0->act[0] = 1;
    }
    arg0->act[1] = var_v1;
}


void F2_func_00658DD0(Thing *arg0, DrawObjFull *arg1) {
    s64 temp_v1;

    u8 var_v1;

    if (func_005765B0(arg0, arg1, 0x8000, FIELD(arg0, f32, 0xBD4)) != 0) {
        temp_v1 = (s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 8));
        if (temp_v1 <= 0) {
            var_v1 = 2;
            arg0->act[0] = 2;
        } else if (temp_v1 < 6) {
            var_v1 = 3;
            arg0->act[0] = 2;
        } else {
            var_v1 = 4;
            arg0->act[0] = 2;
        }
    } else {
        if ((arg0->unkBD8 < -0x4000) || (arg0->unkBD8 >= 0x4001)) {
            var_v1 = 4;
            arg0->act[0] = 1;
        } else if (arg0->unkBD4 < FIELD(arg0, f32, 0xBD8)) {
            if (!(func_00191A70(arg1->unk38[1] - arg0->pos[1]) <= 25.0f)) {
                var_v1 = 4;
                arg0->act[0] = 1;
            } else if (arg0->unkBD4 < FIELD(arg0, f32, 0xBD4)) {
                var_v1 = 3;
                arg0->act[0] = 1;
            } else {
                var_v1 = 5;
                arg0->act[0] = 1;
            }
        } else if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
            var_v1 = 6;
            arg0->act[0] = 1;
        } else {
            var_v1 = 4;
            arg0->act[0] = 1;
        }
    }
    arg0->act[1] = var_v1;
}


void F2_func_00658F80(Thing *arg0, DrawObjFull *arg1) {
    u8 var_v0;

    if (!(((f32)0x2CE0 - arg0->pos[0]) <= 50.0f)) {
        var_v0 = 0xD;
        arg0->act[0] = 1;
        goto block_9;
    }
    if (func_005765B0(arg0, arg1, 0x3FFC, FIELD(arg0, f32, 0xBD4)) != 0) {
        var_v0 = 5;
        arg0->act[0] = 2;
        goto block_9;
    }
    if ((FIELD(arg0, s16, 0xD26) <= 0) && (arg0->unkBD4 < FIELD(arg0, f32, 0xBD8))) {
        var_v0 = 6;
        arg0->act[0] = 2;
        goto block_9;
    }
    if ((s8)F2_func_0065AC00((u8 *)arg0) == 0) {
        var_v0 = 3;
        arg0->act[0] = 1;
block_9:
        arg0->act[1] = var_v0;
    }
    if ((D_0048BF60.unk1D != func_001AF440((s32)arg0->scenario)) && (arg0->act[0] == 2)) {
        arg0->act[0] = 1;
        arg0->act[1] = 3;
    }
}


void F2_func_006590A0(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_00659200(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_006590F0(u8 *arg0) {
    u8 frame[0x30];
    s16 temp_v1;
    s64 temp_v1_2;
    s8 var_v1;

    switch (FIELD(arg0, u8, 8)) {
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 4:
            temp_v1 = FIELD(arg0, s16, 0xBF4);
            if (temp_v1 >= -0x3FFF) {
                var_v1 = 1;
                if (temp_v1 < 0x4001) {
                    FIELD(arg0, s8, 0xB) = 0;
                    return;
                }
                goto block_6;
            }
            var_v1 = 1;
block_6:
            FIELD(arg0, s8, 0xB) = var_v1;
            break;
        case 7:
            if (func_00585620((f32 *)((u8 *)(u8 *)arg0 + 0x38), (f32 *)(frame + 0x20)) & 0xFF) {
                temp_v1_2 = (s16)(((s16)func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x20)) - FIELD(arg0, s16, 0x92)));
                if (temp_v1_2 >= -0x3FFF) {
                    var_v1 = 1;
                    if (temp_v1_2 < 0x4001) {
                        FIELD(arg0, s8, 0xB) = 0;
                        return;
                    }
                    FIELD(arg0, s8, 0xB) = var_v1;
                    return;
                }
                var_v1 = 1;
                FIELD(arg0, s8, 0xB) = var_v1;
                return;
            }
            break;
        }
        break;
    case 2:
        if (FIELD(arg0, u8, 9) == 1) {
            var_v1 = ((FIELD(arg0, u8, 0xD24) & 0xF) * 0x10) | (FIELD(arg0, u8, 0xD25) & 0xF);
            FIELD(arg0, s8, 0xB) = var_v1;
        }
        break;
    }
}


void F2_func_00659200(u8 *arg0) {
    u8 temp_v0_2;

    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    switch (FIELD(arg0, u8, 8)) {
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 0:
            FIELD(arg0, s16, 0xE) = (s16)((func_001ADEF0(1) & 0xFFFF & 1) + 1);
            break;
        case 1:
            FIELD(arg0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C);
            break;
        case 3:
            FIELD(arg0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
            break;
        case 2:
        case 4:
        case 7:
            FIELD(arg0, s16, 0xE) = (s16)((s16)(s64)((s32)(func_001ADEF0(1) & 0xFFFF) % 50) + 0x96);
            break;
        case 5:
            FIELD(arg0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 300) + 0x12C) / (s32)D_0023BF7C);
            break;
        case 6:
            FIELD(arg0, s16, 0xE) = (s16)(0x3C / (s32)D_0023BF7C);
            break;
        case 8:
        case 9:
            FIELD(arg0, s16, 0xE) = (s16)((s32)((s32)(func_001ADEF0(1) & 0xFFFF) % 60) / (s32)D_0023BF7C);
            break;
        }
        break;
    case 2:
        temp_v0_2 = FIELD(arg0, u8, 9);
        if (temp_v0_2 == 0) {
            FIELD(arg0, s16, 0xE) = (s16)((s16)(s64)((s32)(func_001ADEF0(1) & 0xFFFF) % 50) + 0x96);
            break;
        }
        if (temp_v0_2 == 2) {
            FIELD(arg0, s16, 0xE) = (s16)(0x3C / (s32)D_0023BF7C);
            break;
        }
        break;
    case 4:
        if (FIELD(arg0, u8, 9) == 2) {
            FIELD(arg0, s16, 0xE) = (s16)((func_001ADEF0(1) & 0xFFFF & 3) + 2);
            break;
        }
        break;
    case 5:
        if (FIELD(arg0, u8, 9) == 4) {
            FIELD(arg0, s16, 0xE) = (s16)((s16)(s64)((s32)(func_001ADEF0(1) & 0xFFFF) % 50) + 0x96);
            break;
        }
        break;
    }
    F2_func_006590F0(arg0);
}


s32 F2_func_006595B0(Thing *arg0, DrawObjFull *arg1) {
    s64 temp_s0;

    func_001B79B0(arg0, 6, 0);
    FIELD(arg0, s32, 0x138) = (s32)(FIELD(arg0, s32, 0x138) * 2);
    temp_s0 = (s8)(func_0060F0C0(arg0, arg1, 0x3E8));
    if (temp_s0 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    if (temp_s0 == 1) {
        func_00577CA0(arg0, 0);
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        arg0->parts[0x21] |= 1;
        if ((arg0->unk520 == 6) || (arg0->unk520 == 7)) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        if (arg0->act[1] == 1) {
            if (temp_s0 == 1) {
                arg0->act[0] = 3;
                arg0->act[1] = 1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                return 1;
            }
            func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
            return 2;
        }
        if (temp_s0 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    case 3:
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    case 4:
        if ((temp_s0 == 1) && (arg0->act[1] == 1)) {
            arg0->act[0] = 3;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    default:
        if ((arg0->unk520 == 6) || (arg0->unk520 == 7)) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
        } else {
            arg0->act[0] = 3;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        return 1;
    }
}


s32 F2_func_006597A0(Thing *arg0, DrawObjFull *arg1) {
    s64 temp_s0;

    u8 var_v0;

    func_001B79B0(arg0, 0x16, 0);
    temp_s0 = (s8)(func_0060F0C0(arg0, arg1, 0x3E8));
    if (temp_s0 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    if (temp_s0 != 0) {
        arg0->pad140[0] = 2;
    }
    if (temp_s0 == 1) {
        arg0->pad140[0] = 2;
    }
    if (temp_s0 == 1) {
        func_00577CA0(arg0, 0);
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        arg0->parts[0x21] |= 1;
        arg0->act[0] = 3;
        var_v0 = ((s32)arg0->pad140[0] % 3) + 2;
block_24:
        arg0->act[1] = var_v0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        return 1;
    case 3:
        if (temp_s0 == 1) {
            var_v0 = 4;
            if (arg0->act[1] != 4) {
                arg0->act[0] = 3;
                goto block_24;
            }
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    case 4:
        if ((temp_s0 == 1) && (arg0->act[1] == 1)) {
            arg0->act[0] = 3;
            arg0->act[1] = 4;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    default:
        if ((arg0->unk520 == 6) || (arg0->unk520 == 7)) {
            var_v0 = 5;
            arg0->act[0] = 3;
        } else {
            arg0->act[0] = 3;
            var_v0 = ((s32)arg0->pad140[0] % 3) + 2;
        }
        goto block_24;
    }
}


s32 F2_func_00659990(Thing *arg0, DrawObjFull *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_v0;

    s64 temp_s0;

    if (arg0->pad120[0x1E] != 1) {
        temp_v1 = FIELD(arg0, s32, 0x138);
        var_v0 = temp_v1 >> 2;
        if (temp_v1 < 0) {
            var_v0 = (s32)(temp_v1 + 3) >> 2;
        }
        goto block_17;
    }
    if (arg0->unk520 == 0x1F) {
        temp_f1 = arg0->layers[0].unk0;
        if ((temp_f1 < 30.0f) || !(temp_f1 <= 120.0f)) {
            goto block_6;
        }
    } else {
block_6:
        if (arg0->unk520 == 0x1E) {
            temp_f1_2 = arg0->layers[0].unk0;
            if (!(temp_f1_2 < 50.0f)) {
                if (!(temp_f1_2 <= 90.0f)) {
                    goto block_10;
                }
            } else {
block_10:
                if ((temp_f1_2 < 150.0f) || !(temp_f1_2 <= 190.0f)) {
                    goto block_12;
                }
            }
        } else {
block_12:
            temp_v1_3 = FIELD(arg0, s32, 0x138);
            var_v0 = temp_v1_3 >> 1;
            if (temp_v1_3 < 0) {
                var_v0 = (s32)(temp_v1_3 + 1) >> 1;
            }
block_17:
            FIELD(arg0, s32, 0x138) = var_v0;
        }
    }
    func_001B79B0(arg0, 0x26, 0);
    temp_s0 = (s8)(func_0060F0C0(arg0, arg1, 0x3E8));
    if (temp_s0 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        if (D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) {
            FIELD(arg0, s16, 0xD28) = 0;
        }
        if (temp_s0 == 1) {
            arg0->act[0] = 4;
            arg0->act[1] = 4;
            goto block_29;
        }
        if (arg0->pad140[0] == 2) {
            arg0->act[0] = 3;
            arg0->act[1] = 6;
block_29:
            arg0->parts[0x21] |= 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    case 3:
        if (temp_s0 == 1) {
            arg0->act[0] = 4;
            arg0->act[1] = 4;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    case 4:
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    default:
        if (temp_s0 == 1) {
            arg0->act[0] = 4;
            arg0->act[1] = 4;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        if (arg0->pad140[0] == 2) {
            arg0->act[0] = 3;
            arg0->act[1] = 6;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        if ((arg0->act[1] == 0xB) || (arg0->act[1] == 0xC)) {
            func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
            return 2;
        }
        if (D_0048BF60.unk1D == func_001AF440((s32)arg0->scenario)) {
            FIELD(arg0, s16, 0xD28) = 0;
        }
        func_005777B0(F2_D_00249CF0, &arg0->padCD0[8]);
        return 2;
    }
}


void F2_func_00659C90(u8 *arg0) {
    u8 frame[0xF0];
    u8 temp_a0;

    u8 temp_v1;

    func_0018F7C0((f32 *)(frame + 0xA0));
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)(frame + 0xA0));
    if ((FIELD(arg0, u8, 8) == 5) && (FIELD(arg0, u8, 9) == 1) && (FIELD(arg0, u8, 0xA) != 0)) {
        func_00191C20((f32 *)((u8 *)(u8 *)arg0 + 0xD44), (f32 *)(frame + 0x60));
        func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x60));
    }
    temp_a0 = FIELD(arg0, u8, 8);
    switch (temp_a0) {
    case 1:
        temp_v1 = FIELD(arg0, u8, 9);
        if ((temp_v1 == 2) || (temp_v1 == 4) || (temp_v1 == 7)) {
            FIELD((frame + 0xE0), s64, 0) = (s64)FIELD(F2_D_00720268, s64, 0);
            FIELD((frame + 0xE0), f32, 8) = (f32)FIELD(F2_D_00720268, f32, 8);
            func_0018F830(0.0f, FIELD(((FIELD(arg0, u8, 5) * 4) + (s32)frame), f32, 0xE0), 0.0f, (f32 *)(frame + 0x20));
            func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x20));
        } else {
            if (temp_a0 == 2) {
            case 2:
                if (FIELD(arg0, u8, 9) != 0) {
                    goto block_13;
                }
                goto block_15;
            }
block_13:
            if ((temp_a0 == 5) && (FIELD(arg0, u8, 9) == 4)) {
block_15:
                func_0018F830(0.0f, D_00239DFC, 0.0f, (f32 *)(frame + 0x20));
                func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x20));
            } else {
            default:
                if (!(FIELD(arg0, u16, 0x546) & 8)) {
                    func_0018F830(FIELD(arg0, f32, 0xB4), FIELD(arg0, f32, 0xB8), FIELD(arg0, f32, 0xBC), (f32 *)(frame + 0x20));
                    func_00190DB0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0x20));
                }
            }
        }
        break;
    }
    FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) & 0xFFF7);
    func_001913A0((f32 *)((u8 *)(u8 *)arg0 + 0xC0), (const f32 *)((u8 *)(u8 *)arg0 + 0x4E4), (const f32 *)(frame + 0xA0));
    FIELD(arg0, f32, 0xC0) = (f32)(FIELD(arg0, f32, 0xC0) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0xC4) = (f32)(FIELD(arg0, f32, 0xC4) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0xC8) = (f32)(FIELD(arg0, f32, 0xC8) * FIELD(arg0, f32, 0xF0));
    FIELD(arg0, f32, 0x38) += FIELD(arg0, f32, 0xC0);
    FIELD(arg0, f32, 0x3C) += FIELD(arg0, f32, 0xC4);
    FIELD(arg0, f32, 0x40) += FIELD(arg0, f32, 0xC8);
}


void F2_func_00659EA0(Thing *arg0, s32 arg1, f32 fparg0) {
    f32 var_f13;

    var_f13 = 0.0f;
    if (arg0->unk520 != arg1) {
        if ((arg0->unk520 == 0x1F) || (arg1 == 0x1F) || (arg0->unk520 == 0x19)) {
            var_f13 = 20.0f;
        } else if ((arg0->unk520 == 0x18) || (arg0->unk520 == 0xA) || (arg0->unk520 == 0xB)) {
            var_f13 = 0.0f;
        } else if ((arg1 >= 6) && (arg1 < 0xA)) {
            func_0055C520(arg0);
            var_f13 = 10.0f;
        } else if (arg1 == 0x1C) {
            func_0055C520(arg0);
            var_f13 = 10.0f;
        } else if (arg0->act[0] == 1) {
            var_f13 = 10.0f;
        }
        func_00578150(arg0, (s16)(s16)arg1, fparg0, var_f13);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_00659FD0(Thing *arg0) {
    if ((arg0->act[0] == 4) && (arg0->act[1] == 4)) {
        func_00578150(arg0, 0x16, 350.0f, 0.0f);
        func_0055C4E0(arg0);
        return;
    }
    func_00578150(arg0, 0, 0.0f, 0.0f);
    func_0055C4E0(arg0);
}


s32 F2_func_0065A100(Thing *arg0) {
    DrawObjFull *var_a3;
    s32 var_s1;
    s64 temp_v1;
    s64 var_a1;
    u8 *temp_s0;

    temp_s0 = arg0->target;
    var_s1 = 0;
    if (temp_s0 == NULL) {
        return 0;
    }
    if (FIELD(temp_s0, u8, 2) != 0) {
        return 0;
    }
    if (((s8)(func_00579C60(arg0))) == 0) {
        return 0;
    }
    if (func_00636E80((DrawObjFull *) temp_s0) & 0xFF) {
        return 0;
    }
    if (FIELD(temp_s0, u8, 0x54B) == 0x1A) {
        return 0;
    }
    var_a3 = D_0023BDF4;
    while (var_a3 != NULL) {
        if ((var_a3 != (void *)arg0) && (var_a3->active != 0) && (var_a3->visible != 0) && (var_a3->kind == 0x12) && (arg0->def == 0) && (var_a3->act[0] == 2) && (var_a3->act[1] == 1) && ((var_a3->unkD10[0x10] - 1) == FIELD(temp_s0, u8, 3))) {
            var_s1 = (var_s1 | ((1 << var_a3->unkD10[0x11]) & 0xFF)) & 0xFF;
        }
        var_a3 = var_a3->next;
    }
    temp_v1 = (s16)((FIELD(temp_s0, s16, 0x92) - arg0->rot[1]));
    var_a1 = 0;
    if ((temp_v1 >= -0x4000) && (temp_v1 < 0x4001)) {
        var_a1 = 1;
    }
    if (var_s1 & 0xFF & (1 << ((s8)(var_a1)))) {
        return 0;
    }
    arg0->pushB.unk2[0] = FIELD(temp_s0, u8, 3) + 1;
    arg0->pushB.unk2[1] = (u8) var_a1;
    return 1;
}


s32 F2_func_0065A2B0(u8 *arg0) {
    u8 frame[0x90];
    Vec3 v;
    u8 *temp_s0;

    u8 *temp_v0;

    temp_s0 = FIELD(arg0, u8 *, 0x24);
    FIELD((frame + 0x50), u128, 0) = (u128)FIELD(F2_D_00720280, u128, 0);
    FIELD((frame + 0x50), s64, 0x10) = (s64)FIELD(F2_D_00720280, s64, 0x10);
    if (temp_s0 == NULL) {
        return 0;
    }
    if ((s32)FIELD(arg0, u8, 0xD24) <= 0) {
        return 0;
    }
    func_003405D0(FIELD(temp_s0, f32, 0xBC), (f32 *)(frame + 0x80), (const f32 *)((FIELD(arg0, u8, 0xD25) * 0xC) + (s32)frame + 0x50));
    func_00191410((f32 *)(frame + 0x80), FIELD(FIELD(temp_s0, u8 *, 0x34), f32 *, 0x848));
    func_003404F0((f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)((Vec3 *) (frame + 0x80)), (const f32 *)((Vec3 *) (FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x848) + 0x30)));
    if (FIELD(arg0, u8, 0xD25) == 1) {
        temp_v0 = FIELD(temp_s0, u8 *, 0x34);
        func_00340410(&v.x, (const f32 *)(FIELD(temp_v0, s32, 0x84C) + 0x30), (const f32 *)(FIELD(temp_v0, u8 *, 0x848) + 0x30));
        func_00191590(&v.x, (F2_D_0024928C * (f32)(-FIELD(temp_s0, s16, 0x92) & 0xFFFF)) / 65536.0f);
        if ((v.y != 0.0f) && (v.z != 0.0f)) {
            v.x = 0.0f;
            func_00191750(&v.x);
            FIELD(arg0, s16, 0x90) = (s16)(0x4000 - ((s16)(s64)(s32)(0.5f + ((65536.0f * func_00191B50(v.y, v.z)) / F2_D_0024928C)) & 0xFFFF));
        } else {
            goto block_9;
        }
    } else {
block_9:
        FIELD(arg0, s16, 0x90) = 0;
    }
    FIELD(arg0, s16, 0x92) = func_00346C50((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)((u8 *)temp_s0 + 0x38));
    return 1;
}


s32 F2_func_0065A490(Thing *arg0, DrawObjFull *arg1) {
    if (func_00636E80(arg1) & 0xFF) {
        return 1;
    }
    if ((s8)func_00579C60(arg0) == 0) {
        return 1;
    }
    switch (arg1->unk54F) {
    case 0x1A:
    case 0xA0:
    case 0xB0:
        return 1;
    case 0x90:
        if (arg1->unkF4[0x4C] == 2) {
            return 1;
        }
    default:
        return 0;
    case 0x41:
        switch (arg1->unkB98) {
        case 6:
        case 7:
        case 2:
            return 1;
        }
        break;
    }
}


s32 F2_func_0065A590(u8 *arg0) {
    f32 temp_f0;

    if (FIELD(arg0, u8, 5) != 0) {
        return 0;
    }
    if (FIELD(arg0, u8, 4) == 1) {
        return 0;
    }
    if (func_00585620((f32 *)((u8 *)(u8 *)arg0 + 0x38), (f32 *)((u8 *)(u8 *)arg0 + 0xC60)) & 0xFF) {
        temp_f0 = func_001916E0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)((u8 *)(u8 *)arg0 + 0xC60));
        if (!(temp_f0 <= 200.0f)) {
            F2_func_006590A0(arg0, 1, 7);
        } else if (!(temp_f0 <= 50.0f)) {
            F2_func_006590A0(arg0, 1, 8);
        } else {
            F2_func_006590A0(arg0, 1, 9);
        }
        return 1;
    }
    return 0;
}


void F2_func_0065A670(u8 *arg0, s32 arg1) {
    u8 frame[0x10];
    s32 temp_a2;
    s32 temp_v1;
    s64 temp_t7;
    u8 temp_a3;

    u8 *temp_a2_2;

    temp_a3 = FIELD(arg0, u8, 5);
    if ((temp_a3 != 2) && ((temp_a3 != 0) || (FIELD(arg0, u8, 4) != 1))) {
        temp_t7 = (s8)(arg1);
        if (temp_a3 != temp_t7) {
            FIELD((frame + 0x8), f32, 0) = (f32)F2_D_00249CF8;
            FIELD((frame + 0x8), s16, 4) = (s16)F2_D_00249CFC;
            FIELD(arg0, u8, 5) = (u8)arg1;
            temp_a2 = temp_t7 * 8;
            FIELD(arg0, s16, 0xBD2) = (s16)(arg1 & 0xFF);
            temp_a2_2 = (u8 *)((temp_t7 * 3) + (s32)frame);
            FIELD((F2_D_00760633 + (FIELD(arg0, u8, 0xBB0) * 0x60)), s8, 0) = (s8)arg1;
            FIELD(arg0, s32, 0x1A8) = (s32)F2_D_00720940[temp_t7];
            FIELD(arg0, s32, 0x1D8) = (s32)F2_D_007209F0[temp_t7];
            temp_v1 = F2_D_00720A40[temp_t7];
            FIELD(arg0, f32, 0xC8C) = (f32)FIELD(temp_v1, f32, 0);
            FIELD(arg0, f32, 0xC90) = (f32)FIELD(temp_v1, f32, 4);
            FIELD(arg0, f32, 0xC94) = (f32)FIELD(temp_v1, f32, 8);
            FIELD(arg0, f32, 0xC98) = (f32)FIELD(temp_v1, f32, 0xC);
            FIELD(arg0, f32, 0x1AC) = (f32)FIELD(arg0, f32, 0xC8C);
            FIELD(arg0, f32, 0x1B0) = (f32)FIELD(arg0, f32, 0xC90);
            FIELD(arg0, f32, 0x1B4) = (f32)FIELD(arg0, f32, 0xC94);
            FIELD(arg0, f32, 0x1B8) = (f32)FIELD(arg0, f32, 0xC98);
            FIELD(arg0, f32, 0x1BC) = (f32)FIELD(arg0, f32, 0x1AC);
            FIELD(arg0, f32, 0x1C0) = (f32)FIELD(arg0, f32, 0x1B0);
            FIELD(arg0, f32, 0x1C4) = (f32)FIELD(arg0, f32, 0x1B4);
            FIELD(arg0, f32, 0x1C8) = (f32)FIELD(arg0, f32, 0x1B8);
            FIELD(arg0, f32, 0xBD4) = (f32)FIELD((F2_D_00720210 + temp_a2), f32, 0);
            FIELD(arg0, f32, 0xBD8) = (f32)FIELD((F2_D_00720214 + temp_a2), f32, 0);
            FIELD(arg0, u8, 0xCE4) = (u8)FIELD(temp_a2_2, u8, 8);
            FIELD(arg0, u8, 0xCE5) = (u8)FIELD(temp_a2_2, u8, 9);
            FIELD(arg0, u8, 0xCE6) = (u8)FIELD(temp_a2_2, u8, 0xA);
        }
    }
}


s32 F2_func_0065A7E0(u8 *arg0) {
    u8 frame[0xD0];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *temp_s1;
    f32 *var_v1;

    s32 var_v0;

    FIELD(&v3.x, s64, 0) = (s64)FIELD(F2_D_00720298, s64, 0);
    FIELD(&v3.x, f32, 8) = (f32)FIELD(F2_D_00720298, f32, 8);
    FIELD(&v2.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v2.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    v2.y += v3.y;
    func_00191590(&v3.x, (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) &v3.x), (const f32 *)((Vec3 *) &v3.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    var_v1 = (f32 *)(frame + 0x70);
    if (func_005494C0(&v3.x, &v2.x, (f32 *)(frame + 0xA0), (f32 *)(frame + 0x90), -1, 0, (s32 *)(frame + 0xCC)) != 0) {
        var_v0 = 0xC;
        if (var_v1 != NULL) {
            do {
                FIELD(var_v1, s8, 0) = 0;
                var_v0 -= 1;
                var_v1 = (f32 *)((u8 *)var_v1 + 1);
            } while (var_v0 != 0);
        }
        temp_s1 = (f32 *)((u8 *)(u8 *)arg0 + 0x50);
        FIELD(arg0, f32, 0xD2C) = (f32)FIELD((frame + 0x90), f32, 0);
        FIELD(arg0, f32, 0xD30) = (f32)FIELD((frame + 0x90), f32, 4);
        FIELD(arg0, f32, 0xD34) = (f32)FIELD((frame + 0x90), f32, 8);
        FIELD(arg0, f32, 0xD38) = (f32)FIELD((frame + 0xA0), f32, 0);
        FIELD(arg0, f32, 0xD3C) = (f32)FIELD((frame + 0xA0), f32, 4);
        FIELD(arg0, f32, 0xD40) = (f32)FIELD((frame + 0xA0), f32, 8);
        func_00577E00((f32 *)((u8 *)(u8 *)arg0 + 0xD44), (const f32 *)(frame + 0x90), 1);
        FIELD(arg0, u16, 0x92) = func_00346C50((const f32 *)(frame + 0x70), (const f32 *)(frame + 0x90));
        FIELD(arg0, f32, 0x38) = (f32)(FIELD(arg0, f32, 0xD38) + FIELD(arg0, f32, 0xD2C));
        FIELD(arg0, f32, 0x40) = (f32)(FIELD(arg0, f32, 0xD40) + FIELD(arg0, f32, 0xD34));
        func_0018F7C0(temp_s1);
        func_00340310(FIELD(arg0, s16, 0x90), (s16)FIELD(arg0, u16, 0x92), FIELD(arg0, s16, 0x94), temp_s1);
        func_00191C20((f32 *)((u8 *)(u8 *)arg0 + 0xD44), (f32 *)(frame + 0x30));
        func_00190DB0(temp_s1, (const f32 *)(frame + 0x30));
        func_001913A0(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xD8), temp_s1);
        FIELD(arg0, f32, 0x38) += (v.x + FIELD(arg0, f32, 0xE4));
        FIELD(arg0, f32, 0x3C) += (v.y + FIELD(arg0, f32, 0xE8));
        FIELD(arg0, f32, 0x40) += (v.z + FIELD(arg0, f32, 0xEC));
        FIELD(arg0, s32, 0xE0) = 0;
        FIELD(arg0, s32, 0xDC) = 0;
        FIELD(arg0, s32, 0xD8) = 0;
        FIELD(arg0, f32, 0xEC) = 0.0f;
        FIELD(arg0, f32, 0xE8) = 0.0f;
        FIELD(arg0, f32, 0xE4) = 0.0f;
        FIELD(temp_s1, f32, 0x30) = (f32)FIELD(arg0, f32, 0x38);
        FIELD(temp_s1, f32, 0x34) = (f32)FIELD(arg0, f32, 0x3C);
        FIELD(temp_s1, f32, 0x38) = (f32)FIELD(arg0, f32, 0x40);
        return 1;
    }
    return 0;
}


void F2_func_0065AA20(u8 *arg0) {
    DrawObjFull *var_s0;

    var_s0 = D_0023BDF4;
    if (FIELD(arg0, u8, 5) != 2) {
        return;
    }
loop_9:
    if (var_s0 == NULL) {
        return;
    }
    if ((var_s0->active != 0) && (var_s0->kind == 0x12) && (var_s0->unkBBA == 1) && (FIELD(var_s0, u8, 0xC48) == 4) && (D_00386310[var_s0->unkB98] == 0xFF)) {
        FIELD(var_s0, u8, 0xC48) = 5;
        FIELD((D_0071A05A + (var_s0->unkB98 * 0x60)), s8, 0) = 5;
        func_00576690((Thing *) var_s0, 0x32);
        F2_func_006590A0((u8 *)var_s0, 5, 4);
        return;
    }
    var_s0 = var_s0->next;
    goto loop_9;
}


s32 F2_func_0065AB10(u8 *arg0, u8 *arg1) {
    f32 temp_f0;
    f32 var_f20;
    s64 temp_v0;
    s64 var_s0;

    s64 var_s1;

    var_s1 = -1;
    var_s0 = 0;
    var_f20 = 1000.0f;
    do {
        temp_f0 = func_00191A70(FIELD(arg0, f32, 0x40) - F2_D_007201F8[var_s0]);
        if (temp_f0 < var_f20) {
            var_f20 = temp_f0;
            var_s1 = (s8)(var_s0);
        }
        var_s0 += 1;
    } while (var_s0 < 3);
    temp_v0 = (s8)(var_s1);
    if ((temp_v0 >= 0) && (arg1 != NULL)) {
        FIELD(arg1, f32, 0) = (f32)0x2CE0;
        FIELD(arg1, f32, 4) = (f32) -0xA8C;
        FIELD(arg1, f32, 8) = (f32)F2_D_007201F8[temp_v0];
    }
    return var_s1;
}


s32 F2_func_0065AC00(u8 *arg0) {
    if ((D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) && (FIELD(arg0, s16, 0xD28) <= 0)) {
        FIELD(arg0, u8, 0xBBB) = F2_func_0065AB10(arg0, NULL);
        FIELD(arg0, s8, 8) = 1;
        switch (FIELD(arg0, u8, 0xBBB)) {
        case 0:
            FIELD(arg0, s8, 9) = 0xC;
            FIELD(arg0, s8, 0xB) = 1;
            break;
        case 1:
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                FIELD(arg0, s8, 9) = 0xB;
                FIELD(arg0, s8, 0xB) = 0;
            } else {
                FIELD(arg0, s8, 9) = 0xC;
                FIELD(arg0, s8, 0xB) = 2;
            }
            break;
        case 2:
            FIELD(arg0, s8, 9) = 0xB;
            FIELD(arg0, s8, 0xB) = 1;
            break;
        }
        return 1;
    }
    return 0;
}


void F2_func_0065ACF0(u8 *arg0) {
    u8 frame[0xC0];
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 var_f0;
    s64 var_v1;

    u8 temp_a1;

    FIELD(&v2.x, s64, 0) = (s64)FIELD(F2_D_007202A8, s64, 0);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_007202A8, f32, 8);
    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_007202B8, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_007202B8, f32, 8);
    if ((FIELD(arg0, u8, 0xC55) == 0) && ((temp_a1 = FIELD(arg0, u8, 8), (temp_a1 != 2)) || (FIELD(arg0, u8, 9) != 1) || ((s32)FIELD(arg0, u8, 0xA) >= 2))) {
        if ((FIELD(arg0, u8, 0xBBD) == 1) || (temp_a1 == 5)) {
            FIELD(arg0, s16, 0x90) = 0;
            return;
        }
        v2.z = (F2_D_002492A4 * FIELD(arg0, f32, 0xC98)) + FIELD(arg0, f32, 0xC94);
        func_00191590(&v2.x, (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
        func_003404F0((f32 *)(frame + 0x70), (const f32 *)((Vec3 *) &v2.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        FIELD(frame, Vec3, 0x70).y = func_005E5B40((f32 *)(frame + 0x70), (frame + 0xBF), 0xFF);
        v.z = (D_00239D50 * FIELD(arg0, f32, 0xC98)) + FIELD(arg0, f32, 0xC94);
        func_00191590(&v.x, (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
        func_003404F0((f32 *)(frame + 0x80), (const f32 *)((Vec3 *) &v.x), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        FIELD(frame, Vec3, 0x80).y = func_005E5B40((f32 *)(frame + 0x80), (frame + 0xBE), 0xFF);
        if (FIELD(frame, u8, 0xBF) != 0xFF) {
            if (FIELD(frame, u8, 0xBE) == 0xFF) {
                return;
            }
            temp_f0 = func_00191A70(FIELD(frame, Vec3, 0x70).y - FIELD(frame, Vec3, 0x80).y);
            if (FIELD(frame, u8, 0xBF) != 1) {
                if (FIELD(frame, u8, 0xBE) == 1) {
                    goto block_13;
                }
                if (!(temp_f0 <= 5.0f) && (temp_f0 < 99.0f)) {
                    FIELD(&v4.x, s64, 0) = (s64)FIELD((frame + 0x70), s64, 0);
                    FIELD(&v4.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x70).z;
                    FIELD(&v5.x, s64, 0) = (s64)FIELD((frame + 0x80), s64, 0);
                    FIELD(&v5.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x80).z;
                    goto block_19;
                }
                FIELD(arg0, s16, 0x90) = 0;
                return;
            }
block_13:
            FIELD(&v4.x, s64, 0) = (s64)FIELD((frame + 0x70), s64, 0);
            FIELD(&v4.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x70).z;
            FIELD(&v5.x, s64, 0) = (s64)FIELD((frame + 0x80), s64, 0);
            FIELD(&v5.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x80).z;
block_19:
            v3.x = v4.x;
            v3.y = v5.y;
            v3.z = v4.z;
            temp_f20 = func_001916E0(&v5.x, &v3.x);
            var_f0 = func_001916E0(&v5.x, &v4.x);
            if (var_f0 == 0.0f) {
                var_f0 = D_00239CE4;
            }
            temp_f0_2 = func_00191AD0(temp_f20 / var_f0);
            if (v5.y <= v4.y) {
                var_v1 = -(s16)((s16)(((s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C)) & 0xFFFF)));
            } else {
                var_v1 = (s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / F2_D_0024928C));
            }
            FIELD(arg0, s16, 0x90) = (s16)var_v1;
        }
    }
}


s32 F2_func_0065B0A0(u8 *arg0) {
    u8 frame[0x40];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f3;
    s32 var_v0;

    u8 temp_a0;

    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    temp_a0 = FIELD(arg0, u8, 5);
    if (temp_a0 == 1) {
        var_f3 = F2_D_0024929C;
    } else {
        var_f3 = 1.0f;
    }
    temp_f1 = FIELD(arg0, f32, 0x1E4);
    temp_f2 = FIELD(arg0, f32, 0x1EC);
    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    if (!(temp_f1 < (temp_f2 - (var_f0 * var_f3))) && (temp_f1 < temp_f2)) {
        FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_007202C8, s64, 0);
        FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_007202C8, f32, 8);
        FIELD(arg0, f32, 0xD1C) = (f32)(FIELD(arg0, f32, 0x4E8) * FIELD((((temp_a0 & 0xFF) * 4) + (s32)frame), f32, 0x20));
        if ((s32)D_0023BF7C >= 0) {
            var_f0_2 = (f32)D_0023BF7C;
        } else {
            var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        FIELD(arg0, f32, 0xD0) = (f32)(2.0f * var_f0_2);
    } else if (!(temp_f1 < temp_f2)) {
        FIELD(arg0, f32, 0xD1C) -= FIELD(arg0, f32, 0xD0);
    }
    if ((FIELD(arg0, u8, 8) == 5) && (FIELD(arg0, u8, 9) == 4)) {
        return 0;
    }
    v.y += 200.0f;
    temp_f0 = func_005E5B40(&v.x, (frame + 0x3F), 0xFF);
    if (FIELD(frame, u8, 0x3F) != 0xFF) {
        FIELD(arg0, f32, 0x170) = temp_f0;
    }
    temp_f5 = FIELD(arg0, f32, 0x4E8);
    if (!(temp_f5 <= 3.0f)) {
        temp_f1_2 = FIELD(arg0, f32, 0x170);
        if (FIELD(arg0, f32, 0x3C) < temp_f1_2) {
            FIELD(arg0, f32, 0x3C) = temp_f1_2;
            FIELD(arg0, f32, 0x48) = temp_f1_2;
        }
        return 0;
    }
    var_v0 = 0;
    if ((temp_f5 + (FIELD(arg0, f32, 0x3C) + FIELD(arg0, f32, 0xD1C))) <= (FIELD(arg0, f32, 0x170) + (70.0f * FIELD(arg0, f32, 0xB8)))) {
        FIELD(arg0, f32, 0x4E8) = 0.0f;
        var_v0 = 1;
        FIELD(arg0, f32, 0xD1C) = 0.0f;
    }
    return var_v0;
}


s32 F2_func_0065B2C0(u8 *arg0) {
    u8 frame[0x30];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;

    s32 var_v0;

    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    temp_f2 = FIELD(arg0, f32, 0x1EC);
    temp_f1 = FIELD(arg0, f32, 0x1E4);
    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    if (!(temp_f1 < (temp_f2 - var_f0)) && (temp_f1 < temp_f2)) {
        if ((s32)D_0023BF7C >= 0) {
            var_f0_2 = (f32)D_0023BF7C;
        } else {
            var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        FIELD(arg0, f32, 0xD0) = (f32)(2.0f * var_f0_2);
        FIELD(arg0, s32, 0xD18) = 0;
        if ((s32)D_0023BF7C >= 0) {
            var_f2 = (f32)D_0023BF7C;
        } else {
            var_f2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        FIELD(arg0, f32, 0xD1C) = (f32)(FIELD(arg0, f32, 0x4E8) * var_f2);
        FIELD(arg0, f32, 0xD20) = (f32)FIELD(arg0, f32, 0x4EC);
        func_00191590((f32 *)((u8 *)(u8 *)arg0 + 0xD18), (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
    } else if (!(temp_f1 < temp_f2)) {
        FIELD(arg0, f32, 0xD1C) -= FIELD(arg0, f32, 0xD0);
    }
    v.y += 200.0f;
    temp_f0 = func_005E5B40(&v.x, (frame + 0x2F), 0xFF);
    if (FIELD(frame, u8, 0x2F) != 0xFF) {
        FIELD(arg0, f32, 0x170) = temp_f0;
    }
    temp_f4 = FIELD(arg0, f32, 0x4E8);
    if (!(temp_f4 <= 3.0f)) {
        temp_f1_2 = FIELD(arg0, f32, 0x170);
        if (FIELD(arg0, f32, 0x3C) < temp_f1_2) {
            FIELD(arg0, f32, 0x3C) = temp_f1_2;
            FIELD(arg0, f32, 0x48) = temp_f1_2;
        }
        return 0;
    }
    var_v0 = 0;
    if ((temp_f4 + (FIELD(arg0, f32, 0x3C) + FIELD(arg0, f32, 0xD1C))) <= (F2_D_002492A0 + FIELD(arg0, f32, 0x170))) {
        FIELD(arg0, f32, 0x4E8) = 0.0f;
        var_v0 = 1;
        FIELD(arg0, f32, 0xD1C) = 0.0f;
    }
    return var_v0;
}


void F2_func_0065B4E0(u8 *arg0) {
    if (FIELD(arg0, u8, 5) != 2) {
        if (((s32)D_00306590.unk1A >= 0x15) && ((s32)D_00306590.unk1A < 0x18)) {
            if (D_0048AD90[(s32)D_00306590.unk1C >> 5] & (1 << (D_00306590.unk1C & 0x1F))) {
                goto block_8;
            }
        } else if ((D_00306590.unk1A == 0xA) && (D_00306590.unk1C == 0x20) && (*D_003AEF55 == 3)) {
block_8:
            FIELD(arg0, s8, 1) = 0;
        }
    }
}


s32 F2_func_0065B580(u8 *arg0) {
    f32 temp_f0;
    s32 var_v0;

    u8 temp_v1;

    var_v0 = 0;
    if (FIELD(arg0, u8, 0xCDA) != 1) {
        return var_v0;
    }
    temp_v1 = FIELD(arg0, u8, 0xCDB);
    if (temp_v1 >= 0xE) {
        return var_v0;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 3: goto swNone_3;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 8: goto swNone_8;
    case 9: goto swNone_9;
    case 0xB: goto swNone_11;
    case 0xC: goto swNone_12;
    case 0xD: goto swNone_13;
    case 2: goto swNone_2;
    case 4: goto swNone_4;
    case 7: goto swNone_7;
    case 0xA: goto swNone_10;
    }
swNone_0:;
swNone_1:;
swNone_3:;
swNone_5:;
swNone_6:;
swNone_8:;
swNone_9:;
swNone_11:;
swNone_12:;
swNone_13:;
    func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
    FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
    if (temp_f0 <= 10.0f) {
        return 0;
    }
    if (temp_f0 < 500.0f) {
        FIELD(arg0, s8, 0xCE2) = 0;
        var_v0 = 1;
        ne_2:;
        ne_4:;
        ne_7:;
        ne_10:;
        return var_v0;
    }
    return 0;
    FIELD(arg0, s8, 0xCE2) = 0;
    var_v0 = 1;
swNone_2:;
swNone_4:;
swNone_7:;
swNone_10:;
    return var_v0;
}


void F2_func_0065B640(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 0xE;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_0065B660(u8 *arg0) {
    u8 frame[0x10];
    u8 *temp_a2;

    temp_a2 = D_004BEEF0[FIELD(FIELD(arg0, u8 *, 0x34), u16, 8)];
    if ((FIELD(arg0, u16, 0xBD2) == 0) && (FIELD(arg0, u8, 4) == 1)) {
        FIELD((s32)frame, u128, 0) = (u128)FIELD(F2_D_007202F0, u128, 0);
        FIELD(temp_a2, f32, 0x24) = (f32)FIELD(F2_D_007202E0, f32, 0);
        FIELD(temp_a2, f32, 0x28) = (f32)FIELD(F2_D_007202E0, f32, 4);
        FIELD(temp_a2, f32, 0x2C) = (f32)FIELD(F2_D_007202E0, f32, 8);
        FIELD(temp_a2, f32, 0x30) = (f32)FIELD(F2_D_007202E0, f32, 0xC);
        FIELD(temp_a2, f32, 4) = FIELD((s32)frame, f32, 0);
        FIELD(temp_a2, f32, 8) = (f32)FIELD((s32)frame, f32, 4);
        FIELD(temp_a2, f32, 0xC) = (f32)FIELD((s32)frame, f32, 8);
        FIELD(temp_a2, f32, 0x10) = (f32)FIELD((s32)frame, f32, 0xC);
        return;
    }
    FIELD(temp_a2, f32, 0x2C) = (f32)D_00239CD0;
    FIELD(temp_a2, f32, 0x28) = (f32)D_00239CD0;
    FIELD(temp_a2, f32, 0x24) = (f32)D_00239CD0;
    FIELD(temp_a2, f32, 0xC) = (f32)F2_D_00249148;
    FIELD(temp_a2, f32, 8) = (f32)F2_D_00249148;
    FIELD(temp_a2, f32, 4) = (f32)F2_D_00249148;
}


void F2_func_0065B730(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        if (arg0->rot[1] & 1) {
            func_00578DB0(0x2C, arg0, 0x33, 0, fparg0);
            func_00578DB0(0xC8, arg0, 0x34, 0, fparg0);
            return;
        }
        func_00578DB0(0x30, arg0, 0x33, 0, fparg0);
        func_00578DB0(0xC8, arg0, 0x34, 0, fparg0);
        break;
    case 0x65:
        func_00578E40(4, arg0, 0x30, 1, fparg0);
        break;
    case 0x69:
        func_00578DB0(0x32, arg0, 0x33, 0, fparg0);
        func_00578DB0(0xC8, arg0, 0x34, 0, fparg0);
        break;
    case 0x6E:
        func_00578F00(0x18, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x72, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0xB8, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x112, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x170, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x1D2, arg0, 0, 0xF, 1, fparg0);
        break;
    case 0x73:
        func_00578F00(0x5C, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x96, arg0, 0, 0xF, 1, fparg0);
        break;
    case 0xC8:
        func_00578E40(0xA, arg0, 0x33, 1, fparg0);
        func_00578DB0(0x36, arg0, 0xA, 0, fparg0);
        func_00579240(0x2C, arg0, 0, 0x1D, fparg0);
        func_00579240(0x56, arg0, 2, 0, fparg0);
        func_00578DB0(0x64, arg0, 9, 0, fparg0);
        func_00579240(0x6A, arg0, 0, 0x1E, fparg0);
        func_00579240(0x8A, arg0, 2, 0, fparg0);
        break;
    case 0xC9:
        func_00578E40(0xA, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x36, arg0, 0xA, 0, fparg0);
        func_00578F00(0x50, arg0, 0, 0xF, 1, fparg0);
        func_00578DB0(0x64, arg0, 9, 0, fparg0);
        func_00578F00(0x94, arg0, 0, 0xF, 1, fparg0);
        func_00578DB0(0xB4, arg0, 0xA, 0, fparg0);
        func_00578F00(0xDA, arg0, 0, 0xF, 1, fparg0);
        func_00578F00(0x116, arg0, 0, 0xF, 1, fparg0);
        func_00579240(0x2A, arg0, 0, 0x1D, fparg0);
        func_00579240(0x48, arg0, 2, 0, fparg0);
        func_00579240(0x68, arg0, 0, 0x1E, fparg0);
        func_00579240(0x80, arg0, 2, 0, fparg0);
        func_00579240(0xB2, arg0, 0, 0x1D, fparg0);
        func_00579240(0xCC, arg0, 2, 0, fparg0);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (arg0->pad143[5] == 2) {
            func_00578E40(4, arg0, 0x32, 0, fparg0);
        } else {
            func_00578E40(4, arg0, 0x30, 1, fparg0);
        }
        func_00578F00(0x18, arg0, 4, 0x11, 0, fparg0);
        break;
    case 0x136:
        if (arg0->pad143[5] == 2) {
            func_00578E40(4, arg0, 0x32, 0, fparg0);
        } else {
            func_00578E40(4, arg0, 0x30, 1, fparg0);
        }
        func_00578F00(0x50, arg0, 4, 0x11, 0, fparg0);
        break;
    case 0x13D:
        if (arg0->pad143[5] == 2) {
            func_00578E40(4, arg0, 0x32, 0, fparg0);
        } else {
            func_00578E40(4, arg0, 0x30, 1, fparg0);
        }
        func_00578F00(0x52, arg0, 4, 0x11, 0, fparg0);
        break;
    case 0x137:
        if (arg0->pad143[5] == 2) {
            func_00578E40(4, arg0, 0x32, 0, fparg0);
        } else {
            func_00578E40(4, arg0, 0x30, 1, fparg0);
        }
        func_00578F00(0x3C, arg0, 4, 0x11, 0, fparg0);
        func_00578F00(0xBE, arg0, 4, 0x11, 0, fparg0);
    case 0x13E:
        if (arg0->pad143[5] == 2) {
            func_00578E40(4, arg0, 0x32, 0, fparg0);
        } else {
            func_00578E40(4, arg0, 0x30, 1, fparg0);
        }
        func_00578F00(0x44, arg0, 4, 0x11, 0, fparg0);
        func_00578F00(0xAA, arg0, 4, 0x11, 0, fparg0);
        break;
    }
}


void F2_func_0065BE00(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        if ((arg0->unk5 == 2) && (func_001ADEF0(1) & 0xFFFF & 1)) {
            F2_func_0065C9F0(0x34, (DrawObjFull *) arg0, 8, 2, fparg0);
            F2_func_0065C9F0(0x5E, (DrawObjFull *) arg0, 8, 2, fparg0);
            F2_func_0065C9F0(0x76, (DrawObjFull *) arg0, 8, 2, fparg0);
        }
        break;
    case 0x65:
        if (arg0->unk5 == 2) {
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                F2_func_0065C9F0(0x30, (DrawObjFull *) arg0, 8, 2, fparg0);
                F2_func_0065C9F0(0x54, (DrawObjFull *) arg0, 8, 2, fparg0);
                F2_func_0065C9F0(0x8C, (DrawObjFull *) arg0, 8, 2, fparg0);
            }
        }
        F2_func_0065C9F0(0x10, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x16, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x1E, (DrawObjFull *) arg0, 0, 2, fparg0);
        break;
    case 0x96:
        F2_func_0065C9F0(0xA, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x18, (DrawObjFull *) arg0, 0, 2, fparg0);
        break;
    case 0x97:
        F2_func_0065C9F0(0x14, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x20, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x2A, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x36, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x40, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x50, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x5C, (DrawObjFull *) arg0, 0, 2, fparg0);
        break;
    case 0x9C:
    case 0x9E:
        F2_func_0065C9F0(1, (DrawObjFull *) arg0, 2, 0, fparg0);
        F2_func_0065CA90(1, (DrawObjFull *) arg0, arg0->scale[1], fparg0);
        break;
    case 0x9D:
    case 0x9F:
        F2_func_0065C9F0(2, (DrawObjFull *) arg0, 3, 0, fparg0);
        break;
    case 0xC9:
        F2_func_0065C9F0(0x10, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x1A, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x24, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x2E, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x3C, (DrawObjFull *) arg0, 0, 2, fparg0);
        break;
    case 0x101:
        F2_func_0065C9F0(0xE, (DrawObjFull *) arg0, 2, 0, fparg0);
        break;
    case 0x102:
        F2_func_0065C9F0(0x32, (DrawObjFull *) arg0, 0xC, 0, fparg0);
        break;
    case 0x103:
        F2_func_0065C9F0(0x2C, (DrawObjFull *) arg0, 0xF, 0, fparg0);
        break;
    case 0x105:
        F2_func_0065C9F0(0x18, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x28, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x40, (DrawObjFull *) arg0, 3, 0, fparg0);
        F2_func_0065C9F0(0x44, (DrawObjFull *) arg0, 0xA, 0, fparg0);
        F2_func_0065C9F0(0x56, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x58, (DrawObjFull *) arg0, 0xA, 0, fparg0);
        F2_func_0065C9F0(0x66, (DrawObjFull *) arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x74, (DrawObjFull *) arg0, 0, 2, fparg0);
        break;
    case 0x106:
        F2_func_0065C9F0(0x18, (DrawObjFull *) arg0, 0xE, 0, fparg0);
        func_00579240(0x32, arg0, 0, 0x22, fparg0);
        break;
    case 0x109:
        F2_func_0065C9F0(4, (DrawObjFull *) arg0, 2, 0, fparg0);
        F2_func_0065CA90(4, (DrawObjFull *) arg0, arg0->scale[1], fparg0);
        break;
    case 0x136:
        F2_func_0065C9F0(4, (DrawObjFull *) arg0, 4, 0, fparg0);
        F2_func_0065C9F0(0x38, (DrawObjFull *) arg0, 8, 2, fparg0);
        break;
    case 0x137:
        F2_func_0065C9F0(0x1A, (DrawObjFull *) arg0, 2, 0, fparg0);
        break;
    case 0x13A:
        F2_func_0065C9F0(0xC, (DrawObjFull *) arg0, 8, 2, fparg0);
        F2_func_0065C9F0(0x18, (DrawObjFull *) arg0, 8, 2, fparg0);
        break;
    case 0x13B:
        F2_func_0065C9F0(0xA, (DrawObjFull *) arg0, 7, 0, fparg0);
        break;
    case 0x13C:
        F2_func_0065C9F0(0xA, (DrawObjFull *) arg0, 7, 0, fparg0);
        F2_func_0065C9F0(0x40, (DrawObjFull *) arg0, 4, 0, fparg0);
        F2_func_0065C9F0(0x4C, (DrawObjFull *) arg0, 4, 0, fparg0);
        F2_func_0065C9F0(0x62, (DrawObjFull *) arg0, 4, 0, fparg0);
        break;
    }
}


void F2_func_0065C450(DrawObjFull *arg0, f32 fparg0) {
    switch (arg0->unk1F2) {
    case 0x64:
        if ((arg0->unk4[1] == 2) && (func_001ADEF0(1) & 0xFFFF & 1)) {
            F2_func_0065C9F0(0x34, arg0, 8, 2, fparg0);
            F2_func_0065C9F0(0x5E, arg0, 8, 2, fparg0);
            F2_func_0065C9F0(0x76, arg0, 8, 2, fparg0);
        }
        break;
    case 0x65:
        if (arg0->unk4[1] == 2) {
            if (func_001ADEF0(1) & 0xFFFF & 1) {
                F2_func_0065C9F0(0x30, arg0, 8, 2, fparg0);
                F2_func_0065C9F0(0x54, arg0, 8, 2, fparg0);
                F2_func_0065C9F0(0x8C, arg0, 8, 2, fparg0);
            }
        }
        F2_func_0065C9F0(0x10, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x16, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x1E, arg0, 0, 2, fparg0);
        break;
    case 0xAF:
        F2_func_0065C9F0(0x44, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x5E, arg0, 0, 2, fparg0);
        break;
    case 0xB0:
        F2_func_0065C9F0(0x36, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x46, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x64, arg0, 0, 2, fparg0);
        break;
    case 0xB1:
        F2_func_0065C9F0(0x14, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x28, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x38, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x4A, arg0, 0, 2, fparg0);
        break;
    case 0x107:
        F2_func_0065C9F0(0x1C, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x26, arg0, 8, 2, fparg0);
        F2_func_0065C9F0(0x36, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x48, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x60, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x70, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x78, arg0, 0, 2, fparg0);
        break;
    case 0x108:
        F2_func_0065C9F0(0x2C, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x40, arg0, 0xA, 0, fparg0);
        F2_func_0065C9F0(0x42, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x4A, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x54, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x88, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0xA0, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0xA4, arg0, 0xA, 0, fparg0);
        F2_func_0065C9F0(0xB2, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0xD2, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0xEA, arg0, 0, 2, fparg0);
        break;
    case 0x147:
        F2_func_0065C9F0(2, arg0, 7, 0, fparg0);
        F2_func_0065C9F0(0x12, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x1E, arg0, 2, 0, fparg0);
        F2_func_0065C9F0(0x38, arg0, 0, 2, fparg0);
        F2_func_0065C9F0(0x50, arg0, 2, 0, fparg0);
        F2_func_0065C9F0(0x112, arg0, 4, 0, fparg0);
        F2_func_0065C9F0(0x12C, arg0, 4, 0, fparg0);
        F2_func_0065C9F0(0x148, arg0, 4, 0, fparg0);
        if (func_00543460(arg0, 0, 274.0f, fparg0) != 0) {
            func_0058EC30(4.0f, 0, 0, 6);
        }
        F2_func_0065C9F0(0x112, arg0, 7, 0, fparg0);
        F2_func_0065CA90(0x112, arg0, arg0->unkB4[1], fparg0);
        F2_func_0065CA90(0x12C, arg0, arg0->unkB4[1], fparg0);
        F2_func_0065CA90(0x148, arg0, arg0->unkB4[1], fparg0);
        break;
    }
}


void F2_func_0065C9F0(s32 arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0) {
    s32 var_s1;

    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        var_s1 = arg2 + (arg1->unk4[1] * 0x10);
        if (arg3 >= 2) {
            var_s1 += (s32)(func_001ADEF0(1) & 0xFFFF) % arg3;
        }
        func_001B79B0((Thing *) arg1, var_s1, 0);
    }
}


void F2_func_0065CA90(s32 arg0, DrawObjFull *arg1, f32 fparg0, f32 fparg1) {
    u8 frame[0x50];
    Vec3 v;


    if (func_00543460(arg1, 0, (f32)arg0, fparg1) != 0) {
        FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00720B50, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_00720B50, f32, 8);
        FIELD((frame + 0x30), u128, 0) = (u128)FIELD(F2_D_00720B60, u128, 0);
        v.z *= arg1->unkB4[2];
        func_00191590(&v.x, (D_00239D30 * (f32)(u16)arg1->unk92) / 65536.0f);
        F2_func_005B2850(0x92, (f32 *) arg1->unk50, &v.x, 0, (frame + 0x30), D_00239E2C * fparg0);
    }
}


s32 F2_func_006634C0(s32 arg0, s32 arg1) {
    NpcRecord *temp_s2;
    s32 temp_a0;
    s32 temp_s1;
    s32 var_s3;
    s32 var_s4;

    s32 var_v0;

    var_s4 = 0;
loop_15:
    temp_a0 = var_s4 & 0xFF;
    if ((var_s4 & 0xFF) < 0x40) {
        temp_s1 = temp_a0 * 0x78;
        temp_s2 = &D_003614F0[temp_a0];
        var_s3 = 1;
        if ((temp_s2->only != 0) && (((s8)(s64)temp_s2->only - 1) != (func_001ADEF0(2) & 0xFFFF & 3))) {
            var_s3 = 0;
        }
        var_v0 = var_s4 + 1;
        if (arg1 == temp_s2->unk2[1]) {
            if ((arg0 == temp_s2->model) && (var_s3 != 0)) {
                *(D_003614F7 + temp_s1) |= 1;
                FIELD((D_00361528 + temp_s1), s32, 0) = 0;
                FIELD((D_0036152C + temp_s1), s32, 0) = 0;
                FIELD((D_00361530 + temp_s1), s32, 0) = 0;
                FIELD((D_0036150E + temp_s1), s8, 0) = 0;
                FIELD((D_00361518 + temp_s1), s32, 0) = 0;
                if (FIELD((D_003614F4 + temp_s1), u16, 0) == 0x64) {
                    if ((D_00306590.unk1A != 1) && (FIELD((D_003614F6 + temp_s1), u8, 0) != 0)) {
                        func_0064F690(1, var_s4 & 0xFF);
                    }
                } else if (FIELD((D_003614F6 + temp_s1), u8, 0) != 0) {
                    func_0064F690(1, var_s4 & 0xFF);
                }
            } else {
                var_v0 = var_s4 + 1;
                var_s4 = var_v0 & 0xFF;
                goto loop_15;
            }
        } else {
            var_s4 = var_v0 & 0xFF;
            goto loop_15;
        }
    }
    return 0;
}


s32 F2_func_00663960(s32 arg0, s32 arg1) {
    NpcRecord *temp_a2_2;
    s32 temp_a2;
    s32 var_a4;

    s32 var_v0;

    var_a4 = 0;
loop_6:
    temp_a2 = var_a4 & 0xFF;
    if ((var_a4 & 0xFF) >= 0x40) {
        return 0;
    }
    temp_a2_2 = &D_003614F0[temp_a2];
    var_v0 = var_a4 + 1;
    if (arg0 == temp_a2_2->model) {
        if (arg1 == temp_a2_2->unk2[1]) {
            *(D_003614F7 + (temp_a2 * 0x78)) &= 0xFE;
            return 1;
        }
        var_v0 = var_a4 + 1;
        var_a4 = var_v0 & 0xFF;
        goto loop_6;
    }
    var_a4 = var_v0 & 0xFF;
    goto loop_6;
}


void F2_func_00666F60(s32 arg0, DrawObjFull *arg1, f32 fparg0) {
    if (((arg1->unkBBA == 0x1F) || (arg1->unkBBA == 0x20)) && (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0)) {
        func_005524F0((Thing *) arg1, (f32 *) arg1->unk50, (f32 *)(FIELD(arg1->model, s32, 0x874) + 0x30), &arg1->unk90, 9, 0);
    }
}


void F2_func_00668430(Thing *arg0) {
    u8 *var_v0;

    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkD1C[0xB] += 1;
        arg0->unkD1C[0xB] &= 7;
        arg0->unkC36 = 0x11;
    case 0:
        D_0023BF24 = func_00605D80(arg0);
        arg0->unk11C = D_0023BF24;
        func_00659BF0(arg0);
        arg0->act[2] = 1;
        if (arg0->unkB1F == 1) {
            var_v0 = &D_0023ACD8[arg0->unkD1C[0xB]];
        } else {
            var_v0 = &D_0023ACE0[arg0->unkD1C[0xB]];
        }
        func_00658760(arg0, (s32) *var_v0, 0, 0.0f, 0.0f);
        func_0055C4B0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            func_00658520(arg0);
        }
        break;
    }
}


void F2_func_00668F80(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x46;
    case 0:
        func_00659BF0(arg0);
        func_006352B0(D_0023BF24);
        arg0->act[2] = 1;
        arg0->unkC39 = 0;
        arg0->hp = -1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        D_0023BF30 = 0;
        while (D_0023BF30 < (s32)arg0->anims->per) {
            arg0->layers[D_0023BF30].unk10[0xB] = 0;
            D_0023BF30 += 1;
        }
        arg0->pushB.unk2[0xE] = arg0->unkB1F;
        if (arg0->unkB1F == 1) {
            func_00658760(arg0, 0x20, 0, 0.0f, 0.0f);
        } else {
            func_00658760(arg0, 0x21, 0, 0.0f, 0.0f);
        }
        func_0055C4B0(arg0);
        break;
    case 1:
        arg0->unk54A |= 5;
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void func_00648630(DrawObjFull *o) {
    u16 temp_a2;
    u32 temp_s0;

    u8 temp_s1;

    temp_a2 = (u16)o->unkCA8;
    temp_s1 = FIELD((D_006E5945 + (temp_a2 * 0x44)), u8, 0);
    temp_s0 = D_006E5940[temp_a2].flags;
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
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        if (temp_s0 & 2) {
            F2_func_005A7050(o, 1);
            return;
        }
        func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17C4 + ((temp_s1 & 0xFFFF) << 5))), s16, 0), 0.0f, 4.0f);
        break;
    case 2:
        if (temp_s0 & 2) {
            if ((F2_func_005A7530(o, o->unkBA8) & 0xFF) > 0) {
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
        } else if ((s8)func_0055C030((Thing *) o, o->unkBA8) > 0) {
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
        } else {
        }
        break;
    }
}


void func_006488C0(DrawObjFull *o) {
    u8 temp_s0;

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
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x80;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4490(o, (s32)FIELD(((o->unkBCD * 2) + (D_006F17B2 + ((temp_s0 & 0xFFFF) << 5))), s16, 0), 0.0f, 14.0f);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) o, o->unkBA8) > 0) {
            if (o->kind == D_0048BF60.unk1D) {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            } else {
                o->act[0] = 2;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
        if (!((s8)o->unk1E8[9] & 8)) {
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
        } else {
        }
        break;
    }
}


void func_006531C0(u8 *m) {
    DrawObjFull *var_a3;
    DrawObjFull *var_s2;
    NpcRecord *temp_a4;
    NpcRecord *var_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a5;
    u32 temp_v1;
    u8 *temp_s1;

    u8 temp_a1;

    var_a5 = 0;
    temp_s1 = m + 4;
    temp_a1 = FIELD(m, u8, 2);
    var_s0 = NULL;
    goto loop_5;
block_1:
    temp_a4 = &D_003614F0[var_a5];
    if (FIELD(m, u16, 4) != temp_a4->model) {
        goto block_4;
    }
    if (temp_a4->unk2[1] != 0) {
        goto block_4;
    }
    var_s0 = temp_a4;
    if (var_s0 == NULL) {
        return;
    }
    var_a3 = D_0023BE04;
    var_s2 = NULL;
    if (D_0048BF60.unk28 != 0) {
        goto block_15;
    }
    goto loop_14;
block_4:
    var_a5 += 1;
loop_5:
    if (var_a5 < 0x40) {
        goto block_1;
    }
    if (var_s0 == NULL) {
        return;
    }
    var_a3 = D_0023BE04;
    var_s2 = NULL;
    if (D_0048BF60.unk28 != 0) {
        goto block_15;
    }
    goto loop_14;
    if (var_a3->active == 0) {
        goto block_13;
    }
    if (var_a3->unkBB4 != FIELD(m, u16, 4)) {
        goto block_13;
    }
    if (var_a5 != var_a3->unkFB5[0]) {
        goto block_13;
    }
    var_s2 = var_a3;
    goto block_15;
block_13:
    var_a3 = var_a3->next;
loop_14:
    if (var_a3 != NULL) {
        if (var_a3->active == 0) {
            goto block_13;
        }
        if (var_a3->unkBB4 != FIELD(m, u16, 4)) {
            goto block_13;
        }
        if (var_a5 != var_a3->unkFB5[0]) {
            goto block_13;
        }
        var_s2 = var_a3;
        goto block_15;
    }
block_15:
    if (var_s0->unk30 == 4) {
        return;
    }
    if (var_s0->unk30 == 7) {
        return;
    }
    temp_v1 = FIELD(m, u8, 0) & 0xFF;
    if (temp_v1 >= 9) {
        return;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 5: goto swNone_5;
    case 2: goto swNone_2;
    case 8: goto swNone_8;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 7: goto swNone_7;
    case 6: goto swNone_6;
    }
swNone_0:;
    if (temp_a1 == D_0048BF60.unk1D) {
        return;
    }
    var_s0->unk30 = FIELD(temp_s1, s32, 4);
    var_s0->unk28 = FIELD(temp_s1, s32, 8);
    var_s0->hp = (s16)FIELD(temp_s1, u16, 0xC);
    var_s0->scenario = FIELD(temp_s1, u8, 2);
    var_s0->model = FIELD(m, u16, 4);
    var_s0->unk20 = FIELD(temp_s1, u8, 3);
    if (var_s2 == NULL) {
        return;
    }
    var_s2->visible = 1;
    if (var_s0->scenario == var_s2->unk1E2) {
        goto block_23;
    }
    var_s2->visible = 0;
block_23:
    var_s2->unk1E2 = (u16)var_s0->scenario;
    var_s2->unk544 = (s16)(u16)var_s0->hp;
    var_s2->unkB9B = FIELD(temp_s1, u8, 3);
    if ((s8)var_s2->unkFCD[2] != 5) {
        FIELD(var_s2, s32, 0x1168) = (s32)var_s0->unk28;
        var_s2->unkFCD[2] = (u8)var_s0->unk30;
        var_s2->unkFCD[3] = 0;
        var_s2->unkFCD[4] = 0;
        var_s2->unkFCD[5] = 0;
        var_s2->unkFCD[6] = 0;
        var_s0->state = 0;
        return;
    }
    if (var_s0->unk30 == 5) {
        FIELD(var_s2, s32, 0x1168) = (s32)var_s0->unk28;
        var_s2->unkFCD[2] = (u8)var_s0->unk30;
        var_s2->unkFCD[3] = 0;
        var_s2->unkFCD[4] = 0;
        var_s2->unkFCD[5] = 0;
        var_s2->unkFCD[6] = 0;
        var_s0->state = 0;
        return;
    }
    var_s2->unkBA0 &= ~0x4000;
    FIELD(var_s2, s32, 0x1168) = (s32)var_s0->unk28;
    var_s2->unkFCD[2] = (u8)var_s0->unk30;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s0->state = 0;
    return;
swNone_1:;
swNone_5:;
    if (temp_a1 == D_0048BF60.unk1D) {
        return;
    }
    var_s0->unk30 = FIELD(temp_s1, s32, 4);
    var_s0->pos[0] = FIELD(temp_s1, f32, 8);
    var_s0->pos[1] = FIELD(temp_s1, f32, 0xC);
    var_s0->pos[2] = FIELD(temp_s1, f32, 0x10);
    var_s0->heading = FIELD(temp_s1, u16, 0x18);
    var_s0->model = FIELD(m, u16, 4);
    var_s0->unk24 = (s8)FIELD(temp_s1, u8, 2);
    var_s0->unk25[0] = (u8)(s8)FIELD(temp_s1, u8, 3);
    var_s0->unk28 = FIELD(temp_s1, s32, 0x14);
    if (var_s2 == NULL) {
        var_s0->state = 0;
        return;
    }
    var_s2->visible = 1;
    if (var_s0->scenario == var_s2->unk1E2) {
        if (var_s2->unkBA0 & 0x08000000) {
            goto block_36;
        }
        if (temp_v1 != 5) {
            goto block_34;
        }
        var_s2->unk38[0] = var_s0->pos[0];
        var_s2->unk38[1] = var_s0->pos[1];
        var_s2->unk38[2] = var_s0->pos[2];
        goto block_35;
    }
    var_s2->visible = 0;
    var_s2->unk38[0] = var_s0->pos[0];
    var_s2->unk38[1] = var_s0->pos[1];
    var_s2->unk38[2] = var_s0->pos[2];
    goto block_35;
    if (var_s2->unkBA0 & 0x08000000) {
        goto block_36;
    }
    if (temp_v1 != 5) {
        goto block_34;
    }
    var_s2->unk38[0] = var_s0->pos[0];
    var_s2->unk38[1] = var_s0->pos[1];
    var_s2->unk38[2] = var_s0->pos[2];
    goto block_35;
block_34:
    func_0058DBD0((Npc *) var_s2, (Vec3 *) var_s0->pos, 0xF);
    var_s2->unkD8C = (s16)var_s0->heading;
block_35:
    var_s2->unk92 = (s16)var_s0->heading;
block_36:
    if ((s8)var_s2->unkFCD[2] != 5) {
        FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
        FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
        temp_a0 = var_s0->unk28;
        if (FIELD(var_s2, s32, 0x1168) == temp_a0) {
            var_s0->state = 0;
            return;
        }
        FIELD(var_s2, s32, 0x1168) = temp_a0;
        var_s2->unkFCD[2] = (u8)var_s0->unk30;
        var_s2->unkFCD[3] = 0;
        var_s2->unkFCD[4] = 0;
        var_s2->unkFCD[5] = 0;
        var_s2->unkFCD[6] = 0;
        var_s0->state = 0;
        return;
    }
    if (var_s0->unk30 == 5) {
        FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
        FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
        temp_a0 = var_s0->unk28;
        if (FIELD(var_s2, s32, 0x1168) == temp_a0) {
            var_s0->state = 0;
            return;
        }
        FIELD(var_s2, s32, 0x1168) = temp_a0;
        var_s2->unkFCD[2] = (u8)var_s0->unk30;
        var_s2->unkFCD[3] = 0;
        var_s2->unkFCD[4] = 0;
        var_s2->unkFCD[5] = 0;
        var_s2->unkFCD[6] = 0;
        var_s0->state = 0;
        return;
    }
    var_s2->unkBA0 &= ~0x4000;
    FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
    FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
    temp_a0 = var_s0->unk28;
    if (FIELD(var_s2, s32, 0x1168) == temp_a0) {
        var_s0->state = 0;
        return;
    }
    FIELD(var_s2, s32, 0x1168) = temp_a0;
    var_s2->unkFCD[2] = (u8)var_s0->unk30;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s0->state = 0;
    return;
swNone_2:;
swNone_8:;
    var_s0->pos[0] = FIELD(temp_s1, f32, 8);
    var_s0->pos[1] = FIELD(temp_s1, f32, 0xC);
    var_s0->pos[2] = FIELD(temp_s1, f32, 0x10);
    var_s0->model = FIELD(m, u16, 4);
    var_s0->scenario = FIELD(temp_s1, u8, 2);
    var_s0->unk21 = FIELD(temp_s1, u8, 3);
    var_s0->state = 2;
    if (var_s2 == NULL) {
        return;
    }
    var_s2->unkFCD[2] = 5;
    FIELD(var_s2, u8, 0x1170) = (u8)var_s0->unk21;
    var_s2->unk1E2 = (u16)var_s0->scenario;
    var_s2->visible = 0;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s2->way = 0x10;
    var_s2->unkBA0 &= 0xF7FFFFFF;
    return;
swNone_3:;
    if (temp_a1 == D_0048BF60.unk1D) {
        return;
    }
    var_s0->unk30 = FIELD(temp_s1, s32, 4);
    var_s0->unk24 = (s8)FIELD(temp_s1, u8, 2);
    var_s0->unk25[0] = (u8)(s8)FIELD(temp_s1, u8, 3);
    var_s0->model = FIELD(m, u16, 4);
    if (var_s2 == NULL) {
        return;
    }
    if (var_s0->scenario == var_s2->unk1E2) {
        goto block_48;
    }
    var_s2->visible = 0;
    goto block_49;
block_48:
    var_s2->visible = 1;
block_49:
    if ((s8)var_s2->unkFCD[2] != 5) {
        var_s2->unk1E2 = (u16)var_s0->scenario;
        FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
        FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
        return;
    }
    if (var_s0->unk30 == 5) {
        var_s2->unk1E2 = (u16)var_s0->scenario;
        FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
        FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
        return;
    }
    var_s2->unkBA0 &= ~0x4000;
    var_s2->unkFCD[2] = (u8)var_s0->unk30;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s2->unk1E2 = (u16)var_s0->scenario;
    FIELD(var_s2, s8, 0x103E) = (s8)var_s0->unk24;
    FIELD(var_s2, s8, 0x103D) = (s8)var_s0->unk25[0];
    return;
swNone_4:;
    var_s0->unk30 = FIELD(temp_s1, s32, 4);
    var_s0->pos[0] = FIELD(temp_s1, f32, 8);
    var_s0->pos[1] = FIELD(temp_s1, f32, 0xC);
    var_s0->pos[2] = FIELD(temp_s1, f32, 0x10);
    var_s0->model = FIELD(m, u16, 4);
    var_s0->scenario = FIELD(temp_s1, u8, 2);
    var_s0->state = 1;
    if (var_s2 == NULL) {
        return;
    }
    var_s2->unkFCD[2] = 5;
    var_s2->unk1E2 = (u16)var_s0->scenario;
    var_s2->visible = 0;
    FIELD(var_s2, s32, 0x1168) = (s32)var_s0->unk28;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s2->way = 0x10;
    return;
swNone_7:;
    if (temp_a1 == D_0048BF60.unk1D) {
        return;
    }
    var_s0->pos[0] = FIELD(temp_s1, f32, 4);
    var_s0->pos[1] = FIELD(temp_s1, f32, 8);
    var_s0->pos[2] = FIELD(temp_s1, f32, 0xC);
    var_s0->model = FIELD(m, u16, 4);
    if (var_s2 == NULL) {
        var_s0->state = 0;
        return;
    }
    func_0058DBD0((Npc *) var_s2, (Vec3 *) var_s0->pos, 0xF);
    var_s0->state = 0;
    return;
swNone_6:;
    if (temp_a1 == D_0048BF60.unk1D) {
        return;
    }
    var_s0->unk30 = FIELD(temp_s1, s32, 4);
    var_s0->pos[0] = FIELD(temp_s1, f32, 8);
    var_s0->pos[1] = FIELD(temp_s1, f32, 0xC);
    var_s0->pos[2] = FIELD(temp_s1, f32, 0x10);
    var_s0->unk28 = (s32)FIELD(temp_s1, s32, 0x18);
    var_s0->heading = (u16)FIELD(temp_s1, s16, 0x14);
    var_s0->hp = (s16)FIELD(temp_s1, u16, 0x16);
    var_s0->scenario = FIELD(temp_s1, u8, 2);
    var_s0->model = FIELD(m, u16, 4);
    var_s0->unk20 = FIELD(temp_s1, u8, 3);
    if (var_s2 == NULL) {
        return;
    }
    var_s2->visible = 1;
    if (var_s0->scenario == var_s2->unk1E2) {
        goto block_63;
    }
    var_s2->visible = 0;
    var_s2->unk38[0] = var_s0->pos[0];
    var_s2->unk38[1] = var_s0->pos[1];
    var_s2->unk38[2] = var_s0->pos[2];
    goto block_65;
block_63:
    if (var_s2->unkBA0 & 0x08000000) {
        goto block_66;
    }
    func_0058DBD0((Npc *) var_s2, (Vec3 *) var_s0->pos, 0xF);
    var_s2->unkD8C = (s16)var_s0->heading;
block_65:
    var_s2->unk92 = (s16)var_s0->heading;
block_66:
    var_s2->unk1E2 = (u16)var_s0->scenario;
    var_s2->unk544 = (s16)(u16)var_s0->hp;
    var_s2->unkB9B = FIELD(temp_s1, u8, 3);
    FIELD(var_s2, s8, 0x1154) = (s8)FIELD(temp_s1, s32, 0x1C);
    if ((s8)var_s2->unkFCD[2] != 5) {
        goto block_69;
    }
    if (var_s0->unk30 == 5) {
        goto block_69;
    }
    var_s2->unkBA0 &= ~0x4000;
block_69:
    temp_a0_2 = var_s0->unk28;
    if (FIELD(var_s2, s32, 0x1168) == temp_a0_2) {
        var_s0->state = 0;
        var_s2->unkFCD[5] = 1;
        return;
    }
    FIELD(var_s2, s32, 0x1168) = temp_a0_2;
    var_s2->unkFCD[2] = (u8)var_s0->unk30;
    var_s2->unkFCD[3] = 0;
    var_s2->unkFCD[4] = 0;
    var_s2->unkFCD[5] = 0;
    var_s2->unkFCD[6] = 0;
    var_s0->state = 0;
    var_s2->unkFCD[5] = 1;
    return;
}


void func_006530F0(void *t, u8 a, u8 b) {
    u8 frame[0x50];
    NpcRecord *temp_a3;

    s32 var_a0;

    FIELD(frame, s8, 0x23) = 0;
    FIELD(frame, s8, 0x22) = 0;
    FIELD(frame, s8, 0x20) = 8;
    FIELD(frame, s8, 0x21) = 0x1C;
    FIELD(frame, f32, 0x2C) = FIELD(t, f32, 8);
    FIELD(frame, f32, 0x30) = FIELD(t, f32, 0xC);
    FIELD(frame, f32, 0x34) = FIELD(t, f32, 0x10);
    FIELD(frame, u16, 0x24) = FIELD(t, u16, 4);
    FIELD(t, u8, 0x21) = b;
    FIELD(frame, u8, 0x27) = b;
    FIELD(t, u8, 1) = a;
    FIELD(frame, u8, 0x26) = a;
    func_001AF000(9, (frame + 0x20), 0, 4);
    var_a0 = 0;
loop_5:
    if (var_a0 >= 0x40) {
        return;
    }
    temp_a3 = &D_003614F0[var_a0];
    if ((FIELD(t, u16, 4) == temp_a3->model) && (FIELD(t, u8, 3) == temp_a3->unk2[1])) {
        func_005F4B30((u8)var_a0);
        return;
    }
    var_a0 += 1;
    goto loop_5;
}


void func_00651040(void) {
    Npc *temp_a2;
    s32 var_a3;

    u8 var_a4;

    memset(D_003E8230, 0, 0xAF00);
    D_0023BE00 = NULL;
    D_0023BDFC = 0xA;
    var_a4 = 0;
    D_0023BE04 = NULL;
    var_a3 = 0 & 0xFF;
    do {
        temp_a2 = (Npc *)((u8 *)D_003E8230 + (var_a3 * 0x1180));
        D_00386BA0[var_a3] = temp_a2;
        temp_a2->kind = var_a4;
        var_a4 = (var_a4 + 1) & 0xFF;
        var_a3 = var_a4 & 0xFF;
    } while ((s32)var_a4 < 0xA);
    memset(D_0023BDF8, 0, 4);
}


Npc *func_00651810(u16 model) {
    Npc *temp_v0;
    f32 *temp_a1;
    f32 temp_f0;
    s32 var_a1;
    u8 *var_v0;
    u8 *var_v0_2;
    u8 *temp_s0;

    u8 *temp_v1;

    temp_v0 = func_006510E0(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_s0 = D_006E2490 + ((model & 0xFFFF) * 0x14);
    temp_v0->active = 1;
    temp_v0->unkB98 = (FIELD(temp_s0, u8, 2) != 0) ? 5 : 3;
    temp_v0->unkBB4 = model;
    temp_v0->unk4[0] = (FIELD(temp_s0, u8, 2) != 0) ? 5 : 3;
    temp_v0->type = 1;
    temp_v0->update = func_006399A0;
    temp_v0->draw = (void (*)(Npc *)) D_00341EB0;
    temp_v0->model = (ObjModel *)(D_003F3090 + (temp_v0->kind * 0x1468));
    temp_v0->unk54D = 0;
    temp_v0->held = 0xFF;
    func_005BB7C0(temp_v0->kind, (u8)FIELD(temp_v0, s8, 0xBC8), temp_v0->unk54D, temp_v0->held);
    temp_v0->unkB99 = (s8)FIELD(temp_s0, u8, 2);
    temp_v0->unk544 = (s16)FIELD(temp_s0, u16, 6);
    temp_v0->unk546 = temp_v0->unk544;
    func_0062E0F0((DrawObjFull *) temp_v0);
    temp_v0->unkB9C = temp_v0->unkB9B;
    temp_v0->unkAA8 = FIELD(temp_s0, f32, 0xC);
    temp_v0->unkBC4 = 1.0f;
    temp_v0->unkBC0 = 1.0f;
    temp_v0->unk199 = func_006BC9D0((DrawObjFull *) temp_v0);
    temp_v0->unk38[2] = 0.0f;
    temp_v0->unk38[1] = 0.0f;
    temp_v0->unk38[0] = 0.0f;
    temp_v0->unk94 = 0;
    temp_v0->unk92 = 0;
    temp_v0->unk90 = 0;
    temp_f0 = FIELD(temp_s0, f32, 8);
    temp_v0->unkB4[2] = temp_f0;
    temp_v0->unkB4[1] = temp_f0;
    temp_v0->unkB4[0] = temp_f0;
    temp_v0->unkD8[2] = 0.0f;
    temp_v0->unkD8[1] = 0.0f;
    temp_v0->unkD8[0] = 0.0f;
    temp_v0->unkE4[2] = 0.0f;
    temp_v0->unkE4[1] = 0.0f;
    temp_v0->unkE4[0] = 0.0f;
    temp_v0->unkF0 = 1.0f;
    temp_v0->unk1A8 = (s32) *D_006E7C30;
    temp_a1 = **D_006E7C50;
    temp_v0->unk1AC[0] = FIELD(temp_a1, f32, 0);
    temp_v0->unk1AC[1] = FIELD(temp_a1, f32, 4);
    temp_v0->unk1B4[0] = FIELD(temp_a1, f32, 8);
    temp_v0->unk1B4[1] = FIELD(temp_a1, f32, 0xC);
    temp_v0->unk1BC[0] = temp_v0->unk1AC[0];
    temp_v0->unk1BC[1] = temp_v0->unk1AC[1];
    temp_v0->unk1C4[0] = temp_v0->unk1B4[0];
    temp_v0->unk1C4[1] = temp_v0->unk1B4[1];
    temp_v0->unkCB8 = (s32) **D_006E7C50;
    temp_v0->unkAB0 = D_0023AE88;
    temp_v0->unk1D8 = D_006E2480[FIELD(temp_s0, u8, 4)];
    temp_v0->unk1DC = temp_v0->unkAEC;
    temp_v0->unkBA4 |= 2;
    temp_v0->motions[0] = D_004BBA40;
    if ((u8)temp_v0->unkB99 != 0) {
        var_v0 = D_004B7BA0;
    } else {
        var_v0 = D_004B9AF0;
    }
    temp_v0->motions[1] = var_v0;
    temp_v0->motions[2] = &D_004948D0;
    temp_v0->motions2[0] = &D_004948D0;
    if ((u8)temp_v0->unkB99 != 0) {
        var_v0_2 = D_004B7BA0;
    } else {
        var_v0_2 = D_004B9AF0;
    }
    temp_v0->motions2[1] = var_v0_2;
    var_a1 = 0;
    temp_v0->motions2[2] = temp_v0->motions2[1];
    temp_v0->unk524 = 5;
    while ((var_a1 & 0xFF) < (s32)FIELD(temp_v0->model, u16, 0x812)) {
        temp_v1 = (u8 *)temp_v0 + (var_a1 & 0xFF);
        var_a1 = (var_a1 + 1) & 0xFF;
        FIELD(temp_v1, s8, 0xF4) = 1;
    }
    if (temp_v0->unk54D != 1) {
        temp_v0->unkF4[1] = 0;
    }
    temp_v0->unk1E2 = D_00306590.unk1C;
    temp_v0->unkFD8_[1] = 0;
    temp_v0->unk550[1] = 0xB;
    temp_v0->unk552 = 0x15;
    temp_v0->unkBB0 = 0.0f;
    temp_v0->unkBAC = 0;
    temp_v0->unkBB6 = 0;
    temp_v0->unkBB8 = 0;
    temp_v0->unkCE8 = -1;
    return temp_v0;
}


Npc *func_00651B20(u16 model, u8 high) {
    Npc *temp_v0;
    f32 *temp_a1;
    f32 temp_f0;
    s32 var_a1;
    u8 *var_v0_2;
    u8 var_v0;
    u8 *temp_s0;

    u8 *temp_v1;

    temp_v0 = func_006510E0(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_s0 = D_006E2490 + ((model & 0xFFFF) * 0x14);
    temp_v0->active = 1;
    temp_v0->unkB98 = (FIELD(temp_s0, u8, 2) != 0) ? 5 : 3;
    temp_v0->unkBB4 = model;
    temp_v0->unk4[0] = (FIELD(temp_s0, u8, 2) != 0) ? 5 : 3;
    temp_v0->type = 1;
    temp_v0->update = func_00638790;
    temp_v0->draw = (void (*)(Npc *)) D_00341EB0;
    temp_v0->model = (ObjModel *)(D_003F3090 + (temp_v0->kind * 0x1468));
    temp_v0->unk54D = high;
    if ((high & 0xFF) == 1) {
        var_v0 = func_00651E70() & 0xFF;
    } else {
        var_v0 = 0xFF;
    }
    temp_v0->held = var_v0;
    func_005BB7C0(temp_v0->kind, (u8)FIELD(temp_v0, s8, 0xBC8), temp_v0->unk54D, temp_v0->held);
    var_a1 = 0;
    temp_v0->unkB99 = (s8)FIELD(temp_s0, u8, 2);
    temp_v0->unk544 = (s16)FIELD(temp_s0, u16, 6);
    temp_v0->unk546 = temp_v0->unk544;
    temp_v0->unkAA8 = FIELD(temp_s0, f32, 0xC);
    while ((var_a1 & 0xFF) < (s32)FIELD(temp_v0->model, u16, 0x812)) {
        temp_v1 = (u8 *)temp_v0 + (var_a1 & 0xFF);
        var_a1 = (var_a1 + 1) & 0xFF;
        FIELD(temp_v1, s8, 0xF4) = 1;
    }
    if (temp_v0->unk54D != 1) {
        temp_v0->unkF4[1] = 0;
    }
    temp_v0->unk38[2] = 0.0f;
    temp_v0->unk38[1] = 0.0f;
    temp_v0->unk38[0] = 0.0f;
    temp_v0->unk94 = 0;
    temp_v0->unk92 = 0;
    temp_v0->unk90 = 0;
    temp_f0 = FIELD(temp_s0, f32, 8);
    temp_v0->unkB4[2] = temp_f0;
    temp_v0->unkB4[1] = temp_f0;
    temp_v0->unkB4[0] = temp_f0;
    temp_v0->unkD8[2] = 0.0f;
    temp_v0->unkD8[1] = 0.0f;
    temp_v0->unkD8[0] = 0.0f;
    temp_v0->unkE4[2] = 0.0f;
    temp_v0->unkE4[1] = 0.0f;
    temp_v0->unkE4[0] = 0.0f;
    temp_v0->unkF0 = 1.0f;
    temp_v0->unk1A8 = (s32) *D_006E7C30;
    temp_a1 = **D_006E7C50;
    temp_v0->unk1AC[0] = FIELD(temp_a1, f32, 0);
    temp_v0->unk1AC[1] = FIELD(temp_a1, f32, 4);
    temp_v0->unk1B4[0] = FIELD(temp_a1, f32, 8);
    temp_v0->unk1B4[1] = FIELD(temp_a1, f32, 0xC);
    temp_v0->unk1BC[0] = temp_v0->unk1AC[0];
    temp_v0->unk1BC[1] = temp_v0->unk1AC[1];
    temp_v0->unk1C4[0] = temp_v0->unk1B4[0];
    temp_v0->unk1C4[1] = temp_v0->unk1B4[1];
    temp_v0->unkCB8 = (s32) **D_006E7C50;
    temp_v0->unkAB0 = D_0023AE88;
    temp_v0->unk1D8 = D_006E2480[FIELD(temp_s0, u8, 4)];
    temp_v0->unk1DC = temp_v0->unkAEC;
    temp_v0->unkBA4 |= 2;
    temp_v0->motions[0] = D_0048D990;
    if ((u8)temp_v0->unkB99 != 0) {
        var_v0_2 = D_004B7BA0;
    } else {
        var_v0_2 = D_004B9AF0;
    }
    temp_v0->motions[1] = var_v0_2;
    temp_v0->unk524 = 1;
    temp_v0->motions[2] = (u8 *)D_004A8180 + (temp_v0->unk4[0] * 0x1F48);
    temp_v0->unk1E2 = D_00306590.unk1C;
    temp_v0->unkFD8_[1] = 1;
    return temp_v0;
}


s32 func_00651EF0(void) {
    Npc *temp_s3;
    NpcRecord *var_s2;
    s32 var_s0;
    s32 var_s1;
    s8 var_v0_2;

    void (*var_v0)(Npc *);

    var_s2 = D_003614F0;
    var_s1 = 0;
    var_s0 = 0;
    do {
        if ((var_s2->active != 0) && (var_s2->flags & 1) && (func_00652AC0(var_s1, (s32)D_00306590.unk1C) >= 0)) {
            temp_s3 = func_00651810(var_s2->model);
            if (var_s2->model == 0x64) {
                if ((D_00306590.unk1A != 1) && (var_s2->mark != 0)) {
                    func_0064F690(1, (s16)var_s1);
                }
            } else if (var_s2->mark != 0) {
                func_0064F690(1, (s16)var_s1);
            }
            temp_s3->slot = (u8)var_s1;
            temp_s3->unk38[0] = var_s2->pos[0];
            temp_s3->unk38[1] = var_s2->pos[1];
            temp_s3->unk38[2] = var_s2->pos[2];
            temp_s3->unk92 = (s16)var_s2->heading;
            temp_s3->unk544 = (s16)(u16)var_s2->hp;
            temp_s3->unk31[2] = (u8)var_s2->variant;
            func_0062E0F0((DrawObjFull *) temp_s3);
            temp_s3->unkB9C = temp_s3->unkB9B;
            temp_s3->unkFB7 = 0x10;
            func_0018D630((s8 *) temp_s3->unkC84, (s8 *) var_s2->unk4C, 4);
            func_00635390((DrawObjFull *) temp_s3, var_s2->item);
            temp_s3->unk1156[8] = 0;
            if (var_s2->flags2 & 0x10) {
                var_s2->flags |= 0x10;
            }
            if (var_s2->flags & 8) {
                temp_s3->unkBA0 |= 0x4000;
            }
            if (var_s2->unk30 < 0) {
                temp_s3->unkFCF = 0;
            } else {
                temp_s3->unkFCF = (s8)var_s2->unk30;
            }
            temp_s3->unk1150 = var_s2->unk28;
            temp_s3->unk1E2 = (u16)var_s2->scenario;
            temp_s3->unk102C = 0;
            temp_s3->unkFD8_[0] = 0xFF;
            temp_s3->unk1040[0] = var_s2->unk38[0];
            temp_s3->unk1040[1] = var_s2->unk38[1];
            temp_s3->unk1040[2] = var_s2->unk38[2];
            temp_s3->unk1134[0] = var_s2->unk48[0];
            temp_s3->unk1134[1] = var_s2->unk48[1];
            temp_s3->unk1134[2] = var_s2->unk48[2];
            temp_s3->unk1134[3] = var_s2->unk48[3];
            temp_s3->unk1020 = (u8)var_s2->unk24;
            temp_s3->unk1156[2] = var_s2->unk21;
            if (temp_s3->unk1E2 == D_00306590.unk1C) {
                temp_s3->visible = 1;
            } else {
                temp_s3->visible = 0;
            }
            temp_s3->update = NULL;
            switch (temp_s3->unkBB4) {
            default:
                temp_s3->update = NULL;
                break;
            case 0x11:
                if (var_s2->unk2[1] == 1) {
                    var_v0 = func_00692080;
block_63:
                    temp_s3->update = var_v0;
                }
                break;
            case 0x2F:
                var_v0 = func_00689E50;
                goto block_63;
            case 0x37:
                if ((var_s2->unk2[1] == 0) || (var_s2->unk2[1] == 4)) {
                    var_v0 = (void (*)(Npc *)) F2_func_006F80B0;
                    goto block_63;
                }
                break;
            case 0x12:
            case 0x66:
                if (var_s2->unk2[1] == 0) {
                    var_v0 = func_0068B630;
                    goto block_63;
                }
                break;
            case 0x6A:
                var_v0 = func_0068B630;
                goto block_63;
            case 0x67:
                var_v0 = func_006A4700;
                goto block_63;
            case 0x79:
            case 0x7C:
            case 0x84:
                var_v0 = func_00692D80;
                goto block_63;
            case 0x81:
                var_v0 = (void (*)(Npc *)) F2_func_00713AC0;
                goto block_63;
            case 0xCC:
                var_v0 = func_0068FB70;
                goto block_63;
            case 0xCD:
                if (var_s2->unk2[1] == 1) {
                    var_v0 = func_00690670;
                    goto block_63;
                }
                break;
            case 0x49:
                temp_s3->unk4[1] = 0;
                var_v0 = func_006BA8D0;
                goto block_63;
            case 0x50:
                var_v0 = func_006BA8D0;
                temp_s3->unk4[1] = 3;
                goto block_63;
            case 0x51:
                var_v0 = func_006BA8D0;
                temp_s3->unk4[1] = 2;
                goto block_63;
            case 0x53:
                var_v0 = func_006BA8D0;
                temp_s3->unk4[1] = 3;
                goto block_63;
            case 0x56:
                var_v0 = func_006BA8D0;
                temp_s3->unk4[1] = 2;
                goto block_63;
            case 0x64:
            case 0x65:
                var_v0 = func_006BA8D0;
                temp_s3->unk4[1] = 1;
                goto block_63;
            }
            temp_s3->unkFD0[0] = 0;
            temp_s3->unkFD0[1] = 0;
            temp_s3->unkFD0[2] = 0;
            temp_s3->unkFD0[3] = 0;
            if (temp_s3->unk544 > 0) {
                if (var_s2->state == 2) {
                    var_v0_2 = 5;
                    temp_s3->unk1156[2] = var_s2->unk21;
                    temp_s3->visible = 0;
                    goto block_71;
                }
                if (var_s2->state == 1) {
                    temp_s3->visible = 0;
                    temp_s3->unkFD0[0] = 0xA;
                }
            } else {
                var_v0_2 = 2;
                if (var_s2->flags2 & 0x20) {
                    var_v0_2 = 4;
                    var_s2->unk30 = 4;
                }
block_71:
                temp_s3->unkFCF = var_v0_2;
            }
            temp_s3->unkFB8[0] = 0;
            temp_s3->unkFB8[1] = 0;
            temp_s3->unkFB8[2] = 0;
            temp_s3->unkFB8[3] = 0;
            func_005E91A0(temp_s3);
            func_005F4B30(temp_s3->slot);
            func_00347340((DrawObjFull *) temp_s3, 0, var_s0);
            var_s0 += 1;
        }
        var_s1 += 1;
        var_s2 = (NpcRecord *)((u8 *)var_s2 + 0x78);
    } while (var_s1 < 0x40);
    F2_func_001DADF0();
    return 0;
}


void func_00653870(Thing *t, f32 speed) {
    s32 temp_a3;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v1;

    u8 temp_a0_2;

    if (t->unkD7D != 0) {
        var_s2 = 0x10;
        var_s3 = 0xF;
        var_s1 = 0x10;
        var_s0 = 0;
    } else {
        var_s3 = 0;
        var_s2 = 4;
        var_s1 = 9;
        var_s0 = 2;
    }
    switch (((u16)t->layers[0].frame)) {
    case 0x64:
    case 0x65:
    case 0x66:
        if ((func_00604000(t, 0xFA0) != 0) && !(func_001ADEF0(1) & 0xFFFF & 3)) {
            func_00578DB0(0, t, 0x48, 0x10, speed);
        }
        break;
    case 0x6E:
        func_00578DB0(0x12, t, var_s3, var_s0, speed);
        func_00578DB0(0x48, t, var_s3, var_s0, speed);
        func_00578DB0(0x82, t, var_s3, var_s0, speed);
        func_00578DB0(0xB0, t, var_s3, var_s0, speed);
        break;
    case 0x6F:
        func_00578DB0(0x62, t, var_s3, var_s0, speed);
        func_00578DB0(0xA4, t, var_s3, var_s0, speed);
        break;
    case 0x70:
        func_00578DB0(0xC, t, var_s3, var_s0, speed);
        func_00578DB0(0x50, t, var_s3, var_s0, speed);
        func_00578DB0(0x6E, t, var_s3, var_s0, speed);
        break;
    case 0x71:
        if (t->act[0] == 5) {
            if (t->act[1] != 0x17) {
                func_00578DB0(0x24, t, var_s3, var_s0, speed);
                func_00578DB0(0x52, t, var_s3, var_s0, speed);
                func_00578DB0(0x7C, t, var_s3, var_s0, speed);
                func_00578DB0(0xAC, t, var_s3, var_s0, speed);
                return;
            }
        } else {
            func_00578DB0(0x24, t, var_s3, var_s0, speed);
            func_00578DB0(0x52, t, var_s3, var_s0, speed);
            func_00578DB0(0x7C, t, var_s3, var_s0, speed);
            func_00578DB0(0xAC, t, var_s3, var_s0, speed);
        }
        break;
    case 0x72:
        func_00578DB0(0x14, t, var_s3, var_s0, speed);
        func_00578DB0(0x38, t, var_s3, var_s0, speed);
        break;
    case 0x73:
        func_00578DB0(0x1C, t, var_s3, var_s0, speed);
        func_00578DB0(0x32, t, var_s3, var_s0, speed);
        break;
    case 0x74:
        func_00578DB0(0x52, t, 3, 0, speed);
        func_00578DB0(0xA6, t, 3, 0, speed);
        break;
    case 0x75:
        func_00578DB0(0x22, t, var_s3, var_s0, speed);
        func_00578DB0(0x58, t, var_s3, var_s0, speed);
        func_00578DB0(0xB8, t, var_s3, var_s0, speed);
        func_00578DB0(0xEE, t, var_s3, var_s0, speed);
        break;
    case 0x76:
        func_00578DB0(0x18, t, var_s3, var_s0, speed);
        func_00578DB0(0x3E, t, var_s3, var_s0, speed);
        func_00578DB0(0x62, t, var_s3, var_s0, speed);
        func_00578DB0(0x84, t, var_s3, var_s0, speed);
        break;
    case 0x77:
        func_00578DB0(0x16, t, var_s3, var_s0, speed);
        func_00578DB0(0x4C, t, var_s3, var_s0, speed);
        func_00578DB0(0x9C, t, var_s3, var_s0, speed);
        break;
    case 0x78:
        func_00578DB0(0x1C, t, var_s3, var_s0, speed);
        func_00578DB0(0x38, t, var_s3, var_s0, speed);
        func_00578DB0(0x5E, t, var_s3, var_s0, speed);
        break;
    case 0x79:
        func_00578DB0(0x7A, t, 3, 0, speed);
        func_00578DB0(0x90, t, 3, 0, speed);
        func_00578DB0(0xB6, t, 3, 0, speed);
        func_00578DB0(0xD4, t, 3, 0, speed);
        break;
    case 0x7A:
        func_00578DB0(0x22, t, var_s3, var_s0, speed);
        func_00578DB0(0x3A, t, var_s3, var_s0, speed);
        break;
    case 0x7B:
        func_00578DB0(0x22, t, var_s3, var_s0, speed);
        func_00578DB0(0x4E, t, var_s3, var_s0, speed);
        break;
    case 0x7C:
        func_00578DB0(0x36, t, var_s1, 0, speed);
        func_00578DB0(0x68, t, var_s2, 0, speed);
        func_00578DB0(0x74, t, var_s2, 0, speed);
        func_00578DB0(0xA0, t, var_s2, 0, speed);
        break;
    case 0x82:
        temp_a3 = !(t->unkB9B & 1) ? 0x13 : 0xD;
        if (t->act[0] == 1) {
            if ((t->act[1] == 0x12) || (t->act[1] == 0x1D)) {
                func_00578DB0(0x12, t, 8, 0, speed);
                return;
            }
            goto block_131;
        }
block_131:
        if (t->act[0] == 5) {
            if (t->act[1] == 0x18) {
                func_005793B0(0x12, t, (f32 *)(FIELD(((temp_a3 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                return;
            }
            goto block_135;
        }
block_135:
        if ((t->act[0] == 5) && ((temp_a0_2 = t->act[1], (temp_a0_2 == 0x24)) || (temp_a0_2 == 0xB) || (temp_a0_2 == 0x1C))) {
            switch (t->unkBAC[6]) {
            case 1:
                func_005793B0(0x12, t, (f32 *)(FIELD(((temp_a3 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                return;
            case 2:
                func_005793B0(0x12, t, (f32 *)(FIELD(((temp_a3 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x15C, 2, speed);
            }
        }
        break;
    case 0x83:
        var_a1 = 0x13;
        if (t->unkB9B & 1) {
            var_a1 = 0xD;
            var_s0_2 = 0xB;
        } else {
            var_s0_2 = 0xF;
        }
        if (t->act[0] == 1) {
            if (t->act[1] == 0x12) {
                func_00578DB0(0x18, t, 8, 0, speed);
                func_00578DB0(0x5E, t, 8, 0, speed);
                func_00578DB0(0x82, t, 8, 0, speed);
                func_00579240(0x18, t, 0, 0x16, speed);
                func_00579240(0x1A, t, 2, 0, speed);
                func_00579240(0x5E, t, 0, 0x16, speed);
                func_00579240(0x60, t, 2, 0, speed);
                return;
            }
            goto block_151;
        }
block_151:
        if (t->act[0] == 1) {
            if (t->act[1] == 0x1D) {
                func_00578DB0(0x18, t, 8, 0, speed);
                func_00578DB0(0x5E, t, 8, 0, speed);
                func_00578DB0(0x82, t, 8, 0, speed);
                func_00579240(0x18, t, 0, 0x16, speed);
                func_00579240(0x1A, t, 2, 0, speed);
                func_00579240(0x5E, t, 0, 0x16, speed);
                func_00579240(0x60, t, 2, 0, speed);
                return;
            }
            goto block_155;
        }
block_155:
        if (t->act[0] == 5) {
            if (t->act[1] == 0x18) {
                temp_s1 = var_a1 * 4;
                func_005793B0(0x18, t, (f32 *)(FIELD((temp_s1 + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                func_005793B0(0x5E, t, (f32 *)(FIELD((temp_s1 + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                func_005793B0(0x82, t, (f32 *)(FIELD(((var_s0_2 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                return;
            }
            goto block_159;
        }
block_159:
        if (t->act[0] == 5) {
            if ((t->act[1] == 0x24) || (t->act[1] == 0xB) || (t->act[1] == 0x1C)) {
                switch (t->unkBAC[6]) {
                case 1:
                    temp_s1_2 = var_a1 * 4;
                    func_005793B0(0x18, t, (f32 *)(FIELD((temp_s1_2 + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                    func_005793B0(0x5E, t, (f32 *)(FIELD((temp_s1_2 + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                    func_005793B0(0x82, t, (f32 *)(FIELD(((var_s0_2 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x106, 2, speed);
                    return;
                case 2:
                    temp_s1_3 = var_a1 * 4;
                    func_005793B0(0x18, t, (f32 *)(FIELD((temp_s1_3 + (u8 *)t->model), s32, 0x820) + 0x30), 0x15C, 2, speed);
                    func_005793B0(0x5E, t, (f32 *)(FIELD((temp_s1_3 + (u8 *)t->model), s32, 0x820) + 0x30), 0x15C, 2, speed);
                    func_005793B0(0x82, t, (f32 *)(FIELD(((var_s0_2 * 4) + (u8 *)t->model), s32, 0x820) + 0x30), 0x15C, 2, speed);
                    return;
                }
            } else {
                func_00579240(0x18, t, 0, 0x16, speed);
                func_00579240(0x1A, t, 2, 0, speed);
                func_00579240(0x5E, t, 0, 0x16, speed);
                func_00579240(0x60, t, 2, 0, speed);
                return;
            }
        } else {
            func_00579240(0x18, t, 0, 0x16, speed);
            func_00579240(0x1A, t, 2, 0, speed);
            func_00579240(0x5E, t, 0, 0x16, speed);
            func_00579240(0x60, t, 2, 0, speed);
        }
        break;
    case 0x84:
        func_00578DB0(0x28, t, var_s3, var_s0, speed);
        func_00578DB0(0x3C, t, var_s3, var_s0, speed);
        break;
    case 0x85:
        func_00578DB0(0x20, t, var_s3, var_s0, speed);
        func_00578DB0(0x48, t, var_s3, var_s0, speed);
        func_00578DB0(0x6E, t, var_s3, var_s0, speed);
        func_00578DB0(0xA2, t, var_s3, var_s0, speed);
        func_00578DB0(4, t, 0x48, 0x10, speed);
        if (t->act[0] == 7) {
            func_00579240(0x1C, t, 2, 0, speed);
            func_00579240(0x32, t, 0, 0x94, speed);
            func_00579240(0x38, t, 2, 0, speed);
            return;
        }
        if (func_001AF4D0() == 1) {
            if (t->unkB9B & 1) {
                func_00579240(0x16, t, 0, 0x77, speed);
                func_00579240(0x1C, t, 2, 0, speed);
                func_00579240(0x32, t, 0, 0x78, speed);
                func_00579240(0x38, t, 2, 0, speed);
                return;
            }
            func_00579240(0x16, t, 0, 0x75, speed);
            func_00579240(0x1C, t, 2, 0, speed);
            func_00579240(0x32, t, 0, 0x76, speed);
            func_00579240(0x38, t, 2, 0, speed);
            return;
        }
        if (t->unkB9B & 1) {
            func_00579240(0x16, t, 0, 0x5C, speed);
            func_00579240(0x1C, t, 2, 0, speed);
            func_00579240(0x32, t, 0, 0x5D, speed);
            func_00579240(0x38, t, 2, 0, speed);
            return;
        }
        func_00579240(0x16, t, 0, 0x5A, speed);
        func_00579240(0x1C, t, 2, 0, speed);
        func_00579240(0x32, t, 0, 0x5B, speed);
        func_00579240(0x38, t, 2, 0, speed);
        break;
    case 0x86:
        func_00578DB0(0x3A, t, var_s3, var_s0, speed);
        func_00578DB0(0x56, t, var_s3, var_s0, speed);
        func_00578DB0(4, t, 0x48, 0x10, speed);
        if (t->unkB9B & 1) {
            func_00579240(0xE, t, 0, 0x38, speed);
            func_00579240(0x16, t, 2, 0, speed);
            return;
        }
        func_00579240(0xE, t, 0, 0x29, speed);
        func_00579240(0x16, t, 2, 0, speed);
        break;
    case 0x87:
        func_00578DB0(0x1C, t, var_s3, var_s0, speed);
        func_00578DB0(0x40, t, var_s3, var_s0, speed);
        func_00578DB0(0x56, t, var_s3, var_s0, speed);
        func_00578DB0(0x92, t, var_s3, var_s0, speed);
        func_00578DB0(0xBA, t, var_s3, var_s0, speed);
        func_00578DB0(0xD2, t, var_s3, var_s0, speed);
        func_00578DB0(0x10C, t, var_s3, var_s0, speed);
        func_00578DB0(0x124, t, var_s3, var_s0, speed);
        func_00578DB0(0x144, t, var_s3, var_s0, speed);
        func_005792F0(0x88, t, speed);
        break;
    case 0x88:
        func_00578DB0(0x56, t, 3, 0, speed);
        func_00578DB0(0x66, t, 3, 0, speed);
        func_00578DB0(0x84, t, 3, 0, speed);
        func_00578DB0(0xAA, t, 3, 0, speed);
        func_00578DB0(0xCC, t, 3, 0, speed);
        break;
    case 0x89:
        func_00578DB0(0xA, t, 3, 0, speed);
        func_00578DB0(0x7E, t, var_s2, 0, speed);
        func_00578DB0(0xDC, t, 5, 0, speed);
        func_00578DB0(0x14A, t, var_s3, 0, speed);
        func_00578DB0(0x192, t, var_s3, 0, speed);
        break;
    case 0x8C:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0x80, t, var_s3, var_s0, speed);
        func_00578DB0(0x9A, t, var_s3, var_s0, speed);
        break;
    case 0x8D:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA4, t, var_s3, var_s0, speed);
        func_00578DB0(0xB8, t, var_s3, var_s0, speed);
        break;
    case 0x8E:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xD6, t, var_s3, var_s0, speed);
        func_00578DB0(0x10C, t, var_s3, var_s0, speed);
        break;
    case 0x8F:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA2, t, var_s3, var_s0, speed);
        func_00578DB0(0xD8, t, var_s3, var_s0, speed);
        func_00578DB0(0xE6, t, var_s3, var_s0, speed);
        break;
    case 0x90:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0x56, t, var_s3, var_s0, speed);
        func_00578DB0(0x78, t, var_s3, var_s0, speed);
        break;
    case 0x91:
        func_00578DB0(2, t, 5, 0, speed);
        func_00578DB0(0xA0, t, var_s3, var_s0, speed);
        break;
    case 0x92:
        func_00578DB0(0x12, t, var_s3, var_s0, speed);
        func_00578DB0(0x2C, t, var_s3, var_s0, speed);
        func_00578DB0(0x48, t, var_s1, 0, speed);
        func_00578DB0(0x82, t, var_s2, 0, speed);
        func_00578DB0(0x9E, t, var_s2, 0, speed);
        break;
    case 0xC8:
        func_00578DB0(5, t, 6, 0, speed);
        func_00579170(0x32, t, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139:
        func_00578DB0(2, t, 0x38, 8, speed);
        F2_func_00666F60(2, (DrawObjFull *) t, speed);
        break;
    case 0x13A:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x10, t, var_s3, var_s0, speed);
        func_00578DB0(0x2A, t, var_s3, var_s0, speed);
        func_00578DB0(0x3A, t, 3, 0, speed);
        func_00578DB0(0x7A, t, var_s3, var_s0, speed);
        F2_func_00666F60(2, (DrawObjFull *) t, speed);
        break;
    case 0x13B:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x20, t, var_s3, var_s0, speed);
        func_00578DB0(0x36, t, var_s3, var_s0, speed);
        func_00578DB0(0x68, t, var_s3, var_s0, speed);
        F2_func_00666F60(2, (DrawObjFull *) t, speed);
        break;
    case 0x13C:
        if (t->act[0] == 2) {
            if (t->act[1] != 0xA) {
                goto block_201;
            }
        } else {
block_201:
            if (t->act[0] == 5) {
                if (t->act[1] != 0x20) {
                    func_00578DB0(2, t, 0x40, 8, speed);
                    func_00578DB0(0x32, t, var_s2, 0, speed);
                    return;
                }
            } else {
                func_00578DB0(2, t, 0x40, 8, speed);
                func_00578DB0(0x32, t, var_s2, 0, speed);
            }
        }
        break;
    case 0x13D:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x40, t, var_s2, 0, speed);
        func_00578DB0(0x4A, t, var_s2, 0, speed);
        break;
    case 0x13E:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x32, t, var_s2, 0, speed);
        func_00578DB0(0x92, t, var_s2, 0, speed);
        break;
    case 0x13F:
        func_00578DB0(2, t, 0x38, 8, speed);
        func_00578DB0(0x20, t, var_s1, 0, speed);
        func_00578DB0(0x5A, t, var_s2, 0, speed);
        func_00578DB0(0x74, t, var_s2, 0, speed);
        break;
    case 0x140:
        func_00578DB0(0x22, t, var_s2, 0, speed);
        func_00578DB0(0x48, t, var_s2, 0, speed);
        func_00578DB0(0x60, t, var_s2, 0, speed);
        F2_func_00666F60(2, (DrawObjFull *) t, speed);
        break;
    case 0x141:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x26, t, var_s2, 0, speed);
        func_00578DB0(0x3E, t, var_s2, 0, speed);
        func_00578DB0(0x4E, t, var_s2, 0, speed);
        if ((t->act[0] != 5) || (t->act[1] != 0x28)) {
            F2_func_00666F60(2, (DrawObjFull *) t, speed);
        }
        break;
    case 0x142:
        func_00578DB0(2, t, 0x40, 8, speed);
        func_00578DB0(0x2A, t, var_s2, 0, speed);
        func_00578DB0(0x42, t, var_s2, 0, speed);
        break;
    case 0x144:
    case 0x143:
        func_00578DB0(0x22, t, var_s1, 0, speed);
        func_00578DB0(0x50, t, var_s2, 0, speed);
        break;
    case 0x14B:
        func_00578DB0(0x30, t, var_s2, 0, speed);
        break;
    case 0x14F:
        func_00578DB0(0x15, t, var_s3, var_s0, speed);
        break;
    case 0x150:
        func_00578DB0(0x12, t, var_s3, var_s0, speed);
        func_00578DB0(0x5A, t, var_s2, 0, speed);
        func_00578DB0(0x6E, t, var_s2, 0, speed);
        break;
    case 0x151:
        func_00578DB0(0x38, t, var_s3, var_s0, speed);
        func_00578DB0(0x46, t, var_s3, var_s0, speed);
        break;
    case 0x152:
        func_00578DB0(0x46, t, var_s2, 0, speed);
        func_00578DB0(0x56, t, var_s2, 0, speed);
        break;
    case 0x153:
        func_00578DB0(0x24, t, var_s2, 0, speed);
        func_00578DB0(0x68, t, var_s2, 0, speed);
        func_00578DB0(0x72, t, var_s2, 0, speed);
        func_00578DB0(0x80, t, var_s2, 0, speed);
        break;
    case 0x154:
        func_00578DB0(0x22, t, var_s2, 0, speed);
        func_00578DB0(0x7C, t, var_s2, 0, speed);
        break;
    case 0x155:
        func_00578DB0(2, t, 0x12, 0, speed);
        break;
    case 0x156:
        func_00578DB0(0x16, t, 0x12, 0, speed);
        func_00578DB0(0x52, t, 0x12, 0, speed);
        break;
    case 0x157:
        func_00578DB0(0x22, t, 0x40, 8, speed);
        break;
    case 0x158:
        func_00578DB0(0x14, t, 0x12, 0, speed);
        func_00578DB0(0x50, t, 0x12, 0, speed);
        break;
    case 0x159:
        func_00578DB0(0x20, t, var_s3, var_s0, speed);
        func_00578DB0(0x3A, t, var_s3, var_s0, speed);
        func_00578DB0(0x52, t, var_s3, var_s0, speed);
        func_00578DB0(0x70, t, var_s3, var_s0, speed);
        break;
    case 0x15A:
        func_00578DB0(0x16, t, var_s3, var_s0, speed);
        func_00578DB0(0x24, t, var_s3, var_s0, speed);
        func_00578DB0(0x3A, t, var_s3, var_s0, speed);
        func_00578DB0(0x4A, t, var_s3, var_s0, speed);
        func_00578DB0(0xD0, t, var_s3, var_s0, speed);
        break;
    case 0x190:
        func_00578DB0(0x40, t, var_s2, 0, speed);
        func_00578DB0(0x4E, t, var_s2, 0, speed);
        break;
    case 0x191:
        func_00578DB0(0xC, t, var_s3, var_s0, speed);
        func_00578DB0(0x14, t, var_s3, var_s0, speed);
        break;
    case 0x193:
        func_00578DB0(0x12, t, var_s3, var_s0, speed);
        func_00578DB0(0x2C, t, var_s3, var_s0, speed);
        func_00578DB0(0x4A, t, var_s3, var_s0, speed);
        break;
    case 0x194:
        func_00578DB0(0xD0, t, var_s3, var_s0, speed);
        func_00578DB0(0xF0, t, var_s3, var_s0, speed);
        func_00578DB0(0x108, t, var_s3, var_s0, speed);
        break;
    case 0x196:
        func_00578DB0(0x5A, t, var_s1, 0, speed);
        break;
    case 0x197:
        func_00578DB0(0x66, t, var_s3, var_s0, speed);
        func_00578DB0(0x80, t, var_s3, var_s0, speed);
        func_00578DB0(0x90, t, var_s3, var_s0, speed);
        func_00578DB0(0xAE, t, var_s3, var_s0, speed);
        func_00578DB0(0x100, t, var_s3, var_s0, speed);
        break;
    case 0x198:
        func_00578DB0(0x74, t, var_s3, var_s0, speed);
        func_00578DB0(0x8E, t, var_s3, var_s0, speed);
        func_00578DB0(0xBE, t, var_s2, 0, speed);
        func_00578DB0(0xD4, t, var_s2, 0, speed);
        break;
    case 0x199:
        func_00578DB0(0x3E, t, 0x30, 0, speed);
        break;
    case 0x19B:
        func_00578DB0(0x30, t, var_s3, var_s0, speed);
        func_00578DB0(0x46, t, var_s3, var_s0, speed);
        func_00578DB0(0x70, t, var_s3, var_s0, speed);
        func_00578DB0(0x92, t, var_s3, var_s0, speed);
        func_00578DB0(0xAC, t, var_s3, var_s0, speed);
        break;
    case 0x19C:
        func_00578DB0(0x16, t, var_s3, var_s0, speed);
        func_00578DB0(0x20, t, var_s3, var_s0, speed);
        break;
    case 0x19D:
        func_00578DB0(0x1C, t, var_s3, var_s0, speed);
        func_00578DB0(0x36, t, var_s3, var_s0, speed);
        func_00578DB0(0x4C, t, var_s3, var_s0, speed);
        func_00578DB0(2, t, 0x48, 0x10, speed);
        if (t->unk4 != 6) {
            var_v1 = 1;
            if (func_001AF4D0() == 1) {
                var_v1 = 0x71;
                if (t->unkB9B & 1) {
                    var_v1 = 0x73;
                }
            } else if (t->unkB9B & 1) {
                var_v1 = 0x56;
            }
            func_00579340(0xA, t, var_v1 & 0xFF, speed);
        }
        break;
    case 0x19F:
        func_00578DB0(0x40, t, var_s3, var_s0, speed);
        func_00578DB0(0x5A, t, var_s3, var_s0, speed);
        func_00578DB0(0xBE, t, var_s3, var_s0, speed);
        break;
    case 0x1A0:
        func_00578DB0(0x92, t, var_s3, var_s0, speed);
        func_00578DB0(0xB8, t, var_s3, var_s0, speed);
        func_00578DB0(0xE0, t, var_s3, var_s0, speed);
        break;
    case 0x1A1:
        func_00578DB0(0x66, t, var_s3, var_s0, speed);
        func_00578DB0(0x7C, t, var_s3, var_s0, speed);
        func_00578DB0(0xA2, t, var_s1, 0, speed);
        break;
    case 0x1A2:
        func_00578DB0(0x24, t, 3, 0, speed);
        func_00578DB0(0x5C, t, 3, 0, speed);
        break;
    case 0x1A3:
        if (func_001AF4D0() == 1) {
            var_v0 = 0x72;
            if (t->unkB9B & 1) {
                var_v0 = 0x74;
            }
        } else {
            var_v0 = 2;
            if (t->unkB9B & 1) {
                var_v0 = 0x57;
            }
        }
        func_00579340(0x13, t, var_v0 & 0xFF, speed);
        break;
    case 0x1A6:
        func_00578DB0(0x3E, t, 0xC, 0, speed);
        break;
    case 0x1A7:
        func_00578DB0(0x4C, t, var_s2, 0, speed);
        break;
    case 0x1C2:
        func_00579240(4, t, 0, 0x28, speed);
        func_00579240(2, t, 2, 0, speed);
        break;
    case 0x1C4:
        func_00578DB0(2, t, 0x48, 0x10, speed);
        break;
    case 0x1C5:
        func_00578DB0(0x16, t, 0x30, 0, speed);
        break;
    case 0x1F4:
        func_00578DB0(0x18, t, 0x30, 0, speed);
        break;
    case 0x1F5:
        func_00578DB0(0x28, t, 0x30, 0, speed);
        break;
    case 0x1F6:
        func_00578DB0(0x22, t, 0x30, 0, speed);
        break;
    case 0x1F7:
        func_00578DB0(0x16, t, 0x30, 0, speed);
        break;
    case 0x1FA:
        func_00578DB0(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FB:
        func_00578DB0(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FC:
        func_00578DB0(0xE, t, 0x30, 0, speed);
        break;
    }
}

#endif

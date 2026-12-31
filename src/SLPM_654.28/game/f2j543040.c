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
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "message.h"
#include "model.h"
#include "motion.h"
#include "npc.h"
#include "relation.h"
#include "script.h"
#include "task.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#include "zone.h"

typedef struct {
    u8 m[4];
} Motions4;

DrawObjFull *func_00634C00(s32 id);
ItemInfo *func_00583E30(u8 i);
ItemObj *func_005813A0(u8 i);
ItemObj *func_0067B7A0(void *o);
Npc *func_006510E0(s32 back);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
char *func_0010AA28(const char *s, s32 c);
extern CurveKey *D_0023AF80[];
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull *D_0023BF24;
extern Motions4 D_0023AE18;
extern MsgWork *D_0023BE7C;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern Thing D_003FFCA0[50];
extern Vec4f **D_006F4CD8[];
extern char D_0070A7D0[];
extern char D_0070BF08[];
extern char D_0070BF10[];
extern f32 D_00239CD0;
extern f32 D_00239D14;
extern f32 D_00239D30;
extern f32 D_00239D84;
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;
extern f32 D_0023BEE8;
extern f32 D_00395EA4;
extern f32 D_00477EE8[3];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 D_006F4DC4[];
extern f32 F2_D_002491D4;
extern f32 F2_D_002491D8;
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_007195E0[][3];
extern f32 F2_D_00726F9C[];
extern f32 F2_D_0073C938;
extern f32 F2_D_0073C93C;
extern f32 F2_D_0073C940;
extern f32 F2_D_00766760;
extern f32 F2_D_0076676C;
extern f32 F2_D_0076677C;
extern f32 F2_D_00766780;
extern f32 F2_D_0076678C;
extern f32 F2_D_00766790;
extern s16 *D_006E72E0[];
extern s16 *D_006E7690[];
extern s16 D_0023BB98;
extern s16 D_0023BDFC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006DC4E0[];
extern s16 D_006E7210[][13];
extern s16 D_006E7280[][8];
extern s16 D_006E7630[][8];
extern s16 D_006E76C0[];
extern s16 D_0070F540[2][10];
extern s16 F2_D_00249DF4;
extern s16 F2_D_00249FC8[];
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0024B200;
extern s16 F2_D_0071E028[];
extern s16 F2_D_0073C530;
extern s16 F2_D_0073C536;
extern s16 F2_D_0073C57E;
extern s16 F2_D_0073C58A;
extern s16 F2_D_0073C59C;
extern s16 F2_D_0073C5A2;
extern s32 *D_00217084[];
extern s32 D_0023BEC0;
extern s32 D_0023BED8;
extern s32 D_0023BFD4;
extern s32 D_00306620;
extern s32 D_00387650;
extern s32 D_00389658;
extern s32 D_00389668;
extern s32 D_0038966C;
extern s32 D_00389670;
extern s32 D_00389674;
extern s32 D_00389678;
extern s32 D_003967E8[];
extern s32 D_003AEF6C[];
extern s32 D_003AEF70[];
extern s32 D_0048BE88;
extern s32 D_0048BE98;
extern s32 D_0048BEA0;
extern s32 D_0048BEB0;
extern s32 D_0048BED0;
extern s32 D_0048BEE0;
extern s32 D_006D67AC[];
extern s32 D_006E5600[];
extern s32 D_006E5620[];
extern s32 D_006FB4A0[];
extern s32 D_007195A4;
extern s32 D_00720B18;
extern s32 F2_D_00249F60[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_00249FB4[];
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_004911B0;
extern s32 F2_D_0071CE80[];
extern s32 F2_D_00720238[];
extern s32 F2_D_00720248[];
extern s32 F2_D_00720258[];
extern s32 F2_D_00721290[];
extern s32 F2_D_007293F8[];
extern s32 F2_D_007350C4;
extern s32 F2_D_0073C660[];
extern s32 F2_D_0076A6C0;
extern s32 F2_D_0076A6E4;
extern s32 F2_D_0076A714;
extern s8 D_0023BF4C;
extern s8 D_0023BF50;
extern s8 D_0023BF54;
extern s8 D_0048C02A[];
extern s8 F2_D_0024B19C;
extern s8 F2_D_0024B1DC;
extern u16 *D_006F4B70[];
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AFB4[][6];
extern u16 D_006FB590[];
extern u32 D_0023BE14;
extern u32 D_003064D0[];
extern u32 D_006FF680[];
extern u32 D_00710C00[96][3];
extern u32 F2_D_0073C200[];
extern u8 D_0023A8F0[];
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_00389650[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x3C];
extern u8 D_00395EA0[0x930];
extern u8 D_00395EB0[];
extern u8 D_00396330[];
extern u8 D_003967F8[][0x3C];
extern u8 D_003E8230[][0x1170];
extern u8 D_004747C1[];
extern u8 D_00476968[];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_0048BBE0[];
extern u8 D_006D5C40[];
extern u8 D_006D5C44[];
extern u8 D_006D5C48[];
extern u8 D_006D5C4C[];
extern u8 D_006D5C50[];
extern u8 D_006D5C54[];
extern u8 D_006D6D70[];
extern u8 D_006D6DB0[];
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006DAE00[];
extern u8 D_006DC400[];
extern u8 D_006DC408[];
extern u8 D_006DD1E0[];
extern u8 D_006DE700[];
extern u8 D_006E5944[];
extern u8 D_006E5945[];
extern u8 D_006F7B20[];
extern u8 D_006FF790[32];
extern u8 D_006FF7C0[];
extern u8 D_007194C0[];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 D_00720AA0[];
extern u8 D_00724030[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0024B220[];
extern u8 F2_D_00308096;
extern u8 F2_D_00389890[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_00717378[];
extern u8 F2_D_00719140[];
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern u8 F2_D_0071CA50[];
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD50[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
extern u8 F2_D_0071CE58[];
extern u8 F2_D_0071CFA0[];
extern u8 F2_D_0071CFB0[];
extern u8 F2_D_0071E030[];
extern u8 F2_D_0071E038[];
extern u8 F2_D_0071E040[];
extern u8 F2_D_0071E048[];
extern u8 F2_D_0071E050[];
extern u8 F2_D_0071E058[];
extern u8 F2_D_0071F59F;
extern u8 F2_D_007267C8[];
extern u8 F2_D_00726CF0[];
extern u8 F2_D_007283A0[];
extern u8 F2_D_007283C8[];
extern u8 F2_D_00730710[];
extern u8 F2_D_007327A0[];
extern u8 F2_D_0073285E[];
extern u8 F2_D_0073E790[];
extern u8 F2_D_00752B48[];
extern u8 F2_D_00752B58[];
extern u8 F2_D_00752B60[];
extern u8 F2_D_00752BA0[];
extern u8 F2_D_00753730[];
extern u8 F2_D_00753760[];
extern u8 F2_D_00753770[];
extern u8 F2_D_00760631[];
extern u8 F2_D_00766758[];
extern u8 F2_D_00766768[];
extern u8 F2_D_00766778[];
extern u8 F2_D_00766788[];
extern void *D_0023BFB8;
extern void *D_00360AE0[16][7];
extern void *D_003967EC[][15];
extern void *D_006D5C30[];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
f32 func_00191B50(f32 y, f32 x);
f32 func_00191B60(f32 x);
f32 func_00191B70(f32 x);
f32 func_00192740(s32 motion);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_005794A0(Thing *t, s8 i);
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_0067DAF0(u8 area);
f32 func_006A89C0(s32 n);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1210(u8 i);
s16 func_005C1240(DrawObjFull *o);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s16 func_0062DBC0(DrawObjFull *o);
s32 F2_func_001CE640(void);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_005E9AC0(u8 *arg0);
s32 F2_func_00603C10(DrawObjFull *arg0);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_00670530(u8 *arg0);
s32 F2_func_006705C0(u8 *arg0);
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
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B6A80(void);
s32 func_00111AF0(s32 arg0, s32 arg1);
s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001ABE10(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
s32 func_001ADBA0(s32 n);
void func_001AECB0(void *);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s32 func_001B9BA0(s16 frames, u32 color);
s32 func_001B9C30(s16 frames, u32 color);
s32 func_001B9EB0(void);
s32 func_0034A2F0(void);
s32 func_0034B080(s32 x);
s32 func_00540A10(s32 n);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 kind, s32 skip);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005BC430(void);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C4EE0(DrawObjFull *o, u8 a, u8 i);
s32 func_005C4FB0(DrawObjFull *o, s32 who);
s32 func_005C5560(DrawObjFull *o, u8 who);
s32 func_005C5C00(DrawObjFull *o, u8 how, s8 door, u8 item);
s32 func_005E31F0(Thing *t);
s32 func_005E6370(u32 kind);
s32 func_005F4080(Npc *n);
s32 func_00605490(u8 ch, u8 mask);


s32 func_0060D820(Thing *t);
s32 func_0060E0D0(Thing *t, u16 *list);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_0062E0F0(DrawObjFull *obj);
s32 func_0062E880(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_00636F60(DrawObjFull *o);
s32 func_006371D0(DrawObjFull *o, u8 level);


s32 func_0065E1B0(u32 *args);
s32 func_0065ECA0(u32 *args);
s32 func_0065EDA0(u8 *args);
s32 func_0065EE30(u32 *args);
s32 func_0065EEC0(u32 *args);
s32 func_00660B40(u32 *args);
s32 func_00661040(u32 *args);
s32 func_00679430(Thing *t);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_0067DEE0(void *s);
s32 func_0067E360(u8 slot, void *o);
s32 func_0067E490(s32 *cell, const f32 *p);
s32 func_00685590(DrawObjFull *p);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006A8860(u8 room, s16 y);
s32 func_006AB470(s32 part, s32 room);
s32 printf(const char *f, ...);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_0068BDF0(u8 *arg0, s32 arg1);
s8 F2_func_00692D90(u8 *arg0, s32 arg1, s32 arg2);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_005823A0(u8 ia, u8 ib);
s8 func_00584870(u8 i);
s8 func_005B8940(Thing *t);
s8 func_005C4270(DrawObjFull *o, s32 how, u8 a, u8 b, s16 n);
s8 func_005C4400(DrawObjFull *o, u8 mode, u8 from, u8 drop, u8 slot);
s8 func_005C4730(DrawObjFull *o, u8 mode, u8 slot, u8 drop);
s8 func_005C4900(DrawObjFull *o, u8 mode, u8 from, u8 slot);
s8 func_005C4B00(DrawObjFull *o, u8 mode, u8 from, u8 slot, u8 drop);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s8 func_0067D8B0(s8 x, s8 y);
u16 func_0055D060(DrawObjFull *o, u16 m);
u16 func_005A6840(DrawObjFull *o, u8 how);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u16 func_00631F50(DrawObjFull *o);
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 func_001918C0(f32 rad);
u32 strlen(const char *s);
u8 *func_006A9550(void *st, u8 *p);
u8 *func_006A9620(void *st, u8 *p);
u8 F2_func_0069AF10(u8 *arg0);
u8 func_0034A290(void);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00637150(DrawObjFull *o);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
void *F2_func_0063E290(u8 *arg0);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_005A3FB0(DrawObjFull *o, s8 set);
void *func_00631920(u8 type, u8 n);
void *func_0067BFA0(s8 n);
void *func_00685190(s32 who, s32 i, s32 alt);
void *func_006854F0(void);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001B82A0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_0034DBC0(s32 arg0);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_005677F0(u8 *arg0);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_005A0960(DrawObjFull *arg0);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
void F2_func_005B3F50(s32 arg0, Vec3 *arg1);
void F2_func_005B4070(Thing *arg0, f32 fparg0);
void F2_func_005B90B0(Thing *arg0);
void F2_func_005C2DA0(void);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E6D50(DrawObjFull *arg0);
void F2_func_005E7280(Thing *arg0);
void F2_func_005E78B0(Thing *arg0);
void F2_func_005E8020(DrawObjFull *arg0);
void F2_func_005E8310(DrawObjFull *arg0);
void F2_func_005E8D90(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void F2_func_005E9730(Thing *arg0, s32 arg1, u8 arg2);
void F2_func_005EA0E0(Thing *arg0);
void F2_func_005EF370(Thing *arg0);
void F2_func_005F19D0(Thing *arg0);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);
void F2_func_00650B80(DrawObjFull *arg0);
void F2_func_00658A80(u8 *arg0);
void F2_func_00658C20(u8 *arg0);
void F2_func_00659200(u8 *arg0);
void F2_func_00661020(u8 *arg0);
void F2_func_0066B860(u8 *arg0);
void F2_func_00675710(Thing *arg0);
void F2_func_00675730(Thing *arg0);
void F2_func_00682BC0(Thing *arg0);
void F2_func_00683880(Thing *arg0);
void F2_func_00683BF0(Thing *arg0);
void F2_func_00684150(Thing *arg0);
void F2_func_00684390(Thing *arg0);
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
void F2_func_006A4C70(Npc *arg0);
void F2_func_006B3030(u8 *arg0);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018D730(void);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001AC210(void);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC30(s32 n);
void func_001AE8E0(s32 i);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001AEE30(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_001B2C90(void);
void func_001B38B0(u8 *t);
void func_001B3960(void);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B7290(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B80D0(void);
void func_001B9E90(void);
void func_001BA0B0(s32 frames, s32 out);
void func_001BA0F0(u32 color);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001CFC50(void);
void func_003419C0(void);
void func_00341AB0(void);
void func_00341B20(void);
void func_00345480(void);
void func_00349E20(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034A970(void);
void func_00540040(void);
void func_00540260(Thing *t, u8 a);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540970(u32 n);
void func_00542030(Obj250L *p);
void *func_00542290(Obj250L *p);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_005516D0(DrawObjFull *o);
void func_00554600(Thing *t, s32 n);
void func_00556A00(DrawObjFull *o);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_00561160(void *obj, u16 id);
void func_00562F10(ItemObj *o);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_00588A80(void);
void func_0058A8B0(s32 a);
void func_0058A910(void);
void func_00590B40(s32 a);
void func_005921B0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00593FA0(void *a);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A6630(DrawObjFull *o, u8 a);
void func_005A7450(void);
void func_005A74C0(void);
void func_005A7A60(u8 k);
void func_005A8B10(Task *t);
void func_005A8D50(Zone *z);
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC6E0(DrawObjFull *o);
void func_005ADB20(DrawObjFull *o);
void func_005AEDB0(DrawObjFull *player);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005AF010(Thing *t, s8 n);
void func_005B4140(Thing *t, u8 act, u8 step);
void func_005B4600(Thing *t, s32 motion, f32 start);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_005BAB70(void);
void func_005BAC20(void);
void func_005BAD50(void);
void func_005BC140(void);
void func_005BC690(void);
void func_005BF6E0(s16 unused);
void func_005C05B0(void);
void func_005C15E0(DrawObjFull *p);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005CE080(void);
void func_005CEB60(void);
void func_005CEBC0(void);
void func_005CEBF0(void);
void func_005CF250(void);
void func_005D4F00(Thing *t);
void func_005D8060(Thing *t);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D98E0(Thing *t, s8 how);
void func_005DA220(Thing *t);
void func_005DA290(Thing *t);
void func_005DDFB0(Thing *t);
void func_005E1870(Thing *t);
void func_005E3900(Thing *t);
void func_005E3ED0(Thing *t, s32 motion);
void func_005E3FB0(Thing *t, s32 motion);
void func_005E4000(Thing *t);
void func_005E41A0(Thing *t, u8 act, u8 step);
void func_005E47A0(Thing *t);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_005E8600(void);
void func_005E9390(DrawObjFull *o);
void func_005ECFA0(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2F30(Thing *t);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4B30(u8 slot);
void func_005FF150(DrawObjFull *o);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00603830(Rot4 rot, const f32 *v, f32 *out);
void func_00604220(Thing *t, s16 a);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i);
void func_0060E2D0(Thing *t, s32 a);
void func_0060F3F0(DrawObjFull *o);
void func_00621540(Obj250L *p);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622590(Obj250L *p);
void func_00622660(Obj250L *p);
void func_00626880(Thing *arg0);
void func_006289C0(u8 *arg0);
void func_006290E0(u8 *arg0, u8 arg1, u8 arg2);
void func_0062BAA0(Thing *arg0, s32 arg1);
void func_0062CDA0(DrawObjFull *o);
void func_0062D2C0(DrawObjFull *o);
void func_0062E1E0(DrawObjFull *o, s32 a);
void func_0062E950(DrawObjFull *o);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_0062ED10(DrawObjFull *o, s32 what);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_0062F790(DrawObjFull *o, s16 *ang);
void func_0062F930(DrawObjFull *o);
void func_0062F9B0(DrawObjFull *o, u8 mode);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_006319F0(DrawObjFull *o);
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634670(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_00636770(DrawObjFull *o, u8 n);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_00636C70(DrawObjFull *o, u8 how);
void func_00638850(void);
void func_00639650(DrawObjFull *p);
void func_00639800(void);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064D140(s32 to, u8 *m, s32 own);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0064F5C0(s32 to, u8 *m);
void func_00652B50(Npc *o, u8 kind);
void func_00656F60(Thing *t);
void func_0065A370(void);
void func_00665A40(Thing *t);
void func_0066F170(Thing *t);
void func_0066F430(Thing *t);
void func_006726A0(Thing *t);
void func_00674490(Thing *t);
void func_006749A0(Thing *t);
void func_00674D70(Thing *t);
void func_00677260(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 start);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0067B550(void *d);
void func_0067C6E0(void);
void func_0067CA80(void);
void func_0067CB00(void *s);
void func_0067E290(u8 slot);
void func_0067E460(u8 item);
void func_00683590(void *o, u8 n);
void func_006841A0(void *t);
void func_00685470(void);
void func_00686CF0(void);
void func_00686DF0(s32 a);
void func_00686F80(DrawObjFull *p, void *e);
void func_00687BD0(s32 kind, s32 id);
void func_00687E60(s32 n, s32 on);
s32 func_0068A0B0(Npc *n);
void func_00690850(Npc *n);
void func_006A3B60(void *arg_spA0, void *arg_spB0, Relation *arg_spC0, f32 *arg_spD0, u8 *arg_spE0, void *arg_spF0, void *arg_sp100, Relation *arg_sp110, f32 *arg_sp120, s16 *arg_sp130, void *arg_sp140, void *arg_sp150, void *arg_sp160, f32 *arg_sp170, s32 arg_sp18C, f32 arg_sp190, f32 arg_sp194, f32 arg_sp1A0, f32 arg_sp1A4);
void func_006A4680(f32 *dist, s32 n, u8 *ids);
u8 *func_006A6140(s32 a, u8 *img, s32 count, s32 tbp);
u8 *func_006A69F0(s32 a, u8 *p, u16 tbp, void *m);
void func_006A6D60(void *v);
void func_006A7170(s32 x, s32 y);
void func_006A7190(s32 clut);
void func_006A71A0(u32 rgba);
void func_006A8970(u8 *out);
void func_006AA0E0(void);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AD4C0(s32 who);
void func_008244F0(s32 a);
void func_00825E30(s32 mode);

void F2_func_005A0960(DrawObjFull *arg0) {
    u8 frame[0x50];
    Vec3 v;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f3;
    f32 var_f3_2;
    s32 temp_a0_4;
    s32 var_s0;
    s32 var_v1_2;
    u8 temp_a0_2;
    u8 temp_a1;
    u8 *temp_a0_3;
    u8 *temp_s0;
    u8 *temp_s0_2;

    u8 *var_v0;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00719140, s64, 0);
    FIELD(&v.x, s32, 8) = (s32)FIELD(F2_D_00719140, s32, 8);
    arg0->unk54A |= 8;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unk54F = 0x90;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkF4[0x4C] = 2;
        func_001B7290(arg0);
        func_006319F0(arg0);
        if (arg0->unkF4[0x54] != 9) {
            var_v0 = func_00631920(arg0->unkF4[0x54], arg0->unkF4[0x55]);
        } else {
            temp_a0_2 = arg0->unkF4[0x56];
            if ((temp_a0_2 != 1) && (temp_a0_2 != 0)) {
                var_v0 = FIELD(arg0, u8 *, 0x11C);
            } else {
                var_v0 = func_00631920(temp_a0_2, arg0->unkF4[0x57]);
            }
        }
        if (var_v0 == NULL) {
            FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x12C);
            FIELD(&v.x, s32, 4) = (s32)FIELD(arg0, s32, 0x130);
            FIELD(&v.x, s32, 8) = (s32)FIELD(arg0, s32, 0x134);
            if (!(func_00191A70(v.y) < 1.0f)) {
                FIELD(&v.x, f32, 0) = (*(f32 *)&arg0->unkA8);
                FIELD(&v.x, s32, 4) = (s32)arg0->unkAC;
                FIELD(&v.x, s32, 8) = (s32)arg0->unkB0;
            }
        } else {
            func_00191590(&v.x, (D_00239D30 * (f32)((FIELD(var_v0, s16, 0x92) + (((s16)(arg0->unkF4[0x58])) << 8)) & 0xFFFF)) / 65536.0f);
        }
        temp_f0 = func_001917C0((f32 *) &arg0->unkA8, &v.x);
        if (temp_f0 < 0.0f) {
            var_f12 = -60.0f;
        } else {
            var_f12 = 60.0f;
        }
        var_s0 = func_0062DAE0(arg0, 0x1FFFF, 0, var_f12) != 0;
        if (var_s0 != 0) {
            var_s0 = func_0055D060(arg0, 0x1FF) != 0;
        }
        if (v.x == 0.0f) {
            v.x = D_00239CE4;
        }
        arg0->unk92 = func_001918C0(func_00191B50(v.x, v.z));
        if (temp_f0 < 0.0f) {
            arg0->unk92 -= 0x8000;
        }
        if (var_s0 != 0) {
            func_005A4490(arg0, ((temp_f0 < 0.0f) ? 0x1021 : 0x1022), 0.0f, 10.0f);
            return;
        }
        arg0->unkC32 = func_005A6840(arg0, (((!(temp_f0 < 0.0f)) ? 0 : 1) ^ 1) & 0xFF);
        func_005A4490(arg0, (s32)(s16)arg0->unkC32, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
        arg0->act[3] = ((!(temp_f0 < 0.0f)) ? 0 : 1) ^ 1;
        break;
    case 1:
        arg0->act[2] = temp_a1 + 1;
        var_f3 = FIELD(arg0, f32, 0x1EC);
        temp_a0_3 = D_006D6DB0 + ((arg0->act[3] + 2) * 0x14);
        if (var_f3 == 0.0f) {
            var_f3 = FIELD(arg0, f32, 0x1E8);
        }
        var_f3_2 = var_f3 - FIELD(temp_a0_3, f32, 0);
        if (D_00306590.unkC != 0) {
            var_f3_2 /= 2.0f;
        }
        arg0->unkC0[0] = 0.0f;
        arg0->unkC0[2] = FIELD(temp_a0_3, f32, 4) / var_f3_2;
        arg0->unkC0[1] = (var_f3_2 / 2.0f) * FIELD(temp_a0_3, f32, 8);
        arg0->unkCC[2] = FIELD(temp_a0_3, f32, 0xC) / (f32)((D_00306590.unkC == 0) ? 2 : 1);
    case 2:
        arg0->unk54A |= 0xA;
        temp_s0 = D_006D6DB0 + ((arg0->act[3] + 2) * 0x14);
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 4.0f)) {
            arg0->unkD8[0] = arg0->unkC0[0];
            arg0->unkD8[1] = arg0->unkC0[1];
            arg0->unkD8[2] = arg0->unkC0[2];
            if (arg0->act[3] != 0) {
                var_f2 = 1.0f;
            } else {
                var_f2 = -1.0f;
            }
            arg0->unkD8[2] *= var_f2;
            arg0->unkC0[1] -= FIELD(temp_s0, f32, 8) / (f32)((D_00306590.unkC == 0) ? 2 : 1);
            arg0->unkC0[2] -= arg0->unkCC[2];
            if (arg0->unkC0[2] < 0.0f) {
                arg0->unkC0[2] = 0.0f;
                arg0->unkCC[2] = 0.0f;
            }
        }
        if ((arg0->unk38[1] + arg0->unkC0[1]) < (func_005E5B40(arg0->unk38, (frame + 0x4F), 0xFF) - D_00239CD0)) {
            arg0->unk54A &= 0xFFFD;
            if (!(arg0->unk1E4 < FIELD(arg0, f32, 0x1EC))) {
                arg0->act[2] += 1;
                return;
            }
        }
        temp_a0_4 = arg0->act[3] == 0;
        if (temp_a0_4 != 0) {
            var_f0 = 16.0f;
        } else {
            var_f0 = 14.0f;
        }
        if (arg0->unk1E4 <= var_f0) {
            if (temp_a0_4 != 0) {
                var_f12_2 = -60.0f;
            } else {
                var_f12_2 = 60.0f;
            }
            var_v1_2 = func_0062DAE0(arg0, 0x1FFFF, 0, var_f12_2) != 0;
            if (var_v1_2 != 0) {
                var_v1_2 = func_0055D060(arg0, 0x1FF) != 0;
            }
            if (var_v1_2 != 0) {
                arg0->act[2] = 1;
                func_005A4490(arg0, (arg0->act[3] == 0) ? 0x1021 : 0x1022, 0.0f, 10.0f);
                return;
            }
        } else {
        default:;
        }
        break;
    case 3:
        arg0->act[2] = temp_a1 + 1;
        temp_s0_2 = D_006D6DB0 + ((arg0->act[3] + 2) * 0x14);
        func_005A4490(arg0, (s32)((s16)(((arg0->act[3] == 0) ? 0x1042 : 0x1040))), 0.0f, 10.0f);
        if (D_00306590.unkC != 0) {
            var_f0_2 = FIELD(temp_s0_2, f32, 0x10) / 2.0f;
        } else {
            var_f0_2 = FIELD(temp_s0_2, f32, 0x10);
        }
        arg0->unkC = (s16)(s32)var_f0_2;
        arg0->unkCC[2] = arg0->unkC0[2] / (f32)arg0->unkC;
        arg0->unkC0[2] -= arg0->unkCC[2];
        if (arg0->act[3] != 0) {
            var_f1 = 1.0f;
        } else {
            var_f1 = -1.0f;
        }
        arg0->unkD8[2] = arg0->unkC0[2] * var_f1;
        arg0->unkC -= 1;
        arg0->unk548 |= 1;
        arg0->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1_2 = FIELD(arg0, f32, 0x1E8) / 2.0f;
        } else {
            var_f1_2 = FIELD(arg0, f32, 0x1E8);
        }
        arg0->unkB94 = 1.0f / var_f1_2;
        func_005ADB20(arg0);
        break;
    case 4:
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            arg0->act[2] += 1;
        }
        if (arg0->unkC != 0) {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) != 0) {
                var_f1_3 = arg0->unkCC[2];
            } else {
                var_f1_3 = arg0->unkC0[2];
            }
            arg0->unkC0[2] -= var_f1_3;
            if (arg0->act[3] != 0) {
                var_f1_4 = 1.0f;
            } else {
                var_f1_4 = -1.0f;
            }
            arg0->unkD8[2] = arg0->unkC0[2] * var_f1_4;
        }
        break;
    case 5:
        func_00636AD0(arg0, 0);
        break;
    }
}


s32 F2_func_00603C10(DrawObjFull *arg0) {
    s64 temp_a0_2;
    s64 temp_s1;
    u8 *var_a3;

    u8 *var_a4;

    if (arg0->unkCB0 == 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
        return 1;
    }
    if ((arg0->unkB34 != 0) && (arg0->unkB35 != arg0->unkDA7)) {
        arg0->unkB34 = 0;
    }
    if (arg0->unkB34 != 2) {
        if (arg0->unkB34 != 1) {
            if (arg0->unkC != 0) {
                arg0->unkC--;
                return 0;
            }
            if (arg0->unkBA0 & 0x20000000) {
                var_a3 = F2_D_00752B48;
            } else {
                var_a3 = F2_D_00752B58;
            }
            printf((const char *)F2_D_00752BA0, D_0048BF60.unk18, arg0->kind, var_a3);
            func_0064E360(arg0, 4, arg0->unkCB0);
            arg0->unkBBD = 0;
            arg0->unk54F = 0;
            arg0->unk548 &= ~1;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *) arg0);
            return 1;
        }
        arg0->unkB34 = 0;
        arg0->act[0] = 1;
        arg0->act[1] = 0xAF;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        return 1;
    }
    arg0->unkB34 = 0;
    temp_a0_2 = (s8)(func_0067E360(arg0->unkCB0, arg0));
    if (arg0->unkBA0 & 0x20000000) {
        var_a4 = F2_D_00752B48;
    } else {
        var_a4 = F2_D_00752B58;
    }
    temp_s1 = (s8)(temp_a0_2);
    printf((const char *)F2_D_00752B60, D_0048BF60.unk18, arg0->kind, temp_s1, var_a4);
    switch (temp_s1) {
    default:
    case 0:
    case 2:
    case 3:
    case 4:
    case 6:
        arg0->unkBBD = 0;
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) arg0);
        return 1;
    case 1:
    case 5:
        arg0->act[0] = 1;
        arg0->act[1] = 0xAF;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        return 1;
    }
}


void *F2_func_0063E290(u8 *arg0) {
    u8 frame[0x30];
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_a0;

    s64 temp_v0;

    if (((s8)(func_0067E490((s32 *)(frame + 0x28), (const f32 *)((u8 *)(u8 *)arg0 + 0x38)))) == 0) {
        return NULL;
    }
    temp_v0 = (s8)(func_0067D8B0((s8)FIELD(frame, s8, 0x28), FIELD(frame, s8, 0x2C)));
    if (temp_v0 <= 0) {
        return NULL;
    }
    temp_a0 = temp_v0 << 6;
    temp_f3 = FIELD((&D_00395720[0][0xC] + temp_a0), f32, 0);
    temp_f2 = FIELD(arg0, f32, 0x3C);
    if (!(temp_f2 <= (90.0f + temp_f3))) {
        return NULL;
    }
    if ((90.0f + temp_f2) < temp_f3) {
        return NULL;
    }
    return (u8 *)D_00395720 + temp_a0;
}


s32 F2_func_0068ABA0(s32 arg0, f32 *arg1, s32 arg2) {
    u8 frame[0x40];

    u8 *temp_s0;

    temp_s0 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_s0, s8, 0) == 0) {
        return 0;
    }
    if (FIELD(temp_s0, s32, 0x20) & 2) {
        return 0;
    }
    if (FIELD(temp_s0, s8, 0x24) < ((s8)(F2_func_0068BDF0(temp_s0, arg2)))) {
        return 0;
    }
    if (FIELD(temp_s0, s32, 0x20) & 0x40) {
        return 0;
    }
    if (func_0067E490((s32 *)(frame + 0x38), arg1) != 0) {
        if (FIELD((((FIELD(frame, s32, 0x3C) >> 5) * 4) + (D_00396330 + (FIELD(frame, s32, 0x38) * 0xC))), s32, 0) & (1 << (FIELD(frame, s32, 0x3C) & 0x1F))) {
            return 0;
        }

        return 1;
    }
    return 1;
}


s32 F2_func_0068ACB0(f32 *arg0, s32 arg1) {
    u8 frame[0x30];
    s32 temp_v1;
    s64 temp_a1;
    s64 temp_a2;
    s64 var_a0;

    s64 var_a1;

    if (((s8)(func_0067E490((s32 *)(frame + 0x28), arg0))) != 0) {
        temp_v1 = arg1 & 0xFF;
        var_a1 = (s8)((FIELD(frame, s32, 0x28) + 1));
        var_a0 = (s8)((FIELD(frame, s32, 0x2C) + 1));
        switch (temp_v1) {
        case 2:
            var_a1 = (s8)((var_a1 + 1));
            break;
        case 1:
            var_a0 = (s8)((var_a0 + 1));
            break;
        case 8:
            var_a1 = (s8)((var_a1 - 1));
            break;
        case 4:
            var_a0 = (s8)((var_a0 - 1));
            break;
        }
        temp_a1 = (s8)(var_a1);
        temp_a2 = (s8)(var_a0);
        if (FIELD((((temp_a2 >> 5) * 4) + (D_00396330 + (temp_a1 * 0xC))), s32, 0) & (1 << (temp_a2 & 0x1F))) {
            return 0;
        }
        return ((s8)(func_0067D8B0((s8)((s8)((temp_a1 - 1))), (s8)((s8)((temp_a2 - 1)))))) < 0;
    }
    return 0;
}


void func_00690850(Npc *n) {
    s32 temp_v0;

    temp_v0 = func_005F4080(n);
    if (temp_v0 == 0) {
        F2_func_006A4C70(n);
        func_005F41F0(n, (NpcCycle *) n->unk10A4);
        return;
    }
    if (temp_v0 == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        func_005F4B30(n->slot);
    }
    func_00652B50(n, 0);
}


void F2_func_006B3030(u8 *arg0) {
    u8 frame[0xB0];
    Vec3 v;
    DrawObjFull *temp_s0;
    f32 *temp_s0_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s32 temp_v1_2;
    u8 *temp_a2;

    u8 *temp_v0;

    temp_s0 = &D_00476DD0[FIELD(arg0, u8, 0xC43)];
    if (!(F2_func_006B3500(temp_s0) & 0xFF)) {
        FIELD(arg0, u8, 0xA) = 5;
    }
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *) (arg0 + 0x50));
        FIELD(arg0, u8, 0xA) += 1;
        temp_v1_2 = func_001ADEF0(1) & 0xFFFF;
        FIELD(F2_D_0024B220, s16, 0) = 0;
        while (FIELD(F2_D_0024B220, s16, 0) < 4) {
            temp_a2 = F2_D_0073E790 + ((temp_v1_2 & 1) << 5) + (FIELD(F2_D_0024B220, s16, 0) * 8);
            FIELD((arg0 + (FIELD(F2_D_0024B220, s16, 0) * 4)), f32, 0xCF0) = (f32)FIELD(temp_a2, f32, 0);
            FIELD((arg0 + (FIELD(F2_D_0024B220, s16, 0) * 2)), s16, 0xD00) = (s16)FIELD(temp_a2, s16, 4);
            FIELD(F2_D_0024B220, s16, 0) += 1;
        }
    case 1:
    case 2:
    case 3:
        temp_v1_3 = FIELD(arg0, s16, 0x12) - 1;
        FIELD(arg0, s16, 0x12) = temp_v1_3;
        if (((s16)(temp_v1_3)) <= 0) {
            if (F2_func_006B3710(arg0, (s32)FIELD(arg0, u8, 0xC43)) != 0) {
                FIELD(arg0, s16, 0x12) = (s16)(0x3C / (s32)D_0023BF7C);
                func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *) (arg0 + 0x50));
                v.x = 0.0f;
                v.y = 50.0f;
                v.z = 0.0f;
                F2_func_005AF2E0(arg0, (f32 *) (arg0 + 0x50), (u8 *) &v.x, 0);
                func_001B79B0((Thing *) arg0, 0, 0);
                FIELD(frame, f32, 0xA0) = 0.0f;
                FIELD(frame, s32, 0xA4) = 0;
                FIELD(frame, f32, 0xA8) = FIELD(((FIELD(arg0, u8, 0xA) * 4) + arg0), f32, 0xCEC);
                func_00346CD0((s16 *)(frame + 0x78), temp_s0->unk38, (f32 *) (arg0 + 0x38));
                FIELD(frame, Rot4, 0x78).v[1] += FIELD(((FIELD(arg0, u8, 0xA) * 2) + arg0), s16, 0xCFE);
                func_00603830(FIELD(frame, Rot4, 0x78), (const f32 *)(frame + 0xA0), &v.x);
                F2_func_005B3F50((s32)temp_s0, (Vec3 *) &v.x);
                FIELD((frame + 0x80), f32, 0) = (f32)FIELD(arg0, f32, 0x38);
                FIELD((frame + 0x80), f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
                FIELD((frame + 0x80), f32, 8) = (f32)FIELD(arg0, f32, 0x40);
                FIELD(arg0, f32, 0x38) = (f32)(temp_s0->unk38[0] + v.x);
                FIELD(arg0, f32, 0x3C) = (f32)(temp_s0->unk38[1] + v.y);
                FIELD(arg0, f32, 0x40) = (f32)(temp_s0->unk38[2] + v.z);
                func_001B79B0((Thing *) arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 1, 0);
                FIELD(arg0, f32, 0x38) = (f32)FIELD((frame + 0x80), f32, 0);
                FIELD(arg0, f32, 0x3C) = (f32)FIELD((frame + 0x80), f32, 4);
                FIELD(arg0, f32, 0x40) = (f32)FIELD((frame + 0x80), f32, 8);
                FIELD(arg0, u8, 0xA) += 1;
                return;
            }
            FIELD(arg0, u8, 0xA) = 5;
            return;
        }
        break;
    case 4:
        temp_v1_4 = FIELD(arg0, s16, 0x12) - 1;
        FIELD(arg0, s16, 0x12) = temp_v1_4;
        if (((s16)(temp_v1_4)) <= 0) {
            if (F2_func_006B3710(arg0, (s32)FIELD(arg0, u8, 0xC43)) != 0) {
                FIELD(arg0, s16, 0x12) = (s16)(0x3C / (s32)D_0023BF7C);
                func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *) (arg0 + 0x50));
                func_001B79B0((Thing *) arg0, 0, 0);
                FIELD((frame + 0x68), f32, 0) = (f32)FIELD(arg0, f32, 0x38);
                FIELD((frame + 0x68), f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
                FIELD((frame + 0x68), f32, 8) = (f32)FIELD(arg0, f32, 0x40);
                FIELD(arg0, f32, 0x38) = (f32)temp_s0->unk38[0];
                FIELD(arg0, f32, 0x3C) = (f32)temp_s0->unk38[1];
                FIELD(arg0, f32, 0x40) = (f32)temp_s0->unk38[2];
                func_001B79B0((Thing *) arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 3, 0);
                FIELD(arg0, f32, 0x38) = (f32)FIELD((frame + 0x68), f32, 0);
                FIELD(arg0, f32, 0x3C) = (f32)FIELD((frame + 0x68), f32, 4);
                FIELD(arg0, f32, 0x40) = (f32)FIELD((frame + 0x68), f32, 8);
                v.y = 50.0f;
                v.x = 0.0f;
                v.z = 0.0f;
                F2_func_005AF2E0(arg0, (f32 *) (arg0 + 0x50), (u8 *) &v.x, 0);
                FIELD(frame, f32, 0xA0) = 0.0f;
                FIELD(frame, s32, 0xA4) = 0;
                FIELD(frame, f32, 0xA8) = FIELD(((FIELD(arg0, u8, 0xA) * 4) + arg0), f32, 0xCEC);
                temp_v0 = FIELD(temp_s0->model, u8 *, 0x84C);
                temp_s0_2 = (f32 *)((u8 *)temp_v0 + 0x30);
                func_00346CD0((s16 *)(frame + 0x78), temp_s0_2, (f32 *) (arg0 + 0x38));
                FIELD(frame, Rot4, 0x78).v[1] += FIELD(((FIELD(arg0, u8, 0xA) * 2) + arg0), s16, 0xCFE);
                func_00603830(FIELD(frame, Rot4, 0x78), (const f32 *)(frame + 0xA0), &v.x);
                FIELD(frame, f32, 0xA0) = FIELD(temp_v0, f32, 0x30) + v.x;
                FIELD(frame, s32, 0xA4) = FIELD(temp_s0_2, s32, 4);
                FIELD(frame, f32, 0xA8) = FIELD(temp_s0_2, f32, 8) + v.z;
                func_005524F0((Thing *) arg0, (f32 *) (arg0 + 0x50), (f32 *)(frame + 0xA0), FIELD(frame, Rot4, 0x78).v, 4, 0);
                FIELD(arg0, u8, 0xA) += 1;
                return;
            }
            FIELD(arg0, u8, 0xA) = 5;
        }
        break;
    case 5:
        FIELD(arg0, s8, 8) = 1;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, u8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s16, 0xC) = (s16)(0x96 / (s32)D_0023BF7C);
        break;
    }
}


u8 *func_006A6140(s32 a, u8 *img, s32 count, s32 tbp) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a7;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2_2;
    s32 var_a3_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    s8 var_v1_2;
    u32 *var_a2;
    u8 *temp_a1;
    u8 *var_a3;
    u8 *var_s2;
    u8 *var_s4;
    u8 *var_v0_2;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_s2;
    u8 *temp_s5_2;

    u8 *var_v0_4;

    temp_s3 = D_0023BFD4;
    if (temp_s3 == 0) {
        return img;
    }
    FIELD(temp_s3, s32, 0x14) = 0x10;
    FIELD(temp_s3, s32, 0x44) = count;
    FIELD(temp_s3, s32, 0x18) = (s32)F2_D_0076A6E4;
    FIELD(temp_s3, u8 *, 0x1C) = img;
    var_s4 = FIELD(temp_s3, u8 *, 0x1C);
    memset(var_s4, 0, 4);
    var_v0 = 0;
    var_a2 = D_006FF680;
    var_a1 = 0;
    do {
loop_3:
        var_a1 += 1;
        FIELD(var_s4, u32, 0) = (u32) *var_a2;
        var_a2 = (u32 *)((u8 *)var_a2 + 4);
        var_s4 += 4;
        if (var_a1 < 0x10) {
            goto loop_3;
        }
        var_v0 += 1;
        var_a1 = 0;
    } while (var_v0 < 3);
    while (var_v0 < 0xD) {
        var_a1_2 = 1;
        FIELD(var_s4, u32, 0) = (u32)FIELD(var_a2, u32, 0);
        var_s4 += 4;
        do {
            var_a1_2 += 1;
            FIELD(var_s4, s32, 0) = (s32)FIELD(var_a2, s32, 4);
            var_s4 += 4;
        } while (var_a1_2 < 0x10);
        var_a2 = (u32 *)((u8 *)var_a2 + 8);
        var_v0 += 1;
    }
    var_a3 = D_006FF790;
loop_13:
    var_a2_2 = 0;
    if (var_v0 < 0xE) {
        do {
            var_a2_2 += 1;
            temp_a0 = *var_a3 << 0x18;
            var_a3 += 1;
            FIELD(var_s4, s32, 0) = (s32)(temp_a0 | 0xFFFFFF);
            var_s4 += 4;
        } while (var_a2_2 < 0x10);
        var_v0 += 1;
        goto loop_13;
    }
loop_17:
    var_a1_3 = 0;
    if (var_v0 < 0x10) {
        do {
            var_a1_3 += 1;
            temp_a0_2 = *var_a3 << 0x18;
            var_a3 += 1;
            FIELD(var_s4, s32, 0) = temp_a0_2;
            var_s4 += 4;
        } while (var_a1_3 < 0x10);
        var_v0 += 1;
        goto loop_17;
    }
    FIELD(temp_s3, s32, 0x38) = tbp;
    FIELD(temp_s3, s32, 0x3C) = (s32)(tbp + 0x140);
    var_s0 = 0;
    do {
        temp_a1 = var_s4;
        temp_s1 = (u8 *)(temp_s3 + (var_s0 * 4));
        FIELD(temp_s1, u8 *, 0x20) = var_s4;
        var_s4 = var_s4 + 0x8000;
        var_v0_2 = func_006A9550((u8 *) temp_s3, temp_a1);
        temp_s5 = FIELD(temp_s3, s32, 0x38);
        temp_s6 = FIELD(temp_s3, s32, 0x18);
        var_s2 = D_006FF7C0;
        while (FIELD(var_s2, s32, 4) != 0) {
            temp_a7 = FIELD(var_s2, s32, 4);
            temp_a2 = FIELD(var_s2, s32, 0);
            temp_a1_2 = FIELD(var_s2, s32, 8);
            temp_a0_3 = FIELD(var_s2, s32, 0xC);
            var_a3_2 = temp_a7 >> 6;
            var_s2 += 0x10;
            if (temp_a7 < 0) {
                var_a3_2 = (s32)(temp_a7 + 0x3F) >> 6;
            }
            if (var_a3_2 == 0) {
                var_a3_2 = 1;
            }
            var_v0_2 = (u8 *)(func_001B56E0((u32 *) var_v0_2, temp_s6 + temp_a2, temp_s5 + temp_a0_3, var_a3_2, 0x14, 0, 0, temp_a7, (s32)(s64)temp_a1_2));
        }
        FIELD(temp_s1, u8 *, 0x28) = var_v0_2;
        var_s0 += 1;
    } while (var_s0 < 2);
    func_006AA0E0();
    FIELD(temp_s3, s32, 0x30) = 0;
    var_s0_2 = 0;
    FIELD(temp_s3, s32, 0x34) = (s32)FIELD(temp_s3, s32, 0x28);
    FIELD(temp_s3, s32, 0x40) = (s32)((s32)((var_s4 - FIELD(temp_s3, s32, 0x18)) + 0x612) & ~0x3F);
    FIELD(temp_s3, s32, 0x68) = 0x7F0;
    FIELD(temp_s3, s32, 0x6C) = 0x3F0;
    FIELD(temp_s3, s32, 0x70) = 0x9D0;
    FIELD(temp_s3, s32, 0x74) = 0x5A0;
    FIELD(temp_s3, s32, 0x78) = 0x1F0;
    FIELD(temp_s3, s32, 0x7C) = -0x40;
    do {
        temp_s1_2 = (u8 *)(temp_s3 + (var_s0_2 * 4));
        temp_v1 = func_001ADEF0(1) & 0xFFFF;
        var_v0_3 = temp_v1 & 0xF;
        if (temp_v1 < 0) {
            var_v1 = var_v0_3 << 0xC;
            if (var_v0_3 != 0) {
                var_v0_3 -= 0x10;
                goto block_31;
            }
        } else {
block_31:
            var_v1 = var_v0_3 << 0xC;
        }
        FIELD(temp_s1_2, s32, 0xAC) = (s32)(var_v1 & 0xFFFF);
        temp_s5_2 = (u8 *)(temp_s3 + (var_s0_2 * 8));
        FIELD(temp_s1_2, s32, 0x42C) = 0;
        FIELD(temp_s1_2, s32, 0x4AC) = 0;
        FIELD(temp_s5_2, s32, 0x22C) = 0;
        FIELD(temp_s5_2, s32, 0x230) = 0;
        temp_v0 = func_001ADEF0(1) & 0xFFFF;
        var_v1_2 = temp_v0 & 1;
        if (temp_v0 < 0) {
            var_v0_4 = (u8 *)(temp_s3 + var_s0_2);
            if (var_v1_2 != 0) {
                var_v1_2 -= 2;
                goto block_35;
            }
        } else {
block_35:
            var_v0_4 = (u8 *)(temp_s3 + var_s0_2);
        }
        FIELD(var_v0_4, s8, 0x56C) = var_v1_2;
        FIELD(temp_s5_2, f32, 0x12C) = (f32)(0.5f * func_00191B60((F2_D_0024928C * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f));
        FIELD(temp_s5_2, f32, 0x130) = (f32)(0.5f * func_00191B70((F2_D_0024928C * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f));
        temp_s2 = (u8 *)(temp_s3 + (var_s0_2 * 2));
        FIELD(temp_s2, s8, 0x52C) = (s8)((s32)(16.0f * func_00191B60((F2_D_0024928C * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f)) + 4);
        var_s0_2 += 1;
        FIELD(temp_s2, s8, 0x52D) = (s8)((s32)(16.0f * func_00191B70((F2_D_0024928C * (f32)(func_001ADEF0(1) & 0xFFFF)) / 65536.0f)) - 8);
        FIELD(temp_s5_2, f32, 0x32C) = (f32)((f32)0x21E + (f32)FIELD(temp_s2, s8, 0x52C));
        FIELD(temp_s5_2, f32, 0x330) = (f32)(368.0f + (f32)FIELD(temp_s2, s8, 0x52D));
    } while (var_s0_2 < 0x20);
    return (u8 *)(((s32)var_s4 + 0x3F) & ~0x3F);
}

#endif

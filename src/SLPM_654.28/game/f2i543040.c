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
#include "task.h"
#include "thanatos.h"
#include "thing.h"
#include "zone.h"
s32 func_00635970(DrawObjFull *o);
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)
s32 func_0060D820(Thing *t);
s32 printf(const char *fmt, ...);

DrawObjFull *F2_func_0060F750(u8 *arg0);
DrawObjFull *func_00605D80(Thing *t);
DrawObjFull *func_006350A0(DrawObjFull *o);
ItemInfo *func_00583E30(u8 i);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
char *strcat(char *d, const char *s);
extern DrawObjFull *D_0023BDF4;
extern MsgWork *D_0023BE7C;
extern Obj250L *D_0023BDD8[2];
extern Thing D_003FFCA0[50];
extern Vec3 D_006D6320;
extern Vec3 D_006D6330;
extern Vec3 D_006D6340;
extern Vec3 D_006DD8A8;
extern Vec3 D_006DD8B8;
extern Vec3 D_006DD8C8;
extern Vec3 D_006DD8D8;
extern Vec3 D_006DD8E8;
extern Vec3 D_006DD8F8;
extern Vec3 F2_D_0071D9C0;
extern Vec4f **D_006F4CD8[];
extern char D_0070A7D0[];
extern f32 **D_006E7C50[];
extern f32 D_00239CCC;
extern f32 D_00239CD0;
extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239D30;
extern f32 D_00239D7C;
extern f32 D_00239E48;
extern f32 D_00239E70;
extern f32 D_0023A8E0;
extern f32 D_0023BEE0;
extern f32 D_0023BEE8;
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 D_006DD910[2][3];
extern f32 D_006F4DC4[];
extern f32 D_0070EED0[][3];
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern f32 F2_D_00717AD0[][3];
extern f32 F2_D_007195E0[][3];
extern f32 F2_D_00729410[];
extern s16 D_0023BECC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_006DC220[][4];
extern s16 D_006DC360[];
extern s16 D_006DC368[];
extern s16 D_006DC370[];
extern s16 D_006DC388[];
extern s16 D_006F17B0[][0x10];
extern s16 D_006F1962[9];
extern s16 D_00700090[];
extern s16 D_007074B0[][3][2];
extern s16 D_0070EE50[];
extern s16 D_0070F540[2][10];
extern s32 *D_00217084[];
extern s32 *D_006E7C30[];
extern s32 D_0023BEA4;
extern s32 D_0023BEC0;
extern s32 D_0023BED8;
extern s32 D_00387650;
extern s32 D_00389664;
extern s32 D_003AEF6C[];
extern s32 D_003AEF70[];
extern s32 D_006FB4A0[];
extern s32 F2_D_0071CE80[];
extern s8 D_0023BEC8;
extern s8 D_0023BED0[];
extern s8 D_0048C02A[];
extern u16 *D_006F4B70[];
extern u16 D_00389688[];
extern u16 D_0038968A[];
extern u16 D_0038968C[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_00389692;
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AFB4[][6];
extern u16 D_006F2250[][4];
extern u16 D_006FB590[];
extern u32 D_0023BE14;
extern u32 D_003064D0[];
extern u32 D_006D9520[];
extern u32 D_006D9530[];
extern u32 D_006E6C70[];
extern u32 F2_D_0073C200[];
extern u8 D_0023A8F0[];
extern u8 D_0023ACB0[];
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_002F88D1[];
extern u8 D_00306659[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern u8 D_00389694[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x3C];
extern u8 D_003BD5B0[][0x1F0];
extern u8 D_003E6A30[][0xC0];
extern u8 D_003E8230[][0x1170];
extern u8 D_003E8233[];
extern u8 D_004747C1[];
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
extern u8 D_006D9C50[];
extern u8 D_006D9C80[];
extern u8 D_006D9CE0[];
extern u8 D_006D9D58[];
extern u8 D_006DAE00[];
extern u8 D_006DC110[];
extern u8 D_006DC118[];
extern u8 D_006DC138[];
extern u8 D_006DC270[];
extern u8 D_006DC3E0[];
extern u8 D_006DC3E8[];
extern u8 D_006DC3F0[];
extern u8 D_006DC3F8[];
extern u8 D_006DC400[];
extern u8 D_006DC408[];
extern u8 D_006DC460[];
extern u8 D_006DD1A0[];
extern u8 D_006DD1E0[];
extern u8 D_006DD210[];
extern u8 D_006DD270[];
extern u8 D_006DD2D0[];
extern u8 D_006DD340[];
extern u8 D_006DD390[];
extern u8 D_006DD3D0[];
extern u8 D_006DD410[];
extern u8 D_006DD440[];
extern u8 D_006DD460[];
extern u8 D_006DD5E0[];
extern u8 D_006DD610[];
extern u8 D_006DD630[];
extern u8 D_006DD690[];
extern u8 D_006DD6F0[];
extern u8 D_006DD7B0[];
extern u8 D_006DD7D0[];
extern u8 D_006DD830[];
extern u8 D_006DE700[];
extern u8 D_006E5945[];
extern u8 D_006E78F4[];
extern u8 D_006F17B2[];
extern u8 D_006F17B4[];
extern u8 D_006F17BA[];
extern u8 D_006F17BC[];
extern u8 D_006F1952[];
extern u8 D_006F2780[];
extern u8 D_006F7B20[];
extern u8 D_0070AB88[];
extern u8 D_0070EF90[];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A073[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_0024B0F8[];
extern u8 F2_D_0024B0F9;
extern u8 F2_D_0024B0FA;
extern u8 F2_D_0024B0FB;
extern u8 F2_D_0024B0FC[8];
extern u8 F2_D_003466B0[];
extern u8 F2_D_00389890[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_00717378[];
extern u8 F2_D_00717AB8[];
extern u8 F2_D_00717B70[];
extern u8 F2_D_00719140[];
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern u8 F2_D_00719D20[];
extern u8 F2_D_0071BFB0[];
extern u8 F2_D_0071BFF0[];
extern u8 F2_D_0071C020[];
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
extern u8 F2_D_0071DF20[];
extern u8 F2_D_0071E7E0[];
extern u8 F2_D_0071E9C0[];
extern u8 F2_D_0071EAA0[];
extern u8 F2_D_0071EAB0[];
extern u8 F2_D_0071EB00[];
extern u8 F2_D_0071F59F;
extern u8 F2_D_00752B48[];
extern u8 F2_D_00752B58[];
extern u8 F2_D_00752B60[];
extern u8 F2_D_00752BA0[];
extern u8 F2_D_00752C80[];
extern u8 F2_D_00752E00[];
extern u8 F2_D_00752EB0[];
extern u8 F2_D_00752EE0[];
extern u8 F2_D_00752F10[];
extern u8 F2_D_00752F60[];
extern u8 F2_D_00760631[];
extern void *D_00360AE0[16][7];
extern void *D_003967EC[][15];
extern void *D_006D5C30[];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
f32 func_00191B50(f32 y, f32 x);
f32 func_00192740(s32 motion);
f32 func_005794A0(Thing *t, s8 i);
f32 func_00579870(Thing *t, s8 i);
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which);
f32 func_005A41B0(DrawObjFull *o, s32 id, u16 which);
void func_0062BAA0(Thing *arg0, s32 arg1);
f32 func_00636540(DrawObjFull *o);
f32 func_006826A0(void *k, s32 frame, s32 n, s32 *end);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_005E7280(void *s, f32 *push);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s32 F2_func_00192FC0(s32 arg1, s32 a1);
s32 F2_func_00193210(s32 arg1, f32 fparg0, s32 a1);
s32 F2_func_001AC0A0(void);
s32 F2_func_001ADB80(s32 arg0);
s32 F2_func_001CE640(void);
s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_005E9AC0(u8 *arg0);
s32 F2_func_00603C10(DrawObjFull *arg0);
s32 F2_func_00604250(DrawObjFull *arg0);
s32 F2_func_00604CE0(DrawObjFull *arg0);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_00613D80(u8 *arg0, f32 *arg1, f32 *arg2, u32 arg3);
s32 F2_func_0063DF80(void *arg0);
s32 F2_func_0068BC10(s32 arg0);
s32 func_00111AF0(s32 arg0, s32 arg1);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_00192500(FlBone *root, u16 id);
s32 func_001925C0(FlBone *root, s32 motion, u16 id);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
s32 func_00193920(void *l);
s32 func_001AB8E0(void);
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
s32 func_001B1460(void *fn, void *arg, f32 *pos);
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);
s32 func_001B9BA0(s16 frames, u32 color);
s32 func_001B9C30(s16 frames, u32 color);
s32 func_001B9EB0(void);
s32 func_00346F60(Vec3 *pos);
s32 func_0034A2F0(void);
s32 func_0034B080(s32 x);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_0054B5C0(f32 wide, f32 len, void *h, f32 *from, f32 *dir);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_00551C20(s32 id);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_0055EA60(f32 *m);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_005785B0(f32 f, u8 *t, u8 *a, void *d, u8 *k);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_005AB3C0(void *h, u8 *o, void *d, s32 *k, s32 *done);
s32 func_005B4A70(Thing *t, f32 *normal, f32 *hit, s16 turn, f32 dist);
s32 func_005BC430(void);
s32 func_005BDA70(void);
s32 func_005DDD80(Thing *t);
s32 func_005E31F0(Thing *t);
s32 func_005E6370(u32 kind);
s32 func_005F5D70(DrawObjFull *o);
s32 func_005F6DB0(DrawObjFull *o);
s32 func_00604000(Thing *t, s32 a);
s32 func_00605490(u8 ch, u8 mask);




s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_006295B0(Thing *arg0);
s32 func_0062DA50(DrawObjFull *o, DrawObjFull *p, s8 mode);


s32 func_00636E80(DrawObjFull *o);
s32 func_00636F60(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0067E360(u8 slot, void *o);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_00611600(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s8 *func_001C02F0(s32 arg0);
s8 func_00192760(s32 motion, f32 *out);
s8 func_00583720(u8 slot);
s8 func_005B8940(Thing *t);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);
s8 func_005E8180(void *s, f32 *out, s8 k);
s8 func_006062C0(Thing *t, f32 *p);
s8 func_00631060(DrawObjFull *o);
u16 func_0055D060(DrawObjFull *o, u16 m);
u16 func_00579660(Thing *t, s8 i);
u16 func_005799C0(Thing *t, s8 i);
u16 func_005A6840(DrawObjFull *o, u8 how);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u16 func_00635120(DrawObjFull *p);
u32 func_001918C0(f32 rad);
u8 F2_func_0068C420(s32 arg0);
u8 func_0034A290(void);
u8 func_00558260(DrawObjFull *o, s16 turn);
u8 func_0055C190(DrawObjFull *o, u16 layer);
u8 func_005797A0(Thing *t, s8 i);
u8 func_005A4F70(DrawObjFull *o, f32 speed, f32 w);
u8 func_005C14C0(DrawObjFull *o, u16 id);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_005A3FB0(DrawObjFull *o, s8 set);
void *func_00631920(u8 type, u8 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001B82A0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001DAD60(u8 *arg0, u8 *arg2);
void F2_func_0034DBC0(s32 arg0);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_00562110(Thing *arg0);
void F2_func_005625B0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005628D0(Thing *arg0, s32 arg1);
void F2_func_005677F0(u8 *arg0);
void F2_func_0057A000(Thing *arg0);
void F2_func_0057A480(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0057A6E0(Thing *arg0, s32 arg1);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058D260(u8 *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D640(u8 *arg0);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_005A0960(DrawObjFull *arg0);
void F2_func_005A7050(DrawObjFull *arg0, s32 arg1);
void F2_func_005A7CF0(DrawObjFull *arg0, s32 arg1);
void F2_func_005B1210(f32 *arg0, s32 arg1, s32 arg2, f32 fparg0);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B29C0(u8 *arg0);
void F2_func_005B2BF0(f32 *arg0);
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
void F2_func_005B4070(Thing *arg0, f32 fparg0);
void F2_func_005B7B10(Thing *arg0);
void F2_func_005B8020(u8 *arg0);
void F2_func_005B8F80(u8 *arg0);
void F2_func_005B90B0(Thing *arg0);
void F2_func_005C2DA0(void);
void F2_func_005DDF60(Thing *arg0);
void F2_func_005DE0C0(Thing *arg0);
void F2_func_005DFD50(Thing *arg0, f32 fparg0);
void F2_func_005E04D0(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);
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
void F2_func_0060ABC0(DrawObjFull *arg0);
void F2_func_00612870(u8 *arg0, s32 arg1);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00615DB0(u8 *arg0, f32 *arg1, u8 *arg2, f32 f0);
void F2_func_00615E80(Thing *arg0, f32 fparg0);
void F2_func_00617370(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);
void F2_func_0061AF90(DrawObjFull *arg0);
void F2_func_0061EE60(DrawObjFull *arg0);
void F2_func_00626BB0(u8 *arg0);
void F2_func_00639CF0(void *arg0, void *arg1, void *arg2, f32 fparg0, f32 fparg1);
void F2_func_0068AA40(u8 arg0, s32 arg1);
void F2_func_0068AA90(u8 arg0, s32 arg1);
void F2_func_0068BA70(s32 arg0, u8 *arg1);
void F2_func_0068BB30(s32 arg0, u8 *arg1);
void F2_func_006BAD50(void);
void func_0018D730(void);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_001AB970(u16 scenario);
void func_001AC210(void);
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
void func_001AFBB0(void);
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
void func_001B7060(f32 *pos, s32 id, s32 flag);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7290(DrawObjFull *o);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B80D0(void);
void func_001B8AC0(s32 player, s32 kind);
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
void func_003419C0(void);
void func_00341AB0(void);
void func_00341B20(void);
void func_00345480(void);
void func_00345D00(Obj250L *o);
void func_00349E20(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034A970(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0034CE90(u8 *p);
void func_00540040(void);
void func_00540260(Thing *t, u8 a);
void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_00540700(s32 row, s32 bit, s32 col);
void func_005408C0(DrawObjFull *o);
void func_00542030(Obj250L *p);
void *func_00542290(Obj250L *p);
void func_00547F30(Obj250L *p);
void func_00550220(u8 how, u8 id, DrawObjFull *o);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_0055CB90(DrawObjFull *o, MotionSet *ms, u32 motion, u16 layer, f32 start, s32 which);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_0055E580(Obj250L *p);
void func_00561160(void *obj, u16 id);
void func_00561870(void);
void func_00562F10(ItemObj *o);
void func_00565DA0(s32 frame_, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00574B40(void);
void func_00577CA0(Thing *t, u8 motion);

void func_00578250(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_0057B4E0(Thing *t);
void func_0057B950(Thing *t);
void func_0057BCE0(Thing *t);
void func_0057D650(Thing *t, u8 act, u8 step);
void func_0057DE60(Thing *t, s32 motion, f32 start);
void func_00581560(u8 i);
void func_00585300(u8 i, s8 how);
void func_00588A80(void);
void func_0058A8B0(s32 a);
void func_0058A910(void);
void func_00590B40(s32 a);
void func_005921B0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_005A3A70(DrawObjFull *o, u16 layer);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A4890(DrawObjFull *o, void *m, f32 a, f32 b, s32 a2);
void func_005A4E70(DrawObjFull *o, void *a, void *b, f32 w);
void func_005A50F0(DrawObjFull *o, s32 a);
void func_005A6630(DrawObjFull *o, u8 a);
void func_005A69B0(DrawObjFull *o, u8 a);
void func_005A74C0(void);
void func_005A8B10(Task *t);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC6E0(DrawObjFull *o);
void func_005ACBE0(void *h, f32 *wall, f32 *normal, f32 *wallNormal, u8 what);
void func_005AD5B0(Thing *t, s32 how);
void func_005ADB20(DrawObjFull *o);
void func_005ADBA0(Thing *t);
void func_005AEF10(DrawObjFull *o, f32 *pos);
void func_005B0F00(Thing *t);
void func_005B3700(Thing *t);
void func_005B4030(Thing *t);
void func_005B4140(Thing *t, u8 act, u8 step);
void func_005B4600(Thing *t, s32 motion, f32 start);
void func_005B47E0(Vec3 *v, f32 x, f32 y, f32 z);
void func_005B47F0(Thing *t);
void func_005B8FB0(DrawObjFull *o, s32 b);
void func_005B93D0(DrawObjFull *o, s32 b);
void func_005BA7D0(void);
void func_005BA810(void);
void func_005BA9D0(void);
void func_005BAB70(void);
void func_005BAC20(void);
void func_005BAD50(void);
void func_005BB840(void);
void func_005BC140(void);
void func_005BC690(void);
void func_005BC7D0(void);
void func_005BD690(void);
void func_005BF6E0(s16 unused);
void func_005C05B0(void);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_005CD660(void);
void func_005CD7F0(void);
void func_005CD890(void);
void func_005CD9E0(void);
void func_005CDA50(void);
void func_005CDB90(void);
void func_005CE080(void);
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
void func_005D4F00(Thing *t);
void func_005D8060(Thing *t);
void func_005D8780(Thing *t);
void func_005D8D50(Thing *t, s32 motion, f32 start);
void func_005D9380(Thing *t);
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
void func_005E8410(const f32 *v, f32 *acc);
void func_005ECFA0(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F23E0(Thing *t);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2F30(Thing *t);
void func_005F5480(DrawObjFull *o, u8 i);
void func_005F54D0(DrawObjFull *o, u8 i);
void func_005F8320(DrawObjFull *o);
void func_005F8560(DrawObjFull *o);
void func_005FA230(DrawObjFull *o);
void func_005FAF20(DrawObjFull *o);
void func_005FD010(DrawObjFull *o);
void func_005FD210(DrawObjFull *o);
void func_005FD460(DrawObjFull *o);
void func_005FE0F0(DrawObjFull *o);
void func_005FE8F0(DrawObjFull *o);
void func_005FED60(DrawObjFull *o);
void func_005FF150(DrawObjFull *o);
void func_00601ED0(Thing *t);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00604220(Thing *t, s16 a);
void func_00604520(Thing *t, s16 a);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00604D40(Thing *t, DrawObjFull *o, u32 c, f32 *pos, s32 npc, u8 i, f32 a, f32 b);
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i);
void func_00606150(Thing *t, s8 *s);
void func_0060E2D0(Thing *t, s32 a);
void func_0060F3F0(DrawObjFull *o);
void func_0060FBA0(DrawObjFull *o);
void func_00610AC0(DrawObjFull *o);
void func_006110B0(DrawObjFull *o);
void func_00611B80(DrawObjFull *o);
void func_00612210(DrawObjFull *o);
void func_00612710(DrawObjFull *o);
void func_00615080(DrawObjFull *o);
void func_00615840(DrawObjFull *o);
void func_00615CC0(DrawObjFull *o);
void func_006168B0(DrawObjFull *o);
void func_00617440(DrawObjFull *o);
void func_006180F0(DrawObjFull *o);
void func_00618750(DrawObjFull *o);
void func_00618F60(DrawObjFull *o);
void func_006208B0(void);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00621770(Obj250L *p, f32 r, f32 g, f32 b);
void func_00622590(Obj250L *p);
void func_00622660(Obj250L *p);
void func_00622780(Obj250L *p);
void func_00626880(Thing *arg0);
void func_006289C0(u8 *arg0);
void func_006290E0(u8 *arg0, u8 arg1, u8 arg2);
void func_00629130(u8 *arg0);
void func_00629340(s32 a0);
void func_0062CDA0(DrawObjFull *o);
void func_0062E1E0(DrawObjFull *o, s32 a);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_0062F930(DrawObjFull *o);
void func_006319F0(DrawObjFull *o);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
void func_00636770(DrawObjFull *o, u8 n);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_00639180(void);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0065A9A0(void);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_0067B2C0(void);
void func_0067E290(u8 slot);
void func_00683590(void *o, u8 n);
void func_00685470(void);
void func_00688640(void);
void func_006AB120(void);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006B9A00(void);
void func_008244F0(s32 a);

void F2_func_005440F0(u8 *arg0, u8 *arg1) {
    u8 frame[0xC0];
    s32 *temp_a0;
    s32 temp_f0;
    s32 var_a1;
    u8 *temp_v0;

    u8 *temp_v1;

    var_a1 = 0;
    do {
        temp_a0 = (s32 *)((u8 *)(u8 *)arg0 + (var_a1 * 8));
        temp_f0 = FIELD(temp_a0, s32, 0);
        temp_v0 = (u8 *)((var_a1 * 0xC) + (s32)frame);
        var_a1 += 1;
        temp_v1 = (u8 *)temp_v0 + 0x80;
        FIELD(temp_v0, f32, 0x80) = (f32)temp_f0;
        FIELD(temp_v1, f32, 4) = (f32)FIELD(temp_a0, s32, 4);
        FIELD(temp_v1, s32, 8) = 0;
    } while (var_a1 < 4);
    func_00340410((f32 *)(frame + 0x60), (const f32 *)(frame + 0x98), (const f32 *)(frame + 0x80));
    func_00340410((f32 *)(frame + 0x6C), (const f32 *)(frame + 0xA4), (const f32 *)(frame + 0x8C));
    F2_func_00344340((frame + 0xB0), (f32 *)(frame + 0x98), (f32 *)(frame + 0x60), (f32 *)(frame + 0xA4), (u8 *) (frame + 0x6C));
    FIELD(arg1, f32, 0) = (f32)FIELD(frame, f32, 0xB0);
    FIELD(arg1, f32, 4) = (f32)FIELD(arg0, s32, 0x20);
    FIELD(arg1, f32, 8) = FIELD(frame, f32, 0xB4);
}


void F2_func_00562110(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005628D0(arg0, 0x131);
        func_006050D0(arg0);
        func_001B79B0(arg0, 3, 0);
        arg0->unkE += (s16)(((s64)((s16)((s32)arg0->layers[0].unk4)) / (s32)D_0023BF7C));
        break;
    case 1:
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            F2_func_005625B0((u8 *) arg0, 4, 1);
        }
        func_0055C030((Thing *)arg0, 0.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        func_0055BC70(arg0, 150.0f, 0x131, 0.0f);
        break;
    }
}


void F2_func_0057A000(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0057A6E0(arg0, 0x12C);
        func_006050D0(arg0);
        func_001B79B0(arg0, 7, 0);
        arg0->unkE += (s16)(((s64)((s16)((s32)arg0->layers[0].unk4)) / (s32)D_0023BF7C));
        break;
    case 1:
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            F2_func_0057A480((u8 *) arg0, 4, 1);
        }
        func_0055C030((Thing *)arg0, 0.0f);
        break;
    case 5:
        arg0->act[2] = 2;
        func_0055BC70(arg0, 110.0f, 0x12C, 0.0f);
        break;
    }
}


void F2_func_0058D2D0(Thing *arg0) {
    s16 temp_v0;
    s32 var_v0;
    u8 var_v0_2;

    u8 *temp_a1;

    var_v0 = 0;
    temp_a1 = arg0->target;
    if ((temp_a1 == NULL) || (FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA)) {
        F2_func_0058D260((u8 *) arg0);
        return;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    switch (FIELD(temp_a1, u8, 0x54B)) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        var_v0 = 1;
        break;
    case 0x90:
    case 0xA0:
    case 0xB0:
        var_v0 = -1;
        break;
    }
    if (arg0->unkBE8[0] == 2) {
        if (!(arg0->unkBD4 <= 250.0f)) {
            var_v0_2 = 3;
            arg0->act[0] = 1;
            goto block_39;
        }
        arg0->act[0] = 1;
        arg0->act[1] = 2;
    } else {
        if (arg0->unkBA3 != 0) {
            if ((var_v0 == 1) && (func_005765B0(arg0, (DrawObjFull *) temp_a1, 0x3FFC, FIELD(arg0, f32, 0xBD4)) != 0)) {
                var_v0_2 = 1;
                arg0->act[0] = 2;
            } else if ((arg0->unkBE8[0] == 1) && (arg0->unkBE8[1] == 3)) {
                arg0->act[0] = 1;
                var_v0_2 = 6;
            } else if (!(arg0->unkBD4 <= FIELD(arg0, f32, 0xBD4))) {
                var_v0_2 = 3;
                arg0->act[0] = 1;
            } else {
                var_v0_2 = 6;
                arg0->act[0] = 1;
            }
            goto block_39;
        }
        if ((var_v0 == 0) && !(FIELD(temp_a1, f32, 0x3C) <= FIELD(arg0, f32, 0x184)) && (arg0->unkBD4 < 600.0f)) {
            arg0->act[0] = 2;
            var_v0_2 = 3;
            goto block_39;
        }
        if (func_005765B0(arg0, (DrawObjFull *) temp_a1, 0x3FFC, FIELD(arg0, f32, 0xBD8)) != 0) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
        } else {
            if ((arg0->unkBE8[0] == 1) && (arg0->unkBE8[1] == 3)) {
                arg0->act[0] = 1;
                var_v0_2 = 5;
            } else if (!(arg0->unkBD4 <= FIELD(arg0, f32, 0xBD8))) {
                var_v0_2 = 3;
                arg0->act[0] = 1;
            } else {
                var_v0_2 = 2;
                arg0->act[0] = 1;
            }
block_39:
            arg0->act[1] = var_v0_2;
        }
    }
    if (arg0->act[0] == 1) {
        if (((arg0->act[1] == 2) || (arg0->act[1] == 3)) && ((temp_v0 = arg0->unkBD8, ((temp_v0 < 0x2001) == 0)) || (temp_v0 < -0x2000))) {
            arg0->act[3] = arg0->act[1];
            arg0->act[0] = 1;
            arg0->act[1] = 4;
        }
    }
    F2_func_0058D640((u8 *) arg0);
    arg0->unkC36 = 1;
}


void F2_func_005A7050(DrawObjFull *arg0, s32 arg1) {
    MotionSet *temp_v0;
    ObjModel *temp_s0;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 var_f0;
    f32 var_f0_2;
    s16 *var_v0_2;
    s32 temp_a0;
    s32 temp_a0_4;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v1;
    s32 var_a2;
    s32 var_v0;
    s64 temp_s2_2;
    s64 temp_s3_2;
    s64 var_a1;
    u16 temp_a0_2;
    u16 temp_v1_2;
    u16 var_s5;
    u8 *var_a2_2;
    u8 temp_s6;
    u8 var_s4;
    u8 *temp_a0_3;

    u8 *temp_a3;

    var_s4 = arg0->unkB9B;
    temp_a0 = arg0->unkBA0;
    temp_s3 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
    if (temp_a0 & 8) {
        var_s4 = 3 & 0xFF;
    }
    if (temp_a0 & 0x60) {
        var_s4 = 0;
    }
    temp_a0_2 = FIELD(arg0, u16, 0xFC8);
    temp_s6 = FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0);
    temp_s0 = arg0->model;
    if (temp_a0_2 != 0) {
        if ((s32)temp_a0_2 >= 0) {
            var_f0 = (f32)temp_a0_2;
        } else {
            var_f0 = 2.0f * (f32)((temp_a0_2 >> 1) | (temp_a0_2 & 1));
        }
        FIELD(arg0, f32, 0xFC0) = (f32)(1.0f / var_f0);
        FIELD(arg0, f32, 0xFC4) = 0.0f;
        F2_func_00192FC0(*FIELD(temp_s0, s32 *, 0), 0);
        F2_func_00192FC0(*FIELD(temp_s0, s32 *, 0), 1);
    }
    temp_s2 = arg1 & 0xFF;
    temp_v1 = temp_s6 & 0xFFFF;
    switch (temp_s2) {
    case 0:
        func_005A4490(arg0, (s32)FIELD((D_006F17B4 + ((temp_s6 & 0xFFFF) << 5)), s16, 0), 0.0f, 0.0f);
        break;
    case 1:
        if (temp_v1 != 8) {
            func_005A4490(arg0, (s32)FIELD((D_006F17BC + (temp_v1 << 5)), s16, 0), 0.0f, 0.0f);
        } else {
            func_005A4490(arg0, (s32)FIELD((D_006F1952 + (temp_s3 * 6)), s16, 0), 0.0f, 0.0f);
        }
        break;
    }
    var_v0 = 0;
    var_a2 = 0;
    while ((var_a2 & 0xFFFF) < (s32)(u8)arg0->unk524) {
        temp_a0_3 = (u8 *)arg0 + ((var_a2 & 0xFFFF) << 5);
        temp_a3 = (u8 *)temp_a0_3 + 0x1E4;
        FIELD(arg0, f32, 0x4FC) = (f32)arg0->unk4E4[0];
        FIELD(arg0, f32, 0x500) = (f32)arg0->unk4E4[1];
        FIELD(arg0, f32, 0x504) = (f32)arg0->unk4E4[2];
        FIELD(temp_a0_3, s8, 0x1F1) = (s8)(FIELD(temp_a0_3, s8, 0x1F1) | 8);
        FIELD(temp_a0_3, s16, 0x1FC) = 2;
        FIELD(temp_a0_3, s32, 0x1F4) = 0;
        temp_f0 = (f32)arg0->unkBC8 / 8192.0f;
        FIELD(temp_a0_3, f32, 0x1F8) = temp_f0;
        if (temp_f0 < 0.0f) {
            var_v0 = 1;
            FIELD(temp_a3, f32, 0x14) = (f32)(temp_f0 * -1.0f);
        }
        var_f0_2 = FIELD(temp_a3, f32, 0x14);
        if (!(var_f0_2 <= 1.0f)) {
            var_f0_2 = 1.0f;
        }
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a3, f32, 0x14) = (f32)(1.0f - var_f0_2);
    }
    temp_a0_4 = temp_s6 & 0xFFFF;
    switch (temp_s2) {
    case 0:
        var_v0_2 = &D_006F17B0[temp_s6 & 0xFFFF][(var_v0 == 0) ? 1 : 3];
        var_s5 = (u16) *var_v0_2;
        break;
    case 1:
        if (temp_a0_4 != 8) {
            var_v0_2 = &D_006F17B0[temp_a0_4][(var_v0 == 0) ? 5 : 7];
        } else {
            var_v0_2 = &D_006F1962[(temp_s3 * 3) + ((var_v0 == 0) ? 0 : 2)];
        }
        var_s5 = (u16) *var_v0_2;
        break;
    }
    var_a2_2 = D_006F2780 + (D_006F2250[var_s5 & 0xFFFF & 0xFFF][var_s4 & 0xFF] * 8);
    var_a1 = (s8)(((s32)(FIELD(var_a2_2, u8, 0) & 0xF0) >> 4));
    if (var_a1 == 0xF) {
        var_a2_2 = D_006F2780 + ((FIELD(var_a2_2, u16, 6) + arg0->unkB98) * 8);
        var_a1 = (s8)(((s32)(*var_a2_2 & 0xF0) >> 4));
    }
    temp_s3_2 = (s16)((FIELD(var_a2_2, u16, 4) & 0xFFF));
    temp_s2_2 = (s16)((FIELD(var_a2_2, u16, 6) & 0xFFF));
    temp_v0 = func_005A3FB0(arg0, (s8)var_a1);
    func_0055CB90(arg0, temp_v0, (u32)((s16)(temp_s3_2)), 1, 0.0f, 1);
    func_0055CB90(arg0, temp_v0, (u32)((s16)(temp_s2_2)), 0, 0.0f, 1);
    temp_f12 = FIELD(arg0, f32, 0x218);
    func_0055CB30(arg0, 1, temp_f12, 1.0f - temp_f12);
    temp_f12_2 = FIELD(arg0, f32, 0x1F8);
    func_0055CB30(arg0, 0, temp_f12_2, 1.0f - temp_f12_2);
    temp_v1_2 = FIELD(arg0, u16, 0xFC8);
    if (temp_v1_2 != 0) {
        FIELD(arg0, u16, 0xFC8) = (u16)(temp_v1_2 - 1);
        FIELD(arg0, f32, 0xFC4) += FIELD(arg0, f32, 0xFC0);
        F2_func_00193210(*FIELD(temp_s0, s32 *, 0), FIELD(arg0, f32, 0xFC4), 0);
        F2_func_00193210(*FIELD(temp_s0, s32 *, 0), FIELD(arg0, f32, 0xFC4), 1);
        if (FIELD(arg0, u16, 0xFC8) == 0) {
            FIELD(arg0, f32, 0xFC4) = 0.0f;
            FIELD(arg0, f32, 0xFC0) = 0.0f;
        }
    }
}


void F2_func_005A7CF0(DrawObjFull *arg0, s32 arg1) {
    u8 frame[0x40];
    s32 var_v0;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v1;
    s32 var_s0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;

    temp_a0 = arg1 & 0xFF;
    temp_a2 = (s32) (func_001ADEF0(1) & 0xFFFF) % 3;
    var_s0 = FIELD((D_006E5945 + ((u16) arg0->unkCA8 * 0x44)), u8, 0);
    if (temp_a0 != 2) {
        temp_v1 = var_s0 & 0xFFFF;
        if (temp_a0 != 1) {
            if (temp_a0 != 0) {

            } else {
                var_s0 = FIELD(((arg0->unkBCD * 2) + (D_006F17B2 + ((var_s0 & 0xFFFF) << 5))), u16, 0);
                temp_v0 = func_005A3E60(arg0, (s32) var_s0);
                var_v0 = FIELD(temp_v0, s16, 6);
                FIELD((frame + 0x38), s16, 0) = (s16) FIELD(temp_v0, s16, 0);
                FIELD((frame + 0x38), s16, 2) = (s16) FIELD(temp_v0, s16, 2);
                FIELD((frame + 0x38), s16, 4) = (s16) FIELD(temp_v0, s16, 4);
                goto block_11;
            }
        } else {
            if (temp_v1 != 8) {
                var_s0 = FIELD(((arg0->unkBCD * 2) + (D_006F17BA + (temp_v1 << 5))), u16, 0);
                temp_v0_2 = func_005A3E60(arg0, (s32) var_s0);
                var_v0 = FIELD(temp_v0_2, s16, 6);
                FIELD((frame + 0x38), s16, 0) = (s16) FIELD(temp_v0_2, s16, 0);
                FIELD((frame + 0x38), s16, 2) = (s16) FIELD(temp_v0_2, s16, 2);
                FIELD((frame + 0x38), s16, 4) = (s16) FIELD(temp_v0_2, s16, 4);
            } else {
                var_s0 = (u16) D_006F1962[arg0->unkBCD + (temp_a2 * 3)];
                temp_v0_3 = func_005A3E60(arg0, (s32) var_s0);
                var_v0 = FIELD(temp_v0_3, s16, 6);
                FIELD((frame + 0x38), s16, 0) = (s16) FIELD(temp_v0_3, s16, 0);
                FIELD((frame + 0x38), s16, 2) = (s16) FIELD(temp_v0_3, s16, 2);
                FIELD((frame + 0x38), s16, 4) = (s16) FIELD(temp_v0_3, s16, 4);
            }
block_11:
            FIELD((frame + 0x38), s16, 6) = var_v0;
        }
        func_005A4890(arg0, (frame + 0x38), 0.0f, 10.0f, 0);
        arg0->unk520 = (s16) var_s0;
    }
}


void F2_func_005B1210(f32 *arg0, s32 arg1, s32 arg2, f32 fparg0) {
    u8 frame[0xB0];
    Vec3 v;
    Obj250L *temp_v0;
    Obj250L *temp_v0_2;

    Obj250L *temp_v0_3;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00719D20, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_00719D20, f32, 8);
    func_0018F7C0((f32 *)(frame + 0x60));
    func_00340310(0, (s16)((s16)(arg1)), 0, (f32 *)(frame + 0x60));
    temp_v0 = func_00620DB0((Mat44 *) (frame + 0x60), arg0, -1, 0x3C, 0, 0x1A193, func_00622660);
    if ((temp_v0 != NULL) && (fparg0 != 1.0f)) {
        temp_v0->unkB4[2] = fparg0;
        temp_v0->unkB4[1] = fparg0;
        temp_v0->unkB4[0] = fparg0;
        temp_v0->unk23E = 4;
        if ((D_00306590.unk1A == 0x28) && (D_00306590.unk1C == 7)) {
            temp_v0->unk23E |= 0x100;
            temp_v0->unkA8 = 0.5f;
        }
    }
    temp_v0_2 = func_00620DB0((Mat44 *) (frame + 0x60), arg0, -1, 0x3D, 0, 0x1A193, func_00622660);
    if (temp_v0_2 != NULL) {
        if (fparg0 != 1.0f) {
            temp_v0_2->unkB4[2] = fparg0;
            temp_v0_2->unkB4[1] = fparg0;
            temp_v0_2->unkB4[0] = fparg0;
            temp_v0_2->unk23E = 4;
            if ((D_00306590.unk1A == 0x28) && (D_00306590.unk1C == 7)) {
                temp_v0_2->unk23E |= 0x100;
                temp_v0_2->unkA8 = 0.5f;
            }
        }
    }
    v.z *= fparg0;
    func_00191410(&v.x, (const f32 *)(frame + 0x60));
    v.x += FIELD(arg0, f32, 0);
    v.y = FIELD(arg0, f32, 4);
    v.z += FIELD(arg0, f32, 8);
    v.y = 1.0f + func_005E5B40(&v.x, (frame + 0xAF), 0xFF);
    temp_v0_3 = func_00620DB0((Mat44 *) (frame + 0x60), &v.x, -1, 0x3E, 0, 0x1A193, func_00622780);
    if (temp_v0_3 != NULL) {
        temp_v0_3->unkC = 0xA;
        temp_v0_3->unk12 = 0x384;
        temp_v0_3->unkF0 = D_00239CCC;
        if (fparg0 != 1.0f) {
            temp_v0_3->unkB4[2] = fparg0;
            temp_v0_3->unkB4[1] = fparg0;
            temp_v0_3->unkB4[0] = fparg0;
            temp_v0_3->unk23E = 4;
        }
        if ((D_00306590.unk1A == 0x28) && (D_00306590.unk1C == 7)) {
            temp_v0_3->unk23E |= 0x100;
            temp_v0_3->unkA8 = 0.5f;
        }
    }
    if (arg2 != -1) {
        func_001B6FD0(arg0, arg2);
    }
}


void F2_func_005B2BF0(f32 *arg0) {
    u8 frame[0x30];
    Vec3 v;

    Obj250L *temp_v0;

    v.x = FIELD(arg0, f32, 0);
    v.y = 3.0f + func_005E5B40(arg0, (frame + 0x2F), 0xFF);
    v.z = FIELD(arg0, f32, 8);
    temp_v0 = func_00620DB0(NULL, &v.x, -1, 7, -1, 0x1A193, func_00622780);
    if (temp_v0 != NULL) {
        temp_v0->unk12 = 0x5A;
        temp_v0->unkF0 = D_00239CCC;
    }
}


void F2_func_005B7B10(Thing *arg0) {
    u8 frame[0x50];
    Vec3 v;
    u8 *temp_s0;

    u8 *temp_v0;

    temp_s0 = arg0->target;
    if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) == 1) {
        arg0->act[2] += 1;
        func_00340410(&v.x, (const f32 *)(FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x84C) + 0x30), arg0->pos);
        func_003405D0(20.0f / func_00341860((v.x * v.x) + (v.y * v.y) + (v.z * v.z)), (f32 *) &arg0->pushA.unk2[6], &v.x);
        temp_v0 = FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x84C);
        FIELD(&v.x, f32, 0) = FIELD(temp_v0, f32, 0x30);
        FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0, f32, 0x34);
        FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0, f32, 0x38);
        func_00346CD0((s16 *)(frame + 0x38), arg0->pos, &v.x);
        arg0->rot[1] = FIELD(frame, Rot4, 0x38).v[1];
        arg0->rot[0] = (s16)FIELD(frame, s16, 0x38);
        if ((s16)FIELD(frame, s16, 0x38) < 0) {
            arg0->rot[0] = 0x10000 - arg0->rot[0];
        }
        func_005B4600(arg0, 0xB, 0.0f);
        func_0055C4E0((Thing *)arg0);
        arg0->parts[0x21] &= 0xFE;
        switch (arg0->act[1]) {
        case 0:
            func_005A9960(arg0, 0x10, 1);
            return;
        case 1:
            arg0->unkB1E = 0;
            func_005A9960(arg0, 0x11, 1);
            break;
        }
    }
}


void F2_func_005B8020(u8 *arg0) {
    u8 frame[0x30];
    Vec3 v;
    f32 temp_f1;

    f32 temp_f1_2;

    if (FIELD(arg0, u8, 0x174) != 0xFF) {
        temp_f1 = FIELD(arg0, f32, 0x170);
        if (!(temp_f1 < FIELD(arg0, f32, 0x3C))) {
            FIELD(arg0, f32, 0x3C) = temp_f1;
        }
    }
    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    v.y += 500.0f;
    FIELD(arg0, f32, 0xD40) = func_005E5B40(&v.x, (frame + 0x2F), 0x81);
    if (FIELD(frame, u8, 0x2F) == 0x81) {
        temp_f1_2 = FIELD(arg0, f32, 0xD40);
        if (!(FIELD(arg0, f32, 0x48) <= temp_f1_2) && (FIELD(arg0, f32, 0x3C) <= temp_f1_2)) {
            F2_func_005B29C0(arg0);
        }
    }
}


void F2_func_005DFD50(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        func_00578DB0(0x30, arg0, 0x36, 0, fparg0);
        func_00578DB0(0x84, arg0, 0x36, 0, fparg0);
        break;
    case 0x65:
        F2_func_005E04D0(0x18, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x40, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x66, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x66:
        F2_func_005E04D0(0x18, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_005E04D0(0x2A, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_005E04D0(0x3C, (DrawObjFull *) arg0, 1, fparg0);
        func_00578DB0(6, arg0, 0x38, 0, fparg0);
        func_00578DB0(0x36, arg0, 0x35, 0, fparg0);
        break;
    case 0x67:
        func_00578DB0(0x12, arg0, 0x38, 0, fparg0);
        func_00578DB0(0x16, arg0, 6, 0, fparg0);
        func_00579240(0x14, arg0, 0, 0xBA, fparg0);
        break;
    case 0x68:
        F2_func_005E04D0(2, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x18, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x3C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x5E, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x69:
        func_00578DB0(0x22, arg0, 0x33, 2, fparg0);
        F2_func_005E04D0(0x52, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x6E, (DrawObjFull *) arg0, 0, fparg0);
        switch (arg0->act[0]) {
        case 2:
            func_00579240(0x2A, arg0, 0, 0xA8, fparg0);
            break;
        case 4:
        case 7:
            func_00579240(0x2A, arg0, 0, 0xAD, fparg0);
            break;
        case 1:
            if (arg0->act[1] == 6) {
                func_00579240(0x2A, arg0, 0, 0xAD, fparg0);
                return;
            }
        default:
            break;
        }
        break;
    case 0x6A:
        func_00578DB0(0x18, arg0, 0x33, 2, fparg0);
        func_00578DB0(0x1C, arg0, 6, 0, fparg0);
        F2_func_005E04D0(0x2E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x4C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x8E, (DrawObjFull *) arg0, 0, fparg0);
        func_00579240(0x1A, arg0, 0, 0xA9, fparg0);
        break;
    case 0x6B:
        func_00578DB0(8, arg0, 0x33, 2, fparg0);
        func_00578DB0(0xC, arg0, 7, 0, fparg0);
        F2_func_005E04D0(0xC, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x30, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x4C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x5A, (DrawObjFull *) arg0, 0, fparg0);
        func_00579240(0xA, arg0, 0, 0xAA, fparg0);
        break;
    case 0x6C:
        func_00578DB0(0x28, arg0, 0x37, 0, fparg0);
        func_00578DB0(0xA0, arg0, 0x33, 0, fparg0);
        func_00578DB0(0xA6, arg0, 7, 0, fparg0);
        func_00578DB0(0xB0, arg0, 0xB, 0, fparg0);
        func_00578DB0(0xCE, arg0, 0x36, 0, fparg0);
        func_00578DB0(0xF6, arg0, 0xC, 0, fparg0);
        func_00578DB0(0xF8, arg0, 0x33, 2, fparg0);
        F2_func_005E04D0(0xA6, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x12E, (DrawObjFull *) arg0, 0, fparg0);
        func_00579240(0xA4, arg0, 0, 0xAB, fparg0);
        break;
    case 0x6D:
        func_00578DB0(0xC0, arg0, 0x37, 0, fparg0);
        func_00578DB0(0x126, arg0, 7, 0, fparg0);
        func_00578DB0(0x134, arg0, 0xB, 0, fparg0);
        func_00578DB0(0x17E, arg0, 0xC, 0, fparg0);
        func_00579240(0x134, arg0, 0, 0xAC, fparg0);
        break;
    case 0x6E:
        func_00578DB0(2, arg0, 0x30, 2, fparg0);
        break;
    case 0x6F:
        func_00578DB0(2, arg0, 0x30, 2, fparg0);
        F2_func_005E04D0(0x1E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x30, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x4C, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x70:
        func_00578DB0(2, arg0, 0x30, 2, fparg0);
        F2_func_005E04D0(0x1C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x2E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x54, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x71:
        func_00578DB0(2, arg0, 0x36, 0, fparg0);
        func_00578DB0(0x70, arg0, 0x36, 0, fparg0);
        func_00578DB0(0xCE, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x12C, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x16C, arg0, 0x34, 0, fparg0);
        F2_func_005E04D0(0x184, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x25C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x294, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x2DA, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x72:
        F2_func_005E04D0(0x18, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x24, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x73:
        func_00578DB0(0x1A, arg0, 0x33, 2, fparg0);
        func_00578DB0(0x1C, arg0, 6, 0, fparg0);
        F2_func_005E04D0(0x20, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x36, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_005E04D0(0x68, (DrawObjFull *) arg0, 0, fparg0);
        func_00579240(0x1C, arg0, 0, 0xC7, fparg0);
        break;
    }
}


s32 F2_func_00604250(DrawObjFull *arg0) {
    DrawObjFull *temp_a4;
    DrawObjFull *temp_v0_3;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 var_a5;
    s32 var_v0;
    s64 temp_a0_2;
    s64 temp_s0_2;
    u32 temp_a0;
    u8 *var_a4;
    u8 *temp_s0;

    temp_s0 = (u8 *)D_00395720 + (arg0->unkCB0 << 6);
    if (arg0->unkCB0 == 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)arg0);
        return 1;
    }
    if (arg0->unkBA0 & 0x20000000) {
        var_a5 = 0;
loop_11:
        temp_a0 = var_a5 & 0xFF;
        if (temp_a0 < (u32)D_0023BE14) {
            var_v0 = var_a5 + 1;
            if (arg0->kind != temp_a0) {
                temp_a4 = &D_00476DD0[var_a5 & 0xFF];
                if ((temp_a4->unkBA0 & 0x20000000) && (arg0->unkCB0 == temp_a4->unkCB0) && ((s32)temp_a4->kind < (s32)arg0->kind)) {
                    arg0->unkBA0 &= 0xDFFFFFFF;
                }
                var_v0 = var_a5 + 1;
            }
            var_a5 = var_v0 & 0xFF;
            goto loop_11;
        }
    }
    switch (arg0->act[2]) {
    case 4:
        temp_a0_2 = (s8)(func_0067E360(arg0->unkCB0, arg0));
        if (arg0->unkBA0 & 0x20000000) {
            var_a4 = F2_D_00752B48;
        } else {
            var_a4 = F2_D_00752B58;
        }
        temp_s0_2 = (s8)(temp_a0_2);
        printf((const char *)F2_D_00752C80, D_0048BF60.unk18, arg0->kind, temp_s0_2, var_a4);
        switch (temp_s0_2) {
        case 0:
        case 4:
        case 5:
            temp_v0 = arg0->ctrl.cur & 1;
            if (temp_v0 == 0) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                return 1;
            }
            if (temp_v0 == 0) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
            } else {
                arg0->act[2] = 0;
                func_0064C620(arg0, 1);
            }
            return 1;
        case 1:
        case 2:
        case 3:
        case 6:
        default:
            arg0->act[0] = 1;
            arg0->act[1] = 0xB1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            return 1;
        }
        break;
    case 2:
        if (arg0->unkBA0 & 0x20000000) {
            if (!(FIELD(temp_s0, s32, 0x20) & 2)) {
                if (!(arg0->ctrl.cur & 1)) {
                    arg0->act[0] = 1;
                    arg0->act[1] = 0xB1;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    func_00635920(arg0);
                    return 1;
                }
                if (F2_func_0068BC10((s32)FIELD(temp_s0, u8, 3)) != 0) {
                    arg0->act[2] = 5;
                    func_0064C620(arg0, 1);
                    return 1;
                }
                return 1;
            }
            arg0->unkC--;
            if (((s16)(arg0->unkC)) <= 0) {
                arg0->act[2] = 3;
                func_0064C620(arg0, 1);
                return 1;
            }
            if (!(arg0->unkC40[2] <= 50.0f)) {
                arg0->act[2] = 3;
                func_0064C620(arg0, 1);
                return 1;
            }
            return 0;
        }
        temp_v0_3 = F2_func_0060F750((u8 *) arg0);
        if (temp_v0_3 == NULL) {
            if (!(arg0->ctrl.cur & 1)) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                return 1;
            }
            if (F2_func_0068BC10((s32)arg0->unkCB0) != 0) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
            }
            return 1;
        }
        if (temp_v0_3->unk54F != 8) {
            arg0->act[0] = 1;
            arg0->act[1] = 0xB1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            return 1;
        }
        temp_v0_4 = FIELD(temp_s0, s32, 0x20) & 2;
        if (temp_v0_4 == 0) {
            if (!(arg0->ctrl.cur & 1)) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                return 1;
            }
            return 1;
        }
        if ((temp_v0_4 != 0) && ((s32)FIELD(FIELD(temp_s0, u8 *, 0x2C), u8, 8) >= 2)) {
            if (!(arg0->ctrl.cur & 1)) {
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                return 1;
            }
            return 1;
        }
    default:
        return 0;
    }
}


s32 F2_func_00604CE0(DrawObjFull *arg0) {
    s32 temp_v0;

    if ((arg0->type == 0) && (func_0061D9A0(arg0) != 0)) {
        return 1;
    }
    if ((u32) arg0->unkBAC >= (u32) D_006E6C70[arg0->unkB98]) {
        arg0->unkBA0 |= 0x140;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 9;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        arg0->unk4E4[0] = 0.0f;
        arg0->unk4E4[1] = 0.0f;
        arg0->unk4E4[2] = 0.0f;
        return 1;
    }
    temp_v0 = arg0->act[2];
    if (temp_v0 == 0) {
        arg0->unkCDD = 0x28;
        goto block_10;
    }
    if ((s32) temp_v0 < 0xA) {
        if (((s8)(func_00631060(arg0))) <= 0) {
            arg0->unkCDD = 0x28;
            arg0->act[2] = 0xA;
            func_0064C620(arg0, 1U);
            return 1;
        }
block_10:

        return 0;
    }
    return 0;
}


void F2_func_0060ABC0(DrawObjFull *arg0) {
    DrawObjFull *temp_s0;
    f32 temp_f1;
    f32 var_f20;
    s32 temp_a0;
    s32 var_a0;
    s32 var_s1;
    s32 var_v1;
    u32 var_a4;
    u8 *var_a3;
    u8 *var_a3_2;
    u8 *var_a3_3;
    u8 temp_a1;
    u8 var_v1_2;

    u8 *temp_s2;

    arg0->unk54A |= 0xD;
    temp_s2 = (u8 *)D_00395720 + ((arg0->unkCB0 & 0x1F) << 6);
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
        func_0055C520((Thing *)arg0);
        func_005A4880(arg0, 0.0f, 0.0f, D_006DC388);
        func_0055C4E0((Thing *)arg0);
    }
    if ((FIELD(temp_s2, s8, 0) == 0) || (temp_a0 = FIELD(temp_s2, s32, 0x20), ((temp_a0 & 1) == 0)) || (FIELD(temp_s2, u8 *, 0x2C) == NULL)) {
        arg0->unkBA0 &= 0xDFFFFFFF;
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)arg0);
        return;
    }
    if (!(temp_a0 & 2)) {
        arg0->unk54A &= 0xFFFE;
    }
    var_a4 = 0;
    var_f20 = F2_D_00729410[arg0->unkB98];
    do {
        if ((arg0->kind != var_a4) && (FIELD(temp_s2, u8, 0x27) & (1 << var_a4))) {
            var_f20 = 2.0f;
        }
        var_a4 += 1;
    } while (var_a4 < 4);
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->unk54F = 8;
        arg0->unkD10[0] = 1;
        func_00635950(arg0);
        arg0->act[2] += 1;
        NO_STEP(arg0);
        if (arg0->unkBA0 & 0x20000000) {
            var_a3 = F2_D_00752B48;
        } else {
            var_a3 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752EB0, D_0048BF60.unk18, arg0->kind, var_a3);
        F2_func_0068BA70((s32)arg0->unkCB0, (u8 *) arg0);
        break;
    case 1:
        arg0->act[2] = temp_a1 + 1;
        temp_f1 = 50.0f / (1.25f * var_f20);
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_a0 = (s32)temp_f1;
        } else {
            var_a0 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        arg0->unkC = (s16)var_a0;
        arg0->unkC40[2] = 0.0f;
        var_s1 = 0;
        if (arg0->unkBA0 & 0x20000000) {
            func_0055C520((Thing *)arg0);
            func_005A4880(arg0, 0.0f, 10.0f, D_006DC388);
            func_0055C4E0((Thing *)arg0);
        } else {
            while ((u32)(var_s1 & 0xFF) < (u32)D_0023BE14) {
                temp_s0 = &D_00476DD0[var_s1 & 0xFF];
                var_v1 = var_s1 + 1;
                if (temp_s0->unkBA0 & 0x20000000) {
                    if (arg0->unkCB0 == temp_s0->unkCB0) {
                        func_0055C520((Thing *)arg0);
                        func_005A4880(arg0, temp_s0->unk1E4, 10.0f, D_006DC388);
                        func_0055C4E0((Thing *)arg0);
                    }
                    var_v1 = var_s1 + 1;
                }
                var_s1 = var_v1 & 0xFF;
            }
            NO_STEP(arg0);
        }
        break;
    case 2:
    case 4:
        func_0055C030((Thing *)arg0, var_f20);
        arg0->unkC40[2] += var_f20;
        break;
    case 3:
        NO_STEP(arg0);
        if (arg0->unkBA0 & 0x20000000) {
            var_a3_2 = F2_D_00752B48;
        } else {
            var_a3_2 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752EE0, D_0048BF60.unk18, arg0->kind, var_a3_2, var_a4);
        F2_func_0068BB30((s32)arg0->unkCB0, (u8 *) arg0);
        var_v1_2 = 4;
        arg0->act[2] = var_v1_2;
        break;
    case 5:
        var_v1_2 = 1;
        if (func_001AF540(arg0) == 1) {
            if (arg0->unkBA0 & 0x20000000) {
                var_a3_3 = F2_D_00752B48;
            } else {
                var_a3_3 = F2_D_00752B58;
            }
            printf((const char *)F2_D_00752F10, D_0048BF60.unk18, arg0->kind, var_a3_3, var_a4);
            func_0067E290(arg0->unkCB0);
            var_v1_2 = 1;
        }
        arg0->act[2] = var_v1_2;
        break;
    }
    if (!(FIELD(temp_s2, s32, 0x20) & 2) || (FIELD(FIELD(temp_s2, u8 *, 0x2C), u8, 8) != 1)) {
        NO_STEP(arg0);
    }
}


s32 F2_func_00611600(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    s64 temp_v0;
    s64 var_a2;

    s64 var_v0;

    var_a2 = arg2;
    temp_v1 = ((arg1 & 0xFFFF) - ((s16)(arg0))) & 0xFFFF;
    if (temp_v1 == 0) {
        return 0;
    }
    if (temp_v1 >= 0x8000) {
        temp_v0 = (s16)(var_a2);
        if (temp_v0 < temp_v1) {
            var_v0 = (s64)(temp_v0 * -0x1000000000000) >> 0x30;
        } else {
            var_v0 = -1;
        }
        return var_v0;
    }
    if (((s16)(var_a2)) >= temp_v1) {
        var_a2 = 1;
    }
    return var_a2;
}


s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0) {
    u8 frame[0xB0];
    Vec3 v;
    s16 *var_a1;
    f32 var_f20;
    s32 temp_v0;
    s32 var_a0;
    s32 var_s0;

    u8 *var_a2;

    if (arg2 == 0) {
        
                return 0;
    }
    if (arg1->type == 0) {
        if (arg1->unkBA0 & 0x8DC8) {
            
                    return 0;
        }
        if (func_00634640(arg1, 0) != 0) {
            
                    return 0;
        }
        if (arg1->unkBA0 & 8) {
            
                    return 0;
        }
        if (func_00636F60(arg1) != 0) {
            
                    return 0;
        }
        if (!(arg1->unkCE8 & 0xFF000000)) {
            
                    return 0;
        }
        goto block_15;
    }
block_15:
    var_a1 = (s16 *)(frame + 0x60);
    var_a0 = 8;
    var_a2 = FIELD((((arg3 & 0xFF) * 4) + (u8 *)arg0->model), u8 *, 0x820);
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_a2, s32, 4);
        FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
        FIELD(var_a1, s32, 4) = temp_v0;
        var_a1 = (s16 *)((u8 *)var_a1 + 8);
    } while (var_a0 > 0);
    v.x = FIELD(frame, f32, 0x90);
    v.y = FIELD(frame, f32, 0x94);
    v.z = FIELD(frame, f32, 0x98);
    switch (arg1->type) {
    case 0:
        var_f20 = func_005794A0(arg0, (s8)arg1->kind);
        break;
    case 1:
        var_f20 = func_00579870(arg0, (s8)arg1->kind);
        break;
    default:
        var_f20 = arg0->unkBD4;
        break;
    }
    if (!(fparg0 < var_f20)) {
        var_s0 = F2_func_00613D80((u8 *) arg0, &v.x, arg0->unkC44, arg2) & 0xFFFF;
        if (var_s0 & 0x8000) {
            if (!(var_f20 > 300.0f) && (arg1->unkBA0 & 0x800)) {
                return var_s0;
            }
            if (arg1->type != 0) {
                if (func_00549860(arg0->pos, arg1->unk38, 0x4FFFF, 0, (s32 *)(frame + 0xAC)) == 1) {
                    var_s0 = 0;
                }
                return var_s0;
            }
            return (func_005797A0(arg0, (s8)arg1->kind) & 0xFF) ? 0 : var_s0;
        }

        return 0;
    }
    return 0;
}


void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    s32 sp7C[0x10];         /* (what is known: its address is handed on) */
    DrawObjFull *temp_s2;
    f32 temp_f0;
    s32 var_a1;
    s32 var_v1;
    s64 temp_s0;
    s64 var_s0;

    s8 var_s1;

    var_s1 = 0;
    sp7C[0] = arg2;
    var_s0 = (s64)0 << 0x38;
    do {
        temp_s0 = var_s0 >> 0x38;
        temp_s2 = &D_00476DD0[temp_s0];
        var_v1 = temp_s0 * 2;
        if (func_00634640(temp_s2, 0) == 0) {
            if ((temp_s2->unkBA0 & 0x400) || (temp_s2->unk54F == 0xA) || (temp_s2->unkBA0 & 8) || (temp_s2->unkBA0 & 0x1C8) || (temp_s2->unkBA0 & 0x8000) || (temp_s2->unkBA4 & 0x10000) || !(temp_s2->unkCE8 & 0x0FF00000)) {
                var_v1 = temp_s0 * 2;
                goto block_10;
            }
            if ((temp_s2->unk1E2 != arg0->scenario) || (temp_s2->visible == 0)) {
                if (arg0->unkB9A != 0) {
                    temp_f0 = func_005794A0(arg0, var_s1);
                    if (!(temp_f0 >= 2.1474836e9f)) {
                        var_a1 = (s32)temp_f0;
                    } else {
                        var_a1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                    }
                    func_006054B0(arg0, (u32)var_a1, arg0->unkC8A, 0, var_s1 & 0xFF);
                } else {
                    arg0->unkBF8[temp_s0] = 0;
                }
            } else {
                func_00604D40(arg0, temp_s2, arg1, (f32 *) sp7C, 0, var_s1 & 0xFF, fparg0, fparg1);
            }
        } else {
block_10:
            FIELD(((u8 *)arg0 + var_v1), s16, 0xC00) = 0;
        }
        var_s1 = (s8)((s8)((var_s1 + 1)));
        var_s0 = (s64)(s64)var_s1 << 0x38;
    } while (var_s1 < 4);
}


void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1) {
    s32 sp6C[0x10];         /* (what is known: its address is handed on) */
    DrawObjFull *temp_s1;
    f32 temp_f0;
    s32 var_a1;
    s32 var_v1;
    s64 temp_a2;

    s64 var_s0;

    var_s0 = 0;
    sp6C[0] = arg2;
loop_16:
    temp_a2 = (s8)(var_s0);
    if (temp_a2 < 0xA) {
        temp_s1 = (DrawObjFull *)((u8 *)D_003E8230 + (temp_a2 * 0x1180));
        var_v1 = temp_a2 * 2;
        if (temp_s1->active != 0) {
            if (temp_s1->unkBA0 & 0x20) {
                var_v1 = temp_a2 * 2;
                goto block_4;
            }
            if ((temp_s1->unk1E2 != arg0->scenario) || (temp_s1->visible == 0)) {
                if (arg0->unkB9A != 0) {
                    temp_f0 = func_00579870(arg0, (s8)var_s0);
                    if (!(temp_f0 >= 2.1474836e9f)) {
                        var_a1 = (s32)temp_f0;
                    } else {
                        var_a1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                    }
                    func_006054B0(arg0, (u32)var_a1, arg0->unkC8A, 1, var_s0 & 0xFF);
                } else {
                    FIELD(((u8 *)arg0 + (temp_a2 * 2)), s16, 0xC14) = 0;
                }
                var_s0 = (s8)((var_s0 + 1));
                goto loop_16;
            }
            if (func_00634640(temp_s1, 0) == 0) {
                func_00604D40(arg0, temp_s1, arg1, (f32 *) sp6C, 1, var_s0 & 0xFF, fparg0, fparg1);
                var_s0 = (s8)((var_s0 + 1));
                goto loop_16;
            }
        } else {
block_4:
            FIELD(((u8 *)arg0 + var_v1), s16, 0xC14) = 0;
            var_s0 = (s8)((var_s0 + 1));
            goto loop_16;
        }
    }
}


void F2_func_00615E80(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        if (arg0->unk4 != 1) {
            func_00578DB0(0x36, arg0, 0x35, 3, fparg0);
            func_00578DB0(0x9A, arg0, 0x35, 3, fparg0);
        }
        break;
    case 0x65:
        func_00578DB0(0x48, arg0, 0, 2, fparg0);
        func_00578DB0(0x5C, arg0, 0, 2, fparg0);
        break;
    case 0x68:
        func_00578DB0(0x12, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x14, arg0, 0, 2, fparg0);
        func_00578DB0(0x50, arg0, 0, 2, fparg0);
        func_00578DB0(0x9D, arg0, 0, 2, fparg0);
        break;
    case 0x69:
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        func_00578DB0(0x38, arg0, 0, 2, fparg0);
        func_00578DB0(0x74, arg0, 0, 2, fparg0);
        func_00578DB0(0x7A, arg0, 0, 2, fparg0);
        func_00578DB0(0xA8, arg0, 0, 2, fparg0);
        F2_func_00617370(0x1A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x38, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x74, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x7A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xA8, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x6A:
        func_00578DB0(4, arg0, 0, 2, fparg0);
        func_00578DB0(0x26, arg0, 0, 2, fparg0);
        func_00578DB0(0x3A, arg0, 0, 2, fparg0);
        func_00578DB0(0x46, arg0, 0, 2, fparg0);
        func_00578DB0(0x5A, arg0, 0, 2, fparg0);
        break;
    case 0x6B:
        func_00578DB0(0x2C, arg0, 0, 2, fparg0);
        func_00578DB0(0x5A, arg0, 0, 2, fparg0);
        func_00578DB0(0x74, arg0, 0, 2, fparg0);
        func_00578DB0(0xA2, arg0, 0, 2, fparg0);
        func_00578DB0(0xC2, arg0, 0, 2, fparg0);
        F2_func_00617370(1, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x96:
        func_00578DB0(0x10, arg0, 0, 2, fparg0);
        func_00578DB0(0x3E, arg0, 0, 2, fparg0);
        func_00578DB0(0x4C, arg0, 0, 2, fparg0);
        func_00578DB0(0x6E, arg0, 0, 2, fparg0);
        func_00578DB0(0x82, arg0, 0, 2, fparg0);
        func_00578DB0(0xAC, arg0, 0, 2, fparg0);
        func_00578DB0(0xBC, arg0, 0, 2, fparg0);
        F2_func_00617370(0x10, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x3E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x4C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x6E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x82, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xAC, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xBC, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x97:
        func_00578DB0(4, arg0, 0, 2, fparg0);
        func_00578DB0(0xE, arg0, 0, 2, fparg0);
        func_00578DB0(0x1E, arg0, 0, 2, fparg0);
        func_00578DB0(0x28, arg0, 0, 2, fparg0);
        F2_func_00617370(4, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0xE, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x1E, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x28, (DrawObjFull *) arg0, 1, fparg0);
        break;
    case 0x98:
        func_00578DB0(0xE, arg0, 0, 2, fparg0);
        func_00578DB0(0x18, arg0, 0, 2, fparg0);
        func_00578DB0(0x20, arg0, 0, 2, fparg0);
        func_00578DB0(0x2E, arg0, 0, 2, fparg0);
        func_00578DB0(0x46, arg0, 0, 2, fparg0);
        func_00578DB0(0x5E, arg0, 0, 2, fparg0);
        func_00578DB0(0x20, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x4A, arg0, 0x35, 3, fparg0);
        F2_func_00617370(0xE, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x18, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x20, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x2E, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x46, (DrawObjFull *) arg0, 1, fparg0);
        F2_func_00617370(0x5E, (DrawObjFull *) arg0, 1, fparg0);
        break;
    case 0x99:
    case 0x9A:
        func_00578DB0(0x1E, arg0, 0, 2, fparg0);
        func_00578DB0(0x2A, arg0, 0, 2, fparg0);
        func_00578DB0(0x3C, arg0, 0, 2, fparg0);
        func_00578DB0(0x4A, arg0, 0, 2, fparg0);
        func_00578DB0(0x60, arg0, 0, 2, fparg0);
        func_00578DB0(0x78, arg0, 0, 2, fparg0);
        func_00578DB0(0x8C, arg0, 0, 2, fparg0);
        func_00578DB0(0x20, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x60, arg0, 0x35, 3, fparg0);
        F2_func_00617370(0x1E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x2A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x3C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x4A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x60, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x78, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x8C, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x9B:
        func_00578DB0(0x36, arg0, 0, 2, fparg0);
        func_00578DB0(0x4C, arg0, 0, 2, fparg0);
        func_00578DB0(0x7C, arg0, 0, 2, fparg0);
        func_00578DB0(0x96, arg0, 0, 2, fparg0);
        func_00578DB0(0xB4, arg0, 0, 2, fparg0);
        func_00578DB0(0xEA, arg0, 0, 2, fparg0);
        func_00578DB0(0xF6, arg0, 0, 2, fparg0);
        func_00578DB0(0x126, arg0, 0, 2, fparg0);
        func_00578DB0(0x13A, arg0, 0, 2, fparg0);
        func_00578DB0(0x168, arg0, 0, 2, fparg0);
        func_00578DB0(0x178, arg0, 0, 2, fparg0);
        func_00578DB0(0x192, arg0, 0, 2, fparg0);
        func_00578DB0(0x19A, arg0, 0, 2, fparg0);
        func_00578DB0(0x1A8, arg0, 0, 2, fparg0);
        func_00578DB0(0x28, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x60, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x9C, arg0, 0x35, 3, fparg0);
        func_00578DB0(0xC0, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x150, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x19E, arg0, 0x35, 3, fparg0);
        F2_func_00617370(0x126, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x19E, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0x9D:
    case 0x9E:
        func_00578DB0(0x18, arg0, 0, 2, fparg0);
        func_00578DB0(0x26, arg0, 0, 2, fparg0);
        func_00578DB0(0x3A, arg0, 0, 2, fparg0);
        func_00578DB0(0x3C, arg0, 0, 2, fparg0);
        func_00578DB0(0x56, arg0, 0, 2, fparg0);
        func_00578DB0(0x5E, arg0, 0, 2, fparg0);
        func_00578DB0(0x7C, arg0, 0, 2, fparg0);
        func_00578DB0(0x7E, arg0, 0, 2, fparg0);
        F2_func_00617370(0x18, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x26, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x3A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x3C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x56, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x5E, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x7C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x7E, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0xC9:
        func_00578DB0(0x26, arg0, 5, 0, fparg0);
        func_00578DB0(0x5C, arg0, 5, 0, fparg0);
        func_00578DB0(0x1E, arg0, 0, 2, fparg0);
        func_00578DB0(0x6E, arg0, 0, 2, fparg0);
        func_00578DB0(0xC2, arg0, 0, 2, fparg0);
        break;
    case 0xCA:
        func_00578DB0(0x28, arg0, 0, 2, fparg0);
        func_00578DB0(0x34, arg0, 0, 2, fparg0);
        func_00578DB0(0x4A, arg0, 0, 2, fparg0);
        func_00578DB0(0x5A, arg0, 0, 2, fparg0);
        func_00578DB0(0x74, arg0, 0, 2, fparg0);
        func_00578DB0(0x9C, arg0, 0, 2, fparg0);
        func_00578DB0(0xBA, arg0, 0, 2, fparg0);
        func_00578DB0(0xD0, arg0, 0, 2, fparg0);
        F2_func_00617370(0x28, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0x34, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0x4A, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0x5A, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0x74, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0x9C, (DrawObjFull *) arg0, 2, fparg0);
        F2_func_00617370(0xBA, (DrawObjFull *) arg0, 2, fparg0);
        func_00579240(0x1C, arg0, 0, 0xBC, fparg0);
        func_00579240(0x26, arg0, 0, 0xBE, fparg0);
        func_00579240(0x3A, arg0, 0, 0xBB, fparg0);
        func_00579240(0x48, arg0, 0, 0xBD, fparg0);
        func_00579240(0x62, arg0, 0, 0xBC, fparg0);
        func_00579240(0x68, arg0, 0, 0xBE, fparg0);
        func_00579240(0x88, arg0, 0, 0xBB, fparg0);
        func_00579240(0x92, arg0, 0, 0xBD, fparg0);
        break;
    case 0xCD:
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        func_00578DB0(0x32, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x3A, arg0, 0, 2, fparg0);
        func_00578DB0(0x5E, arg0, 0, 2, fparg0);
        func_00578DB0(0x64, arg0, 0, 2, fparg0);
        func_00578DB0(0x82, arg0, 0, 2, fparg0);
        F2_func_00617370(0x5E, (DrawObjFull *) arg0, 2, fparg0);
        break;
    case 0xCE:
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x3C, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x62, arg0, 0, 2, fparg0);
        func_00578DB0(0x70, arg0, 2, 0, fparg0);
        if (arg0->unk4 == 1) {
            F2_func_00617370(0x70, (DrawObjFull *) arg0, 3, fparg0);
            return;
        }
        F2_func_00617370(0x70, (DrawObjFull *) arg0, 2, fparg0);
        break;
    case 0xCF:
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x20, arg0, 0x33, 0, fparg0);
        func_00578DB0(0x38, arg0, 0, 2, fparg0);
        func_00578DB0(0x48, arg0, 2, 0, fparg0);
        F2_func_00617370(0x48, (DrawObjFull *) arg0, 2, fparg0);
        break;
    case 0xDC:
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        func_00578DB0(0x2A, arg0, 0, 2, fparg0);
        func_00578DB0(0x34, arg0, 0, 2, fparg0);
        func_00578DB0(0x4E, arg0, 5, 0, fparg0);
        func_00578DB0(0x6C, arg0, 5, 0, fparg0);
        func_00578DB0(0x9A, arg0, 0, 2, fparg0);
        func_00578DB0(0xB2, arg0, 0, 2, fparg0);
        func_00578DB0(0xDC, arg0, 0, 2, fparg0);
        F2_func_00617370(0x12, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x1C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x2A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x34, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x9A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xB2, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xDC, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0xDD:
        func_00578DB0(1, arg0, 0x30, 2, fparg0);
        func_00578DB0(0x1A, arg0, 0, 2, fparg0);
        func_00578DB0(0x20, arg0, 0, 2, fparg0);
        func_00578DB0(0x34, arg0, 0, 2, fparg0);
        func_00578DB0(0x46, arg0, 0, 2, fparg0);
        func_00578DB0(0x58, arg0, 0, 2, fparg0);
        func_00578DB0(0x6A, arg0, 0, 2, fparg0);
        F2_func_00617370(2, (DrawObjFull *) arg0, 1, fparg0);
        break;
    case 0xDE:
        func_00578DB0(0x12, arg0, 0, 2, fparg0);
        func_00578DB0(0x1C, arg0, 0, 2, fparg0);
        func_00578DB0(0x2A, arg0, 0, 2, fparg0);
        func_00578DB0(0x34, arg0, 0, 2, fparg0);
        func_00578DB0(0xB2, arg0, 0, 2, fparg0);
        func_00578DB0(0xB8, arg0, 5, 0, fparg0);
        func_00578DB0(0xCA, arg0, 0, 2, fparg0);
        func_00578DB0(0xEA, arg0, 0, 2, fparg0);
        func_00578DB0(0x104, arg0, 0, 2, fparg0);
        F2_func_00617370(0x12, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x1C, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x2A, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x34, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xB2, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xCA, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0xEA, (DrawObjFull *) arg0, 0, fparg0);
        F2_func_00617370(0x104, (DrawObjFull *) arg0, 0, fparg0);
        break;
    case 0xE0:
        func_00578DB0(1, arg0, 0x30, 2, fparg0);
        func_00578DB0(0x58, arg0, 0, 2, fparg0);
        func_00578DB0(0x70, arg0, 0, 2, fparg0);
        func_00578DB0(0x96, arg0, 0, 2, fparg0);
        func_00578DB0(0xA6, arg0, 0, 2, fparg0);
        func_00578DB0(0xB4, arg0, 0, 2, fparg0);
        break;
    case 0x133:
        func_00578DB0(0x3C, arg0, 0x32, 0, fparg0);
        func_00578DB0(0x9E, arg0, 4, 0, fparg0);
        func_00578DB0(0xB4, arg0, 4, 0, fparg0);
        F2_func_00617370(0x9E, (DrawObjFull *) arg0, 2, fparg0);
        break;
    case 0x134:
        func_00578DB0(0x32, arg0, 0x35, 3, fparg0);
        func_00578DB0(0x8A, arg0, 0x35, 3, fparg0);
        break;
    }
}


void F2_func_00617370(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0) {
    if (func_00543460(arg1, 0, (f32)arg0, fparg0) != 0) {
        func_0058EC30((f32)(1 << arg2), 0, 0, 6);
    }
}


void F2_func_0061AF90(DrawObjFull *arg0) {
    Vec3 v2;
    Vec3 v;
    Thing *var_s1;
    u8 temp_a0;
    u8 temp_s0;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = arg0->act[2];
    arg0->unk54A |= 0x19;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)arg0);
        return;
    }
    if (arg0->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (arg0->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            arg0->act[2] = 0xFF;
        }
        if (arg0->act[2] < 5) {
            if (arg0->type == 0) {
                if (var_s1->unkC26 != arg0->kind) {
                    arg0->act[2] = 0xFF;
                }
            }
            if (func_0060D820(var_s1) != 0) {
                if (arg0->unkB1E == 6) {
                    goto block_13;
                }
            } else {
block_13:
                arg0->act[2] = 0xFF;
            }
        }
    }
    if (arg0->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(arg0, 1);
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->act[2] = temp_a0 + 1;
        arg0->unk54F = 0xB0;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkB22 = 0;
        arg0->unkB1E = 0;
        arg0->unkB9D[2] = 0;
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
            func_0055C4E0((Thing *)arg0);
            return;
        }
        arg0->unkB24 = temp_v0;
        arg0->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)arg0->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = arg0;
        FIELD(temp_v0, s8, 0xB38) = 0x11;
        NO_STEP(arg0);
        break;
    case 1:
        arg0->act[2] = temp_a0 + 1;
    case 2:
        arg0->act[2] += 1;
        arg0->unkE = 0;
        arg0->unk10 = 0;
        func_0055C520((Thing *)arg0);
        func_005A4880(arg0, 0.0f, 20.0f, (s16 *)(F2_D_0071E7E0 + ((u8)arg0->unkB99 * 0x18)));
        FIELD(&v2.x, s64, 0) = (s64)FIELD(F2_D_0071EAA0, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(F2_D_0071EAA0, f32, 8);
        func_00191410(&v2.x, var_s1->mtx);
        v2.x += var_s1->mtx[0xC];
        v2.y += var_s1->mtx[0xD];
        v2.z += var_s1->mtx[0xE];
        arg0->unkC40[0] = arg0->unk38[0];
        arg0->unkC40[1] = arg0->unk38[1];
        arg0->unkC40[2] = arg0->unk38[2];
        arg0->unkC34[0] = FIELD(&v2.x, f32, 0);
        arg0->unkC34[1] = FIELD(&v2.x, f32, 4);
        arg0->unkC34[2] = FIELD(&v2.x, f32, 8);
        arg0->unk10 = 8;
        func_00634420(arg0->unk38, arg0->unkC40, arg0->unkC34, (f32)(8 - arg0->unk10), 8.0f);
        if (arg0->unk10 != 0) {
            arg0->unk10--;
        }
        func_0055C4E0((Thing *)arg0);
        break;
    case 3:
        func_00634420(arg0->unk38, arg0->unkC40, arg0->unkC34, (f32)(8 - arg0->unk10), 8.0f);
        if (arg0->unk10 != 0) {
            arg0->unk10--;
        }
        if (arg0->unkE != 0) {
            arg0->unkE--;
            arg0->unk92 += arg0->unkC4E;
        } else if (func_00543460(arg0, 0, 0.0f, 1.0f) != 0) {
            arg0->unkE = (D_00306590.unkC == 0) ? 0xA : 5;
            arg0->unkC4E = (s16)((s64)((s16)((((var_s1->rot[1] + 0x8000) & 0xFFFF) - (u16)arg0->unk92))) / (s16)arg0->unkE);
        }
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) == 2) {
            func_00636770(arg0, 0x1E);
            arg0->act[2] += 1;
        }
        break;
    case 4:
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) == 2) {
            func_00636770(arg0, 0x1F);
        }
        if (arg0->unkB1E == 0x63) {
            arg0->unkB1E = 0;
            if (arg0->unk544 >= 2) {
                arg0->act[2] = 5;
                return;
            }
            arg0->act[2] = 7;
            arg0->unk54A |= 2;
            func_0055C520((Thing *)arg0);
            func_005A4880(arg0, 0.0f, 0.0f, (s16 *)(F2_D_0071E7E0 + ((((u8)arg0->unkB99 * 3) + 1) * 8)));
            func_001B7290(arg0);
            FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071EAB0, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071EAB0, f32, 8);
            func_00191410(&v.x, var_s1->mtx);
            arg0->unk38[0] = v.x + var_s1->mtx[0xC];
            arg0->unk38[1] = v.y + var_s1->mtx[0xD];
            arg0->unk38[2] = v.z + var_s1->mtx[0xE];
            arg0->unk92 = var_s1->rot[1] + 0x8000;
        }
        break;
    case 5:
        arg0->act[2] = temp_a0 + 1;
        var_s1->unkB1E = 4;
        func_0055C520((Thing *)arg0);
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_0071E7E0 + ((((u8)arg0->unkB99 * 3) + 2) * 8)));
        break;
    case 6:
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
            arg0->unk54F = 0;
            arg0->unk548 &= ~1;
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 1;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *)arg0);
        }
        break;
    case 7:
        arg0->unk54A |= 2;
        if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 8:
        arg0->unk54A |= 2;
        arg0->unk544 = 0;
        arg0->unkBA0 |= 0x140;
        func_005C5A90(arg0, 0);
        arg0->unk54F = 0xA0;
        arg0->act[0] = 4;
        arg0->act[1] = 8;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        arg0->unkBA0 |= 0x400000;
        func_0064C620(arg0, 1);
        NO_STEP(arg0);
        break;
    case 0xFF:
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)arg0);
        break;
    }
}


void F2_func_0061EE60(DrawObjFull *arg0) {
    u8 frame[0x90];
    Thing *var_s1;
    f32 var_f1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a3;
    s32 temp_s0;
    s32 var_v1;
    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = arg0->act[2];
    arg0->unk54A |= 0x1B;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)arg0);
        return;
    }
    if (arg0->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (arg0->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            arg0->act[2] = 0xFF;
        }
        if ((func_0060D820(var_s1) == 0) || (arg0->unkB1E == 6)) {
            temp_a0 = arg0->act[2];
            var_v1 = 0xA;
            if (temp_a0 != 3) {
                if (temp_a0 != 2) {
                    if (temp_a0 != 1) {

                    } else if (func_001AF4D0() == 1) {
                        var_v1 = 0xFF;
                        goto block_14;
                    }
                } else {
                    var_v1 = 0xA;
                    goto block_14;
                }
            } else {
block_14:
                arg0->act[2] = var_v1;
            }
        }
        if ((arg0->type == 0) && (var_s1->unkC26 != arg0->kind)) {
            temp_a0_2 = arg0->act[2];
            if (temp_a0_2 != 3) {
                if (temp_a0_2 != 2) {

                } else {
                    goto block_21;
                }
            } else {
block_21:
                arg0->act[2] = 0xA;
            }
        }
    }
    if (arg0->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(arg0, 1U);
    }
    temp_a3 = arg0->act[2];
    if (temp_a3 != 0xFF) {
        if (temp_a3 != 0x1E) {
            if (temp_a3 != 0x19) {
                if (temp_a3 != 0x18) {
                    if (temp_a3 != 0x17) {
                        if (temp_a3 != 0x16) {
                            if (temp_a3 != 0x15) {
                                if (temp_a3 != 0x14) {
                                    if (temp_a3 != 0xD) {
                                        if (temp_a3 != 0xC) {
                                            if (temp_a3 != 0xB) {
                                                if (temp_a3 != 0xA) {
                                                    if (temp_a3 != 3) {
                                                        if (temp_a3 != 2) {
                                                            if (temp_a3 != 1) {
                                                                if (temp_a3 != 0) {
                                                                    return;
                                                                }
                                                                arg0->act[2] = temp_a3 + 1;
                                                                arg0->unk54F = 0xB0;
                                                                arg0->unkD10[0] = 1;
                                                                func_00635920(arg0);
                                                                arg0->unkB22 = 0;
                                                                arg0->unkB1E = 0;
                                                                arg0->unkB9D[2] = 0;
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
                                                                    func_0055C4E0((Thing *)arg0);
                                                                    return;
                                                                }
                                                                arg0->unkB24 = temp_v0;
                                                                arg0->unkB1D = FIELD(temp_v0, u8, 0xBB0);
                                                                FIELD(temp_v0, s8, 0xB34) = 1;
                                                                FIELD(temp_v0, s8, 0xB36) = 1;
                                                                FIELD(temp_v0, u8, 0xB35) = (u8) arg0->kind;
                                                                FIELD(temp_v0, DrawObjFull *, 0xB3C) = arg0;
                                                                arg0->unk92 = FIELD(temp_v0, s16, 0x92) + 0x7FFF + 1;
                                                                arg0->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
                                                                arg0->unk4E4[0] = 0.0f;
                                                                arg0->unk4E4[1] = 0.0f;
                                                                arg0->unk4E4[2] = 0.0f;
                                                                func_0055C520((Thing *)arg0);
                                                                func_005A4880(arg0, 0.0f, 0.0f, (s16 *)(F2_D_0071E9C0 + ((u8) arg0->unkB99 << 5)));
                                                                FIELD(frame, f32, 0x80) = arg0->unk38[0] - FIELD(temp_v0, f32, 0x38);
                                                                FIELD(frame, f32, 0x84) = arg0->unk38[1] - FIELD(temp_v0, f32, 0x3C);
                                                                FIELD(frame, f32, 0x88) = arg0->unk38[2] - FIELD(temp_v0, f32, 0x40);
                                                                FIELD(frame, f32, 0x84) = 0.0f;
                                                                func_00191590((f32 *)(frame + 0x80), -((D_00239D30 * (f32) (u16) FIELD(temp_v0, s16, 0x92)) / 65536.0f));
                                                                FIELD(frame, f32, 0x80) = -50.0f;
                                                                FIELD(frame, f32, 0x84) = 0.0f;
                                                                var_f1 = FIELD(frame, f32, 0x88);
                                                                if (!(var_f1 <= 440.0f)) {
                                                                    var_f1 = 440.0f;
                                                                } else if (var_f1 < 440.0f) {
                                                                    var_f1 = 440.0f;
                                                                }
                                                                FIELD(frame, f32, 0x88) = var_f1;
                                                                func_00191590((f32 *)(frame + 0x80), (D_00239D30 * (f32) (u16) FIELD(temp_v0, s16, 0x92)) / 65536.0f);
                                                                arg0->unk38[0] = FIELD(frame, f32, 0x80) + FIELD(temp_v0, f32, 0x80);
                                                                arg0->unk38[1] = FIELD(frame, f32, 0x84) + FIELD(temp_v0, f32, 0x84);
                                                                arg0->unk38[2] = FIELD(frame, f32, 0x88) + FIELD(temp_v0, f32, 0x88);
                                                                arg0->unk54A &= 0xFFFE;
                                                                return;
                                                            }
                                                            temp_v1 = arg0->unkC;
                                                            if (temp_v1 == 0) {
                                                                arg0->act[2] = 0xFF;
                                                                return;
                                                            }
                                                            arg0->unkC = temp_v1 - 1;
                                                            if (arg0->unkB1E == 0x62) {
                                                                arg0->act[2] = 3;
                                                                arg0->unkB1E = 0;
                                                                func_0055C520((Thing *)arg0);
                                                                func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_0071E9C0 + ((((u8) arg0->unkB99 * 4) + ((func_001ADEF0(1) & 0xFFFF & 1) + 1)) * 8)));
                                                                func_0055C4E0((Thing *)arg0);
                                                                func_00636770(arg0, 0x30U);
                                                                return;
                                                            }
                                                            func_0055C030((Thing *)arg0, 1.0f);
                                                            arg0->unk4E4[0] = 0.0f;
                                                            arg0->unk4E4[1] = 0.0f;
                                                            arg0->unk4E4[2] = 0.0f;
                                                            return;
                                                        }
                                                        arg0->act[2] = temp_a3 + 1;
                                                        func_0055C520((Thing *)arg0);
                                                        func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_0071E9C0 + ((((u8) arg0->unkB99 * 4) + ((func_001ADEF0(1) & 0xFFFF & 1) + 1)) * 8)));
                                                        func_0055C4E0((Thing *)arg0);
                                                        goto block_56;
                                                    }
block_56:
                                                    if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
                                                        func_00636770(arg0, 0x31U);
                                                        func_001B7290(arg0);
                                                        arg0->act[2] = 2;
                                                    }
                                                    if (arg0->unkB1E == 0x63) {
                                                        arg0->unkB1E = 0;
                                                        if (arg0->kind == D_0048BF60.unk1D) {
                                                            arg0->act[2] = 0x14;
                                                            func_0064C620(arg0, 1U);
                                                        }
                                                    }
                                                } else {
                                                    arg0->act[2] = temp_a3 + 1;
                                                    var_s1->unkB1E = 4;
                                                    arg0->unk12 = (D_00306590.unkC == 0) ? 0x10 : 8;
                                                    goto block_63;
                                                }
                                            } else {
block_63:
                                                func_0055C030((Thing *)arg0, 1.0f);
                                                temp_v1_2 = arg0->unk12 - 1;
                                                arg0->unk12 = temp_v1_2;
                                                if (((s16)(temp_v1_2)) <= 0) {
                                                    arg0->act[2] += 1;
                                                }
                                            }
                                        } else {
                                            arg0->act[2] = temp_a3 + 1;
                                            func_0055C520((Thing *)arg0);
                                            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(F2_D_0071E9C0 + ((((u8) arg0->unkB99 * 4) + 3) * 8)));
                                        }
                                    } else if (((s8)(func_0055C030((Thing *)arg0, 1.0f))) > 0) {
                                        arg0->act[2] = 0xFF;
                                    }
                                } else {
                                    arg0->act[2] = temp_a3 + 1;
                                    arg0->unk12 = (D_00306590.unkC == 0) ? 0xA : 5;
                                    var_s1->unkB1E = 0x62;
                                    arg0->unk544 = 1;
                                    goto block_69;
                                }
                            } else {
block_69:
                                func_0055C030((Thing *)arg0, 1.0f);
                                temp_v1_3 = arg0->unk12 - 1;
                                arg0->unk12 = temp_v1_3;
                                if (((s16)(temp_v1_3)) <= 0) {
                                    arg0->act[2] += 1;
                                }
                            }
                        } else {
                            arg0->act[2] = temp_a3 + 1;
                            func_001B7250(arg0, 5);
                            FIELD((frame + 0x70), s64, 0) = (s64) FIELD(F2_D_0071EB00, s64, 0);
                            FIELD((frame + 0x70), f32, 8) = (f32) FIELD(F2_D_0071EB00, f32, 8);
                            func_00191410((f32 *)(frame + 0x70), var_s1->mtx);
                            FIELD(frame, f32, 0x70) += var_s1->mtx[0xC];
                            FIELD(frame, f32, 0x74) += var_s1->mtx[0xD];
                            FIELD(frame, f32, 0x78) += var_s1->mtx[0xE];
                            arg0->unkC40[0] = arg0->unk38[0];
                            arg0->unkC40[1] = arg0->unk38[1];
                            arg0->unkC40[2] = arg0->unk38[2];
                            arg0->unkC34[0] = FIELD((frame + 0x70), f32, 0);
                            arg0->unkC34[1] = FIELD((frame + 0x70), f32, 4);
                            arg0->unkC34[2] = FIELD((frame + 0x70), f32, 8);
                            arg0->unk12 = (D_00306590.unkC == 0) ? 0x1E : 0xF;
                            goto block_72;
                        }
                    } else {
block_72:
                        func_001B7250(arg0, !(func_001ADEF0(1) & 0xFFFF & 1) ? 0xD : 0xC);
                        func_0055C030((Thing *)arg0, 1.0f);
                        F2_func_00639CF0(arg0->unk38, arg0->unkC40, arg0->unkC34, (f32) (((D_00306590.unkC == 0) ? 0x1E : 0xF) - arg0->unk12), (f32) ((D_00306590.unkC == 0) ? 0x1E : 0xF));
                        temp_v1_4 = arg0->unk12 - 1;
                        arg0->unk12 = temp_v1_4;
                        if (((s16)(temp_v1_4)) <= 0) {
                            arg0->act[2] += 1;
                        }
                    }
                } else {
                    arg0->act[2] = temp_a3 + 1;
                    arg0->unk12 = (D_00306590.unkC == 0) ? 0x2E : 0x17;
                    goto block_76;
                }
            } else {
block_76:
                arg0->visible = 0;
                temp_v1_5 = arg0->unk12 - 1;
                arg0->unk12 = temp_v1_5;
                if (((s16)(temp_v1_5)) <= 0) {
                    arg0->act[2] = 0x1E;
                }
            }
        } else {
            arg0->visible = 0;
            arg0->act[0] = 1;
            arg0->act[1] = 0xBA;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            func_0064C620(arg0, 1U);
            arg0->unk4E4[0] = 0.0f;
            arg0->unk4E4[1] = 0.0f;
            arg0->unk4E4[2] = 0.0f;
        }
    } else {
        arg0->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 15.0f);
        func_0055C4E0((Thing *)arg0);
    }
}


void func_00629340(s32 a0) {
    u8 temp_v1_2;

    u8 temp_v1_3;

    FIELD(a0, s16, 0xE) = 0;
    switch (FIELD(a0, u8, 8)) {
    case 1:
        switch (FIELD(a0, u8, 9)) {
        case 0:
            FIELD(a0, s16, 0xE) = func_00603480();
            break;
        case 2:
        case 4:
        case 6:
            FIELD(a0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 180) + 0x78) / (s32)D_0023BF7C);
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            FIELD(a0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
            break;
        }
        break;
    case 2:
        temp_v1_2 = FIELD(a0, u8, 9);
        if ((temp_v1_2 == 1) || (temp_v1_2 == 2)) {
            FIELD(a0, s16, 0xE) = (s16)((s32)((s32)(func_001ADEF0(1) & 0xFFFF) % 90) / (s32)D_0023BF7C);
            break;
        }
        break;
    case 4:
        temp_v1_3 = FIELD(a0, u8, 9);
        if ((temp_v1_3 == 0) || (temp_v1_3 == 3)) {
            FIELD(a0, s16, 0xE) = func_00603260((Thing *) a0, FIELD(a0, u8, 0xC47));
            break;
        }
        break;
    }
    func_00629130((u8 *) a0);
}


s32 func_006295B0(Thing *arg0) {
    DrawObjFull *temp_v0;
    s64 temp_s0;
    s8 *var_v0;
    s32 var_a1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_v0_2;
    u8 *temp_v1_3;

    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    D_006F74F0[arg0->pad140[1]](arg0, 0x24);
    func_001B79B0(arg0, 6, 0);
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_a1 = 1;
    temp_s0 = (s8)(func_0060F0C0(arg0, temp_v0, 0x3E8));
    if (temp_s0 == 1) {
        var_v0 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
        goto block_8;
    }
    var_a1 = 2;
    if (temp_s0 == 2) {
        var_v0 = (s8 *)(D_0071A075 + (arg0->set * 0x60));
block_8:
        *var_v0 = var_a1;
    }
    if (temp_s0 == 1) {
        func_00577CA0(arg0, 2U);
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    temp_v1 = arg0->act[0];
    if (temp_v1 == 2) {
        arg0->parts[0x21] |= 1;
        temp_v1_2 = arg0->act[1];
        if (temp_v1_2 == 3) {
            if ((s32) arg0->act[2] < 5) {
                temp_v1_3 = arg0->unkB24;
                if (temp_v1_3 != NULL) {
                    FIELD(temp_v1_3, s8, 0xB36) = 6;
                }
                func_00635610(arg0);
                if (arg0->pad140[0] == 0) {
                    return 0;
                }
                var_v0_2 = 5;
                arg0->act[0] = 3;
                goto block_60;
            }
            func_005777B0(D_0023ACB0, &arg0->padCD0[8]);
            return 2;
        }
        if (((temp_v1_2 == 1) || (temp_v1_2 == 2)) && !(arg0->pos[1] <= FIELD(arg0, f32, 0xD40))) {
            var_v0_2 = 4;
            arg0->act[0] = 3;
            goto block_60;
        }
        if (temp_s0 != 0) {
            arg0->act[0] = 3;
            var_v0_2 = arg0->unkBA3 + 2;
            goto block_60;
        }
        arg0->act[0] = 3;
        arg0->act[1] = 0;
        goto block_61;
    }
    if (temp_v1 == 3) {
        if (temp_s0 != 0) {
            temp_v1_4 = arg0->act[1];
            if (temp_v1_4 != 0) {
                if (temp_v1_4 == 1) {
                    goto block_32;
                }
                goto block_34;
            }
block_32:
            arg0->act[0] = 3;
            var_v0_2 = arg0->unkBA3 + 2;
            goto block_60;
        }
block_34:
        func_005777B0(D_0023ACB0, &arg0->padCD0[8]);
        return 2;
    }
    if (temp_v1 == 4) {
        if (temp_s0 == 1) {
            if (arg0->act[1] == 1) {
                arg0->act[0] = 3;
                var_v0_2 = arg0->unkBA3 + 2;
                goto block_60;
            }
            goto block_40;
        }
block_40:
        if (temp_s0 == 1) {
            temp_v1_5 = arg0->act[1];
            if ((temp_v1_5 == 0) || (temp_v1_5 == 3)) {
                var_v0_2 = 2;
                arg0->act[0] = 4;
                goto block_60;
            }
            goto block_45;
        }
block_45:
        func_005777B0(D_0023ACB0, &arg0->padCD0[8]);
        return 2;
    }
    if (arg0->act[1] == 5) {
        memset(arg0->unkBF8, 0, 0x28U);
    }
    if ((arg0->act[0] == 1) && (arg0->act[1] == 0xB)) {
        func_005777B0(D_0023ACB0, &arg0->padCD0[8]);
        return 2;
    }
    if (temp_s0 != 0) {
        arg0->act[0] = 3;
        var_v0_2 = arg0->unkBA3 + 2;
        goto block_60;
    }
    arg0->act[0] = 3;
    temp_v1_6 = arg0->pad140[0];
    var_v0_2 = 1;
    if (temp_v1_6 != 2) {
        if (temp_v1_6 != 1) {
            if (temp_v1_6 != 0) {

            } else {
                arg0->act[1] = 0;
            }
        } else {
            goto block_60;
        }
    } else {
        var_v0_2 = arg0->unkBA3 + 2;
block_60:
        arg0->act[1] = var_v0_2;
    }
block_61:
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    return 1;
}


s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend) {
    FlBone *temp_v0_2;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    f32 var_f20;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v1;
    s32 var_v1_2;
    u16 var_s0;
    u8 *temp_a0;
    u8 *temp_s1;

    u8 *temp_s2;

    temp_v0 = layer & 0xFFFF;
    temp_s1 = FIELD(o->model, u8 *, 0);
    temp_a0 = (u8 *)o + (temp_v0 << 5);
    temp_s2 = (u8 *)temp_a0 + 0x1E4;
    if (motion & 0x4000) {
        return 1;
    }
    if (motion >= 0x7D0) {
        return 1;
    }
    switch (((u8)ms->loaded)) {
    case 0:
    case 2:
        var_s0 = ms->anims[((layer & 0xFFFF) - ms->count) + (((motion / 100) * 0xC8) + ((motion % 100) * ms->per))];
    default:
block_12:
        if (var_s0 == 0) {
            return 1;
        }
        FIELD(temp_s2, s16, 0xE) = (s16)motion;
        FIELD(temp_a0, f32, 0x1E4) = start;
        if (D_00306590.unkC != 0) {
            var_f20 = 2.0f;
        } else {
            var_f20 = 1.0f;
        }
        var_f13 = blend / var_f20;
        if (!(var_f13 >= 2.1474836e9f)) {
            var_v1 = (s32)var_f13;
        } else {
            var_v1 = (s32)(var_f13 - 2.1474836e9f) | 0x80000000;
        }
        FIELD(temp_s2, s16, 0x18) = (s16)var_v1;
        FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) & ~8);
        FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) & ~0x10);
        if (var_f13 != 0.0f) {
            if (var_f13 < 0.0f) {
                FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) | 0x10);
                temp_f0 = func_00191A70(var_f13);
                var_f13 = temp_f0;
                if (!(temp_f0 >= 2.1474836e9f)) {
                    var_v1_2 = (s32)temp_f0;
                } else {
                    var_v1_2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                }
                FIELD(temp_s2, s16, 0x18) = (s16)var_v1_2;
            }
            FIELD(temp_s2, s8, 0xD) = (s8)(FIELD(temp_s2, s8, 0xD) | 8);
            FIELD(temp_s2, f32, 0x10) = (f32)(1.0f / (1.0f + var_f13));
            FIELD(temp_s2, s32, 0x14) = 0;
            func_005A3A70(o, layer);
            if (!(layer & 0xFFFF)) {
                FIELD(o, f32, 0x4FC) = (f32)o->unk4E4[0];
                FIELD(o, f32, 0x500) = (f32)o->unk4E4[1];
                FIELD(o, f32, 0x504) = (f32)o->unk4E4[2];
            }
        }
        temp_s0 = var_s0 & 0xFFFF;
        func_001925C0(FIELD(temp_s1, FlBone *, 0), temp_s0, layer);
        func_00192BD0(start, FIELD(temp_s1, FlBone *, 0), layer);
        if (!(layer & 0xFFFF)) {
            if (start < var_f20) {
                FIELD(o, f32, 0x508) = 0.0f;
                FIELD(o, f32, 0x50C) = 0.0f;
                FIELD(o, f32, 0x510) = 0.0f;
                func_0055C3D0((Thing *) o, temp_s1);
            } else {
                if ((o->type != 1) && (o->type != 0)) {
                    var_f0 = 1.0f;
                } else {
                    var_f0 = o->unkBA8;
                }
                func_00191F90(start - (var_f20 * var_f0), start, o->unk4E4, FIELD(temp_s1, FlBone *, 4));
                temp_v0_2 = FIELD(temp_s1, FlBone *, 4);
                FIELD(o, f32, 0x508) = (f32)temp_v0_2->local[3][0];
                FIELD(o, f32, 0x50C) = (f32)temp_v0_2->local[3][1];
                FIELD(o, f32, 0x510) = (f32)temp_v0_2->local[3][2];
                FIELD(temp_s1, FlBone *, 4)->local[3][0] = 0.0f;
                FIELD(temp_s1, FlBone *, 4)->local[3][1] = 0.0f;
                FIELD(temp_s1, FlBone *, 4)->local[3][2] = 0.0f;
            }
            FIELD(o, f32, 0x4F0) = (f32)o->unk4E4[0];
            FIELD(o, f32, 0x4F4) = (f32)o->unk4E4[1];
            FIELD(o, f32, 0x4F8) = (f32)o->unk4E4[2];
        }
        func_0055C190(o, layer);
        FIELD(temp_s2, f32, 4) = func_00192740(temp_s0);
        FIELD(temp_s2, s8, 0xC) = func_00192760(temp_s0, (f32 *)((u8 *)temp_s2 + 8));
        if (FIELD(temp_s2, f32, 8) < 0.0f) {
            FIELD(temp_s2, f32, 8) = 0.0f;
        }
        if (((s32)FIELD(temp_s2, f32, 4) % 2) != 0) {
            FIELD(temp_s2, f32, 4) = (f32)(FIELD(temp_s2, f32, 4) - 1.0f);
        }
        return 0;
    case 1:
        var_s0 = ms->anims[(ms->index[motion & 0x7FFF] & 0x7FFF) + temp_v0];
        if ((var_s0 == 0) && (temp_v0 == 2)) {
            func_00192500(FIELD(temp_s1, FlBone *, 0), layer);
            memset(temp_s2, 0, 0x20);
            return 1;
        }
        goto block_12;
    }
}


void func_005FD010(DrawObjFull *o) {
    s32 temp_a0;
    s32 temp_a0_2;

    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    temp_a0 = o->unkCB0 << 6;
    if ((FIELD(((u8 *)D_00395720 + temp_a0), s8, 0) == 0) || !(FIELD((&D_00395720[0][0x20] + temp_a0), s32, 0) & 1) || (FIELD((&D_00395720[0][0x2C] + temp_a0), s32, 0) == 0)) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    temp_a0_2 = o->act[2];
    if (temp_a0_2 != 2) {
        if (temp_a0_2 != 1) {
            if (temp_a0_2 != 0) {
                return;
            }
            o->unk54F = 8;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->act[2] += 1;
            o->unk4E4[0] = 0.0f;
            o->unk4E4[1] = 0.0f;
            o->unk4E4[2] = 0.0f;
            goto block_11;
        }
block_11:
        o->act[2] += 1;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC360);
        func_0055C4E0((Thing *)o);
        return;
    }
    func_0055C030((Thing *)o, 1.0f);
}


void func_005FD210(DrawObjFull *o) {
    s32 temp_a0;

    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    temp_a0 = o->unkCB0 << 6;
    if ((FIELD(((u8 *)D_00395720 + temp_a0), s8, 0) == 0) || !(FIELD((&D_00395720[0][0x20] + temp_a0), s32, 0) & 1) || (FIELD((&D_00395720[0][0x2C] + temp_a0), s32, 0) == 0)) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC368);
        func_0055C4E0((Thing *)o);
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
    case 3:
        break;
    }
}


void func_005FD460(DrawObjFull *o) {
    s32 temp_a0;

    u8 *var_a3;

    o->unk54A |= 0xC;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    temp_a0 = o->unkCB0 << 6;
    if ((FIELD(((u8 *)D_00395720 + temp_a0), s8, 0) == 0) || !(FIELD((&D_00395720[0][0x20] + temp_a0), s32, 0) & 1) || (FIELD((&D_00395720[0][0x2C] + temp_a0), s32, 0) == 0)) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_001B7060((f32 *)((u8 *)D_00395720 + (o->unkCB0 << 6) + 8), 0x1C, F2_func_0068C420((s32)o->unkCB0) & 0xFF);
    case 1:
        o->act[2]++;
        if (o->unkBA0 & 0x20000000) {
            var_a3 = F2_D_00752B48;
        } else {
            var_a3 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752E00, D_0048BF60.unk18, o->kind, var_a3);
        func_0064E360(o, 4, o->unkCB0);
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC370);
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        break;
    }
}


void func_005FE0F0(DrawObjFull *o) {
    s32 temp_a0;

    u8 *var_a3;

    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    temp_a0 = o->unkCB0 << 6;
    if ((FIELD(((u8 *)D_00395720 + temp_a0), s8, 0) == 0) || !(FIELD((&D_00395720[0][0x20] + temp_a0), s32, 0) & 1) || (FIELD((&D_00395720[0][0x2C] + temp_a0), s32, 0) == 0)) {
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635950(o);
        o->act[2]++;
        NO_STEP(o);
        if (o->unkBA0 & 0x20000000) {
            var_a3 = F2_D_00752B48;
        } else {
            var_a3 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752F60, D_0048BF60.unk18, o->kind, var_a3);
        F2_func_0068BB30((s32)o->unkCB0, (u8 *) o);
    case 1:
        o->act[2]++;
        o->unk92 = (o->unk92 + 0x2000) & 0xC000;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 20.0f, D_006DC388);
        func_0055C4E0((Thing *)o);
        break;
    case 2:
        func_0055C030((Thing *)o, 1.0f);
        NO_STEP(o);
        break;
    }
}


void func_00578150(Thing *t, s16 motion, f32 start, f32 blend) {
    u8 frame[0x80];
    s32 var_s2;
    s32 var_s4;
    u16 *temp_a0;
    u8 *temp_a0_2;

    u8 *temp_s1;

    temp_a0 = D_006F4B70[t->kind];
    if (temp_a0 != NULL) {
        var_s2 = 0;
        temp_a0_2 = (u8 *)temp_a0 + (((s16)(motion)) * 8);
        temp_s1 = t->motions[FIELD(temp_a0_2, s8, 0)];
        t->unk520 = motion;
        FIELD(frame, s32, 0x78) = (s32)FIELD(temp_a0_2, s16, 4);
        FIELD(frame, s32, 0x7C) = (s32)FIELD(temp_a0_2, s16, 6);
        while (var_s2 < (s32)FIELD(temp_s1, u8, 1)) {
            if (t->layers[var_s2].unk10[0xB] == 0) {
                if (var_s2 < 2) {
                    var_s4 = FIELD(((var_s2 * 4) + (s32)frame), s32, 0x78);
                } else {
                    var_s4 = FIELD(frame, s32, 0x78);
                }
                func_0055B6D0((DrawObjFull *) t, (MotionSet *) temp_s1, var_s4, var_s2 & 0xFFFF, start, blend);
                t->layers[var_s2].frame = (s16)var_s4;
            } else {
                t->layers[var_s2].unk10[0xB] = 0;
            }
            var_s2 += 1;
        }
    }
}


void func_005A4890(DrawObjFull *o, void *m, f32 a, f32 b, s32 a2) {
    u8 frame[0x70];
    MotionSet *temp_v0_3;
    f32 **var_s1;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f20;
    f32 var_f21;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s32 *var_s2;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;
    s8 temp_a0_5;
    u32 var_a4;
    u8 var_v1;

    u8 *temp_v0_2;

    var_f21 = a;
    var_f20 = b;
    func_005A3D10(o, (frame + 0x60), m);
    temp_s0 = a2 & 0xFF;
    if ((temp_s0 == 0) || (temp_s0 == 0xFF)) {
        switch (o->type) {
        case 0:
            var_s1 = D_006E7C50[o->unkB98];
            var_s2 = D_006E7C30[o->unkB98];
            break;
        case 1:
            var_s2 = D_006E7C30[o->unk4[0]];
            var_s1 = D_006E7C50[o->unk4[0]];
            break;
        }
        o->unk1A8 = (s32) &var_s2[FIELD(frame, s8, 0x63)];
        o->unkCB8 = (s32)var_s1[FIELD(frame, s8, 0x64)];
        FIELD(o, f32, 0xCD8) = (f32)(FIELD(o->unkCB8, f32, 0) - o->unk1AC[0]);
        FIELD(o, f32, 0xCDC) = (f32)(FIELD(o->unkCB8, f32, 4) - o->unk1AC[1]);
        FIELD(o, f32, 0xCE0) = (f32)(FIELD(o->unkCB8, f32, 8) - o->unk1B4[0]);
        o->unkCB1[1] = (u8)FIELD(var_s1[FIELD(frame, s8, 0x64)], s32, 0x10);
        if (o->unkCB1[1] != 0) {
            if ((s32)o->unkCB1[1] >= 0) {
                var_f1 = (f32)o->unkCB1[1];
            } else {
                var_f1 = 2.0f * (f32)((o->unkCB1[1] >> 1) | (o->unkCB1[1] & 1));
            }
            FIELD(o, f32, 0xCD8) = (f32)(FIELD(o, f32, 0xCD8) / var_f1);
            if ((s32)o->unkCB1[1] >= 0) {
                var_f1_2 = (f32)o->unkCB1[1];
            } else {
                var_f1_2 = 2.0f * (f32)((o->unkCB1[1] >> 1) | (o->unkCB1[1] & 1));
            }
            FIELD(o, f32, 0xCDC) = (f32)(FIELD(o, f32, 0xCDC) / var_f1_2);
            if ((s32)o->unkCB1[1] >= 0) {
                var_f1_3 = (f32)o->unkCB1[1];
            } else {
                var_f1_3 = 2.0f * (f32)((o->unkCB1[1] >> 1) | (o->unkCB1[1] & 1));
            }
            FIELD(o, f32, 0xCE0) = (f32)(FIELD(o, f32, 0xCE0) / var_f1_3);
        } else {
            temp_v0 = o->unkCB8;
            o->unk1AC[0] = FIELD(temp_v0, f32, 0);
            o->unk1AC[1] = FIELD(temp_v0, f32, 4);
            o->unk1B4[0] = FIELD(temp_v0, f32, 8);
            o->unk1B4[1] = FIELD(temp_v0, f32, 0xC);
        }
        var_a4 = 0;
        var_v0 = 0 << 5;
        do {
            temp_v0_2 = (u8 *)o + var_v0;
            temp_a0_5 = FIELD(temp_v0_2, s8, 0x1F1);
            if (temp_a0_5 & 0x80) {
                FIELD(temp_v0_2, s8, 0x1F1) = (s8)(temp_a0_5 & 0x7F);
            } else {
                switch (var_a4) {
                case 0:
                    if (FIELD(frame, s16, 0x6A) != 0) {
                    default:
block_28:
                        FIELD(temp_v0_2, s8, 0x1F1) = 0;
                    }
                    break;
                case 1:
                    if (FIELD(frame, s16, 0x68) != 0) {
                        goto block_28;
                    }
                    break;
                }
            }
            var_a4 += 1;
            var_v0 = var_a4 << 5;
        } while (var_a4 < 2);
        if (FIELD(frame, s8, 0x62) != 0) {
            func_005A50F0(o, (s32)FIELD(frame, s8, 0x62));
        }
    }
    temp_v0_3 = func_005A3FB0(o, FIELD(frame, s8, 0x60));
    if (temp_v0_3 != NULL) {
        if ((o->type == 0) && (o->unkCE2 & 0x20)) {
            var_f20 += D_0023A8E0;
        }
        if (o->unkBA4 & 2) {
            var_f20 = 0.0f;
        }
        switch (temp_s0) {
        case 0:
            temp_a2 = FIELD(frame, s16, 0x6A);
            if (temp_a2 == 0) {
                var_f21 = o->unk1E4;
            }
            func_0055B6D0(o, temp_v0_3, (s32)temp_a2, 0, var_f21, var_f20);
            o->unk1F2 = (u16)FIELD(frame, s16, 0x6A);
            break;
        default:
            temp_a2_2 = FIELD(frame, s16, 0x6A);
            func_0055B6D0(o, temp_v0_3, (s32)temp_a2_2, 0, ((temp_a2_2 == 0) ? o->unk1E4 : var_f21), var_f20);
            o->unk1F2 = (u16)FIELD(frame, s16, 0x6A);
        case 1:
            temp_a2_3 = FIELD(frame, s16, 0x68);
            func_0055B6D0(o, temp_v0_3, (s32)temp_a2_3, 1, ((temp_a2_3 == 0) ? FIELD(o, f32, 0x204) : var_f21), var_f20);
            o->unk212 = (u16)FIELD(frame, s16, 0x68);
            func_00192500(FIELD(o->model, FlBone *, 0x820), 2);
            func_00192500(FIELD(o->model, FlBone *, 0x820), 3);
            func_00192500(FIELD(o->model, FlBone *, 0x820), 4);
            memset(o->unk224, 0, 0x20);
            memset(&o->unk242[2], 0, 0x20);
            memset(&o->unk242[0x22], 0, 0x20);
            func_0055B6D0(o, temp_v0_3, (s32)FIELD(frame, s16, 0x68), 2, var_f21, var_f20);
            func_0055B6D0(o, temp_v0_3, (s32)FIELD(frame, s16, 0x68), 3, var_f21, var_f20);
            func_0055B6D0(o, temp_v0_3, (s32)FIELD(frame, s16, 0x68), 4, var_f21, var_f20);
            if (o->type == 0) {
                if ((u8)o->unkB99 != 0) {
                    var_v1 = FIELD(frame, u8, 0x66);
                } else {
                    var_v1 = FIELD(frame, u8, 0x65);
                }
                o->unkCE3 = var_v1;
                o->unkCE2 = 0;
                if (o->unkBA4 & 2) {
                    func_0062F930(o);
                }
            }
            break;
        }
        o->unkBA4 &= ~2;
    }
}


void func_005A69B0(DrawObjFull *o, u8 a) {
    u8 frame[0x80];
    f32 temp_f0;
    f32 temp_f12;
    f32 var_f0;
    s16 *var_v0_3;
    s16 var_v0;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_a2;
    s32 var_v0_2;
    s64 var_a1;
    u16 var_s4;
    u8 *var_s1;
    u8 temp_s5;
    u8 var_s3;
    u8 *temp_a0_2;
    u8 *temp_a3;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    var_s3 = o->unkB9B;
    temp_a0 = o->unkBA0;
    temp_s2 = (s32)(func_001ADEF0(1) & 0xFFFF) % 3;
    if (temp_a0 & 8) {
        var_s3 = 3 & 0xFF;
    }
    if (temp_a0 & 0x60) {
        var_s3 = 0;
    }
    temp_s1 = a & 0xFF;
    temp_s5 = FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0);
    switch (temp_s1) {
    case 0:
    case 2:
        temp_v0 = func_005A3E60(o, (s32)FIELD((D_006F17B4 + ((temp_s5 & 0xFFFF) << 5)), u16, 0));
        FIELD((frame + 0x78), s16, 0) = (s16)FIELD(temp_v0, s16, 0);
        FIELD((frame + 0x78), s16, 2) = (s16)FIELD(temp_v0, s16, 2);
        FIELD((frame + 0x78), s16, 4) = (s16)FIELD(temp_v0, s16, 4);
        FIELD((frame + 0x78), s16, 6) = (s16)FIELD(temp_v0, s16, 6);
        func_005A4890(o, (frame + 0x78), 0.0f, 0.0f, 1);
        break;
    case 1:
        temp_v1 = temp_s5 & 0xFFFF;
        if (temp_v1 != 8) {
            temp_v0_2 = func_005A3E60(o, (s32)FIELD((D_006F17BC + (temp_v1 << 5)), u16, 0));
            var_v0 = FIELD(temp_v0_2, s16, 6);
            FIELD((frame + 0x78), s16, 0) = (s16)FIELD(temp_v0_2, s16, 0);
            FIELD((frame + 0x78), s16, 2) = (s16)FIELD(temp_v0_2, s16, 2);
            FIELD((frame + 0x78), s16, 4) = (s16)FIELD(temp_v0_2, s16, 4);
        } else {
            temp_v0_3 = func_005A3E60(o, (s32)FIELD((D_006F1952 + (temp_s2 * 6)), u16, 0));
            var_v0 = FIELD(temp_v0_3, s16, 6);
            FIELD((frame + 0x78), s16, 0) = (s16)FIELD(temp_v0_3, s16, 0);
            FIELD((frame + 0x78), s16, 2) = (s16)FIELD(temp_v0_3, s16, 2);
            FIELD((frame + 0x78), s16, 4) = (s16)FIELD(temp_v0_3, s16, 4);
        }
        FIELD((frame + 0x78), s16, 6) = var_v0;
        func_005A4890(o, (frame + 0x78), 0.0f, 0.0f, 1);
        break;
    }
    var_v0_2 = 0;
    var_a2 = 1;
    while ((var_a2 & 0xFFFF) < (s32)(u8)o->unk524) {
        temp_a0_2 = (u8 *)o + ((var_a2 & 0xFFFF) << 5);
        temp_a3 = (u8 *)temp_a0_2 + 0x1E4;
        FIELD(o, f32, 0x4FC) = (f32)o->unk4E4[0];
        FIELD(o, f32, 0x500) = (f32)o->unk4E4[1];
        FIELD(o, f32, 0x504) = (f32)o->unk4E4[2];
        FIELD(temp_a0_2, s8, 0x1F1) = (s8)(FIELD(temp_a0_2, s8, 0x1F1) | 8);
        FIELD(temp_a0_2, s16, 0x1FC) = 2;
        FIELD(temp_a0_2, s32, 0x1F4) = 0;
        temp_f0 = (f32)o->unkBC8 / 8192.0f;
        FIELD(temp_a0_2, f32, 0x1F8) = temp_f0;
        if (temp_f0 < 0.0f) {
            var_v0_2 = 1;
            FIELD(temp_a3, f32, 0x14) = (f32)(temp_f0 * -1.0f);
        }
        var_f0 = FIELD(temp_a3, f32, 0x14);
        if (!(var_f0 <= 1.0f)) {
            var_f0 = 1.0f;
        }
        var_a2 = (var_a2 + 1) & 0xFFFF;
        FIELD(temp_a3, f32, 0x14) = (f32)(1.0f - var_f0);
    }
    temp_a0_3 = temp_s5 & 0xFFFF;
    switch (temp_s1) {
    case 2:
    case 0:
        var_v0_3 = &D_006F17B0[temp_s5 & 0xFFFF][(var_v0_2 == 0) ? 1 : 3];
        var_s4 = (u16) *var_v0_3;
        break;
    case 1:
        if (temp_a0_3 != 8) {
            var_v0_3 = &D_006F17B0[temp_a0_3][(var_v0_2 == 0) ? 5 : 7];
        } else {
            var_v0_3 = &D_006F1962[(temp_s2 * 3) + ((var_v0_2 == 0) ? 0 : 2)];
        }
        var_s4 = (u16) *var_v0_3;
        break;
    }
    var_s1 = D_006F2780 + (D_006F2250[var_s4 & 0xFFFF & 0xFFF][var_s3 & 0xFF] * 8);
    var_a1 = (s8)(((s32)(FIELD(var_s1, u8, 0) & 0xF0) >> 4));
    if (var_a1 == 0xF) {
        var_s1 = D_006F2780 + ((FIELD(var_s1, u16, 6) + o->unkB98) * 8);
        var_a1 = (s8)(((s32)(*var_s1 & 0xF0) >> 4));
    }
    func_0055CB90(o, func_005A3FB0(o, (s8)var_a1), (u32)((s16)((FIELD(var_s1, u16, 4) & 0xFFF))), 1, 0.0f, 1);
    temp_f12 = FIELD(o, f32, 0x218);
    func_0055CB30(o, 1, temp_f12, 1.0f - temp_f12);
}


s32 func_005BDA70(void) {
    s32 var_s0;

    D_0023BE7C = (MsgWork *)&D_0035FFD0;
    var_s0 = 0;
    switch (D_0023BE7C->step) {
    case 0:
        D_0023BE7C->step++;
        break;
    case 1:
        func_005BD690();
        break;
    case 2:
        if (D_0023BD7C == D_0023BD78) {
            D_0023BE7C->step = 0;
            var_s0 = 1;
        } else {
            func_001B9BA0(1, 0xFF000000);
            func_001AE8E0(0);
            D_0023BE7C->step += 1;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0023BE7C->sub3 = 0;
        }
        break;
    case 3:
        if (func_001B9EB0() != 0) {
            F2_func_001ADB80(0);
            F2_func_001ADB80(1);
            func_005BF6E0(0);
            if (D_0035FFD0.item == 0) {
                D_0035FFD0.owner = 0;
            } else {
                D_0035FFD0.owner = (s32)D_0048BBE0[D_0035FFD0.item];
            }
            memset(D_0035FFD0.sets, 0, 0x9D8);
            func_005BC7D0();
            func_005BAD50();
            if (func_005BC430() != 0) {
                D_0048BF60.unk28 = 0;
                D_0048C02A[0] = 0;
            } else {
                D_0048BF60.unk28 = 1;
            }
            D_0023BE7C->step = 1;
            D_0023BE7C->sub = 0;
            D_0023BE7C->sub2 = 0;
            D_0023BE7C->sub3 = 0;
            func_001B2C90();
        }
        break;
    }
    return var_s0;
}


void func_005FAF20(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x100;
    switch ((func_00635970(o) & 0xFF)) {
    case 1:
        o->act[2] = 0;
    default:
        func_005408C0(o);
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0x33;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->act[2]++;
            NO_STEP(o);
            o->unkC = (D_00306590.unkC == 0) ? 0xE10 : 0x708;
        case 1:
            o->act[2]++;
            func_0055C520((Thing *)o);
            func_005A4880(o, 0.0f, 20.0f, (s16 *)(D_006DC270 + ((u16)((o->act[1] == 0x90) ? 1 : 6) * 8)));
            func_0055C4E0((Thing *)o);
            break;
        case 2:
            if (o->unkC != 0) {
                o->unkC--;
            }
            if ((((s8)(func_0055C030((Thing *)o, 1.0f))) == 1) && (o->unkC == 0)) {
                o->act[0] = 1;
                o->act[1] = (o->act[1] == 0x90) ? 0x94 : 0x95;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
            break;
        }
        break;
    case 2:
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *)o);
        break;
    }
}


void func_00610AC0(DrawObjFull *o) {
    Thing *var_s1;

    u8 temp_s0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) && (o->act[2] != 0xB)) {
            o->act[2] = 0xFF;
        }
        if ((o->type == 0) && (var_s1->unkC26 != o->kind)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        var_s1 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (var_s1 == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *)o);
            return;
        }
        o->unkB24 = var_s1;
        o->unkB1D = var_s1->set;
        var_s1->unkB1C = 1;
        var_s1->unkB1E = 1;
        var_s1->unkB1D = o->kind;
        var_s1->unkB24 = o;
        var_s1->unkB28[0] = 0.0f;
        var_s1->unkB28[1] = 0.0f;
        var_s1->unkB28[2] = 0.0f;
        o->act[3] = func_0062DA50(o, (DrawObjFull *) var_s1, 0) != 0;
        o->unk92 = func_00346C50(o->unk38, var_s1->pos);
        var_s1->unkB1F = o->act[3];
        var_s1->unkB20 = 2;
        o->unkC = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        NO_STEP(o);
        func_0055C520((Thing *)o);
        func_005A4490(o, 0x2051, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
    default:
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 1:
        o->unk92 = func_00346C50(o->unk38, var_s1->pos);
        if (o->unkB1E == 0x62) {
            o->act[2]++;
            o->unkB1E = 0;
            func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD340 + ((u8)o->unkB99 * 0x18)));
            func_0055C4E0((Thing *)o);
        } else {
            func_0055C030((Thing *)o, 1.0f);
            NO_STEP(o);
        }
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 2:
        o->unk92 = func_00346C50(o->unk38, var_s1->pos);
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 3:
        o->act[2]++;
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD340 + ((((u8)o->unkB99 * 3) + 1) * 8)));
        func_0055C4E0((Thing *)o);
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 4:
        o->act[2]++;
        func_00636770(o, 8);
        func_0055C030((Thing *)o, 1.0f);
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 5:
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
        }
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) == 2) {
            func_00636770(o, 9);
        }
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 0xA:
        o->act[2]++;
        var_s1->unkB1E = 4;
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD340 + ((((u8)o->unkB99 * 3) + 2) * 8)));
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 0xB:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        if (var_s1 != NULL) {
            var_s1->unkB28[0] = o->unkCF4[0];
            var_s1->unkB28[1] = o->unkCF4[1];
            var_s1->unkB28[2] = o->unkCF4[2];
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 15.0f);
        func_0055C4E0((Thing *)o);
        break;
    }
}


void func_00615080(DrawObjFull *o) {
    u8 frame[0x70];
    Vec3 v2;
    Vec3 v;
    Thing *var_s1;
    f32 *temp_a0_2;
    f32 *temp_a0_4;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    u8 temp_s0;

    u8 *temp_v0;

    var_s1 = NULL;
    temp_s0 = o->act[2];
    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                o->act[2] = 0xFF;
            }
        }
        if ((func_0060D820(var_s1) == 0) && (o->act[2] < 5)) {
            o->act[2] = 5;
        }
        if ((o->unkB1E == 6) && (o->act[2] == 4) && !(o->unk1E4 < FIELD(o, f32, 0x1EC))) {
            o->act[2] = 5;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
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
            func_0055C4E0((Thing *)o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 0x12;
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkE = 0;
        func_0055C520((Thing *)o);
        v.x = var_s1->pos[0] - o->unk38[0];
        v.y = var_s1->pos[1] - o->unk38[1];
        v.y = 0.0f;
        v.z = var_s1->pos[2] - o->unk38[2];
        var_f20 = func_00191A70(func_00191690(&v.x)) / 150.0f;
        if (!(var_f20 <= 1.0f)) {
            var_f20 = 1.0f;
        }
        func_00191750(&v.x);
        func_005A4E70(o, D_006DD5E0 + ((u8)o->unkB99 * 0x18), D_006DD5E0 + ((((u8)o->unkB99 * 3) + 1) * 8), 1.0f - var_f20);
        func_0055C4E0((Thing *)o);
        temp_a0_2 = o->unk38;
        v2.x = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x30);
        v2.z = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x38);
        v2.y = o->unk38[1];
        func_00634420(temp_a0_2, temp_a0_2, &v2.x, 1.0f, 2.0f);
        FIELD(frame, s16, 0x6E) = var_s1->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x6E), 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8));
        func_00636770(o, 0x22);
        temp_a0_4 = o->unk38;
        v2.x = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x30);
        v2.z = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x38);
        v2.y = o->unk38[1];
        func_00634420(temp_a0_4, temp_a0_4, &v2.x, 1.0f, 2.0f);
        FIELD(frame, s16, 0x6E) = var_s1->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x6E), 1.0f, 2.0f);
        break;
    case 4:
        if ((func_005A4F70(o, 1.0f, FIELD(o, f32, 0x1F8)) & 0xFF) == 2) {
            func_00636770(o, 0x23);
        }
        o->unk38[0] = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x30);
        o->unk38[2] = FIELD(FIELD(var_s1->model, u8 *, 0x894), f32, 0x38);
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2]++;
        }
        FIELD(frame, s16, 0x6E) = var_s1->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x6E), 1.0f, 2.0f);
        break;
    case 5:
        var_s1->unkB1E = 4;
        func_0055C520((Thing *)o);
        o->act[2]++;
        o->unk92 = var_s1->rot[1] + 0x8000;
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD5E0 + ((((u8)o->unkB99 * 3) + 2) * 8)));
        o->unkF4[0x21] &= 0xFE;
        func_005A9960((Thing *) o, 0xCB, 0);
        break;
    case 6:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        func_005A4490(o, 0x1042, 0.0f, 10.0f);
        o->unkF4[0x21] |= 1;
        o->unkC = (D_00306590.unkC == 0) ? 0x28 : 0x14;
        o->unkC0[2] = -16.0f;
        o->unkCC[2] = o->unkC0[2] / (f32)o->unkC;
        temp_f0 = o->unkC0[2] - o->unkCC[2];
        o->unkC0[2] = temp_f0;
        o->unkD8[2] = temp_f0;
        o->unkC -= 1;
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1 = FIELD(o, f32, 0x1E8) / 2.0f;
        } else {
            var_f1 = FIELD(o, f32, 0x1E8);
        }
        o->unkB94 = 1.0f / var_f1;
        func_005ADB20(o);
        break;
    case 8:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2] = 0xFF;
        }
        if (o->unkC != 0) {
            o->unkC--;
            if (((s16)(o->unkC)) != 0) {
                var_f1_2 = o->unkCC[2];
            } else {
                var_f1_2 = o->unkC0[2];
            }
            o->unkC0[2] -= var_f1_2;
            o->unkD8[2] = o->unkC0[2];
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_00636AD0(o, 0);
        break;
    }
}


void func_00615840(DrawObjFull *o) {
    u8 frame[0x50];
    Thing *var_s1;

    u8 temp_s0;

    var_s1 = NULL;
    FIELD(frame, u8, 0x4F) = 0;
    temp_s0 = o->act[2];
    o->unk54A |= 0x1B;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if ((o->type == 0) && (var_s1->unkC26 != o->kind)) {
            o->act[2] = 0xFF;
        }
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        var_s1 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (var_s1 == NULL) {
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 10.0f);
            func_0055C4E0((Thing *)o);
            return;
        }
        o->unkB24 = var_s1;
        o->unkB1D = var_s1->set;
        var_s1->unkB1C = 1;
        var_s1->unkB1E = 1;
        var_s1->unkB1D = o->kind;
        var_s1->unkB24 = o;
        var_s1->unkB20 = 0x15;
        o->unk92 = var_s1->rot[1];
        NO_STEP(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD610 + ((u8)o->unkB99 * 0x10)));
        o->unk92 = var_s1->rot[1];
        func_0055C4E0((Thing *)o);
        break;
    case 3:
        o->act[2]++;
    case 4:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        o->unk38[1] = o->unk184 - 160.0f;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, -32.0f, (s16 *)(D_006DD610 + ((((u8)o->unkB99 * 2) + 1) * 8)));
        break;
    case 6:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_005E5B40(o->unk38, (frame + 0x4F), 3);
        if (FIELD(frame, u8, 0x4F) == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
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
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        break;
    }
}


void func_00615CC0(DrawObjFull *o) {
    u8 frame[0x60];
    Thing *var_s1;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f1;
    s16 *temp_a0_3;
    s16 *temp_a0_4;
    s16 *temp_a0_5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_v1;
    s32 var_v0;
    u8 *temp_v0;

    var_s1 = NULL;
    FIELD(frame, u8, 0x5F) = 0;
    temp_s0 = o->act[2];
    o->unk54A |= 0x1B;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                temp_v1 = o->act[2];
                var_v0 = 5;
                if (temp_v1 != 4) {
                    var_v0 = 0xFF;
                    if (temp_v1 != 3) {
                        if ((temp_v1 != 2) && (temp_v1 != 1) && (temp_v1 != 0)) {

                        } else {
                            var_v0 = 0xFF;
                            goto block_14;
                        }
                    } else {
block_14:
                        goto block_16;
                    }
                } else {
block_16:
                    o->act[2] = var_v0;
                }
            }
        }
        if ((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) {
            temp_a0 = o->act[2];
            if (temp_a0 != 4) {
                if ((temp_a0 != 3) && (temp_a0 != 2) && (temp_a0 != 1) && (temp_a0 != 0)) {

                } else {
                    goto block_27;
                }
            } else {
block_27:
                o->act[2] = 5;
            }
        }
    }
    if ((s32) o->act[2] >= 5) {
        o->unk54A &= 0xFFFE;
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1U);
    }
    temp_a0_2 = o->act[2];
    if (temp_a0_2 != 0xFF) {
        if (temp_a0_2 != 0x15) {
            if (temp_a0_2 != 0x14) {
                if (temp_a0_2 != 0xB) {
                    if (temp_a0_2 != 0xA) {
                        if (temp_a0_2 != 8) {
                            if (temp_a0_2 != 7) {
                                if (temp_a0_2 != 6) {
                                    if (temp_a0_2 != 5) {
                                        if (temp_a0_2 != 4) {
                                            if (temp_a0_2 != 3) {
                                                if (temp_a0_2 != 2) {
                                                    if (temp_a0_2 != 1) {
                                                        if (temp_a0_2 != 0) {
                                                            return;
                                                        }
                                                        o->act[2] = temp_a0_2 + 1;
                                                        o->unk54F = 0xB0;
                                                        o->unkD10[0] = 1;
                                                        func_00635920(o);
                                                        o->unkB22 = 0;
                                                        o->unkB1E = 0;
                                                        o->unkB9D[2] = 0;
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
                                                            func_0055C4E0((Thing *)o);
                                                            return;
                                                        }
                                                        o->unkB24 = temp_v0;
                                                        temp_a0_3 = &o->unk92;
                                                        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
                                                        FIELD(temp_v0, s8, 0xB34) = 1;
                                                        FIELD(temp_v0, s8, 0xB36) = 1;
                                                        FIELD(temp_v0, u8, 0xB35) = (u8) o->kind;
                                                        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
                                                        FIELD(temp_v0, s8, 0xB38) = 0x18;
                                                        FIELD(frame, s16, 0x5C) = FIELD(temp_v0, s16, 0x92) + 0x7FFF + 1;
                                                        func_00634580(temp_a0_3, temp_a0_3, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
                                                        o->unk4E4[0] = 0.0f;
                                                        o->unk4E4[1] = 0.0f;
                                                        o->unk4E4[2] = 0.0f;
                                                        return;
                                                    }
                                                    o->act[2] = temp_a0_2 + 1;
                                                    func_0055C520((Thing *)o);
                                                    func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD630 + ((u8) o->unkB99 * 0x30)));
                                                    temp_a0_4 = &o->unk92;
                                                    FIELD(frame, s16, 0x5C) = var_s1->rot[1] + 0x7FFF + 1;
                                                    func_00634580(temp_a0_4, temp_a0_4, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
                                                    return;
                                                }
                                                if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                                                    o->act[2] += 1;
                                                }
                                                temp_a0_5 = &o->unk92;
                                                FIELD(frame, s16, 0x5C) = var_s1->rot[1] + 0x7FFF + 1;
                                                func_00634580(temp_a0_5, temp_a0_5, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
                                                return;
                                            }
                                            o->act[2] = temp_a0_2 + 1;
                                            func_0055C520((Thing *)o);
                                            func_005A4880(o, 0.0f, -8.0f, (s16 *)(D_006DD630 + ((((u8) o->unkB99 * 6) + 1) * 8)));
                                            func_0055C4E0((Thing *)o);
                                            o->unk92 = var_s1->rot[1] + 0x7FFF + 1;
                                            FIELD((frame + 0x50), s64, 0) = (s64) FIELD(&D_006DD8C8, s64, 0);
                                            FIELD((frame + 0x50), f32, 8) = (f32) D_006DD8C8.z;
                                            func_00191410((f32 *)(frame + 0x50), FIELD(var_s1->model, f32 *, 0x86C));
                                            o->unk38[0] = FIELD(frame, f32, 0x50) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x30);
                                            o->unk38[1] = FIELD(frame, f32, 0x54) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x34);
                                            o->unk38[2] = FIELD(frame, f32, 0x58) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x38);
                                            o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
                                            o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
                                            o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
                                            func_00636770(o, 0x2AU);
                                            return;
                                        }
                                        if (((s8)(func_0055C030((Thing *)o, 1.0f))) == 2) {
                                            func_00636770(o, 0x2BU);
                                        }
                                        if (o->unkB1E == 0x63) {
                                            o->unkB1E = 0;
                                            o->act[2] = 0xA;
                                            return;
                                        }
                                        FIELD((frame + 0x40), s64, 0) = (s64) FIELD(&D_006DD8D8, s64, 0);
                                        FIELD((frame + 0x40), f32, 8) = (f32) D_006DD8D8.z;
                                        func_00191410((f32 *)(frame + 0x40), FIELD(var_s1->model, f32 *, 0x86C));
                                        o->unk38[0] = FIELD(frame, f32, 0x40) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x30);
                                        o->unk38[1] = FIELD(frame, f32, 0x44) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x34);
                                        o->unk38[2] = FIELD(frame, f32, 0x48) + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x38);
                                        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
                                        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
                                        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
                                        return;
                                    }
                                    o->act[2] = temp_a0_2 + 1;
                                    func_0055C520((Thing *)o);
                                    func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD630 + ((((u8) o->unkB99 * 6) + 3) * 8)));
                                    func_0055C4E0((Thing *)o);
                                    if (var_s1 != NULL) {
                                        var_s1->unkB1E = 4;
                                        o->unk92 = var_s1->rot[1] + 0x7FFF + 1;
                                    }
                                } else {
                                    func_0055C030((Thing *)o, 1.0f);
                                    FIELD(frame, u8, 0x5F) = 0;
                                    if (o->unk188 != 0) {
                                        temp_f2 = func_005E5B40(o->unk38, (frame + 0x5F), 0xFF) - D_00239CD0;
                                        if ((FIELD(frame, u8, 0x5F) == 2) || (FIELD(frame, u8, 0x5F) == 0)) {
                                            if ((o->unk38[1] + o->unk4E4[1]) < temp_f2) {
                                                o->act[2] += 1;
                                                o->unk4E4[1] = 0.0f;
                                                o->unk38[1] = temp_f2;
                                            }
                                        } else {
                                            if ((o->unk38[1] + o->unk4E4[1]) < (o->unk184 - 220.0f)) {
                                                o->act[2] = 0x14;
                                                o->unk4E4[1] = 0.0f;
                                                o->unk38[1] = o->unk184 - 220.0f;
                                            }
                                            temp_f1 = o->unk184;
                                            temp_f2_2 = o->unk38[1];
                                            if (!(temp_f2_2 <= temp_f1) && ((temp_f2_2 + o->unk4E4[1]) <= temp_f1)) {
                                                func_001B7410(o, 2, 0);
                                            }
                                        }
                                    } else {
                                        temp_f3 = func_005E5B40(o->unk38, (frame + 0x5F), 0xFF) - D_00239CD0;
                                        if ((o->unk38[1] + o->unk4E4[1]) < temp_f3) {
                                            o->act[2] += 1;
                                            o->unk4E4[1] = 0.0f;
                                            o->unk38[1] = temp_f3;
                                        }
                                    }
                                }
                            } else {
                                o->act[2] = temp_a0_2 + 1;
                                if (o->unk188 == 0) {
                                    func_005ADB20(o);
                                }
                                func_0055C520((Thing *)o);
                                func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD630 + ((((u8) o->unkB99 * 6) + 4) * 8)));
                            }
                        } else if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                            o->act[0] = 3;
                            o->act[1] = 0x10;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                        }
                    } else {
                        o->act[2] = temp_a0_2 + 1;
                        o->unk544 = 0;
                        func_0055C520((Thing *)o);
                        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD630 + ((((u8) o->unkB99 * 6) + 2) * 8)));
                        o->unk92 = var_s1->rot[1] + 0x7FFF + 1;
                    }
                } else {
                    if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                        o->unkBA0 |= 0x140;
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
                    if (!(o->unk1E4 < 124.0f)) {
                        o->visible = 0;
                    }
                }
            } else {
                o->act[2] = temp_a0_2 + 1;
                func_0055C520((Thing *)o);
                func_005A4880(o, 0.0f, -32.0f, (s16 *)(D_006DD630 + ((((u8) o->unkB99 * 6) + 5) * 8)));
            }
        } else {
            if ((s8) o->unk1E8[9] & 0x10) {
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
                if (D_00306590.unkC != 0) {
                    var_f1 = 16.0f;
                } else {
                    var_f1 = 32.0f;
                }
                o->unkD8[1] = 60.0f / var_f1;
            }
            if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                o->act[0] = 1;
                o->act[1] = 0x4A;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
            }
        }
    } else {
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
        func_005E5B40(o->unk38, (frame + 0x5F), 3);
        if (FIELD(frame, u8, 0x5F) == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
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
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
    }
}


void func_006168B0(DrawObjFull *o) {
    u8 frame[0x60];
    Vec3 v2;
    Vec3 v;
    Thing *var_s1;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f1;
    u8 temp_s0;
    u8 var_v1;

    u8 *temp_v0;

    var_s1 = NULL;
    FIELD(frame, u8, 0x5F) = 0;
    temp_s0 = o->act[2];
    o->unk54A |= 0x1B;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return;
    }
    if (o->act[2] != 0) {
        var_s1 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        if (var_s1 == NULL) {
            o->act[2] = 0xFF;
        }
        if (o->type == 0) {
            if (var_s1->unkC26 != o->kind) {
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    o->act[2] = 5;
                    break;
                }
            }
        }
        if ((func_0060D820(var_s1) == 0) || (o->unkB1E == 6)) {
            var_v1 = 5;
            if (o->act[2] != 4) {
                var_v1 = 0xFF;
                switch (o->act[2]) {
                case 0:
                case 1:
                case 2:
                    var_v1 = 0xFF;
                case 3:
                    goto block_27;
                }
            } else {
block_27:
                o->act[2] = var_v1;
            }
        }
    }
    if (o->act[2] >= 5) {
        o->unk54A &= 0xFFFE;
    }
    if (o->act[2] != (temp_s0 & 0xFF)) {
        func_0064C620(o, 1);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xB0;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkB22 = 0;
        o->unkB1E = 0;
        o->unkB9D[2] = 0;
        temp_v0 = func_00631920(o->unkF4[0x54], o->unkF4[0x55]);
        if (temp_v0 == NULL) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return;
        }
        o->unkB24 = temp_v0;
        o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
        FIELD(temp_v0, s8, 0xB34) = 1;
        FIELD(temp_v0, s8, 0xB36) = 1;
        FIELD(temp_v0, u8, 0xB35) = (u8)o->kind;
        FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
        FIELD(temp_v0, s8, 0xB38) = 0x19;
        FIELD(frame, s16, 0x5C) = FIELD(temp_v0, s16, 0x92) + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
        NO_STEP(o);
        break;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD690 + ((u8)o->unkB99 * 0x30)));
        FIELD(frame, s16, 0x5C) = var_s1->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
        break;
    case 2:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[2]++;
        }
        FIELD(frame, s16, 0x5C) = var_s1->rot[1] + 0x8000;
        func_00634580(&o->unk92, &o->unk92, (const s16 *)(frame + 0x5C), 1.0f, 2.0f);
        break;
    case 3:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, -8.0f, (s16 *)(D_006DD690 + ((((u8)o->unkB99 * 6) + 1) * 8)));
        func_0055C4E0((Thing *)o);
        o->unk92 = var_s1->rot[1] + 0x8000;
        FIELD(&v2.x, s64, 0) = (s64)FIELD(&D_006DD8E8, s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)D_006DD8E8.z;
        func_00191410(&v2.x, FIELD(var_s1->model, f32 *, 0x86C));
        o->unk38[0] = v2.x + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x30);
        o->unk38[1] = v2.y + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x34);
        o->unk38[2] = v2.z + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x38);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        func_00636770(o, 0x2C);
        break;
    case 4:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) == 2) {
            func_00636770(o, 0x2D);
        }
        if (o->unkB1E == 0x63) {
            o->unkB1E = 0;
            o->act[2] = 0xA;
            return;
        }
        FIELD(&v.x, s64, 0) = (s64)FIELD(&D_006DD8F8, s64, 0);
        FIELD(&v.x, f32, 8) = (f32)D_006DD8F8.z;
        func_00191410(&v.x, FIELD(var_s1->model, f32 *, 0x86C));
        o->unk38[0] = v.x + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x30);
        o->unk38[1] = v.y + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x34);
        o->unk38[2] = v.z + FIELD(FIELD(var_s1->model, f32 *, 0x86C), f32, 0x38);
        o->unk38[0] -= FIELD(o->model->unk828, f32, 0x70);
        o->unk38[1] -= FIELD(o->model->unk828, f32, 0x74);
        o->unk38[2] -= FIELD(o->model->unk828, f32, 0x78);
        break;
    case 5:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD690 + ((((u8)o->unkB99 * 6) + 3) * 8)));
        func_0055C4E0((Thing *)o);
        if (var_s1 != NULL) {
            var_s1->unkB1E = 4;
            o->unk92 = var_s1->rot[1] + 0x8000;
        }
        break;
    case 6:
        func_0055C030((Thing *)o, 1.0f);
        FIELD(frame, u8, 0x5F) = 0;
        if (o->unk188 != 0) {
            temp_f2 = func_005E5B40(o->unk38, (frame + 0x5F), 0xFF) - D_00239CD0;
            if ((FIELD(frame, u8, 0x5F) == 2) || (FIELD(frame, u8, 0x5F) == 0)) {
                if ((o->unk38[1] + o->unk4E4[1]) < temp_f2) {
                    o->act[2]++;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = temp_f2;
                    return;
                }
            } else {
                if ((o->unk38[1] + o->unk4E4[1]) < (o->unk184 - 220.0f)) {
                    o->act[2] = 0x14;
                    o->unk4E4[1] = 0.0f;
                    o->unk38[1] = o->unk184 - 220.0f;
                }
                if (!(o->unk38[1] <= o->unk184) && ((o->unk38[1] + o->unk4E4[1]) <= o->unk184)) {
                    func_001B7410(o, 2, 0);
                    return;
                }
            }
        } else {
            temp_f3 = func_005E5B40(o->unk38, (frame + 0x5F), 0xFF) - D_00239CD0;
            if ((o->unk38[1] + o->unk4E4[1]) < temp_f3) {
                o->act[2]++;
                o->unk4E4[1] = 0.0f;
                o->unk38[1] = temp_f3;
            }
        }
        break;
    case 7:
        o->act[2]++;
        if (o->unk188 == 0) {
            func_005ADB20(o);
        }
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD690 + ((((u8)o->unkB99 * 6) + 4) * 8)));
        break;
    case 8:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[0] = 3;
            o->act[1] = 0x10;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    case 0xA:
        o->act[2]++;
        o->unk544 = 0;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD690 + ((((u8)o->unkB99 * 6) + 2) * 8)));
        o->unk92 = var_s1->rot[1] + 0x8000;
        break;
    case 0xB:
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->unkBA0 |= 0x140;
            func_005C5A90(o, 0);
            o->unk54F = 0xA0;
            o->act[0] = 4;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->unkBA0 |= 0x400000;
            func_0064C620(o, 1);
            NO_STEP(o);
        }
        if (!(o->unk1E4 < 124.0f)) {
            o->visible = 0;
        }
        break;
    case 0x14:
        o->act[2]++;
        func_0055C520((Thing *)o);
        func_005A4880(o, 0.0f, -32.0f, (s16 *)(D_006DD690 + ((((u8)o->unkB99 * 6) + 5) * 8)));
        break;
    case 0x15:
        if ((s8)o->unk1E8[9] & 0x10) {
            NO_STEP(o);
            if (D_00306590.unkC != 0) {
                var_f1 = 16.0f;
            } else {
                var_f1 = 32.0f;
            }
            o->unkD8[1] = 60.0f / var_f1;
        }
        if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
        }
        break;
    case 0xFF:
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3C : 0x1E;
        func_005E5B40(o->unk38, (frame + 0x5F), 3);
        if (FIELD(frame, u8, 0x5F) == 3) {
            o->act[0] = 1;
            o->act[1] = 0x4A;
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
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        break;
    }
}


void func_00618750(DrawObjFull *o) {
    Thing *var_s2;
    s32 var_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_s1;
    u8 *temp_v0;

    var_s2 = NULL;
    temp_s1 = o->act[2];
    o->unk54A |= 8;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
        return;
    }
    if (o->act[2] != 0) {
        var_s2 = &D_003FFCA0[FIELD((F2_D_00760631 + (o->unkB1D * 0x60)), u8, 0)];
        var_s0 = 0;
        if (var_s2 == NULL) {
            goto block_13;
        }
        if (var_s2->active == 0) {
            var_s0 = 1;
        }
        if ((func_0060D820(var_s2) == 0) || (o->unkB1E == 6)) {
            var_s0 = 1;
        }
        if ((o->type == 0) && (var_s2->unkC26 != o->kind) && ((s32) o->act[2] >= 2)) {
block_13:
            var_s0 = 1;
        }
        if (var_s0 != 0) {
            temp_a0 = o->act[2];
            if (temp_a0 != 4) {
                if (temp_a0 != 2) {

                } else {
                    o->act[2] = 0xFF;
                }
                goto block_27;
            }
            temp_a1 = o->unkB99;
            if (temp_a1 == 0) {
                if (o->unk1F2 != 1) {
                    goto block_23;
                }
                goto block_26;
            }
block_23:
            if ((temp_a1 == 1) && (o->unk1F2 == 0x33)) {
block_26:
                o->act[0] = 3;
                o->act[1] = 0x10;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1U);
                return;
            }
            goto block_27;
        }
        goto block_27;
    }
block_27:
    if (o->act[2] != (temp_s1 & 0xFF)) {
        func_0064C620(o, 1U);
    }
    temp_a0_2 = o->act[2];
    if (temp_a0_2 != 0xFF) {
        if (temp_a0_2 != 0xA) {
            if (temp_a0_2 != 9) {
                if (temp_a0_2 != 8) {
                    if (temp_a0_2 != 7) {
                        if (temp_a0_2 != 6) {
                            if (temp_a0_2 != 5) {
                                if (temp_a0_2 != 4) {
                                    if (temp_a0_2 != 3) {
                                        if (temp_a0_2 != 2) {
                                            if (temp_a0_2 != 1) {
                                                if (temp_a0_2 != 0) {
                                                    return;
                                                }
                                                o->act[2] = temp_a0_2 + 1;
                                                o->unk54F = 0xB0;
                                                o->unkD10[0] = 1;
                                                func_00635920(o);
                                                o->unkB22 = 0;
                                                o->unkB1E = 0;
                                                o->unkB9D[2] = 0;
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
                                                    func_0055C4E0((Thing *)o);
                                                    return;
                                                }
                                                o->unkB24 = temp_v0;
                                                o->unkB1D = FIELD(temp_v0, u8, 0xBB0);
                                                FIELD(temp_v0, s8, 0xB34) = 1;
                                                FIELD(temp_v0, s8, 0xB36) = 1;
                                                FIELD(temp_v0, u8, 0xB35) = (u8) o->kind;
                                                FIELD(temp_v0, DrawObjFull *, 0xB3C) = o;
                                                FIELD(temp_v0, s8, 0xB38) = 0xA;
                                                o->unk4E4[0] = 0.0f;
                                                o->unk4E4[1] = 0.0f;
                                                o->unk4E4[2] = 0.0f;
                                                return;
                                            }
                                            o->act[2] = temp_a0_2 + 1;
                                            goto block_47;
                                        }
block_47:
                                        o->act[2] += 1;
                                        o->unkE = 0;
                                        o->unk10 = 0;
                                        func_0055C520((Thing *)o);
                                        o->act[3] = func_0062DA50(o, (DrawObjFull *) var_s2, 0) != 0;
                                        o->unk92 = var_s2->rot[1] + ((o->act[3] == 0) ? 0x8000 : 0);
                                        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD7D0 + (((((o->act[3] == 0) ? 0 : 5) & 0xFF) + ((u8) o->unkB99 * 6)) * 8)));
                                        func_0055C4E0((Thing *)o);
                                        return;
                                    }
                                    if (((s8)(func_0055C030((Thing *)o, 1.0f))) == 1) {
                                        if (o->act[3] == 0) {
                                            func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD7D0 + ((((u8) o->unkB99 * 6) + 1) * 8)));
                                        } else {
                                            o->unk92 -= 0x8000;
                                            func_005A4880(o, 0.0f, 0.0f, (s16 *)(D_006DD7D0 + ((((u8) o->unkB99 * 6) + 1) * 8)));
                                        }
                                        func_0055C4E0((Thing *)o);
                                        o->act[2] += 1;
                                        func_00636770(o, 0x1AU);
                                    }
                                } else {
                                    if (((s8)(func_0055C030((Thing *)o, 1.0f))) == 2) {
                                        func_00636770(o, 0x1BU);
                                    }
                                    if (o->unk544 == 1) {
                                        o->unkB1E = 0;
                                        o->act[2] = 9;
                                        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD7D0 + ((((u8) o->unkB99 * 6) + 3) * 8)));
                                        return;
                                    }
                                    if (o->unkB1E == 0x63) {
                                        o->unkB1E = 0;
                                        o->act[2] += 1;
                                    }
                                }
                            } else {
                                if (var_s2 != NULL) {
                                    var_s2->unkB1E = 4;
                                }
                                func_0055C520((Thing *)o);
                                func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD7D0 + ((((u8) o->unkB99 * 6) + 2) * 8)));
                                o->act[2] += 1;
                            }
                        } else if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                            o->act[2] = 0xFF;
                        }
                    } else {
                        o->act[2] = temp_a0_2 + 1;
                        if (var_s2 != NULL) {
                            var_s2->unkB1E = 5;
                        }
                        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DD7D0 + ((((u8) o->unkB99 * 6) + 4) * 8)));
                    }
                } else if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                    o->act[2] = 0xFF;
                }
            } else if (((s8)(func_0055C030((Thing *)o, 1.0f))) > 0) {
                o->act[2] += 1;
            }
        } else {
            o->unkBA0 &= 0xFFEFFFFF;
            o->unk544 = 0;
            if (o->type == 1) {
                func_005C5A90(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0xA;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1U);
                return;
            }
            func_0062E1E0(o, 0xA);
        }
    } else {
        o->unk31[1] = (D_00306590.unkC == 0) ? 0x3CU : 0x1EU;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *)o);
    }
}

#endif

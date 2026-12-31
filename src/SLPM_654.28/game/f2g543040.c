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
#include "leech.h"
#include "model.h"
#include "motion.h"
#include "relation.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#include "zone.h"

#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

ItemInfo *func_00583E30(u8 i);
Obj250L *func_00620B70(s16 id);
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
Shot *func_00551E30(s32 where);
Shot *func_00552080(void *owner, s32 part, u8 kind, u8 item, const s32 *m, const f32 *pos, s16 time);
Thing *F2_func_0063E0D0(s32 arg0);
extern DrawObjFull *D_0023BDF4;
extern Obj250L *D_0023BDD8[2];
extern Thing D_003FFCA0[50];
extern Vec3 D_006D5490;
extern f32 D_00239CDC;
extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239D30;
extern f32 D_00239D54;
extern f32 D_00239D7C;
extern f32 D_00239DD8;
extern f32 D_00395EA4;
extern f32 D_00470910[4];
extern f32 D_006D5700[];
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 F2_D_00249250;
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern f32 F2_D_00475068;
extern f32 F2_D_00715C70[];
extern f32 F2_D_00717620[][2];
extern f32 F2_D_00717AD0[][3];
extern f32 F2_D_00717BC0[];
extern f32 F2_D_007195E0[][3];
extern s16 D_0023BDA4;
extern s16 D_0023BDC0;
extern s16 D_0023BE08;
extern s16 D_003967F4[][0x1E];
extern s16 F2_D_0024B0B0;
extern s32 D_0023BED8;
extern s32 D_0048AD94;
extern s32 F2_D_00249708;
extern s32 F2_D_00249AE0;
extern s32 F2_D_00249AE4;
extern s32 F2_D_00249AE8;
extern s32 F2_D_0048FE74;
extern s32 F2_D_0048FE80;
extern s32 F2_D_00490038;
extern s32 F2_D_00715C60[];
extern s32 F2_D_007173F0[];
extern s32 F2_D_00717830[];
extern s32 F2_D_00717870[];
extern s32 F2_D_007178E0[];
extern s32 F2_D_007178F0[];
extern s32 F2_D_00717900[];
extern s32 F2_D_00717C20[];
extern s32 F2_D_007293F8[];
extern s32 F2_D_0076AE20[];
extern s8 D_0023BF4C;
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AFB4[][6];
extern u16 D_0048C074[];
extern u32 D_0023BE14;
extern u32 F2_D_0048FE78[];
extern u8 *D_0023BDDC;
extern u8 *D_003937A0[0x40];
extern u8 *D_006FC680[];
extern u8 D_0023A7D0[];
extern u8 D_0023A8F0[];
extern u8 D_00341EB0[];
extern u8 D_00363950[];
extern u8 D_00394F24[];
extern u8 D_003AEF53;
extern u8 D_004747C1[];
extern u8 D_0048AFB2[];
extern u8 D_0048AFB8[];
extern u8 D_0048AFBA[];
extern u8 D_006D54D0[];
extern u8 D_006D54F0[];
extern u8 D_006D55F0[6][3];
extern u8 D_006D55F1[];
extern u8 D_006D55F2[];
extern u8 D_006D56A2[];
extern u8 D_006D57D0[];
extern u8 D_006DE480[];
extern u8 D_006E5945[];
extern u8 D_0071A04C[];
extern u8 D_0071A075[];
extern u8 F2_D_002496E4[];
extern u8 F2_D_003463B0[];
extern u8 F2_D_003B3394[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047972B[];
extern u8 F2_D_00479736[];
extern u8 F2_D_0047AC68[];
extern u8 F2_D_00715B80[];
extern u8 F2_D_00715B81[];
extern u8 F2_D_00715C80[];
extern u8 F2_D_00715CB0[];
extern u8 F2_D_00715CC0[];
extern u8 F2_D_00717378[];
extern u8 F2_D_00717400[];
extern u8 F2_D_00717590[];
extern u8 F2_D_00717591[];
extern u8 F2_D_007175C0[];
extern u8 F2_D_007175C1[];
extern u8 F2_D_007175C2[];
extern u8 F2_D_007177D0[];
extern u8 F2_D_007177D4[];
extern u8 F2_D_007178B0[];
extern u8 F2_D_007179C0[];
extern u8 F2_D_00717AB8[];
extern u8 F2_D_00717B70[];
extern u8 F2_D_00717BE0[];
extern u8 F2_D_00717C58[];
extern u8 F2_D_00719550[];
extern u8 F2_D_00719580[];
extern void *D_003967EC[][15];
extern void *D_006D4F20[];
extern void *D_006DA3A0[];
extern void *D_006FD720[];
extern void *D_006FD7C0[];
extern void *D_00707F30[];
f32 F2_func_0054C600(u8 *arg0, u8 *arg1, u8 *arg2, f32 fparg0);
f32 F2_func_005B3640(void *arg0);
f32 F2_func_0063C390(DrawObjFull *arg0, void *arg1, f32 fparg0);
f32 func_00191950(u32 a);
f32 func_00192740(s32 motion);
f32 func_005794A0(Thing *t, s8 i);
f32 func_006826A0(void *k, s32 frame, s32 n, s32 *end);
s16 F2_func_00557E10(u8 *arg0);
s16 func_003426E0(s16 id);
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4);
s32 F2_func_00543FD0(s32 arg0, s32 arg1);
s32 F2_func_0054B2B0(u8 *arg0, u8 *arg1);
s32 F2_func_00556050(DrawObjFull *arg0);
s32 F2_func_005563B0(DrawObjFull *arg0);
s32 F2_func_00556610(DrawObjFull *arg0);
s32 F2_func_00556720(DrawObjFull *arg0);
s32 F2_func_00556BE0(DrawObjFull *arg0);
s32 F2_func_00557EC0(u8 *arg0);
s32 F2_func_0055BEF0(void);
void F2_func_00562600(void *);
s32 F2_func_00562710(void *);
void F2_func_005628D0(void *, s32);
void F2_func_00562920(void *);
s32 F2_func_0057D270(void *arg0, void *arg1, void *arg2, u8 *arg3);
void F2_func_005B2C80(void *, s32, u32, s32);
s32 F2_func_00605260(DrawObjFull *arg0);
s32 F2_func_00611B60(Thing *arg0, void *arg1, u32 arg2, f32 fparg0);
s32 F2_func_0063DF50(void *arg0);
s32 F2_func_0070ADD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_00192500(FlBone *root, u16 id);
s32 func_001925C0(FlBone *root, s32 motion, u16 id);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001AF540(DrawObjFull *o);
f32 func_003400C0(u16);
f32 func_00340100(u16);
s32 func_00346BB0(s16 *a, s16 to, s16 step);
s32 func_00543300(void *e, void *m, s32 a, s32 b);
s32 func_005433B0(void *e, void *m, s32 a, s32 b);
s32 func_00549A20(f32 r, f32 *a, f32 *b, f32 *c, f32 *out);
s32 func_00549BB0(f32 r, f32 rr, f32 *a, f32 *b, f32 *c, f32 *out);
s32 func_00549EA0(f32 r, void *h, f32 *from, f32 *to, f32 *out);
s32 func_0054AA40(f32 r, f32 rr, f32 *c, f32 *to, f32 *at);
s32 func_0054AB30(f32 r, void *h, f32 *from, f32 *to);
s32 func_0054B520(u8 *a, u8 *t);
s32 func_0054B5C0(f32 wide, f32 len, void *h, f32 *from, f32 *dir);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);
s32 func_00554EE0(DrawObjFull *o);
s32 func_00555120(DrawObjFull *o);
s32 func_00555210(DrawObjFull *o);
s32 func_00555610(DrawObjFull *o);
s32 func_00555770(DrawObjFull *o);
s32 func_005558D0(DrawObjFull *o);
s32 func_00555950(DrawObjFull *o);
s32 func_00555A40(DrawObjFull *o);
s32 func_00555B30(DrawObjFull *o);
s32 func_00555BF0(DrawObjFull *o);
s32 func_00555C30(DrawObjFull *o);
s32 func_00555D50(DrawObjFull *o);
s32 func_00555F00(DrawObjFull *o);
s32 func_005561A0(DrawObjFull *o, s32 slot);
s32 func_005562F0(DrawObjFull *o);
s32 func_00556610(DrawObjFull *o);
s32 func_00556680(DrawObjFull *o);
s32 func_0055B6D0(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s32 func_0055D5F0(void *e, void *m, s32 a, s32 b);
s32 func_0055EA60(f32 *m);
s32 func_00578300(f32 f, u8 *t, u8 *a, void *d, u8 *k);
s32 func_005785B0(f32 f, u8 *t, u8 *a, void *d, u8 *k);
s32 func_00579B30(Thing *t, DrawObjFull *o);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005F7EC0(DrawObjFull *o);
s32 func_005F7F00(DrawObjFull *o);
s32 func_005F7FF0(DrawObjFull *o);
s32 func_005F8110(DrawObjFull *o);
s32 func_005F81F0(DrawObjFull *o);
s32 func_005F8230(DrawObjFull *o);
s32 func_005F8270(DrawObjFull *o);
s32 func_005F82E0(DrawObjFull *o);
s32 func_0061D000(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_00621060(Obj250L *p, EffectPart *e, s32 n, s32 flags);
s32 func_0062D6A0(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
s32 func_0069C9C0(void *e, void *m, s32 a, s32 b);
s32 func_006A1E40(void *e, void *m, s32 a, s32 b);
s32 func_006BDEA0(f32 r, f32 len, f32 wide, f32 *c, f32 *apex, f32 *dir, f32 *out);
s32 func_008330E0(DrawObjFull *o);
s32 F2_func_005511F0(Thing *arg0);
s32 F2_func_0055B610(f32 fparg0);
s8 func_00192760(s32 motion, f32 *out);
s8 func_0055C5D0(void *root, void *l, f32 speed);
s8 func_00574F30(Job *j, s8 yes, s8 no);
u16 func_00340140(const f32 *a, const f32 *b);
u8 func_00551690(u8 model);
u8 func_00558260(DrawObjFull *o, s16 turn);
u8 func_0055C190(DrawObjFull *o, u16 layer);
u8 func_005AC220(f32 *from, f32 *to, f32 *hit, f32 *m);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_005438C0(u8 n);
void *func_00551820(u8 id);
void *memset(void *p, s32 c, u32 n);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_00548740(Thing *arg0);
void F2_func_00548800(Thing *arg0);
void F2_func_00548A30(Thing *arg0);
void F2_func_00548B10(Thing *arg0);
void F2_func_00548D70(u8 *arg0, u8 arg1);
void F2_func_00548E30(Thing *arg0, s32 arg1);
void F2_func_00548E80(Thing *arg0, f32 fparg0);
void F2_func_0054B4F0(f32 *arg0, f32 *arg1, u8 *arg2);
void F2_func_0054CF20(u8 *arg0);
void F2_func_0054D0E0(u8 *arg0);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_0054D6A0(DrawObjFull *arg0);
void F2_func_00550E10(Thing *arg0);
void F2_func_00550EC0(u8 *arg0);
void F2_func_00551050(u8 *arg0);
void F2_func_005510E0(u8 *arg0);
void F2_func_005511A0(u8 *arg0);
void F2_func_005512F0(void);
void F2_func_00551360(u8 *arg0);
void F2_func_00551560(Thing *arg0);
void F2_func_005521B0(s32 a0, s32 a1, s32 a2, s32 a3);
void F2_func_00552730(u8 *arg0);
void F2_func_00553F40(Shot *arg0);
void F2_func_00553FE0(Shot *arg0);
void F2_func_005540D0(Shot *arg0);
void F2_func_005541A0(Shot *arg0);
void F2_func_00554250(Shot *arg0);
void F2_func_005542A0(Shot *arg0);
void F2_func_00557760(u8 *arg0);
void F2_func_00557820(u8 *arg0);
void F2_func_00557F30(Thing *arg0, f32 fparg0);
void F2_func_00558E50(DrawObjFull *arg0);
void F2_func_00559620(u8 *arg0);
void F2_func_005596B0(void);
void F2_func_00559740(Job *arg0);
void F2_func_005598F0(Job *arg0);
void F2_func_00559A70(Job *arg0);
void F2_func_00559BF0(Job *arg0);
void F2_func_00559DB0(Job *arg0);
void F2_func_00559F30(Job *arg0);
void F2_func_0055A110(Job *arg0);
void F2_func_0055A470(Job *arg0);
void F2_func_0055AA30(Job *arg0);
void F2_func_0055AD20(Job *arg0);
void F2_func_0055AF60(Job *arg0);
void F2_func_0055B000(Job *arg0);
void F2_func_0055B250(Thing *arg0);
void F2_func_0055B2F0(u8 *arg0);
void F2_func_0055B390(Thing *arg0);
void F2_func_0055B680(Thing *arg0);
void F2_func_0055B780(u8 *arg0);
void F2_func_0055DD90(DrawObjFull *arg0);
void F2_func_0055E5E0(DrawObjFull *arg0, s32 arg1, u16 arg2, f32 fparg0, f32 fparg1);
void F2_func_0055FC60(u8 *arg0);
void F2_func_0055FCE0(u8 *arg0);
void F2_func_0055FD20(Obj250L *arg0);
void F2_func_00561750(Obj250L *arg0);
void F2_func_00561940(Thing *arg0);
void F2_func_00561A30(u8 *arg0);
void F2_func_00561EE0(Thing *arg0);
void F2_func_00561F90(Thing *arg0);
void F2_func_00562040(Thing *arg0);
void F2_func_00562110(Thing *arg0);
void F2_func_00562250(Thing *arg0);
void F2_func_005622F0(Thing *arg0);
void F2_func_005625B0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B29C0(void *arg0);
void F2_func_005B3BF0(f32 *arg0);
void F2_func_005B3E00(void *arg0, void *arg1);
void F2_func_00631CE0(DrawObjFull *arg0);
void F2_func_0068C650(f32 *arg0, f32 *arg1, void *arg2);
void F2_func_0070AE60(void *arg0);
void F2_func_0070B2B0(void *arg0);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FA40(Mat44 *m, f32 x, f32 y, f32 z);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00192BE0(FlBone *b, f32 *parent);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B71C0(DrawObjFull *o, s32 se);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_001B8C60(u8 *o, u8 sound);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00540040(void);
void func_00540370(u32 n);
void func_005403A0(u32 n);
void func_005404B0(u32 n, u8 player);
void func_00540550(u32 n, u8 player);
void func_00540620(s32 row, s32 bit, s32 col);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540A30(u8 room, u8 door, s32 n);
void func_00540C00(u8 room, u8 bit);
void func_00541150(void *t);
void func_005412D0(void *o);
void func_005419D0(f32 *pos, f32 *dir);
void func_00541DD0(Obj250L *p);
void func_00542030(Obj250L *p);
void *func_00542290(Obj250L *p);
void func_00547E10(Obj250L *p, f32 *at);
void func_00548D80(u8 *t, void *h);
void func_00548DF0(u8 *t);
void func_00548E40(u8 *t, void *h);
void func_0054DF70(void *k);
void func_0054E7E0(DrawObjFull *o);
void func_0054F060(DrawObjFull *o);
void func_0054F340(DrawObjFull *o);
void func_00550220(u8 how, u8 id, DrawObjFull *o);

void func_00552680(Thing *t, f32 *m, f32 *pos, s16 *rot, u8 kind, u8 which);
void func_00552940(Shot *t);
void func_00552BA0(Shot *t);
void func_00552BB0(Shot *t);
void func_00552BF0(Shot *t);
void func_00552DF0(Shot *t);
void func_00552FA0(Shot *t);
void func_005531F0(Shot *t);
void func_00553300(Shot *t);
void func_00553390(Shot *t);
void func_005534E0(Shot *t);
void func_00553990(Shot *t);
void func_005539F0(Shot *t);
void func_00553EF0(Shot *t);
void func_00553FD0(Shot *t);
void func_00554280(Shot *t);
void func_00554440(Shot *t);
void func_00554EF0(DrawObjFull *o);
void func_00556800(DrawObjFull *o, s32 a);
void func_00556A00(DrawObjFull *o);
void func_00558440(DrawObjFull *o);
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend);
void func_0055C540(void *root, void *l, s32 motion, f32 start);
void func_0055CEF0(Thing *t, EnemyMotions *h, u16 m);
void func_0055D070(void *a, void *b, f32 frame_);
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
void func_0055E580(Obj250L *p);
void func_00560400(s32 unused, void **out, s32 n);
void func_00571C80(DrawObjFull *o);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574ED0(Job *j, s8 first);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00588E30(Job *j);
void func_0058EB70(u8 a, u16 b);
void func_00590B40(s32 a);
void func_005A3A70(DrawObjFull *o, u16 layer);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005D3160(void);
void func_005D3170(void);
void func_005E5BC0(const f32 *p, f32 *m, s32 want);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
void func_00621540(Obj250L *p);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00623520(u8 *o, s32 se, f32 *pos);
void func_00633CB0(DrawObjFull *o, u8 a, s32 n);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00639D30(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_00680410(Thing *t, f32 *pos);
void func_00683720(u8 n);
void func_006838D0(u8 n);

s32 F2_func_00543FD0(s32 arg0, s32 arg1) {
    return (arg1 & 0xFF) | D_006FC680[D_00306590.unk1A][FIELD(((u8 *)&F2_D_00476DD0 + 0x890 + (arg0 & 0xFF)), u8, 0)];
}


void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4) {
    u8 frame[0xB0];
    Obj250L *temp_v0;
    Obj250L *var_a1;
    s32 temp_fp;
    s32 temp_s4;
    u64 temp_s3;
    u64 var_s3;

    u8 temp_s5;

    if (arg0 != NULL) {
        temp_fp = arg4 & 0x80000000;
        var_s3 = (s64)arg4 << 0x21;
        if (temp_fp == 0) {
            var_a1 = *D_0023BDD8;
            if (var_a1 != NULL) {
                while ((var_a1->kind != 9) || (var_a1->unk5 != 0) || (var_a1->target != arg0)) {
                    var_a1 = var_a1->next;
                    if (var_a1 == NULL) {
                        var_s3 = (s64)arg4 << 0x21;
                        goto block_8;
                    }
                }
            } else {
                var_s3 = (s64)arg4 << 0x21;
                goto block_8;
            }
        } else {
block_8:
            temp_s3 = var_s3 >> 0x21;
            temp_s4 = (arg3 + temp_s3) * 2;
            temp_s5 = FIELD((F2_D_00715B80 + temp_s4), u8, 0);
            temp_v0 = func_00620B70((s16)temp_s5);
            if (temp_v0 != NULL) {
                temp_v0->kind = 9;
                temp_v0->unk5 = temp_fp != 0;
                func_00621600(temp_v0, temp_s5 & 0xFFFF, (s16)FIELD((F2_D_00715B81 + temp_s4), u8, 0));
                if ((s32)(u16)temp_v0->unk206 < 0xFF) {
                    func_00560400((s32)temp_v0, (void **)(frame + 0xA8), (s32)(u16)temp_v0->unk206);
                    temp_v0->update = func_00542030;
                    temp_v0->unk4 = arg3;
                    temp_v0->draw = F2_D_003463B0;
                    temp_v0->unkC = (s16)temp_s3;
                    temp_v0->ofs[0] = FIELD(arg2, f32, 0);
                    temp_v0->ofs[1] = FIELD(arg2, f32, 4);
                    temp_v0->ofs[2] = FIELD(arg2, f32, 8);
                    temp_v0->mtx = NULL;
                    if (arg1 != NULL) {
                        func_00190ED0(temp_v0->unk50.m[0], arg1);
                        temp_v0->mtx = &temp_v0->unk50;
                    }
                    temp_v0->target = arg0;
                    temp_v0->flags = 0x1A193;
                    func_00620C50(temp_v0, (EffectDef *) FIELD(frame, u8 *, 0xA8), (EffectPartDef *)FIELD(frame, s32, 0xAC), (s32)D_006DE480[temp_s5]);
                    return;
                }
                func_00620530(temp_v0);
            }
        }
    }
}


void F2_func_00548740(Thing *arg0) {
    s32 var_v0;

    u8 *temp_s1;

    arg0->unk54A = 0x17;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC36 = 0;
    temp_s1 = arg0->target;
    if (temp_s1 != NULL) {
        arg0->unkBD4 = func_00579AD0(arg0, (DrawObjFull *) temp_s1);
        arg0->unkBD8 = func_00579B30(arg0, (DrawObjFull *) temp_s1);
    }
    ((s16 (*)(Thing *)) F2_D_00715C60[arg0->act[0]])(arg0);
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_00548800(Thing *arg0) {
    f32 temp_f0;
    f32 var_f1;
    f32 var_f20;
    s32 temp_s1;
    s32 var_s1;
    s32 var_s2;
    s32 temp_v0;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->shadow = 0;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unkC94 |= 0x40;
    arg0->unkC94 |= 0x201;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 0xD;
    arg0->unk552 = 0xD;
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    memset(arg0->unkBE8, 0, 4U);
    memset(&arg0->unkC, 0, 8U);
    arg0->unkC8C = 0x10000;
    temp_v0 = arg0->unkBAC[1];
    if ((s32) temp_v0 >= 0) {
        var_f1 = (f32) temp_v0;
    } else {
        var_f1 = 2.0f * (f32) ((temp_v0 >> 1) | (temp_v0 & 1));
    }
    arg0->unkBCC = 10.0f * var_f1;
    if (D_00306590.unk1A == 0x1E) {
        if (D_00306590.unk1C != 2) {
            goto block_6;
        }
        goto block_9;
    }
block_6:
    if (D_00306590.unk1A == 0x1A) {
        if (D_00306590.unk1C == 4) {
block_9:
            var_s1 = -1;
            var_f20 = 1000.0f;
            var_s2 = 0;
            do {
                temp_f0 = func_00191A70(arg0->pos[0] - F2_D_00715C70[var_s2]);
                if (!(var_f20 <= temp_f0)) {
                    var_f20 = temp_f0;
                    var_s1 = var_s2;
                }
                var_s2 += 1;
            } while (var_s2 < 3);
            arg0->unkC38 = (u8) var_s1;
        }
    }
    F2_func_00548D70((u8 *)arg0, 1U);
    temp_s1 = (func_001ADEF0(1) & 0xFFFF & 1) + 0x64;
    func_0055BC70(arg0, (f32) ((s32) (func_001ADEF0(1) & 0xFFFF) % 120), temp_s1, 0.0f);
    func_0055C4E0(arg0);
}


void F2_func_00548A30(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0xD);
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_00548E30(arg0, (arg0->act[3] & 1) + 0x64);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) == 2) {
            arg0->unkC--;
            if (arg0->unkC < 0) {
                arg0->act[2] = 0;
                return;
            }
        } else {
            if (func_00604000(arg0, 0xFA) != 0) {
                F2_func_00548D70((u8 *)arg0, 2);
            }
        }
        break;
    }
}


void F2_func_00548B10(Thing *arg0) {
    f32 sp20[0x10];         /* (what is known: its address is handed on) */
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;

    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0xDU);
    temp_a0 = arg0->act[2];
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            return;
        }
        arg0->act[2] = temp_a0 + 1;
        arg0->parts[0x21] &= 0xFE;
        F2_func_00548E30(arg0, 0xFA);
        func_005A9960(arg0, 0xE, 1U);
        func_005A9960(arg0, 0xB9, 1U);
        func_001B79B0(arg0, 2, 0);
        arg0->unkC37 = 0;
        if (D_00306590.unk1A == 0x1E) {
            if (D_00306590.unk1C != 2) {
                goto block_6;
            }
            goto block_8;
        }
block_6:
        if (D_00306590.unk1A == 0x1A) {
            if (D_00306590.unk1C == 4) {
block_8:
                FIELD(sp20, s64, 0) = (s64) FIELD(F2_D_00715C80, s64, 0);
                FIELD(sp20, f32, 8) = (f32) FIELD(F2_D_00715C80, f32, 8);
                arg0->unkC37 = 1;
                temp_a0_2 = arg0->unkC38;
                if ((s32) temp_a0_2 >= 0) {
                    sp20[0] = F2_D_00715C70[(s32) temp_a0_2 % 3];
                    F2_func_005B27F0(0x31, NULL, sp20, 0, 2.0f);
                }
            } else {
                goto block_11;
            }
        } else {
block_11:
            if (D_00306590.unk1A == 0x1E) {
                if (D_00306590.unk1C != 7) {
                    goto block_14;
                }
                goto block_17;
            }
block_14:
            if ((D_00306590.unk1A == 0x1A) && (D_00306590.unk1C == 5)) {
block_17:
                arg0->unkC37 = 2;
            }
        }
    } else {
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            F2_func_00548D70((u8 *)arg0, 1U);
        }
        if (!(FIELD(FIELD(arg0->model, u8 *, 0x854), f32, 0x34) <= 0.0f)) {
            temp_a1 = arg0->unkC37;
            if (temp_a1 == 1) {
                func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 3, 0);
            } else if (temp_a1 == 2) {
                func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 8, 0);
            }
            arg0->unkC37 = 0;
        }
    }
}


void F2_func_00548D70(u8 *arg0, u8 arg1) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, u8, 0xB) = 0;
    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    if (FIELD(arg0, u8, 8) == 1) {
        FIELD(arg0, u8, 0xB) = (u8)(func_001ADEF0(1) & 0xFFFF & 3);
        FIELD(arg0, s16, 0xC) = (s16)((((s32)FIELD(arg0, u8, 0xB) >> 1) & 1) + 1);
        FIELD(arg0, s16, 0xE) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C);
    }
    FIELD(arg0, s8, 0xC54) = 0x18;
}


s32 F2_func_0054B2B0(u8 *arg0, u8 *arg1) {
    u8 temp_a3;
    u8 temp_a3_2;
    u8 temp_v0;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;

    u8 *temp_v1;

    temp_v0 = FIELD(arg0, u8, 0x19);
    if (!(temp_v0 & 0x80)) {
        temp_v1 = FIELD(arg0, u8 *, 8);
        if (temp_v1 == arg1) {
            return 0;
        }
        if (FIELD(temp_v1, u8 *, 0x28) == arg1) {
            return 0;
        }
        goto block_5;
    }
block_5:
    if ((D_0048BF60.unkC6 & 2) && (temp_v0 & 2)) {
        temp_a3 = FIELD(arg1, u8, 2);
        if (temp_a3 == 0) {
            if (FIELD(arg1, s32, 0xBB8) & 0x20) {
                if (!((temp_v0 | 5) & 2)) {
                    return 0;
                }
                return 1;
            }
            if (!((temp_v0 | 5) & 1)) {
                return 0;
            }
            return 1;
        }
        if (temp_a3 == 2) {
            temp_a0 = FIELD(arg0, u8 *, 8);
            if (FIELD(temp_a0, u8, 2) == 2) {
                if (FIELD(temp_a0, u8, 3) == FIELD(arg1, u8, 3)) {
                    return 0;
                }
                if (!((temp_v0 | 1) & F2_D_002496E4[temp_a3 & 0xFF])) {
                    return 0;
                }
                return 1;
            }
            temp_a0_2 = FIELD(temp_a0, u8 *, 0x28);
            if ((temp_a0_2 != NULL) && (FIELD(temp_a0_2, u8, 2) == 2) && (FIELD(temp_a0_2, u8, 3) == FIELD(arg1, u8, 3))) {
                return 0;
            }
            if (!((temp_v0 | 1) & F2_D_002496E4[temp_a3 & 0xFF])) {
                return 0;
            }
            return 1;
        }
        if (!((temp_v0 | 1) & F2_D_002496E4[temp_a3])) {
            return 0;
        }

        return 1;
    }
    temp_a3_2 = FIELD(arg1, u8, 2);
    if (temp_a3_2 == 0) {
        if (FIELD(arg1, s32, 0xBB8) & 0x20) {
            if (!(temp_v0 & 2)) {
                return 0;
            }
            return 1;
        }
        if (!(temp_v0 & 1)) {
            return 0;
        }
        return 1;
    }
    if (temp_a3_2 == 2) {
        temp_a0_3 = FIELD(arg0, u8 *, 8);
        if (FIELD(temp_a0_3, u8, 2) == 2) {
            if (FIELD(temp_a0_3, u8, 3) == FIELD(arg1, u8, 3)) {
                return 0;
            }
            if (!(temp_v0 & F2_D_002496E4[temp_a3_2 & 0xFF])) {
                return 0;
            }
            return 1;
        }
        temp_a0_4 = FIELD(temp_a0_3, u8 *, 0x28);
        if ((temp_a0_4 != NULL) && (FIELD(temp_a0_4, u8, 2) == 2) && (FIELD(temp_a0_4, u8, 3) == FIELD(arg1, u8, 3))) {
            return 0;
        }
        if (!(temp_v0 & F2_D_002496E4[temp_a3_2 & 0xFF])) {
            return 0;
        }
        return 1;
    }
    if (!(temp_v0 & F2_D_002496E4[temp_a3_2])) {
        return 0;
    }
    return 1;
}


void F2_func_0054B4F0(f32 *arg0, f32 *arg1, u8 *arg2) {
    f32 temp_f1;

    if (D_0023BF4C == 0) {
        FIELD(arg2, f32, 0) = (f32)FIELD(arg0, f32, 0);
        FIELD(arg2, f32, 4) = (f32)FIELD(arg0, f32, 4);
        goto block_6;
    }
    temp_f1 = FIELD(arg1, f32, 4) - D_00395EA4;
    if (!(temp_f1 < 50.0f) && (temp_f1 <= 250.0f)) {
        F2_func_0068C650(arg0, arg1, arg2);
        return;
    }
    FIELD(arg2, f32, 0) = (f32)FIELD(arg0, f32, 0);
    FIELD(arg2, f32, 4) = (f32)FIELD(arg0, f32, 4);
block_6:
    FIELD(arg2, f32, 8) = FIELD(arg0, f32, 8);
}


f32 F2_func_0054C600(u8 *arg0, u8 *arg1, u8 *arg2, f32 fparg0) {
    f32 temp_f1;
    f32 var_f0;
    f32 var_f20;

    u8 *var_s0;

    var_s0 = FIELD(arg1, u8 *, 8);
    var_f20 = 1.0f;
    if (FIELD(var_s0, u8, 2) == 9) {
        var_s0 = FIELD(var_s0, u8 *, 0x28);
    }
    switch ((func_0054B520(var_s0, arg0) & 0xFF)) {
    case 0:
        var_f20 = F2_func_0063C390((DrawObjFull *) var_s0, arg1, fparg0);
        FIELD(arg0, s32, 0x138) += (s16)func_00578300(var_f20, arg0, var_s0, FIELD(arg1, u8 *, 0x14), arg2);
        break;
    case 1:
    case 3:
        FIELD(arg0, s32, 0x138) += (s16)F2_func_0057D270(arg0, var_s0, FIELD(arg1, u8 *, 0x14), arg2);
        break;
    case 2:
        var_f20 = F2_func_0063C390((DrawObjFull *) var_s0, arg1, fparg0);
        FIELD(arg0, s32, 0x138) += (s16)func_005785B0(var_f20, arg0, var_s0, FIELD(arg1, u8 *, 0x14), arg2);
        break;
    default:
        FIELD(arg0, s32, 0x138) += FIELD(FIELD(arg1, u8 *, 0x14), s16, 2);
        FIELD(arg0, u16, 0x14E) += FIELD(FIELD(arg1, u8 *, 0x14), u8, 0x18);
        *arg2 = FIELD(FIELD(arg1, u8 *, 0x14), u8, 0x11);
        break;
    }
    var_f0 = (f32) -0x7FFF;
    temp_f1 = (f32)FIELD(arg0, s32, 0x138);
    if (temp_f1 >= var_f0) {
        var_f0 = (f32)0x7FFF;
        if (!(temp_f1 <= var_f0)) {
        } else {
            var_f0 = temp_f1;
        }
    }
    FIELD(arg0, s32, 0x138) = (s32)var_f0;
    return var_f20;
}


void F2_func_0054CF20(u8 *arg0) {
    Vec3 v;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 *temp_v1_2;

    u8 *temp_v1_3;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00715CB0, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_00715CB0, f32, 8);
    temp_s1 = FIELD(arg0, u8 *, 0x28);
    temp_s0 = FIELD(temp_s1, u8 *, 0x24);
    if (FIELD(temp_s1, u16, 0x1F2) != 0x15F) {
        FIELD(temp_s1, u8, 0xC55) = 1;
        FIELD(arg0, u8, 8) = 0xFF;
    }
    if (FIELD(arg0, u8, 8) != 0) {
        func_005436F0(arg0);
    } else {
        func_0018F9B0(FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), Mat44 *, 0x820), FIELD(temp_s0, f32, 0xB4), FIELD(temp_s0, f32, 0xB8), FIELD(temp_s0, f32, 0xBC));
        temp_a1 = FIELD(FIELD(temp_s0, u8 *, 0x34), u8 *, 0x874);
        temp_v0 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x820);
        FIELD(temp_v0, f32, 0x30) = (f32)FIELD(temp_a1, f32, 0x30);
        FIELD(temp_v0, f32, 0x34) = (f32)FIELD(temp_a1, f32, 0x34);
        FIELD(temp_v0, f32, 0x38) = (f32)FIELD(temp_a1, f32, 0x38);
        func_00191590(&v.x, (D_00239E18 * (f32)FIELD(temp_s0, u16, 0x92)) / 65536.0f);
        temp_v1 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x820);
        FIELD(temp_v1, f32, 0x30) += (v.x * FIELD(temp_s0, f32, 0xB4));
        temp_v1_2 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x820);
        FIELD(temp_v1_2, f32, 0x34) += (v.y * FIELD(temp_s0, f32, 0xB8));
        temp_v1_3 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s1, s32, 0x34)), u8 *, 0x820);
        FIELD(temp_v1_3, f32, 0x38) += (v.z * FIELD(temp_s0, f32, 0xBC));
        if (FIELD(temp_s1, u8, 0xC55) != 0) {
            FIELD(arg0, u8, 8) = 0xFF;
        }
    }
}


void F2_func_0054D0E0(u8 *arg0) {
    Vec3 v;
    u16 temp_a0;
    u8 temp_v1;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_s0;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;

    u8 *temp_v1_6;

    FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_00715CC0, s64, 0);
    FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_00715CC0, f32, 8);
    temp_s0 = FIELD(arg0, u8 *, 0x28);
    temp_a0 = FIELD(temp_s0, u16, 0x1F2);
    temp_v0 = FIELD(temp_s0, u8 *, 0x24);
    if ((temp_a0 != 0x15F) && (temp_a0 != 0x160)) {
        FIELD(temp_s0, u8, 0xC55) = 1;
        FIELD(arg0, u8, 8) = 0xFF;
    }
    temp_v1 = FIELD(arg0, u8, 8);
    switch (temp_v1) {
    case 0:
        FIELD(arg0, u8, 8) = (u8)(temp_v1 + 1);
        FIELD(temp_s0, s8, 0xF5) = 1;
    case 1:
        temp_a2 = FIELD(FIELD(temp_v0, u8 *, 0x34), u8 *, 0x838);
        temp_v1_2 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x820);
        FIELD(temp_v1_2, f32, 0x30) = (f32)FIELD(temp_a2, f32, 0x30);
        FIELD(temp_v1_2, f32, 0x34) = (f32)FIELD(temp_a2, f32, 0x34);
        FIELD(temp_v1_2, f32, 0x38) = (f32)FIELD(temp_a2, f32, 0x38);
        temp_a2_2 = FIELD(FIELD(temp_v0, u8 *, 0x34), u8 *, 0x838);
        temp_v1_3 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x824);
        FIELD(temp_v1_3, f32, 0x30) = (f32)FIELD(temp_a2_2, f32, 0x30);
        FIELD(temp_v1_3, f32, 0x34) = (f32)FIELD(temp_a2_2, f32, 0x34);
        FIELD(temp_v1_3, f32, 0x38) = (f32)FIELD(temp_a2_2, f32, 0x38);
        temp_a1 = FIELD(FIELD(temp_v0, u8 *, 0x34), u8 *, 0x838);
        temp_v0_2 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x828);
        FIELD(temp_v0_2, f32, 0x30) = (f32)FIELD(temp_a1, f32, 0x30);
        FIELD(temp_v0_2, f32, 0x34) = (f32)FIELD(temp_a1, f32, 0x34);
        FIELD(temp_v0_2, f32, 0x38) = (f32)FIELD(temp_a1, f32, 0x38);
        func_00191590(&v.x, (F2_D_0024928C * (f32)FIELD(temp_s0, u16, 0x92)) / 65536.0f);
        temp_v1_4 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x828);
        FIELD(temp_v1_4, f32, 0x30) += v.x;
        temp_v1_5 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x828);
        FIELD(temp_v1_5, f32, 0x34) += v.y;
        temp_v1_6 = FIELD(((FIELD(arg0, u8, 3) * 4) + FIELD(temp_s0, s32, 0x34)), u8 *, 0x828);
        FIELD(temp_v1_6, f32, 0x38) += v.z;
        if (FIELD(temp_s0, u8, 0xC55) != 0) {
            FIELD(arg0, u8, 8) = 0xFF;
        }
        break;
    default:
        FIELD(temp_s0, s8, 0xF5) = 0;
        func_005436F0(arg0);
        break;
    }
}


void F2_func_0054D6A0(DrawObjFull *arg0) {
    arg0->act[0] = 1;
    arg0->act[1] = 0xDF;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    func_00635920(arg0);
    arg0->act[3] = 0;
    func_0064C620(arg0, 3);
}


void F2_func_00550E10(Thing *arg0) {
    s32 var_v0;

    arg0->unk54A = 0x17;
    arg0->unkBA5 = 1;
    arg0->unkC36 = 0;
    if (arg0->unk4 == 0) {
        arg0->unkC94 &= ~0x100;
        if (arg0->hp <= 0) {
            var_v0 = arg0->unkC94 | 0x201;
        } else {
            var_v0 = arg0->unkC94 & ~0x201;
        }
        arg0->unkC94 = var_v0;
    }
    ((s16 (*)(Thing *)) F2_D_007173F0[arg0->act[0]])(arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_00550EC0(u8 *arg0) {
    s32 var_v0;

    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0x54F) = 0;
    if (FIELD(arg0, u8, 4) == 0) {
        FIELD(arg0, u8 *, 0x1D8) = F2_D_00717400;
        var_v0 = FIELD(arg0, s32, 0xCB0) | 0x201;
    } else {
        FIELD(arg0, s16, 0x10) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0xB4) / (s32)D_0023BF7C);
        var_v0 = FIELD(arg0, s32, 0xCB0) | 0x309;
    }
    FIELD(arg0, s32, 0xCB0) = var_v0;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x1002);
    FIELD(arg0, f32, 0x44) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(arg0, f32, 0x48) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(arg0, f32, 0x4C) = (f32)FIELD(arg0, f32, 0x40);
    FIELD(arg0, s16, 0xA0) = (s16)FIELD(arg0, s16, 0x90);
    FIELD(arg0, s16, 0xA2) = (s16)FIELD(arg0, s16, 0x92);
    FIELD(arg0, s16, 0xA4) = (s16)FIELD(arg0, s16, 0x94);
    FIELD(arg0, s16, 0xA6) = (s16)FIELD(arg0, s16, 0x96);
    FIELD(arg0, s8, 0x54D) = 0;
    FIELD(arg0, s8, 0x54E) = 0;
    memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4);
    memset((u8 *)(u8 *)arg0 + 0xC, 0, 8);
    if (FIELD((D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0) & 1) {
        FIELD(arg0, s16, 0x540) = 0;
        FIELD((D_0071A04C + (FIELD(arg0, u8, 0xBB0) * 0x60)), s16, 0) = 0;
        if (!(D_0048AD94 & 0x1000)) {
            func_005403E0(0x2C, 1);
        }
    }
    FIELD(arg0, s8, 8) = (s8)((FIELD(arg0, u8, 4) & 1) + 1);
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_00551050(u8 *arg0) {
    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 0x32) = 0xFF;
        return;
    }
    FIELD(arg0, s8, 0x32) = 0;
    F2_func_00551560((Thing *) arg0);
    if (FIELD(arg0, u8, 0x13F) != 0) {
        F2_func_005511F0((Thing *) arg0);
    }
    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 8) = 3;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s16, 0x10) = (s16)(0x2D / (s32)D_0023BF7C);
        FIELD(arg0, s8, 0xC54) = 2;
    }
}


void F2_func_005510E0(u8 *arg0) {
    s16 temp_v1;

    FIELD(arg0, s8, 0x32) = 0xFF;
    F2_func_00551560((Thing *) arg0);
    if ((D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) && (FIELD(arg0, u8, 9) == 0)) {
        temp_v1 = FIELD(arg0, s16, 0x10) - 1;
        FIELD(arg0, s16, 0x10) = temp_v1;
        if (temp_v1 < 0) {
            F2_func_00551360(arg0);
            FIELD(arg0, s16, 0x10) = (s16)((s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0xB4) / (s32)D_0023BF7C);
            FIELD(arg0, s8, 0xC54) = 1;
        }
    }
}


void F2_func_005511A0(u8 *arg0) {
    s16 temp_v1;

    FIELD(arg0, s8, 0x32) = 0xFF;
    temp_v1 = FIELD(arg0, s16, 0x10) - 1;
    FIELD(arg0, s16, 0x10) = temp_v1;
    if ((temp_v1 < 0) && !(D_0048AD94 & 0x1000)) {
        func_005403E0(0x2C, 1);
    }
}


s32 F2_func_005511F0(Thing *arg0) {
    DrawObjFull *temp_v0_2;

    s64 temp_v0;

    if (FIELD(arg0, s32, 0x138) <= 0) {
        return 0;
    }
    func_001B79B0(arg0, 0, 0);
    D_006F74F0[arg0->pad140[1]](arg0, 0x33);
    temp_v0_2 = func_00605D80(arg0);
    arg0->unk11C = temp_v0_2;
    func_006352F0(temp_v0_2);
    F2_func_005512F0();
    F2_func_00551360((u8 *)arg0);
    func_0058EC30(2.0f, 0, 0, 6);
    temp_v0 = (s8)(func_0060F0C0(arg0, temp_v0_2, 0x3E8));
    if (temp_v0 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    arg0->unkC36 = 2;
    return temp_v0;
}


void F2_func_005512F0(void) {
    Thing *var_a3;
    s32 var_a4;

    u8 temp_v1;

    var_a3 = D_003FFCA0;
    var_a4 = 0;
    do {
        if ((var_a3->active != 0) && ((temp_v1 = var_a3->kind, (temp_v1 == 0xB)) || (temp_v1 == 0xE))) {
            var_a3->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        }
        var_a4 += 1;
        var_a3 = (Thing *)((u8 *)var_a3 + 0xDB0);
    } while (var_a4 < 0x32);
}


void F2_func_00551360(u8 *arg0) {
    u8 frame[0x60];
    DrawObjFull *var_s1_2;
    s16 temp_a0;
    s32 temp_a1;
    s32 var_s2;
    s32 var_s2_2;
    u32 var_s1;
    u32 var_s3;
    u8 temp_s3;

    u8 *temp_v1;

    var_s2 = 0;
    temp_s3 = D_0048BF60.unk1D;
    var_s1 = 0;
    if (temp_s3 == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) {
        if (FIELD(arg0, u8, 9) != 0) {
            return;
        }
        if (D_0023BED8 >= 3) {
            FIELD(arg0, u8, 9) = 3;
            do {
                temp_a0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % (s32)D_0023BED8) & 0xFFFF;
                temp_a1 = 1 << temp_a0;
                if (!(var_s2 & temp_a1)) {
                    switch (var_s1) {
                    case 0:
                        FIELD(arg0, s16, 0xC) = temp_a0;
                        break;
                    case 1:
                        FIELD(arg0, s16, 0xE) = temp_a0;
                        break;
                    case 2:
                        FIELD(arg0, s8, 0xA) = (s8)temp_a0;
                        break;
                    }
                    var_s2 |= temp_a1;
                    var_s1 += 1;
                }
            } while (var_s1 < 3);
            if (((s32)(func_001ADEF0(1) & 0xFFFF) % 3) == 0) {
                var_s2_2 = 0;
                var_s1_2 = D_00476DD0;
                var_s3 = 0;
                while (var_s3 < (u32)D_0023BE14) {
                    if ((var_s1_2->active != 0) && (var_s1_2->visible != 0) && (var_s1_2->unk1E2 == D_00306590.unk1C) && !(var_s1_2->unkBA0 & 0x8DC8) && (func_00634640(var_s1_2, 0) == 0)) {
                        temp_v1 = (u8 *)((var_s2_2 * 4) + (s32)frame);
                        var_s2_2 += 1;
                        FIELD(temp_v1, u32, 0x50) = var_s3;
                    }
                    var_s3 += 1;
                    var_s1_2 = (DrawObjFull *)((u8 *)var_s1_2 + 0x1100);
                }
                if (var_s2_2 > 0) {
                    FIELD(arg0, s8, 0xB) = (s8)(FIELD(((((s32)(func_001ADEF0(1) & 0xFFFF) % var_s2_2) * 4) + (s32)frame), s32, 0x50) + 1);
                    return;
                }
                goto block_28;
            }
block_28:
            FIELD(arg0, s8, 0xB) = 0;
        }
    }
}


void F2_func_00551560(Thing *arg0) {
    u8 frame[0x30];
    f32 temp_f0;
    f32 var_f0;
    s32 temp_v1;
    s32 temp_a0;
    s64 temp_v1_2;
    s32 var_a2;
    s32 temp_a1;
    u8 *temp_a0_2;
    u8 *temp_v0;
    u8 *temp_v1_3;

    if (((s32) arg0->act[1] > 0) && (D_0023BED8 > 0)) {
        temp_v1 = arg0->unk12 - 1;
        arg0->unk12 = temp_v1;
        if (((s16)(temp_v1)) < 0) {
            arg0->act[1] -= 1;
            temp_a1 = arg0->act[1];
            temp_a0 = 3 - temp_a1;
            var_a2 = -1;
            if (temp_a0 != 3) {
                if (temp_a0 != 2) {
                    if (temp_a0 != 1) {

                    } else {
                        var_a2 = FIELD(arg0, s8, 0xC);
                    }
                } else {
                    var_a2 = FIELD(arg0, s8, 0xE);
                }
            } else {
                var_a2 = (s8) arg0->act[2];
            }
            temp_v1_2 = (s8)(var_a2);
            if (temp_v1_2 >= 0) {
                if ((temp_a1 == 1) && (arg0->act[3] != 0)) {
                    temp_a0_2 = D_00394F24 + (temp_v1_2 << 6);
                    FIELD((frame + 0x20), f32, 0) = FIELD(temp_a0_2, f32, 0);
                    FIELD((frame + 0x20), f32, 4) = (f32) FIELD(temp_a0_2, f32, 4);
                    FIELD((frame + 0x20), f32, 8) = (f32) FIELD(temp_a0_2, f32, 8);
                    temp_v0 = F2_D_0047AC68 + (arg0->act[3] * 0x1100);
                    arg0->unkC44[0] = FIELD(temp_v0, f32, 0);
                    arg0->unkC44[1] = FIELD(temp_v0, f32, 4);
                    arg0->unkC44[2] = FIELD(temp_v0, f32, 8);
                } else {
                    if ((temp_a1 == 0) && (arg0->act[3] != 0)) {
                        var_f0 = arg0->unkC44[2];
                        FIELD((frame + 0x20), f32, 0) = arg0->unkC44[0];
                        FIELD((frame + 0x20), f32, 4) = (f32) arg0->unkC44[1];
                    } else {
                        temp_v1_3 = D_00394F24 + (temp_v1_2 << 6);
                        var_f0 = FIELD(temp_v1_3, f32, 8);
                        FIELD((frame + 0x20), f32, 0) = FIELD(temp_v1_3, f32, 0);
                        FIELD((frame + 0x20), f32, 4) = (f32) FIELD(temp_v1_3, f32, 4);
                    }
                    FIELD((frame + 0x20), f32, 8) = var_f0;
                }
                temp_f0 = func_005E5B40((const f32 *)(frame + 0x20), (frame + 0x2F), 0xFF);
                FIELD(frame, f32, 0x24) = 424.0f + temp_f0;
                arg0->parts[0x21] &= 0xFE;
                if (arg0->unk4 != 0) {
                    arg0->pos[0] = FIELD(frame, f32, 0x20);
                    arg0->pos[1] = temp_f0;
                    arg0->pos[2] = FIELD(frame, s32, 0x28);
                }
                func_005524F0(arg0, arg0->mtx, (f32 *)(frame + 0x20), arg0->rot, 0xAU, 0U);
            }
            if ((s32) arg0->act[1] > 0) {
                arg0->unk12 = 0xA;
            }
        }
    }
}


void F2_func_005521B0(s32 a0, s32 a1, s32 a2, s32 a3) {
    F2_func_005521C0((u8 *) a0, (u8 *) a1, (u8 *) a2, (u8)a3);
}


Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3) {
    Mat44 *var_a1;
    Shot *temp_v0;
    f32 temp_v0_2;
    s32 temp_a6;
    s32 var_a0;

    u8 *var_s3;

    var_s3 = arg1;
    if ((arg3 & 0xFF) >= 0xD) {
        return NULL;
    }
    temp_v0 = func_00551E30(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->active = 1;
    temp_v0->type = 9;
    temp_a6 = (arg3 & 0xFF) * 4;
    temp_v0->item = arg3;
    var_a1 = &temp_v0->mtx;
    var_a0 = 8;
    temp_v0->kind = (u8)FIELD((F2_D_007175C0 + temp_a6), s8, 0);
    temp_v0->unk30 = (u8)FIELD((F2_D_007175C1 + temp_a6), s8, 0);
    temp_v0->update = func_00552940;
    temp_v0->draw = D_00341EB0;
    temp_v0->owner = arg0;
    temp_v0->unk31 = 0x40 - D_0023BDA4;
    temp_v0->unk12 = -1;
    temp_v0->pos[0] = FIELD(arg2, f32, 0);
    temp_v0->pos[1] = FIELD(arg2, f32, 4);
    temp_v0->pos[2] = FIELD(arg2, f32, 8);
    do {
        var_a0 -= 1;
        temp_v0_2 = FIELD(var_s3, f32, 4);
        var_a1->m[0][0] = FIELD(var_s3, f32, 0);
        var_s3 = (u8 *)((u8 *)var_s3 + 8);
        var_a1->m[0][1] = temp_v0_2;
        var_a1 = (Mat44 *)((u8 *)var_a1 + 8);
    } while (var_a0 > 0);
    temp_v0->vel[1] = 0.0f;
    temp_v0->vel[0] = 0.0f;
    temp_v0->vel[2] = 0.0f;
    func_005A9960((Thing *) temp_v0, (s32)FIELD((F2_D_007175C2 + temp_a6), u8, 0), 2);
    return temp_v0;
}


void F2_func_00553F40(Shot *arg0) {
    s16 temp_v1;

    switch (arg0->act[0]) {
    case 0:
        arg0->act[0]++;
        arg0->visible = 0;
        arg0->unkC = 0x4B;
        F2_func_005B3E00(arg0, arg0->owner);
    case 1:
        if ((arg0->unk13F != 0) || (temp_v1 = arg0->unkC - 1, arg0->unkC = temp_v1, (temp_v1 <= 0))) {
            arg0->act[0] += 1;
            arg0->unk115 |= 1;
            func_00552BA0(arg0);
        }
        break;
    }
}


void F2_func_00553FE0(Shot *arg0) {
    u8 frame[0x40];
    u8 *temp_s1;

    temp_s1 = arg0->owner;
    switch (arg0->act[0]) {
    case 0:
        arg0->act[0]++;
        F2_func_005B3640(arg0);
    case 1:
        arg0->pos[1] -= 51.0f;
        arg0->floor = func_005E5B40(arg0->pos, (frame + 0x3F), 0xFF);
        if (arg0->pos[1] < arg0->floor) {
            FIELD(temp_s1, f32, 0x38) = (f32)arg0->pos[0];
            FIELD(temp_s1, f32, 0x3C) = (f32)arg0->pos[1];
            FIELD(temp_s1, f32, 0x40) = (f32)arg0->pos[2];
            func_001B79B0((Thing *) temp_s1, 1, 0);
            FIELD(temp_s1, f32, 0x38) = (f32)FIELD(temp_s1, f32, 0x44);
            FIELD(temp_s1, f32, 0x3C) = (f32)FIELD(temp_s1, f32, 0x48);
            FIELD(temp_s1, f32, 0x40) = (f32)FIELD(temp_s1, f32, 0x4C);
            arg0->act[0] += 1;
            arg0->unk115 |= 1;
            func_00552BA0(arg0);
        }
        break;
    }
}


void F2_func_005540D0(Shot *arg0) {
    s16 temp_v1_2;

    if (arg0->act[0] == 0) {
        arg0->act[0]++;
        arg0->visible = 1;
        FIELD(arg0, s16, 0xE) = 0;
    }
    temp_v1_2 = FIELD(arg0, s16, 0xE);
    if (temp_v1_2 > 0) {
        FIELD(arg0, s16, 0xE) = (s16)(temp_v1_2 - 1);
    }
    if ((FIELD(arg0, s16, 0xE) <= 0) && (arg0->unk116 != 0)) {
        arg0->unk116 = 0;
        func_001B6FD0(arg0->pos, 0x36);
        FIELD(arg0, s16, 0xE) = 0xF;
    }
    if (D_0048AD90[arg0->unkC >> 5] & (1 << (arg0->unkC & 0x1F))) {
        arg0->unk115 |= 1;
        func_00552BA0(arg0);
    }
}


void F2_func_005541A0(Shot *arg0) {
    s16 temp_v1_2;

    if (arg0->act[0] == 0) {
        arg0->act[0]++;
        arg0->visible = 1;
    }
    if (arg0->unk116 != 0) {
        arg0->unk116 = 0;
        func_001B6FD0(arg0->pos, (func_001ADEF0(1) & 0xFFFF & 1) + 0x88);
    }
    if ((arg0->unk116 != 0) || (temp_v1_2 = arg0->unkC - 1, arg0->unkC = temp_v1_2, (temp_v1_2 <= 0))) {
        arg0->unk115 |= 1;
        func_00552BA0(arg0);
    }
}


void F2_func_00554250(Shot *arg0) {
    s16 temp_v1;

    if ((arg0->unk116 != 0) || (temp_v1 = arg0->unkC - 1, arg0->unkC = temp_v1, (temp_v1 <= 0))) {
        arg0->unk115 |= 1;
        func_00552BA0(arg0);
    }
}


void F2_func_005542A0(Shot *arg0) {
    s16 temp_v1_2;

    if (arg0->act[0] == 0) {
        arg0->act[0]++;
        arg0->visible = 1;
    }
    temp_v1_2 = FIELD(arg0, s16, 0xE);
    if (temp_v1_2 != 0) {
        FIELD(arg0, s16, 0xE) = (s16)(temp_v1_2 - 1);
        return;
    }
    if ((1 << (arg0->unkC & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + ((arg0->unkC >> 5) * 4)), s32, 0)) {
        arg0->unk115 |= 1;
        func_00552BA0(arg0);
    }
}


s32 F2_func_00556050(DrawObjFull *arg0) {
    Thing *temp_a6;

    u32 var_a4;

    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    if (arg0->act[2] != 0x15) {
        goto block_36;
    }
    if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 9) {
        if (*D_003967F4[arg0->unkC7C] <= 0) {
            arg0->act[2] = 0x16;
            func_0064C620(arg0, 1);
            goto block_36;
        }
        if (!(arg0->unk1E4 < 24.0f) && !(arg0->ctrl.cur & 0x20)) {
            arg0->act[2] = 0x16;
            func_0064C620(arg0, 1);
            goto block_36;
        }
        if ((func_001AF540(arg0) == 1) && (*D_003967D6[arg0->unkC7C] == 0x6C) && !(F2_D_00490038 & 0x200000) && !(FIELD(arg0, f32, 0x204) < FIELD(arg0, f32, 0x20C))) {
            var_a4 = 0;
loop_34:
            if (var_a4 >= 0x32) {
                arg0->unkC = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
                goto block_36;
            }
            temp_a6 = &D_003FFCA0[var_a4];
            if ((temp_a6->active != 0) && (temp_a6->visible != 0)) {
                switch (temp_a6->kind) {
                case 0x29:
                    if (((u32)(temp_a6->act[0] - 7) >= 2) && ((D_00306590.unk1A != 0x17) || (D_00306590.unk1C != 0xB))) {
                    case 0x2C:
                        if (D_00385490[arg0->kind][temp_a6->index].dist < 200.0f) {
                            if (arg0->unkC != 0) {
                                arg0->unkC--;
                                if (arg0->unkE != 0) {
                                    arg0->unkE--;
                                }
                                if (arg0->unkE == 0) {
                                    func_001B7310(arg0, 1);
                                    arg0->unkE = 1;
                                }
                            }
                            if (arg0->unkC == 0) {
                                func_005403E0(0x55, 1);
                            }
                            return 0;
                        }
                        var_a4 += 1;
                        goto loop_34;
                    }
                    var_a4 += 1;
                    goto loop_34;
                }
            } else {
                var_a4 += 1;
                goto loop_34;
            }
        } else {
            goto block_36;
        }
    } else {
block_36:
        if (arg0->unkCE2 & 0x80) {
            if (!(arg0->ctrl.cur & 0x440)) {
                
                            return 0;
            }
            if (func_00555210(arg0) != 0) {
                return 1;
            }

            return 0;
        }
        return 0;
    }
}


s32 F2_func_005563B0(DrawObjFull *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;

    s32 temp_s0;

    temp_s0 = F2_D_007293F8[arg0->unkBCD];
    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    switch (arg0->act[2]) {
    case 2:
        if (arg0->ctrl.pressed & 0x20) {
            temp_f1 = arg0->unk1E4;
            if (!(temp_f1 < FIELD(temp_s0, f32, 0))) {
                if (temp_f1 <= FIELD(temp_s0, f32, 4)) {
                    arg0->act[2] = 3;
                    return 1;
                }
                arg0->act[2] = 0xC;
                return 1;
            }
            arg0->act[2] = 0xC;
            return 1;
        }
    default:
        if (arg0->unkCE2 & 0x80) {
            if (!(arg0->ctrl.cur & 0x440)) {
                
                            return 0;
            }
            if (func_00555210(arg0) != 0) {
                return 1;
            }

            return 0;
        }
        return 0;
    case 5:
        if ((arg0->unkBCD == 1) && (arg0->ctrl.pressed & 0x20)) {
            temp_f1_2 = arg0->unk1E4;
            if (!(temp_f1_2 < FIELD(temp_s0, f32, 8))) {
                if (temp_f1_2 <= FIELD(temp_s0, f32, 0xC)) {
                    arg0->act[2] = 6;
                    return 1;
                }
                arg0->act[2] = 0xD;
                return 1;
            }
            arg0->act[2] = 0xD;
            return 1;
        }
        if (arg0->unkCE2 & 0x80) {
            if (!(arg0->ctrl.cur & 0x440)) {
                
                            return 0;
            }
            if (func_00555210(arg0) != 0) {
                return 1;
            }
        
            return 0;
        }
        return 0;
    case 8:
        if ((arg0->unkBCD == 1) && (arg0->ctrl.pressed & 0x20)) {
            temp_f1_3 = arg0->unk1E4;
            if (!(temp_f1_3 < FIELD(temp_s0, f32, 0x10))) {
                if (temp_f1_3 <= FIELD(temp_s0, f32, 0x14)) {
                    arg0->act[2] = 9;
                    return 1;
                }
                arg0->act[2] = 0xE;
                return 1;
            }
            arg0->act[2] = 0xE;
            return 1;
        }
        if (arg0->unkCE2 & 0x80) {
            if (!(arg0->ctrl.cur & 0x440)) {
                
                            return 0;
            }
            if (func_00555210(arg0) != 0) {
                return 1;
            }
        
            return 0;
        }
        return 0;
    }
}


s32 F2_func_00556610(DrawObjFull *arg0) {
    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    if (arg0->act[1] == 0x13) {
        if ((arg0->act[2] != 5) && (arg0->act[2] != 4) && (arg0->act[2] != 3)) {
            if (arg0->act[2] != 2) {
            } else if (arg0->unk1E4 < 4.0f) {
                if (!(arg0->ctrl.cur & 0x20)) {
                    arg0->act[2] = 4;
                    func_0064C620(arg0, 1);
                }
            } else {
                arg0->act[2] = 3;
                func_0064C620(arg0, 1);
            }
        }
    }
    if ((arg0->unkCE2 & 0x80) && ((arg0->ctrl.cur & 0xB3F) && (func_00555210(arg0) != 0))) {
        return 1;
    }
    return 0;
}


s32 F2_func_00556720(DrawObjFull *arg0) {
    u8 frame[0x40];
    Slot1468 *temp_v1_4;
    Thing *temp_v0;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_s0;
    u32 temp_v1_2;
    u8 temp_a1_2;
    u8 temp_s0_2;

    u8 *temp_v1_5;

    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    if (arg0->unkC7C != 0) {
        if (D_003967D0[arg0->unkC7C & 0xFF].active == 0) {
            func_005C13D0(arg0, arg0->unkC7C);
            arg0->unkC7C = 0;
        }
    }
    arg0->unkCA8 = func_005C1240(arg0);
    temp_s0 = D_006E5940[(u16)arg0->unkCA8].flags;
    arg0->unkBCE = F2_func_00557E10((u8 *)arg0);
    temp_a1_2 = arg0->act[2];
    temp_v1 = temp_s0 & 8;
    if ((s32)temp_a1_2 >= 0x15) {
        var_v0 = temp_s0 & 2;
        if (temp_v1 != 0) {
            if (((s32)temp_a1_2 >= 0x15) && (arg0->unkC == 0)) {
                if (arg0->ctrl.cur & 0x20) {
                    if (*D_003967F4[arg0->unkC7C] == 0) {
                        arg0->unkBA8 = 1.0f;
                        arg0->act[0] = 2;
                        arg0->act[1] = 0x32;
                        arg0->act[2] = 0xA;
                        arg0->act[3] = 0;
                        func_00635920(arg0);
                        func_0064C620(arg0, 1);
                        return 1;
                    }
                    goto block_25;
                }
                arg0->unkBA8 = 1.0f;
                arg0->act[0] = 2;
                arg0->act[1] = 0x32;
                arg0->act[2] = 0xA;
                arg0->act[3] = 0;
                func_00635920(arg0);
                func_0064C620(arg0, 1);
                return 1;
            }
            var_v0 = temp_s0 & 2;
            goto block_16;
        }
block_16:
        if (var_v0 == 0) {
            return 1;
        }
        if (temp_v1 != 0) {
            return 1;
        }
        if ((s32)temp_a1_2 >= 0x16) {
            return 1;
        }
        if (arg0->ctrl.released & 0xF) {
            arg0->act[0] = 2;
            arg0->act[1] = 0x32;
            arg0->act[2] = 0x16;
            arg0->act[3] = 0;
            func_00635920(arg0);
            return 1;
        }
        return 1;
    }
block_25:
    temp_v1_2 = arg0->ctrl.cur;
    if (!(temp_v1_2 & 0x440)) {
        arg0->act[0] = 2;
        arg0->act[1] = 7;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        return 1;
    }
    if (!(temp_v1_2 & 0x800)) {
        arg0->act[0] = 2;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_0064C620(arg0, 1);
        return 1;
    }
    if ((s32)temp_a1_2 < 0x14) {
        F2_func_00631CE0(arg0);
        if ((arg0->ctrl.pressed & 0x20) && (func_005562F0(arg0) != 0)) {
            return 1;
        }
        if ((arg0->ctrl.pressed & 0x10) && (func_00556680(arg0) != 0)) {
            return 1;
        }
        var_v0_2 = arg0->ctrl.cur & 0x400;
        if (!(arg0->ctrl.cur & 0xF)) {
            arg0->act[0] = 2;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            return 1;
        }
        goto block_47;
    }
    if (!(temp_v1_2 & 0xF)) {
        if (temp_v1_2 & 0x20) {
            if (temp_s0 & 8) {
                temp_s0_2 = arg0->act[3];
                arg0->act[0] = 2;
                arg0->act[1] = 2;
                arg0->act[2] = 0x1E;
                arg0->act[3] = 0;
                func_00635920(arg0);
                arg0->act[3] = temp_s0_2;
                return 1;
            }
            arg0->act[0] = 2;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
            return 1;
        }
        arg0->act[0] = 2;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        return 1;
    }
    if (arg0->unkC != 0) {
        return 1;
    }
    var_v0_2 = temp_v1_2 & 0x400;
block_47:
    if (var_v0_2 == 0) {
        return 0;
    }
    if (arg0->unkCDC == 0xFF) {
        arg0->unk24 = func_0062D6A0(arg0);
    }
    if (F2_func_00557EC0((u8 *)arg0) != 0) {
        arg0->unkCDC = 0xFF;
    }
    if (arg0->unkCDC != 0xFF) {
        temp_v0 = F2_func_0063E0D0((s32)arg0->unkCDC);
        temp_v1_4 = temp_v0->model;
        if ((temp_v1_4 == NULL) || (FIELD(temp_v1_4, s32, 0x820) == 0)) {
            FIELD((frame + 0x30), f32, 0) = temp_v0->pos[0];
            FIELD((frame + 0x30), f32, 4) = (f32)temp_v0->pos[1];
            FIELD((frame + 0x30), f32, 8) = (f32)temp_v0->pos[2];
        } else {
            temp_v1_5 = FIELD(((u8 *)temp_v1_4 + 0x820 + (temp_v0->unk551 * 4)), u8 *, 0);
            FIELD((frame + 0x30), f32, 0) = FIELD(temp_v1_5, f32, 0x30);
            FIELD((frame + 0x30), f32, 4) = (f32)FIELD(temp_v1_5, f32, 0x34);
            FIELD((frame + 0x30), f32, 8) = (f32)FIELD(temp_v1_5, f32, 0x38);
        }
        FIELD(frame, s16, 0x3E) = func_00346C50(arg0->unk38, (const f32 *)(frame + 0x30));
        func_00634580(&arg0->unk92, &arg0->unk92, (const s16 *)(frame + 0x3E), 1.0f, 4.0f);
    }
    if (D_006E5940[(u16)arg0->unkCA8].flags & 2) {
        func_00556800(arg0, 1);
    } else {
        func_00556800(arg0, 0);
    }
    return 0;
}


s32 F2_func_00556BE0(DrawObjFull *arg0) {
    f32 var_f0;
    f32 var_f0_2;

    f32 var_f2;

    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    switch (arg0->act[2]) {
    case 2:
        if (arg0->ctrl.pressed & 0x20) {
            if (FIELD((D_006E5945 + ((u16)arg0->unkCA8 * 0x44)), u8, 0) == 5) {
                if (arg0->act[3] != 6) {
                    goto block_12;
                }
                var_f2 = 64.0f;
            } else {
block_12:
                var_f2 = 38.0f;
            }
            if (arg0->act[3] >= 0) {
                var_f0 = (f32)arg0->act[3];
            } else {
                var_f0 = 2.0f * (f32)((arg0->act[3] >> 1) | (arg0->act[3] & 1));
            }
            if (arg0->unk1E4 < (var_f2 - var_f0)) {
                arg0->act[2] = ((arg0->act[3] & 0xFF) == 6) ? 0xC : 0xA;
                return 1;
            }
            if (arg0->unk1E4 <= var_f2) {
                arg0->act[2] = 3;
                return 1;
            }
            goto block_30;
        }
    default:
block_30:
        if (arg0->unkCE2 & 0x80) {
            if (!(arg0->ctrl.cur & 0x440)) {
                
                            return 0;
            }
            if (func_00555210(arg0) != 0) {
                return 1;
            }

            return 0;
        }
        return 0;
    case 5:
        if (arg0->ctrl.pressed & 0x20) {
            if (arg0->act[3] >= 0) {
                var_f0_2 = (f32)arg0->act[3];
            } else {
                var_f0_2 = 2.0f * (f32)((arg0->act[3] >> 1) | (arg0->act[3] & 1));
            }
            if (arg0->unk1E4 < (26.0f - var_f0_2)) {
                arg0->act[2] = 0xB;
                return 1;
            }
            if (arg0->unk1E4 <= 26.0f) {
                arg0->act[2] = 6;
                return 1;
            }
            goto block_30;
        }
        goto block_30;
    }
}


void F2_func_00557820(u8 *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f20;
    s16 var_s0;
    s16 var_v0;
    s32 temp_cond;

    s64 temp_v1;

    var_s0 = FIELD(arg0, s16, 0xBE6);
    var_f20 = func_00191A70(FIELD(arg0, f32, 0x4E4));
    temp_f0 = func_00191A70(FIELD(arg0, f32, 0x4EC));
    temp_cond = var_f20 < temp_f0;
    FIELD(arg0, s32, 0x4E8) = 0;
    FIELD(arg0, f32, 0x4E4) = 0.0f;
    if (!temp_cond) {
    } else {
        var_f20 = temp_f0;
    }
    FIELD(arg0, f32, 0x4EC) = var_f20;
    temp_f1 = 1.5f * FIELD(arg0, f32, 0xBD8);
    if (FIELD(arg0, f32, 0x4EC) < temp_f1) {
        FIELD(arg0, f32, 0x4EC) = temp_f1;
    }
    if (FIELD(arg0, s8, 0xFBA) != 0) {
        temp_v1 = (s16)(((FIELD(arg0, s16, 0xFAA) & 0xFFF0) - (FIELD(arg0, s16, 0xFB8) & 0xFFF0)));
        var_v0 = var_s0 + temp_v1;
        if ((temp_v1 & 0xFFFF) >= 0xE39) {
            FIELD(arg0, s8, 0xFBA) = 0;
            var_v0 = var_s0;
        }
        var_s0 = (s16)var_v0;
    }
    func_00191590((f32 *)((u8 *)(u8 *)arg0 + 0x4E4), (D_00239D30 * (f32)((var_s0 - FIELD(arg0, s16, 0x92)) & 0xFFFF)) / 65536.0f);
}


s16 F2_func_00557E10(u8 *arg0) {
    u8 frame[0x20];
    s32 temp_v1;

    s32 var_a3;

    FIELD((s32)frame, u128, 0) = (u128)FIELD(F2_D_00717620, u128, 0);
    FIELD((s32)frame, u128, 0x10) = (u128)FIELD(F2_D_00717620, u128, 0x10);
    var_a3 = 0;
    if (FIELD(arg0, s32, 0xBB8) & 0x800000) {
        return FIELD(arg0, s16, 0xBE6);
    }
    temp_v1 = FIELD(arg0, s32, 0xF90);
    if (temp_v1 & 1) {
        var_a3 = 1;
    }
    if (temp_v1 & 4) {
        var_a3 |= 2;
    }
    if (temp_v1 & 2) {
        var_a3 |= 4;
    }
    if (temp_v1 & 8) {
        var_a3 |= 8;
    }
    if (var_a3 == 0) {
        return FIELD(arg0, s16, 0xBE6);
    }
    return (s16)(s16)(FIELD(arg0, s16, 0x92) + FIELD(((var_a3 * 2) + (s32)frame), s16, 0));
}


s32 F2_func_00557EC0(u8 *arg0) {
    Thing *temp_v0;

    temp_v0 = F2_func_0063E0D0((s32)FIELD(arg0, u8, 0xCE4));
    if (temp_v0 == NULL) {
        return 1;
    }
    if (temp_v0->active == 0) {
        return 1;
    }
    if (temp_v0->type != 2) {
        return 0;
    }
    return (temp_v0->unkC94 & 1) != 0;
}


void F2_func_00558E50(DrawObjFull *arg0) {
    s32 temp_a0;
    s32 var_v0;

    arg0->unk54A |= 0x1F;
    arg0->unkBA0 |= 0x2000;
    if (arg0->act[3] == 0) {
        arg0->unk31[1] = 0xFF;
    }
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                arg0->act[2] = temp_a0 + 1;
                var_v0 = 0x31;
                if (arg0->act[3] == 0) {
                    var_v0 = 0x27;
                }
                arg0->unk54F = var_v0;
                arg0->unkD10[0] = 1;
                func_00635920(arg0);
                arg0->unk4E4[0] = 0.0f;
                arg0->unk4E4[1] = 0.0f;
                arg0->unk4E4[2] = 0.0f;
                return;
            }
            arg0->act[2] = temp_a0 + 1;
            func_0055C520((Thing *) arg0);
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *)(D_006D57D0 + (((arg0->act[3] == 0) ? 0xA : 0xD) * 8)));
            return;
        }
        if (((s8)(func_0055C030((Thing *) arg0, 1.0f))) > 0) {
            arg0->act[2] = 0xFF;
        }
        if (!(arg0->unk1E4 < 300.0f)) {
            arg0->unk31[1] = 0xFF;
        }
    } else {
        arg0->unk31[1] = 0xFF;
        func_0055C520((Thing *) arg0);
        if (arg0->act[3] != 0) {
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
        arg0->act[0] = 1;
        arg0->act[1] = 0xCD;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
    }
}


void F2_func_00559620(u8 *arg0) {
    if ((func_001AF4D0() == 1) && (FIELD(arg0, u8, 0x100) != 0)) {
        ((s16 (*)(u8 *)) F2_D_00717870[FIELD(arg0, u8, 2)])(arg0);
        return;
    }
    ((s16 (*)(u8 *)) F2_D_00717830[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_005596B0(void) {
    s32 temp_a1;

    u16 temp_v1;

    temp_v1 = FIELD((F2_D_003B3394 + (D_003AEF53 * 0x198)), u16, 0);
    if (temp_v1 < 0xC) {
        temp_a1 = temp_v1 * 8;
        D_00470910[0] = FIELD((F2_D_007177D0 + temp_a1), f32, 0);
        F2_D_00475068 = FIELD((F2_D_007177D4 + temp_a1), f32, 0);
        return;
    }
    D_00470910[0] = 0.0f;
    F2_D_00475068 = 0.0f;
}


void F2_func_00559740(Job *arg0) {
    u16 temp_v1;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_005D3160();
        FIELD(arg0, u16, 0x78) = (u16)arg0->args[3];
        break;
    case 1:
        temp_v1 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1;
        if (!(temp_v1 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_005D3170();
        func_00588E30(arg0);
        break;
    }
}


void F2_func_005598F0(Job *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;

    s8 temp_a2;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 3;
    }
    arg0->unk3 = 3;
    temp_a2 = arg0->step;
    switch (temp_a2) {
    case 0:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x04000000) {
            arg0->step = temp_a2 + 1;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            FIELD(arg0, s32, 0x74) = 0x28;
        }
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1;
        if (temp_v1 == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x74) = 0x6E;
            if (arg0->args[3] != 0xFF) {
                func_00574C00(arg0->args[3], 0x3C);
            }
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1_2;
        if (temp_v1_2 == 0) {
            arg0->step += 1;
        }
        break;
    case 3:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00559A70(Job *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;

    s8 temp_a2;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 3;
    }
    arg0->unk3 = 3;
    temp_a2 = arg0->step;
    switch (temp_a2) {
    case 0:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x08000000) {
            arg0->step = temp_a2 + 1;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            FIELD(arg0, s32, 0x74) = 0x28;
        }
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1;
        if (temp_v1 == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x74) = 0x6E;
            if (arg0->args[3] != 0xFF) {
                func_00574C00(arg0->args[3], 0x3C);
            }
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1_2;
        if (temp_v1_2 == 0) {
            arg0->step += 1;
        }
        break;
    case 3:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00559BF0(Job *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    s8 temp_a3;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 4;
    }
    arg0->unk3 = 4;
    temp_a3 = arg0->step;
    switch (temp_a3) {
    case 0:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x10000000) {
            arg0->step = temp_a3 + 1;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            FIELD(arg0, s32, 0x74) = 0x28;
        }
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1;
        if (temp_v1 == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x74) = 0x23;
            arg0->args[2] = 3;
            func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1_2;
        if (temp_v1_2 == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x74) = 0x4B;
            if (arg0->args[3] != 0xFF) {
                func_00574C00(arg0->args[3], 0x3C);
            }
        }
        break;
    case 3:
        temp_v1_3 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1_3;
        if (temp_v1_3 == 0) {
            arg0->step += 1;
        }
        break;
    case 4:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00559DB0(Job *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;

    s8 temp_a2;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 3;
    }
    arg0->unk3 = 3;
    temp_a2 = arg0->step;
    switch (temp_a2) {
    case 0:
        if (FIELD((u8 *)&D_0048AC10, s32, 0) & 0x20000000) {
            arg0->step = temp_a2 + 1;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
            }
            FIELD(arg0, s32, 0x74) = 0xA;
        }
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1;
        if (temp_v1 == 0) {
            arg0->step += 1;
            FIELD(arg0, s32, 0x74) = 0x8C;
            if (arg0->args[3] != 0xFF) {
                func_00574C00(arg0->args[3], 0x6E);
            }
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, s32, 0x74) - 1;
        FIELD(arg0, s32, 0x74) = temp_v1_2;
        if (temp_v1_2 == 0) {
            arg0->step += 1;
        }
        break;
    case 3:
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00559F30(Job *arg0) {
    u16 temp_v1;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 2;
        arg0->step += 1;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70((u8)FIELD(arg0, s8, 0x68), 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (arg0->args[4] != 0xFF) {
            func_00574C00(arg0->args[4], 0x3C);
        }
        FIELD(arg0, u16, 0x78) = 0x3C;
        break;
    case 1:
        temp_v1 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1;
        if (!(temp_v1 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_0055A110(Job *arg0) {
    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    switch (arg0->step) {
    case 0:
        arg0->unk3 = 3;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        arg0->step += 1;
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_005405F0(0x15, 1, arg0->player);
        func_005403E0(arg0->args[1], 1);
        func_001B6FD0(NULL, 0x6F);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_0055A470(Job *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_a0;
    s32 var_a2;
    s32 var_a4;
    s32 var_s1;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_v1_2;
    u8 *var_a1;
    u8 *temp_a1;

    u8 *temp_t6;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 8;
    }
    arg0->unk3 = 8;
    switch (arg0->step) {
    case 0:
        var_a2 = 0;
        var_a4 = 0 * 0x10;
        do {
            temp_t6 = (u8 *)D_00476DD0 + ((var_a4 + var_a2) << 8);
            if ((FIELD(temp_t6, s8, 0) != 0) && (FIELD(temp_t6, u8, 3) == D_0048BF60.unk1D)) {
                if (FIELD(temp_t6, u8, 0xBB0) == 5) {
                    if (arg0->args[4] == 4) {
                        if (*F2_D_0048FE78 & 0x400) {
                            arg0->step = 7;
                        } else {
                            arg0->step = 1;
                        }
                    }
                    if (arg0->args[4] == 5) {
                        if (*F2_D_0048FE78 & 0x800) {
                            arg0->step = 7;
                        } else {
                            arg0->step = 1;
                        }
                    }
                    if (arg0->args[4] == 0x12) {
                        if (*F2_D_0048FE78 & 0x1000) {
                            arg0->step = 7;
                        } else {
                            arg0->step = 1;
                        }
                    }
                    if (arg0->args[4] == 0x15) {
                        if (*F2_D_0048FE78 & 0x2000) {
                            goto block_24;
                        }
                        arg0->step = 1;
                    }
                } else {
block_24:
                    arg0->step = 7;
                }
            }
            var_a2 += 1;
            var_a4 = var_a2 * 0x10;
        } while (var_a2 < 8);
        arg0->wait = 0x1E;
        FIELD(arg0, f32, 0x30) = (f32)(1.0f / (f32)arg0->wait);
        FIELD(arg0, u8 *, 0x20) = NULL;
        var_a1 = D_0023BDDC;
        while (var_a1 != NULL) {
            if (FIELD(var_a1, u8, 0x30) == arg0->args[3]) {
                FIELD(arg0, u8 *, 0x20) = var_a1;
            }
            var_a1 = FIELD(var_a1, u8 *, 0x1C);
        }
        temp_v1_2 = FIELD(arg0, u8 *, 0x20);
        if (temp_v1_2 != NULL) {
            FIELD(temp_v1_2, f32, 0x198) = 0.0f;
            return;
        }
        break;
    case 1:
        if ((1 << (arg0->args[0] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[0] >> 5) * 4)), s32, 0)) {
            func_001B6FD0(NULL, 0x77);
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0x28);
            FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
            func_00574C00(0x11, 1);
            var_s1 = 0;
            D_0048BF60.unkB9 |= 4;
            arg0->step += 1;
            var_a0 = 0 * 0x10;
            do {
                temp_a1 = (u8 *)D_00476DD0 + ((var_a0 + var_s1) << 8);
                if ((FIELD(temp_a1, s8, 0) != 0) && (FIELD(temp_a1, u8, 3) == D_0048BF60.unk1D) && (FIELD(temp_a1, u8, 0xBB0) == 5)) {
                    if (arg0->args[4] == 4) {
                        func_005405F0(0x4A, 1, arg0->player);
                    }
                    if (arg0->args[4] == 5) {
                        func_005405F0(0x4B, 1, arg0->player);
                    }
                    if (arg0->args[4] == 0x12) {
                        func_005405F0(0x4C, 1, arg0->player);
                    }
                    if (arg0->args[4] == 0x15) {
                        func_005405F0(0x4D, 1, arg0->player);
                    }
                }
                var_s1 += 1;
                var_a0 = var_s1 * 0x10;
            } while (var_s1 < 8);
        }
        break;
    case 2:
        temp_a0_2 = FIELD(arg0, u8 *, 0x20);
        if (temp_a0_2 != NULL) {
            FIELD(temp_a0_2, s32, 0x214) = 0x3F800000;
            temp_f0 = FIELD(temp_a0_2, f32, 0x198) + FIELD(arg0, f32, 0x30);
            FIELD(temp_a0_2, f32, 0x198) = temp_f0;
            if (!(temp_f0 <= 1.0f)) {
                FIELD(temp_a0_2, f32, 0x198) = 1.0f;
                func_005405F0((u32)arg0->args[1], 1, arg0->player);
                arg0->step += 1;
            }
        }
        D_0048BF60.unkB9 |= 4;
        break;
    case 3:
        temp_a0_3 = FIELD(arg0, u8 *, 0x20);
        if (temp_a0_3 != NULL) {
            FIELD(temp_a0_3, s32, 0x214) = 0x3F800000;
            temp_f1 = FIELD(temp_a0_3, f32, 0x198) + (3.0f * -FIELD(arg0, f32, 0x30));
            FIELD(temp_a0_3, f32, 0x198) = temp_f1;
            if (temp_f1 < 0.0f) {
                FIELD(temp_a0_3, f32, 0x198) = 0.0f;
                arg0->step += 1;
            }
        }
        D_0048BF60.unkB9 |= 4;
        break;
    case 4:
        arg0->args[2]--;
        if (arg0->args[2] == 0) {
            arg0->step += 1;
        }
        D_0048BF60.unkB9 |= 4;
        break;
    case 5:
        temp_a0_4 = FIELD(arg0, u8 *, 0x20);
        if (temp_a0_4 != NULL) {
            FIELD(temp_a0_4, s32, 0x214) = 0x3F800000;
            temp_f0_2 = FIELD(temp_a0_4, f32, 0x198) + (3.0f * FIELD(arg0, f32, 0x30));
            FIELD(temp_a0_4, f32, 0x198) = temp_f0_2;
            if (!(temp_f0_2 <= 1.0f)) {
                FIELD(temp_a0_4, f32, 0x198) = 1.0f;
                arg0->step += 1;
            }
        }
        D_0048BF60.unkB9 |= 4;
        break;
    case 6:
        temp_a0_5 = FIELD(arg0, u8 *, 0x20);
        if (temp_a0_5 != NULL) {
            FIELD(temp_a0_5, s32, 0x214) = 0x3F800000;
            temp_f1_2 = FIELD(temp_a0_5, f32, 0x198) - FIELD(arg0, f32, 0x30);
            FIELD(temp_a0_5, f32, 0x198) = temp_f1_2;
            if (temp_f1_2 < 0.0f) {
                FIELD(temp_a0_5, f32, 0x198) = 0.0f;
                func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
                arg0->step += 1;
            }
        }
        D_0048BF60.unkB9 |= 4;
        break;
    case 8:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_0055AA30(Job *arg0) {
    DrawObjFull *temp_s1;

    temp_s1 = &D_00476DD0[D_0048BF60.unk1D];
    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        if (arg0->step == 0) {
            arg0->step = 3;
        }
        if (arg0->step == 1) {
            arg0->step = 3;
        }
        if (arg0->step == 2) {
            arg0->step = 2;
        }
        if (arg0->step == 3) {
            arg0->step = 3;
        }
        if (arg0->step == 4) {
            arg0->step = 3;
        }
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
        func_005405F0(0x1F, 1, arg0->player);
        func_005842A0(temp_s1, 0x313D);
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        func_005405F0((u32)arg0->args[2], 0, arg0->player);
        func_005405F0((u32)arg0->args[3], 0, arg0->player);
        func_00588E30(arg0);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        break;
    }
}


void F2_func_0055AD20(Job *arg0) {
    s16 temp_a0_3;

    switch (arg0->step) {
    case 0:
        arg0->step++;
        FIELD(arg0, s32, 0x78) = (s32)FIELD(((arg0->args[4] * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
    case 1:
        if (D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F))) {
            FIELD(((arg0->args[4] * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0) = 0;
        }
        temp_a0_3 = FIELD(((arg0->args[4] * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        if (temp_a0_3 <= 0) {
            arg0->step += 1;
            func_001B6FD0((f32 *)(F2_D_007178B0 + (arg0->args[1] * 0xC)), F2_D_007178E0[arg0->args[1]]);
            F2_func_005B2C80(F2_D_007178B0 + (arg0->args[1] * 0xC), 0x4000, arg0->args[1] + 4, 1);
            return;
        }
        if (FIELD(arg0, s32, 0x78) != temp_a0_3) {
            func_001B6FD0((f32 *)(F2_D_007178B0 + (arg0->args[1] * 0xC)), F2_D_007178F0[arg0->args[1]]);
            F2_func_005B2C80(F2_D_007178B0 + (arg0->args[1] * 0xC), 0x4000, arg0->args[1] + 4, 0);
        }
        FIELD(arg0, s32, 0x78) = (s32)FIELD(((arg0->args[4] * 2) + ((u8 *)&F2_D_00476DD0 + 0x910 + (arg0->args[3] << 6))), s16, 0);
        break;
    case 2:
        func_005403E0(arg0->args[0], 1);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_0055AF60(Job *arg0) {
    u8 *temp_v0;

    if (arg0->step != 0) {
        return;
    }
    temp_v0 = func_00543800(arg0, F2_func_0070AE60);
    if (temp_v0 != NULL) {
        FIELD(temp_v0, u8, 6) = func_00551690(FIELD(arg0, u8, 0x6C));
    }
    func_00588E30(arg0);
    func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
}


void F2_func_0055B000(Job *arg0) {
    u8 *temp_v0;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 3;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (F2_D_0048FE74 & 0x20000000) {
            if (arg0->args[4] != 0xFF) {
                func_00574C00(arg0->args[4], 0x3C);
            }
        }
        arg0->unk74[0x14] = 0x14;
        break;
    case 1:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
            arg0->unk74[0x14] = 0x3C;
            temp_v0 = func_00543800(arg0, F2_func_0070B2B0);
            if (temp_v0 != NULL) {
                FIELD(temp_v0, u8, 6) = func_00551690(2);
                FIELD(arg0, u8 *, 0x78) = temp_v0;
            }
        }
        break;
    case 2:
        arg0->unk74[0x14]--;
        if (!(arg0->unk74[0x14] & 0xFF)) {
            arg0->step += 1;
        }
        break;
    case 3:
        func_005405F0((u32)arg0->args[0], 1, arg0->player);
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_0055B250(Thing *arg0) {
    arg0->unk54A = 0x17;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    arg0->unkC94 |= 0x201;
    arg0->unkBA5 = 1;
    if ((func_0060EF30(arg0) != 0) && (arg0->unk13F != 0)) {
        arg0->act[0] = 2;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->unk32 = 0xFF;
    }
    ((s16 (*)(Thing *)) F2_D_00717900[arg0->act[0]])(arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_0055B2F0(u8 *arg0) {
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    if (FIELD(arg0, s16, 0x540) <= 0) {
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, s8, 1) = 0;
        return;
    }
    FIELD(arg0, s16, 0x540) = 1;
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 1) = 1;
    F2_D_0024B0B0 = 0;
    while (F2_D_0024B0B0 < 4) {
        FIELD(((u8 *)(u8 *)arg0 + (F2_D_0024B0B0 * 2)), s16, 0xC) = 0;
        F2_D_0024B0B0 += 1;
    }
    FIELD(arg0, s32, 0x1D8) = (s32)F2_D_00249708;
}


void F2_func_0055B390(Thing *arg0) {
    DrawObjFull *var_s0;
    DrawObjFull *var_s0_2;
    DrawObjFull *var_s0_3;
    f32 temp_f0;
    s16 temp_v1;
    u8 *temp_a0_2;

    u8 *temp_a1;

    if (func_0060EF30(arg0) != 0) {
        F2_D_0024B0B0 = 0;
        var_s0 = D_00476DD0;
loop_6:
        if (F2_D_0024B0B0 >= 4) {
            var_s0_2 = D_0023BDF4;
loop_15:
            if (var_s0_2 == NULL) {
                goto block_16;
            }
            if (((var_s0_2->kind == 1) || (var_s0_2->kind == 0x29)) && (var_s0_2->active != 0) && (var_s0_2->unk544 > 0) && (F2_func_00611B60(arg0, var_s0_2, 0x3FFC, 200.0f) != 0)) {
                arg0->act[0] = 2;
                arg0->act[1] = 0;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unk32 = 0xFF;
                return;
            }
            var_s0_2 = var_s0_2->next;
            goto loop_15;
        }
        if ((var_s0->active != 0) && (F2_func_00611B60(arg0, &D_00476DD0[F2_D_0024B0B0], 0x3FFC, 200.0f) != 0)) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
            arg0->unk32 = 0xFF;
            return;
        }
        var_s0 = (DrawObjFull *)((u8 *)var_s0 + 0x1100);
        F2_D_0024B0B0 += 1;
        goto loop_6;
    }
block_16:
    F2_D_0024B0B0 = 0;
    var_s0_3 = D_00476DD0;
    while (F2_D_0024B0B0 < 4) {
        if ((var_s0_3->unkCE8 & 0xFF000000) && (var_s0_3->unk1E2 == D_00306590.unk1C)) {
            temp_f0 = func_005794A0(arg0, (s8)var_s0_3->kind);
            if (temp_f0 < 400.0f) {
                if (F2_func_0063DF50(var_s0_3) != 0) {
                    F2_D_0048FE80 |= 0x2000;
                    temp_a0_2 = (u8 *)arg0 + (F2_D_0024B0B0 * 2);
                    temp_v1 = FIELD(temp_a0_2, s16, 0xC) - 1;
                    FIELD(temp_a0_2, s16, 0xC) = temp_v1;
                    if (temp_v1 <= 0) {
                        func_001B7310(var_s0_3, 0);
                        FIELD(((u8 *)arg0 + (F2_D_0024B0B0 * 2)), s16, 0xC) = F2_func_0055B610(temp_f0);
                        temp_a1 = (u8 *)arg0 + (F2_D_0024B0B0 * 2);
                        FIELD(temp_a1, s16, 0xC) = (s16)((s16)FIELD(temp_a1, s16, 0xC) / (s32)D_0023BF7C);
                    }
                }
            } else {
                FIELD(((u8 *)arg0 + (F2_D_0024B0B0 * 2)), s16, 0xC) = 1;
            }
        }
        var_s0_3 = (DrawObjFull *)((u8 *)var_s0_3 + 0x1100);
        F2_D_0024B0B0 += 1;
    }
}


s32 F2_func_0055B610(f32 fparg0) {
    if (fparg0 <= 100.0f) {
        return 0xA;
    }
    return (s16)(((s16)(0x1E - (s16)(((s64)(s32)((400.0f - fparg0) / 10.0f)))) + 0xA));
}


void F2_func_0055B680(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 0;
        arg0->hp = -1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        arg0->unkC36 = 0x36;
        break;
    case 0:
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->unk32 = 0xFF;
        arg0->hp = -1;
        FIELD((D_0071A04C + (arg0->set * 0x60)), s16, 0) = -1;
        func_005A9960(arg0, 0x98, 1);
        func_005A9960(arg0, 0x25, 1);
        F2_func_005B29C0(arg0);
        func_001B79B0(arg0, 0, 0);
        F2_D_0048FE74 |= 0x800;
        break;
    }
}


void F2_func_0055B780(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0x32) = 0xFF;
    *(D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)) |= 1;
}


s32 F2_func_0055BEF0(void) {
    return 0;
}


void F2_func_0055DD90(DrawObjFull *arg0) {
    arg0->unk54A |= 0x1F;
    arg0->unkBA0 |= 0x2000;
    arg0->unkBA4 |= 0x40;
    arg0->unk31[1] = 0xFF;
    arg0->unk553 = 0;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->unk54F = 0x30;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->act[2] += 1;
        NO_STEP(arg0);
    case 1:
        arg0->act[2] += 1;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 20.0f, (s16 *) F2_D_007179C0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) == 1) {
            arg0->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        NO_STEP(arg0);
        func_00571C80(arg0);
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


void F2_func_0055E5E0(DrawObjFull *arg0, s32 arg1, u16 arg2, f32 fparg0, f32 fparg1) {
    func_0055B6D0(arg0, (MotionSet *) arg0->motions[1], arg1, arg2, fparg0, fparg1);
    FIELD((((arg2 & 0xFFFF) << 5) + (u8 *)arg0), s16, 0x1F2) = (s16)arg1;
}


void F2_func_0055FC60(u8 *arg0) {
    f32 var_f2;

    u8 temp_v1;

    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 1) = 0;
    temp_v1 = FIELD(arg0, u8, 5);
    if (temp_v1 != 0) {
        if ((s32)temp_v1 >= 0) {
            var_f2 = (f32)temp_v1;
        } else {
            var_f2 = 2.0f * (f32)((temp_v1 >> 1) | (temp_v1 & 1));
        }
        FIELD(arg0, f32, 0xA8) = (f32)(1.0f - (D_00239D7C * var_f2));
        FIELD(arg0, s16, 0x23E) = (s16)(FIELD(arg0, s16, 0x23E) | 0x100);
    }
}


void F2_func_0055FCE0(u8 *arg0) {
    s16 temp_v1;

    temp_v1 = FIELD(arg0, s16, 0xC) - 1;
    FIELD(arg0, s16, 0xC) = temp_v1;
    if (temp_v1 < 0) {
        FIELD(arg0, s8, 8) = 2;
        FIELD(arg0, s8, 1) = 1;
        F2_func_0055FD20((Obj250L *) arg0);
    }
}


void F2_func_0055FD20(Obj250L *arg0) {
    Vec3 *temp_a0;
    s16 *temp_s1;
    s32 var_s0;
    u8 *temp_s0;

    temp_s0 = arg0->target;
    temp_a0 = &arg0->pos;
    func_003404F0((f32 *)temp_a0, (const f32 *)temp_a0, (const f32 *)((Vec3 *) arg0->vel));
    arg0->vel[1] += arg0->acc[1];
    arg0->ofs[0] = arg0->pos.x;
    arg0->ofs[1] = arg0->pos.y;
    arg0->ofs[2] = arg0->pos.z;
    if ((FIELD(temp_s0, s8, 1) == 0) || (arg0->pos.y <= FIELD(temp_s0, f32, 0x170))) {
        func_00621540(arg0);
        func_00620530(arg0);
        return;
    }
    temp_s1 = arg0->partIds;
    if (arg0->unkE >= 0) {
        var_s0 = 0;
        while (var_s0 < (s32) arg0->nparts) {
            arg0->unkF4[var_s0] = func_00621060(arg0, FIELD(((u8 *)temp_s1 + (var_s0 * 4)), EffectPart *, 0x20), (s32) temp_s1[var_s0], (s32) arg0->unk23E);
            var_s0 += 1;
        }
        arg0->unkE -= 2;
        arg0->unk10 += 2;
    }
}


void F2_func_00561750(Obj250L *arg0) {
    u8 frame[0x60];
    f32 temp_f1;
    u128 *var_a1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    u8 *var_a2;
    u8 *temp_a1;

    var_a2 = F2_D_00717BE0;
    var_a1 = (u128 *)(frame + 0x20);
    var_a0 = 3;
    do {
        var_a0 -= 1;
        *var_a1 = FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_a0 > 0);
    FIELD(var_a1, s64, 0) = (s64) FIELD(var_a2, s64, 0);
    FIELD(var_a1, f32, 8) = (f32) FIELD(var_a2, f32, 8);
    if (arg0->unk8[0] == 0) {
        arg0->unk8[0] = 1;
        arg0->unk1 = 1;
        temp_a1 = arg0->target;
        arg0->pos.x = FIELD(temp_a1, f32, 0x1F0) + FIELD(((arg0->unk4 * 0xC) + (s32)frame), f32, 0x20);
        arg0->pos.y = FIELD(temp_a1, f32, 0x1F4) + FIELD(((arg0->unk4 * 0xC) + (s32)frame), f32, 0x24);
        arg0->pos.z = FIELD(temp_a1, f32, 0x1F8) + FIELD(((arg0->unk4 * 0xC) + (s32)frame), f32, 0x28);
        arg0->vel[1] = 0.0f;
        arg0->acc[1] = F2_D_00249250 - ((f32) ((s32) (func_001ADEF0(1) & 0xFFFF) % 11) / 10.0f);
        arg0->rot[0] = 0x4000;
        FIELD(arg0, s16, 0x98) = (s16) ((func_001ADEF0(1) & 0xFFFF & 0x1FFF) - 0x1000);
    } else {
        arg0->pos.y += arg0->vel[1];
        arg0->vel[1] += arg0->acc[1];
        arg0->rot[0] += FIELD(arg0, s16, 0x98);
        temp_v1 = arg0->unkE - 1;
        arg0->unkE = temp_v1;
        if (((s16)(temp_v1)) < 0) {
            temp_f1 = arg0->colour[3] - 0.25f;
            arg0->colour[3] = temp_f1;
            if (temp_f1 < 0.0f) {
                arg0->colour[3] = 0.0f;
            }
        }
    }
    if ((arg0->colour[3] == 0.0f) || (temp_v1_2 = arg0->unk10 - 1, arg0->unk10 = temp_v1_2, (((s16)(temp_v1_2)) < 0))) {
        func_00620530(arg0);
    }
}


void F2_func_00561940(Thing *arg0) {
    s32 temp_v1;
    s32 var_v0;

    arg0->unk54A = 0x13;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    func_0060EB00(arg0);
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_00562710(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                F2_func_00562600(arg0);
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
    ((s16 (*)(Thing *)) F2_D_00717C20[arg0->act[0]])(arg0);
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_00717C58, &arg0->padCD0[8]);
    func_00576690(arg0, (s32) arg0->unkC36);
}


void F2_func_00561A30(u8 *arg0) {
    s32 temp_v1;

    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0x54F) = 1;
    FIELD(arg0, s32, 0xF0) = 0x3F800000;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s32, 0x1A8) = (s32) F2_D_00249AE0;
    FIELD(arg0, s32, 0x1D8) = (s32) F2_D_00249AE4;
    FIELD(arg0, f32, 0xC8C) = (f32) FIELD(F2_D_00249AE8, f32, 0);
    FIELD(arg0, f32, 0xC90) = (f32) FIELD(F2_D_00249AE8, f32, 4);
    FIELD(arg0, f32, 0xC94) = (f32) FIELD(F2_D_00249AE8, f32, 8);
    FIELD(arg0, f32, 0xC98) = (f32) FIELD(F2_D_00249AE8, f32, 0xC);
    FIELD(arg0, f32, 0x1AC) = (f32) FIELD(arg0, f32, 0xC8C);
    FIELD(arg0, f32, 0x1B0) = (f32) FIELD(arg0, f32, 0xC90);
    FIELD(arg0, f32, 0x1B4) = (f32) FIELD(arg0, f32, 0xC94);
    FIELD(arg0, f32, 0x1B8) = (f32) FIELD(arg0, f32, 0xC98);
    FIELD(arg0, f32, 0x1BC) = (f32) FIELD(arg0, f32, 0x1AC);
    FIELD(arg0, f32, 0x1C0) = (f32) FIELD(arg0, f32, 0x1B0);
    FIELD(arg0, f32, 0x1C4) = (f32) FIELD(arg0, f32, 0x1B4);
    FIELD(arg0, f32, 0x1C8) = (f32) FIELD(arg0, f32, 0x1B8);
    FIELD(arg0, s32, 0xCB0) = (s32) (FIELD(arg0, s32, 0xCB0) | 0x1040);
    FIELD(arg0, s32, 0xCB0) = (s32) (FIELD(arg0, s32, 0xCB0) | 0x201);
    FIELD(arg0, s32, 0x190) = 0x20FFFF;
    FIELD(arg0, s32, 0x194) = 0;
    FIELD(arg0, s8, 0x54D) = 1;
    FIELD(arg0, s8, 0x54E) = 1;
    FIELD(arg0, s8, 0xD00) = 0;
    FIELD(arg0, s8, 0xD14) = 0;
    FIELD(arg0, f32, 0x44) = (f32) FIELD(arg0, f32, 0x38);
    FIELD(arg0, f32, 0x48) = (f32) FIELD(arg0, f32, 0x3C);
    FIELD(arg0, f32, 0x4C) = (f32) FIELD(arg0, f32, 0x40);
    FIELD(arg0, s16, 0xA0) = (s16) FIELD(arg0, s16, 0x90);
    FIELD(arg0, s16, 0xA2) = (s16) FIELD(arg0, s16, 0x92);
    FIELD(arg0, s16, 0xA4) = (s16) FIELD(arg0, s16, 0x94);
    FIELD(arg0, s16, 0xA6) = (s16) FIELD(arg0, s16, 0x96);
    memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4U);
    memset((u8 *)(u8 *)arg0 + 0xC, 0, 8U);
    temp_v1 = FIELD((D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0);
    if (temp_v1 & 1) {
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, s8, 9) = 2;
        FIELD(arg0, s8, 0xA) = 5;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 1) = 0;
    } else {
        if (temp_v1 & 2) {
            FIELD(arg0, s8, 8) = 4;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 5;
        } else {
            FIELD(arg0, s8, 8) = 1;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
        }
        FIELD(arg0, s8, 0xB) = 0;
    }
    F2_func_00562600(arg0);
    FIELD(arg0, s8, 0xC54) = 0x18;
    F2_func_00562920(arg0);
}


void F2_func_005625B0(u8 *arg0, s32 arg1, s32 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8) FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8) FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_00562600(arg0);
    FIELD(arg0, s8, 0xC54) = 0x18;
}


void func_0054F060(DrawObjFull *o) {
    s32 temp_a0;

    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    temp_a0 = o->act[2];
    if (temp_a0 != 0xFF) {
        if (temp_a0 != 2) {
            if (temp_a0 != 1) {
                if (temp_a0 != 0) {
                    return;
                }
                o->unk54F = 0x26;
                o->unkD10[0] = 1;
                func_00635920(o);
                o->act[2] += 1;
                o->unk4E4[0] = 0.0f;
                o->unk4E4[1] = 0.0f;
                o->unk4E4[2] = 0.0f;
                func_00633CB0(o, 0U, (D_00306590.unkC == 0) ? 0x1E : 0xF);
                goto block_8;
            }
block_8:
            o->act[2] += 1;
            func_0055C520((Thing *) o);
            func_005A4880(o, 0.0f, 0.0f, (s16 *) D_0023A7D0);
            func_0055C4E0((Thing *) o);
            return;
        }
        if (func_0055C030((Thing *) o, 1.0f) != 0) {
            o->act[2] = 0xFF;
        }
    } else {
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
}


void func_0055CEF0(Thing *t, EnemyMotions *h, u16 m) {
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 var_a3;
    s32 var_a4;

    if ((t->type != 1) && (t->type != 0)) {
        temp_a0_2 = m & 0xFFFF;
        var_a3 = 0;
loop_15:
        temp_a2 = var_a3 & 0xFF;
        if (temp_a2 < (s32)h->per) {
            if (h->anims[(temp_a2 - h->count) + (((temp_a0_2 / 100) * 0xC8) + ((temp_a0_2 % 100) * h->per))] == 0) {
                var_a3 = (var_a3 + 1) & 0xFF;
                goto loop_15;
            }
        }
    } else {
        if (h->per != 1) {
            if (h->count == 0) {
                var_a4 = 0;
loop_8:
                temp_a2_2 = var_a4 & 0xFF;
                if (temp_a2_2 >= (s32)h->per) {
                    return;
                }
                if (h->anims[temp_a2_2 + (FIELD(((u8 *)h + ((m & 0xFFFF & 0x7FFF) * 2)), u16, 0xFA4) & 0x7FFF)] == 0) {
                    var_a4 = (var_a4 + 1) & 0xFF;
                    goto loop_8;
                }
            }
        }
    }
}

#endif

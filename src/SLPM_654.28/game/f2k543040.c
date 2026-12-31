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
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "mapmenu.h"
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
extern u8 D_0048AEB0[];
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);
void func_005ABBE0(f32 r, f32 *pos, void *o, s32 kind);
void func_00551590(u8 how, u8 id, void *o);
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)
extern u8 D_006E4A10[];

typedef struct {
    u8 m[4];
} Motions4;

DrawObjFull *func_00634C00(s32 id);
ItemInfo *func_00583E30(u8 i);
ItemObj *func_005813A0(u8 i);
ItemObj *func_0067B7A0(void *o);
Npc *func_006510E0(s32 back);
Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
Thing *F2_func_006EBE40(EnemySet *arg0, u8 *arg1);
Thing *func_0060D670(EnemySet *e);
Thing *func_0062D700(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern DrawObjFull *D_0023BF24;
extern MapSprite D_006FEE10[];
extern MapSprite D_006FEFF0[];
extern MapSprite D_006FF1F0[];
extern MapSprite D_006FF350[];
extern MapTile D_006FE570[];
extern MapTile D_006FE758;
extern MapTile D_006FE780;
extern Motions4 D_0023AE18;
extern MsgWork *D_0023BE7C;
extern Npc *D_0023BE00;
extern Npc *D_00386BA0[10];
extern Thing D_003FFCA0[50];
extern Vec4f **D_006F4CD8[];
extern char D_0070A7D0[];
extern char D_0070BF08[];
extern char D_0070BF10[];
extern char D_0070DDB0[];
extern f32 D_00239CA0;
extern f32 D_00239CD0;
extern f32 D_00239CF0;
extern f32 D_00239D14;
extern f32 D_00239D30;
extern f32 D_00239D84;
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;
extern f32 D_0023BEE8;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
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
extern f32 F2_D_0076AEC0;
extern f32 F2_D_0076AEDC;
extern f32 F2_D_0076AEE0;
extern f32 F2_D_0076AEEC;
extern f32 F2_D_0076AEF0;
extern s16 D_0023BB98;
extern s16 D_0023BDFC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006DC4E0[];
extern s16 D_006FF4B0[7][2];
extern s16 D_006FF4F0[16][2];
extern s16 D_006FF4F2;
extern s16 D_006FF512;
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];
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
extern s32 *D_0023BFC8;
extern s32 D_0023BEC0;
extern s32 D_0023BED8;
extern s32 D_0023BFB4;
extern s32 D_00281DBC[];
extern s32 D_00306620;
extern s32 D_0030664C[];
extern s32 D_00389658;
extern s32 D_00389668;
extern s32 D_0038966C;
extern s32 D_00389670;
extern s32 D_00389674;
extern s32 D_00389678;
extern s32 D_003967E8[];
extern s32 D_003AEF6C[];
extern s32 D_003AEF70[];
extern s32 D_0048AD94;
extern s32 D_0048BE88;
extern s32 D_0048BE98;
extern s32 D_0048BEA0;
extern s32 D_0048BEB0;
extern s32 D_0048BED0;
extern s32 D_0048BEE0;
extern s32 D_006FB4A0[];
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
extern s32 F2_D_004911B0;
extern s32 F2_D_007293F8[];
extern s32 F2_D_007350C4;
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern s32 F2_D_0076A6C0;
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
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
extern u32 D_00710C00[96][3];
extern u32 F2_D_0073C200[];
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFCC;
extern u8 D_0023A8F0[];
extern u8 D_0023B230[];
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;
extern u8 D_0023BFE0;
extern u8 D_002F88B3[];
extern u8 D_002F88B6[];
extern u8 D_00306646[];
extern u8 D_00389650[];
extern u8 D_00389695[];
extern u8 D_00395720[][0x40];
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
extern u8 D_006D8040[];
extern u8 D_006D8180[];
extern u8 D_006DAE00[];
extern u8 D_006DE700[];
extern u8 D_006E5945[];
extern u8 D_006F7B20[];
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
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 D_007209B0[];
extern u8 D_00720AA0[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;
extern u8 D_00724030[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_00249DE0[];
extern u8 F2_D_00249DF0[];
extern u8 F2_D_00249FC0[];
extern u8 F2_D_0024B1F8;
extern u8 F2_D_00308096;
extern u8 F2_D_00476DD0[];
extern u8 F2_D_0047B8B9[];
extern u8 F2_D_0047B8BA[];
extern u8 F2_D_00717378[];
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
extern void (*D_006D5C30[])(s32 a0);
extern void (*D_006D67AC[])(s32 a0);
extern void (*D_006E5600[])(s32 a0);
extern void (*D_006E5620[])(s32 a0);
extern void (*F2_D_00249FB4[])(s32 a0);
extern void (*F2_D_0071CE80[])(s32 a0);
extern void (*F2_D_00720238[])(s32 a0);
extern void (*F2_D_00720248[])(s32 a0, s32 a1);
extern void (*F2_D_00720258[])(s32 a0, s32 a1);
extern void (*F2_D_00721290[])(s32 a0);
extern void (*F2_D_0073C660[])(void);
extern void (*F2_D_00750340[])(s32 a0);
extern void *D_0023BFB8;
extern void *D_00360AE0[16][7];
extern void *D_003967EC[][15];
void F2_func_005B0640(u8 *arg0, s32 arg1, f32 fparg0);
void F2_func_005B3640(u8 *arg0);
void F2_func_0065A050(u8 *arg0, f32 fparg0, f32 fparg1);
void F2_func_006F76F0(u8 *arg0);
void F2_func_0070E4B0(DrawObjFull *arg0, s16 arg1, u16 arg2, f32 fparg0);
f32 F2_func_0070F800(u8 *arg0);
f32 F2_func_0070FAC0(u8 *arg0, s32 arg1);
f32 func_00191B50(f32 y, f32 x);
f32 func_00192740(s32 motion);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_005794A0(Thing *t, s8 i);
f32 func_005A40D0(DrawObjFull *o, s32 id, u16 which);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_006A89C0(s32 n);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00579590(Thing *t, s8 who);
s16 func_00583880(u8 a, u8 b);
s16 func_005C1210(u8 i);
s16 func_005C1240(DrawObjFull *o);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s32 F2_func_001C2E20(void);
s32 F2_func_001CE640(void);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_005E9AC0(u8 *arg0);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, u32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_0063C250(DrawObjFull *arg0, f32 fparg0);
s32 F2_func_006594C0(Thing *arg0);
s32 F2_func_00670530(u8 *arg0);
s32 F2_func_006705C0(u8 *arg0);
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
s32 F2_func_006B3710(u8 *arg0, s32 arg1);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B80C0(void);
s32 F2_func_0070AC80(u8 *arg0, f32 *arg1, f32 fparg0);
s32 func_00111AF0(s32 arg0, s32 arg1);
s32 func_00193920(void *l);
s32 func_001940B0(void *t);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(void *s);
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
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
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
s32 func_00605490(u8 ch, u8 mask);


s32 func_0060E0D0(Thing *t, u16 *list);
s32 func_00620530(Obj250L *p);
s32 func_00620ED0(Obj250L *p, EffectPart *e, s32 n);
s32 func_0062E0F0(DrawObjFull *obj);
s32 func_0062E880(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_00636F60(DrawObjFull *o);
s32 func_006371D0(DrawObjFull *o, u8 level);
s32 func_00650150(DrawObjFull *o, u8 *m);


s32 func_0065ECA0(u32 *args);
s32 func_0065EDA0(u8 *args);
s32 func_0065EE30(u32 *args);
s32 func_0065EEC0(u32 *args);
s32 func_00660B40(u32 *args);
s32 func_00661040(u32 *args);
s32 func_00679430(Thing *t);
s32 func_0067DEE0(void *s);
s32 func_00685590(DrawObjFull *p);
s32 func_006A6F60(void *v, s32 i, f32 *pos);
s32 func_006A7080(void *v, s32 x, s32 y, f32 *pos);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006A8860(u8 room, s16 y);
s32 func_006B5B30(MapSprite *s);
s32 func_006C3270(Thing *t, f32 *to, u16 heading, u16 frames);
s32 func_006CD740(u32 *args);
s32 printf(const char *f, ...);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s32 F2_func_0070E890(DrawObjFull *arg0, f32 fparg0);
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
u16 *func_001B4600(u8 *s, u16 *dst);
u16 func_00631F50(DrawObjFull *o);
u32 strlen(const char *s);
u8 *func_001B4290(s32 mode, u8 *font);
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit);
u8 F2_func_0069AF10(u8 *arg0);
u8 func_0034A290(void);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00637150(DrawObjFull *o);
u8 func_00679E60(Thing *t, s16 d, s16 turn);
void *func_005A3E60(DrawObjFull *o, s32 id);
void *func_005A3FB0(DrawObjFull *o, s8 set);
void *func_0067BFA0(s8 n);
void *func_00685190(s32 who, s32 i, s32 alt);
void *func_006854F0(void);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001A09A0(void);
void F2_func_001B82A0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_0034DBC0(s32 arg0);
void F2_func_00351EF0(void);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00544E90(u8 *arg0, f32 *arg1, u8 *arg2, u8 arg3, s32 arg4);
void F2_func_0054D2E0(u8 *arg0);
void F2_func_005677F0(u8 *arg0);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_0058FD10(s32 arg0);
void F2_func_005B27F0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, f32 fparg0);
void F2_func_005B2850(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3, u8 *arg4, f32 fparg0);
void F2_func_005B3D10(u8 *arg0, u8 *arg1);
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
s32 F2_func_006B53D0(void);
void F2_func_006BB200(s32 arg0);
void F2_func_006CA1C0(void);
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
void F2_func_00702C10(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00709C60(u8 *arg0, s32 arg1, f32 fparg0);
s32 F2_func_00709D40(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0070A0A0(u8 *arg0);
void F2_func_0070AB80(u8 *arg0);
void F2_func_0070D2D0(u8 *arg0);
void F2_func_0070DE40(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0070E6D0(u8 *arg0, s8 arg1, s32 arg2);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018D730(void);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00190F00(Mat44 *dst, Mat44 *src);
void func_00191510(f32 *v, f32 angle);
void func_00191610(f32 *v, f32 angle);
void func_001AC210(void);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC30(s32 n);
void func_001AE430(s32 a, s32 b);
void func_001AE8E0(s32 i);
void func_001AE9B0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001AEE30(void);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_001AF1C0(u8 player);
void func_001AF240(s32 player);
void func_001B2C90(void);
void func_001B38B0(u8 *t);
void func_001B3960(void);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6EA0(void);
void func_001B6EB0(void);
void func_001B6EC0(void);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B80D0(void);
void func_001B9140(s32 frames);
void func_001B9E90(void);
void func_001BA0B0(s32 frames, s32 out);
void func_001BA0F0(u32 color);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001BFFB0(char *src, char *dst);
void func_001C0940(s32 mode, s32 kind);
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
void func_0034E1C0(void);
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
void func_0055BB70(DrawObjFull *o, s32 frame, s32 a, f32 start, f32 blend);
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
void func_00588E30(Job *j);
void func_00590B40(s32 a);
void func_005921B0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00593FA0(void *a);
void func_005A3D10(DrawObjFull *o, void *info, void *m);
void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A7450(void);
void func_005A74C0(void);
void func_005A8B10(Task *t);
void func_005A8D50(Zone *z);
void func_005AC0F0(f32 *pos, DrawObjFull *o, u8 a);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005AC6E0(DrawObjFull *o);
void func_005ADA40(f32 *pos, s32 n, f32 size);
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
void func_005C4260(void);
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
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00604220(Thing *t, s16 a);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);
void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i);
void func_0060E2D0(Thing *t, s32 a);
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
void func_0062E950(DrawObjFull *o);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_0062ED10(DrawObjFull *o, s32 what);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_0062F790(DrawObjFull *o, s16 *ang);
void func_0062F930(DrawObjFull *o);
void func_0062F9B0(DrawObjFull *o, u8 mode);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00632D80(DrawObjFull *o, f32 *to, u16 steps);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634670(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_00636C70(DrawObjFull *o, u8 how);
void func_00638850(void);
void func_00639650(DrawObjFull *p);
void func_00639800(void);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064D140(s32 to, u8 *m, s32 own);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
void func_0064F5C0(s32 to, u8 *m);
void func_00652B50(Npc *o, u8 kind);
void func_00656F60(Thing *t);
void func_0065A370(void);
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
void func_00685470(void);
void func_00686CF0(void);
void func_00686DF0(s32 a);
void func_00686F80(DrawObjFull *p, void *e);
void func_00687BD0(s32 kind, s32 id);
void func_00687E60(s32 n, s32 on);
s32 func_0068A0B0(Npc *n);
void func_0068A6E0(Npc *n);
void func_0068A780(Npc *n);
void func_006A3B60(void *arg_spA0, void *arg_spB0, Relation *arg_spC0, f32 *arg_spD0, u8 *arg_spE0, void *arg_spF0, void *arg_sp100, Relation *arg_sp110, f32 *arg_sp120, s16 *arg_sp130, void *arg_sp140, void *arg_sp150, void *arg_sp160, f32 *arg_sp170, s32 arg_sp18C, f32 arg_sp190, f32 arg_sp194, f32 arg_sp1A0, f32 arg_sp1A4);
void func_006A4680(f32 *dist, s32 n, u8 *ids);
u8 *func_006A69F0(s32 a, u8 *p, u16 tbp, void *m);
void func_006A6D60(void *v);
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A8970(u8 *out);
void func_006A8C90(void);
void func_006AB120(void);
void func_006AB4E0(s32 which);
void func_006ABBA0(void);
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
void func_008244F0(s32 a);
void func_00825E30(s32 mode);

void F2_func_005B90B0(Thing *arg0) {
    u8 *temp_v0_4;
    u8 temp_v0_2;

    u8 temp_v0_3;

    arg0->unk54A = 4;
    arg0->unkC94 |= 0x209;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkE = 0x14;
        func_006050D0(arg0);
        func_005B4600(arg0, 0x15, 0.0f);
        break;
    case 1:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        temp_v0_2 = arg0->color[0];
        if ((s32)temp_v0_2 < 8) {
            arg0->color[0] = 0;
            arg0->act[2] += 1;
            arg0->visible = 0;
            arg0->color[0] = 0xFF;
        } else {
            arg0->color[0] = temp_v0_2 - 8;
        }
        temp_v0_3 = arg0->color[0];
        arg0->color[2] = temp_v0_3;
        arg0->color[1] = temp_v0_3;
        arg0->color[3] = temp_v0_3;
        func_0055C030(arg0, 0.0f);
        break;
    case 3:
        arg0->unk54A |= 1;
        arg0->visible = 0;
        if (D_00386310[arg0->set] == 0xFF) {
            temp_v0_4 = func_00602EA0(arg0->scenario, (u16)D_0048AEB0[arg0->scenario], (u16)arg0->unkBAC[9]);
            if (temp_v0_4 != NULL) {
                FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
                FIELD((D_0071A073 + (arg0->set * 0x60)), u8, 0) = FIELD(temp_v0_4, u8, 1);
                arg0->pos[0] = (f32)FIELD(temp_v0_4, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0_4, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0_4, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0_4, u16, 2);
                arg0->hp = arg0->maxHp;
                arg0->unkBA5 = 1;
                func_005B4140(arg0, 0xA, FIELD(temp_v0_4, u8, 0));
            }
        }
        break;
    case 5:
        arg0->unk54A |= 1;
        arg0->visible = 0;
        arg0->act[2] = 3;
        break;
    }
}


void F2_func_005E6D50(DrawObjFull *arg0) {
    u8 frame[0x50];


    arg0->unk54A = 0xF;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x200);
    FIELD(arg0, s8, 0xBBD) = 0;
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        if (func_00679E60((Thing *) arg0, (s16)((s16)((arg0->unkAC8 - arg0->unk92))), 0x100) != 0) {
            arg0->act[2] += 1;
            arg0->unk38[0] = arg0->unkABC[0];
            arg0->unk38[1] = arg0->unkABC[1];
            arg0->unk38[2] = arg0->unkABC[2];
        }
        func_0055C030((Thing *) arg0, 1.0f);
        F2_func_00615DB0((u8 *) arg0, arg0->unkABC, F2_D_0071CD50, 5.0f);
        break;
    case 2:
        FIELD(frame, s32, 0x48) = 0x42F00000;
        FIELD(frame, f32, 0x40) = 0.0f;
        FIELD(frame, s32, 0x44) = 0;
        func_006037B0((Thing *) arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30));
        func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->unk38), (const f32 *)((Vec3 *) (frame + 0x30)));
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        FIELD((frame + 0x20), f32, 0) = (f32)arg0->unkABC[0];
        FIELD((frame + 0x20), f32, 4) = (f32)arg0->unkABC[1];
        FIELD((frame + 0x20), f32, 8) = (f32)arg0->unkABC[2];
        func_005ABBE0(50.0f, (f32 *)(frame + 0x40), arg0, 8);
        arg0->unkABC[0] = FIELD((frame + 0x20), f32, 0);
        arg0->unkABC[1] = FIELD((frame + 0x20), f32, 4);
        arg0->unkABC[2] = FIELD((frame + 0x20), f32, 8);
        if (arg0->unkAB8 != 0) {
            if (arg0->unkAB9 != 7) {
                if (F2_func_005E9AC0((u8 *) arg0) != 0) {
                    F2_func_005E90D0((u8 *) arg0, 4, 4);
                    return;
                }
                F2_func_005E90D0((u8 *) arg0, 4, 5);
                return;
            }
            arg0->act[2] += 1;
            return;
        }
        F2_func_00615DB0((u8 *) arg0, arg0->unkABC, F2_D_0071CD50, 5.0f);
        if (F2_func_00615C30((u8 *) arg0->unkABC, (u8 *) arg0->unk38, 5.0f) != 0) {
            if (F2_func_005E9AC0((u8 *) arg0) != 0) {
                F2_func_005E90D0((u8 *) arg0, 4, 4);
                return;
            }
            F2_func_005E90D0((u8 *) arg0, 4, 5);
        }
        break;
    case 3:
        arg0->unk54A = 0xF;
        arg0->unk31[1] = 0xFF;
        FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
        arg0->act[2] += 1;
        arg0->unkE = 0x28;
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 4:
        arg0->unk54A = 0xF;
        arg0->unk31[1] = 0xFF;
        FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            if (F2_func_005E9AC0((u8 *) arg0) != 0) {
                F2_func_005E90D0((u8 *) arg0, 4, 4);
                return;
            }
            F2_func_005E90D0((u8 *) arg0, 4, 5);
        }
        break;
    }
}


void F2_func_005E7280(Thing *arg0) {
    u8 *temp_v0;

    arg0->unk54A = 5;
    arg0->unkC94 |= 0x209;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        func_006050D0(arg0);
        break;
    case 1:
        if (D_00386310[arg0->set] == 0xFF) {
            temp_v0 = func_00602EA0(arg0->scenario, (u16)D_0048AEB0[arg0->scenario], (u16)arg0->unkBAC[9]);
            if (temp_v0 != NULL) {
                FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
                FIELD((D_0071A073 + (arg0->set * 0x60)), u8, 0) = FIELD(temp_v0, u8, 1);
                arg0->pos[0] = (f32)FIELD(temp_v0, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0, u16, 2);
                arg0->hp = arg0->maxHp;
                arg0->unkBA5 = 1;
                F2_func_005E90D0((u8 *) arg0, 0xA, FIELD(temp_v0, u8, 0));
            }
        }
        break;
    case 3:
        arg0->act[2] = 1;
        arg0->visible = 0;
        F2_func_005E94F0((DrawObjFull *) arg0, 0, 0);
        break;
    }
}


void F2_func_005E78B0(Thing *arg0) {
    u8 frame[0x50];

    s32 temp_v0_3;

    arg0->unk54A = 4;
    arg0->unkC82 = 1;
    FIELD(frame, s32, 0x48) = 0x42F00000;
    FIELD(frame, f32, 0x40) = 0.0f;
    FIELD(frame, s32, 0x44) = 0;
    func_006037B0(arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30));
    func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x30)));
    arg0->unkAB8 = 0;
    arg0->unkAB9 = 0;
    FIELD((frame + 0x20), f32, 0) = (f32)arg0->unkABC[0];
    FIELD((frame + 0x20), f32, 4) = (f32)arg0->unkABC[1];
    FIELD((frame + 0x20), f32, 8) = (f32)arg0->unkABC[2];
    func_005ABBE0(50.0f, (f32 *)(frame + 0x40), arg0, 4);
    arg0->unkABC[0] = FIELD((frame + 0x20), f32, 0);
    arg0->unkABC[1] = FIELD((frame + 0x20), f32, 4);
    arg0->unkABC[2] = FIELD((frame + 0x20), f32, 8);
    if (arg0->unkAB8 != 0) {
        switch (arg0->unkAB9) {
        case 0:
            F2_func_005E90D0((u8 *) arg0, 1, 0);
            return;
        case 7:
            arg0->act[2] = 3;
            return;
        case 0x1A:
        case 0x29:
            switch (func_00551C20((s32)arg0->unkAD0)) {
            case 1:
            case 6:
                arg0->act[2] = 3;
                return;
            case 5:
                arg0->act[2] = 5;
                return;
            case 4:
                arg0->act[2] = 7;
                return;
            default:
                arg0->act[2] = 0xB;
                return;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            switch (func_00551C20((s32)arg0->unkAD0)) {
            case 1:
            case 6:
                arg0->act[2] = 3;
                return;
            case 5:
                arg0->act[2] = 9;
                return;
            default:
            case 4:
                arg0->act[2] = 0xB;
                return;
            }
            break;
        }
    } else {
        temp_v0_3 = func_00551C20((s32)arg0->unkAD0);
        if (temp_v0_3 != 1) {
            if (temp_v0_3 == 6) {
                goto block_39;
            }
            F2_func_00615DB0((u8 *) arg0, arg0->unkABC, F2_D_0071CD50, 5.0f);
            return;
        }
block_39:
        arg0->act[2] = 3;
    }
}


void F2_func_005E8020(DrawObjFull *arg0) {
    u8 frame[0x50];

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        if (func_00679E60((Thing *) arg0, (s16)((s16)((arg0->unkAC8 - arg0->unk92))), 0x100) != 0) {
            arg0->act[2] += 1;
            arg0->unk38[0] = arg0->unkABC[0];
            arg0->unk38[1] = arg0->unkABC[1];
            arg0->unk38[2] = arg0->unkABC[2];
        }
        func_0055C030((Thing *) arg0, 1.0f);
        F2_func_00615DB0((u8 *) arg0, arg0->unkABC, F2_D_0071CD50, 5.0f);
        break;
    case 2:
        FIELD(frame, s32, 0x48) = 0x42480000;
        FIELD(frame, f32, 0x40) = 0.0f;
        FIELD(frame, s32, 0x44) = 0;
        func_006037B0((Thing *) arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30));
        func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->unk38), (const f32 *)((Vec3 *) (frame + 0x30)));
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        FIELD((frame + 0x20), f32, 0) = (f32)arg0->unkABC[0];
        FIELD((frame + 0x20), f32, 4) = (f32)arg0->unkABC[1];
        FIELD((frame + 0x20), f32, 8) = (f32)arg0->unkABC[2];
        func_005ABBE0(50.0f, (f32 *)(frame + 0x40), arg0, 8);
        arg0->unkABC[0] = FIELD((frame + 0x20), f32, 0);
        arg0->unkABC[1] = FIELD((frame + 0x20), f32, 4);
        arg0->unkABC[2] = FIELD((frame + 0x20), f32, 8);
        if (arg0->unkAB8 != 0) {
            if (arg0->unkAB9 != 7) {
                F2_func_005E90D0((u8 *) arg0, 1, 0);
            } else {
                arg0->act[2] += 1;
            }
        } else {
            F2_func_00615DB0((u8 *) arg0, arg0->unkABC, F2_D_0071CD50, 5.0f);
        }
    case 3:
        arg0->unk54A = 0xF;
        arg0->unk31[1] = 0xFF;
        FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
        arg0->act[2] += 1;
        arg0->unkE = 0x28;
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 4:
        arg0->unk54A = 0xF;
        arg0->unk31[1] = 0xFF;
        FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            if (func_005519C0(((u8)arg0->unkAD0 + 0x10) & 0xFF, (frame + 0x4F), (frame + 0x4E), (frame + 0x4D)) == 0) {
                F2_func_005E90D0((u8 *) arg0, 5, 1);
                return;
            }
            if (FIELD(frame, u8, 0x4F) == 0) {
                F2_func_005E8D90((Thing *) arg0);
                return;
            }
            F2_func_005E9730((Thing *) arg0, (s64)FIELD(frame, u8, 0x4E), ((u8)arg0->unkAD0 + 0x10) & 0xFF);
        } else {
        }
        break;
    }
}


void F2_func_005E8310(DrawObjFull *arg0) {
    u8 frame[0x50];
    s16 temp_v1_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    u8 temp_a2;
    u8 temp_s0;

    u8 var_v1;

    arg0->unk54A = 0xF;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x200);
    FIELD(arg0, s8, 0xBBD) = 0;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->visible = 0;
        arg0->unk553 = 0;
        F2_func_005E94F0(arg0, 0, 0);
        temp_s0 = FIELD((D_0071A054 + (arg0->unkB98 * 0x60)), u8, 0);
        if (func_005519C0(temp_s0, (frame + 0x4F), (frame + 0x4E), (frame + 0x4D)) != 0) {
            if (FIELD(frame, u8, 0x4F) != 0) {
                func_00551590(1, temp_s0, arg0);
                arg0->unk92 = (s16)arg0->unkAC8;
                FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0071CD40, s64, 0);
                FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0071CD40, f32, 8);
                func_00191590((f32 *)(frame + 0x40), (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
                func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x40)));
                arg0->unk38[0] = arg0->unkABC[0];
                arg0->unk38[1] = arg0->unkABC[1];
                arg0->unk38[2] = arg0->unkABC[2];
                goto block_7;
            }
            if (func_00551550(temp_s0, (Thing *) arg0, arg0->unkABC, &arg0->unkAC8, 0) != 0) {
                arg0->unk92 = (s16)arg0->unkAC8;
                FIELD((frame + 0x40), s64, 0) = (s64)FIELD(F2_D_0071CD40, s64, 0);
                FIELD((frame + 0x40), f32, 8) = (f32)FIELD(F2_D_0071CD40, f32, 8);
                func_00191590((f32 *)(frame + 0x40), (F2_D_0024928C * (f32)(u16)arg0->unk92) / 65536.0f);
                func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x40)));
                arg0->unk38[0] = arg0->unkABC[0];
                arg0->unk38[1] = arg0->unkABC[1];
                arg0->unk38[2] = arg0->unkABC[2];
                FIELD(frame, s32, 0x48) = 0x42F00000;
                FIELD(frame, f32, 0x40) = 0.0f;
                FIELD(frame, s32, 0x44) = 0;
                func_006037B0((Thing *) arg0, (f32 *)(frame + 0x40), (f32 *)(frame + 0x30));
                func_003404F0((f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) arg0->unk38), (const f32 *)((Vec3 *) (frame + 0x30)));
                func_005ABBE0(50.0f, (f32 *)(frame + 0x40), arg0, 4);
block_7:
                if (arg0->unkAB8 != 0) {
                    switch (arg0->unkAB9) {
                    case 0:
                        F2_func_005E90D0((u8 *) arg0, 1, 0);
                        return;
                    case 7:
                        arg0->act[2] = 1;
                        return;
                    case 0x1A:
                    case 0x29:
                        temp_v0 = func_00551C20(temp_s0 & 0xFF);
                        var_v1 = 5;
                        if (temp_v0 != 4) {
                            var_v1 = 3;
                            if (temp_v0 != 5) {
                                var_v1 = 1;
                                if (temp_v0 != 6) {
                                    if (temp_v0 != 1) {
                                        var_v1 = 9;
                                    } else {
                                        var_v1 = 1;
                                    }
                                }
                            }
                        }
                        arg0->act[2] = var_v1;
                        break;
                    case 1:
                    case 3:
                    case 2:
                    case 4:
                    case 5:
                    case 6:
                    case 0x27:
                    case 0x28:
                        temp_v0_2 = func_00551C20(temp_s0 & 0xFF);
                        var_v1 = 9;
                        if (temp_v0_2 != 4) {
                            var_v1 = 7;
                            if (temp_v0_2 != 5) {
                                var_v1 = 1;
                                switch (temp_v0_2) {
                                case 1:
                                    var_v1 = 1;
                                case 6:
                                    break;
                                default:
                                    var_v1 = 9;
                                    break;
                                }
                            }
                        }
                        arg0->act[2] = var_v1;
                        break;
                    }
                }
            }
        } else {
        default:;
        }
        break;
    case 1:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x5A;
        arg0->visible = 1;
        arg0->unk553 = 1;
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        func_00683590(arg0, FIELD((D_0071A054 + (arg0->unkB98 * 0x60)), u8, 0));
        break;
    case 2:
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            F2_func_005E90D0((u8 *) arg0, 1, 0);
        }
        break;
    case 3:
        arg0->act[2] = temp_a2 + 1;
        arg0->visible = 1;
        arg0->unk553 = 1;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 4:
        func_0055C030((Thing *) arg0, 1.0f);
        temp_v0_3 = func_00551C20((s32)FIELD((D_0071A054 + (arg0->unkB98 * 0x60)), u8, 0));
        if (temp_v0_3 != 5) {
            if (temp_v0_3 != 4) {
                var_v1 = 1;
                switch (temp_v0_3) {
                case 1:
                    var_v1 = 1;
                case 6:
                    arg0->act[2] = var_v1;
                    break;
                }
            } else {
                var_v1 = arg0->act[2] + 1;
                arg0->act[2] = var_v1;
                break;
            }
        }
        break;
    case 5:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x1E;
        arg0->visible = 1;
        arg0->unk553 = 1;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        func_00540260((Thing *) arg0, (u8)arg0->unkABB);
        break;
    case 6:
        func_0055C030((Thing *) arg0, 1.0f);
        temp_v1_2 = arg0->unkE - 1;
        arg0->unkE = temp_v1_2;
        var_v1 = 3;
        if (((s16)(temp_v1_2)) <= 0) {
            arg0->act[2] = var_v1;
            break;
        }
        break;
    case 7:
        arg0->act[2] = temp_a2 + 1;
        arg0->visible = 1;
        arg0->unk553 = 1;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 8:
        func_0055C030((Thing *) arg0, 1.0f);
        temp_v0_4 = func_00551C20((s32)FIELD((D_0071A054 + (arg0->unkB98 * 0x60)), u8, 0));
        var_v1 = 9;
        switch (temp_v0_4) {
        case 5:
            break;
        default:
            var_v1 = 1;
            if (temp_v0_4 != 1) {
                var_v1 = 9;
            case 4:;
            } else {
block_65:;
            }
            arg0->act[2] = var_v1;
            break;
        case 6:
            var_v1 = 1;
            goto block_65;
        }
        break;
    case 9:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkC88[6] = 1;
        arg0->visible = 1;
        arg0->unk553 = 1;
        F2_func_005E94F0(arg0, 5, 0);
        break;
    case 0xA:
        arg0->unkC88[6] = 1;
        var_v1 = 7;
        if (((s8)(func_0055C030((Thing *) arg0, 1.0f))) > 0) {
            arg0->act[2] = var_v1;
            break;
        }
        break;
    }
}


void F2_func_005EA0E0(Thing *arg0) {
    Vec4f *temp_v0;

    s32 var_v0;

    D_0023BEC0 = (s32) &arg0->padCD0[8];
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0;
    arg0->unkC82 = 0;
    arg0->unk32 = 0;
    arg0->unkC36 = 0;
    arg0->visible = 1;
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if ((arg0->unk13F != 0) && (func_005E31F0(arg0) != 0)) {
        func_005E4000(arg0);
        func_00576690(arg0, 2);
    }
    arg0->unkC29 = arg0->unkBA3;
    temp_v0 = **D_006F4CD8;
    arg0->unkC70.v[0] = temp_v0->v[0];
    arg0->unkC70.v[1] = temp_v0->v[1];
    arg0->unkC70.v[2] = temp_v0->v[2];
    arg0->unkC70.v[3] = temp_v0->v[3];
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        var_v0 = arg0->unkC94 & ~0x201;
    }
    arg0->unkC94 = var_v0;
    func_005E47A0(arg0);
    F2_D_0071CE80[arg0->act[0]]((s32)arg0);
    if (arg0->visible == 1) {
        func_005ABBE0(50.0f, arg0->pos, arg0, 4);
    }
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_0071CE58, (u8 *) D_0023BEC0);
    F2_func_005F19D0(arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
    func_00576A70(arg0, 0);
    if ((arg0->act[0] != 0) && ((arg0->act[0] != 5) || (arg0->act[1] != 1)) && (D_00306590.unk1C != FIELD((D_0071A052 + (arg0->set * 0x60)), u8, 0))) {
        arg0->act[0] = 5;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    }
}


void F2_func_005EF370(Thing *arg0) {
    u8 frame[0x90];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_a2;
    u8 temp_s0;

    u8 temp_s0_2;

    arg0->unk54A = 0xF;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unkBA5 = 0;
    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->visible = 1;
        func_005E3FB0(arg0, 0);
        temp_s0 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        if (func_005519C0(temp_s0, (frame + 0x8F), (frame + 0x8E), (frame + 0x8D)) != 0) {
            if (FIELD(frame, u8, 0x8F) != 0) {
                func_00551590(1, temp_s0, arg0);
                arg0->rot[1] = (s16)arg0->unkAC8;
                FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_0071CFA0, s64, 0);
                FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_0071CFA0, f32, 8);
                func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
                func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x60)));
                arg0->pos[0] = arg0->unkABC[0];
                arg0->pos[1] = arg0->unkABC[1];
                arg0->pos[2] = arg0->unkABC[2];
                goto block_8;
            }
            if (func_00551550(temp_s0, arg0, arg0->unkABC, &arg0->unkAC8, 0) != 0) {
                arg0->rot[1] = (s16)arg0->unkAC8;
                FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_0071CFA0, s64, 0);
                FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_0071CFA0, f32, 8);
                func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
                func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x60)));
                arg0->pos[0] = arg0->unkABC[0];
                arg0->pos[1] = arg0->unkABC[1];
                arg0->pos[2] = arg0->unkABC[2];
                v3.x = 0.0f;
                v3.y = 0.0f;
                v3.z = 120.0f;
                func_006037B0(arg0, &v3.x, &v2.x);
                v3.x = arg0->pos[0] + v2.x;
                v3.y = arg0->pos[1] + v2.y;
                v3.z = arg0->pos[2] + v2.z;
                arg0->unkAB8 = 0;
                arg0->unkAB9 = 0;
                func_005ABBE0(50.0f, &v3.x, arg0, 4);
block_8:
                if (arg0->unkAB8 != 0) {
                    if (arg0->unkAB9 != 0x28) {
                        if ((arg0->unkAB9 != 0x27) && (arg0->unkAB9 != 6) && (arg0->unkAB9 != 5) && (arg0->unkAB9 != 4) && (arg0->unkAB9 != 2) && (arg0->unkAB9 != 3) && (arg0->unkAB9 != 1)) {
                            if ((arg0->unkAB9 != 0x29) && (arg0->unkAB9 != 0x1A)) {
                                if (arg0->unkAB9 != 7) {
                                    if (arg0->unkAB9 != 0) {
                                        return;
                                    }
                                } else {
                                    arg0->act[2] = 0xB;
                                    return;
                                }
                            } else {
                                temp_v0 = func_00551C20(temp_s0 & 0xFF);
                                if (temp_v0 != 4) {
                                    if (temp_v0 != 5) {
                                        if (temp_v0 != 6) {
                                            if (temp_v0 != 1) {
                                                arg0->act[2] = 7;
                                                return;
                                            }
                                            arg0->act[2] = 0xB;
                                            return;
                                        }
                                        arg0->act[2] = 0xB;
                                        return;
                                    }
                                    arg0->act[2] = 3;
                                    return;
                                }
                                arg0->act[2] = 5;
                                return;
                            }
                        } else {
                            arg0->act[2] = 7;
                            return;
                        }
                    } else {
                        arg0->act[2] = 7;
                        return;
                    }
                }
            }
        } else {
        default:;
        }
        break;
    case 1:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x32;
        func_005E3FB0(arg0, 1);
        func_0055C4E0(arg0);
        func_00683590(arg0, FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0));
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            func_005E3900(arg0);
        }
        break;
    case 3:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        break;
    case 4:
        temp_v0_2 = func_00551C20((s32)FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0));
        if (temp_v0_2 != 5) {
            if (temp_v0_2 != 4) {
                if (temp_v0_2 != 6) {
                    if (temp_v0_2 != 1) {
                        return;
                    }
                    arg0->act[2] = 0xB;
                    return;
                }
                arg0->act[2] = 0xB;
                return;
            }
            arg0->act[2] = 5;
        }
        break;
    case 5:
        arg0->act[2] = temp_a2 + 1;
        arg0->unkE = 0x1E;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        func_00540260(arg0, arg0->unkABB);
        break;
    case 6:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] = 0xB;
        }
        break;
    case 7:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 8:
        func_0055C030(arg0, 1.0f);
        arg0->unkAB8 = 0;
        arg0->unkAB9 = 0;
        temp_s0_2 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
        func_00551590(1, temp_s0_2, arg0);
        arg0->rot[1] = (s16)arg0->unkAC8;
        FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_0071CFA0, s64, 0);
        FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_0071CFA0, f32, 8);
        func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x60)));
        arg0->pos[0] = arg0->unkABC[0];
        arg0->pos[1] = arg0->unkABC[1];
        arg0->pos[2] = arg0->unkABC[2];
        temp_v0_3 = func_00551C20(temp_s0_2 & 0xFF);
        if ((temp_v0_3 == 1) || (temp_v0_3 == 6)) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
            return;
        }
        if (arg0->unkAB8 != 0) {
            if (arg0->unkAB9 != 7) {
                return;
            }
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
        }
        break;
    case 9:
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            arg0->act[2] += 1;
            arg0->unkE = 0x1E;
            func_005E3ED0(arg0, 0);
            func_0055C4E0(arg0);
        }
        break;
    case 0xA:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] = 0xB;
        }
        break;
    case 0xB:
        arg0->act[2] = temp_a2 + 1;
        func_005E3FB0(arg0, 0x13);
        arg0->parts[0x21] &= 0xFE;
        break;
    case 0xC:
        if (arg0->layers[0].unk0 <= 56.0f) {
            FIELD(&v.x, s64, 0) = (s64)FIELD(F2_D_0071CFB0, s64, 0);
            FIELD(&v.x, f32, 8) = (f32)FIELD(F2_D_0071CFB0, f32, 8);
            func_00191590(&v.x, (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
            arg0->pos[0] += v.x;
            arg0->pos[2] += v.z;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->parts[0x21] |= 1;
            func_005E3900(arg0);
        }
        break;
    }
}


s32 F2_func_00670530(u8 *arg0) {
    s64 var_a1;
    s64 var_v0;

    u8 (*var_a0)[0x40];
    u8 temp_v1;

    temp_v1 = *arg0;
    if ((s32)temp_v1 >= 0) {
        if ((s32)temp_v1 >= 0x10) {
            return 0;
        }
        var_a1 = 0;
        var_a0 = D_00395720;
loop_10:
        if (((s16)(var_a1)) < 0x10) {
            var_v0 = var_a1 + 1;
            if ((s8)var_a0[0][0] != 0) {
                if (var_a0[0][2] == temp_v1) {
                    FIELD(var_a0, s32, 0x20) = (s32)(FIELD(var_a0, s32, 0x20) | 0x40);
                } else {
                    var_v0 = var_a1 + 1;
                    var_a0 += 1;
                    var_a1 = (s16)(var_v0);
                    goto loop_10;
                }
            } else {
                var_a0 += 1;
                var_a1 = (s16)(var_v0);
                goto loop_10;
            }
        }
        return 0;
    }
    return 0;
}


s32 F2_func_006705C0(u8 *arg0) {
    s64 var_a1;
    s64 var_v0;

    u8 (*var_a0)[0x40];
    u8 temp_v1;

    temp_v1 = *arg0;
    if ((s32)temp_v1 >= 0) {
        if ((s32)temp_v1 >= 0x10) {
            return 0;
        }
        var_a1 = 0;
        var_a0 = D_00395720;
loop_10:
        if (((s16)(var_a1)) < 0x10) {
            var_v0 = var_a1 + 1;
            if ((s8)var_a0[0][0] != 0) {
                if (var_a0[0][2] == temp_v1) {
                    FIELD(var_a0, s32, 0x20) = (s32)(FIELD(var_a0, s32, 0x20) & ~0x40);
                } else {
                    var_v0 = var_a1 + 1;
                    var_a0 += 1;
                    var_a1 = (s16)(var_v0);
                    goto loop_10;
                }
            } else {
                var_a0 += 1;
                var_a1 = (s16)(var_v0);
                goto loop_10;
            }
        }
        return 0;
    }
    return 0;
}


void F2_func_00682BC0(Thing *arg0) {
    u8 frame[0x40];
    s32 temp_v0;

    u8 var_v0;

    arg0->unkC82 = 1;
    arg0->unk54A = 4;
    FIELD(frame, s32, 0x38) = 0x428C0000;
    FIELD(frame, f32, 0x30) = 0.0f;
    FIELD(frame, s32, 0x34) = 0;
    func_006037B0(arg0, (f32 *)(frame + 0x30), (f32 *)(frame + 0x20));
    func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x20)));
    arg0->unkAB8 = 0;
    arg0->unkAB9 = 0;
    func_005ABBE0(50.0f, (f32 *)(frame + 0x30), arg0, 4);
    temp_v0 = func_00551C20((s32)arg0->unkAD0);
    if (arg0->unkAB8 != 0) {
        switch (arg0->unkAB9) {
        case 0:
            func_00678180(arg0, 1, 0);
            return;
        case 7:
            arg0->act[2] = 3;
            goto block_31;
        case 0x29:
        case 0x1A:
            switch (temp_v0) {
            default:
                var_v0 = 9;
                goto block_30;
            case 1:
            case 6:
                var_v0 = 3;
                goto block_30;
            case 5:
                arg0->act[2] = 5;
                break;
            case 4:
                var_v0 = 7;
                goto block_30;
            }
            goto block_31;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            var_v0 = 9;
            goto block_30;
        }
    } else {
        if ((temp_v0 == 1) || (temp_v0 == 6)) {
            var_v0 = 3;
block_30:
            arg0->act[2] = var_v0;
        }
block_31:
        F2_func_00615DB0((u8 *) arg0, arg0->unkD48, F2_D_007267C8, 5.0f);
    }
}


void F2_func_00683880(Thing *arg0) {
    u8 frame[0x70];
    s32 temp_v0;
    u8 temp_s1;

    u8 var_v1;

    arg0->visible = 1;
    func_005AF010(arg0, 3);
    arg0->shadow = 0;
    arg0->unkC = func_001ADEF0(1) & 0xFFFF & 7;
    if (FIELD((D_0071A075 + (arg0->set * 0x60)), u8, 0) & 8) {
        func_00554600(arg0, 3);
    }
    arg0->unkAB8 = 0;
    arg0->unkAB9 = 0;
    temp_s1 = FIELD((D_0071A054 + (arg0->set * 0x60)), u8, 0);
    if (func_005519C0(temp_s1, (frame + 0x6F), (frame + 0x6E), (frame + 0x6D)) != 0) {
        if (FIELD(frame, u8, 0x6F) != 0) {
            func_00551590(1, temp_s1, arg0);
            arg0->rot[1] = (s16)arg0->unkAC8;
            arg0->pos[0] = arg0->unkABC[0];
            arg0->pos[1] = arg0->unkABC[1];
            arg0->pos[2] = arg0->unkABC[2];
            goto block_8;
        }
        if (func_00551550(temp_s1, arg0, arg0->unkABC, &arg0->unkAC8, 0) != 0) {
            arg0->rot[1] = (s16)arg0->unkAC8;
            arg0->pos[0] = arg0->unkABC[0];
            arg0->pos[1] = arg0->unkABC[1];
            arg0->pos[2] = arg0->unkABC[2];
            FIELD(frame, s32, 0x58) = 0x428C0000;
            FIELD(frame, f32, 0x50) = 0.0f;
            FIELD(frame, s32, 0x54) = 0;
            func_006037B0(arg0, (f32 *)(frame + 0x50), (f32 *)(frame + 0x40));
            func_003404F0((f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) (frame + 0x40)));
            func_005ABBE0(50.0f, (f32 *)(frame + 0x50), arg0, 4);
block_8:
            FIELD(frame, f32, 0x60) = (f32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 50) - 0x19);
            FIELD(frame, f32, 0x68) = 0.0f;
            FIELD(frame, s32, 0x64) = 0;
            func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32)(u16)arg0->rot[1]) / 65536.0f);
            arg0->pos[0] += FIELD(frame, f32, 0x60);
            arg0->pos[2] += FIELD(frame, f32, 0x68);
            arg0->unkD48[0] = arg0->pos[0];
            arg0->unkD48[1] = arg0->pos[1];
            arg0->unkD48[2] = arg0->pos[2];
            if (arg0->unkAB8 != 0) {
                var_v1 = 7;
                if (arg0->unkAB9 != 0x28) {
                    if ((arg0->unkAB9 != 0x27) && (arg0->unkAB9 != 6) && (arg0->unkAB9 != 5) && (arg0->unkAB9 != 4) && (arg0->unkAB9 != 2) && (arg0->unkAB9 != 3) && (arg0->unkAB9 != 1)) {
                        if ((arg0->unkAB9 != 0x29) && (arg0->unkAB9 != 0x1A)) {
                            var_v1 = 0xB;
                            if (arg0->unkAB9 != 7) {
                                if (arg0->unkAB9 != 0) {
                                }
                            } else {
                                goto block_37;
                            }
                        } else {
                            temp_v0 = func_00551C20(temp_s1 & 0xFF);
                            var_v1 = 5;
                            if (temp_v0 != 4) {
                                var_v1 = 3;
                                if (temp_v0 != 5) {
                                    var_v1 = 0xB;
                                    if (temp_v0 != 6) {
                                        if (temp_v0 != 1) {
                                            var_v1 = 7;
                                        } else {
                                            var_v1 = 0xB;
                                        }
                                    }
                                }
                            }
                            goto block_37;
                        }
                    } else {
                        var_v1 = 7;
                        goto block_37;
                    }
                } else {
block_37:
                    arg0->act[2] = var_v1;
                }
            }
        }
    }
}


void F2_func_00688AE0(void) {
    s32 var_s1;

    u8 (*var_s0)[0x40];

    func_005E8600();
    var_s1 = 0;
    var_s0 = D_00395720;
    do {
        if ((s8)var_s0[0][0] != 0) {
            FIELD(var_s0, s32, 0x2C) = 0;
            FIELD(var_s0, s32, 0x30) = 0;
            FIELD(var_s0, s32, 0x34) = 0;
            FIELD(var_s0, s32, 0x38) = 0;
            FIELD(var_s0, s32, 0x3C) = 0;
            FIELD(var_s0, s32, 0x20) = (s32)(FIELD(var_s0, s32, 0x20) & ~2);
            var_s0[0][0x1B] = 0;
            var_s0[0][0x27] = 0;
            if ((D_0023BF50 != 0) && (FIELD(var_s0, s32, 0x20) & 1) && (var_s0[0][1] == D_00306590.unk1C)) {
                func_0067B7A0(var_s0);
                func_0067CB00(var_s0);
                D_0023BF4C += 1;
            }
        }
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 0x10);
    F2_func_006899A0();
    F2_D_0024B19C = 1;
}


void F2_func_006899A0(void) {
    s32 temp_a5;
    s32 temp_t7;
    s32 var_a2;
    s8 temp_t6;
    s8 var_a1;
    s8 var_t8;
    u32 *temp_a4;

    u8 (*var_a0)[0x40];

    memcpy(D_00710C00, D_00395EB0, 0x480);
    var_a0 = D_00395720;
    var_a2 = 0;
    do {
        if (((s8)var_a0[0][0] != 0) && (FIELD(var_a0, s32, 0x20) & 1) && (var_a0[0][1] == D_00306590.unk1C)) {
            var_a1 = (s8)var_a0[0][0x16];
            temp_t6 = (s8)var_a0[0][0x17];
            temp_t7 = var_a1 + (s8)var_a0[0][0x1D];
            while (var_a1 < temp_t7) {
                var_t8 = temp_t6;
                while (var_t8 < (temp_t6 + (s8)var_a0[0][0x1F])) {
                    temp_a5 = 1 << (var_t8 & 0x1F);
                    temp_a4 = &D_00710C00[var_a1][var_t8 >> 5];
                    var_t8 += 1;
                    *temp_a4 |= temp_a5;
                }
                var_a1 += 1;
            }
        }
        var_a2 += 1;
        var_a0 += 1;
    } while (var_a2 < 0x10);
}


void F2_func_0068B8E0(void) {
    s32 var_a1;

    u8 (*var_a0)[0x40];

    var_a1 = 0;
    var_a0 = D_00395720;
    do {
        if ((s8)var_a0[0][0] != 0) {
            var_a0[0][0x1C] = 0;
            var_a0[0][0x28] = 0;
        }
        var_a1 += 1;
        var_a0 += 1;
    } while (var_a1 < 0x10);
}


void F2_func_0068C5B0(void) {
    s32 var_a6;
    u32 var_a5;

    u8 (*var_a4)[0x40];

    var_a6 = 0;
    var_a4 = D_00395720;
    do {
        if ((s8)var_a4[0][0] != 0) {
            var_a5 = 0;
loop_5:
            if (var_a5 < (u32)D_0023BE14) {
                if (var_a4[0][1] != D_00476DD0[var_a5].unk1E2) {
                    var_a5 += 1;
                    goto loop_5;
                }
            }
            if (var_a5 == D_0023BE14) {
                FIELD(var_a4, s32, 0x20) = (s32)(FIELD(var_a4, s32, 0x20) & ~0x82);
                var_a4[0][0x1B] = 0;
                var_a4[0][0x1C] = 0;
                var_a4[0][0x27] = 0;
                var_a4[0][0x28] = 0;
            }
        }
        var_a6 += 1;
        var_a4 += 1;
    } while (var_a6 < 0x10);
}


void F2_func_0069D9D0(u8 *arg0) {
    *(D_0071A075 + (FIELD(arg0, u8, 0xBB0) * 0x60)) |= 0x10;
    F2_D_0024B1F0 = FIELD(arg0, s32, 0x11C);
    ((void (*)(u8 *))F2_D_0073C660[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006F65F0(Thing *arg0) {
    u8 *temp_v0_4;
    u8 temp_v0_2;

    u8 temp_v0_3;

    arg0->unk54A = 4;
    arg0->unkC94 |= 0x209;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkE = 0x14;
        func_006050D0(arg0);
        F2_func_006F7500((DrawObjFull *) arg0, 0x15, 0.0f);
        break;
    case 1:
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        temp_v0_2 = arg0->color[0];
        if ((s32)temp_v0_2 < 8) {
            arg0->color[0] = 0;
            arg0->act[2] += 1;
            arg0->visible = 0;
            arg0->color[0] = 0xFF;
        } else {
            arg0->color[0] = temp_v0_2 - 8;
        }
        temp_v0_3 = arg0->color[0];
        arg0->color[2] = temp_v0_3;
        arg0->color[1] = temp_v0_3;
        arg0->color[3] = temp_v0_3;
        func_0055C030(arg0, 0.0f);
        break;
    case 3:
        arg0->unk54A |= 1;
        arg0->visible = 0;
        if (D_00386310[arg0->set] == 0xFF) {
            temp_v0_4 = func_00602EA0(arg0->scenario, (u16)D_0048AEB0[arg0->scenario], (u16)arg0->unkBAC[9]);
            if (temp_v0_4 != NULL) {
                FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
                FIELD((D_0071A073 + (arg0->set * 0x60)), u8, 0) = FIELD(temp_v0_4, u8, 1);
                arg0->pos[0] = (f32)FIELD(temp_v0_4, s32, 4);
                arg0->pos[1] = (f32)FIELD(temp_v0_4, s32, 8);
                arg0->pos[2] = (f32)FIELD(temp_v0_4, s32, 0xC);
                arg0->rot[1] = (s16)FIELD(temp_v0_4, u16, 2);
                arg0->hp = arg0->maxHp;
                arg0->unkBA5 = 1;
                F2_func_006F7030((u8 *) arg0, 0xA, FIELD(temp_v0_4, u8, 0));
            }
        }
        break;
    case 5:
        arg0->unk54A |= 1;
        arg0->visible = 0;
        arg0->act[2] = 3;
        break;
    }
}


void F2_func_0070A0A0(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 0x17;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, f32, 0x44) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(arg0, f32, 0x48) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(arg0, f32, 0x4C) = (f32)FIELD(arg0, f32, 0x40);
    FIELD(arg0, s16, 0xA0) = (s16)FIELD(arg0, s16, 0x90);
    FIELD(arg0, s16, 0xA2) = (s16)FIELD(arg0, s16, 0x92);
    FIELD(arg0, s16, 0xA4) = (s16)FIELD(arg0, s16, 0x94);
    FIELD(arg0, s16, 0xA6) = (s16)FIELD(arg0, s16, 0x96);
    F2_D_00750340[FIELD(arg0, u8, 8)]((s32)arg0);
    F2_func_0070AB80(arg0);
}


void func_00638850(void) {
    DrawObjFull *temp_s1;
    f32 temp_f1;
    f32 var_f0;
    s32 var_v1;

    u32 var_s0;

    var_s0 = 0;
    var_v1 = 0 * 0x10;
    do {
        temp_s1 = (DrawObjFull *)((u8 *)D_00476DD0 + ((var_v1 + var_s0) << 8));
        if (temp_s1->active != 0) {
            if (func_001AF4D0() == 1) {
                D_0048BF60.unk1D = temp_s1->kind;
            }
            temp_s1->unkBA4 &= ~0x80;
            if (temp_s1->unkBA0 & 0x80000000) {
                func_0062D2C0(temp_s1);
            }
            if (temp_s1->unk1E2 == D_00306590.unk1C) {
                func_005516D0(temp_s1);
                func_00634670(temp_s1);
                if (temp_s1->kind == D_0048BF60.unk1D) {
                    func_005ABBE0(50.0f, temp_s1->unk38, temp_s1, 1);
                }
                if (temp_s1->type == 0) {
                    if (temp_s1->act[0] == 1) {
                        if (!(temp_s1->unkBA0 & 0x20)) {
                            switch (temp_s1->unk54F) {
                            case 0:
                                if (temp_s1->act[1] != 0) {
                                    func_0062F930(temp_s1);
                                } else {
                                    func_0062F9B0(temp_s1, 1);
                                }
                                break;
                            case 1:
                            case 3:
                                func_0062F9B0(temp_s1, 1);
                                break;
                            case 2:
                                switch (temp_s1->unk520) {
                                case 0x2011:
                                case 0x2014:
                                    func_0062F930(temp_s1);
                                    break;
                                default:
                                    func_0062F9B0(temp_s1, 1);
                                    break;
                                }
                                break;
                            default:
                                func_0062F930(temp_s1);
                                break;
                            }
                        } else {
                            goto block_31;
                        }
                    } else {
block_31:
                        func_0062F930(temp_s1);
                    }
                }
                func_005E9390(temp_s1);
                if ((func_001AF540(temp_s1) == 1) && !(temp_s1->unkBA0 & 0x200)) {
                    var_f0 = func_00191690(temp_s1->unk4E4);
                    if (!(var_f0 < 20.0f)) {
                        var_f0 = 20.0f;
                    }
                    FIELD(D_00389650, s32, 0) = (s32)((f32)FIELD(D_00389650, s32, 0) + var_f0);
                    if (temp_s1->unkBA0 & 1) {
                        D_00389674 += 1;
                    } else if (temp_s1->unkBA0 & 2) {
                        D_00389678 += 1;
                    } else {
                        temp_f1 = (f32)temp_s1->unk544 / (f32)((temp_s1->unk546 < temp_s1->unk544) ? temp_s1->unk544 : temp_s1->unk546);
                        if (!(temp_f1 < 0.75f)) {
                            D_00389668 += 1;
                        } else if (!(temp_f1 < 0.5f)) {
                            D_0038966C += 1;
                        } else if (!(temp_f1 < 0.25f)) {
                            D_0038966C += 1;
                        } else {
                            D_00389670 += 1;
                        }
                    }
                }
            }
        }
        var_s0 += 1;
        var_v1 = var_s0 * 0x10;
    } while (var_s0 < 8);
    if (func_001AF4D0() == 1) {
        D_0048BF60.unk1D = 0;
    }
}


void func_00656F60(Thing *t) {
    t->parts[0x21] |= 1;
    *(D_0071A075 + (t->set * 0x60)) |= 0x10;
    D_0023BF24 = t->unk11C;
    F2_D_00721290[t->act[1]]((s32)t);
}

#endif

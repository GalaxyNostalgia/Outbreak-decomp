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
#include "jobs.h"
#include "leech.h"
#include "mapmenu.h"
#include "message.h"
#include "model.h"
#include "npc.h"
#include "relation.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"

ItemInfo *func_00583E30(u8 i);
Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
char *func_0010AA28(const char *s, s32 c);
char *func_006A4E40(char *key);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, u32 n);
extern Ctrl D_003063E0;
extern DrawObjFull *D_0023BFF4;
extern MapSprite D_006FEAD0[];
extern MapSprite D_006FED70[2];
extern MapSprite D_006FEE10[];
extern MapSprite D_006FEFF0[];
extern MapSprite D_006FF060[];
extern MapSprite D_006FF170;
extern MapSprite D_006FF17C;
extern MapSprite D_006FF1B0[3];
extern MapSprite D_006FF1F0[];
extern MapSprite D_006FF350[];
extern MapTile D_006FE570[];
extern MapTile D_006FE758;
extern MapTile D_006FE780;
extern Thing D_003FFCA0[50];
extern Vec3 D_006FE4C8;
extern char *D_0023B1A8[];
extern char D_0070D868[];
extern char D_0070D878[];
extern char D_0070D888[];
extern char D_0070DBB8[];
extern char D_0070DBC8[];
extern char D_0070DDB0[];
extern char D_00723FA2[];
extern f32 D_00239CA0;
extern f32 D_00239CF0;
extern f32 D_00239D30;
extern f32 D_00239D3C;
extern f32 D_00239D4C;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern f32 D_00707B70[];
extern f32 D_00707B74;
extern f32 D_00707B78;
extern f32 D_00707B7C;
extern f32 D_00724238[];
extern f32 F2_D_0024928C;
extern s16 D_0023B20A;
extern s16 D_0023B20C;
extern s16 D_0023B2F8[];
extern s16 D_0023BB98;
extern s16 D_0023BD94;
extern s16 D_0023C000;
extern s16 D_006FED50[][2];
extern s16 D_006FF160[];
extern s16 D_006FF1E0[];
extern s16 D_006FF4B0[7][2];
extern s16 D_006FF4F0[16][2];
extern s16 D_006FF4F2;
extern s16 D_006FF512;
extern s16 D_006FFE38[];
extern s16 D_006FFE48[];
extern s16 D_00707EAC;
extern s32 *D_0023BFC8;
extern s32 D_0023A7F4[];
extern s32 D_0023B240[];
extern s32 D_0023B278[];
extern s32 D_0023BFB4;
extern s32 D_0023BFD4;
extern s32 D_00281DBC[];
extern s32 D_00306620;
extern s32 D_0030664C[];
extern s32 D_006FE370[];
extern s32 D_006FE390[];
extern s32 D_006FFCE0[];
extern s32 D_006FFFD0[];
extern s32 D_00707AB0[];
extern s32 D_007209A4;
extern s32 D_007209B8;
extern s32 D_007209D0;
extern s32 D_00720AA4;
extern s32 D_00720AA8;
extern s32 D_00720AB0;
extern s32 D_00720AB4;
extern s32 D_00720AB8;
extern s32 D_00720AE4;
extern s32 D_00720B0C;
extern s32 D_00720B10;
extern s32 D_00720B14;
extern s32 D_00720B18;
extern s32 D_00720B44;
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EC4[];
extern s32 F2_D_0024A19C[];
extern s32 F2_D_0024A1A0[];
extern s32 F2_D_0024A250[];
extern s32 F2_D_0024A254[];
extern s32 F2_D_0024A258[];
extern s32 F2_D_0024A270[];
extern s32 F2_D_0024A2A0[];
extern s32 F2_D_0024B240;
extern s32 F2_D_0031388C;
extern s32 F2_D_0073E780[];
extern s32 F2_D_0073F170[];
extern s32 F2_D_00767004;
extern s32 F2_D_00767008;
extern s32 F2_D_0076700C;
extern s32 F2_D_00767018;
extern s32 F2_D_0076711C;
extern s32 F2_D_0076712C;
extern s32 F2_D_007671A4;
extern s32 F2_D_007671A8;
extern s32 F2_D_007671AC;
extern s32 F2_D_007671B0;
extern s32 F2_D_007671B8;
extern s32 F2_D_0076A6B0;
extern s32 F2_D_0076A6B4;
extern s32 F2_D_0076A6B8;
extern s32 F2_D_0076A6BC;
extern s32 F2_D_0076A6C0;
extern s32 F2_D_0076A6C4;
extern s32 F2_D_0076A6E4;
extern s32 F2_D_0076A6E8;
extern s32 F2_D_0076A6EC;
extern s32 F2_D_0076A6F0;
extern s32 F2_D_0076A6F4;
extern s32 F2_D_0076A6F8;
extern s32 F2_D_0076A6FC;
extern s32 F2_D_0076A704;
extern s32 F2_D_0076A708;
extern s32 F2_D_0076A70C;
extern s32 F2_D_0076A710;
extern s32 F2_D_0076A714;
extern s32 F2_D_0076A718;
extern s8 D_00723F94;
extern u16 D_0048BDE0[];
extern u16 D_0048BE02[];
extern u16 D_006FE4E0[9][2];
extern u16 D_00723EA0[];
extern u32 D_0048ADA0[];
extern u32 D_006FF640[16];
extern u32 D_006FF680[];
extern u8 *D_0023BFC0;
extern u8 *D_0023BFC4;
extern u8 *D_0023BFCC;
extern u8 *D_006FE520[];
extern u8 D_0023B230[];
extern u8 D_0023BFE0;
extern u8 D_0023BFF8;
extern u8 D_00306646[];
extern u8 D_00386650[0x100];
extern u8 D_00386654[];
extern u8 D_00389740[0x10];
extern u8 D_003E8230[][0x1170];
extern u8 D_0048BBE0[];
extern u8 D_006E0751[];
extern u8 D_006FE340[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern u8 D_006FED7C[];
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
extern u8 D_0071A040[];
extern u8 D_0071A044[];
extern u8 D_0071A048[];
extern u8 D_0071A052[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A075[];
extern u8 D_00720790[];
extern u8 D_00720890[];
extern u8 D_00720990[];
extern u8 D_007209B0[];
extern u8 D_00720AA0[];
extern u8 D_00720B82;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA4[];
extern u8 D_00720BC9[];
extern u8 D_00720BCD[];
extern u8 D_00720BD1[];
extern u8 D_00720BD5[];
extern u8 D_00720BE1;
extern u8 D_00720BE2;
extern u8 D_00720BE3;
extern u8 D_00720BE4[];
extern u8 D_00720BE5;
extern u8 D_00723F98;
extern u8 D_00723F9E[];
extern u8 D_00724030[];
extern u8 D_00724230[][0xC];
extern u8 F2_D_0024B220[];
extern u8 F2_D_0073E160[];
extern u8 F2_D_0073E170[];
extern u8 F2_D_0073E790[];
extern u8 F2_D_0073F2D0[];
extern u8 F2_D_0073F2D1[];
extern u8 F2_D_0073F2D2[];
extern u8 F2_D_0073F2D3[];
extern u8 F2_D_00740CC0[];
extern u8 F2_D_00755000[];
extern u8 F2_D_00755030[];
extern u8 F2_D_00755088[];
extern u8 F2_D_00755090[];
extern u8 F2_D_00755098[];
extern u8 F2_D_007550A0[];
extern u8 F2_D_00766CF0;
extern u8 F2_D_00766DE0;
extern u8 F2_D_0076A6A0[];
extern u8 F2_D_0076A6E0[];
extern void *D_0023B1A0[2];
extern void *D_0023B318[];
extern void *D_0023BFB8;
extern void *D_006FE498[];
extern void *D_00707D70[];
f32 func_00191B60(f32 x);
f32 func_00191B70(f32 x);
f32 func_005849B0(u16 id);
f32 func_00584BA0(u16 id);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_006A89C0(s32 n);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 F2_func_006BBCB0(void);
s16 func_006A2040(void *e);
s16 func_006A2060(void *e);
s32 F2_func_001B6150(char *s);
s32 F2_func_001B6350(u8 *arg0);
s32 F2_func_001C2E20(void);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_006B3500(DrawObjFull *arg0);
s32 F2_func_006B3710(u8 *arg0, s32 arg1);
s32 F2_func_006B37F0(Thing *arg0);
s32 F2_func_006B4BC0(s32 arg1, u8 *a1);
s32 F2_func_006B5440(void);
s32 F2_func_006B5E40(u8 *arg0);
s32 F2_func_006B6A80(void);
s32 F2_func_006B8070(s32 arg0);
s32 F2_func_006B80C0(void);
s32 F2_func_006BA8B0(void);
s32 F2_func_006BAB40(s32 arg0);
s32 F2_func_006BBD10(void);
s32 F2_func_006BCF00(void);
s32 F2_func_006D4BB0(Thing *arg0);
s32 func_00193920(void *l);
s32 func_00193E00(void *t);
s32 func_001940B0(void *t);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001A0170(u8 mode, u32 c);
s32 func_001AAB10(void *s);
s32 func_001AAE10(void *r);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
void func_001AECB0(void *);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001B88D0(DrawObjFull *o, s32 n, s32 id);
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_005409B0(u32 n);
s32 func_00540A10(s32 n);
s32 func_0054D4F0(const f32 *from, const f32 *to, s32 kind, s32 skip);
s32 func_00551BA0(u16 room, u8 door);
s32 func_00551BE0(u16 room, u8 door);
s32 func_005C1060(DrawObjFull *p);
s32 func_005C6170(s32 i);
s32 func_005C6240(s32 i);
s32 func_005F4080(Npc *n);
s32 func_0060E010(Thing *t);
s32 func_00636F60(DrawObjFull *o);
s32 func_006A2AB0(void *e, void *m, s8 a);
s32 func_006A6F60(void *v, s32 i, f32 *pos);
s32 func_006A7080(void *v, s32 x, s32 y, f32 *pos);
s32 func_006A7360(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
s32 func_006A87D0(DrawObjFull *o);
s32 func_006A87F0(void);
s32 func_006A8860(u8 room, s16 y);
s32 func_006AAFC0(s32 id);
s32 func_006AB470(s32 part, s32 room);
s32 func_006AC490(void);
s32 func_006AEE70(s32 i, s32 extra);
s32 func_006AEF40(void);
s32 func_006B5B30(MapSprite *s);
s32 func_006B6B20(s32 n);
s32 func_006B6C00(void);
s32 func_006BBFC0(Thing *t);
s32 func_006C08F0(Thing *t);
s32 func_006C3270(Thing *t, const f32 *to, u16 heading, u16 frames);
s32 func_006C4EE0(Thing *t);
s32 sprintf(char *s, const char *f, ...);
s32 strcmp(const char *a, const char *b);
s32 F2_func_005CDEB0(s32 arg0, s32 arg1, s8 *arg2, s8 *arg3);
s8 *func_001C02F0(s32 arg0);
s8 *func_006AB9D0(s32 id);
s8 *func_006ABA20(s32 id);
s8 *func_006ACBC0(u16 id);
s8 func_00602870(f32 *out, const f32 *pos, s8 not, s8 of4);
s8 func_006C4850(u16 room, const f32 *pos);
u16 *func_001B4600(u8 *s, u16 *dst);
u16 func_00584A80(u16 id);
u16 func_00584B10(u16 id);
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 func_006C21E0(Thing *t);
u32 strlen(const char *s);
u8 *func_001B4290(s32 mode, u8 *font);
u8 *func_006A5CB0(s32 a, u8 *buf, s32 n, s32 tbp);
u8 *func_006A5F20(s32 a, u8 *buf, s32 n, s32 tbp);
u8 *func_006A8E80(void *st, u8 *p);
u8 *func_006A8F10(void *st, u8 *p);
u8 *func_006A9550(void *st, u8 *p);
u8 *func_006A95D0(void *st, u8 *p);
u8 *func_006A9620(void *st, u8 *p);
u8 *func_006B9860(u8 room);
u8 F2_func_006B3580(Thing *arg0);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_006BC150(DrawObjFull *o, void *w, u16 mask, s8 i);
u8 func_006BC9D0(DrawObjFull *obj);
void *func_006AB240(s32 i, s32 *n);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001A09A0(void);
void F2_func_001C6870(void);
void F2_func_001C6940(void);
void F2_func_00351EF0(void);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_0058FD10(s32 arg0);
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);
void F2_func_005B27E0(s32 arg0, f32 *arg1, f32 *arg2, s16 arg3);
void F2_func_005B3F50(s32 arg0, Vec3 *arg1);
void F2_func_006B2E80(Thing *arg0);
void F2_func_006B2F00(u8 *arg0);
void F2_func_006B2F30(u8 *arg0);
void F2_func_006B2F50(u8 *arg0);
void F2_func_006B3010(u8 *arg0);
void F2_func_006B3030(u8 *arg0);
void F2_func_006B4F30(u8 *arg0);
void F2_func_006B4FE0(u8 *arg0);
void F2_func_006B50A0(u8 *arg0);
s32 F2_func_006B53D0(void);
void F2_func_006BACD0(u8 *arg0);
void F2_func_006BAD50(void);
void F2_func_006BB200(s32 arg0);
void F2_func_006BB4C0(s8 *arg0);
void F2_func_006BBA00(void);
void F2_func_006BC7B0(u8 *arg0, s8 *arg1, s8 *arg2);
void F2_func_006CA1C0(void);
void F2_func_006CAFB0(Thing *arg0);
void F2_func_006CB120(u8 *arg0);
void F2_func_006CB750(Thing *arg0);
void F2_func_006CB7B0(u8 *arg0);
void F2_func_006CB800(Thing *arg0);
void F2_func_006CB8E0(u8 *arg0);
void F2_func_006CB900(u8 *arg0);
void F2_func_006CB910(u8 *arg0);
void F2_func_006CB930(Thing *arg0);
void F2_func_006CED00(Thing *arg0);
void func_0018F930(f32 s, f32 *m);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190570(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00191510(f32 *v, f32 angle);
void func_00191610(f32 *v, f32 angle);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC80(s32 n, const char *name);
void func_001ADD00(s32 n);
void func_001AE430(s32 a, s32 b);
void func_001AE9B0(void);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC40(s32 arg0);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B3840(void);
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
void func_001B6EE0(void);
void func_001B9140(s32 frames);
void func_001BFFB0(char *src, char *dst);
void func_001C0940(s32 mode, s32 kind);
void func_0034E1C0(void);
void func_0058DD50(Npc *n);
void func_005A9CA0(void);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005C15E0(DrawObjFull *p);
void func_005F40C0(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
void func_00603830(Rot4 rot, const f32 *v, f32 *out);
void func_00639CE0(DrawObjFull *o);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_0064F1D0(u8 room, u8 door, s32 n);
void func_00652B50(Npc *o, u8 kind);
void func_00680260(f32 *pos);
void func_0068AE50(Npc *n, f32 *to);
void func_006908D0(Npc *n);
void func_00690910(Npc *n);
void func_006A0D90(Thing *t);
void func_006A3B60(void *arg_spA0, void *arg_spB0, Relation *arg_spC0, f32 *arg_spD0, u8 *arg_spE0, void *arg_spF0, void *arg_sp100, Relation *arg_sp110, f32 *arg_sp120, s16 *arg_sp130, void *arg_sp140, void *arg_sp150, void *arg_sp160, f32 *arg_sp170, s32 arg_sp18C, f32 arg_sp190, f32 arg_sp194, f32 arg_sp1A0, f32 arg_sp1A4);
void func_006A4680(f32 *dist, s32 n, u8 *ids);
void func_006A4700(Npc *n);
void func_006A47F0(Npc *n);
void func_006A4890(Npc *n);
void func_006A48B0(Npc *n);
void func_006A48C0(Npc *n);
void func_006A48D0(Npc *n);
void func_006A48E0(Npc *n);
void func_006A48F0(void);
void func_006A4900(Npc *n);
void func_006A4980(Npc *n);
void func_006A4D10(void);
void func_006A4D90(void);
void func_006A4EF0(Thing *t);
void func_006A4F80(Thing *t);
void func_006A5170(Thing *t);
void func_006A51B0(Thing *t);
void func_006A5680(Thing *t);
void func_006A5A10(s32 a);
u8 *func_006A6140(s32 a, u8 *img, s32 count, s32 tbp);
u8 *func_006A69F0(s32 a, u8 *p, u16 tbp, void *m);
void func_006A6D60(void *v);
void func_006A7170(s32 x, s32 y);
void func_006A7190(s32 clut);
void func_006A71A0(u32 rgba);
void func_006A72F0(s32 n);
void func_006A7BE0(s32 room, s32 *parts);
void func_006A7D60(f32 zoom, s32 floor, s32 ox, s32 oy, f32 scale);
void func_006A8970(u8 *out);
void func_006A8A90(s32 a);
void func_006A8C90(void);
void func_006A8D90(void);
void func_006AA0E0(void);
void func_006AA8A0(void);
void func_006AA980(void);
void func_006AAA50(s32 i);
void func_006AAB60(void);
void func_006AB010(void *s);
void func_006AB120(void);
void func_006AB4B0(void);
void func_006AB4E0(s32 which);
void func_006ABBF0(void *w, s8 *s);
void func_006ABCB0(void *w, s8 *s);
void func_006ABD70(u8 a, u8 b, s32 c, s32 kind);
void func_006AC3C0(void);
void func_006AC510(void);
void func_006AC7D0(void);
void func_006AC8A0(void);
void func_006AC8D0(u8 mode);
void func_006ACD70(u16 id, u8 player);
void func_006ACE50(DrawObjFull *o);
void func_006AD3A0(DrawObjFull *o, u8 what);
void func_006AD550(DrawObjFull *o);
void func_006AD690(s32 i);
void func_006AD960(void *mp, u8 player, s32 init);
void func_006ADE30(ItemSlot *s, MenuItem *e);
void func_006AE0F0(s32 player);
void func_006AE370(s32 a);
void func_006AE3D0(u8 *p);
void func_006AE420(s32 mode, u8 player);
void func_006AE930(void);
void func_006AF010(void);
void func_006B32D0(void);
void func_006B3600(void);
void func_006B38E0(void);
void func_006B5740(void);
void func_006B5A20(void);
void func_006B6330(char *d, char *text, s32 from, s32 to);
void func_006B6380(void);
void func_006B66F0(void);
void func_006B69D0(s32 n);
void func_006B6CA0(ItemObj *o, MenuItem *e, s32 roomItem);
void func_006B72D0(void);
void func_006B8670(void);
void func_006B89A0(void);
void func_006B9390(void);
void func_006B95C0(void);
void func_006B9610(void);
void func_006B9650(MapSprite *s, s32 n, s32 c);
void func_006B9910(void);
void func_006B9D20(void);
void func_006BA610(void);
void func_006BA8D0(Npc *n);
void func_006BA9C0(Npc *n);
void func_006BAA20(Npc *n);
void func_006BAA40(Npc *n);
void func_006BAA50(Npc *n);
void func_006BAA60(Npc *n);
void func_006BAA70(Npc *n);
void func_006BAA80(void);
void func_006BAA90(Npc *n);
void func_006BB110(Thing *t);
void func_006BB1C0(Thing *t);
void func_006BB2F0(Thing *t);
void func_006BB4E0(Thing *t);
void func_006BB5E0(Thing *t);
void func_006BB6A0(Thing *t);
void func_006BBB60(Thing *t, u8 act, u8 step);
void func_006BBF30(Thing *t, s32 motion);
void func_006BC030(void);
void func_006BC600(s8 ki, s8 kj, f32 *push);
void func_006BCCC0(DrawObjFull *o, void *w, s16 i);
void func_006BE2F0(DrawObjFull *o, void *w);
void func_006BE5C0(void);
void func_006BE760(Thing *t);
void func_006BED10(Thing *t);
void func_006BEE80(Thing *t);
void func_006BF240(Thing *t);
void func_006BF270(Thing *t);
void func_006BF7D0(Thing *t);
void func_006BFE80(Thing *t);
void func_006C0220(Thing *t);
void func_006C0840(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void func_006C4640(Thing *t);
void func_006C4B00(Thing *t);
void func_006C4BA0(Thing *t);
void func_006C4DB0(Thing *t, u8 who);

void F2_func_006B2E80(Thing *arg0) {
    s32 temp_a1;

    s32 temp_a2;

    arg0->unk54A = 0x17;
    arg0->unkC36 = 0;
    temp_a2 = arg0->unkC94 | 0x201;
    arg0->unkC94 = temp_a2;
    arg0->unk32 = 0xFF;
    temp_a1 = arg0->unkC94 | 2;
    arg0->unkC94 = temp_a1;
    arg0->unkBA5 = 1;
    ((s16 (*)(Thing *, s32, s32)) F2_D_0073E780[arg0->act[0]])(arg0, temp_a1, temp_a2);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006B2F00(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x540) = 1;
    FIELD(arg0, s16, 0xC) = 1;
    FIELD(arg0, s32, 0x1D8) = (s32) *D_0023A7F4;
}


void F2_func_006B2F30(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A19C[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006B2F50(u8 *arg0) {
    s16 temp_v1;

    if (F2_func_006B37F0((Thing *) arg0) & 0xFF) {
        if (FIELD(arg0, u8, 0xA) != 0) {
            return;
        }
        temp_v1 = FIELD(arg0, s16, 0xC) - 1;
        FIELD(arg0, s16, 0xC) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u8, 0xC43) = F2_func_006B3580((Thing *) arg0);
            if (FIELD(arg0, u8, 0xC43) != 0xFF) {
                FIELD(arg0, s8, 8) = 2;
                FIELD(arg0, s8, 9) = 0;
                FIELD(arg0, u8, 0xA) = 0;
                FIELD(arg0, s8, 0xB) = 0;
                FIELD(arg0, s16, 0x12) = 1;
                FIELD(arg0, s8, 0xC54) = 0x37;
                return;
            }
            FIELD(arg0, s16, 0xC) = (s16)(0xB4 / (s32)D_0023BF7C);
        }
    }
}


void F2_func_006B3010(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A1A0[FIELD(arg0, u8, 9)])(arg0);
}


s32 F2_func_006B3500(DrawObjFull *arg0) {
    if (arg0->unkBA0 & 0x400) {
        return 0;
    }
    if (func_00634640(arg0, 0) != 0) {
        return 0;
    }
    if (arg0->unkBA0 & 8) {
        return 0;
    }
    return (func_00636F60(arg0) == 0) & 0xFF;
}


u8 F2_func_006B3580(Thing *arg0) {
    u8 frame[0x70];
    Vec3 v;
    DrawObjFull *temp_a0;
    DrawObjFull *temp_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;

    u8 var_s1;

    var_s1 = 0xFF;
    var_f20 = -1.0f;
    FIELD((frame + 0x60), f32, 0) = arg0->pos[0];
    FIELD((frame + 0x60), f32, 4) = (f32)arg0->pos[1];
    FIELD((frame + 0x60), f32, 8) = (f32)arg0->pos[2];
    if (!(func_0060EF30(arg0) & 0xFF)) {
        return arg0->unkC26;
    }
    FIELD(F2_D_0024B220, s16, 0) = 0;
    while (FIELD(F2_D_0024B220, s16, 0) < 4) {
        temp_a0 = &D_00476DD0[FIELD(F2_D_0024B220, s16, 0)];
        if ((D_00306590.unk1C == temp_a0->unk1E2) && (temp_a0->active != 0) && (temp_a0->unk54F != 0x1A)) {
            FIELD(&v.x, f32, 0) = temp_a0->unk38[0];
            FIELD(&v.x, f32, 4) = (f32)temp_a0->unk38[1];
            FIELD(&v.x, f32, 8) = (f32)temp_a0->unk38[2];
            v.y += 10.0f;
            if (func_00549860((const f32 *)(frame + 0x60), &v.x, -1, 0, (s32 *)(frame + 0x6C)) == 0) {
                temp_v0 = &D_00476DD0[FIELD(F2_D_0024B220, s16, 0)];
                temp_f2 = temp_v0->unk38[0] - arg0->pos[0];
                temp_f0 = temp_v0->unk38[2] - arg0->pos[2];
                temp_f0_2 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
                if (var_f20 < temp_f0_2) {
                    var_s1 = *F2_D_0024B220;
                    var_f20 = temp_f0_2;
                }
            }
        }
        FIELD(F2_D_0024B220, s16, 0) += 1;
    }
    return var_s1;
}


s32 F2_func_006B37F0(Thing *arg0) {
    return func_0060EF30(arg0);
}










s32 F2_func_006B4BC0(s32 arg1, u8 *a1) {
    u8 frame[0x50];
    s32 temp_v0;
    s32 var_s1;
    s8 **var_s2;

    u8 *var_a0;

    if (D_00306590.unk1A == 0) {
        return -1;
    }
    var_a0 = D_006FE340;
    var_s2 = NULL;
loop_6:
    temp_v0 = FIELD(var_a0, s32, 0);
    if (temp_v0 >= 0) {
        if (temp_v0 == (D_00306590.unk1A & 0xFFFF)) {
            var_s2 = FIELD(var_a0, s8 **, 4);
        } else {
            var_a0 += 8;
            goto loop_6;
        }
    }
    var_s1 = 0;
    if (var_s2 == NULL) {
        return -1;
    }
loop_13:
    if (*var_s2 == NULL) {
        return -1;
    }
    memset((frame + 0x48), 0, 8);
    strncpy((char *)(frame + 0x48), (const char *)(*var_s2), 5);
    if (strcmp((const char *)(frame + 0x48), (const char *)a1) == 0) {
        return var_s1;
    }
    var_s2 = (s8 **)((u8 *)var_s2 + 8);
    var_s1 += 1;
    goto loop_13;
}


void F2_func_006B4F30(u8 *arg0) {
    FIELD(arg0, s8, 1) = 1;
}


void F2_func_006B4FE0(u8 *arg0) {
    s32 var_v1;
    u8 temp_a1;

    if ((D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) && (FIELD(arg0, u8, 0x13F) != 0) && (FIELD(arg0, s32, 0x138) > 0)) {
        temp_a1 = FIELD(arg0, u8, 0x142);
        if ((s32)temp_a1 < 0x64) {
            var_v1 = (s32)temp_a1 < 0x41;
            if (!(D_006E5940[temp_a1].flags & 0x10)) {
                goto block_6;
            }
            goto block_9;
        }
block_6:
        if ((temp_a1 == 0xFA) || (temp_a1 == 0xFB)) {
            var_v1 = (s32)temp_a1 < 0x41;
block_9:
            if ((var_v1 != 0) || ((s32)temp_a1 >= 0x45)) {
                FIELD(arg0, s16, 0x540) = 0;
            }
        }
    }
}


void F2_func_006B50A0(u8 *arg0) {
    u8 temp_a0;

    if (D_0048BF60.unk1D == func_001AF440((s32)FIELD(arg0, u16, 0x1E2))) {
        temp_a0 = FIELD(arg0, u8, 0xBCC);
        if ((temp_a0 != 0) && (D_0048AD90[(s32)temp_a0 >> 5] & (1 << (temp_a0 & 0x1F)))) {
            FIELD(arg0, s16, 0x540) = 0;
        }
    }
}


s32 F2_func_006B53D0(void) {
    s32 temp_s0;

    s32 temp_v1;

    temp_s0 = F2_D_0076A70C;
    D_0023BFD4 = temp_s0;
    memset((u8 *) D_0023BFD4, 0, 0x594);
    temp_v1 = temp_s0 + 0x5D3;
    return (s32)func_006A6140(0, (u8 *) (((temp_v1 < 0) ? (s32)(temp_v1 + 0x3F) >> 6 : temp_v1 >> 6) << 6), 0x20, D_00306590.mapTbp + 0x400);
}


s32 F2_func_006B5440(void) {
    s32 temp_s0;

    u8 *temp_v0;

    temp_s0 = F2_D_0076A710;
    if (D_00306590.unk45 != 1) {
        return temp_s0;
    }
    memset(D_00720AA0, 0, 0xD4);
    temp_v0 = func_006A5F20(0, func_006A5CB0(0, (u8 *) temp_s0, 0x28, (s32)D_00306590.mapTbp), 1, D_00306590.mapTbp + 0x600);
    D_0048BF60.unkAC = 1;
    return (s32)temp_v0;
}


s32 F2_func_006B6A80(void) {
    switch (D_00306590.unk1A) {
    case 0:
        return 0;
    case 0x28:
        return 0;
    case 6:
        return 0;
    case 0xF:
        return 0;
    case 0xA:
        return 0;
    case 0x1A:
        return 0;
    default:
        return D_00306590.unk1A != 0x14;
    }
}


s32 F2_func_006B80C0(void) {
    if ((D_00306590.unk1A == 0xA) && ((D_00306590.unk1C == 4) && (FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0) == 2))) {
        return 1;
    }
    return 0;
}


s32 F2_func_006BA8B0(void) {
    return FIELD(F2_D_0076A6E0, s32, 0);
}


s32 F2_func_006BAB40(s32 arg0) {
    s32 var_v0;

    D_0048BF60.unkAE = 1;
    if (arg0 == 0) {
        D_0048BF60.unkAD = 0;
        if (D_0048BF60.unkAC == 1) {
            return 0;
        }
        F2_func_006B5440();
        var_v0 = 1;
        
        return var_v0;
    }
    var_v0 = 0;
    if (arg0 == 1) {
        D_0048BF60.unkAC = 0;
        if (D_0048BF60.unkAD == 1) {
            return 0;
        }
        F2_func_006B5E40(D_0023BFB8);
        var_v0 = 1;

        return var_v0;
    }
    return var_v0;
}


void F2_func_006BACD0(u8 *arg0) {
    memcpy(FIELD(D_00720990, u8 *, 0), (u8 *)(u8 *)arg0 + FIELD(arg0, s32, 4), FIELD(arg0, u32, 0));
    memcpy((u8 *) F2_D_00767018, (u8 *)(u8 *)arg0 + FIELD(arg0, s32, 8), 0x80);
    memcpy(D_00724030, (u8 *)(u8 *)arg0 + FIELD(arg0, s32, 0xC), 0x200);
}


void F2_func_006BAD50(void) {
    if ((F2_D_0076A6FC != 0) && (D_00306590.door != NULL)) {
        memset(D_00306590.door, 0, 0x4000);
        memset(D_00720990, 0, 0x1C);
        FIELD(D_00720990, u8 *, 0) = D_00306590.door;
        memcpy(FIELD(D_00720990, u8 *, 0), (u8 *) F2_D_0076A6FC, (u32)F2_D_0076A6BC);
        D_007209A4 = F2_D_0076A6BC;
        F2_D_00767004 = FIELD(FIELD(D_00720990, u8 *, 0), s32, 0);
        F2_D_0076700C = FIELD(FIELD(D_00720990, u8 *, 0), s32, 4);
        F2_D_00767008 = (s32)(FIELD(D_00720990, u8 *, 0) + 0x10);
        F2_D_00767018 = (s32) &FIELD(D_00720990, u8 *, 0)[D_007209A4];
        F2_D_00767004 += F2_D_00767008;
        memset((u8 *) F2_D_00767018, 0, 0x80);
    }
}


void F2_func_006BB200(s32 arg0) {
    s32 var_v1;

    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, 0xE8);
        D_0023BFCC = (u8 *)(F2_D_0031388C + 0x16000);
        if (arg0 == 0) {
            if (F2_D_0076A6C4 == 0) {
                D_0023BFC8 = NULL;
                return;
            }
            func_006AB120();
            var_v1 = F2_D_0076A704;
            goto block_10;
        }
        if (F2_func_0034E530((s32)D_00306590.unk1A) != 0) {
            D_0023BFC8 = NULL;
            return;
        }
        if (F2_D_0076A6C0 == 0) {
            D_0023BFC8 = NULL;
            return;
        }
        var_v1 = D_00306620;
block_10:
        D_0023BFC8 = (s32 *) var_v1;
    }
}


void F2_func_006BB4C0(s8 *arg0) {
    s32 var_a3;

    u8 *var_a2;

    var_a3 = 0;
    if (F2_D_0076A6C0 == 0) {
        *arg0 = 0;
        return;
    }
    var_a2 = (u8 *)(D_00306620 + FIELD(D_00306620, s32, 8));
loop_4:
    if (FIELD(var_a2, u8, 1) == FIELD(&D_00306590, u8, 0x1C)) {
        if (D_00306590.unk3D == 0) {
            func_001BFFB0((char *)((u8 *)var_a2 + 8), (char *)arg0);
            return;
        }
        func_001BFFB0((char *)((u8 *)var_a2 + 0x28), (char *)arg0);
    } else {
        var_a3 += 1;
        var_a2 = (u8 *)((u8 *)var_a2 + 0x58);
        if (var_a3 < 0x7F) {
            goto loop_4;
        }
    }
}


void F2_func_006BBA00(void) {
    u32 var_v1;

    D_00723EA0[0] = (u16)D_0048BF60.unkC0;
    if (func_001AF510() == 1) {
        var_v1 = FIELD(((u8 *)&D_00476DD0->ctrl.cur + (D_0048BF60.unk1D * 0x1100)), u32, 0);
    } else {
        var_v1 = D_00476DD0->ctrl.cur;
    }
    D_00720BE0.held = (u16)var_v1;
    D_00720BE0.repeat = (u16)D_003063E0.repeat;
    D_00720BE0.rx = D_003063E0.rx;
    D_00720BE0.ry = D_003063E0.ry;
    D_00720BE0.rmag = D_003063E0.rmag;
    D_00720BE0.lx = D_003063E0.lx;
    D_00720BE0.ly = D_003063E0.ly;
    D_00720BE0.lmag = D_003063E0.lmag;
}


s16 F2_func_006BBCB0(void) {
    if (D_0023BFB8 == NULL) {
        return -1;
    }
    if (func_006AC490() != 0) {
        if (*D_00720BE4 == 2) {
            return FIELD(D_0023BFB8, s16, 6);
        }

        return -1;
    }
    return -1;
}


s32 F2_func_006BBD10(void) {
    s32 var_s0;

    s32 var_v0;

    var_s0 = -1;
    if ((D_0023BFBC != NULL) && (func_006AC490() != 0)) {
        var_v0 = -1;
        if (*D_00720BE4 == 1) {
            if ((*D_00723F9E == 2) && (D_00720BE0.unk0[0] == 3)) {
                var_s0 = (FIELD(D_0023BFBC, u8, 0x3077) << 0x10) | FIELD(D_0023BFBC, u8, 0x307F);
            }
            goto block_6;
        }
    } else {
block_6:
        var_v0 = var_s0;
    }
    return var_v0;
}


void F2_func_006BC7B0(u8 *arg0, s8 *arg1, s8 *arg2) {
    s8 temp_a0;

    u8 *var_s2;

    var_s2 = arg0;
loop_5:
    temp_a0 = FIELD(var_s2, s8, 0);
    if (temp_a0 == 0) {
        FIELD(arg1, s8, 0) = 0;
        return;
    }
    if (temp_a0 == 0x3C) {
        FIELD(arg1, s8, 0) = temp_a0;
        FIELD(arg1, s8, 1) = (s8)FIELD(var_s2, s8, 1);
        FIELD(arg1, s8, 2) = (s8)FIELD(var_s2, s8, 2);
        FIELD(arg1, s8, 3) = 0;
        if (strcmp((const char *)arg1, (const char *)arg2) == 0) {
            strcpy((char *)arg1, (const char *)((u8 *)var_s2 + 3));
            FIELD(var_s2, s8, 0) = 0;
            return;
        }
    }
    var_s2 = (u8 *)((u8 *)var_s2 + 1);
    goto loop_5;
}


s32 F2_func_006BCF00(void) {
    s32 var_v0;

    if ((u8)D_0048BF60.unk63 == 0) {
        var_v0 = 0;
        
        return var_v0;
    }
    switch (*D_00720BE4) {
    case 1:
        if (*D_00723F9E != 2) {
            var_v0 = 1;
            switch (*D_00723F9E) {
            case 1:
                return 2;
            case 0:
                return var_v0;
            default:
                return 0;
            }
        } else {
            return 3;
        }
        break;
    case 2:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    default:
        var_v0 = 0;

        return var_v0;
    }
}


void F2_func_006CA1C0(void) {
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x96, 0xB8);
    func_001B43C0((u8 *)(*F2_func_001C1DA0()));
    func_001B4320(0x96, 0xCC);
    func_001B43C0(FIELD(F2_func_001C1DA0(), u8 *, 4));
    if (D_00720BE1 == 0) {
        func_001B4380(0x80000080);
        func_001B43C0((u8 *)F2_func_001C1770(0));
        func_001B4380(0x80808080);
        func_001B43C0((u8 *) D_0070DDB0);
        func_001B43C0((u8 *)F2_func_001C1770(1));
        return;
    }
    func_001B4380(0x80808080);
    func_001B43C0((u8 *)F2_func_001C1770(0));
    func_001B43C0((u8 *) D_0070DDB0);
    func_001B4380(0x80000080);
    func_001B43C0((u8 *)F2_func_001C1770(1));
}










void F2_func_006CAFB0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->unk10 = 0x1E;
    func_006BBF30(arg0, (s32)(func_001ADEF0(1) & 0xFFFF) % 3);
    func_0055C4E0(arg0);
}


void F2_func_006CB120(u8 *arg0) {
    FIELD(arg0, u8, 0xA) += 1;
}


void F2_func_006CB750(Thing *arg0) {
    arg0->unk32 = 0xFF;
    if ((s8)func_0055C030(arg0, 1.0f) > 0) {
        func_006BBB60(arg0, 3, 0);
        arg0->unkC94 &= ~0x2000;
    }
}


void F2_func_006CB7B0(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_0024A250[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_006CB800(Thing *arg0) {
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        func_006BBF30(arg0, 0xA);
        arg0->parts[0x21] |= 1;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            if (FIELD((D_0071A075 + (arg0->set * 0x60)), u8, 0) & 1) {
                func_006BBB60(arg0, 4, 0);
                return;
            }
            func_006BBB60(arg0, 1, 1);
        } else {
        }
        break;
    }
}


void F2_func_006CB8E0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A254[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006CB900(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s8, 0x32) = 0xFF;
}


void F2_func_006CB910(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A258[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006CB930(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    if (arg0->act[2] != 0) {
        return;
    }
    arg0->act[2]++;
    arg0->visible = 0;
    func_006BBF30(arg0, 0);
    arg0->act[0] = 1;
    arg0->act[1] = 0;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
}


void F2_func_006CED00(Thing *arg0) {
    DrawObjFull *temp_v0;

    Vec4f *temp_a3;

    arg0->unkC94 &= ~0x20;
    temp_v0 = &D_00476DD0[func_0060DFA0(arg0) & 0xFF];
    D_0023BFF4 = temp_v0;
    arg0->target = temp_v0;
    arg0->unkD1C[9] = 0;
    FIELD(arg0, s8, 0xD84) = 0;
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 0;
    arg0->shadow = 0;
    FIELD(arg0, s16, 0xD62) = 1;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->unkC = (0x3C / (s32)D_0023BF7C) * FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0);
    arg0->unkC = (s16)(0xB4 / (s32)D_0023BF7C);
    arg0->unkC94 |= 0x201;
    arg0->unkBDA = 0x71C;
    arg0->unkBDC = 0x71C;
    FIELD(arg0, s16, 0xD6A) = 1;
    FIELD(arg0, s16, 0xD6C) = 0;
    switch (arg0->unkC2B) {
    case 0:
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        break;
    case 1:
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        arg0->unkC = 0xA;
        FIELD((D_0071A040 + (arg0->set * 0x60)), s32, 0) = 0x12C0;
        FIELD((D_0071A044 + (arg0->set * 0x60)), s32, 0) = 0;
        FIELD((D_0071A048 + (arg0->set * 0x60)), s32, 0) = 0x21FC;
        break;
    case 2:
        arg0->act[0] = 9;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        break;
    case 3:
        arg0->act[0] = 9;
        arg0->act[1] = 1;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->unk54A = 0xF;
        arg0->unk32 = 0xFF;
        break;
    case 4:
        func_006BF240(arg0);
        break;
    default:
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        break;
    }
    func_006C4300(arg0, 0, 0, 0.0f, 0.0f);
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    FIELD(arg0, s8, 0xD83) = 0;
    arg0->unkC9B = 0;
    arg0->unkC9A = 0;
    arg0->unkC26 = 0;
    arg0->maxHp = arg0->hp;
    D_0023C000 = 0;
    while (D_0023C000 < (s32)arg0->anims->per) {
        arg0->layers[D_0023C000].unk10[0xB] = 0;
        D_0023C000 += 1;
    }
    arg0->padD2D[4] = 8;
    arg0->padD41[2] = 0xC;
    arg0->unk1A8 = *D_00707D70;
    arg0->unk1D8 = *D_0023B318;
    temp_a3 = **D_006F4D2C;
    arg0->unkC70.v[0] = temp_a3->v[0];
    arg0->unkC70.v[1] = temp_a3->v[1];
    arg0->unkC70.v[2] = temp_a3->v[2];
    arg0->unkC70.v[3] = temp_a3->v[3];
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 0x10;
    arg0->unk552 = 0x16;
    arg0->unkC84 = 1;
}


void func_006A0D90(Thing *t) {
    u8 frame[0xC0];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 var_f0;

    s64 var_v1;

    FIELD((frame + 0x60), s64, 0) = (s64)FIELD(F2_D_0073E160, s64, 0);
    FIELD((frame + 0x60), f32, 8) = (f32)FIELD(F2_D_0073E160, f32, 8);
    FIELD((frame + 0x50), s64, 0) = (s64)FIELD(F2_D_0073E170, s64, 0);
    FIELD((frame + 0x50), f32, 8) = (f32)FIELD(F2_D_0073E170, f32, 8);
    if ((D_00306590.unk1A != 6) && ((t->unkBA5 != 1) || (t->act[0] == 2)) && (t->unkBA3 == 0) && (func_00191590((f32 *)(frame + 0x60), (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f), func_003404F0((f32 *)(frame + 0x70), (const f32 *)((Vec3 *) (frame + 0x60)), (const f32 *)((Vec3 *) t->pos)), FIELD(frame, Vec3, 0x70).y = func_005E5B40((f32 *)(frame + 0x70), (frame + 0xBF), 0xFF), func_00191590((f32 *)(frame + 0x50), (D_00239E18 * (f32)(u16)t->rot[1]) / 65536.0f), func_003404F0((f32 *)(frame + 0x80), (const f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) t->pos)), FIELD(frame, Vec3, 0x80).y = func_005E5B40((f32 *)(frame + 0x80), (frame + 0xBE), 0xFF), (FIELD(frame, u8, 0xBF) != 0xFF))) {
        if (FIELD(frame, u8, 0xBE) == 0xFF) {
            return;
        }
        temp_f0 = func_00191A70(FIELD(frame, Vec3, 0x70).y - FIELD(frame, Vec3, 0x80).y);
        if (FIELD(frame, u8, 0xBF) != 1) {
            if (FIELD(frame, u8, 0xBE) == 1) {
                goto block_10;
            }
            if (!(temp_f0 <= 5.0f) && (temp_f0 < 99.0f)) {
                FIELD(&v2.x, s64, 0) = (s64)FIELD((frame + 0x70), s64, 0);
                FIELD(&v2.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x70).z;
                FIELD(&v3.x, s64, 0) = (s64)FIELD((frame + 0x80), s64, 0);
                FIELD(&v3.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x80).z;
                goto block_16;
            }
            t->rot[0] = 0;
            return;
        }
block_10:
        FIELD(&v2.x, s64, 0) = (s64)FIELD((frame + 0x70), s64, 0);
        FIELD(&v2.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x70).z;
        FIELD(&v3.x, s64, 0) = (s64)FIELD((frame + 0x80), s64, 0);
        FIELD(&v3.x, f32, 8) = (f32)FIELD(frame, Vec3, 0x80).z;
block_16:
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
            var_v1 = -(s16)((s16)(((s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / D_00239E18)) & 0xFFFF)));
        } else {
            var_v1 = (s64)(s32)(0.5f + ((65536.0f * temp_f0_2) / D_00239E18));
        }
        t->rot[0] = (s16)var_v1;
    }
}


void func_006AD960(void *mp, u8 player, s32 init) {
    DrawObjFull *temp_s1;
    ItemInfo *temp_v0_3;
    ItemInfo *temp_v0_5;
    ItemInfo *temp_v0_7;
    MenuItem *var_s0;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a1;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    u8 *temp_s4;
    u8 *temp_v0_2;
    u8 var_s2;
    u8 var_v0;
    u8 var_v0_3;
    u8 var_v0_4;
    u8 var_v0_5;
    u8 var_v0_6;
    u8 *var_v0_2;

    u8 *var_v1;

    var_s2 = player;
    if (init == 1) {
        memset(mp, 0, 0x3138);
        FIELD(mp, u8, 5) = var_s2;
        var_s2 = FIELD(mp, u8, 5);
    }
    temp_s1 = &D_00476DD0[var_s2];
    temp_s0 = var_s2 * 0xA;
    FIELD((temp_s0 + D_0023BFBC), s8, 0x310E) = 0;
    temp_v0 = func_006AAFC0(FIELD(((u8 *)&D_00476DD0->unkBB4 + (var_s2 * 0x1100)), u16, 0) - 1);
    var_a1 = var_s2 * 8;
    if (temp_v0 >= 0) {
        strcpy((char *)(D_0023BFBC + temp_s0 + 0x310E), F2_func_001C1800(temp_v0));
        var_a1 = var_s2 * 8;
    }
    temp_a2 = var_s2 * 2;
    FIELD((temp_a2 + (u8 *)mp), s16, 0x304C) = -1;
    var_s0 = (MenuItem *)((u8 *)(u8 *)mp + ((((var_a1 - var_s2) * 8) + var_s2) << 5) + 0x20);
    if ((var_s2 != D_0048BF60.unk1D) && (temp_s1->unkBA0 & 0x70)) {
        var_s3 = 0;
        D_00720BD5[var_s2] = 1;
        temp_s4 = &D_0048AC10.unk0[var_a1];
        FIELD(&D_0023BFBC[var_s2], s8, 0x3109) = 8;
loop_16:
        temp_v0_2 = &temp_s4[var_s3];
        if (var_s3 < (s32)FIELD(&D_0023BFBC[var_s2], u8, 0x3109)) {
            var_s0->flags = FIELD(temp_v0_2, u8, 0x12D6) != 0;
            if (var_s0->flags == 0) {
                memset(var_s0, 0, 0x98);
            } else {
                var_s0->slot = FIELD(temp_v0_2, u8, 0x12D6);
                func_006ADE30(&D_003967D0[var_s0->slot], var_s0);
                temp_v0_3 = func_00583E30(var_s0->slot);
                if (temp_v0_3 == NULL) {
                    var_s0->flags = 0;
                } else {
                    var_s0->iflags = temp_v0_3->flags;
                    var_s0->unk4F = temp_v0_3->unkC;
                    var_s0->unk4E = temp_v0_3->unk10[0];
                    if (var_s0->msg != NULL) {
                        var_v0 = FIELD(var_s0->msg, u8, 2);
                    } else {
                        var_v0 = 0;
                    }
                    var_s0->flags |= ((var_v0 & 0xFF & 1) << 7) & 0xFF;
                }
            }
            var_s3 += 1;
            var_s0 = (MenuItem *)((u8 *)var_s0 + 0x98);
            goto loop_16;
        }
    } else {
        D_00720BD5[var_s2] = 0;
        if (var_s2 != D_0048BF60.unk1D) {
            var_v0_2 = (u8 *)(u8 *)mp + temp_a2;
            if (temp_s1->unkB98 == 6) {
                var_s3_2 = 0;
                FIELD(&D_0023BFBC[var_s2], s8, 0x3109) = 8;
                while (var_s3_2 < (s32)FIELD(&D_0023BFBC[var_s2], u8, 0x3109)) {
                    var_v1 = (u8 *)temp_s1 + var_s3_2;
                    if (var_s3_2 < 4) {
                        var_v1 = (u8 *)temp_s1 + var_s3_2;
                        var_v0_3 = temp_s1->unkC84[var_s3_2] != 0;
                    } else {
                        var_v0_3 = FIELD(var_v1, u8, 0xC95) != 0;
                    }
                    var_s0->flags = var_v0_3;
                    if (var_s0->flags == 0) {
                        memset(var_s0, 0, 0x98);
                    } else {
                        if (var_s3_2 < 4) {
                            var_v0_4 = FIELD(var_v1, u8, 0xC94);
                        } else {
                            var_v0_4 = FIELD(var_v1, u8, 0xC95);
                        }
                        var_s0->slot = var_v0_4;
                        func_006ADE30(&D_003967D0[var_s0->slot], var_s0);
                        temp_v0_5 = func_00583E30(var_s0->slot);
                        if (temp_v0_5 == NULL) {
                            var_s0->flags = 0;
                        } else {
                            var_s0->iflags = temp_v0_5->flags;
                            var_s0->unk4F = temp_v0_5->unkC;
                            var_s0->unk4E = temp_v0_5->unk10[0];
                            if (var_s0->msg != NULL) {
                                var_v0_5 = FIELD(var_s0->msg, u8, 2);
                            } else {
                                var_v0_5 = 0;
                            }
                            var_s0->flags |= ((var_v0_5 & 0xFF & 1) << 7) & 0xFF;
                            if (var_s0->slot == temp_s1->unkC7C) {
                                FIELD(((u8 *)(u8 *)mp + temp_a2), s16, 0x304C) = (s16)temp_s1->unkC7C;
                            }
                        }
                    }
                    var_s3_2 += 1;
                    var_s0 = (MenuItem *)((u8 *)var_s0 + 0x98);
                }
            } else {
                goto block_40;
            }
        } else {
            var_v0_2 = (u8 *)(u8 *)mp + temp_a2;
block_40:
            var_s3_3 = 0;
            FIELD(&D_0023BFBC[var_s2], s8, 0x3109) = 4;
            while (var_s3_3 < (s32)FIELD(&D_0023BFBC[var_s2], u8, 0x3109)) {
                var_s0->flags = temp_s1->unkC84[var_s3_3] != 0;
                if (var_s0->flags == 0) {
                    memset(var_s0, 0, 0x98);
                } else {
                    var_s0->slot = temp_s1->unkC84[var_s3_3];
                    func_006ADE30(&D_003967D0[var_s0->slot], var_s0);
                    temp_v0_7 = func_00583E30(var_s0->slot);
                    if (temp_v0_7 == NULL) {
                        var_s0->flags = 0;
                    } else {
                        var_s0->iflags = temp_v0_7->flags;
                        var_s0->unk4F = temp_v0_7->unkC;
                        var_s0->unk4E = temp_v0_7->unk10[0];
                        if (var_s0->msg != NULL) {
                            var_v0_6 = FIELD(var_s0->msg, u8, 2);
                        } else {
                            var_v0_6 = 0;
                        }
                        var_s0->flags |= ((var_v0_6 & 0xFF & 1) << 7) & 0xFF;
                        if (var_s0->slot == temp_s1->unkC7C) {
                            FIELD(var_v0_2, s16, 0x304C) = (s16)temp_s1->unkC7C;
                        }
                    }
                }
                var_s3_3 += 1;
                var_s0 = (MenuItem *)((u8 *)var_s0 + 0x98);
            }
        }
    }
    func_006AD550(temp_s1);
}


void func_006ACD70(u16 id, u8 player) {
    u8 frame[0xA0];
    s32 temp_v0;

    s8 *temp_s0;

    if (((player & 0xFF) == D_0048BF60.unk1D) && (D_00720BE5 != 0x10)) {
        D_00720790[0] = 0;
        temp_s0 = func_006ACBC0(id);
        strcpy((char *)(frame + 0x60), F2_func_001C1710(0x1B));
        F2_func_006BC7B0((frame + 0x60), (s8 *)(frame + 0x20), (s8 *) F2_D_00755088);
        sprintf((char *)D_00720790, (const char *)F2_D_00755090, (frame + 0x60), temp_s0, (frame + 0x20));
        temp_v0 = 0x280 - (F2_func_001B6350(D_00720790) * 0xA);
        func_001B3720(7, ((temp_v0 < 0) ? (s32)(temp_v0 + 1) >> 1 : temp_v0 >> 1), 0x17C, 0x5A, 0x14, D_00720790);
    }
}


s8 *func_006AB9D0(s32 id) {
    s8 *temp_v0;

    temp_v0 = func_001C02F0(id);
    if (temp_v0 == NULL) {
        F2_D_00766DE0 = 0;
    } else {
        strcpy((char *)&F2_D_00766DE0, (const char *)temp_v0);
    }
    return (s8 *) &F2_D_00766DE0;
}


s8 *func_006ABA20(s32 id) {
    s8 *temp_v0;

    temp_v0 = (s8 *)F2_func_001C1B70(id);
    if (temp_v0 == NULL) {
        F2_D_00766CF0 = 0;
    } else {
        strcpy((char *)&F2_D_00766CF0, (const char *)temp_v0);
    }
    return (s8 *) &F2_D_00766CF0;
}


void func_006A5680(Thing *t) {
    u8 frame[0x40];
    DrawObjFull *temp_a0_2;
    DrawObjFull *temp_s1;
    Shot *temp_v0;
    Shot *temp_v0_2;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        FIELD((frame + 0x30), s64, 0) = (s64)FIELD(&D_006FE4C8, s64, 0);
        FIELD(frame, Vec3, 0x30).z = D_006FE4C8.z;
        func_003404F0((f32 *)(frame + 0x30), (const f32 *)(frame + 0x30), (const f32 *)((Vec3 *) t->pos));
        func_005ADA40((f32 *)(frame + 0x30), 1, 2.0f);
        func_00680260((f32 *)(frame + 0x30));
        if ((s32)t->unkBAC[1] > 0) {
            temp_s1 = func_00605D80(t);
            temp_a0_2 = temp_s1;
            t->parts[0x21] &= 0xFE;
            temp_v0 = F2_func_005521C0((u8 *) temp_a0_2, (u8 *) t->mtx, (u8 *) t->pos, 0xA);
            if (temp_v0 != NULL) {
                temp_v0->unkC = 5;
            } else {
                func_005A9960(t, (s32)t->unkBAC[1], 1);
            }
            temp_v0_2 = F2_func_005521C0((u8 *) temp_s1, (u8 *) t->mtx, (u8 *) t->pos, 0xB);
            if (temp_v0_2 != NULL) {
                temp_v0_2->unkC = 5;
            }
            t->unkE = (s16)FIELD((D_006E0751 + (t->unkBAC[1] << 5)), u8, 0);
            if (D_00306590.unkC != 0) {
                t->unkE = (s16)((t->unkE < 0) ? (s32)(t->unkE + 1) >> 1 : t->unkE >> 1);
            }
        } else {
            t->unkE = 0;
        }
        if ((t->unkBAC[9] != 0) && !(D_0048AD90[(s32)t->unkBAC[9] >> 5] & (1 << (t->unkBAC[9] & 0x1F)))) {
            func_005403E0((s32)t->unkBAC[9], 1);
        }
        break;
    case 1:
        t->unkE--;
        if (t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[0x21] |= 1;
        }
        break;
    }
}


void func_006A4F80(Thing *t) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;

    s32 temp_a4;

    t->shadow = 0;
    t->unk32 = 0xFF;
    func_0018F7C0(t->mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0018FA30(t->pos[0], t->pos[1], t->pos[2], t->mtx);
    t->unkC94 |= 0x170F;
    t->prevPos[0] = t->pos[0];
    t->prevPos[1] = t->pos[1];
    t->prevPos[2] = t->pos[2];
    t->prevRot[0] = t->rot[0];
    t->prevRot[1] = t->rot[1];
    t->prevRot[2] = t->rot[2];
    t->prevRot[3] = t->unk96;
    t->unk551 = 0;
    t->unk552 = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if ((s32)t->unk4 >= 4) {
        t->unk4 = 4;
    }
    temp_a4 = t->unk4 * 4;
    t->unkBAC[0] = FIELD((F2_D_0073F2D0 + temp_a4), u8, 0);
    temp_a3 = t->unk4 * 4;
    t->unkBAC[1] = FIELD((F2_D_0073F2D1 + temp_a3), u8, 0);
    temp_a2 = t->unk4 * 4;
    t->unkBAC[2] = FIELD((F2_D_0073F2D2 + temp_a2), u8, 0);
    temp_a1 = t->unk4 * 4;
    t->unkBAC[3] = FIELD((F2_D_0073F2D3 + temp_a1), u8, 0);
    ((s16 (*)(Thing *, s32, s32, s32, s32)) F2_D_0073F170[t->unk4])(t, temp_a1, temp_a2, temp_a3, temp_a4);
    t->unk1A8 = D_0023B1A0[t->unkBAC[3]];
    t->unk1D8 = D_006FE498[t->unkBAC[2]];
    if (t->hp <= 0) {
        t->act[0] = 3;
        t->act[3] = 0;
        t->act[2] = 0;
    } else {
        t->act[0] = 1;
        t->act[3] = 0;
        t->act[2] = 0;
    }
    t->act[1] = 0;
}


void func_006B6CA0(ItemObj *o, MenuItem *e, s32 roomItem) {
    u8 frame[0xB0];
    f32 temp_f0;
    f32 temp_f21;
    s32 temp_s0;
    s32 temp_s1;

    u16 temp_s2;

    temp_s2 = e->id;
    temp_f21 = func_005849B0(temp_s2);
    temp_s1 = func_00584A80(temp_s2) & 0xFFFF;
    temp_s0 = func_00584B10(temp_s2) & 0xFFFF;
    temp_f0 = func_00584BA0(temp_s2);
    o->active = 1;
    o->unk1 = 1;
    o->unk2 = 8;
    o->id = temp_s2;
    o->unk4 = (u8)roomItem;
    o->draw = NULL;
    o->unk238 = 0xFF;
    o->unk218 = 0.0f;
    func_0018F7C0(o->mat);
    o->flags = 0;
    o->model = F2_func_00345610((u8 *) o, (s16)((s64)temp_s2));
    func_0018F930(temp_f21, o->mat);
    func_00190570((D_00239D30 * (f32)(temp_s1 & 0xFFFF)) / 65536.0f, 0.0f, (D_00239D30 * (f32)(temp_s0 & 0xFFFF)) / 65536.0f, o->mat);
    func_0018F7C0((f32 *)(frame + 0x70));
    func_0018FB70((D_00239D30 * (f32)FIELD(D_0023BFBC, u16, 6)) / 65536.0f, (f32 *)(frame + 0x70));
    func_00190DB0(o->mat, (const f32 *)(frame + 0x70));
    o->pos[0] = D_00239D3C;
    o->pos[1] = -27.0f + temp_f0;
    o->pos[2] = -100.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
}


void func_006BB1C0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    ((s16 (*)(Thing *)) F2_D_0024A270[t->act[2]])(t);
}


void func_006BC030(void) {
    u8 frame[0x80];
    DrawObjFull *temp_s0;
    DrawObjFull *temp_s1;
    s32 var_s1;
    s64 var_s0;
    u16 temp_a2;
    u8 var_v0;

    u8 *temp_s2;

    memset(D_00724230, 0, D_0023BD94 * 0xC);
    var_s1 = 0;
    while (var_s1 < D_0023BD94) {
        temp_s0 = FIELD((D_00386650 + (var_s1 * 8)), DrawObjFull *, 4);
        switch (temp_s0->type) {
        case 0:
            temp_s0->unkC53[0] = 0;
        case 1:
            var_v0 = 0x50;
            if (temp_s0->unkBD0 != 0) {
            } else if (temp_s0->act[0] == 5) {
                var_v0 = 0x3C;
            } else {
                var_v0 = func_006BC9D0(temp_s0);
            }
            temp_s0->unk199 = (s8)var_v0;
            break;
        }
        var_s1 += 1;
    }
    var_s0 = 0;
    while (var_s0 < D_0023BD94) {
        temp_s2 = D_00386650 + (var_s0 * 8);
        temp_s1 = FIELD(temp_s2, DrawObjFull *, 4);
        if ((temp_s1->unk1A8 != NULL) && (FIELD(temp_s1->unk1A8, s16, 2) > 0)) {
            func_006BCCC0(temp_s1, (frame + 0x40), (s16)(s16)var_s0);
            func_006BE2F0(temp_s1, (frame + 0x40));
            temp_a2 = FIELD(temp_s2, u16, 0);
            if (temp_a2 != 0) {
                func_006BC150(temp_s1, (frame + 0x40), temp_a2, (s8)(s8)var_s0);
            }
        }
        var_s0 += 1;
    }
    func_006BE5C0();
    func_005A9CA0();
}


void func_006BC600(s8 ki, s8 kj, f32 *push) {
    Vec3 v;
    f32 *temp_a1;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f0;
    s64 temp_s0;
    s64 temp_s1;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_a3;
    u8 temp_a0;
    u8 temp_a2;
    u8 temp_v1;
    u8 *temp_s2;

    u8 *temp_s3;

    temp_s1 = (s8)((s64)ki);
    temp_s0 = (s8)((s64)kj);
    temp_s3 = FIELD((D_00386654 + (temp_s1 * 8)), u8 *, 0);
    temp_s2 = FIELD((D_00386654 + (temp_s0 * 8)), u8 *, 0);
    if (func_001AF510() == 1) {
        temp_a2 = FIELD(temp_s3, u8, 0x1E1);
        if ((s32)temp_a2 < (s16)((D_00306590.unkC == 0) ? 0x78 : 0x3C)) {
            FIELD(temp_s3, u8, 0x1E1) = (u8)(temp_a2 + 1);
            FIELD(temp_s2, u8, 0x1E1) += 1;
            goto block_4;
        }
        if (func_001AF4D0() != 0) {
            goto block_4;
        }
    } else {
block_4:
        temp_a0 = FIELD(temp_s2, u8, 0x199);
        temp_v1 = FIELD(temp_s3, u8, 0x199);
        if ((s32)temp_v1 < (s32)temp_a0) {
            temp_a0_2 = D_00724230[temp_s1];
            var_v1 = (f32 *)((u8 *)D_00724238 + (temp_s1 * 0xC));
            FIELD(temp_s3, f32, 0x38) += FIELD(push, f32, 0);
            FIELD(temp_s3, f32, 0x40) += FIELD(push, f32, 8);
            FIELD(temp_a0_2, f32, 0) = (f32)(FIELD(temp_a0_2, f32, 0) + FIELD(push, f32, 0));
            var_f0 = *var_v1 + FIELD(push, f32, 8);
            goto block_17;
        }
        if ((s32)temp_a0 < (s32)temp_v1) {
            temp_a0_3 = D_00724230[temp_s0];
            var_v1 = (f32 *)((u8 *)D_00724238 + (temp_s0 * 0xC));
            FIELD(temp_s2, f32, 0x38) -= FIELD(push, f32, 0);
            FIELD(temp_s2, f32, 0x40) -= FIELD(push, f32, 8);
            FIELD(temp_a0_3, f32, 0) = (f32)(FIELD(temp_a0_3, f32, 0) - FIELD(push, f32, 0));
            var_f0 = *var_v1 - FIELD(push, f32, 8);
            goto block_17;
        }
        temp_f20 = func_001916E0((const f32 *)((u8 *)temp_s3 + 0x38), (const f32 *)((u8 *)temp_s3 + 0x44));
        temp_f0 = func_001916E0((const f32 *)((u8 *)temp_s2 + 0x38), (const f32 *)((u8 *)temp_s2 + 0x44));
        if (((temp_f20 == 0.0f) && (temp_f0 == 0.0f)) || ((temp_f20 != 0.0f) && (temp_f0 != 0.0f))) {
            func_003405D0(0.5f, &v.x, push);
            temp_a3 = D_00724230[temp_s1];
            temp_a1 = (f32 *)((u8 *)D_00724238 + (temp_s1 * 0xC));
            temp_a0_4 = D_00724230[temp_s0];
            var_v1 = (f32 *)((u8 *)D_00724238 + (temp_s0 * 0xC));
            FIELD(temp_s3, f32, 0x38) += v.x;
            FIELD(temp_s3, f32, 0x40) += v.z;
            FIELD(temp_a3, f32, 0) = (f32)(FIELD(temp_a3, f32, 0) + v.x);
            *temp_a1 += v.z;
            FIELD(temp_s2, f32, 0x38) -= v.x;
            FIELD(temp_s2, f32, 0x40) -= v.z;
            FIELD(temp_a0_4, f32, 0) = (f32)(FIELD(temp_a0_4, f32, 0) - v.x);
            var_f0 = *var_v1 - v.z;
            goto block_17;
        }
        if (temp_f20 == 0.0f) {
            temp_a0_5 = D_00724230[temp_s0];
            var_v1 = (f32 *)((u8 *)D_00724238 + (temp_s0 * 0xC));
            FIELD(temp_s2, f32, 0x38) -= FIELD(push, f32, 0);
            FIELD(temp_s2, f32, 0x40) -= FIELD(push, f32, 8);
            FIELD(temp_a0_5, f32, 0) = (f32)(FIELD(temp_a0_5, f32, 0) - FIELD(push, f32, 0));
            var_f0 = *var_v1 - FIELD(push, f32, 8);
            goto block_17;
        }
        if (temp_f0 == 0.0f) {
            temp_a0_6 = D_00724230[temp_s1];
            var_v1 = (f32 *)((u8 *)D_00724238 + (temp_s1 * 0xC));
            FIELD(temp_s3, f32, 0x38) += FIELD(push, f32, 0);
            FIELD(temp_s3, f32, 0x40) += FIELD(push, f32, 8);
            FIELD(temp_a0_6, f32, 0) = (f32)(FIELD(temp_a0_6, f32, 0) + FIELD(push, f32, 0));
            var_f0 = *var_v1 + FIELD(push, f32, 8);
block_17:
            *var_v1 = var_f0;
        }
    }
}


void func_006BEE80(Thing *t) {
    ((s16 (*)(Thing *)) F2_D_0024A2A0[t->act[1]])(t);
}

#endif

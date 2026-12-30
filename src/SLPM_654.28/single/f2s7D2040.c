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
#include "relation.h"
#include "sgl.h"
#include "thing.h"
#include "zone.h"

ItemInfo *func_00583E30(u8 i);
ItemObj *func_005813A0(u8 i);
ItemSlot *func_00562630(s16 place);
SglLink *func_00829350(s32 room, s32 variant, s32 place);
SglLink *func_008293C0(DrawObjFull *obj, s32 room, s32 variant, s32 place);
Zone *F2_func_007E37F0(f32 *arg0);
Zone *func_00829FA0(DrawObjFull *obj, Zone **zones, s32 n, s32 sw);
Zone *func_0082A030(DrawObjFull *obj, s32 n);
char *func_00837FF0(s32 scen, s32 n);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern Thing D_003FFCA0[50];
extern Zone *D_0084E0A0[];
extern f32 D_006E6EE4[];
extern f32 F2_D_00249154;
extern f32 F2_D_00249238;
extern f32 F2_D_0024925C;
extern f32 F2_D_002492A4;
extern f32 F2_D_0024AB40;
extern f32 F2_D_0024AB58;
extern f32 F2_D_0024AB5C;
extern s16 *D_006E3850[4];
extern s16 D_003967F4[][0x1E];
extern s16 D_0083A1F0[];
extern s16 F2_D_0024AB44;
extern s16 F2_D_007EEE42;
extern s32 D_0023C264;
extern s32 D_0023C268;
extern s32 D_00839490[];
extern s32 D_0083A1D0[];
extern s32 D_0084E2A4;
extern s32 D_0084E2A8;
extern s32 D_0084E2AC;
extern s32 D_0084E2B8[];
extern s32 D_0084E2BC[];
extern s32 D_008534C0[];
extern s32 F2_D_0024AB30;
extern s32 F2_D_0024AB34;
extern s32 F2_D_0024AB3C;
extern s32 F2_D_007EE7F0;
extern s32 F2_D_007EE7F4;
extern s32 F2_D_007EE7F8;
extern s32 F2_D_007EE7FC;
extern s8 D_0023B978[];
extern s8 D_0023B980[8];
extern s8 D_00838D60[][4];
extern s8 F2_D_007F1EB6[];
extern s8 F2_D_007F1EB9[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u16 D_003967D6[][0x1E];
extern u16 F2_D_0038AE28;
extern u16 F2_D_007F1310[];
extern u32 D_0023BE14;
extern u32 D_006E6C70[];
extern u32 F2_D_0038ADD4[];
extern u8 D_00386114[];
extern u8 D_00389650[];
extern u8 D_003967F8[][0x3C];
extern u8 D_00477EB0[];
extern u8 D_00478F90[];
extern u8 D_0048AEA9[];
extern u8 D_006E5940[];
extern u8 D_006E594B[];
extern u8 D_008391A0[];
extern u8 D_00839AB0[];
extern u8 D_00839D20[][5];
extern u8 D_0083A1B0[];
extern u8 D_0083A1B1[];
extern u8 D_0083A200[];
extern u8 D_0083A210[];
extern u8 D_0083A228[];
extern u8 D_0083A238[];
extern u8 D_0083A258[];
extern u8 D_0083A270[];
extern u8 D_0083A290[];
extern u8 D_0083ABB8[];
extern u8 F2_D_0024AB38[];
extern u8 F2_D_0024AB46;
extern u8 F2_D_0024AB60[];
extern u8 F2_D_0038AE14;
extern u8 F2_D_0038AE15;
extern u8 F2_D_0038AE25[];
extern u8 F2_D_0038AE26[];
extern u8 F2_D_0038AE27[];
extern u8 F2_D_007EE830[];
extern u8 F2_D_007EE940[];
extern u8 F2_D_007EEAC0[];
extern u8 F2_D_007EEACC[];
extern u8 F2_D_007EEAD8[];
extern u8 F2_D_007EEB1C[];
extern u8 F2_D_007EEB28[];
extern u8 F2_D_007EEB50[];
extern u8 F2_D_007EEB80[];
extern u8 F2_D_007EEBB0[];
extern u8 F2_D_007EEBC8[];
extern u8 F2_D_007EEC10[];
extern u8 F2_D_007EEE20[];
extern u8 F2_D_007EEE2C[];
extern u8 F2_D_007EEE40[];
extern u8 F2_D_007EFF88[];
extern u8 F2_D_007EFFE0[];
extern u8 F2_D_007F0000[];
extern u8 F2_D_007F1320[];
extern u8 F2_D_007F1370[];
extern u8 F2_D_007F15E0[];
extern u8 F2_D_007F1640[];
extern u8 F2_D_007F1641[];
extern u8 F2_D_007F1E70[];
extern u8 F2_D_007F1EB0[];
extern u8 F2_D_007F23C0[];
extern u8 F2_D_007F2650[];
extern u8 F2_D_007F2680[];
extern u8 F2_D_007F26B0[];
extern u8 F2_D_007F26D8[];
extern u8 F2_D_007F26E0[];
extern u8 F2_D_007F26E8[];
extern u8 F2_D_007F26F0[];
extern u8 F2_D_007F2708[];
extern u8 F2_D_007F2710[];
extern u8 F2_D_007F2720[];
extern u8 F2_D_007F2728[];
extern u8 F2_D_007F2738[];
extern u8 F2_D_007F2740[];
extern u8 F2_D_007F2750[];
extern u8 F2_D_007F2788[];
extern u8 F2_D_007F2798[];
extern u8 F2_D_008055E0[];
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191950(u32 a);
f32 func_00191A70(f32 x);
f32 func_00636540(void);
s16 func_00346C50(const f32 *a, const f32 *b);
s16 func_00583880(u8 a, u8 b);
s16 func_00584910(u8 i);
s16 func_005C1240(DrawObjFull *o);
s16 func_008363A0(DrawObjFull *obj, u8 slot);
s32 *func_00826020(void);
s32 *func_00826370(s32 i);
s32 F2_func_001B6150(char *s);
s32 F2_func_0063D680(DrawObjFull *arg0);
s32 F2_func_006BA8B0(void);
s32 F2_func_007D4240(void);
s32 F2_func_007D5ED0(void);
s32 F2_func_007D70C0(f32 *arg0, s32 arg1, s32 arg2);
s32 F2_func_007E0BC0(DrawObjFull *arg0);
s32 F2_func_007E3A20(u8 *arg0);
s32 F2_func_007E4960(DrawObjFull *arg0, u8 arg1, u8 *arg2, u8 *arg3);
s32 F2_func_007E4B20(u8 *arg1, s32 a1);
s32 F2_func_007E8870(u8 *arg0, u8 *arg1, s32 arg2);
s32 F2_func_007E8930(s32 arg1, s32 a1);
s32 F2_func_007E8AD0(DrawObjFull *arg0, s32 arg1);
s32 F2_func_007E8BA0(u8 *arg0, s32 arg1, u8 *arg2);
s32 F2_func_007E9040(DrawObjFull *arg0, u8 arg1, s64 arg2);
s32 F2_func_007EA580(u8 *arg0, u8 *arg1, s32 arg2);
s32 F2_func_007EC750(DrawObjFull *arg0);
s32 F2_func_007EC8F0(DrawObjFull *arg0);
s32 F2_func_007ECFC0(DrawObjFull *arg0);
s32 F2_func_007EDB70(DrawObjFull *arg0);
s32 func_00193920(void *l);
s32 func_001AECB0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001B87F0(s32 n, s32 bgm, s32 c);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001D04D0(s32 id);
s32 func_0034B080(s32 x);
s32 func_00549860();
s32 func_00551C20();
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s32 func_005C1C50(DrawObjFull *o);
s32 func_005C1CD0(DrawObjFull *o, s32 item);
s32 func_005C6170(s32 i);
s32 func_005C6240(s32 i);
s32 func_00637740(DrawObjFull *o, u8 item);
s32 func_00637AF0(DrawObjFull *o);
s32 func_00823780(DrawObjFull *obj);
s32 func_00823980(DrawObjFull *obj, s32 mask);
s32 func_00823B90(DrawObjFull *obj);
s32 func_00823C70(DrawObjFull *obj, DrawObjFull *player);
s32 func_00824230(DrawObjFull *obj);
s32 func_00824C10(DrawObjFull *obj);
s32 func_00824FA0(DrawObjFull *obj);
s32 func_00826000(void);
s32 func_008260C0(void);
s32 func_008261E0(s32 i);
s32 func_00826280(s32 i);
s32 func_008267D0(DrawObjFull *obj, s32 room, s32 variant, s32 place);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
s32 func_00826BD0(DrawObjFull *obj);
s32 func_00826EB0(DrawObjFull *obj);
s32 func_008270C0(f32 r, f32 *pos, f32 *to);
s32 func_00827100(s32 id);
s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *skip);
s32 func_008279A0(DrawObjFull *obj, s32 room, s32 variant, s32 place, u16 *found, s8 *na, s8 *nb, void *pa, void *pb, u8 *skip, s32 back, s32 quick);
s32 func_00829550(DrawObjFull *obj, s32 room, s32 place);
s32 func_00829600(DrawObjFull *obj);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *obj, s32 go);
s32 func_00829B70(DrawObjFull *obj, Zone **a);
s32 func_0082A1C0(DrawObjFull *obj);
s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit);
s32 func_0082B870(DrawObjFull *obj, s32 sw);
s32 func_0082E420(DrawObjFull *obj);
s32 func_0082E530(DrawObjFull *obj);
s32 func_0082E630(DrawObjFull *obj);
s32 func_0082E720(DrawObjFull *obj);
s32 func_0082E850(DrawObjFull *obj);
s32 func_0082E980(DrawObjFull *obj);
s32 func_0082EA90(DrawObjFull *obj);
s32 func_0082EBC0(DrawObjFull *obj);
s32 func_0082EEB0(DrawObjFull *obj);
s32 func_0082F210(DrawObjFull *obj);
s32 func_0082F310(DrawObjFull *obj);
s32 func_0082F410(DrawObjFull *obj);
s32 func_0082F510(DrawObjFull *obj);
s32 func_0082F7E0(DrawObjFull *obj);
s32 func_0082FAB0(DrawObjFull *obj);
s32 func_0082FBC0(DrawObjFull *obj);
s32 func_00830030(DrawObjFull *arg0);
s32 func_008300F0(DrawObjFull *arg0, s32 arg1);
s32 func_008305B0(DrawObjFull *arg0);
s32 func_00830980(DrawObjFull *arg0);
s32 func_00830A10(DrawObjFull *arg0);
s32 func_00830AA0(DrawObjFull *arg0);
s32 func_00831760(DrawObjFull *obj, u32 what);
s32 func_00831C70(DrawObjFull *obj, s32 n);
s32 func_00831C80(DrawObjFull *obj, s32 n);
s32 func_00831CA0(DrawObjFull *obj, s32 n);
s32 func_00831F70(DrawObjFull *obj, s32 behind);
s32 func_00832130(DrawObjFull *obj);
s32 func_00832280(DrawObjFull *obj, s32 through);
s32 func_00832370(DrawObjFull *obj);
s32 func_00832510(DrawObjFull *obj);
s32 func_008327C0(DrawObjFull *obj, s32 where);
s32 func_00832A30(DrawObjFull *obj);
s32 func_00832A70(DrawObjFull *obj);
s32 func_00832B20(DrawObjFull *obj, s32 a);
s32 func_00832C20(DrawObjFull *obj, s32 room, s32 variant, s32 place, u8 *found, s8 *na, s8 *nb, Vec3 *pa, Vec3 *pb, u8 *skip, s32 back, s32 quick);
s32 func_00832FE0(DrawObjFull *obj);
s32 func_00833130(DrawObjFull *obj);
s32 func_008340C0(DrawObjFull *obj, u8 item, u8 at, s8 how);
s32 func_008341F0(DrawObjFull *obj, u8 item, u8 at);
s32 func_008344E0(DrawObjFull *obj, u8 item, u8 at);
s32 func_00834630(DrawObjFull *obj, u8 item, u8 at);
s32 func_00834E60(DrawObjFull *obj, u8 a, u8 b);
s32 func_00835300(DrawObjFull *obj, u8 *item);
s32 func_008356E0(DrawObjFull *obj, u8 *item);
s32 func_008359A0(DrawObjFull *obj, u8 *item, u8 *at);
s32 func_00835BD0(DrawObjFull *obj, u8 item);
s32 sprintf(char *s, const char *f, ...);
s64 F2_func_007E74C0(DrawObjFull *arg0, u8 arg1, u8 *arg2);
s64 F2_func_007E85E0(DrawObjFull *arg0, s32 arg1, s32 arg2);
s64 F2_func_007E8790(DrawObjFull *arg0, s32 arg1, s32 arg2);
s8 *func_001C02F0(s32 arg0);
s8 func_0034CF90(void);
s8 func_00581230(u8 i, u16 who);
s8 func_005816C0(u8 ia, u8 ib);
s8 func_005818B0(u8 ia, u8 ib);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_00583140(u8 a, u8 b, s16 n);
s8 func_00584800(u8 i);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s8 func_00825B80(DrawObjFull *obj, f32 *pos, s32 mode);
s8 func_00827180(f32 *pos, s32 id, s32 a2);
s8 func_008271A0(f32 *pos, s8 who, s32 room, s32 flags);
s8 func_00832580(DrawObjFull *obj, f32 *pos, s32 near);
s8 func_00833250(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at);
s8 func_008333F0(DrawObjFull *obj, u8 item, u8 *out);
s8 func_00833740(DrawObjFull *obj, s32 item, u8 *out);
s8 func_00833C90(DrawObjFull *obj, u8 item);
s8 func_00835B00(DrawObjFull *obj);
s8 func_00835C50(DrawObjFull *obj, DrawObjFull *player, u8 *item, u16 id);
s8 func_00835DE0(DrawObjFull *obj, s32 n);
s8 func_008366A0(DrawObjFull *obj, u8 *items, s32 n);
u16 func_00340140(const f32 *a, const f32 *b);
u16 func_008386B0(u16 id);
u32 strlen(const char *s);
u8 *func_00826040(void);
u8 *func_00826080(void);
u8 *func_00826210(s32 i);
u8 *func_00826240(s32 i);
u8 *func_008262D0(s32 i);
u8 *func_00826320(s32 i);
u8 *func_00829480(s32 n);
u8 F2_func_007E6EF0(DrawObjFull *arg0);
u8 F2_func_007E7060(DrawObjFull *arg0, s32 arg1, s32 arg2);
u8 F2_func_007EE0E0(DrawObjFull *arg0, u8 *arg1);
u8 func_0034D570(void);
u8 func_005C14C0(DrawObjFull *o, u16 id);
u8 func_005C1570(DrawObjFull *obj, u8 slot);
u8 func_00825D10(s32 scenario, u8 room, u8 variant, u8 level);
u8 func_00829320(s32 from, s32 to);
u8 func_008360C0(DrawObjFull *obj, u16 id);
u8 func_00836150(DrawObjFull *obj, u8 slot);
u8 func_00836490(DrawObjFull *obj, u8 w);
void *func_001CFE20(s32 id, u32 addr);
void *func_008260E0(s32 i);
void *func_00826130(s32 a, s32 b);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_0034F0B0(s32 arg0);
void F2_func_007D40A0(void);
void F2_func_007D4190(void);
void F2_func_007D4890(void);
void F2_func_007D4900(void);
void F2_func_007D50F0(void);
void F2_func_007DA860(DrawObjFull *arg0);
void F2_func_007DB970(DrawObjFull *arg0);
void F2_func_007E55A0(DrawObjFull *arg0);
void F2_func_007E5A60(DrawObjFull *arg0);
void F2_func_007E9290(DrawObjFull *arg0);
void F2_func_007E94E0(DrawObjFull *arg0, s32 arg1);
void F2_func_007E9620(void);
void F2_func_007E97D0(u8 *arg0, u8 arg1, u32 arg5, s32 a3, s32 a4, s32 a5);
void F2_func_007E98E0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void F2_func_007E99D0(DrawObjFull *arg0);
void F2_func_007E9AD0(DrawObjFull *arg0);
void F2_func_007EDED0(u8 *arg0, s32 arg1);
void func_00191590(f32 *v, f32 angle);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001AE810(u16 *src, u16 *dst);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC40(s32 arg0);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6EF0(s32 id);
void func_001D0300(s32 first, s32 n);
void func_001D0440(s32 base);
void func_001D6CF0(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_005810E0(u8 i, u8 who);
void func_00581560(u8 i);
void func_005815C0(u8 i);
void func_005C15E0(DrawObjFull *p);
void func_005C1A60(DrawObjFull *o, u8 slot);
void func_005C1AC0(DrawObjFull *p, u8 slot);
void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00635950(DrawObjFull *o);
void func_00637240(DrawObjFull *o, s32 a);
void func_006391E0(DrawObjFull *p);
void func_0064F690(u8 type, s16 id);
void func_006AB120(void);
void func_006AB4E0(s32 which);
void func_006B9420(void);
void func_006C6170(DrawObjFull *o, u16 room, u8 id, u8 how);
void func_006CCD20(void);
void func_006CCDA0(DrawObjFull *o);
void func_006CCDE0(s32 room);
void func_00820040(void);
void func_00823090(DrawObjFull *obj, u32 what);
void func_008232F0(DrawObjFull *obj);
void func_00823340(DrawObjFull *obj, u16 v);
void func_00823390(DrawObjFull *obj);
void func_00825DB0(DrawObjFull *obj, s8 v);
void func_00825DF0(void);
void func_00825E30(s32 mode);
void func_00826420(s32 a, s32 b, s32 c);
void func_00827130(f32 *out, s32 id, s32 place);
void func_008294A0(s32 n);
void func_0082A690(DrawObjFull *obj, u16 v);
void func_0082A6A0(DrawObjFull *obj, u16 v);
void func_0082A6D0(DrawObjFull *obj);
void func_0082A830(DrawObjFull *obj);
void func_0082A8F0(DrawObjFull *obj);
void func_0082AE00(DrawObjFull *arg0);
void func_0082B070(DrawObjFull *arg0);
void func_0082B3D0(DrawObjFull *obj);
void func_0082B710(DrawObjFull *obj);
void func_0082BB30(DrawObjFull *obj, s32 how);
void func_0082BE00(DrawObjFull *obj);
void func_0082BE60(DrawObjFull *obj);
void func_0082C2D0(DrawObjFull *obj);
void func_0082C330(DrawObjFull *obj);
void func_0082C4B0(DrawObjFull *obj, u16 room, s32 to);
void func_0082C640(DrawObjFull *obj);
void func_0082CB80(DrawObjFull *arg0);
void func_0082CD50(DrawObjFull *arg0);
void func_0082CEC0(DrawObjFull *arg0);
void func_0082DA40(DrawObjFull *arg0);
void func_0082DBA0(DrawObjFull *arg0);
void func_0082DFB0(DrawObjFull *arg0);
void func_0082E120(DrawObjFull *arg0);
void func_0082E290(DrawObjFull *arg0);
void func_00833190(DrawObjFull *obj);
void func_00834780(DrawObjFull *obj);
void func_008347C0(DrawObjFull *obj);
void func_00834800(DrawObjFull *obj);
void func_00834F00(DrawObjFull *obj);
void func_00835180(DrawObjFull *obj);
void func_008358D0(DrawObjFull *obj, u8 item);
void func_00838070(void);
void func_00838260(void *p, s32 n, u32 color, s32 add);
void func_00838710(void);

void F2_func_007D40A0(void) {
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
    strcpy((char *)(frame + 0x70), (const char *)F2_D_007F2650);
    if (func_001CFBB0((const char *)(frame + 0x70), (u8 *) temp_s3, 1, 0) != 0) {
        var_s1 = (s32 *)(temp_s3 + 8);
        temp_s0 = FIELD(temp_s3, s32, 4);
        var_s4 = 0;
        var_s5 = (s32 *)(D_0023C268 + 0xC);
        while (var_s4 < temp_s0) {
            temp_a0 = (u16 *)(temp_s3 + *var_s1);
            var_s1 = (s32 *)((u8 *)var_s1 + 8);
            func_001AE810(temp_a0, temp_s2);
            func_001CFE20(var_s4 + 0x2600, (u32)temp_s2);
            *var_s5 = func_001D04D0(var_s4 + 0x2600);
            var_s4 += 1;
            var_s5 = (s32 *)((u8 *)var_s5 + 4);
        }
        func_006AB120();
        func_006AB4E0(-1);
    }
}


void F2_func_007D4190(void) {
    D_0023C268 = (s32)D_00306590.script;
    memset((u8 *) D_0023C268, 0, 0x320);
    FIELD(D_0023C268, u8 *, 0x4C) = (u8 *) D_00306590.unk6C;
    FIELD(D_0023C268, u8 *, 0xB4) = &FIELD(D_0023C268, u8 *, 0x4C)[func_001CFBB0((const char *)F2_D_007F2680, FIELD(D_0023C268, u8 *, 0x4C), 1, 0)];
    func_001CFBB0((const char *)F2_D_007F26B0, FIELD(D_0023C268, u8 *, 0xB4), 1, 0);
    func_001D6CF0();
    F2_func_007D40A0();
    FIELD(D_0023C268, s32, 0x90) = F2_func_006BA8B0();
    F2_func_0034F0B0(1);
}


s32 F2_func_007D4240(void) {
    s16 temp_v0_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_a4;
    s32 var_v0;
    s32 var_v1;
    u8 temp_a0_3;

    u8 temp_a1_4;

    FIELD(D_0023C268, u16, 8) = (u16)D_003063E0.pressed;
    FIELD(D_0023C268, u16, 0xA) = (u16)D_003063F8.pressed;
    switch (FIELD(D_0023C268, u8, 0)) {
    case 0:
        var_v0 = func_0034B080((s32)D_00306590.unk1A);
        if (var_v0 == -1) {
            var_v0 = 0;
        }
        var_v1 = 0;
        var_a3 = 0;
        FIELD(D_0023C268, s32, 0x1CC) = var_v0;
        do {
            temp_a1 = var_a3 * 4;
            var_a3 += 1;
            FIELD((D_0023C268 + temp_a1), s32, 0xC0) = -1;
        } while (var_a3 < 0x40);
        var_a4 = 0;
        var_a0 = 0 >> 5;
        do {
            if (FIELD((D_00389650 + (var_a0 * 4)), s32, 0x48) & (1 << (var_a4 & 0x1F))) {
                temp_a0 = var_v1 * 4;
                var_v1 += 1;
                FIELD((D_0023C268 + temp_a0), s32, 0xC0) = var_a4;
            }
            var_a4 += 1;
            var_a0 = var_a4 >> 5;
        } while (var_a4 < 0x40);
        FIELD(D_0023C268, s32, 0xB8) = var_v1;
        FIELD(D_0023C268, s32, 0xBC) = 0;
        FIELD(D_0023C268, s32, 0x1C0) = (s32)((s32)D_0048BF60.unk18 / 108000);
        temp_a1_2 = FIELD(D_0023C268, s32, 0x1C0);
        if (temp_a1_2 >= 0x3E8) {
            FIELD(D_0023C268, s32, 0x1C0) = 0x3E7;
            FIELD(D_0023C268, s32, 0x1C4) = 0x3B;
            FIELD(D_0023C268, s32, 0x1C8) = 0x3B;
        } else {
            temp_v0 = D_0048BF60.unk18 - (temp_a1_2 * 0x1A5E0);
            FIELD(D_0023C268, s32, 0x1C4) = (s32)(temp_v0 / 1800);
            FIELD(D_0023C268, s32, 0x1C8) = (s32)((s32)(temp_v0 - (FIELD(D_0023C268, s32, 0x1C4) * 0x708)) / 30);
        }
        var_a2 = 0;
        FIELD(D_0023C268, s32, 0x210) = 0;
        FIELD(D_0023C268, s32, 0x214) = 0;
        do {
            temp_a0_2 = var_a2 * 4;
            var_a2 += 1;
            FIELD((D_0023C268 + temp_a0_2), s32, 0x1D0) = -1;
        } while (var_a2 < 0x10);
        var_a1 = 0;
        do {
            if (F2_D_0038AE28 & (1 << var_a1)) {
                FIELD((D_0023C268 + (var_a1 * 4)), s32, 0x1D0) = 1;
                FIELD(D_0023C268, s32, 0x210) += 1;
            }
            var_a1 += 1;
        } while (var_a1 < 0x10);
        if (D_00306590.unk1A == 6) {
            func_001B87F0(0, 0xA, 0);
        } else {
            func_001B87F0(0, 9, 0);
        }
        FIELD(D_0023C268, u8, 0) = (u8)(FIELD(D_0023C268, u8, 0) + 1);
        FIELD(D_0023C268, u8, 1) = 0;
        FIELD(D_0023C268, u8, 2) = 0;
        FIELD(D_0023C268, s16, 0x31E) = 0x1E;
        func_001AEC40((s32)F2_func_007D4890);
    default:
        return 0;
    case 1:
        temp_v0_2 = FIELD(D_0023C268, s16, 0x31E);
        if (temp_v0_2 > 0) {
            FIELD(D_0023C268, s16, 0x31E) = (s16)(temp_v0_2 - 1);
        }
        switch (FIELD(D_0023C268, u8, 2)) {
        case 0:
            if ((FIELD(D_0023C268, s16, 0x31E) <= 0) && (FIELD(D_0023C268, u16, 8) == 0x20)) {
                func_001B6EF0(3);
                var_a0_2 = 0;
                if (FIELD(D_0023C268, s32, 0x210) == 0) {
                    FIELD(D_0023C268, u8, 0) = 3;
                } else {
loop_39:
                    if (var_a0_2 < 0x10) {
                        if (FIELD((D_0023C268 + (var_a0_2 * 4)), s32, 0x1D0) != -1) {
                            FIELD(D_0023C268, s32, 0x214) = var_a0_2;
                        } else {
                            var_a0_2 += 1;
                            goto loop_39;
                        }
                    }
                    FIELD(D_0023C268, u8, 2) = (u8)(FIELD(D_0023C268, u8, 2) + 1);
                }
                FIELD(D_0023C268, s32, 0x318) = 0xA;
                func_001AD680(0, 0, 0xA);
            } else {
                temp_a0_3 = FIELD(D_0023C268, u8, 1);
                switch (temp_a0_3) {
                case 0:
                    if (FIELD(D_0023C268, u16, 8) == 0x200) {
                        FIELD(D_0023C268, u8, 1) = (u8)(temp_a0_3 + 1);
                        FIELD(D_0023C268, s8, 4) = 0;
                        func_001B6EF0(4);
                    }
                    break;
                case 1:
                    if (FIELD(D_0023C268, u16, 8) == 0x200) {
                        FIELD(D_0023C268, u8, 1) = (u8)(temp_a0_3 - 1);
                        func_001B6EF0(4);
                    }
                    temp_a1_3 = FIELD(D_0023C268, s32, 0xBC);
                    if (((temp_a1_3 + 5) < FIELD(D_0023C268, s32, 0xB8)) && (FIELD(D_0023C268, u16, 0xA) & 2)) {
                        FIELD(D_0023C268, s32, 0xBC) = (s32)(temp_a1_3 + 1);
                        func_001B6EF0(2);
                    } else if ((temp_a1_3 != 0) && (FIELD(D_0023C268, u16, 0xA) & 1)) {
                        FIELD(D_0023C268, s32, 0xBC) -= 1;
                        func_001B6EF0(2);
                    }
                    break;
                }
            }
            break;
        case 1:
            temp_v0_3 = FIELD(D_0023C268, s32, 0x318) - 1;
            FIELD(D_0023C268, s32, 0x318) = temp_v0_3;
            if (temp_v0_3 <= 0) {
                FIELD(D_0023C268, u8, 0) = (u8)(FIELD(D_0023C268, u8, 0) + 1);
                FIELD(D_0023C268, u8, 1) = 0;
            }
            break;
        }
        return 0;
    case 2:
        temp_a1_4 = FIELD(D_0023C268, u8, 1);
        switch (temp_a1_4) {
        case 0:
            temp_v0_4 = FIELD(D_0023C268, s32, 0x318) - 1;
            FIELD(D_0023C268, s32, 0x318) = temp_v0_4;
            if (temp_v0_4 <= 0) {
                FIELD(D_0023C268, u8, 1) = (u8)(FIELD(D_0023C268, u8, 1) + 1);
                if (FIELD(D_0023C268, s32, 0x210) >= 2) {
                    func_001B6EF0(1);
                } else {
                    func_001B6EF0(0);
                }
            }
            break;
        case 1:
            if (FIELD(D_0023C268, u16, 8) == 0x20) {
                FIELD(D_0023C268, u8, 1) = (u8)(temp_a1_4 + 1);
                FIELD(D_0023C268, s32, 0x318) = 0xA;
                func_001B6EF0(3);
            }
            break;
        case 2:
            temp_v0_5 = FIELD(D_0023C268, s32, 0x318) - 1;
            FIELD(D_0023C268, s32, 0x318) = temp_v0_5;
            if (temp_v0_5 <= 0) {
                FIELD(((FIELD(D_0023C268, s32, 0x214) * 4) + D_0023C268), s32, 0x1D0) = -1;
                var_a0_3 = 0;
loop_72:
                if (var_a0_3 < 0x10) {
                    if (FIELD((D_0023C268 + (var_a0_3 * 4)), s32, 0x1D0) != -1) {
                        FIELD(D_0023C268, s32, 0x214) = var_a0_3;
                    } else {
                        var_a0_3 += 1;
                        goto loop_72;
                    }
                }
                FIELD(D_0023C268, s32, 0x210) -= 1;
                if (FIELD(D_0023C268, s32, 0x210) == 0) {
                    FIELD(D_0023C268, u8, 0) = 3;
                    FIELD(D_0023C268, s32, 0x318) = 0xA;
                    func_001AD470();
                } else {
                    FIELD(D_0023C268, u8, 1) = 0;
                    FIELD(D_0023C268, s32, 0x318) = 0;
                }
            }
            break;
        }
        return 0;
    case 3:
        temp_v0_6 = FIELD(D_0023C268, s32, 0x318) - 1;
        FIELD(D_0023C268, s32, 0x318) = temp_v0_6;
        if (temp_v0_6 == 0) {
            func_001AECB0();
            func_001D0300(0x2600, 5);
            D_0023C268 = 0;
            return 1;
        }
        return 0;
    }
}


void F2_func_007D4890(void) {
    if (D_0023C268 != 0) {
        switch (FIELD(D_0023C268, u8, 0)) {
        case 1:
            if (FIELD(D_0023C268, u8, 1) == 0) {
                F2_func_007D4900();
            } else {
                F2_func_007D50F0();
            }
            return;
        case 2:
            func_00838070();
            break;
        }
    }
}


void F2_func_007D4900(void) {
    u8 frame[0xC0];
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_s0;
    s16 temp_s5;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s8 *temp_s2;
    s8 *var_s3;
    u32 var_s2;
    u8 *var_s1;

    u8 *var_s1_2;

    FIELD((frame + 0xB8), f32, 0) = (f32)F2_D_0024AB40;
    FIELD((frame + 0xB8), s16, 4) = (s16)F2_D_0024AB44;
    FIELD((frame + 0xB8), u8, 6) = (u8)F2_D_0024AB46;
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    func_00838260(F2_D_007EE830, 0x16, -1, 0);
    var_s0 = 0;
    do {
        var_v0 = var_s0 * 2;
        if (var_s0 == 5) {
            temp_v1 = FIELD(D_0023C268, s32, 0x1CC);
            if ((temp_v1 < 6) || (temp_v1 >= 9)) {
                var_v0 = var_s0 * 2;
                goto block_5;
            }
        } else {
block_5:
            func_00838260(F2_D_007EE940 + ((var_v0 + var_s0) * 4), 1, 0xFF2006C0, 0);
        }
        var_s0 += 1;
    } while (var_s0 < 8);
    var_s0_2 = 8;
    var_v0_2 = 8 < 0x17;
    do {
        var_v1 = var_s0_2 * 2;
        if (var_v0_2 == 0) {
            if ((var_s0_2 >= 0x1A) || (temp_v1_2 = FIELD(D_0023C268, s32, 0x1CC), ((temp_v1_2 < 6) != 0)) || (temp_v1_2 >= 9)) {
                var_v1 = var_s0_2 * 2;
                goto block_13;
            }
        } else {
block_13:
            func_00838260(F2_D_007EE940 + ((var_v1 + var_s0_2) * 4), 1, -1, 0);
        }
        var_s0_2 += 1;
        var_v0_2 = var_s0_2 < 0x17;
    } while (var_s0_2 < 0x20);
    func_00838710();
    if (D_0048BF60.unkA7 != 0) {
        func_00838260(F2_D_007EEACC, 1, -1, 0);
    } else {
        func_00838260(F2_D_007EEAC0, 1, -1, 0);
    }
    func_00838260(F2_D_007EEAD8, 4, -1, 0);
    if (*F2_D_0038AE26 != 0) {
        func_00838260(F2_D_007EEB1C, 1, -1, 0);
    }
    if (*F2_D_0038AE25 != 0) {
        func_00838260(F2_D_007EEB28, 1, -1, 0);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380((u32)F2_D_007EE7F4);
    temp_s2 = (s8 *)F2_func_001C1A70(0);
    var_s1 = F2_D_007EEB50;
    var_s0_3 = 0;
    do {
        if (var_s0_3 == 4) {
            temp_v1_3 = FIELD(D_0023C268, s32, 0x1CC);
            if (temp_v1_3 >= 6) {
                var_s4 = 0xD;
                if (temp_v1_3 < 9) {
                    goto block_33;
                }
            }
            goto block_28;
        }
block_28:
        var_s4 = var_s0_3;
        if (var_s0_3 == 5) {
            temp_v1_4 = FIELD(D_0023C268, s32, 0x1CC);
            if ((temp_v1_4 >= 6) && (temp_v1_4 < 0xC)) {
                var_s1 += 4;
            } else {
                var_s4 = var_s0_3;
                goto block_33;
            }
        } else {
block_33:
            temp_a0 = FIELD(var_s1, s16, 0);
            temp_a1 = FIELD(var_s1, s16, 2);
            var_s1 += 4;
            func_001B4320((s32)temp_a0, (s32)temp_a1);
            func_001B43C0(FIELD(((u8 *)temp_s2 + (var_s4 * 4)), u8 *, 0));
        }
        var_s0_3 += 1;
    } while (var_s0_3 < 6);
    if (F2_D_0038AE14 == 0) {
        func_001B4380((u32)F2_D_007EE7F4);
    } else {
        func_001B4380((u32)F2_D_007EE7FC);
    }
    func_001B4320((s32)FIELD(var_s1, s16, 0), (s32)FIELD(var_s1, s16, 2));
    func_001B43C0(FIELD(temp_s2, u8 *, 0x18));
    if (F2_D_0038AE15 == 0) {
        func_001B4380((u32)F2_D_007EE7F4);
    } else {
        func_001B4380((u32)F2_D_007EE7FC);
    }
    func_001B4320((s32)FIELD(var_s1, s16, 4), (s32)FIELD(var_s1, s16, 6));
    func_001B43C0(FIELD(temp_s2, u8 *, 0x1C));
    func_001B4300(0x18);
    func_001B4380((u32)F2_D_007EE7F0);
    func_001B4320((s32)FIELD(var_s1, s16, 8), (s32)FIELD(var_s1, s16, 0xA));
    func_001B43C0(FIELD(temp_s2, u8 *, 0x24));
    var_s2 = 0;
    var_s1_2 = F2_D_007EEB80;
    do {
        temp_s0 = FIELD(var_s1_2, s16, 0);
        temp_s5 = FIELD(var_s1_2, s16, 2);
        var_s1_2 += 4;
        func_001B4300(0x14);
        func_001B4380((u32)F2_D_007EE7F0);
        switch (var_s2) {
        case 0:
            if (D_00476DD0->unkBB4 != 0) {
                temp_a0_2 = func_008386B0(((D_00476DD0->unkBB4 & 0xFFFF) - 1) & 0xFFFF) & 0xFFFF;
                var_s3 = (s8 *)(frame + 0x70);
                if (temp_a0_2 != 0x3E7) {
                    var_s3 = (s8 *)F2_func_001C1800(temp_a0_2);
                } else {
                    sprintf((char *)var_s3, (const char *)F2_D_007F26D8);
                }
            } else {
                var_s3 = (s8 *)(F2_func_001C18A0((s32)D_00476DD0->unkB98));
            }
            break;
        case 1:
            var_s3 = (s8 *)F2_func_001C1A10(D_0048BF60.unkBA + 0xA);
            break;
        case 2:
            var_s3 = (s8 *)(frame + 0x70);
            if (D_00306590.unk3D == 0) {
                sprintf((char *)var_s3, (const char *)F2_D_007F26E0, func_0034D570() & 0xFF);
            } else {
                sprintf((char *)var_s3, (const char *)F2_D_007F26E8, func_0034D570() & 0xFF);
            }
            break;
        case 3:
            var_s3 = (s8 *)(frame + 0x70);
            sprintf((char *)var_s3, (const char *)F2_D_007F26F0, FIELD(temp_s2, s32, 0x20), FIELD((*F2_D_0038AE27 + (s32)frame), s8, 0xB8), FIELD(D_0023C268, s32, 0x1C0), FIELD(D_0023C268, s32, 0x1C4), FIELD(D_0023C268, s32, 0x1C8));
            if (*F2_D_0038AE26 != 0) {
                func_001B4380((u32)F2_D_007EE7F8);
            }
            break;
        case 4:
            temp_v1_5 = FIELD(D_0023C268, s32, 0x1CC);
            var_s3 = (s8 *)(frame + 0x70);
            if ((temp_v1_5 >= 6) && (temp_v1_5 < 9)) {
                var_s3 = (s8 *)(frame + 0x70);
                sprintf((char *)var_s3, (const char *)F2_D_007F2708, FIELD(&D_0048AC10.unk0[D_0048BF60.unk1D], u8, 0x29C));
            } else {
                sprintf((char *)var_s3, (const char *)F2_D_007F2710, (s8)(func_0034CF90()));
            }
            break;
        case 5:
            temp_v1_6 = FIELD(D_0023C268, s32, 0x1CC);
            if ((temp_v1_6 >= 6) && (temp_v1_6 < 9)) {
                FIELD(frame, s8, 0x70) = 0;
                var_s3 = (s8 *)(frame + 0x70);
            } else {
                func_001B4300(0x12);
                var_s3 = (s8 *)(frame + 0x70);
                sprintf((char *)var_s3, (const char *)F2_D_007F2720);
            }
            break;
        case 6:
            temp_v1_7 = FIELD(D_0023C268, s32, 0x1CC);
            if ((temp_v1_7 >= 6) && (temp_v1_7 < 9)) {
                FIELD(frame, s8, 0x70) = 0;
                var_s3 = (s8 *)(frame + 0x70);
            } else {
                var_s3 = (s8 *)(frame + 0x70);
                sprintf((char *)var_s3, (const char *)F2_D_007F2728, D_0023BE14);
            }
            break;
        case 7:
            temp_v1_8 = FIELD(D_0023C268, s32, 0x1CC);
            if ((temp_v1_8 >= 6) && (temp_v1_8 < 0xC)) {
                FIELD(frame, s8, 0x70) = 0;
                var_s3 = (s8 *)(frame + 0x70);
            } else {
                var_s3 = (s8 *)(frame + 0x70);
                sprintf((char *)var_s3, (const char *)F2_D_007F2738, *D_0048AEA9);
            }
            break;
        case 8:
            func_001B4300(0x18);
            var_s3 = (s8 *)(frame + 0x70);
            sprintf((char *)var_s3, (const char *)F2_D_007F2740, *F2_D_0038ADD4);
            if (*F2_D_0038AE25 != 0) {
                func_001B4380((u32)F2_D_007EE7F8);
            }
            break;
        }
        func_001B4320((s32)((var_s2 != 8) ? temp_s0 - (strlen((const char *)var_s3) * 0xA) : temp_s0), (s32)temp_s5);
        func_001B43C0((u8 *) var_s3);
        var_s2 += 1;
    } while ((s32)var_s2 < 9);
    temp_v0 = FIELD(D_0023C268, s32, 0x1CC);
    if (temp_v0 >= 0) {
        if (temp_v0 < 0xC) {
            func_001B4300(0x20);
            func_001B4380((u32)F2_D_0024AB3C);
            func_001B4320((s32)FIELD(F2_D_0024AB38, s16, 0), (s32)FIELD(F2_D_0024AB38, s16, 2));
            func_001B43C0((u8 *)(F2_func_001C1EC0(FIELD(D_0023C268, s32, 0x1CC))));
            func_001B43C0(F2_D_007F2750);
            func_001B4300(0x14);
            func_001B4320(FIELD(F2_D_0024AB38, s16, 0) + (F2_func_001B6150(F2_func_001C1EC0(FIELD(D_0023C268, s32, 0x1CC))) * 0x10) + 0xA, FIELD(F2_D_0024AB38, s16, 2) + 8);
            func_001B43C0((u8 *)(F2_func_001C1EF0(FIELD(D_0023C268, s32, 0x1CC))));
        }
    }
    func_001AE9C0(0x6C, 1);
}


void F2_func_007D50F0(void) {
    u8 frame[0x190];
    s16 temp_s1_2;
    s16 temp_s2;
    s16 temp_v1_3;
    s16 var_a0;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s5;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s3;
    s32 var_s4;
    s8 *temp_s1;
    s8 *temp_s6;
    u8 *temp_v0;
    u8 *temp_v0_2;

    u8 *temp_v1_2;

    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0x30000060, 0);
    func_006B9420();
    func_001AE9C0(0x6C, 0);
    func_00838260(D_0083ABB8, 1, 0, 0);
    func_00838260(F2_D_007EE830, 0x16, -1, 0);
    func_00838260(F2_D_007EEBB0, 2, (u32)F2_D_0024AB30, 0);
    func_00838260(F2_D_007EEBC8, 6, (u32)F2_D_0024AB34, 0);
    func_00838260(F2_D_007EEC10, 0x2C, -1, 0);
    func_00838710();
    func_001B4340(-2);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    func_001B4370(0);
    temp_s1 = (s8 *)F2_func_001C1A70(0);
    if (D_00306590.unk3D == 0) {
        sprintf((char *)(frame + 0x80), (const char *)F2_D_007F2788, FIELD(temp_s1, s32, 0x30), func_0034D570() & 0xFF);
    } else {
        sprintf((char *)(frame + 0x80), (const char *)F2_D_007F2798, FIELD(temp_s1, s32, 0x30), func_0034D570() & 0xFF);
    }
    func_001B4320((s32)FIELD(F2_D_007EEE40, s16, 0), (s32)F2_D_007EEE42);
    func_001B43C0((u8 *) (frame + 0x80));
    if (FIELD(D_0023C268, s32, 0x1CC) >= 0) {
        func_001B4300(0x12);
        var_s3 = 1;
        var_s4 = FIELD(D_0023C268, s32, 0xBC);
        temp_s5 = FIELD(D_0023C268, s32, 0x1CC);
        temp_s0 = var_s4 + 5;
loop_7:
        if (var_s4 < temp_s0) {
            temp_a1 = FIELD((D_0023C268 + (var_s4 * 4)), s32, 0xC0);
            if (temp_a1 != -1) {
                temp_v0 = F2_D_007EEE40 + (var_s3 * 4);
                temp_s2 = FIELD(temp_v0, s16, 0);
                temp_s1_2 = FIELD(temp_v0, s16, 2);
                temp_s6 = (s8 *)func_00837FF0(temp_s5, temp_a1);
                func_001B4320((s32)temp_s2, (s32)temp_s1_2);
                func_001B43C0((u8 *) temp_s6);
                var_s3 += 1;
                var_s4 += 1;
                goto loop_7;
            }
        }
        if (FIELD(D_0023C268, s32, 0xBC) != 0) {
            func_00838260(F2_D_007EEE20, 1, -1, 0);
        }
        if ((FIELD(D_0023C268, s32, 0xBC) + 5) < FIELD(D_0023C268, s32, 0xB8)) {
            func_00838260(F2_D_007EEE2C, 1, -1, 0);
        }
    }
    func_001B4300(0x10);
    temp_v1 = FIELD(D_0023C268, s32, 0x1CC);
    var_s1 = 6;
    if (temp_v1 >= 6) {
        var_s0 = 0;
        if (temp_v1 < 0xC) {
            var_s0_2 = 0;
            do {
                temp_v1_2 = F2_D_007EEE40 + (var_s1 * 4);
                var_a0 = FIELD(temp_v1_2, s16, 0);
                if (var_a0 == 0x140) {
                    var_a0 = 0x113;
                }
                temp_v1_3 = FIELD(temp_v1_2, s16, 2) + 8;
                FIELD(frame, s16, 0x180) = var_a0;
                FIELD(frame, s16, 0x182) = temp_v1_3;
                FIELD(frame, s16, 0x184) = var_a0 + 0xA0;
                FIELD(frame, s16, 0x186) = temp_v1_3;
                FIELD(frame, s32, 0x188) = -1;
                func_00193920((frame + 0x180));
                var_s0_2 += 1;
                var_s1 += 1;
            } while (var_s0_2 < 8);
        } else {
            goto block_21;
        }
    } else {
        var_s0 = 0;
block_21:
        while (var_s0 < (s32) *D_0048AEA9) {
            temp_v0_2 = F2_D_007EEE40 + (var_s1 * 4);
            func_001B4320((s32)FIELD(temp_v0_2, s16, 0), (s32)FIELD(temp_v0_2, s16, 2));
            func_001B43C0((u8 *)(func_001C02F0((s32)FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_s0 * 2)), u16, 0x12F6))));
            var_s1 += 1;
            var_s0 += 1;
        }
    }
    temp_v0_3 = FIELD(D_0023C268, s32, 0x1CC);
    if (temp_v0_3 >= 0) {
        if (temp_v0_3 < 0xC) {
            func_001B4300(0x20);
            func_001B4380((u32)F2_D_0024AB3C);
            func_001B4320((s32)FIELD(F2_D_0024AB38, s16, 0), (s32)FIELD(F2_D_0024AB38, s16, 2));
            func_001B43C0((u8 *)(F2_func_001C1EC0(FIELD(D_0023C268, s32, 0x1CC))));
            func_001B43C0(F2_D_007F2750);
            func_001B4300(0x14);
            func_001B4320(FIELD(F2_D_0024AB38, s16, 0) + (F2_func_001B6150(F2_func_001C1EC0(FIELD(D_0023C268, s32, 0x1CC))) * 0x10) + 0xA, FIELD(F2_D_0024AB38, s16, 2) + 8);
            func_001B43C0((u8 *)(F2_func_001C1EF0(FIELD(D_0023C268, s32, 0x1CC))));
        }
    }
    func_001AE9C0(0x6C, 1);
}


s32 F2_func_007D5ED0(void) {
    return *D_008534C0 != 0;
}


s32 F2_func_007D70C0(f32 *arg0, s32 arg1, s32 arg2) {
    return func_008271A0(arg0, 0, arg1, ((arg2 == 1) ? 2 : 0));
}


void F2_func_007DA860(DrawObjFull *arg0) {
    if (arg0->unk105A == 1) {
        func_0082A690(arg0, 0);
        return;
    }
    func_0082BB30(arg0, func_0082B870(arg0, -1));
}


void func_0082AE00(DrawObjFull *arg0) {
    s32 var_s0;

    var_s0 = -1;
    switch (arg0->unk1008[0]) {
    case 0:
        arg0->unk1008[0]++;
        arg0->unk103A = 1;
    case 1:
        if (arg0->unk54F == 0x27) {
            arg0->unk1008[0] += 1;
        case 2:
            if (arg0->unk54F == 0x27) {
                if ((((u16)arg0->unk92 - (func_00340140(arg0->unk38, arg0->unk101C) & 0xFFFF)) & 0xFFFF) >= 0x8001) {
                    arg0->unk1038 = 0;
                } else {
                    arg0->unk1038 = 1;
                }
                arg0->unkFF2[0] = 0;
                var_s0 = 3;
            } else if (arg0->unk105A == 1) {
                func_0082A690(arg0, 0);
            } else {
                arg0->unk103A = 0;
                arg0->unk1038 = func_00340140(arg0->unk38, arg0->unk101C);
                var_s0 = 0;
            }
        } else {
            var_s0 = func_0082B870(arg0, ((s32)arg0->unk1054 >> 8) & 0xFF);
            if (var_s0 == -1) {
                arg0->unkFF2[1] = 1;
            }
        }
        break;
    }
    func_0082BB30(arg0, var_s0);
}


void func_0082B070(DrawObjFull *arg0) {
    s32 var_s0;

    var_s0 = -1;
    switch (arg0->unk1008[0]) {
    case 0:
        arg0->unk1008[0]++;
        arg0->unk103A = 1;
    case 1:
        if (arg0->unk54F == 0x31) {
            arg0->unk1008[0] += 1;
        case 2:
            if (arg0->unk54F == 0x31) {
                if ((((u16)arg0->unk92 - (func_00340140(arg0->unk38, arg0->unk101C) & 0xFFFF)) & 0xFFFF) >= 0x8001) {
                    arg0->unk1038 = 0;
                } else {
                    arg0->unk1038 = 1;
                }
                arg0->unkFF2[0] = 0;
                var_s0 = 3;
            } else if (arg0->unk105A == 1) {
                func_0082A690(arg0, 0);
            } else {
                arg0->unk103A = 0;
                arg0->unk1038 = func_00340140(arg0->unk38, arg0->unk101C);
                var_s0 = 0;
            }
        } else {
            var_s0 = func_0082B870(arg0, ((s32)arg0->unk1054 >> 8) & 0xFF);
            if (var_s0 == -1) {
                arg0->unkFF2[1] = 1;
            }
        }
        break;
    }
    func_0082BB30(arg0, var_s0);
}


void F2_func_007DB970(DrawObjFull *arg0) {
    switch (arg0->unk1008[0]) {
    case 0:
        if (F2_func_0063D680(arg0) != 0) {
            func_0082A690(arg0, 0);
            return;
        }
        if (arg0->unk54F == 0x3F) {
            arg0->unk1008[0] += 1;
        }
        break;
    case 1:
        if (arg0->unk54F != 0x3F) {
            func_0082A690(arg0, 0);
        }
        break;
    }
}


void func_0082CD50(DrawObjFull *arg0) {
    u8 temp_a1;

    u8 var_v1;

    temp_a1 = arg0->unkFFC[1];
    switch (temp_a1) {
    default:
        var_v1 = 0xFF;
        arg0->unkFFC[1] = var_v1;
        break;
    case 0:
        arg0->unkFFC[1] = temp_a1 + 1;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0) && (func_00831F70(arg0, 0) == 0) && (arg0->unkC7C == 0)) {
            var_v1 = 0xC8;
            arg0->aim = 2;
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x32:
        var_v1 = 0xFF;
        if (func_0082E420(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x3C:
        var_v1 = 0xFF;
        if (func_0082E630(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x64:
        var_v1 = 0xFF;
        if (func_0082E530(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0xA0:
    case 0x96:
    case 0xD2:
    case 0xC8:
        var_v1 = 0xFF;
        if (func_0082FAB0(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082CEC0(DrawObjFull *arg0) {
    u8 temp_a1;

    u8 var_v1;

    temp_a1 = arg0->unkFFC[1];
    switch (temp_a1) {
    default:
        var_v1 = 0xFF;
        arg0->unkFFC[1] = var_v1;
        break;
    case 0:
        arg0->unkFFC[1] = temp_a1 + 1;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0) && (func_00831F70(arg0, 0) == 0) && (arg0->unkC7C == 0)) {
            var_v1 = 0xC8;
            arg0->aim = 2;
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x32:
        var_v1 = 0xFF;
        if (func_0082E420(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x3C:
        var_v1 = 0xFF;
        if (func_0082E630(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0x64:
        var_v1 = 0xFF;
        if (func_0082E530(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    case 0xA0:
    case 0x96:
    case 0xD2:
    case 0xC8:
        var_v1 = 0xFF;
        if (func_0082FAB0(arg0) != 0) {
            arg0->unkFFC[1] = var_v1;
            break;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082DA40(DrawObjFull *arg0) {
    switch (arg0->unkFFC[1]) {
    case 0:
        arg0->unkFFC[1]++;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0)) {
            func_00831F70(arg0, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (func_0082EEB0(arg0) != 0) {
        default:
block_24:
            arg0->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (func_0082E630(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0x64:
        if (func_0082E530(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (func_0082FBC0(arg0) != 0) {
            goto block_24;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082DBA0(DrawObjFull *arg0) {
    switch (arg0->unkFFC[1]) {
    case 0:
        arg0->unkFFC[1]++;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0)) {
            func_00831F70(arg0, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (func_0082EEB0(arg0) != 0) {
        default:
block_24:
            arg0->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (func_0082E630(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0x64:
        if (func_0082E530(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (func_0082FBC0(arg0) != 0) {
            goto block_24;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082DFB0(DrawObjFull *arg0) {
    switch (arg0->unkFFC[1]) {
    case 0:
        arg0->unkFFC[1]++;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0) && (func_00831F70(arg0, 0) == 0)) {
            func_00833190(arg0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (func_0082F510(arg0) != 0) {
        default:
block_25:
            arg0->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (func_0082E630(arg0) != 0) {
            goto block_25;
        }
        break;
    case 0x64:
        if (func_0082E530(arg0) != 0) {
            goto block_25;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (func_0082FBC0(arg0) != 0) {
            goto block_25;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082E120(DrawObjFull *arg0) {
    switch (arg0->unkFFC[1]) {
    case 0:
        arg0->unkFFC[1]++;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00832130(arg0) == 0) && (func_00831F70(arg0, 0) == 0)) {
            func_00833190(arg0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (func_0082F7E0(arg0) != 0) {
        default:
block_25:
            arg0->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (func_0082E630(arg0) != 0) {
            goto block_25;
        }
        break;
    case 0x64:
        if (func_0082E530(arg0) != 0) {
            goto block_25;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (func_0082FBC0(arg0) != 0) {
            goto block_25;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


void func_0082E290(DrawObjFull *arg0) {
    switch (arg0->unkFFC[1]) {
    case 0:
        arg0->unkFFC[1]++;
        arg0->unkFFC[2] = 0;
        arg0->unkFFC[3] = 0;
        arg0->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        arg0->unk1040 = (D_00306590.unkC == 0) ? 0xFFFF : 0x7FFF;
    case 1:
        if ((func_00832A30(arg0) == 0) && (func_00832A70(arg0) == 0) && (func_00831F70(arg0, 0) == 0)) {
            func_00833190(arg0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (func_0082F510(arg0) != 0) {
        default:
block_24:
            arg0->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (func_0082E630(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0x64:
        if (func_0082E530(arg0) != 0) {
            goto block_24;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (func_0082FBC0(arg0) != 0) {
            goto block_24;
        }
        break;
    }
    if (arg0->unkFFC[1] == 0xFF) {
        arg0->unkFFC[0] = 0xFF;
        arg0->unkFFC[1] = 0;
    }
}


s32 func_0082E420(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (func_00832370(obj) == 0) {
            obj->aim = 2;
            obj->unkFFC[1] = 0xC8;
            return 0;
        }
        obj->unkFFC[2] += 1;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x258 : 0x12C;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 1) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831C70(obj, 2) == 0) && (func_00831760(obj, 0x0EF01004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082E530(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = 0;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x258 : 0x12C;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 0xD) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0FEEE004) != 0)) {
            obj->unkFFC[2] += 1;
            obj->unkFFC[3] = 0x64;
        }
        return 0;
    case 2:
        if (func_00831C80(obj, 0xD) != 0) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082E630(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x384 : 0x1C2;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 0x16) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831C70(obj, 2) == 0) && (func_00831760(obj, 0x0EFBD004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082E720(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (func_00832370(obj) == 0) {
            obj->aim = 2;
            obj->unkFFC[1] = 0xC8;
            return 0;
        }
        obj->unkFFC[2] += 1;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0EFBD004) != 0)) {
            obj->unkFFC[2] += 1;
            obj->unkFFC[3] = 0x64;
        }
        return 0;
    case 2:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082E850(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (func_00832370(obj) == 0) {
            obj->aim = 2;
            obj->unkFFC[1] = 0xC8;
            return 0;
        }
        obj->unkFFC[2] += 1;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0EF3D004) != 0)) {
            obj->unkFFC[2] += 1;
            obj->unkFFC[3] = 0x64;
        }
        return 0;
    case 2:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082E980(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (func_00832370(obj) == 0) {
            obj->aim = 2;
            obj->unkFFC[1] = 0xC8;
            return 0;
        }
        obj->unkFFC[2] += 1;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 2) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831C70(obj, 2) == 0) && (func_00831760(obj, 0x0EF3D004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082EA90(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (func_00832370(obj) == 0) {
            obj->aim = 2;
            obj->unkFFC[1] = 0xC8;
            return 0;
        }
        obj->unkFFC[2] += 1;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0EFFF004) != 0)) {
            obj->unkFFC[2] += 1;
            obj->unkFFC[3] = 0x64;
        }
        return 0;
    case 2:
        if (func_00831C80(obj, 6) != 0) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082EBC0(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (func_00831C80(obj, 0xA) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831C70(obj, 2) == 0) && (func_00831760(obj, 0x0EF31004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082F210(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
block_7:
        if ((s32)obj->unkFFC[2] > 0) {
            if (func_00832B20(obj, 0) != 0) {
                if (func_00831C70(obj, 2) != 0) {
                    
                                return 0;
                }
                if (func_00831760(obj, 0x0EF31004) != 0) {
                    return 1;
                }
                
                            return 0;
            }

            return 0;
        }
        return 0;
    case 1:
        if (func_00831C80(obj, 0xA) != 0) {
            return 1;
        }
        goto block_7;
    default:
        return 1;
    }
}


s32 func_0082F310(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
block_7:
        if ((s32)obj->unkFFC[2] > 0) {
            if (func_00832B20(obj, 0) != 0) {
                if (func_00831C70(obj, 2) != 0) {
                    
                                return 0;
                }
                if (func_00831760(obj, 0x0EF0D004) != 0) {
                    return 1;
                }
                
                            return 0;
            }

            return 0;
        }
        return 0;
    case 1:
        if (func_00831C80(obj, 0x15) != 0) {
            return 1;
        }
        goto block_7;
    default:
        return 1;
    }
}


s32 func_0082F410(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x708 : 0x384;
        obj->unk1044 = 0;
block_7:
        if ((s32)obj->unkFFC[2] > 0) {
            if (func_00832B20(obj, 0) != 0) {
                if (func_00831C70(obj, 2) != 0) {
                    
                                return 0;
                }
                if (func_00831760(obj, 0x0EF31004) != 0) {
                    return 1;
                }
                
                            return 0;
            }

            return 0;
        }
        return 0;
    case 1:
        if (func_00831C80(obj, 0xA) != 0) {
            return 1;
        }
        goto block_7;
    default:
        return 1;
    }
}


s32 func_0082FAB0(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x258 : 0x12C;
        obj->unk1044 = 0;
        obj->fight |= (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < 0x46) ? 0x10 : 0;
    case 1:
        if (func_00831CA0(obj, 2) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0EF01004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_0082FBC0(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = (D_00306590.unkC == 0) ? 0xB4 : 0x5A;
        obj->unk1040 = (D_00306590.unkC == 0) ? 0x258 : 0x12C;
        obj->unk1044 = 0;
        obj->fight |= (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < 0x46) ? 0x10 : 0;
    case 1:
        if (func_00831CA0(obj, 1) != 0) {
            return 1;
        }
        if ((func_00832B20(obj, 0) != 0) && (func_00831760(obj, 0x0EF01004) != 0)) {
            return 1;
        }
        return 0;
    default:
        return 1;
    }
}


s32 func_00830030(DrawObjFull *arg0) {
    s32 var_v0;

    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        arg0->aim = 3;
        if (func_008327C0(arg0, 2) != 0) {
            arg0->aim = 2;
            arg0->unkFFC[1] = 0xC8;
            arg0->unkFFC[2] = 0;
            arg0->unkFFC[3] = 0;
            return 0;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    }
}


s32 func_008300F0(DrawObjFull *arg0, s32 arg1) {
    s32 var_v0;

    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        arg0->aim = 3;
        if (func_008327C0(arg0, arg1) != 0) {
            arg0->aim = 2;
            arg0->unkFFC[1] = 0xC8;
            arg0->unkFFC[2] = 0;
            arg0->unkFFC[3] = 0;
            return 0;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    }
}


s32 func_008305B0(DrawObjFull *arg0) {
    s32 var_v0;

    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        arg0->aim = 3;
        if (func_008327C0(arg0, 3) != 0) {
            arg0->aim = 2;
            arg0->unkFFC[1] = 0xC8;
            arg0->unkFFC[2] = 0;
            arg0->unkFFC[3] = 0;
            return 0;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        var_v0 = 0;
        if (arg0->unkFFC[3] == 0xFF) {
            arg0->unkFFC[3] = 0;
            var_v0 = 1;
        }
        return var_v0;
    }
}


s32 F2_func_007E0BC0(DrawObjFull *arg0) {
    u8 frame[0x50];
    f32 var_f20;
    s8 temp_v1_2;

    u8 temp_v1;

    FIELD((frame + 0x30), f32, 0) = arg0->unk38[0];
    FIELD((frame + 0x30), f32, 4) = (f32)arg0->unk38[1];
    FIELD((frame + 0x30), f32, 8) = (f32)arg0->unk38[2];
    if (F2_func_007E37F0((f32 *)(frame + 0x30)) == NULL) {
        arg0->unkFFC[3] = 0xFF;
        goto block_5;
    }
    if (arg0->unk54F == 0x2B) {
        return 0;
    }
    var_f20 = func_001916E0(arg0->unk38, (const f32 *)(frame + 0x30));
block_5:
    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unk1046 = (D_00306590.unkC == 0) ? 0x12C : 0x96;
        if (var_f20 <= 80.0f) {
            arg0->unkFFC[3] = 2;
            func_00631760(arg0, 1, 0);
            temp_v1 = arg0->unkFFC[3];
            if (temp_v1 == 0xFF) {
                arg0->unkFFC[3] = 0;
                return 1;
            }
            if ((s32)temp_v1 >= 2) {
                return 0;
            }
            if (func_00831760(arg0, 0x0EF01004) != 0) {
                arg0->unkFFC[3] = 0;
                return 1;
            }
            return 0;
        }
        arg0->unkFFC[3] += 1;
        FIELD((frame + 0x40), s64, 0) = FIELD((frame + 0x30), s64, 0);
        FIELD((frame + 0x40), f32, 8) = (f32)FIELD((frame + 0x30), f32, 8);
        if (func_00826850(arg0, (f32 *)(frame + 0x40), (s32)arg0->unk1E2) == -1) {
            func_00823340(arg0, 0);
            return 0;
        }
        func_0082A690(arg0, 2);
    default:
        temp_v1 = arg0->unkFFC[3];
        if (temp_v1 == 0xFF) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        if ((s32)temp_v1 >= 2) {
            return 0;
        }
        if (func_00831760(arg0, 0x0EF01004) != 0) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        return 0;
    case 1:
        arg0->unk105A = func_00826BD0(arg0);
        temp_v1_2 = arg0->unk105A;
        if (temp_v1_2 < 0) {
            func_0082A690(arg0, 0);
            func_00823340(arg0, 0);
            return 0;
        }
        if (var_f20 <= 80.0f) {
            arg0->unkFFC[3] += 1;
            func_00631760(arg0, 1, 0);
        } else if ((temp_v1_2 == 1) && (arg0->unkFF8 == 0)) {
            arg0->unkFFC[3] = 0;
        }
        temp_v1 = arg0->unkFFC[3];
        if (temp_v1 == 0xFF) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        if ((s32)temp_v1 >= 2) {
            return 0;
        }
        if (func_00831760(arg0, 0x0EF01004) != 0) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        return 0;
    case 2:
        if (arg0->unk54F != 0x2B) {
            arg0->unkFFC[3] = 0xFF;
        }
        temp_v1 = arg0->unkFFC[3];
        if (temp_v1 == 0xFF) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        if ((s32)temp_v1 >= 2) {
            return 0;
        }
        if (func_00831760(arg0, 0x0EF01004) != 0) {
            arg0->unkFFC[3] = 0;
            return 1;
        }
        return 0;
    }
}


s32 func_00830980(DrawObjFull *arg0) {
    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        func_0082A690(arg0, 2);
        break;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (arg0->unkFFC[3] == 0xFF) {
        arg0->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}


s32 func_00830A10(DrawObjFull *arg0) {
    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        func_0082A690(arg0, 2);
        break;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (arg0->unkFFC[3] == 0xFF) {
        arg0->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}


s32 func_00830AA0(DrawObjFull *arg0) {
    switch (arg0->unkFFC[3]) {
    case 0:
        arg0->unkFFC[3]++;
        func_0082A690(arg0, 2);
        break;
    case 1:
        if (func_00832280(arg0, 0) != 0) {
        default:
            arg0->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (arg0->unkFFC[3] == 0xFF) {
        arg0->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}


Zone *F2_func_007E37F0(f32 *arg0) {
    u8 frame[0x90];
    Vec3 v;
    Zone *var_s2;
    Zone *var_s3;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f20;
    s32 temp_v1;
    s32 temp_v1_2;

    s32 var_v1;

    var_s2 = NULL;
    var_f20 = (f32)0x2710;
    FIELD((frame + 0x70), f32, 0) = (f32)FIELD(arg0, f32, 0);
    FIELD((frame + 0x70), f32, 4) = (f32)FIELD(arg0, f32, 4);
    FIELD((frame + 0x70), f32, 8) = (f32)FIELD(arg0, f32, 8);
    var_s3 = D_0023BD90;
    while (var_s3 != NULL) {
        if (var_s3->on == 0) {
        } else if (var_s3->unk3D != 0) {
        } else if (var_s3->kind != 7) {
        } else if (var_s3->unk4C != 4) {
        } else {
            temp_f2 = FIELD(arg0, f32, 4);
            temp_f1 = (f32)var_s3->top;
            var_v1 = 0;
            if (!(temp_f1 <= temp_f2)) {
                if (temp_f1 <= (200.0f + temp_f2)) {
                    goto block_15;
                }
            } else if (temp_f1 < temp_f2) {
                if (!((f32)var_s3->bottom < temp_f2)) {
                    goto block_15;
                }
            } else {
block_15:
                var_v1 = 1;
            }
            if (var_v1 != 0) {
                temp_v1 = var_s3->corner[3][0] + (var_s3->corner[2][0] + (var_s3->corner[0][0] + var_s3->corner[1][0]));
                v.x = (f32)((temp_v1 < 0) ? (s32)(temp_v1 + 3) >> 2 : temp_v1 >> 2);
                v.y = (f32)var_s3->top;
                temp_v1_2 = var_s3->corner[3][1] + (var_s3->corner[2][1] + (var_s3->corner[0][1] + var_s3->corner[1][1]));
                v.z = (f32)((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 3) >> 2 : temp_v1_2 >> 2);
                temp_f0 = func_001916E0(arg0, &v.x);
                if (temp_f0 <= var_f20) {
                    var_f20 = temp_f0;
                    var_s2 = var_s3;
                    FIELD((frame + 0x70), s64, 0) = (s64)FIELD(&v.x, s64, 0);
                    FIELD((frame + 0x70), f32, 8) = (f32)FIELD(&v.x, f32, 8);
                }
            }
        }
        var_s3 = var_s3->next;
    }
    FIELD(arg0, f32, 0) = FIELD((frame + 0x70), f32, 0);
    FIELD(arg0, f32, 4) = (f32)FIELD((frame + 0x70), f32, 4);
    FIELD(arg0, f32, 8) = (f32)FIELD((frame + 0x70), f32, 8);
    return var_s2;
}


s32 F2_func_007E3A20(u8 *arg0) {
    u8 frame[0x20];

    FIELD((frame + 0x10), f32, 0) = FIELD(arg0, f32, 0x38);
    FIELD((frame + 0x10), f32, 4) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD((frame + 0x10), f32, 8) = (f32)FIELD(arg0, f32, 0x40);
    if (FIELD(arg0, u16, 0x106E) != 0) {
        return 0;
    }
    if (F2_func_007E37F0((f32 *)(frame + 0x10)) == NULL) {
        return 0;
    }
    return ((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < 0x32;
}


s32 F2_func_007E4B20(u8 *arg1, s32 a1) {
    if ((FIELD(a1, u16, 0x28) == 0) && (func_00583E30(FIELD(a1, u8, 2))->unk15[1] != 0)) {
        return 0;
    }
    if (D_00306590.unk1A == 6) {
        if ((FIELD(a1, u16, 0x28) == 0) && (FIELD(a1, s8, 3) != 0) && (FIELD(a1, u16, 4) == 0x54)) {
            return 0;
        }

        return 1;
    }
    return 1;
}


void F2_func_007E55A0(DrawObjFull *arg0) {
    u8 frame[0x90];
    DrawObjFull *var_v0;
    DrawObjFull *var_v1_4;
    DrawObjFull *var_v1_6;
    DrawObjFull *var_v1_7;
    ItemSlot *temp_v1_2;
    s32 temp_a0;
    s32 var_a4;
    s32 var_a4_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s6;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s64 temp_a0_2;
    s64 var_v1_5;
    s32 temp_a0_3;
    s32 temp_v1;
    u8 *temp_v1_3;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s0;
    s32 var_s4;

    var_s4 = 0;
    temp_a1 = arg0->unkB98;
    var_s0 = 0;
    if (temp_a1 == 3) {
        FIELD((frame + 0x80), s64, 0) = (s64) FIELD(F2_D_007EFF88, s64, 0);
        FIELD((frame + 0x80), f32, 8) = (f32) FIELD(F2_D_007EFF88, f32, 8);
        var_s3 = 0;
        if (*D_003967D6[arg0->unkC88[0]] == 0x195) {
            do {
                var_v1 = var_s3 < 3;
                if (var_s3 == 1) {
                    if (!(arg0->unkBA0 & 1)) {
                        var_v1 = var_s3 < 3;
                        goto block_6;
                    }
                } else {
block_6:
                    var_v1_2 = var_s3 * 2;
                    if (var_v1 == 0) {
                        temp_a0 = arg0->unk546;
                        var_v1_3 = temp_a0 >> 1;
                        if (temp_a0 < 0) {
                            var_v1_3 = (s32) (temp_a0 + 1) >> 1;
                        }
                        if (arg0->unk544 >= var_v1_3) {
                            var_v1_2 = var_s3 * 2;
                            goto block_11;
                        }
                    } else {
block_11:
                        var_s5 = 0;
                        var_v1_4 = arg0;
                        do {
                            temp_a2 = var_v1_4->unkC84[0];
                            if (temp_a2 != 0) {
                                var_s0 = temp_a2;
                                if (D_003967D0[temp_a2].unk6 == FIELD((var_v1_2 + (s32)frame), s16, 0x80)) {
                                    var_s4 = arg0->unkC88[0];
                                    func_00834E60(arg0, var_s4, temp_a2);
                                }
                            }
                            var_s5 += 1;
                            var_v1_4 = (DrawObjFull *)((u8 *)arg0 + var_s5);
                        } while (var_s5 < 4);
                    }
                }
                var_s3 += 1;
            } while (var_s3 < 6);
            goto block_60;
        }
    } else {
        if (temp_a1 == 4) {
            temp_s3 = func_005C14C0(arg0, 0x19AU) & 0xFF;
            if (temp_s3 != 0) {
                var_s2 = 0;
                if (*D_003967F4[temp_s3] > 0) {
                    var_v0 = arg0;
                    do {
                        var_s0 = var_v0->unkC84[0];
                        if ((var_s0 != 0) && (var_s0 != temp_s3)) {
                            temp_v1 = D_003967D0[var_s0].unk6;
                            if (temp_v1 != 0x1C8) {
                                if (((u32) (temp_v1 - 0x1C5) < 2U) || (temp_v1 == 0x2974)) {
                                    goto block_28;
                                }
                            } else {
block_28:
                                func_00834E60(arg0, temp_s3, var_s0);
                            }
                        }
                        var_s2 += 1;
                        var_v0 = (DrawObjFull *)((u8 *)arg0 + var_s2);
                    } while (var_s2 < 4);
                }
            }
            temp_s2 = func_005C14C0(arg0, 0x1C7U) & 0xFF;
            if (temp_s2 != 0) {
                var_s0 = func_005C14C0(arg0, 0x67U) & 0xFF;
                var_v1_5 = (s64)0 << 0x38;
                if (var_s0 != 0) {
                    var_v1_5 = (s64)((s8)(func_00834E60(arg0, temp_s2, var_s0))) << 0x38;
                }
                if ((var_v1_5 >> 0x38) == 0) {
                    var_s0 = func_005C14C0(arg0, 0x19AU) & 0xFF;
                    if (var_s0 != 0) {
                        func_00834E60(arg0, temp_s2, var_s0);
                    }
                }
            }
            var_s2_2 = 0;
            var_v1_6 = arg0;
            do {
                var_s4 = var_v1_6->unkC84[0];
                if ((var_s4 != 0) && (var_s4 != arg0->unkC7C)) {
                    var_s6 = 0;
                    temp_v1_2 = &D_003967D0[var_s4];
                    var_v1_7 = arg0;
                    do {
                        var_s0 = var_v1_7->unkC84[0];
                        if ((var_s0 != 0) && (var_s0 != var_s4)) {
                            var_s5_2 = 0;
                            temp_a0_2 = (s16)(func_00583880(var_s4, var_s0));
                            if ((temp_a0_2 != 0xA) && (temp_a0_2 != 9)) {
                                if ((temp_a0_2 != 6) && (temp_a0_2 != 5)) {
                                    if (temp_a0_2 != 0x11) {

                                    } else {
                                        goto block_55;
                                    }
                                } else if ((temp_v1_2->unk6 == 0x1C3) || (D_003967D0[var_s0 & 0xFF].unk6 == 0x1C3)) {
                                    goto block_55;
                                }
                            } else {
                                temp_a0_3 = temp_v1_2->unk6;
                                if ((temp_a0_3 == 0x1C2) || (temp_a0_3 == 0x1C4)) {
block_55:
                                    var_s5_2 = 1;
                                }
                            }
                            if (var_s5_2 != 0) {
                                func_00834E60(arg0, var_s4, var_s0);
                            }
                        }
                        var_s6 += 1;
                        var_v1_7 = (DrawObjFull *)((u8 *)arg0 + var_s6);
                    } while (var_s6 < 4);
                }
                var_s2_2 += 1;
                var_v1_6 = (DrawObjFull *)((u8 *)arg0 + var_s2_2);
            } while (var_s2_2 < 4);
        }
block_60:
        if (arg0->unkB98 == 7) {
            temp_v1_3 = arg0->unkC88;
            if (arg0->unkC88[0x1C] == 0) {
                var_a4 = 0;
loop_67:
                if (var_a4 < 9) {
                    temp_a3 = FIELD(&temp_v1_3[var_a4], u8, 1);
                    if ((temp_a3 != 0) && (D_003967D0[temp_a3].unk6 == 0x12C)) {
                        var_s4 = temp_a3;
                    } else {
                        var_a4 += 1;
                        goto loop_67;
                    }
                }
                var_a4_2 = 0;
loop_73:
                if (var_a4_2 < 9) {
                    temp_a3_2 = FIELD(&temp_v1_3[var_a4_2], u8, 0x13);
                    if ((temp_a3_2 != 0) && (D_003967D0[temp_a3_2].unk6 == 0x12E)) {
                        var_s0 = temp_a3_2;
                    } else {
                        var_a4_2 += 1;
                        goto loop_73;
                    }
                }
                if ((var_s4 & 0xFF) && (var_s0 & 0xFF)) {
                    func_00834E60(arg0, var_s4, var_s0);
                    func_005C15E0(arg0);
                }
            }
        }
    }
}


void F2_func_007E5A60(DrawObjFull *arg0) {
    DrawObjFull *var_v1;
    s16 temp_a0;
    s32 var_s1;
    s32 var_s4;
    u8 temp_a2;

    u8 temp_s0;

    var_s1 = 0;
    var_v1 = arg0;
    do {
        temp_s0 = var_v1->unkC84[0];
        if ((temp_s0 != 0) && (temp_s0 != arg0->unkC7C)) {
            temp_a0 = (s16)D_003967D0[temp_s0].unk6;
            if ((temp_a0 >= 0x17) && (temp_a0 < 0x1C) && (temp_a0 != 0x17)) {
                var_s4 = 0;
loop_10:
                if (var_s4 < 5) {
                    temp_a2 = func_008360C0(arg0, (var_s4 + 0x101) & 0xFFFF) & 0xFF;
                    if (var_s4 < (temp_a0 - 0x17)) {
                        func_00834E60(arg0, temp_s0, temp_a2);
                    } else {
                        var_s4 += 1;
                        goto loop_10;
                    }
                }
            }
        }
        var_s1 += 1;
        var_v1 = (DrawObjFull *)((u8 *)arg0 + var_s1);
    } while (var_s1 < 4);
}


u8 F2_func_007E6EF0(DrawObjFull *arg0) {
    u8 frame[0x80];
    s32 temp_s3;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0_2;
    u8 temp_a1;
    u8 var_s4;
    u8 var_v0;

    u8 *temp_v1;

    var_s4 = 0;
    var_s2 = -1;
    var_s1 = 0;
    if (arg0->unkBA4 & 0x02000000) {
        return 0;
    }
    if (FIELD(arg0, u16, 0x10BA) & 0x20) {
        return 0;
    }
    temp_s3 = F2_func_007E8870((u8 *)arg0, (frame + 0x78), 8);
    var_a1 = 0;
loop_8:
    temp_v1 = (u8 *)(var_a1 + (s32)frame);
    if (var_a1 < temp_s3) {
        if (FIELD(temp_v1, u8, 0x78) == arg0->unkC7C) {
            FIELD(temp_v1, u8, 0x78) = 0;
        }
        var_a1 += 1;
        goto loop_8;
    }
    var_v0_2 = 0 & 0xFF;
    if (arg0->unk1077 == 2) {
        var_s4 = F2_func_007E7060(arg0, (s32) (frame + 0x78), temp_s3) & 0xFF;
        var_v0_2 = var_s4 & 0xFF;
    }
    var_v0 = var_s4;
    if (var_v0_2 == 0) {
        var_s0 = 0;
        while (var_s0 < temp_s3) {
            temp_a1 = FIELD((var_s0 + (s32)frame), u8, 0x78);
            if ((temp_a1 != 0) && ((s32)D_003967D0[temp_a1].unk6 < 0x190)) {
                temp_v1_2 = func_00836150(arg0, temp_a1) & 0xFF;
                if (temp_v1_2 >= (var_s1 & 0xFF)) {
                    var_s1 = temp_v1_2;
                    var_s2 = var_s0;
                }
            }
            var_s0 += 1;
        }
        if (var_s2 >= 0) {
            var_s4 = FIELD((var_s2 + (s32)frame), u8, 0x78);
        }
        var_v0 = var_s4;
    }
    return var_v0;
}


u8 F2_func_007E7060(DrawObjFull *arg0, s32 arg1, s32 arg2) {
    u8 frame[0xB0];
    s32 temp_s7;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s2;
    s32 var_s5;
    s32 var_s6;
    s32 var_s6_2;
    s32 var_s6_3;
    u16 temp_v1_2;
    u16 temp_v1_6;
    u8 *temp_s6;
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_v0;
    u8 temp_v0_2;

    u8 *temp_v0_3;

    var_s2 = 0xFF;
    if ((arg0->unkB98 == 3) || (arg0->unkB98 == 7)) {
        if (!(D_00476DD0->unkBA0 & 8) && (D_00476DD0->unkB9B == 2) && (D_00476DD0->unk544 > 0)) {
            var_s6_3 = -1;
            if ((f32)D_00476DD0->unk544 < (((f32)D_00476DD0->unk546 * *D_006E6EE4) / 100.0f)) {
                var_s1 = 0;
                while (var_s1 < arg2) {
                    temp_a1 = FIELD((arg1 + var_s1), u8, 0);
                    if (temp_a1 != 0) {
                        temp_v1_2 = D_003967D0[temp_a1].unk6;
                        if (temp_v1_2 != 0x12C) {
                            if (((u32)(temp_v1_2 - 0x12F) < 4) || (temp_v1_2 == 0x134) || (temp_v1_2 == 0x136) || (temp_v1_2 == 0x135)) {
                                goto block_14;
                            }
                        } else {
block_14:
                            temp_v1_3 = func_00836150(D_00476DD0, temp_a1) & 0xFF;
                            if (temp_v1_3 < (var_s2 & 0xFF)) {
                                var_s2 = temp_v1_3;
                                var_s6_3 = var_s1;
                            }
                        }
                    }
                    var_s1 += 1;
                }
                if (var_s6_3 >= 0) {
                    return FIELD((arg1 + var_s6_3), u8, 0);
                }
                goto block_20;
            }
        }
block_20:
        var_s6_2 = -1;
        if (D_00476DD0->unkBA0 & 1) {
            var_s1_2 = 0;
            while (var_s1_2 < arg2) {
                temp_a1_2 = FIELD((arg1 + var_s1_2), u8, 0);
                if (temp_a1_2 != 0) {
                    switch (D_003967D0[temp_a1_2].unk6) {
                    case 0x134:
                    case 0x13A:
                    case 0x12D:
                        temp_v1_5 = func_00836150(D_00476DD0, temp_a1_2) & 0xFF;
                        if (temp_v1_5 < (var_s2 & 0xFF)) {
                            var_s2 = temp_v1_5;
                            var_s6_2 = var_s1_2;
                        }
                        break;
                    }
                }
                var_s1_2 += 1;
            }
            if (var_s6_2 >= 0) {
                return FIELD((arg1 + var_s6_2), u8, 0);
            }
            goto block_33;
        }
block_33:
        var_s6 = -1;
        if (arg0->unkBA0 & 2) {
            var_s1_3 = 0;
            while (var_s1_3 < arg2) {
                temp_a1_3 = FIELD((arg1 + var_s1_3), u8, 0);
                if ((temp_a1_3 != 0) && ((temp_v1_6 = D_003967D0[temp_a1_3].unk6, (temp_v1_6 == 0x137)) || (temp_v1_6 == 0x135))) {
                    temp_v1_7 = func_00836150(D_00476DD0, temp_a1_3) & 0xFF;
                    if (temp_v1_7 < (var_s2 & 0xFF)) {
                        var_s2 = temp_v1_7;
                        var_s6 = var_s1_3;
                    }
                }
                var_s1_3 += 1;
            }
            if (var_s6 >= 0) {
                return FIELD((arg1 + var_s6), u8, 0);
            }
            goto block_45;
        }
        goto block_45;
    }
block_45:
    temp_s7 = F2_func_007E8870((u8 *)D_00476DD0, (frame + 0xA8), 8);
    var_s1_4 = 0;
loop_52:
    temp_v0_3 = (u8 *)(var_s1_4 + (s32)frame);
    if (var_s1_4 >= temp_s7) {
        var_s1_5 = 0;
        FIELD((frame + 0x90), u128, 0) = (u128)FIELD(F2_D_007EFFE0, u128, 0);
        FIELD((frame + 0x90), s64, 0x10) = (s64)FIELD(F2_D_007EFFE0, s64, 0x10);
loop_57:
        if (var_s1_5 >= 3) {
            var_s5 = -1;
            var_s1_6 = 0;
loop_64:
            temp_s6 = (u8 *)(arg1 + var_s1_6);
            if (var_s1_6 < arg2) {
                temp_a0 = *temp_s6;
                if ((temp_a0 != 0) && (func_00583EA0(temp_a0, 0x10) != 0)) {
                    temp_v1_8 = func_00836150(D_00476DD0, *temp_s6) & 0xFF;
                    if (temp_v1_8 < (var_s2 & 0xFF)) {
                        var_s2 = temp_v1_8;
                        var_s5 = var_s1_6;
                    }
                }
                var_s1_6 += 1;
                goto loop_64;
            }
            return ((var_s5 >= 0) ? FIELD((arg1 + var_s5), u8, 0) : 0);
        }
        temp_v0_2 = ((s32 (*)(DrawObjFull *, s32, s32, u8)) D_0083A1D0[FIELD((var_s1_5 + ((arg0->unkB98 * 3) + (s32)frame)), s8, 0x90)])(arg0, arg1, arg2, arg0->unkB98) & 0xFF;
        if (temp_v0_2 != 0) {
            return temp_v0_2;
        }
        var_s1_5 += 1;
        goto loop_57;
    }
    temp_a0_2 = FIELD(temp_v0_3, u8, 0xA8);
    if (((s32)temp_a0_2 > 0) && (func_00583EA0(temp_a0_2, 1) != 0) && !(func_00836490(D_00476DD0, FIELD(temp_v0_3, u8, 0xA8)) & 0xFF)) {
        temp_v0 = func_00836490(arg0, FIELD(temp_v0_3, u8, 0xA8)) & 0xFF;
        if (temp_v0 != 0) {
            return temp_v0;
        }
    }
    var_s1_4 += 1;
    goto loop_52;
}


s64 F2_func_007E85E0(DrawObjFull *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1_2;
    s32 var_s0;
    s64 var_s1;
    s64 var_s2;
    u16 temp_v1;

    u8 temp_a1;

    var_s2 = 0;
    var_s1 = -1;
    var_s0 = 0xFF;
    while (var_s2 < arg2) {
        temp_a1 = FIELD((arg1 + var_s2), u8, 0);
        if ((temp_a1 != 0) && ((temp_v1 = D_003967D0[temp_a1].unk6, (((u32)(temp_v1 - 0x1A2) < 2) != 0)) || (temp_v1 == 0x1A4))) {
            temp_v1_2 = func_00836150(arg0, temp_a1) & 0xFF;
            if (temp_v1_2 < (var_s0 & 0xFF)) {
                var_s0 = temp_v1_2;
                var_s1 = (s8)(var_s2);
            }
        }
        var_s2 += 1;
    }
    return var_s1;
}


s64 F2_func_007E8790(DrawObjFull *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1_2;
    s32 var_s0;
    s64 var_s1;
    s64 var_s2;
    u16 temp_v1;

    u8 temp_a1;

    var_s2 = 0;
    var_s1 = -1;
    var_s0 = 0xFF;
    while (var_s2 < arg2) {
        temp_a1 = FIELD((arg1 + var_s2), u8, 0);
        if (temp_a1 != 0) {
            temp_v1 = D_003967D0[temp_a1].unk6;
            if (((s32)temp_v1 >= 0xF) && ((s32)temp_v1 < 0x13)) {
                temp_v1_2 = func_00836150(arg0, temp_a1) & 0xFF;
                if (temp_v1_2 < (var_s0 & 0xFF)) {
                    var_s0 = temp_v1_2;
                    var_s1 = (s8)(var_s2);
                }
            }
        }
        var_s2 += 1;
    }
    return var_s1;
}


s32 F2_func_007E8870(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_v0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 *var_v0_2;

    u8 *var_v0_3;

    var_s0 = 0;
    if (arg2 > 0) {
        memset(arg1, 0, (u32)arg2);
    }
    var_a0 = 0;
    var_v0_2 = arg0;
    do {
        temp_v1 = FIELD(var_v0_2, u8, 0xC94);
        if (temp_v1 != 0) {
            FIELD(((u8 *)(u8 *)arg1 + var_s0), u8, 0) = temp_v1;
            var_s0 += 1;
        }
        var_a0 += 1;
        var_v0_2 = (u8 *)(u8 *)arg0 + var_a0;
    } while (var_a0 < 4);
    var_v0 = var_s0;
    if (FIELD(arg0, u8, 0xBB0) == 6) {
        var_a0_2 = 0;
        var_v0_3 = arg0;
        do {
            temp_v1_2 = FIELD(var_v0_3, u8, 0xC99);
            if (temp_v1_2 != 0) {
                FIELD(((u8 *)(u8 *)arg1 + var_s0), u8, 0) = temp_v1_2;
                var_s0 += 1;
            }
            var_a0_2 += 1;
            var_v0_3 = (u8 *)(u8 *)arg0 + var_a0_2;
        } while (var_a0_2 < 4);
        var_v0 = var_s0;
    }
    return var_v0;
}


s32 F2_func_007E8930(s32 arg1, s32 a1) {
    f32 var_f0;
    f32 var_f1;
    s32 temp_a1;
    s32 var_v0;

    u32 temp_v1;

    temp_a1 = a1 & 0xFF;
    var_v0 = 0xFF;
    if (*D_003967F4[temp_a1] <= 0) {
        return 0xFF;
    }
    switch ((*D_003967D6[temp_a1])) {
    case 0xF:
        if (((f32)D_00476DD0->unk544 / (f32)D_00476DD0->unk546) <= F2_D_002492A4) {
            return 8;
        }
        return var_v0;
    case 0x10:
        if (D_00476DD0->unkBA0 & 2) {
            return 7;
        }

        return var_v0;
    case 0x11:
        if (D_00476DD0->unkBA0 & 1) {
            return 9;
        }

        return var_v0;
    case 0x12:
        temp_v1 = D_006E6C70[D_00476DD0->unkB98];
        if ((s32)temp_v1 >= 0) {
            var_f1 = (f32)temp_v1;
        } else {
            var_f1 = 2.0f * (f32)((temp_v1 >> 1) | (temp_v1 & 1));
        }
        if (D_00476DD0->unkBAC >= 0) {
            var_f0 = (f32)D_00476DD0->unkBAC;
        } else {
            var_f0 = 2.0f * (f32)(((u32)D_00476DD0->unkBAC >> 1) | (D_00476DD0->unkBAC & 1));
        }
        if (!((var_f0 / var_f1) <= F2_D_00249154)) {
            var_v0 = 0xA;
        }

        return var_v0;
    default:
        return 0xFF;
    }
}


s32 F2_func_007E8AD0(DrawObjFull *arg0, s32 arg1) {
    s32 var_v0;

    u8 var_v0_2;

    var_v0 = 0;
    if (*D_003967F4[arg1 & 0xFF] > 0) {
        return 0;
    }
    if (D_00476DD0->unkBA0 & 2) {
        var_v0_2 = func_005C14C0(arg0, 0x137);
        goto block_8;
    }
    if (((f32)D_00476DD0->unk544 / (f32)D_00476DD0->unk546) <= F2_D_002492A4) {
        var_v0_2 = func_005C14C0(arg0, 0x136);
        goto block_8;
    }
    if (D_00476DD0->unkBA0 & 1) {
        var_v0_2 = func_005C14C0(arg0, 0x13A);
block_8:
        var_v0 = var_v0_2 & 0xFF;
    }
    return var_v0;
}


s32 F2_func_007E8BA0(u8 *arg0, s32 arg1, u8 *arg2) {
    u8 frame[0x70];
    ItemSlot *temp_a2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a4;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 var_a5;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    u16 temp_a1;
    u16 temp_v1;
    u32 temp_v0;
    u32 temp_v0_2;

    u8 temp_a3;

    temp_v1 = *D_003967D6[arg1 & 0xFF];
    var_s3 = 0;
    var_s2 = 3;
    var_s1 = 0;
    switch (temp_v1) {
    case 0x136:
        var_s0 = 0xF;
        if (((f32)D_00476DD0->unk544 / (f32)D_00476DD0->unk546) <= F2_D_002492A4) {
            var_s1 = 1 & 0xFF;
        }
        var_v0 = var_s1 | 2;
        if (((f32)FIELD(arg0, s16, 0x540) / (f32)FIELD(arg0, s16, 0x542)) <= F2_D_002492A4) {
block_32:
            var_s1 = var_v0 & 0xFF;
        }
        break;
    case 0x137:
        var_s0 = 0x10;
        if (D_00476DD0->unkBA0 & 2) {
            var_s1 = 1 & 0xFF;
        }
        var_v0 = var_s1 | 2;
        if (FIELD(arg0, s32, 0xBB8) & 2) {
            goto block_32;
        }
        break;
    case 0x13A:
        var_s0 = 0x11;
        if (D_00476DD0->unkBA0 & 1) {
            var_s1 = 1 & 0xFF;
        }
        var_v0 = var_s1 | 2;
        if (FIELD(arg0, s32, 0xBB8) & 1) {
            goto block_32;
        }
        break;
    case 0x13C:
        temp_v0 = D_006E6C70[D_00476DD0->unkB98];
        var_s0 = 0x12;
        if ((s32)temp_v0 >= 0) {
            var_f1 = (f32)temp_v0;
        } else {
            var_f1 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
        }
        if (D_00476DD0->unkBAC >= 0) {
            var_f0 = (f32)D_00476DD0->unkBAC;
        } else {
            var_f0 = 2.0f * (f32)(((u32)D_00476DD0->unkBAC >> 1) | (D_00476DD0->unkBAC & 1));
        }
        if (!((var_f0 / var_f1) <= F2_D_00249154)) {
            var_s1 = 1 & 0xFF;
        }
        temp_v0_2 = D_006E6C70[FIELD(arg0, u8, 0xBB0)];
        if ((s32)temp_v0_2 >= 0) {
            var_f1_2 = (f32)temp_v0_2;
        } else {
            var_f1_2 = 2.0f * (f32)((temp_v0_2 >> 1) | (temp_v0_2 & 1));
        }
        temp_v0_3 = FIELD(arg0, s32, 0xBC4);
        if (temp_v0_3 >= 0) {
            var_f0_2 = (f32)temp_v0_3;
        } else {
            var_f0_2 = 2.0f * (f32)(((u32)temp_v0_3 >> 1) | (temp_v0_3 & 1));
        }
        var_v0 = var_s1 | 2;
        if (!((var_f0_2 / var_f1_2) <= 0.5f)) {
            goto block_32;
        }
        break;
    }
    temp_v0_4 = F2_func_007E8870(arg0, (frame + 0x68), 8);
    temp_a4 = var_s0 & 0xFFFF;
    var_a5 = 0;
loop_46:
    if (var_a5 < temp_v0_4) {
        if ((FIELD(frame, u8, 0x68) != 0) && (temp_a3 = FIELD((var_a5 + (s32)frame), u8, 0x68), temp_a2 = &D_003967D0[temp_a3], temp_a1 = temp_a2->unk6, (((s32)temp_a1 < 0xF) == 0)) && ((s32)temp_a1 < 0x13)) {
            temp_v1_2 = var_s2 & 0xFF;
            if (temp_a2->unk24 == 0) {
                *arg2 = temp_a3;
                var_s2 = 0;
            } else {
                if ((temp_v1_2 >= 2) && (temp_a4 == temp_a1)) {
                    *arg2 = temp_a3;
                    var_s2 = 1;
                } else if ((temp_v1_2 >= 3) && (temp_a4 != temp_a1)) {
                    *arg2 = temp_a3;
                    var_s2 = 2;
                }
                var_a5 += 1;
                goto loop_46;
            }
        } else {
            var_a5 += 1;
            goto loop_46;
        }
    }
    switch ((var_s2 & 0xFF)) {
    case 0:
        var_s3 = 1 & 0xFF;
        if ((var_s1 & 0xFF) == 2) {
block_72:
            var_s3 = 0;
        }
        break;
    case 1:
        switch ((*D_003967D6[*arg2])) {
        case 0xF:
            var_s3 = 1 & 0xFF;
            if ((var_s1 & 0xFF) == 2) {
                goto block_72;
            }
            break;
        case 0x10:
            var_s3 = 1 & 0xFF;
            if (var_s1 & 0xFF & 2) {
                goto block_72;
            }
            break;
        case 0x11:
            var_s3 = 1 & 0xFF;
            if (var_s1 & 0xFF & 2) {
                goto block_72;
            }
            break;
        case 0x12:
            var_s3 = 1 & 0xFF;
            if ((var_s1 & 0xFF) == 2) {
                goto block_72;
            }
            break;
        }
        break;
    case 2:
        var_s3 = 1;
        if ((var_s1 & 0xFF) == 2) {
            goto block_72;
        }
        break;
    }
    return var_s3;
}


s32 F2_func_007E9040(DrawObjFull *arg0, u8 arg1, s64 arg2) {
    DrawObjFull *var_v0_2;
    DrawObjFull *var_v0_4;
    s32 var_s5;
    s32 var_s6;
    s64 temp_a0;
    s64 temp_s0;
    s64 temp_v1;
    s64 var_s1;
    s64 var_s2;
    s64 var_v0;
    s64 var_v0_3;
    s64 var_v1;

    u8 var_s0;

    var_s2 = 0;
    temp_s0 = (s16)(func_005C1C50(arg0));
    if (arg0->unkB98 == 6) {
        var_v0 = (s16)(func_005C1CD0(arg0, arg1 & 0xFF));
    } else {
        var_v0 = 0;
    }
    if (!(arg1 & 0xFF)) {
        return 0;
    }
    temp_v1 = (s16)(((s16)(var_v0)));
    temp_a0 = (s16)(temp_s0);
    var_s1 = 0;
    if ((temp_a0 + temp_v1) <= 0) {
        var_s0 = 0;
        var_s6 = 0;
        var_v0_2 = arg0;
        do {
            if ((var_v0_2->unkC84[0] != 0) && ((s32)func_00583E30(var_v0_2->unkC84[0])->unk15[0] <= 0) && ((func_00836150(arg0, var_v0_2->unkC84[0]) & 0xFF) > 0)) {
                var_s0 = var_v0_2->unkC84[0];
                var_s1 = 1;
            }
            var_s6 += 1;
            var_v0_2 = (DrawObjFull *)((u8 *)arg0 + var_s6);
        } while (var_s6 < 4);
        var_v0_3 = (s64)var_s1 << 0x38;
        if (arg0->unkB98 == 6) {
            var_s5 = 0;
            var_v0_4 = arg0;
            do {
                if ((var_v0_4->unkC88[1] != 0) && ((s32)func_00583E30(var_v0_4->unkC88[1])->unk15[0] <= 0) && ((func_00836150(arg0, var_v0_4->unkC88[1]) & 0xFF) > 0)) {
                    var_s0 = var_v0_4->unkC88[1];
                    var_s1 = 2;
                }
                var_s5 += 1;
                var_v0_4 = (DrawObjFull *)((u8 *)arg0 + var_s5);
            } while (var_s5 < 4);
            var_v0_3 = (s64)var_s1 << 0x38;
        }
        var_v1 = (s64)0 << 0x38;
        if ((var_v0_3 >> 0x38) != 0) {
            if (func_005C1430(arg0, var_s0) == 0) {
                func_005815C0(var_s0);
                var_s2 = (s8)(var_s1);
            }
            goto block_27;
        }
    } else {
        if (temp_a0 > 0) {
            var_s2 = 1;
        } else if (temp_v1 > 0) {
            var_s2 = 2;
        }
block_27:
        var_v1 = (s64)var_s2 << 0x38;
    }
    switch ((var_v1 >> 0x38)) {
    case 1:
        func_005C1A60(arg0, arg1);
        if (((s16)(arg2)) > 0) {
            func_00562630((s16)arg2);
        }
        return 1;
    case 2:
        func_005C1AC0(arg0, arg1);
        if (((s16)(arg2)) > 0) {
            func_00562630((s16)arg2);
        }
        return 1;
    default:
        return 0;
    }
}


void F2_func_007E9290(DrawObjFull *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_v1;
    s32 var_v1_2;

    s32 var_v1_3;

    FIELD(D_008534C0, s8, 0) = 0;
    if (arg0->isNpc != 0) {
        func_0064F690(0, (s16)arg0->kind);
        func_00825DB0(arg0, 0);
        arg0->unk105B = 0xFF;
        arg0->unk1064 = 0;
        arg0->unkFF1 = 0;
        FIELD(arg0, s8, 0x10BC) = 0;
        FIELD(arg0, s8, 0x10BD) = 0;
        FIELD(arg0, s8, 0x10BE) = 0;
        FIELD(arg0, s16, 0x10C0) = 0;
        FIELD(arg0, s16, 0x10C2) = 0;
        FIELD(arg0, s16, 0x109C) = 0xFFFF;
        FIELD(arg0, s8, 0x10A3) = 0;
        arg0->unk1072 = 0x3C;
        arg0->unk1034 = 0;
        FIELD(arg0, s32, 0x10C4) = -1;
        FIELD(arg0, s16, 0x10BA) = 0;
        arg0->unk1077 = FIELD((D_00476DD0->unkB98 + (F2_D_007F1E70 + (arg0->unkB98 * 8))), u8, 0);
        if (D_00306590.unkC != 0) {
            temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 7200) + 0x1C20;
            var_v1 = temp_v0 >> 1;
            if (temp_v0 < 0) {
                var_v1 = (s32)(temp_v0 + 1) >> 1;
            }
        } else {
            var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 7200) + 0x1C20;
        }
        FIELD(arg0, s16, 0x10B2) = (s16)var_v1;
        if (D_00306590.unkC != 0) {
            temp_v0_2 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0xE10;
            var_v1_2 = temp_v0_2 >> 1;
            if (temp_v0_2 < 0) {
                var_v1_2 = (s32)(temp_v0_2 + 1) >> 1;
            }
        } else {
            var_v1_2 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0xE10;
        }
        FIELD(arg0, s16, 0x10D4) = (s16)var_v1_2;
        if (D_00306590.unkC != 0) {
            temp_v0_3 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 420) + 0xB4;
            var_v1_3 = temp_v0_3 >> 1;
            if (temp_v0_3 < 0) {
                var_v1_3 = (s32)(temp_v0_3 + 1) >> 1;
            }
        } else {
            var_v1_3 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 420) + 0xB4;
        }
        FIELD(arg0, s16, 0x106E) = (s16)var_v1_3;
        func_00823340(arg0, 0);
        func_0082A690(arg0, 0);
        F2_func_007E97D0((u8 *)arg0, 0, 0, 0, 0, 0);
    }
}


void F2_func_007E94E0(DrawObjFull *arg0, s32 arg1) {
    u8 temp_a1;

    temp_a1 = arg0->unk105B;
    if (arg0->unk1E2 != D_00306590.unk1C) {
        arg0->unk105B = 1;
        if (!(temp_a1 & 0xFF)) {
            arg0->unk1060 = 0x1C2;
            if (!(arg0->unkBA0 & 0x40)) {
                func_0082C640(arg0);
            }
            func_0082BE00(arg0);
        }
    } else {
        arg0->unk105B = 0;
        if ((temp_a1 & 0xFF) == 1) {
            if (arg1 == 0) {
                if (!(arg0->unkBA0 & 0x40)) {
                    func_0082C640(arg0);
                }
                func_00637240(arg0, (s32)arg0->unk54F);
            } else {
                func_0082A6A0(arg0, (u16)temp_a1);
            }
        }
    }
    if (arg1 == 1) {
        func_006CCDA0(arg0);
        if (arg0->unk105A == 1) {
            func_0082A690(arg0, 0);
        }
    }
    arg0->unk1064 = 1;
    arg0->unk103A = 0;
    arg0->unkBD0 = 0;
    arg0->unkBA0 &= 0xD7FFE7FF;
    arg0->unk548 &= ~1;
    arg0->unkB90 = 0.0f;
    arg0->unk520 = 0;
    func_00635950(arg0);
}


void F2_func_007E9620(void) {
    s32 temp_a1_2;
    s32 var_s2;
    s32 var_v1;
    u8 *temp_a1;
    u8 *temp_a0;

    u8 *temp_s1;

    var_s2 = 0;
    var_v1 = 0 * 0x10;
    do {
        temp_s1 = (u8 *)D_00476DD0 + ((var_v1 + var_s2) << 8);
        FIELD(temp_s1, s8, 0x10A2) = 0;
        FIELD(temp_s1, s8, 0x1095) = 0;
        FIELD(temp_s1, s8, 0x1094) = 0;
        if (FIELD(temp_s1, u8, 0x1092) != FIELD(temp_s1, u8, 0x1091)) {
            FIELD(temp_s1, s8, 0x10A2) = 1;
        }
        FIELD(temp_s1, u8, 0x1092) = (u8)FIELD(temp_s1, u8, 0x1091);
        FIELD(temp_s1, u8, 0x108B) = (u8)FIELD(temp_s1, u8, 0x54B);
        FIELD(temp_s1, u8, 0x1099) = (u8)FIELD(temp_s1, u8, 0x1098);
        FIELD(temp_s1, u8, 0x109B) = (u8)FIELD(temp_s1, u8, 0x109A);
        FIELD(temp_s1, u8, 0x1098) = func_005C6170(var_s2);
        FIELD(temp_s1, u8, 0x109A) = func_005C6240(var_s2);
        temp_a1 = &F2_D_007F1370[(D_00476DD0->unkB98 * 9) + (FIELD(temp_s1, u8, 0xBB0) * 0x48)];
        if (temp_a1[FIELD(D_00476DD0, u8, 0x1098)] != 0) {
            FIELD(temp_s1, s8, 0x1094) = 1;
        }
        if (FIELD(&temp_a1[D_00476DD0->unk107E], u8, 4) != 0) {
            FIELD(temp_s1, s8, 0x1094) = 1;
        }
        if (((D_00476DD0->unkBA0 & 1) || (D_00476DD0->unkBA0 & 2)) && (FIELD(temp_a1, u8, 8) != 0)) {
            FIELD(temp_s1, s8, 0x1094) = 1;
        }
        temp_a0 = F2_D_007F1320 + (FIELD(temp_s1, u8, 0xBB0) * 9);
        if (FIELD(((u8 *)temp_a0 + FIELD(temp_s1, u8, 0x1098)), u8, 0) != 0) {
            FIELD(temp_s1, s8, 0x1095) = 1;
        }
        if (FIELD(((u8 *)temp_a0 + FIELD(temp_s1, u8, 0x109A)), u8, 4) != 0) {
            FIELD(temp_s1, s8, 0x1095) = 1;
        }
        temp_a1_2 = FIELD(temp_s1, s32, 0xBB8);
        if (((temp_a1_2 & 1) || (temp_a1_2 & 2)) && (FIELD(temp_a0, u8, 8) != 0)) {
            FIELD(temp_s1, s8, 0x1095) = 1;
        }
        var_s2 += 1;
        var_v1 = var_s2 * 0x10;
    } while (var_s2 < 8);
}


void F2_func_007E97D0(u8 *arg0, u8 arg1, u32 arg5, s32 a3, s32 a4, s32 a5) {
    s32 temp_v1;
    s32 var_a3;
    s32 var_a5;
    s32 var_v0;
    u8 *var_a4;
    u8 var_a6;

    u8 *temp_a1;

    var_a5 = a5;
    var_a6 = 0x309;
    var_a4 = F2_D_007F23C0;
    var_a3 = 0;
loop_4:
    temp_v1 = FIELD(var_a4, s32, 0);
    if (temp_v1 != -1) {
        if (temp_v1 == D_00306590.unk1A) {
            var_a5 = FIELD(var_a4, s32, 8);
            var_a3 = FIELD(var_a4, s32, 4);
        } else {
            var_a4 += 0xC;
            goto loop_4;
        }
    }
    if (var_a3 == 0) {
        var_a6 = 0;
    }
    if (arg1 >= (u32)var_a5) {
        var_a6 = 0;
    }
    var_v0 = var_a6 * 8;
    if (var_a6 == 0x309) {
        var_a6 = FIELD((var_a3 + D_00476DD0->unkB98 + (arg1 << 6) + (FIELD(arg0, u8, 0xBB0) * 8)), u8, 0);
        if (var_a6 >= 0x57) {
            var_a6 = 0;
        }
        var_v0 = var_a6 * 8;
    }
    FIELD(arg0, u8, 0x1083) = arg1;
    FIELD(arg0, u8, 0x100C) = var_a6;
    temp_a1 = F2_D_007F0000 + ((var_v0 - var_a6) * 8);
    FIELD(arg0, u8 *, 0x10D8) = temp_a1;
    memcpy((u8 *)(u8 *)arg0 + 0x10DC, temp_a1, 8);
    memset((u8 *)(u8 *)arg0 + 0x10E4, 0, 8);
    memset((u8 *)(u8 *)arg0 + 0x10EC, 0, 8);
}


void F2_func_007E98E0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 temp_v1;
    s32 var_v1;
    u32 var_s1;
    u8 *var_a1;
    u8 temp_v1_2;
    u8 var_s0;

    u8 *var_a2;

    var_a1 = D_008391A0;
    var_a2 = NULL;
    var_s0 = 0;
loop_4:
    temp_v1 = FIELD(var_a1, s32, 0);
    if (temp_v1 != -1) {
        if (temp_v1 == D_00306590.unk1A) {
            var_a2 = FIELD(var_a1, u8 *, 4);
        } else {
            var_a1 += 8;
            goto loop_4;
        }
    }
    var_s1 = 0;
    if (var_a2 != NULL) {
loop_11:
        temp_v1_2 = FIELD(var_a2, u8, 0);
        if (temp_v1_2 != 0xFF) {
            if ((temp_v1_2 == D_00306590.unk1C) && (FIELD(var_a2, u8, 1) == D_00306590.unk1E)) {
                var_s0 = FIELD(var_a2, u8, 2);
            } else {
                var_a2 = (u8 *)((u8 *)var_a2 + 7);
                goto loop_11;
            }
        }
        var_s1 = 0;
    }
    var_v1 = 0 * 0x10;
    do {
        F2_func_007E97D0((u8 *)D_00476DD0 + ((var_v1 + var_s1) << 8), var_s0, 0, 0, 0, 0);
        var_s1 += 1;
        var_v1 = var_s1 * 0x10;
    } while (var_s1 < 3);
}


void F2_func_007E99D0(DrawObjFull *arg0) {
    s32 var_a1;

    u8 *temp_a0;

    var_a1 = 0;
    arg0->ctrl.cur = 0;
    arg0->ctrl.pressed = 0;
    arg0->ctrl.prev[0] = 0;
    do {
        temp_a0 = (u8 *)arg0 + (var_a1 * 8);
        var_a1 += 1;
        FIELD(temp_a0, s16, 0xFA8) = 0;
        FIELD(temp_a0, s16, 0xFAA) = 0;
        FIELD(temp_a0, s16, 0xFAC) = 0;
        FIELD(temp_a0, s16, 0xFAE) = 0;
    } while (var_a1 < 2);
    arg0->unkFF2[0] = 1;
    arg0->unkFF2[1] = 0;
    FIELD(arg0, s8, 0x10BC) = 0;
    if ((D_00306590.unk10[2] == 0) && (arg0->unkFF1 == 0) && (arg0->unkBD0 == 0) && (D_0048BF60.unkBD == 0) && !(arg0->unkBA0 & 0x40)) {
        F2_func_007E9AD0(arg0);
        if (FIELD(arg0, u16, 0x10BA) & 0x800) {
            arg0->unk54A |= 4;
        }
        func_008232F0(arg0);
        if (arg0->unk105B != 0) {
            func_0082BE60(arg0);
            return;
        }
        func_0082A6D0(arg0);
    }
}


void F2_func_007E9AD0(DrawObjFull *arg0) {
    u8 frame[0xA0];
    s16 *var_v0_2;
    Relation *temp_s6;
    Thing *temp_a6_2;
    s32 temp_a0_2;
    s32 temp_v1_17;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a4;
    s32 var_t5;
    s32 var_t7;
    s8 *temp_a6_3;
    s32 temp_a6_4;
    s32 var_s5;
    s32 var_t4;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    u32 var_s1;
    u8 *var_s4;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a5;
    s32 temp_a6;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_t6;
    s32 var_v0;
    u8 *temp_a3;

    var_s1 = -1U;
    if (arg0->kind == 1) {
        var_s4 = D_00478F90;
    } else {
        var_s4 = D_00477EB0;
    }
    arg0->unk100C = func_00825B80(arg0, arg0->unk38, 0);
    if (arg0->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = func_00829B70(arg0, D_0084E0A0);
        if (func_00823B90(arg0) == 0) {
            FIELD(frame, f32, 0x90) = 0.0f;
            FIELD(frame, f32, 0x94) = 0.0f;
            FIELD(frame, f32, 0x98) = 100.0f;
            func_00191590((f32 *)(frame + 0x90), func_00191950((u32) (u16) arg0->unk92));
            FIELD(frame, f32, 0x90) += arg0->unk38[0];
            FIELD(frame, f32, 0x94) += 10.0f + arg0->unk38[1];
            FIELD(frame, f32, 0x98) += arg0->unk38[2];
            if (func_00549860(arg0->unk38, (frame + 0x90), 0x1FFFF, 0, (frame + 0x9C)) != 0) {
                FIELD(arg0, u32, 0x10CC) = (u32) (FIELD(arg0, u32, 0x10CC) + 1);
                if ((u32) FIELD(arg0, u32, 0x10CC) >= 0x96U) {
                    FIELD(arg0, u32, 0x10CC) = 0U;
                    func_0082A690(arg0, 0U);
                    func_00823340(arg0, 0U);
                }
            } else {
                goto block_9;
            }
        } else {
block_9:
            FIELD(arg0, u32, 0x10CC) = 0U;
        }
        if (arg0->unk54F == 8) {
            func_0082A690(arg0, 0U);
            func_00823340(arg0, 0U);
        }
    } else {
        D_0023C264 = 0;
        FIELD(arg0, u32, 0x10CC) = 0U;
    }
    FIELD(arg0, u8, 0x10A1) = 0U;
    if ((arg0->unk1E2 == FIELD(var_s4, u16, 0x1E2)) && (FIELD(arg0, u16, 0x10A8) == 0)) {
        var_v0 = 2;
        if (FIELD(var_s4, u16, 0x10A8) != 0) {
            goto block_18;
        }
        var_v0 = 1;
        if (!(D_00386110[arg0->kind][D_00476DD0->kind].dist <= D_00386110[FIELD(var_s4, u8, 3)][D_00476DD0->kind].dist)) {
block_18:
            FIELD(arg0, u8, 0x10A1) = var_v0;
        }
    }
    if (arg0->unk1078 == 0) {
        memset((frame + 0x80), 0, 8U);
    } else {
        memcpy((frame + 0x80), (const void *)(FIELD(arg0, s32, 0x10D8) + 0x28), 8U);
    }
    if (arg0->unk1079 == 0) {
        memset((frame + 0x88), 0, 8U);
    } else {
        memcpy((frame + 0x88), (const void *)(FIELD(arg0, s32, 0x10D8) + 0x30), 8U);
    }
    var_a1 = 0;
    var_v0_2 = (s16 *)(frame + 0x0);
    do {
        temp_a0 = FIELD(((u8 *)var_v0_2 + 0x80), u8, 8);
        temp_v1 = FIELD(var_v0_2, u8, 0x80);
        if ((s32) temp_v1 >= (s32) temp_a0) {
            FIELD(((u8 *)arg0 + var_a1), u8, 0x10EC) = temp_v1;
        } else {
            FIELD(((u8 *)arg0 + var_a1), u8, 0x10EC) = temp_a0;
        }
        var_a1 += 1;
        var_v0_2 = (s16 *)(var_a1 + (s32)frame);
    } while (var_a1 < 8);
    if (D_00476DD0->unkBA0 & 8) {
        arg0->unk10C0[4] = 0x32;
    }
    temp_a1 = arg0->kind;
    if ((D_00386110[temp_a1][D_00476DD0->kind].dist < (f32) 0x5DC) && (arg0->unk108A == 0) && (FIELD(D_00476DD0, u8, 0x10A2) != 0)) {
        switch (D_00476DD0->unk1075) {
        case 1:
            if (!(arg0->unkBA0 & 8)) {
                var_s1 = 0xA;
            }
            break;
        case 3:
            if ((FIELD(arg0, u8, 0x10A1) != 2) && !(arg0->unkBA0 & 8)) {
                var_s1 = 0x12;
            }
            break;
        case 9:
        case 10:
            if (temp_a1 == (D_00476DD0->unk1075 - 8)) {
                FIELD(arg0, u16, 0x10A8) = 0x12CU;
                FIELD(var_s4, u16, 0x10A8) = 0U;
            }
            break;
        case 2:
            temp_v1_2 = FIELD(arg0, u8, 0x10A1);
            if (temp_v1_2 != 2) {
                if (temp_v1_2 == 0) {
                    if (!(arg0->unkBA0 & 8)) {
                        var_s1 = 5;
                    }
                    if (F2_func_007EA580((u8 *)arg0, (u8 *)D_00476DD0, 0) != 0) {
                        arg0->unk1088 = F2_D_007F1310[arg0->unkB98];
                        FIELD(arg0, s8, 0x10A3) = 1;
                        memcpy(&arg0->unk10B8[4], (const void *)(FIELD(arg0, s32, 0x10D8) + 8), 8U);
                    }
                }
block_70:
                arg0->unk108A = 0x5A;
            }
            break;
        case 4:
            temp_v0 = FIELD(arg0, u8, 0x10A1);
            if (temp_v0 != 2) {
                if (temp_v0 == 0) {
                    var_s1 = 6;
                    if (F2_func_007EA580((u8 *)arg0, (u8 *)D_00476DD0, 2) != 0) {
                        arg0->unk1088 = F2_D_007F1310[arg0->unkB98];
                        FIELD(arg0, s8, 0x10A3) = 1;
                        memcpy(&arg0->unk10B8[4], (const void *)(FIELD(arg0, s32, 0x10D8) + 0x18), 8U);
                    }
                }
                goto block_70;
            }
            break;
        case 5:
            if (FIELD(arg0, u8, 0x10A1) != 2) {
                if (!(arg0->unkBA0 & 8)) {
                    var_s1 = 7;
                }
                if (F2_func_007EA580((u8 *)arg0, (u8 *)D_00476DD0, 1) != 0) {
                    arg0->unk1088 = F2_D_007F1310[arg0->unkB98];
                    FIELD(arg0, s8, 0x10A3) = 1;
                    memcpy(&arg0->unk10B8[4], (const void *)(FIELD(arg0, s32, 0x10D8) + 0x10), 8U);
                }
                goto block_70;
            }
            break;
        case 8:
            temp_v1_3 = FIELD(arg0, u8, 0x10A1);
            if (temp_v1_3 != 2) {
                if (temp_v1_3 == 0) {
                    if (!(arg0->unkBA0 & 8)) {
                        var_s1 = 8;
                    }
                    if (F2_func_007EA580((u8 *)arg0, (u8 *)D_00476DD0, 3) != 0) {
                        arg0->unk1088 = F2_D_007F1310[arg0->unkB98];
                        FIELD(arg0, s8, 0x10A3) = 1;
                        memcpy(&arg0->unk10B8[4], (const void *)(FIELD(arg0, s32, 0x10D8) + 0x20), 8U);
                    }
                }
                goto block_70;
            }
            break;
        }
    }
    if (arg0->unk1088 == 0) {
        memset(&arg0->unk10B8[4], 0, 8U);
    }
    var_t6 = 0;
    var_a1_2 = 0;
    var_t4 = -1;
    while (D_003840E0[arg0->kind][var_a1_2] != 0xFF) {
        var_t6 += 1;
        var_a1_2 += 1;
    }
    var_t5 = 3;
    var_a4 = 0;
    arg0->unk1083 = arg0->unk1082;
    arg0->unk1082 = var_t6;
    while (var_a4 < (s32) var_t6) {
        temp_a6 = arg0->kind;
        temp_a5 = D_003840E0[temp_a6][var_a4];
        temp_a6_2 = &D_003FFCA0[temp_a5];
        temp_s6 = &D_00385490[temp_a6][temp_a6_2->index];
        if (((u8) temp_s6->hidden == 0) && ((u8) temp_s6->unk7 == 0) && !(temp_a6_2->unkC94 & 0x200)) {
            var_t7 = 0;
            temp_a6_3 = D_00838D60[D_00839AB0[temp_a6_2->kind]];
loop_88:
            if (var_t7 < 3) {
                if ((s32) temp_s6->dist < (temp_a6_3[var_t7] * 0x64)) {
                    if (var_t7 < var_t5) {
                        var_s5 = temp_a6_3[3];
                        var_t5 = var_t7;
                        var_t4 = temp_a5 & 0xFF;
                    } else if (var_t5 == var_t7) {
                        temp_a6_4 = temp_a6_3[3];
                        if (var_s5 < temp_a6_4) {
                            var_t5 = var_t7;
                            var_t4 = temp_a5 & 0xFF;
                            var_s5 = temp_a6_4;
                        }
                    }
                } else {
                    var_t7 += 1;
                    goto loop_88;
                }
            }
        }
        var_a4 += 1;
    }
    arg0->unk106D = arg0->unk106C;
    arg0->unk106E = var_t4;
    arg0->unk106C = (u8) var_t5;
    memset(&arg0->unk10C8[4], 0, 8U);
    var_a2 = 0;
    do {
        temp_a3 = (u8 *)arg0 + var_a2;
        temp_a1_2 = FIELD(temp_a3, u8, 0x10F4);
        var_a2 += 1;
        FIELD(temp_a3, u8, 0x10F4) = (u8) (temp_a1_2 + FIELD(temp_a3, u8, 0x10DC));
        FIELD(temp_a3, u8, 0x10F4) = (u8) (FIELD(temp_a3, u8, 0x10F4) + FIELD(temp_a3, u8, 0x10E4));
        FIELD(temp_a3, u8, 0x10F4) = (u8) (FIELD(temp_a3, u8, 0x10F4) + FIELD(temp_a3, u8, 0x10EC));
    } while (var_a2 < 8);
    arg0->unk10C8[7] += F2_D_0024AB60[arg0->unk106C];
    if (FIELD(arg0, s32, 0x10C4) != -1) {
        if (!(func_005C14C0(arg0, FIELD(arg0, u16, 0x10C8)) & 0xFF)) {
            FIELD(arg0, s32, 0x10C4) = -1;
        } else {
            FIELD((FIELD(arg0, s32, 0x10C4) + (u8 *)arg0), s8, 0x10F4) = 0xFF;
        }
    }
    if (FIELD(arg0, u16, 0x10BA) & 0x10) {
        goto block_106;
    }
    if ((D_00476DD0->unk54F == 0x15) && (D_00476DD0->act[2] == 0xA) && (D_00476DD0->unk1E2 == arg0->unk1E2)) {
        if ((FIELD(arg0, u8, 0x10A1) == 0) && (FIELD(var_s4, u16, 0x1010) != 0xB) && (FIELD(arg0, u8, 0x10A0) == 0)) {
            FIELD(arg0, u8, 0x10A0) = 1U;
        }
    } else {
block_106:
        FIELD(arg0, u8, 0x10A0) = 0U;
    }
    temp_v1_4 = arg0->unk1072;
    if (temp_v1_4 != 0) {
        arg0->unk1072 = temp_v1_4 - 1;
    } else {
        arg0->unk1072 = 0x3C;
        if (var_s1 == -1U) {
            var_s1 = 9;
        }
    }
    temp_a0_2 = arg0->unkBA4;
    if (temp_a0_2 & 0x200000) {
        var_s1 = 0;
    }
    if (temp_a0_2 & 0x400000) {
        var_s1 = 1;
    }
    if (arg0->unk54F == 0xB0) {
        if ((arg0->unkB1E == 6) && (arg0->unk107B == 1)) {
            var_s1 = 0x13;
        }
    }
    if (var_s1 != -1U) {
        func_00823090(arg0, var_s1);
    }
    temp_v1_5 = FIELD(arg0, u16, 0x10C0);
    if (temp_v1_5 != 0) {
        FIELD(arg0, u16, 0x10C0) = (u16) (temp_v1_5 - 1);
        if (FIELD(arg0, u16, 0x10C0) == 0) {
            FIELD(arg0, u8, 0x10BC) = (u8) FIELD(arg0, u8, 0x10BD);
            FIELD(arg0, u8, 0x10BD) = (u8) FIELD(arg0, u8, 0x10BE);
            FIELD(arg0, u16, 0x10C0) = (u16) FIELD(arg0, u16, 0x10C2);
            FIELD(arg0, u8, 0x10BE) = 0U;
            FIELD(arg0, u16, 0x10C2) = 0U;
        }
    }
    temp_v1_6 = arg0->unk1088;
    if (temp_v1_6 != 0) {
        arg0->unk1088 = temp_v1_6 - 1;
    } else {
        FIELD(arg0, s8, 0x10A3) = 0;
    }
    temp_v1_7 = arg0->unk108A;
    if (temp_v1_7 != 0) {
        arg0->unk108A = temp_v1_7 - 1;
    }
    temp_v1_8 = FIELD(arg0, u16, 0x10A8);
    if (temp_v1_8 != 0) {
        FIELD(arg0, u16, 0x10A8) = (u16) (temp_v1_8 - 1);
    }
    temp_v1_9 = FIELD(arg0, u16, 0x10AA);
    if (temp_v1_9 != 0) {
        FIELD(arg0, u16, 0x10AA) = (u16) (temp_v1_9 - 1);
    }
    temp_v1_10 = arg0->unk109A;
    if (temp_v1_10 != 0) {
        arg0->unk109A = temp_v1_10 - 1;
    }
    temp_v1_11 = FIELD(arg0, u16, 0x10B2);
    if (temp_v1_11 != 0) {
        FIELD(arg0, u16, 0x10B2) = (u16) (temp_v1_11 - 1);
    }
    temp_v1_12 = FIELD(arg0, u16, 0x10B8);
    if (temp_v1_12 != 0) {
        FIELD(arg0, u16, 0x10B8) = (u16) (temp_v1_12 - 1);
    }
    temp_v1_13 = FIELD(arg0, u16, 0x10D4);
    if (temp_v1_13 != 0) {
        FIELD(arg0, u16, 0x10D4) = (u16) (temp_v1_13 - 1);
    }
    temp_v1_14 = FIELD(arg0, u16, 0x10D6);
    if (temp_v1_14 != 0) {
        FIELD(arg0, u16, 0x10D6) = (u16) (temp_v1_14 - 1);
    }
    temp_v1_15 = FIELD(arg0, u16, 0x106E);
    if (temp_v1_15 != 0) {
        FIELD(arg0, u16, 0x106E) = (u16) (temp_v1_15 - 1);
    }
    temp_v1_16 = arg0->unk1070;
    if (temp_v1_16 != 0) {
        arg0->unk1070 = temp_v1_16 - 1;
    }
    if (FIELD(arg0, u16, 0x109C) != arg0->unk1E2) {
        FIELD(arg0, u16, 0x109C) = 0xFFFFU;
    }
    temp_v1_17 = arg0->unk1060;
    if (temp_v1_17 != 0) {
        arg0->unk1060 = temp_v1_17 - 1;
    }
}


s32 F2_func_007EA580(u8 *arg0, u8 *arg1, s32 arg2) {
    f32 var_f1;
    s32 temp_v1;
    s32 var_a0;
    s32 var_f0;

    s32 var_s3;

    var_f1 = (f32)FIELD(((arg2 * 3) + ((FIELD(arg1, u8, 0xBB0) * 0xC) + &F2_D_007F15E0[FIELD(arg0, u8, 0x1093)])), s8, 0);
    if (arg2 == 3) {
        var_a0 = 0;
        if (FIELD(arg0, u16, 0x1E2) == FIELD(arg0, u16, 0x109C)) {
            var_a0 = 1;
        }
        var_f0 = (s32)var_f1;
        if (var_a0 != 0) {
            return 0;
        }
        goto block_10;
    }
    if (FIELD(arg0, u8, 0x1094) != 0) {
        var_f1 *= F2_D_0024925C;
    }
    if (FIELD(arg0, u8, 0x1095) != 0) {
        var_f1 *= F2_D_00249238;
    }
    var_f0 = (s32)var_f1;
block_10:
    var_s3 = 0;
    if (var_f0 >= 0x64) {
        goto block_16;
    }
    if (var_f1 <= 0.0f) {
    } else {
        temp_v1 = func_001ADEF0(1) & 0xFFFF;
        if ((temp_v1 != 0) && (var_f0 >= (temp_v1 % 100))) {
block_16:
            var_s3 = 1;
        }
    }
    if (var_s3 != 0) {
        return 1;
    }
    if (arg2 == 3) {
        FIELD(arg0, u16, 0x109C) = (u16)FIELD(arg0, u16, 0x1E2);
    }
    return 0;
}


s32 F2_func_007EC750(DrawObjFull *arg0) {
    if (arg0->unkFFC[0] == 0) {
        arg0->unkFFC[0]++;
        func_0082A690(arg0, 4);
    }
    if (arg0->unkFF8 == 0) {
        func_00823090(arg0, 0x10);
        if (arg0->unk1096 != 0) {
            if (func_00823780(arg0) != 0) {
                return 1;
            }
            func_00823340(arg0, 0);
            
            return 0;
        }
        func_00823340(arg0, 0);

        return 0;
    }
    return 0;
}


s32 F2_func_007EC8F0(DrawObjFull *arg0) {
    u8 frame[0x60];
    f32 temp_f21;
    f32 var_f20;
    s32 temp_v0;
    s32 var_s1;
    s32 var_v1;

    s8 temp_v1_2;

    temp_f21 = D_00386110[arg0->kind][D_00476DD0->kind].dist;
    if (D_00306590.unkC != 0) {
        temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0xE10;
        var_v1 = temp_v0 >> 1;
        if (temp_v0 < 0) {
            var_v1 = (s32)(temp_v0 + 1) >> 1;
        }
    } else {
        var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 1800) + 0xE10;
    }
    FIELD(arg0, s16, 0x10D4) = (s16)var_v1;
    var_s1 = 0;
    switch (arg0->unkFFC[3]) {
    default:
        if (!(D_00476DD0->unkBA0 & 8)) {
            var_s1 = 1;
        }
        var_f20 = 80.0f;
block_23:
        if (arg0->unk1E2 != D_00476DD0->unk1E2) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            func_00823340(arg0, 0);
            func_0082A690(arg0, 0);
        } else {
            switch (arg0->unkFFC[0]) {
            case 0:
                arg0->unk1000[0] = 0x12C;
                if (temp_f21 <= var_f20) {
                    arg0->unkFFC[0] = 2;
                    func_00823090(arg0, 0xD);
                    func_0082A690(arg0, 7);
                    arg0->unk1008[3] = arg0->unkFFC[3];
                    goto block_47;
                }
                arg0->unkFFC[0] += 1;
                FIELD((frame + 0x50), f32, 0) = D_00476DD0->unk38[0];
                FIELD((frame + 0x50), f32, 4) = (f32)D_00476DD0->unk38[1];
                FIELD((frame + 0x50), f32, 8) = (f32)D_00476DD0->unk38[2];
                if (func_00826850(arg0, (f32 *)(frame + 0x50), (s32)D_00476DD0->unk1E2) == -1) {
                    func_00823340(arg0, 0);
                } else {
                    func_0082A690(arg0, 2);
                default:
block_47:
                    if (func_00823980(arg0, 0xFBE) != 0) {
                        var_s1 = 1;
                    }
                    if (arg0->unk1000[0] == 0) {
                        var_s1 = 1;
                    } else {
                        arg0->unk1000[0]--;
                    }
                    if (D_00476DD0->unk1E2 != arg0->unk1E2) {
                        var_s1 = 1;
                    }
                    if (var_s1 != 0) {
                        func_0082A690(arg0, 0);
                        func_00823340(arg0, 0);
                    }
                }
                break;
            case 1:
                arg0->unk105A = func_00826BD0(arg0);
                temp_v1_2 = arg0->unk105A;
                if (temp_v1_2 < 0) {
                    func_0082A690(arg0, 0);
                    func_00823340(arg0, 0);
                } else {
                    if (temp_f21 <= var_f20) {
                        arg0->unkFFC[0] += 1;
                        func_00823090(arg0, 0xD);
                        func_0082A690(arg0, 7);
                        arg0->unk1008[3] = arg0->unkFFC[3];
                    } else if ((temp_v1_2 == 1) && (arg0->unkFF8 == 0)) {
block_46:
                        arg0->unkFFC[0] = 0;
                    }
                    goto block_47;
                }
                break;
            case 2:
                if (!(temp_f21 <= var_f20)) {
                    goto block_46;
                }
                goto block_47;
            }
        }
        break;
    case 1:
        if ((D_00476DD0->unk54F != 0x30) || !(D_00476DD0->unkBA4 & 0x01000000)) {
            var_s1 = 1;
        }
        var_f20 = 80.0f;
        goto block_23;
    case 2:
        if (D_00476DD0->unk54F != 0x25) {
            var_s1 = 1;
        }
        var_f20 = 100.0f;
        goto block_23;
    case 3:
        if (D_00476DD0->unkB9B != 2) {
            var_s1 = 1;
        }
        if (arg0->unk54F == 0x16) {
            func_00823340(arg0, 2);
        } else {
            var_f20 = 80.0f;
            goto block_23;
        }
        break;
    }
    return 0;
}


s32 F2_func_007ECFC0(DrawObjFull *arg0) {
    u8 frame[0x60];
    f32 temp_f20;
    s32 temp_v0;
    s32 var_s1;
    s32 var_v1;
    s64 temp_a2;
    s8 temp_a0;
    s8 temp_v1_2;
    u16 temp_v0_5;
    u8 *temp_v0_3;

    u8 *temp_v0_4;

    var_s1 = 0;
    temp_f20 = D_00386110[arg0->kind][D_00476DD0->kind].dist;
    FIELD(arg0, s16, 0x10AA) = 0;
    if (D_00306590.unkC != 0) {
        temp_v0 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 7200) + 0x1C20;
        var_v1 = temp_v0 >> 1;
        if (temp_v0 < 0) {
            var_v1 = (s32)(temp_v0 + 1) >> 1;
        }
    } else {
        var_v1 = ((s32)(func_001ADEF0(1) & 0xFFFF) % 7200) + 0x1C20;
    }
    FIELD(arg0, s16, 0x10B2) = (s16)var_v1;
    if (func_00823980(arg0, 0x986) != 0) {
        var_s1 = 1;
    }
    if (arg0->unk54F == 0x24 || arg0->unk54F == 0x23 || arg0->unk54F == 0x22 || arg0->unk54F == 0x21) {
        var_s1 = 1;
    }
    if (func_00823C70(arg0, D_00476DD0) != 0) {
        var_s1 = 1;
    }
    if (D_00476DD0->unk1E2 != arg0->unk1E2) {
        var_s1 = 1;
    }
    if ((func_005C1570(arg0, arg0->unk1090_) & 0xFF) == 0xFF) {
        var_s1 = 1;
    }
    if (var_s1 != 0) {
        if (arg0->unk54F == 0x15) {
            arg0->unkFFC[0] = 5;
            if (arg0->unkFF8 == 9) {
                arg0->unk1008[0] = 2;
            }
            goto block_24;
        }
        func_0082A690(arg0, 0);
        func_00823340(arg0, 0);
        return 0;
    }
block_24:
    switch (arg0->unkFFC[0]) {
    case 0:
        arg0->unk1000[0] = 1;
        func_00823090(arg0, 0xE);
    case 1:
        if (temp_f20 <= 200.0f) {
            arg0->unkFFC[0] = 4;
            func_0082A690(arg0, 9);
        } else {
            arg0->unkFFC[0] += 1;
            FIELD((frame + 0x50), f32, 0) = D_00476DD0->unk38[0];
            FIELD((frame + 0x50), f32, 4) = (f32)D_00476DD0->unk38[1];
            FIELD((frame + 0x50), f32, 8) = (f32)D_00476DD0->unk38[2];
            temp_v0_3 = F2_D_008055E0 + (arg0->kind * 0xC);
            FIELD(temp_v0_3, f32, 0) = (f32)FIELD((frame + 0x50), f32, 0);
            FIELD(temp_v0_3, f32, 4) = (f32)FIELD((frame + 0x50), f32, 4);
            FIELD(temp_v0_3, f32, 8) = (f32)FIELD((frame + 0x50), f32, 8);
            temp_a2 = (s8)(func_00825B80(D_00476DD0, (f32 *)(frame + 0x50), 1));
            if (temp_a2 == -1) {
                func_00823340(arg0, 0);
            } else {
                func_00827130((f32 *)(frame + 0x50), (s32)D_00476DD0->unk1E2, (s32)temp_a2);
                if (func_00826850(arg0, (f32 *)(frame + 0x50), (s32)D_00476DD0->unk1E2) == -1) {
                    func_00823340(arg0, 0);
                } else {
                    func_0082A690(arg0, 2);
                }
            }
        }
    default:
        return 0;
    case 2:
        arg0->unk105A = func_00826BD0(arg0);
        temp_v1_2 = arg0->unk105A;
        if (temp_v1_2 < 0) {
            func_0082A690(arg0, 0);
            func_00823340(arg0, 0);
        } else if (temp_f20 <= 200.0f) {
            if (func_00823B90(arg0) == 0) {
                arg0->unkFFC[0] = 4;
                func_0082A690(arg0, 9);
            }
        } else if ((temp_v1_2 == 1) && (arg0->unkFF8 == 0)) {
            arg0->unkFFC[0] += 1;
            temp_v0_4 = F2_D_008055E0 + (arg0->kind * 0xC);
            FIELD((frame + 0x50), f32, 0) = FIELD(temp_v0_4, f32, 0);
            FIELD((frame + 0x50), f32, 4) = (f32)FIELD(temp_v0_4, f32, 4);
            FIELD((frame + 0x50), f32, 8) = (f32)FIELD(temp_v0_4, f32, 8);
            if (func_00826850(arg0, (f32 *)(frame + 0x50), (s32)D_00476DD0->unk1E2) == -1) {
                func_00823340(arg0, 0);
            } else {
                func_0082A690(arg0, 2);
            }
        }
        return 0;
    case 3:
        arg0->unk105A = func_00826BD0(arg0);
        temp_a0 = arg0->unk105A;
        if (temp_a0 < 0) {
            func_0082A690(arg0, 0);
            func_00823340(arg0, 0);
        } else if (temp_f20 <= 200.0f) {
            if (func_00823B90(arg0) == 0) {
                arg0->unkFFC[0] = 4;
                func_0082A690(arg0, 9);
            }
        } else if ((temp_a0 == 1) && (arg0->unkFF8 == 0)) {
            temp_v0_5 = arg0->unk1000[0];
            if (temp_v0_5 == 0) {
                func_00823340(arg0, 0);
            } else {
                arg0->unk1000[0] = temp_v0_5 - 1;
                arg0->unkFFC[0] = 1;
            }
        }
        return 0;
    case 4:
        if (arg0->unk54F == 0x15) {
            arg0->unk1000[0] = 0x96;
            arg0->unkFFC[0] += 1;
        case 5:
            if (arg0->unk1000[0] == 0) {
                arg0->unkFFC[0] += 1;
                arg0->unk1008[0] = 2;
            } else {
                arg0->unk1000[0]--;
            }
        case 6:
            if ((arg0->unk54F != 0x15) && (arg0->unkFF8 == 0)) {
                arg0->unk1096 = 0xF;
                if (func_00823780(arg0) != 0) {
                    return 1;
                }
                func_00823340(arg0, 0);
                return 0;
            }
            return 0;
        }
        return 0;
    }
}


s32 F2_func_007EDB70(DrawObjFull *arg0) {
    if (arg0->unkFFC[0] == 0) {
        arg0->unkFFC[0]++;
        func_0082A690(arg0, 0xB);
    }
    if (arg0->unkFF8 == 0) {
        if ((arg0->unk1096 != 0) && (func_00823780(arg0) != 0)) {
            return 1;
        }
        switch (FIELD(arg0, u16, 0xCBE)) {
        case 0x2B02:
        case 0x3201:
        case 0xA0:
            func_00823340(arg0, 3);
            break;
        default:
        case 0x2CF4:
            func_00823340(arg0, 0);
            break;
        }

        return 0;
    }
    return 0;
}


void F2_func_007EDED0(u8 *arg0, s32 arg1) {
    s32 var_s2;
    s32 var_v1;
    s8 temp_a1;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 var_s0;
    u8 *temp_a0;

    u8 *temp_s1;

    temp_s1 = F2_D_007F1640 + ((arg1 & 0x7F) * 0x23);
    var_s0 = 0;
    if (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) < FIELD(((FIELD(arg0, u8, 0x1093) * 8) + (FIELD(arg0, u8, 0xBB0) + (u8 *)temp_s1)), s8, 0xB)) {
        temp_a1 = FIELD(temp_s1, s8, 0);
        var_s2 = 1;
        if (temp_a1 != 2) {
            if (temp_a1 != 1) {
                var_s2 = 0;
            } else {
                var_s2 = func_001ADEF0(1) & 0xFFFF & 1;
            }
        }
        if (arg1 & 0x80) {
            var_s0 = 9;
            goto block_15;
        }
        temp_v1 = FIELD(((FIELD(arg0, u8, 0x1093) * 3) + (u8 *)temp_s1), u8, 2);
        if (temp_v1 != 0) {
            var_s0 = temp_v1 & 0xFF;
            var_v1 = var_s0 & 0xFF;
            if (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) >= 0x46) {
                temp_v1_2 = FIELD(((FIELD(arg0, u8, 0x1093) * 3) + (u8 *)temp_s1), u8, 3);
                if (temp_v1_2 != 0) {
                    var_s0 = temp_v1_2 & 0xFF;
                    if (((s32)(func_001ADEF0(1) & 0xFFFF) % 100) >= 0x46) {
                        temp_a0 = (FIELD(arg0, u8, 0x1093) * 3) + temp_s1;
                        temp_v1_3 = FIELD(temp_a0, u8, 4);
                        var_s0 = temp_v1_3 & 0xFF;
                        if (temp_v1_3 == 0) {
                            var_s0 = FIELD(temp_a0, u8, 2);
                        }
                    }
                }
                goto block_15;
            }
        } else {
block_15:
            var_v1 = var_s0 & 0xFF;
        }
        if (var_v1 != 0) {
            if (var_s2 != 0) {
                FIELD(arg0, u8, 0x10BD) = 7;
                FIELD(arg0, s16, 0x10C0) = (s16)FIELD(temp_s1, s8, 1);
                FIELD(arg0, u8, 0x10BE) = var_s0;
                FIELD(arg0, s16, 0x10C2) = (s16)((D_00306590.unkC == 0) ? 0x3E : 0x1F);
                return;
            }
            FIELD(arg0, u8, 0x10BD) = var_s0;
            FIELD(arg0, s16, 0x10C0) = (s16)FIELD(temp_s1, s8, 1);
            FIELD(arg0, u8, 0x10BE) = 0;
            FIELD(arg0, s16, 0x10C2) = 0;
        }
    }
}


u8 F2_func_007EE0E0(DrawObjFull *arg0, u8 *arg1) {
    s16 *temp_a3;
    s16 temp_a1;
    s16 temp_v1;
    s16 var_a2;
    s32 var_v1;
    u32 var_a4;

    u32 var_a5;

    temp_a3 = D_006E3850[D_0048BF60.unkBA & 3];
    if (arg1 == NULL) {
        return 0;
    }
    temp_a1 = FIELD(arg1, s16, 0x62);
    var_a4 = 0;
    var_a5 = 0;
    var_a2 = temp_a3[temp_a1];
    var_v1 = 0 * 8;
    do {
        temp_v1 = temp_a3[temp_a1 + var_v1];
        if (((s16)(var_a2)) < temp_v1) {
            var_a2 = temp_v1;
            var_a4 = var_a5;
        }
        var_a5 += 1;
        var_v1 = var_a5 * 8;
    } while (var_a5 < 4);
    return func_005C14C0(arg0, (var_a4 + 0x19E) & 0xFFFF);
}


void func_00834F00(DrawObjFull *obj) {
    u8 frame[0x50];
    s32 var_s0;
    s32 var_s0_2;
    u8 temp_s0;
    u8 temp_s2;

    u8 temp_s2_2;

    if (obj->unkBA0 & 2) {
        temp_s0 = func_008360C0(obj, 0x137) & 0xFF;
        if ((temp_s0 != 0) && (((s8)(func_00581B30(temp_s0, obj))) == 2)) {
            func_005C13D0(obj, temp_s0);
        }
    }
    if (obj->unkBA0 & 1) {
        var_s0 = 0;
        FIELD((frame + 0x40), s64, 0) = (s64)FIELD(D_0083A258, s64, 0);
        FIELD((frame + 0x40), f32, 8) = (f32)FIELD(D_0083A258, f32, 8);
loop_12:
        if (var_s0 < 6) {
            temp_s2 = func_008360C0(obj, FIELD(((((FIELD((D_0083A1B0 + (obj->unkB98 * 4)), u16, 2) & 1) ? 5 - var_s0 : var_s0) * 2) + (s32)frame), u16, 0x40)) & 0xFF;
            if (temp_s2 != 0) {
                if (((s8)(func_00581B30(temp_s2, obj))) == 2) {
                    func_005C13D0(obj, temp_s2);
                }
            } else {
                var_s0 += 1;
                goto loop_12;
            }
        }
    }
    if (!(obj->unkBA4 & 0x1000) && (obj->unkBB6 == 0) && (obj->unkBB8 == 0) && (FIELD(obj, u16, 0xBCE) == 0) && !(func_00636540() < (f32)FIELD((D_0083A1B0 + (obj->unkB98 * 4)), s8, 0))) {
        var_s0_2 = 0;
        FIELD(frame, f32, 0x4C) = F2_D_0024AB5C;
loop_25:
        if (var_s0_2 < 2) {
            temp_s2_2 = func_008360C0(obj, FIELD(((((FIELD((D_0083A1B0 + (obj->unkB98 * 4)), u16, 2) & 2) ? 1 - var_s0_2 : var_s0_2) * 2) + (s32)frame), u16, 0x4C)) & 0xFF;
            if (temp_s2_2 != 0) {
                if (((s8)(func_00581B30(temp_s2_2, obj))) == 2) {
                    func_005C13D0(obj, temp_s2_2);
                }
            } else {
                var_s0_2 += 1;
                goto loop_25;
            }
        }
    }
}


s8 func_00827180(f32 *pos, s32 id, s32 a2) {
    return func_008271A0(pos, 0, id, ((a2 == 1) ? 1 | 2 : 1));
}


s8 func_00825B80(DrawObjFull *obj, f32 *pos, s32 mode) {
    s32 temp_s0;
    s32 var_s1_2;
    s32 var_v0;
    s64 var_s1;

    s64 var_s1_3;

    var_v0 = 2;
    var_s1_2 = 0;
    temp_s0 = obj->unk54F == 0x1A;
    if (mode != 2) {
        var_v0 = 1;
        if (mode != 1) {
            if (obj->unk105B == 0) {
                if (func_00823B90(obj) != 0) {
                    var_s1_2 = 1;
                }
            } else {
                var_s1_2 = 1;
            }
        } else {
            goto block_7;
        }
    } else {
block_7:
        var_s1_2 = var_v0;
    }
    switch (var_s1_2) {
    default:
        var_s1 = (s8)(func_00827180(pos, (s32)obj->unk1E2, temp_s0));
        if (var_s1 < 0) {
            var_s1_3 = (s64)F2_func_007D70C0(pos, (s32)obj->unk1E2, temp_s0) << 0x38;
            goto block_15;
        }
        break;
    case 1:
        var_s1 = (s8)(F2_func_007D70C0(pos, (s32)obj->unk1E2, temp_s0));
        if (var_s1 < 0) {
            obj->unk100C = func_00827180(pos, (s32)obj->unk1E2, temp_s0);
        }
        break;
    case 2:
                var_s1_3 = (s64)func_00827180(pos, (s32)obj->unk1E2, temp_s0) << 0x38;
        block_15:
                var_s1 = var_s1_3 >> 0x38;
        break;
    }
    return (s8)var_s1;
}


s8 func_00833740(DrawObjFull *obj, s32 item, u8 *out) {
    u8 frame[0x110];
    s32 temp_a0_3;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_at;
    s32 var_at_2;
    s32 var_fp;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_8;
    s32 var_v0_9;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_v0_5;
    s64 var_s0_2;
    s64 var_s6_2;
    s32 temp_v1_5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_v0_7;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_v0_7;
    u8 *temp_a1;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_6;
    u8 *temp_v0_8;
    u8 *temp_v0_9;
    u8 *temp_v1_2;
    u8 *var_v0_2;

    temp_v0 = item & 0xFF;
    var_s4 = 0;
    var_s3 = 0;
    var_s2 = 0;
    var_s1 = 0;
    FIELD(frame, s32, 0xA0) = temp_v0;
    FIELD(frame, u8 *, 0xE4) = out;
    if (temp_v0 == 0) {
        goto block_116;
    }
    var_s7 = 4;
    if (obj->unkB98 == 6) {
        var_s7 = 8;
    }
    FIELD(frame, s32, 0xDC) = F2_func_007E8870((u8 *)obj, (frame + 0xE8), 9);
    memset((frame + 0xF0), 0, 9U);
    var_s6 = 0;
loop_13:
    temp_v0_2 = (u8 *)(var_s6 + (s32)frame);
    if (var_s6 < FIELD(frame, s32, 0xDC)) {
        temp_a0 = FIELD(temp_v0_2, u8, 0xE8);
        if (temp_a0 != 0) {
            if ((s32) func_00583E30(temp_a0)->unk15[0] > 0) {
                temp_a0_2 = FIELD(temp_v0_2, u8, 0xE8);
                temp_v0_3 = (u8 *)(var_s1 + (s32)frame);
                var_s1 += 1;
                FIELD(temp_v0_3, u8, 0xF0) = temp_a0_2;
                if (func_00583EA0(temp_a0_2, 0x20000) != 0) {
                    var_v0 = 2;
                } else {
                    var_v0 = 1;
                }
                var_s2 += var_v0;
            } else {
                temp_v0_4 = (u8 *)(var_s4 + (s32)frame);
                var_s4 += 1;
                FIELD(temp_v0_4, u8, 0x100) = (u8) FIELD(temp_v0_2, u8, 0xE8);
            }
        }
        var_s6 += 1;
        goto loop_13;
    }
    temp_v1 = item & 0xFF;
    FIELD(frame, u8, 0x10F) = 0;
    FIELD(frame, u8, 0x10E) = 0;
    if (FIELD(D_003967F8[temp_v1], u16, 0) != 0) {
        var_v0_2 = (u8 *)(var_s1 + (s32)frame);
        if ((s32) *D_003967D6[temp_v1] < 0x2710) {
            if ((s32) func_00583E30(item)->unk15[0] > 0) {
                var_v0_2 = (u8 *)(var_s1 + (s32)frame);
                goto block_18;
            }
            goto block_23;
        }
block_18:
        FIELD(var_v0_2, u8, 0xF0) = item;
        var_s1 += 1;
        if (func_00583EA0(item, 0x20000) != 0) {
            var_v0_3 = 2;
        } else {
            var_v0_3 = 1;
        }
        var_s2 += var_v0_3;
        goto block_54;
    }
block_23:
    if (((s8)(func_00833C90(obj, item))) != 0) {
        FIELD((var_s1 + (s32)frame), u8, 0xF0) = item;
        var_s1 += 1;
        if (func_00583EA0(item, 0x20000) != 0) {
            var_v0_4 = 2;
        } else {
            var_v0_4 = 1;
        }
        var_s2 += var_v0_4;
        goto block_54;
    }
    temp_v0_5 = (s8)(F2_func_007E4960(obj, item, (frame + 0x10F), (frame + 0x10E)));
    FIELD(frame, s32, 0xC0) = (s32) temp_v0_5;
    if (temp_v0_5 == 2) {
        var_at = var_s7 < var_s2;
        if (FIELD(frame, u8, 0x10F) != 0) {
            if (FIELD(frame, u8, 0x10E) != 0) {
                FIELD((var_s1 + (s32)frame), u8, 0xF0) = FIELD(frame, u8, 0x10F);
                if (func_00583EA0(FIELD(frame, u8, 0x10F), 0x20000) != 0) {
                    var_v0_5 = 2;
                } else {
                    var_v0_5 = 1;
                }
                temp_v0_6 = (u8 *)(var_s1 + 1 + (s32)frame);
                var_s1 += 2;
                FIELD(temp_v0_6, u8, 0xF0) = FIELD(frame, u8, 0x10E);
                if (func_00583EA0(FIELD(frame, u8, 0x10E), 0x20000) != 0) {
                    var_v0_6 = 2;
                } else {
                    var_v0_6 = 1;
                }
                var_s2 = var_s2 + var_v0_5 + var_v0_6;
                if (FIELD(frame, s32, 0xA0) != FIELD(frame, u8, 0x10E)) {
                    FIELD((var_s4 + (s32)frame), u8, 0x100) = item;
                    var_s4 += 1;
                }
                var_a0 = 0;
                while (var_a0 < var_s4) {
                    temp_v0_7 = FIELD((var_a0 + (s32)frame), u8, 0x100);
                    var_a1 = var_a0;
                    if (temp_v0_7 == FIELD(frame, u8, 0x10F)) {
                        while (var_a1 < var_s4) {
                            temp_v1_2 = (u8 *)(var_a1 + (s32)frame + 0x100);
                            var_a1 += 1;
                            FIELD(temp_v1_2, u8, 0) = (u8) FIELD(temp_v1_2, u8, 1);
                        }
                        goto block_49;
                    }
                    var_v1 = var_a0;
                    if (temp_v0_7 == FIELD(frame, u8, 0x10E)) {
                        while (var_v1 < var_s4) {
                            temp_a1 = (u8 *)(var_v1 + (s32)frame + 0x100);
                            var_v1 += 1;
                            FIELD(temp_a1, u8, 0) = (u8) FIELD(temp_a1, u8, 1);
                        }
block_49:
                        var_s4 -= 1;
                    }
                    var_a0 += 1;
                }
            }
            goto block_54;
        }
    } else {
        FIELD((var_s4 + (s32)frame), u8, 0x100) = item;
        var_s4 += 1;
block_54:
        var_at = var_s7 < var_s2;
    }
    if ((var_at != 0) && (var_s4 == 0)) {
        var_s2_2 = 0;
        var_s3_2 = -1;
        var_s0 = 0;
        while (var_s0 < var_s1) {
            temp_a1_2 = FIELD((var_s0 + (s32)frame), u8, 0xF0);
            if (temp_a1_2 != 0) {
                temp_v1_3 = func_00836150(obj, temp_a1_2) & 0xFF;
                if (temp_v1_3 >= (var_s2_2 & 0xFF)) {
                    var_s2_2 = temp_v1_3;
                    var_s3_2 = var_s0;
                }
            }
            var_s0 += 1;
        }
        if (var_s3_2 >= 0) {
            temp_v1_4 = FIELD((var_s3_2 + (s32)frame), u8, 0xF0);
            if (FIELD(frame, s32, 0xA0) == temp_v1_4) {
                return 0;
            }
            *FIELD(frame, u8 *, 0xE4) = temp_v1_4;
            return 2;
        }
        return 0;
    }
    FIELD(frame, s32, 0xE0) = var_s4;
    var_fp = 0;
loop_103:
    if (var_s4 <= 0) {
        goto block_104;
    }
    var_v0_7 = 0;
    if (var_fp < 5) {
        var_v0_7 = D_00839D20[obj->unkB98][var_fp];
    }
    temp_a0_3 = var_v0_7 & 0xFF;
    if (temp_a0_3 != 0) {
        if (FIELD(frame, s32, 0xC0) == 2) {
            var_v0_8 = var_s3 & 2;
            if (!(var_s3 & 1)) {
                if ((temp_a0_3 == 1) || (temp_a0_3 == 2)) {
                    var_s3 |= 1;
                    goto block_102;
                }
                var_v0_8 = var_s3 & 2;
                goto block_78;
            }
block_78:
            if ((var_v0_8 == 0) && (temp_a0_3 == 4)) {
                var_s3 |= 2;
                goto block_102;
            }
            goto block_81;
        }
block_81:
        var_s6_2 = (s8)(((s32 (*)())FIELD(&D_0083A1D0[temp_a0_3], s32, -4))(obj, (frame + 0x100), FIELD(frame, s32, 0xE0)));
        goto block_93;
    }
    var_s6_2 = -1;
    FIELD(frame, u8, 0xB0) = 0xFF;
    var_s0_2 = 0;
    while (var_s0_2 < FIELD(frame, s32, 0xE0)) {
        temp_a1_3 = FIELD((var_s0_2 + (s32)frame), u8, 0x100);
        if (temp_a1_3 != 0) {
            temp_v1_5 = func_00836150(obj, temp_a1_3) & 0xFF;
            if (temp_v1_5 < (s32) FIELD(frame, u8, 0xB0)) {
                FIELD(frame, u8, 0xB0) = temp_v1_5;
                goto block_89;
            }
            if ((temp_v1_5 == -1) && (FIELD(frame, u8, 0xB0) == 0xFF)) {
                FIELD(frame, u8, 0xB0) = temp_v1_5;
block_89:
                var_s6_2 = var_s0_2;
            }
        }
        var_s0_2 += 1;
    }
    var_at_2 = var_s4 < 2;
    if (var_s6_2 >= 0) {
block_93:
        var_v0_9 = var_s1 < var_s7;
        if (var_s6_2 >= 0) {
            temp_v0_8 = (u8 *)(var_s6_2 + (s32)frame);
            var_v1_2 = 1;
            if (func_00583EA0(FIELD(temp_v0_8, u8, 0x100), 0x20000) != 0) {
                var_v1_2 = 2;
            }
            if ((var_s1 < var_s7) && (var_s7 >= (var_s2 + var_v1_2))) {
                var_s2 += var_v1_2;
                temp_v0_9 = (u8 *)(var_s1 + (s32)frame);
                var_s4 -= 1;
                var_s1 += 1;
                FIELD(temp_v0_9, u8, 0xF0) = (u8) FIELD(temp_v0_8, u8, 0x100);
                FIELD(temp_v0_8, u8, 0x100) = 0U;
            }
            var_v0_9 = var_s1 < var_s7;
        }
        if ((var_v0_9 != 0) || (var_s2 < var_s7)) {
block_102:
            var_fp += 1;
            goto loop_103;
        }
block_104:
        var_at_2 = var_s4 < 2;
    }
    if (var_at_2 == 0) {
        return 0;
    }
    var_a0_2 = 0;
    if (var_s4 == 0) {
        return 1;
    }
loop_115:
    if (var_a0_2 >= FIELD(frame, s32, 0xE0)) {
block_116:
        return 0;
    }
    temp_v1_6 = FIELD((var_a0_2 + (s32)frame), u8, 0x100);
    if (temp_v1_6 != 0) {
        if (FIELD(frame, s32, 0xA0) == temp_v1_6) {
            return 0;
        }
        *FIELD(frame, u8 *, 0xE4) = temp_v1_6;
        return 2;
    }
    var_a0_2 += 1;
    goto loop_115;
}


s8 func_00833C90(DrawObjFull *obj, u8 item) {
    u8 frame[0x70];
    s32 temp_a5;
    s32 var_a2;
    s32 var_a4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;

    u8 *temp_s0;

    if (func_00583EA0(item, 4) != 0) {
        var_v0 = obj->unkBA0 & 1;
        if (obj->unkBA0 & 2) {
            if (*D_003967D6[item & 0xFF] == 0x137) {
                return 1;
            }
            var_v0 = obj->unkBA0 & 1;
            goto block_5;
        }
block_5:
        if (var_v0 != 0) {
            var_v0_2 = 0;
            FIELD((frame + 0x60), s64, 0) = (s64)FIELD(D_0083A200, s64, 0);
            FIELD((frame + 0x60), f32, 8) = (f32)FIELD(D_0083A200, f32, 8);
loop_13:
            if (var_v0_2 >= 6) {
                goto block_14;
            }
            if (FIELD((D_0083A1B0 + (obj->unkB98 * 4)), u16, 2) & 1) {
                var_v1 = 5 - var_v0_2;
            } else {
                var_v1 = var_v0_2;
            }
            if (D_003967D0[item & 0xFF].unk6 == FIELD(((var_v1 * 2) + (s32)frame), s16, 0x60)) {
                return 1;
            }
            var_v0_2 += 1;
            goto loop_13;
        }
block_14:
        if (!(obj->unkBA4 & 0x1000) && (obj->unkBB6 == 0) && (obj->unkBB8 == 0) && (FIELD(obj, u16, 0xBCE) == 0)) {
            temp_s0 = D_0083A1B0 + (obj->unkB98 * 4);
            if (!(func_00636540() < (f32)FIELD(temp_s0, s8, 0))) {
                var_a2 = 0;
                FIELD(frame, f32, 0x6C) = F2_D_0024AB58;
loop_26:
                if (var_a2 >= 2) {
                    goto block_27;
                }
                if (FIELD(temp_s0, u16, 2) & 2) {
                    var_v0_3 = 1 - var_a2;
                } else {
                    var_v0_3 = var_a2;
                }
                if (D_003967D0[item & 0xFF].unk6 == FIELD(((var_v0_3 * 2) + (s32)frame), s16, 0x6C)) {
                    return 1;
                }
                var_a2 += 1;
                goto loop_26;
            }
        }
block_27:
        temp_a5 = obj->unkB98 * 4;
        if ((100.0f * ((f32)obj->unk544 / (f32)obj->unk546)) <= (f32)FIELD((D_0083A1B1 + temp_a5), s8, 0)) {
            var_a4 = 0;
            FIELD((frame + 0x40), u128, 0) = (u128)FIELD(D_0083A210, u128, 0);
            FIELD((frame + 0x40), f32, 0x10) = (f32)FIELD(D_0083A210, f32, 0x10);
loop_35:
            if (var_a4 >= 0xA) {
                return 0;
            }
            if (FIELD((D_0083A1B0 + temp_a5), u16, 2) & 4) {
                var_v0_4 = 9 - var_a4;
            } else {
                var_v0_4 = var_a4;
            }
            if (D_003967D0[item & 0xFF].unk6 == FIELD(((var_v0_4 * 2) + (s32)frame), s16, 0x40)) {
                return 1;
            }
            var_a4 += 1;
            goto loop_35;
        }

        return 0;
    }
    return 0;
}

#endif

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
#include "model.h"
#include "shot.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#include "zone.h"

ItemInfo *func_00583DD0(ItemSlot *e);
ItemObj *F2_func_00565220(s32 arg0, s32 arg1, s32 arg2);
Shot *F2_func_005521C0(u8 *arg0, u8 *arg1, u8 *arg2, u8 arg3);
Thing *F2_func_0063E0D0(s32 arg0);
extern Slot1468 D_0047F4D0[];
extern Vec3 D_006D6DA0;
extern Vec3 D_006D6EF0;
extern Vec3 D_006D7828;
extern f32 D_00239CD0;
extern f32 D_00239D30;
extern f32 D_00306338[3];
extern f32 D_00395EA4;
extern f32 D_006D7600[][3];
extern f32 D_006D7630[][3];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern f32 D_006E76F0[][4][6];
extern f32 D_006F4DC4[];
extern f32 D_006F4DC8[];
extern f32 F2_D_00718DB0[];
extern s16 D_0048BF18[8];
extern s16 F2_D_003B31FC[];
extern s16 F2_D_007183E8[];
extern s16 F2_D_00718860[];
extern s32 D_0023BD8C;
extern s32 D_0023BED8;
extern s32 D_00386410[];
extern s32 D_00387650;
extern s32 D_0038765C;
extern s32 D_00387660;
extern s32 D_00387F50[];
extern s32 D_003AEF58;
extern s32 D_003AEF5C;
extern s32 D_003AEF60;
extern s32 D_003AEF64;
extern s32 D_003AEF68;
extern s32 D_003AEF6C[];
extern s32 D_003AEF78;
extern s32 D_006D67BC;
extern s32 D_006D67C0;
extern s32 D_006D67C4;
extern s32 F2_D_00249C34;
extern s32 F2_D_00249C38;
extern s32 F2_D_00249C3C;
extern s32 F2_D_007186C0[];
extern s32 F2_D_007186E0[];
extern s32 F2_D_0071881C;
extern s32 F2_D_007188F0[];
extern s32 F2_D_0073039C[][7];
extern s64 F2_D_002497B0;
extern s8 D_0048BF50[];
extern u16 D_003967D6[][0x1E];
extern u16 D_0048AFB0[][6];
extern u16 D_0048AFB4[][6];
extern u16 D_0048AFB6[][6];
extern u16 F2_D_00491190[][8];
extern u8 D_0023A888[];
extern u8 D_0023A8F0[];
extern u8 D_00387F54[];
extern u8 D_003AEF50[];
extern u8 D_003AEF51;
extern u8 D_003AEF52[];
extern u8 D_003AEF53;
extern u8 D_003AEF54[];
extern u8 D_003AEF74;
extern u8 D_003AEF75[];
extern u8 D_003AEF76;
extern u8 D_003B2290[];
extern u8 D_004747C1[];
extern u8 D_004747C2[];
extern u8 D_00476DC5[];
extern u8 D_0048AEA9[];
extern u8 D_0048AFB2[];
extern u8 D_0048AFBA[];
extern u8 D_0048BF00[];
extern u8 D_006D57D0[];
extern u8 D_006D5818[];
extern u8 D_006D6D60[];
extern u8 D_006D6D70[];
extern u8 D_006D6DB0[];
extern u8 D_0070E2A0[];
extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern u8 F2_D_002497A8[];
extern u8 F2_D_002497B8[];
extern u8 F2_D_002497B9[];
extern u8 F2_D_00308096;
extern u8 F2_D_00389120[];
extern u8 F2_D_00389560[];
extern u8 F2_D_00389890[];
extern u8 F2_D_003B31F7[];
extern u8 F2_D_00479736[];
extern u8 F2_D_00491188[];
extern u8 F2_D_007186A0[][4];
extern u8 F2_D_007186B0[];
extern u8 F2_D_00718718[];
extern u8 F2_D_00718728[];
extern u8 F2_D_00718738[];
extern u8 F2_D_00718880[];
extern u8 F2_D_007188C0[];
extern u8 F2_D_00718ED0[];
extern u8 F2_D_00719550[];
extern u8 F2_D_0071E000[];
extern u8 F2_D_007517D0[];
extern u8 F2_D_007517F0[];
extern u8 F2_D_00751898[];
extern u8 F2_D_007518A0[];
extern u8 F2_D_007518E0[];
extern u8 F2_D_007518EC[];
extern u8 F2_D_00751960[];
extern u8 F2_D_00751970[];
extern u8 F2_D_0075197C[];
f32 func_00191B50(f32 y, f32 x);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_0067DAF0(u8 area);
s16 func_00584910(u8 i);
s32 F2_func_00543FD0(s32 arg0, s32 arg1);
s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2);
s32 F2_func_00586F60(u8 *arg0, s32 arg1);
s32 F2_func_00587F40(ItemSlot *arg0, u8 *arg1);
s32 F2_func_0058B600(void);
s32 F2_func_0058D7B0(Thing *arg0);
s32 F2_func_0058DCB0(u8 *arg0);
s32 F2_func_00596B10(u8 *arg0, s32 arg1, s32 arg2);
s32 F2_func_0059B090(DrawObjFull *arg0, u8 *arg1);
void F2_func_005A00B0(void *);
void F2_func_005A0250(void *);
void F2_func_005A0720(void *);
void F2_func_005A0960(void *);
void F2_func_005A11B0(void *);
void F2_func_005A1530(void *);
void F2_func_005A19E0(void *);
void F2_func_005A1C60(void *);
void F2_func_005A1EA0(void *);
void F2_func_005A2130(void *);
void F2_func_005A33A0(void *);
s32 F2_func_0068ABA0(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_0068ACB0(s32 arg0, s32 arg1);
s32 F2_func_00713FD0(s32 *arg0, s32 *arg1);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001AAB10(void *s);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_001D04D0(s32 id);
f32 func_003400C0(u16);
f32 func_00340100(u16);
s32 func_005409B0(u32 n);
s32 func_00540A10(s32 n);
s32 func_00540F40(s16 weapon, u8 item);
s32 func_005562F0(DrawObjFull *o);
s32 func_00562C80(u16 who, u8 item);
s32 func_00571BF0(Job *j, DrawObjFull *o);
s32 func_005765B0(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_00583550(u8 slot, f32 *pos, s16 *turn);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_00584150(DrawObjFull *o, u16 slot);
s32 func_00584580(u8 item, DrawObjFull *o);
s32 func_005846A0(u8 i, s16 id);
s32 func_00589B70(Job *j, s8 last, s32 letgo);
s32 func_00589C90(void);
s32 func_0058DB50(DrawObjFull *o, s32 to, s32 near);
s32 func_005C1430(DrawObjFull *o, u8 slot);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0062D6A0(DrawObjFull *o);
s32 func_0062E0F0(DrawObjFull *obj);
s32 func_00635970(DrawObjFull *o);
s32 func_0064EC30(s32 n);
s32 func_0064ED10(s32 n, s32 who);
s32 func_0067E9C0(DrawObjFull *o, u8 item);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_005870F0(u8 *arg0, u8 *arg1);
s8 func_00574F30(Job *j, s8 yes, s8 no);
s8 func_005816C0(u8 ia, u8 ib);
s8 func_00581A00(u8 i, DrawObjFull *obj);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_00581CE0(ItemSlot *e, DrawObjFull *o);
s8 func_00582040(ItemSlot *e, DrawObjFull *o);
s8 func_00582210(ItemSlot *e, DrawObjFull *o);
s8 func_00582B30(ItemSlot *a, ItemSlot *b);
s8 func_00582CB0(ItemSlot *a, ItemSlot *b, s32 arg);
s8 func_00584800(u8 i);
s8 func_005859B0(s8 who, u8 *list, s32 n);
s8 func_00585C20(s8 who, u8 item);
s8 func_00585DA0(s8 who);
s8 func_0058F720(u16 i, void *c);
s8 func_005902F0(f32 *pos, s8 range);
u16 func_0055D060(DrawObjFull *o, u16 m);
u16 func_005A6840(DrawObjFull *o, u8 how);
u16 func_0062DAE0(DrawObjFull *o, s32 mask, s32 b, f32 dist);
u32 func_001918C0(f32 rad);
u8 func_0054D5A0(f32 *pos, s16 dir, Zone *z, f32 *to);
u8 func_00580E50(Thing *t, f32 speed);
u8 func_00585920(u8 room, u16 id);
u8 func_005C14C0(DrawObjFull *o, u16 id);
void *func_00561270(ItemSlot *e);
void *func_0058E3B0(void *c, u8 n);
void *func_00590BF0(s32 a);
void *func_00595710(void *a);
void *func_00595AE0(void *a);
void *func_00631920(u8 type, u8 n);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001B4500(s32 arg0);
void F2_func_005440F0(u8 *arg0, u8 *arg1);
void F2_func_00585B80(s32 arg0, s32 arg1);
void F2_func_0058A460(s32 arg0);
void F2_func_0058A4D0(u8 *arg1, u8 *arg2, s32 a2);
void F2_func_0058A5D0(u8 *arg0, s32 arg1, u8 *arg2);
void F2_func_0058A830(s32 arg0);
void F2_func_0058A920(s32 arg0);
void F2_func_0058A9A0(s32 arg0);
void F2_func_0058AA70(s32 arg0);
void F2_func_0058AB30(u8 *arg0, s32 arg1);
void F2_func_0058B640(Thing *arg0);
void F2_func_0058B7E0(Thing *arg0);
void F2_func_0058B9D0(Thing *arg0);
void F2_func_0058BA50(Thing *arg0);
void F2_func_0058BB30(Thing *arg0);
void F2_func_0058BCD0(Thing *arg0);
void F2_func_0058BD70(Thing *arg0);
void F2_func_0058BF60(Thing *arg0);
void F2_func_0058C260(Thing *arg0);
void F2_func_0058C310(Thing *arg0);
void F2_func_0058C3C0(Thing *arg0);
void F2_func_0058C590(Thing *arg0);
void F2_func_0058C710(Thing *arg0);
void F2_func_0058C850(Thing *arg0);
void F2_func_0058C9F0(Thing *arg0);
void F2_func_0058CCC0(Thing *arg0);
void F2_func_0058D080(Thing *arg0);
void F2_func_0058D260(u8 *arg0);
void F2_func_0058D2D0(Thing *arg0);
void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_0058D640(u8 *arg0);
void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0);
void F2_func_0058DA60(Thing *arg0);
void F2_func_0058DAC0(u8 *arg0);
void F2_func_0058DBF0(u8 *arg0);
void F2_func_0058DD90(u8 *arg0);
void F2_func_0058E210(Job *arg0);
void F2_func_0058E220(Job *arg0);
void F2_func_0058E230(Job *arg0);
void F2_func_0058F560(s32 arg0, s32 arg1);
void F2_func_0058FA30(Job *arg0);
void F2_func_0058FD10(s32 arg0);
void F2_func_0058FD90(u8 *arg0);
void F2_func_0058FF80(u8 *arg0, DrawObjFull *arg1);
void F2_func_00590440(Job *arg0);
void F2_func_00590640(s32 a0);
void F2_func_005906B0(DrawObjFull *arg0);
void F2_func_00590760(DrawObjFull *arg0);
void F2_func_0059E430(DrawObjFull *arg0);
void F2_func_0059F2C0(DrawObjFull *arg0);
void F2_func_0068FCB0(void *arg0, s32 arg1);
void F2_func_006FC1D0(Job *arg0, DrawObjFull *arg1);
void F2_func_00714310(Job *arg0, DrawObjFull *arg1);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_001AE430(s32 a, s32 b);
void func_001AE480(s32 n);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B6310(u8 *arg0, u8 *arg1);
void func_001B70B0(f32 *pos, s32 id);
void func_001B7250(DrawObjFull *o, s32 se);
void func_001B7290(DrawObjFull *o);
void func_00345740(void);
void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out);
void func_0034B330(s32 item);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_005400A0(s32 a, s32 b, s32 c);
void func_00540100(s32 id, s32 a, s32 b, s32 c);
void func_00540120(u16 msg, s32 a, s32 b);
void func_005406B0(s32 row, s32 bit, s32 col);
void func_00540700(s32 row, s32 bit, s32 col);
void func_00540970(u32 n);
void func_005409E0(s32 n);
void func_00540E10(u8 room, u8 id, s32 v);
void func_0054E2F0(void *k);
void func_00561810(u8 i);
void func_00565790(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_00565820(s32 frame_, DrawObjFull *o, s32 se, f32 speed, s32 a3);
void func_005658B0(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void func_005659F0(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void func_00565C80(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void func_00565DA0(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void func_00571820(Job *j, DrawObjFull *o);
void func_005719B0(Job *j, DrawObjFull *o);
void func_00574D20(char **text, s32 timer, s32 n);
void func_00574E70(s32 timer);
void func_00574ED0(Job *j, s8 first);
void func_00579A40(Thing *t, void *target);
void func_0057F680(Thing *t);
void func_0057FBD0(Thing *t);
void func_00580560(Thing *t);
void func_005805D0(Thing *t);
void func_005807A0(Thing *t, u8 act, u8 step);
void func_005807F0(Thing *t);
void func_00580B00(Thing *t, s32 motion, f32 start);
void func_00580BE0(Thing *t);
void func_00581320(u8 i);
void func_00581560(u8 i);
void func_005815C0(u8 i);
void func_00583630(u8 slot, f32 *pos, s16 *turn);
void func_00583F10(DrawObjFull *o, u16 item);
void func_00584090(DrawObjFull *o, u16 id);
void func_005842A0(DrawObjFull *o, u16 id);
void func_005843B0(DrawObjFull *o, u16 slot);
void func_00584740(ItemSlot *e, s16 id);
void func_00585370(u8 slot, s32 player, s32 a);
void func_005858C0(u16 i);
void func_005860B0(ItemSlot *e, s32 did, DrawObjFull *o);
void func_00588A80(void);
void func_00588D30(s8 arg0, s8 arg1, s32 arg2, s32 arg3);
void func_00588E30(Job *j);
void func_00589770(Job *j);
void func_00589FB0(void);
void func_0058A350(s8 at, s8 n, u32 color);
void func_0058A8B0(s32 a);
void func_0058A910(void);
void func_0058AA70(DrawObjFull *o, f32 speed);
void func_0058B550(DrawObjFull *o, f32 speed);
void func_0058BE00(DrawObjFull *o, f32 speed);
void func_0058C0C0(DrawObjFull *o);
void func_0058C240(DrawObjFull *o);
void func_0058C4C0(DrawObjFull *o, s32 mode);
void func_0058CA60(DrawObjFull *o);
void func_0058CCB0(DrawObjFull *o);
void func_0058CD90(DrawObjFull *o);
void func_0058D170(DrawObjFull *o);
void func_0058D500(DrawObjFull *o);
void func_0058D740(DrawObjFull *o);
void func_0058D8F0(DrawObjFull *o);
void func_0058DE60(void *f);
void func_0058E400(void);
void func_0058E7B0(void);
void func_0058EB70(u8 a, u16 b);
void func_0058EBC0(void);

void func_0058EC70(void *c);
void func_0058ED80(void *c);
void func_0058F230(void *c);
void func_0058FDB0(void *c, s32 which);
void func_00590B40(s32 a);
void func_00590B60(void);
void func_00590D90(void *f);
void func_00591160(void *z);
void func_005921B0(Zone *z);
void func_00592720(Zone *z);
void func_005928E0(Zone *z);
void func_005929E0(Zone *z);
void func_00593920(s32 what, s32 id);
void func_00593FA0(void *a);
void func_00593FE0(void *z);
void func_00595410(void *z);
void func_00595530(Zone *z);
void func_005955B0(Zone *z);
void func_005956A0(Zone *z);
void func_005960A0(void *a);
void func_005961F0(DrawObjFull *o);
void func_00596660(DrawObjFull *o);
void func_00596850(DrawObjFull *o);
void func_00597310(DrawObjFull *o);
void func_00597440(DrawObjFull *o);
void func_005976D0(DrawObjFull *o);
void func_00597C60(DrawObjFull *o);
void func_00597DD0(DrawObjFull *o);
void func_005984F0(DrawObjFull *o);
void func_00598730(DrawObjFull *o);
void func_005988E0(DrawObjFull *o);
void func_005988F0(DrawObjFull *o);
void func_00598B30(DrawObjFull *o);
void func_00598B40(DrawObjFull *o);
void func_00598E30(DrawObjFull *o);
void func_005998D0(DrawObjFull *o);
void func_00599B10(DrawObjFull *o);
void func_00599D80(DrawObjFull *o);
void func_0059A300(DrawObjFull *o);
void func_0059A4D0(DrawObjFull *o);
void func_0059A5C0(DrawObjFull *o);
void func_0059A8D0(DrawObjFull *o);
void func_0059A9E0(DrawObjFull *o);
void func_0059AAC0(DrawObjFull *o);
void func_0059ABA0(DrawObjFull *o);
void func_0059AC60(DrawObjFull *o);
void func_0059AED0(DrawObjFull *o);
void func_0059AFB0(DrawObjFull *o);
void func_005A4490(DrawObjFull *o, s16 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A94E0(Obj250L *t);
void func_005ADA40(f32 *pos, s32 n, f32 size);
void func_005ADB20(DrawObjFull *o);
void func_005AEE40(f32 *pos);
void func_005AF010(Thing *t, s8 n);
void func_005C15E0(DrawObjFull *p);
void func_005C4260(void);
void func_005C5A90(DrawObjFull *o, s32 a);
void func_0062EBF0(DrawObjFull *o, u8 what);
void func_0062F130(DrawObjFull *o);
void func_006319F0(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_00636AD0(DrawObjFull *o, s32 a1);
void func_00637C60(DrawObjFull *p);
void func_00639D50(DrawObjFull *o);
void func_00639DF0(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E600(s32 i, s32 take, s16 value);
void func_0064E7A0(s32 n, s32 on, s32 v, s32 who);
void func_0064F3F0(u8 room, u8 id, s32 v);
void func_0067FEB0(u8 n);
void func_00680260(f32 *pos);
void func_006AE910(u32 n);

void F2_func_00585B80(s32 arg0, s32 arg1) {
    ItemSlot *temp_a3;

    s32 temp_a2;

    temp_a3 = &D_003967D0[arg0 & 0xFF];
    temp_a2 = arg1 & 0xFF;
    if ((temp_a3->active != 0) && !(FIELD(((u8 *)&D_00476DD0->unkBA4 + (temp_a2 * 0x1100)), s32, 0) & 0x02000000)) {
        temp_a3->unk2A = temp_a2 + 1;
    }
}


s32 F2_func_00586650(s32 arg0, s32 arg2, s32 a2) {
    ItemSlot *temp_s0;
    s32 temp_a0_2;
    s32 var_s1;
    s32 var_v0;
    s64 temp_a0;
    s64 var_s2;

    var_s2 = 0;
    temp_s0 = &D_003967D0[arg0 & 0xFF];
    temp_s0->flags &= ~0x40;
    var_s1 = 0;
    if ((temp_s0->active == 0) || (temp_s0->unk24 <= 0)) {
        temp_s0->flags |= 0x40;
        return 0;
    }
    if (((s16)(a2)) <= 0) {
        return 0;
    }
    var_v0 = 0;
    if ((u16) temp_s0->owner != 0) {
        temp_a0 = (s8)(func_00584800(arg0));
        if ((temp_a0 <= 0) || !(D_006E5940[temp_a0].flags & 8)) {
            return 0;
        }
        if (func_00583DD0(temp_s0)->flags & 1) {
            var_s2 = (s8)(F2_func_00586F60((u8 *)temp_s0, (s64) a2));
        }
        temp_a0_2 = temp_s0->unk24;
        if ((temp_a0_2 > 0) && (var_s2 != 0)) {
            var_s1 = 1;
            if (((s8)(var_s2)) == 1) {
                temp_s0->unk24 = temp_a0_2 - 1;
            }
        }
        var_v0 = var_s1;

        return var_v0;
    }
    return var_v0;
}


s32 F2_func_00586F60(u8 *arg0, s32 arg1) {
    s16 temp_v1;

    if (D_0048BF60.unkC6 & 1) {
        return 2;
    }
    temp_v1 = FIELD(arg0, s16, 0x24);
    if (temp_v1 <= 0) {
        return 0;
    }
    FIELD(arg0, s16, 0x24) = (s16)(temp_v1 - (s16)((s16)((arg1 - 1))));
    if (FIELD(arg0, s16, 0x24) <= 0) {
        FIELD(arg0, s16, 0x24) = 1;
    }
    return 1;
}


s32 F2_func_005870F0(u8 *arg0, u8 *arg1) {
    switch (FIELD(arg0, u16, 6)) {
    case 0x2CF4:
        if ((s8)func_00585920(FIELD(arg1, u8, 0x1E2), 0x2CF7) > 0) {
            return 0;
        }
        return (s8)(((FIELD(arg1, s32, 0xBB8) & 0x01000000) == 0));
    case 0x2B02:
        if ((s8)func_00585920(FIELD(arg1, u8, 0x1E2), 0x2B01) >= 0xA) {
            return 0;
        }
        return (s8)(((FIELD(arg1, s32, 0xBB8) & 0x01000000) == 0));
    case 0xA0:
        if ((s8)func_00585920(FIELD(arg1, u8, 0x1E2), 0xA1) >= 0xA) {
            return 0;
        }
        return (s8)(((FIELD(arg1, s32, 0xBB8) & 0x01000000) == 0));
    default:
        return 1;
    }
}


s32 F2_func_00587F40(ItemSlot *arg0, u8 *arg1) {
    s16 temp_v1;

    s32 var_s0;

    var_s0 = 0;
    temp_v1 = func_00583DD0(arg0)->max;
    if (arg0->unk24 < temp_v1) {
        arg0->unk24 += 8;
        if (temp_v1 < arg0->unk24) {
            arg0->unk24 = temp_v1;
        }
        func_005815C0(FIELD(arg1, u8, 2));
        var_s0 = 3;
    }
    return var_s0;
}


void F2_func_0058A460(s32 arg0) {
    ItemSlot *temp_a2;

    temp_a2 = &D_003967D0[arg0 & 0xFFFF];
    if ((temp_a2->active != 0) && (temp_a2->unk6 == 0x2B01)) {
        temp_a2->unk24 -= 1;
        if (temp_a2->unk24 <= 0) {
            F2_func_0058A830(arg0 & 0xFF);
        }
    }
}


void F2_func_0058A4D0(u8 *arg1, u8 *arg2, s32 a2) {
    u8 frame[0x40];
    f32 var_f0;

    FIELD((frame + 0x30), s64, 0) = (s64) FIELD(F2_D_007186A0, s64, 0);
    FIELD((frame + 0x30), f32, 8) = (f32) FIELD(F2_D_007186A0, f32, 8);
    func_00191590((f32 *)(frame + 0x30), (D_00239D30 * (f32) FIELD(arg2, u16, 0x92)) / 65536.0f);
    func_003404F0((f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((Vec3 *) (frame + 0x30)), (const f32 *)((u8 *)(u8 *)arg2 + 0x38));
    var_f0 = func_005E5B40((const f32 *)(frame + 0x30), (frame + 0x3F), 1);
    if (FIELD(frame, u8, 0x3F) == 0xFF) {
        var_f0 = func_005E5B40((const f32 *)(frame + 0x30), (frame + 0x3F), 0xFF);
    }
    if (FIELD(frame, u8, 0x3F) != 0xFF) {

    } else {
        var_f0 = FIELD(arg2, f32, 0x3C);
    }
    FIELD(frame, f32, 0x34) = var_f0;
    FIELD(a2, f32, 0) = (f32) FIELD((frame + 0x30), f32, 0);
    FIELD(a2, f32, 4) = (f32) FIELD((frame + 0x30), f32, 4);
    FIELD(a2, f32, 8) = (f32) FIELD((frame + 0x30), f32, 8);
}


void F2_func_0058A5D0(u8 *arg0, s32 arg1, u8 *arg2) {
    ItemObj *temp_v0;
    ItemSlot *temp_s1;
    s64 temp_s0;

    u16 temp_a0;

    temp_s1 = &D_003967D0[arg1 & 0xFFFF];
    if (temp_s1->active != 0) {
        temp_a0 = temp_s1->unk6;
        temp_s0 = (s16)((s32) *D_006E76F0[FIELD(arg0, u8, 0xBB1)][FIELD(arg0, u8, 0xBB2)]);
        switch (temp_a0) {
        case 0x2CF4:
            func_00584740(temp_s1, 0x2CF7);
            temp_s1->unk24 = (s16)temp_s0 + ((D_00306590.unkC == 0) ? 0xE10 : 0x708);
            temp_s1->place = 0;
block_9:
            temp_s1->owner = 0;
            temp_s1->flags |= 0x200000;
            temp_s1->flags &= ~0x800;
            temp_s1->unk1 = (s8)FIELD(arg0, u16, 0x1E2);
            temp_s1->pos[0] = FIELD(arg2, f32, 0);
            temp_s1->pos[1] = FIELD(arg2, f32, 4);
            temp_s1->pos[2] = FIELD(arg2, f32, 8);
            temp_s1->pos[1] += 2.0f;
            temp_s1->unk16 = 0;
            temp_s1->unk14 = 0;
            if (D_00306590.unk1C == (u8)temp_s1->unk1) {
                temp_v0 = F2_func_00565220((s64)temp_s1->unk6, temp_s0, 1);
                if (temp_v0 != NULL) {
                    *(Vec3 *)temp_v0->pos = *(Vec3 *)temp_s1->pos;
                    temp_v0->flags = temp_s1->flags;
                    temp_v0->index = temp_s1->index;
                    temp_s1->obj = temp_v0;
                    func_005E5B80(temp_v0->pos, temp_v0->unk241, 0xFF);
                }
            }
            break;
        case 0x2B02:
            func_00584740(temp_s1, 0x2B01);
            temp_s1->unk24 = func_00584910(arg1 & 0xFF);
            temp_s1->place = 0;
            goto block_9;
        case 0xA0:
            func_00584740(temp_s1, 0xA1);
            temp_s1->unk24 = (s16)temp_s0 + ((D_00306590.unkC == 0) ? 0xB4 : 0x5A) + 5;
            FIELD(temp_s1, s16, 0x26) = (s16)((D_00306590.unkC == 0) ? 0x258 : 0x12C);
            temp_s1->place = FIELD(arg0, u8, 3) + 1;
            goto block_9;
        }
    }
}


void F2_func_0058A830(s32 arg0) {
    s32 temp_a1;

    u8 temp_s0;

    temp_a1 = arg0 & 0xFF;
    if (D_003967D0[temp_a1].active != 0) {
        temp_s0 = temp_a1 & 0xFFFF;
        func_00585370(temp_s0, 0, 4);
        func_005858C0((u16)temp_s0);
    }
}


void F2_func_0058A920(s32 arg0) {
    u8 temp_a0;

    temp_a0 = arg0 & 0xFF;
    if ((D_003967D0[temp_a0].active != 0) && (*D_003967D6[temp_a0] == 0xA1)) {
        func_00585370(temp_a0, 0, 6);
        F2_func_0058A9A0(arg0 & 0xFF);
    }
}


void F2_func_0058AA70(s32 arg0) {
    DrawObjFull *var_s1;
    ItemSlot *temp_a2;
    u8 var_a1;

    u8 var_s0;

    temp_a2 = &D_003967D0[arg0 & 0xFF];
    if ((temp_a2->active != 0) && (temp_a2->unk6 == 0xA1)) {
        var_a1 = 0;
        var_s1 = NULL;
        if ((s32)temp_a2->place > 0) {
            var_s0 = arg0 & 0xFF;
            if ((s32)temp_a2->place < 5) {
                var_s1 = &D_00476DD0[temp_a2->place - 1];
                if (var_s1 != NULL) {
                    var_a1 = var_s1->kind;
                }
                goto block_6;
            }
        } else {
block_6:
            var_s0 = arg0 & 0xFF;
        }
        func_00585370(var_s0, (s32)var_a1, 7);
        F2_func_0058AB30((u8 *) var_s1, (s32)var_s0);
    }
}


void F2_func_0058AB30(u8 *arg0, s32 arg1) {
    ItemSlot *temp_s0;
    Shot *temp_v0;
    Shot *temp_v0_2;

    u8 *temp_s3;

    temp_s0 = &D_003967D0[arg1 & 0xFFFF];
    if ((temp_s0->active != 0) && (temp_s0->unk6 == 0xA1)) {
        temp_s3 = temp_s0->obj;
        if (temp_s3 != NULL) {
            temp_v0 = F2_func_005521C0(arg0, (u8 *)temp_s3 + 0x1C0, (u8 *)temp_s3 + 0x200, 8);
            if (temp_v0 != NULL) {
                temp_v0->unkC = 5;
            }
            temp_v0_2 = F2_func_005521C0(arg0, (u8 *)temp_s3 + 0x1C0, (u8 *)temp_s3 + 0x200, 9);
            if (temp_v0_2 != NULL) {
                temp_v0_2->unkC = 5;
            }
            if (!(temp_s0->flags & 0x10000000)) {
                F2_func_0058A9A0(arg1 & 0xFF);
                temp_s0->flags |= 0x10000000;
            }
        }
        temp_s0->unk24 = -1;
        FIELD(temp_s0, s16, 0x26) = -1;
        func_00581320(arg1 & 0xFF);
        func_00561810(arg1 & 0xFF);
    }
}


s32 F2_func_0058B600(void) {
    s32 var_a2;
    s32 var_v0;

    u8 *temp_v1;

    var_v0 = 0;
    var_a2 = 0;
    do {
        temp_v1 = (u8 *)(u8 *)&D_0048AC10 + (var_a2 * 2);
        var_a2 += 1;
        var_v0 = (var_v0 + FIELD(temp_v1, u16, 0x1318)) & 0xFFFF;
    } while (var_a2 < 4);
    return var_v0;
}


void F2_func_0058B640(Thing *arg0) {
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
    arg0->unkC94 &= ~0x2100;
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if (arg0->unk13F != 0) {
        temp_v1 = F2_func_0058D7B0(arg0) & 0xFF;
        if (temp_v1 != 0) {
            if (temp_v1 == 1) {
                F2_func_0058D640((u8 *)arg0);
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
    F2_func_0058DAC0((u8 *)arg0);
    ((s16 (*)(Thing *)) F2_D_007186C0[arg0->act[0]])(arg0);
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_00718718, &arg0->padCD0[8]);
    if (arg0->unkBA3 != 0) {
        arg0->unk54A |= 4;
        arg0->unk32 = 0xFF;
        arg0->unkC94 |= 0x201;
    }
    func_00576690(arg0, (s32) arg0->unkC36);
}


void F2_func_0058B7E0(Thing *arg0) {
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->shadow = 0;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unk1A8 = (u8 *) F2_D_00249C34;
    arg0->unk1D8 = (u8 *) F2_D_00249C38;
    arg0->unkC70.v[0] = FIELD(F2_D_00249C3C, f32, 0);
    arg0->unkC70.v[1] = FIELD(F2_D_00249C3C, f32, 4);
    arg0->unkC70.v[2] = FIELD(F2_D_00249C3C, f32, 8);
    arg0->unkC70.v[3] = FIELD(F2_D_00249C3C, f32, 0xC);
    *(Vec3 *)arg0->unk1AC.v = *(Vec3 *)arg0->unkC70.v;
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    *(Vec3 *)arg0->unk1BC.v = *(Vec3 *)arg0->unk1AC.v;
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unkC94 |= 0x50;
    arg0->unkC94 |= 0x201;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->unk551 = 0xC;
    arg0->unk552 = 0xC;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->unkC40 = arg0->unkBCC;
    FIELD(arg0, s32, 0xBD4) = 0x43960000;
    FIELD(arg0, s32, 0xBD8) = 0x43C80000;
    arg0->unkBDA = 0x5B;
    arg0->unkBDC = 0xB6;
    if (FIELD((D_0071A075 + (arg0->set * 0x60)), u8, 0) & 3) {
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 5;
        arg0->act[3] = 0;
        arg0->hp = 0;
    } else {
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        if (arg0->hp <= 0) {
            arg0->hp = arg0->maxHp;
        }
        F2_func_0058D640((u8 *)arg0);
        arg0->unkC36 = 1;
    }
    F2_func_0058DA60(arg0);
    func_005AF010(arg0, 4);
}


void F2_func_0058B9D0(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0xC);
    if ((arg0->act[1] >= 2) && (arg0->act[1] < 5)) {
        func_00604000(arg0, 0xFA);
    }
    ((s16 (*)(Thing *)) F2_D_007186E0[arg0->act[1]])(arg0);
}


void F2_func_0058BA50(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0058D9D0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_0058D260((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_0058D2D0(arg0);
            if (arg0->unkBA3 == 0) {
                func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 4, 0);
            }
        }
        break;
    }
}


void F2_func_0058BB30(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0058D9D0(arg0, 1, 0.0f);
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
        if (arg0->unkE <= 0) {
            F2_func_0058D260((u8 *)arg0);
        } else if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_0058D2D0(arg0);
            if (arg0->unkBA3 == 0) {
                func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 4, 0);
            }
        } else if (D_0023BED8 > 0) {
            func_0060E190(arg0, 1, arg0->unkB9D);
            arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDA);
        }
        func_0055C030(arg0, *D_006F4DC0[arg0->unkBA1]);
        break;
    }
}


void F2_func_0058BCD0(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_0058D9D0(arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_0058D2D0(arg0);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_0058BD70(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_0058D9D0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        if (D_0023BED8 > 0) {
            if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 3)) {
                func_0060E2D0(arg0, 0);
                return;
            }
            func_0060E2D0(arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if ((arg0->unkE < 0) || (arg0->unkBD4 < 250.0f)) {
            F2_func_0058D2D0(arg0);
        } else {
            if (D_0023BED8 > 0) {
                arg0->rot[1] += func_006034E0((s16)(s16)((s16)((func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1]))), arg0->unkBDC);
                func_0060E2D0(arg0, 1);
            } else {
                arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDC);
            }
            if (arg0->unkBA3 != 0) {
                if ((arg0->unkC3C <= 400.0f) || !(arg0->unkBD4 <= 400.0f)) {
                    if (!(arg0->unkC3C <= 300.0f) && (arg0->unkBD4 <= 300.0f)) {
                        goto block_20;
                    }
                } else {
block_20:
                    F2_func_0058DBF0((u8 *)arg0);
                }
            }
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    }
}


void F2_func_0058BF60(Thing *arg0) {
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if (arg0->unkBD8 < 0) {
            F2_func_0058D9D0(arg0, 3, 0.0f);
            var_v0 = D_0023BF7C * -0x59;
        } else {
            F2_func_0058D9D0(arg0, 4, 0.0f);
            var_v0 = D_0023BF7C * 0x59;
        }
        arg0->unk9A = var_v0;
        if (arg0->unkBA3 != 0) {
            arg0->unk9A *= 2;
            if (arg0->unkBD4 <= 400.0f) {
                F2_func_0058DBF0((u8 *)arg0);
            }
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->rot[1] += arg0->unk9A;
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->act[2] = 2;
            F2_func_0058D9D0(arg0, arg0->unk520 + 2, 0.0f);
        } else {
            if ((arg0->unkBD8 < 0x2000) && (arg0->unkBD8 >= -0x1FFF)) {
                arg0->act[2] = 4;
                F2_func_0058D9D0(arg0, arg0->unk520 + 2, 0.0f);
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            if (arg0->unk520 == 5) {
                var_v0_2 = arg0->rot[1] - 0x2576;
                goto block_21;
            }
            if (arg0->unk520 == 6) {
                var_v0_2 = arg0->rot[1] + 0x2577;
block_21:
                arg0->rot[1] = var_v0_2;
            }
            F2_func_0058D9D0(arg0, 0, 0.0f);
            func_0055C4E0(arg0);
            arg0->unkE = (s16)(0x14 / (s32)D_0023BF7C);
            return;
        }
        break;
    case 3:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_0058D5F0((u8 *)arg0, 1, arg0->act[3]);
        }
        break;
    case 4:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            if (arg0->unk520 == 5) {
                var_v0_3 = arg0->rot[1] - 0x2576;
                goto block_30;
            }
            if (arg0->unk520 == 6) {
                var_v0_3 = arg0->rot[1] + 0x2577;
block_30:
                arg0->rot[1] = var_v0_3;
            }
            F2_func_0058D9D0(arg0, 0, 0.0f);
            func_0055C4E0(arg0);
            arg0->unkE = (s16)(0x14 / (s32)D_0023BF7C);
        }
        break;
    case 5:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_0058D2D0(arg0);
        }
        break;
    }
}


void F2_func_0058C260(Thing *arg0) {
    arg0->unkBA5 = 1;
    arg0->unk54A |= 8;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pos[1] = FIELD(arg0, f32, 0x184) - 108.0f;
        F2_func_0058D9D0(arg0, 8, 0.0f);
        arg0->unkBA3 = 1;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_0058D2D0(arg0);
        }
        break;
    }
}


void F2_func_0058C310(Thing *arg0) {
    arg0->unkBA5 = 1;
    arg0->unk54A |= 8;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pos[1] = FIELD(arg0, f32, 0x184) - 108.0f;
        F2_func_0058D9D0(arg0, 7, 0.0f);
        arg0->unkBA3 = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_0058D2D0(arg0);
        }
        break;
    }
}


void F2_func_0058C3C0(Thing *arg0) {
    f32 *temp_a0;
    s32 temp_v1_2;
    s32 temp_v1;

    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    temp_v1 = arg0->act[2];
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            return;
        }
        arg0->act[2] = temp_v1 + 1;
        arg0->pull.time = 0x14;
        arg0->pull.step[0] /= (f32) arg0->pull.time;
        arg0->pull.step[1] /= (f32) arg0->pull.time;
        arg0->pull.step[2] /= (f32) arg0->pull.time;
        arg0->pull.turn = (s16) ((s16) arg0->pull.turn / (s16) arg0->pull.time);
        if (arg0->pull.walk != 0) {
            F2_func_0058D9D0(arg0, 2, 0.0f);
            func_0055C4E0(arg0);
            return;
        }
        F2_func_0058D9D0(arg0, 1, 0.0f);
        func_0055C4E0(arg0);
        return;
    }
    func_0055C030(arg0, 1.0f);
    temp_a0 = arg0->pos;
    func_003404F0((f32 *)temp_a0, (const f32 *)((Vec3 *) arg0->pull.step), (const f32 *)temp_a0);
    arg0->rot[1] += arg0->pull.turn;
    temp_v1_2 = arg0->pull.time - 1;
    arg0->pull.time = temp_v1_2;
    if (((s16)(temp_v1_2)) <= 0) {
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
}


void F2_func_0058C590(Thing *arg0) {
    u8 temp_a2;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        arg0->parts[0x21] &= 0xFE;
        arg0->parts[0x21] &= 0xFE;
        F2_func_0058D9D0(arg0, 9, 0.0f);
        func_005A9960(arg0, 0x39, 1);
        func_005A9960(arg0, 0x3A, 1);
        arg0->unkBA3 = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
        }
        break;
    case 2:
        arg0->act[2] = temp_a2 + 1;
        arg0->pos[1] = FIELD(arg0, f32, 0x184) - 158.0f;
        F2_func_0058D9D0(arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
        arg0->unkBA3 = 1;
        break;
    case 3:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            F2_func_0058D2D0(arg0);
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    }
}


void F2_func_0058C710(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0058D9D0(arg0, 1, 0.0f);
        func_0055C4E0(arg0);
        arg0->unkB1E = 0;
        arg0->parts[0x21] &= 0xFE;
        func_005A9960(arg0, 0x3B, 1);
        arg0->unkE = (s16)(0x1E / (s32)D_0023BF7C);
        arg0->unkBA3 = 1;
        F2_func_0058DBF0((u8 *)arg0);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE < 0) {
            arg0->parts[0x21] |= 1;
            F2_func_0058D5F0((u8 *)arg0, 1, 6);
        } else if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
            arg0->unkC94 |= 0x2000;
            F2_func_0058D5F0((u8 *)arg0, 2, 2);
        }
        func_0055C030(arg0, FIELD(((u8 *)D_006F4DC4 + (arg0->unkBA1 * 0xC)), f32, 0));
        break;
    }
}


void F2_func_0058C850(Thing *arg0) {
    u8 temp_a3;

    u8 *temp_a4;

    temp_a4 = arg0->target;
    if (temp_a4 != NULL) {
        arg0->unk54A |= 0x24;
        arg0->unkC94 |= 0x2000;
        arg0->unkC82 = 1;
        temp_a3 = arg0->act[2];
        switch (temp_a3) {
        case 0:
            if (FIELD(temp_a4, u8, 0x54B) != 0xB0) {
                F2_func_0058D2D0(arg0);
                return;
            }
            arg0->act[2] = temp_a3 + 1;
            arg0->unkE = (s16)(0xE / (s32)D_0023BF7C);
            arg0->unkBA3 = 1;
            return;
        case 1:
            if ((arg0->unkB1E == 4) || (FIELD(temp_a4, u8, 0x54B) != 0xB0)) {
                arg0->act[2] += 1;
                arg0->unkE = (s16)(0x96 / (s32)D_0023BF7C);
                if (FIELD(temp_a4, s16, 0x540) < 2) {
                    func_001B79B0(arg0, 2, 0);
                    return;
                }
            } else if (FIELD(temp_a4, u16, 0x1F2) == 2) {
                arg0->unkE--;
                if (arg0->unkE <= 0) {
                    arg0->unkE = (s16)(0x42 / (s32)D_0023BF7C);
                    func_001B79B0(arg0, 9, 0);
                    return;
                }
            }
            break;
        case 2:
            arg0->unkE--;
            if (arg0->unkE < 0) {
                F2_func_0058D5F0((u8 *)arg0, 1, 6);
            }
            break;
        }
    }
}


void F2_func_0058D080(Thing *arg0) {
    arg0->unk32 = 0xFF;
    arg0->unk54A |= 4;
    arg0->unkC94 |= 0x301;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_0058D9D0(arg0, 0xF, 0.0f);
        arg0->unkBA3 = 0;
        break;
    case 1:
        if ((s8)func_0055C030(arg0, 1.0f) > 0) {
            F2_func_0058D5F0((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void F2_func_0058D260(u8 *arg0) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = 1;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    if (FIELD(arg0, u8, 0xBBB) != 0) {
        FIELD(arg0, u8, 9) = 6;
    } else {
        FIELD(arg0, u8, 9) = 1;
    }
    F2_func_0058D640(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_0058D5F0(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_0058D640(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_0058D640(u8 *arg0) {
    s32 var_v1;

    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    if (FIELD(arg0, u8, 8) == 1) {
        switch (FIELD(arg0, u8, 9)) {
        case 1:
        case 4:
            var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 300) + 0x12C) / (s32)D_0023BF7C;
            FIELD(arg0, s16, 0xE) = (s16)var_v1;
            break;
        case 2:
            var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 60) + 0x3C) / (s32)D_0023BF7C;
            FIELD(arg0, s16, 0xE) = (s16)var_v1;
            break;
        case 3:
            if (FIELD(arg0, u8, 0xBBB) != 0) {
                var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 480) + 0x12C) / (s32)D_0023BF7C;
            } else {
                var_v1 = (s32)(((s32)(func_001ADEF0(1) & 0xFFFF) % 120) + 0x3C) / (s32)D_0023BF7C;
            }
            FIELD(arg0, s16, 0xE) = (s16)var_v1;
            break;
        }
    }
}


s32 F2_func_0058D7B0(Thing *arg0) {
    DrawObjFull *temp_v0;

    s64 temp_a2;

    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        temp_v0->unkB1E = 6;
    }
    arg0->unkB1F = (u8)((u32)(((func_005795F0(arg0, (s8)temp_v0->kind) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
    D_006F74F0[arg0->pad140[1]](arg0, 0x10);
    func_001B79B0(arg0, 6, 0);
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    temp_a2 = (s8)(func_0060F0C0(arg0, temp_v0, 0x3E8));
    if (temp_a2 == 1) {
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    switch (arg0->act[0]) {
    case 2:
        arg0->parts[0x21] |= 1;
        if ((arg0->act[1] == 2) || (arg0->act[1] == 4)) {
            if (arg0->act[2] < 2) {
                if (arg0->unkB24 != NULL) {
                    FIELD(arg0->unkB24, s8, 0xB36) = 6;
                }
                func_00635610(arg0);
                return 0;
            }
            func_005777B0(F2_D_002497A8, &arg0->padCD0[8]);
            return 2;
        }
        if (temp_a2 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_002497A8, &arg0->padCD0[8]);
        return 2;
    case 3:
        if (temp_a2 == 1) {
            arg0->act[0] = 3;
            arg0->act[1] = 1;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return 1;
        }
        func_005777B0(F2_D_002497A8, &arg0->padCD0[8]);
        return 2;
    case 4:
        return 2;
    default:
        arg0->act[0] = 3;
        if (temp_a2 == 1) {
            arg0->act[1] = 1;
        } else {
            arg0->act[1] = 0;
        }
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        return 1;
    }
}


void F2_func_0058D9D0(Thing *arg0, s32 arg1, f32 fparg0) {
    f32 var_f13;

    var_f13 = 0.0f;
    if (arg0->unk520 != arg1) {
        if (arg0->act[0] == 1) {
            if ((arg0->unk520 != 5) && (arg0->unk520 != 6)) {
                var_f13 = 20.0f;
            }
        } else if ((arg0->act[0] == 2) && (arg1 == 0xB)) {
            var_f13 = 10.0f;
        }
        func_00578150(arg0, (s16)(s16)arg1, fparg0, var_f13);
        return;
    }
    func_0055C030(arg0, 1.0f);
}


void F2_func_0058DA60(Thing *arg0) {
    if (arg0->act[0] == 4) {
        func_00578150(arg0, 0x10, 0.0f, 0.0f);
    } else {
        func_00578150(arg0, 0, 0.0f, 0.0f);
    }
    func_0055C4E0(arg0);
}


void F2_func_0058DAC0(u8 *arg0) {
    u8 frame[0x30];
    f32 var_f0;
    s32 temp_a0;
    s32 temp_v1;
    u8 *temp_v1_2;

    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s8, 0x188) = 1;
    temp_v1 = FIELD(arg0, u8, 8);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            temp_a0 = FIELD(arg0, u8, 9);
            if (temp_a0 != 5) {
                if (temp_a0 == 6) {
                    return;
                }
                goto block_5;
            }
        } else {
block_5:
            FIELD((frame + 0x20), f32, 0) = FIELD(arg0, f32, 0x38);
            FIELD((frame + 0x20), f32, 4) = (f32) FIELD(arg0, f32, 0x3C);
            FIELD((frame + 0x20), f32, 8) = (f32) FIELD(arg0, f32, 0x40);
            FIELD(frame, f32, 0x24) += 500.0f;
            FIELD(arg0, f32, 0x184) = func_005E5B40((const f32 *)(frame + 0x20), (frame + 0x2F), 0x81);
            if (FIELD(frame, u8, 0x2F) == 0x81) {
                if (FIELD(arg0, u8, 0xBBB) != 0) {
                    var_f0 = FIELD(arg0, f32, 0x184) - 158.0f;
                } else {
                    var_f0 = FIELD(arg0, f32, 0x184) - 108.0f;
                }
                FIELD(arg0, f32, 0x3C) = var_f0;
            }
            temp_v1_2 = FIELD(arg0, u8 *, 0x24);
            if ((temp_v1_2 != NULL) && !(FIELD(temp_v1_2, f32, 0x3C) <= FIELD(arg0, f32, 0x184))) {
                FIELD(arg0, s32, 0xBE4) = 0x44160000;
                return;
            }
            FIELD(arg0, s32, 0xBE4) = (s32) FIELD(arg0, s32, 0xC5C);
        }
    }
}


s32 F2_func_0058DCB0(u8 *arg0) {
    f32 temp_f0;
    s32 var_v0;

    u8 temp_v1;

    var_v0 = 0;
    if (FIELD(arg0, u8, 0xCDA) != 1) {
        return var_v0;
    }
    temp_v1 = FIELD(arg0, u8, 0xCDB);
    if (temp_v1 >= 7) {
        return var_v0;
    }
    switch (temp_v1) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    }
swNone_0:;
swNone_1:;
swNone_2:;
swNone_3:;
swNone_4:;
swNone_5:;
swNone_6:;
    func_00340560((f32 *)((u8 *)(u8 *)arg0 + 0xCC8), (const f32 *)((u8 *)(u8 *)arg0 + 0xCBC), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    temp_f0 = func_00191690((const f32 *)((u8 *)(u8 *)arg0 + 0xCC8));
    FIELD(arg0, s16, 0xCD8) = (s16)(FIELD(arg0, s16, 0xCD6) - FIELD(arg0, s16, 0x92));
    if (temp_f0 <= 10.0f) {
        return 0;
    }
    if (temp_f0 < 500.0f) {
        if (!(temp_f0 <= 200.0f)) {
            goto block_8;
        }
        FIELD(arg0, s8, 0xCE2) = 0;
        var_v0 = 1;
        return var_v0;
    }
    return 0;
    if (!(temp_f0 <= 200.0f)) {
        goto block_8;
    }
    FIELD(arg0, s8, 0xCE2) = 0;
    var_v0 = 1;
    return var_v0;
block_8:
    FIELD(arg0, s8, 0xCE2) = 1;
    var_v0 = 1;
    return var_v0;
}


void F2_func_0058DD90(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 7;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_0058E210(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_0058E220(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_0058E230(Job *arg0) {
    func_00588E30(arg0);
}


void F2_func_0058F560(s32 arg0, s32 arg1) {
    u8 frame[0x60];
    u128 *var_a4;
    s32 temp_a2;
    s32 var_v1;
    u8 *var_a2;

    u8 *temp_a2_2;

    var_a2 = F2_D_007188C0;
    var_a4 = (u128 *)(frame + 0x30);
    var_v1 = 2;
    do {
        var_v1 -= 1;
        *var_a4 = FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a4 = (u128 *)((u8 *)var_a4 + 0x10);
    } while (var_v1 > 0);
    temp_a2 = (s8)arg0 * 2;
    FIELD(var_a4, s64, 0) = (s64)FIELD(var_a2, s64, 0);
    FIELD(var_a4, f32, 8) = (f32)FIELD(var_a2, f32, 8);
    temp_a2_2 = (u8 *)(((s8)arg1 * 4) + (s32)frame);
    FIELD(frame, s16, 0x10) = (s16)FIELD((F2_D_002497B8 + temp_a2), s8, 0);
    FIELD(frame, s16, 0x12) = (s16)FIELD((F2_D_002497B9 + temp_a2), s8, 0);
    FIELD(frame, s16, 0x14) = (s16)FIELD(temp_a2_2, u8, 0x32);
    FIELD(frame, s16, 0x16) = (s16)FIELD(temp_a2_2, u8, 0x33);
    FIELD(frame, s32, 0x18) = 0xC0FFFFFF;
    FIELD(frame, s16, 0x1C) = (s16)FIELD(temp_a2_2, u8, 0x30);
    FIELD(frame, s16, 0x1E) = (s16)FIELD(temp_a2_2, u8, 0x31);
    FIELD(frame, s16, 0x20) = (FIELD(frame, s16, 0x1C) + FIELD(frame, s16, 0x14)) - 1;
    FIELD(frame, s16, 0x22) = (FIELD(frame, s16, 0x1E) + FIELD(frame, s16, 0x16)) - 1;
    func_001AE9C0(0x6C, 0);
    func_001AE9C0(0x63, 0);
    func_001AAB10((frame + 0x10));
    func_001AE9C0(0x63, 0x10000);
    func_001AE9C0(0x6C, 1);
}


void F2_func_0058FA30(Job *arg0) {
    u8 frame[0x160];
    s32 temp_s0;

    u8 temp_a0;

    temp_s0 = arg0->args[1];
    func_00589B70(arg0, 6, 1);
    switch (arg0->step) {
    case 0:
        func_0058EB70(FIELD(arg0, u8, 0x60), 0xFFFF);
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        arg0->unk3 = 6;
        D_0048BF60.unk3A = 0;
        F2_func_001B4500(0);
        func_00574ED0(arg0, 1);
        temp_a0 = FIELD((D_0071A05A + (FIELD(temp_s0, u8, 0xBB0) * 0x60)), u8, 0);
        if (temp_a0 == 0xFF) {
            arg0->step = 1;
            return;
        }
        if (temp_a0 == 0) {
            arg0->step = 3;
            arg0->wait = 0x5A;
            return;
        }
        arg0->step = 2;
        break;
    case 2:
        func_00574F30(arg0, 4, 6);
        func_00574E70(1);
        sprintf((char *)(frame + 0x50), (const char *)F2_D_00751898, FIELD((D_0071A05A + (FIELD(temp_s0, u8, 0xBB0) * 0x60)), u8, 0));
        func_001B6310((u8 *) (frame + 0x50), (frame + 0x40));
        sprintf((char *)(frame + 0x60), (const char *)F2_D_007518A0, F2_func_001C1610(0x25), (frame + 0x40), F2_func_001C1610(0x26));
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, (u8 *) (frame + 0x60));
        func_001B3720(0, 0x50, 0x198, 1, 0x18, (u8 *)F2_func_001C1610(0x24));
        break;
    case 1:
        func_00574F30(arg0, 4, 6);
        func_00574E70(1);
        func_001B3720(0, 0x50, 0x198, 1, 0x18, (u8 *)F2_func_001C1610(0x24));
        break;
    case 3:
        func_001B3720(0, 0x50, 0x17C, 1, 0x18, (u8 *)F2_func_001C1610(0x27));
        arg0->wait--;
        if (arg0->wait == 0) {
            arg0->step = 6;
            return;
        }
        break;
    case 4:
        D_0048BF60.unkC7[0] = 1;
        F2_func_0058FD10(0);
        arg0->step = 5;
    case 5:
        if (D_0048BF60.unkC7[0] == 0) {
        case 6:
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_0058EBC0();
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_0058FD10(s32 arg0) {
    s32 temp_a0;
    u8 *temp_a2;
    u8 temp_a1;

    u8 var_v1;

    if ((D_0048BF60.unkC7[0] != 0) && (temp_a2 = D_0071A05A + (FIELD(FIELD(D_00387F50, u8 *, 4), u8, 0xBB0) * 0x60), temp_a1 = *temp_a2, (temp_a1 != 0xFF))) {
        temp_a0 = arg0 & 0xFF;
        var_v1 = temp_a1 + 1;
        if (temp_a0 != 1) {
            var_v1 = temp_a1 - 1;
            if (temp_a0 != 0) {
                return;
            }
            goto block_6;
        }
block_6:
        *temp_a2 = var_v1;
    }
}


void F2_func_0058FD90(u8 *arg0) {
    DrawObjFull *temp_s0;

    u8 temp_v1;

    temp_s0 = &D_00476DD0[FIELD(arg0, u8, 0x100)];
    if ((temp_s0->unkBA0 & 0x04000000) || (temp_v1 = temp_s0->unk54F, (temp_v1 == 0x16)) || (temp_v1 == 0x3B)) {
        func_0064E600(FIELD(arg0, s32, 0x68), 0, 0);
        func_00540CC0(temp_s0, 0);
        FIELD(arg0, s8, 4) = 4;
        FIELD(arg0, s16, 0xC) = 0;
    }
    D_0048BF60.unkB9 = (temp_s0->isNpc == 0) ? 3 : 2;
    ((s16 (*)(void *, DrawObjFull *)) F2_D_007188F0[FIELD(arg0, s8, 4)])(arg0, temp_s0);
}


void F2_func_0058FF80(u8 *arg0, DrawObjFull *arg1) {
    u8 *temp_a2;

    if (FIELD(arg0, s8, 5) == 0) {
        FIELD(arg0, s8, 5) = 1;
        temp_a2 = F2_D_007518E0 + (FIELD(arg0, s32, 0x60) * 0x10);
        arg1->unkABC[0] = FIELD(temp_a2, f32, 0);
        arg1->unkABC[1] = FIELD(temp_a2, f32, 4);
        arg1->unkABC[2] = FIELD(temp_a2, f32, 8);
        arg1->unkAC8 = FIELD((F2_D_007518EC + (FIELD(arg0, s32, 0x60) * 0x10)), s32, 0);
        func_00540CC0(arg1, FIELD((F2_D_00751960 + (FIELD(arg0, s32, 0x60) * 2)), u8, 0));
    }
}


void F2_func_00590440(Job *arg0) {
    DrawObjFull *temp_s2;

    func_00589B70(arg0, 2, 1);
    if (D_0048BF60.unkBD != 0) {
        arg0->step = 2;
    }
    temp_s2 = &D_00476DD0[D_0048BF60.unk1D];
    switch (arg0->step) {
    case 0:
        func_00540CC0(temp_s2, 5);
        arg0->step = 1;
        break;
    case 1:
        func_006AE910((u32)arg0->args[0]);
        func_00540970((u32)arg0->args[0]);
        arg0->step = 2;
    case 2:
        func_00540CC0(temp_s2, 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_00590640(s32 a0) {
    switch (D_00306590.unk1A) {
    case 0xF:
        F2_func_005906B0((DrawObjFull *) a0);
        break;
    case 0x1B:
    case 0x1D:
    case 0x1E:
        F2_func_00590760((DrawObjFull *) a0);
        break;
    }
}


void F2_func_005906B0(DrawObjFull *arg0) {
    Job *var_a0;

    if (func_001AF4D0() == 1) {
        var_a0 = &D_00387670[arg0->kind][3];
    } else {
        var_a0 = (Job *) F2_D_00389120;
    }
    if ((arg0->kind == var_a0->player) && (var_a0->active != 0) && (var_a0->slot == 3) && (var_a0->kind == 0xB)) {
        var_a0->count = 1;
        F2_func_006FC1D0(var_a0, arg0);
    }
}


void F2_func_00590760(DrawObjFull *arg0) {
    Job *var_a0;

    if (func_001AF4D0() == 1) {
        var_a0 = &D_00387670[arg0->kind][7];
    } else {
        var_a0 = (Job *) F2_D_00389560;
    }
    if ((arg0->kind == var_a0->player) && (var_a0->active != 0) && (var_a0->slot == 7) && (var_a0->kind == 1)) {
        var_a0->count = 1;
        F2_func_00714310(var_a0, arg0);
    }
}




s32 F2_func_00596B10(u8 *arg0, s32 arg1, s32 arg2) {
    Vec3 v;
    s64 temp_s0;

    s64 var_a1;

    var_a1 = arg1;
    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (((s8)var_a1 == 3) && !(arg2 & 0xFF)) {
        var_a1 = 4;
    }
    temp_s0 = (s8)(var_a1);
    FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 8);
    if (temp_s0 > 0) {
        v.y += 100.0f;
    }
    return ((func_001916E0(&v.x, D_00306338) < F2_D_00718DB0[temp_s0]) ? 1 : 0);
}


s32 F2_func_0059B090(DrawObjFull *arg0, u8 *arg1) {
    switch (FIELD(arg1, s32, 0x10)) {
    case 1:
        if ((arg0->kind != FIELD(arg1, s32, 0x14)) != FIELD(arg1, s32, 0x18)) {
            return 0;
        }
    default:
        return 1;
    case 2:
        if ((arg0->unkB98 != FIELD(arg1, s32, 0x14)) != FIELD(arg1, s32, 0x18)) {
            return 0;
        }
        return 1;
    case 3:
        if (func_001AF4D0() == 0) {
            return 0;
        }
        if (func_001AF540(arg0) != 0) {
            return 0;
        }
        return 1;
    case 4:
        if (func_001AF540(arg0) == 0) {
            return 0;
        }
        return 1;
    }
}


void F2_func_0059E430(DrawObjFull *arg0) {
    arg0->unk31[1] = 0xFF;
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


void F2_func_0059F2C0(DrawObjFull *arg0) {
    s32 temp_v1;

    arg0->unk54A |= 0x1F;
    arg0->unkBA0 |= 0x2000;
    arg0->unkBA4 |= 0x40;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_v1 = arg0->act[2];
    if (temp_v1 != 0xFF) {
        if (temp_v1 != 3) {
            if (temp_v1 != 2) {
                if (temp_v1 != 1) {
                    if (temp_v1 != 0) {
                        goto block_14;
                    }
                    arg0->act[2] = temp_v1 + 1;
                    func_001B7290(arg0);
                    goto block_9;
                }
block_9:
                arg0->act[2] += 1;
                arg0->unk54F = 0x90;
                arg0->unkD10[0] = 1;
                func_00635920(arg0);
                arg0->unk4E4[0] = 0.0f;
                arg0->unk4E4[1] = 0.0f;
                arg0->unk4E4[2] = 0.0f;
                goto block_10;
            }
block_10:
            arg0->act[2] += 1;
            func_0055C520((Thing *) arg0);
            func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E000);
            arg0->unk548 |= 1;
            arg0->unkB90 = 1.0f;
            arg0->unkB94 = 0.0f;
            return;
        }
        if (((s8)(func_0055C030((Thing *) arg0, 1.0f))) == 1) {
            arg0->act[2] = 0xFF;
        }
    } else {
block_14:
        func_00636AD0(arg0, 0);
    }
}


void func_0058AA70(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x22, o, 0, speed, 0);
        func_00565790(0x48, o, 0, speed, 0);
        func_00565790(0x6E, o, 0, speed, 0);
        func_00565DA0(0x22, o, 6, 0x81, 0, speed);
        func_00565DA0(0x48, o, 6, 0x82, 0, speed);
        func_00565DA0(0x6E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1C, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_00565790(0x72, o, 0, speed, 0);
        func_00565790(0xA0, o, 0, speed, 0);
        func_00565DA0(0x1C, o, 6, 0x41, 0, speed);
        func_00565DA0(0x46, o, 6, 0x42, 0, speed);
        func_00565DA0(0x72, o, 6, 0x41, 0, speed);
        func_00565DA0(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x1C, o, 1, speed, 0);
        func_00565790(0x36, o, 1, speed, 0);
        func_005658B0(0x3A, o, 2, 8, speed);
        func_00565DA0(0x1C, o, 6, 0x81, 0, speed);
        func_00565DA0(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x12C:
        func_005658B0(4, o, 2, 8, speed);
        break;
    case 0x130:
        func_005658B0(0x16, o, 2, 3, speed);
        func_00565C80(0x1E, o, 0, 0x7A, speed);
        func_00565790(0x30, o, 0, speed, 0);
        func_00565790(0x60, o, 0, speed, 0);
        break;
    case 0x133:
        func_00565790(0x26, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_005659F0(0x12, o, 0, 1, speed);
        func_005658B0(0x12, o, 2, 3, speed);
        func_00565C80(0xC, o, 2, 0, speed);
        func_00565C80(0x14, o, 3, 0, speed);
        break;
    case 0x134:
        func_00565790(0x18, o, 0, speed, 0);
        func_00565790(0x4A, o, 0, speed, 0);
        func_00565790(0x66, o, 0, speed, 0);
        func_005659F0(0x12, o, 0, 1, speed);
        func_005658B0(0x12, o, 2, 3, speed);
        func_00565C80(0x12, o, 2, 0, speed);
        func_00565C80(0x26, o, 3, 0, speed);
        break;
    case 0x135:
        func_00565790(0x1C, o, 0, speed, 0);
        func_00565790(0x1E, o, 0, speed, 0);
        func_00565790(0x52, o, 0, speed, 0);
        func_005659F0(0x1E, o, 0, 1, speed);
        func_005658B0(0x1E, o, 2, 3, speed);
        func_00565C80(0x1C, o, 2, 0, speed);
        func_00565C80(0x26, o, 3, 0, speed);
        break;
    case 0x172:
        func_00565790(0x10, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x174:
        func_00565790(0x14, o, 0, speed, 0);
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
    case 0x17A:
        func_00565820(0x12, o, 0, speed, 0);
        func_00565820(0x20, o, 0, speed, 0);
        break;
    case 0x17B:
        func_00565820(0x10, o, 0, speed, 0);
        func_00565820(0x16, o, 0, speed, 0);
        break;
    }
}


void func_0058BE00(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x1A, o, 0, speed, 0);
        func_00565790(0x46, o, 0, speed, 0);
        func_00565DA0(0x1A, o, 6, 0x81, 0, speed);
        func_00565DA0(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_00565790(0x1A, o, 0, speed, 0);
        func_00565790(0x4E, o, 0, speed, 0);
        func_00565790(0x7E, o, 0, speed, 0);
        func_00565790(0xB1, o, 0, speed, 0);
        func_00565DA0(0x1A, o, 6, 0x41, 0, speed);
        func_00565DA0(0x4E, o, 6, 0x42, 0, speed);
        func_00565DA0(0x7E, o, 6, 0x41, 0, speed);
        func_00565DA0(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_00565790(0x16, o, 1, speed, 0);
        func_00565790(0x30, o, 1, speed, 0);
        func_005658B0(0x34, o, 2, 8, speed);
        func_00565DA0(0x16, o, 6, 0x81, 0, speed);
        func_00565DA0(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x125:
        func_00565790(0x28, o, 0, speed, 0);
        func_00565790(0x3E, o, 0, speed, 0);
        break;
    case 0x12C:
        func_00565790(0xA, o, 0, speed, 0);
        func_005658B0(0xA, o, 2, 8, speed);

        break;
    }
}


void func_0058B550(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        func_00565790(0x2E, o, 0, speed, 0);
        func_00565790(0x66, o, 0, speed, 0);
        func_00565DA0(0x2E, o, 6, 0x81, 0, speed);
        func_00565DA0(0x66, o, 6, 0x82, 0, speed);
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
        func_00565790(0x14, o, 1, speed, 0);
        func_00565790(0x2A, o, 1, speed, 0);
        func_005658B0(0x2E, o, 2, 8, speed);
        func_00565DA0(0x14, o, 6, 0x81, 0, speed);
        func_00565DA0(0x2A, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_00565790(8, o, 0, speed, 0);
        func_00565790(0x18, o, 0, speed, 0);
        break;
    case 0x172:
        func_00565790(0x14, o, 0, speed, 0);
        break;
    case 0x174:
        func_00565790(0x10, o, 0, speed, 0);
        break;
    case 0x12C:
        func_00565790(0xE, o, 0, speed, 0);
        func_005658B0(0x10, o, 2, 3, speed);
        break;
    case 0x12D:
        func_005659F0(0xE, o, 0, 1, speed);
        func_005658B0(0xE, o, 2, 3, speed);
        func_00565C80(0xA, o, 2, 0, speed);
        func_00565C80(0x12, o, 3, 0, speed);
        break;
    case 0x12E:
        func_005659F0(0x12, o, 0, 1, speed);
        func_005658B0(0x12, o, 2, 3, speed);
        func_00565C80(0xE, o, 2, 0, speed);
        func_00565C80(0x16, o, 3, 0, speed);
        break;
    case 0x12F:
        func_005659F0(0xA, o, 0, 1, speed);
        func_005658B0(0xA, o, 2, 3, speed);
        func_00565C80(6, o, 2, 0, speed);
        func_00565C80(0xE, o, 3, 0, speed);
        break;
    case 0x130:
        func_005659F0(0x1E, o, 0, 1, speed);
        func_005658B0(0x1C, o, 2, 3, speed);
        func_00565C80(0x20, o, 0, 0x81, speed);
        func_00565C80(0x26, o, 3, 0, speed);
        func_00565C80(0x28, o, 0, 0x81, speed);
        func_00565C80(0x2E, o, 3, 0, speed);
        func_00565790(0x20, o, 0, speed, 0);
        func_00565790(0x68, o, 0, speed, 0);
        func_00565790(0x76, o, 0, speed, 0);
        break;
    case 0x131:
        func_005659F0(0x18, o, 0, 1, speed);
        func_005658B0(0x16, o, 2, 3, speed);
        func_00565C80(0x12, o, 2, 0, speed);
        func_00565C80(0x20, o, 3, 0, speed);
        break;
    case 0x132:
        func_005659F0(0x12, o, 0, 1, speed);
        func_005658B0(0x10, o, 2, 3, speed);
        func_00565C80(0xA, o, 2, 0, speed);
        func_00565C80(0x1C, o, 3, 0, speed);
        func_00565790(0x40, o, 0, speed, 0);
        break;
    case 0x133:
        func_005659F0(0x22, o, 0, 1, speed);
        func_005658B0(0x18, o, 2, 3, speed);
        func_00565C80(0x1A, o, 0, 0x82, speed);
        func_00565C80(0x20, o, 3, 0, speed);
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
        func_00565820(0x30, o, 0, speed, 0);
        func_00565820(0x62, o, 0, speed, 0);
        break;
    case 0x17A:
        func_00565820(4, o, 0, speed, 0);
        func_00565820(0x1A, o, 0, speed, 0);
        break;
    case 0x17B:
        func_00565820(0x14, o, 0, speed, 0);
        func_00565820(0x24, o, 0, speed, 0);
        break;
    }
}


#ifdef PLATFORM_PC
void pc_show_camera(void);         /* roomcams.c: the third-person camera in place of this one */
#define SHOW_CAMERA() pc_show_camera()
#else
#define SHOW_CAMERA() func_00345740()
#endif
void func_0058E7B0(void) {
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_a4;
    s32 temp_a5_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_v1;
    s32 var_a3;
    s32 var_a7;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 var_s5;
    u32 temp_v1_2;
    u8 *temp_a3;
    u8 temp_v0;
    u8 temp_v1_3;
    u8 var_s2;
    u8 var_s3;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a4_2;
    u8 *temp_a5;

    u8 *temp_s1;

    D_003AEF54[0] = 0;
    if ((s8)FIELD(D_003AEF50, u8, 0) != 0) {
        var_s3 = 0xFF;
        if ((u16) *D_003AEF56 != 0) {
            var_s3 = *D_003AEF55;
        } else {
            var_s5 = 0;
            var_s2 = 0xFF;
loop_16:
            temp_s0 = var_s5 & 0xFFFF;
            if (temp_s0 < FIELD(D_003AEF50, s8, 1)) {
                temp_s1 = D_003AEF50 + ((var_s5 & 0xFFFF) * 0x198);
                if ((FIELD(temp_s1, u8, 0x30) != 0) && (temp_v1 = var_s2 & 0xFF, ((s8)func_0058F720(var_s5, (u8 *)temp_s1 + 0x30) == 1))) {
                    if (temp_v1 == 0xFF) {
                        var_s2 = FIELD(temp_s1, u8, 0x197);
                        goto block_13;
                    }
                    temp_v0 = FIELD(temp_s1, u8, 0x197);
                    if (temp_v1 == temp_v0) {
                        var_v0 = var_s5 + 1;
                        if (FIELD(D_003AEF50, u8, 3) == temp_s0) {
                            goto block_13;
                        }
                    } else {
                        if (temp_v1 < (s32)temp_v0) {
                            var_s2 = temp_v0;
block_13:
                            var_s3 = var_s5 & 0xFF;
                        }
                        goto block_14;
                    }
                } else {
block_14:
                    var_v0 = var_s5 + 1;
                }
                var_s5 = var_v0 & 0xFFFF;
                goto loop_16;
            }
        }
        if ((var_s3 & 0xFF) == 0xFF) {
            var_s3 = 0;
            if (FIELD(D_003AEF50, u8, 3) == 0xFF) {
                goto block_21;
            }
            SHOW_CAMERA();
            return;
        }
block_21:
        temp_a0 = var_s3 & 0xFF;
        if (FIELD(D_003AEF50, u8, 3) == temp_a0) {
            var_v1 = var_s3 & 0xFF;
            if ((s32)FIELD(D_003AEF50, u8, 0x26) < 0xFF) {
                FIELD(D_003AEF50, u8, 0x26) += 1;
                goto block_40;
            }
            goto block_41;
        }
        var_v1_2 = var_s3 & 0xFF;
        if (FIELD(D_003AEF50, u8, 3) != 0xFF) {
            if ((s32)FIELD(((temp_a0 * 0x198) + D_003AEF50), u8, 0x197) < (s32)FIELD(((FIELD(D_003AEF50, u8, 3) * 0x198) + D_003AEF50), u8, 0x197)) {
                if ((s32)FIELD(D_003AEF50, u8, 0x26) < 8) {
                    FIELD(D_003AEF50, u8, 0x26) += 1;
                    SHOW_CAMERA();
                    return;
                }
                FIELD(D_003AEF50, s8, 4) = 1;
                var_v1_2 = var_s3 & 0xFF;
                goto block_30;
            }
            FIELD(D_003AEF50, s8, 4) = 1;
            var_v1_2 = var_s3 & 0xFF;
            goto block_30;
        }
block_30:
        FIELD(D_003AEF50, u8, 3) = var_s3;
        FIELD(D_003AEF50, u8, 0x26) = 0;
        temp_s0_2 = var_v1_2 * 0x198;
        func_0067FEB0(FIELD((temp_s0_2 + D_003AEF50), u8, 0x33));
        temp_a5 = D_003AEF50 + temp_s0_2;
        var_a7 = 0;
loop_38:
        temp_a4 = var_a7 & 0xFFFF;
        temp_v1_2 = var_a7 & 0xFFFF;
        if (temp_a4 < (s32)D_00470090.nParts) {
            var_v0_2 = temp_a4 & 0x1F;
            temp_a3 = &D_00470090.partFlags[temp_v1_2];
            D_00470090.partFlags[temp_v1_2] &= 0xFE;
            if (temp_a4 < 0) {
                var_v1_3 = 1 << var_v0_2;
                if (var_v0_2 != 0) {
                    var_v0_2 -= 0x20;
                    goto block_34;
                }
            } else {
block_34:
                var_v1_3 = 1 << var_v0_2;
            }
            if (FIELD(((u8 *)temp_a5 + ((temp_v1_2 >> 5) * 4)), s32, 0x184) & var_v1_3) {
                *temp_a3 |= 1;
            }
            var_a7 = (var_a7 + 1) & 0xFFFF;
            goto loop_38;
        }
        memcpy(D_003AEF6C, (u8 *)temp_a5 + 0x1B8, 8);
block_40:
        var_v1 = var_s3 & 0xFF;
block_41:
        var_a3 = 0;
        temp_a5_2 = var_v1 * 0x198;
        temp_a4_2 = D_003AEF50 + temp_a5_2;
        do {
            temp_a2 = var_a3 & 0xFFFF;
            if (FIELD(temp_a4_2, s32, 0x1C0) & (1 << temp_a2)) {
                FIELD(&D_0048AC10.unk0[temp_a2], s8, 0x290) = 1;
            } else {
                FIELD(&D_0048AC10.unk0[temp_a2], s8, 0x290) = 0;
            }
            var_a3 = (var_a3 + 1) & 0xFFFF;
            temp_a0_2 = temp_a5_2 + D_003AEF50;
        } while (var_a3 < 4);
        F2_D_003B31FC[0] = (s16)((u32)FIELD(temp_a0_2, u32, 0x1C4) >> 0x10);
        temp_v1_3 = FIELD(temp_a0_2, u8, 0x31);
        if (temp_v1_3 != 8) {
            temp_a0_3 = (u8 *)temp_a4_2 + 0x30;
            if (temp_v1_3 != 1) {
                func_0058ED80((u8 *)temp_a4_2 + 0x30);
            } else {
                D_003AEF68 = (s32)temp_a0_3;
                func_0058EC70(temp_a0_3);
            }
        } else {
            func_0058F230((u8 *)temp_a4_2 + 0x30);
        }
        SHOW_CAMERA();
    }
}


void func_00590B60(void) {
    s32 temp_a2;

    s32 var_a4;

    memset(D_003B2290, 0, 0x6000);
    D_0023BD8C = 0;
    D_0023BD88 = 0x80;
    var_a4 = 0;
    D_0023BD90 = NULL;
    do {
        temp_a2 = var_a4 & 0xFF;
        var_a4 = (var_a4 + 1) & 0xFF;
        D_00386410[temp_a2] = (s32)(D_003B2290 + (temp_a2 * 0xC0));
    } while (var_a4 < 0x80);
}


void func_0058EC30(f32 scale, s16 a, u8 b, s16 c) {
    u8 *temp_v0;

    F2_D_003B31F7[0] = 1;
    temp_v0 = func_00543800(NULL, func_005A94E0);
    if (temp_v0 != NULL) {
        FIELD(temp_v0, u8, 4) = b;
        FIELD(temp_v0, s16, 0x10) = a;
        FIELD(temp_v0, s16, 0x12) = c;
        FIELD(temp_v0, f32, 0x70) = scale;
        return;
    }
    F2_D_003B31F7[0] = 0;
}


s8 func_005902F0(f32 *pos, s8 range) {
    Vec3 v;

    s64 temp_s0;

    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    temp_s0 = (s8)((s64)range);
    FIELD(&v.x, f32, 0) = FIELD(pos, f32, 0);
    FIELD(&v.x, f32, 4) = (f32)FIELD(pos, f32, 4);
    FIELD(&v.x, f32, 8) = (f32)FIELD(pos, f32, 8);
    if (temp_s0 > 0) {
        v.y += 100.0f;
    }
    return ((func_001916E0(&v.x, D_00306338) < F2_D_00718DB0[temp_s0]) ? 1 : 0);
}


void *func_00590BF0(s32 a) {
    s32 temp_s1;

    if (D_0023BD88 == 0) {
        return NULL;
    }
    D_0023BD88 -= 1;
    temp_s1 = D_00386410[D_0023BD88];
    memset((u8 *) temp_s1, 0, 0xC0);
    if (D_0023BD90 == NULL) {
        D_0023BD8C = temp_s1;
        D_0023BD90 = (Zone *) temp_s1;
        FIELD(temp_s1, s32, 0x2C) = 0;
        FIELD(temp_s1, Zone *, 0x28) = NULL;
    } else if (a == 0) {
        FIELD(temp_s1, Zone *, 0x28) = (Zone *) D_0023BD90;
        FIELD(temp_s1, s32, 0x2C) = 0;
        FIELD(D_0023BD90, s32, 0x2C) = temp_s1;
        D_0023BD90 = (Zone *) temp_s1;
    } else {
        FIELD(temp_s1, Zone *, 0x28) = NULL;
        FIELD(temp_s1, s32, 0x2C) = (s32)D_0023BD8C;
        FIELD(D_0023BD8C, s32, 0x28) = temp_s1;
        D_0023BD8C = temp_s1;
    }
    return (u8 *) temp_s1;
}


void func_00591160(void *z) {
    f32 sp40[0x10];         /* (what is known: its address is handed on) */
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    DrawObjFull *temp_s0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a2;
    s32 temp_a4_2;
    s32 temp_a5;
    s32 temp_a6;
    u16 *temp_v1_10;
    u16 *temp_v1_2;
    u16 *temp_v1_3;
    u16 *temp_v1_4;
    u16 *temp_v1_6;
    u16 *temp_v1_7;
    u16 *temp_v1_8;
    u16 *temp_v1_9;
    s32 temp_a0;
    s32 temp_v1_12;
    s32 temp_v1_5;
    s32 temp_a4;
    s32 temp_v1;
    s32 temp_v1_11;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;

    temp_s0 = FIELD(z, DrawObjFull *, 0x34);
    temp_v1 = temp_s0->type;
    if (temp_v1 != 2) {
        if (temp_v1 != 1) {
            if (temp_v1 != 0) {
                goto block_148;
            }
            temp_a6 = FIELD(z, s32, 0x40);
            if ((FIELD((D_004747C1 + (temp_a6 * 0x60)), u8, 0) == 0) && !(*D_0048AFB4[D_00306590.unk1C] & (1 << temp_a6))) {
                temp_s0->unkAD0 = (s8) temp_a6;
                temp_a4 = FIELD(z, u8, 0x3E);
                if (temp_a4 == 5) {
                    if ((temp_s0->kind == D_0048BF60.unk1D) && (FIELD(z, s32, 0x60) == 0)) {
                        temp_a1 = FIELD(z, s32, 0x40);
                        if ((FIELD((D_004747C1 + (temp_a1 * 0x60)), u8, 0) == 0) && !(*D_0048AFB6[D_00306590.unk1C] & (1 << temp_a1))) {
                            temp_s0->unkAB8 = 1;
                            temp_s0->unkAD1 = 0xFF;
                            temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x18;
                            temp_a1_2 = FIELD(z, s32, 0x40);
                            if (!(FIELD((D_0048AFBA + (D_00306590.unk1C * 0xC)), u16, 0) & (1 << temp_a1_2))) {
                                func_005406B0((s32) D_00306590.unk1C, temp_a1_2, 3);
                                func_005406B0(FIELD(z, s32, 0x44), FIELD(z, s32, 0x48), 3);
                            }
                            D_00476DC5[D_0048BF60.unk1D] = 1;
                            if (func_001AF540(temp_s0) != 0) {
                                temp_v1_2 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                *temp_v1_2 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                            }
                            goto block_88;
                        }
                    }
                } else {
                    temp_a5 = 1 << FIELD(z, s32, 0x40);
                    if (*D_0048AFB0[D_00306590.unk1C] & temp_a5) {
                        if (FIELD(z, s32, 0x60) != 0) {
                            temp_s0->unkAB9 = 0;
                        } else if (temp_a4 != 6) {
                            if (temp_a4 != 2) {
                                if (func_001AF540(temp_s0) != 0) {
                                    func_00590B40(1);
                                    temp_v1_3 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_3 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                                }
                                if (FIELD(z, s32, 0x6C) == -2) {
                                    temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 9;
                                    if (func_001AF540(temp_s0) != 0) {
                                        func_005400A0(2, 0x28, 0x3C);
                                    }
                                    func_00540700((s32) D_00306590.unk1C, FIELD(z, s32, 0x40), 0);
                                    if (FIELD(z, u8, 0x72) != 0) {
                                        func_00540700(FIELD(z, s32, 0x44), FIELD(z, s32, 0x48), 0);
                                    }
                                } else {
                                    temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 5;
                                    if (func_001AF540(temp_s0) != 0) {
                                        temp_a0 = FIELD(z, u16, 0x68);
                                        if (temp_a0 != 0xFFFF) {
                                            func_00540100((s32) temp_a0, 0x14, 0x28, 3);
                                        }
                                        func_00590B40(1);
                                        temp_v1_4 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                        *temp_v1_4 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                                    }
                                }
                                goto block_56;
                            }
                            temp_v1_5 = *D_003967D6[temp_s0->unkC82];
                            if (((s32) temp_v1_5 >= 0x19E) && ((s32) temp_v1_5 < 0x1A2)) {
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x21;
                                temp_s0->unkAB8 = 1;
                                FIELD(z, s16, 0x64) = 0xC8;
                                if (func_001AF540(temp_s0) != 0) {
                                    temp_v1_6 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_6 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                                }
                                func_005C4260();
                            } else if (FIELD(z, s32, 0x6C) == temp_v1_5) {
                                if (func_001AF540(temp_s0) != 0) {
                                    func_00590B40(1);
                                    func_005400A0(2, 0x28, 0x3C);
                                    temp_v1_7 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_7 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                                }
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 3;
                                temp_s0->unkAB8 = 1;
                                func_00540700((s32) D_00306590.unk1C, FIELD(z, s32, 0x40), 0);
                                if (FIELD(z, u8, 0x72) != 0) {
                                    func_00540700(FIELD(z, s32, 0x44), FIELD(z, s32, 0x48), 0);
                                }
                                func_00583F10(temp_s0, (u16) FIELD(z, s16, 0x6C));
                                func_005C4260();
                            } else {
                                temp_s0->unkAB9 = 0;
                            }
                        } else if (FIELD(z, s16, 0x64) != 0) {
                            if (!(FIELD((D_0048AFBA + (D_00306590.unk1C * 0xC)), u16, 0) & temp_a5)) {
                                FIELD(z, s16, 0x64) = (s16) (FIELD(z, s16, 0x64) - ((s16)(func_00540F40(FIELD(z, s16, 0x66), temp_s0->unkC82))));
                            }
                            if (FIELD(z, s16, 0x64) <= 0) {
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x25;
                                func_00540700((s32) D_00306590.unk1C, FIELD(z, s32, 0x40), 0);
                                if (func_001AF540(temp_s0) != 0) {
                                    func_005400A0(2, 0x28, 0x3C);
                                }
                                if (FIELD(z, u8, 0x72) != 0) {
                                    func_00540700(FIELD(z, s32, 0x44), FIELD(z, s32, 0x48), 0);
                                }
block_56:
                                temp_s0->unkAB8 = 1;
                            } else {
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x23;
                                temp_s0->unkAB8 = 0;
                                func_001B70B0((f32 *)(FIELD(temp_s0->model, s32, 0x85C) + 0x30), F2_func_00543FD0((s32) FIELD(z, u8, 0x4C), 5));
                            }
                        }
                        temp_s0->unkABA = 0;
                        goto block_88;
                    }
                    if (temp_a4 != 2) {
                        if (temp_a4 == 6) {
                            return;
                        }
                        temp_a0_2 = FIELD(z, s32, 0x60);
                        if (temp_a0_2 != 3) {
                            if (temp_a0_2 != 1) {
                                if (temp_a0_2 != 0) {
                                    return;
                                }
                                if (func_001AF540(temp_s0) != 0) {
                                    if (FIELD((F2_D_00479736 + (FIELD(z, s32, 0x40) * 0x60)), s16, 0) == 0) {
                                        func_00590B40(1);
                                    }
                                    temp_v1_8 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                    *temp_v1_8 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                                }
                                temp_a1_3 = FIELD(z, s32, 0x40);
                                if (*D_0048AFB6[D_00306590.unk1C] & (1 << temp_a1_3)) {
                                    temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x27;
                                    if (func_001AF540(temp_s0) != 0) {
                                        func_005400A0(1, 0x28, 0x3C);
                                    }
                                } else {
                                    func_00540700((s32) D_00306590.unk1C, temp_a1_3, 3);
                                    func_00540700(FIELD(z, s32, 0x44), FIELD(z, s32, 0x48), 3);
                                    if (FIELD((F2_D_00479736 + (FIELD(z, s32, 0x40) * 0x60)), s16, 0) != 0) {
                                        temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x33;
                                    } else {
                                        temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 1;
                                        if (temp_s0->kind == D_0048BF60.unk1D) {
                                            temp_s0->unkABA = 1;
                                        }
                                    }
                                }
                                goto block_85;
                            }
                            if (func_001AF540(temp_s0) != 0) {
                                func_00590B40(1);
                                temp_v1_9 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                                *temp_v1_9 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                            }
                            temp_s0->unkACC = 140.0f;
                            temp_s0->unkAB9 = 0x1A;
                            temp_s0->unkABA = 1;
                            goto block_84;
                        }
                        if (func_001AF540(temp_s0) != 0) {
                            func_00590B40(1);
                            temp_v1_10 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                            *temp_v1_10 |= (1 << FIELD(z, s32, 0x40)) & 0xFFFF;
                        }
                        temp_s0->unkACC = 140.0f;
                        temp_s0->unkAB9 = 0x29;
                        temp_s0->unkABA = 1;
block_84:
block_85:
                        temp_s0->unkAB8 = 1;
                        temp_s0->unkAD1 = 0xFF;
                        if ((temp_s0->unkABA != 0) && (func_001AF540(temp_s0) != 0)) {
                            D_0048BF60.unk35 = (u8) FIELD(z, s32, 0x48);
                            D_0048BF60.unk37 = 1;
                            D_00306590.unk20 = D_00306590.unk1A;
                            D_00306590.unk22 = (u16) FIELD(z, s32, 0x44);
                        }
block_88:
                        func_0018FAB0(sp40, &D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)]);
                        temp_v1_11 = temp_s0->unkAB9;
                        if ((temp_v1_11 == 0x1A) || (temp_v1_11 == 0x29)) {
                            func_001913A0(sp30, D_006D7630[FIELD(z, s32, 0x54)], D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)].m[0]);
                        } else {
                            func_001913A0(sp30, D_006D7600[FIELD(z, s32, 0x54)], D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)].m[0]);
                        }
                        if ((FIELD(z, s8, 0x73) == 1) && (temp_s0->unkABA == 1)) {
                            FIELD(z, s8, 0x73) = -1;
                            temp_v1_12 = FIELD(z, u16, 0x6A);
                            func_00593920((s32) (temp_v1_12 & 0xF000) >> 0xC, temp_v1_12 & 0x1FF);
                        }
                        goto block_148;
                    }
                }
            }
        } else {
            temp_a1_4 = FIELD(z, s32, 0x40);
            if (FIELD((D_004747C1 + (temp_a1_4 * 0x60)), u8, 0) == 0) {
                temp_s0->unkAD0 = (s8) temp_a1_4;
                temp_s0->unkAD1 = 0xFF;
                if (*D_0048AFB0[D_00306590.unk1C] & (1 << FIELD(z, s32, 0x40))) {
                    temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 5;
                    temp_s0->unkABA = 0;
                    goto block_108;
                }
                temp_a0_3 = FIELD(z, s32, 0x60);
                if (temp_a0_3 != 3) {
                    if (temp_a0_3 != 1) {
                        if (temp_a0_3 != 0) {
                            return;
                        }
                        temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 1;
                        FIELD(temp_s0, s8, 0x1049) = (s8) FIELD(z, s32, 0x48);
                        FIELD(temp_s0, s8, 0x1171) = (s8) FIELD(z, s32, 0x44);
                        temp_s0->unkABA = 1;
                        goto block_108;
                    }
                    temp_s0->unkACC = 140.0f;
                    temp_s0->unkAB9 = 0x1A;
                    FIELD(temp_s0, s8, 0x1049) = (s8) FIELD(z, s32, 0x48);
                    FIELD(temp_s0, s8, 0x1171) = (s8) FIELD(z, s32, 0x44);
                    temp_s0->unkABA = 1;
                    goto block_108;
                }
                temp_s0->unkACC = 140.0f;
                temp_s0->unkAB9 = 0x29;
                FIELD(temp_s0, s8, 0x1049) = (s8) FIELD(z, s32, 0x48);
                FIELD(temp_s0, s8, 0x1171) = (s8) FIELD(z, s32, 0x44);
                temp_s0->unkABA = 1;
block_108:
                func_0018FAB0(sp40, &D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)]);
                temp_v1_13 = temp_s0->unkAB9;
                if ((temp_v1_13 == 0x1A) || (temp_v1_13 == 0x29)) {
                    func_001913A0(sp30, D_006D7630[FIELD(z, s32, 0x54)], D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)].m[0]);
                } else {
                    func_001913A0(sp30, D_006D7600[FIELD(z, s32, 0x54)], D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)].m[0]);
                }
                temp_s0->unkAB8 = 1;
                goto block_148;
            }
        }
    } else {
        temp_a2 = FIELD(z, s32, 0x40);
        temp_v1_14 = FIELD((D_004747C1 + (temp_a2 * 0x60)), u8, 0);
        if (temp_v1_14 != 2) {
            if (temp_v1_14 != 1) {
                temp_a4_2 = 1 << temp_a2;
                if (temp_v1_14 != 0) {
                    goto block_148;
                }
                if (*D_0048AFB0[D_00306590.unk1C] & temp_a4_2) {
                    temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x27;
                    goto block_135;
                }
                temp_a1_5 = FIELD(z, s32, 0x60);
                if (temp_a1_5 != 3) {
                    if (temp_a1_5 != 2) {
                        if (temp_a1_5 != 1) {
                            if (temp_a1_5 != 0) {
                                return;
                            }
                            if (*D_0048AFB4[D_00306590.unk1C] & temp_a4_2) {
                                temp_s0->unkAB9 = 7;
                            } else if (*D_0048AFB6[D_00306590.unk1C] & temp_a4_2) {
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 0x27;
                            } else {
                                temp_s0->unkAB9 = D_0023A8F0[FIELD(z, s32, 0x54)] + 1;
                            }
                            goto block_135;
                        }
                        temp_s0->unkACC = 168.0f;
                        temp_s0->unkAB9 = 0x1A;
                        goto block_135;
                    }
                    goto block_135;
                }
                temp_s0->unkACC = 168.0f;
                temp_s0->unkAB9 = 0x29;
block_135:
                func_0018FAB0(sp40, &D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)]);
                temp_v1_15 = temp_s0->kind;
                if ((temp_v1_15 != 0x2D) && (temp_v1_15 != 0x29) && (temp_v1_15 != 0x16) && (temp_v1_15 != 1)) {

                } else {
                    func_001913A0(sp30, (const f32 *)(F2_D_00719550 + (FIELD(z, s32, 0x48) * 0xC)), D_00470090.partMtx[FIELD(z, s32, 0x44)].m[0]);
                }
                temp_s0->unkAB8 = 1;
                goto block_148;
            }
        } else {
            temp_s0->unkAB9 = 7;
            temp_s0->unkAB8 = 1;
            func_0018FAB0(sp40, &D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)]);
            temp_v1_16 = temp_s0->kind;
            if ((temp_v1_16 != 0x2D) && (temp_v1_16 != 0x29) && (temp_v1_16 != 0x16) && (temp_v1_16 != 1)) {

            } else {
                func_001913A0(sp30, (const f32 *)(F2_D_00719550 + (FIELD(z, s32, 0x54) * 0xC)), D_00470090.partMtx[(s32) FIELD(z, s32, 0x4C)].m[0]);
            }
block_148:
            func_003404F0((f32 *)((Vec3 *) temp_s0->unkABC), (const f32 *)sp40, (const f32 *)sp30);
            temp_s0->unkAC8 = (FIELD(z, s32, 0x58) - 0x8000) & 0xFFFF;
            temp_s0->unkABB = (s8) (s32) FIELD(z, s32, 0x4C);
        }
    }
}


void func_00592720(Zone *z) {
    s32 *temp_s1;
    u16 *temp_a0_2;
    u16 temp_v1;

    u8 *temp_s0;

    temp_s1 = z->u.def;
    temp_s0 = z->who;
    switch (FIELD(temp_s0, u8, 2)) {
    case 1:
        break;
    case 0:
        if (FIELD(temp_s0, u8, 3) == D_0048BF60.unk1D) {
            if (func_001AF540((DrawObjFull *) temp_s0) != 0) {
                D_00306590.unk20 = D_00306590.unk1A;
                temp_a0_2 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                D_00306590.unk22 = (u16)FIELD(temp_s1, s32, 0x44);
                D_0048BF60.unk35 = (u8)FIELD(temp_s1, s32, 0x48);
                D_0048BF60.unk37 = 5;
                *temp_a0_2 |= (1 << FIELD(temp_s1, s32, 0x40)) & 0xFFFF;
            }
            FIELD(temp_s0, s32, 0xACC) = 0x430C0000;
            FIELD(temp_s0, s8, 0xAB9) = (s8)(D_0023A8F0[FIELD(z, s32, 0x54)] + 0x1F);
            FIELD(temp_s0, s8, 0xAB8) = 1;
            FIELD(temp_s0, s8, 0xABA) = 1;
            FIELD(temp_s0, s8, 0xAD0) = (s8)FIELD(temp_s1, s32, 0x40);
block_9:
            FIELD(temp_s0, s8, 0xAD1) = 0xFF;
        default:
            FIELD(temp_s0, s32, 0xAC8) = (s32)((FIELD(temp_s1, s32, 0x58) - 0x8000) & 0xFFFF);
            FIELD(temp_s0, s8, 0xABB) = (s8)FIELD(temp_s1, s32, 0x4C);
            if ((FIELD(temp_s0, u8, 2) == 0) && (FIELD(temp_s0, u8, 3) == D_0048BF60.unk1D) && (FIELD(temp_s1, s8, 0x73) == 1)) {
                FIELD(temp_s1, s8, 0x73) = -1;
                temp_v1 = FIELD(temp_s1, u16, 0x6A);
                func_00593920((s32)(temp_v1 & 0xF000) >> 0xC, temp_v1 & 0x1FF);
            }
        }
        break;
    case 2:
        FIELD(temp_s0, s8, 0xAB9) = 7;
        FIELD(temp_s0, s8, 0xAB8) = 1;
        FIELD(temp_s0, s32, 0xACC) = 0x43280000;
        goto block_9;
        break;
    }
}


void func_005928E0(Zone *z) {
    s32 *temp_s1;
    u16 *temp_a0_2;
    s32 temp_a0;
    u8 *temp_s0;

    temp_s1 = z->u.def;
    temp_s0 = z->who;
    temp_a0 = FIELD(temp_s0, u8, 2);
    if ((temp_a0 != 2) && (temp_a0 != 1)) {
        if (temp_a0 != 0) {

        } else {
            if (func_001AF540((DrawObjFull *) temp_s0) != 0) {
                temp_a0_2 = (u16 *)(D_0048AFB2 + (D_00306590.unk1C * 0xC));
                *temp_a0_2 |= (1 << FIELD(temp_s1, s32, 0x40)) & 0xFFFF;
                FIELD(temp_s0, s32, 0xBBC) = (s32) (FIELD(temp_s0, s32, 0xBBC) | 0x20000);
            }
            if (func_001AF4D0() == 1) {
                FIELD(temp_s0, s32, 0xBBC) = (s32) (FIELD(temp_s0, s32, 0xBBC) | 0x20000);
            }
        }
    }
    FIELD((D_004747C2 + (FIELD(temp_s1, s32, 0x40) * 0x60)), s8, 0) = 1;
}


void func_005956A0(Zone *z) {
    u8 *temp_s0;

    temp_s0 = z->who;
    if ((FIELD(temp_s0, u8, 2) == 0) && (func_001AF540((DrawObjFull *) temp_s0) != 0)) {
        func_00588D30(8, 9, D_006D67C4, (s32)FIELD(temp_s0, u8, 3));
        D_00387F50[0] = (s32)FIELD(z, u8, 0x44);
        FIELD(D_00387F54, s32 *, 0) = z->u.def;
    }
}

#endif

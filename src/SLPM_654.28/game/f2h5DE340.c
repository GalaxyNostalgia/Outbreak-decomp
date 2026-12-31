#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "actor.h"
#include "enemy.h"
#include "enemykind.h"
#include "jobs.h"
#include "leech.h"
#include "model.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
s32 func_0061D9A0(DrawObjFull *o);

#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)
s32 printf(const char *fmt, ...);

DrawObjFull *F2_func_0060F750(u8 *arg0);
DrawObjFull *func_006350A0(DrawObjFull *o);
extern DrawObjFull *D_0023BDF4;
extern Thing D_003FFCA0[50];



extern f32 D_00239D30;
extern f32 D_00239DDC;
extern f32 D_00239E70;
extern f32 D_00239E98;
extern f32 D_00239E9C;
extern f32 D_0023BEE0;
extern f32 D_0023BEE8;
extern f32 D_006DB8A0[2][3];
extern f32 D_006F6E80[];
extern f32 D_0070EED0[][3];
extern f32 F2_D_0024928C;
extern f32 F2_D_00249C78;
extern f32 F2_D_00249C88;
extern f32 F2_D_0024B138;
extern f32 F2_D_0024B140;
extern f32 F2_D_00729410[];
extern s16 D_0023BECC;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 D_006DC220[][4];
extern s16 D_006DC360[];
extern s16 D_006DC368[];
extern s16 D_006DC370[];
extern s16 D_006DC378[];
extern s16 D_006DC388[];
extern s16 D_006DC428[];
extern s16 D_006DC430[];
extern s16 D_006DC480[];
extern s16 D_006DC488[];
extern s16 D_006DC490[];
extern s16 D_006DC770[];
extern s16 D_0070EE50[];
extern s16 D_0070F540[2][10];
extern s32 D_0023BEC0;
extern s32 D_0023BEC4;
extern s32 D_00389660;
extern s32 D_006DAE90[];
extern s32 D_006DAEB0[];
extern s32 D_006DAEE0[];
extern s32 D_006DAF00[];
extern s32 D_006DAF30[];
extern s32 D_006DBC20[];
extern s32 D_006DBC30[];
extern s32 D_006DBC50[];
extern s32 D_006DBC80[];
extern s32 D_006F6E40[];
extern s32 D_006FB4A0[];
extern s32 D_0070E6D0[];
extern s32 F2_D_00249B48[];
extern s32 F2_D_0071CCB0[];
extern s32 F2_D_0071CCC8[];
extern s32 F2_D_0071CCE0[];
extern s32 F2_D_0071CD10[];
extern s32 F2_D_0071CD20[];
extern s32 F2_D_0071CE20[];
extern s32 F2_D_0071CE80[];
extern s32 F2_D_0073C200[];
extern s64 F2_D_00249C80;
extern s8 D_0023ABE8[8];
extern s8 D_0023ABF0[8];
extern s8 D_0023BEC8;
extern s8 D_0023BED0[];
extern s8 D_0023BEF4;
extern s8 D_0023BEF8;
extern s8 D_0023BEFC;
extern s8 D_0023BF00;
extern u16 D_0038968C[];
extern u16 D_006FB590[];
extern u32 D_0023BE14;
extern u32 D_006E6C70[];

extern u8 D_0023AB4C[4];
extern u8 D_0023BEEC;
extern u8 D_0023BEF0;


extern u8 D_003E8233[];
extern u8 D_006DAE00[];

extern u8 D_006DC118[];
extern u8 D_006DC130[];
extern u8 D_006DC138[];
extern u8 D_006DC270[];
extern u8 D_006DC2D0[];
extern u8 D_006DC320[];
extern u8 D_006DC3E0[];
extern u8 D_006DC3E8[];
extern u8 D_006DC3F0[];
extern u8 D_006DC3F8[];
extern u8 D_006DC400[];
extern u8 D_006DC408[];
extern u8 D_006DC710[];
extern u8 D_006DC750[];
extern u8 D_006E78F4[];
extern u8 D_0070E750[];
extern u8 D_0070EF90[];
extern u8 D_0071A052[];
extern u8 D_0071A054[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern u8 D_0071A08C[];
extern u8 F2_D_00249C7C;
extern u8 F2_D_00719060[];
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
extern u8 F2_D_0071E088[];
extern u8 F2_D_00752B48[];
extern u8 F2_D_00752B58[];
extern u8 F2_D_00752B60[];
extern u8 F2_D_00752BA0[];
extern u8 F2_D_00752C00[];
extern u8 F2_D_00752C80[];
extern u8 F2_D_00752CE0[];
extern u8 F2_D_00752E00[];
extern u8 F2_D_00752E40[];
extern u8 F2_D_00752E80[];
extern u8 F2_D_00752EB0[];
extern u8 F2_D_00752EE0[];
extern u8 F2_D_00752F10[];
extern u8 F2_D_00752F60[];
extern u8 F2_D_00760631[];
extern u8 F2_D_00766730[];
f32 func_00191B50(f32 y, f32 x);
f32 func_005794A0(Thing *t, s8 i);
f32 func_00579870(Thing *t, s8 i);
s16 func_00579590(Thing *t, s8 who);
s16 func_005E7280(void *s, f32 *push);
s16 func_005F2050(Thing *t, f32 *normal, f32 *at);
s16 func_00602F10(Thing *t, f32 x, f32 z);
s16 func_006033A0(u8 n);
s32 F2_func_005E9800(Thing *arg0);
s32 F2_func_005E9AC0(u8 *arg0);
s32 F2_func_005F54D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4);
s32 F2_func_00603C10(DrawObjFull *arg0);
s32 F2_func_00603ED0(DrawObjFull *arg0);
s32 F2_func_00604250(DrawObjFull *arg0);
s32 F2_func_00604CE0(DrawObjFull *arg0);
s32 F2_func_00605260(DrawObjFull *arg0);
s32 F2_func_00610380(f32 *arg0, s8 arg1);
s32 F2_func_00610390(f32 *arg0, s8 arg1, s16 arg2);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_00611B60(Thing *arg0, DrawObjFull *arg1, u32 arg2, f32 fparg0);
s32 F2_func_00613CA0(s32 arg0, f32 *arg1, u32 arg2);
s32 F2_func_00613D80(u8 *arg0, f32 *arg1, f32 *arg2, u32 arg3);
s32 F2_func_00615C30(s32 a0, s32 a1, f32 f0);
s32 F2_func_00615D30(s32 a0, s32 a1);
s32 F2_func_00615DB0(s32 a0, s32 a1, s32 a2, f32 f0);
s32 F2_func_0063DF80(void *arg0);
s32 F2_func_0068BC10(s32 arg0);
s32 func_00111AF0(s32 arg0, s32 arg1);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
void func_00540260(void *, u8);
s32 func_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s32 func_005519C0(u8, void *, void *, void *);

s32 func_00551C20(s32);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);


s32 func_005E43C0(Thing *t);
void func_005E5AF0(void *, void *, s32);

s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
s32 func_005E9EE0(f32 *p, void *c, f32 *out, f32 r);
s32 func_005F00B0(Thing *t);
s32 func_005F4080(Npc *n);
s32 func_005F5D70(DrawObjFull *o);

s32 func_005F6DB0(DrawObjFull *o);
s32 func_005F78F0(DrawObjFull *o);

s32 func_00602040(s32 *f, s32 unused, void *nodes, s32 n, u8 *mat);


s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r);
s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r);


s32 func_00605490(u8 ch, u8 mask);


s32 func_0060E5B0(Thing *t, s8 *point, s16 *turn, f32 *pos);
s32 func_0061D7A0(DrawObjFull *o, u8 b);


s32 func_0062E0F0(DrawObjFull *obj);
s32 func_00635970(DrawObjFull *o);

s32 func_00636F60(DrawObjFull *o);
s32 func_0063C1B0(DrawObjFull *o, u8 how);
u8 func_00679E60(void *, s16, s16);
void func_00679ED0(void *, void *, s16);
s32 func_0067E360(u8 slot, void *o);
void func_00683590(void *, u8);
s32 F2_func_005EB980(u8 *arg0, s32 arg1);
s32 F2_func_00611600(s32 arg0, s32 arg1, s32 arg2);
s8 func_005E8180(void *s, f32 *out, s8 k);
s8 func_006022B0(const f32 *pos, s8 group, s16 ang, s32 flags);

s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s8 func_00631060(DrawObjFull *o);
u16 func_0055D060(DrawObjFull *o, u16 m);
u16 func_00579660(Thing *t, s8 i);
u16 func_005799C0(Thing *t, s8 i);
u16 func_00635120(DrawObjFull *p);
u8 F2_func_0068C420(s32 arg0);
u8 func_00558260(DrawObjFull *o, s16 turn);
u8 func_005797A0(Thing *t, s8 i);
u8 func_005C14C0(DrawObjFull *o, u16 id);
u8 func_00634640(DrawObjFull *p, s32 a);

void *func_00595FF0(s32 *corners, s32 bottom, s32 top);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);


void F2_func_005DFD50(Thing *arg0, f32 fparg0);
void F2_func_005E04D0(s32 arg0, DrawObjFull *arg1, s32 arg2, f32 fparg0);

void F2_func_005E5380(DrawObjFull *arg0);
void F2_func_005E57A0(Thing *arg0);
void F2_func_005E5A30(DrawObjFull *arg0);
void F2_func_005E5BC0(Thing *arg0);
void F2_func_005E5D20(DrawObjFull *arg0);
void F2_func_005E5ED0(u8 *arg0);
void F2_func_005E5F00(DrawObjFull *arg0);
void F2_func_005E6050(DrawObjFull *arg0);
void F2_func_005E6180(DrawObjFull *arg0);
void F2_func_005E6280(DrawObjFull *arg0);
void F2_func_005E6320(DrawObjFull *arg0);
void F2_func_005E6640(u8 *arg0);
void F2_func_005E68A0(u8 *arg0);
void F2_func_005E68C0(Thing *arg0);
void F2_func_005E6D50(DrawObjFull *arg0);
void F2_func_005E7090(DrawObjFull *arg0);
void F2_func_005E7280(Thing *arg0);
void F2_func_005E7490(DrawObjFull *arg0);
void F2_func_005E7610(DrawObjFull *arg0);
void F2_func_005E7790(u8 *arg0);
void F2_func_005E77B0(u8 *arg0);
void F2_func_005E77D0(DrawObjFull *arg0);
void F2_func_005E78B0(Thing *arg0);
void F2_func_005E7B10(DrawObjFull *arg0);
void F2_func_005E7C40(DrawObjFull *arg0);
void F2_func_005E8020(DrawObjFull *arg0);
void F2_func_005E8310(DrawObjFull *arg0);
void F2_func_005E8AB0(u8 *arg0);
void F2_func_005E8D90(Thing *arg0);
void F2_func_005E8E70(Thing *arg0);
void F2_func_005E8EF0(Thing *arg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E9140(u8 *arg0);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void F2_func_005E9730(Thing *arg0, s32 arg1, u8 arg2);
void F2_func_005E9C10(u8 *arg0);
void F2_func_005E9C40(u8 *arg0, s32 arg1);
void F2_func_005EA0E0(Thing *arg0);
void F2_func_005EF370(Thing *arg0);
void F2_func_005EFB90(Thing *arg0);
void F2_func_005F19D0(Thing *arg0);
void F2_func_005F1A50(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_0060ABC0(DrawObjFull *arg0);
void F2_func_0060E340(DrawObjFull *arg0);
void F2_func_0060E6C0(DrawObjFull *arg0);
void F2_func_0060EAF0(DrawObjFull *arg0);
void F2_func_0060ED50(DrawObjFull *arg0);
void F2_func_0060EF00(DrawObjFull *arg0);
void F2_func_0060F7C0(u8 *arg0);
void F2_func_0060FB40(DrawObjFull *arg0);
void F2_func_00611EC0(Thing *arg0);
void F2_func_00612870(u8 *arg0, s32 arg1);
void F2_func_00612E00(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00612FE0(Thing *arg0, u32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1);
void F2_func_00613330(void);
void F2_func_0068AA40(u8 item, s32 a1);
void F2_func_0068AA90(u8 arg0, s32 arg1);
void F2_func_0068BA70(s32 arg0, void *arg1);
void F2_func_0068BB30(s32 arg0, void *arg1);
void F2_func_007101B0(Thing *arg0);
void func_001911F0(Mat44 *m, Vec3 *dir, Vec3 *up);
void func_001918A0(f32 *dst, const f32 *src);
void func_001AF240(s32 player);
void func_001B7060(f32 *pos, s32 id, s32 flag);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_00540080(u16 n);

void func_00540270(DrawObjFull *o, u8 model, u8 how);
void func_005408B0(DrawObjFull *o);
void func_005408C0(DrawObjFull *o);


void func_00579A40(Thing *t, void *target);
void func_00581560(u8 i);

void func_005A4490(DrawObjFull *o, s32 id, f32 a, f32 b);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
void func_005ADB20(DrawObjFull *o);
void func_005C5A90(DrawObjFull *o, s32 a);


void func_005D9380(Thing *t);
void func_005DDFB0(Thing *t);
void func_005DFD20(Thing *t);
void func_005E0770(Thing *t);
void func_005E1450(Thing *t);
void func_005E1870(Thing *t);
void func_005E1AA0(Thing *t);
void func_005E2320(Thing *t);
void func_005E30B0(Thing *t);
void func_005E3900(Thing *t);
void func_005E39E0(Thing *t);
void func_005E3A90(Thing *t);
void func_005E3AF0(Thing *t, s32 look);
void func_005E3ED0(Thing *t, s32 motion);
void func_005E3FB0(Thing *t, s32 motion);
void func_005E4000(Thing *t);
void func_005E41A0(Thing *t, u8 act, u8 step);
void func_005E47A0(Thing *t);

void func_005E8410(const f32 *v, f32 *acc);
void func_005E9DA0(void *c, void *out);
void func_005EA470(DrawObjFull *o);


void func_005EE3A0(Thing *t);
void func_005EEC30(Thing *t);

void func_005EFCC0(Thing *t);
void func_005F02B0(Thing *t);
void func_005F0440(Thing *t);
void func_005F06E0(Thing *t, u8 act, u8 step);
void func_005F0900(Thing *t);
void func_005F10B0(Thing *t);
void func_005F11F0(Thing *t);
void func_005F15A0(Thing *t);
void func_005F22D0(Thing *t);
void func_005F23E0(Thing *t);
void func_005F2810(Thing *t, s32 motion, f32 start);
void func_005F2F30(Thing *t);
void func_005F37D0(Actor *a);
void func_005F3B60(Npc *n);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F4B30(u8 slot);
void func_005F8320(DrawObjFull *o);
void func_005F8560(DrawObjFull *o);
void func_005F8C40(DrawObjFull *o);
void func_005FA230(DrawObjFull *o);
void func_005FA590(DrawObjFull *o);
void func_005FAD10(DrawObjFull *o);
void func_005FAF20(DrawObjFull *o);
void func_005FBF80(DrawObjFull *o);
void func_005FC940(DrawObjFull *o);
void func_005FD010(DrawObjFull *o);
void func_005FD210(DrawObjFull *o);
void func_005FD460(DrawObjFull *o);
void func_005FD740(DrawObjFull *o);
void func_005FE0F0(DrawObjFull *o);
void func_005FE8F0(DrawObjFull *o);
void func_005FED60(DrawObjFull *o);
void func_005FF150(DrawObjFull *o);
void func_005FF8E0(DrawObjFull *o);
void func_005FFD50(DrawObjFull *o);
void func_00600230(DrawObjFull *o);
void func_006012C0(DrawObjFull *o);
void func_00601530(DrawObjFull *o);
void func_00601D10(Thing *t);
void func_00601ED0(Thing *t);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00604220(Thing *t, s16 a);
void func_00604520(Thing *t, s16 a);
void func_00604870(Thing *t, f32 a, f32 b, s32 c, u8 d);


void func_00605140(Thing *t, DrawObjFull *o, u32 d, u8 c, u8 npc, u8 i, f32 k);
void func_006054B0(Thing *t, u32 d, u8 c, u8 npc, u8 i);

void func_00631760(DrawObjFull *o, u8 what, s32 kind);
void func_00634260(DrawObjFull *o, u8 a);
void func_00634420(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void func_00634580(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);
void func_00635920(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_0063A5F0(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E360(DrawObjFull *o, u8 kind, u8 item);
void func_00652B50(Npc *o, u8 kind);

void func_0067E290(u8 slot);


void F2_func_005E51D0(DrawObjFull *arg0) {
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        func_0060E190((Thing *) arg0, 0, (s8)arg0->unkB9D[0]);
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_005E8D90((Thing *) arg0);
        } else {
            func_0060E190((Thing *) arg0, 1, (s8)arg0->unkB9D[0]);
            func_00679ED0((Thing *) arg0, (f32 *) &arg0->unkC50, arg0->unkBDC[1]);
            if (func_00604000((Thing *) arg0, 0xFA) != 0) {
                arg0->act[2] += 1;
                arg0->unkC = func_006033A0(arg0->unkC88[0xA]);
            }
        }
        func_0055C030((Thing *) arg0, *D_006F4DC0[FIELD(arg0, u8, 0xBB9)]);
        break;
    case 2:
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            if (func_00604000((Thing *) arg0, 0xFA) != 0) {
                F2_func_005E8E70((Thing *) arg0);
            } else {
                arg0->act[2] = 1;
            }
        }
        func_0060E190((Thing *) arg0, 1, (s8)arg0->unkB9D[0]);
        func_00679ED0((Thing *) arg0, (f32 *) &arg0->unkC50, arg0->unkBDC[1]);
        func_0055C030((Thing *) arg0, *D_006F4DC0[FIELD(arg0, u8, 0xBB9)]);
        break;
    }
}


void F2_func_005E5380(DrawObjFull *arg0) {
    s16 temp_v1_2;

    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC = 0x1E;
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        F2_func_005E9C40((u8 *) arg0, 0);
        break;
    case 1:
        if (arg0->unkC != 0) {
            arg0->unkC--;
            if (arg0->unkC <= 0) {
                arg0->unkC = 0;
            }
            func_0055C030((Thing *) arg0, 1.0f);
            F2_func_005E9C40((u8 *) arg0, 1);
            temp_v1_2 = arg0->unkE - 1;
            arg0->unkE = temp_v1_2;
            if (temp_v1_2 <= 0) {
                F2_func_005E8EF0((Thing *) arg0);
            }
            return;
        }
        if (F2_func_005E9800((Thing *) arg0) != 0) {
            F2_func_005E9C40((u8 *) arg0, 0);
            return;
        }
        func_0055C030((Thing *) arg0, 1.0f);
        F2_func_005E9C40((u8 *) arg0, 1);
        temp_v1_2 = arg0->unkE - 1;
        arg0->unkE = temp_v1_2;
        if (temp_v1_2 <= 0) {
            F2_func_005E8EF0((Thing *) arg0);
        }
        break;
    }
}


void F2_func_005E57A0(Thing *arg0) {
    u8 frame[0x50];
    Vec3 v2;
    Vec3 v;

    u8 temp_a0;

    arg0->visible = 1;
    func_00604000(arg0, 0xFA);
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->act[2] = temp_a0 + 1;
        if (func_0060E5B0(arg0, (s8 *) &arg0->unkAD0, (s16 *) &arg0->unkAC8, arg0->unkABC) == 0) {
            F2_func_005E90D0((u8 *) arg0, 1, 0);
            return;
        }
        FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_0071CD40, s64, 0);
        FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_0071CD40, f32, 8);
        func_00191590((f32 *)(frame + 0x20), (F2_D_0024928C * (f32)FIELD(arg0, u16, 0xAC8)) / 65536.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) arg0->unkABC), (const f32 *)((Vec3 *) (frame + 0x20)));
        F2_func_005E94F0((DrawObjFull *) arg0, 1, 0);
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->act[2] = temp_a0 + 1;
        arg0->unkE = 0x3C;
        FIELD(&v2.x, f32, 0) = arg0->pos[0];
        FIELD(&v2.x, f32, 4) = (f32)arg0->pos[1];
        FIELD(&v2.x, f32, 8) = (f32)arg0->pos[2];
        FIELD(&v.x, f32, 0) = arg0->unkABC[0];
        FIELD(&v.x, f32, 4) = (f32)arg0->unkABC[1];
        FIELD(&v.x, f32, 8) = (f32)arg0->unkABC[2];
        v2.y += 20.0f;
        v.y += 20.0f;
        if (func_00549860(&v2.x, &v.x, 0x20FFFF, 0, (s32 *)(frame + 0x4C)) == 1) {
            arg0->unkC9B = func_00602A20(arg0->unkC44, arg0->unkABC, arg0->pos);
            arg0->unk10 = 0;
        } else {
            arg0->unkC44[0] = arg0->unkABC[0];
            arg0->unkC44[1] = arg0->unkABC[1];
            arg0->unkC44[2] = arg0->unkABC[2];
            arg0->unk10 = 1;
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDA);
        if (F2_func_00615C30((s32)arg0->unkC44, (s32)arg0->pos, 80.0f) != 0) {
            if (arg0->unk10 != 0) {
                if ((s32)arg0->unkAD0 >= 0x10) {
                    F2_func_005E90D0((u8 *) arg0, 7, 1);
                    return;
                }
                F2_func_005E90D0((u8 *) arg0, 7, 0);
                return;
            }
            arg0->act[2] = 1;
            return;
        }
        if (arg0->unkC94 & 0x800) {
            F2_func_005E8E70(arg0);
        }
    case 3:
        break;
    }
}


void F2_func_005E5A30(DrawObjFull *arg0) {
    s32 temp_s0;

    temp_s0 = arg0->unk24;
    arg0->visible = 1;
    arg0->unk54A |= 5;
    switch (arg0->act[2]) {
    case 0:
        if (temp_s0 == 0) {
            F2_func_005E8EF0((Thing *) arg0);
            return;
        }
        arg0->act[2]++;
        FIELD(arg0, s16, 0x9A) = (s16)arg0->unkC;
        func_00602250((f32 *) &arg0->unkC50, func_006022A0((const f32 *)(temp_s0 + 0x38), 8) & 0xFF);
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        if ((temp_s0 == 0) || !(FIELD(temp_s0, s32, 0xBB8) & 0x800)) {
            F2_func_005E8EF0((Thing *) arg0);
            return;
        }
        F2_func_00615DB0((s32)arg0, (s32) &arg0->unkC50, (s32)F2_D_0071CD50, 10.0f);
        if (func_00679E60((Thing *) arg0, (s16)(s16)(FIELD(arg0, s16, 0x9A) - arg0->unk92), 0x400) != 0) {
            arg0->act[2] += 1;
            F2_func_005E94F0(arg0, 5, 0);
        }
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E8EF0((Thing *) arg0);
        }
        break;
    }
}


void F2_func_005E5BC0(Thing *arg0) {
    s16 temp_v1_2;

    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC = 0x1E;
        arg0->unkE = 0x3C;
        func_0060E2D0(arg0, 0);
        F2_func_005E94F0((DrawObjFull *) arg0, 1, 0);
        func_0055C4E0(arg0);
        F2_func_005E9C10((u8 *) arg0);
        break;
    case 1:
        if (arg0->unkC > 0) {
            arg0->unkC--;
            if (arg0->unkC <= 0) {
                arg0->unkC = 0;
            }
            func_0060E2D0(arg0, 1);
            func_00679ED0(arg0, arg0->unkC44, arg0->unkBDC);
            func_0055C030(arg0, 1.0f);
            F2_func_005E9C40((u8 *) arg0, 1);
            if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
                F2_func_005E8D90(arg0);
                return;
            }
            temp_v1_2 = arg0->unkE - 1;
            arg0->unkE = temp_v1_2;
            if (temp_v1_2 <= 0) {
                F2_func_005E8EF0(arg0);
            }
            return;
        }
        if (F2_func_005E9800(arg0) != 0) {
            F2_func_005E9C10((u8 *) arg0);
            return;
        }
        func_0060E2D0(arg0, 1);
        func_00679ED0(arg0, arg0->unkC44, arg0->unkBDC);
        func_0055C030(arg0, 1.0f);
        F2_func_005E9C40((u8 *) arg0, 1);
        if (!(func_00604000(arg0, 0xFA) & 0xFF)) {
            F2_func_005E8D90(arg0);
            return;
        }
        temp_v1_2 = arg0->unkE - 1;
        arg0->unkE = temp_v1_2;
        if (temp_v1_2 <= 0) {
            F2_func_005E8EF0(arg0);
        }
        break;
    }
}


void F2_func_005E5D20(DrawObjFull *arg0) {
    s16 temp_v1_2;

    arg0->visible = 1;
    arg0->unk54A = 5;
    arg0->unkC88[6] = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        FIELD(arg0, s16, 0xCD4) = 0x14;
        arg0->unkCB8 = (s32)float_bits(((*(f32 *)&arg0->unkCB8) / (f32)FIELD(arg0, s16, 0xCD4)));
        FIELD(arg0, f32, 0xCCC) = (f32)(FIELD(arg0, f32, 0xCCC) / (f32)FIELD(arg0, s16, 0xCD4));
        FIELD(arg0, f32, 0xCD0) = (f32)(FIELD(arg0, f32, 0xCD0) / (f32)FIELD(arg0, s16, 0xCD4));
        FIELD(arg0, s16, 0xCD8) = (s16)((s16)FIELD(arg0, s16, 0xCD8) / (s16)FIELD(arg0, s16, 0xCD4));
        if (arg0->unkCDA[0] != 0) {
            F2_func_005E94F0(arg0, 2, 0);
            func_0055C4E0((Thing *) arg0);
            return;
        }
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->unk38), (const f32 *)((Vec3 *) &arg0->unkCB8), (const f32 *)((Vec3 *) arg0->unk38));
        arg0->unk92 += FIELD(arg0, s16, 0xCD8);
        temp_v1_2 = FIELD(arg0, s16, 0xCD4) - 1;
        FIELD(arg0, s16, 0xCD4) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            arg0->unk38[0] = FIELD(arg0, f32, 0xCBC);
            arg0->unk38[1] = FIELD(arg0, f32, 0xCC0);
            arg0->unk38[2] = FIELD(arg0, f32, 0xCC4);
            arg0->unk92 = FIELD(arg0, s16, 0xCD6);
            arg0->act[0] = arg0->unkCD0[2];
            arg0->act[1] = arg0->unkCD0[3];
            arg0->act[2] = FIELD(arg0, u8, 0xCDC);
            arg0->act[3] = FIELD(arg0, u8, 0xCDD);
            arg0->unkC = arg0->unkCD6;
            arg0->unkE = arg0->unkCD8;
        }
        break;
    }
}


void F2_func_005E5ED0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 1;
    ((s16 (*)(u8 *)) F2_D_0071CCB0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005E5F00(DrawObjFull *arg0) {
    u8 temp_a1;

    u8 var_v0;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unk10 = arg0->unkBDC[0] + arg0->unk92;
        arg0->unkF4[0x21] &= 0xFE;
        if (arg0->unkC != 0) {
            F2_func_005E94F0(arg0, 6, 0);
            return;
        }
        F2_func_005E94F0(arg0, 0xF, 0);
        break;
    case 1:
        if (!(arg0->unk1E4 < 6.0f)) {
            var_v0 = temp_a1 + 1;
            if (arg0->unk1E4 <= 16.0f) {
                if (func_00679E60((Thing *) arg0, (s16)(s16)(arg0->unk10 - arg0->unk92), 0xA00) != 0) {
                    var_v0 = arg0->act[2] + 1;
                    goto block_11;
                }
            } else {
block_11:
                arg0->act[2] = var_v0;
            }
        }
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E90D0((u8 *) arg0, 1, 7);
        }
        break;
    }
}


void F2_func_005E6050(DrawObjFull *arg0) {
    u8 temp_a1;

    u8 var_v0;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unk10 = arg0->unkBDC[0] + arg0->unk92;
        arg0->unkF4[0x21] &= 0xFE;
        F2_func_005E94F0(arg0, 5, 0);
        break;
    case 1:
        if (!(arg0->unk1E4 < 6.0f)) {
            var_v0 = temp_a1 + 1;
            if (arg0->unk1E4 <= 16.0f) {
                if (func_00679E60((Thing *) arg0, (s16)(s16)(arg0->unk10 - arg0->unk92), 0xA00) != 0) {
                    var_v0 = arg0->act[2] + 1;
                    goto block_9;
                }
            } else {
block_9:
                arg0->act[2] = var_v0;
            }
        }
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E90D0((u8 *) arg0, 1, 7);
        }
        break;
    }
}


void F2_func_005E6180(DrawObjFull *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkF4[0x21] &= 0xFE;
        F2_func_005E94F0(arg0, 3, 0);
        break;
    case 1:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->act[2] += 1;
            arg0->unk92 -= 0x8000;
            F2_func_005E94F0(arg0, 4, 0);
        }
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E90D0((u8 *) arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005E6280(DrawObjFull *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkF4[0x21] &= 0xFE;
        F2_func_005E94F0(arg0, 7, 0);
        break;
    case 1:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E90D0((u8 *) arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005E6320(DrawObjFull *arg0) {
    u8 temp_a1;

    u8 var_v0;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unk10 = arg0->unkBDC[0] + arg0->unk92;
        arg0->unkF4[0x21] &= 0xFE;
        F2_func_005E94F0(arg0, 8, 0);
        break;
    case 1:
        if (!(arg0->unk1E4 < 6.0f)) {
            var_v0 = temp_a1 + 1;
            if (arg0->unk1E4 <= 16.0f) {
                if (func_00679E60((Thing *) arg0, (s16)(s16)(arg0->unk10 - arg0->unk92), 0xA00) != 0) {
                    var_v0 = arg0->act[2] + 1;
                    goto block_9;
                }
            } else {
block_9:
                arg0->act[2] = var_v0;
            }
        }
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            arg0->unkF4[0x21] |= 1;
            F2_func_005E90D0((u8 *) arg0, 1, 2);
        }
        break;
    }
}


void F2_func_005E6640(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_0071CCC8[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_005E68A0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0071CCE0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005E7090(DrawObjFull *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x200);
    FIELD(arg0, s8, 0xBBD) = 1;
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC88[6] = 1;
        F2_func_005E94F0(arg0, 1, 0);
        func_0055C4E0((Thing *) arg0);
        F2_func_00615DB0((s32)arg0, (s32)arg0->unkABC, (s32)F2_D_0071CD50, 5.0f);
        break;
    case 1:
        arg0->unkC88[6] = 1;
        func_0055C030((Thing *) arg0, 1.0f);
        if (func_00679E60((Thing *) arg0, (s16)(s16)(arg0->unkAC8 - arg0->unk92), 0x100) != 0) {
            arg0->act[2] += 1;
            arg0->unk38[0] = arg0->unkABC[0];
            arg0->unk38[1] = arg0->unkABC[1];
            arg0->unk38[2] = arg0->unkABC[2];
            F2_func_005E94F0(arg0, 0xE, 0);
        }
        F2_func_00615DB0((s32)arg0, (s32)arg0->unkABC, (s32)F2_D_0071CD50, 5.0f);
        break;
    case 2:
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 80.0f)) {
            arg0->act[2] += 1;
            func_001B79B0((Thing *) arg0, 0x3E, 0);
        }
        break;
    case 3:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            if (F2_func_005E9AC0((u8 *) arg0) != 0) {
                F2_func_005E90D0((u8 *) arg0, 4, 4);
                return;
            }
            F2_func_005E90D0((u8 *) arg0, 4, 5);
        }
        break;
    }
}


void F2_func_005E7490(DrawObjFull *arg0) {
    s32 temp_a3;

    u8 temp_a4;

    arg0->unk54A = 5;
    FIELD(arg0, s8, 0xBBD) = 1;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x209);
    temp_a4 = arg0->act[2];
    switch (temp_a4) {
    case 0:
        arg0->act[2] = temp_a4 + 1;
        FIELD(arg0, s8, 0xBBB) = 0;
        arg0->visible = 0;
        temp_a3 = arg0->unkB98 * 0x60;
        FIELD((D_0071A054 + temp_a3), u8, 0) = FIELD((D_0071A073 + temp_a3), u8, 0);
        F2_func_005E94F0(arg0, 0, 0);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        if (FIELD((D_0071A05E + (arg0->unkB98 * 0x60)), u8, 0) != 0) {
            arg0->act[2] = temp_a4 + 1;
            arg0->unkE = (s16)(s64)FIELD((D_0071A071 + (arg0->unkB98 * 0x60)), u8, 0) * 0x1E;
            F2_func_00615D30((s32)arg0, 1);
        }
        break;
    case 2:
        func_0055C030((Thing *) arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[0] = 7;
            arg0->act[1] = 2;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        }
        break;
    }
}


void F2_func_005E7610(DrawObjFull *arg0) {
    arg0->unk54A = 5;
    FIELD(arg0, s8, 0xBBD) = 1;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x209);
    switch (arg0->act[2]) {
    case 0:
        arg0->visible = 0;
        arg0->unk553 = 0;
        if (FIELD((D_0071A05E + (arg0->unkB98 * 0x60)), u8, 0) != 0) {
            arg0->act[2] += 1;
            arg0->unkE = (s16)(s64)FIELD((D_0071A071 + (arg0->unkB98 * 0x60)), u8, 0) * 0x1E;
            F2_func_00615D30((s32)arg0, 1);
        }
        break;
    case 1:
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->act[2] += 1;
            arg0->visible = 1;
            arg0->unkC = 0;
            F2_func_005E94F0(arg0, 0xD, 0);
        }
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) > 0) {
            F2_func_005E90D0((u8 *) arg0, 1, 0);
            return;
        }
        if (!(arg0->unk1E4 < 400.0f)) {
            arg0->unk553 = 1;
        }
        break;
    }
}


void F2_func_005E7790(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0071CD10[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005E77B0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0071CE20[FIELD(arg0, u8, 0xA)])(arg0);
}


void F2_func_005E77D0(DrawObjFull *arg0) {
    arg0->act[2] += 1;
    arg0->visible = 1;
    arg0->unkC88[6] = 1;
    F2_func_005E94F0(arg0, 1, 0);
    func_0055C4E0((Thing *) arg0);
}


void F2_func_005E7B10(DrawObjFull *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    arg0->act[2] += 1;
    arg0->unkE = 0x5A;
    F2_func_005E94F0(arg0, 1, 0);
    func_0055C4E0((Thing *) arg0);
    func_00683590(arg0, (u8)arg0->unkAD0);
}


void F2_func_005E7C40(DrawObjFull *arg0) {
    arg0->unk54A = 0xF;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    arg0->act[2] += 1;
    F2_func_005E94F0(arg0, 0, 0);
    func_0055C4E0((Thing *) arg0);
}


void F2_func_005E8AB0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0071CD20[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_005E8EF0(Thing *arg0) {
    u8 frame[0x70];
    f32 *var_a0;
    s32 var_v1;
    u8 var_v0;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    var_a0 = (f32 *)(frame + 0x30);
    var_v1 = 0xC;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (temp_s0 != NULL) {
        arg0->unkBE8[0] = arg0->act[0];
        arg0->unkBE8[1] = arg0->act[1];
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        if (func_0060EF30(arg0) == 0) {
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            F2_func_005E9140((u8 *) arg0);
            return;
        }
        if (FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA0) {
            F2_func_005E90D0((u8 *) arg0, 1, 0);
            return;
        }
        if (FIELD(temp_s0, s32, 0xBB8) & 0x800) {
            if (arg0->unkBD4 <= 150.0f) {
                FIELD(frame, s32, 0x44) = 0x42DC0000;
                FIELD(frame, s32, 0x48) = 0x42F00000;
                FIELD(frame, f32, 0x40) = 0.0f;
                if (func_005E6200(arg0, (f32 *)(frame + 0x40), (s16)(s16)func_00346C50(arg0->pos, (const f32 *)((u8 *)temp_s0 + 0x38)), (f32 *)(frame + 0x60), (f32 *)(frame + 0x50)) == 2) {
                    arg0->unk9A = func_00346C50((const f32 *)(frame + 0x50), (const f32 *)(frame + 0x30));
                    F2_func_005E90D0((u8 *) arg0, 1, 6);
                    return;
                }
            }
            goto block_12;
        }
block_12:
        if (F2_func_005E9800(arg0) == 0) {
            arg0->act[0] = 1;
            if ((arg0->unkBE8[0] != 1) || (var_v0 = 3, (arg0->unkBE8[1] != 2))) {
                var_v0 = 2;
                if (arg0->unkBE8[1] == 0) {
                    var_v0 = 3;
                }
            }
            arg0->act[1] = var_v0;
            F2_func_005E9140((u8 *) arg0);
            arg0->unkC36 = 1;
        }
    }
}


s32 F2_func_005E9800(Thing *arg0) {
    f32 var_f12;
    s16 temp_v1;
    s64 var_s0;
    u8 temp_a1;

    u8 *temp_s1;

    temp_s1 = arg0->target;
    if (func_0060EF30(arg0) == 0) {
        return 0;
    }
    if (temp_s1 == NULL) {
        return 0;
    }
    if (FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA) {
        return 0;
    }
    if (FIELD(temp_s1, s32, 0xBB8) & 0x8DC8) {
        return 0;
    }
    temp_a1 = arg0->act[0];
    if (temp_a1 == 0) {
        return 0;
    }
    if (temp_a1 == 2) {
        return 0;
    }
    if (D_00306590.unk1A == 0x1A) {
        if ((D_00306590.unk1C == 0x1A) && (FIELD(temp_s1, u8, 0x54B) == 0x31)) {
            if (FIELD(arg0, s16, 0xD58) <= 0) {
                var_f12 = 100.0f;
                var_s0 = 5;
                if (func_00603640(arg0, (DrawObjFull *) temp_s1, 0x10000, var_f12) != 0) {
                    if ((s8)var_s0 == 5) {
                        FIELD(arg0, s16, 0xD58) = 0x1C2;
                    }
                    F2_func_005E90D0((u8 *) arg0, 2, var_s0 & 0xFF);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        goto block_19;
    }
block_19:
    if ((temp_a1 == 1) && (arg0->act[1] == 4) && (arg0->unkE <= 0)) {
        var_f12 = 200.0f;
        var_s0 = 3;
        if (func_00603640(arg0, (DrawObjFull *) temp_s1, 0x10000, var_f12) != 0) {
            if ((s8)var_s0 == 5) {
                FIELD(arg0, s16, 0xD58) = 0x1C2;
            }
            F2_func_005E90D0((u8 *) arg0, 2, var_s0 & 0xFF);
            return 1;
        }
        return 0;
    }
    if ((arg0->unkBD8 >= 0x6000) || (arg0->unkBD8 < -0x5FFF)) {
        var_f12 = 150.0f;
        var_s0 = 2;
        if (func_00603640(arg0, (DrawObjFull *) temp_s1, 0x10000, var_f12) != 0) {
            if ((s8)var_s0 == 5) {
                FIELD(arg0, s16, 0xD58) = 0x1C2;
            }
            F2_func_005E90D0((u8 *) arg0, 2, var_s0 & 0xFF);
            return 1;
        }
        return 0;
    }
    if (arg0->unkBD4 <= 150.0f) {
        if ((D_00306590.unk1A != 0x1A) || (D_00306590.unk1C != 0x1A)) {
            if (func_001ADEF0(1) & 0xFFFF & 3) {
                goto block_31;
            }
            temp_v1 = FIELD(temp_s1, s16, 0x542);
            if (((temp_v1 < 0) ? (s32)(temp_v1 + 1) >> 1 : temp_v1 >> 1) >= FIELD(temp_s1, s16, 0x540)) {
                var_f12 = 150.0f;
                var_s0 = 4;
            } else {
                var_f12 = 150.0f;
                var_s0 = 1;
            }
        } else {
block_31:
            var_f12 = 150.0f;
            var_s0 = 0;
        }
        if (func_00603640(arg0, (DrawObjFull *) temp_s1, 0x10000, var_f12) != 0) {
            if ((s8)var_s0 == 5) {
                FIELD(arg0, s16, 0xD58) = 0x1C2;
            }
            F2_func_005E90D0((u8 *) arg0, 2, var_s0 & 0xFF);
            return 1;
        }
        return 0;
    }
    return 0;
}


void F2_func_005EFB90(Thing *arg0) {
    s32 temp_a1;

    s32 temp_a1_2;

    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    if (arg0->act[2] != 0) {
        return;
    }
    arg0->act[2]++;
    arg0->unkBA3 = 0;
    arg0->visible = 0;
    temp_a1 = arg0->set * 0x60;
    FIELD((D_0071A054 + temp_a1), u8, 0) = FIELD((D_0071A073 + temp_a1), u8, 0);
    temp_a1_2 = arg0->set * 0x60;
    FIELD((D_0071A06E + temp_a1_2), s16, 0) = (s16)((s32)FIELD((D_0071A071 + temp_a1_2), u8, 0) % 8);
    func_005E3FB0(arg0, 0);
    func_0055C4E0(arg0);
    arg0->unkC2B = 0;
    func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
    func_00576690(arg0, 0x1E);
    arg0->color[2] = 0xFF;
    arg0->color[1] = 0xFF;
    arg0->color[0] = 0xFF;
    arg0->color[3] = 0xFF;
    arg0->act[0] = 7;
    arg0->act[1] = 3;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
}


void F2_func_005F1A50(u8 *arg0, s32 arg1, s32 arg2) {
    u8 frame[0xB0];
    Vec3 v2;
    Vec3 v;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 *var_a1;
    s32 *var_a1_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_v0;

    u8 *temp_v0_2;

    var_v1 = 5;
    var_a1 = (s32 *)((u8 *)(u8 *)arg0 + 0x170);
    var_a0 = (s32 *)(frame + 0x60);
    do {
        var_v1 -= 1;
        *var_a0 = *var_a1;
        var_a1 = (s32 *)((u8 *)var_a1 + 4);
        var_a0 = (s32 *)((u8 *)var_a0 + 4);
    } while (var_v1 > 0);
    temp_v0 = FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x84C);
    FIELD(&v2.x, f32, 0) = FIELD(temp_v0, f32, 0x30);
    FIELD(&v2.x, f32, 4) = (f32)FIELD(temp_v0, f32, 0x34);
    FIELD(&v2.x, f32, 8) = (f32)FIELD(temp_v0, f32, 0x38);
    v2.y += 200.0f;
    func_005E5AF0(arg0, &v2.x, 1);
    if (FIELD(arg0, u8, 0x174) != 1) {
        func_005E5AF0(arg0, &v2.x, 0xFF);
    }
    v2.y = FIELD(arg0, f32, 0x170);
    temp_v0_2 = FIELD(FIELD(arg0, u8 *, 0x34), u8 *, 0x87C);
    FIELD(&v.x, f32, 0) = FIELD(temp_v0_2, f32, 0x30);
    FIELD(&v.x, f32, 4) = (f32)FIELD(temp_v0_2, f32, 0x34);
    FIELD(&v.x, f32, 8) = (f32)FIELD(temp_v0_2, f32, 0x38);
    v.y += 200.0f;
    func_005E5AF0(arg0, &v.x, 1);
    if (FIELD(arg0, u8, 0x174) != 1) {
        func_005E5AF0(arg0, &v.x, 0xFF);
    }
    var_a1_2 = (s32 *)(frame + 0x60);
    var_a0_2 = (s32 *)((u8 *)(u8 *)arg0 + 0x170);
    var_v1_2 = 5;
    v.y = FIELD(arg0, f32, 0x170);
    do {
        var_v1_2 -= 1;
        *var_a0_2 = *var_a1_2;
        var_a1_2 = (s32 *)((u8 *)var_a1_2 + 4);
        var_a0_2 = (s32 *)((u8 *)var_a0_2 + 4);
    } while (var_v1_2 > 0);
    if ((s8)arg1 == 0) {
        func_00346CD0((s16 *)(frame + 0x88), &v2.x, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
        func_00346CD0((s16 *)(frame + 0x80), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v.x);
    } else {
        func_00346CD0((s16 *)(frame + 0x88), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), &v2.x);
        func_00346CD0((s16 *)(frame + 0x80), &v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    }
    if (arg2 != 0) {
        FIELD(D_0023BEC0, s16, 0x60) = (s16)FIELD(frame, s16, 0x88);
    } else if ((s16)FIELD(frame, s16, 0x88) < 0) {
        FIELD(D_0023BEC0, s16, 0x60) -= 0x200;
        if (FIELD(D_0023BEC0, s16, 0x60) < (s16)FIELD(frame, s16, 0x88)) {
            FIELD(D_0023BEC0, s16, 0x60) = (s16)FIELD(frame, s16, 0x88);
        }
    } else if ((s16)FIELD(frame, s16, 0x88) > 0) {
        FIELD(D_0023BEC0, s16, 0x60) += 0x200;
        if ((s16)FIELD(frame, s16, 0x88) < FIELD(D_0023BEC0, s16, 0x60)) {
            FIELD(D_0023BEC0, s16, 0x60) = (s16)FIELD(frame, s16, 0x88);
        }
    } else {
        FIELD(D_0023BEC0, s16, 0x60) = 0;
    }
    if (arg2 != 0) {
        FIELD(D_0023BEC0, s16, 0x72) = (s16)FIELD(frame, s16, 0x80);
        return;
    }
    if ((s16)FIELD(frame, s16, 0x80) < 0) {
        FIELD(D_0023BEC0, s16, 0x72) -= 0x200;
        if (FIELD(D_0023BEC0, s16, 0x72) < (s16)FIELD(frame, s16, 0x80)) {
            FIELD(D_0023BEC0, s16, 0x72) = (s16)FIELD(frame, s16, 0x80);
        }
    } else if ((s16)FIELD(frame, s16, 0x80) > 0) {
        FIELD(D_0023BEC0, s16, 0x72) += 0x200;
        if ((s16)FIELD(frame, s16, 0x80) < FIELD(D_0023BEC0, s16, 0x72)) {
            FIELD(D_0023BEC0, s16, 0x72) = (s16)FIELD(frame, s16, 0x80);
        }
    } else {
        FIELD(D_0023BEC0, s16, 0x72) = 0;
    }
}


s32 F2_func_005F54D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    u8 frame[0x70];
    f32 var_f0;

    u8 *temp_s0;

    if (D_0023BEC4 >= 0x2F) {
        return 0;
    }
    temp_s0 = D_0070E750 + (D_0023BEC4 * 0x38);
    D_0070E6D0[D_0023BEC4] = (s32)temp_s0;
    D_0023BEC4 += 1;
    D_0070E6D0[D_0023BEC4] = -1;
    FIELD(temp_s0, s32, 0) = arg4;
    func_00340630(arg0, arg1, arg2, (f32 *)(frame + 0x60));
    if (!(func_001917C0((const f32 *)(frame + 0x60), arg3) <= 0.0f)) {
        FIELD(temp_s0, f32, 4) = (f32)FIELD(arg0, f32, 0);
        FIELD(temp_s0, f32, 8) = (f32)FIELD(arg0, f32, 4);
        FIELD(temp_s0, f32, 0xC) = (f32)FIELD(arg0, f32, 8);
        FIELD(temp_s0, f32, 0x10) = (f32)FIELD(arg1, f32, 0);
        FIELD(temp_s0, f32, 0x14) = (f32)FIELD(arg1, f32, 4);
        FIELD(temp_s0, f32, 0x18) = (f32)FIELD(arg1, f32, 8);
        var_f0 = FIELD(arg2, f32, 8);
        FIELD(temp_s0, f32, 0x1C) = (f32)FIELD(arg2, f32, 0);
        FIELD(temp_s0, f32, 0x20) = (f32)FIELD(arg2, f32, 4);
    } else {
        FIELD(temp_s0, f32, 4) = (f32)FIELD(arg0, f32, 0);
        FIELD(temp_s0, f32, 8) = (f32)FIELD(arg0, f32, 4);
        FIELD(temp_s0, f32, 0xC) = (f32)FIELD(arg0, f32, 8);
        FIELD(temp_s0, f32, 0x10) = (f32)FIELD(arg2, f32, 0);
        FIELD(temp_s0, f32, 0x14) = (f32)FIELD(arg2, f32, 4);
        FIELD(temp_s0, f32, 0x18) = (f32)FIELD(arg2, f32, 8);
        var_f0 = FIELD(arg1, f32, 8);
        FIELD(temp_s0, f32, 0x1C) = (f32)FIELD(arg1, f32, 0);
        FIELD(temp_s0, f32, 0x20) = (f32)FIELD(arg1, f32, 4);
    }
    FIELD(temp_s0, f32, 0x24) = var_f0;
    FIELD(temp_s0, f32, 0x28) = (f32)FIELD(arg3, f32, 0);
    FIELD(temp_s0, f32, 0x2C) = (f32)FIELD(arg3, f32, 4);
    FIELD(temp_s0, f32, 0x30) = (f32)FIELD(arg3, f32, 8);
    FIELD(temp_s0, f32, 0x34) = (f32) -((FIELD(temp_s0, f32, 4) * FIELD(arg3, f32, 0)) + (FIELD(temp_s0, f32, 8) * FIELD(arg3, f32, 4)) + (FIELD(temp_s0, f32, 0xC) * FIELD(arg3, f32, 8)));
    return 1;
}


s32 F2_func_00603ED0(DrawObjFull *arg0) {
    DrawObjFull *temp_a0_4;
    s32 temp_a0_3;
    s32 temp_s0_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_a0_2;
    s64 temp_a0_6;
    s64 temp_s0;
    s64 temp_s2;
    u32 temp_a0;
    u8 *temp_a1;
    u8 *var_a4;
    u8 *var_a4_2;

    u8 temp_a0_5;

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
        var_v0 = 1;
        return var_v0;
    }
    var_a3 = 0;
    arg0->unkBA0 &= 0xDFFFFFFF;
loop_21:
    temp_a0 = var_a3 & 0xFF;
    if (temp_a0 >= (u32)D_0023BE14) {
        var_v0 = 0;
        if (arg0->act[2] == 3) {
            temp_a0_2 = (s8)(func_0067E360(arg0->unkCB0, arg0));
            if (arg0->unkBA0 & 0x20000000) {
                var_a4 = F2_D_00752B48;
            } else {
                var_a4 = F2_D_00752B58;
            }
            temp_s0 = (s8)(temp_a0_2);
            printf((const char *)F2_D_00752C00, D_0048BF60.unk18, arg0->kind, temp_s0, var_a4);
            switch (temp_s0) {
            case 0:
            case 4:
            case 5:
                arg0->unkBA0 |= 0x20000000;
                arg0->act[0] = 1;
                arg0->act[1] = 0xB2;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                break;
            default:
                arg0->act[0] = 1;
                arg0->act[1] = 0xB0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                break;
            case 2:
            case 3:
            case 6:
                arg0->act[0] = 1;
                arg0->act[1] = 0xB1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                break;
            }
            var_v0 = 1;
            return var_v0;
        }

        return var_v0;
    }
    var_v0_2 = var_a3 + 1;
    if (arg0->kind != temp_a0) {
        temp_a0_3 = var_a3 & 0xFF;
        temp_s0_2 = temp_a0_3 * 0x1100;
        temp_a0_4 = &D_00476DD0[temp_a0_3];
        if ((temp_a0_4->unkBA0 & 0x20000000) && (temp_a0_5 = arg0->unkCB0, (temp_a0_5 == temp_a0_4->unkCB0))) {
            temp_a0_6 = (s8)(func_0067E360(temp_a0_5, arg0));
            if (arg0->unkBA0 & 0x20000000) {
                var_a4_2 = F2_D_00752B48;
            } else {
                var_a4_2 = F2_D_00752B58;
            }
            temp_s2 = (s8)(temp_a0_6);
            printf((const char *)F2_D_00752C00, D_0048BF60.unk18, arg0->kind, temp_s2, var_a4_2);
            switch (temp_s2) {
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
                var_v0 = 1;
                return var_v0;
            case 0:
            case 4:
            case 5:
                temp_a1 = &D_00476DD0->act[1] + temp_s0_2;
                if (*temp_a1 != 0xB2) {
                    if (FIELD(((u8 *)&D_00476DD0->unk54F + temp_s0_2), u8, 0) != 8) {
                        arg0->act[0] = 1;
                        arg0->act[1] = 0xB1;
                        arg0->act[2] = 0;
                        arg0->act[3] = 0;
                        func_00635920(arg0);
                        var_v0 = 1;
                        return var_v0;
                    }
                    return 0;
                }
                arg0->act[0] = 1;
                arg0->act[1] = *temp_a1;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                func_00635920(arg0);
                var_v0 = 1;
                return var_v0;
            }
        } else {
            var_v0_2 = var_a3 + 1;
            var_a3 = var_v0_2 & 0xFF;
            goto loop_21;
        }
    } else {
        var_a3 = var_v0_2 & 0xFF;
        goto loop_21;
    }
}


s32 F2_func_00605260(DrawObjFull *arg0) {
    if (arg0->type == 0 && func_0061D9A0(arg0) != 0) {
        return 1;
    }
    switch (arg0->act[2]) {
    case 2:
        if (arg0->ctrl.cur & 0x20) {
            if (!(arg0->ctrl.cur & 0x440)) {
                goto block_9;
            }
        } else {
block_9:
            arg0->act[2] = 5;
            func_0064C620(arg0, 1);
        }
        break;
    case 3:
        if (!(arg0->ctrl.cur & 0x20) || !(arg0->ctrl.cur & 0x440)) {
            arg0->act[0] = 2;
            arg0->act[1] = 0x13;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
        }
        break;
    }
    return 0;
}


void F2_func_0060E340(DrawObjFull *arg0) {
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->unk54F = 0x41;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->act[2] += 1;
        NO_STEP(arg0);
        arg0->unkBC8 = 0;
        if (func_001AF540(arg0) == 1) {
            D_00389660 += 1;
        }
    case 1:
        arg0->act[2] += 1;
        arg0->unk31[1] = 0xFF;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) F2_D_0071E088);
        func_0055C4E0((Thing *) arg0);
        break;
    case 2:
        arg0->unk31[1] = 0xFF;
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 40.0f)) {
            arg0->act[2] += 1;
            return;
        }
        break;
    case 3:
        if ((s8)func_0055C030((Thing *) arg0, 1.0f) == 1) {
            arg0->act[2] += 1;
        }
        break;
    case 4:
        arg0->act[0] = 2;
        arg0->act[1] = 0x14;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        break;
    case 5:
        arg0->unk31[1] = 0xFF;
        func_0055C030((Thing *) arg0, 1.0f);
        if (!(arg0->unk1E4 < 40.0f)) {
            arg0->act[0] = 2;
            arg0->act[1] = 0x13;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
        }
        break;
    }
}


void F2_func_0060E6C0(DrawObjFull *arg0) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    ObjModel *temp_a0_2;
    ObjModel *temp_a0_3;
    f32 temp_f0;
    f32 temp_f0_2;

    u8 temp_a0;

    arg0->unk54A |= 0xF;
    arg0->unkBA0 |= 0x2000;
    arg0->unk31[1] = 0xFF;
    arg0->unk553 = 0;
    arg0->unkBA4 |= 0x10000;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->unk54F = 0xB;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->unkC34[0] = arg0->unk38[0];
        arg0->unkC34[2] = arg0->unk38[2];
        arg0->unkC34[1] = arg0->unk38[1];
        arg0->unkC4C = (s16)arg0->unkAC8;
        func_0063C1B0(arg0, 0);
        break;
    default:
        if (func_0063C1B0(arg0, 0) != 0) {
            arg0->act[2] = 1;
        }
        break;
    case 1:
        arg0->act[2] = temp_a0 + 1;
        arg0->unk92 = (s16)arg0->unkAC8;
        if ((arg0->unkABA != 0) && (arg0->type == 0)) {
            func_001AF240((s32)arg0->kind);
        }
        arg0->unkBA0 |= 0x02000000;
        arg0->unkCE2 = 0;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 10.0f, (s16 *) D_006DC3F8);
        temp_a0_2 = arg0->model;
        arg0->unkC40[0] = 0.0f;
        arg0->unkC40[1] = 0.0f;
        arg0->unkC40[2] = 0.0f;
        arg0->unkC40[0] += arg0->unk4E4[0];
        arg0->unkC40[1] += arg0->unk4E4[1];
        arg0->unkC40[2] += arg0->unk4E4[2];
        temp_f0 = arg0->unkC40[0] * (1.0f / arg0->unkB4[1]);
        sp20 = temp_f0;
        sp24 = arg0->unkC40[1] * (1.0f / arg0->unkB4[1]);
        sp28 = arg0->unkC40[2] * (1.0f / arg0->unkB4[1]);
        FIELD(temp_a0_2->unk828, f32, 0x11C) += temp_f0;
        FIELD(temp_a0_2->unk828, f32, 0x120) += sp24;
        FIELD(temp_a0_2->unk828, f32, 0x124) += sp28;
        FIELD(temp_a0_2->unk828, f32, 0x70) += temp_f0;
        FIELD(temp_a0_2->unk828, f32, 0x74) += sp24;
        FIELD(temp_a0_2->unk828, f32, 0x78) += sp28;
        NO_STEP(arg0);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) arg0, arg0->unkBA8) > 0) {
            arg0->act[2] = 0xFF;
            if ((arg0->type == 0) && (arg0->unkABA != 0)) {
                func_00637B90(arg0);
            }
        }
        temp_a0_3 = arg0->model;
        arg0->unkC40[0] += arg0->unk4E4[0];
        arg0->unkC40[1] += arg0->unk4E4[1];
        arg0->unkC40[2] += arg0->unk4E4[2];
        temp_f0_2 = arg0->unkC40[0] * (1.0f / arg0->unkB4[1]);
        sp20 = temp_f0_2;
        sp24 = arg0->unkC40[1] * (1.0f / arg0->unkB4[1]);
        sp28 = arg0->unkC40[2] * (1.0f / arg0->unkB4[1]);
        FIELD(temp_a0_3->unk828, f32, 0x11C) += temp_f0_2;
        FIELD(temp_a0_3->unk828, f32, 0x120) += sp24;
        FIELD(temp_a0_3->unk828, f32, 0x124) += sp28;
        FIELD(temp_a0_3->unk828, f32, 0x70) += temp_f0_2;
        FIELD(temp_a0_3->unk828, f32, 0x74) += sp24;
        FIELD(temp_a0_3->unk828, f32, 0x78) += sp28;
        NO_STEP(arg0);
        break;
    case 0xFF:
        if (arg0->type == 1) {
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
        func_006373F0(arg0);
        break;
    }
}


void F2_func_0060EAF0(DrawObjFull *arg0) {
    u8 temp_v1;

    arg0->unk54A |= 0xD;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_v1 = arg0->act[2];
    switch (temp_v1) {
    case 0:
        arg0->unk54F = 0x38;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->unkBA8 = 1.0f;
        arg0->unkC34[0] = arg0->unkABC[0];
        arg0->unkC34[2] = arg0->unkABC[2];
        arg0->unkC34[1] = arg0->unk38[1];
        arg0->unkC4C = (s16)arg0->unkAC8;
        func_0063C1B0(arg0, 1);
        break;
    default:
        if (func_0063C1B0(arg0, 1) != 0) {
            arg0->act[2] = 1;
            arg0->unk54F = 0xA;
        }
        break;
    case 1:
        arg0->act[2] = temp_v1 + 1;
        arg0->unk54F = 0xA;
        arg0->unk38[0] = arg0->unkC34[0];
        arg0->unk38[1] = arg0->unkC34[1];
        arg0->unk38[2] = arg0->unkC34[2];
        arg0->unk92 = arg0->unkC4C;
        arg0->unkBA8 = 1.0f;
        func_0055C520((Thing *) arg0);
        func_005A4490(arg0, (s32)(s16)((arg0->unkAB9 == 0x33) ? 0x202D : 0x202E), 0.0f, -10.0f);
        NO_STEP(arg0);
        break;
    case 2:
        if (func_00543460(arg0, 0, 0.0f, arg0->unkBA8) != 0) {
            func_00540260((Thing *) arg0, (u8)arg0->unkABB);
        }
        if (func_00543460(arg0, 0, 10.0f, arg0->unkBA8) != 0) {
            FIELD(arg0, s32, 0x11C) = 0;
            arg0->unkF4[0x54] = 0xFF;
            arg0->unkF4[0x55] = 0xFF;
            arg0->unkF4[0x56] = 0xFF;
            arg0->unkF4[0x57] = 0xFF;
            FIELD(arg0, s32, 0x138) = 0;
            arg0->unkF4[0x49] = 0;
            arg0->unkF4[0x4C] = 1;
            arg0->unkF4[0x4A] = 0xB;
            arg0->unkF4[0x4D] = 0;
            arg0->unkF4[0x4F] = 0;
            FIELD(arg0, s32, 0x12C) = 0;
            FIELD(arg0, s32, 0x130) = 0;
            FIELD(arg0, s32, 0x134) = 0xBF800000;
            func_00191590((f32 *) &arg0->unkF4[0x38], (D_00239D30 * (f32)((arg0->unk92 + 0x8000) & 0xFFFF)) / 65536.0f);
            func_00634260(arg0, 3);
            arg0->act[0] = 3;
            arg0->act[1] = arg0->unkF4[0x49];
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            func_00635920(arg0);
        }
        func_0055C030((Thing *) arg0, arg0->unkBA8);
        break;
    }
}


void F2_func_0060ED50(DrawObjFull *arg0) {
    s32 temp_v1;
    s32 var_v0;

    u8 temp_a0;

    arg0->unk54A |= 0x1F;
    arg0->unk31[1] = 0xFF;
    if (func_00635970(arg0) != 0) {
        arg0->act[2] = 0;
    }
    temp_a0 = arg0->act[2];
    switch (temp_a0) {
    case 0:
        arg0->unk54F = 0x45;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        arg0->act[2] += 1;
        NO_STEP(arg0);
        if (D_00306590.unkC != 0) {
            temp_v1 = ((arg0->act[3] & 0xF) * 0xA) + 0x3C;
            var_v0 = temp_v1 >> 1;
            if (temp_v1 < 0) {
                var_v0 = (s32)(temp_v1 + 1) >> 1;
            }
        } else {
            var_v0 = ((arg0->act[3] & 0xF) * 0xA) + 0x3C;
        }
        arg0->unkC = (s16)var_v0;
    case 1:
        arg0->act[2] += 1;
        func_0055C520((Thing *) arg0);
        func_005A4490(arg0, (s32)(s16)(!(arg0->act[3] & 0x80) ? 0x1041 : 0x103F), 0.0f, 0.0f);
        NO_STEP(arg0);
        break;
    case 2:
        if (arg0->unkC == 0) {
            arg0->act[2] = temp_a0 + 1;
            return;
        }
        arg0->unkC--;
        break;
    case 3:
        arg0->act[0] = 3;
        arg0->act[1] = !(arg0->act[3] & 0x80) ? 0x10 : 0x11;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        func_00635920(arg0);
        break;
    }
}


void F2_func_0060EF00(DrawObjFull *arg0) {
    arg0->unk54A |= 0x1F;
    arg0->unk31[1] = 0xFF;
    arg0->unkBA0 |= 0x800;
    arg0->unkBA0 |= 0x8000;
    arg0->unk553 = 0;
    if (func_00635970(arg0) != 0) {
        arg0->unk54F = 0;
        arg0->unk548 &= ~1;
        arg0->act[0] = 1;
        arg0->act[1] = 0;
        arg0->act[2] = 1;
        arg0->act[3] = 0;
        func_00635920(arg0);
        func_005A4490(arg0, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *) arg0);
        return;
    }
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unk54F = 0x46;
        arg0->unkD10[0] = 1;
        func_00635920(arg0);
        NO_STEP(arg0);
        if (arg0->unkC7C != 0) {
            func_00581560(arg0->unkC7C);
            arg0->unkC7C = 0;
            arg0->unkCA8 = 0;
        }
        arg0->unkCDD = 0x28;
        arg0->visible = 1;
        func_0055C520((Thing *) arg0);
        func_005A4880(arg0, 0.0f, 0.0f, (s16 *)(F2_D_00719060 + ((arg0->kind + ((u8)arg0->unkB99 * 4)) * 8)));
        func_0055C4E0((Thing *) arg0);
        break;
    case 0xA:
        arg0->act[2] = 1;
        F2_func_0060F7C0((u8 *)arg0);
    case 1:
        func_0055C030((Thing *) arg0, 1.0f);
        break;
    }
}


DrawObjFull *F2_func_0060F750(u8 *arg0) {
    DrawObjFull *temp_v0;

    u32 var_a5;

    var_a5 = 0;
loop_5:
    if (var_a5 >= (u32)D_0023BE14) {
        return NULL;
    }
    temp_v0 = &D_00476DD0[var_a5];
    if ((temp_v0->unkBA0 & 0x20000000) && (FIELD(arg0, u8, 0xCC0) == temp_v0->unkCB0)) {
        return temp_v0;
    }
    var_a5 += 1;
    goto loop_5;
}


void F2_func_0060F7C0(u8 *arg0) {
    Thing *temp_a0;

    temp_a0 = &D_003FFCA0[FIELD((F2_D_00760631 + (FIELD(arg0, u8, 0xB35) * 0x60)), u8, 0)];
    if ((temp_a0 != NULL) && (temp_a0->active != 0)) {
        if (temp_a0->visible == 0) {
            return;
        }
        F2_func_007101B0(temp_a0);
    }
}


void F2_func_0060FB40(DrawObjFull *arg0) {
    u8 frame[0x40];
    f32 var_f12;
    f32 var_v1;
    u8 temp_a0;

    u8 temp_v0;

    FIELD((frame + 0x30), f32, 0) = (f32)F2_D_00249C78;
    FIELD((frame + 0x30), u8, 4) = (u8)F2_D_00249C7C;
    FIELD(frame, s64, 0x28) = F2_D_00249C80;
    FIELD(frame, f32, 0x3C) = F2_D_00249C88;
    arg0->unk54A = 0x17;
    arg0->unk31[1] = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x309);
    if (arg0->unkC > 0) {
        var_v1 = 3.0f;
        arg0->unkC--;
    } else {
        var_v1 = 1.0f;
    }
    arg0->unkF0 = var_v1;
    switch (arg0->act[0]) {
    case 0:
        arg0->act[0]++;
        arg0->visible = 1;
        arg0->unk553 = 0;
        if (arg0->unk4[0] == 3) {
            arg0->unk94 = 0xE38;
        }
        temp_a0 = arg0->unk4[0];
        temp_v0 = FIELD((temp_a0 + (s32)frame), u8, 0x30);
        if ((s32)temp_v0 >= 0) {
            var_f12 = (f32)temp_v0;
        } else {
            var_f12 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
        }
        func_0055CB70(arg0, (u32)FIELD((temp_a0 + (s32)frame), u8, 0x3C), 0, var_f12, 0);
        func_0055CB70(arg0, (u32)FIELD(((func_001ADEF0(1) & 0xFFFF & 7) + (s32)frame), u8, 0x28), 0, 0.0f, 1);
        FIELD(arg0, f32, 0xC5C) = (f32)D_00239E14;
        arg0->unkC40[2] = 1.0f - D_00239E14;
        func_0055CB30(arg0, 0, arg0->unkF0, 0.0f);
        func_0055C4E0((Thing *) arg0);
        break;
    case 1:
        func_0055CE10(arg0, 0, arg0->unkF0, 0);
        if (func_0055CE10(arg0, 0, arg0->unkF0, 1) != 0) {
            func_0055CB70(arg0, (u32)FIELD(((func_001ADEF0(1) & 0xFFFF & 7) + (s32)frame), u8, 0x28), 0, 0.0f, 1);
            func_0055CB30(arg0, 0, arg0->unkC40[2], 1.0f - arg0->unkC40[2]);
            return;
        }
        arg0->unkC40[2] -= FIELD(arg0, f32, 0xC5C);
        if (!(arg0->unkC40[2] <= 1.0f)) {
            FIELD(arg0, f32, 0xC5C) = (f32)(FIELD(arg0, f32, 0xC5C) * -1.0f);
        }
        if (arg0->unkC40[2] < 0.0f) {
            FIELD(arg0, f32, 0xC5C) = (f32)(FIELD(arg0, f32, 0xC5C) * -1.0f);
        }
        func_0055CB30(arg0, 0, arg0->unkC40[2], 1.0f - arg0->unkC40[2]);
        break;
    }
}


s32 F2_func_00610380(f32 *arg0, s8 arg1) {
    return func_006022B0(arg0, arg1, 0, 2);
}


s32 F2_func_00610390(f32 *arg0, s8 arg1, s16 arg2) {
    return func_006022B0(arg0, arg1, arg2, 1);
}


s32 F2_func_00611B60(Thing *arg0, DrawObjFull *arg1, u32 arg2, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f2;

    f32 var_f20;

    if (arg2 == 0) {
        
                return 0;
    }
    if (arg1->type == 0) {
        if (arg1->unkBA0 & 0x8DC8) {
            return 0;
        }
        if ((arg0->kind != 0x36) || !(arg1->unkBA0 & 0x30)) {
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
        goto block_15;
    }
block_15:
    switch (arg1->type) {
    case 1:
        break;
    case 0:
        var_f20 = func_005794A0(arg0, (s8)arg1->kind);
        break;
    case 2:
        temp_f2 = arg0->pos[0] - arg1->unk38[0];
        temp_f0 = arg0->pos[2] - arg1->unk38[2];
        var_f20 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
        break;
    }
    if ((!(fparg0 < var_f20)) && (func_006055F0(arg0, arg1->unk38, arg2) != 0)) {
        return 1;
    }
    return 0;
}


void F2_func_00611EC0(Thing *arg0) {
    u8 frame[0x80];
    Vec3 v;

    u8 var_a3;

    v.x = -1.0f * FIELD(arg0, f32, 0x12C);
    v.y = -1.0f * FIELD(arg0, f32, 0x130);
    v.z = -1.0f * FIELD(arg0, f32, 0x134);
    func_0018F7C0((f32 *)(frame + 0x20));
    FIELD(frame, s32, 0x64) = 0x3F800000;
    FIELD(frame, s32, 0x60) = 0;
    FIELD(frame, s32, 0x68) = 0;
    v.y = 0.0f;
    func_001911F0((Mat44 *) (frame + 0x20), (Vec3 *) &v.x, (Vec3 *) (frame + 0x60));
    var_a3 = arg0->pad140[1];
    if ((var_a3 == 9) && (arg0->kind != 1)) {
        var_a3 = 3;
    }
    switch (arg0->kind) {
    case 1:
        if (var_a3 == 9) {
            var_a3 = 7;
        } else if ((var_a3 == 3) && (arg0->pad120[0x1E] == 0) && (arg0->pad140[0] == 2)) {
            var_a3 = 7;
        }
        break;
    case 7:
    case 0x24:
    case 0x12:
        if ((var_a3 == 1) || (var_a3 == 3)) {
            var_a3 = 8;
        }
        break;
    case 0xC:
    case 0xD:
    case 0x23:
    case 0x33:
        if ((var_a3 != 6) && (var_a3 != 0xA) && (var_a3 != 0xD)) {
            var_a3 = 0xE;
            if (arg0->unk142 != 0xB && arg0->unk142 != 0xF) {
                var_a3 = 5;
            }
        }
        break;
    case 0x21:
        if (((u32)(arg0->unk142 - 0xC) < 2) || (arg0->unk142 == 0xE)) {
block_38:
            var_a3 = 0xC;
        }
        break;
    case 0x2B:
        if ((arg0->def != 0) && (var_a3 != 6)) {
            var_a3 = 0xB;
            if (arg0->pad120[0x1E] == 4) {
                goto block_38;
            }
        }
        break;
    }
    func_005AC3D0(arg0, (f32 *)(frame + 0x20), (f32 *) arg0->pad120, (s32)var_a3);
}


void F2_func_00612870(u8 *arg0, s32 arg1) {
    if ((s16)arg1 < FIELD(arg0, s16, 0xC28)) {
        D_0023BEEC = 2;
        D_0023BEF0 = FIELD((F2_D_00760631 + (FIELD(arg0, u8, 0xC43) * 0x60)), u8, 0);
    }
}


void F2_func_00613180(Thing *arg0, f32 fparg1, f32 f1) {
    s32 sp4C[0x10];         /* (what is known: its address is handed on) */
    DrawObjFull *var_s0;
    f32 temp_f0;

    f32 temp_f0_2;

    var_s0 = D_0023BDF4;
    arg0->unkBF8[0x14] = 0;
loop_18:
    if (var_s0 == NULL) {
        return;
    }
    if ((var_s0->active != 0) && (var_s0->unk544 > 0) && (var_s0->visible == 1)) {
        if ((arg0->kind != var_s0->kind) && ((var_s0->kind == 0x16) || (var_s0->kind == 0x29))) {
            if (FIELD(var_s0, u8, 0xC4A) == 0) {
                var_s0 = var_s0->next;
                goto loop_18;
            }
            if (func_00549860(arg0->pos, var_s0->unk38, 0x4FFFF, 0, sp4C) == 1) {
                var_s0 = var_s0->next;
                goto loop_18;
            }
            F2_D_0024B140 = arg0->pos[0] - var_s0->unk38[0];
            temp_f0 = arg0->pos[2] - var_s0->unk38[2];
            F2_D_0024B138 = temp_f0;
            temp_f0_2 = func_00341860((F2_D_0024B140 * F2_D_0024B140) + (temp_f0 * temp_f0));
            if (!(temp_f0_2 < D_006F6E80[arg0->unkBAC[3]])) {
                var_s0 = var_s0->next;
                goto loop_18;
            }
            if (func_006055F0(arg0, var_s0->unk38, (u32)D_006F6E40[arg0->unkBAC[4]]) != 0) {
                arg0->unkBF8[0x14] = 0x1FFF;
                arg0->unkC25 = 2;
                arg0->unkC26 = var_s0->unkB98;
                return;
            }
            if (temp_f0_2 < f1) {
                arg0->unkBF8[0x14] = 0x1FFF;
                arg0->unkC25 = 2;
                arg0->unkC26 = var_s0->unkB98;
                return;
            }
            var_s0 = var_s0->next;
            goto loop_18;
        }
    }
    var_s0 = var_s0->next;
    goto loop_18;
}


void F2_func_00613330(void) {
    DrawObjFull *var_a6;
    s32 var_a3;
    s64 temp_a0;
    s64 var_a0;
    s64 var_a4;
    s64 var_a5;

    u8 *temp_a0_2;

    var_a6 = D_0023BDF4;
    var_a5 = 0;
    var_a0 = (s64)0 << 0x38;
    do {
        var_a4 = 0;
loop_2:
        temp_a0 = (s8)(var_a4);
        var_a4 = (s8)((var_a4 + 1));
        FIELD((F2_D_00766730 + ((var_a0 >> 0x38) * 0xA) + temp_a0), s8, 0) = 0xFF;
        if (var_a4 < 0xA) {
            goto loop_2;
        }
        var_a5 = (s8)((var_a5 + 1));
        var_a0 = (s64)var_a5 << 0x38;
    } while (var_a5 < 4);
    var_a3 = 0;
loop_8:
    if (var_a6 != NULL) {
        if ((var_a6->active == 0) || (temp_a0_2 = &F2_D_00766730[var_a3 & 0xFF], var_a3 = (var_a3 + 1) & 0xFF, *temp_a0_2 = var_a6->unk6, ((var_a3 < 0xA) != 0))) {
            var_a6 = var_a6->next;
            goto loop_8;
        }
    }
}


s32 F2_func_00613CA0(s32 arg0, f32 *arg1, u32 arg2) {
    u8 frame[0x30];

    func_00346CD0((s16 *)(frame + 0x28), (const f32 *)(arg0 + 0x38), arg1);
    return arg2 >= (u32)(((u16)FIELD(frame, Rot4, 0x28).v[1] + ((arg2 >> 1) & 0xFFFF)) & 0xFFFF);
}


s32 F2_func_00613D80(u8 *arg0, f32 *arg1, f32 *arg2, u32 arg3) {
    u8 frame[0x40];
    u32 temp_a0;

    u32 temp_a1;

    if (arg3 == 0x10000) {
        return 0xFFFF;
    }
    func_00346CD0((s16 *)(frame + 0x38), arg1, arg2);
    temp_a1 = arg3 >> 1;
    temp_a0 = ((u16)FIELD(frame, Rot4, 0x38).v[1] + ((0x10000 - FIELD(arg0, u16, 0x92)) & 0xFFFF)) & 0xFFFF;
    if (temp_a0 < temp_a1) {
        return 0x8002;
    }
    if ((u32)(0x10000 - temp_a1) < temp_a0) {
        return 0x8001;
    }
    return (((s32)temp_a0 >= 0x8000) ? 1 : 2);
}


void func_005DFD20(Thing *t) {
    t->padC2D_ = 1;
    ((s16 (*)(Thing *)) D_006DAE90[t->act[1]])(t);
}


void func_005E0770(Thing *t) {
    u8 *temp_a1;

    temp_a1 = D_0071A075 + (t->set * 0x60);
    *temp_a1 |= 0x10;
    t->padC2D_ = 0;
    ((s16 (*)(Thing *, u8 *, u8)) D_006DAEB0[t->act[1]])(t, temp_a1, t->set);
}


void func_005E1450(Thing *t) {
    t->padC2D_ = 0;
    ((s16 (*)(Thing *)) D_006DAEE0[t->act[1]])(t);
}


void func_005E1AA0(Thing *t) {
    t->padC2D_ = 0;
    ((s16 (*)(Thing *)) D_006DAF00[t->act[1]])(t);
}


void func_005E2320(Thing *t) {
    t->padC2D_ = 0;
    ((s16 (*)(Thing *)) D_006DAF30[t->act[1]])(t);
}


void func_005E30B0(Thing *t) {
    t->padC2D_ = 0;
    ((s16 (*)(Thing *)) F2_D_00249B48[t->act[1]])(t);
}


void func_005E39E0(Thing *t) {
    u8 temp_a0;

    if (t->target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (func_0060EF30(t) == 0) {
            t->act[0] = 1;
            t->act[1] = 0;
            func_005E4000(t);
            return;
        }
        temp_a0 = (u8)t->unkC25;
        if (temp_a0 == 2) {
            if (FIELD(((temp_a0 * 0x14) + (u8 *)t), s16, 0xC00) < 0xFA) {
                func_005E3900(t);
                return;
            }
            goto block_8;
        }
        if (FIELD(((t->unkC26 * 2) + ((temp_a0 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
            func_005E3900(t);
            return;
        }
block_8:
        if (func_005E43C0(t) == 0) {
            t->act[0] = 1;
            t->act[1] = 3;
            func_005E4000(t);
            t->unkC36 = 1;
        }
    }
}


s32 func_005E43C0(Thing *t) {
    u8 frame[0x50];
    f32 temp_f1;
    f32 temp_f20;
    s16 temp_a0_3;
    s16 temp_v1;
    s16 temp_v1_2;
    s64 temp_a0_2;
    s64 temp_v0_2;
    s64 var_v0_2;
    u8 temp_a0;
    u8 temp_v0;

    u8 *temp_s0;

    temp_s0 = t->target;
    FIELD(frame, f32, 0x4C) = FIELD(D_0023AB4C, f32, 0);
    if (func_0060EF30(t) == 0) {
        return 0;
    }
    if (temp_s0 == NULL) {
        return 0;
    }
    temp_a0 = (u8)t->unkC25;
    if (temp_a0 == 2) {
        if (FIELD(((temp_a0 * 0x14) + (u8 *)t), s16, 0xC00) < 0xFA) {
            return 0;
        }
        if (FIELD(temp_s0, u8, 0xC4A) == 0) {
            return 0;
        }
        goto block_13;
    }
    if (FIELD(((t->unkC26 * 2) + ((temp_a0 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
        return 0;
    }
    if (FIELD(temp_s0, s32, 0xBB8) & 0x8DC8) {
        return 0;
    }
block_13:
    if (func_005797A0(t, FIELD(temp_s0, s8, 3)) != 0) {
        return 0;
    }
    temp_v0 = t->act[0];
    if (temp_v0 == 2) {
        return 0;
    }
    if ((u8)t->unkC25 == 2) {
        temp_f20 = func_001916E0(t->pos, (const f32 *)((u8 *)temp_s0 + 0x38));
        temp_a0_2 = (s16)(F2_func_005EB980((u8 *) t, (s32)temp_s0));
        if (temp_f20 <= 100.0f) {
            temp_v1 = FIELD(temp_s0, s16, 0x542);
            if (((temp_v1 < 0) ? (s32)(temp_v1 + 3) >> 2 : temp_v1 >> 2) >= FIELD(temp_s0, s16, 0x540)) {
                func_005E41A0(t, 2, 0);
            } else {
                func_005E41A0(t, 2, 5);
            }
            func_005E3A90(t);
            func_005E3AF0(t, 0);
            return 1;
        }
        if (FIELD(D_0023BEC0, s16, 0x5C) <= 0) {
            if (temp_f20 <= 150.0f) {
                FIELD(D_0023BEC0, s16, 0x5C) = (s16)(0xB4 / (s32)D_0023BF7C);
                func_001ADEF0(1);
                func_005E41A0(t, 2, FIELD(((func_001ADEF0(1) & 0xFFFF & 3) + (s32)frame), u8, 0x4C));
                func_005E3A90(t);
                func_005E3AF0(t, 0);
                return 1;
            }
            goto block_29;
        }
block_29:
        var_v0_2 = (s64)temp_a0_2 << 0x30;
        if (D_00306590.unk1A == 0x23) {
            if (D_00306590.unk1C != 0x18) {
                var_v0_2 = (s64)temp_a0_2 << 0x30;
                goto block_32;
            }
            return 0;
        }
block_32:
        temp_v0_2 = var_v0_2 >> 0x30;
        if ((temp_v0_2 < 0x1000) && (temp_v0_2 >= -0xFFF)) {
            if ((t->act[0] == 1) && (t->act[1] == 4)) {
                if ((0xF0 / (s32)D_0023BF7C) >= t->unkE) {
                    func_005E41A0(t, 2, 4);
                    func_005E3A90(t);
                    func_005E3AF0(t, 0);
                    return 1;
                }
                return 0;
            }
            if ((t->unkBE8[0] == 3) && (t->unkBE8[1] == 0) && !(temp_f20 < 150.0f)) {
                func_005E41A0(t, 2, 4);
                func_005E3A90(t);
                func_005E3AF0(t, 0);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    temp_f1 = t->unkBD4;
    if (temp_f1 <= 100.0f) {
        temp_v1_2 = FIELD(temp_s0, s16, 0x542);
        if (((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 3) >> 2 : temp_v1_2 >> 2) >= FIELD(temp_s0, s16, 0x540)) {
            func_005E41A0(t, 2, 0);
        } else {
            func_005E41A0(t, 2, 5);
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if ((FIELD(D_0023BEC0, s16, 0x5C) <= 0) && (temp_f1 <= 150.0f)) {
        FIELD(D_0023BEC0, s16, 0x5C) = (s16)(0xB4 / (s32)D_0023BF7C);
        if (FIELD(temp_s0, u8, 0x54B) == 0x80) {
            func_005E41A0(t, 2, 3);
        } else {
            func_001ADEF0(1);
            func_005E41A0(t, 2, FIELD(((func_001ADEF0(1) & 0xFFFF & 3) + (s32)frame), u8, 0x4C));
        }
        func_005E3A90(t);
        func_005E3AF0(t, 0);
        return 1;
    }
    if (FIELD(D_0023BEC0, s16, 0x5E) <= 0) {
        if (((s16)t->maxHp / 3) < t->hp) {
            temp_a0_3 = FIELD(temp_s0, s16, 0x542);
            if (((temp_a0_3 < 0) ? (s32)(temp_a0_3 + 3) >> 2 : temp_a0_3 >> 2) >= FIELD(temp_s0, s16, 0x540)) {
                if (temp_f1 <= 200.0f) {
                    FIELD(D_0023BEC0, s16, 0x5E) = (s16)(0x12C / (s32)D_0023BF7C);
                    func_005E41A0(t, 2, 2);
                    func_005E3A90(t);
                    func_005E3AF0(t, 0);
                    return 1;
                }
                goto block_65;
            }
            goto block_65;
        }
        if (temp_f1 <= 200.0f) {
            FIELD(D_0023BEC0, s16, 0x5E) = (s16)(0x12C / (s32)D_0023BF7C);
            func_005E41A0(t, 2, 2);
            func_005E3A90(t);
            func_005E3AF0(t, 0);
            return 1;
        }
        goto block_65;
    }
block_65:
    if ((D_00306590.unk1A != 0x23) || (D_00306590.unk1C != 0x18)) {
        if ((t->unkBD8 < 0x1000) && (t->unkBD8 >= -0xFFF)) {
            if ((temp_v0 == 1) && (t->act[1] == 4)) {
                if ((0xF0 / (s32)D_0023BF7C) >= t->unkE) {
                    func_005E41A0(t, 2, 4);
                    func_005E3A90(t);
                    func_005E3AF0(t, 0);
                    return 1;
                }

                return 0;
            }
            if ((t->unkBE8[0] == 3) && (t->unkBE8[1] == 0) && !(temp_f1 < 150.0f)) {
                func_005E41A0(t, 2, 4);
                func_005E3A90(t);
                func_005E3AF0(t, 0);
                return 1;
            }
            return 0;
        }
    }
    return 0;
}


void func_005FFD50(DrawObjFull *o) {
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
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unkBC8 = 0;
        if (func_001AF540(o) == 1) {
            D_00389660 += 1;
        }
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC428);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) o, 1.0f) == 1) {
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
        if (o->unkF4[0x22] != 0) {
            o->unkF4[0x22] = 0;
            o->unkF4[0x21] |= 1;
            o->act[2] = 3;
        }
        break;
    case 3:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC430);
        break;
    case 4:
        if ((s8)func_0055C030((Thing *) o, 1.0f) == 1) {
            func_0055C520((Thing *) o);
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
        break;
    }
}


void func_005FD740(DrawObjFull *o) {
    u8 *var_a3;

    u8 *var_a3_2;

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
        func_0055C4E0((Thing *) o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (o->unkBA0 & 0x20000000) {
            var_a3 = F2_D_00752B48;
        } else {
            var_a3 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752E40, D_0048BF60.unk18, o->kind, var_a3);
        func_0064E360(o, 4, o->unkCB0);
        if (o->unkBA0 & 0x20000000) {
            var_a3_2 = F2_D_00752B48;
        } else {
            var_a3_2 = F2_D_00752B58;
        }
        printf((const char *)F2_D_00752E80, D_0048BF60.unk18, o->kind, var_a3_2);
        F2_func_0068BB30((s32)o->unkCB0, o);
    case 1:
        o->unk54F = 8;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC378);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= 0xDFFFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    }
}


s32 func_005F78F0(DrawObjFull *o) {
    DrawObjFull *temp_a2_3;
    s32 temp_a2_2;
    s32 temp_a3;
    s32 var_a5;
    s32 var_v0;
    s64 temp_a0_2;
    s64 temp_s1;
    u32 temp_a2;
    u8 *temp_a1;
    u8 *var_a4;

    u8 temp_a0;

    temp_a0 = o->unkCB0;
    if (temp_a0 == 0) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return 1;
    }
    if (!(o->ctrl.cur & 1)) {
        o->act[0] = 1;
        o->act[1] = 0xB1;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        return 1;
    }
    var_a5 = 0;
loop_16:
    temp_a2 = var_a5 & 0xFF;
    if (temp_a2 >= (u32)D_0023BE14) {
        temp_a0_2 = (s8)(func_0067E360(temp_a0, o));
        if (o->unkBA0 & 0x20000000) {
            var_a4 = F2_D_00752B48;
        } else {
            var_a4 = F2_D_00752B58;
        }
        temp_s1 = (s8)(temp_a0_2);
        printf((const char *)F2_D_00752CE0, D_0048BF60.unk18, o->kind, temp_s1, var_a4);
        switch (temp_s1) {
        case 0:
        case 5:
            o->unkBA0 |= 0x20000000;
            o->act[0] = 1;
            o->act[1] = 0xB2;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 1:
            o->act[0] = 1;
            o->act[1] = 0xB0;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        default:
            o->act[0] = 1;
            o->act[1] = 0xB1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            break;
        }
        return 1;
    }
    var_v0 = var_a5 + 1;
    if (o->kind != temp_a2) {
        temp_a2_2 = var_a5 & 0xFF;
        temp_a3 = temp_a2_2 * 0x1100;
        temp_a2_3 = &D_00476DD0[temp_a2_2];
        if ((temp_a2_3->unkBA0 & 0x20000000) && (temp_a0 == temp_a2_3->unkCB0)) {
            temp_a1 = &D_00476DD0->act[1] + temp_a3;
            if (*temp_a1 != 0xB2) {
                if (FIELD(((u8 *)&D_00476DD0->unk54F + temp_a3), u8, 0) != 8) {
                    o->act[0] = 1;
                    o->act[1] = 0xB1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return 1;
                }
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = *temp_a1;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            return 1;
        }
        var_v0 = var_a5 + 1;
        var_a5 = var_v0 & 0xFF;
        goto loop_16;
    }
    var_a5 = var_v0 & 0xFF;
    goto loop_16;
}


void func_005EA470(DrawObjFull *o) {
    u8 frame[0x1F0];
    Vec3 v2;
    Vec3 v;
    f32 *temp_s1;
    s32 var_a5;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s4;
    s32 var_v0;
    s8 *temp_a3;
    s8 *var_a4;
    s8 temp_a1;
    u8 *temp_a2;
    u8 *temp_s1_2;
    u8 *temp_s2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;

    u8 *temp_v0_4;

    var_a4 = D_0023ABE8;
    if (o->unk54D == 1) {
        var_a4 = D_0023ABF0;
    }
    var_a5 = 0;
    do {
        temp_a3 = &var_a4[var_a5];
        temp_a1 = FIELD(temp_a3, s8, 0);
        temp_a2 = (u8 *)((var_a5 * 4) + (s32)frame);
        var_a5 += 1;
        FIELD(temp_a2, s32, 0x1C0) = (s32)FIELD(((u8 *)o->model + (temp_a1 * 4)), s32, 0x820);
        FIELD(temp_a2, s32, 0x1B0) = (s32)FIELD(((u8 *)o->model + (FIELD(temp_a3, s8, 4) * 4)), s32, 0x820);
    } while (var_a5 < 4);
    var_s0 = 0;
    var_v0 = 0 * 8;
    do {
        var_s4 = 0;
        temp_v0 = (u8 *)(var_v0 + (s32)frame);
loop_6:
        temp_v0_2 = (u8 *)(((var_s4 + (var_s0 * 2)) * 0xC) + (s32)frame);
        temp_s1 = (f32 *)((u8 *)temp_v0_2 + 0x180);
        func_001913A0(temp_s1, D_006DB8A0[var_s4], FIELD(temp_v0, f32 *, 0x1C0));
        var_s4 += 1;
        FIELD(temp_v0_2, f32, 0x180) += FIELD(FIELD(temp_v0, f32 *, 0x1C0), f32, 0x30);
        FIELD(temp_s1, f32, 4) = (f32)(FIELD(temp_s1, f32, 4) + FIELD(FIELD(temp_v0, f32 *, 0x1C0), f32, 0x34));
        FIELD(temp_s1, f32, 8) = (f32)(FIELD(temp_s1, f32, 8) + FIELD(FIELD(temp_v0, f32 *, 0x1C0), f32, 0x38));
        if (var_s4 < 2) {
            goto loop_6;
        }
        var_s0 += 1;
        var_v0 = var_s0 * 8;
    } while (var_s0 < 2);
    v.x = 0.0f;
    FIELD(frame, s32, 0x178) = 0x41280000;
    v.y = -100.0f;
    v.z = 0.0f;
    func_001918A0((f32 *)(frame + 0x160), (const f32 *)(FIELD(frame, s32, 0x1C0) + 0x30));
    func_001918A0((f32 *)(frame + 0x16C), (const f32 *)(FIELD(frame, s32, 0x1C4) + 0x30));
    func_005E9DA0((frame + 0x160), (frame + 0x120));
    func_001918A0((f32 *)(frame + 0x160), (const f32 *)(FIELD(frame, u8 *, 0x1C8) + 0x30));
    func_001918A0((f32 *)(frame + 0x16C), (const f32 *)(FIELD(frame, s32, 0x1CC) + 0x30));
    func_005E9DA0((frame + 0x160), (frame + 0xE0));
    FIELD(frame, f32 *, 0xD0) = FIELD(frame, f32 *, 0x1C8);
    var_s0_2 = 0;
    do {
        temp_v0_3 = (u8 *)((var_s0_2 * 0xC) + (s32)frame);
        temp_s2 = (u8 *)temp_v0_3 + 0x180;
        FIELD(frame, f32 *, 0xC0) = (f32 *)((u8 *)temp_s2 + 0x18);
        FIELD(frame, f32 *, 0xB0) = (f32 *)((u8 *)temp_s2 + 0x1C);
        FIELD(frame, f32 *, 0xA0) = (f32 *)((u8 *)temp_s2 + 0x20);
        v2.x = FIELD(temp_s2, f32, 0x18) - FIELD(temp_v0_3, f32, 0x180);
        v2.y = FIELD(temp_s2, f32, 0x1C) - FIELD(temp_s2, f32, 4);
        v2.z = FIELD(temp_s2, f32, 0x20) - FIELD(temp_s2, f32, 8);
        func_00191750(&v2.x);
        temp_v0_4 = (u8 *)((var_s0_2 * 4) + (s32)frame);
        temp_s1_2 = (u8 *)temp_v0_4 + 0x1B0;
        v.x = D_00239E98 * v2.x;
        v.y = D_00239E98 * v2.y;
        v.z = D_00239E98 * v2.z;
        func_00190ED0(FIELD(temp_v0_4, f32 *, 0x1B0), (const f32 *)FIELD(frame, s32, 0x1C0));
        FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x30) = (f32)(v.x + FIELD(temp_v0_3, f32, 0x180));
        FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x34) = (f32)(v.y + FIELD(temp_s2, f32, 4));
        FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x38) = (f32)(v.z + FIELD(temp_s2, f32, 8));
        if (func_005E9EE0((f32 *)(FIELD(temp_v0_4, u8 *, 0x1B0) + 0x30), (frame + 0x120), &v.x, 1.0f) != 0) {
            FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x30) = v.x;
            FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x34) = (f32)v.y;
            FIELD(FIELD(temp_v0_4, f32 *, 0x1B0), f32, 0x38) = (f32)v.z;
        }
        v.x = D_00239E9C * v2.x;
        v.y = D_00239E9C * v2.y;
        v.z = D_00239E9C * v2.z;
        func_00190ED0(FIELD(temp_s1_2, f32 *, 8), FIELD(frame, f32 *, 0xD0));
        FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x30) = (f32)(v.x + *FIELD(frame, f32 *, 0xC0));
        FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x34) = (f32)(v.y + *FIELD(frame, f32 *, 0xB0));
        FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x38) = (f32)(v.z + *FIELD(frame, f32 *, 0xA0));
        if (func_005E9EE0((f32 *)(FIELD(temp_s1_2, u8 *, 8) + 0x30), (frame + 0xE0), &v.x, 1.0f) != 0) {
            FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x30) = v.x;
            FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x34) = (f32)v.y;
            FIELD(FIELD(temp_s1_2, f32 *, 8), f32, 0x38) = (f32)v.z;
        }
        var_s0_2 += 1;
    } while (var_s0_2 < 2);
}


void func_005FA590(DrawObjFull *o) {
    s32 var_v0;

    if (o->unkAB9 == 0x18) {
        var_v0 = 0;
    } else {
        var_v0 = 5;
    }
    o->unk54A |= 0x1F;
    switch ((func_00635970(o) & 0xFF)) {
    case 1:
        o->act[2] = 0;
    default:
        func_005408B0(o);
        switch (o->act[2]) {
        case 0:
            o->unk54F = 0x32;
            o->unkD10[0] = 1;
            func_00635920(o);
            o->act[2]++;
            NO_STEP(o);
        case 1:
            o->act[2]++;
            func_0055C520((Thing *) o);
            func_005A4880(o, 0.0f, 20.0f, D_006DC220[(var_v0 & 0xFF & 0xFF) + 1]);
            func_0055C4E0((Thing *) o);
            break;
        case 2:
            func_0055C030((Thing *) o, 1.0f);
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
        func_0055C4E0((Thing *) o);
        break;
    }
}


void func_005EDB60(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->unkBAC[0]] = 0;
    }
    ((s16 (*)(Thing *)) D_006DBC20[t->act[1]])(t);
}


void func_005EE3A0(Thing *t) {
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
        t->parts[t->unkBAC[0]] = 0;
    }
    ((s16 (*)(Thing *, u8)) D_006DBC30[t->act[1]])(t, t->set);
}


void func_005EEC30(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkBA3 = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->unkBAC[0]] = 0;
    }
    ((s16 (*)(Thing *)) D_006DBC50[t->act[1]])(t);
}


void func_005EF540(Thing *t) {
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->parts[t->unkBAC[0]] = 0;
    }
    ((s16 (*)()) D_006DBC80[t->act[1]])();
}


void func_005F02B0(Thing *t) {
    s16 temp_v1;
    s64 temp_a0;
    u8 temp_v1_4;

    u8 var_v0;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
        func_005EFCC0(t);
        return;
    }
    temp_a0 = (s8)(func_005F00B0(t));
    if (temp_a0 >= 0) {
        if ((t->act[0] == 1) && ((temp_a0 == 1) || (temp_a0 == 3)) && ((temp_v1 = t->unkBD8, ((temp_v1 < -0x800) != 0)) || (temp_v1 >= 0x801))) {
            t->act[3] = t->act[1];
            t->act[1] = 4;
        }
        switch (t->act[0]) {
        case 1:
            if ((t->act[1] != 2) && (t->act[1] != 0xA)) {
                var_v0 = 0xA;
                if (t->unk520 != 4) {
                    if (t->unk520 == 5) {
                        var_v0 = 0xA;
                        goto block_22;
                    }
                    goto block_16;
                }
                goto block_22;
            }
block_16:
            if ((t->act[0] == 2) && ((temp_v1_4 = t->act[1], (temp_v1_4 == 1)) || (temp_v1_4 == 2))) {
                if (t->unk520 != 4) {
                    var_v0 = 0xC;
                    if (t->unk520 != 5) {
block_22:
                        t->act[2] = var_v0;
                    }
                }
            }
            break;
        }
        func_005F0900(t);
        t->unkC36 = 7;
    }
}


void func_005F0440(Thing *t) {
    s16 temp_v1_4;
    s16 temp_v1_5;

    u8 temp_a1;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (FIELD(((t->unkC26 * 2) + (((u8)t->unkC25 * 0x14) + (u8 *)t)), s16, 0xC00) < 0xFA) {
        func_005EFCC0(t);
        return;
    }
    if ((s8)func_005F00B0(t) >= 0) {
        temp_a1 = t->act[0];
        if (temp_a1 == 1) {
            if ((t->act[1] != 2) && (t->act[1] != 0xA)) {
                if (t->unk520 != 4) {
                    if (t->unk520 == 5) {
                        goto block_9;
                    }
                    goto block_11;
                }
block_9:
                t->act[2] = 0xA;
            } else {
                goto block_11;
            }
        } else {
block_11:
            if (temp_a1 == 2) {
                if (((t->act[1] == 1) || (t->act[1] == 2)) && (temp_v1_4 = t->unk520, (temp_v1_4 != 4)) && (temp_v1_4 != 5)) {
                    t->act[2] = 0xC;
                } else {
                    goto block_18;
                }
            } else {
block_18:
                if (temp_a1 == 1) {
                    if ((t->unkBD4 < 130.0f) && ((temp_v1_5 = t->unkBD8, ((temp_v1_5 < -0x4000) != 0)) || (temp_v1_5 >= 0x4001))) {
                        t->act[3] = t->act[1];
                        t->act[1] = 4;
                    }
                }
            }
        }
        func_005F0900(t);
        t->unkC36 = 7;
    }
}


void func_005F11F0(Thing *t) {
    u8 frame[0x80];
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 var_f2;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 var_v0_2;
    s16 var_v0_3;
    s32 var_s0;
    s32 var_v1;

    u8 var_v0;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0x30);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (!(t->unkC38 & 1)) {
        temp_f0 = func_00191690(t->unkC0);
        if (!(temp_f0 <= 0.0f)) {
            if (t->unk520 != 0xA) {
                if (t->unk520 == 0xB) {
                    goto block_7;
                }
                func_003405D0(100.0f / temp_f0, (f32 *)(frame + 0x40), t->unkC0);
            } else {
block_7:
                func_003405D0(60.0f / temp_f0, (f32 *)(frame + 0x40), t->unkC0);
            }
            func_003404F0((f32 *)(frame + 0x50), (const f32 *)((Vec3 *) (frame + 0x40)), (const f32 *)((Vec3 *) t->pos));
            if ((func_005494C0(t->pos, (f32 *)(frame + 0x50), &v2.x, &v.x, -1, 0, (s32 *)(frame + 0x7C)) != 0) && (FIELD(frame, s32, 0x7C) & 1) && (FIELD(frame, s32, 0x7C) & 0x100000)) {
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                FIELD(t, s16, 0xD48) = (s16)t->unk520;
                t->act[3] = t->act[1];
                t->act[1] = 0xC;
                var_s0 = 0;
                if (t->unkBA3 == 0) {
                    var_v0 = 2;
                } else {
                    var_v0 = 3;
                }
                t->act[2] = var_v0;
                if (t->unkBA3 == 2) {
                    if (func_001917C0((f32 *) &t->pushA.unk2[6], &v.x) == 0.0f) {
                        temp_v1_2 = t->unk520;
                        if (temp_v1_2 == 0xA) {
                            var_v0_2 = (s16)func_00346C50(&v.x, (const f32 *)(frame + 0x30)) + 0x4000;
                        } else if (temp_v1_2 == 0xB) {
                            var_v0_2 = (s16)func_00346C50(&v.x, (const f32 *)(frame + 0x30)) - 0x4000;
                        } else {
                            var_v0_2 = func_00346C50(&v.x, (const f32 *)(frame + 0x30));
                        }
                        t->rot[1] = var_v0_2;
                        var_s0 = 1;
                    } else {
                        temp_v1_3 = t->unk520;
                        if (temp_v1_3 == 0xA) {
                            var_v0_3 = (s16)func_00346C50((const f32 *)(frame + 0x30), &v.x) + 0x4000;
                        } else if (temp_v1_3 == 0xB) {
                            var_v0_3 = (s16)func_00346C50((const f32 *)(frame + 0x30), &v.x) - 0x4000;
                        } else {
                            var_v0_3 = func_00346C50((const f32 *)(frame + 0x30), &v.x);
                        }
                        goto block_33;
                    }
                } else {
                    temp_v1_4 = t->unk520;
                    if (temp_v1_4 == 0xA) {
                        var_v0_3 = (s16)func_00346C50(&v.x, (const f32 *)(frame + 0x30)) + 0x4000;
                    } else if (temp_v1_4 == 0xB) {
                        var_v0_3 = (s16)func_00346C50(&v.x, (const f32 *)(frame + 0x30)) - 0x4000;
                    } else {
                        var_v0_3 = func_00346C50(&v.x, (const f32 *)(frame + 0x30));
                    }
block_33:
                    t->rot[1] = var_v0_3;
                }
                if (t->unk520 != 0xA) {
                    if (t->unk520 == 0xB) {
                        goto block_37;
                    }
                    var_f2 = 101.0f;
                } else {
block_37:
                    var_f2 = 51.0f;
                }
                t->unk54A |= 1;
                t->pos[0] = v2.x + (v.x * var_f2);
                t->pos[1] = v2.y + (v.y * var_f2);
                t->pos[2] = v2.z + (v.z * var_f2);
                func_005F10B0(t);
                if (var_s0 != 0) {
                    t->rot[1] -= 0x8000;
                }
                t->unkC36 = 7;
                FIELD(t, f32, 0xD24) = (f32)FIELD(&v2.x, f32, 0);
                FIELD(t, f32, 0xD28) = (f32)FIELD(&v2.x, f32, 4);
                FIELD(t, f32, 0xD2C) = (f32)FIELD(&v2.x, f32, 8);
                FIELD(t, f32, 0xD18) = (f32)FIELD(&v.x, f32, 0);
                FIELD(t, f32, 0xD1C) = (f32)FIELD(&v.x, f32, 4);
                FIELD(t, f32, 0xD20) = (f32)FIELD(&v.x, f32, 8);
            }
        }
    }
}


void func_005F15A0(Thing *t) {
    u8 frame[0x140];
    Vec3 v6;
    Vec3 v5;
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f20;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s16 var_v0_4;
    s32 var_a1;

    s32 var_v1;

    var_v1 = 0xC;
    var_a0 = (f32 *)(frame + 0xC0);
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (!(t->unkC38 & 1) && (temp_f0 = func_00191690(t->unkC0), !(temp_f0 <= 0.0f))) {
        FIELD(&v4.x, f32, 0) = t->unkC0[0];
        FIELD(&v4.x, f32, 4) = (f32)t->unkC0[1];
        FIELD(&v4.x, f32, 8) = (f32)t->unkC0[2];
        if (t->unk520 != 0xA) {
            if (t->unk520 == 0xB) {
                goto block_7;
            }
            func_003405D0(100.0f / temp_f0, &v.x, &v4.x);
            var_f20 = 101.0f;
        } else {
block_7:
            func_003405D0(60.0f / temp_f0, &v.x, &v4.x);
            var_f20 = 51.0f;
        }
        v4.x += v.x + (t->pos[0] + FIELD(t, f32, 0xD18));
        v4.y += v.y + (t->pos[1] + FIELD(t, f32, 0xD1C));
        v4.z += v.z + (t->pos[2] + FIELD(t, f32, 0xD20));
        temp_f3 = v4.y;
        if (temp_f3 < FIELD(t, f32, 0xD44)) {
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 0xC;
            t->act[2] = 2;
            temp_v1_2 = t->unk520;
            if (temp_v1_2 == 0xA) {
                var_v0 = (s16)func_00346C50((const f32 *)(frame + 0xC0), (f32 *) &t->pushA.unk2[6]) + 0x4000;
            } else if (temp_v1_2 == 0xB) {
                var_v0 = (s16)func_00346C50((const f32 *)(frame + 0xC0), (f32 *) &t->pushA.unk2[6]) - 0x4000;
            } else {
                var_v0 = func_00346C50((const f32 *)(frame + 0xC0), (f32 *) &t->pushA.unk2[6]);
            }
            t->rot[1] = var_v0;
            t->pos[1] = FIELD(t, f32, 0xD44) + var_f20;
            func_005F10B0(t);
            t->unkC36 = 7;
            return;
        }
        if (!(temp_f3 <= FIELD(t, f32, 0xD40))) {
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 0xC;
            t->act[2] = 3;
            temp_v1_3 = t->unk520;
            if (temp_v1_3 == 0xA) {
                var_v0_2 = (s16)func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0xC0)) + 0x4000;
            } else if (temp_v1_3 == 0xB) {
                var_v0_2 = (s16)func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0xC0)) - 0x4000;
            } else {
                var_v0_2 = func_00346C50((f32 *) &t->pushA.unk2[6], (const f32 *)(frame + 0xC0));
            }
            t->rot[1] = var_v0_2;
            t->pos[1] = FIELD(t, f32, 0xD40) - var_f20;
            func_005F10B0(t);
            t->unkC36 = 7;
            return;
        }
        v3.x = v4.x - (FIELD(t, f32, 0xD18) * 20.0f);
        v3.y = temp_f3 - (FIELD(t, f32, 0xD1C) * 20.0f);
        v3.z = v4.z - (FIELD(t, f32, 0xD20) * 20.0f);
        func_003404F0((f32 *)(frame + 0xF0), (const f32 *)((Vec3 *) t->prevPos), (const f32 *)((Vec3 *) &t->pushA.unk2[6]));
        v2.x = FIELD(frame, f32, 0xF0) - (FIELD(t, f32, 0xD18) * 20.0f);
        v2.y = FIELD(frame, Vec3, 0xF0).y - (FIELD(t, f32, 0xD1C) * 20.0f);
        v2.z = FIELD(frame, Vec3, 0xF0).z - (FIELD(t, f32, 0xD20) * 20.0f);
        if (func_005494C0((f32 *)(frame + 0xF0), &v4.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x13C)) != 0) {
            if ((FIELD(frame, s32, 0x13C) & 1) && (FIELD(frame, s32, 0x13C) & 0x100000)) {
                var_a1 = 2;
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                FIELD(t, s16, 0xD48) = (s16)t->unk520;
                t->act[3] = t->act[1];
                t->act[1] = 0xC;
                t->act[2] = 0;
                goto block_38;
            }
            goto block_28;
        }
block_28:
        if (func_005494C0(&v4.x, &v3.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x13C)) != 0) {
            if (FIELD(frame, s32, 0x13C) & 1) {
                var_a1 = 1;
                if (FIELD(frame, s32, 0x13C) & 0x100000) {
                    goto block_38;
                }
            }
            goto block_33;
        }
block_33:
        if ((func_005494C0(&v3.x, &v2.x, &v6.x, &v5.x, -1, 0, (s32 *)(frame + 0x13C)) != 0) && (FIELD(frame, s32, 0x13C) & 1) && (FIELD(frame, s32, 0x13C) & 0x100000)) {
            var_a1 = 3;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            FIELD(t, s16, 0xD48) = (s16)t->unk520;
            t->act[3] = t->act[1];
            t->act[1] = 0xC;
            t->act[2] = 1;
block_38:
            switch ((var_a1 & 0xFF)) {
            case 1:
                func_00340560((f32 *) t->pushB.unk2, &v6.x, &v.x);
                FIELD(t, f32, 0xD18) = (f32)FIELD(&v5.x, f32, 0);
                FIELD(t, f32, 0xD1C) = (f32)FIELD(&v5.x, f32, 4);
                FIELD(t, f32, 0xD20) = (f32)FIELD(&v5.x, f32, 8);
                func_00577E00((f32 *) &t->pushB.unk2[0xC], (f32 *) &t->pushA.unk2[6], (s8)t->unkBA3);
                return;
            case 2:
                temp_v1_5 = t->unk520;
                if (temp_v1_5 == 0xA) {
                    var_v0_3 = (s16)func_00346C50(&v5.x, (const f32 *)(frame + 0xC0)) + 0x4000;
                } else if (temp_v1_5 == 0xB) {
                    var_v0_3 = (s16)func_00346C50(&v5.x, (const f32 *)(frame + 0xC0)) - 0x4000;
                } else {
                    var_v0_3 = func_00346C50(&v5.x, (const f32 *)(frame + 0xC0));
                }
                t->rot[1] = var_v0_3;
                t->pos[0] = v6.x + (v5.x * var_f20);
                t->pos[1] = v6.y + (v5.y * var_f20);
                var_f0 = v6.z + (v5.z * var_f20);
block_54:
                t->pos[2] = var_f0;
            default:
                func_005F10B0(t);
                func_00577D80((f32 *) &t->pushA.unk2[6], &v5.x, (f32 *)(frame + 0x70));
                func_00191C20((f32 *)(frame + 0x70), (f32 *)(frame + 0x80));
                if (FIELD(frame, f32, 0xA0) == 1.0f) {
                    FIELD(frame, f32, 0xA0) = D_00239E30;
                }
                t->rot[1] += (s16)(((s16)(s64)(s32)(0.5f + ((65536.0f * func_00191AE0(FIELD(frame, f32, 0xA0))) / D_00239E18)) & 0xFFFF));
                FIELD(t, f32, 0xD24) = (f32)FIELD(&v6.x, f32, 0);
                FIELD(t, f32, 0xD28) = (f32)FIELD(&v6.x, f32, 4);
                FIELD(t, f32, 0xD2C) = (f32)FIELD(&v6.x, f32, 8);
                FIELD(t, f32, 0xD18) = (f32)FIELD(&v5.x, f32, 0);
                FIELD(t, f32, 0xD1C) = (f32)FIELD(&v5.x, f32, 4);
                FIELD(t, f32, 0xD20) = (f32)FIELD(&v5.x, f32, 8);
                t->unkC36 = 7;
                break;
            case 3:
                temp_v1_6 = t->unk520;
                if (temp_v1_6 == 0xA) {
                    var_v0_4 = (s16)func_00346C50((const f32 *)(frame + 0xC0), &v5.x) + 0x4000;
                } else if (temp_v1_6 == 0xB) {
                    var_v0_4 = (s16)func_00346C50((const f32 *)(frame + 0xC0), &v5.x) - 0x4000;
                } else {
                    var_v0_4 = func_00346C50((const f32 *)(frame + 0xC0), &v5.x);
                }
                t->rot[1] = var_v0_4;
                t->pos[0] = (v6.x - (v3.x - v4.x)) - (v5.x * var_f20);
                t->pos[1] = (v6.y - (v3.y - v4.y)) - (v5.y * var_f20);
                var_f0 = (v6.z - (v3.z - v4.z)) - (v5.z * var_f20);
                goto block_54;
            }
        } else {
            t->pos[0] = t->prevPos[0];
            t->pos[1] = t->prevPos[1];
            t->pos[2] = t->prevPos[2];
            func_006050D0(t);
            func_005F22D0(t);
            func_005F06E0(t, 1, 0);
        }
    }
}


void func_005F37D0(Actor *a) {
    if ((a->state == 1) && (a->substate == 0xC)) {
        a->prevPos.x = a->pos.x;
        a->prevPos.y = a->pos.y;
        a->prevPos.z = a->pos.z;
    }
    func_00577E00((f32 *)((u8 *)a + 0xD30), (f32 *) a->unkD18, (s8)a->unkBA4[0x17]);
    func_005F10B0((Thing *) a);
}


void func_005F3B60(Npc *n) {
    NpcRecord *temp_s0;
    s32 temp_v0;

    u16 temp_v0_3;

    temp_s0 = &D_003614F0[n->slot];
    temp_v0 = func_005F4080(n);
    if (temp_v0 == 0) {
        switch (n->unkFD0[2]) {
        case 0:
            temp_v0_3 = FIELD(temp_s0, u16, 0x54);
            if (temp_v0_3 != 0) {
                n->unkFD4 = (s16)temp_v0_3;
                FIELD(n, u16, 0xFF2) = (u16)FIELD(temp_s0, u16, 0x56);
                n->unk113D[0x12] = 1;
                n->unkFCC = 1;
                n->unkFB7 = 0xFF;
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 8) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 8;
                    n->visible = 1;
                }
                n->unkFD0[2] += 1;
            } else if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
block_19:
                n->visible = 1;
            }
            break;
        case 1:
            if ((s8)n->unkFCC == 0) {
                n->unkFD4 = (s16)FIELD(temp_s0, u16, 0x54);
                FIELD(n, u16, 0xFF2) = (u16)FIELD(temp_s0, u16, 0x56);
                n->unk113D[0x12] = 1;
                n->unkFCC = 1;
                n->unkFB7 = 0xFF;
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 8) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 8;
                    goto block_19;
                }
            }
            break;
        }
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


s32 func_005F60D0(DrawObjFull *o) {
    if (func_0061D7A0(o, 0) != 0) {
        func_0064C620(o, 3);
        return 1;
    }
    if (o->isNpc != 0) {
        if (D_0048BF60.unk18 & 1) {
            return 0;
        }
        o->unkC82 = o->unkC7F;
        func_00631760(o, 1, 6);
        o->act[2] = 1;
        return 1;
    }
    if (o->ctrl.pressed & 0x10) {
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->unkC82 = o->unkC7F;
        func_00631760(o, 1, 6);
        o->act[2] = 1;
    }
    return 0;
}


void func_005FBF80(DrawObjFull *o) {
    DrawObjFull *temp_s0 = func_006350A0(o);
    f32 var_f20;
    s32 var_s1;
    s32 var_s2;

    o->unk54A |= 0x1C;
    switch ((func_00635970(o) & 0xFF)) {
    case 2:
        if ((temp_s0 != NULL) && (temp_s0->type == 1)) {
            o->unkBA0 &= 0xF7FFFFFF;
            temp_s0->unkBA0 &= 0xF7FFFFFF;
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 0.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
    case 1:
        o->act[2] = 0;
    default:
        if (temp_s0 == NULL) {
            o->unkBA0 &= 0xF7FFFFFF;
            o->unk54F = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            func_00635920(o);
            func_005A4490(o, 0x2050, 0.0f, 0.0f);
            func_0055C4E0((Thing *) o);
            return;
        }
        if (temp_s0->type != 1) {
            if (temp_s0->act[0] != 1) {
                o->unkBA0 &= 0xF7FFFFFF;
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
            switch (temp_s0->act[1]) {
            case 0xAD:
                if ((o->kind == D_0048BF60.unk1D) || (temp_s0->kind == D_0048BF60.unk1D) || (o->act[1] != 0x98)) {
                    o->act[0] = 1;
                    o->act[1] = 0xA2;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    func_00635920(o);
                    return;
                }
                goto block_32;
            default:
                o->unkBA0 &= 0xF7FFFFFF;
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
        } else {
            if ((o->kind == D_0048BF60.unk1D) && ((u32)((s8)temp_s0->unkFCD[2] - 1) >= 2)) {
                o->unkBA0 &= 0xF7FFFFFF;
                temp_s0->unkBA0 &= 0xF7FFFFFF;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                func_0064C620(o, 1);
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
            if (temp_s0->unk544 == 0) {
                o->unkBA0 &= 0xF7FFFFFF;
                temp_s0->unkBA0 &= 0xF7FFFFFF;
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
            if (temp_s0->act[0] == 1) {
                switch (temp_s0->act[1]) {
                case 0:
                case 0xAD:
                    temp_s0->act[1] = 0xA3;
                    temp_s0->act[2] = 0;
                    temp_s0->act[3] = 0;
                    break;
                }
            }
            if (temp_s0->unk1E2 != o->unk1E2) {
                o->unkBA0 &= 0xF7FFFFFF;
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
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
block_32:
            o->unkBA0 |= 0x08000000;
            temp_s0->unkBA0 |= 0x08000000;
            switch (o->act[2]) {
            case 0:
                o->unk54F = 0x16;
                temp_s0->unk54F = 0x3B;
                o->unkD10[0] = 1;
                func_00635950(o);
                o->act[2]++;
            case 1:
                o->act[2]++;
                switch (o->act[1]) {
                case 0x98:
                    var_s2 = 0;
                    var_s1 = 0;
                    break;
                case 0x99:
                    var_s2 = 4;
                    var_s1 = var_s2;
                    break;
                case 0x9A:
                    var_s2 = 5;
                    var_s1 = var_s2;
                    break;
                case 0x9B:
                    var_s2 = 2;
                    var_s1 = var_s2;
                    break;
                case 0x9C:
                    var_s2 = 2;
                    var_s1 = var_s2;
                    break;
                case 0x9D:
                    var_s2 = 2;
                    var_s1 = var_s2;
                    break;
                case 0x9E:
                    var_s2 = 3;
                    var_s1 = var_s2;
                    break;
                case 0x9F:
                    var_s2 = 3;
                    var_s1 = var_s2;
                    break;
                case 0xA0:
                    var_s2 = 3;
                    var_s1 = var_s2;
                    break;
                }
                func_0055C030((Thing *) o, 0.0f);
                func_0055C030((Thing *) temp_s0, 0.0f);
                func_0055C520((Thing *) o);
                func_0055C520((Thing *) temp_s0);
                func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DC2D0 + ((var_s2 & 0xFFFF) * 8)));
                func_005A4880(temp_s0, 0.0f, 10.0f, (s16 *)(D_006DC320 + ((var_s1 & 0xFFFF) * 8)));
                func_0055C4E0((Thing *) o);
                func_0055C4E0((Thing *) temp_s0);
                break;
            case 2:
                switch (o->act[1]) {
                case 0x98:
                    var_f20 = 1.0f;
                    break;
                case 0x99:
                    var_f20 = 1.0f;
                    break;
                case 0x9A:
                    var_f20 = 1.0f;
                    break;
                case 0x9B:
                    var_f20 = D_00239DDC;
                    break;
                case 0x9C:
                    var_f20 = D_00239DDC;
                    break;
                case 0x9D:
                    var_f20 = D_00239DDC;
                    break;
                case 0x9E:
                    var_f20 = 1.0f;
                    break;
                case 0x9F:
                    var_f20 = 1.0f;
                    break;
                case 0xA0:
                    var_f20 = 1.0f;
                    break;
                }
                func_0055C030((Thing *) temp_s0, var_f20);
                func_0055C030((Thing *) o, var_f20);
                break;
            }
            if (o->act[1] == 0x9A || o->act[1] == 0x99) {
                NO_STEP(o);
                NO_STEP(temp_s0);
            }
            func_00601530(o);
            func_006012C0(o);
        }
        break;
    }
}


void func_005FC940(DrawObjFull *o) {
    DrawObjFull *temp_s0 = func_006350A0(o);

    o->unk54A |= 0x1F;
    o->unk548 &= ~1;
    if (temp_s0 == NULL) {
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 0.0f);
        func_0055C4E0((Thing *) o);
        func_0064C620(o, 1);
        return;
    }
    if (o->act[1] != 0xAC) {
        goto block_6;
    }
    if ((temp_s0->act[1] != 0xA1) || (temp_s0->act[2] == 0xFF)) {
block_6:
        if (o->unkBA0 & 8) {
            o->unkBA0 &= ~8;
            o->unkB9B = 2;
            o->unkB9C = 2;
            if (o->unk544 == 0) {
                func_0062E5B0(o, (s32)(s16)(((s32)(func_001ADEF0(1) & 0xFFFF) % 10) + 0xA), 1);
                if (func_001AF540(o) == 1) {
                    *D_0038968C += 1;
                    if (temp_s0->type == 0) {
                        func_0034B7D0(0xE, (((temp_s0->unkB98 & 0xF) << 0xC) | (temp_s0->unkBB4 & 0xFFF)) & 0xFFFF, 0);
                    }
                }
            }
        }
    }
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (temp_s0->act[0]) {
    case 1:
        switch (temp_s0->act[1]) {
        case 0xA2:
            if ((o->kind == D_0048BF60.unk1D) || (temp_s0->kind == D_0048BF60.unk1D) || (o->act[1] != 0xA3)) {
                o->unk54A &= 0xFFFE;
                NO_STEP(o);
                o->act[0] = 1;
                o->act[1] = 0xAD;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->act[3] = 0;
                func_0064C620(o, 1);
                return;
            }
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA1:
block_35:
            o->unkBA0 |= 0x08000000;
            switch (o->act[2]) {
            case 0:
                o->unk54F = 0x3B;
                o->unkD10[0] = 1;
                func_00635920(o);
                o->act[2]++;
                o->unk31[1] = (D_00306590.unkC == 0) ? 0x78 : 0x3C;
                NO_STEP(o);
                if ((func_001AF540(o) == 1) && (o->act[1] == 0xAC) && (temp_s0->type == 0)) {
                    func_0034B7D0(6, (((temp_s0->unkB98 & 0xF) << 0xC) | (temp_s0->unkBB4 & 0xFFF)) & 0xFFFF, 0);
                    return;
                }
                return;
            case 1:
                if ((temp_s0->act[0] != 1) || (temp_s0->act[1] != 0xA1) || (temp_s0->act[2] >= 3)) {
                    if (o->act[1] != 0xAC) {
                        return;
                    }
                    if ((o->unk1F2 == 0xB9) || (o->unk1F2 == 0xBA)) {
                        if ((s8)o->unk1E8[9] & 0x40) {
                            o->act[0] = 1;
                            o->act[1] = 0xA3;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            func_0064C620(o, 1);
                            return;
                        }
                        goto block_52;
                    }
block_52:
                    if (temp_s0->act[0] == 1) {
                        if (temp_s0->act[1] != 0xA1) {
                            o->act[0] = 1;
                            o->act[1] = 0xA3;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            func_0064C620(o, 1);
                            return;
                        }
                        if (temp_s0->act[2] == 0xFF) {
                            o->act[0] = 1;
                            o->act[1] = 0xA3;
                            o->act[2] = 0;
                            o->act[3] = 0;
                            func_00635920(o);
                            func_0064C620(o, 1);
                        }
                    }
                }
                break;
            }
            break;
        default:
            if (o->act[1] != 0xAC) {
                o->act[0] = 1;
                o->act[1] = 0xAD;
                o->act[2] = 0;
                o->act[3] = 0;
                func_00635920(o);
                o->act[3] = 0;
                func_0064C620(o, 1);
                return;
            }
            if ((o->kind == D_0048BF60.unk1D) || (temp_s0->kind == D_0048BF60.unk1D)) {
                o->unkBA0 &= 0xF7FFFFFF;
                o->unk54F = 0;
                o->unk548 &= ~1;
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 1;
                o->act[3] = 0;
                func_00635920(o);
                func_005A4490(o, 0x2050, 0.0f, 20.0f);
                func_0055C4E0((Thing *) o);
                func_0064C620(o, 1);
                return;
            }
            goto block_35;
        }
        break;
    case 2:
        if (temp_s0->act[1] == 0x25) {
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = 1;
            return;
        }
    default:
        if (o->act[1] != 0xAC) {
            o->act[0] = 1;
            o->act[1] = 0xAD;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            o->act[3] = 0;
            func_0064C620(o, 1);
            return;
        }
        o->unkBA0 &= 0xF7FFFFFF;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 20.0f);
        func_0055C4E0((Thing *) o);
        func_0064C620(o, 1);
        break;
    }
}


void func_005F8C40(DrawObjFull *o) {
    o->unk54A |= 0x1F;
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
        func_0055C4E0((Thing *) o);
        func_0064C620(o, 1);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x2B;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
        o->unk38[0] = o->unkABC[0];
        o->unk38[2] = o->unkABC[2];
        o->unk92 = (s16)o->unkAC8;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 20.0f, (s16 *) D_006DC130);
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        func_0055C030((Thing *) o, 1.0f);
        break;
    }
}


void func_005FAD10(DrawObjFull *o) {
    s32 var_v0;

    s32 var_v0_2;

    o->unk54A |= 0x1F;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        func_00635920(o);
        NO_STEP(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        func_0063C1B0(o, 1);
    default:
        if (func_0063C1B0(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        var_v0 = 5;
        if (o->act[1] == 0x8E) {
            var_v0 = 0;
        }
        if (o->unkB9B == 2) {
            var_v0_2 = 3;
        } else {
            var_v0_2 = 0;
        }
        func_005A4880(o, 0.0f, 20.0f, (s16 *)(D_006DC270 + ((((var_v0 & 0xFFFF) + (var_v0_2 & 0xFFFF)) & 0xFFFF) * 8)));
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        if ((s8)func_0055C030((Thing *) o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = (o->act[1] == 0x8E) ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        func_00635920(o);
        break;
    }
}


void func_005FF8E0(DrawObjFull *o) {
    f32 var_f13;

    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (func_00635970(o) != 0) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = (s16)o->unkAC8;
        o->act[2] = 0;
        func_0063C1B0(o, 0);
        break;
    case 1:
        if (func_0063C1B0(o, 0) != 0) {
            o->act[3] = 2;
            o->unk54F = 0x40;
        }
        break;
    case 2:
        o->unk54F = 0x40;
        o->unk38[0] = o->unkC34[0];
        o->unk38[1] = o->unkC34[1];
        o->unk38[2] = o->unkC34[2];
        o->unk92 = o->unkC4C;
        o->unkBA8 = 1.0f;
        func_0055C520((Thing *) o);
        o->act[2] = 0;
        o->unkC40[2] = o->unkACC;
        o->unkC = o->unkAEA;
        if (o->unkC == 0) {
            o->act[3] = 4;
            return;
        }
        o->act[3]++;
        if (o->unkB9B == 2) {
            var_f13 = -16.0f;
        } else {
            var_f13 = -8.0f;
        }
        func_005A4490(o, 0x2051, 0.0f, var_f13);
        func_0055C4E0((Thing *) o);
        break;
    case 3:
        if (o->unkC == 0) {
            o->act[3]++;
        } else {
            o->unkC--;
        }
        func_0055C030((Thing *) o, o->unkBA8);
        break;
    case 4:
        func_0063A5F0(o);
        o->unkC40[2] -= o->unk4E4[2];
        if (o->unkC40[2] <= 0.0f) {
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
        break;
    }
}


void func_00600230(DrawObjFull *o) {
    f32 var_f1;
    f32 var_f1_2;

    f32 var_f2;

    o->unkBA4 &= ~0x100;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        o->unk31[1] = 0xFF;
        NO_STEP(o);
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        o->unk31[1] = 0xFF;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC480);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        if (D_00306590.unkC != 0) {
            var_f1 = 16.0f;
        } else {
            var_f1 = 32.0f;
        }
        o->unkB94 = 1.0f / var_f1;
        break;
    case 2:
        if (o->unk1E4 < 30.0f) {
            o->unk31[1] = 0xFF;
        }
        if (func_00543460(o, 0, 32.0f, 1.0f) != 0) {
            func_005ADB20(o);
        }
        if ((s8)func_0055C030((Thing *) o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            if (D_00306590.unkC != 0) {
                var_f1_2 = 16.0f;
            } else {
                var_f1_2 = 32.0f;
            }
            o->unkB94 = 1.0f / var_f1_2;
        }
        break;
    case 3:
        o->act[2]++;
        o->unkBA0 |= 0x800;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC488);
        func_0055C4E0((Thing *) o);
        break;
    case 4:
        o->unkBA0 |= 0x800;
        func_0055C030((Thing *) o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->unkBA0 |= 0x800;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, D_006DC490);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        if (D_00306590.unkC != 0) {
            var_f2 = 20.0f;
        } else {
            var_f2 = 40.0f;
        }
        o->unkB94 = -1.0f * (1.0f / var_f2);
        break;
    case 5:
        o->unkBA0 |= 0x800;
        o->unk31[1] = 0;
        if ((s8)func_0055C030((Thing *) o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unkBA0 |= 0x800;
        o->unk31[1] = 0;
        o->unk54F = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        func_00635920(o);
        func_005A4490(o, 0x2050, 0.0f, 10.0f);
        func_0055C4E0((Thing *) o);
        break;
    }
}


void func_00601D10(Thing *t) {
    u8 frame[0x60];
    s32 var_a2;
    u8 *temp_v0_2;

    u8 *temp_v0_3;

    FIELD((frame + 0x20), u128, 0) = (u128)FIELD(D_006DC750, u128, 0);
    FIELD((frame + 0x20), u128, 0x10) = (u128)FIELD(D_006DC750, u128, 0x10);
    t->unk54A = 0x13;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x309;
    switch (t->act[0]) {
    case 1:
        break;
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->shadow = 0;
        func_0018F7C0(t->mtx);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
        if (t->def == 1) {
            t->unk54A &= 0xFFFB;
            t->unk1A8 = D_006DC710;
        } else {
            t->unk54A |= 4;
            t->unk1A8 = NULL;
        }
        var_a2 = 0;
        t->prevPos[0] = t->pos[0];
        t->prevPos[1] = t->pos[1];
        t->prevPos[2] = t->pos[2];
        t->prevRot[0] = t->rot[0];
        t->prevRot[1] = t->rot[1];
        t->prevRot[2] = t->rot[2];
        t->prevRot[3] = t->unk96;
        do {
            temp_v0_2 = (u8 *)((var_a2 * 8) + (s32)frame);
            var_a2 += 1;
            FIELD(temp_v0_2, s32, 0x40) = (s32)(t->pos[0] + (50.0f * FIELD(temp_v0_2, f32, 0x20)));
            FIELD(((u8 *)temp_v0_2 + 0x40), s32, 4) = (s32)(t->pos[2] + (50.0f * FIELD(((u8 *)temp_v0_2 + 0x20), f32, 4)));
        } while (var_a2 < 4);
        temp_v0_3 = func_00595FF0((s32 *)(frame + 0x40), (s32)(t->pos[1] - 50.0f), (s32)(50.0f + t->pos[1]));
        FIELD(temp_v0_3, u8, 0x44) = (u8)t->unkBAC[0];
        FIELD(temp_v0_3, Thing *, 0x40) = t;
        break;
    }
    func_006031B0(t);
}


s32 func_006035C0(Thing *t, DrawObjFull *o, s32 angle, f32 r, u8 n) {
    if (!(func_0060EF30(t) & 0xFF)) {
        return 0;
    }
    return (s32)(s8)F2_func_00611900(t, o, angle, (s32)n, r);
}


s32 func_00603640(Thing *t, DrawObjFull *o, s32 a, f32 r) {
    s32 sp5C[0x10];         /* (what is known: its address is handed on) */
    f32 var_f0;

    f32 var_f20;

    if (a == 0) {
        
                return 0;
    }
    if (o->type == 0) {
        if (o->unkBA0 & 0x400) {
            
                    return 0;
        }
        if (func_00634640(o, 0) != 0) {
            
                    return 0;
        }
        if (o->unkBA0 & 8) {
            
                    return 0;
        }
        if (func_00636F60(o) != 0) {
            
                    return 0;
        }
        if (!(o->unkCE8 & 0xFF000000)) {
            return 0;
        }
        goto block_13;
    }
block_13:
    switch (o->type) {
    default:
        var_f20 = t->unkBD4;
        break;
    case 0:
        var_f0 = func_005794A0(t, (s8)o->kind);
        goto block_18;
        break;
    case 1:
                var_f0 = func_00579870(t, (s8)o->kind);
        block_18:
                var_f20 = var_f0;
        break;
    }
    if (!(r < var_f20)) {
        if (func_006055F0(t, o->unk38, (u32)a) != 0) {
            if ((o->type == 0) && !(var_f20 > 300.0f) && (o->unkBA0 & 0x800)) {
                return 1;
            }
            if (o->type != 0) {
                return func_00549860(t->pos, o->unk38, 0x4FFFF, 0, sp5C) != 1;
            }
            return (func_005797A0(t, (s8)o->kind) & 0xFF) == 0;
        }

        return 0;
    }
    return 0;
}

#endif

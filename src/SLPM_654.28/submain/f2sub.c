#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "message.h"
#include "object.h"
#include "game.h"
#include "camera.h"
#include "enemy.h"
#include "item.h"
#include "jobs.h"
#include "jobtasks.h"
#include "libdma.h"
#include "libgraph.h"
#include "model.h"
#include "npc.h"
#include "ps2mem.h"
#include "system.h"
#include "thing.h"
#include "zombie.h"
#include "cri.h"
#include "cri.h"
#include "cri.h"

char *strcpy(char *d, const char *s);
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern Mat44 *D_0023BD00;
extern Mat44 *D_0023BD10;
extern Mat44 D_002771A0;
extern Mat44 D_0035C880;
extern Mat44 D_0035D310;
extern RoomObjModel D_0039A3D0;
extern Thing *D_0023BCCC;
extern char D_0035BA50[];
extern char D_0035BA70[];
extern char D_0035BA80[];
extern char D_0035BB58[];
extern char D_0035BB78[];
extern char D_0035BB88[];
extern char D_0035BBA0[];
extern f32 D_00239E0C;
extern f32 D_0023BCDC;
extern f32 D_003062C0[4];
extern f32 D_0035C8C0[4];
extern f32 D_0035C8C4;
extern f32 D_0035C8C8;
extern f32 D_0035D154;
extern f32 D_0035D158;
extern f32 D_0035D164;
extern f32 D_0035D168;
extern f32 D_0035D174;
extern f32 D_0035D178;
extern f32 D_0035D2D0;
extern f32 D_0035D2D4;
extern f32 D_0035D2D8;
extern f32 D_0035D2E0;
extern f32 D_0035D2E4;
extern f32 D_0035D2E8;
extern f32 D_0035D2F0;
extern f32 D_0035D2F4;
extern f32 D_0035D2F8;
extern f32 F2_D_00249154;
extern f32 F2_D_002492C0;
extern f32 F2_D_0035B6A0[];
extern f32 F2_D_0035B6B0[];
extern f32 F2_D_0035B6C0[];
extern f32 F2_D_0035B6D0[];
extern f32 F2_D_0035B6E0[];
extern f32 F2_D_0035B700[];
extern f32 F2_D_0035B720[];
extern s16 D_0023BCE0;
extern s16 D_0023BCE4;
extern s16 D_0023BCE8;
extern s16 D_0023BCEC;
extern s16 D_0023BD30;
extern s16 D_003ACBF0;
extern s16 D_003ACCB4[];
extern s16 D_0048BF18[8];
extern s32 D_0023BA8C;
extern s32 D_0023BCC8;
extern s32 D_0023BD18;
extern s32 D_0023BD1C;
extern s32 D_0023BD28;
extern s32 D_0023BD38;
extern s32 D_00281DBC[];
extern s32 D_00281DD8;
extern s32 D_00281DDC;
extern s32 D_00281E00;
extern s32 D_002821A4[];
extern s32 D_003062C4;
extern s32 D_003062C8;
extern s32 D_0034F680[];
extern s32 D_00356850[];
extern s32 D_0035C8CC;
extern s32 D_0035D16C;
extern s32 D_0035D17C;
extern s32 D_003896A0[];
extern s32 F2_D_0024B004;
extern s32 F2_D_0024B044;
extern s32 F2_D_0024B544;
extern s32 F2_D_0035BD00[];
extern s32 F2_D_0035C2D0[];
extern s32 F2_D_0035C8A0[];
extern s32 F2_D_0035DA40[];
extern s8 D_0023BD2C;
extern s8 D_00359350[];
extern s8 D_00359AC0[];
extern s8 D_00470091;
extern s8 F2_D_003AE026[];
extern u16 D_0023BBA0;
extern u16 D_002FAD66;
extern u16 D_002FAD68;
extern u16 D_002FAF80;
extern u16 D_002FBCA8;
extern u16 D_002FC4D8;
extern u16 D_003062CC;
extern u16 D_0048AEAA[];
extern u16 D_0048B5B0[];
extern u16 D_0048BDE0[];
extern u16 D_0048BE02[];
extern u16 F2_D_0030C2B4;
extern u16 F2_D_0035A080[][6];
extern u16 F2_D_0038AE28;
extern u16 F2_D_00490210[][6];
extern u16 F2_D_00491190[][8];
extern u32 D_0023BCC4;
extern u32 D_0023BCD4;
extern u32 D_0023BCF0;
extern u32 D_0023BCF4;
extern u32 D_0023BCF8;
extern u32 D_0023BD24;
extern u32 D_0023BE14;
extern u32 D_00281DF0[];
extern u32 D_00389698[];
extern u32 D_0048ACD0[];
extern u32 D_0048AD90[];
extern u32 D_0048ADD0[];
extern u32 F2_D_00490F24[];
extern u8 *D_0023BC70;
extern u8 *D_00360104[];
extern u8 D_0023BB28;
extern u8 D_0023BCC0;
extern u8 D_0023BCD8;
extern u8 D_002F88B6[];
extern u8 D_002FAD60[0x7000];
extern u8 D_002FAD64;
extern u8 D_002FAD65;
extern u8 D_002FAD6A;
extern u8 D_002FAD6B;
extern u8 D_002FAD6C[];
extern u8 D_002FAE2C[];
extern u8 D_002FAEEC[];
extern u8 D_002FAF2C[];
extern u8 D_002FAF6C[];
extern u8 D_002FAF7C;
extern u8 D_002FAF7D;
extern u8 D_002FAF7E;
extern u8 D_002FAF85[];
extern u8 D_002FB005[];
extern u8 D_002FBCAA[];
extern u8 D_002FBCCA[];
extern u8 D_002FC3DC[];
extern u8 D_002FC4C4[];
extern u8 D_002FD060[];
extern u8 D_002FE860[];
extern u8 D_002FF160[];
extern u8 D_00301160[];
extern u8 D_00301260[];
extern u8 D_003012A8[];
extern u8 D_00301D60[];
extern u8 D_003040D4[];
extern u8 D_00306647;
extern u8 D_003209B0[];
extern u8 D_003559A0[];
extern u8 D_00355A40[][0x14];
extern u8 D_00359AF0[];
extern u8 D_00359AF4[];
extern u8 D_0035BC00[];
extern u8 D_0035BC38[];
extern u8 D_0035C8D0[];
extern u8 D_0035C8D4[];
extern u8 D_0035C8D8[];
extern u8 D_0035C8DC[];
extern u8 D_0035D150[];
extern u8 D_0035D160[];
extern u8 D_0035D170[];
extern u8 D_0035D3F0[0x40];
extern u8 D_0035D430[];
extern u8 D_00389650[];
extern u8 D_00389696[];
extern u8 D_003896A4[];
extern u8 D_00395720[][0x3C];
extern u8 D_0048AE10[];
extern u8 D_0048AEA2[];
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u8 D_0048AEA9[];
extern u8 D_0048AF30[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BF00[];
extern u8 D_0048BF28[];
extern u8 D_0048BF38[];
extern u8 D_004BEEF0[][0x4C];
extern u8 D_005A04C0[];
extern u8 F2_D_002493F8[];
extern u8 F2_D_00308075;
extern u8 F2_D_00308095;
extern u8 F2_D_0030A854[];
extern u8 F2_D_0030AE54[];
extern u8 F2_D_0030B254[];
extern u8 F2_D_0030B554[];
extern u8 F2_D_0030B7A8[];
extern u8 F2_D_0030C2A8[];
extern u8 F2_D_0030C2AC[];
extern u8 F2_D_0030C638[];
extern u8 F2_D_00311B10[];
extern u8 F2_D_00353200[];
extern u8 F2_D_00359CD0[];
extern u8 F2_D_0035DAE0[];
extern u8 F2_D_0035DB00[];
extern u8 F2_D_0035DB01[];
extern u8 F2_D_0035DB30[];
extern u8 F2_D_0035F820[];
extern u8 F2_D_0035F840[];
extern u8 F2_D_0035F850[];
extern u8 F2_D_0035F860[];
extern u8 F2_D_0035F878[];
extern u8 F2_D_0035F8C8[];
extern u8 F2_D_0035F8E0[];
extern u8 F2_D_0035F938[];

extern u8 F2_D_0038AE25[];
extern u8 F2_D_0038AE26[];
extern u8 F2_D_0038AE27[];
extern u8 F2_D_003AE027[];
extern u8 F2_D_0047CE30[];
extern u8 F2_D_0047DF30[];
extern u8 F2_D_0049010C[];
extern u8 F2_D_00491188[];
extern u8 F2_D_00866EC0[];
extern void *D_0028217C[];
f32 F2_func_00350DC0(s32 arg0, s32 arg1);
f32 func_001917C0(const f32 *a, const f32 *b);
f32 func_00191950(u32 a);
f32 func_00191BD0(f32 x);
f32 func_00341850(f32 x);
f32 func_00636540(DrawObjFull *o);
s16 F2_func_00345610(u8 *arg0, s32 arg1);
s16 func_00342450(s16 id);
s16 func_005C1240(DrawObjFull *o);
s32 F2_func_00344340(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, u8 *arg4);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_0034FDF0(s32 arg0);
s32 F2_func_003501F0(s32 arg0);
s32 F2_func_00351260(u8 *arg0, s32 arg1);
s32 F2_func_00596B10(void *arg0, s32 arg1, s32 arg2);
s32 F2_func_007D4ED0();
s32 F2_func_007D6B80();
s32 func_0018BC50(u32 n, s32 unused);
s32 func_0018C9A0(u32 entry, DmaQueue *q);
s32 func_0018D0E0(void);
s32 func_001937B0(u32 *pkt);
s32 func_001943E0(void *arg0);
s32 func_00194610(void *arg0);
s32 func_00194CC0(void *arg0);
s32 func_00194F90(void *arg0);
s32 func_001952C0(void *arg0);
s32 func_001966F0(u8 cmd);
s32 func_00197330(s32 flags, s32 ctx);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_0019E4B0(void);
s32 func_001AA5C0(const char *name);
s32 func_001ACDD0(s32 n, const char *name);
s32 func_001AD190(s32 n);
s32 func_001AF500(void);
s32 func_001B1460(void *fn, void *arg, f32 *pos);
s32 func_001B6980(s32 a);
s32 func_001D04D0(s32 id);
s32 func_003418C0(s8 *name);
s32 func_00347830(DrawObjFull *o);
s32 func_00347BB0(DrawObjFull *o);
s32 func_00347D60(Vec3 *v);
s32 func_0034BAC0(void);
s32 func_0034D4C0(s32 arg0);
s32 func_008264C0(s32 a, s32 b);
s32 sprintf(char *s, const char *f, ...);
s32 strcmp(const char *a, const char *b);
s32 F2_func_00350660(s32 arg0);
s8 func_00583D60(s16 id);
u32 func_0019BF60(u32 size);
u8 F2_func_001B0420(void);
u8 func_0034D0C0(DrawObjFull *o);
u8 func_00634640(DrawObjFull *p, s32 a);
void *func_0034B950(void);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001C28B0(s32 arg0);
void F2_func_0034C200(void);
void F2_func_0034CFD0(s32 arg0, s32 arg1);
void F2_func_0034D0F0(s32 arg0, s32 arg1);
void F2_func_0034DBC0(s32 arg0);
void F2_func_0034DC50(s32 arg0);
void F2_func_0034E2F0(void);
void F2_func_0034E300(void);
void F2_func_0034E310(void);
void F2_func_0034F0B0(s32 arg0);
void F2_func_00350920(s32 arg0, u8 *arg1);
void F2_func_00351000(void);
void F2_func_003512D0(s32 arg0);
void F2_func_00351B60(u8 *arg0);
void F2_func_00351EF0(void);
void F2_func_005A39E0(void *arg0);
void F2_func_0065B660(void *arg0);
void F2_func_0068FD80(void *arg0);
void F2_func_006BACD0(void *s);
void F2_func_00709FE0(Thing *t);
void F2_func_007D4EF0(u32 score);
void F2_func_007D4F10(s32 time);
void F2_func_007E97D0(DrawObjFull *obj, s32 mode);
void func_001287F0(void);
void func_0017E8F8(void *out, void *a, void *b);
void func_0017E9D8(void *out, void *v);
void func_0017F878(void *m, void *light, f32 a, f32 b, f32 c, s32 mode);
void func_0018F7C0(f32 *m);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_00190210(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_00190CD0(f32 *a, const f32 *b);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00190ED0(f32 *dst, const f32 *src);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191750(f32 *v);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
void func_0019C020(u32 addr);
void func_001A8BA0(void);
void func_001AAA60(void);
void func_001AD510(void);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001AE290(void);
void func_001AE430(s32 a, s32 b);
void func_001AE480(s32 n);
void func_001AE8E0(s32 i);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001B17C0(void);
void func_001B2590(void *obj);
void func_001B3920(void);
void func_001B9140(s32 frames);
void func_001B9CC0(void);
void func_001BAB90(void);
void func_001CF5A0(void *arg0);
void func_00340040(void);
void func_00340390(s32 arg0, s32 arg1, s32 arg2, f32 *arg3);
void func_00340410(f32 *out, f32 *a, f32 *b);

void func_003419D0(void);
void func_003419E0(u8 *arg0);
void func_00341AB0(void);
void func_00341AF0(void);
void func_00341B20(void);
void func_00341B80(void);
void func_00341EB0(void *obj);
void func_003421D0(void *obj);
void func_003424B0(void *obj);
void func_003435F0(void *arg0, s32 arg1, void *arg2, s32 (*arg3)(void *, s32), u32 arg4);
void func_00343E10(s8 *held, void *anim, void *obj);
void func_00344190(void *cb);
void func_003445C0(void *obj);
void func_00344A40(void);
void func_00344B00(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
void func_00344FF0(void);
void func_00345020(void *obj);
void func_00345170(void *obj);
void func_00345210(void *obj);
void func_00345390(void);
void func_00345480(void);
void func_00345740(void);
void func_00345960(u8 *arg0, u8 *arg1, s32 arg2, u8 *arg3, s32 arg4);
void func_00345B80(u8 *arg0, s32 arg1);
void func_00345E50(void *o);
void func_00346810(void);
void func_00346990(void);
void func_00346B30(void *p);

void func_00346DE0(void *from, void *to, s16 *ang);
void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out);
void func_003475C0(DrawObjFull *o);
void func_003478E0(void);
void func_003478F0(void);
void func_003479A0(void);
void func_003479E0(void);
void func_00348680(void);
void func_00348880(u16 a);
void func_00348DB0(s32 w, s32 h);
void func_00348E60(void);
void func_00349070(u32 *p, u32 src, s32 w, s32 h);
void func_003493B0(void);
void func_00349530(u32 frame, s32 w, s32 h, s32 justDraw);
void func_003498B0(s16 w, s16 h);
void func_00349D00(s32 arg0);
void func_00349E20(void);
void func_0034A320(void);
void func_0034A480(s32 second);
void func_0034A600(void);
void func_0034A6F0(void);
void func_0034A7E0(void);
void func_0034A970(void);
void func_0034AB10(void);
void func_0034B100(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0034B8D0(void);
void func_0034D120(u8 who, u8 *p);
void func_0034D3C0(s32 arg0, u8 *arg1);
void func_0034E1C0(void);
void func_0034E9E0(void);
void func_0034EBC0(void);
void func_0034F050(void);
void func_00543860(void);
void func_00552030(void);
void func_0055F470(Thing *t);
void func_00560B60(void);
void func_005A5BA0(DrawObjFull *o);
void func_005A6720(DrawObjFull *o);
void func_00620740(void);
void func_006313A0(DrawObjFull *o, u8 item, s32 bone);
void func_00635390(DrawObjFull *o, u8 slot);
void func_00650000(void *buf, s8 load);
void func_00651720(void);
void func_00663350(Thing *t);
void func_00663DC0(Thing *t);
void func_0067F290(s32 mode);
void func_00680590(DrawObjFull *o);
void func_00680EF0(f32 *p, s32 group);
void func_00681440(void);
void func_00688010(void);
void func_006AB010(void *s);
void func_00826420(s32 a, s32 b, s32 c);

void func_00340390(s32 arg0, s32 arg1, s32 arg2, f32 *arg3) {
    f32 temp_f20;

    f32 temp_f21;

    temp_f21 = func_00191950(arg0 & 0xFFFF);
    temp_f20 = func_00191950(arg1 & 0xFFFF);
    func_00190210(temp_f21, temp_f20, func_00191950(arg2 & 0xFFFF), arg3);
}


void func_003419E0(u8 *arg0) {
    func_001CF5A0(arg0);
}


s16 F2_func_00345610(u8 *arg0, s32 arg1) {
    s16 temp_v0;
    s32 temp_a1;
    s32 temp_a4;
    s32 temp_v0_2;
    s32 var_a2;
    s32 var_a4;
    s32 var_v1;
    u8 *var_a3;

    u8 *var_a4_2;

    var_a4 = 0;
loop_9:
    temp_a1 = var_a4 * 4;
    if (var_a4 >= D_003ACBF0) {
        return -1;
    }
    if ((s16)arg1 == FIELD(((u8 *)&D_0039A3D0 + temp_a1), s16, 0x128E4)) {
        var_v1 = 0;
        FIELD(arg0, s16, 0x242) = (s16)FIELD((F2_D_003AE026 + temp_a1), s8, 0);
loop_6:
        temp_v0 = FIELD(arg0, s16, 0x242);
        if (var_v1 < D_0039A3D0.count[temp_v0]) {
            temp_a4 = var_v1 << 6;
            FIELD(((u8 *)(u8 *)arg0 + var_v1), s8, 0x30) = 1;
            var_a2 = 8;
            var_a3 = (u8 *)(u8 *)arg0 + temp_a4 + 0x40;
            var_a4_2 = temp_a4 + ((u8 *)&D_0039A3D0 + (FIELD(arg0, s16, 0x242) * 0x180)) + 0x820;
            do {
                var_a2 -= 1;
                temp_v0_2 = FIELD(var_a4_2, s32, 4);
                FIELD(var_a3, s32, 0) = (s32)FIELD(var_a4_2, s32, 0);
                var_a4_2 = (u8 *)((u8 *)var_a4_2 + 8);
                FIELD(var_a3, s32, 4) = temp_v0_2;
                var_a3 = (u8 *)((u8 *)var_a3 + 8);
            } while (var_a2 > 0);
            var_v1 += 1;
            goto loop_6;
        }
        return temp_v0;
    }
    var_a4 += 1;
    goto loop_9;
}


void func_00345B80(u8 *arg0, s32 arg1) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */
    s32 temp_v0;

    u8 temp_a0;

    temp_v0 = FIELD(arg0, u8, 0) & 0x20;
    func_001AE480(((temp_v0 < 0) ? (s32)(temp_v0 + 0x1F) >> 5 : temp_v0 >> 5));
    if (FIELD(arg0, u8, 1) != 0) {
        func_001AE430(4, 1);
    } else {
        func_001AE430(4, 5);
    }
    temp_a0 = FIELD(arg0, u8, 0);
    if (temp_a0 & 4) {
        func_003419E0(arg0);
        func_001952C0((u8 *)(u8 *)arg0 + 8);
        return;
    }
    switch ((temp_a0 & 3)) {
    case 0:
        func_001943E0((u8 *)(u8 *)arg0 + 8);
        break;
    case 1:
        func_00194CC0((u8 *)(u8 *)arg0 + 8);
        break;
    case 2:
        sp3C[0] = func_001D04D0(arg1);
        if (sp3C[0] != 0) {
            func_0019CD60(1, sp3C);
            func_001AE9C0(4, (u32)sp3C[0]);
            func_00194610((u8 *)(u8 *)arg0 + 8);
        }
        break;
    case 3:
        sp3C[0] = func_001D04D0(arg1);
        if (sp3C[0] != 0) {
            func_0019CD60(1, sp3C);
            func_001AE9C0(4, (u32)sp3C[0]);
            if (FIELD(arg0, u8, 0) & 0x10) {
                func_001952C0((u8 *)(u8 *)arg0 + 8);
                return;
            }
            func_00194F90((u8 *)(u8 *)arg0 + 8);
        }
        break;
    }
}


void func_00345E50(void *o) {
    u8 frame[0x1E0];
    Vec3 v4;
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f3;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f4;
    f32 var_f5;
    f32 var_f5_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_s3;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_s4_2;
    u8 *var_s5;
    u8 temp_v0;
    u8 temp_v1;
    u8 *temp_a5;

    u8 *temp_s4;

    var_s5 = (frame + 0xC0);
    temp_a5 = FIELD(o, u8 *, 0x18);
    temp_s4 = (u8 *)(FIELD(temp_a5, s32, 0x1F8) + (FIELD(temp_a5, u8, 0x30) << 5));
    FIELD(frame, s16, 0xC2) = (s16)FIELD(temp_s4, s32, 0);
    FIELD(frame, f32, 0xC4) = FIELD(temp_a5, f32, 0x40);
    temp_v0 = FIELD(temp_a5, s32, 0x200) & 0x1F;
    FIELD(frame, u8, 0xC0) = temp_v0;
    FIELD(frame, u8, 0xC0) = temp_v0 | 0x20;
    var_s2 = 1;
    if (FIELD(temp_a5, s32, 0x200) & 0x400) {
        FIELD(var_s5, s8, 1) = 1;
    } else {
        FIELD(var_s5, s8, 1) = 0;
    }
    temp_v1 = FIELD(var_s5, u8, 0);
    if (!(temp_v1 & 1)) {
        var_f1 = 1.0f;
    } else {
        var_f1 = -1.0f;
    }
    temp_a0 = FIELD(temp_a5, s32, 0x200);
    if (temp_a0 & 0x100) {
        var_f0 = FIELD(temp_a5, f32, 0xB8);
        var_f5 = FIELD(temp_a5, f32, 0xB4);
    } else {
        var_f5 = 1.0f;
        var_f0 = 1.0f;
    }
    temp_a1 = FIELD(temp_s4, s32, 0x1C);
    temp_a2 = temp_a1 & 3;
    switch (temp_a2) {
    default:
        var_v0 = temp_a1 & 0x10;
        if (temp_a2 == 0) {
block_15:
            if (var_v0 != 0) {
                temp_f3 = FIELD(temp_a5, f32, 0x1E4);
                var_f2 = temp_f3 - ((f32)FIELD(temp_s4, s32, 4) * var_f5);
                v3.x = temp_f3;
block_22:
                v4.x = var_f2;
            } else {
                v4.x = FIELD(temp_a5, f32, 0x1E4);
                v3.x = v4.x + ((f32)FIELD(temp_s4, s32, 4) * var_f5);
            }
        }
        break;
    case 1:
        var_v0 = temp_a1 & 0x10;
        goto block_15;
    case 2:
        temp_f4 = (f32)FIELD(temp_s4, s32, 4) * var_f5;
        v4.x = FIELD(temp_a5, f32, 0x1E4) - (temp_f4 / 2.0f);
        v3.x = v4.x + temp_f4;
        break;
    case 3:
        if (temp_a1 & 0x10) {
            v4.x = FIELD(temp_a5, f32, 0x1E4);
            v3.x = v4.x + ((f32)FIELD(temp_s4, s32, 4) * var_f5);
        } else {
            temp_f3_3 = FIELD(temp_a5, f32, 0x1E4);
            var_f2 = temp_f3_3 - ((f32)FIELD(temp_s4, s32, 4) * var_f5);
            v3.x = temp_f3_3;
            goto block_22;
        }
        break;
    }
    temp_a2_2 = (s32)(temp_a1 & 0xC) >> 2;
    switch (temp_a2_2) {
    default:
        var_v0_2 = temp_a1 & 0x20;
        if (temp_a2_2 == 0) {
block_29:
            if (var_v0_2 != 0) {
                temp_f4_2 = FIELD(temp_a5, f32, 0x1E8);
                var_f0_2 = temp_f4_2 + (var_f1 * (-1.0f * ((f32)FIELD(temp_s4, s32, 8) * var_f0)));
                v3.y = temp_f4_2;
block_36:
                v4.y = var_f0_2;
            } else {
                v4.y = FIELD(temp_a5, f32, 0x1E8);
                v3.y = v4.y + (var_f1 * ((f32)FIELD(temp_s4, s32, 8) * var_f0));
            }
        }
        break;
    case 1:
        var_v0_2 = temp_a1 & 0x20;
        goto block_29;
    case 2:
        temp_f5 = (f32)FIELD(temp_s4, s32, 8) * var_f0;
        v4.y = FIELD(temp_a5, f32, 0x1E8) + (var_f1 * (-1.0f * (temp_f5 / 2.0f)));
        v3.y = v4.y + (var_f1 * temp_f5);
        break;
    case 3:
        if (temp_a1 & 0x20) {
            v4.y = FIELD(temp_a5, f32, 0x1E8);
            v3.y = v4.y + (var_f1 * ((f32)FIELD(temp_s4, s32, 8) * var_f0));
        } else {
            temp_f4_3 = FIELD(temp_a5, f32, 0x1E8);
            var_f0_2 = temp_f4_3 + (var_f1 * (-1.0f * ((f32)FIELD(temp_s4, s32, 8) * var_f0)));
            v3.y = temp_f4_3;
            goto block_36;
        }
        break;
    }
    v3.z = FIELD(temp_a5, f32, 0x1EC);
    v4.z = v3.z;
    if (temp_a0 & 0x40) {
        var_f4 = FIELD(temp_a5, f32, 0x20C);
        var_f3 = FIELD(temp_a5, f32, 0x210);
        var_f5_2 = FIELD(temp_a5, f32, 0x208);
    } else {
        var_f5_2 = 1.0f;
        var_f4 = 1.0f;
        var_f3 = 1.0f;
    }
    if (temp_a0 & 0x80) {
        var_f2_2 = FIELD(temp_a5, f32, 0x214);
    } else {
        var_f2_2 = 1.0f;
    }
    temp_f1 = 255.0f * var_f2_2;
    if (!(temp_f1 >= 2.1474836e9f)) {
        var_a2 = (s32)temp_f1;
    } else {
        var_a2 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
    }
    temp_f1_2 = 255.0f * var_f5_2;
    if (!(temp_f1_2 >= 2.1474836e9f)) {
        var_a3 = (s32)temp_f1_2;
    } else {
        var_a3 = (s32)(temp_f1_2 - 2.1474836e9f) | 0x80000000;
    }
    temp_f1_3 = 255.0f * var_f4;
    if (!(temp_f1_3 >= 2.1474836e9f)) {
        var_a3_2 = (s32)temp_f1_3;
    } else {
        var_a3_2 = (s32)(temp_f1_3 - 2.1474836e9f) | 0x80000000;
    }
    temp_f1_4 = 255.0f * var_f3;
    if (!(temp_f1_4 >= 2.1474836e9f)) {
        var_a3_3 = (s32)temp_f1_4;
    } else {
        var_a3_3 = (s32)(temp_f1_4 - 2.1474836e9f) | 0x80000000;
    }
    temp_v1_2 = temp_v1 & 3;
    temp_s3 = (var_a2 << 0x18) | (var_a3_3 | ((var_a3 << 0x10) | (var_a3_2 << 8)));
    switch (temp_v1_2) {
    case 0:
        temp_s1 = var_s5 + 8;
        FIELD(var_s5, f32, 8) = func_00341850(v4.x);
        FIELD(temp_s1, f32, 4) = func_00341850(v4.y);
        FIELD(temp_s1, f32, 8) = (f32)v4.z;
        FIELD(temp_s1, s32, 0xC) = 0x3F800000;
        FIELD(temp_s1, f32, 0x10) = func_00341850(v3.x);
        FIELD(temp_s1, f32, 0x14) = func_00341850(v3.y);
        FIELD(temp_s1, f32, 0x18) = (f32)v3.z;
        FIELD(temp_s1, s32, 0x1C) = 0x3F800000;
        FIELD(temp_s1, s32, 0x20) = temp_s3;
        break;
    case 1:
        FIELD(var_s5, f32, 8) = (f32)FIELD(&v4.x, f32, 0);
        FIELD(var_s5, f32, 0xC) = (f32)FIELD(&v4.x, f32, 4);
        FIELD(var_s5, f32, 0x10) = (f32)FIELD(&v4.x, f32, 8);
        FIELD(var_s5, f32, 0x14) = (f32)FIELD(&v3.x, f32, 0);
        FIELD(var_s5, f32, 0x18) = (f32)FIELD(&v3.x, f32, 4);
        FIELD(var_s5, f32, 0x1C) = (f32)FIELD(&v3.x, f32, 8);
        FIELD(var_s5, s32, 0x20) = temp_s3;
        break;
    case 2:
        temp_s1_2 = var_s5 + 8;
        FIELD(var_s5, f32, 8) = func_00341850(v4.x);
        FIELD(temp_s1_2, f32, 4) = func_00341850(v4.y);
        FIELD(temp_s1_2, f32, 8) = (f32)v4.z;
        FIELD(temp_s1_2, s32, 0xC) = 0x3F800000;
        FIELD(temp_s1_2, f32, 0x10) = func_00341850(v3.x);
        FIELD(temp_s1_2, f32, 0x14) = func_00341850(v3.y);
        FIELD(temp_s1_2, f32, 0x18) = (f32)v3.z;
        FIELD(temp_s1_2, s32, 0x1C) = 0x3F800000;
        FIELD(temp_s1_2, s32, 0x20) = temp_s3;
        temp_v1_3 = FIELD(temp_s4, s32, 0x1C);
        if (temp_v1_3 & 0x10) {
            var_f2_3 = FIELD(temp_s4, f32, 0xC);
            var_f3_2 = FIELD(temp_s4, f32, 0x14);
        } else {
            var_f3_2 = FIELD(temp_s4, f32, 0xC);
            var_f2_3 = FIELD(temp_s4, f32, 0x14);
        }
        if (temp_v1_3 & 0x20) {
            var_f0_3 = FIELD(temp_s4, f32, 0x10);
            var_f1_2 = FIELD(temp_s4, f32, 0x18);
        } else {
            var_f1_2 = FIELD(temp_s4, f32, 0x10);
            var_f0_3 = FIELD(temp_s4, f32, 0x18);
        }
        FIELD(temp_s1_2, f32, 0x24) = var_f3_2;
        FIELD(temp_s1_2, f32, 0x28) = var_f1_2;
        FIELD(temp_s1_2, f32, 0x2C) = var_f2_3;
        FIELD(temp_s1_2, f32, 0x30) = var_f0_3;
        break;
    case 3:
        if (temp_a1 & 0x10) {
            var_f22 = FIELD(temp_s4, f32, 0xC);
            var_f23 = FIELD(temp_s4, f32, 0x14);
        } else {
            var_f23 = FIELD(temp_s4, f32, 0xC);
            var_f22 = FIELD(temp_s4, f32, 0x14);
        }
        if (temp_a1 & 0x20) {
            var_f20 = FIELD(temp_s4, f32, 0x10);
            var_f21 = FIELD(temp_s4, f32, 0x18);
        } else {
            var_f21 = FIELD(temp_s4, f32, 0x10);
            var_f20 = FIELD(temp_s4, f32, 0x18);
        }
        if (temp_a0 & 0x200) {
            temp_f1_5 = FIELD(temp_a5, f32, 0x218);
            temp_f0_2 = FIELD(temp_a5, f32, 0x21C);
            var_f23 += temp_f1_5;
            var_f22 += temp_f1_5;
            var_f21 += temp_f0_2;
            var_f20 += temp_f0_2;
        }
        var_v1 = 0;
        if ((temp_a0 & 0x800) && !(temp_a0 & 0x10)) {
            var_v1 = 1;
            FIELD(temp_a5, s32, 0x200) = (s32)(FIELD(temp_a5, s32, 0x200) | 0x10);
            FIELD(temp_a5, s16, 0x94) = 0;
            FIELD(temp_a5, s16, 0x92) = 0;
            FIELD(temp_a5, s16, 0x90) = 0;
        }
        if ((FIELD(temp_a5, s32, 0x200) & 0x10) || (var_v1 != 0)) {
            temp_s4_2 = var_s5 + 8;
            v2.x = FIELD(temp_a5, f32, 0x1E4);
            v2.y = FIELD(temp_a5, f32, 0x1E8);
            v2.z = FIELD(temp_a5, f32, 0x1EC);
            FIELD((frame + 0x90), s64, 0) = FIELD(&v4.x, s64, 0);
            FIELD((frame + 0x90), f32, 8) = (f32)FIELD(&v4.x, f32, 8);
            FIELD((frame + 0x9C), f32, 0) = (f32)FIELD(&v3.x, f32, 0);
            FIELD((frame + 0x9C), f32, 4) = (f32)FIELD(&v3.x, f32, 4);
            FIELD((frame + 0x9C), f32, 8) = (f32)FIELD(&v3.x, f32, 8);
            FIELD(frame, f32, 0xA0) = v4.y;
            FIELD((frame + 0xA8), f32, 0) = (f32)FIELD(&v4.x, f32, 0);
            FIELD((frame + 0xA8), f32, 4) = (f32)FIELD(&v4.x, f32, 4);
            FIELD((frame + 0xA8), f32, 8) = (f32)FIELD(&v4.x, f32, 8);
            FIELD(frame, f32, 0xAC) = v3.y;
            FIELD((frame + 0xB4), f32, 0) = (f32)FIELD(&v3.x, f32, 0);
            FIELD((frame + 0xB4), f32, 4) = (f32)FIELD(&v3.x, f32, 4);
            FIELD((frame + 0xB4), f32, 8) = (f32)FIELD(&v3.x, f32, 8);
            v.x = (f32)FIELD(temp_a5, s16, 0x90);
            v.y = (f32)FIELD(temp_a5, s16, 0x92);
            v.z = (f32)FIELD(temp_a5, s16, 0x94);
            func_00345960((frame + 0x90), (u8 *)&v2.x, 4, (u8 *)&v.x, FIELD(temp_a5, s32, 0x200) & 0x800);
            FIELD(var_s5, f32, 8) = FIELD((frame + 0x90), f32, 0);
            FIELD(temp_s4_2, f32, 4) = (f32)FIELD((frame + 0x90), f32, 4);
            FIELD(temp_s4_2, f32, 8) = (f32)FIELD((frame + 0x90), f32, 8);
            FIELD(temp_s4_2, f32, 0xC) = (f32)FIELD((frame + 0x9C), f32, 0);
            FIELD(temp_s4_2, f32, 0x10) = (f32)FIELD((frame + 0x9C), f32, 4);
            FIELD(temp_s4_2, f32, 0x14) = (f32)FIELD((frame + 0x9C), f32, 8);
            FIELD(temp_s4_2, f32, 0x18) = (f32)FIELD((frame + 0xA8), f32, 0);
            FIELD(temp_s4_2, f32, 0x1C) = (f32)FIELD((frame + 0xA8), f32, 4);
            FIELD(temp_s4_2, f32, 0x20) = (f32)FIELD((frame + 0xA8), f32, 8);
            FIELD(temp_s4_2, s32, 0x2C) = temp_s3;
            FIELD(temp_s4_2, s32, 0x28) = temp_s3;
            FIELD(temp_s4_2, s32, 0x24) = temp_s3;
            FIELD(temp_s4_2, f32, 0x30) = var_f23;
            FIELD(temp_s4_2, f32, 0x34) = var_f21;
            FIELD(temp_s4_2, f32, 0x38) = var_f22;
            FIELD(temp_s4_2, f32, 0x3C) = var_f21;
            FIELD(temp_s4_2, f32, 0x40) = var_f23;
            FIELD(temp_s4_2, f32, 0x44) = var_f20;
            memcpy(var_s5 + 0x50, var_s5, 0x50);
            var_s5 += 0x50;
            var_s2 = 2;
            FIELD(var_s5, f32, 8) = (f32)FIELD((frame + 0x9C), f32, 0);
            FIELD(var_s5, f32, 0xC) = (f32)FIELD((frame + 0x9C), f32, 4);
            FIELD(var_s5, f32, 0x10) = (f32)FIELD((frame + 0x9C), f32, 8);
            FIELD(var_s5, f32, 0x14) = (f32)FIELD((frame + 0xA8), f32, 0);
            FIELD(var_s5, f32, 0x18) = (f32)FIELD((frame + 0xA8), f32, 4);
            FIELD(var_s5, f32, 0x1C) = (f32)FIELD((frame + 0xA8), f32, 8);
            FIELD(var_s5, f32, 0x20) = (f32)FIELD((frame + 0xB4), f32, 0);
            FIELD(var_s5, f32, 0x24) = (f32)FIELD((frame + 0xB4), f32, 4);
            FIELD(var_s5, f32, 0x28) = (f32)FIELD((frame + 0xB4), f32, 8);
            FIELD(var_s5, f32, 0x38) = var_f22;
            FIELD(var_s5, f32, 0x3C) = var_f21;
            FIELD(var_s5, f32, 0x40) = var_f23;
            FIELD(var_s5, f32, 0x44) = var_f20;
            FIELD(var_s5, f32, 0x48) = var_f22;
            FIELD(var_s5, f32, 0x4C) = var_f20;
        } else {
            FIELD(var_s5, f32, 8) = (f32)FIELD(&v4.x, f32, 0);
            FIELD(var_s5, f32, 0xC) = (f32)FIELD(&v4.x, f32, 4);
            FIELD(var_s5, f32, 0x10) = (f32)FIELD(&v4.x, f32, 8);
            FIELD(var_s5, f32, 0x14) = (f32)FIELD(&v3.x, f32, 0);
            FIELD(var_s5, f32, 0x18) = (f32)FIELD(&v3.x, f32, 4);
            FIELD(var_s5, f32, 0x1C) = (f32)FIELD(&v3.x, f32, 8);
            FIELD(var_s5, s32, 0x20) = temp_s3;
            FIELD(var_s5, f32, 0x24) = var_f23;
            FIELD(var_s5, f32, 0x28) = var_f21;
            FIELD(var_s5, f32, 0x2C) = var_f22;
            FIELD(var_s5, f32, 0x30) = var_f20;
        }
        break;
    }
    func_0018F7C0((f32 *)(frame + 0x160));
    func_001AE9C0(0x1A, (u32) (frame + 0x160));
    var_s0 = 0;
    while (var_s0 < var_s2) {
        func_00345B80((u8 *)((var_s0 * 0x50) + (s32)frame + 0xC0), (s32)FIELD(var_s5, u16, 2));
        var_s0 += 1;
    }
    func_001AE430(4, 5);
    func_001AE480(1);
}


void F2_func_0034C200(void) {
    func_0018D0E0();
    func_001B9140(1);
    func_0019E4B0();
}


void F2_func_0034D0F0(s32 arg0, s32 arg1) {
    u8 frame[0x30];
    s32 temp_a2;
    s32 var_a5;
    s32 var_a5_2;
    s32 var_a6;
    u8 *temp_a2_2;
    u8 *temp_a3;
    u8 *temp_a4;

    u8 *temp_v1;

    var_a5 = 0;
    var_a6 = arg0 + 1;
    while (var_a6 < arg1) {
        temp_a4 = (u8 *)&D_0048BF60 + (var_a6 * 3);
        temp_a3 = (u8 *)((var_a5 * 3) + (s32)frame);
        var_a6 += 1;
        var_a5 += 1;
        FIELD(temp_a3, u8, 0) = (u8)FIELD(temp_a4, u8, 0x66);
        FIELD(temp_a3, u8, 1) = (u8)FIELD(temp_a4, u8, 0x67);
        FIELD(temp_a3, u8, 2) = (u8)FIELD(temp_a4, u8, 0x68);
    }
    var_a5_2 = 0;
    D_0048BF60.msgs[1][0] = 0x16;
    D_0048BF60.msgs[1][2] = FIELD((&D_0048BF60.msgs[0][2] + (arg0 * 3)), u8, 0);
    D_0048BF60.msgs[2][1] = 1;
    D_0048BF60.msgs[0][0] = 0x1E;
    D_0048BF60.msgs[2][0] = 0x1E;
    D_0048BF60.msgs[0][1] = 0;
    D_0048BF60.msgs[0][2] = 0;
    D_0048BF60.msgs[1][1] = 0;
    D_0048BF60.msgs[2][2] = 0;
    while (var_a5_2 < (var_a5 + 1)) {
        temp_a2 = var_a5_2 * 3;
        temp_v1 = (u8 *)(temp_a2 + (s32)frame);
        var_a5_2 += 1;
        temp_a2_2 = (u8 *)&D_0048BF60 + temp_a2;
        D_0048BF60.msgs[3][temp_a2] = FIELD(temp_v1, u8, 0);
        FIELD(temp_a2_2, u8, 0x70) = (u8)FIELD(temp_v1, u8, 1);
        FIELD(temp_a2_2, u8, 0x71) = (u8)FIELD(temp_v1, u8, 2);
    }
    F2_D_0024B044 = 0;
    D_0048BF60.unk3B = 3;
}


void func_0034A320(void) {
    u8 **temp_a0;

    temp_a0 = (u8 **)FIELD(D_0023BC70, void **, 0);
    if (temp_a0 != NULL) {
        ((s32 (*)())FIELD(*temp_a0, s32, 0x28))(temp_a0, 1);
    }
    func_001AD510();
    func_001A8BA0();
    func_001287F0();
    func_001AAA60();
    func_0018D0E0();
}


void F2_func_0034DBC0(s32 arg0) {
    u8 frame[0x130];
    s32 var_s0;

    var_s0 = arg0;
    if (F2_D_0024B044 != 0) {
        var_s0 = 8;
    }
    if (var_s0 == 8) {
        strcpy((char *)(frame + 0x20), (const char *)F2_D_0035F820);
    } else {
        FIELD(frame, s8, 0x128) = var_s0 + 0x61;
        FIELD(frame, s8, 0x129) = 0;
        sprintf((char *)(frame + 0x20), (const char *)F2_D_0035F840, F2_D_0035F850, (frame + 0x128));
    }
    func_001ADA60(0, 0, (s32) (frame + 0x20), 0);
    F2_func_001C28B0(var_s0);
}


void F2_func_0034DC50(s32 arg0) {
    if (arg0 == 9) {
        F2_D_0024B044 = 1;
    } else {
        F2_D_0024B044 = 0;
    }
    if (arg0 != 0) {
        F2_func_0034DBC0(arg0 - 1);
    }
    func_0034A480(arg0);
}


void F2_func_0034E2F0(void) {
}


void F2_func_0034E300(void) {
}


void F2_func_0034E310(void) {
    s32 temp_v0;

    if (func_001B6980(0xE) == 0) {
        D_0023BC70 = D_003209B0;
        D_00306590.unk3C = 2;
        if (FIELD(D_0023BC70, s32, 0) == 0) {
            func_003498B0(0x200, 0x170);
            if (FIELD(D_0023BC70, s32, 0) == 0) {
                D_00306590.unk3C = 0;
                return;
            }
        }
        temp_v0 = func_001AA5C0((const char *)F2_D_0035F938);
        if (temp_v0 == -1) {
            func_00349E20();
            return;
        }
        mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_v0);
        mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
        mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
    }
}


s32 F2_func_0034E530(s32 arg0) {
    switch (arg0) {
    case 0x15:
        return 1;
    case 0x16:
        return 1;
    case 0x17:
        return 1;
    case 0x1B:
        return 1;
    case 0x1D:
        return 1;
    default:
        return arg0 == 0x1E;
    }
}


s32 F2_func_0034FDF0(s32 arg0) {
    f32 temp_f12;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f23;
    f32 var_f28;
    s32 temp_a1;
    s32 temp_f0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    u8 temp_v0;

    if (*D_003896A0 >= 0) {
        var_f23 = (f32) *D_003896A0;
    } else {
        var_f23 = 2.0f * (f32)(((u32) *D_003896A0 >> 1) | (*D_003896A0 & 1));
    }
    if ((s32) *D_0048AEA9 >= 0) {
        var_f0 = (f32) *D_0048AEA9;
    } else {
        var_f0 = 2.0f * (f32)(((u8) *D_0048AEA9 >> 1) | (*D_0048AEA9 & 1));
    }
    var_v0_2 = D_0048BF60.unkBA & 3;
    if ((s32)D_0048BF60.unkBA < 0) {
        var_v1 = var_v0_2 * 4;
        if (var_v0_2 != 0) {
            var_v0_2 -= 4;
            goto block_9;
        }
    } else {
block_9:
        var_v1 = var_v0_2 * 4;
    }
    temp_f24 = FIELD(((u8 *)F2_D_0035B6C0 + var_v1), f32, 0);
    var_f20 = 0.0f;
    var_s0 = 0;
    if (*D_00389696 != 0) {
        temp_a1 = arg0 & 0xFF;
        var_f20 = 500.0f;
        var_v1_2 = temp_a1 ^ 9;
        if (temp_a1 == 3) {
            if (*D_00389698 & 0x80000) {
                var_f20 = 100.0f;
            }
            var_v1_2 = temp_a1 ^ 9;
        }
        if (((temp_a1 == 8) | ((temp_a1 == 6) | ((temp_a1 == 7) | ((temp_a1 == 0xB) | ((var_v1_2 == 0) | (temp_a1 == 0xA)))))) != 0) {
            var_s1 = 5;
        } else if (F2_D_00308075 != 2) {
            if (F2_D_00308075 != 1) {
                var_s1 = 5;
                if (F2_D_00308075 != 0) {
                    var_s1 = 6;
                }
            } else {
                var_s1 = 3;
                if (func_00634640((DrawObjFull *) F2_D_0047CE30, 0) != 0) {
                    var_v0_3 = 4;
                    goto block_28;
                }
            }
        } else {
            var_s1 = 0;
            if (func_00634640((DrawObjFull *) F2_D_0047CE30, 0) != 0) {
                var_s1 = 1 & 0xFF;
            }
            if (func_00634640((DrawObjFull *) F2_D_0047DF30, 0) != 0) {
                var_v0_3 = var_s1 + 1;
block_28:
                var_s1 = var_v0_3 & 0xFF;
            }
        }
        if (FIELD(D_00389650, u8, 0x44) == 0) {
            var_s0 = 1 & 0xFF;
        }
        var_v1_3 = var_s1 & 0xFF;
        if (FIELD(D_00389650, u8, 0x45) == 0) {
            var_s0 = (var_s0 | 2) & 0xFF;
            goto block_34;
        }
    } else {
        var_s1 = 6;
block_34:
        var_v1_3 = var_s1 & 0xFF;
    }
    temp_f26 = F2_D_0035B6E0[var_v1_3];
    temp_f27 = F2_D_0035B6A0[var_s0 & 0xFF];
    temp_f25 = F2_func_00350DC0(1, arg0);
    if (D_0048BF60.unkC6 & 1) {
        var_f21 = F2_D_00249154;
    } else {
        var_f21 = 1.0f;
    }
    if (D_0048BF60.unkC6 & 8) {
        var_f21 *= 2.0f;
    }
    temp_v1 = arg0 & 0xFF;
    if (temp_v1 == 0) {
        var_f21 *= 0.0f;
    }
    if (((u32)(temp_v1 - 6) < 2) || (temp_v1 == 8)) {
        temp_v0 = F2_D_0049010C[D_0048BF60.unk1D];
        if ((s32)temp_v0 >= 0) {
            var_f1 = (f32)temp_v0;
        } else {
            var_f1 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
        }
        var_f28 = 10.0f * var_f1;
    } else {
        var_f28 = 0.0f;
    }
    if (F2_func_001B0420() != 0) {
        var_f1_2 = F2_D_002492C0;
    } else {
        var_f1_2 = 1.0f;
    }
    temp_f12 = var_f1_2 * (var_f21 * (temp_f27 * (temp_f25 * (temp_f24 * (temp_f26 * (var_f28 + (var_f20 + (var_f23 + (10.0f * var_f0)))))))));
    temp_f0 = (s32)temp_f12;
    return ((!(func_00191BD0(temp_f12) < 0.5f)) ? temp_f0 + 1 : temp_f0);
}


s32 F2_func_003501F0(s32 arg0) {
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f21;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f20;
    f32 var_f22;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    s32 temp_f0_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s0;
    s32 var_v1;

    u8 temp_v0;

    if (*D_003896A0 >= 0) {
        var_f20 = (f32) *D_003896A0;
    } else {
        var_f20 = 2.0f * (f32)(((u32) *D_003896A0 >> 1) | (*D_003896A0 & 1));
    }
    if ((s32) *D_0048AEA9 >= 0) {
        var_f0 = (f32) *D_0048AEA9;
    } else {
        var_f0 = 2.0f * (f32)(((u8) *D_0048AEA9 >> 1) | (*D_0048AEA9 & 1));
    }
    var_v1 = D_0048BF60.unkBA & 3;
    if ((s32)D_0048BF60.unkBA < 0) {
        var_a0 = var_v1 * 4;
        if (var_v1 != 0) {
            var_v1 -= 4;
            goto block_9;
        }
    } else {
block_9:
        var_a0 = var_v1 * 4;
    }
    temp_f21 = FIELD(((u8 *)F2_D_0035B6D0 + var_a0), f32, 0);
    var_f22 = 0.0f;
    var_s0 = 0;
    if (*D_00389696 != 0) {
        var_f22 = 500.0f;
        if (((arg0 & 0xFF) == 3) && (*D_00389698 & 0x80000)) {
            var_f22 = 100.0f;
        }
        if (FIELD(D_00389650, u8, 0x44) == 0) {
            var_s0 = 1 & 0xFF;
        }
        if (FIELD(D_00389650, u8, 0x45) == 0) {
            var_s0 = (var_s0 | 2) & 0xFF;
        }
    }
    temp_f0 = F2_func_00350DC0(0, arg0);
    if (D_0048BF60.unkC6 & 1) {
        var_f3 = F2_D_002492C0;
    } else {
        var_f3 = 1.0f;
    }
    if (D_0048BF60.unkC6 & 8) {
        var_f3 *= 2.0f;
    }
    temp_v1 = arg0 & 0xFF;
    if (((u32)(temp_v1 - 6) < 2) || (temp_v1 == 8)) {
        temp_v0 = F2_D_0049010C[D_0048BF60.unk1D];
        if ((s32)temp_v0 >= 0) {
            var_f2 = (f32)temp_v0;
        } else {
            var_f2 = 2.0f * (f32)((temp_v0 >> 1) | (temp_v0 & 1));
        }
        var_f2_2 = 10.0f * var_f2;
    } else {
        var_f2_2 = 0.0f;
    }
    if (F2_D_00308095 != 0) {
        if ((s32)F2_D_00308095 >= 0) {
            var_f1 = (f32)F2_D_00308095;
        } else {
            var_f1 = 2.0f * (f32)(((u8)F2_D_00308095 >> 1) | (F2_D_00308095 & 1));
        }
        var_f0_2 = var_f1 / 10.0f;
    } else {
        var_f0_2 = 1.0f;
    }
    temp_f12 = var_f0_2 * (var_f3 * (F2_D_0035B6B0[var_s0 & 0xFF] * (temp_f0 * (temp_f21 * (var_f2_2 + (var_f22 + (var_f20 + (10.0f * var_f0))))))));
    temp_f0_2 = (s32)temp_f12;
    return ((!(func_00191BD0(temp_f12) < 0.5f)) ? temp_f0_2 + 1 : temp_f0_2);
}


s32 F2_func_00350660(s32 arg0) {
    s32 var_a0;
    s32 var_a5;
    s32 var_a6;
    s32 var_a7;
    s32 var_v1;
    s64 var_v0;

    u8 *temp_a1;

    var_v0 = 0;
    var_a7 = 0;
    var_v1 = 0;
    var_a6 = 0;
    var_a0 = 0 * 8;
    do {
        var_a5 = 0;
loop_2:
        temp_a1 = D_00301D60 + ((arg0 & 0xFF) * 0x964) + ((var_a0 + var_a6) * 0x10) + (var_a5 * 2);
        var_a5 += 1;
        var_v1 += FIELD(temp_a1, u16, 0xE8);
        var_a7 += FIELD(temp_a1, u16, 0xF0);
        if (var_a5 < 4) {
            goto loop_2;
        }
        var_a6 += 1;
        var_a0 = var_a6 * 8;
    } while (var_a6 < 0x10);
    if (var_v1 != 0) {
        var_v0 = (s8)((s64)((s32)(var_a7 * 0x64) / var_v1));
    }
    return var_v0;
}


void F2_func_00350920(s32 arg0, u8 *arg1) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_s1;
    s32 var_v1;
    u8 *temp_a3;
    u8 var_a0;
    u8 *temp_s0;
    u8 *temp_v0;

    u8 *var_a0_2;

    var_s1 = 0;
    var_a1 = 0;
    temp_s0 = D_00301D60 + ((arg0 & 0xFF) * 0x964);
    do {
        temp_v0 = (u8 *)temp_s0 + (var_a1 * 2);
        var_a1 += 1;
        var_s1 += FIELD(temp_v0, u16, 0xA30);
    } while (var_a1 < 9);
    memset(arg1, 0, 9);
    var_v1 = 0x64;
    if (var_s1 != 0) {
        var_a2 = 0;
        do {
            temp_a3 = (u8 *)(u8 *)arg1 + var_a2;
            *temp_a3 = (u8)((s32)(FIELD(((u8 *)temp_s0 + (var_a2 * 2)), u16, 0xA30) * 0x64) / var_s1);
            var_a0 = *temp_a3;
            if ((s32)var_a0 < 0) {
                var_a0 = 0;
            } else if ((s32)var_a0 >= 0x65) {
                var_a0 = 0x64;
            }
            *temp_a3 = var_a0;
            var_a2 += 1;
            var_v1 = (var_v1 - *temp_a3) & 0xFF;
        } while (var_a2 < 9);
        var_a3 = 0;
        var_a2_2 = 0;
        var_a0_2 = arg1;
        do {
            if ((s32)FIELD(var_a0_2, u8, 0) < (s32)FIELD(var_a0_2, u8, 1)) {
                var_a3 = (var_a2_2 + 1) & 0xFF;
            }
            var_a2_2 += 1;
            var_a0_2 = (u8 *)(u8 *)arg1 + var_a2_2;
        } while (var_a2_2 < 8);
        *((u8 *)(u8 *)arg1 + (var_a3 & 0xFF)) += var_v1;
    }
}


void func_0034D3C0(s32 arg0, u8 *arg1) {
    s32 var_a1;
    s32 var_a1_2;
    s8 var_a3;
    u32 var_s1;
    u8 *temp_a2;
    u8 var_v1;
    u8 *temp_s0;

    u8 *temp_v0;

    var_s1 = 0;
    var_a1 = 0;
    temp_s0 = D_00301D60 + ((arg0 & 0xFF) * 0x964);
    do {
        temp_v0 = (u8 *)temp_s0 + (var_a1 * 4);
        var_a1 += 1;
        var_s1 += FIELD(temp_v0, s32, 0xA0C);
    } while (var_a1 < 4);
    memset(arg1, 0, 4);
    var_a3 = 0x64;
    if (var_s1 != 0) {
        var_a1_2 = 0;
        do {
            temp_a2 = (u8 *)(u8 *)arg1 + var_a1_2;
            *temp_a2 = (u8)((u32)(FIELD(((u8 *)temp_s0 + (var_a1_2 * 4)), s32, 0xA0C) * 0x64) / var_s1);
            var_v1 = *temp_a2;
            if ((s32)var_v1 < 0) {
                var_v1 = 0;
            } else if ((s32)var_v1 >= 0x65) {
                var_v1 = 0x64;
            }
            *temp_a2 = var_v1;
            var_a1_2 += 1;
            var_a3 = (var_a3 - *temp_a2) & 0xFF;
        } while (var_a1_2 < 3);
        FIELD(arg1, s8, 3) = var_a3;
    }
}


s32 func_0034D4C0(s32 arg0) {
    s32 temp_a0;
    s32 var_a3;
    s32 var_a4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 var_a5;

    u8 *temp_v0;

    temp_a0 = (arg0 & 0xFF) * 0x964;
    var_a5 = 0;
    var_a4 = 0;
    var_v0_2 = 0 * 8;
    do {
        var_a3 = 0;
loop_2:
        temp_v0 = D_00301D60 + temp_a0 + ((var_v0_2 + var_a4) * 0x10) + (var_a3 * 2);
        var_a3 += 1;
        var_a5 += FIELD(temp_v0, u16, 0xE8);
        if (var_a3 < 4) {
            goto loop_2;
        }
        var_a4 += 1;
        var_v0_2 = var_a4 * 8;
    } while (var_a4 < 0x10);
    var_v0 = 0;
    if (var_a5 != 0) {
        var_v0_3 = ((u32)FIELD((D_003040D4 + temp_a0), u32, 0) / var_a5) & 0xFF;
        if (var_v0_3 < 0) {
            var_v0_3 = 0;
        } else if (var_v0_3 >= 0x65) {
            var_v0_3 = 0x64;
        }
        var_v0 = var_v0_3 & 0xFF;
    }
    return var_v0;
}


f32 F2_func_00350DC0(s32 arg0, s32 arg1) {
    f32 *var_v0;
    s32 *var_v0_3;
    s32 *var_v0_6;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    s32 var_v1_4;

    F2_D_0038AE27[0] = 0;
    var_v1 = arg0 & 0xFF;
    if (*D_00389696 != 0) {
        *F2_D_0038AE27 += 1;
        if ((arg0 & 0xFF) == 1) {
            var_v0_2 = D_0048BF60.unkBA & 3;
            if ((s32)D_0048BF60.unkBA < 0) {
                var_v1_2 = var_v0_2 * 4;
                if (var_v0_2 != 0) {
                    var_v0_2 -= 4;
                    goto block_5;
                }
            } else {
block_5:
                var_v1_2 = var_v0_2 * 4;
            }
            var_v0_3 = (s32 *)((u8 *)F2_D_0035BD00 + var_v1_2);
        } else if (D_00306647 != 0) {
            var_v0_4 = D_0048BF60.unkBA & 3;
            if ((s32)D_0048BF60.unkBA < 0) {
                var_v1_3 = var_v0_4 * 4;
                if (var_v0_4 != 0) {
                    var_v0_4 -= 4;
                    goto block_11;
                }
            } else {
block_11:
                var_v1_3 = var_v0_4 * 4;
            }
            var_v0_3 = (s32 *)((u8 *)F2_D_0035C8A0 + var_v1_3);
        } else {
            var_v0_5 = D_0048BF60.unkBA & 3;
            if ((s32)D_0048BF60.unkBA < 0) {
                var_v1_4 = var_v0_5 * 4;
                if (var_v0_5 != 0) {
                    var_v0_5 -= 4;
                    goto block_16;
                }
            } else {
block_16:
                var_v1_4 = var_v0_5 * 4;
            }
            var_v0_3 = (s32 *)((u8 *)F2_D_0035C2D0 + var_v1_4);
        }
        temp_v0 = *var_v0_3;
        temp_a2 = arg1 & 0xFF;
        switch (temp_a2) {
        case 2:
            if (*D_00389698 & 0x800) {
                var_v0_6 = (s32 *)(temp_v0 + 0x120);
            } else {
                var_v0_6 = (s32 *)(temp_v0 + (temp_a2 * 0x18));
            }
            break;
        case 3:
            if (*D_00389698 & 0x80000) {
                var_v0_6 = (s32 *)(temp_v0 + 0x138);
            } else {
                var_v0_6 = (s32 *)(temp_v0 + (temp_a2 * 0x18));
            }
            break;
        case 5:
            if ((*D_00389698 & 0x400000) || (*D_00389698 & 0x800000)) {
                var_v0_6 = (s32 *)(temp_v0 + 0x150);
            } else {
                var_v0_6 = (s32 *)(temp_v0 + (temp_a2 * 0x18));
            }
            break;
        default:
            var_v0_6 = (s32 *)(temp_v0 + (temp_a2 * 0x18));
            break;
        }
        while (D_0048BF60.unk18 < *var_v0_6) {
            var_v0_6 = (s32 *)((u8 *)var_v0_6 + 4);
            *F2_D_0038AE27 += 1;
        }
        var_v1 = arg0 & 0xFF;
    }
    if (var_v1 == 1) {
        var_v0 = &F2_D_0035B700[*F2_D_0038AE27];
    } else {
        var_v0 = &F2_D_0035B720[*F2_D_0038AE27];
    }
    return *var_v0;
}


void F2_func_00351000(void) {
    u8 frame[0xA0];
    DrawObjFull *temp_a0;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_s7;
    s32 var_v1;
    u16 temp_a1;
    u8 *var_s1;

    u8 *temp_v1;

    var_s1 = F2_D_00866EC0;
    memset(F2_D_00866EC0, 0, 0x800);
    F2_D_0024B544 = 0;
    var_s5 = 0;
    FIELD(frame, s8, 0x9F) = 0;
    var_s6 = 0;
    FIELD(frame, s8, 0x9E) = 0;
    FIELD(frame, s8, 0x9D) = 0;
    FIELD(frame, s8, 0x9C) = 0;
    if (D_0023BD30 != 0x80) {
        var_s4 = D_0023BD38;
        while (var_s4 != 0) {
            temp_a1 = FIELD(var_s4, u16, 0xC);
            if (temp_a1 == 0x26) {
                if (FIELD(var_s4, u8, 0xE) == 2) {
                    var_s3 = var_s4;
                    var_s4 = FIELD(var_s4, s32, 0);
                    var_s5 = 1;
                } else {
                    goto block_6;
                }
            } else {
block_6:
                var_s7 = 0;
                if (temp_a1 == 0xC) {
                    var_s0 = 0;
loop_14:
                    if (var_s0 < 4) {
                        temp_a0 = &D_00476DD0[var_s0];
                        if ((temp_a0->active != 0) && (temp_v1 = (u8 *)(var_s0 + (s32)frame), (F2_func_00351260((u8 *)temp_a0, (s32)FIELD(var_s4, u16, 0x12)) != 0))) {
                            if (FIELD(temp_v1, u8, 0x9C) != 0) {
                                var_s7 = 1;
                            } else {
                                FIELD(temp_v1, u8, 0x9C) = 1;
                            }
                        } else {
                            var_s0 += 1;
                            goto loop_14;
                        }
                    }
                    if (var_s7 != 0) {
                        var_s4 = FIELD(var_s4, s32, 0);
                    } else {
                        goto block_17;
                    }
                } else {
block_17:
                    if ((FIELD(var_s4, u16, 0xC) == 0xD) && (FIELD(var_s4, u8, 0xE) == 2)) {
                        var_s2 = var_s4;
                        var_s4 = FIELD(var_s4, s32, 0);
                        var_s6 = 1;
                    } else {
                        FIELD(var_s1, s32, 0) = (s32)FIELD(var_s4, s32, 8);
                        FIELD(var_s1, u16, 4) = (u16)FIELD(var_s4, u16, 0xC);
                        FIELD(var_s1, u8, 6) = (u8)FIELD(var_s4, u8, 0xE);
                        FIELD(var_s1, u16, 0xA) = (u16)FIELD(var_s4, u16, 0x10);
                        FIELD(var_s1, u16, 0xC) = (u16)FIELD(var_s4, u16, 0x12);
                        FIELD(var_s1, u16, 0xE) = (u16)FIELD(var_s4, u16, 0x14);
                        var_s1 += 0x10;
                        var_s4 = FIELD(var_s4, s32, 0);
                        F2_D_0024B544 += 1;
                    }
                }
            }
        }
        if (var_s6 != 0) {
            FIELD(var_s1, s32, 0) = (s32)FIELD(var_s2, s32, 8);
            FIELD(var_s1, u16, 4) = (u16)FIELD(var_s2, u16, 0xC);
            FIELD(var_s1, u8, 6) = (u8)FIELD(var_s2, u8, 0xE);
            FIELD(var_s1, u16, 0xA) = (u16)FIELD(var_s2, u16, 0x10);
            FIELD(var_s1, u16, 0xC) = (u16)FIELD(var_s2, u16, 0x12);
            FIELD(var_s1, u16, 0xE) = (u16)FIELD(var_s2, u16, 0x14);
            var_v1 = F2_D_0024B544 + 1;
            goto block_26;
        }
        if (var_s5 != 0) {
            FIELD(var_s1, s32, 0) = (s32)FIELD(var_s3, s32, 8);
            FIELD(var_s1, u16, 4) = (u16)FIELD(var_s3, u16, 0xC);
            FIELD(var_s1, u8, 6) = (u8)FIELD(var_s3, u8, 0xE);
            FIELD(var_s1, u16, 0xA) = (u16)FIELD(var_s3, u16, 0x10);
            FIELD(var_s1, u16, 0xC) = (u16)FIELD(var_s3, u16, 0x12);
            FIELD(var_s1, u16, 0xE) = (u16)FIELD(var_s3, u16, 0x14);
            var_v1 = F2_D_0024B544 + 1;
block_26:
            F2_D_0024B544 = var_v1;
        }
    }
}


s32 F2_func_00351260(u8 *arg0, s32 arg1) {
    s32 temp_v1;
    s32 temp_v1_2;

    u16 temp_v0;

    temp_v1 = arg1 & 0xFFFF;
    temp_v1_2 = temp_v1 & 0xFFF;
    if (temp_v1_2 == 0) {
        if (FIELD(arg0, u16, 0xBC8) == 0) {
            if (FIELD(arg0, u8, 0xBB0) == (((s32)(temp_v1 & 0xF000) >> 0xC) & 0xFF & 0xFF)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    temp_v0 = FIELD(arg0, u16, 0xBC8);
    if ((temp_v0 != 0) && ((temp_v0 & 0xFFFF) == temp_v1_2)) {
        return 1;
    }
    return 0;
}


void F2_func_00351B60(u8 *arg0) {
    u8 frame[0x30];
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_a4_2;
    s32 var_a1_2;
    s32 var_a3;
    s32 var_a4_3;
    s32 var_t4;
    s32 var_v1;
    u16 (*var_a4_2)[6];
    s32 temp_a1_2;
    u32 *var_a4;
    u32 temp_a2;
    u32 temp_a2_2;
    u32 var_a0;
    u32 var_a2;
    u8 *temp_a7;
    u8 *var_a1;
    s32 temp_a1;
    u8 *temp_a0;
    u8 *temp_a2_5;
    u8 *temp_a4;
    u8 *temp_a5;

    F2_func_007D4ED0((frame + 0x2F), (frame + 0x2E));
    if (FIELD(frame, s8, 0x2F) == -1) {
        goto block_47;
    }
    if (FIELD(frame, s8, 0x2E) != -1) {
        goto block_4;
    }
    return;
block_4:
    if (FIELD(frame, s8, 0x2F) >= 5) {
        goto block_47;
    }
    if (FIELD(frame, s8, 0x2E) >= (s32) F2_D_002493F8[FIELD(frame, s8, 0x2F)]) {
        goto block_47;
    }
    temp_a4 = FIELD((F2_D_0035DA40[FIELD(frame, s8, 0x2F)] + (FIELD(frame, s8, 0x2E) * 4)), u8 *, 0);
    var_a4 = (u32 *)((u8 *)temp_a4 + 4);
    temp_a2 = FIELD(temp_a4, u32, 4);
    var_a3 = temp_a2 & 0xFF;
    var_a2 = temp_a2 >> 8;
    goto loop_8;
block_7:
    var_a4 = (u32 *)((u8 *)var_a4 + 4);
    temp_a2_2 = *var_a4;
    var_a3 = temp_a2_2 & 0xFF;
    var_a2 = temp_a2_2 >> 8;
loop_8:
    if ((var_a3 & 0xFF) != 0xFF) {
        goto block_7;
    }
    temp_a5 = ((FIELD(frame, s8, 0x2E) >> 5) * 4) + ((FIELD(frame, s8, 0x2F) * 0x14) + (u8 *)arg0);
    temp_a4_2 = 1 << (FIELD(frame, s8, 0x2E) & 0x1F);
    if (FIELD(temp_a5, s32, 0x140C) & temp_a4_2) {
        goto block_11;
    }
    FIELD(temp_a5, s32, 0x13A8) = (s32) (FIELD(temp_a5, s32, 0x13A8) | temp_a4_2);
    FIELD(temp_a5, s32, 0x140C) = (s32) (FIELD(temp_a5, s32, 0x140C) | temp_a4_2);
    F2_D_0038AE28 |= (1 << (var_a2 & 0xFF & 0xFF)) & 0xFFFF;
block_11:
    if (FIELD(frame, s8, 0x2F) == 4) {
        goto block_33;
    }
    if (FIELD(frame, s8, 0x2F) == 1) {
        goto block_15;
    }
    return;
block_15:
    if (FIELD(frame, s8, 0x2E) >= 0x16) {
        goto block_18;
    }
    temp_a2_3 = FIELD(frame, s8, 0x2E) * 2;
    temp_a0 = FIELD((F2_D_0035DB00 + temp_a2_3), u8, 0) + (u8 *)arg0;
    FIELD(temp_a0, u8, 8) = (u8) (FIELD(temp_a0, u8, 8) | ((1 << FIELD((F2_D_0035DB01 + temp_a2_3), u8, 0)) & 0xFF));
    return;
block_18:
    var_a0 = 0;
    temp_a7 = F2_D_0035DB30 + ((FIELD(frame, s8, 0x2E) - 0x16) * 5);
    var_a1 = temp_a7;
loop_19:
    temp_a1 = *var_a1;
    if (temp_a1 == 0xFF) {
        goto block_30;
    }
    var_a4_2 = F2_D_0035A080;
    var_t4 = 0;
    goto loop_23;
block_21:
    if (temp_a1_2 == (temp_a1 & 0xFFFF)) {
        goto block_24;
    }
    var_a4_2 += 1;
    var_t4 = (var_t4 + 1) & 0xFF;
loop_23:
    temp_a1_2 = var_a4_2[0][0];
    if (temp_a1_2 != 0x3E7) {
        goto block_21;
    }
block_24:
    if (temp_a1_2 == 0x3E7) {
        goto block_30;
    }
    temp_a2_4 = var_t4 & 0xFF;
    var_a1_2 = temp_a2_4 & 0x1F;
    if (temp_a2_4 >= 0) {
        goto block_28;
    }
    var_a4_3 = 1 << var_a1_2;
    if (var_a1_2 == 0) {
        goto block_29;
    }
    var_a1_2 -= 0x20;
block_28:
    var_a4_3 = 1 << var_a1_2;
block_29:
    temp_a2_5 = D_00301D60 + ((temp_a2_4 >> 5) * 4);
    FIELD(temp_a2_5, s32, 0x10) = (s32) (FIELD(temp_a2_5, s32, 0x10) | var_a4_3);
block_30:
    var_a0 += 1;
    var_a1 = temp_a7 + var_a0;
    if (var_a0 < 5U) {
        goto loop_19;
    }
    return;
block_33:
    if ((u32) FIELD(frame, s8, 0x2E) >= 0xBU) {
        goto block_47;
    }
    switch (FIELD(frame, s8, 0x2E)) {
    case 0: goto swNone_0;
    case 1: goto swNone_1;
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    case 7: goto swNone_7;
    case 8: goto swNone_8;
    case 9: goto swNone_9;
    case 10: goto swNone_10;
    }
swNone_0:;
    FIELD(arg0, u8, 0x25) = (u8) (FIELD(arg0, u8, 0x25) | 2);
    return;
swNone_1:;
    FIELD(arg0, u8, 0x25) = (u8) (FIELD(arg0, u8, 0x25) | 3);
    return;
swNone_2:;
    FIELD(arg0, u8, 0x23) = (u8) (FIELD(arg0, u8, 0x23) | 4);
    return;
swNone_3:;
    FIELD(arg0, u8, 0x23) = (u8) (FIELD(arg0, u8, 0x23) | 1);
    return;
swNone_4:;
    FIELD(arg0, u8, 0x23) = (u8) (FIELD(arg0, u8, 0x23) | 8);
    return;
swNone_5:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x40);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x40;
    goto block_46;
swNone_6:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x80);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x80;
    goto block_46;
swNone_7:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x100);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x100;
    goto block_46;
swNone_8:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x200);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x200;
    goto block_46;
swNone_9:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x400);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x400;
    goto block_46;
swNone_10:;
    FIELD(arg0, s32, 0x138C) = (s32) (FIELD(arg0, s32, 0x138C) | 0x800);
    var_v1 = FIELD(arg0, s32, 0xA28) | 0x800;
block_46:
    FIELD(arg0, s32, 0xA28) = var_v1;
block_47:
    return;
}


void F2_func_00351EF0(void) {
    memset(D_002FAD60, 0, 0x7800);
}


void func_00341EB0(void *obj) {
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    s32 *var_v0;
    s32 temp_v1;
    u8 temp_a1;
    u8 *temp_s0;

    u8 *var_s0;

    temp_a1 = FIELD(obj, u8, 2);
    var_s0 = NULL;
    switch (temp_a1) {
    case 0:
        func_0018FAB0(sp30, FIELD(FIELD(obj, u8 *, 0x34), Mat44 *, 0x82C));
        func_00680EF0(sp30, (s32)FIELD(obj, u8, 0x175));
        if (FIELD(obj, u8, 0x549) == 1) {
            var_s0 = D_003559A0 + (FIELD(obj, u8, 0xBB0) * 0x14);
        }
        F2_func_0068FD80(obj);
        func_003435F0(obj, (s32)((u8 *)(u8 *)obj + 0xF4), var_s0, NULL, FIELD(obj, u32, 0xCF0));
        func_00681440();
        break;
    case 1:
        func_0018FAB0(sp30, FIELD(FIELD(obj, u8 *, 0x34), Mat44 *, 0x82C));
        func_00680EF0(sp30, (s32)FIELD(obj, u8, 0x175));
        func_003435F0(obj, (s32)((u8 *)(u8 *)obj + 0xF4), ((FIELD(obj, u8, 0x549) == 1) ? D_00355A40[FIELD(obj, u16, 0xBC8)] : NULL), NULL, -1);
        break;
    case 2:
        func_0018FAB0(sp30, FIELD(FIELD(obj, u8 *, 0x34), Mat44 *, 0x828));
        func_00680EF0(sp30, (s32)FIELD(obj, u8, 0x175));
        if (func_001B6980(0x38) != 0) {
            func_001B2590(obj);
        }
        if (FIELD(obj, u8, 0x549) == 1) {
            var_v0 = &D_00356850[FIELD(obj, u8, 3)];
        } else {
            var_v0 = &D_0034F680[FIELD(obj, u8, 3)];
        }
        temp_v1 = FIELD(obj, u8, 3) & 0xFF;
        temp_s0 = (u8 *)(*var_v0 + (FIELD(obj, u16, 0xBD2) * 0x14));
        switch (temp_v1) {
        case 0x11:
            func_00663350((Thing *) obj);
            break;
        case 0x12:
            F2_func_0065B660(obj);
            func_003435F0(obj, (s32)((u8 *)(u8 *)obj + 0xF4), temp_s0, NULL, FIELD(obj, u8, 0xCE6) | ((FIELD(obj, u8, 0xCE5) << 8) | ((FIELD(obj, u8, 0xCE7) << 0x18) | (FIELD(obj, u8, 0xCE4) << 0x10))));
            break;
        case 0x16:
            func_003435F0(obj, (s32)((u8 *)(u8 *)obj + 0xF4), temp_s0, (s32 (*)(void *, s32)) D_005A04C0, FIELD(obj, u8, 0xCE6) | ((FIELD(obj, u8, 0xCE5) << 8) | ((FIELD(obj, u8, 0xCE7) << 0x18) | (FIELD(obj, u8, 0xCE4) << 0x10))));
            break;
        case 0x25:
            func_00663DC0((Thing *) obj);
            break;
        default:
            func_003435F0(obj, (s32)((u8 *)(u8 *)obj + 0xF4), temp_s0, NULL, FIELD(obj, u8, 0xCE6) | ((FIELD(obj, u8, 0xCE5) << 8) | ((FIELD(obj, u8, 0xCE7) << 0x18) | (FIELD(obj, u8, 0xCE4) << 0x10))));
            break;
        }
        break;
    case 4:
        func_003421D0(obj);
        break;
    case 0xA:
        func_003445C0(obj);
        break;
    case 8:
        func_00680EF0((f32 *)((u8 *)(u8 *)obj + 0x200), (s32)FIELD(obj, u8, 0x241));
        func_003424B0(obj);
        break;
    }
}


void func_003475C0(DrawObjFull *o) {
    ObjModel *temp_v1;
    s32 temp_s1;
    s32 temp_s7;
    s32 var_a1;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_v1;
    u16 var_s2;
    u8 *temp_a0;
    u8 *temp_s0;

    u8 *temp_v1_2;

    temp_v1 = o->model;
    temp_s7 = FIELD(temp_v1, s32, 0x1460);
    temp_s1 = FIELD(temp_v1, s32, 0x1464);
    if (temp_s7 != 0) {
        var_s6 = 0;
        if (temp_s1 == 0) {
            return;
        }
        var_v1 = 0 * 2;
        do {
            temp_a0 = (u8 *)(temp_s7 + ((var_v1 + var_s6) * 2));
            if (FIELD(temp_a0, u16, 2) != 0) {
                var_s2 = FIELD(temp_a0, u16, 4);
                var_s5 = 0;
loop_13:
                var_s3 = 0;
                if (var_s5 < (s32)FIELD(temp_a0, u16, 2)) {
                    var_s4 = 0;
                    do {
                        var_s3 += 1;
                        var_a1 = var_s2 + var_s4;
                        if (var_s3 == 4) {
                            var_s3 = 0;
                            var_a1 = var_s2 + var_s4;
                        }
                        temp_s0 = (u8 *)(temp_s1 + (var_a1 * 0xC));
                        temp_v1_2 = (u8 *)(temp_s1 + ((var_s2 + var_s3) * 0xC));
                        D_0035D2D0 = FIELD(temp_s0, f32, 0);
                        D_0035D2D4 = FIELD(temp_s0, f32, 4);
                        D_0035D2D8 = FIELD(temp_s0, f32, 8);
                        D_0035D2E0 = FIELD(temp_s0, f32, 0x30);
                        D_0035D2E4 = FIELD(temp_s0, f32, 0x34);
                        D_0035D2E8 = FIELD(temp_s0, f32, 0x38);
                        D_0035D2F0 = FIELD(temp_v1_2, f32, 0);
                        D_0035D2F4 = FIELD(temp_v1_2, f32, 4);
                        D_0035D2F8 = FIELD(temp_v1_2, f32, 8);
                        FIELD(D_0035D160, f32, 0) = D_0035D2E0 - D_0035D2D0;
                        D_0035D164 = D_0035D2E4 - D_0035D2D4;
                        D_0035D168 = D_0035D2E8 - D_0035D2D8;
                        FIELD(D_0035D170, f32, 0) = D_0035D2F0 - D_0035D2E0;
                        D_0035D174 = D_0035D2F4 - D_0035D2E4;
                        D_0035D16C = 0x3F800000;
                        D_0035D17C = 0x3F800000;
                        D_0035D178 = D_0035D2F8 - D_0035D2E8;
                        func_0017E8F8(D_0035D150, D_0035D160, D_0035D170);
                        func_0017E9D8(D_0035D150, D_0035D150);
                        var_s4 += 1;
                        FIELD(temp_s0, f32, 0x60) = (f32)FIELD(D_0035D150, f32, 0);
                        FIELD(temp_s0, f32, 0x64) = (f32)D_0035D154;
                        FIELD(temp_s0, f32, 0x68) = (f32)D_0035D158;
                    } while (var_s4 < 4);
                    var_s2 += 0xD;
                    var_s5 += 1;
                    goto loop_13;
                }
            }
            var_s6 += 1;
            var_v1 = var_s6 * 2;
        } while (var_s6 < 0x13);
    }
}


s32 func_00347830(DrawObjFull *o) {
    s32 temp_a2;

    if (D_00306590.unk10[2] != 0) {
        return 0;
    }
    if (D_0048BF60.state == 4) {
        switch (D_0048BF60.step) {
        case 1:
        case 0:
            return 0;
        }
    } else {
        func_003475C0(o);
        temp_a2 = D_0023BCD4 * 0x10;
        if ((u32)D_0023BCD4 < 0x10) {
            FIELD((D_0035C8D0 + temp_a2), DrawObjFull *, 0) = o;
            FIELD((D_0035C8D4 + temp_a2), f32, 0) = *D_003062C0;
            FIELD((D_0035C8D8 + temp_a2), s32, 0) = D_003062C4;
            FIELD((D_0035C8DC + temp_a2), s32, 0) = D_003062C8;
            D_0023BCD4 += 1;
            return 1;
        }
        return 0;
    }
}


void func_003479E0(void) {
    DrawObjFull *temp_a0_2;
    s32 temp_a4;
    s32 temp_v1_3;
    s64 temp_v1;
    s64 var_s1;
    s64 var_v0;
    u32 temp_a0;
    u32 temp_s0;

    u8 *temp_v1_2;

    if ((D_00306590.unk45 == 1) && (*D_002821A4 == 0)) {
        if (D_00306590.unk10[2] != 0) {
            F2_D_0024B004 = 0;
            func_003479A0();
            return;
        }
        if (D_0048BF60.state != 2) {
            if (D_0023BCD4 != 0) {
                goto block_7;
            }
        } else {
block_7:
            if ((D_0048BF60.state != 4) || ((u32)D_0048BF60.step >= 2)) {
                func_001AE9C0(0x63, 0x10000);
                D_0023BCE8 = 0x1C0;
                D_0023BCE4 = 0;
                D_0023BCE0 = 0;
                D_0023BCEC = (s16) *D_00281DBC;
                temp_a0 = D_00306590.unk4C + (F2_D_0024B004 << 0x12);
                D_0023BCF4 = temp_a0;
                temp_s0 = D_0023BCF4;
                D_0023BCF0 = temp_a0;
                D_0023BCF8 = temp_a0;
                if (D_0023BCD4 != 0) {
                    func_00348680();
                    var_s1 = 0;
loop_14:
                    temp_v1 = (s16)((s64)var_s1);
                    if ((u32)temp_v1 < (u32)D_0023BCD4) {
                        temp_v1_2 = D_0035C8D0 + (temp_v1 * 0x10);
                        temp_a0_2 = FIELD(temp_v1_2, DrawObjFull *, 0);
                        var_v0 = var_s1 + 1;
                        if (temp_a0_2 != NULL) {
                            FIELD(temp_v1_2, DrawObjFull *, 0) = NULL;
                            D_0035C8C0[0] = FIELD(temp_v1_2, f32, 4);
                            D_0035C8C4 = FIELD(temp_v1_2, f32, 8);
                            D_0035C8C8 = FIELD(temp_v1_2, f32, 0xC);
                            D_0035C8CC = 0x3F800000;
                            func_00347BB0(temp_a0_2);
                            var_v0 = var_s1 + 1;
                        }
                        var_s1 = (s16)((s64)var_v0);
                        goto loop_14;
                    }
                    D_0023BCD4 = 0;
                    func_00348880(D_003062CC);
                } else if (D_0048BF60.state == 2) {
                    func_00348680();
                    func_00348880(D_003062CC);
                }
                if ((u32)D_0023BCF4 < (u32)D_0023BCF8) {
                    temp_v1_3 = D_0023BCF8 - D_0023BCF4;
                    temp_a4 = ((temp_v1_3 < 0) ? (s32)(temp_v1_3 + 0xF) >> 4 : temp_v1_3 >> 4) - 1;
                    FIELD(D_0023BCF4, u64, 0) = (u64)((u64)((s64)((temp_a4 + 0x70000000) | 0x80000000) << 0x20) >> 0x20);
                    FIELD(D_0023BCF4, s32, 8) = 0x13000000;
                    FIELD(D_0023BCF4, s32, 0xC) = (s32)(temp_a4 | 0x50000000);
                    FIELD(D_0023BCF4, s64, 0x10) = (s64)(((u64)((s64)(temp_a4 - 1) << 0x20) >> 0x20) | (0x8000 | ((s64)0x10000000 << 0x20)));
                    FIELD(D_0023BCF4, s64, 0x18) = 0xE;
                    func_0018C9A0((u32)((u64)((s64)(s64)temp_s0 << 0x24) >> 0x24), &D_00281AF0);
                    func_00197330(D_0023BA8C, 2);
                }
            }
            D_0023BCD4 = 0;
            F2_D_0024B004 ^= 1;
        }
    }
}


void func_00346DE0(void *from, void *to, s16 *ang) {
    u8 frame[0x30];

    if ((from != NULL) && (to != NULL) && (FIELD(from, s8, 0) != 0) && (FIELD(to, s8, 0) != 0)) {
        func_00346CD0((Rot4 *)(frame + 0x28), (f32 *)((u8 *)(u8 *)from + 0x38), (f32 *)((u8 *)(u8 *)to + 0x38));
        FIELD(ang, s16, 0) = FIELD(frame, Rot4, 0x28).v[0];
        FIELD(ang, s16, 2) = (s16)FIELD(frame, Rot4, 0x28).v[1];
        FIELD(ang, s16, 4) = (s16)FIELD(frame, Rot4, 0x28).v[2];
        FIELD(ang, s16, 6) = (s16)FIELD(frame, Rot4, 0x28).v[3];
    }
}


void func_00346E40(DrawObjFull *from, u16 bone, void *to, u16 toBone, s16 *out) {
    u8 frame[0x30];
    ObjModel *temp_v1;
    f32 *var_a1;
    f32 *var_a2;

    u8 *temp_v1_2;

    if ((out != NULL) && (from != NULL) && (to != NULL) && (from->active != 0) && (FIELD(to, s8, 0) != 0)) {
        temp_v1 = from->model;
        if ((((temp_v1 != NULL) && (FIELD(temp_v1, s32, 0x820) != 0)) ? 1 : 0) != 0) {
            var_a1 = (f32 *)(FIELD((((bone & 0xFFFF) * 4) + (u8 *)temp_v1), s32, 0x820) + 0x30);
        } else {
            var_a1 = from->unk38;
        }
        temp_v1_2 = FIELD(to, u8 *, 0x34);
        if ((((temp_v1_2 != NULL) && (FIELD(temp_v1_2, s32, 0x820) != 0)) ? 1 : 0) != 0) {
            var_a2 = (f32 *)(FIELD((((toBone & 0xFFFF) * 4) + (u8 *)temp_v1_2), s32, 0x820) + 0x30);
        } else {
            var_a2 = (f32 *)((u8 *)(u8 *)to + 0x38);
        }
        func_00346CD0((Rot4 *)(frame + 0x28), var_a1, var_a2);
        FIELD(out, s16, 0) = FIELD(frame, Rot4, 0x28).v[0];
        FIELD(out, s16, 2) = (s16)FIELD(frame, Rot4, 0x28).v[1];
        FIELD(out, s16, 4) = (s16)FIELD(frame, Rot4, 0x28).v[2];
        FIELD(out, s16, 6) = (s16)FIELD(frame, Rot4, 0x28).v[3];
    }
}


void func_0034B100(void) {
    u8 frame[0x20];
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_a5;
    s32 temp_a5_2;
    u16 temp_a0;
    u16 temp_a0_3;
    u8 *temp_a0_2;
    u8 *temp_a0_4;
    u8 *var_a3;

    u8 *var_a6;

    memset(D_00389650, 0, 0x5C);
    func_0034B8D0();
    memset(D_0035D430, 0, 0x40);
    memset(D_0035D3F0, 0, 0x40);
    FIELD(frame, s32, 0x1C) = 0;
    FIELD(frame, s32, 0x18) = 0;
    temp_a3 = D_00359AC0[D_00306590.unk1A] * 8;
    var_a6 = FIELD((D_00359AF0 + temp_a3), u8 *, 0);
    while (FIELD(var_a6, u8, 0) != 0xFF) {
        temp_a0 = FIELD(var_a6, u16, 6);
        temp_a5 = 1 << (temp_a0 & 0x1F);
        temp_a0_2 = (u8 *)((((s32)temp_a0 >> 5) * 4) + (s32)frame);
        temp_a1 = FIELD(temp_a0_2, s32, 0x18);
        if (!(temp_a5 & temp_a1)) {
            FIELD(temp_a0_2, s32, 0x18) = (s32)(temp_a1 | temp_a5);
            *D_003896A4 += 1;
        }
        var_a6 = (u8 *)((u8 *)var_a6 + 0xA);
    }
    var_a3 = FIELD((D_00359AF4 + temp_a3), u8 *, 0);
    while (FIELD(var_a3, u8, 0) != 0xFF) {
        temp_a0_3 = FIELD(var_a3, u16, 6);
        temp_a5_2 = 1 << (temp_a0_3 & 0x1F);
        temp_a0_4 = (u8 *)((((s32)temp_a0_3 >> 5) * 4) + (s32)frame);
        temp_a1_2 = FIELD(temp_a0_4, s32, 0x18);
        if (!(temp_a5_2 & temp_a1_2)) {
            FIELD(temp_a0_4, s32, 0x18) = (s32)(temp_a1_2 | temp_a5_2);
            *D_003896A4 += 1;
        }
        var_a3 = (u8 *)((u8 *)var_a3 + 0xA);
    }
}



void F2_func_0034F0B0(s32 arg0) {
    s32 temp_a0_11;
    s32 temp_a1_4;
    s32 temp_a2_2;
    s32 temp_s0;
    s32 temp_s5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a4;
    s32 var_a5;
    s32 var_v0_14;
    s32 var_v0_22;
    s32 var_v0_23;
    s32 var_v1;
    u16 *temp_v1_3;
    u16 *temp_v1_4;
    u16 *temp_v1_7;
    u16 *temp_v1_8;
    u16 temp_v1_5;
    u16 var_v0_10;
    u16 var_v0_11;
    u16 var_v0_12;
    u16 var_v0_13;
    u16 var_v0_15;
    u16 var_v0_16;
    u16 var_v0_17;
    u16 var_v0_18;
    u16 var_v0_21;
    u16 var_v0_24;
    u16 var_v0_6;
    u16 var_v0_7;
    u16 var_v0_8;
    u16 var_v0_9;
    u32 temp_a0_3;
    u32 temp_v1_14;
    u32 var_s5;
    u32 var_v0;
    u32 var_v0_19;
    u32 var_v0_20;
    u32 var_v0_2;
    u32 var_v0_3;
    u32 var_v0_4;
    u32 var_v0_5;
    u32 var_v1_2;
    u32 var_v1_3;
    u8 temp_s1;
    u8 *temp_a0;
    u8 *temp_a0_10;
    u8 *temp_a0_2;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_a0_8;
    u8 *temp_a0_9;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *temp_a2;
    u8 *temp_s5_2;
    u8 *temp_s7;
    u8 *temp_v0_10;
    u8 *temp_v0_11;
    u8 *temp_v0_12;
    u8 *temp_v0_13;
    u8 *temp_v0_3;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;
    u8 *temp_v0_8;
    u8 *temp_v0_9;
    u8 *temp_v1_11;
    u8 *temp_v1_12;
    u8 *temp_v1_13;
    u8 *temp_v1_15;
    u8 *temp_v1_16;
    u8 *temp_v1_2;
    u8 *temp_v1_6;

    u8 *temp_v1_9;

    F2_D_0038AE25[0] = 0;
    temp_s0 = arg0 & 0xFF;
    F2_D_0038AE26[0] = 0;
    F2_D_0038AE28 = 0;
    temp_s1 = *D_002F88B6;
    if (temp_s0 == 0) {
        var_s5 = 0;
        if (func_001AF500() == 1) {
            while (var_s5 < (u32)D_0023BE14) {
                func_0034D0C0(&D_00476DD0[var_s5]);
                F2_func_007D6B80();
                var_s5 += 1;
            }
        }
    }
    if (temp_s0 == 0) {
        FIELD(D_00389650, s32, 4) = F2_func_003501F0(temp_s1 & 0xFF);
        var_v1 = arg0 & 0xFF;
        if (func_001AF500() == 1) {
            F2_func_007D4EF0((u32)FIELD(D_00389650, s32, 4));
            goto block_9;
        }
    } else {
        FIELD(D_00389650, s32, 4) = F2_func_0034FDF0(temp_s1 & 0xFF);
block_9:
        var_v1 = arg0 & 0xFF;
    }
    temp_s5 = var_v1 * 0x964;
    temp_a0 = temp_s5 + D_00301D60;
    FIELD(temp_a0, u32, 0xE0) += FIELD(&D_0048BF60, s32, 0xC8);
    var_v0 = FIELD(temp_a0, u32, 0xE0);
    if (var_v0 >= 0x405F76F9) {
        var_v0 = 0x405F76F8;
    }
    FIELD(temp_a0, u32, 0xE0) = var_v0;
    temp_a0_2 = temp_s5 + D_00301D60;
    FIELD(temp_a0_2, u32, 0xE4) += FIELD(D_00389650, s32, 0);
    var_v0_2 = FIELD(temp_a0_2, u32, 0xE4);
    if (var_v0_2 >= 0x3B9AC99D) {
        var_v0_2 = 0x3B9AC99C;
    }
    FIELD(temp_a0_2, u32, 0xE4) = var_v0_2;
    var_a2 = 0;
    temp_s7 = D_00301D60 + temp_s5;
    do {
        temp_v0 = var_a2 * 4;
        temp_a1 = (u8 *)temp_s7 + temp_v0;
        FIELD(temp_a1, u32, 0x9E8) += FIELD((D_00389650 + temp_v0), s32, 0x18);
        var_v0_3 = FIELD(temp_a1, u32, 0x9E8);
        if (var_v0_3 >= 0x405F76F9) {
            var_v0_3 = 0x405F76F8;
        }
        FIELD(temp_a1, u32, 0x9E8) = var_v0_3;
        var_a2 += 1;
    } while (var_a2 < 8);
    var_a2_2 = 0;
    do {
        temp_v0_2 = var_a2_2 * 4;
        temp_a1_2 = (u8 *)temp_s7 + temp_v0_2;
        temp_a0_3 = FIELD(temp_a1_2, u32, 0xA0C);
        FIELD(temp_a1_2, u32, 0xA0C) = (u32)(temp_a0_3 + FIELD((D_00389650 + temp_v0_2), s32, 8));
        var_v0_4 = FIELD(temp_a1_2, u32, 0xA0C);
        if (var_v0_4 >= 0x05F5E100) {
            var_v0_4 = 0x05F5E0FF;
        }
        FIELD(temp_a1_2, u32, 0xA0C) = var_v0_4;
        var_a2_2 += 1;
    } while (var_a2_2 < 4);
    temp_v0_3 = temp_s5 + D_00301D60;
    FIELD(temp_v0_3, u32, 0xA08) += (s32)func_00636540((DrawObjFull *) temp_a0_3);
    var_v0_5 = FIELD(temp_v0_3, u32, 0xA08);
    if (var_v0_5 >= 0x3B9ACA00) {
        var_v0_5 = 0x3B9AC9FF;
    }
    FIELD(temp_v0_3, u32, 0xA08) = var_v0_5;
    temp_a0_4 = temp_s5 + D_00301D60;
    FIELD(temp_a0_4, u16, 0xA1C) += FIELD(D_00389650, u16, 0x38);
    var_v0_6 = FIELD(temp_a0_4, u16, 0xA1C);
    if ((s32)var_v0_6 < 0) {
        var_v0_6 = 0;
    } else if ((s32)var_v0_6 >= 0x2710) {
        var_v0_6 = 0x270F;
    }
    FIELD(temp_a0_4, u16, 0xA1C) = var_v0_6;
    temp_a0_5 = temp_s5 + D_00301D60;
    FIELD(temp_a0_5, u16, 0xA1E) += FIELD(D_00389650, u16, 0x3A);
    var_v0_7 = FIELD(temp_a0_5, u16, 0xA1E);
    if ((s32)var_v0_7 < 0) {
        var_v0_7 = 0;
    } else if ((s32)var_v0_7 >= 0x2710) {
        var_v0_7 = 0x270F;
    }
    FIELD(temp_a0_5, u16, 0xA1E) = var_v0_7;
    temp_a0_6 = temp_s5 + D_00301D60;
    FIELD(temp_a0_6, u16, 0xA20) += FIELD(D_00389650, u16, 0x3C);
    var_v0_8 = FIELD(temp_a0_6, u16, 0xA20);
    if ((s32)var_v0_8 < 0) {
        var_v0_8 = 0;
    } else if ((s32)var_v0_8 >= 0x2710) {
        var_v0_8 = 0x270F;
    }
    FIELD(temp_a0_6, u16, 0xA20) = var_v0_8;
    temp_a0_7 = temp_s5 + D_00301D60;
    FIELD(temp_a0_7, u16, 0xA22) += FIELD(D_00389650, u16, 0x3E);
    var_v0_9 = FIELD(temp_a0_7, u16, 0xA22);
    if ((s32)var_v0_9 < 0) {
        var_v0_9 = 0;
    } else if ((s32)var_v0_9 >= 0x2710) {
        var_v0_9 = 0x270F;
    }
    FIELD(temp_a0_7, u16, 0xA22) = var_v0_9;
    temp_a0_8 = temp_s5 + D_00301D60;
    FIELD(temp_a0_8, u16, 0xA24) += FIELD(D_00389650, u16, 0x40);
    var_v0_10 = FIELD(temp_a0_8, u16, 0xA24);
    if ((s32)var_v0_10 < 0) {
        var_v0_10 = 0;
    } else if ((s32)var_v0_10 >= 0x2710) {
        var_v0_10 = 0x270F;
    }
    FIELD(temp_a0_8, u16, 0xA24) = var_v0_10;
    temp_a0_9 = temp_s5 + D_00301D60;
    FIELD(temp_a0_9, u16, 0xA26) += FIELD(D_00389650, u16, 0x42);
    var_v0_11 = FIELD(temp_a0_9, u16, 0xA26);
    if ((s32)var_v0_11 < 0) {
        var_v0_11 = 0;
    } else if ((s32)var_v0_11 >= 0x2710) {
        var_v0_11 = 0x270F;
    }
    FIELD(temp_a0_9, u16, 0xA26) = var_v0_11;
    temp_v1 = D_0048BF60.unk1D * 0x1100;
    if (FIELD(((u8 *)&D_00476DD0->unkBB4 + temp_v1), u16, 0) != 0) {
        temp_v1_2 = temp_s5 + D_00301D60;
        FIELD(temp_v1_2, u16, 0xA40) += 1;
        var_v0_12 = FIELD(temp_v1_2, u16, 0xA40);
        if ((s32)var_v0_12 < 0) {
            var_v0_12 = 0;
        } else if ((s32)var_v0_12 >= 0x2710) {
            var_v0_12 = 0x270F;
        }
        FIELD(temp_v1_2, u16, 0xA40) = var_v0_12;
    } else {
        temp_a1_3 = temp_s5 + D_00301D60 + 0xA30;
        temp_v1_3 = (u16 *)((u8 *)temp_a1_3 + (FIELD(((u8 *)&D_00476DD0->unkB98 + temp_v1), u8, 0) * 2));
        *temp_v1_3 += 1;
        temp_v1_4 = (u16 *)((u8 *)temp_a1_3 + (FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0) * 2));
        var_v0_13 = *temp_v1_4;
        if ((s32)var_v0_13 < 0) {
            var_v0_13 = 0;
        } else if ((s32)var_v0_13 >= 0x2710) {
            var_v0_13 = 0x270F;
        }
        *temp_v1_4 = var_v0_13;
    }
    var_a3 = 0;
    while (var_a3 < (s32) *D_0048AEA9) {
        temp_v1_5 = FIELD(((u8 *)(u8 *)&D_0048AC10 + (var_a3 * 2)), u16, 0x12F6);
        var_v0_14 = temp_v1_5 & 0x1F;
        if ((s32)temp_v1_5 < 0) {
            var_a0 = 1 << var_v0_14;
            if (var_v0_14 != 0) {
                var_v0_14 -= 0x20;
                goto block_63;
            }
        } else {
block_63:
            var_a0 = 1 << var_v0_14;
        }
        var_a3 += 1;
        temp_v1_6 = D_00301D60 + (((u32)(temp_v1_5 & 0xFFFF) >> 5) * 4);
        FIELD(temp_v1_6, s32, 0x28) = (s32)(FIELD(temp_v1_6, s32, 0x28) | var_a0);
    }
    temp_v0_4 = temp_s1 & 0xFFFF;
    temp_a2 = (temp_v0_4 * 8) + D_00301D60;
    FIELD(temp_a2, s32, 0x50) = (s32)(FIELD(temp_a2, s32, 0x50) | FIELD(D_00389650, s32, 0x48));
    FIELD(temp_a2, s32, 0x54) = (s32)(FIELD(temp_a2, s32, 0x54) | FIELD(D_00389650, s32, 0x4C));
    FIELD(&D_00301D60[temp_v0_4], u8, 0xD0) = (u8) *D_003896A4;
    FIELD(D_00301D60, u32, 4) = (u32)(FIELD(D_00301D60, u32, 4) + FIELD(D_00389650, s32, 4));
    var_v1_2 = FIELD(D_00301D60, u32, 4);
    if (var_v1_2 >= 0x3B9ACA00) {
        var_v1_2 = 0x3B9AC9FF;
    }
    FIELD(D_00301D60, u32, 4) = var_v1_2;
    FIELD(D_00301D60, u32, 0) = (u32)(FIELD(D_00301D60, u32, 0) + FIELD(D_00389650, s32, 4));
    var_v1_3 = FIELD(D_00301D60, u32, 0);
    if (var_v1_3 >= 0x3B9ACA00) {
        var_v1_3 = 0x3B9AC9FF;
    }
    FIELD(D_00301D60, u32, 0) = var_v1_3;
    temp_s5_2 = (u8 *)temp_s7 + (temp_v0_4 * 0x90) + 0xE8;
    temp_v1_7 = (u16 *)((u8 *)temp_s5_2 + (((s32)D_0048BF60.unkBA % 4) * 2));
    *temp_v1_7 += 1;
    temp_v1_8 = (u16 *)((u8 *)temp_s5_2 + (((s32)D_0048BF60.unkBA % 4) * 2));
    var_v0_15 = *temp_v1_8;
    if ((s32)var_v0_15 < 0) {
        var_v0_15 = 0;
    } else if ((s32)var_v0_15 >= 0x2710) {
        var_v0_15 = 0x270F;
    }
    *temp_v1_8 = var_v0_15;
    if ((temp_s0 == 0) && (func_001AF500() == 1)) {
        F2_func_007D4F10(0);
    }
    if (FIELD(D_00389650, u8, 0x46) != 0) {
        temp_v1_9 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
        FIELD(temp_v1_9, u16, 8) = (u16)(FIELD(temp_v1_9, u16, 8) + 1);
        temp_v0_5 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
        var_v0_16 = FIELD(temp_v0_5, u16, 8);
        if ((s32)var_v0_16 < 0) {
            var_v0_16 = 0;
        } else if ((s32)var_v0_16 >= 0x2710) {
            var_v0_16 = 0x270F;
        }
        FIELD(temp_v0_5, u16, 8) = var_v0_16;
        temp_a1_4 = temp_s1 & 0xFFFF;
        temp_a2_2 = 1 << (temp_a1_4 & 0x1F);
        temp_a0_10 = ((temp_a1_4 >> 5) * 4) + D_00301D60;
        FIELD(temp_a0_10, s32, 0x138C) = (s32)(FIELD(temp_a0_10, s32, 0x138C) | temp_a2_2);
        FIELD(temp_a0_10, s32, 0xA28) = (s32)(FIELD(temp_a0_10, s32, 0xA28) | temp_a2_2);
        if ((temp_a1_4 >= 6) && (temp_a1_4 < 0xC)) {
            temp_v1_10 = 0x20 << (temp_a1_4 - 6);
            FIELD(D_00301D60, s32, 0x13F8) = (s32)(FIELD(D_00301D60, s32, 0x13F8) | temp_v1_10);
            FIELD(D_00301D60, s32, 0x145C) = (s32)(FIELD(D_00301D60, s32, 0x145C) | temp_v1_10);
        }
        var_a3_2 = 1;
        if (!(FIELD(D_00301D60, s32, 0x138C) & 0x20) || !(FIELD(D_00301D60, s32, 0xA28) & 0x20)) {
            var_a1 = 1;
            while (var_a1 < 5) {
                var_a4 = 0;
                var_a5 = 0;
                do {
                    temp_v1_11 = D_00301D60 + (var_a1 * 0x90) + (var_a5 * 2);
                    var_a5 += 1;
                    var_a4 |= FIELD(temp_v1_11, u16, 0xA54) | FIELD(temp_v1_11, u16, 0xF0);
                } while (var_a5 < 4);
                if (var_a4 == 0) {
                    var_a3_2 = 0;
                    var_a1 = 5;
                }
                var_a1 += 1;
            }
            if (var_a3_2 != 0) {
                FIELD(D_00301D60, s32, 0x138C) = (s32)(FIELD(D_00301D60, s32, 0x138C) | 0x20);
                FIELD(D_00301D60, s32, 0xA28) = (s32)(FIELD(D_00301D60, s32, 0xA28) | 0x20);
                FIELD(D_00389650, u16, 0x58) = (u16)(FIELD(D_00389650, u16, 0x58) | 0x10);
            }
        }
        if (FIELD(D_00389650, u8, 0x44) == 0) {
            temp_v1_12 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
            FIELD(temp_v1_12, u16, 0x80) += 1;
        }
        temp_v0_6 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
        var_v0_17 = FIELD(temp_v0_6, u16, 0x80);
        if ((s32)var_v0_17 < 0) {
            var_v0_17 = 0;
        } else if ((s32)var_v0_17 >= 0x2710) {
            var_v0_17 = 0x270F;
        }
        FIELD(temp_v0_6, u16, 0x80) = var_v0_17;
        if (FIELD(D_00389650, u8, 0x45) == 0) {
            temp_v1_13 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
            FIELD(temp_v1_13, u16, 0x88) += 1;
        }
        temp_v0_7 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
        var_v0_18 = FIELD(temp_v0_7, u16, 0x88);
        if ((s32)var_v0_18 < 0) {
            var_v0_18 = 0;
        } else if ((s32)var_v0_18 >= 0x2710) {
            var_v0_18 = 0x270F;
        }
        FIELD(temp_v0_7, u16, 0x88) = var_v0_18;
        temp_v0_8 = (((s32)D_0048BF60.unkBA % 4) * 4) + temp_s5_2;
        temp_v1_14 = FIELD(temp_v0_8, u32, 0x10);
        if (temp_v1_14 != 0) {
            if ((u32)D_0048BF60.unk18 < temp_v1_14) {
                FIELD(temp_v0_8, u32, 0x10) = (u32)D_0048BF60.unk18;
                temp_v0_9 = (((s32)D_0048BF60.unkBA % 4) * 4) + temp_s5_2;
                var_v0_19 = FIELD(temp_v0_9, u32, 0x10);
                if (var_v0_19 >= 0x405F76F9) {
                    var_v0_19 = 0x405F76F8;
                }
                FIELD(temp_v0_9, u32, 0x10) = var_v0_19;
                goto block_116;
            }
        } else {
            FIELD(temp_v0_8, u32, 0x10) = (u32)D_0048BF60.unk18;
            temp_v0_10 = (((s32)D_0048BF60.unkBA % 4) * 4) + temp_s5_2;
            var_v0_20 = FIELD(temp_v0_10, u32, 0x10);
            if (var_v0_20 >= 0x405F76F9) {
                var_v0_20 = 0x405F76F8;
            }
            FIELD(temp_v0_10, u32, 0x10) = var_v0_20;
block_116:
            FIELD(D_00389650, s8, 0x56) = 1;
        }
        if ((temp_s0 == 0) && (func_001AF500() == 1)) {
            F2_func_007D4F10(D_0048BF60.unk18);
        }
        temp_a0_11 = D_0048BF60.unk1D * 0x1100;
        if (FIELD(((u8 *)&D_00476DD0->unkBB4 + temp_a0_11), u16, 0) != 0) {
            temp_v1_15 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
            FIELD(temp_v1_15, u16, 0x70) += 1;
            temp_v0_11 = (((s32)D_0048BF60.unkBA % 4) * 2) + temp_s5_2;
            var_v0_21 = FIELD(temp_v0_11, u16, 0x70);
            if ((s32)var_v0_21 < 0) {
                var_v0_21 = 0;
            } else if ((s32)var_v0_21 >= 0x2710) {
                var_v0_21 = 0x270F;
            }
            FIELD(temp_v0_11, u16, 0x70) = var_v0_21;
        } else {
            var_v0_22 = D_0048BF60.unkBA & 3;
            if (((s32)D_0048BF60.unkBA < 0) && (var_v0_22 != 0)) {
                var_v0_22 -= 4;
            }
            temp_v1_16 = (var_v0_22 * 2) + ((FIELD(((u8 *)&D_00476DD0->unkB98 + temp_a0_11), u8, 0) * 8) + temp_s5_2);
            FIELD(temp_v1_16, u16, 0x30) += 1;
            var_v0_23 = D_0048BF60.unkBA & 3;
            if (((s32)D_0048BF60.unkBA < 0) && (var_v0_23 != 0)) {
                var_v0_23 -= 4;
            }
            temp_v0_12 = (var_v0_23 * 2) + ((FIELD(((u8 *)&D_00476DD0->unkB98 + (D_0048BF60.unk1D * 0x1100)), u8, 0) * 8) + temp_s5_2);
            var_v0_24 = FIELD(temp_v0_12, u16, 0x30);
            if ((s32)var_v0_24 < 0) {
                var_v0_24 = 0;
            } else if ((s32)var_v0_24 >= 0x2710) {
                var_v0_24 = 0x270F;
            }
            FIELD(temp_v0_12, u16, 0x30) = var_v0_24;
        }
    } else {
        FIELD(D_00389650, u8, 0x45) = 1;
        FIELD(D_00389650, u8, 0x44) = 1;
    }
    temp_v0_13 = (((s32)D_0048BF60.unkBA % 4) * 4) + temp_s5_2;
    if ((u32)FIELD(temp_v0_13, u32, 0x20) < (u32)FIELD(D_00389650, s32, 4)) {
        FIELD(temp_v0_13, u32, 0x20) = (u32)FIELD(D_00389650, s32, 4);
        FIELD(D_00389650, s8, 0x55) = 1;
    }
    if (temp_s0 == 0) {
        if (func_001AF500() == 1) {
            F2_func_00351000();
        }
    }
    F2_func_003512D0((s32)D_00301D60);
    if ((temp_s0 == 0) && (func_001AF500() == 1) && (FIELD(D_00389650, u8, 0x46) != 0)) {
        F2_func_00351B60(D_00301D60);
    }
}


void F2_func_0034CFD0(s32 arg0, s32 arg1) {
    u8 frame[0x30];
    s32 temp_a2;
    s32 var_a4;
    s32 var_a5;
    s32 var_a6;
    u8 *temp_a2_2;
    u8 *temp_a3;
    u8 *temp_a4;

    u8 *temp_v1;

    var_a5 = 0;
    var_a6 = arg0 + 1;
    while (var_a6 < arg1) {
        temp_a4 = (u8 *)&D_0048BF60 + (var_a6 * 3);
        temp_a3 = (u8 *)((var_a5 * 3) + (s32)frame);
        var_a6 += 1;
        var_a5 += 1;
        FIELD(temp_a3, u8, 0) = (u8)FIELD(temp_a4, u8, 0x66);
        FIELD(temp_a3, u8, 1) = (u8)FIELD(temp_a4, u8, 0x67);
        FIELD(temp_a3, u8, 2) = (u8)FIELD(temp_a4, u8, 0x68);
    }
    var_a4 = 0;
    D_0048BF60.msgs[0][0] = 0x1E;
    D_0048BF60.msgs[1][0] = 0x16;
    D_0048BF60.msgs[1][2] = FIELD((&D_0048BF60.msgs[0][2] + (arg0 * 3)), u8, 0);
    D_0048BF60.msgs[0][1] = 0;
    D_0048BF60.msgs[0][2] = 0;
    D_0048BF60.msgs[1][1] = 0;
    while (var_a4 < (var_a5 + 1)) {
        temp_a2 = var_a4 * 3;
        temp_v1 = (u8 *)(temp_a2 + (s32)frame);
        var_a4 += 1;
        temp_a2_2 = (u8 *)&D_0048BF60 + temp_a2;
        D_0048BF60.msgs[2][temp_a2] = FIELD(temp_v1, u8, 0);
        FIELD(temp_a2_2, u8, 0x6D) = (u8)FIELD(temp_v1, u8, 1);
        FIELD(temp_a2_2, u8, 0x6E) = (u8)FIELD(temp_v1, u8, 2);
    }
    F2_D_0024B044 = 1;
    D_0048BF60.unk3B = 2;
}


void func_00345960(u8 *arg0, u8 *arg1, s32 arg2, u8 *arg3, s32 arg4) {
    Vec3 v2;
    Vec3 v;
    f32 spD0[0x10];         /* (what is known: its address is handed on) */
    f32 sp90[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 var_s6;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    u8 *var_s2;

    var_s2 = arg0;
    if (arg4 != 0) {
        func_00190E00(sp90, D_003062E0.m[0]);
    } else {
        func_0018F7C0(sp90);
    }
    func_0018F7C0(spD0);
    temp_f1 = FIELD(arg3, f32, 0);
    if (!(temp_f1 >= 2.1474836e9f)) {
        var_v1 = (s32)temp_f1;
    } else {
        var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
    }
    temp_f1_2 = FIELD(arg3, f32, 4);
    if (!(temp_f1_2 >= 2.1474836e9f)) {
        var_v1_2 = (s32)temp_f1_2;
    } else {
        var_v1_2 = (s32)(temp_f1_2 - 2.1474836e9f) | 0x80000000;
    }
    temp_f1_3 = FIELD(arg3, f32, 8);
    if (!(temp_f1_3 >= 2.1474836e9f)) {
        var_v1_3 = (s32)temp_f1_3;
    } else {
        var_v1_3 = (s32)(temp_f1_3 - 2.1474836e9f) | 0x80000000;
    }
    func_00340390(var_v1 & 0xFFFF, var_v1_2 & 0xFFFF, var_v1_3 & 0xFFFF, spD0);
    func_00190CD0(spD0, sp90);
    var_s6 = 0;
    while (var_s6 < arg2) {
        v.x = FIELD(var_s2, f32, 0) - FIELD(arg1, f32, 0);
        v.y = FIELD(var_s2, f32, 4) - FIELD(arg1, f32, 4);
        v.z = FIELD(var_s2, f32, 8) - FIELD(arg1, f32, 8);
        func_001913A0(&v2.x, &v.x, spD0);
        var_s6 += 1;
        FIELD(var_s2, f32, 0) = (f32)(v2.x + FIELD(arg1, f32, 0));
        FIELD(var_s2, f32, 4) = (f32)(v2.y + FIELD(arg1, f32, 4));
        FIELD(var_s2, f32, 8) = (f32)(v2.z + FIELD(arg1, f32, 8));
        var_s2 += 0xC;
    }
}



/* "You Survived" behind the results (PS2ys.sfd), once, and its music. */
extern u8 F2_D_0035F8C8[];
extern u8 F2_D_0035F8E0[];
s32 func_001ACDD0(s32 n, const char *name);

void F2_func_0034DFD0(void) {
    s32 temp_v0;

    if ((func_001B6980(0xE) == 0) && ((D_0023BC70 = D_003209B0, D_00306590.unk3C = 2, (FIELD(D_0023BC70, s32, 0) != 0)) || (func_003498B0(0x200, 0x1C0), (FIELD(D_0023BC70, s32, 0) != 0)))) {
        temp_v0 = func_001AA5C0((const char *)F2_D_0035F8C8);
        if (temp_v0 == -1) {
            func_00349E20();
        } else {
            mwPlyEntryAfs((MwPly *)FIELD(D_0023BC70, s32, 0), 3, temp_v0);
            mwPlySetLpFlg((MwPly *)FIELD(D_0023BC70, s32, 0), 0);
            mwPlyStartSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
            mwPlyReleaseSeamless((MwPly *)FIELD(D_0023BC70, s32, 0));
        }
        func_001ACDD0(0, (const char *)F2_D_0035F8E0);
        func_001AD190(0);
        func_001AE8E0(0);
    }
}



#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "item.h"
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "thanatos.h"
#include "thing.h"
#include "weapon.h"
#define NO_STEP(o) \
    do { \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

extern DrawObjFull *D_0023BFF4;
extern Vec3 D_006D7A90[];
extern Vec3 D_006D7AC0;
extern Vec3 D_006D7ACC;
extern Vec3 D_006D7AD8;
extern f32 D_00306338[3];
extern f32 D_00306344[3];
extern f32 D_00306380;
extern f32 F2_D_00249800;
extern f32 F2_D_00249804;
extern s16 D_0048AE30[];
extern s16 D_0048AE70[8];
extern s32 D_0030638C;
extern u16 F2_D_00249808;
extern u16 F2_D_0024980A;
extern u8 D_003AEF74;
extern u8 D_003AEF75[];
extern u8 D_0048AE20[0x10];
extern u8 D_0048AE50[0x10];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA1;
extern u8 D_0048AEA2[];
extern u8 D_0048AEA3[];
extern u8 D_0048BBE0[];
extern u8 D_006DC1D0[];
extern u8 D_00716988[];
extern u8 D_0071A05E[];
extern u8 F2_D_00719940[];
extern void (*F2_D_00718828[])(s32 a0);
s16 func_00584910(u8 i);
s32 func_001AF0A0(void);
s32 func_001AF4D0(void);
s32 func_00551600(u8 id);
s32 func_005C7980(void *c, DrawObjFull *p);
s32 func_005E6200(Thing *t, f32 *ofs, s16 ang, f32 *hit, f32 *n);
s32 func_0062E880(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_00650150(DrawObjFull *o, u8 *m);
s32 func_006B4A00(u32 flags, s32 id);
s8 func_006C4850(u16 room, const f32 *pos);
u16 func_0055D060(DrawObjFull *o, u16 m);
u8 func_00558260(DrawObjFull *o, s16 turn);
void *func_00551820(u8 id);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_00190E00(f32 *out, const f32 *m);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);
void func_00540370(u32 n);
void func_005403A0(u32 n);
void func_00540620(s32 row, s32 bit, s32 col);
void func_00540670(s32 row, s32 bit, s32 col);
void func_00540A30(u8 room, u8 door, s32 n);
void func_00540C00(u8 room, u8 bit);
void func_00540CD0(u8 a, u8 b, u8 c);
void func_005719B0(Job *j, DrawObjFull *o);
void func_00571C80(DrawObjFull *o);
void func_00578850(Thing *t);
void func_00585490(u16 i, u8 who, u8 what, u8 *data);
void func_005A4880(DrawObjFull *o, f32 a, f32 b, s16 *m);
void func_005A9080(s32 a0);
void func_005FA070(DrawObjFull *o);
void func_0062CDA0(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_0064C130(u8 *m);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064E600(s32 i, s32 take, s16 value);
void func_0064E940(s8 a, s8 b, s8 c, s16 d);
void func_0064F470(s32 me, s32 player, u16 id, s32 index, u8 what);
void func_0064FDD0(u8 player);
void func_00677070(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_006782F0(Thing *t);
void func_0067A370(Thing *t, s8 n);
void func_006ACE70(u16 id, u8 player, u8 kind);
void func_006C4DB0(Thing *t, u8 who);

void func_005A9080(s32 a0) {
    u8 frame[0x90];
    Vec3 v;
    DrawObjFull *temp_s1;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    u8 temp_a0;
    u8 temp_v1;

    u8 *temp_s0;

    temp_s1 = &D_00476DD0[D_003AEF74];
    if ((*D_003AEF75 == 0) || (*D_003AEF75 == 4)) {
        func_005436F0((u8 *) a0);
        return;
    }
    switch (FIELD(a0, u8, 4)) {
    case 1:
        temp_v1 = FIELD(a0, u8, 8);
        switch (temp_v1) {
        case 0:
            FIELD(a0, u8, 8) = (u8)(temp_v1 + 1);
            func_0018FAB0(D_00306344, (Mat44 *) temp_s1->model->unk82C);
            func_003404F0((f32 *)D_00306344, (const f32 *)D_00306344, (const f32 *)&D_006D7AC0);
            if (temp_s1->unkB9B != 2) {
                var_f0 = D_006D7ACC.z;
                FIELD((frame + 0x70), f32, 0) = D_006D7ACC.x;
                FIELD((frame + 0x70), f32, 4) = (f32)D_006D7ACC.y;
            } else {
                var_f0 = D_006D7AD8.z;
                FIELD((frame + 0x70), f32, 0) = D_006D7AD8.x;
                FIELD((frame + 0x70), f32, 4) = (f32)D_006D7AD8.y;
            }
            FIELD((frame + 0x70), f32, 8) = var_f0;
            func_00340310(0, temp_s1->unk92, 0, (f32 *)(frame + 0x30));
            func_001913A0(&v.x, (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x30));
            func_003404F0((f32 *)D_00306338, (const f32 *)((Vec3 *) &v.x), (const f32 *)D_00306344);
            if ((s32)F2_D_00249808 >= 0) {
                var_f0_2 = (f32)F2_D_00249808;
            } else {
                var_f0_2 = 2.0f * (f32)(((u16)F2_D_00249808 >> 1) | (F2_D_00249808 & 1));
            }
            D_00306380 = var_f0_2;
            D_0030638C = 0;
            func_00190E00((f32 *)(a0 + 0x30), (const f32 *)(frame + 0x30));
            FIELD(a0, f32, 0x70) = (f32)FIELD(D_00306344, f32, 0);
            FIELD(a0, f32, 0x74) = (f32)D_00306344[1];
            FIELD(a0, f32, 0x78) = (f32)D_00306344[2];
            break;
        case 1:
            func_0018FAB0(&v.x, (Mat44 *) temp_s1->model->unk82C);
            func_00340560(&v.x, &v.x, (const f32 *)(a0 + 0x70));
            func_001913A0((f32 *)(frame + 0x70), &v.x, (const f32 *)(a0 + 0x30));
            FIELD(frame, s32, 0x74) = 0;
            FIELD(frame, f32, 0x70) = 0.0f;
            func_00340310(0, temp_s1->unk92, 0, (f32 *)(frame + 0x30));
            func_001913A0(&v.x, (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x30));
            func_003404F0((f32 *)D_00306344, (const f32 *)(a0 + 0x70), (const f32 *)((Vec3 *) &v.x));
            if (temp_s1->unkB9B != 2) {
                var_f0_3 = D_006D7ACC.z;
                FIELD((frame + 0x70), f32, 0) = D_006D7ACC.x;
                FIELD((frame + 0x70), f32, 4) = (f32)D_006D7ACC.y;
            } else {
                var_f0_3 = D_006D7AD8.z;
                FIELD((frame + 0x70), f32, 0) = D_006D7AD8.x;
                FIELD((frame + 0x70), f32, 4) = (f32)D_006D7AD8.y;
            }
            FIELD((frame + 0x70), f32, 8) = var_f0_3;
            func_001913A0(&v.x, (const f32 *)(frame + 0x70), (const f32 *)(frame + 0x30));
            func_003404F0((f32 *)D_00306338, (const f32 *)((Vec3 *) &v.x), (const f32 *)D_00306344);
            break;
        }
        break;
    case 2:
        temp_a0 = FIELD(a0, u8, 8);
        switch (temp_a0) {
        case 1:
            break;
        case 0:
            FIELD(a0, u8, 8) = (u8)(temp_a0 + 1);
            temp_s0 = func_00551820(func_00551600((u8)temp_s1->unkABB) & 0xFF);
            func_0018FAB0(&v.x, &D_00470090.partMtx[(u8)temp_s1->unkABB]);
            if (temp_s1->unkB9B != 2) {
                v.y += F2_D_00249800 * temp_s1->unkB4[1];
                func_001913A0((f32 *)(frame + 0x70), (const f32 *)(F2_D_00719940 + (FIELD(temp_s0, s32, 0x54) * 0xC)), D_00470090.partMtx[(u8)temp_s1->unkABB].m[0]);
            } else {
                v.y += F2_D_00249804 * temp_s1->unkB4[1];
                func_001913A0((f32 *)(frame + 0x70), (const f32 *)(F2_D_00719940 + ((FIELD(temp_s0, s32, 0x54) + 4) * 0xC)), D_00470090.partMtx[(u8)temp_s1->unkABB].m[0]);
            }
            func_003404F0((f32 *)D_00306338, (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) (frame + 0x70)));
            func_001913A0((f32 *)(frame + 0x70), &D_006D7A90[FIELD(temp_s0, s32, 0x54)].x, D_00470090.partMtx[(u8)temp_s1->unkABB].m[0]);
            func_003404F0((f32 *)D_00306344, (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) (frame + 0x70)));
            if ((s32)F2_D_0024980A >= 0) {
                var_f0_4 = (f32)F2_D_0024980A;
            } else {
                var_f0_4 = 2.0f * (f32)(((u16)F2_D_0024980A >> 1) | (F2_D_0024980A & 1));
            }
            D_00306380 = var_f0_4;
            D_0030638C = 0;
            break;
        }
        break;
    }
    D_0048AEA0[0] = 0;
    D_0048AEA1 = 1;
    D_0048AEA2[0] = 1;
    D_0048AEA3[0] = 1;
}


void func_005FA070(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk553 = 0;
    if (func_00635970(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x31;
        o->unkD10[0] = 1;
        func_00635920(o);
        o->act[2]++;
        NO_STEP(o);
    case 1:
        o->act[2]++;
        func_0055C520((Thing *) o);
        func_005A4880(o, 0.0f, 10.0f, (s16 *)(D_006DC1D0 + (((o->act[1] == 0x82) ? 2 : 3) * 8)));
        func_0055C4E0((Thing *) o);
        break;
    case 2:
        func_0055C030((Thing *) o, 1.0f);
        switch ((func_00558260(o, (s16)((s16)(((o->act[1] == 0x82) ? 0xC000 : 0x4000)))) & 0xFF)) {
        case 1:
        case 3:
            NO_STEP(o);
            break;
        case 2:
            if ((func_0055D060(o, 0x304) != 0) || (func_0055D060(o, 0x311) != 0)) {
                NO_STEP(o);
                return;
            }
            o->act[0] = 1;
            o->act[1] = 0x80;
            o->act[2] = 0;
            o->act[3] = 0;
            func_00635920(o);
            func_0064C620(o, 1);
        case 0:
        case 4:
            break;
        }
        break;
    }
}


void func_00571C80(DrawObjFull *o) {
    Job *var_a0;
    s32 var_a3;

    u8 var_a1;

    var_a1 = 0;
    if (func_001AF4D0() == 1) {
        var_a1 = o->kind;
    }
    var_a3 = 0;
    var_a0 = D_00387670[var_a1];
loop_8:
    if (var_a3 >= 0xA) {
        return;
    }
    if ((var_a0->active != 0) && (var_a0->fn == (void *)*F2_D_00718828) && (o->kind == var_a0->player)) {
        var_a0->told = 1;
        func_005719B0(var_a0, o);
        return;
    }
    var_a0 = (Job *)((u8 *)var_a0 + 0x110);
    var_a3 += 1;
    goto loop_8;
}

#endif
